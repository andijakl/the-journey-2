/*
* ============================================================================
*  Name     : CJourney2Story from Journey2Story.h
*  Part of  : Journey
*  Created  : 04.05.2004 by Andreas Jakl
*  Description:
*     Prepares and stores the story text and information.
*  Version  : 1.00
*  Copyright: Schlabo Systems 2004
* ============================================================================
*/

#ifndef __JOURNEY2STORY_H__
#define __JOURNEY2STORY_H__

#include <eikenv.h>

#include "ADataTypes.h"
#include "AWorld.h"
#include "ARoom.h"
#include "ARoomState.h"
#include "AObj.h"
#include "AObjState.h"
#include "AObjTakeableState.h"
#include "AObjUseableState.h"
#include "AObjPersonState.h"
#include "AObjInventoryState.h"
#include "AAction.h"
#include "AIcons.h"
#include "GameTextDefines.h"

#include <AknUtils.h> // For Font names - Series 60 platform dependent code 

//#include <journey2.mbg>      // Bitmap enumeration


// IDs - Cutscenes
enum
{
	EId_Cut_U_Newspaper = 1,
	EId_Cut_U_Answermachine,
	EId_Cut_T_Barmaid,
	EId_Cut_T_Madame1,
	EId_Cut_U_Telephone,			// 5
	EId_Cut_T_SophiesGone,
	EId_Cut_L_FindCarNumber,
	EId_Cut_U_CallPolice,
	EId_Cut_L_SurveillanceCamera,
	EId_Cut_U_WaterDamage,			// 10
	EId_Cut_L_Pipe1,
	EId_Cut_U_Pipe2,
	EId_Cut_U_RunToCastle,
	EId_Cut_L_CastleEntrance,
	EId_Cut_UW_ThrowLockPick,		// 15
	EId_Cut_U_GetInCastle,
	EId_Cut_U_EnterKitchen,
	EId_Cut_U_WakeMadame,
	EId_Cut_UW_ToDinnerRoom,
	EId_Cut_U_OutOfWindow,			// 20
	EId_Cut_T_MadameInWood,
	EId_Cut_U_TrapInWood,
	EId_Cut_UW_SubduingPursuers,
	EId_Cut_T_RitualPreparation,
	EId_Cut_UW_PendantInBowl,		// 25
	EId_Cut_T_Mark,
	EId_Cut_T_Gameover
};

// IDs - Rooms
#define NUM_ROOMS				6

enum
{
	EId_Room_Bureau = 1,
	EId_Room_Bar,
	EId_Room_Firm,
	EId_Room_Castle,
	EId_Room_Cellar,
	EId_Room_Wood
};

enum
{
	EBmp_Bureau_Start_01 = 1,
	EBmp_Table_02,
	EBmp_Newspaper_03,
	EBmp_Newspaper_Woman_04,
	EBmp_Bar_Overview_05,
	EBmp_Madame_06,
	EBmp_Madame_Sister_Photo_07,
	EBmp_Madame_Biotech_08,
	EBmp_Detective_Madame_09,
	EBmp_Telephone_10,
	EBmp_Watch_11,
	EBmp_Barmaid_12,
	EBmp_Key_13,
	EBmp_BioTech_14, //
	EBmp_Corridor_15, //
	EBmp_Toilet_16, //
	EBmp_BroomCloset_17, //
	EBmp_OfficeDark_18, //
	EBmp_Register_19, //
	EBmp_OfficeTorch_20, //
	EBmp_CallingNumber_21, //
	EBmp_MadameThought_22, //
	EBmp_EmptyTable_23, //
	EBmp_CarOutside_24, //
	EBmp_BeerMat_25, //
	EBmp_Policeman_26, //
	EBmp_CastleOpen_27, //
	EBmp_CastleAway_28, //
	EBmp_Monitor_29, //
	EBmp_MonitorSohpie_30, //
	EBmp_Faucet_31, //
	EBmp_Explosion_32, //
	EBmp_Pipe_33, //
	EBmp_BrokenPipe_34, //
	EBmp_CastleEntrance_35, //
	EBmp_IntoPond_36, //
	EBmp_Corridor_37, //
	EBmp_Light_38, //
	EBmp_Kitchen_39, //
	EBmp_SophieTable_40, //
	EBmp_CastleEntranceOpen_41, //
	EBmp_LiftUp_42, //
	EBmp_DiningRoom_43, //
	EBmp_BehindCastle_44, //
	EBmp_Woods_45, //
	EBmp_Cave_46, //
	EBmp_WoodSophieYou_47, //
	EBmp_Kiss_48, //
	EBmp_CavePeople_49, //
	EBmp_Ritualroom_50, //
	EBmp_BrawnyMan_51, //
	EBmp_Pendant_52, //
	EBmp_Demon_53, //
	EBmp_DemonDrink_54, //
	EBmp_BarPolice_55, //
	EBmp_MarkBarmaid_56, //
	EBmp_Family_57, //
	EBmp_SophieYou_58, //
	EBmp_InBureau_59, //
	EBmp_TheEnd_60 //
};

