#ifndef INCLUDE_SHMOOENGINE_CSCShmooTestMethodData_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCShmooTestMethodData_H_HEADER_INCLUDED_C0009D2C
#include <string>
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "CscDmdApi.h"

// This is base class for shmoo parameter data model. 
//##ModelId=408FEF1A02AE
class CSCShmooTestMethodData : public CSCCmdResult
{
 public:
    //##ModelId=408FEF220312
   CSCShmooTestMethodData() ;

    //##ModelId=408FEF22031C
   CSCShmooTestMethodData(const CSCShmooTestMethodData &inData);

    //##ModelId=408FEF22031E
   CSCShmooTestMethodData & operator=(const CSCShmooTestMethodData &inData);

    //##ModelId=408FEF220327
   virtual ~CSCShmooTestMethodData() {};

    //##ModelId=408FEF220329
   void setTestMethodName(const std::string &name) { m_testMethodName = name;}
    //##ModelId=408FEF220332
   std::string getTestMethodName() const { return m_testMethodName;}
    //##ModelId=408FEF22033C
   void setTestMethodType(const CSC::DMD::CSCShmooTestMethods type) { m_testMethodType = type; }
    //##ModelId=408FEF220345
   CSC::DMD::CSCShmooTestMethods getTestMethodType() const { return m_testMethodType;}
   // set signal name.
    //##ModelId=408FEF220347
    void setSignalName(const std::string &name) { m_signalName = name; }
   //get signal name.
    //##ModelId=408FEF220350
    std::string getSignalName() const { return m_signalName;}
   
	virtual bool isMeasure() const = 0;

    //##ModelId=408FEF220359
   virtual void marshal(DOMElement *elem) ;
    //##ModelId=408FEF220363
   virtual void unmarshal(DOMElement *elem) ;
    //##ModelId=408FEF220366
  // virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::ShmooTestMethodData; }
   cscCmdData::eXMLObjectType getObjType() const = 0;
 protected:
    //##ModelId=408FEF22036E
   virtual void copyData(const CSCShmooTestMethodData &inData);

    //##ModelId=408FEF2202F5
     std::string m_testMethodName;
    //##ModelId=408FEF2202FE
     CSC::DMD::CSCShmooTestMethods m_testMethodType;
    //##ModelId=408FEF220308
     std::string m_signalName;
};

#endif /* INCLUDE_SHMOOENGINE_CSCShmooTestMethodData_H_HEADER_INCLUDED_C0009D2C */
