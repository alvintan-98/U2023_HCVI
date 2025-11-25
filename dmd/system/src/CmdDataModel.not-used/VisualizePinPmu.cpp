//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:        1.0
//
//   Date:           03/16/05
//
//   Author:         Hong Lin
//
//   Description:    visualize pin pmu data class
//
//-----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------
#include <xercesc/util/XMLString.hpp>
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "VisualizePinPmu.h"

using namespace CSC::DMD;
using namespace std;

//----------------------------------------------------------------------------
// CSCVisualizePinPmu
//----------------------------------------------------------------------------

CSCVisualizePinPmu::CSCVisualizePinPmu()
{
	m_signal = 0;

	m_forceMode = UNKNOWN_FORCEMODE;
	m_connectStatus = DISCONNECT;
	m_pinPMUStatus = PINPMU_OFF;
	m_vForce= UNUSED_DOUBLE;
	m_iForce = UNUSED_DOUBLE;
	m_iLimitLo= UNUSED_DOUBLE;
	m_iLimitHi= UNUSED_DOUBLE;
	m_iRange= UNUSED_DOUBLE;
	m_vLimitHi= UNUSED_DOUBLE;	
	m_vLimitLo= UNUSED_DOUBLE;
	m_vRange= UNUSED_DOUBLE;
	m_testStatus = OFF;
	m_adcConnectStatus = DISCONNECT;
	m_delay = UNUSED_DOUBLE;
	m_adcMResult= UNUSED_DOUBLE;

	m_clampState = VCLAMP_DISABLE;
	m_forceClampVRange = UNUSED_DOUBLE;
	m_vclampHi = UNUSED_DOUBLE;
	m_vclampLo = UNUSED_DOUBLE;

	for (int i=0; i<Visualize::PinPmuMaxParam; i++) {
		m_paramModifyFlag[i] = false;
	}
	m_paramModifyFlagCollection=0;
}

CSCVisualizePinPmu::~CSCVisualizePinPmu()
{
	if (m_signal) {
		delete m_signal;
	}

	if (m_paramModifyFlagCollection) {
		delete m_paramModifyFlagCollection;
	}
}

CSCVisualizePinPmu::CSCVisualizePinPmu(const CSCVisualizePinPmu&	pinPmu)
{
    if (&pinPmu != this) {
        copyData(pinPmu);
    }
}

CSCVisualizePinPmu &CSCVisualizePinPmu::operator=(const CSCVisualizePinPmu&	pinPmu)
{
    if (&pinPmu != this) {
       copyData(pinPmu);
    }
    return *this;
}

void CSCVisualizePinPmu::copyData(const CSCVisualizePinPmu&	pinPmu)
{
	m_signal =  new CSCCmdSignal(*(pinPmu.getSignal()));

	m_forceMode = pinPmu.getForceMode();
	m_connectStatus = pinPmu.getConnectStatus();
	m_pinPMUStatus = pinPmu.getPinPMUStatus();
	m_vForce = pinPmu.getVForce();
	m_iForce = pinPmu.getIForce();
	m_iLimitLo = pinPmu.getILimitLo();
	m_iLimitHi = pinPmu.getILimitHi();
	m_iRange = pinPmu.getIRange();
	m_vLimitHi = pinPmu.getVLimitHi();	
	m_vLimitLo = pinPmu.getVLimitLo();
	m_vRange = pinPmu.getVRange();
	m_delay = pinPmu.getDelay();
	m_testStatus = pinPmu.getTestStatus();
	m_adcConnectStatus = pinPmu.getADCConnectStatus();
	m_adcMResult = pinPmu.getADCMResult();
 
	m_clampState =  pinPmu.getClampState();
	m_forceClampVRange =  pinPmu.getForceClampVRange();
	m_vclampHi =  pinPmu.getVclampHi();
	m_vclampLo =  pinPmu.getVclampLo();

	for (int i=0; i<Visualize::PinPmuMaxParam; i++) {
		m_paramModifyFlag[i] = pinPmu.getModifyFlag(i);
	}
	addModifyFlagToCollection();
}

