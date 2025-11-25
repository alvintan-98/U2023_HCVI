/*
 * @file RFMUXSourceAlgs.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          11/17/2023           Created.
 *
 */


#include "RFMUXSourceAlgs.h"
#include "DCVBase.h"
#include "rfmux_config.h"
#include "rfmux_cal_object.h"
#include <cmath>

using namespace std;
using namespace DCV;
using namespace RFMUX;

const int UNSUPPORTED_LEVEL = -200;

void RFMUXCalUtilities::SetSource(const PinM &pin, FloatS level, FloatS frequency, RFPerformanceS perfMode, double settlingTime, BoolS& usedInterpolation)
{
    // equivalent to RF.SetSource(pin, level, frequency, perfMode), but checks for interpolation
    RFDIAG.SetSource(pin, UTL_VOID, level, frequency, UTL_VOID, UTL_VOID, UTL_VOID, perfMode, usedInterpolation);
    TIME.Wait(settlingTime);  
}


FloatM RFMUXCalUtilities::MeasureALBPowerSensorReading(const PinM &pin, FloatS level, FloatS frequency, int maxAverages)
{
        FloatM power = -99;
#if 0        
        NhPowerMeter meter;
        meter.MeasurePowerDbm(8e9, 0.0); //dummy read        
        power.SetPrecision(6);
        meter.MeasurePowerDbm(frequency, 0.0); //dummy read
        
        power = meter.MeasurePowerDbm(frequency, 0.0); //dummy read
#endif         

        
 #if 1      
        RF.MeasureAutoCalLoadBoardPower(pin, level, frequency, power, level);

        if (power[SITE_1] < -90) RF.MeasureAutoCalLoadBoardPower(pin, level, frequency, power, 0);
        if (power[SITE_1] < -90) RF.MeasureAutoCalLoadBoardPower(pin, level, frequency, power, 0);
        if (power[SITE_1] < -90) power = NAN;
#endif  

        return power;  
}

void RFMUXCalUtilities::SetMeasure(const PinM &msrPin,  FloatS expectedLevel, FloatS frequency, double settlingTime, double numAvgs)
{
    //RF.SetMeasure(msrPin, RF_SCALAR, level, frequency, 3000, numAvgs);
    if (frequency < 600e6) //FC17
    {
        RF.SetDigitizer(msrPin, FloatS(2.4576e9 / 256), UnsignedS(960), FloatS(900e6), RF_HIGH_PRECISION, UnsignedS(numAvgs), RF_AVERAGE_UTP,UnsignedS(1), FloatM(4.8e6), RF_IF_FREQUENCY, 0.0/*this is ddc to bin 0*/);  
        RF.SetMeasureUser(msrPin,RF_SCALAR, expectedLevel,frequency, 4.8e6, RF_FILTER_LOW_PASS, 50e6, 7e6);
    }
    else //FC9
    {
        RF.SetDigitizer(msrPin, FloatS(2.304e9 / 96), UnsignedS(2400), FloatS(900e6), RF_HIGH_PRECISION, UnsignedS(numAvgs), RF_AVERAGE_UTP,UnsignedS(1), FloatM(288.0e6), RF_IF_FREQUENCY, 0.0); 
        RF.SetMeasureUser(msrPin,RF_SCALAR, expectedLevel,frequency, 288.0e6, RF_FILTER_LOW_PASS, 1e9, 400e6);
    }
    
    
    RF.Prepare();
    TIME.Wait(settlingTime);
}

FloatM RFMUXCalUtilities::MeasureALBLoopbackReading(const PinM &msrPin)
{
    RF.StartMeasure(msrPin);
    RF.Wait(msrPin);  
    FloatM1D measurePwr;
    RF.ReadTimeDomain(msrPin,RF_DATA_RAW,measurePwr,UTL_VOID);
    FloatM1D spctrum = MATH.ComplexPowerFFT(measurePwr);
    spctrum = MATH.Log(10*spctrum) * 10; //dbm
    return spctrum[0];//[7]; // bin 7 
}

BoolM1D RFMUXCalUtilities::CheckForOverrange(const PinML &msrPins)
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
        cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << endl;
        throw TaskIncompleteException( "ReadDigitizerOverrangeFlag returned TRUE" );
    } 

    return(overrangeM1D);
}

void RFMUXCalUtilities::ConnectALB(const PinM &srcPin, double settlingTime, const PinM &msrPin)
{
   RF.ConnectAutoCalLoadBoard(srcPin, RF_AUTOCAL_POWER_SENSOR);
   TIME.Wait(settlingTime);
}

void RFMUXCalUtilities::ConnectLoopbackALB(const PinM &srcPin, const PinM &msrPin, double settlingTime)
{
    RF.ConnectAutoCalLoadBoard(srcPin, msrPin, RF_AUTOCAL_THRU_10DB);
    TIME.Wait(settlingTime);
}

