/*
* ============================================================================
*  Name     : CJourney2CGame from Journey2CGame.cpp
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Version  : 1.00
*  Copyright: Schlabo Systems 2004
* ============================================================================
*/

// INCLUDE FILES
#include "Journey2CGame.h"


// If using EColor4K, these values have to be dividable / 17
#define MASK_RED			34
#define MASK_GREEN			17
#define MASK_BLUE			0

_LIT(KRoomPicsName, "story_%d.dat");

// ================= MEMBER FUNCTIONS =======================

CJourney2CGame::CJourney2CGame(CJourney2VGame& aOwningView, TJourney2SharedData& aSharedData)
:	iForeGround(EFalse),
	iLoadingStoryPic(EFalse),
    iOwningView(aOwningView),
	iSharedData(aSharedData)
{
}

// ---------------------------------------------------------
// CJourney2CGame::ConstructL(const TRect& aRect)
// EPOC two phased constructor
// ---------------------------------------------------------
//
void CJourney2CGame::ConstructL(const TRect& /*aRect*/)
    {
    CreateWindowL();
    // CEikonEnv::Static()->EikAppUi()->ApplicationRect();
    TRect screenRect = TRect(0,0,SCREEN_WIDTH, SCREEN_HEIGHT);
    TPoint screenMiddle(screenRect.Width() / 2, screenRect.Height() / 2);

	// Create the game engine which handles the game logic
    iEngine = CJourney2Engine::NewL(this, iSharedData);

	// Check activation code
	iEngine->iRegistered = iSharedData.iSecurityInterface->DoCheck2(iSharedData.iSettings.iActivationCode);
/*#if defined (__WINS__)
	iEngine->iRegistered = ETrue;
#endif*/
#if IS_CORPORATE_VER
	// Get name from database
	HBufC* textCache = iSharedData.iResourceInterface->AllocReadAnyResourceLC(R_MISC_09);
	if (textCache->Length() > 0)
		iEngine->iRegistered = ETrue;
	CleanupStack::PopAndDestroy(textCache);
#endif

	// Load interface graphics
	LoadArtL();

	// Load sound files
	LoadSoundsL();

	iBmpStoryLoadedId = -1;

    iLocationNameResId = NO_TEXT;
	iCurTextResourceId = NO_TEXT;
    
    // Create backbuffer-bitmap (fullscreen)
    iBackBufferBmp = new (ELeave) CFbsBitmap;
    User::LeaveIfError(iBackBufferBmp->Create(screenRect.Size(), EColor4K));
	iBackBufferBmpDrawingDevice = CFbsBitmapDevice::NewL( iBackBufferBmp );
	//create graphics context for the bitmap
	User::LeaveIfError( iBackBufferBmpDrawingDevice->CreateContext(iBackBufferBmpGc) );

	// Create ingame menu
	iMenu = CMenu::NewL(EIdGame, screenMiddle, iCenter, R_MENU_MAINTITLE, NO_TEXT, iSharedData, iBmpNumbers, iBmpNumbersM);
	iMenu->AddItemL(R_MENU_GAME_RESUME, ECmdResume, NO_OBJ, ETrue);
	iMenu->AddItemL(R_MENU_GAME_SAVE, ECmdSave, NO_OBJ, ETrue);
	iMenu->AddItemL(R_MENU_GAME_MAINMENU, ECmdMainMenu, NO_OBJ, ETrue);
	
	// Really quit submenu
    CMenu* quitSubMenu = CMenu::NewL(EIdQuit, screenMiddle, iCenter, NO_TEXT, R_MENU_QUIT_SUBTEXT, iSharedData, iBmpNumbers, iBmpNumbersM);
	iMenu->AddSubmenuL(quitSubMenu);
	quitSubMenu->AddItemL(R_MENU_YES, ECmdQuitYes, NO_OBJ, ETrue);
	quitSubMenu->AddItemL(R_MENU_NO, ECmdBack, NO_OBJ, ETrue);

	iMenu->AddItemL(R_MENU_GAME_QUITGAME, ECmdQuitgame, EIdQuit, ETrue);
	iIsMenuActive = EFalse;

	iTextBox = new (ELeave) CTextBox(KTextBoxUpperLeft, KTextBoxSize, iSharedData);
	iTextBox->ConstructL();
	iTextBox->SetScrollType(iSharedData.iSettings.iScrollType);

	// Set twice just to make sure the sounds get their value assigned
	iSoundManager->SetVolume(iSharedData.iSettings.iSoundLevel);
    
	// Set the window to fullscreen including the softkey-bar, not to the rectangle 
	// that the application gets with this function (which would not draw over the
	// softkey-bar).
    SetRect(screenRect);
    ActivateL();
}

