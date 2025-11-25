#include <iostream>
#include "CmdNodeFactory.h"
#include "SpecValTypeCol.h"
#include "CSCGenericException.h"
#include "CSCShmooException.h"
#include "CSCSpecExprException.h"
#include <sstream>
#include "serialization.h"

using namespace std;
using namespace cscCmdData;
//for stdOut display.
string CSCSpecValTypeCol::toString()
{
    ostringstream ostr;
    ostr<<"Spec ValType Collection:"<<endl;
    map<string, CSCSpecValType *>::iterator pos;
    for ( pos = m_specValTypes.begin(); pos != m_specValTypes.end(); ++pos ) {
        ostr<<(pos->second)->toString()<<endl;
    }
    m_buffer = ostr.str();
	return m_buffer;
}

//marshal the data into XML doc. 
//<SpecCatCol>
//        <Category Name = 'tmode_slow'>
//              <Variable Name = "sp1"
//                        Expr = "100ns"
//                        Value = "100e-9">
//              <\variable>
//        <\Category>
//<\SpecCatCol>       

void CSCSpecValTypeCol::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecValTypeCol::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Cmd Data Model");
        THROW_FORMAT(e);
    }
    CSCCmdResult::marshal(elem);    
    DOMDocument *doc = elem->getOwnerDocument();
   
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    map<string, CSCSpecValType *>::iterator pos;
    if ( !m_specValTypes.empty() ) {
		for ( pos = m_specValTypes.begin(); pos != m_specValTypes.end(); ++pos ) {
	   		CSCSpecValType specValType;
	    	std::string name = nodeFactory->getObjName(specValType.getObjType());
	    	DOMElement * subelem = doc->createElement(X(name.c_str()));
	    	elem->appendChild(subelem);
	    	(pos->second)->marshal(subelem);
		}
    }
}

//unmarshal the XML doc to set the spec block collection. 
//<SpecSelectorCol>
//        <Selector Name = 'tmode_slow'>
//              <Variable Name = "sp1"
//                        Type = "SPEC_TYP"
//              <\variable>
//        <\Selector>
//<\SpecSelectorCol>               
void CSCSpecValTypeCol::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecValTypeCol::unmarshal - Null pointer");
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
           CSCErrorCmdInvalidParamException e("CSCSpecValType::umarshal-Invalid param");
           e.setFormattedMessage(e.getFormat(), "Spec ValType:", name, "eXMLObjectType");
           THROW_FORMAT(e);
        }
		param->unmarshal((DOMElement *) subchild);
		
        if ( addSpecValType((CSCSpecValType *)param) == false) {
            delete param;
        }
        XMLString::release(&name);
    }
}

void CSCSpecValTypeCol::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        mapIO<std::string, CSCSpecValType>::writeValueToRef(stream, m_specValTypes, pParam);
    }
    else
    {
        //clear();
        mapIO<std::string, CSCSpecValType>::readValueToRef(stream, m_specValTypes, pParam);
    }
}

void CSCSpecValTypeCol::append(CSCSpecValType *specValType)
{
    map <string, CSCSpecValType *>::iterator pos;
    
    if ( (pos=m_specValTypes.find(specValType->getName())) != m_specValTypes.end()) {
        //find same one, check if match, if not, throw exception.
        if (pos->second->isMatch(specValType)== false) {
            char oldType[256], newType[256];
            ltoStr(pos->second->getValType(), oldType);
            ltoStr(specValType->getValType(), newType);
            string data("Old Type");
            data = data + oldType+ "New Type:"+newType;
            // duplicate variable.
            CSCErrorDuplicateDefine e("CSCSpecValTypeCol::append()");
            e.setFormattedMessage(e.getFormat(), (specValType->getName()).c_str(), data.c_str());
            THROW_FORMAT(e);
        }
    }
    else {
        CSCSpecValType *newSpecValType = new CSCSpecValType;
        *newSpecValType = *specValType;
        addSpecValType(newSpecValType);
    }
}


CSCSpecValTypeCol::CSCSpecValTypeCol()
{
	m_specValTypes.clear();
}
                        
CSCSpecValTypeCol::~CSCSpecValTypeCol()
{
    clear();
}

void CSCSpecValTypeCol::clear()
{
    map<string, CSCSpecValType *>::iterator pos;
    for ( pos = m_specValTypes.begin(); pos != m_specValTypes.end(); ++pos) {
	    if ( pos->second) {
		    delete(pos->second);
	    }
    }
    m_specValTypes.clear();
}


bool CSCSpecValTypeCol::addSpecValType(CSCSpecValType *specValType)
{
    map<string, CSCSpecValType *>::iterator pos;
    if ( (pos = m_specValTypes.find(specValType->getName())) == m_specValTypes.end()) {
        m_specValTypes[specValType->getName()] = specValType;
        return true;
    }
    else {
        return false;
    }
}


void CSCSpecValTypeCol::copyData(const CSCSpecValTypeCol &inData)
{
    map<string, CSCSpecValType *>::const_iterator pos;
    const map<string, CSCSpecValType *> &specValTypes = inData.getSpecValTypes();
    CSCSpecValType * specValType;
    m_specValTypes.clear();
    for ( pos = specValTypes.begin(); pos != specValTypes.end(); ++pos ) {
        specValType = new CSCSpecValType;
        *specValType = *(pos->second);
        addSpecValType(specValType);
    }
}


CSCSpecValTypeCol &CSCSpecValTypeCol::operator=(const CSCSpecValTypeCol &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}

std::string CSCSpecValTypeCol::toSTILString()const
{
	ostringstream ostr;

	map<string, CSCSpecValType *>::const_iterator pos;
	for ( pos = m_specValTypes.begin(); pos != m_specValTypes.end(); ++pos ) {
		ostr<<(pos->second)->toSTILString()<<endl;
	}

 	std::string stilStr = ostr.str();
	return stilStr;
}

