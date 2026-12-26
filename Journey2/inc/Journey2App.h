/*
* ============================================================================
*  Name     : CJourney2App from Journey2App.h
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Description:
*     Declares main application class.
*  Version  : 1.00
*  Copyright: Schlabo Systems 2004
* ============================================================================
*/

#ifndef Journey2App_H
#define Journey2App_H

// INCLUDES
#include <aknapp.h>

// CONSTANTS
// UID of the application
const TUid KUidJourney2 = { 0x1020229E };

// CLASS DECLARATION

/**
* CJourney2App application class.
* Provides factory to create concrete document object.
* 
*/
class CJourney2App : public CAknApplication
    {
    
    public: // Functions from base classes
        /**
        * From CApaApplication, overridden to enable INI file support.
        * @return A pointer to the dictionary store
        */
    CDictionaryStore* OpenIniFileLC(RFs& aFs) const;
    private:

        /**
        * From CApaApplication, creates CJourney2Document document object.
        * @return A pointer to the created document object.
        */
        CApaDocument* CreateDocumentL();
        
        /**
        * From CApaApplication, returns application's UID (KUidJourney).
        * @return The value of KUidJourney2.
        */
        TUid AppDllUid() const;
    };

#endif

// End of File

