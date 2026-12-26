/*
* ============================================================================
*  Name     : CJourney2Engine from Journey2Engine.cpp
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Version  : 1.00
*  Copyright: Schlabo Systems 2004
* ============================================================================
*/

#include "Journey2Engine.h"

//#define KTextColor          TRgb(255, 241, 19)

//------------------------------------------------------------------------------
CJourney2Engine* CJourney2Engine::NewL(CJourney2CGame* aOwningControl, TJourney2SharedData& aSharedData)
{
	CJourney2Engine* self = new (ELeave) CJourney2Engine(aOwningControl, aSharedData);
	CleanupStack::PushL(self);
	self->ConstructL();
    CleanupStack::Pop();        // self
	return self;
}

// Constructor
//------------------------------------------------------------------------------
CJourney2Engine::CJourney2Engine(CJourney2CGame* aOwningControl, TJourney2SharedData& aSharedData):
	iRegistered(EFalse),
	iCallInProgress(EFalse),
    iOwningControl(aOwningControl),
	iCurUseWithFailTextResId(0),
	iActiveCutsceneId(NO_OBJ),
	iLocationSearchActive(ETrue),
	iSharedData(aSharedData)
{
}

//------------------------------------------------------------------------------
void CJourney2Engine::ConstructL()
{
    // Connect to the file server and create the directory if needed
    User::LeaveIfError(iFileServerSession.Connect());
    //iFileServerSession.MkDirAll(KProgressFilename);

    // Initialize story
    iStory = new (ELeave) CJourney2Story();
	iStory->ConstructL();

	iWorld = new (ELeave) CAWorld();
	iInventory = new (ELeave) CAInventory();

	iIcons = new (ELeave) CAIcons(iInventory, iSharedData);
	iIcons->ConstructL();
	//iIcons->ImportRoom(iWorld->GetRoom(EId_Room_Bureau));
	//iIcons->RefreshInventory();
	
	iCurrentRoomId = NO_ROOM;

    // Init location-engine
    iLocation = CJourney2Location::NewL();
    iLocation->OpenTelServerL();

    iPeriodicTimer = NULL;
    iJustStartedGame = EFalse;
}

// Destructor
//------------------------------------------------------------------------------
CJourney2Engine::~CJourney2Engine()
{
    // In case the timer is currently running, remove it
    StopTimer();

    iFileServerSession.Close();
    if (iLocation)
        iLocation->CloseTelServer();
    DELETE_AND_NULLZ(iLocation);
    DELETE_AND_NULLZ(iStory);

	DELETE_AND_NULLZ(iWorld);
	DELETE_AND_NULLZ(iInventory);
	DELETE_AND_NULLZ(iIcons);
}

//------------------------------------------------------------------------------
void CJourney2Engine::StartNewGameL()
{
	iStory->CreateRoomsL(*iWorld);
	iStory->CreateCutscenesL(*iWorld);
	iStory->CreateObjectsL(*iWorld);
	iStory->CreateInventoryL(*iInventory);
	
    StartTimerL();
    iJustStartedGame = ETrue;
	
	// Auto-Save game. Also start the game if saving is not possible (e.g. disk full).
	TRAPD(saveError, SaveGameProgressL());
}

//------------------------------------------------------------------------------
void CJourney2Engine::ContinueGameL()
{
	TRAPD(loadError, LoadGameProgressL());

	if (loadError == KErrNotFound || loadError == KErrPathNotFound ||
		loadError == KErrCorrupt || loadError == KErrEof)
	{
		// There is no saved game, or it is damaged or from another version.
		// Remove what has already been loaded and start a new game.
		ResetGameProgressL();
        StartNewGameL();
	}
	else
	{
		// For all other errors (e.g. out of memory), keep the saved game.
		User::LeaveIfError(loadError);
		StartTimerL();
		iJustStartedGame = ETrue;
	}
}

//------------------------------------------------------------------------------
void CJourney2Engine::ResetGameProgressL()
{
	iCurUseWithFailTextResId = 0;
	iActiveCutsceneId = NO_OBJ;
	iLocationSearchActive = ETrue;

	CAWorld* newWorld = new (ELeave) CAWorld();
	delete iWorld;
	iWorld = newWorld;

	// Do not recreate the inventory, as the icons have a pointer to it.
	iInventory->Reset();
	iLocation->ResetL();
}

