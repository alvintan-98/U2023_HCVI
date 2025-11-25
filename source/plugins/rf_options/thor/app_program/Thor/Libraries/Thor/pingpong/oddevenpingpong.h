//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//        Special Case Thor Driver Library - For Applications Program Use Only
//            This driver provides the ability to use 4 Thor enclosures to run an 8 site program
//            Enclosure 1 for site 1 (HPRF1, HPRF2, TRX1, TRX2, RX1-RX4, RX9, RX10, RX13, RX14) and site 2 (HPRF3, HPRF4, TRX3, TRX4, RX5-RX8, RX11, RX12, RX15, RX16)
//            Enclosure 2 for site 3 (HPRF1, HPRF2, TRX1, TRX2, RX1-RX4, RX9, RX10, RX13, RX14) and site 4 (HPRF3, HPRF4, TRX3, TRX4, RX5-RX8, RX11, RX12, RX15, RX16)
//            Enclosure 3 for site 5 (HPRF1, HPRF2, TRX1, TRX2, RX1-RX4, RX9, RX10, RX13, RX14) and site 6 (HPRF3, HPRF4, TRX3, TRX4, RX5-RX8, RX11, RX12, RX15, RX16)
//            Enclosure 4 for site 7 (HPRF1, HPRF2, TRX1, TRX2, RX1-RX4, RX9, RX10, RX13, RX14) and site 8 (HPRF3, HPRF4, TRX3, TRX4, RX5-RX8, RX11, RX12, RX15, RX16)
//        Author: Ricky Setiawan/Daniel Wasche
//        Release: 20220201 - For DI, TIB1, and TIB2 Use, Added GetThorDriverConfig()
//                            Driver requires that HP cal has been performed on ThorRF
//        Previous Release: DI20211119 - For DI Use with Noise Figure Update (compile only)
//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//! @file thor.h File Documentation

//! @mainpage ThorRF Usage Manual
//! ThorRF Instrument is controlled using pre-defined object THORRF created from class ThorRF.\n
//! This manual describes the available function from ThorRF class as well as the supporting class ThorRFPort used to access individual ThorRF Port.\n

#pragma once
#include <Unison.h>
#include "soltmath.h"
#define SHARETHOR 0

extern StringS thorDriverVersion;

//! Enumeration for ThorRF Port Type
enum PORTTYPE {
    HPRF = 0, //!<HPRF Port
    RX, //!<RX Port
    TRX //!<TRX Port
};

typedef EnumS<PORTTYPE> ThorPortTypeS;
std::ostream &operator << (std::ostream &o, ThorPortTypeS &mode);

//! Enumeration for ThorRF Measurement Type
enum MEASUREMENTTYPE {
    SCALAR = 0, //!<Scalar Measurement (Default)
    PIN, //!<Incident Power Measurement
    H2, //!<2nd Harmonics Measurement
    H3, //!<3rd Harmonics Measurement
};
typedef EnumS<MEASUREMENTTYPE> ThorMeasureTypeS;
std::ostream &operator << (std::ostream &o, const ThorMeasureTypeS &mode);

enum THORDRIVERCONFIG {
    STANDARD = 0,
    PINGPONG,
    SHARED,
};
typedef EnumS<THORDRIVERCONFIG> ThorDriverConfigS;

class ScalarLoss {
    public:
        FloatM loss;
        BoolM exist;
};

class OnePortCalfactors {
    public:
        OnePortErrorTerms onePortErrorTerms;
        BoolM exist;
};

class TwoPortsCalfactors {
    public:
        TwoPortsErrorTerms twoPortsErrorTerms;
        BoolM exist;
};

