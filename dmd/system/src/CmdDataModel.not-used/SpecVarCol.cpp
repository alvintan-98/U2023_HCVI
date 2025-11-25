#include <iostream>
#include "CmdNodeFactory.h"
#include "SpecVarCol.h"
#include "CSCGenericException.h"
#include "CSCShmooException.h"
#include "CSCSpecExprException.h"
#include <sstream>
#include "serialization.h"

using namespace std;
using namespace cscCmdData;
//for stdOut display.
//##ModelId=41B0ADC902A8
string CSCSpecVarCol::toString()
{
    ostringstream ostr;
    ostr<<"Spec Var Collection:"<<endl;
    map<string, CSCSpecVar *>::iterator pos;
    for ( pos = m_specVars.begin(); pos != m_specVars.end(); ++pos ) {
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

//##ModelId=41B0ADC902B1
void CSCSpecVarCol::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecVarCol::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCCmdResult::marshal(elem);    
    DOMDocument *doc = elem->getOwnerDocument();
   
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    map<string, CSCSpecVar *>::iterator pos;
    if ( !m_specVars.empty() ) {
		for ( pos = m_specVars.begin(); pos != m_specVars.end(); ++pos ) {
	   		CSCSpecVar specVar;
	    	std::string name = nodeFactory->getObjName(specVar.getObjType());
	    	DOMElement * subelem = doc->createElement(X(name.c_str()));
	    	elem->appendChild(subelem);
	    	(pos->second)->marshal(subelem);
		}
    }
}

//unmarshal the XML doc to set the spec block collection. 
//<SpecCatCol>
//        <Category Name = 'tmode_slow'>
//              <Variable Name = "sp1"
//                        Expr = "100ns"
//                        Value = "100e-9">
//              <\variable>
//        <\Category>
//<\SpecCatCol>               
//##ModelId=41B0ADC902BB
void CSCSpecVarCol::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecVarCol::unmarshal - Null pointer");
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
           CSCErrorCmdInvalidParamException e("CSCSpecVar::umarshal-Invalid param");
           e.setFormattedMessage(e.getFormat(), "Spec Varegory:", name, "eXMLObjectType");
           THROW_FORMAT(e);
        }
		param->unmarshal((DOMElement *) subchild);
		
        if ( addSpecVar((CSCSpecVar *)param) == false) {
            delete param;
        }
        XMLString::release(&name);
    }
}

void CSCSpecVarCol::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        mapIO<string, CSCSpecVar>::writeValueToRef(stream, m_specVars, pParam);
    }
    else
    {
        //clear();
        mapIO<string, CSCSpecVar>::readValueToRef(stream, m_specVars, pParam);
    }
}

//##ModelId=41B0ADC902C5
void CSCSpecVarCol::append(CSCSpecVar *specVar)
{
    map <string, CSCSpecVar *>::iterator pos;
    if ( (pos=m_specVars.find(specVar->getName())) != m_specVars.end()) {
        //find same one, check if match, if not, throw exception.
        if (pos->second->isMatch(specVar)== false) {
            // duplicate variable.
            CSCErrorDuplicateDefine e("CSCSpecVarCol::append()");
            e.setFormattedMessage(e.getFormat(), (specVar->getName()).c_str(), 
            ("Old Expr:"+pos->second->getExpr()+ "New Expr:"+specVar->getExpr()).c_str());
            THROW_FORMAT(e);
        }
    }
    else {
        // do not merge, just error out. We do not allow same category defines
        // in each block differently.
        CSCErrorSpecConflicDefines e("CSCSpecVarCol::append()"); 
        e.setFormattedMessage(e.getFormat(), specVar->getName().c_str(), "spec categories"); 
        THROW_FORMAT(e); 
    /*
        CSCSpecVar *newSpecVar = new CSCSpecVar;
        *newSpecVar = *specVar;
        addSpecVar(newSpecVar); */
    }
}


//##ModelId=41B0ADC902DA
CSCSpecVarCol::CSCSpecVarCol()
{
	m_specVars.clear();
}
                        
//##ModelId=41B0ADC9031F
CSCSpecVarCol::~CSCSpecVarCol()
{
    clear();
}

void CSCSpecVarCol::clear()
{
    removeAllSpecVars();
}


//##ModelId=41B0ADC902DB
bool CSCSpecVarCol::addSpecVar(CSCSpecVar *specVar)
{
    map<string, CSCSpecVar *>::iterator pos;
    if ( (pos = m_specVars.find(specVar->getName())) == m_specVars.end()) {
        m_specVars[specVar->getName()] = specVar;
        return true;
    }
    else {
        return false;
    }
}


//##ModelId=41B0ADC90333
void CSCSpecVarCol::removeAllSpecVars()
{
	map<string, CSCSpecVar *>::iterator pos;
	for ( pos = m_specVars.begin(); pos != m_specVars.end(); ++pos ) {
		delete (pos->second);
	}
	m_specVars.clear();
	return;
}

//##ModelId=41B0ADC90334
void CSCSpecVarCol::copyData(const CSCSpecVarCol &inData)
{
    map<string, CSCSpecVar *>::const_iterator pos;
    const map<string, CSCSpecVar *> &specVars = inData.getSpecVars();
    CSCSpecVar * specVar;
    m_specVars.clear();
    for ( pos = specVars.begin(); pos != specVars.end(); ++pos ) {
        specVar = new CSCSpecVar;
        *specVar = *(pos->second);
        addSpecVar(specVar);
    }
}


//##ModelId=41B0ADC902A6
CSCSpecVarCol &CSCSpecVarCol::operator=(const CSCSpecVarCol &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}


std::string CSCSpecVarCol::toSTILString()const
{
  ostringstream ostr;
  
  for (unsigned int order = 0; order < m_specVars.size(); order++ ) 
  {
    map <std::string, CSCSpecVar *>::const_iterator pos;

    for ( pos = m_specVars.begin(); pos != m_specVars.end(); ++pos ) {
      unsigned int tmpOrder = (pos->second)->getStilOrder();
      if ( tmpOrder == order ) {
        std::string stilStr = (pos->second)->toSTILString();
        ostr << stilStr;
        }
    }
  }
  
  std::string stilStr = ostr.str();
  return stilStr;
}


std::vector<CSC::DMD::CSCSpecValueType> CSCSpecVarCol::toUserKeywords() const
{
  ostringstream ostr;
  std::vector<CSC::DMD::CSCSpecValueType> userKeywords;
  
  for (unsigned int order = 0; order < m_specVars.size(); order++ ) 
  {
    map <std::string, CSCSpecVar *>::const_iterator pos;

    for ( pos = m_specVars.begin(); pos != m_specVars.end(); ++pos ) 
    {
      unsigned int tmpOrder = (pos->second)->getStilOrder();
      if ( tmpOrder == order ) {
        std::vector<CSC::DMD::CSCSpecValueType> vec = (pos->second)->toUserKeywords();
        int size = vec.size();
        if ( size )
        {
          for ( int i = 0; i < size; ++i)
          {
            userKeywords.push_back(vec[i]);  
          }
        }
      }
    }
  }
  
  return userKeywords;

}


