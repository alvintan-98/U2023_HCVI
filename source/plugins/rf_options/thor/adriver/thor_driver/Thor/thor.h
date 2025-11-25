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
//        Author: Ricky Setiawan/Daniel Wasche
//        Release: 20200729
//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "Unison.h"
#include "thor_driver/Ecbits/ecbit.h"
#include "thor_driver/SOLTMath/soltmath.h"
#include "include/thor.h"

/// A name space to differentiate between vendors
namespace LTXC {

//! Enumeration for ThorRF Port Type
enum THOR_PORT_TYPE {
    HPRF = 0, //!<HPRF Port
    RX, //!<RX Port
    TRX //!<TRX Port
};

typedef EnumS<THOR_PORT_TYPE> ThorPortTypeS;
std::ostream &operator << (std::ostream &o, ThorPortTypeS &mode);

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

enum OperationMode {
    AppMode,
    SmcMode,
};

typedef std::map<unsigned long, ScalarLoss> ScalarCalfactor;
typedef std::map<unsigned long, OnePortCalfactors> OnePortCalfactorsList;
typedef std::map<unsigned long, TwoPortsCalfactors> TwoPortsCalfactorsList;

//! ThorRF Class Description
class ThorRF {
    friend class ThorDCV;
    friend class ThorDCVAuto;

    private:
        ThorRF();
        StringS thorDriverVersion;
        Ecbit ecbitBus;
        OperationMode operationMode;
        int enclosureNum;
        SITE enclosureSite;
        StringS enclosureSiteStr;
        StringS enclosureNumStr;
        StringS calFileBasePath;
        BoolS loadCalfiles, radiallDelay10ms, swgRun, digRun;
        BoolM initDone;
        bool verbose;
        // These pins will be the same for application program and DCV
        PinM ECBIT_1, ECBIT_2, ECBIT_3, ECBIT_4, ECBIT_5, ECBIT_6, ECBIT_7, ECBIT_8, ECBIT_9, ECBIT_10,
           ECBIT_11, ECBIT_12, ECBIT_13, ECBIT_14, ECBIT_15, ECBIT_16, ECBIT_17, ECBIT_18, ECBIT_19, ECBIT_20,
           ECBIT_21, ECBIT_22, ECBIT_23, ECBIT_24, ECBIT_25, EEPROM_CTRL_A, EEPROM_CTRL_B;

        PinM EEPROM_CTRL_C, EEPROM_CTRL_D;
        // These pins will set for application program but they will be set 
        // by DCV in SMC+ to one of the 4 enclosures similar to 4 sites
        PinM ThorEnable, Src_HP, Src_LP, Meas_A, Meas_B;

        PinM HPRFPath, PowerSupplyEnable, HighPowerPath;
        PinML ECBITSets, RXPath, TRXPath, MeasurementPath, lastECBITSets;
        ScalarCalfactor RXCalfactor[16], TRXCalfactor[4], HPRFCalfactor[4], HPRFPACalfactor[4], HPRFPINCalfactor[4], HPRFH2Calfactor[4], HPRFH3Calfactor[4];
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
        ThorPortS measThorPort;
        UnsignedS minHPFreq;
        UnsignedS maxHPFreq;
        
        ThorPortTypeS GetPortType(const ThorPortS &port);
        UnsignedS GetPortIndex(const ThorPortS &port);

        void SetupRF() const;
        void EnableSites(const Sites &sites) const;
        void DetectActiveSites();
        StringM ReadThorModuleSerialNumber();
        StringS ReadThorTIBSerialNumber();
        void ResetEcbit();
        void SetThorPortPath(const ThorPortS &rfPort);
        void UpdateThorPath(BoolS debug = false, BoolS forceRelayCounterWrite = false);
        void ClearAllEcbits();
        BoolS ExtractBinaryToASCII(const StringS &fileName) const;
        BoolM ReadCalfactor();
        BoolS RemoveASCIIFile(const StringS &fileName) const;
        void ReadSwitchCounters();
        BoolS AcquireHighPowerLicense();
        FloatM GetCalfactor(ScalarCalfactor &calfactor, const unsigned long &rfFreqUnsigned) const;
        FloatM GetCalfactorPA(ScalarCalfactor &calfactor, const FloatM &targetLevel) const;
        OnePortErrorTerms GetCalfactor(OnePortCalfactorsList &calfactor, const unsigned long &rfFreqUnsigned) const;
        TwoPortsErrorTerms GetCalfactor(TwoPortsCalfactorsList &calfactor, const unsigned long &rfFreqUnsigned) const;

