/*
* ============================================================================
*  Name     : CJourney2Story from Journey2Story.cpp
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Version  : 1.00
*  Copyright: Schlabo Systems 2004
* ============================================================================
*/

#include "Journey2Story.h"


// Constructor
//------------------------------------------------------------------------------
CJourney2Story::CJourney2Story()
{
}

//------------------------------------------------------------------------------
void CJourney2Story::ConstructL()
{
    iNoNetTextRes = R_NONET;
    iContinueTextRes = R_CONTINUE;
}

// Destructor
//------------------------------------------------------------------------------
CJourney2Story::~CJourney2Story()
{
}

void CJourney2Story::CreateRoomsL(CAWorld& aWorld)
{
	
	// --- Rooms

	// Bureau
	CARoom* rBureau = new (ELeave) CARoom(EId_Room_Bureau, R_ROOM_NAME_01_00, ROOM_VISIBLE);
	CARoomState* sBureau00 = new (ELeave) CARoomState(R_ROOM_DESC_01_00, R_ROOM_ENTER_01_00, EBmp_Bureau_Start_01);
	rBureau->AddRoomStateL(sBureau00);
	CARoomState* sBureau01 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_01_01, TAKE_FROM_PREV);
	rBureau->AddRoomStateL(sBureau01);
	CARoomState* sBureau02 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_01_02, TAKE_FROM_PREV);
	rBureau->AddRoomStateL(sBureau02);
	CARoomState* sBureau03 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_01_03, TAKE_FROM_PREV);
	rBureau->AddRoomStateL(sBureau03);
	CARoomState* sBureau04 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_01_04, TAKE_FROM_PREV);
	rBureau->AddRoomStateL(sBureau04);
	CARoomState* sBureau05 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_01_05, TAKE_FROM_PREV);
	rBureau->AddRoomStateL(sBureau05);
	CARoomState* sBureau06 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_01_06, TAKE_FROM_PREV);
	rBureau->AddRoomStateL(sBureau06);
	CARoomState* sBureau07 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_01_07, TAKE_FROM_PREV);
	rBureau->AddRoomStateL(sBureau07);
	CARoomState* sBureau08 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_01_08, TAKE_FROM_PREV);
	rBureau->AddRoomStateL(sBureau08);
	CARoomState* sBureau09 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_MISC_10, TAKE_FROM_PREV);
	rBureau->AddRoomStateL(sBureau09);
	CARoomState* sBureau10 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_01_10, TAKE_FROM_PREV);
	rBureau->AddRoomStateL(sBureau10);
	CARoomState* sBureau11 = new (ELeave) CARoomState(R_ROOM_DESC_01_11, R_ROOM_ENTER_01_11, EBmp_InBureau_59);
	rBureau->AddRoomStateL(sBureau11);
	aWorld.AddRoomL(rBureau);

	// Bar
	CARoom* rBar = new (ELeave) CARoom(EId_Room_Bar, R_ROOM_NAME_02_00, ROOM_INVISIBLE);
	CARoomState* sBar00 = new (ELeave) CARoomState(R_ROOM_DESC_02_00, R_ROOM_ENTER_02_00, EBmp_Bar_Overview_05);
	rBar->AddRoomStateL(sBar00);
	CARoomState* sBar01 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_02_01, TAKE_FROM_PREV);
	rBar->AddRoomStateL(sBar01);
	CARoomState* sBar02 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_02_02, TAKE_FROM_PREV);
	rBar->AddRoomStateL(sBar02);
	CARoomState* sBar03 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_02_03, TAKE_FROM_PREV);
	rBar->AddRoomStateL(sBar03);
	CARoomState* sBar04 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_02_04, TAKE_FROM_PREV);
	sBar04->AddEnterActionL(TargetRoom, EId_Room_Bureau, iChangeState, 6);
	rBar->AddRoomStateL(sBar04);
	CARoomState* sBar05 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_02_05, TAKE_FROM_PREV);
	rBar->AddRoomStateL(sBar05);
	CARoomState* sBar06 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_02_06, TAKE_FROM_PREV);
	rBar->AddRoomStateL(sBar06);
	CARoomState* sBar07 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_MISC_10, TAKE_FROM_PREV);
	rBar->AddRoomStateL(sBar07);
	CARoomState* sBar08 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_02_08, TAKE_FROM_PREV);
	rBar->AddRoomStateL(sBar08);
	CARoomState* sBar09 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_02_09, TAKE_FROM_PREV);
	rBar->AddRoomStateL(sBar09);
	CARoomState* sBar10 = new (ELeave) CARoomState(R_ROOM_DESC_02_10, R_ROOM_ENTER_02_10, EBmp_BarPolice_55);
	rBar->AddRoomStateL(sBar10);
	CARoomState* sBar11 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_02_11, TAKE_FROM_PREV);
	rBar->AddRoomStateL(sBar11);
	aWorld.AddRoomL(rBar);

	// Firm
	CARoom* rFirm = new (ELeave) CARoom(EId_Room_Firm, R_ROOM_NAME_03_00, ROOM_INVISIBLE);
	CARoomState* sFirm00 = new (ELeave) CARoomState(R_ROOM_DESC_03_00, R_ROOM_ENTER_03_00, EBmp_BioTech_14);
	sFirm00->AddEnterActionL(TargetObj, EId_Obj_Madame, iChangeState, 2);
	rFirm->AddRoomStateL(sFirm00);
	CARoomState* sFirm01 = new (ELeave) CARoomState(R_ROOM_DESC_03_01, R_ROOM_ENTER_03_01, EBmp_Corridor_15);
	rFirm->AddRoomStateL(sFirm01);
	CARoomState* sFirm02 = new (ELeave) CARoomState(R_ROOM_DESC_03_02, R_ROOM_DESC_03_02, EBmp_Toilet_16);
	rFirm->AddRoomStateL(sFirm02);
	CARoomState* sFirm03 = new (ELeave) CARoomState(R_ROOM_DESC_03_03, R_ROOM_DESC_03_03, EBmp_BroomCloset_17);
	rFirm->AddRoomStateL(sFirm03);
	CARoomState* sFirm04 = new (ELeave) CARoomState(R_ROOM_DESC_03_04, R_ROOM_ENTER_03_04, EBmp_OfficeDark_18);
	rFirm->AddRoomStateL(sFirm04);
	CARoomState* sFirm05 = new (ELeave) CARoomState(R_ROOM_DESC_03_05, R_ROOM_DESC_03_05, EBmp_OfficeTorch_20);
	rFirm->AddRoomStateL(sFirm05);
	CARoomState* sFirm06 = new (ELeave) CARoomState(R_ROOM_DESC_03_00, R_ROOM_ENTER_03_06, EBmp_BioTech_14);
	rFirm->AddRoomStateL(sFirm06);
	CARoomState* sFirm07 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_MISC_10, TAKE_FROM_PREV);
	rFirm->AddRoomStateL(sFirm07);
	CARoomState* sFirm08 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_03_08, TAKE_FROM_PREV);
	rFirm->AddRoomStateL(sFirm08);
	CARoomState* sFirm09 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_03_09, TAKE_FROM_PREV);
	rFirm->AddRoomStateL(sFirm09);
	CARoomState* sFirm10 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_03_10, TAKE_FROM_PREV);
	rFirm->AddRoomStateL(sFirm10);
	CARoomState* sFirm11 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_03_11, TAKE_FROM_PREV);
	rFirm->AddRoomStateL(sFirm11);
	aWorld.AddRoomL(rFirm);

	// Castle
	CARoom* rCastle = new (ELeave) CARoom(EId_Room_Castle, R_ROOM_NAME_04_00, ROOM_INVISIBLE);
	CARoomState* sCastle00 = new (ELeave) CARoomState(R_ROOM_DESC_04_00, R_ROOM_ENTER_04_00, EBmp_CastleAway_28);
	rCastle->AddRoomStateL(sCastle00);
	CARoomState* sCastle01 = new (ELeave) CARoomState(R_ROOM_DESC_04_01, R_ROOM_ENTER_04_01, EBmp_CastleEntrance_35);
	rCastle->AddRoomStateL(sCastle01);
	CARoomState* sCastle02 = new (ELeave) CARoomState(TAKE_FROM_PREV, TAKE_FROM_PREV, EBmp_CastleEntranceOpen_41);
	rCastle->AddRoomStateL(sCastle02);
	CARoomState* sCastle03 = new (ELeave) CARoomState(R_ROOM_DESC_04_03, R_ROOM_ENTER_04_03, EBmp_CastleEntranceOpen_41);
	rCastle->AddRoomStateL(sCastle03);
	CARoomState* sCastle04 = new (ELeave) CARoomState(R_ROOM_DESC_04_04, R_ROOM_DESC_04_04, EBmp_CastleAway_28);
	rCastle->AddRoomStateL(sCastle04);
	CARoomState* sCastle05 = new (ELeave) CARoomState(R_ROOM_DESC_04_05, R_ROOM_DESC_04_05, TAKE_FROM_PREV);
	rCastle->AddRoomStateL(sCastle05);
	CARoomState* sCastle06 = new (ELeave) CARoomState(R_ROOM_DESC_04_06, R_ROOM_ENTER_04_06, EBmp_CastleOpen_27);
	rCastle->AddRoomStateL(sCastle06);
	CARoomState* sCastle07 = new (ELeave) CARoomState(R_MISC_10, R_MISC_10, EBmp_CastleAway_28);
	rCastle->AddRoomStateL(sCastle07);
	CARoomState* sCastle08 = new (ELeave) CARoomState(R_ROOM_DESC_04_08, R_ROOM_ENTER_04_08, EBmp_CastleAway_28);
	rCastle->AddRoomStateL(sCastle08);
	CARoomState* sCastle09 = new (ELeave) CARoomState(R_ROOM_DESC_04_09, R_ROOM_ENTER_04_09, EBmp_CastleAway_28);
	rCastle->AddRoomStateL(sCastle09);
	aWorld.AddRoomL(rCastle);

	// Cellar
	CARoom* rCellar = new (ELeave) CARoom(EId_Room_Cellar, R_ROOM_NAME_05_00, ROOM_INVISIBLE);
	CARoomState* sCellar00 = new (ELeave) CARoomState(R_ROOM_DESC_05_00, R_ROOM_ENTER_05_00, EBmp_Corridor_37);
	rCellar->AddRoomStateL(sCellar00);
	CARoomState* sCellar01 = new (ELeave) CARoomState(R_ROOM_DESC_05_01, R_ROOM_DESC_05_01, EBmp_Kitchen_39);
	rCellar->AddRoomStateL(sCellar01);
	CARoomState* sCellar02 = new (ELeave) CARoomState(R_ROOM_DESC_05_02, R_ROOM_DESC_05_02, EBmp_DiningRoom_43);
	rCellar->AddRoomStateL(sCellar02);
	CARoomState* sCellar03 = new (ELeave) CARoomState(R_ROOM_DESC_05_03, R_ROOM_DESC_05_03, EBmp_BehindCastle_44);
	rCellar->AddRoomStateL(sCellar03);
	CARoomState* sCellar04 = new (ELeave) CARoomState(R_ROOM_ENTER_05_04, R_ROOM_ENTER_05_04, EBmp_BehindCastle_44);
	rCellar->AddRoomStateL(sCellar04);
	CARoomState* sCellar05 = new (ELeave) CARoomState(R_ROOM_ENTER_05_05, R_ROOM_DESC_05_05, EBmp_Ritualroom_50);
	sCellar05->AddEnterActionL(TargetRoom, EId_Room_Castle, iChangeState, 7);
	sCellar05->AddEnterActionL(TargetObj, EId_Obj_BrawnyMan, iChangeVisibility, OBJ_INVISIBLE);
	sCellar05->AddEnterActionL(TargetObj, EId_Obj_MadameE, iChangeVisibility, OBJ_INVISIBLE);
	rCellar->AddRoomStateL(sCellar05);
	CARoomState* sCellar06 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_05_06, TAKE_FROM_PREV);
	rCellar->AddRoomStateL(sCellar06);
	aWorld.AddRoomL(rCellar);

	// Woods
	CARoom* rWoods = new (ELeave) CARoom(EId_Room_Wood, R_ROOM_NAME_06_00, ROOM_INVISIBLE);
	CARoomState* sWoods00 = new (ELeave) CARoomState(R_ROOM_DESC_06_00, R_ROOM_ENTER_06_00, EBmp_Woods_45);
	rWoods->AddRoomStateL(sWoods00);
	CARoomState* sWoods01 = new (ELeave) CARoomState(R_ROOM_DESC_06_01, R_ROOM_ENTER_06_01, EBmp_Cave_46);
	rWoods->AddRoomStateL(sWoods01);
	CARoomState* sWoods02 = new (ELeave) CARoomState(R_ROOM_DESC_06_02, R_ROOM_ENTER_06_02, TAKE_FROM_PREV);
	rWoods->AddRoomStateL(sWoods02);
	CARoomState* sWoods03 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_06_03, TAKE_FROM_PREV);
	rWoods->AddRoomStateL(sWoods03);
	CARoomState* sWoods04 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_MISC_10, TAKE_FROM_PREV);
	rWoods->AddRoomStateL(sWoods04);
	CARoomState* sWoods05 = new (ELeave) CARoomState(R_ROOM_DESC_06_05, R_ROOM_ENTER_06_05, TAKE_FROM_PREV);
	rWoods->AddRoomStateL(sWoods05);
	CARoomState* sWoods06 = new (ELeave) CARoomState(TAKE_FROM_PREV, R_ROOM_ENTER_06_06, TAKE_FROM_PREV);
	rWoods->AddRoomStateL(sWoods06);
	aWorld.AddRoomL(rWoods);
}

//------------------------------------------------------------------------------
void CJourney2Story::CreateCutscenesL(CAWorld& aWorld)
{
	// --- Cutscenes
	aWorld.AddCutsceneL(EId_Cut_U_Newspaper, R_CUT_01_00, EBmp_Table_02);
	aWorld.AddCutsceneElementL(R_CUT_01_01, EBmp_Newspaper_03);
	aWorld.AddCutsceneElementL(R_CUT_01_02, EBmp_Newspaper_Woman_04);

	aWorld.AddCutsceneL(EId_Cut_U_Answermachine, R_CUT_02_00, EBmp_Telephone_10);
	aWorld.AddCutsceneElementL(R_CUT_02_01, EBmp_Watch_11);
	aWorld.AddCutsceneElementL(R_CUT_02_02, TAKE_FROM_PREV);
	
	aWorld.AddCutsceneL(EId_Cut_T_Barmaid, R_CUT_03_00, EBmp_Barmaid_12);
	aWorld.AddCutsceneElementL(R_CUT_03_01, TAKE_FROM_PREV);
	aWorld.AddCutsceneElementL(R_CUT_03_02, TAKE_FROM_PREV);
	aWorld.AddCutsceneElementL(R_CUT_03_03, EBmp_Key_13);
	
	aWorld.AddCutsceneL(EId_Cut_T_Madame1, R_CUT_04_00, EBmp_Madame_06);
	aWorld.AddCutsceneElementL(R_CUT_04_01, TAKE_FROM_PREV);
	aWorld.AddCutsceneElementL(R_CUT_04_02, EBmp_Madame_Sister_Photo_07);
	aWorld.AddCutsceneElementL(R_CUT_04_03, EBmp_Madame_Biotech_08);
	aWorld.AddCutsceneElementL(R_CUT_04_04, EBmp_Detective_Madame_09);
	aWorld.AddCutsceneElementL(R_CUT_04_05, EBmp_Madame_06);
	
	aWorld.AddCutsceneL(EId_Cut_U_Telephone, R_CUT_05_00, EBmp_CallingNumber_21);
	aWorld.AddCutsceneElementL(R_CUT_05_01, EBmp_MadameThought_22);
	
	aWorld.AddCutsceneL(EId_Cut_T_SophiesGone, R_CUT_06_00, EBmp_Barmaid_12);
	aWorld.AddCutsceneElementL(R_CUT_06_01, EBmp_EmptyTable_23);
	aWorld.AddCutsceneElementL(R_CUT_06_02, TAKE_FROM_PREV);
	aWorld.AddCutsceneElementL(R_CUT_06_03, EBmp_CarOutside_24);
	aWorld.AddCutsceneElementL(R_CUT_06_04, EBmp_Barmaid_12);
	
	aWorld.AddCutsceneL(EId_Cut_L_FindCarNumber, R_CUT_07_00, EBmp_EmptyTable_23);
	aWorld.AddCutsceneElementL(R_CUT_07_01, EBmp_BeerMat_25);
	
	aWorld.AddCutsceneL(EId_Cut_U_CallPolice, R_CUT_08_00, EBmp_Telephone_10);
	aWorld.AddCutsceneElementL(R_CUT_08_01, EBmp_Policeman_26);
	aWorld.AddCutsceneElementL(R_CUT_08_02, EBmp_CastleAway_28);
	aWorld.AddCutsceneElementL(R_CUT_08_03, EBmp_Bureau_Start_01);

	aWorld.AddCutsceneL(EId_Cut_L_SurveillanceCamera, R_CUT_09_00, EBmp_Monitor_29);
	aWorld.AddCutsceneElementL(R_CUT_09_01, EBmp_MonitorSohpie_30);
	
	aWorld.AddCutsceneL(EId_Cut_U_WaterDamage, R_CUT_10_00, EBmp_Faucet_31);
	aWorld.AddCutsceneElementL(R_CUT_10_01, EBmp_Explosion_32);
	
	aWorld.AddCutsceneL(EId_Cut_L_Pipe1, R_CUT_11_00, EBmp_Pipe_33);

	aWorld.AddCutsceneL(EId_Cut_U_Pipe2, R_CUT_12_00, EBmp_BrokenPipe_34);
	
	aWorld.AddCutsceneL(EId_Cut_U_RunToCastle, R_CUT_13_00, EBmp_CastleOpen_27);
	aWorld.AddCutsceneElementL(R_CUT_13_01, EBmp_CastleEntrance_35);
	
	aWorld.AddCutsceneL(EId_Cut_L_CastleEntrance, R_CUT_14_00, EBmp_CastleEntrance_35);
	aWorld.AddCutsceneElementL(R_CUT_14_01, EBmp_CastleEntranceOpen_41);
	
	aWorld.AddCutsceneL(EId_Cut_UW_ThrowLockPick, R_CUT_15_00, EBmp_CastleEntrance_35);
	aWorld.AddCutsceneElementL(R_CUT_15_01, EBmp_IntoPond_36);
	
	aWorld.AddCutsceneL(EId_Cut_U_GetInCastle, R_CUT_16_00, EBmp_CastleEntranceOpen_41);
	aWorld.AddCutsceneElementL(R_CUT_16_01, TAKE_FROM_PREV);
	
	aWorld.AddCutsceneL(EId_Cut_U_EnterKitchen, R_CUT_17_00, EBmp_Corridor_37);
	aWorld.AddCutsceneElementL(R_CUT_17_01, EBmp_Light_38);
	aWorld.AddCutsceneElementL(R_CUT_17_02, TAKE_FROM_PREV);
	aWorld.AddCutsceneElementL(R_CUT_17_03, EBmp_Kitchen_39);
	
	aWorld.AddCutsceneL(EId_Cut_U_WakeMadame, R_CUT_18_00, EBmp_SophieTable_40);
	aWorld.AddCutsceneElementL(R_CUT_18_01, TAKE_FROM_PREV);
	aWorld.AddCutsceneElementL(R_CUT_18_02, TAKE_FROM_PREV);
	aWorld.AddCutsceneElementL(R_CUT_18_03, TAKE_FROM_PREV);
	
	aWorld.AddCutsceneL(EId_Cut_UW_ToDinnerRoom, R_CUT_19_00, EBmp_LiftUp_42);
	aWorld.AddCutsceneElementL(R_CUT_19_01, TAKE_FROM_PREV);
	aWorld.AddCutsceneElementL(R_CUT_19_02, EBmp_DiningRoom_43);

	aWorld.AddCutsceneL(EId_Cut_U_OutOfWindow, R_CUT_20_00, EBmp_BehindCastle_44);
	aWorld.AddCutsceneElementL(R_CUT_20_01, TAKE_FROM_PREV);
	
	aWorld.AddCutsceneL(EId_Cut_T_MadameInWood, R_CUT_21_00, EBmp_WoodSophieYou_47);
	aWorld.AddCutsceneElementL(R_CUT_21_01, EBmp_Kiss_48);
	aWorld.AddCutsceneElementL(R_CUT_21_02, EBmp_WoodSophieYou_47);
	aWorld.AddCutsceneElementL(R_CUT_21_03, TAKE_FROM_PREV);
	
	aWorld.AddCutsceneL(EId_Cut_U_TrapInWood, R_CUT_22_00, EBmp_CavePeople_49);
	aWorld.AddCutsceneElementL(R_CUT_22_01, TAKE_FROM_PREV);
	
	aWorld.AddCutsceneL(EId_Cut_UW_SubduingPursuers, R_CUT_23_00, EBmp_CavePeople_49);
	aWorld.AddCutsceneElementL(R_CUT_23_01, EBmp_Cave_46);
	
	aWorld.AddCutsceneL(EId_Cut_T_RitualPreparation, R_CUT_24_00, EBmp_BrawnyMan_51);
	aWorld.AddCutsceneElementL(R_CUT_24_01, TAKE_FROM_PREV);
	
	aWorld.AddCutsceneL(EId_Cut_UW_PendantInBowl, R_CUT_25_00, EBmp_Pendant_52);
	aWorld.AddCutsceneElementL(R_CUT_25_01, EBmp_Demon_53);
	aWorld.AddCutsceneElementL(R_CUT_25_02, EBmp_DemonDrink_54);
	aWorld.AddCutsceneElementL(R_CUT_25_03, TAKE_FROM_PREV);

	aWorld.AddCutsceneL(EId_Cut_T_Mark, R_CUT_26_00, EBmp_MarkBarmaid_56);
	aWorld.AddCutsceneElementL(R_CUT_26_01, EBmp_Family_57);
	aWorld.AddCutsceneElementL(R_CUT_26_02, TAKE_FROM_PREV);
	aWorld.AddCutsceneElementL(R_CUT_26_03, EBmp_SophieYou_58);
	aWorld.AddCutsceneElementL(R_CUT_26_04, TAKE_FROM_PREV);

	aWorld.AddCutsceneL(EId_Cut_T_Gameover, R_CUT_27_00, EBmp_InBureau_59);
	aWorld.AddCutsceneElementL(R_CUT_27_01, TAKE_FROM_PREV);
	aWorld.AddCutsceneElementL(R_CUT_27_02, EBmp_TheEnd_60);
	aWorld.AddCutsceneElementL(R_CUT_27_03, TAKE_FROM_PREV);

}

