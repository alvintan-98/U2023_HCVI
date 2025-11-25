#include "CSCDatalogBinMapRecord.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

using namespace CSC::Datalog;

std::map<std::string,unsigned int>Bin::m_tagMap;

void *BinMapRecord::toXML(void *DOMdoc) const
{
	void *rootNode = createRootNode(DOMdoc);
	marshal(DOMdoc, rootNode);
	return rootNode;
}

void BinMapRecord::fromXML(void *rootNode)
{
	unmarshal(rootNode);
}

static const std::string hardBinTag("HardBin");
static const std::string softBinTag("SoftBin");

void BinMapRecord::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	for (std::vector<Bin>::const_iterator pos = m_hardBins.begin();
	  pos != m_hardBins.end(); ++pos) {
		DOMElement *hardBinNode = doc->createElement(X(hardBinTag));
		pos->marshal(doc, hardBinNode);
		node->appendChild(hardBinNode);
	}
	for (std::vector<Bin>::const_iterator pos = m_softBins.begin();
	  pos != m_softBins.end(); ++pos) {
		DOMElement *softBinNode = doc->createElement(X(softBinTag));
		pos->marshal(doc, softBinNode);
		node->appendChild(softBinNode);
	}
}

void BinMapRecord::unmarshal(void *rootNode)
{
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	DOMNodeList *nodeList = node->getChildNodes();
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *child = nodeList->item(i);
		std::string tag(Str(child->getNodeName()));
		if (tag == hardBinTag) {
			Bin bin;
			bin.unmarshal(child);
			addHardBin(bin);
		} else if (tag == softBinTag) {
			Bin bin;
			bin.unmarshal(child);
			addSoftBin(bin);
		}
	}
}

static const std::string nameTag("Name");
static const std::string numberTag("Number");
static const std::string typeTag("Type");
static const std::string descriptionTag("Description");

void Bin::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	if (m_name.empty() == false) {
		XML::addElement(*doc, *node, nameTag, m_name);
	}
	if (m_number != MissingUInt) {
		XML::addElement(*doc, *node, numberTag, m_number);
	}
	if (m_type != NoBinType) {
		XML::addElement(*doc, *node, typeTag, m_type);
	}
	if (m_description.empty() == false) {
		XML::addElement(*doc, *node, descriptionTag, m_description);
	}
}

enum Tags {
	TagName = 0,
	TagNumber,
	TagType,
	TagDescription,
};

void Bin::unmarshal(void *rootNode)
{
	if (m_tagMap.size() == 0) {
		m_tagMap[nameTag] = TagName;
		m_tagMap[numberTag] = TagNumber;
		m_tagMap[typeTag] = TagType;
		m_tagMap[descriptionTag] = TagDescription;
	}
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	DOMNodeList *nodeList = node->getChildNodes();
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *child = nodeList->item(i);
		std::string tag(Str(child->getNodeName()));
		std::map<std::string,unsigned int>::const_iterator pos = 
		  m_tagMap.find(tag);
		if (pos != m_tagMap.end()) {
			switch(pos->second) {
			  case TagName:
				XML::getValue(*child, m_name);
				break;
			  case TagNumber:
				XML::getValue(*child, m_number);
				break;
			  case TagType:
				XML::getValue(*child, m_type);
				break;
			  case TagDescription:
				XML::getValue(*child, m_description);
				break;
			}
		}
	}
}
