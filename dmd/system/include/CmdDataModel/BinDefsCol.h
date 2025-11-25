#ifndef INCLUDE_SHMOOENGINE_CSCBinDefsCol_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCBinDefsCol_H_HEADER_INCLUDED_C0009D2C
#include <map>
#include "BinDef.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"


// This is Bin defs class..

//##ModelId=41B0ADBD0141
class CSCBinDefsCol : public CSCCmdResult
{
 public:


    //##ModelId=41B0ADC80088
   CSCBinDefsCol &operator=(const CSCBinDefsCol &data);

   // Description:
   // Generate the pure string format, and can direct output the stdOut.
    //##ModelId=41B0ADC80092
    virtual std::string toString();

   // Description
   // It converts the setup data into DOM elements. 
   // Parameters: 
   //            rootElement - the DOM root element to start with.
   //##ModelId=41B0ADC80094
    virtual void marshal(DOMElement * rootElement);

   // Description:
   // It unmarshal the DOM doc, and fill in the data object. 
   // Parameters:
   //         rootElement - the element to be unpacked.   
   //##ModelId=41B0ADC800B2
    virtual void unmarshal(DOMElement * rootElement);


    //##ModelId=41B0ADC801C8
   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::BinDefsCol; }

    //##ModelId=41B0ADC801CA
   CSCBinDefsCol(); 

    //##ModelId=41B0ADC801CB
   bool addBinDefs(CSCBinDef* binDefs) ;

    //##ModelId=41B0ADC801DC
   std::map <std::string, CSCBinDef *> getBinDefs() const  { return m_binDefs; }


    //##ModelId=41B0ADC801E7
   virtual ~CSCBinDefsCol();

  private: 
    //##ModelId=41B0ADC801FC
    void copyData(const CSCBinDefsCol &inData);
   // output result buffer.
  
   //##ModelId=41B0ADC8004C
    std::string m_buffer;
   
    //##ModelId=41B0ADC80056
   std::map <std::string, CSCBinDef *> m_binDefs;
};

#endif /* INCLUDE_SHMOOENGINE_CSCBinDefsCol_H_HEADER_INCLUDED_C0009D2C */
