#include "AObjTakeableState.h"


// Constructor
//------------------------------------------------------------------------------
CAObjTakeableState::CAObjTakeableState()
{
}

CAObjTakeableState::CAObjTakeableState(TInt aLookTextResId, TInt aTakeTextResId, TInt aVisibilityTransferToInvObjId, TInt aUseTextResId)
:
	CAObjState(aLookTextResId),
	iTakeTextResId(aTakeTextResId),
	iUseTextResId(aUseTextResId),
	iVisibilityTransferToInvObjId(aVisibilityTransferToInvObjId)
{
}


// Destructor
//------------------------------------------------------------------------------
CAObjTakeableState::~CAObjTakeableState()
{
	iObjectStateTakeActions.ResetAndDestroy();
	iObjectStateTakeActions.Close();
	iObjectStateUseActions.ResetAndDestroy();
	iObjectStateUseActions.Close();
}

//------------------------------------------------------------------------------
void CAObjTakeableState::AddTakeActionL(eActionTarget aTargetType, TInt aTargetId, eActionType aActionType, TInt aChangeTo)
{
	NJourney2Functions::AppendOwnedL(iObjectStateTakeActions, new (ELeave) TAAction(aTargetType, aTargetId, aActionType, aChangeTo));
}

//------------------------------------------------------------------------------
TInt CAObjTakeableState::GetNumTakeActions()
{
	return iObjectStateTakeActions.Count();
}

//------------------------------------------------------------------------------
TAAction* CAObjTakeableState::GetTakeAction(TInt aNum)
{
	if (aNum < iObjectStateTakeActions.Count())
		return iObjectStateTakeActions[aNum];
	else
		return NULL;
}

//------------------------------------------------------------------------------
void CAObjTakeableState::AddUseActionL(eActionTarget aTargetType, TInt aTargetId, eActionType aActionType, TInt aChangeTo)
{
	NJourney2Functions::AppendOwnedL(iObjectStateUseActions, new (ELeave) TAAction(aTargetType, aTargetId, aActionType, aChangeTo));
}

//------------------------------------------------------------------------------
TInt CAObjTakeableState::GetNumUseActions()
{
	return iObjectStateUseActions.Count();
}

//------------------------------------------------------------------------------
TAAction* CAObjTakeableState::GetUseAction(TInt aNum)
{
	if (aNum < iObjectStateUseActions.Count())
		return iObjectStateUseActions[aNum];
	else
		return NULL;
}

//------------------------------------------------------------------------------
void CAObjTakeableState::Finalize()
{
	CAObjState::Finalize();
	iObjectStateTakeActions.Compress();
	iObjectStateUseActions.Compress();
}

//------------------------------------------------------------------------------
void CAObjTakeableState::ExternalizeL(RWriteStream& aStream) const
{
	CAObjState::ExternalizeL(aStream);
    aStream.WriteInt32L(iTakeTextResId);
    aStream.WriteInt32L(iUseTextResId);
    aStream.WriteInt32L(iVisibilityTransferToInvObjId);

	NJourney2Functions::WriteArrayToFileL(aStream, iObjectStateTakeActions);
	NJourney2Functions::WriteArrayToFileL(aStream, iObjectStateUseActions);
}

//------------------------------------------------------------------------------
void CAObjTakeableState::InternalizeL(RReadStream& aStream)
{
	CAObjState::InternalizeL(aStream);
    iTakeTextResId = aStream.ReadInt32L();
    iUseTextResId = aStream.ReadInt32L();
    iVisibilityTransferToInvObjId = aStream.ReadInt32L();

	iObjectStateTakeActions.ResetAndDestroy();
	NJourney2Functions::ReadFileToArrayL<RPointerArray<TAAction>, TAAction>(aStream, iObjectStateTakeActions);
	iObjectStateUseActions.ResetAndDestroy();
	NJourney2Functions::ReadFileToArrayL<RPointerArray<TAAction>, TAAction>(aStream, iObjectStateUseActions);
}

// End of file.

