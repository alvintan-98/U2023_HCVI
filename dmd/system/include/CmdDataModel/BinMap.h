#ifndef INCLUDE_SHMOOENGINE_CSCbinMap_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCbinMap_H_HEADER_INCLUDED_C0009D2C
#include <vector>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"


// This is the bin definition class. 

class CSCBinMap : public CSCCmdResult
{
 public:


   CSCBinMap &operator=(const CSCBinMap &data);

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
   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::BinMap; }

    //##ModelId=41B0ADC901CA
   CSCBinMap() :
      m_buffer(""),
      m_softBin(""),
      m_hardBin(0)
   {
   }

   CSCBinMap(const std::string &name, const unsigned int number) :
      m_buffer(""),
      m_softBin(name),
      m_hardBin(number)
   {
   }

   void setSoftBin(const std::string &name) { m_softBin = name; }
    
   std::string  getSoftBin() const { return m_softBin; }

   void setHardBin(const unsigned int number) { m_hardBin= number; }

   unsigned int getHardBin() const { return m_hardBin; }

   virtual ~CSCBinMap();

  private: 
    void copyData(const CSCBinMap &inData);
   // output result buffer.
  
    std::string m_buffer;
   
   std::string  m_softBin;
   unsigned int m_hardBin; 
};

#endif /* INCLUDE_SHMOOENGINE_CSCbinMap_H_HEADER_INCLUDED_C0009D2C */
