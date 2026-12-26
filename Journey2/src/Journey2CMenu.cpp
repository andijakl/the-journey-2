/*
* ============================================================================
*  Name     : CJourney2CMenu from Journey2CMenu.h
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Version  : 1.00
*  Copyright: Schlabo Systems 2004
* ============================================================================
*/

// INCLUDE FILES
#include "Journey2CMenu.h"

// ================= MEMBER FUNCTIONS =======================

CJourney2CMenu::CJourney2CMenu(CJourney2VMenu& aOwningView, TJourney2SharedData& aSharedData)
:   iForeGround(EFalse),
	iOwningView(aOwningView),
	iSharedData(aSharedData)
{
}
// ---------------------------------------------------------
// CJourney2CMenu::ConstructL(const TRect& aRect)
// EPOC two phased constructor
// ---------------------------------------------------------
//
void CJourney2CMenu::ConstructL(const TRect& /*aRect*/)
    {
    CreateWindowL();
    
    TRect screenRect = TRect(0,0,SCREEN_WIDTH, SCREEN_HEIGHT);
    //TPoint screenMiddle(screenRect.Width() / 2, screenRect.Height() / 2);

	// Check version of ini file
	TBool loadSettings = EFalse;
	TInt versionFileNumber = 0;
	TUint settingsSize = sizeof(versionFileNumber);
	if (iSharedData.iCommInterface->ReadIniFile(uidVersion, &versionFileNumber, settingsSize))
	{
		if (versionFileNumber == INI_FILE_VERSION_NUMBER)
			loadSettings = ETrue;
	}

	if (!loadSettings)
	{
		// Either no ini file was present, or it was the wrong version number.
		// -> Create it / update contents to the new version number
		versionFileNumber = INI_FILE_VERSION_NUMBER;
		iSharedData.iCommInterface->WriteIniFile(uidVersion, &versionFileNumber, settingsSize);
	}

	// Load Settings
	TJourney2Settings settings;
	settingsSize = sizeof(settings);
	if (loadSettings && iSharedData.iCommInterface->ReadIniFile(uidSettings, &settings, settingsSize))
	{
		iSharedData.iSettings = settings;
	}
	else
	{
		// Use default values
		iSharedData.iSettings.iShowMenuNumbers = EFalse;
		iSharedData.iSettings.iSoundLevel = 2;
		iSharedData.iSettings.iScrollType = EPage1;
		iSharedData.iSettings.iBackLightOn = EFalse;
		iSharedData.iSettings.iActivationCode = 1;
		iSharedData.iCommInterface->WriteIniFile(uidSettings, &iSharedData.iSettings, settingsSize);
	}
	
	// DEBUG
	//iSharedData.iSettings.iActivationCode = 215586;	// Correct code for sx1
	//iSharedData.iSettings.iActivationCode = 215587;	// Wrong code for sx1

	// Check activation code
	iRegistered = iSharedData.iSecurityInterface->DoCheck1(iSharedData.iSettings.iActivationCode);

/*#if defined (__WINS__)
	iRegistered = ETrue;
#endif*/
#if IS_CORPORATE_VER
	// Get name from database
	HBufC* textCache = iSharedData.iResourceInterface->AllocReadAnyResourceLC(R_MISC_09);
	if (textCache->Length() > 0)
		iRegistered = ETrue;
	CleanupStack::PopAndDestroy(textCache);
#endif
	
    // Create backbuffer-bitmap (fullscreen)
    iBackBufferBmp = new (ELeave) CFbsBitmap;
    User::LeaveIfError(iBackBufferBmp->Create(screenRect.Size(), EColor4K));
	iBackBufferBmpDrawingDevice = CFbsBitmapDevice::NewL( iBackBufferBmp );
	//create graphics context for the bitmap
	User::LeaveIfError( iBackBufferBmpDrawingDevice->CreateContext(iBackBufferBmpGc) );

	iHelpActive = EFalse;

	// Check if a valid game progress file exists. If the file is damaged,
	// treat it like a missing file - the user has to be able to start the game.
    TBool progressFileExists = EFalse;
	TRAPD(progressError, progressFileExists = CheckProgressFileL());
	if (progressError == KErrNoMemory)
		User::Leave(progressError);
	else if (progressError != KErrNone)
		progressFileExists = EFalse;
	
    LoadArtL();
	
	iHelpTextBox = new (ELeave) CTextBox(HELPTEXT_UPPERLEFT_POS, TSize(HELPTEXT_WIDTH, HELPTEXT_HEIGHT), iSharedData);
	iHelpTextBox->ConstructL();

	InitMenuL(progressFileExists);

    SetRect(screenRect);
    ActivateL();
    }


