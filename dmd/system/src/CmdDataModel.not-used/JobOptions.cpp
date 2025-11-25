#include "JobOptions.h"
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

void CSCJobOptions::marshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCJobOptions::marshal - Null pointer");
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

	name = nodeFactory->getObjName(m_saveStilOptions.getObjType());
	elem = doc->createElement(X(name.c_str()));
	m_saveStilOptions.marshal(elem);
	parent->appendChild(elem);
}

void CSCJobOptions::unmarshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCJobOptions::marshal - Null pointer");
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
			if (dynamic_cast<CSCPatToolJobOptions*>(param) != 0) {
				setPatToolJobOptions(*dynamic_cast<CSCPatToolJobOptions*>(param));
			} else if (dynamic_cast<CSCIteJobOptions*>(param) != 0) {
				setIteJobOptions(*dynamic_cast<CSCIteJobOptions*>(param));
			} else if (dynamic_cast<CSCVisualizeJobOptions*>(param) != 0) {
				setVisualizeJobOptions(*dynamic_cast<CSCVisualizeJobOptions*>(param));
			} else if (dynamic_cast<CSCStilToolJobOptions*>(param) != 0) {
				setStilToolJobOptions(*dynamic_cast<CSCStilToolJobOptions*>(param));
			} else if (dynamic_cast<CSCSaveStilJobOptions*>(param) != 0) {
				setSaveStilJobOptions(*dynamic_cast<CSCSaveStilJobOptions*>(param));
			}
		}
		XMLString::release(&name);
		delete param;
	}
}
