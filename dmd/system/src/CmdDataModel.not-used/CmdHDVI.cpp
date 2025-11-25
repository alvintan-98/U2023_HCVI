#include <sstream>
#include "CmdHDVI.h"
#include "CmdNodeFactory.h"
#include <string>
#include <xercesc/util/XMLString.hpp>
#include "CSCGenericException.h"
#include "CSCSTILUtils.h"
#include "serialization.h"
#include <cstring>
#include <iostream>                          //    stream classes


#if defined(_MSC_VER)
#pragma warning(disable : 4100)
#endif

using namespace std;
using namespace CSC::DMD;


CSCCmdHDVI::CSCCmdHDVI()
{
        m_HDVIName.clear();
        m_patExecName.clear();
		m_HDVI.clear();
        m_HDVIVal.clear();
		m_type = CSC::DMD::HDVI_VIS;
        m_delayExpr.clear();
        m_delay = 0;
        m_stilMap.clear();
}

CSCCmdHDVI::~CSCCmdHDVI()
{
    map<string, CSCCmdHDVIPerSignal *>::iterator pos;
    for ( pos = m_HDVI.begin(); pos != m_HDVI.end(); ++pos) {
        delete pos->second;
    }
    m_HDVI.clear();

    map<string, CSCCmdHDVIPerSignalVal *>::iterator ite;
    for ( ite = m_HDVIVal.begin(); ite != m_HDVIVal.end(); ++ite) {
        delete ite->second;
    }
    m_HDVIVal.clear();
    m_delayExpr.clear();
    m_delay = 0;
    m_stilMap.clear();
}

void CSCCmdHDVI::marshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdHDVI::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMDocument *doc = elem->getOwnerDocument();
    CSCCmdResult::marshal(elem);

    if ( !m_HDVIName.empty()) {
        elem->setAttribute(X("HDVI"), X(m_HDVIName.c_str()));
    }
    
	if ( !m_patExecName.empty()) {
        elem->setAttribute(X("PatExec"), X(m_patExecName.c_str()));
    }
 
	char data[256];
    ltoStr(m_type, data);
    elem->setAttribute(X("Type"), X(data));

    if ( !m_delayExpr.empty()) {
        elem->setAttribute(X("UserDelayExpr"), X(m_delayExpr.c_str()));
        ftoStr(m_delay, data);
        elem->setAttribute(X("UserDelay"), X(data));
    }

    map<string, CSCCmdHDVIPerSignal *>::iterator ite;
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
    for ( ite = m_HDVI.begin(); ite != m_HDVI.end(); ++ite) {
        string objName = nodeFactory->getObjName(ite->second->getObjType()); 
        DOMElement * subelem = doc->createElement(X(objName.c_str())); 
        ite->second->marshal(subelem); 
        elem->appendChild(subelem); 
    }

    map<string, CSCCmdHDVIPerSignalVal *>::iterator pos;
    for ( pos = m_HDVIVal.begin(); pos != m_HDVIVal.end(); ++pos) {
        string objName = nodeFactory->getObjName(pos->second->getObjType()); 
        DOMElement * subelem = doc->createElement(X(objName.c_str())); 
        pos->second->marshal(subelem); 
        elem->appendChild(subelem); 
    }
}

void CSCCmdHDVI::unmarshal(DOMElement *elem)
{
    if ( elem == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdHDVI::marshal - Null pointer");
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
            if ( !strcmp(name, "HDVI")) {
                m_HDVIName = value;
            }
            else if ( !strcmp(name, "PatExec")) {
                m_patExecName = value;
            }
            else if ( !strcmp(name, "Type")) {
                m_type = static_cast<CSC::DMD::CSCHDVIMode >(atoi(value));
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
        if ( subchild->getNodeType() == DOMNode::TEXT_NODE ) {
            continue;
        }

        DOMElement *subelem = (DOMElement *)subchild; 
        char * name = XMLString::transcode(subelem->getTagName()); 
        CSCCmdResult *param = nodeFactory->getObject(name); 
		
		if (dynamic_cast <CSCCmdHDVIPerSignal *>(param) != 0) {
			param->unmarshal((DOMElement *)subelem);
			if ( addHDVIPerSignal((CSCCmdHDVIPerSignal *)param) == false ) {
				delete param; 
			}
		}
		else if (dynamic_cast <CSCCmdHDVIPerSignalVal *>(param) != 0) {
			param->unmarshal((DOMElement *)subelem);
			addHDVIPerSignalVal((CSCCmdHDVIPerSignalVal *)param);
		}
        
        XMLString::release(&name);
    }
}

bool CSCCmdHDVI::addHDVIPerSignal(CSCCmdHDVIPerSignal *HDVI) 
{
    map<string, CSCCmdHDVIPerSignal *>::iterator pos;
    if ( (pos = m_HDVI.find(HDVI->getSignal()->getName())) != m_HDVI.end()) {
        // same signal only can define once.
        return false;
    }
    else {
        m_HDVI.insert(make_pair(HDVI->getSignal()->getName(), HDVI));
    }
    return true;
}


bool CSCCmdHDVI::isMatch(CSCCmdHDVI *HDVI)
{
    map<string, CSCCmdHDVIPerSignal *> cHDVI;
    cHDVI = HDVI->getHDVIMap();
    if ( m_HDVI.size() != cHDVI.size() ) {
        return false;
    }
    map<string, CSCCmdHDVIPerSignal *>::iterator pos, cpos;
    for ( pos = m_HDVI.begin(), cpos = cHDVI.begin(); pos != m_HDVI.end(); ++pos, ++cpos) {
        if ( pos->first != cpos->first ) {
                return false;
        }
        if ( pos->second->isMatch(cpos->second) == false ) {
            return false;
        }
    }
    return true;
}

std::string CSCCmdHDVI::toSTILString()const
{
	ostringstream ostr;
	ostr << "UserHDVI " << CSC::STIL::quoteName(m_HDVIName) << " {"  << endl;
	for (map<int, CSCCmdHDVIPerSignal *>::const_iterator pos =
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

void CSCCmdHDVI::addHDVIPerSignalVal(CSCCmdHDVIPerSignalVal *hdviPerSigVal)
{
	if (hdviPerSigVal) {
		string sigName = hdviPerSigVal->getSignal()->getName();
		m_HDVIVal[sigName] = hdviPerSigVal;
	}
}


void CSCCmdHDVI::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        writeStream(stream, m_HDVIName);
        writeStream(stream, m_patExecName);
        mapIO<string, CSCCmdHDVIPerSignal>::writeValueToRef(stream, m_HDVI, pParam);
    }
    else
    {
        //clear();
        readStream(stream, m_HDVIName);
        readStream(stream, m_patExecName);
        map<string, CSCCmdHDVIPerSignal*> mapHdvi;
        mapIO<string, CSCCmdHDVIPerSignal>::readValueToRef(stream, mapHdvi, pParam);
        map<string, CSCCmdHDVIPerSignal*>::iterator iter;
        for (iter = mapHdvi.begin(); iter != mapHdvi.end(); ++iter)
        {
            if (addHDVIPerSignal(iter->second) == false)
            {
                delete iter->second;
            }
        }
    }
}


