/*
* ============================================================================
*  Name     : CJourney2Document from Journey2Document.h
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Description:
*     Declares document for application.
*  Version  : 1.00
*  Copyright: Schlabo Systems 2004
* ============================================================================
*/

#ifndef Journey2Document_H
#define Journey2Document_H

// INCLUDES
#include <akndoc.h>
   
// CONSTANTS

// FORWARD DECLARATIONS
class  CEikAppUi;

// CLASS DECLARATION

/**
* CJourney2Document
* Application class.
*/
class CJourney2Document : public CAknDocument
    {
    public: // Constructors and destructor
        /**
        * Two-phased constructor.
        */
        static CJourney2Document* NewL(CEikApplication& aApp);

        /**
        * Destructor.
        */
        virtual ~CJourney2Document();

    public: // New functions

    public:	// from CEikDocument
	CFileStore* OpenFileL(TBool aDoOpen,const TDesC& aFilename,RFs& aFs);
    protected:  // New functions

    protected:  // Functions from base classes

    private:

        /**
        * EPOC default constructor.
        */
        CJourney2Document(CEikApplication& aApp);
        void ConstructL();

    private:

        /**
        * From CEikDocument, create CJourney2AppUi "App UI" object.
        */
        CEikAppUi* CreateAppUiL();
    };

#endif

// End of File