// IDs - Objects
enum
{
	EId_Obj_Telephone = 1,
	EId_Obj_Newspaper,
	EId_Obj_Answerphone,
	EId_Obj_Torch,
	EId_Obj_Revolver,		// 5
	EId_Obj_LockPick,
	EId_Obj_Pendant,
	EId_Obj_Barmaid,
	EId_Obj_Madame,
	EId_Obj_Table,			// 10
	EId_Obj_Drawer,
	EId_Obj_Key,
	EId_Obj_Companylabel,
	EId_Obj_Door,
	EId_Obj_CorridorEnd,	// 15
	EId_Obj_CorridorDoor1,
	EId_Obj_CorridorDoor2,
	EId_Obj_CorridorDoor3,
	EId_Obj_Airduct,
	EId_Obj_Screws,			// 20
	EId_Obj_Toilet,
	EId_Obj_Shelf,
	EId_Obj_TestTube,
	EId_Obj_RoomDoor,
	EId_Obj_LeatherChair,	// 25
	EId_Obj_Desk,
	EId_Obj_OfficeTelephone,
	EId_Obj_OfficeDrawer,
	EId_Obj_RemoteControl,
	EId_Obj_Picture,		// 30
	EId_Obj_OpenedPicture,
	EId_Obj_Money,
	EId_Obj_BeerMat,
	EId_Obj_GuardHouse,
	EId_Obj_SteelDoor,		// 35
	EId_Obj_SmallWindow,
	EId_Obj_DoorControl,
	EId_Obj_Monitor,
	EId_Obj_MonitorSwitch,
	EId_Obj_ToolShed,		// 40
	EId_Obj_Faucet,
	EId_Obj_WaterHose,
	EId_Obj_Pipe,
	EId_Obj_AlarmButton,
	EId_Obj_GateSwitch,		// 45
	EId_Obj_Gate,
	EId_Obj_CastleDoor,
	EId_Obj_Guards,
	EId_Obj_OakTree,
	EId_Obj_Pond,			// 50
	EId_Obj_CorridorDoors,
	EId_Obj_MadamesDoor,
	EId_Obj_KitchenDoor,
	EId_Obj_StoneTable,
	EId_Obj_MadameB,		// 55
	EId_Obj_Rope,
	EId_Obj_SmallTable,
	EId_Obj_TorchB,
	EId_Obj_PipeB,
	EId_Obj_CrossPendantB,	// 60
	EId_Obj_ServiceLift,
	EId_Obj_LiftControl,
	EId_Obj_LightBarrierLamp,
	EId_Obj_LightBarrierReceiver,
	EId_Obj_DiningTable,	// 65
	EId_Obj_Window,
	EId_Obj_Matchbox,
	EId_Obj_Candlestick,
	EId_Obj_Woods,
	EId_Obj_MadameC,		// 70
	EId_Obj_Cave,
	EId_Obj_OldTree,
	EId_Obj_Branch,
	EId_Obj_Bush,
	EId_Obj_HoodedMen,		// 75
	EId_Obj_UnconsciousMen,
	EId_Obj_Cape,
	EId_Obj_BrawnyMan,
	EId_Obj_OrderMembers,
	EId_Obj_SophiesSister,	// 80
	EId_Obj_Altar,
	EId_Obj_Mug,
	EId_Obj_Bowl,
	EId_Obj_Pentagram,
	EId_Obj_Policeman,		// 85
	EId_Obj_MadameD,
	EId_Obj_MadameE,
	EId_Obj_BrawnyManB,

	EId_Obj_Inv_Torch = 1000,
	EId_Obj_Inv_Revolver,
	EId_Obj_Inv_LockPick,
	EId_Obj_Inv_Pendant,
	EId_Obj_Inv_Key,
	EId_Obj_Inv_TestTube,
	EId_Obj_Inv_RemoteControl,
	EId_Obj_Inv_BeerMat,
	EId_Obj_Inv_WaterHose,
	EId_Obj_Inv_Pipe,
	EId_Obj_Inv_Rope,
	EId_Obj_Inv_Matchbox,
	EId_Obj_Inv_Candlestick,
	EId_Obj_Inv_Candles,
	EId_Obj_Inv_Branch,
	EId_Obj_Inv_Mug
};

/**
* Story and game information management.
* Reads text and game information from resource files and stores it
* in a format easily accessibly by the game.
*/
class CJourney2Story
{
public:
    /// Constructors
    CJourney2Story();

    /// Initialize contents of the class
	void ConstructL();

    /// Destructor
    ~CJourney2Story();

public:

	void CreateRoomsL(CAWorld& aWorld);
	void CreateCutscenesL(CAWorld& aWorld);
	void CreateObjectsL(CAWorld& aWorld);
	void CreateInventoryL(CAInventory& aInventory);

    /**
    * Text resource ID of the warning message when no cell id can be determined
    * when starting/continuing a game.
    */
    TInt iNoNetTextRes;

    /**
    * The text that is displayed for the ok key when the end of a story segment has
    * been completed.
    */
    TInt iContinueTextRes;

};

#endif
