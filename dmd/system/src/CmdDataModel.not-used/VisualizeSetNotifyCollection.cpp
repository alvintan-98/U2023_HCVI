//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:        1.0
//
//   Date:           06/16/05
//
//   Author:         Hong Lin
//
//   Description:    visualize set notify colleciton class
//
//-----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------
#include "VisualizeSetNotifyCollection.h"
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
CSCVisualizeSetNotifyCollection::CSCVisualizeSetNotifyCollection()
{


}

CSCVisualizeSetNotifyCollection::~CSCVisualizeSetNotifyCollection()
{
	map<string,CSCVisualizeSetNotify*>::const_iterator pos;
	for (pos = m_mapNotify.begin();pos != m_mapNotify.end(); ++pos) {
		delete (*pos).second;
	}
	m_mapNotify.clear();
}



CSCVisualizeSetNotifyCollection &CSCVisualizeSetNotifyCollection::operator=(const CSCVisualizeSetNotifyCollection&	collection)
{
    if ( &collection != this ) {
       copyData(collection);
    }
    return *this;
}

void CSCVisualizeSetNotifyCollection::copyData(const CSCVisualizeSetNotifyCollection&	collection)
{
	//clean up old data from map
	map<string,CSCVisualizeSetNotify*>::const_iterator mpos;
	for (mpos = m_mapNotify.begin();mpos != m_mapNotify.end(); ++mpos) {
		if ((*mpos).second) {
			delete (*mpos).second;
		}
	}
	m_mapNotify.clear();

	// copy new data to map
	map<string,CSCVisualizeSetNotify*> newMap = collection.getNotifyCollection();
	for (mpos = newMap.begin();mpos != newMap.end(); ++mpos) {
		CSCVisualizeSetNotify* notify = new CSCVisualizeSetNotify(*((*mpos).second));
		string name = notify->getSignalName();
		m_mapNotify[name] = notify;
	}
}

void CSCVisualizeSetNotifyCollection::marshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCVisualizeSetNotifyCollection::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

	DOMDocument *doc = parent->getOwnerDocument();;
	map<string,CSCVisualizeSetNotify*>::iterator pos;
	CSCCmdResult::marshal(parent);
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (pos = m_mapNotify.begin(); pos != m_mapNotify.end(); ++pos) {
		string name = nodeFactory->getObjName((*pos).second->getObjType());
		DOMElement * elem = doc->createElement(X(name.c_str()));
        parent->appendChild(elem);
		(*pos).second->marshal(elem);
	}
}

void CSCVisualizeSetNotifyCollection::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCVisualizeSetNotifyCollection::marshal - Null pointer");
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
		addNotify((CSCVisualizeSetNotify *)param);
		XMLString::release(&name);
	}
}

void CSCVisualizeSetNotifyCollection::addNotify(CSCVisualizeSetNotify* setNotify)
{
	string name = setNotify->getSignalName();
	m_mapNotify[name] = setNotify;
}


