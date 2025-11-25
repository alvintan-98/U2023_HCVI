#pragma once

/*************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: AT1x_DiagUtil.h
//
// Purpose: Utility functions for use by AT1x diags.
//
// History:
//   10/26/2016 Anthony T. Created
//
//////////////////////////////////////////////////////////////////////////

#include <vector>
#include "XDB/Phoenix/derived/registers/SDU.h"  //for SDU XDB info
#include "libdiags/DcvUtils/DcvZoneSearch.h"
#include "support_lib/at1x_config_support/cal_data/AT1xDcvHwAccess.h"

// Forward declarations of classes and typedefs used in the header file.  The
// idea is to avoid dependencies on other header files whenever possible.

namespace UTL {
  class FloatS1D;
  class PinM;
  class PinML;
};
class utl_IPinML;

// Utility functions intended for use by AT1x diags.

namespace {

  // verbose bits
  enum {
    SUPPORT_INFO      = 0x1,
    AVG_DATA_SAMPLES  = 0x2,
    SWITCH_STATE_INFO = 0x4,
    SIM_TRACE         = 0x8,
  };

  const int FIRST_THCTL_SLOT(30);
  const int SECOND_THCTL_SLOT(62);

  const unsigned long I2C_CSR_NACKBITS =
    LTXC::SDU::SEG1::SDU::I2C_CSR_COL_ERR |
    LTXC::SDU::SEG1::SDU::I2C_CSR_NAK_ERR | 
    LTXC::SDU::SEG1::SDU::I2C_CSR_NSI_ERR |
    LTXC::SDU::SEG1::SDU::I2C_CSR_RD_ERR  | 
    LTXC::SDU::SEG1::SDU::I2C_CSR_WR_ERR;
  const unsigned long I2C_CSR_SETUP_USR =
    LTXC::SDU::SEG1::SDU::I2C_CSR_SDA_DLY_WE |
    LTXC::SDU::SEG1::SDU::I2C_CSR_PORT_WE    | 0x10 | 
    LTXC::SDU::SEG1::SDU::I2C_CSR_SPEED_WE;
  const unsigned long I2C_CSR_SETUP_SYS =
    LTXC::SDU::SEG1::SDU::I2C_CSR_SDA_DLY_WE |
    LTXC::SDU::SEG1::SDU::I2C_CSR_PORT_WE    | 0x20 |
    LTXC::SDU::SEG1::SDU::I2C_CSR_SPEED_WE;

  //Initialize value for I2C bus.  To be written to I2C_CSR register.
  //NOTE - the above currently result in:
  //      0x300000 = clear COL_ERR and NAK_ERR bits
  //      0x D0000 = clear NSI_ERR, RD_ERR, and WR_ERR bits
  //      0x   400 = 24nS SDA_DLY
  //      0x    50 = select PORT = 1, i.e. user I2C
  //      0x     4 = select SPEED = 400KHz
  //      0x3D0454;

  const unsigned I2C_INIT_USR = I2C_CSR_NACKBITS | I2C_CSR_SETUP_USR;  //Select user I2C bus.
  const unsigned I2C_INIT_SYS = I2C_CSR_NACKBITS | I2C_CSR_SETUP_SYS;  //Select system I2C bus.
  const unsigned I2C_CTL_BITS =
    LTXC::SDU::SEG1::SDU::I2C_WR_RD_RST |
    LTXC::SDU::SEG1::SDU::I2C_WR_START  |
    LTXC::SDU::SEG1::SDU::I2C_WR_STOP   |
    LTXC::SDU::SEG1::SDU::I2C_WR_MODE |
    (1 << LTXC::SDU::SEG1::SDU::I2C_WR_SHFT_CNT_OFFSET);

  enum DcvMode {
    // Values correspond to integers used in the XML files, for task parameter
    // DcvMode.
    checker = 1,
    calibrate = 2,
    verify = 3,
  };

  typedef std::vector<double> MeasData;
  typedef std::map<int, MeasData> MeasDataMap;
  
};

class AT1xDcvUtil {
public:

  enum AT1xSwitchState {
    // These enum values correspond to the bit values (with write enable mask)
    DISCONNECT = 0,
    CONNECT   
  };

  enum AT1xSwDutConnType {
    DUT_CONN_DUT_SAFE     = 0x0001,
    DUT_CONN_MATRIX_DC    = 0x0002,
    DUT_CONN_MATRIX_DIG   = 0x0004,
    DUT_CONN_DIG_CAN      = 0x0008,
    DUT_CONN_DIG_LIN      = 0x0010,
    DUT_CONN_TMU_WFMS     = 0x0020,
    DUT_CONN_VI_DISCHARGE = 0x0040,
    DUT_CONN_VI_TRANSIENT = 0x0080,
    DUT_CONN_VI_BDMS      = 0x0100,
    DUT_CONN_ALL =
      DUT_CONN_DUT_SAFE     |
      DUT_CONN_MATRIX_DC    |
      DUT_CONN_MATRIX_DIG   |
      DUT_CONN_DIG_CAN      |
      DUT_CONN_DIG_LIN      |
      DUT_CONN_TMU_WFMS     |
      DUT_CONN_VI_DISCHARGE |
      DUT_CONN_VI_TRANSIENT |
      DUT_CONN_VI_BDMS 
  };

  // This function connects/disconnects the SW_DUT_CONNECT register
  // ARGS:
  // First Parameter
  //   pins
  //     specifies which pins to connect/disconnect to the SW_DUT_CONNECT register bits.
  //     The connection will be made for all pins and (slots) represented
  //     in the pin list.  
  // Second parameter
  //   kSwitch
  //     This mode is an int and can be OR'd with multiple enums.
  //     Per the AT1xSwDutConnType enum, one of
  //       DUT_CONN_DUT_SAFE
  //       DUT_CONN_MATRIX_DC
  //       DUT_CONN_MATRIX_DIG
  //       DUT_CONN_DIG_CAN
  //       DUT_CONN_DIG_LIN
  //       DUT_CONN_TMU_WFMS
  //       DUT_CONN_VI_DISCHARGE
  //       DUT_CONN_VI_TRANSIENT
  //       DUT_CONN_VI_BDMS  
  //       
  // Third parameter
  //   state
  //     Per the enum, one of
  //       DISCONNECT
  //       CONNECT
  // RETURN:
  //   true for success, false for failure.
  //   Error conditions are reported via UTL_ReportError.
  bool connectDutRly(utl_IPinML const & iPins, int dutConn, LTXC::AT1x::AT1xSwitchState state);

  enum AT1xSlmsType {
    SLMS_HV = 0,
    SLMS_LV
  };

  // This function connects the SLMS (BDMS) and SLMS_LV (BDMS_LV)
  // NOTE: Must call this function to connect/disconnect SLMS and SLMS_LV
  //       to avoid any damage to the SLMS_LV mechanical relay.
  //       DO NOT write register directly to connect/disconnect the SLMS and SLMS_LV bits.
  // ARGS:
  // First Parameter
  //   pins
  //     specifies which pins to connect to the SLMS and SLMS_LV.
  //     The connection will be made for all pins and (slots) represented
  //     in the pin list.  
  // Second parameter
  //   kSwitch
  //     This mode is an int and can be OR'd with multiple enums.
  //     Per the AT1xSlmsType enum, one of
  //       SLMS_HV 
  //       SLMS_LV 
  //       
  // Third parameter
  //   state
  //     Per the enum, one of
  //       DISCONNECT
  //       CONNECT
  // RETURN:
  //   true for success, false for failure.
  //   Error conditions are reported via UTL_ReportError.
  bool connectSlmsRly(
    LTXC::Core::Resource const & rsrc,
    LTXC::AT1x::AT1xSlmsType slmsType,
    LTXC::AT1x::AT1xSwitchState state);
  bool connectSlmsRly(
    utl_IPinML const & iPins,
    LTXC::AT1x::AT1xSlmsType slmsType,
    LTXC::AT1x::AT1xSwitchState state);

  enum AT1xMechaRly {
    CHSW_K_AC    = 0x01,
    CHSW_K_DC    = 0x02,
    CALBUS_BHF   = 0x08,
    MECHA_ALL = CHSW_K_AC | CHSW_K_DC | CALBUS_BHF
  };

  // This function connects the K_AC, K_DC, and BHF
  // ARGS:
  // First Parameter
  //   pins
  //     specifies which pins to connect to the K_AC/K_DC/BHF.
  //     The connection will be made for all pins and (slots) represented
  //     in the pin list.  
  // Second parameter
  //   kSwitch
  //     This mode is an int and can be OR'd with multiple enums.
  //     Per the AT1xMechaRly enum, one of
  //       CHSW_K_AC 
  //       CHSW_K_DC
  //       CALBUS_BHF
  //       
  // Third parameter
  //   state
  //     Per the enum, one of
  //       DISCONNECT
  //       CONNECT
  //
  //  Dependency on photo relays/switches:
  //    K_AC: DIG, HV_TERM, 180R_DIFF, 60R_DIFF, 100C_DIFF, SLMS, SLMS_LV, CAL, VI
  //    K_DC: VI, CAL
  //    BHF:  CAL_HF, ATTEN_HF
  //
  // RETURN:
  //   true for success, false for failure.
  //   Error conditions are reported via UTL_ReportError.
  bool connectMechaRly(
    utl_IPinML const & iPins,
    int mechaRly,
    LTXC::AT1x::AT1xSwitchState state,
    bool fixViolation = false);

  enum AT1xPhotoPerBoardRly {
    CALSW_CAL_100UA_LOAD         = 0x00000001, // per board
    CALSW_DAC_DIAG_MON           = 0x00000002, // per board
    CALSW_CAL_HS                 = 0x00000004, // per board
    CALSW_CAL_HF                 = 0x00000008, // per board
    CALSW_CAL_ATTEN_ENA          = 0x00000010, // per board
    CALSW_CAL_ATTEN_HS           = 0x00000020, // per board
    CALSW_ATTEN_HF               = 0x00000040, // per board
    CALSW_CLAMP_6_8V             = 0x00000080, // per board
    CALSW_TREF_CONNECT           = 0x00000100, // per board
    CALSW_LOADBOARD_CLK_PWR_ENA  = 0x00000200, // per board

    PER_BOARD_PHOTO_ALL =
      CALSW_CAL_100UA_LOAD         |
      CALSW_DAC_DIAG_MON           |
      CALSW_CAL_HS                 |
      CALSW_CAL_HF                 |
      CALSW_CAL_ATTEN_ENA          |
      CALSW_CAL_ATTEN_HS           |
      CALSW_ATTEN_HF               |
      CALSW_CLAMP_6_8V             |
      CALSW_TREF_CONNECT           |
      CALSW_LOADBOARD_CLK_PWR_ENA 
  };

  // This function connects the photo per-board relays (CALSW_STATE register)
  // ARGS:
  // First Parameter
  //   pins
  //     specifies which pins to connect to the photo per-board relays.
  //     The connection will be made for all pins and (slots) represented
  //     in the pin list.  
  // Second parameter
  //   kSwitch
  //     This mode is an int and can be OR'd with multiple enums.
  //     Per the AT1xPhotoPerBoardRly enum, one of
  //         CALSW_CAL_100UA_LOAD
  //         CALSW_DAC_DIAG_MON
  //         CALSW_CAL_HS
  //         CALSW_CAL_HF
  //         CALSW_CAL_ATTEN_ENA
  //         CALSW_CAL_ATTEN_HS
  //         CALSW_ATTEN_HF
  //         CALSW_CLAMP_6_8V
  //         CALSW_TREF_CONNECT
  //         CALSW_LOADBOARD_CLK_PWR_ENA
  //       
  // Third parameter
  //   state
  //     Per the enum, one of
  //       DISCONNECT
  //       CONNECT
  // RETURN:
  //   true for success, false for failure.
  //   Error conditions are reported via UTL_ReportError.
  bool connectPerBoardPhotoRly(
    LTXC::Core::Resource const & slotRsrc,
    int photoRly,
    LTXC::AT1x::AT1xSwitchState state);

  enum AT1xPhotoRly {
    // per channel
    CHSW_DIG                     = 0x00000001,
    CHSW_VI                      = 0x00000002, 
    CHSW_WFMS                    = 0x00000004,
    CHSW_HV_TERM                 = 0x00000008,
    CHSW_HV_TERM_500             = 0x00000010,
    CHSW_HV_TERM_10NF            = 0x00000020,
    CHSW_TRANSIENT               = 0x00000040,
    CHSW_CAL                     = 0x00000080,
    CHSW_180R_DIFF               = 0x00000100,
    CHSW_60R_DIFF                = 0x00000200,
    CHSW_100C_DIFF               = 0x00000400,
    CHSW_LDR                     = 0x00000800,
 
    // per segment and per board
    CALSW_SEG_CAL                = 0x00001000, // per seg

    // cal bus
    CALBUS_G                     = 0x00002000,
    CALBUS_BHS                   = 0x00004000,
    CALBUS_BLS                   = 0x00008000,
    CALBUS_BLF                   = 0x00010000, // mechanical relay but there is not current flow through

    PHOTO_ALL =
      // per channel
      CHSW_DIG                     |
      CHSW_VI                      |
      CHSW_WFMS                    |
      CHSW_HV_TERM                 |
      CHSW_HV_TERM_500             |
      CHSW_HV_TERM_10NF            |
      CHSW_TRANSIENT               |
      CHSW_CAL                     |
      CHSW_180R_DIFF               |
      CHSW_60R_DIFF                |
      CHSW_100C_DIFF               |
      CHSW_LDR                     |
      // per segment
      CALSW_SEG_CAL                |
      // cal bus
      CALBUS_G                     |
      CALBUS_BHS                   |
      CALBUS_BLS                   |
      CALBUS_BLF
  };

  // This function connects the photo relays (CHSW_STATE, CALSW_STATE, and CALBUS registers)
  // ARGS:
  // First Parameter
  //   pins
  //     specifies which pins to connect to the photo relays.
  //     The connection will be made for all pins and (slots) represented
  //     in the pin list.  
  // Second parameter
  //   kSwitch
  //     This mode is an int and can be OR'd with multiple enums.
  //     Per the AT1xPhotoRly enum, one of
  //       per channel
  //         CHSW_DIG
  //         CHSW_VI 
  //         CHSW_WFMS
  //         CHSW_HV_TERM
  //         CHSW_HV_TERM_500
  //         CHSW_HV_TERM_10NF
  //         CHSW_TRANSIENT
  //         CHSW_CAL
  //         CHSW_180R_DIFF
  //         CHSW_60R_DIFF
  //         CHSW_100C_DIFF
  //         CHSW_LDR
  //       per segment
  //         CALSW_SEG_CAL
  //       cal bus
  //         CALBUS_G
  //         CALBUS_BHS
  //         CALBUS_BLS
  //         CALBUS_BLF
  //       
  // Third parameter
  //   state
  //     Per the enum, one of
  //       DISCONNECT
  //       CONNECT
  // RETURN:
  //   true for success, false for failure.
  //   Error conditions are reported via UTL_ReportError.
  bool connectPhotoRly(utl_IPinML const & iPins, int photoRly, LTXC::AT1x::AT1xSwitchState state);

  void displayAllRly(utl_IPinML const & iPins, std::string const & msg);

  // This function disconnects all relays 
  // ARGS:
  // First Parameter
  //   pins
  //     specifies which pins to disConnect.
  // RETURN:
  //   true for success, false for failure.
  //   Error conditions are reported via UTL_ReportError.
  bool disconnectAll(utl_IPinML const & iPins);

  void minimizeCrosstalkFromTdComparator(utl_IPinML const & iPins);

  // get the per-board first segment resource map from all AT1x resources
  void getPerBoardFirstSegRsrcMap(std::map<int, LTXC::Core::Resource> & perBoardFirstSegRsrcMap);

  // get the per-board resource map from all AT1x resources
  void getPerBoardRsrcMap(std::map<int, LTXC::Core::Resource> & perBoardRsrcMap);

  // Build 4 pin groups and each group has 16 channels (per segment):
  // pin group 1:  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16
  // pin group 2: 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31 32
  // pin group 3: 33 34 35 36 37 38 39 40 41 42 43 44 45 46 47 48
  // pin group 4: 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63 64
  int getPinsPerSegMap(
    utl_IPinML const & iPins,
    std::map < int, utl_IPinML > & iPinsPerSegMap,
    std::map < int, UTL::PinML > & pinsPerSegMap);

  // Build 8 pin groups and each group has 8 channels (per bank):
  // pin group 1:  1  2  3  4  5  6  7  8 
  // pin group 2:  9 10 11 12 13 14 15 16
  // pin group 3: 17 18 19 20 21 22 23 24
  // pin group 4: 25 26 27 28 29 30 31 32
  // pin group 5: 33 34 35 36 37 38 39 40
  // pin group 6: 41 42 43 44 45 46 47 48
  // pin group 7: 49 50 51 52 53 54 55 56
  // pin group 8: 57 58 59 60 61 62 63 64
  void getPinsPerAdcBankMap(
    utl_IPinML const & iPins,
    std::map < int, utl_IPinML > & iPinsPerSegMap,
    std::map < int, UTL::PinML > & pinsPerSegMap);

  // Build a pin group that has first channel of each ADC bank for 8 banks:
  // pin group:  1 9 17 25 33 41 49 57
  void getFirstPinsAcrossAdcBanks(
    utl_IPinML const & iPins,
    utl_IPinML & iPinsAcrossAdcBanks,
    UTL::PinML & pinsAcrossAdcBanks);

  // Build 4 pin groups and each group has 16 channels (across SLMS):
  // pin group 1:  1  2  3  4 17 18 19 20 33 34 35 36 49 50 51 52
  // pin group 2:  5  6  7  8 21 22 23 24 37 38 39 40 53 54 55 56
  // pin group 3:  9 10 11 12 25 26 27 28 41 42 43 44 57 58 59 60 
  // pin group 4: 13 14 15 16 29 30 31 32 45 46 47 48 61 62 63 64
  void getPinsAcrossSlmsMap(
    utl_IPinML const & iPins,
    std::map < int, utl_IPinML > & iPinsAcrossSlmsMap,
    std::map < int, UTL::PinML > & pinsAcrossSlmsMap);

  // Build 16 pin groups and each group has 4 channels:
  // pin group 1:   1 17 33 49
  // pin group 2:   2 18 34 50
  // pin group 3:   3 19 35 51
  // ...
  // pin group 16: 16 32 48 64 
  void getPinsAcrossSegMap(
    utl_IPinML const & iPins,
    std::map < int, utl_IPinML > & iPinsAcrossSegMap,
    std::map < int, UTL::PinML > & pinsAcrossSegMap);

  // Ensure the CAN or Differential pin pairs (ex. 1-2, 3-4, ...) for a given slot
  bool ensureOddEvenPinPairs(
    utl_IPinML const & iPins,
    LTXC::Core::Resource const & slotRsrc,
    int slot,
    utl_IPinML & iOutputPins,
    UTL::PinML & outputPins,
    std::string const & msg,
    bool displayMsg = true);

  // return the total number of pins of the CAN or Differential pin pairs (ex. 1-2, 3-4, ...) for all slots
  int getTotalNumPinsOfCanPinPairs(
    utl_IPinML const & iPins,
    std::map<int, LTXC::Core::Resource> & perBoardRsrcMap);

  // Ensure the MV PreCal pin pairs (ex. 1-9), 2-10, ...)
  bool ensureMvPreCalPinPairs(
    utl_IPinML const & iPins,
    LTXC::Core::Resource const & slotRsrc,
    int slot,
    utl_IPinML & iOutputPins,
    UTL::PinML & outputPins,
    bool displayMsg = true);

  void MeasureVSamples(
    utl_IPinML const & pins,
    MeasDataMap& results,
    double simVal,
    int samples,
    std::map<int, double> * measRefMap = 0);

  void MeasureVSamplesUnCal(
    utl_IPinML const & pins,
    MeasDataMap& results,
    double simVal,
    int samples,
    std::map<int, double> * measRefMap = 0);

  void parseCommaSepString(const char * paramName, std::vector<double> & values);
  void connectLoadboard(utl_IPinML const & iPins, int segment, int lbConBits);
  bool checkFingerBoard(utl_IPinML const & iPins);


  // set VIH/VIL
  void SetVil(utl_IPinML const & iPins, double value);
  void SetDriveMode(utl_IPinML const & iPins, LTXC::AT1x::AT1x_DIGITAL_DRV_MODE drvMode);

  // set up, start, wait, and measure waveforms
  void MeasureWaveform(
    utl_IPinML const & iPins,
    double riseVol,
    double riseVmid,
    double riseVoh,
    double fallVol,
    double fallVmid,
    double fallVoh,
    double period,
    double resolution,
    double invalidValue,
    int timeout, // in usec
    std::map<int, double> & wfDataMap);

  virtual ~AT1xDcvUtil();
  static AT1xDcvUtil *getInstance();

private:
  // Disallow copies, and allow only the getInstance member function to
  // create the singleton instance.
  AT1xDcvUtil();
  AT1xDcvUtil(const AT1xDcvUtil&);
  AT1xDcvUtil & operator=(const AT1xDcvUtil&);

  LTXC::AT1x::AT1xDcvHwAccess * dcvHwAccess;
};

//******************************************************
//* Support binary and linear searches
//******************************************************
//
#define FILT_OUT_SEARCH_DATA            1
#define VRF_LINEAR_SEARCH_STEP          1
#define DRIVER_VALIDATION_DISABLE       1
#define HOT_ZONE_TESTING                1   // 0: all in one zone; 1: one zone per slot

#define DISPLAY_HOT_ZONE                0 
#define DISPLAY_VTHRESHOLD_VALUE        0 

int const SEARCH_SAMPLE_COUNT(3);
double const SEARCH_FILT_RATE(0.5);
int const NUM_OF_LSB(1);

// add some padding steps to the linear search to search 16 wider steps further than the hotzone.
// Note: Since the generic linear search algorithm does not include the first and last points of
//       the linear search points during the analysis, only 14 points of padding is used here.
int const LINEAR_STEP_ZONE_PADDING(16);

class ThresholdStep : public DCV::DcvSearchStep
{
protected:
  int verbose;
  bool isTdTest;
  bool isLeakageTestRef;
  bool isLeakageTestSlms;
  bool isVclampTestSlms;
  bool isVclampTestThctl;
  int tripTarget; // 0 means trip high, 1 means trip low
  double vThreshold;
  int tdReadAvgCount;

public:
  //******************************************************
  //* Constructor
  //******************************************************
  ThresholdStep(
    utl_IPinML const &  iPins,
    unsigned int        pinsPerHotzone,
    unsigned int        samplesPerExec,
    double              LSB
  ) : DcvSearchStep(iPins, pinsPerHotzone, samplesPerExec, LSB, LINEAR_STEP_ZONE_PADDING)
  {
    verbose = 0;
    isTdTest = false;
    isLeakageTestRef = false;
    isLeakageTestSlms = false;
    isVclampTestSlms = false;
    isVclampTestThctl = false;
    tdReadAvgCount = 1;
  }

  //******************************************************
  //* Destructor
  //******************************************************
  ~ThresholdStep() {}

  //******************************************************
  //*
  //******************************************************
  void SetVerbose(int value)
  {
    verbose = value;
  }

  void SetTripTarget(int value)
  {
    tripTarget = value;
  }

  void SetIsTdTest(bool flag)
  {
    isTdTest = flag;
  }

  void SetIsLeakageTestRef(bool flag)
  {
    isLeakageTestRef = flag;
  }

  void SetIsLeakageTestSlms(bool flag)
  {
    isLeakageTestSlms = flag;
  }

  void SetIsVclampTestSlms(bool flag)
  {
    isVclampTestSlms = flag;
  }

  void SetIsVclampTestThctl(bool flag)
  {
    isVclampTestThctl = flag;
  }

  void SetTdReadAvgCount(int count)
  {
    tdReadAvgCount = ((count % 2) ? count : (count + 1));
  }

  //******************************************************
  //*
  //******************************************************
  virtual bool SetupStep(utl_IPinML const & zonePin, int hwVal);

  //******************************************************
  //* Use default
  //******************************************************
  bool ExecuteStep();

  //******************************************************
  //*
  //******************************************************
  virtual void GetSampleCounts(utl_IPinML const & zonePin, UTL::UnsignedS1D &count);

}; // class ThresholdStep