//------------------------------------------------------------------------------
void CJourney2Story::CreateObjectsL(CAWorld& aWorld)
{
	CARoom* rBureau = aWorld.GetRoom(EId_Room_Bureau);
	CARoom* rBar = aWorld.GetRoom(EId_Room_Bar);
	CARoom* rFirm = aWorld.GetRoom(EId_Room_Firm);
	CARoom* rCastle = aWorld.GetRoom(EId_Room_Castle);
	CARoom* rCellar = aWorld.GetRoom(EId_Room_Cellar);
	CARoom* rWoods = aWorld.GetRoom(EId_Room_Wood);

	// --- Objects
	// 01: Telephone
	CAObj* oTelephone = new (ELeave) CAObj(Useable, EId_Obj_Telephone, R_OBJ_NAME_01_00, OBJ_VISIBLE);
	CAObjUseableState* sTelephone00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_01_00, R_OBJ_USE_01_00);
	oTelephone->AddObjectStateL(sTelephone00);
	// Take care: also do changes in this state for office telephone (obj 27) state. Sharing states is not possible (double deletion)
	CAObjUseableState* sTelephone01 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, STARTING_CUTSCENE);
	sTelephone01->AddUseActionL(TargetRoom, EId_Room_Firm, iChangeState, 6);
	sTelephone01->AddUseActionL(TargetRoom, EId_Room_Firm, iChangeNameResId, R_ROOM_NAME_03_00);
	sTelephone01->AddUseActionL(TargetRoom, EId_Room_Bar, iChangeState, 4);
	sTelephone01->AddUseActionL(TargetRoom, EId_Room_Bureau, iChangeState, 5);
	sTelephone01->AddUseActionL(TargetObj, EId_Obj_Madame, iChangeVisibility, OBJ_INVISIBLE);
	sTelephone01->AddUseActionL(TargetObj, EId_Obj_Barmaid, iChangeState, 2);
	sTelephone01->AddUseActionL(TargetObj, EId_Obj_LeatherChair, iChangeVisibility, OBJ_INVISIBLE);
	sTelephone01->AddUseActionL(TargetObj, EId_Obj_RemoteControl, iChangeVisibility, OBJ_INVISIBLE);
	sTelephone01->AddUseActionL(TargetObj, EId_Obj_Desk, iChangeVisibility, OBJ_INVISIBLE);
	sTelephone01->AddUseActionL(TargetObj, EId_Obj_OfficeTelephone, iChangeVisibility, OBJ_INVISIBLE);
	sTelephone01->AddUseActionL(TargetObj, EId_Obj_OfficeDrawer, iChangeVisibility, OBJ_INVISIBLE);
	sTelephone01->AddUseActionL(TargetObj, EId_Obj_OpenedPicture, iChangeVisibility, OBJ_INVISIBLE);
	sTelephone01->AddUseActionL(TargetObj, EId_Obj_Money, iChangeVisibility, OBJ_INVISIBLE);
	sTelephone01->AddUseActionL(TargetObj, EId_Obj_Companylabel, iChangeVisibility, OBJ_VISIBLE);
	sTelephone01->AddUseActionL(TargetObj, EId_Obj_Door, iChangeVisibility, OBJ_VISIBLE);
	sTelephone01->AddUseActionL(TargetObj, EId_Obj_Door, iChangeState, 1);
	sTelephone01->AddUseActionL(TargetObj, EId_Obj_Table, iChangeState, 1);
	sTelephone01->AddUseActionL(TargetObj, EId_Obj_Inv_Torch, iChangeState, 0);
	sTelephone01->AddUseActionL(TargetObj, EId_Obj_Telephone, iChangeState, 2);
	sTelephone01->AddUseActionL(TargetCutscene, EId_Cut_U_Telephone, iStartCutscene, 0);
	oTelephone->AddObjectStateL(sTelephone01);
	CAObjUseableState* sTelephone02 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, R_OBJ_USE_01_02);
	oTelephone->AddObjectStateL(sTelephone02);
	CAObjUseableState* sTelephone03 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, STARTING_CUTSCENE);
	sTelephone03->AddUseActionL(TargetObj, EId_Obj_Telephone, iChangeState, 4);
	sTelephone03->AddUseActionL(TargetObj, EId_Obj_Barmaid, iChangeState, 4);
	sTelephone03->AddUseActionL(TargetObj, EId_Obj_Inv_BeerMat, iChangeVisibility, OBJ_INVISIBLE);
	sTelephone03->AddUseActionL(TargetRoom, EId_Room_Bar, iChangeState, 6);
	sTelephone03->AddUseActionL(TargetRoom, EId_Room_Bureau, iChangeState, 8);
	sTelephone03->AddUseActionL(TargetRoom, EId_Room_Castle, iChangeVisibility, ROOM_VISIBLE);
	sTelephone03->AddUseActionL(TargetCutscene, EId_Cut_U_CallPolice, iStartCutscene, 0);
	oTelephone->AddObjectStateL(sTelephone03);
	CAObjUseableState* sTelephone04 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, R_OBJ_USE_01_04);
	oTelephone->AddObjectStateL(sTelephone04);
	CAObjUseableState* sTelephone05 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, R_OBJ_USE_01_05);
	oTelephone->AddObjectStateL(sTelephone05);
	rBureau->AddObjectL(oTelephone);

	// 02: Newspaper
	CAObj* oNewspaper = new (ELeave) CAObj(NonInteractive, EId_Obj_Newspaper, R_OBJ_NAME_02_00, OBJ_VISIBLE);
	CAObjState* sNewspaper00 = new (ELeave) CAObjState(STARTING_CUTSCENE);
	sNewspaper00->AddLookActionL(TargetObj, EId_Obj_Newspaper, iChangeState, 1);
	sNewspaper00->AddLookActionL(TargetCutscene, EId_Cut_U_Newspaper, iStartCutscene, 0);
	oNewspaper->AddObjectStateL(sNewspaper00);
	CAObjState* sNewspaper01 = new (ELeave) CAObjState(R_OBJ_LOOK_02_01);
	oNewspaper->AddObjectStateL(sNewspaper01);
	rBureau->AddObjectL(oNewspaper);

	// 03: Answer Machine
	CAObj* oAnswerPhone = new (ELeave) CAObj(Useable, EId_Obj_Answerphone, R_OBJ_NAME_03_00, OBJ_VISIBLE);
	CAObjUseableState* sAnswerPhone00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_03_00, NO_TEXT);
	sAnswerPhone00->AddLookActionL(TargetObj, EId_Obj_Answerphone, iChangeState, 1);
	oAnswerPhone->AddObjectStateL(sAnswerPhone00);
	CAObjUseableState* sAnswerPhone01 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, STARTING_CUTSCENE);
	sAnswerPhone01->AddUseActionL(TargetRoom, EId_Room_Bureau, iChangeState, 1);
	sAnswerPhone01->AddUseActionL(TargetRoom, EId_Room_Bar, iChangeVisibility, ROOM_VISIBLE);
	sAnswerPhone01->AddUseActionL(TargetObj, EId_Obj_Answerphone, iChangeState, 2);
	sAnswerPhone01->AddUseActionL(TargetObj, EId_Obj_Pendant, iChangeState, 1);
	sAnswerPhone01->AddUseActionL(TargetCutscene, EId_Cut_U_Answermachine, iStartCutscene, 0);
	oAnswerPhone->AddObjectStateL(sAnswerPhone01);
	CAObjUseableState* sAnswerPhone02 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_03_02, NO_TEXT);
	oAnswerPhone->AddObjectStateL(sAnswerPhone02);
	CAObjUseableState* sAnswerPhone03 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_03_03, R_OBJ_USE_03_03);
	sAnswerPhone03->AddUseActionL(TargetObj, EId_Obj_Answerphone, iChangeState, 2);
	oAnswerPhone->AddObjectStateL(sAnswerPhone03);
	rBureau->AddObjectL(oAnswerPhone);

	// 04: Torch
	CAObj* oTorch = new (ELeave) CAObj(Takeable, EId_Obj_Torch, R_OBJ_NAME_04_00, OBJ_INVISIBLE);
	CAObjTakeableState* sTorch00 = new (ELeave) CAObjTakeableState(R_OBJ_LOOK_04_00, R_OBJ_TAKE_04_00, EId_Obj_Inv_Torch, NO_TEXT);
	oTorch->AddObjectStateL(sTorch00);
	rBureau->AddObjectL(oTorch);

	// 05: Revolver
	CAObj* oRevolver = new (ELeave) CAObj(Takeable, EId_Obj_Revolver, R_OBJ_NAME_05_00, OBJ_INVISIBLE);
	CAObjTakeableState* sRevolver00 = new (ELeave) CAObjTakeableState(R_OBJ_LOOK_05_00, R_OBJ_TAKE_05_00, EId_Obj_Inv_Revolver, NO_TEXT);
	oRevolver->AddObjectStateL(sRevolver00);
	rBureau->AddObjectL(oRevolver);

	// 06: Lock Pick
	CAObj* oLockPick = new (ELeave) CAObj(Takeable, EId_Obj_LockPick, R_OBJ_NAME_06_00, OBJ_INVISIBLE);
	CAObjTakeableState* sLockPick00 = new (ELeave) CAObjTakeableState(R_OBJ_LOOK_06_00, R_OBJ_TAKE_06_00, EId_Obj_Inv_LockPick, NO_TEXT);
	sLockPick00->AddTakeActionL(TargetRoom, EId_Room_Firm, iChangeVisibility, ROOM_VISIBLE);
	sLockPick00->AddTakeActionL(TargetRoom, EId_Room_Bar, iChangeState, 2);
	sLockPick00->AddTakeActionL(TargetRoom, EId_Room_Bureau, iChangeState, 3);
	oLockPick->AddObjectStateL(sLockPick00);
	rBureau->AddObjectL(oLockPick);

	// 07: Cross Pendant
	CAObj* oPendant = new (ELeave) CAObj(Takeable, EId_Obj_Pendant, R_OBJ_NAME_07_00, OBJ_VISIBLE);
	CAObjTakeableState* sPendant00 = new (ELeave) CAObjTakeableState(R_OBJ_LOOK_07_00, R_OBJ_TAKE_07_00, NO_OBJ, NO_TEXT);
	oPendant->AddObjectStateL(sPendant00);
	CAObjTakeableState* sPendant01 = new (ELeave) CAObjTakeableState(TAKE_FROM_PREV, R_OBJ_TAKE_07_01, EId_Obj_Inv_Pendant, NO_TEXT);
	oPendant->AddObjectStateL(sPendant01);
	rBureau->AddObjectL(oPendant);

	// 08: Barmaid
	CAObj* oBarmaid = new (ELeave) CAObj(Person, EId_Obj_Barmaid, R_OBJ_NAME_08_00, OBJ_VISIBLE);
	CAObjPersonState* sBarmaid00 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_08_00, STARTING_CUTSCENE);
	sBarmaid00->AddTalkActionL(TargetObj, EId_Obj_Key, iChangeVisibility, OBJ_VISIBLE);
	sBarmaid00->AddTalkActionL(TargetObj, EId_Obj_Barmaid, iChangeState, 1);
	sBarmaid00->AddTalkActionL(TargetCutscene, EId_Cut_T_Barmaid, iStartCutscene, 0);
	oBarmaid->AddObjectStateL(sBarmaid00);
	CAObjPersonState* sBarmaid01 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, R_OBJ_TALK_08_01);
	oBarmaid->AddObjectStateL(sBarmaid01);
	CAObjPersonState* sBarmaid02 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, STARTING_CUTSCENE);
	sBarmaid02->AddTalkActionL(TargetObj, EId_Obj_Barmaid, iChangeState, 3);
	sBarmaid02->AddTalkActionL(TargetCutscene, EId_Cut_T_SophiesGone, iStartCutscene, 0);
	oBarmaid->AddObjectStateL(sBarmaid02);
	CAObjPersonState* sBarmaid03 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, R_OBJ_TALK_08_03);
	oBarmaid->AddObjectStateL(sBarmaid03);
	CAObjPersonState* sBarmaid04 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, R_OBJ_TALK_08_04);
	oBarmaid->AddObjectStateL(sBarmaid04);
	CAObjPersonState* sBarmaid05 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, R_OBJ_TALK_08_05);
	oBarmaid->AddObjectStateL(sBarmaid05);
	CAObjPersonState* sBarmaid06 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, R_OBJ_TALK_08_06);
	oBarmaid->AddObjectStateL(sBarmaid06);
	CAObjPersonState* sBarmaid07 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, R_OBJ_TALK_08_07);
	oBarmaid->AddObjectStateL(sBarmaid07);
	rBar->AddObjectL(oBarmaid);

	// 09: Madame
	CAObj* oMadame = new (ELeave) CAObj(Person, EId_Obj_Madame, R_OBJ_NAME_09_00, OBJ_VISIBLE);
	CAObjPersonState* sMadame00 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_09_00, STARTING_CUTSCENE);
	sMadame00->AddTalkActionL(TargetRoom, EId_Room_Bureau, iChangeState, 2);
	sMadame00->AddTalkActionL(TargetRoom, EId_Room_Bar, iChangeState, 1);
	sMadame00->AddTalkActionL(TargetObj, EId_Obj_Madame, iChangeState, 1);
	sMadame00->AddTalkActionL(TargetObj, EId_Obj_Answerphone, iChangeState, 3);
	sMadame00->AddTalkActionL(TargetObj, EId_Obj_Inv_Pendant, iChangeState, 1);
	sMadame00->AddTalkActionL(TargetCutscene, EId_Cut_T_Madame1, iStartCutscene, 0);
	oMadame->AddObjectStateL(sMadame00);
	CAObjPersonState* sMadame01 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_09_01, R_OBJ_TALK_09_01);
	oMadame->AddObjectStateL(sMadame01);
	CAObjPersonState* sMadame02 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, R_OBJ_TALK_09_02);
	oMadame->AddObjectStateL(sMadame02);
	CAObjPersonState* sMadame03 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, R_OBJ_TALK_09_03);
	oMadame->AddObjectStateL(sMadame03);
	CAObjPersonState* sMadame04 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_09_04, R_OBJ_TALK_09_04);
	oMadame->AddObjectStateL(sMadame04);
	CAObjPersonState* sMadame05 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, R_OBJ_TALK_09_05);
	oMadame->AddObjectStateL(sMadame05);
	rBar->AddObjectL(oMadame);

	// 10: Table
	CAObj* oTable = new (ELeave) CAObj(NonInteractive, EId_Obj_Table, R_OBJ_NAME_10_00, OBJ_VISIBLE);
	CAObjState* sTable00 = new (ELeave) CAObjState(R_OBJ_LOOK_10_00);
	oTable->AddObjectStateL(sTable00);
	CAObjState* sTable01 = new (ELeave) CAObjState(STARTING_CUTSCENE);
	sTable01->AddLookActionL(TargetObj, EId_Obj_Table, iChangeState, 2);
	sTable01->AddLookActionL(TargetObj, EId_Obj_BeerMat, iChangeVisibility, OBJ_VISIBLE);
	sTable01->AddLookActionL(TargetCutscene, EId_Cut_L_FindCarNumber, iStartCutscene, 0);
	oTable->AddObjectStateL(sTable01);
	CAObjState* sTable02 = new (ELeave) CAObjState(R_OBJ_LOOK_10_02);
	oTable->AddObjectStateL(sTable02);
	rBar->AddObjectL(oTable);


	// 11: Locked drawer
	CAObj* oDrawer = new (ELeave) CAObj(Useable, EId_Obj_Drawer, R_OBJ_NAME_11_00, OBJ_VISIBLE);
	CAObjUseableState* sDrawer00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_11_00, R_OBJ_USE_11_00);
	oDrawer->AddObjectStateL(sDrawer00);
	CAObjUseableState* sDrawer01 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, R_OBJ_USE_11_01);
	oDrawer->AddObjectStateL(sDrawer01);
	rBureau->AddObjectL(oDrawer);

	// 12: Small Key
	CAObj* oKey = new (ELeave) CAObj(Takeable, EId_Obj_Key, R_OBJ_NAME_12_00, OBJ_INVISIBLE);
	CAObjTakeableState* sKey00 = new (ELeave) CAObjTakeableState(R_OBJ_LOOK_12_00, R_OBJ_TAKE_12_00, EId_Obj_Inv_Key, NO_TEXT);
	sKey00->AddTakeActionL(TargetObj, EId_Obj_Drawer, iChangeState, 1);
	oKey->AddObjectStateL(sKey00);
	rBar->AddObjectL(oKey);

	// 13: Company label
	CAObj* oCompanylabel = new (ELeave) CAObj(NonInteractive, EId_Obj_Companylabel, R_OBJ_NAME_13_00, OBJ_VISIBLE);
	CAObjState* sCompanylabel00 = new (ELeave) CAObjState(R_OBJ_LOOK_13_00);
	oCompanylabel->AddObjectStateL(sCompanylabel00);
	rFirm->AddObjectL(oCompanylabel);

	// 14: Door
	CAObj* oDoor = new (ELeave) CAObj(Useable, EId_Obj_Door, R_OBJ_NAME_14_00, OBJ_VISIBLE);
	CAObjUseableState* sDoor00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_14_00, R_OBJ_USE_14_00);
	oDoor->AddObjectStateL(sDoor00);
	CAObjUseableState* sDoor01 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, R_OBJ_USE_14_01);
	oDoor->AddObjectStateL(sDoor01);
	rFirm->AddObjectL(oDoor);

	// 15: End of corridor
	CAObj* oCorridorEnd = new (ELeave) CAObj(NonInteractive, EId_Obj_CorridorEnd, R_OBJ_NAME_15_00, OBJ_INVISIBLE);
	CAObjState* sCorridorEnd00 = new (ELeave) CAObjState(R_OBJ_LOOK_15_00);
	oCorridorEnd->AddObjectStateL(sCorridorEnd00);
	rFirm->AddObjectL(oCorridorEnd);

	// 16: First door
	CAObj* oCorridorDoor1 = new (ELeave) CAObj(Useable, EId_Obj_CorridorDoor1, R_OBJ_NAME_16_00, OBJ_INVISIBLE);
	CAObjUseableState* sCorridorDoor1_00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_16_00, R_OBJ_USE_16_00);
	oCorridorDoor1->AddObjectStateL(sCorridorDoor1_00);
	rFirm->AddObjectL(oCorridorDoor1);
	
	// 17: Second door
	CAObj* oCorridorDoor2 = new (ELeave) CAObj(Useable, EId_Obj_CorridorDoor2, R_OBJ_NAME_17_00, OBJ_INVISIBLE);
	CAObjUseableState* sCorridorDoor2_00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_17_00, R_OBJ_USE_17_00);
	sCorridorDoor2_00->AddUseActionL(TargetObj, EId_Obj_CorridorEnd, iChangeVisibility, OBJ_INVISIBLE);
	sCorridorDoor2_00->AddUseActionL(TargetObj, EId_Obj_CorridorDoor1, iChangeVisibility, OBJ_INVISIBLE);
	sCorridorDoor2_00->AddUseActionL(TargetObj, EId_Obj_CorridorDoor2, iChangeVisibility, OBJ_INVISIBLE);
	sCorridorDoor2_00->AddUseActionL(TargetObj, EId_Obj_CorridorDoor3, iChangeVisibility, OBJ_INVISIBLE);
	sCorridorDoor2_00->AddUseActionL(TargetRoom, EId_Room_Firm, iChangeState, 3);
	sCorridorDoor2_00->AddUseActionL(TargetRoom, EId_Room_Firm, iChangeNameResId, R_ROOM_NAME_03_03);
	sCorridorDoor2_00->AddUseActionL(TargetObj, EId_Obj_Airduct, iChangeVisibility, OBJ_VISIBLE);
	sCorridorDoor2_00->AddUseActionL(TargetObj, EId_Obj_Shelf, iChangeVisibility, OBJ_VISIBLE);
	sCorridorDoor2_00->AddUseActionL(TargetObj, EId_Obj_RoomDoor, iChangeVisibility, OBJ_VISIBLE);
	oCorridorDoor2->AddObjectStateL(sCorridorDoor2_00);
	rFirm->AddObjectL(oCorridorDoor2);
	
	// 18: Third door
	CAObj* oCorridorDoor3 = new (ELeave) CAObj(Useable, EId_Obj_CorridorDoor3, R_OBJ_NAME_18_00, OBJ_INVISIBLE);
	CAObjUseableState* sCorridorDoor3_00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_18_00, R_OBJ_USE_18_00);
	sCorridorDoor3_00->AddUseActionL(TargetObj, EId_Obj_CorridorEnd, iChangeVisibility, OBJ_INVISIBLE);
	sCorridorDoor3_00->AddUseActionL(TargetObj, EId_Obj_CorridorDoor1, iChangeVisibility, OBJ_INVISIBLE);
	sCorridorDoor3_00->AddUseActionL(TargetObj, EId_Obj_CorridorDoor2, iChangeVisibility, OBJ_INVISIBLE);
	sCorridorDoor3_00->AddUseActionL(TargetObj, EId_Obj_CorridorDoor3, iChangeVisibility, OBJ_INVISIBLE);
	sCorridorDoor3_00->AddUseActionL(TargetRoom, EId_Room_Firm, iChangeState, 2);
	sCorridorDoor3_00->AddUseActionL(TargetRoom, EId_Room_Firm, iChangeNameResId, R_ROOM_NAME_03_02);
	sCorridorDoor3_00->AddUseActionL(TargetObj, EId_Obj_Airduct, iChangeVisibility, OBJ_VISIBLE);
	sCorridorDoor3_00->AddUseActionL(TargetObj, EId_Obj_Toilet, iChangeVisibility, OBJ_VISIBLE);
	sCorridorDoor3_00->AddUseActionL(TargetObj, EId_Obj_RoomDoor, iChangeVisibility, OBJ_VISIBLE);
	oCorridorDoor3->AddObjectStateL(sCorridorDoor3_00);
	rFirm->AddObjectL(oCorridorDoor3);

	// 19: Air duct
	CAObj* oAirduct = new (ELeave) CAObj(Useable, EId_Obj_Airduct, R_OBJ_NAME_19_00, OBJ_INVISIBLE);
	CAObjUseableState* sAirduct00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_19_00, R_OBJ_USE_19_00);
	sAirduct00->AddLookActionL(TargetObj, EId_Obj_Screws, iChangeVisibility, OBJ_VISIBLE);
	sAirduct00->AddUseActionL(TargetObj, EId_Obj_Airduct, iChangeState, 1);
	oAirduct->AddObjectStateL(sAirduct00);
	CAObjUseableState* sAirduct01 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_19_01, R_OBJ_USE_19_00);
	sAirduct01->AddLookActionL(TargetObj, EId_Obj_Screws, iChangeVisibility, OBJ_VISIBLE);
	oAirduct->AddObjectStateL(sAirduct01);
	CAObjUseableState* sAirduct02 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_19_02, R_OBJ_USE_19_02);
	sAirduct02->AddUseActionL(TargetObj, EId_Obj_Airduct, iChangeVisibility, OBJ_INVISIBLE);
	sAirduct02->AddUseActionL(TargetObj, EId_Obj_Screws, iChangeVisibility, OBJ_INVISIBLE);
	sAirduct02->AddUseActionL(TargetObj, EId_Obj_Toilet, iChangeVisibility, OBJ_INVISIBLE);
	sAirduct02->AddUseActionL(TargetObj, EId_Obj_Shelf, iChangeVisibility, OBJ_INVISIBLE);
	sAirduct02->AddUseActionL(TargetObj, EId_Obj_RoomDoor, iChangeVisibility, OBJ_INVISIBLE);
	sAirduct02->AddUseActionL(TargetRoom, EId_Room_Firm, iChangeState, 4);
	sAirduct02->AddUseActionL(TargetRoom, EId_Room_Firm, iChangeNameResId, R_ROOM_NAME_03_04);
	sAirduct02->AddUseActionL(TargetObj, EId_Obj_LeatherChair, iChangeVisibility, OBJ_VISIBLE);
	sAirduct02->AddUseActionL(TargetObj, EId_Obj_Desk, iChangeVisibility, OBJ_VISIBLE);
	sAirduct02->AddUseActionL(TargetObj, EId_Obj_Inv_Torch, iChangeState, 1);
	oAirduct->AddObjectStateL(sAirduct02);
	rFirm->AddObjectL(oAirduct);

	// 20: Screws
	CAObj* oScrews = new (ELeave) CAObj(Useable, EId_Obj_Screws, R_OBJ_NAME_20_00, OBJ_INVISIBLE);
	CAObjUseableState* sScrews00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_20_00, R_OBJ_USE_20_00);
	oScrews->AddObjectStateL(sScrews00);
	rFirm->AddObjectL(oScrews);

	// 21: Toilet
	CAObj* oToilet = new (ELeave) CAObj(Useable, EId_Obj_Toilet, R_OBJ_NAME_21_00, OBJ_INVISIBLE);
	CAObjUseableState* sToilet00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_21_00, R_OBJ_USE_21_00);
	sToilet00->AddLookActionL(TargetObj, EId_Obj_TestTube, iChangeVisibility, OBJ_VISIBLE);
	oToilet->AddObjectStateL(sToilet00);
	CAObjUseableState* sToilet01 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_21_01, TAKE_FROM_PREV);
	oToilet->AddObjectStateL(sToilet01);
	rFirm->AddObjectL(oToilet);

	// 22: Shelf
	CAObj* oShelf = new (ELeave) CAObj(NonInteractive, EId_Obj_Shelf, R_OBJ_NAME_22_00, OBJ_INVISIBLE);
	CAObjState* sShelf00 = new (ELeave) CAObjState(R_OBJ_LOOK_22_00);
	sShelf00->AddLookActionL(TargetObj, EId_Obj_TestTube, iChangeVisibility, OBJ_VISIBLE);
	oShelf->AddObjectStateL(sShelf00);
	CAObjState* sShelf01 = new (ELeave) CAObjState(R_OBJ_LOOK_22_01);
	oShelf->AddObjectStateL(sShelf01);
	rFirm->AddObjectL(oShelf);

	// 23: Test tube
	CAObj* oTestTube = new (ELeave) CAObj(Takeable, EId_Obj_TestTube, R_OBJ_NAME_23_00, OBJ_INVISIBLE);
	CAObjTakeableState* sTestTube00 = new (ELeave) CAObjTakeableState(R_OBJ_LOOK_23_00, R_OBJ_TAKE_23_00, EId_Obj_Inv_TestTube, NO_TEXT);
	sTestTube00->AddTakeActionL(TargetObj, EId_Obj_Toilet, iChangeState, 1);
	sTestTube00->AddTakeActionL(TargetObj, EId_Obj_Shelf, iChangeState, 1);
	oTestTube->AddObjectStateL(sTestTube00);
	rFirm->AddObjectL(oTestTube);

	// 24: Door
	CAObj* oRoomDoor = new (ELeave) CAObj(Useable, EId_Obj_RoomDoor, R_OBJ_NAME_24_00, OBJ_INVISIBLE);
	CAObjUseableState* sRoomDoor00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_24_00, R_OBJ_USE_24_00);
	oRoomDoor->AddObjectStateL(sRoomDoor00);
	rFirm->AddObjectL(oRoomDoor);

	// 25: Leather chair
	CAObj* oLeatherChair = new (ELeave) CAObj(NonInteractive, EId_Obj_LeatherChair, R_OBJ_NAME_25_00, OBJ_INVISIBLE);
	CAObjState* sLeatherChair00 = new (ELeave) CAObjState(R_OBJ_LOOK_25_00);
	oLeatherChair->AddObjectStateL(sLeatherChair00);
	rFirm->AddObjectL(oLeatherChair);

	// 26: Desk
	CAObj* oDesk = new (ELeave) CAObj(NonInteractive, EId_Obj_Desk, R_OBJ_NAME_26_00, OBJ_INVISIBLE);
	CAObjState* sDesk00 = new (ELeave) CAObjState(R_OBJ_LOOK_26_00);
	oDesk->AddObjectStateL(sDesk00);
	CAObjState* sDesk01 = new (ELeave) CAObjState(R_OBJ_LOOK_26_01);
	sDesk01->AddLookActionL(TargetObj, EId_Obj_OfficeTelephone, iChangeVisibility, OBJ_VISIBLE);
	sDesk01->AddLookActionL(TargetObj, EId_Obj_OfficeDrawer, iChangeVisibility, OBJ_VISIBLE);
	oDesk->AddObjectStateL(sDesk01);
	rFirm->AddObjectL(oDesk);

	// 27: Office Telephone
	CAObj* oOfficeTelephone = new (ELeave) CAObj(Useable, EId_Obj_OfficeTelephone, R_OBJ_NAME_27_00, OBJ_INVISIBLE);
	CAObjUseableState* sOfficeTelephone00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_27_00, R_OBJ_USE_27_00);
	oOfficeTelephone->AddObjectStateL(sOfficeTelephone00);
	// Take care: also do changes in this state for telephone (obj 1) state. Sharing states is not possible (double deletion)
	CAObjUseableState* sOfficeTelephone01 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, STARTING_CUTSCENE);
	sOfficeTelephone01->AddUseActionL(TargetRoom, EId_Room_Firm, iChangeState, 6);
	sOfficeTelephone01->AddUseActionL(TargetRoom, EId_Room_Firm, iChangeNameResId, R_ROOM_NAME_03_00);
	sOfficeTelephone01->AddUseActionL(TargetRoom, EId_Room_Bar, iChangeState, 4);
	sOfficeTelephone01->AddUseActionL(TargetRoom, EId_Room_Bureau, iChangeState, 5);
	sOfficeTelephone01->AddUseActionL(TargetObj, EId_Obj_Madame, iChangeVisibility, OBJ_INVISIBLE);
	sOfficeTelephone01->AddUseActionL(TargetObj, EId_Obj_Barmaid, iChangeState, 2);
	sOfficeTelephone01->AddUseActionL(TargetObj, EId_Obj_RemoteControl, iChangeVisibility, OBJ_INVISIBLE);
	sOfficeTelephone01->AddUseActionL(TargetObj, EId_Obj_LeatherChair, iChangeVisibility, OBJ_INVISIBLE);
	sOfficeTelephone01->AddUseActionL(TargetObj, EId_Obj_Desk, iChangeVisibility, OBJ_INVISIBLE);
	sOfficeTelephone01->AddUseActionL(TargetObj, EId_Obj_OfficeTelephone, iChangeVisibility, OBJ_INVISIBLE);
	sOfficeTelephone01->AddUseActionL(TargetObj, EId_Obj_OfficeDrawer, iChangeVisibility, OBJ_INVISIBLE);
	sOfficeTelephone01->AddUseActionL(TargetObj, EId_Obj_OpenedPicture, iChangeVisibility, OBJ_INVISIBLE);
	sOfficeTelephone01->AddUseActionL(TargetObj, EId_Obj_Money, iChangeVisibility, OBJ_INVISIBLE);
	sOfficeTelephone01->AddUseActionL(TargetObj, EId_Obj_Companylabel, iChangeVisibility, OBJ_VISIBLE);
	sOfficeTelephone01->AddUseActionL(TargetObj, EId_Obj_Door, iChangeVisibility, OBJ_VISIBLE);
	sOfficeTelephone01->AddUseActionL(TargetObj, EId_Obj_Door, iChangeState, 1);
	sOfficeTelephone01->AddUseActionL(TargetObj, EId_Obj_Table, iChangeState, 1);
	sOfficeTelephone01->AddUseActionL(TargetObj, EId_Obj_Inv_Torch, iChangeState, 0);
	sOfficeTelephone01->AddUseActionL(TargetObj, EId_Obj_Telephone, iChangeState, 2);
	sOfficeTelephone01->AddUseActionL(TargetCutscene, EId_Cut_U_Telephone, iStartCutscene, 0);
	oOfficeTelephone->AddObjectStateL(sOfficeTelephone01);
	rFirm->AddObjectL(oOfficeTelephone);

	// 28: Office Drawer
	CAObj* oOfficeDrawer = new (ELeave) CAObj(Useable, EId_Obj_OfficeDrawer, R_OBJ_NAME_28_00, OBJ_INVISIBLE);
	CAObjUseableState* sOfficeDrawer00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_28_00, R_OBJ_USE_28_00);
	sOfficeDrawer00->AddUseActionL(TargetObj, EId_Obj_OfficeDrawer, iChangeState, 1);
	oOfficeDrawer->AddObjectStateL(sOfficeDrawer00);
	CAObjUseableState* sOfficeDrawer01 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_28_01, NO_TEXT);
	sOfficeDrawer01->AddLookActionL(TargetObj, EId_Obj_RemoteControl, iChangeVisibility, OBJ_VISIBLE);
	oOfficeDrawer->AddObjectStateL(sOfficeDrawer01);
	CAObjUseableState* sOfficeDrawer02 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_28_02, NO_TEXT);
	oOfficeDrawer->AddObjectStateL(sOfficeDrawer02);
	rFirm->AddObjectL(oOfficeDrawer);

	// 29: Remote control
	CAObj* oRemoteControl = new (ELeave) CAObj(Takeable, EId_Obj_RemoteControl, R_OBJ_NAME_29_00, OBJ_INVISIBLE);
	CAObjTakeableState* sRemoteControl00 = new (ELeave) CAObjTakeableState(R_OBJ_LOOK_29_00, R_OBJ_TAKE_29_00, EId_Obj_Inv_RemoteControl, NO_TEXT);
	sRemoteControl00->AddTakeActionL(TargetObj, EId_Obj_OfficeDrawer, iChangeState, 2);
	oRemoteControl->AddObjectStateL(sRemoteControl00);
	CAObjTakeableState* sRemoteControl01 = new (ELeave) CAObjTakeableState(TAKE_FROM_PREV, R_OBJ_TAKE_29_01, NO_OBJ, NO_TEXT);
	oRemoteControl->AddObjectStateL(sRemoteControl01);
	rFirm->AddObjectL(oRemoteControl);

	// 30: Picture
	CAObj* oPicture = new (ELeave) CAObj(NonInteractive, EId_Obj_Picture, R_OBJ_NAME_30_00, OBJ_INVISIBLE);
	CAObjState* sPicture00 = new (ELeave) CAObjState(R_OBJ_LOOK_30_00);
	oPicture->AddObjectStateL(sPicture00);
	rFirm->AddObjectL(oPicture);

	// 31: Opened picture
	CAObj* oOpenedPicture = new (ELeave) CAObj(NonInteractive, EId_Obj_OpenedPicture, R_OBJ_NAME_31_00, OBJ_INVISIBLE);
	CAObjState* sOpenedPicture00 = new (ELeave) CAObjState(R_OBJ_LOOK_31_00);
	sOpenedPicture00->AddLookActionL(TargetObj, EId_Obj_Money, iChangeVisibility, OBJ_VISIBLE);
	oOpenedPicture->AddObjectStateL(sOpenedPicture00);
	rFirm->AddObjectL(oOpenedPicture);

	// 32: Packets of money
	CAObj* oMoney = new (ELeave) CAObj(Takeable, EId_Obj_Money, R_OBJ_NAME_32_00, OBJ_INVISIBLE);
	CAObjTakeableState* sMoney00 = new (ELeave) CAObjTakeableState(R_OBJ_LOOK_32_00, R_OBJ_TAKE_32_00, NO_OBJ, NO_TEXT);
	sMoney00->AddLookActionL(TargetObj, EId_Obj_Telephone, iChangeState, 1);
	sMoney00->AddLookActionL(TargetObj, EId_Obj_OfficeTelephone, iChangeState, 1);
	sMoney00->AddLookActionL(TargetObj, EId_Obj_Madame, iChangeState, 2);
	sMoney00->AddLookActionL(TargetRoom, EId_Room_Bar, iChangeState, 3);
	sMoney00->AddLookActionL(TargetRoom, EId_Room_Bureau, iChangeState, 4);
	oMoney->AddObjectStateL(sMoney00);
	rFirm->AddObjectL(oMoney);

	// 33: Beer mat
	CAObj* oBeerMat = new (ELeave) CAObj(Takeable, EId_Obj_BeerMat, R_OBJ_NAME_33_00, OBJ_INVISIBLE);
	CAObjTakeableState* sBeerMat00 = new (ELeave) CAObjTakeableState(R_OBJ_LOOK_33_00, R_OBJ_TAKE_33_00, EId_Obj_Inv_BeerMat, NO_TEXT);
	sBeerMat00->AddTakeActionL(TargetObj, EId_Obj_Telephone, iChangeState, 3);
	sBeerMat00->AddTakeActionL(TargetRoom, EId_Room_Bar, iChangeState, 5);
	sBeerMat00->AddTakeActionL(TargetRoom, EId_Room_Bureau, iChangeState, 7);
	oBeerMat->AddObjectStateL(sBeerMat00);
	rBar->AddObjectL(oBeerMat);

	// 34: Guard house
	CAObj* oGuardHouse = new (ELeave) CAObj(NonInteractive, EId_Obj_GuardHouse, R_OBJ_NAME_34_00, OBJ_VISIBLE);
	CAObjState* sGuardHouse00 = new (ELeave) CAObjState(R_OBJ_LOOK_34_00);
	sGuardHouse00->AddLookActionL(TargetObj, EId_Obj_SteelDoor, iChangeVisibility, OBJ_VISIBLE);
	sGuardHouse00->AddLookActionL(TargetObj, EId_Obj_GuardHouse, iChangeState, 1);
	oGuardHouse->AddObjectStateL(sGuardHouse00);
	CAObjState* sGuardHouse01 = new (ELeave) CAObjState(R_OBJ_LOOK_34_00);
	oGuardHouse->AddObjectStateL(sGuardHouse01);
	rCastle->AddObjectL(oGuardHouse);

	// 35: Steel door
	CAObj* oSteelDoor = new (ELeave) CAObj(Useable, EId_Obj_SteelDoor, R_OBJ_NAME_35_00, OBJ_INVISIBLE);
	CAObjUseableState* sSteelDoor00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_35_00, R_OBJ_USE_35_00);
	sSteelDoor00->AddLookActionL(TargetObj, EId_Obj_SmallWindow, iChangeVisibility, OBJ_VISIBLE);
	oSteelDoor->AddObjectStateL(sSteelDoor00);
	CAObjUseableState* sSteelDoor01 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, R_OBJ_USE_35_01);
	sSteelDoor01->AddUseActionL(TargetObj, EId_Obj_SteelDoor, iChangeVisibility, OBJ_INVISIBLE);
	sSteelDoor01->AddUseActionL(TargetObj, EId_Obj_SmallWindow, iChangeVisibility, OBJ_INVISIBLE);
	sSteelDoor01->AddUseActionL(TargetObj, EId_Obj_DoorControl, iChangeVisibility, OBJ_VISIBLE);
	sSteelDoor01->AddUseActionL(TargetObj, EId_Obj_Monitor, iChangeVisibility, OBJ_VISIBLE);
	sSteelDoor01->AddUseActionL(TargetObj, EId_Obj_MonitorSwitch, iChangeVisibility, OBJ_VISIBLE);
	sSteelDoor01->AddUseActionL(TargetObj, EId_Obj_AlarmButton, iChangeVisibility, OBJ_VISIBLE);
	sSteelDoor01->AddUseActionL(TargetObj, EId_Obj_GateSwitch, iChangeVisibility, OBJ_VISIBLE);
	oSteelDoor->AddObjectStateL(sSteelDoor01);
	rCastle->AddObjectL(oSteelDoor);

	// 36: Small window
	CAObj* oSmallWindow = new (ELeave) CAObj(Useable, EId_Obj_SmallWindow, R_OBJ_NAME_36_00, OBJ_INVISIBLE);
	CAObjUseableState* sSmallWindow00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_36_00, R_OBJ_USE_36_00);
	sSmallWindow00->AddLookActionL(TargetObj, EId_Obj_DoorControl, iChangeVisibility, OBJ_VISIBLE);
	sSmallWindow00->AddLookActionL(TargetObj, EId_Obj_Monitor, iChangeVisibility, OBJ_VISIBLE);
	oSmallWindow->AddObjectStateL(sSmallWindow00);
	CAObjUseableState* sSmallWindow01 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_36_01, R_OBJ_USE_36_01);
	oSmallWindow->AddObjectStateL(sSmallWindow01);
	rCastle->AddObjectL(oSmallWindow);

	// 37: Electric door control
	CAObj* oDoorControl = new (ELeave) CAObj(Useable, EId_Obj_DoorControl, R_OBJ_NAME_37_00, OBJ_INVISIBLE);
	CAObjUseableState* sDoorControl00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_37_00, R_OBJ_USE_37_00);
	oDoorControl->AddObjectStateL(sDoorControl00);
	CAObjUseableState* sDoorControl01 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_37_01, R_OBJ_USE_37_01);
	oDoorControl->AddObjectStateL(sDoorControl01);
	rCastle->AddObjectL(oDoorControl);

	// 38: Monitor
	CAObj* oMonitor = new (ELeave) CAObj(NonInteractive, EId_Obj_Monitor, R_OBJ_NAME_38_00, OBJ_INVISIBLE);
	CAObjState* sMonitor00 = new (ELeave) CAObjState(R_OBJ_LOOK_38_00);
	oMonitor->AddObjectStateL(sMonitor00);
	CAObjState* sMonitor01 = new (ELeave) CAObjState(R_OBJ_LOOK_38_01);
	oMonitor->AddObjectStateL(sMonitor01);
	CAObjState* sMonitor02 = new (ELeave) CAObjState(STARTING_CUTSCENE);
	sMonitor02->AddLookActionL(TargetObj, EId_Obj_Monitor, iChangeState, 3);
	sMonitor02->AddLookActionL(TargetObj, EId_Obj_AlarmButton, iChangeState, INC_STATE);
	sMonitor02->AddLookActionL(TargetObj, EId_Obj_MonitorSwitch, iChangeState, 5);
	sMonitor02->AddLookActionL(TargetCutscene, EId_Cut_L_SurveillanceCamera, iStartCutscene, 0);
	oMonitor->AddObjectStateL(sMonitor02);
	CAObjState* sMonitor03 = new (ELeave) CAObjState(R_OBJ_LOOK_38_03);
	oMonitor->AddObjectStateL(sMonitor03);
	rCastle->AddObjectL(oMonitor);

	// 39: Monitor switch
	CAObj* oMonitorSwitch = new (ELeave) CAObj(Useable, EId_Obj_MonitorSwitch, R_OBJ_NAME_39_00, OBJ_INVISIBLE);
	CAObjUseableState* sMonitorSwitch00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_39_00, R_OBJ_USE_39_00);
	sMonitorSwitch00->AddUseActionL(TargetObj, EId_Obj_Monitor, iChangeState, 1);
	sMonitorSwitch00->AddUseActionL(TargetObj, EId_Obj_MonitorSwitch, iChangeState, 1);
	oMonitorSwitch->AddObjectStateL(sMonitorSwitch00);
	CAObjUseableState* sMonitorSwitch01 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_39_00, R_OBJ_USE_39_00);
	sMonitorSwitch01->AddUseActionL(TargetObj, EId_Obj_Monitor, iChangeState, 2);
	sMonitorSwitch01->AddUseActionL(TargetObj, EId_Obj_MonitorSwitch, iChangeState, 2);
	oMonitorSwitch->AddObjectStateL(sMonitorSwitch01);
	CAObjUseableState* sMonitorSwitch02 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_39_00, R_OBJ_USE_39_00);
	sMonitorSwitch02->AddUseActionL(TargetObj, EId_Obj_Monitor, iChangeState, 0);
	sMonitorSwitch02->AddUseActionL(TargetObj, EId_Obj_MonitorSwitch, iChangeState, 0);
	oMonitorSwitch->AddObjectStateL(sMonitorSwitch02);

	CAObjUseableState* sMonitorSwitch03 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_39_00, R_OBJ_USE_39_00);
	sMonitorSwitch03->AddUseActionL(TargetObj, EId_Obj_Monitor, iChangeState, 1);
	sMonitorSwitch03->AddUseActionL(TargetObj, EId_Obj_MonitorSwitch, iChangeState, 4);
	oMonitorSwitch->AddObjectStateL(sMonitorSwitch03);
	CAObjUseableState* sMonitorSwitch04 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_39_00, R_OBJ_USE_39_00);
	sMonitorSwitch04->AddUseActionL(TargetObj, EId_Obj_Monitor, iChangeState, 3);
	sMonitorSwitch04->AddUseActionL(TargetObj, EId_Obj_MonitorSwitch, iChangeState, 5);
	oMonitorSwitch->AddObjectStateL(sMonitorSwitch04);
	CAObjUseableState* sMonitorSwitch05 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_39_00, R_OBJ_USE_39_00);
	sMonitorSwitch05->AddUseActionL(TargetObj, EId_Obj_Monitor, iChangeState, 0);
	sMonitorSwitch05->AddUseActionL(TargetObj, EId_Obj_MonitorSwitch, iChangeState, 3);
	oMonitorSwitch->AddObjectStateL(sMonitorSwitch05);
	rCastle->AddObjectL(oMonitorSwitch);

	// 40: Tool shed
	CAObj* oToolShed = new (ELeave) CAObj(Useable, EId_Obj_ToolShed, R_OBJ_NAME_40_00, OBJ_VISIBLE);
	CAObjUseableState* sToolShed00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_40_00, R_OBJ_USE_40_00);
	sToolShed00->AddLookActionL(TargetObj, EId_Obj_Faucet, iChangeVisibility, OBJ_VISIBLE);
	sToolShed00->AddUseActionL(TargetObj, EId_Obj_WaterHose, iChangeVisibility, OBJ_VISIBLE);
	sToolShed00->AddUseActionL(TargetObj, EId_Obj_ToolShed, iChangeState, 1);
	oToolShed->AddObjectStateL(sToolShed00);
	CAObjUseableState* sToolShed01 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_40_00, R_OBJ_USE_40_01);
	sToolShed01->AddLookActionL(TargetObj, EId_Obj_Faucet, iChangeVisibility, OBJ_VISIBLE);
	oToolShed->AddObjectStateL(sToolShed01);
	CAObjUseableState* sToolShed02 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_40_00, R_OBJ_USE_40_01);
	oToolShed->AddObjectStateL(sToolShed02);
	rCastle->AddObjectL(oToolShed);

	// 41: Faucet
	CAObj* oFaucet = new (ELeave) CAObj(Useable, EId_Obj_Faucet, R_OBJ_NAME_41_00, OBJ_INVISIBLE);
	CAObjUseableState* sFaucet00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_41_00, R_OBJ_USE_41_00);
	oFaucet->AddObjectStateL(sFaucet00);
	CAObjUseableState* sFaucet01 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_41_01, R_OBJ_USE_41_01);
	oFaucet->AddObjectStateL(sFaucet01);
	CAObjUseableState* sFaucet02 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, STARTING_CUTSCENE);
	sFaucet02->AddUseActionL(TargetObj, EId_Obj_SteelDoor, iChangeState, 1);
	sFaucet02->AddUseActionL(TargetObj, EId_Obj_DoorControl, iChangeState, 1);
	sFaucet02->AddUseActionL(TargetObj, EId_Obj_ToolShed, iChangeState, 2);
	sFaucet02->AddUseActionL(TargetObj, EId_Obj_Faucet, iChangeVisibility, OBJ_INVISIBLE);
	sFaucet02->AddUseActionL(TargetCutscene, EId_Cut_U_WaterDamage, iStartCutscene, 0);
	oFaucet->AddObjectStateL(sFaucet02);
	rCastle->AddObjectL(oFaucet);

	// 42: Water hose
	CAObj* oWaterHose = new (ELeave) CAObj(Takeable, EId_Obj_WaterHose, R_OBJ_NAME_42_00, OBJ_INVISIBLE);
	CAObjTakeableState* sWaterHose00 = new (ELeave) CAObjTakeableState(R_OBJ_LOOK_42_00, R_OBJ_TAKE_42_00, EId_Obj_Inv_WaterHose, NO_TEXT);
	oWaterHose->AddObjectStateL(sWaterHose00);
	rCastle->AddObjectL(oWaterHose);

	// 43: Pipe
	CAObj* oPipe = new (ELeave) CAObj(Takeable, EId_Obj_Pipe, R_OBJ_NAME_43_00, OBJ_INVISIBLE);
	CAObjTakeableState* sPipe00 = new (ELeave) CAObjTakeableState(STARTING_CUTSCENE, NO_TEXT, NO_OBJ, R_OBJ_USE_43_00);
	sPipe00->AddUseActionL(TargetObj, EId_Obj_Pipe, iChangeState, 1);
	sPipe00->AddLookActionL(TargetCutscene, EId_Cut_L_Pipe1, iStartCutscene, 0);
	oPipe->AddObjectStateL(sPipe00);
	CAObjTakeableState* sPipe01 = new (ELeave) CAObjTakeableState(R_OBJ_LOOK_43_01, NO_TEXT, NO_OBJ, STARTING_CUTSCENE);
	sPipe01->AddUseActionL(TargetObj, EId_Obj_Pipe, iChangeState, 2);
	sPipe01->AddUseActionL(TargetCutscene, EId_Cut_U_Pipe2, iStartCutscene, 0);
	oPipe->AddObjectStateL(sPipe01);
	CAObjTakeableState* sPipe02 = new (ELeave) CAObjTakeableState(R_OBJ_LOOK_43_02, R_OBJ_TAKE_43_02, EId_Obj_Inv_Pipe, NO_TEXT);
	oPipe->AddObjectStateL(sPipe02);
	rCastle->AddObjectL(oPipe);
	
	// 44: Alarm button
	CAObj* oAlarmButton = new (ELeave) CAObj(Useable, EId_Obj_AlarmButton, R_OBJ_NAME_44_00, OBJ_INVISIBLE);
	CAObjUseableState* sAlarmButton00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_44_00, R_OBJ_USE_44_00);
	oAlarmButton->AddObjectStateL(sAlarmButton00);
	CAObjUseableState* sAlarmButton01 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, TAKE_FROM_PREV);
	oAlarmButton->AddObjectStateL(sAlarmButton01);
	CAObjUseableState* sAlarmButton02 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, R_OBJ_USE_44_02);
	sAlarmButton02->AddUseActionL(TargetObj, EId_Obj_AlarmButton, iChangeState, 3);
	sAlarmButton02->AddUseActionL(TargetObj, EId_Obj_Gate, iChangeState, 2);
	oAlarmButton->AddObjectStateL(sAlarmButton02);
	CAObjUseableState* sAlarmButton03 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, R_OBJ_USE_44_03);
	oAlarmButton->AddObjectStateL(sAlarmButton03);
	rCastle->AddObjectL(oAlarmButton);

	// 45: Gate switch
	CAObj* oGateSwitch = new (ELeave) CAObj(Useable, EId_Obj_GateSwitch, R_OBJ_NAME_45_00, OBJ_INVISIBLE);
	CAObjUseableState* sGateSwitch00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_45_00, R_OBJ_USE_45_00);
	sGateSwitch00->AddUseActionL(TargetObj, EId_Obj_GateSwitch, iChangeState, 1);
	sGateSwitch00->AddUseActionL(TargetObj, EId_Obj_Gate, iChangeState, 1);
	sGateSwitch00->AddUseActionL(TargetObj, EId_Obj_AlarmButton, iChangeState, INC_STATE);
	oGateSwitch->AddObjectStateL(sGateSwitch00);
	CAObjUseableState* sGateSwitch01 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, R_OBJ_USE_45_01);
	oGateSwitch->AddObjectStateL(sGateSwitch01);
	rCastle->AddObjectL(oGateSwitch);

	// 46: Gate
	CAObj* oGate = new (ELeave) CAObj(Useable, EId_Obj_Gate, R_OBJ_NAME_46_00, OBJ_VISIBLE);
	CAObjUseableState* sGate00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_46_00, R_OBJ_USE_46_00);
	oGate->AddObjectStateL(sGate00);
	CAObjUseableState* sGate01 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_46_01, R_OBJ_USE_46_01);
	oGate->AddObjectStateL(sGate01);
	CAObjUseableState* sGate02 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, STARTING_CUTSCENE);
	sGate02->AddUseActionL(TargetObj, EId_Obj_Gate, iChangeVisibility, OBJ_INVISIBLE);
	sGate02->AddUseActionL(TargetObj, EId_Obj_GateSwitch, iChangeVisibility, OBJ_INVISIBLE);
	sGate02->AddUseActionL(TargetObj, EId_Obj_AlarmButton, iChangeVisibility, OBJ_INVISIBLE);
	sGate02->AddUseActionL(TargetObj, EId_Obj_ToolShed, iChangeVisibility, OBJ_INVISIBLE);
	sGate02->AddUseActionL(TargetObj, EId_Obj_MonitorSwitch, iChangeVisibility, OBJ_INVISIBLE);
	sGate02->AddUseActionL(TargetObj, EId_Obj_Monitor, iChangeVisibility, OBJ_INVISIBLE);
	sGate02->AddUseActionL(TargetObj, EId_Obj_DoorControl, iChangeVisibility, OBJ_INVISIBLE);
	sGate02->AddUseActionL(TargetObj, EId_Obj_GuardHouse, iChangeVisibility, OBJ_INVISIBLE);
	sGate02->AddUseActionL(TargetObj, EId_Obj_CastleDoor, iChangeVisibility, OBJ_VISIBLE);
	sGate02->AddUseActionL(TargetObj, EId_Obj_OakTree, iChangeVisibility, OBJ_VISIBLE);
	sGate02->AddUseActionL(TargetObj, EId_Obj_Pond, iChangeVisibility, OBJ_VISIBLE);
	sGate02->AddUseActionL(TargetRoom, EId_Room_Castle, iChangeState, 1);
	sGate02->AddUseActionL(TargetRoom, EId_Room_Castle, iChangeNameResId, R_ROOM_NAME_04_01);
	sGate02->AddUseActionL(TargetCutscene, EId_Cut_U_RunToCastle, iStartCutscene, 0);
	oGate->AddObjectStateL(sGate02);
	rCastle->AddObjectL(oGate);

	// 47: Castle door
	CAObj* oCastleDoor = new (ELeave) CAObj(Useable, EId_Obj_CastleDoor, R_OBJ_NAME_47_00, OBJ_INVISIBLE);
	CAObjUseableState* sCastleDoor00 = new (ELeave) CAObjUseableState(STARTING_CUTSCENE, R_OBJ_USE_47_00);
	sCastleDoor00->AddLookActionL(TargetObj, EId_Obj_CastleDoor, iChangeState, 1);
	sCastleDoor00->AddLookActionL(TargetObj, EId_Obj_Pond, iChangeState, 1);
	sCastleDoor00->AddLookActionL(TargetObj, EId_Obj_Guards, iChangeVisibility, OBJ_VISIBLE);
	sCastleDoor00->AddLookActionL(TargetObj, EId_Obj_Inv_LockPick, iChangeState, 2);
	sCastleDoor00->AddLookActionL(TargetRoom, EId_Room_Castle, iChangeState, 2);
	sCastleDoor00->AddLookActionL(TargetCutscene, EId_Cut_L_CastleEntrance, iStartCutscene, 0);
	oCastleDoor->AddObjectStateL(sCastleDoor00);
	CAObjUseableState* sCastleDoor01 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_47_01, R_OBJ_USE_47_01);
	oCastleDoor->AddObjectStateL(sCastleDoor01);
	CAObjUseableState* sCastleDoor02 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, R_OBJ_USE_47_02);
	oCastleDoor->AddObjectStateL(sCastleDoor02);
	CAObjUseableState* sCastleDoor03 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, STARTING_CUTSCENE);
	sCastleDoor03->AddUseActionL(TargetObj, EId_Obj_CastleDoor, iChangeVisibility, OBJ_INVISIBLE);
	sCastleDoor03->AddUseActionL(TargetObj, EId_Obj_Guards, iChangeVisibility, OBJ_INVISIBLE);
	sCastleDoor03->AddUseActionL(TargetObj, EId_Obj_OakTree, iChangeVisibility, OBJ_INVISIBLE);
	sCastleDoor03->AddUseActionL(TargetObj, EId_Obj_Pond, iChangeVisibility, OBJ_INVISIBLE);
	//sCastleDoor03->AddUseActionL(TargetObj, EId_Obj_CorridorDoors, iChangeVisibility, OBJ_VISIBLE);
	sCastleDoor03->AddUseActionL(TargetRoom, EId_Room_Castle, iChangeState, 3);
	//sCastleDoor03->AddUseActionL(TargetRoom, EId_Room_Castle, iChangeNameResId, R_ROOM_NAME_04_03);
	sCastleDoor03->AddUseActionL(TargetRoom, EId_Room_Cellar, iChangeVisibility, ROOM_VISIBLE);
	// TODO: Lock location change
	sCastleDoor03->AddUseActionL(TargetCutscene, EId_Cut_U_GetInCastle, iStartCutscene, 0);
	oCastleDoor->AddObjectStateL(sCastleDoor03);
	CAObjUseableState* sCastleDoor04 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_47_04, R_OBJ_USE_47_04);
	oCastleDoor->AddObjectStateL(sCastleDoor04);
	CAObjUseableState* sCastleDoor05 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, R_OBJ_USE_47_05);
	sCastleDoor05->AddUseActionL(TargetObj, EId_Obj_MadameB, iChangeVisibility, OBJ_VISIBLE);
	sCastleDoor05->AddUseActionL(TargetObj, EId_Obj_CastleDoor, iChangeVisibility, OBJ_INVISIBLE);
	sCastleDoor05->AddUseActionL(TargetObj, EId_Obj_BrawnyManB, iChangeVisibility, OBJ_VISIBLE);
	sCastleDoor05->AddUseActionL(TargetObj, EId_Obj_OrderMembers, iChangeVisibility, OBJ_VISIBLE);
	sCastleDoor05->AddUseActionL(TargetObj, EId_Obj_Altar, iChangeVisibility, OBJ_VISIBLE);
	sCastleDoor05->AddUseActionL(TargetObj, EId_Obj_Pentagram, iChangeVisibility, OBJ_VISIBLE);
	sCastleDoor05->AddUseActionL(TargetRoom, EId_Room_Castle, iChangeState, 3);
	sCastleDoor05->AddUseActionL(TargetRoom, EId_Room_Cellar, iChangeNameResId, R_ROOM_NAME_05_05);
	sCastleDoor05->AddUseActionL(TargetRoom, EId_Room_Cellar, iChangeState, 5);
	sCastleDoor05->AddUseActionL(TargetRoom, EId_Room_Bureau, iChangeState, 9);
	sCastleDoor05->AddUseActionL(TargetRoom, EId_Room_Bar, iChangeState, 7);
	sCastleDoor05->AddUseActionL(TargetRoom, EId_Room_Firm, iChangeState, 7);
	sCastleDoor05->AddUseActionL(TargetRoom, EId_Room_Wood, iChangeState, 4);
	// TODO: Lock location change
	oCastleDoor->AddObjectStateL(sCastleDoor05);
	rCastle->AddObjectL(oCastleDoor);

	// 48: Guards
	CAObj* oGuards = new (ELeave) CAObj(NonInteractive, EId_Obj_Guards, R_OBJ_NAME_48_00, OBJ_INVISIBLE);
	CAObjState* sGuards00 = new (ELeave) CAObjState(R_OBJ_LOOK_48_00);
	oGuards->AddObjectStateL(sGuards00);
	CAObjState* sGuards01 = new (ELeave) CAObjState(R_OBJ_LOOK_48_01);	// TODO: Adapt text
	sGuards01->AddLookActionL(TargetObj, EId_Obj_CastleDoor, iChangeState, 3);	// TODO: Remove
	sGuards01->AddLookActionL(TargetRoom, EId_Room_Cellar, iChangeVisibility, ROOM_VISIBLE);
	oGuards->AddObjectStateL(sGuards01);
	rCastle->AddObjectL(oGuards);

	// 49: Oak Tree
	CAObj* oOakTree = new (ELeave) CAObj(NonInteractive, EId_Obj_OakTree, R_OBJ_NAME_49_00, OBJ_INVISIBLE);
	CAObjState* sOakTree00 = new (ELeave) CAObjState(R_OBJ_LOOK_49_00);
	oOakTree->AddObjectStateL(sOakTree00);
	rCastle->AddObjectL(oOakTree);

	// 50: Pond
	CAObj* oPond = new (ELeave) CAObj(Useable, EId_Obj_Pond, R_OBJ_NAME_50_00, OBJ_INVISIBLE);
	CAObjUseableState* sPond00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_50_00, R_OBJ_USE_50_00);
	oPond->AddObjectStateL(sPond00);
	CAObjUseableState* sPond01 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, R_OBJ_USE_50_01);
	oPond->AddObjectStateL(sPond01);
	rCastle->AddObjectL(oPond);

	// 51: Corridor Doors
	CAObj* oCorridorDoors = new (ELeave) CAObj(NonInteractive, EId_Obj_CorridorDoors, R_OBJ_NAME_51_00, OBJ_VISIBLE);
	CAObjState* sCorridorDoors00 = new (ELeave) CAObjState(R_OBJ_LOOK_51_00);
	sCorridorDoors00->AddLookActionL(TargetObj, EId_Obj_MadamesDoor, iChangeVisibility, OBJ_VISIBLE);
	oCorridorDoors->AddObjectStateL(sCorridorDoors00);
	rCellar->AddObjectL(oCorridorDoors);

	// 52: Madame's door
	CAObj* oMadamesDoor = new (ELeave) CAObj(Useable, EId_Obj_MadamesDoor, R_OBJ_NAME_52_00, OBJ_INVISIBLE);
	CAObjUseableState* sMadamesDoor00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_52_00, STARTING_CUTSCENE);
	sMadamesDoor00->AddUseActionL(TargetObj, EId_Obj_CorridorDoors, iChangeVisibility, OBJ_INVISIBLE);
	sMadamesDoor00->AddUseActionL(TargetObj, EId_Obj_MadamesDoor, iChangeVisibility, OBJ_INVISIBLE);
	sMadamesDoor00->AddUseActionL(TargetRoom, EId_Room_Castle, iChangeState, 7);
	sMadamesDoor00->AddUseActionL(TargetRoom, EId_Room_Castle, iChangeNameResId, R_ROOM_NAME_04_00);
	sMadamesDoor00->AddUseActionL(TargetRoom, EId_Room_Cellar, iChangeState, 1);
	sMadamesDoor00->AddUseActionL(TargetRoom, EId_Room_Cellar, iChangeNameResId, R_ROOM_NAME_05_01);
	sMadamesDoor00->AddUseActionL(TargetRoom, EId_Room_Bureau, iChangeState, 9);
	sMadamesDoor00->AddUseActionL(TargetRoom, EId_Room_Bar, iChangeState, 7);
	sMadamesDoor00->AddUseActionL(TargetRoom, EId_Room_Firm, iChangeState, 7);
	sMadamesDoor00->AddUseActionL(TargetObj, EId_Obj_KitchenDoor, iChangeVisibility, OBJ_VISIBLE);
	sMadamesDoor00->AddUseActionL(TargetObj, EId_Obj_StoneTable, iChangeVisibility, OBJ_VISIBLE);
	sMadamesDoor00->AddUseActionL(TargetObj, EId_Obj_MadameB, iChangeVisibility, OBJ_VISIBLE);
	sMadamesDoor00->AddUseActionL(TargetObj, EId_Obj_Inv_Rope, iChangeVisibility, OBJ_VISIBLE);
	sMadamesDoor00->AddUseActionL(TargetObj, EId_Obj_Inv_Torch, iChangeState, 4);
	sMadamesDoor00->AddUseActionL(TargetObj, EId_Obj_Inv_Torch, iChangeVisibility, OBJ_INVISIBLE);
	sMadamesDoor00->AddUseActionL(TargetObj, EId_Obj_Inv_Revolver, iChangeVisibility, OBJ_INVISIBLE);
	sMadamesDoor00->AddUseActionL(TargetObj, EId_Obj_Inv_Pendant, iChangeVisibility, OBJ_INVISIBLE);
	sMadamesDoor00->AddUseActionL(TargetObj, EId_Obj_Inv_Pipe, iChangeVisibility, OBJ_INVISIBLE);
	sMadamesDoor00->AddUseActionL(TargetCutscene, EId_Cut_U_EnterKitchen, iStartCutscene, 0);
	oMadamesDoor->AddObjectStateL(sMadamesDoor00);
	rCellar->AddObjectL(oMadamesDoor);

	// 53: Kitchen door
	CAObj* oKitchenDoor = new (ELeave) CAObj(Useable, EId_Obj_KitchenDoor, R_OBJ_NAME_53_00, OBJ_INVISIBLE);
	CAObjUseableState* sKitchenDoor00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_53_00, R_OBJ_USE_53_00);
	oKitchenDoor->AddObjectStateL(sKitchenDoor00);
	CAObjUseableState* sKitchenDoor01 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, R_OBJ_USE_53_01);
	oKitchenDoor->AddObjectStateL(sKitchenDoor01);
	CAObjUseableState* sKitchenDoor02 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_53_02, R_OBJ_USE_53_02);
	oKitchenDoor->AddObjectStateL(sKitchenDoor02);
	rCellar->AddObjectL(oKitchenDoor);

	// 54: Stone table
	CAObj* oStoneTable = new (ELeave) CAObj(Useable, EId_Obj_StoneTable, R_OBJ_NAME_54_00, OBJ_INVISIBLE);
	CAObjUseableState* sStoneTable00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_54_00, R_OBJ_USE_54_00);
	oStoneTable->AddObjectStateL(sStoneTable00);
	CAObjUseableState* sStoneTable01 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_54_01, R_OBJ_USE_54_01);
	oStoneTable->AddObjectStateL(sStoneTable01);
	rCellar->AddObjectL(oStoneTable);

	// 55: Madame B	(Cellar)
	CAObj* oMadameB = new (ELeave) CAObj(Person, EId_Obj_MadameB, R_OBJ_NAME_55_00, OBJ_INVISIBLE);
	CAObjPersonState* sMadameB00 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_55_00, R_OBJ_TALK_55_00);
	oMadameB->AddObjectStateL(sMadameB00);
	CAObjPersonState* sMadameB01 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, R_OBJ_TALK_55_01);
	oMadameB->AddObjectStateL(sMadameB01);
	CAObjPersonState* sMadameB02 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_55_02, STARTING_CUTSCENE);
	sMadameB02->AddTalkActionL(TargetObj, EId_Obj_MadameB, iChangeState, 3);
	sMadameB02->AddTalkActionL(TargetObj, EId_Obj_TorchB, iChangeState, 1);
	sMadameB02->AddTalkActionL(TargetObj, EId_Obj_PipeB, iChangeState, 1);
	sMadameB02->AddTalkActionL(TargetCutscene, EId_Cut_U_WakeMadame, iStartCutscene, 0);
	oMadameB->AddObjectStateL(sMadameB02);
	CAObjPersonState* sMadameB03 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_55_03, R_OBJ_TALK_55_03);
	oMadameB->AddObjectStateL(sMadameB03);
	CAObjPersonState* sMadameB04 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, R_OBJ_TALK_55_04);
	sMadameB04->AddTalkActionL(TargetObj, EId_Obj_MadameB, iChangeState, 5);
	sMadameB04->AddTalkActionL(TargetObj, EId_Obj_ServiceLift, iChangeState, 3);
	sMadameB04->AddTalkActionL(TargetObj, EId_Obj_LiftControl, iChangeState, 1);
	oMadameB->AddObjectStateL(sMadameB04);
	CAObjPersonState* sMadameB05 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_55_05, R_OBJ_TALK_55_05);
	oMadameB->AddObjectStateL(sMadameB05);
	CAObjPersonState* sMadameB06 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_55_06, R_OBJ_TALK_55_06);
	sMadameB06->AddTalkActionL(TargetObj, EId_Obj_MadameB, iChangeState, 7);
	oMadameB->AddObjectStateL(sMadameB06);
	CAObjPersonState* sMadameB07 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, R_OBJ_TALK_55_07);
	oMadameB->AddObjectStateL(sMadameB07);
	CAObjPersonState* sMadameB08 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_55_08, R_OBJ_TALK_55_08);
	oMadameB->AddObjectStateL(sMadameB08);
	CAObjPersonState* sMadameB09 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_55_09, R_OBJ_TALK_55_09);
	oMadameB->AddObjectStateL(sMadameB09);
	CAObjPersonState* sMadameB10 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, R_OBJ_TALK_55_10);
	sMadameB10->AddTalkActionL(TargetObj, EId_Obj_MadameB, iChangeState, 11);
	sMadameB10->AddTalkActionL(TargetObj, EId_Obj_SophiesSister, iChangeState, 2);
	oMadameB->AddObjectStateL(sMadameB10);
	CAObjPersonState* sMadameB11 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, R_OBJ_TALK_55_11);
	oMadameB->AddObjectStateL(sMadameB11);
	rCellar->AddObjectL(oMadameB);
	
	// 56: Madame's Rope
	CAObj* oRope = new (ELeave) CAObj(Takeable, EId_Obj_Rope, R_OBJ_NAME_56_00, OBJ_INVISIBLE);
	CAObjTakeableState* sRope00 = new (ELeave) CAObjTakeableState(R_OBJ_LOOK_56_00, NO_TEXT, NO_OBJ, R_OBJ_USE_56_00);
	sRope00->AddUseActionL(TargetObj, EId_Obj_MadameB, iChangeState, 1);
	sRope00->AddUseActionL(TargetObj, EId_Obj_Rope, iChangeState, 1);
	oRope->AddObjectStateL(sRope00);
	CAObjTakeableState* sRope01 = new (ELeave) CAObjTakeableState(R_OBJ_LOOK_56_01, R_OBJ_TAKE_56_01, EId_Obj_Inv_Rope, NO_TEXT);
	sRope01->AddTakeActionL(TargetObj, EId_Obj_Inv_Rope, iChangeState, 1);
	sRope01->AddTakeActionL(TargetObj, EId_Obj_MadameB, iChangeState, 2);
	oRope->AddObjectStateL(sRope01);
	rCellar->AddObjectL(oRope);

	// 57: Small table
	CAObj* oSmallTable = new (ELeave) CAObj(NonInteractive, EId_Obj_SmallTable, R_OBJ_NAME_57_00, OBJ_INVISIBLE);
	CAObjState* sSmallTable00 = new (ELeave) CAObjState(R_OBJ_LOOK_57_00);
	sSmallTable00->AddLookActionL(TargetObj, EId_Obj_SmallTable, iChangeState, 1);
	sSmallTable00->AddLookActionL(TargetObj, EId_Obj_TorchB, iChangeVisibility, OBJ_VISIBLE);
	sSmallTable00->AddLookActionL(TargetObj, EId_Obj_PipeB, iChangeVisibility, OBJ_VISIBLE);
	sSmallTable00->AddLookActionL(TargetObj, EId_Obj_CrossPendantB, iChangeVisibility, OBJ_VISIBLE);
	oSmallTable->AddObjectStateL(sSmallTable00);
	CAObjState* sSmallTable01 = new (ELeave) CAObjState(R_OBJ_LOOK_57_01);
	oSmallTable->AddObjectStateL(sSmallTable01);
	rCellar->AddObjectL(oSmallTable);

	// 58: Torch B
	CAObj* oTorchB = new (ELeave) CAObj(Takeable, EId_Obj_TorchB, R_OBJ_NAME_58_00, OBJ_INVISIBLE);
	CAObjTakeableState* sTorchB00 = new (ELeave) CAObjTakeableState(R_OBJ_LOOK_58_00, R_OBJ_TAKE_58_00, NO_OBJ, NO_TEXT);
	oTorchB->AddObjectStateL(sTorchB00);
	CAObjTakeableState* sTorchB01 = new (ELeave) CAObjTakeableState(TAKE_FROM_PREV, R_OBJ_TAKE_58_01, EId_Obj_Inv_Torch, NO_TEXT);
	sTorchB01->AddTakeActionL(TargetObj, EId_Obj_TorchB, iChangeState, 5);
	oTorchB->AddObjectStateL(sTorchB01);
	rCellar->AddObjectL(oTorchB);

	// 59: Pipe B
	CAObj* oPipeB = new (ELeave) CAObj(Takeable, EId_Obj_PipeB, R_OBJ_NAME_59_00, OBJ_INVISIBLE);
	CAObjTakeableState* sPipeB00 = new (ELeave) CAObjTakeableState(R_OBJ_LOOK_59_00, R_OBJ_TAKE_59_00, NO_OBJ, NO_TEXT);
	oPipeB->AddObjectStateL(sPipeB00);
	CAObjTakeableState* sPipeB01 = new (ELeave) CAObjTakeableState(TAKE_FROM_PREV, R_OBJ_TAKE_59_01, EId_Obj_Inv_Pipe, NO_TEXT);
	oPipeB->AddObjectStateL(sPipeB01);
	rCellar->AddObjectL(oPipeB);

	// 60: Cross Pendant B
	CAObj* oCrossPendantB = new (ELeave) CAObj(Takeable, EId_Obj_CrossPendantB, R_OBJ_NAME_60_00, OBJ_INVISIBLE);
	CAObjTakeableState* sCrossPendantB00 = new (ELeave) CAObjTakeableState(R_OBJ_LOOK_60_00, R_OBJ_TAKE_60_00, EId_Obj_Inv_Pendant, NO_TEXT);
	oCrossPendantB->AddObjectStateL(sCrossPendantB00);
	rCellar->AddObjectL(oCrossPendantB);

	// 61: Service lift
	CAObj* oServiceLift = new (ELeave) CAObj(Useable, EId_Obj_ServiceLift, R_OBJ_NAME_61_00, OBJ_INVISIBLE);
	CAObjUseableState* sServiceLift00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_61_00, NO_TEXT);
	sServiceLift00->AddLookActionL(TargetObj, EId_Obj_ServiceLift, iChangeState, 1);
	oServiceLift->AddObjectStateL(sServiceLift00);
	CAObjUseableState* sServiceLift01 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_61_01, R_OBJ_USE_61_01);
	sServiceLift01->AddLookActionL(TargetObj, EId_Obj_LiftControl, iChangeVisibility, OBJ_VISIBLE);
	sServiceLift01->AddLookActionL(TargetObj, EId_Obj_LightBarrierLamp, iChangeVisibility, OBJ_VISIBLE);
	sServiceLift01->AddLookActionL(TargetObj, EId_Obj_LightBarrierReceiver, iChangeVisibility, OBJ_VISIBLE);
	sServiceLift01->AddLookActionL(TargetObj, EId_Obj_ServiceLift, iChangeState, 2);
	oServiceLift->AddObjectStateL(sServiceLift01);
	CAObjUseableState* sServiceLift02 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_61_02, TAKE_FROM_PREV);
	oServiceLift->AddObjectStateL(sServiceLift02);
	CAObjUseableState* sServiceLift03 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_61_03, R_OBJ_USE_61_03);
	oServiceLift->AddObjectStateL(sServiceLift03);
	CAObjUseableState* sServiceLift04 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, R_OBJ_USE_61_04);
	sServiceLift04->AddUseActionL(TargetObj, EId_Obj_ServiceLift, iChangeState, 5);
	sServiceLift04->AddUseActionL(TargetObj, EId_Obj_Inv_Torch, iChangeState, 6);
	sServiceLift04->AddUseActionL(TargetObj, EId_Obj_Inv_Pipe, iChangeVisibility, OBJ_INVISIBLE);
	oServiceLift->AddObjectStateL(sServiceLift04);
	CAObjUseableState* sServiceLift05 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_61_05, R_OBJ_USE_61_05);
	oServiceLift->AddObjectStateL(sServiceLift05);
	CAObjUseableState* sServiceLift06 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_61_06, R_OBJ_USE_61_06);
	oServiceLift->AddObjectStateL(sServiceLift06);
	rCellar->AddObjectL(oServiceLift);

	// 62: Lift Control
	CAObj* oLiftControl = new (ELeave) CAObj(Useable, EId_Obj_LiftControl, R_OBJ_NAME_62_00, OBJ_INVISIBLE);
	CAObjUseableState* sLiftControl00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_62_00, R_OBJ_USE_62_00);
	oLiftControl->AddObjectStateL(sLiftControl00);
	CAObjUseableState* sLiftControl01 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, R_OBJ_USE_62_01);
	sLiftControl01->AddUseActionL(TargetObj, EId_Obj_LiftControl, iChangeState, 2);
	sLiftControl01->AddUseActionL(TargetObj, EId_Obj_ServiceLift, iChangeState, 4);
	oLiftControl->AddObjectStateL(sLiftControl01);
	CAObjUseableState* sLiftControl02 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, R_OBJ_USE_62_02);
	oLiftControl->AddObjectStateL(sLiftControl02);
	CAObjUseableState* sLiftControl03 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_62_03, R_OBJ_USE_62_03);
	oLiftControl->AddObjectStateL(sLiftControl03);
	rCellar->AddObjectL(oLiftControl);

	// 63: Light Barrier Lamp
	CAObj* oLightBarrierLamp = new (ELeave) CAObj(Useable, EId_Obj_LightBarrierLamp, R_OBJ_NAME_63_00, OBJ_INVISIBLE);
	CAObjUseableState* sLightBarrierLamp00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_63_00, R_OBJ_USE_63_00);
	oLightBarrierLamp->AddObjectStateL(sLightBarrierLamp00);
	CAObjUseableState* sLightBarrierLamp01 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_63_01, R_OBJ_USE_63_01);
	oLightBarrierLamp->AddObjectStateL(sLightBarrierLamp01);
	rCellar->AddObjectL(oLightBarrierLamp);
	
	// 64: Light Barrier Receiver
	CAObj* oLightBarrierReceiver = new (ELeave) CAObj(Useable, EId_Obj_LightBarrierReceiver, R_OBJ_NAME_64_00, OBJ_INVISIBLE);
	CAObjUseableState* sLightBarrierReceiver00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_64_00, R_OBJ_USE_64_00);
	oLightBarrierReceiver->AddObjectStateL(sLightBarrierReceiver00);
	CAObjUseableState* sLightBarrierReceiver01 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_64_01, TAKE_FROM_PREV);
	oLightBarrierReceiver->AddObjectStateL(sLightBarrierReceiver01);
	rCellar->AddObjectL(oLightBarrierReceiver);

	// 65: Dining table
	CAObj* oDiningTable = new (ELeave) CAObj(NonInteractive, EId_Obj_DiningTable, R_OBJ_NAME_65_00, OBJ_INVISIBLE);
	CAObjState* sDiningTable00 = new (ELeave) CAObjState(R_OBJ_LOOK_65_00);
	sDiningTable00->AddLookActionL(TargetObj, EId_Obj_DiningTable, iChangeState, 1);
	sDiningTable00->AddLookActionL(TargetObj, EId_Obj_Matchbox, iChangeVisibility, OBJ_VISIBLE);
	sDiningTable00->AddLookActionL(TargetObj, EId_Obj_Candlestick, iChangeVisibility, OBJ_VISIBLE);
	oDiningTable->AddObjectStateL(sDiningTable00);
	CAObjState* sDiningTable01 = new (ELeave) CAObjState(R_OBJ_LOOK_65_01);
	oDiningTable->AddObjectStateL(sDiningTable01);
	rCellar->AddObjectL(oDiningTable);

	// 66: Window
	CAObj* oWindow = new (ELeave) CAObj(Useable, EId_Obj_Window, R_OBJ_NAME_66_00, OBJ_INVISIBLE);
	CAObjUseableState* sWindow00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_66_00, R_OBJ_USE_66_00);
	oWindow->AddObjectStateL(sWindow00);
	CAObjUseableState* sWindow01 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_66_01, STARTING_CUTSCENE);
	sWindow01->AddUseActionL(TargetObj, EId_Obj_KitchenDoor, iChangeVisibility, OBJ_INVISIBLE);
	sWindow01->AddUseActionL(TargetObj, EId_Obj_ServiceLift, iChangeVisibility, OBJ_INVISIBLE);
	sWindow01->AddUseActionL(TargetObj, EId_Obj_LiftControl, iChangeVisibility, OBJ_INVISIBLE);
	sWindow01->AddUseActionL(TargetObj, EId_Obj_DiningTable, iChangeVisibility, OBJ_INVISIBLE);
	sWindow01->AddUseActionL(TargetObj, EId_Obj_Window, iChangeVisibility, OBJ_INVISIBLE);
	sWindow01->AddUseActionL(TargetObj, EId_Obj_Barmaid, iChangeState, 5);
	sWindow01->AddUseActionL(TargetObj, EId_Obj_Telephone, iChangeState, 5);
	sWindow01->AddUseActionL(TargetRoom, EId_Room_Bureau, iChangeState, 10);
	sWindow01->AddUseActionL(TargetRoom, EId_Room_Bar, iChangeState, 8);
	sWindow01->AddUseActionL(TargetRoom, EId_Room_Firm, iChangeState, 8);
	sWindow01->AddUseActionL(TargetRoom, EId_Room_Cellar, iChangeState, 3);
	sWindow01->AddUseActionL(TargetRoom, EId_Room_Cellar, iChangeNameResId, R_ROOM_NAME_05_03);
	sWindow01->AddUseActionL(TargetRoom, EId_Room_Castle, iChangeState, 4);
	sWindow01->AddUseActionL(TargetRoom, EId_Room_Castle, iChangeNameResId, R_ROOM_NAME_04_00);
	sWindow01->AddUseActionL(TargetObj, EId_Obj_MadameB, iChangeState, 8);
	sWindow01->AddUseActionL(TargetObj, EId_Obj_Woods, iChangeVisibility, OBJ_VISIBLE);
	sWindow01->AddUseActionL(TargetRoom, EId_Room_Wood, iChangeVisibility, OBJ_VISIBLE);
	sWindow01->AddUseActionL(TargetCutscene, EId_Cut_U_OutOfWindow, iStartCutscene, 0);
	// TODO: Unlock location change
	oWindow->AddObjectStateL(sWindow01);
	rCellar->AddObjectL(oWindow);

	// 67: Matchbox
	CAObj* oMatchbox = new (ELeave) CAObj(Takeable, EId_Obj_Matchbox, R_OBJ_NAME_67_00, OBJ_INVISIBLE);
	CAObjTakeableState* sMatchbox00 = new (ELeave) CAObjTakeableState(R_OBJ_LOOK_67_00, R_OBJ_TAKE_67_00, EId_Obj_Inv_Matchbox, NO_TEXT);
	sMatchbox00->AddTakeActionL(TargetObj, EId_Obj_Inv_Candlestick, iChangeState, 1);
	oMatchbox->AddObjectStateL(sMatchbox00);
	rCellar->AddObjectL(oMatchbox);

	// 68: Candlestick
	CAObj* oCandlestick = new (ELeave) CAObj(Takeable, EId_Obj_Candlestick, R_OBJ_NAME_68_00, OBJ_INVISIBLE);
	CAObjTakeableState* sCandlestick00 = new (ELeave) CAObjTakeableState(R_OBJ_LOOK_68_00, R_OBJ_TAKE_68_00, EId_Obj_Inv_Candlestick, NO_TEXT);
	oCandlestick->AddObjectStateL(sCandlestick00);
	rCellar->AddObjectL(oCandlestick);

	// 69: Woods (Take care: 1069 is something not related to this!)
	CAObj* oObjWoods = new (ELeave) CAObj(NonInteractive, EId_Obj_Woods, R_OBJ_NAME_69_00, OBJ_INVISIBLE);
	CAObjState* sObjWoods00 = new (ELeave) CAObjState(R_OBJ_LOOK_69_00);
	oObjWoods->AddObjectStateL(sObjWoods00);
	rCellar->AddObjectL(oObjWoods);

	// 70: Madame C
	CAObj* oMadameC = new (ELeave) CAObj(Person, EId_Obj_MadameC, R_OBJ_NAME_70_00, OBJ_VISIBLE);
	CAObjPersonState* sMadameC00 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_70_00, STARTING_CUTSCENE);
	sMadameC00->AddTalkActionL(TargetObj, EId_Obj_MadameC, iChangeState, 1);
	sMadameC00->AddTalkActionL(TargetObj, EId_Obj_Inv_Matchbox, iChangeState, 1);
	sMadameC00->AddTalkActionL(TargetCutscene, EId_Cut_T_MadameInWood, iStartCutscene, 0);
	oMadameC->AddObjectStateL(sMadameC00);
	CAObjPersonState* sMadameC01 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, R_OBJ_TALK_70_01);
	oMadameC->AddObjectStateL(sMadameC01);
	CAObjPersonState* sMadameC02 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, TAKE_FROM_PREV);
	oMadameC->AddObjectStateL(sMadameC02);
	CAObjPersonState* sMadameC03 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, R_OBJ_TALK_70_03);
	sMadameC03->AddTalkActionL(TargetObj, EId_Obj_MadameC, iChangeState, 4);
	sMadameC03->AddTalkActionL(TargetObj, EId_Obj_Bush, iChangeState, 1);
	oMadameC->AddObjectStateL(sMadameC03);
	CAObjPersonState* sMadameC04 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_70_04, R_OBJ_TALK_70_04);
	oMadameC->AddObjectStateL(sMadameC04);
	CAObjPersonState* sMadameC05 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, R_OBJ_TALK_70_05);
	oMadameC->AddObjectStateL(sMadameC05);
	CAObjPersonState* sMadameC06 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, R_OBJ_TALK_70_06);
	sMadameC06->AddTalkActionL(TargetObj, EId_Obj_Inv_Branch, iChangeState, 1);
	oMadameC->AddObjectStateL(sMadameC06);
	CAObjPersonState* sMadameC07 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_70_07, R_OBJ_TALK_70_07);
	oMadameC->AddObjectStateL(sMadameC07);
	CAObjPersonState* sMadameC08 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, R_OBJ_TALK_70_08);
	sMadameC08->AddTalkActionL(TargetObj, EId_Obj_MadameC, iChangeState, 9);
	sMadameC08->AddTalkActionL(TargetObj, EId_Obj_UnconsciousMen, iChangeState, 1);
	oMadameC->AddObjectStateL(sMadameC08);
	CAObjPersonState* sMadameC09 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, R_OBJ_TALK_70_09);
	oMadameC->AddObjectStateL(sMadameC09);
	rWoods->AddObjectL(oMadameC);

	// 71: Cave
	CAObj* oCave = new (ELeave) CAObj(Useable, EId_Obj_Cave, R_OBJ_NAME_71_00, OBJ_INVISIBLE);
	CAObjUseableState* sCave00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_71_00, R_OBJ_USE_71_00);
	sCave00->AddUseActionL(TargetObj, EId_Obj_Inv_Candles, iChangeState, 2);
	oCave->AddObjectStateL(sCave00);
	CAObjUseableState* sCave01 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_71_01, R_OBJ_USE_71_00);
	oCave->AddObjectStateL(sCave01);
	CAObjUseableState* sCave02 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_71_02, R_OBJ_USE_71_02);
	oCave->AddObjectStateL(sCave02);
	rWoods->AddObjectL(oCave);

	// 72: Old tree
	CAObj* oOldTree = new (ELeave) CAObj(Useable, EId_Obj_OldTree, R_OBJ_NAME_72_00, OBJ_INVISIBLE);
	CAObjUseableState* sOldTree00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_72_00, R_OBJ_USE_72_00);
	sOldTree00->AddUseActionL(TargetObj, EId_Obj_OldTree, iChangeState, 1);
	sOldTree00->AddUseActionL(TargetObj, EId_Obj_Branch, iChangeVisibility, OBJ_VISIBLE);
	oOldTree->AddObjectStateL(sOldTree00);
	CAObjUseableState* sOldTree01 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, R_OBJ_USE_72_01);
	oOldTree->AddObjectStateL(sOldTree01);
	rWoods->AddObjectL(oOldTree);

	// 73: Branch
	CAObj* oBranch = new (ELeave) CAObj(Takeable, EId_Obj_Branch, R_OBJ_NAME_73_00, OBJ_INVISIBLE);
	CAObjTakeableState* sBranch00 = new (ELeave) CAObjTakeableState(R_OBJ_LOOK_73_00, R_OBJ_TAKE_73_00, EId_Obj_Inv_Branch, NO_TEXT);
	sBranch00->AddTakeActionL(TargetObj, EId_Obj_MadameC, iChangeState, INC_STATE);
	oBranch->AddObjectStateL(sBranch00);
	rWoods->AddObjectL(oBranch);
	
	// 74: Bush
	CAObj* oBush = new (ELeave) CAObj(Useable, EId_Obj_Bush, R_OBJ_NAME_74_00, OBJ_INVISIBLE);
	CAObjUseableState* sBush00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_74_00, R_OBJ_USE_74_00);
	oBush->AddObjectStateL(sBush00);
	CAObjUseableState* sBush01 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, STARTING_CUTSCENE);
	sBush01->AddUseActionL(TargetObj, EId_Obj_HoodedMen, iChangeVisibility, OBJ_VISIBLE);
	sBush01->AddUseActionL(TargetObj, EId_Obj_MadameC, iChangeState, 5);
	sBush01->AddUseActionL(TargetObj, EId_Obj_Bush, iChangeState, 2);
	sBush01->AddUseActionL(TargetCutscene, EId_Cut_U_TrapInWood, iStartCutscene, 0);
	oBush->AddObjectStateL(sBush01);
	CAObjUseableState* sBush02 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, R_OBJ_USE_74_02);
	oBush->AddObjectStateL(sBush02);
	rWoods->AddObjectL(oBush);

	// 75: Hooded men
	CAObj* oHoodedMen = new (ELeave) CAObj(Useable, EId_Obj_HoodedMen, R_OBJ_NAME_75_00, OBJ_INVISIBLE);
	CAObjUseableState* sHoodedMen00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_75_00, R_OBJ_USE_75_00);
	sHoodedMen00->AddLookActionL(TargetObj, EId_Obj_HoodedMen, iChangeState, 1);
	sHoodedMen00->AddLookActionL(TargetObj, EId_Obj_MadameC, iChangeState, 6);
	oHoodedMen->AddObjectStateL(sHoodedMen00);
	CAObjUseableState* sHoodedMen01 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_75_01, R_OBJ_USE_75_00);
	oHoodedMen->AddObjectStateL(sHoodedMen01);
	rWoods->AddObjectL(oHoodedMen);

	// 76: Unconscious Men
	CAObj* oUnconsciousMen = new (ELeave) CAObj(Useable, EId_Obj_UnconsciousMen, R_OBJ_NAME_76_00, OBJ_INVISIBLE);
	CAObjUseableState* sUnconsciousMen00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_76_00, R_OBJ_USE_76_00);
	sUnconsciousMen00->AddUseActionL(TargetObj, EId_Obj_MadameC, iChangeState, 8);
	oUnconsciousMen->AddObjectStateL(sUnconsciousMen00);
	CAObjUseableState* sUnconsciousMen01 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, R_OBJ_USE_76_01);
	sUnconsciousMen01->AddUseActionL(TargetObj, EId_Obj_UnconsciousMen, iChangeState, 2);
	sUnconsciousMen01->AddUseActionL(TargetObj, EId_Obj_Cape, iChangeVisibility, OBJ_VISIBLE);
	oUnconsciousMen->AddObjectStateL(sUnconsciousMen01);
	CAObjUseableState* sUnconsciousMen02 = new (ELeave) CAObjUseableState(TAKE_FROM_PREV, R_OBJ_USE_76_02);
	oUnconsciousMen->AddObjectStateL(sUnconsciousMen02);
	rWoods->AddObjectL(oUnconsciousMen);

	// 77: Cape
	CAObj* oCape = new (ELeave) CAObj(Takeable, EId_Obj_Cape, R_OBJ_NAME_77_00, OBJ_INVISIBLE);
	CAObjTakeableState* sCape00 = new (ELeave) CAObjTakeableState(R_OBJ_LOOK_77_00, R_OBJ_TAKE_77_00, NO_OBJ, NO_TEXT);
	oCape->AddObjectStateL(sCape00);
	CAObjTakeableState* sCape01 = new (ELeave) CAObjTakeableState(TAKE_FROM_PREV, R_OBJ_TAKE_77_01, NO_OBJ, NO_TEXT);
	sCape01->AddTakeActionL(TargetObj, EId_Obj_Cape, iChangeVisibility, OBJ_INVISIBLE);
	sCape01->AddTakeActionL(TargetRoom, EId_Room_Bureau, iChangeState, 10);
	sCape01->AddTakeActionL(TargetRoom, EId_Room_Bar, iChangeState, 9);
	sCape01->AddTakeActionL(TargetRoom, EId_Room_Firm, iChangeState, 9);
	sCape01->AddTakeActionL(TargetRoom, EId_Room_Castle, iChangeState, 6);
	sCape01->AddTakeActionL(TargetRoom, EId_Room_Castle, iChangeNameResId, R_ROOM_NAME_04_01);
	sCape01->AddTakeActionL(TargetRoom, EId_Room_Cellar, iChangeState, 4);
	sCape01->AddTakeActionL(TargetRoom, EId_Room_Wood, iChangeState, 3);
	sCape01->AddTakeActionL(TargetObj, EId_Obj_Woods, iChangeVisibility, OBJ_INVISIBLE);
	sCape01->AddTakeActionL(TargetObj, EId_Obj_BrawnyMan, iChangeVisibility, OBJ_VISIBLE);
	sCape01->AddTakeActionL(TargetObj, EId_Obj_MadameB, iChangeState, 9);
	sCape01->AddTakeActionL(TargetObj, EId_Obj_MadameE, iChangeVisibility, OBJ_VISIBLE);
	sCape01->AddTakeActionL(TargetObj, EId_Obj_CastleDoor, iChangeState, 4);
	sCape01->AddTakeActionL(TargetObj, EId_Obj_CastleDoor, iChangeVisibility, OBJ_VISIBLE);
	oCape->AddObjectStateL(sCape01);
	rWoods->AddObjectL(oCape);

	// 78: Brawny Man (Castle)
	CAObj* oBrawnyMan = new (ELeave) CAObj(Person, EId_Obj_BrawnyMan, R_OBJ_NAME_78_00, OBJ_INVISIBLE);
	CAObjPersonState* sBrawnyMan00 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_78_00, R_OBJ_TALK_78_00);
	sBrawnyMan00->AddTalkActionL(TargetObj, EId_Obj_BrawnyMan, iChangeState, 1);
	sBrawnyMan00->AddTalkActionL(TargetObj, EId_Obj_CastleDoor, iChangeState, 5);
	oBrawnyMan->AddObjectStateL(sBrawnyMan00);
	CAObjPersonState* sBrawnyMan01 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_78_01, R_OBJ_TALK_78_01);
	oBrawnyMan->AddObjectStateL(sBrawnyMan01);
	rCastle->AddObjectL(oBrawnyMan);

	// 79: Order members
	CAObj* oOrderMembers = new (ELeave) CAObj(NonInteractive, EId_Obj_OrderMembers, R_OBJ_NAME_79_00, OBJ_INVISIBLE);
	CAObjState* sOrderMembers00 = new (ELeave) CAObjState(R_OBJ_LOOK_79_00);
	sOrderMembers00->AddLookActionL(TargetObj, EId_Obj_SophiesSister, iChangeVisibility, OBJ_VISIBLE);
	oOrderMembers->AddObjectStateL(sOrderMembers00);
	CAObjState* sOrderMembers01 = new (ELeave) CAObjState(R_OBJ_LOOK_79_01);
	oOrderMembers->AddObjectStateL(sOrderMembers01);
	rCellar->AddObjectL(oOrderMembers);

	// 80: Sophie's sister
	CAObj* oSophiesSister = new (ELeave) CAObj(Person, EId_Obj_SophiesSister, R_OBJ_NAME_80_00, OBJ_INVISIBLE);
	CAObjPersonState* sSophiesSister00 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_80_00, R_OBJ_TALK_80_00);
	sSophiesSister00->AddLookActionL(TargetObj, EId_Obj_BrawnyManB, iChangeState, INC_STATE);
	sSophiesSister00->AddLookActionL(TargetObj, EId_Obj_SophiesSister, iChangeState, 1);
	oSophiesSister->AddObjectStateL(sSophiesSister00);
	CAObjPersonState* sSophiesSister01 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_80_01, TAKE_FROM_PREV);
	oSophiesSister->AddObjectStateL(sSophiesSister01);
	CAObjPersonState* sSophiesSister02 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_80_02, R_OBJ_TALK_80_02);
	sSophiesSister02->AddTalkActionL(TargetObj, EId_Obj_SophiesSister, iChangeState, 3);
	sSophiesSister02->AddTalkActionL(TargetObj, EId_Obj_MadameE, iChangeState, 1);
	sSophiesSister02->AddTalkActionL(TargetObj, EId_Obj_Policeman, iChangeVisibility, OBJ_VISIBLE);
	sSophiesSister02->AddTalkActionL(TargetObj, EId_Obj_Barmaid, iChangeState, 6);
	sSophiesSister02->AddTalkActionL(TargetObj, EId_Obj_Madame, iChangeState, 4);
	sSophiesSister02->AddTalkActionL(TargetObj, EId_Obj_Madame, iChangeVisibility, OBJ_VISIBLE);
	sSophiesSister02->AddTalkActionL(TargetObj, EId_Obj_Table, iChangeVisibility, OBJ_INVISIBLE);
	sSophiesSister02->AddTalkActionL(TargetRoom, EId_Room_Bureau, iChangeState, 10);
	sSophiesSister02->AddTalkActionL(TargetRoom, EId_Room_Bar, iChangeState, 10);
	sSophiesSister02->AddTalkActionL(TargetRoom, EId_Room_Firm, iChangeState, 10);
	sSophiesSister02->AddTalkActionL(TargetRoom, EId_Room_Castle, iChangeState, 8);
	sSophiesSister02->AddTalkActionL(TargetRoom, EId_Room_Cellar, iChangeState, 6);
	sSophiesSister02->AddTalkActionL(TargetRoom, EId_Room_Wood, iChangeState, 5);
	// TODO: Activate location change
	oSophiesSister->AddObjectStateL(sSophiesSister02);
	CAObjPersonState* sSophiesSister03 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_80_03, R_OBJ_TALK_80_03);
	oSophiesSister->AddObjectStateL(sSophiesSister03);
	rCellar->AddObjectL(oSophiesSister);

	// 81: Altar
	CAObj* oAltar = new (ELeave) CAObj(NonInteractive, EId_Obj_Altar, R_OBJ_NAME_81_00, OBJ_INVISIBLE);
	CAObjState* sAltar00 = new (ELeave) CAObjState(R_OBJ_LOOK_81_00);
	sAltar00->AddLookActionL(TargetObj, EId_Obj_Altar, iChangeState, 1);
	sAltar00->AddLookActionL(TargetObj, EId_Obj_Mug, iChangeVisibility, OBJ_VISIBLE);
	sAltar00->AddLookActionL(TargetObj, EId_Obj_Bowl, iChangeVisibility, OBJ_VISIBLE);
	sAltar00->AddLookActionL(TargetObj, EId_Obj_BrawnyManB, iChangeState, INC_STATE);
	oAltar->AddObjectStateL(sAltar00);
	CAObjState* sAltar01 = new (ELeave) CAObjState(R_OBJ_LOOK_81_01);
	oAltar->AddObjectStateL(sAltar01);
	rCellar->AddObjectL(oAltar);

	// 82: Mug
	CAObj* oMug = new (ELeave) CAObj(Takeable, EId_Obj_Mug, R_OBJ_NAME_82_00, OBJ_INVISIBLE);
	CAObjTakeableState* sMug00 = new (ELeave) CAObjTakeableState(R_OBJ_LOOK_82_00, NO_TEXT, NO_OBJ, NO_TEXT);
	oMug->AddObjectStateL(sMug00);
	CAObjTakeableState* sMug01 = new (ELeave) CAObjTakeableState(TAKE_FROM_PREV, R_OBJ_TAKE_82_01, EId_Obj_Inv_Mug, NO_TEXT);
	oMug->AddObjectStateL(sMug01);
	rCellar->AddObjectL(oMug);

	// 83: Bowl
	CAObj* oBowl = new (ELeave) CAObj(Useable, EId_Obj_Bowl, R_OBJ_NAME_83_00, OBJ_INVISIBLE);
	CAObjUseableState* sBowl00 = new (ELeave) CAObjUseableState(R_OBJ_LOOK_83_00, NO_TEXT);
	oBowl->AddObjectStateL(sBowl00);
	rCellar->AddObjectL(oBowl);

	// 84: Pentagram
	CAObj* oPentagram = new (ELeave) CAObj(NonInteractive, EId_Obj_Pentagram, R_OBJ_NAME_84_00, OBJ_INVISIBLE);
	CAObjState* sPentagram00 = new (ELeave) CAObjState(R_OBJ_LOOK_84_00);
	oPentagram->AddObjectStateL(sPentagram00);
	rCellar->AddObjectL(oPentagram);

	// 85: Policeman
	CAObj* oPoliceman = new (ELeave) CAObj(Person, EId_Obj_Policeman, R_OBJ_NAME_85_00, OBJ_INVISIBLE);
	CAObjPersonState* sPoliceman00 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_85_00, STARTING_CUTSCENE);
	sPoliceman00->AddTalkActionL(TargetObj, EId_Obj_Policeman, iChangeState, 1);
	sPoliceman00->AddTalkActionL(TargetObj, EId_Obj_Barmaid, iChangeState, 7);
	sPoliceman00->AddTalkActionL(TargetObj, EId_Obj_Madame, iChangeState, 5);
	sPoliceman00->AddTalkActionL(TargetObj, EId_Obj_MadameB, iChangeVisibility, OBJ_INVISIBLE);
	sPoliceman00->AddTalkActionL(TargetObj, EId_Obj_MadameC, iChangeVisibility, OBJ_INVISIBLE);
	sPoliceman00->AddTalkActionL(TargetObj, EId_Obj_MadameD, iChangeVisibility, OBJ_VISIBLE);
	sPoliceman00->AddTalkActionL(TargetObj, EId_Obj_Altar, iChangeVisibility, OBJ_INVISIBLE);
	sPoliceman00->AddTalkActionL(TargetObj, EId_Obj_Pentagram, iChangeVisibility, OBJ_INVISIBLE);
	sPoliceman00->AddTalkActionL(TargetObj, EId_Obj_OrderMembers, iChangeVisibility, OBJ_INVISIBLE);
	sPoliceman00->AddTalkActionL(TargetObj, EId_Obj_SophiesSister, iChangeVisibility, OBJ_INVISIBLE);
	sPoliceman00->AddTalkActionL(TargetRoom, EId_Room_Bureau, iChangeState, 11);
	sPoliceman00->AddTalkActionL(TargetRoom, EId_Room_Bar, iChangeState, 11);
	sPoliceman00->AddTalkActionL(TargetRoom, EId_Room_Firm, iChangeState, 11);
	sPoliceman00->AddTalkActionL(TargetRoom, EId_Room_Castle, iChangeState, 9);
	sPoliceman00->AddTalkActionL(TargetRoom, EId_Room_Castle, iChangeNameResId, R_ROOM_NAME_04_00);
	sPoliceman00->AddTalkActionL(TargetRoom, EId_Room_Wood, iChangeState, 6);
	sPoliceman00->AddTalkActionL(TargetCutscene, EId_Cut_T_Mark, iStartCutscene, 0);
	oPoliceman->AddObjectStateL(sPoliceman00);
	CAObjPersonState* sPoliceman01 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_85_01, R_OBJ_TALK_85_01);
	oPoliceman->AddObjectStateL(sPoliceman01);
	rBar->AddObjectL(oPoliceman);

	// 86: Madame D (Detective bureau)
	CAObj* oMadameD = new (ELeave) CAObj(Person, EId_Obj_MadameD, R_OBJ_NAME_86_00, OBJ_INVISIBLE);
	CAObjPersonState* sMadameD00 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_86_00, STARTING_CUTSCENE);
	sMadameD00->AddTalkActionL(TargetCutscene, EId_Cut_T_Gameover, iStartCutscene, 0);
	oMadameD->AddObjectStateL(sMadameD00);
	rBureau->AddObjectL(oMadameD);

	// 87: Madame E (Castle)
	CAObj* oMadameE = new (ELeave) CAObj(Person, EId_Obj_MadameE, R_OBJ_NAME_55_00, OBJ_INVISIBLE);
	CAObjPersonState* sMadameE00 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_55_09, R_OBJ_TALK_55_09);
	oMadameE->AddObjectStateL(sMadameE00);
	rCastle->AddObjectL(oMadameE);

	// 88: Brawny Man B (Ritual chamber)
	CAObj* oBrawnyManB = new (ELeave) CAObj(Person, EId_Obj_BrawnyManB, R_OBJ_NAME_78_00, OBJ_INVISIBLE);
	CAObjPersonState* sBrawnyManB00 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_88_00, R_OBJ_TALK_88_00);
	oBrawnyManB->AddObjectStateL(sBrawnyManB00);
	CAObjPersonState* sBrawnyManB01 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, TAKE_FROM_PREV);
	oBrawnyManB->AddObjectStateL(sBrawnyManB01);
	CAObjPersonState* sBrawnyManB02 = new (ELeave) CAObjPersonState(TAKE_FROM_PREV, STARTING_CUTSCENE);
	sBrawnyManB02->AddTalkActionL(TargetObj, EId_Obj_BrawnyManB, iChangeState, 3);
	sBrawnyManB02->AddTalkActionL(TargetObj, EId_Obj_Mug, iChangeState, 1);
	sBrawnyManB02->AddTalkActionL(TargetCutscene, EId_Cut_T_RitualPreparation, iStartCutscene, 0);
	oBrawnyManB->AddObjectStateL(sBrawnyManB02);
	CAObjPersonState* sBrawnyManB03 = new (ELeave) CAObjPersonState(R_OBJ_LOOK_88_03, R_OBJ_TALK_88_03);
	oBrawnyManB->AddObjectStateL(sBrawnyManB03);
	rCellar->AddObjectL(oBrawnyManB);

	// --- Finalize
	// Send world back
	aWorld.Finalize();
}


