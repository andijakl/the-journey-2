/*
* ============================================================================
*  Name     : CJourney2Location from Journey2Location.cpp
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Version  : 1.00
*  Copyright: Schlabo Systems 2004
* ============================================================================
*/

#include "Journey2Location.h"


//#include <aknnotewrappers.h> // TEMP DEBUG

//------------------------------------------------------------------------------
// Strings
#if defined (__WINS__)
_LIT(KTsyName, "phonetsy.tsy");
#elif defined(__UIQ__)
//_LIT(KTsyName, "erigsm.tsy");
#else
_LIT(KTsyName, "phonetsy.tsy");
#endif

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
TRoomCellInfo::TRoomCellInfo()
{}

TRoomCellInfo::TRoomCellInfo(TInt CARoomId, TUint aCellId, TUint aCellId2, TUint aCellId3)
:
	iRoomId(CARoomId),
	iCellId(aCellId),
	iCellId2(aCellId2),
	iCellId3(aCellId3)
{}
	
//------------------------------------------------------------------------------
void TRoomCellInfo::ExternalizeL(RWriteStream& aStream) const
{
    aStream.WriteInt32L(iRoomId);
    aStream.WriteUint32L(iCellId);
    aStream.WriteUint32L(iCellId2);
    aStream.WriteUint32L(iCellId3);
}

