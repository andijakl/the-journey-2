#ifndef __JOURNEY2ROOMSTATE_H__
#define __JOURNEY2ROOMSTATE_H__

#include <eikenv.h>

#include "Journey2Functions.h"
#include "AAction.h"

class CARoomState
{
public:
    /// Constructors
	CARoomState();
    CARoomState(TInt aDescResId, TInt CARoomStateEnterTextResId, TInt aPicId);

    /// Initialize contents of the class
	void ConstructL();

    /// Destructor
    virtual ~CARoomState();
    
public:     // Own public functions
	void AddEnterActionL(eActionTarget aTargetType, TInt aTargetId, eActionType aActionType, TInt aChangeTo);
	void Finalize();
	TInt GetNumEnterActions() const;
	TAAction* GetEnterAction(TInt aNum);
	RPointerArray<TAAction>& GetEnterActions();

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
    TInt iDescResId;
	TInt iRoomStateEnterTextResId;
    TInt iPicId;
	TBool iEnterRoomActionsAlreadyExecuted;

private:    // Private Data
    RPointerArray<TAAction> iRoomStateEnterActions;


};

#endif

// End of file.
