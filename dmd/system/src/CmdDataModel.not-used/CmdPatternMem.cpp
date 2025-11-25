#include "CmdPatternMem.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CSCShmooException.h"
#include "CFatalException.h"
#include "CWarningException.h"
#include "CmdNodeFactory.h"


using namespace std;

//##ModelId=41E8136E01AD
CSCCmdPatternMem::CSCCmdPatternMem()
{
    m_pScanMemCol = new CSCCmdScanMemCol();
    m_pPatternBlkCol = new CSCCmdPatternBlkCol();    
}

//##ModelId=41E8136E01B7
CSCCmdPatternMem::~CSCCmdPatternMem()
{
    if( m_pScanMemCol ){
        delete m_pScanMemCol;
        m_pScanMemCol =0;    
    }

    if( m_pPatternBlkCol ) {
        delete m_pPatternBlkCol;
        m_pPatternBlkCol = 0;
    }

}


//##ModelId=41E8136E01C1
CSCCmdPatternMem & CSCCmdPatternMem::operator=(const CSCCmdPatternMem& source)
{
    if (this != &source) {

        CSCCmdScanMemCol *pScanMemCol = source.getScanMemCol();
        *m_pScanMemCol = *pScanMemCol;

        CSCCmdPatternBlkCol *pPatternBlkCol = source.getPatternBlkCol();
        *m_pPatternBlkCol = *pPatternBlkCol;

    }
    return *this;
}

//##ModelId=41E8136E01C3
void CSCCmdPatternMem::marshal(DOMElement *parent)
{

	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdPatternEntry::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

    CSCCmdResult::marshal(parent);
    DOMDocument *doc = parent->getOwnerDocument();    
  
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    if ( m_pPatternBlkCol ) {
	    	string name = nodeFactory->getObjName(m_pPatternBlkCol->getObjType());
	    	DOMElement * subelem = doc->createElement(X(name.c_str()));
	    	parent->appendChild(subelem);
	    	m_pPatternBlkCol->marshal(subelem);
    }


    if ( m_pScanMemCol ) {
	    	std::string name = nodeFactory->getObjName(m_pScanMemCol->getObjType());
	    	DOMElement * subelem = doc->createElement(X(name.c_str()));
	    	parent->appendChild(subelem);
	    	m_pScanMemCol->marshal(subelem);
    }
}

//##ModelId=41E8136E01CD
void CSCCmdPatternMem::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdPatternEntry::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);

    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    string strScanMemColName = nodeFactory->getObjName(m_pScanMemCol->getObjType());
    string strPatternTblName = nodeFactory->getObjName(m_pPatternBlkCol->getObjType());

	for (DOMNode *child = parent->getFirstChild(); child != 0; 
                  child = child->getNextSibling()) {
		if (child->getNodeType() == DOMNode::TEXT_NODE) {
			continue;
		}
		char *tagName = XMLString::transcode(((DOMElement *)child)->getTagName());
		CSCCmdResult *param = nodeFactory->getObject(tagName);
       
		param->unmarshal((DOMElement *)child);
		//add(static_cast<CSCCmdPatternEntry*>(param));
        if( strcmp(tagName, strScanMemColName.c_str()  )== 0 ) {
            setScanCol( static_cast<CSCCmdScanMemCol *> (param) );
        } else if ( strcmp(tagName, strPatternTblName.c_str())== 0 ) {
            setPatternBlkCol( static_cast<CSCCmdPatternBlkCol *> (param) );
        }
		XMLString::release(&tagName);
	}       
}

//##ModelId=41E8136E01D7
cscCmdData::eXMLObjectType CSCCmdPatternMem::getObjType() const
{
    return cscCmdData::CmdPatternMem;
}
 
//##ModelId=41E8136E01E0
bool CSCCmdPatternMem::setScanCol( CSCCmdScanMemCol *pScanCol )
{
    if( m_pScanMemCol ) {
        delete m_pScanMemCol;
        m_pScanMemCol  = new CSCCmdScanMemCol();
        *m_pScanMemCol = *pScanCol;
        return true;
    }
    return false;
}

//##ModelId=41E8136E01E2
bool CSCCmdPatternMem::setPatternBlkCol( CSCCmdPatternBlkCol *pPatternBlkCol)
{
    if( m_pPatternBlkCol ) {
        delete m_pPatternBlkCol;
        m_pPatternBlkCol  = new CSCCmdPatternBlkCol();
        *m_pPatternBlkCol = *pPatternBlkCol;
        return true;
    }
    return false;
}

//##ModelId=41E8136E01EA
CSCCmdScanMemCol * CSCCmdPatternMem::getScanMemCol() const
{
    return m_pScanMemCol;
}
 
//##ModelId=41E8136E01F3
CSCCmdPatternBlkCol * CSCCmdPatternMem::getPatternBlkCol() const
{
    return m_pPatternBlkCol;
}

string CSCCmdPatternMem::toString()
{
    string result;
    if( m_pPatternBlkCol ) {
        result += m_pPatternBlkCol->toString();
    }
    if( m_pScanMemCol ) {    
        result +=m_pScanMemCol->toString();
    }
    return result;
}
