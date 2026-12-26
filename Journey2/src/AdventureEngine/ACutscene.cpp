#include "ACutscene.h"


// Constructor
//------------------------------------------------------------------------------
CACutscene::CACutscene()
{}

CACutscene::CACutscene(TInt aId)
:
	iId(aId),
	iCurProgress(0)
{	
}

	// Destructor
//------------------------------------------------------------------------------
CACutscene::~CACutscene()
{
	iTextResIds.Close();
	iPicIds.Close();
}


//------------------------------------------------------------------------------
void CACutscene::AddCutsceneElementL(TInt aTextResId, TInt aPicId)
{
	User::LeaveIfError(iTextResIds.Append(aTextResId));
	User::LeaveIfError(iPicIds.Append(aPicId));

}

//------------------------------------------------------------------------------
void CACutscene::ResetCutscene()
{
	iCurProgress = 0;
}


//------------------------------------------------------------------------------
void CACutscene::GetCurCutsceneElement(TInt& aTextResId, TInt& aPicId)
{
	aTextResId = (iTextResIds.Count() > iCurProgress) ? iTextResIds[iCurProgress] : NO_TEXT;
	aPicId = (iPicIds.Count() > iCurProgress) ? iPicIds[iCurProgress] : NO_PIC;
	
	if (aPicId == TAKE_FROM_PREV)
	{
		// This cutscene part has no individual picture - get the latest one,
		// so that the current ID can always be determined, also when restarting the game
		// in the middle of a cutscene
		for (TInt i = iCurProgress; i >= 0; i--)
		{
			if (iPicIds[i] != TAKE_FROM_PREV && iPicIds[i] != NO_PIC)
			{
				aPicId = iPicIds[i];
				break;
			}
		}
	}
}


//------------------------------------------------------------------------------
TBool CACutscene::NextCutsceneElement()
{
	if (iCurProgress < iTextResIds.Count() - 1)
	{
		// If at least one story element is left.
		iCurProgress ++;
		return ETrue;
	}
	return EFalse;
}

//------------------------------------------------------------------------------
void CACutscene::Finalize()
{
	iTextResIds.Compress();
	iPicIds.Compress();
}

//------------------------------------------------------------------------------
void CACutscene::ExternalizeL(RWriteStream& aStream) const
{
	TInt i, count;
    aStream.WriteInt32L(iId);
    aStream.WriteInt32L(iCurProgress);

	count = iTextResIds.Count();
    aStream.WriteInt32L(count);
	for (i=0; i<count; i++)
		aStream.WriteInt32L((TInt32)iTextResIds[i]);

	count = iPicIds.Count();
    aStream.WriteInt32L(count);
	for (i=0; i<count; i++)
		aStream.WriteInt32L(iPicIds[i]);
}

//------------------------------------------------------------------------------
void CACutscene::InternalizeL(RReadStream& aStream)
{
	TInt i, count;
    iId = aStream.ReadInt32L();
    iCurProgress = aStream.ReadInt32L();

	iTextResIds.Close();
	count = aStream.ReadInt32L();
	for (i=0; i<count; i++)
		User::LeaveIfError(iTextResIds.Append(aStream.ReadInt32L()));

	iPicIds.Close();
	count = aStream.ReadInt32L();
	for (i=0; i<count; i++)
		User::LeaveIfError(iPicIds.Append(aStream.ReadInt32L()));
}


// End of file.



