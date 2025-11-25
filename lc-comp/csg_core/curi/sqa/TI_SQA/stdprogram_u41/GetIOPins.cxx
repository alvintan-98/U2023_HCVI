/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : GetIOPins.cxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:39
        PREVIOUS DELTA  : 06/17/08 17:41:21
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.GetIOPins.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  GetIOPins.cxx                    ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     06/17/08    First release of GetIOPins           ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : GetIOPins.cxx
//  Purpose: Source file for GetIOPins
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "GetIOPins.hxx"
#include "GetIOPins.mid"

//------------------------------------------------------------------------------
evc_Pgid GetIOPins::Execute( void )
{
   evc_Pgid pg;
   if(out_type.compare("I") == 0)
     pg = userpg.GetPinTypeSubset(PT_IN,BASE_SHMINFO);
   else if(out_type.compare("O") == 0)
     pg = userpg.GetPinTypeSubset(PT_OUT,BASE_SHMINFO);
   else if(out_type.compare("IO")== 0)
     pg = userpg.GetPinTypeSubset(PT_BI,BASE_SHMINFO);
    
   return(pg); 

} // GetIOPins::Execute */

//------------------------------------------------------------------------------
void GetIOPins::ProgramLoad( void )
{
} // GetIOPins::ProgramLoad */

//------------------------------------------------------------------------------
void GetIOPins::ProgramUnLoad( void )
{
} // GetIOPins::ProgramUnLoad */

//------------------------------------------------------------------------------
void GetIOPins::ProcessStart( void )
{
} // GetIOPins::ProcessStart */

//------------------------------------------------------------------------------
void GetIOPins::ProcessEnd( void )
{
} // GetIOPins::ProcessEnd */

//------------------------------------------------------------------------------
void GetIOPins::ResetRecover( void )
{
} // GetIOPins::ResetRecover */

//------------------------------------------------------------------------------
const char* GetIOPins::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // GetIOPins::CompileDate */

