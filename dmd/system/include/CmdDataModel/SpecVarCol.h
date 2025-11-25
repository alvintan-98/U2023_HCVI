#ifndef INCLUDE_CMD_DATA_MODEL_CSCSpecVarCollection_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_CMD_DATA_MODEL_CSCSpecVarCollection_H_HEADER_INCLUDED_C0009D2C
#include <map>
#include "SpecVar.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"

// This is spec category collection. The marshal() and unmarshal() are virtual function
// All derived class need improve the two methods. This class implements generating and parsing 
// XML documents.

//##ModelId=41B0ADBE011A
class CSCSpecVarCol : public CSCCmdResult
{
 public:


    //##ModelId=41B0ADC902A6
   CSCSpecVarCol &operator=(const CSCSpecVarCol &data);

   // Description:
   // Generate the pure string format, and can direct output the stdOut.
    //##ModelId=41B0ADC902A8
    virtual std::string toString();

   // Description
   // It converts the setup data into DOM elements. 
   // Parameters: 
   //            rootElement - the DOM root element to start with.
   //##ModelId=41B0ADC902B1
    virtual void marshal(DOMElement * rootElement);

   // Description:
   // It unmarshal the DOM doc, and fill in the data object. 
   // Parameters:
   //         rootElement - the element to be unpacked.   
   //##ModelId=41B0ADC902BB
    virtual void unmarshal(DOMElement * rootElement);

    virtual void serialize(std::iostream& stream, bool bSave, void* pParam);

    //##ModelId=41B0ADC902C5
   void append(CSCSpecVar *specVar);


    //##ModelId=41B0ADC902D8
   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::SpecVarCol; }

    //##ModelId=41B0ADC902DA
   CSCSpecVarCol(); 

    //##ModelId=41B0ADC902DB
   bool addSpecVar(CSCSpecVar* var); 

    
    //##ModelId=41B0ADC902ED
   const std::map<std::string, CSCSpecVar *> &getSpecVars() const  { return m_specVars; }


    //##ModelId=41B0ADC9031F
   virtual ~CSCSpecVarCol();


    //##ModelId=41B0ADC90333
	void removeAllSpecVars();

	virtual std::string toSTILString()const;
  
  virtual std::vector<CSC::DMD::CSCSpecValueType> toUserKeywords() const;


	const std::vector<CSCSpecVar *> &getSpecVarsInStilOrder() const  { return m_specVarsInStilOrder; }

  private: 
    //##ModelId=41B0ADC90334
    void clear();
    void copyData(const CSCSpecVarCol &inData);
   // output result buffer.
  
   //##ModelId=41B0ADC90257
    std::string m_buffer;
   
    //##ModelId=41B0ADC90288
   std::map<std::string, CSCSpecVar *> m_specVars;
   std::vector<CSCSpecVar *> m_specVarsInStilOrder;

};

#endif 
