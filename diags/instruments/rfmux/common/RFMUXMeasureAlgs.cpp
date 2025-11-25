/*
 * @file RFMUXMeasureAlgs.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2024, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          02/17/2024           Created.
 *
 */

#include "RFMUXMeasureAlgs.h"
#include "DCVBase.h"
#include <cmath>

using namespace std;
using namespace DCV;

const int UNSUPPORTED_LEVEL = -200;


struct MeasSetup {
    int     filterComboNum;
    double  loOffset;
    RF_FILTER_TYPE ifFilterType;
    double  ifFilterFreq;
    double  msbFilterFreq;
    double  diplexerFreq;
    double converterRate;
    unsigned decimation;
    unsigned samples;
};

static const MeasSetup measSetups[] = {
    // 10kHz RBW
#if 1
    // Agrees with ADC Frequencies in currently released Cals
    //FC   LO Offs   IF Filt Type    IF Filt Freq MSB Frq Diplex  ADC Fs   Deci Samps
    { 17,    4.8e6, RF_FILTER_LOW_PASS,    50e6,  900e6,    7e6, 2.4576e9, 1024, 240 },
    {  9,  288.0e6, RF_FILTER_LOW_PASS,  1000e6,  900e6,  400e6, 2.3040e9, 1536, 150 },
    { 10,  570.0e6, RF_FILTER_LOW_PASS,  1000e6,  900e6,  800e6, 2.4576e9, 1024, 240 },
    { 13, 1843.2e6, RF_FILTER_HIGH_PASS, 1000e6, 2400e6, 3200e6, 2.4576e9, 1024, 240 }, // Samples must be a multiple of 3
/*
    // "standard" sample sizes and decimations
    { 17,    4.8e6, RF_FILTER_LOW_PASS,    50e6,  900e6,    7e6, 2.4576e9,  256,    960 },
    {  9,  288.0e6, RF_FILTER_LOW_PASS,  1000e6,  900e6,  400e6, 2.3040e9,   96,   2400 },
    { 10,  570.0e6, RF_FILTER_LOW_PASS,  1000e6,  900e6,  800e6, 2.4576e9,  256,   3840 },
    { 13, 1843.2e6, RF_FILTER_HIGH_PASS, 1000e6, 2400e6, 3200e6, 2.4576e9,    2, 122880 }, // Samples must be a multiple of 3
*/
#else
    // Use standard 2.4576GHz
    //FC   LO Offs  IF Filt Type    IF Filt Freq MSB Frq Diplex  ADC Fs    Deci Samps
    { 17,    4.8e6, RF_FILTER_LOW_PASS,    50e6,  900e6,    7e6, 2.4576e9, 1024, 240 },
    {  9,  288.0e6, RF_FILTER_LOW_PASS,  1000e6,  900e6,  400e6, 2.4576e9, 1024, 240 },
    { 10,  570.0e6, RF_FILTER_LOW_PASS,  1000e6,  900e6,  800e6, 2.4576e9, 1024, 240 },
    { 13, 1843.2e6, RF_FILTER_HIGH_PASS, 1000e6, 2400e6, 3200e6, 2.4576e9, 1024, 240 }, // Samples must be a multiple of 3
#endif
};
static const int numMeasSetups(sizeof(measSetups)/sizeof(measSetups[0]));

const MeasSetup& findMeasSetup(int filterComboNum)
{
    int idx(0);
    for ( ; idx < numMeasSetups; ++idx)
        if (measSetups[idx].filterComboNum == filterComboNum)
            break;
    if (idx >= numMeasSetups) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RFMUXMeasureAlgs findMeasSetup(): Filter Combo not supported", UTL_VOID, NO_SITES,
                        "FilterComboNum", IntS(filterComboNum),
                        __FILE__, __LINE__);
        idx = 0;
    }

    return measSetups[idx];
}

void RFMUXMeasureCalUtilities::SetSource(const PinM &pin, FloatS level, FloatS frequency, RFPerformanceS perfMode, double settlingTime)
{
    RF.SetSource(pin, level, frequency, perfMode);   
    TIME.Wait(settlingTime);   
}


