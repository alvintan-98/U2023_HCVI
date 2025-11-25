#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "ShmooParamPeriod.h"

using namespace std;

//put command name in XML doc.
//<Shmoo Setup>
//    <Setup Name = 'mySetup' >
//        <Xparam Name = 'Period' Start = '10.0e-9' Stop = '100.0e-9'>
//            <Period TimingName = 'myTiming' Signal = 'mySig'>
//        <\Xparam>
//    <\Setup>
//</ShmooSetup>        
//##ModelId=40649D0A0175
void CSCShmooParamPeriod::marshal(DOMElement *elem)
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
}

//unmarshal the XML doc to set the command name. 
//##ModelId=40649D0A01A6
void CSCShmooParamPeriod::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooSetup::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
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
                XMLString::release(&attrName);
	        }
	    }
    }
}

//##ModelId=407CA1A20008
void CSCShmooParamPeriod::copyData(const CSCShmooParamPeriod &inData)
{
    CSCShmooParamData::copyData(inData);
    m_timingName = inData.getTimingName();
    m_wftName = inData.getWftName();
}


//##ModelId=407CA1A103C8
CSCShmooParamPeriod &CSCShmooParamPeriod::operator=(const CSCShmooParamPeriod &inData)
{
    if ( &inData != this ) {
       copyData(inData);
    }
    return *this;
}

CSCShmooParamPeriod::CSCShmooParamPeriod()
{
	m_timingName.clear();
	m_wftName.clear();
	CSCShmooParamData::setParamType(cscCmdData::Period);
}
