#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "ShmooParamSpec.h"
#include "CscDmdApi.h"

using namespace std;
using namespace CSC::DMD;

//put command name in XML doc.
//<ShmooSetup>
//    <Setup Name = 'mySetup' >
//        <Xparam name = 'SpecParam' Start = '100ns' Stop = '200ns' resolution = '10ns'>
//            <Spec Category = 'tmode' Variable = 'sp' VariableValue = "10">
//        <\Xparam>
//    <\Setup>
//</ShmooSetup>        
void CSCShmooParamSpec::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooSetup::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCShmooParamData::marshal(elem); 
    if ( !m_catName.empty()) {
	elem->setAttribute(X("Category"), X(m_catName.c_str()));
    }
    if ( !m_varName.empty()) {
        elem->setAttribute(X("Variable"), X(m_varName.c_str()));
    }

	char data[256];
	ftoStr(m_varVal, data);
    elem->setAttribute(X("VariableValue"), X(data));
}

//unmarshal the XML doc to set the command name. 
void CSCShmooParamSpec::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCShmooSetup::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
#if 0
    DOMElement *parent;
    if ( parent = ((DOMElement *)(elem->getParentNode()))) {
        CSCShmooParamData::unmarshal(parent);
    }
#endif
    CSCShmooParamData::unmarshal(elem);
    // parent is the root element.
    char *name;
    DOMNamedNodeMap *pAttributes = elem->getAttributes();
    if ( pAttributes) {
        int nSize = pAttributes->getLength();
        for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
	    if ( pAttributeNode ) {
	        char *attrName = XMLString::transcode(pAttributeNode ->getName());
                if (!strcmp(attrName, "Category")) {
			// DCSpec = 'myDC'
                    name = XMLString::transcode(pAttributeNode->getValue());
                    m_catName = name;
                }
		else if ( !strcmp(attrName, "Variable")) {
			name = XMLString::transcode(pAttributeNode->getValue());
			m_varName = name;
		}
				else if ( !strcmp(attrName, "VariableValue")) {
					char *value = XMLString::transcode(pAttributeNode->getValue());
					m_varVal = strtod(value, 0);
                    XMLString::release(&value);
				}
                XMLString::release(&name);
                XMLString::release(&attrName);
	    }
        }
    }
}

void CSCShmooParamSpec::copyData(const CSCShmooParamSpec &inData)
{
    CSCShmooParamData::copyData(inData);
    m_varName = inData.getVarName();
    m_catName = inData.getCatName();
	m_varVal = inData.getVarVal();
}


CSCShmooParamSpec &CSCShmooParamSpec::operator=(const CSCShmooParamSpec &inData)
{
    if ( &inData != this ) {
       copyData(inData);
    }
    return *this;
}

CSCShmooParamSpec::CSCShmooParamSpec()
{
	m_catName.clear();
        m_varName.clear();

	m_varVal = UNUSED_DOUBLE;
}



