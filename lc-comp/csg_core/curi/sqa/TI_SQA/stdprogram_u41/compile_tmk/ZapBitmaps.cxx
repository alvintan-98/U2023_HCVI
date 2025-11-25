/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : ZapBitmaps.cxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:40
        PREVIOUS DELTA  : 03/23/12 08:58:58
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.ZapBitmaps.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/
   
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  ZapBitmaps.cxx                   ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  law   1.1     03/01/12    First release - method to clear      ***/
/***                            array of newBitmap objects           ***/
/***********************************************************************/

// *********************************************************************
// * This program is developed by Lance Wilcox, TI Custom BU
// *
// * This routine is supported by enVision R15.4.X OS and later
// * Module : ZapBitmaps.cxx
// * Purpose: Source file for ZapBitmaps
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 / EX
// *   
// * Revision History:
// * L.Wilcox    03/01/12       initial release
//
// IMPORT LIBRARIES ****************************************************/

#include "ZapBitmaps.hxx"
#include "ZapBitmaps.mid"
#include "TIMbistDataND_noBMP.hxx"

extern int numBitmaps;
extern newBitmap **bitmaps;

//------------------------------------------------------------------------------
boolean ZapBitmaps::Execute( void )
{
    for(int xx=0;xx<numBitmaps;xx++) {
        bitmaps[ xx ]->zap();
    }
    
   return(( boolean )TRUE ); // default return.  Need to be replaced by programmer
} // ZapBitmaps::Execute */

//------------------------------------------------------------------------------
void ZapBitmaps::StartUp( void )
{
} // ZapBitmaps::StartUp */

//------------------------------------------------------------------------------
boolean ZapBitmaps::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // ZapBitmaps::ParamCheck */

//------------------------------------------------------------------------------
void ZapBitmaps::Reset( void )
{
} // ZapBitmaps::Reset */

//------------------------------------------------------------------------------
const char* ZapBitmaps::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // ZapBitmaps::CompileDate */

