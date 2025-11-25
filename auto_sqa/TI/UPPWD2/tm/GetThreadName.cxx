//******************************************************************************
//
//  Module : GetThreadName.cxx
//  Purpose: Source file for GetThreadName
//
//  History: 2001-12-10 - Michael Holman
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "GetThreadName.hxx"
#include "GetThreadName.mid"
#include "PSeq.hxx"

//------------------------------------------------------------------------------
const char* GetThreadName::Execute( void )
{
	const char *name = "";
	EVO_PSeq* pseq = EV_CURTP->GetActivePSeq();
	if (pseq)
	{	name = pseq->GetThreadName(thread_index >= 0 ? thread_index : pseq->GetActiveThreadIndex());
	}
	return name ? name : "";
} // GetThreadName::Execute

//------------------------------------------------------------------------------
const char* GetThreadName::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // GetThreadName::CompileDate

