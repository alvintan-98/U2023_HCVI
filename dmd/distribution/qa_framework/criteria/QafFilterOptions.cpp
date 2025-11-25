#include <map>
#include "QafFilterOptions.h"
#include "CSCCmdXMLUtils.h"
#include "CmdNodeFactory.h"
#include "CSCTstExecException.h"


using namespace cscCmdData;

void CSCQafFilterOptions::marshal(DOMElement *parent)
{
	std::map<std::string, long unsigned int>::const_iterator fixtureIter;

	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCQafFilterOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "ITE");
		THROW_FORMAT(e);
	}
	CSCCmdResult::marshal(parent);

	DOMDocument *doc = parent->getOwnerDocument();

	// Write the Fixture Types
	DOMElement *node = doc->createElement(X("FixtureTypes"));
	
	for (fixtureIter=m_fixtureType.begin(); fixtureIter!=m_fixtureType.end(); ++fixtureIter) {
	  XML::addNode(*doc, *node, (*fixtureIter).first, (*fixtureIter).second);
	}
	parent->appendChild(node);

}

// These are the options in the ~/.credence/ITE.properties file
void CSCQafFilterOptions::unmarshal(DOMElement *parent)
{

	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCQafFilterOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "ITE");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);

	DOMNodeList *nodeList = parent->getChildNodes();
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *node = nodeList->item(i);
		if (node->getNodeType() == DOMNode::ELEMENT_NODE) {
			std::string tag(Str(node->getNodeName()));
			if (tag == "FixtureTypes") {
				long unsigned int value;
				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t j = 0; j < childNodeList->getLength(); ++j) {
					DOMNode *childNode = childNodeList->item(j);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						XML::getNodeValue(*childNode, value);
						m_fixtureType[childTag]= value;
					}
					
				}
				
			}
			
		}
	}
}
