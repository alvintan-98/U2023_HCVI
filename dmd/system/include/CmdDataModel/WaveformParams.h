#ifndef INCLUDE_CMDDATAMODEL_CSCCmdWaveformTESTParams_H_HEADER_INCLUDED_BFA5C005
#define INCLUDE_CMDDATAMODEL_CSCCmdWaveformTESTParams_H_HEADER_INCLUDED_BFA5C005
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CSCCmdDataDefs.h"
#include <string>
#include <vector>
#include <map>
#include "CmdResult.h"
#include "CscDmdApi.h"
#include "CSCWaveToolCompareLevel.h"

// The class saves the CmdWaveformParams for one run. 
class CSCCmdWaveformParams : public CSCCmdResult
{
  public:  
   // Description
   // It converts the setup data into DOM elements. 
   // Parameters: 
   //            rootElement - the DOM root element to start with.
    virtual void marshal(DOMElement * rootElement);

   // Description:
   // It unmarshal the DOM doc, and fill in the data object. 
   // Parameters:
   //         rootElement - the element to be unpacked.
    virtual void unmarshal(DOMElement * rootElement);

   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::WaveformParams; }
    void setStartCycle(long long cycle ) { m_startCycle = cycle; }
    long long getStartCycle() const{ return m_startCycle; }
    void setStartAddress(const std::string & addr ) { m_startAddress = addr; } 
    std::string getStartAddress() const{ return m_startAddress; }
    void setStopAddress(const std::string & addr ) { m_stopAddress = addr; } 
    std::string getStopAddress() const{ return m_stopAddress; }
    void setStopCycle(long long cycle ) { m_stopCycle = cycle; }
    long long getStopCycle() const { return m_stopCycle; }
    void setStartTime(long long timeVal) { m_startTime = timeVal; } 
    long long getStartTime() const { return m_startTime; } 
    void setStopTime(long long timeVal) { m_stopTime = timeVal; } 
    long long getStopTime() const { return m_stopTime; }
    void setFailBefore(long long cycle) { m_failBefore = cycle; }
    long long getFailBefore() const { return m_failBefore; }
    void setFailAfter(long long cycle) { m_failAfter = cycle; }
    long long getFailAfter() const { return m_failAfter; }

    void setStartVecIter(long long vecIter ) { m_startVecIter = vecIter; }
    long long getStartVecIter() const{ return m_startVecIter; }
    void setStopVecIter(long long vecIter ) { m_stopVecIter = vecIter; }
    long long getStopVecIter() const{ return m_stopVecIter; }
    void setStartScanOffset(long long scanOffset ) { m_startScanOffset = scanOffset; }
    long long getStartScantOffset() const{ return m_startScanOffset; }
    void setStopScantOffset(long long scanOffset ) { m_stopScanOffset = scanOffset; }
    long long getStopScantOffset() const{ return m_stopScanOffset; }
    
    void setSigNames(const std::vector<std::string> &sigNames) { m_sigNames = sigNames; }
    const std::vector<std::string> &getSigNames() { return m_sigNames; }
    void setActualSigNames(const std::vector<std::string> &sigNames) { m_actualSigNames = sigNames; }
    const std::vector<std::string> &getActualSigNames() { return m_actualSigNames; }

    void setCompareLevels(const std::string &signal, double hi, double lo, double range) {
       std::map<std::string, CSCWaveToolCompareLevel*>::iterator pos;
       if ( (pos = m_compareLevelData.find(signal)) != m_compareLevelData.end()) {
          pos->second->setCompareLevels(hi, lo, range);
       }
       else {
          m_compareLevelData.insert(make_pair(signal, new CSCWaveToolCompareLevel(signal, hi, lo, range)));
       }
       return;
    }
    const std::map<std::string, CSCWaveToolCompareLevel *> & getCompareLevels() { return m_compareLevelData; }
    bool getCompareLevel(const std::string &signal, double &hi, double &lo, double &range) {
       std::map<std::string, CSCWaveToolCompareLevel*>::iterator pos;
       if ( (pos = m_compareLevelData.find(signal)) != m_compareLevelData.end()) {
          pos->second->getCompareLevels(hi, lo, range);
          return true;
       }
       return false;
    }
    void setSite(unsigned int site) { m_site = site; }
    unsigned int getSite() { return m_site; }

    void setCaptureMode(unsigned int mode) { m_captureMode = mode; }
    unsigned int getCaptureMode() { return m_captureMode; }

    void setStep(double step) { m_step = step; }
    double getStep() { return m_step; }

    CSCCmdWaveformParams() :
     m_startCycle (-1),
     m_stopCycle (-1),
     m_startTime (-1),
     m_stopTime (-1),
     m_failBefore (-1),
     m_failAfter (-1),
     m_site (0),
     m_step(1.0e-9),
     m_captureMode (0),
     m_startVecIter (-1),
     m_stopVecIter (-1),
     m_startScanOffset (-1),
     m_stopScanOffset (-1){ };


    CSCCmdWaveformParams & operator=(const CSCCmdWaveformParams &inData);

    ~CSCCmdWaveformParams();

  private:
    void copyData(const CSCCmdWaveformParams &inData);
    void cleanup();
    long long m_startCycle;
    long long m_stopCycle;
    long long m_startTime;
    long long m_stopTime;
    long long m_failBefore;
    long long m_failAfter;
    std::string m_startAddress;
    std::string m_stopAddress;
    unsigned int m_site;
    double m_step;
    unsigned int m_captureMode;
    std::vector<std::string> m_sigNames;
    std::vector<std::string> m_actualSigNames;
    std::map<std::string, CSCWaveToolCompareLevel *> m_compareLevelData;
    long long m_startVecIter;  //iteration value if start vector is inside a loop
    long long m_stopVecIter;   //iteration value if stop vector is inside a loop
    long long m_startScanOffset;//offset cycle value from the start vector or start vector is inside a scan block
    long long m_stopScanOffset; //offset cycle value from the stop vector or if stop vector is inside a scan block
};
#endif

