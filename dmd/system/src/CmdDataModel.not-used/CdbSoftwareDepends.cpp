#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CdbSoftwareDepends.h"
#include "CmdNodeFactory.h"

using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;

//for stdOut display.
string CSCCdbSoftwareDepends::toString()
{
	return "";
}

void CSCCdbSoftwareDepends::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCdbSoftwareDepends::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }	

    // Set the attributes for this software release
    if ( !m_softwareAttributes.empty() ) {
      std::map <std::string, std::string>::iterator iter;
      for ( iter = m_softwareAttributes.begin(); iter != m_softwareAttributes.end(); ++iter ) {
	parent->setAttribute(X(iter->first.c_str()), X(iter->second.c_str()));
      }
    }

}

void CSCCdbSoftwareDepends::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCdbSoftwareDepends::unmarshal - Null pointer");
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
	m_softwareAttributes[name] = value;

	XMLString::release(&name);
	XMLString::release(&value);
    }
}


void CSCCdbSoftwareDepends::copyData(const CSCCdbSoftwareDepends &inData) 
{
	m_softwareAttributes = inData.m_softwareAttributes ;
}
// overload operator =
CSCCdbSoftwareDepends &CSCCdbSoftwareDepends::operator=(const CSCCdbSoftwareDepends &inData)
{
	if ( &inData != this ) {
	    copyData(inData);
	}
	return *this;
}

