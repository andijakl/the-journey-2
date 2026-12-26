#include "Menu.h"


//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
TMenuItemInfo::TMenuItemInfo(TInt aItemTextResId, TInt aCommandId, TInt aSubmenuId, TBool aVisible)
:
	iItemTextResId(aItemTextResId),
	iCommandId(aCommandId),
	iSubmenuId(aSubmenuId),
	iVisible(aVisible)
{}


// Constructor
//------------------------------------------------------------------------------
CMenu::CMenu(TInt aId, TPoint aPos, ePosSpecifies aAlignTo, TInt aTitleTextResId, TInt aSubTextResId, TJourney2SharedData& aSharedData)
:
	iId(aId),
	iPos(aPos),
	iAlignTo(aAlignTo),
	iTitleTextResId(aTitleTextResId),
	iSubTextResId(aSubTextResId),
	iCalculatedSize(EFalse),
	iSharedData(aSharedData)
{
}
    
//------------------------------------------------------------------------------
CMenu* CMenu::NewL(TInt aId, TPoint aPos, ePosSpecifies aAlignTo, TInt aTitleTextResId, TInt aSubTextResId, TJourney2SharedData& aSharedData, CFbsBitmap* aBmpNumbers, CFbsBitmap* aBmpNumbersM)
{
	CMenu* self = new (ELeave) CMenu(aId, aPos, aAlignTo, aTitleTextResId, aSubTextResId, aSharedData);
	CleanupStack::PushL(self);
	self->ConstructL(aBmpNumbers, aBmpNumbersM);
    CleanupStack::Pop();        // self
	return self;
}


//------------------------------------------------------------------------------
void CMenu::ConstructL(CFbsBitmap* aBmpNumbers, CFbsBitmap* aBmpNumbersM)
{
#ifdef __UIQ__
    iFontUsed = iEikonEnv->Font(TLogicalFont(TLogicalFont::EView, TLogicalFont::ENormal, TZoomFactor()));
#else
	iFontUsed = iEikonEnv->DenseFont();
#endif
    iFontHeight = iFontUsed->AscentInPixels();
	iTextYOffset = (TInt)(iFontHeight * TEXT_Y_OFFSET);
	iFirstLineOffset = (TInt)(iFontHeight * FIRSTLINE_Y_OFFSET);
	iItemSeperation = (TInt)(iFontHeight / 2);
#ifdef __UIQ__
    iTitleFont = iEikonEnv->Font(TLogicalFont(TLogicalFont::ETitle, TLogicalFont::EBold, TZoomFactor()));
    //iTitleFont = iEikonEnv->LegendFont(); 
#else
    iTitleFont = iEikonEnv->AnnotationFont();  
#endif
	iSubmenuActiveId = NO_OBJ;
	iNumVisibleItems = 0;
	iBmpNumbers = aBmpNumbers;
	iBmpNumbersM = aBmpNumbersM;
}

// Destructor
//------------------------------------------------------------------------------
CMenu::~CMenu()
{
	iMenuItems.ResetAndDestroy();
	iMenuItems.Close();
	iSubmenus.ResetAndDestroy();
	iSubmenus.Close();
	iSubtextLineEndPos.Close();
}

//------------------------------------------------------------------------------
void CMenu::AddSubmenuL(CMenu* aSubmenu)
{
	User::LeaveIfError(iSubmenus.Append(aSubmenu));
}

//------------------------------------------------------------------------------
void CMenu::AddItemL(TInt aItemTextResId, TInt aCommandId, TInt aSubmenuId, TBool aVisible)
{
	User::LeaveIfError(iMenuItems.Append(new (ELeave) TMenuItemInfo(aItemTextResId, aCommandId, aSubmenuId, aVisible)));
}

//------------------------------------------------------------------------------
TInt CMenu::GetNumOfVisibleItems()
{
	return iNumVisibleItems;
}

//------------------------------------------------------------------------------
void CMenu::SetAllItemsVisible()
{
	TInt count = iMenuItems.Count();
	for (TInt i=0; i<count; i++)
		iMenuItems[i]->iVisible = ETrue;

}

//------------------------------------------------------------------------------
void CMenu::SetItemVisibility(TInt aItemId, TBool aVisible)
{
	TInt count = iMenuItems.Count();
	for (TInt i=0; i<count; i++)
	{
		if (iMenuItems[i]->iCommandId == aItemId)
		{
			iCalculatedSize = EFalse;
			iMenuItems[i]->iVisible = aVisible;
			break;
		}
	}
}

