#include "WaveformToolScanInfo.h"
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

void CSCCmdWaveformToolScanInfo::marshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdWaveformToolScanInfo::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

	CSCCmdResult::marshal(parent);
    
	if ( !m_signalName.empty() ) {
	    parent->setAttribute(X("SigName"), X(m_signalName.c_str()));
    }
    if ( !m_stilXref.empty() ) {
        parent->setAttribute(X("stilXref"), X(m_stilXref.c_str()));
    }
    if ( !m_cellName.empty()) {
        parent->setAttribute(X("cellName"), X(m_cellName.c_str()));
    }

    char data[256];
   
    if ( m_addr != -1) {
        lltoStr(m_addr, data);
        parent->setAttribute(X("VecAddr"), X(data));
    }

    if ( m_cycleCnt != -1) {
        lltoStr(m_cycleCnt, data);
        parent->setAttribute(X("cycleCnt"), X(data));
    }

    if ( m_cellCnt != -1) {
        lltoStr(m_cellCnt, data);
        parent->setAttribute(X("cellCnt"), X(data));
    }

    if ( m_scanType != 0) {
		ltoStr(m_scanType, data);
		parent->setAttribute(X("scanType"), X(data));
    }
}

void CSCCmdWaveformToolScanInfo::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdWaveformToolScanInfo::marshal - Null pointer");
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
			} else if (strcmp(name, "stilXref") == 0) {
				m_stilXref = value;
			}
            else if ( strcmp(name, "cellName") == 0 ) {
                m_cellName = value;
            }
            else if ( strcmp(name, "VecAddr") == 0) {
                m_addr = strtoul(value, 0, 0);
            }
            else if ( strcmp(name, "cycleCnt") == 0) {
                m_cycleCnt = strtoul(value, 0, 0);
            }
            else if ( strcmp(name, "cellCnt") == 0) {
                m_cellCnt = strtoul(value, 0, 0);
            }
			else if ( strcmp(name, "scanType") == 0) {
				m_scanType = (CSC::DMD::CSCSignalScanType)atoi(value);
			}
			XMLString::release(&name);
			XMLString::release(&value);
		}
	}
}


