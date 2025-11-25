#ifdef    FX1
//******************************************************************************
//
//  Module : tmuckDutIO.cpp
//  Purpose: Shared Source file for tmuckDutIO and connect_ck
//
//**********************************************************
//                        WARNING
//
//  This file is compiled twice.
//  1) It is compiled as-is, into the Fx1DutSiteChecker
//  2) It is #included in the tmu_ck program,
//     /vobs/src/diags/x_series/fx_tmu/test_methods/tmuckDutIO.cxx
//
//  Changes must be compiled and tested in both places.
//**********************************************************

// History
// 08 Jun 07 Lew Mullen     Adapted for Interconnect test.
// 08 Jun 07 Lew Mullen     Clearcase version 1 copied intact
//                          from the original tmuckDutIO.cxx
//                          version /main/lmullen_PMOS_113469/8
//**********************************************************

#include "Pgid.hxx"                   // For EV_Pgid
#include "evIterator.hxx"             // For evPinIterator
#include "DiagHwAccess.hxx"           // For tr_write_int()
#include "LbSupport.h"                // For DcvLoadboardInterface, etc
#ifndef    SKIP_INTERCONNECT_INTERFACE
#include "TestExecApi.h"              // For tester->
#include "UilbDutSiteChecker.h"       // for tr_write_int()
#endif  /* SKIP_INTERCONNECT_INTERFACE */

#ifndef   EVM_TMU_H
// For EVm_ConnectTMUDirectPath(), etc :
#include "msd/etic/EVm_TMU.h"
#endif /* EVM_TMU_H */

//----------------------------------------------------------

//----------------------------------------------------------

#define TMU_CHICKLET_VCCMAX                (3.6)
#define TMU_CHICKLET_VCCNOM                (3.3)
#define TMU_CHICKLET_VCCMIN                (3.2)
#define TMU_CHICKLET_BUFFER_VCLAMP_HI      (TMU_CHICKLET_VCCMAX + 0.2)
#define TMU_CHICKLET_BUFFER_VCLAMP_LO      (0.0 - 0.2)
#define TMU_CHICKLET_BUFFER_CURRENT        (20.0E-3)
#define TMU_CHICKLET_BUFFER_FETRES         (43.2/3 + 2.0)
#define TMU_CHICKLET_BUFFER_SRCRES         (43.2/3 + TMU_CHICKLET_BUFFER_FETRES)
#define TMU_CHICKLET_BUFFER_SRCRES_VDROP   (TMU_CHICKLET_BUFFER_SRCRES * TMU_CHICKLET_BUFFER_CURRENT)

#define TMU_CHICKLET_BUFFER_VOL_MIN         (0.1)
#define TMU_CHICKLET_BUFFER_VOL_TGT         (0.4)
#define TMU_CHICKLET_BUFFER_VOL_MAX         (1.0)

#define TMU_CHICKLET_BUFFER_VOH_MIN         (2.2)
#define TMU_CHICKLET_BUFFER_VOH_TGT         (3.1)
#define TMU_CHICKLET_BUFFER_VOH_MAX         (3.6)

#define TMU_CHICKLET_LOWV_CAL_SIGNAL_HI     (2.5)
#define TMU_CHICKLET_LOWV_CAL_SIGNAL_LO     (0.3)
#define TMU_CHICKLET_LOWV_CAL_SIGNAL_MARGIN (0.6)
#define TMU_CHICKLET_LOWV_LEAKAGE_VOLTAGES  \
  TMU_CHICKLET_LOWV_CAL_SIGNAL_HI + TMU_CHICKLET_LOWV_CAL_SIGNAL_MARGIN, \
  TMU_CHICKLET_LOWV_CAL_SIGNAL_HI,                                        \
  0.0,                                                                     \
  TMU_CHICKLET_LOWV_CAL_SIGNAL_LO,                                        \
  TMU_CHICKLET_LOWV_CAL_SIGNAL_LO - TMU_CHICKLET_LOWV_CAL_SIGNAL_MARGIN

// Use the same ranges and clamp value as tmu levels cal:
#define TMU_CHICKLET_LEAKAGE_IRANGE            (VI_RANGE_50MA)
#define TMU_CHICKLET_LEAKAGE_ICLAMP            (0.050)     //  50mA
#define TMU_CHICKLET_LEAKAGE_SETTLETIME        (0.020)     //  20ms
#define TMU_CHICKLET_LEAKAGE_TGT               (0.0)
#define TMU_CHICKLET_LEAKAGE_MAX               (0.004)     //  4mA
#define TMU_CHICKLET_LEAKAGE_MIN               (-0.004)    // -4mA

// Measure the 1k resistors on the cbits (one at a time)
// Circuit has 15 parallel (1k + 33K) resistors with diode to +5V,
//                plus one (   1k   ) resistor  to buffered 0V
// The 15 parallel (1k + 33K) have no effect since ForceV is also 5V
#define TMU_CBIT_DRIVE_FORCEV      (5.0)
#define TMU_CBIT_DRIVE_IRANGE      (VI_RANGE_50MA)
#define TMU_CBIT_DRIVE_ICLAMP      (0.010)     //  10mA
#define TMU_CBIT_DRIVE_SETTLETIME  (0.020)     //  20ms
#define TMU_CBIT_DRIVE_TGT         (0.004750)
#define TMU_CBIT_DRIVE_TOLERANCE   (0.000500)  // ~10%
#define TMU_CBIT_DRIVE_MAX         (TMU_CBIT_DRIVE_TGT+TMU_CBIT_DRIVE_TOLERANCE)
#define TMU_CBIT_DRIVE_MIN         (TMU_CBIT_DRIVE_TGT-TMU_CBIT_DRIVE_TOLERANCE)

// Measure each 33k pullup resistor, one at a time.
// Circuit has 15 parallel (   1k   ) resistors to buffered 0V,
//                plus one (1k + 33K) resistors with diode to +5V
// The 15 parallel (1k) have no effect since ForceV is also 0V
// Diode is approximately 0.93V at 2ma
#define TMU_CBIT_PULLUP_FORCEV     (0.0)
#define TMU_CBIT_PULLUP_IRANGE     (VI_RANGE_500UA)
#define TMU_CBIT_PULLUP_ICLAMP     (0.0005)       // 500uA
#define TMU_CBIT_PULLUP_SETTLETIME (0.020)        //  20ms
#define TMU_CBIT_PULLUP_TGT        (-122.0E-6)
#define TMU_CBIT_PULLUP_TOLERANCE  (  30.5E-6)
#define TMU_CBIT_PULLUP_MAX        (TMU_CBIT_PULLUP_TGT+TMU_CBIT_PULLUP_TOLERANCE)
#define TMU_CBIT_PULLUP_MIN        (TMU_CBIT_PULLUP_TGT-TMU_CBIT_PULLUP_TOLERANCE)

#define TMU_CBIT_VOL_FORCEI        (0.000001)
#define TMU_CBIT_VOL_VCLAMP        (2.0)
#define TMU_CBIT_VOL_IRANGE        TMU_CBIT_PULLUP_IRANGE
#define TMU_CBIT_VOL_SETTLETIME    (0.02)
#define TMU_CBIT_VOL_TGT           (0.004)
#define TMU_CBIT_VOL_TOLERANCE     (0.100)
#define TMU_CBIT_VOL_MIN           (-TMU_CBIT_VOL_TOLERANCE)
#define TMU_CBIT_VOL_MAX           ( TMU_CBIT_VOL_TOLERANCE)

