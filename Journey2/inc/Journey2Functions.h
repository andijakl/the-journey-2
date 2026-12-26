/*
* ============================================================================
*  Name     : Journey2Functions.h
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Description:
*     Common functions.
*  Version  : 1.00
*  Copyright: Schlabo Systems 2004
* ============================================================================
*/

#ifndef __JOURNEY2FUNCTIONS_H__
#define __JOURNEY2FUNCTIONS_H__

#include <e32std.h>

#include <eikenv.h>
#include <bautils.h>
#include <eikappui.h>
#include <eikapp.h>

/*! 
  @namespace NJourney2Functions
  
  @discussion Useful functions that are necessary for many parts of the game.
  */
namespace NJourney2Functions
{
    /**
    * Adds the full path and drive letter of the application to a filename.
    * @param aFilename the filename the path should be added to.
    * @param aFullName the filename with its full path is written to this
    * variable (pass by reference).
    */
    const void AppendFullPath(const TDesC& aFilename, TFileName& aFullName);
    
	template <class T>
		void WriteArrayToFileL(RWriteStream& aStream, T aArray)
	{
		TInt count = aArray.Count();
		aStream.WriteInt32L(count);
		for (TInt i=0; i<count; i++)
			aArray[i]->ExternalizeL(aStream);
	}

	template <class T, class U>
		void ReadFileToArrayL(RReadStream& aStream, T& aArray)
	{
		TInt count = aStream.ReadInt32L();
		for (TInt i=0; i<count; i++)
		{
			U* tempObj = new (ELeave) U();
			tempObj->InternalizeL(aStream);
			aArray.Append(tempObj);
		}
	}
}

#endif
