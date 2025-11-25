#ifndef _DET_CALF_H_
#define _DET_CALF_H_

#include <map>
#include <vector>
#include <string>

#define CAL_OK 0
#define CAL_FILE_ERROR -1
#define JAMES_DEBUG if(0)


//Flags
#define ENTRY_NONE 0x00
#define ENTRY_RMS 0xAA
#define ENTRY_SRC 0XAB
#define ENTRY_FE_SRC_DSA 0xAC
#define ENTRY_RX 0xAD
#define ENTRY_IF 0xAE
#define ENTRY_IF_FLAT_65MHZ 0xAF
#define ENTRY_IF_FLAT_200MHZ 0xB0
#define ENTRY_GENERATOR_ID 0xB1
#define ENTRY_BOARD_INFO    0xB2
#define ENTRY_START_TIME 0xB3
#define ENTRY_STOP_TIME 0xB4
#define ENTRY_DIG_DC_IF 0xB5
#define ENTRY_DMM_ID 0xB6
#define ENTRY_AWG_ADC 0xB7
#define ENTRY_AWG_DAC_CAL 0xB8
#define ENTRY_MOD_DC_NULL 0xB9
#define ENTRY_MOD_FACTORS 0xBA
#define ENTRY_TEMPERATURE 0xBC
#define ENTRY_VERSION 0xBD
#define ENTRY_LJC 0xBE
#define ENTRY_DIG_BB 0xBF
#define ENTRY_SRC_FILT_BYPASS 0xC0
#define ENTRY_AWG_GAIN_POLY 0xC1
#define ENTRY_SRC_MAX_POUT_DSA 0xC2     //15 Jan 2014
#define ENTRY_MOD_PATH_POINTS 0xC3      //16 Jan 2014
#define ENTRY_SRC_PATH_POINTS 0xC4      //16 Jan 2014


#define CALVERSION 4    //Version of the calibration program

#define NH_CAL_FACTOR_OK 0
#define NH_CAL_FACTOR_EXTRAPOLATING 1
#define NH_CAL_FACTOR_INTERPOLATING 2

#define NH_DEFAULT_CAL_TEMP           -99.9
//ERROR codes for driver
#define NH_BAD_KEY                    0xffffffff
#define NH_BAD_CAL_FACTOR_D           99999997.00
#define NH_BAD_CAL_FACTOR_I           -1
#define NH_BAD_CAL_FACTOR_U           0xffffffff
#define NH_INVALID_CAL_FACTOR_FREQ    -2

//Valuse used in driver for simulator
#define NH_DEFAULT_SRC_CAL_FACTOR     0.0
#define NH_DEFAULT_SRC_FE_CAL_FACTOR  0x00000000
#define NH_DEFAULT_RECV_CAL_FACTOR    0.0

//Define size in bytes for each variable type used. 
#define SIZE_BYTES_ULONG 4
#define SIZE_BYTES_UCHAR 1
#define SIZE_BYTES_DOUBLE 8
#define SIZE_BYTES_FLOAT 4



enum NH_BOARD_TYPE{NH_BASEBOARD=0, NH_SYNTHESIZER, NH_SOURCE, NH_FEM, NH_DIG, NH_AWG, NH_UNIT,NH_LED, NH_NO_BOARD};
enum NH_FREQUENCY_CAL_BANDS{NH_FM_BAND=0, NH_300_440_BAND, NH_470_920_BAND, NH_1p2_1p6_BAND, NH_2p1_2p5_BAND, NH_4p2_6_BAND, NH_NUM_BANDS};
 

enum GainPath {NH_GAIN_GAIN=3, NH_THRU_GAIN=2, NH_GAIN_THRU=1, NH_THRU_THRU=0};
class bob
{public:
  bob();
  ~bob();
};

typedef struct
{
    double freqHigh;
    double freqLow;
}FrequencyPair;


class CalSupport
{
public:
    CalSupport();
    ~CalSupport();


    //Output is Offset[0], Gain[1]
    void LeastSquaresFit (const std::vector<double> &y_values, const std::vector<double> &x_values, double &slope, double &intercept );

    void LeastSquaresFit (const std::vector<double> &y_values, const std::vector<double> &x_values, double * res );
    void LeastSquaresFit ( std::map<double, double> &map_values, double * res );

