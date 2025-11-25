#include <iostream>
#include "CmdNodeFactory.h"
#include "PatternBurstCol.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CSCSpecExprException.h"
#include <sstream>

using namespace std;
using namespace cscCmdData;

//marshal the data into XML doc. 
//<PatternBurst>
//        <PatternBurst Name = 'burst1'>
//              <PatList> 'pat1' 'pat2' 'pat3'<\PatList>
//        <\PatternBurst>
//<\PatternBurst>       

void CSCPatternBurstCol::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCPatternBurstCol::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCCmdResult::marshal(elem);    
    DOMDocument *doc = elem->getOwnerDocument();
   
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    if ( !m_patternBursts.empty() ) {
        map<string, CSCPatternBurst *>::iterator pos;
        for ( pos = m_patternBursts.begin(); pos != m_patternBursts.end(); ++pos ) {
            std::string name = nodeFactory->getObjName(pos->second->getObjType()); 
            DOMElement * subelem = doc->createElement(X(name.c_str())); 
            elem->appendChild(subelem); 
            (pos->second)->marshal(subelem); 
        }
    }
}

     
void CSCPatternBurstCol::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCPatternBurstCol::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Cmd Data Model");
        THROW_FORMAT(e);
    }

    CSCCmdResult::unmarshal(elem);
    DOMNode *subchild;
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    for (subchild = elem->getFirstChild(); subchild != 0; subchild=subchild->getNextSibling()){
    // skip empty text node.
        if ( subchild->getNodeType() == DOMNode::TEXT_NODE ) {
            continue;
        }
        char * name = XMLString::transcode(((DOMElement *)subchild)->getTagName());
        CSCCmdResult *param = nodeFactory->getObject(name);
        if ( param == 0 ) {
           CSCErrorCmdInvalidParamException e("CSCPatternBurst::umarshal-Invalid param");
           e.setFormattedMessage(e.getFormat(), "PatternExec:", name, "eXMLObjectType");
           THROW_FORMAT(e);
        }
		param->unmarshal((DOMElement *) subchild);
        if (dynamic_cast<CSCPatternBurst *>(param) != 0) {
            if (addPatternBurst((CSCPatternBurst *)param) == false ) {
                // can not add it. need release the memory.
                delete param;
            }
        }

        XMLString::release(&name);
    }
}

CSCPatternBurstCol::CSCPatternBurstCol()
{
    m_patternBursts.clear();
}
                        
CSCPatternBurstCol::~CSCPatternBurstCol()
{
    map<string, CSCPatternBurst *>::iterator bpos;
    for ( bpos = m_patternBursts.begin(); bpos != m_patternBursts.end(); ++bpos) {
	    if ( bpos->second) {
		    delete(bpos->second);
	    }
    }
    m_patternBursts.clear();

}

bool CSCPatternBurstCol::addPatternBurst(CSCPatternBurst *patternBurst)
{
    map<string, CSCPatternBurst *>::iterator pos;
    if ( (pos = m_patternBursts.find(patternBurst->getName())) == m_patternBursts.end()) {
        m_patternBursts[patternBurst->getName()] = patternBurst;
        return true;
    }
    else {
        return false;
    }
}


void CSCPatternBurstCol::copyData(const CSCPatternBurstCol &inData)
{
    // copy pattern Burst.
    map<string, CSCPatternBurst *>::const_iterator bpos;
    const map<string, CSCPatternBurst *> &patternBursts = inData.getPatternBursts();
    CSCPatternBurst * patternBurst;
    m_patternBursts.clear();
    for ( bpos = patternBursts.begin(); bpos != patternBursts.end(); ++bpos ) {
        patternBurst = new CSCPatternBurst;
        *patternBurst = *(bpos->second);
        addPatternBurst(patternBurst);
    }
}


CSCPatternBurstCol &CSCPatternBurstCol::operator=(const CSCPatternBurstCol &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}


std::string CSCPatternBurstCol::toSTILString()const
{ 
	ostringstream ostr;
	
	std::map<std::string, CSCPatternBurst *>::const_iterator pos;
	for ( pos = m_patternBursts.begin(); pos != m_patternBursts.end(); ++pos ) {
		ostr << (pos->second)->toSTILString() <<endl;
	}
	
 	std::string stilStr = ostr.str();
	return stilStr;
}


