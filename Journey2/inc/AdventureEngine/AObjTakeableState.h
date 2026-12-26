#ifndef __JOURNEY2OBJECTTAKEABLESTATE_H__
#define __JOURNEY2OBJECTTAKEABLESTATE_H__

#include <eikenv.h>

#include "AObjState.h"
#include "ADataTypes.h"
#include "Journey2Functions.h"

class CAObjTakeableState : public CAObjState
{
public:
    /// Constructors
	CAObjTakeableState();
    CAObjTakeableState(TInt aLookTextResId, TInt aTakeTextResId, TInt aVisibilityTransferToInvObjId, TInt aUseTextResId);

    /// Destructor
    virtual ~CAObjTakeableState();
    
public:     // Own public functions
	void AddTakeActionL(eActionTarget aTargetType, TInt aTargetId, eActionType aActionType, TInt aChangeTo);
	TInt GetNumTakeActions();
	TAAction* GetTakeAction(TInt aNum);

	void AddUseActionL(eActionTarget aTargetType, TInt aTargetId, eActionType aActionType, TInt aChangeTo);
	TInt GetNumUseActions();
	TAAction* GetUseAction(TInt aNum);

	void Finalize();

    /**
    * Write the data of this class to a stream.
    * @param aStream the stream to write the information to.
    */
    void ExternalizeL(RWriteStream& aStream) const;

    /**
    * Read the data from the stream and save it in the member variables.
    * @param aStream the stream to get the information from.
    */
    void InternalizeL(RReadStream& aStream);
private:    // Own private functions

public:     // Public data
	TInt iTakeTextResId;
	TInt iUseTextResId;
	
	RPointerArray<TAAction> iObjectStateTakeActions;
	RPointerArray<TAAction> iObjectStateUseActions;

	TInt iVisibilityTransferToInvObjId;

private:    // Private Data

};


#endif