    void PolyFit(const std::vector<double> &yValues, const std::vector<double> &xValues, const unsigned &numCoeffs, std::vector<double> &coefficients);    
    double PolyValue(const std::vector<double> &coefficients, const double &xValue);
      



    unsigned long WriteUChar(FILE *thefile, const unsigned char  value);
    unsigned long WriteULong(FILE *thefile, const unsigned long  value);
    unsigned long WriteFloatVector(FILE *thefile, const std::vector<float> &value);
    unsigned long WriteDouble(FILE *thefile, const double  value);
    unsigned long WriteString(FILE *thefile, const std::string value);
    
    
    long ReadUChar(FILE *thefile, unsigned char &value);
    long ReadULong(FILE *thefile, unsigned long &value);
    long ReadDouble(FILE *thefile,double &value);
    long ReadString(FILE *thefile, unsigned numchars, std::string &value);
    

    double ScalarLinearInterpolate(const double &x, const double &x_before, const double &x_after, const double &y_before, const double &y_after);
    
    
   // bool ValidCalFrequency(const double &freq);
 //   unsigned FreqToSrcPath(const double &freq);
    bool ValidFreqCheck(const double &frequency, const std::vector<FrequencyPair>  &validCalFrequencyLimits);
    std::vector<FrequencyPair> defaultValidFreqPairs;

};


//Going to have one of these per frequency
class DetectorCalfactor:public CalSupport
{
public:
    DetectorCalfactor();
    ~DetectorCalfactor();

    void AddCalpoint(  double detectorVoltage,   double dBmValue, double delta=0.0);
    void SetDeltaValue(double delta) {
        loopbackdelta=delta;
    };
    double GetDbmValue(const double &detectorVoltage);
    double GetDeltaValue() {
        return(loopbackdelta);
    };
    void Clear() {
        voltage_to_dbm_map.clear();
    };

    unsigned long GetNumVoltages() {
        return(voltage_to_dbm_map.size());
    };
    void GetVoltageAndDbmAtIndex(unsigned long idx, double &voltage, double &dbm);

    unsigned long  WriteCalfactorToFile(FILE *thefile, const double freq);
    int WriteDebugToFile(FILE *thefile, const double freq);
    


private:

    std::map<double, double>voltage_to_dbm_map;	//maps a voltage to calibrated dbm value

    double loopbackdelta;
    double slope, intercept;

    void UpdateSlopeIntercept();
    int GetInterpolationPairs(const double voltage, double &dbm_before, double &dbm_after, double &voltage_before, double &voltage_after);


   

};

class DetectorCaltable:public CalSupport
{
public:
    DetectorCaltable();
    ~DetectorCaltable();
    
    unsigned long WriteToFile(FILE *thefile);
    int  WriteDebugToFile(FILE *thefile);
    long ReadFromFile(FILE *thefile, unsigned long entrySize);

    void AddCalpoint(  double frequency,  double detectorVoltage,   double dBmValue, double delta);

  
    
    unsigned long GetNumFreqs() {
        return(freq_to_index_map.size());
    };

   
    
    void SetPortNumber(const unsigned char &tport){port=tport;};
    unsigned char GetPortNumber(){return(port);};


private:

    std::vector<DetectorCalfactor>table;

    std::map<double, unsigned long>freq_to_index_map;
    void AddCalfactor( double frequency, DetectorCalfactor calf );
    int GetIndexValue(const double frequency,
                      std::map<double, unsigned long> &themap,
                      unsigned long &index_before,
                      unsigned long &index_after,
                      double &freq_before,
                      double &freq_after);

    float ScalarLinearInterpolate(const double &x,
                                  const double &x_before,
                                  const double &x_after,
                                  const float &y_before,
                                  const float &y_after) ;
                                  
                                  
    unsigned char port;


};

class Dsa3Caltable:public CalSupport
{
public:
    Dsa3Caltable();
    ~Dsa3Caltable();

    void Clear();

    void AddCalfactor(double frequency, unsigned dsavalue, double dbmvalue);
    unsigned GetDsaValue(double frequency, double dbmvalue, int &statusCode);
    
    double GetDbValue(double frequency, unsigned dsavalue); //returns the atten value for a particular dsasetting and freq. Does not interpolate

    double GetDsaError(double frequency, double dbmvalue);

    unsigned long GetNumFreqs() {
        return(freq_to_dsa_map.size());
    };


