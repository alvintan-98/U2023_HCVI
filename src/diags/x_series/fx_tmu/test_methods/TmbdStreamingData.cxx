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
// Module:  TmbdStreamingData.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//
//
////////////////////////////////////////////////////////////////////////////////////

#include <sys/utsname.h>               // for uname
#include <cmath>
#include "TmbdStreamingData.hxx"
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
#include "TmbdStreamingData.mid"

#include "tmuDatalog.h"
#include "sampleData.h"

using namespace DCV;
using namespace XS_DIAGS;

//----------------------------------------------------------

#define STREAMING_TEST_PARAMETERS \
  /* name          minLimit    target       maxLimit   period   pulse */ \
  { "",            380.0E-9,   420.0E-9,    460.0E-9, (  1200/30)-1, (  420/30)-1 }, \
  { "",          36020.0E-9, 39020.0E-9,  42020.0E-9, (120000/30)-1, (40020/30)-1 }, \
  { "",           3620.0E-9,  3920.0E-9,   4220.0E-9, ( 12000/30)-1, ( 4020/30)-1 }, \
  { "",            360.0E-9,   410.0E-9,    460.0E-9, (  1200/30)-1, (  420/30)-1 }

///////////////////////////////////////////////////////////////////////
//

static bool g_dlog_all_samples = false;

class TmbdStreamingTEDTest
  : public TmbdFunctionTest
{
  public:

  ////////////////////////////
  // Constructor

  TmbdStreamingTEDTest(
      MSD_TMU_PATH              tmuPath,
      bool                      muxMode,
      t_testParameters          testParams[4],
      MSD_TMU_EDGE              startEdge,
      double                    vol,
      double                    volHyst,
      double                    voh,
      double                    vohHyst,
      double                    vtrig,
      double                    vtrigHyst,
	  int                       events
  ) : TmbdFunctionTest(
        /* desc          */ "Streaming TED",
        /* units         */ 'S',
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
    m_CAPTURED_EVENTS = events;
    m_ArmType = MSD_TMU_ARM_ON_STOP;
	m_prescaler = 0;
  }; // end Constructor

  virtual bool TestPin();

  void LogMultiResults(int status, ev_multi_float results[],
	  unsigned int *rawdata, double period, double pulse);

}; // end class TmbdStreamingTEDTest


///////////////////////////////////////////////////////////

