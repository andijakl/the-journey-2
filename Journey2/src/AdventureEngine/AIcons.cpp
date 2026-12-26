#include "AIcons.h"


// Constructor
//------------------------------------------------------------------------------
CAIcons::CAIcons(CAInventory* aInventory, TJourney2SharedData& aSharedData)
:
	iInventory(aInventory),
	iCurMenuLevel(LEVEL_CLOSED),
	iIconsActivated(ETrue),
	iSharedData(aSharedData)
{
	iCurIcon = ICON_LOOK;

}

//------------------------------------------------------------------------------
void CAIcons::ConstructL()
{
}

//------------------------------------------------------------------------------
void CAIcons::InitializeL(TSize aIconSize, CFbsBitmap* aBmpNumbers, CFbsBitmap* aBmpNumbersM)
{
	iIconSize = aIconSize;
	iBmpNumbers = aBmpNumbers;
	iBmpNumbersM = aBmpNumbersM;

	// Construct menus
	for (TInt i=0; i<NUM_ICONS; i++)
	{
        iMenus[i] = CMenu::NewL(i, TPoint(iIconSize.iWidth * i + 1, iIconSize.iHeight), iTopLeft, NO_TEXT, NO_TEXT, iSharedData, iBmpNumbers, iBmpNumbersM);
	}

}

// Destructor
//------------------------------------------------------------------------------
CAIcons::~CAIcons()
{
	for (TInt i=0; i<NUM_ICONS; i++)
	{
		delete iMenus[i];
	}
}


//------------------------------------------------------------------------------
void CAIcons::ImportRoom(CARoom* aImportRoom)
{
	// Delete previously stored items (not of inventory)
	TInt i;
	for (i=0; i<(NUM_ICONS - 1); i++)
		iMenus[i]->ResetItems();

	// Get objects of new room
	TInt numOfRoomObjs = aImportRoom->GetNumOfObjects();
	TInt importRoomId = aImportRoom->iId;
	if (numOfRoomObjs > 0)
	{
		for (i=0; i<numOfRoomObjs; i++)
		{
			CAObj* tempObj = aImportRoom->GetObject(i);
			if (tempObj->IsVisible())
			{
				TInt curObjId = tempObj->iId;
				TInt curObjNameResId = tempObj->iNameResId;
				// Look items
				// Every item always has to have a look info, so add it without checking.
				AddToItemsArray(ICON_LOOK, curObjId, curObjNameResId);
				// Use items
				if (tempObj->HasUseInfo(importRoomId))
					AddToItemsArray(ICON_USE, curObjId, curObjNameResId);
				// Take items
				if (tempObj->HasTakeInfo())
					AddToItemsArray(ICON_TAKE, curObjId, curObjNameResId);
				// Talk items
				if (tempObj->HasTalkInfo())
					AddToItemsArray(ICON_TALK, curObjId, curObjNameResId);
			}
		}
		// Put the room itself to the end of the list
		TInt notImportantHere;
		TInt roomDescResId;
		aImportRoom->GetLatestRoomInfo(roomDescResId, notImportantHere, notImportantHere);
		if (roomDescResId != NO_TEXT)
			AddToItemsArray(ICON_LOOK, CUR_ROOM, aImportRoom->iNameResId);
	}

	// Calculate the sizes of the menus. Also important for the menu to determine
	// the number of visible items.
	for (i=0; i<(NUM_ICONS - 1); i++)
	{
		iMenus[i]->CalculateSize();
		// Make sure that no object x is selected if only x-1 objects are available
		// (that could happen when an object is removed from a menu, for example
		// with a take action).
		iMenus[i]->CheckItemSelection();
	}

	// if the icon that was previously selected is now no longer available,
	// select the look icon
	if (iMenus[iCurIcon]->GetNumOfVisibleItems() == 0)
		iCurIcon = ICON_LOOK;

	// Save a reference to this room.
	iCurRoom = aImportRoom;
}

//------------------------------------------------------------------------------
void CAIcons::AddToItemsArray(TInt aWhichIcon, TInt aObjId, TInt aNameTextResId)
{
	iMenus[aWhichIcon]->AddItemL(aNameTextResId, aObjId, NO_OBJ, ETrue);
}