double RFMUXCalUtilities::GetRDSrcTemperature(int portNum, int location)
{
   int portMod = portNum % RFMUX_PORT_MODULES;
   IntS rdRefPort = RFMUX_REFPORT_START + (portMod == 0 ? RFMUX_PORT_MODULES : portMod);
   PinM rdRefPin;
    if ((rdRefPort%2) == 1)
        rdRefPin = "Slot228_RF_"+rdRefPort.GetText();
    else
        rdRefPin = "Slot229_RF_"+rdRefPort.GetText();
        
        
    FloatM portTemp, simTemp(30);
    RF.ReadTemperature(rdRefPin, location, portTemp, simTemp);

    return portTemp[SITE_1];    
             
}
double RFMUXCalUtilities::GetPMESrcTemperature(int portNum)
{
    int module = RFMUX_MODULE_NUM_FROM_PIN(portNum);
    int section = RFMUX_MODULE_SECTION_FROM_PIN (portNum); 

    RFMuxMonitorS muxMonitors[2];
    muxMonitors[0] = RF_MUX_TEMP_1;
    muxMonitors[1] = RF_MUX_TEMP_2;
    
    FloatS portTemp = RFDIAG.ReadMuxMonitor (RF_BRICK_1, module, muxMonitors[section - 1]);
        
    return portTemp;

}

SourceDataTable::SourceDataTable(unsigned int dataSize):m_dataSize(dataSize)
{
    m_inputSrcLevel = new double[dataSize];
    m_refMeasuredOuput = new double[dataSize];
    m_loopbackMeasuredOutput = new double[dataSize];
    m_sourceCalFactor = new double[dataSize];
    m_sourceLimits = new double[dataSize];
    m_rd_temperature = UNSUPPORTED_LEVEL;
    m_portexp_temperature = UNSUPPORTED_LEVEL;
    
    for (int index = 0; index < m_dataSize; index++)
    {
        m_inputSrcLevel[index] = UNSUPPORTED_LEVEL;
        m_refMeasuredOuput[index] = UNSUPPORTED_LEVEL;
        m_loopbackMeasuredOutput[index] = UNSUPPORTED_LEVEL;
        m_sourceCalFactor[index] = UNSUPPORTED_LEVEL;
        m_sourceLimits[index] = UNSUPPORTED_LEVEL;
    }
}

SourceDataTable::~SourceDataTable()
{
    delete m_inputSrcLevel;
    delete m_refMeasuredOuput;
    delete m_loopbackMeasuredOutput;
    delete m_sourceCalFactor;
    delete m_sourceLimits;

}

void SourceDataTable::SetInputSrcLevel(const std::vector<double>& srcLevels)
{
    for (int index = 0; index < m_dataSize; index++)
    {
        m_inputSrcLevel[index] = srcLevels[index];
    }
}

void SourceDataTable::SetRefMeasuredLevels(const std::vector<double>& refLevels)
{
    for (int index = 0; index < m_dataSize; index++)
    {
        m_refMeasuredOuput[index] = refLevels[index];
    }
}

void SourceDataTable::SetLoopbackMeasuredLevels(const std::vector<double>& loopbackResults)
{
    for (int index = 0; index < m_dataSize; index++)
    {
        m_loopbackMeasuredOutput[index] = loopbackResults[index];
    }
}

void SourceDataTable::SetSourceCalFactor(const std::vector<double>& sourceCalFactor)
{
    for (int index = 0; index < m_dataSize; index++)
    {
        m_sourceCalFactor[index] = sourceCalFactor[index];
    }
}

void SourceDataTable::SetSourceLimits(const std::vector<double>& srcLimits)
{
    for (int index = 0; index < m_dataSize; index++)
    {
        m_sourceLimits[index] = srcLimits[index];
    }
}


double* SourceDataTable::GetInputSrcLevel()
{
    return m_inputSrcLevel;
}

double* SourceDataTable::GetRefMeasuredLevels()
{
    return m_refMeasuredOuput;
}

double* SourceDataTable::GetLoopbackMeasuredLevels()
{
    return m_loopbackMeasuredOutput;
}


double* SourceDataTable::GetSourceCalFactor()
{
    return m_sourceCalFactor;
}


double* SourceDataTable::GetSourceLimits()
{
    return m_sourceLimits;
}

void SourceDataTable::DumpInfo(std::ostream& os)
{
    os << "**********************" << std::endl;
        for (int index = 0; index < m_dataSize; index++)
        {
             os << "INPUT_SRC_LEVEL_INDEX_" << index << "=" << m_inputSrcLevel[index] << std::endl;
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
             os << "SOURCE_CALFACTOR_INDEX_" << index << "=" << m_sourceCalFactor[index] << std::endl;
        }        
       os << "**********************" << std::endl;
       os << "**********************" << std::endl;
       for (int index = 0; index < m_dataSize; index++)
       {
           os << "SOURCE_LIMITS_INDEX_" << index << "=" << m_sourceLimits[index] << std::endl;
       }      
           
}


RFMUXSourceAlgs::RFMUXSourceAlgs(bool isCalMode, 
                                bool splitMode,
                                unsigned int dataSize,
                                bool debugEnabled,
                                RF_NOMINAL_CAL_FACTOR srcNominalMode,
                                RF_NOMINAL_CAL_FACTOR msrNominalMode,
                                bool datalogTemperature):
                                m_isCalMode(isCalMode),
                                m_splitMode(splitMode),
                                m_dataSize(dataSize),
                                m_debugEnabled(debugEnabled),
                                m_srcNominalMode(srcNominalMode),
                                m_msrNominalMode(msrNominalMode),
                                m_datalogTemperature(datalogTemperature)
                                
{

}

void RFMUXSourceAlgs::CreateSourceSetup(const PinM &srcPin, const PinM &msrPin, bool splitMode)
{
    // define/select src setup
    RF.DeleteSetup(m_sourceSetupName);
    if(!splitMode)
        RF.DefineSetup(m_sourceSetupName, srcPin, RF_SOURCE_CW, RF_GEN_SPLIT);
    else
        RF.DefineSetup(m_sourceSetupName, srcPin, RF_SOURCE_CW,RF_PORTEXP_GEN_SPLIT);

    RF.DefineSetup(m_sourceSetupName, msrPin, RF_MEASURE);

    RF.ResolveSetup(m_sourceSetupName);          
    RF.SelectSetup(m_sourceSetupName);
}

