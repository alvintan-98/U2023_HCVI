#ifndef INCLUDE_SHMOOENGINE_CSCSpecBlockCol_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCSpecBlockCol_H_HEADER_INCLUDED_C0009D2C
#include <map>
#include "SpecBlock.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"
#include "CmdStringCollection.h"
#include "SpecSelectorCol.h"

// This is spec block collection. The marshal() and unmarshal() are virtual function
// All derived class need improve the two methods. This class implements generating and parsing 
// XML documents.

//##ModelId=41B0ADBD0141
class CSCSpecBlockCol : public CSCCmdResult
{
 public:


    //##ModelId=41B0ADC80088
   CSCSpecBlockCol &operator=(const CSCSpecBlockCol &data);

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

    virtual void serialize(std::iostream& stream, bool bSave, void* pParam);

   // Description:
   // It unmarshal the DOM doc, and fill in the data object. 
   // Parameters:
   //         rootElement - the element to be unpacked.   
   //##ModelId=41B0ADC800B2
    virtual void unmarshal(DOMElement * rootElement);

   // append the spec block to existing one.
   //##ModelId=41B0ADC800E2
    void append(CSCSpecBlock *specBlock);


    //##ModelId=41B0ADC801C8
   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::SpecBlockCol; }

    //##ModelId=41B0ADC801CA
   CSCSpecBlockCol(); 

    //##ModelId=41B0ADC801CB
   bool addSpecBlock(CSCSpecBlock* spec) ;

    
    //##ModelId=41B0ADC801DC
   const std::map <std::string, CSCSpecBlock *> &getSpecBlocks() const  { return m_specBlocks; }

    //##ModelId=41B0ADC801DE
   CSCSpecBlock * getSpecBlock(const std::string &name);
    //##ModelId=41B0ADC801E7
   virtual ~CSCSpecBlockCol();


    void setSelectorCol(CSCSpecSelectorCol *selCol) {
       m_specSelectorCol = selCol;
    }

    CSCSpecSelectorCol *getSpecSelectorCol() const {
       return m_specSelectorCol;
    }


	virtual std::string toSTILString()const;

  private: 
    //##ModelId=41B0ADC801FC
    void clear();
    void copyData(const CSCSpecBlockCol &inData);
   // output result buffer.
  
   //##ModelId=41B0ADC8004C
    std::string m_buffer;
   
    //##ModelId=41B0ADC80056
   std::map <std::string, CSCSpecBlock *> m_specBlocks;

   CSCSpecSelectorCol *m_specSelectorCol;

};

#endif /* INCLUDE_SHMOOENGINE_CSCSpecBlockCol_H_HEADER_INCLUDED_C0009D2C */
