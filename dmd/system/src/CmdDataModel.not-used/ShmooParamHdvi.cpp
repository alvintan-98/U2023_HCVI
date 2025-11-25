#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "ShmooParamHdvi.h"
#include "CscDmdApi.h"

using namespace std;
using namespace CSC::DMD;
using namespace cscCmdData;

void CSCShmooParamHdvi::marshal(DOMElement *elem)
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

    ltoStr(m_hdviMode, data);
	elem->setAttribute(X("hdviMode"), X(data));
}
 
void CSCShmooParamHdvi::unmarshal(DOMElement *elem)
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
			char *name = XMLString::transcode(pAttributeNode->getName());
            char *value = XMLString::transcode(pAttributeNode->getValue());
			if ((strcmp(name, "Range"))==0) {
				m_range = strtod(value,0);
			}
            else if ((strcmp(name, "hdviMode")) == 0) {
				m_hdviMode = (cscCmdData::eXMLObjectType)atoi(value);
			}
            XMLString::release(&name);
            XMLString::release(&value);
		}
	}

}
void CSCShmooParamHdvi::copyData(const CSCShmooParamHdvi &inData)
{
	CSCShmooParamData::copyData(inData);
	m_range = inData.getRange();
    m_hdviMode = inData.m_hdviMode;
}


CSCShmooParamHdvi &CSCShmooParamHdvi::operator=(const CSCShmooParamHdvi &inData)
{
    if ( &inData != this ) {
       copyData(inData);
    }
    return *this;
}

CSCShmooParamHdvi::CSCShmooParamHdvi()
{
	m_range = UNUSED_DOUBLE;
    m_hdviMode = ShmooHdviVis;
}


