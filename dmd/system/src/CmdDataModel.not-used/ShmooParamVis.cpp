#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "ShmooParamVis.h"
#include "CscDmdApi.h"

using namespace std;
using namespace CSC::DMD;

//put command name in XML doc.
//<ShmooSetup>
//    <Setup Name = 'mySetup' >
//        <Xparam name = 'Period' Start ='start' Stop = 'stop'>
//            <Period TimingName = 'myTiming' Signal = 'mySig'>
//        <\Xparam>
//    <\Setup>
//</ShmooSetup>        
void CSCShmooParamVis::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooSetup::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCShmooParamData::marshal(elem);
    char data[256];
    ftoStr(m_range, data);
    elem->setAttribute(X("Range"), X(data));
}

//unmarshal the XML doc to set the command name. 
void CSCShmooParamVis::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooSetup::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCShmooParamData::unmarshal(elem);

    // parent is the root element.
    if ( elem->hasAttributes()) {
        DOMNamedNodeMap *pAttributes = elem->getAttributes();
        int nSize = pAttributes->getLength();
        for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
	    // get attribute name
	    char *name = XMLString::transcode(pAttributeNode->getName());
	    if ( !strcmp(name, "Range")) {
		    char *value = XMLString::transcode(pAttributeNode->getValue());
		    m_range = strtod(value,0);
		    XMLString::release(&value);
	    }
	    XMLString::release(&name);
	}
    }

}
void CSCShmooParamVis::copyData(const CSCShmooParamVis &inData)
{
	CSCShmooParamData::copyData(inData);
	m_range = inData.getRange();
}


CSCShmooParamVis &CSCShmooParamVis::operator=(const CSCShmooParamVis &inData)
{
    if ( &inData != this ) {
       copyData(inData);
    }
    return *this;
}

CSCShmooParamVis::CSCShmooParamVis()
{
	CSCShmooParamData::setParamType( cscCmdData::ShmooVis);
	m_range = UNUSED_DOUBLE;
}
