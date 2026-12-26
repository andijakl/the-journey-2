#include "AObjState.h"

// Constructor
//------------------------------------------------------------------------------
CAObjState::CAObjState()
{
}

CAObjState::CAObjState(TInt aLookTextResId)
:
	iLookTextResId(aLookTextResId)
{
}


// Destructor
//------------------------------------------------------------------------------
CAObjState::~CAObjState()
{
	iObjectStateLookActions.ResetAndDestroy();
	iObjectStateLookActions.Close();
}


//------------------------------------------------------------------------------
void CAObjState::AddLookActionL(eActionTarget aTargetType, TInt aTargetId, eActionType aActionType, TInt aChangeTo)
{
	NJourney2Functions::AppendOwnedL(iObjectStateLookActions, new (ELeave) TAAction(aTargetType, aTargetId, aActionType, aChangeTo));
}

//------------------------------------------------------------------------------
void CAObjState::Finalize()
{
	iObjectStateLookActions.Compress();
}

//------------------------------------------------------------------------------
TInt CAObjState::GetNumLookActions() const
{
	return iObjectStateLookActions.Count();
}

//------------------------------------------------------------------------------
TAAction* CAObjState::GetLookAction(TInt aNum)
{
	if (aNum < iObjectStateLookActions.Count())
		return iObjectStateLookActions[aNum];
	else
		return NULL;
}


//------------------------------------------------------------------------------
void CAObjState::ExternalizeL(RWriteStream& aStream) const
{
    aStream.WriteInt32L(iLookTextResId);

	NJourney2Functions::WriteArrayToFileL(aStream, iObjectStateLookActions);
}

//------------------------------------------------------------------------------
void CAObjState::InternalizeL(RReadStream& aStream)
{
    iLookTextResId = aStream.ReadInt32L();

	iObjectStateLookActions.ResetAndDestroy();
	NJourney2Functions::ReadFileToArrayL<RPointerArray<TAAction>, TAAction>(aStream, iObjectStateLookActions);
}


// End of file.



