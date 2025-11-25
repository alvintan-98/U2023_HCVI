#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "WaveformResult.h"
#include "CmdNodeFactory.h"
#include <sstream>

using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;


std::string CSCCmdWaveformResult::m_triLevelStr = "_CSCTRI-LEVEL";
                                                                                      
std::string CSCCmdWaveformResult::m_scopeStr = "_CSCSCOPE";

//put command name in XML doc.
//<WaveformResult Status = 0 WaveData= 'VCD....'>
//      
//</WaveformResult>        
void CSCCmdWaveformResult::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdWaveformResult::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), " Executive");
        THROW_FORMAT(e);
    }
    char data[256];
    // m_status 
    ltoStr(m_status, data);
    elem->setAttribute(X("Status"), X(data));
    if ( !m_errmsg.empty()) {
        elem->setAttribute(X("ErrMsg"), X(m_errmsg.c_str()));
    }
    // m_waveData
    elem->setAttribute(X("WaveData"), X(m_waveData.c_str()));
    // run pass/fail status.
    ltoStr(m_runStatus, data);
    elem->setAttribute(X("RunStatus"), X(data));
}

//unmarshal the XML doc to set the command name. 
void CSCCmdWaveformResult::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdWaveformResult::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), " Executive");
        THROW_FORMAT(e);
    }
        // parent is the root element.
    DOMNamedNodeMap *pAttributes = parent->getAttributes();
    if ( pAttributes) {
            int nSize = pAttributes->getLength();
            for(int i=0;i<nSize;++i) {
                DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
                char *name = XMLString::transcode(pAttributeNode->getName());
                // get attribute value. The order has to be right. 
	            char *value = XMLString::transcode(pAttributeNode->getValue());
                if ( !strcmp(name, "Status") ) {
	                m_status = static_cast<CSC::DMD::CSCCommandStatus>(atoi(value));
                } else if ( !strcmp(name, "WaveData")) {
                    m_waveData = value;
                } else if (!strcmp(name, "RunStatus")) {
                    m_runStatus =
static_cast<CSC::DMD::CSCControlFlags>(atoi(value));
                }
                else if ( !strcmp(name, "ErrMsg")) {
                    m_errmsg = value;
                }
             XMLString::release(&name);
	         XMLString::release(&value);
	    }
    }
}

void CSCCmdWaveformResult::copyData(const CSCCmdWaveformResult &inData)
{
    m_status = inData.getStatus();
    m_waveData = inData.getWaveData();
    m_runStatus = inData.m_runStatus;
    m_errmsg = inData.m_errmsg;
}

CSCCmdWaveformResult &CSCCmdWaveformResult::operator=(const CSCCmdWaveformResult &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}


CSCCmdWaveformResult::~CSCCmdWaveformResult()
{
}

