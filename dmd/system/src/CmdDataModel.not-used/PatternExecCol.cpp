#include <iostream>
#include "CmdNodeFactory.h"
#include "PatternExecCol.h"
#include "PatternBurst.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CSCSpecExprException.h"
#include <sstream>
#include "serialization.h"
#include <cstring>

using namespace std;
using namespace cscCmdData;

//for stdOut display.
string CSCPatternExecCol::toString()
{
    ostringstream ostr;
    ostr<<"PatternExec Collection:"<<endl;
    map<string, CSCPatternExec *>::iterator pos;
    for ( pos = m_patternExecs.begin(); pos != m_patternExecs.end(); ++pos ) {
        ostr<<(pos->second)->toString()<<endl;
    }

    map<string, CSCPatternBurst *>::iterator bpos;
    for ( bpos = m_patternBursts.begin(); bpos != m_patternBursts.end(); ++bpos ) {
        ostr<<(bpos->second)->toString()<<endl;
    }

    m_buffer = ostr.str();
	return m_buffer;
}

//marshal the data into XML doc. 
//<PatternExecCol>
//        <PatternExec Name = 'tmode_slow' 
//              Timing = 'dpinTiming'
//              DCLevels = 'dpinLevels'
//              PatternBurst = "burst1">
//              <Category> 'tmode_slow' \Category>
//              <Selector> 'tmode_mix'\Selector>
//        <\PatternExec>
//        <PatternBurst Name = 'burst1'>
//              <PatList> 'pat1' 'pat2' 'pat3'<\PatList>
//        <\PatternBurst>
//<\PatternExecCol>       

void CSCPatternExecCol::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCPatternExecCol::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCCmdResult::marshal(elem);    
    DOMDocument *doc = elem->getOwnerDocument();
   
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    if ( !m_patternExecs.empty() ) {
        map<string, CSCPatternExec *>::iterator pos;
		for ( pos = m_patternExecs.begin(); pos != m_patternExecs.end(); ++pos ) {
	   		CSCPatternExec patternExec;
	    	std::string name = nodeFactory->getObjName(patternExec.getObjType());
	    	DOMElement * subelem = doc->createElement(X(name.c_str()));
	    	elem->appendChild(subelem);
	    	(pos->second)->marshal(subelem);
		}
    }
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

//marshal the data into XML doc. 
//<PatternExecCol>
//        <PatternExec Name = 'tmode_slow'
//              Timing = 'dpinTiming'
//              DCLevels = 'dpinLevels'
//              PatternBurst = "burst1">
//              <Category> 'tmode_slow' <\Category>
//              <Selector> 'tmode_mix' <\Selector>
//        <\PatternExec>
//        <PatternBurst Name = 'burst1'>
//              <PatList> 'pat1' 'pat2' 'pat3' <\PatList>
//        <\PatternBurst>
//<\PatternExecCol>                  
void CSCPatternExecCol::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCPatternExecCol::unmarshal - Null pointer");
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
           CSCErrorCmdInvalidParamException e("CSCPatternExec::umarshal-Invalid param");
           e.setFormattedMessage(e.getFormat(), "PatternExec:", name, "eXMLObjectType");
           THROW_FORMAT(e);
        }
		param->unmarshal((DOMElement *) subchild);
        if (dynamic_cast<CSCPatternExec *>(param) != 0) {
            if (addPatternExec((CSCPatternExec *)param) == false ) {
                // can not add it. need release the memory.
                delete param;
            }
        }
        else {
            if (addPatternBurst((CSCPatternBurst*)param) == false ) {
                delete param;
            }
        }
        XMLString::release(&name);
    }
}

