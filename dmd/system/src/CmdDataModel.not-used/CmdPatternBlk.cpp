#include <sstream>

#include "CmdPatternBlk.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdNodeFactory.h"


using namespace std;

//##ModelId=41E8136E004E
CSCCmdPatternBlk::CSCCmdPatternBlk():
    m_fileName(""),
    m_patternName(""),
    m_startAddr(0),
    m_size(0)
{
    m_pPatLabelCol  = new CSCCmdPatternLabelCol();
}

//##ModelId=41E8136E0050
CSCCmdPatternBlk::CSCCmdPatternBlk(const CSCCmdPatternBlk& source) 
{
    m_fileName      = source.m_fileName;
    m_patternName   = source.m_patternName ;
    m_startAddr     = source.m_startAddr ;
    m_size          = source.m_size ;  
    m_pPatLabelCol  = new CSCCmdPatternLabelCol;
    CSCCmdPatternLabelCol *pPatLabelCol = source.getPatternLabelCol();
    *m_pPatLabelCol =  *pPatLabelCol;
}


//##ModelId=41E8136E0059
CSCCmdPatternBlk& CSCCmdPatternBlk::operator=(const CSCCmdPatternBlk& source) 
{
    if (this != &source) {
        m_fileName = source.m_fileName;
        m_patternName = source.m_patternName ;
        m_startAddr = source.m_startAddr ;
        m_size = source.m_size ;        
        CSCCmdPatternLabelCol *pPatLabelCol = source.getPatternLabelCol();
        *m_pPatLabelCol  = *pPatLabelCol;           		
    }
    return *this;
}
    

//##ModelId=41E8136E0062
void CSCCmdPatternBlk::marshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdPatternBlk::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

    CSCCmdResult::marshal(parent);
    DOMDocument *doc = parent->getOwnerDocument();    
  
  	parent->setAttribute(X("FileName"), X(m_fileName.c_str()));
	parent->setAttribute(X("PatternName"), X(m_patternName.c_str()));
	char data[256];
	lltoStr(m_startAddr, data);
	parent->setAttribute(X("Addr"), X(data));
	lltoStr(m_size, data);
	parent->setAttribute(X("Size"), X(data));


    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    if ( m_pPatLabelCol ) {
	    	std::string name = nodeFactory->getObjName(m_pPatLabelCol->getObjType());
	    	DOMElement * subelem = doc->createElement(X(name.c_str()));
	    	parent->appendChild(subelem);
	    	m_pPatLabelCol->marshal(subelem);
    }

}

//##ModelId=41E8136E006C
void CSCCmdPatternBlk::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdPatternBlk::marshal - Null pointer");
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
			if (strcmp(name, "FileName") == 0) {
				m_fileName = value;
			} else if (strcmp(name, "PatternName") == 0) {
				m_patternName = value;
			} else if (strcmp(name, "Addr") == 0) {
#if defined(_MSC_VER)
				m_startAddr = _atoi64(value);
#else
				m_startAddr = atoll(value);
#endif
			} else if (strcmp(name, "Size") == 0) {
#if defined(_MSC_VER)
				m_size = _atoi64(value);
#else
				m_size = atoll(value);
#endif
			}
            XMLString::release(&name);
			XMLString::release(&value);
		}
        CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
        for (DOMNode *child = parent->getFirstChild(); child != 0; child = child->
           getNextSibling()) {
             if (child->getNodeType() == DOMNode::TEXT_NODE) {
                 continue;
             }
             char *name = XMLString::transcode(((DOMElement *)child)->getTagName());
             CSCCmdResult *param = nodeFactory->getObject(name);
             param->unmarshal((DOMElement *)child);
             setPatLabelCol( static_cast<CSCCmdPatternLabelCol*> (param) );
			 delete param;
             //add(static_cast<CSCCmdPatternBlk*>(param));
             XMLString::release(&name);
         }
	}                  
}


//##ModelId=41E8136E00C9
void CSCCmdPatternBlk::clear()
{
    if( m_pPatLabelCol ) {
    
        delete m_pPatLabelCol;
        m_pPatLabelCol =0;
    }
}


//##ModelId=41E8136E00C7
void CSCCmdPatternBlk::setPatLabelCol( CSCCmdPatternLabelCol* pLabelCol )
{
    if (m_pPatLabelCol != 0) {
        delete m_pPatLabelCol;
    }
    m_pPatLabelCol  = new CSCCmdPatternLabelCol();
    *m_pPatLabelCol = *pLabelCol;
}


string CSCCmdPatternBlk::toString()
{
    string result;
    ostringstream ostr;
    ostr << "CSCCmdPatternBlk::m_fileName= " << m_fileName << endl;
    ostr << "CSCCmdPatternBlk::m_patternName= " << m_patternName << endl;
    ostr << "CSCCmdPatternBlk::m_startAddr= " << m_startAddr << endl;
    ostr << "CSCCmdPatternBlk::m_size= " << m_size << endl;

    result = ostr.str();
    if ( m_pPatLabelCol ) {
        result += m_pPatLabelCol->toString();
    }

    return result;
}
