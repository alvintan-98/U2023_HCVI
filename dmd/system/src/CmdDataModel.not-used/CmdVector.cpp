#include <sstream>
#include "CscDmdApi.h"
#include "CmdVector.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CSCSTILUtils.h"

void CSCCmdVector::marshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdVector::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

	CSCCmdResult::marshal(parent);
	char data[256];
	if (m_siteNumber > 0) {
		lltoStr(m_siteNumber, data);
		parent->setAttribute(X("Site"), X(data));
	}
	if (m_number != std::numeric_limits<unsigned long long>::max()) {
		lltoStr(m_number, data);
		parent->setAttribute(X("Num"), X(data));
	}
	if (m_address != std::numeric_limits<unsigned long long>::max()) {
		lltoStr(m_address, data);
		parent->setAttribute(X("Addr"), X(data));
	}
	if (m_repeatCount != std::numeric_limits<unsigned int>::max()) {
		lltoStr(m_repeatCount, data);
		parent->setAttribute(X("RptCnt"), X(data));
	}
	if (m_wftName.empty() == false) {
		parent->setAttribute(X("Wft"), X(m_wftName.c_str()));
	}
	if (m_seqInstructions > 0) {
		ltoStr(m_seqInstructions, data);
		parent->setAttribute(X("Seq"), X(data));
	}
	if (m_fset != std::numeric_limits<unsigned int>::max()) {
		lltoStr(m_fset, data);
		parent->setAttribute(X("FSet"), X(data));
	}
	if (m_tset != std::numeric_limits<unsigned int>::max()) {
		lltoStr(m_tset, data);
		parent->setAttribute(X("TSet"), X(data));
	}
	if (m_loopCount > 0) {
		ltoStr(m_loopCount, data);
		parent->setAttribute(X("LCount"), X(data));
	}
	if (m_loopNesting > 0) {
		ltoStr(m_loopNesting, data);
		parent->setAttribute(X("LNest"), X(data));
	}
	if (m_loopEndAddress != std::numeric_limits<unsigned long long>::max()) {
		ltoStr(m_loopEndAddress, data);
		parent->setAttribute(X("LEndAddr"), X(data));
	}
	if (m_gotoLabel.empty() == false) {
		parent->setAttribute(X("GLabel"), X(m_gotoLabel.c_str()));
	}
	if (m_vectorData.empty() == false) {
		parent->setAttribute(X("VData"), X(m_vectorData.c_str()));
	}
	if (m_apgPatternName.empty() == false) {
		parent->setAttribute(X("ApgPat"), X(m_apgPatternName.c_str()));
	}
	if (m_apgConditionData.empty() == false) {
		parent->setAttribute(X("ApgCData"), X(m_apgConditionData.c_str()));
	}
	if (m_apgStartCode.empty() == false) {
		parent->setAttribute(X("ApgSCode"), X(m_apgStartCode.c_str()));
	}
	if (m_apgCodeSize > 0) {
		lltoStr(m_apgCodeSize, data);
		parent->setAttribute(X("ApgCodeSize"), X(data));
	}
	if (m_flags.any() == true) {
		std::string flags(m_flags.
		  to_string<char,std::char_traits<char>,std::allocator<char> >());
		parent->setAttribute(X("Flags"), X(flags.c_str()));
	}
	DOMDocument *doc = parent->getOwnerDocument();;
	for (std::vector<std::string>::const_iterator pos = m_labels.begin();
	  pos != m_labels.end(); ++pos) {
		DOMElement *elem = doc->createElement(X("L"));
		parent->appendChild(elem);
		elem->appendChild(doc->createTextNode(X(pos->c_str())));
	}
	for (std::vector<unsigned long long>::const_iterator pos = m_cycles.begin();
	  pos != m_cycles.end(); ++pos) {
		DOMElement *elem = doc->createElement(X("C"));
		parent->appendChild(elem);
		lltoStr(*pos, data);
		elem->appendChild(doc->createTextNode(X(data)));
	}
	for (std::map<std::string,std::string>::const_iterator pos =
	  m_scanData.begin(); pos != m_scanData.end(); ++pos) {
		DOMElement *elem = doc->createElement(X("Scan"));
		parent->appendChild(elem);
		elem->setAttribute(X("Sig"), X(pos->first.c_str()));
		elem->appendChild(doc->createTextNode(X(pos->second.c_str())));
	}
	for (std::vector<std::string>::const_iterator pos = m_signalNames.begin();
	  pos != m_signalNames.end(); ++pos) {
		DOMElement *elem = doc->createElement(X("N"));
		parent->appendChild(elem);
		elem->appendChild(doc->createTextNode(X(pos->c_str())));
	}
	for (std::vector<std::string>::const_iterator pos = m_apgWftNames.begin();
	  pos != m_apgWftNames.end(); ++pos) {
		DOMElement *elem = doc->createElement(X("ApgWFT"));
		parent->appendChild(elem);
		elem->appendChild(doc->createTextNode(X(pos->c_str())));
	}
}

