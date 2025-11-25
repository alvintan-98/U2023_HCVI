#ifndef INCLUDE_SHMOOENGINE_CSCCmdValueSiteMap_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCCmdValueSiteMap_H_HEADER_INCLUDED_C0009D2C
#include <vector>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include <map>

// this is for multi site value map <site, value>
class CSCCmdValueSiteMap : public CSCCmdResult
{
 public:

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

    virtual void serialize(std::iostream& stream, bool bSave, void* pParam);


   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdValueSiteMap; }

   CSCCmdValueSiteMap() 
   {
      m_buffer.clear();
      m_expr.clear();
      m_valueType = cscCmdData::UNKNOWN;
      m_valueMap.clear(); 
      m_stilOrder  = -1;
   }

   void setValue(const std::map<unsigned int, double> &value) { m_valueMap = value;
   }
   std::map<unsigned int, double>  getValue() const { return m_valueMap; }

   cscCmdData::eValueSiteMapType getValueType() const { return m_valueType; }

   void setValueType(const cscCmdData::eValueSiteMapType type) { m_valueType = type; }

   cscCmdData::eValueSiteMapType getValueType() { return m_valueType; }

   void setExpr(const std::string &expr) { m_expr = expr; }

   std::string getExpr() const { return m_expr; }

   void setStilOrder(int order) { m_stilOrder  = order; }

   int getStilOrder() { return m_stilOrder; }

   void setValue(const double value, unsigned int site) {
      m_valueMap[site] = value;
   }

   double getValue(unsigned int site) {
      return m_valueMap[site];
   }

   // udpate map 
   void updateValue(const std::map<unsigned int, double> &value){
		std::map<unsigned int, double>::const_iterator pos;
		for (pos = value.begin(); pos != value.end(); ++pos) {
			 m_valueMap[pos->first] = pos->second;
		}
   }

   virtual ~CSCCmdValueSiteMap();

   CSCCmdValueSiteMap(const CSCCmdValueSiteMap &data);

   CSCCmdValueSiteMap &operator=(const CSCCmdValueSiteMap &data);

  private: 
   void copyData(const CSCCmdValueSiteMap &data);
   void clear();
   // output result buffer.
    std::string m_buffer;

    std::string m_expr;

    cscCmdData::eValueSiteMapType m_valueType;

    int m_stilOrder;
   
    std::map<unsigned int, double> m_valueMap;
};

#endif /* INCLUDE_SHMOOENGINE_CSCCmdValueSiteMap_H_HEADER_INCLUDED_C0009D2C */