void CSCVisualizePinPmu::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCVisualizePinPmu::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMDocument *doc = parent->getOwnerDocument();

    // marshal the base class.
    CSCCmdResult::marshal(parent);
 
   char data[256];
	
	ltoStr(m_forceMode, data);
	parent->setAttribute(X("forceMode"), X(data));

    ltoStr(m_connectStatus, data);
    parent->setAttribute(X("connectStatus"), X(data)); 

	ltoStr(m_pinPMUStatus, data);
    parent->setAttribute(X("pinPMUStatus"), X(data));

	ftoStr(m_vForce, data);
    parent->setAttribute(X("vForce"), X(data));

	ftoStr(m_iForce, data);
    parent->setAttribute(X("iForce"), X(data));

    ftoStr(m_iLimitLo, data);
    parent->setAttribute(X("iLimitLo"), X(data));

    ftoStr(m_iLimitHi, data);
    parent->setAttribute(X("iLimitHi"), X(data));
    
	ftoStr(m_iRange, data);
    parent->setAttribute(X("iRange"), X(data));

	ftoStr(m_vLimitHi, data);
    parent->setAttribute(X("vLimitHi"), X(data));

	ftoStr(m_vLimitLo, data);
    parent->setAttribute(X("vLimitLo"), X(data));
    
	ftoStr(m_vRange, data);
    parent->setAttribute(X("vRange"), X(data));

	ltoStr(m_clampState, data);
    parent->setAttribute(X("ClampState"), X(data));

	ftoStr(m_forceClampVRange, data);
    parent->setAttribute(X("ForceClampVRange"), X(data));

	ftoStr(m_vclampHi, data);
    parent->setAttribute(X("VClampHi"), X(data));
    
	ftoStr(m_vclampLo, data);
    parent->setAttribute(X("VClampLo"), X(data));

	ltoStr(m_testStatus, data);
    parent->setAttribute(X("testStatus"), X(data));

	ltoStr(m_adcConnectStatus, data);
    parent->setAttribute(X("adcConnectStatus"), X(data));

	ftoStr(m_delay, data);
    parent->setAttribute(X("adcDelay"), X(data));

	ftoStr(m_adcMResult, data);
    parent->setAttribute(X("adcMResult"), X(data));

	// child node
    DOMElement* elem;
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();

	// signals
	if (m_signal) {
		string name = nodeFactory->getObjName(m_signal->getObjType());
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_signal->marshal(elem);
	}

	// modify flags
	if (m_paramModifyFlagCollection) {
		string name = nodeFactory->getObjName(m_paramModifyFlagCollection->getObjType());
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_paramModifyFlagCollection->marshal(elem);
	}
}

void CSCVisualizePinPmu::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCVisualizePinPmu::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    CSCCmdResult::unmarshal(parent);

    if ( parent->hasAttributes()) {
        DOMNamedNodeMap *pAttributes = parent->getAttributes();
        int nSize = pAttributes->getLength();    
		for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
			char *name = XMLString::transcode(pAttributeNode->getName());
			char *value = XMLString::transcode(pAttributeNode->getValue());
			
			if ((strcmp(name, "forceMode")) == 0) {
				m_forceMode = (CSCForceMode)atoi(value);
			}
			else if ((strcmp(name, "connectStatus"))==0) {
				m_connectStatus = (CSCConnectStatus)atoi(value);
			}
			else if ((strcmp(name, "pinPMUStatus"))==0) {
				m_pinPMUStatus = (CSCPinPMUStatus)atoi(value);
			}
			else if ((strcmp(name, "vForce"))==0) {
				m_vForce = strtod(value,0);
			}
			else if ((strcmp(name, "iForce"))==0) {
				m_iForce = strtod(value,0);
			}
			else if ((strcmp(name, "iLimitLo"))==0) {
				m_iLimitLo = strtod(value, 0);
			}
			else if ((strcmp(name, "iLimitHi"))==0) {
				m_iLimitHi = strtod(value, 0);
			}
			else if ((strcmp(name, "iRange"))==0) {
				m_iRange = strtod(value,0);
			}
			else if ((strcmp(name, "vLimitHi"))==0) {
				m_vLimitHi = strtod(value, 0);
			}
			else if ((strcmp(name, "vLimitLo"))==0) {
				m_vLimitLo = strtod(value, 0);
			}
			else if ((strcmp(name, "vRange"))==0) {
				m_vRange = strtod(value, 0);
			}
			else if ((strcmp(name, "testStatus"))==0) {
				m_testStatus = (CSCControlFlags)atoi(value);
			}
			else if ((strcmp(name, "adcDelay"))==0) {
				m_delay = strtod(value,0);
			}
			else if ((strcmp(name, "adcConnectStatus"))==0) {
				m_adcConnectStatus = (CSCConnectStatus)atoi(value);
			}
            else if ((strcmp(name, "adcMResult"))==0) {
				m_adcMResult = strtod(value,0);
			}
			else if ((strcmp(name, "ClampState"))==0) {
				m_clampState = (CSCVClampStatus)atoi(value);
			}
			else if ((strcmp(name, "ForceClampVRange"))==0) {	    
				m_forceClampVRange = strtod(value, 0);
			}
            else if ((strcmp(name, "VClampHi"))==0) {
				m_vclampHi = strtod(value,0);
			}
			else if ((strcmp(name, "VClampLo"))==0) {
				m_vclampLo = strtod(value, 0);
			}

			XMLString::release(&name);
			XMLString::release(&value);
		}
	}

    DOMNode *child;
    for (child = parent->getFirstChild(); child != 0; child=child->getNextSibling()){

	    char * name = XMLString::transcode(((DOMElement *)child)->getTagName());
	    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	    CSCCmdResult *result = nodeFactory->getObject(name);
		if (dynamic_cast <CSCCmdSignal *>(result) != 0) {
			result->unmarshal((DOMElement *)child);
			m_signal = (CSCCmdSignal *) result;	
		}
		else if (dynamic_cast <CSCCmdIntCollection *>(result) != 0) {
			m_paramModifyFlagCollection = (CSCCmdIntCollection *)result;
		    m_paramModifyFlagCollection->unmarshal((DOMElement *)child);
		}

	    XMLString::release(&name);
	}
}

// add modify flags from array to collection
void CSCVisualizePinPmu::addModifyFlagToCollection()
{
	m_paramModifyFlagCollection = new CSCCmdIntCollection();
	for (int i=0; i<Visualize::PinPmuMaxParam; i++) {
		unsigned int flag = 0;
		if (m_paramModifyFlag[i]){
			flag = 1;
		}
		m_paramModifyFlagCollection->add(flag);
	}
}