// Destructor
CJourney2CGame::~CJourney2CGame()
{
	// Delete bitmaps
    DELETE_AND_NULLZ(iBackBufferBmpGc);
    DELETE_AND_NULLZ(iBackBufferBmpDrawingDevice);
    DELETE_AND_NULLZ(iBackBufferBmp);

	// User interface
    DELETE_AND_NULLZ(iMenu);
    DELETE_AND_NULLZ(iBmpInterface);
	iBmpIconsActivated.DeleteAll();
	iBmpIconsDeactivated.DeleteAll();
    DELETE_AND_NULLZ(iBmpSymbolOk);
	iBmpArrows.DeleteAll();
	
    DELETE_AND_NULLZ(iBmpNumbers);
    DELETE_AND_NULLZ(iBmpNumbersM);

	delete iBmpStory;
	delete iBmpStoryM;

	// Sound Manager
    DELETE_AND_NULLZ(iSoundManager);

    delete iEngine;
	delete iTextBox;
}

// ---------------------------------------------------------
// CJourney2CGame::SizeChanged()
// Called by framework when the view size is changed
// ---------------------------------------------------------
//
void CJourney2CGame::SizeChanged()
{
}

// ---------------------------------------------------------
// CJourney2CGame::CountComponentControls() const
// ---------------------------------------------------------
//
TInt CJourney2CGame::CountComponentControls() const
{
    return 0; // return nbr of controls inside this container
}

// ---------------------------------------------------------
// CJourney2CGame::ComponentControl(TInt aIndex) const
// ---------------------------------------------------------
//
CCoeControl* CJourney2CGame::ComponentControl(TInt /*aIndex*/) const
{
    return NULL;
}