//------------------------------------------------------------------------------
void CJourney2Engine::UpdateScreenL(TInt aCurrentRoomId)
{
	TBool redrawScreen = EFalse;
	if (iJustStartedGame && aCurrentRoomId != NO_ROOM) // && iActiveCutsceneId == NO_OBJ)
		iJustStartedGame = EFalse;

	if (!iRegistered && aCurrentRoomId > 3)
	{
		// Only set everything if it's not already set.
		if (iOwningControl->GetLocationText() != R_REG_06)	// R_REG_06 == R_DEMO_END_TITLE
		{
			// Player with demo is not allowed to play through more than three rooms
			iOwningControl->SetLocationText(R_REG_06);
			iOwningControl->UpdateTextL(R_REG_07, EFalse);	// == R_DEMO_END
			iOwningControl->SetStoryPicL(EBmp_Register_19);
			iIcons->SetIconsActivated(EFalse);
			// TODO: Deactivate location change?
			redrawScreen = ETrue;
		}
	}
	else if (!iJustStartedGame)
	{
		TInt picId = NO_PIC;
		TInt displayTextResId = NO_TEXT;
		if (iActiveCutsceneId != NO_OBJ)
		{
			// A cutscene is active
			iWorld->GetCurrentCutsceneElement(iActiveCutsceneId, displayTextResId, picId);
			// No location name is assigned (restarting game with active cutscene):
			// Assign one, even with the risk that it's no longer the room that
			// the cutscene belongs to. But better than if nothing is here (and will
			// not be added until the next real room change).
			if (iOwningControl->GetLocationText() == NO_TEXT)
			{
				CARoom* newRoom = iWorld->GetRoom(aCurrentRoomId);
				if (newRoom)
					iOwningControl->SetLocationText(newRoom->iNameResId);

			}
			redrawScreen = ETrue;
		}
		else if (aCurrentRoomId != iCurrentRoomId && aCurrentRoomId != NO_ROOM)
		{
			// User has moved to a new room!
			CARoom* newRoom = iWorld->GetRoom(aCurrentRoomId);
			if (newRoom)
			{
				iIcons->ClosePopUp();
				iCurrentRoomId = aCurrentRoomId;
				// Check if the enter room actions of its current state have already been executed
				CARoomState* newRoomState = newRoom->GetCurRoomState();
				if (!newRoomState->iEnterRoomActionsAlreadyExecuted)
				{
					HandleActionsL(newRoomState->GetNumEnterActions(), newRoomState->GetEnterActions());
					newRoomState->iEnterRoomActionsAlreadyExecuted = ETrue;
				}
				TInt enterTextResId;
				TInt descTextResId;
				newRoom->GetLatestRoomInfo(descTextResId, enterTextResId, picId);
				
				// Set the main story text to the enter text of this room
				displayTextResId = (enterTextResId == NO_TEXT) ? descTextResId : enterTextResId;

				// Set the location text to the name of this room.
				iOwningControl->SetLocationText(newRoom->iNameResId);

				// Import the new room to the UI.
				iIcons->ImportRoom(newRoom);
				// The room enter actions might have changed something in the inventory.
				iIcons->RefreshInventoryL();
				redrawScreen = ETrue;

				// Auto-Save game. If this fails, still update the screen.
				TRAPD(saveError, SaveGameProgressL());

				// Play sound file
				if (!iCallInProgress)
					iOwningControl->iSoundManager->PlayL(iCurrentRoomId);
			}
		}/* else {
			// Stayed in the same room, but the room state might have been updated and a new picture
			// might be associated with the new state.
			TInt notImportantHere;
			CARoom* curRoom = iWorld->GetRoom(iCurrentRoomId);
			curRoom->GetLatestRoomInfo(notImportantHere, notImportantHere, picId);
			// ->>> Is now handled directly by the action!
		}*/

		// Update text
		if (redrawScreen && displayTextResId != NO_TEXT)
			iOwningControl->UpdateTextL(displayTextResId, EFalse);
		
		// Update the picture
		if (picId != NO_PIC)
			// Send the picture id to the control and determine if this picture has already been displayed
			// before. If not, update the screen in any case.
			if (iOwningControl->SetStoryPicL(picId))
				redrawScreen = ETrue;
	}

	if (iJustStartedGame)
	{
        iOwningControl->UpdateTextL(iStory->iNoNetTextRes, EFalse);
		redrawScreen = ETrue;
	}

	if (redrawScreen)
		iOwningControl->ForceRedraw();


}



