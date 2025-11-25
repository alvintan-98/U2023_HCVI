#ifndef INCLUDE_SHMOOENGINE_CSCShmooParamDpsVForce_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCShmooParamDpsVForce_H_HEADER_INCLUDED_C0009D2C
#include <string>
#include "ShmooParamData.h"

//##ModelId=40649D08017B
class CSCShmooParamDpsVForce:public CSCShmooParamData
{
 public:

    //##ModelId=40649D0903AE
   CSCShmooParamDpsVForce() ;


    //##ModelId=407CA1A102F6
   CSCShmooParamDpsVForce &operator=(const CSCShmooParamDpsVForce &inData);
    //##ModelId=40649D0903B7
   virtual ~CSCShmooParamDpsVForce() {};
   // pack the data to DpsVForce node in XML doc.
   //##ModelId=40649D0903D5
    virtual void  marshal(DOMElement *parent);
   // unpack the data from XML DpsVForce node.
   //##ModelId=40649D0A0015
    virtual void  unmarshal(DOMElement *parent);

    //##ModelId=408FEF1D0294
    void setRange(const double range) { m_range = range; }

    //##ModelId=408FEF1D0384
    double getRange() const { return m_range; }

    //##ModelId=40649D0A001F
   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::DpsVForce; } 
 private:
    //##ModelId=407CA1A1032A
   void copyData(const CSCShmooParamDpsVForce &inData);

    //##ModelId=408FEF1C0328
   double m_range;
  };

#endif /* INCLUDE_SHMOOENGINE_CSCShmooParamDpsVForce_H_HEADER_INCLUDED_C0009D2C */
