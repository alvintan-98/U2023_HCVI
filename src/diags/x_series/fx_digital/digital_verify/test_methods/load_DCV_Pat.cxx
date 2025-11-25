////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2008 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: load_DCV_Pat.cxx
// Created: May 27, 2008
// Description:
//         Test method to load a specified DCV pattern and timing file.
//
// History:
//           080527  -mpb- Created.
//
////////////////////////////////////////////////////////////////////////////////////

// IMPORT LIBRARIES ************************************************************

#include "load_DCV_Pat.hxx"
#include "load_DCV_Pat.mid"


#if !defined(diagLoaders_hxx)
#include "diagLoaders.hxx"  //For DCV pattern loader
#endif

#if !defined(diagCriteria_hxx)
#include <diagCriteria.hxx>  //for dcvCriteria class
#endif

//------------------------------------------------------------------------------
tm_rslt load_DCV_Pat::Execute( void )
{
   DiagCriteriaFlt diagDLog;
   diagDLog.displayTestTitle("Verify Digital Timing");

   DiagPinInfo pinInfo(1, Test_pins);
   DiagLoaders load;
   clearPatternTimingfileNames();
   boolean loadOK = load.both (Pattern_name, &pinInfo, Timing_name, FALSE, Clk0, 0);

   if (loadOK)
      tr_write_int(TSSMODE, ~0, 0x380, 0);  //Set ignore shutdown on fail, reset ignore fail bit
   else
      diagDLog.fail(0, " SPC Pattern file failed to load!\n");

   return(( tm_rslt )loadOK );
} // load_DCV_Pat::Execute */

//------------------------------------------------------------------------------
void load_DCV_Pat::MakeReady( EVt_MethodStages  )
{
} // load_DCV_Pat::MakeReady */

//------------------------------------------------------------------------------
void load_DCV_Pat::StartUp( void )
{
} // load_DCV_Pat::StartUp */

//------------------------------------------------------------------------------
boolean load_DCV_Pat::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // load_DCV_Pat::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue load_DCV_Pat::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // load_DCV_Pat::RTParamCheck */

//------------------------------------------------------------------------------
void load_DCV_Pat::Reset( void )
{
} // load_DCV_Pat::Reset */

//------------------------------------------------------------------------------
void load_DCV_Pat::Release( void )
{
} // load_DCV_Pat::Release */

//------------------------------------------------------------------------------
void load_DCV_Pat::Help( void )
{
} // load_DCV_Pat::Help */

//------------------------------------------------------------------------------
void load_DCV_Pat::ProgramLoad( void )
{
} // load_DCV_Pat::ProgramLoad */

//------------------------------------------------------------------------------
void load_DCV_Pat::ProgramUnLoad( void )
{
} // load_DCV_Pat::ProgramUnLoad */

//------------------------------------------------------------------------------
void load_DCV_Pat::ProcessStart( void )
{
} // load_DCV_Pat::ProcessStart */

//------------------------------------------------------------------------------
void load_DCV_Pat::ProcessEnd( void )
{
} // load_DCV_Pat::ProcessEnd */

//------------------------------------------------------------------------------
void load_DCV_Pat::ResetRecover( void )
{
} // load_DCV_Pat::ResetRecover */

//------------------------------------------------------------------------------
const char* load_DCV_Pat::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // load_DCV_Pat::CompileDate */

