//******************************************************************************
//
//  Module : QTMU_DcvInitialization.cxx
//  Purpose: Source file for QTMU_DcvInitialization
//
// History
//   13 May 2011 vkurkchi           SPR 135014
//                                  test_method to testscape conversion.
//   7 Apr 2011 Armen Khachatryan   SPR 133560
//                                  Converted from DiagCriteria to tester->DLog().
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "QtmuCk.h"
#include "QtmuDutIOTest.h"                // For QtmuDcv_SelfTestControl()
#include "LbSupport.h"                    // For LbLogHeader()
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "instrument_generic/generic/Instrument.h"
#include "Source/IDrivers/Qtmu/QtmuDefines.h"
#include <map>

#include "QtmuCkGlobal.h"
#include "DcvPmu.h"

using namespace LTXC;

#define DMIN(x,y) (((x) < (y)) ? (x) : (y))
#define DMAX(x,y) (((x) > (y)) ? (x) : (y))

UINT QtmuDcv_Num_OVI_Samples   = QTMUCK_OVISAMPLES;

// These arrays map trigger channels to their corresponding signal inputs and
// vice versa.
const int signalMap[QTMU_TOTAL_INPUTS_PER_BOARD+1] = { 0,
   QTMU_SIGNAL1_A,   QTMU_SIGNAL1_B,   QTMU_SIGNAL2_A,   QTMU_SIGNAL2_B,
   QTMU_SIGNAL3_A,   QTMU_SIGNAL3_B,   QTMU_SIGNAL4_A,   QTMU_SIGNAL4_B,
   QTMU_SIGNAL1_A,   QTMU_SIGNAL2_A,   QTMU_SIGNAL3_A,   QTMU_SIGNAL4_A };

const int triggerMap[QTMU_TOTAL_INPUTS_PER_BOARD+1] = { 0,
   QTMU_TRIGGER1,   QTMU_TRIGGER1,   QTMU_TRIGGER2,   QTMU_TRIGGER2,
   QTMU_TRIGGER3,   QTMU_TRIGGER3,   QTMU_TRIGGER4,   QTMU_TRIGGER4,
   QTMU_TRIGGER1,   QTMU_TRIGGER2,   QTMU_TRIGGER3,   QTMU_TRIGGER4 };

using namespace LTXC;

//------------------------------------------------------------------------------
// UTILITY FUNCTIONS
//------------------------------------------------------------------------------
void DisqualifyTMU(unsigned int tmu)
{
  eQtmuFilter  filter;
  eQtmuPath    path;
  unsigned int channel;
  unsigned int start_channel;
  unsigned int end_channel;
  unsigned int trigger;
  unsigned int start_trigger;
  unsigned int end_trigger;

  if (tmu == QTMU_TMUA) {
    start_channel = QTMU_SIGNAL1_A;
    end_channel   = QTMU_SIGNAL2_B;
    start_trigger = QTMU_TRIGGER1;
    end_trigger   = QTMU_TRIGGER2;
  }
  else {
    start_channel = QTMU_SIGNAL3_A;
    end_channel   = QTMU_SIGNAL4_B;
    start_trigger = QTMU_TRIGGER3;
    end_trigger   = QTMU_TRIGGER4;
  }

  for (channel = start_channel; channel <= end_channel ; channel++)
  {
    DirectPathConnectivity[channel] = false;
    for (path = IndirectPath; path <= BufferedPath_100V; path++) {
      for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
        FilteredPathConnectivity[channel][path][filter] = false;
      }
    }
  }

  for (trigger = start_trigger; trigger <= end_trigger ; trigger++)
  {
    DirectPathConnectivity[trigger] = false;
    for (path = IndirectPath; path <= BufferedPath_100V; path++) {
      for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
        FilteredPathConnectivity[trigger][path][filter] = false;
      }
    }
  }

  tmu_present[tmu] = false;
} // end DisqualifyTMU()


//------------------------------------------------------------------------------
// QtmuDcv_GetQtmuErrorString()
//   Gets the internal error code from a global variable in the Qtmu driver,
//   converts it to string form, and returns a pointer to the string
//   (points to an internal static variable, do not free() or delete it).
//
//   Also returns the error code in the variable pointed to by p_err_code.
//
//   Intended for use by QtmuDcv_CheckDriverReturnValue(), below.
//------------------------------------------------------------------------------

#define   QTMUCK_USE_QTMU_ERROR_CODE 1
#if       QTMUCK_USE_QTMU_ERROR_CODE
// In QtmuIDriver.cpp
extern unsigned int qtmu_error_code;
#endif /* QTMUCK_USE_QTMU_ERROR_CODE */