//------------------------------------------------------------------------------
TBool CJourney2CMenu::CheckProgressFileL()
{
	TFileName fullName = iSharedData.iCommInterface->GetProgressFilename();

    RFs fileServerSession;
    User::LeaveIfError(fileServerSession.Connect());
    CleanupClosePushL(fileServerSession);

	// Leaves if the file does not exist
	CFileStore* store = CDirectFileStore::OpenLC(fileServerSession, fullName, EFileRead);

	// Open the data stream inside the store
	RStoreReadStream stream;
	stream.OpenLC(*store, store->Root());

	// Check the version number of the progress file (if it matches with
	// the adventure engine used by this app).
	TInt fileVersion = stream.ReadInt32L();

	// Delete all the remaining stuff on the cleanup stack
	// (file server session, store, stream)
	CleanupStack::PopAndDestroy(3);

	return (fileVersion == ADVENTUREENGINE_FILE_VERSION_NUMBER);
}


//------------------------------------------------------------------------------
void CJourney2CMenu::InitMenuL(TBool showContinue)
{
	// Don't draw the menu in the correct center but a bit below it, to give the 
	// title more room.
	TPoint screenMiddle(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 20);

	iMenu = CMenu::NewL(EIdMain, screenMiddle, iCenter, NO_TEXT, NO_TEXT, iSharedData, iBmpNumbers, iBmpNumbersM);

	iMenu->AddItemL(R_MENU_CONTINUE, ECmdContinue, NO_OBJ, showContinue);

	if (showContinue)
	{
		// Security question when starting a new game and a savegame exists
		CMenu* subMenu = CMenu::NewL(EIdStartWarning, screenMiddle, iCenter, R_MENU_START_TITLE, R_MENU_START_WARNING, iSharedData, iBmpNumbers, iBmpNumbersM);
		iMenu->AddSubmenuL(subMenu);
		subMenu->AddItemL(R_MENU_START_YES, ECmdStartYes, NO_OBJ, ETrue);
		subMenu->AddItemL(R_MENU_RETURN, ECmdBack, NO_OBJ, ETrue);
		iMenu->AddItemL(R_MENU_STARTGAME, ECmdStartgame, EIdStartWarning, ETrue);
	}
	else
	{
		iMenu->AddItemL(R_MENU_STARTGAME, ECmdStartgame, NO_OBJ, ETrue);
	}

	// Settings submenu
    CMenu* settingsSubMenu = CMenu::NewL(EIdSettings, screenMiddle, iCenter, R_MENU_SETTINGS_TITLE, NO_TEXT, iSharedData, iBmpNumbers, iBmpNumbersM);
	iMenu->AddSubmenuL(settingsSubMenu);
	settingsSubMenu->AddItemL(R_MENU_SETTINGS_SOUND_ON, ECmdSoundOff, NO_OBJ, EFalse);
	settingsSubMenu->AddItemL(R_MENU_SETTINGS_SOUND_OFF, ECmdSoundOn, NO_OBJ, EFalse);
	settingsSubMenu->AddItemL(R_MENU_SETTINGS_SOUND_LOW, ECmdSoundHigh, NO_OBJ, EFalse);
	settingsSubMenu->AddItemL(R_MENU_SETTINGS_SOUND_HIGH, ECmdSoundLow, NO_OBJ, EFalse);
	settingsSubMenu->AddItemL(R_MENU_SETTINGS_NUMBERS_ON, ECmdNumbersOff, NO_OBJ, EFalse);
	settingsSubMenu->AddItemL(R_MENU_SETTINGS_NUMBERS_OFF, ECmdNumbersOn, NO_OBJ, EFalse);
	settingsSubMenu->AddItemL(R_MENU_SETTINGS_SCR_LINE, ECmdScrollPage1, NO_OBJ, EFalse);
	settingsSubMenu->AddItemL(R_MENU_SETTINGS_SCR_PAGE1, ECmdScrollPage, NO_OBJ, EFalse);
	settingsSubMenu->AddItemL(R_MENU_SETTINGS_SCR_PAGE, ECmdScrollLine, NO_OBJ, EFalse);
	settingsSubMenu->AddItemL(R_MENU_SETTINGS_LIGHT_ON, ECmdLightOff, NO_OBJ, EFalse);
	settingsSubMenu->AddItemL(R_MENU_SETTINGS_LIGHT_OFF, ECmdLightOn, NO_OBJ, EFalse);
	settingsSubMenu->AddItemL(R_MENU_RETURN, ECmdBack, NO_OBJ, ETrue);
	iMenu->AddItemL(R_MENU_SETTINGS_TITLE, ECmdSettings, EIdSettings, ETrue);

	// Help submenu
	CMenu* helpSubMenu = CMenu::NewL(EIdHelp, screenMiddle, iCenter, R_MENU_HELP_TITLE, R_MENU_HELP_SUBTEXT, iSharedData, iBmpNumbers, iBmpNumbersM);
	iMenu->AddSubmenuL(helpSubMenu);
	helpSubMenu->AddItemL(R_MISC_01, ECmdHelpOverview, NO_OBJ, ETrue);
	helpSubMenu->AddItemL(R_MISC_03, ECmdHelpHowto, NO_OBJ, ETrue);
	helpSubMenu->AddItemL(R_MISC_05, ECmdHelpLocation, NO_OBJ, ETrue);
	helpSubMenu->AddItemL(R_MISC_07, ECmdHelpSettings, NO_OBJ, ETrue);
	helpSubMenu->AddItemL(R_MENU_HELP_ABOUT, ECmdHelpAbout, EIdAbout, ETrue);
	helpSubMenu->AddItemL(R_MENU_RETURN, ECmdBack, NO_OBJ, ETrue);
	iMenu->AddItemL(R_MENU_HELP_TITLE, ECmdHelp, EIdHelp, ETrue);

	// About submenu
	CMenu* aboutSubMenu = CMenu::NewL(EIdAbout, screenMiddle, iCenter, R_MENU_MAINTITLE, R_MENU_HELP_ABOUT_SUBTEXT, iSharedData, iBmpNumbers, iBmpNumbersM);
	helpSubMenu->AddSubmenuL(aboutSubMenu);
	aboutSubMenu->AddItemL(R_MENU_HELP_CREDITS, ECmdCredits, EIdCredits, ETrue);
	aboutSubMenu->AddItemL(R_MENU_OK, ECmdBack, NO_OBJ, ETrue);

	// Credits submenu
	CMenu* creditsSubMenu = CMenu::NewL(EIdCredits, screenMiddle, iCenter, R_MENU_HELP_CREDITS, R_MENU_HELP_CREDITS_SUBTEXT, iSharedData, iBmpNumbers, iBmpNumbersM);
	aboutSubMenu->AddSubmenuL(creditsSubMenu);
	creditsSubMenu->AddItemL(R_MENU_OK, ECmdBack, NO_OBJ, ETrue);

	if (!iRegistered)
	{
		// Register submenu
		CMenu* registerSubMenu = CMenu::NewL(EIdRegister, screenMiddle, iCenter, R_REG_09, NO_TEXT, iSharedData, iBmpNumbers, iBmpNumbersM);
		iMenu->AddSubmenuL(registerSubMenu);
		registerSubMenu->AddItemL(R_REG_10, ECmdRegInstructions, NO_OBJ, ETrue);
		registerSubMenu->AddItemL(R_REG_11, ECmdRegViewReg, NO_OBJ, ETrue);
		registerSubMenu->AddItemL(R_REG_12, ECmdRegEnterAct, NO_OBJ, ETrue);
		registerSubMenu->AddItemL(R_MENU_RETURN, ECmdBack, NO_OBJ, ETrue);
		iMenu->AddItemL(R_REG_09, ECmdRegister, EIdRegister, ETrue);

		// Successful registration box
		CMenu* regSuccessSubMenu = CMenu::NewL(EIdRegOk, screenMiddle, iCenter, R_REG_02, R_REG_03, iSharedData, iBmpNumbers, iBmpNumbersM);
		iMenu->AddSubmenuL(regSuccessSubMenu);
		regSuccessSubMenu->AddItemL(R_MENU_OK, ECmdBack, NO_OBJ, ETrue);

		// Registration failure box
		CMenu* regFailSubMenu = CMenu::NewL(EIdRegFail, screenMiddle, iCenter, R_REG_04, R_REG_05, iSharedData, iBmpNumbers, iBmpNumbersM);
		iMenu->AddSubmenuL(regFailSubMenu);
		regFailSubMenu->AddItemL(R_MENU_OK, ECmdBack, NO_OBJ, ETrue);
	}

	// Really quit submenu
	CMenu* quitSubMenu = CMenu::NewL(EIdQuit, screenMiddle, iCenter, NO_TEXT, R_MENU_QUIT_SUBTEXT, iSharedData, iBmpNumbers, iBmpNumbersM);
	iMenu->AddSubmenuL(quitSubMenu);
	quitSubMenu->AddItemL(R_MENU_YES, ECmdQuitYes, NO_OBJ, ETrue);
	quitSubMenu->AddItemL(R_MENU_NO, ECmdBack, NO_OBJ, ETrue);

	iMenu->AddItemL(R_MENU_QUITGAME, ECmdQuitgame, EIdQuit, ETrue);

	// Configure settings submenu
	SetMenuNumberDisplay(iSharedData.iSettings.iShowMenuNumbers, EFalse);
	SetSoundLevel(iSharedData.iSettings.iSoundLevel, EFalse);
	SetScrollType(iSharedData.iSettings.iScrollType, EFalse);
	SetBacklight(iSharedData.iSettings.iBackLightOn, EFalse);
}

