/*
* ============================================================================
*  Name     : CJourney2CGame from Journey2CGame.h
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Description:
*     Declares container control for application.
*  Version  :
*  Copyright: Schlabo Systems Inc.
* ============================================================================
*/

#ifndef JOURNEY2CGAME_H
#define JOURNEY2CGAME_H

// INCLUDES
#include <coecntrl.h>
#include <eikenv.h>

#include <AknUtils.h> // For Font names - Series 60 platform dependent code 
#include <journey2.rsg>

#include <bautils.h>
#include <eikappui.h>
#include <eikapp.h>
#include <aknkeylock.h>			// For keylock

#include "CommunicationInterface.h"

// Application-stuff
#include "Journey2VGame.h"
#include "Menu.h"

// Game-related files
#include "Journey2Engine.h"
#include "Journey2Functions.h"
#include "ADataTypes.h"

// Utilitis
#include "PngLoader.h"
#include "TextBox.h"
#include "SoundManager.h"

#ifdef __UIQ__
    #include "QuartzKeys.h"
    #ifndef EQuartzKeyBack
    #define EQuartzKeyBack EKeyDevice3	
    #endif
    #ifndef EQuartzKeyMenu2
    #define EQuartzKeyMenu2 EKeyDevice9
    #endif
#endif

// Pictures
#define NUM_OF_PICS_PER_FILE	10
 
// FORWARD DECLARATIONS
class CJourney2VGame;
class CJourney2Engine;

#define DELETE_AND_NULLZ(p)		{delete p; p = NULL;}


// The width has to be dividalbe / 8
#define KStoryPicWidth		146
#define KStoryPicHeight		46

#ifdef __UIQ__
    #define ICON_X_OFFSET 2
    #define KTextBoxUpperLeft   TPoint(18, 140)
    #define KTextBoxSize        TSize(170, 146)  
    #define STORYPIC_POS TPoint(31, 42)
    #define LOCATIONTEXT_Y_POS 121
    #define ARROWUP_POS TPoint(195, 137)
    #define ARROWDOWN_POS TPoint(195, 273)
#else
    #define ICON_X_OFFSET 3
    #define KTextBoxUpperLeft   TPoint(16, 116)
    #define KTextBoxSize        TSize(144, 73)
    #define STORYPIC_POS TPoint(15, 35)
    #define LOCATIONTEXT_Y_POS 103
    #define ARROWUP_POS TPoint(165, 115)
    #define ARROWDOWN_POS TPoint(165, 179)
#endif

// CLASS DECLARATION

/**
*  CJourney2CGame.  
*  Container control class.
*/
class CJourney2CGame : public CCoeControl
    {
    public: // Constructors and destructor
        
		CJourney2CGame(CJourney2VGame& aOwningView, TJourney2SharedData& aSharedData);

        /**
        * EPOC default constructor.
        * @param aRect Frame rectangle for container.
        */
        void ConstructL(const TRect& aRect);

        /**
        * Destructor.
        */
        ~CJourney2CGame();

    public: // New functions
        /**
        * Draws the name of the current location and forces a 
        * screen update.
        * @param aTextResourceId ID of the TBuf that the
        * resource reader will fetch from the resource file.
        */
        void SetLocationText(TInt aTextResourceId);

		TInt GetLocationText();

        /**
        * Sets (and maybe loads) the story picture with this id.
        * @param aBmpEnum ID of the bitmap.
		* @return ETrue if this is a new pic that is't already being displayed.
        */
		TBool SetStoryPicL(const TInt aBmpId);

        /**
        * Whether a story picture is being loaded at the moment.
        */
		TBool IsLoadingStoryPic() const;

        /**
        * Updates the text displayed in the story text box.
		* @param aTextResourceId the ID of the new text to be displayed.
		* @param aForceUpdate if the same text is aready being displayed, scroll
		* back to the beginning to make it clear to the user that we're displaying
		* a new text, even if it's the same.
        */
        void UpdateTextL(TInt aTextResourceId, TBool aForceUpdate);

        /**
        * Forces a redraw event for the whole window.
        */
        void ForceRedraw();

    public: // Functions from base classes

    private: // CCoeControl

	    TKeyResponse OfferKeyEventL( const TKeyEvent& aKeyEvent, TEventCode aType );

#ifdef __UIQ__
	    void HandlePointerEventL(const TPointerEvent& aPointerEvent);
#endif

    private: // Functions from base classes

       /**
        * From CoeControl,SizeChanged.
        */
        void SizeChanged();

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


    private: // Own functions
		void LoadArtL();
		void LoadSoundsL();
		void LoadStoryPicFileL(TInt aFileNumber);
		void DrawLocationNameL(CFbsBitGc* aBmpGc) const;
		void DrawSoftkeyLabels(CFbsBitGc* aBmpGc) const;

        void ExecuteCommandId(TInt aCommandId);

    public:
        /**
        * A pointer to the game engine which manages the gameplay.
        */
        CJourney2Engine* iEngine;
		CSoundManager* iSoundManager;

        
        TBool iForeGround;

    private: //data
		TBool iLoadingStoryPic;
		CJourney2VGame& iOwningView;
		TJourney2SharedData& iSharedData;

		CTextBox* iTextBox;

		TInt iCurTextResourceId;

        /**
        * Storing the currently displayed text resource id so that the text
        * can be restored in the case of a redraw event.
        */
        TInt iLocationNameResId;

        /**
        * Storing the bitmap of the currently displayed location, to be able
        * to draw it again in the case of a redraw event.
        */
		TInt iCurStoryPicId;
        //CFbsBitmap* iCurLocationBmp;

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

		CFbsBitmap* iBmpInterface;
		TFixedArray<CFbsBitmap*, NUM_ICONS> iBmpIconsActivated;
		TFixedArray<CFbsBitmap*, NUM_ICONS> iBmpIconsDeactivated;

		CFbsBitmap* iBmpSymbolOk;
		TFixedArray<CFbsBitmap*, 2> iBmpArrows;
		
		CFbsBitmap* iBmpNumbers;
		CFbsBitmap* iBmpNumbersM;

		TInt iBmpStoryLoadedId;
		CFbsBitmap* iBmpStory;
		CFbsBitmap* iBmpStoryM;
		
		CMenu* iMenu;
		TBool iIsMenuActive;

		// Menu IDs
		enum {EIdGame, EIdQuit};

		// Menu Commands
		enum {ECmdResume, ECmdSave, ECmdMainMenu, ECmdQuitgame,
			// Submenus
			ECmdBack, ECmdQuitYes};

    };

#endif

// End of File
