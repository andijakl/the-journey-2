/*
* ============================================================================
*  Name     : CJourney2Document from Journey2Document.h
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Version  : 1.00
*  Copyright: Schlabo Systems 2004
* ============================================================================
*/

// INCLUDE FILES
#include "Journey2Document.h"
#include "Journey2AppUi.h"

// ================= MEMBER FUNCTIONS =======================

// constructor
CJourney2Document::CJourney2Document(CEikApplication& aApp)
: CAknDocument(aApp)    
    {
    }

// destructor
CJourney2Document::~CJourney2Document()
    {
    }

// EPOC default constructor can leave.
void CJourney2Document::ConstructL()
    {
    }

// Two-phased constructor.
CJourney2Document* CJourney2Document::NewL(
        CEikApplication& aApp)     // CJourney2App reference
    {
    CJourney2Document* self = new (ELeave) CJourney2Document( aApp );
    CleanupStack::PushL( self );
    self->ConstructL();
    CleanupStack::Pop();

    return self;
    }
    
// ----------------------------------------------------
// CJourney2Document::CreateAppUiL()
// constructs CJourney2AppUi
// ----------------------------------------------------
//
CEikAppUi* CJourney2Document::CreateAppUiL()
    {
    return new (ELeave) CJourney2AppUi;
    }

// ----------------------------------------------------
// CJourney2Document::OpenFileL
// Overrides CAknDocument::OpenFileL to support document file
// ----------------------------------------------------
//
CFileStore* CJourney2Document::OpenFileL(TBool aDoOpen,const TDesC& aFilename,RFs& aFs)
    {
    return CEikDocument::OpenFileL(aDoOpen, aFilename, aFs);
    }
// End of File  
