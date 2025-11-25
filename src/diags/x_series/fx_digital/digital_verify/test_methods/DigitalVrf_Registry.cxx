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
// Module: DigitalCal_Registry.cxx
// Created: June 19, 2008
// Description:
//         Set up the diag registry pointer (aka Dlog pointer) for FX1 digital cals
//
// History:
//           080619  -mpb- Created.
//
//
////////////////////////////////////////////////////////////////////////////////////

// IMPORT LIBRARIES ************************************************************

#include "DigitalVrf_Registry.hxx"
#include "DigitalVrf_Registry.mid"

#if !defined(diagCriteria_hxx)
#include "diagCriteria.hxx"               // useRegistry 
#endif

#if !defined(CLASSDIAGREGISTRY)
#include "diagRegistryClass.hxx"
#endif

#include "SetDcvDlog.cpp"       // Code for setDcvDlogPntrs()

DiagRegistry localRegistry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                         First  Last+1
// ------------------------------------------          -----  ------


//////////////////////////////////////////////////////////////////////////
// Levels/PPMU Verify
   { "Verify_Levels_PECFX",                               0,     10000 },
   { "Verify_Levels_PECHV",                           10000,     20000 },
   { "Verify_Levels_PECHS",                           20000,     30000 },
   { "Verify_Levels_PECHD",                           30000,     40000 },
   { "Verify PEC DVH",                             10000000,  20000000 },
   { "Verify PEC DVL",                             20000000,  30000000 },
   { "Verify PEC CVH",                             30000000,  40000000 },
   { "Verify PEC CVL",                             40000000,  50000000 },
   { "Verify PEC VTRM",                            50000000,  60000000 },
   { "Verify PEC HVTRM",                           60000000,  70000000 },
   { "Verify PEC ISRC",                            70000000,  80000000 },
   { "Verify PEC ISNK",                            80000000,  90000000 },
   { "Verify PEC VREF",                            90000000, 100000000 },
   { "Verify PEC VREF_H",                         100000000, 110000000 },
   { "Verify PEC VREF_L",                         110000000, 120000000 },
   { "Verify PEC TCH",                            120000000, 130000000 },
   { "Verify PEC TCL",                            130000000, 140000000 },

   { "Verify_PPMU_PECFX",                                 0,     10000 },
   { "Verify_PPMU_PECHV",                             10000,     20000 },
   { "Verify_PPMU_PECHS",                             20000,     30000 },
   { "Verify_PPMU_PECHD",                             30000, 200000000 },
   { "Verify PEC PPMU Voltage Measure",           200000000, 210000000 },
   { "Verify PEC PPMU Voltage Force",             210000000, 220000000 },
   { "Verify PEC PPMU Current Measure Range A",   220000000, 221000000 },
   { "Verify PEC PPMU Current Measure Range B",   221000000, 222000000 },
   { "Verify PEC PPMU Current Measure Range C",   222000000, 223000000 },
   { "Verify PEC PPMU Current Measure Range D",   223000000, 224000000 },
   { "Verify PEC PPMU Current Measure Range E",   224000000, 230000000 },
   { "Verify PEC PPMU Current Force Range A",     230000000, 231000000 },
   { "Verify PEC PPMU Current Force Range B",     231000000, 232000000 },
   { "Verify PEC PPMU Current Force Range C",     232000000, 233000000 },
   { "Verify PEC PPMU Current Force Range D",     233000000, 234000000 },
   { "Verify PEC PPMU Current Force Range E",     234000000, 240000000 },
   { "Verify PEC PPMU Clamp High",                240000000, 250000000 },
   { "Verify PEC PPMU Clamp Low",                 250000000, 260000000 },

   { "Verify Digital Timing",                     300000000, 490000000 },
// NOTE: These are the global focus cal test IDs in $ms/include/FX1/diagRegistry.hxx
// { "FocusCal:",                                    100000,    300000 },
// { "FocusCal: DUT Board Length Measurements",   700000000, 710000000 },
// { "FocusCal: Drive Marker Alignment",          710000000, 720000000 },
// { "FocusCal: Compare Cal Factor Check",        750000000, 760000000 },
   { "Verify_PTSA",                               800000000, 810000000 },
   { "Verify_Interlock",                          820000000, 830000000 },
// End Levels/PPMU Verify
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};


//------------------------------------------------------------------------------
tm_rslt DigitalVrf_Registry::Execute( void )
{
   tm_rslt result = PASS;

   setDcvDlogPntrs(localRegistry);

   return result;
} // DigitalVrf_Registry::Execute */

//------------------------------------------------------------------------------
void DigitalVrf_Registry::MakeReady( EVt_MethodStages  )
{
} // DigitalVrf_Registry::MakeReady */

//------------------------------------------------------------------------------
void DigitalVrf_Registry::StartUp( void )
{
} // DigitalVrf_Registry::StartUp */

//------------------------------------------------------------------------------
boolean DigitalVrf_Registry::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // DigitalVrf_Registry::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue DigitalVrf_Registry::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // DigitalVrf_Registry::RTParamCheck */

//------------------------------------------------------------------------------
void DigitalVrf_Registry::Reset( void )
{
} // DigitalVrf_Registry::Reset */

//------------------------------------------------------------------------------
void DigitalVrf_Registry::Release( void )
{
} // DigitalVrf_Registry::Release */

//------------------------------------------------------------------------------
void DigitalVrf_Registry::Help( void )
{
} // DigitalVrf_Registry::Help */

//------------------------------------------------------------------------------
void DigitalVrf_Registry::ProgramLoad( void )
{
} // DigitalVrf_Registry::ProgramLoad */

//------------------------------------------------------------------------------
void DigitalVrf_Registry::ProgramUnLoad( void )
{
} // DigitalVrf_Registry::ProgramUnLoad */

//------------------------------------------------------------------------------
void DigitalVrf_Registry::ProcessStart( void )
{
} // DigitalVrf_Registry::ProcessStart */

//------------------------------------------------------------------------------
void DigitalVrf_Registry::ProcessEnd( void )
{
} // DigitalVrf_Registry::ProcessEnd */

//------------------------------------------------------------------------------
void DigitalVrf_Registry::ResetRecover( void )
{
} // DigitalVrf_Registry::ResetRecover */

//------------------------------------------------------------------------------
const char* DigitalVrf_Registry::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // DigitalVrf_Registry::CompileDate */


