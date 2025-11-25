#pragma once

/*************************************************************************\
* (c) Copyright 2017-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: AT1xDcvHwAccess.h
//
// Purpose: Utility functions for use by AT1x diags.
//
// History:
//   11/30/2017 Anthony T. Created
//
//////////////////////////////////////////////////////////////////////////

#include <math.h>
#include <vector>
#include "XDB/Phoenix/derived/registers/PHX_AT1x.h"  //AT1x register defs
#include "instrument_generic/generic/Instrument.h" // LTXC::Core::Resource

// Utility functions intended for use by AT1x calibration.

namespace LTXC {
  namespace AT1x {

    double const MIN_SLMS_FV(10e-3); // 10 mV
    double const THCTL_SLMS_RES_AT1x(40.0); // THCTL to SLMS resistance (40 Ohms)
    double const MIN_THCTL_FI(20e-9); // 20 nA
    int const DBG_WF_SAMP_CAL_SIGN_BIT(0x4000);
    int const DBG_WF_SAMP_UNCAL_SIGN_BIT(0x2000);
    double const TD_DAC_REF_MINIMIZE_CROSSTALK(50.0); // use 50V to minimize crosstalk from TD comparator
    double const WFMS_ADDER(static_cast<unsigned int>(static_cast<int>((14.0 / LTXC::PHX_AT1x::SEG1::CHEZ::WF_VCAL_OFFSET_VAL_LSB + 0.5))) * LTXC::PHX_AT1x::SEG1::CHEZ::WF_VCAL_OFFSET_VAL_LSB);
    double const NO_ATTEN_FV_MAX(8.5); // To have accuracy, Use THCTL bypassing attenuator for FV < 8.5V
    double const WRAP_PERIOD(1e-6);  // 1 us wrapped around period
    double const HALF_WRAP_PERIOD(WRAP_PERIOD/2.0); // 0.5 us half wrapped around period

    // transient thresdhold change: 0.11 ms
    double const TRANSIENT_TRESDHOLD_DELAY(0.11e-3);
    // all switchs and relays except SLMS (including those in THCTL): 0.65 ms
    double const GENERIC_SWITCH_DELAY(0.65e-3);
    // SLMS 1.75 ms
    double const SLMS_DELAY(1.75e-3);
    // SLMS FV range change: 5.6 ms
    double const SLMS_FV_RANGE_DELAY(5.6e-3);
    //SLMS FV voltage change: 0.16 ms
    double const SLMS_FV_VOLTAGE_DELAY(0.16e-3);
    //LIN voltage change: 1 ms
    double const LIN_VOLTAGE_DELAY(1e-3);
    // LIN change H/L state: 0.65 ms
    double const LIN_H_L_STATE_DELAY(0.65e-3);
    // DC/DC supply power up: 100 ms
    double const DC_DC_SUPPLY_POWER_UP_DELAY(100e-3);
    // current measure sample delay
    double const MI_MEAS_SAMPLE_DELAY(20e-6);
    // THCTL small force delay: 0.22 ms
    double const THCTL_SMALL_FORCE_DELAY(0.22e-3);
    // THCTL big force delay: 10 ms
    double const THCTL_BIG_FORCE_DELAY(10e-3);
    // LIN LDR switch delay: 10 us
    double const LIN_LDR_SWITCH_DELAY(10e-6);
    // Loadboard connect delay: 2.3 ms
    double const LOADBOARD_CONN_DELAY(2.3e-3);
    // Main street delay: 100 ms
    double const MAIN_STREET_DELAY(100e-3);

    int const AT1x_US_TIMEOUT(0.5e6); // 0.5s

    const double AT1x_HI_RES(1e-9);
    const double AT1x_LO_RES(20e-9);

    enum AT1x_DIGITAL_DRV_MODE
    {
      AT1x_DIGITAL_DRV_MODE_PATTERN,  /**< Driver under pattern control */
      AT1x_DIGITAL_DRV_MODE_LOW,      /**< Driver always low */
      AT1x_DIGITAL_DRV_MODE_HIGH,     /**< Driver always high */
      AT1x_DIGITAL_DRV_MODE_OFF,      /**< Driver always off. */
      AT1x_DIGITAL_DRV_MODE_ON        /**< Driver always on. */
    };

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

    enum AT1xSlmsType {
      SLMS_HV = 0,
      SLMS_LV
    };

    enum AT1xMechaRly {
      CHSW_K_AC    = 0x01,
      CHSW_K_DC    = 0x02,
      CALBUS_BHF   = 0x08,
      MECHA_ALL = CHSW_K_AC | CHSW_K_DC | CALBUS_BHF
    };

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

    struct ErrorMsg {
      int slot;
      int chan;
      std::string buff1;
      std::string buff2;
    };

    class PinInfoStatusData{
    public:
      std::vector<double> meas1D;
      std::vector<double> expect1D;
      int slot;
      int chNum;
      bool isPass;
      PinInfoStatusData() : slot(-1), chNum(-1), isPass(true) {}
      PinInfoStatusData(const PinInfoStatusData &from);
      PinInfoStatusData & operator=(const PinInfoStatusData&);
    };

    class AT1xDcvHwAccess {
    public:

      inline unsigned int encodeDAC(double dacValue, double dacLsb)
      {
        return (round(dacValue / dacLsb));
      }

      inline unsigned int convertDouble2Int(double fval, double rangeLsb) {
        return static_cast<unsigned int>(static_cast<int>(fval / rangeLsb + 0.5));
      }
      inline double convertInt2Double(int ival, double rangeLsb) {
        return (ival * rangeLsb);
      }
      inline double convertSignInt2Double(int hwVal, double lsb, unsigned int usedBits, unsigned int signedBit)
      {
        bool neg(false);
        if (hwVal & signedBit) {
          hwVal = ~hwVal + 1;
          neg = true;
        }
        double fVal((hwVal & usedBits) * lsb);
        if (neg)
          fVal = -fVal;
        return fVal;
      }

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
      bool connectDutRly(LTXC::Core::HWContext & hwc, int dutConn, AT1xSwitchState state);
      void displayDutRly(LTXC::Core::HWContext & hwc, std::string const & msg);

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
      bool connectSlmsRly(LTXC::Core::HWContext & hwc, AT1xSlmsType slmsType, AT1xSwitchState state);
      bool connectSlmsRly(LTXC::Core::Resource const & rsrc, AT1xSlmsType slmsType, AT1xSwitchState state);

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
        LTXC::Core::HWContext & hwc,
        int mechaRly,
        AT1xSwitchState state,
        std::vector <ErrorMsg> & errorMsgs,
        bool fixViolation = false);
      bool connectMechaRly(
        LTXC::Core::HWContext & hwc,
        int mechaRly,
        AT1xSwitchState state,
        bool fixViolation = false);
      void displayMechaRly(LTXC::Core::HWContext & hwc, std::string const & msg);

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
      bool connectPerBoardPhotoRly(LTXC::Core::Resource const & rsrc, int photoRly, AT1xSwitchState state);
      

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
      bool connectPhotoRly(LTXC::Core::HWContext & hwc, int photoRly, AT1xSwitchState  state);
      void displayPhotoRly(LTXC::Core::HWContext & hwc, std::string const & msg);

      void displayAllRly(LTXC::Core::HWContext & hwc, std::string const & msg);
      

      // This function disconnects all relays 
      // ARGS:
      // First Parameter
      //   pins
      //     specifies which pins to disConnect.
      // RETURN:
      //   true for success, false for failure.
      //   Error conditions are reported via UTL_ReportError.
      bool disconnectAll(LTXC::Core::HWContext & hwc);

      void saveConnectState(LTXC::Core::HWContext & hwc);
      void restoreConnectState(LTXC::Core::HWContext & hwc);

      void minimizeCrosstalkFromTdComparator(LTXC::Core::HWContext & hwc);

      // get the per-board first segment resource map from all AT1x resources
      void getPerBoardFirstSegRsrcMap(std::map<int, LTXC::Core::Resource> & perBoardFirstSegRsrcMap);

      // get the per-board resource map from all AT1x resources
      void getPerBoardRsrcMap(std::map<int, LTXC::Core::Resource> & perBoardRsrcMap);

      // wait for the BDMS_BUSY bit to be clear with timeout in usec
      void waitForHwBusy(Core::HWContext & hwc, std::string const & statusName, double timeout);

      // check and wait for ADC training to be done
      void waitForAdcTraining(Core::HWContext & hwc, double timeout);

      // force voltage with a vrange polarity
      void ForceV(LTXC::Core::HWContext & hwc, double vforce, double vrange);

      // set VIH, VIL and drive mode
      void SetVih(LTXC::Core::HWContext & hwc, double value);
      void SetVil(LTXC::Core::HWContext & hwc, double value);
      void SetDriveMode(LTXC::Core::HWContext & hwc, AT1x_DIGITAL_DRV_MODE drvMode);

      // set up, start, wait, and measure waveforms
      void MeasureWaveform(
        LTXC::Core::HWContext & hwc,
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

      virtual ~AT1xDcvHwAccess();
      static AT1xDcvHwAccess *getInstance();

    private:
      // Disallow copies, and allow only the getInstance member function to
      // create the singleton instance.
      AT1xDcvHwAccess()  {};
      AT1xDcvHwAccess(const AT1xDcvHwAccess&);
      AT1xDcvHwAccess & operator=(const AT1xDcvHwAccess&);

      double calculateRealResolution(double resolution);
      unsigned int calculateCaptureMemorySize(double waveformPeriod, double resolution);

      std::map < LTXC::Core::Resource, int > dutStateSave;
      std::map < LTXC::Core::Resource, int > calSwStateSave;
    };
  };
};

