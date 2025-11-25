#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdNodeFactory.h"
#include "CdbTesterCol.h"

using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;

//for stdOut display.
string CSCCdbTesterCol::toString()
{
	return "";
}

void CSCCdbTesterCol::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCdbTesterCol::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    setDataName("Tester Configurations");
    CSCCmdResult::marshal(elem);    
    DOMDocument *doc = elem->getOwnerDocument();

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

void CSCCdbTesterCol::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCdbTesterCol::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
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


CSCCdbTesterCol::CSCCdbTesterCol()
{
	m_releaseConfigs.clear();
}

CSCCdbTesterCol::~CSCCdbTesterCol()
{
    vector <CSCCdbReleaseConfigs *>::iterator pos;
    for ( pos = m_releaseConfigs.begin(); pos != m_releaseConfigs.end(); ++pos) {
	    if ( *pos) {
		    delete(*pos);
	    }
    }
    m_releaseConfigs.clear();
}

void CSCCdbTesterCol::copyData(const CSCCdbTesterCol &inData)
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
}


CSCCdbTesterCol &CSCCdbTesterCol::operator=(const CSCCdbTesterCol &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}

bool CSCCdbTesterCol::addReleaseConfigs(CSCCdbReleaseConfigs* configs) {
  // check if it already exists. If so return false, otherwise add it
  // get the name from the input
  std::string name = configs->getVersion();
  if (!findReleaseByName(name)) {
    m_releaseConfigs.push_back(configs);
    return true;
  }
  return false;
}

// The sw release version is unique, use it to find the matching Release Configuration
CSCCdbReleaseConfigs* CSCCdbTesterCol::findReleaseByName(const std::string &name) 
{
    std::vector <CSCCdbReleaseConfigs *>::iterator pos;
    for (pos = m_releaseConfigs.begin(); pos != m_releaseConfigs.end(); ++pos) {
      if ((*pos)->getVersion().compare(name) == 0) {
	return (*pos);
      }
    }
    return 0; // Not found
}

