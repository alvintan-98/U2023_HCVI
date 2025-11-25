#ifndef INCLUDE_CSCBinCat_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_CSCBinCat_H_HEADER_INCLUDED_C0009D2C
#include <vector>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"
#include "BinDefsCol.h"


// This is BinCat block XML model.  The marshal() and unmarshal() are virtual function

class CSCBinCat : public CSCCmdResult
{
 public:


   CSCBinCat &operator=(const CSCBinCat &data);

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


   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::BinCat; }

   CSCBinCat() : 
      m_binDefsCol(0),
      m_name(""),
      m_buffer("")
   {
   }

   CSCBinCat(const std::string &name):m_binDefsCol(0), m_name(name), m_buffer("")
   {
   }

   void setName(const std::string &name) { m_name = name; }
    
   std::string  getName() const { return m_name; }

   void setBinDefsCol(CSCBinDefsCol *binCol) { m_binDefsCol = binCol; }

   CSCBinDefsCol *getBinDefsCol() const { return m_binDefsCol; }

   virtual ~CSCBinCat();

  private: 
    void copyData(const CSCBinCat &inData);
    CSCBinDefsCol *m_binDefsCol;
   // output result buffer.
    std::string m_name;
    std::string m_buffer;
};

#endif /* INCLUDE_CSCBinCat_H_HEADER_INCLUDED_C0009D2C */