//------------------------------------------------------------------------------
void CJourney2Engine::StartTimerL()
{
    // tickInterval in microseconds: 5000000 equals to 5 seconds
#if defined (__WINS__)
    const TTimeIntervalMicroSeconds32 KTickInterval = 2000000;
#else
    const TTimeIntervalMicroSeconds32 KTickInterval = 5000000;
#endif
    // Delay for the first start of the timer (has to be >0 )
    const TTimeIntervalMicroSeconds32 KTickFirstDelay = 10;
    iPeriodicTimer = CPeriodic::NewL(CActive::EPriorityLow);
    iPeriodicTimer->Start(KTickFirstDelay, KTickInterval, TCallBack(TimerCallBackL, this));
}

//------------------------------------------------------------------------------
void CJourney2Engine::StopTimer()
{
    if (iPeriodicTimer)
    {
        iPeriodicTimer->Cancel();
        DELETE_AND_NULLZ(iPeriodicTimer);
    }
}

//------------------------------------------------------------------------------
TInt CJourney2Engine::TimerCallBackL(TAny* aObject)
{
    // Call non-static method
    return ((CJourney2Engine*)aObject)->DoCallBackL();
    
}

//------------------------------------------------------------------------------
TInt CJourney2Engine::DoCallBackL()
{
	// While a picture is being loaded, the active scheduler is running and executes
	// this timer as well. Don't change the room before loading is finished.
	if (iOwningControl->IsLoadingStoryPic())
		return ETrue;

	if (iLocationSearchActive || iJustStartedGame)
	{
		TInt curRoomId = NO_ROOM;
		TRAPD(locationError, curRoomId = iLocation->DoLocationCheckL());
		TRAPD(error, UpdateScreenL(curRoomId));
	}

	// Refresh back light if activated
	if (iSharedData.iSettings.iBackLightOn)
    {
#ifdef __UIQ__
        TRawEvent    event;
        event.Set(TRawEvent::EActive);
        UserSvr::AddEvent(event); 
#else
		User::ResetInactivityTime();
#endif
    }

    return ETrue;
}


//------------------------------------------------------------------------------
void CJourney2Engine::NextCutsceneL()
{
    // Cutscene is active, so check if a joystick press takes the user to
	// the next part of it, or if it's the end of the cutscene (or of the game?)
	if (iWorld->NextCutsceneElement(iActiveCutsceneId))
	{
		// Cutscene has another part
		UpdateScreenL(NO_ROOM);
	}
	else
	{
		if (iWorld->IsCutsceneLastOne(iActiveCutsceneId))
		{
			// Played through the game - delete savegame and return to menu
			DeleteGameProgress();
			CEikonEnv::Static()->EikAppUi()->HandleCommandL(EJourney2CmdReturnToMenu);
		} else {
			// End of cutscene
			iIcons->SetIconsActivated(ETrue);
			iLocationSearchActive = ETrue;
			iActiveCutsceneId = NO_OBJ;
			if (iCurrentRoomId == NO_ROOM)
            {
				// This is the case when the user restarts the game
				// in the middle of a cutscene. In all other cases,
				// an additional check doesn't harm anyone
				DoCallBackL();
            }
		}
	}
}