//------------------------------------------------------------------------------
void CAIcons::RefreshInventoryL()
{
	iMenus[ICON_INV]->ResetItems();
	iMenus[ICON_INV]->ResetSubmenus();
	
	// Create submenu for inventory items
	CMenu* subMenu = CMenu::NewL(SUBMENU_ID_INV, TPoint(iIconSize.iWidth * ICON_INV + 1, iIconSize.iHeight + POPUP_BORDER), iTopRight, NO_TEXT, NO_TEXT, iSharedData,iBmpNumbers, iBmpNumbersM);
    CleanupStack::PushL(subMenu);
	subMenu->AddItemL(R_INV_LOOK, R_INV_LOOK, NO_OBJ, ETrue);
	subMenu->AddItemL(R_INV_USE, R_INV_USE, NO_OBJ, ETrue);
	

	// Create subsubmenu for "Use with Object..."
	if ((iCurRoom->GetNumOfVisibleObjectsWithType(Useable) + iCurRoom->GetNumOfVisibleObjectsWithType(Person)) > 0)
	{
		CMenu* useWithObjSubMenu = CMenu::NewL(SUBMENU_ID_USEWITHOBJ, TPoint(1, iIconSize.iHeight + POPUP_BORDER * 2), iTopLeft, NO_TEXT, NO_TEXT, iSharedData, iBmpNumbers, iBmpNumbersM);
		subMenu->AddSubmenuL(useWithObjSubMenu);
		for (TInt i = 0; i < iCurRoom->GetNumOfObjects(); i++)
		{
			CAObj* curObj = iCurRoom->GetObject(i);
			if (curObj->IsVisible() && (curObj->iType == Useable || curObj->iType == Person))
			{
				// Valid object - add to list
				useWithObjSubMenu->AddItemL(curObj->iNameResId, curObj->iId, NO_OBJ, ETrue);
			}
		}
		useWithObjSubMenu->CalculateSize();
		subMenu->AddItemL(R_INV_USEWITHOBJ, R_INV_USEWITHOBJ, SUBMENU_ID_USEWITHOBJ, ETrue);
	}

	// Create submenu for "Use with Inventory..."
    CMenu* useWithInvSubMenu = CMenu::NewL(SUBMENU_ID_USEWITHINV, TPoint(1, iIconSize.iHeight + POPUP_BORDER * 2), iTopLeft, NO_TEXT, NO_TEXT, iSharedData, iBmpNumbers, iBmpNumbersM);
    CleanupStack::PushL(useWithInvSubMenu);

	// Add the inventory items
	TInt numOfVisibleInvObjs = 0;
	for (TInt i=0;i<iInventory->GetNumOfObjects();i++)
	{
		CAObj* tempObj = iInventory->GetObject(i);

		if (tempObj->IsVisible())
		{
			iMenus[ICON_INV]->AddItemL(tempObj->iNameResId, tempObj->iId, SUBMENU_ID_INV, ETrue);
			useWithInvSubMenu->AddItemL(tempObj->iNameResId, tempObj->iId, NO_OBJ, ETrue);
			numOfVisibleInvObjs++;
		}
	}

	if (numOfVisibleInvObjs > 1)
	{
		useWithInvSubMenu->CalculateSize();
        CleanupStack::Pop(useWithInvSubMenu);
		subMenu->AddSubmenuL(useWithInvSubMenu);
		subMenu->AddItemL(R_INV_USEWITHINV, R_INV_USEWITHINV, SUBMENU_ID_USEWITHINV, ETrue);
	}
	else
    {
        CleanupStack::PopAndDestroy(useWithInvSubMenu);
    }

	subMenu->CalculateSize();
    CleanupStack::Pop(subMenu);
	iMenus[ICON_INV]->AddSubmenuL(subMenu);

	iMenus[ICON_INV]->CalculateSize();
	
	// if the icon that was previously selected is now no longer available,
	// select the look icon
	if (iMenus[iCurIcon]->GetNumOfVisibleItems() == 0)
		iCurIcon = ICON_LOOK;
}

//------------------------------------------------------------------------------
TInt CAIcons::GetSelectedIcon()
{
	return iCurIcon;
}


//------------------------------------------------------------------------------
TInt CAIcons::GetSelectedItemObjId()
{
	return iMenus[iCurIcon]->GetMySelectedItemId();
}

//------------------------------------------------------------------------------
TInt CAIcons::GetMenuAction(TInt aAnalyzeOkReturnId)
{
	TInt menuAction = iCurIcon;
	if (iCurIcon == ICON_INV)
	{
		if (aAnalyzeOkReturnId == R_INV_LOOK)
			menuAction = ICON_LOOK;
		else if (aAnalyzeOkReturnId == R_INV_USE)
			menuAction = ICON_USE;
		else
			menuAction = ICON_USEWITH;
	}
	return menuAction;
}