void RFMUXSourceAlgs::CreatePinNames(std::vector<int>& portList)
{
    for(int portNum : portList)
    {
        PinM pinName = StringS("Slot230_RF_") + FloatS(portNum);
        m_portNumToPinName[portNum] = pinName;
    }
}

void RFMUXSourceAlgs::CreateLoopbackPinPairs(std::vector<int>& portList, std::vector<int>& PairList)
{
    int size = portList.size();
    for(int i = 0 ; i < size; i++)
    {
        PinM pinName = StringS("Slot230_RF_") + FloatS(PairList[i]);
        m_portNumToLoopbackPinName[portList[i]] = pinName;
    }
}

void RFMUXSourceAlgs::InitializeDataTable(int portNum, double freq, bool splitMode)
{
    SourceDataTable* snrData = new SourceDataTable(m_dataSize);
    SourceDataTable* lnrData = new SourceDataTable(m_dataSize);
   

    m_LNR_Measurements[portNum][freq] = snrData;
    m_SNR_Measurements[portNum][freq] = lnrData;   
    
 
    SourceDataTable* snrData_split = new SourceDataTable(m_dataSize);
    SourceDataTable* lnrData_split = new SourceDataTable(m_dataSize);      
    
    m_LNR_Measurements_SPLIT[portNum][freq] = snrData_split;
    m_SNR_Measurements_SPLIT[portNum][freq] = lnrData_split;         
}

void RFMUXSourceAlgs::SetInputSrcLevels(int portNum, double freq, bool isSNR, std::vector<double> inputSrcLevels, bool splitMode)
{
   if (!splitMode)
   {
        if(isSNR)
            m_SNR_Measurements[portNum][freq]->SetInputSrcLevel(inputSrcLevels);    
        else
            m_LNR_Measurements[portNum][freq]->SetInputSrcLevel(inputSrcLevels);
   }
   else
   {
        if(isSNR)
            m_SNR_Measurements_SPLIT[portNum][freq]->SetInputSrcLevel(inputSrcLevels);    
        else
            m_LNR_Measurements_SPLIT[portNum][freq]->SetInputSrcLevel(inputSrcLevels);
   }      
}

void RFMUXSourceAlgs::SetSrcLimits(int portNum, double freq, bool isSNR, std::vector<double> srcLimits, bool splitMode)
{
   if (!splitMode)
   {
        if(isSNR)
            m_SNR_Measurements[portNum][freq]->SetSourceLimits(srcLimits);    
        else
            m_LNR_Measurements[portNum][freq]->SetSourceLimits(srcLimits);
   }
   else
   {
        if(isSNR)
            m_SNR_Measurements_SPLIT[portNum][freq]->SetSourceLimits(srcLimits);    
        else
            m_LNR_Measurements_SPLIT[portNum][freq]->SetSourceLimits(srcLimits);
   }     
}

void RFMUXSourceAlgs::CleanupDataTable(std::map<int, std::map<double, SourceDataTable*>>& sourceTables)
{
    std::map<int ,std::map<double, SourceDataTable*>>::iterator iter;
    for (iter = sourceTables.begin(); iter != sourceTables.end(); ++iter)
    {
        int port = iter->first;
        std::map<double, SourceDataTable*>::iterator iter2;
        for (iter2 = iter->second.begin(); iter2 != iter->second.end(); ++iter2)
        {
            double freq = iter2->first;
             //cleanup the tables
             delete sourceTables[port][freq];
        }
    }
    sourceTables.clear();    
}


void RFMUXSourceAlgs::CleanupDataTable()
{
    CleanupDataTable(m_LNR_Measurements);
    CleanupDataTable(m_SNR_Measurements);
    CleanupDataTable(m_LNR_Measurements_SPLIT);
    CleanupDataTable(m_SNR_Measurements_SPLIT);
}

double RFMUXSourceAlgs::GetRDSrcPathGainCalfactor(int rdPort, int srcPath, UnsignedS toneMode, UnsignedS genOpt, FloatS freq, int adj)
{   // return RD ref port path gain calfactor behind PMEport w/o interpolation
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON); 
    UTL_CAL_OBJECT*  RDCalObject = NULL; 
    RDCalObject = RFDIAG.GetCalObject(RF_SYSTEM_REDDRAGON);  
    
    if (RDCalObject==NULL)
        cout << " RD calObj not found!" << endl;
          

    double calFactor = 0.0;
    RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)0;
    double* cf = RDCalObject->Get( factorTypeS, rdPort, srcPath, toneMode, genOpt, 1, adj, 0, 0, freq, false);
    if( cf!=NULL) 
        calFactor = cf[0]; 

    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX); 
    return calFactor;
} // GetRDSrcPathGainCalfactor