    std::map<double, std::vector<double> > freq_to_dsa_map;




};


//This is always relative to one of the ports
class SourceCaltable:public CalSupport
{

public:
    SourceCaltable();
    ~SourceCaltable();

    unsigned long  WriteToFile(FILE *thefile);
    long ReadSourceFromFile(FILE *thefile, unsigned long entrySize);
    long ReadFeDsaFromFile(FILE *thefile, unsigned long entrySize);
    long ReadFilterBypassDeltaFromFile(FILE *thefile);
    long ReadMinDsa1FromFile(FILE *thefile, unsigned long entrySize);
    long ReadPathSwitchPointsFromFile(FILE *thefile, const unsigned long &entrySize);

    //Range Key is as follows
    //Path    DSA2  DSA1
    //[15-14][13-7][6-0]
    //Path is:
    // 00 = THRU
    // 01 = THRU_GAIN
    // 10 = GAIN_THRU
    // 11 = GAIN_GAIN
    void AddCalfactor(double frequency, unsigned long range_key, double calfactor);
    double GetCalfactor(double frequency, unsigned long range_key, int &statusCode);

    //portnum is 1,2,3,4
    void AddFeDsaCalfactor(unsigned portnum, double freq, double dsaval, double calfactor);
    unsigned GetFeDsaCalfactor(unsigned portnum, double freq, double dbmval, int &statusCode);

    void ClearTable();
    int ReadCalfactors(std::string filepathname);
    

    void SetFilterBypassDelta(const double &delta){filterBypassDelta=delta;};
    double GetFilterBypassDelta(){return(filterBypassDelta);};

    unsigned long MakeRangeKey( GainPath path,double dsa1value, double dsa2value);



    //Minimum allowed DSA1 values at max output power
    void SetMinDsa1Table(const double &startFreq, const double &stepFreq, float *dataArray, const unsigned &nelements); 
    void ClearMinDsa1Table();
    double GetMinDsa1Value(const double &frequency);
    
    double GetMinDsa1StartFreq(){return(maxPoutDsa1StartFreq);};
    double GetMinDsa1StepFreq(){return(maxPoutDsa1StepFreq);};
    
    unsigned long GetMinDsa1TableSize(){return(maxPoutDsa1.size());};
    
    
    //15 Jan 2014, Source Path Switch Points
    void AddPathSwitchPoint(const double &switchFrequency);
    void ClearPathSwitchPoints();
    unsigned FrequencyToPath(const double &frequency);
    
    void SetValidCalFreqLimits(const std::vector<FrequencyPair> &pairs);
    void ClearValidCalFreqLimit(){validCalFrequencyLimits.clear();};
    bool IsValidCalFreq(const double &frequency);


private:
    std::map<double, std::map<unsigned long, double> > calfactor_map;

    int GetValue(const double frequency, unsigned long range_key,
                 double &value_before,
                 double &value_after,
                 double &freq_before,
                 double &freq_after);


    std::vector<Dsa3Caltable> dsa3table;    //across ports
    double filterBypassDelta; //CW power delta when bypassing the baseband 50MHz filter;
    
    double maxPoutDsa1StartFreq;
    double maxPoutDsa1StepFreq;
    std::vector<double> maxPoutDsa1;
    
    std::vector<double> srcPathSwitchPoints;
    std::vector<FrequencyPair> validCalFrequencyLimits;
    
    
};

//////////////////////////////////////////////////////////////////////////
//
//Digitizer Stuff
//
//////////////////////////////////////////////////////////////////////////
typedef struct
{
    double oDacGain;
    double oDacIntercept;
    
    double oDacGainCodePerVolt;
    double oDacNullCode;

    double pathGain;
    double pathOffset;
    
}DigBBCalfactors;

typedef struct
{

    DigBBCalfactors calfs[2]; //Hiz = 1, loz = 0


}DigBBCalfactorsLoHiz;


class DigCalTable: private CalSupport
{
public:
    DigCalTable();
    ~DigCalTable();
    
    unsigned long WriteToFile(FILE* thefile);
    
    //Channels are 0, 1, 2, 3
    void SetIfPathDcNull(const unsigned digChannel, const unsigned dcNullCode);
    unsigned GetIfPathDcNull(const unsigned digChannel);
    void SetBBCalfactor(const unsigned digChannel, const unsigned gainPath, const unsigned impedance, const DigBBCalfactors calfactors);
    int GetBBCalfactor(const unsigned digChannel, const unsigned gainPath, const unsigned impedance, DigBBCalfactors &calf);
   
