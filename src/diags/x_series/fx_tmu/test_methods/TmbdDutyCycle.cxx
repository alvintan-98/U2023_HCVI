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
// Module:  TmbdDutyCycle.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//
//
////////////////////////////////////////////////////////////////////////////////////

#include "TmbdDutyCycle.hxx"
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
#include "TmbdDutyCycle.mid"

#include "tmuDatalog.h"

using namespace DCV;

//---------------------------------------------------------------------

// t_testParameters[] for the DutyCycle test
#define DUTYCYCLE_RISINGEDGE_TEST_PARAMETERS                             \
  /* name  minLimit       target         maxLimit        period         pulse */  \
  { "35%",     33.5,          35.000000,     36.500000,  (  1200/30)-1, (  420/30)-1 }, \
  { "35%",     30.0,          34.166667,     38.333333,  (120000/30)-1, (42000/30)-1 }, \
  { "35%",     30.0,          34.166667,     38.333333,  ( 12000/30)-1, ( 4200/30)-1 }, \
  { "35%",     30.0,          34.166667,     38.333333,  (  1200/30)-1, (  420/30)-1 }

// t_testParameters[] for the DutyCycle test
#define DUTYCYCLE_FALLINGEDGE_TEST_PARAMETERS                             \
  /* name  minLimit       target         maxLimit        period         pulse */  \
  { "65%", 100-36.500000, 100-35.000000, 100-33.5,       (  1200/30)-1, (  420/30)-1 }, \
  { "65%", 100-38.333333, 100-34.166667, 100-30.0,       (120000/30)-1, (42000/30)-1 }, \
  { "65%", 100-38.333333, 100-34.166667, 100-30.0,       ( 12000/30)-1, ( 4200/30)-1 }, \
  { "65%", 100-38.333333, 100-34.166667, 100-30.0,       (  1200/30)-1, (  420/30)-1 }

///////////////////////////////////////////////////////////////////////
//

static unsigned int g_sample_count = 500;

class TmbdDutyCycleTest
  : public TmbdFunctionTest
{
  public:

  ////////////////////////////
  // Constructor

  TmbdDutyCycleTest(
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
      /* desc          */ "DutyCycle",
      /* units         */ '%',
      /* tmuPath       */ tmuPath,
      /* testRange     */ MSD_TMU_TEST_HIGH_CURRENT,
      /* muxMode       */ muxMode,
      /* testParams[4] */ testParams,
      /* startEdge     */ startEdge,
      /* vol           */ vol,
      /* volHyst       */ volHyst,
      /* voh           */ voh,
      /* vohHyst       */ vohHyst,
      /* vtrig         */ vtrig,
      /* vtrigHyst     */ vtrigHyst
    )
    {
      m_CAPTURED_EVENTS = g_sample_count ;
      m_ArmType = MSD_TMU_ARM_ON_STOP;
      m_ArmType = MSD_TMU_ARM_IMMEDIATELY;
      m_prescaler = 0;
    }; // end Constructor

  virtual bool TestPin();

}; // end class TmbdDutyCycleTest


///////////////////////////////////////////////////////////

bool TmbdDutyCycleTest::TestPin()
{
  int status = 0;

  // SPR 122997:  Set clock divider first, since it takes immediate effect,
  // and can cause a glitch on the TMU inputs.
  status |= EVm_SetTMUClkDiv(1 << m_prescaler);
  
  // SPR 122997:  clear the self-test generator, and leave it in a known
  // state, prior to starting the waveform that will be measured.
  status |= EVm_StopTMUSelfTestWaveform(m_pin);
  status |= EVm_StartTMUSelfTestWaveform(m_pin,
    m_selfTestRange, m_selfTestPeriod, m_selfTestPulse, 1);
  EVt_delay(TMUCK_TMU_START_SELFTEST_DELAY,"",__FILE__,__LINE__);
 
  
  status |= EVm_SetTMUDutyCycleMeasure(m_pin, m_startEdge, m_CAPTURED_EVENTS);
  status |= EVm_SetTMUArm(m_ArmType, FALSE, MSD_TMU_RISING_EDGE, m_pin);

  status |= EVm_TMUStart();
  EVt_delay(m_testDelay,"",__FILE__,__LINE__);

  // SPR 122997:  start the self-test waveform after starting the TMU.
  status |= EVm_StartTMUSelfTestWaveform(m_pin,
    m_selfTestRange, m_selfTestPeriod, m_selfTestPulse, 0);
  EVt_delay(TMUCK_TMU_START_SELFTEST_DELAY,"",__FILE__,__LINE__);


  // Additional delay for 500 captured events.   BJW
  EVt_delay(0.060 ,"",__FILE__,__LINE__);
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


  status |= EVm_StopTMUSelfTestWaveform(m_pin);
  EVt_delay(TMUCK_TMU_START_SELFTEST_DELAY,"",__FILE__,__LINE__);


  return (!m_pinPassed);

} // end TmbdDutyCycleTest::TestPin()


