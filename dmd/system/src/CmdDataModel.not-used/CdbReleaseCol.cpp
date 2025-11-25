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
#include "CdbReleaseCol.h"

using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;

//for stdOut display.
string CSCCdbReleaseCol::toString()
{
	return "";
}

void CSCCdbReleaseCol::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCdbReleaseCol::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    setDataName("Release Configurations");
    CSCCmdResult::marshal(elem);    
    DOMDocument *doc = elem->getOwnerDocument();
    elem->setAttribute(X("DbVersion"), X(CMI_DB_VERSION));
    elem->setAttribute(X("PCI"), X(CMI_PCI_DRIVER));

    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    vector <CSCCdbReleaseConfigs *>::iterator pos;
    if ( !m_releaseConfigs.empty() ) {
		for ( pos = m_releaseConfigs.begin(); pos != m_releaseConfigs.end(); ++pos ) {
	   		CSCCdbReleaseConfigs mySetup;
	    	std::string name = nodeFactory->getObjName(mySetup.getObjType());
	    	DOMElement * subelem = doc->createElement(X(name.c_str()));
	    	elem->appendChild(subelem);
	    	(*pos)->marshal(subelem);
		}
    }
}

void CSCCdbReleaseCol::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCdbReleaseCol::unmarshal - Null pointer");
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
	} else if ( !strcmp(name, "PCI")) {
	  m_pci_driver = value;
	}
	XMLString::release(&value);
	XMLString::release(&name);
    }

    DOMNode *subchild;
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    for (subchild = elem->getFirstChild(); subchild != 0; subchild=subchild->getNextSibling()){
    // skip empty text node.
        if ( subchild->getNodeType() == DOMNode::TEXT_NODE ) {
            continue;
        }
        char * name = XMLString::transcode(((DOMElement *)subchild)->getTagName());
        CSCCmdResult *releaseConfigs = nodeFactory->getObject(name);
        if ( releaseConfigs == 0 ) {
           CSCErrorCmdInvalidParamException e("CSCCdbReleaseConfigs::umarshal-Invalid param");
           e.setFormattedMessage(e.getFormat(), "ReleaseConfigs:", name, "eXMLObjectType");
           THROW_FORMAT(e);
        }
	releaseConfigs->unmarshal((DOMElement *) subchild);
	if (dynamic_cast<CSCCdbReleaseConfigs *>(releaseConfigs) != 0 ) {
	  addReleaseConfigs((CSCCdbReleaseConfigs *)releaseConfigs);
	}
        XMLString::release(&name);
    }
}


CSCCdbReleaseCol::CSCCdbReleaseCol()
{
	m_releaseConfigs.clear();
}

CSCCdbReleaseCol::~CSCCdbReleaseCol()
{
    vector <CSCCdbReleaseConfigs *>::iterator pos;
    for ( pos = m_releaseConfigs.begin(); pos != m_releaseConfigs.end(); ++pos) {
	    if ( *pos) {
		    delete(*pos);
	    }
    }
    m_releaseConfigs.clear();
}

void CSCCdbReleaseCol::copyData(const CSCCdbReleaseCol &inData)
{
    vector <CSCCdbReleaseConfigs *>::iterator pos;
    vector <CSCCdbReleaseConfigs *> releaseConfigs = inData.getReleaseConfigs();
    CSCCdbReleaseConfigs * myReleaseConfigs;
    m_releaseConfigs.clear();
    for ( pos = releaseConfigs.begin(); pos != releaseConfigs.end(); ++pos ) {
        myReleaseConfigs = new CSCCdbReleaseConfigs;
        *myReleaseConfigs = *(*pos);
        addReleaseConfigs(myReleaseConfigs);
    }
    m_version = inData.m_version;
    m_pci_driver = inData.m_pci_driver;
}


CSCCdbReleaseCol &CSCCdbReleaseCol::operator=(const CSCCdbReleaseCol &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}

bool CSCCdbReleaseCol::addReleaseConfigs(CSCCdbReleaseConfigs* configs) {
  // check if it already exists. If so return false, otherwise add it
  // get the name from the input
  std::string name = configs->getVersion();
  if (!findReleaseBySwRelease(name)) {
    m_releaseConfigs.push_back(configs);
    return true;
  }
  return false;
}

// The sw release version is unique, use it to find the matching Release Configuration
CSCCdbReleaseConfigs* CSCCdbReleaseCol::findReleaseBySwRelease(const std::string &name) 
{
    std::string::size_type idx;

    std::vector <CSCCdbReleaseConfigs *>::iterator pos;
    for (pos = m_releaseConfigs.begin(); pos != m_releaseConfigs.end(); ++pos) {
      if ((*pos)->getVersion().compare(name) == 0) {
	return (*pos);
      } else if ((idx = (*pos)->getVersion().find(".x")) != std::string::npos) {
	if ((*pos)->getVersion().substr(0,idx).
	    compare(name.substr(0,idx)) == 0) {
	  return (*pos);	
	}
      }
    }
    return 0; // Not found
}

