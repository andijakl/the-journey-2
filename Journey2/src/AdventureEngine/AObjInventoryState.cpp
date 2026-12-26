#include "AObjInventoryState.h"


//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
TUseWithInfo::TUseWithInfo()
{}

TUseWithInfo::TUseWithInfo(TInt aTargetObjId, TInt aUseWithTextResId, TBool aStartActions)
:
	iTargetObjId(aTargetObjId),
	iUseWithTextResId(aUseWithTextResId),
	iStartActions(aStartActions)
{}
	
//------------------------------------------------------------------------------
void TUseWithInfo::ExternalizeL(RWriteStream& aStream) const
{
    aStream.WriteInt32L(iTargetObjId);
    aStream.WriteInt32L(iUseWithTextResId);
	aStream.WriteInt32L((iStartActions ? 1 : 0));
}

//------------------------------------------------------------------------------
void TUseWithInfo::InternalizeL(RReadStream& aStream)
{
    iTargetObjId = aStream.ReadInt32L();
    iUseWithTextResId = aStream.ReadInt32L();
    iStartActions = (aStream.ReadInt32L() == 1);
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------

// Constructor
//------------------------------------------------------------------------------
CAObjInventoryState::CAObjInventoryState()
{
}

CAObjInventoryState::CAObjInventoryState(TInt aLookTextResId, TInt aUseTextResId, TInt aUseFailTextResId, TInt aUseValidInRoomId, TBool aUseWithHideObj)
:
	CAObjState(aLookTextResId),
	iUseTextResId(aUseTextResId),
	iUseFailTextResId(aUseFailTextResId),
	iUseValidInRoomId(aUseValidInRoomId),
	iUseWithHideObj(aUseWithHideObj)
{
}


// Destructor
//------------------------------------------------------------------------------
CAObjInventoryState::~CAObjInventoryState()
{
	iObjectStateUseActions.ResetAndDestroy();
	iObjectStateUseActions.Close();
	iObjectStateUseWithActions.ResetAndDestroy();
	iObjectStateUseWithActions.Close();
	iUseWithInfo.ResetAndDestroy();
	iUseWithInfo.Close();
}

//------------------------------------------------------------------------------
void CAObjInventoryState::AddUseActionL(eActionTarget aTargetType, TInt aTargetId, eActionType aActionType, TInt aChangeTo)
{
	NJourney2Functions::AppendOwnedL(iObjectStateUseActions, new (ELeave) TAAction(aTargetType, aTargetId, aActionType, aChangeTo));
}

//------------------------------------------------------------------------------
TBool CAObjInventoryState::IsUseValidInRoomId(TInt CARoomId)
{
	return iUseValidInRoomId == CARoomId;
}

//------------------------------------------------------------------------------
TInt CAObjInventoryState::GetNumUseActions()
{
	return iObjectStateUseActions.Count();
}

//------------------------------------------------------------------------------
TAAction* CAObjInventoryState::GetUseAction(TInt aNum)
{
	if (aNum < iObjectStateUseActions.Count())
		return iObjectStateUseActions[aNum];
	else
		return NULL;
}


//------------------------------------------------------------------------------
void CAObjInventoryState::AddUseWithActionL(eActionTarget aTargetType, TInt aTargetId, eActionType aActionType, TInt aChangeTo)
{
	NJourney2Functions::AppendOwnedL(iObjectStateUseWithActions, new (ELeave) TAAction(aTargetType, aTargetId, aActionType, aChangeTo));
}

//------------------------------------------------------------------------------
TInt CAObjInventoryState::GetNumUseWithActions()
{
	return iObjectStateUseWithActions.Count();
}

//------------------------------------------------------------------------------
TAAction* CAObjInventoryState::GetUseWithAction(TInt aNum)
{
	if (aNum < iObjectStateUseWithActions.Count())
		return iObjectStateUseWithActions[aNum];
	else
		return NULL;
}

//------------------------------------------------------------------------------
void CAObjInventoryState::Finalize()
{
	CAObjState::Finalize();
	iObjectStateUseActions.Compress();
	iObjectStateUseWithActions.Compress();
	iUseWithInfo.Compress();
}


//------------------------------------------------------------------------------
void CAObjInventoryState::AddUseWithInfoL(TInt aTargetObjId, TInt aUseWithTextResId, TBool aStartActions)
{
	NJourney2Functions::AppendOwnedL(iUseWithInfo, new (ELeave) TUseWithInfo(aTargetObjId, aUseWithTextResId, aStartActions));
}

//------------------------------------------------------------------------------
TInt CAObjInventoryState::GetUseWithIndexForObjId(TInt aTargetObjId)
{
	TInt returnVar = -1;
	TInt count = iUseWithInfo.Count();
	for (TInt i=0; i<count; i++)
	{
		if (iUseWithInfo[i]->iTargetObjId == aTargetObjId)
		{
			returnVar = i;
			break;
		}
	}
	return returnVar;
}

//------------------------------------------------------------------------------
TUseWithInfo* CAObjInventoryState::GetUseWithInfo(TInt aNum)
{
	return iUseWithInfo[aNum];
}

//------------------------------------------------------------------------------
void CAObjInventoryState::ExternalizeL(RWriteStream& aStream) const
{
	CAObjState::ExternalizeL(aStream);
    aStream.WriteInt32L(iUseTextResId);
    aStream.WriteInt32L(iUseFailTextResId);
    aStream.WriteInt32L(iUseValidInRoomId);
	aStream.WriteInt32L((iUseWithHideObj ? 1 : 0));

	NJourney2Functions::WriteArrayToFileL(aStream, iObjectStateUseActions);
	NJourney2Functions::WriteArrayToFileL(aStream, iObjectStateUseWithActions);
	NJourney2Functions::WriteArrayToFileL(aStream, iUseWithInfo);
}

//------------------------------------------------------------------------------
void CAObjInventoryState::InternalizeL(RReadStream& aStream)
{
	CAObjState::InternalizeL(aStream);
    iUseTextResId = aStream.ReadInt32L();
    iUseFailTextResId = aStream.ReadInt32L();
    iUseValidInRoomId = aStream.ReadInt32L();
    iUseWithHideObj = (aStream.ReadInt32L() == 1);

	iObjectStateUseActions.ResetAndDestroy();
	NJourney2Functions::ReadFileToArrayL<RPointerArray<TAAction>, TAAction>(aStream, iObjectStateUseActions);
	iObjectStateUseWithActions.ResetAndDestroy();
	NJourney2Functions::ReadFileToArrayL<RPointerArray<TAAction>, TAAction>(aStream, iObjectStateUseWithActions);
	iUseWithInfo.ResetAndDestroy();
	NJourney2Functions::ReadFileToArrayL<RPointerArray<TUseWithInfo>, TUseWithInfo>(aStream, iUseWithInfo);
}


// End of file.


