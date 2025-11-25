#include "CmdStringStringMap.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

static const char *entryTag = "Entry";
static const char *keyTag = "Key";
static const char *valueTag = "Value";

void CSCCmdStringStringMap::marshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdStringStringMap::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	CSCCmdResult::marshal(parent);
    DOMDocument *doc = parent->getOwnerDocument();
	for (std::map<std::string,std::string>::const_iterator pos =
	  m_map.begin(); pos != m_map.end(); ++pos) {
		if (pos->second.empty() == false) {
			DOMElement *element = doc->createElement(X(entryTag));
			element->setAttribute(X(keyTag), X(pos->first.c_str()));
			element->setAttribute(X(valueTag), X(pos->second.c_str()));
			parent->appendChild(element);
		}
	}
}

void CSCCmdStringStringMap::unmarshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdStringStringMap::marshal - Null pointer");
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
				std::string key;
				std::string value;
				DOMNamedNodeMap *nodeMap = node->getAttributes();
				for(XMLSize_t j = 0; j < nodeMap->getLength(); ++j) {
					DOMAttr *attr = dynamic_cast<DOMAttr*>(nodeMap->item(j));
					char *attrName = XMLString::transcode(attr->getName());
					char *attrValue = XMLString::transcode(attr->getValue());
					if (strcmp(attrName, keyTag) == 0) {
						key = attrValue;
					} else if (strcmp(attrName, valueTag) == 0) {
						value = attrValue;
					}
					XMLString::release(&attrName);
					XMLString::release(&attrValue);
				}
				if (key.empty() == false && value.empty() == false) {
					addMapEntry(key, value);
				}
			}
		}
		XMLString::release(&nodeName);
	}
}
