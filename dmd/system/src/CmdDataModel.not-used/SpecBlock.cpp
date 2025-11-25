#include <iostream>
#include <sstream>
#include <algorithm>
#include "CSCSpecExprException.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CSCShmooException.h"
#include "CFatalException.h"
#include "CWarningException.h"
#include "CmdNodeFactory.h"
#include "SpecBlock.h"
#include "CSCSTILUtils.h"
#include "serialization.h"
#include <cstring>


using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;

//##ModelId=41B0B07A00E9
string CSCSpecBlock::toString()
{
    ostringstream ostr;
    ostr<<"Spec Block:"<<m_name<<endl;
    ostr<<m_specCatCol->toString();
    m_buffer = ostr.str();
	return m_buffer;
}

//marshal the data into XML doc. 
//<SpecBlockCol>
//    < SpecBlock Name = 'Timing' >
//        <Category Name = 'tmode_slow'>
//              <Variable Name = "sp1"
//                        Expr = "100ns"
//                        Value = "100e-9">
//              <\variable>
//        <\Category>
//    </SpecBlock>
//<\SpecBlockCol>
       
//##ModelId=41B0B07A00EB
void CSCSpecBlock::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecBlock::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCCmdResult::marshal(elem);    
    DOMDocument *doc = elem->getOwnerDocument();

    if (!m_name.empty()) {
        elem->setAttribute(X("Name"), X(m_name.c_str()));
    }
    if ( m_global == false ) {
        elem->setAttribute(X("Global"), X("0"));
    }
    else {
        elem->setAttribute(X("Global"), X("1"));
    }
   
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    if ( m_specCatCol ) {
	    	std::string name = nodeFactory->getObjName(m_specCatCol->getObjType());
	    	DOMElement * subelem = doc->createElement(X(name.c_str()));
	    	elem->appendChild(subelem);
	    	m_specCatCol->marshal(subelem);
    }
}

//unmarshal the XML doc to set the spec block collection. 
//<SpecBlockCol>
//    < SpecBlock Name = 'Timing' >
//        <Category Name = 'tmode_slow'>
//              <Variable Name = "sp1"
//                        Expr = "100ns"
//                        Value = "100e-9">
//              <\variable>
//        <\Category>
//    </specBlock>
//<\SpecBlockCol>               
//##ModelId=41B0B07A00F5
void CSCSpecBlock::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecBlock::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Cmd Data Model");
        THROW_FORMAT(e);
    }

    CSCCmdResult::unmarshal(elem);

    DOMNamedNodeMap *pAttributes = elem->getAttributes();
    if ( pAttributes) {
        int nSize = pAttributes->getLength();
        for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
            // get attribute value. The order has to be right.
            char *name = XMLString::transcode(pAttributeNode->getName());
            char *value = XMLString::transcode(pAttributeNode->getValue());
            if ( !strcmp(name, "Name") ) {
                m_name = value;
            }
            else if ( !strcmp(name, "Global")) {
                m_global = static_cast<bool>(atoi(value));
            }
            XMLString::release(&name);
            XMLString::release(&value);
        }
    }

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
           CSCErrorCmdInvalidParamException e("CSCSpecBlock::umarshal-Invalid param");
           e.setFormattedMessage(e.getFormat(), "Spec Category Col:", name, "eXMLObjectType");
           THROW_FORMAT(e);
        }
		param->unmarshal((DOMElement *) subchild);
		
        setSpecCatCol((CSCSpecCatCol *)param);
        XMLString::release(&name);
    }
}

void CSCSpecBlock::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        writeStream(stream, m_name);
        writeStream(stream, m_global);
        if (m_specCatCol)
        {
            writeStream(stream, true);
            m_specCatCol->serialize(stream, true, pParam);
        }
        else
        {
            writeStream(stream, false);
        }
    }
    else
    {
        //clear();
        readStream(stream, m_name);
        readStream(stream, m_global);
        bool bSpecCatCol;
        readStream(stream, bSpecCatCol);
        if (bSpecCatCol)
        {
            if (m_specCatCol)
            {
                delete m_specCatCol;
            }
            m_specCatCol = new CSCSpecCatCol();
            m_specCatCol->serialize(stream, false, pParam);
        }
    }
}


