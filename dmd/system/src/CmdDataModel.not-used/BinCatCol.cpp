#include <iostream>
#include "CmdNodeFactory.h"
#include "BinCatCol.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include <sstream>

using namespace std;
using namespace cscCmdData;
//for stdOut display.

string CSCBinCatCol::toString()
{
    ostringstream ostr;
    ostr<<"Bin Category Collection:"<<endl;
    map <std::string, CSCBinCat *>::iterator pos;
    for ( pos = m_binCats.begin(); pos != m_binCats.end(); ++pos ) {
         ostr<<(pos->second)->toString()<<endl;
    }
    m_buffer = ostr.str();
	return m_buffer;
}

//marshal the data into XML doc. 
void CSCBinCatCol::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCBinCatCol::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "CmdataModel");
        THROW_FORMAT(e);
    }
    CSCCmdResult::marshal(elem);    
    DOMDocument *doc = elem->getOwnerDocument();
   
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    map <std::string, CSCBinCat *>::iterator pos;
    if ( !m_binCats.empty() ) {
		for ( pos = m_binCats.begin(); pos != m_binCats.end(); ++pos ) {
	   		CSCBinCat binCat;
	    	std::string name = nodeFactory->getObjName(binCat.getObjType());
	    	DOMElement * subelem = doc->createElement(X(name.c_str()));
	    	elem->appendChild(subelem);
	    	(pos->second)->marshal(subelem);
		}
    }
}

//unmarshal the XML doc to set the spec block collection. 
void CSCBinCatCol::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCBinCatCol::unmarshal - Null pointer");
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
           CSCErrorCmdInvalidParamException e("CSCBinCat::umarshal-Invalid param");
           e.setFormattedMessage(e.getFormat(), "Param:", name, "eXMLObjectType");
           THROW_FORMAT(e);
        }
	param->unmarshal((DOMElement *) subchild);
        addBinCat((CSCBinCat *)param);
        XMLString::release(&name);
    }
}


CSCBinCatCol::CSCBinCatCol()
{
        m_binCats.clear();
}
                        
//##ModelId=41B0ADC801E7
CSCBinCatCol::~CSCBinCatCol()
{
    map <std::string, CSCBinCat *>::iterator pos;
    for ( pos = m_binCats.begin(); pos != m_binCats.end(); ++pos) {
	    if ( pos->second) {
		    delete(pos->second);
	    }
    }
    m_binCats.clear();
}
// return true, add success. false, exist, not added.
bool CSCBinCatCol::addBinCat(CSCBinCat *binCat)
{
    map <std::string, CSCBinCat *>::iterator pos;
    if ( (pos = m_binCats.find(binCat->getName())) == m_binCats.end())
    {
        m_binCats[binCat->getName()] = binCat;
        return true;
    }
    return false;
}

void CSCBinCatCol::copyData(const CSCBinCatCol &inData)
{
    map <string, CSCBinCat *>::iterator pos;
    map <string, CSCBinCat *> binCats= inData.getBinCats();
    CSCBinCat * binCat;
    m_binCats.clear();
    for ( pos = binCats.begin(); pos != binCats.end(); ++pos ) {
        binCat = new CSCBinCat;
        *binCat = *(pos->second);
        addBinCat(binCat);
    }
}


CSCBinCatCol &CSCBinCatCol::operator=(const CSCBinCatCol &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}
