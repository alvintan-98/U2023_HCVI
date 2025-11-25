 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIGetThreadName.cxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:36
        PREVIOUS DELTA  : 05/08/05 02:01:57
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIGetThreadName.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIGetThreadName.cxx              ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     05/08/05    First release of TIGetThreadName     ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIGetThreadName.cxx
//  Purpose: Source file for TIGetThreadName
//
//  History: 2001-12-10 - Michael Holman
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIGetThreadName.hxx"
#include "TIGetThreadName.mid"
#include "PSeq.hxx"

//------------------------------------------------------------------------------
const char* TIGetThreadName::Execute( void )
{
	const char *name = "";
	EVO_PSeq* pseq = EV_CURTP->GetActivePSeq();
	if (pseq)
	{	name = pseq->GetThreadName(thread_index >= 0 ? thread_index : pseq->GetActiveThreadIndex());
	}
	return name ? name : "";
} // TIGetThreadName::Execute

//------------------------------------------------------------------------------
const char* TIGetThreadName::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIGetThreadName::CompileDate

