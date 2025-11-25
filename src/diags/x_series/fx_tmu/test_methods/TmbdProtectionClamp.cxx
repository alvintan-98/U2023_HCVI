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
// Module:  TmbdProtectionClamp.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//          051213 -mpb- Rev. 1.0  Created
//          060131 -mpb- Rev. 1.1  Changed datalogger to global object.
//
////////////////////////////////////////////////////////////////////////////////////

#include "TmbdProtectionClamp.hxx"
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
#include "TmbdProtectionClamp.mid"

#include "tmuDatalog.h"

#include "InitTester.h"         // GetIDriverPointer();
#include "sys/sysmacros.h"      // For MIN (Solaris only)

#include <algorithm>

using namespace DCV;
using namespace XS_DIAGS;

//---------------------------------------------------------------------

//Diode condition at measurement point (diode conducts 10ma at 3.78V)
#define TMBD_CHECKER_PROTECTION_CLAMP_I_VALUE       (10E-3)
#define TMBD_CHECKER_PROTECTION_CLAMP_V_VALUE       (3.78)

//LIMITS
// SPR 121553:  Change upper limit for clamp test to improve Cpk, and to match
// limits used in qtmu_ck.  Opamp input voltage is okay up to 4.25 volts, if
// input current is limited (which it is).  See also SPR 125037.
#define TMBD_CHECKER_TGT_DIRECT_PROTECTION_CLAMP    TMBD_CHECKER_PROTECTION_CLAMP_V_VALUE
#define TMBD_CHECKER_MIN_DIRECT_PROTECTION_CLAMP         (3.0)
#define TMBD_CHECKER_MAX_DIRECT_PROTECTION_CLAMP         (4.24)

#define TMBD_CHECKER_TGT_INDIRECT_PROTECTION_CLAMP  TMBD_CHECKER_PROTECTION_CLAMP_V_VALUE
#define TMBD_CHECKER_MIN_INDIRECT_PROTECTION_CLAMP       (3.0)
#define TMBD_CHECKER_MAX_INDIRECT_PROTECTION_CLAMP       (4.05)

//----------------------------------------------------------
// "SeriesOhms" is for the 100 ohm resistor
// which is in series with the clamp diode.

class ClampDiodeTest : public TmbdOviTest
{
  public:
    double m_clampOhms;
    double m_targetV;
    bool m_debug;

    // Constructor
    ClampDiodeTest(
      const char*          desc,
      MSD_TMU_PATH   tmuPath,
      MSD_TMU_FILTER tmuFilter,
      double         targetV,
      double         minLimit,
      double         maxLimit,
      bool           debug,
      double         iClamp,
      double         seriesOhms
    ) : TmbdOviTest(
     /* desc              */ desc,
     /* units             */ 'V',
     /* tmuPath           */ tmuPath,
     /* tmuFilter         */ tmuFilter,
     /* tmuCalpot         */ -1,
     /* minLimit          */ minLimit,
     /* maxLimit          */ maxLimit,
     /* force             */ 0.0,
     /* clamp             */ iClamp,
     /* measurementOffset */ 0.0)
      , m_targetV(targetV)
      , m_clampOhms(seriesOhms)
      , m_debug(debug)
    {
    };

    virtual bool TestPin();
    virtual void SetTestID(int offset);

}; // end class ClampDiodeTest


//----------------------------------------------------------

void ClampDiodeTest::SetTestID(int offset)
{
  if (m_targetV > 0.0)
    TmbdOviTest::SetTestID(0);
  else
    TmbdOviTest::SetTestID(1000);
}

