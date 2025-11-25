//
// Copyright (C) LTX Corporation, Westwood, NA 2005
//               ALL RIGHTS RESERVED
//
// Author: Ben Isherwood
// Module: EVm_Context.cpp
// Created: Feb 14, 2005
// Description: MSD context resource usage container class stub
//
// History:
//    02-14-2005  bji   Initial version
//    07-13-2005  ptomashe   Created stubs


#include <EVm_Context.hxx>
#include <FXConst.h>

// This is a static object for now...
static EVm_Context MSD_Context;

//------------------------------------------------------------------------------

EVm_Context* evm_GetContext()
{
  return(&MSD_Context);
}

//------------------------------------------------------------------------------

EVm_Context::EVm_Context()
{
  Pgid = EV_Pgid::NIL;
}

//------------------------------------------------------------------------------

EVm_Context::~EVm_Context()
{
}

//------------------------------------------------------------------------------

void EVm_Context::Init()
{
}

//------------------------------------------------------------------------------

void EVm_Context::Clear()
{
}

//------------------------------------------------------------------------------

//------------------------------------------------------------------------------


void EVm_Context::LowSpeedModeUsage(EV_Pgid )
{
  
}

//------------------------------------------------------------------------------

void EVm_Context::MarkerWSUsage(EV_Pgid , int32 , int32 )
{
}

//------------------------------------------------------------------------------

void EVm_Context::PeriodWSUsage(EV_Pgid , int32 , int32 )
{
}

//------------------------------------------------------------------------------

void EVm_Context::SyncBusUsage(int32 channel)
{
}

//------------------------------------------------------------------------------

void EVm_Context::SaveDigitalStates()
{
}

void EVm_Context::SetEnable(boolean enable)
{
}