//------------------------------------------------------------------------------
TBool CMenu::GetItemVisibility(TInt aItemId)
{
	TBool itemVisible = EFalse;
	TInt count = iMenuItems.Count();
	for (TInt i=0; i<count; i++)
	{
		if (iMenuItems[i]->iCommandId == aItemId)
		{
			itemVisible = iMenuItems[i]->iVisible;
			break;
		}
	}
	return itemVisible;
}

//------------------------------------------------------------------------------
void CMenu::ResetItems()
{
	iMenuItems.ResetAndDestroy();
	iSubmenuActiveId = NO_OBJ;
	iNumVisibleItems = 0;
	iCalculatedSize = EFalse;
}

//------------------------------------------------------------------------------
void CMenu::ResetSubmenus()
{
	iSubmenus.ResetAndDestroy();
}


//------------------------------------------------------------------------------
void CMenu::CalculateSize()
{
	iCalculatedSize = ETrue;

	iMenuItems.Compress();
	iSubmenus.Compress();
	iSubtextLineEndPos.Compress();

	TInt numTotalLines = 0;
	TInt curMaxWidth = 0;
	TInt curWidth = 0;
	iNumVisibleItems = 0;

	// Get width of title
	if (iTitleTextResId != NO_TEXT)
	{
		curMaxWidth = GetWidthOfLineL(iTitleTextResId, iTitleFont);
		numTotalLines ++;
	}

	// Get maximum width of subtext
	curWidth = AnalyzeSubText();
	if (curWidth > curMaxWidth)
		curMaxWidth = curWidth;
	if (curWidth > 0)
		// If at least one line was found, add the number of lines
		// to the array (number of lines = number of line ends).
		numTotalLines += iSubtextLineEndPos.Count();

	// Get maximum width of menu items
	TInt menuItemsCount = iMenuItems.Count();
	for (TInt i=0; i<menuItemsCount; i++)
	{
		if (iMenuItems[i]->iVisible)
		{
			curWidth = GetWidthOfLineL(iMenuItems[i]->iItemTextResId, iFontUsed);
			if (curWidth > curMaxWidth)
				curMaxWidth = curWidth;
			numTotalLines++;
			iNumVisibleItems++;
		}
	}

	// Calculate the width and height of the popup window
	TSize popupSize(curMaxWidth + POPUP_BORDER * 2, numTotalLines * iTextYOffset + POPUP_BORDER * 2);
	TPoint alignPoint(iPos);

	// If there is a title or subtext, leave a space between that text and the items
	TBool useAdditionalOffset = ((iTitleTextResId != NO_TEXT) || (iSubTextResId != NO_TEXT));
	TInt itemSeperation = (useAdditionalOffset) ? iItemSeperation : 0;
	popupSize.iHeight += itemSeperation;

	// Make the popup window width bigger than the max line width so that it looks a bit better.
	popupSize.iWidth += POPUP_BORDER * 4;

	// Align the window and calculate the top left position of it.
	switch (iAlignTo)
	{
		case iTopLeft:
			{
				break;
			}
		case iCenter:
			{
				// Align point specifies the middle position of the window, so
				// substract half of the popup size from it.
				alignPoint.iX -= popupSize.iWidth / 2;
				alignPoint.iY -= popupSize.iHeight / 2;
				break;
			}
		case iTopRight:
			{
				alignPoint.iX -= popupSize.iWidth;
				break;
			}
	}
	CheckAlignPoint(alignPoint, popupSize);
	iPosRect.SetRect(alignPoint, popupSize);

	// Check if the selected item is valid
	CheckItemSelection();
}

//------------------------------------------------------------------------------
void CMenu::CheckAlignPoint(TPoint& aPoint, TSize& aSize)
{
	if (aPoint.iX + aSize.iWidth > SCREEN_WIDTH)
		// The shadow has the width of the popup-border, so there has
		// to be enough room on the right side of the menu. Otherwise
		// the shadow would also appear on the left side of the picture
		// (kind of line-break)
		aPoint.iX = SCREEN_WIDTH - aSize.iWidth - POPUP_BORDER;
	if (aPoint.iX < 1)
		aPoint.iX = 1;
	if (aPoint.iY + aSize.iHeight > POPUP_SCREEN_HEIGHT)
		aPoint.iY = POPUP_SCREEN_HEIGHT - aSize.iHeight - POPUP_BORDER;
	if (aPoint.iY < 1)
		aPoint.iY = 1;

}

