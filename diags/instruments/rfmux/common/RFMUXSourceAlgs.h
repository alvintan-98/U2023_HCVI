/*
 * @file RFMUXSourceAlgs.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          11/17/2023           Created.
 *
 */


#pragma once
#include <UnisonDiag.h>
#include <Unison.h>
#include "UnisonDlog.h"
#include "../../common/support/PlotTable.h"


class RFMUXCalUtilities
{
public:
    static void SetSource(){};
	static void ConnectALB(){};
	static void MeasureALBPowerSensorReading(){};
    static void SetMeasure() {};
	static void MeasureALBLoopbackReading() {};

	static void SetSource(const PinM &pin, FloatS level, FloatS frequency, RFPerformanceS PerfMode, double settlingTime, BoolS& usedInterpolation);
	static void ConnectALB(const PinM &srcPin, double settlingTime, const PinM &msrPin = UTL_VOID);
	static FloatM MeasureALBPowerSensorReading(const PinM &pin, FloatS level, FloatS frequency, int maxAverages);    
    static void SetMeasure(const PinM &msrPin,  FloatS level, FloatS frequency, double settlingTime, double numAvgs);
    static FloatM MeasureALBLoopbackReading(const PinM &msrPin);
	static void ConnectLoopbackALB(const PinM &srcPin, const PinM &msrPin, double settlingTime);
    static BoolM1D CheckForOverrange(const PinML &msrPins);
    static double GetRDSrcTemperature(int portNum, int location = 1);
    static double GetPMESrcTemperature(int portNum);
    
};


class SourceDataTable
{
private:
	double* m_inputSrcLevel;
	double* m_refMeasuredOuput;
	double* m_loopbackMeasuredOutput;
	double* m_sourceCalFactor;
    double* m_sourceLimits; 
    double m_rd_temperature;
    double m_portexp_temperature;
    
	unsigned int m_dataSize;

public:

	SourceDataTable(unsigned int m_dataSize);
	~SourceDataTable();
	
	void SetInputSrcLevel(const std::vector<double>& srcLevels);
	void SetRefMeasuredLevels(const std::vector<double>& refLevels);
	void SetLoopbackMeasuredLevels(const std::vector<double>& loopbackResults);
	void SetSourceCalFactor(const std::vector<double>& loopbackResults);
    void SetSourceLimits(const std::vector<double>& srcLimits);
    void SetRDTemp(double tempVal)
    {
        m_rd_temperature = tempVal;
    }
    void SetPMETemp(double tempVal)
    {
        m_portexp_temperature = tempVal;
    }
    
    double GetRDTemp()
    {
        return m_rd_temperature;
    }
    
    double GetPMETemp()
    {
        return m_portexp_temperature;
    }
    
	double* GetInputSrcLevel();
	double* GetRefMeasuredLevels();
	double* GetLoopbackMeasuredLevels();
	double* GetSourceCalFactor();
	double* GetSourceLimits();
	

	void DumpInfo(std::ostream& os);
};


class RFMUXSourceAlgs
{
public:
	RFMUXSourceAlgs(bool isCalMode,
                    bool splitMode,
                    unsigned int dataSize,
                    bool debugEnabled,
                    RF_NOMINAL_CAL_FACTOR srcNominalMode,
                    RF_NOMINAL_CAL_FACTOR msrNominalMode,
                    bool datalogTemperature);

	void InitializeDataTable(int portNum, double freq, bool splitMode);
	void SetInputSrcLevels(int portNum, double freq, bool isSNR, std::vector<double> inputSrcLevels, bool splitMode = false);
    void SetSrcLimits(int portNum, double freq, bool isSNR, std::vector<double> srcLimits, bool splitMode = false);
    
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
	void SetDatalogger(DCV::UnisonDlog *pDatalogger)
	{
        m_pDatalogger = pDatalogger;
	}
	void StartSourceAlgs(); 
	void CleanupDataTable();
	void DumpInfo(std::ostream& os);
    void SaveCalFactorsToFile(bool clearCalData = false);
    void FillPlotData(Plottable::PlotTable* plotTable, bool isSNR, bool isSplitMode = false);

private:
      const StringS m_sourceSetupName = "SourceCalSetup";
      
      const double m_sourceSettingTime = 0.005; // 5msec
      const double m_albSettingTime = 0.05; // 50msec
      const unsigned short RFMUX_REFPORT_START = 24;
      const unsigned short RFMUX_PORT_MODULES = 8;
      
      DCV::UnisonDlog *m_pDatalogger;  
  
      std::map<int, std::map<double, SourceDataTable*>> m_LNR_Measurements;
      std::map<int, std::map<double, SourceDataTable*>> m_SNR_Measurements;
      
      std::map<int, std::map<double, SourceDataTable*>> m_LNR_Measurements_SPLIT;
      std::map<int, std::map<double, SourceDataTable*>> m_SNR_Measurements_SPLIT;
      
   
      std::map<int, PinM> m_portNumToPinName;
      std::map<int, PinM> m_portNumToLoopbackPinName;
      std::map<int, int> m_loopbackPairs;

      bool m_isCalMode;
      bool m_splitMode;
      bool m_debugEnabled;
      bool m_datalogTemperature;
      
      unsigned int m_dataSize;
      RF_NOMINAL_CAL_FACTOR m_srcNominalMode;
      RF_NOMINAL_CAL_FACTOR m_msrNominalMode;

      
      void CreateSourceSetup(const PinM &srcPin, const PinM &msrPin, bool splitMode = false);
      void CreatePinNames(std::vector<int>& portList);
      void CreateLoopbackPinPairs(std::vector<int>& portList, std::vector<int>& PairList);
      double GetRDSrcPathGainCalfactor(int rdPort, int srcPath, UnsignedS toneMode, UnsignedS genOpt, FloatS freq, int adj = 0);
      void DatalogResults(int testID, const PinM &srcPin, int portNum, double result, double level, double freq, int srcPath, StringS testName, double limit);
                           
      void DatalogLoopbackResults(int testID, const PinM &srcPin, int portNum, double result, double level, double freq, int srcPath, StringS testName, double limit);
      void DoSourceRefMeasurement(int port_num,
                                const std::map<int, std::map<double, SourceDataTable*>>::iterator& iter,
                                RFPerformanceS perfMode, 
                                bool splitMode = false);
                                                
      void DoLoopbackMeasurement(int port_num,
                                const std::map<int, std::map<double, SourceDataTable*>>::iterator& iter,
                                RFPerformanceS perfMode,
                                bool splitMode = false);
      
      void DoReferenceMeasurement(int port_num);
      void DoLoopbackMeasurement(int port_num);
      void SaveCalFactorsToFile(RFPerformanceS perfMode, bool splitMode, std::map<int, std::map<double, SourceDataTable*>>& sourceTables);
      void CleanupDataTable(std::map<int, std::map<double, SourceDataTable*>>& sourceTables);
      void FillPlotData(Plottable::PlotTable* plotTable, std::map<int, std::map<double, SourceDataTable*>>& sourceTables);
      void DatalogTemperature(int testID, int portNum, PinM &srcPin, double result,double target,double lowLimit,
                             double highLimit,
                             StringS testName);
         
};