    public:
        // these functions are added to support DCV datalog and messaging in SMC+
        const SITE & getEnclosureSite(const SITE & site) const;
        // return SITE_<1,2,3,4> for apps or Enclosure <1,2,3,4> for SMC+
        const StringS & getSiteText(const StringS & siteS) const;
        // return SITE_<1,2,3,4> based on the Enclosure Site string set by SMC+
        const StringS & getSiteStr() const;
        // return SITE_<1,2,3,4> for both apps and SMC+
        const StringS & getSiteStr(const StringS & siteS) const;
        void setVerboseOutput(bool v) {verbose = v;}
        bool getVerboseOutput() {return verbose;}

    public:
        static ThorRF *getInstance();
        const StringS & getThorDriverVersion() const;

        //! Thor Initialization Function
        //! @return True for initialization success and False for initialization failure
        BoolM Initialize();
        //! Source CW RF Signal
        //! @param sourcePort ThorRF Source Port
        //! @param rfSourceLevel RF Signal Source Level in dBm
        //! @param rfFreq RF Signal Source Frequency in Hz
        //! @param pulseWidth Pulse Width of the RF Signal (Only applicable when sourcing > 10dBm from HPRF Port)
        void Source(const ThorPortS &sourcePort, const FloatM &rfSourceLevel, const FloatS &rfFreq, const FloatS &pulseWidth = 100e-6);
        //! Source Two Tones CW RF Signal
        //! @param sourcePort ThorRF Source Port
        //! @param level1 RF Generator A Signal Level in dBm
        //! @param freq1 RF Generator A Signal Frequency in Hz
        //! @param level2 RF Generator B Signal Level in dBm
        //! @param freq2 RF Generator B Signal Frequency in Hz
        void SourceTwoTones(const ThorPortS &sourcePort, const FloatM &level1, const FloatS &freq1, const FloatM &level2, const FloatS &freq2);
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
        void SourceMod(const ThorPortS &sourcePort, const FloatM &rfSourceLevel, const FloatS &rfFreq, const StringS &waveName, const FloatM1D &iData, const FloatM1D &qData, const FloatS& sampleRate, const UnsignedS &loop = 1, const StringS &syncRef = "");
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
        void SourceTwoTonesCWMod(const ThorPortS &sourcePort, const FloatM &level1, const FloatS &freq1, const StringS &waveName1, const FloatM1D &iData1, const FloatM1D &qData1, const FloatS& sampleRate1, const UnsignedS &loop1, const FloatM &level2, const FloatS &freq2, const StringS &syncRef = "");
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
        void SourceTwoTonesMod(const ThorPortS &sourcePort, const FloatM &level1, const FloatS &freq1, const StringS &waveName1, const FloatM1D &iData1, const FloatM1D &qData1, const FloatS& sampleRate1, const UnsignedS &loop1, const FloatM &level2, const FloatS &freq2, const StringS &waveName2, const FloatM1D &iData2, const FloatM1D &qData2, const FloatS& sampleRate2, const UnsignedS &loop2, const StringS &syncRef = "");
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
        FloatM Measure(const ThorPortS &measurePort, const ThorMeasureTypeS &measType, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const FloatS &resBW = 1e+3, const UnsignedS &average = 1, RFDataModeS dataMode = RF_DATA_CALIBRATED, FloatM1D &timeDomain = UTL_VOID);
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
        FloatM1D MeasureUser(const ThorPortS &measurePort, const ThorMeasureTypeS &measType, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const FloatS &LOOffset, const FloatS &sampleRate, const UnsignedS &samples, const UnsignedS &average = 1, RFDataModeS dataMode = RF_DATA_CALIBRATED, const StringS &syncRef = "");
        //! Issue Trigger to Source and/or Capture RF Signal
        //! @param trigPin External Trigger Pin used to trigger Source and Measurement
        //! @param syncRef Reference to Sync Object
        void Start(const PinM &trigPin=UTL_VOID, const StringS &syncRef="");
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
        FloatM1D Measure1PortVector(const ThorPortS &thorPort, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const RFVectorResultTypeS &resultType, const FloatS &resBW = 1e+3, const UnsignedS &average = 1);
        //! Perform Two Ports Vector Measurement
        //! @param thorPort1 ThorRF Vector Port 1
        //! @param thorPort2 ThorRF Vector Port 2
        //! @param rfMeasureLevel RF Signal Measurement Level in dBm
        //! @param rfFreq RF Signal Measurement Frequency in Hz
        //! @param resultType Return Type of Vector Measurement: RF_VECTOR_CARTESIAN, RF_VECTOR_LOG_POLAR or RF_VECTOR_POLAR
        //! @param resBW Measurement Resolution Bandwidth in Hz
        //! @param average Number of averaging used in measurement
        //! @return Array of 8 Values Containing Two Ports Vector Measurement Data S11, S21, S12 and S22: {Re, Im, ...} for RF_VECTOR_CARTESIAN, {Mag(dB), Phase(deg), ...} for RF_VECTOR_LOG_POLAR or {Mag, Phase(deg), ...} for RF_VECTOR_POLAR
        FloatM1D Measure2PortsVector(const ThorPortS &thorPort1, const ThorPortS &thorPort2, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const RFVectorResultTypeS &resultType, const FloatS &resBW = 1e+3, const UnsignedS &average = 1);
        //! Clean Up Operation done after Triggered Source/Capture is completed.
        //! @param trigPin External Trigger Pin used to trigger Source and Measurement
        void CleanUp(const PinM &trigPin=UTL_VOID);
        //! Shutting Down Thor Module
        void ShutDown();