void RFMUXSourceAlgs::DumpInfo(std::ostream& os)
{
    if(!m_debugEnabled)
        return;
        
    std::map<int ,std::map<double, SourceDataTable*>>::iterator iter;
    for (iter = m_LNR_Measurements.begin(); iter != m_LNR_Measurements.end(); ++iter)
    {
        int port_num = iter->first;
        std::map<double, SourceDataTable*>::iterator iter2;
        for (iter2 = iter->second.begin(); iter2 != iter->second.end(); ++iter2)
        {
            double freq = iter2->first;

            os << "****************************" << std::endl
                << "SOURCE LINEARITY MODE" << std::endl
                << "PORT=" << port_num << " FREQ=" << freq << std::endl;

            iter2->second->DumpInfo(os);
        }
    }

    for (iter = m_SNR_Measurements.begin(); iter != m_SNR_Measurements.end(); ++iter)
    {
        int port_num = iter->first;
        std::map<double, SourceDataTable*>::iterator iter2;
        for (iter2 = iter->second.begin(); iter2 != iter->second.end(); ++iter2)
        {
            double freq = iter2->first;

            os << "****************************" << std::endl
                << "SOURCE SNR MODE" << std::endl
                << "PORT=" << port_num << " FREQ=" << freq << std::endl;

            iter2->second->DumpInfo(os);
        }
    }
}

void RFMUXSourceAlgs::DatalogTemperature(int testID, int portNum, PinM &srcPin,
                                        double result,
                                        double target, 
                                        double lowLimit,
                                        double highLimit,
                                        StringS testName)
{
    if(!m_datalogTemperature)
        return ;
        
     m_pDatalogger->DLog(testID, 
                        srcPin, 
                        FloatS(result),
                        target, 
                        lowLimit,
                        highLimit,
                        DLOG_SCALE_NONE,
                        DLOG_UNIT_DB,
                        testName,
                        3, 
                        STDF_RATIO_LINEAR);
}

