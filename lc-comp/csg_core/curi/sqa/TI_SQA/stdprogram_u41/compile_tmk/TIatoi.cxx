

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIatoi.cxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:32
        PREVIOUS DELTA  : 11/17/04 13:55:28
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIatoi.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIatoi.cxx                       ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     05/27/02    First releae of TIatoi               ***/
/***  dvo   1.2     11/17/04    Protect atoi from NULL string input  ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIatoi.cxx
//  Purpose: Source file for TIatoi
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIatoi.hxx"
#include "TIatoi.mid"

//------------------------------------------------------------------------------
int TIatoi::Execute( void )
{
   if (strval != NULL) { return(atoi(strval)); }
   else { return 0; };
} // TIatoi::Execute */

//------------------------------------------------------------------------------
void TIatoi::ProgramLoad( void )
{
} // TIatoi::ProgramLoad */

//------------------------------------------------------------------------------
void TIatoi::ProgramUnLoad( void )
{
} // TIatoi::ProgramUnLoad */

//------------------------------------------------------------------------------
void TIatoi::ProcessStart( void )
{
} // TIatoi::ProcessStart */

//------------------------------------------------------------------------------
void TIatoi::ProcessEnd( void )
{
} // TIatoi::ProcessEnd */

//------------------------------------------------------------------------------
void TIatoi::ResetRecover( void )
{
} // TIatoi::ResetRecover */

//------------------------------------------------------------------------------
const char* TIatoi::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIatoi::CompileDate */

