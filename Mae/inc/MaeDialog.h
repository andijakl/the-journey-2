/*
* ============================================================================
*  Name     : CMaeDialog from MaeDialog.h
*  Part of  : Mae
*  Created  : 09.10.2004 by Andreas Jakl
*  Description:
*     Declares dialog for application.
*  Version  :
*  Copyright: 2004 Mopius
* ============================================================================
*/

#ifndef MAEDIALOG_H
#define MAEDIALOG_H

// INCLUDES
#include <eikdialg.h>

// FORWARD DECLARATIONS

// CLASS DECLARATION

/**
* CMaeDialog dialog class
* 
*/
class CMaeDialog : public CEikDialog
    {

    public: // Constructors and destructor
        /**
        * Destructor.
        */
        ~CMaeDialog();

    public: // New functions

    public: // Functions from base classes

    protected:  // New functions

    protected:  // Functions from base classes

        /**
        * From ?base_class ?member_description
        */
        void PreLayoutDynInitL();

        /**
        * From ?base_class ?member_description
        */
        TBool OkToExitL( TInt aButtonId );

    private: //data
    };

#endif

// End of File