// Direct path
#define TMU_CHECKER_TGT_DIRECT_IMPEDANCE  52.5
#define TMU_CHECKER_MIN_DIRECT_IMPEDANCE  49.0 
#define TMU_CHECKER_MAX_DIRECT_IMPEDANCE  56.0

// The chicklet is still in the circuit,
// so use the same leakage limits as the Chicklet test
#define TMU_DUTIO_VOLTAGE                  (2.5)
#define TMU_DUTIO_ICLAMP                   (100E-3)
#define TMU_DUTIO_OPEN_LEAKAGE_IRANGE      (TMU_CHICKLET_LEAKAGE_IRANGE)
#define TMU_DUTIO_OPEN_LEAKAGE_ICLAMP      (TMU_CHICKLET_LEAKAGE_ICLAMP)
#define TMU_DUTIO_OPEN_LEAKAGE_SETTLETIME  (TMU_CHICKLET_LEAKAGE_SETTLETIME)

#define TMU_DUTIO_DIRECT_TRACE_RESISTANCE_TGT  ( 4.0)
#define TMU_DUTIO_DIRECT_TRACE_RESISTANCE_MIN  ( 1.0)
#define TMU_DUTIO_DIRECT_TRACE_RESISTANCE_MAX  ( 9.0)

#define TMU_DUTIO_DIRECT_RESISTANCE_TGT (TMU_CHECKER_TGT_DIRECT_IMPEDANCE + TMU_DUTIO_DIRECT_TRACE_RESISTANCE_TGT)
#define TMU_DUTIO_DIRECT_RESISTANCE_MIN (TMU_CHECKER_MIN_DIRECT_IMPEDANCE + TMU_DUTIO_DIRECT_TRACE_RESISTANCE_MIN)
#define TMU_DUTIO_DIRECT_RESISTANCE_MAX (TMU_CHECKER_MAX_DIRECT_IMPEDANCE + TMU_DUTIO_DIRECT_TRACE_RESISTANCE_MAX)

#define TMU_DUTIO_OPEN_LEAKAGE_TGT             (TMU_CHICKLET_LEAKAGE_TGT)
#define TMU_DUTIO_OPEN_LEAKAGE_MAX             (TMU_CHICKLET_LEAKAGE_MAX)
#define TMU_DUTIO_OPEN_LEAKAGE_MIN             (TMU_CHICKLET_LEAKAGE_MIN)

//----------------------------------------------------------

#ifndef TMUCK_OVI_CHAN

#define TMUCK_OVI_CHAN                 2

#define TMP_MIN_DIRECT_PATH_VOLTAGE          (-2.5)
#define TMP_MAX_DIRECT_PATH_VOLTAGE          (2.5)
#define TMP_MIN_BUFFERED_PATH_100V_VOLTAGE   (-15.0)
#define TMP_MAX_BUFFERED_PATH_100V_VOLTAGE   (100.0)

#define TMUCK_OVI_RELAY_DELAY                (10e-3)
#define TMUCK_OVI_GATE_DELAY                 (10e-3)
#define TMUCK_TMU_RELAY_DELAY                (10e-3)
#define TMUCK_OVI_SETTLING_DELAY             (10e-3)

#endif /* !TMUCK_OVI_CHAN */

//----------------------------------------------------------

#define LED    (0xFE)
#define K1_K2  (0x6F) // A2 and A4 low
#define K3_K4  (0x77) // A1 and A4 low
#define K5_OE  (0xDF)
#define TMUCK_DUTIO_CHICKLET_OVI_TO_BUFFER (LED & K1_K2 & K5_OE)
#define TMUCK_DUTIO_CHICKLET_OVI_TO_DUTIO  (LED & K1_K2)
#define TMUCK_DUTIO_CHICKLET_OVI_TO_CBITS  (LED & K3_K4)
#define TMUCK_DUTIO_CHICKLET_DISCONNECT    ((UCHAR)(0xFF))
#define CBIT_ON                            (0x01FF01FF)
#define CBIT_OFF                           (0x01000100)

#define TMUCK_DUTIO_SELF_TEST_LOW    (0x4)
#define TMUCK_DUTIO_SELF_TEST_HI     (0x7)
#define TMUCK_DUTIO_VTRIG_VOLT       (1.250)
#define TMUCK_DUTIO_VTRIG_HYST       (0.050)

//----------------------------------------------------------

#define TMP_CHANS_PER_SLOT           (3)
#define TMP_CBITS_PER_SLOT          (16)

#define RESET_PUSHED            (tr_sp->reset_flag != EVs_RUN_MODE)

//----------------------------------------------------------
// These are copies from tm_global.h,
// which contains error messages if included in this file.

#ifndef   EVt_CONNECTED_TO_TESTER
#define   EVt_CONNECTED_TO_TESTER (tr_sp->hwp_to_hw)
#endif /* EVt_CONNECTED_TO_TESTER */

extern void EVt_delay(const float value, const char* TM_id, const char* file, const int32 line);

//---------------------------------------------------------------------
//   Tmuck_LoadboardID_Test()
//---------------------------------------------------------------------
// If the wrong loadboard, or no loadboard, is installed,
//   * This function does no tests, i.e. no DLog()'s,
//     so the overall DutIO test returns "not tested",
//   * Prints the actual and expected loadboard ID's.
//   * Prints "skipping DutIO test"
//   * Returns FALSE (loadboard_is_wrong)
// If a valid loadboard is installed,
//   * Prints the loadboard ID
//   * Returns TRUE
// This function is shared by tmu_ck and connect_ck.
//
// Centaur loadboards (1015,1016) prior to 974-101x-xx-DA not support TMBD3
// Centaur 974-1013 and 974-1112 adapters prior to 974-1112-01 do not support TMBD3
#define CENTAUR_LOADBOARD_REV_WITH_TMBD3    "DA"
#define CENTAUR_1112_VERS_WITH_TMBD3         1