// ---------------------------------------------------------
// CJourney2CGame::Draw(const TRect& aRect) const
// ---------------------------------------------------------
//
void CJourney2CGame::Draw(const TRect& aRect) const
{
    if (!iForeGround)
        return;

    TPoint bmpPos(0,0);
    TBuf<30> textResource;

    CWindowGc& gc = SystemGc();

	iBackBufferBmpGc->SetPenColor(KTextColor);
	iBackBufferBmpGc->SetPenStyle(CGraphicsContext::ESolidPen);
    iBackBufferBmpGc->SetBrushStyle(CGraphicsContext::ENullBrush);

    iBackBufferBmpGc->BitBlt(bmpPos, iBmpInterface);

	TSize iconSize = iBmpIconsActivated[0]->SizeInPixels();
    
	// Draw icons
	TInt numIconSelected = iEngine->iIcons->GetSelectedIcon();
	iBackBufferBmpGc->BitBlt(TPoint(ICON_X_OFFSET + iconSize.iWidth * numIconSelected, 0), iBmpIconsActivated[numIconSelected]);
		
	for (TInt i=0; i<NUM_ICONS; i++)
	{
		if (iEngine->iIcons->GetNumItems(i) == 0)
			iBackBufferBmpGc->BitBlt(TPoint(ICON_X_OFFSET + iconSize.iWidth * i, 0), iBmpIconsDeactivated[i]);
	}

    // Security check, only draw title text if one has already been displayed
    // and a resource number is known.
    if (iLocationNameResId != NO_TEXT)
    {
		TRAPD(titleError, DrawLocationNameL(iBackBufferBmpGc));
    }

	// Print main text
	iTextBox->Draw(iBackBufferBmpGc);

	// Draw location/story bitmap
    if (iCurStoryPicId != NO_PIC && iBmpStory)
	{
		// -1: fix to let game pic ids start at 1 while for the file they start at 0.
		// don't save the corrected value to keep this internal stuff internal and to not
		// influence the engine with problems that don't belong there.
		TInt aNumBmpInStrip = (iCurStoryPicId - 1) % NUM_OF_PICS_PER_FILE;
		// Copy the correct bitmap of the bmp-strip to the screen.
        iBackBufferBmpGc->BitBltMasked(STORYPIC_POS, iBmpStory, TRect(TPoint(aNumBmpInStrip * KStoryPicWidth, 0), TSize(KStoryPicWidth, KStoryPicHeight)), iBmpStoryM, EFalse);
	}

	// Scroll Arrows
    if (iTextBox->IsScrollUpPossible())
        iBackBufferBmpGc->BitBlt(ARROWUP_POS, iBmpArrows[0]);
    if (iTextBox->IsScrollDownPossible())
        iBackBufferBmpGc->BitBlt(ARROWDOWN_POS, iBmpArrows[1]);
	else if (iEngine->IsCutsceneActive() && !iIsMenuActive)
    {
		// No scrolling down is possible (reached end of text block)
		// and an active cutscene -> display continue text
        iBackBufferBmpGc->BitBlt(CONTINUE_POS, iBmpSymbolOk);

		// Print continue-text
        CEikonEnv::Static()->ReadResource(textResource, iEngine->iStory->iContinueTextRes);
        iBackBufferBmpGc->UseFont(iEikonEnv->DenseFont());
        iBackBufferBmpGc->DrawText(textResource, CONTINUETEXT_POS);
        iBackBufferBmpGc->DiscardFont();
    }

	// Softkey-labels
	DrawSoftkeyLabels(iBackBufferBmpGc);

	// Draw Item-list Popup
	// Loading the texts can leave, but this must not happen in a draw function.
	TRAPD(popupError, iEngine->iIcons->DrawPopUp(iBackBufferBmp, iBackBufferBmpGc, iSharedData.iSettings.iShowMenuNumbers));


	if (iIsMenuActive)
	{
		TRAPD(menuError, iMenu->Draw(iBackBufferBmp, iBackBufferBmpGc, iSharedData.iSettings.iShowMenuNumbers));
	}

    gc.BitBlt(aRect.iTl, iBackBufferBmp, aRect);
    //gc.BitBlt(TPoint(0,0), iBackBufferBmp);
}

//------------------------------------------------------------------------------
void CJourney2CGame::DrawLocationNameL(CFbsBitGc* aBmpGc) const
{
	// Print location name text
    //CEikonEnv::Static()->ReadResource(textResource, iLocationNameResId);
	HBufC* textRes = iSharedData.iResourceInterface->AllocReadAnyResourceLC(iLocationNameResId);

#ifdef __UIQ__
    aBmpGc->UseFont(iEikonEnv->TitleFont());    
#else
    aBmpGc->UseFont(iEikonEnv->AnnotationFont());  
#endif
    aBmpGc->DrawText(*textRes, TRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT), LOCATIONTEXT_Y_POS, CGraphicsContext::ECenter);

	CleanupStack::PopAndDestroy(textRes);
    aBmpGc->DiscardFont();
}

//------------------------------------------------------------------------------
void CJourney2CGame::UpdateTextL(TInt aTextResourceId, TBool aForceUpdate)
{
	if (aTextResourceId != NO_TEXT && aTextResourceId != STARTING_CUTSCENE)
	{
		if (aTextResourceId != iCurTextResourceId)
		{
			iTextBox->SetTextL(aTextResourceId);
			iCurTextResourceId = aTextResourceId;
		} else if (aForceUpdate)
		{
			iTextBox->ScrollToStart();
		}
	}
}

