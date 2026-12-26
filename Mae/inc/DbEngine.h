#ifndef __DB_ENGINE_H__
#define __DB_ENGINE_H__

#include <d32dbms.h>
#include <e32std.h>
#include <eikenv.h>
#include <f32file.h>
#include <s32file.h>

// Database names don't require a particular file extension 
// Output file
_LIT( KDatabaseNameEng, "c:\\system\\apps\\Journey2\\journey2_eng.db" );
_LIT( KDatabaseNameGer, "c:\\system\\apps\\Journey2\\journey2_ger.db" );

// Input files
// English
_LIT( KSqlFileNameEng, "c:\\system\\apps\\Mae\\j2gt_eng.sql" );
_LIT( KMaeFileNameEng, "c:\\system\\apps\\Mae\\j2gt_eng.mae" );
// German
_LIT( KSqlFileNameGer, "c:\\system\\apps\\Mae\\j2gt_ger.sql" );
_LIT( KMaeFileNameGer, "c:\\system\\apps\\Mae\\j2gt_ger.mae" );

// Table columns
_LIT(KTextTable, "j2_gt");	// Table name
_LIT(KIdCol, "text_id");	// First column
_LIT(KTextCol, "text");		// Second column

//#define USE_NAMED_DB		1

#define LANG_ENG		1
#define LANG_GER		2

class CDbEngine : public CBase
{
public:
	//constructor
	CDbEngine(void);

	//destructor
	virtual ~CDbEngine();

	// Check whether the specified database has been created or not
	TBool IsDatabaseCreatedL(TInt aUseLang);

	// Create a database
	void CreateL(TInt aUseLang);

	// Close a database
	void Close();

private:
	//second phase constructor
	void ConstructL();

	HBufC8* ReadFileL(RFs& fsSession, const TDesC& inPath);

	TPtrC8 ExtractToken(TLex8& aLex, const TChar aSeparator);
	
private:	
	TBool iIsDatabaseOpened;
	RDbNamedDatabase iDatabase;
	RDbs iDbSession;
	RDbView iView;
};

#endif

