#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "ShmooTestMethodADCMeas.h"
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
void CSCShmooTestMethodADCMeas::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooTestMethodADCMeas::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCShmooTestMethodData::marshal(parent);
	char data[256];

	ltoStr(m_measType, data);
	parent->setAttribute(X("ADCMeasType"), X(data));	

	ftoStr(m_measRange, data);
	parent->setAttribute(X("ADCRange"), X(data));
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
void CSCShmooTestMethodADCMeas::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooTestMethodADCMeas::unmarshal - Null pointer");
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
			if ( !strcmp(name, "ADCMeasType")) {
				m_measType = static_cast<cscCmdData::eADCMeasType>(atoi(value));
			}
			else if ( !strcmp(name, "ADCRange")) {
				m_measRange = strtod(value, 0);
			}
			XMLString::release(&name);
			XMLString::release(&value);
		}
	}
}

void CSCShmooTestMethodADCMeas::copyData(const CSCShmooTestMethodADCMeas &inData)
{
	CSCShmooTestMethodData::copyData(inData);
	m_measType = inData.getMeasType();
	m_measRange = inData.getMeasRange();
}

CSCShmooTestMethodADCMeas::CSCShmooTestMethodADCMeas(const CSCShmooTestMethodADCMeas &inData)
{
    if ( &inData != this ) {
	copyData(inData);
    }
}

CSCShmooTestMethodADCMeas & CSCShmooTestMethodADCMeas::operator=(const CSCShmooTestMethodADCMeas &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}


CSCShmooTestMethodADCMeas::CSCShmooTestMethodADCMeas():CSCShmooTestMethodData()
{
	setTestMethodName("ADCMeas");
    setTestMethodType(ADC_MEAS);
}