const char *QtmuDcv_GetQtmuErrorString(int *p_err_code)
{
#if       QTMUCK_USE_QTMU_ERROR_CODE - 0 == 0
  int error_code = -1;
#else  /* QTMUCK_USE_QTMU_ERROR_CODE */
  int error_code = qtmu_error_code;
#endif /* QTMUCK_USE_QTMU_ERROR_CODE */

  if (p_err_code)
    *p_err_code = error_code;

  switch (error_code)
  {
    case QTMU_NO_ERROR:
      return "no error";
    case QTMU_ERROR_VOL_GREATER_THAN_MAX:
      return       "VOL greater than max";
    case QTMU_ERROR_VOL_LESS_THAN_MIN:
      return       "VOL less than min";
    case QTMU_ERROR_VOH_GREATER_THAN_MAX:
      return       "VOH greater than max";
    case QTMU_ERROR_VOH_LESS_THAN_MIN:
      return       "VOH less than min";
    case QTMU_ERROR_VTRIG_GREATER_THAN_MAX:
      return       "VTRIG greater than max";
    case QTMU_ERROR_VTRIG_LESS_THAN_MIN:
      return       "VTRIG less than min";
    case QTMU_ERROR_CHANNEL_NOT_CONNECTED:
      return       "channel not connected";
    case QTMU_ERROR_MEASUREMENT_MODE_NOT_SELECTED:
      return       "measurement mode not selected";
    case QTMU_ERROR_ARM_MODE_NOT_SELECTED:
      return       "arm mode not selected";
    case QTMU_ERROR_INTERNAL_DRIVER_ERROR:
      return       "internal driver error";
    default:
      static char qtmu_error_string[80];
      snprintf(qtmu_error_string, 80, "unknown return code (%d)", error_code);
      return qtmu_error_string;

  } // end switch (error_code)
} // end QtmuDcv_GetQtmuErrorString()


//------------------------------------------------------------------------------
// QtmuDcv_CheckDriverReturnValue()
//   This function checks the return value from the Qtmu driver.
//   Prints a message if the return value is not STISTATUS_OK (= 0).
//
//   Returns the status
//------------------------------------------------------------------------------

STISTATUS QtmuDcv_CheckDriverReturnValue(
  const char *func_name,
  STISTATUS   retval,
  int slot,
  int channel)
{
  if (retval == STISTATUS_OK)
    return STISTATUS_OK;

  char msg_type[40];
  char msg[512];
  switch (retval) {
    case STISTATUS_WARNING : snprintf(msg_type, 40, "%s"       , "Warning"); break;
    case STISTATUS_ERROR   : snprintf(msg_type, 40, "%s"       , "Error"  ); break;
    default                : snprintf(msg_type, 40, "Status %d", retval   ); break;
  }

  int              errCode    = 0;
  const char      *errString  = QtmuDcv_GetQtmuErrorString(&errCode);

  if (errCode == -1)
  {
    if (func_name && *func_name)
      snprintf(msg, sizeof(msg), "%s() returned %d (%s)", func_name, retval, msg_type);
    else
      snprintf(msg, sizeof(msg), "Qtmu driver returned %d (%s)", retval, msg_type);
  }
  else
  {
    if (func_name && *func_name)
      snprintf(msg, sizeof(msg), "%s: %s() returned %d (%s)", 
          msg_type, func_name, errCode, errString);
    else
      snprintf(msg, sizeof(msg), "%s: Qtmu driver returned %d (%s)",
          msg_type, errCode, errString);
  }

  tester->DLogFailMessage(slot, channel, 0, "", msg);
  return retval;

} // end QtmuDcv_CheckDriverReturnValue()


//------------------------------------------------------------------------------
// QtmuDcv_StopSelfTestWaveform()
//   Stops an existing Selftest waveform, if any,
//   and checks the return value.
//
//   This opens relays -- is a delay needed?
//------------------------------------------------------------------------------

void QtmuDcv_StopSelfTestWaveform(UINT slot)
{
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
  STISTATUS qtmuRet;

  qtmuRet = qtmu->StopSelfTestWaveform(slot);
  QtmuDcv_CheckDriverReturnValue("qtmu->StopSelfTestWaveform", qtmuRet, slot);

} // end QtmuDcv_StopSelfTestWaveform()


//---------------------------------------------------------------------
// QtmuDcv_DisconnectPath()
//   Disconnects an existing Qtmu connection, if any,
//   to either the Dut or the Cal bus,
//   and checks the return value.
//
//   Side effects (before disconnecting)
//     1) Stops the selftest circuit.
//
//   Waits for relays every time it opens or closes them.
//---------------------------------------------------------------------

void QtmuDcv_DisconnectPath(
  UINT        slot,
  UINT        channel
)
{
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
  STISTATUS qtmuRet;

  QtmuDcv_StopSelfTestWaveform(slot);

  qtmuRet = qtmu->DisconnectPath(slot, channel);
  QtmuDcv_CheckDriverReturnValue("qtmu->DisconnectPath", qtmuRet, slot, channel);
  //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "DisconnectPath",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);


} // QtmuDcv_DisconnectPath()


//------------------------------------------------------------------------------
// QtmuDcv_ConnectFilterPath()
//   Connects the Qtmu range relays and FET's,
//   and checks the return value.
//
//   Side effects (before making the connection)
//     1) Stops the selftest circuit.
//     2) Disconnects an existing Qtmu connection, if any.
//
//   Waits for relays every time it opens or closes them.
//------------------------------------------------------------------------------

