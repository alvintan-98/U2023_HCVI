//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2007
//
//   Version:        1.0
//
//   Date:           05/07/07
//
//   Author:         Hong Lin
//
//   Description:    hdvi waveform class
//
//-----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------
#include <xercesc/util/XMLString.hpp>
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdHDVIWaveform.h"

using namespace CSC::DMD;
using namespace std;

//----------------------------------------------------------------------------
// CSCCmdHDVIWaveform
//----------------------------------------------------------------------------


CSCCmdHDVIWaveform::~CSCCmdHDVIWaveform()
{

}


CSCCmdHDVIWaveform &CSCCmdHDVIWaveform::operator=(const CSCCmdHDVIWaveform&	source)
{
    if (&source != this) {
       copyData(source);
    }
    return *this;
}

void CSCCmdHDVIWaveform::copyData(const CSCCmdHDVIWaveform&	source)
{
	m_waveformName = source.m_waveformName;
	m_waveformAddr = source.m_waveformAddr;
	m_waveformSize = source.m_waveformSize;
}

void CSCCmdHDVIWaveform::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdHDVIWaveform::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    // marshal the base class.
    CSCCmdResult::marshal(parent);

	// attributes
	char data[256];

	parent->setAttribute(X("waveformName"), X(m_waveformName.c_str()));

	ltoStr(m_waveformAddr, data);
	parent->setAttribute(X("waveformAddr"), X(data));

	ltoStr(m_waveformSize, data);
	parent->setAttribute(X("waveformSize"), X(data));


}

void CSCCmdHDVIWaveform::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdHDVIWaveform::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    CSCCmdResult::unmarshal(parent);

	// attributes
    if ( parent->hasAttributes()) {
        DOMNamedNodeMap *pAttributes = parent->getAttributes();
        int nSize = pAttributes->getLength();    
		for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
			char *name = XMLString::transcode(pAttributeNode->getName());
			char *value = XMLString::transcode(pAttributeNode->getValue());
	
			if ((strcmp(name, "waveformName")) == 0) {
				m_waveformName = value;
			}
			else if ((strcmp(name, "waveformAddr"))==0) {
				m_waveformAddr = (unsigned int)atoi(value);
			}
			else if ((strcmp(name, "waveformSize"))==0) {
				m_waveformSize = (unsigned int)atoi(value);
			}

			XMLString::release(&name);
			XMLString::release(&value);
		}
	}
}