//------------------------------------------------------------------------------
void CJourney2CGame::SetLocationText(TInt aTextResourceId)
{
	// This function only updates the location text at the top of the screen.
    iLocationNameResId = aTextResourceId;
}

//------------------------------------------------------------------------------
TInt CJourney2CGame::GetLocationText()
{
	return iLocationNameResId;
}

//------------------------------------------------------------------------------
TBool CJourney2CGame::SetStoryPicL(const TInt aBmpId)
{
	if (aBmpId != iCurStoryPicId && aBmpId != NO_PIC && aBmpId != TAKE_FROM_PREV)
	{
		// We'll display a new picture
		// Check if we also have to load a new file
		if (!iBmpStory || !(aBmpId > iBmpStoryLoadedId && aBmpId <= (iBmpStoryLoadedId + NUM_OF_PICS_PER_FILE)))
		{
			// The picture with this ID is not part of the storypic-file we've currently cached.
			DELETE_AND_NULLZ(iBmpStory);
			DELETE_AND_NULLZ(iBmpStoryM);
			// If loading fails, make sure that it's tried again the next time.
			iCurStoryPicId = NO_PIC;

			// Integer division, comma values are not interesting for us.
			// -1: fix to let game pic ids start at 1 while for the file they start at 0.
			// don't save the corrected value to keep this internal stuff internal and to not
			// influence the engine with problems that don't belong there.
			const TInt loadFileNumber = (aBmpId - 1) / NUM_OF_PICS_PER_FILE;
			// Load the file. The image loader starts the active scheduler while waiting, so
			// key events and timers are still executed. They are ignored until it's finished.
			iLoadingStoryPic = ETrue;
			TRAPD(err, LoadStoryPicFileL(loadFileNumber));
			iLoadingStoryPic = EFalse;
			User::LeaveIfError(err);

			iBmpStoryLoadedId = loadFileNumber * NUM_OF_PICS_PER_FILE;

		}
		iCurStoryPicId = aBmpId;
		return ETrue;
	}
	else
	{
		return EFalse;
	}
}

//------------------------------------------------------------------------------
void CJourney2CGame::LoadStoryPicFileL(TInt aFileNumber)
{
	// Make the new filename
	TBuf<15> newStoryPicsFilename;
	newStoryPicsFilename.Format(KRoomPicsName, aFileNumber);
	// Load the file
	CFbsBitmap* newBmpStory = CPngLoader::LoadImageL(newStoryPicsFilename, EColor4K);
	CleanupStack::PushL(newBmpStory);

	// Transparent color: 34/17/0
	// Warning - This calculation only works for EColor4K-Pictures!!
	TUint16 maskColor = (MASK_RED / 17) << 8 | (MASK_GREEN / 17) << 4 | (MASK_BLUE / 17);
	CFbsBitmap* newBmpStoryM = NBitmapMethods::CreateMaskL(newBmpStory, ETrue, maskColor);
	CleanupStack::Pop();	// newBmpStory

	// Only use the picture together with its mask
	iBmpStory = newBmpStory;
	iBmpStoryM = newBmpStoryM;
}

//------------------------------------------------------------------------------
TBool CJourney2CGame::IsLoadingStoryPic() const
{
	return iLoadingStoryPic;
}

