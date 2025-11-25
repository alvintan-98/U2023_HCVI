#include "CmdPatternEntry.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

void CSCCmdPatternEntry::marshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdPatternEntry::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

	CSCCmdResult::marshal(parent);
	parent->setAttribute(X("FileName"), X(m_fileName.c_str()));
	parent->setAttribute(X("PatternName"), X(m_patternName.c_str()));
	char data[256];
	lltoStr(m_startAddr, data);
	parent->setAttribute(X("Addr"), X(data));
	lltoStr(m_size, data);
	parent->setAttribute(X("Size"), X(data));
	lltoStr(m_scanSize, data);
	parent->setAttribute(X("ScanSize"), X(data));
	if (m_deterministic == false) {
		parent->setAttribute(X("Deterministic"), X("0"));
	}
}

void CSCCmdPatternEntry::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdPatternEntry::marshal - Null pointer");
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
			if (strcmp(name, "FileName") == 0) {
				m_fileName = value;
			} else if (strcmp(name, "PatternName") == 0) {
				m_patternName = value;
			} else if (strcmp(name, "Addr") == 0) {
#if defined(_MSC_VER)
				m_startAddr = _atoi64(value);
#else
				m_startAddr = atoll(value);
#endif
			} else if (strcmp(name, "Size") == 0) {
#if defined(_MSC_VER)
				m_size = _atoi64(value);
#else
				m_size = atoll(value);
#endif
			} else if (strcmp(name, "ScanSize") == 0) {
#if defined(_MSC_VER)
				m_scanSize = _atoi64(value);
#else
				m_scanSize = atoll(value);
#endif
			} else if (strcmp(name, "Deterministic") == 0) {
				m_deterministic = false;
			}
			XMLString::release(&name);
			XMLString::release(&value);
		}
	}
}
