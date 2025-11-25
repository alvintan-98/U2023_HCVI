#ifndef INCLUDE_CMD_DATA_MODEL_CSCSpecCategoryCollection_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_CMD_DATA_MODEL_CSCSpecCategoryCollection_H_HEADER_INCLUDED_C0009D2C
#include <map>
#include "SpecCat.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"

// This is spec category collection. The marshal() and unmarshal() are virtual function
// All derived class need improve the two methods. This class implements generating and parsing 
// XML documents.

//##ModelId=41B0ADBD0367
class CSCSpecCatCol : public CSCCmdResult
{
 public:


    //##ModelId=41B0ADC9001B
   CSCSpecCatCol &operator=(const CSCSpecCatCol &data);

   // Description:
   // Generate the pure string format, and can direct output the stdOut.
    //##ModelId=41B0ADC90025
    virtual std::string toString();

   // Description
   // It converts the setup data into DOM elements. 
   // Parameters: 
   //            rootElement - the DOM root element to start with.
   //##ModelId=41B0ADC90027
    virtual void marshal(DOMElement * rootElement);

   // Description:
   // It unmarshal the DOM doc, and fill in the data object. 
   // Parameters:
   //         rootElement - the element to be unpacked.   
   //##ModelId=41B0ADC90031
    virtual void unmarshal(DOMElement * rootElement);

    virtual void serialize(std::iostream& stream, bool bSave, void* pParam);

    //##ModelId=41B0ADC9003B
   void append(CSCSpecCat *specCat);


    //##ModelId=41B0ADC9004D
   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::SpecCatCol; }

    //##ModelId=41B0ADC9004F
   CSCSpecCatCol(); 

    //##ModelId=41B0ADC90050
   bool addSpecCat(CSCSpecCat* cat) ;

    
    //##ModelId=41B0ADC90062
   const std::map <std::string, CSCSpecCat *> &getSpecCats() const  { return m_specCats; }

   CSCSpecCat * getSpecCat(const std::string &name) { 
       std::map<std::string, CSCSpecCat *>::iterator pos;
       if ( (pos = m_specCats.find(name)) != m_specCats.end()) {
                 return pos->second;
        }
        else return 0;
   }

    //##ModelId=41B0ADC9006B
   virtual ~CSCSpecCatCol();


    //##ModelId=41B0ADC9007F
  void removeAllSpecCats();

  virtual std::string toSTILString()const;
  
  virtual std::vector<CSC::DMD::CSCSpecValueType> toUserKeywords() const;

  private: 
    //##ModelId=41B0ADC90080
    void clear();
    void copyData(const CSCSpecCatCol &inData);
   // output result buffer.
  
   //##ModelId=41B0ADC8038B
    std::string m_buffer;
   
    //##ModelId=41B0ADC80395
   std::map <std::string, CSCSpecCat *> m_specCats;

};

#endif 