//------------------------------------------------------------------------------
void CJourney2Story::CreateInventoryL(CAInventory& aInventory)
{
	// --- Inventory objects
	// 1004: Torch - Inventory
#if defined(__WINS__)
	CAObj* oiTorch = new (ELeave) CAObj(Inventory, EId_Obj_Inv_Torch, R_OBJ_NAME_04_00, OBJ_VISIBLE);	// DEBUG
#else
	CAObj* oiTorch = new (ELeave) CAObj(Inventory, EId_Obj_Inv_Torch, R_OBJ_NAME_04_00, OBJ_INVISIBLE);
#endif
	CAObjInventoryState* siTorch00 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_04_00, R_OBJ_USE_1004_00, R_OBJ_USEFAIL_1004_00, EId_Room_Firm, EFalse);
	siTorch00->AddUseWithInfoL(EId_Obj_Inv_Revolver, R_OBJ_USEWITH_1004_1005_00, EFalse);
	siTorch00->AddUseWithInfoL(EId_Obj_Inv_TestTube, R_OBJ_USEWITH_1004_1023_00, EFalse);
	siTorch00->AddUseWithInfoL(EId_Obj_TestTube, R_OBJ_USEWITH_1004_1023_00, EFalse);
	siTorch00->AddUseWithInfoL(EId_Obj_SmallWindow, R_OBJ_USEWITH_1004_36_00, EFalse);
	oiTorch->AddObjectStateL(siTorch00);
	CAObjInventoryState* siTorch01 = new (ELeave) CAObjInventoryState(TAKE_FROM_PREV, R_OBJ_USE_1004_01, TAKE_FROM_PREV, EId_Room_Firm, EFalse);
	siTorch01->AddUseActionL(TargetRoom, EId_Room_Firm, iChangeState, 5);
	siTorch01->AddUseActionL(TargetObj, EId_Obj_Desk, iChangeState, 1);
	siTorch01->AddUseActionL(TargetObj, EId_Obj_Picture, iChangeVisibility, OBJ_VISIBLE);
	siTorch01->AddUseActionL(TargetObj, EId_Obj_Inv_Torch, iChangeState, 4);
	oiTorch->AddObjectStateL(siTorch01);
	CAObjInventoryState* siTorch02 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_1004_02, R_OBJ_USE_1004_02, R_OBJ_USE_1004_02, EId_Room_Firm, EFalse);
	oiTorch->AddObjectStateL(siTorch02);
	CAObjInventoryState* siTorch03 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_04_00, R_OBJ_USE_1004_03, R_OBJ_USEFAIL_1004_00, EId_Room_Firm, EFalse);
	siTorch03->AddUseActionL(TargetRoom, EId_Room_Firm, iChangeState, 5);
	siTorch03->AddUseActionL(TargetObj, EId_Obj_Desk, iChangeState, 1);
	siTorch03->AddUseActionL(TargetObj, EId_Obj_OfficeTelephone, iChangeVisibility, OBJ_VISIBLE);
	siTorch03->AddUseActionL(TargetObj, EId_Obj_OfficeDrawer, iChangeVisibility, OBJ_VISIBLE);
	siTorch03->AddUseActionL(TargetObj, EId_Obj_OpenedPicture, iChangeVisibility, OBJ_VISIBLE);
	// ?? siTorch03->AddUseActionL(TargetObj, EId_Obj_Inv_RemoteControl, iChangeState, 4);
	oiTorch->AddObjectStateL(siTorch03);
	CAObjInventoryState* siTorch04 = new (ELeave) CAObjInventoryState(TAKE_FROM_PREV, R_OBJ_USE_1004_04, TAKE_FROM_PREV, EId_Room_Firm, EFalse);
	siTorch04->AddUseWithInfoL(EId_Obj_Inv_RemoteControl, R_OBJ_USEWITH_1004_1029_04, ETrue);
	siTorch04->AddUseWithInfoL(EId_Obj_LightBarrierReceiver, R_OBJ_USEWITH_1004_64_04, EFalse);
	siTorch04->AddUseWithActionL(TargetRoom, EId_Room_Firm, iChangeState, 4);
	siTorch04->AddUseWithActionL(TargetObj, EId_Obj_Picture, iChangeVisibility, OBJ_INVISIBLE);
	siTorch04->AddUseWithActionL(TargetObj, EId_Obj_OfficeTelephone, iChangeVisibility, OBJ_INVISIBLE);
	siTorch04->AddUseWithActionL(TargetObj, EId_Obj_OfficeDrawer, iChangeVisibility, OBJ_INVISIBLE);
	siTorch04->AddUseWithActionL(TargetObj, EId_Obj_Desk, iChangeState, 0);
	siTorch04->AddUseWithActionL(TargetObj, EId_Obj_Inv_RemoteControl, iChangeState, 1);
	siTorch04->AddUseWithActionL(TargetObj, EId_Obj_Inv_Torch, iChangeState, 2);
	oiTorch->AddObjectStateL(siTorch04);
	CAObjInventoryState* siTorch05 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_04_00, R_OBJ_USE_1004_00, R_OBJ_USEFAIL_1004_00, EId_Room_Firm, EFalse);
	siTorch05->AddUseWithInfoL(EId_Obj_LightBarrierReceiver, R_OBJ_USEWITH_1004_64_05, EFalse);
	oiTorch->AddObjectStateL(siTorch05);
	CAObjInventoryState* siTorch06 = new (ELeave) CAObjInventoryState(TAKE_FROM_PREV, R_OBJ_USE_1004_00, R_OBJ_USEFAIL_1004_00, EId_Room_Firm, ETrue);
	siTorch06->AddUseWithInfoL(EId_Obj_LightBarrierReceiver, STARTING_CUTSCENE, ETrue);
	siTorch06->AddUseWithActionL(TargetObj, EId_Obj_KitchenDoor, iChangeState, 2);
	siTorch06->AddUseWithActionL(TargetObj, EId_Obj_StoneTable, iChangeVisibility, OBJ_INVISIBLE);
	siTorch06->AddUseWithActionL(TargetObj, EId_Obj_SmallTable, iChangeVisibility, OBJ_INVISIBLE);
	siTorch06->AddUseWithActionL(TargetObj, EId_Obj_CrossPendantB, iChangeVisibility, OBJ_INVISIBLE);
	siTorch06->AddUseWithActionL(TargetObj, EId_Obj_LightBarrierLamp, iChangeVisibility, OBJ_INVISIBLE);
	siTorch06->AddUseWithActionL(TargetObj, EId_Obj_LightBarrierReceiver, iChangeVisibility, OBJ_INVISIBLE);
	siTorch06->AddUseWithActionL(TargetObj, EId_Obj_MadameB, iChangeState, 6);
	siTorch06->AddUseWithActionL(TargetObj, EId_Obj_ServiceLift, iChangeState, 6);
	siTorch06->AddUseWithActionL(TargetObj, EId_Obj_LiftControl, iChangeState, 3);
	siTorch06->AddUseWithActionL(TargetObj, EId_Obj_KitchenDoor, iChangeState, 1);
	siTorch06->AddUseWithActionL(TargetRoom, EId_Room_Cellar, iChangeState, 2);
	siTorch06->AddUseWithActionL(TargetRoom, EId_Room_Cellar, iChangeNameResId, R_ROOM_NAME_05_02);
	siTorch06->AddUseWithActionL(TargetObj, EId_Obj_Inv_Pendant, iChangeVisibility, OBJ_VISIBLE);
	siTorch06->AddUseWithActionL(TargetObj, EId_Obj_DiningTable, iChangeVisibility, OBJ_VISIBLE);
	siTorch06->AddUseWithActionL(TargetObj, EId_Obj_Window, iChangeVisibility, OBJ_VISIBLE);
	siTorch06->AddUseWithActionL(TargetCutscene, EId_Cut_UW_ToDinnerRoom, iStartCutscene, 0);
	oiTorch->AddObjectStateL(siTorch06);
	aInventory.AddObjectL(oiTorch);

	// 1005: Revolver - Inventory