FloatM RFMUXMeasureCalUtilities::MeasureALBPowerSensorReading(const PinM &pin, FloatS level, FloatS frequency, int maxAverages)
{
        FloatM power = 0;
#if 0        
        NhPowerMeter meter;
        meter.MeasurePowerDbm(8e9, 0.0); //dummy read        
        power.SetPrecision(6);
        meter.MeasurePowerDbm(frequency, 0.0); //dummy read
        
        power = meter.MeasurePowerDbm(frequency, 0.0); //dummy read
#endif         

        
 #if 1      
        RF.MeasureAutoCalLoadBoardPower(pin, level, frequency, power, 0);
        RF.MeasureAutoCalLoadBoardPower(pin, level, frequency, power, 0);

        if ((double) power[SITE_1] < -90) RF.MeasureAutoCalLoadBoardPower(pin, level, frequency, power, 0);
        if ((double) power[SITE_1] < -90) RF.MeasureAutoCalLoadBoardPower(pin, level, frequency, power, 0);
        if ((double) power[SITE_1] < -90) power = NAN;
#endif  

        return power;  
}

void RFMUXMeasureCalUtilities::SetMeasure(const PinM &msrPin,  FloatS expectedLevel, FloatS frequency, double settlingTime, double numAvgs, RFPerformanceS perfMode, bool calMode, int filterComboNum, BoolS& usingInterpolation)
{
    const MeasSetup& ms(findMeasSetup(filterComboNum));

    RF.SetDigitizer(msrPin, FloatS(ms.converterRate), UnsignedS(ms.decimation), UnsignedS(ms.samples), FloatS(ms.msbFilterFreq), RF_HIGH_PRECISION, UnsignedS(numAvgs), RF_AVERAGE_UTP, UnsignedS(1), FloatM(ms.loOffset), RF_IF_FREQUENCY, FloatM(0.0));

    if (calMode)
        // equivalent to RF.SetMeasureUser() but checks for interpolation
        RFDIAG.SetMeasureUser(msrPin, UTL_VOID, RF_SCALAR, expectedLevel, frequency, ms.loOffset, ms.ifFilterType, ms.ifFilterFreq, ms.diplexerFreq, RF_IF_PATH_AUTO, 1, perfMode, usingInterpolation); 
    else
        RF.SetMeasureUser(    msrPin,           RF_SCALAR, expectedLevel, frequency, ms.loOffset, ms.ifFilterType, ms.ifFilterFreq, ms.diplexerFreq,                     perfMode);
    
    RF.Prepare();
    TIME.Wait(settlingTime);
}

FloatM RFMUXMeasureCalUtilities::ReadAutoCalLBFactors(const PinM& srcPin, const PinM& msrPin, FloatS frequency, bool calMode)
{
    FloatM1D albCalFac;
    RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, calMode ? RF_AUTOCAL_THRU_10DB : RF_AUTOCAL_THRU, frequency, albCalFac, UTL_VOID);

    FloatM1D S21Cartesian(2), S21Polar(2);
    FloatM S21LogMag;
    S21Cartesian.SetValue(0, albCalFac[2]);
    S21Cartesian.SetValue(1, albCalFac[3]);
    S21Polar 									= CONV.CartesianToPolar(S21Cartesian);
    S21LogMag 								= CONV.MagRatioTodB(S21Polar[0]);
    FloatM MeasureCalFact 							= 1*S21LogMag;
    
    return MeasureCalFact;
}

FloatM RFMUXMeasureCalUtilities::MeasureALBLoopbackReading(const PinM &msrPin, IntS measurePort, FloatS level, FloatS freq, FloatM& albGain, bool calMode, double& dutDSA, double& ifDSA, bool updateDSA)
{
   const unsigned short RFMUX_REFPORT_START = 24;
   // max # of modules per brick
   const unsigned short RFMUX_PORT_MODULES = 8;

    RF.StartMeasure(msrPin);
    RF.Wait(msrPin);  
   
    FloatM1D measurePwr;
    RF.ReadTimeDomain(msrPin,RF_DATA_RAW,measurePwr,UTL_VOID);
    // TODO Computing a full FFT and throwing away all but one bin (the DC bin which is just the average of the samples!) is very wasteful (slow)
    // If the bin is not zero see /vobs/idrivers/support_lib/rf/rf_math.cpp MATH::ComplexDFT() (MATH::DFT() if not using DDC)
    FloatM1D spctrum = MATH.ComplexPowerFFT(measurePwr);

    int ifBin = 0;
    FloatM spctrum2 = MATH.Log(10*spctrum[ifBin]) * 10; //dbm

   int portMod = measurePort % RFMUX_PORT_MODULES;
   IntS rdRefPort = RFMUX_REFPORT_START + (portMod == 0 ? RFMUX_PORT_MODULES : portMod);
   PinM rdRefPin;
   if (calMode)
   {
        if ((rdRefPort%2) == 1)
            rdRefPin = "Slot228_RF_"+rdRefPort.GetText();
        else
            rdRefPin = "Slot229_RF_"+rdRefPort.GetText();    
   }
   else
   {
        rdRefPin = msrPin;
   }

    FloatM rfCalFac(0.0);
    RF.ReadCalFactorsRF(rdRefPin, rfCalFac);
    FloatM loOffset = RF.GetMeasureLOOffset(rdRefPin);
    FloatM ifCalFac(0.0);
    RF.ReadCalFactorsIF(rdRefPin, MATH.Abs(loOffset), ifCalFac);

    spctrum2 += (rfCalFac + ifCalFac);   

    return spctrum2;
}

