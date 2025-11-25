#include <sstream>
#include "CmdTimingCollection.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdNodeFactory.h"

using namespace std;

void CSCCmdTimingCollection::marshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdTimingCollection::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	DOMDocument *doc = parent->getOwnerDocument();;
	CSCCmdResult::marshal(parent);
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (std::vector<CSCCmdTiming*>::iterator pos = m_timing.begin();
	  pos != m_timing.end(); ++pos) {
		std::string name = nodeFactory->getObjName((*pos)->getObjType());
		DOMElement * elem = doc->createElement(X(name.c_str()));
		(*pos)->marshal(elem);
		parent->appendChild(elem);
	}
}

void CSCCmdTimingCollection::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdTimingCollection::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	CSCCmdResult::unmarshal(parent);
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (DOMNode *child = parent->getFirstChild(); child != 0; child = child->
	  getNextSibling()) {
		if ( child->getNodeType() == DOMNode::TEXT_NODE ) {
			continue;
		}
		char *name = XMLString::transcode(((DOMElement *)child)->getTagName());
		CSCCmdResult *param = nodeFactory->getObject(name);
		param->unmarshal((DOMElement *)child);
		add(static_cast<CSCCmdTiming*>(param));
		XMLString::release(&name);
	}
}


// get string in stil format
std::string CSCCmdTimingCollection::toSTILString()const
{
	ostringstream ostr;
	for (std::vector<CSCCmdTiming*>::const_iterator pos = m_timing.begin();
	  pos != m_timing.end(); ++pos) {
		if (pos != m_timing.begin()) {
			ostr << endl;
		}
		ostr << (*pos)->toSTILString();
	}
 	std::string stilStr = ostr.str();
	return stilStr;
}

