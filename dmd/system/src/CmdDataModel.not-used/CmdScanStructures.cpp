#include <sstream>
#include "CmdScanStructures.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CSCSTILUtils.h"

void CSCCmdScanStructures::marshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdScanStructures::marshal - NULL pointer");
		e.setFormattedMessage( e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	CSCCmdResult::marshal( parent);	
	DOMDocument *doc = parent->getOwnerDocument();
	parent->setAttribute(X("Name"), X(m_name.c_str()));
	for (std::vector<CSCCmdScanChain>::iterator pos =  m_chains.begin(); 
	  pos != m_chains.end(); ++pos) {
		DOMElement *elem = doc->createElement(X("Chain"));
		pos->marshal(elem);
		parent->appendChild(elem);
	}
}

void CSCCmdScanStructures::unmarshal(DOMElement *parent)
{
   if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdScanStructures::unmarshal - Null pointer");
		e.setFormattedMessage( e.getFormat(), "Test Executive");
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
				m_name  = value;
			}
			XMLString::release(&name);
			XMLString::release(&value);
		}
	} 
	for (DOMNode *child = parent->getFirstChild(); child != 0; child =
	  child->getNextSibling()) {
		if (child->getNodeType() == DOMNode::TEXT_NODE) {
			continue;
		}
		char *name = XMLString::transcode(dynamic_cast<DOMElement*>(child)->
		  getTagName());
		if (strcmp(name, "Chain") == 0) {
			CSCCmdScanChain chain;
			chain.unmarshal(dynamic_cast<DOMElement*>(child));
			addChain(chain);
		}
		XMLString::release(&name);
	}
}

std::string CSCCmdScanStructures::toSTILString()const
{
	std::ostringstream ostr;
	std::string stilStr = ostr.str();
	return stilStr;
}

