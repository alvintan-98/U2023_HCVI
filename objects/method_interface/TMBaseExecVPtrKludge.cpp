//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: TMExecBaseVPtrKludge.cpp
// Created: Sep 24, 2007
// Description:
//

#include <UTL_TMBaseExec.h>

#define VPTR_KLUDGE_CXX
#include "TMBaseExecVPtrKludge.hxx"


void UTL_TMBaseExec::SetVPtr() const
{
  *(void **)((char *)this ) = UTL_TMBaseExec_DerivedVtbls[type];
}
