#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "ShmooTestMethodHdvi.h"
#include "CmdNodeFactory.h"

using namespace std;
using namespace CSC::DMD;

void CSCShmooTestMethodHdvi::marshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e("CSCShmooTestMethodHdvi::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	CSCShmooTestMethodData::marshal(parent);    
}
   
void CSCShmooTestMethodHdvi::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooTestMethodHdvi::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    CSCShmooTestMethodData::unmarshal(parent);
    if ( parent->hasAttributes()) {
        DOMNamedNodeMap *pAttributes = parent->getAttributes();
        int nSize = pAttributes->getLength();
        for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
            // get attribute name
            char *name = XMLString::transcode(pAttributeNode->getName());
            char *value = XMLString::transcode(pAttributeNode->getValue());
	        XMLString::release(&name);
	        XMLString::release(&value);
	    }
    }
}

void CSCShmooTestMethodHdvi::copyData(const CSCShmooTestMethodHdvi &inData)
{
	CSCShmooTestMethodData::copyData(inData);
}

CSCShmooTestMethodHdvi::CSCShmooTestMethodHdvi(const CSCShmooTestMethodHdvi &inData)
{
    if ( &inData != this ) {
    	copyData(inData);
    }
}

CSCShmooTestMethodHdvi & CSCShmooTestMethodHdvi::operator=(const CSCShmooTestMethodHdvi &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}

CSCShmooTestMethodHdvi::CSCShmooTestMethodHdvi():CSCShmooTestMethodData()
{
	setTestMethodName("HDVIVisTest");
	setTestMethodType(HDVI_VIS_TEST);
}