BOOL Tmuck_LoadboardID_Test(int tmbdSlot)
{
  BOOL lbOK = DcvLoadboardInterface::IsInstrumentCompatible(tmbdSlot);
  if (!lbOK) {
    return FALSE;
  }

  bool isCentaur = DcvLoadboardInterface::IsCentaur();
  if (!isCentaur) {
    return TRUE;
  }

  LB_TYPE         adapterType    = DcvLoadboardInterface::GetAdapterType();
  StiFlashHeader *adapterEEprom  = DcvLoadboardInterface::GetAdapterEEprom(); 
  string          adapterDesc    = DcvLoadboardFeatures::getDescription(adapterType);
  const char     *adapterPartNum = adapterEEprom->GetPartNumber();

  bool adapterOK   = true;
  bool loadboardOK = true;
  do // while false ... used here to reduce if/else nesting
  {
    adapterOK = ((adapterType == TB_CENTAUR_ADAPT1) || (adapterType == TB_CENTAUR_ADAPT2));
    if (!adapterOK) {
      tester->DLogTestMessage(1, "  Unrecognized transition board %s", adapterPartNum);
      break;
    }

    adapterOK = (adapterType != TB_CENTAUR_ADAPT1);
    if (!adapterOK) {
      tester->DLogTestMessage(1, "  \"%s\" (%s) does not support TMBD3",
        adapterDesc.c_str(), adapterPartNum);
      break;
    }

    const char *adapterVersionStr  = adapterEEprom->GetBoardVersion(); // "00"
    int         adapterVersionNum  = atoi(adapterVersionStr);

    adapterOK = (adapterVersionNum >= CENTAUR_1112_VERS_WITH_TMBD3);
    if (!adapterOK) {
      tester->DLogTestMessage(1, "  \"%s\" version %d (%s-%s) does not support TMBD3",
        adapterDesc.c_str(), adapterVersionNum, adapterPartNum, adapterVersionStr);
      adapterOK = false;
      break;
    }

    LB_TYPE         loadbrdType        = DcvLoadboardInterface::GetLoadboardType();
    string          loadbrdDesc        = DcvLoadboardFeatures::getDescription(loadbrdType);
    StiFlashHeader *loadbrdEEprom      = DcvLoadboardInterface::GetLoadboardEEprom(); 
    const char     *loadbrdPartNum     = loadbrdEEprom->GetPartNumber();
    const char     *loadbrdVersionStr  = loadbrdEEprom->GetBoardVersion();  // e.g. "01"
    const char     *loadbrdRevisionStr = loadbrdEEprom->GetBoardRevision(); // e.g. "DA"

    int compareVal = strcmp(loadbrdRevisionStr, CENTAUR_LOADBOARD_REV_WITH_TMBD3);
    loadboardOK = (compareVal >= 0);
    if (!loadboardOK) {
      tester->DLogTestMessage(1, "  \"%s\" revision -%s (%s-%s-%s) does not support TMBD3",
        loadbrdDesc.c_str(), loadbrdRevisionStr, loadbrdPartNum, loadbrdVersionStr, loadbrdRevisionStr);
    }

  } while (false);

  if (loadboardOK && adapterOK) {
    return true;
  }

  tester->DLogTestMessage(1,
    "  When using the Centaur Transition Board, TMBD3 requires\n"
    "  %s (%s) version -%02d or higher\n"
    "  with %s (%s) revision -%s or higher\n"
    "   or  %s (%s) revision -%s or higher\n",
    DcvLoadboardFeatures::getPartNum(TB_CENTAUR_ADAPT2).c_str(),
    DcvLoadboardFeatures::getDescription(TB_CENTAUR_ADAPT2).c_str(),
    CENTAUR_1112_VERS_WITH_TMBD3,
    DcvLoadboardFeatures::getPartNum(LB_CENTAUR_CAGE0).c_str(),
    DcvLoadboardFeatures::getDescription(LB_CENTAUR_CAGE0).c_str(),
    CENTAUR_LOADBOARD_REV_WITH_TMBD3,
    DcvLoadboardFeatures::getPartNum(LB_CENTAUR_CAGE1).c_str(),
    DcvLoadboardFeatures::getDescription(LB_CENTAUR_CAGE1).c_str(),
    CENTAUR_LOADBOARD_REV_WITH_TMBD3);

  return false;

} // end Tmuck_LoadboardID_Test()


//---------------------------------------------------------------------
// Tmuck_ChickletID_Test()
//---------------------------------------------------------------------
// Returns TRUE on pass; FALSE on fail

BOOL Tmuck_ChickletID_Test(const int InstSlot)
{
  // IsChickletCompatible() issues found v.s. expected messages
  bool chickletOK = DcvLoadboardInterface::IsChickletCompatible(InstSlot);
  return chickletOK;

} // end Tmuck_ChickletID_Test()

UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
int ResTypeTMU = mgr->GetResourceType("FXTMU");
int FirstFxtmuRes = mgr->GetFirstResource(ResTypeTMU);