    long ReadIfDcNullFromFile(FILE* thefile);
    unsigned long WriteIfDcNullToFile(FILE* thefile);
    
    long ReadBBFromFile(FILE *thefile, unsigned long ENTRY_SIZE);
    unsigned long WriteBBToFile(FILE *thefile);   
    
private:
    std::vector<unsigned> IfPathDcNullCode;
    std::map<unsigned, std::vector< DigBBCalfactorsLoHiz > > BBCalfactorMap;



};
class AwgCalTable: private CalSupport
{
public:
    AwgCalTable();
    ~AwgCalTable();
    
    unsigned long WriteToFile(FILE* thefile);
    
    
    /////////////////////////////////////////////////////
    //Calfactors for the internal ADC on the AWG board
    //used for calibration and diag purposes
    ////////////////////////////////////////////////////
    void SetCalAdcSlope(const double &slope){calAdcSlope=slope;};
    double GetCalAdcSlope(){return(calAdcSlope);};
    
    void SetCalAdcIntercept(const double &slope){calAdcIntercept=slope;};
    double GetCalAdcIntercept(){return(calAdcIntercept);};
 
    
    long ReadCalAdcFromFile(FILE *thefile);
    long ReadCalDacFactorsFromFile(FILE *thefile);
    long ReadDacCurrentFactorsFromFile(FILE *thefile);
     
    ////////////////////////////////////////////////////
    //Functions for calibration factors of the AWG itself
    /////////////////////////////////////////////////////
    //chan = 0 = DAC_I
    //chan = 1 = DAC_Q
    //chan = 2 = DAC_I_CORR
    //chan = 3 = DAC_Q_CORR
     void SetCalFactors(unsigned chan, const double &mDacOffsetSlope, const double &mDacOffsetIntercept, 
                                        const double &mDacAmpSlope   , const double &mDacAmpIntercept, 
                                        const double &oDacSlopez,        const double &oDacInterceptz);
 
    void GetCalFactors(unsigned chan,  double &mDacOffsetSlope,   double &mDacOffsetIntercept, 
                                         double &mDacAmpSlope   ,  double &mDacAmpIntercept, 
                                          double &oDacSlopez,         double &oDacInterceptz);
 
 
    void SetCurrentDacCoefficients(unsigned chan, const std::vector<double> &coefficients);
    void GetCurrentDacCoefficients(unsigned chan, std::vector<double> &coefficients);
    
      
    
private:

    //Slope and intercept of the internal ADC
    double calAdcSlope;
    double calAdcIntercept;
    
    unsigned long WriteCalAdcToFile(FILE *thefile);
    
    //AWG calfactors 
    double mDacOffsetFactorSlope[4];
    double mDacOffsetFactorIntercept[4];

    double mDacAmplitudeFactorSlope[4];
    double mDacAmplitudeFactorIntercept[4];

    double oDacSlope[4];
    double oDacIntercept[4];
    
    unsigned long WriteCalDacFactorsToFile(FILE *thefile);
    unsigned long WriteDacCurrentFactorsToFile(FILE *thefile);


    std::vector<double> currentDacCoefficients[4];


};

class IfResponse : public CalSupport
{

public:
    IfResponse();
    ~IfResponse();
    
    void SetTableParameters(const double &fStart, const double &fStop, const double &fStep);
    double GetFreqStep(){return(freqStepSz);};
    double GetFreqStart(){return(freqStart);};
    double GetFreqStop(){return(freqStop);};
    
    void ClearTable();
    
    void AddCalfactor(const double &frequency, const double &calfactor);
    int GetCalfactor(const double &frequency,  double &calfactor);
    
    unsigned long GetTableSize(){return(freqResponse.size());};
    
    IfResponse*  GetPtr();
    
    
private:
    double freqStepSz; //Frequency spacing of the calfactors
    double freqStart;
    double freqStop;
    
    void GetTableIndex(const double &freq, int &idxBefore, int &idxAfter);
    
    std::vector<double> freqResponse;




};


class ReceiveCalTable: public CalSupport
{
public:
    ReceiveCalTable();
    ~ReceiveCalTable();
    
