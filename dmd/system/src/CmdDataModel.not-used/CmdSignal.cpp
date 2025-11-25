#include <sstream>
#include "CmdSignal.h"
#include "CSCGenericException.h"
#include "CSCSTILUtils.h"
#include "serialization.h"
#include <cstring>
#include <iostream>                          //    stream classes
// CR 158301 version compatibility
#include "CSCRtomVersion.h"
#include <string>
#include "CSCRtomResources.h"

using namespace CSC::DMD;
using namespace std;

void CSCCmdSignal::marshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdSignal::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	DOMDocument *doc = parent->getOwnerDocument();;
	CSCCmdResult::marshal(parent);
	if (m_name.empty() == false) {
		parent->setAttribute(X("Name"), X(m_name.c_str()));
	}
	parent->setAttribute(X("IsElem"), X(m_isElemental == true ? "1" : "0"));
	if (m_type != SIGTYPE_IN) {
		std::ostringstream os;
		os << static_cast<unsigned int>(m_type);
		parent->setAttribute(X("Type"), X(os.str().c_str()));
	}
	if (m_scanUse != SCANUSE_NONE) {
		std::ostringstream os;
		os << static_cast<unsigned int>(m_scanUse);
		parent->setAttribute(X("ScanUse"), X(os.str().c_str()));
	}
	if (m_ID != std::numeric_limits<unsigned int>::max()) {
		std::ostringstream os;
		os << m_ID;
		parent->setAttribute(X("ID"), X(os.str().c_str()));
	}
	if ( !m_instrument.empty()) {
		parent->setAttribute(X("Instrument"), X(m_instrument.c_str()));
	}
	std::ostringstream mAPGSigTypeStr, aAPGSigTypeStr, mAPGResStr, aAPGResStr;
	mAPGSigTypeStr <<static_cast<unsigned int>(m_mAPGSigType);
	aAPGSigTypeStr <<static_cast<unsigned int>(m_aAPGSigType);
	mAPGResStr <<static_cast<unsigned int>(m_mAPGRes);
	aAPGResStr <<static_cast<unsigned int>(m_aAPGRes);
	parent->setAttribute(X("MainAPGSignalType"),
	  X(mAPGSigTypeStr.str().c_str()));
	parent->setAttribute(X("AltAPGSignalType"),
	   X(aAPGSigTypeStr.str().c_str()));
	parent->setAttribute(X("MainAPGRes"), X(mAPGResStr.str().c_str()));
	parent->setAttribute(X("AltAPGRes"), X(aAPGResStr.str().c_str()));
	if (m_resourceNames.size() > 0) {
		DOMElement *node = doc->createElement(X("ResourceNames"));
		for (std::map<unsigned int,std::string>::const_iterator pos =
		  m_resourceNames.begin(); pos != m_resourceNames.end(); ++pos) {
			std::ostringstream os;
			os << "S" << pos->first;
			node->setAttribute(X(os.str().c_str()), X(pos->second.c_str()));
		}
		parent->appendChild(node);
	}
	if (m_chassises.size() > 0) {
		DOMElement *node = doc->createElement(X("Chassises"));
		for (std::map<unsigned int,unsigned int>::const_iterator pos =
		  m_chassises.begin(); pos != m_chassises.end(); ++pos) {
			std::ostringstream os;
			os << "S" << pos->first;
			std::ostringstream os1;
			os1 << pos->second;
			node->setAttribute(X(os.str().c_str()), X(os1.str().c_str()));
		}
		parent->appendChild(node);
	}
	if (m_slots.size() > 0) {
		DOMElement *node = doc->createElement(X("Slots"));
		for (std::map<unsigned int,unsigned int>::const_iterator pos =
		  m_slots.begin(); pos != m_slots.end(); ++pos) {
			std::ostringstream os;
			os << "S" << pos->first;
			std::ostringstream os1;
			os1 << pos->second;
			node->setAttribute(X(os.str().c_str()), X(os1.str().c_str()));
		}
		parent->appendChild(node);
	}
	if (m_channels.size() > 0) {
		DOMElement *node = doc->createElement(X("Channels"));
		for (std::map<unsigned int,unsigned int>::const_iterator pos =
		  m_channels.begin(); pos != m_channels.end(); ++pos) {
			std::ostringstream os;
			os << "S" << pos->first;
			std::ostringstream os1;
			os1 << pos->second;
			node->setAttribute(X(os.str().c_str()), X(os1.str().c_str()));
		}
		parent->appendChild(node);
	}
	for (std::vector<std::string>::const_iterator pos = m_memberNames.begin();
	  pos != m_memberNames.end(); ++pos) {
		DOMElement *elem = doc->createElement(X("Member"));
		parent->appendChild(elem);
		DOMText *value = doc->createTextNode(X(pos->c_str()));
		elem->appendChild(value);
	}
	for (std::vector<std::string>::const_iterator pos =
	  m_elemMemberNames.begin(); pos != m_elemMemberNames.end(); ++pos) {
		DOMElement *elem = doc->createElement(X("ElemMember"));
		parent->appendChild(elem);
		DOMText *value = doc->createTextNode(X(pos->c_str()));
		elem->appendChild(value);
	}
	for (std::vector<std::string>::const_iterator pos = m_groupNames.begin();
	  pos != m_groupNames.end(); ++pos) {
		DOMElement *elem = doc->createElement(X("Group"));
		parent->appendChild(elem);
		DOMText *value = doc->createTextNode(X(pos->c_str()));
		elem->appendChild(value);
	}
}

