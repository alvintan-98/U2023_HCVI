#include "CmdDmdStatus.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

static const char *commandTag = "Command";
static const char *statusTag = "Status";

void CSCCmdDmdStatus::marshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdDmdStatus::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	CSCCmdResult::marshal(parent);
	if (m_command.empty() == false) {
		parent->setAttribute(X(commandTag), X(m_command.c_str()));
	}
	char data[256];
	ltoStr(m_status, data);
	parent->setAttribute(X(statusTag), X(data));
	if (m_errorMessage.empty() == false) {
		DOMDocument *doc = parent->getOwnerDocument();
		parent->appendChild(doc->createTextNode(X(m_errorMessage.c_str())));
	}
}

void CSCCmdDmdStatus::unmarshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdDmdStatus::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);
	if (parent->hasAttributes() == true) {
		DOMNamedNodeMap *pAttributes = parent->getAttributes();
		for(XMLSize_t i = 0; i < pAttributes->getLength(); ++i) {
			DOMAttr *pAttributeNode =
			  dynamic_cast<DOMAttr*>(pAttributes->item(i));
			char *name = XMLString::transcode(pAttributeNode->getName());
			char *value = XMLString::transcode(pAttributeNode->getValue());
			if (strcmp(name, commandTag) == 0) {
				m_command = value;
			} else if (strcmp(name, statusTag) == 0) {
				m_status = static_cast<CSC::DMD::CSCCommandStatus>(
				  atoi(value));
			}
			XMLString::release(&name);
			XMLString::release(&value);
		}
	}
	if (parent->hasChildNodes() == true) {
		DOMNodeList *childNodes = parent->getChildNodes();
		for (XMLSize_t i = 0; i < childNodes->getLength(); ++i) {
			DOMNode *childNode = childNodes->item(i);
			if (childNode->getNodeType() == DOMNode::TEXT_NODE) {
				m_errorMessage = Str(childNode->getNodeValue());
			}
		}
	}
}