void QtmuDcv_ConnectFilterPath(
  UINT        slot,
  UINT        channel,
  eQtmuFilter filter,
  eQtmuPath   path
)
{
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
  STISTATUS qtmuRet;

  QtmuDcv_DisconnectPath(slot, channel);

  double lo, hi;
  switch (path) {
    case DirectPath:
      lo = DMIN(QTMU_MIN_DIRECT_PATH_VOLTAGE, QTMU_CHECKER_DIRECT_SEARCH_VOL);
      hi = DMAX(QTMU_MAX_DIRECT_PATH_VOLTAGE, QTMU_CHECKER_DIRECT_SEARCH_VOH);
      qtmuRet = qtmu->ConnectDirectPath(slot, channel, filter, lo, hi);
      QtmuDcv_CheckDriverReturnValue("qtmu->ConnectDirectPath", qtmuRet, slot, channel);
      //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "ConnectDirectPath",__FILE__,__LINE__);
      tester->Wait(QTMU_CHECKER_RELAY_DELAY);
      break;
    case IndirectPath:
      lo = DMIN(QTMU_MIN_DIRECT_PATH_VOLTAGE, QTMU_CHECKER_INDIRECT_SEARCH_VOL);
      hi = DMAX(QTMU_MAX_DIRECT_PATH_VOLTAGE, QTMU_CHECKER_INDIRECT_SEARCH_VOH);
      qtmuRet = qtmu->ConnectDirectPath(slot, channel, filter, lo, hi);
      QtmuDcv_CheckDriverReturnValue("qtmu->ConnectDirectPath", qtmuRet, slot, channel);
      //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "ConnectDirectPath",__FILE__,__LINE__);
      tester->Wait(QTMU_CHECKER_RELAY_DELAY);
      break;
    case BufferedPath_25V:
      lo = DMIN(QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE, QTMU_CHECKER_BUFFERED_25V_SEARCH_VOL);
      hi = DMAX(QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE, QTMU_CHECKER_BUFFERED_25V_SEARCH_VOH);
      qtmuRet = qtmu->ConnectBufferedPath(slot, channel, filter, lo, hi);
      QtmuDcv_CheckDriverReturnValue("qtmu->ConnectBufferedPath", qtmuRet, slot, channel);
      //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "ConnectBufferedPath",__FILE__,__LINE__);
      tester->Wait(QTMU_CHECKER_RELAY_DELAY);
      break;
    case BufferedPath_100V:
      lo = DMIN(QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE, QTMU_CHECKER_BUFFERED_100V_SEARCH_VOL);
      hi = DMAX(QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE, QTMU_CHECKER_BUFFERED_100V_SEARCH_VOH);
      qtmuRet = qtmu->ConnectBufferedPath(slot, channel, filter, lo, hi);
      QtmuDcv_CheckDriverReturnValue("qtmu->ConnectBufferedPath", qtmuRet, slot, channel);
      //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "ConnectBufferedPath",__FILE__,__LINE__);
      tester->Wait(QTMU_CHECKER_RELAY_DELAY);
      break;
    case TimeBusPath:
    case BufferedPath:
    case PathDisconnected:
    case InvalidPath:
      break;
  } // end switch (path)

} // end QtmuDcv_ConnectFilterPath()


//------------------------------------------------------------------------------
// QtmuDcv_ConnectCalBusRelay()
//   Connects the Qtmu input to the board's Cal bus,
//   and checks the return value.
//
//   Assumes the Qtmu is already connected to the DUT pin.
//   Waits for relays every time it opens or closes them.
//------------------------------------------------------------------------------

void QtmuDcv_ConnectCalBusRelay(
  UINT slot,
  UINT channel
)
{
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
  STISTATUS qtmuRet;

  qtmuRet = qtmu->ConnectCalBusPath(slot, channel);

  QtmuDcv_CheckDriverReturnValue("qtmu->ConnectCalBusPath", qtmuRet, slot, channel);
  //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "ConnectCalBusPath",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);

} // end QtmuDcv_ConnectCalBusRelay()



//------------------------------------------------------------------------------
// QtmuDcv_ConnectCalbusToBackplane()
//   Connects the Qtmu board's Cal bus to the backplane cal bus,
//   and checks the return value.
//
//   Waits for relays every time it opens or closes them.
//------------------------------------------------------------------------------

void QtmuDcv_ConnectCalbusToBackplane(UINT slot)
{
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
  STISTATUS qtmuRet;

  qtmuRet = qtmu->ConnectCalbusToBackplane(slot);
  QtmuDcv_CheckDriverReturnValue("qtmu->ConnectCalbusToBackplane", qtmuRet, slot);
  //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "ConnectCalbusToBackplane",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);

} // end QtmuDcv_ConnectCalbusToBackplane()


//------------------------------------------------------------------------------
// QtmuDcv_DisconnectCalBusFromBackplane()
//   Disconnects the Qtmu board's Cal bus from the backplane cal bus,
//   and checks the return value.
//
//   Waits for relays every time it opens or closes them.
//------------------------------------------------------------------------------

void QtmuDcv_DisconnectCalbusFromBackplane(UINT slot)
{
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
  STISTATUS qtmuRet;

  qtmuRet = qtmu->DisconnectCalbusFromBackplane(slot);
  QtmuDcv_CheckDriverReturnValue("qtmu->DisconnectCalbusFromBackplane", qtmuRet, slot);
  //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "DisconnectCalbusFromBackplane",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);

} // end QtmuDcv_DisconnectCalbusFromBackplane()


//------------------------------------------------------------------------------
// QtmuDcv_StartQtmu()
//   Disconnects the Qtmu board's Cal bus from the backplane cal bus,
//   and checks the return value.
//
//   Waits for relays every time it opens or closes them.
//------------------------------------------------------------------------------

void QtmuDcv_StartQtmu(UINT slot, UINT channel)
{
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
  STISTATUS qtmuRet;

  //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "Before Qtmu Start",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);

  qtmuRet = qtmu->Start(slot, channel);
  QtmuDcv_CheckDriverReturnValue("qtmu->Start", qtmuRet, slot, channel);

#define   DEBUG_USE_2_QTMU_STARTS  0
#if       DEBUG_USE_2_QTMU_STARTS - 0 != 0

  //EVt_delay(0.000100, "Between Qtmu Starts",__FILE__,__LINE__);
  tester->Wait(0.000100);

  qtmuRet = qtmu->Start(slot, channel);
  QtmuDcv_CheckDriverReturnValue("qtmu->Start", qtmuRet, slot, channel);

#endif /* DEBUG_USE_2_QTMU_STARTS - 0 != 0 */

} // end QtmuDcv_StartQtmu()


