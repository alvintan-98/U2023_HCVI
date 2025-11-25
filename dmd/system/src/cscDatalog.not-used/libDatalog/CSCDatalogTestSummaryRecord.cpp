#include "CSCDatalogTestSummaryRecord.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

using namespace CSC::Datalog;

std::map<std::string,unsigned int>TestSummaryRecord::m_tagMap;

void *TestSummaryRecord::toXML(void *DOMdoc) const
{
	void *rootNode = createRootNode(DOMdoc);
	marshal(DOMdoc, rootNode);
	return rootNode;
}

void TestSummaryRecord::fromXML(void *rootNode)
{
	unmarshal(rootNode);
}

void TestSummaryRecord::copyData(const TestSummaryRecord& source)
{
	m_number = source.m_number;
	m_name = source.m_name;
	m_type = source.m_type;
	m_sequenceName = source.m_sequenceName;
	m_label = source.m_label;
	m_executionCount = source.m_executionCount;
	m_failCount = source.m_failCount;
	m_alarmCount = source.m_alarmCount;
	m_averageTime = source.m_averageTime;
	m_minimumValue = source.m_minimumValue;
	m_maximumValue = source.m_maximumValue;
	m_resultSum = source.m_resultSum;
	m_resultSumSquare = source.m_resultSumSquare;
}

static const std::string numberTag("Number");
static const std::string nameTag("Name");
static const std::string typeTag("Type");
static const std::string sequenceNameTag("SequenceName");
static const std::string labelTag("Label");
static const std::string executionCountTag("ExecutionCount");
static const std::string failCountTag("FailCount");
static const std::string alarmCountTag("AlarmCount");
static const std::string averageTimeTag("AverageTimeMicroSeconds");
static const std::string minimumValueTag("MinimumValue");
static const std::string maximumValueTag("MaximumValue");
static const std::string resultSumTag("ResultSum");
static const std::string resultSumSquareTag("ResultSumSquare");

void TestSummaryRecord::marshal(void *DOMdoc, void *rootNode) const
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
	if (m_type != NoTestType) {
		XML::addElement(*doc, *node, typeTag, m_type);
	}
	if (m_sequenceName.empty() == false) {
		XML::addElement(*doc, *node, sequenceNameTag, m_sequenceName);
	}
	if (m_label.empty() == false) {
		XML::addElement(*doc, *node, labelTag, m_label);
	}
	if (m_executionCount != MissingULong) {
		XML::addElement(*doc, *node, executionCountTag, m_executionCount);
	}
	if (m_failCount != MissingULong) {
		XML::addElement(*doc, *node, failCountTag, m_failCount);
	}
	if (m_alarmCount != MissingULong) {
		XML::addElement(*doc, *node, alarmCountTag, m_alarmCount);
	}
	if (m_averageTime  != MissingULongLong) {
		XML::addElement(*doc, *node, averageTimeTag, m_averageTime);
	}
	if (m_minimumValue != MissingDouble) {
		XML::addElement(*doc, *node, minimumValueTag, m_minimumValue);
	}
	if (m_maximumValue != MissingDouble) {
		XML::addElement(*doc, *node, maximumValueTag, m_maximumValue);
	}
	if (m_resultSum != MissingDouble) {
		XML::addElement(*doc, *node, resultSumTag, m_resultSum);
	}
	if (m_resultSumSquare != MissingDouble) {
		XML::addElement(*doc, *node, resultSumSquareTag, m_resultSumSquare);
	}
}

enum Tags {
	TagNumber = 0,
	TagName,
	TagType,
	TagSequenceName,
	TagLabel,
	TagExecutionCount,
	TagFailCount,
	TagAlarmCount,
	TagAverageTime,
	TagMinimumValue,
	TagMaximumValue,
	TagResultSum,
	TagResultSumSquare,
};

void TestSummaryRecord::unmarshal(void *rootNode)
{
	if (m_tagMap.size() == 0) {
		m_tagMap[numberTag] = TagNumber;
		m_tagMap[nameTag] = TagName;
		m_tagMap[typeTag] = TagType;
		m_tagMap[sequenceNameTag] = TagSequenceName;
		m_tagMap[labelTag] = TagLabel;
		m_tagMap[executionCountTag] = TagExecutionCount;
		m_tagMap[failCountTag] = TagFailCount;
		m_tagMap[alarmCountTag] = TagAlarmCount;
		m_tagMap[averageTimeTag] = TagAverageTime;
		m_tagMap[minimumValueTag] = TagMinimumValue;
		m_tagMap[maximumValueTag] = TagMaximumValue;
		m_tagMap[resultSumTag] = TagResultSum;
		m_tagMap[resultSumSquareTag] = TagResultSumSquare;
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
			  case TagSequenceName:
				XML::getValue(*child, m_sequenceName);
				break;
			  case TagLabel:
				XML::getValue(*child, m_label);
				break;
			  case TagExecutionCount:
				XML::getValue(*child, m_executionCount);
				break;
			  case TagFailCount:
				XML::getValue(*child, m_failCount);
				break;
			  case TagAlarmCount:
				XML::getValue(*child, m_alarmCount);
				break;
			  case TagAverageTime:
				XML::getValue(*child, m_averageTime);
				break;
			  case TagMinimumValue:
				XML::getValue(*child, m_minimumValue);
				break;
			  case TagMaximumValue:
				XML::getValue(*child, m_maximumValue);
				break;
			  case TagResultSum:
				XML::getValue(*child, m_resultSum);
				break;
			  case TagResultSumSquare:
				XML::getValue(*child, m_resultSumSquare);
				break;
			}
		}
	}
}