//----------------------------------------------------------
// Tmuck_DutIO_Interconnect_Test
//----------------------------------------------------------
BOOL Tmuck_DutIO_Interconnect_Test(int tmbdSlot)
{
  tester->DLogSetChansPerSlot(TMP_CHANS_PER_SLOT+1);

  BOOL pass_overall = TRUE;

  // Turn the Chicklet driver off to avoid current when closing the relays:

  unsigned int chickletSlot = instrumentSlotToLbSlot(tmbdSlot);
  Chicklet chicklet(chickletSlot);
  chicklet.WritePort(TMUCK_DUTIO_CHICKLET_DISCONNECT);
  
  StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);

  unsigned int oviSlot = OviSlotForCageSlot(tmbdSlot);
  ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
  EVt_delay(TMUCK_OVI_RELAY_DELAY,
      "OVI Relay delay", __FILE__,__LINE__);

  // Make sure the OVI is off before connecting/Chans
  ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_GATE_DELAY,"OVI Gate delay",__FILE__,__LINE__);

  // Connect the OVI to the chicklet
  ovi->Connect(oviSlot, TMUCK_OVI_CHAN, VI_REMOTE);
  EVt_delay(TMUCK_OVI_RELAY_DELAY,
      "OVI Relay delay", __FILE__,__LINE__);

  // Close the Chicklet OVI FETs
  chicklet.WritePort(TMUCK_DUTIO_CHICKLET_OVI_TO_DUTIO);

  unsigned int cage = tmbdSlot/32;
  for (int channel = 1; channel <= TMP_CHANS_PER_SLOT; channel++)
  {
    //int tchan = FXTMU1_A + TMP_CHANS_PER_SLOT*cage + channel - 1;
    int tchan = FirstFxtmuRes + TMP_CHANS_PER_SLOT*cage + channel - 1;
    EV_Pgid pin;
    pin.TCToPgid(tchan);

    // Connect the direct path, to get the 50 ohm load.

    EVm_ConnectTMUDirectPath(pin,
      MSD_TMU_FILTER_NONE,
      TMP_MIN_DIRECT_PATH_VOLTAGE,
      TMP_MAX_DIRECT_PATH_VOLTAGE);
    EVt_delay(TMUCK_TMU_RELAY_DELAY,
        "Relay settling time", __FILE__,__LINE__);

    EVm_ConnectTMUDutPath(pin);
    EVt_delay(TMUCK_TMU_RELAY_DELAY,
        "Relay settling time", __FILE__,__LINE__);
    // Force zero volts over the selected direct path
    ovi->SetVoltage(oviSlot, TMUCK_OVI_CHAN,
       0.0,
       TMU_DUTIO_ICLAMP,
      -TMU_DUTIO_ICLAMP,
       VI_RANGE_1A, VI_RANGE_16V);
    EVt_delay(TMUCK_OVI_SETTLING_DELAY,
        "DutIO Force 0V settling time", __FILE__,__LINE__);

    ovi->GateOn(oviSlot, TMUCK_OVI_CHAN);
    EVt_delay(TMUCK_OVI_GATE_DELAY,"OVI Gate delay",__FILE__,__LINE__);

    double izero = ovi->MeasureCurrent(oviSlot, TMUCK_OVI_CHAN);

    // Force a positive test voltage via the loadboard
    ovi->SetVoltage(oviSlot, TMUCK_OVI_CHAN,
       TMU_DUTIO_VOLTAGE,
       TMU_DUTIO_ICLAMP,
      -TMU_DUTIO_ICLAMP,
       VI_RANGE_1A, VI_RANGE_16V);
    EVt_delay(TMUCK_OVI_SETTLING_DELAY,
        "DutIO ForceV settling time", __FILE__,__LINE__);

    double ipos = ovi->MeasureCurrent(oviSlot, TMUCK_OVI_CHAN);

    // Calculate the impedance
    // Avoid divide-by zero and/or ridiculously large values
    double measI = fabs(ipos - izero);
    double measVal = 99.9999999E+6;
    if (measI > (TMU_DUTIO_VOLTAGE / measVal))
    {
      measVal = TMU_DUTIO_VOLTAGE / measI;
    }
    if (!EVt_CONNECTED_TO_TESTER)
    {
      measVal = TMU_DUTIO_DIRECT_RESISTANCE_TGT;
    }

    int TestID = 300000 + 10000;
    BOOL pass_test = tester->DLog(TestID, "FXTMP Dut IO relay closed", measVal,
	  TMU_DUTIO_DIRECT_RESISTANCE_MIN,
	  TMU_DUTIO_DIRECT_RESISTANCE_MAX, U_Ohms, 
	  "resistance", tmbdSlot, channel);
    pass_overall &= pass_test;

#ifdef    TMUCK_DUTIO_CREATE_BREAKPOINTS
    if (!pass_test) {
      BreakOnFail::create()->now("DutIO relay closed");
    } else {
      BreakInTest::create()->now("DutIO relay closed");
    }
#endif /* TMUCK_DUTIO_CREATE_BREAKPOINTS */

    // Force zero volts over the selected direct path
    ovi->SetVoltage(oviSlot, TMUCK_OVI_CHAN,
       0.0,
       TMU_DUTIO_ICLAMP,
      -TMU_DUTIO_ICLAMP,
       VI_RANGE_1A, VI_RANGE_16V);
    EVt_delay(TMUCK_OVI_SETTLING_DELAY,
        "DutIO Force 0 settling time", __FILE__,__LINE__);

    ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
    EVt_delay(TMUCK_OVI_GATE_DELAY,"OVI Gate delay",__FILE__,__LINE__);

    EVm_DisconnectTMUPath(pin);
    EVt_delay(TMUCK_TMU_RELAY_DELAY,
        "Relay settling time", __FILE__,__LINE__);

  } // end for (channel)

  for (int channel = 1; channel <= TMP_CHANS_PER_SLOT; channel++)
  {
    //int tchan = FXTMU1_A + TMP_CHANS_PER_SLOT*cage + channel - 1;
    int tchan = FirstFxtmuRes + TMP_CHANS_PER_SLOT*cage + channel - 1;
    EV_Pgid pin;
    pin.TCToPgid(tchan);

    // Connect the 100V path, so there is a 1M ohm load
    // on the other side of each IO relay.

    EVm_ConnectTMUBufferedPath(pin,
      MSD_TMU_FILTER_100KHZ,
      TMP_MIN_BUFFERED_PATH_100V_VOLTAGE,
      TMP_MAX_BUFFERED_PATH_100V_VOLTAGE);

    EVt_delay(TMUCK_TMU_RELAY_DELAY,
        "Relay settling time", __FILE__,__LINE__);
  }

  // Measure relay leakage, with DUT relay open.
  //
  // Since all of the channels are shorted on the Chicklet,
  // this loop isolates stuck-closed relays by putting
  // 50 ohms to ground on the other side of the relay
  // being measured, and 1Mohm to ground on the others.

  for (int channel = 1; channel <= TMP_CHANS_PER_SLOT; channel++)
  {
    //int tchan = FXTMU1_A + TMP_CHANS_PER_SLOT*cage + channel - 1;
    int tchan = FirstFxtmuRes + TMP_CHANS_PER_SLOT*cage + channel - 1;
    EV_Pgid pin;
    pin.TCToPgid(tchan);

    // Connect the Direct (2.5V) path, so there is 50 ohms
    // to ground on the other side of the IO relay.
    // The 50 ohm resistor will not affect the measurement
    // unless the relay is stuck closed.

    EVm_ConnectTMUDirectPath(pin,
      MSD_TMU_FILTER_NONE,
      TMP_MIN_DIRECT_PATH_VOLTAGE,
      TMP_MAX_DIRECT_PATH_VOLTAGE);

    EVt_delay(TMUCK_TMU_RELAY_DELAY,
        "Relay settling time", __FILE__,__LINE__);
    // Force a positive test voltage via the loadboard
    ovi->SetVoltage(oviSlot, TMUCK_OVI_CHAN,
       TMU_DUTIO_VOLTAGE,
       TMU_DUTIO_OPEN_LEAKAGE_ICLAMP,
      -TMU_DUTIO_OPEN_LEAKAGE_ICLAMP,
       TMU_DUTIO_OPEN_LEAKAGE_IRANGE,
       VI_RANGE_16V);

    EVt_delay(TMUCK_OVI_SETTLING_DELAY,
        "DutIO Leakage settling time", __FILE__,__LINE__);

    ovi->GateOn(oviSlot, TMUCK_OVI_CHAN);
    EVt_delay(TMUCK_OVI_GATE_DELAY,"OVI Gate delay",__FILE__,__LINE__);

    double measVal = ovi->MeasureCurrent(oviSlot, TMUCK_OVI_CHAN);

    int TestID = 300000 + 11000;
    BOOL pass_test = tester->DLog(TestID, "FXTMP Dut IO relay open", measVal,
      TMU_DUTIO_OPEN_LEAKAGE_MIN,
      TMU_DUTIO_OPEN_LEAKAGE_MAX, U_A,
	  "leakage", tmbdSlot, channel);
    pass_overall &= pass_test;

#ifdef    TMUCK_DUTIO_CREATE_BREAKPOINTS
    if (!pass_test) {
      BreakOnFail::create()->now("DutIO relay open leakage");
    } else {
      BreakInTest::create()->now("DutIO relay open leakage");
    }
#endif /* TMUCK_DUTIO_CREATE_BREAKPOINTS */
    
    // Force zero volts over the selected direct path
    ovi->SetVoltage(oviSlot, TMUCK_OVI_CHAN,
       0.0,
       TMU_DUTIO_OPEN_LEAKAGE_ICLAMP,
      -TMU_DUTIO_OPEN_LEAKAGE_ICLAMP,
       TMU_DUTIO_OPEN_LEAKAGE_IRANGE,
       VI_RANGE_16V);
    EVt_delay(TMUCK_OVI_SETTLING_DELAY,
      "DutIO Leakage settling time", __FILE__,__LINE__);

    ovi->GateOn(oviSlot, TMUCK_OVI_CHAN);
    EVt_delay(TMUCK_OVI_GATE_DELAY,"OVI Gate delay",__FILE__,__LINE__);

    // Switch back to the 1 Meg ohm resistor
    EVm_ConnectTMUBufferedPath(pin,
      MSD_TMU_FILTER_100KHZ,
      TMP_MIN_BUFFERED_PATH_100V_VOLTAGE,
      TMP_MAX_BUFFERED_PATH_100V_VOLTAGE);
    EVt_delay(TMUCK_TMU_RELAY_DELAY,
      "Relay settling time", __FILE__,__LINE__);
  } // end for (channel)

  // Make sure the IO relays are all open
  for (int channel = 1; channel <= TMP_CHANS_PER_SLOT; channel++)
  {
    //int tchan = FXTMU1_A + TMP_CHANS_PER_SLOT*cage + channel - 1;
    int tchan = FirstFxtmuRes + TMP_CHANS_PER_SLOT*cage + channel - 1;
    EV_Pgid pin;
    pin.TCToPgid(tchan);

    EVm_DisconnectTMUPath(pin);
    EVt_delay(TMUCK_TMU_RELAY_DELAY,
        "Relay settling time", __FILE__,__LINE__);
 } // end for (channel)

  // Disconnect OVI from LB
  ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
  ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_OPEN);
  ovi->Disconnect(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_RELAY_DELAY,
      "Ovi relay delay", __FILE__,__LINE__);

  // Disconnect the FETs and buffers and turn off the LED
  chicklet.WritePort(TMUCK_DUTIO_CHICKLET_DISCONNECT);
  return pass_overall;

} // end Tmuck_DutIO_Interconnect_Test()


