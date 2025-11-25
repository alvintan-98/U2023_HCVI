/*
 * Copyright (c) 2004 LTX Corp.
 * All Rights Reserved
 */

#include "FxBase.h"

BOOL LtxFxBase::IsLtxFx ()
{
	return false;
}

BOOL LtxFxBase::IsThis (UINT slot)
{
   return false;
}

BOOL LtxFxBase::IsPECFX (UINT slot)
{
   return false;
}

BOOL LtxFxBase::IsTMBDFX (UINT slot)
{
   return false;
}

BOOL LtxFxBase::IsFACFX ( void )
{
   return false;
}


int LtxFxBase::Init( void )
{
	return 0;
}

void LtxFxBase::SetTraceFunc(FXTRACEFUNC func)
 {
//	FxTraceFunc=func;
//	SetHwpTraceFunc(func);
 };


