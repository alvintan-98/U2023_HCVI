#include "CSCDatalogMapConfigurationRecord.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

using namespace CSC::Datalog;

std::map<std::string,unsigned int>MapConfigurationRecord::m_tagMap;

void *MapConfigurationRecord::toXML(void *DOMdoc) const
{
	void *rootNode = createRootNode(DOMdoc);
	marshal(DOMdoc, rootNode);
	return rootNode;
}

void MapConfigurationRecord::fromXML(void *rootNode)
{
	unmarshal(rootNode);
}

void MapConfigurationRecord::copyData(const MapConfigurationRecord& source)
{
	m_size = source.m_size;
	m_dieHeight = source.m_dieHeight;
	m_dieWidth = source.m_dieWidth;
	m_units = source.m_units;
	m_orientation = source.m_orientation;
	m_centerX = source.m_centerX;
	m_centerY = source.m_centerY;
	m_positiveX = source.m_positiveX;
	m_positiveY = source.m_positiveY;
}

static const std::string sizeTag("Size");
static const std::string dieHeightTag("DieHeight");
static const std::string dieWidthTag("DieWidth");
static const std::string unitsTag("Units");
static const std::string orientationTag("Orientation");
static const std::string centerXTag("CenterX");
static const std::string centerYTag("CenterY");
static const std::string positiveXTag("PositiveX");
static const std::string positiveYTag("PositiveY");

void MapConfigurationRecord::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	if (m_size != MissingDouble) {
		XML::addElement(*doc, *node, sizeTag, m_size);
	}
	if (m_dieHeight != MissingDouble) {
		XML::addElement(*doc, *node, dieHeightTag, m_dieHeight);
	}
	if (m_dieWidth != MissingDouble) {
		XML::addElement(*doc, *node, dieWidthTag, m_dieWidth);
	}
	if (m_units != NoMapUnits) {
		XML::addElement(*doc, *node, unitsTag, m_units);
	}
	if (m_orientation != NoMapOrientation) {
		XML::addElement(*doc, *node, orientationTag, m_orientation);
	}
	if (m_centerX  != MissingLong) {
		XML::addElement(*doc, *node, centerXTag, m_centerX);
	}
	if (m_centerY  != MissingLong) {
		XML::addElement(*doc, *node, centerYTag, m_centerY);
	}
	if (m_positiveX != NoMapOrientation) {
		XML::addElement(*doc, *node, positiveXTag, m_positiveX);
	}
	if (m_positiveY != NoMapOrientation) {
		XML::addElement(*doc, *node, positiveYTag, m_positiveY);
	}
}

enum Tags {
	TagSize = 0,
	TagDieHeight,
	TagDieWidth,
	TagUnits,
	TagOrientation,
	TagCenterX,
	TagCenterY,
	TagPositiveX,
	TagPositiveY,
};

void MapConfigurationRecord::unmarshal(void *rootNode)
{
	if (m_tagMap.size() == 0) {
		m_tagMap[sizeTag] = TagSize;
		m_tagMap[dieHeightTag] = TagDieHeight;
		m_tagMap[dieWidthTag] = TagDieWidth;
		m_tagMap[unitsTag] = TagUnits;
		m_tagMap[orientationTag] = TagOrientation;
		m_tagMap[centerXTag] = TagCenterX;
		m_tagMap[centerYTag] = TagCenterY;
		m_tagMap[positiveXTag] = TagPositiveX;
		m_tagMap[positiveYTag] = TagPositiveY;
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
			  case TagSize:
				XML::getValue(*child, m_size);
				break;
			  case TagDieHeight:
				XML::getValue(*child, m_dieHeight);
				break;
			  case TagDieWidth:
				XML::getValue(*child, m_dieWidth);
				break;
			  case TagUnits:
				XML::getValue(*child, m_units);
				break;
			  case TagOrientation:
				XML::getValue(*child, m_orientation);
				break;
			  case TagCenterX:
				XML::getValue(*child, m_centerX);
				break;
			  case TagCenterY:
				XML::getValue(*child, m_centerY);
				break;
			  case TagPositiveX:
				XML::getValue(*child, m_positiveX);
				break;
			  case TagPositiveY:
				XML::getValue(*child, m_positiveY);
				break;
			}
		}
	}
}
