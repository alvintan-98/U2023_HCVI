#include <iostream>
#include "CSCShmooException.h"
#include "CFatalException.h"
#include "CWarningException.h"
#include "CmdNodeFactory.h"
#include "BinMap.h"
#include "CSCGenericException.h"
#include <sstream>

using namespace std;
using namespace cscCmdData;
//for stdOut display.

//##ModelId=41B0ADC9013D
string CSCBinMap::toString()
{
    ostringstream ostr;
    ostr<<"SoftBin:"<<m_softBin;
    ostr<<"\tHardBinNum:"<<m_hardBin<<endl;
    m_buffer = ostr.str();
    return m_buffer;
}

//marshal the data into XML doc. 
void CSCBinMap::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCBinMap::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "CmdDataModel");
        THROW_FORMAT(e);
    }
    CSCCmdResult::marshal(elem);    

    if (!m_softBin.empty()) {
        elem->setAttribute(X("SoftBin"), X(m_softBin.c_str()));
    }
    char data[256];
    ltoStr(m_hardBin, data);
    elem->setAttribute(X("HardBin"), X(data));
}

//unmarshal the XML doc to set the spec block collection. 
void CSCBinMap::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCBinMap::unmarshal - Null pointer");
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
            if ( !strcmp(name, "SoftBin") ) {
                m_softBin = value;
            }
            else if ( !strcmp(name, "HardBin")) {
                m_hardBin = atol(value);
            }
            XMLString::release(&name);
            XMLString::release(&value);
        }
    }

}


CSCBinMap::~CSCBinMap()
{
}

void CSCBinMap::copyData(const CSCBinMap &inData)
{
    m_softBin = inData.getSoftBin();
    m_hardBin = inData.getHardBin();
}


CSCBinMap &CSCBinMap::operator=(const CSCBinMap &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}