BoolM1D RFMUXMeasureCalUtilities::CheckForOverrange(const PinML &msrPins)
{
    // check overrangeM1D
    BoolM1D overrangeM1D, overrangeSimM1D(UTL_VOID);
    RF.ReadDigitizerOverrangeFlag(msrPins, overrangeM1D, overrangeSimM1D);
    if (overrangeM1D.AnyEqual(true))
    {
        int overRangeCount = 0;
        for(int i=0; i < overrangeM1D.GetSize(); ++i)
        {              
            if (overrangeM1D[i] == true )
                ++overRangeCount;
        }
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Digitizer Overrange", msrPins, NO_SITES, "OverRangeCount", FloatS(overRangeCount), __FILE__, __LINE__);
    } 

    return(overrangeM1D);
}

void RFMUXMeasureCalUtilities::ConnectALB(const PinM &srcPin, double settlingTime, const PinM &msrPin)
{
   RF.ConnectAutoCalLoadBoard(srcPin, RF_AUTOCAL_POWER_SENSOR);
   TIME.Wait(settlingTime);
}

void RFMUXMeasureCalUtilities::ConnectLoopbackALB(const PinM &srcPin, const PinM &msrPin, double settlingTime, bool calMode)
{
    RF.ConnectAutoCalLoadBoard(srcPin, msrPin, calMode ? RF_AUTOCAL_THRU_10DB : RF_AUTOCAL_THRU);
    TIME.Wait(settlingTime);
}



MeasureDataTable::MeasureDataTable(unsigned int dataSize):m_dataSize(dataSize)
{
    m_inputMsrLevel = new double[dataSize];
    m_refMeasuredOuput = new double[dataSize];
    m_loopbackMeasuredOutput = new double[dataSize];
    m_measureCalFactor = new double[dataSize];
    m_measureLimits = new double[dataSize];
    m_measurePath = new int[dataSize];

    for (int index = 0; index < m_dataSize; index++)
    {
        m_inputMsrLevel[index] = UNSUPPORTED_LEVEL;
        m_refMeasuredOuput[index] = UNSUPPORTED_LEVEL;
        m_loopbackMeasuredOutput[index] = UNSUPPORTED_LEVEL;
        m_measureCalFactor[index] = UNSUPPORTED_LEVEL;
        m_measureLimits[index] = UNSUPPORTED_LEVEL;
        m_measurePath[index] = UNSUPPORTED_LEVEL;
    }
}

MeasureDataTable::~MeasureDataTable()
{
    delete [] m_inputMsrLevel;
    delete [] m_refMeasuredOuput;
    delete [] m_loopbackMeasuredOutput;
    delete [] m_measureCalFactor;
    delete [] m_measureLimits;
    delete [] m_measurePath;

}

void MeasureDataTable::SetInputMsrLevel(const std::vector<double>& msrLevels)
{
    for (int index = 0; index < m_dataSize; index++)
    {
        m_inputMsrLevel[index] = msrLevels[index];
    }
}

void MeasureDataTable::SetRefMeasuredLevels(const std::vector<double>& refLevels)
{
    for (int index = 0; index < m_dataSize; index++)
    {
        m_refMeasuredOuput[index] = refLevels[index];
    }
}

