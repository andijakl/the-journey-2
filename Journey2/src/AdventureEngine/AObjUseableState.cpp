#include "AObjUseableState.h"


// Constructor
//------------------------------------------------------------------------------
CAObjUseableState::CAObjUseableState()
{
}

CAObjUseableState::CAObjUseableState(TInt aLookTextResId, TInt aUseTextResId)
:
	CAObjState(aLookTextResId),
	iUseTextResId(aUseTextResId)
{
}


// Destructor
//------------------------------------------------------------------------------
CAObjUseableState::~CAObjUseableState()
{
	iObjectStateUseActions.ResetAndDestroy();
	iObjectStateUseActions.Close();
}

//------------------------------------------------------------------------------
void CAObjUseableState::AddUseActionL(eActionTarget aTargetType, TInt aTargetId, eActionType aActionType, TInt aChangeTo)
{
	NJourney2Functions::AppendOwnedL(iObjectStateUseActions, new (ELeave) TAAction(aTargetType, aTargetId, aActionType, aChangeTo));
}

//------------------------------------------------------------------------------
TInt CAObjUseableState::GetNumUseActions()
{
	return iObjectStateUseActions.Count();
}

//------------------------------------------------------------------------------
TAAction* CAObjUseableState::GetUseAction(TInt aNum)
{
	if (aNum < iObjectStateUseActions.Count())
		return iObjectStateUseActions[aNum];
	else
		return NULL;
}


//------------------------------------------------------------------------------
void CAObjUseableState::Finalize()
{
	CAObjState::Finalize();
	iObjectStateUseActions.Compress();
}

//------------------------------------------------------------------------------
void CAObjUseableState::ExternalizeL(RWriteStream& aStream) const
{
	CAObjState::ExternalizeL(aStream);
    aStream.WriteInt32L(iUseTextResId);

	NJourney2Functions::WriteArrayToFileL(aStream, iObjectStateUseActions);
}

//------------------------------------------------------------------------------
void CAObjUseableState::InternalizeL(RReadStream& aStream)
{
	CAObjState::InternalizeL(aStream);
    iUseTextResId = aStream.ReadInt32L();

	iObjectStateUseActions.ResetAndDestroy();
	NJourney2Functions::ReadFileToArrayL<RPointerArray<TAAction>, TAAction>(aStream, iObjectStateUseActions);
}

// End of file.

