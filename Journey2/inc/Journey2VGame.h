/*
* ============================================================================
*  Name     : CJourney2VGame from Journey2VGame.h
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Description:
*     Declares view for application.
*  Version  : 1.00
*  Copyright: Schlabo Systems 2004
* ============================================================================
*/

#ifndef JOURNEY2VGAME_H
#define JOURNEY2VGAME_H

// INCLUDES
#include <aknview.h>
#include <aknquerydialog.h>

// For getting telephone call state
#include <saclient.h>
#include <sacls.h>
#include <apgtask.h> 

#include "Journey2AppUi.h"

// CONSTANTS
// UID of view
const TUid KGameViewId = {2};

// FORWARD DECLARATIONS
class CJourney2CGame;

// CLASS DECLARATION

/**
*  CJourney2VGame view class.
* 
*/
class CJourney2VGame : public CAknView
    {
    public: // Constructors and destructor

        /**
        * EPOC default constructor.
        */
        void ConstructL();

        /**
        * Destructor.
        */
        ~CJourney2VGame();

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
		
		const void SetWithFullPath(const TDesC& aFilename, TFileName& aFullName);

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

	private:	// Own functions
		static TInt Tick( TAny * aObject );
		void NextTick( void );
		TBool CheckCall( void ); 
		void StopTimer(void);
		void SaveBeforeClosing();
		void CreateContainerL(TBool aStartNewGame);

    private: // Data
        /**
        * Pointer to the container of this view.
        */
        CJourney2CGame* iContainer;
		
		RSystemAgent* iAgent;
		CPeriodic* iPeriodic;

    };

#endif

// End of File