bool ClampDiodeTest::TestPin()
{
  const int oviSlot = GETOVISLOT(m_pin);

  // Measure the ground offset between OVI and TMBD:  force zero current into
  // the direct path TMP input, which is 50-ohm terminated, and measure the
  // resulting voltage.
  StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  double gndOffset = 0.0;
  ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_GATE_DELAY,"",__FILE__,__LINE__);
  ovi->SetCurrent(oviSlot, TMUCK_OVI_CHAN,
     0.0,
     1.5,
    -1.5,
	VI_RANGE_5MA);
  ovi->GateOn(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_SETTLING_DELAY,"",__FILE__,__LINE__);
  gndOffset = ovi->MeasureAverageVoltage(oviSlot, TMUCK_OVI_CHAN, 30);
  if (m_debug) {
    m_Logger.dlog_printf("%s gnd Offset = %fV\n",
      m_pin.GetName(), gndOffset);
  }

  // measure the current through the "50 ohm" resistor
  // and compute the actual resistance at 2.5V (or -2.5V)
  double resist_V = TMP_MAX_DIRECT_PATH_VOLTAGE - gndOffset;
  if (m_targetV < 0.0)
    resist_V = TMP_MIN_DIRECT_PATH_VOLTAGE - gndOffset;

  //StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_GATE_DELAY,"",__FILE__,__LINE__);
  ovi->SetVoltage(oviSlot, TMUCK_OVI_CHAN,
     resist_V,
     m_oviClamp,
    -m_oviClamp);
  ovi->GateOn(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_SETTLING_DELAY,"",__FILE__,__LINE__);

  double raw_I = ovi->MeasureAverageCurrent(oviSlot, TMUCK_OVI_CHAN, 30);
  double meas_I = raw_I;

  // Defend against bad readings:
  double min_Meas = resist_V / 65.0;
  double max_Meas = resist_V / 40.0;
  if (m_targetV < 0.0) {
    min_Meas = resist_V / 40.0;
    max_Meas = resist_V / 65.0;
  }
  meas_I = std::min(meas_I, max_Meas);
  meas_I = std::max(meas_I, min_Meas);
  if (m_debug) {
    m_Logger.dlog_printf("%s resist_V = %fV\n",
      m_pin.GetName(), resist_V);
    m_Logger.dlog_printf("%s   meas_I = %fma (adjusted to %fma)\n",
      m_pin.GetName(), 1000 * raw_I, 1000 * meas_I);
  }

  // Compute the actual "50 ohm" resistance
  double try_r50  = resist_V / meas_I;
  double r50      = try_r50;
  // Defend against bad readings:
  r50 = std::min(r50, 65.0);
  r50 = std::max(r50, 40.0);
  if (m_debug) {
    m_Logger.dlog_printf("%s      R50 = E / I = %f / %f = %f (adjusted to %f)\n",
      m_pin.GetName(), resist_V, meas_I, try_r50, r50);
  }

  // Compute the voltage drop across the resistor
  // which is in series with the clamp diode.
  double Iseries  = TMBD_CHECKER_PROTECTION_CLAMP_I_VALUE;
  double Vseries  = (m_clampOhms * Iseries);
  if (m_targetV < 0) {
    Vseries  = -Vseries;
    Iseries  = -Iseries;
  }

  // Compute the OVI voltage at which there will be 10ma
  // through a perfect clamp diode.
  double Vperfect = m_targetV + Vseries;
  if (m_debug) {
    m_Logger.dlog_printf("%s Vperfect = m_targetV + Vseries = %fV + %fV = %fV\n",
      m_pin.GetName(), m_targetV, Vseries, Vperfect);
  }

  // Compute the R50 current at the perfect voltage.
  double I50 = Vperfect / r50;
  if (m_debug) {
    m_Logger.dlog_printf("%s      I50 = Vperfect / r50 = %fV / %f = %fma\n",
      m_pin.GetName(), Vperfect, r50, 1000 * I50);
  }

  // Compute the current corresponding to the perfect diode.
  double Iforce = I50 + Iseries;
  // Compute the voltage if the clamp diode is open
  double Vopen  = Iforce * r50;
  if (m_debug) {
    m_Logger.dlog_printf("%s   Iforce = I50 + Iseries = %fma + (%fma) = %fma\n",
      m_pin.GetName(), 1000.0 * I50, 1000.0 * Iseries, 1000.0 * Iforce);
    m_Logger.dlog_printf("%s    Vopen = Iforce * R50 = %fma * %f = %fV\n",
      m_pin.GetName(), 1000.0 * Iforce, r50, Vopen);
    m_Logger.dlog_printf("%s   Limits = %fV min, %fV max\n",
      m_pin.GetName(), m_minLimit, m_maxLimit);
  }

  // Switch from force-voltage to force-current
  ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_SETTLING_DELAY,"",__FILE__,__LINE__);

  ovi->SetCurrent(oviSlot, TMUCK_OVI_CHAN,
     Iforce,
     std::max(fabs(Vopen+0.5), fabs(Vopen-0.5)),
    -std::max(fabs(Vopen+0.5), fabs(Vopen-0.5)));
  ovi->GateOn(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_SETTLING_DELAY,"",__FILE__,__LINE__);

  double measVal = ovi->MeasureAverageVoltage(oviSlot, TMUCK_OVI_CHAN, 10);
  // SPR 122997:  correct for ground offset
  measVal -= gndOffset;

  if ( !EVt_CONNECTED_TO_TESTER)
    measVal = Vperfect;

  double measI50     = measVal / r50;
  double Idiode      = Iforce - measI50;
  double measVser    = m_clampOhms * Idiode;
  double Vdiode      = measVal - measVser;
  if (m_debug) {
    m_Logger.dlog_printf("%s  measI50 = measVal / R50 = %f / %f = %f\n", m_pin.GetName(),
      measVal, r50, measI50);
    m_Logger.dlog_printf("%s   Idiode = Iforce - measI50 = %f - (%f) = %f\n", m_pin.GetName(),
      Iforce, measI50, Idiode);
    m_Logger.dlog_printf("%s measVser = m_clampOhms * Idiode = %f * %f = %f\n",
      m_pin.GetName(), m_clampOhms, Idiode, measVser);
    m_Logger.dlog_printf("%s   Vdiode = measVal - measVser = %f - (%f) = %f\n",
      m_pin.GetName(), measVal, measVser, Vdiode);
  }

  LogResult(0, Vdiode);

  if (!m_pinPassed) {
    BreakOnFail::create()->now(m_pinDesc);
  }
  else {
    BreakInTest::create()->now(m_pinDesc);
  }

  return (!m_pinPassed);

} // end ClampDiodeTest::TestPin()