//------------------------------------------------------------------------------
void CJourney2Engine::HandleObjectSelectionL(TInt aObjId)
{
    if (aObjId != NO_OBJ)
	{
		// An item was selected!
		//TInt objId = iIcons->GetSelectedItemObjId();
		// The main icon that was selected
		TInt selectedIcon = iIcons->GetSelectedIcon();
		// The real action to do (in case of inventory, this will be
		// different to selectedIcon and specifies the action to do
		// with the inventory object.
		TInt menuAction = iIcons->GetMenuAction(aObjId);

		CARoom* curRoom = iWorld->GetRoom(iCurrentRoomId);
		if (!curRoom)
			return;
		TBool refreshUI = EFalse;
		TInt textResourceId = NO_TEXT;

		if (aObjId == CUR_ROOM && menuAction == ICON_LOOK)
		{
			// Action targetted at the room instead of an object
			TInt notImportantHere;
			curRoom->GetLatestRoomInfo(textResourceId, notImportantHere, notImportantHere);
		}
		else
		{
			TInt numActions = 0;
			RPointerArray<TAAction> actions;
			TBool hideSourceObject = EFalse;
			TInt visibilityTransferToInvObjId = NO_OBJ;
			CAObj* curObj;

			// Get the source-object that the user selected
			if (selectedIcon == ICON_INV)
				curObj = iInventory->GetObjectWithId( iIcons->GetSelectedItemObjId() );
			else
				curObj = curRoom->GetObjectWithId(aObjId);

			if (!curObj)
			{
				iIcons->ClosePopUp();
				return;
			}

			// Get info and actions
			switch (menuAction)
			{
			case ICON_USEWITH:
				{
					// Get target object id
					TInt targetObjId = aObjId;
					curObj->GetLatestUseWithInfo(targetObjId, textResourceId, hideSourceObject, numActions, actions);
					if (textResourceId == NO_TEXT)
					{
						// No special text has been defined for this combination
						// -> use a standard text
						textResourceId = R_INV_NOUSEWITH_01_00 + iCurUseWithFailTextResId;
						iCurUseWithFailTextResId ++;
						if (iCurUseWithFailTextResId >= NUM_USEWITH_FAIL)
							iCurUseWithFailTextResId = 0;
					}
				}
				break;
			case ICON_LOOK:
				curObj->GetLatestLookInfo(textResourceId, numActions, actions);
				break;
			case ICON_USE:
				curObj->GetLatestUseInfo(iCurrentRoomId, textResourceId, numActions, actions);
				break;
			case ICON_TAKE:
				curObj->GetLatestTakeInfo(textResourceId, visibilityTransferToInvObjId, numActions, actions);
				break;
			case ICON_TALK:
				curObj->GetLatestTalkInfo(textResourceId, numActions, actions);
				break;
			}
				
			
			// Handle Actions
			if (numActions > 0)
			{
				HandleActionsL(numActions, actions);
				refreshUI = ETrue;
			}
			if (visibilityTransferToInvObjId != NO_OBJ)
			{
				// Object was taken -> Shortcut version instead of 2 actions:
				// Switch visibility from current object to inventory object
				CAObj* targetObj = iInventory->GetObjectWithId(visibilityTransferToInvObjId);
				if (targetObj)
					targetObj->iVisible = ETrue;
				hideSourceObject = ETrue;
			}
			if (hideSourceObject)
			{
				curObj->iVisible = EFalse;
				refreshUI = ETrue;
			}

			// Close the menus.
		}
		iIcons->ClosePopUp();
		// Display Text
		if (textResourceId != NO_TEXT && textResourceId != STARTING_CUTSCENE)
		{
			iOwningControl->UpdateTextL(textResourceId, ETrue);
		}
		// Something in the menu has probably changed - update menu
		if (refreshUI)
		{
			iIcons->ImportRoom(curRoom);
			iIcons->RefreshInventoryL();
			UpdateScreenL(iCurrentRoomId);
		}
	}
}

//------------------------------------------------------------------------------
TBool CJourney2Engine::HandlePointerEventL(TPoint aPosition)
{
    TBool handledEvent = EFalse;
	if (iActiveCutsceneId != NO_OBJ)
	{
        // Active cutscene -> did user select continue?
        if (aPosition.iY > POPUP_SCREEN_HEIGHT)
        {
            NextCutsceneL();
            handledEvent = ETrue;
        }
    }
    else
    {
		TInt objId = iIcons->HandlePointerEvent(aPosition, handledEvent);
		HandleObjectSelectionL(objId);
        //handledEvent = (objId != NO_OBJ);
        if (iIcons->IsPopupActive() && !handledEvent)
            iIcons->HandleBack();
    }
    return handledEvent;
}

//------------------------------------------------------------------------------
void CJourney2Engine::HandleJoystickPressL()
{
	if (iActiveCutsceneId != NO_OBJ)
	{
		NextCutsceneL();
	}
	else
	{
		if (!iIcons->IsPopupActive())
		{
			// Open the item list or a submenu
			iIcons->OpenPopUp();
		}
		else
		{
			TInt objId = iIcons->HandleJoystickPress();
			HandleObjectSelectionL(objId);
		}
	}
}


//------------------------------------------------------------------------------
void CJourney2Engine::HandleActionsL(TInt aNumActions, RPointerArray<TAAction> aActions)
{
	for (TInt i=0; i<aNumActions; i++)
	{
		HandleActionL(aActions[i]);
	}
}

