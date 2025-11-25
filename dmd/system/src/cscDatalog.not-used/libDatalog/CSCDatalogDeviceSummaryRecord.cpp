#include "CSCDatalogDeviceSummaryRecord.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

using namespace CSC::Datalog;

std::map<std::string,unsigned int>DeviceSummaryRecord::m_tagMap;

void *DeviceSummaryRecord::toXML(void *DOMdoc) const
{
	void *rootNode = createRootNode(DOMdoc);
	marshal(DOMdoc, rootNode);
	return rootNode;
}

void DeviceSummaryRecord::fromXML(void *rootNode)
{
	unmarshal(rootNode);
}

void DeviceSummaryRecord::copyData(const DeviceSummaryRecord& source)
{
	m_deviceCount = source.m_deviceCount;
	m_retestCount = source.m_retestCount;
	m_abortCount = source.m_abortCount;
	m_goodCount = source.m_goodCount;
	m_functionalCount = source.m_functionalCount;
}

static const std::string deviceCountTag("DeviceCount");
static const std::string retestCountTag("RetestCount");
static const std::string abortCountTag("AbortCount");
static const std::string goodCountTag("GoodCount");
static const std::string functionalCountTag("FunctionalCount");

void DeviceSummaryRecord::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	SiteRecord::marshal(doc, node);
	if (m_deviceCount != MissingULong) {
		XML::addElement(*doc, *node, deviceCountTag, m_deviceCount);
	}
	if (m_retestCount != MissingULong) {
		XML::addElement(*doc, *node, retestCountTag, m_retestCount);
	}
	if (m_abortCount != MissingULong) {
		XML::addElement(*doc, *node, abortCountTag, m_abortCount);
	}
	if (m_goodCount != MissingULong) {
		XML::addElement(*doc, *node, goodCountTag, m_goodCount);
	}
	if (m_functionalCount != MissingULong) {
		XML::addElement(*doc, *node, functionalCountTag, m_functionalCount);
	}
}

enum Tags {
	TagDeviceCount = 0,
	TagRetestCount,
	TagAbortCount,
	TagGoodCount,
	TagFunctionalCount,
};

void DeviceSummaryRecord::unmarshal(void *rootNode)
{
	if (m_tagMap.size() == 0) {
		m_tagMap[deviceCountTag] = TagDeviceCount;
		m_tagMap[retestCountTag] = TagRetestCount;
		m_tagMap[abortCountTag] = TagAbortCount;
		m_tagMap[goodCountTag] = TagGoodCount;
		m_tagMap[functionalCountTag] = TagFunctionalCount;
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
			  case TagDeviceCount:
				XML::getValue(*child, m_deviceCount);
				break;
			  case TagRetestCount:
				XML::getValue(*child, m_retestCount);
				break;
			  case TagAbortCount:
				XML::getValue(*child, m_abortCount);
				break;
			  case TagGoodCount:
				XML::getValue(*child, m_goodCount);
				break;
			  case TagFunctionalCount:
				XML::getValue(*child, m_functionalCount);
				break;
			}
		}
	}
}
