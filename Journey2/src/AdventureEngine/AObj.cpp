#include "AObj.h"

// Constructor
//------------------------------------------------------------------------------
CAObj::CAObj()
{}

CAObj::CAObj(eType aObjectType, TInt aId, TInt aNameResId, TBool aVisible)
:
	iType(aObjectType),
	iId(aId),
	iNameResId(aNameResId),
	iVisible(aVisible)
{
	iCurObjectStateNum = -1;
}

// Destructor
//------------------------------------------------------------------------------
CAObj::~CAObj()
{
	iObjectStates.ResetAndDestroy();
	iObjectStates.Close();
}

//------------------------------------------------------------------------------
void CAObj::AddObjectStateL(CAObjState* aObjectState)
{
	NJourney2Functions::AppendOwnedL(iObjectStates, aObjectState);
	if (iCurObjectStateNum < 0)
		iCurObjectStateNum = 0;
}

//------------------------------------------------------------------------------
void CAObj::Finalize(void)
{
	iObjectStates.Compress();
	for (TInt i=0; i<iObjectStates.Count(); i++)
	{
		switch (iType)
		{
		case Takeable:
			((CAObjTakeableState*)iObjectStates[i])->Finalize();
			break;
		case Useable:
			((CAObjUseableState*)iObjectStates[i])->Finalize();
			break;
		case Inventory:
			((CAObjInventoryState*)iObjectStates[i])->Finalize();
			break;
		default:
			iObjectStates[i]->Finalize();
		}
	}
}

//------------------------------------------------------------------------------
CAObjState* CAObj::GetCurObjectState()
{
	return iObjectStates[iCurObjectStateNum];
}

//------------------------------------------------------------------------------
void CAObj::GetLatestLookInfo(TInt& aLookTextResId, TInt& aNumLookActions, RPointerArray<TAAction>& aLookActions)
{
	aLookTextResId = NO_TEXT;
	aNumLookActions = 0;
	for (TInt i=iCurObjectStateNum; i>=0; i--)
	{
		if ( iObjectStates[i]->iLookTextResId != TAKE_FROM_PREV )
		{
			aLookTextResId = iObjectStates[i]->iLookTextResId;
			aNumLookActions = iObjectStates[i]->iObjectStateLookActions.Count();
			aLookActions = iObjectStates[i]->iObjectStateLookActions;
			break;
		}
	}
}

//------------------------------------------------------------------------------
void CAObj::GetLatestUseInfo(TInt aRoomId, TInt& aUseTextResId, TInt& aNumUseActions, RPointerArray<TAAction>& aUseActions)
{
	aUseTextResId = NO_TEXT;
	aNumUseActions = 0;
	if (iType == Inventory)
	{
		// Inventory object
		for (TInt i=iCurObjectStateNum; i>=0; i--)
		{
			CAObjInventoryState* curState = (CAObjInventoryState*)iObjectStates[i];
			if ( curState->IsUseValidInRoomId(aRoomId) )
			{
				if ( curState->iUseTextResId != TAKE_FROM_PREV )
				{
					aUseTextResId = curState->iUseTextResId;
					aNumUseActions = curState->iObjectStateUseActions.Count();
					aUseActions = curState->iObjectStateUseActions;
					break;
				}
			}
			else
			{
				if ( curState->iUseFailTextResId != TAKE_FROM_PREV )
				{
					aUseTextResId = curState->iUseFailTextResId;
					aNumUseActions = 0;
					break;
				}
			}
		}
	}
	else if (iType == Useable)
	{
		// Useable object
		for (TInt i=iCurObjectStateNum; i>=0; i--)
		{
			CAObjUseableState* curState = (CAObjUseableState*)iObjectStates[i];
			if ( curState->iUseTextResId != TAKE_FROM_PREV )
			{
				aUseTextResId = curState->iUseTextResId;
				aNumUseActions = curState->iObjectStateUseActions.Count();
				aUseActions = curState->iObjectStateUseActions;
				break;
			}
		}
	}
	else if (iType == Takeable)
	{
		// Takeable object
		for (TInt i=iCurObjectStateNum; i>=0; i--)
		{
			CAObjTakeableState* curState = (CAObjTakeableState*)iObjectStates[i];
			if ( curState->iUseTextResId != TAKE_FROM_PREV )
			{
				aUseTextResId = curState->iUseTextResId;
				aNumUseActions = curState->iObjectStateUseActions.Count();
				aUseActions = curState->iObjectStateUseActions;
				break;
			}
		}
	}
}

//------------------------------------------------------------------------------
void CAObj::GetLatestTalkInfo(TInt& aTalkTextResId, TInt& aNumTalkActions, RPointerArray<TAAction>& aTalkActions)
{
	aTalkTextResId = NO_TEXT;
	aNumTalkActions = 0;
	if (iType == Person && iObjectStates.Count() > 0)
	{
		for (TInt i=iCurObjectStateNum; i>=0; i--)
		{
			CAObjPersonState* curState = (CAObjPersonState*)iObjectStates[i];
			if ( curState->iTalkTextResId != TAKE_FROM_PREV )
			{
				aTalkTextResId = curState->iTalkTextResId;
				aNumTalkActions = curState->iObjectStateTalkActions.Count();
				aTalkActions = curState->iObjectStateTalkActions;
				break;
			}
		}
	}
}

