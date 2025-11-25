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
// Module:  TmbdPulseWidth.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//
//
////////////////////////////////////////////////////////////////////////////////////

#include "TmbdPulseWidth.hxx"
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
#include "TmbdPulseWidth.mid"

#include "tmuDatalog.h"

using namespace DCV;
using namespace XS_DIAGS;

//---------------------------------------------------------------------

#define TMUCK_DIRECT_PULSEWIDTH_VOLT      (1.1)
#define TMUCK_INDIRECT_PULSEWIDTH_VOLT    (1.1)

///////////////////////////////////////////////////////////////////////
//

class TmbdPulseWidthTest
  : public TmbdFunctionTest
{
  public:

  ////////////////////////////
  // Constructor

  TmbdPulseWidthTest(
    MSD_TMU_PATH              tmuPath,
    bool                      muxMode,
    t_testParameters          testParams[4],
    MSD_TMU_EDGE              startEdge,
    double                    vol,
    double                    volHyst,
    double                    voh,
    double                    vohHyst,
    double                    vtrig,
    double                    vtrigHyst
  ) : TmbdFunctionTest(
      /* desc          */ "PulseWidth",
      /* units         */ 'S',
      /* tmuPath       */ tmuPath,
      /* testRange     */ MSD_TMU_TEST_HIGH_CURRENT,
      /* muxMode       */ muxMode,
      /* testParams    */ testParams,
      /* startEdge     */ startEdge,
      /* vol           */ vol,
      /* volHyst       */ volHyst,
      /* voh           */ voh,
      /* vohHyst       */ vohHyst,
      /* vtrig         */ vtrig,
      /* vtrigHyst     */ vtrigHyst
    )
    {
      m_ArmType = MSD_TMU_ARM_ON_STOP;
    }; // end Constructor

  virtual bool TestPin();

}; // end class TmbdPulseWidthTest


///////////////////////////////////////////////////////////

bool TmbdPulseWidthTest::TestPin()
{
	if (IS_TRIGGER(m_pin))
		return (!m_pinPassed);

  int status = 0;
  // SPR 122997:  Pre-scaler does not apply for single-shot measurements.
  status |= EVm_SetTMUClkDiv(1 << m_prescaler);
  if (m_startEdge == MSD_TMU_RISING_EDGE) {
    // "Top half" of waveform, rising VOH to falling VOL, arm on stop falling
    status |= EVm_SetTMUPulseWidthMeasure(m_pin, m_startEdge,
      m_CAPTURED_EVENTS, MSD_TMU_CMPHI_INPUT, MSD_TMU_CMPLO_INPUT);
    status |= EVm_SetTMUArm(m_ArmType, FALSE, MSD_TMU_FALLING_EDGE, m_pin);
  } else {
    // "Bottom half" of waveform, falling VOL to rising VOH, arm on stop rising
    status |= EVm_SetTMUPulseWidthMeasure(m_pin, m_startEdge,
      m_CAPTURED_EVENTS, MSD_TMU_CMPLO_INPUT, MSD_TMU_CMPHI_INPUT);
    status |= EVm_SetTMUArm(m_ArmType, FALSE, MSD_TMU_RISING_EDGE, m_pin);
  }

  status |= EVm_StartTMUSelfTestWaveform(m_pin,
    m_selfTestRange, m_selfTestPeriod, m_selfTestPulse, 0);
  EVt_delay(TMUCK_TMU_START_SELFTEST_DELAY,"",__FILE__,__LINE__);

  status |= EVm_TMUStart();
  EVt_delay(m_testDelay,"",__FILE__,__LINE__);

  // Allow additional time for the TMU to process the data
  status |= EVm_TMUWait(TMUCK_TMU_DELAY);
  ev_multi_float results[1];
  if (EVt_CONNECTED_TO_TESTER) {
    status |= EVm_GetTMUMeasurements(m_pin, results);
  }

  LogResult(status, results[0]);

  if (!m_pinPassed) {
    BreakOnFail::create()->now(m_pinDesc);
  }
  else {
    BreakInTest::create()->now(m_pinDesc);
  }

  return (!m_pinPassed);

} // end TmbdPulseWidthTest::TestPin()


