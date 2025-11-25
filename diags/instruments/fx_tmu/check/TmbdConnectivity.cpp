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
// Module:  TmbdConnectivity.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//
//
////////////////////////////////////////////////////////////////////////////////////

#include "TmbdConnectivity.hxx"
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
#include "TmbdConnectivity.mid"

#include "tmuDatalog.h"

using namespace DCV;

tm_rslt TmbdConnectivity::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.displayTestTitle("tmu_ck: Path Function Test");

  t_testParameters testParams[4] = { CONNECTIVITY_TEST_PARAMETERS };

  if (Tmbdfx_DirectPathConnectivity_Test)
  {
    Logger.displaySubTitle("tmu_ck: Direct Path Function Test");

    TmbdFunctionTest TestDirect(
      /* desc          */ "Function",
      /* units         */ 'H',
      /* tmuPath       */ MSD_TMU_DIRECT_PATH,
      /* testRange     */ MSD_TMU_TEST_HIGH_CURRENT,
      /* muxMode       */ false,
      /* testParams    */ testParams,
      /* startEdge     */ MSD_TMU_RISING_EDGE,
      /* vol           */ TMBD_DIRECT_VOL,
      /* volHyst       */ TMBD_DIRECT_VOL_HYST,
      /* voh           */ TMBD_DIRECT_VOH,
      /* vohHyst       */ TMBD_DIRECT_VOH_HYST,
      /* vtrig         */ TMBD_TRIG_DIRECT_VOLT,
      /* vtrigHyst     */ TMBD_TRIG_DIRECT_HYST
    );

    TestDirect.TestPinGroup(Test_pins);
  }

  if (Tmbdfx_IndirectPathConnectivity_Test)
  {
    Logger.displaySubTitle("tmu_ck: Indirect Path Function Test");

    TmbdFunctionTest TestIndirect(
      /* desc          */ "Function",
      /* units         */ 'H',
      /* tmuPath       */ MSD_TMU_INDIRECT_PATH,
      /* testRange     */ MSD_TMU_TEST_HIGH_CURRENT,
      /* muxMode       */ false,
      /* testParams    */ testParams,
      /* startEdge     */ MSD_TMU_RISING_EDGE,
      /* vol           */ TMBD_INDIRECT_VOL,
      /* volHyst       */ TMBD_INDIRECT_VOL_HYST,
      /* voh           */ TMBD_INDIRECT_VOH,
      /* vohHyst       */ TMBD_INDIRECT_VOH_HYST,
      /* vtrig         */ TMBD_TRIG_INDIRECT_VOLT,
      /* vtrigHyst     */ TMBD_TRIG_INDIRECT_HYST
    );

    TestIndirect.TestPinGroup(Test_pins);
  }

  if (Tmbdfx_Buffered25VConnectivity_Test)
  {
    Logger.displaySubTitle("tmu_ck: 25V Path Function Test");

    TmbdFunctionTest Test25V(
      /* desc          */ "Function",
      /* units         */ 'H',
      /* tmuPath       */ MSD_TMU_BUFFERED_PATH_25V,
      /* testRange     */ MSD_TMU_TEST_HIGH_VOLTAGE,
      /* muxMode       */ false,
      /* testParams    */ testParams,
      /* startEdge     */ MSD_TMU_RISING_EDGE,
      /* vol           */ TMBD_25VBUFFERED_VOL,
      /* volHyst       */ TMBD_25VBUFFERED_VOL_HYST,
      /* voh           */ TMBD_25VBUFFERED_VOH,
      /* vohHyst       */ TMBD_25VBUFFERED_VOH_HYST,
      /* vtrig         */ TMBD_TRIG_25VBUFFERED_VOLT,
      /* vtrigHyst     */ TMBD_TRIG_25VBUFFERED_HYST
    );

    Test25V.TestPinGroup(Test_pins);
  }

  if (Tmbdfx_Buffered25VLowConnectivity_Test)
  {
    Logger.displaySubTitle("tmu_ck: 25V Path Low Voltage Function Test");

    TmbdFunctionTest Test25VLowVolt(
      /* desc          */ "Function",
      /* units         */ 'H',
      /* tmuPath       */ MSD_TMU_BUFFERED_PATH_25V,
      /* testRange     */ MSD_TMU_TEST_LOW_VOLTAGE,
      /* muxMode       */ FALSE,
      /* testParams    */ testParams,
      /* startEdge     */ MSD_TMU_RISING_EDGE,
      /* vol           */ TMBD_25VBUFFERED_LOW_VOL,
      /* volHyst       */ TMBD_25VBUFFERED_VOL_HYST,
      /* voh           */ TMBD_25VBUFFERED_LOW_VOH,
      /* vohHyst       */ TMBD_25VBUFFERED_VOH_HYST,
      /* vtrig         */ TMBD_TRIG_25VBUFFERED_VOLT,
      /* vtrigHyst     */ TMBD_TRIG_25VBUFFERED_HYST
    );

    Test25VLowVolt.TestPinGroup(Test_pins);
  }

  if (Tmbdfx_Buffered100VConnectivity_Test)
  {
    Logger.displaySubTitle("tmu_ck: 100V Path Function Test");

    TmbdFunctionTest Test100V(
      /* desc          */ "Function",
      /* units         */ 'H',
      /* tmuPath       */ MSD_TMU_BUFFERED_PATH_100V,
      /* testRange     */ MSD_TMU_TEST_HIGH_VOLTAGE,
      /* muxMode       */ false,
      /* testParams    */ testParams,
      /* startEdge     */ MSD_TMU_RISING_EDGE,
      /* vol           */ TMBD_100VBUFFERED_VOL,
      /* volHyst       */ TMBD_100VBUFFERED_VOL_HYST,
      /* voh           */ TMBD_100VBUFFERED_VOH,
      /* vohHyst       */ TMBD_100VBUFFERED_VOH_HYST,
      /* vtrig         */ TMBD_TRIG_100VBUFFERED_VOLT,
      /* vtrigHyst     */ TMBD_TRIG_100VBUFFERED_HYST
    );

    Test100V.TestPinGroup(Test_pins);

  } // if (Tmbdfx_Buffered100VConnectivity_Test)

  Logger.displayTestSummary();
  return Logger.getTestResult();

} // TmbdConnectivity::Execute */

