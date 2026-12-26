/*
* ============================================================================
*  Name     : CACutscene from ACutscene.h
*  Part of  : Journey
*  Created  : 20.07.2004 by Andreas Jakl
*  Description:
*     Stores cutscenes.
*  Version  : 1.00
*  Copyright: Schlabo Systems 2004
* ============================================================================
*/

#ifndef __JOURNEY2CUTSCENE_H__
#define __JOURNEY2CUTSCENE_H__

#include <eikenv.h>
#include "ADataTypes.h"

class CACutscene
{
public:
    /// Constructors
	CACutscene();	// Only to be used for loading.
    CACutscene(TInt aId);

    /// Destructor
    virtual ~CACutscene();

public:
	void AddCutsceneElementL(TInt aTextResId, TInt aPicId);
	void ResetCutscene();
	void GetCurCutsceneElement(TInt& aTextResId, TInt& aPicId);
	TBool NextCutsceneElement();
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
public:
	TInt iId;

private:
	TInt iCurProgress;

	RArray<TInt> iTextResIds;
	RArray<TInt> iPicIds;

};

#endif
