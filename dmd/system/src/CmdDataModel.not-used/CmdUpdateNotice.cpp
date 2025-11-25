#include "CmdUpdateNotice.h"
#include <string>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CscDmdApi.h"

using namespace std;
using namespace CSC::DMD;

csc::UINT32 CSCCmdUpdateNotice::m_initValue = UNUSED_LONG;


CSCCmdUpdateNotice::CSCCmdUpdateNotice()
{
         m_signal = "";
         m_updateType = csc::CSC_UNKNOWN;
         m_patAddr = m_initValue;
         m_cmdHost = csc::CSC_CMD_LINE;
}

CSCCmdUpdateNotice::~CSCCmdUpdateNotice()
{
}

// marshal/unmarshal the attribute name has to be match, otherwise, 
// can not find the attribute.

void CSCCmdUpdateNotice::marshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdUpdateNotice::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

	CSCCmdResult::marshal(parent);
	// max data digit.
	char data[256];
	if ( !m_signal.empty()) {
		parent->setAttribute(X("Signal"), X(m_signal.c_str()));
	}
	if ( m_patAddr != m_initValue ) {
		ltoStr(m_patAddr, data);
		parent->setAttribute(X("PatAddr"), X(data));
	}
	if (m_updateType != csc::CSC_UNKNOWN) {
		ltoStr(m_updateType, data);
		parent->setAttribute(X("UpdateType"), X(data));
	}
        if (m_cmdHost != csc::CSC_CMD_LINE) {
                ltoStr(m_cmdHost, data);
                parent->setAttribute(X("SendCmdHost"), X(data));
        }
}


void CSCCmdUpdateNotice::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdUpdateNotice::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);
	// get <result> node.
	// traverse all attributes, get the data and set to m_<data>.
	if ( parent->hasAttributes()) {
		DOMNamedNodeMap *pAttributes = parent->getAttributes();
		int nSize = pAttributes->getLength();
		for(int i=0;i<nSize;++i) {
			DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
			// get attribute name
			char *name = XMLString::transcode(pAttributeNode->getName());
			char *value = XMLString::transcode(pAttributeNode->getValue());
			if (!strcmp(name, "Signal")){
				m_signal = value;
			} else if (!strcmp(name, "PatAddr")){
				m_patAddr = atol(value);
			} else if ( !strcmp(name,"UpdateType")) {
				m_updateType = (csc::CSCToolsUpdateType)atoi(value);
			} else if ( !strcmp(name, "SendCmdHost")) {
				m_cmdHost = (csc::CSCCmdHost)atoi(value);
			}
			XMLString::release(&name);
			XMLString::release(&value);
		}
	}
}
