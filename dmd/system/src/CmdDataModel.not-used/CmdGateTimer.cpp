#include "CmdGateTimer.h"
#include <string>
#include "CSCGenericException.h"
#include "CFatalException.h"

using namespace std;
using namespace CSC::DMD;


CSCCmdGateTimer::CSCCmdGateTimer()
{
	m_delay = UNUSED_DOUBLE;
	m_duration = UNUSED_DOUBLE;
    m_trgSrc = TIMER_SOFTWARE;
    m_invert = false;
}

CSCCmdGateTimer::~CSCCmdGateTimer()
{
}
// marshal/unmarshal the attribute name has to be match, otherwise, 
// can not find the attribute.
void CSCCmdGateTimer::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdGateTimer::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    CSCCmdResult::marshal(parent);
    // max data digit.
    char data[256];
    if ( m_delay != UNUSED_DOUBLE) {
        ftoStr(m_delay, data);
	    parent->setAttribute(X("Delay"), X(data));
    }
    if ( m_duration != UNUSED_DOUBLE ) {
	    ftoStr(m_duration, data);
        parent->setAttribute(X("Duration"), X(data));
    }
    ltoStr(m_trgSrc, data);
    parent->setAttribute(X("TriggerSource"), X(data));
    ltoStr((int)m_invert, data);
    parent->setAttribute(X("Invert"), X(data));
}
void CSCCmdGateTimer::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdGateTimer::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCCmdResult::unmarshal(parent);
    // get <result> node.
    // traverse all attributes, get the data and set to m_<data>.
    if ( parent->hasAttributes()) {
	DOMNamedNodeMap *pAttributes = parent->getAttributes();
        int nSize = pAttributes->getLength();
	for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
	    // get attribute name
	    char *name = XMLString::transcode(pAttributeNode->getName());
	    char *value = XMLString::transcode(pAttributeNode->getValue());
	    if (!strcmp(name, "Delay")){
                m_delay = atof(value);
        }
	    else if (!strcmp(name, "Duration")){
		        m_duration = atof(value);
	    }
	    else if ( !strcmp(name,"TriggerSource")) {
	        m_trgSrc = (CSCTimerTrigger) atol(value);
	    }
	    else if ( !strcmp(name, "Invert")) {
            m_invert = atoi(value) == 0 ? false : true;
	    }
	    XMLString::release(&name);
	    XMLString::release(&value);
        }	
    }
}

void CSCCmdGateTimer::copyData(const CSCCmdGateTimer &inData)
{
	m_delay = inData.getDelay();
	m_duration = inData.getDuration();
	m_trgSrc = inData.getTrgSrc();
	m_invert = inData.getInvert();
}


CSCCmdGateTimer &CSCCmdGateTimer::operator=(const CSCCmdGateTimer &inData)
{
	if ( &inData != this ) {
		copyData(inData);
	}
	return *this;
}
