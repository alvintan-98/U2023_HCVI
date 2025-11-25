#include "CmdPatternTable.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdNodeFactory.h"

void CSCCmdPatternTable::marshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdPatternTable::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	DOMDocument *doc = parent->getOwnerDocument();;
	CSCCmdResult::marshal(parent);
	if (m_seqStartPattern.empty() == false) {
		parent->setAttribute(X("StartPattern"), X(m_seqStartPattern.c_str()));
	}
	char data[256];
	if (m_seqStartOffset > 0) {
		lltoStr(m_seqStartOffset, data);
		parent->setAttribute(X("StartOffset"), X(data));
	}
	if (m_failPattern.empty() == false) {
		parent->setAttribute(X("FailPattern"), X(m_failPattern.c_str()));
	}
	if (m_failOffset != std::numeric_limits<unsigned long long>::max()) {
		lltoStr(m_failOffset, data);
		parent->setAttribute(X("FailOffset"), X(data));
	}
	if (m_failSite != std::numeric_limits<unsigned int>::max()) {
		lltoStr(m_failSite, data);
		parent->setAttribute(X("FailSite"), X(data));
	}
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (std::vector<CSCCmdPatternEntry*>::iterator pos = m_patterns.begin();
	  pos != m_patterns.end(); ++pos) {
		std::string name = nodeFactory->getObjName((*pos)->getObjType());
		DOMElement * elem = doc->createElement(X(name.c_str()));
		(*pos)->marshal(elem);
		parent->appendChild(elem);
	}
}

void CSCCmdPatternTable::unmarshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdPatternTable::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	if (parent->hasAttributes()) {
		DOMNamedNodeMap *pAttributes = parent->getAttributes();
		int nSize = pAttributes->getLength();
		for(int i = 0; i < nSize; ++i) {
			DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
			char *name = XMLString::transcode(pAttributeNode->getName());
			char *value = XMLString::transcode(pAttributeNode->getValue());
			if (strcmp(name, "StartPattern") == 0) {
				m_seqStartPattern = value;
			} else if (strcmp(name, "StartOffset") == 0) {
				std::istringstream is(value);
				is >> m_seqStartOffset;
			} else if (strcmp(name, "FailPattern") == 0) {
				m_failPattern = value;
			} else if (strcmp(name, "FailOffset") == 0) {
				std::istringstream is(value);
				is >> m_failOffset;
			} else if (strcmp(name, "FailSite") == 0) {
				std::istringstream is(value);
				is >> m_failSite;
			}
			XMLString::release(&name);
			XMLString::release(&value);
		}
	}
	for (DOMNode *child = parent->getFirstChild(); child != 0; child = child->
	  getNextSibling()) {
		if (child->getNodeType() == DOMNode::TEXT_NODE) {
			continue;
		}
		char *name = XMLString::transcode(((DOMElement *)child)->getTagName());
		CSCCmdResult *param = nodeFactory->getObject(name);
		param->unmarshal((DOMElement *)child);
		add(static_cast<CSCCmdPatternEntry*>(param));
		XMLString::release(&name);
	}
}
