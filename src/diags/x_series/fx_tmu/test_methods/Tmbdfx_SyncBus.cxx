////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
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
// Module:  Tmbdfx_SyncBus.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//          051213 -mpb- Rev. 1.0  Created
//          060131 -mpb- Rev. 1.1  Changed datalogger to global object.
//
////////////////////////////////////////////////////////////////////////////////////

#include "Tmbdfx_SyncBus.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "Tmbdfx_SyncBus.mid"

#include "tmuChecker.h"
#include "include/testScape_obj.hxx"

using namespace DCV;

//------------------------------------------------------------------------------

static boolean Tmbdfx_SyncBusTest(int32 boardnum)
{
  DiagCriteriaInt Logger;
  Logger.setDisplayType(SlotChanDisplay);
  Logger.setChansPerSlot(TMUCK_DLOG_CHANS_PER_SLOT);
  Logger.setTestIDIncrement(0);
  Logger.setErrorPresent();
  Logger.set(HexFormat);
  Logger.setAttributeColumnWidth(0);
  Logger.setUnit('\0');

   boolean testStatus = TRUE;
   int32 firstPin = boardnum * 128;

   //unsigned short write_en;
   //unsigned short expected_1;

   if (firstPin == 0)
   {
      /*for (int k = 0; k <=7; k++)  //line counter
      {
         if (k==0) {write_en = 0x0101; expected_1 = 0x0101;}
         if (k==1) {write_en = 0x0202; expected_1 = 0x0202;}
         if (k==2) {write_en = 0x0404; expected_1 = 0x0404;}
         if (k==3) {write_en = 0x0808; expected_1 = 0x0808;}
         if (k==4) {write_en = 0x1010; expected_1 = 0x1010;}
         if (k==5) {write_en = 0x2020; expected_1 = 0x2020;}
         if (k==6) {write_en = 0x4040; expected_1 = 0x4040;}
         if (k==7) {write_en = 0x8080; expected_1 = 0x8080;}
      }*/ // end for (k)

      TS_Objs.writeRegister(boardnum, 0x010, 0x0000);

   } //firstPin

   return(testStatus);

} // end Tmbdfx_SyncBusTest()



//------------------------------------------------------------------------------
tm_rslt Tmbdfx_SyncBus::Execute( void )
{
  DiagCriteriaInt Logger;
  Logger.displayTestTitle("tmu_ck: SyncBus Test");

  if (Tmbdfx_SyncBus_Test)
  {
      int32 tmbdnum = 0;
      for (tmbdnum = 0; tmbdnum < 4; tmbdnum++)
      {
        Tmbdfx_SyncBusTest(tmbdnum);
      }
  }

//Logger.displayTestSummary();
  return Logger.getTestResult();

} // Tmbdfx_SyncBus::Execute */

//------------------------------------------------------------------------------
void Tmbdfx_SyncBus::MakeReady( EVt_MethodStages  )
{
} // Tmbdfx_SyncBus::MakeReady */

//------------------------------------------------------------------------------
void Tmbdfx_SyncBus::StartUp( void )
{
} // Tmbdfx_SyncBus::StartUp */

//------------------------------------------------------------------------------
boolean Tmbdfx_SyncBus::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // Tmbdfx_SyncBus::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue Tmbdfx_SyncBus::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // Tmbdfx_SyncBus::RTParamCheck */

//------------------------------------------------------------------------------
void Tmbdfx_SyncBus::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // Tmbdfx_SyncBus::Reset */

//------------------------------------------------------------------------------
void Tmbdfx_SyncBus::Release( void )
{
} // Tmbdfx_SyncBus::Release */

//------------------------------------------------------------------------------
void Tmbdfx_SyncBus::Help( void )
{
} // Tmbdfx_SyncBus::Help */

//------------------------------------------------------------------------------
void Tmbdfx_SyncBus::ProgramLoad( void )
{
} // Tmbdfx_SyncBus::ProgramLoad */

//------------------------------------------------------------------------------
void Tmbdfx_SyncBus::ProgramUnLoad( void )
{
} // Tmbdfx_SyncBus::ProgramUnLoad */

//------------------------------------------------------------------------------
void Tmbdfx_SyncBus::ProcessStart( void )
{
} // Tmbdfx_SyncBus::ProcessStart */

//------------------------------------------------------------------------------
void Tmbdfx_SyncBus::ProcessEnd( void )
{
} // Tmbdfx_SyncBus::ProcessEnd */

//------------------------------------------------------------------------------
void Tmbdfx_SyncBus::ResetRecover( void )
{
} // Tmbdfx_SyncBus::ResetRecover */

//------------------------------------------------------------------------------
const char* Tmbdfx_SyncBus::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // Tmbdfx_SyncBus::CompileDate */