void MeasureDataTable::SetLoopbackMeasuredLevels(const std::vector<double>& loopbackResults)
{
    for (int index = 0; index < m_dataSize; index++)
    {
        m_loopbackMeasuredOutput[index] = loopbackResults[index];
    }
}

void MeasureDataTable::SetMeasureCalFactor(const std::vector<double>& sourceCalFactor)
{
    for (int index = 0; index < m_dataSize; index++)
    {
        m_measureCalFactor[index] = sourceCalFactor[index];
    }
}

void MeasureDataTable::SetMeasureLimits(const std::vector<double>& msrLimits)
{
    for (int index = 0; index < m_dataSize; index++)
    {
        m_measureLimits[index] = msrLimits[index];
    }
}

void MeasureDataTable::SetMsrPath(const std::vector<int>& msrPaths)
{
    for (int index = 0; index < m_dataSize; index++)
    {
        m_measurePath[index] = msrPaths[index];
    }
}
double* MeasureDataTable::GetInputMsrLevel()
{
    return m_inputMsrLevel;
}

double* MeasureDataTable::GetRefMeasuredLevels()
{
    return m_refMeasuredOuput;
}

double* MeasureDataTable::GetLoopbackMeasuredLevels()
{
    return m_loopbackMeasuredOutput;
}


double* MeasureDataTable::GetMeasureCalFactor()
{
    return m_measureCalFactor;
}


double* MeasureDataTable::GetMeasureLimits()
{
    return m_measureLimits;
}


int* MeasureDataTable::GetMeasurePath()
{
    return m_measurePath;
}

void MeasureDataTable::DumpInfo(std::ostream& os)
{
    os << "**********************" << std::endl;
        for (int index = 0; index < m_dataSize; index++)
        {
             os << "INPUT_MSR_LEVEL_INDEX_" << index << "=" << m_inputMsrLevel[index] << std::endl;
        }
        os << "**********************" << std::endl;
        os << "**********************" <<  std::endl;
        for (int index = 0; index < m_dataSize; index++)
        {
             os << "REF_OUTPUT_LEVEL_INDEX_" << index << "=" << m_refMeasuredOuput[index] << std::endl;
        }        
        os << "**********************" << std::endl;
        os << "**********************" << std::endl;
        for (int index = 0; index < m_dataSize; index++)
        {
             os << "LOOPBACK_OUTPUT_LEVEL_INDEX_" << index << "=" << m_loopbackMeasuredOutput[index] << std::endl;
        }          
        os << "**********************" << std::endl;
        os << "**********************" << std::endl;       
        for (int index = 0; index < m_dataSize; index++)
        {
             os << "MEASURE_CALFACTOR_INDEX_" << index << "=" << m_measureCalFactor[index] << std::endl;
        }        
       os << "**********************" << std::endl;
       os << "**********************" << std::endl;
       for (int index = 0; index < m_dataSize; index++)
       {
           os << "MEASURE_LIMITS_INDEX_" << index << "=" << m_measureLimits[index] << std::endl;
       }      
           
}

double RFMUXMeasureAlgs::GetSourceLevel(double freq, double msrLvl)
{
    double level;
    // Msr Paths 4 and 5 can handle max source power
    if (freq < 4e9)
        level = 6;
    else if (freq < 6e9)
        level = 5;
    else
        level = 2;

    if (level > msrLvl+10/*dB nom ALB loss*/) {

        // Levels which work for Msr Path 1
        if (freq <= 2e9)
            level = -22;
        else if (freq <= 5e9)
            level = -19;
        else if (freq <= 7e9)
            level = -12;
        else
            level = -6;
    }
    return level;
}


RFMUXMeasureAlgs::RFMUXMeasureAlgs(bool isCalMode, 
                                unsigned int dataSize,
                                bool debugEnabled,
                                RF_NOMINAL_CAL_FACTOR srcNominalMode,
                                RF_NOMINAL_CAL_FACTOR msrNominalMode):
                                m_isCalMode(isCalMode),
                                m_dataSize(dataSize),
                                m_debugEnabled(debugEnabled),
                                m_srcNominalMode(srcNominalMode),
                                m_msrNominalMode(msrNominalMode)
{
    m_filterComboNum = 9;
}

