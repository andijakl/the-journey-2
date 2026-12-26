#include "ARoom.h"

// Constructor
//-----------------------------------------------------------------------------
CARoom::CARoom()
{}

CARoom::CARoom(TInt aId, TInt aNameResId, TInt aVisible)
:
    iId(aId),
    iNameResId(aNameResId),
	iVisible(aVisible)
{
	iCurRoomStateNum = -1;
}

//------------------------------------------------------------------------------
void CARoom::ConstructL()
{
}

// Destructor
//------------------------------------------------------------------------------
CARoom::~CARoom()
{
	iRoomStates.ResetAndDestroy();
	iRoomStates.Close();

	iObjects.ResetAndDestroy();
	iObjects.Close();
}

//------------------------------------------------------------------------------
void CARoom::AddRoomStateL(CARoomState* CARoomState)
{
	NJourney2Functions::AppendOwnedL(iRoomStates, CARoomState);
	if (iCurRoomStateNum < 0)
		iCurRoomStateNum = 0;
}

//------------------------------------------------------------------------------
void CARoom::Finalize(void)
{
	TInt i;

	iRoomStates.Compress();
	for (i=0; i<iRoomStates.Count(); i++)
		iRoomStates[i]->Finalize();

	iObjects.Compress();
	for (i=0; i<iObjects.Count(); i++)
		iObjects[i]->Finalize();
}

//------------------------------------------------------------------------------
CARoomState* CARoom::GetCurRoomState()
{
	return iRoomStates[iCurRoomStateNum];
}

//------------------------------------------------------------------------------
void CARoom::GetLatestRoomInfo(TInt& aDescResId, TInt& CARoomStateEnterTextResId, TInt& aPicId)
{
	aDescResId = NO_TEXT;
	CARoomStateEnterTextResId = NO_TEXT;
	aPicId = NO_PIC;
	TBool descAssigned = EFalse;
	TBool enterTextAssigned = EFalse;
	TBool picIdAssigned = EFalse;
	for (TInt i=iCurRoomStateNum; i>=0; i--)
	{
		if (!descAssigned  && iRoomStates[i]->iDescResId != TAKE_FROM_PREV)
		{
			aDescResId = iRoomStates[i]->iDescResId;
			descAssigned = ETrue;
		}
		if (!enterTextAssigned  && iRoomStates[i]->iRoomStateEnterTextResId != TAKE_FROM_PREV)
		{
			CARoomStateEnterTextResId = iRoomStates[i]->iRoomStateEnterTextResId;
			enterTextAssigned = ETrue;
		}
		if (!picIdAssigned && iRoomStates[i]->iPicId != TAKE_FROM_PREV)
		{
			aPicId = iRoomStates[i]->iPicId;
			picIdAssigned = ETrue;
		}
		if (descAssigned && enterTextAssigned && picIdAssigned)
			break;
	}
}

//------------------------------------------------------------------------------
void CARoom::SetRoomState(TInt aNewRoomStateNum)
{
	if (iRoomStates.Count() > aNewRoomStateNum)
	{
		iCurRoomStateNum = aNewRoomStateNum;
	}
}

//------------------------------------------------------------------------------
void CARoom::IncRoomState(void)
{
	if (iRoomStates.Count() > (iCurRoomStateNum + 1))
	{
		iCurRoomStateNum++;
	}
}


//------------------------------------------------------------------------------
void CARoom::AddObjectL(CAObj* aNewObject)
{
	NJourney2Functions::AppendOwnedL(iObjects, aNewObject);
}

//------------------------------------------------------------------------------
CAObj* CARoom::GetObject(TInt aNum)
{
	return iObjects[aNum];
}

//------------------------------------------------------------------------------
TInt CARoom::GetNumOfObjects()
{
	return iObjects.Count();
}

//------------------------------------------------------------------------------
TInt CARoom::GetNumOfVisibleObjectsWithType(eType aObjType)
{
	TInt numOfObjects = 0;
	for (TInt i=0; i<iObjects.Count(); i++)
	{
		if (iObjects[i]->iType == aObjType && iObjects[i]->IsVisible())
			numOfObjects++;
	}
	return numOfObjects;
}

//------------------------------------------------------------------------------
TInt CARoom::FindObjectWithId(TInt aId)
{
	TInt numOfObject = NO_OBJ;
	for (TInt i=0; i<iObjects.Count(); i++)
	{
		if (iObjects[i]->iId == aId)
		{
			numOfObject = i;
			break;
		}

	}
	return numOfObject;
}

//------------------------------------------------------------------------------
CAObj* CARoom::GetObjectWithId(TInt aId)
{
	for (TInt i=0; i<iObjects.Count(); i++)
	{
		if (iObjects[i]->iId == aId)
		{
			return iObjects[i];
		}
	}
	return NULL;

}

//------------------------------------------------------------------------------
void CARoom::ExternalizeL(RWriteStream& aStream) const
{
    aStream.WriteInt32L(iId);
    aStream.WriteInt32L(iNameResId);
    aStream.WriteInt32L(iVisible);
    aStream.WriteInt32L(iCurRoomStateNum);

	NJourney2Functions::WriteArrayToFileL(aStream, iRoomStates);
	NJourney2Functions::WriteArrayToFileL(aStream, iObjects);
}

//------------------------------------------------------------------------------
void CARoom::InternalizeL(RReadStream& aStream)
{
    iId = aStream.ReadInt32L();
    iNameResId = aStream.ReadInt32L();
    iVisible = aStream.ReadInt32L();
    iCurRoomStateNum = aStream.ReadInt32L();
	
	NJourney2Functions::ReadFileToArrayL<RPointerArray<CARoomState>, CARoomState>(aStream, iRoomStates);
	if (iCurRoomStateNum < -1 || iCurRoomStateNum >= iRoomStates.Count())
		User::Leave(KErrCorrupt);
	NJourney2Functions::ReadFileToArrayL<RPointerArray<CAObj>, CAObj>(aStream, iObjects);
}

// End of file.
