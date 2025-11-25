#include "CSCDatalogLotResultRecord.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

using namespace CSC::Datalog;

std::map<std::string,unsigned int>LotResultRecord::m_tagMap;

void *LotResultRecord::toXML(void *DOMdoc) const
{
	void *rootNode = createRootNode(DOMdoc);
	marshal(DOMdoc, rootNode);
	return rootNode;
}

void LotResultRecord::fromXML(void *rootNode)
{
	unmarshal(rootNode);
}

static const std::string finishTimeTag("FinishTimeUTC");
static const std::string dispositionCodeTag("DispositionCode");
static const std::string userDescriptionTag("UserDescription");
static const std::string execDescriptionTag("ExecDescription");

void LotResultRecord::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	LotRecord::marshal(doc, node);
	if (m_finishTime > 0) {
		XML::addElement(*doc, *node, finishTimeTag,
		  static_cast<unsigned int>(m_finishTime));
	}
	if (m_dispositionCode != ' ') {
		XML::addElement(*doc, *node, dispositionCodeTag, m_dispositionCode);
	}
	if (m_userDescription.empty() == false) {
		XML::addElement(*doc, *node, userDescriptionTag, m_userDescription);
	}
	if (m_execDescription.empty() == false) {
		XML::addElement(*doc, *node, execDescriptionTag, m_execDescription);
	}
}

enum Tags {
	TagFinishTime = 0,
	TagDispositionCode,
	TagUserDescription,
	TagExecDescription,
};

void LotResultRecord::unmarshal(void *rootNode)
{
	if (m_tagMap.size() == 0) {
		m_tagMap[finishTimeTag] = TagFinishTime;
		m_tagMap[dispositionCodeTag] = TagDispositionCode;
		m_tagMap[userDescriptionTag] = TagUserDescription;
		m_tagMap[execDescriptionTag] = TagExecDescription;
	}
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	DOMNodeList *nodeList = node->getChildNodes();
	LotRecord::unmarshal(node);
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *child = nodeList->item(i);
		std::string tag(Str(child->getNodeName()));
		std::map<std::string,unsigned int>::const_iterator pos = 
		  m_tagMap.find(tag);
		if (pos != m_tagMap.end()) {
			switch(pos->second) {
			  case TagFinishTime: {
				unsigned int t;
				XML::getValue(*child, t);
				m_finishTime = static_cast<time_t>(t);
				break; }
			  case TagDispositionCode:
				XML::getValue(*child, m_dispositionCode);
				break;
			  case TagUserDescription:
				XML::getValue(*child, m_userDescription);
				break;
			  case TagExecDescription:
				XML::getValue(*child, m_execDescription);
				break;
			}
		}
	}
}
