#ifndef INCLUDE_SHMOOENGINE_CSCShmooTestMethodDps_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCShmooTestMethodDps_H_HEADER_INCLUDED_C0009D2C
#include <string>
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "ShmooTestMethodData.h"

// This is base class for shmoo parameter data model. 
//##ModelId=408FEF1A02F4
class CSCShmooTestMethodDps : public CSCShmooTestMethodData
{
 public:
    //##ModelId=408FEF22038B
   CSCShmooTestMethodDps() ;

    //##ModelId=408FEF220395
   CSCShmooTestMethodDps(const CSCShmooTestMethodDps &inData);

    //##ModelId=408FEF220397
   CSCShmooTestMethodDps & operator=(const CSCShmooTestMethodDps &inData);

    //##ModelId=408FEF2203A0
   virtual ~CSCShmooTestMethodDps() {};

    //##ModelId=408FEF2203A2
   void setParamIndex(const int index) { m_paramIndex = index;}
    //##ModelId=408FEF2203AA
   int getParamIndex() const { return m_paramIndex;}

	virtual bool isMeasure() const {
		return m_testMethodType == CSC::DMD::DPS_MEAS ? true : false;
	}

    //##ModelId=408FEF2203AC
   virtual void marshal(DOMElement *elem) ;
    //##ModelId=408FEF2203B5
   virtual void unmarshal(DOMElement *elem) ;
    //##ModelId=408FEF2203BF
   virtual cscCmdData::eXMLObjectType getObjType() const 
   { 
		return ( getTestMethodType() == CSC::DMD::DPS_TEST ? cscCmdData::DPSTest : cscCmdData::DPSMeas);
   }
 protected:
    //##ModelId=408FEF2203C8
   virtual void copyData(const CSCShmooTestMethodDps &inData);
    //##ModelId=408FEF220382
   int m_paramIndex;
};

#endif /* INCLUDE_SHMOOENGINE_CSCShmooTestMethodDps_H_HEADER_INCLUDED_C0009D2C */
