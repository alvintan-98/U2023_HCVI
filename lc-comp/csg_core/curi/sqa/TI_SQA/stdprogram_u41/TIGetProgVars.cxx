 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIGetProgVars.cxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:36
        PREVIOUS DELTA  : 11/01/07 17:16:29
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIGetProgVars.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIGetProgVars.cxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     09/23/06    First release of TIGetProgVars       ***/
/***  hho   1.2     11/01/07    Add ActiveThreadIndex in case 6.     ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIGetProgVars.cxx
//  Purpose: Source file for TIGetProgVars
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIGetProgVars.hxx"
#include "TIGetProgVars.mid"
#include <RunTimeData.hxx>
#include <PSeq.hxx>

//------------------------------------------------------------------------------
EV_String TIGetProgVars::Execute( void )
{
  EV_String VarName("");

  switch(Program_Var) {

  case 0 :
          VarName = EV_NS(evc_RunTime::GetPatternSequenceName ());
           break;

  case 1 :
          VarName = EV_NS(evc_RunTime::GetThreadName ());
          break;

  case 2 :
         VarName = EV_NS(evc_RunTime::GetTestObjectName () );
         break;
  case 3 :
          VarName = EV_NS(evc_RunTime::GetTestColTitle(ev_RunTime.GetTMColumn()) );
          break;
  case 4 :
          VarName.sprintf("%d",ev_RunTime.GetTMColumn()) ;
          break;
  case 5 :
         VarName = EV_NS(evc_RunTime::GetMicroFlowName());
          break;
  case 6 :
         EVO_PSeq* pseq = ev_RunTime.GetPSeq(0);
         int active_thread = pseq->GetActiveThreadIndex();   
         VarName.sprintf("%d", active_thread);
}

   return( VarName ); // default return.  Need to be replaced by programmer
} // TIGetProgVars::Execute */

//------------------------------------------------------------------------------
void TIGetProgVars::ProgramLoad( void )
{
} // TIGetProgVars::ProgramLoad */

//------------------------------------------------------------------------------
void TIGetProgVars::ProgramUnLoad( void )
{
} // TIGetProgVars::ProgramUnLoad */

//------------------------------------------------------------------------------
void TIGetProgVars::ProcessStart( void )
{
} // TIGetProgVars::ProcessStart */

//------------------------------------------------------------------------------
void TIGetProgVars::ProcessEnd( void )
{
} // TIGetProgVars::ProcessEnd */

//------------------------------------------------------------------------------
void TIGetProgVars::ResetRecover( void )
{
} // TIGetProgVars::ResetRecover */

//------------------------------------------------------------------------------
const char* TIGetProgVars::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIGetProgVars::CompileDate */