//------------------------------------------------------------------------------
void CAObj::GetLatestUseWithInfo(TInt aTargetObjId, TInt& aUseWithTextResId, TBool& aUseWithHideObj, TInt& aNumUseWithActions, RPointerArray<TAAction>& aUseWithActions)
{
	aUseWithTextResId = NO_TEXT;
	aUseWithHideObj = EFalse;
	aNumUseWithActions = 0;
	if (iType == Inventory && iObjectStates.Count() > 0)
	{
		for (TInt i=iCurObjectStateNum; i>=0; i--)
		{
			CAObjInventoryState* curState = (CAObjInventoryState*)iObjectStates[i];

			TInt useWithIndex = curState->GetUseWithIndexForObjId(aTargetObjId);
			if (useWithIndex > -1)
			{
				// Use with info for this target object is stored
				TUseWithInfo* useWithInfo = curState->GetUseWithInfo(useWithIndex);
				aUseWithTextResId = useWithInfo->iUseWithTextResId;
				if (useWithInfo->iStartActions)
				{
					// The target object is the right object and we'll maybe
					// have actions to start or hide the source object.
					aNumUseWithActions = curState->GetNumUseWithActions();
					aUseWithActions = curState->iObjectStateUseWithActions;
					aUseWithHideObj = curState->iUseWithHideObj;
				}
				break;
			}

		}

	}
	
}

//------------------------------------------------------------------------------
void CAObj::GetLatestTakeInfo(TInt& aTakeTextResId, TInt& aVisibilityTransferToInvObjId, TInt& aNumTakeActions, RPointerArray<TAAction>& aTakeActions)
{
	aTakeTextResId = NO_TEXT;
	aNumTakeActions = 0;
	aVisibilityTransferToInvObjId = NO_OBJ;
	if (iType == Takeable && iObjectStates.Count() > 0)
	{
		for (TInt i=iCurObjectStateNum; i>=0; i--)
		{
			CAObjTakeableState* curState = (CAObjTakeableState*)iObjectStates[i];
			if ( curState->iTakeTextResId != TAKE_FROM_PREV )
			{
				aTakeTextResId = curState->iTakeTextResId;
				aVisibilityTransferToInvObjId = curState->iVisibilityTransferToInvObjId;
				aNumTakeActions = curState->iObjectStateTakeActions.Count();
				aTakeActions = curState->iObjectStateTakeActions;
				break;
			}
		}
	}
}

//------------------------------------------------------------------------------
TBool CAObj::HasUseInfo(TInt aRoomId)
{
	TBool returnValue = EFalse;
	if ((iType == Useable || iType == Takeable || iType == Inventory) && iObjectStates.Count() > 0)
	{
		TInt tempTextResId = NO_TEXT;
		for (TInt i=iCurObjectStateNum; i>=0; i--)
		{
			if (iType == Useable)
				tempTextResId = ((CAObjUseableState*)iObjectStates[i])->iUseTextResId;
			else if (iType == Takeable)
				tempTextResId = ((CAObjTakeableState*)iObjectStates[i])->iUseTextResId;
			else if (iType == Inventory)
			{
				CAObjInventoryState* tempInvState = ((CAObjInventoryState*)iObjectStates[i]);
				tempTextResId = (tempInvState->iUseValidInRoomId == aRoomId) ? tempInvState->iUseTextResId : tempInvState->iUseFailTextResId;
			}

			if (tempTextResId == NO_TEXT)
			{
				break;						// Has no text assigned - stop search and return false
			}
			else if (tempTextResId != TAKE_FROM_PREV)
			{
				returnValue = ETrue;		// Found a text resource - return true and stop search
				break;
			}

			// if we're still here, tempTextResId == TAKE_FROM_PREV and we continue the search
		}
	}
	return returnValue;
}

//------------------------------------------------------------------------------
TBool CAObj::HasTakeInfo()
{
	TBool returnValue = EFalse;
	if (iType == Takeable && iObjectStates.Count() > 0)
	{
		TInt tempTextResId;
		for (TInt i=iCurObjectStateNum; i>=0; i--)
		{
			tempTextResId = ((CAObjTakeableState*)iObjectStates[i])->iTakeTextResId;

			if (tempTextResId == NO_TEXT)
			{
				break;						// Has no text assigned - stop search and return false
			}
			else if (tempTextResId != TAKE_FROM_PREV)
			{
				returnValue = ETrue;		// Found a text resource - return true and stop search
				break;
			}

			// if we're still here, tempTextResId == TAKE_FROM_PREV and we continue the search
		}

	}

	return returnValue;
}