// Destructor
CJourney2CMenu::~CJourney2CMenu()
{
	DELETE_AND_NULLZ(iMenu);
	DELETE_AND_NULLZ(iHelpTextBox);

	// Delete bitmaps
    DELETE_AND_NULLZ(iBackBufferBmpGc);
    DELETE_AND_NULLZ(iBackBufferBmpDrawingDevice);
    DELETE_AND_NULLZ(iBackBufferBmp);
    DELETE_AND_NULLZ(iBmpIntroScreen);
    DELETE_AND_NULLZ(iBmpNumbers);
    DELETE_AND_NULLZ(iBmpNumbersM);
	iBmpArrows.DeleteAll();
#ifdef __UIQ__
    DELETE_AND_NULLZ(iBmpSymbolOk);
#endif
	
}

// ---------------------------------------------------------
// CJourney2CMenu::SizeChanged()
// Called by framework when the view size is changed
// ---------------------------------------------------------
//
void CJourney2CMenu::SizeChanged()
    {
    // TODO: Add here control resize code etc.
    }

// ---------------------------------------------------------
// CJourney2CMenu::CountComponentControls() const
// ---------------------------------------------------------
//
TInt CJourney2CMenu::CountComponentControls() const
    {
    return 0; // return nbr of controls inside this container
    }

