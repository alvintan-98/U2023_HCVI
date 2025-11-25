//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//        Special Case Thor Driver Library - For Applications Program Use Only
//            This driver provides the ability to use 1, 2, 3, or 4 Thor enclosures in a single site program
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
#define SHARETHOR 1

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
        FloatS loss;
        BoolS exist;       
        
        ScalarLoss();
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
        //BoolM initDone;
        BoolS initDone;
        PinM ECBIT_1, ECBIT_2, ECBIT_3, ECBIT_4, ECBIT_5, ECBIT_6, ECBIT_7, ECBIT_8, ECBIT_9, ECBIT_10, ECBIT_11, ECBIT_12, ECBIT_13, ECBIT_14, \
            ECBIT_15, ECBIT_16, ECBIT_17, ECBIT_18, ECBIT_19, ECBIT_20, ECBIT_21, ECBIT_22, ECBIT_23, ECBIT_24, ECBIT_25, ThorEnable, \
            EEPROM_CTRL_A, EEPROM_CTRL_B, Src_HP, Src_LP, Meas_A, Meas_B, HPRFPath, PowerSupplyEnable, HighPowerPath;
        PinM ThorEnable_2, ThorEnable_3, ThorEnable_4;
        PinM Src_HP_2, Src_HP_3, Src_HP_4, Src_LP_2, Src_LP_3, Src_LP_4;
        PinM Meas_A_2, Meas_A_3, Meas_A_4, Meas_B_2, Meas_B_3, Meas_B_4;
        PinM EEPROM_CTRL_C, EEPROM_CTRL_D;
        PinML ECBITSets, RXPath, TRXPath, MeasurementPath, lastECBITSets;
        PinML Src_HP_List, Src_LP_List, Meas_A_List, Meas_B_List, ThorEnable_List;
        ScalarCalfactor RXCalfactor[64], TRXCalfactor[16], HPRFCalfactor[16], HPRFPACalfactor[16], HPRFPINCalfactor[16], HPRFH2Calfactor[16], \
            HPRFH3Calfactor[16];
        OnePortCalfactorsList HPRFOnePortCalfactor[4], TRXOnePortCalfactor[4];
        TwoPortsCalfactorsList HPRF_TRX_TwoPortsCalfactor[4][4], TRX_HPRF_TwoPortsCalfactor[4][4];
        StringS1D thorSerialNumber;
        StringS1D Source_Src_HP_Setup, CWPulse_Src_HP_Wave, Source_Src_LP_Setup, Source_Src_LP_Mod_Setup;
        StringS1D Source_Src_LP_Two_Tones_Setup, Source_Src_LP_Two_Tones_CW_Mod_Setup, Source_Src_LP_Two_Tones_Mod_Setup;
        StringS1D Source_Meas_B_Setup, Source_Meas_B_Mod_Setup, Source_Meas_B_Two_Tones_Setup, Source_Meas_B_Two_Tones_CW_Mod_Setup, Source_Meas_B_Two_Tones_Mod_Setup;
        StringS1D Measure_Src_LP_Setup, Measure_Meas_A_Setup, Measure_Meas_B_Setup, OnePort_Src_LP_Setup, OnePort_Meas_B_Setup;
        UnsignedS ARRAY_SIZE, digitizerSampleSize, lastPulseWidth, relayWarningCount, relayLifeCount;
        FloatS measureRFFreq, relayWriteTimeInterval, maxHPRFLevel, maxMsrLevel;
        StringS calFilePath, thorTIBSerialNumber, thorTIBVersion;
        Sites thorPresentSites, thorActiveSites, lastThorActiveSites;
        ThorMeasureTypeS measurementType;
        PinM swgRunPort, digRunPort; 
        UnsignedS1D sw1Count, sw2Count, sw3Count;
        StringS1D sw1LastState, sw2LastState, sw3LastState;
        RFDataModeS measDataMode;
        ThorRFPort measThorPort;
        
        void DefineRFSetupNames(const IntS thorEnclosureNumber);
        void SetupRF() const;
        void EnableSites(const Sites &sites) const;
        void EnableAllEnclosures();
        void EnableEnclosure(const IntS EnclosureNumber);
        void DetectActiveSites();
        IntS DetectActiveEnclosure(ThorRFPort &rfPort);
        StringS1D ReadThorModuleSerialNumber();
        StringS ReadThorTIBSerialNumber();
        void ResetEcbit() const;
        void SetThorPortPath(ThorRFPort &rfPort);
        void UpdateThorPath(BoolS debug = false, BoolS forceRelayCounterWrite = false);
        void ClearAllEcbits();
        BoolS ExtractBinaryToASCII(const StringS &fileName) const;
        BoolS ReadCalfactor();
        BoolS RemoveASCIIFile(const StringS &fileName) const;
        void ReadSwitchCounters();
        BoolS AcquireHighPowerLicense(const FloatM &rfLevel);
        FloatS GetCalfactor(ScalarCalfactor &calfactor, const unsigned long &rfFreqUnsigned, const IntS &enclosure) const;
	FloatS GetCalfactorPA(ScalarCalfactor &calfactor, const FloatS &rfFreqUnsigned, const IntS &enclosure) const;
        OnePortErrorTerms GetCalfactor(OnePortCalfactorsList &calfactor, const unsigned long &rfFreqUnsigned) const;
        TwoPortsErrorTerms GetCalfactor(TwoPortsCalfactorsList &calfactor, const unsigned long &rfFreqUnsigned) const;
        IntS numThorModule;

    public:
        ThorRF();
	//! Thor Initialization Function
	//! @return True for initialization success and False for initialization failure
        BoolS Initialize();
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
	//! @param waveName Modulation Waveform Name
	//! @param iData Array of Data Loaded as In-Phase Input
	//! @param qData Array of Data Loaded as Quadrature Input
	//! @param sampleRate Waveform Generator Sample Rate
	//! @param loop Number of Loop the Modulation Waveform will be executed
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
            const FloatM1D &iData2, const FloatM1D &qData2, const FloatS& sampleRate2, const UnsignedS &loop2, const StringS &syncRef);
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
extern ThorRFPort HPRF1, HPRF2, HPRF3, HPRF4, RX1, RX2, RX3, RX4, RX5, RX6, RX7, RX8, RX9, RX10, RX11, RX12, RX13, RX14, RX15, RX16, TRX1, TRX2, TRX3, TRX4, \
                  HPRF5, HPRF6, HPRF7, HPRF8, RX17, RX18, RX19, RX20, RX21, RX22, RX23, RX24, RX25, RX26, RX27, RX28, RX29, RX30, RX31, RX32, TRX5, TRX6, TRX7, TRX8, \
                  HPRF9, HPRF10, HPRF11, HPRF12, RX33, RX34, RX35, RX36, RX37, RX38, RX39, RX40, RX41, RX42, RX43, RX44, RX45, RX46, RX47, RX48, TRX9, TRX10, TRX11, TRX12, \
                  HPRF13, HPRF14, HPRF15, HPRF16, RX49, RX50, RX51, RX52, RX53, RX54, RX55, RX56, RX57, RX58, RX59, RX60, RX61, RX62, RX63, RX64, TRX13, TRX14, TRX15, TRX16;