//----------------------------------------------------------
// Tmuck_Chicklet_CalCircuit_Test()
//   Tests the part of the chicklet used by Calibration
//   * K1,K2 closed, K3,K4,K5 open
//   * Checks leakage at the calibration voltages
//   * Checks voltage loss at the calibration voltages
//----------------------------------------------------------
BOOL Tmuck_Chicklet_CalCircuit_Test(int tmbdSlot)
{
  BOOL pass_overall = TRUE;
  unsigned int oviSlot  = OviSlotForCageSlot(tmbdSlot);
  unsigned int chickletSlot = instrumentSlotToLbSlot(tmbdSlot);

  tester->DLogSetChansPerSlot(TMP_CHANS_PER_SLOT+1);

  StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
  ovi->Disconnect(oviSlot, TMUCK_OVI_CHAN);
  ovi->SetRelays(oviSlot, TMUCK_OVI_CHAN,
    OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);

  Chicklet chicklet(chickletSlot);
  chicklet.WritePort(TMUCK_DUTIO_CHICKLET_DISCONNECT);

  unsigned int cage = tmbdSlot/32;
//  for (UINT tchan  = (FXTMU1_A    + TMP_CHANS_PER_SLOT*cage);
//            tchan <= (FXTMU1_TRIG + TMP_CHANS_PER_SLOT*cage); tchan++)
  for (UINT tchan  = (FirstFxtmuRes    + TMP_CHANS_PER_SLOT*cage);
	        tchan <= (FirstFxtmuRes + 2 + TMP_CHANS_PER_SLOT*cage); tchan++)
  {
    EV_Pgid pin;
    pin.TCToPgid(tchan);
    EVm_DisconnectTMUPath(pin);
  } // end for (tchan)

  // Connect the OVI to the chicklet
  ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
  ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
  ovi->Connect(oviSlot, TMUCK_OVI_CHAN, VI_REMOTE);
  EVt_delay(TMUCK_OVI_RELAY_DELAY,
      "OVI Relay delay", __FILE__,__LINE__);

  //-------------------------------------------------------------------
  // Chicklet K5 leakage (with OE also disabled)
  //-------------------------------------------------------------------
  // Scope sync signal high, all paths closed except DUT IO,
  // K5 open, Buffer OE disabled
  // OVI should see FET OE leakage
  // Dut IO relays are still open, not part of this test
  //-------------------------------------------------------------------

  chicklet.WritePort(TMUCK_DUTIO_CHICKLET_OVI_TO_DUTIO);

  double leakageVoltage[] = { TMU_CHICKLET_LOWV_LEAKAGE_VOLTAGES };
  unsigned int num_leakageVoltages = sizeof(leakageVoltage) / sizeof(leakageVoltage[0]);

  // Measure Chip leakage with buffer off

  for (UINT v = 0; v < num_leakageVoltages; v++)
  {
    double forceV = leakageVoltage[v];

    ovi->SetVoltage(oviSlot, TMUCK_OVI_CHAN,
       forceV,
       TMU_CHICKLET_LEAKAGE_ICLAMP,
      -TMU_CHICKLET_LEAKAGE_ICLAMP,
       TMU_CHICKLET_LEAKAGE_IRANGE,
       VI_RANGE_16V);

    ovi->GateOn(oviSlot, TMUCK_OVI_CHAN);
    EVt_delay(TMUCK_OVI_SETTLING_DELAY,"OVI Settling delay",__FILE__,__LINE__);

    double measVal = ovi->MeasureCurrent(oviSlot, TMUCK_OVI_CHAN);
    if (!EVt_CONNECTED_TO_TESTER)
      measVal = TMU_CHICKLET_LEAKAGE_TGT;

    char dmsg[512];
    snprintf(dmsg, sizeof(dmsg), "Chicklet %d Leakage @%5.2fV K5 Off", chickletSlot, forceV);
	int TestID = 200000 + (1000 * v);
    BOOL pass_test = tester->DLog(TestID, dmsg, measVal,
      TMU_CHICKLET_LEAKAGE_MIN,
      TMU_CHICKLET_LEAKAGE_MAX, U_A,
	  "leakage", tmbdSlot, 0);
    pass_overall &= pass_test;

  } // end for (int v)

  // Discharge any stray capacitance
  ovi->SetVoltage(oviSlot, TMUCK_OVI_CHAN,
     0.0,
     TMU_CHICKLET_LEAKAGE_ICLAMP,
    -TMU_CHICKLET_LEAKAGE_ICLAMP,
     TMU_CHICKLET_LEAKAGE_IRANGE,
     VI_RANGE_16V);

  ovi->GateOn(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_GATE_DELAY,"OVI Gate delay",__FILE__,__LINE__);

  // Turn OVI off
  ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_RELAY_DELAY,
    "OVI Relay delay", __FILE__,__LINE__);

  //-------------------------------------------------------------------
  // Disconnect everything, and turn off the LED
  //-------------------------------------------------------------------

  // Disconnect OVI from LB
  ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
  ovi->Disconnect(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_RELAY_DELAY,
    "OVI Relay delay", __FILE__,__LINE__);

  // Disconnect the FETs and buffers and turn off the LED
  chicklet.WritePort(TMUCK_DUTIO_CHICKLET_DISCONNECT);

  return pass_overall;

} // end Tmuck_Chicklet_CalCircuit_Test()


