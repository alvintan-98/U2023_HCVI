#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CdbInstHwRev.h"
#include "CmdNodeFactory.h"

using namespace std;
using namespace CSC::DMD;

void CSCCdbInstHwRev::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCdbInstHwRev::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }	

    DOMDocument *doc = parent->getOwnerDocument();
    
    // Set the attributes for this instrument
    if (m_start_hw_rev != "99999") {
      parent->setAttribute(X("START"), X(m_start_hw_rev.c_str()));
    }
    if (m_end_hw_rev != "99999") {
      parent->setAttribute(X("END"), X(m_end_hw_rev.c_str()));
    }
    if (m_actual_hw_rev != "99999") {
      parent->setAttribute(X("ACTUAL"), X(m_actual_hw_rev.c_str()));
    }

    // Add the Dependencies for the HW Rev's on the instrument
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    vector <CSCCdbInstFwRev *>::iterator pos;
    if ( !m_instrumentFwRev.empty() ) {
      for ( pos = m_instrumentFwRev.begin(); pos != m_instrumentFwRev.end(); ++pos ) {
	CSCCdbInstFwRev myInstFwRev;
	std::string name = nodeFactory->getObjName(myInstFwRev.getObjType());
	DOMElement * subelem = doc->createElement(X(name.c_str()));
	parent->appendChild(subelem);
	(*pos)->marshal(subelem);
      }
    }
}

void CSCCdbInstHwRev::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCdbInstHwRev::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    CSCCmdResult::unmarshal(parent);
    DOMNamedNodeMap *pAttributes = parent->getAttributes();
    int nSize = pAttributes->getLength();
    for(int i=0;i<nSize;++i) {
        DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
        // get attribute name
        char *name = XMLString::transcode(pAttributeNode->getName());
        char *value = XMLString::transcode(pAttributeNode->getValue());
        if ( !strcmp(name, "START")) {
	  m_start_hw_rev = value;
	} else if ( !strcmp(name, "END")) {
	  m_end_hw_rev = value;
	} else if ( !strcmp(name, "ACTUAL")) {
	  m_actual_hw_rev = value;
	}

	XMLString::release(&name);
	XMLString::release(&value);
    }

    DOMNode *subchild;
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    for (subchild = parent->getFirstChild(); subchild != 0; subchild=subchild->getNextSibling()){
      // skip empty text node.
      if ( subchild->getNodeType() == DOMNode::TEXT_NODE ) {
	continue;
      }
      char * name = XMLString::transcode(((DOMElement *)subchild)->getTagName());
      //      cscCmdData::eXMLObjectType objType = nodeFactory->getObjTypeByName(name);
      CSCCmdResult *instFwRev = nodeFactory->getObject(name);
      if ( instFwRev == 0 ) {
           CSCErrorCmdInvalidParamException e("CSCInstFwRev::umarshal-Invalid InstFwRev");
           e.setFormattedMessage(e.getFormat(), "Test Method:", name, "eXMLObjectType");
           THROW_FORMAT(e);
      }
      instFwRev->unmarshal((DOMElement *) subchild);
      if (dynamic_cast<CSCCdbInstFwRev *>(instFwRev) != 0 ) {
	addFwRev((CSCCdbInstFwRev *)instFwRev);
      }
      XMLString::release(&name);      
    }
}

CSCCdbInstHwRev::CSCCdbInstHwRev() {
  m_start_hw_rev = "99999"; 
  m_end_hw_rev = "99999";
  m_actual_hw_rev = "99999";
}

void CSCCdbInstHwRev::copyData(const CSCCdbInstHwRev &inData)
{
	m_start_hw_rev = inData.m_start_hw_rev;
	m_end_hw_rev = inData.m_end_hw_rev;
	m_actual_hw_rev = inData.m_actual_hw_rev;
	
	std::vector <CSCCdbInstFwRev *> instFwRevs = inData.getFwRevs();
	std::vector <CSCCdbInstFwRev *>::iterator pos;
	CSCCdbInstFwRev * myFwRev;
	for ( pos = instFwRevs.begin(); pos != instFwRevs.end(); ++pos) {
	  myFwRev = new CSCCdbInstFwRev;
	  *myFwRev = *(*pos);
	  addFwRev(myFwRev);
	}
}


CSCCdbInstHwRev & CSCCdbInstHwRev::operator=(const CSCCdbInstHwRev &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}
