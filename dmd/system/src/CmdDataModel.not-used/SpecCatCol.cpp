#include <iostream>
#include "CmdNodeFactory.h"
#include "SpecCatCol.h"
#include "CSCGenericException.h"
#include "CSCSpecExprException.h"
#include <sstream>
#include "serialization.h"
#include <cstring>


using namespace std;
using namespace cscCmdData;
//for stdOut display.
//##ModelId=41B0ADC90025
string CSCSpecCatCol::toString()
{
    ostringstream ostr;
    ostr<<"Spec Category Collection:"<<endl;
    map <string, CSCSpecCat *>::iterator pos;
    for ( pos = m_specCats.begin(); pos != m_specCats.end(); ++pos ) {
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

//##ModelId=41B0ADC90027
void CSCSpecCatCol::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecCatCol::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCCmdResult::marshal(elem);    
    DOMDocument *doc = elem->getOwnerDocument();
   
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    map<string, CSCSpecCat *>::iterator pos;
    if ( !m_specCats.empty() ) {
		for ( pos = m_specCats.begin(); pos != m_specCats.end(); ++pos ) {
	   		CSCSpecCat specCat;
	    	std::string name = nodeFactory->getObjName(specCat.getObjType());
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
//##ModelId=41B0ADC90031
void CSCSpecCatCol::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecCatCol::unmarshal - Null pointer");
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
           CSCErrorCmdInvalidParamException e("CSCSpecCat::umarshal-Invalid param");
           e.setFormattedMessage(e.getFormat(), "Spec Category:", name, "eXMLObjectType");
           THROW_FORMAT(e);
        }
		param->unmarshal((DOMElement *) subchild);
		
        if ( addSpecCat((CSCSpecCat *)param) == false ) {
            append((CSCSpecCat *)param);
            delete param;
        }
        XMLString::release(&name);
    }
}

void CSCSpecCatCol::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        mapIO<string, CSCSpecCat>::writeValueToRef(stream, m_specCats, pParam);
    }
    else
    {
        //clear();
        mapIO<string, CSCSpecCat>::readValueToRef(stream, m_specCats, pParam);
    }
}

//##ModelId=41B0ADC9003B
void CSCSpecCatCol::append(CSCSpecCat *specCat)
{
    map <string, CSCSpecCat *>::iterator pos;
    if ( (pos = m_specCats.find(specCat->getName())) != m_specCats.end()) {
        // find same one. append it.
        pos->second->append(specCat->getSpecVarCol());
    }
    else {
        // do not merge, just error out. We do not allow same category defines 
        // in each block differently. 
        CSCErrorSpecConflicDefines e("CSCSpeccatCol::append()"); 
        e.setFormattedMessage(e.getFormat(), specCat->getName().c_str(), "spec blocks"); 
        THROW_FORMAT(e); 
    #if 0
        // new one, add it in.
        CSCSpecCat *newCat = new CSCSpecCat;
        *newCat = *specCat;
        addSpecCat(newCat);
    #endif
    }
}


//##ModelId=41B0ADC9004F
CSCSpecCatCol::CSCSpecCatCol()
{
	m_specCats.clear();
}
                        
//##ModelId=41B0ADC9006B
CSCSpecCatCol::~CSCSpecCatCol()
{
    clear();
}

void CSCSpecCatCol::clear()
{
    removeAllSpecCats();
}

//##ModelId=41B0ADC90050
bool CSCSpecCatCol::addSpecCat(CSCSpecCat *specCat)
{
    map<string, CSCSpecCat *>::iterator pos;
    if ( (pos = m_specCats.find(specCat->getName())) == m_specCats.end())  {
        m_specCats[specCat->getName()] = specCat;
        return true;
    }
    return false;
}


//##ModelId=41B0ADC9007F
void CSCSpecCatCol::removeAllSpecCats()
{
	map<string, CSCSpecCat *>::iterator pos;
	for ( pos = m_specCats.begin(); pos != m_specCats.end(); ++pos ) {
		delete (pos->second);
	}
	m_specCats.clear();
	return;
}

//##ModelId=41B0ADC90080
void CSCSpecCatCol::copyData(const CSCSpecCatCol &inData)
{
    map<string, CSCSpecCat *>::const_iterator pos;
    const map <string, CSCSpecCat *> &specCats = inData.getSpecCats();
    CSCSpecCat * specCat;
    m_specCats.clear();
    for ( pos = specCats.begin(); pos != specCats.end(); ++pos ) {
        specCat = new CSCSpecCat;
        *specCat = *(pos->second);
        addSpecCat(specCat);
    }
}


//##ModelId=41B0ADC9001B
CSCSpecCatCol &CSCSpecCatCol::operator=(const CSCSpecCatCol &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}

std::string CSCSpecCatCol::toSTILString()const
{
  ostringstream ostr;
  for (map<std::string, CSCSpecCat *>::const_iterator  pos =
    m_specCats.begin(); pos != m_specCats.end(); ++pos) {
    if (pos != m_specCats.begin()) {
      ostr << endl;
    }
        ostr << pos->second->toSTILString();
  }

  std::string stilStr = ostr.str();
  return stilStr;
}

std::vector<CSC::DMD::CSCSpecValueType> CSCSpecCatCol::toUserKeywords() const
{
  std::vector<CSC::DMD::CSCSpecValueType> userKeywords;
  for (map<std::string, CSCSpecCat *>::const_iterator  pos =
    m_specCats.begin(); pos != m_specCats.end(); ++pos) 
  {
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
  return userKeywords;
}


