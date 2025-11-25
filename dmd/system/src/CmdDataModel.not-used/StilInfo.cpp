//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2006
//
//   Version:		1.0
//
//   Date:		   11/02/06
//
//   Author:		 Hong Lin
//
//   Description:	stil information 
//
//-----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------

#include <xercesc/util/XMLString.hpp>
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "StilInfo.h"

using namespace CSC::DMD;
using namespace std;

//----------------------------------------------------------------------------
// CSCStilInfo
//----------------------------------------------------------------------------
CSCStilInfo::CSCStilInfo()
  : m_userDSM(false),
	m_apgCaptureConfigNames(0)
{
	m_specBlockNames = 0;
	m_catBlockNames = 0;
	m_selectorBlockNames = 0;
	m_dclevelsBlockNames = 0;
	m_timingBlockNames = 0;
	m_patternBurstBlockNames = 0;
	m_patternExecBlockNames = 0;
	m_patternBlockNames = 0;
	m_apgSteeringBlockNames = 0;
	m_scanChainBlockNames = 0;
	m_scanStructureBlockNames = 0;
	m_macroDefBlockNames = 0;
	m_procedureBlockNames = 0;
	m_savedKeyBlockNames = 0;
}

CSCStilInfo::~CSCStilInfo()
{
	removeAll();
}


CSCStilInfo &CSCStilInfo::operator=(const CSCStilInfo&	source)
{
	if (&source != this) {
	   copyData(source);
	}
	return *this;
}

void CSCStilInfo::copyData(const CSCStilInfo &source)
{
	m_userDSM = source.m_userDSM;
	m_specBlockNames = source.m_specBlockNames != 0
	  ?  new CSCCmdStringCollection(*source.m_specBlockNames) : 0;
	m_catBlockNames = source.m_catBlockNames != 0
	  ? new CSCCmdStringCollection(*source.m_catBlockNames) : 0;
	m_selectorBlockNames = source.m_selectorBlockNames != 0
	  ? new CSCCmdStringCollection(*source.m_selectorBlockNames) : 0;
	m_dclevelsBlockNames = source.m_dclevelsBlockNames != 0
	  ? new CSCCmdStringCollection(*source.m_dclevelsBlockNames) : 0;
	m_timingBlockNames = source.m_timingBlockNames != 0
	  ? new CSCCmdStringCollection(*source.m_timingBlockNames) : 0;
	m_patternBurstBlockNames = source.m_patternBurstBlockNames != 0
	  ? new CSCCmdStringCollection(*source.m_patternBurstBlockNames) : 0;
	m_patternExecBlockNames = source.m_patternExecBlockNames != 0
	  ? new CSCCmdStringCollection(*source.m_patternExecBlockNames) : 0;
	m_patternBlockNames = source.m_patternBlockNames != 0
	  ? new CSCCmdStringCollection(*source.m_patternBlockNames) : 0;
	m_apgSteeringBlockNames = source.m_apgSteeringBlockNames != 0
	  ? new CSCCmdStringCollection(*source.m_apgSteeringBlockNames) : 0;
	m_apgCaptureConfigNames = source.m_apgCaptureConfigNames != 0
	  ? new CSCCmdStringCollection(*source.m_apgCaptureConfigNames) : 0;
	m_scanChainBlockNames = source.m_scanChainBlockNames != 0
	  ? new CSCCmdStringCollection(*source.m_scanChainBlockNames) : 0;
	m_scanStructureBlockNames = source.m_scanStructureBlockNames != 0
	  ? new CSCCmdStringCollection(*source.m_scanStructureBlockNames) : 0;
	m_macroDefBlockNames = source.m_macroDefBlockNames != 0
	  ? new CSCCmdStringCollection(*source.m_macroDefBlockNames) : 0;
	m_procedureBlockNames = source.m_procedureBlockNames != 0
	  ? new CSCCmdStringCollection(*source.m_procedureBlockNames) : 0;
	m_savedKeyBlockNames = source.m_savedKeyBlockNames != 0
	  ? new CSCCmdStringCollection(*source.m_savedKeyBlockNames) : 0;
}

