#include "CmdScanMemCol.h"
#include "CSCGenericException.h"
#include "CSCShmooException.h"
#include "CFatalException.h"
#include "CWarningException.h"
#include "CmdNodeFactory.h"


using namespace std;    
    
//##ModelId=41E8136E0352
CSCCmdScanMemCol::CSCCmdScanMemCol()
{
}

//##ModelId=41E8136E0353
CSCCmdScanMemCol:: ~CSCCmdScanMemCol()
{   

    vector<CSCCmdScanEntry *>::iterator pos;    
    for( pos  = m_vecScanEntry.begin();
         pos != m_vecScanEntry.end();
         ++pos ) {      
        if( *pos ){        
            delete (*pos);
            *pos = 0;
        }
    }
    m_vecScanEntry.clear();

}



//##ModelId=41E8136E035D
CSCCmdScanMemCol& CSCCmdScanMemCol::operator= (const CSCCmdScanMemCol& source) 
{
    
    if (this != &source) {
        vector<CSCCmdScanEntry *>::iterator pos;
        vector<CSCCmdScanEntry *> vecScanEntry= source.getVecScanEntry();

        m_vecScanEntry.clear();
        for( pos  = vecScanEntry.begin();
             pos != vecScanEntry.end();
             ++pos ) {
            addScanEntry( *pos );        
        }     
    }
    return *this;
}

//##ModelId=41E8136E0372
cscCmdData::eXMLObjectType CSCCmdScanMemCol::getObjType() const
{
    return cscCmdData::CmdScanMemCol;
}


//##ModelId=41E8136E0366
void CSCCmdScanMemCol::marshal(DOMElement *parent)
{
    if( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdPatternMemCol::marshal - NULL pointer");
        e.setFormattedMessage( e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    CSCCmdResult::marshal( parent);    
    DOMDocument *doc = parent->getOwnerDocument();

    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    vector<CSCCmdScanEntry *>::iterator pos;
    
    if ( !m_vecScanEntry.empty() ) {
         for ( pos =  m_vecScanEntry.begin(); 
               pos != m_vecScanEntry.end(); 
               ++pos ) {
             CSCCmdScanEntry scanEntry;
             std::string name = nodeFactory->getObjName(scanEntry.getObjType());
             DOMElement * subelem = doc->createElement(X(name.c_str()));
             parent->appendChild(subelem);
             (*pos)->marshal(subelem);
         }
     }
    
  
}

//##ModelId=41E8136E0369
void CSCCmdScanMemCol::unmarshal(DOMElement *parent)
{
   if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdPatternMemCol::unmarshal - Null pointer");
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
		
        if ( addScanEntry(static_cast<CSCCmdScanEntry *>(param)) == false) {
            delete param;
        }
        XMLString::release(&name);
    }
}


//##ModelId=41E8136E037D
std::vector<CSCCmdScanEntry *> CSCCmdScanMemCol::getVecScanEntry() const
{
    return m_vecScanEntry;
}

//##ModelId=41E8136E037B
bool CSCCmdScanMemCol::addScanEntry( CSCCmdScanEntry *pInScanEntry )
{
    CSCCmdScanEntry *pScanEntry = new CSCCmdScanEntry();
    *pScanEntry = *pInScanEntry;
    m_vecScanEntry.push_back( pScanEntry );
    m_mappedScanEntry[pInScanEntry->getChainName()] = pInScanEntry;
    return true;
}

string CSCCmdScanMemCol::toString()
{
    string result;
    vector<CSCCmdScanEntry *>::iterator pos;
    for(  pos =  m_vecScanEntry.begin(); 
          pos != m_vecScanEntry.end(); 
          ++pos ) {
        result += (*pos)->toString();
    }
    return result;
}