// ---------------------------------------------------------
// CJourney2CMenu::ComponentControl(TInt aIndex) const
// ---------------------------------------------------------
//
CCoeControl* CJourney2CMenu::ComponentControl(TInt /*aIndex*/) const
    {
        return NULL;
    }


// ---------------------------------------------------------
// CJourney2CMenu::Draw(const TRect& aRect) const
// ---------------------------------------------------------
//
void CJourney2CMenu::Draw(const TRect& aRect) const
{
    if (!iForeGround)
        return;

    CWindowGc& gc = SystemGc();

	if (iBmpIntroScreen)
	{
		iBackBufferBmpGc->BitBlt(TPoint(0, 0), iBmpIntroScreen);
	}
	
	// Assign properties to bitmap gc
	iBackBufferBmpGc->UseFont(iEikonEnv->DenseFont());
	iBackBufferBmpGc->SetPenColor(KTextColor);
	iBackBufferBmpGc->SetPenStyle(CGraphicsContext::ESolidPen);
    iBackBufferBmpGc->SetBrushStyle(CGraphicsContext::ENullBrush);

	// Draw demo version text (if unregistered)
	if (!iRegistered)
	{
		TRAPD(error, DrawDemoTextL(iBackBufferBmpGc));
	}
	
	// Draw corporate version text (if corporate version)
#if IS_CORPORATE_VER
	TRAPD(error, DrawCorporateTextL(iBackBufferBmpGc));
#endif

	// Draw main menu
	TRAPD(menuError, iMenu->Draw(iBackBufferBmp, iBackBufferBmpGc, iSharedData.iSettings.iShowMenuNumbers));

	// Help textbox
	if (iHelpActive)
	{
		// Draw background box and text
		iMenu->DrawMenuRectangle(iBackBufferBmp, iBackBufferBmpGc, TRect(HELPTEXT_UPPERLEFT_POS - TPoint(POPUP_BORDER, POPUP_BORDER), TSize(HELPTEXT_WIDTH + (POPUP_BORDER * 2), HELPTEXT_HEIGHT + (POPUP_BORDER * 2))));
		iHelpTextBox->Draw(iBackBufferBmpGc);

		// Draw scroll arrows
		if (iHelpTextBox->IsScrollUpPossible())
			iBackBufferBmpGc->BitBlt(HELP_ARROW_UP_POS, iBmpArrows[0]);
		if (iHelpTextBox->IsScrollDownPossible())
			iBackBufferBmpGc->BitBlt(HELP_ARROW_DOWN_POS, iBmpArrows[1]);
        
#ifdef __UIQ__
		// Display back text and point
        iBackBufferBmpGc->BitBlt(CONTINUE_POS, iBmpSymbolOk);

		// Print back-text
        TBuf<30> textResource;
        CEikonEnv::Static()->ReadResource(textResource, R_SK_BACK);
        iBackBufferBmpGc->UseFont(iEikonEnv->DenseFont());
        iBackBufferBmpGc->DrawText(textResource, CONTINUETEXT_POS);
#endif
	}

    iBackBufferBmpGc->DiscardFont();
	
	// Softkey-labels
	DrawSoftkeyLabels(iBackBufferBmpGc);

    gc.BitBlt(aRect.iTl, iBackBufferBmp, aRect);
        //TPoint(0, 0), iBackBufferBmp);
}

