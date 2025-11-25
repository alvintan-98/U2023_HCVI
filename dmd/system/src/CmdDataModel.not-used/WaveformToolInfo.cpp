#include "WaveformToolInfo.h"
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

void CSCCmdWaveformToolInfo::marshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdWaveformToolInfo::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

	DOMDocument *doc = parent->getOwnerDocument();;
	CSCCmdResult::marshal(parent);
    if ( !m_signalName.empty() ) {
	    parent->setAttribute(X("SigName"), X(m_signalName.c_str()));
    }
    if ( !m_timingName.empty() ) {
        parent->setAttribute(X("Timing"), X(m_timingName.c_str()));
    }
    if ( !m_wftName.empty()) {
        parent->setAttribute(X("WFT"), X(m_wftName.c_str()));
    }
    char data[256];
   
    if ( m_period != 0 ) {
        ftoStr(m_period, data);
        parent->setAttribute(X("Period"), X(data));
    }
    if ( m_addr != -1) {
        lltoStr(m_addr, data);
        parent->setAttribute(X("VecAddr"), X(data));
    }
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    if ( m_waveform ) {
		std::string name = nodeFactory->getObjName(m_waveform->getObjType());
		DOMElement *subelem = doc->createElement(X(name.c_str()));
		parent->appendChild(subelem);
		m_waveform->marshal(subelem);
	}
    if ( m_dclevel ) {
        std::string name = nodeFactory->getObjName(m_dclevel->getObjType());
        DOMElement *subelem = doc->createElement(X(name.c_str()));
        parent->appendChild(subelem);
        m_dclevel->marshal(subelem);
    }
    if ( m_pinpmu) {
        std::string name = nodeFactory->getObjName(m_pinpmu->getObjType());
        DOMElement *subelem = doc->createElement(X(name.c_str()));
        parent->appendChild(subelem);
        m_pinpmu->marshal(subelem);
    }

}

void CSCCmdWaveformToolInfo::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdWaveformToolInfo::marshal - Null pointer");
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
			if (strcmp(name, "SigName") == 0) {
				m_signalName = value;
			} else if (strcmp(name, "Timing") == 0) {
				m_timingName = value;
			}
            else if ( strcmp(name, "WFT") == 0 ) {
                m_wftName = value;
            }
            else if ( strcmp(name, "Period") == 0) {
                m_period = strtod(value, 0);
            }
            else if ( strcmp(name, "VecAddr") == 0) {
                m_addr = strtoul(value, 0, 0);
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
        if ( dynamic_cast<CSCCmdWaveform *>(result) ) {
            m_waveform = static_cast<CSCCmdWaveform *>(result);
        }
        else if ( dynamic_cast<CSCCmdDCLevelsPerSignal *>(result)) {
            m_dclevel = static_cast<CSCCmdDCLevelsPerSignal *>(result);
        }
        else if ( dynamic_cast<CSCVisualizePinPmu *>(result)) {
            m_pinpmu = static_cast<CSCVisualizePinPmu *>(result);
        }
		XMLString::release(&name);
	}
}