void CSCStilInfo::marshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e("CSCVisualizePinState::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

	DOMDocument *doc = parent->getOwnerDocument();
	// marshal the base class.
	CSCCmdResult::marshal(parent);

	if (m_userDSM == true) {
		parent->setAttribute(X("userDSM"), X("1"));
	}

	// child node
	DOMElement* elem;

	// spec blocks
	if (m_specBlockNames) {
		string name = "specBlockNames";
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_specBlockNames->marshal(elem);
	}

	// 	cat blocks
	if (m_catBlockNames) {
		string name  = "catBlockNames";
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_catBlockNames->marshal(elem);
	}

	// selector blocks
	if (m_selectorBlockNames) {
		string name  = "selectorBlockNames";
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_selectorBlockNames->marshal(elem);
	}

	// dclevels blocks
	if (m_dclevelsBlockNames) {
		string name  = "dclevelsBlockNames";
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_dclevelsBlockNames->marshal(elem);
	}

	// timing blocks
	if (m_timingBlockNames) {
		string name  = "timingBlockNames";
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_timingBlockNames->marshal(elem);
	}

	// pattern burst blocks
	if (m_patternBurstBlockNames) {
		string name  = "patternBurstBlockNames";
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_patternBurstBlockNames->marshal(elem);
	}

	// pattern exec blocks
	if (m_patternExecBlockNames) {
		string name  = "patternExecBlockNames";
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_patternExecBlockNames->marshal(elem);
	}

	// pattern  blocks
	if (m_patternBlockNames) {
		string name  = "patternBlockNames";
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_patternBlockNames->marshal(elem);
	}

	// apg steering blocks
	if (m_apgSteeringBlockNames) {
		string name  = "apgSteeringBlockNames";
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_apgSteeringBlockNames->marshal(elem);
	}

	if (m_apgCaptureConfigNames != 0) {
		elem = doc->createElement(X("apgCaptureConfigNames"));
		parent->appendChild(elem);
		m_apgCaptureConfigNames->marshal(elem);
	}

	// scan chain blocks
	if (m_scanChainBlockNames) {
		string name  = "scanChainBlockNames";
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_scanChainBlockNames->marshal(elem);
	}

	// scan structure blocks
	if (m_scanStructureBlockNames) {
		string name  = "scanStructureBlockNames";
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_scanStructureBlockNames->marshal(elem);
	}

	// macroDef blocks
	if (m_macroDefBlockNames) {
		string name  = "macroDefBlockNames";
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_macroDefBlockNames->marshal(elem);
	}

	// procedure blocks
	if (m_procedureBlockNames) {
		string name  = "procedureBlockNames";
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_procedureBlockNames->marshal(elem);
	}

	// saved stil key block names
	if (m_savedKeyBlockNames) {
		string name  = "savedKeyBlockNames";
		elem = doc->createElement(X(name.c_str()));
		parent->appendChild(elem);
		m_savedKeyBlockNames->marshal(elem);
	}

}

