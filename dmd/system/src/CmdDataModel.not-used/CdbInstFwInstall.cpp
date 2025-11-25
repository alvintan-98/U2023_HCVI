#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CdbInstFwInstall.h"
#include "CmdNodeFactory.h"

using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;

//for stdOut display.
string CSCCdbInstFwInstall::toString()
{
	return "";
}

void CSCCdbInstFwInstall::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCdbInstFwInstall::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }	

    // Set info for loading Firmware
    if ( !m_instFwLoadMsg.empty() ) {
      parent->setAttribute(X("LOAD_MSG"), X(m_instFwLoadMsg.c_str()));
    }
    if ( !m_instFwLoadCmd.empty() ) {
      parent->setAttribute(X("LOAD_CMD"), X(m_instFwLoadCmd.c_str()));
    }

    // Set the attributes for this 
    if ( !m_instFwAttributes.empty() ) {
      std::map <std::string, std::string>::iterator iter;
      for ( iter = m_instFwAttributes.begin(); iter != m_instFwAttributes.end(); ++iter ) {
	parent->setAttribute(X(iter->first.c_str()), X(iter->second.c_str()));
      }
    }
}

void CSCCdbInstFwInstall::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCdbInstFwInstall::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    CSCCmdResult::unmarshal(parent);
    DOMNamedNodeMap *pAttributes = parent->getAttributes();
    int nSize = pAttributes->getLength();
    for(int i=0;i<nSize;++i) {
        DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
        // get attribute name
        char* name = XMLString::transcode(pAttributeNode->getName());
        char* value = XMLString::transcode(pAttributeNode->getValue());

	if (strcmp(name, "LOAD_CMD") == 0) {
	  m_instFwLoadCmd = value;
	} else if (strcmp(name, "LOAD_MSG") == 0) { 
	  m_instFwLoadMsg = value;
	} else {
	  // It's a FW Version attribute like BPM=1.3.6
	  m_instFwAttributes[name] = value;
	}
	XMLString::release(&name);
	XMLString::release(&value);
    }
}


void CSCCdbInstFwInstall::copyData(const CSCCdbInstFwInstall &inData) 
{
	m_instFwLoadMsg = inData.m_instFwLoadMsg ;
	m_instFwLoadCmd = inData.m_instFwLoadCmd;

	std::map<std::string, std::string> attributes = inData.getAttributes();
	std::map <std::string, std::string>::iterator iter;
	if ( !attributes.empty() ) {
	  for ( iter = attributes.begin(); iter != attributes.end(); ++iter ) {
	    m_instFwAttributes[iter->first] = iter->second;
	  }
	}
}
// overload operator =
CSCCdbInstFwInstall &CSCCdbInstFwInstall::operator=(const CSCCdbInstFwInstall &inData)
{
	if ( &inData != this ) {
	    copyData(inData);
	}
	return *this;
}


// Destructor
CSCCdbInstFwInstall::~CSCCdbInstFwInstall()
{
    m_instFwAttributes.clear();
}
