/*
* ============================================================================
*  Name     : CAIcons from Journey2Icons.h
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Description:
*     Handles the action-icons and the interaction with them.
*  Version  : 1.00
*  Copyright: Schlabo Systems 2004
* ============================================================================
*/

#ifndef __JOURNEY2ICONS_H__
#define __JOURNEY2ICONS_H__

#include <eikenv.h>
#include <journey2.rsg>
#include <gdi.h>
#include "ADataTypes.h"
#include "AInventory.h"
#include "ARoom.h"
#include "AObj.h"
#include "Menu.h"
#include "Journey2SharedData.h"

#include <coecntrl.h>
//#include <eikapp.h>

#define NUM_ICONS		5

#define CONT_OBJ_ID		0
#define CONT_TEXT_ID	1
#define CONT_WIDTH		

#define LEVEL_CLOSED	-1
#define LEVEL_ICONS		0
//#define LEVEL_SUBMENU	1	// NO LONGER IN USE
//#define LEVEL_USEWITH	2	// NO LONGER IN USE

#define SUBMENU_ID_INV			1
#define SUBMENU_ID_USEWITHOBJ	2
#define SUBMENU_ID_USEWITHINV	3

class CAIcons : public CCoeControl
{
public:
    /// Constructors
    CAIcons(CAInventory* aInventory, TJourney2SharedData& aSharedData);

    /// Initialize contents of the class
	void ConstructL();

    /// Destructor
    virtual ~CAIcons();

	
public:		// Own functions
	/**
	 * Setup function that only needs to be called once at startup. Specifies the size of the
	 * icon-bitmaps and creates menu-class instances.
	 */
	void InitializeL(TSize aIconSize, CFbsBitmap* aBmpNumbers, CFbsBitmap* aBmpNumbersM);

	/**
	 * Fills the icons with items according to the objects which are
	 * available in this room.
	 */
	void ImportRoom(CARoom* aImportRoom);

	/**
	 * Refreshes the inventory item list.
	 */
	void RefreshInventoryL();

	/**
	 * Sets the selected icon.
	 */
	TBool SetSelectedIcon(TInt aSelectIcon);

	/**
	 * Get the main selected icon. If the user is in an inventory submenu,
	 * this function will still return that he's in the inventory icon.
	 */
	TInt GetSelectedIcon();

	/**
	 * Get the object ID of the object that's currently selected.
	 */
	TInt GetSelectedItemObjId();

	/**
	 * Works almost like GetSelectedIcon, with the difference that if the player
	 * is in the inventory submenus, the inventory action is returned. 
	 * That means that if the user wants to look at an inventory
	 * item, this function will return the look command.
	 */
	TInt GetMenuAction(TInt aAnalyzeOkReturnId);

    TInt HandlePointerEvent(TPoint aPosition, TBool& aHandledAction);

	TInt HandleJoystickPress();

	/**
	 * Handle left and right, up and down joystick movements.
	 */
	void HandleJoystickMove(eMoveDir aMoveDir);

	/**
	 * Handle a number key to either open a menu or select an item.
	 * @return ETrue when something has been changed, EFalse when the item has
	 * already been selected before.
	 */
	TBool HandleNumberKey(TInt aNumber);

	/**
	 * Opens a dropdown popup containing the items. If the user is in the inventory
	 * part, any further calls to this function will open the according submenu
	 * (if available).
	 */
	void OpenPopUp();

	/**
	 * Completely closes the popup.
	 */
	void ClosePopUp();

	/**
	 * Go one level back.
	 */
	void HandleBack();

	/**
	 * Returns if a popup dropdown list is currently open or if nothing is open at all.
	 */
	TBool IsPopupActive();
	
	/** 
	 * Gets the number of items that are in the dropdown list of the according icon.
	 */
	TInt GetNumItems(TInt aForWhichIcon);

	/**
	 * If this function returns true, the UI is currently in a menu state where 
	 * pressing the joystick will select an entry.
	 */
	TBool IsInSelectionMenu();


	void SetIconsActivated(TBool aIconsActivated);

	/**
	 * Draw the popup for this icon containing all available items.
	 */
	void DrawPopUp(CFbsBitmap* aBmp, CFbsBitGc* aBmpGc, TBool aDrawMenuNumbers);

private:	// Private Functions
	void AddToItemsArray(TInt aWhichIcon, TInt aObjId, TInt aNameTextResId);

    void CheckInventorySubmenu(TBool aForceCheck);

public:		// Data


private:    // Data
	CARoom* iCurRoom;
	
	CAInventory*	iInventory;

	CMenu* iMenus[NUM_ICONS];

	/**
	 * Text IDs of the action-menu for inventory items.
	 */
	TInt iInvMenuTextIds[4];

	/**
	 * In which menu level the user currently is.
	 * LEVEL_CLOSED == no popup active.
	 */
	TInt iCurMenuLevel;

	/**
	 * Number of the currently selected icon (5 symbols at the top of the screen).
	 */ 
	TInt iCurIcon;

	/**
	 * Size of an individual icon.
	 */
	TSize iIconSize;

	TBool iIconsActivated;

	CFbsBitmap* iBmpNumbers;
	CFbsBitmap* iBmpNumbersM;
	
	TJourney2SharedData& iSharedData;
};


#endif
