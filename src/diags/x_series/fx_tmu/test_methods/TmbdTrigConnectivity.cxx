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
// Module:  TmbdTrigConnectivity.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//
//
////////////////////////////////////////////////////////////////////////////////////

#include "TmbdTrigConnectivity.hxx"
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
#include "TmbdTrigConnectivity.mid"

#include "tmuDatalog.h"

using namespace DCV;

tm_rslt TmbdTrigConnectivity::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.displayTestTitle("tmu_ck: Trigger Function Test");

  t_testParameters testParams[4] = { CONNECTIVITY_TEST_PARAMETERS };

  if (Tmbdfx_TrigDirectPathConnectivity_Test)
  {
    Logger.displaySubTitle("tmu_ck: Direct Trigger Path Function Test");

    TmbdTrigFunctionTest TestDirect(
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

  if (Tmbdfx_TrigIndirectPathConnectivity_Test)
  {
    Logger.displaySubTitle("tmu_ck: Indirect Trigger Path Function Test");

    TmbdTrigFunctionTest TestIndirect(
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

  if (Tmbdfx_TrigBuffered25VConnectivity_Test)
  {
    Logger.displaySubTitle("tmu_ck: 25V Trigger Path Function Test");

    TmbdTrigFunctionTest Test25V(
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

  if (Tmbdfx_TrigBuffered100VConnectivity_Test)
  {
    Logger.displaySubTitle("tmu_ck: 100V Trigger Path Function Test");

    TmbdTrigFunctionTest Test100V(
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

  } // if (Tmbdfx_TrigBuffered100VConnectivity_Test)

  Logger.displayTestSummary();
  return Logger.getTestResult();

} // TmbdTrigConnectivity::Execute */

//------------------------------------------------------------------------------
void TmbdTrigConnectivity::MakeReady( EVt_MethodStages  )
{
} // TmbdTrigConnectivity::MakeReady */

//------------------------------------------------------------------------------
void TmbdTrigConnectivity::StartUp( void )
{
} // TmbdTrigConnectivity::StartUp */

//------------------------------------------------------------------------------
boolean TmbdTrigConnectivity::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmbdTrigConnectivity::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmbdTrigConnectivity::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmbdTrigConnectivity::RTParamCheck */

//------------------------------------------------------------------------------
void TmbdTrigConnectivity::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // TmbdTrigConnectivity::Reset */

//------------------------------------------------------------------------------
void TmbdTrigConnectivity::Release( void )
{
} // TmbdTrigConnectivity::Release */

//------------------------------------------------------------------------------
void TmbdTrigConnectivity::Help( void )
{
} // TmbdTrigConnectivity::Help */

//------------------------------------------------------------------------------
void TmbdTrigConnectivity::ProgramLoad( void )
{
} // TmbdTrigConnectivity::ProgramLoad */

//------------------------------------------------------------------------------
void TmbdTrigConnectivity::ProgramUnLoad( void )
{
} // TmbdTrigConnectivity::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmbdTrigConnectivity::ProcessStart( void )
{
} // TmbdTrigConnectivity::ProcessStart */

//------------------------------------------------------------------------------
void TmbdTrigConnectivity::ProcessEnd( void )
{
} // TmbdTrigConnectivity::ProcessEnd */

//------------------------------------------------------------------------------
void TmbdTrigConnectivity::ResetRecover( void )
{
} // TmbdTrigConnectivity::ResetRecover */

//------------------------------------------------------------------------------
const char* TmbdTrigConnectivity::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmbdTrigConnectivity::CompileDate */

