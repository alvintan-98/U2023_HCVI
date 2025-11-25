//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2006
//
//   Version:        1.0
//
//   Date:           07/27/06
//
//   Author:         Hong Lin
//
//   Description:    dibu class
//
//-----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------

#include <xercesc/util/XMLString.hpp>
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdDibu.h"

using namespace CSC::DMD;
using namespace std;

//----------------------------------------------------------------------------
// CSCCmdDibu
//----------------------------------------------------------------------------
CSCCmdDibu::CSCCmdDibu()
{
	m_dibuChannelType = DIBU_RES_UNKNOWN;

	m_dibuStatus = DIB_ABSENT;
	
	m_dibuConnectStatus = DISCONNECT; 
	
	m_dibuSupplyMode = AUTO_OFF;
	m_dibuSupplyStatus = SUPPLY_OFF;

	m_dibuCBitsVal = UNUSED_LONG;
	m_dibuCBitsReadVal = UNUSED_LONG;

	m_signal = 0;
}

CSCCmdDibu::~CSCCmdDibu()
{
	if (m_signal) {
		delete m_signal;
	}

	m_paramModifyFlags.clear();
	m_paramMessages.clear();
}


CSCCmdDibu &CSCCmdDibu::operator=(const CSCCmdDibu&	dibu)
{
    if (&dibu != this) {
       copyData(dibu);
    }
    return *this;
}

void CSCCmdDibu::copyData(const CSCCmdDibu&	dibu)
{
	m_dibuChannelType = dibu.getDibuChannelType();
	m_dibuStatus = dibu.getDibuStatus();
	m_dibuConnectStatus = dibu.getDibuConnectStatus(); 
	
	m_dibuSupplyMode = dibu.getDibuSupplyMode();
	m_dibuSupplyStatus = dibu.getDibuSupplyStatus();

	m_dibuCBitsVal = dibu.getDibuCBitsVal();
	m_dibuCBitsReadVal = dibu.getDibuCBitsReadVal();

	m_signal =  new CSCCmdSignal(*(dibu.getSignal()));
	m_paramModifyFlags = dibu.getParamModifyFlags();
	m_paramMessages = dibu.getParamMessages();
}

void CSCCmdDibu::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdDibu::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    DOMDocument *doc = parent->getOwnerDocument();

    // marshal the base class.
    CSCCmdResult::marshal(parent);

    char data[256];
	
	ltoStr(m_dibuChannelType, data);
	parent->setAttribute(X("dibuChannelType"), X(data));

    ltoStr(m_dibuStatus, data);
    parent->setAttribute(X("dibuStatus"), X(data)); 

	ltoStr(m_dibuConnectStatus, data);
    parent->setAttribute(X("dibuConnectStatus"), X(data));

	ltoStr(m_dibuSupplyMode, data);
    parent->setAttribute(X("dibuSupplyMode"), X(data));

	ltoStr(m_dibuSupplyStatus, data);
    parent->setAttribute(X("dibuSupplyStatus"), X(data));

	ltoStr(m_dibuCBitsVal, data);
    parent->setAttribute(X("dibuCBitsVal"), X(data));

	ltoStr(m_dibuCBitsReadVal, data);
    parent->setAttribute(X("dibuCBitsReadVal"), X(data));

	// child node
    DOMElement* elem;
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();

	// signals
	if (m_signal) {
		string name = nodeFactory->getObjName(m_signal->getObjType());
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_signal->marshal(elem);
	}

	// param modify flags map 
	elem = doc->createElement(X("dibuParamModifyFlags"));
	for (map<int, int>::const_iterator pos=m_paramModifyFlags.begin(); pos!=m_paramModifyFlags.end(); ++pos) {
		std::ostringstream os;
		os << "S" << pos->first;
		std::ostringstream os1;
		os1 << pos->second;
		elem->setAttribute(X(os.str().c_str()), X(os1.str().c_str()));
	}
	parent->appendChild(elem);

	// param messages map
	elem = doc->createElement(X("dibuParamMessages"));
	for (map<int, string>::const_iterator pos=m_paramMessages.begin(); pos!=m_paramMessages.end(); ++pos) {
		std::ostringstream os;
		os << "S" << pos->first;
		std::string os1;
		os1 = pos->second;
		elem->setAttribute(X(os.str().c_str()), X(os1.c_str()));
	}
	parent->appendChild(elem);

}

