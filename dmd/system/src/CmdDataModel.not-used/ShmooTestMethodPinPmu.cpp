#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "ShmooTestMethodPinPmu.h"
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
void CSCShmooTestMethodPinPmu::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooTestMethodPinPmu::marshal - Null pointer");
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
void CSCShmooTestMethodPinPmu::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooTestMethodPinPmu::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    CSCShmooTestMethodData::unmarshal(parent);
}

void CSCShmooTestMethodPinPmu::copyData(const CSCShmooTestMethodPinPmu &inData)
{
	CSCShmooTestMethodData::copyData(inData);
}

CSCShmooTestMethodPinPmu::CSCShmooTestMethodPinPmu(const CSCShmooTestMethodPinPmu &inData)
{
    if ( &inData != this ) {
	copyData(inData);
    }
}

CSCShmooTestMethodPinPmu & CSCShmooTestMethodPinPmu::operator=(const CSCShmooTestMethodPinPmu &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}


CSCShmooTestMethodPinPmu::CSCShmooTestMethodPinPmu():CSCShmooTestMethodData()
{
	setTestMethodName("PinPmuTest");
	setTestMethodType(PINPMU_TEST);
}
