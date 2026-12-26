#ifndef __JOURNEY2OBJECTUSEABLESTATE_H__
#define __JOURNEY2OBJECTUSEABLESTATE_H__

#include <eikenv.h>

#include "AObjState.h"
#include "ADataTypes.h"
#include "Journey2Functions.h"

class CAObjUseableState : public CAObjState
{
public:
    /// Constructors
	CAObjUseableState();
    CAObjUseableState(TInt aLookTextResId, TInt aUseTextResId);

    /// Destructor
    virtual ~CAObjUseableState();
    
public:     // Own public functions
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
	TInt iUseTextResId;

	RPointerArray<TAAction> iObjectStateUseActions;

private:    // Private Data
};


#endif

