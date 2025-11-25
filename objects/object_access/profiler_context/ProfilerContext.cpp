////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <UTL_OA_ProfilerContext.h>
#include <UTL_TracerExtensions.h>

#include <Profiler/Region_Info.hxx>

// UTL namespace
namespace UTL
{


//--------------------------------------------------------------------------
ProfilerDisableContext::ProfilerDisableContext () : PreviousValue(ProfilerControl::getEnablePerThread())
{ UTL_TRACE_OBJECTS_NONCONST();
    ProfilerControl::setEnablePerThread(false);
}

//--------------------------------------------------------------------------
ProfilerDisableContext::~ProfilerDisableContext ()
{ UTL_TRACE_OBJECTS_NONCONST();
    ProfilerControl::setEnablePerThread(PreviousValue);
}

//
// This is provided for Performance Unit Tests to set an additional context for profiler hooks.
// For example, you might want to add a datalog context for TestPattern. This would allow us to 
// have different performance specifications for TestPattern with datalog enabled vs. not enabled.
ProfilerContext::ProfilerContext(const char *contextName)
{
    Region_Info::pushGlobalContext (contextName);
}

ProfilerContext::~ProfilerContext()
{
    Region_Info::popGlobalContext ();
}

}
