#include <sstream>
#include "TestExecState.h"
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

void CSCTestExecState::marshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCIteOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "ITE");
		THROW_FORMAT(e);
	}
	DOMDocument *doc = parent->getOwnerDocument();;
	CSCCmdResult::marshal(parent);
	if (m_state != static_cast<unsigned int>(-1)) {
		std::ostringstream os;
		os << m_state;
		parent->setAttribute(X("State"), X(os.str().c_str()));
	}
	if (m_online == true) {
		parent->setAttribute(X("Online"), X("1"));
	}
	if (m_TSEMmode != static_cast<unsigned int>(-1)) {
		std::ostringstream os;
		os << m_TSEMmode;
		parent->setAttribute(X("TSEMmode"), X(os.str().c_str()));
	}
	if (m_seqStartAddr != static_cast<unsigned long long>(-1)) {
		std::ostringstream os;
		os << m_seqStartAddr;
		parent->setAttribute(X("StartAddr"), X(os.str().c_str()));
	}
    if (m_datalogCount != 0) {
		std::ostringstream os;
		os << m_datalogCount;
		parent->setAttribute(X("Count"), X(os.str().c_str()));
	}
	if (m_datalogSource != CSC::DMD::HRAM) {
		std::ostringstream os;
		os << static_cast<unsigned int>(m_datalogSource);
		parent->setAttribute(X("Source"), X(os.str().c_str()));
	}
	if (m_datalogQueue != true) {
		std::ostringstream os;
		os << m_datalogQueue;
		parent->setAttribute(X("Queue"), X(os.str().c_str()));
	}
	if (m_datalogCaptureTests != true) {
		std::ostringstream os;
		os << m_datalogCaptureTests;
		parent->setAttribute(X("CaptureTests"), X(os.str().c_str()));
	}
	if (m_datalogExpandedLog != false) {
		std::ostringstream os;
		os << m_datalogExpandedLog;
		parent->setAttribute(X("ExpandedLog"), X(os.str().c_str()));
	}

	if (m_realTimeMode != CSC::DMD::OFF) {
		std::ostringstream os;
		os << m_realTimeMode;
		 parent->setAttribute(X("RealTimeMode"),  X(os.str().c_str()));
	}
	for (std::vector<std::string>::const_iterator pos =
	  m_realTimeNames.begin(); pos != m_realTimeNames.end(); ++pos) {
		DOMElement *element = doc->createElement(X("RTName"));
		element->appendChild(doc->createTextNode(X(pos->c_str())));
		parent->appendChild(element);
	}
	for (std::vector<std::string>::const_iterator pos =
	  m_realTimeNumbers.begin(); pos != m_realTimeNumbers.end(); ++pos) {
		DOMElement *element = doc->createElement(X("RTNumber"));
		element->appendChild(doc->createTextNode(X(pos->c_str())));
		parent->appendChild(element);
	}

	if (m_stdfMode != CSC::DMD::OFF) {
		std::ostringstream os;
		os << m_stdfMode;
		 parent->setAttribute(X("STDFMode"),  X(os.str().c_str()));
	}
	for (std::vector<std::string>::const_iterator pos =
	  m_stdfNames.begin(); pos != m_stdfNames.end(); ++pos) {
		DOMElement *element = doc->createElement(X("STDFName"));
		element->appendChild(doc->createTextNode(X(pos->c_str())));
		parent->appendChild(element);
	}
	for (std::vector<std::string>::const_iterator pos =
	  m_stdfNumbers.begin(); pos != m_stdfNumbers.end(); ++pos) {
		DOMElement *element = doc->createElement(X("STDFNumber"));
		element->appendChild(doc->createTextNode(X(pos->c_str())));
		parent->appendChild(element);
	}

	if (m_xmlMode != CSC::DMD::OFF) {
		std::ostringstream os;
		os << m_xmlMode;
		 parent->setAttribute(X("XMLMode"),  X(os.str().c_str()));
	}
	for (std::vector<std::string>::const_iterator pos =
	  m_xmlNames.begin(); pos != m_xmlNames.end(); ++pos) {
		DOMElement *element = doc->createElement(X("XMLName"));
		element->appendChild(doc->createTextNode(X(pos->c_str())));
		parent->appendChild(element);
	}
	for (std::vector<std::string>::const_iterator pos =
	  m_xmlNumbers.begin(); pos != m_xmlNumbers.end(); ++pos) {
		DOMElement *element = doc->createElement(X("XMLNumber"));
		element->appendChild(doc->createTextNode(X(pos->c_str())));
		parent->appendChild(element);
	}

	if (m_overrideMode != CSC::DMD::OFF) {
		std::ostringstream os;
		os << m_overrideMode;
		 parent->setAttribute(X("OverrideMode"),  X(os.str().c_str()));
	}
	for (std::vector<std::string>::const_iterator pos =
	  m_overrideNames.begin(); pos != m_overrideNames.end(); ++pos) {
		DOMElement *element = doc->createElement(X("OverrideName"));
		element->appendChild(doc->createTextNode(X(pos->c_str())));
		parent->appendChild(element);
	}
	for (std::vector<unsigned int>::const_iterator pos =
	  m_overrideNumbers.begin(); pos != m_overrideNumbers.end(); ++pos) {
		std::ostringstream os;
		os << *pos;
		DOMElement *element = doc->createElement(X("OverrideNumber"));
		element->appendChild(doc->createTextNode(X(os.str().c_str())));
		parent->appendChild(element);
	}

	if (m_pauseMode != CSC::DMD::OFF) {
		std::ostringstream os;
		os << m_pauseMode;
		 parent->setAttribute(X("PauseMode"),  X(os.str().c_str()));
	}
	for (std::vector<std::string>::const_iterator pos =
	  m_pauseAPIs.begin(); pos != m_pauseAPIs.end(); ++pos) {
		DOMElement *element = doc->createElement(X("PauseAPI"));
		element->appendChild(doc->createTextNode(X(pos->c_str())));
		parent->appendChild(element);
	}
	for (std::vector<std::string>::const_iterator pos =
	  m_pauseNames.begin(); pos != m_pauseNames.end(); ++pos) {
		DOMElement *element = doc->createElement(X("PauseName"));
		element->appendChild(doc->createTextNode(X(pos->c_str())));
		parent->appendChild(element);
	}
	for (std::vector<unsigned int>::const_iterator pos =
	  m_pauseNumbers.begin(); pos != m_pauseNumbers.end(); ++pos) {
		std::ostringstream os;
		os << *pos;
		DOMElement *element = doc->createElement(X("PauseNumber"));
		element->appendChild(doc->createTextNode(X(os.str().c_str())));
		parent->appendChild(element);
	}
	for (std::vector<std::string>::const_iterator pos =
	  m_pauseObjects.begin(); pos != m_pauseObjects.end(); ++pos) {
		DOMElement *element = doc->createElement(X("PauseObject"));
		element->appendChild(doc->createTextNode(X(pos->c_str())));
		parent->appendChild(element);
	}
	for (std::vector<std::string>::const_iterator pos =
	  m_pauseNodes.begin(); pos != m_pauseNodes.end(); ++pos) {
		DOMElement *element = doc->createElement(X("PauseNode"));
		element->appendChild(doc->createTextNode(X(pos->c_str())));
		parent->appendChild(element);
	}




	if (m_profileMode != CSC::DMD::PROFILE_OFF) {
		std::ostringstream os;
		os << m_profileMode;
		 parent->setAttribute(X("ProfileMode"),  X(os.str().c_str()));
	}
	if (m_profileQueue != true) {
		std::ostringstream os;
		os << m_profileQueue;
		parent->setAttribute(X("ProfileQueue"), X(os.str().c_str()));
	}

	if (m_jobPath.empty() == false) {
		parent->setAttribute(X("JobPath"), X(m_jobPath.c_str()));
	}

	std::string name = CSCCmdNodeFactory::getInstance()->getObjName(
	  m_siteStatus.getObjType());
	DOMElement *elem = doc->createElement(X(name.c_str()));
	m_siteStatus.marshal(elem);
	parent->appendChild(elem);
	name = CSCCmdNodeFactory::getInstance()->getObjName(
	  m_disabledComparators.getObjType());
	elem = doc->createElement(X(name.c_str()));
	m_disabledComparators.marshal(elem);
	parent->appendChild(elem);
	if (m_binDefs != 0) {
		name = CSCCmdNodeFactory::getInstance()->getObjName(m_binDefs->
		  getObjType());
		elem = doc->createElement(X(name.c_str()));
		m_binDefs->marshal(elem);
		parent->appendChild(elem);
	}
	if (m_binMap != 0) {
		name = CSCCmdNodeFactory::getInstance()->getObjName(m_binMap->
		  getObjType());
		elem = doc->createElement(X(name.c_str()));
		m_binMap->marshal(elem);
		parent->appendChild(elem);
	}
}