bool TmbdStreamingTEDTest::TestPin()
{
	if (IS_TRIGGER(m_pin))
		return (!m_pinPassed);

  int status = 0;
  unsigned int      slot = GETTMUSLOT(m_pin);
  DiagCriteriaInt   Logger;
  bool memTest = true;

  double d_pulse  = ((m_selfTestPulse + 1) * 30.0E-9);
  double d_period = (d_pulse * 3.0);

    if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

	// Clear the Self-test outputs & allow to settle.
	status |= EVm_StartTMUSelfTestWaveform(m_pin,
	  m_selfTestRange, m_selfTestPeriod, m_selfTestPulse, 1);
	EVt_delay(TMUCK_TMU_START_SELFTEST_DELAY,"",__FILE__,__LINE__);

	status |= EVm_SetTMUClkDiv(1 << m_prescaler);
	status |= EVm_SetTMUDigitizedMeasure(m_pin, m_startEdge, m_CAPTURED_EVENTS, MSD_TMU_RELATIVE );
	if (m_startEdge == MSD_TMU_RISING_EDGE)
	  status |= EVm_SetTMUArm(m_ArmType, FALSE, MSD_TMU_FALLING_EDGE, m_pin);
	else
	  status |= EVm_SetTMUArm(m_ArmType, FALSE, MSD_TMU_RISING_EDGE, m_pin);

	status |= EVm_TMUStart();
	EVt_delay(m_testDelay,"",__FILE__,__LINE__);

	status |= EVm_StartTMUSelfTestWaveform(m_pin,
	  m_selfTestRange, m_selfTestPeriod, m_selfTestPulse, 0);
	EVt_delay(TMUCK_TMU_START_SELFTEST_DELAY,"",__FILE__,__LINE__);

	// Allow additional time for the TMU to process the data
	// There's a fixed delay for overhead, plus a delay proportional to the
	// number of events (pulses) to be captured.
	EVt_delay(d_period * m_CAPTURED_EVENTS, "Event Delay", __FILE__,__LINE__);
	status |= EVm_TMUWait(TMUCK_TMU_DELAY * 1 );
	ev_multi_float *results  = new ev_multi_float[m_CAPTURED_EVENTS+1];
    unsigned int  *tempdata = new unsigned int[m_CAPTURED_EVENTS+1];

	unsigned int  *rawdata = 0;
	if (EVt_CONNECTED_TO_TESTER) {
	  // EVm_SetTMUDebugFlag(true);
	  // status |= EVm_GetTMUMeasurements(m_pin, results, &rawdata);
	  status |= EVm_GetTMUMeasurements(m_pin, results);
	  EVm_SetTMUDebugFlag(false);
	}
	else {
	  rawdata = tempdata;
	  memset(rawdata, 0, m_CAPTURED_EVENTS*sizeof(unsigned int));
	}

	LogMultiResults(status, results, rawdata, d_period, d_pulse);

	if (!m_pinPassed) {
	  BreakOnFail::create()->now("initial readback");
	}
	else {
	  BreakInTest::create()->now("initial readback");
	}

#if 0
	// For debug purposes, repeat the readback after a failure.  See if the
	// hardware problem is happening during read or write.
	if (!m_pinPassed) {
		if (EVt_CONNECTED_TO_TESTER) {
		  //status |= EVm_GetTMUMeasurements(m_pin, results, &rawdata);
		  unsigned int eventsToBurst = m_CAPTURED_EVENTS * 2 * 2;
		  //this pointer is needed to access TMBD functions
		  StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);
		  unsigned int  slot = 17;
		  unsigned int startAddress = 0;
		  STISTATUS stat = tmbdfx->ReadTMUData(slot,
			  startAddress, eventsToBurst, rawdata);
		  //STISTATUS StiTmbdfx::ReadTMUData (UINT slot, ULONG startAddress, ULONG numPoints, ULONG* samples)
		}
		else {
		  rawdata = tempdata;
		  memset(rawdata, 0, m_CAPTURED_EVENTS*sizeof(unsigned int));
		}

		printf("\nRepeat data readback:\n");
		LogMultiResults(status, results, rawdata, d_period, d_pulse);
		printf("\n\n");
		// Do this so we don't repeat the readback endlessly.  It will mess
		// up the test status, however.
		m_pinPassed = true;
	}
#endif

  delete [] results; 
  delete [] tempdata; 
  return (!m_pinPassed);

} // end TmbdStreamingTEDTest::TestPin()


///////////////////////////////////////////////////////////

