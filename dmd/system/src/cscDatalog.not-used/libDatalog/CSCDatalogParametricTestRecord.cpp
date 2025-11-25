#include "CSCDatalogParametricTestRecord.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

using namespace CSC::Datalog;

void *ParametricTestRecord::toXML(void *DOMdoc) const
{
	void *rootNode = createRootNode(DOMdoc);
	marshal(DOMdoc, rootNode);
	return rootNode;
}

void ParametricTestRecord::fromXML(void *rootNode)
{
	unmarshal(rootNode);
}

static const std::string goNoGoResultTag("GoNoGoResult");
static const std::string resultTag("ParametricResult");

void ParametricTestRecord::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	TestRecord::marshal(doc, node);
	if (m_goNoGoResult != NoTestStatus) {
		XML::addElement(*doc, *node, goNoGoResultTag, m_goNoGoResult);
	}
	DOMElement *resultNode = doc->createElement(X(resultTag));
	m_result.marshal(doc, resultNode);
	node->appendChild(resultNode);
}

void ParametricTestRecord::unmarshal(void *rootNode)
{
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	DOMNodeList *nodeList = node->getChildNodes();
	TestRecord::unmarshal(rootNode);
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *child = nodeList->item(i);
		std::string tag(Str(child->getNodeName()));
		if (tag == goNoGoResultTag) {
			XML::getValue(*child, m_goNoGoResult);
		} else if (tag == resultTag) {
			m_result.unmarshal(child);
		}
	}
}
