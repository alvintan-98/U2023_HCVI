#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "ShmooTestMethodData.h"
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
//##ModelId=408FEF220359
void CSCShmooTestMethodData::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooTestMethodData::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }	
    if (! m_testMethodName.empty()) {
        parent->setAttribute(X("Name"), X(m_testMethodName.c_str()));
    }
    if ( !m_signalName.empty() ) {
	    parent->setAttribute(X("Signal"), X(m_signalName.c_str()));
    }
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
//##ModelId=408FEF220363
void CSCShmooTestMethodData::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooTestMethodData::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    if ( parent->hasAttributes()) {
        DOMNamedNodeMap *pAttributes = parent->getAttributes();
        int nSize = pAttributes->getLength();
        for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
            // get attribute name
            char *name = XMLString::transcode(pAttributeNode->getName());
            char *value = XMLString::transcode(pAttributeNode->getValue());

	   if ( !strcmp(name, "Name") ) {
	       m_testMethodName = value;
	   }
	   else if ( !strcmp(name, "Signal")) {
		   m_signalName = value;
	   }
	   XMLString::release(&name);
	   XMLString::release(&value);
	}
    }
}

//##ModelId=408FEF22036E
void CSCShmooTestMethodData::copyData(const CSCShmooTestMethodData &inData)
{
	m_testMethodName = inData.getTestMethodName();
	m_testMethodType = inData.getTestMethodType();
	m_signalName = inData.getSignalName();
}
//##ModelId=408FEF22031C
CSCShmooTestMethodData::CSCShmooTestMethodData(const CSCShmooTestMethodData &inData)
{
    if ( &inData != this ) {
	copyData(inData);
    }
}

//##ModelId=408FEF22031E
CSCShmooTestMethodData & CSCShmooTestMethodData::operator=(const CSCShmooTestMethodData &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}

//##ModelId=408FEF220312
CSCShmooTestMethodData::CSCShmooTestMethodData()
{
	m_testMethodName.clear();
	m_testMethodType = FUNC_TEST;
	m_signalName.clear();
}
