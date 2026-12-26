/*
* ============================================================================
*  Name     : CJourney2AppUi from Journey2AppUi.cpp
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Version  : 1.00
*  Copyright: Schlabo Systems 2004
* ============================================================================
*/

// INCLUDE FILES
#include "Journey2AppUi.h"
#include "Journey2VMenu.h"
#include "Journey2VGame.h"
#include <Journey2.rsg>
#include "journey2.hrh"

#include <avkon.hrh>

// ================= MEMBER FUNCTIONS =======================
//
// ----------------------------------------------------------
// CJourney2AppUi::ConstructL()
// ?implementation_description
// ----------------------------------------------------------
//
void CJourney2AppUi::ConstructL()
    {
    BaseConstructL();

	// DEBUG: This means that gc draw commands will show up in the emulator immediately, 
	// rather than when the window server client buffer is next flushed. This means you 
	// can step through the draw code and see the effect each line is having.
	//iEikonEnv->WsSession().SetAutoFlush(ETrue);

	iSecurityManager = CSecurityManager::NewL();
	
	DetermineAppPath();
	DetermineDriveForDataFiles();
	
	// Load database
	TFileName tempResFilename;
	SetWithFullPath(KDbFilename, tempResFilename);
	iDbEngine = CDbEngine::NewL(tempResFilename);

	iSharedData = new(ELeave)TJourney2SharedData();
	iSharedData->iCommInterface = this;
	iSharedData->iSecurityInterface = iSecurityManager;
	iSharedData->iResourceInterface = iDbEngine;

#ifdef __UIQ__
    // Capture jog dial events
    RWindowGroup windowGroup = iEikonEnv->RootWin();
    iHandleJogDialKeyLeft = windowGroup.CaptureKey(EKeyDevice3, 0, 0);
    iHandleJogDialKeyUpDownLeft = windowGroup.CaptureKeyUpAndDowns(EStdKeyDevice3, 0, 0);
    iHandleJogDialKeyRight = windowGroup.CaptureKey(EKeyDevice9, 0, 0);
    iHandleJogDialKeyUpDownRight = windowGroup.CaptureKeyUpAndDowns(EStdKeyDevice9, 0, 0); 
#endif


    CJourney2VMenu* view1 = new (ELeave) CJourney2VMenu;

    CleanupStack::PushL( view1 );
    view1->ConstructL();
    AddViewL( view1 );      // transfer ownership to CAknViewAppUi
    CleanupStack::Pop();    // view1

    CJourney2VGame* view2 = new (ELeave) CJourney2VGame;

    CleanupStack::PushL( view2 );
    view2->ConstructL();
    AddViewL( view2 );      // transfer ownership to CAknViewAppUi
    CleanupStack::Pop();    // view2

    SetDefaultViewL(*view1);

    }

// ----------------------------------------------------
// CJourney2AppUi::~CJourney2AppUi()
// Destructor
// Frees reserved resources
// ----------------------------------------------------
//
CJourney2AppUi::~CJourney2AppUi()
{
	delete iSecurityManager;
	iSecurityManager = NULL;
	delete iDbEngine;
	iDbEngine = NULL;
	delete iSharedData;
	iSharedData = NULL;
    
#ifdef __UIQ__
    // Release jog dial handling
    RWindowGroup windowGroup = iEikonEnv->RootWin();
    if (iHandleJogDialKeyLeft > 0)
    windowGroup.CancelCaptureKey(iHandleJogDialKeyLeft);
 
    if(iHandleJogDialKeyUpDownLeft > 0)
        windowGroup.CancelCaptureKeyUpAndDowns(iHandleJogDialKeyUpDownLeft);

     if(iHandleJogDialKeyRight > 0)
        windowGroup.CancelCaptureKey(iHandleJogDialKeyRight);
 
    if (iHandleJogDialKeyUpDownRight > 0)
        windowGroup.CancelCaptureKeyUpAndDowns(iHandleJogDialKeyUpDownRight);
#endif
}

// ------------------------------------------------------------------------------
// CJourney2AppUi::::DynInitMenuPaneL(TInt aResourceId,CEikMenuPane* aMenuPane)
//  This function is called by the EIKON framework just before it displays
//  a menu pane. Its default implementation is empty, and by overriding it,
//  the application can set the state of menu items dynamically according
//  to the state of application data.
// ------------------------------------------------------------------------------
//
void CJourney2AppUi::DynInitMenuPaneL(
    TInt /*aResourceId*/,CEikMenuPane* /*aMenuPane*/)
    {
    }


