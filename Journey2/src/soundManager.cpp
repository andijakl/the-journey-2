#include "soundManager.h"

/// Constructors
CSoundManager::CSoundManager()
{
    for (int i = 0; i < MAX_SOUNDS; i++)
        iSounds[i] = NULL;

    iSoundOn = true;

}

/// Destructor
CSoundManager::~CSoundManager()
{
    for (int i = 0; i < MAX_SOUNDS; i++)
	{
		if (iSounds[i])
			DELETE_AND_NULLZ(iSounds[i]);
	}
}

void CSoundManager::LoadSoundFileL(const TDesC& aSoundFileName, TInt aSoundNumber)
{
	aSoundNumber --;
    if (aSoundNumber >= 0 && aSoundNumber < MAX_SOUNDS)
	{
		TFileName fullName;
		NJourney2Functions::AppendFullPath(aSoundFileName, fullName);
        iSounds[aSoundNumber] = CPlayerAdapter::NewL(fullName);
	}
}

void CSoundManager::PlayL(TInt aSoundNumber)
{
	aSoundNumber --;
    if (iSoundOn && iSounds[aSoundNumber])
    {
        // Stop all sounds as we can't play two sounds at the same time.
        for (int i=0; i < MAX_SOUNDS; i++)
        {
            if (iSounds[i])
                iSounds[i]->StopL();
        }
		// Now, finally we can play our sound.
        iSounds[aSoundNumber]->PlayL();
    }

}

void CSoundManager::Stop(TInt aSoundNumber)
{
	aSoundNumber --;
    if (iSoundOn)
        iSounds[aSoundNumber]->StopL();
}

void CSoundManager::SetVolume(const TInt aSoundLevel)
{
    if (aSoundLevel == VOLUME_OFF)
    {
        iSoundOn = false;
    }
    else
    {
        iSoundOn = true;
        for (int i=0; i < MAX_SOUNDS; i++)
		{
            if (iSounds[i])
                iSounds[i]->SetVolumeFraction(aSoundLevel);
		}

    }
}