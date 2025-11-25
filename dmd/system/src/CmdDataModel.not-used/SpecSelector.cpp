#include <iostream>
#include <sstream>
#include "CSCGenericException.h"
#include "CSCShmooException.h"
#include "CmdNodeFactory.h"
#include "SpecSelector.h"
#include "SpecValTypeCol.h"
#include "CSCSTILUtils.h"
#include "serialization.h"
#include <cstring>


using namespace std;
using namespace cscCmdData;

string CSCSpecSelector::toString()
{
    ostringstream ostr;
    ostr<<"Spec Selector:"<<m_name<<endl;
    ostr<<m_specValTypeCol->toString();
    m_buffer = ostr.str();
	return m_buffer;
}

//marshal the data into XML doc. 
//<SpecSelectorCol>
//    < SpecSelector Name = 'Timing' >
//              <Variable Name = "sp1"
//                        Type = "Typ"
//              <\variable>
//    </SpecSelector>
//<\SpecSelectorCol>
       
void CSCSpecSelector::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecSelector::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCCmdResult::marshal(elem);    
    DOMDocument *doc = elem->getOwnerDocument();

    if (!m_name.empty()) {
        elem->setAttribute(X("Name"), X(m_name.c_str()));
    }
   
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    if ( m_specValTypeCol ) {
	    	std::string name = nodeFactory->getObjName(m_specValTypeCol->getObjType());
	    	DOMElement * subelem = doc->createElement(X(name.c_str()));
	    	elem->appendChild(subelem);
	    	m_specValTypeCol->marshal(subelem);
    }
}

//unmarshal the XML doc to set the spec block collection. 
//<SpecSelectorCol>
//    < SpecSelector Name = 'Timing' >
//              <Variable Name = "sp1"
//                        Type = "Typ"
//              <\variable>
//    </specSelector>
//<\SpecSelectorCol>               

void CSCSpecSelector::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecSelector::unmarshal - Null pointer");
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
           CSCErrorCmdInvalidParamException e("CSCSpecSelector::umarshal-Invalid param");
           e.setFormattedMessage(e.getFormat(), "Spec Value Type Col:", name, "eXMLObjectType");
           THROW_FORMAT(e);
        }
		param->unmarshal((DOMElement *) subchild);
		
        setSpecValTypeCol((CSCSpecValTypeCol *)param);
        XMLString::release(&name);
    }
}

void CSCSpecSelector::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        writeStream(stream, m_name);
        if (m_specValTypeCol)
        {
            writeStream(stream, true);
       	    m_specValTypeCol->serialize(stream, true, pParam);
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
        bool bSpecValTypeCol;
        readStream(stream, bSpecValTypeCol);
        if (bSpecValTypeCol)
        {
            m_specValTypeCol = new CSCSpecValTypeCol();
       	    m_specValTypeCol->serialize(stream, false, pParam);
        }
    }
}

void CSCSpecSelector::append(CSCSpecValTypeCol *specValTypeCol)
{
    map <string, CSCSpecValType *> specVals = specValTypeCol->getSpecValTypes();
    map <string, CSCSpecValType *>::iterator pos;
    for ( pos = specVals.begin(); pos != specVals.end(); ++pos) {
        if ( pos->second) {
            m_specValTypeCol->append(pos->second);
        }
    }
}


CSCSpecSelector::~CSCSpecSelector()
{
    clear();
}

void CSCSpecSelector::clear()
{
    if (m_specValTypeCol)
    {
        delete m_specValTypeCol;
        m_specValTypeCol = 0;
    }
}

void CSCSpecSelector::copyData(const CSCSpecSelector &inData)
{
    m_name = inData.getName();
    CSCSpecValTypeCol *inValTypeCol = inData.getSpecValTypeCol();
    if ( inValTypeCol ) {
        CSCSpecValTypeCol *valTypeCol = new CSCSpecValTypeCol;
        *valTypeCol = *inValTypeCol;
        m_specValTypeCol = valTypeCol;
    }
    else {
        m_specValTypeCol = 0;
    }
	m_lineNumber = inData.getLineNumber();
}


CSCSpecSelector &CSCSpecSelector::operator=(const CSCSpecSelector &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}

std::string CSCSpecSelector::toSTILString()const
{
    ostringstream ostr;
	ostr << "Selector " << CSC::STIL::quoteName(m_name) << " {" << endl;
    ostr << m_specValTypeCol->toSTILString();
	ostr << "}" << endl;
 
 	std::string stilStr = ostr.str();
	return stilStr;
}

