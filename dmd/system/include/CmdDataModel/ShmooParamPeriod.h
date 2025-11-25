#ifndef INCLUDE_SHMOOENGINE_CSCShmooParamPeriod_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCShmooParamPeriod_H_HEADER_INCLUDED_C0009D2C
#include <string>
#include "ShmooParamData.h"

// This is shmoo period parameter 
//##ModelId=40649D080261
class CSCShmooParamPeriod :public CSCShmooParamData
{
 public:
   
    //##ModelId=40649D0A012E
   CSCShmooParamPeriod() ;


    //##ModelId=407CA1A103C8
   CSCShmooParamPeriod & operator=(const CSCShmooParamPeriod &inData);
    //##ModelId=40649D0A0138
   virtual ~CSCShmooParamPeriod() {};
    //##ModelId=40649D0A014C
   void setTimingName(const std::string &name) { m_timingName = name; }
    //##ModelId=40649D0A014E
   std::string getTimingName() const { return m_timingName;}
    //##ModelId=40649D0A0156
   void setWftName(const std::string name) { m_wftName = name; }
    //##ModelId=40649D0A0174
   std::string getWftName() const { return m_wftName;}
   // marshal the data into XML doc.
   //##ModelId=40649D0A0175
    virtual void  marshal(DOMElement *parent);
   // unmarshal from XML Period node.
   //##ModelId=40649D0A01A6
    virtual void  unmarshal(DOMElement *parent);
    //##ModelId=40649D0A01B0
   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::Period; }
 protected:
    //##ModelId=407CA1A20008
   void copyData(const CSCShmooParamPeriod &inData);
 private:
    //##ModelId=40649D0A00F2
     std::string m_timingName;
    //##ModelId=40649D0A0110
     std::string m_wftName;
   };

#endif /* INCLUDE_SHMOOENGINE_CSCShmooParamPeriod_H_HEADER_INCLUDED_C0009D2C */
