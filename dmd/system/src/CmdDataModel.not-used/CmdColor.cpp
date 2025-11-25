#include "CmdColor.h"
#include "CSCCmdXMLUtils.h"

using namespace cscCmdData;

void CSCCmdColor::toXML(DOMDocument& doc, DOMNode& parent,
  const std::string& tag)
{
	DOMElement *node = doc.createElement(X(tag.c_str()));
	XML::addNode(doc, *node, "Red", static_cast<unsigned int>(m_red));
	XML::addNode(doc, *node, "Green", static_cast<unsigned int>(m_green));
	XML::addNode(doc, *node, "Blue", static_cast<unsigned int>(m_blue));
	parent.appendChild(node);
}

void CSCCmdColor::fromXML(const DOMNode& node)
{
	DOMNodeList *nodeList = node.getChildNodes();
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *child = nodeList->item(i);
		if (child->getNodeType() == DOMNode::ELEMENT_NODE) {
			std::string tag(Str(child->getNodeName()));
			unsigned int value;
			if (tag == "Red") {
				XML::getNodeValue(*child, value);
				m_red = static_cast<unsigned char>(value);
			} else if (tag == "Green") {
				XML::getNodeValue(*child, value);
				m_green = static_cast<unsigned char>(value);
			} else if (tag == "Blue") {
				XML::getNodeValue(*child, value);
				m_blue = static_cast<unsigned char>(value);
			}
		}
	}
}
