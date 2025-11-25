#ifndef INCLUDE_SHMOOENGINE_CSCSpecSelectorCol_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCSpecSelectorCol_H_HEADER_INCLUDED_C0009D2C
#include <map>
#include "SpecSelector.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"

// This is spec selector collection. The marshal() and unmarshal() are virtual function
// All derived class need implement the two methods. This class implements generating and parsing 
// XML documents.

class CSCSpecSelectorCol : public CSCCmdResult
{
 public:


   CSCSpecSelectorCol &operator=(const CSCSpecSelectorCol &data);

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

   // append the spec selector to existing one.
    void append(CSCSpecSelector *specSelector);

    // append the spec selector collection to existing one.
    void append(CSCSpecSelectorCol *specSelectorCol);


   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::SpecSelectorCol; }

   bool addSpecSelector(CSCSpecSelector* spec) ;

    
   const std::map <std::string, CSCSpecSelector *> &getSpecSelectors() const  { return m_specSelectors; }

   CSCSpecSelector * getSpecSelector(const std::string &name);

   CSCSpecSelectorCol();
 
   virtual ~CSCSpecSelectorCol();


	void removeAllSpecSelector();

	virtual std::string toSTILString()const;

  private: 
   void clear();
   void copyData(const CSCSpecSelectorCol &inData);
   // output result buffer.
   std::string m_buffer;
   
   std::map <std::string, CSCSpecSelector *> m_specSelectors;

};

#endif /* INCLUDE_SHMOOENGINE_CSCSpecSelectorCol_H_HEADER_INCLUDED_C0009D2C */
