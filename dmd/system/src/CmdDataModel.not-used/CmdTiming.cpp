#include <sstream>
#include "CmdTiming.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdNodeFactory.h"
#include "CSCSTILUtils.h"

using namespace std;
void CSCCmdTiming::marshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdTiming::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	DOMDocument *doc = parent->getOwnerDocument();;
	CSCCmdResult::marshal(parent);
	parent->setAttribute(X("Name"), X(m_name.c_str()));
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (std::vector<CSCCmdWaveformTable*>::iterator pos =
	  m_waveformTables.begin(); pos != m_waveformTables.end(); ++pos) {
		std::string name = nodeFactory->getObjName((*pos)->getObjType());
		DOMElement * elem = doc->createElement(X(name.c_str()));
		(*pos)->marshal(elem);
		parent->appendChild(elem);
	}
}

void CSCCmdTiming::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdTiming::marshal - Null pointer");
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
			if (strcmp(name, "Name") == 0) {
				m_name = value;
			}
			XMLString::release(&name);
			XMLString::release(&value);
		}
	}
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (DOMNode *child = parent->getFirstChild(); child != 0; child = child->
	  getNextSibling()) {
		if ( child->getNodeType() == DOMNode::TEXT_NODE ) {
			continue;
		}
		char *name = XMLString::transcode(((DOMElement *)child)->getTagName());
		CSCCmdResult *param = nodeFactory->getObject(name);
		param->unmarshal((DOMElement *)child);
		addWaveformTable(static_cast<CSCCmdWaveformTable*>(param));
		XMLString::release(&name);
	}
}


std::string CSCCmdTiming::toSTILString()const
{
	ostringstream ostr;
	ostr << "Timing " << CSC::STIL::quoteName(m_name) << " {" << endl;
	for (std::vector<CSCCmdWaveformTable*>::const_iterator pos =
	  m_waveformTables.begin(); pos != m_waveformTables.end(); ++pos ) {
		if (pos != m_waveformTables.begin()) {
			ostr<< std::endl;
		}
		ostr << (*pos)->toSTILString();
	}
	ostr << "}" << endl;
 	std::string stilStr = ostr.str();
	return stilStr;
}

