#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "ShmooSummary.h"
#include "CmdNodeFactory.h"
#include <sstream>

using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;

//for stdOut display.
//##ModelId=40BE776D021D
string CSCShmooSummary::toString()
{
	return "";
}

//put command name in XML doc.
//<ShmooSummary Signal = 'DBUS' 
//    <ShmooTestResultCollection>
//        <ShmooTestResult X = '12' Y = '3' Status = 'PASS' \>
//    <\ShmooTestResultCollection>
//</ShmooSummary>        
//##ModelId=40BE776D0228
void CSCShmooSummary::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooSummary::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }	
	if ( !m_signalName.empty() ) {
		parent->setAttribute(X("Signal"), X(m_signalName.c_str()));
	}
	char data[256];
	if ( m_XprogVal != UNUSED_DOUBLE) {
		ftoStr(m_XprogVal, data);
		parent->setAttribute(X("XprogVal"), X(data));
	}
	if ( m_YprogVal != UNUSED_DOUBLE) {
		ftoStr(m_YprogVal, data);
    	parent->setAttribute(X("YprogVal"), X(data));
	}
	if ( m_runStatus == true ) {
		parent->setAttribute(X("RunStatus"), X("1"));
	}
	else {
		parent->setAttribute(X("RunStatus"), X("0"));
	}
	DOMDocument *doc = parent->getOwnerDocument();
	DOMElement * elem;
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	if ( m_resultCol ) {
		string name = nodeFactory->getObjName(m_resultCol->getObjType());
		elem = doc->createElementNS(X("csc"), X(name.c_str()));
		parent->appendChild(elem);
		m_resultCol->marshal(elem);
	}
}

//unmarshal the XML doc to set the command name. 
//##ModelId=40BE776D0232
void CSCShmooSummary::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooSummary::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    // parent is the root element.
    DOMNamedNodeMap *pAttributes = parent->getAttributes();
    if ( pAttributes) {
        int nSize = pAttributes->getLength();
        for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
			char *name = XMLString::transcode(pAttributeNode->getName());
            // get attribute value. The order has to be right. 
	   		char *value = XMLString::transcode(pAttributeNode->getValue());
			if ( !strcmp(name, "Signal")) {
				m_signalName = value;
			}
			else if ( !strcmp(name, "XprogVal")) {
					m_XprogVal = strtod(value, 0);
			}
			else if ( !strcmp(name, "YprogVal")) {
					m_YprogVal = strtod(value, 0);
			}
			else if ( !strcmp(name, "RunStatus")) {
					m_runStatus = atoi(value) == 0 ? false : true;
			}
			XMLString::release(&name);
	   		XMLString::release(&value);
		}
    }
	DOMNode *child;
    for (child = parent->getFirstChild(); child != 0; child=child->getNextSibling()){
		// it can have multiple Xparam and Yparam.
		// skip empty text node.
		if ( child->getNodeType() == DOMNode::TEXT_NODE ) {
			continue;
		}
		char * name = XMLString::transcode(((DOMElement *)child)->getTagName());
		CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
		CSCCmdResult *result = nodeFactory->getObject(name);
		result->unmarshal((DOMElement *)child);
		m_resultCol = (CSCShmooTestResultCollection *)result;
		XMLString::release(&name);
	}
}


//##ModelId=40BE776D02A0
CSCShmooSummary::CSCShmooSummary()
{
	m_resultCol = 0;
	m_XprogVal = m_YprogVal = UNUSED_DOUBLE;
	m_runStatus = true;
	m_buffer.clear();
	m_signalName.clear();
}

//##ModelId=40BE776D02B4
void CSCShmooSummary::copyData(const CSCShmooSummary &inData)
{
	m_signalName = inData.getSignalName();
	CSCShmooTestResultCollection *copyResult = inData.getShmooTestResultCol();
	if ( copyResult ) {
		CSCShmooTestResultCollection *result = new CSCShmooTestResultCollection;
	    *result = *copyResult;
	    m_resultCol = result;
	}
	else {
		m_resultCol = 0;
	}
	m_XprogVal = inData.getXprogVal();
	m_YprogVal = inData.getYprogVal();
	m_runStatus = inData.getRunStatus();
}

//##ModelId=40BE776D02A9
CSCShmooSummary &CSCShmooSummary::operator=(const CSCShmooSummary &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}


//##ModelId=40BE776D02B3
CSCShmooSummary::~CSCShmooSummary()
{
	m_signalName.clear();
	if ( m_resultCol ) {
		delete m_resultCol;
	}
}

