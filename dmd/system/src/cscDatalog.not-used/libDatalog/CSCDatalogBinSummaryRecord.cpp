#include "CSCDatalogBinSummaryRecord.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

using namespace CSC::Datalog;

std::map<std::string,unsigned int>BinSummaryRecord::m_tagMap;

static const std::string numberTag("Number");
static const std::string nameTag("Name");
static const std::string typeTag("Type");
static const std::string descriptionTag("Description");
static const std::string deviceCountTag("DeviceCount");

void BinSummaryRecord::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	SiteRecord::marshal(doc, node);
	if (m_number != MissingUInt) {
		XML::addElement(*doc, *node, numberTag, m_number);
	}
	if (m_name.empty() == false) {
		XML::addElement(*doc, *node, nameTag, m_name);
	}
	XML::addElement(*doc, *node, typeTag, m_type);
	if (m_description.empty() == false) {
		XML::addElement(*doc, *node, descriptionTag, m_description);
	}
	if (m_deviceCount != MissingULong) {
		XML::addElement(*doc, *node, deviceCountTag, m_deviceCount);
	}
}

enum Tags {
	TagNumber = 0,
	TagName,
	TagType,
	TagDescription,
	TagDeviceCount,
};

void BinSummaryRecord::unmarshal(void *rootNode)
{
	if (m_tagMap.size() == 0) {
		m_tagMap[numberTag] = TagNumber;
		m_tagMap[nameTag] = TagName;
		m_tagMap[typeTag] = TagType;
		m_tagMap[descriptionTag] = TagDescription;
		m_tagMap[deviceCountTag] = TagDeviceCount;
	}
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	DOMNodeList *nodeList = node->getChildNodes();
	SiteRecord::unmarshal(node);
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *child = nodeList->item(i);
		std::string tag(Str(child->getNodeName()));
		std::map<std::string,unsigned int>::const_iterator pos = 
		  m_tagMap.find(tag);
		if (pos != m_tagMap.end()) {
			switch(pos->second) {
			  case TagNumber:
				XML::getValue(*child, m_number);
				break;
			  case TagName:
				XML::getValue(*child, m_name);
				break;
			  case TagType:
				XML::getValue(*child, m_type);
				break;
			  case TagDescription:
				XML::getValue(*child, m_description);
				break;
			  case TagDeviceCount:
				XML::getValue(*child, m_deviceCount);
				break;
			}
		}
	}
}
