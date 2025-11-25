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
//   Description:    visualize vis data colleciton class
//
//-----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------
#include "VisualizeVisCollection.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdNodeFactory.h"

//----------------------------------------------------------------------------
// declarations
//----------------------------------------------------------------------------

using namespace std;
//----------------------------------------------------------------------------
// CSCVisualizeVisCollection
//----------------------------------------------------------------------------
CSCVisualizeVisCollection::CSCVisualizeVisCollection()
{


}

CSCVisualizeVisCollection::~CSCVisualizeVisCollection()
{
	map<string,CSCVisualizeVis*>::const_iterator posMap;
	for (posMap = m_mapVis.begin();posMap != m_mapVis.end(); ++posMap) {
		delete (*posMap).second;
	}
	m_mapVis.clear();

}



CSCVisualizeVisCollection &CSCVisualizeVisCollection::operator=(const CSCVisualizeVisCollection&	collection)
{
    if ( &collection != this ) {
       copyData(collection);
    }
    return *this;
}

void CSCVisualizeVisCollection::copyData(const CSCVisualizeVisCollection&	collection)
{
	map<string,CSCVisualizeVis*>::const_iterator pos;
	for (pos = m_mapVis.begin();pos != m_mapVis.end(); ++pos) {
		delete (*pos).second;
	}
	m_mapVis.clear();
	
	map<string,CSCVisualizeVis*> newCollection = collection.getVisCollection();
	for (pos = newCollection.begin(); pos != newCollection.end(); ++pos) {
		CSCVisualizeVis* vis = new CSCVisualizeVis(*((*pos).second));
		CSCCmdSignal* signal = vis->getSignal();
		string name = signal->getName();
		m_mapVis[name] = vis;
	}
}

void CSCVisualizeVisCollection::marshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCVisualizeVisCollection::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

	DOMDocument *doc = parent->getOwnerDocument();;
	map<string,CSCVisualizeVis*>::iterator pos;
	CSCCmdResult::marshal(parent);
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (pos = m_mapVis.begin(); pos != m_mapVis.end(); ++pos) {
		string name = nodeFactory->getObjName((*pos).second->getObjType());
		DOMElement * elem = doc->createElement(X(name.c_str()));
        parent->appendChild(elem);
		(*pos).second->marshal(elem);
	}
}

void CSCVisualizeVisCollection::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCVisualizeVisCollection::marshal - Null pointer");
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
		addVisToCollection((CSCVisualizeVis *)param);
		XMLString::release(&name);
	}
}

void CSCVisualizeVisCollection::addVisToCollection(CSCVisualizeVis* Vis)
{
	CSCCmdSignal* signal = Vis->getSignal();
	string name = signal->getName();
	m_mapVis[name] = Vis;
}


