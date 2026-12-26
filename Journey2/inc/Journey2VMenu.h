/*
* ============================================================================
*  Name     : CJourney2VMenu from Journey2VMenu.h
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Description:
*     Declares view for application.
*  Version  : 1.00
*  Copyright: Schlabo Systems 2004
* ============================================================================
*/

#ifndef JOURNEY2VMENU_H
#define JOURNEY2VMENU_H

// INCLUDES
#include <aknview.h>
#include <eikmenup.h> // for the menu pane

#include "Journey2AppUi.h"

// CONSTANTS
// UID of view
const TUid KMenuViewId = {1};


// FORWARD DECLARATIONS
class CJourney2CMenu;

// CLASS DECLARATION

/**
*  CJourney2VMenu view class.
* 
*/
class CJourney2VMenu : public CAknView
    {
    public: // Constructors and destructor

        /**
        * EPOC default constructor.
        */
        void ConstructL();

        /**
        * Destructor.
        */
        ~CJourney2VMenu();

    public: // Functions from base classes
        
        /**
        * From ?base_class ?member_description
        */
        TUid Id() const;

        /**
        * From ?base_class ?member_description
        */
        void HandleCommandL(TInt aCommand);

        /**
        * From ?base_class ?member_description
        */
        void HandleClientRectChange();
        
		// handle gaining or losing focus
		void HandleForegroundEventL(TBool aForeground);

	public:		// Own functions
		
    private:

        /**
        * From AknView, ?member_description
        */
        void DoActivateL(const TVwsViewId& aPrevViewId,TUid aCustomMessageId,
            const TDesC8& aCustomMessage);

        /**
        * From AknView, ?member_description
        */
        void DoDeactivate();

    private: // Own functions
        void CreateContainerL();

    private: // Data
        /**
        * Pointer to the container of this view.
        */
        CJourney2CMenu* iContainer;

    };

#endif

// End of File
