#include "DbEngine.h"


//------------------------------------------------------------------------------
CDbEngine* CDbEngine::NewL(const TFileName& aDbFileName)
{
	CDbEngine* self = NewLC(aDbFileName);
    CleanupStack::Pop(self);  // self
    return self;
}

//------------------------------------------------------------------------------
CDbEngine* CDbEngine::NewLC(const TFileName& aDbFileName)
{
	CDbEngine* self = new (ELeave) CDbEngine();
	CleanupStack::PushL(self);
	self->ConstructL(aDbFileName);
	return self;
}

// Constructor
//------------------------------------------------------------------------------
CDbEngine::CDbEngine(void) :
	iIsDatabaseOpened(EFalse)
{
}

// Destructor
//------------------------------------------------------------------------------
CDbEngine::~CDbEngine()
{
	iRowset.Close();

	//iView.Close();
    iDatabase.Close();
    //iDbSession.Close();

	if(iFileStore)
	{
		delete iFileStore; // Closes the file too
		iFileStore = NULL;
	}
	iFsSession.Close();

	iIsDatabaseOpened = EFalse;
}

//------------------------------------------------------------------------------
void CDbEngine::ConstructL(const TFileName& aDbFileName)
{
    User::LeaveIfError( iFsSession.Connect() );

	// Leaves, if the file does not exist
	// Note - even though we only need read access, we still have to open it
	// with write as well. Otherwise opening the database will leave with AccessDenied!
	iFileStore = CPermanentFileStore::OpenL(iFsSession, aDbFileName, EFileRead|EFileWrite);

	iFileStore->SetTypeL(iFileStore->Layout());

	// Leaves, if the stream is not a correct database stream
	iDatabase.OpenL(iFileStore, iFileStore->Root());
		
    // Open view to table. Use index to browse the table.
    User::LeaveIfError( iRowset.Open(iDatabase, KTextTable, iRowset.EReadOnly) );
    User::LeaveIfError( iRowset.SetIndex(KTextIndexName) );

    // Query colum numbers for author, title, and description
    CDbColSet* colSet = iRowset.ColSetL();
    CleanupStack::PushL(colSet);
    iTextColNo = colSet->ColNo(KTextCol);
    CleanupStack::PopAndDestroy(colSet);

	iIsDatabaseOpened = ETrue;
}

//------------------------------------------------------------------------------
HBufC* CDbEngine::AllocReadAnyResourceLC(const TInt aResourceId)
{
	HBufC* textRes = AllocReadAnyResourceL(aResourceId);
	CleanupStack::PushL(textRes);
	return textRes;
}

//------------------------------------------------------------------------------
HBufC* CDbEngine::AllocReadAnyResourceL(const TInt aResourceId)
{
	// First check if this resource is found in the database
	HBufC* textRes = AllocReadDbResourceL(aResourceId);
	if (!textRes)
	{
		// Text resource wasn't found, search for it in the resource file
		textRes = CEikonEnv::Static()->AllocReadResourceL(aResourceId);
	}
	if (!textRes)
	{
		User::Leave(KErrNotFound);
	}
	return textRes;
}

//------------------------------------------------------------------------------
HBufC* CDbEngine::AllocReadDbResourceLC(const TInt aDbResourceId)
{
	HBufC* textRes = AllocReadDbResourceL(aDbResourceId);
	CleanupStack::PushL(textRes);
	return textRes;
}

//------------------------------------------------------------------------------
HBufC* CDbEngine::AllocReadDbResourceL(const TInt aDbResourceId)
{
	if (!iIsDatabaseOpened)
		User::Leave(KErrAccessDenied);

	iRowset.Reset();
	TDbSeekKey seekKey(aDbResourceId);
	
    // Search the index for aDbResourceId
    if( iRowset.SeekL(seekKey) )
    {
        iRowset.GetL();


		// A stream object for long columns
        RDbColReadStream readStream;
        readStream.OpenLC(iRowset, iTextColNo);

		// Get length of the text
		TInt textLength = iRowset.ColLength(iTextColNo);

		// Create the buffer for the text
		
		// Following is cooler, but crashes with kern-exec 3 on device.
		/*HBufC* textRes = HBufC::NewLC(textLength);
		TDes readDes = textRes->Des();
        readStream.ReadL(readDes, textLength);
        readStream.Close();
		CleanupStack::Pop(textRes);
		CleanupStack::Pop();	// readStream*/
		
		// TODO: Find out if this doesn't work in a more elegant way, without
		// the additional step using the tbuf.
		TBuf<1300> tempText;
        readStream.ReadL(tempText, textLength);
        readStream.Close();
		CleanupStack::Pop();	//readStream

		HBufC* textRes = tempText.AllocL();
        //CleanupStack::Pop(textRes);

		return textRes;
    }

	return NULL;
}

//------------------------------------------------------------------------------
TInt CDbEngine::ExecuteSqlL(const TDesC& aSql)
{
	TInt returnCode = NULL;
	if (iIsDatabaseOpened)
	{
		returnCode = iDatabase.Execute(aSql);
		// The return code can be KErrNone, the number of stuff updated/inserted,
		// or a standard system error code.
		User::LeaveIfError(returnCode);
	}
	return returnCode;
}
