#ifndef INCLUDE_CSCShmooParamUserDefined_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_CSCShmooParamUserDefined_H_HEADER_INCLUDED_C0009D2C
#include <string>
#include "ShmooParamData.h"

//##ModelId=408FEF1A0204
class CSCShmooParamUserDefined:public CSCShmooParamData
{
 public:

    //##ModelId=408FEF1F0200
   CSCShmooParamUserDefined() { CSCShmooParamData::setParamType( cscCmdData::UserParam); }


    //##ModelId=408FEF1F0203
   CSCShmooParamUserDefined &operator=(const CSCShmooParamUserDefined &inData);
    //##ModelId=408FEF1F020B
   virtual ~CSCShmooParamUserDefined() {};
   // pack the data to DpsVForce node in XML doc.
    //##ModelId=408FEF1F020D
    virtual void  marshal(DOMElement *parent);
   // unpack the data from XML DpsVForce node.
    //##ModelId=408FEF1F0216
    virtual void  unmarshal(DOMElement *parent);
    //##ModelId=408FEF1F0220
   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::UserParam; } 
 private:
    //##ModelId=408FEF1F0228
   void copyData(const CSCShmooParamUserDefined &inData);
  };

#endif /* INCLUDE_SHMOOENGINE_CSCShmooParamUserDefined_H_HEADER_INCLUDED_C0009D2C */
