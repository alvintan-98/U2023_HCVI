//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:        1.0
//
//   Date:           03/16/05
//
//   Author:         Hong Lin
//
//   Description:    visualize pin state data colleciton class
//
//-----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------
#include "VisualizePinStateCollection.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdNodeFactory.h"

//----------------------------------------------------------------------------
// declarations
//----------------------------------------------------------------------------

using namespace std;
//----------------------------------------------------------------------------
// CSCVisualizePinStateCollection 
//----------------------------------------------------------------------------
CSCVisualizePinStateCollection::CSCVisualizePinStateCollection()
{


}

CSCVisualizePinStateCollection::~CSCVisualizePinStateCollection()
{
	map<string,CSCVisualizePinState*>::const_iterator posMap;
	for (posMap = m_mapPinState.begin();posMap != m_mapPinState.end(); ++posMap) {
		delete (*posMap).second;
	}
	m_mapPinState.clear();

}



CSCVisualizePinStateCollection &CSCVisualizePinStateCollection::operator=(const CSCVisualizePinStateCollection&	collection)
{
    if ( &collection != this ) {
       copyData(collection);
    }
    return *this;
}

void CSCVisualizePinStateCollection::copyData(const CSCVisualizePinStateCollection&	collection)
{
	map<string,CSCVisualizePinState*>::const_iterator pos;
	for (pos = m_mapPinState.begin();pos != m_mapPinState.end(); ++pos) {
		delete (*pos).second;
	}
	m_mapPinState.clear();
	
	map<string,CSCVisualizePinState*> newCollection = collection.getPinStateCollection();
	for (pos = newCollection.begin(); pos != newCollection.end(); ++pos) {
		CSCVisualizePinState* pinState = new CSCVisualizePinState(*((*pos).second));
		CSCCmdSignal* signal = pinState->getSignal();
		string name = signal->getName();
		m_mapPinState[name] = pinState;
	}
}

void CSCVisualizePinStateCollection::marshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCVisualizePinStateCollection::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

	DOMDocument *doc = parent->getOwnerDocument();;
	map<string,CSCVisualizePinState*>::iterator pos;
	CSCCmdResult::marshal(parent);
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (pos = m_mapPinState.begin(); pos != m_mapPinState.end(); ++pos) {
		string name = nodeFactory->getObjName((*pos).second->getObjType());
		DOMElement * elem = doc->createElement(X(name.c_str()));
        parent->appendChild(elem);
		(*pos).second->marshal(elem);
	}
}

void CSCVisualizePinStateCollection::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCVisualizePinStateCollection::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

	DOMNode *child;
	CSCCmdResult::unmarshal(parent);
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();

	for ( child = parent->getFirstChild(); child != 0; child = child->getNextSibling()) {
		if ( child->getNodeType() == DOMNode::TEXT_NODE ) {
			continue;
		}
		char * name = XMLString::transcode(((DOMElement *)child)->getTagName());
		CSCCmdResult *param = nodeFactory->getObject(name);
		param->unmarshal((DOMElement *) child);
		addPinStateToCollection((CSCVisualizePinState *)param);
		XMLString::release(&name);
	}
}

void CSCVisualizePinStateCollection::addPinStateToCollection(CSCVisualizePinState* pinState)
{
	CSCCmdSignal* signal = pinState->getSignal();
	string name = signal->getName();
	m_mapPinState[name] = pinState;
}

