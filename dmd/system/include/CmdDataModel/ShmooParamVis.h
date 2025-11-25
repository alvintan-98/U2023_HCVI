#ifndef INCLUDE_SHMOOENGINE_CSCShmooParamVis_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCShmooParamVis_H_HEADER_INCLUDED_C0009D2C
#include <string>
#include "ShmooParamData.h"

class CSCShmooParamVis:public CSCShmooParamData
{
 public:

   CSCShmooParamVis() ;


   CSCShmooParamVis &operator=(const CSCShmooParamVis &inData);
   virtual ~CSCShmooParamVis() {};
   // pack the data to Vis node in XML doc.
    virtual void  marshal(DOMElement *parent);
   // unpack the data from XML Vis node.
    virtual void  unmarshal(DOMElement *parent);

    void setRange(const double range) { m_range = range; }

    double getRange() const { return m_range; }

   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::ShmooVis; } 
 private:
   void copyData(const CSCShmooParamVis &inData);

   double m_range;
  };

#endif /* INCLUDE_SHMOOENGINE_CSCShmooParamVis_H_HEADER_INCLUDED_C0009D2C */
