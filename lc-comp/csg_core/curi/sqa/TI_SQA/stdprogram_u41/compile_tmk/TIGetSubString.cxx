/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIGetSubString.cxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:37
        PREVIOUS DELTA  : 11/13/06 16:46:03
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIGetSubString.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
 
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIGetSubString.cxx               ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     09/12/06    First release of TIGetSubString      ***/
/***  hho   1.2     11/13/06    Change from MF method to UserFunction***/
/***********************************************************************/

//******************************************************************************
// * This program is developed by Hong Ho, TTC Test Engineer
// *
// * This routine is supported by enVision R14.2.7 OS and later
// *
// * Module : TIGetSubString.cxx
// * Purpose: Microflow method to get a SubString. Same as MID function.
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 / EX
// *   
// * Revision History:
// * HongHo     09/12/06       First release of TIGetSubString
// * HongHo     11/13/06       Change from MF method to UserFunction
// *                           StartIndex starts from index 0.
// *                           StopIndex represents how many characters you
// *                           want to get starting from StartIndex.
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIGetSubString.hxx"
#include "TIGetSubString.mid"

//------------------------------------------------------------------------------
ev_multi_str TIGetSubString::Execute( void )
{
    ev_multi_str OutString;
    
    InString.removeHead(StartIndex);
    InString.truncate(StopIndex);
    OutString = InString;
    
    return OutString;

} // TIGetSubString::Execute */

//------------------------------------------------------------------------------
void TIGetSubString::ProgramLoad( void )
{ } // TIGetSubString::ProgramLoad */

//------------------------------------------------------------------------------
void TIGetSubString::ProgramUnLoad( void )
{ } // TIGetSubString::ProgramUnLoad */

//------------------------------------------------------------------------------
void TIGetSubString::ProcessStart( void )
{ } // TIGetSubString::ProcessStart */

//------------------------------------------------------------------------------
void TIGetSubString::ProcessEnd( void )
{ } // TIGetSubString::ProcessEnd */

//------------------------------------------------------------------------------
void TIGetSubString::ResetRecover( void )
{ } // TIGetSubString::ResetRecover */

//------------------------------------------------------------------------------
const char* TIGetSubString::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIGetSubString::CompileDate */