//------------------------------------------------------------------------------
void CJourney2CGame::LoadArtL()
{
	_LIT(KBmpInterface,			"game_bg.dat");
	iBmpInterface = CPngLoader::LoadImageL(KBmpInterface, EColor4K);

	// Import activated icons
	_LIT(KBmpIconsActivated,	"icons_activated.dat");
	CPngLoader::LoadAndSplitImageL(KBmpIconsActivated, iBmpIconsActivated.Begin(), NUM_ICONS, EColor4K);

	// Import deactivated icons
	_LIT(KBmpIconsDeactivated,	"icons_deactivated.dat");
	CPngLoader::LoadAndSplitImageL(KBmpIconsDeactivated, iBmpIconsDeactivated.Begin(), NUM_ICONS, EColor4K);
	
	// Menu-Numbers
	_LIT(KBmpNumbers, "numbers.dat");
	iBmpNumbers = CPngLoader::LoadImageL(KBmpNumbers, EColor4K);

	// Menu-Number Masks
	_LIT(KBmpNumbersM, "numbers_m.dat");
	iBmpNumbersM = CPngLoader::LoadImageL(KBmpNumbersM, EColor4K);
	
	// Arrows
	_LIT(KBmpArrows,			"arrows.dat");
	CPngLoader::LoadAndSplitImageL(KBmpArrows, iBmpArrows.Begin(), 2, EColor4K);

	// Symbol OK
	_LIT(KBmpSymbolOk,			"symbol_ok.dat");
	iBmpSymbolOk = CPngLoader::LoadImageL(KBmpSymbolOk, EColor4K);
	
	// Give the icon size to the engine
	TSize iconSize = iBmpIconsActivated[0]->SizeInPixels();
	iEngine->iIcons->InitializeL(iconSize, iBmpNumbers, iBmpNumbersM);
	
}

//------------------------------------------------------------------------------
void CJourney2CGame::LoadSoundsL()
{
	iSoundManager = new (ELeave) CSoundManager();
	// If sound is deactivated, it will not be loaded. Take care if in the future
	// it would be possible to change the sound setting from the ingame menu, the sounds
	// might have to be loaded afterwards!
	if (iSharedData.iSettings.iSoundLevel != VOLUME_OFF)
	{
		_LIT(KSndRoom1,			"area_1.dat");
		iSoundManager->LoadSoundFileL(KSndRoom1, EId_Room_Bureau);
		_LIT(KSndRoom2,			"area_2.dat");
		iSoundManager->LoadSoundFileL(KSndRoom2, EId_Room_Bar);
		_LIT(KSndRoom3,			"area_3.dat");
		iSoundManager->LoadSoundFileL(KSndRoom3, EId_Room_Firm);
		_LIT(KSndRoom4,			"area_4.dat");
		iSoundManager->LoadSoundFileL(KSndRoom4, EId_Room_Castle);
		_LIT(KSndRoom5,			"area_5.dat");
		iSoundManager->LoadSoundFileL(KSndRoom5, EId_Room_Cellar);
		_LIT(KSndRoom6,			"area_6.dat");
		iSoundManager->LoadSoundFileL(KSndRoom6, EId_Room_Wood);
	}
	iSoundManager->SetVolume(iSharedData.iSettings.iSoundLevel);
    
}

//------------------------------------------------------------------------------
void CJourney2CGame::ForceRedraw()
{
    Window().Invalidate();
}

//------------------------------------------------------------------------------
void CJourney2CGame::DrawSoftkeyLabels(CFbsBitGc* aBmpGc) const
{
	aBmpGc->SetPenColor(KTextDarkColor);
    TBuf<15> textResource;

#ifdef __UIQ__
    // For UIQ Draw only menu text
    if (!iIsMenuActive)
    {
        aBmpGc->UseFont(iEikonEnv->Font(TLogicalFont(TLogicalFont::EView, TLogicalFont::ENormal, TZoomFactor())));
		CEikonEnv::Static()->ReadResource(textResource, R_SK_MENU);
		aBmpGc->DrawText(textResource, TRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT), SCREEN_HEIGHT - 2, CGraphicsContext::ERight, 3);
    }