void TmbdStreamingTEDTest::LogMultiResults(int status, ev_multi_float results[], unsigned int *rawdata, double period, double pulse)
{
  if (status)
  {
    LogResult(status, (double) status);
  }
  else
  {
    m_Logger.setUnit(m_units);

    // result[0] is always 0.0ns; not checked.
    int numDatalogs = 8; // Number of array elements to datalog
    int raw_index = 0;
	unsigned int prev_st0_expect = 0;
	const double clock250 = 250e-09;
	unsigned int st0_expect = 0;

	// SPR 127309:  Datalog mean and std deviation.  The distribution of all
   // samples can be inferred from these data.  Also check for any
   // out-of-limits measurements, but do not datalog them yet.
   double sum_wide = 0.0;       // for computing mean
   double sum_sq_wide = 0.0;    //  for computing std deviation
   double sum_narrow = 0.0;
   double sum_sq_narrow = 0.0;
   int wide_events = 0;
   int narrow_events = 0;
   bool failed_measurement = false;
   for (unsigned int dlogCount = 0, index=1;
      dlogCount < m_CAPTURED_EVENTS-1 ; dlogCount++, index++)
   {

      int wideNarrow = !((index & 1) ^ (static_cast<int>(m_startEdge) & 1));
      double actualPeriod = 30e-9 * (m_selfTestPeriod+1);
      double minVal = m_minLimit;
      double maxVal = m_maxLimit;
      if (wideNarrow) {
        minVal = actualPeriod - m_maxLimit;
        maxVal = actualPeriod - m_minLimit;
      }
      double tgtVal = (minVal+maxVal)/2.0;
      double measVal = results[index];
      if ( !EVt_CONNECTED_TO_TESTER) {
        measVal = tgtVal;
      }
      if ((measVal < minVal) || (measVal > maxVal) || std::isnan(measVal)) {
         // Note the failure now; datalog later.
         failed_measurement = true;
      }

      if (wideNarrow) {
         sum_wide    += measVal;
         sum_sq_wide += (measVal * measVal);
         wide_events++;
      }
      else {
         sum_narrow    += measVal;
         sum_sq_narrow += (measVal * measVal);
         narrow_events++;
      }

   }  // for dlogCount

   // Now that all measurements have been processed, calculate the mean and
   // std deviation.  
   double mean_wide  = sum_wide / wide_events;
   double mean_narrow  = sum_narrow / narrow_events;
   double sigma_wide = sqrt((sum_sq_wide / wide_events) -
      (mean_wide * mean_wide));
   double sigma_narrow = sqrt((sum_sq_narrow / narrow_events) -
      (mean_narrow * mean_narrow));

   for (int wideNarrow=0; wideNarrow<2; wideNarrow++)
   {
      // The mean is logged with test ID 20000 or 30000.
      SetTestID(20000 + (10000 * wideNarrow));
      double actualPeriod = 30e-9 * (m_selfTestPeriod+1);
      double minVal = m_minLimit;
      double maxVal = m_maxLimit;
      if (! wideNarrow) {
        // adjust limits for wide pulse
        minVal = actualPeriod - m_maxLimit;
        maxVal = actualPeriod - m_minLimit;
      }
      double tgtVal = (minVal+maxVal)/2.0;
      m_Logger.setLower( minVal);
      m_Logger.setTarget(tgtVal);
      m_Logger.setUpper( maxVal);
      double measVal = ( wideNarrow ? mean_narrow : mean_wide );
      if ( !EVt_CONNECTED_TO_TESTER) {
        measVal = tgtVal;
      }
      char buff[256];
      snprintf(buff, sizeof(buff), "TED average %s pulse %s",
         (wideNarrow ? "narrow" : "wide"), m_pinDesc);
      bool mean_passed = m_Logger.between(DCV::SlotChannel{m_slot, m_chan}, measVal, buff);
      m_pinPassed &= mean_passed;

      // Std deviation is logged with test ID 40000 or 50000.
      SetTestID(40000 + (10000 * wideNarrow));
      // Specify the test limits for std deviation as a percentage of the
      // expected pulse width.  For instance, if the pulse width is expected
      // to be 700 nsec, allow a standard deviation of 1% of 700, or 7 nsec.
      m_Logger.setLower(tgtVal * -0.01);
      m_Logger.setUpper(tgtVal *  0.01);
      tgtVal = 0.0;
      m_Logger.setTarget(tgtVal);
      measVal = ( wideNarrow ? sigma_narrow : sigma_wide );
      if ( !EVt_CONNECTED_TO_TESTER) {
        measVal = tgtVal;
      }
      snprintf(buff, sizeof(buff), "TED stdev %s pulse %s",
         (wideNarrow ? "narrow" : "wide"), m_pinDesc);
      bool sigma_passed = m_Logger.between(DCV::SlotChannel{m_slot, m_chan}, measVal, buff);
      m_pinPassed &= sigma_passed;

   }   // for wideNarrow

   // Datalog all events on request, or if any out-of-limits measurements were
   // noted previously.  We have seen failures in mid-stream.
    if ((g_dlog_all_samples) || (failed_measurement))
    {
       for (unsigned int dlogCount = 0, index=1;
          dlogCount < m_CAPTURED_EVENTS-1 ; dlogCount++, index++)
       {
        if (tr_sp->reset_flag != EVs_RUN_MODE) {
         m_pinPassed = false;
          return ;
        }

         int wideNarrow = !((index & 1) ^ (static_cast<int>(m_startEdge) & 1));
         SetTestID(10000 * wideNarrow);
         double actualPeriod = 30e-9 * (m_selfTestPeriod+1);
         double minVal = m_minLimit;
         double maxVal = m_maxLimit;
         if (wideNarrow) {
           minVal = actualPeriod - m_maxLimit;
           maxVal = actualPeriod - m_minLimit;
         }
         double tgtVal = (minVal+maxVal)/2.0;
         m_Logger.setLower( minVal);
         m_Logger.setTarget(tgtVal);
         m_Logger.setUpper( maxVal);
         double measVal = results[index];
         if ( !EVt_CONNECTED_TO_TESTER) {
           measVal = tgtVal;
         }
        char buff[256];
        // SPR 123727:  Do not include the edge number (event number) in the
        // comment, unless you also set a unique test ID for each event.  The
        // large number of unique comment strings will screw up Examinator.
        snprintf(buff, sizeof(buff), "TED %s", m_pinDesc);
         bool dlog_passed = m_Logger.between(DCV::SlotChannel{m_slot, m_chan}, measVal, buff);

        if ((dlogCount % 2) == 0) {
            // Falling edge, 1/3 of period event
           st0_expect = prev_st0_expect + static_cast<unsigned int>(static_cast<int>(pulse/clock250));
        }
        else {
           // Rising edge / beginning of period event
           st0_expect = static_cast<unsigned int>(static_cast<int>((period*(dlogCount/2)) / clock250));
           prev_st0_expect = st0_expect;
        }
        unsigned int td0_expect = 0;
        if ((! dlog_passed) && (rawdata != 0) && (dlogCount > 0) && (dlogCount < m_CAPTURED_EVENTS-1))
        {
	   // 32_to_64_porting
           printf("event %5d  raw data = 0x%08X  0x%08X\n",
             dlogCount-2, rawdata[raw_index-4], rawdata[raw_index-3]);
           printf("event %5d  raw data = 0x%08X  0x%08X  expect = 0x%08X 0x%08X\n",
             dlogCount-1, rawdata[raw_index-2], rawdata[raw_index-1],
             st0_expect, td0_expect);
           printf("event %5d  raw data = 0x%08X  0x%08X\n",
             dlogCount  , rawdata[raw_index],   rawdata[raw_index+1]);
           printf("event %5d  raw data = 0x%08X  0x%08X\n",
             dlogCount+1, rawdata[raw_index+2], rawdata[raw_index+3]);
           printf("event %5d  raw data = 0x%08X  0x%08X\n",
             dlogCount+2, rawdata[raw_index+4], rawdata[raw_index+5]);
          printf("\n");
        }
         m_pinPassed &= dlog_passed;
        raw_index += 2;
       }  // for dlogCount
    }  // g_dlog_all_samples
  }

} // end TmbdStreamingTEDTest::LogMultiResults()