const void CJourney2AppUi::DetermineAppPath()
{
    TFileName appNamePath;

    // Get the full name and path of the application
    appNamePath = CEikonEnv::Static()->EikAppUi()->Application()->AppFullName();
    // Gets the drive letter and path from a file name. 
    iAppPath = BaflUtils::DriveAndPathFromFullName(appNamePath);

    #if defined(__WINS__) // if the resources are in emulators c (not z)
    iAppPath.Replace(0,1,_L("c"));
    #endif
}

const void CJourney2AppUi::SetWithFullPath(const TDesC& aFilename, TFileName& aFullName)
{
	aFullName.Zero();
    // Combine the path and the filename from the parameter
	aFullName.Append(iAppPath);
    aFullName.Append(aFilename);
}

const void CJourney2AppUi::DetermineDriveForDataFiles()
{
	// If the game is installed on a non-writable drive, use c-drive to store the
	// highscore file. If it's installed on c or the MMC, use the according drive so
	// that it gets uninstalled approprietly.
	
	SetWithFullPath(KProgressFilename, iProgressFilename);

	// Get drive letter of dir using string methods instead of parsing classes as it's
	// a simple call and saves overhead.
	TBuf<1> driveLetter = iProgressFilename.Left(1);
	driveLetter.LowerCase();
	_LIT(KDriveC, "c");
	_LIT(KDriveE, "e");

	// Check if the app is installed on c or e. If it is, the result will be 0 at the end.
	TInt result;
	result = driveLetter.Compare(KDriveC);
	if (result != 0)
		result = driveLetter.Compare(KDriveE);

	if (result != 0)
		// App is not installed on C or E - change drive letter to c
		iProgressFilename.Replace(0,1,KDriveC);
}

TDesC& CJourney2AppUi::GetProgressFilename()
{
	return iProgressFilename;
}

// ----------------------------------------------------
// CJourney2AppUi::HandleKeyEventL(
//     const TKeyEvent& aKeyEvent,TEventCode /*aType*/)
// ?implementation_description
// ----------------------------------------------------
//
TKeyResponse CJourney2AppUi::HandleKeyEventL(
    const TKeyEvent& /*aKeyEvent*/,TEventCode /*aType*/)
    {
        return EKeyWasNotConsumed;
    }

// ----------------------------------------------------
// CJourney2AppUi::HandleCommandL(TInt aCommand)
// ?implementation_description
// ----------------------------------------------------
//
void CJourney2AppUi::HandleCommandL(TInt aCommand)
    {
    switch ( aCommand )
        {
	    case EAknSoftkeyOptions:
            {
		        ProcessCommandL(aCommand);
	            break;
            }
        case EEikCmdExit:
            {
                Exit();
                break;
            }
        case EJourney2CmdStartGame:
            {
                // Activate the game-view and tell it to start a new game.
                // Only an ActivateLocalViewL with one parameter specifying the 
                // view is available, or the one used here with three parameters
                // and an descriptor as the third, which we do not need here, but still
                // have to pass.
                TPtrC8 temp;
                ActivateLocalViewL(KGameViewId, TUid::Uid(0), temp);
                break;
            }
        case EJourney2CmdContinueGame:
            {
                TPtrC8 temp;
                ActivateLocalViewL(KGameViewId, TUid::Uid(1), temp);
                break;
            }
        case EJourney2CmdReturnToMenu:
            {
                ActivateLocalViewL(KMenuViewId);
                break;
            }

#ifdef __UIQ__
        case EJourney2CmdBackground:
            {
            HandleForegroundCommand(EFalse);
            break;
            }
        case EJourney2CmdForeground:
            {
            HandleForegroundCommand(ETrue);
            break;
            }
#endif

        default:
            break;      
        }
    }

TBool CJourney2AppUi::ReadIniFile(TUid iInfo, void *ptr, TUint &size)
{
	TBool result = EFalse;
	RFs fs;
	User::LeaveIfError(fs.Connect());
	CleanupClosePushL( fs );
	RDictionaryReadStream rdsIniFile;
	CDictionaryStore *cdIniFile = Application()->OpenIniFileLC(fs);
	if (cdIniFile->IsPresentL(iInfo)){
		rdsIniFile.OpenLC(*cdIniFile, iInfo);
		TPtr8 buf((TUint8*)ptr, size);
		rdsIniFile.ReadL(buf);
		CleanupStack::PopAndDestroy(); // rdsIniFile
		result = ETrue;
	}
	CleanupStack::PopAndDestroy( 2 ); // fs, cdIniFile
	return result;
}

void CJourney2AppUi::WriteIniFile(TUid iInfo, void *ptr, TUint size)
{ 
	RFs fs;
	User::LeaveIfError(fs.Connect());
	CleanupClosePushL( fs );
	RDictionaryWriteStream rdsIniFile;
	CDictionaryStore *cdIniFile = Application()->OpenIniFileLC(fs);
	rdsIniFile.AssignLC(*cdIniFile, iInfo);
	TPtr8 buf((TUint8*)ptr, size, size);
	rdsIniFile.WriteL(buf);
	rdsIniFile.CommitL();
	CleanupStack::PopAndDestroy();
	cdIniFile->CommitL();
	CleanupStack::PopAndDestroy( 2 );
}

