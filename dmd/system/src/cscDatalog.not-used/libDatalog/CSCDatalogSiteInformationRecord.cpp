#include "CSCDatalogSiteInformationRecord.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

using namespace CSC::Datalog;

std::map<std::string,unsigned int>SiteInformationRecord::m_tagMap;

void *SiteInformationRecord::toXML(void *DOMdoc) const
{
	void *rootNode = createRootNode(DOMdoc);
	marshal(DOMdoc, rootNode);
	return rootNode;
}

void SiteInformationRecord::fromXML(void *rootNode)
{
	unmarshal(rootNode);
}

void SiteInformationRecord::copyData(const SiteInformationRecord& source)
{
	m_siteNumbers = source.m_siteNumbers;
	m_handlerType = source.m_handlerType;
	m_handlerId = source.m_handlerId;
	m_probeCardType = source.m_probeCardType;
	m_probeCardId = source.m_probeCardId;
	m_loadBoardType = source.m_loadBoardType;
	m_loadBoardId = source.m_loadBoardId;
	m_dibBoardType = source.m_dibBoardType;
	m_dibBoardId = source.m_dibBoardId;
	m_cableType = source.m_cableType;
	m_cableId = source.m_cableId;
	m_contactorType = source.m_contactorType;
	m_contactorId = source.m_contactorId;
	m_laserType = source.m_laserType;
	m_laserId = source.m_laserId;
	m_extraType = source.m_extraType;
	m_extraId = source.m_extraId;
}

static const std::string siteTag("Site");
static const std::string handlerTypeTag("HandlerType");
static const std::string handlerIdTag("HandlerID");
static const std::string probeCardTypeTag("ProbeCardType");
static const std::string probeCardIdTag("ProbeCardID");
static const std::string loadBoardTypeTag("LoadBoardType");
static const std::string loadBoardIdTag("LoadBoardID");
static const std::string dibBoardTypeTag("DibBoardType");
static const std::string dibBoardIdTag("DibBoardID");
static const std::string cableTypeTag("CableType");
static const std::string cableIdTag("CableID");
static const std::string contactorTypeTag("ContactorType");
static const std::string contactorIdTag("ContactorID");
static const std::string laserTypeTag("LaserType");
static const std::string laserIdTag("LaserID");
static const std::string extraTypeTag("ExtraType");
static const std::string extraIdTag("ExtraID");

void SiteInformationRecord::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	for (std::vector<unsigned int>::const_iterator pos =
	  m_siteNumbers.begin(); pos != m_siteNumbers.end(); ++pos) {
		XML::addElement(*doc, *node, siteTag, *pos);
	}
	if (m_handlerType.empty() == false) {
		XML::addElement(*doc, *node, handlerTypeTag, m_handlerType);
	}
	if (m_handlerId.empty() == false) {
		XML::addElement(*doc, *node, handlerIdTag, m_handlerId);
	}
	if (m_probeCardType.empty() == false) {
		XML::addElement(*doc, *node, probeCardTypeTag, m_probeCardType);
	}
	if (m_probeCardId.empty() == false) {
		XML::addElement(*doc, *node, probeCardIdTag, m_probeCardId);
	}
	if (m_loadBoardType.empty() == false) {
		XML::addElement(*doc, *node, loadBoardTypeTag, m_loadBoardType);
	}
	if (m_loadBoardId.empty() == false) {
		XML::addElement(*doc, *node, loadBoardIdTag, m_loadBoardId);
	}
	if (m_dibBoardType.empty() == false) {
		XML::addElement(*doc, *node, dibBoardTypeTag, m_dibBoardType);
	}
	if (m_dibBoardId.empty() == false) {
		XML::addElement(*doc, *node, dibBoardIdTag, m_dibBoardId);
	}
	if (m_cableType.empty() == false) {
		XML::addElement(*doc, *node, cableTypeTag, m_cableType);
	}
	if (m_cableId.empty() == false) {
		XML::addElement(*doc, *node, cableIdTag, m_cableId);
	}
	if (m_contactorType.empty() == false) {
		XML::addElement(*doc, *node, contactorTypeTag, m_contactorType);
	}
	if (m_contactorId.empty() == false) {
		XML::addElement(*doc, *node, contactorIdTag, m_contactorId);
	}
	if (m_laserType.empty() == false) {
		XML::addElement(*doc, *node, laserTypeTag, m_laserType);
	}
	if (m_laserId.empty() == false) {
		XML::addElement(*doc, *node, laserIdTag, m_laserId);
	}
	if (m_extraType.empty() == false) {
		XML::addElement(*doc, *node, extraTypeTag, m_extraType);
	}
	if (m_extraId.empty() == false) {
		XML::addElement(*doc, *node, extraIdTag, m_extraId);
	}
}

