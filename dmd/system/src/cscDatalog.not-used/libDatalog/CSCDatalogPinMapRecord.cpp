#include <sstream>
#include "CSCDatalogPinMapRecord.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

using namespace CSC::Datalog;

std::map<std::string,unsigned int>Pin::m_tagMap;

void *PinMapRecord::toXML(void *DOMdoc) const
{
	void *rootNode = createRootNode(DOMdoc);
	marshal(DOMdoc, rootNode);
	return rootNode;
}

void PinMapRecord::fromXML(void *rootNode)
{
	unmarshal(rootNode);
}

static const std::string siteTag("Site");
static const std::string pinTag("Pin");

void PinMapRecord::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	for (std::vector<unsigned int>::const_iterator pos =
	  m_siteNumbers.begin(); pos != m_siteNumbers.end(); ++pos) {
		XML::addElement(*doc, *node, siteTag, *pos);
	}
	for (std::vector<Pin>::const_iterator pos = m_pins.begin();
	  pos != m_pins.end(); ++pos) {
		DOMElement *pinNode = doc->createElement(X(pinTag));
		pos->marshal(doc, pinNode);
		node->appendChild(pinNode);
	}
}

void PinMapRecord::unmarshal(void *rootNode)
{
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	DOMNodeList *nodeList = node->getChildNodes();
	for (XMLSize_t i = 0; i < nodeList->getLength(); ++i) {
		DOMNode *child = nodeList->item(i);
		std::string tag(Str(child->getNodeName()));
		if (tag == siteTag) {
			unsigned int siteNumber;
			XML::getValue(*child, siteNumber);
			addSiteNumber(siteNumber);
		} else if (tag == pinTag) {
			Pin pin;
			pin.unmarshal(child);
			addPin(pin);
		}
	}
}
static const std::string nameTag("Name");
static const std::string typeTag("Type");
static const std::string logicalNameTag("LogicalName");
static const std::string resourceNameTag("ResourceName");
static const std::string chassisTag("Chassis");
static const std::string slotTag("Slot");
static const std::string channelTag("Channel");
static const std::string siteAttr("Site");

void Pin::marshal(void *DOMdoc, void *rootNode) const
{
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	if (m_name.empty() == false) {
		XML::addElement(*doc, *node, nameTag, m_name);
	}
	XML::addElement(*doc, *node, typeTag, m_type);
	if (m_logicalName.empty() == false) {
		XML::addElement(*doc, *node, logicalNameTag, m_logicalName);
	}
	for (std::map<unsigned int,std::string>::const_iterator pos =
	  m_resourceNames.begin(); pos != m_resourceNames.end(); ++pos) {
		DOMElement *resourceNode = doc->createElement(X(resourceNameTag));
		std::ostringstream os;
		os << pos->first;
		resourceNode->setAttribute(X(siteAttr), X(os.str()));
		resourceNode->appendChild(doc->createTextNode(X(pos->second)));
		node->appendChild(resourceNode);
	}
	for (std::map<unsigned int,unsigned int>::const_iterator pos =
	  m_chassises.begin(); pos != m_chassises.end(); ++pos) {
		DOMElement *chassisNode = doc->createElement(X(chassisTag));
		std::ostringstream os;
		os << pos->first;
		chassisNode->setAttribute(X(siteAttr), X(os.str()));
		std::ostringstream osv;
		osv << pos->second;
		chassisNode->appendChild(doc->createTextNode(X(osv.str())));
		node->appendChild(chassisNode);
	}
	for (std::map<unsigned int,unsigned int>::const_iterator pos =
	  m_slots.begin(); pos != m_slots.end(); ++pos) {
		DOMElement *slotNode = doc->createElement(X(slotTag));
		std::ostringstream os;
		os << pos->first;
		slotNode->setAttribute(X(siteAttr), X(os.str()));
		std::ostringstream osv;
		osv << pos->second;
		slotNode->appendChild(doc->createTextNode(X(osv.str())));
		node->appendChild(slotNode);
	}
	for (std::map<unsigned int,unsigned int>::const_iterator pos =
	  m_channels.begin(); pos != m_channels.end(); ++pos) {
		DOMElement *channelNode = doc->createElement(X(channelTag));
		std::ostringstream os;
		os << pos->first;
		channelNode->setAttribute(X(siteAttr), X(os.str()));
		std::ostringstream osv;
		osv << pos->second;
		channelNode->appendChild(doc->createTextNode(X(osv.str())));
		node->appendChild(channelNode);
	}
}