///////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
tm_rslt TmbdPulseWidth::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.displayTestTitle("tmu_ck: PulseWidth Test");

  t_testParameters testParams[2][4] = {
    { PULSEWIDTH_RISINGEDGE_TEST_PARAMETERS },
    { PULSEWIDTH_FALLINGEDGE_TEST_PARAMETERS } };

  if (Tmbdfx_DirectPathPulseWidth_Test)
  {
    Logger.displaySubTitle("tmu_ck: Direct Path PulseWidth Test");

    for (int edge = MSD_TMU_RISING_EDGE;
           edge <= MSD_TMU_FALLING_EDGE; edge++)
    {
      TmbdPulseWidthTest TestDirect(
        /* tmuPath    */ MSD_TMU_DIRECT_PATH,
        /* muxMode    */ false,
        /* testParams */ testParams[edge],
        /* startEdge  */ (MSD_TMU_EDGE) edge,
        /* vol        */ TMUCK_DIRECT_PULSEWIDTH_VOLT,
        /* volHyst    */ TMBD_DIRECT_VOL_HYST,
        /* voh        */ TMUCK_DIRECT_PULSEWIDTH_VOLT,
        /* vohHyst    */ TMBD_DIRECT_VOH_HYST,
        /* vtrig      */ TMBD_TRIG_DIRECT_VOLT,
        /* vtrigHyst  */ TMBD_TRIG_DIRECT_HYST);

      TestDirect.TestPinGroup(Test_pins);

    } // for (edge)
  }

  if (Tmbdfx_IndirectPathPulseWidth_Test)
  {
    Logger.displaySubTitle("tmu_ck: Indirect Path PulseWidth Test");

    for (int edge = MSD_TMU_RISING_EDGE;
           edge <= MSD_TMU_FALLING_EDGE; edge++)
    {
      TmbdPulseWidthTest TestIndirect(
        /* tmuPath    */ MSD_TMU_INDIRECT_PATH,
        /* muxMode    */ false,
        /* testParams */ testParams[edge],
        /* startEdge  */ (MSD_TMU_EDGE) edge,
        /* vol        */ TMUCK_INDIRECT_PULSEWIDTH_VOLT,
        /* volHyst    */ TMBD_INDIRECT_VOL_HYST,
        /* voh        */ TMUCK_INDIRECT_PULSEWIDTH_VOLT,
        /* vohHyst    */ TMBD_INDIRECT_VOH_HYST,
        /* vtrig      */ TMBD_TRIG_INDIRECT_VOLT,
        /* vtrigHyst  */ TMBD_TRIG_INDIRECT_HYST);

      TestIndirect.TestPinGroup(Test_pins);

    } // for (edge)
  }

  Logger.displayTestSummary();
  return Logger.getTestResult();

} // TmbdPulseWidth::Execute */

//------------------------------------------------------------------------------
void TmbdPulseWidth::MakeReady( EVt_MethodStages  )
{
} // TmbdPulseWidth::MakeReady */

//------------------------------------------------------------------------------
void TmbdPulseWidth::StartUp( void )
{
} // TmbdPulseWidth::StartUp */

//------------------------------------------------------------------------------
boolean TmbdPulseWidth::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmbdPulseWidth::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmbdPulseWidth::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmbdPulseWidth::RTParamCheck */

//------------------------------------------------------------------------------
void TmbdPulseWidth::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // TmbdPulseWidth::Reset */

//------------------------------------------------------------------------------
void TmbdPulseWidth::Release( void )
{
} // TmbdPulseWidth::Release */

//------------------------------------------------------------------------------
void TmbdPulseWidth::Help( void )
{
} // TmbdPulseWidth::Help */

//------------------------------------------------------------------------------
void TmbdPulseWidth::ProgramLoad( void )
{
} // TmbdPulseWidth::ProgramLoad */

//------------------------------------------------------------------------------
void TmbdPulseWidth::ProgramUnLoad( void )
{
} // TmbdPulseWidth::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmbdPulseWidth::ProcessStart( void )
{
} // TmbdPulseWidth::ProcessStart */

//------------------------------------------------------------------------------
void TmbdPulseWidth::ProcessEnd( void )
{
} // TmbdPulseWidth::ProcessEnd */

//------------------------------------------------------------------------------
void TmbdPulseWidth::ResetRecover( void )
{
} // TmbdPulseWidth::ResetRecover */

//------------------------------------------------------------------------------
const char* TmbdPulseWidth::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmbdPulseWidth::CompileDate */

