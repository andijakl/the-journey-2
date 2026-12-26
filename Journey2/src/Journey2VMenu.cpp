/*
* ============================================================================
*  Name     : CJourney2VMenu from Journey2VMenu.h
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Version  : 1.00
*  Copyright: Schlabo Systems 2004
* ============================================================================
*/

// INCLUDE FILES
#include  <aknviewappui.h>
#include  <avkon.hrh>
#include  <Journey2.rsg>
#include  "Journey2VMenu.h"
#include  "Journey2CMenu.h" 
#include  "journey2.hrh"

// ================= MEMBER FUNCTIONS =======================

// ---------------------------------------------------------
// CJourney2VMenu::ConstructL(const TRect& aRect)
// EPOC two-phased constructor
// ---------------------------------------------------------
//
void CJourney2VMenu::ConstructL()
    {
    BaseConstructL( R_JOURNEY2_VIEW1 );
    }

// ---------------------------------------------------------
// CJourney2VMenu::~CJourney2VMenu()
// ?implementation_description
// ---------------------------------------------------------
//
CJourney2VMenu::~CJourney2VMenu()
    {
    if ( iContainer )
        {
        AppUi()->RemoveFromViewStack( *this, iContainer );
        }

    delete iContainer;
    }

// ---------------------------------------------------------
// TUid CJourney2VMenu::Id()
// ?implementation_description
// ---------------------------------------------------------
//
TUid CJourney2VMenu::Id() const
    {
    return KMenuViewId;
    }

// ---------------------------------------------------------
// CJourney2VMenu::HandleCommandL(TInt aCommand)
// ?implementation_description
// ---------------------------------------------------------
//
void CJourney2VMenu::HandleCommandL(TInt aCommand)
    {   
    switch ( aCommand )
    {
        case EJourney2CmdMenu:
            {
		    AppUi()->HandleCommandL(EAknSoftkeyOptions);
            break;
            }
        case EJourney2CmdExit:
            {
		    AppUi()->HandleCommandL(EEikCmdExit);
            break;
            }
        default:
            {
            AppUi()->HandleCommandL( aCommand );
            break;
            }
        }
    }

// ---------------------------------------------------------
// CJourney2VMenu::HandleClientRectChange()
// ---------------------------------------------------------
//
void CJourney2VMenu::HandleClientRectChange()
    {
    if ( iContainer )
        {
        iContainer->SetRect( ClientRect() );
        }
    }

// ---------------------------------------------------------
// CJourney2VMenu::DoActivateL(...)
// ?implementation_description
// ---------------------------------------------------------
//
void CJourney2VMenu::DoActivateL(
   const TVwsViewId& /*aPrevViewId*/,TUid /*aCustomMessageId*/,
   const TDesC8& /*aCustomMessage*/)
{
	//__UHEAP_MARK;
    if (!iContainer)
    {
		TRAPD(err, CreateContainerL());
		if (err != KErrNone)
		{
			// Do not keep a container that is only partly constructed
			delete iContainer;
			iContainer = NULL;
			User::Leave(err);
		}
    } 
	//__UHEAP_MARKEND;
}

// ---------------------------------------------------------
void CJourney2VMenu::CreateContainerL()
{
	CJourney2AppUi *appUi = (CJourney2AppUi *)AppUi();
    iContainer = new (ELeave) CJourney2CMenu(*this, *(appUi->iSharedData));
    iContainer->SetMopParent(this);
#ifndef __UIQ__
	Cba()->MakeVisible(EFalse);
#else
	Cba()->MakeVisible(ETrue);

#endif
    iContainer->ConstructL( ClientRect() );
    AppUi()->AddToStackL( *this, iContainer );
}

// ---------------------------------------------------------
// CJourney2VMenu::HandleCommandL(TInt aCommand)
// ?implementation_description
// ---------------------------------------------------------
//
void CJourney2VMenu::DoDeactivate()
    {
    if ( iContainer )
        {
        AppUi()->RemoveFromViewStack( *this, iContainer );
        }
    
    delete iContainer;
    iContainer = NULL;
    }


//------------------------------------------------------------------------------
// Handle any change of focus
void CJourney2VMenu::HandleForegroundEventL(TBool aForeground)
{
    /*TApaTask task(iEikonEnv->WsSession());
    task.SetWgId(CEikonEnv::Static()->RootWin().Identifier());*/

    if (iContainer)
    {
        if (aForeground)
        {
            if (!iContainer->iForeGround)
            {
                iContainer->SetExtentToWholeScreen();
                iContainer->iForeGround = ETrue;
            }

            //task.BringToForeground();
        }
        else
        {

            iContainer->iForeGround = EFalse;
            iContainer->SetRect(ClientRect());

            //task.SendToBackground();
        }
    }

#ifdef __UIQ__
    AppUi()->HandleCommandL( aForeground ? EJourney2CmdForeground : EJourney2CmdBackground );
#endif

	// call base class event handler
    CAknView::HandleForegroundEventL(aForeground);
}
// End of File

