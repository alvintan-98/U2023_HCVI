#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//        Thor Driver Library
//        Author: Ricky Setiawan
//        Release: 20191011
//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//! @file thor.h File Documentation

//! ThorRF Instrument is controlled using pre-defined object THORRF created from class ThorRF.\n
//! This manual describes the available function from ThorRF class as well as the supporting class ThorRFPort used to access individual ThorRF Port.\n

#include "Unison.h"

/// A name space to differentiate between vendors
namespace UTL {

//! Enumeration for the ThorRF port identifiers
enum THOR_PORT {
    HPRF1,  // High Power RF transmit ports 1..4
    HPRF2,
    HPRF3,
    HPRF4,
    RX1,    // High Power RF receive ports 1..16
    RX2,
    RX3,
    RX4,
    RX5,
    RX6,
    RX7,
    RX8,
    RX9,
    RX10,
    RX11,
    RX12,
    RX13,
    RX14,
    RX15,
    RX16,
    TRX1,   // RF transmit / receive ports 1..4
    TRX2,
    TRX3,
    TRX4
};
typedef EnumS<THOR_PORT> ThorPortS;

//! Enumeration for ThorRF Measurement Type
enum THOR_MEAS_TYPE {
    SCALAR = 0, //!<Scalar Measurement (Default)
    PIN, //!<Incident Power Measurement
    H2, //!<2nd Harmonics Measurement
    H3, //!<3rd Harmonics Measurement
};
typedef EnumS<THOR_MEAS_TYPE> ThorMeasureTypeS;
std::ostream &operator << (std::ostream &o, const ThorMeasureTypeS &mode);

//! Thor Class Description
class Thor
{
    public:
        /** @addtogroup ThorRFSoftware
        @{
        */
        //! Thor Initialization Function
        //! @return True for initialization success and False for initialization failure
        static BoolM Initialize();
        //! Source CW RF Signal
        //! @param sourcePort ThorRF Source Port
        //! @param rfSourceLevel RF Signal Source Level in dBm
        //! @param rfFreq RF Signal Source Frequency in Hz
        //! @param pulseWidth Pulse Width of the RF Signal (Only applicable when sourcing > 10dBm from HPRF Port)
        static void Source(const ThorPortS &sourcePort, const FloatM &rfSourceLevel, const FloatS &rfFreq, const FloatS &pulseWidth = 100e-6);
        //! Source Two Tones CW RF Signal
        //! @param sourcePort ThorRF Source Port
        //! @param level1 RF Generator A Signal Level in dBm
        //! @param freq1 RF Generator A Signal Frequency in Hz
        //! @param level2 RF Generator B Signal Level in dBm
        //! @param freq2 RF Generator B Signal Frequency in Hz
        static void SourceTwoTones(const ThorPortS &sourcePort, const FloatM &level1, const FloatS &freq1, const FloatM &level2, const FloatS &freq2);
        //! Source Modulated RF Source Signal
        //! @param sourcePort ThorRF Source Port
        //! @param rfSourceLevel RF Signal Source Level in dBm
        //! @param rfFreq RF Signal Source Frequency in Hz
        //! @param waveName Modulation Waveform Name
        //! @param iData Array of Data Loaded as In-Phase Input
        //! @param qData Array of Data Loaded as Quadrature Input
        //! @param sampleRate Waveform Generator Sample Rate
        //! @param loop Number of Loop the Modulation Waveform will be executed
        //! @param syncRef Reference to Sync Object
        static void SourceMod(const ThorPortS &sourcePort, const FloatM &rfSourceLevel, const FloatS &rfFreq, const StringS &waveName, const FloatM1D &iData, const FloatM1D &qData, const FloatS& sampleRate, const UnsignedS &loop = 1, const StringS &syncRef = "");
        //! Source Two Tones CW and Modulated RF Signal
        //! @param sourcePort ThorRF Source Port
        //! @param level1 RF Generator A Signal Level in dBm
        //! @param freq1 RF Generator A Signal Frequency in Hz
        //! @param waveName1 Modulation Waveform Name
        //! @param iData1 Array of Data Loaded as In-Phase Input
        //! @param qData1 Array of Data Loaded as Quadrature Input
        //! @param sampleRate1 Waveform Generator Sample Rate
        //! @param loop1 Number of Loop the Modulation Waveform will be executed
        //! @param level2 RF Generator B Signal Level in dBm
        //! @param freq2 RF Generator B Signal Frequency in Hz
        //! @param syncRef Reference to Sync Object
        static void SourceTwoTonesCWMod(const ThorPortS &sourcePort, const FloatM &level1, const FloatS &freq1, const StringS &waveName1, const FloatM1D &iData1, const FloatM1D &qData1, const FloatS& sampleRate1, const UnsignedS &loop1, const FloatM &level2, const FloatS &freq2, const StringS &syncRef = "");
        //! Source Two Modulated RF Signals
        //! @param sourcePort ThorRF Source Port
        //! @param level1 RF Generator A Signal Level in dBm
        //! @param freq1 RF Generator A Signal Frequency in Hz
        //! @param waveName1 RF Generator A Modulation Waveform Name
        //! @param iData1 Array of Data Loaded as In-Phase Input for RF Generator A
        //! @param qData1 Array of Data Loaded as Quadrature Input for RF Generator A
        //! @param sampleRate1 Waveform Generator Sample Rate for RF Generator A
        //! @param loop1 Number of Loop the Modulation Waveform will be executed for RF Generator A
        //! @param level2 RF Generator B Signal Level in dBm
        //! @param freq2 RF Generator B Signal Frequency in Hz
        //! @param waveName2 RF Generator A Modulation Waveform Name
        //! @param iData2 Array of Data Loaded as In-Phase Input for RF Generator A
        //! @param qData2 Array of Data Loaded as Quadrature Input for RF Generator A
        //! @param sampleRate2 Waveform Generator Sample Rate for RF Generator A
        //! @param loop2 Number of Loop the Modulation Waveform will be executed for RF Generator A
        //! @param syncRef Reference to Sync Object
        static void SourceTwoTonesMod(const ThorPortS &sourcePort, const FloatM &level1, const FloatS &freq1, const StringS &waveName1, const FloatM1D &iData1, const FloatM1D &qData1, const FloatS& sampleRate1, const UnsignedS &loop1, const FloatM &level2, const FloatS &freq2, const StringS &waveName2, const FloatM1D &iData2, const FloatM1D &qData2, const FloatS& sampleRate2, const UnsignedS &loop2, const StringS &syncRef = "");
        //! Measure Non-modulated RF Signal
        //! @param measurePort ThorRF Measure Port
        //! @param measType Measurement Type: SCALAR, PIN, H2 or H3
        //! @param rfMeasureLevel RF Signal Measurement Level in dBm
        //! @param rfFreq RF Signal Measurement Frequency in Hz
        //! @param resBW Measurement Resolution Bandwidth in Hz
        //! @param average Number of averaging used in measurement
        //! @param dataMode Measurement Data Type: RF_DATA_RAW or RF_DATA_CALIBRATED
        //! @param timeDomain Captured Time Domain Data
        //! @return Measured RF Power at specified RF Frequency
        static FloatM Measure(const ThorPortS &measurePort, const ThorMeasureTypeS &measType, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const FloatS &resBW = 1e+3, const UnsignedS &average = 1, RFDataModeS dataMode = RF_DATA_CALIBRATED, FloatM1D &timeDomain = UTL_VOID);
        //! Measured Modulated RF Signal
        //! @param measurePort ThorRF Measure Port
        //! @param measType Measurement Type: SCALAR, PIN, H2 or H3
        //! @param rfMeasureLevel RF Signal Measurement Level in dBm
        //! @param rfFreq RF Signal Measurement Frequency in Hz
        //! @param LOOffset LO Signal Frequency Offset with Respect to RF Signal Measurement Frequency in Hz
        //! @param sampleRate Digitizer Sample Rate
        //! @param samples Number of Samples Captured
        //! @param average Number of averaging used in measurement
        //! @param dataMode Measurement Data Type: RF_DATA_RAW or RF_DATA_CALIBRATED
        //! @param syncRef Reference to Sync Object
        //! @return Captured Time Domain Data
        static FloatM1D MeasureUser(const ThorPortS &measurePort, const ThorMeasureTypeS &measType, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const FloatS &LOOffset, const FloatS &sampleRate, const UnsignedS &samples, const UnsignedS &average = 1, RFDataModeS dataMode = RF_DATA_CALIBRATED, const StringS &syncRef = "");
        //! Issue Trigger to Source and/or Capture RF Signal
        //! @param trigPin External Trigger Pin used to trigger Source and Measurement
        //! @param syncRef Reference to Sync Object
        static void Start(const PinM &trigPin=UTL_VOID, const StringS &syncRef="");
        //! Read Captured Time Domain Data
        //! @return Captured Time Domain Data
        static FloatM1D ReadTimeDomain();
        //! Perform One Port Vector Measurement
        //! @param thorPort ThorRF Vector Port
        //! @param rfMeasureLevel RF Signal Measurement Level in dBm
        //! @param rfFreq RF Signal Measurement Frequency in Hz
        //! @param resultType Return Type of Vector Measurement: RF_VECTOR_CARTESIAN, RF_VECTOR_LOG_POLAR or RF_VECTOR_POLAR
        //! @param resBW Measurement Resolution Bandwidth in Hz
        //! @param average Number of averaging used in measurement
        //! @return Array of 2 Values Containing One Port Vector Measurement Data: {S11 Re, S11 Im} for RF_VECTOR_CARTESIAN, {S11 Mag(dB), S11 Phase(deg)} for RF_VECTOR_LOG_POLAR or {S11 Mag, S11 Phase(deg)} for RF_VECTOR_POLAR
        static FloatM1D Measure1PortVector(const ThorPortS &thorPort, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const RFVectorResultTypeS &resultType, const FloatS &resBW = 1e+3, const UnsignedS &average = 1);
        //! Perform Two Ports Vector Measurement
        //! @param thorPort1 ThorRF Vector Port 1
        //! @param thorPort2 ThorRF Vector Port 2
        //! @param rfMeasureLevel RF Signal Measurement Level in dBm
        //! @param rfFreq RF Signal Measurement Frequency in Hz
        //! @param resultType Return Type of Vector Measurement: RF_VECTOR_CARTESIAN, RF_VECTOR_LOG_POLAR or RF_VECTOR_POLAR
        //! @param resBW Measurement Resolution Bandwidth in Hz
        //! @param average Number of averaging used in measurement
        //! @return Array of 8 Values Containing Two Ports Vector Measurement Data S11, S21, S12 and S22: {Re, Im, ...} for RF_VECTOR_CARTESIAN, {Mag(dB), Phase(deg), ...} for RF_VECTOR_LOG_POLAR or {Mag, Phase(deg), ...} for RF_VECTOR_POLAR
        static FloatM1D Measure2PortsVector(const ThorPortS &thorPort1, const ThorPortS &thorPort2, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const RFVectorResultTypeS &resultType, const FloatS &resBW = 1e+3, const UnsignedS &average = 1);
        //! Clean Up Operation done after Triggered Source/Capture is completed.
        //! @param trigPin External Trigger Pin used to trigger Source and Measurement
        static void CleanUp(const PinM &trigPin=UTL_VOID);
        //! Shutting Down Thor Module
        static void ShutDown();
        /** @} */
};

//! @note Pre-Defined Object of Thor Class:  THOR
extern Thor THOR;

}; // namespace UTL 