//------------------------------------------------------------------------------
void CJourney2CMenu::DrawSoftkeyLabels(CFbsBitGc* aBmpGc) const
{
#ifndef __UIQ__
	TInt leftLabelTextRes = R_SK_SELECT;
	TInt rightLabelTextRes = R_SK_BACK;

	// Assign text resource IDs
	if (iHelpActive)
	{
		leftLabelTextRes = R_SK_BACK;
	}
	else if (iMenu->iSubmenuActiveId == NO_OBJ)
	{
		// Main menu -> quit game
		rightLabelTextRes = R_SK_QUIT;
	}

	// Draw the labels to the bitmap gc
    aBmpGc->UseFont(iEikonEnv->DenseFont());
    aBmpGc->SetBrushStyle(CGraphicsContext::ENullBrush);
	aBmpGc->SetPenColor(KTextDarkColor);
    TBuf<15> textResource;
	if (leftLabelTextRes != NO_TEXT)
	{
		CEikonEnv::Static()->ReadResource(textResource, leftLabelTextRes);
		aBmpGc->DrawText(textResource, TPoint(3, SCREEN_HEIGHT - 2));
	}
	if (rightLabelTextRes != NO_TEXT)
	{
		CEikonEnv::Static()->ReadResource(textResource, rightLabelTextRes);
		aBmpGc->DrawText(textResource, TRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT), SCREEN_HEIGHT - 2, CGraphicsContext::ERight, 3);
	}
#endif
}

//------------------------------------------------------------------------------
void CJourney2CMenu::DrawDemoTextL(CFbsBitGc* aBmpGc) const
{
	//HBufC* textCache = CEikonEnv::Static()->AllocReadResourceLC(R_DEMO);
	HBufC* textCache = iSharedData.iResourceInterface->AllocReadAnyResourceLC(R_REG_08);
	aBmpGc->SetPenColor(KTextColor);
	aBmpGc->DrawText(*textCache, TRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT), DEMOTEXT_Y_POS, CGraphicsContext::ECenter);
	CleanupStack::PopAndDestroy(textCache);
}

//------------------------------------------------------------------------------
void CJourney2CMenu::DrawCorporateTextL(CFbsBitGc* aBmpGc) const
{
	HBufC* textCache = iSharedData.iResourceInterface->AllocReadAnyResourceLC(R_MISC_09);
	aBmpGc->SetPenColor(KTextColor);
	aBmpGc->DrawText(*textCache, TRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT), DEMOTEXT_Y_POS, CGraphicsContext::ECenter);
	CleanupStack::PopAndDestroy(textCache);
}

// ---------------------------------------------------------
void CJourney2CMenu::LoadArtL()
{
    // Background picture
	_LIT(KBmpMenuBg, "menu_bg.dat");
	iBmpIntroScreen = CPngLoader::LoadImageL(KBmpMenuBg, EColor4K);

	// Menu-Numbers
	_LIT(KBmpNumbers, "numbers.dat");
	iBmpNumbers = CPngLoader::LoadImageL(KBmpNumbers, EColor4K);

	// Menu-Number Masks
	_LIT(KBmpNumbersM, "numbers_m.dat");
	iBmpNumbersM = CPngLoader::LoadImageL(KBmpNumbersM, EColor4K);

	// Arrows
	_LIT(KBmpArrows,			"arrows.dat");
	CPngLoader::LoadAndSplitImageL(KBmpArrows, iBmpArrows.Begin(), 2, EColor4K);
	
#ifdef __UIQ__
	// Symbol OK
	_LIT(KBmpSymbolOk,			"symbol_ok.dat");
	iBmpSymbolOk = CPngLoader::LoadImageL(KBmpSymbolOk, EColor4K);
#endif
}

//------------------------------------------------------------------------------
void CJourney2CMenu::ForceRedraw()
{
    Window().Invalidate();
}

