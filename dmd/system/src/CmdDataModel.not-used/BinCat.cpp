#include <algorithm>
#include <iostream>
#include <sstream>
#include "CmdNodeFactory.h"
#include "BinCat.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

using namespace std;
using namespace cscCmdData;
//for stdOut display.

string CSCBinCat::toString()
{
    ostringstream ostr;
    ostr<<"BinCat:"<<m_name<<endl;
    if ( m_binDefsCol ) {
        ostr<<m_binDefsCol->toString();
    }
    m_buffer = ostr.str();
    return m_buffer;
}

//marshal the data into XML doc. 
// <BinDefs Name = "tmode_slow"
//     <BinDefCol>
//       <BinDef Name = "PASS_1"
//                Number = "100"
//                Attr = "PASS"
//                Description = "test 100mhz pass"
//       <\BinDef>
//    <\BinDefCol>
//    <BinCatCol>
//       <BinCat Name = "category 1"
//           <softBin Name = "PASS_1_1"
//                Number = "1020"
//                Attr = "PASS"
//                Description = "test 200mhz pass"
//           <\softBin>
//       <\BinCat>
//    <\BinCatCol>
// <\BinDefs>
void CSCBinCat::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCBinCat::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "CmdDataModel");
        THROW_FORMAT(e);
    }
    CSCCmdResult::marshal(elem);    

    if (!m_name.empty()) {
        elem->setAttribute(X("Name"), X(m_name.c_str()));
    }
    DOMDocument *doc = elem->getOwnerDocument();
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    if ( m_binDefsCol ) {
        std::string name = nodeFactory->getObjName(m_binDefsCol->getObjType());
        DOMElement * subelem = doc->createElement(X(name.c_str()));
        elem->appendChild(subelem);
        m_binDefsCol->marshal(subelem);
    }
}

//unmarshal the XML doc to set the spec block collection. 
void CSCBinCat::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCBinCat::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Cmd Data Model");
        THROW_FORMAT(e);
    }

    CSCCmdResult::unmarshal(elem);
    DOMNamedNodeMap *pAttributes = elem->getAttributes();
    if ( pAttributes) {
        int nSize = pAttributes->getLength();
        for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
            // get attribute value. The order has to be right.
            char *name = XMLString::transcode(pAttributeNode->getName());
            char *value = XMLString::transcode(pAttributeNode->getValue());
            if ( !strcmp(name, "Name") ) {
                m_name = value;
            }
            XMLString::release(&name);
            XMLString::release(&value);
        }
    }
    DOMNode *child;
    for ( child = elem->getFirstChild(); child != 0; child = child->getNextSibling()) {
        // skip empty text node.
        if ( child->getNodeType() == DOMNode::TEXT_NODE ) {
            continue;
        }
        char *name = XMLString::transcode(((DOMElement *)child)->getTagName());
        CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
        CSCCmdResult *param = nodeFactory->getObject(name);
        if ( param == 0 ) { 
            CSCErrorCmdInvalidParamException e("CSCBinCat::umarshal-Invalid param"); 
            e.setFormattedMessage(e.getFormat(), "Bin Defs Col:", name, "eXMLObjectType"); 
            THROW_FORMAT(e); 
        } 
        param->unmarshal((DOMElement *) child); 
        setBinDefsCol((CSCBinDefsCol *)param);

        XMLString::release(&name);
    }
}


CSCBinCat::~CSCBinCat()
{
    delete m_binDefsCol;
}

void CSCBinCat::copyData(const CSCBinCat &inData)
{
    m_name = inData.getName();
    CSCBinDefsCol *inBinDefsCol = inData.getBinDefsCol();
    if ( inBinDefsCol ) {
        CSCBinDefsCol *binDefsCol = new CSCBinDefsCol;
        *binDefsCol = *inBinDefsCol;
        m_binDefsCol = binDefsCol;
    }
}


CSCBinCat &CSCBinCat::operator=(const CSCBinCat &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}