#ifdef __UIQ__
void CJourney2AppUi::HandleForegroundCommand(TBool aForeground)
{
    RWindowGroup windowGroup = iEikonEnv->RootWin();
    if (aForeground == EFalse) // going to background
        {
        if (iHandleJogDialKeyLeft > 0)
            {
            windowGroup.CancelCaptureKey(iHandleJogDialKeyLeft);
            iHandleJogDialKeyLeft = 0;
            }

        if(iHandleJogDialKeyUpDownLeft > 0)
            {
            windowGroup.CancelCaptureKeyUpAndDowns(iHandleJogDialKeyUpDownLeft);
            iHandleJogDialKeyUpDownLeft = 0;
            }

        if (iHandleJogDialKeyRight > 0)
            {
            windowGroup.CancelCaptureKey(iHandleJogDialKeyRight);
            iHandleJogDialKeyRight = 0;
            }

        if(iHandleJogDialKeyUpDownRight > 0)
            {
            windowGroup.CancelCaptureKeyUpAndDowns(iHandleJogDialKeyUpDownRight);
            iHandleJogDialKeyUpDownRight = 0;
            }
        }
    else // going to foreground
        {
        if(iHandleJogDialKeyLeft <= 0)
            iHandleJogDialKeyLeft = windowGroup.CaptureKey(EKeyDevice3, 0, 0);

        if (iHandleJogDialKeyUpDownLeft <= 0)
            iHandleJogDialKeyUpDownLeft =
                   windowGroup.CaptureKeyUpAndDowns(EStdKeyDevice3, 0, 0);

        if (iHandleJogDialKeyRight <= 0)
            iHandleJogDialKeyRight = windowGroup.CaptureKey(EKeyDevice9, 0, 0);

        if (iHandleJogDialKeyUpDownRight <= 0)
            iHandleJogDialKeyUpDownRight =
                   windowGroup.CaptureKeyUpAndDowns(EStdKeyDevice9, 0, 0);
        }
}
#endif

#ifdef __UIQ__
// Needed for releasing jog dial handle when going to the background
/*void CJourney2AppUi::HandleForegroundEventL(TBool aForeground)
{
    RWindowGroup windowGroup = iEikonEnv->RootWin();
        if (aForeground == EFalse) // going to background
            {
            if (iHandleJogDialKeyLeft > 0)
                {
                windowGroup.CancelCaptureKey(iHandleJogDialKeyLeft);
                iHandleJogDialKeyLeft = 0;
                }

            if(iHandleJogDialKeyUpDownLeft > 0)
                {
                windowGroup.CancelCaptureKeyUpAndDowns(iHandleJogDialKeyUpDownLeft);
                iHandleJogDialKeyUpDownLeft = 0;
                }

            if (iHandleJogDialKeyRight > 0)
                {
                windowGroup.CancelCaptureKey(iHandleJogDialKeyRight);
                iHandleJogDialKeyRight = 0;
                }

            if(iHandleJogDialKeyUpDownRight > 0)
                {
                windowGroup.CancelCaptureKeyUpAndDowns(iHandleJogDialKeyUpDownRight);
                iHandleJogDialKeyUpDownRight = 0;
                }
            }
        else // going to foreground
            {
            if(iHandleJogDialKeyLeft <= 0)
                iHandleJogDialKeyLeft = windowGroup.CaptureKey(EKeyDevice3, 0, 0);

            if (iHandleJogDialKeyUpDownLeft <= 0)
                iHandleJogDialKeyUpDownLeft =
                       windowGroup.CaptureKeyUpAndDowns(EStdKeyDevice3, 0, 0);

            if (iHandleJogDialKeyRight <= 0)
                iHandleJogDialKeyRight = windowGroup.CaptureKey(EKeyDevice9, 0, 0);

            if (iHandleJogDialKeyUpDownRight <= 0)
                iHandleJogDialKeyUpDownRight =
                       windowGroup.CaptureKeyUpAndDowns(EStdKeyDevice9, 0, 0);
            }
        //CEikAppUi::HandleForegroundEventL(aForeground);
        TVwsViewId activeViewId;
        TInt error = GetActiveViewId(activeViewId);

        if (error = KErrNone && activeViewId.iViewUid.iUid > 0)
        {
            View(activeViewId.iViewUid)->HandleCommandL(aForeground ? EJourney2CmdForeground : EJourney2CmdBackground);
        }

}*/
#endif

// End of File  
