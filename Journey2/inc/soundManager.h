#ifndef SOUNDMANAGER_H
#define SOUNDMANAGER_H

#include "Journey2Functions.h"

// Volume-Level
#define VOLUME_OFF      0
#define VOLUME_HIGH     1
#define VOLUME_LOW      2

#include "playeradapter.h"  // Sound files

#define MAX_SOUNDS    6

#define DELETE_AND_NULLZ(p)		{delete p; p = NULL;}

class CSoundManager
{
public:
    /// Constructors
    CSoundManager();

    /// Destructor
    virtual ~CSoundManager();

    void LoadSoundFileL(const TDesC& aSoundFileName, TInt aSoundNumber);

    void PlayL(TInt aSoundNumber);

    void Stop(TInt aSoundNumber);

    void SetVolume(const TInt aSoundLevel);

private:
    CPlayerAdapter *iSounds[MAX_SOUNDS];

    bool iSoundOn;
};

#endif