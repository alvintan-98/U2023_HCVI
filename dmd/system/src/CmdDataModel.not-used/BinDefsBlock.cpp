#include <algorithm>
#include <iostream>
#include <sstream>
#include "CmdNodeFactory.h"
#include "BinDefsBlock.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

using namespace std;
using namespace cscCmdData;
//for stdOut display.

string CSCBinDefsBlock::toString()
{
    ostringstream ostr;
    ostr<<"BinDefsBlock:"<<m_name<<endl;
    if ( m_binDefsCol ) {
        ostr<<m_binDefsCol->toString();
    }
    if ( m_binCatCol ) {
        ostr<<m_binCatCol->toString();
    }
    m_buffer = ostr.str();
    return m_buffer;
}

//marshal the data into XML doc. 
// <BinDefsBlock Name = "tmode_slow"
//     <BinCol>
//       <softBin Name = "PASS_1"
//                Number = "100"
//                Attr = "PASS"
//                Description = "test 100mhz pass"
//       <\softBin>
//    <\BinCol>
//    <CategoryCol>
//       <Category Name = "category 1"
//           <softBin Name = "PASS_1_1"
//                Number = "1020"
//                Attr = "PASS"
//                Description = "test 200mhz pass"
//           <\softBin>
//       <\Category>
//    <\CategoryCol>
// <\BinDefsBlock>
void CSCBinDefsBlock::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCBinDefsBlock::marshal - Null pointer");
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
    if ( m_binCatCol ) {
        std::string name = nodeFactory->getObjName(m_binCatCol->getObjType());
        DOMElement * subelem = doc->createElement(X(name.c_str()));
        elem->appendChild(subelem);
        m_binCatCol->marshal(subelem);
    }
}

//unmarshal the XML doc to set the spec block collection. 
void CSCBinDefsBlock::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCBinDefsBlock::unmarshal - Null pointer");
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
            CSCErrorCmdInvalidParamException e("CSCBinDefsBlock::umarshal-Invalid param"); 
            e.setFormattedMessage(e.getFormat(), "Bin Defs Col:", name, "eXMLObjectType"); 
            THROW_FORMAT(e); 
        } 
        param->unmarshal((DOMElement *) child); 
        if ( param->getObjType() == cscCmdData::BinDefsCol) {
            setBinDefsCol((CSCBinDefsCol *)param); 
        }
        if ( param->getObjType() == cscCmdData::BinCatCol) {
            setBinCatCol((CSCBinCatCol *)param);
        }
        XMLString::release(&name);
    }
}


CSCBinDefsBlock::~CSCBinDefsBlock()
{
    delete m_binDefsCol;
    delete m_binCatCol;
}

void CSCBinDefsBlock::copyData(const CSCBinDefsBlock &inData)
{
    m_name = inData.getName();
    CSCBinCatCol *inCatCol = inData.getBinCatCol();
    if ( inCatCol ) {
        CSCBinCatCol *catCol = new CSCBinCatCol;
        *catCol = *inCatCol;
        m_binCatCol = catCol;
    }
    CSCBinDefsCol *inBinDefsCol = inData.getBinDefsCol();
    if ( inBinDefsCol ) {
        CSCBinDefsCol *binDefsCol = new CSCBinDefsCol;
        *binDefsCol = *inBinDefsCol;
        m_binDefsCol = binDefsCol;
    }
}


CSCBinDefsBlock &CSCBinDefsBlock::operator=(const CSCBinDefsBlock &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}
