#pragma once
/**************************************************************************
 * (c) Copyright 2021-2023, Cohu, Inc.                                    *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module: VI100_DiagUtil.h
//
// Purpose: Utility functions for use by VI100 diags.
//
// History:
//          04/20/2021 Wayne Wang  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "DCVDatalog.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"  // common methods for DCV and UT.
#include "dev/PinSupport.h"                   // for UTL::PinML
#include "DcvTypedefs.h"
#include "cosmlib/array/ArrayDefinitions.h"
#include "config/phx_vi100/VI100Globals.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"
// ---------------------------------------------------------------------------
#define DEBUG_DELAY 1

namespace DCV {
    enum checkerMode {
        // Values correspond to integers used in the XML files, for task parameter
        // DcvMode.
        checker = 1,
        calibrate = 2,
        verify = 3,
    };
}

// ---------------------------------------------------------------------------

class VI100_DcvUtil {
public:

    static constexpr double r1p25V = 1.25;
    static constexpr double r2p5V  = 2.5;
    static constexpr double r5V    = 5.0;
    static constexpr double r10V   = 10.0;
    static constexpr double r25V   = 25.0;
    static constexpr double r50V   = 50.0;
    static constexpr double r100V  = 100.0;
    
    static constexpr double r3V = 3.0;
    static constexpr double r3VUni = 3.0;
    static constexpr double r6V = 6.0;

    static constexpr double r500nA = 500e-9;
    static constexpr double r5uA   = 5e-6;
    static constexpr double r50uA  = 50e-6;
    static constexpr double r500uA = 500e-6;
    static constexpr double r5mA   = 5e-3;
    static constexpr double r50mA  = 50e-3;
    static constexpr double r500mA = 500e-3;
    
    static constexpr double rP5ohm   = 0.5;
    static constexpr double r1ohm    = 1;
    static constexpr double r10ohm   = 10;
    static constexpr double r100ohm  = 100;
    static constexpr double r1Kohm   = 1000;
    static constexpr double r10Kohm  = 10000;
    static constexpr double r100Kohm = 100000;
    static constexpr double r1Mohm   = 1000000;
    
    static constexpr double BW5k = 5000;
    static constexpr double BW10k = 10000;
    static constexpr double BW20k = 20000;
    static constexpr double BW40k = 40000;
    static constexpr double BW80k = 80000;
    static constexpr double BW160k = 160000;
    static constexpr double BW320k = 320000;
    static constexpr double BW640k = 640000;
    
    static constexpr int channelPerBank = 4;
    static constexpr int BankPerSegment = 4;
    static constexpr int RailNegLimit = -45;
    static constexpr int measDelay = 3000;
    
    static constexpr double railOverheadPos = 4.0;
    static constexpr double railOverheadNeg = -3.3;
    
    static constexpr double posRailLsb = 12.91628e-3;
    static constexpr double posRailOffset = -0.11030347;
    static constexpr double negRailLsb = -12.45117e-3;
    static constexpr double negRailOffset = -0.06818182;
    
    static constexpr double PA164_OFFSET_VALUE     = -111.054; 
    static constexpr double FORCE_DAC_OFFSET_VALUE =  403.378;
    static constexpr double VIC_OFFSET_VALUE       = -273.15;
    
    enum HvAuthzdOvrState {
        Bypass,
        OvrDrive0,
        OvrDrive1,
    };
    
    enum VI100SwitchState {
        DISCONNECT = 0,
        CONNECT = 1,
    };
    
    enum VI100SegmentIdx {
        Segment1,
        Segment2,
    };

    // CalBus to BackPlane
    enum VI100CalRly {
        HF                    = LTXC::PHX_VI100::SEG0::CPIN::CALBUS_HF,
        LF                    = LTXC::PHX_VI100::SEG0::CPIN::CALBUS_LF,
        HS                    = LTXC::PHX_VI100::SEG0::CPIN::CALBUS_HS,
        LS                    = LTXC::PHX_VI100::SEG0::CPIN::CALBUS_LS,
        GUARD                 = LTXC::PHX_VI100::SEG0::CPIN::CALBUS_G,
        CALBUS_ALL            = HF | LF | HS | LS,
        CALBUS_ALL_WITH_GUARD = HF | LF | HS | LS | GUARD,        
    };
    
    // Segment Connections
    enum VI100SwCalRly {
        SW_HS_LS = LTXC::PHX_VI100::SEG1::VIC::SW_CAL_HS_LS_CAL_L,
        SW_HF_LF = LTXC::PHX_VI100::SEG1::VIC::SW_CAL_HF_LF_CAL, 
        SW_CAL_ALL = SW_HS_LS | SW_HF_LF,
    };
    
    // 
    enum VI100KelvinSwitches {
        LS_GND = LTXC::PHX_VI100::SEG1::VIC::DBG_CHAN_SE_LS_GND_L,
        HS_LCL = LTXC::PHX_VI100::SEG1::VIC::DBG_CHAN_SE_HS_LCL,
        HS_LS  = LTXC::PHX_VI100::SEG1::VIC::DBG_CHAN_SE_HS_LS_L,
        KELVIN_RLY_ALL = LS_GND | HS_LCL | HS_LS,
    };

    // VI100 Channel Connections
    enum VI100IORly {
        HS_CLS  = LTXC::PHX_VI100::SEG1::VIC::IORLY_SE_HS_CLS_L,
        HF_CAL  = LTXC::PHX_VI100::SEG1::VIC::IORLY_SE_HF_CAL,
        HS_CAL  = LTXC::PHX_VI100::SEG1::VIC::IORLY_SE_HS_CAL_L,
        LS_CAL  = LTXC::PHX_VI100::SEG1::VIC::IORLY_SE_LS_CAL_L,
        B_HF    = LTXC::PHX_VI100::SEG1::VIC::IORLY_SE_B_HF,
        A_HF    = LTXC::PHX_VI100::SEG1::VIC::IORLY_SE_A_HF,
        B_HS    = LTXC::PHX_VI100::SEG1::VIC::IORLY_SE_B_HS_L,
        A_HS    = LTXC::PHX_VI100::SEG1::VIC::IORLY_SE_A_HS_L,
        A_LS    = LTXC::PHX_VI100::SEG1::VIC::IORLY_SE_A_LS_L,        
        IO_RLY_ALL = HS_CLS | HF_CAL | HS_CAL | LS_CAL | B_HF | A_HF | B_HS | A_HS | A_LS,
    };        

    // Cal Resistor Set
    enum VI100CalRloadSet {
        HF_CAL_RLOAD      = 0,
        HS_CAL_RLOAD      = 1,
        HS_LS_MUX         = 2,
        CAL_RLOAD_ALL_SET = 3,
    };

    // Returns an equivalent PinML and IPinML for VI A pins from the input pin list iPins.
    static void getAPins(const utl_IPinML &iPins, UTL::PinML &viAPins, utl_IPinML &viAiPins);
    // This function Returns an equivalent PinML and IPinML for VI A pins of segment from the input pin list iPins.
    // ARGS:
    //   chan  : channel ID. Use 'chan' to calculate segment index
    //   RETURN: Void.
    static void GetAPinsSegment(const utl_IPinML &iPins, UTL::PinML &viAPins, utl_IPinML &viAiPins, int chan);
    // Get the first pin per segment
    static void getOnePinPerSegment(const utl_IPinML &iPins, UTL::PinML &viAPins, utl_IPinML &viAiPins);
    //
    static void GetOneSpecificPinPerSegment(const utl_IPinML &iPins, UTL::PinML &viAPins, utl_IPinML &viAiPins, int viChan);
    // Get the second pin per segment
    static void GetOneEvenPinPerSegment(const utl_IPinML &iPins, UTL::PinML &viAPins, utl_IPinML &viAiPins);

    // Returns an equivalent PinML and IPinML for "Even Channel" VI A pins from the input pin list iPins.
    static void GetEvenAPins(const utl_IPinML &iPins, UTL::PinML &viAPins, utl_IPinML &viAiPins);
    // Returns an equivalent PinML and IPinML for "Odd Channel" VI A pins from the input pin list iPins.
    static void GetOddAPins(const utl_IPinML &iPins, UTL::PinML &viAPins, utl_IPinML &viAiPins);
    // Returns an equivalent PinML and IPinML for "Odd Channel" and "Even Channel" VI A pins from the input pin list iPins.
    static void GetPairPins(const utl_IPinML &iPins, UTL::PinML &viOddPins, UTL::PinML &viEvenPins, utl_IPinML &viOddiPins, utl_IPinML &viEveniPins);
    // Returns an equivalent PinML and IPinML for every four VI A pins from the input pin list iPins according with input sequence.
    static void GetEveryFourAPins(const utl_IPinML &iPins, UTL::PinML &viAPins, utl_IPinML &viAiPins);
    // Get the first pin per eight channel
    static void GetEveryEightAPins(const utl_IPinML &iPins, UTL::PinML &viAPins, utl_IPinML &viAiPins);
   
    // Returns an equivalent PinML and IPinML for one VI pin from the input pin list iPins according with per slot.
    static void GetOnePinPerSlot(const utl_IPinML &iPins, UTL::PinML &viAPins, utl_IPinML &viAiPins, int viChan);
    
    //
    static void GetDiffRefPins(const utl_IPinML &iPins, UTL::PinML &viDiffPins, UTL::PinML &viRefPins, utl_IPinML &viDiffiPins, utl_IPinML &viRefiPins);
    
    static void GetOddToEvenDiffRefPins(const utl_IPinML &iPins, UTL::PinML &viDiffPins, UTL::PinML &viRefPins, utl_IPinML &viDiffiPins, utl_IPinML &viRefiPins);
    
    static void GetEvenToOddDiffRefPins(const utl_IPinML &iPins, UTL::PinML &viDiffPins, UTL::PinML &viRefPins, utl_IPinML &viDiffiPins, utl_IPinML &viRefiPins);
    
    static void GetNewOddToEvenDiffRefPins(const utl_IPinML &iPins, UTL::PinML &viDiffPins, UTL::PinML &viRefPins, utl_IPinML &viDiffiPins, utl_IPinML &viRefiPins);
    
    static void GetNewEvenToOddDiffRefPins(const utl_IPinML &iPins, UTL::PinML &viDiffPins, UTL::PinML &viRefPins, utl_IPinML &viDiffiPins, utl_IPinML &viRefiPins);
    
    static void GetOnePinPerBank(const utl_IPinML &iPins, UTL::PinML &viAPins, utl_IPinML &viAiPins);

    static void GetAPinsOfAllBanks(const utl_IPinML &iPins, UTL::PinML &msrPins, utl_IPinML &msrIPins);
    
    // This DLog() method provides PinML support for use with a pin list
    // (multiple pins).
    // Usage Notes:
    // -> This differs from the UnisonDlog::Dlog method because it uses
    //    one-based channel numbering.
    // -> The size of the SV 'value' array should match the size of the PinML,
    //    but DLog() will datalog gracefully if they do not match.  It is not
    //    treated as an error condition.
    // -> Auto-increment of testID will increment once, not once per pin.
    // -> IntS1D and UnsignedS1D are also allowed for 'value', and will be
    //    datalogged as either integer or double, according to the DLOG_UNIT_ENUM.
    // -> This is intended for use only with driver functions that return
    //    Unison structured variable results as data arrays.  When using this
    //    version of DLog, be sure that you do not alter the test setups as you
    //    iterate from one pin to the next.  You must not defeat the purpose of
    //    DCV breakpoints.  This is the responsibility of the diag developer,
    //    not the datalogger.
    // For further comments, see GenericDlog::DLog().

    static bool DLog(
                     int                   testINumber,
                     const utl_IPinML      &pins,
                     UTL::FloatS1D         value,
                     double                expected,
                     double                loLimit,
                     double                hiLimit,
                     DCV::DLOG_SCALE_ENUM  displayScaling,
                     DCV::DLOG_UNIT_ENUM   baseUnit,
                     const char*           comment,
                     int                   numDigits = DCV::DlogDefaultPrecision,
                     DCV::STDF_RATIO_ENUM  stdfRatio = DCV::STDF_RATIO_LINEAR
                     );
    static bool isSim();
    static void EnableHvAuthorized(const utl_IPinML& iPins, HvAuthzdOvrState state, double HVSupplyDelay= 100e-3);

    static VI100_CommonUtil::VI100SwitchState TranslateSwitchState(VI100SwitchState state)
    {
        // VI100_CommonUtil::VI100SwitchState must match VI100_DcvUtil::VI100SwitchState
        // /vobs/idrivers/support_lib/vi100/config/vi100CommonUtil.h 
        return static_cast< VI100_CommonUtil::VI100SwitchState>(state);
    }

    static VI100_CommonUtil::VI100CalRloadSet TranslateCalRloadSet(VI100CalRloadSet rlySet)
    {
        // VI100_CommonUtil::VI100CalRloadSet must match VI100_DcvUtil::VI100CalRloadSet
        // /vobs/idrivers/support_lib/vi100/config/vi100CommonUtil.h 
        return static_cast<VI100_CommonUtil::VI100CalRloadSet>(rlySet);
    }

    // This function connects the VI100 channel to Kelvin.
    // ARGS:
    //   pins
    //     specifies which VI100 channel to connect to the Kelvin.  The
    //     connection will be made for all channels represented in the
    //     pin list.  
    //   kelvinSwitch
    //     Relays to be closed/open. Use the VI100KelvinSwitches enum. Multiple
    //     selections can be OR'd together and passed in.
    //   state
    //      Connect or Disconnect. Use the VI100SwitchState enum.   
    //    RETURN:
    //      Void.    
    static void ConnectKelvinSwitches(utl_IPinML const &iPins, int kelvinSwitch, VI100SwitchState state)
    {
        // Moved to /vobs/idrivers/support_lib/vi100/config/vi100CommonUtil.h for use with VI100 UT.
        VI100_CommonUtil::ConnectKelvinSwitches(iPins, kelvinSwitch, TranslateSwitchState(state));
    }
    
    // This function connects the VI100 channel to DutIO.
    // ARGS:
    //   pins
    //     specifies which VI100 channel to connect to DutIO.  The
    //     connection will be made for all channel  represented in 
    //     the pin list.  
    //   chSwitch
    //     Relays to be closed/open. Use the VI100IORly enum. Multiple
    //     selections can be OR'd together and passed in.
    //   state
    //      Connect or Disconnect. Use the VI100SwitchState enum.   
    //    RETURN:
    //      Void. 
    static void ConnectChannelSwitches(utl_IPinML const &iPins, int chSwitch, VI100SwitchState state)
    {
        // Moved to /vobs/idrivers/support_lib/vi100/config/vi100CommonUtil.h for use with VI100 UT.
        VI100_CommonUtil::ConnectChannelSwitches(iPins, chSwitch, TranslateSwitchState(state));
    }
    
    // This function connects the VI100 segment to the board cal bus.
    // ARGS:
    //   pins
    //     specifies which VI100 segment to connect to the cal bus.  The
    //     connection will be made for all segment represented in the
    //     pin list.  Multiple pins on the same board (slot) will be ignored.
    //   segSwitch
    //     Relays to be closed/open. Use the VI100SwCalRly enum. Multiple
    //     selections can be OR'd together and passed in.
    //   state
    //      Connect or Disconnect. Use the VI100SwitchState enum.   
    //    RETURN:
    //      Void.
    static void ConnectSegmentCalSwitches(utl_IPinML const &iPins, int segSwitch, VI100SwitchState state)
    {
        // Moved to /vobs/idrivers/support_lib/vi100/config/vi100CommonUtil.h for use with VI100 UT.
        VI100_CommonUtil::ConnectSegmentCalSwitches(iPins, segSwitch, TranslateSwitchState(state));
    }
    
    // This function connects the VI100 board cal bus to the backplane calbus.
    // ARGS:
    //   pins
    //     specifies which VI100 board to connect to the cal bus.  The
    //     connection will be made for all boards (slots) represented in the
    //     pin list.  Multiple pins on the same board (slot) will be ignored.
    //   calbusRly
    //     Relays to be closed/open. Use the VI100CalRly enum. Multiple
    //     selections can be OR'd together and passed in.
    //   state
    //      Connect or Disconnect. Use the VI100SwitchState enum.   
    //    RETURN:
    //      Void. Error conditions are reported via UTL_ReportError.
    static void ConnectCalBusToBackplane(utl_IPinML const &iPins, int calbusRly, VI100SwitchState state)
    {
        // Moved to /vobs/idrivers/support_lib/vi100/config/vi100CommonUtil.h for use with VI100 UT.
        VI100_CommonUtil::ConnectCalBusToBackplane(iPins, calbusRly, TranslateSwitchState(state));
    }
    
    // This function connects the VI100 channel to the calResistor.
    // ARGS:
    //   pins
    //     specifies which cal resistor connect to the VI100 channel.  The
    //     connection will be made for all channels represented in the
    //     pin list. The resistor only connect to one channel at one time.
    //   resistor
    //     Relays to be closed/open. Use the actual resistor value to select 
    //     resistor and choose only one resistor at a time.
    //   state
    //      Connect or Disconnect. Use the VI100SwitchState enum.   
    //    RETURN:
    //      Void.
    static void ConnectVI100CalResistor(utl_IPinML const &iPins, double resistor, VI100SwitchState state)
    {
        // Moved to /vobs/idrivers/support_lib/vi100/config/vi100CommonUtil.h for use with VI100 UT.
        VI100_CommonUtil::ConnectVI100CalResistor(iPins, resistor, TranslateSwitchState(state));
    }

    // Write plot data array to a text file, in preparation for executing gnuplot.
    // Args:
    //     xyArray[cols][chans] - col 0 is X axis data, cols 1 - N are Y data.
    //              InArray[0][...] are the x-axis points.
    //              InArray[1][...] are the y-axis points for channel 1
    //              InArray[2][...] are the y-axis points for channel 2
    //              etc.
    //     Headers - labels for each series in the plot, which will appear in the 
    //               legend.  Headers[0] is for X data (not in legend)
    //     outFileName - Linux file where text data will be stored (suggest
    //                   absolute path with /tmp prefix).
    //     delimiter - delimiter between data columns in text file (suggest "\t")
    static void WriteSVArray(UTL::FloatS2D xyArray, UTL::StringS1D headers,
        std::string outFileName, UTL::StringS delimiter);
        
    // Compose a gnuplot command string , in preparation for calling gnuplot.
    // Args:
    //     xyArray - as described in WriteSVArray
    //     style   - whether to use lines, points, or a hybrid plot style
    //     outFileName - Linux file where text data will be stored 
    //     useY2Axis - two individually scaled y-axis (default to false)
    //     numOfY2Axis - num of Y2-Axis data (default to 1, must be the
    //     last n data points)
    static std::string composePlotCmd(UTL::FloatS2D xyArray,
        std::string outFileName, int style,
        UTL::StringS1D headers, bool useY2Axis=false,
        int numOfY2Axis=1);
                        
    // A convenience function that will plot data in a new window (and a
    // separate process) using GNUplot.  Pre-requisites:  must call
    // WriteSVArray or equivalent, and composePlotCmd or equivalent.
    // Args:
    //     cmd      - plot command string (see composePlotCmd)
    //     fileName - text file where plot data are stored.
    //     xLabel   - label (sub-title) for x-axis
    //     yLabel   - label (sub-title) for y-axis
    //     title    - chart title, appears at top
    //     logX     - if true, use logarthmic scaling on x-axis
    //     logY     - if true, use logarthmic scaling on y-axis
    //     xMin    - min value to display on x-axis
    //     xMax    - max value to display on x-axis
    //     y1Min    - min value to display on y1-axis
    //     y1Max    - max value to display on y1-axis
    //     y2Label  - if not empty string, use 2 y-axis
    //     nopersist  - if true, plot will only show for a split
    //                sec(useful for saving data, without multiple plots needing to
    //                be closed)
    //     y2Min    - min value to display on y2-axis
    //     y2Max    - max value to display on y2-axis
    //     autoscaleX
    static void xyPlot(const char * cmd, const char * fileName,
        const char * xLabel, const char * yLabel,
        const char * title,
        bool logX, bool logY,
        double xMin, double xMax,
        double y1Min, double y1Max,
        const char * y2Label="",
        bool nopersist=false,
        double y2Min=0, 
        double y2Max=0,
        bool autoScaleX=false,
        bool autoscaleY1=false,
        bool autoscaleY2=false,
        bool logY2=false);
        
    // Argument 'VI100CalRloadSet selSet' for single relay control.
    static void ConnectVI100CalResistor(utl_IPinML const &iPins, double resistor, VI100SwitchState state, VI100CalRloadSet rlySet)
    {
        // Moved to /vobs/idrivers/support_lib/vi100/config/vi100CommonUtil.h for use with VI100 UT.
        VI100_CommonUtil::ConnectVI100CalResistor(iPins, resistor, TranslateSwitchState(state), TranslateCalRloadSet(rlySet));
    }

    // For InterconnectionTest, open all resistors switches, segment switches, and channel switches before running any of the tests
    static bool DisconnectAllTestSwitches(const utl_IPinML& iPins, int thctlSlotNum);

    // Recover the all test switches to reset state.
    static void ResetAllSwitches(const utl_IPinML& iPins);

    // This function detect that whether the slot is installed with the finger board(LTXC_FB_VI100)
    // ARGS:
    //    RETURN:
    static bool CheckFingerBoard(utl_IPinML const & iPins);

    // Verify that the Voltage has reached 0V to assure no hot-switching
    static bool IsZeroVolts(UTL::PinML &pins);
    static bool IsZeroVolts(const utl_IPinML& iPins);

    // The instrument should be put in this mode to protect against
    // hot-switching / glitches. It will also call IsZeroVolts()
    // FV = 0, IClamps=5mA
    static bool SafeMode(UTL::PinML& pins, bool openSwitches=false);
    static bool SafeMode(const utl_IPinML& iPins, bool openSwitches=false);

    // Bring the rails to the SW rset by staggering each bank
    static bool ResetRails(const utl_IPinML& iPins);

    // Used to save capture data to .csv/.txt files
    static void DumpCapture(const UTL::FloatS1D &dataS1D, const char* fileName);
    static void DumpCapture(UTL::FloatS2D &dataS2D, const char* fileName);
    
    static bool MeterCheck(utl_IPinML &iPins, double meterType, double &calFileMeterType);

    // Calculates risetime, slewRate, overshoot percentage, settletime based
    // on time-domain data
    // Inputs: 
    //  FloatM1D inputData: TimeDomain Data
    //  double startV: Starting Voltage
    //  double stopV: Ending Voltage
    //  double settlePct: Percent to calculate the settle to
    //  double interSampleDelay: Inter-Sample delay of the capture data
    //  int verbose: Prints debug info if verbose > 1
    // Outputs:
    //  double &riseTime:
    //  double &slewRate
    //  double &overshootPct
    //  double &settleTime: Settle time in secs
    //  int &secondOrder: returns true if the algo detects the waveform is
    //                    second-order or returns false if first-order. Solely dependent on the
    //                    overshoot pct (>=5% is second order, else forst order)
    static void ProcessData(UTL::FloatM1D inputData, double &riseTime, double startV,double stopV, double &slewRate, double &overshootPct, 
        double &settleTime, double settlePct, int &secondOrder, double interSampleDelay, int verbose);

    static void GetFwHotSwitchEventsCount(utl_IPinML &iPins, std::string test);

    // Returns an equivalent PinML and IPinML for VI A  and safe pins from the input pin list iPins. The Safe pin means the voltage has reached 0V.
    static void getSafeAPins(const utl_IPinML &iPins, UTL::PinML &viSafeAPins, utl_IPinML &viSafeAiPins, bool skipSafetyCheck);

    static double MVRanges[];
    static double FVRanges[];
    static double MIRanges[];
    static double FIRanges[];
    static double MVDRanges[];
    static double CALResistor[];
    static double BWRanges[];
};

// ---------------------------------------------------------------------------