void CSCStilInfo::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e("CSCStilInfo::unmarshal - Null pointer");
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
			if (strcmp(name, "userDSM") == 0) {
				m_userDSM = true;
			}
			XMLString::release(&name);
			XMLString::release(&value);
		}
	}

	DOMNode *child;
	for (child = parent->getFirstChild(); child != 0; child=child->getNextSibling()){
		char * name = XMLString::transcode(((DOMElement *)child)->getTagName());
		CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
		CSCCmdResult *result = nodeFactory->getObject("CmdStringCollection");

		if ((strcmp(name, "specBlockNames")) == 0) {
			result->unmarshal((DOMElement *)child);
			m_specBlockNames = (CSCCmdStringCollection *) result;	
		}
		else if ((strcmp(name, "catBlockNames")) == 0) {
			result->unmarshal((DOMElement *)child);
			m_catBlockNames = (CSCCmdStringCollection *) result;	
		}
		else if ((strcmp(name, "selectorBlockNames")) == 0) {
			result->unmarshal((DOMElement *)child);
			m_selectorBlockNames = (CSCCmdStringCollection *) result;	
		}
		else if ((strcmp(name, "dclevelsBlockNames")) == 0) {
			result->unmarshal((DOMElement *)child);
			m_dclevelsBlockNames = (CSCCmdStringCollection *) result;	
		}
		else if ((strcmp(name, "timingBlockNames")) == 0) {
			result->unmarshal((DOMElement *)child);
			m_timingBlockNames = (CSCCmdStringCollection *) result;	
		}
		else if ((strcmp(name, "patternBurstBlockNames")) == 0) {
			result->unmarshal((DOMElement *)child);
			m_patternBurstBlockNames = (CSCCmdStringCollection *) result;	
		}
		else if ((strcmp(name, "patternExecBlockNames")) == 0) {
			result->unmarshal((DOMElement *)child);
			m_patternExecBlockNames = (CSCCmdStringCollection *) result;	
		}
		else if ((strcmp(name, "patternBlockNames")) == 0) {
			result->unmarshal((DOMElement *)child);
			m_patternBlockNames = (CSCCmdStringCollection *) result;	
		}
		else if ((strcmp(name, "apgSteeringBlockNames")) == 0) {
			result->unmarshal((DOMElement *)child);
			m_apgSteeringBlockNames = (CSCCmdStringCollection *) result;	
		} else if (strcmp(name, "apgCaptureConfigNames") == 0) {
			result->unmarshal((DOMElement *)child);
			m_apgCaptureConfigNames =
			  dynamic_cast<CSCCmdStringCollection*>(result);	
		} else if ((strcmp(name, "scanChainBlockNames")) == 0) {
			result->unmarshal((DOMElement *)child);
			m_scanChainBlockNames = (CSCCmdStringCollection *) result;	
		}
		else if ((strcmp(name, "scanStructureBlockNames")) == 0) {
			result->unmarshal((DOMElement *)child);
			m_scanStructureBlockNames = (CSCCmdStringCollection *) result;	
		}
		else if ((strcmp(name, "macroDefBlockNames")) == 0) {
			result->unmarshal((DOMElement *)child);
			m_macroDefBlockNames = (CSCCmdStringCollection *) result;	
		}
		else if ((strcmp(name, "procedureBlockNames")) == 0) {
			result->unmarshal((DOMElement *)child);
			m_procedureBlockNames = (CSCCmdStringCollection *) result;	
		}
		else if ((strcmp(name, "savedKeyBlockNames")) == 0) {
			result->unmarshal((DOMElement *)child);
			m_savedKeyBlockNames = (CSCCmdStringCollection *) result;	
		}

		XMLString::release(&name);
	}
}

void CSCStilInfo::removeAll()
{
	if (m_specBlockNames) {
		delete m_specBlockNames;
		m_specBlockNames = 0;
	}

	if (m_catBlockNames) {
		delete m_catBlockNames;
		m_catBlockNames = 0;
	}

	if (m_selectorBlockNames) {
		delete m_selectorBlockNames;
		m_selectorBlockNames = 0;
	}

	if (m_dclevelsBlockNames) {
		delete m_dclevelsBlockNames;
		m_dclevelsBlockNames = 0;
	}

	if (m_timingBlockNames) {
		delete m_timingBlockNames;
		m_timingBlockNames = 0;
	}

	if (m_patternBurstBlockNames) {
		delete m_patternBurstBlockNames;
		m_patternBurstBlockNames = 0;
	}

	if (m_patternExecBlockNames) {
		delete m_patternExecBlockNames;
		m_patternExecBlockNames = 0;
	}

	if (m_patternBlockNames) {
		delete m_patternBlockNames;
		m_patternBlockNames = 0;
	}

	delete m_apgSteeringBlockNames;
	m_apgSteeringBlockNames = 0;

	delete m_apgCaptureConfigNames;
	m_apgCaptureConfigNames = 0;

	if (m_scanChainBlockNames) {
		delete m_scanChainBlockNames;
		m_scanChainBlockNames = 0;
	}

	if (m_scanStructureBlockNames) {
		delete m_scanStructureBlockNames;
		m_scanStructureBlockNames = 0;
	}

	if (m_macroDefBlockNames) {
		delete m_macroDefBlockNames;
		m_macroDefBlockNames = 0;
	}

	if (m_procedureBlockNames) {
		delete m_procedureBlockNames;
		m_procedureBlockNames = 0;
	}

	if (m_savedKeyBlockNames) {
		delete m_savedKeyBlockNames;
		m_savedKeyBlockNames = 0;
	}

}