//! ThorRFPort Class Description
class ThorRFPort {
    protected:
        PORTTYPE portType;
        UnsignedS portIndex;
    public:
	//! Empty Constructor
        ThorRFPort() {};
	//! Constructor with Initialization
	//! @param type ThorRF Port Type
	//! @param index ThorRF Port Index
        ThorRFPort(PORTTYPE type, UnsignedS index): portType(type), portIndex(index) {}
        friend std::ostream &operator << (std::ostream &o, ThorRFPort &thorPort);
	//! ThorRFPort Equality Operator
        bool operator == (const ThorRFPort &otherPort);
	//! ThorRFPort Inequality Operator
        bool operator != (const ThorRFPort &otherPort);
	//! Get ThorRF Port Type
	//! @return ThorRF Port Type
        PORTTYPE GetPortType();
	//! Get ThorRF Port Index
	//! @return ThorRF Port Index
        UnsignedS GetPortIndex();
};

typedef std::map<unsigned long, ScalarLoss> ScalarCalfactor;
typedef std::map<unsigned long, OnePortCalfactors> OnePortCalfactorsList;
typedef std::map<unsigned long, TwoPortsCalfactors> TwoPortsCalfactorsList;

//! ThorRF Class Description
class ThorRF { 
    friend class ThorDCV;
    friend class ThorDCVAuto;

    private:
        BoolS loadCalfiles, radiallDelay10ms, swgRun, digRun;
        BoolM initDone;
        PinM ECBIT_1, ECBIT_2, ECBIT_3, ECBIT_4, ECBIT_5, ECBIT_6, ECBIT_7, ECBIT_8, ECBIT_9, ECBIT_10, ECBIT_11, ECBIT_12, ECBIT_13, ECBIT_14, \
            ECBIT_15, ECBIT_16, ECBIT_17, ECBIT_18, ECBIT_19, ECBIT_20, ECBIT_21, ECBIT_22, ECBIT_23, ECBIT_24, ECBIT_25, ThorEnable, \
            EEPROM_CTRL_A, EEPROM_CTRL_B, Src_HP, Src_LP, Meas_A, Meas_B, HPRFPath, PowerSupplyEnable, HighPowerPath;
        PinM EEPROM_CTRL_C, EEPROM_CTRL_D;
        PinML ECBITSets, RXPath, TRXPath, MeasurementPath, lastECBITSets;
        ScalarCalfactor RXCalfactor[16], TRXCalfactor[4], HPRFCalfactor[4], HPRFPACalfactor[4], HPRFPINCalfactor[4], HPRFH2Calfactor[4], \
            HPRFH3Calfactor[4];
        OnePortCalfactorsList HPRFOnePortCalfactor[4], TRXOnePortCalfactor[4];
        TwoPortsCalfactorsList HPRF_TRX_TwoPortsCalfactor[4][4], TRX_HPRF_TwoPortsCalfactor[4][4];
        StringM thorSerialNumber;
        UnsignedS ARRAY_SIZE, digitizerSampleSize, lastPulseWidth, relayWarningCount, relayLifeCount;
        FloatS measureRFFreq, relayWriteTimeInterval, maxHPRFLevel, maxMsrLevel;
        StringS calFilePath, thorTIBSerialNumber, thorTIBVersion;
        Sites thorPresentSites, thorActiveSites, lastThorActiveSites;
        ThorMeasureTypeS measurementType;
        PinM swgRunPort, digRunPort;
        UnsignedM sw1Count, sw2Count, sw3Count;
        StringM sw1LastState, sw2LastState, sw3LastState;
        RFDataModeS measDataMode;
        ThorRFPort measThorPort;
        
