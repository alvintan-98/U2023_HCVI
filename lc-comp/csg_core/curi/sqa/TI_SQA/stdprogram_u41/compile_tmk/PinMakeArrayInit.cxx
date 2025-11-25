static char PinMakeArrayInit_cxx_Sccs_Id[80] = "@(#) PinMakeArrayInit.cxx 1.5 11/29/12 14:31:33   c TI";


 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : PinMakeArrayInit.cxx                
        VERSION NO.     : 1.5
        FILE CREATED    : 11/29/12 14:31:33
        PREVIOUS DELTA  : 08/11/08 18:44:08
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.PinMakeArrayInit.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  PinMakeArrayInit.cxx             ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   wbb  1.1     10/06/02    First release of PinMakeArrayInit    ***/
/***   wbb  1.2     10/10/02    make a new record every iteration    ***/
/***   wbb  1.3     10/11/02    must return char                     ***/
/***   dvo  1.4     06/26/03    Start using clear, not it works      ***/
/***   dvo  1.5     08/11/08    Fixes for R15 compatibility          ***/
/***                                                                 ***/
/***********************************************************************/
//******************************************************************************
//
//  Module : PinMakeArrayInit.cxx
//  Purpose: Source file for PinMakeArrayInit
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "PinMakeArrayInit.hxx"
#include "PinMakeArray.hxx"
#include "PinMakeArrayGlobals.hxx"
#include "PinMakeArrayInit.mid"
#include "PinMakeArrayexterns.cxx"

//------------------------------------------------------------------------------
const char * PinMakeArrayInit::Execute( void )
{
 /*  Get a new table every init time */
        PinData = PinGetLog(PinData, PinDataColConfig, EV_DIM(PinDataColConfig),
                  PinRecordName, "PinMakeArray table");
        PinData->clear();
    return("TRUE");
} // PinMakeArrayInit::Execute */

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
void PinMakeArrayInit::ResetRecover( void )
{
} // PinMakeArrayInit::ResetRecover */

//------------------------------------------------------------------------------
const char * PinMakeArrayInit::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // PinMakeArrayInit::CompileDate */

