#ifndef INCLUDE_CSC_DATA_CMD_UPDATE_NOTICE_
#define INCLUDE_CSC_DATA_CMD_UPDATE_NOTICE_
#include <string>
#include "CmdResult.h"
#include "CSCBasicTypes.h"

namespace csc {

enum CSCToolsUpdateType {
    CSC_UNKNOWN,
    CSC_TIMING,
    CSC_DCLEVELS,
    CSC_DPS,
    CSC_PINPMU,
    CSC_VIS,
    CSC_SEQ,
    CSC_LOAD,
    CSC_TEST,
    CSC_SPEC,
    CSC_DIBU,
    CSC_APG,
    CSC_LDI,
    CSC_HDVI,
    CSC_DCM,
    CSC_DSM,
    CSC_ADC,
    CSC_PAT,
    CSC_VFM,
    CSC_HRAM,
    CSC_TMS,
    CSC_MWAVE,
    CSC_EVENT,
};

enum CSCCmdHost {
    CSC_CMD_LINE,
    CSC_ITE,
    CSC_VISUALIZE_TOOL,
    CSC_PATTERN_TOOL,
    CSC_SPEQ_TOOL,
    CSC_SHMOO_TOOL
};

} // namespace csc

class CSCCmdUpdateNotice : public CSCCmdResult
{
 public:
   CSCCmdUpdateNotice();


   CSCCmdUpdateNotice(const CSCCmdUpdateNotice &inData);

   CSCCmdUpdateNotice &operator=(const CSCCmdUpdateNotice &inData);

   void marshal(DOMElement *root);

   void unmarshal(DOMElement *root);

   cscCmdData::eXMLObjectType getObjType() const  {return cscCmdData::CmdUpdateNotice; }

   void setSignal(const std::string &name) { m_signal = name;}
   void setUpdateType(csc::CSCToolsUpdateType type) { m_updateType = type; }
   void setCmdHost(csc::CSCCmdHost host) { m_cmdHost = host; }
   void setPatAddr(unsigned int addr) { m_patAddr  = addr; }

   std::string getSignal() const { return m_signal;}
   csc::CSCToolsUpdateType getUpdateType() { return m_updateType; }
   csc::CSCCmdHost getCmdHost() { return m_cmdHost; }
   unsigned int getPatAddr() { return m_patAddr; }
   virtual ~CSCCmdUpdateNotice();
 private:
   void copyData(const CSCCmdUpdateNotice &inData);
   // signal name
   //  this for visualize tool to update only related signals.
    std::string m_signal;
    // this is for telling tools to update corresponding information.
    // Load, Timing, DCLevels, VIS, PATTERN...
    csc::CSCToolsUpdateType m_updateType; 
    // tell the sending host does not update the data again.
    // For example, Visualize tool set the vih, but it does not update again.
    // so for each tool, before sending the command, need tell server, where
    // is the command came from.
    csc::CSCCmdHost m_cmdHost; //CMD_LINE, VISUAL_TOOL, PATTER_TOOL...
    // for pattern memory update.
    unsigned int  m_patAddr; 
    static csc::UINT32 m_initValue;
};

#endif /* INCLUDE_CSC_DATA_CMD_UPDATE_NOTICE_ */
