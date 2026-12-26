#ifndef __JOURNEY2ROOM_H__
#define __JOURNEY2ROOM_H__

#include <eikenv.h>

#include "AObj.h"
#include "ARoomState.h"
#include "Journey2Functions.h"

class CARoom
{
public:
    /// Constructors
	CARoom();
    CARoom(TInt aId, TInt aNameResId, TInt aVisible);

    /// Initialize contents of the class
	void ConstructL();

    /// Destructor
    virtual ~CARoom();
    
public:     // Own public functions
    void AddObjectL(CAObj* aNewObject);
    CAObj* GetObject(TInt aNum);
    TInt GetNumOfObjects();
	TInt GetNumOfVisibleObjectsWithType(eType aObjType);
	TInt FindObjectWithId(TInt aId);
	CAObj* GetObjectWithId(TInt aId);

    void AddRoomStateL(CARoomState* CARoomState);
	void Finalize(void);
    CARoomState* GetCurRoomState();

	/**
	 * Gets the latest description text resource ID, enter text res. id and picture id.
	 * Please note that these three variables are independent of each other and do not
	 * have to belong to the same state.
	 */
	void GetLatestRoomInfo(TInt& aDescResId, TInt& CARoomStateEnterTextResId, TInt& aPicId);
    void SetRoomState(TInt aNewRoomStateNum);
	void IncRoomState(void);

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
    TInt iId;
    TInt iNameResId;
    TInt iVisible;

private:    // Private Data
    RPointerArray<CAObj> iObjects;
    
    TInt iCurRoomStateNum;
    RPointerArray<CARoomState> iRoomStates;



};  


#endif

