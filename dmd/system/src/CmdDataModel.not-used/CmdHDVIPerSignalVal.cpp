//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2007
//
//   Version:        1.0
//
//   Date:           05/07/07
//
//   Author:         Hong Lin
//
//   Description:    hdvi per signal parameters value class
//
//-----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------
#include <xercesc/util/XMLString.hpp>
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdHDVIPerSignalVal.h"

using namespace CSC::DMD;
using namespace std;

//----------------------------------------------------------------------------
// CSCCmdHDVIPerSignalVal
//----------------------------------------------------------------------------
CSCCmdHDVIPerSignalVal::CSCCmdHDVIPerSignalVal()
{
	m_signal = 0;

	m_mode = HDVI_VIS;
	m_onOffStatus = HDVI_ON;

	m_conForceLoop = DISCONNECT;
	m_conSense = DISCONNECT;
	m_forceMode  = UNKNOWN_FORCEMODE;

	m_vForce = UNUSED_DOUBLE;
	m_vForceRange = UNUSED_DOUBLE;
	m_iForce = UNUSED_DOUBLE;
	m_iForceRange = UNUSED_DOUBLE;

	m_vClampStatus = VCLAMP_DISABLE;
	m_vClampHi = UNUSED_DOUBLE;
	m_vClampHiRange = UNUSED_DOUBLE;
	m_vClampLo = UNUSED_DOUBLE;
	m_vClampLoRange = UNUSED_DOUBLE;
	m_iClampStatus = ICLAMP_DISABLE;
	m_iClampSrc = UNUSED_DOUBLE;
	m_iClampSrcRange = UNUSED_DOUBLE;
	m_iClampSink = UNUSED_DOUBLE;
	m_iClampSinkRange = UNUSED_DOUBLE;

	m_vLimitHi = UNUSED_DOUBLE;
	m_vLimitHiRange = UNUSED_DOUBLE;
	m_vLimitLo = UNUSED_DOUBLE;
	m_vLimitLoRange = UNUSED_DOUBLE;
	m_iLimitHi = UNUSED_DOUBLE;
	m_iLimitHiRange = UNUSED_DOUBLE;
	m_iLimitLo = UNUSED_DOUBLE;
	m_iLimitLoRange = UNUSED_DOUBLE;

	m_slewRateSetting = SLEW_NORMAL;
	m_captureSampleCount = UNUSED_LONG;
	m_loopMode = false;
	m_startAddress = UNUSED_LONG;
	m_stopAddress = UNUSED_LONG;
	m_runMode = HDVI_SELF_CLOCKED;
	m_clockFrequency = UNUSED_DOUBLE;
	m_isBusy = false;
	
	m_hasAlarm = false;
	m_alarmCond = UNUSED_LONG;
	m_realtimeAlarmCond = UNUSED_LONG;
	m_latchedAlarmCond = UNUSED_LONG;

	m_alarmLimit[HDVI_KELVIN] = UNUSED_DOUBLE;
	m_alarmLimit[HDVI_TEMPERATURE] = UNUSED_DOUBLE;
	
	m_alarmStatus[HDVI_KELVIN] = false;
	m_alarmStatus[HDVI_VOLTAGE] = false;
	m_alarmStatus[HDVI_CURRENT] = false;
	m_alarmStatus[HDVI_TEMPERATURE] = false;

	m_realtimeAlarm[HDVI_KELVIN] = false;
	m_realtimeAlarm[HDVI_VOLTAGE] = false;
	m_realtimeAlarm[HDVI_CURRENT] = false;
	m_realtimeAlarm[HDVI_TEMPERATURE] = false;

	m_latchedAlarm[HDVI_KELVIN] = false;
	m_latchedAlarm[HDVI_VOLTAGE] = false;
	m_latchedAlarm[HDVI_CURRENT] = false;
	m_latchedAlarm[HDVI_TEMPERATURE] = false;

	m_waveformNum = UNUSED_LONG;

    m_measResult = UNUSED_DOUBLE;
}

CSCCmdHDVIPerSignalVal::~CSCCmdHDVIPerSignalVal()
{
	if (m_signal) {
		delete m_signal;
		m_signal = 0;
	}
}


CSCCmdHDVIPerSignalVal &CSCCmdHDVIPerSignalVal::operator=(const CSCCmdHDVIPerSignalVal&	source)
{
    if (&source != this) {
       copyData(source);
    }
    return *this;
}

