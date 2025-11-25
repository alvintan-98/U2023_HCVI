#include <iostream>
#include <sstream>
#include "CSCShmooException.h"
#include "CmdNodeFactory.h"
#include "SpecVar.h"
#include "CSCGenericException.h"
#include "CSCSTILUtils.h"
#include "serialization.h"

using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;

//##ModelId=41B0ADC9013D
string CSCSpecVar::toString()
{
    ostringstream ostr;
    ostr<<"Spec Var:"<<m_name<<"="<<m_expr<<endl;
    ostr<<"\tMin:"<<m_minExpr<<endl;
    ostr<<"\tMax:"<<m_maxExpr<<endl;
    ostr<<"\tTyp:"<<m_typExpr<<endl;
    ostr<<"\tStilOrder:"<<m_stilOrder<<endl;
    m_buffer = ostr.str();
    return m_buffer;
}

//marshal the data into XML doc. 
//<SpecVarCol>
//    < SpecVar Name = 'Timing' >
//        <Category Name = 'tmode_slow'>
//              <Variable Name = "sp1"
//                        Expr = "100ns"
//                        Value = "100e-9">
//              <\variable>
//        <\Category>
//    </SpecVar>
//<\SpecVarCol>
       
//##ModelId=41B0ADC9013F
void CSCSpecVar::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecVar::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "CmdDataModel");
        THROW_FORMAT(e);
    }
   // CSCCmdResult::marshal(elem);    

	char data[256];

    if (!m_name.empty()) {
        elem->setAttribute(X("Name"), X(m_name.c_str()));
    }
    if (m_type.empty() == false) {
        elem->setAttribute(X("Type"), X(m_type.c_str()));
    }
    
	if (m_selectorName.empty() == false) {
        elem->setAttribute(X("selectorName"), X(m_selectorName.c_str()));
    }
	ftoStr(m_valType, data);
    elem->setAttribute(X("valType"), X(data));

    if (!m_minExpr.empty()) {
        elem->setAttribute(X("MinExpr"), X(m_minExpr.c_str()));
    }
    if (!m_maxExpr.empty()) {
        elem->setAttribute(X("MaxExpr"), X(m_maxExpr.c_str()));
    }
    if (!m_typExpr.empty()) {
        elem->setAttribute(X("TypExpr"), X(m_typExpr.c_str()));
    }
    if (!m_measExpr.empty()) {
        elem->setAttribute(X("MeasExpr"), X(m_measExpr.c_str()));
    }
    if (!m_expr.empty()) {
        elem->setAttribute(X("Expr"), X(m_expr.c_str()));
    }
    if ( !m_block.empty()) {
        elem->setAttribute(X("SpecBlock"), X(m_block.c_str()));
    }
    if ( !m_cat.empty()) {
        elem->setAttribute(X("Category"), X(m_cat.c_str()));
    }

    ftoStr(m_srchStart, data);
    elem->setAttribute(X("SearchStart"), X(data));
    ftoStr(m_srchStop, data);
    elem->setAttribute(X("SearchStop"), X(data));
    ftoStr(m_srchResolution, data);
    elem->setAttribute(X("SearchResolution"), X(data));
    ltoStr(m_srchMethod, data);
    elem->setAttribute(X("SearchMethod"), X(data));
    ftoStr(m_shmooStart, data);
    elem->setAttribute(X("ShmooStart"), X(data));
    ftoStr(m_shmooStop, data);
    elem->setAttribute(X("ShmooStop"), X(data));
    ftoStr(m_shmooResolution, data);
    elem->setAttribute(X("ShmooResolution"), X(data));
    ltoStr(m_stilOrder, data);
    elem->setAttribute(X("StilOrder"), X(data));

    if ( !m_srchStartExpr.empty()) {
        elem->setAttribute(X("SearchStartExpr"), X(m_srchStartExpr.c_str()));
    }
    if ( !m_srchStopExpr.empty()) { 
        elem->setAttribute(X("SearchStopExpr"), X(m_srchStopExpr.c_str())); 
    }
    if ( !m_srchResolutionExpr.empty()) {
        elem->setAttribute(X("SearchResolutionExpr"), X(m_srchResolutionExpr.c_str()));
    }
    if ( !m_shmooStartExpr.empty()) { 
        elem->setAttribute(X("ShmooStartExpr"), X(m_shmooStartExpr.c_str()));
    } 
    if ( !m_shmooStopExpr.empty()) { 
        elem->setAttribute(X("ShmooStopExpr"), X(m_shmooStopExpr.c_str())); 
    } 
    if ( !m_shmooResolutionExpr.empty()) { 
        elem->setAttribute(X("ShmooResolutionExpr"), X(m_shmooResolutionExpr.c_str())); 
    }
    ltoStr(m_srchStep, data);
    elem->setAttribute(X("srchStep"), X(data));

    ltoStr(m_shmooStep, data);
    elem->setAttribute(X("shmooStep"), X(data));

    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    DOMDocument *doc = elem->getOwnerDocument();
    if ( m_typValue ) {
        std::string name = nodeFactory->getObjName(m_typValue->getObjType());
        DOMElement * subelem = doc->createElement(X(name.c_str()));
        elem->appendChild(subelem);
        m_typValue->setValueType(cscCmdData::CSC_SPEC_TYP);
        m_typValue->marshal(subelem);
    }
    if ( m_minValue ) {
        std::string name = nodeFactory->getObjName(m_minValue->getObjType());
        DOMElement * subelem = doc->createElement(X(name.c_str()));
        elem->appendChild(subelem);
        m_minValue->setValueType(cscCmdData::CSC_SPEC_MIN);
        m_minValue->marshal(subelem);
    }
    if ( m_maxValue ) {
        std::string name = nodeFactory->getObjName(m_maxValue->getObjType());
        DOMElement * subelem = doc->createElement(X(name.c_str()));
        elem->appendChild(subelem);
        m_maxValue->setValueType(cscCmdData::CSC_SPEC_MAX);
        m_maxValue->marshal(subelem);
    }
    if ( m_measValue ) {
        std::string name = nodeFactory->getObjName(m_measValue->getObjType());
        DOMElement * subelem = doc->createElement(X(name.c_str()));
        elem->appendChild(subelem);
		m_measValue->setValueType(cscCmdData::CSC_SPEC_MEAS);
        m_measValue->marshal(subelem);
    }
}

