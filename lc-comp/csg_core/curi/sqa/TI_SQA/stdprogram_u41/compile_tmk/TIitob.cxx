// ***********************************************************************
//                        SCCS    INFO                                 
// 
//         MODULE          : TIitob.cxx
//         VERSION NO.     : 1.1
//         FILE CREATED    : 11/29/12 14:31:39
//         PREVIOUS DELTA  : 07/16/08 16:50:43
//         SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIitob.cxx
//         copyright         Texas Instruments, Inc.
// 
// ***********************************************************************

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIitob.cxx                       ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     07/16/08    First release of TIitob              ***/
/***                            The maximum Integer is 2147483647.   ***/
/***********************************************************************/

//******************************************************************************
// * This program is developed by Hong Ho, TTC Test Engineer
// *
// * This routine is supported by enVision R15.2 OS and later
// *
// * Module : TIitob.cxx
// * Purpose: Microflow method to get a SubString. Same as MID function.
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 / EX
// *   
// * Revision History:
// * HongHo     07/16/08       First release of TIitob
// *                           
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIitob.hxx"
#include "TIitob.mid"

//------------------------------------------------------------------------------

void dec2bin(long decimal, char *binary)
{
  int  k = 0, n = 0;
  int  neg_flag = 0;
  int  remain;
  char temp[80];
  // take care of negative input
  if (decimal < 0) {      
    decimal = -decimal;
    neg_flag = 1;
  } 
  do  {
    remain    = decimal % 2;
    decimal   = decimal / 2;   // whittle down decimal 
    temp[k++] = remain + 0x30; // makes characters 0 or 1 
  } while (decimal > 0);
  if (neg_flag)
    temp[k++] = '-';           // add back - sign
  else
    temp[k++] = ' ';           // or space
  while (k >= 0) {
     binary[n++] = temp[--k];  // reverse spelling
  }
  binary[n-1] = 0;             // end with NULL
}

//------------------------------------------------------------------------------

EV_String TIitob::Execute( void )
{

    EV_String OutString;
    char binstr[33] = "";
         
    dec2bin(Integer, binstr);
    int len = strlen(binstr);
    for (int ii = 1; ii < len; ii++) {
       OutString.concatSprintf("%c", binstr[ii]);
    }
    return OutString;

} // TIitob::Execute */

//------------------------------------------------------------------------------
void TIitob::ProgramLoad( void )
{ } // TIitob::ProgramLoad */

//------------------------------------------------------------------------------
void TIitob::ProgramUnLoad( void )
{ } // TIitob::ProgramUnLoad */

//------------------------------------------------------------------------------
void TIitob::ProcessStart( void )
{ } // TIitob::ProcessStart */

//------------------------------------------------------------------------------
void TIitob::ProcessEnd( void )
{ } // TIitob::ProcessEnd */

//------------------------------------------------------------------------------
void TIitob::ResetRecover( void )
{ } // TIitob::ResetRecover */

//------------------------------------------------------------------------------
const char* TIitob::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIitob::CompileDate */