//------------------------------------------------------------------------------
TInt CMenu::AnalyzeSubText()
{
	if (iSubTextResId == NO_TEXT)
		return 0;

	// First, clear the array.
	iSubtextLineEndPos.Close();

	// Search the subtext for linefeed chars and cache the ending positions
	// of the individual lines.
	HBufC* textRes;
	//textRes = CEikonEnv::Static()->AllocReadResourceLC(iSubTextResId);
	textRes = iSharedData.iResourceInterface->AllocReadAnyResourceLC(iSubTextResId);
	TPtrC analyzeSeg;
	TInt textLength = textRes->Length();
	TInt prevStartPos = 0;
	TInt maxFontWidth = 0;
	TBool addLineBreakPos = EFalse;

	for (TInt i=0; i<=textLength; i++)
	{
		addLineBreakPos = EFalse;
		// If we reached a linefeed-char
		if (i < textLength)
		{
			analyzeSeg.Set(textRes->Mid(i,1));
			if (analyzeSeg.Compare(KCharLinefeed) == 0 || analyzeSeg.Compare(KCharLinefeed2) == 0)
				addLineBreakPos = ETrue;
		}
		// ...or the end of the text...
		if (i == textLength)
			addLineBreakPos = ETrue;

		if (addLineBreakPos)
		{
			// ... Cache position
			iSubtextLineEndPos.Append(i);
			// Get width of this line
			TPtrC tempText(textRes->Mid(prevStartPos, i - prevStartPos));
			TInt curFontWidth = iFontUsed->TextWidthInPixels(tempText);
			if (curFontWidth > maxFontWidth)
				maxFontWidth = curFontWidth;

			prevStartPos = i+1;
		}
	}
	if (prevStartPos == 0)
	{
		// Only one line -> Maximum font width = Width of whole text
		maxFontWidth = iFontUsed->TextWidthInPixels(*textRes);
		iSubtextLineEndPos.Append(textLength);
	}
	
	CleanupStack::PopAndDestroy(textRes);
	return maxFontWidth;
}


//------------------------------------------------------------------------------
TInt CMenu::GetWidthOfLineL(TInt aTextResId, const CFont* aFont)
{
	//__UHEAP_MARK;
	HBufC* textRes;
	//textRes = CEikonEnv::Static()->AllocReadResourceLC(aTextResId);
	textRes = iSharedData.iResourceInterface->AllocReadAnyResourceLC(aTextResId);
	TInt textWidth = aFont->TextWidthInPixels(*textRes);
	CleanupStack::PopAndDestroy(textRes);
	return textWidth;
	//__UHEAP_MARKEND;
}

//------------------------------------------------------------------------------
void CMenu::HandleJoystickMove(eMoveDir aMoveDir)
{
	if (!iCalculatedSize)
		return;

	if (iSubmenuActiveId != NO_OBJ)
	{
		CMenu* activeSubmenu = GetSubmenuWithId(iSubmenuActiveId, EFalse);
		activeSubmenu->HandleJoystickMove(aMoveDir);
	}
	else
	{
		if (aMoveDir == iUp)
		{
			iSelectedItemNum --;
			if (iSelectedItemNum < 0)
				iSelectedItemNum = iNumVisibleItems - 1;
		}
		else if (aMoveDir == iDown)
		{
			iSelectedItemNum ++;
			if (iSelectedItemNum >= iNumVisibleItems)
				iSelectedItemNum = 0;
		}
	}
}

//------------------------------------------------------------------------------
TInt CMenu::HandleOk()
{
	if (!iCalculatedSize)
		return NO_OBJ;

	TInt returnId = NO_OBJ;
	if (iSubmenuActiveId != NO_OBJ)
	{
		// A submenu is open -> send the ok event to the submenu
		// Return the command id that the submenu returns.
		CMenu* activeSubmenu = GetSubmenuWithId(iSubmenuActiveId, EFalse);
		return activeSubmenu->HandleOk();
	}
	else
	{
		// No submenu is open, so check if the selected item has a submenu
		// which we should open
		TMenuItemInfo* curSelectedItem = GetSelectedItem();
		if (curSelectedItem->iSubmenuId != NO_OBJ)
		{
			// This item has a submenu attached
			iSubmenuActiveId = curSelectedItem->iSubmenuId;
		}
		else 
		{
			// The selected item has no submenu, so return the command id
			returnId = curSelectedItem->iCommandId;
		}
	}
	return returnId;
}

