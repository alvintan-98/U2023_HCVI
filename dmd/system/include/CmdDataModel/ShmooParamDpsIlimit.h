#ifndef INCLUDE_SHMOOENGINE_CSCShmooParamDpsIlimit
#define INCLUDE_SHMOOENGINE_CSCShmooParamDpsIlimit
#include <string>
#include "ShmooParamData.h"

//##ModelId=408FF50A017E
class CSCShmooParamDpsIlimit:public CSCShmooParamData
{
 public:

    //##ModelId=408FF50B01F8
   CSCShmooParamDpsIlimit() ;


    //##ModelId=408FF50B0204
   CSCShmooParamDpsIlimit&operator=(const CSCShmooParamDpsIlimit&inData);
    //##ModelId=408FF50B020C
   virtual ~CSCShmooParamDpsIlimit() {};
   // pack the data to DpsVForce node in XML doc.
    //##ModelId=408FF50B020E
    virtual void  marshal(DOMElement *parent);
   // unpack the data from XML DpsVForce node.
    //##ModelId=408FF50B0217
    virtual void  unmarshal(DOMElement *parent);

    //##ModelId=408FF50B022C
    void setRange(const double range) { m_range = range; }
    //##ModelId=408FF50B0234
    double getRange() const { return m_range; }

    //##ModelId=408FF50B0236
   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::DpsIlimit; } 
 private:
    //##ModelId=408FF50B023F
   void copyData(const CSCShmooParamDpsIlimit&inData);
    //##ModelId=408FF50B01EE
   double m_range;
  };

#endif /* INCLUDE_SHMOOENGINE_CSCShmooParamDpsIlimit*/
