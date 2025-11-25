#ifndef INCLUDE_SHMOOENGINE_CSCbinDef_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCbinDef_H_HEADER_INCLUDED_C0009D2C
#include <vector>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"


// This is the bin definition class. 

class CSCBinDef : public CSCCmdResult
{
 public:


   CSCBinDef &operator=(const CSCBinDef &data);

   // Description:
   // Generate the pure string format, and can direct output the stdOut.
    //##ModelId=41B0ADC9013D
    virtual std::string toString();

   // Description
   // It converts the setup data into DOM elements. 
   // Parameters: 
   //            rootElement - the DOM root element to start with.
   //##ModelId=41B0ADC9013F
    virtual void marshal(DOMElement * rootElement);

   // Description:
   // It unmarshal the DOM doc, and fill in the data object. 
   // Parameters:
   //         rootElement - the element to be unpacked.   
   //##ModelId=41B0ADC90149
    virtual void unmarshal(DOMElement * rootElement);


    //##ModelId=41B0ADC901C1
   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::BinDef; }

    //##ModelId=41B0ADC901CA
   CSCBinDef() :
      m_buffer(""),
      m_name(""),
      m_number(0),
      m_attr(CSC::DMD::PASS),
      m_descript("")
   {
   }

   CSCBinDef(const std::string &name, const unsigned int number, const CSC::DMD::CSCControlFlags flag, const std::string &descript) :
      m_buffer(""),
      m_name(name),
      m_number(number),
      m_attr(flag),
      m_descript(descript)
   {
   }

   void setName(const std::string &name) { m_name = name; }
    
   std::string  getName() const { return m_name; }

   void setNumber(const unsigned int number) { m_number = number; }

   unsigned int getNumber() const { return m_number; }

   void setAttribute(const CSC::DMD::CSCControlFlags flag) { m_attr = flag;
   }

   CSC::DMD::CSCControlFlags getAttribute() const { return m_attr;
   }
   void setDescript(const std::string &descript) { m_descript = descript; }

   std::string getDescript() const { return m_descript; }

   virtual ~CSCBinDef();

  private: 
    void copyData(const CSCBinDef &inData);
   // output result buffer.
  
    std::string m_buffer;
   
   std::string  m_name;
   unsigned int m_number; 
   CSC::DMD::CSCControlFlags m_attr;
   std::string m_descript;
};

#endif /* INCLUDE_SHMOOENGINE_CSCbinDef_H_HEADER_INCLUDED_C0009D2C */
