/*
* ============================================================================
*  Name     : CMaeDocument from MaeDocument.h
*  Part of  : Mae
*  Created  : 09.10.2004 by Andreas Jakl
*  Description:
*     Declares document for application.
*  Version  :
*  Copyright: 2004 Mopius
* ============================================================================
*/

#ifndef MAEDOCUMENT_H
#define MAEDOCUMENT_H

// INCLUDES
#include <akndoc.h>
   
// CONSTANTS

// FORWARD DECLARATIONS
class  CEikAppUi;

// CLASS DECLARATION

/**
*  CMaeDocument application class.
*/
class CMaeDocument : public CAknDocument
    {
    public: // Constructors and destructor
        /**
        * Two-phased constructor.
        */
        static CMaeDocument* NewL(CEikApplication& aApp);

        /**
        * Destructor.
        */
        virtual ~CMaeDocument();

    public: // New functions

    protected:  // New functions

    protected:  // Functions from base classes

    private:

        /**
        * EPOC default constructor.
        */
        CMaeDocument(CEikApplication& aApp);
        void ConstructL();

    private:

        /**
        * From CEikDocument, create CMaeAppUi "App UI" object.
        */
        CEikAppUi* CreateAppUiL();
    };

#endif

// End of File

