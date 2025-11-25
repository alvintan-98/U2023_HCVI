#include <iostream>
#include "CmdNodeFactory.h"
#include "BinMapCol.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include <sstream>

using namespace std;
using namespace cscCmdData;
//for stdOut display.

string CSCBinMapCol::toString()
{
    ostringstream ostr;
    ostr<<"Bin Map Collection:"<<endl;
    map <std::string, CSCBinMap *>::iterator pos;
    for ( pos = m_binMaps.begin(); pos != m_binMaps.end(); ++pos ) {
         ostr<<(pos->second)->toString()<<endl;
    }
    m_buffer = ostr.str();
	return m_buffer;
}

//marshal the data into XML doc. 
void CSCBinMapCol::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCBinMapCol::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "CmdataModel");
        THROW_FORMAT(e);
    }
    CSCCmdResult::marshal(elem);    
    DOMDocument *doc = elem->getOwnerDocument();
   
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    map <std::string, CSCBinMap *>::iterator pos;
	for ( pos = m_binMaps.begin(); pos != m_binMaps.end(); ++pos ) {
   		CSCBinMap binMap;
    	std::string name = nodeFactory->getObjName(binMap.getObjType());
    	DOMElement * subelem = doc->createElement(X(name.c_str()));
    	elem->appendChild(subelem);
    	(pos->second)->marshal(subelem);
	}
}

//unmarshal the XML doc to set the spec block collection. 
void CSCBinMapCol::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCBinMapCol::unmarshal - Null pointer");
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
           CSCErrorCmdInvalidParamException e("CSCBinMapCol::umarshal-Invalid param");
           e.setFormattedMessage(e.getFormat(), "Param:", name, "eXMLObjectType");
           THROW_FORMAT(e);
        }
	param->unmarshal((DOMElement *) subchild);
        addBinMap((CSCBinMap *)param);
        XMLString::release(&name);
    }
}


CSCBinMapCol::CSCBinMapCol()
{
        m_binMaps.clear();
}
                        
//##ModelId=41B0ADC801E7
CSCBinMapCol::~CSCBinMapCol()
{
    map <std::string, CSCBinMap *>::iterator pos;
    for ( pos = m_binMaps.begin(); pos != m_binMaps.end(); ++pos) {
	    if ( pos->second) {
		    delete(pos->second);
	    }
    }
    m_binMaps.clear();
}
// return true, add success. false, exist, not added.
bool CSCBinMapCol::addBinMap(CSCBinMap *binMap)
{
    map <std::string, CSCBinMap *>::iterator pos;
    if ( (pos = m_binMaps.find(binMap->getSoftBin())) == m_binMaps.end())
    {
        m_binMaps[binMap->getSoftBin()] = binMap;
        return true;
    }
    return false;
}

void CSCBinMapCol::copyData(const CSCBinMapCol &inData)
{
    map <string, CSCBinMap *>::iterator pos;
    map <string, CSCBinMap *> binMaps= inData.getBinMaps();
    CSCBinMap * binMap;
    m_binMaps.clear();
    for ( pos = binMaps.begin(); pos != binMaps.end(); ++pos ) {
        binMap = new CSCBinMap;
        *binMap = *(pos->second);
        addBinMap(binMap);
    }
}


CSCBinMapCol &CSCBinMapCol::operator=(const CSCBinMapCol &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}
