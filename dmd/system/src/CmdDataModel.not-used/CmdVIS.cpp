#include <sstream>
#include "CmdVIS.h"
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


CSCCmdVIS::CSCCmdVIS()
{
        m_visName.clear();
        m_patExecName.clear();
        m_VIS.clear();
        m_delayExpr.clear();
        m_delay = 0;
        m_stilMap.clear();
}
CSCCmdVIS::~CSCCmdVIS()
{
    map<string, CSCCmdVISPerSignal *>::iterator pos;
    for ( pos = m_VIS.begin(); pos != m_VIS.end(); ++pos) {
        delete pos->second;
    }
    m_VIS.clear();
    m_delayExpr.clear();
    m_delay = 0;
    m_stilMap.clear();
}
// Marshal and Unmarshal have to be exaclly same order. 
// This way does not check for each attribute name and help on speed.
void CSCCmdVIS::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdVIS::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMDocument *doc = elem->getOwnerDocument();
    // marshal the base class.
    CSCCmdResult::marshal(elem);
    char data[256];

    if ( !m_visName.empty()) {
        elem->setAttribute(X("VIS"), X(m_visName.c_str()));
    }
    if ( !m_patExecName.empty()) {
        elem->setAttribute(X("PatExec"), X(m_patExecName.c_str()));
    }
    if ( !m_delayExpr.empty()) {
        elem->setAttribute(X("UserDelayExpr"), X(m_delayExpr.c_str()));
        ftoStr(m_delay, data);
        elem->setAttribute(X("UserDelay"), X(data));
    }
    map<string, CSCCmdVISPerSignal *>::iterator pos;
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    for ( pos = m_VIS.begin(); pos != m_VIS.end(); ++pos) {
        string objName = nodeFactory->getObjName(pos->second->getObjType()); 
        DOMElement * subelem = doc->createElement(X(objName.c_str())); 
        pos->second->marshal(subelem); 
        elem->appendChild(subelem); 
    }
}
void CSCCmdVIS::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdVIS::marshal - Null pointer");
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
            if ( !strcmp(name, "VIS")) {
                m_visName = value;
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
            CSCErrorCmdInvalidParamException e("CSCCmdVIS::umarshal-Invalid param"); 
            e.setFormattedMessage(e.getFormat(), "CmdVIS:", name,"eXMLObjectType"); 
            THROW_FORMAT(e);
        }
        param->unmarshal(subelem);
        if ( addVISPerSignal((CSCCmdVISPerSignal *)param) == false ) {
            delete param; 
        }
        XMLString::release(&name);
    }
}

bool
CSCCmdVIS::addVISPerSignal(CSCCmdVISPerSignal *VIS)
{
    map<string, CSCCmdVISPerSignal *>::iterator pos;
    if ( (pos = m_VIS.find(VIS->getSignal()->getName())) != m_VIS.end()) {
        // same signal only can define once.
        return false;
    }
    else {
        m_VIS.insert(make_pair(VIS->getSignal()->getName(), VIS));
    }
    return true;
}

bool
CSCCmdVIS::isMatch(CSCCmdVIS *VIS)
{
    map<string, CSCCmdVISPerSignal *> cVIS;
    cVIS = VIS->getVISMap();
    if ( m_VIS.size() != cVIS.size() ) {
        return false;
    }
    map<string, CSCCmdVISPerSignal *>::iterator pos, cpos;
    for ( pos = m_VIS.begin(), cpos = cVIS.begin(); pos != m_VIS.end(); ++pos, ++cpos) {
        if ( pos->first != cpos->first ) {
                return false;
        }
        if ( pos->second->isMatch(cpos->second) == false ) {
            return false;
        }
    }
    return true;
}

std::string CSCCmdVIS::toSTILString()const
{
	ostringstream ostr;
	ostr << "UserVIS " << CSC::STIL::quoteName(m_visName) << " {"  << endl;
	for (map<int, CSCCmdVISPerSignal *>::const_iterator pos =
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