void RFMUXSourceAlgs::DatalogResults(int testID,
                                    const PinM &srcPin,
                                    int portNum,
                                    double result,
                                    double level,
                                    double freq,
                                    int srcPath,
                                    StringS testName, 
                                    double limit)
{

    StringS test_name = testName + "SrcChan_" + FloatS(portNum) + "_" + FloatS(freq/1e6) + "MHz_" + FloatS(level) + "dBm_Path_" + FloatS(srcPath) ;
    double lowLimit = -limit;
    double highLimit = limit;
    double target = 0;
    if(m_isCalMode)
    {
        lowLimit = limit - 6;
        highLimit = limit + 6;
        target = limit;
    }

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
void RFMUXSourceAlgs::DatalogLoopbackResults(int testID,
                                            const PinM &srcPin,
                                            int portNum,
                                            double result,
                                            double level,
                                            double freq,
                                            int srcPath,
                                            StringS testName, 
                                            double limit)
{
    StringS test_name = testName + "MsrChan_" + FloatS(portNum) +  "_" + FloatS(freq/1e6) + "MHz_"+ FloatS(level) + "dBm_Path_" + FloatS(srcPath) ;
    double lowLimit = -limit;
    double highLimit = limit;
    double target = 0;
    
    if(m_isCalMode)
    {
        lowLimit = limit - 6;
        highLimit = limit + 6;
        target = limit;        
    }
      
    m_pDatalogger->DLog(testID,
             srcPin,
             result,
             target,
             lowLimit,
             highLimit,
             DLOG_SCALE_NONE,
             DLOG_UNIT_DB,
             test_name,
             3,
             STDF_RATIO_LINEAR);        
}

// This routine runs Reference Measurement using power sensor only for source path 1.
void RFMUXSourceAlgs::DoSourceRefMeasurement(int port_num,
                                            const std::map<int, std::map<double, SourceDataTable*>>::iterator& iter,
                                            RFPerformanceS perfMode, 
                                            bool splitMode)
{
    unsigned int testID = 0;
    unsigned int refPSIndex = 1;    
    unsigned int freqMHzIndex;
    unsigned int splitModeIndex = splitMode ? 1 : 2;
    unsigned int perfModeIndex = perfMode == RF_PERFORMANCE_HIGH_LINEARITY ? 1 : 2;
    StringS mode_str = perfMode == RF_PERFORMANCE_HIGH_LINEARITY ? "LNR" : "SNR";
    
    PinM sourcePin = m_portNumToPinName[port_num];
    std::map<double, SourceDataTable*>::iterator iter2;
    //loop through each frequeny in SourceDataTable
    for (iter2 = iter->second.begin(); iter2 != iter->second.end(); ++iter2)
    {
        double freq = iter2->first;
        freqMHzIndex = (unsigned int)(freq / 1.0e6) - 1;
        
        double* inputSrcLevels = iter2->second->GetInputSrcLevel();
        double* srcLimits = iter2->second->GetSourceLimits();
        
        vector<double> refMeasuredPower(m_dataSize, UNSUPPORTED_LEVEL);
        bool refMeasurementDone = false;
        
        // loop though different source paths
        // srcLvl is used to pick the right source path
        // Hard coded table in the sourcepathcal.cpp which dictate the source path vs level.
        for (int index = 0; index < m_dataSize; index++)
        {
            double srcLvl = inputSrcLevels[index];
            double limit = srcLimits[index];
            //some path has srcLvl == -200 and don't calibrate those source paths
            //Run reference measurement for first source path only
            if (srcLvl > UNSUPPORTED_LEVEL && !refMeasurementDone)
            {
                BoolS usedInterpolation = false;
                RFMUXCalUtilities::SetSource(sourcePin, srcLvl, freq, perfMode, m_sourceSettingTime, usedInterpolation);
                if (usedInterpolation == true)
                {
                    std::stringstream strStream;
                    strStream << "Missing Reddragon source calfactors required for PORTEXP calibration";
                    strStream << "(frequency = " << freq << "). All frequencies being calibrated in PORTEXP must ";
                    strStream << "first be calibrated in Reddragon.";
                    ERR.ReportError(ERR_INTERNAL, strStream.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID);
                }
                
                FloatM psReading = RFMUXCalUtilities::MeasureALBPowerSensorReading(sourcePin, srcLvl, freq, 1);
                
                auto src_path = RFDIAG.GetSourcePath(sourcePin)[SITE_1][0];
                refMeasuredPower[index] = psReading[SITE_1];
                refMeasurementDone = true;
                
                testID = refPSIndex*1e2 + freqMHzIndex + splitModeIndex*1e4 + perfModeIndex*1e5 + (index + 1)*1e6; 
                
                StringS testName;
                if (m_isCalMode)
                    testName = "PortEXP_SrcCal_" + mode_str + "_Ref_Sensor" + StringS(splitMode ? "_Split_" : "_");
                else
                    testName = "PortEXP_SrcVrf_" +  mode_str + "_Ref_Sensor" + StringS(splitMode ? "_Split_" : "_");
               
                DatalogResults(testID, sourcePin, port_num, psReading[SITE_1], srcLvl, freq, src_path, testName, limit);
            }
        }
        
        //Record PortEXP module and RD temperature 
        if(perfMode == 0)
        {
            double temperature[2]; //[RD_temp, PME_temp]
            temperature[0] = RFMUXCalUtilities::GetRDSrcTemperature(port_num);
            temperature[1] = RFMUXCalUtilities::GetPMESrcTemperature(port_num);
                 
            iter2->second->SetRDTemp(temperature[0]);
            iter2->second->SetPMETemp(temperature[1]);            
        }
        
        //Record reference measurement outputs
        iter2->second->SetRefMeasuredLevels(refMeasuredPower);
    }
    
    RF.SetSource(sourcePin,-119, 8.5e9);

}

// Reference measurement has been taken only for source path 1 using powersensor 
// This routine runs Loopback Measurements for rest of the source paths in the SourceDataTable table
void RFMUXSourceAlgs::DoLoopbackMeasurement(int port_num,
                                            const std::map<int, std::map<double, SourceDataTable*>>::iterator& iter,
                                            RFPerformanceS perfMode,
                                            bool splitMode)
{
    unsigned int testID = 0;
    unsigned int refPSIndex = 2;    
    unsigned int freqMHzIndex;
    unsigned int splitModeIndex = splitMode ? 1 : 2;
    unsigned int perfModeIndex = perfMode == RF_PERFORMANCE_HIGH_LINEARITY ? 1 : 2;
    StringS mode_str = perfMode == RF_PERFORMANCE_HIGH_LINEARITY ? "LNR" : "SNR";
        
    PinM sourcePin = m_portNumToPinName[port_num];
    PinM measurePin = m_portNumToLoopbackPinName[port_num];        
    
    std::map<double, SourceDataTable*>::iterator iter2;
    //loop through each frequeny in SourceDataTable
    for (iter2 = iter->second.begin(); iter2 != iter->second.end(); ++iter2)
    {
        double freq = iter2->first;
        freqMHzIndex = (unsigned int)(freq / 1.0e6) - 1;
        
        double* inputSrcLevels = iter2->second->GetInputSrcLevel();
        double* refMeasurements = iter2->second->GetRefMeasuredLevels();
        double* srcLimits = iter2->second->GetSourceLimits();
    
        vector<double> loopbackMeasuredPower(m_dataSize, UNSUPPORTED_LEVEL);
        vector<double> sourceCalFactor(m_dataSize, UNSUPPORTED_LEVEL);
        double correction_factor = UNSUPPORTED_LEVEL;
        double first_src_level = UNSUPPORTED_LEVEL;
        
        // loop though different source paths
        // srcLvl is used to pick the right source path
        // Hard coded table in the sourcepathcal.cpp which dictate the source path vs level.      
        for (int index = 0; index < m_dataSize; index++)
        {
            double srcLvl = inputSrcLevels[index];
            //some path has srcLvl == -200 and don't calibrate those source paths
            if (srcLvl > UNSUPPORTED_LEVEL)
            {
                if (first_src_level <= UNSUPPORTED_LEVEL)
                    first_src_level = srcLvl;
                    
                int averages = 64;//64 UTP avgs works everywhere without any time hit                 
                
                RFDIAG.UseNominalCalFactor(m_srcNominalMode);
                BoolS usedInterpolation = false;
                RFMUXCalUtilities::SetSource(sourcePin, srcLvl, freq, perfMode, m_sourceSettingTime, usedInterpolation);
                
                if (usedInterpolation == true)
                {
                    std::stringstream strStream;
                    // Missing Reddragon calfactors for frequency being calibrated in PORTEXP.
                    strStream << "Missing Reddragon source calfactors required for PORTEXP calibration";
                    strStream << "(frequency = " << freq << "). All frequencies being calibrated in PORTEXP must ";
                    strStream << "first be calibrated in Reddragon.";
                    ERR.ReportError(ERR_INTERNAL, strStream.str().c_str(), UTL_VOID, NO_SITES, UTL_VOID);
                }
                 
                RFDIAG.UseNominalCalFactor(m_msrNominalMode);  
                
                //Measure level is fixed across all the path and only source path is changing             
                RFMUXCalUtilities::SetMeasure(measurePin, first_src_level/* - 10*/, freq, m_sourceSettingTime, averages);
                FloatM measurePwr = RFMUXCalUtilities::MeasureALBLoopbackReading(measurePin);
                RFMUXCalUtilities::CheckForOverrange(measurePin);
                
                double loopbackResult = measurePwr[SITE_1];
                if (correction_factor <= UNSUPPORTED_LEVEL)
                    correction_factor = loopbackResult - refMeasurements[index]; // this is measure error 
    
                loopbackMeasuredPower[index] = loopbackResult;
                    
                auto src_path = RFDIAG.GetSourcePath(sourcePin)[SITE_1][0];
                auto msr_path = RFDIAG.GetMeasurePath(measurePin)[SITE_1][0];
                
                
                //formula to calulate source gain cal factor = loopback output - source level - measure error[correction factor]                
                loopbackResult -= correction_factor; // this is source level + source gain                   
                sourceCalFactor[index] = loopbackResult - srcLvl; // this is source gain cal factor
    
                testID = refPSIndex*1e2 + freqMHzIndex + splitModeIndex*1e4 + perfModeIndex*1e5 + (index + 1)*1e6;
                StringS testName;
                double limit = srcLimits[index];
                
                if (m_isCalMode)
                    testName = "PortEXP_SrcCal_" + mode_str + "_Loop_GainDelta" + StringS(splitMode ? "_Split" : "_");
                else
                    testName = "PortEXP_SrcVrf_" + mode_str + "_Loop_Err" + StringS(splitMode ? "_Split_" : "_");
    
                DatalogLoopbackResults(testID, sourcePin, m_loopbackPairs[port_num], sourceCalFactor[index], srcLvl, freq, (int)src_path,testName, limit);
    
            }
        }
        //Record loopback output
        iter2->second->SetLoopbackMeasuredLevels(loopbackMeasuredPower);
        //Record source gain cal factors
        iter2->second->SetSourceCalFactor(sourceCalFactor);
        
        //Reset source and measure port to the default state.        
        RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);        
        RF.SetSource(sourcePin,-119, freq);
        RFMUXCalUtilities::SetMeasure(measurePin, +23, freq, m_sourceSettingTime, 1);        
        
    }
    m_pDatalogger->DLogTestMessage(0, "");    
    
}
   
                            
void RFMUXSourceAlgs::DoReferenceMeasurement(int port_num)
{
    int testID = 0;
    
    //Port expansion source driver set to nominal mode
    //RedDragon source driver set to calibrated mode for the offset cal    
    RFDIAG.UseNominalCalFactor(m_srcNominalMode); 
      
    PinM sourcePin = m_portNumToPinName[port_num];
    PinM measurePin = m_portNumToLoopbackPinName[port_num]; 
    
    //create source setup for mux mode       
    CreateSourceSetup(sourcePin, measurePin);    
    
    //connect ALB to powersensor    
    RFMUXCalUtilities::ConnectALB(sourcePin, m_albSettingTime, UTL_VOID);
    
    //m_LNR_Measurements and m_SNR_Measurements table will be empty incase of split mode only 
    std::map<int, std::map<double, SourceDataTable*>>::iterator iter = m_LNR_Measurements.find(port_num);
    if(iter != m_LNR_Measurements.end())
    {
        DoSourceRefMeasurement(port_num, iter, RF_PERFORMANCE_HIGH_LINEARITY); 
    }
    
    iter =m_SNR_Measurements.find(port_num);
    if(iter != m_SNR_Measurements.end())
    {
        DoSourceRefMeasurement(port_num, iter, RF_PERFORMANCE_HIGH_SNR); 
    }
    
    //m_splitMode == false and
    //m_LNR_Measurements_SPLIT and m_SNR_Measurements_SPLIT table will be empty incase of mux mode only    
    if(m_splitMode)
    {
        //create source setup for split mode 
        CreateSourceSetup(sourcePin, measurePin, true);
        iter =m_LNR_Measurements_SPLIT.find(port_num);    
        if(iter != m_LNR_Measurements_SPLIT.end())
        {
            DoSourceRefMeasurement(port_num, iter, RF_PERFORMANCE_HIGH_LINEARITY, m_splitMode); 
        }
        
        iter =m_SNR_Measurements_SPLIT.find(port_num);
        if(iter != m_SNR_Measurements_SPLIT.end())
        {
            DoSourceRefMeasurement(port_num, iter, RF_PERFORMANCE_HIGH_SNR, m_splitMode); 
        }
    }
    m_pDatalogger->DLogTestMessage(0, "");    
}

