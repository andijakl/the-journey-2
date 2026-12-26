#ifndef __JOURNEY2SHAREDDATA_H__
#define __JOURNEY2SHAREDDATA_H__

#include <eikenv.h>
#include "CommunicationInterface.h"
#include "SecurityInterface.h"
#include "ResourceInterface.h"

#define INI_FILE_VERSION_NUMBER					4
#define ADVENTUREENGINE_FILE_VERSION_NUMBER		1

// If a version is a corporate version, it does not require an activation code,
// as long as the MISC_9 string is defined and not empty, specifying whom the version
// is for.
#define IS_CORPORATE_VER						1

const TUid uidVersion      = { 1 };
const TUid uidSettings     = { 2 };

typedef enum {
	ELine,
	EPage1,
	EPage
} eScrollTypes;

//------------------------------------------------------------------------------
class TJourney2Settings
{
public:
	TInt iSoundLevel;
	TBool iShowMenuNumbers;
	eScrollTypes iScrollType;
	TBool iBackLightOn;
	TUint iActivationCode;
};

//------------------------------------------------------------------------------
class TJourney2SharedData
{
public:
	TJourney2Settings iSettings;
	MCommInterface* iCommInterface;
	MSecurityInterface* iSecurityInterface;
	MResourceInterface* iResourceInterface;
};


#endif

