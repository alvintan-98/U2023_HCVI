#include <cstdio>

#include "CSCDatalogTestRecord.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

using namespace CSC::Datalog;

std::map<std::string,unsigned int>TestRecord::m_tagMap;


static const std::string typeTag("Type");
static const std::string numberTag("Number");
static const std::string nameTag("Name");
static const std::string alarmTag("Alarmed");
static const std::string timeoutTag("Timedout");
static const std::string executedTag("Executed");
static const std::string abortTag("Aborted");
static const std::string matchTimeoutTag("MatchTimedout");
static const std::string statusTag("Status");
static const std::string textTag("Text");
static const std::string alarmIdTag("AlarmID");

void TestRecord::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	SiteRecord::marshal(doc, node);
	XML::addElement(*doc, *node, typeTag, m_testType);
	if (m_testNumber != MissingUInt) {
		XML::addElement(*doc, *node, numberTag, m_testNumber);
	}
	if (m_testName.empty() == false) {
		XML::addElement(*doc, *node, nameTag, m_testName);
	}
	if (getAlarm() == true) {
		XML::addElement(*doc, *node, alarmTag, getAlarm());
	}
	if (getTimeout() == true) {
		XML::addElement(*doc, *node, timeoutTag, getTimeout());
	}
	XML::addElement(*doc, *node, executedTag, getExecuted());
	if (getAbort() == true) {
		XML::addElement(*doc, *node, abortTag, getAbort());
	}
	if (getMatchTimeout() == true) {
		XML::addElement(*doc, *node, matchTimeoutTag, getMatchTimeout());
	}
	XML::addElement(*doc, *node, statusTag, m_testStatus);
	if (m_testText.empty() == false) {
		XML::addElement(*doc, *node, textTag, m_testText);
	}
	if (m_alarmId.empty() == false) {
		XML::addElement(*doc, *node, alarmIdTag, m_alarmId);
	}
}

enum Tags {
	TagType = 0,
	TagNumber,
	TagName,
	TagAlarm,
	TagTimeout,
	TagExecuted,
	TagAbort,
	TagMatchTimeout,
	TagStatus,
	TagText,
	TagAlarmId,
};

void TestRecord::unmarshal(void *rootNode)
{
	if (m_tagMap.size() == 0) {
		m_tagMap[typeTag] = TagType;
		m_tagMap[numberTag] = TagNumber;
		m_tagMap[nameTag] = TagName;
		m_tagMap[alarmTag] = TagAlarm;
		m_tagMap[timeoutTag] = TagTimeout;
		m_tagMap[executedTag] = TagExecuted;
		m_tagMap[abortTag] = TagAbort;
		m_tagMap[matchTimeoutTag] = TagMatchTimeout;
		m_tagMap[statusTag] = TagStatus;
		m_tagMap[textTag] = TagText;
		m_tagMap[alarmIdTag] = TagAlarmId;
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
			  case TagType:
				XML::getValue(*child, m_testType);
				break;
			  case TagNumber:
				XML::getValue(*child, m_testNumber);
				break;
			  case TagName:
				XML::getValue(*child, m_testName);
				break;
			  case TagAlarm: {
				bool flag;
				XML::getValue(*child, flag);
				setAlarm(flag);
				break; }
			  case TagTimeout: {
				bool flag;
				XML::getValue(*child, flag);
				setTimeout(flag);
				break; }
			  case TagExecuted: {
				bool flag;
				XML::getValue(*child, flag);
				setExecuted(flag);
				break; }
			  case TagAbort: {
				bool flag;
				XML::getValue(*child, flag);
				setAbort(flag);
				break; }
			  case TagMatchTimeout: {
				bool flag;
				XML::getValue(*child, flag);
				setMatchTimeout(flag);
				break; }
			  case TagStatus:
				XML::getValue(*child, m_testStatus);
				break;
			  case TagText:
				XML::getValue(*child, m_testText);
				break;
			  case TagAlarmId:
				XML::getValue(*child, m_alarmId);
				break;
			}
		}
	}
}
