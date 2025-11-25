#include "CSCDatalogDeviceRecord.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

using namespace CSC::Datalog;

std::map<std::string,unsigned int>DeviceRecord::m_tagMap;

static const std::string idTag("SerialNumber");
static const std::string xCoordinateTag("XCoordinate");
static const std::string yCoordinateTag("YCoordinate");
static const std::string zCoordinateTag("ZCoordinate");
static const std::string descriptionTag("Description");

void DeviceRecord::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	SiteRecord::marshal(doc, node);
	if (m_id.empty() == false) {
		XML::addElement(*doc, *node, idTag, m_id);
	}
	if (m_xCoordinate != MissingLong) {
		XML::addElement(*doc, *node, xCoordinateTag, m_xCoordinate);
	}
	if (m_yCoordinate != MissingLong) {
		XML::addElement(*doc, *node, yCoordinateTag, m_yCoordinate);
	}
	if (m_zCoordinate != MissingLong) {
		XML::addElement(*doc, *node, zCoordinateTag, m_zCoordinate);
	}
	if (m_description.empty() == false) {
		XML::addElement(*doc, *node, descriptionTag, m_description);
	}
}

enum Tags {
	TagId = 0,
	TagXCoordinate,
	TagYCoordinate,
	TagZCoordinate,
	TagDescription,
};

void DeviceRecord::unmarshal(void *rootNode)
{
	if (m_tagMap.size() == 0) {
		m_tagMap[idTag] = TagId;
		m_tagMap[xCoordinateTag] = TagXCoordinate;
		m_tagMap[yCoordinateTag] = TagYCoordinate;
		m_tagMap[zCoordinateTag] = TagZCoordinate;
		m_tagMap[descriptionTag] = TagDescription;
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
			  case TagId:
				XML::getValue(*child, m_id);
				break;
			  case TagXCoordinate:
				XML::getValue(*child, m_xCoordinate);
				break;
			  case TagYCoordinate:
				XML::getValue(*child, m_yCoordinate);
				break;
			  case TagZCoordinate:
				XML::getValue(*child, m_zCoordinate);
				break;
			  case TagDescription:
				XML::getValue(*child, m_description);
				break;
			}
		}
	}
}
