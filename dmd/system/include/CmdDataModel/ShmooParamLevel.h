#ifndef INCLUDE_SHMOOENGINE_CSCShmooParamLevel_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCShmooParamLevel_H_HEADER_INCLUDED_C0009D2C
#include <string>
#include "ShmooParamData.h"

//##ModelId=40649D0801CB
class CSCShmooParamLevel:public CSCShmooParamData
{
 public:
   
    //##ModelId=40649D0A0065
   CSCShmooParamLevel() ;


    //##ModelId=407CA1A10364
   CSCShmooParamLevel & operator=(const CSCShmooParamLevel &inData);

    //##ModelId=40649D0A006F
   virtual ~CSCShmooParamLevel(){};
    //##ModelId=40649D0A0079
   void setDCName(const std::string &name) { m_dcName = name; }
    //##ModelId=40649D0A0084
   std::string getDCName() const  { return m_dcName;}

    //##ModelId=408FEF1F005B
   void setRange(const double range) { m_range = range; }

    //##ModelId=408FEF1F011A
   double getRange() const { return m_range; }
   // pack the data into XML Level node,
   //##ModelId=40649D0A00A1
    virtual void  marshal(DOMElement *parent);
   // unpack from XML Level node to set the dc and signal name.
   //##ModelId=40649D0A00BF
    virtual void  unmarshal(DOMElement *parent);

    //##ModelId=40649D0A00CA
   virtual cscCmdData::eXMLObjectType getObjType() const  { return cscCmdData::ShmooLevel; }
 private:
    //##ModelId=40649D0A0047
     std::string m_dcName;

    //##ModelId=408FEF1E03D5
     double m_range; 

    //##ModelId=407CA1A10384
     void copyData(const CSCShmooParamLevel &inData);
};

#endif /* INCLUDE_SHMOOENGINE_CSCShmooParamLevel_H_HEADER_INCLUDED_C0009D2C */
