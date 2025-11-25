#ifndef FXSTUB_H
#define FXSTUB_H

#include "FxBase.h"

#define FX1_LOAD_ERROR_NO_HARDWARE	0
#define FX1_NO_LOAD_ERROR			1
#define FX1_LOAD_ERROR_NO_LIBRARY	3
#define FX1_LOAD_ERROR_BAD_LIBRARY	4

class LtxFxStub: public LtxFxBase
{
    public:
	LtxFxStub(): errorNum(FX1_LOAD_ERROR_NO_HARDWARE), trace(0) {}
	LtxFxStub(int err) : errorNum(err), trace(0) {}
	virtual ~LtxFxStub() {};

	virtual BOOL IsLtxFx ();
	virtual BOOL IsThis (UINT slot);
	virtual BOOL IsPECFX (UINT slot);
	virtual BOOL IsTMBDFX (UINT slot);
	virtual BOOL IsFACFX ( void );
	virtual int Init( void );
	virtual void SetTraceFunc(FXTRACEFUNC func);
	virtual void SetSimulation(BOOL mode);
	virtual void SetVirtualSlot(int slot, int virtSlot);
	virtual void EnableRiderBus(int slot);    
	virtual void DisableRiderBus(int slot);
    
	virtual int InitShadow( void );
	virtual int ConnectShadow( void );
	virtual void CloseShadow( void );  
private:
	FXTRACEFUNC trace;
	int errorNum;
};

LtxFxBase * LoadFxDriver(BOOL fxPresent);
const char * GetFxLoadErrorMessage(int status);

#endif  //FXBASE_H
