#ifndef INCLUDE_SHMOOENGINE_CSCShmooTestMethodPinPmu_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCShmooTestMethodPinPmu_H_HEADER_INCLUDED_C0009D2C
#include <string>
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "ShmooTestMethodData.h"

// This is base class for shmoo parameter data model. 
class CSCShmooTestMethodPinPmu : public CSCShmooTestMethodData
{
 public:
   CSCShmooTestMethodPinPmu() ;

   CSCShmooTestMethodPinPmu(const CSCShmooTestMethodPinPmu &inData);

   CSCShmooTestMethodPinPmu & operator=(const CSCShmooTestMethodPinPmu &inData);

   virtual ~CSCShmooTestMethodPinPmu() {};

	virtual bool isMeasure() const { return false; }

   virtual void marshal(DOMElement *elem) ;
   virtual void unmarshal(DOMElement *elem) ;
   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::PinPMUTest; }
 protected:
   virtual void copyData(const CSCShmooTestMethodPinPmu &inData);
};

#endif /* INCLUDE_SHMOOENGINE_CSCShmooTestMethodPinPmu_H_HEADER_INCLUDED_C0009D2C */
