/*
 * @file RFMUXMeasureAlgs.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2024, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          02/17/2024           Created.
 *
 */


#pragma once
#include <UnisonDiag.h>
#include <Unison.h>
#include "UnisonDlog.h"


class RFMUXMeasureCalUtilities
{
public:
    static void SetSource() {};
    static void ConnectALB() {};
    static void MeasureALBPowerSensorReading() {};
    static void SetMeasure() {};
    static void MeasureALBLoopbackReading() {};

    static void SetSource(const PinM& pin, FloatS level, FloatS frequency, RFPerformanceS PerfMode, double settlingTime);
    static void ConnectALB(const PinM& srcPin, double settlingTime, const PinM& msrPin = UTL_VOID);
    static FloatM MeasureALBPowerSensorReading(const PinM& pin, FloatS level, FloatS frequency, int maxAverages);
    static void SetMeasure(const PinM& msrPin, FloatS level, FloatS frequency, double settlingTime, double numAvgs, RFPerformanceS perfMode, bool calMode, int filterComboNum = 9, BoolS& CheckForInterpolation=UTL_VOID);
    static FloatM MeasureALBLoopbackReading(const PinM& msrPin, IntS measurePort,  FloatS level, FloatS freq, FloatM& albGain, bool calMode, double& dutDSA, double& ifDSA, bool updateDSA=false);
    static void ConnectLoopbackALB(const PinM& srcPin, const PinM& msrPin, double settlingTime, bool calMode);
    static BoolM1D CheckForOverrange(const PinML& msrPins);
    static FloatM ReadAutoCalLBFactors(const PinM& srcPin, const PinM& msrPin, FloatS frequency, bool calMode);

};


class MeasureDataTable
{
private:
    double* m_inputMsrLevel;
    double* m_refMeasuredOuput;
    double* m_loopbackMeasuredOutput;
    double* m_measureCalFactor;
    double* m_measureLimits;
    int* m_measurePath;


    unsigned int m_dataSize;

public:

    MeasureDataTable(unsigned int m_dataSize);
    ~MeasureDataTable();

    void SetInputMsrLevel(const std::vector<double>& msrLevels);
    void SetRefMeasuredLevels(const std::vector<double>& refLevels);
    void SetLoopbackMeasuredLevels(const std::vector<double>& loopbackResults);
    void SetMeasureCalFactor(const std::vector<double>& loopbackResults);
    void SetMeasureLimits(const std::vector<double>& msrLimits);
    void SetMsrPath(const std::vector<int>& msrPaths);
    

    double* GetInputMsrLevel();
    double* GetRefMeasuredLevels();
    double* GetLoopbackMeasuredLevels();
    double* GetMeasureCalFactor();
    double* GetMeasureLimits();
    int* GetMeasurePath();

    void DumpInfo(std::ostream& os);
};


class RFMUXMeasureAlgs
{
public:
    RFMUXMeasureAlgs(bool isCalMode,
        unsigned int dataSize,
        bool debugEnabled,
        RF_NOMINAL_CAL_FACTOR srcNominalMode,
        RF_NOMINAL_CAL_FACTOR msrNominalMode);

    void InitializeDataTable(int portNum, double freq, bool splitMode);
    void SetInputMsrLevels(int portNum, double freq, bool isSNR, std::vector<double> inputMsrLevel);
    void SetMsrLimits(int portNum, double freq, bool isSNR, std::vector<double> msrLimits);

    void SetPortNumToPinNameList(std::map<int, PinM>& portToPinName)
    {
        m_portNumToPinName = portToPinName;
    }
    void SetPortNumToLoopbackPinNameList(std::map<int, PinM>& portToPinName)
    {
        m_portNumToLoopbackPinName = portToPinName;
    }
    void SetLoopbackPairs(std::map<int, int>& loopbackPairs)
    {
        m_loopbackPairs = loopbackPairs;
    }
    void SetDatalogger(DCV::UnisonDlog* pDatalogger)
    {
        m_pDatalogger = pDatalogger;
    }
    void StartMeasureAlgs();
    void DoReferenceMeasurement(int port_num);
    bool DoLoopbackMeasurement(int port_num);
    void CleanupDataTable();
    void DumpInfo(std::ostream& os);
    void SaveCalFactorsToFile(bool clearCalData = false);
    void SetMeasureCalFactors(int portNum, std::vector<double>& freqList);            
    
    void SetPerfMode(RFPerformanceS perfMode)
    {
        m_perfMode = perfMode;
    }

    void SetSourceLevel(FloatS sourceLevel)
    {
        m_sourceLevel = sourceLevel;
    }
    void SetFilterComboNum(int filterComboNum)
    {
        m_filterComboNum = filterComboNum;
    }
    int GetFilterComboNum()
    {
        return m_filterComboNum;
    }
    double* GetCalFactors(int port_num, double freq);
    
private:
    const StringS m_measureSetupName = "MeasureCalSetup";

    const double m_measureSettingTime = 0.005; // 5msec
    const double m_albSettingTime = 0.05; // 50msec
    const unsigned short RFMUX_REFPORT_START = 24;
    const unsigned short RFMUX_PORT_MODULES = 8;

    DCV::UnisonDlog* m_pDatalogger;

    std::map<int, std::map<double, MeasureDataTable*>> m_LNR_Measurements;
   

    std::map<int, PinM> m_portNumToPinName;
    std::map<int, PinM> m_portNumToLoopbackPinName;
    std::map<int, int> m_loopbackPairs;
    std::map<double, int> m_msrPath;
    

    bool m_isCalMode;
    bool m_debugEnabled;
    unsigned int m_dataSize;
    RF_NOMINAL_CAL_FACTOR m_srcNominalMode;
    RF_NOMINAL_CAL_FACTOR m_msrNominalMode;
    RFPerformanceS m_perfMode;
    FloatS m_sourceLevel;
    int m_filterComboNum;
    
    void CreateSourceSetup(const PinM& srcPin, const PinM& msrPin);
    void CreatePinNames(std::vector<int>& portList);
    void CreateLoopbackPinPairs(std::vector<int>& portList, std::vector<int>& PairList);
    void DatalogResults(int testID, const PinM& srcPin, int portNum, double result, double level, double freq, int srcPath, StringS testName, double limit);

    void DatalogLoopbackResults(int testID, const PinM& srcPin, int portNum, double result, double level, double freq, int srcPath, StringS testName, double limit);
    void DoSourceRefMeasurement(int port_num,
        const std::map<int, std::map<double, MeasureDataTable*>>::iterator& iter,
        RFPerformanceS perfMode);

    bool DoLoopbackMeasurement(int port_num,
        const std::map<int, std::map<double, MeasureDataTable*>>::iterator& iter,
        RFPerformanceS perfMode);

    void DoReferenceMeasurementConnectALB(int port_num);
    void DoLoopbackMeasurementConnectALB(int port_num);
    void SaveCalFactorsToFile(RFPerformanceS perfMode, std::map<int, std::map<double, MeasureDataTable*>>& measureTables);
    void CleanupDataTable(std::map<int, std::map<double, MeasureDataTable*>>& measureTables);
    void DatalogTemperature(int testID, int portNum, PinM& srcPin, double result, double target, double lowLimit,
        double highLimit,
        StringS testName);
        
    std::vector<double> GetDiscCalFrequencies(RF_PORT_DISCRIMINATOR discriminator, std::vector<double>& freqs);
    bool DoesFCSupportThisFreq(int filter_combo, double freq, bool isVector);
    
    double GetSourceLevel(double freq, double msrLvl);
};
