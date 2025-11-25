#include <iostream>
#include <sstream>
#include "CSCSpecExprException.h"
#include "CmdNodeFactory.h"
#include "SpecCat.h"
#include "CSCGenericException.h"
#include "CSCSTILUtils.h"
#include "serialization.h"
#include <cstring>


using namespace std;
using namespace cscCmdData;

//##ModelId=41B0ADC80287
string CSCSpecCat::toString()
{
    ostringstream ostr;
    ostr<<"Spec Category:"<<m_name<<endl;
    ostr<<m_specVarCol->toString();
    m_buffer = ostr.str();
    return m_buffer;
}

//marshal the data into XML doc. 
//<SpecCatCol>
//    < SpecCat Name = 'Timing' >
//        <Category Name = 'tmode_slow'>
//              <Variable Name = "sp1"
//                        Expr = "100ns"
//                        Value = "100e-9">
//              <\variable>
//        <\Category>
//    </SpecCat>
//<\SpecCatCol>
       
//##ModelId=41B0ADC80291
void CSCSpecCat::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecCat::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCCmdResult::marshal(elem);    
    DOMDocument *doc = elem->getOwnerDocument();

    if (!m_name.empty()) {
        elem->setAttribute(X("Name"), X(m_name.c_str()));
    }

   
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    if ( m_specVarCol ) {
	    	std::string name = nodeFactory->getObjName(m_specVarCol->getObjType());
	    	DOMElement * subelem = doc->createElement(X(name.c_str()));
	    	elem->appendChild(subelem);
	    	m_specVarCol->marshal(subelem);
    }
}

//unmarshal the XML doc to set the spec block collection. 
//<SpecCatCol>
//    < SpecCat Name = 'Timing' >
//        <Category Name = 'tmode_slow'>
//              <Variable Name = "sp1"
//                        Expr = "100ns"
//                        Value = "100e-9">
//              <\variable>
//        <\Category>
//    </specBlock>
//<\SpecCatCol>               
//##ModelId=41B0ADC8029A
void CSCSpecCat::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecCat::unmarshal - Null pointer");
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
           CSCErrorCmdInvalidParamException e("CSCSpecCat::umarshal-Invalid param");
           e.setFormattedMessage(e.getFormat(), "Spec Category Col:", name, "eXMLObjectType");
           THROW_FORMAT(e);
        }
		param->unmarshal((DOMElement *) subchild);
		
        setSpecVarCol((CSCSpecVarCol *)param);
        XMLString::release(&name);
    }
}

void CSCSpecCat::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        writeStream(stream, m_name);
        if (m_specVarCol)
        {
            writeStream(stream, true);
            m_specVarCol->serialize(stream, true, pParam);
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
        bool bSpecVarCol;
        readStream(stream, bSpecVarCol);
        if (bSpecVarCol)
        {
            m_specVarCol = new CSCSpecVarCol();
            m_specVarCol->serialize(stream, false, pParam);
        }
    }
}

//##ModelId=41B0ADC802A4
void CSCSpecCat::append(CSCSpecVarCol *specVarCol)
{
    const map <string, CSCSpecVar*> &specVars = specVarCol->getSpecVars();
    map <string, CSCSpecVar*>::const_iterator pos;
    if ( (m_specVarCol->getSpecVars()).size() != specVars.size() ) {
        CSCErrorSpecConflicDefines e("CSCSpecCat::append()");
         e.setFormattedMessage(e.getFormat(), m_name.c_str(), "spec categories");
         THROW_FORMAT(e);
    }
    for ( pos = specVars.begin(); pos != specVars.end(); ++pos) {
        m_specVarCol->append(pos->second);
    }
}


//##ModelId=41B0ADC80364
CSCSpecCat::~CSCSpecCat()
{
    clear();
}

void CSCSpecCat::clear()
{
    if (m_specVarCol)
    {
        delete m_specVarCol;
        m_specVarCol = 0;
    }
}

//##ModelId=41B0ADC80366
void CSCSpecCat::copyData(const CSCSpecCat &inData)
{
    m_name = inData.getName();
  
    CSCSpecVarCol *inVarCol = inData.getSpecVarCol();
    if ( inVarCol ) {
        CSCSpecVarCol *varCol = new CSCSpecVarCol;
        *varCol = *inVarCol;
        m_specVarCol = varCol;
    }
}


//##ModelId=41B0ADC8027C
CSCSpecCat &CSCSpecCat::operator=(const CSCSpecCat &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}

std::string CSCSpecCat::toSTILString()const
{
  ostringstream ostr;
  ostr << CSCCmdResult::m_tabSpace;

  ostr << "Category " << CSC::STIL::quoteName(m_name) << " {" << endl;
  //m_specVarCol->sortSpecVarsInStilOrder();
  ostr << m_specVarCol->toSTILString();
  ostr << CSCCmdResult::m_tabSpace <<  "}" << endl;

  std::string stilStr = ostr.str();
  return stilStr;

}

std::vector<CSC::DMD::CSCSpecValueType> CSCSpecCat::toUserKeywords() const
{
  std::vector<CSC::DMD::CSCSpecValueType> userKeywords = m_specVarCol->toUserKeywords();
  
  return userKeywords;

}

