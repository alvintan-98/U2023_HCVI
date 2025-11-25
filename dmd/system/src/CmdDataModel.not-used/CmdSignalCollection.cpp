#include "CmdSignalCollection.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdNodeFactory.h"

using namespace std;

CSCCmdSignalCollection::~CSCCmdSignalCollection()
{
	for (std::vector<CSCCmdSignal*>::iterator pos = m_signals.begin();
	  pos != m_signals.end(); ++pos) {
		delete *pos;
	}
	m_signals.clear();
}

void CSCCmdSignalCollection::marshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdSignalCollection::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

	DOMDocument *doc = parent->getOwnerDocument();;
	vector <CSCCmdSignal *>::iterator pos;
	CSCCmdResult::marshal(parent);
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (pos = m_signals.begin(); pos != m_signals.end(); ++pos) {
		string name = nodeFactory->getObjName((*pos)->getObjType());
		DOMElement * elem = doc->createElement(X(name.c_str()));
		(*pos)->marshal(elem);
		parent->appendChild(elem);
	}
}

void CSCCmdSignalCollection::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCCmdSignalCollection::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}
	DOMNode *child;
	CSCCmdResult::unmarshal(parent);
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	// get <result> node.
	// traverse all child nodes, get the data and set to m_signals.
	for ( child = parent->getFirstChild(); child != 0; child = child->
	  getNextSibling()) {
		// skip empty text node.
		if ( child->getNodeType() == DOMNode::TEXT_NODE ) {
			continue;
		}
		char * name = XMLString::transcode(((DOMElement *)child)->getTagName());
		CSCCmdResult *param = nodeFactory->getObject(name);
		param->unmarshal((DOMElement *) child);
		add((CSCCmdSignal *)param);
		XMLString::release(&name);
	}
}

void CSCCmdSignalCollection::getElementals(const std::string& name,
  std::vector<CSCCmdSignal*>&elementals) const
{
	CSCCmdSignal *signal = findByName(name);
	if (signal != 0) {
		if (signal->isElemental() == true) {
			elementals.push_back(signal);
		} else {
			std::vector<string>members = signal->getMemberNames();
			for (std::vector<string>::const_iterator pos = members.begin();
			  pos != members.end(); ++pos) {
				getElementals(*pos, elementals);
			}
		}
	}
}

std::string CSCCmdSignalCollection::toSTILString()const
{
	ostringstream ostrElem;	
	ostrElem << "Signals " << "{" << endl;
	for (std::vector<CSCCmdSignal*>::const_iterator pos = m_signals.begin();pos != m_signals.end(); ++pos) {
		if ((*pos)->isElemental() == true) {
			string sigSTILStr = (*pos)->toSTILString();
			ostrElem << sigSTILStr << endl;
		}
	}
	ostrElem << "}" << endl << endl;

	ostringstream ostrGroup;	
	ostrGroup << "SignalGroups " << "{" << endl;
	for (std::vector<CSCCmdSignal*>::const_iterator posg = m_signals.begin();posg != m_signals.end(); ++posg) {
		if ((*posg)->isElemental()!=true) {
			string sigSTILStr = (*posg)->toSTILString();
			ostrGroup << sigSTILStr << endl;
		}
	}
	ostrGroup << "}" << endl;

 	std::string stilStr;
	stilStr = ostrElem.str() + ostrGroup.str();
	return stilStr;
}