///////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
tm_rslt TmbdStreamingData::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.displayTestTitle("tmu_ck: Streaming Data Test");
  Logger.dlog_printf("Sample count = %d\n", Event_Count);

  t_testParameters testParams[4] = { STREAMING_TEST_PARAMETERS };

  // copy test method member data to file-global vars.
  g_dlog_all_samples = Dlog_all_samples;

  if (Tmbdfx_DirectPathStreamingData_Test)
  {
    Logger.displaySubTitle("tmu_ck: Direct Path Streaming Data Test");

    for (int edge = MSD_TMU_RISING_EDGE;
           edge <= MSD_TMU_FALLING_EDGE; edge++)
    {
      TmbdStreamingTEDTest TestDirect(
        /* tmuPath    */ MSD_TMU_DIRECT_PATH,
        /* muxMode    */ false,
        /* testParams */ testParams,
        /* startEdge  */ (MSD_TMU_EDGE) edge,
        /* vol        */ TMBD_DIRECT_VOL,
        /* volHyst    */ TMBD_DIRECT_VOL_HYST,
        /* voh        */ TMBD_DIRECT_VOH,
        /* vohHyst    */ TMBD_DIRECT_VOH_HYST,
        /* vtrig      */ TMBD_TRIG_DIRECT_VOLT,
        /* vtrigHyst  */ TMBD_TRIG_DIRECT_HYST,
		/* events     */ Event_Count);

      TestDirect.TestPinGroup(Test_pins);
    } // for (edge)
  }

  if (Tmbdfx_IndirectPathStreamingData_Test)
  {
    Logger.displaySubTitle("tmu_ck: Indirect Path Streaming Data Test");

    for (int edge = MSD_TMU_RISING_EDGE;
           edge <= MSD_TMU_FALLING_EDGE; edge++)
    {
      TmbdStreamingTEDTest TestIndirect(
        /* tmuPath    */ MSD_TMU_INDIRECT_PATH,
        /* muxMode    */ false,
        /* testParams */ testParams,
        /* startEdge  */ (MSD_TMU_EDGE) edge,
        /* vol        */ TMBD_INDIRECT_VOL,
        /* volHyst    */ TMBD_INDIRECT_VOL_HYST,
        /* voh        */ TMBD_INDIRECT_VOH,
        /* vohHyst    */ TMBD_INDIRECT_VOH_HYST,
        /* vtrig      */ TMBD_TRIG_INDIRECT_VOLT,
        /* vtrigHyst  */ TMBD_TRIG_INDIRECT_HYST,
		/* events     */ Event_Count);

      TestIndirect.TestPinGroup(Test_pins);
    } // for (edge)
  }

  Logger.displayTestSummary();
  return Logger.getTestResult();

} // TmbdStreamingData::Execute */

