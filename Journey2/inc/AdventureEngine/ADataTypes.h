#ifndef __JOURNEY2DATATYPES_H__
#define __JOURNEY2DATATYPES_H__

#include <eikenv.h>


_LIT(KProgressFilename, "Progress2.dat");

typedef enum {
	iRoom = 0,
	iObject
} eGeneralType;

typedef enum {
    Person = 0,
    NonInteractive,
    Takeable,
    Useable,
	Inventory
} eType;

typedef enum {
	iChangeState = 0,
	iChangeNameResId,
	iChangeVisibility,
	iStartCutscene
} eActionType;

typedef enum {
	TargetRoom = 0,
	TargetObj,
	TargetCutscene
} eActionTarget;

typedef enum {
	iLeft,
	iRight,
	iUp,
	iDown
} eMoveDir;

typedef enum {
	iLook,
	iUse,
	iTake,
	iTalk,
	iInvLook,
	iInvUse,
	iInvUseWithObj,
	iInvUseWithInv
} eMenuAction;

#define OBJ_INVISIBLE   0
#define OBJ_VISIBLE     1

#define ROOM_INVISIBLE	0
#define ROOM_VISIBLE	1

// State target number when it should be increased instead of being set to a certain state number
// Useful when for example 2 actions are required for something to work
#define INC_STATE		9999

#define NUM_ICONS	5
#define ICON_LOOK	0
#define ICON_USE	1
#define ICON_TAKE	2
#define ICON_TALK	3
#define ICON_INV	4
// ------------------
#define ICON_USEWITH 5	// Special - only for internal item storage arrays
#define INV_SUBMENU_OFFSET  1000

#ifdef __UIQ__
    #define SCREEN_WIDTH		208
    #define SCREEN_HEIGHT		320
    // Popup screen height should leave enough room for softkey labels and not use
    // the whole screen height.
    #define POPUP_SCREEN_HEIGHT	300
    #define CONTINUE_POS TPoint(99, 302)
    #define CONTINUETEXT_POS TPoint(112, 310)
#else
    #define SCREEN_WIDTH		176
    #define SCREEN_HEIGHT		208
    #define POPUP_SCREEN_HEIGHT	195
    #define CONTINUE_POS TPoint(85, 198)
    #define CONTINUETEXT_POS TPoint(95, 206)
#endif

#define TIME_HIGHPRIORITY_SEARCH	5
#define TIME_LOWPRIORITY_SEARCH		20

//#define KTextColor          TRgb(255, 241, 19)
#define KTextColor          TRgb(255, 221, 45)
#define KTextDarkColor		TRgb(199, 168, 40)
//#define KBgColor            TRgb(74, 56, 28)
#define KBgColor            TRgb(52, 39, 9)
//#define KHighLightBgColor	TRgb(119, 102, 68)
#define KHighLightBgColor	TRgb(124, 91, 32)
#define POPUP_BORDER		3

#define TAKE_FROM_PREV		0

// If a certain action (e.g. using an object) will start a cutscene, the
// text is contained in the cutscene instead of the object state. Therefore,
// instead of assigning NO_TEXT, STARTING_CUTSCENE is assigned so that
// the game knows that this action type is valid.
#define STARTING_CUTSCENE	-4

//#define INVISIBLE			1
//#define VISIBLE				2

#define NO_TEXT				-1
#define NO_OBJ				-1
#define NO_PIC				-1
#define NO_ROOM				-1

#define TARGET_SELF			-2
#define CUR_ROOM			-3

// Location Stuff
#define CELLID_NOT_ASSIGNED		0

#endif
