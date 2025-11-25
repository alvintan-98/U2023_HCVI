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
//   Description:    visualize pin pmu data colleciton class
//
//-----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------
#include "VisualizePinPmuCollection.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdNodeFactory.h"

//----------------------------------------------------------------------------
// declarations
//----------------------------------------------------------------------------

using namespace std;
//----------------------------------------------------------------------------
// CSCVisualizePinPmuCollection 
//----------------------------------------------------------------------------
CSCVisualizePinPmuCollection::CSCVisualizePinPmuCollection()
{


}

CSCVisualizePinPmuCollection::~CSCVisualizePinPmuCollection()
{
	map<string,CSCVisualizePinPmu*>::const_iterator posMap;
	for (posMap = m_mapPinPmu.begin();posMap != m_mapPinPmu.end(); ++posMap) {
		delete (*posMap).second;
	}
	m_mapPinPmu.clear();

}



CSCVisualizePinPmuCollection &CSCVisualizePinPmuCollection::operator=(const CSCVisualizePinPmuCollection&	collection)
{
    if ( &collection != this ) {
       copyData(collection);
    }
    return *this;
}

void CSCVisualizePinPmuCollection::copyData(const CSCVisualizePinPmuCollection&	collection)
{
	map<string,CSCVisualizePinPmu*>::const_iterator pos;
	for (pos = m_mapPinPmu.begin();pos != m_mapPinPmu.end(); ++pos) {
		delete (*pos).second;
	}
	m_mapPinPmu.clear();
	
	map<string,CSCVisualizePinPmu*> newCollection = collection.getPinPmuCollection();
	for (pos = newCollection.begin(); pos != newCollection.end(); ++pos) {
		CSCVisualizePinPmu* pinPmu = new CSCVisualizePinPmu(*((*pos).second));
		CSCCmdSignal* signal = pinPmu->getSignal();
		string name = signal->getName();
		m_mapPinPmu[name] = pinPmu;
	}
}

void CSCVisualizePinPmuCollection::marshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCVisualizePinPmuCollection::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

	DOMDocument *doc = parent->getOwnerDocument();;
	map<string,CSCVisualizePinPmu*>::iterator pos;
	CSCCmdResult::marshal(parent);
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (pos = m_mapPinPmu.begin(); pos != m_mapPinPmu.end(); ++pos) {
		string name = nodeFactory->getObjName((*pos).second->getObjType());
		DOMElement * elem = doc->createElement(X(name.c_str()));
        parent->appendChild(elem);
		(*pos).second->marshal(elem);
	}
}

void CSCVisualizePinPmuCollection::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCVisualizePinPmuCollection::marshal - Null pointer");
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
		addPinPmuToCollection((CSCVisualizePinPmu *)param);
		XMLString::release(&name);
	}
}

void CSCVisualizePinPmuCollection::addPinPmuToCollection(CSCVisualizePinPmu* PinPmu)
{
	CSCCmdSignal* signal = PinPmu->getSignal();
	string name = signal->getName();
	m_mapPinPmu[name] = PinPmu;
}


