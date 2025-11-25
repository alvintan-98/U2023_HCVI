#ifndef INCLUDE_CSCBinDefsBlock_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_CSCBinDefsBlock_H_HEADER_INCLUDED_C0009D2C
#include <vector>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CscDmdApi.h"
#include "BinDefsCol.h"
#include "BinCatCol.h"


// This is BinDefsBlock block XML model.  The marshal() and unmarshal() are virtual function

class CSCBinDefsBlock : public CSCCmdResult
{
 public:


   CSCBinDefsBlock &operator=(const CSCBinDefsBlock &data);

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


   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::BinDefsBlock; }

   CSCBinDefsBlock() : 
      m_binDefsCol(0),
      m_binCatCol(0)
   {
   }

   CSCBinDefsBlock(const std::string &name):m_binDefsCol(0), m_binCatCol(0)
   {
      m_name = name;
   }

   void setName(const std::string &name) { m_name = name; }
    
   std::string  getName() const { return m_name; }

   void setBinDefsCol(CSCBinDefsCol *binDefsCol) { m_binDefsCol = binDefsCol; }

   CSCBinDefsCol *getBinDefsCol() const  { return m_binDefsCol; }

   void setBinCatCol(CSCBinCatCol *binCatCol) { m_binCatCol = binCatCol; }

   CSCBinCatCol *getBinCatCol() const { return m_binCatCol; }

   virtual ~CSCBinDefsBlock();

  private: 
    void copyData(const CSCBinDefsBlock &inData);
    CSCBinDefsCol *m_binDefsCol;
    CSCBinCatCol *m_binCatCol;
   // output result buffer.
    std::string m_name;
    std::string m_buffer;
};

#endif /* INCLUDE_CSCBinDefsBlock_H_HEADER_INCLUDED_C0009D2C */
