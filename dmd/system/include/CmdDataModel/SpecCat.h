#ifndef INCLUDE_SHMOOENGINE_CSCSpecCat_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCSpecCat_H_HEADER_INCLUDED_C0009D2C
#include <vector>
#include "SpecVarCol.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"


// This is spec block collection. The marshal() and unmarshal() are virtual function
// All derived class need improve the two methods. This class implements generating and parsing 
// XML documents.

//##ModelId=41B0ADBD02BD
class CSCSpecCat : public CSCCmdResult
{
 public:


    //##ModelId=41B0ADC8027C
   CSCSpecCat &operator=(const CSCSpecCat &data);

   // Description:
   // Generate the pure string format, and can direct output the stdOut.
    //##ModelId=41B0ADC80287
    virtual std::string toString();

   // Description
   // It converts the setup data into DOM elements. 
   // Parameters: 
   //            rootElement - the DOM root element to start with.
   //##ModelId=41B0ADC80291
    virtual void marshal(DOMElement * rootElement);

   // Description:
   // It unmarshal the DOM doc, and fill in the data object. 
   // Parameters:
   //         rootElement - the element to be unpacked.   
   //##ModelId=41B0ADC8029A
    virtual void unmarshal(DOMElement * rootElement);

    virtual void serialize(std::iostream& stream, bool bSave, void* pParam);

    //##ModelId=41B0ADC802A4
   void append(CSCSpecVarCol *specVarCol);


    //##ModelId=41B0ADC802D7
   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::SpecCat; }

    //##ModelId=41B0ADC802E1
   CSCSpecCat():
      m_specVarCol(0),
      m_name(""),
      m_stilCnt(0)
   {}

    //##ModelId=41B0ADC802E2
   CSCSpecCat(const std::string &name):
      m_specVarCol(0),
      m_name(name),
      m_stilCnt(0)
   {}
    //##ModelId=41B0ADC80327
   void setSpecVarCol(CSCSpecVarCol* varCol) { m_specVarCol = varCol; }
    
    //##ModelId=41B0ADC80331
   CSCSpecVarCol * getSpecVarCol() const { return m_specVarCol; }

    //##ModelId=41B0ADC8034F
   void setName(const std::string &name) { m_name = name;
   }

    //##ModelId=41B0ADC8035A
   std::string getName() const { return m_name;
   }

   void setSTILCnt(const int cnt) { if (cnt>m_stilCnt) m_stilCnt = cnt; }

   int getSTILCnt() const { return m_stilCnt; }

    //##ModelId=41B0ADC80364
   virtual ~CSCSpecCat();

   virtual std::string toSTILString()const;
   
   virtual std::vector<CSC::DMD::CSCSpecValueType> toUserKeywords() const;

  private: 
    //##ModelId=41B0ADC80366
    void clear();
    void copyData(const CSCSpecCat &inData);
   // output result buffer.
  
   //##ModelId=41B0ADC80219
    std::string m_buffer;
   
    //##ModelId=41B0ADC80223
   CSCSpecVarCol  *m_specVarCol;

    //##ModelId=41B0ADC80254
   std::string m_name;

   int m_stilCnt;

};

#endif /* INCLUDE_SHMOOENGINE_CSCSpecCat_H_HEADER_INCLUDED_C0009D2C */
