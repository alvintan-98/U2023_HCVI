

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIClearRestartFlow.cxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:41
        PREVIOUS DELTA  : 08/03/02 13:41:20
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIClearRestartFlow.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIClearRestartFlow.cxx           ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     08/03/02    First releae of TIClearRestartFlow   ***/
/***  dvo   1.2     08/03/02    Remove fprintf to Dataviewer         ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIClearRestartFlow.cxx
//  Purpose: Source file for TIClearRestartFlow
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIClearRestartFlow.hxx"
#include "TIClearRestartFlow.mid"
#include <Bin.hxx>

//------------------------------------------------------------------------------
boolean TIClearRestartFlow::Execute( void )
{
   EVO_Flow *flow = (EVO_Flow*) EV_CURTP->GetActiveNewFlow();
   flow->PutEntryPoint(NULL, EVOF_ON_RESTART);
   return TRUE;
} // TIClearRestartFlow::Execute */

//------------------------------------------------------------------------------
void TIClearRestartFlow::ResetRecover( void )
{
} // TIClearRestartFlow::ResetRecover */

//------------------------------------------------------------------------------
const char* TIClearRestartFlow::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIClearRestartFlow::CompileDate */