void CSCCmdVector::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdVector::marshal - Null pointer");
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
			if (strcmp(name, "Site") == 0) {
				m_siteNumber = atoi(value);
			} else if (strcmp(name, "Num") == 0) {
				std::istringstream is(value);
				is >> m_number;
			} else if (strcmp(name, "Addr") == 0) {
				std::istringstream is(value);
				is >> m_address;
			} else if (strcmp(name, "RptCnt") == 0) {
				std::istringstream is(value);
				is >> m_repeatCount;
			} else if (strcmp(name, "Wft") == 0) {
				m_wftName = value;
			} else if (strcmp(name, "FSet") == 0) {
				std::istringstream is(value);
				is >> m_fset;
			} else if (strcmp(name, "TSet") == 0) {
				std::istringstream is(value);
				is >> m_tset;
			} else if (strcmp(name, "Seq") == 0) {
				m_seqInstructions = atol(value);
			} else if (strcmp(name, "LCount") == 0) {
				m_loopCount = atol(value);
			} else if (strcmp(name, "LNest") == 0) {
				m_loopNesting = atol(value);
			} else if (strcmp(name, "LEndAddr") == 0) {
				std::istringstream is(value);
				is >> m_loopEndAddress;
			} else if (strcmp(name, "GLabel") == 0) {
				m_gotoLabel = value;
			} else if (strcmp(name, "VData") == 0) {
				m_vectorData = value;
			} else if (strcmp(name, "ApgPat") == 0) {
				m_apgPatternName = value;
			} else if (strcmp(name, "ApgCData") == 0) {
				m_apgConditionData = value;
			} else if (strcmp(name, "ApgSCode") == 0) {
				m_apgStartCode = value;
			} else if (strcmp(name, "ApgCodeSize") == 0) {
				std::istringstream is(value);
				is >> m_apgCodeSize;
			} else if (strcmp(name, "Flags") == 0) {
				std::string f(value);
				std::bitset<NumFlags>flags(f);
				m_flags = flags;
			}
			XMLString::release(&name);
			XMLString::release(&value);
		}
	}
	for (DOMNode *child = parent->getFirstChild(); child != 0; child =
	  child->getNextSibling()) {
		DOMNode *snode = child->getFirstChild();
		char *tag = XMLString::transcode(((DOMElement *)child)->getTagName());
		char *value = XMLString::transcode(((DOMCharacterData *)snode)->
		  getData());
		if (strcmp(tag, "L") == 0) {
			m_labels.push_back(value);
		} else if (strcmp(tag, "C") == 0) {
			std::istringstream is(value);
			unsigned long long cycle;
			is >> cycle;
			m_cycles.push_back(cycle);
		} else if (strcmp(tag, "Scan") == 0) {
			DOMNamedNodeMap *pAttributes = child->getAttributes();
			DOMAttr *pAttributeNode = (DOMAttr*)pAttributes->item(0);
			char *attrValue = XMLString::transcode(pAttributeNode->getValue());
			addScanData(attrValue, value);
			XMLString::release(&attrValue);
		}else if (strcmp(tag, "N") == 0) {
			m_signalNames.push_back(value);
		} else if (strcmp(tag, "ApgWFT") == 0) {
			m_apgWftNames.push_back(value);
		}
		XMLString::release(&tag);
		XMLString::release(&value);
	}
}

std::string CSCCmdVector::toSTILString()const
{	
	std::ostringstream ostr;
	ostr << *this;
	return ostr.str();
}