void CSCCmdHDVIPerSignalVal::copyData(const CSCCmdHDVIPerSignalVal&	source)
{
	m_signal =  new CSCCmdSignal(*(source.m_signal));

	m_onOffStatus = source.m_onOffStatus;

	m_mode = source.m_mode;
	m_conForceLoop = source.m_conForceLoop;
	m_conSense = source.m_conSense;

	m_vAvaRanges = source.m_vAvaRanges;
	m_iAvaRanges = source.m_iAvaRanges;

    m_vAvaRangesVis = source.m_vAvaRangesVis;
    m_vAvaRangesPas = source.m_vAvaRangesPas;

	m_forceMode  = source.m_forceMode;
	m_vForce = source.m_vForce;
	m_vForceRange = source.m_vForceRange;
	m_iForce = source.m_iForce;
	m_iForceRange = source.m_iForceRange;
	m_vClampStatus = source.m_vClampStatus;
	m_vClampHi = source.m_vClampHi;
	m_vClampHiRange = source.m_vClampHiRange;
	m_vClampLo = source.m_vClampLo;
	m_vClampLoRange = source.m_vClampLoRange;
	m_iClampStatus = source.m_iClampStatus;
	m_iClampSrc = source.m_iClampSrc;
	m_iClampSrcRange = source.m_iClampSrcRange;
	m_iClampSink = source.m_iClampSink;
	m_iClampSinkRange = source.m_iClampSinkRange;

	m_vLimitHi = source.m_vLimitHi;
	m_vLimitHiRange = source.m_vLimitHiRange;
	m_vLimitLo = source.m_vLimitLo;
	m_vLimitLoRange = source.m_vLimitLoRange;
	m_iLimitHi = source.m_iLimitHi;
	m_iLimitHiRange = source.m_iLimitHiRange;
	m_iLimitLo = source.m_iLimitLo;
	m_iLimitLoRange = source.m_iLimitLoRange;

	m_slewRateSetting = source.m_slewRateSetting;
	m_captureSampleCount = source.m_captureSampleCount;
	m_loopMode = source.m_loopMode;
	m_startAddress = source.m_startAddress;
	m_stopAddress = source.m_stopAddress;
	m_runMode = source.m_runMode;
	m_clockFrequency = source.m_clockFrequency;
	m_isBusy = source.m_isBusy;
	
	m_hasAlarm = source.m_hasAlarm;
	m_alarmCond = source.m_alarmCond;
	m_realtimeAlarmCond = source.m_realtimeAlarmCond;
	m_latchedAlarmCond = source.m_latchedAlarmCond;
	m_alarmStatus = source.m_alarmStatus;
	m_alarmLimit = source.m_alarmLimit;
	m_realtimeAlarm = source.m_realtimeAlarm;
	m_latchedAlarm = source.m_latchedAlarm;
	
	m_waveformNum = source.m_waveformNum;
	m_waveformNames = source.m_waveformNames;
	m_waveformAddrs = source.m_waveformAddrs;
	m_waveformSizes = source.m_waveformSizes;

	m_modifiedParams = source.m_modifiedParams;
	m_paramMessages = source.m_paramMessages;

    m_measResult = source.m_measResult;
    m_measMode = source.m_measMode;
}

