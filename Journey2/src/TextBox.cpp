#include "TextBox.h"

// Constructor
//------------------------------------------------------------------------------
CTextBox::CTextBox(TPoint aTopLeft, TSize aSize, TJourney2SharedData& aSharedData)
:
	iCurPage(0),
	iDisplayNewPage(ETrue),
    iTopLeft(aTopLeft),
    iSize(aSize),
    iNumLines(0),
	iCurStartAtTextPos(0),
	iCurEndAtTextPos(0),
	iTextLength(0),
	iScrollType(EPage1),
	iSharedData(aSharedData)
{
}

//------------------------------------------------------------------------------
void CTextBox::ConstructL()
{
#ifdef __UIQ__
    iFontUsed = iEikonEnv->Font(TLogicalFont(TLogicalFont::EView, TLogicalFont::ENormal, TZoomFactor()));
#else
	iFontUsed = iEikonEnv->DenseFont();
#endif
    iFontHeight = iFontUsed->AscentInPixels();
	iTextYOffset = (TInt)(iFontHeight * TEXT_Y_OFFSET);

    // Calculate the number of lines
    // Correct for first line only having the height of the font, all others
    // need more space.
    iNumLines = (iSize.iHeight - iFontHeight) / iTextYOffset + 1;

    if (iNumLines < 1)
        iNumLines = 1;
}

// Destructor
//------------------------------------------------------------------------------
CTextBox::~CTextBox()
{
	iPageStartAtCharPos.Close();
	iCurLinesStart.Close();
	iCurLinesLength.Close();
	if (iTextCache)
		delete iTextCache;
}

//------------------------------------------------------------------------------
void CTextBox::SetTextL(TInt aTextResId)
{
	Reset();
    //iTextCache = CEikonEnv::Static()->AllocReadResourceL(aTextResId);
   	iTextCache = iSharedData.iResourceInterface->AllocReadAnyResourceL(aTextResId);
	iTextLength = iTextCache->Length();
}

//------------------------------------------------------------------------------
void CTextBox::SetTextL(TDesC& aText)
{
	Reset();
	iTextCache = aText.AllocL();
	iTextLength = iTextCache->Length();
}

//------------------------------------------------------------------------------
void CTextBox::Reset()
{
	iPageStartAtCharPos.Close();
	iCurStartAtTextPos = 0;
	iCurEndAtTextPos = 0;
	iCurPage = 0;
	if (iTextCache)
	{
		delete iTextCache;
		iTextCache = NULL;	// In case the allocation below fails.
	}
	iTextLength = 0;
	iDisplayNewPage = ETrue;
}

//------------------------------------------------------------------------------
void CTextBox::SetScrollType(eScrollTypes aScrollType)
{
	iScrollType = aScrollType;
}

