#include "CSCDatalogSublotResultRecord.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

using namespace CSC::Datalog;

void *SublotResultRecord::toXML(void *DOMdoc) const
{
	void *rootNode = createRootNode(DOMdoc);
	marshal(DOMdoc, rootNode);
	return rootNode;
}

void SublotResultRecord::fromXML(void *rootNode)
{
	unmarshal(rootNode);
}

static const std::string finishTimeTag("FinishTimeUTC");

void SublotResultRecord::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	SublotRecord::marshal(doc, node);
	if (m_finishTime != 0) {
		XML::addElement(*doc, *node, finishTimeTag,
		  static_cast<unsigned int>(m_finishTime));
	}
}

void SublotResultRecord::unmarshal(void *rootNode)
{
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	DOMNodeList *nodeList = node->getChildNodes();
	SublotRecord::unmarshal(node);
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *child = nodeList->item(i);
		std::string tag(Str(child->getNodeName()));
		if (tag == finishTimeTag) {
			XML::getValue(*child, m_finishTime);
			break;
		}
	}
}