        // These functions are added to support DCV in SMC+
        void setOperationMode(OperationMode opMode, int encNum=0);
        OperationMode getOperationMode() const;
        const StringS & getCalFileBasePath() const;
        const SITE & getEnclosureSite() const;
        void setDcvCbitPins();
        void setDefaultPins();
        void setThorEnablePins(std::string const & pins);
        void setSrcHpPins(std::string const & pins);
        void setSrcLpPins(std::string const & pins);
        void setMeasAPins(std::string const & pins);
        void setMeasBPins(std::string const & pins);
        //! Returns the directory where THOR cal files are stored.  For diag use only.
        std::string getCalFilePath();
        //! Returns the Thor Interface Board Serial Number.
        std::string getThorTIBSerialNumber();
        //! Returns the Thor module Serial Number.
        std::string getThorSerialNumber(SITE site);
        const FloatS getHarm3CalFactor(SITE site, unsigned long rfFreqUnsigned, UnsignedS measurePortIndex);
        const FloatS getHarm2CalFactor(SITE site, unsigned long rfFreqUnsigned, UnsignedS measurePortIndex);
        bool isScalarCalFactorValid(unsigned long rfFreqUnsigned, UnsignedS portIndex, StringS calFactorType);

        //Check if a calfactor exists
        const bool checkHPRFCalfactorExist(unsigned int port, unsigned long frequency);
        const bool checkTRXCalfactorExist(unsigned int  port, unsigned long frequency);
        const bool checkRXCalfactorExists(unsigned int port, unsigned long frequency);
        const bool checkHPRFPACalfactorExists(unsigned int port, unsigned long frequency);
        const bool checkHPRFPINCalfactorExists(unsigned int Port, unsigned long frequency);
        const bool checkHPRFH2CalfactorExists(unsigned int Port, unsigned long frequency);
        const bool checkHPRFH3CalfactorExists(unsigned int Port, unsigned long frequency);
        const bool checkHPRFOnePortCalfactorExists(unsigned int port, unsigned long frequency); 
        const bool checkTRXOnePortCalfactorExists(unsigned int port, unsigned long frequency);
        const bool checkHPRF_TRX_TwoPortsCalfactorExists(unsigned int port1 , unsigned int port2, unsigned long frequency);
        const bool checkTRX_HPRF_TwoPortsCalfactorExists(unsigned int port1,unsigned int port2, unsigned long frequency);
};

}; // namespace LTXC