//unmarshal the XML doc to set the spec block collection. 
//<SpecVarCol>
//    < SpecVar Name = 'Timing' >
//        <Category Name = 'tmode_slow'>
//              <Variable Name = "sp1"
//                        Expr = "100ns"
//                        Value = "100e-9">
//              <\variable>
//        <\Category>
//    </specBlock>
//<\SpecVarCol>               
//##ModelId=41B0ADC90149
void CSCSpecVar::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecVar::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Cmd Data Model");
        THROW_FORMAT(e);
    }

  //  CSCCmdResult::unmarshal(elem);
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
            } else if (strcmp(name, "Type") == 0) {
                m_type = value;
            }else if (strcmp(name, "selectorName") == 0) {
                m_selectorName = value;
            }else if (strcmp(name, "valType") == 0) {
                m_valType = (CSC::DMD::CSCSpecValueType)atoi(value);
            }
            else if ( !strcmp(name, "SpecBlock")) {
                m_block = value;
            }
            else if ( !strcmp(name, "Category")) {
                m_cat = value;
            }
            else if ( !strcmp(name, "Expr")) {
                m_expr = value;
            }
            else if ( !strcmp(name, "MinExpr")) {
                m_minExpr = value;
            }
            else if ( !strcmp(name, "MaxExpr")) {
                m_maxExpr = value;
            }
            else if ( !strcmp(name, "TypExpr")) {
                m_typExpr = value;
            }
            else if ( !strcmp(name, "MeasExpr")) {
                m_measExpr = value;
            }
            else if ( !strcmp(name, "SearchStart") ) {
                m_srchStart = strtod(value, 0);
            }
            else if ( !strcmp(name, "SearchStop") ) {
                m_srchStop = strtod(value, 0);
            }
            else if ( !strcmp(name, "SearchResolution") ) {
                m_srchResolution = strtod(value, 0);
            }
            else if ( !strcmp(name, "SearchMethod")) {
                m_srchMethod = static_cast<CSCSearchMethod>(atoi(value));
            }
            else if ( !strcmp(name, "ShmooStart") ) {
                m_shmooStart = strtod(value, 0);
            }
            else if ( !strcmp(name, "ShmooStop") ) {
                m_shmooStop = strtod(value, 0);
            }
            else if ( !strcmp(name, "ShmooResolution") ) {
                m_shmooResolution = strtod(value, 0);
            }
            else if ( !strcmp(name, "StilOrder")) {
                m_stilOrder = atoi(value);
            }
            else if ( !strcmp(name, "SearchStartExpr") ) {
                m_srchStartExpr = value;
            }
            else if ( !strcmp(name, "SearchStopExpr") ) {
                m_srchStopExpr = value;
            }
            else if ( !strcmp(name, "SearchResolutionExpr") ) {
                m_srchResolutionExpr = value;
            }
            else if ( !strcmp(name, "ShmooStartExpr") ) {
                m_shmooStartExpr = value;
            }
            else if ( !strcmp(name, "ShmooStopExpr") ) {
                m_shmooStopExpr = value;
            }
            else if ( !strcmp(name, "ShmooResolutionExpr") ) {
                m_shmooResolutionExpr = value;
            }
            else if ( !strcmp(name, "srchStep") ) {
                m_srchStep = (unsigned int)atoi(value);
            }
            else if ( !strcmp(name, "shmooStep") ) {
                m_shmooStep = (unsigned int)atoi(value);
            }
            XMLString::release(&name);
            XMLString::release(&value);
        }
    }
    // this is for value map <site, value>
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    DOMNode *subchild;
    for (subchild = elem->getFirstChild(); subchild != 0;
        subchild=subchild->getNextSibling()){
        // skip empty text node.
        if ( subchild->getNodeType() == DOMNode::TEXT_NODE) {
            continue;
        }
        DOMElement *subelem = (DOMElement *)subchild; 
        CSCCmdResult *param;
        char * name = XMLString::transcode(subelem->getTagName());
        param = nodeFactory->getObject(name);
        if ( param == 0 ) {
            CSCErrorCmdInvalidParamException e("CSCSpecDependVar::umarshal-Invalid param"); 
            e.setFormattedMessage(e.getFormat(), "Spec Depend Var:", name,"eXMLObjectType"); 
            THROW_FORMAT(e); 
        } 
        param->unmarshal(subelem);
        cscCmdData::eValueSiteMapType type = static_cast<CSCCmdValueSiteMap*>(param)->getValueType();
        switch (type ) {
        case cscCmdData::CSC_SPEC_MIN:
            m_minValue = (CSCCmdValueSiteMap*)param;
            break;
        case cscCmdData::CSC_SPEC_TYP:
        default:
            m_typValue = (CSCCmdValueSiteMap*)param;
            break;
        case cscCmdData::CSC_SPEC_MAX:
            m_maxValue = (CSCCmdValueSiteMap*)param;
            break;
        case cscCmdData::CSC_SPEC_MEAS:
            m_measValue = (CSCCmdValueSiteMap*)param;
            break;
        }
        XMLString::release(&name);
    }
}

