#ifndef INCLUDE_SHMOOENGINE_CSCShmooParamTime_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCShmooParamTime_H_HEADER_INCLUDED_C0009D2C
#include <string>
#include "ShmooParamData.h"

// This is base class for command data model. The marshal() and unmarshal() are virtual function
// All derived class need improve the two methods. This class implements generating and parsing 
// XML documents.
//##ModelId=40649D0802BB
class CSCShmooParamTime: public CSCShmooParamData
{
 public:
   
    //##ModelId=40649D0A0232
   CSCShmooParamTime() ;


    //##ModelId=407CA1A2004E
   CSCShmooParamTime & operator=(const CSCShmooParamTime &inData);
    //##ModelId=40649D0A0233
   virtual ~CSCShmooParamTime() {};
    //##ModelId=40649D0A023D
   void setTimingName(const std::string &name) { m_timingName = name; }
    //##ModelId=40649D0A0247
   std::string getTimingName() const { return m_timingName;}
    //##ModelId=40649D0A0250
   void setWftName(const std::string name) { m_wftName = name; }
    //##ModelId=40649D0A025B
   std::string getWftName() const { return m_wftName;}
    //##ModelId=40649D0A0264
   void setWfcName(const std::string name) { m_wfcName = name; }
    //##ModelId=40649D0A028C
   std::string getWfcName() const { return m_wfcName;}
    //##ModelId=40649D0A028D
   void setEventNum(int event) { m_eventNum = event; }
    //##ModelId=40649D0A02AA
   int getEventNum() const { return m_eventNum; }
   // marshal data into XML node.
   //##ModelId=40649D0A02AB
    virtual void  marshal(DOMElement *parent);
   // unmarshal from XML Time node.
   //##ModelId=40649D0A02BE
    virtual void  unmarshal(DOMElement *parent);
    //##ModelId=40649D0A02CA
   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::Time; }
 protected:
    //##ModelId=407CA1A2008A
   void copyData(const CSCShmooParamTime &inData);
 private:
    //##ModelId=40649D0A01F6
     std::string m_timingName;
    //##ModelId=40649D0A020A
     std::string m_wftName;
    //##ModelId=40649D0A021E
     std::string m_wfcName;
    //##ModelId=40649D0A0228
     int m_eventNum;
 };

#endif /* INCLUDE_SHMOOENGINE_CSCShmooParamTime_H_HEADER_INCLUDED_C0009D2C */
