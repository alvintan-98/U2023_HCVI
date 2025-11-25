#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "ShmooTestMethodVis.h"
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
void CSCShmooTestMethodVis::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooTestMethodVis::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCShmooTestMethodData::marshal(parent);    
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
void CSCShmooTestMethodVis::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooTestMethodVis::unmarshal - Null pointer");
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

void CSCShmooTestMethodVis::copyData(const CSCShmooTestMethodVis &inData)
{
	CSCShmooTestMethodData::copyData(inData);
}

CSCShmooTestMethodVis::CSCShmooTestMethodVis(const CSCShmooTestMethodVis &inData)
{
    if ( &inData != this ) {
    	copyData(inData);
    }
}

CSCShmooTestMethodVis & CSCShmooTestMethodVis::operator=(const CSCShmooTestMethodVis &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}

CSCShmooTestMethodVis::CSCShmooTestMethodVis():CSCShmooTestMethodData()
{
	setTestMethodName("VISTest");
	setTestMethodType(VIS_TEST);
}