void CSCPatternExecCol::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        mapIO<string, CSCPatternExec>::writeValueToRef(stream, m_patternExecs, pParam);
        mapIO<string, CSCPatternBurst>::writeValueToRef(stream, m_patternBursts, pParam);
    }
    else
    {
        //clear();
        //mapIO<string, CSCPatternExec>::readValueToRef(stream, m_patternExecs, pParam);
        //mapIO<string, CSCPatternBurst>::readValueToRef(stream, m_patternBursts, pParam);

        int        iSize;
        string     patExecName, patBurstName;
        CSCPatternExec *patExec;
        CSCPatternBurst *patBurst;

        map<string, CSCPatternExec *>::iterator pos;
        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)  // check for duplicate pattern exec name at link time
        {
            readStream(stream, patExecName);
            patExec = new CSCPatternExec; 
            patExec->serialize(stream, false, pParam);

	     if ((pos = m_patternExecs.find(patExecName)) == m_patternExecs.end()) { // not found
                m_patternExecs[patExecName] = patExec;
            } else {
                if (!pos->second->isMatch(patExec)) { 
                    delete patExec;
                    CSCErrorDuplicateDefine e("CSCPatternExecCol::serialize()");
                    e.setFormattedMessage(e.getFormat(), patExecName.c_str(), 
                    "PatternExec name is duplicate");
                    THROW_FORMAT(e);
                }
                delete patExec;
            }
        }

        map<string, CSCPatternBurst *>::iterator pos2;
        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)  // check for duplicate pattern burst name at link time
        {
            readStream(stream, patBurstName);
            patBurst = new CSCPatternBurst;
            patBurst->serialize(stream, false, pParam);
            if ((pos2 = m_patternBursts.find(patBurstName)) == m_patternBursts.end()) { // not found
                m_patternBursts[patBurstName] = patBurst;
            } else {
                if (!pos2->second->isMatch(patBurst)) { 
                    delete patBurst;
                    CSCErrorDuplicateDefine e("CSCPatternExecCol::serialize()");
                    e.setFormattedMessage(e.getFormat(), patBurstName.c_str(), 
                    "PatternBurst name is duplicate"); 
                    THROW_FORMAT(e);
                }
                delete patBurst;
            }
        }

    }
}


CSCPatternExecCol::CSCPatternExecCol()
{
	m_patternExecs.clear();
    m_patternBursts.clear();
}
                        
CSCPatternExecCol::~CSCPatternExecCol()
{
    clear();
}

void CSCPatternExecCol::clear()
{
    map<string, CSCPatternExec *>::iterator pos;
    for ( pos = m_patternExecs.begin(); pos != m_patternExecs.end(); ++pos) {
	    if ( pos->second) {
		    delete(pos->second);
	    }
    }
    m_patternExecs.clear();
    map<string, CSCPatternBurst *>::iterator bpos;
    for ( bpos = m_patternBursts.begin(); bpos != m_patternBursts.end(); ++bpos) {
	    if ( bpos->second) {
		    delete(bpos->second);
	    }
    }
    m_patternBursts.clear();
}


bool CSCPatternExecCol::addPatternExec(CSCPatternExec *patternExec)
{
    map<string, CSCPatternExec *>::iterator pos;
    if ( (pos = m_patternExecs.find(patternExec->getName())) == m_patternExecs.end()) {
        m_patternExecs[patternExec->getName()] = patternExec;
        return true;
    }
    else {
        return false;
    }
}


bool CSCPatternExecCol::addPatternBurst(CSCPatternBurst *patternBurst)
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


void CSCPatternExecCol::copyData(const CSCPatternExecCol &inData)
{
    // copy patternExec
    map<string, CSCPatternExec *>::const_iterator pos;
    const map<string, CSCPatternExec *> &patternExecs = inData.getPatternExecs();
    CSCPatternExec * patternExec;
    m_patternExecs.clear();
    for ( pos = patternExecs.begin(); pos != patternExecs.end(); ++pos ) {
        patternExec = new CSCPatternExec;
        *patternExec = *(pos->second);
        addPatternExec(patternExec);
    }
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


CSCPatternExecCol &CSCPatternExecCol::operator=(const CSCPatternExecCol &inData)
{
    if ( &inData != this ) {
        copyData(inData);
    }
    return *this;
}


std::string CSCPatternExecCol::toSTILString()const
{ 
	ostringstream ostr;
	
	std::map<std::string, CSCPatternExec *>::const_iterator pos;
	for ( pos = m_patternExecs.begin(); pos != m_patternExecs.end(); ++pos ) {
		ostr << (pos->second)->toSTILString() <<endl;
	}
	
 	std::string stilStr = ostr.str();
	return stilStr;
}

