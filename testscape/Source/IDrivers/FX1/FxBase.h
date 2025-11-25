#ifndef FXBASE_H
#define FXBASE_H

#include "MSVSDefs.h"

typedef void (*FXTRACEFUNC) (const char*);

class LtxFxBase
{
    public:
	LtxFxBase() {};
	virtual ~LtxFxBase() {};

	virtual BOOL IsLtxFx ()=0;
	virtual BOOL IsThis (UINT slot)=0;
	virtual BOOL IsPECFX (UINT slot)=0;
	virtual BOOL IsTMBDFX (UINT slot)=0;
	virtual BOOL IsFACFX ( void )=0;
	virtual int Init( void )=0;
	virtual void SetTraceFunc(FXTRACEFUNC func)=0;
	virtual void SetSimulation(BOOL mode)=0;
	
	virtual void SetVirtualSlot(int slot, int virtSlot)=0;
	virtual void EnableRiderBus(int slot)=0;    
	virtual void DisableRiderBus(int slot)=0;    

	virtual int InitShadow( void )=0;
	virtual int ConnectShadow( void )=0;
	virtual void CloseShadow( void )=0;  

private:

};
 
#endif  //FXBASE_H
