#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "ShmooParamDpsIlimit.h"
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
//##ModelId=408FF50B020E
void CSCShmooParamDpsIlimit::marshal(DOMElement *elem)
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
//##ModelId=408FF50B0217
void CSCShmooParamDpsIlimit::unmarshal(DOMElement *elem)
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
	    if (!strcmp(name, "Range")) {
		    char *value = XMLString::transcode(pAttributeNode->getValue());
		    m_range = strtod(value,0);
                    XMLString::release(&value);
            }

	    XMLString::release(&name);
	}
    }

}
//##ModelId=408FF50B023F
void CSCShmooParamDpsIlimit::copyData(const CSCShmooParamDpsIlimit&inData)
{
	CSCShmooParamData::copyData(inData);
	m_range = inData.getRange();
}


//##ModelId=408FF50B0204
CSCShmooParamDpsIlimit&CSCShmooParamDpsIlimit::operator=(const CSCShmooParamDpsIlimit&inData)
{
    if ( &inData != this ) {
       copyData(inData);
    }
    return *this;
}

//##ModelId=408FF50B01F8
CSCShmooParamDpsIlimit::CSCShmooParamDpsIlimit()
{
	CSCShmooParamData::setParamType( cscCmdData::DpsVForce);
	m_range = UNUSED_DOUBLE;
}
