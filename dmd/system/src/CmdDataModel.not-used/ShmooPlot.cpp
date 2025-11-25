#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "ShmooPlot.h"
#include "CmdResult.h"
#include "CmdNodeFactory.h"
#include "ShmooTestResult.h"

using namespace std;
using namespace cscCmdData;
//for stdOut display.
//##ModelId=40649D0A0340
string CSCShmooPlot::toString()
{
	return "";
}

//put command name in XML doc.
//<ShmooPlot>
//    <Result X = '12' Y = '3' Status = 'PASS' \>
//</ShmooPlot>        
//##ModelId=40649D0A035E
void CSCShmooPlot::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooPlot::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
	setDataName("Shmoo Plot");
    CSCCmdResult::marshal(parent);
    if ( !m_plotName.empty() ) {
	    parent->setAttribute(X("Name"), X(m_plotName.c_str()));
    }
    char data[256];
    ltoStr(m_activeSite, data);
    parent->setAttribute(X("ActiveSite"), X(data));	

    DOMDocument *doc = parent->getOwnerDocument();
    DOMElement * elem;
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    if (m_setupCol) {
		string name = nodeFactory->getObjName(m_setupCol->getObjType());
	    elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_setupCol->marshal(elem);
	}
    if (m_resultCol) {
		string name = nodeFactory->getObjName(m_resultCol->getObjType());
	    elem = doc->createElementNS(X("csc"), X(name.c_str()));
	    parent->appendChild(elem);
	    m_resultCol->marshal(elem);
    }
	if ( m_sumData ) {
		string name = nodeFactory->getObjName(m_sumData->getObjType());
		elem = doc->createElementNS(X("csc"), X(name.c_str()));
		parent->appendChild(elem);
		m_sumData->marshal(elem);
	}
}

//unmarshal the XML doc to set the command name. 
// <ShmooPlot>
//    <Result X = '12' Y = '3' Status = 'PASS' \>
// <\ShmooPlot>                 
//##ModelId=40649D0A03A5
void CSCShmooPlot::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooPlot::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    CSCCmdResult::unmarshal(parent);
    // parent is the root element.
    DOMNamedNodeMap *pAttributes = parent->getAttributes();
    if ( pAttributes) {
        int nSize = pAttributes->getLength();
        for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
            // get attribute value. The order has to be right. 
	 	    char *name = XMLString::transcode(pAttributeNode->getName());
	  	    char *value = XMLString::transcode(pAttributeNode->getValue());
	  	    if ( !strcmp(name, "Name") ) {
		 	    m_plotName = value;
		    } else if (!strcmp(name, "ActiveSite") ) {
		      m_activeSite = atoi(value);
		    }
                    XMLString::release(&value);
		    XMLString::release(&name);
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
		if ( dynamic_cast <CSCShmooSetupCollection *>(result) != 0) {
				result->unmarshal((DOMElement *)child);
				m_setupCol = (CSCShmooSetupCollection *)result;
		}
		else if ( dynamic_cast <CSCShmooTestResultCollection *>(result) != 0) {
				m_resultCol = (CSCShmooTestResultCollection *)result;
		        m_resultCol->unmarshal((DOMElement *)child);
		}
		else if ( dynamic_cast <CSCShmooSummary *>(result) != 0) {
				m_sumData = (CSCShmooSummary *)result;
				m_sumData->unmarshal((DOMElement *)child);
		}
	    XMLString::release(&name);
    }
}


//##ModelId=40649D0B0021
CSCShmooPlot::CSCShmooPlot() : m_setupCol(0), m_resultCol(0), m_sumData(0)
{
}


//##ModelId=40649D0B0049
CSCShmooPlot::~CSCShmooPlot()
{
	delete m_setupCol;
	delete m_resultCol;
	delete m_sumData;
    m_buffer.clear();
}

void CSCShmooPlot::copyData(const CSCShmooPlot &inData)
{
	CSCShmooSetupCollection *inSetup = inData.getShmooSetupCol();
	if ( inSetup) {
		CSCShmooSetupCollection *setupCol = new CSCShmooSetupCollection;
		*setupCol = *inSetup;
		m_setupCol = setupCol;
	}
	CSCShmooTestResultCollection *inRlt = inData.getShmooTestResultCol();
	if ( inRlt ) {
		CSCShmooTestResultCollection *testRlt = new
		  CSCShmooTestResultCollection;
		*testRlt = *inRlt;
		m_resultCol = testRlt;
	}
	CSCShmooSummary *inSum = inData.getSumData();
	if ( inSum ) {
		CSCShmooSummary *sum = new CSCShmooSummary;
		*sum = *inSum;
		m_sumData = sum;
	}
	m_activeSite = inData.getActiveSite();
}


CSCShmooPlot &CSCShmooPlot::operator=(const CSCShmooPlot &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}

