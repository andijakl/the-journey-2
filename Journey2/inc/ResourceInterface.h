#ifndef __RESOURCEINTERFACE_H__
#define __RESOURCEINTERFACE_H__

#include <eikenv.h>

//------------------------------------------------------------------------------
// Interface for passing commands to the AppUi
class MResourceInterface
{
	public:
		virtual HBufC* AllocReadAnyResourceL(const TInt aResourceId)=0;
		virtual HBufC* AllocReadAnyResourceLC(const TInt aResourceId)=0;
		virtual HBufC* AllocReadDbResourceL(const TInt aDbResourceId)=0;
		virtual HBufC* AllocReadDbResourceLC(const TInt aDbResourceId)=0;
};


#endif

