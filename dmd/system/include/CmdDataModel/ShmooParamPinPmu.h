#ifndef INCLUDE_SHMOOENGINE_CSCShmooParamPinPmu_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCShmooParamPinPmu_H_HEADER_INCLUDED_C0009D2C
#include <string>
#include "ShmooParamData.h"

class CSCShmooParamPinPmu:public CSCShmooParamData
{
 public:
   
   CSCShmooParamPinPmu() ;


   CSCShmooParamPinPmu & operator=(const CSCShmooParamPinPmu &inData);

   virtual ~CSCShmooParamPinPmu(){};

   void setRange(const double range) { m_range = range; }

   double getRange() const { return m_range; }
   // pack the data into XML PinPmu node,
    virtual void  marshal(DOMElement *parent);
   // unpack from XML PinPmu node to set the dc and signal name.
    virtual void  unmarshal(DOMElement *parent);

   virtual cscCmdData::eXMLObjectType getObjType() const  { return cscCmdData::ShmooPinPmu; }
 private:
     double m_range; 

     void copyData(const CSCShmooParamPinPmu &inData);
};

#endif /* INCLUDE_SHMOOENGINE_CSCShmooParamPinPmu_H_HEADER_INCLUDED_C0009D2C */
