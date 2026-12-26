#ifndef __SECURITYMANAGER_H__
#define __SECURITYMANAGER_H__

#include "SecurityInterface.h"
#include <e32base.h>

#ifdef __UIQ__
    //#include "mobileinfo.h"
    //#include "mobinfotypes.h"
    #include <plpvariant.h>
#else
    #include <etel.h>
    #include <etelbgsm.h>
    #include <cdbcols.h>
    #include <commdb.h>
#endif

class CSecurityManager : public MSecurityInterface
{
public:
    /// Creation of the class with cleanup stack handling
	static CSecurityManager* NewL();

    /// Constructors
	CSecurityManager();

    /// Initialize contents of the class 
    void ConstructL();

    /// Destructor
    virtual ~CSecurityManager();
    
public:     // Own public functions
	virtual TDesC& GetImeiString();
	TBool DoCheck1(TUint activationCode);
	TBool DoCheck2(TUint activationCode);

private:    // Own private functions
#ifdef __UIQ__
    void GetImeiNumber(TDes& aImei);
#else
	const TDesC& GetImeiNumberL(RTelServer& aTelServer, TInt aPhoneId);
#endif

public:     // Public data

private:    // Private Data
	HBufC*	iImeiNumberDes;

};


#endif


// End of file.
