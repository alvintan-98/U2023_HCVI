#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "ShmooTestMethodFunc.h"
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
//##ModelId=408FEF230007
void CSCShmooTestMethodFunc::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooTestMethodFunc::marshal - Null pointer");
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
//##ModelId=408FEF23000A
void CSCShmooTestMethodFunc::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooTestMethodFunc::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    CSCShmooTestMethodData::unmarshal(parent);
}

//##ModelId=408FEF23001C
void CSCShmooTestMethodFunc::copyData(const CSCShmooTestMethodFunc &inData)
{
	CSCShmooTestMethodData::copyData(inData);
}
//##ModelId=408FEF2203DD
CSCShmooTestMethodFunc::CSCShmooTestMethodFunc(const CSCShmooTestMethodFunc &inData)
{
    if ( &inData != this ) {
	copyData(inData);
    }
}

//##ModelId=408FEF2203E5
CSCShmooTestMethodFunc & CSCShmooTestMethodFunc::operator=(const CSCShmooTestMethodFunc &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}

//##ModelId=408FEF2203DC
CSCShmooTestMethodFunc::CSCShmooTestMethodFunc():CSCShmooTestMethodData()
{
	setTestMethodName("FuncTest");
	setTestMethodType(FUNC_TEST);
}