void RFMUXSourceAlgs::DoLoopbackMeasurement(int port_num)
{
    int testID = 0;
    
    //Port expansion source driver set to nominal mode
    //RedDragon source driver set to calibrated mode for the offset cal
    RFDIAG.UseNominalCalFactor(m_srcNominalMode); 
      
    PinM sourcePin = m_portNumToPinName[port_num];
    PinM measurePin = m_portNumToLoopbackPinName[port_num]; 
    
    //create source setup for mux mode 
    CreateSourceSetup(sourcePin, measurePin);  
    
    //connect ALB to Loopback
    RFMUXCalUtilities::ConnectLoopbackALB(sourcePin, measurePin, m_albSettingTime);
    

    //m_LNR_Measurements and m_SNR_Measurements table will be empty incase of split mode only
    std::map<int, std::map<double, SourceDataTable*>>::iterator iter =m_LNR_Measurements.find(port_num);
    if(iter != m_LNR_Measurements.end())
    {
        DoLoopbackMeasurement(port_num, iter, RF_PERFORMANCE_HIGH_LINEARITY); //High LNR perfMode
    }
   
    iter = m_SNR_Measurements.find(port_num);
    if(iter != m_SNR_Measurements.end())
    {
        DoLoopbackMeasurement(port_num, iter, RF_PERFORMANCE_HIGH_SNR); //High SNR perfMode
    }
    
    //m_splitMode == false and
    //m_LNR_Measurements_SPLIT and m_SNR_Measurements_SPLIT table will be empty incase of mux mode only       
    if(m_splitMode)
    {
        //create source setup for split mode 
        CreateSourceSetup(sourcePin, measurePin, true);
        iter = m_LNR_Measurements_SPLIT.find(port_num);    
        if(iter != m_LNR_Measurements_SPLIT.end())
        {
            DoLoopbackMeasurement(port_num, iter, RF_PERFORMANCE_HIGH_LINEARITY, m_splitMode);  //SPLIT High LNR perfMode
        }
        
        iter =m_SNR_Measurements_SPLIT.find(port_num);
        if(iter != m_SNR_Measurements_SPLIT.end())
        {
            DoLoopbackMeasurement(port_num, iter, RF_PERFORMANCE_HIGH_SNR, m_splitMode); //SPLIT High SNR perfMode 
        } 
    }
}


