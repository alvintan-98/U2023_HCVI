#include "CSCDatalogSublotRecord.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

using namespace CSC::Datalog;

static const std::string idTag("SublotID");
static const std::string startTimeTag("StartTimeUTC");

void SublotRecord::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	if (m_id.empty() == false) {
		XML::addElement(*doc, *node, idTag, m_id);
	}
	if (m_startTime != 0) {
		XML::addElement(*doc, *node, startTimeTag,
		  static_cast<unsigned int>(m_startTime));
	}
}

void SublotRecord::unmarshal(void *rootNode)
{
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	DOMNodeList *nodeList = node->getChildNodes();
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *child = nodeList->item(i);
		std::string tag(Str(child->getNodeName()));
		if (tag == idTag) {
			XML::getValue(*child, m_id);
		} else if (tag == startTimeTag) {
			unsigned int t;
			XML::getValue(*child, t);
			m_startTime = static_cast<time_t>(t);
		}
	}
}