//##ModelId=41B0B07A00FF
void CSCSpecBlock::append(CSCSpecCatCol *specCatCol)
{
    const map <string, CSCSpecCat *> &specCats = specCatCol->getSpecCats();
    map <string, CSCSpecCat *>::const_iterator pos;
    if ( (m_specCatCol->getSpecCats()).size() != specCats.size() ) {
        CSCErrorSpecConflicDefines e("CSCSpecBlock::append()");
        e.setFormattedMessage(e.getFormat(), m_name.c_str(), "spec blocks"); 
        THROW_FORMAT(e); 
    }

    for ( pos = specCats.begin(); pos != specCats.end(); ++pos) {
        if ( pos->second) {
            m_specCatCol->append(pos->second);
        }
    }
}


//##ModelId=41B0B07A013B
CSCSpecBlock::~CSCSpecBlock()
{
    clear();
}

void CSCSpecBlock::clear()
{
    if (m_specCatCol)
    {
        delete m_specCatCol;
        m_specCatCol = 0;
    }
}

//##ModelId=41B0B07A0144
void CSCSpecBlock::copyData(const CSCSpecBlock &inData)
{
    m_name = inData.getName();
	m_global = inData.isGlobal();
	m_lineNumber = inData.getLineNumber();
  
    CSCSpecCatCol *inCatCol = inData.getSpecCatCol();
    if ( inCatCol ) {
        CSCSpecCatCol *catCol = new CSCSpecCatCol;
        *catCol = *inCatCol;
        m_specCatCol = catCol;
    }
}


//##ModelId=41B0B07A00E0
CSCSpecBlock &CSCSpecBlock::operator=(const CSCSpecBlock &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}

std::string CSCSpecBlock::toSTILString()const
{
  ostringstream ostr;  
  
  if (isGlobal() == true) {
    ostr << "UserSpecGlobal ";
  } else {
    ostr << "Spec ";
  }
  
  ostr << CSC::STIL::quoteName(m_name) << " {" << endl;
  
  std::vector<CSC::DMD::CSCSpecValueType> userKeywords = m_specCatCol->toUserKeywords();
  std::vector<CSC::DMD::CSCSpecValueType> outVec;
  int i;
  int size = userKeywords.size();
  if (size ) {
    
    //std::vector<CSC::DMD::CSCSpecValueType>::iterator pos;
    std::vector<CSC::DMD::CSCSpecValueType>::iterator result;
    for ( i = 0; i < size; ++i) 
    {
      result = find(outVec.begin(), outVec.end(), userKeywords[i]);
      if ( result == outVec.end() )
      {
        outVec.push_back(userKeywords[i]);
      }
    }
  }
  
  size = outVec.size();
  if ( size) {  
    ostr << CSCCmdResult::m_tabSpace;
    ostr << "UserKeywords " << endl;
    for ( i = 0; i < size; ++i) 
    {
      std::string str; 
      switch(outVec[i]) 
      {
        case(SPEC_USER_SEARCH_START):
          str = "UserSearchStart";
          break;
        case(SPEC_USER_SEARCH_STOP):
          str = "UserSearchStop";
          break;
        case(SPEC_USER_SEARCH_RESOLUTION):
          str = "UserSearchResolution";
          break;
        case(SPEC_USER_SEARCH_METHOD):
          str = "UserSearchMethod";
          break;
        case(SPEC_USER_SHMOO_START):
          str = "UserShmooStart";
          break;
        case(SPEC_USER_SHMOO_STOP):
          str = "UserShmooStop";
          break;
        case(SPEC_USER_SHMOO_RESOLUTION):
          str = "UserShmooResolution";
          break;
        default:
          str = "";
          break;
      }
      ostr << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
      ostr << str << endl;
    }
    ostr << CSCCmdResult::m_tabSpace  << ";" << endl;
  }
  
  ostr << m_specCatCol->toSTILString();
  ostr <<  "}" << endl;

  std::string stilStr = ostr.str();
  return stilStr;
}

