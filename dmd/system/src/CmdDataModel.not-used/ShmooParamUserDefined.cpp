#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "ShmooParamUserDefined.h"

using namespace std;

//put command name in XML doc.
//<ShmooSetup>
//    <Setup Name = 'mySetup' >
//        <UserDefined1 = 'myParam' Start ='start' Stop = 'stop'>
//        <\UserDefined1>
//    <\Setup>
//</ShmooSetup>        
//##ModelId=408FEF1F020D
void CSCShmooParamUserDefined::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooSetup::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCShmooParamData::marshal(elem);
}

//unmarshal the XML doc to set the command name. 
//##ModelId=408FEF1F0216
void CSCShmooParamUserDefined::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooSetup::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCShmooParamData::unmarshal(elem);
}
//##ModelId=408FEF1F0228
void CSCShmooParamUserDefined::copyData(const CSCShmooParamUserDefined &inData)
{
	CSCShmooParamData::copyData(inData);
}


//##ModelId=408FEF1F0203
CSCShmooParamUserDefined &CSCShmooParamUserDefined::operator=(const CSCShmooParamUserDefined &inData)
{
    if ( &inData != this ) {
       copyData(inData);
    }
    return *this;
}
