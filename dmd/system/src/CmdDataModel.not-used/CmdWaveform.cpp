#include <sstream>
#include "CmdWaveform.h"
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

using namespace std;

void CSCCmdWaveform::marshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdWaveform::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

	DOMDocument *doc = parent->getOwnerDocument();;
	CSCCmdResult::marshal(parent);
    if ( !m_signalName.empty() ) {
	    parent->setAttribute(X("SigName"), X(m_signalName.c_str()));
    }
    if ( !m_patExecName.empty() ) {
        parent->setAttribute(X("PatternExec"), X(m_patExecName.c_str()));
    }
	char wfc[2];
	wfc[0] = m_wfc;
	wfc[1] = 0;
	parent->setAttribute(X("Wfc"), X(wfc));
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (std::vector<CSCCmdTimeEvent*>::iterator pos = m_events.begin();
	  pos != m_events.end(); ++pos) {
		std::string name = nodeFactory->getObjName((*pos)->getObjType());
		DOMElement *subelem = doc->createElement(X(name.c_str()));
		parent->appendChild(subelem);
		(*pos)->marshal(subelem);
	}
}

void CSCCmdWaveform::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdWaveform::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);
	if (parent->hasAttributes()) {
		DOMNamedNodeMap *pAttributes = parent->getAttributes();
		int nSize = pAttributes->getLength();
		for(int i = 0; i < nSize; ++i) {
			DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
			char *name = XMLString::transcode(pAttributeNode->getName());
			char *value = XMLString::transcode(pAttributeNode->getValue());
			if (strcmp(name, "SigName") == 0) {
				m_signalName = value;
			} else if (strcmp(name, "Wfc") == 0) {
				m_wfc = value[0];
			}
            else if ( strcmp(name, "PatternExec") == 0 ) {
                m_patExecName = value;
            }
			XMLString::release(&name);
			XMLString::release(&value);
		}
	}
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (DOMNode *child = parent->getFirstChild(); child != 0; child =
	  child->getNextSibling()) {
		if ( child->getNodeType() == DOMNode::TEXT_NODE ) {
			continue;
		}
		char *name = XMLString::transcode(((DOMElement *)child)->getTagName());
		CSCCmdResult *result = nodeFactory->getObject(name);
		result->unmarshal((DOMElement *)child);
		addEvent(static_cast<CSCCmdTimeEvent*>(result));
		XMLString::release(&name);
	}
}

std::string CSCCmdWaveform::toSTILString()const
{
	ostringstream ostr;
	
	ostr << m_wfc << " { " ;

	std::vector<CSCCmdTimeEvent  *>::const_iterator pos;
	for ( pos = m_events.begin(); pos != m_events.end(); ++pos ) {
		ostr << (*pos)->toSTILString();
	}
	
	ostr << "} ";

 	std::string stilStr = ostr.str();
	return stilStr;
}
