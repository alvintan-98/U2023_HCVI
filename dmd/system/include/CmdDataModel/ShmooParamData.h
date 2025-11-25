#ifndef INCLUDE_SHMOOENGINE_CSCShmooParamData_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCShmooParamData_H_HEADER_INCLUDED_C0009D2C
#include <string>
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"

// This is base class for shmoo parameter data model. 
//##ModelId=40649D080117
class CSCShmooParamData : public CSCCmdResult
{
 public:
    //##ModelId=40649D090263
   CSCShmooParamData() ;

    //##ModelId=407CA1A101E7
   CSCShmooParamData(const CSCShmooParamData &inData);

    //##ModelId=407CA1A10206
   CSCShmooParamData & operator=(const CSCShmooParamData &inData);

    //##ModelId=40649D09026D
   virtual ~CSCShmooParamData() {};
    //##ModelId=40649D09028B
   void setStart(double start) { m_start = start; }
    //##ModelId=40649D090296
   double getStart() const  { return m_start; }
    //##ModelId=40649D09029F
   void setStop(double stop) { m_stop = stop; }
    //##ModelId=40649D0902D1
   double getStop() const { return m_stop; }
    //##ModelId=40649D0902D2
   void setResolution( double resol) { m_resolution = resol; }
    //##ModelId=40649D0902F9
   double getResolution() const { return m_resolution; }
   
    //##ModelId=4075DB2C0008
   void setParamName(const std::string &name) { m_paramName = name;}
    //##ModelId=40649D090335
   std::string getParamName() const { return m_paramName;}
    //##ModelId=40649D090336
   void setParamType(const cscCmdData::eXMLObjectType type) { m_paramType = type; }
    //##ModelId=40649D09035D
   cscCmdData::eXMLObjectType getParamType() const { return m_paramType;}
   // set signal name.
   //##ModelId=40649D09035E
    void setSignalName(const std::string &name) { m_signalName = name; }
   //get signal name.
   //##ModelId=40649D090371
    std::string getSignalName() const { return m_signalName;}
   
	// the major parameter. others are tracking parameters.
    void setMajor(bool major) { m_isMajor = major; }
    bool isMajor() const { return m_isMajor; }

	// The major parameter is the display one, the multiply and unit
	// for display purpose.
	void setDisplayMult(cscCmdData::MULT mult) { m_mult = mult; }
	cscCmdData::MULT getDisplayMult() const { return m_mult; }
	void setDisplayUnit(cscCmdData::UNIT unit) { m_unit = unit; }
	cscCmdData::UNIT getDisplayUnit() const { return m_unit; }

    //##ModelId=40649D09037B
   virtual void marshal(DOMElement *elem) ;
    //##ModelId=40649D090385
   virtual void unmarshal(DOMElement *elem) ;

   virtual cscCmdData::eXMLObjectType getObjType() const = 0;
 protected:
    //##ModelId=407CA1A10275
   virtual void copyData(const CSCShmooParamData &inData);

    //##ModelId=40649D0901D6
     std::string m_paramName;
    //##ModelId=40649D0901E0
     cscCmdData::eXMLObjectType m_paramType;
    //##ModelId=40649D0901F4
     double m_start;
    //##ModelId=40649D090209
     double m_stop;
    //##ModelId=40649D090227
     double m_resolution;

    //##ModelId=40649D09023B
     std::string m_signalName;

    bool m_isMajor;
	cscCmdData::MULT m_mult;
	cscCmdData::UNIT m_unit;
};

#endif /* INCLUDE_SHMOOENGINE_CSCShmooParamData_H_HEADER_INCLUDED_C0009D2C */
