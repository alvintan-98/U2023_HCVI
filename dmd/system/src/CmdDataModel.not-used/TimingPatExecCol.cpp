#include <iostream>
#include "CmdNodeFactory.h"
#include "TimingPatExecCol.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CSCSpecExprException.h"
#include <sstream>
#include "serialization.h"
#include <cstring>
#include "OutputImpl.h"


using namespace std;
using namespace cscCmdData;

//for stdOut display.
string CSCTimingPatternExecCol::toString()
{
    ostringstream ostr;
    ostr<<"TimingPatternExec Collection:"<<endl;
    map<string, CSCPatternExec *>::iterator pos;
    for ( pos = m_patternExecs.begin(); pos != m_patternExecs.end(); ++pos ) {
        ostr<<(pos->second)->toString()<<endl;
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

void CSCTimingPatternExecCol::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCTimingPatternExecCol::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "CSCTimingPatternExecCol");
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
void CSCTimingPatternExecCol::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCTimingPatternExecCol::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "CSCTimingPatternExecCol");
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
           CSCErrorCmdInvalidParamException e("CSCTimingPatternExec::umarshal-Invalid param");
           e.setFormattedMessage(e.getFormat(), "TimingPatternExec:", name, "eXMLObjectType");
           THROW_FORMAT(e);
        }
	param->unmarshal((DOMElement *) subchild);
        XMLString::release(&name);
    }
}

void CSCTimingPatternExecCol::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave) // write to stream
    {
        mapIO<string, CSCPatternExec>::writeValueToRef(stream, m_patternExecs, pParam);
    }
    else// read from stream
    {
        int        iSize;
        string     timingName;
        CSCPatternExec *patExec;

        map<string, CSCPatternExec *>::iterator pos;
        // we only keep the first one if the timing name alreay exists
        readStream(stream, iSize);
        for (int i = 0; i < iSize; ++i)
        {
            readStream(stream, timingName);
            patExec = new CSCPatternExec;
            patExec->serialize(stream, false, pParam);
            if ((pos = m_patternExecs.find(timingName)) == m_patternExecs.end()) { // not found
                m_patternExecs[timingName] = patExec;
            } else {  // if duplicate timing name with different spec, save the names
                if (pos->second && pos->second->getName() != patExec->getName()) {
                    if ( CSCPatternExec::compareVectors(pos->second->getCats(), patExec->getCats()) &&
                         CSCPatternExec::compareVectors(pos->second->getSelectors(), patExec->getSelectors()) ) {
                    } else {
                        m_duplicateTimingName[timingName]="";;
                    }
                }
            }        
        }
    }
}


CSCTimingPatternExecCol::CSCTimingPatternExecCol()
{
	m_patternExecs.clear();
    m_duplicateTimingName.clear();
}
                        
CSCTimingPatternExecCol::~CSCTimingPatternExecCol()
{
    clear();
}

void CSCTimingPatternExecCol::clear()
{
    map<string, CSCPatternExec *>::iterator pos;
    for ( pos = m_patternExecs.begin(); pos != m_patternExecs.end(); ++pos) {
	    if ( pos->second) {
		    delete(pos->second);
            pos->second = 0;
	    }
    }
    m_patternExecs.clear();
    m_duplicateTimingName.clear();
}



