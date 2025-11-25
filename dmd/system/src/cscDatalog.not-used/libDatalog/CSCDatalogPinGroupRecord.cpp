#include "CSCDatalogPinGroupRecord.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

using namespace CSC::Datalog;

void *PinGroupRecord::toXML(void *DOMdoc) const
{
	void *rootNode = createRootNode(DOMdoc);
	marshal(DOMdoc, rootNode);
	return rootNode;
}

void PinGroupRecord::fromXML(void *rootNode)
{
	unmarshal(rootNode);
}

static const std::string nameTag("Name");
static const std::string memberTag("Member");

void PinGroupRecord::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	if (m_name.empty() == false) {
		XML::addElement(*doc, *node, nameTag, m_name);
	}
	for (std::vector<std::string>::const_iterator pos = m_members.begin();
	  pos != m_members.end(); ++pos) {
		XML::addElement(*doc, *node, memberTag, *pos);
	}
}

void PinGroupRecord::unmarshal(void *rootNode)
{
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	DOMNodeList *nodeList = node->getChildNodes();
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *child = nodeList->item(i);
		std::string tag(Str(child->getNodeName()));
		if (tag == nameTag) {
			XML::getValue(*child, m_name);
		} else if (tag == memberTag) {
			std::string member;
			XML::getValue(*child, member);
			addMember(member);
		}
	}
}
