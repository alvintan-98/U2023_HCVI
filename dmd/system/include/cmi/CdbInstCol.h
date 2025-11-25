#ifndef INCLUDE_CDB_CSCInstCol_H_HEADER_INCLUDED
#define INCLUDE_CDB_CSCInstCol_H_HEADER_INCLUDED
#include <vector>
#include "CdbInstDeps.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"

// This is the base class for command data model. The marshal() and unmarshal() are virtual function
// All derived class need to improve the two methods. This class implements generating and parsing 
// XML documents.
class CSCCdbInstCol : public CSCCmdResult
{
 public:
   CSCCdbInstCol();


   CSCCdbInstCol &operator=(const CSCCdbInstCol &data);
   virtual ~CSCCdbInstCol();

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
   std::vector <CSCCdbInstDeps *> getInstrumentDepends() const  { return m_instrumentDepends; }
   unsigned int getDbVersion() const { return m_version; }
  

   CSCCdbInstDeps* findInstrumentByName(const std::string &name);



   void removeInstrumentDepends(const CSCCdbInstDeps * depends);
   void removeAllInstrumentDepends();

   void clear();

  private:
    void copyData(const CSCCdbInstCol &inData);
    
    // output result buffer.
    std::string m_buffer;

    // Version of the database
    unsigned int m_version;

    // The array of dependencies for all supported instruments
    std::vector <CSCCdbInstDeps *> m_instrumentDepends;
};

#endif /* INCLUDE_CDB_CSCInstCol_H_HEADER_INCLUDED */
