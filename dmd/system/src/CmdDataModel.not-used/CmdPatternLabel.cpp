#include "CmdPatternLabel.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include <sstream>

using namespace std;    
    
//##ModelId=41E8136E00EF
CSCCmdPatternLabel::CSCCmdPatternLabel()
    : m_strLabelName(""), m_uiAddr(0L) 
{
}

//##ModelId=41E8136E00F0
CSCCmdPatternLabel:: ~CSCCmdPatternLabel()
{    
}


//##ModelId=41E8136E00F9
CSCCmdPatternLabel& CSCCmdPatternLabel::operator= (const CSCCmdPatternLabel& source) 
{
    if (this != &source) {
        m_strLabelName = source.m_strLabelName;
        m_uiAddr       = source.m_uiAddr;	    
    }
    return *this;
}

//##ModelId=41E8136E010E
cscCmdData::eXMLObjectType CSCCmdPatternLabel::getObjType() const
{
    return cscCmdData::CmdPatternLabel;
}


//##ModelId=41E8136E00FB
void CSCCmdPatternLabel::marshal(DOMElement *parent)
{
    if( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdPatternLabel::marshal - NULL pointer");
        e.setFormattedMessage( e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    CSCCmdResult::marshal( parent);
    if( !m_strLabelName.empty() ) {
        parent->setAttribute(X("Name"), X(m_strLabelName.c_str()));
    }
    char data[256];
    lltoStr(m_uiAddr, data);
    parent->setAttribute(X("Addr"), X(data));    
}

//##ModelId=41E8136E0105
void CSCCmdPatternLabel::unmarshal(DOMElement *parent)
{
   if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecVar::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Cmd Data Model");
        THROW_FORMAT(e);
    }

    CSCCmdResult::unmarshal(parent);
    DOMNamedNodeMap *pAttributes = parent->getAttributes();
    if ( pAttributes) {
        int nSize = pAttributes->getLength();
        for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
            // get attribute value. The order has to be right.
            char *name = XMLString::transcode(pAttributeNode->getName());
            char *value = XMLString::transcode(pAttributeNode->getValue());
            if (strcmp(name, "Name") == 0) {
               m_strLabelName = value;
	  		} else if (strcmp(name, "Addr") == 0) {
#if defined(_MSC_VER)
				m_uiAddr = _atoi64(value);
#else
				m_uiAddr = atoll(value);
#endif
			} 
            XMLString::release(&name);
            XMLString::release(&value);
        }
    }

}


string CSCCmdPatternLabel::toString()
{
    string result;
    ostringstream ostr;
    ostr << "CSCCmdPatternLabel::m_strLabelName= " << m_strLabelName << endl;
    ostr << "CSCCmdPatternLabel::m_uiAddr = " << m_uiAddr << endl;
    result = ostr.str();
    return result;
}

