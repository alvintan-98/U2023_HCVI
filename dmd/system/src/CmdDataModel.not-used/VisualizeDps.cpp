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
//   Description:    visualize dps data class
//
//-----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------

#include <xercesc/util/XMLString.hpp>
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "VisualizeDps.h"

using namespace CSC::DMD;
using namespace std;

//----------------------------------------------------------------------------
// CSCVisualizeDps
//----------------------------------------------------------------------------
CSCVisualizeDps::CSCVisualizeDps()
{
	m_connectStatus = DISCONNECT;
	m_vForce = UNUSED_DOUBLE;
	m_vRange = UNUSED_DOUBLE;	
	m_measMode = MEAS_VOLTAGE;
	m_measFilter = UNUSED_DOUBLE;
	m_iLimitHi = UNUSED_DOUBLE;
	m_iLimitLo = UNUSED_DOUBLE;
	m_iRange = UNUSED_DOUBLE;
	m_iClamp = UNUSED_DOUBLE;
	m_iClampRange = UNUSED_DOUBLE;
	m_measVRange = UNUSED_DOUBLE;
	m_paramIndex = 0;

	m_signal = 0;
	m_measParamCollection = 0;
	m_paramModifyFlagCollection=0;

	for (int i=0; i<Visualize::DpsMaxParam; i++) {
		m_paramModifyFlag[i] = false;
	}

}

CSCVisualizeDps::~CSCVisualizeDps()
{
	// delete signal
	if (m_signal) {
		delete m_signal;
	}

	// delete meas params
    if (m_measParamCollection) {
        delete m_measParamCollection;
    }

	// delete modify flags
	if (m_paramModifyFlagCollection) {
		delete m_paramModifyFlagCollection;
	}
}

CSCVisualizeDps::CSCVisualizeDps(const CSCVisualizeDps&	source)
{
    if (&source != this) {
        copyData(source);
    }
}

CSCVisualizeDps &CSCVisualizeDps::operator=(const CSCVisualizeDps&	source)
{
    if (&source != this) {
       copyData(source);
    }
    return *this;
}

void CSCVisualizeDps::copyData(const CSCVisualizeDps&	source)
{
	m_connectStatus = source.getConnectStatus();
	m_vForce = source.getVForce();
	m_vRange = source.getVRange();
	m_measMode = source.getMeasMode();
	m_measFilter = source.getMeasFilter();
	m_iLimitHi = source.getILimitHi();
	m_iLimitLo = source.getILimitLo();
	m_iRange = source.getIRange();
	m_iClamp = source.getIClamp();	
	m_iClampRange = source.getIClampRange();
	m_measVRange = source.getMeasVRange();
	m_paramIndex = source.getParamIndex();

	m_signal =  new CSCCmdSignal(*(source.getSignal()));
	m_measParamCollection = new CSCVisualizeDpsMeasParamCollection(*(source.getMeasParamCollection()));
	
	for (int i=0; i<Visualize::DpsMaxParam; i++) {
		m_paramModifyFlag[i] = source.getModifyFlag(i);
	}
	addModifyFlagToCollection();
}

void CSCVisualizeDps::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCVisualizeDps::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMDocument *doc = parent->getOwnerDocument();

    // marshal the base class.
    CSCCmdResult::marshal(parent);
	
	char data[256];
	
	ltoStr(m_connectStatus, data);
	parent->setAttribute(X("connectStatus"), X(data));

	ftoStr(m_vForce, data);
    parent->setAttribute(X("vForce"), X(data));

    ftoStr(m_vRange, data);
    parent->setAttribute(X("vRange"), X(data));

	ltoStr(m_measMode, data);
    parent->setAttribute(X("measMode"), X(data));

    ftoStr(m_measFilter, data);
    parent->setAttribute(X("measFilter"), X(data));
    
	ftoStr(m_iLimitHi, data);
    parent->setAttribute(X("iLimitHi"), X(data));

	ftoStr(m_iLimitLo, data);
    parent->setAttribute(X("iLimitLo"), X(data));

	ftoStr(m_iRange, data);
    parent->setAttribute(X("iRange"), X(data));
    
	ftoStr(m_iClamp, data);
    parent->setAttribute(X("iClamp"), X(data));
   
	ftoStr(m_iClampRange, data);
    parent->setAttribute(X("iClampRange"), X(data));

	ftoStr(m_measVRange, data);
    parent->setAttribute(X("measVRange"), X(data));

	ltoStr(m_paramIndex, data);
    parent->setAttribute(X("paramIndex"), X(data));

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

	// params
	if (m_measParamCollection) {
		string name = nodeFactory->getObjName(m_measParamCollection->getObjType());
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_measParamCollection->marshal(elem);
	}

}

void CSCVisualizeDps::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCVisualizeDps::unmarshal - Null pointer");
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
			
			if ((strcmp(name, "connectStatus")) == 0) {
				m_connectStatus = (CSCConnectStatus)atoi(value);
			}
			else if ((strcmp(name, "vForce"))==0) {
				m_vForce = strtod(value,0);
			}
			else if ((strcmp(name, "vRange"))==0) {
				m_vRange = strtod(value, 0);
			}
			else if ((strcmp(name, "measMode"))==0) {
				m_measMode = (CSCMeasMode)atoi(value);
			}
			else if ((strcmp(name, "measFilter"))==0) {
				m_measFilter = strtod(value, 0);
			}
			else if ((strcmp(name, "iLimitHi"))==0) {
				m_iLimitHi = strtod(value,0);
			}
			else if ((strcmp(name, "iLimitLo"))==0) {
				m_iLimitLo = strtod(value, 0);
			}
			else if ((strcmp(name, "iRange"))==0) {
				m_iRange = strtod(value, 0);
			}
			else if ((strcmp(name, "iClamp"))==0) {
				m_iClamp = strtod(value, 0);
			}
			else if ((strcmp(name, "iClampRange"))==0) {
				m_iClampRange = strtod(value, 0);
			}
			else if ((strcmp(name, "measVRange"))==0) {
				m_measVRange = strtod(value, 0);
			}
			else if ((strcmp(name, "paramIndex"))==0) {
				m_paramIndex = atoi(value);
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
		else if (dynamic_cast <CSCVisualizeDpsMeasParamCollection *>(result) != 0) {
			m_measParamCollection = (CSCVisualizeDpsMeasParamCollection *)result;
		    m_measParamCollection->unmarshal((DOMElement *)child);
		}
		else if (dynamic_cast <CSCCmdIntCollection *>(result) != 0) {
			m_paramModifyFlagCollection = (CSCCmdIntCollection *)result;
		    m_paramModifyFlagCollection->unmarshal((DOMElement *)child);
		}

	    XMLString::release(&name);
	}

}



// add modify flags from array to collection
void CSCVisualizeDps::addModifyFlagToCollection()
{
	m_paramModifyFlagCollection = new CSCCmdIntCollection();
	for (int i=0; i<Visualize::DpsMaxParam; i++) {
		unsigned int flag = 0;
		if (m_paramModifyFlag[i]){
			flag = 1;
		}
		m_paramModifyFlagCollection->add(flag);
	}
}




