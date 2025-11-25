#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "ShmooParamLevel.h"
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
//##ModelId=40649D0A00A1
void CSCShmooParamLevel::marshal(DOMElement *elem)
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
    if ( !m_dcName.empty()) {
	elem->setAttribute(X("DCLevel"), X(m_dcName.c_str()));
    }
    if ( m_range != UNUSED_DOUBLE ) {
    char data[256];
    ftoStr(m_range, data);
    elem->setAttribute(X("Range"), X(data));
    }
}

//unmarshal the XML doc to set the command name. 
//##ModelId=40649D0A00BF
void CSCShmooParamLevel::unmarshal(DOMElement *elem)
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
                if (!strcmp(attrName, "DCLevel")) {
			// DCLevel = 'myDC'
                    name = XMLString::transcode(pAttributeNode->getValue());
                    m_dcName = name;
		    XMLString::release(&name);
                }
		else if ( !strcmp(attrName, "Range")) {
			name = XMLString::transcode(pAttributeNode->getValue());
			m_range = strtod(name,0);
			XMLString::release(&name);
		}
                XMLString::release(&attrName);
	    }
        }
    }
}

//##ModelId=407CA1A10384
void CSCShmooParamLevel::copyData(const CSCShmooParamLevel &inData)
{
    CSCShmooParamData::copyData(inData);
    m_dcName = inData.getDCName();
    m_range = inData.getRange();
}


//##ModelId=407CA1A10364
CSCShmooParamLevel &CSCShmooParamLevel::operator=(const CSCShmooParamLevel &inData)
{
    if ( &inData != this ) {
       copyData(inData);
    }
    return *this;
}

CSCShmooParamLevel::CSCShmooParamLevel()
{
	m_dcName.clear();
	m_range = UNUSED_DOUBLE;
}
