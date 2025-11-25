#include <sstream>
#include "CSCDatalogFunctionalTestRecord.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>
#include "CSCRealTimeProcessor.h"

using namespace std;
using namespace CSC::Datalog;

std::map<std::string,unsigned int>FunctionalTestRecord::m_tagMap;

void *FunctionalTestRecord::toXML(void *DOMdoc) const
{
	void *rootNode = createRootNode(DOMdoc);
	marshal(DOMdoc, rootNode);
	return rootNode;
}

void FunctionalTestRecord::fromXML(void *rootNode)
{
	unmarshal(rootNode);
}

static const std::string startPatternNameTag("StartPatternName");
static const std::string vectorTag("Vector");
static const std::string numberTag("Number");
static const std::string addressTag("Address");
static const std::string cycleTag("Cycle");
static const std::string repeatCountTag("RepeatCount");
static const std::string patternNameTag("PatternName");
static const std::string vecTagNameTag("VectorTag");
static const std::string timeSetNameTag("TimeSet");
static const std::string opCodeTag("OpCode");
static const std::string signalTag("Signal");
static const std::string nameTag("Name");
static const std::string expectedTag("Expected");
static const std::string measuredTag("Measured");

void FunctionalTestRecord::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	TestRecord::marshal(doc, node);
	if (m_startPatternName.empty() == false) {
		XML::addElement(*doc, *node, startPatternNameTag, m_startPatternName);
	}
	for (std::vector<FunctionalVector>::const_iterator vecPos =
	  m_vectors.begin(); vecPos != m_vectors.end(); ++vecPos) {
		DOMElement *vectorNode = doc->createElement(X(vectorTag));
		if (vecPos->getNumber() != MissingULongLong) {
			XML::addElement(*doc, *vectorNode, numberTag, vecPos->getNumber());
		}
		if (vecPos->getAddress() != MissingULongLong) {
			XML::addElement(*doc, *vectorNode, addressTag,
			  vecPos->getAddress());
		}
		if (vecPos->getCycle() != MissingULongLong) {
			XML::addElement(*doc, *vectorNode, cycleTag, vecPos->getCycle());
		}
		if (vecPos->getRepeatCount() != MissingULong) {
			XML::addElement(*doc, *vectorNode, repeatCountTag,
			  vecPos->getRepeatCount());
		}
		if (vecPos->getPatternName().empty() == false) {
			XML::addElement(*doc, *vectorNode, patternNameTag,
			  vecPos->getPatternName());
		}
		if (vecPos->getVecTagName().empty() == false) {
			XML::addElement(*doc, *vectorNode, vecTagNameTag,
			  vecPos->getVecTagName());
		}
		if (vecPos->getTimeSetName().empty() == false) {
			XML::addElement(*doc, *vectorNode, timeSetNameTag,
			  vecPos->getTimeSetName());
		}
		if (vecPos->getOpCode().empty() == false) {
			XML::addElement(*doc, *vectorNode, opCodeTag, vecPos->getOpCode());
		}
		std::vector<FunctionalSignal>signals = vecPos->getSignals();
		for (std::vector<FunctionalSignal>::const_iterator sigPos =
		  signals.begin(); sigPos != signals.end(); ++sigPos) {
			DOMElement *signalNode = doc->createElement(X(signalTag));
			XML::addElement(*doc, *signalNode, nameTag,
			  getSignalName(sigPos->getSignalIndex()));
			XML::addElement(*doc, *signalNode, expectedTag,
			  sigPos->getExpectedState());
			XML::addElement(*doc, *signalNode, measuredTag,
			  sigPos->getMeasuredState());
			vectorNode->appendChild(signalNode);
		}
		node->appendChild(vectorNode);
	}
}

enum vectorTags {
	TagNumber = 0,
	TagAddress,
	TagCycle,
	TagRepeatCount,
	TagPatternName,
	TagVecTagName,
	TagTimeSetName,
	TagOpCode,
	TagSignal,
};

