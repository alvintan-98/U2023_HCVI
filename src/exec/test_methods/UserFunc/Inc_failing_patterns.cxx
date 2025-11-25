//******************************************************************************
//
//  Module : Inc_failing_patterns.cxx
//  Purpose: Source file for Inc_failing_patterns
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "Inc_failing_patterns.hxx"
#include "Inc_failing_patterns.mid"
#include <evc_RunTime.hxx>

extern ev_SiteNumber ev_ExprSite;

//------------------------------------------------------------------------------
ev_multi_int32 Inc_failing_patterns::
Execute( void )
{
    ev_multi_int32 ret = 0;
    if (ValidSite(ev_ExprSite)) {
	VIntArray storage;
	int nfails = evc_RunTime::GetFailingPatterns(storage, ev_ExprSite);
	if (nfails > 0) {
	    ret[ev_ExprSite] = nfails;
	    for (int ii = 0; ii < nfails; ii++)
		evc_RunTime::IncFailingPatCounter(storage[ii], Test_number, ev_ExprSite);
	}
    }
    return ret;
}

//------------------------------------------------------------------------------
void Inc_failing_patterns::
ProgramLoad( void )
{
}

//------------------------------------------------------------------------------
void Inc_failing_patterns::
ProgramUnLoad( void )
{
}

//------------------------------------------------------------------------------
void Inc_failing_patterns::
ProcessStart( void )
{
}

//------------------------------------------------------------------------------
void Inc_failing_patterns::
ProcessEnd( void )
{
}

//------------------------------------------------------------------------------
void Inc_failing_patterns::
ResetRecover( void )
{
}

//------------------------------------------------------------------------------
const char* Inc_failing_patterns::
CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
}