//----------------------------------------------------------
tm_rslt TmbdProtectionClamp::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.displayTestTitle("tmu_ck: Protection Diode Test");

  if (Tmbdfx_DirectPathProtection_Test)
  {
    Logger.displaySubTitle("tmu_ck: Direct Path Positive Protection Diode Test");

    ClampDiodeTest DirectClampPos(
      /* desc       */ "Direct Path Positive Diode",
      /* tmuPath    */ MSD_TMU_DIRECT_PATH,
      /* tmuFilter  */ MSD_TMU_FILTER_NONE,
      /* targetV    */ TMBD_CHECKER_TGT_DIRECT_PROTECTION_CLAMP,
      /* minLimit   */ TMBD_CHECKER_MIN_DIRECT_PROTECTION_CLAMP,
      /* maxLimit   */ TMBD_CHECKER_MAX_DIRECT_PROTECTION_CLAMP,
      /* debug      */ Enable_debug,
      /* iClamp     */ 100e-3,
      /* seriesOhms */ 0);

    DirectClampPos.TestPinGroup(Test_pins);

    Logger.displaySubTitle("tmu_ck: Direct Path Negative Protection Diode Test");

    ClampDiodeTest DirectClampNeg(
      /* desc       */ "Direct Path Negative Diode",
      /* tmuPath    */ MSD_TMU_DIRECT_PATH,
      /* tmuFilter  */ MSD_TMU_FILTER_NONE,
      /* targetV    */ -TMBD_CHECKER_TGT_DIRECT_PROTECTION_CLAMP,
      /* minLimit   */ -TMBD_CHECKER_MAX_DIRECT_PROTECTION_CLAMP,
      /* maxLimit   */ -TMBD_CHECKER_MIN_DIRECT_PROTECTION_CLAMP,
      /* debug      */ Enable_debug,
      /* iClamp     */ 100e-3,
      /* seriesOhms */ 0);

    DirectClampNeg.TestPinGroup(Test_pins);

  }

  if (Tmbdfx_IndirectPathProtection_Test)
  {
    Logger.displaySubTitle("tmu_ck: Indirect Path Positive Protection Diode Test");

    ClampDiodeTest IndirectClampPos(
      /* desc       */ "Indirect Path Positive Diode",
      /* tmuPath    */ MSD_TMU_INDIRECT_PATH,
      /* tmuFilter  */ MSD_TMU_FILTER_100KHZ,
      /* targetV    */ TMBD_CHECKER_TGT_INDIRECT_PROTECTION_CLAMP,
      /* minLimit   */ TMBD_CHECKER_MIN_INDIRECT_PROTECTION_CLAMP,
      /* maxLimit   */ TMBD_CHECKER_MAX_INDIRECT_PROTECTION_CLAMP,
      /* debug      */ Enable_debug,
      /* iClamp     */ 100e-3,
      /* seriesOhms */ 100.0);

    IndirectClampPos.TestPinGroup(Test_pins);

    Logger.displaySubTitle("tmu_ck: Indirect Path Negative Protection Diode Test");

    ClampDiodeTest IndirectClampNeg(
      /* desc       */ "Indirect Path Negative Diode",
      /* tmuPath    */ MSD_TMU_INDIRECT_PATH,
      /* tmuFilter  */ MSD_TMU_FILTER_100KHZ,
      /* targetV    */ -TMBD_CHECKER_TGT_INDIRECT_PROTECTION_CLAMP,
      /* minLimit   */ -TMBD_CHECKER_MAX_INDIRECT_PROTECTION_CLAMP,
      /* maxLimit   */ -TMBD_CHECKER_MIN_INDIRECT_PROTECTION_CLAMP,
      /* debug      */ Enable_debug,
      /* iClamp     */ 100e-3,
      /* seriesOhms */ 100.0);

    IndirectClampNeg.TestPinGroup(Test_pins);
  }

  Logger.displayTestSummary();
  return Logger.getTestResult();

} // TmbdProtectionClamp::Execute */

