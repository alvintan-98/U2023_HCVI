#include <map>
#include "QaCriteriaOptions.h"
#include "CSCCmdXMLUtils.h"
#include "CmdNodeFactory.h"
#include "CSCTstExecException.h"


using namespace cscCmdData;

// These are the options in the ~/.credence/ITE.properties file
void CSCQaCriteriaOptions::marshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCQaCriteriaOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "ITE");
		THROW_FORMAT(e);
	}
	CSCCmdResult::marshal(parent);

	DOMDocument *doc = parent->getOwnerDocument();

	XML::addNode(*doc, *parent, "TEST_NAME", m_testName);
	XML::addNode(*doc, *parent, "TEST_DESCRIPTION", m_testDesc);
	XML::addNode(*doc, *parent, "MIN_SW_VERSION", m_minSWVer);
	XML::addNode(*doc, *parent, "MAX_SW_VERSION", m_maxSWVer);
	XML::addNode(*doc, *parent, "TEST_STATUS", m_options[QaTestStatus]);
	XML::addNode(*doc, *parent, "TEST_TYPE", (unsigned int)m_testType);
	XML::addNode(*doc, *parent, "MAX_TEST_TIME", m_maxTestTime);
	XML::addNode(*doc, *parent, "TESTER_MODE", (unsigned int)m_testerMode);
	XML::addNode(*doc, *parent, "TESTER_TYPE", (unsigned int)m_testerType);
	XML::addNode(*doc, *parent, "TEST_RESULT_TYPE", (unsigned int)m_testResultType);
	XML::addNode(*doc, *parent, "FIXTURE_TYPE", m_fixtureType);
	XML::addNode(*doc, *parent, "PROGRAM_TYPE", (unsigned int)m_programType);
	XML::addNode(*doc, *parent, "COMMAND_SCRIPT", m_options[QaCmdScript]);
	XML::addNode(*doc, *parent, "USE_LOG_FOR_COMPARE", m_options[QaUseLogForCompare]);

#if 0
	DOMElement *node = doc->createElement(X("Frame"));
	XML::addNode(*doc, *node, "X", m_frameX);
	XML::addNode(*doc, *node, "Y", m_frameY);
	XML::addNode(*doc, *node, "Width", m_frameWidth);
	XML::addNode(*doc, *node, "Height", m_frameHeight);
	parent->appendChild(node);

	node = doc->createElement(X("Editors"));
	XML::addNode(*doc, *node, "Prog", m_progEditor);
	XML::addNode(*doc, *node, "Include", m_includeEditor);
	XML::addNode(*doc, *node, "Stil", m_stilEditor);
	parent->appendChild(node);
#endif
}

// These are the options in the ~/.credence/ITE.properties file
void CSCQaCriteriaOptions::unmarshal(DOMElement *parent)
{

	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCQaCriteriaOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "ITE");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);

	DOMNodeList *nodeList = parent->getChildNodes();
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *node = nodeList->item(i);
		if (node->getNodeType() == DOMNode::ELEMENT_NODE) {
			std::string tag(Str(node->getNodeName()));
			if (tag == "TEST_NAME") {
				XML::getNodeValue(*node, m_testName);
			} else if (tag == "TEST_DESCRIPTION") {
				XML::getNodeValue(*node, m_testDesc);
			} else if (tag == "MIN_SW_VERSION") {
				XML::getNodeValue(*node, m_minSWVer);
			} else if (tag == "MAX_SW_VERSION") {
				XML::getNodeValue(*node, m_maxSWVer);
			} else if (tag == "TEST_STATUS") {
				bool flag;
				XML::getNodeValue(*node, flag);
				m_options[QaTestStatus] = flag;
			} else if (tag == "TEST_TYPE") {
				unsigned int val;
				XML::getNodeValue(*node, val);
				m_testType = (QaTestType)val;
			} else if (tag == "MAX_TEST_TIME") {
				XML::getNodeValue(*node, m_maxTestTime);
			} else if (tag == "TESTER_MODE") {
				unsigned int val;
				XML::getNodeValue(*node, val);
				m_testerMode = (QaTesterMode)val;
			} else if (tag == "TESTER_TYPE") {
				unsigned int val;
				XML::getNodeValue(*node, val);
				m_testerType = (QaTesterType)val;
			} else if (tag == "TEST_RESULT_TYPE") {
				unsigned int val;
				XML::getNodeValue(*node, val);
				m_testResultType = (QaTestResultType)val;
			} else if (tag == "FIXTURE_TYPE") {
				long unsigned int val;
				XML::getNodeValue(*node, val);
				m_fixtureType = val;
			} else if (tag == "PROGRAM_TYPE") {
				unsigned int val;
				XML::getNodeValue(*node, val);
				m_programType = (QaProgramType)val;
			} else if (tag == "COMMAND_SCRIPT") {
				bool flag;
				XML::getNodeValue(*node, flag);
				m_options[QaCmdScript] = flag;
			} else if (tag == "USE_LOG_FOR_COMPARE") {
				bool flag;
				XML::getNodeValue(*node, flag);
				m_options[QaUseLogForCompare] = flag;
			}
#if 0
			} else if (tag == "Frame") {
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t j = 0; j < childNodeList->getLength(); ++j) {
					DOMNode *childNode = childNodeList->item(j);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "X") {
							XML::getNodeValue(*childNode, m_frameX);
						} else if (childTag == "Y") {
							XML::getNodeValue(*childNode, m_frameY);
						} else if (childTag == "Width") {
							XML::getNodeValue(*childNode, m_frameWidth);
						} else if (childTag == "Height") {
							XML::getNodeValue(*childNode, m_frameHeight);
						}
					}
				}
			} else if (tag == "Editors") {
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t j = 0; j < childNodeList->getLength(); ++j) {
					DOMNode *childNode = childNodeList->item(j);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "Prog") {
							XML::getNodeValue(*childNode, m_progEditor);
						} else if (childTag == "Include") {
							XML::getNodeValue(*childNode, m_includeEditor);
						} else if (childTag == "Stil") {
							XML::getNodeValue(*childNode, m_stilEditor);
						}
					}
				}
			}
#endif

		}
	}
}