void CSCCmdHDVIPerSignalVal::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdHDVIPerSignalVal::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    // marshal the base class.
    CSCCmdResult::marshal(parent);

	// attributes
	char data[256];

	ltoStr(m_onOffStatus,data);
	parent->setAttribute(X("onOffStatus"), X(data));

	ltoStr(m_mode, data);
	parent->setAttribute(X("mode"), X(data));

	ltoStr(m_conForceLoop, data);
	parent->setAttribute(X("conForceLoop"), X(data));

	ltoStr(m_conSense, data);
	parent->setAttribute(X("conSense"), X(data));

	ltoStr(m_forceMode, data);
	parent->setAttribute(X("forceMode"), X(data));

	ftoStr(m_vForce, data);
    parent->setAttribute(X("vForce"), X(data));

	ftoStr(m_vForceRange, data);
    parent->setAttribute(X("vForceRange"), X(data));

	ftoStr(m_iForce, data);
    parent->setAttribute(X("iForce"), X(data));

	ftoStr(m_iForceRange, data);
    parent->setAttribute(X("iForceRange"), X(data));

	ltoStr(m_vClampStatus, data);
	parent->setAttribute(X("vClampStatus"), X(data));

	ftoStr(m_vClampHi, data);
    parent->setAttribute(X("vClampHi"), X(data));

	ftoStr(m_vClampHiRange, data);
    parent->setAttribute(X("vClampHiRange"), X(data));

	ftoStr(m_vClampLo, data);
    parent->setAttribute(X("vClampLo"), X(data));

	ftoStr(m_vClampLoRange, data);
    parent->setAttribute(X("vClampLoRange"), X(data));

	ftoStr(m_vLimitHi, data);
    parent->setAttribute(X("vLimitHi"), X(data));

	ftoStr(m_vLimitHiRange, data);
    parent->setAttribute(X("vLimitHiRange"), X(data));

	ftoStr(m_vLimitLo, data);
    parent->setAttribute(X("vLimitLo"), X(data));

	ftoStr(m_vLimitLoRange, data);
    parent->setAttribute(X("vLimitLoRange"), X(data));

	ftoStr(m_iLimitHi, data);
    parent->setAttribute(X("iLimitHi"), X(data));

	ftoStr(m_iLimitHiRange, data);
    parent->setAttribute(X("iLimitHiRange"), X(data));

	ftoStr(m_iLimitLo, data);
    parent->setAttribute(X("iLimitLo"), X(data));

	ftoStr(m_iLimitLoRange, data);
    parent->setAttribute(X("iLimitLoRange"), X(data));

	ltoStr(m_iClampStatus, data);
	parent->setAttribute(X("iClampStatus"), X(data));

	ftoStr(m_iClampSrc, data);
    parent->setAttribute(X("iClampSrc"), X(data));

	ftoStr(m_iClampSrcRange, data);
    parent->setAttribute(X("iClampSrcRange"), X(data));

	ftoStr(m_iClampSink, data);
    parent->setAttribute(X("iClampSink"), X(data));

	ftoStr(m_iClampSinkRange, data);
    parent->setAttribute(X("iClampSinkRange"), X(data));

	ltoStr(m_slewRateSetting, data);
	parent->setAttribute(X("slewRateSetting"), X(data));

	ltoStr(m_captureSampleCount, data);
	parent->setAttribute(X("captureSampleCount"), X(data));

	unsigned int loopMode = 0;
	if (m_loopMode) {
		loopMode = 1;
	}
	ltoStr(loopMode, data);
	parent->setAttribute(X("loopMode"), X(data));

	ltoStr(m_startAddress, data);
	parent->setAttribute(X("startAddress"), X(data));

	ltoStr(m_stopAddress, data);
	parent->setAttribute(X("stopAddress"), X(data));

	ltoStr(m_runMode, data);
	parent->setAttribute(X("runMode"), X(data));

	ftoStr(m_clockFrequency, data);
	parent->setAttribute(X("clockFrequency"), X(data));

	unsigned int isBusy = 0;
	if (m_isBusy) {
		isBusy = 1;
	}
	ltoStr(isBusy, data);
	parent->setAttribute(X("isBusy"), X(data));

	unsigned int hasAlarm = 0;
	if (m_hasAlarm) {
		hasAlarm = 1;
	}
	ltoStr(hasAlarm, data);
	parent->setAttribute(X("hasAlarm"), X(data));

	ltoStr(m_alarmCond, data);
	parent->setAttribute(X("alarmCond"), X(data));

	ltoStr(m_realtimeAlarmCond, data);
	parent->setAttribute(X("realtimeAlarmCond"), X(data));

	ltoStr(m_latchedAlarmCond, data);
	parent->setAttribute(X("latchedAlarmCond"), X(data));

	ltoStr(m_waveformNum, data);
	parent->setAttribute(X("waveformNum"), X(data));

	ftoStr(m_measResult, data);
	parent->setAttribute(X("measResult"), X(data));

	ltoStr(m_measMode, data);
	parent->setAttribute(X("measMode"), X(data));

	// child nodes
    DOMElement* elem;
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();

	DOMDocument *doc = parent->getOwnerDocument();
	
	// signals
	if (m_signal) {
		string name = nodeFactory->getObjName(m_signal->getObjType());
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_signal->marshal(elem);
	}

	// ava vranges
	elem = doc->createElement(X("vAvaRanges"));
	vector<double>::const_iterator posVAvaRanges;
	for (posVAvaRanges=m_vAvaRanges.begin(); posVAvaRanges!=m_vAvaRanges.end(); ++posVAvaRanges) {
		std::ostringstream os;
		os << *posVAvaRanges;
		std::ostringstream osName;
		osName << "S" << *posVAvaRanges;
		elem->setAttribute(X(osName.str().c_str()), X(os.str().c_str()));
	}
	parent->appendChild(elem);

	// ava vrangesVis
	elem = doc->createElement(X("vAvaRangesVis"));
	vector<double>::const_iterator posVAvaRangesVis;
	for (posVAvaRangesVis=m_vAvaRangesVis.begin(); posVAvaRangesVis!=m_vAvaRangesVis.end(); ++posVAvaRangesVis) {
		std::ostringstream os;
		os << *posVAvaRangesVis;
		std::ostringstream osName;
		osName << "S" << *posVAvaRangesVis;
		elem->setAttribute(X(osName.str().c_str()), X(os.str().c_str()));
	}
	parent->appendChild(elem);

   // ava vrangesPas
	elem = doc->createElement(X("vAvaRangesPas"));
	vector<double>::const_iterator posVAvaRangesPas;
	for (posVAvaRangesPas=m_vAvaRangesPas.begin(); posVAvaRangesPas!=m_vAvaRangesPas.end(); ++posVAvaRangesPas) {
		std::ostringstream os;
		os << *posVAvaRangesPas;
		std::ostringstream osName;
		osName << "S" << *posVAvaRangesPas;
		elem->setAttribute(X(osName.str().c_str()), X(os.str().c_str()));
	}
	parent->appendChild(elem);

	// ava iranges
	elem = doc->createElement(X("iAvaRanges"));
	vector<double>::const_iterator posIAvaRanges;
	for (posIAvaRanges=m_iAvaRanges.begin(); posIAvaRanges!=m_iAvaRanges.end(); ++posIAvaRanges) {
		std::ostringstream os;
		os << *posIAvaRanges;
		std::ostringstream osName;
		osName << "S" << *posIAvaRanges;
		elem->setAttribute(X(osName.str().c_str()), X(os.str().c_str()));
	}
	parent->appendChild(elem);

	// waveform names
	elem = doc->createElement(X("waveformNames"));
	vector<string>::const_iterator posWaveformNames;
	for (posWaveformNames=m_waveformNames.begin(); posWaveformNames!=m_waveformNames.end(); ++posWaveformNames) {
		std::ostringstream os;
		os << *posWaveformNames;
		std::ostringstream osName;
		osName << "S" << *posWaveformNames;
		elem->setAttribute(X(osName.str().c_str()), X(os.str().c_str()));
	}
	parent->appendChild(elem);

	// waveform addrs
	elem = doc->createElement(X("waveformAddrs"));
	map<string,unsigned int>::const_iterator iteAddrs;
	for (iteAddrs=m_waveformAddrs.begin(); iteAddrs!=m_waveformAddrs.end(); ++iteAddrs) {
		//std::ostringstream os;
		//os <<  "S" << iteAddrs->first;
		std::ostringstream os1;
		os1 << iteAddrs->second;
		elem->setAttribute(X(iteAddrs->first.c_str()), X(os1.str().c_str()));
	}
	parent->appendChild(elem);

	// waveform sizes
	elem = doc->createElement(X("waveformSizes"));
	map<string,unsigned int>::const_iterator iteSizes;
	for (iteSizes=m_waveformSizes.begin(); iteSizes!=m_waveformSizes.end(); ++iteSizes) {
		//std::ostringstream os;
		//os <<  "S" << iteSizes->first;
		std::ostringstream os1;
		os1 << iteSizes->second;
		elem->setAttribute(X(iteAddrs->first.c_str()), X(os1.str().c_str()));
	}
	parent->appendChild(elem);

	// alarm limit
	elem = doc->createElement(X("alarmLimit"));
	map<int,double>::const_iterator iteAlarmLimit;
	for (iteAlarmLimit=m_alarmLimit.begin(); iteAlarmLimit!=m_alarmLimit.end(); ++iteAlarmLimit) {
		std::ostringstream os;
		os <<  "S" << iteAlarmLimit->first;
		std::ostringstream os1;
		os1 << iteAlarmLimit->second;
		elem->setAttribute(X(os.str().c_str()), X(os1.str().c_str()));
	}
	parent->appendChild(elem);

	// alarm status
	elem = doc->createElement(X("alarmStatus"));
	map<int,bool>::const_iterator iteAlarmStatus;
	for (iteAlarmStatus=m_alarmStatus.begin(); iteAlarmStatus!=m_alarmStatus.end(); ++iteAlarmStatus) {
		std::ostringstream os;
		os <<  "S" << iteAlarmStatus->first;
		std::ostringstream os1;

        unsigned int alarmState = 0;
    	if (iteAlarmStatus->second) {
    		alarmState = 1;
    	}

		os1 << alarmState;
		elem->setAttribute(X(os.str().c_str()), X(os1.str().c_str()));
	}
	parent->appendChild(elem);

	// realtime alarm
	elem = doc->createElement(X("realtimeAlarm"));
	map<int,bool>::const_iterator iteRealtimeAlarm;
	for (iteRealtimeAlarm=m_realtimeAlarm.begin(); iteRealtimeAlarm!=m_realtimeAlarm.end(); ++iteRealtimeAlarm) {
		std::ostringstream os;
		os <<  "S" << iteRealtimeAlarm->first;
		std::ostringstream os1;
		os1 << iteRealtimeAlarm->second;
		elem->setAttribute(X(os.str().c_str()), X(os1.str().c_str()));
	}
	parent->appendChild(elem);

	// latched alarm
	elem = doc->createElement(X("latchedAlarm"));
	map<int,bool>::const_iterator iteLatchedAlarm;
	for (iteLatchedAlarm=m_latchedAlarm.begin(); iteLatchedAlarm!=m_latchedAlarm.end(); ++iteLatchedAlarm) {
		std::ostringstream os;
		os <<  "S" << iteLatchedAlarm->first;
		std::ostringstream os1;
		os1 << iteLatchedAlarm->second;
		elem->setAttribute(X(os.str().c_str()), X(os1.str().c_str()));
	}
	parent->appendChild(elem);

	// modify params
	elem = doc->createElement(X("modifiedParams"));
	vector<int>::const_iterator pos;
	for (pos=m_modifiedParams.begin(); pos!=m_modifiedParams.end(); ++pos) {
		std::ostringstream os;
		os << *pos;
		std::ostringstream osName;
		osName << "S" << *pos;
		elem->setAttribute(X(osName.str().c_str()), X(os.str().c_str()));
	}
	parent->appendChild(elem);

	//  params messages
	elem = doc->createElement(X("paramMessages"));
	map<int,string>::const_iterator ite;
	for (ite=m_paramMessages.begin(); ite!=m_paramMessages.end(); ++ite) {
		std::ostringstream os;
		os <<  "S" << ite->first;
		std::ostringstream os1;
		os1 << ite->second;
		elem->setAttribute(X(os.str().c_str()), X(os1.str().c_str()));
	}
	parent->appendChild(elem);

}

