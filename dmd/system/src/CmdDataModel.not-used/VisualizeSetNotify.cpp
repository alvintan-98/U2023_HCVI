//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:        1.0
//
//   Date:           06/16/05
//
//   Author:         Hong Lin
//
//   Description:    visualize set notify class
//
//-----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------

#include <xercesc/util/XMLString.hpp>
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "VisualizeSetNotify.h"

using namespace std;
//----------------------------------------------------------------------------
// CSCVisualizeSetNotify
//----------------------------------------------------------------------------
CSCVisualizeSetNotify::CSCVisualizeSetNotify()
{
	m_paramSize = 0;
	m_signalName = "";

	m_passFlagCollection = 0;
	m_messageCollection = 0;
}

CSCVisualizeSetNotify::~CSCVisualizeSetNotify()
{
	if (m_passFlagCollection) {
		delete m_passFlagCollection;
	}

	if (m_messageCollection) {
		delete m_messageCollection;
	}

	m_passFlags.clear();
	m_messages.clear();
}

CSCVisualizeSetNotify::CSCVisualizeSetNotify(const CSCVisualizeSetNotify&	source)
{
    if (&source != this) {
        copyData(source);
    }
}

CSCVisualizeSetNotify &CSCVisualizeSetNotify::operator=(const CSCVisualizeSetNotify&	source)
{
    if (&source != this) {
       copyData(source);
    }
    return *this;
}

void CSCVisualizeSetNotify::copyData(const CSCVisualizeSetNotify& source)
{
	m_paramSize =  source.getParamSize();
	m_signalName =  source.getSignalName();

	m_passFlags.clear();
	m_messages.clear();
	for (int i=0; i<m_paramSize; i++) {
		unsigned int flag = source.getPassFlag(i);
		m_passFlags.push_back(flag);
		string message = source.getMessage(i);
		m_messages.push_back(message);
	}
	
	addPassFlagsToCollection();
	addMessagesToCollection();
}


void CSCVisualizeSetNotify::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCVisualizeSetNotify::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMDocument *doc = parent->getOwnerDocument();

    // marshal the base class.
    CSCCmdResult::marshal(parent);

	// signal name
	if (!m_signalName.empty()) {
		parent->setAttribute(X("signalName"), X(m_signalName.c_str()));
	}

	// param size
	char data[256];
	ltoStr(m_paramSize, data);
    parent->setAttribute(X("paramSize"), X(data));

	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	DOMElement* elem;
	// pass flags
	if (m_passFlagCollection) {
		string name = nodeFactory->getObjName(m_passFlagCollection->getObjType());
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_passFlagCollection->marshal(elem);
	}

	// messages
	if (m_messageCollection) {
		string name = nodeFactory->getObjName(m_messageCollection->getObjType());
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_messageCollection->marshal(elem);
	}
}

void CSCVisualizeSetNotify::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCVisualizeSetNotify::unmarshal - Null pointer");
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
			
			if ((strcmp(name, "signalName")) == 0) {
				m_signalName = value;
			}
			else if ((strcmp(name, "paramSize"))==0) {
				m_paramSize = atoi(value);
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

		if (dynamic_cast <CSCCmdIntCollection *>(result) != 0) {
			result->unmarshal((DOMElement *)child);
			m_passFlagCollection = (CSCCmdIntCollection *) result;	
		}
		else if (dynamic_cast <CSCCmdStringCollection *>(result) != 0) {
			result->unmarshal((DOMElement *)child);
			m_messageCollection = (CSCCmdStringCollection *)result;
		}

	    XMLString::release(&name);
	}
}

void CSCVisualizeSetNotify::addPassFlagsToCollection()
{
	m_passFlagCollection = new CSCCmdIntCollection();
	for (int i=0; i<m_paramSize; i++) {
		m_passFlagCollection->add(m_passFlags[i]);
	}	
}


void CSCVisualizeSetNotify::addMessagesToCollection()
{
	m_messageCollection = new CSCCmdStringCollection();
	for (int i=0; i<m_paramSize; i++) {
		m_messageCollection->add(m_messages[i]);
	}	
}