#if defined(__WINS__)
	CAObj* oiRevolver = new (ELeave) CAObj(Inventory, EId_Obj_Inv_Revolver, R_OBJ_NAME_05_00, OBJ_VISIBLE);	// DEBUG
#else
	CAObj* oiRevolver = new (ELeave) CAObj(Inventory, EId_Obj_Inv_Revolver, R_OBJ_NAME_05_00, OBJ_INVISIBLE);
#endif
	CAObjInventoryState* siRevolver00 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_05_00, NO_TEXT, R_OBJ_USEFAIL_1005_00, NO_ROOM, EFalse);
	siRevolver00->AddUseWithInfoL(EId_Obj_Barmaid, R_OBJ_USEWITH_1005_08_00, EFalse);
	siRevolver00->AddUseWithInfoL(EId_Obj_Madame, R_OBJ_USEWITH_1005_09_00, EFalse);
	siRevolver00->AddUseWithInfoL(EId_Obj_Door, R_OBJ_USEWITH_1005_14_00, EFalse);
	siRevolver00->AddUseWithInfoL(EId_Obj_Screws, R_OBJ_USEWITH_1005_20_00, EFalse);
	siRevolver00->AddUseWithInfoL(EId_Obj_Airduct, R_OBJ_USEWITH_1005_20_00, EFalse);
	siRevolver00->AddUseWithInfoL(EId_Obj_Inv_Torch, R_OBJ_USEWITH_1004_1005_00, EFalse);
	siRevolver00->AddUseWithInfoL(EId_Obj_SteelDoor, R_OBJ_USEWITH_1005_35_00, EFalse);
	siRevolver00->AddUseWithInfoL(EId_Obj_SmallWindow, R_OBJ_USEWITH_1005_36_00, EFalse);
	siRevolver00->AddUseWithInfoL(EId_Obj_Inv_TestTube, R_OBJ_USEWITH_1005_1023_00, ETrue);
	siRevolver00->AddUseWithActionL(TargetObj, EId_Obj_Inv_Revolver, iChangeState, 1);
	siRevolver00->AddUseWithActionL(TargetObj, EId_Obj_Inv_TestTube, iChangeNameResId, R_OBJ_NAME_1023_01);
	siRevolver00->AddUseWithActionL(TargetObj, EId_Obj_Inv_TestTube, iChangeState, 1);
	oiRevolver->AddObjectStateL(siRevolver00);
	CAObjInventoryState* siRevolver01 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_05_00, NO_TEXT, R_OBJ_USEFAIL_1005_00, NO_ROOM, EFalse);
	siRevolver01->AddUseWithInfoL(EId_Obj_Inv_TestTube, R_OBJ_USEWITH_1005_1023_01, EFalse);
	oiRevolver->AddObjectStateL(siRevolver01);
	aInventory.AddObjectL(oiRevolver);
	
	// 1006: Lock Pick - Inventory