//------------------------------------------------------------------------------
// QtmuDcv_SetECLDelay()
//   Obtains the Qtmu measurement status
//   and checks the return value.
//------------------------------------------------------------------------------

void QtmuDcv_SetECLDelay(
  UINT slot,
  UINT channel,
  UINT startDelay,
  UINT stopDelay
)
{
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
  STISTATUS qtmuRet;

  qtmuRet = qtmu->SetStartECLDelay(slot, channel, startDelay);
  QtmuDcv_CheckDriverReturnValue("qtmu->SetStartECLDelay", qtmuRet, slot, channel);

  qtmuRet = qtmu->SetStopECLDelay(slot, channel, stopDelay);
  QtmuDcv_CheckDriverReturnValue("qtmu->SetStopECLDelay", qtmuRet, slot, channel);

} // end QtmuDcv_SetECLDelay()


//------------------------------------------------------------------------------
// QtmuDcv_MeasurementStatus()
//   Obtains the Qtmu measurement status
//   and checks the return value.
//------------------------------------------------------------------------------

bool QtmuDcv_MeasurementStatus(UINT slot, UINT channel)
{
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
  STISTATUS qtmuRet;
  bool done = false;

  qtmuRet = qtmu->MeasurementStatus(slot, channel, &done);
  QtmuDcv_CheckDriverReturnValue("qtmu->MeasurementStatus", qtmuRet, slot, channel);

  return done;

} // end QtmuDcv_MeasurementStatus()


//------------------------------------------------------------------------------
// QtmuDcv_ReadMeasurements()
//   Reads the Qtmu measurement results
//   and checks the return value.
//------------------------------------------------------------------------------

void QtmuDcv_ReadMeasurements(
  UINT            slot,
  UINT            channel,
  UINT           *p_actual_measurements,
  ULONG         **pp_event_count,
  double        **pp_measured_value,
  unsigned int  **p_st0data,
  unsigned int  **p_td0data
)
{
  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
  STISTATUS qtmuRet;

  qtmuRet = qtmu->ReadMeasurements(slot, channel,
    p_actual_measurements, pp_event_count, pp_measured_value,
    p_st0data, p_td0data);
    
  QtmuDcv_CheckDriverReturnValue("qtmu->ReadMeasurements", qtmuRet, slot, channel);

} // end QtmuDcv_ReadMeasurements()


//------------------------------------------------------------------------------
// MinimumVersionCheck()
//   This function checks the minimum version rules for running the Qtmu checker.
//
//   Returns true if the board meets the minimum Version (dash number)
//   and revision (dash letters).
//
//   For example, if the minimum version is 01, and the minimum revision is "GA",
//   this function will return 
//      false for versions -00-AA through -00-ZZ
//      false for versions -01-AA through -01-FA
//      true  for versions -01-GA through -01-ZZ
//      true  for versions -02-AA or higher
//
//   Also returns false if the Part number, Version or Revision is unknown.
//   This will cause the checker to run the test, and fail where it should.

bool MinimumVersionCheck(UINT slot)
{
  StiFlashHeader eeprom;
  bool pass_overall = true;
  bool pass_test;
  bool isQtmu = false;
  bool isQtmp = false;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
  STISTATUS qtmuRet;

  /////////////////////////////////////////////////////////////////////
  // Part Number (return early for eeprom failure)

  const char *BoardPartNumberString = QTMP_PART_NUMBER_STRING;
  if (!Core::TesterBusIf().isSimMode()) {
    qtmuRet = qtmu->ReadEEPromHeader(slot, eeprom);
    if (qtmuRet != STISTATUS_OK)
      return false; // Can't read the eeprom
    BoardPartNumberString = eeprom.GetPartNumber();
  }

  pass_test = true;
  if (strcmp(BoardPartNumberString, QTMU_PART_NUMBER_STRING) == 0) {
     isQtmu = true;
  }
  else if (strcmp(BoardPartNumberString, QTMP_PART_NUMBER_STRING) == 0) {
     isQtmp = true;
  }
  else {
     pass_test = false;
  }
  pass_overall &= pass_test;

  /////////////////////////////////////////////////////////////////////
  // Version (e.g. -01)

  const char *versionString = "??";
  int BoardVersion = QTMU_BOARD_MIN_VERSION;
  if (!Core::TesterBusIf().isSimMode()) {
    versionString = eeprom.GetBoardVersion();
    BoardVersion = atoi(versionString);
  }

  int minVer;
  int maxVer = 99;

  if (isQtmu) {
    minVer = QTMU_BOARD_MIN_VERSION;
  }
  else if (isQtmp) {
    minVer = QTMP_BOARD_MIN_VERSION;
  }
  if (minVer > 0) {
    pass_test = tester->DLog(0, "Minimum version check", BoardVersion, minVer, maxVer, U_INT, "", slot, 0);
    pass_overall &= pass_test;
  }

  /////////////////////////////////////////////////////////////////////
  // Revision (e.g. -GA)

  const char *brdRevStr;
  if ( !Core::TesterBusIf().isSimMode()) {
    brdRevStr = eeprom.GetBoardRevision();
  } else if (isQtmu) {
    brdRevStr = QTMU_BOARD_MIN_REVISION_FOR_QTMU_DASH01;
  } else {
    brdRevStr = QTMP_BOARD_MIN_REVISION_FOR_QTMP_DASH00;
  }

  const char *minRevStr = "AA";
  const char *maxRevStr = "ZZ";
  if (isQtmu) {
     if (BoardVersion == QTMU_BOARD_MIN_VERSION)
     {
      minRevStr = QTMU_BOARD_MIN_REVISION_FOR_QTMU_DASH01;
     }
  }
  else if (isQtmp) {
     if (BoardVersion == QTMP_BOARD_MIN_VERSION)
     {
      minRevStr = QTMP_BOARD_MIN_REVISION_FOR_QTMP_DASH00;
    }
  }
  int brdRev = (256 * brdRevStr[0]) + brdRevStr[1];
  int minRev = (256 * minRevStr[0]) + minRevStr[1];
  int maxRev = (256 * maxRevStr[0]) + maxRevStr[1];

  char msg[512];
  snprintf(msg, sizeof(msg), "Revision check: board=%s, min=%s, max=%s",
    brdRevStr, minRevStr, maxRevStr);

  pass_test = tester->DLog(AUTONUM, msg, brdRev, minRev, maxRev, U_INT, "", slot, 0);
  pass_overall &= pass_test;

  /////////////////////////////////////////////////////////////////////

  if (!pass_overall)
  {
    char msg[512];
    snprintf(msg, sizeof(msg), "This checker is not compatible with the board in slot %d",
      slot);
    tester->DLogFailMessage(slot, TR_NO_INT, AUTONUM, "", msg);
    tester->DLogTestMessage(0, "  Checker minimum : %s-%02d-%s or %s-%02d-%s",
      QTMU_PART_NUMBER_STRING,
      QTMU_BOARD_MIN_VERSION,
      QTMU_BOARD_MIN_REVISION_FOR_QTMU_DASH01,
      QTMP_PART_NUMBER_STRING,
      QTMP_BOARD_MIN_VERSION,
      QTMP_BOARD_MIN_REVISION_FOR_QTMP_DASH00
      );
    tester->DLogTestMessage(0, "  Board version   : %s-%s-%s",
      BoardPartNumberString,
      versionString,
      brdRevStr);
  }

  return pass_overall;

} // end MinimumVersionCheck()

