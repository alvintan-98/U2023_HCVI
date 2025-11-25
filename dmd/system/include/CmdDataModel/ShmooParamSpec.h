#ifndef INCLUDE_SHMOOENGINE_CSCShmooParamSpec_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCShmooParamSpec_H_HEADER_INCLUDED_C0009D2C
#include <string>
#include "ShmooParamData.h"

class CSCShmooParamSpec:public CSCShmooParamData
{
 public:
   
   CSCShmooParamSpec() ;


   CSCShmooParamSpec & operator=(const CSCShmooParamSpec &inData);

   virtual ~CSCShmooParamSpec(){;}
   void setCatName(const std::string &name) { m_catName = name; }
   std::string getCatName() const  { return m_catName;}
   void setVarName(const std::string &name) { m_varName = name; }
   std::string getVarName() const { return m_varName; }

   void setVarVal(double val) { m_varVal = val; }
   double getVarVal() const { return m_varVal; }

   // pack the data into XML Spec node,
    virtual void  marshal(DOMElement *parent);
   // unpack from XML Spec node to set the dc and signal name.
    virtual void  unmarshal(DOMElement *parent);

   virtual cscCmdData::eXMLObjectType getObjType() const  { return cscCmdData::ShmooSpec; }
 private:
     std::string m_catName;
     std::string m_varName;
	 double m_varVal;

     void copyData(const CSCShmooParamSpec &inData);
};

#endif /* INCLUDE_SHMOOENGINE_CSCShmooParamSpec_H_HEADER_INCLUDED_C0009D2C */