//------------------------------------------------------------------------------
void TRoomCellInfo::InternalizeL(RReadStream& aStream)
{
    iRoomId = aStream.ReadInt32L();
    iCellId = aStream.ReadUint32L();
    iCellId2 = aStream.ReadUint32L();
    iCellId3 = aStream.ReadUint32L();
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
CJourney2Location* CJourney2Location::NewL()
{
	CJourney2Location* self = new (ELeave) CJourney2Location();
	CleanupStack::PushL(self);
	self->ConstructL();
    CleanupStack::Pop();        // self
	return self;
}

// Constructor
//------------------------------------------------------------------------------
CJourney2Location::CJourney2Location()
:
	iNextRoomActivated(ETrue),
	iJustStartedGame(ETrue)
{
}

//------------------------------------------------------------------------------
void CJourney2Location::ConstructL()
{
    iTelServerOpen = EFalse;

#if defined(__WINS__)
	iUseCellId = 1;
#endif

	ResetL();
}

//------------------------------------------------------------------------------
void CJourney2Location::ResetL()
{
	iNextRoomActivated = ETrue;
	iJustStartedGame = ETrue;
	iNumAssignedRooms = 0;
	iFoundNewRoomAtTime.UniversalTime();
	iPrevRoomChangeAtTime.UniversalTime();
	// When starting, a room change should be allowed. So make sure we're over the minimum stay time.
	iPrevRoomChangeAtTime -= TTimeIntervalSeconds(MIN_STAY_TIME + 1);

	// When starting a new game, the new room should be valid immediately
	iNumSuccessiveRoomChangeApplications = MIN_ROOM_CHANGE_SUCCESSION;
	iWantToChangeToRoomId = 1;


	
	iRoomIdOfLastCheck = NO_ROOM;
	iRoomCellInfos.Close();
	for (TInt i=0; i<NUM_ROOMS; i++)
	{
		User::LeaveIfError(iRoomCellInfos.Append(TRoomCellInfo(i, CELLID_NOT_ASSIGNED, CELLID_NOT_ASSIGNED, CELLID_NOT_ASSIGNED)));
	}
}

// Destructor
//------------------------------------------------------------------------------
CJourney2Location::~CJourney2Location()
{
    CloseTelServer();
	iRoomCellInfos.Close();
}

//------------------------------------------------------------------------------
void CJourney2Location::ActivateNextRoom()
{
	iNextRoomActivated = ETrue;
}

//------------------------------------------------------------------------------
TInt CJourney2Location::DoLocationCheckL()
{
	TInt returnRoomId = NO_ROOM;

	TTime curTime;
	curTime.UniversalTime();
	TTimeIntervalSeconds secondsSinceLastNewRoom;
	TInt err = curTime.SecondsFrom(iFoundNewRoomAtTime, secondsSinceLastNewRoom);
	if (err != KErrNone)
		secondsSinceLastNewRoom = ALTERNATE_CELL_TOLERANCE + 1;

	// Get current cell ID
	TUint curCellId = GetCellIdL();

	// Only take a look at this cell id if it's valid.
	if (curCellId != CELLID_NOT_ASSIGNED)
	{
		// Check if the ID is already known
		TInt roomId = IsCellIdKnown(curCellId);
		TBool wantToChangeRoom = EFalse;

		// -------------------------------------------------------------------------------------
		// THE ROOM ID WE JUST GOT IS KNOWN.
		if (roomId != NO_ROOM)
		{
			TBool allowNewRoom = ETrue;
#if !defined(__WINS__)
			if (roomId != iRoomIdOfLastCheck)
			{
				// User is about to change to another room - check, if the minimum stop time has passed
				TTimeIntervalSeconds secondsSinceLastRoomChange;
				err = curTime.SecondsFrom(iPrevRoomChangeAtTime, secondsSinceLastRoomChange);
				if (err != KErrNone)
					secondsSinceLastRoomChange = MIN_STAY_TIME + 1;

				// If the last room change happened long enough ago, allow the change.
				// The time is only reset when the room is really changed. Resetting it
				// here would block the following checks, but several are needed in a row.
				if (secondsSinceLastRoomChange.Int() <= MIN_STAY_TIME)
				{
					allowNewRoom = EFalse;
					returnRoomId = iRoomIdOfLastCheck;
				}
			}
#endif
			if (allowNewRoom)
			{
				if (roomId == iRoomIdOfLastCheck)
				{
					// We stayed in the same room. If a search was active, it will be reset
					// at the end of the routine.
					returnRoomId = roomId;
				}
				else
				{
					// We're maybe in the process of switching to another room
					// The minimum stay time is over, so we'd like to change the room.
					// However, there is an additional security check, so don't do it right now, but
					// rather apply for a room change.
					wantToChangeRoom = ETrue;
				}
			}
		}
		// -------------------------------------------------------------------------------------
		// WE FOUND A NEW CELL.
		else
		{
			// Cell-id is not known: 
			// Check if a new room was found within the last ALTERNATE_CELL_TOLERANCE checks, the user is still
			// in that room and the room does not have an alternate ID
			// TODO: Commented out only to make debugging easier!!!
#if !defined(__WINS__)
			if (secondsSinceLastNewRoom.Int() <= ALTERNATE_CELL_TOLERANCE && iRoomIdOfLastCheck != NO_ROOM)
			{
				// Check if the room already has an alternate ID
				if (iRoomCellInfos[iRoomIdOfLastCheck-1].iCellId2 == CELLID_NOT_ASSIGNED)
				{
					// No: Save the ID as alternate ID and return room ID
					iRoomCellInfos[iRoomIdOfLastCheck-1].iCellId2 = curCellId;
					returnRoomId = iRoomIdOfLastCheck;
				}
				else if (iRoomCellInfos[iRoomIdOfLastCheck-1].iCellId3 == CELLID_NOT_ASSIGNED)
				{
					// No: Save the ID as alternate ID 2 and return room ID
					iRoomCellInfos[iRoomIdOfLastCheck-1].iCellId3 = curCellId;
					returnRoomId = iRoomIdOfLastCheck;
				}
			}
#endif
			if (!iNextRoomActivated && returnRoomId == NO_ROOM)
			{
				// Not searching for a new room - if the user enters a new cell, 
				// do not change the room to make the playability better.
				// However, this leads to the last area to be huge. so maybe TODO.
				// -> Playtesting
				returnRoomId = iRoomIdOfLastCheck;
			}

			if (iNextRoomActivated && returnRoomId == NO_ROOM)
			{
				// The cell ID we've got is not stored, we're searching for a new room, everything is perfect.
				// However, don't change the room right here as there is another additional check
				// to prevent flickering.
				wantToChangeRoom = ETrue;
			}
		}

		// -------------------------------------------------------------------------------------
		// ADDITIONAL CHECK BEFORE REALLY CHANGING A ROOM
		if (wantToChangeRoom)
		{
#if !defined(__WINS__)
			// Actually the engine would like to change the room. However, as an additional
			// check, we'll only change the room if we get the request for the SAME room 
			// a certaion amout of times IN A ROW.
			TInt curChangeRoomId = NO_ROOM;
			if (roomId != NO_ROOM)
			{
				// We want to change to a known room
				curChangeRoomId = roomId;
			}
			else
			{
				// We want to change to a new room
				curChangeRoomId = iNumAssignedRooms + 1;
			}
			// Now that we know which room we want to change to, see if we already wanted
			// to change to it before.
			if (iWantToChangeToRoomId == NO_ROOM)
			{
				// This is the first time we want to change to this room. Save it and start counting.
				iWantToChangeToRoomId = curChangeRoomId;
				iNumSuccessiveRoomChangeApplications = 1;
			}
			else
			{
				// It's not the first time we want to change.
				if (iWantToChangeToRoomId == curChangeRoomId || iJustStartedGame)
				{
					// We want to change to the same room as last time. Check if we wanted it often enough
					// (in a row).
					iNumSuccessiveRoomChangeApplications ++;
					if (iNumSuccessiveRoomChangeApplications >= MIN_ROOM_CHANGE_SUCCESSION || iJustStartedGame)
					{
						iNumSuccessiveRoomChangeApplications = 0;
						iWantToChangeToRoomId = NO_ROOM;
#endif
						// Enough waiting, change the room!
						if (roomId != NO_ROOM)
						{
							// Change to a known room. That's easy.
							// Cell-id is known: Return the room ID
							returnRoomId = roomId;
							// Save this room id as the next check's previous room id
							iRoomIdOfLastCheck = roomId;
							iPrevRoomChangeAtTime.UniversalTime();
						}
						else
						{
							// Change to a new room id. A bit more work.
							if (iNextRoomActivated && returnRoomId == NO_ROOM)
							{
								// Here we've got a new cell ID, do not want to save it as an alternate
								// ID. Therefore we've got a new room!
								if (iNumAssignedRooms < NUM_ROOMS)
								{
									// Only if not all rooms are already defined
									iRoomCellInfos[iNumAssignedRooms].iRoomId = iNumAssignedRooms + 1;
									iRoomCellInfos[iNumAssignedRooms].iCellId = curCellId;
									iNumAssignedRooms ++;
									iFoundNewRoomAtTime.UniversalTime();
									iPrevRoomChangeAtTime.UniversalTime();
									iRoomIdOfLastCheck = iNumAssignedRooms;
									returnRoomId = iNumAssignedRooms;
								}
#if !defined(__WINS__)
								iNextRoomActivated = EFalse;
#endif
							}
						}
#if !defined(__WINS__)
					}
				}
				else
				{
					// We want to change to a different room than last time. That's bad. Cancel and 
					// start from the beginning.
					iNumSuccessiveRoomChangeApplications = 1;
					iWantToChangeToRoomId = curChangeRoomId;
				}
			}
			if (returnRoomId == NO_ROOM)
			{
				// We were not allowed to change to a new room. Return the previous room id.
				returnRoomId = iRoomIdOfLastCheck;
			}
#endif
		}
		else
		{
			// No matter what, this time we didn't want to change the room. Therefore, reset the
			// counter which tells us how many times we wanted to change the room (in a row).
			iNumSuccessiveRoomChangeApplications = 0;
			iWantToChangeToRoomId = NO_ROOM;
		}
		
	}

	iJustStartedGame = EFalse;

	return returnRoomId;

}

//------------------------------------------------------------------------------
TInt CJourney2Location::IsCellIdKnown(const TUint aCellId)
{
	TInt returnRoomId = NO_ROOM;
	if (iNumAssignedRooms > 0 && aCellId != CELLID_NOT_ASSIGNED)
	{
		for (TInt i=0; i<iNumAssignedRooms; i++)
		{
			if (iRoomCellInfos[i].iCellId == aCellId || iRoomCellInfos[i].iCellId2 == aCellId || iRoomCellInfos[i].iCellId3 == aCellId)
			{
				returnRoomId = iRoomCellInfos[i].iRoomId;
				break;
			}
		}
	}
	return returnRoomId;
	
}

//------------------------------------------------------------------------------
TInt CJourney2Location::GetLastRoomId()
{
	return iRoomIdOfLastCheck;
}


//------------------------------------------------------------------------------
TUint CJourney2Location::GetCellIdL( void )
{
    TInt cellId = CELLID_NOT_ASSIGNED;
    
#if defined(__WINS__)
    // --------------------------------------
    // Windows
	cellId = iUseCellId;
#else

    if (iTelServerOpen)
    {
#if defined(__UIQ__)
        // --------------------------------------
        // UIQ
		/*TRequestStatus tempStatus;
		tempStatus = KRequestPending;
		RMobilePhone::TMobilePhoneLocationAreaV1 locArea;
		RMobilePhone::TMobilePhoneNetworkInfoV1 pkgData;
		TPckg<RMobilePhone::TMobilePhoneNetworkInfoV1Pckg> thePackage(pkgData);
		iPhone.GetCurrentNetwork(tempStatus, thePackage, locArea);
		User::WaitForRequest(tempStatus);*/

        TRequestStatus tempStatus = KRequestPending;
        RMobilePhone::TMobilePhoneNetworkInfoV1 networkInfo;
        RMobilePhone::TMobilePhoneNetworkInfoV1Pckg networkInfoPckg(networkInfo);
        RMobilePhone::TMobilePhoneLocationAreaV1 locationArea;
        iPhone.GetCurrentNetwork(tempStatus, networkInfoPckg, locationArea);
        User::WaitForRequest(tempStatus);

        // The location area is only valid if the request was successful
        if (tempStatus.Int() != KErrNone)
            return CELLID_NOT_ASSIGNED;

        //iLocationAreaCode = locationArea.iLocationAreaCode;
        cellId = locationArea.iCellId;
        
        //cellId = 1;
#else
        // --------------------------------------
        // S60
        MBasicGsmPhoneNetwork::TCurrentNetworkInfo ni;
        TInt ret = iPhone.GetCurrentNetworkInfo( ni );
        // No network at the moment. Keep the connection open to be able to
        // find the location again as soon as the phone is back in the network.
        if ( ret != KErrNone )
            return CELLID_NOT_ASSIGNED;
        cellId = ni.iCellId;
#endif
        /*_LIT(message,"ID: %u");
        TBuf<15> tempText;
        tempText.Format(message, cellId);
        CEikonEnv::Static()->InfoMsg(tempText);*/
        //CEikonEnv::Static()->AlertWin(tempText);
    }
#endif
    return cellId;

}

//------------------------------------------------------------------------------
void CJourney2Location::OpenTelServerL( void )
{
    if (!iTelServerOpen)
    {
//#ifndef __WINS__
        iTelServerOpen = EFalse;
        User::LeaveIfError( iTelServer.Connect() );

#ifdef __UIQ__
        CleanupClosePushL(iTelServer); // PUSH
        CCommsDatabase* const db = CCommsDatabase::NewL(EDatabaseTypeUnspecified);
        CleanupStack::PushL(db); // PUSH
        TUint32 modemId = 0;
        db->GetGlobalSettingL(TPtrC(MODEM_PHONE_SERVICES_SMS), modemId); //Find the modem bearer for phone and SMS service.

        CCommsDbTableView* const view = db->OpenViewMatchingUintLC(TPtrC(MODEM), TPtrC(COMMDB_ID), modemId); // PUSH
        TInt err = view->GotoFirstRecord();
        User::LeaveIfError(err);
        //TFileName tsyName;
        view->ReadTextL(TPtrC(MODEM_TSY_NAME), iTsyName);
        CleanupStack::PopAndDestroy(2, db); // view & db
        CleanupStack::Pop(); // iTelServer
#endif
        
        // Load the profile of the phone
#ifdef __UIQ__
        TInt returnCode = iTelServer.LoadPhoneModule( iTsyName );
#else
        TInt returnCode = iTelServer.LoadPhoneModule( KTsyName );
#endif
        if ( returnCode != KErrNone )
        {
            iTelServer.Close();
            User::Leave( returnCode );
        }

        // Get the phone name
        RTelServer::TPhoneInfo phoneInfo;
        returnCode = iTelServer.GetPhoneInfo( 0, phoneInfo );
        if ( returnCode != KErrNone )
        {
#ifdef __UIQ__
            iTelServer.UnloadPhoneModule( iTsyName );
#else
            iTelServer.UnloadPhoneModule( KTsyName );
#endif
            iTelServer.Close();
            User::Leave( returnCode );
        }

        // Open the phone by name
        returnCode = iPhone.Open( iTelServer, phoneInfo.iName );
        if ( returnCode != KErrNone )
        {
#ifdef __UIQ__
            iTelServer.UnloadPhoneModule( iTsyName );
#else
            iTelServer.UnloadPhoneModule( KTsyName );
#endif
            iTelServer.Close();
            User::Leave( returnCode );
        }

        if ( returnCode == KErrNone )
            iTelServerOpen = ETrue;
//#endif
    }
}

//------------------------------------------------------------------------------
void CJourney2Location::CloseTelServer( void )
{
  if ( iTelServerOpen )
  {
    iTelServerOpen = EFalse;
    iPhone.Close();
#ifdef __UIQ__
    iTelServer.UnloadPhoneModule( iTsyName );
#else
    iTelServer.UnloadPhoneModule( KTsyName );
#endif
    iTelServer.Close();
  }
}

//------------------------------------------------------------------------------
void CJourney2Location::ExternalizeL(RWriteStream& aStream) const
{
	// Note: iPrevRoomChangeAtTime doesn't need to be saved. When continuing a game,
	// the user should instantly be in the area where he is really located.
	aStream.WriteInt32L(iNumAssignedRooms);
    aStream.WriteUint32L((iFoundNewRoomAtTime.Int64()).Low());
    aStream.WriteUint32L((iFoundNewRoomAtTime.Int64()).High());
    aStream.WriteInt32L(iRoomIdOfLastCheck);
	aStream.WriteInt32L((iNextRoomActivated ? 1 : 0));

    // Write the contents of the iCelInfos-array to the file-stream 
	TInt i, count;
	count = iRoomCellInfos.Count();
    aStream.WriteInt32L(count);
    for (i=0; i < count; i++)
        aStream << iRoomCellInfos[i];
}


//------------------------------------------------------------------------------
void CJourney2Location::InternalizeL(RReadStream& aStream)
{
	// Start loading the settings
    iNumAssignedRooms = aStream.ReadInt32L();
    // Read the two parts one after the other, as the order in which
    // function arguments are evaluated is not defined.
    TUint32 timeLow = aStream.ReadUint32L();
    TUint32 timeHigh = aStream.ReadUint32L();
    iFoundNewRoomAtTime = TInt64(timeHigh, timeLow);
    iRoomIdOfLastCheck = aStream.ReadInt32L();
    iNextRoomActivated = (aStream.ReadInt32L() == 1);

	iRoomCellInfos.Close();
	TInt i, count;
	count = aStream.ReadInt32L();
    // Read the values from the file and fill the array with it
    for (i=0; i < count; i++)
    {
		TRoomCellInfo curCellInfo;
		aStream >> curCellInfo;
        User::LeaveIfError(iRoomCellInfos.Append(curCellInfo));
    }

	// These values are used as array indices
	if (count < NUM_ROOMS || iNumAssignedRooms < 0 || iNumAssignedRooms > NUM_ROOMS ||
		(iRoomIdOfLastCheck != NO_ROOM && (iRoomIdOfLastCheck < 1 || iRoomIdOfLastCheck > NUM_ROOMS)))
		User::Leave(KErrCorrupt);

	// When loading a new game, the new room should be valid immediately
	iNumSuccessiveRoomChangeApplications = MIN_ROOM_CHANGE_SUCCESSION;
	iWantToChangeToRoomId = 1;
	iJustStartedGame = ETrue;

}

