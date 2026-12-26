#include "AAction.h"

// Constructor
//------------------------------------------------------------------------------
TAAction::TAAction()
{}

TAAction::TAAction(eActionTarget aTargetType, TInt aTargetId, eActionType aActionType, TInt aChangeTo)
:	iTargetType(aTargetType),
	iTargetId(aTargetId),
	iActionType(aActionType),
	iChangeTo(aChangeTo)
{
}


//------------------------------------------------------------------------------
void TAAction::ExternalizeL(RWriteStream& aStream) const
{
    aStream.WriteInt32L(iTargetType);
    aStream.WriteInt32L(iTargetId);
    aStream.WriteInt32L(iActionType);
    aStream.WriteInt32L(iChangeTo);
}

//------------------------------------------------------------------------------
void TAAction::InternalizeL(RReadStream& aStream)
{
    iTargetType = static_cast<eActionTarget>(aStream.ReadInt32L());
    iTargetId = aStream.ReadInt32L();
    iActionType = static_cast<eActionType>(aStream.ReadInt32L());
    iChangeTo = aStream.ReadInt32L();
}


// End of file.