#if defined(__WINS__)
	CAObj* oiLockPick = new (ELeave) CAObj(Inventory, EId_Obj_Inv_LockPick, R_OBJ_NAME_06_00, OBJ_VISIBLE);	// DEBUG
#else
	CAObj* oiLockPick = new (ELeave) CAObj(Inventory, EId_Obj_Inv_LockPick, R_OBJ_NAME_06_00, OBJ_INVISIBLE);
#endif
	CAObjInventoryState* siLockPick00 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_06_00, NO_TEXT, R_OBJ_USEFAIL_1006_00, NO_ROOM, EFalse);
	siLockPick00->AddUseWithInfoL(EId_Obj_Inv_Pendant, R_OBJ_USEWITH_1006_1007_00, EFalse);
	siLockPick00->AddUseWithInfoL(EId_Obj_Door, R_OBJ_USEWITH_1006_14_00, ETrue);
	siLockPick00->AddUseWithActionL(TargetObj, EId_Obj_Companylabel, iChangeVisibility, OBJ_INVISIBLE);
	siLockPick00->AddUseWithActionL(TargetObj, EId_Obj_Door, iChangeVisibility, OBJ_INVISIBLE);
	siLockPick00->AddUseWithActionL(TargetRoom, EId_Room_Firm, iChangeState, 1);
	siLockPick00->AddUseWithActionL(TargetRoom, EId_Room_Firm, iChangeNameResId, R_ROOM_NAME_03_01);
	siLockPick00->AddUseWithActionL(TargetObj, EId_Obj_CorridorEnd, iChangeVisibility, OBJ_VISIBLE);
	siLockPick00->AddUseWithActionL(TargetObj, EId_Obj_CorridorDoor1, iChangeVisibility, OBJ_VISIBLE);
	siLockPick00->AddUseWithActionL(TargetObj, EId_Obj_CorridorDoor2, iChangeVisibility, OBJ_VISIBLE);
	siLockPick00->AddUseWithActionL(TargetObj, EId_Obj_CorridorDoor3, iChangeVisibility, OBJ_VISIBLE);
	siLockPick00->AddUseWithActionL(TargetObj, EId_Obj_Inv_LockPick, iChangeState, 1);
	oiLockPick->AddObjectStateL(siLockPick00);
	CAObjInventoryState* siLockPick01 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_06_00, NO_TEXT, R_OBJ_USEFAIL_1006_00, NO_ROOM, EFalse);
	siLockPick01->AddUseWithInfoL(EId_Obj_Door, R_OBJ_USEWITH_1006_14_01, EFalse);
	siLockPick01->AddUseWithInfoL(EId_Obj_CorridorDoor1, R_OBJ_USEWITH_1006_16_01, EFalse);
	siLockPick01->AddUseWithInfoL(EId_Obj_CorridorDoor2, R_OBJ_USEWITH_1006_17_01, EFalse);
	siLockPick01->AddUseWithInfoL(EId_Obj_CorridorDoor3, R_OBJ_USEWITH_1006_17_01, EFalse);
	siLockPick01->AddUseWithInfoL(EId_Obj_Airduct, R_OBJ_USEWITH_1006_19_01, EFalse);
	siLockPick01->AddUseWithInfoL(EId_Obj_Screws, R_OBJ_USEWITH_1006_19_01, EFalse);
	siLockPick01->AddUseWithInfoL(EId_Obj_SteelDoor, R_OBJ_USEWITH_1006_35_01, EFalse);
	siLockPick01->AddUseWithInfoL(EId_Obj_Pond, R_OBJ_USEWITH_1006_50_01, EFalse);
	oiLockPick->AddObjectStateL(siLockPick01);
	CAObjInventoryState* siLockPick02 = new (ELeave) CAObjInventoryState(TAKE_FROM_PREV, NO_TEXT, R_OBJ_USEFAIL_1006_00, NO_ROOM, EFalse);
	siLockPick02->AddUseWithInfoL(EId_Obj_Pond, STARTING_CUTSCENE, ETrue);
	siLockPick02->AddUseWithActionL(TargetObj, EId_Obj_Inv_LockPick, iChangeVisibility, OBJ_INVISIBLE);
	siLockPick02->AddUseWithActionL(TargetObj, EId_Obj_CastleDoor, iChangeState, 2);
	siLockPick02->AddUseWithActionL(TargetObj, EId_Obj_Guards, iChangeState, 1);
	siLockPick02->AddUseWithActionL(TargetCutscene, EId_Cut_UW_ThrowLockPick, iStartCutscene, 0);
	oiLockPick->AddObjectStateL(siLockPick02);
	aInventory.AddObjectL(oiLockPick);

	// 1007: Cross Pendant - Inventory
