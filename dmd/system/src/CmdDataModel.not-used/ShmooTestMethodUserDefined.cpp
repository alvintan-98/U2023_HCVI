#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "ShmooTestMethodUserDefined.h"

using namespace std;
using namespace CSC::DMD;

//put command name in XML doc.
//<ShmooSetup>
//    <Setup Name = 'mySetup' >
//        <UserDefined1 = 'myParam' Start ='start' Stop = 'stop'>
//        <\UserDefined1>
//    <\Setup>
//</ShmooSetup>        
//##ModelId=40BE7AC301BE
void CSCShmooTestMethodUserDefined::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooSetup::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCShmooTestMethodData::marshal(elem);
}

//unmarshal the XML doc to set the command name. 
//##ModelId=40BE7AC301C1
void CSCShmooTestMethodUserDefined::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooSetup::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCShmooTestMethodData::unmarshal(elem);
}

//##ModelId=40BE7AC301D3
void CSCShmooTestMethodUserDefined::copyData(const CSCShmooTestMethodUserDefined &inData)
{
	CSCShmooTestMethodData::copyData(inData);
}

//##ModelId=40BE7AC301AB
CSCShmooTestMethodUserDefined::CSCShmooTestMethodUserDefined(const CSCShmooTestMethodUserDefined &inData)
{
    if ( &inData != this ) {
	copyData(inData);
    }
}

//##ModelId=40BE7AC301AD
CSCShmooTestMethodUserDefined &CSCShmooTestMethodUserDefined::operator=(const CSCShmooTestMethodUserDefined &inData)
{
    if ( &inData != this ) {
       copyData(inData);
    }
    return *this;
}

//##ModelId=40BE7AC301AA
CSCShmooTestMethodUserDefined::CSCShmooTestMethodUserDefined():CSCShmooTestMethodData()
{
	// the test methof type is used by shmooEngine to do
	// test or measure.
    setTestMethodType(USER_TEST);
    setTestMethodName("UserDefinedTestMethod");
}
