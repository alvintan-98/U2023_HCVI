#ifndef INCLUDE_CDB_CSCSysconInfo_H_HEADER_INCLUDED
#define INCLUDE_CDB_CSCSysconInfo_H_HEADER_INCLUDED
#include <vector>
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"
#include "CdbSoftwareDepends.h"
#include "CmdTestHeadInfoCol.h"

// This is the base class for command data model. The marshal() and unmarshal() are virtual function
// All derived class need to improve the two methods. This class implements generating and parsing 
// XML documents.
class CSCSysconInfo : public CSCCmdResult
{
 public:
   CSCSysconInfo() { m_hostInfo = 0; m_testHeadInfoCol = 0; m_testerMode = "offline"; }
  


   CSCSysconInfo &operator=(const CSCSysconInfo &data);
   virtual ~CSCSysconInfo();

   // Generate the pure string format, and can direct output the stdOut.
    virtual std::string toString();

   // Convert the instrument data into DOM elements. 
   //            rootElement - the DOM root element to start with.
    virtual void marshal(DOMElement * rootElement);

   // Unmarshal the DOM doc, and fill in the data object. 
   //         rootElement - the element to be unpacked.
    virtual void unmarshal(DOMElement * rootElement);

   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::SysconInfo; }

   CSCCdbSoftwareDepends* getHostInfo() const { return m_hostInfo; }
   CSCCmdTestHeadInfoCol* getTestHeadInfoCol() const { return m_testHeadInfoCol; }
   std::string getTesterMode() const { return m_testerMode; }
   void setTesterMode(const std::string mode) { m_testerMode = mode; }
   void setHostInfo(CSCCdbSoftwareDepends *hostInfo) { m_hostInfo = hostInfo; }
   void setTestHeadInfoCol(CSCCmdTestHeadInfoCol *THCol) { m_testHeadInfoCol = THCol; } 

  private:
    void copyData(const CSCSysconInfo &inData);
    
    std::string m_testerMode; 
    CSCCdbSoftwareDepends *m_hostInfo;
    CSCCmdTestHeadInfoCol *m_testHeadInfoCol;
};

#endif /* INCLUDE_CDB_CSCDefaultCol_H_HEADER_INCLUDED */
