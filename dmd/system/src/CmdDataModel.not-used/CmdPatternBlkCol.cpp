#include "CmdPatternBlkCol.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdNodeFactory.h"

using namespace std;

//##ModelId=41EF072A01DA
CSCCmdPatternBlkCol::~CSCCmdPatternBlkCol() 
{
    std::vector<CSCCmdPatternBlk*>::iterator pos;
    for ( pos = m_patternBlk.begin(); 
          pos != m_patternBlk.end(); ++pos) {
        if( *pos ){        
            delete *pos;
            *pos = 0;
        }
            
    }
    m_patternBlk.clear();
    m_mappedPatternBlk.clear();
}
                     
//##ModelId=41EF072A01E5
void CSCCmdPatternBlkCol::marshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdPatternBlkCol::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	DOMDocument *doc = parent->getOwnerDocument();;
	CSCCmdResult::marshal(parent);
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (std::vector<CSCCmdPatternBlk*>::iterator pos = m_patternBlk.begin();
	  pos != m_patternBlk.end(); ++pos) {
		std::string name = nodeFactory->getObjName((*pos)->getObjType());
		DOMElement * elem = doc->createElement(X(name.c_str()));
		(*pos)->marshal(elem);
		parent->appendChild(elem);
	}
}

//##ModelId=41EF072A01F0
void CSCCmdPatternBlkCol::unmarshal(DOMElement *parent)
{
	if (parent == 0) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdPatternBlkCol::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (DOMNode *child = parent->getFirstChild(); child != 0; child = child->
	  getNextSibling()) {
		if (child->getNodeType() == DOMNode::TEXT_NODE) {
			continue;
		}
		char *name = XMLString::transcode(((DOMElement *)child)->getTagName());
		CSCCmdResult *param = nodeFactory->getObject(name);
		param->unmarshal((DOMElement *)child);
		add(static_cast<CSCCmdPatternBlk*>(param));
		XMLString::release(&name);
	}
}

string CSCCmdPatternBlkCol::toString()
{
    string result;
    vector<CSCCmdPatternBlk*>::const_iterator pos;
    for( pos =   m_patternBlk.begin();
         pos !=  m_patternBlk.end();
         ++pos ){
        result += (*pos)->toString();
    }
    return result;
}
