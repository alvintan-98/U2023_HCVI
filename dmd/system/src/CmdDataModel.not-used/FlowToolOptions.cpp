#include "FlowToolOptions.h"
#include "CSCCmdXMLUtils.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

using namespace cscCmdData;

void CSCFlowToolOptions::marshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCFlowToolOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "FlowTool");
		THROW_FORMAT(e);
	}
	CSCCmdResult::marshal(parent);

	DOMDocument *doc = parent->getOwnerDocument();

	DOMElement *node = doc->createElement(X("Frame"));
	XML::addNode(*doc, *node, "X", m_frameX);
	XML::addNode(*doc, *node, "Y", m_frameY);
	XML::addNode(*doc, *node, "Width", m_frameWidth);
	XML::addNode(*doc, *node, "Height", m_frameHeight);
	XML::addNode(*doc, *node, "TestNumberInc", m_testNumberInc);
	parent->appendChild(node);
}

void CSCFlowToolOptions::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCFlowToolOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "FlowTool");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);
	DOMNodeList *nodeList = parent->getChildNodes();
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *node = nodeList->item(i);
		if (node->getNodeType() == DOMNode::ELEMENT_NODE) {
			std::string tag(Str(node->getNodeName()));
			if (tag == "Frame") {
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t j = 0; j < childNodeList->getLength(); ++j) {
					DOMNode *childNode = childNodeList->item(j);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "X") {
							XML::getNodeValue(*childNode, m_frameX);
						} else if (childTag == "Y") {
							XML::getNodeValue(*childNode, m_frameY);
						} else if (childTag == "Width") {
							XML::getNodeValue(*childNode, m_frameWidth);
						} else if (childTag == "Height") {
							XML::getNodeValue(*childNode, m_frameHeight);
						} else if (childTag == "TestNumberInc") {
							XML::getNodeValue(*childNode, m_testNumberInc);
						}
					}
				}
			}
		}
	}
}
