#include <iostream>
#include "CSCShmooException.h"
#include "CFatalException.h"
#include "CWarningException.h"
#include "CmdNodeFactory.h"
#include "BinDef.h"
#include "CSCGenericException.h"
#include <sstream>

using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;
//for stdOut display.

//##ModelId=41B0ADC9013D
string CSCBinDef::toString()
{
    ostringstream ostr;
    ostr<<"Bin:"<<m_name<<endl;
    ostr<<"\tNum:"<<m_number<<endl;
    if ( m_attr == PASS ) {
        ostr<<"\tAttr: PASS"<<endl;
    }
    else {
        ostr<<"\tAttr: FAIL"<<endl;
    }
    ostr<<"\tDescript:"<<m_descript<<endl;
    m_buffer = ostr.str();
    return m_buffer;
}

//marshal the data into XML doc. 
void CSCBinDef::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCBinDef::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "CmdDataModel");
        THROW_FORMAT(e);
    }
    CSCCmdResult::marshal(elem);    

    if (!m_name.empty()) {
        elem->setAttribute(X("Name"), X(m_name.c_str()));
    }
    char data[256];
    ltoStr(m_number, data);
    elem->setAttribute(X("Number"), X(data));
    
    if (!m_descript.empty()) {
        elem->setAttribute(X("Description"), X(m_descript.c_str()));
    }
    if ( m_attr == PASS ) {
        elem->setAttribute(X("Attribute"), X("0"));
    }
    else {
        elem->setAttribute(X("Attribute"), X("1"));
    }
}

//unmarshal the XML doc to set the spec block collection. 
void CSCBinDef::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCBinDef::unmarshal - Null pointer");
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
            else if ( !strcmp(name, "Attribute")) {
                if (atol(value)) {
                        m_attr = FAIL;
                }
                else {
                        m_attr = PASS;
                }
            }
            else if ( !strcmp(name, "Description")) {
                m_descript = value;
            }
            else if ( !strcmp(name, "Number")) {
                m_number = atol(value);
            }
            XMLString::release(&name);
            XMLString::release(&value);
        }
    }

}


CSCBinDef::~CSCBinDef()
{
}

void CSCBinDef::copyData(const CSCBinDef &inData)
{
    m_name = inData.getName();
    m_descript = inData.getDescript();
    m_attr = inData.getAttribute();
    m_number = inData.getNumber();
}


CSCBinDef &CSCBinDef::operator=(const CSCBinDef &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}
