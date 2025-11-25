#include <sstream>
#include "CmdApgSteeringSignal.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CSCSTILUtils.h"

using namespace std;
using namespace CSC::DMD;

void CSCCmdApgSteeringSignal::marshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdApgSteeringSignal::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

	CSCCmdResult::marshal(parent);
	parent->setAttribute(X("Name"), X(m_name.c_str()));
	char data[256];
	lltoStr(m_type, data);
	parent->setAttribute(X("Type"), X(data));
	lltoStr(m_altType, data);
	parent->setAttribute(X("AltType"), X(data));
	lltoStr(m_resourceId, data);
	parent->setAttribute(X("Id"), X(data));
	lltoStr(m_altResourceId, data);
	parent->setAttribute(X("AltId"), X(data));
}

void CSCCmdApgSteeringSignal::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdApgSteeringSignal::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);
	if (parent->hasAttributes()) {
		DOMNamedNodeMap *pAttributes = parent->getAttributes();
		int nSize = pAttributes->getLength();
		for(int i = 0; i < nSize; ++i) {
			DOMAttr *pAttributeNode = (DOMAttr*) pAttributes->item(i);
			char *name = XMLString::transcode(pAttributeNode->getName());
			char *value = XMLString::transcode(pAttributeNode->getValue());
			if (strcmp(name, "Name") == 0) {
				m_name = value;
			} else if (strcmp(name, "Type") == 0) {
				m_type = static_cast<CSC::DMD::CSCAPGSignalType>(atoi(value));
			} else if (strcmp(name, "AltType") == 0) {
				m_altType =
				  static_cast<CSC::DMD::CSCAPGSignalType>(atoi(value));
			} else if (strcmp(name, "Id") == 0) {
				m_resourceId =
				  static_cast<CSC::DMD::CSCAPGResourceID>(atoi(value));
			} else if (strcmp(name, "AltId") == 0) {
				m_altResourceId =
				  static_cast<CSC::DMD::CSCAPGResourceID>(atoi(value));
			}
			XMLString::release(&name);
			XMLString::release(&value);
		}
	}
}

std::string CSCCmdApgSteeringSignal::toSTILString()const
{
	ostringstream ostr;
	ostr << CSCCmdResult::m_tabSpace;
	ostr << "{ " ;
	
	ostr << CSC::STIL::quoteName(m_name) << ", ";
	
	string mainTypeName;
	APGSIG_TYPE_NAME(m_type, mainTypeName);
	ostr << mainTypeName << ", ";

	string altTypeName;
	APGSIG_TYPE_NAME(m_altType, altTypeName);
	ostr << altTypeName << ", ";

	string mainResName;
	APG_RES_NAME(m_resourceId, mainResName);
	ostr << mainResName << ", ";

	string altResName;
	APG_RES_NAME(m_altResourceId, altResName);
	ostr << altResName;

	ostr << " }" << ";" << endl;

 	std::string stilStr = ostr.str();
	return stilStr;
}



