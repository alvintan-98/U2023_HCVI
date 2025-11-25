#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "ShmooParamPinPmu.h"
#include "CscDmdApi.h"

using namespace std;
using namespace CSC::DMD;

//put command name in XML doc.
//<ShmooSetup>
//    <Setup Name = 'mySetup' >
//        <Xparam name = 'Vih' Start = '10' Stop = '20'>
//            <Period TimingName = 'myTiming' Signal = 'mySig'>
//        <\Xparam>
//    <\Setup>
//</ShmooSetup>        
void CSCShmooParamPinPmu::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooSetup::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCShmooParamData::marshal(elem); 
    if ( m_range != UNUSED_DOUBLE ) {
    char data[256];
    ftoStr(m_range, data);
    elem->setAttribute(X("Range"), X(data));
    }
}

//unmarshal the XML doc to set the command name. 
void CSCShmooParamPinPmu::unmarshal(DOMElement *elem)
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
            if ( !strcmp(attrName, "Range")) {
                name = XMLString::transcode(pAttributeNode->getValue());
                m_range = strtod(name,0);
                XMLString::release(&name);
            }
            XMLString::release(&attrName);
        }
		}
    }
}


void CSCShmooParamPinPmu::copyData(const CSCShmooParamPinPmu &inData)
{
    CSCShmooParamData::copyData(inData);
    m_range = inData.getRange();
}


CSCShmooParamPinPmu &CSCShmooParamPinPmu::operator=(const CSCShmooParamPinPmu &inData)
{
    if ( &inData != this ) {
       copyData(inData);
    }
    return *this;
}

CSCShmooParamPinPmu::CSCShmooParamPinPmu()
{
	m_range = UNUSED_DOUBLE;
}
