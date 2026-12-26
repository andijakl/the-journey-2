#ifndef __JOURNEY2MENU_H__
#define __JOURNEY2MENU_H__

#include <eikenv.h>
#include <coecntrl.h>
#include "ADataTypes.h"
#include "Journey2SharedData.h"

#ifdef __UIQ__
#include <gulfont.h>
#endif

_LIT(KCharLinefeed, "\n");
_LIT(KCharLinefeed2, "~");

typedef enum {
	iTopLeft,
	iCenter,
	iTopRight
} ePosSpecifies;

#ifdef __UIQ__
#define TEXT_Y_OFFSET       2.0f
#define FIRSTLINE_Y_OFFSET  1.8f
#else
#define TEXT_Y_OFFSET       1.5f
#define FIRSTLINE_Y_OFFSET  1.4f
#endif

#define NUMBER_WIDTH	3
#define NUMBER_HEIGHT	5

class TMenuItemInfo
{
public:
    TMenuItemInfo(TInt aItemTextResId, TInt aCommandId, TInt aSubmenuId, TBool aVisible);
public:
	TInt iItemTextResId;
	TInt iCommandId;
	TInt iSubmenuId;
	TBool iVisible;
};

class CMenu : public CCoeControl
{
public:
	static CMenu* NewL(TInt aId, TPoint aPos, ePosSpecifies aAlignTo, TInt aTitleTextResId, TInt aSubTextResId, TJourney2SharedData& aSharedData, CFbsBitmap* aBmpNumbers, CFbsBitmap* aBmpNumbersM);

    /// Constructors
    CMenu(TInt aId, TPoint aPos, ePosSpecifies aAlignTo, TInt aTitleTextResId, TInt aSubTextResId, TJourney2SharedData& aSharedData);

    /// Initialize contents of the class
	void ConstructL(CFbsBitmap* aBmpNumbers, CFbsBitmap* aBmpNumbersM);

    /// Destructor
    virtual ~CMenu();

public:     // Own public functions
	/**
	 * Add a reference to a submenu.
	 */
	void AddSubmenuL(CMenu* aSubmenu);

	/**
	 * Add a menu item.
	 */
	void AddItemL(TInt aItemTextResId, TInt aCommandId, TInt aSubmenuId, TBool aVisible);

	void SetNumberDisplay(TBool aNumbersOnOff);

	/**
	 * Resets the item lists. Has to be called before refilling the menu.
	 */
	void ResetItems();

	/**
	 * Resets the submenus. Has to be called before recreating the submenus.
	 */
	void ResetSubmenus();

	/**
	 * Returns the submenu object with the specified ID
	 * @param aId the ID of the submenu to return.
	 */
	CMenu* GetSubmenuWithId(TInt aId, TBool aSubMenuSearch);

	/**
	 * After adding all items, call this method to calculate the real position
	 * and size of the popup window. Has to be done once before it can be drawn.
	 * If not called manually, it will be called automatically with the first Draw.
	 */
	void CalculateSize();

	/**
	 * Draws the window to the graphics context.
	 */
	void Draw(CFbsBitmap* aBmp, CBitmapContext* aBmpGc, TBool aDrawNumbers);
	
	/**
	 * Draw the background rectangle of the menu.
	 */
	void DrawMenuRectangle(CFbsBitmap* aBmp, CBitmapContext* aBmpGc, TRect aRect);

	/**
	 * Handle up and down joystick movements.
	 */
	void HandleJoystickMove(eMoveDir aMoveDir);

	/**
	 * Should be called when left softkey or Joystick button is pressed
	 * @return ID of the command if one was selected, or NO_OBJ if nothing
	 * happened (for example if the user went into a submenu)
	 */
	TInt HandleOk();

    TInt HandlePointerEvent(TPoint aPosition, TBool& aHandledAction);

	/**
	 * Sets the item with the specified id as selected.
	 */
	void SetMySelectedItemId(TInt aCommandId);

	/**
	 * Sets the item in the specified line as selected.
	 * @return ETrue when something has changed and the screen needs to be updated
	 * EFalse when the same item was already selected.
	 */
	TBool SetSelectedItemNum(TInt aItemNum);

	void CheckItemSelection();

	/**
	 * Gets the ID of the item that is selected in this hierarchy level.
	 */
	TInt GetMySelectedItemId();

