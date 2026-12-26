/*
* ============================================================================
*  Name     : CMaeApp from MaeApp.h
*  Part of  : Mae
*  Created  : 09.10.2004 by Andreas Jakl
*  Description:
*     Declares main application class.
*  Version  :
*  Copyright: 2004 Mopius
* ============================================================================
*/

#ifndef MAEAPP_H
#define MAEAPP_H

// INCLUDES
#include <aknapp.h>

// CONSTANTS
// UID of the application
const TUid KUidMae = { 0x0120229F };

// CLASS DECLARATION

/**
* CMaeApp application class.
* Provides factory to create concrete document object.
* 
*/
class CMaeApp : public CAknApplication
    {
    
    public: // Functions from base classes
    private:

        /**
        * From CApaApplication, creates CMaeDocument document object.
        * @return A pointer to the created document object.
        */
        CApaDocument* CreateDocumentL();
        
        /**
        * From CApaApplication, returns application's UID (KUidMae).
        * @return The value of KUidMae.
        */
        TUid AppDllUid() const;
    };

#endif

// End of File

