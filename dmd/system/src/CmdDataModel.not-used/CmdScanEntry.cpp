#include <sstream>
#include "CmdScanEntry.h"
#include "CmdScanEntry.h"
#include "CSCGenericException.h"
#include "CFatalException.h"

using namespace std;


//##ModelId=41E8136E02CF
CSCCmdScanEntry::CSCCmdScanEntry()
{

    m_uiScanLength      = 0;
    m_uiScanInversion   = 0;
    m_strScanInName     = "";
    m_strScanOutName    = "";
    m_strScanClkName    = "";
}





//##ModelId=41E8136E032B
void CSCCmdScanEntry::clear()
{

}


//##ModelId=41E8136E02E3
void CSCCmdScanEntry::marshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdScanEntry::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

    
	CSCCmdResult::marshal(parent);
    parent->setAttribute(X("ChainName"), X(m_strChainName.c_str()));
	parent->setAttribute(X("ScanInName"), X(m_strScanInName.c_str()));
	parent->setAttribute(X("ScanOutName"), X(m_strScanOutName.c_str()));
    parent->setAttribute(X("ScanClockName"), X(m_strScanClkName.c_str()));

	char data[256];
	lltoStr(m_uiScanLength, data);
	parent->setAttribute(X("ScanLength"), X(data));
	ltoStr(m_uiScanInversion, data);
	parent->setAttribute(X("ScanInversion"), X(data));
        
}


//##ModelId=41E8136E02E6
void CSCCmdScanEntry::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdScanEntry::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

	CSCCmdResult::unmarshal(parent);

    
	if (parent->hasAttributes()) {
		DOMNamedNodeMap *pAttributes = parent->getAttributes();
		int nSize = pAttributes->getLength();
		for(int i = 0; i < nSize; ++i) {
			DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
			char *name = XMLString::transcode(pAttributeNode->getName());
			char *value = XMLString::transcode(pAttributeNode->getValue());
			if (strcmp(name, "ScanInName") == 0) {
				m_strScanInName  = value;
			} else if (strcmp(name, "ScanOutName") == 0) {
				m_strScanOutName = value;
			} else if (strcmp(name, "ScanClockName") == 0 ) {
                m_strScanClkName = value;
            } else if (strcmp(name, "ScanLength") == 0) {
#if defined(_MSC_VER)
				m_uiScanLength = _atoi64(value);
#else
				m_uiScanLength = atoll(value);
#endif
			} else if (strcmp(name, "ScanInversion") == 0) {
#if defined(_MSC_VER)
				m_uiScanLength = _atoi64(value);
#else
				m_uiScanInversion = atol(value);
#endif
			} else if (strcmp(name, "ChainName")== 0) {
                m_strChainName = value;
            }
            XMLString::release(&name);
			XMLString::release(&value);
		}
	} 
                     
}

string CSCCmdScanEntry::toString()
{
    string result;
    ostringstream ostr;

    ostr << "CSCCmdScanEntry::m_uiScanLength= "  << m_uiScanLength << endl;
    ostr << "CSCCmdScanEntry::m_uiScanInversion="<< m_uiScanInversion << endl;
    ostr << "CSCCmdScanEntry::m_strScanInName="  << m_strScanInName << endl;
    ostr << "CSCCmdScanEntry::m_strScanOutName=" << m_strScanOutName << endl;
    ostr << "CSCCmdScanEntry::m_strScanClkName=" << m_strScanClkName << endl;
    result = ostr.str();
	return result;
}

