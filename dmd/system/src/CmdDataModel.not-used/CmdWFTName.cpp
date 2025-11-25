#include "CmdWFTName.h"
#include <string>
#include "CSCGenericException.h"
#include "CFatalException.h"

using namespace std;


CSCCmdWFTName::CSCCmdWFTName()
{
    m_strTimeName = "";
    m_strWftName  = "";
   
}

CSCCmdWFTName::~CSCCmdWFTName()
{
}
// marshal/unmarshal the attribute name has to be match, otherwise, 
// can not find the attribute.
void CSCCmdWFTName::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdWFTName::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCCmdResult::marshal(parent);
    parent->setAttribute(X("timeName"), X(m_strTimeName.c_str()));  
    parent->setAttribute(X("wftName"), X(m_strWftName.c_str()));
}
void CSCCmdWFTName::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdWFTName::marshal - Null pointer");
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
	    if (!strcmp(name, "timeName")){
                m_strTimeName = value;
        }
	    else if (!strcmp(name, "wftName")){
		        m_strWftName = value;
	    }
	    XMLString::release(&name);
	    XMLString::release(&value);
        }	
    }
}

void CSCCmdWFTName::copyData(const CSCCmdWFTName &inData)
{
    m_strTimeName = inData.m_strTimeName;
    m_strWftName  = inData.m_strWftName;
}


CSCCmdWFTName &CSCCmdWFTName::operator=(const CSCCmdWFTName &inData)
{
	if ( &inData != this ) {
		copyData(inData);
	}
	return *this;
}
