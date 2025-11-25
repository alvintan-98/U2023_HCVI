#ifndef INCLUDE_CMDDATAMODEL_CSCCmdWaveformTESTRESULT_H_HEADER_INCLUDED_BFA5C005
#define INCLUDE_CMDDATAMODEL_CSCCmdWaveformTESTRESULT_H_HEADER_INCLUDED_BFA5C005
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CSCCmdDataDefs.h"
#include <string>
#include "CmdResult.h"
#include "TstExecCmd.h"
#include <iostream>
#include "CscDmdApi.h"

// The class saves the CmdWaveform for one run. It has status to indicate last
// run result or not.
class CSCCmdWaveformResult : public CSCCmdResult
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

   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::WaveformResult; }
    // set the run status.
    void setStatus(
        // it can be EVENT_FINISH, EVENT_OK.
        CSC::DMD::CSCCommandStatus status) {
	    m_status = status;
    }

    // return the current CmdWaveform  run status.
    CSC::DMD::CSCCommandStatus getStatus() const {
	    return m_status;
    }

    void setWaveData(const std::string &data) {
       m_waveData = data;
    }

    std::string getWaveData() const {
       return m_waveData;
    }

    void setRunStatus(CSC::DMD::CSCControlFlags status) {
       m_runStatus = status;
    }

    CSC::DMD::CSCControlFlags getRunStatus() { return m_runStatus; }

    void setErrMsg(const std::string &msg) { m_errmsg = msg; }

    std::string getErrMsg() const { return m_errmsg; }

    CSCCmdWaveformResult() { m_waveData.clear(); m_errmsg.clear();  m_status = CSC::DMD::EVENT_OK; m_runStatus = CSC::DMD::OFF; }


    CSCCmdWaveformResult & operator=(const CSCCmdWaveformResult &inData);

    static const std::string &getTriLevelStr() { return m_triLevelStr; }

    static const std::string &getScopeStr() { return m_scopeStr; }

    ~CSCCmdWaveformResult();

  private:
    void copyData(const CSCCmdWaveformResult &inData);

    CSC::DMD::CSCCommandStatus m_status;

    std::string m_waveData;

    CSC::DMD::CSCControlFlags m_runStatus;

    std::string m_errmsg;

    static std::string m_triLevelStr;
    
    static std::string m_scopeStr;
};
#endif