//------------------------------------------------------------------------------
void TmbdProtectionClamp::MakeReady( EVt_MethodStages  )
{
} // TmbdProtectionClamp::MakeReady */

//------------------------------------------------------------------------------
void TmbdProtectionClamp::StartUp( void )
{
} // TmbdProtectionClamp::StartUp */

//------------------------------------------------------------------------------
boolean TmbdProtectionClamp::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmbdProtectionClamp::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmbdProtectionClamp::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmbdProtectionClamp::RTParamCheck */

//------------------------------------------------------------------------------
void TmbdProtectionClamp::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // TmbdProtectionClamp::Reset */

//------------------------------------------------------------------------------
void TmbdProtectionClamp::Release( void )
{
} // TmbdProtectionClamp::Release */

//------------------------------------------------------------------------------
void TmbdProtectionClamp::Help( void )
{
} // TmbdProtectionClamp::Help */

//------------------------------------------------------------------------------
void TmbdProtectionClamp::ProgramLoad( void )
{
} // TmbdProtectionClamp::ProgramLoad */

//------------------------------------------------------------------------------
void TmbdProtectionClamp::ProgramUnLoad( void )
{
} // TmbdProtectionClamp::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmbdProtectionClamp::ProcessStart( void )
{
} // TmbdProtectionClamp::ProcessStart */

//------------------------------------------------------------------------------
void TmbdProtectionClamp::ProcessEnd( void )
{
} // TmbdProtectionClamp::ProcessEnd */

//------------------------------------------------------------------------------
void TmbdProtectionClamp::ResetRecover( void )
{
} // TmbdProtectionClamp::ResetRecover */

//------------------------------------------------------------------------------
const char* TmbdProtectionClamp::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmbdProtectionClamp::CompileDate */

