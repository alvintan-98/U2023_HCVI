#include "CmdPatternMemCol.h"
#include "CSCGenericException.h"
#include "CSCShmooException.h"
#include "CFatalException.h"
#include "CWarningException.h"
#include "CmdNodeFactory.h"


using namespace std;

//##ModelId=41EC5EA00319
CSCCmdPatternMemCol::CSCCmdPatternMemCol()
{
    m_pPatternMem = new CSCCmdPatternMem();
}
   
//##ModelId=41EC5EA00373
CSCCmdPatternMemCol::~CSCCmdPatternMemCol()
{
    if( m_pPatternMem ) {
        delete m_pPatternMem;
        m_pPatternMem = 0;
    }
}

	
//##ModelId=41EC5EA1002B
CSCCmdPatternMemCol & CSCCmdPatternMemCol::operator=(const CSCCmdPatternMemCol& source)
{
    if (this != &source) {
        if( m_pPatternMem ){
            *m_pPatternMem = *(source.getPatternMem());
        }
    }
    return *this;

}
    
//##ModelId=41EC5EA1008F
void CSCCmdPatternMemCol::marshal(DOMElement *parent)
{

    if( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdScanMemCol::marshal - NULL pointer");
        e.setFormattedMessage( e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    CSCCmdResult::marshal( parent);    
    DOMDocument *doc = parent->getOwnerDocument();

    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    
    if ( m_pPatternMem) {             
             std::string name = nodeFactory->getObjName(m_pPatternMem->getObjType());
             DOMElement * subelem = doc->createElement(X(name.c_str()));
             parent->appendChild(subelem);
             m_pPatternMem->marshal(subelem);         
     }

}
     
//##ModelId=41EC5EA1014D
void CSCCmdPatternMemCol::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
         CSCErrorInvalidPointerException e("CSCCmdScanMemCol::unmarshal - Null pointer");
         e.setFormattedMessage(e.getFormat(), "Cmd Data Model");
         THROW_FORMAT(e);
     }


     CSCCmdResult::unmarshal(parent);
     DOMNode *subchild;
     CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
     for (subchild = parent->getFirstChild(); subchild != 0; subchild=subchild->getNextSibling()){
         // skip empty text node.
         if ( subchild->getNodeType() == DOMNode::TEXT_NODE ) {
             continue;
         }
         char * name = XMLString::transcode(((DOMElement *)subchild)->getTagName());
         CSCCmdResult *param = nodeFactory->getObject(name);
         if ( param == 0 ) {
            CSCErrorCmdInvalidParamException e("CSCCmdPatternLabelCol::umarshal-Invalid param");
            e.setFormattedMessage(e.getFormat(), "PatternLabelCol:", name, "eXMLObjectType");
            THROW_FORMAT(e);
         }
         param->unmarshal((DOMElement *) subchild);

         setPatternMem(static_cast<CSCCmdPatternMem *>(param));
             
         XMLString::release(&name);
     }
}
    
//##ModelId=41EC5EA101C6
cscCmdData::eXMLObjectType CSCCmdPatternMemCol::getObjType() const
{
    return cscCmdData::CmdPatternMemCol;
}
    
    
CSCCmdPatternMem *  CSCCmdPatternMemCol::getPatternMem() const
{
    return m_pPatternMem;
}

void CSCCmdPatternMemCol::setPatternMem( CSCCmdPatternMem *pPatternMem )
{
    if( m_pPatternMem ){
        delete m_pPatternMem;
        m_pPatternMem  = new CSCCmdPatternMem;
        *m_pPatternMem = *pPatternMem;
    }
}


string CSCCmdPatternMemCol::toString()
{
    string result;
    if( m_pPatternMem ){
        result += m_pPatternMem->toString();
    }
    return result;
}