void CSCCmdHDVIPerSignalVal::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdHDVIPerSignalVal::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    CSCCmdResult::unmarshal(parent);

	// attributes
    if ( parent->hasAttributes()) {
        DOMNamedNodeMap *pAttributes = parent->getAttributes();
        int nSize = pAttributes->getLength();    
		for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
			char *name = XMLString::transcode(pAttributeNode->getName());
			char *value = XMLString::transcode(pAttributeNode->getValue());
	
			if ((strcmp(name, "onOffStatus")) == 0) {
				m_onOffStatus = (CSCHDVIOnOffStatus)atoi(value);
			}
			else if ((strcmp(name, "mode")) == 0) {
				m_mode = (CSCHDVIMode)atoi(value);
			}
			else if ((strcmp(name, "conForceLoop"))==0) {
				m_conForceLoop = (CSCConnectStatus)atoi(value);
			}
			else if ((strcmp(name, "conSense"))==0) {
				m_conSense = (CSCConnectStatus)atoi(value);
			}
			else if ((strcmp(name, "forceMode"))==0) {
				m_forceMode = (CSCForceMode)atoi(value);
			}
			else if ((strcmp(name, "vForce"))==0) {
				m_vForce = strtod(value,0);
			}
			else if ((strcmp(name, "vForceRange"))==0) {
				m_vForceRange = strtod(value,0);
			}
			else if ((strcmp(name, "iForce"))==0) {
				m_iForce = strtod(value,0);
			}
			else if ((strcmp(name, "iForceRange"))==0) {
				m_iForceRange = strtod(value,0);
			}
			else if ((strcmp(name, "vClampStatus"))==0) {
				m_vClampStatus = (CSCVClampStatus)atoi(value);
			}
			else if ((strcmp(name, "vClampHi"))==0) {
				m_vClampHi = strtod(value,0);
			}
			else if ((strcmp(name, "vClampHiRange"))==0) {
				m_vClampHiRange = strtod(value,0);
			}
			else if ((strcmp(name, "vClampLo"))==0) {
				m_vClampLo = strtod(value,0);
			}
			else if ((strcmp(name, "vClampLoRange"))==0) {
				m_vClampLoRange = strtod(value,0);
			}
			else if ((strcmp(name, "iClampStatus"))==0) {
				m_iClampStatus = (CSCIClampStatus)atoi(value);
			}
			else if ((strcmp(name, "iClampSrc"))==0) {
				m_iClampSrc = strtod(value,0);
			}
			else if ((strcmp(name, "iClampSrcRange"))==0) {
				m_iClampSrcRange = strtod(value,0);
			}
			else if ((strcmp(name, "iClampSink"))==0) {
				m_iClampSink = strtod(value,0);
			}
			else if ((strcmp(name, "iClampSinkRange"))==0) {
				m_iClampSinkRange = strtod(value,0);
			}
			else if ((strcmp(name, "vLimitHi"))==0) {
				m_vLimitHi = strtod(value,0);
			}
			else if ((strcmp(name, "vLimitHiRange"))==0) {
				m_vLimitHiRange = strtod(value,0);
			}
			else if ((strcmp(name, "vLimitLo"))==0) {
				m_vLimitLo = strtod(value,0);
			}
			else if ((strcmp(name, "vLimitLoRange"))==0) {
				m_vLimitLoRange = strtod(value,0);
			}
			else if ((strcmp(name, "iLimitHi"))==0) {
				m_iLimitHi = strtod(value,0);
			}
			else if ((strcmp(name, "iLimitHiRange"))==0) {
				m_iLimitHiRange = strtod(value,0);
			}
			else if ((strcmp(name, "iLimitLo"))==0) {
				m_iLimitLo = strtod(value,0);
			}
			else if ((strcmp(name, "iLimitLoRange"))==0) {
				m_iLimitLoRange = strtod(value,0);
			}
			else if ((strcmp(name, "slewRateSetting"))==0) {
				m_slewRateSetting = (CSCSlewRateSetting)atoi(value);
			}
			else if ((strcmp(name, "captureSampleCount"))==0) {
				m_captureSampleCount = (unsigned int)atoi(value);
			}
			else if ((strcmp(name, "loopMode"))==0) {
				m_loopMode = false;
				int loopMode = atoi(value);
				if (loopMode == 1) {
					m_loopMode = true;
				}
			}
			else if ((strcmp(name, "startAddress"))==0) {
				m_startAddress = (unsigned int)atoi(value);
			}
			else if ((strcmp(name, "stopAddress"))==0) {
				m_stopAddress = (unsigned int)atoi(value);
			}
			else if ((strcmp(name, "runMode"))==0) {
				m_runMode = (CSCHDVIRunMode)atoi(value);
			}
			else if ((strcmp(name, "clockFrequency"))==0) {
				m_clockFrequency = strtod(value,0);
			}
			else if ((strcmp(name, "isBusy"))==0) {
				m_isBusy = false;
				int isBusy = atoi(value);
				if (isBusy == 1) {
					m_isBusy = true;
				}
			}
			else if ((strcmp(name, "hasAlarm"))==0) {
				m_hasAlarm = false;
				int hasAlarm = atoi(value);
				if (hasAlarm == 1) {
					m_hasAlarm = true;
				}
			}
			else if ((strcmp(name, "alarmCond"))==0) {
				m_alarmCond = (unsigned int)atoi(value);
			}
			else if ((strcmp(name, "realtimeAlarmCond"))==0) {
				m_realtimeAlarmCond = (unsigned int)atoi(value);
			}
			else if ((strcmp(name, "latchedAlarmCond"))==0) {
				m_latchedAlarmCond = (unsigned int)atoi(value);
			}
			else if ((strcmp(name, "waveformNum"))==0) {
				m_waveformNum = (unsigned int)atoi(value);
			}
            else if ((strcmp(name, "measResult"))==0) {
				m_measResult = strtod(value,0);
			}
			else if ((strcmp(name, "measMode"))==0) {
				m_measMode = (CSCMeasMode)atoi(value);
			}

			XMLString::release(&name);
			XMLString::release(&value);
		}
	}

	// child nodes
    DOMNode *child;
    for (child = parent->getFirstChild(); child != 0; child=child->getNextSibling()){

	    char * name = XMLString::transcode(((DOMElement *)child)->getTagName());
	    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	    CSCCmdResult *result = nodeFactory->getObject(name);
		// signal
		if (dynamic_cast <CSCCmdSignal *>(result) != 0) {
			result->unmarshal((DOMElement *)child);
			m_signal = (CSCCmdSignal *) result;	
		}
		// v ava ranges
		else if ((strcmp(name, "vAvaRanges"))==0) {
			DOMNamedNodeMap *attributes = child->getAttributes();
			m_vAvaRanges.clear();
			for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
				DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
				char *value = XMLString::transcode(attr->getValue());
				double range = strtod(value,0);
				addVAvaRanges(range);
			}          
		}
		// v ava ranges vis
		else if ((strcmp(name, "vAvaRangesVis"))==0) {
			DOMNamedNodeMap *attributes = child->getAttributes();
			m_vAvaRangesVis.clear();
			for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
				DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
				char *value = XMLString::transcode(attr->getValue());
				double range = strtod(value,0);
				addVAvaRangesVis(range);
			}          
		}
		// v ava ranges pas
		else if ((strcmp(name, "vAvaRangesPas"))==0) {
			DOMNamedNodeMap *attributes = child->getAttributes();
			m_vAvaRangesPas.clear();
			for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
				DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
				char *value = XMLString::transcode(attr->getValue());
				double range = strtod(value,0);
				addVAvaRangesPas(range);
			}          
		}
		// i ava ranges
		else if ((strcmp(name, "iAvaRanges"))==0) {
			DOMNamedNodeMap *attributes = child->getAttributes();
			m_iAvaRanges.clear();
			for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
				DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
				char *value = XMLString::transcode(attr->getValue());
				double range = strtod(value,0);
				addIAvaRanges(range);
			}          
		}
		// waveform names
		else if ((strcmp(name, "waveformNames"))==0) {
			DOMNamedNodeMap *attributes = child->getAttributes();
			m_waveformNames.clear();
			for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
				DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
				char *value = XMLString::transcode(attr->getValue());
				string waveformName = value;
				addWaveformName(waveformName);
			}          
		}
		// waveform addrs
		else if ((strcmp(name, "waveformAddrs"))==0) {
			DOMNamedNodeMap *attributes = child->getAttributes();
			m_waveformAddrs.clear();
			for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
				DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
				char *waveformNameValue = XMLString::transcode(attr->getName());
				string waveformName = waveformNameValue;
				char *waveformAddrValue = XMLString::transcode(attr->getValue());
				unsigned int  waveformAddr = atoi(waveformAddrValue);
				setWaveformAddr(waveformName, waveformAddr);
			}          
		}
		// waveform sizes
		else if ((strcmp(name, "waveformSizes"))==0) {
			DOMNamedNodeMap *attributes = child->getAttributes();
			m_waveformSizes.clear();
			for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
				DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
				char *waveformNameValue = XMLString::transcode(attr->getName());
				string waveformName = waveformNameValue;
				char *waveformSizeValue = XMLString::transcode(attr->getValue());
				unsigned int waveformSize = atoi(waveformSizeValue);
				setWaveformSize(waveformName, waveformSize);
			}          
		}
		// alarm limit
		else if ((strcmp(name, "alarmLimit"))==0) {
			DOMNamedNodeMap *attributes = child->getAttributes();
			m_alarmLimit.clear();
			for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
				DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
				char *typeValue = XMLString::transcode(attr->getName());
				string typeStr = typeValue;
                typeStr = typeStr.substr(1);
                int type = atoi(typeStr.c_str());
				char *limitValue = XMLString::transcode(attr->getValue());
				double limit = strtod(limitValue,0);
				setAlarmLimit(type, limit);
			}          
		}
		// alarm status
		else if ((strcmp(name, "alarmStatus"))==0) {
			DOMNamedNodeMap *attributes = child->getAttributes();
			m_alarmStatus.clear();
			for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
				DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
				char *typeValue = XMLString::transcode(attr->getName());
    			string typeStr = typeValue;
                typeStr = typeStr.substr(1);
                int type = atoi(typeStr.c_str());
				char *statusValue = XMLString::transcode(attr->getValue());
                int status = atoi(statusValue);
				if (status == 1) {
					setAlarmStatus(type, true);
				}
				else {
					setAlarmStatus(type, false);
				}
			}          
		}
		// real time alarm
		else if ((strcmp(name, "realtimeAlarm"))==0) {
			DOMNamedNodeMap *attributes = child->getAttributes();
			m_realtimeAlarm.clear();
			for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
				DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
				char *typeValue = XMLString::transcode(attr->getName());
    			string typeStr = typeValue;
                typeStr = typeStr.substr(1);
                int type = atoi(typeStr.c_str());
				char *statusValue = XMLString::transcode(attr->getValue());
				int status = atoi(statusValue);
				if (status == 1) {
					setRealtimeAlarm(type, true);
				}
				else {
					setRealtimeAlarm(type, false);
				}
			}          
		}
		// latched alarm
		else if ((strcmp(name, "latchedAlarm"))==0) {
			DOMNamedNodeMap *attributes = child->getAttributes();
			m_latchedAlarm.clear();
			for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
				DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
				char *typeValue = XMLString::transcode(attr->getName());
    			string typeStr = typeValue;
                typeStr = typeStr.substr(1);
                int type = atoi(typeStr.c_str());
				char *statusValue = XMLString::transcode(attr->getValue());
				int status = atoi(statusValue);
				if (status == 1) {
					setLatchedAlarm(type, true);
				}
				else {
					setLatchedAlarm(type, false);
				}
			}          
		}
		// modified params
		else if ((strcmp(name, "modifiedParams"))==0) {
			DOMNamedNodeMap *attributes = child->getAttributes();
			m_modifiedParams.clear();
			for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
				DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
				char *value = XMLString::transcode(attr->getValue());
				int param = atoi(value);
				addModifiedParam(param);
			}          
		}
		// params messages
		else if ((strcmp(name, "dibuParamMessages"))==0) {
			DOMNamedNodeMap *attributes = child->getAttributes();
			m_paramMessages.clear();
			for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
				DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
				char *value = XMLString::transcode(attr->getName());
     			string paramStr = value;
                paramStr = paramStr.substr(1);
                int param = atoi(paramStr.c_str());
				std::string message = Str(attr->getValue());
				addParamMessage(param, message);
			}          
		}

	    XMLString::release(&name);
	}
}