//------------------------------------------------------------------------------
void CJourney2CMenu::SetMenuNumberDisplay(TBool aNumbersOnOff, TBool aSaveChanges)
{
	CMenu* settingsSubMenu = iMenu->GetSubmenuWithId(EIdSettings, EFalse);
	if (settingsSubMenu)
	{
		settingsSubMenu->SetItemVisibility(ECmdNumbersOn, !aNumbersOnOff);
		settingsSubMenu->SetItemVisibility(ECmdNumbersOff, aNumbersOnOff);
	}
	if (aSaveChanges)
	{
		iSharedData.iSettings.iShowMenuNumbers = aNumbersOnOff;
		TUint settingsSize = sizeof(iSharedData.iSettings);
		iSharedData.iCommInterface->WriteIniFile(uidSettings, &iSharedData.iSettings, settingsSize);
		ForceRedraw();
	}
}

//------------------------------------------------------------------------------
void CJourney2CMenu::SetScrollType(eScrollTypes aScrollType, TBool aSaveChanges)
{
	iHelpTextBox->SetScrollType(aScrollType);
	CMenu* settingsSubMenu = iMenu->GetSubmenuWithId(EIdSettings, EFalse);
	if (settingsSubMenu)
	{
		settingsSubMenu->SetItemVisibility(ECmdScrollPage1, (aScrollType == ELine));
		settingsSubMenu->SetItemVisibility(ECmdScrollPage, (aScrollType == EPage1));
		settingsSubMenu->SetItemVisibility(ECmdScrollLine, (aScrollType == EPage));
	}
	if (aSaveChanges)
	{
		iSharedData.iSettings.iScrollType = aScrollType;
		TUint settingsSize = sizeof(iSharedData.iSettings);
		iSharedData.iCommInterface->WriteIniFile(uidSettings, &iSharedData.iSettings, settingsSize);
		ForceRedraw();
	}
}

//------------------------------------------------------------------------------
void CJourney2CMenu::SetSoundLevel(TInt aSoundLevel, TBool aSaveChanges)
{
	CMenu* settingsSubMenu = iMenu->GetSubmenuWithId(EIdSettings, EFalse);
	if (settingsSubMenu)
	{
		TBool showDeactivate = EFalse, showActivate = EFalse, showToLow = EFalse, showToHigh = EFalse;
		if (aSoundLevel == 0)
		{
			showActivate = ETrue;
		}
		else if (aSoundLevel == 1)
		{
			showDeactivate = ETrue;
			showToLow = ETrue;
		}
		else
		{
			showDeactivate = ETrue;
			showToHigh = ETrue;
		}
		settingsSubMenu->SetItemVisibility(ECmdSoundOn, showActivate);
		settingsSubMenu->SetItemVisibility(ECmdSoundOff, showDeactivate);
		settingsSubMenu->SetItemVisibility(ECmdSoundLow, showToLow);
		settingsSubMenu->SetItemVisibility(ECmdSoundHigh, showToHigh);
	}
	if (aSaveChanges)
	{
		iSharedData.iSettings.iSoundLevel = aSoundLevel;
		TUint settingsSize = sizeof(iSharedData.iSettings);
		iSharedData.iCommInterface->WriteIniFile(uidSettings, &iSharedData.iSettings, settingsSize);
	}
	ForceRedraw();
}

//------------------------------------------------------------------------------
void CJourney2CMenu::SetBacklight(TBool aLightOnOff, TBool aSaveChanges)
{
	CMenu* settingsSubMenu = iMenu->GetSubmenuWithId(EIdSettings, EFalse);
	if (settingsSubMenu)
	{
		settingsSubMenu->SetItemVisibility(ECmdLightOn, !aLightOnOff);
		settingsSubMenu->SetItemVisibility(ECmdLightOff, aLightOnOff);
	}
	if (aSaveChanges)
	{
		iSharedData.iSettings.iBackLightOn = aLightOnOff;
		TUint settingsSize = sizeof(iSharedData.iSettings);
		iSharedData.iCommInterface->WriteIniFile(uidSettings, &iSharedData.iSettings, settingsSize);
		ForceRedraw();
	}
}