void FunctionalTestRecord::unmarshal(void *rootNode)
{
	if (m_tagMap.size() == 0) {
		m_tagMap[numberTag] = TagNumber;
		m_tagMap[addressTag] = TagAddress;
		m_tagMap[cycleTag] = TagCycle;
		m_tagMap[repeatCountTag] = TagRepeatCount;
		m_tagMap[patternNameTag] = TagPatternName;
		m_tagMap[vecTagNameTag] = TagVecTagName;
		m_tagMap[timeSetNameTag] = TagTimeSetName;
		m_tagMap[opCodeTag] = TagOpCode;
		m_tagMap[signalTag] = TagSignal;
	}
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	DOMNodeList *nodeList = node->getChildNodes();
	TestRecord::unmarshal(node);
	std::map<std::string,size_t>signalMap;
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *child = nodeList->item(i);
		std::string tag(Str(child->getNodeName()));
		if (tag == startPatternNameTag) {
			XML::getValue(*child, m_startPatternName);
		} else if (tag == vectorTag) {
			FunctionalVector vector;
			DOMNodeList *vecNodeList = child->getChildNodes();
			for (XMLSize_t j = 0; j < vecNodeList->getLength(); ++j) {
				DOMNode *vecChild = vecNodeList->item(j);
				std::string vecTag(Str(vecChild->getNodeName()));
				std::map<std::string,unsigned int>::const_iterator pos = 
				  m_tagMap.find(vecTag);
				unsigned long long number = MissingULongLong;
				std::string str;
				if (pos != m_tagMap.end()) {
					switch(pos->second) {
					  case TagNumber:
						XML::getValue(*vecChild, number);
						vector.setNumber(number);
						break;
					  case TagAddress:
						XML::getValue(*vecChild, number);
						vector.setAddress(number);
						break;
					  case TagCycle:
						XML::getValue(*vecChild, number);
						vector.setCycle(number);
						break;
					  case TagRepeatCount: {
						unsigned int count;
						XML::getValue(*vecChild, count);
						vector.setRepeatCount(count);
						break; }
					  case TagPatternName:
						XML::getValue(*vecChild, str);
						vector.setPatternName(str);
						break;
					  case TagTimeSetName:
						XML::getValue(*vecChild, str);
						vector.setTimeSetName(str);
						break;
					  case TagOpCode:
						XML::getValue(*vecChild, str);
						vector.setOpCode(str);
						break;
					  case TagSignal: {
						FunctionalSignal signal;
						DOMNodeList *sigNodeList = vecChild->getChildNodes();
						for (XMLSize_t k = 0; k < sigNodeList->getLength();
						  ++k) {
							DOMNode *sigChild = sigNodeList->item(k);
							std::string sigTag(Str(sigChild->getNodeName()));
							if (sigTag == nameTag) {
								std::string signalName;
								XML::getValue(*sigChild, signalName);
								size_t signalIndex;
								std::map<std::string,size_t>::iterator pos =
								  signalMap.find(signalName);
								if (pos == signalMap.end()) {
									signalIndex = m_signalNames.size();
									signalMap[signalName] = signalIndex;
									m_signalNames.push_back(signalName);
								} else {
									signalIndex = pos->second;
								}
								signal.setSignalIndex(signalIndex);
							} else if (sigTag == expectedTag) {
								VectorState expected;
								XML::getValue(*sigChild, expected);
								signal.setExpectedState(expected);
							} else if (sigTag == measuredTag) {
								VectorState measured;
								XML::getValue(*sigChild, measured);
								signal.setMeasuredState(measured);
							}
						}
						vector.addSignal(signal);
						break; }
					}
				}
			}
			addVector(vector);
		}
	}
}

std::vector<FunctionalSignal>FunctionalVector::getSignals() const
{
	return m_signals;
}

void FunctionalVector::copyData(const FunctionalVector& source)
{
	m_number = source.m_number;
	m_address = source.m_address;
	m_cycle = source.m_cycle;
	m_repeatCount = source.m_repeatCount;
	m_patternName = source.m_patternName;
	m_vecTagName = source.m_vecTagName;
	m_timeSetName = source.m_timeSetName;
	m_opCode = source.m_opCode;
	m_signals = source.m_signals;
}