// add ava vrange, no duplicated one
void CSCCmdHDVIPerSignalVal::addVAvaRanges(double range)
{
	vector<double>::const_iterator pos;
	for (pos = m_vAvaRanges.begin(); pos != m_vAvaRanges.end(); ++pos) {
		if (range == *pos) {
			return;
		}
	}

	m_vAvaRanges.push_back(range);
}

// add ava vrange for vis, no duplicated one
void CSCCmdHDVIPerSignalVal::addVAvaRangesVis(double range)
{
	vector<double>::const_iterator pos;
	for (pos = m_vAvaRangesVis.begin(); pos != m_vAvaRangesVis.end(); ++pos) {
		if (range == *pos) {
			return;
		}
	}

	m_vAvaRangesVis.push_back(range);
}

// add ava vrange for pas, no duplicated one
void CSCCmdHDVIPerSignalVal::addVAvaRangesPas(double range)
{
	vector<double>::const_iterator pos;
	for (pos = m_vAvaRangesPas.begin(); pos != m_vAvaRangesPas.end(); ++pos) {
		if (range == *pos) {
			return;
		}
	}

	m_vAvaRangesPas.push_back(range);
}

// add ava irange, no duplicated one
void CSCCmdHDVIPerSignalVal::addIAvaRanges(double range)
{
	vector<double>::const_iterator pos;
	for (pos = m_iAvaRanges.begin(); pos != m_iAvaRanges.end(); ++pos) {
		if (range == *pos) {
			return;
		}
	}

	m_iAvaRanges.push_back(range);
}