//------------------------------------------------------------------------------
void TmbdConnectivity::MakeReady( EVt_MethodStages  )
{
} // TmbdConnectivity::MakeReady */

//------------------------------------------------------------------------------
void TmbdConnectivity::StartUp( void )
{
} // TmbdConnectivity::StartUp */

//------------------------------------------------------------------------------
boolean TmbdConnectivity::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmbdConnectivity::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmbdConnectivity::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmbdConnectivity::RTParamCheck */

//------------------------------------------------------------------------------
void TmbdConnectivity::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // TmbdConnectivity::Reset */

//------------------------------------------------------------------------------
void TmbdConnectivity::Release( void )
{
} // TmbdConnectivity::Release */

//------------------------------------------------------------------------------
void TmbdConnectivity::Help( void )
{
} // TmbdConnectivity::Help */

//------------------------------------------------------------------------------
void TmbdConnectivity::ProgramLoad( void )
{
} // TmbdConnectivity::ProgramLoad */

//------------------------------------------------------------------------------
void TmbdConnectivity::ProgramUnLoad( void )
{
} // TmbdConnectivity::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmbdConnectivity::ProcessStart( void )
{
} // TmbdConnectivity::ProcessStart */

//------------------------------------------------------------------------------
void TmbdConnectivity::ProcessEnd( void )
{
} // TmbdConnectivity::ProcessEnd */

//------------------------------------------------------------------------------
void TmbdConnectivity::ResetRecover( void )
{
} // TmbdConnectivity::ResetRecover */

//------------------------------------------------------------------------------
const char* TmbdConnectivity::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmbdConnectivity::CompileDate */