//----------------------------------------------------------
//  Tmuck_Cbit_Test()
//----------------------------------------------------------
BOOL Tmuck_Cbit_Test(int tmbdSlot)
{
  BOOL pass_overall = TRUE;

  unsigned int oviSlot = OviSlotForCageSlot(tmbdSlot);
  StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
  ovi->Disconnect(oviSlot, TMUCK_OVI_CHAN);
  tester->DLogSetChansPerSlot(TMP_CHANS_PER_SLOT+1);

  unsigned int chickletSlot = instrumentSlotToLbSlot(tmbdSlot);
  Chicklet chicklet(chickletSlot);
  chicklet.WritePort(TMUCK_DUTIO_CHICKLET_DISCONNECT);

  // Connect the OVI to the chicklet
  ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
  ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
  ovi->Connect(oviSlot, TMUCK_OVI_CHAN, VI_REMOTE);
  EVt_delay(TMUCK_OVI_RELAY_DELAY,
      "OVI Relay delay", __FILE__,__LINE__);

  // Connect the OVI to the Chicklet Cbit resistors
  chicklet.WritePort(TMUCK_DUTIO_CHICKLET_OVI_TO_CBITS);

  //--------------------------------------------------------
  // Chicklet setup for Cbit test
  //   ".__." == relay or FET closed
  //   "./ ." == relay or FET open
  //--------------------------------------------------------
  //
  // - Tmbd -|LB| ----- Chicklet ----- |LB| ---- OVI ---- |
  //
  //                               K3
  // Cbit1 ---1k--+-------------+-.__.-|--|.__.-- Force
  //   ...      --+             |
  //   ...      --+             |  K4
  // Cbit16 --1k--+             +-.__.-|--|.__.-- Sense
  //                                ^  |     ^
  //                                |        |
  //                     Chicklet K3/K4     OVI connect
  //
  //--------------------------------------------------------

  //--------------------------------------------------------
  // CBit On test
  //--------------------------------------------------------
  // Start with all Cbits off, then turn on one Cbit
  // at a time and measure the current through 1k resistor.
  // Cbit On = drive 0V, open collector
  //--------------------------------------------------------

  int   cage   = tmbdSlot/OEM_TESTHEAD_SLOTS;
  int32 fmt128 = cage * 128;
  tr_write_int(TMCBITS, ~fmt128, CBIT_OFF, 0);  // all Cbits Off

  ovi->SetVoltage(oviSlot, TMUCK_OVI_CHAN,
    TMU_CBIT_DRIVE_FORCEV,
    TMU_CBIT_DRIVE_ICLAMP,
   -TMU_CBIT_DRIVE_ICLAMP,
    TMU_CBIT_DRIVE_IRANGE, VI_RANGE_16V);

  ovi->GateOn(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_GATE_DELAY,
    "OVI Gate delay", __FILE__,__LINE__);

  // TmbBit[0] is not used
  int TmcBit[TMP_CBITS_PER_SLOT+1] = { 0,
    0x00000080, 0x00000040, 0x00000020, 0x00000010,
    0x00000008, 0x00000004, 0x00000002, 0x00000001,
    0x00800000, 0x00400000, 0x00200000, 0x00100000,
    0x00080000, 0x00040000, 0x00020000, 0x00010000
  };

  for (int cbit = 1; cbit <= TMP_CBITS_PER_SLOT; cbit++)
  {
    // Turn On one bit at a time
    unsigned int regVal = CBIT_OFF | TmcBit[cbit];
    tr_write_int(TMCBITS, ~fmt128, regVal, 0);
    EVt_delay(TMU_CBIT_DRIVE_SETTLETIME,
      "OVI Cbit Setting time", __FILE__,__LINE__);

    double measVal = ovi->MeasureCurrent(oviSlot, TMUCK_OVI_CHAN);
    if (!EVt_CONNECTED_TO_TESTER)
      measVal = TMU_CBIT_DRIVE_TGT;

    char dmsg[128];
    sprintf(dmsg, "Cbit %d drive", cbit);
	int TestID = 500000 + 14000;
    BOOL pass_test = tester->DLog(TestID, dmsg, measVal,
      TMU_CBIT_DRIVE_MIN,
      TMU_CBIT_DRIVE_MAX, U_A,
	  "low", tmbdSlot, 0);
    pass_overall &= pass_test;

#ifdef    TMUCK_DUTIO_CREATE_BREAKPOINTS
    sprintf(dmsg, "Cbit %d drive low", cbit);
    if (!pass_test) {
      BreakOnFail::create()->now(dmsg);
    } else {
      BreakInTest::create()->now(dmsg);
    }
#endif /* TMUCK_DUTIO_CREATE_BREAKPOINTS */
  } // end for (cbit)

  ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_GATE_DELAY,
    "OVI Gate delay", __FILE__,__LINE__);

  //--------------------------------------------------------
  // Cbit Vol test
  //--------------------------------------------------------
  // Turn all the Cbits On
  // The load is 16 33K ohm resistors through diodes to 5V.
  // measured though 16 1k resistors in parallel (no current)
  //--------------------------------------------------------

  // Turn all the Cbits On
  tr_write_int(TMCBITS, ~fmt128, CBIT_ON, 0);

  ovi->SetCurrent(oviSlot, TMUCK_OVI_CHAN,
   -TMU_CBIT_VOL_FORCEI,
    TMU_CBIT_VOL_VCLAMP,
   -TMU_CBIT_VOL_VCLAMP,
    TMU_CBIT_VOL_IRANGE, VI_RANGE_16V);

  ovi->GateOn(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMU_CBIT_VOL_SETTLETIME,
    "Cbit Vol Settling time", __FILE__,__LINE__);

  char dmsg[128];
  sprintf(dmsg, "Cbit parallel VOL");
  double measVal = ovi->MeasureVoltage(oviSlot, TMUCK_OVI_CHAN);
  if (!EVt_CONNECTED_TO_TESTER)
    measVal = TMU_CBIT_VOL_TGT;

  int TestID = 500000 + 15000;
  BOOL pass_test = tester->DLog(TestID, dmsg, measVal,
    TMU_CBIT_VOL_MIN,
    TMU_CBIT_VOL_MAX, U_V,
    "all Cbits low", tmbdSlot, 0);
  pass_overall &= pass_test;

#ifdef    TMUCK_DUTIO_CREATE_BREAKPOINTS
  sprintf(dmsg, "Cbit parallel VOL - all Cbits low");
  if (!pass_test) {
    BreakOnFail::create()->now(dmsg);
  } else {
    BreakInTest::create()->now(dmsg);
  }
#endif /* TMUCK_DUTIO_CREATE_BREAKPOINTS */

  ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_GATE_DELAY,
    "OVI Gate delay", __FILE__,__LINE__);

  //--------------------------------------------------------
  // Cbit Off test
  //--------------------------------------------------------
  // Leave all the Cbits On, except one
  // The selected Cbit has 1 33K ohm pullup through a diode to 5V,
  // in series with the 1k ohm chicklet resistor.
  // All other Cbits have 1K to Vol, which has no effect.
  // This test measures one pullup resistor at a time,
  // 4.3V/(1k + 33k) = 126ua
  //--------------------------------------------------------

  ovi->SetVoltage(oviSlot, TMUCK_OVI_CHAN,
    TMU_CBIT_PULLUP_FORCEV,
    TMU_CBIT_PULLUP_ICLAMP,
   -TMU_CBIT_PULLUP_ICLAMP,
    TMU_CBIT_PULLUP_IRANGE, VI_RANGE_16V);

  ovi->GateOn(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_GATE_DELAY,
    "OVI Gate delay", __FILE__,__LINE__);

  double offsetI = ovi->MeasureCurrent(oviSlot, TMUCK_OVI_CHAN);

  for (int cbit = 1; cbit <= TMP_CBITS_PER_SLOT; cbit++)
  {
    // Turn On one bit at a time 
    unsigned int regVal = CBIT_ON & ~(TmcBit[cbit]);
    tr_write_int(TMCBITS, ~fmt128, regVal, 0);
    EVt_delay(TMU_CBIT_DRIVE_SETTLETIME,
      "OVI Cbit Setting time", __FILE__,__LINE__);

    char dmsg[128];
    sprintf(dmsg, "Cbit %d Pullup Resistor", cbit);
    double measVal = ovi->MeasureCurrent(oviSlot, TMUCK_OVI_CHAN);
    measVal -= offsetI;
    if (!EVt_CONNECTED_TO_TESTER)
      measVal = TMU_CBIT_PULLUP_TGT;

	int TestID = 500000 + 16000;
    BOOL pass_test = tester->DLog(TestID, dmsg, measVal,
      TMU_CBIT_PULLUP_MIN,
      TMU_CBIT_PULLUP_MAX, U_A,
	  "single pullup", tmbdSlot, 0);
    pass_overall &= pass_test;

#ifdef    TMUCK_DUTIO_CREATE_BREAKPOINTS
    if (!pass_test) {
      BreakOnFail::create()->now(dmsg);
    } else {
      BreakInTest::create()->now(dmsg);
    }
#endif /* TMUCK_DUTIO_CREATE_BREAKPOINTS */
  } // end for (cbit)

  //-------------------------------------------------------------------
  // Disconnect everything, and turn off the LED
  //-------------------------------------------------------------------

  // SPR 122926 - CBITs left on; causes CBIT and/or trace damage
  // when a customer loadboard shorts the CBIT to a Dut Power supply.
  tr_write_int(TMCBITS, ~fmt128, CBIT_OFF, 0);  // all Cbits Off

  // Disconnect OVI from LB
  ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
  ovi->Disconnect(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_RELAY_DELAY,
    "OVI Relay delay", __FILE__,__LINE__);

  // Disconnect the FETs and buffers and turn off the LED
  chicklet.WritePort(TMUCK_DUTIO_CHICKLET_DISCONNECT);

  return pass_overall;

} // end Tmuck_Cbit_Test()