//this is a port expansion source offset calibration using the calibrated RedDragon source
//Set a source level at the port expansion port and setup the port expansion source driver in the nominal mode and RedDragon source driver in the calibrated mode
//port expansion source gain delta cal factor = output power measured at port expansion port  - input powerlevel set at port expansion port
//port expansion source gain delta cal factor will be measured for each source path for both High LNR and High SNR mode
void RFMUXSourceAlgs::StartSourceAlgs()
{
    for(auto portNum : m_portNumToPinName)
    {
        int port_num = portNum.first;
        if(true)
        {
            if (m_isCalMode)
                std::cout << " calibrating port...." << port_num << std::endl;
            else
                std::cout << " verifying port...." << port_num << std::endl;
        }

        DoReferenceMeasurement(port_num);
        DoLoopbackMeasurement(port_num);

    }
    DumpInfo(std::cout);
}

//save port expansion source gain delta cal factors into the cal file.
void RFMUXSourceAlgs::SaveCalFactorsToFile(RFPerformanceS perfMode, bool splitMode, std::map<int, std::map<double, SourceDataTable*>>& sourceTables)
{
    int levelNum = 1;
    int adjMode = 0;
    int toneMode = 1;
    int genOpt = 1;
                
    auto pCalObject = RFDIAG.GetCalObject(RF_SYSTEM_RFMUX);
    double calFact[1];
    std::map<int, std::map<double, SourceDataTable*>>::iterator iter;
    for (iter = sourceTables.begin(); iter != sourceTables.end(); ++iter)
    {
        int port_num = iter->first; 
        
        int portMod = port_num % RFMUX_PORT_MODULES ;
        int redDragonPortNum = RFMUX_REFPORT_START + ( portMod == 0 ? RFMUX_PORT_MODULES : portMod);         

        std::map<double, SourceDataTable*>::iterator iter2;
        for (iter2 = iter->second.begin(); iter2 != iter->second.end(); ++iter2)
        {
            double frequency = iter2->first;
            double* srcCalfators = iter2->second->GetSourceCalFactor();
       
            for (int index = 0; index < m_dataSize; index++)
            {            
                if (srcCalfators[index] > UNSUPPORTED_LEVEL)
                {
                    calFact[0] = srcCalfators[index];
                    // delta gain for non-adj + gen opt1
                    pCalObject->Set((RF_CALIBRATION_COEFFICIENT_TYPE)1, port_num, splitMode ? 2 : 1, index + 1, toneMode, levelNum, adjMode, genOpt, perfMode,  frequency, calFact);
                    // full path gain for non-adj + gen opt1
                    double rd_gain = GetRDSrcPathGainCalfactor(redDragonPortNum, index + 1, toneMode, genOpt, frequency);                
                    calFact[0] = rd_gain + srcCalfators[index];      
                    pCalObject->Set((RF_CALIBRATION_COEFFICIENT_TYPE)0, port_num, splitMode ? 2 : 1, index + 1, toneMode, levelNum, adjMode, genOpt, perfMode,  frequency, calFact);   
                    
                    // full path gain non-adj + gen opt2
                    rd_gain = GetRDSrcPathGainCalfactor(redDragonPortNum, index + 1, toneMode, genOpt + 1, frequency);                
                    calFact[0] = rd_gain + srcCalfators[index];      
                    pCalObject->Set((RF_CALIBRATION_COEFFICIENT_TYPE)0, port_num, splitMode ? 2 : 1, index + 1, toneMode, levelNum, adjMode, genOpt + 1, perfMode,  frequency, calFact);                                   
                    
                    // full path gain adj + get opt1
                    double rd_gain_adj = GetRDSrcPathGainCalfactor(redDragonPortNum, index + 1, toneMode, genOpt, frequency, adjMode+1);                                   
                    calFact[0] = rd_gain_adj + srcCalfators[index];      
                    pCalObject->Set((RF_CALIBRATION_COEFFICIENT_TYPE)0, port_num, splitMode ? 2 : 1, index + 1, toneMode, levelNum, adjMode+1, genOpt, perfMode,  frequency, calFact);   
                                        
                    // full path gain  adj + gen opt2
                    rd_gain_adj = GetRDSrcPathGainCalfactor(redDragonPortNum, index + 1, toneMode, genOpt + 1, frequency, adjMode+1);                
                    calFact[0] = rd_gain_adj + srcCalfators[index];      
                    pCalObject->Set((RF_CALIBRATION_COEFFICIENT_TYPE)0, port_num, splitMode ? 2 : 1, index + 1, toneMode, levelNum, adjMode+1, genOpt + 1, perfMode,  frequency, calFact);                    
                }
            }
            
     
            if(perfMode == 0)
            {
                double temperature[2]; //[RD_temp, PME_temp]
                temperature[0] = iter2->second->GetRDTemp();
                temperature[1] =  iter2->second->GetPMETemp();
                if (temperature[0] > UNSUPPORTED_LEVEL && temperature[0]  > UNSUPPORTED_LEVEL)
                    pCalObject->Set((RF_CALIBRATION_COEFFICIENT_TYPE)RFMUX_SCALAR_SOURCE_PATH_TEMPERATURE, port_num, splitMode ? 2: 1, 1, toneMode, levelNum, adjMode, genOpt, 0, frequency, temperature);
    
                PinM sourcePin = m_portNumToPinName[port_num];
                int portMod = port_num % RFMUX_PORT_MODULES;             
                IntS rdRefPort = RFMUX_REFPORT_START + (portMod == 0 ? RFMUX_PORT_MODULES : portMod);
                
                unsigned int refTempIndex = 3;
                int freqMHzIndex = (unsigned int)(frequency / 1.0e6) - 1;
                int splitModeIndex = splitMode ? 2 : 1;
                int perfModeIndex = 1;
                int testID = refTempIndex*1e2  + freqMHzIndex + splitModeIndex*1e4 + perfModeIndex*1e5 + 1e6; 
                
                FloatS tempTarget = 30.0;
                FloatS tempLL = 0.0;
                FloatS tempHL = 80.0;
                StringS dlogComment("PortEXP_RD_RefPort_"+ rdRefPort.GetText() + "temperatureDegC" +StringS(splitMode ? "_Split_" : "_") + FloatS(frequency/1e6) + "MHz");
    
                DatalogTemperature(testID, port_num, sourcePin, temperature[0], tempTarget, tempLL, tempHL, dlogComment);
                testID++;
                
                dlogComment = "PortEXP_PME_Port_"+ IntS(port_num).GetText() + "temperatureDegC" + StringS(splitMode ? "_Split_" : "_") + FloatS(frequency/1e6) + "MHz";
                DatalogTemperature(testID, port_num, sourcePin, temperature[1], tempTarget, tempLL, tempHL, dlogComment);
            }            
       }
    }
}

