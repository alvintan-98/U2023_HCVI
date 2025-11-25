#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "ShmooTestMethodDps.h"
#include "CmdNodeFactory.h"

using namespace std;
using namespace CSC::DMD;

//
//put command name in XML doc.
//<Shmoo Setup>
//    <Setup Name = 'mySetup' >
//        <Period TimingName = 'myTiming'
//                Signal = 'mySig'>
//        <\Period>
//    <\Setup>
//</Shmoo Setup>        
//##ModelId=408FEF2203AC
void CSCShmooTestMethodDps::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooTestMethodDps::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCShmooTestMethodData::marshal(parent);    
    char data[256];

    ltoStr(m_paramIndex, data);
    parent->setAttribute(X("ParamIndex"), X(data));
}

//unmarshal the XML doc to set the command name. 
// <ShmooSetup>
//     <Setup name = "mySetup">
//          <Xparam name = "Period" start = "10.0e-9" stop = "100.0e-9" >
//              <Period Timing = "myTiming" Signal = "mySig"\>
//          <\Xparam>
//          <Yparam name = "Vih" start = "1.0" stop = "5.0" >
//              <Vih DCName = "myDC" Signal = "mySig" \>
//          <\Yparam>
//     <\Setup>
// <\ShmooSetup>                 
//##ModelId=408FEF2203B5
void CSCShmooTestMethodDps::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooTestMethodDps::unmarshal - Null pointer");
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

	   if ( !strcmp(name, "ParamIndex") ) {
	       m_paramIndex = atoi(value);
	   }
	   XMLString::release(&name);
	   XMLString::release(&value);
	}
    }
}

//##ModelId=408FEF2203C8
void CSCShmooTestMethodDps::copyData(const CSCShmooTestMethodDps &inData)
{
	CSCShmooTestMethodData::copyData(inData);
	m_paramIndex = inData.getParamIndex();
}
//##ModelId=408FEF220395
CSCShmooTestMethodDps::CSCShmooTestMethodDps(const CSCShmooTestMethodDps &inData)
{
    if ( &inData != this ) {
	copyData(inData);
    }
}

//##ModelId=408FEF220397
CSCShmooTestMethodDps & CSCShmooTestMethodDps::operator=(const CSCShmooTestMethodDps &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}

//##ModelId=408FEF22038B
CSCShmooTestMethodDps::CSCShmooTestMethodDps():CSCShmooTestMethodData()
{
	setTestMethodName("DPSTest");
	setTestMethodType(DPS_TEST);
	m_paramIndex = 0;

}
