#include "SecurityManager.h"

//------------------------------------------------------------------------------
CSecurityManager* CSecurityManager::NewL()
{
	CSecurityManager* self = new (ELeave) CSecurityManager();
	CleanupStack::PushL(self);
	self->ConstructL();
    CleanupStack::Pop();        // self
	return self;
}

// Constructor
//------------------------------------------------------------------------------
CSecurityManager::CSecurityManager()
{
}

//------------------------------------------------------------------------------
void CSecurityManager::ConstructL()
{
#ifdef __UIQ__	
    TBuf<KMaxPlpVariantMachineIdLength> tempImei;
    GetImeiNumber(tempImei);

    // Remove "-" from number
    _LIT(KCharHyphen, "-");
    _LIT(KCharEmpty, "");
    TBool foundHyphen = EFalse;
    do {
        foundHyphen = EFalse;
        TInt pos = tempImei.Find(KCharHyphen);
        if (pos != KErrNotFound)
        {
            tempImei.Replace(pos, 1, KCharEmpty);
            foundHyphen = ETrue;
        }
    } while (foundHyphen);
    
    iImeiNumberDes = tempImei.AllocL();
    //CEikonEnv::Static()->AlertWin((*iImeiNumberDes));

#else
    #if defined(__WINS__)
	    // In windows, getting imei doesn't work. So speed things up by bypassing
	    // the test.
	    _LIT(KImeiNumber, "000000000000000");
	    TBufC16<16> imeiString(KImeiNumber);
	    iImeiNumberDes = imeiString.AllocL();
    #else
	    // Read the TSY name from CommsDB
	    CCommsDatabase* db = CCommsDatabase::NewL(EDatabaseTypeUnspecified);
	    CleanupStack::PushL(db);
	    CCommsDbTableView* table = db->OpenTableLC(TPtrC(MODEM));
	    table->GotoFirstRecord();
	    TBuf<255> tsyName;
	    table->ReadTextL(TPtrC(MODEM_TSY_NAME),tsyName);

	    // Cleanup - CommsDB no longer needed
	    CleanupStack::PopAndDestroy(2); // table,db
	    RTelServer telServer;
	    User::LeaveIfError(telServer.Connect());
	    CleanupClosePushL(telServer);

	    // Make sure our TSY is loaded
	    User::LeaveIfError(telServer.LoadPhoneModule(tsyName));
	    TRAPD(err, iImeiNumberDes = GetImeiNumberL(telServer, 0));
	    
	    // Cleanup
	    telServer.UnloadPhoneModule(tsyName);
	    CleanupStack::PopAndDestroy(); // telServer
	    User::LeaveIfError(err);
    #endif
#endif
}

// Destructor
//------------------------------------------------------------------------------
CSecurityManager::~CSecurityManager()
{
	delete iImeiNumberDes;
}

//------------------------------------------------------------------------------
TDesC& CSecurityManager::GetImeiString()
{
	return (*iImeiNumberDes);
}

//------------------------------------------------------------------------------
TBool CSecurityManager::DoCheck1(TUint activationCode)
{
	TInt i;
	TUint sum = 0;
	TInt imeiLength = iImeiNumberDes->Length();
	// Not a valid number
	if (imeiLength < 5)
		return EFalse;

	for (i=0; i < 5; i++)
	{
		if (i != 2)
		{
			sum += ((*iImeiNumberDes)[i]);
		}
		sum *= 2;
	}
	for (i=imeiLength-4; i < imeiLength; i++)
	{
		if (i == imeiLength - 1)
		{
			sum *= 2;
		}
		sum += ((*iImeiNumberDes)[i]);
		sum *= 2;
	}
	sum = sum & 0xFFFF;
	return ( ((sum & 0x00FF) == (activationCode & 0x00FF)) &&
              ((sum & 0xFF00) == (activationCode & 0xFF00))  );
}

//------------------------------------------------------------------------------
TBool CSecurityManager::DoCheck2(TUint activationCode)
{
	TInt imeiLength = iImeiNumberDes->Length();
	TUint sum = 0;
	TInt i;

	// Not a valid number
	if (imeiLength < 5)
		return EFalse;
    
	for (i=0; i < 5; i++)
	{
		if (i != 2)
		{
			sum += ((*iImeiNumberDes)[i]);
		}
		sum *= 2;
	}
	for (i=imeiLength-4; i < imeiLength; i++)
	{
		if (i == imeiLength - 1)
		{
			sum *= 2;
		}
		sum += ((*iImeiNumberDes)[i]);
		sum *= 2;
	}
	sum = sum & 0xFFFF;
	return ( ((sum & 0x0FF0) == (activationCode & 0x0FF0)) &&
              ((sum & 0xF00F) == (activationCode & 0xF00F))  );
}

#ifdef __UIQ__
//------------------------------------------------------------------------------
/*const TDesC& CSecurityManager::GetImeiNumberL()
{
    TMobileIMEI imei;

    CMobileInfo* mobInfo = CMobileInfo::NewL();
    CleanupStack::PushL(mobInfo);
    TRequestStatus tempStatus = KRequestPending;
    mobInfo->GetIMEI(imei, tempStatus);
    //User::WaitForRequest(tempStatus);
    CleanupStack::PopAndDestroy();

    return imei;
}*/
void CSecurityManager::GetImeiNumber(TDes& aImei)
{
#ifndef __WINS__
    // This only works on target machine
    TPlpVariantMachineId imei;
    PlpVariant::GetMachineIdL(imei);
    aImei.Copy(imei);
    
#else
    // Return a fake IMEI when working on emulator
    _LIT(KEmulatorImei, "000000-00-000000-0");
    aImei.Copy(KEmulatorImei);
#endif
} 
#else
//------------------------------------------------------------------------------
HBufC* CSecurityManager::GetImeiNumberL(RTelServer& aTelServer, TInt aPhoneId)
{
	// Get the phone name
	RTelServer::TPhoneInfo phoneInfo;
	User::LeaveIfError(aTelServer.GetPhoneInfo(aPhoneId,phoneInfo));

	// Open the phone by name
	RBasicGsmPhone phone;
	User::LeaveIfError(phone.Open(aTelServer,phoneInfo.iName));
	CleanupClosePushL(phone);

	// Get Phone Info
	RBasicGsmPhone::TId id;
	User::LeaveIfError(phone.GetGsmPhoneId(id));

	// Close the Phone handle, no longer needed
	CleanupStack::PopAndDestroy(); // phone

	// Return a copy of the retrieved IMEI Number, as id only exists in this function
	return id.iSerialNumber.AllocL();
}
#endif