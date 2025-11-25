#ifndef INCLUDE_CMD_DATA_MODEL_CSCSpecDependVarCollection_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_CMD_DATA_MODEL_CSCSpecDependVarCollection_H_HEADER_INCLUDED_C0009D2C
#include <map>
#include "SpecDependVar.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"

// This is spec category collection. The marshal() and unmarshal() are virtual function
// All derived class need improve the two methods. This class implements generating and parsing 
// XML documents.

class CSCSpecDependVarCol : public CSCCmdResult
{
 public:


   CSCSpecDependVarCol &operator=(const CSCSpecDependVarCol &data);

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

   void append(CSCSpecDependVar *specVar) { m_specVars.push_back(specVar); }


   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::SpecDependVarCol; }

   CSCSpecDependVarCol(); 

   std::vector<CSCSpecDependVar *> getSpecDependVars() const  { return m_specVars; }
   virtual ~CSCSpecDependVarCol();

  private: 
    void copyData(const CSCSpecDependVarCol &inData);
   // output result buffer.
  
    std::string m_buffer;
   
    std::vector<CSCSpecDependVar *> m_specVars;

};

#endif 