bool PhxMinimumVersionCheck(UINT slot)
{
  StiFlashHeader eeprom;
  bool pass_overall = true;
  bool pass_test;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);

  /////////////////////////////////////////////////////////////////////
  // Part Number (return early for eeprom failure)

  const Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
  const Core::InstrumentId &instrId(instr->getId());

  const char *BoardPartNumberString = QTMPX_PART_NUMBER_STRING;
  if (!Core::TesterBusIf().isSimMode()) {
    BoardPartNumberString = instrId.partNum().c_str();
  }

  pass_test = true;
  if (strcmp(BoardPartNumberString, QTMPX_PART_NUMBER_STRING) != 0)
     pass_test = false;

  pass_overall &= pass_test;

  /////////////////////////////////////////////////////////////////////
  // Version (e.g. -01)

  const char *versionString = "??";
  int BoardVersion = QTMU_BOARD_MIN_VERSION;
  if (!Core::TesterBusIf().isSimMode()) {
    versionString = instrId.variationId().c_str();
    BoardVersion = atoi(versionString);
  }

  int minVer = 0;
  int maxVer = 99;

  pass_test = tester->DLog(0, "Minimum version check", BoardVersion, minVer, maxVer, U_INT, "", slot, 0);
  pass_overall &= pass_test;

  /////////////////////////////////////////////////////////////////////
  // Revision (e.g. -GA)

  const char *brdRevStr;
  if ( !Core::TesterBusIf().isSimMode()) {
    brdRevStr = instrId.revisionId().c_str();
  } else {
    brdRevStr = QTMP_BOARD_MIN_REVISION_FOR_QTMP_DASH00;
  }

  const char *minRevStr = "AA";
  const char *maxRevStr = "ZZ";
  int brdRev = (256 * brdRevStr[0]) + brdRevStr[1];
  int minRev = (256 * minRevStr[0]) + minRevStr[1];
  int maxRev = (256 * maxRevStr[0]) + maxRevStr[1];

  char msg[512];
  snprintf(msg, sizeof(msg), "Revision check: board=%s, min=%s, max=%s",
    brdRevStr, minRevStr, maxRevStr);

  pass_test = tester->DLog(AUTONUM, msg, brdRev, minRev, maxRev, U_INT, "", slot, 0);
  pass_overall &= pass_test;

  /////////////////////////////////////////////////////////////////////

  if (!pass_overall)
  {
    char msg[512];
    snprintf(msg, sizeof(msg), "This checker is not compatible with the board in slot %d",
      slot);
    tester->DLogFailMessage(slot, TR_NO_INT, AUTONUM, "", msg);
    tester->DLogTestMessage(0, "  Checker minimum :  %s-%02d-%s",
      QTMPX_PART_NUMBER_STRING,
      QTMP_BOARD_MIN_VERSION,
      QTMP_BOARD_MIN_REVISION_FOR_QTMP_DASH00
      );
    tester->DLogTestMessage(0, "  Board version   : %s-%s-%s",
      BoardPartNumberString,
      versionString,
      brdRevStr);
  }

  return pass_overall;

} // end PhxMinimumVersionCheck()