        void SetupRF() const;
        void EnableSites(const Sites &sites) const;
        void DetectActiveSites();
        StringM ReadThorModuleSerialNumber();
        StringS ReadThorTIBSerialNumber();
        void ResetEcbit() const;
        void SetThorPortPath(ThorRFPort &rfPort);
        void UpdateThorPath(BoolS debug = false, BoolS forceRelayCounterWrite = false);
        void ClearAllEcbits();
        BoolS ExtractBinaryToASCII(const StringS &fileName) const;
        BoolM ReadCalfactor();
        BoolS RemoveASCIIFile(const StringS &fileName) const;
        void ReadSwitchCounters();
        BoolS AcquireHighPowerLicense(const FloatM &rfLevel);
        FloatM GetCalfactor(ScalarCalfactor &calfactor, const unsigned long &rfFreqUnsigned) const;
        FloatM GetCalfactorPA(ScalarCalfactor &calfactor, const FloatM &targetLevel) const;
        OnePortErrorTerms GetCalfactor(OnePortCalfactorsList &calfactor, const unsigned long &rfFreqUnsigned) const;
        TwoPortsErrorTerms GetCalfactor(TwoPortsCalfactorsList &calfactor, const unsigned long &rfFreqUnsigned) const;

        BoolS DualSiteMode;
        Sites DualSites, CurrentActiveSites, firstFourSites, secondFourSites;


