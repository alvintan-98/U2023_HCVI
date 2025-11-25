

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIitoa.cxx                
        VERSION NO.     : 1.3
        FILE CREATED    : 11/29/12 14:31:31
        PREVIOUS DELTA  : 07/25/04 20:43:20
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIitoa.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIitoa.cxx                       ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     05/27/02    First releae of TIitoa               ***/
/***        1.2     11/12/03    Delete the new memory space          ***/
/***  dvo   1.3     07/25/04    Make rtnstr static global            ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : TIitoa.cxx
//  Purpose: Source file for TIitoa
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIitoa.hxx"
#include "TIitoa.mid"
#include "numtoa.hxx"

static char rtnstr[10];

//------------------------------------------------------------------------------
char* TIitoa::Execute( void )
{
   numtoa*      IntToAscii;
   IntToAscii = new numtoa;
   strcpy(rtnstr, IntToAscii->itoa(intvall));
   delete (IntToAscii);
   return rtnstr;            
} // TIitoa::Execute */

//------------------------------------------------------------------------------
void TIitoa::ProgramLoad( void )
{
} // TIitoa::ProgramLoad */

//------------------------------------------------------------------------------
void TIitoa::ProgramUnLoad( void )
{
} // TIitoa::ProgramUnLoad */

//------------------------------------------------------------------------------
void TIitoa::ProcessStart( void )
{
} // TIitoa::ProcessStart */

//------------------------------------------------------------------------------
void TIitoa::ProcessEnd( void )
{
} // TIitoa::ProcessEnd */

//------------------------------------------------------------------------------
void TIitoa::ResetRecover( void )
{
} // TIitoa::ResetRecover */

//------------------------------------------------------------------------------
const char* TIitoa::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIitoa::CompileDate */