//----------------------------------------------------------
//  Tmuck_ScopeSync_Test()
//----------------------------------------------------------
BOOL Tmuck_ScopeSync_Test(int tmbdSlot)
{
  BOOL pass_overall = TRUE;
  StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  unsigned int oviSlot = OviSlotForCageSlot(tmbdSlot);
  ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
  ovi->Disconnect(oviSlot, TMUCK_OVI_CHAN);
  ovi->SetRelays(oviSlot, TMUCK_OVI_CHAN,
    OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);

  unsigned int cage = tmbdSlot/32;
  int fmt128 = cage * 128;

  unsigned int chickletSlot = instrumentSlotToLbSlot(tmbdSlot);
  Chicklet chicklet(chickletSlot);
  chicklet.WritePort(TMUCK_DUTIO_CHICKLET_DISCONNECT);


//  int tchan = FXTMU1_TRIG + TMP_CHANS_PER_SLOT * cage;
	int tchan = FirstFxtmuRes + 2 + TMP_CHANS_PER_SLOT * cage;
	EV_Pgid pin;
	pin.TCToPgid(tchan);

  EVm_ConnectTMUDirectPath(pin,
    MSD_TMU_FILTER_NONE,
    TMP_MIN_DIRECT_PATH_VOLTAGE,
    TMP_MAX_DIRECT_PATH_VOLTAGE);
  EVm_ConnectTMUCalBusPath(pin);
  EVt_delay(TMUCK_TMU_RELAY_DELAY,"",__FILE__,__LINE__);

  // Force a "0" out of the vtrig comparator
  EVm_SetTMUVtrig(pin, TMP_MAX_DIRECT_PATH_VOLTAGE);
  EVm_SetTMUVtrigHyst(pin, TMUCK_DUTIO_VTRIG_HYST);
  EVm_ApplyTMUTriggerLevels(pin);
  EVt_delay(TMUCK_OVI_SETTLING_DELAY,
    "Volt Setting time", __FILE__,__LINE__);

  tr_write_int(TMINSTRIG1, ~fmt128, 0x360, 0); //select tmbd trigger mux
  EVt_delay(TMUCK_OVI_SETTLING_DELAY,
    "Volt Setting time", __FILE__,__LINE__);

  // Connect the OVI to chicklet pins 36&37
  ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
  ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
  ovi->Connect(oviSlot, TMUCK_OVI_CHAN, VI_REMOTE);
  EVt_delay(TMUCK_OVI_RELAY_DELAY,
      "OVI Relay delay", __FILE__,__LINE__);

  // Turn both the Chicklet Buffer (K5) and the Chicklet OVI FETs (K1/K2) on
  chicklet.WritePort(TMUCK_DUTIO_CHICKLET_OVI_TO_BUFFER);

  //--------------------------------------------------------
  // Chicklet setup for Buffer VOL/VOH test
  //   ".__." == relay or FET closed
  //   "./ ." == relay or FET open
  //--------------------------------------------------------
  //
  // - Tmbd -|LB| ----------- Chicklet ----- |LB| ---- OVI ---- |
  //                        
  //             Buffer
  //             (3x)       
  //              |\                     K1
  // Scope        | \+-43-+   K5      +-.__.-|--|.__.-- Force
  // Sync  --|--|-+  +-43-+--.__.-----+
  // signal       | /+-43-+           |  K2
  //              |/|         ^       +-.__.-|--|.__.-- Sense
  //  K5_OE (on) ---+---------+       |            ^
  //                                  |            |                   
  // DutIO relay (open)               |           OVI connect
  //  --./ .-|--|---------------------+
  //  --./ .-|--|---------------------+
  //  --./ .-|--|---------------------+
  //
  //--------------------------------------------------------

  //--------------------------------------------------------
  // Buffer VOL
  //--------------------------------------------------------
  // Scope sync signal low, all paths closed except DUT IO.
  // OVI should see 10 ohm resistor to buffer driving low
  // Dut IO relays are open, not part of this test
  //--------------------------------------------------------

  // Close Selftest HighI relay. Also sets LowV/HighV buffer to LowV, fets off.
  tr_write_int(TMMISCRCTL, ~fmt128, 0xC0, 0);
  EVt_delay(TMUCK_OVI_SETTLING_DELAY,
    "OVI Setting time", __FILE__,__LINE__);
  tr_write_int(TMSTSEL, ~fmt128, TMUCK_DUTIO_SELF_TEST_LOW, 0);
  EVt_delay(TMUCK_OVI_SETTLING_DELAY,
    "Volt Setting time", __FILE__,__LINE__);

  ovi->SetCurrent(oviSlot, TMUCK_OVI_CHAN,
    TMU_CHICKLET_BUFFER_CURRENT,
    TMU_CHICKLET_BUFFER_VCLAMP_HI,
    TMU_CHICKLET_BUFFER_VCLAMP_LO,
    VI_RANGE_1A, VI_RANGE_16V);

  ovi->GateOn(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_SETTLING_DELAY,
    "OVI Setting time", __FILE__,__LINE__);

  tester->DLogSetChansPerSlot(TMP_CHANS_PER_SLOT+1);

  {
    double measVal = ovi->MeasureVoltage(oviSlot, TMUCK_OVI_CHAN);
    if (!EVt_CONNECTED_TO_TESTER)
      measVal = TMU_CHICKLET_BUFFER_VOL_TGT;

    int TestID = 400000 + 12000;
    BOOL pass_test = tester->DLog(TestID, "Scope Sync", measVal,
      TMU_CHICKLET_BUFFER_VOL_MIN,
      TMU_CHICKLET_BUFFER_VOL_MAX, U_V,
	  "Low", tmbdSlot, 0);
    pass_overall &= pass_test;

#ifdef    TMUCK_DUTIO_CREATE_BREAKPOINTS
    if (!pass_test) {
      BreakOnFail::create()->now("Scope Sync Low");
    } else {
      BreakInTest::create()->now("Scope Sync Low");
    }
#endif /* TMUCK_DUTIO_CREATE_BREAKPOINTS */
    pass_overall &= pass_test;
  }

  ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_RELAY_DELAY,
    "OVI Relay delay", __FILE__,__LINE__);

  //-------------------------------------------------------------------
  // Buffer VOH
  //-------------------------------------------------------------------
  // Scope sync signal high, all paths closed except DUT IO.
  // OVI should see 10 ohm resistor to buffer driving high (3.3V)
  // Dut IO relays are open, not part of this test
  //-------------------------------------------------------------------

  // Set the Scope Sync signal high

  tr_write_int(TMSTSEL, ~fmt128, TMUCK_DUTIO_SELF_TEST_HI, 0);
  EVt_delay(TMUCK_TMU_RELAY_DELAY,
    "TMU Relay delay", __FILE__,__LINE__);

  // Force a "1" out of the vtrig comparator
  EVm_SetTMUVtrig(pin, TMP_MIN_DIRECT_PATH_VOLTAGE);
  EVm_SetTMUVtrigHyst(pin, TMUCK_DUTIO_VTRIG_HYST);
  EVm_ApplyTMUTriggerLevels(pin);
  EVt_delay(TMUCK_OVI_SETTLING_DELAY,
    "Volt Setting time", __FILE__,__LINE__);

  ovi->SetCurrent(oviSlot, TMUCK_OVI_CHAN,
   -TMU_CHICKLET_BUFFER_CURRENT,
    TMU_CHICKLET_BUFFER_VCLAMP_HI,
    TMU_CHICKLET_BUFFER_VCLAMP_LO,
    VI_RANGE_1A, VI_RANGE_16V);

  ovi->GateOn(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_RELAY_DELAY,
    "OVI Relay delay", __FILE__,__LINE__);

  {
    double measVal = ovi->MeasureVoltage(oviSlot, TMUCK_OVI_CHAN);
    if (!EVt_CONNECTED_TO_TESTER)
      measVal = TMU_CHICKLET_BUFFER_VOH_TGT;

    int TestID = 400000 + 13000;
    BOOL pass_test = tester->DLog(TestID, "Scope Sync", measVal,
      TMU_CHICKLET_BUFFER_VOH_MIN,
      TMU_CHICKLET_BUFFER_VOH_MAX, U_V,
      "High", tmbdSlot, 0);
    pass_overall &= pass_test;

#ifdef    TMUCK_DUTIO_CREATE_BREAKPOINTS
    if (!pass_test) {
      BreakOnFail::create()->now("Scope Sync High");
    } else {
      BreakInTest::create()->now("Scope Sync High");
    }
#endif /* TMUCK_DUTIO_CREATE_BREAKPOINTS */

    pass_overall &= pass_test;
  }

  ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_GATE_DELAY,"OVI Gate delay",__FILE__,__LINE__);

  tr_write_int(TMSTSEL, ~fmt128, 0x4, 0); //Self generate waveform low
  // Discharge any stray capacitance
  ovi->SetVoltage(oviSlot, TMUCK_OVI_CHAN,
     0.0,
     TMU_CHICKLET_LEAKAGE_ICLAMP,
    -TMU_CHICKLET_LEAKAGE_ICLAMP,
     VI_RANGE_1A, VI_RANGE_16V);

  ovi->GateOn(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_GATE_DELAY,"OVI Gate delay",__FILE__,__LINE__);

  // Turn OVI off
  ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_RELAY_DELAY,
    "OVI Relay delay", __FILE__,__LINE__);

  //-------------------------------------------------------------------
  // Disconnect everything, and turn off the LED
  //-------------------------------------------------------------------

  // Disconnect OVI from LB
  ovi->Disconnect(oviSlot, TMUCK_OVI_CHAN);
  EVt_delay(TMUCK_OVI_RELAY_DELAY,
    "OVI Relay delay", __FILE__,__LINE__);

  EVm_DisconnectTMUPath(pin);
  EVt_delay(TMUCK_TMU_RELAY_DELAY,"",__FILE__,__LINE__);

  // Disconnect the FETs and buffers and turn off the LED
  chicklet.WritePort(TMUCK_DUTIO_CHICKLET_DISCONNECT);
  // Set Selftest LowV/HighV buffer to LowV, fets off, HighI relay open
  tr_write_int(TMMISCRCTL, ~fmt128, 0x480, 0);

  return pass_overall;

} // end Tmuck_ScopeSync_Test()


