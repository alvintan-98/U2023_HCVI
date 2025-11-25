#include <iostream>
#include <sstream>
#include "CSCShmooException.h"
#include "CmdNodeFactory.h"
#include "SpecValType.h"
#include "CSCGenericException.h"
#include "CSCSTILUtils.h"
#include "serialization.h"

using namespace std;
using namespace cscCmdData;
using namespace CSC::DMD;

//for stdOut display.
string CSCSpecValType::toString()
{
    ostringstream ostr;
    ostr<<"Spec ValType:"<<m_name<<"="<<m_type<<endl;
    
    m_buffer = ostr.str();
    return m_buffer;
}

//marshal the data into XML doc. 
//<SpecValTypeCol>
//    < SpecValType Name = 'Timing' >
//              <Variable Name = "sp1"
//                        Type = "SPEC_TYP"
//              <\variable>
//    </SpecValType>
//<\SpecValTypeCol>       
void CSCSpecValType::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecValType::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "CmdDataModel");
        THROW_FORMAT(e);
    }
    CSCCmdResult::marshal(elem);    
    if (!m_name.empty()) {
        elem->setAttribute(X("Name"), X(m_name.c_str()));
    }
    char data[256];
    ltoStr(m_type, data);
    elem->setAttribute(X("Type"), X(data));
}

//unmarshal the XML doc to set the spec block collection. 
//<SpecValTypeCol>
//    < SpecValType Name = 'Timing' >
//              <Variable Name = "sp1"
//                        Type = "SPEC_TYPE"
//              <\variable>
//    </specBlock>
//<\SpecValTypeCol>               
void CSCSpecValType::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCSpecValType::unmarshal - Null pointer");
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
            else if ( !strcmp(name, "Type")) {
                m_type = static_cast<CSCSpecValueType>(atoi(value));
            }
            XMLString::release(&name);
            XMLString::release(&value);
        }
    }

}

void CSCSpecValType::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        writeStream(stream, m_name);
        writeStream(stream, (csc::UINT32)m_type);
    }
    else
    {
        readStream(stream, m_name);
        csc::UINT32 uiValue;
        readStream(stream, uiValue);
        m_type = (CSCSpecValueType)uiValue;
    }
}

bool CSCSpecValType::isMatch(CSCSpecValType *specValType)
{
    if ( m_type != specValType->getValType()) {
       return false;
    }
    return true;
}


CSCSpecValType::~CSCSpecValType()
{
}

void CSCSpecValType::copyData(const CSCSpecValType &inData)
{
    m_name = inData.getName();
    m_type = inData.getValType();
}


CSCSpecValType &CSCSpecValType::operator=(const CSCSpecValType &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}

std::string CSCSpecValType::toSTILString()const
{
	ostringstream ostr;
	ostr << CSCCmdResult::m_tabSpace;
	
	ostr << CSC::STIL::quoteName(m_name) << " " << (m_type ==
	  CSC::DMD::SPEC_MIN ? "Min" : m_type == CSC::DMD::SPEC_MAX
	  ? "Max" : m_type == CSC::DMD::SPEC_MEAS ? "Meas" : "Typ") << ";";

 	std::string stilStr = ostr.str();
	return stilStr;
}


