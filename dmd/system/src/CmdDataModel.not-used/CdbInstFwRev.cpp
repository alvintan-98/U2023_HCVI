#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CdbInstFwRev.h"
#include "CmdNodeFactory.h"

using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;

//for stdOut display.
string CSCCdbInstFwRev::toString()
{
	return "";
}

void CSCCdbInstFwRev::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCdbInstFwRev::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }	

    DOMDocument *doc = parent->getOwnerDocument();

    // Set the attributes for this instrument
    if ( !m_instFwAttributes.empty() ) {
      std::map <std::string, std::string>::iterator iter;
      for ( iter = m_instFwAttributes.begin(); iter != m_instFwAttributes.end(); ++iter ) {
	parent->setAttribute(X(iter->first.c_str()), X(iter->second.c_str()));
      }
    }
    // Add the Install Info it there is any
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    vector <CSCCdbInstFwInstall *>::iterator pos;
    if ( !m_instFwInstallInfo.empty() ) {
      for ( pos = m_instFwInstallInfo.begin(); pos != m_instFwInstallInfo.end(); ++pos ) {
	CSCCdbInstFwInstall myInstFwInstall;
	std::string name = nodeFactory->getObjName(myInstFwInstall.getObjType());
	DOMElement * subelem = doc->createElement(X(name.c_str()));
	parent->appendChild(subelem);
	(*pos)->marshal(subelem);
      }
    }
}

void CSCCdbInstFwRev::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCdbInstFwRev::unmarshal - Null pointer");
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
	m_instFwAttributes[name] = value;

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
      CSCCmdResult *instFwInstallInfo = nodeFactory->getObject(name);
      if ( instFwInstallInfo == 0 ) {
           CSCErrorCmdInvalidParamException e("CSCInstFwInstall::umarshal-Invalid InstFwInstall");
           e.setFormattedMessage(e.getFormat(), "Cdb FW Revision:", name, "eXMLObjectType");
           THROW_FORMAT(e);
      }
      instFwInstallInfo->unmarshal((DOMElement *) subchild);
      if (dynamic_cast<CSCCdbInstFwInstall *>(instFwInstallInfo) != 0 ) {
	addFwInstallInfo((CSCCdbInstFwInstall *)instFwInstallInfo);
      }
      XMLString::release(&name);      
    }

}


void CSCCdbInstFwRev::copyData(const CSCCdbInstFwRev &inData) 
{
	std::map<std::string, std::string> attributes = inData.getAttributes();
	std::map <std::string, std::string>::iterator iter;
	if ( !attributes.empty() ) {
	  for ( iter = attributes.begin(); iter != attributes.end(); ++iter ) {
	    m_instFwAttributes[iter->first] = iter->second;
	  }
	}

	std::vector <CSCCdbInstFwInstall *> instFwInstall = inData.getFwInstallInfo();
	std::vector <CSCCdbInstFwInstall *>::iterator pos;
	CSCCdbInstFwInstall * myFwInstall;
	for ( pos = instFwInstall.begin(); pos != instFwInstall.end(); ++pos) {
	  myFwInstall = new CSCCdbInstFwInstall;
	  *myFwInstall = *(*pos);
	  addFwInstallInfo(myFwInstall);
	}

}
// overload operator =
CSCCdbInstFwRev &CSCCdbInstFwRev::operator=(const CSCCdbInstFwRev &inData)
{
	if ( &inData != this ) {
	    copyData(inData);
	}
	return *this;
}


CSCCdbInstFwRev::~CSCCdbInstFwRev()
{
    vector <CSCCdbInstFwInstall *>::iterator pos;
    for ( pos = m_instFwInstallInfo.begin(); pos != m_instFwInstallInfo.end(); ++pos ) {
      if ( *pos) {
	delete(*pos);
	*pos=NULL;
      }
    }

    m_instFwAttributes.clear();
}