#else
    aBmpGc->UseFont(iEikonEnv->DenseFont()); 
	TInt leftLabelTextRes = NO_TEXT;
	TInt rightLabelTextRes = NO_TEXT;

	// Assign text resource IDs
	if (iIsMenuActive)
	{
		// User is in ingame menu
		leftLabelTextRes = R_SK_SELECT;
		rightLabelTextRes = R_SK_BACK;
		
		if (iMenu->iSubmenuActiveId == NO_OBJ)
		{
			// Main menu -> quit game
			rightLabelTextRes = R_SK_QUIT;
		}
	}
	else
	{
		// If a cutscene is active, don't draw softkey-labels, otherwise
		// it would be too much text.
		if (!iEngine->IsCutsceneActive())
		{
			// Draw text according to selected icon
			TInt curIcon = iEngine->iIcons->GetSelectedIcon();
			switch (curIcon)
			{
			case ICON_LOOK:
				leftLabelTextRes = R_SK_LOOK;
				break;
			case ICON_USE:
				leftLabelTextRes = R_SK_USE;
				break;
			case ICON_TAKE:
				leftLabelTextRes = R_SK_TAKE;
				break;
			case ICON_TALK:
				leftLabelTextRes = R_SK_TALK;
				break;
			case ICON_INV:
				leftLabelTextRes = R_SK_INVENTORY;
				break;
			}
			if (iEngine->iIcons->IsPopupActive())
				rightLabelTextRes = R_SK_BACK;
			else
				rightLabelTextRes = R_SK_MENU;
		}
	}

	// Draw the labels to the bitmap gc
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
    aBmpGc->DiscardFont();
}


//------------------------------------------------------------------------------
TKeyResponse CJourney2CGame::OfferKeyEventL(const TKeyEvent& aKeyEvent, TEventCode aType)
{
    if (iLoadingStoryPic)
        return EKeyWasConsumed;

    TKeyResponse returnVal = EKeyWasNotConsumed;
	if(aType == EEventKey)
	{
		if (aKeyEvent.iCode == '#')
		{
			if( aKeyEvent.iRepeats > 0 )
			{
				RAknKeyLock keyLock;
				if (keyLock.Connect () == KErrNone)
				{
					keyLock.EnableKeyLock() ;
					keyLock.Close() ;
				}
			}
		}
	}
    if(aType == EEventKeyDown)
    { 
        returnVal = EKeyWasConsumed;
		TBool forceRedraw = EFalse;
		TBool handleOk = EFalse;

		if (aKeyEvent.iScanCode > 47 && aKeyEvent.iScanCode < 58)
		{
			TInt numberPressed = aKeyEvent.iScanCode - 48;
			if (numberPressed == 0)
				numberPressed = 10;	// If user pressed 0, make it a 10.

			if (!iIsMenuActive)
			{
				handleOk = iEngine->iIcons->HandleNumberKey(numberPressed);
			}
			else
			{
				handleOk = iMenu->SetSelectedItemNum(numberPressed);
			}
			forceRedraw = ETrue;
		}
		else
		{
#ifdef __UIQ__
			switch ( aKeyEvent.iScanCode )
#else
            switch ( aKeyEvent.iScanCode )
#endif
			{
#ifdef __UIQ__
                case EQuartzKeyBack:
				case EStdKeyLeftArrow:
                case EStdQuartzKeyFourWayLeft:
                case EQuartzKeySwitchToPreviousControl:
#else
				case EStdKeyLeftArrow:
#endif
					{
						iEngine->iIcons->HandleJoystickMove(iLeft);
						forceRedraw = ETrue;
						break;
					}
#ifdef __UIQ__
                case EQuartzKeyMenu2:
                case EStdQuartzKeyFourWayRight:
                case EQuartzKeySwitchToNextControl:
				case EStdKeyRightArrow:
#else
				case EStdKeyRightArrow:
#endif
					{
						iEngine->iIcons->HandleJoystickMove(iRight);
						forceRedraw = ETrue;
						break;
					}
#ifdef __UIQ__
				case EStdKeyPageDown:
                case EStdQuartzKeyTwoWayDown:
                case EStdQuartzKeyFourWayDown:
				case EStdKeyDownArrow:
#else
				case EStdKeyDownArrow:
#endif
					{
						if (iEngine->iIcons->IsPopupActive())
							iEngine->iIcons->HandleJoystickMove(iDown);
						else if (iIsMenuActive)
							iMenu->HandleJoystickMove(iDown);
						else
							iTextBox->ScrollDown();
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
						if (iEngine->iIcons->IsPopupActive())
							iEngine->iIcons->HandleJoystickMove(iUp);
						else if (iIsMenuActive)
							iMenu->HandleJoystickMove(iUp);
						else
							iTextBox->ScrollUp();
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
						if (iEngine->iIcons->IsPopupActive())
						{
							//iEngine->iIcons->ClosePopUp();
							iEngine->iIcons->HandleBack();
						}
						else
						{
							if (!iIsMenuActive)
								iIsMenuActive = ETrue;
							else
							{
								TBool isInMainMenu = iMenu->HandleBack();
								if (isInMainMenu)
								{
									iMenu->SetMySelectedItemId(ECmdQuitgame);
									handleOk = ETrue;
								}
							}
						}
						forceRedraw = ETrue;
						break;
					}

				default:
					returnVal = EKeyWasNotConsumed;
					break;
			}
		}
		if (handleOk)
		{
			if (iIsMenuActive)
			{
				TInt commandId = iMenu->HandleOk();
				ExecuteCommandId(commandId);
			
			}
			else
			{
				iEngine->HandleJoystickPressL();
			}
			forceRedraw = ETrue;
		}

		if (forceRedraw)
			ForceRedraw();
    }

			/*_LIT(message,"IMEI: %d");
			TBuf<30> tempText;
			tempText.Format(message, iSharedData.iSecurityInterface->GetImeiString());*/
			//CEikonEnv::Static()->AlertWin(*(iSharedData.iSecurityInterface->GetImeiString()));

    return(returnVal);
}