//------------------------------------------------------------------------------
TBool CAIcons::SetSelectedIcon(TInt aSelectIcon)
{
	TBool returnVar = ETrue;
	if (aSelectIcon >= 0 && aSelectIcon < NUM_ICONS && iMenus[aSelectIcon]->GetNumOfVisibleItems() > 0)
	{
		// Set the currently selected icon to the parameter only
		// if this icon is active
		iCurIcon = aSelectIcon;
	}
	else
	{
		returnVar = EFalse;
		// If the icon is not active, leave the selection at the current
		// position...
		if (iMenus[iCurIcon]->GetNumOfVisibleItems() == 0)
		{
			// unless this position is empty as well. In that case, search
			// for an active icon and set that one as selected.
			iCurIcon = NUM_ICONS + 1;
			for (TInt i=0; i < NUM_ICONS; i++)
			{
				if (iMenus[i]->GetNumOfVisibleItems() > 0)
				{
					iCurIcon = i;
					break;
				}
			}
			// If no active icon was found, set the iCurIcon to 0.
			if (iCurIcon > NUM_ICONS)
				iCurIcon = 0;
			
		}
	}
	return returnVar;
}

//------------------------------------------------------------------------------
TInt CAIcons::GetNumItems(TInt aForWhichIcon)
{
	if (iIconsActivated)
		return iMenus[aForWhichIcon]->GetNumOfVisibleItems();
	else
		return 0;
}

//------------------------------------------------------------------------------
TInt CAIcons::HandlePointerEvent(TPoint aPosition, TBool& aHandledAction)
{
    TInt returnVar = NO_OBJ;
    aHandledAction = EFalse;
    // Check if an icon was selected
    if (aPosition.iY >= 0 && aPosition.iY < iIconSize.iHeight - POPUP_BORDER)
    {
        // In y-area of icons, check which one was selected
        TInt selectedIcon = aPosition.iX / iIconSize.iWidth;
        TBool success = SetSelectedIcon(selectedIcon);
        if (success)
        {
            OpenPopUp();
            CheckInventorySubmenu(EFalse);
        }
        aHandledAction = ETrue;
    }
    else if (IsPopupActive())
    {
        // Check if menu is open and menu item was selected
        returnVar = iMenus[iCurIcon]->HandlePointerEvent(aPosition, aHandledAction);
        CheckInventorySubmenu(ETrue);
    }
    return returnVar;
}

//------------------------------------------------------------------------------
TInt CAIcons::HandleJoystickPress()
{
    CheckInventorySubmenu(EFalse);
	return iMenus[iCurIcon]->HandleOk();
}


//------------------------------------------------------------------------------
void CAIcons::CheckInventorySubmenu(TBool aForceCheck)
{
	if (iCurIcon == ICON_INV)
    {
        if (aForceCheck || (!aForceCheck && iMenus[ICON_INV]->iSubmenuActiveId == NO_OBJ))
	    {
		    // The player is about to open a submenu of the inventory icon.
		    // We have to remove the object for which he wants to display the use with
		    // menus from the use with inventory list.
		    CMenu* useWithSubmenu = iMenus[ICON_INV]->GetSubmenuWithId(SUBMENU_ID_USEWITHINV, ETrue);
		    if (useWithSubmenu)
		    {
			    // A submenu is available (that is not the case with only one item in the inventory)
			    useWithSubmenu->SetAllItemsVisible();
			    useWithSubmenu->SetItemVisibility(iMenus[ICON_INV]->GetMySelectedItemId(), EFalse);
			    useWithSubmenu->CalculateSize();
		    }
		    // Test if we have to remove the Use command
		    // For that, first get the object that the user selected
		    CAObj* tempObj = iInventory->GetObjectWithId(iMenus[ICON_INV]->GetMySelectedItemId());
		    // Then determine if this object has a use info for this room id
		    // (this also includes a fail text if the user is not in the valid room)
            if (tempObj)
            {
		        TBool invObjHasUseInfo = tempObj->HasUseInfo(iCurRoom->iId);

		        // Check if we have to dim / make visible the use menu item
		        CMenu* invSubmenu = iMenus[ICON_INV]->GetSubmenuWithId(SUBMENU_ID_INV, EFalse);
		        if (invSubmenu->GetItemVisibility(R_INV_USE) != invObjHasUseInfo)
		        {
			        // Only set item visibility if what we want to apply isn't already there.
			        invSubmenu->SetItemVisibility(R_INV_USE, invObjHasUseInfo);
			        invSubmenu->CalculateSize();
		        }
            }
        }
	}
}