void CSCSpecVar::serialize(iostream& stream, bool bSave, void* pParam)
{
    #define SAVE_VALUE(value) \
        if (value) \
        { \
            writeStream(stream, true); \
            value->serialize(stream, bSave, pParam); \
        } \
        else \
        { \
            writeStream(stream, false); \
        }

    #define LOAD_VALUE(value) \
    { \
        bool bValue; \
        readStream(stream, bValue); \
        if (bValue) \
        { \
            value = new CSCCmdValueSiteMap(); \
            value->serialize(stream, bSave, pParam); \
        } \
    }

    if (bSave)
    {
        writeStream(stream, m_name);
        writeStream(stream, m_type);
        writeStream(stream, m_minExpr);
        writeStream(stream, m_maxExpr);
        writeStream(stream, m_typExpr);
        writeStream(stream, m_measExpr);
        writeStream(stream, m_expr);
        writeStream(stream, m_block);
        writeStream(stream, m_cat);
        writeStream(stream, m_srchStart);
        writeStream(stream, m_srchStop);
        writeStream(stream, m_srchResolution);
        writeStream(stream, (csc::UINT32)m_srchMethod);
        writeStream(stream, m_shmooStart);
        writeStream(stream, m_shmooStop);
        writeStream(stream, m_shmooResolution);
        writeStream(stream, m_stilOrder);
        writeStream(stream, m_srchStartExpr);
        writeStream(stream, m_srchStopExpr);
        writeStream(stream, m_srchResolutionExpr);
        writeStream(stream, m_shmooStartExpr);
        writeStream(stream, m_shmooStopExpr);
        writeStream(stream, m_shmooResolutionExpr);
        SAVE_VALUE(m_typValue)
        SAVE_VALUE(m_minValue)
        SAVE_VALUE(m_maxValue)
        SAVE_VALUE(m_measValue)
    }
    else
    {
        //clear();
        readStream(stream, m_name);
        readStream(stream, m_type);
        readStream(stream, m_minExpr);
        readStream(stream, m_maxExpr);
        readStream(stream, m_typExpr);
        readStream(stream, m_measExpr);
        readStream(stream, m_expr);
        readStream(stream, m_block);
        readStream(stream, m_cat);
        readStream(stream, m_srchStart);
        readStream(stream, m_srchStop);
        readStream(stream, m_srchResolution);
        csc::UINT32 uiValue;
        readStream(stream, uiValue);
        m_srchMethod = (CSCSearchMethod)uiValue;
        readStream(stream, m_shmooStart);
        readStream(stream, m_shmooStop);
        readStream(stream, m_shmooResolution);
        readStream(stream, m_stilOrder);
        readStream(stream, m_srchStartExpr);
        readStream(stream, m_srchStopExpr);
        readStream(stream, m_srchResolutionExpr);
        readStream(stream, m_shmooStartExpr);
        readStream(stream, m_shmooStopExpr);
        readStream(stream, m_shmooResolutionExpr);
        LOAD_VALUE(m_typValue)
        LOAD_VALUE(m_minValue)
        LOAD_VALUE(m_maxValue)
        LOAD_VALUE(m_measValue)
    }
}

