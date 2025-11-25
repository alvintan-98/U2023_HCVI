#include "CSCDatalogSiteRecord.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

using namespace CSC::Datalog;

static const std::string siteTag("SiteNumber");

void SiteRecord::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	XML::addElement(*doc, *node, siteTag, m_siteNumber);
}

void SiteRecord::unmarshal(void *rootNode)
{
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	DOMNodeList *nodeList = node->getChildNodes();
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *child = nodeList->item(i);
		std::string tag(Str(child->getNodeName()));
		if (tag == siteTag) {
			XML::getValue(*child, m_siteNumber);
			break;
		}
	}
}