//save port expansion source gain delta cal factors into the cal file.
void RFMUXSourceAlgs::SaveCalFactorsToFile(bool clearCalData)
{

    //there are seperate cal factors for High LNR and High SNR mode for source mux path
    SaveCalFactorsToFile(RF_PERFORMANCE_HIGH_LINEARITY, false,  m_LNR_Measurements);
    SaveCalFactorsToFile(RF_PERFORMANCE_HIGH_SNR, false, m_SNR_Measurements);
    
    //there are seperate cal factors for High LNR and High SNR mode for source split path
    if(m_splitMode)
    {
        SaveCalFactorsToFile(RF_PERFORMANCE_HIGH_LINEARITY, true, m_LNR_Measurements_SPLIT);
        SaveCalFactorsToFile(RF_PERFORMANCE_HIGH_SNR, true, m_SNR_Measurements_SPLIT);
    }
}

void RFMUXSourceAlgs::FillPlotData(Plottable::PlotTable* plotTable, std::map<int, std::map<double, SourceDataTable*>>& sourceTables)
{
    std::map<int, std::map<double, SourceDataTable*>>::iterator iter;
    int pinIndex = 0;
    for (iter = sourceTables.begin(); iter != sourceTables.end(); ++iter)
    {
        int port_num = iter->first;             
        int portMod = port_num % RFMUX_PORT_MODULES ;
        int redDragonPortNum = RFMUX_REFPORT_START + ( portMod == 0 ? RFMUX_PORT_MODULES : portMod);         
        int freqIndex = 0;
        std::map<double, SourceDataTable*>::iterator iter2;
        for (iter2 = iter->second.begin(); iter2 != iter->second.end(); ++iter2)
        {
            double frequency = iter2->first;
            double* srcCalfators = iter2->second->GetSourceCalFactor();
            double* srcInputLevel = iter2->second->GetInputSrcLevel();

            for (int index = 0; index < m_dataSize; index++)
            {            
                if (srcCalfators[index] > UNSUPPORTED_LEVEL)
                {
                    plotTable->access(pinIndex, freqIndex, index) = srcInputLevel[index] + srcCalfators[index] ;
                }
                else
                    plotTable->access(pinIndex, freqIndex, index) = 0;
                                       
            }
            freqIndex++;
       }
       pinIndex++;
    }
}


void RFMUXSourceAlgs::FillPlotData(Plottable::PlotTable* plotTable, bool isSNR, bool isSplitMode)
{
    if(isSplitMode)
    {
        if(isSNR)
        {
            FillPlotData(plotTable, m_SNR_Measurements_SPLIT);
        }
        else
        {
            FillPlotData(plotTable, m_LNR_Measurements_SPLIT);
        }
        
    }
    else
    {    
        if(isSNR)
        {
            FillPlotData(plotTable, m_SNR_Measurements);
        }
        else
        {
            FillPlotData(plotTable, m_LNR_Measurements);
        }
    }
}

