/*
* ============================================================================
*  Name     : CJourney2VGame from Journey2VGame.h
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
#include  "Journey2VGame.h"
#include  "Journey2CGame.h" 
#include  "journey2.hrh"

// ================= MEMBER FUNCTIONS =======================

// ---------------------------------------------------------
// CJourney2VGame::ConstructL(const TRect& aRect)
// EPOC two-phased constructor
// ---------------------------------------------------------
//
void CJourney2VGame::ConstructL()
{
    BaseConstructL( R_JOURNEY2_VIEW2 );
	
	// Connect to sys agent to be able to get telephone call state
	iAgent = new (ELeave) RSystemAgent;
    TInt error = iAgent->Connect();
    if (error != KErrNone)
    {
		// The game also works without knowing the call state
		delete iAgent;
		iAgent = NULL;
    }
}

// ---------------------------------------------------------
// CJourney2VGame::~CJourney2VGame()
// ?implementation_description
// ---------------------------------------------------------
//
CJourney2VGame::~CJourney2VGame()
    {
    if(iAgent)
    {
		iAgent->Close();
		delete iAgent;
		iAgent = NULL;
    }
	StopTimer();

    if ( iContainer )
        {
        AppUi()->RemoveFromViewStack( *this, iContainer );
        }

    delete iContainer;
    }

// ---------------------------------------------------------
// TUid CJourney2VGame::Id()
// ?implementation_description
// ---------------------------------------------------------
//
TUid CJourney2VGame::Id() const
    {
    return KGameViewId;
    }


const void CJourney2VGame::SetWithFullPath(const TDesC& aFilename, TFileName& aFullName)
{
	CJourney2AppUi *appUi = (CJourney2AppUi *)AppUi();
	appUi->SetWithFullPath(aFilename, aFullName);
}

// ---------------------------------------------------------
// CJourney2VGame::HandleCommandL(TInt aCommand)
// ?implementation_description
// ---------------------------------------------------------
//
void CJourney2VGame::HandleCommandL(TInt aCommand)
    {   
    switch ( aCommand )
        {
		case EJourney2CmdGameLeft:
		case EJourney2CmdGameRight:
			// Ignore left and right softkey commands, they are handled by the control
		break;
        /*case EJourney2CmdMenu:
            {
		    AppUi()->HandleCommandL(EAknSoftkeyOptions);
            break;
            }*/
        case EJourney2CmdReturnToMenu:
            {
            SaveBeforeClosing();
		    AppUi()->HandleCommandL(EJourney2CmdReturnToMenu);
            break;
            }
		case EEikCmdExit:
        case EJourney2CmdExit:
            {
            SaveBeforeClosing();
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

//------------------------------------------------------------------------------
// Save the game, but do not prevent the user from leaving it if that's not possible
void CJourney2VGame::SaveBeforeClosing()
{
	if (iContainer && iContainer->iEngine)
	{
		TRAPD(error, iContainer->iEngine->SaveGameProgressL());
		if (error != KErrNone)
			CEikonEnv::Static()->HandleError(error);	// Tell the user, e.g. disk full
	}
}

// ---------------------------------------------------------
// CJourney2VGame::HandleClientRectChange()
// ---------------------------------------------------------
//
void CJourney2VGame::HandleClientRectChange()
    {
    if ( iContainer )
        {
        iContainer->SetRect( ClientRect() );
        }
    }

//------------------------------------------------------------------------------
// Handle any change of focus
void CJourney2VGame::HandleForegroundEventL(TBool aForeground)
{
    /*TApaTask task(iEikonEnv->WsSession());
    task.SetWgId(CEikonEnv::Static()->RootWin().Identifier());*/

    // The container does not exist if activating the view failed
    if (aForeground && iContainer)
    {
        if (!iContainer->iForeGround)
        {
            iContainer->SetExtentToWholeScreen();
            iContainer->iForeGround = ETrue;
        }

    //    task.BringToForeground();
    }
    else if (iContainer)
    {
        iContainer->iForeGround = EFalse;
        iContainer->SetRect(ClientRect());
        //task.SendToBackground();
    }


    const TUid uID = KUidCurrentCall;
    TInt state = 0;

	if (aForeground) // gained focus
	{
        StopTimer();
		if (iContainer && iContainer->iEngine)
			iContainer->iEngine->iCallInProgress = EFalse;
	}
    else // lost focus
    {
		// If we lose the focus, save the game
		// Can't do that. This function also gets called when the view is destroyed, for example
		// when quitting the app. In this case, not all resources have to be left that are required
		// to save a game. For example iSharedData is already destroyed.
		/*if (iContainer->iEngine)
			iContainer->iEngine->SaveGameProgressL();*/
		
        //check if an incoming call occures
		if (iAgent)
		{
			state = iAgent->GetState(uID);

			switch(state)
			{
				/*
				case ESACallAlternating:break;
				case ESACallFax:break; 
				case ESACallData:break;
				case ESACallAlerting:break;
				*/
           
				case ESACallRinging:
				case ESACallVoice:
					{
						// Tell the engine not to play any sounds
						// The shared data is already deleted if this is called when quitting.
						if (iContainer && iContainer->iEngine && ((CJourney2AppUi *)AppUi())->iSharedData)
						{
							// Save progress here, where we can be sure that it's going to work.
							TRAPD(err, iContainer->iEngine->SaveGameProgressL());
							iContainer->iEngine->iCallInProgress = ETrue;
						}

						// Send our window to the back so that the user can access the telephony menus
						RWindowGroup *pWG = &CCoeEnv::Static()->RootWin();
						pWG->SetOrdinalPosition(-1);

						const TInt KTickIntervall = 500000;

						StopTimer();

						iPeriodic = CPeriodic::NewL(0);
						iPeriodic->Start( KTickIntervall, KTickIntervall, TCallBack(Tick, this));
					}
					break;

				/*
				case ESACallNone:break;
				*/

				default:
				break;
			}
		}
    }

#ifdef __UIQ__
    AppUi()->HandleCommandL( aForeground ? EJourney2CmdForeground : EJourney2CmdBackground );
#endif

	// call base class event handler
    CAknView::HandleForegroundEventL(aForeground);
}


//------------------------------------------------------------------------------
// static timer-callback
TInt CJourney2VGame::Tick( TAny * aObject )
{
    // call non-static methode
    ((CJourney2VGame*)aObject)->NextTick();

    // allow the timer to continue it's work
    return 1;
}

//------------------------------------------------------------------------------
// non-static timer-methode
void CJourney2VGame::NextTick( void )
{
    if (!CheckCall())
    {
        // Only stop the timer. It must not be deleted here, as this function is
        // called by the timer itself.
        iPeriodic->Cancel();

        RWindowGroup *pWG = &CCoeEnv::Static()->RootWin();
        pWG->SetOrdinalPosition(0);            
    }
}

//------------------------------------------------------------------------------
TBool CJourney2VGame::CheckCall( void )
{
    if (!iAgent)
        return EFalse;

    const TUid uID = KUidCurrentCall;
    TInt state = iAgent->GetState(uID);

    return(state != ESACallNone);
} 

//------------------------------------------------------------------------------
void CJourney2VGame::StopTimer(void)
{
	if (iPeriodic)
	{
		iPeriodic->Cancel();
		delete iPeriodic;
		iPeriodic=NULL;
	}
}

// ---------------------------------------------------------
// CJourney2VGame::DoActivateL(...)
// ?implementation_description
// ---------------------------------------------------------
//
void CJourney2VGame::DoActivateL(
   const TVwsViewId& /*aPrevViewId*/,TUid aCustomMessageId,
   const TDesC8& /*aCustomMessage*/)
{
	//__UHEAP_MARK;
    if (!iContainer)
    {
		TRAPD(err, CreateContainerL(aCustomMessageId.iUid == 0));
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
void CJourney2VGame::CreateContainerL(TBool aStartNewGame)
{
	CJourney2AppUi *appUi = (CJourney2AppUi *)AppUi();
    iContainer = new (ELeave) CJourney2CGame(*this, *(appUi->iSharedData));
    iContainer->SetMopParent(this);
#ifndef __UIQ__
	Cba()->MakeVisible(EFalse);
#endif
    iContainer->ConstructL( ClientRect() );
    AppUi()->AddToStackL( *this, iContainer );

	TInt err;
    if (aStartNewGame)
	{
		TRAP(err, iContainer->iEngine->StartNewGameL());
	}
    else
	{
		TRAP(err, iContainer->iEngine->ContinueGameL());
	}

	if (err != KErrNone)
	{
        AppUi()->RemoveFromViewStack( *this, iContainer );
		User::Leave(err);
	}
}

// ---------------------------------------------------------
void CJourney2VGame::DoDeactivate()
    {
    if ( iContainer )
        {
        AppUi()->RemoveFromViewStack( *this, iContainer );
        }
    
    delete iContainer;
    iContainer = NULL;
    }



// End of File


