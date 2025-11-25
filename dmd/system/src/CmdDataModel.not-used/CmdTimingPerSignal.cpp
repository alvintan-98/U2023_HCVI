#include <sstream>
#include "CmdTimingPerSignal.h"
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CSCSTILUtils.h"

using namespace std;

void CSCCmdTimingPerSignal::marshal(DOMElement *elem)
{
	if ( elem == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdTimingPerSignal::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

	DOMDocument *doc = elem->getOwnerDocument();;
    CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	CSCCmdResult::marshal(elem); 
    if ( m_signal ) { 
        // create signal child node.
        // make sure the node name is same as the class name. 
        // this is defined in node factory class. 
        string name = nodeFactory->getObjName(m_signal->getObjType()); 
        DOMElement * subelem = doc->createElement(X(name.c_str())); 
        elem->appendChild(subelem); 
        m_signal->marshal(subelem);
    }
	for (std::vector<CSCCmdWaveform*>::iterator pos = m_waveforms.begin(); pos != m_waveforms.end(); ++pos) {
		std::string name = nodeFactory->getObjName((*pos)->getObjType());
		DOMElement *subelem = doc->createElement(X(name.c_str()));
		elem->appendChild(subelem);
		(*pos)->marshal(subelem);
	}
}

void CSCCmdTimingPerSignal::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdTimingPerSignal::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (DOMNode *child = parent->getFirstChild(); child != 0; child =
	  child->getNextSibling()) {
		if ( child->getNodeType() == DOMNode::TEXT_NODE ) {
			continue;
		}
		char *name = XMLString::transcode(((DOMElement *)child)->getTagName());
		CSCCmdResult *result = nodeFactory->getObject(name);
		result->unmarshal((DOMElement *)child);
        CSCCmdSignal *value;
        if ( (value = dynamic_cast<CSCCmdSignal*>(result)) != 0 ) {
            m_signal = value;
        }
        else {
		    addWaveform(static_cast<CSCCmdWaveform*>(result));
        }
		XMLString::release(&name);
	}
}


std::string CSCCmdTimingPerSignal::toSTILString()const
{
	ostringstream ostr;

	std::vector<CSCCmdWaveform  *>::const_iterator pos;
	for ( pos = m_waveforms.begin(); pos != m_waveforms.end(); ++pos ) {
		ostr << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace << CSCCmdResult::m_tabSpace;
		ostr << CSC::STIL::quoteName(m_signal->getName()) << " { " ;
		ostr << (*pos)->toSTILString();
		ostr << "}" << endl;
	}

 	std::string stilStr = ostr.str();
	return stilStr;
}

