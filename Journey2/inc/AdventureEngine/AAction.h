#ifndef __JOURNEY2ACTION_H__
#define __JOURNEY2ACTION_H__

#include <eikenv.h>
#include "ADataTypes.h"


class TAAction
{
public:
    /// Constructors
	TAAction();
    TAAction(eActionTarget aTargetType, TInt aTargetId, eActionType aActionType, TInt aChangeTo);

public:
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

public:     // Public data
	/**
	 * Which type of object to target with this action (room/object).
	 */
	eActionTarget iTargetType;

	/**
	 * ID of the object that is targeted by this action.
	 */
	TInt iTargetId;

	/**
	 * The attribute of the target object which this action will modify.
	 */
	eActionType iActionType;

	/**
	 * Change the specified parameter to this new value.
	 */
	TInt iChangeTo;

};

#endif

// End of file.
