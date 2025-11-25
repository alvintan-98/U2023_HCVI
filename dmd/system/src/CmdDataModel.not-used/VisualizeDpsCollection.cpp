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
//   Description:    visualize dps data colleciton class
//
//-----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------
#include "VisualizeDpsCollection.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdNodeFactory.h"

//----------------------------------------------------------------------------
// declarations
//----------------------------------------------------------------------------

using namespace std;
//----------------------------------------------------------------------------
// CSCVisualizeDpsCollection
//----------------------------------------------------------------------------
CSCVisualizeDpsCollection::CSCVisualizeDpsCollection()
{


}

CSCVisualizeDpsCollection::~CSCVisualizeDpsCollection()
{
	map<string,CSCVisualizeDps*>::const_iterator posMap;
	for (posMap = m_mapDps.begin();posMap != m_mapDps.end(); ++posMap) {
		delete (*posMap).second;
	}
	m_mapDps.clear();

}



CSCVisualizeDpsCollection &CSCVisualizeDpsCollection::operator=(const CSCVisualizeDpsCollection&	collection)
{
    if ( &collection != this ) {
       copyData(collection);
    }
    return *this;
}

void CSCVisualizeDpsCollection::copyData(const CSCVisualizeDpsCollection&	collection)
{
	// clean the map
	map<string,CSCVisualizeDps*>::const_iterator pos;
	for (pos = m_mapDps.begin();pos != m_mapDps.end(); ++pos) {
		delete (*pos).second;
	}
	m_mapDps.clear();
	
	// copy 
	map<string,CSCVisualizeDps*> newCollection = collection.getDpsCollection();
	for (pos = newCollection.begin(); pos != newCollection.end(); ++pos) {
		CSCVisualizeDps* dps = new CSCVisualizeDps(*((*pos).second));
		CSCCmdSignal* signal = dps->getSignal();
		string name = signal->getName();
		m_mapDps[name] = dps;
	}
}

void CSCVisualizeDpsCollection::marshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCVisualizeDpsCollection::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

	DOMDocument *doc = parent->getOwnerDocument();;
	map<string,CSCVisualizeDps*>::iterator pos;
	CSCCmdResult::marshal(parent);
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (pos = m_mapDps.begin(); pos != m_mapDps.end(); ++pos) {
		string name = nodeFactory->getObjName((*pos).second->getObjType());
		DOMElement * elem = doc->createElement(X(name.c_str()));
        parent->appendChild(elem);
		(*pos).second->marshal(elem);
	}
}

void CSCVisualizeDpsCollection::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCVisualizeDpsCollection::marshal - Null pointer");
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
		addDpsToCollection((CSCVisualizeDps *)param);
		XMLString::release(&name);
	}
}

void CSCVisualizeDpsCollection::addDpsToCollection(CSCVisualizeDps* Dps)
{
	CSCCmdSignal* signal = Dps->getSignal();
    string name = signal->getName();
    m_mapDps[name] = Dps;
}