//##ModelId=41B0ADC9017A
bool CSCSpecVar::isMatch(CSCSpecVar *specVar)
{
    if ( m_expr != specVar->getExpr()) {
       return false;
    }
    return true;
}


//##ModelId=41B0ADC90239
CSCSpecVar::~CSCSpecVar()
{
    clear();
}

void CSCSpecVar::clear()
{
    delete m_typValue;
    delete m_minValue;
    delete m_maxValue;
    delete m_measValue;

	delete m_srchResult;
}


//##ModelId=41B0ADC9023B
void CSCSpecVar::copyData(CSCSpecVar &inData)
{
    m_name = inData.getName();
	m_selectorName= inData.getSelectorName();
	m_valType= inData.getValueType();
    m_type = inData.getType();
    m_block = inData.getSpecBlock();
    m_cat = inData.getCat();
    m_expr = inData.getExpr();
    m_stilOrder = inData.getStilOrder();
    m_minExpr = inData.getMinExpr();
    m_maxExpr = inData.getMaxExpr();
    m_typExpr = inData.getTypExpr();
    m_srchStart = inData.getSearchStart();
    m_srchStop = inData.getSearchStop();
    m_srchResolution = inData.getSearchResolution();
    m_srchMethod = inData.getSearchMethod();
    m_srchMethodSet = inData.isSearchMethodSet();
    m_shmooStart = inData.getShmooStart();
    m_shmooStop = inData.getShmooStop();
    m_shmooResolution = inData.getShmooResolution();
    CSCCmdValueSiteMap *value;
    if ( (value = inData.getValue(SPEC_TYP)) != 0 ) {
        m_typValue = new CSCCmdValueSiteMap;
        *m_typValue = *value;
    }
    if ( (value = inData.getValue(SPEC_MIN)) != 0 ) {
        m_minValue = new CSCCmdValueSiteMap;
        *m_minValue = *value;
    }

    if ( (value = inData.getValue(SPEC_MAX)) != 0 ) {
        m_maxValue = new CSCCmdValueSiteMap;
        *m_maxValue = *value;
    }
    if ( (value = inData.getValue(SPEC_MEAS)) != 0 ) {
        m_measValue = new CSCCmdValueSiteMap;
        *m_measValue = *value;
    }

    if ( (value = inData.getSearchResult())!= 0 ) {
        m_srchResult = new CSCCmdValueSiteMap;
        *m_srchResult = *value;
    }
}


//##ModelId=41B0ADC90134
CSCSpecVar &CSCSpecVar::operator=(CSCSpecVar &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}