// Check to see if the PMU is calibrated.  Cal valid status is stored on a
// per-tester basis, not per board, so if one OVI is un-calibrated, all PMU's
// are effectively un-calibrated, and will fail this test.
bool OviTest(unsigned int slot)
{
  if ( !g_pmu->is_pmu_calibrated(slot)  ) {
    char msg[512];
    snprintf(msg, sizeof(msg), "PMU for slot %d is not calibrated.  Exiting!",
              slot);
    tester->DLogTestMessage(1, msg);
    return(false);
 }

  return (true);
}  // OviTest()

//---------------------------------------------------------------------
//   QtmuDcv_MeasureOviVoltage()
//---------------------------------------------------------------------
// Make multiple samples of an OVI Voltage measurement and return the average.
// 
double QtmuDcv_OviMeasureVoltage()
{
  g_pmu->gate_on(g_slot, g_pmuChan2);
  tester->WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);
  double measV;
  g_pmu->measure_average(g_slot, g_pmuChan2,QtmuDcv_Num_OVI_Samples, SAMPLE_PERIOD_MINIMUM, &measV);

  return measV;

} // end QtmuDcv_OviMeasureVoltage()


//---------------------------------------------------------------------
//   QtmuDcv_MeasureOviCurrent()
//---------------------------------------------------------------------
// Make multiple samples of an OVI Current measurement and return the average.
// 
double QtmuDcv_OviMeasureCurrent()
{
  g_pmu->gate_on(g_slot, g_pmuChan2);
  tester->WaitmSec(QTMU_CHECKER_OVI_SET_VOLTAGE_DELAY);
  double measI;
  g_pmu->measure_average(g_slot, g_pmuChan2,QtmuDcv_Num_OVI_Samples, SAMPLE_PERIOD_MINIMUM, &measI);

  return measI;

} // end QtmuDcv_OviMeasureCurrent()


// Print failure codes coming from the driver. These should only happen on
// coding errors, so hopefully a user will never see it.
void printDriverFail (const char *functionName,
                      int slot,
                      int channel)
{  
   char msg[512];
   snprintf(msg, sizeof(msg),"%s: driver call failed: failure code = %d", functionName,
     QtmuErrorCode());
   tester->DLogFailMessage(slot, channel, 0, "", msg);
}

// Get the current state of the comparators. Note that which comparator
// you are actually looking at will be determined by the input mux. Take care
// how it is set up.
bool getComparatorStatus (int slot, int input, int comparator)
{
   UINT state;
   bool rval = 0;
   rval |= (QtmuReadComparatorState(slot, signalMap[input], &state) != STISTATUS_OK);
   if (rval) {
     tester->DLogFailMessage(slot, input /*channel*/, 
                             0, "", "getComparatorStatus:  failed calling QtmuReadComparatorState");
   }

   // state should have the value of TUCH0STAT or TUCH1STAT bits 4...6, i.e.
   // the un-latched real-time comparator outputs, already shifted right 4
   // bits.
   if (isQtmuTriggerInput(input))
     return ((state     ) & 0x1);
   if (comparator == COMP_VOL) // aka Comp_Start
     return ((state >> 1) & 0x1);
   if (comparator == COMP_VOH) // aka Comp_Stop
     return ((state >> 2) & 0x1);
   return 0;
}



// Set the OVI to Max (or Min for a falling edge), then set the OVI to the
// reference level.  We do this to be sure to reset the hysteresis level.
// For use with the hysteresis test.
void 
setupOVISequence(int slot, const char *seqName, int range, double
   level, int rising, int pulse_count)
{
   // 4 ranges:  2.8V direct, 2.8V filtered, 25V, 100V
   const unsigned int Range_Count = 4;
   double max_ovi[Range_Count] = {3.1, 3.1, 16,  16}; // Range of the OVI is +/-16V, but we don't want to send
   double min_ovi[Range_Count] = {-.3, -.3, -6, -16}; // 16V into the direct path.
   const int wait = 200;   // micro-seconds
   double reset_level = (!rising) ? max_ovi[range] : min_ovi[range];

   // Select the lowest Voltage range which can handle
   // both voltages without range switching
   // (as opposed to 2 separate autorange decisions).
   double maxVoltage = fabs(level);
   if (fabs(reset_level) > maxVoltage)
     maxVoltage = fabs(reset_level);
   // double vRangeValue = ViGetRangeValue(vRange);
   // printf("Selected vRange = %gV for %gV to %gV swing\n", 
   //   vRangeValue, reset_level, level);

   //
   // Record OVI sequenceXS
   StiIDriver::ClearSequencer();
   StiIDriver::StartSequenceRecording(seqName);
   for (int counter = 0; counter < pulse_count; counter++)
   {
      g_pmu->force(g_slot, g_pmuChan2, reset_level,
                   maxVoltage, 50e-3, 50e-3, DcvPmu::ForceVoltage);
      StiIDriver::WaitWithSlotWrite(wait, slot);
      g_pmu->force(g_slot, g_pmuChan2, level,
                   maxVoltage, 50e-3, 50e-3, DcvPmu::ForceVoltage);
      StiIDriver::WaitWithSlotWrite(wait, slot);
   }
   StiIDriver::EndSequenceRecording();
}


