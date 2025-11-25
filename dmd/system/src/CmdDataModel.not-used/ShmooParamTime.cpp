#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "ShmooParamTime.h"

using namespace std;

//put command name in XML doc.
//<Shmoo Setup>
//    <Setup Name = 'mySetup' >
//        <Period TimingName = 'myTiming'
//                Signal = 'mySig'>
//        <\Period>
//    <\Setup>
//</Shmoo Setup>        
//##ModelId=40649D0A02AB
void CSCShmooParamTime::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooSetup::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
#if 0
    DOMElement *parent;
    if ( parent = ((DOMElement *)(elem->getParentNode()))) {
        CSCShmooParamData::marshal(parent);   
    }
#endif
    CSCShmooParamData::marshal(elem); 
    if ( !m_timingName.empty()){
        elem->setAttribute(X("Timing"), X(m_timingName.c_str()));
    }
    if ( !m_wftName.empty()) {
	elem->setAttribute(X("Wft"), X(m_wftName.c_str()));
    }
    if ( !m_wfcName.empty()) {
	elem->setAttribute(X("Wfc"), X(m_wfcName.c_str()));
    }
    char data[8]; // just for event number in each period.
    ltoStr(m_eventNum, data);
    elem->setAttribute(X("Event"), X(data));

}

//unmarshal the XML doc to set the command name. 
//##ModelId=40649D0A02BE
void CSCShmooParamTime::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooSetup::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
#if 0
    DOMElement *parent;
    if ( parent = ((DOMElement *)(elem->getParentNode()))) {
        CSCShmooParamData::unmarshal(parent);
    }
#endif
    CSCShmooParamData::unmarshal(elem);
    // parent is the root element.
    char *name;
    DOMNamedNodeMap *pAttributes = elem->getAttributes();
    if ( pAttributes) {
        int nSize = pAttributes->getLength();
        for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
	        if ( pAttributeNode ) {
	            char *attrName = XMLString::transcode(pAttributeNode ->getName());
	            if ( !strcmp(attrName, "Timing")) {
                     // the format is one attribute Timing = 'myTiming'
                    name = XMLString::transcode(pAttributeNode->getValue());
                    m_timingName = name;
		    XMLString::release(&name);
                }
                else if (!strcmp(attrName, "Wft")) {
                    name = XMLString::transcode(pAttributeNode->getValue());
                    m_wftName = name;
		    XMLString::release(&name);
                }
                else if (!strcmp(attrName, "Wfc")) {
                    name = XMLString::transcode(pAttributeNode->getValue());
                    m_wfcName = name;
                    XMLString::release(&name);
                }
                else if (!strcmp(attrName, "Event")) {
                    name = XMLString::transcode(pAttributeNode->getValue());
                    m_eventNum = atoi(name);
		    XMLString::release(&name);
                }
                XMLString::release(&attrName);
	    }
	}
    }
}
//##ModelId=407CA1A2008A
void CSCShmooParamTime::copyData(const CSCShmooParamTime &inData)
{
    CSCShmooParamData::copyData(inData);
    m_timingName = inData.getTimingName();
    m_wftName = inData.getWftName();
    m_wfcName = inData.getWfcName();
    m_eventNum = inData.getEventNum();
}


//##ModelId=407CA1A2004E
CSCShmooParamTime &CSCShmooParamTime::operator=(const CSCShmooParamTime &inData)
{
    if ( &inData != this ) {
       copyData(inData);
    }
    return *this;
}

CSCShmooParamTime::CSCShmooParamTime()
{
	m_timingName.clear();
	m_wftName.clear();
	m_wfcName.clear();
	m_eventNum = 0;
	CSCShmooParamData::setParamType(cscCmdData::Time);
}

