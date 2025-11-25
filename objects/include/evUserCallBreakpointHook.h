
//
// Copyright (C) LTX-Credence Corporation 2010
//               ALL RIGHTS RESERVED
//
// Author: Peter Reiter
// Module: evUserCallBreakpointHook.h
// Created: May 20, 2010
// Description:
//

//
// This is a utility class used for the IDE debugger.
// When a user uses the "next" function in the debugger to step past the end of
// their user code, the debugger goes off into lala land searching for a next
// instruction. It never finds one because the process only executes unison code
// all the way back to the server busy loop. To solve this problem, we instantiate
// this class before any call into user code. The destructor of this class contains
// a function in which the debugger adds a breakpoint. The breakpoint catches the 
// "next" search tells the debugger to free run from that point on.
//
// The class contains a recursive check that prevents it from functioning in cases
// where user code is invoked from user code.
class evUserCallBreakpointHook
{
public:
    evUserCallBreakpointHook();
    ~evUserCallBreakpointHook();
private:
    static bool inUserCode; // global static member to prevent invoking the hook from within a user function
    bool invokeBreakpoint;  // local member remembers whether to invoke the function with the hook
};

