#include "IteOptions.h"
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

void CSCIteOptions::marshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCIteOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "ITE");
		THROW_FORMAT(e);
	}
	DOMDocument *doc = parent->getOwnerDocument();;
	CSCCmdResult::marshal(parent);
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();

	std::string name = nodeFactory->getObjName(m_patToolOptions.getObjType());
	DOMElement *elem = doc->createElement(X(name.c_str()));
	m_patToolOptions.marshal(elem);
	parent->appendChild(elem);

	name = nodeFactory->getObjName(m_iteToolOptions.getObjType());
	elem = doc->createElement(X(name.c_str()));
	m_iteToolOptions.marshal(elem);
	parent->appendChild(elem);

	name = nodeFactory->getObjName(m_visualizeToolOptions.getObjType());
	elem = doc->createElement(X(name.c_str()));
	m_visualizeToolOptions.marshal(elem);
	parent->appendChild(elem);

	name = nodeFactory->getObjName(m_stilToolOptions.getObjType());
	elem = doc->createElement(X(name.c_str()));
	m_stilToolOptions.marshal(elem);
	parent->appendChild(elem);
}

void CSCIteOptions::unmarshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCIteOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "ITE");
		THROW_FORMAT(e);
	}
	DOMNode *child;
	CSCCmdResult::unmarshal(parent);
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (child = parent->getFirstChild(); child != 0; child = child->
	  getNextSibling()) {
		if (child->getNodeType() == DOMNode::TEXT_NODE) {
			continue;
		}
		char *name = XMLString::transcode(((DOMElement *)child)->getTagName());
		CSCCmdResult *param = nodeFactory->getObject(name);
		if (param) {
			param->unmarshal((DOMElement *)child);
			if (dynamic_cast<CSCPatToolOptions*>(param) != 0) {
				setPatToolOptions(*dynamic_cast<CSCPatToolOptions*>(param));
			} else if (dynamic_cast<CSCIteToolOptions*>(param) != 0) {
				setIteToolOptions(*dynamic_cast<CSCIteToolOptions*>(param));
			} else if (dynamic_cast<CSCVisualizeToolOptions*>(param) != 0) {
				setVisualizeToolOptions(*dynamic_cast<CSCVisualizeToolOptions*>(param));
			} else if (dynamic_cast<CSCStilToolOptions*>(param) != 0) {
				setStilToolOptions(*dynamic_cast<CSCStilToolOptions*>(param));
			}
		}
		XMLString::release(&name);
		delete param;
	}
}