#if defined(__WINS__)
	CAObj* oiPendant = new (ELeave) CAObj(Inventory, EId_Obj_Inv_Pendant, R_OBJ_NAME_07_00, OBJ_VISIBLE);	// DEBUG
#else
	CAObj* oiPendant = new (ELeave) CAObj(Inventory, EId_Obj_Inv_Pendant, R_OBJ_NAME_07_00, OBJ_INVISIBLE);
#endif
	CAObjInventoryState* siPendant00 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_07_00, NO_TEXT, NO_TEXT, NO_OBJ, EFalse);
	siPendant00->AddUseWithInfoL(EId_Obj_Telephone, R_OBJ_USEWITH_1007_01_00, EFalse);
	siPendant00->AddUseWithInfoL(EId_Obj_Drawer, R_OBJ_USEWITH_1007_11_00, EFalse);
	siPendant00->AddUseWithInfoL(EId_Obj_Barmaid, R_OBJ_USEWITH_1007_08_00, EFalse);
	siPendant00->AddUseWithInfoL(EId_Obj_Madame, R_OBJ_USEWITH_1007_09_00, EFalse);
	siPendant00->AddUseWithInfoL(EId_Obj_MadameB, R_OBJ_USEWITH_1007_09_01, EFalse);
	siPendant00->AddUseWithInfoL(EId_Obj_MadameC, R_OBJ_USEWITH_1007_09_01, EFalse);
	siPendant00->AddUseWithInfoL(EId_Obj_MadameE, R_OBJ_USEWITH_1007_09_01, EFalse);
	siPendant00->AddUseWithInfoL(EId_Obj_Airduct, R_OBJ_USEWITH_1007_19_00, EFalse);
	siPendant00->AddUseWithInfoL(EId_Obj_Screws, R_OBJ_USEWITH_1007_19_00, EFalse);
	siPendant00->AddUseWithInfoL(EId_Obj_Inv_Key, R_OBJ_USEWITH_1012_1007_00, EFalse);
	siPendant00->AddUseWithInfoL(EId_Obj_Inv_LockPick, R_OBJ_USEWITH_1006_1007_00, EFalse);
	siPendant00->AddUseWithInfoL(EId_Obj_Inv_Mug, R_OBJ_USEWITH_1007_1082_00, EFalse);
	oiPendant->AddObjectStateL(siPendant00);
	CAObjInventoryState* siPendant01 = new (ELeave) CAObjInventoryState(TAKE_FROM_PREV, NO_TEXT, NO_TEXT, NO_OBJ, EFalse);
	siPendant01->AddUseWithInfoL(EId_Obj_Madame, R_OBJ_USEWITH_1007_09_01, EFalse);
	siPendant01->AddUseWithInfoL(EId_Obj_MadameB, R_OBJ_USEWITH_1007_55_01, EFalse);
	oiPendant->AddObjectStateL(siPendant01);
	CAObjInventoryState* siPendant02 = new (ELeave) CAObjInventoryState(TAKE_FROM_PREV, NO_TEXT, NO_TEXT, NO_OBJ, ETrue);
	siPendant02->AddUseWithInfoL(EId_Obj_Bowl, STARTING_CUTSCENE, ETrue);
	siPendant02->AddUseWithActionL(TargetObj, EId_Obj_Bowl, iChangeVisibility, OBJ_INVISIBLE);
	siPendant02->AddUseWithActionL(TargetObj, EId_Obj_BrawnyManB, iChangeVisibility, OBJ_INVISIBLE);
	siPendant02->AddUseWithActionL(TargetObj, EId_Obj_OrderMembers, iChangeState, 1);
	siPendant02->AddUseWithActionL(TargetObj, EId_Obj_MadameB, iChangeState, 10);
	siPendant02->AddUseWithActionL(TargetCutscene, EId_Cut_UW_PendantInBowl, iStartCutscene, 0);
	oiPendant->AddObjectStateL(siPendant02);
	aInventory.AddObjectL(oiPendant);

	// 1012: Small key - Inventory
	CAObj* oiKey = new (ELeave) CAObj(Inventory, EId_Obj_Inv_Key, R_OBJ_NAME_12_00, OBJ_INVISIBLE);
	CAObjInventoryState* siKey00 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_1012_00, NO_TEXT, NO_TEXT, NO_OBJ, ETrue);
	siKey00->AddUseWithInfoL(EId_Obj_Drawer, R_OBJ_USEWITH_1012_11_00, ETrue);
	siKey00->AddUseWithInfoL(EId_Obj_Inv_Pendant, R_OBJ_USEWITH_1012_1007_00, EFalse);
	siKey00->AddUseWithActionL(TargetObj, EId_Obj_Torch, iChangeVisibility, OBJ_VISIBLE);
	siKey00->AddUseWithActionL(TargetObj, EId_Obj_Revolver, iChangeVisibility, OBJ_VISIBLE);
	siKey00->AddUseWithActionL(TargetObj, EId_Obj_LockPick, iChangeVisibility, OBJ_VISIBLE);
	siKey00->AddUseWithActionL(TargetObj, EId_Obj_Drawer, iChangeVisibility, OBJ_INVISIBLE);
	oiKey->AddObjectStateL(siKey00);
	aInventory.AddObjectL(oiKey);

	// 1023: Test Tube - Inventory
	CAObj* oiTestTube = new (ELeave) CAObj(Inventory, EId_Obj_Inv_TestTube, R_OBJ_NAME_23_00, OBJ_INVISIBLE);
	CAObjInventoryState* siTestTube00 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_23_00, NO_TEXT, R_OBJ_USEFAIL_1023_00, NO_ROOM, EFalse);
	siTestTube00->AddUseWithInfoL(EId_Obj_Screws, R_OBJ_USEWITH_1023_20_00, EFalse);
	oiTestTube->AddObjectStateL(siTestTube00);
	CAObjInventoryState* siTestTube01 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_1023_01, NO_TEXT, R_OBJ_USEFAIL_1023_01, NO_ROOM, EFalse);
	siTestTube01->AddUseWithInfoL(EId_Obj_Screws, R_OBJ_USEWITH_1023_20_01, ETrue);
	siTestTube01->AddUseWithActionL(TargetObj, EId_Obj_Inv_TestTube, iChangeVisibility, OBJ_INVISIBLE);
	siTestTube01->AddUseWithActionL(TargetObj, EId_Obj_Screws, iChangeVisibility, OBJ_INVISIBLE);
	siTestTube01->AddUseWithActionL(TargetObj, EId_Obj_Airduct, iChangeState, 2);
	oiTestTube->AddObjectStateL(siTestTube01);
	aInventory.AddObjectL(oiTestTube);

	// 1029: Remote control
	CAObj* oiRemoteControl = new (ELeave) CAObj(Inventory, EId_Obj_Inv_RemoteControl, R_OBJ_NAME_29_00, OBJ_INVISIBLE);
	CAObjInventoryState* siRemoteControl00 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_1029_00, R_OBJ_USE_1029_00, R_OBJ_USEFAIL_1029_00, EId_Room_Firm, EFalse);
	oiRemoteControl->AddObjectStateL(siRemoteControl00);
	CAObjInventoryState* siRemoteControl01 = new (ELeave) CAObjInventoryState(TAKE_FROM_PREV, R_OBJ_USE_1029_01, TAKE_FROM_PREV, EId_Room_Firm, EFalse);
	siRemoteControl01->AddUseActionL(TargetObj, EId_Obj_Inv_RemoteControl, iChangeState, 2);
	oiRemoteControl->AddObjectStateL(siRemoteControl01);
	CAObjInventoryState* siRemoteControl02 = new (ELeave) CAObjInventoryState(TAKE_FROM_PREV, R_OBJ_USE_1029_02, TAKE_FROM_PREV, EId_Room_Firm, ETrue);
	siRemoteControl02->AddUseWithInfoL(EId_Obj_Inv_Torch, R_OBJ_USEWITH_1029_1004_01, ETrue);
	siRemoteControl02->AddUseWithActionL(TargetObj, EId_Obj_Inv_Torch, iChangeState, 3);
	siRemoteControl02->AddUseWithActionL(TargetObj, EId_Obj_RemoteControl, iChangeState, 1);
	siRemoteControl02->AddUseWithActionL(TargetObj, EId_Obj_RemoteControl, iChangeVisibility, OBJ_VISIBLE);
	oiRemoteControl->AddObjectStateL(siRemoteControl02);
	aInventory.AddObjectL(oiRemoteControl);

	// 1033: Beer Mat
	CAObj* oiBeerMat = new (ELeave) CAObj(Inventory, EId_Obj_Inv_BeerMat, R_OBJ_NAME_33_00, OBJ_INVISIBLE);
	CAObjInventoryState* siBeerMat00 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_33_00, NO_TEXT, NO_TEXT, NO_ROOM, EFalse);
	siBeerMat00->AddUseWithInfoL(EId_Obj_Barmaid, R_OBJ_USEWITH_1033_08_00, EFalse);
	oiBeerMat->AddObjectStateL(siBeerMat00);
	aInventory.AddObjectL(oiBeerMat);

	// 1042: Water hose
	CAObj* oiWaterHose = new (ELeave) CAObj(Inventory, EId_Obj_Inv_WaterHose, R_OBJ_NAME_42_00, OBJ_INVISIBLE);
	CAObjInventoryState* siWaterHose00 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_42_00, NO_TEXT, NO_TEXT, NO_ROOM, EFalse);
	siWaterHose00->AddUseWithInfoL(EId_Obj_Faucet, R_OBJ_USEWITH_1042_41_00, ETrue);
	siWaterHose00->AddUseWithActionL(TargetObj, EId_Obj_Inv_WaterHose, iChangeState, 1);
	siWaterHose00->AddUseWithActionL(TargetObj, EId_Obj_Pipe, iChangeVisibility, OBJ_VISIBLE);
	siWaterHose00->AddUseWithInfoL(EId_Obj_SmallWindow, R_OBJ_USEWITH_1042_36_00, EFalse);
	oiWaterHose->AddObjectStateL(siWaterHose00);
	CAObjInventoryState* siWaterHose01 = new (ELeave) CAObjInventoryState(TAKE_FROM_PREV, NO_TEXT, NO_TEXT, NO_ROOM, EFalse);
	siWaterHose01->AddUseWithInfoL(EId_Obj_Faucet, R_OBJ_USEWITH_1042_41_01, EFalse);
	oiWaterHose->AddObjectStateL(siWaterHose01);
	CAObjInventoryState* siWaterHose02 = new (ELeave) CAObjInventoryState(TAKE_FROM_PREV, NO_TEXT, NO_TEXT, NO_ROOM, EFalse);
	siWaterHose02->AddUseWithInfoL(EId_Obj_SmallWindow, R_OBJ_USEWITH_1042_36_02, ETrue);
	siWaterHose02->AddUseWithActionL(TargetObj, EId_Obj_Inv_WaterHose, iChangeVisibility, OBJ_INVISIBLE);
	siWaterHose02->AddUseWithActionL(TargetObj, EId_Obj_Faucet, iChangeState, 2);
	oiWaterHose->AddObjectStateL(siWaterHose02);
	aInventory.AddObjectL(oiWaterHose);

	// 1043: Pipe
	CAObj* oiPipe = new (ELeave) CAObj(Inventory, EId_Obj_Inv_Pipe, R_OBJ_NAME_43_00, OBJ_INVISIBLE);
	CAObjInventoryState* siPipe00 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_1043_00, NO_TEXT, NO_TEXT, NO_ROOM, EFalse);
	siPipe00->AddUseWithInfoL(EId_Obj_Pond, R_OBJ_USEWITH_1043_50_00, EFalse);
	siPipe00->AddUseWithInfoL(EId_Obj_MadameB, R_OBJ_USEWITH_1043_55_00, EFalse);
	siPipe00->AddUseWithInfoL(EId_Obj_SmallWindow, R_OBJ_USEWITH_1043_36_00, ETrue);
	siPipe00->AddUseWithActionL(TargetObj, EId_Obj_Inv_Pipe, iChangeState, 1);
	siPipe00->AddUseWithActionL(TargetObj, EId_Obj_SmallWindow, iChangeState, 1);
	siPipe00->AddUseWithActionL(TargetObj, EId_Obj_Inv_WaterHose, iChangeState, 2);
	oiPipe->AddObjectStateL(siPipe00);
	CAObjInventoryState* siPipe01 = new (ELeave) CAObjInventoryState(TAKE_FROM_PREV, NO_TEXT, NO_TEXT, NO_ROOM, EFalse);
	siPipe01->AddUseWithInfoL(EId_Obj_SmallWindow, R_OBJ_USEWITH_1043_36_01, EFalse);
	siPipe01->AddUseWithInfoL(EId_Obj_LightBarrierReceiver, R_OBJ_USEWITH_1043_64_01, EFalse);
	siPipe01->AddUseWithInfoL(EId_Obj_LightBarrierLamp, R_OBJ_USEWITH_1043_63_01, ETrue);
	siPipe01->AddUseWithActionL(TargetObj, EId_Obj_Inv_Pipe, iChangeState, 2);
	siPipe01->AddUseWithActionL(TargetObj, EId_Obj_LightBarrierLamp, iChangeState, 1);
	siPipe01->AddUseWithActionL(TargetObj, EId_Obj_LightBarrierReceiver, iChangeState, 1);
	siPipe01->AddUseWithActionL(TargetObj, EId_Obj_MadameB, iChangeState, 4);
	oiPipe->AddObjectStateL(siPipe01);
	CAObjInventoryState* siPipe02 = new (ELeave) CAObjInventoryState(TAKE_FROM_PREV, NO_TEXT, NO_TEXT, NO_ROOM, EFalse);
	siPipe02->AddUseWithInfoL(EId_Obj_LightBarrierLamp, R_OBJ_USEWITH_1043_63_02, EFalse);
	oiPipe->AddObjectStateL(siPipe02);
	aInventory.AddObjectL(oiPipe);

	// 1056: Rope
	CAObj* oiRope = new (ELeave) CAObj(Inventory, EId_Obj_Inv_Rope, R_OBJ_NAME_1056_00, OBJ_INVISIBLE);
	CAObjInventoryState* siRope00 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_1056_00, R_OBJ_USE_1056_00, NO_TEXT, EId_Room_Cellar, EFalse);
	siRope00->AddUseWithInfoL(EId_Obj_Window, R_OBJ_USEWITH_1056_66_00, EFalse);
	siRope00->AddUseWithInfoL(EId_Obj_MadameB, R_OBJ_USEWITH_1056_55_00, EFalse);
	siRope00->AddUseWithInfoL(EId_Obj_MadameC, R_OBJ_USEWITH_1056_55_00, EFalse);
	siRope00->AddUseWithInfoL(EId_Obj_Cave, R_OBJ_USEWITH_1056_71_00, EFalse);
	siRope00->AddUseWithInfoL(EId_Obj_OldTree, R_OBJ_USEWITH_1056_72_00, EFalse);
	siRope00->AddUseWithInfoL(EId_Obj_StoneTable, R_OBJ_USEWITH_1056_54_00, ETrue);
	siRope00->AddUseWithActionL(TargetObj, EId_Obj_Rope, iChangeVisibility, OBJ_VISIBLE);
	siRope00->AddUseWithActionL(TargetObj, EId_Obj_SmallTable, iChangeVisibility, OBJ_VISIBLE);
	siRope00->AddUseWithActionL(TargetObj, EId_Obj_ServiceLift, iChangeVisibility, OBJ_VISIBLE);
	siRope00->AddUseWithActionL(TargetObj, EId_Obj_Inv_Rope, iChangeVisibility, OBJ_INVISIBLE);
	siRope00->AddUseWithActionL(TargetObj, EId_Obj_StoneTable, iChangeState, 1);
	siRope00->AddUseWithActionL(TargetObj, EId_Obj_KitchenDoor, iChangeState, 1);
	oiRope->AddObjectStateL(siRope00);
	CAObjInventoryState* siRope01 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_1056_01, NO_TEXT, R_OBJ_USE_1056_01, NO_ROOM, ETrue);
	siRope01->AddUseWithInfoL(EId_Obj_StoneTable, R_OBJ_USEWITH_1056_54_01, EFalse);
	siRope01->AddUseWithInfoL(EId_Obj_UnconsciousMen, R_OBJ_USEWITH_1056_76_01, ETrue);
	siRope01->AddUseWithActionL(TargetObj, EId_Obj_Cape, iChangeState, 1);
	oiRope->AddObjectStateL(siRope01);
	aInventory.AddObjectL(oiRope);

	// 1067: Matchbox
	CAObj* oiMatchbox = new (ELeave) CAObj(Inventory, EId_Obj_Inv_Matchbox, R_OBJ_NAME_67_00, OBJ_INVISIBLE);
	CAObjInventoryState* siMatchbox00 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_67_00, NO_TEXT, R_OBJ_USEFAIL_1067_00, NO_ROOM, EFalse);
	siMatchbox00->AddUseWithInfoL(EId_Obj_Window, R_OBJ_USEWITH_1067_66_00, EFalse);
	siMatchbox00->AddUseWithInfoL(EId_Obj_KitchenDoor, R_OBJ_USEWITH_1067_66_00, EFalse);
	siMatchbox00->AddUseWithInfoL(EId_Obj_Candlestick, R_OBJ_USEWITH_1067_1069_00, EFalse);
	siMatchbox00->AddUseWithInfoL(EId_Obj_Inv_Candlestick, R_OBJ_USEWITH_1067_1069_00, EFalse);
	siMatchbox00->AddUseWithInfoL(EId_Obj_Inv_Candles, R_OBJ_USEWITH_1067_1069_00, EFalse);
	oiMatchbox->AddObjectStateL(siMatchbox00);
	CAObjInventoryState* siMatchbox01 = new (ELeave) CAObjInventoryState(TAKE_FROM_PREV, NO_TEXT, R_OBJ_USEFAIL_1067_00, NO_ROOM, ETrue);
	siMatchbox01->AddUseWithInfoL(EId_Obj_Inv_Candles, R_OBJ_USEWITH_1067_1069_01, ETrue);
	siMatchbox01->AddUseWithActionL(TargetObj, EId_Obj_Inv_Candles, iChangeState, 1);
	siMatchbox01->AddUseWithActionL(TargetRoom, EId_Room_Wood, iChangeState, 1);
	siMatchbox01->AddUseWithActionL(TargetObj, EId_Obj_Cave, iChangeVisibility, OBJ_VISIBLE);
	siMatchbox01->AddUseWithActionL(TargetObj, EId_Obj_OldTree, iChangeVisibility, OBJ_VISIBLE);
	siMatchbox01->AddUseWithActionL(TargetObj, EId_Obj_Bush, iChangeVisibility, OBJ_VISIBLE);
	oiMatchbox->AddObjectStateL(siMatchbox01);
	aInventory.AddObjectL(oiMatchbox);

	// 1068: Candlestick
	CAObj* oiCandlestick = new (ELeave) CAObj(Inventory, EId_Obj_Inv_Candlestick, R_OBJ_NAME_68_00, OBJ_INVISIBLE);
	CAObjInventoryState* siCandlestick00 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_68_00, R_OBJ_USE_1068_00, NO_TEXT, EId_Room_Cellar, EFalse);
	siCandlestick00->AddUseWithInfoL(EId_Obj_Window, R_OBJ_USEWITH_1068_66_00, EFalse);
	oiCandlestick->AddObjectStateL(siCandlestick00);
	CAObjInventoryState* siCandlestick01 = new (ELeave) CAObjInventoryState(TAKE_FROM_PREV, R_OBJ_USE_1068_01, NO_TEXT, EId_Room_Cellar, EFalse);
	siCandlestick01->AddUseActionL(TargetObj, EId_Obj_Inv_Candles, iChangeVisibility, OBJ_VISIBLE);
	siCandlestick01->AddUseActionL(TargetObj, EId_Obj_Inv_Candlestick, iChangeState, 2);
	oiCandlestick->AddObjectStateL(siCandlestick01);
	CAObjInventoryState* siCandlestick02 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_1068_02, NO_TEXT, NO_TEXT, NO_ROOM, ETrue);
	siCandlestick02->AddUseWithInfoL(EId_Obj_Window, R_OBJ_USEWITH_1068_66_02, ETrue);
	siCandlestick02->AddUseWithActionL(TargetObj, EId_Obj_Window, iChangeState, 1);
	oiCandlestick->AddObjectStateL(siCandlestick02);
	aInventory.AddObjectL(oiCandlestick);

	// 1069: Candles
	CAObj* oiCandles = new (ELeave) CAObj(Inventory, EId_Obj_Inv_Candles, R_OBJ_NAME_1069_00, OBJ_INVISIBLE);
	CAObjInventoryState* siCandles00 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_1069_00, NO_TEXT, R_OBJ_USEFAIL_1069_00, NO_ROOM, EFalse);
	siCandles00->AddUseWithInfoL(EId_Obj_Cave, R_OBJ_USEWITH_1069_71_00, EFalse);
	oiCandles->AddObjectStateL(siCandles00);
	CAObjInventoryState* siCandles01 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_1069_01, NO_TEXT, TAKE_FROM_PREV, NO_ROOM, EFalse);
	oiCandles->AddObjectStateL(siCandles01);
	CAObjInventoryState* siCandles02 = new (ELeave) CAObjInventoryState(TAKE_FROM_PREV, NO_TEXT, TAKE_FROM_PREV, NO_ROOM, ETrue);
	siCandles02->AddUseWithInfoL(EId_Obj_Cave, R_OBJ_USEWITH_1069_71_02, ETrue);
	siCandles02->AddUseWithActionL(TargetObj, EId_Obj_MadameC, iChangeState, INC_STATE);
	siCandles02->AddUseWithActionL(TargetObj, EId_Obj_Cave, iChangeState, 1);
	oiCandles->AddObjectStateL(siCandles02);
	aInventory.AddObjectL(oiCandles);

	// 1073: Branch
	CAObj* oiBranch = new (ELeave) CAObj(Inventory, EId_Obj_Inv_Branch, R_OBJ_NAME_73_00, OBJ_INVISIBLE);
	CAObjInventoryState* siBranch00 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_73_00, NO_TEXT, NO_TEXT, NO_ROOM, EFalse);
	siBranch00->AddUseWithInfoL(EId_Obj_HoodedMen, R_OBJ_USEWITH_1073_75_00, EFalse);
	oiBranch->AddObjectStateL(siBranch00);
	CAObjInventoryState* siBranch01 = new (ELeave) CAObjInventoryState(TAKE_FROM_PREV, NO_TEXT, NO_TEXT, NO_ROOM, ETrue);
	siBranch01->AddUseWithInfoL(EId_Obj_HoodedMen, STARTING_CUTSCENE, ETrue);
	siBranch01->AddUseWithActionL(TargetObj, EId_Obj_MadameC, iChangeState, 7);
	siBranch01->AddUseWithActionL(TargetObj, EId_Obj_Cave, iChangeState, 2);
	siBranch01->AddUseWithActionL(TargetObj, EId_Obj_HoodedMen, iChangeVisibility, OBJ_INVISIBLE);
	siBranch01->AddUseWithActionL(TargetObj, EId_Obj_UnconsciousMen, iChangeVisibility, OBJ_VISIBLE);
	siBranch01->AddUseWithActionL(TargetRoom, EId_Room_Castle, iChangeState, 5);
	siBranch01->AddUseWithActionL(TargetRoom, EId_Room_Wood, iChangeState, 2);
	siBranch01->AddUseWithActionL(TargetCutscene, EId_Cut_UW_SubduingPursuers, iStartCutscene, 0);
	oiBranch->AddObjectStateL(siBranch01);
	aInventory.AddObjectL(oiBranch);

	// 1082: Mug
	CAObj* oiMug = new (ELeave) CAObj(Inventory, EId_Obj_Inv_Mug, R_OBJ_NAME_82_00, OBJ_INVISIBLE);
	CAObjInventoryState* siMug00 = new (ELeave) CAObjInventoryState(R_OBJ_LOOK_82_00, NO_TEXT, NO_TEXT, NO_ROOM, ETrue);
	siMug00->AddUseWithInfoL(EId_Obj_BrawnyManB, R_OBJ_USEWITH_1082_78_00, EFalse);
	siMug00->AddUseWithInfoL(EId_Obj_SophiesSister, R_OBJ_USEWITH_1082_78_00, EFalse);
	siMug00->AddUseWithInfoL(EId_Obj_MadameB, R_OBJ_USEWITH_1082_78_00, EFalse);
	siMug00->AddUseWithInfoL(EId_Obj_Bowl, R_OBJ_USEWITH_1082_83_00, ETrue);
	siMug00->AddUseWithActionL(TargetObj, EId_Obj_Inv_Pendant, iChangeState, 2);
	oiMug->AddObjectStateL(siMug00);
	aInventory.AddObjectL(oiMug);

}

