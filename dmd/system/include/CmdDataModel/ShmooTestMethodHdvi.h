
#ifndef _CMDDATAMODEL_SHMOO_TEST_METHOD_HDVI_H
#define _CMDDATAMODEL_SHMOO_TEST_METHOD_HDVI_H

#include <string>
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CmdResult.h"
#include "CSCCmdDataDefs.h"
#include "ShmooTestMethodData.h"

// This is base class for shmoo parameter data model. 
class CSCShmooTestMethodHdvi : public CSCShmooTestMethodData
{
public:

	CSCShmooTestMethodHdvi();
	CSCShmooTestMethodHdvi(const CSCShmooTestMethodHdvi &inData);
	CSCShmooTestMethodHdvi & operator=(const CSCShmooTestMethodHdvi &inData);
	virtual ~CSCShmooTestMethodHdvi() {};

	virtual void marshal(DOMElement *elem);
	virtual void unmarshal(DOMElement *elem);

	virtual cscCmdData::eXMLObjectType getObjType() const { 
		cscCmdData::eXMLObjectType type;
		if (m_testMethodType == CSC::DMD::HDVI_VIS_TEST) {
			type = cscCmdData::HDVIVisTest;
		} else if (m_testMethodType == CSC::DMD::HDVI_VIS_MEAS) {
			type = cscCmdData::HDVIVisMeas;
		} else if (m_testMethodType == CSC::DMD::HDVI_PAS_TEST) {
			type = cscCmdData::HDVIPasTest;
		} else if (m_testMethodType == CSC::DMD::HDVI_PAS_MEAS) {
			type = cscCmdData::HDVIPasMeas;
		} 
		return type;
	}

	virtual bool isMeasure() const {
		bool rtn = false;
		if (m_testMethodType == CSC::DMD::HDVI_VIS_MEAS || m_testMethodType == CSC::DMD::HDVI_PAS_MEAS) {
			rtn = true;
		}
		return rtn;
	}
	
	bool isVisMeasure() const {
		bool rtn = false;
		if (m_testMethodType == CSC::DMD::HDVI_VIS_MEAS) {
			rtn = true;
		}
		return rtn;	
	}

	bool isPasMesaure() const {
		bool rtn = false;
		if (m_testMethodType == CSC::DMD::HDVI_PAS_MEAS) {
			rtn = true;
		}
		return rtn;
	}

protected:

	virtual void copyData(const CSCShmooTestMethodHdvi &inData);
};

#endif  //_CMDDATAMODEL_SHMOO_TEST_METHOD_HDVI_H