//------------------------------------------------------------------------------
void CJourney2Engine::HandleActionL(TAAction* aAction)
{
	if (aAction->iTargetType == TargetObj)
	{
		CAObj* targetObj = iWorld->GetObject(aAction->iTargetId);

		if (!targetObj)
			// The object was not found in the world -> search for it in the inventory
			targetObj = iInventory->GetObjectWithId(aAction->iTargetId);

		if (targetObj)
		{
			switch (aAction->iActionType)
			{
			case iChangeState:
				{
					if (aAction->iChangeTo == INC_STATE)
						targetObj->IncObjectState();
					else
						targetObj->SetObjectState(aAction->iChangeTo);

					break;
				}
			case iChangeNameResId:
				{
					targetObj->iNameResId = aAction->iChangeTo;
					break;
				}
			case iChangeVisibility:
				{
					targetObj->iVisible = aAction->iChangeTo;
					break;
				}
			}
		}
	}
	else if (aAction->iTargetType == TargetRoom)
	{
		// The action targets a room
		CARoom* targetRoom = iWorld->GetRoom(aAction->iTargetId);

		if (targetRoom)
		{
			switch (aAction->iActionType)
			{
			case iChangeState:
				{
					TInt notImportantHere;
					TInt oldPicId = NO_PIC;
					if (targetRoom->iId == iCurrentRoomId)
					{
						// Get current pic id if we're changing the active room
						targetRoom->GetLatestRoomInfo(notImportantHere, notImportantHere, oldPicId);
					}
					targetRoom->SetRoomState(aAction->iChangeTo);
					if (targetRoom->iId == iCurrentRoomId)
					{
						// Changing state of currently active room
						TInt newPicId = NO_PIC;
						targetRoom->GetLatestRoomInfo(notImportantHere, notImportantHere, newPicId);
						if (oldPicId != newPicId)
						{
							// Picture was changed
							iOwningControl->SetStoryPicL(newPicId);
						}
					}
					break;
				}
			case iChangeNameResId:
				{
					targetRoom->iNameResId = aAction->iChangeTo;
					// If user is currently in the room of which the name was changed,
					// tell the control to update it.
					if (targetRoom->iId == iCurrentRoomId)
						iOwningControl->SetLocationText(aAction->iChangeTo);
					break;
				}
			case iChangeVisibility:
				{
					if (targetRoom->iVisible != aAction->iChangeTo)
					{
						targetRoom->iVisible = aAction->iChangeTo;
						if (aAction->iChangeTo == ROOM_VISIBLE)
							// A new room is active - make it possible that it's found by the location engine
							iLocation->ActivateNextRoom();
					}
				}
			}

		}

	}
	else if (aAction->iTargetType == TargetCutscene)
	{
		if (aAction->iActionType == iStartCutscene)
		{
			// Disable the icons of the current room
			iIcons->SetIconsActivated(EFalse);
			iWorld->ResetCutscene(aAction->iTargetId);
			iLocationSearchActive = EFalse;
			iActiveCutsceneId = aAction->iTargetId;
		}
	}
}


//------------------------------------------------------------------------------
TBool CJourney2Engine::IsCutsceneActive()
{
	return (iActiveCutsceneId != NO_OBJ);
}

//------------------------------------------------------------------------------
void CJourney2Engine::DeleteGameProgress()
{
    /*TFileName fullName;
    NJourney2Functions::AppendFullPath(KProgressFilename, fullName);*/
	TFileName fullName = iSharedData.iCommInterface->GetProgressFilename();

    iFileServerSession.Delete(fullName);
}

