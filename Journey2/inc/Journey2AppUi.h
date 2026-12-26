/*
* ============================================================================
*  Name     : CJourney2AppUi from Journey2AppUi.h
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Description:
*     Declares UI class for application.
*  Version  : 1.00
*  Copyright: Schlabo Systems 2004
* ============================================================================
*/

#ifndef Journey2AppUI_H
#define Journey2AppUI_H

// INCLUDES
#include <eikapp.h>
#include <eikdoc.h>
#include <e32std.h>
#include <coeccntx.h>
#include <aknviewappui.h>
#include <akntabgrp.h>
#include <aknnavide.h>

#include <bautils.h>	// file utility functions

#include "DbEngine.h"
#include "CommunicationInterface.h"

#include "Journey2VGame.h"
#include "ADataTypes.h"
#include "Journey2SharedData.h"
#include "SecurityManager.h"

#ifdef __UIQ__
#include "AknView.h"
#endif

// FORWARD DECLARATIONS
class CJourney2CMenu;
class CJourney2CGame;

// STRING DECLARATIONS
_LIT(KDbFilename, "journey2.db");

// CLASS DECLARATION

/**
* Application UI class.
* Provides support for the following features:
* - EIKON control architecture
* - view architecture
* - status pane
* 
*/
class CJourney2AppUi : public CAknViewAppUi, public MCommInterface
    {
    public: // // Constructors and destructor

        /**
        * EPOC default constructor.
        */      
        void ConstructL();

        /**
        * Destructor.
        */      
        ~CJourney2AppUi();
        
    public: // New functions
		const void SetWithFullPath(const TDesC& aFilename, TFileName& aFullName);

    public: // Functions from base classes
		virtual TBool ReadIniFile(TUid iInfo, void *ptr, TUint &size);
		virtual void WriteIniFile(TUid iInfo, void *ptr, TUint size);
		virtual TDesC& GetProgressFilename();

//#ifdef __UIQ__
//        virtual void HandleForegroundEventL(TBool aForeground);
//#endif
#ifdef __UIQ__
        //virtual void HandleForegroundEventL(TBool aForeground);
#endif
    private:
        // From MEikMenuObserver
        void DynInitMenuPaneL(TInt aResourceId,CEikMenuPane* aMenuPane);

    private:
        /**
        * From CEikAppUi, takes care of command handling.
        * @param aCommand command to be handled
        */
        void HandleCommandL(TInt aCommand);

        /**
        * From CEikAppUi, handles key events.
        * @param aKeyEvent Event to handled.
        * @param aType Type of the key event. 
        * @return Response code (EKeyWasConsumed, EKeyWasNotConsumed). 
        */
        virtual TKeyResponse HandleKeyEventL(const TKeyEvent& aKeyEvent,TEventCode aType);

#ifdef __UIQ__
        void HandleForegroundCommand(TBool aForeground);
#endif
		
		const void DetermineAppPath(void);
		const void DetermineDriveForDataFiles(void);

	public:		// Data
		TJourney2SharedData* iSharedData;

    private: //Data
		TFileName	iAppPath;
		TFileName   iProgressFilename;

		CSecurityManager*	iSecurityManager;
		CDbEngine*	iDbEngine;

#ifdef __UIQ__
        TInt32 iHandleJogDialKeyLeft;
        TInt32 iHandleJogDialKeyUpDownLeft;
        TInt32 iHandleJogDialKeyRight;
        TInt32 iHandleJogDialKeyUpDownRight;
#endif
    };

#endif

// End of File
