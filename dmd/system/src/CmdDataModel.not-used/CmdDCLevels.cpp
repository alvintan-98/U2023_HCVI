#include <sstream>
#include "CmdDCLevels.h"
#include "CmdNodeFactory.h"
#include <string>
#include <xercesc/util/XMLString.hpp>
#include "CSCGenericException.h"
#include "CSCSTILUtils.h"
#include "serialization.h"
#include <cstring>
#include <iostream>                          //    stream classes
#include "CSCRtomVersion.h"
#include "CSCRtomResources.h"

#if defined(_MSC_VER)
#pragma warning(disable : 4100)
#endif

using namespace std;
using namespace CSC::DMD;


CSCCmdDCLevels::CSCCmdDCLevels()
{
        m_dcName.clear();
        m_patExecName.clear();
        m_dcLevels.clear();
        m_delayExpr.clear();
        m_delay = 0;
        m_stilMap.clear(); 
}
CSCCmdDCLevels::~CSCCmdDCLevels()
{
    clear();
}
void CSCCmdDCLevels::clear()
{
    map<string, CSCCmdDCLevelsPerSignal *>::iterator pos;
    for ( pos = m_dcLevels.begin(); pos != m_dcLevels.end(); ++pos) {
        delete pos->second;
    }
    m_dcLevels.clear();
    m_delayExpr.clear();
    m_delay = 0;
}
// Marshal and Unmarshal have to be exaclly same order. 
// This way does not check for each attribute name and help on speed.
void CSCCmdDCLevels::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdDCLevels::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMDocument *doc = elem->getOwnerDocument();
    // marshal the base class.
    CSCCmdResult::marshal(elem);
    char data[256];

    if ( !m_dcName.empty()) {
        elem->setAttribute(X("DCLevels"), X(m_dcName.c_str()));
    }
    if ( !m_patExecName.empty()) {
        elem->setAttribute(X("PatExec"), X(m_patExecName.c_str()));
    }
    if ( !m_delayExpr.empty()) {
        elem->setAttribute(X("UserDelayExpr"), X(m_delayExpr.c_str()));
        ftoStr(m_delay, data);
        elem->setAttribute(X("UserDelay"), X(data));
    }
    map<string, CSCCmdDCLevelsPerSignal *>::iterator pos;
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    for ( pos = m_dcLevels.begin(); pos != m_dcLevels.end(); ++pos) {
        string objName = nodeFactory->getObjName(pos->second->getObjType()); 
        DOMElement * subelem = doc->createElement(X(objName.c_str())); 
        pos->second->marshal(subelem); 
        elem->appendChild(subelem); 
    }
}
void CSCCmdDCLevels::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdDCLevels::marshal - Null pointer");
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
            if ( !strcmp(name, "DCLevels")) {
                m_dcName = value;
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
            CSCErrorCmdInvalidParamException e("CSCCmdDCLevels::umarshal-Invalid param"); 
            e.setFormattedMessage(e.getFormat(), "CmdDCLevels:", name,"eXMLObjectType"); 
            THROW_FORMAT(e);
        }
        param->unmarshal(subelem);
        if ( addDCLevelsPerSignal((CSCCmdDCLevelsPerSignal *)param) == false ) {
            delete param; 
        }
        XMLString::release(&name);
    }
}

void CSCCmdDCLevels::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        writeStream(stream, m_dcName);
        writeStream(stream, m_patExecName);
        writeStream(stream, m_delayExpr);
        writeStream(stream, m_delay);
        mapIO<string, CSCCmdDCLevelsPerSignal>::writeValueToRef(stream, m_dcLevels, pParam);
    }
    else
    {
        //clear();
        readStream(stream, m_dcName);
        readStream(stream, m_patExecName);
        if ( CSCRtomVersion::getInterface()->getFileVersion() >= RTOMFORMAT_REL_2_1_0 ) {
            readStream(stream, m_delayExpr);
            readStream(stream, m_delay);
        }
        map<string, CSCCmdDCLevelsPerSignal*> mapLevels;
        mapIO<string, CSCCmdDCLevelsPerSignal>::readValueToRef(stream, mapLevels, pParam);
        map<string, CSCCmdDCLevelsPerSignal*>::iterator iter;
        for (iter = mapLevels.begin(); iter != mapLevels.end(); ++iter)
        {
            if (addDCLevelsPerSignal(iter->second) == false)
            {
                delete iter->second;
            }
        }
    }
}

bool
CSCCmdDCLevels::addDCLevelsPerSignal(CSCCmdDCLevelsPerSignal *dcLevels)
{
    map<string, CSCCmdDCLevelsPerSignal *>::iterator pos;
    if ( (pos = m_dcLevels.find(dcLevels->getSignal()->getName())) != m_dcLevels.end()) {
        // same signal only can define once.
        return false;
    }
    else {
        m_dcLevels.insert(make_pair(dcLevels->getSignal()->getName(), dcLevels));
    }
    return true;
}

bool
CSCCmdDCLevels::isMatch(CSCCmdDCLevels *dcLevels)
{
    map<string, CSCCmdDCLevelsPerSignal *> cdcLevels;
    cdcLevels = dcLevels->getDCLevelsMap();
    if ( m_dcLevels.size() != cdcLevels.size() ) {
        return false;
    }
    map<string, CSCCmdDCLevelsPerSignal *>::iterator pos, cpos;
    for ( pos = m_dcLevels.begin(), cpos = cdcLevels.begin(); pos != m_dcLevels.end(); ++pos, ++cpos) {
        if ( pos->first != cpos->first ) {
                return false;
        }
        if ( pos->second->isMatch(cpos->second) == false ) {
            return false;
        }
    }
    return true;
}

std::string CSCCmdDCLevels::toSTILString()const
{
	ostringstream ostr;
	ostr << *this;
 	std::string stilStr = ostr.str();
	return stilStr;
}

std::ostream& operator<<(std::ostream& stream, const CSCCmdDCLevels& object)
{
	stream << "DCLevels " << CSC::STIL::quoteName(object.getName()) << " {"
	  << std::endl;
        std::map<int, CSCCmdDCLevelsPerSignal *> stilMap = object.getStilMap();
        for (map<int, CSCCmdDCLevelsPerSignal *>::const_iterator pos =
             stilMap.begin(); pos != stilMap.end(); ++pos) {
                stream << *(pos->second);
        }
        if (!object.getDelayExpr().empty()) {
            stream << CSCCmdResult::m_tabSpace << "UserDelay '" << object.getDelayExpr() <<  "';" << endl;
        }
	stream << "}" << std::endl << std::endl;
	return stream;
}