    void SetPortNumber(unsigned portNum){portNumber=portNum;};
    unsigned GetPortNumber(){return(portNumber);};

    void AddCalfactor(double frequency, unsigned long key, double calfactor);
    double GetCalfactor(double frequency, unsigned long key, int &statusCode);

    void ClearTable() {
        calfactor_map.clear();
        if_calfactor_map.clear();
        ifResponse65MHz.clear();
        ifResponse200MHz.clear();
        ifResponse65MHz.resize(NH_NUM_BANDS);
        ifResponse200MHz.resize(NH_NUM_BANDS);
    };

   // int WriteCalfactors(std::string filepathname);      //GO AWAY
   // int ReadCalfactors(std::string filepathname);       //GO AWAY
    
    int  WriteToFile(FILE *calfile);
    long ReadRxEntryFromFile(FILE *thefile, unsigned long entryLength);
    long ReadIfDsaEntryFromFile(FILE *thefile, unsigned long entryLength);
    long ReadIfFlatnessEntryFromFile(FILE *thefile, unsigned long entryLength, bool MHZ65FILTER);

    ///////////////////////////////////////////////////////////////////
    //IF DSA calfactors
    //////////////////////////////////////////////////////////////////
    void AddIfCalfactor  (unsigned long key, double calfactor); 
    double GetIfCalfactor(unsigned long key);
    
    //////////////////////////////////////////////
    //IF Flatness calfactors
    //////////////////////////////////////////////
    IfResponse* GetIf65MHzResponsePointer(const double frequency);
    IfResponse* GetIf65MHzResponsePointer(const NH_FREQUENCY_CAL_BANDS &band);
    IfResponse* GetIf200MHzResponsePointer(const double frequency);
    IfResponse* GetIf200MHzResponsePointer(const NH_FREQUENCY_CAL_BANDS &band);
    
    
    
    /////////////////////////////////////
    //General Purpose
    ////////////////////////////////////
    NH_FREQUENCY_CAL_BANDS GetCalibrationBand(const double frequency);
    
    void SetValidCalFreqLimits(const std::vector<FrequencyPair> &pairs);
    void ClearValidCalFreqLimit(){validCalFrequencyLimits.clear();};
    bool IsValidCalFreq(const double &frequency);



public:
  unsigned long MakeRxKey(GainPath path, double rxdsavalue);
  unsigned long MakeIfKey(  double ifdsavalue);
private:
  unsigned long MakeKey(GainPath path, double  dsavalue, bool ifcalfactor);


private:

    //Non-IF calfactors. 
    std::map<double, std::map<unsigned long, double> > calfactor_map;
   // int GetValue(std::map<double, std::map<unsigned long, double> > c_map,const double frequency, unsigned long range_key,
    int GetValue(const double frequency, unsigned long range_key,
                 double &value_before,
                 double &value_after,
                 double &freq_before,
                 double &freq_after);

    //std::map<double, std::map<unsigned long, double> > if_calfactor_map;
    //Map of the IF DSA calfactors at a single frequency (2.45GHz)
    std::map<unsigned long, double> if_calfactor_map; //These are the DSA settings
    
    unsigned char portNumber;
    
    
    std::vector<IfResponse> ifResponse65MHz;
    std::vector<IfResponse> ifResponse200MHz;
    
    
    std::vector<FrequencyPair> validCalFrequencyLimits;
    
};

class NhBoardInfo: private CalSupport
{
    public:
        NhBoardInfo();
        ~NhBoardInfo(){};
        
        unsigned long WriteToFile(FILE *thefile);
        long          ReadFromFile(FILE *thefile);
        
        

        std::string PartNum;
        std::string SerialNum;
        std::string Revision;
        
        NH_BOARD_TYPE bType;
        
        

};

typedef struct
{
    double inull;
    double qnull;
}DcNull;

typedef struct
{
    double gainImbalance;
    double quadPhaseError;
    double iqSkew;
    
    double gainImbalanceBypass;
    double quadPhaseErrorBypass;
    double iqSkewBypass;
     
}ModCalfactor;

typedef struct
{
    double slope;
    double intercept;
}LjcCalfactor;

class ModulationCalTable: private CalSupport
{

