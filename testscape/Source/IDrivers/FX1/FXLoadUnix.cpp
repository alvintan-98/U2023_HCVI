#include "FxStub.h"
#include <dlfcn.h>

#define MSD_LIBRARY_NAME "libmsdETIC_hw.so"

static void * FXLoadHandle=NULL;

LtxFxBase * LoadFxDriver(BOOL fxPresent)
{
  if (!fxPresent)
	return new LtxFxStub(FX1_LOAD_ERROR_NO_HARDWARE);
  else
  {
	void* (*fptr) (void);
	FXLoadHandle = dlopen(MSD_LIBRARY_NAME,RTLD_NOW);
	if (!FXLoadHandle) 
	{
		return new LtxFxStub(FX1_LOAD_ERROR_NO_LIBRARY);
	}
	fptr=(void* (*)(void))dlsym(FXLoadHandle,"FX1Load");
	if (!fptr) 
	{
		return new LtxFxStub(FX1_LOAD_ERROR_BAD_LIBRARY);
	}
	return (LtxFxBase*)(*fptr)();
   }
}