void CSCCmdSignal::unmarshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdSignal::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);
	if (parent->hasAttributes()) {
		DOMNamedNodeMap *attributes = parent->getAttributes();
		for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
			DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
			std::string name(Str(attr->getName()));
			std::string value(Str(attr->getValue()));
			if (name == "Name") {
				m_name = value;
			} else if (name == "IsElem") {
				m_isElemental = atoi(value.c_str()) == 0 ? false : true;
			} else if (name == "Type") {
				m_type = static_cast<CSCSignalType>(atoi(value.c_str()));
			} else if (name == "ScanUse") {
				m_scanUse = static_cast<CSCSignalScanType>(atoi(value.c_str()));
			} else if (name == "ID") {
				std::istringstream is(value);
				is >> m_ID;
			} else if (name == "Instrument") {
				m_instrument = value;
			// The rest for backwards compatibility
			} else if (name == "Module") {
				std::istringstream is(value);
				unsigned int chassis;
				is >> chassis;
				m_chassises[0] = chassis;
			} else if (name == "Slot") {
				std::istringstream is(value);
				unsigned int slot;
				is >> slot;
				m_slots[0] = slot;
			} else if (name == "Channel") {
				std::istringstream is(value);
				unsigned int channel;
				is >> channel;
				m_channels[0] = channel;
			} else if ( name == "MainAPGSignalType") {
				m_mAPGSigType =
				  static_cast<CSCAPGSignalType>(atoi(value.c_str()));
			} else if ( name == "AltAPGSignalType") {
				m_aAPGSigType =
				  static_cast<CSCAPGSignalType>(atoi(value.c_str()));
			} else if ( name == "MainAPGRes") {
				m_mAPGRes = static_cast<CSCAPGResourceID>(atoi(value.c_str()));
			} else if ( name == "AltAPGRes") {
				m_aAPGRes = static_cast<CSCAPGResourceID>(atoi(value.c_str()));
			}
		}
	}
	for (DOMNode *childNode = parent->getFirstChild(); childNode != 0;
	  childNode = childNode->getNextSibling()) {
		std::string tag(Str(childNode->getNodeName()));
		if (tag == "ResourceNames") {
			DOMNamedNodeMap *attributes = childNode->getAttributes();
			for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
				DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
				std::string name(Str(attr->getName()));
				name.erase(0, 1);
				std::istringstream is(name);
				unsigned int site;
				is >> site;
				setResourceName(site, Str(attr->getValue()));
			}
		} else if (tag == "Chassises") {
			DOMNamedNodeMap *attributes = childNode->getAttributes();
			for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
				DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
				std::string name(Str(attr->getName()));
				name.erase(0, 1);
				std::istringstream is(name);
				unsigned int site;
				is >> site;
				std::istringstream is1(Str(attr->getValue()));
				unsigned int chassis;
				is1 >> chassis;
				setChassis(site, chassis);
			}
		} else if (tag == "Slots") {
			DOMNamedNodeMap *attributes = childNode->getAttributes();
			for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
				DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
				std::string name(Str(attr->getName()));
				name.erase(0, 1);
				std::istringstream is(name);
				unsigned int site;
				is >> site;
				std::istringstream is1(Str(attr->getValue()));
				unsigned int slot;
				is1 >> slot;
				setSlot(site, slot);
			}
		} else if (tag == "Channels") {
			DOMNamedNodeMap *attributes = childNode->getAttributes();
			for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
				DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
				std::string name(Str(attr->getName()));
				name.erase(0, 1);
				std::istringstream is(name);
				unsigned int site;
				is >> site;
				std::istringstream is1(Str(attr->getValue()));
				unsigned int channel;
				is1 >> channel;
				setChannel(site, channel);
			}
		} else if (tag == "Member") {
			DOMNode *snode = childNode->getFirstChild();
			char *name = XMLString::transcode(((DOMCharacterData *)snode)->
			  getData());
			m_memberNames.push_back(name);
			XMLString::release(&name);
		} else if (tag == "ElemMember") {
			DOMNode *snode = childNode->getFirstChild();
			char *name = XMLString::transcode(((DOMCharacterData *)snode)->
			  getData());
			m_elemMemberNames.push_back(name);
			XMLString::release(&name);
		} else {
			DOMNode *snode = childNode->getFirstChild();
			char *name = XMLString::transcode(((DOMCharacterData *)snode)->
			  getData());
			m_groupNames.push_back(name);
			XMLString::release(&name);
		}
	}
}