    public:
        ModulationCalTable();
        ~ModulationCalTable();
        
        
        unsigned long WriteToFile(FILE *thefile);
        long ReadDcNullFromFile(FILE *thefile, const unsigned long &entrySize);
        long ReadModFactorsFromFile(FILE *thefile, const unsigned long &entrySize);
        long ReadPathSwitchPointsFromFile(FILE *thefile, const unsigned long &entrySize);
 
        void SetDcNullFiltBypassOffset(const DcNull &dcNullOffset);
        void SetDcNull(const double &freq, const DcNull &dcNullParams);
        DcNull GetDcNull(const double &freq,const bool &filterBypass, int &statusCode);
        void ClearDcNull();
        
        
        void SetModCalfactor(const double &freq, const ModCalfactor &calf);
        ModCalfactor GetModCalfactor(const double &freq, int &statusCode);
        
        void  SetAvgIqSkew(const double &skewSeconds, const bool &filterBypass);
        void ComputeAverageIqSkew();    //Averages all of the IQ skew values across all frequencies
        double GetAvgIqSkew(const bool &filterBypass);
        
        void AddPathSwitchPoint(const double &switchFrequency);
        void ClearPathSwitchPoints();
        unsigned FrequencyToPath(const double &frequency);
        
        
    private:
        DcNull  filterBypassNullOffset; //Offsets in DC null due to bypassing the filter
        std::map<double, DcNull> dcNullFactors;
        unsigned long WriteDcNullFactorsToFile(FILE *thefile);
        
        std::map<double, ModCalfactor> modulationCalFactors;
        unsigned long WriteModFactorsToFile(FILE *thefile);
         
        double averageIqSkew[2]; //[0] = 50MHz filter, [1] = Bypass filter
        
        std::vector<double> pathSwitchPoints; //15 Jan 2014
        unsigned long WritePathSwitchPointsToFile(FILE *thefile);
        
};

class NightHawkCalTable: public CalSupport
{

    public:
        NightHawkCalTable();
        ~NightHawkCalTable();
        
        int ReadFromFile(std::string filepathname);
        int WriteToFile(std::string filepathname);
        
        void ClearReceiverCalfactors();
        
        
        void SetCalGeneratorIdString(std::string id){calGeneratorIdString=id;};
        std::string GetCalGeneratorIdString(){return(calGeneratorIdString);};
        
        void SetDmmIdString(std::string id){calDmmIdString=id;};
        std::string GetDmmIdString(){return(calDmmIdString);};
        
         
        
        ///////////////////////////////////////////////////////////
        //Instrument Serial Numbers, Part Numbers, Revisions, etc, etc
        //////////////////////////////////////////////////////////
        void SetBaseboardInfo(  const std::string &partNum, const std::string &serialNum, const std::string &revision);
        void SetSourceInfo   (  const std::string &partNum, const std::string &serialNum, const std::string &revision);
        void SetReceiveInfo  (  const std::string &partNum, const std::string &serialNum, const std::string &revision);
        void SetSynthesizerInfo(const std::string &partNum, const std::string &serialNum, const std::string &revision);      
        void SetDigitizerInfo(  const std::string &partNum, const std::string &serialNum, const std::string &revision);
        void SetUnitInfo(const std::string &partNum, const std::string &serialNum, const std::string &revision);
        void SetLedInfo(const std::string &partNum, const std::string &serialNum, const std::string &revision);
        void SetAwgInfo(const std::string &partNum, const std::string &serialNum, const std::string &revision);
        
        void GetBaseboardInfo(  std::string &partNum,   std::string &serialNum,   std::string &revision);
        void GetSourceInfo(     std::string &partNum,   std::string &serialNum,   std::string &revision);
        void GetReceiveInfo(    std::string &partNum,   std::string &serialNum,   std::string &revision);
        void GetSynthesizerInfo(std::string &partNum,   std::string &serialNum,   std::string &revision);      
        void GetDigitizerInfo(  std::string &partNum,   std::string &serialNum,   std::string &revision);
        void GetUnitInfo(  std::string &partNum,   std::string &serialNum,   std::string &revision);
        void GetLedInfo(  std::string &partNum,   std::string &serialNum,   std::string &revision);
        void GetAwgInfo(  std::string &partNum,   std::string &serialNum,   std::string &revision);

        void SetTemperature(const double &tempC){TemperatureC = tempC;};
        double GetTemperature(){return(TemperatureC);};
        
