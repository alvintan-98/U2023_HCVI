#include "CSCDatalogMapResultRecord.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

using namespace CSC::Datalog;

std::map<std::string,unsigned int>MapResultRecord::m_tagMap;

void *MapResultRecord::toXML(void *DOMdoc) const
{
	void *rootNode = createRootNode(DOMdoc);
	marshal(DOMdoc, rootNode);
	return rootNode;
}

void MapResultRecord::fromXML(void *rootNode)
{
	unmarshal(rootNode);
}

void MapResultRecord::copyData(const MapResultRecord& source)
{
	m_finishTime = source.m_finishTime;
	m_deviceCount = source.m_deviceCount;
	m_retestCount = source.m_retestCount;
	m_abortCount = source.m_abortCount;
	m_goodCount = source.m_goodCount;
	m_functionalCount = source.m_functionalCount;
	m_fabId = source.m_fabId;
	m_frameId = source.m_frameId;
	m_maskId = source.m_maskId;
	m_userDescription = source.m_userDescription;
	m_execDescription = source.m_execDescription;
}

static const std::string finishTimeTag("FinishTimeUTC");
static const std::string deviceCountTag("DeviceCount");
static const std::string retestCountTag("RetestCount");
static const std::string abortCountTag("AbortCount");
static const std::string goodCountTag("GoodCount");
static const std::string functionalCountTag("FunctionalCount");
static const std::string fabIdTag("FabID");
static const std::string frameIdTag("FrameID");
static const std::string maskIdTag("maskID");
static const std::string userDescriptionTag("UserDescription");
static const std::string execDescriptionTag("ExecDescription");

void MapResultRecord::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	MapRecord::marshal(doc, node);
	if (m_finishTime != 0) {
		XML::addElement(*doc, *node, finishTimeTag,
		  static_cast<unsigned int>(m_finishTime));
	}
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
	if (m_fabId.empty() == false) {
		XML::addElement(*doc, *node, fabIdTag, m_fabId);
	}
	if (m_frameId.empty() == false) {
		XML::addElement(*doc, *node, frameIdTag, m_frameId);
	}
	if (m_maskId.empty() == false) {
		XML::addElement(*doc, *node, maskIdTag, m_maskId);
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
	TagDeviceCount,
	TagRetestCount,
	TagAbortCount,
	TagGoodCount,
	TagFunctionalCount,
	TagFabId,
	TagFrameId,
	TagMaskId,
	TagUserDescription,
	TagExecDescription,
};

void MapResultRecord::unmarshal(void *rootNode)
{
	if (m_tagMap.size() == 0) {
		m_tagMap[finishTimeTag] = TagFinishTime;
		m_tagMap[deviceCountTag] = TagDeviceCount;
		m_tagMap[retestCountTag] = TagRetestCount;
		m_tagMap[abortCountTag] = TagAbortCount;
		m_tagMap[goodCountTag] = TagGoodCount;
		m_tagMap[functionalCountTag] = TagFunctionalCount;
		m_tagMap[fabIdTag] = TagFabId;
		m_tagMap[frameIdTag] = TagFrameId;
		m_tagMap[maskIdTag] = TagMaskId;
		m_tagMap[userDescriptionTag] = TagUserDescription;
		m_tagMap[execDescriptionTag] = TagExecDescription;
	}
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	DOMNodeList *nodeList = node->getChildNodes();
	MapRecord::unmarshal(node);
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *child = nodeList->item(i);
		std::string tag(Str(child->getNodeName()));
		std::map<std::string,unsigned int>::const_iterator pos = 
		  m_tagMap.find(tag);
		if (pos != m_tagMap.end()) {
			switch(pos->second) {
			  case TagFinishTime:
				XML::getValue(*child, m_finishTime);
				break;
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
			  case TagFabId:
				XML::getValue(*child, m_fabId);
				break;
			  case TagFrameId:
				XML::getValue(*child, m_frameId);
				break;
			  case TagMaskId:
				XML::getValue(*child, m_maskId);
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
