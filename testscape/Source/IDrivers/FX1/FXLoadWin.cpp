#include "StdAfx.h"
#include "FxStub.h"

static HMODULE FXLoadHandle=NULL;

LtxFxBase * LoadFxDriver(BOOL fxPresent)
{
  if (!fxPresent)
	return new LtxFxStub(FX1_LOAD_ERROR_NO_HARDWARE);
  else
  {
	void* (*fptr) (void);
	FXLoadHandle = LoadLibrary("FX1.dll");
	if (!FXLoadHandle) 
	{
		return new LtxFxStub(FX1_LOAD_ERROR_NO_LIBRARY);
	}
	fptr=(void* (*)(void))GetProcAddress(FXLoadHandle,"FX1Load");
	if (!fptr) 
	{
		return new LtxFxStub(FX1_LOAD_ERROR_BAD_LIBRARY);
	}
	return (LtxFxBase*)(*fptr)();
  }
}