//------------------------------------------------------------------------------
TInt CMenu::HandlePointerEvent(TPoint aPosition, TBool& aHandledAction)
{
	if (!iCalculatedSize)
		return NO_OBJ;

	TInt returnId = NO_OBJ;

	if (iSubmenuActiveId != NO_OBJ)
	{
		CMenu* activeSubmenu = GetSubmenuWithId(iSubmenuActiveId, EFalse);
		returnId = activeSubmenu->HandlePointerEvent(aPosition, aHandledAction);
	}
	else
	{
        if ( (aPosition.iX >= (iPosRect.iTl).iX + POPUP_BORDER - 1) && (aPosition.iX < (iPosRect.iTl).iX + iPosRect.Width() - POPUP_BORDER * 2) )
        {

            // Calculate if a menu item was hit
	        TBool useAdditionalOffset = ((iTitleTextResId != NO_TEXT) || (iSubTextResId != NO_TEXT));
	        TInt itemSeperation = (useAdditionalOffset) ? iItemSeperation : 0;

		    // Calculate offset for title and submenu-text
		    TInt numLinesOffset = (iTitleTextResId == NO_TEXT) ? 0 : 1;
		    if (iSubTextResId != NO_TEXT)
		        numLinesOffset += iSubtextLineEndPos.Count();

            // Calculation
            TInt firstMenuItemY = (iPosRect.iTl).iY + (numLinesOffset * iTextYOffset) + itemSeperation + POPUP_BORDER;
            TInt tempSubmenuActiveId = iSubmenuActiveId;
            if (aPosition.iY > firstMenuItemY &&
                aPosition.iY < firstMenuItemY + iNumVisibleItems * iTextYOffset)
            {
                iSelectedItemNum = (aPosition.iY - firstMenuItemY) / iTextYOffset;
                returnId = HandleOk();
            }
            if (returnId != NO_OBJ || (tempSubmenuActiveId == NO_OBJ && iSubmenuActiveId != NO_OBJ))
            {
                aHandledAction = ETrue;
            }
        }
    }
    return returnId;
}


//------------------------------------------------------------------------------
void CMenu::SetMySelectedItemId(TInt aCommandId)
{
	TInt count = iMenuItems.Count();
	TInt analyzingLine = 0;

	for (TInt i=0; i<count; i++)
	{
		if (iMenuItems[i]->iVisible)
		{
			if (iMenuItems[i]->iCommandId == aCommandId)
			{
				iSelectedItemNum = analyzingLine;
				break;
			}
			analyzingLine++;
		}
	}
}

//------------------------------------------------------------------------------
TBool CMenu::SetSelectedItemNum(TInt aItemNum)
{
	TBool doOk = EFalse;
	if (iSubmenuActiveId != NO_OBJ)
	{
		// A submenu is open -> delegate this to the active submenu
		// and pass through the returned info.
		CMenu* mySubmenu = GetSubmenuWithId(iSubmenuActiveId, EFalse);
		doOk = mySubmenu->SetSelectedItemNum(aItemNum);
	}
	else
	{
		aItemNum --;
		if (aItemNum >= 0 && aItemNum < iNumVisibleItems)
		{
			// This is a valid item (number not bigger than last visible item),
			// so handle the ok key as well.
			doOk = ETrue;
			if (aItemNum != iSelectedItemNum)
			{
				iSelectedItemNum = aItemNum;
			}
		}
	}
	return doOk;
}

//------------------------------------------------------------------------------
void CMenu::CheckItemSelection()
{
	// Selected item num starts at 0, num visible items at 1.
	// therefore a >= instead of a >
	if (iSelectedItemNum >= iNumVisibleItems)
		iSelectedItemNum = 0;
}


//------------------------------------------------------------------------------
TInt CMenu::GetMySelectedItemId()
{
	TMenuItemInfo* curSelectedItem = GetSelectedItem();
	return curSelectedItem->iCommandId;
}