// Start a measurement and test to see if it completed
// Returns 1 if the measurement was completed, 0 if not
int 
getTMUMeasured(unsigned int slot, unsigned int input, int wait_count)
{
   bool done = 0;
   int counter = 0;
   bool rval = 0;


   if (RESET_PUSHED) return 0; // detect reset
   rval |= ((QtmuStart(slot, signalMap[input])) != STISTATUS_OK); // Start TMU Measurement

	if (Core::TesterBusIf().isSimMode()) {
		return 1;
	}

	// Read TMU Result
	while (!done && counter++ < wait_count)
	{
		if (RESET_PUSHED) return 0;
		if (isQtmuTriggerInput(input)) {
			rval |= (QtmuTriggerStatus (slot, signalMap[input], &done) != STISTATUS_OK);
		} else {
			rval |= (QtmuMeasurementStatus (slot, input, &done) != STISTATUS_OK);
		}
		StiIDriver::WaitWithSlotWrite(1, slot);
	}
	if (rval) {
		printDriverFail ("getTMUMeasured", slot, input);
	}

   return ((done) ? 1 : 0); // return pass / failed result
}

// run an OVI sequence to trip the compare hysteresis from the right
// direction, then read the comparator output.
int
getCompStatus(int slot, int input, int comparator, const char *seqName)
{
   StiIDriver::StartSequence(seqName);
   StiIDriver::WaitForSequencer(0.01);
   StiIDriver::AbortSequence();
   int state = getComparatorStatus(slot, input, comparator);
   return (state);
}


// Binary search a comparator to find the transition between successful
// measurements and failed measurements.  This should be the level to which we
// have programmed the OVI pulse, so the comparator level ends up the same as
// the OVI reference level.
bool
level_search (int slot, int input, int comparator, int range, int invert,
   double ref_level, bool useSelfTest, double high_limit, double low_limit,
   double &midpoint, const char *seqName, int wait_count)
{
   const double ConvergeLimit = 1e-3;
   double high = high_limit, low = low_limit;
   int rval = 0;


   while (fabs (high - low) > ConvergeLimit)  
   {
      if (RESET_PUSHED) return FALSE; // detect reset

      midpoint = (high + low) / 2.0;                                // test level for this iteration of search
      //
      // program test level into comparator
      if (isQtmuTriggerInput(input))
	 QtmuSetVtrig (slot, input, midpoint);
      else
      {
	 QtmuSetVoh (slot, input, midpoint);
	 QtmuSetVol (slot, input, midpoint);
      }
      // Do the measurement. We don't care about the results, only if a
      // measurement was successfully taken. A successful measurement
      // indicates the comparator was in the passing range.  The
      // success/failure of the measurement is the basis of binary search.

      // This asserts Voh/Vol levels.
      rval |= (QtmuStart(slot, signalMap[input]) != STISTATUS_OK);
      StiIDriver::WaitWithSlotWrite(1000, slot);  // allow level DACs to settle.

      int counter = 0;
      const int averaging = 5; // How many times to repeat the sample. For enhanced accuracy
      for (int averaging_idx = 0; averaging_idx < averaging; averaging_idx++)
      {
         if (useSelfTest)
	    counter += getTMUMeasured(slot, input, wait_count);
	 else
	    counter += getCompStatus(slot, input, comparator, seqName);

      }
      bool failed_measurement = (counter > averaging/2);
		if (Core::TesterBusIf().isSimMode()) {
			failed_measurement = ((midpoint < (high_limit + low_limit)/2) ^ (comparator == COMP_VOL));
		}

      if (failed_measurement)
	 low = midpoint;
      else
	 high = midpoint;
   } // while binary search

   bool passed = fabs (midpoint - low_limit) > 2*ConvergeLimit && fabs (midpoint - high_limit) > 2*ConvergeLimit;
   if (rval)
      printDriverFail("level_search", slot, input);

   return (passed && !rval);
}


// SPR 126366:  Add logic to save/restore cal state at start and end of each slot.
// Key is slot num, second is calibration state (pass, fail, etc.).
static std::map<int, CCV_STATE> previous_cal_state;

// Tells the driver to restore the cal state to the last saved state.
// No explicit copying / assigning of cal values is done, it just sets
// a flag used by the QTMU driver.
static void restore_qtmu_cal_state(int slot)
{
  QtmuBoard* qtmuBoard = QtmuGetBoard(slot);
  if (previous_cal_state.find(slot) == previous_cal_state.end()) {
      // If the map entry is not found, handle this as an uncalibrated slot.
      qtmuBoard->SetCalibrated(CCV_NOT_RUN);
      return;
  }

  qtmuBoard->SetCalibrated(previous_cal_state[slot]);
}

// Save the current qtmu cal state.
// No explicit copying / assigning of cal values is done.
// The actual cal tables (in the driver) are not saved or changed.
static void save_qtmu_cal_state(unsigned int slot)
{
  QtmuBoard* qtmuBoard = QtmuGetBoard(slot);

  previous_cal_state[slot] = qtmuBoard->GetCalibrated();
	//cout << "save prev cal state for slot " << slot << " to " << previous_cal_state[slot] << endl;
}

//------------------------------------------------------------------------------
//  The Qtmu checker uses global arrays and structures
//  to keep status on what parts of the QTMU have failed.
//  Subsequent tests are skipped, to save time and reduce datalog clutter,
//  if earlier tests failed.
//
//  The globals keep status of exactly one board.
//  This function initializes the globals.
//  It must be executed for each board.
//------------------------------------------------------------------------------
CCV_STATE QtmuCleanup(int slot){
    restore_qtmu_cal_state(slot);
    return CCV_PASSED;
}

