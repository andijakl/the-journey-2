/*
* ============================================================================
*  Name     : CJourney2Engine from Journey2Engine.h
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Description:
*     The game-engine. Handles the control of the gameflow.
*  Version  : 1.00
*  Copyright: Schlabo Systems 2004
* ============================================================================
*/

#ifndef __JOURNEY2ENGINE_H__
#define __JOURNEY2ENGINE_H__

#include <f32file.h>
#include <s32file.h>

#include "bitmapmethods.h"

#include "Journey2Location.h"
#include "Journey2Story.h"
#include "Journey2Functions.h"
#include "Journey2CGame.h"
#include "Journey2SharedData.h"

#include "Journey2.hrh"

#include "ADataTypes.h"
#include "AWorld.h"
#include "AInventory.h"
#include "ARoom.h"
#include "ARoomState.h"
#include "AObj.h"
#include "AObjState.h"
#include "AObjTakeableState.h"
#include "AObjUseableState.h"
#include "AObjPersonState.h"
#include "AObjInventoryState.h"
#include "AAction.h"
#include "AIcons.h"

#include "GameTextDefines.h"

#define DELETE_AND_NULLZ(p)		{delete p; p = NULL;}

class CJourney2CGame;

// Number of different default texts for use with failures
#define NUM_USEWITH_FAIL		5

#define NUM_BITMAPS     3
/**
* The bitmaps that are stored as member variables of the CJourney2Engine-class.
* The first three are symbols, their values of the enumeration are also used
* in CJourney2CGame->iDrawSymbols[...]
*/
enum TBitmaps
{
    ESymbolUp = 0,
    ESymbolDown,
    ESymbolOk
};

/**
* Game Engine.
* Handles and manages functions related to the gameplay.
*/
class CJourney2Engine : public CCoeControl
{
public:
	static CJourney2Engine* NewL(CJourney2CGame* aOwningControl, TJourney2SharedData& aSharedData);

    /// Constructors
    CJourney2Engine(CJourney2CGame* aOwningControl, TJourney2SharedData& aSharedData);

    /// Initialize contents of the class
	void ConstructL();

    /// Destructor
    ~CJourney2Engine();

public:     // Own public functions
    /**
    * Continues a game using the savegame file. If no file is found,
    * a new game will be started. Called once after initializing this class.
    */
    void ContinueGameL();

    /**
    * Starts a new game. Called once after initializing this class.
    */
    void StartNewGameL();

    /**
    * Take the appropriate action when the joystick is pressed. If the game
    * is not in search or wait mode, this is a progress to the next part.
    */
    void HandleJoystickPressL();

    TBool HandlePointerEventL(TPoint aPosition);

	TBool IsCutsceneActive();
    
    /**
    * Save the current game progress to a file.
    */
    void SaveGameProgressL();

    /**
    * Deletes the game progress file.
    */
    void DeleteGameProgress();

    /**
    * Returns whether the game progress file exists and has the correct
	* adventure engine version.
    * @return ETrue if a game progress file was found.
    */
	TBool GameProgressFileExists();

	/**
	* Opens the game progress file and checks if the stored data was created
	* by the same adventure engine version as this application uses.
	* @return ETrue if the progress file has the correct version.
	*/
	TBool CheckProgressFileVersionL();
	
    /**
    * Displays the correct text, location picture and text according to the game
    * progress and state.
    */
    void UpdateScreenL(TInt aCurrentRoomId);

private:

	void HandleActionsL(TInt aNumActions, RPointerArray<TAAction> aActions);

	void HandleActionL(TAAction* aAction);

    void NextCutsceneL();
    void HandleObjectSelectionL(TInt aObjId);

    /**
    * Load the game progress from a file.
    */
    void LoadGameProgressL();

    /**
    * Write the game progress to the specified file.
    */
    void WriteGameProgressL(const TDesC& aFileName);

    /**
    * Remove everything that was loaded, to be able to start a new game.
    */
    void ResetGameProgressL();

    /**
    * Start the timer when waiting for the user to return to an area or when
    * searching for a new area.
    */
    void StartTimerL();

    /**
    * Stops the timer when the search is complete or the game is exited.
    */
    void StopTimer();

    /**
    * The timer callback function. Has to be static to be called by the active
    * object of the timer.
    * @param aObject this class.
    * @return whether the timer should continue.
    */
    static TInt TimerCallBackL(TAny* aObject);

    /**
    * The non-static timer function that does the work.
    * @return whether the timer should continue.
    */
    TInt DoCallBackL();

public: // Own public data
    /**
    * An instance of the story class containing the game information.
    */
    CJourney2Story* iStory;
    	
	CAWorld* iWorld;

	CAInventory* iInventory;

	CAIcons* iIcons;

	TInt iCurrentRoomId;

	TBool iRegistered;

	TBool iCallInProgress;

private:

    /**
    * An instance of the location tracking and management class.
    */
    CJourney2Location* iLocation;
    
    /**
    * A pointer back to the owning container class.
    */
    CJourney2CGame* iOwningControl;

    /**
    * The periodic timer used to do periodic checks of the cell id.
    */
    CPeriodic* iPeriodicTimer;

    /**
    * The file server for saving the game progress.
    */
    RFs iFileServerSession;

    /**
    * This variable is set to true when the game is first started. This is used in the following way:
    * When no cell id can be determined (for example no reception), the should display an
    * information message - but only when starting the game. If there is no reception for
    * a short time within the game, this should not grab the player out of the game experience.
    */
    TBool iJustStartedGame;


	TInt iCurUseWithFailTextResId;

	TInt iActiveCutsceneId;

	TBool iLocationSearchActive;

	TJourney2SharedData& iSharedData;
	
	CPeriodic* iPeriodic;
    
};

#endif