//------------------------------------------------------------------------------
TBool CMenu::HandleBack()
{
	if (!iCalculatedSize)
		return EFalse;


	if (iSubmenuActiveId != NO_OBJ)
	{
		// If a submenu is active, send the close event to the submenu first
		// to see if a subsub-menu has to be closed first, before our submenu
		// can be closed
		CMenu* mySubmenu = GetSubmenuWithId(iSubmenuActiveId, EFalse);
		// We've found the currently active submenu
		TBool canCloseSubmenu = mySubmenu->HandleBack();
		// If this submenu has no open subsubmenu, we can close it
		if (canCloseSubmenu)
			iSubmenuActiveId = NO_OBJ;
		// A sub (or sub-sub-...) menu has just be closed, so this menu can not
		// be closed yet.
		return EFalse;
	}
	else
	{
		// There is no active submenu, so this menu can be closed.
		return ETrue;
	}
}

//------------------------------------------------------------------------------
void CMenu::OpenSubmenuWithId(TInt aSubmenuId)
{
	iSubmenuActiveId = aSubmenuId;
}

//------------------------------------------------------------------------------
void CMenu::CloseAllSubmenus()
{
	if (iSubmenuActiveId != NO_OBJ)
	{
		CMenu* mySubmenu = GetSubmenuWithId(iSubmenuActiveId, EFalse);
		mySubmenu->CloseAllSubmenus();
		iSubmenuActiveId = NO_OBJ;
	}
}

//------------------------------------------------------------------------------
void CMenu::Draw(CFbsBitmap* aBmp, CBitmapContext* aBmpGc, TBool aDrawNumbers)
{
	if (!iCalculatedSize)
		CalculateSize();

	TBool useAdditionalOffset = ((iTitleTextResId != NO_TEXT) || (iSubTextResId != NO_TEXT));
	TInt itemSeperation = (useAdditionalOffset) ? iItemSeperation : 0;

	DrawMenuRectangle(aBmp, aBmpGc, iPosRect);
	DrawHighlightLine(aBmpGc, itemSeperation);

	TInt curLine = 0;

	aBmpGc->SetPenColor(KTextColor);

	// Title
	if (iTitleTextResId != NO_TEXT)
	{
		DrawTextForLine(aBmpGc, iTitleTextResId, curLine, 0, iTitleFont, EFalse, 0);
		curLine++;
	}

	// Subtext
	aBmpGc->UseFont(iFontUsed);
	DrawSubText(aBmpGc);
	curLine += iSubtextLineEndPos.Count();
    aBmpGc->DiscardFont();

	// Items
	TInt count = iMenuItems.Count();
	TInt curVisibleItem = 0;
	for (TInt i=0; i<count; i++)
	{
		if (iMenuItems[i]->iVisible)
		{
			DrawTextForLine(aBmpGc, iMenuItems[i]->iItemTextResId, curLine, itemSeperation, iFontUsed, aDrawNumbers, curVisibleItem);
			curLine ++;
			curVisibleItem ++;
		}
	}
	
	// Active submenu?
	if (iSubmenuActiveId != NO_OBJ)
	{
		// Search submenu with the ID and draw it
		CMenu* activeSubmenu = GetSubmenuWithId(iSubmenuActiveId, EFalse);
		activeSubmenu->Draw(aBmp, aBmpGc, aDrawNumbers);
	}
}

