#include "CmdPatternLabelCol.h"
#include "CSCGenericException.h"
#include "CSCShmooException.h"
#include "CFatalException.h"
#include "CWarningException.h"
#include "CmdNodeFactory.h"

using namespace std;    
    
//##ModelId=41E8136E013F
CSCCmdPatternLabelCol::CSCCmdPatternLabelCol()
{
}

//##ModelId=41E8136E0140
CSCCmdPatternLabelCol:: ~CSCCmdPatternLabelCol()
{   
    vector<CSCCmdPatternLabel *>::iterator pos;
    for( pos  = m_vecPatLabel.begin();
         pos != m_vecPatLabel.end();
         ++pos ) {      
        if( *pos ) {        
            delete *pos;
            *pos = 0;
        }
    }
    m_vecPatLabel.clear();

}


//##ModelId=41E8136E0149
CSCCmdPatternLabelCol& CSCCmdPatternLabelCol::operator= (const CSCCmdPatternLabelCol& source) 
{
    if (this != &source) {
        vector<CSCCmdPatternLabel *>::iterator pos;
        vector<CSCCmdPatternLabel *> vecPatLabel= source.getVecPatternLabel();
        m_vecPatLabel.clear();
        for( pos  = vecPatLabel.begin();
             pos != vecPatLabel.end();
             ++pos ) {
            addPatternLabel( *pos );        
        }        
    }
    return *this;
}

//##ModelId=41E8136E015D
cscCmdData::eXMLObjectType CSCCmdPatternLabelCol::getObjType() const
{
    return cscCmdData::CmdPatternLabelCol;
}


//##ModelId=41E8136E014B
void CSCCmdPatternLabelCol::marshal(DOMElement *parent)
{
    if( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdPatternLabelCol::marshal - NULL pointer");
        e.setFormattedMessage( e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    CSCCmdResult::marshal( parent);    
    DOMDocument *doc = parent->getOwnerDocument();

    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    vector<CSCCmdPatternLabel *>::iterator pos;
    if ( !m_vecPatLabel.empty() ) {
         for ( pos =  m_vecPatLabel.begin(); 
               pos != m_vecPatLabel.end(); 
               ++pos ) {
             CSCCmdPatternLabel patternLabel;
             std::string name = nodeFactory->getObjName(patternLabel.getObjType());
             DOMElement * subelem = doc->createElement(X(name.c_str()));
             parent->appendChild(subelem);
             (*pos)->marshal(subelem);
         }
     }
  
}

//##ModelId=41E8136E0155
void CSCCmdPatternLabelCol::unmarshal(DOMElement *parent)
{
   if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdPatternLabelCol::unmarshal - Null pointer");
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
		
        addPatternLabel((CSCCmdPatternLabel *)param);
		delete param;
        XMLString::release(&name);
    }
}


//##ModelId=41E8136E0172
bool CSCCmdPatternLabelCol::addPatternLabel( CSCCmdPatternLabel *pInPatLabel ) 
{
    // duplicate label is checking during STL compilation time
    // and addLabel API
    CSCCmdPatternLabel *pPatLabel = new CSCCmdPatternLabel();
    *pPatLabel = *pInPatLabel;
    m_vecPatLabel.push_back( pPatLabel);
    return true;
}


//##ModelId=41E8136E017B
vector<CSCCmdPatternLabel *> CSCCmdPatternLabelCol::getVecPatternLabel() const
{
    return m_vecPatLabel;
}

  
string CSCCmdPatternLabelCol::toString()
{
    string result;

    std::vector<CSCCmdPatternLabel *>::iterator pos;
    for( pos  = m_vecPatLabel.begin();
         pos != m_vecPatLabel.end();
         ++pos ) {
        result += (*pos)->toString();
    }

    return result;
}
