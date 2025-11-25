#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdNodeFactory.h"
#include "CdbCmi.h"
#include <stdio.h>
#include <sys/types.h>
#include <string>
#include <sys/unistd.h>
#include <fstream>
#include "CdbInstCol.h"

using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;

//for stdOut display.
string CSCCdbInstCol::toString()
{
	return "";
}

void CSCCdbInstCol::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCdbInstCol::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    setDataName("Instrument Depends");
    CSCCmdResult::marshal(elem);    
    DOMDocument *doc = elem->getOwnerDocument();
    elem->setAttribute(X("DbVersion"), X(CMI_DB_VERSION));

    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    vector <CSCCdbInstDeps *>::iterator pos;
    if ( !m_instrumentDepends.empty() ) {
		for ( pos = m_instrumentDepends.begin(); pos != m_instrumentDepends.end(); ++pos ) {
	   		CSCCdbInstDeps mySetup;
	    	std::string name = nodeFactory->getObjName(mySetup.getObjType());
	    	DOMElement * subelem = doc->createElement(X(name.c_str()));
	    	elem->appendChild(subelem);
	    	(*pos)->marshal(subelem);
		}
    }
}

void CSCCdbInstCol::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCdbInstCol::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    CSCCmdResult::unmarshal(elem);


    DOMNamedNodeMap *pAttributes = elem->getAttributes();
    int nSize = pAttributes->getLength();
    for(int i=0;i<nSize;++i) {
        DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
        // get attribute name
        char *name = XMLString::transcode(pAttributeNode->getName());
        char *value = XMLString::transcode(pAttributeNode->getValue());
        if ( !strcmp(name, "DbVersion")) {
	  m_version = static_cast<unsigned int>(atoi(value));
	}
	XMLString::release(&name);
	XMLString::release(&value);
    }
    DOMNode *subchild;
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    for (subchild = elem->getFirstChild(); subchild != 0; subchild=subchild->getNextSibling()){
    // skip empty text node.
        if ( subchild->getNodeType() == DOMNode::TEXT_NODE ) {
            continue;
        }
        char * name = XMLString::transcode(((DOMElement *)subchild)->getTagName());
        CSCCmdResult *instDeps = nodeFactory->getObject(name);
        if ( instDeps == 0 ) {
           CSCErrorCmdInvalidParamException e("CSCCdbInstDeps::umarshal-Invalid param");
           e.setFormattedMessage(e.getFormat(), "InstrumentDeps:", name, "eXMLObjectType");
           THROW_FORMAT(e);
        }
	instDeps->unmarshal((DOMElement *) subchild);
	if (dynamic_cast<CSCCdbInstDeps *>(instDeps) != 0 ) {
	  addInstDeps((CSCCdbInstDeps *)instDeps);
	}
        XMLString::release(&name);
    }
}


CSCCdbInstCol::CSCCdbInstCol()
{
  	m_version = 1;
	m_instrumentDepends.clear();
}

CSCCdbInstCol::~CSCCdbInstCol()
{
    clear();
}
void CSCCdbInstCol::clear()
{
    vector <CSCCdbInstDeps *>::iterator pos;
    for ( pos = m_instrumentDepends.begin(); pos != m_instrumentDepends.end(); ++pos) {
	    if ( *pos) {
		    delete(*pos);
            *pos=NULL;
	    }
    }
    m_instrumentDepends.clear();
}

void CSCCdbInstCol::copyData(const CSCCdbInstCol &inData)
{
    vector <CSCCdbInstDeps *>::iterator pos;
    vector <CSCCdbInstDeps *> instDeps = inData.getInstrumentDepends();
    CSCCdbInstDeps * myInstDeps;
    m_instrumentDepends.clear();
    for ( pos = instDeps.begin(); pos != instDeps.end(); ++pos ) {
        myInstDeps = new CSCCdbInstDeps;
        *myInstDeps = *(*pos);
        addInstDeps(myInstDeps);
    }
}


CSCCdbInstCol &CSCCdbInstCol::operator=(const CSCCdbInstCol &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}

bool CSCCdbInstCol::addInstDeps(CSCCdbInstDeps* depends) {

  // check if it already exists. If so return false, otherwise add it
  // get the name from the input
  std::map<std::string, std::string> attr = depends->getAttributes();
  if (attr.find("NAME") != attr.end()) {
    if (findInstrumentByName(attr["NAME"]) == 0) {
      m_instrumentDepends.push_back(depends);
      return true;
    }
  }
  return false;
}

// The name attribute is unique for instruments, so allow caller to find the
// one and only unique one using the name
CSCCdbInstDeps* CSCCdbInstCol::findInstrumentByName(const std::string &name) 
{
    std::vector <CSCCdbInstDeps *>::iterator pos;
    for (pos = m_instrumentDepends.begin(); pos != m_instrumentDepends.end(); ++pos) {
      std::map<std::string, std::string> attr = (*pos)->getAttributes();
      if (attr.find("NAME") != attr.end()) {
	if (attr["NAME"] == name) {
	   return (*pos);
	}
      }
    }
    return 0; // Not found
}

