/*
* ============================================================================
*  Name     : CTextBox from TextBox.h
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Description:
*     Is able to display multiline-text
*  Version  : 1.00
*  Copyright: Mopius 2004
* ============================================================================
*/

#ifndef __JOURNEY2TEXTBOX_H__
#define __JOURNEY2TEXTBOX_H__

#include <eikenv.h>
#include <coecntrl.h>
#include "ADataTypes.h"
#include "Journey2SharedData.h"

#ifdef __UIQ__
#include <gulfont.h>
#endif

#define MAX_CHARS				1200
#define MAX_CHARS_PER_LINE		40

#define JUST_SCROLLED_DOWN		-1

#ifndef TEXT_Y_OFFSET
    #ifdef __UIQ__
        #define TEXT_Y_OFFSET       2.0f
    #else
        #define TEXT_Y_OFFSET       1.5f
    #endif
#endif

#include "Journey2SharedData.h"
/*typedef enum {
	ELine,
	EPage1,
	EPage
} eScrollTypes;*/

_LIT(KCharSpace, " ");
_LIT(KCharReturn, "\r");
_LIT(KCharNewline, "\n");
_LIT(KCharHyphen, "-");


class CTextBox : public CCoeControl
{
public:
    /// Constructors
    CTextBox(TPoint aTopLeft, TSize aSize, TJourney2SharedData& aSharedData);

    /// Initialize contents of the class
	void ConstructL();

    /// Destructor
    virtual ~CTextBox();

public:     // Own public functions
	/**
	* Sets the text of this text box to the specified text resource ID.
	* @param aTextResId the resource id to read.
	*/
	void SetTextL(TInt aTextResId);
	
	/**
	* Creates a copy of the specified descriptor and sets it as text for this box.
	* @param aText descriptor to copy for display in the text box.
	*/
	void SetTextL(TDesC& aText);

	void SetScrollType(eScrollTypes aScrollType);

	void Draw(CBitmapContext* aBmpGc);

    TBool HandlePointerEvent(TPoint aPosition);

	TBool IsScrollDownPossible();
	TBool IsScrollUpPossible();

	void ScrollDown();
	void ScrollUp();
	void ScrollToStart();

private:    // Own private functions
	void Reset();
	/// Divides the text into the lines visible on the current page.
	void CalculateLinesL();

public:     // Public data

private:    // Private Data
	RArray<TInt> iPageStartAtCharPos;
	RArray<TInt> iCurLinesStart;
	RArray<TInt> iCurLinesLength;
	TInt iCurPage;
	TBool iDisplayNewPage;

	const CFont* iFontUsed;
	const CFont* iTitleFont;
	TInt iFontHeight;
	TInt iTextYOffset;

	HBufC* iTextCache;

	TPoint iTopLeft;
	TSize iSize;
	TInt iNumLines;

	TInt iCurStartAtTextPos;
	TInt iCurEndAtTextPos;
	TInt iDisplayEndAtTextPos;
	TInt iTextLength;

	eScrollTypes iScrollType;

	TJourney2SharedData& iSharedData;

};

#endif
