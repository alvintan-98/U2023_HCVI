#include <iostream>
#include "CmdNodeFactory.h"
#include "BinDefsCol.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include <sstream>

using namespace std;
using namespace cscCmdData;
//for stdOut display.

string CSCBinDefsCol::toString()
{
    ostringstream ostr;
    ostr<<"Bin Defs Collection:"<<endl;
    map <std::string, CSCBinDef *>::iterator pos;
    for ( pos = m_binDefs.begin(); pos != m_binDefs.end(); ++pos ) {
         ostr<<(pos->second)->toString()<<endl;
    }
    m_buffer = ostr.str();
	return m_buffer;
}

//marshal the data into XML doc. 
void CSCBinDefsCol::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCBinDefsCol::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "CmdataModel");
        THROW_FORMAT(e);
    }
    CSCCmdResult::marshal(elem);    
    DOMDocument *doc = elem->getOwnerDocument();
   
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    map <std::string, CSCBinDef *>::iterator pos;
    if ( !m_binDefs.empty() ) {
		for ( pos = m_binDefs.begin(); pos != m_binDefs.end(); ++pos ) {
	   		CSCBinDef binDefs;
	    	std::string name = nodeFactory->getObjName(binDefs.getObjType());
	    	DOMElement * subelem = doc->createElement(X(name.c_str()));
	    	elem->appendChild(subelem);
	    	(pos->second)->marshal(subelem);
		}
    }
}

//unmarshal the XML doc to set the spec block collection. 
void CSCBinDefsCol::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCBinDefsCol::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Cmd Data Model");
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
        CSCCmdResult *param = nodeFactory->getObject(name);
        if ( param == 0 ) {
           CSCErrorCmdInvalidParamException e("CSCBinDefsCol::umarshal-Invalid param");
           e.setFormattedMessage(e.getFormat(), "Param:", name, "eXMLObjectType");
           THROW_FORMAT(e);
        }
	param->unmarshal((DOMElement *) subchild);
        addBinDefs((CSCBinDef *)param);
        XMLString::release(&name);
    }
}


CSCBinDefsCol::CSCBinDefsCol()
{
        m_binDefs.clear();
}
                        
//##ModelId=41B0ADC801E7
CSCBinDefsCol::~CSCBinDefsCol()
{
    map <std::string, CSCBinDef *>::iterator pos;
    for ( pos = m_binDefs.begin(); pos != m_binDefs.end(); ++pos) {
	    if ( pos->second) {
		    delete(pos->second);
	    }
    }
    m_binDefs.clear();
}
// return true, add success. false, exist, not added.
bool CSCBinDefsCol::addBinDefs(CSCBinDef *binDefs)
{
    map <std::string, CSCBinDef *>::iterator pos;
    if ( (pos = m_binDefs.find(binDefs->getName())) == m_binDefs.end())
    {
        m_binDefs[binDefs->getName()] = binDefs;
        return true;
    }
    return false;
}

void CSCBinDefsCol::copyData(const CSCBinDefsCol &inData)
{
    map <string, CSCBinDef *>::iterator pos;
    map <string, CSCBinDef *> binDefs= inData.getBinDefs();
    CSCBinDef * binDef;
    m_binDefs.clear();
    for ( pos = binDefs.begin(); pos != binDefs.end(); ++pos ) {
        binDef = new CSCBinDef;
        *binDef = *(pos->second);
        addBinDefs(binDef);
    }
}


CSCBinDefsCol &CSCBinDefsCol::operator=(const CSCBinDefsCol &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}