enum Tags {
	TagName = 0,
	TagType,
	TagLogicalName,
	TagResourceName,
	TagChassis,
	TagSlot,
	TagChannel
};

void Pin::unmarshal(void *rootNode)
{
	if (m_tagMap.size() == 0) {
		m_tagMap[nameTag] = TagName;
		m_tagMap[typeTag] = TagType;
		m_tagMap[logicalNameTag] = TagLogicalName;
		m_tagMap[resourceNameTag] = TagResourceName;
		m_tagMap[chassisTag] = TagChassis;
		m_tagMap[slotTag] = TagSlot;
		m_tagMap[channelTag] = TagChannel;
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
			  case TagType:
				XML::getValue(*child, m_type);
				break;
			  case TagLogicalName:
				XML::getValue(*child, m_logicalName);
				break;
			  case TagResourceName:
				if (child->getNodeType() == DOMNode::ELEMENT_NODE &&
				  child->hasChildNodes() == true && child->hasAttributes()
				  == true) {
					const XMLCh *attr = dynamic_cast<DOMElement*>(child)->
					  getAttribute(X(siteAttr));
					DOMNode *n = child->getFirstChild();
					if (attr != 0 && n->getNodeType() == DOMNode::TEXT_NODE) {
						std::istringstream is(Str(attr));
						unsigned int site;
						is >> site;
						std::string name = XML::trim(Str(n->getNodeValue()));
						addResourceName(site, name);
					}
				}
				break;
			  case TagChassis:
				if (child->getNodeType() == DOMNode::ELEMENT_NODE &&
				  child->hasChildNodes() == true && child->hasAttributes()
				  == true) {
					const XMLCh *attr = dynamic_cast<DOMElement*>(child)->
					  getAttribute(X(siteAttr));
					DOMNode *n = child->getFirstChild();
					if (attr != 0 && n->getNodeType() == DOMNode::TEXT_NODE) {
						std::istringstream is(Str(attr));
						unsigned int site;
						is >> site;
						std::istringstream isv(XML::trim(Str(n->
						  getNodeValue())));
						unsigned int chassis;
						isv >> chassis;
						addChassis(site, chassis);
					}
				}
				break;
			  case TagSlot:
				if (child->getNodeType() == DOMNode::ELEMENT_NODE &&
				  child->hasChildNodes() == true && child->hasAttributes()
				  == true) {
					const XMLCh *attr = dynamic_cast<DOMElement*>(child)->
					  getAttribute(X(siteAttr));
					DOMNode *n = child->getFirstChild();
					if (attr != 0 && n->getNodeType() == DOMNode::TEXT_NODE) {
						std::istringstream is(Str(attr));
						unsigned int site;
						is >> site;
						std::istringstream isv(XML::trim(Str(n->
						  getNodeValue())));
						unsigned int slot;
						isv >> slot;
						addSlot(site, slot);
					}
				}
				break;
			  case TagChannel:
				if (child->getNodeType() == DOMNode::ELEMENT_NODE &&
				  child->hasChildNodes() == true && child->hasAttributes()
				  == true) {
					const XMLCh *attr = dynamic_cast<DOMElement*>(child)->
					  getAttribute(X(siteAttr));
					DOMNode *n = child->getFirstChild();
					if (attr != 0 && n->getNodeType() == DOMNode::TEXT_NODE) {
						std::istringstream is(Str(attr));
						unsigned int site;
						is >> site;
						std::istringstream isv(XML::trim(Str(n->
						  getNodeValue())));
						unsigned int channel;
						isv >> channel;
						addChannel(site, channel);
					}
				}
				break;
			}
		}
	}
}
