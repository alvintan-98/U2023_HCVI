#include "CSCDatalogEDAFeedbackRecord.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

using namespace CSC::Datalog;

void *EDAFeedbackRecord::toXML(void *DOMdoc) const
{
	void *rootNode = createRootNode(DOMdoc);
	marshal(DOMdoc, rootNode);
	return rootNode;
}

void EDAFeedbackRecord::fromXML(void *rootNode)
{
	unmarshal(rootNode);
}

static const std::string serialNumberTag("SerialNumber");
static const std::string testNumberTag("TestNumber");
static const std::string testNameTag("TestName");
static const std::string feedbackTag("Feedback");

void EDAFeedbackRecord::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	SiteRecord::marshal(doc, node);
	if (m_testNumber != MissingUInt) {
		XML::addElement(*doc, *node, testNumberTag, m_testNumber);
	}
	if (m_testName.empty() == false) {
		XML::addElement(*doc, *node, testNameTag, m_testName);
	}
    if (m_serialNumber != MissingUInt) {
        XML::addElement(*doc, *node, serialNumberTag, m_serialNumber);
    }
	for (std::vector<Feedback>::const_iterator pos = m_feedback.begin();
	  pos != m_feedback.end(); ++pos) {
		DOMElement *feedbackNode = doc->createElement(X(feedbackTag));
		pos->marshal(doc, feedbackNode);
		node->appendChild(feedbackNode);
	}
}

void EDAFeedbackRecord::unmarshal(void *rootNode)
{
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	DOMNodeList *nodeList = node->getChildNodes();
	SiteRecord::unmarshal(node);
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *child = nodeList->item(i);
		std::string tag(Str(child->getNodeName()));
		if (tag == testNumberTag) {
			XML::getValue(*child, m_testNumber);
		} else if (tag == testNameTag) {
			XML::getValue(*child, m_testName);
		} else if (tag == feedbackTag) {
			Feedback feedback;
			feedback.unmarshal(child);
			addFeedback(feedback);
		}
        if (tag == serialNumberTag) {
            XML::getValue(*child, m_serialNumber);
        }
	}
}

static const std::string tagTag("Tag");
static const std::string chainNameTag("ChainName");
static const std::string cellNumberTag("CellNumber");

void Feedback::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	if (m_tag.empty() == false) {
		XML::addElement(*doc, *node, tagTag, m_tag);
	}
	if (m_chainName.empty() == false) {
		XML::addElement(*doc, *node, chainNameTag, m_chainName);
	}
	if (m_cellNumber != MissingULong) {
		XML::addElement(*doc, *node, cellNumberTag, m_cellNumber);
	}
}

void Feedback::unmarshal(void *rootNode)
{
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	DOMNodeList *nodeList = node->getChildNodes();
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *child = nodeList->item(i);
		std::string tag(Str(child->getNodeName()));
		if (tag == tagTag) {
			XML::getValue(*child, m_tag);
		} else if (tag == chainNameTag) {
			XML::getValue(*child, m_chainName);
		} else if (tag == cellNumberTag) {
			XML::getValue(*child, m_cellNumber);
		}
	}
}
