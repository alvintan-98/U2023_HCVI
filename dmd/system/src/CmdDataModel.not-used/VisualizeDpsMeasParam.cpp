//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:        1.0
//
//   Date:           03/16/05
//
//   Author:         Hong Lin
//
//   Description:    visualize dps meas param class
//
//-----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------

#include <xercesc/util/XMLString.hpp>
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "VisualizeDpsMeasParam.h"

using namespace CSC::DMD;
using namespace std;

//----------------------------------------------------------------------------
// CSCVisualizeDpsMeasParam
//----------------------------------------------------------------------------
CSCVisualizeDpsMeasParam::CSCVisualizeDpsMeasParam()
{
	m_delay = UNUSED_DOUBLE;
	m_sampleInterval = UNUSED_DOUBLE;
	m_sampleNum = UNUSED_LONG;
	m_paramIndex = 0;
	m_measResult = "";
	m_passFailResult = "";
}

CSCVisualizeDpsMeasParam::~CSCVisualizeDpsMeasParam()
{

}

CSCVisualizeDpsMeasParam::CSCVisualizeDpsMeasParam(const CSCVisualizeDpsMeasParam&	source)
{
    if (&source != this) {
        copyData(source);
    }
}

CSCVisualizeDpsMeasParam &CSCVisualizeDpsMeasParam::operator=(const CSCVisualizeDpsMeasParam&	source)
{
    if (&source != this) {
       copyData(source);
    }
    return *this;
}

void CSCVisualizeDpsMeasParam::copyData(const CSCVisualizeDpsMeasParam&	source)
{

	m_sampleNum = source.getSampleNum();
	m_sampleInterval = source.getSampleInterval();
	m_delay = source.getDelay();
	m_paramIndex = source.getParamIndex();

	m_measResult = source.getMeasResult();
	m_passFailResult = source.getPassFailResult();

}

void CSCVisualizeDpsMeasParam::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCVisualizeDpsMeasParam::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    // marshal the base class.
    CSCCmdResult::marshal(parent);
	
	char data[256];
	
	ltoStr(m_paramIndex, data);
    parent->setAttribute(X("paramIndex"), X(data));

	ftoStr(m_delay, data);
    parent->setAttribute(X("delay"), X(data));

	ftoStr(m_sampleInterval, data);
    parent->setAttribute(X("sampleInterval"), X(data));

	ltoStr(m_sampleNum, data);
    parent->setAttribute(X("sampleNum"), X(data));

	strcpy(data,m_measResult.c_str());
    parent->setAttribute(X("measResult"), X(data));

	strcpy(data,m_passFailResult.c_str());
    parent->setAttribute(X("passFailResult"), X(data));
}

void CSCVisualizeDpsMeasParam::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCVisualizeDps::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    CSCCmdResult::unmarshal(parent);

    if ( parent->hasAttributes()) {
        DOMNamedNodeMap *pAttributes = parent->getAttributes();
        int nSize = pAttributes->getLength();    
		for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
			char *name = XMLString::transcode(pAttributeNode->getName());
			char *value = XMLString::transcode(pAttributeNode->getValue());
			
			if ((strcmp(name, "paramIndex"))==0) {
				m_paramIndex = atoi(value);
			}
			else if ((strcmp(name, "delay"))==0) {
				m_delay = strtod(value, 0);
			}
            else if ((strcmp(name, "sampleInterval"))==0) {
				m_sampleInterval = strtod(value,0);
			}
			else if ((strcmp(name, "sampleNum"))==0) {
				m_sampleNum = atoi(value);
			}
			else if ((strcmp(name, "measResult"))==0) {
				m_measResult = value;
			}
			else if ((strcmp(name, "passFailResult"))==0) {
				m_passFailResult = value;
			}
	    
			XMLString::release(&name);
			XMLString::release(&value);
		}
	}            
}

