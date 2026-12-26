#ifndef __JOURNEY2INVENTORY_H__
#define __JOURNEY2INVENTORY_H__

#include <eikenv.h>

#include "AObj.h"
#include "Journey2Functions.h"

class CAInventory
{
public:
    /// Constructors
    CAInventory();

    /// Initialize contents of the class
	void ConstructL();

    /// Destructor
    virtual ~CAInventory();

public:     // Own public functions
    void AddObjectL(CAObj* aNewObject);
    /// Delete all objects
    void Reset();
    CAObj* GetObject(TInt aNum);
    TInt GetNumOfObjects();
	TInt GetNumOfVisibleObjects();
	TInt FindObjectWithId(TInt aId);
	CAObj* GetObjectWithId(TInt aId);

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

private:    // Private Data
    RPointerArray<CAObj> iObjects;

};

#endif

// End of file.
