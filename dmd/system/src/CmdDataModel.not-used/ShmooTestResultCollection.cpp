#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "ShmooTestResultCollection.h"
#include "CmdNodeFactory.h"

using namespace std;

//put command name in XML doc.
//<ShmooTestResultCollection>
//    <Result X = '12' Y = '3' Status = 'PASS' \>
//</ShmooTestResultCollection>        
//##ModelId=40649D0C0180
void CSCShmooTestResultCollection::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooTestResultCollection::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    DOMDocument *doc = parent->getOwnerDocument();
	if ( !m_signalName.empty() ) {
		parent->setAttribute(X("Signal"), X(m_signalName.c_str()));
	}
	char data[256];
	ltoStr(m_width, data);
	parent->setAttribute(X("Width"), X(data));
	ltoStr(m_height, data);
	parent->setAttribute(X("Height"), X(data));
    for ( int i = 0; i < m_height; i++) {
	    for ( int j = 0; j <m_width; j++) {
		if ( m_results[i][j] == 0 ) {
		    // empty. no data filled.
		    continue;
		}
                DOMElement *rsltElem = doc->createElementNS(X("csc"), X("ShmooData"));
                m_results[i][j]->marshal(rsltElem);
                parent->appendChild(rsltElem);
	    }
    }
}

//unmarshal the XML doc to set the command name. 
// <ShmooTestResultCollection>
//    <Result X = '12' Y = '3' Status = 'PASS' \>
// <\ShmooTestResultCollection>                 
//##ModelId=40649D0C018A
void CSCShmooTestResultCollection::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooTestResultCollection::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
	DOMNamedNodeMap *pAttributes = parent->getAttributes();
	int nSize = pAttributes->getLength();
	for(int i=0;i<nSize;++i) {
	    DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
	    // get attribute name
	    char *name = XMLString::transcode(pAttributeNode->getName());
		char *value = XMLString::transcode(pAttributeNode->getValue());
		if ( !strcmp(name, "Signal")) {
			m_signalName = value;
		}
		else if ( !strcmp(name, "Width") ) {
				m_width = atoi(value);
		}
		else if ( !strcmp(name, "Height")) {
				m_height = atoi(value);
		}
		XMLString::release(&name);
        XMLString::release(&value);
	}
	reserve(m_height, m_width );
    for (DOMNode *child = parent->getFirstChild(); child != 0; child=child->getNextSibling()){
	    // it can have multiple Xparam and Yparam.
	    // skip empty text node.
	    if ( child->getNodeType() == DOMNode::TEXT_NODE ) {
	        continue;
	    }
	    char * name = XMLString::transcode(((DOMElement *)child)->getTagName());
	    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	    CSCCmdResult *result = nodeFactory->getObject(name);
	    result->unmarshal((DOMElement *)child);
	    int x = ((CSCShmooTestResult*)result)->getX();
	    int y = ((CSCShmooTestResult*)result)->getY();
	    m_results[y][x] = (CSCShmooTestResult*)result;
	    XMLString::release(&name);
    }
}

//##ModelId=40649D0C01B3
CSCShmooTestResultCollection::CSCShmooTestResultCollection()
{
	m_width = m_height = 0;
}


//##ModelId=407CA1A30231
void CSCShmooTestResultCollection::reserve(int height, int width)
{
	m_results.reserve(height, width);
	m_width = width;
	m_height = height;
}

//##ModelId=40649D0C01B4
CSCShmooTestResultCollection::~CSCShmooTestResultCollection()
{
	m_results.clear(true);
}


void CSCShmooTestResultCollection::copyData(const CSCShmooTestResultCollection &inData)
{
	m_width = inData.getWidth();
	m_height = inData.getHeight();
	CSCDynamicArray2D <CSCShmooTestResult *> inResult = inData.getShmooTestResults();
	reserve(m_height, m_width );
	for (int i = 0; i < m_height; i++) {
		for (int j = 0; j < m_width; j++) {
			if ( inResult[i][j] ) {
				CSCShmooTestResult *result = new CSCShmooTestResult;
				*result = *(inResult[i][j]);
				m_results[i][j]= result;
			}
			else {
				m_results[i][j]= 0;
			}
		}
	}
}


CSCShmooTestResultCollection &CSCShmooTestResultCollection::operator=(const CSCShmooTestResultCollection &inData)
{
	if ( &inData != this ) {
            copyData(inData);
        }
        return *this;
}