std::ostream& operator<<(std::ostream& stream, const CSCCmdVector& object)
{
	if (!object.getWftName().empty()&& object.getWftName() !=
	  object.getLastWftName()) {
		stream << CSCCmdResult::m_tabSpace << "W "
		  << CSC::STIL::quoteName(object.getWftName()) << ";" << std::endl;
	}

	const std::vector<std::string>&labels = object.getLabels();
	if (labels.empty() == false) {
		for (std::vector<std::string>::const_iterator pos = labels.begin();
		  pos != labels.end(); ++pos) {
			stream << CSC::STIL::quoteName(*pos) << ":" << std::endl;
		}
	}

	std::string loopIndent;
	for (unsigned int i = 0; i < object.getLoopNesting(); ++i) {
		loopIndent += CSCCmdResult::m_tabSpace;
	}

	//
	// If UserDSMSource, just output keyword and count and return
	//
	if (object.isDSM() == true) {
		stream << (loopIndent + CSCCmdResult::m_tabSpace) << "UserDSMSource "
		  << object.getLoopCount() << ";" << std::endl;
		return stream;
	}

	if (object.isLoopStart() == true) {
        if (object.isMatch()) {
            stream << loopIndent << "MatchLoop " << object.getLoopCount() << " {" << std::endl;
        }
        else
        {
            stream << loopIndent << "Loop " << object.getLoopCount() << " {" << std::endl;
        }
		
	} else if (object.isUserCollectCGSF() == true) {
		loopIndent += CSCCmdResult::m_tabSpace;
		stream << loopIndent << "UserCollectCGSF" << " {" << std::endl;
	} else if (object.isUserCondGotoStart() == true) {
		loopIndent += CSCCmdResult::m_tabSpace;
		stream << loopIndent << "UserCondGoto "
		  << CSC::STIL::quoteName(object.getGotoLabel()) << " { CGSF;" << std::endl;
	} else if (object.isUserCondGotoEnd() == true) {
		loopIndent += CSCCmdResult::m_tabSpace;
	} else if (object.getApgPatternName().empty() == false) {
		loopIndent += CSCCmdResult::m_tabSpace;
		stream << loopIndent;
		if (object.getApgStartCode().empty() == false) {
			stream << "UserAPGStart ";
		} else {
			stream << "APGLaunch ";
		}
		stream << CSC::STIL::quoteName(object.getApgPatternName()) << " {"
		  << std::endl;
	} 

	std::string vectorIndent(loopIndent);
	vectorIndent += CSCCmdResult::m_tabSpace;
	if (object.isScan() == true) {
		stream << vectorIndent << "C { ";
	} else {
		stream << vectorIndent << "V { ";
	}
	const std::map<std::string,std::string>&signalVectorData =
	  object.getSignalVectorData();
	for (std::map<std::string,std::string>::const_iterator mapPos =
	  signalVectorData.begin(); mapPos != signalVectorData.end(); ++mapPos) {
		if (mapPos != signalVectorData.begin()) {
			stream << " ";
		}
		stream << CSC::STIL::quoteName(mapPos->first) << " = " << mapPos->second
			<< ";";
	}
	stream << " }";
	stream << std::endl;
	
	if (object.isScan() == true) {
		std::string scanIndent = loopIndent + CSCCmdResult::m_tabSpace;
		stream << scanIndent << "Shift { V {" << std::endl;
		const std::map<std::string,std::string>&scanData = object.getScanData();
		std::map<std::string,std::string>::const_iterator pos;
		for (pos = scanData.begin(); pos != scanData.end(); ++pos) {
			stream << scanIndent  << CSCCmdResult::m_tabSpace;
			stream << CSC::STIL::quoteName(pos->first) << " = " << pos->second
			  << ";" << std::endl;
		}
		stream << scanIndent << "} }" << std::endl;
	} else if (!object.getApgPatternName().empty()) {
		std::string apgIndent = loopIndent + CSCCmdResult::m_tabSpace;
		stream << apgIndent << "WaveformTables {" << std::endl;
		const std::vector<std::string>&wftNames = object.getApgWftNames();
		for (std::vector<std::string>::const_iterator pos = wftNames.begin();
		  pos != wftNames.end(); ++pos) {
			stream << apgIndent  << CSCCmdResult::m_tabSpace;
			stream << CSC::STIL::quoteName(*pos) << ";" << std::endl;
		}
		stream << apgIndent  << "}" << std::endl;
		stream << apgIndent  << "C { " ;

		const std::map<std::string,std::string>& signalApgData = object.getSignalApgData();
		std::map<std::string,std::string>::const_iterator mapPos;
		for (mapPos = signalApgData.begin(); mapPos != signalApgData.end(); ++mapPos) {
			stream << CSC::STIL::quoteName(mapPos->first) << " = " << mapPos->second
				<< "; ";
		}
		stream << "}" << std::endl;

		if (object.getApgStartCode().empty() == false) {
			stream << apgIndent << "Code {" << std::endl;
			stream << object.getApgStartCode();
			stream << apgIndent  << "}" << std::endl;
		}

		stream << loopIndent << "}" << std::endl;
	}
	if (object.isLoopEnd() == true || object.isUserCollectCGSF() == true
	  || object.isUserCondGotoEnd() == true) {
        if (object.isMatch()) {
            stream << vectorIndent << "BreakPoint;" << std::endl;
        }
		stream << loopIndent << "}" << std::endl;
	}
	if (object.getSeqInstructions() & CSC::DMD::SEQ_HALT) {
		stream << CSCCmdResult::m_tabSpace << "Stop;" << std::endl;
	}
	if (object.isGoto() == true) {
		stream << CSCCmdResult::m_tabSpace << "Goto "
		  << CSC::STIL::quoteName(object.getGotoLabel()) << ";" << std::endl;
	}
	return stream;
}


