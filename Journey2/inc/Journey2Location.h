/*
* ============================================================================
*  Name     : CJourney2Location from Journey2Location.h
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Description:
*     Provides services for getting the Cell-ID and to
*     define and query defined areas.
*  Version  : 1.00
*  Copyright: Schlabo Systems 2004
* ============================================================================
*/

#ifndef __JOURNEY2LOCATION_H__
#define __JOURNEY2LOCATION_H__

// Telephony libraries for location detection
#include <etelbgsm.h>
#include <etel.h>
#include <commdb.h>

#ifdef __UIQ__
    #include <etelmm.h>
#endif

#include "Journey2Story.h"

/**
* In this period (defined in seconds), all additional cell ids found right after a new room
* will be added as alternate cell ids to the new area, instead of defining an own area.
*/
#define ALTERNATE_CELL_TOLERANCE		75

/**
* The minimum time that has to pass after an area change until the next area change can happen.
* This is to prevent continuous switching at cell border areas.
*/
#define MIN_STAY_TIME					45

/**
* Minimum number of times the cell id of a room has to be determined in succession without another
* cell id inbetween before we really switch to the room
*/
#define MIN_ROOM_CHANGE_SUCCESSION		3

class TRoomCellInfo
{
public:
	TRoomCellInfo();
    TRoomCellInfo(TInt CARoomId, TUint aCellId, TUint aCellId2, TUint aCellId3);
public:
    void ExternalizeL(RWriteStream& aStream) const;
    void InternalizeL(RReadStream& aStream);
public:
	TInt iRoomId;
	TUint iCellId;
	TUint iCellId2;
	TUint iCellId3;
};

/**
* Location Management Class.
* Encapsulates the location tracking functionality. Provides methods to
* get the cell id, stores them and administrates the game areas.
*/
class CJourney2Location : public CBase
{
public:
    /// Creation of the class with cleanup stack handling
	static CJourney2Location* NewL();

    /// Constructors
    CJourney2Location();

    /// Initialize contents of the class
	void ConstructL();

    /// Forget all areas, for starting a new game
	void ResetL();

    /// Destructor
    ~CJourney2Location();
    
public:   // Own functions
    /**
    * Opens the telephony server.
    */
    void OpenTelServerL();
    
    /**
    * Closes the telephony server.
    */
    void CloseTelServer();

    /**
    * Returns the current cell id. Requires an open telephony server.
    * @return the current cell id. -1 if the telephony server is not open.
    */
    TUint GetCellIdL();

	/**
	* The next room can be reached in the story - activate it so that a cell
	* id can be assigned to it when the user enters a new cell.
	*/
	void ActivateNextRoom();

	/**
	* Callback-function that should be executed periodically.
	* Checks the current cell id and tests if it is known or not.
	* In any case, it will return a room ID, or, if there were problems
	* or all rooms are assigned and the user got to a new one,
	* it will return NO_ROOM.
	*/
	TInt DoLocationCheckL();

	/**
	* Checks if the cell ID is known, if yes it will return the
	* room ID. If not, returns NO_ROOM.
	*/
	TInt IsCellIdKnown(const TUint aCellId);

	/**
	* Get the ID of the room that was determined during the last location check.
	*/
	TInt GetLastRoomId();

    /**
    * Write the saved cell and area data to the stream.
    * @param aStream the stream to write the information to.
    */
    void ExternalizeL(RWriteStream& aStream) const;

    /**
    * Read the location data from the stream and save it in the member variables.
    * @param aStream the stream to get the information from.
    */
    void InternalizeL(RReadStream& aStream);

public: // Data

private:
	/**
	* Array storing information about the individual areas.
	*/
	RArray<TRoomCellInfo> iRoomCellInfos;

	/**
	* Number of rooms that are already assigned with cell ids.
	*/
	TInt iNumAssignedRooms;

	/**
	* Saves the time when the previous NEW room was found. In a defined grace period,
	* all other cell ids will only be added as alternative cell ids for that room instead
	* of being declared as an own room.
	*/
	TTime iFoundNewRoomAtTime;

	/**
	* Stores the time of the previous room change to be able to define a minimum stay time
	* and prevent continuous switching between rooms.
	*/
	TTime iPrevRoomChangeAtTime;

	/**
	* Save the room id of the last check to be able to return it when entering an undefined
	* cell and not searching for a new room. Also to determine if the user changed the room.
	*/
	TInt iRoomIdOfLastCheck;

	TInt iWantToChangeToRoomId;

	TInt iNumSuccessiveRoomChangeApplications;

private:    // Data
    /**
    * Whether a connection to the telephony server has been established.
    */
    TBool iTelServerOpen;

    /**
    * The telephony server.
    */
    RTelServer iTelServer;

    /**
    * The phone, used to get the cell id.
    */
#ifdef __UIQ__
    RMobilePhone iPhone;
#else
    RBasicGsmPhone iPhone;
#endif

	/**
	* If true, it's allowed to find a new room. If false, going into an undefined cell will
	* return the previous room id.
	*/
	TBool iNextRoomActivated;

	/**
	* Only the case for the first location check. This deactivates the feature that a cell id for another
	* room has to occur three times before switching, as it would first display the previous room, even if
	* the player continued the game somewhere else.
	*/
	TBool iJustStartedGame;

#if defined(__WINS__)
	TInt iUseCellId;
#endif

    TFileName iTsyName;

};

#endif