void RFMUXMeasureAlgs::CreateSourceSetup(const PinM &srcPin, const PinM &msrPin)
{
    // define/select src setup
    RF.DeleteSetup(m_measureSetupName);
    RF.DefineSetup(m_measureSetupName, srcPin, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.DefineSetup(m_measureSetupName, msrPin, RF_MEASURE);

    RF.ResolveSetup(m_measureSetupName);          
    RF.SelectSetup(m_measureSetupName);
}

void RFMUXMeasureAlgs::CreatePinNames(std::vector<int>& portList)
{
    for(int portNum : portList)
    {
        PinM pinName = StringS("Slot230_RF_") + FloatS(portNum);
        m_portNumToPinName[portNum] = pinName;
    }
}

void RFMUXMeasureAlgs::CreateLoopbackPinPairs(std::vector<int>& portList, std::vector<int>& PairList)
{
    int size = portList.size();
    for(int i = 0 ; i < size; i++)
    {
        PinM pinName = StringS("Slot230_RF_") + FloatS(PairList[i]);
        m_portNumToLoopbackPinName[portList[i]] = pinName;
    }
}

void RFMUXMeasureAlgs::InitializeDataTable(int portNum, double freq, bool splitMode)
{
    MeasureDataTable* lnrData = new MeasureDataTable(m_dataSize);
    m_LNR_Measurements[portNum][freq] = lnrData;
    
}

void RFMUXMeasureAlgs::SetInputMsrLevels(int portNum, double freq, bool isSNR, std::vector<double> inputMsrLevels)
{
    m_LNR_Measurements[portNum][freq]->SetInputMsrLevel(inputMsrLevels);
 
}

void RFMUXMeasureAlgs::SetMsrLimits(int portNum, double freq, bool isSNR, std::vector<double> msrLimits)
{
    m_LNR_Measurements[portNum][freq]->SetMeasureLimits(msrLimits);
 
}

void RFMUXMeasureAlgs::CleanupDataTable(std::map<int, std::map<double, MeasureDataTable*>>& measureTables)
{
    std::map<int ,std::map<double, MeasureDataTable*>>::iterator iter;
    for (iter = measureTables.begin(); iter != measureTables.end(); ++iter)
    {
        int port = iter->first;
        std::map<double, MeasureDataTable*>::iterator iter2;
        for (iter2 = iter->second.begin(); iter2 != iter->second.end(); ++iter2)
        {
            double freq = iter2->first;
             //cleanup the tables
             delete measureTables[port][freq];
        }
    }
    measureTables.clear();    
}


void RFMUXMeasureAlgs::CleanupDataTable()
{
    CleanupDataTable(m_LNR_Measurements);
}


void RFMUXMeasureAlgs::DumpInfo(std::ostream& os)
{
    if(!m_debugEnabled)
        return;
        
    std::map<int ,std::map<double, MeasureDataTable*>>::iterator iter;
    for (iter = m_LNR_Measurements.begin(); iter != m_LNR_Measurements.end(); ++iter)
    {
        int port_num = iter->first;
        std::map<double, MeasureDataTable*>::iterator iter2;
        for (iter2 = iter->second.begin(); iter2 != iter->second.end(); ++iter2)
        {
            double freq = iter2->first;

            os << "****************************" << std::endl
                << "MEASURE LINEARITY MODE" << std::endl
                << "PORT=" << port_num << " FREQ=" << freq << std::endl;

            iter2->second->DumpInfo(os);
        }
    }
}

void RFMUXMeasureAlgs::DatalogResults(int testID,
                                    const PinM &srcPin,
                                    int portNum,
                                    double result,
                                    double level,
                                    double freq,
                                    int srcPath,
                                    StringS testName, 
                                    double limit)
{

    StringS test_name = testName + "SrcChan_" + FloatS(portNum) + "_" + FloatS(freq/1e6) + "MHz_" + FloatS(level) + "dBm_Path_" + FloatS(srcPath) + "_FC" + IntS(m_filterComboNum);
    double lowLimit = -1; // this is calibrated source , so the source error will be smaller
    double highLimit = 1;
    double target = 0;


    m_pDatalogger->DLog(testID, 
                        srcPin, 
                        FloatS(result- level),
                        target, 
                        lowLimit,
                        highLimit,
                        DLOG_SCALE_NONE,
                        DLOG_UNIT_DB,
                        test_name,
                        3, 
                        STDF_RATIO_LINEAR);
    

}
void RFMUXMeasureAlgs::DatalogLoopbackResults(int testID,
                                            const PinM &msrPin,
                                            int src_portNum,
                                            double result,
                                            double level,
                                            double freq,
                                            int srcPath,
                                            StringS testName, 
                                            double limit)
{
    StringS test_name = testName + "SrcChan_" + FloatS(src_portNum) +  "_" + FloatS(freq/1e6) + "MHz_" + FloatS(level) + "dBm_Path_" + FloatS(srcPath) + "_FC" + IntS(m_filterComboNum);
    double lowLimit = -limit;
    double highLimit = limit;
    double target = 0;
    
    if(m_isCalMode)
    {
        lowLimit = limit - 6;
        highLimit = limit + 6;
        target = limit;        
    }
    
     FloatS dlogResult =  result;
     dlogResult.SetPrecision(2);

    m_pDatalogger->DLog(testID,
             msrPin,
             dlogResult,
             target,
             lowLimit,
             highLimit,
             DLOG_SCALE_NONE,
             DLOG_UNIT_DB,
             test_name,
             3,
             STDF_RATIO_LINEAR);    

}

void RFMUXMeasureAlgs::DoSourceRefMeasurement(int port_num,
                                            const std::map<int, std::map<double, MeasureDataTable*>>::iterator& iter,
                                            RFPerformanceS perfMode)
{
    unsigned int testID = 0;
    unsigned int refPSIndex = 1;    
    unsigned int freqMHzIndex;
    unsigned int perfModeIndex = perfMode == RF_PERFORMANCE_HIGH_LINEARITY ? 1 : 2;
    StringS mode_str = perfMode == RF_PERFORMANCE_HIGH_LINEARITY ? "LNR" : "SNR";
    
    PinM sourcePin = m_portNumToPinName[port_num];
    std::map<double, MeasureDataTable*>::iterator iter2;
    for (iter2 = iter->second.begin(); iter2 != iter->second.end(); ++iter2)
    {
        double freq = iter2->first;
        freqMHzIndex = (unsigned int)(freq / 1.0e6) - 1;
        
        double* msrLimits = iter2->second->GetMeasureLimits();
        double* inputMsrLevels = iter2->second->GetInputMsrLevel();

        double prevSrcLvl(UNSUPPORTED_LEVEL);
        vector<double> refMeasuredPower(m_dataSize, UNSUPPORTED_LEVEL);
        for (int index = 0; index < m_dataSize; index++)
        {
            double msrLvl = inputMsrLevels[index];
            double srcLvl = GetSourceLevel(freq, msrLvl);
            if (srcLvl == prevSrcLvl) {
                refMeasuredPower[index] = refMeasuredPower[index-1];
                continue;
            } else {
                RFMUXMeasureCalUtilities::SetSource(sourcePin, srcLvl, freq, perfMode, m_measureSettingTime);
                prevSrcLvl = srcLvl;
            }
            FloatM psReading = RFMUXMeasureCalUtilities::MeasureALBPowerSensorReading(sourcePin, srcLvl, freq, 1);

            refMeasuredPower[index] = psReading[SITE_1];
                
            testID = refPSIndex*1e2 + freqMHzIndex + perfModeIndex*1e5 + (index + 1)*1e6; 
                
            StringS testName;
            if (m_isCalMode)
                testName = "PortEXP_MsrCal_";
            else
                testName = "PortEXP_MsrVrf_";
            testName += mode_str + "_Ref_Sensor_" + IntS(index) + "_";
               
            double limit = msrLimits[index];
            DatalogResults(testID, sourcePin, port_num, psReading[SITE_1], srcLvl, freq, 1, testName, limit);
        }
 
        iter2->second->SetRefMeasuredLevels(refMeasuredPower);
    }

    RF.SetSource(sourcePin,-119, 8.5e9);
}

bool RFMUXMeasureAlgs::DoLoopbackMeasurement(int port_num,
                                            const std::map<int, std::map<double, MeasureDataTable*>>::iterator& iter,
                                            RFPerformanceS perfMode)
{
    bool taskPass(true);
    unsigned int testID = 0;
    unsigned int refPSIndex = 2;    
    unsigned int freqMHzIndex;
    unsigned int perfModeIndex = perfMode == RF_PERFORMANCE_HIGH_LINEARITY ? 1 : 2;
    StringS mode_str = perfMode == RF_PERFORMANCE_HIGH_LINEARITY ? "LNR" : "SNR";
        
    PinM sourcePin = m_portNumToPinName[port_num];
    PinM measurePin = m_portNumToLoopbackPinName[port_num];        
    int msr_portNum = m_loopbackPairs[port_num];

    RFDIAG.UseNominalCalFactor(m_srcNominalMode);
    RFDIAG.UseNominalCalFactor(m_msrNominalMode);               
    
    std::map<double, MeasureDataTable*>::iterator iter2;
    for (iter2 = iter->second.begin(); iter2 != iter->second.end(); ++iter2)
    {
        double freq = iter2->first;
        freqMHzIndex = (unsigned int)(freq / 1.0e6) - 1;
        
        FloatM albGain = RFMUXMeasureCalUtilities::ReadAutoCalLBFactors(sourcePin, measurePin,freq, true);
        
        double* inputMsrLevels = iter2->second->GetInputMsrLevel();
        double* refMeasurements = iter2->second->GetRefMeasuredLevels();
        double* msrLimits = iter2->second->GetMeasureLimits();
    
        vector<double> loopbackMeasuredPower(m_dataSize, UNSUPPORTED_LEVEL);
        vector<double> measureCalFactor(m_dataSize, UNSUPPORTED_LEVEL);
        vector<int> measurepaths(m_dataSize, UNSUPPORTED_LEVEL);
        
        double correction_factor = UNSUPPORTED_LEVEL;
        
        int averages = 128;// pow(10.0, snrImprovementRequired / 10) / 4;
        BoolS usedInterpolation = false;   
        double prevSrcLvl(UNSUPPORTED_LEVEL);
                            
        for (int index = 0; index < m_dataSize; index++)
        {
            double msrLvl = inputMsrLevels[index];

            if (msrLvl > UNSUPPORTED_LEVEL)
            {
                double srcLevel = GetSourceLevel(freq, msrLvl);
                if (srcLevel != prevSrcLvl) {
                    RFMUXMeasureCalUtilities::SetSource(sourcePin, srcLevel, freq, perfMode, m_measureSettingTime);        
                    prevSrcLvl = srcLevel;
                }

                double dutDSA, ifDSA;
                
                usedInterpolation = false;   
                RFMUXMeasureCalUtilities::SetMeasure(measurePin, msrLvl, freq, m_measureSettingTime, averages, perfMode, m_isCalMode, m_filterComboNum, usedInterpolation);
                FloatM measurePwr = RFMUXMeasureCalUtilities::MeasureALBLoopbackReading(measurePin, IntS(msr_portNum), FloatS(msrLvl), FloatS(freq), albGain, m_isCalMode, dutDSA, ifDSA);
                taskPass &= !RFMUXMeasureCalUtilities::CheckForOverrange(measurePin).AnyEqual(true);
                
                if (usedInterpolation == true)
                {
                    std::stringstream strStream;
                    strStream << "Missing Reddragon measure calfactors required for PORTEXP calibration";
                    strStream << "(frequency = " << freq << "). All frequencies being calibrated in PORTEXP must ";
                    strStream << "first be calibrated in Reddragon.";
                    ERR.ReportError(ERR_INTERNAL, strStream.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID);
                }
             
                double loopbackResult = measurePwr[SITE_1] - albGain[SITE_1];
                correction_factor = srcLevel - refMeasurements[index];
    
                loopbackMeasuredPower[index] = loopbackResult;
                    
                auto msr_path = RFDIAG.GetMeasurePath(measurePin)[SITE_1][0];              
                measurepaths[index] = msr_path;

                loopbackResult += correction_factor;                    
                measureCalFactor[index] = loopbackResult - srcLevel;
    
                int fcIdx(0);
                switch (m_filterComboNum) {
                    case 17: fcIdx = 1; break;
                    case  9: fcIdx = 2; break;
                    case 10: fcIdx = 3; break;
                    case 13: fcIdx = 4; break;
                }

                // Include Filter Combo so we don't end up with duplicate TestIDs
                // (and failing bimodal distributions) at 600MHz
                testID = freqMHzIndex + refPSIndex*1e4 + perfModeIndex*1e5 + (index + 1)*1e6 + fcIdx*1e7;
                StringS testName;
                double limit = msrLimits[index];
                
                if (m_isCalMode)
                    testName = "PortEXP_MsrCal_" + mode_str + "_Loop_GainDelta_";
                else
                    testName = "PortEXP_MsrVrf_" + mode_str + "_Loop_Err_";
    
                DatalogLoopbackResults(testID, measurePin, port_num, measureCalFactor[index], msrLvl, freq, (int)msr_path,testName, limit);
    
            }
        }
        iter2->second->SetLoopbackMeasuredLevels(loopbackMeasuredPower);
        iter2->second->SetMeasureCalFactor(measureCalFactor);
        iter2->second->SetMsrPath(measurepaths);
        
        RF.SetSource(sourcePin,-119, freq);
        RFMUXMeasureCalUtilities::SetMeasure(measurePin, +23.0, freq, m_measureSettingTime, averages, perfMode, m_isCalMode, m_filterComboNum, usedInterpolation);
    }
    
    m_pDatalogger->DLogTestMessage(0, "");    

    return taskPass;
}
   
                            
void RFMUXMeasureAlgs::DoReferenceMeasurementConnectALB(int port_num)
{
    PinM sourcePin = m_portNumToPinName[port_num];
    PinM measurePin = m_portNumToLoopbackPinName[port_num];        
    RFMUXMeasureCalUtilities::ConnectALB(sourcePin, m_albSettingTime, UTL_VOID);

    DoReferenceMeasurement(port_num);
}

void RFMUXMeasureAlgs::DoReferenceMeasurement(int port_num)
{
    RFDIAG.UseNominalCalFactor(m_srcNominalMode); 
      
    PinM sourcePin = m_portNumToPinName[port_num];
    PinM measurePin = m_portNumToLoopbackPinName[port_num];        
    CreateSourceSetup(sourcePin, measurePin);        
    
    std::map<int, std::map<double, MeasureDataTable*>>::iterator iter = m_LNR_Measurements.find(port_num);
    if(iter != m_LNR_Measurements.end())
    {
        DoSourceRefMeasurement(port_num, iter, m_perfMode); 
    }    
}


void RFMUXMeasureAlgs::DoLoopbackMeasurementConnectALB(int port_num)
{
    PinM sourcePin = m_portNumToPinName[port_num];
    PinM measurePin = m_portNumToLoopbackPinName[port_num];        
    RFMUXMeasureCalUtilities::ConnectLoopbackALB(sourcePin, measurePin, m_albSettingTime, true);

    DoLoopbackMeasurement(port_num);
}


bool RFMUXMeasureAlgs::DoLoopbackMeasurement(int port_num)
{
    RFDIAG.UseNominalCalFactor(m_srcNominalMode); 
      
    PinM sourcePin = m_portNumToPinName[port_num];
    PinM measurePin = m_portNumToLoopbackPinName[port_num];        
    CreateSourceSetup(sourcePin, measurePin);        

    bool passed(true);
    std::map<int, std::map<double, MeasureDataTable*>>::iterator iter =m_LNR_Measurements.find(port_num);
    if(iter != m_LNR_Measurements.end())
    {
        passed &= DoLoopbackMeasurement(port_num, iter, m_perfMode); //High LNR perfMode
    }

    return passed;
}


//Do a powersensor based reference measurement on the highest path and then switch to loopback and measure the rest of the path cal factors
void RFMUXMeasureAlgs::StartMeasureAlgs()
{
    for(auto portNum : m_portNumToPinName)
    {
        int port_num = portNum.first;
        if(true)
        {
            if (m_isCalMode)
                std::cout << " calibrating port...." << m_loopbackPairs[port_num] << std::endl;
            else
                std::cout << " verifying port...." << m_loopbackPairs[port_num] << std::endl;
        }
        DoReferenceMeasurementConnectALB(port_num);            
        DoLoopbackMeasurementConnectALB(port_num);
    }
}


double* RFMUXMeasureAlgs::GetCalFactors(int port_num, double freq)
{
    double* calFactors = NULL;
    std::map<double, MeasureDataTable*> portMeasureData = m_LNR_Measurements[port_num];
    if(!portMeasureData.empty())
    {
        MeasureDataTable* measureDataTable = portMeasureData[freq];
        if(measureDataTable != NULL)
            calFactors = measureDataTable->GetMeasureCalFactor();
    }
   
    return calFactors;
   
}
