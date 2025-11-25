#ifndef INCLUDE_CDB_CSCDefaultCol_H_HEADER_INCLUDED
#define INCLUDE_CDB_CSCDefaultCol_H_HEADER_INCLUDED
#include <vector>
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"
#include "CdbInstDeps.h"
#include "CdbSoftwareDepends.h"

// This is the base class for command data model. The marshal() and unmarshal() are virtual function
// All derived class need to improve the two methods. This class implements generating and parsing 
// XML documents.
class CSCCdbDefaultCol : public CSCCmdResult
{
 public:
   CSCCdbDefaultCol() { m_softwareDeps = 0; }
 

   CSCCdbDefaultCol &operator=(const CSCCdbDefaultCol &data);
   virtual ~CSCCdbDefaultCol();

   // Generate the pure string format, and can direct output the stdOut.
    virtual std::string toString();

   // Convert the instrument data into DOM elements. 
   //            rootElement - the DOM root element to start with.
    virtual void marshal(DOMElement * rootElement);

   // Unmarshal the DOM doc, and fill in the data object. 
   //         rootElement - the element to be unpacked.
    virtual void unmarshal(DOMElement * rootElement);


   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CdbInstrumentCollection; }

   bool addInstDeps(CSCCdbInstDeps* depends);
   std::vector <CSCCdbInstDeps *> getInstDeps() const  { return m_instrumentDeps; }
   CSCCdbSoftwareDepends* getSoftwareDeps() const { return m_softwareDeps; }
   void setSoftwareDeps(CSCCdbSoftwareDepends* swDeps) { m_softwareDeps = swDeps; }
   
  

   CSCCdbInstDeps* findInstrument(const std::string &name, const int module, const int slot);

   void removeInstrumentDepends(const CSCCdbInstDeps * depends);
   void removeAllInstrumentDepends();

  private:
    void copyData(const CSCCdbDefaultCol &inData);
    
    // output result buffer.
    std::string m_buffer;

    std::vector <CSCCdbInstDeps *> m_instrumentDeps;
    CSCCdbSoftwareDepends *m_softwareDeps;
};

#endif /* INCLUDE_CDB_CSCDefaultCol_H_HEADER_INCLUDED */