//------------------------------------------------------------------------------
void CJourney2Engine::SaveGameProgressL()
{
	TFileName fullName = iSharedData.iCommInterface->GetProgressFilename();
	iFileServerSession.MkDirAll(fullName);

	// --- Check free storage space
	// Convert drive name to drive number
	TInt err = KErrNone;
	
	/*TBuf<1> driveLetter = fullName.Left(1);
	TChar driveLetterChar(*driveLetter.Ptr());*/
	TChar driveLetterChar(*fullName.Ptr());

	TInt driveNumber = -1;
	err = iFileServerSession.CharToDrive(driveLetterChar, driveNumber);

	// Check available free disk space
	if (err == KErrNone && driveNumber > -1)
	{
		TVolumeInfo volumeInfo;
		err = iFileServerSession.Volume(volumeInfo, driveNumber);

		if (err == KErrNone && volumeInfo.iFree < 50000)
			User::Leave(KErrDiskFull);

		User::LeaveIfError(err);
	}

	// --- Save game progress
	// Write to a temporary file first and only replace the previous saved game when
	// everything worked. Otherwise, it would be lost if the battery runs out while saving.
	_LIT(KTempFileExtension, ".tmp");
	HBufC* tempName = HBufC::NewLC(fullName.Length() + 4);
	TPtr tempNameDes(tempName->Des());
	tempNameDes.Copy(fullName);
	tempNameDes.Append(KTempFileExtension);

	TRAP(err, WriteGameProgressL(*tempName));
	if (err == KErrNone)
		err = iFileServerSession.Replace(*tempName, fullName);
	if (err != KErrNone)
		iFileServerSession.Delete(*tempName);

    CleanupStack::PopAndDestroy();	// tempName
	User::LeaveIfError(err);
}

//------------------------------------------------------------------------------
void CJourney2Engine::WriteGameProgressL(const TDesC& aFileName)
{
    // Create a direct file store that will contain the game progress
    CFileStore* store = CDirectFileStore::ReplaceLC(iFileServerSession, aFileName, EFileWrite);
    store->SetTypeL(KDirectFileStoreLayoutUid);

    // Create the stream
    RStoreWriteStream stream;
    TStreamId id = stream.CreateLC(*store);

	// Write adventure engine version number
	stream.WriteInt32L(ADVENTUREENGINE_FILE_VERSION_NUMBER);
    // Write game progress
    stream.WriteInt32L(iCurUseWithFailTextResId);
    stream.WriteInt32L(iActiveCutsceneId);
	stream.WriteInt32L((iLocationSearchActive ? 1 : 0));

    // Then write the location-data
	iWorld->ExternalizeL(stream);
    iLocation->ExternalizeL(stream);
	iInventory->ExternalizeL(stream);

    // Commit the changes to the stream
    stream.CommitL();
    CleanupStack::PopAndDestroy();	// stream

    // Set the stream in the store and commit the store
    store->SetRootL(id);
    store->CommitL();
    CleanupStack::PopAndDestroy();	// store
}

//------------------------------------------------------------------------------
void CJourney2Engine::LoadGameProgressL()
{
	TFileName fullName = iSharedData.iCommInterface->GetProgressFilename();

    CFileStore* store = CDirectFileStore::OpenLC(iFileServerSession, fullName, EFileRead);

    // Open the data stream inside the store
    RStoreReadStream stream;
    stream.OpenLC(*store, store->Root());

    // Read all the data
	TInt versionNumber = stream.ReadInt32L();		// Not needed here.
	if (versionNumber != ADVENTUREENGINE_FILE_VERSION_NUMBER)
		User::Leave(KErrCorrupt);

    iCurUseWithFailTextResId = stream.ReadInt32L();
    iActiveCutsceneId = stream.ReadInt32L();
    iLocationSearchActive = (stream.ReadInt32L() == 1);

	iWorld->InternalizeL(stream);
	iLocation->InternalizeL(stream);
	iInventory->InternalizeL(stream);
	iWorld->Finalize();

    // Delete all the remaining stuff on the cleanup stack
    // (store, stream)
    CleanupStack::PopAndDestroy(2);
}


//------------------------------------------------------------------------------
TBool CJourney2Engine::GameProgressFileExists()
{
	// Only return true if the file exists, can be read and has the correct version.
	TBool returnVar = EFalse;
	TRAPD(err, returnVar = CheckProgressFileVersionL());
	if (err != KErrNone)
		returnVar = EFalse;

	return returnVar;
}


//------------------------------------------------------------------------------
TBool CJourney2Engine::CheckProgressFileVersionL()
{
	TFileName fullName = iSharedData.iCommInterface->GetProgressFilename();

    CFileStore* store = CDirectFileStore::OpenLC(iFileServerSession, fullName, EFileRead);

    // Open the data stream inside the store
    RStoreReadStream stream;
    stream.OpenLC(*store, store->Root());

    // Read file version
    TInt fileVersion = stream.ReadInt32L();

    // Delete all the remaining stuff on the cleanup stack
    // (store, stream)
    CleanupStack::PopAndDestroy(2);

	return (fileVersion == ADVENTUREENGINE_FILE_VERSION_NUMBER);
}

