
////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Diana Snitily (diana)
// Module:      UTL_FuncCallExecute.cpp
// Created:     Tuesday Aug 05, 2008
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              08/05/2008     Register FunctionCall object during execution. 
//
////////////////////////////////////////////////////////////////////////////////

#include <RunTimeData.hxx>
#include <UTL_FunctionCall.h>
#include <Profiler/ProfilerTimer.hxx>


//------------------------------------------------------------------------------
boolean UTL_FunctionCall::Execute__vtl()
{
  boolean status = FALSE;
#ifdef PHASE_EXEC_LIB 
  if (!execObject.IsNull()) {
    ProfilerTimer pt( "Execute", __FILE__, __LINE__, this );
    ev_RunTime.RegisterFunctionCall(this);
    execObject->Execute();
    ev_RunTime.UnRegisterFunctionCall();
    execObject->JamReturnValue(returnValue.dref());
    status = TRUE;
  }
#endif
  return status;
}

