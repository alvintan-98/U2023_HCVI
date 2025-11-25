#include <sstream>
#include "CmdScanChain.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CSCSTILUtils.h"

void CSCCmdScanChain::marshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdScanChain::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	CSCCmdResult::marshal(parent);
	parent->setAttribute(X("Name"), X(m_name.c_str()));
	char data[256];
	if (m_length > 0) {
		ltoStr(m_length, data);
		parent->setAttribute(X("Length"), X(data));
	}
	if (m_outLength > 0) {
		ltoStr(m_outLength, data);
		parent->setAttribute(X("OutLength"), X(data));
	}
	if (m_in.empty() == false) {
		parent->setAttribute(X("In"), X(m_in.c_str()));
	}
	if (m_out.empty() == false) {
		parent->setAttribute(X("Out"), X(m_out.c_str()));
	}
	if (m_masterClock.empty() == false) {
		parent->setAttribute(X("Master"), X(m_masterClock.c_str()));
	}
	if (m_slaveClock.empty() == false) {
		parent->setAttribute(X("Slave"), X(m_slaveClock.c_str()));
	}
	if (m_inversion != static_cast<unsigned int>(-1)) {
		ltoStr(m_inversion, data);
		parent->setAttribute(X("Inversion"), X(data));
	}
	DOMDocument *doc = parent->getOwnerDocument();;
	for (std::vector<std::string>::const_iterator pos = m_cells.begin();
	  pos != m_cells.end(); ++pos) {
		DOMElement *elem = doc->createElement(X("Cell"));
		elem->appendChild(doc->createTextNode(X(pos->c_str())));
		parent->appendChild(elem);
	}
}

void CSCCmdScanChain::unmarshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdScanChain::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);
	if (parent->hasAttributes()) {
		DOMNamedNodeMap *pAttributes = parent->getAttributes();
		int nSize = pAttributes->getLength();
		for(int i = 0; i < nSize; ++i) {
			DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
			char *name = XMLString::transcode(pAttributeNode->getName());
			char *value = XMLString::transcode(pAttributeNode->getValue());
			if (strcmp(name, "Name") == 0) {
				m_name  = value;
			} else if (strcmp(name, "Length") == 0) {
				m_length = atol(value);
			} else if (strcmp(name, "OutLength") == 0) {
				m_outLength = atol(value);
			} else if (strcmp(name, "In") == 0) {
				m_in = value;
			} else if (strcmp(name, "Out") == 0) {
				m_out = value;
			} else if (strcmp(name, "Master") == 0) {
				m_masterClock = value;
			} else if (strcmp(name, "Slave") == 0) {
				m_slaveClock = value;
			} else if (strcmp(name, "Inversion") == 0) {
				m_inversion = atol(value);
			}
			XMLString::release(&name);
			XMLString::release(&value);
		}
	} 
	for (DOMNode *child = parent->getFirstChild(); child != 0; child =
	  child->getNextSibling()) {
		if (child->getNodeType() == DOMNode::TEXT_NODE) {
			continue;
		}
		char *name = XMLString::transcode(dynamic_cast<DOMElement*>(child)->
		  getTagName());
		if (strcmp(name, "Cell") == 0) {
			char *value = XMLString::transcode(
			  dynamic_cast<DOMCharacterData*>(child->getFirstChild())->
			  getData());
			addCell(value);
			XMLString::release(&value);
		}
		XMLString::release(&name);
	}
}

std::string CSCCmdScanChain::toSTILString()const
{
	std::ostringstream ostr;
	ostr << *this;
 	std::string stilStr = ostr.str();
	return stilStr;
}

std::ostream& operator<<(std::ostream& stream, const CSCCmdScanChain&
  object)
{
	stream << CSCCmdResult::m_tabSpace << "ScanChain "
	  << CSC::STIL::quoteName(object.getName()) << " {" << std::endl;
	stream << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace
	  << "ScanLength " << object.getLength() << ';' << std::endl;
	if (object.getOutLength() > 0) {
		stream << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace
		  << "ScanOutLength " << object.getOutLength() << ';' << std::endl;
	}
	if (object.getIn().empty() == false) {
		stream << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace
		  << "ScanIn " << CSC::STIL::quoteName(object.getIn()) << ';'
		  << std::endl;
	}
	if (object.getOut().empty() == false) {
		stream << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace
		  << "ScanOut " << CSC::STIL::quoteName(object.getOut()) << ';'
		  << std::endl;
	}
	if (object.getMasterClock().empty() == false) {
		stream << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace
		  << "ScanMasterClock "
		  << CSC::STIL::quoteName(object.getMasterClock()) << ';' << std::endl;
	}
	if (object.getInversion() != static_cast<unsigned int>(-1)) {
		stream << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace
		  << "ScanInversion " << object.getInversion() << ';' << std::endl;
	}
	const std::vector<std::string>&cells = object.getCells();
	unsigned int numOutput = 0;
	for (std::vector<std::string>::const_iterator pos = cells.begin();
	  pos != cells.end(); ++pos) {
		if (pos == cells.begin()) {
			numOutput = CSCCmdResult::m_tabSpace.size() +
			  CSCCmdResult::m_tabSpace.size() + 9;
			stream << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace
			  << "ScanCells";
		}
		std::string cellName(CSC::STIL::quoteName(*pos));
		if (numOutput + cellName.size() + 1 > 78) {
			stream << std::endl;
			stream << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace
			  << "  " << cellName;
			numOutput = CSCCmdResult::m_tabSpace.size() +
			  CSCCmdResult::m_tabSpace.size() + 2 + cellName.size();
		} else {
			stream << " " << cellName;
			numOutput += cellName.size() + 1;
		}
		if (pos + 1 == cells.end()) {
			stream << ';' << std::endl;
		}
	}
	stream << CSCCmdResult::m_tabSpace << "}" << std::endl;
	return stream;
}
