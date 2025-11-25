#ifndef INCLUDE_SHMOOENGINE_CSCBinCatCol_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCBinCatCol_H_HEADER_INCLUDED_C0009D2C
#include <map>
#include "BinCat.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"


// This is spec block collection. The marshal() and unmarshal() are virtual function
// All derived class need improve the two methods. This class implements generating and parsing 
// XML documents.

//##ModelId=41B0ADBD0141
class CSCBinCatCol : public CSCCmdResult
{
 public:


    //##ModelId=41B0ADC80088
   CSCBinCatCol &operator=(const CSCBinCatCol &data);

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
   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::BinCatCol; }

    //##ModelId=41B0ADC801CA
   CSCBinCatCol(); 

    //##ModelId=41B0ADC801CB
   bool addBinCat(CSCBinCat* binCat) ;

    //##ModelId=41B0ADC801DC
   std::map <std::string, CSCBinCat *> getBinCats() const  { return m_binCats; }


    //##ModelId=41B0ADC801E7
   virtual ~CSCBinCatCol();

  private: 
    //##ModelId=41B0ADC801FC
    void copyData(const CSCBinCatCol &inData);
   // output result buffer.
  
   //##ModelId=41B0ADC8004C
    std::string m_buffer;
   
    //##ModelId=41B0ADC80056
   std::map <std::string, CSCBinCat *> m_binCats;
};

#endif /* INCLUDE_SHMOOENGINE_CSCBinCatCol_H_HEADER_INCLUDED_C0009D2C */
