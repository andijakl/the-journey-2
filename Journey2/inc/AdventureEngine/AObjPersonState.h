#ifndef __JOURNEY2OBJECTPERSONSTATE_H__
#define __JOURNEY2OBJECTPERSONSTATE_H__

#include <eikenv.h>

#include "AObjState.h"
#include "ADataTypes.h"
#include "Journey2Functions.h"

class CAObjPersonState : public CAObjState
{
public:
    /// Constructors
	CAObjPersonState();
    CAObjPersonState(TInt aLookTextResId, TInt aTalkTextResId);

    /// Destructor
    virtual ~CAObjPersonState();
    
public:     // Own public functions
	void AddTalkActionL(eActionTarget aTargetType, TInt aTargetId, eActionType aActionType, TInt aChangeTo);
	TInt GetNumTalkActions();
	TAAction* GetTalkAction(TInt aNum);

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
	TInt iTalkTextResId;

	RPointerArray<TAAction> iObjectStateTalkActions;

private:    // Private Data
};


#endif