        unsigned GetCalTableVersion(){return(TableVersion);};
        unsigned GetCalFileVersion(){return(FileVersion);};
        
        /////////////////////////////////////////////////
        //Time info
        /////////////////////////////////////////////////
        void SetStartTime();
        time_t GetStartTime();
        std::string GetStartDateTime();
        void SetStopTime();
        time_t GetStopTime();
        std::string GetStopDateTime();
        
        ///////////////////////////////////////////////
        //Receiver Calibration Table
        //Receiver[0] = Port 1
        //Receiver[1] = Port 2 ... etc
        ///////////////////////////////////////////////
        std::vector<ReceiveCalTable> Receiver;
        
        
        //////////////////////////////////////////////
        //Digitizer Calibration Table
        /////////////////////////////////////////////
        DigCalTable Digitizer;
        
        
        
        //////////////////////////////////////////////
        //AWG Calibration Table
        //////////////////////////////////////////////
        AwgCalTable Awg;
        
        
        /////////////////////////////////////////////
        //Modulation Cal Table
        /////////////////////////////////////////////
        ModulationCalTable Mod;
        
        
        ///////////////////////////////////////////////
        //Source Calibration Table
        //////////////////////////////////////////////
        SourceCaltable Source;     
        
        //////////////////////////////////////////////
        //RMS Detectors in the front end module
        //Detectors[0] = Port 1 ....
        //////////////////////////////////////////////
        std::vector<DetectorCaltable> Detectors;
        
        //////////////////////////////////////////////
        //LJC Calfactors
        //
        //////////////////////////////////////////////
        void SetLjcTableParameters(const double &startFreq, const double &stopFreq, const double &stepFreq);
        void SetLjcCalfactor(const double &freq, const double &slope, const double &intercept);
        int GetLjcCalfactor(const double &freq, LjcCalfactor &calf);
        void ClearLjcTable();
        
                
        
        
        std::vector<double> BuildFreqList();
        std::vector<double> BuildFreqList(bool BandFM, bool Band300_440, bool Band470_920, bool Band1p2_1p6, bool Band2p1_2p5, bool Band4p2_6 , bool reducedlistfordebug=false, bool cellularlist=true);

        
        
     private:
        std::string calGeneratorIdString;
        unsigned long WriteGenIdToFile(FILE *thefile);
        
        std::string calDmmIdString;
        unsigned long WriteDmmIdToFile(FILE *thefile);
        
        //Comon function for writing "one line" id strings
        unsigned long WriteIdString(FILE *thefile, const std::string &id);
        
        
        /////////////
        //Time Info
        /////////////
        time_t startTime;
        time_t stopTime;
        unsigned long WriteStartTimeToFile(FILE *thefile);
        unsigned long WriteStopTimeToFile(FILE *thefile);
        long          ReadTimeFromFile(FILE *thefile, time_t &theTime);
        
        
        ////////////////////
        //Board Info
        ////////////////////   
        NhBoardInfo BaseboardInfo;
        NhBoardInfo SynthesizerInfo;
        NhBoardInfo SourceInfo;
        NhBoardInfo ReceiveInfo;
        NhBoardInfo DigitizerInfo;
        NhBoardInfo AwgInfo;    //new
        NhBoardInfo UnitInfo;   //new
        NhBoardInfo LedInfo;    //new

        ////////////////////
        //Temperature Info
        ////////////////////
        double TemperatureC;
        unsigned long WriteTemperatureToFile(FILE *thefile);
        
        ////////////////////
        //Version Info
        ///////////////////
        unsigned char TableVersion;  //Version of the current caltable
        unsigned char FileVersion;   //Version of the caltable used when writing the file
        
        unsigned long WriteVersionToFile(FILE *thefile);
        
        
        void SetFrequencyLimitsBasedOnVersion();

        /////////////////////////////////
        //Low Jitter Clock Calfactors
        ////////////////////////////////
        double ljcStartFreq;
        double ljcStopFreq;
        double ljcStepFreq;
        void GetLjcTableIndex(const double &freq, int &idxBefore, int &idxAfter);
        std::vector<LjcCalfactor> ljcCalfactors;
        
        unsigned long WriteLjcToFile (FILE *thefile);
        long ReadLjcFromFile(FILE *thefile, const   long &entrySizeBytes);
};




#endif

