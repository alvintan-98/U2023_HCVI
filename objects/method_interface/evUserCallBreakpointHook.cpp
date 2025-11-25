//
// Copyright (C) LTX-Credence Corporation 2010
//               ALL RIGHTS RESERVED
//
// Author: Peter Reiter
// Module: evUserCallBreakpointHook.cpp
// Created: May 20, 2010
// Description:
#include <rtm.hxx>
#include <evUserCallBreakpointHook.h>

#if defined(PHASE_EXEC_LIB)

extern "C" { void evNotifyServerEvent() {}; } // this is the function in which the debugger will place a breakpoint

bool evUserCallBreakpointHook::inUserCode = false; // initialize to false

evUserCallBreakpointHook::evUserCallBreakpointHook()
{
    int debugBuild = false;

#ifdef DEBUG     //SPR129316 - supress the breakpoint for debug builds
    debugBuild = true;
#endif
    // only invoke the breakpoint if we are not already in user code
    invokeBreakpoint = evInExecThread() && !inUserCode && !debugBuild;
    if (invokeBreakpoint)
        inUserCode = true;
}

evUserCallBreakpointHook::~evUserCallBreakpointHook()
{
    if (invokeBreakpoint)
    {
        inUserCode = false;
        evNotifyServerEvent();
    }
}

#endif
