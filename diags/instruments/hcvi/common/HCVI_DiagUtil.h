#pragma once
/**************************************************************************
 * (c) Copyright 2025-2025, Cohu, Inc.                                    *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_DiagUtil.h
//
// Purpose: Common utility functions for use by HCVI diags.
//
//////////////////////////////////////////////////////////////////////////

#include "cosmlib/array/ArrayDefinitions.h"
#include "config/phx_hcvi/HCVIGlobals.h"
#include "dev/PinSupport.h"  
#include "DcvTypedefs.h"
#include "DCVDatalog.h"
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"
// ---------------------------------------------------------------------------
#define DEBUG_DELAY 1
#define USE_FPVI_POWERBOX 1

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

class HCVI_DcvUtil {
public:

    static constexpr double r0p1V  = 0.1;
    static constexpr double r1V    = 1.0;
    static constexpr double r2p5V  = 2.5;
    static constexpr double r5V    = 5.0;
    static constexpr double r10V   = 10.0;
    static constexpr double r25V   = 25.0;
    static constexpr double r60V   = 60.0;
    
    static constexpr double r5uA   = 5e-6;
    static constexpr double r50uA  = 50e-6;
    static constexpr double r500uA = 500e-6;
    static constexpr double r5mA   = 5e-3;
    static constexpr double r50mA  = 50e-3;
    static constexpr double r500mA = 500e-3;
    static constexpr double r5A    = 5;
    static constexpr double r30A   = 30;
    
    static constexpr double r16p7mohm   = 0.0167;
    static constexpr double r0p1ohm     = 0.1;
    static constexpr double r1ohm       = 1;
    static constexpr double r10ohm      = 10;
    static constexpr double r100ohm     = 100;
    static constexpr double r1Kohm      = 1000;
    static constexpr double r10Kohm     = 10000;
    static constexpr double r100Kohm    = 100000;
    
    static constexpr double BW5k = 5000;
    static constexpr double BW10k = 10000;
    static constexpr double BW20k = 20000;
    static constexpr double BW40k = 40000;
    static constexpr double BW80k = 80000;
    static constexpr double BW160k = 160000;
    static constexpr double BW320k = 320000;
    static constexpr double BW640k = 640000;
    
    static constexpr int measDelay = 3000; // uS

    static constexpr double railOverhead = 9.0;
    static constexpr double normalizationFactor = 76.2939 / 96.9349;
    static constexpr double railConvertFactor = normalizationFactor / LTXC::PHX_HCVI::SEG1::HCVI::DIG_MV_DATA_DATA_LSB_arr[2]; // 2.5V range, Convert back to DIG_MV_DATA and then multiply by the normalization factor.
    
    // hard-coded gains and offsets applied by the driver for the clamps (i.e. Twiddle)
    static constexpr double iClampGain = 1.0225;
    static constexpr double r5uAClampOffset   = 61.3e-9;
    static constexpr double r50uAClampOffset  = 613.0e-9;
    static constexpr double r500uAClampOffset = 6.1e-6;
    static constexpr double r5mAClampOffset   = 61.3e-6;
    static constexpr double r50mAClampOffset  = 613.0e-6;
    static constexpr double r500mAClampOffset = 6.1e-3;
    static constexpr double r5AClampOffset    = 61.3e-3;
    static constexpr double r30AClampOffset   = 613.0e-3;
    static constexpr double vClampGain = 1.015;
    static constexpr double vClampOffset = 0.456;

    /**
     * @brief Get VI A pins from input pin list
     * @param iPins Input pin list to filter
     * @param viAPins Output PinML containing VI A pins
     * @param viAiPins Output utl_IPinML containing VI A pins
     * @note This function is useful for scenarios where you need to select VI A pins from a larger set of pins,
     *       such as when you want to perform measurements or operations on specific VI A pins (i.e. filter out B pins).
     */
    static void getAPins(const utl_IPinML &iPins, UTL::PinML &viAPins, utl_IPinML &viAiPins);
    // Returns an equivalent PinML and IPinML for one VI pin from the input pin list iPins according with per slot.
    /**
     * @brief Get one pin per slot from input pin list
     * @param iPins Input pin list to filter
     * @param viAPins Output PinML containing one pin per slot
     * @param viAiPins Output utl_IPinML containing one pin per slot
     * @param viChan Optional channel number to filter pins (default is -1, which means no filtering)
     * @note This function is useful for scenarios where you need to select one pin from each slot,
     *       such as when you want to perform measurements or operations on a single pin from each slot.
     *       If the input pin list contains multiple pins from the same slot, this function will select only one pin from each slot.
     *       If the `viChan` parameter is specified, it will filter the pins based on the channel number.
     */
    static void getOnePinPerSlot(const utl_IPinML &iPins, UTL::PinML &viAPins, utl_IPinML &viAiPins, int viChan = -1);
    /**
     * @brief Get odd/even pins from input pin list
     * @param iPins Input pin list to filter
     * @param viOddPins Output PinML containing odd pins (1, 3, ...)
     * @param viEvenPins Output PinML containing even pins (2, 4, ...)
     * @param viOddiPins Output utl_IPinML containing odd pins
     * @param viEveniPins Output utl_IPinML containing even pins
     * @note Odd pins are those with odd channel numbers (1, 3, 5, ...), and even pins are those with even channel numbers (2, 4, 6, ...).
     *       This function does not check for pairs; it simply separates odd and even pins based on their channel numbers.
     *       If a pin is missing (e.g., pin 1 is missing), it will not affect the other pins.
     *       This function is useful for scenarios where you need to process odd and even pins separately, such as in differential measurements
     *       or when dealing with specific pin configurations.
     *       The output lists will contain all odd and even pins found in the input list,
     *       regardless of whether they have valid pairs or not.
     *       If you need to ensure that only pairs of odd/even pins are included,
     *       consider using the `getMatchedPairPins` function instead.
     */
    static void getPairPins(const utl_IPinML &iPins, UTL::PinML &viOddPins, UTL::PinML &viEvenPins, utl_IPinML &viOddiPins, utl_IPinML &viEveniPins);
    /**
     * @brief Get matched pairs of odd/even pins from input pin list
     * @param iPins Input pin list to filter
     * @param oddPinML Output PinML containing odd pins (1, 3.)
     * @param evenPinML Output PinML containing even pins (2, 4)
     * @param oddIPinML Output utl_IPinML containing odd pins
     * @param evenIPinML Output utl_IPinML containing even pins
     * @note Only includes pins that have valid pairs. If pin 1 is missing, pin 2 is excluded.
     */
    static void getMatchedPairPins(const utl_IPinML& iPins, UTL::PinML& oddPinML, UTL::PinML& evenPinML, utl_IPinML& oddIPinML, utl_IPinML& evenIPinML);
    /**
     * @brief Configure and optionally arm gate trigger measurement for specified pins
     * @param iPins Input pin list for gate trigger measurement
     * @param measType Measurement type (e.g., VI_MEASURE_I, VI_MEASURE_V, VI_MEASURE_V_I)
     * @param gateTime Gate time duration in seconds (converted to 33MHz clock cycles internally)
     * @param samples Number of samples to collect during measurement
     * @param delayTime Delay time before measurement starts in seconds (default is 500ns, minimum 500ns)
     * @param doMeasure If true, arm and perform the measurement; if false, only configure without arming
     * @note This function configures the HCVI hardware for gate trigger measurements by:
     *       - Setting up FIFO reset and measurement mode
     *       - Converting gate time to 33MHz clock cycles for hardware timing
     *       - Configuring trigger source and measurement type based on the pin's board channel and measType
     *       - Setting measurement delay with 10ns resolution (minimum 500ns)
     *       - Optionally arming the measurement system for sample collection if doMeasure is true
     *       The function uses the pin from the input list to determine the trigger source.
     *       Gate time is internally converted using 33MHz clock frequency for precise timing control.
     *       Delay time has 10ns resolution and is automatically adjusted for hardware requirements.
     */
    static void measureGateTrigger(const utl_IPinML &iPins, UTL::VI_MEASURE_TYPE measType, double &gateTime, int samples, double delayTime = 500e-9, bool doMeasure = true);
    /**
     * @brief Measure the rail voltage for the specified pins
     * @param iPins Input pin list for rail voltage measurement
     * @param samples Number of samples to collect during measurement
     * @return Measured rail voltage value (in volts)
     * @note This function performs a measurement of the rail voltage for the given pins.
     */
    static double measureRail(const utl_IPinML &iPins, const int samples);
    /**
     * @brief Read alarm status for the specified pins
     * @param iPins Input pin list for alarm status reading
     * @return Alarm status as UTL::IntM1D
     * @note This function reads the alarm status for the given pins and returns the result as an integer array.
     */
    static UTL::IntM1D readAlarms(const utl_IPinML &iPins);
    /**
     * @brief Get adjusted maximum voltage clamp value with gain and offset corrections
     * @param vClamp Input maximum voltage clamp value to be adjusted
     * @return Adjusted maximum voltage clamp value
     * @note This function applies gain and offset corrections to the maximum voltage clamp value using vClampGain and vClampOffset.
     */
    static double getAdjustedClampVmax(double vClamp);
    /**
     * @brief Get adjusted minimum voltage clamp value with gain and offset corrections
     * @param vClamp Input minimum voltage clamp value to be adjusted
     * @return Adjusted minimum voltage clamp value
     * @note This function applies gain and offset corrections to the minimum voltage clamp value using vClampGain and vClampOffset.
     */
    static double getAdjustedClampVmin(double vClamp);
    /**
     * @brief Get adjusted maximum current clamp value with gain and offset corrections
     * @param iClamp Input maximum current clamp value to be adjusted
     * @param iRange Current range for determining the appropriate offset
     * @return Adjusted maximum current clamp value
     * @note This function applies gain and offset corrections to the maximum current clamp value using iClampGain and range-specific offset.
     */
    static double getAdjustedClampImax(double iClamp, double iRange);
    /**
     * @brief Get adjusted minimum current clamp value with gain and offset corrections
     * @param iClamp Input minimum current clamp value to be adjusted
     * @param iRange Current range for determining the appropriate offset
     * @return Adjusted minimum current clamp value
     * @note This function applies gain and offset corrections to the minimum current clamp value using iClampGain and range-specific offset.
     */
    static double getAdjustedClampImin(double iClamp, double iRange);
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
    /*
        * @brief Datalog a value for multiple pins with scaling and limits
        * @param testINumber Test ID number
        * @param pins Input pin list to datalog
        * @param value Value to be datalogged, can be FloatS1D, IntS1D, or UnsignedS1D
        * @param expected Expected value for comparison
        * @param loLimit Lower limit for the value
        * @param hiLimit Upper limit for the value
        * @param displayScaling Display scaling type (e.g., linear, logarithmic)
        * @param baseUnit Base unit for the value (e.g., volts, amps)
        * @param comment Comment to be included in the datalog entry
        * @param numDigits Number of digits to display (default is DCV::DlogDefaultPrecision)
        * @param stdfRatio Standard ratio for STDF (default is DCV::STDF_RATIO_LINEAR)
        * @return true if successful, false otherwise
    */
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
    
    /*
        * @brief Check if the current environment is a simulation
        * @return true if in simulation mode, false otherwise
        * @note This function checks the environment to determine if it is running in simulation mode.
        *       It is useful for scenarios where certain operations or configurations should only be applied in simulation
        *       environments, such as when running tests or diagnostics that require specific handling for simulated hardware.
        *       This function can be used to conditionally execute code based on the environment, allowing
        *       for different behaviors in simulation versus real hardware.
        *       It is typically used in diagnostic or testing scenarios where the behavior of the system may
        *       differ between simulation and actual hardware.
    */
    static bool isSim();

    /* 
        * @brief Dump capture data to a file
        * @param dataS1D Single-dimensional float data to be dumped
        * @param fileName Name of the file to which the data will be dumped
        * @note This function is used to save single-dimensional float data to a file in a human-readable format.
        *       It is useful for debugging or analysis purposes, allowing users to inspect the captured data.
        *       The output file will contain the data in a structured format, making it easy to read and analyze.
    */
    static void dumpCapture(const UTL::FloatS1D &dataS1D, const char* fileName);
    /* 
        * @brief Dump capture data to a file
        * @param dataS2D Two-dimensional float data to be dumped
        * @param fileName Name of the file to which the data will be dumped
        * @note This function is used to save two-dimensional float data to a file in a human-readable format.
        *       It is useful for debugging or analysis purposes, allowing users to inspect the captured data.
        *       The output file will contain the data in a structured format, making it easy to read and analyze.
        *       The data will be formatted as a matrix, with each row representing a set of measurements or values.
        *       This is particularly useful for scenarios where you need to analyze multiple sets of measurements
        *       or compare different data sets in a structured manner.
    */
    static void dumpCapture(UTL::FloatS2D &dataS2D, const char* fileName);

    /*
        * @brief Connect internal loopback pins
        * @param iPinsA First set of pins to connect
        * @param iPinsB Second set of pins to connect
        * @note This function is used to establish a connection between two sets of internal loopback pins.
        *       It is typically used in diagnostic or testing scenarios where you need to create a loopback
        *       connection for signal integrity testing or other purposes.
        *       The function will ensure that the specified pins are connected internally, allowing for
        *       signal routing between the two sets of pins.
    */
    static void connectInternalLoopback(const utl_IPinML &iPinsA, const utl_IPinML &iPinsB);
    /*
        * @brief Disconnect internal loopback pins
        * @param iPinsA First set of pins to disconnect
        * @param iPinsB Second set of pins to disconnect
        * @note This function is used to remove the connection between two sets of internal loopback pins.
        *       It is typically used in diagnostic or testing scenarios where you need to break a loopback
        *       connection that was previously established for signal integrity testing or other purposes.
        *       The function will ensure that the specified pins are disconnected internally, allowing for
        *       normal operation without the loopback connection.
    */
    static void disconnectInternalLoopback(const utl_IPinML &iPinsA, const utl_IPinML &iPinsB);

    /*
        * @brief Trace marker for logging inside of SimTraces
        * @param traceMarker String containing the trace marker to be logged
        * @note This function is used to log a trace marker for diagnostic or debugging purposes inside of SimTrace output.
        *       It is typically used to mark specific points in the code execution for later analysis.
    */
    static void traceMarker(std::string const &traceMarker);

    /**
     * @brief Analyzes step response data to extract timing and performance characteristics
     * @param inputData Captured voltage measurement data
     * @param riseTime Output: Time for 10% to 90% transition (seconds)
     * @param startV Starting voltage level
     * @param stopV Final voltage level  
     * @param slewRate Output: Rate of voltage change (V/μs)
     * @param overshootPct Output: Percentage overshoot beyond final value
     * @param settleTime Output: Time to settle within specified tolerance (seconds)
     * @param settlePct Settling tolerance as percentage (e.g., 0.01 for 1%)
     * @param secondOrder Output: 1 if second-order response detected, 0 otherwise
     * @param interSampleDelay Time between samples (seconds)
     * @param verbose Verbosity level for debug output
     */
    static void ProcessData(UTL::FloatM1D inputData, double &riseTime, double startV, double stopV, 
                                    double &slewRate, double &overshootPct, double &settleTime, 
                                    double settlePct, int &secondOrder, double interSampleDelay, int verbose);
    /**
     * @brief Calculate damping ratio from overshoot percentage
     * @param overshootPercent Overshoot as percentage
     * @return Damping ratio (zeta)
     */
    static double calculateDampingRatio(double overshootPercent);

    /**
     * @brief Convert current value to formatted string representation with appropriate unit scaling
     * @param value Current value in amperes to be converted to string format
     * @return Formatted string with appropriate unit scaling and precision
     * @note This function converts a current value to a human-readable string format:
     *       - For values >= abs(1.0A): Returns value with "A" suffix (e.g., "5.0A")
     *       - For values < abs(1.0A): Uses Cosmos::AmperageValue() for automatic unit scaling (e.g., "500mA", "50µA")
     *       The function automatically handles positive and negative values and provides
     *       appropriate precision for display purposes. This is commonly used for
     *       datalog comments and debug output where current values need to be presented
     *       in a readable format with proper engineering units.
     */
    static std::string convertToString(double const value);

    /**
     * @brief Connect board calibration resistor for low-side measurements
     * @param iPins Input pin list to connect the resistor
     * @param resistor Resistor value to connect (e.g., 0.1, 1, 10, etc.)
     * @note This function connects a calibration resistor to the low-side measurement pins.
     *       It is typically used in diagnostic or calibration scenarios where a specific
     *       resistor needs to be connected for accurate measurements.
     */
    static void connectBoardCalResistorLs(utl_IPinML const &iPins, double resistor);

    /**
     * @brief Disconnect board calibration resistor for low-side measurements
     * @param iPins Input pin list to disconnect the resistor
     * @param resistor Resistor value to disconnect (e.g., 0.1, 1, 10, etc.)
     * @note This function disconnects a calibration resistor from the low-side measurement pins.
     *       It is typically used in diagnostic or calibration scenarios where a specific
     *       resistor needs to be disconnected after measurements are completed.
     */
    static void disconnectBoardCalResistorLs(utl_IPinML const &iPins, double resistor);

    /**
     * @brief Connect board calibration resistor for HF_CAL only
     * @param iPins Input pin list to connect the resistor
     * @param resistor Resistor value to connect (e.g., 0.1, 1, 10, etc.)
     * @param relayMask Optional relay mask to specify which relays to use if multiple (default is 0xF)
     * @note This function connects a calibration resistor for HF_CAL_xxA only.
     */
    static void connectBoardCalResistorHf(utl_IPinML const &iPins, double resistor, int relayMask = 0xF);

    /**
     * @brief Disconnect board calibration resistor for HF_CAL only
     * @param iPins Input pin list to disconnect the resistor
     * @param resistor Resistor value to disconnect (e.g., 0.1, 1, 10, etc.)
     * @param relayMask Optional relay mask to specify which relays to use if multiple (default is 0xF)
     * @note This function disconnects a calibration resistor for HF_CAL_xxA only.
     */
    static void disconnectBoardCalResistorHf(utl_IPinML const &iPins, double resistor, int relayMask = 0xF);
    
    /**
     * @brief Connect board calibration resistor for high-sense measurements
     * @param iPins Input pin list to connect the resistor
     * @param resistor Resistor value to connect (e.g., 0.1, 1, 10, etc.)
     * @note This function connects a calibration resistor to the high-sense measurement pins.
     */
    static void connectBoardCalResistorHs(utl_IPinML const &iPins, double resistor);

    /**
     * @brief Disconnect board calibration resistor for high-sense measurements
     * @param iPins Input pin list to disconnect the resistor
     * @param resistor Resistor value to disconnect (e.g., 0.1, 1, 10, etc.)
     * @note This function disconnects a calibration resistor from the high-sense measurement pins.
     */
    static void disconnectBoardCalResistorHs(utl_IPinML const &iPins, double resistor);

    /**
     * @brief Connect any combination of the 6 HF_CAL relays for calibration
     * @param iPins Input pin list to connect the relays
     * @param relayMask Optional relay mask to specify which relays to use (default is 0x3F which means close all 6 relays)
     * @note This function connects the HF_CAL relays for dcv testing purposes.
     */
    static void connectHfCalRelays(utl_IPinML const &iPins, int relayMask = 0x3F);

    /**
     * @brief Disconnect any combination of the 6 HF_CAL relays for calibration
     * @param iPins Input pin list to disconnect the relays
     * @param relayMask Optional relay mask to specify which relays to use (default is 0x3F which means open all 6 relays)
     * @note This function disconnects the HF_CAL relays for dcv testing purposes.
     */
    static void disconnectHfCalRelays(utl_IPinML const &iPins, int relayMask = 0x3F);

    /**
     * @brief Connect any combination of the 6 LF_CAL relays for calibration
     * @param iPins Input pin list to connect the relays
     * @param relayMask Optional relay mask to specify which relays to use (default is 0x3F which means close all 6 relays)
     * @note This function connects the LF_CAL relays for dcv testing purposes.
     */
    static void connectLfCalRelays(utl_IPinML const &iPins, int relayMask = 0x3F);

    /**
     * @brief Disconnect any combination of the 6 LF_CAL relays for calibration
     * @param iPins Input pin list to disconnect the relays
     * @param relayMask Optional relay mask to specify which relays to use (default is 0x3F which means open all 6 relays)
     * @note This function disconnects the LF_CAL relays for dcv testing purposes.
     */
    static void disconnectLfCalRelays(utl_IPinML const &iPins, int relayMask = 0x3F);

    static void connectHfDutRelays(utl_IPinML const &iPins, int relayMask = 0xF, bool bPins = false);
    static void disconnectHfDutRelays(utl_IPinML const &iPins, int relayMask = 0xF, bool bPins = false);
    static void connectLfDutRelays(utl_IPinML const &iPins, int relayMask = 0xF, bool bPins = false);
    static void disconnectLfDutRelays(utl_IPinML const &iPins, int relayMask = 0xF, bool bPins = false);

    /**
     * @brief Disconnect all relays for a given set of pins
     * @param iPins Input pin list to disconnect all relays
     * @param disconnectLocalKelvin Optional flag to disconnect local Kelvin relays (default is false)
     * @note This function disconnects all relays associated with the specified pins.
     */
    static void disconnectAllRelays(utl_IPinML const &iPins, bool disconnectLocalKelvin = false);

    // Following methods are used to set the temporary bench supply for initial HCVI bring-up
    static void setRailsV(UTL::PinML const &pins, double maxRailV, double minRailV);
    static void setRailsV(UTL::PinML const &pins, double maxRailV, double minRailV, UTL::VI_RAILS_MODE railsMode);
    static void sduPowerSupplies(bool powerOn); // turns on/off the SDU 5V and 12V supplies

    // Following methods are used for Emulator Debugging
    static void printDebugEmulatorRegs(utl_IPinML const &iPins);
    static bool isEmulator(int slot);

    static double MVRanges[];
    static double FVRanges[];
    static double IRanges[];
    static double CALResistor[];
    static double BWRanges[];
    static double IClampOffsets[];
    static char const *IRangeNames[];
};

// ---------------------------------------------------------------------------

