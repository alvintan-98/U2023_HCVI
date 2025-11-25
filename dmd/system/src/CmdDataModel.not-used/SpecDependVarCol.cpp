#include <iostream>
#include "CmdNodeFactory.h"
#include "SpecDependVarCol.h"
#include "CSCGenericException.h"
#include "CSCShmooException.h"
#include "CFatalException.h"
#include "CWarningException.h"
#include "CSCSpecExprException.h"
#include <sstream>

using namespace std;
using namespace cscCmdData;
//for stdOut display.
string CSCSpecDependVarCol::toString()
{
    ostringstream ostr;
    ostr<<"Spec Depend Var Collection:"<<endl;
    vector<CSCSpecDependVar *>::iterator pos;
    for ( pos = m_specVars.begin(); pos != m_specVars.end(); ++pos ) {
        ostr<<(*pos)->toString()<<endl;
    }
    m_buffer = ostr.str();
	return m_buffer;
}

//marshal the data into XML doc. 
//<SpecDependVarCol>
//        <SpecDependVar  Name = 'sp1'
//                        Categpry = 'tmode_slow'>
//        <\SpecDependVar>
//<\SpecDependVarCol>       
void CSCSpecDependVarCol::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecDependVarCol::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCCmdResult::marshal(elem);    
    DOMDocument *doc = elem->getOwnerDocument();
   
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    vector<CSCSpecDependVar *>::iterator pos;
    if ( !m_specVars.empty() ) {
		for ( pos = m_specVars.begin(); pos != m_specVars.end(); ++pos ) {
	   		CSCSpecDependVar specVar;
	    	std::string name = nodeFactory->getObjName(specVar.getObjType());
	    	DOMElement * subelem = doc->createElement(X(name.c_str()));
	    	elem->appendChild(subelem);
	    	(*pos)->marshal(subelem);
		}
    }
}

//unmarshal the XML doc to set the spec block collection. 
void CSCSpecDependVarCol::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecDependVarCol::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Cmd Data Model");
        THROW_FORMAT(e);
    }

    CSCCmdResult::unmarshal(elem);
    DOMNode *subchild;
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    for (subchild = elem->getFirstChild(); subchild != 0; subchild=subchild->getNextSibling()){
    // skip empty text node.
        if ( subchild->getNodeType() == DOMNode::TEXT_NODE ) {
            continue;
        }
        char * name = XMLString::transcode(((DOMElement *)subchild)->getTagName());
        CSCCmdResult *param = nodeFactory->getObject(name);
        if ( param == 0 ) {
           CSCErrorCmdInvalidParamException e("CSCSpecDependVar::umarshal-Invalid param");
           e.setFormattedMessage(e.getFormat(), "Spec Depend var:", name, "eXMLObjectType");
           THROW_FORMAT(e);
        }
		param->unmarshal((DOMElement *) subchild);
		
        m_specVars.push_back((CSCSpecDependVar *)param);
        
        XMLString::release(&name);
    }
}


CSCSpecDependVarCol::CSCSpecDependVarCol()
{
	m_specVars.clear();
}
                        
CSCSpecDependVarCol::~CSCSpecDependVarCol()
{
    vector<CSCSpecDependVar *>::iterator pos;
    for ( pos = m_specVars.begin(); pos != m_specVars.end(); ++pos) {
	    if (*pos) {
		    delete(*pos);
	    }
    }
    m_specVars.clear();
}

void CSCSpecDependVarCol::copyData(const CSCSpecDependVarCol &inData)
{
    vector<CSCSpecDependVar *>::iterator pos;
    vector<CSCSpecDependVar *> specVars = inData.getSpecDependVars();
    CSCSpecDependVar * specVar;
    m_specVars.clear();
    for ( pos = specVars.begin(); pos != specVars.end(); ++pos ) {
        specVar = new CSCSpecDependVar;
        *specVar = *(*pos);
        m_specVars.push_back(specVar);
    }
}


CSCSpecDependVarCol &CSCSpecDependVarCol::operator=(const CSCSpecDependVarCol &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}
