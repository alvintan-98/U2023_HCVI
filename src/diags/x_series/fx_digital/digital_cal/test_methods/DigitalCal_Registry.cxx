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

#include "DigitalCal_Registry.hxx"
#include "DigitalCal_Registry.mid"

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

// Levels/PPMU Calibration
   { "Calibrate_Levels_PECFX",            0,     10000 },
   { "Calibrate_Levels_PECHV",        10000,     20000 },
   { "Calibrate_Levels_PECHS",        20000,     30000 },
   { "Calibrate_Levels_PECHD",        30000,     40000 },
   { "Calibrate PEC DVH",          10000000,  20000000 },
   { "Calibrate PEC DVL",          20000000,  30000000 },
   { "Calibrate PEC CVH",          30000000,  40000000 },
   { "Calibrate PEC CVL",          40000000,  50000000 },
   { "Calibrate PEC VTRM",         50000000,  60000000 },
   { "Calibrate PEC HVTRM",        60000000,  70000000 },
   { "Calibrate PEC ISRC",         70000000,  80000000 },
   { "Calibrate PEC ISNK",         80000000,  90000000 },
   { "Calibrate PEC VREF",         90000000, 100000000 },
   { "Calibrate PEC VREF_H",      100000000, 110000000 },
   { "Calibrate PEC VREF_L",      110000000, 120000000 },
   { "Calibrate PEC TCH",         120000000, 130000000 },
   { "Calibrate PEC TCL",         130000000, 140000000 },

   { "Calibrate_PPMU_PECFX",                                              0,     10000 },
   { "Calibrate_PPMU_Volt_PECHV",                                     10000,     20000 },
   { "Calibrate_PPMU_PECHS",                                          10000,     20000 },
   { "Calibrate_PPMU_PECHD",                                          10000,     20000 },
   { "Calibrate_PPMU_Current_PECHV",                                  20000,     30000 },
   { "Calibrate_PPMU_Current_PECHS",                                  20000,     30000 },
   { "Calibrate_PPMU_Current_PECHD",                                  20000,     30000 },
   { "Calibrate_PPMU_Clamp_PECHV",                                    30000,     40000 },
   { "Calibrate_PPMU_Clamp_PECHS",                                    30000,     40000 },
   { "Calibrate_PPMU_Clamp_PECHD",                                    30000,     40000 },
   { "Calibrate PEC PPMU Voltage Measure" ,                       200000000, 210000000 },
   { "Calibrate PEC PPMU Voltage Force",                          210000000, 220000000 },
   { "Calibrate PEC PPMU CMRR",                                   220000000, 230000000 },
   { "Calibrate PEC PPMU Current Measure Range A",                230000000, 231000000 },
   { "Calibrate PEC PPMU Current Measure Range B",                231000000, 232000000 },
   { "Calibrate PEC PPMU Current Measure Range C",                232000000, 233000000 },
   { "Calibrate PEC PPMU Current Measure Range D",                233000000, 234000000 },
   { "Calibrate PEC PPMU Current Measure Range E",                234000000, 240000000 },
   { "Calibrate PEC PPMU Current Force Range A",                  240000000, 241000000 },
   { "Calibrate PEC PPMU Current Force Range B",                  241000000, 242000000 },
   { "Calibrate PEC PPMU Current Force Range C",                  242000000, 243000000 },
   { "Calibrate PEC PPMU Current Force Range D",                  243000000, 244000000 },
   { "Calibrate PEC PPMU Current Force Range E",                  244000000, 250000000 },
   { "Calibrate PEC PPMU Cal-Resistor via Cal Bus",               250000000, 260000000 },
   { "Calibrate PEC PPMU BUS_CONNECT to ANALOG1 Path Resistance", 260000000, 270000000 },
   { "Calibrate PEC PPMU Clamp High",                             270000000, 280000000 },
   { "Calibrate PEC PPMU Clamp Low",                              280000000, 290000000 },
// End Levels/PPMU Calibration

//////////////////////////////////////////////////////////////////////////
// Timing Cal
   { "TimeCal VCO Calibration",                500000000, 510000000 },
   { "TimeCal DUT Board Length Measurements",  510000000, 520000000 },
   { "TimeCal LBTP Length Measuerments",       520000000, 530000000 },
   { "TimeCal Compare Marker Alignment",       530000000, 540000000 },
   { "TimeCal Drive Marker Alignment",         540000000, 550000000 },
   { "TimeCal Group Offset",                   550000000, 560010000 },
   { "TimeCal PECHV Drive Rise-Fall Deskew",   560010000, 570000000 },
   { "TimeCal Differential Drive Deskew",      570000000, 580000000 },
   { "TimeCal Compare Cal Factor Check",       580000000, 590000000 },
// End Timing Cal
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};


//------------------------------------------------------------------------------
tm_rslt DigitalCal_Registry::Execute( void )
{
   tm_rslt result = PASS;

   setDcvDlogPntrs(localRegistry);

   return result;
} // DigitalCal_Registry::Execute */

//------------------------------------------------------------------------------
void DigitalCal_Registry::MakeReady( EVt_MethodStages  )
{
} // DigitalCal_Registry::MakeReady */

//------------------------------------------------------------------------------
void DigitalCal_Registry::StartUp( void )
{
} // DigitalCal_Registry::StartUp */

//------------------------------------------------------------------------------
boolean DigitalCal_Registry::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // DigitalCal_Registry::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue DigitalCal_Registry::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // DigitalCal_Registry::RTParamCheck */

//------------------------------------------------------------------------------
void DigitalCal_Registry::Reset( void )
{
} // DigitalCal_Registry::Reset */

//------------------------------------------------------------------------------
void DigitalCal_Registry::Release( void )
{
} // DigitalCal_Registry::Release */

//------------------------------------------------------------------------------
void DigitalCal_Registry::Help( void )
{
} // DigitalCal_Registry::Help */

//------------------------------------------------------------------------------
void DigitalCal_Registry::ProgramLoad( void )
{
} // DigitalCal_Registry::ProgramLoad */

//------------------------------------------------------------------------------
void DigitalCal_Registry::ProgramUnLoad( void )
{
} // DigitalCal_Registry::ProgramUnLoad */

//------------------------------------------------------------------------------
void DigitalCal_Registry::ProcessStart( void )
{
} // DigitalCal_Registry::ProcessStart */

//------------------------------------------------------------------------------
void DigitalCal_Registry::ProcessEnd( void )
{
} // DigitalCal_Registry::ProcessEnd */

//------------------------------------------------------------------------------
void DigitalCal_Registry::ResetRecover( void )
{
} // DigitalCal_Registry::ResetRecover */

//------------------------------------------------------------------------------
const char* DigitalCal_Registry::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // DigitalCal_Registry::CompileDate */