///////////////////////////////////////////////////////////////////////

tm_rslt TmbdDutyCycle::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.displayTestTitle("tmu_ck: DutyCycle Test");

  g_sample_count = Sample_count;

  t_testParameters testParams[2][4] = {
    { DUTYCYCLE_RISINGEDGE_TEST_PARAMETERS },
    { DUTYCYCLE_FALLINGEDGE_TEST_PARAMETERS } };

  if (Tmbdfx_DirectPathDutyCycle_Test)
  {
    Logger.displaySubTitle("tmu_ck: Direct Path DutyCycle Test");

    for (int edge = MSD_TMU_RISING_EDGE;
           edge <= MSD_TMU_FALLING_EDGE; edge++)
    {
      TmbdDutyCycleTest TestDirect(
        /* tmuPath    */ MSD_TMU_DIRECT_PATH,
        /* muxMode    */ false,
        /* testParams */ testParams[edge],
        /* startEdge  */ (MSD_TMU_EDGE) edge,
        /* vol        */ TMBD_DIRECT_VOL,
        /* volHyst    */ TMBD_DIRECT_VOL_HYST,
        /* voh        */ TMBD_DIRECT_VOH,
        /* vohHyst    */ TMBD_DIRECT_VOH_HYST,
        /* vtrig      */ TMBD_TRIG_DIRECT_VOLT,
        /* vtrigHyst  */ TMBD_TRIG_DIRECT_HYST);

      TestDirect.TestPinGroup(Test_pins);

    } // for (edge)
  } // if (Tmbdfx_DirectPathDutyCycle_Test)

  if (Tmbdfx_IndirectPathDutyCycle_Test)
  {
    Logger.displaySubTitle("tmu_ck: Indirect Path DutyCycle Test");

    for (int edge = MSD_TMU_RISING_EDGE;
           edge <= MSD_TMU_FALLING_EDGE; edge++)
    {
      TmbdDutyCycleTest TestIndirect(
        /* tmuPath    */ MSD_TMU_INDIRECT_PATH,
        /* muxMode    */ false,
        /* testParams */ testParams[edge],
        /* startEdge  */ (MSD_TMU_EDGE) edge,
        /* vol        */ TMBD_INDIRECT_VOL,
        /* volHyst    */ TMBD_INDIRECT_VOL_HYST,
        /* voh        */ TMBD_INDIRECT_VOH,
        /* vohHyst    */ TMBD_INDIRECT_VOH_HYST,
        /* vtrig      */ TMBD_TRIG_INDIRECT_VOLT,
        /* vtrigHyst  */ TMBD_TRIG_INDIRECT_HYST);

      TestIndirect.TestPinGroup(Test_pins);

    } // for (edge)
  } // if (Tmbdfx_IndirectPathDutyCycle_Test)

  Logger.displayTestSummary();
  return Logger.getTestResult();

} // TmbdDutyCycle::Execute */

//------------------------------------------------------------------------------
void TmbdDutyCycle::MakeReady( EVt_MethodStages  )
{
} // TmbdDutyCycle::MakeReady */

//------------------------------------------------------------------------------
void TmbdDutyCycle::StartUp( void )
{
} // TmbdDutyCycle::StartUp */

//------------------------------------------------------------------------------
boolean TmbdDutyCycle::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmbdDutyCycle::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmbdDutyCycle::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmbdDutyCycle::RTParamCheck */

//------------------------------------------------------------------------------
void TmbdDutyCycle::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // TmbdDutyCycle::Reset */

//------------------------------------------------------------------------------
void TmbdDutyCycle::Release( void )
{
} // TmbdDutyCycle::Release */

//------------------------------------------------------------------------------
void TmbdDutyCycle::Help( void )
{
} // TmbdDutyCycle::Help */

//------------------------------------------------------------------------------
void TmbdDutyCycle::ProgramLoad( void )
{
} // TmbdDutyCycle::ProgramLoad */

//------------------------------------------------------------------------------
void TmbdDutyCycle::ProgramUnLoad( void )
{
} // TmbdDutyCycle::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmbdDutyCycle::ProcessStart( void )
{
} // TmbdDutyCycle::ProcessStart */

//------------------------------------------------------------------------------
void TmbdDutyCycle::ProcessEnd( void )
{
} // TmbdDutyCycle::ProcessEnd */

//------------------------------------------------------------------------------
void TmbdDutyCycle::ResetRecover( void )
{
} // TmbdDutyCycle::ResetRecover */

//------------------------------------------------------------------------------
const char* TmbdDutyCycle::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmbdDutyCycle::CompileDate */

