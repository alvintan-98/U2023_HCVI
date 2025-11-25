#include "CSCDatalogDeviceResultRecord.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

using namespace CSC::Datalog;

std::map<std::string,unsigned int>DeviceResultRecord::m_tagMap;

void *DeviceResultRecord::toXML(void *DOMdoc) const
{
	void *rootNode = createRootNode(DOMdoc);
	marshal(DOMdoc, rootNode);
	return rootNode;
}

void DeviceResultRecord::fromXML(void *rootNode)
{
	unmarshal(rootNode);
}

void DeviceResultRecord::copyData(const DeviceResultRecord& source)
{
	//m_retest = source.m_retest;
	m_abort = source.m_abort;
	m_status = source.m_status;
	m_numberOfTests = source.m_numberOfTests;
	m_hardBinNumber = source.m_hardBinNumber;
	m_hardBinName = source.m_hardBinName;
	m_hardBinType = source.m_hardBinType;
	m_softBinNumber = source.m_softBinNumber;
	m_softBinName = source.m_softBinName;
	m_softBinType = source.m_softBinType;
	m_testTime = source.m_testTime;
}

static const std::string retestTag("Retest");
static const std::string abortTag("Abort");
static const std::string statusTag("TestStatus");
static const std::string numberOfTestsTag("NumberOfTests");
static const std::string hardBinNumberTag("HardBinNumber");
static const std::string hardBinNameTag("HardBinName");
static const std::string hardBinTypeTag("HardBinType");
static const std::string softBinNumberTag("SoftBinNumber");
static const std::string softBinNameTag("SoftBinName");
static const std::string softBinTypeTag("SoftBinType");
static const std::string testTimeTag("TestTimeMicroSeconds");

void DeviceResultRecord::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	DeviceRecord::marshal(doc, node);
   

#if 0
	if (m_retest == true) {
		XML::addElement(*doc, *node, retestTag, m_retest);
	}
#endif
//for backward compatibility
    bool retest=getRetest();
    if (retest == true) {
		XML::addElement(*doc, *node, retestTag, retest);
	}

	if (m_abort == true) {
		XML::addElement(*doc, *node, abortTag, m_abort);
	}
	XML::addElement(*doc, *node, statusTag, m_status);
	if (m_numberOfTests != MissingUInt) {
		XML::addElement(*doc, *node, numberOfTestsTag, m_numberOfTests);
	}
	if (m_hardBinNumber != MissingUInt) {
		XML::addElement(*doc, *node, hardBinNumberTag, m_hardBinNumber);
	}
	if (m_hardBinName.empty() == false) {
		XML::addElement(*doc, *node, hardBinNameTag, m_hardBinName);
	}
	if (m_hardBinType != NoBinType) {
		XML::addElement(*doc, *node, hardBinTypeTag, m_hardBinType);
	}
	if (m_softBinNumber != MissingUInt) {
		XML::addElement(*doc, *node, softBinNumberTag, m_softBinNumber);
	}
	if (m_softBinName.empty() == false) {
		XML::addElement(*doc, *node, softBinNameTag, m_softBinName);
	}
	if (m_softBinType != NoBinType) {
		XML::addElement(*doc, *node, softBinTypeTag, m_softBinType);
	}
	if (m_testTime != MissingULongLong) {
		XML::addElement(*doc, *node, testTimeTag, m_testTime);
	}
}

enum Tags {
	TagRetest = 0,
	TagAbort,
	TagStatus,
	TagNumberOfTests,
	TagHardBinNumber,
	TagHardBinName,
	TagHardBinType,
	TagSoftBinNumber,
	TagSoftBinName,
	TagSoftBinType,
	TagTestTime,
};

void DeviceResultRecord::unmarshal(void *rootNode)
{
	if (m_tagMap.size() == 0) {
		m_tagMap[retestTag] = TagRetest;
		m_tagMap[abortTag] = TagAbort;
		m_tagMap[statusTag] = TagStatus;
		m_tagMap[numberOfTestsTag] = TagNumberOfTests;
		m_tagMap[hardBinNumberTag] = TagHardBinNumber;
		m_tagMap[hardBinNameTag] = TagHardBinName;
		m_tagMap[hardBinTypeTag] = TagHardBinType;
		m_tagMap[softBinNumberTag] = TagSoftBinNumber;
		m_tagMap[softBinNameTag] = TagSoftBinName;
		m_tagMap[softBinTypeTag] = TagSoftBinType;
		m_tagMap[testTimeTag] = TagTestTime;
	}
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	DOMNodeList *nodeList = node->getChildNodes();
	DeviceRecord::unmarshal(node);
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *child = nodeList->item(i);
		std::string tag(Str(child->getNodeName()));
		std::map<std::string,unsigned int>::const_iterator pos = 
		  m_tagMap.find(tag);
		if (pos != m_tagMap.end()) {
			switch(pos->second) {
            case TagRetest:
                //for backward compatibility
                bool retest;
				XML::getValue(*child, retest);
                setRetest(retest);
				break;
			  case TagAbort:
				XML::getValue(*child, m_abort);
				break;
			  case TagStatus:
				XML::getValue(*child, m_status);
				break;
			  case TagNumberOfTests:
				XML::getValue(*child, m_numberOfTests);
				break;
			  case TagHardBinNumber:
				XML::getValue(*child, m_hardBinNumber);
				break;
			  case TagHardBinName:
				XML::getValue(*child, m_hardBinName);
				break;
			  case TagHardBinType:
				XML::getValue(*child, m_hardBinType);
				break;
			  case TagSoftBinNumber:
				XML::getValue(*child, m_softBinNumber);
				break;
			  case TagSoftBinName:
				XML::getValue(*child, m_softBinName);
				break;
			  case TagSoftBinType:
				XML::getValue(*child, m_softBinType);
				break;
			  case TagTestTime:
				XML::getValue(*child, m_testTime);
				break;
			}
		}
	}
}