	void SetAllItemsVisible();
	void SetItemVisibility(TInt aItemId, TBool aVisible);
	TBool GetItemVisibility(TInt aItemId);

	TInt GetNumOfVisibleItems();

	/**
	 * Go one step back in the hierarchy.
	 * @return ETrue if this menu has no open submenu.
	 *			EFalse if this menu has an open submenu.
	 */
	TBool HandleBack();

	void OpenSubmenuWithId(TInt aSubmenuId);

	void CloseAllSubmenus();


private:    // Own private functions
	/**
	 * Analyze the subtext and get the maximum width. Also searches for the
	 * linebreak characters and caches the positions at which linebreaks are.
	 * @return the maximum width of the subtext, 0 if there is none.
	 */
	TInt AnalyzeSubText();

	/**
	 * Get the width of the line with the specified font. Maximum chars: 30.
	 * @return width of the text.
	 */
	TInt GetWidthOfLineL(TInt aTextResId, const CFont* aFont);

	/**
	 * Checks if a rectangle defined by the point and the size goes over the border
	 * of the screen. If it does, it will be moved so that it does fit on the screen.
	 * Note: Does not check if the rectangle is bigger than the screen!
	 */
	void CheckAlignPoint(TPoint& aPoint, TSize& aSize);

	void DarkenArea(CFbsBitmap* aBmp, TInt aStartX, TInt aStartY, TInt aWidth, TInt aHeight);

	/**
	 * Draws a bright background line behind the position
	 * of the currently selected item.
	 */
	void DrawHighlightLine(CBitmapContext* aBmpGc, TInt aAdditionalOffset);
	
	/**
	 * Draw the text resource ID in the specified line relative to the position
	 * of the popup window. An additional offset can be specified to seperate
	 * the items from the title and subtext.
	 */
	void DrawTextForLine(CBitmapContext* aBmpGc, TInt aTextResourceId, TInt aNumLine, TInt aAdditionalOffset, const CFont* aFont, TBool aDrawNumbers, TInt aNumItem);

	/**
	 * Draw the subtext to the bitmap. It handles the correct y position with/without
	 * the title itself.
	 */
	void DrawSubText(CBitmapContext* aBmpGc);

	/**
	 * Get the item that is currently selected.
	 */
	TMenuItemInfo* GetSelectedItem();

public:     // Public data
	/**
	 * The id of this submenu.
	 */
	TInt iId;
	
	/**
	 * If a submenu is active, this variable stores the ID of it. If no submenu
	 * is active, it will be NO_OBJ.
	 */
	TInt iSubmenuActiveId;

private:    // Private Data

	/**
	 * The reference point on which to align the menu window, according to the
	 * type specified by iAlignTo.
	 */
	TPoint iPos;

	/**
	 * Specifies which point of the window the iPos variable should reference.
	 * If the menu window is aligned to the center point, the menu items and text
	 * will also be displayed in a centered position.
	 */
	ePosSpecifies iAlignTo;

	/**
	 * The text resource ID of the title text. Has to be one line.
	 * NO_TEXT if the window should not have a title.
	 */
	TInt iTitleTextResId;

	/**
	 * The text resource ID of the subtext. Use \n to start a new line (line breaks
	 * will be added automatically by the class).
	 */
	TInt iSubTextResId;

	
	TBool iCalculatedSize;

	/**
	 * After CalculateSize() is called, the position of the window will be stored in
	 * this variable so that it does not have to be recalculated for every draw.
	 */
	TRect iPosRect;

	TInt iNumVisibleItems;

	/**
	 * The currently selected item. This does not directly correspond to the array position!
	 * (Because of invisible items).
	 */
	TInt iSelectedItemNum;

	
	const CFont* iFontUsed;
	const CFont* iTitleFont;
	TInt iFontHeight;
	TInt iFirstLineOffset;
	TInt iItemSeperation;
	TInt iTextYOffset;

	/**
	 * Store the references to the submenus.
	 */
	RPointerArray<TMenuItemInfo> iMenuItems;

	/**
	 * Store the references to the submenus.
	 */
	RPointerArray<CMenu> iSubmenus;

	RArray<TInt> iSubtextLineEndPos;
	
	CFbsBitmap* iBmpNumbers;
	CFbsBitmap* iBmpNumbersM;
	
	TJourney2SharedData& iSharedData;

};

#endif


// End of file.
