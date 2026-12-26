/*
* ============================================================================
*  Name     : CJourney2App from Journey2App.cpp
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Version  : 1.00
*  Copyright: Schlabo Systems 2004
* ============================================================================
*/

// INCLUDE FILES
#include    "Journey2App.h"
#include    "Journey2Document.h"

// ================= MEMBER FUNCTIONS =======================

// ---------------------------------------------------------
// CJourney2App::AppDllUid()
// Returns application UID
// ---------------------------------------------------------
//
TUid CJourney2App::AppDllUid() const
    {
    return KUidJourney2;
    }

// ---------------------------------------------------------
// CDictionaryStore* CJourney2App::OpenIniFileLC(RFs& aFs) const
// overrides CAknApplication::OpenIniFileLC to enable INI file support
// ---------------------------------------------------------
//
CDictionaryStore* CJourney2App::OpenIniFileLC(RFs& aFs) const
{
    return CEikApplication::OpenIniFileLC(aFs);
}
   
// ---------------------------------------------------------
// CJourney2App::CreateDocumentL()
// Creates CJourney2Document object
// ---------------------------------------------------------
//
CApaDocument* CJourney2App::CreateDocumentL()
    {
    return CJourney2Document::NewL( *this );
    }

// ================= OTHER EXPORTED FUNCTIONS ==============
//
// ---------------------------------------------------------
// NewApplication() 
// Constructs CJourney2App
// Returns: created application object
// ---------------------------------------------------------
//
EXPORT_C CApaApplication* NewApplication()
    {
    return new CJourney2App;
    }

// ---------------------------------------------------------
// E32Dll(TDllReason) 
// Entry point function for EPOC Apps
// Returns: KErrNone: No error
// ---------------------------------------------------------
//
GLDEF_C TInt E32Dll( TDllReason )
    {
    return KErrNone;
    }

// End of File  

