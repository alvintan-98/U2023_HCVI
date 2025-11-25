#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CdbReleaseConfigs.h"
#include "CmdNodeFactory.h"

using namespace std;
using namespace CSC::DMD;

void CSCCdbReleaseConfigs::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCdbReleaseConfigs::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }	

    DOMDocument *doc = parent->getOwnerDocument();
    
    // Set the version for this release
    parent->setAttribute(X("VERSION"), X(m_version.c_str()));

    // Add the Dependencies for the Instrument Depends on the instrument
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    vector <CSCCdbInstDeps *>::iterator pos;
    if ( !m_instrumentDeps.empty() ) {
      for ( pos = m_instrumentDeps.begin(); pos != m_instrumentDeps.end(); ++pos ) {
	CSCCdbInstDeps myInstDeps;
	std::string name = nodeFactory->getObjName(myInstDeps.getObjType());
	DOMElement * subelem = doc->createElement(X(name.c_str()));
	parent->appendChild(subelem);
	(*pos)->marshal(subelem);
      }
    }
    if (m_softwareDeps != 0) {
	std::string name = nodeFactory->getObjName(m_softwareDeps->getObjType());
	DOMElement * subelem = doc->createElement(X(name.c_str()));
	parent->appendChild(subelem);
	m_softwareDeps->marshal(subelem);
    }
}

void CSCCdbReleaseConfigs::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCdbReleaseConfigs::unmarshal - Null pointer");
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

	if (strcmp(name, "VERSION") == 0)
	{
	  m_version = value;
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
      CSCCmdResult *deps = nodeFactory->getObject(name);
      if ( deps == 0 ) {
           CSCErrorCmdInvalidParamException e("CSCReleaseConfigs Depends::umarshal-Invalid");
           e.setFormattedMessage(e.getFormat(), "Cdb Release Configs:", name, "eXMLObjectType");
           THROW_FORMAT(e);
      }
      deps->unmarshal((DOMElement *) subchild);
      if (dynamic_cast<CSCCdbInstDeps *>(deps) != 0 ) {
	addInstDeps((CSCCdbInstDeps *)deps);
      } else if (dynamic_cast<CSCCdbSoftwareDepends *>(deps) != 0 ) {
	m_softwareDeps = dynamic_cast<CSCCdbSoftwareDepends *>(deps);
      }
      XMLString::release(&name);      
    }
}


CSCCdbReleaseConfigs::~CSCCdbReleaseConfigs() 
{
    vector <CSCCdbInstDeps *>::iterator pos;
    for ( pos = m_instrumentDeps.begin(); pos != m_instrumentDeps.end(); ++pos) {
	    if ( *pos) {
		    delete(*pos);
            *pos=NULL;
	    }
    }
    m_instrumentDeps.clear();

    if (m_softwareDeps != 0) {
      delete m_softwareDeps;
    }
}

void CSCCdbReleaseConfigs::copyData(const CSCCdbReleaseConfigs &inData)
{

	m_version = inData.getVersion();

	std::vector <CSCCdbInstDeps *> instDeps = inData.getInstDeps();
	std::vector <CSCCdbInstDeps *>::iterator pos;
	for ( pos = instDeps.begin(); pos != instDeps.end(); ++pos) {
	  addInstDeps(*pos);
	}
	m_softwareDeps = new CSCCdbSoftwareDepends;
	*m_softwareDeps = (*(inData.getSoftwareDeps()));
}


CSCCdbReleaseConfigs & CSCCdbReleaseConfigs::operator=(const CSCCdbReleaseConfigs &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}


  
