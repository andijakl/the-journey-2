#ifndef __JOURNEY2OBJECT_H__
#define __JOURNEY2OBJECT_H__

#include <eikenv.h>

#include "AObjState.h"
#include "AObjTakeableState.h"
#include "AObjUseableState.h"
#include "AObjPersonState.h"
#include "AObjInventoryState.h"
#include "ADataTypes.h"

class CAObj
{
public:
    /// Constructors
	CAObj();
    CAObj(eType aObjectType, TInt aId, TInt aNameResId, TInt aVisible);

    /// Destructor
    virtual ~CAObj();
    
public:     // Own public functions
	void AddObjectStateL(CAObjState* aObjectState);
	void Finalize(void);

	CAObjState* GetCurObjectState();

	void GetLatestLookInfo(TInt& aLookTextResId, TInt& aNumLookActions, RPointerArray<TAAction>& aLookActions);
	void GetLatestUseInfo(TInt aRoomId, TInt& aUseTextResId, TInt& aNumUseActions, RPointerArray<TAAction>& aUseActions);
	void GetLatestTakeInfo(TInt& aTakeTextResId, TInt& aVisibilityTransferToInvObjId, TInt& aNumTakeActions, RPointerArray<TAAction>& aTakeActions);
	void GetLatestTalkInfo(TInt& aTalkTextResId, TInt& aNumTalkActions, RPointerArray<TAAction>& aTalkActions);
	void GetLatestUseWithInfo(TInt aTargetObjId, TInt& aUseWithTextResId, TBool& aUseWithHideObj, TInt& aNumUseWithActions, RPointerArray<TAAction>& aUseWithActions);

	TBool HasUseInfo(TInt aRoomId);
	TBool HasTakeInfo();
	TBool HasTalkInfo();

	TBool IsVisible();


	void SetObjectState(TInt aNewObjectStateNum);
	void IncObjectState(void);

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
    eType iType;
    TInt iId;
    TInt iNameResId;
    TInt iVisible;

private:    // Private Data
    TInt iCurObjectStateNum;
    RPointerArray<CAObjState> iObjectStates;


};

#endif


// End of file.
