#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CdbInstDeps.h"
#include "CmdNodeFactory.h"

using namespace std;
using namespace CSC::DMD;

void CSCCdbInstDeps::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCdbInstDeps::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }	

    DOMDocument *doc = parent->getOwnerDocument();
    
    // Set the attributes for this instrument
    std::map <std::string, std::string>::iterator iter;
    if ( !m_instDepsAttributes.empty() ) {
      for ( iter = m_instDepsAttributes.begin(); iter != m_instDepsAttributes.end(); ++iter ) {
	parent->setAttribute(X(iter->first.c_str()), X(iter->second.c_str()));
      }
    }

    // Add the Dependencies for the HW Rev's on the instrument
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    vector <CSCCdbInstHwRev *>::iterator pos;
    if ( !m_instrumentHwRev.empty() ) {
      for ( pos = m_instrumentHwRev.begin(); pos != m_instrumentHwRev.end(); ++pos ) {
	CSCCdbInstHwRev myInstHwRev;
	std::string name = nodeFactory->getObjName(myInstHwRev.getObjType());
	DOMElement * subelem = doc->createElement(X(name.c_str()));
	parent->appendChild(subelem);
	(*pos)->marshal(subelem);
      }
    }
}

void CSCCdbInstDeps::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCdbInstDeps::unmarshal - Null pointer");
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

	// Add them to the map
	m_instDepsAttributes[name] = value;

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
      CSCCmdResult *instHwRev = nodeFactory->getObject(name);
      if ( instHwRev == 0 ) {
           CSCErrorCmdInvalidParamException e("CSCInstHwRev::umarshal-Invalid InstHwRev");
           e.setFormattedMessage(e.getFormat(), "Cdb FW Install:", name, "eXMLObjectType");
           THROW_FORMAT(e);
      }
      instHwRev->unmarshal((DOMElement *) subchild);
      if (dynamic_cast<CSCCdbInstHwRev *>(instHwRev) != 0 ) {
	addHwRev((CSCCdbInstHwRev *)instHwRev);
      }
      XMLString::release(&name);      
    }
}

void CSCCdbInstDeps::copyData(const CSCCdbInstDeps &inData)
{
	std::map<std::string, std::string> attributes = inData.getAttributes();
	std::map <std::string, std::string>::iterator iter;
	if ( !attributes.empty() ) {
	  for ( iter = attributes.begin(); iter != attributes.end(); ++iter ) {
	    m_instDepsAttributes[iter->first] = iter->second;
	  }
	}

	std::vector <CSCCdbInstHwRev *> instHwRevs = inData.getHwRevs();
	std::vector <CSCCdbInstHwRev *>::iterator pos;
	CSCCdbInstHwRev * myHwRev;
	for ( pos = instHwRevs.begin(); pos != instHwRevs.end(); ++pos) {
	  myHwRev = new CSCCdbInstHwRev;
	  *myHwRev = *(*pos);
	  addHwRev(myHwRev);
	}

}


CSCCdbInstDeps & CSCCdbInstDeps::operator=(const CSCCdbInstDeps &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}


