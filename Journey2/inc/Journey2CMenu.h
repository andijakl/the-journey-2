/*
* ============================================================================
*  Name     : CJourney2CMenu from Journey2CMenu.h
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Description:
*     Declares container control for application.
*  Version  : 1.00
*  Copyright: Schlabo Systems 2004
* ============================================================================
*/

#ifndef JOURNEY2CMENU_H
#define JOURNEY2CMENU_H

// INCLUDES
#include <coecntrl.h>
#include <journey2.rsg>
#include <s32file.h>
#include "journey2.hrh"

#include "PngLoader.h"
#include "Journey2VMenu.h"
#include "GameTextDefines.h"

#include "ADataTypes.h"
#include "Menu.h"
#include "TextBox.h"

#include "Journey2Functions.h"
#include "ADataTypes.h"

#ifdef __UIQ__
    #include "QuartzKeys.h"
    #ifndef EQuartzKeyBack
    #define EQuartzKeyBack EKeyDevice3	
    #endif
    #ifndef EQuartzKeyMenu2
    #define EQuartzKeyMenu2 EKeyDevice9
    #endif
#endif

#ifdef __UIQ__
#define DEMOTEXT_Y_POS 60
#define HELPTEXT_UPPERLEFT_POS  TPoint(20, 110)
#define HELPTEXT_WIDTH          168
#define HELPTEXT_HEIGHT         132
#define HELP_ARROW_UP_POS       TPoint(SCREEN_WIDTH - 13, 112)
#define HELP_ARROW_DOWN_POS     TPoint(SCREEN_WIDTH - 13, 225)
#else
#define DEMOTEXT_Y_POS 53
#define HELPTEXT_UPPERLEFT_POS  TPoint(20, 77)
#define HELPTEXT_WIDTH          138
#define HELPTEXT_HEIGHT         87
#define HELP_ARROW_UP_POS       TPoint(165, 76)
#define HELP_ARROW_DOWN_POS     TPoint(165, 153)
#endif

#define DELETE_AND_NULLZ(p)		{delete p; p = NULL;}

// FORWARD DECLARATIONS
class CJourney2VMenu;

// CLASS DECLARATION

/**
*  CJourney2CMenu  
*  Container control class.
*/
class CJourney2CMenu : public CCoeControl, MCoeControlObserver
    {
    public: // Constructors and destructor
        
		CJourney2CMenu(CJourney2VMenu& aOwningView, TJourney2SharedData& aSharedData);

        /**
        * EPOC default constructor.
        * @param aRect Frame rectangle for container.
        */
        void ConstructL(const TRect& aRect);

        /**
        * Destructor.
        */
        ~CJourney2CMenu();

    public: // New functions

    public: // Functions from base classes

    private: // Functions from base classes

       /**
        * From CoeControl,SizeChanged.
        */
        void SizeChanged();

       /**
        * From CoeControl,OfferKeyEventL.
        */
	    TKeyResponse OfferKeyEventL( const TKeyEvent& aKeyEvent, TEventCode aType );

#ifdef __UIQ__
	    void HandlePointerEventL(const TPointerEvent& aPointerEvent);
#endif

       /**
        * From CoeControl,CountComponentControls.
        */
        TInt CountComponentControls() const;

       /**
        * From CCoeControl,ComponentControl.
        */
        CCoeControl* ComponentControl(TInt aIndex) const;

       /**
        * From CCoeControl,Draw.
        */
        void Draw(const TRect& aRect) const;

       /**
        * From ?base_class ?member_description
        */
        // event handling section
        // e.g Listbox events
        void HandleControlEventL(CCoeControl* aControl,TCoeEvent aEventType);

    private:  // New functions
		/**
		* Create the menu object and its submenus and fill them with their items.
		*/
		void InitMenuL(TBool showContinue);

		/**
		* Checks if a saved game exists and has the correct version.
		* Leaves if the file does not exist or is damaged.
		*/
		TBool CheckProgressFileL();

		void DrawDemoTextL(CFbsBitGc* aBmpGc) const;
		void DrawCorporateTextL(CFbsBitGc* aBmpGc) const;
		
		void DrawSoftkeyLabels(CFbsBitGc* aBmpGc) const;

        void ExecuteCommandId(TInt aCommandId);

        /**
        * Load the intro screen bitmap into the member variable.
        */
        void LoadArtL();
		
        /**
        * Forces a redraw event for the whole window.
        */
		void ForceRedraw();

		void SetMenuNumberDisplay(TBool aNumbersOnOff, TBool aSaveChanges);

		void SetScrollType(eScrollTypes aScrollType, TBool aSaveChanges);

		void SetSoundLevel(TInt aSoundLevel, TBool aSaveChanges);

		void SetBacklight(TBool aLightOnOff, TBool aSaveChanges);

		TInt AskNumberL(TUint& aNumber);

		void ActCodeCheck(TUint aActCode);
        
    public: // data
        
        TBool iForeGround;

    private: //data
		CJourney2VMenu& iOwningView;
		TJourney2SharedData& iSharedData;
		
		
        /**
        * Back buffer bitmap
        */
        CFbsBitmap* iBackBufferBmp;
        /**
        * Graphics context of back buffer bitmap
        */
        CFbsBitGc* iBackBufferBmpGc;
        /**
        * Drawing Device of back buffer bitmap.
        */
        CFbsBitmapDevice* iBackBufferBmpDrawingDevice;

        /**
        * Member variable storing the intro screen bitmap.
        */
        CFbsBitmap* iBmpIntroScreen;

		CFbsBitmap* iBmpNumbers;
		CFbsBitmap* iBmpNumbersM;

#ifdef __UIQ__
		CFbsBitmap* iBmpSymbolOk;
#endif
		TFixedArray<CFbsBitmap*, 2> iBmpArrows;

		CMenu* iMenu;

		TBool iHelpActive;
		CTextBox* iHelpTextBox;

		TBool iRegistered;

		// Menu IDs
		enum {EIdMain, EIdStartWarning, EIdHelp, EIdAbout, EIdCredits, EIdQuit, EIdSettings, EIdRegister, EIdRegOk, EIdRegFail};

		// Menu Commands
		enum {ECmdContinue, ECmdStartgame, ECmdSettings, ECmdHelp, ECmdRegister, ECmdQuitgame,
			// Submenus
			ECmdStartYes, ECmdBack, ECmdQuitYes,
			ECmdHelpOverview, ECmdHelpHowto, ECmdHelpLocation, ECmdHelpSettings, ECmdHelpAbout, ECmdCredits,
			ECmdSoundOn, ECmdSoundOff, ECmdSoundLow, ECmdSoundHigh,
			ECmdNumbersOn, ECmdNumbersOff,
			ECmdScrollLine, ECmdScrollPage1, ECmdScrollPage,
			ECmdLightOn, ECmdLightOff,
			ECmdRegInstructions, ECmdRegViewReg, ECmdRegEnterAct};
    };

#endif

// End of File