void CSCCmdDibu::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdDibu::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

    CSCCmdResult::unmarshal(parent);

    if ( parent->hasAttributes()) {
        DOMNamedNodeMap *pAttributes = parent->getAttributes();
        int nSize = pAttributes->getLength();    
		for(int i=0;i<nSize;++i) {
            DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
			char *name = XMLString::transcode(pAttributeNode->getName());
			char *value = XMLString::transcode(pAttributeNode->getValue());
			
			if ((strcmp(name, "dibuChannelType")) == 0) {
				m_dibuChannelType = (CSCDIBUChannelType)atoi(value);
			}
			else if ((strcmp(name, "dibuStatus"))==0) {
				m_dibuStatus = (CSCDIBStatus)atoi(value);
			}
			else if ((strcmp(name, "dibuConnectStatus"))==0) {
				m_dibuConnectStatus = (CSCConnectStatus)atoi(value);
			}
			else if ((strcmp(name, "dibuSupplyMode"))==0) {
				m_dibuSupplyMode = (CSCSupplyMode)atoi(value);
			}
			else if ((strcmp(name, "dibuSupplyStatus"))==0) {
				m_dibuSupplyStatus = (CSCSupplyStatus)atoi(value);
			}
			else if ((strcmp(name, "dibuCBitsVal"))==0) {
				m_dibuCBitsVal = (unsigned long long)atoi(value);
			}
			else if ((strcmp(name, "dibuCBitsReadVal"))==0) {
				m_dibuCBitsReadVal = (unsigned long long)atoi(value);
			}
	
			XMLString::release(&name);
			XMLString::release(&value);
		}

	}
 
	DOMNode *child;
    for (child = parent->getFirstChild(); child != 0; child=child->getNextSibling()){
		char *childName = XMLString::transcode(((DOMElement *)child)->getTagName());
		if ((strcmp(childName, "CmdSignal"))==0) {
			CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
			CSCCmdResult *result = nodeFactory->getObject(childName);
			if (dynamic_cast <CSCCmdSignal *>(result) != 0) {
				result->unmarshal((DOMElement *)child);
				m_signal = (CSCCmdSignal *) result;	
			}	
		}		
		else if ((strcmp(childName, "dibuParamModifyFlags"))==0) {
			DOMNamedNodeMap *attributes = child->getAttributes();
			for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
				DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
				std::string name(Str(attr->getName()));
				name.erase(0, 1);
				std::istringstream is(name);
				int paramIndex;
				is >> paramIndex;
				std::istringstream is1(Str(attr->getValue()));
				int modifyFlag;
				is1 >> modifyFlag;
				setParamModifyFlagbyIndex(paramIndex, modifyFlag);
			}          
		}
		else if ((strcmp(childName, "dibuParamMessages"))==0) {
			DOMNamedNodeMap *attributes = child->getAttributes();
			for (XMLSize_t i = 0; i < attributes->getLength(); ++i) {
				DOMAttr *attr = dynamic_cast<DOMAttr*>(attributes->item(i));
				std::string name(Str(attr->getName()));
				name.erase(0, 1);
				std::istringstream is(name);
				int paramIndex;
				is >> paramIndex;
				std::string message = Str(attr->getValue());
				setParamMessagebyIndex(paramIndex, message);
			}          
		}

	    XMLString::release(&childName);
	}
}

void CSCCmdDibu::removeParamModifyFlagbyIndex(int paramIndex)
{
	map<int,int>::iterator pos = m_paramModifyFlags.find(paramIndex);
	if (pos!=m_paramModifyFlags.end()){
		m_paramModifyFlags.erase(pos);
	}
}


std::string CSCCmdDibu::getSignalName() const 
{
	std::string rtnStr = "";
	if (m_signal) {
		rtnStr = m_signal->getName();
	}

	return rtnStr;
}

void CSCCmdDibu::setParamModifyFlagbyIndex(int paramIndex, bool modifyFlag) 
{
	if (modifyFlag) {
		m_paramModifyFlags[paramIndex]=1;
	}
	else {
		removeParamModifyFlagbyIndex(paramIndex);
	}
} 


void CSCCmdDibu::setParamMessagebyIndex(int paramIndex, std::string message)
{
	m_paramMessages[paramIndex] = message;
} 




