#ifndef __DBENGINE_H__
#define __DBENGINE_H__

#include <d32dbms.h>
#include <e32std.h>
#include <eikenv.h>
#include <f32file.h>
#include <s32file.h>

#include "ResourceInterface.h"

_LIT(KTextTable, "j2_gt");				// Table name
_LIT(KTextIndexName, "text_id_idx");	// Name of the index
_LIT(KIdCol, "text_id");	// First column
_LIT(KTextCol, "text");		// Second column

class CDbEngine : public CBase, public MResourceInterface
{
public:
	static CDbEngine* NewL(const TFileName& aDbFileName);
	static CDbEngine* NewLC(const TFileName& aDbFileName);

	//constructor
	CDbEngine(void);

	//destructor
	~CDbEngine();

	HBufC* AllocReadAnyResourceL(const TInt aResourceId);
	HBufC* AllocReadAnyResourceLC(const TInt aResourceId);

	HBufC* AllocReadDbResourceL(const TInt aDbResourceId);
	HBufC* AllocReadDbResourceLC(const TInt aDbResourceId);

	// Execute an sql query
	TInt ExecuteSqlL(const TDesC& aSql);

private:
	//second phase constructor
	void ConstructL(const TFileName& aDbFileName);
	
private:
	TBool iIsDatabaseOpened;
	RFs iFsSession;
	RDbStoreDatabase iDatabase;
	CFileStore* iFileStore;
	//RDbs iDbSession;
	//RDbView iView;
	RDbTable iRowset;
	TInt iTextColNo;
};

#endif


