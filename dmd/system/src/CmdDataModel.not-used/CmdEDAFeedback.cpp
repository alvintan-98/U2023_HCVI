#include "CmdEDAFeedback.h"
#include <string>
#include "CSCGenericException.h"
#include "CFatalException.h"

using namespace std;


CSCCmdEDAFeedback::CSCCmdEDAFeedback()
{
    m_strXref = "";
    m_strChain  = "";
    m_uiCell    = 0;
  
}

CSCCmdEDAFeedback::~CSCCmdEDAFeedback()
{
}
// marshal/unmarshal the attribute name has to be match, otherwise, 
// can not find the attribute.
void CSCCmdEDAFeedback::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdEDAFeedback::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    CSCCmdResult::marshal(parent);
    
    char data[256];
    
	parent->setAttribute(X("EDATag"), X(m_strXref.c_str()));
        	
    parent->setAttribute(X("Chain"), X(m_strChain.c_str()));
    
    ltoStr(m_uiCell, data);
    parent->setAttribute(X("Cell"), X(data));
 
}
void CSCCmdEDAFeedback::unmarshal(DOMElement *parent)
{
    char *stopstr;
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdEDAFeedback::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCCmdResult::unmarshal(parent);
    // get <result> node.
    // traverse all attributes, get the data and set to m_<data>.
    if ( parent->hasAttributes()) {
	DOMNamedNodeMap *pAttributes = parent->getAttributes();
        int nSize = pAttributes->getLength();
	for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
	    // get attribute name
	    char *name = XMLString::transcode(pAttributeNode->getName());
	    char *value = XMLString::transcode(pAttributeNode->getValue());
	    if (!strcmp(name, "EDATag")){
                m_strXref = value;
        }
	    else if (!strcmp(name, "Chain")){
		        m_strChain = value;
	    }
	    else if ( !strcmp(name,"Cell")) {
	        m_uiCell = strtoul(value, &stopstr, 0);
	    }
	    XMLString::release(&name);
	    XMLString::release(&value);
        }	
    }
}

void CSCCmdEDAFeedback::copyData(const CSCCmdEDAFeedback &inData)
{
    m_strXref = inData.m_strXref;
    m_strChain  = inData.m_strChain;
    m_uiCell    = inData.m_uiCell;
  
}


CSCCmdEDAFeedback &CSCCmdEDAFeedback::operator=(const CSCCmdEDAFeedback &inData)
{
	if ( &inData != this ) {
		copyData(inData);
	}
	return *this;
}