//------------------------------------------------------------------------------
void CMenu::DrawTextForLine(CBitmapContext* aBmpGc, TInt aTextResourceId, TInt aNumLine, TInt aAdditionalOffset, const CFont* aFont, TBool aDrawNumbers, TInt aNumItem)
{
	aBmpGc->UseFont(aFont);
	HBufC* itemNamesTextRes;
    //itemNamesTextRes = CEikonEnv::Static()->AllocReadResourceLC(aTextResourceId);
	itemNamesTextRes = iSharedData.iResourceInterface->AllocReadAnyResourceLC(aTextResourceId);
	TPoint curTextPos((iPosRect.iTl).iX + POPUP_BORDER, (iPosRect.iTl).iY + POPUP_BORDER + ((aNumLine) * iTextYOffset + iFirstLineOffset + aAdditionalOffset) - 1);
	if (iAlignTo == iCenter)
	{
		// Center text if the box is centered
		TInt curLineWidth = aFont->TextWidthInPixels(*itemNamesTextRes);
		curTextPos.iX = (iPosRect.iTl).iX + (iPosRect.Width() - curLineWidth) / 2;
	} else {
		// Otherwise, the text is leftbound. Leave more space on the left side
		curTextPos.iX += POPUP_BORDER * 2;
	}
	aBmpGc->DrawText(*itemNamesTextRes, curTextPos);
	CleanupStack::PopAndDestroy(itemNamesTextRes);
    aBmpGc->DiscardFont();

	// Draw numbers?
	if (aDrawNumbers && iBmpNumbers)
	{
		aBmpGc->SetBrushStyle(CFbsBitGc::ENullBrush);
		curTextPos.iX = (iPosRect.iTl).iX + POPUP_BORDER;
		curTextPos.iY = curTextPos.iY - NUMBER_HEIGHT - 1;
		aBmpGc->BitBltMasked(curTextPos, iBmpNumbers, TRect(NUMBER_WIDTH * aNumItem, 0, NUMBER_WIDTH * (aNumItem + 1), NUMBER_HEIGHT), iBmpNumbersM, EFalse);
	}
}

//------------------------------------------------------------------------------
void CMenu::DrawSubText(CBitmapContext* aBmpGc)
{
	if (iSubTextResId != NO_TEXT)
	{
		HBufC* textRes;
		//textRes = CEikonEnv::Static()->AllocReadResourceLC(iSubTextResId);
		textRes = iSharedData.iResourceInterface->AllocReadAnyResourceLC(iSubTextResId);

		TInt curStartPos = 0;
		TInt curEndPos = 0;
		// If a title is here, we'll have to use one line vertical text offset
		TInt lineOffset = (iTitleTextResId == NO_TEXT) ? 0 : 1;

		for (TInt i=0; i<iSubtextLineEndPos.Count(); i++)
		{
			TPoint curTextPos((iPosRect.iTl).iX + POPUP_BORDER, (iPosRect.iTl).iY + POPUP_BORDER + ((i + lineOffset) * iTextYOffset + iFirstLineOffset) - 1);
			// Get the end pos of the current line from the cache array
			curEndPos = iSubtextLineEndPos[i];
			// Get that part out of the subtext string
			TPtrC tempText(textRes->Mid(curStartPos, curEndPos - curStartPos));
			// Center text if the box is centered
			if (iAlignTo == iCenter)
			{
				TInt curLineWidth = iFontUsed->TextWidthInPixels(tempText);
				curTextPos.iX = (iPosRect.iTl).iX + (iPosRect.Width() - curLineWidth) / 2;
			} else {
				// Otherwise, the text is leftbound. Leave more space on the left side
				curTextPos.iX += POPUP_BORDER * 2;
			}
			// Draw it!
			aBmpGc->DrawText(tempText, curTextPos);
			// Next line starts where this one ends + 1 char to filter out the newline char.
			curStartPos = curEndPos + 1;
		}
		CleanupStack::PopAndDestroy(textRes);
	}
}


//------------------------------------------------------------------------------
void CMenu::DrawMenuRectangle(CFbsBitmap* aBmp, CBitmapContext* aBmpGc, TRect aRect)
{
	// Draw shadow
	DarkenArea(aBmp, (aRect.iTl).iX + POPUP_BORDER, (aRect.iTl).iY + POPUP_BORDER, aRect.Width(), aRect.Height());
	// Draw menu
	aBmpGc->SetPenColor(KHighLightBgColor);
	aBmpGc->SetPenStyle(CGraphicsContext::ESolidPen);
    aBmpGc->SetBrushColor(KBgColor);
    aBmpGc->SetBrushStyle(CGraphicsContext::ESolidBrush);
	aBmpGc->DrawRoundRect(aRect, TSize(POPUP_BORDER, POPUP_BORDER));
}