//------------------------------------------------------------------------------
TKeyResponse CJourney2CMenu::OfferKeyEventL(const TKeyEvent& aKeyEvent, TEventCode aType)
{
    TKeyResponse returnVal = EKeyWasNotConsumed;
    if(aType == EEventKeyDown)
    {
		TBool forceRedraw = EFalse;
		TBool handleOk = EFalse;
		
		if (aKeyEvent.iScanCode > 47 && aKeyEvent.iScanCode < 58)
		{
			TInt numberPressed = aKeyEvent.iScanCode - 48;
			if (numberPressed == 0)
				numberPressed = 10;	// If user pressed 0, make it a 10.

			if (!iHelpActive)
				handleOk = iMenu->SetSelectedItemNum(numberPressed);
		}
		else
		{
			switch ( aKeyEvent.iScanCode )
			{
#ifdef __UIQ__
				case EStdKeyPageDown:
                case EStdQuartzKeyTwoWayDown:
                case EStdQuartzKeyFourWayDown:
				case EStdKeyDownArrow:
#else
				case EStdKeyDownArrow:
#endif
					{
						if (iHelpActive)
							iHelpTextBox->ScrollDown();
						else
							iMenu->HandleJoystickMove(iDown);
						forceRedraw = ETrue;
						break;
					}
#ifdef __UIQ__
				case EStdKeyPageUp:
                case EStdQuartzKeyTwoWayUp:
                case EStdQuartzKeyFourWayUp:
				case EStdKeyUpArrow:
#else
				case EStdKeyUpArrow:
#endif
					{
						if (iHelpActive)
							iHelpTextBox->ScrollUp();
						else
							iMenu->HandleJoystickMove(iUp);
						forceRedraw = ETrue;
						break;
					}
#ifdef __UIQ__
                case EStdKeyEnter:
                case EStdQuartzKeyConfirm:
#else
				case EStdKeyDevice0:		// Left softkey			// Should use: code = EKeyCBA1
				case EStdKeyDevice3:		// Joystick				// Should use: EKeyOK
#endif
					{
						handleOk = ETrue;
						break;
					}
#ifdef __UIQ__
                case EStdKeyDevice0:
#else
				case EStdKeyDevice1:		// Right softkey
#endif
					{
						if (iHelpActive)
						{
							iHelpActive = EFalse;
						}
						else
						{
							TBool isInMainMenu = iMenu->HandleBack();
							if (isInMainMenu)
							{
								iMenu->SetMySelectedItemId(ECmdQuitgame);
								handleOk = ETrue;
							}
						}
						forceRedraw = ETrue;
						break;
					}
			}
		}
		if (handleOk)
		{
			if (iHelpActive)
			{
				iHelpActive = EFalse;
			}
			else
			{
				TInt commandId = iMenu->HandleOk();
                ExecuteCommandId(commandId);
			}

			forceRedraw = ETrue;
		}
		if (forceRedraw)
		{
			ForceRedraw();
			returnVal = EKeyWasConsumed;
		}
	}
    return(returnVal);
}

void CJourney2CMenu::ExecuteCommandId(TInt aCommandId)
{
    if (aCommandId != NO_OBJ)
    {
	    switch (aCommandId)
	    {
	    case ECmdContinue:
		    {
			    iOwningView.HandleCommandL(EJourney2CmdContinueGame);
			    break;
		    }
	    case ECmdStartgame:
	    case ECmdStartYes:
		    {
			    iOwningView.HandleCommandL(EJourney2CmdStartGame);
			    break;
		    }
	    case ECmdBack:
		    {
			    // User wanted to start a new game but took that back when he saw
			    // the warning that this would delete the saved game.
			    iMenu->HandleBack();
			    break;
		    }
	    case ECmdSoundOn:
		    {
			    SetSoundLevel(2, ETrue);
			    break;
		    }
	    case ECmdSoundOff:
		    {
			    SetSoundLevel(0, ETrue);
			    break;
		    }
	    case ECmdSoundLow:
		    {
			    SetSoundLevel(2, ETrue);
			    break;
		    }
	    case ECmdSoundHigh:
		    {
			    SetSoundLevel(1, ETrue);
			    break;
		    }
	    case ECmdNumbersOn:
		    {
			    SetMenuNumberDisplay(ETrue, ETrue);
			    break;
		    }
	    case ECmdNumbersOff:
		    {
			    SetMenuNumberDisplay(EFalse, ETrue);
			    break;
		    }
	    case ECmdScrollLine:
		    {
			    SetScrollType(ELine, ETrue);
			    break;
		    }
	    case ECmdScrollPage1:
		    {
			    SetScrollType(EPage1, ETrue);
			    break;
		    }
	    case ECmdScrollPage:
		    {
			    SetScrollType(EPage, ETrue);
			    break;
		    }
	    case ECmdLightOn:
		    {
			    SetBacklight(ETrue, ETrue);
			    break;
		    }
	    case ECmdLightOff:
		    {
			    SetBacklight(EFalse, ETrue);
			    break;
		    }
	    case ECmdHelpOverview:
		    {
			    iHelpTextBox->SetTextL(R_MISC_02);
			    iHelpActive = ETrue;
			    break;
		    }
	    case ECmdHelpHowto:
		    {
#ifdef __UIQ__
			    iHelpTextBox->SetTextL(R_MISC_11);
#else
			    iHelpTextBox->SetTextL(R_MISC_04);
#endif
			    iHelpActive = ETrue;
			    break;
		    }
	    case ECmdHelpLocation:
		    {
			    iHelpTextBox->SetTextL(R_MISC_06);
			    iHelpActive = ETrue;
			    break;
		    }
	    case ECmdHelpSettings:
		    {
			    iHelpTextBox->SetTextL(R_MISC_08);
			    iHelpActive = ETrue;
			    break;
		    }
	    case ECmdHelpAbout:
		    {
			    iHelpTextBox->SetTextL(R_HELP_ABOUT);
			    iHelpActive = ETrue;
			    break;
		    }
	    case ECmdRegInstructions:
		    {
			    iHelpTextBox->SetTextL(R_REG_01);
			    iHelpActive = ETrue;
			    break;
		    }
	    case ECmdRegViewReg:
		    {
			    TBuf<70> textResource;
			    CEikonEnv::Static()->ReadResource(textResource, R_REG_NO);
			    // Leave room for the separators
			    const TDesC& imei = iSharedData.iSecurityInterface->GetImeiString();
			    TBuf<20> tempImei(imei.Left(Min(imei.Length(), 17)));
			    _LIT(KImeiSep, "-");
			    if (tempImei.Length() >= 14)
			    {
				    tempImei.Insert(6, KImeiSep);
				    tempImei.Insert(9, KImeiSep);
				    tempImei.Insert(16, KImeiSep);
			    }
			    textResource.Append(tempImei);
			    iHelpTextBox->SetTextL(textResource);
			    iHelpActive = ETrue;
			    break;
		    }
	    case ECmdRegEnterAct:
		    {
			    TUint newActCode = 1;
			    TInt returnCode = AskNumberL(newActCode);
			    if (returnCode == EAknSoftkeyOk)
			    {
				    ActCodeCheck(newActCode);
			    }
			    break;
		    }
	    case ECmdQuitYes:
		    {
			    iOwningView.HandleCommandL(EJourney2CmdExit);
			    break;
		    }
	    }
    }

}

