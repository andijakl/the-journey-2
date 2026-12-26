#ifndef __JOURNEY2OBJECTINVENTORYSTATE_H__
#define __JOURNEY2OBJECTINVENTORYSTATE_H__

#include <eikenv.h>

#include "AObjState.h"
#include "ADataTypes.h"
#include "Journey2Functions.h"

class TUseWithInfo
{
public:
	TUseWithInfo();
    TUseWithInfo(TInt aTargetObjId, TInt aUseWithTextResId, TBool aStartActions);
public:
    void ExternalizeL(RWriteStream& aStream) const;
    void InternalizeL(RReadStream& aStream);
public:
	TInt iTargetObjId;
	TInt iUseWithTextResId;
	TBool iStartActions;
};

class CAObjInventoryState : public CAObjState
{
public:
    /// Constructors
	CAObjInventoryState();
    CAObjInventoryState(TInt aLookTextResId, TInt aUseTextResId, TInt aUseFailTextResId, TInt aUseValidInRoomId, TBool aUseWithHideObj);

    /// Destructor
    virtual ~CAObjInventoryState();
    
public:     // Own public functions
	void AddUseActionL(eActionTarget aTargetType, TInt aTargetId, eActionType aActionType, TInt aChangeTo);
	TInt GetNumUseActions();
	TAAction* GetUseAction(TInt aNum);
	TBool IsUseValidInRoomId(TInt CARoomId);

	void AddUseWithInfoL(TInt aTargetObjId, TInt aUseWithTextResId, TBool aStartActions);
	void AddUseWithActionL(eActionTarget aTargetType, TInt aTargetId, eActionType aActionType, TInt aChangeTo);
	TInt GetNumUseWithActions();
	TAAction* GetUseWithAction(TInt aNum);

	/**
	 * Get the number of the use with info in the iUseWithInfo-array.
	 * Returns -1 if no special use with info is available and a standard text should be displayed.
	 */
	TInt GetUseWithIndexForObjId(TInt aTargetObjId); 

	/**
	 * Get the use with info at the specified array position.
	 */
	TUseWithInfo* GetUseWithInfo(TInt aNum);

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
	TInt iUseFailTextResId;
	TInt iUseValidInRoomId;
	
	/**
	 * When the correct use with action is executed, remove the object from the
	 * inventory?
	 */
	TBool iUseWithHideObj;

	RPointerArray<TAAction> iObjectStateUseActions;
	RPointerArray<TAAction> iObjectStateUseWithActions;

private:    // Private Data

	
	/**
	 * Stores the texts that should be displayed for using with other objects.
	 * if iStartActions is set to ETrue, this is the correct use with action and
	 * the actions will be started. If an object is not stored in this array, a
	 * standard use with text will be displayed.
	 */
	RPointerArray<TUseWithInfo> iUseWithInfo;
};

#endif

