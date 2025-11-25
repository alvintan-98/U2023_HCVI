 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : GetPowerPins.cxx                
        VERSION NO.     : 1.3
        FILE CREATED    : 11/29/12 14:31:38
        PREVIOUS DELTA  : 01/29/08 16:23:53
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.GetPowerPins.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  GetPowerPins.cxx                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   rhq  1.1     01/15/08    Release GetPowerPins                 ***/
/***   rhq  1.2     01/27/08    Prevent MiniDiag fails on GND supply ***/
/***   rhq  1.3     01/29/08    Fix code to handle potential empty   ***/
/***                            pin lists (NULL string pointer)      ***/
/***                                                                 ***/
/***********************************************************************/
//******************************************************************************
//
//  Module : GetPowerPins.cxx
//  Purpose: Source file for GetPowerPins
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "GetPowerPins.hxx"
#include "GetPowerPins.mid"
extern ev_SiteNumber ev_ExprSite; 

//------------------------------------------------------------------------------
evc_Pgid GetPowerPins::Execute( void )
{
   evc_Pgid allpg =  evc_RunTime::GetAllPins();
   for(int pin_counter = 0; pin_counter < allpg.NumPins(); pin_counter++) {
      evc_Pgid	pin_test = allpg.GetPgid(pin_counter);
      if (strncmp(EV_NS(pin_test.GetTCString(ev_ExprSite)), "GND", 3) == 0)
        allpg.DifferenceEquals(pin_test);
   }
   evc_Pgid pwr_pg = allpg.GetPinTypeSubset(PT_POWER|PT_HIGHPOWER,BASE_SHMINFO);
   return(( evc_Pgid )pwr_pg ); 

} // GetPowerPins::Execute */

//------------------------------------------------------------------------------
void GetPowerPins::ProgramLoad( void )
{
} // GetPowerPins::ProgramLoad */

//------------------------------------------------------------------------------
void GetPowerPins::ProgramUnLoad( void )
{
} // GetPowerPins::ProgramUnLoad */

//------------------------------------------------------------------------------
void GetPowerPins::ProcessStart( void )
{
} // GetPowerPins::ProcessStart */

//------------------------------------------------------------------------------
void GetPowerPins::ProcessEnd( void )
{
} // GetPowerPins::ProcessEnd */

//------------------------------------------------------------------------------
void GetPowerPins::ResetRecover( void )
{
} // GetPowerPins::ResetRecover */

//------------------------------------------------------------------------------
const char* GetPowerPins::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // GetPowerPins::CompileDate */