//------------------------------------------------------------------------------
TBool CAObj::HasTalkInfo()
{
	TBool returnValue = EFalse;
	if (iType == Person && iObjectStates.Count() > 0)
	{
		TInt tempTextResId;
		for (TInt i=iCurObjectStateNum; i>=0; i--)
		{
			tempTextResId = ((CAObjPersonState*)iObjectStates[i])->iTalkTextResId;

			if (tempTextResId == NO_TEXT)
			{
				break;						// Has no text assigned - stop search and return false
			}
			else if (tempTextResId != TAKE_FROM_PREV)
			{
				returnValue = ETrue;		// Found a text resource - return true and stop search
				break;
			}

			// if we're still here, tempTextResId == TAKE_FROM_PREV and we continue the search
		}

	}
	return returnValue;
}

//------------------------------------------------------------------------------
TBool CAObj::IsVisible()
{
	return (iVisible == OBJ_VISIBLE);
}

//------------------------------------------------------------------------------
void CAObj::SetObjectState(TInt aNewObjectStateNum)
{
	if (iObjectStates.Count() > aNewObjectStateNum)
	{
		iCurObjectStateNum = aNewObjectStateNum;
	}
}

//------------------------------------------------------------------------------
void CAObj::IncObjectState(void)
{
	if (iObjectStates.Count() > (iCurObjectStateNum + 1))
	{
		iCurObjectStateNum++;
	}
}

//------------------------------------------------------------------------------
void CAObj::ExternalizeL(RWriteStream& aStream) const
{
	TInt i, count;
    aStream.WriteInt32L(iType);
    aStream.WriteInt32L(iId);
    aStream.WriteInt32L(iNameResId);
    aStream.WriteInt32L(iVisible);
    aStream.WriteInt32L(iCurObjectStateNum);

	count = iObjectStates.Count();
    aStream.WriteInt32L(count);
	for (i=0; i<count; i++)
	{
		switch (iType)
		{
		case NonInteractive:
			iObjectStates[i]->ExternalizeL(aStream);
			break;
		case Person:
			((CAObjPersonState*)iObjectStates[i])->ExternalizeL(aStream);
			break;
		case Takeable:
			((CAObjTakeableState*)iObjectStates[i])->ExternalizeL(aStream);
			break;
		case Useable:
			((CAObjUseableState*)iObjectStates[i])->ExternalizeL(aStream);
			break;
		case Inventory:
			((CAObjInventoryState*)iObjectStates[i])->ExternalizeL(aStream);
			break;

		}
	}
}

//------------------------------------------------------------------------------
void CAObj::InternalizeL(RReadStream& aStream)
{
	TInt i, count;
    iType = static_cast<eType>(aStream.ReadInt32L());
    iId = aStream.ReadInt32L();
    iNameResId = aStream.ReadInt32L();
    iVisible = aStream.ReadInt32L();
    iCurObjectStateNum = aStream.ReadInt32L();

	iObjectStates.ResetAndDestroy();
	count = aStream.ReadInt32L();
	for (i=0; i<count; i++)
	{
		switch (iType)
		{
		case NonInteractive:
			{
				CAObjState* tempObjState = new (ELeave) CAObjState();
				NJourney2Functions::AppendOwnedL(iObjectStates, tempObjState);
				tempObjState->InternalizeL(aStream);
				break;
			}
		case Person:
			{
				CAObjPersonState* tempObjState = new (ELeave) CAObjPersonState();
				NJourney2Functions::AppendOwnedL(iObjectStates, tempObjState);
				tempObjState->InternalizeL(aStream);
				break;
			}
		case Takeable:
			{
				CAObjTakeableState* tempObjState = new (ELeave) CAObjTakeableState();
				NJourney2Functions::AppendOwnedL(iObjectStates, tempObjState);
				tempObjState->InternalizeL(aStream);
				break;
			}
		case Useable:
			{
				CAObjUseableState* tempObjState = new (ELeave) CAObjUseableState();
				NJourney2Functions::AppendOwnedL(iObjectStates, tempObjState);
				tempObjState->InternalizeL(aStream);
				break;
			}
		case Inventory:
			{
				CAObjInventoryState* tempObjState = new (ELeave) CAObjInventoryState();
				NJourney2Functions::AppendOwnedL(iObjectStates, tempObjState);
				tempObjState->InternalizeL(aStream);
				break;
			}

		}
	}

	if (iCurObjectStateNum < -1 || iCurObjectStateNum >= iObjectStates.Count())
		User::Leave(KErrCorrupt);

	/*switch (iType)
	{
	case NonInteractive:
		NJourney2Functions::ReadFileToArrayL<RPointerArray<CAObjState>, CAObjState>(aStream, iObjectStates);
		break;
	case Person:
		NJourney2Functions::ReadFileToArrayL<RPointerArray<CAObjState>, CAObjPersonState>(aStream, iObjectStates);
		break;
	case Takeable:
		NJourney2Functions::ReadFileToArrayL<RPointerArray<CAObjState>, CAObjTakeableState>(aStream, iObjectStates);
		break;
	case Useable:
		NJourney2Functions::ReadFileToArrayL<RPointerArray<CAObjState>, CAObjUseableState>(aStream, iObjectStates);
		break;
	case Inventory:
		NJourney2Functions::ReadFileToArrayL<RPointerArray<CAObjState>, CAObjInventoryState>(aStream, iObjectStates);
		break;
	}*/

}

// End of file.
