#ifndef __JOURNEY2OBJECTSTATE_H__
#define __JOURNEY2OBJECTSTATE_H__

#include <eikenv.h>

#include "ADataTypes.h"
#include "AAction.h"
#include "Journey2Functions.h"

class CAObjState
{
public:
    /// Constructors
	CAObjState();
    CAObjState(TInt aLookTextResId);

    /// Destructor
    virtual ~CAObjState();
    
public:     // Own public functions
	void AddLookActionL(eActionTarget aTargetType, TInt aTargetId, eActionType aActionType, TInt aChangeTo);
	void Finalize();
	TInt GetNumLookActions() const;
	TAAction* GetLookAction(TInt aNum);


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
	TInt iLookTextResId;
	RPointerArray<TAAction> iObjectStateLookActions;

private:    // Private Data


};

#endif

