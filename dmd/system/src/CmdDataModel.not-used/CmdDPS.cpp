#include <sstream>
#include "CmdDPS.h"
#include "CmdNodeFactory.h"
#include <string>
#include <xercesc/util/XMLString.hpp>
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CSCSTILUtils.h"

#if defined(_MSC_VER)
#pragma warning(disable : 4100)
#endif

using namespace std;
using namespace CSC::DMD;


CSCCmdDPS::CSCCmdDPS()
{
        m_dpsName.clear();
        m_patExecName.clear();
        m_DPS.clear();
        m_delayExpr.clear();
        m_delay = 0;
        m_stilMap.clear(); 
}
CSCCmdDPS::~CSCCmdDPS()
{
    map<string, CSCCmdDPSPerSignal *>::iterator pos;
    for ( pos = m_DPS.begin(); pos != m_DPS.end(); ++pos) {
        delete pos->second;
    }
    m_DPS.clear();
    m_delayExpr.clear();
    m_delay = 0;
    m_stilMap.clear(); 
}
// Marshal and Unmarshal have to be exaclly same order. 
// This way does not check for each attribute name and help on speed.
void CSCCmdDPS::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdDPS::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMDocument *doc = elem->getOwnerDocument();
    // marshal the base class.
    CSCCmdResult::marshal(elem);
    char data[256];

    if ( !m_dpsName.empty()) {
        elem->setAttribute(X("DPS"), X(m_dpsName.c_str()));
    }
    if ( !m_patExecName.empty()) {
        elem->setAttribute(X("PatExec"), X(m_patExecName.c_str()));
    }
    if ( !m_delayExpr.empty()) {
        elem->setAttribute(X("UserDelayExpr"), X(m_delayExpr.c_str()));
        ftoStr(m_delay, data);
        elem->setAttribute(X("UserDelay"), X(data));
    }

    map<string, CSCCmdDPSPerSignal *>::iterator pos;
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    for ( pos = m_DPS.begin(); pos != m_DPS.end(); ++pos) {
        string objName = nodeFactory->getObjName(pos->second->getObjType()); 
        DOMElement * subelem = doc->createElement(X(objName.c_str())); 
        pos->second->marshal(subelem); 
        elem->appendChild(subelem); 
    }
}
void CSCCmdDPS::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdDPS::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }
    CSCCmdResult::unmarshal(elem);
    if ( elem->hasAttributes()) {
        DOMNamedNodeMap *pAttributes = elem->getAttributes();
        int nSize = pAttributes->getLength();
        for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
	        // get attribute name
	        char *name = XMLString::transcode(pAttributeNode->getName());
	        char *value = XMLString::transcode(pAttributeNode->getValue());
            if ( !strcmp(name, "DPS")) {
                m_dpsName = value;
            }
            else if ( !strcmp(name, "PatExec")) {
                m_patExecName = value;
            }
            else if ( !strcmp(name, "UserDelayExpr")) {
                m_delayExpr = value;
            }
            else if ( !strcmp(name, "UserDelay")) {
                m_delay = atof(value);
            }
	        XMLString::release(&name);
	        XMLString::release(&value);
	    }
    }
            
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    DOMNode *subchild;
    for (subchild = elem->getFirstChild(); subchild != 0;
        subchild=subchild->getNextSibling()){
        // skip empty text node.
        if ( subchild->getNodeType() == DOMNode::TEXT_NODE ) {
            continue;
        }
        DOMElement *subelem = (DOMElement *)subchild; 
        char * name = XMLString::transcode(subelem->getTagName()); 
        CSCCmdResult *param = nodeFactory->getObject(name); 
        if ( param == 0 ) { 
            CSCErrorCmdInvalidParamException e("CSCCmdDPS::umarshal-Invalid param"); 
            e.setFormattedMessage(e.getFormat(), "CmdDPS:", name,"eXMLObjectType"); 
            THROW_FORMAT(e);
        }
        param->unmarshal(subelem);
        if ( addDPSPerSignal((CSCCmdDPSPerSignal *)param) == false ) {
            delete param; 
        }
        XMLString::release(&name);
    }
}

bool
CSCCmdDPS::addDPSPerSignal(CSCCmdDPSPerSignal *DPS)
{
    map<string, CSCCmdDPSPerSignal *>::iterator pos;
    if ( (pos = m_DPS.find(DPS->getSignal()->getName())) != m_DPS.end()) {
        // same signal only can define once.
        return false;
    }
    else {
        m_DPS.insert(make_pair(DPS->getSignal()->getName(), DPS));
    }
    return true;
}

bool
CSCCmdDPS::isMatch(CSCCmdDPS *DPS)
{
    map<string, CSCCmdDPSPerSignal *> cDPS;
    cDPS = DPS->getDPSMap();
    if ( m_DPS.size() != cDPS.size() ) {
        return false;
    }
    map<string, CSCCmdDPSPerSignal *>::iterator pos, cpos;
    for ( pos = m_DPS.begin(), cpos = cDPS.begin(); pos != m_DPS.end(); ++pos, ++cpos) {
        if ( pos->first != cpos->first ) {
                return false;
        }
        if ( pos->second->isMatch(cpos->second) == false ) {
            return false;
        }
    }
    return true;
}

std::string CSCCmdDPS::toSTILString()const
{
	ostringstream ostr;
	ostr << "UserDPS " << CSC::STIL::quoteName(m_dpsName) << " {"  << endl;
	for (map<int, CSCCmdDPSPerSignal *>::const_iterator pos =
	  m_stilMap.begin(); pos != m_stilMap.end(); ++pos) {
		ostr << (pos->second)->toSTILString();
	}
        if (!m_delayExpr.empty()) {
            ostr << CSCCmdResult::m_tabSpace << "UserDelay '" << m_delayExpr <<  "';" << endl;
        }
	ostr << "}" << endl;

 	std::string stilStr = ostr.str();
	return stilStr;
}

