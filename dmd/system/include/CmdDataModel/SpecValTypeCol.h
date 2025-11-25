#ifndef INCLUDE_CMD_DATA_MODEL_CSCSpecValTypeCollection_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_CMD_DATA_MODEL_CSCSpecValTypeCollection_H_HEADER_INCLUDED_C0009D2C
#include <map>
#include "SpecValType.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"

// This is spec value type collection. The marshal() and unmarshal() are virtual function
// All derived class need implement the two methods. This class implements generating and parsing 
// XML documents.

class CSCSpecValTypeCol : public CSCCmdResult
{
 public:


   CSCSpecValTypeCol &operator=(const CSCSpecValTypeCol &data);

   // Description:
   // Generate the pure string format, and can direct output the stdOut.
    virtual std::string toString();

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

    virtual void serialize(std::iostream& stream, bool bSave, void* pParam);

   void append(CSCSpecValType *specValType);


   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::SpecValTypeCol; }

   CSCSpecValTypeCol(); 

   bool addSpecValType(CSCSpecValType* var); 

    
   const std::map<std::string, CSCSpecValType *> &getSpecValTypes() const  { return m_specValTypes; }


   virtual ~CSCSpecValTypeCol();

   virtual std::string toSTILString()const;

  private: 
    void clear();
    void copyData(const CSCSpecValTypeCol &inData);
   // output result buffer.
  
   std::string m_buffer;
   
   std::map<std::string, CSCSpecValType *> m_specValTypes;

};

#endif 