// add modified param, no duplicated one
void CSCCmdHDVIPerSignalVal::addModifiedParam(int param)
{
	vector<int>::const_iterator pos;
	for (pos = m_modifiedParams.begin(); pos != m_modifiedParams.end(); ++pos) {
		if (param == *pos) {
			return;
		}
	}

	m_modifiedParams.push_back(param);
}

// add param message
void CSCCmdHDVIPerSignalVal::addParamMessage(int param, const string& message)
{
	m_paramMessages[param]=message;
}


// add waveform name to vector, no duplicated
void CSCCmdHDVIPerSignalVal::addWaveformName(const std::string& waveformName)
{
	vector<string>::const_iterator pos;
	for (pos = m_waveformNames.begin(); pos != m_waveformNames.end(); ++pos) {
		if (waveformName == *pos) {
			return;
		}
	}

	m_waveformNames.push_back(waveformName);
}

// set addr for specified waveform name
void CSCCmdHDVIPerSignalVal::setWaveformAddr(const std::string& waveformName, unsigned int waveformAddr)
{
	m_waveformAddrs[waveformName] = waveformAddr;

}

// set size for specified waveform name
void CSCCmdHDVIPerSignalVal::setWaveformSize(const std::string& waveformName, unsigned int waveformSize)
{
	m_waveformSizes[waveformName] = waveformSize;

}