#ifdef __UIQ__
void CJourney2CMenu::HandlePointerEventL(const TPointerEvent& aPointerEvent)
{
    
	if ( aPointerEvent.iType==TPointerEvent::EButton1Down )
    {
        
	    if (iHelpActive)
	    {
            // Check if scrolling
            TBool insideText = iHelpTextBox->HandlePointerEvent(aPointerEvent.iPosition);
            // otherwise, close help
            if (!insideText)
		        iHelpActive = EFalse;
	    }
        else
        {
            //aPointerEvent.iPosition.iX
            TBool handledAction = EFalse;
            TInt commandId = iMenu->HandlePointerEvent(aPointerEvent.iPosition, handledAction);
            ExecuteCommandId(commandId);
        }
        ForceRedraw();
    }
}
#endif

//------------------------------------------------------------------------------
TInt CJourney2CMenu::AskNumberL(TUint& aNumber)
{
	
    TBuf<20> text;
    CAknTextQueryDialog* dlg = new (ELeave) CAknTextQueryDialog(text, CAknQueryDialog::ENoTone);
    TInt ret = dlg->ExecuteLD(R_TEXT_QUERY);

    if (ret == EAknSoftkeyOk)
    {
        TLex lex(text);
        lex.Val(aNumber);
    }

    return ret;
}

//------------------------------------------------------------------------------
void CJourney2CMenu::ActCodeCheck(TUint aActCode)
{
	// Check entered code
	if (iSharedData.iSecurityInterface->DoCheck1(aActCode))
	{
		// Code correct
		iRegistered = ETrue;
		iSharedData.iSettings.iActivationCode = aActCode;
		// Save changes
		TUint settingsSize = sizeof(iSharedData.iSettings);
		iSharedData.iCommInterface->WriteIniFile(uidSettings, &iSharedData.iSettings, settingsSize);
		// Hide registration menu
		iMenu->SetItemVisibility(ECmdRegister, EFalse);
		iMenu->CloseAllSubmenus();
		iMenu->SetSelectedItemNum(1);
		// Display reg successful box
		iMenu->OpenSubmenuWithId(EIdRegOk);
	}
	else
	{
		iMenu->CloseAllSubmenus();
		// Display reg fail box
		iMenu->OpenSubmenuWithId(EIdRegFail);

	}

}

// ---------------------------------------------------------
// CJourney2CMenu::HandleControlEventL(
//     CCoeControl* aControl,TCoeEvent aEventType)
// ---------------------------------------------------------
//
void CJourney2CMenu::HandleControlEventL(
    CCoeControl* /*aControl*/,TCoeEvent /*aEventType*/)
    {
    // TODO: Add your control event handler code here
    }

// End of File  