void CSCTestExecState::unmarshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCIteOptions::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "ITE");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);
	if (parent->hasAttributes()) {
		DOMNamedNodeMap *attributes = parent->getAttributes();
		for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
			DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
			std::string name(Str(attr->getName()));
			std::string value(Str(attr->getValue()));
			if (name == "State") {
				std::istringstream is(value);
				is >> m_state;
			} else if (name == "Online") {
				m_online = true;
			} else if (name == "TSEMmode") {
				std::istringstream is(value);
				is >> m_TSEMmode;
			} else if (name == "StartAddr") {
				std::istringstream is(value);
				is >> m_seqStartAddr;
			} else if (name == "Count") {
				std::istringstream is(value);
				is >> m_datalogCount;
			} else if (name == "Source") {
				std::istringstream is(value);
				unsigned int source;
				is >> source;
				m_datalogSource =
				  static_cast<CSC::DMD::CSCCaptureSource>(source);
			} else if (name == "Queue") {
				std::istringstream is(value);
				is >> m_datalogQueue;
			} else if (name == "CaptureTests") {
				std::istringstream is(value);
				is >> m_datalogCaptureTests;
			} else if (name == "ExpandedLog") {
				std::istringstream is(value);
				is >> m_datalogExpandedLog;
		 	} else if (name == "RealTimeMode") {
				std::istringstream is(value);
				is >> m_realTimeMode;
		 	} else if (name == "STDFMode") {
				std::istringstream is(value);
				is >> m_stdfMode;
		 	} else if (name == "XMLMode") {
				std::istringstream is(value);
				is >> m_xmlMode;
		 	} else if (name == "OverrideMode") {
				std::istringstream is(value);
				is >> m_overrideMode;
		 	} else if (name == "PauseMode") {
				std::istringstream is(value);
				is >> m_pauseMode;
			} else if (name == "ProfileMode") {
				std::istringstream is(value);
				is >> m_profileMode;
			} else if (name == "ProfileQueue") {
				std::istringstream is(value);
				is >> m_profileQueue;
			} else if (name == "JobPath") {
				m_jobPath = value;
			}
		}
	}
	for (DOMNode *child = parent->getFirstChild(); child != 0; child = child->
	  getNextSibling()) {
		if (child->getNodeType() != DOMNode::ELEMENT_NODE) {
			continue;
		}
		std::string name(Str(dynamic_cast<DOMElement*>(child)->getTagName()));
		if (name == "RTName") {
			m_realTimeNames.push_back(Str(dynamic_cast<DOMCharacterData*>(
			  child->getFirstChild())->getData()));
		} else if (name == "RTNumber") {
			m_realTimeNumbers.push_back(Str(dynamic_cast<DOMCharacterData*>(
			  child->getFirstChild())->getData()));
		} else if (name == "STDFName") {
			m_stdfNames.push_back(Str(dynamic_cast<DOMCharacterData*>(
			  child->getFirstChild())->getData()));
		} else if (name == "STDFNumber") {
			m_stdfNumbers.push_back(Str(dynamic_cast<DOMCharacterData*>(
			  child->getFirstChild())->getData()));
		} else if (name == "XMLName") {
			m_xmlNames.push_back(Str(dynamic_cast<DOMCharacterData*>(
			  child->getFirstChild())->getData()));
		} else if (name == "XMLNumber") {
			m_xmlNumbers.push_back(Str(dynamic_cast<DOMCharacterData*>(
			  child->getFirstChild())->getData()));
		} else if (name == "OverrideName") {
			m_overrideNames.push_back(Str(dynamic_cast<DOMCharacterData*>(
			  child->getFirstChild())->getData()));
		} else if (name == "OverrideNumber") {
			std::istringstream is(Str(dynamic_cast<DOMCharacterData*>(
			  child->getFirstChild())->getData()));
			unsigned int number;
			is >> number;
			m_overrideNumbers.push_back(number);
		} else if (name == "PauseAPI") {
			m_pauseAPIs.push_back(Str(dynamic_cast<DOMCharacterData*>(
			  child->getFirstChild())->getData()));
		} else if (name == "PauseName") {
			m_pauseNames.push_back(Str(dynamic_cast<DOMCharacterData*>(
			  child->getFirstChild())->getData()));
		} else if (name == "PauseNumber") {
			std::istringstream is(Str(dynamic_cast<DOMCharacterData*>(
			  child->getFirstChild())->getData()));
			unsigned int number;
			is >> number;
			m_pauseNumbers.push_back(number);
		} else if (name == "PauseObject") {
			m_pauseObjects.push_back(Str(dynamic_cast<DOMCharacterData*>(
			  child->getFirstChild())->getData()));
		} else if (name == "PauseNode") {
			m_pauseNodes.push_back(Str(dynamic_cast<DOMCharacterData*>(
			  child->getFirstChild())->getData()));
		} else {
			CSCCmdResult *param = CSCCmdNodeFactory::getInstance()->getObject(
			  name.c_str());
			if (param) {
				param->unmarshal((DOMElement *)child);
				if (dynamic_cast<CSCCmdIntCollection*>(param) != 0) {
					m_siteStatus = *dynamic_cast<CSCCmdIntCollection*>(param);
					delete param;
				} else if (dynamic_cast<CSCCmdStringCollection*>(param) != 0) {
					m_disabledComparators =
					  *dynamic_cast<CSCCmdStringCollection*>(param);
					delete param;
				} else if (dynamic_cast<CSCBinDefsBlock*>(param) != 0) {
					m_binDefs = dynamic_cast<CSCBinDefsBlock*>(param);
				} else if (dynamic_cast<CSCBinMapCol*>(param) != 0) {
					m_binMap = dynamic_cast<CSCBinMapCol*>(param);
				} else {
					delete param;
				}
			}
		}
	}
}