enum Tags {
	TagSite = 0,
	TagHandlerType,
	TagHandlerId,
	TagProbeCardType,
	TagProbeCardId,
	TagLoadBoardType,
	TagLoadBoardId,
	TagDibBoardType,
	TagDibBoardId,
	TagCableType,
	TagCableId,
	TagContactorType,
	TagContactorId,
	TagLaserType,
	TagLaserId,
	TagExtraType,
	TagExtraId,
};

void SiteInformationRecord::unmarshal(void *rootNode)
{
	if (m_tagMap.size() == 0) {
		m_tagMap[siteTag] = TagSite;
		m_tagMap[handlerTypeTag] = TagHandlerType;
		m_tagMap[handlerIdTag] = TagHandlerId;
		m_tagMap[probeCardTypeTag] = TagProbeCardType;
		m_tagMap[probeCardIdTag] = TagProbeCardId;
		m_tagMap[loadBoardTypeTag] = TagLoadBoardType;
		m_tagMap[loadBoardIdTag] = TagLoadBoardId;
		m_tagMap[dibBoardTypeTag] = TagDibBoardType;
		m_tagMap[dibBoardIdTag] = TagDibBoardId;
		m_tagMap[cableTypeTag] = TagCableType;
		m_tagMap[cableIdTag] = TagCableId;
		m_tagMap[contactorTypeTag] = TagContactorType;
		m_tagMap[contactorIdTag] = TagContactorId;
		m_tagMap[laserTypeTag] = TagLaserType;
		m_tagMap[laserIdTag] = TagLaserId;
		m_tagMap[extraTypeTag] = TagExtraType;
		m_tagMap[extraIdTag] = TagExtraId;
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
			  case TagSite:
				unsigned int site;
				XML::getValue(*child, site);
				m_siteNumbers.push_back(site);
				break;
			  case TagHandlerType:
				XML::getValue(*child, m_handlerType);
				break;
			  case TagHandlerId:
				XML::getValue(*child, m_handlerId);
				break;
			  case TagProbeCardType:
				XML::getValue(*child, m_probeCardType);
				break;
			  case TagProbeCardId:
				XML::getValue(*child, m_probeCardId);
				break;
			  case TagLoadBoardType:
				XML::getValue(*child, m_loadBoardType);
				break;
			  case TagLoadBoardId:
				XML::getValue(*child, m_loadBoardId);
				break;
			  case TagDibBoardType:
				XML::getValue(*child, m_dibBoardType);
				break;
			  case TagDibBoardId:
				XML::getValue(*child, m_dibBoardId);
				break;
			  case TagCableType:
				XML::getValue(*child, m_cableType);
				break;
			  case TagCableId:
				XML::getValue(*child, m_cableId);
				break;
			  case TagContactorType:
				XML::getValue(*child, m_contactorType);
				break;
			  case TagContactorId:
				XML::getValue(*child, m_contactorId);
				break;
			  case TagLaserType:
				XML::getValue(*child, m_laserType);
				break;
			  case TagLaserId:
				XML::getValue(*child, m_laserId);
				break;
			  case TagExtraType:
				XML::getValue(*child, m_extraType);
				break;
			  case TagExtraId:
				XML::getValue(*child, m_extraId);
				break;
			}
		}
	}
}
