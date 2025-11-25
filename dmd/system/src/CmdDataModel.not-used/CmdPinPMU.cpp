#include <sstream>
#include "CmdPinPMU.h"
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


CSCCmdPinPMU::CSCCmdPinPMU()
{
        m_pinPmuName.clear();
        m_patExecName.clear();
        m_PinPMU.clear();
        m_delayExpr.clear();
        m_delay = 0;
        m_stilMap.clear(); 
}
CSCCmdPinPMU::~CSCCmdPinPMU()
{
    map<string, CSCCmdPinPMUPerSignal *>::iterator pos;
    for ( pos = m_PinPMU.begin(); pos != m_PinPMU.end(); ++pos) {
        delete pos->second;
    }
    m_PinPMU.clear();
    m_delayExpr.clear();
    m_delay = 0;
    m_stilMap.clear();
}
// Marshal and Unmarshal have to be exaclly same order. 
// This way does not check for each attribute name and help on speed.
void CSCCmdPinPMU::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdPinPMU::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMDocument *doc = elem->getOwnerDocument();
    // marshal the base class.
    CSCCmdResult::marshal(elem);
    char data[256];

    if ( !m_pinPmuName.empty()) {
        elem->setAttribute(X("PinPMU"), X(m_pinPmuName.c_str()));
    }
    if ( !m_patExecName.empty()) {
        elem->setAttribute(X("PatExec"), X(m_patExecName.c_str()));
    }
    if ( !m_delayExpr.empty()) {
        elem->setAttribute(X("UserDelayExpr"), X(m_delayExpr.c_str()));
        ftoStr(m_delay, data);
        elem->setAttribute(X("UserDelay"), X(data));
    }
    map<string, CSCCmdPinPMUPerSignal *>::iterator pos;
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    for ( pos = m_PinPMU.begin(); pos != m_PinPMU.end(); ++pos) {
        string objName = nodeFactory->getObjName(pos->second->getObjType()); 
        DOMElement * subelem = doc->createElement(X(objName.c_str())); 
        pos->second->marshal(subelem); 
        elem->appendChild(subelem); 
    }
}
void CSCCmdPinPMU::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdPinPMU::marshal - Null pointer");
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
            if ( !strcmp(name, "PinPMU")) {
                m_pinPmuName = value;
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
            CSCErrorCmdInvalidParamException e("CSCCmdPinPMU::umarshal-Invalid param"); 
            e.setFormattedMessage(e.getFormat(), "CmdPinPMU:", name,"eXMLObjectType"); 
            THROW_FORMAT(e);
        }
        param->unmarshal(subelem);
        if ( addPinPMUPerSignal((CSCCmdPinPMUPerSignal *)param) == false ) {
            delete param; 
        }
        XMLString::release(&name);
    }
}

bool
CSCCmdPinPMU::addPinPMUPerSignal(CSCCmdPinPMUPerSignal *PinPMU)
{
    map<string, CSCCmdPinPMUPerSignal *>::iterator pos;
    if ( (pos = m_PinPMU.find(PinPMU->getSignal()->getName())) != m_PinPMU.end()) {
        // same signal only can define once.
        return false;
    }
    else {
        m_PinPMU.insert(make_pair(PinPMU->getSignal()->getName(), PinPMU));
    }
    return true;
}

bool
CSCCmdPinPMU::isMatch(CSCCmdPinPMU *PinPMU)
{
    map<string, CSCCmdPinPMUPerSignal *> cPinPMU;
    cPinPMU = PinPMU->getPinPMUMap();
    if ( m_PinPMU.size() != cPinPMU.size() ) {
        return false;
    }
    map<string, CSCCmdPinPMUPerSignal *>::iterator pos, cpos;
    for ( pos = m_PinPMU.begin(), cpos = cPinPMU.begin(); pos != m_PinPMU.end(); ++pos, ++cpos) {
        if ( pos->first != cpos->first ) {
                return false;
        }
        if ( pos->second->isMatch(cpos->second) == false ) {
            return false;
        }
    }
    return true;
}

std::string CSCCmdPinPMU::toSTILString()const
{
	ostringstream ostr;
	ostr << "UserPinPMU " << CSC::STIL::quoteName(m_pinPmuName) << " {"  << endl;
	for (map<int, CSCCmdPinPMUPerSignal *>::const_iterator pos =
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

