#ifndef INCLUDE_SHMOOENGINE_CSCShmooTestMethodADCMeas_H_HEADER_INCLUDED_C0009D2C
#define INCLUDE_SHMOOENGINE_CSCShmooTestMethodADCMeas_H_HEADER_INCLUDED_C0009D2C
#include <string>
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "ShmooTestMethodData.h"

// This is base class for shmoo parameter data model. 
class CSCShmooTestMethodADCMeas : public CSCShmooTestMethodData
{
 public:
   CSCShmooTestMethodADCMeas() ;

   CSCShmooTestMethodADCMeas(const CSCShmooTestMethodADCMeas &inData);

   CSCShmooTestMethodADCMeas & operator=(const CSCShmooTestMethodADCMeas &inData);

   virtual ~CSCShmooTestMethodADCMeas() {};

	virtual bool isMeasure() const { return true; }

   virtual void marshal(DOMElement *elem) ;
   virtual void unmarshal(DOMElement *elem) ;
   virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::ADCMeas; }
   void setMeasType(const cscCmdData::eADCMeasType type) { m_measType = type; }
   cscCmdData::eADCMeasType getMeasType() const  { return m_measType; }

   void setMeasRange(const double range) { m_measRange = range; }
   double getMeasRange() const { return m_measRange; }
 protected:
   virtual void copyData(const CSCShmooTestMethodADCMeas &inData);
   cscCmdData::eADCMeasType m_measType;
   double m_measRange;
};

#endif /* INCLUDE_SHMOOENGINE_CSCShmooTestMethodADCMeas_H_HEADER_INCLUDED_C0009D2C */
