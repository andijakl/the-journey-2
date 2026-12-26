#ifndef __SECURITYINTERFACE_H__
#define __SECURITYINTERFACE_H__

#include <eikenv.h>

//------------------------------------------------------------------------------
// Interface for passing commands to the AppUi
class MSecurityInterface
{
	public:
		virtual TDesC& GetImeiString()=0;
		virtual TBool DoCheck1(TUint activationCode)=0;
		virtual TBool DoCheck2(TUint activationCode)=0;
};


#endif

