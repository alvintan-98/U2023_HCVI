#pragma once
/**************************************************************************
 * (c) Copyright 2018-2019, Cohu, Inc.                                    *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module: PRISM_DiagUtil.h
//
// Purpose: Utility functions for use by PRISM diags.
//
// History:
//          10/05/2018 Sukhjot Bassi  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

//#include "testerbus/manager/TesterBusIf.h"           // for getThreadInfo()
#include "DCVDatalog.h"
#include "DcvTypedefs.h"
#include "ExprEnums.0"
#include "diagRegistryClass.hxx"
#include "StiUnits.h"
#include "stdarg.h"
#include "string"
#include "dev/PinSupport.h"         // for UTL::PinML
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"
#include "cosmlib/array/ArrayDefinitions.h"

// ---------------------------------------------------------------------------

class utl_IPinML;          // forward
namespace LTXC {
    namespace Core {
        class HWContext;  // forward
        class Resource;
    }
}
namespace UTL {
    class PinML;        // forward
    class FloatM1D;     // forward
    class UnsignedS;
    class UnsignedS1D;
    class IntS;
    class FloatS;
    class FloatM;
}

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

const int settleTime = 1000; // uSec
class PRISMDcvUtil {
public:
    // Enum values for connectCalBusToBackplane()
    // They contain the exact registers bit values (plus write enable mask).
    enum PRISMCalBusConnections {

        // CAL_BUS_DISCONNECT = all relays open
        CAL_BUS_DISCONNECT =
        (LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_HF_WE  ) |
        (LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_HS_WE  ) |
        (LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_LF_WE  ) |
        (LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_LS_WE  ),

        // CAL_BUS_CONNECT = all relays closed
        CAL_BUS_CONNECT =
        (LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_HF_WE  ) |
        (LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_HF )     |
        (LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_HS_WE  ) |
        (LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_HS )     |
        (LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_LF_WE  ) |
        (LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_LF )     |
        (LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_LS_WE  ) |
        (LTXC::PHX_PRISM::SEG0::CPIN::CALBUS_LS ),

        // GPIO_DISCONNECT = all GPIO relays open
        GPIO_DISCONNECT =
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO1_WE  ) |
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO2_WE  ) |
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO3_WE  ) |
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO4_WE  ) |
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO5_WE  ),

        // GPIO_TX = all GPIO bits in transmit mode
        GPIO_TX =
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO1_RX  ) |
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO2_RX  ) |
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO3_RX  ) |
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO4_RX  ) |
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO5_RX  ),

        //GPIO1_CONNECT = GPIO1 closed in transmit mode
        GPIO1_CONNECT =
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO1_WE  ) |
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO1_WDAT) |
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO1_RX  ),
        KHF_PHF_CONNECT = GPIO1_CONNECT,

        //GPIO2_CONNECT = GPIO2 closed in transmit mode
        GPIO2_CONNECT =
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO2_WE  ) |
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO2_WDAT) |
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO2_RX  ),
        KHF_PLF_CONNECT = GPIO2_CONNECT,

        //GPIO3_CONNECT = GPIO3 closed in transmit mode
        GPIO3_CONNECT =
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO3_WE  ) |
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO3_WDAT) |
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO3_RX  ),
        KLF_PLF_CONNECT = GPIO3_CONNECT,

        //GPIO4_CONNECT = GPIO4 closed in transmit mode
        GPIO4_CONNECT =
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO4_WE  ) |
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO4_WDAT) |
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO4_RX  ),
        KLF_PHF_CONNECT = GPIO4_CONNECT,

        //GPIO5_CONNECT = GPIO5 closed in transmit mode
        GPIO5_CONNECT =
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO5_WE  ) |
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO5_WDAT) |
        (LTXC::PHX_PRISM::SEG1::CPIN::GPIO_GPIO5_RX  ),
        KLF_GND_CONNECT = GPIO5_CONNECT,

    };

    // These functions put the cal bus in "safe state:"  CAL_REL hi and low
    // relays closed, and shorted to ground via GPIO3, 4, and 5.
    static void safeState(int slot);
    static void safeState(const utl_IPinML& iPins);

    // These convenience functions are for making specific cal bus manipuations.
    // One pair allows you to open/close the per-channel CAL_REL relays, and
    // another allows you to short cal HF to LF (ground) using the per-slot
    // GPIO relays.  The latter have overloads to specify the PRISM board(s)
    // via an intger slot number, or a utl_IPinML.
    static void shortHfToLf(int slot);
    static void shortHfToLf(const utl_IPinML& iPins);
    static void openHfToLf(int slot);
    static void openHfToLf(const utl_IPinML& iPins);
    static void closeCalRel(const utl_IPinML& iPins);
    static void openCalRel(const utl_IPinML& iPins);

    // This DLog() method provides PinML support for use with a pin list
    // (multiple pins).
    // Usage Notes:
    // -> This differs from the UnisonDlog::Dlog method because it uses
    //    getInstrRelativeId() to get the channel (resource) number.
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

    enum connectType {
        sePlus,
        seMinus,
        differential,
    };
    enum pinType {
        aPins,
        bPins,
    };
    static char const *connectNames[];  // Definition is in .cpp file
    enum connectPath {
        awgLoop,
        digLoop,
        fullLoop,
    };
    static char const *connectPathNames[];  // Definition is in .cpp file

    //Returns two separate PinMLs for Src and Dig pins from the input pin
    //list iPins.  Always returns the AP pin for each selected user
    //channel.
    static void getSrcDigPins(const utl_IPinML &iPins, UTL::PinML &srcPins, UTL::PinML &digPins);

    // Similar to the above, but it allows the caller to select
    // specifically SE+, SE-, or differential pins and allows caller to
    // select between A pins and B pins
    static void getSrcDigPins(const utl_IPinML &iPins, connectType conn, pinType pinType, UTL::PinML &srcPins, UTL::PinML &digPins);

    // This function connects the PRISM board cal bus to the backplane calbus.
    // Note: the "Guard" relay does nothing and should not be closed.
    // ARGS:
    //   pins
    //     specifies which PRISM board to connect to the cal bus.  The
    //     connection will be made for all boards (slots) represented in the
    //     pin list.  Multiple pins on the same board (slot) will be ignored.
    //   regAddr
    //     Specifies which CPI Reg to write to. Most commonly used are
    //     CALBUS and GPIO relays
    //   state
    //     The value to be written to the register.
    //     For convenience, the PRISMCalBusConnections enum, above,
    //     contains the most interesting combinations.
    //     The 4 GPIO supplemental cal bus relays correspond to the
    //     following GPIO addresses.
    //     KHF_PHF --> GPIO1
    //     KHF_PLF --> GPIO2
    //     KLF_PLF --> GPIO3
    //     KLF_PHF --> GPIO4
    //    RETURN:
    //      true for success, false for failure.
    //      Error conditions are reported via UTL_ReportError.
    static bool connectCalBusToBackplane(const utl_IPinML &iPins, unsigned int regAddr, unsigned int state);
    // Same as above but input is resource list instead of pinlist
    static bool connectCalBusToBackplane(LTXC::Core::Resource const &groupRsrc, unsigned int regAddr, unsigned int state);

    // Given a PRISM instrument slot, return the slot number of the associated
    // THCTL or VTREF board.
    static int getThctlSlot(int slot);

    // Open all relays and switches for the affected pins, including
    // shared resources such as cal bus relays.
    // NOTE:  The caller is responsible for waiting for queued settling
    // delays.
    // ARGS:
    //   iPins
    //     pins / channels to disconnect.
    static void disconnectAll(utl_IPinML const &iPins);

    // Wait for the busy bit in the CAL_REL register to go low (not busy).
    // This busy bit is for the PRISM cal relays, not the CPIq cal relays.
    static void checkCalRelBusy(utl_IPinML const &iPins);

    // Wait for all of the following bits in the STAT register to go low
    // (not busy):
    //   SRC_SPI_BUSY
    //   DUT_CON_BUSY
    //   DIG_CAL_DAC_BUSY
    //   SRC_CAL_DAC_BUSY
    // The function will return when all of the above bits show a not-busy
    // state.
    static void checkAllBusy(utl_IPinML const &iPins);

    // Computes the average (arithmetic mean) of all samples in the input array.
    // The current implementation only operates on SITE_1 of the FloatM1D.
    // ARGS:
    //   data
    //     A Unison SV containing a number of floating-point values, such
    //     as digitizer samples.
    //   numSamples
    //     How many samples to average, must be <= size of the data array.
    // RETURN:
    //     the average
    static double average(UTL::FloatM1D const & data, unsigned const numSamples);

    // Same as above, but takes FloatS1D array as input.
    static double average(UTL::FloatS1D const & data, unsigned const numSamples);

    // Same as above, but takes ArrayOfInt array as input.
    static int average(LTXC::Cosmos::ArrayOfInt & data, unsigned const numSamples);

    // Connect the SRC to DIG internal loopback path, in other words, the
    // four ADGM1004 MEMS switches shown on the PRISM block diagram.  The
    // major signal names involved are:
    //    MB_AWG_P, MB_AWG_Loop_P
    //    MB_AWG_N, MB_AWG_Loop_N
    //    MB_DIG_P, MB_DIG_Loop_P
    //    MB_DIG_N, MB_DIG_Loop_N
    // ARGS:
    //   iPins
    //     pins / channels to connect.  AWG and DIG pins are considered
    //     separate pins, and both most be specified to achieve a
    //     complete loopback connection.
    //   state
    //     true = connect, false = disconnect
    //   pnDiff
    //     tells whether to do a SE+, SE-, or differential connection.
    //   path
    //     connect just the AWG (source) relays, just the DIG relays, or
    //     both (full AWG to DIG loopback).
    static void connectLoopback(utl_IPinML const &iPins, bool state, connectType pnDiff, connectPath path);

    // This overload converts utl_PinSRec to utl_IPinML, then calls the above
    // overload of connectLoopback.
    // ARGS:
    //   srec
    //     A single pin/channel to connect.
    // See previous overload for additional comments.
    static void connectLoopback(utl_PinSRec const &srec, bool state, connectType pnDiff, connectPath path);

    // Similar to connectLoopback, but this utility function connects the
    // selected SRC or DIG path to the DUT pin.  In other words,
    // connectLoopback() handles the left side of the MEMS switches (referring
    // to the block diagram), and connectDutPath() handles the right side.
    //
    // ARGS:
    //   iPins
    //     pins / channels to connect.  AWG and DIG pins are considered
    //     separate pins, and both most be specified to achieve a
    //     complete loopback connection.
    //   useBpins
    //     If true, control the BP/BN pins, otherwise control the AP/AN pins.
    //     If you need to connect both A and B, you must make two separate
    //     function calls, and note that this is not a user-supported
    //     configuration.
    //     See the PRISM block diagram to get a better idea of how this works.
    //   state
    //     true = connect, false = disconnect
    //   pnDiff
    //     tells whether to do a SE+, SE-, or differential connection.
    //   path
    //     connect just the AWG (source) relays, just the DIG relays, or
    //     both (full AWG to DIG loopback).
    static void connectDutPath(utl_IPinML const &iPins, bool useBpins, bool state,
                                   connectType pnDiff, connectPath path);

    enum terminationType {
        HiZ,
        LoZ,
        termPlus,
        termMinus,
    };
    static char const *termNames[];

    // Provides low-level control of the DIG termination relays:  Vterm+,
    // Vterm-.  The TERM BAL relay is not controlled here, see connectDigVcm.
    // NOTE:  The caller is responsible for waiting for queued settling
    // delays.
    // ARGS:
    //   iPins
    //     pins / channels to control.  Only DIG pins are considered here.
    //   term
    //     selects which term relay(s) to close.
    static void setTermination(utl_IPinML const &iPins, terminationType term);

    // This overload converts utl_PinSRec to utl_IPinML, then calls the above
    // overload of setTermination.
    // ARGS:
    //   srec
    //     A single pin/channel to connect.
    // See previous overload for additional comments.
    static void setTermination(utl_PinSRec const &srec, terminationType term);
    // TODO:
    //static void setTermination(LTXC::Core::Resource rsrc, terminationType term);

    enum awgVcmType {
        awgVcmDisconnect,
        awgVcmConnectBoth,
        awgVcmDacOnly,
        awgVcmMBOnly,
    };
    static char const *awgVcmNames[];

    // Connects the AWG VCM DAC to the AWG amplifier.
    // NOTE:  The caller is responsible for waiting for queued settling
    // delays.
    // ARGS:
    //   iPins
    //     pins / channels to connect.  Only DIG pins are considered here.
    //   connect
    //     tells whether to do a closed or open connection.
    static void connectAwgVcm(utl_IPinML const &iPins, awgVcmType const connect);

    enum digVcmType {
        digVcmDisconnect,
        digVcmConnect,
        digVcmDacOnly,
        digVcmTermBalOnly,
    };
    static char const *digVcmNames[];

    // Connects the DIG VCM DAC to the DIG termination resistors, either
    // fully or partially.  Since there are 2 relays in the path from DIG
    // VCM DAC to the termination resistors, there are 4 possible relay
    // states, as shown in the above enum.
    // NOTE:  The caller is responsible for waiting for queued settling
    // delays.
    // ARGS:
    //   iPins
    //     pins / channels to connect.  Only AWG pins are considered here.
    //   connect
    //     tells whether to do a closed, open, or partial connection.
    static void connectDigVcm(utl_IPinML const &iPins, digVcmType const connect);
    // TODO:
    //static void connectDigVcm(LTXC::Core::Resource rsrc, digVcmType const connect);

    enum ddsRangeType {
        n20db = 0,             // approx 90% voltage attenuation
        n6db = 1,              // approx 50% voltage attenuation
        ddsBypass = 2,         // 1:1
        ddsDisconnect = 3,     // for diag / debug purposes only!
    };
    static char const *ddsRangeNames[];

    // Selects which attenuator path (range) to use for the DDS source.
    // Relays are controlled in pairs (see PRISM block diagram).
    // ARGS:
    //   iPins
    //     pins / channels to connect.  Only DIG pins are considered here.
    //   range
    //     tells whether to do a closed, open, or partial connection.
    static void setDdsRange(utl_IPinML const &iPins, ddsRangeType range);

    // Programs the dc differential offset voltage in the source.
    // This will allow voltages > 0.325V, which is a limiation of using
    // DSP.SetStaticDcOutput.
    // ARGS:
    //   iPins
    //     pins / channels to connect.  Only AWG pins are considered here.
    //   offset
    //     offset, in volts.
    static void setVoffset(utl_IPinML const &iPins, double const Voffset);

    enum digRangeType {
        gain1  = 0,
        gain2  = 1,
        gain5  = 2,     // for diag / debug purposes only!
        gain10 = 3,
    };
    static char const *digRangeNames[];

    // Selects which attenuator path (range) to use for the DDS source.
    // Selects the digitizer input stage gain / range.
    // Relays are controlled in pairs (see PRISM block diagram).
    // ARGS:
    //   iPins
    //     pins / channels to connect.  Only DIG pins are considered here.
    //   range
    //     valid gain values are 1, 2, or 5.
    static void setDigGain(utl_IPinML const &iPins, digRangeType range);

    // The following function sets the DDS frequency, amplitude, and
    // phase.
    // ARGS:
    //   iPins
    //     pins / channels to connect.  Only AWG pins are considered here.
    //   frequency tuning word
    //     frequency, in Hz
    //     A DC level can be achieved by setting frequency to zero.
    //   amplitude scale factor
    //     ASF is a value from 0.0 to 1.0.  Actual voltage depends on the
    //     currently selected attenuator, 2.0V (bypass), 1.0V (-6dB), or
    //     0.2V (-20dB).
    //   phase offset word
    //     phase offset of the AC waveform, in radians.  This can be used
    //     to control the phase relative to other PRISM channels, or to
    //     vary the polarity of a DC signal when FTW = 0.
    static void setDdsTone(LTXC::Core::Resource const &rsrc, double freq, double amplitude, double phase);

    // This is related to setDdsTone.  After executing the final tone,
    // stopDdsTone should be called to put the DDS (and FPGA) in an idle
    // state.
    static void stopDdsTone(LTXC::Core::Resource const &rsrc);

    enum  fbName {
        dutIoFb,
        loopbackFb,
        acCalFb,
    };

    // This method verifies the correct PRISM fingerboard is installed on
    // the correct slot
    // ARGS:
    //   iPins
    //     pins / channels to check
    //   fb
    //     fingerboard to check if installed
    static bool checkFingerBoard(utl_IPinML const & iPins, fbName fb);

    // Force zero volts for all DACs, etc. on the selected channels.  Also
    // forces the THCTL Vforce to 0V.  This is useful for ensuring no hot
    // switching of relays and MEMS switches.  Some of the behavior is
    // duplicated in disconnectAll, but forceZero does not open any
    // relays.
    // ARGS:
    //   iPins
    //     pins / channels to connect.
    static void forceZero(utl_IPinML const & iPins);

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
    //     xMin    - min value to display on x-axis
    //     xMax    - max value to display on x-axis
    //     yMin    - min value to display on y-axis
    //     yMax    - max value to display on y-axis
    static std::string composePlotCmd(UTL::FloatS2D xyArray,
        std::string outFileName, int style,
        double xMin, double xMax,
        double yMin, double yMax );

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
    static void xyPlot(const char * cmd, const char * fileName,
            const char * xLabel, const char * yLabel,
            const char * title,
            bool logX, bool logY);

    // Given an test name enum (e.g. checker, calibrate, verify), return a
    // string that describes the test (e.g. "chk", "cal", "vrf".  These
    // name strings are used when looking up parameters in the XML file(s).
    static std::string getTestNamePrefix( DCV::checkerMode mode );
    static std::string getTestNamePrefix( int mode ) {
        return(getTestNamePrefix(static_cast<DCV::checkerMode>(mode))); }

    // This function is used to ramp the specified DAC to the desired setting
    // in small increments, to avoid causing a power fault on the PRISM board.
    // This function guarantees that the exact integer DAC value specified
    // will be written to the DAC after ramping is finished.
    //
    // Args:
    //     rsrc    - specifies which channels / pins to write to
    //     regAddr - specifies which DAC to program.
    //     dacVal  - desired DAC value, as 2s-comp integer.
    static void setDacVal( LTXC::Core::Resource rsrc,
            unsigned const regAddr, short dacVal );

    // Calculates the harmonic locations with aliasing (folding)
    // Algorithm courtesy of Rich Liggiero
    // ARGS:
    //      Capture_Fs   - Sampling frequency
    //      Ftone        - Signal frequency
    //      Capture_N    - Number of digitizer samples
    //      NumMeasHarms - Number of Harmonics to capture
    // RETURN:
    //      An array with the locations of the harmonics, to be input to
    //      CalcDynamicParams
    static UTL::UnsignedS1D Calculate_Harmonic_Locations(UTL::FloatS Capture_Fs, UTL::FloatS Ftone,
            UTL::UnsignedS Capture_N, UTL::UnsignedS NumMeasHarms);

    // Calculates THD, SNR, SINAD, SFDR, ENOB, and Fundamnetal Amplitude with
    // aliasing (folding)
    // Algorithm courtesy of Rich Liggiero
    // ARGS:
    //      Capture_data   - Return of DSP.ReadWaveform()
    //      M              - Unused
    //      harmonic_locs  - Return of  CalculateHarmonicLocations()
    //      utp_averages   - UTP Averaging
    //      FRes           - Sample Rate / Number of Samples
    // RETURN:
    //      SNR_Val
    //      THD_Val
    //      SINAD_Val
    //      SFDR_Val
    //      ENOB_Val
    //      FundAmp_Val
    //      THD_VPeak
    static void CalcDynamicParams(UTL::FloatM1D Capture_data, UTL::IntS M,
            UTL::UnsignedS1D harmonic_locs, UTL::UnsignedS utp_averages, UTL::FloatS FRes,
            UTL::FloatM &SNR_Val, UTL::FloatM &THD_Val, UTL::FloatM &SINAD_Val,
            UTL::FloatM &SFDR_Val, UTL::FloatM &ENOB_Val, UTL::FloatM &FundAmp_Val,
            UTL::FloatM &THD_VPeak);

    // Connect THCTL Voltage source to cal bus, with local or remote sense as
    // specified.
    // ARGS:
    //    thcslot - 30 or 62, for crate 0 or 1, respectively.
    //    localSense - true for local sense, false for remote.  Remote sense
    //                 opens the THCTL ground, and expects KLF_GND to be
    //                 connected on PRISM.
    static void thctlVforceMode(int thcslot, bool localSense);

    // Connect the THCTL voltmeter to either HF / LF, or to HS/LS via the
    // resistor mux.
    // ARGS:
    //    thcslot - 30 or 62, for crate 0 or 1, respectively.
    //    viaHfLf - true:  Connect thru HF and LF (normal usage)
    //              false:  connect to HS and LS via res mux
    //    connect - true for connect, false for disconnect
    static void thctlConnectVmeter(int thcslot, bool viaHfLf, bool connect);

};

// ---------------------------------------------------------------------------

