#ifndef INCLUDE_SHMOOENGINE_CSCSpecValType_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCSpecValType_H_HEADER_INCLUDED_C0009D2C
#include <vector>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"


// This is spec value type. The marshal() and unmarshal() are virtual function
// All derived class need implement the two methods. This class implements generating and parsing 
// XML documents.

class CSCSpecValType : public CSCCmdResult
{
 public:


   CSCSpecValType &operator=(const CSCSpecValType &data);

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

   // check if the value type matches the current object.
    bool isMatch(CSCSpecValType *specValType);


   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::SpecValType; }

   CSCSpecValType() :
      m_buffer(""),
      m_name(""),
      m_type(CSC::DMD::SPEC_TYP)
   {
   }

   CSCSpecValType(const std::string &name): 
      m_buffer(""),
      m_name(name),
      m_type(CSC::DMD::SPEC_TYP)
   {
   }

   void setName(const std::string &name) { m_name = name; }
    
   std::string  getName() const { return m_name; }

   void setValType(const CSC::DMD::CSCSpecValueType type) { m_type = type; }

   CSC::DMD::CSCSpecValueType getValType() const { return m_type; }

   virtual ~CSCSpecValType();

   virtual std::string toSTILString()const;

  private: 
    void clear();
    void copyData(const CSCSpecValType &inData);

    // output result buffer.
    std::string m_buffer;
    // 
    std::string  m_name;
    // value type: SPEC_MIN, SPEC_MAX, SPEC_TYP, SPEC_MEAS.
    CSC::DMD::CSCSpecValueType m_type; 
};

#endif /* INCLUDE_SHMOOENGINE_CSCSpecValType_H_HEADER_INCLUDED_C0009D2C */
