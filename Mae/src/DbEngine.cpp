#include "DbEngine.h"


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
}

//------------------------------------------------------------------------------
void CDbEngine::ConstructL()
{

}

//------------------------------------------------------------------------------
void CDbEngine::Close()
{
	iView.Close();

    iDatabase.Close();
    iDbSession.Close();

	iIsDatabaseOpened = EFalse;
}


//------------------------------------------------------------------------------
void CDbEngine::CreateL(TInt aUseLang)
{
	//TBool existed = IsDatabaseCreatedL( );

	RFs fsSession;
    User::LeaveIfError(fsSession.Connect());
	CleanupClosePushL(fsSession);
    
#ifdef USE_NAMED_DB
	
	// -------------------------------------------------------------
	// Named db (doesn't support compression, but is easier to use)
    RDbNamedDatabase database;
    CleanupClosePushL(database);

	User::LeaveIfError( database.Replace(fsSession, KDatabaseName ));
#else
	// -------------------------------------------------------------
	// Store db (supports compression, but we have to mess with store and streams)

	// construct a file store object - the file to contain the
	// database replaces any existing file of the same name.
	CFileStore* store;
	if (aUseLang == LANG_ENG)
		store = CPermanentFileStore::ReplaceLC(fsSession, KDatabaseNameEng, EFileRead|EFileWrite);
	else
		store = CPermanentFileStore::ReplaceLC(fsSession, KDatabaseNameGer, EFileRead|EFileWrite);
	
	// Complete file store creation
	store->SetTypeL(store->Layout());

	// Create a database in the store
	RDbStoreDatabase database;
	TStreamId id=database.CreateL(store);
	// NB. The database won't be closed on failure
	//     Cleanup can be done; more usually database objects
	//     are not automatic variables.

	// Keep database id as root of store
	store->SetRootL(id);

	// Complete database creation by commiting the store
	store->CommitL();
#endif

	// -------------------------------------------------------------
	// Read file containing SQL commands.
	HBufC8* sourceFile8;
	if (aUseLang == LANG_ENG)
		sourceFile8 = ReadFileL(fsSession, KSqlFileNameEng);
	else
		sourceFile8 = ReadFileL(fsSession, KSqlFileNameGer);

	// parse it and execute its sql commands
	TLex8 lex(sourceFile8->Des());
	const TChar KNewLine = 0x000A;		// Newline (UNIX!)
	TInt length = 0;

	do
	{
		// Get the next sql command in 8 bit form
		TPtrC8 curString8 = ExtractToken(lex, KNewLine);

		// Finished?
		length = curString8.Length();
		if (length == 0)
			break;
		
		// Convert the string to 16 bit
		HBufC* curString = HBufC::NewLC(length);
		curString->Des().Copy(curString8);

		// Execute SQL command
 		User::LeaveIfError(database.Execute(*curString));

		// Clean up Converter hbuf
		CleanupStack::PopAndDestroy(curString);

	} while (length > 0);

	delete sourceFile8;
	
	// -------------------------------------------------------------
	// Read file containing game text
	if (aUseLang == LANG_ENG)
		sourceFile8 = ReadFileL(fsSession, KMaeFileNameEng);
	else
		sourceFile8 = ReadFileL(fsSession, KMaeFileNameGer);

	// parse it and execute its sql commands
	lex.Assign(sourceFile8->Des());
	const TChar KSeparator = '|';
	length = 0;
	TInt numText = 0;
	
    // Create an updateable database table object
    RDbTable table;
    TInt err = table.Open(database, KTextTable, table.EUpdatable);
    User::LeaveIfError(err);
	
    CDbColSet* textColSet = table.ColSetL();
    CleanupStack::PushL(textColSet);

	do
	{
		numText++;

		// Get the next gametext in 8 bit form
		TPtrC8 curString8 = ExtractToken(lex, KSeparator);

		// Finished?
		length = curString8.Length();
		if (length == 0)
			break;
		
		// Convert the string to 16 bit
		HBufC* curString = HBufC::NewLC(length);
		curString->Des().Copy(curString8);

		// Insert into database
		table.Reset();
		table.InsertL();
		table.SetColL(textColSet->ColNo(KIdCol), numText);		// col == 1

		// Use a stream for the long text column
		RDbColWriteStream writeStream;
		writeStream.OpenLC(table, textColSet->ColNo(KTextCol));
		writeStream.WriteL(*curString);
		writeStream.Close();
		CleanupStack::Pop();

		table.PutL();    // Complete changes (the insertion)

		// Clean up Converter hbuf
		CleanupStack::PopAndDestroy(curString);

	} while (length > 0);

    CleanupStack::PopAndDestroy(textColSet);
    table.Close();

	delete sourceFile8;
	
	// -------------------------------------------------------------
	// Compress and close database
#ifndef USE_NAMED_DB
	// close the database
	database.Close();
	
	// Compress the database
	database.CompressL(*store, store->Root());

	// Compress closes the database automatically, but the store has to be compacted and commited.
	store->CompactL();
	store->CommitL();

#endif

	CleanupStack::PopAndDestroy(2); // fsSession, database

}

HBufC8* CDbEngine::ReadFileL(RFs& fsSession, const TDesC& inPath)
{
	// We have to read the file content and put it in <iMadData>
	// Let's open the file
	RFile theFile;
	User::LeaveIfError(theFile.Open(fsSession, inPath, EFileShareReadersOnly |	EFileRead));
	CleanupClosePushL(theFile);

	// Get the file length
	TInt fileLength;
	User::LeaveIfError(theFile.Size(fileLength));

	// Allocates the memory to read the whole file (and pushes it on CleanupStack)
	HBufC8* theData = HBufC8::NewLC(fileLength);

	// Creates a dummy descriptor for the Read method
	TPtr8 theDescriptor(theData->Des());

	// Reads the whole file in our buffer
	User::LeaveIfError(theFile.Read(theDescriptor));

	// We clean our CleanupStack
	CleanupStack::Pop(theData);

	// OK, we can Close and destroy the RFile
	CleanupStack::PopAndDestroy(1);

	// Returns the allocated data
	return theData;
}

TPtrC8 CDbEngine::ExtractToken(TLex8& aLex, const TChar aSeparator)
{
    aLex.Mark();
    const TInt index = aLex.Remainder().Locate(aSeparator);
    if (index == KErrNotFound)
        {
        aLex.Inc(aLex.Remainder().Length());
        }
    else
        {
        aLex.Inc(index);
        }

    TPtrC8 result = aLex.MarkedToken();
    aLex.Inc();
    return result;
} 

/*
-------------------------------------------------------------------------------

    IsDatabaseCreatedL()

    Description: Check whether a named database has been created or not
	Comments:

    Return value: ETrue if the database has been created
				  EFalse if the database has not been created
-------------------------------------------------------------------------------
*/
TBool CDbEngine::IsDatabaseCreatedL(TInt aUseLang)
{
	RDbs dbSession;
	User::LeaveIfError( dbSession.Connect() );
	CleanupClosePushL( dbSession );
	RDbNamedDatabase database;
	// User::LeaveIfError( database.Open( dbSession, KDatabaseName ) );

	TInt ret;
	if (aUseLang == LANG_ENG)
		ret = database.Open( dbSession, KDatabaseNameEng );
	else
		ret = database.Open( dbSession, KDatabaseNameGer );

	if ( ret != KErrNone )
		{
		CleanupStack::PopAndDestroy(); // dbSession
		return EFalse;
		}
	else
		{	
		database.Close();
		CleanupStack::PopAndDestroy(); // dbSession
		return ETrue;
		}
}
