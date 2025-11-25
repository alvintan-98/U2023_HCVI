#include <sstream>
#include "CmdWaveformTable.h"
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CSCSTILUtils.h"

using namespace std;

void CSCCmdWaveformTable::marshal(DOMElement *elem)
{
	if ( elem == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdWaveformTable::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

	DOMDocument *doc = elem->getOwnerDocument();;
	CSCCmdResult::marshal(elem);
	
	elem->setAttribute(X("Name"), X(m_name.c_str()));
    
	if ( !m_patExecName.empty()) {
        elem->setAttribute(X("PatternExec"), X(m_patExecName.c_str()));
    }
    
    char data[256];
	unsigned int passFlag = 1;
	if (!m_passFlag) {
		passFlag = 0;
	}
    ltoStr(passFlag, data);
	elem->setAttribute(X("passFlag"), X(data));

	if (!m_message.empty()) {
        elem->setAttribute(X("message"), X(m_message.c_str()));
    }

	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (std::vector<CSCCmdTimingPerSignal*>::iterator pos =
        m_timingPerSig.begin();
	  pos != m_timingPerSig.end(); ++pos) {
		std::string name = nodeFactory->getObjName((*pos)->getObjType());
		DOMElement *subelem = doc->createElement(X(name.c_str()));
		elem->appendChild(subelem);
		(*pos)->marshal(subelem);
	}
    if ( m_periodVal ) {
        string name = nodeFactory->getObjName(m_periodVal->getObjType()); 
        DOMElement * subelem = doc->createElement(X(name.c_str()));
        elem->appendChild(subelem); 
        m_periodVal->marshal(subelem);
   }

}

void CSCCmdWaveformTable::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdWaveformTable::marshal - Null pointer");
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
				m_name = value;
			}
            else if ( strcmp(name, "PatternExec") == 0 ) {
                m_patExecName = value;
            }
            else if ( strcmp(name, "passFlag") == 0 ) {
				m_passFlag = true;
				int passFlag = atol(value);
				if (passFlag == 0) {
					m_passFlag = false;
				}
            }
            else if ( strcmp(name, "message") == 0 ) {
                m_message = value;
            }

			XMLString::release(&name);
			XMLString::release(&value);
		}
	}
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (DOMNode *child = parent->getFirstChild(); child != 0; child =
	  child->getNextSibling()) {
		if ( child->getNodeType() == DOMNode::TEXT_NODE ) {
			continue;
		}
		char *name = XMLString::transcode(((DOMElement *)child)->getTagName());
		CSCCmdResult *result = nodeFactory->getObject(name);
		result->unmarshal((DOMElement *)child);
        CSCCmdValueSiteMap *value;
        if ( (value = dynamic_cast<CSCCmdValueSiteMap*>(result)) != 0 ) {
            m_periodVal = value;
        }
        else {
		    addTimingPerSignal(static_cast<CSCCmdTimingPerSignal*>(result));
        }
		XMLString::release(&name);
	}
}


// get string in stil format
std::string CSCCmdWaveformTable::toSTILString()const
{
	ostringstream ostr;
	ostr << CSCCmdResult::m_tabSpace;
	ostr << "WaveformTable " << CSC::STIL::quoteName(m_name) << " {" << endl;

	ostr << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
	ostr << "Period " << "'" << m_periodVal->getExpr() << "'" << ";" << endl;

	ostr << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
	ostr << "Waveforms " << "{"  << endl;

	std::vector<CSCCmdTimingPerSignal  *>::const_iterator pos;
	for ( pos = m_timingPerSig.begin(); pos != m_timingPerSig.end(); ++pos ) {
		ostr << (*pos)->toSTILString();
		if (pos + 1 != m_timingPerSig.end()) {
			ostr << endl;
		}
	}
	
	ostr << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace <<  "}" << endl;
	ostr << CSCCmdResult::m_tabSpace <<  "}" << endl;

 	std::string stilStr = ostr.str();
	return stilStr;
}

