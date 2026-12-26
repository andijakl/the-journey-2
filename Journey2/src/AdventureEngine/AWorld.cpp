#include "AWorld.h"

// Constructor
//------------------------------------------------------------------------------
CAWorld::CAWorld()
{
}

//------------------------------------------------------------------------------
void CAWorld::ConstructL()
{
}

// Destructor
//------------------------------------------------------------------------------
CAWorld::~CAWorld()
{
	iRooms.ResetAndDestroy();
	iRooms.Close();
	iCutscenes.ResetAndDestroy();
	iCutscenes.Close();
}

//------------------------------------------------------------------------------
void CAWorld::AddRoomL(CARoom* CARoom)
{
	NJourney2Functions::AppendOwnedL(iRooms, CARoom);
}

//------------------------------------------------------------------------------
CARoom* CAWorld::GetRoom(TInt aId)
{
	if (iRooms.Count() > 0)
	{
		for (TInt i=0;i<iRooms.Count(); i++)
		{
			if (iRooms[i]->iId == aId)
				return iRooms[i];
		}
	}
	return NULL;
}

//------------------------------------------------------------------------------
CAObj* CAWorld::GetObject(TInt aId)
{
	if (iRooms.Count() > 0)
	{
		TInt objNum = 0;
		// Search through all rooms for the object with the specified id
		for (TInt i=0;i<iRooms.Count(); i++)
		{
			objNum = iRooms[i]->FindObjectWithId(aId);
			if (objNum != NO_OBJ)
			{
				// The object was found in this room
				return iRooms[i]->GetObject(objNum);
			}
		}
	}
	return NULL;

}

//------------------------------------------------------------------------------
void CAWorld::AddCutsceneL(TInt aId, TInt aTextResId, TInt aPicId)
{
	CACutscene* newCutscene = new (ELeave) CACutscene(aId);
	NJourney2Functions::AppendOwnedL(iCutscenes, newCutscene);
	AddCutsceneElementL(aTextResId, aPicId);
}

//------------------------------------------------------------------------------
void CAWorld::AddCutsceneElementL(TInt aTextResId, TInt aPicId)
{
	iCutscenes[iCutscenes.Count()-1]->AddCutsceneElementL(aTextResId, aPicId);
}

//------------------------------------------------------------------------------
void CAWorld::ResetCutscene(TInt aId)
{
	CACutscene* curCutscene = GetCutsceneWithId(aId);
	if (curCutscene)
		curCutscene->ResetCutscene();

}

//------------------------------------------------------------------------------
void CAWorld::GetCurrentCutsceneElement(TInt aId, TInt& aTextResId, TInt& aPicId)
{
	CACutscene* curCutscene = GetCutsceneWithId(aId);
	if (curCutscene)
		curCutscene->GetCurCutsceneElement(aTextResId, aPicId);
}

//------------------------------------------------------------------------------
TBool CAWorld::NextCutsceneElement(TInt aId)
{
	CACutscene* curCutscene = GetCutsceneWithId(aId);
	if (curCutscene)
		return curCutscene->NextCutsceneElement();
	return EFalse;
}

//------------------------------------------------------------------------------
TBool CAWorld::IsCutsceneLastOne(TInt aId)
{
	// Search if a cutscene has a higher ID than the specified ID.
	// Start search from behind.
	TBool cutsceneIsLastOne = ETrue;
	for (TInt i=(iCutscenes.Count()-1); i>=0; i--)
	{
		if (iCutscenes[i]->iId > aId)
		{
			cutsceneIsLastOne = EFalse;
			break;
		}
	}
	return cutsceneIsLastOne;
}

//------------------------------------------------------------------------------
CACutscene* CAWorld::GetCutsceneWithId(TInt aId)
{
	for (TInt i=0; i<iCutscenes.Count(); i++)
	{
		if (iCutscenes[i]->iId == aId)
			return iCutscenes[i];
	}
	return NULL;
}

//------------------------------------------------------------------------------
void CAWorld::Finalize(void)
{
	TInt i;
	iRooms.Compress();
	for (i=0; i<iRooms.Count(); i++)
		iRooms[i]->Finalize();
	
	iCutscenes.Compress();
	for (i=0; i<iCutscenes.Count(); i++)
		iCutscenes[i]->Finalize();
}


//------------------------------------------------------------------------------
void CAWorld::ExternalizeL(RWriteStream& aStream) const
{
	NJourney2Functions::WriteArrayToFileL(aStream, iRooms);
	NJourney2Functions::WriteArrayToFileL(aStream, iCutscenes);
}

//------------------------------------------------------------------------------
void CAWorld::InternalizeL(RReadStream& aStream)
{
	NJourney2Functions::ReadFileToArrayL<RPointerArray<CARoom>, CARoom>(aStream, iRooms);
	NJourney2Functions::ReadFileToArrayL<RPointerArray<CACutscene>, CACutscene>(aStream, iCutscenes);
}

// End of file.
