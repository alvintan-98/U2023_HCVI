#include <iostream>
#include "CSCShmooException.h"
#include "CFatalException.h"
#include "CWarningException.h"
#include "CmdNodeFactory.h"
#include "CmdValueSiteMap.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include <sstream>
#include "serialization.h"
#include <cstring>
// CR 158301 version compatibility
#include "CSCRtomVersion.h"
#include <string>
#include "CSCRtomResources.h"

using namespace std;
using namespace cscCmdData;
//for stdOut display.

//##ModelId=41B0ADC9013D
string CSCCmdValueSiteMap::toString()
{
    ostringstream ostr;
    ostr<<"Type:"<<m_valueType<<endl;
    ostr<<"StilOrder:"<<m_stilOrder<<endl;
    if ( !m_expr.empty() ) {
        ostr<<"expr: "<<m_expr<<endl;
    }
    map<csc::UINT32, double>::iterator pos;
    for ( pos = m_valueMap.begin(); pos != m_valueMap.end(); ++pos) {
        ostr<<"Site:"<<pos->first;
        ostr<<"\tValue:"<<pos->second<<endl;
    }
    m_buffer = ostr.str();
    return m_buffer;
}

//marshal the data into XML doc. 
//<CmdValueSiteMap Expr = 'sp'>
//    <Value Site = '0' Data = '1.2'>
//    <\Value>
//<\CmdValueSiteMap>
       
void CSCCmdValueSiteMap::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdValueSiteMap::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "CmdDataModel");
        THROW_FORMAT(e);
    }
    CSCCmdResult::marshal(elem); 
    if ( !m_expr.empty() ) {
        elem->setAttribute(X("Expr"), X(m_expr.c_str()));
    }
    if ( m_valueType != cscCmdData::UNKNOWN) {
        char data[256];
        ltoStr(m_valueType, data);
        elem->setAttribute(X("Type"), X(data));
    }
    char data[256];
    ltoStr(m_stilOrder, data);
    elem->setAttribute(X("StilOrder"), X(data));
    DOMDocument *doc = elem->getOwnerDocument();
    map<csc::UINT32, double>::iterator pos;
    for ( pos = m_valueMap.begin(); pos != m_valueMap.end(); ++pos) {
        DOMElement * subelem = doc->createElement(X("Value"));
        char data[256];
        ltoStr(pos->first, data);
        subelem->setAttribute(X("Site"), X(data));
        ftoStr(pos->second, data);
        subelem->setAttribute(X("Data"), X(data));
        elem->appendChild(subelem);
    }
}

//unmarshal the XML doc to set the spec block collection. 
void CSCCmdValueSiteMap::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdValueSiteMap::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Cmd Data Model");
        THROW_FORMAT(e);
    }

    CSCCmdResult::unmarshal(elem);
    DOMNamedNodeMap *pAttributes = elem->getAttributes();
    if ( pAttributes) {
        int nSize = pAttributes->getLength(); 
        for(int i=0;i<nSize;++i) { 
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i); 
            // get attribute value. The 
            // order has to be right. 
            char *name = XMLString::transcode(pAttributeNode->getName()); 
            char *value = XMLString::transcode(pAttributeNode->getValue());
            if ( !strcmp(name, "Expr")) {
                m_expr = value;
            }
            else if ( !strcmp(name, "Type")) {
                m_valueType = (cscCmdData::eValueSiteMapType)atoi(value);
            }
            else if ( !strcmp(name, "StilOrder")) {
                m_stilOrder = (cscCmdData::eValueSiteMapType)atoi(value);
            }
            XMLString::release(&name); 
            XMLString::release(&value);
        }
    }
    DOMNode *subchild;
    for (subchild = elem->getFirstChild(); subchild != 0;
        subchild=subchild->getNextSibling()){
        // skip empty text node.
        if ( subchild->getNodeType() == DOMNode::TEXT_NODE ) {
            continue;
        }
        DOMElement *subelem = (DOMElement *)subchild;
        char * name = XMLString::transcode(subelem->getTagName());
        if ( !strcmp(name, "Value")) {
            DOMNamedNodeMap *pAttributes = subelem->getAttributes();
            if ( pAttributes) {
                int nSize = pAttributes->getLength();
                csc::UINT32 site = 0;
                double data= 0;
                for(int i=0;i<nSize;++i) {
                    DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
                    // get attribute value. The order has to be right.
                    char *name = XMLString::transcode(pAttributeNode->getName());
                    char *value = XMLString::transcode(pAttributeNode->getValue());
                    if ( !strcmp(name, "Site")) {
                        site = atol(value);
                    }
                    else if ( !strcmp(name, "Data")) {
                        data = strtod(value, 0);
                    }
                    XMLString::release(&name); 
                    XMLString::release(&value);
                }
                m_valueMap.insert(make_pair(site, data));
            }
        }
        XMLString::release(&name);
    }

}

void CSCCmdValueSiteMap::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        writeStream(stream, m_expr);
        writeStream(stream, (csc::UINT32)m_valueType);
        writeStream(stream, m_stilOrder);
        mapIO<csc::UINT32, double>::writeValueToValue(stream, m_valueMap);
    }
    else
    {
        //clear();
        readStream(stream, m_expr);
        csc::UINT32 uiValue;
        readStream(stream, uiValue);
        m_valueType = (eValueSiteMapType)uiValue;
				if (CSCRtomVersion::getInterface()->getFileVersion() > CSC::DMD::RTOMFORMAT_VER24) {
          readStream(stream, m_stilOrder);
			  }
        mapIO<csc::UINT32, double>::readValueToValue(stream, m_valueMap);
    }
}


CSCCmdValueSiteMap::~CSCCmdValueSiteMap()
{
    clear();
}

void CSCCmdValueSiteMap::clear()
{
    m_valueMap.clear();
}

void
CSCCmdValueSiteMap::copyData(const CSCCmdValueSiteMap &inData)
{
    m_expr = inData.getExpr();
    m_valueType = inData.getValueType();
    m_valueMap = inData.getValue();
}

CSCCmdValueSiteMap::CSCCmdValueSiteMap(const CSCCmdValueSiteMap &inData)
{
    copyData(inData);
}

CSCCmdValueSiteMap &
CSCCmdValueSiteMap::operator=(const CSCCmdValueSiteMap &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}