////////////////////////////////////////////////////////////
// UilbTmbdFxTest()
//   This interface function is called by Interconnect.
//   It is not used in the tmu_ck program.

#ifndef    SKIP_INTERCONNECT_INTERFACE

trumped_result UilbTmbdFxTest(int tmbd)
{
  BOOL enable_cbit       = FALSE;
  BOOL enable_scopesync  = FALSE;
  BOOL enable_dutio      = FALSE;
  BOOL enable_calcircuit = FALSE;

  tester->DLogTestTitle("TmbdFx DUT IO Test");
  tester->DLogSetChansPerSlot(TMP_CHANS_PER_SLOT+1);

  int boardType = Tmuck_GetTmbdPartNumber(tmbd, 1010);
  switch (boardType) {

    case 9741010: // Original Tmbd, no TMU, no REFCLK
    case 9741012: // Original Tmbd, no TMU, with REFCLK
    case 9741011: // Original Tmbd, with TMU, no REFCLK
    case 9740500: // Original Tmbd, with TMU, with REFCLK
	  tester->DLogTestMessage(0, "  Skip: TmbdFx DUT IO Test - Slot %d (%03d-%04d) has no DutIO pins",
         tmbd, boardType / 10000, boardType % 10000);
	  tester->DLog(0, "", 0,0,TMP_CHANS_PER_SLOT, U_INT, "Dut IO count", tmbd, TR_NO_INT);
      return Pass_result;

    case 9741107:  // Direct Tmbd, no TMP rider, no refclk
    case 9741109:  // Direct Tmbd, no TMP rider, with refclk
      enable_cbit       = TRUE;
      break;

    case 9741108:  // Direct Tmbd with TMP rider
    case 9741110:  // Direct Tmbd with TMP rider and refclk
      enable_cbit       = TRUE;
      enable_scopesync  = TRUE;
      enable_dutio      = TRUE;
      enable_calcircuit = TRUE;
      break;

    default:
	  // This "can't happen" ... but just in case:
      tester->DLogTestMessage(1, "Slot %d: Unrecognized board %03d-%04d",
         tmbd, boardType / 10000, boardType % 10000);
      return Skipped_result;
  }

  BOOL pass_overall = Tmuck_LoadboardID_Test(tmbd);
  if (!pass_overall) {
    tester->DLogTestMessage(1, "  Skipping TmbdFx DUT IO test");
    return Skipped_result;
  }

  pass_overall = Tmuck_ChickletID_Test(tmbd);
  if (!pass_overall) {
    return Fail_result;
  }

  if (enable_cbit) {
    tester->DLogTestSubtitle("TmbdFx Cbit Test");
    pass_overall &= Tmuck_Cbit_Test(tmbd);
  }
  
  if (enable_scopesync) {
    tester->DLogTestSubtitle("TmbdFx ScopeSync Test");
    pass_overall &= Tmuck_ScopeSync_Test(tmbd);
  }

  if (enable_calcircuit) {
    tester->DLogTestSubtitle("TmbdFx Chicklet Cal Circuit Test");
    pass_overall &= Tmuck_Chicklet_CalCircuit_Test(tmbd);
  }

  if (enable_dutio) {
    tester->DLogTestSubtitle("TmbdFx DutIO Interconnect Test");
    pass_overall &= Tmuck_DutIO_Interconnect_Test(tmbd);
  }

  return pass_overall ? Pass_result: Fail_result;
  
} // end UilbTmbdFxTest()

#endif  /* SKIP_INTERCONNECT_INTERFACE */

#endif /* FX1 */
