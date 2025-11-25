#include <sstream>
#include "SaveStilJobOptions.h"
#include "CSCCmdXMLUtils.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

using namespace std;
using namespace cscCmdData;

void CSCSaveStilJobOptions::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCSaveStilJobOptions::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCCmdResult::marshal(parent);    
    DOMDocument *doc = parent->getOwnerDocument();
   
 	for (std::map<std::string,std::vector<std::string> >::const_iterator pos =
	  m_patternSettings.begin(); pos != m_patternSettings.end(); ++pos) {
		DOMElement *node = doc->createElement(X("patternStilSettings"));
		node->setAttribute(X("Pattern"), X(pos->first.c_str()));
		for (std::vector<std::string>::const_iterator stilPos =
		  pos->second.begin(); stilPos != pos->second.end(); ++stilPos) {
			DOMElement *stilNode = doc->createElement(X("StilInfo"));
			stilNode->appendChild(doc->createTextNode(X(stilPos->c_str())));
			node->appendChild(stilNode);
		}
		parent->appendChild(node);
	}

 	for (std::map<std::string,std::vector<std::string> >::const_iterator pos =
	  m_specSettings.begin(); pos != m_specSettings.end(); ++pos) {
		DOMElement *node = doc->createElement(X("specStilSettings"));
		node->setAttribute(X("SpecBlock"), X(pos->first.c_str()));
		for (std::vector<std::string>::const_iterator stilPos =
		  pos->second.begin(); stilPos != pos->second.end(); ++stilPos) {
			DOMElement *stilNode = doc->createElement(X("StilInfo"));
			stilNode->appendChild(doc->createTextNode(X(stilPos->c_str())));
			node->appendChild(stilNode);
		}
		parent->appendChild(node);
	}
}

              
void CSCSaveStilJobOptions::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCSaveStilJobOptions::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Cmd Data Model");
        THROW_FORMAT(e);
    }
	CSCCmdResult::unmarshal(parent);

	DOMNodeList *nodeList = parent->getChildNodes();
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *node = nodeList->item(i);
		if (node->getNodeType() == DOMNode::ELEMENT_NODE) {
			std::string tag(Str(node->getNodeName()));
			if (tag == "patternStilSettings") {
				std::vector<std::string>stilSettings;
				std::string patternName;
				if (node->hasAttributes() == false) {
					continue;
				}
				DOMNamedNodeMap *attributes = node->getAttributes();
				for (XMLSize_t j = 0; j < attributes->getLength(); ++j) {
					DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(j));
					std::string name(Str(attr->getName()));
					std::string value(Str(attr->getValue()));
					if (name == "Pattern") {
						patternName = value;
					}
				}
				if (patternName.empty() == true) {
					continue;
				}

				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t j = 0; j < childNodeList->getLength(); ++j) {
					DOMNode *childNode = childNodeList->item(j);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "StilInfo") {
							std::string stilInfo;
							XML::getNodeValue(*childNode, stilInfo);
							stilSettings.push_back(stilInfo);
						}
					}
				}

				setPatternSettings(patternName, stilSettings);
			} 
			else if (tag == "specStilSettings") {
				std::vector<std::string>stilSettings;
				std::string specBlockName;
				if (node->hasAttributes() == false) {
					continue;
				}
				DOMNamedNodeMap *attributes = node->getAttributes();
				for (XMLSize_t j = 0; j < attributes->getLength(); ++j) {
					DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(j));
					std::string name(Str(attr->getName()));
					std::string value(Str(attr->getValue()));
					if (name == "SpecBlock") {
						specBlockName = value;
					}
				}
				if (specBlockName.empty() == true) {
					continue;
				}

				DOMNodeList *childNodeList = node->getChildNodes();
				for (XMLSize_t j = 0; j < childNodeList->getLength(); ++j) {
					DOMNode *childNode = childNodeList->item(j);
					if (childNode->getNodeType() == DOMNode::ELEMENT_NODE) {
						std::string childTag(Str(childNode->getNodeName()));
						if (childTag == "StilInfo") {
							std::string stilInfo;
							XML::getNodeValue(*childNode, stilInfo);
							stilSettings.push_back(stilInfo);
						}
					}
				}

				setSpecSettings(specBlockName, stilSettings);
			} 
		}
	}
}

void CSCSaveStilJobOptions::setPatternSettings(const std::string& name,const std::vector<std::string>& settings)
{
	std::map<std::string,std::vector<std::string> >::iterator pos = m_patternSettings.find(name);
	if (pos != m_patternSettings.end()) {
		m_patternSettings.erase(pos);
	}
	m_patternSettings.insert(std::make_pair(name, settings));
}



void CSCSaveStilJobOptions::setSpecSettings(const std::string& name,const std::vector<std::string>& settings)
{
	std::map<std::string,std::vector<std::string> >::iterator pos = m_specSettings.find(name);
	if (pos != m_specSettings.end()) {
		m_specSettings.erase(pos);
	}
	m_specSettings.insert(std::make_pair(name, settings));
}


