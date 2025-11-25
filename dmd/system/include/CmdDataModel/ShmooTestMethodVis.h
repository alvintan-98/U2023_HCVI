#ifndef INCLUDE_SHMOOENGINE_CSCShmooTestMethodVis_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCShmooTestMethodVis_H_HEADER_INCLUDED_C0009D2C
#include <string>
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "ShmooTestMethodData.h"

// This is base class for shmoo parameter data model. 
class CSCShmooTestMethodVis : public CSCShmooTestMethodData
{
 public:
   CSCShmooTestMethodVis() ;

   CSCShmooTestMethodVis(const CSCShmooTestMethodVis &inData);

   CSCShmooTestMethodVis & operator=(const CSCShmooTestMethodVis &inData);

   virtual ~CSCShmooTestMethodVis() {};

	virtual bool isMeasure() const {
		return m_testMethodType == CSC::DMD::VIS_MEAS ? true : false;
	}

   virtual void marshal(DOMElement *elem) ;
   virtual void unmarshal(DOMElement *elem) ;
   virtual cscCmdData::eXMLObjectType getObjType() const 
   { 
		return ( getTestMethodType() == CSC::DMD::VIS_TEST ? cscCmdData::VISTest : cscCmdData::VISMeas);
   }
 protected:
   virtual void copyData(const CSCShmooTestMethodVis &inData);
};

#endif /* INCLUDE_SHMOOENGINE_CSCShmooTestMethodVis_H_HEADER_INCLUDED_C0009D2C */