void CSCCmdSignal::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        writeStream(stream, m_name);
        writeStream(stream, m_isElemental);
        writeStream(stream, (csc::UINT32)m_type);
        writeStream(stream, m_ID);
        writeStream(stream, m_instrument);
        writeStream(stream, (csc::UINT32)m_mAPGSigType);
        writeStream(stream, (csc::UINT32)m_aAPGSigType);
        writeStream(stream, (csc::UINT32)m_mAPGRes);
        writeStream(stream, (csc::UINT32)m_aAPGRes);
        writeStream(stream, (csc::UINT32)m_scanUse);
        mapIO<unsigned int, unsigned int>::writeValueToValue(stream, m_chassises);
        mapIO<unsigned int, unsigned int>::writeValueToValue(stream, m_slots);
        mapIO<unsigned int, unsigned int>::writeValueToValue(stream, m_channels);
        vectorIO<string>::writeValue(stream, m_memberNames);
        vectorIO<string>::writeValue(stream, m_elemMemberNames);
        vectorIO<string>::writeValue(stream, m_groupNames);
    }
    else
    {
        //clear();
        csc::UINT32 uiValue;
        readStream(stream, m_name);
        readStream(stream, m_isElemental);
        readStream(stream, uiValue);
        m_type = (CSCSignalType)uiValue;
        readStream(stream, m_ID);
        readStream(stream, m_instrument);
        readStream(stream, uiValue);
        m_mAPGSigType = (CSCAPGSignalType)uiValue;
        readStream(stream, uiValue);
        m_aAPGSigType = (CSCAPGSignalType)uiValue;
        readStream(stream, uiValue);
        m_mAPGRes = (CSCAPGResourceID)uiValue;
        readStream(stream, uiValue);
        m_aAPGRes = (CSCAPGResourceID)uiValue;
				if (CSCRtomVersion::getInterface()->getFileVersion() > CSC::DMD::RTOMFORMAT_VER24) {
          readStream(stream, uiValue);
          m_scanUse = (CSCSignalScanType)uiValue;
			}
        mapIO<unsigned int, unsigned int>::readValueToValue(stream, m_chassises);
        mapIO<unsigned int, unsigned int>::readValueToValue(stream, m_slots);
        mapIO<unsigned int, unsigned int>::readValueToValue(stream, m_channels);
        vectorIO<string>::readValue(stream, m_memberNames);
        vectorIO<string>::readValue(stream, m_elemMemberNames);
        vectorIO<string>::readValue(stream, m_groupNames);
    }
}


void CSCCmdSignal::copyData(const CSCCmdSignal &source)
{
	m_name = source.m_name;
	m_isElemental = source.m_isElemental;
	m_type = source.m_type;
	m_scanUse = source.m_scanUse;
	m_ID = source.m_ID;
	m_resourceNames = source.m_resourceNames;
	m_chassises = source.m_chassises;
	m_slots = source.m_slots;
	m_channels = source.m_channels;
	m_instrument = source.m_instrument;
	m_memberNames = source.m_memberNames;
	m_groupNames = source.m_groupNames;
	m_elemMemberNames = source.m_elemMemberNames;
}

std::string CSCCmdSignal::toSTILString()const
{
	ostringstream ostr;	
	ostr << CSCCmdResult::m_tabSpace;

	if (m_isElemental) {
		string typeName;
		SIG_TYPE_NAME(m_type,typeName);
		ostr << CSC::STIL::quoteName(m_name) << " " << typeName;
		if (m_scanUse == SCANUSE_IN) {
        	ostr << " { ScanIn; }";
		} else if (m_scanUse == SCANUSE_OUT) {
        	ostr << " { ScanOut; }";
		} else {
        	ostr << ";";
		}
	}
	else {
		std::string::size_type numOutput = CSCCmdResult::m_tabSpace.size();
		std::string name(CSC::STIL::quoteName(m_name));
		ostr << name;
		numOutput += name.size();
		ostr << " = '";
		numOutput += 4;
		for (std::vector<std::string>::const_iterator pos =
		  m_memberNames.begin();pos != m_memberNames.end(); ++pos) {
			std::string sigName(CSC::STIL::quoteName(*pos));
			if (numOutput + sigName.size() + 3 > 78) {
				ostr << std::endl << CSCCmdResult::m_tabSpace << "  ";
				numOutput = CSCCmdResult::m_tabSpace.size() + 2;
			}
			if (pos == m_memberNames.begin()) {
				ostr << sigName;
				numOutput += sigName.size();
			} else {
				ostr << " + " << sigName;
				numOutput += sigName.size() + 3;
			}
		}
		ostr << "';";
	}

 	std::string stilStr = ostr.str();
	return stilStr;
}
