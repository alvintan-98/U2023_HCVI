#include "CSCGenericException.h"
#include "CFatalException.h"
#include "ShmooParamData.h"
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
//##ModelId=40649D09037B
void CSCShmooParamData::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooSetup::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }	
    if (! m_paramName.empty()) {
        parent->setAttribute(X("Name"), X(m_paramName.c_str()));
    }
    char data[256];
    ftoStr(m_start, data);
    parent->setAttribute(X("Start"), X(data));
    ftoStr(m_stop, data);
    parent->setAttribute(X("Stop"), X(data));
    ftoStr(m_resolution, data);
    parent->setAttribute(X("Resolution"), X(data));
    if ( !m_signalName.empty() ) {
	    parent->setAttribute(X("Signal"), X(m_signalName.c_str()));
    }
    if (m_isMajor == true) {
        ltoStr(m_isMajor, data);
        parent->setAttribute(X("Major"), X(data));
    }
    if (m_mult != cscCmdData::MULT_NONE) {
        ltoStr(m_mult, data);
        parent->setAttribute(X("Mult"), X(data));
    }
    if (m_unit != cscCmdData::UNIT_NONE) {
        ltoStr(m_unit, data);
        parent->setAttribute(X("Unit"), X(data));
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
//##ModelId=40649D090385
void CSCShmooParamData::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooSetup::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    string paramName;
    if ( parent->hasAttributes()) {
        DOMNamedNodeMap *pAttributes = parent->getAttributes();
        int nSize = pAttributes->getLength();
        for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
            // get attribute name
            char *name = XMLString::transcode(pAttributeNode->getName());
            char *value = XMLString::transcode(pAttributeNode->getValue());

	   if ( !strcmp(name, "Name") ) {
	       m_paramName = value;
	   }
	   else if ( !strcmp(name, "Start")) {
               m_start = strtod(value, 0);
	   }
	   else if ( !strcmp(name, "Stop")) {
	       m_stop = strtod(value, 0);
	   }
	   else if ( !strcmp(name, "Resolution")) {
	       m_resolution = strtod(value, 0);
	   }
	   else if ( !strcmp(name, "Signal")) {
		   m_signalName = value;
	   }
	   else if ( !strcmp(name, "Major")) {
	       m_isMajor = atoi(value) == 0 ? false : true;
	   }
	   else if ( !strcmp(name, "Mult")) {
	       m_mult = static_cast<cscCmdData::MULT>(atoi(value));
	   }
	   else if ( !strcmp(name, "Unit")) {
	       m_unit = static_cast<cscCmdData::UNIT>(atoi(value));
	   }
	   XMLString::release(&name);
	   XMLString::release(&value);
	}
    }
}

//##ModelId=407CA1A10275
void CSCShmooParamData::copyData(const CSCShmooParamData &inData)
{
	m_paramName = inData.getParamName();
	m_paramType = inData.getParamType();
	m_start = inData.getStart();
	m_stop = inData.getStop();
	m_resolution = inData.getResolution();
	m_signalName = inData.getSignalName();
	m_isMajor = inData.isMajor();
	m_mult = inData.getDisplayMult();
	m_unit = inData.getDisplayUnit();
}

//##ModelId=407CA1A101E7
CSCShmooParamData::CSCShmooParamData(const CSCShmooParamData &inData)
{
    if ( &inData != this ) {
	copyData(inData);
    }
}

//##ModelId=407CA1A10206
CSCShmooParamData & CSCShmooParamData::operator=(const CSCShmooParamData &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}

CSCShmooParamData::CSCShmooParamData()
{
	m_paramName.clear();
	m_paramType = cscCmdData::UserParam;
	m_start = UNUSED_DOUBLE;
	m_stop = UNUSED_DOUBLE;
	m_resolution = UNUSED_DOUBLE;
	m_signalName.clear();
	m_isMajor = false;
	m_mult = cscCmdData::MULT_NONE;
	m_unit = cscCmdData::UNIT_NONE;
}
