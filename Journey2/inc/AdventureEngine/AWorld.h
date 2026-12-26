#ifndef __JOURNEY2WORLD_H__
#define __JOURNEY2WORLD_H__

#include <eikenv.h>

#include "ARoom.h"
#include "ACutscene.h"
#include "Journey2Functions.h"

class CAWorld
{
public:
    /// Constructors
    CAWorld();

    /// Initialize contents of the class
	void ConstructL();

    /// Destructor
    virtual ~CAWorld();
    
public:     // Own public functions
    void AddRoomL(CARoom* CARoom);

	CARoom* GetRoom(TInt aId);
	CAObj* GetObject(TInt aId);

	// Cutscenes
	void AddCutsceneL(TInt aId, TInt aTextResId, TInt aPicId);
	void AddCutsceneElementL(TInt aTextResId, TInt aPicId);

	void ResetCutscene(TInt aId);
	void GetCurrentCutsceneElement(TInt aId, TInt& aTextResId, TInt& aPicId);
	TBool NextCutsceneElement(TInt aId);

	TBool IsCutsceneLastOne(TInt aId);


	void Finalize(void);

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
	CACutscene* GetCutsceneWithId(TInt aId);

public:     // Public data

private:    // Private Data
    RPointerArray<CARoom> iRooms;
	RPointerArray<CACutscene> iCutscenes;

};  


#endif



// End of file.
