#include <iostream>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdNodeFactory.h"
#include "CdbDefaultCol.h"

using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;

//for stdOut display.
string CSCCdbDefaultCol::toString()
{
	return "";
}

void CSCCdbDefaultCol::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCdbDefaultCol::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    setDataName("Default Configuration");
    CSCCmdResult::marshal(elem);    
    DOMDocument *doc = elem->getOwnerDocument();

    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    vector <CSCCdbInstDeps *>::iterator pos;
    if ( !m_instrumentDeps.empty() ) {
	for ( pos = m_instrumentDeps.begin(); pos != m_instrumentDeps.end(); ++pos ) {
		CSCCdbInstDeps mySetup;
	    	std::string name = nodeFactory->getObjName(mySetup.getObjType());
	    	DOMElement * subelem = doc->createElement(X(name.c_str()));
	    	elem->appendChild(subelem);
	    	(*pos)->marshal(subelem);
	}
    }
    if (m_softwareDeps != 0) {
	std::string name = nodeFactory->getObjName(m_softwareDeps->getObjType());
	DOMElement * subelem = doc->createElement(X(name.c_str()));
	elem->appendChild(subelem);
	m_softwareDeps->marshal(subelem);
    }

}

void CSCCdbDefaultCol::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCdbDefaultCol::unmarshal - Null pointer");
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
        CSCCmdResult *deps = nodeFactory->getObject(name);
        if ( deps == 0 ) {
           CSCErrorCmdInvalidParamException e("CSCCdbInstDeps::umarshal-Invalid param");
           e.setFormattedMessage(e.getFormat(), "InstrumentDeps:", name, "eXMLObjectType");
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



void CSCCdbDefaultCol::removeAllInstrumentDepends() 
{
    vector <CSCCdbInstDeps *>::iterator pos;
    for ( pos = m_instrumentDeps.begin(); pos != m_instrumentDeps.end(); ++pos) {
	    if ( *pos) {
		    delete(*pos);
	    }
    }
    m_instrumentDeps.clear();
}

CSCCdbDefaultCol::~CSCCdbDefaultCol()
{
  removeAllInstrumentDepends();
  if (m_softwareDeps != 0) {
     delete m_softwareDeps;
  }
}

void CSCCdbDefaultCol::copyData(const CSCCdbDefaultCol &inData)
{
    vector <CSCCdbInstDeps *>::iterator pos;
    vector <CSCCdbInstDeps *> instDeps = inData.getInstDeps();
    CSCCdbInstDeps * myInstDeps;
    m_instrumentDeps.clear();
    for ( pos = instDeps.begin(); pos != instDeps.end(); ++pos ) {
        myInstDeps = new CSCCdbInstDeps;
        *myInstDeps = *(*pos);
        addInstDeps(myInstDeps);
    }
    m_softwareDeps = new CSCCdbSoftwareDepends;
    *m_softwareDeps = (*(inData.getSoftwareDeps()));
}


CSCCdbDefaultCol &CSCCdbDefaultCol::operator=(const CSCCdbDefaultCol &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}

// check if it already exists. If so return false, otherwise add it
bool CSCCdbDefaultCol::addInstDeps(CSCCdbInstDeps* depends) {

  int att_slot, att_module;

  // get the name from the input
  std::map<std::string, std::string> attr = depends->getAttributes();
  if (attr.find("SLOT") == attr.end()) {
    att_slot = -1;
  } else {
    att_slot = atoi(attr["SLOT"].c_str());
  }
  if (attr.find("MODULE") == attr.end()) {
    att_module = -1;
  } else {
    att_module = atoi(attr["MODULE"].c_str());
  }
  if (attr.find("NAME") != attr.end()) {
    if (findInstrument(attr["NAME"], att_module, att_slot) == 0) {
      m_instrumentDeps.push_back(depends);
      return true;
    }
  }
  return false;
}

// The name attribute along with the module and slot are unique 
CSCCdbInstDeps* CSCCdbDefaultCol::findInstrument(const std::string &name,
						 const int module, 
						 const int slot)
{
    int att_module, att_slot;
  
    std::vector <CSCCdbInstDeps *>::iterator pos;
    for (pos = m_instrumentDeps.begin(); pos != m_instrumentDeps.end(); ++pos) {
      std::map<std::string, std::string> attr = (*pos)->getAttributes();
      if (attr.find("NAME") != attr.end()) {
	if (attr["NAME"] == name) {
	  if (attr.find("MODULE") != attr.end()) {
	    att_module = atoi(attr["MODULE"].c_str());
	    if ((module == -1) || (att_module == module)) {
	      // May not have a slot or may not care about it (ie; BPM)
	      if ((slot == -1) || (attr.find("SLOT") == attr.end())) {
		return (*pos);
	      } else {
		att_slot = atoi(attr["SLOT"].c_str());
		if (att_slot == slot) {
		  return (*pos);
		}
	      }
	    }
	  }
	}
      }
    }
    return 0; // Not found
}