//------------------------------------------------------------------------------
void CTextBox::Draw(CBitmapContext* aBmpGc)
{
	if (iTextLength == 0)
		return;
	
	if (iCurPage == JUST_SCROLLED_DOWN)
	{
		// Just before, a scrolldown event has been received.
		// -> Store the current text start position so that we
		// don't have to search again when scrolling up.
		iPageStartAtCharPos.Append(iCurStartAtTextPos);
		iCurPage = iPageStartAtCharPos.Count();
		iCurStartAtTextPos = iCurEndAtTextPos;
	}

    aBmpGc->UseFont(iFontUsed); 
	aBmpGc->SetPenColor(KTextColor);
	TInt i;
	TInt copyStart = iCurStartAtTextPos;
	TPtrC tempText;
	TInt curLine;


	if (iDisplayNewPage)
	{
		// We'll display a new page - do line breaking stuff.
		// Reset the cache-arrays
		iCurLinesStart.Close();
		iCurLinesLength.Close();

		TPtrC analyzeSeg;
		RArray<TInt> possibleDividePos;
		RArray<TInt> removeChars;

		iCurEndAtTextPos = -1;

		for (curLine = 0; curLine < iNumLines; curLine++)
		{
			TInt copyLength = MAX_CHARS_PER_LINE;
			if ((copyStart + copyLength) > iTextLength)
				copyLength = iTextLength - copyStart;

			tempText.Set(iTextCache->Mid(copyStart, copyLength));

			// Get the places of all spaces and "-" in the text where it could possibly be divided
			possibleDividePos.Close();
			removeChars.Close();

			TBool removeReturn = EFalse;
			for (i=0; i<copyLength; i++)
			{
				analyzeSeg.Set(tempText.Mid(i,1));
				if (analyzeSeg.Compare(KCharReturn) == 0)
				{
					removeReturn = ETrue;
				}
				else if (analyzeSeg.Compare(KCharNewline) == 0)
				{
					if (removeReturn)
					{
						possibleDividePos.Append(i-1);
						removeChars.Append(2);
					}
					else
					{
						possibleDividePos.Append(i);
						removeChars.Append(1);
					}
					break;
				}
				else if (analyzeSeg.Compare(KCharSpace) == 0)
				{
					possibleDividePos.Append(i);
					removeChars.Append(1);
				}
				else if (analyzeSeg.Compare(KCharHyphen) == 0)
				{
					possibleDividePos.Append(i+1);
					removeChars.Append(0);
				}
			}
			if (copyLength < MAX_CHARS_PER_LINE)
			{
				// We're at the end of the text. Also add the end of the text.
				possibleDividePos.Append(copyLength);
				removeChars.Append(0);

			}
			TInt prevLineLength = 0;
			TInt curLineLength = 0;
			TInt divideAtCharAtArrayPos = -1;
			for (i=0; i<possibleDividePos.Count(); i++)
			{
				analyzeSeg.Set(tempText.Mid(0, possibleDividePos[i]));
				curLineLength = iFontUsed->TextWidthInPixels(analyzeSeg);
				if (prevLineLength < iSize.iWidth && curLineLength >= iSize.iWidth)
				{
					divideAtCharAtArrayPos = i - 1;
					break;
				}
				prevLineLength = curLineLength;
			}

			if (divideAtCharAtArrayPos == -1 && copyLength < MAX_CHARS_PER_LINE)
			{
				// The text is too short for this line and the rest of the
				// text fits into the line, it doesn't need to be divided.
				possibleDividePos.Append(copyLength);
				removeChars.Append(0);
				divideAtCharAtArrayPos = possibleDividePos.Count() - 1;
			}

			if (divideAtCharAtArrayPos == -1)
				divideAtCharAtArrayPos = possibleDividePos.Count() - 1;

			if (divideAtCharAtArrayPos > -1)
			{
				iCurLinesStart.Append(copyStart);
				iCurLinesLength.Append(possibleDividePos[divideAtCharAtArrayPos]);
				//analyzeSeg.Set(tempText.Mid(0, dividePos[divideAtCharAtArrayPos]));
				copyStart += possibleDividePos[divideAtCharAtArrayPos];
				copyStart += removeChars[divideAtCharAtArrayPos];
				//TPoint curTextPos(iTopLeft.iX, iTopLeft.iY + curLine * iTextYOffset + iFontHeight);
				//aBmpGc->DrawText(analyzeSeg, curTextPos);
			}

			if (copyStart >= iTextLength)
			{
				copyStart = iTextLength;
				break;
			}

			if (iScrollType == ELine && curLine == 0)
				iCurEndAtTextPos = copyStart;
			else if (iScrollType == EPage1 && curLine == (iNumLines - 2))
				iCurEndAtTextPos = copyStart;
		}

		if (iCurEndAtTextPos == -1)
			iCurEndAtTextPos = copyStart;

		iDisplayEndAtTextPos = copyStart;

		possibleDividePos.Close();
		removeChars.Close();

		// Next time, use the cached linebreak positions
		iDisplayNewPage = EFalse;
	}
	
	for (curLine = 0; curLine < iCurLinesStart.Count(); curLine++)
	{
		tempText.Set(iTextCache->Mid(iCurLinesStart[curLine], iCurLinesLength[curLine]));
		TPoint curTextPos(iTopLeft.iX, iTopLeft.iY + curLine * iTextYOffset + iFontHeight);
		aBmpGc->DrawText(tempText, curTextPos);
	}
    aBmpGc->DiscardFont();


}


//------------------------------------------------------------------------------
TBool CTextBox::HandlePointerEvent(TPoint aPosition)
{
    // Don't check left side as we also want to scroll if user hits the scroll arrows
    // outside of the textbox
    if (aPosition.iY >= iTopLeft.iY && 
        aPosition.iY <= iTopLeft.iY + iSize.iHeight &&
        aPosition.iX >= iTopLeft.iX)
    {
        // Check if scrolling up or down
        if (aPosition.iY < iTopLeft.iY + iSize.iHeight / 2)
        {
            ScrollUp();
        }
        else
        {
            ScrollDown();
        }
        return ETrue;
    }
    return EFalse;
}


//------------------------------------------------------------------------------
TBool CTextBox::IsScrollDownPossible()
{
	return iDisplayEndAtTextPos < iTextLength;
}

//------------------------------------------------------------------------------
TBool CTextBox::IsScrollUpPossible()
{
	return iCurPage > 0;
}

//------------------------------------------------------------------------------
void CTextBox::ScrollDown()
{
	if (IsScrollDownPossible())
	{
		// If we've not been at the new page yet, save the previous page
		// in the next Draw-event
		if (iPageStartAtCharPos.Count() < iCurPage + 1)
		{
			iCurPage = JUST_SCROLLED_DOWN;
		}
		else
		{
			iCurStartAtTextPos = iCurEndAtTextPos;
			iCurEndAtTextPos = iTextLength;		// Just to make sure, will be corrected with the next draw
			iCurPage ++;
		}
		iDisplayNewPage = ETrue;
	}
}

//------------------------------------------------------------------------------
void CTextBox::ScrollUp()
{
	if (IsScrollUpPossible())
	{
		iCurPage --;
		iCurStartAtTextPos = iPageStartAtCharPos[iCurPage];
		iCurEndAtTextPos = iTextLength;		// Just to make sure, will be corrected with the next draw
		iDisplayNewPage = ETrue;
	}
}


//------------------------------------------------------------------------------
void CTextBox::ScrollToStart()
{
	if (iCurPage != 0)
	{
		iCurPage = 0;
		iCurStartAtTextPos = iPageStartAtCharPos[iCurPage];
		iCurEndAtTextPos = iTextLength;		// Just to make sure, will be corrected with the next draw
		iDisplayNewPage = ETrue;
	}
}