//------------------------------------------------------------------------------
void TmbdStreamingData::MakeReady( EVt_MethodStages  )
{
} // TmbdStreamingData::MakeReady */

//------------------------------------------------------------------------------
void TmbdStreamingData::StartUp( void )
{
} // TmbdStreamingData::StartUp */

//------------------------------------------------------------------------------
boolean TmbdStreamingData::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmbdStreamingData::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmbdStreamingData::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmbdStreamingData::RTParamCheck */

//------------------------------------------------------------------------------
void TmbdStreamingData::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // TmbdStreamingData::Reset */

//------------------------------------------------------------------------------
void TmbdStreamingData::Release( void )
{
} // TmbdStreamingData::Release */

//------------------------------------------------------------------------------
void TmbdStreamingData::Help( void )
{
} // TmbdStreamingData::Help */

//------------------------------------------------------------------------------
void TmbdStreamingData::ProgramLoad( void )
{
} // TmbdStreamingData::ProgramLoad */

//------------------------------------------------------------------------------
void TmbdStreamingData::ProgramUnLoad( void )
{
} // TmbdStreamingData::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmbdStreamingData::ProcessStart( void )
{
} // TmbdStreamingData::ProcessStart */

//------------------------------------------------------------------------------
void TmbdStreamingData::ProcessEnd( void )
{
} // TmbdStreamingData::ProcessEnd */

//------------------------------------------------------------------------------
void TmbdStreamingData::ResetRecover( void )
{
} // TmbdStreamingData::ResetRecover */

//------------------------------------------------------------------------------
const char* TmbdStreamingData::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmbdStreamingData::CompileDate */

