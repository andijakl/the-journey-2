/*
* ============================================================================
*  Name     : CMaeAppUi from MaeAppUi.h
*  Part of  : Mae
*  Created  : 09.10.2004 by Andreas Jakl
*  Description:
*     Declares UI class for application.
*  Version  :
*  Copyright: 2004 Mopius
* ============================================================================
*/

#ifndef MAEAPPUI_H
#define MAEAPPUI_H

// INCLUDES
#include <eikapp.h>
#include <eikdoc.h>
#include <e32std.h>
#include <coeccntx.h>
#include <aknappui.h>
#include <eikdialg.h>

#include "DbEngine.h"

// FORWARD DECLARATIONS
class CMaeDialog;


// CONSTANTS
//const ?type ?constant_var = ?constant;


// CLASS DECLARATION

/**
* Application UI class.
* Provides support for the following features:
* - dialog architecture
* 
*/
class CMaeAppUi : public CAknAppUi
    {
    public: // // Constructors and destructor

        /**
        * EPOC default constructor.
        */      
        void ConstructL();

        /**
        * Destructor.
        */      
        ~CMaeAppUi();
        
    public: // New functions

    public: // Functions from base classes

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
        virtual TKeyResponse HandleKeyEventL(
            const TKeyEvent& aKeyEvent,TEventCode aType);

    private: //Data
        CMaeDialog* iAppDialog;

		CDbEngine* iDbEngine;
    };

#endif

// End of File