#ifdef __UIQ__
//------------------------------------------------------------------------------
void CJourney2CGame::HandlePointerEventL(const TPointerEvent& aPointerEvent)
{
    if (iLoadingStoryPic)
        return;

	if ( aPointerEvent.iType==TPointerEvent::EButton1Down )
    {
        if (iIsMenuActive)
		{
            TBool handledAction = EFalse;
			TInt commandId = iMenu->HandlePointerEvent(aPointerEvent.iPosition, handledAction);
			ExecuteCommandId(commandId);
        }
        else
		{
            // Check if menu button was hit
            if (aPointerEvent.iPosition.iX > SCREEN_WIDTH - 40 &&
                aPointerEvent.iPosition.iY > SCREEN_HEIGHT - 18)
            {
                // MenuEvent
				if (!iIsMenuActive)
                {
                    if (iEngine->iIcons->IsPopupActive())
                    {
                        iEngine->iIcons->HandleBack();
                    }
					iIsMenuActive = ETrue;
                }
            }
            else
            {
                TBool handled = EFalse;
                // If a cutscene is active, only allow progressing when continue is visible
                if (!iEngine->IsCutsceneActive() || (iEngine->IsCutsceneActive() && !iTextBox->IsScrollDownPossible()))
                {
                    // Otherwise, send the event to the game engine
			        handled = iEngine->HandlePointerEventL(aPointerEvent.iPosition);
                }
                if (!handled)
                {
                    // Check if user wants to scroll
                    iTextBox->HandlePointerEvent(aPointerEvent.iPosition);
                }
            }
		}

        ForceRedraw();
    }
}
#endif


//------------------------------------------------------------------------------
void CJourney2CGame::ExecuteCommandId(TInt aCommandId)
{
    if (aCommandId != NO_OBJ)
	{
		switch (aCommandId)
		{
		case ECmdResume:
			{
				iIsMenuActive = EFalse;
				break;
			}
		case ECmdSave:
			{
				iEngine->SaveGameProgressL();
				iIsMenuActive = EFalse;
				break;
			}
		case ECmdMainMenu:
			{
				iOwningView.HandleCommandL(EJourney2CmdReturnToMenu);
				break;
			}
		case ECmdBack:
			{
				// User wanted to start a new game but took that back when he saw
				// the warning that this would delete the saved game.
				iMenu->HandleBack();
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
// End of File  
