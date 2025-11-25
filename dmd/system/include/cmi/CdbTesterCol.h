#ifndef INCLUDE_CDB_CSCTesterCol_H_HEADER_INCLUDED
#define INCLUDE_CDB_CSCTesterCol_H_HEADER_INCLUDED
#include <vector>
#include "CdbReleaseConfigs.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"

// This is the base class for command data model. The marshal() and unmarshal() are virtual function
// All derived class need to improve the two methods. This class implements generating and parsing 
// XML documents.
class CSCCdbTesterCol : public CSCCmdResult
{
 public:
   CSCCdbTesterCol();


   CSCCdbTesterCol &operator=(const CSCCdbTesterCol &data);
   virtual ~CSCCdbTesterCol();

   // Generate the pure string format, and can direct output the stdOut.
    virtual std::string toString();

   // Convert the release configuration data into DOM elements. 
   //            rootElement - the DOM root element to start with.
    virtual void marshal(DOMElement * rootElement);

   // Unmarshal the DOM doc, and fill in the data object. 
   //         rootElement - the element to be unpacked.
    virtual void unmarshal(DOMElement * rootElement);


   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CdbTesterCollection; }

   bool addReleaseConfigs(CSCCdbReleaseConfigs* configs);
   std::vector <CSCCdbReleaseConfigs *> getReleaseConfigs() const  { return m_releaseConfigs; }
   
   CSCCdbReleaseConfigs* findReleaseByName(const std::string &name);

   void removeReleaseConfigs(const CSCCdbReleaseConfigs * configs);
   void removeAllReleaseConfigs();

  private:
    void copyData(const CSCCdbTesterCol &inData);
    
    // output result buffer.
    std::string m_buffer;

    std::vector <CSCCdbReleaseConfigs *> m_releaseConfigs;
};

#endif /* INCLUDE_CDB_CSCTesterCol_H_HEADER_INCLUDED */
