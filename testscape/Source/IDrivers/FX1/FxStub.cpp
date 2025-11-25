#include "FxStub.h"

BOOL LtxFxStub::IsThis (UINT slot)
{
   return false;
}

BOOL LtxFxStub::IsPECFX (UINT slot)
{
   return false;
}

BOOL LtxFxStub::IsTMBDFX (UINT slot)
{
   return false;
}

BOOL LtxFxStub::IsFACFX ( void )
{
   return false;
}

BOOL LtxFxStub::IsLtxFx ( void )
{
	return (this->errorNum!=1)?this->errorNum:0;
}

int LtxFxStub::Init( void )
{
	if (this->trace)
		(*(this->trace))("Fx is not present, FX stub init success.");
	return 0;
}


void LtxFxStub::SetTraceFunc(FXTRACEFUNC func)
 {
	trace=func;
 }

void LtxFxStub::SetSimulation(BOOL mode)
{

}

void LtxFxStub::SetVirtualSlot(int slot, int virtSlot)
{
}


void LtxFxStub::EnableRiderBus(int slot)
{
}

void LtxFxStub::DisableRiderBus(int slot)
{
}

int LtxFxStub::InitShadow( void )
{
	return 0;
}

int LtxFxStub::ConnectShadow( void )
{
	return 0;
}

void LtxFxStub::CloseShadow( void )
{
}

const char * GetFxLoadErrorMessage(int status)
{
	switch (status)
	{
	case FX1_LOAD_ERROR_NO_HARDWARE:
		return "Load not required.";

	case FX1_NO_LOAD_ERROR:
		return "Load success.";

	case FX1_LOAD_ERROR_NO_LIBRARY:
		return "Library not found.";

	case FX1_LOAD_ERROR_BAD_LIBRARY:
		return "Wrong library.";

	default:
		return "Unknown error.";
	}
}