//------------------------------------------------------------------------------
void CAIcons::HandleJoystickMove(eMoveDir aMoveDir)
{
	switch (aMoveDir)
	{
	case iRight:
		{
			if (iCurMenuLevel == LEVEL_CLOSED || iCurMenuLevel == LEVEL_ICONS)
			{
				for (TInt i=0; i < NUM_ICONS; i++)
				{
					iCurIcon++;
					if (iCurIcon >= NUM_ICONS) { iCurIcon = 0; }
					if (iMenus[iCurIcon]->GetNumOfVisibleItems() != 0)
						break;
				}
			}
			break;
		}
	case iLeft:
		{
			if (iCurMenuLevel == LEVEL_CLOSED || iCurMenuLevel == LEVEL_ICONS)
			{
				for (TInt i=0; i < NUM_ICONS; i++)
				{
					iCurIcon--;
					if (iCurIcon < 0) { iCurIcon = NUM_ICONS - 1; }
					if (iMenus[iCurIcon]->GetNumOfVisibleItems() != 0)
						break;
				}
			}
			break;
		}
	case iUp:
		{
			iMenus[iCurIcon]->HandleJoystickMove(iUp);
			break;
		}
	case iDown:
		{
			iMenus[iCurIcon]->HandleJoystickMove(iDown);
			break;
		}

	}
}

//------------------------------------------------------------------------------
TBool CAIcons::HandleNumberKey(TInt aNumber)
{
	TBool doOk = EFalse;
	if (iIconsActivated)
	{
		if (iCurMenuLevel == LEVEL_CLOSED)
		{
			aNumber--;
			if (aNumber >= 0 && aNumber < NUM_ICONS)
			{
				if (iMenus[aNumber]->GetNumOfVisibleItems() > 0)
				{
					iCurIcon = aNumber;
					iCurMenuLevel = LEVEL_ICONS;
				}
			}
		}
		else
		{
			doOk = iMenus[iCurIcon]->SetSelectedItemNum(aNumber);
		}
	}
	return doOk;

}


//------------------------------------------------------------------------------
void CAIcons::OpenPopUp()
{
	if (iIconsActivated)
	{
		if (iCurMenuLevel == LEVEL_CLOSED && iMenus[iCurIcon]->GetNumOfVisibleItems() > 0)
		{
			iCurMenuLevel = LEVEL_ICONS;
		}
	}

}

//------------------------------------------------------------------------------
void CAIcons::ClosePopUp()
{
	iCurMenuLevel = LEVEL_CLOSED;
	iMenus[iCurIcon]->CloseAllSubmenus();
}

//------------------------------------------------------------------------------
void CAIcons::HandleBack()
{
	if (iMenus[iCurIcon]->HandleBack())
		iCurMenuLevel = LEVEL_CLOSED;
}

//------------------------------------------------------------------------------
TBool CAIcons::IsPopupActive()
{
	return iCurMenuLevel != LEVEL_CLOSED;
}

//------------------------------------------------------------------------------
TBool CAIcons::IsInSelectionMenu()
{
	// In the topmost level there are always items selected except in the inventory menu...
	TBool selectedItem = EFalse;
	if (iCurMenuLevel == LEVEL_ICONS && iCurIcon != ICON_INV && GetNumItems(iCurIcon) > 0)
		selectedItem = ETrue;

	// ... except in the inventory menu.
	/*if (iCurIcon == ICON_INV)
		if ((iCurMenuLevel == LEVEL_SUBMENU && iCurItem[LEVEL_SUBMENU] < 2) || iCurMenuLevel == LEVEL_USEWITH)
			// If we're in the inventory, an item is only selected if we're in the 1st submenu
			// and the first two actions are selected (look, use), or when we're in the usewith submenu
			// level, which only consists of objects and is therefore also always true.
			selectedItem = ETrue;
*/


	return selectedItem;
}

//------------------------------------------------------------------------------
void CAIcons::SetIconsActivated(TBool aIconsActivated)
{
	if (!aIconsActivated)
		// Deactivate the menu
		ClosePopUp();

	iIconsActivated = aIconsActivated;
}

//------------------------------------------------------------------------------
void CAIcons::DrawPopUp(CFbsBitmap* aBmp, CFbsBitGc* aBmpGc, TBool aDrawMenuNumbers)
{
	if (iCurMenuLevel != LEVEL_CLOSED)
	{
		iMenus[iCurIcon]->Draw(aBmp, aBmpGc, aDrawMenuNumbers);

	}
}


// End of file.