    public:
        ThorRF();
	//! Thor Initialization Function
	//! @return True for initialization success and False for initialization failure
        BoolM Initialize();
	//! Source CW RF Signal
	//! @param sourcePort ThorRF Source Port
	//! @param rfSourceLevel RF Signal Source Level in dBm
	//! @param rfFreq RF Signal Source Frequency in Hz
	//! @param pulseWidth Pulse Width of the RF Signal (Only applicable when sourcing > 10dBm from HPRF Port)
        void Source(ThorRFPort &sourcePort, const FloatM &rfSourceLevel, const FloatS &rfFreq, const FloatS &pulseWidth = 100us);
  //! Source Two Tones CW RF Signal
	//! @param sourcePort ThorRF Source Port
	//! @param level1 RF Generator A Signal Level in dBm
	//! @param freq1 RF Generator A Signal Frequency in Hz
  //! @param level2 RF Generator B Signal Level in dBm
	//! @param freq2 RF Generator B Signal Frequency in Hz
        void SourceTwoTones(ThorRFPort &sourcePort, const FloatM &level1, const FloatS &freq1, const FloatM &level2, const FloatS &freq2);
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
        void SourceMod(ThorRFPort &sourcePort, const FloatM &rfSourceLevel, const FloatS &rfFreq, const StringS &waveName, \
            const FloatM1D &iData, const FloatM1D &qData, const FloatS& sampleRate, const UnsignedS &loop = 1, const StringS &syncRef = "");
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
        void SourceTwoTonesCWMod(ThorRFPort &sourcePort, const FloatM &level1, const FloatS &freq1, const StringS &waveName1, \
            const FloatM1D &iData1, const FloatM1D &qData1, const FloatS& sampleRate1, const UnsignedS &loop1, const FloatM &level2, const FloatS &freq2, const StringS &syncRef);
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
        void SourceTwoTonesMod(ThorRFPort &sourcePort, const FloatM &level1, const FloatS &freq1, const StringS &waveName1, \
            const FloatM1D &iData1, const FloatM1D &qData1, const FloatS& sampleRate1, const UnsignedS &loop1, const FloatM &level2, const FloatS &freq2, const StringS &waveName2, \
            const FloatM1D &iData2, const FloatM1D &qData2, const FloatS& sampleRate2, const UnsignedS &loop2, const StringS &syncRef = "");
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
        FloatM Measure(ThorRFPort &measurePort, const MEASUREMENTTYPE &measType, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const FloatS &resBW = 1kHz, \
            const UnsignedS &average = 1, RFDataModeS dataMode = RF_DATA_CALIBRATED, FloatM1D &timeDomain = UTL_VOID);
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
        FloatM1D MeasureUser(ThorRFPort &measurePort, const MEASUREMENTTYPE &measType, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const FloatS &LOOffset, \
            const FloatS &sampleRate, const UnsignedS &samples, const UnsignedS &average = 1, RFDataModeS dataMode = RF_DATA_CALIBRATED, const StringS &syncRef = "");
	//! Issue Trigger to Source and/or Capture RF Signal
	//! @param trigPin External Trigger Pin used to trigger Source and Measurement
	//! @param syncRef Reference to Sync Object
  //! @param syncRefSource SyncRef can be triggered/received by CPU or Sequence
        void Start(const PinM &trigPin=UTL_VOID, const StringS &syncRef="", SyncRefSourceTypeS syncRefSource=SYNC_REF_SOURCE_CPU);
	//! Read Captured Time Domain Data
	//! @return Captured Time Domain Data
        FloatM1D ReadTimeDomain();
	//! Perform One Port Vector Measurement
	//! @param thorPort ThorRF Vector Port
	//! @param rfMeasureLevel RF Signal Measurement Level in dBm
	//! @param rfFreq RF Signal Measurement Frequency in Hz
	//! @param resultType Return Type of Vector Measurement: RF_VECTOR_CARTESIAN, RF_VECTOR_LOG_POLAR or RF_VECTOR_POLAR
	//! @param resBW Measurement Resolution Bandwidth in Hz
	//! @param average Number of averaging used in measurement
	//! @return Array of 2 Values Containing One Port Vector Measurement Data: {S11 Re, S11 Im} for RF_VECTOR_CARTESIAN, {S11 Mag(dB), S11 Phase(deg)} for RF_VECTOR_LOG_POLAR or {S11 Mag, S11 Phase(deg)} for RF_VECTOR_POLAR
        FloatM1D Measure1PortVector(ThorRFPort &thorPort, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const RFVectorResultTypeS &resultType, \
            const FloatS &resBW = 1kHz, const UnsignedS &average = 1);
	//! Perform Two Ports Vector Measurement
	//! @param thorPort1 ThorRF Vector Port 1
	//! @param thorPort2 ThorRF Vector Port 2
	//! @param rfMeasureLevel RF Signal Measurement Level in dBm
	//! @param rfFreq RF Signal Measurement Frequency in Hz
	//! @param resultType Return Type of Vector Measurement: RF_VECTOR_CARTESIAN, RF_VECTOR_LOG_POLAR or RF_VECTOR_POLAR
	//! @param resBW Measurement Resolution Bandwidth in Hz
	//! @param average Number of averaging used in measurement
	//! @return Array of 8 Values Containing Two Ports Vector Measurement Data S11, S21, S12 and S22: {Re, Im, ...} for RF_VECTOR_CARTESIAN, {Mag(dB), Phase(deg), ...} for RF_VECTOR_LOG_POLAR or {Mag, Phase(deg), ...} for RF_VECTOR_POLAR
        FloatM1D Measure2PortsVector(ThorRFPort &thorPort1, ThorRFPort &thorPort2, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const RFVectorResultTypeS &resultType, \
            const FloatS &resBW = 1kHz, const UnsignedS &average = 1);
	//! Clean Up Operation done after Triggered Source/Capture is completed.
	//! @param trigPin External Trigger Pin used to trigger Source and Measurement
        void CleanUp(const PinM &trigPin=UTL_VOID);
	//! Shutting Down Thor Module
        void ShutDown();
    //! Change ThorPort Path. Only supports HPRF and TRX ports in the low power path.
    //! @param thorPort Thor port to change
        void SetUserThorPortPath(ThorRFPort &thorPort);
    //! Retrieves Thor calfactor. Only supports HPRF and TRX ports in the low power path.
    //! @param thorPort Thor port cal factor needed
    //! @param rfFreq frequency of interest in Hz
        FloatM GetUserCalFactor(ThorRFPort &thorPort, const FloatS &rfFreq);
    // Return Thor Driver Config enum - NORMAL, PINGPONG, or SHARED
        ThorDriverConfigS GetThorDriverConfig();
};

//! @var Pre-Defined Object of ThorRF Class
extern ThorRF THORRF;
extern ThorRFPort HPRF1, HPRF2, HPRF3, HPRF4, RX1, RX2, RX3, RX4, RX5, RX6, RX7, RX8, RX9, RX10, RX11, RX12, RX13, RX14, RX15, RX16, TRX1, TRX2, TRX3, TRX4;