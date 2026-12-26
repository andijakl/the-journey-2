#include "AObjPersonState.h"


// Constructor
//------------------------------------------------------------------------------
CAObjPersonState::CAObjPersonState()
{
}

CAObjPersonState::CAObjPersonState(TInt aLookTextResId, TInt aTalkTextResId)
:
	CAObjState(aLookTextResId),
	iTalkTextResId(aTalkTextResId)
{
}


// Destructor
//------------------------------------------------------------------------------
CAObjPersonState::~CAObjPersonState()
{
	iObjectStateTalkActions.ResetAndDestroy();
	iObjectStateTalkActions.Close();
}

//------------------------------------------------------------------------------
void CAObjPersonState::AddTalkActionL(eActionTarget aTargetType, TInt aTargetId, eActionType aActionType, TInt aChangeTo)
{
	NJourney2Functions::AppendOwnedL(iObjectStateTalkActions, new (ELeave) TAAction(aTargetType, aTargetId, aActionType, aChangeTo));
}

//------------------------------------------------------------------------------
TInt CAObjPersonState::GetNumTalkActions()
{
	return iObjectStateTalkActions.Count();
}

//------------------------------------------------------------------------------
TAAction* CAObjPersonState::GetTalkAction(TInt aNum)
{
	if (aNum < iObjectStateTalkActions.Count())
		return iObjectStateTalkActions[aNum];
	else
		return NULL;
}


//------------------------------------------------------------------------------
void CAObjPersonState::Finalize()
{
	CAObjState::Finalize();
	iObjectStateTalkActions.Compress();
}

//------------------------------------------------------------------------------
void CAObjPersonState::ExternalizeL(RWriteStream& aStream) const
{
	CAObjState::ExternalizeL(aStream);
    aStream.WriteInt32L(iTalkTextResId);

	NJourney2Functions::WriteArrayToFileL(aStream, iObjectStateTalkActions);
}

//------------------------------------------------------------------------------
void CAObjPersonState::InternalizeL(RReadStream& aStream)
{
	CAObjState::InternalizeL(aStream);
    iTalkTextResId = aStream.ReadInt32L();

	iObjectStateTalkActions.ResetAndDestroy();
	NJourney2Functions::ReadFileToArrayL<RPointerArray<TAAction>, TAAction>(aStream, iObjectStateTalkActions);
}


// End of file.