//------------------------------------------------------------------------------
void CMenu::DrawHighlightLine(CBitmapContext* aBmpGc, TInt aAdditionalOffset)
{
	if (iSelectedItemNum > -1)
	{
		// Calculate offset for title and submenu-text
		TInt numLinesOffset = (iTitleTextResId == NO_TEXT) ? 0 : 1;
		if (iSubTextResId != NO_TEXT)
			numLinesOffset += iSubtextLineEndPos.Count();

		// Draw highlighted item background
		aBmpGc->SetPenColor(KHighLightBgColor);
        aBmpGc->SetBrushColor(KHighLightBgColor);
		aBmpGc->DrawRect(TRect(iPosRect.iTl + TPoint(POPUP_BORDER - 1, (iSelectedItemNum + numLinesOffset) * iTextYOffset + aAdditionalOffset + POPUP_BORDER), TSize(iPosRect.Width() - POPUP_BORDER * 2 + 2, iTextYOffset)));
	}
}

//------------------------------------------------------------------------------
CMenu* CMenu::GetSubmenuWithId(TInt aId, TBool aSubMenuSearch)
{
	TInt count = iSubmenus.Count();
	for (TInt i=0; i<count; i++)
	{
		if (iSubmenus[i]->iId == aId)
		{
			return iSubmenus[i];
			break;
		}
		if (aSubMenuSearch)
		{
			// Do a recursive search to find subsubmenus as well
			CMenu* tempMenu = iSubmenus[i]->GetSubmenuWithId(aId, ETrue);
			if (tempMenu)
				return tempMenu;
		}
	}
	return NULL;
}

//------------------------------------------------------------------------------
TMenuItemInfo* CMenu::GetSelectedItem()
{
	TInt count = iMenuItems.Count();
	TInt analyzingLine = 0;
	for (TInt i=0; i<count; i++)
	{
		if (iMenuItems[i]->iVisible)
		{
			if (analyzingLine == iSelectedItemNum)
			{
				return iMenuItems[i];
				break;
			}
			analyzingLine++;
		}
	}
	return NULL;
}

//------------------------------------------------------------------------------
void CMenu::DarkenArea(CFbsBitmap* aBmp, TInt aStartX, TInt aStartY, TInt aWidth, TInt aHeight)
{
    TDisplayMode colorDepth = aBmp->DisplayMode();

    TUint16 mask = 0;
    if (colorDepth == EColor64K)
        mask = 0xF7DE;
    else if (colorDepth == EColor4K)
        mask = 0x0EEE;

    TBitmapUtil bmpUtil(aBmp);

	// Start access to the bitmap (locks it)
    bmpUtil.Begin(TPoint(0, 0));

	// Get the size of the bitmap
    TSize bitmapSize = aBmp->SizeInPixels();

	// The memory address of the upper left pixel
    TUint16* bitmapData = (TUint16*)aBmp->DataAddress();

	// Add the start offset to go directly to the point
	bitmapData += (aStartY * bitmapSize.iWidth + aStartX);

	// How much to add for a newline (adding bitmapSize.iWidth would go
	// down a whole line, positioning the pointer at the same x-position at the
	// right hand side of the rectangle, just one line farther down. When we 
	// subtract the width of the rectangle, we get to the left (start)-side of the rectangle.
	TInt newLineOffset = (bitmapSize.iWidth - aWidth);

    for (TInt y = 0; y < aHeight; y++)
    {
		// Round borders - in the first and last line, draw two pixels less
		if (y == 0 || y == aHeight - 1)
		{
			aWidth -= 2;	// Do not darken both border pixels
			bitmapData ++;	// Jump over first left pixel
		}

        for (TInt x = 0; x < aWidth; x++)
        {
			// Mask the bitmap so that the leftmost bit of every RGB-color gets set to 0.
			// Then shift the whole word by one, in short making all RGB-values half.
			// We're using 12 bit color, but it's still stored in 16 bit, the first four are unused.
			//
			// Contents: ----RRRRGGGGBBBB 
			// Mask:     ----111-111-111- 
			// Shift:    -----RRR-GGG-BBB 
            //*bitmapData = ( *bitmapData & 0x0EEE) >> 1;
            //*bitmapData = ( *bitmapData & 0xF7DE) >> 1;
            *bitmapData = ( *bitmapData & mask) >> 1;
			// Go to the next two pixels
            bitmapData ++;
        }
		
		// Round borders - in the first and last line, draw two pixels less
		// This here is only necessary after top line as we do not continue drawing
		// at the bottom.
		if (y == 0)
		{
			// For the next line, use normal width again
			aWidth += 2;
			bitmapData ++;	// Correct left out top right pixel
		}

		// Go one line down
		bitmapData += newLineOffset;
    }
    bmpUtil.End();
}