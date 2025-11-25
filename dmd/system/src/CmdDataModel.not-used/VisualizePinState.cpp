//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:        1.0
//
//   Date:           02/16/05
//
//   Author:         Hong Lin
//
//   Description:    visualize pin state data class
//
//-----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------

#include <xercesc/util/XMLString.hpp>
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "VisualizePinState.h"

using namespace CSC::DMD;
using namespace std;

//----------------------------------------------------------------------------
// CSCVisualizePinState
//----------------------------------------------------------------------------
CSCVisualizePinState::CSCVisualizePinState()
{
	m_signal = 0;

	m_initMode = UNKNOWN_INITMODE;
	m_vForceMode = UNKNOWN_VFORCEMODE;

	m_driverMode = UNKNOWN_DRIVEMODE;
	m_driverState = UNKNOWN_DRIVERSTATUS;
	m_driverVRange = UNUSED_DOUBLE;
	m_vih = UNUSED_DOUBLE;
	m_vil = UNUSED_DOUBLE;
	m_vihh = UNUSED_DOUBLE;

	m_comparatorState =CMP_DISABLE;
	m_comparatorVRange = UNUSED_DOUBLE;
	m_voh = UNUSED_DOUBLE;
	m_vol = UNUSED_DOUBLE;

	for (int i=0; i<Visualize::PinStateMaxParam; i++) {
		m_paramModifyFlag[i] = false;
	}
	m_paramModifyFlagCollection=0;
}

CSCVisualizePinState::~CSCVisualizePinState()
{
	if (m_signal) {
		delete m_signal;
	}

	if (m_paramModifyFlagCollection) {
		delete m_paramModifyFlagCollection;
	}
}

CSCVisualizePinState::CSCVisualizePinState(const CSCVisualizePinState&	pinState)
{
    if (&pinState != this) {
        copyData(pinState);
    }
}

CSCVisualizePinState &CSCVisualizePinState::operator=(const CSCVisualizePinState&	pinState)
{
    if (&pinState != this) {
       copyData(pinState);
    }
    return *this;
}

void CSCVisualizePinState::copyData(const CSCVisualizePinState&	pinState)
{
	m_signal =  new CSCCmdSignal(*(pinState.getSignal()));
	
	m_initMode =  pinState.getInitMode();
	m_vForceMode =  pinState.getVForceMode();

	m_driverState =  pinState.getDiverState();
	m_driverMode =  pinState.getDriverMode();
	m_driverVRange =  pinState.getDriverVRange();
	m_vih =  pinState.getVih();
	m_vil =  pinState.getVil();
	m_vihh =  pinState.getVihh();
	
	m_comparatorState =  pinState.getComparatorState();
	m_comparatorVRange =  pinState.getComparatorVRange();
	m_voh =  pinState.getVoh();
	m_vol =  pinState.getVol();

	for (int i=0; i<Visualize::PinStateMaxParam; i++) {
		m_paramModifyFlag[i] = pinState.getModifyFlag(i);
	}
	addModifyFlagToCollection();
}

void CSCVisualizePinState::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCVisualizePinState::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMDocument *doc = parent->getOwnerDocument();

    // marshal the base class.
    CSCCmdResult::marshal(parent);

    char data[256];
	
	ltoStr(m_initMode, data);
	parent->setAttribute(X("InitMode"), X(data));

    ltoStr(m_vForceMode, data);
    parent->setAttribute(X("VForceMode"), X(data)); 

	ltoStr(m_driverState, data);
    parent->setAttribute(X("DriveState"), X(data));

	ltoStr(m_driverMode, data);
    parent->setAttribute(X("DriveMode"), X(data));

	ftoStr(m_driverVRange, data);
    parent->setAttribute(X("DriverVRange"), X(data));

    ftoStr(m_vih, data);
    parent->setAttribute(X("Vih"), X(data));

    ftoStr(m_vil, data);
    parent->setAttribute(X("Vil"), X(data));
    
	ftoStr(m_vihh, data);
    parent->setAttribute(X("Vihh"), X(data));

	ltoStr(m_comparatorState, data);
    parent->setAttribute(X("ComparatorState"), X(data));

	ftoStr(m_comparatorVRange, data);
    parent->setAttribute(X("ComparatorVRange"), X(data));

	ftoStr(m_voh, data);
    parent->setAttribute(X("Voh"), X(data));
    
	ftoStr(m_vol, data);
    parent->setAttribute(X("Vol"), X(data));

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

void CSCVisualizePinState::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCVisualizePinState::unmarshal - Null pointer");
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
			
			if ((strcmp(name, "InitMode")) == 0) {
				m_initMode = (CSCInitMode)atoi(value);
			}
			else if ((strcmp(name, "VForceMode"))==0) {
				m_vForceMode = (CSCVForceMode)atoi(value);
			}
			else if ((strcmp(name, "DriveMode"))==0) {
				m_driverMode = (CSCDriveMode)atoi(value);
			}
			else if ((strcmp(name, "DriveState"))==0) {
				m_driverState = (CSCDriverStatus)atoi(value);
			}
			else if ((strcmp(name, "DriverVRange"))==0) {
				m_driverVRange = strtod(value,0);
			}
			else if ((strcmp(name, "Vih"))==0) {
				m_vih = strtod(value, 0);
			}
			else if ((strcmp(name, "Vil"))==0) {
				m_vil = strtod(value, 0);
			}
			else if ((strcmp(name, "Vihh"))==0) {
				m_vihh = strtod(value,0);
			}
			else if ((strcmp(name, "ComparatorState"))==0) {
				m_comparatorState = (CSCCmpStatus)atoi(value);
			}
			else if ((strcmp(name, "ComparatorVRange"))==0) {
				m_comparatorVRange = strtod(value, 0);
			}
			else if ((strcmp(name, "Voh"))==0) {
				m_voh = strtod(value, 0);
			}
			else if ((strcmp(name, "Vol"))==0) {
				m_vol = strtod(value, 0);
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
void CSCVisualizePinState::addModifyFlagToCollection()
{
	m_paramModifyFlagCollection = new CSCCmdIntCollection();
	for (int i=0; i<Visualize::PinStateMaxParam; i++) {
		unsigned int flag = 0;
		if (m_paramModifyFlag[i]){
			flag = 1;
		}
		m_paramModifyFlagCollection->add(flag);
	}
}