std::string CSCSpecVar::toSTILString()const
{
  if (m_name.empty()) {
        return "";
    }

  ostringstream ostr;
  ostr << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
  ostr << CSC::STIL::quoteName(m_name);
  if (m_type.empty() == false) {
    ostr << " " << CSC::STIL::quoteName(m_type);
  }
  
  if (m_minExpr.empty() == true && m_maxExpr.empty() == true) {
    ostr << " = '" << m_typExpr << "';";
  } 
  else 
  {
    ostr << " {";
    
    if (m_minExpr.empty() == false) {
      ostr << " Min '" << m_minExpr << "';";
    }
    
    if (m_typExpr.empty() == false) {
      ostr << " Typ '" << m_typExpr << "';";
    }
  
    if (m_maxExpr.empty() == false) {
      ostr << " Max '" << m_maxExpr << "';";
    }
      
    std::string keyStr = varUserKeywords();
    ostr << keyStr;
    if ( keyStr != "") {
      ostr << endl << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace ;
    }
    
    ostr << " }";
  }

  ostr << endl;

  std::string stilStr = ostr.str();
  
  return stilStr;
}

std::string CSCSpecVar::varUserKeywords() const
{
  ostringstream ostr;
  bool keyword = false;
  
  std::string str = getSearchStartExpr();
  if (str.size() )
  {
    ostr << endl << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
    ostr << "UserSearchStart '" << str << "';" ;
  }
  
  str = getSearchStopExpr();
  if (str.size() )
  {
    ostr << endl << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
    ostr << "UserSearchStop '" << str << "';" ;
    keyword = true;
  }

  str = getSearchResolutionExpr();
  if (str.size() )
  {
    ostr << endl << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
    ostr << "UserSearchResolution '" << str << "';" ;
    keyword = true;
  }  
  
  str = getShmooStartExpr();
  if (str.size() )
  {
    ostr << endl << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
    ostr << "UserShmooStart '" << str << "';" ;
    keyword = true;
  }
  
  str = getShmooStopExpr();
  if (str.size() )
  {
    ostr << endl << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
    ostr << "UserShmooStop '" << str << "';" ;
    keyword = true;
  }
  
  str = getShmooResolutionExpr();
  if (str.size() )
  {
    ostr << endl << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
    ostr << "UserShmooResolution '" << str << "';" ;
    keyword = true;
  }
  
  if (keyword ) 
  {
    CSC::DMD::CSCSearchMethod sMethod = getSearchMethod();
    str = sMethod ? "LINEAR" : "BINARY";
    
    ostr << endl << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
    ostr << "UserSearchMethod " << str << ";"  ;
  }
  
  std::string stilStr;
  
  stilStr = keyword ? ostr.str() : "" ; 
  
  return stilStr;
}

std::vector<CSC::DMD::CSCSpecValueType> CSCSpecVar::toUserKeywords() const
{
  std::vector<CSC::DMD::CSCSpecValueType> userKeywords;
  bool keyword = false;
  
  std::string str = getSearchStartExpr();
  if (str.size() )
  {
    userKeywords.push_back(SPEC_USER_SEARCH_START) ;
  }
  
  str = getSearchStopExpr();
  if (str.size() )
  {
    userKeywords.push_back(SPEC_USER_SEARCH_STOP) ;
    keyword = true;
  }

  str = getSearchResolutionExpr();
  if (str.size() )
  {
    userKeywords.push_back(SPEC_USER_SEARCH_RESOLUTION) ;
    keyword = true;
  }  
  
  str = getShmooStartExpr();
  if (str.size() )
  {
    userKeywords.push_back(SPEC_USER_SHMOO_START) ;
    keyword = true;
  }
  
  str = getShmooStopExpr();
  if (str.size() )
  {
    userKeywords.push_back(SPEC_USER_SHMOO_STOP);
    keyword = true;
  }
  
  str = getShmooResolutionExpr();
  if (str.size() )
  {
    userKeywords.push_back(SPEC_USER_SHMOO_RESOLUTION) ;
    keyword = true;
  }
  
  if (keyword ) 
  {
    userKeywords.push_back(SPEC_USER_SEARCH_METHOD) ;
  }
  
  
  return userKeywords;
}  


