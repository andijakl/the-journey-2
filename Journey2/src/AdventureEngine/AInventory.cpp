#include "AInventory.h"

// Constructor
//------------------------------------------------------------------------------
CAInventory::CAInventory()
{
}

//------------------------------------------------------------------------------
void CAInventory::ConstructL()
{
}

// Destructor
//------------------------------------------------------------------------------
CAInventory::~CAInventory()
{
	iObjects.ResetAndDestroy();
	iObjects.Close();
}


//------------------------------------------------------------------------------
void CAInventory::AddObjectL(CAObj* aNewObject)
{
	NJourney2Functions::AppendOwnedL(iObjects, aNewObject);
}

//------------------------------------------------------------------------------
void CAInventory::Reset()
{
	iObjects.ResetAndDestroy();
}

//------------------------------------------------------------------------------
CAObj* CAInventory::GetObject(TInt aNum)
{
	return iObjects[aNum];
}

//------------------------------------------------------------------------------
TInt CAInventory::GetNumOfObjects()
{
	return iObjects.Count();
}

//------------------------------------------------------------------------------
TInt CAInventory::GetNumOfVisibleObjects()
{
	TInt numOfVisibleObjects = 0;
	TInt totalNumOfObjs = iObjects.Count();
	for (TInt i=0; i<totalNumOfObjs; i++)
	{
		if (iObjects[i]->IsVisible())
			numOfVisibleObjects ++;
	}
	return numOfVisibleObjects;
}

//------------------------------------------------------------------------------
TInt CAInventory::FindObjectWithId(TInt aId)
{
	TInt numOfObject = -1;
	TInt totalNumOfObjs = iObjects.Count();
	for (TInt i=0; i<totalNumOfObjs; i++)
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
CAObj* CAInventory::GetObjectWithId(TInt aId)
{
	TInt totalNumOfObjs = iObjects.Count();
	for (TInt i=0; i<totalNumOfObjs; i++)
	{
		if (iObjects[i]->iId == aId)
			return iObjects[i];
	}
	return NULL;
}

//------------------------------------------------------------------------------
void CAInventory::ExternalizeL(RWriteStream& aStream) const
{
	NJourney2Functions::WriteArrayToFileL(aStream, iObjects);
}

//------------------------------------------------------------------------------
void CAInventory::InternalizeL(RReadStream& aStream)
{
	iObjects.ResetAndDestroy();
	NJourney2Functions::ReadFileToArrayL<RPointerArray<CAObj>, CAObj>(aStream, iObjects);
}

// End of file.
