#include <sstream>
#include "CmdUintStringMap.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

static const char *entryTag = "Entry";
static const char *keyTag = "Key";
static const char *valueTag = "Value";

void CSCCmdUintStringMap::marshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdUintStringMap::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	CSCCmdResult::marshal(parent);
    DOMDocument *doc = parent->getOwnerDocument();
	for (std::map<unsigned int,std::string>::const_iterator pos =
	  m_map.begin(); pos != m_map.end(); ++pos) {
		DOMElement *element = doc->createElement(X(entryTag));
		char data[256];
		ltoStr(pos->first, data);
		element->setAttribute(X(keyTag), X(data));
		element->setAttribute(X(valueTag), X(pos->second.c_str()));
		parent->appendChild(element);
	}
}

void CSCCmdUintStringMap::unmarshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdUintStringMap::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);
	DOMNodeList *nodeList = parent->getChildNodes();
	for(XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *node = nodeList->item(i);
		char *nodeName = XMLString::transcode(node->getNodeName());
		if (strcmp(nodeName, entryTag) == 0) {
			if (node->hasAttributes() == true) {
				unsigned int key = static_cast<unsigned int>(-1);
				std::string value;
				DOMNamedNodeMap *nodeMap = node->getAttributes();
				for(XMLSize_t j = 0; j < nodeMap->getLength(); ++j) {
					DOMAttr *attr =
				  		dynamic_cast<DOMAttr*>(nodeMap->item(j));
					char *attrName = XMLString::transcode(attr->getName());
					char *attrValue = XMLString::transcode(attr->getValue());
					if (strcmp(attrName, keyTag) == 0) {
						std::istringstream is(attrValue);
						is >> key;
					} else if (strcmp(attrName, valueTag) == 0) {
						value = attrValue;
					}
					XMLString::release(&attrName);
					XMLString::release(&attrValue);
				}
				if (key != static_cast<unsigned int>(-1)) {
					addMapEntry(key, value);
				}
			}
		}
		XMLString::release(&nodeName);
	}
}