CCV_STATE QtmuDcvInitialization(UINT Slot){

  char msg[512];

  // This is the beginning of the slot loop, save the cal state.
  save_qtmu_cal_state(Slot);

  tester->DLogTestTitle("qtmu_ck: DcvInitialization");

  int i;
  unsigned int    channel;
  eQtmuPath       path;
  eQtmuFilter     filter;

  //There is no need of GetIDriverPointer call, because qtmu, ovi, sba,... are 
  //global variables, initialized in TestExecApi's LoadBoardDriver(slot, driver) function
  //Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
  QtmuBoard* qtmuBoard = QtmuGetBoard(Slot);
  STISTATUS qtmuRet;

  for (channel = QTMU_SIGNAL1_A; channel <= QTMU_TRIGGER4 ; channel++)
  {
    DirectPathConnectivity[channel] = true;
    for (path = IndirectPath; path <= BufferedPath_100V; path++) {
      for (filter = Filter100KHz; filter <= Filter10MHz; filter++) {
        FilteredPathConnectivity[channel][path][filter] = true;
      }
    }
  }

  for (i = 0 ; i < QTMU_RIDER_CARDS_PER_BOARD; i++)
    tmu_present[i] = true;

  TESTHEAD_SLOT_TYPE this_type = StiIDriver::GetBoardType(Slot);
  if (this_type != TH_SLOT_QTMU)
  {
    snprintf(msg, sizeof(msg), "Slot %d is not a Qtmu", Slot);
    tester->DLogFailMessage(Slot, TR_NO_INT, 10000, "", msg);
    return CCV_ABORTED;
  }

  bool passMinimumVersionCheck = false;
  if (!g_sysPhx)
	  passMinimumVersionCheck = MinimumVersionCheck(Slot);
  else
	  passMinimumVersionCheck = PhxMinimumVersionCheck(Slot);
  if (!passMinimumVersionCheck)
  {
	  snprintf(msg, sizeof(msg), "Skipping slot %d", Slot);
	  tester->DLogFailMessage(Slot, TR_NO_INT, 10001, "", msg);
	  return CCV_ABORTED;
  }

  bool test_pass = OviTest(Slot);
  if (! test_pass)
  {
      return CCV_NOT_RUN;
  }

  // For repeatability, tell the driver not to use the cal tables (if any)
  // and run the checker with nominal cal factors.
  // SPR 126366:  change to the CCV flag approach, rather than explicitly
  // loading nominal cal values into the cal tables.
  qtmuBoard->SetCalibrated(CCV_NOT_RUN);

  qtmuRet = QtmuInitialize(Slot);
  QtmuDcv_CheckDriverReturnValue("QtmuInitialize", qtmuRet, Slot);

  #define INITIALIZE_TRIMPOT 1
  static int do_initialize_trimpot = INITIALIZE_TRIMPOT;
  if (do_initialize_trimpot)
  {
    // Initialize the trimpot to the default value.
    // This should be in qtmu->Initialize(), not here, so if/when
    // it is added to the driver this entire section should be deleted.

    for (channel = QTMU_SIGNAL1_A; channel <= QTMU_TRIGGER4; channel++)
    {
      qtmuRet = qtmu->SetCalpot(Slot, channel, wiperA, QTMU_BUFFERED_PATH_25V_NOM_TRIM);
      QtmuDcv_CheckDriverReturnValue("qtmu->SetCalpot", qtmuRet, Slot, channel);
    }
    //EVt_delay(0.010,"qtmu->SetCalpot(25V)",__FILE__,__LINE__);
    tester->Wait(0.010);

    for (channel = QTMU_SIGNAL1_A; channel <= QTMU_TRIGGER4; channel++)
    {
      qtmuRet = qtmu->SetCalpot(Slot, channel, wiperB, QTMU_BUFFERED_PATH_100V_NOM_TRIM);
      QtmuDcv_CheckDriverReturnValue("qtmu->SetCalpot", qtmuRet, Slot, channel);
    }
    //EVt_delay(0.010,"qtmu->SetCalpot(100V)",__FILE__,__LINE__);
    tester->Wait(0.010);

  }

  /////////////////////////////////////////////////////////////////////
  // Open the selftest relays, in case they were left closed
  // by some previous program or interrupted code
  QtmuDcv_SelfTestControl(Slot, QtmuDcv_SelfTestDisconnect, 0);

  /////////////////////////////////////////////////////////////////////
  // Disconnect the OVI from the backplane and loadboard,
  // in case they were left connected by some previous program
  // or interrupted code

  g_pmu->gate_off(g_slot, g_pmuChan2);
  g_pmu->open_local_ground_sense(g_slot);
  g_pmu->open_relay_cal_bus(g_slot, g_pmuChan2);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
  tester->WaitmSec(QTMU_CHECKER_OVI_RELAY_DELAY);

  /////////////////////////////////////////////////////////////////////
  // Disconnect all of the channels from the calbus and loadboard
  for (channel = QTMU_SIGNAL1_A; channel <= QTMU_TRIGGER4; channel++)
  {
    qtmuRet = qtmu->DisconnectPath(Slot, channel);
    QtmuDcv_CheckDriverReturnValue("qtmu->DisconnectPath", qtmuRet, Slot, channel);
  }
  //EVt_delay(QTMU_CHECKER_RELAY_DELAY, "DisconnectPath",__FILE__,__LINE__);
  tester->Wait(QTMU_CHECKER_RELAY_DELAY);

  /////////////////////////////////////////////////////////////////////
  // The existence and state of the loadboard and chicklet are unknown.
  // The chicklet, if present, is powered on in an unknown state,
  // and the loadboard OVI relays are in an unknown state.
  //
  // That is OK because the loadboard and chicklet are isolated:
  // * the OVI has been disconnected from analog bus 3/4,
  // * the Qtmu DutIO relays have been opened,
  // * the Qtmu DUT_TEST_CON (DT) relay has been opened.

  return CCV_PASSED;
}


