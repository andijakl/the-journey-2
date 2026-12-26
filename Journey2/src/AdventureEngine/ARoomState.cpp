#include "ARoomState.h"

// Constructor
//------------------------------------------------------------------------------
CARoomState::CARoomState()
{}

CARoomState::CARoomState(TInt aDescResId, TInt CARoomStateEnterTextResId, TInt aPicId)
: 	iDescResId(aDescResId),
	iRoomStateEnterTextResId(CARoomStateEnterTextResId),
	iPicId(aPicId),
	iEnterRoomActionsAlreadyExecuted(EFalse)
{
}

//------------------------------------------------------------------------------
void CARoomState::ConstructL()
{
}

// Destructor
//------------------------------------------------------------------------------
CARoomState::~CARoomState()
{
	iRoomStateEnterActions.ResetAndDestroy();
	iRoomStateEnterActions.Close();
}

//------------------------------------------------------------------------------
void CARoomState::AddEnterActionL(eActionTarget aTargetType, TInt aTargetId, eActionType aActionType, TInt aChangeTo)
{
	NJourney2Functions::AppendOwnedL(iRoomStateEnterActions, new (ELeave) TAAction(aTargetType, aTargetId, aActionType, aChangeTo));
}

//------------------------------------------------------------------------------
void CARoomState::Finalize()
{
	iRoomStateEnterActions.Compress();
}

//------------------------------------------------------------------------------
TInt CARoomState::GetNumEnterActions() const
{
	return iRoomStateEnterActions.Count();
}

//------------------------------------------------------------------------------
TAAction* CARoomState::GetEnterAction(TInt aNum)
{
	if (aNum < iRoomStateEnterActions.Count())
		return iRoomStateEnterActions[aNum];
	else
		return NULL;
}

//------------------------------------------------------------------------------
RPointerArray<TAAction>& CARoomState::GetEnterActions()
{
	return iRoomStateEnterActions;
}

//------------------------------------------------------------------------------
void CARoomState::ExternalizeL(RWriteStream& aStream) const
{
    aStream.WriteInt32L(iDescResId);
    aStream.WriteInt32L(iRoomStateEnterTextResId);
    aStream.WriteInt32L(iPicId);
	aStream.WriteInt32L((iEnterRoomActionsAlreadyExecuted ? 1 : 0));

	NJourney2Functions::WriteArrayToFileL(aStream, iRoomStateEnterActions);
}

//------------------------------------------------------------------------------
void CARoomState::InternalizeL(RReadStream& aStream)
{
    iDescResId = aStream.ReadInt32L();
    iRoomStateEnterTextResId = aStream.ReadInt32L();
    iPicId = aStream.ReadInt32L();
    iEnterRoomActionsAlreadyExecuted = (aStream.ReadInt32L() == 1);

	iRoomStateEnterActions.ResetAndDestroy();
	NJourney2Functions::ReadFileToArrayL<RPointerArray<TAAction>, TAAction>(aStream, iRoomStateEnterActions);
	

}

// End of file.
