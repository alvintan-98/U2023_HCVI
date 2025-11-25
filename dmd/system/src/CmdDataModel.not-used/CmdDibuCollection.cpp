//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2006
//
//   Version:        1.0
//
//   Date:           07/27/06
//
//   Author:         Hong Lin
//
//   Description:    dibu class
//
//-----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------

#include <xercesc/util/XMLString.hpp>
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdDibuCollection.h"

using namespace CSC::DMD;
using namespace std;

//----------------------------------------------------------------------------
// CSCCmdDibuCollection
//----------------------------------------------------------------------------
CSCCmdDibuCollection::CSCCmdDibuCollection()
{

}

CSCCmdDibuCollection::~CSCCmdDibuCollection()
{
	removeAll();
}


CSCCmdDibuCollection &CSCCmdDibuCollection::operator=(const CSCCmdDibuCollection&	dibuCol)
{
    if (&dibuCol != this) {
       copyData(dibuCol);
    }
    return *this;
}

void CSCCmdDibuCollection::copyData(const CSCCmdDibuCollection&	dibuCol)
{
	removeAll();
	m_mapDibu = dibuCol.m_mapDibu;
}

void CSCCmdDibuCollection::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdDibuCollection::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

	DOMDocument *doc = parent->getOwnerDocument();;
	CSCCmdResult::marshal(parent);
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (map<string,CSCCmdDibu*>::iterator pos = m_mapDibu.begin(); pos != m_mapDibu.end(); ++pos) {
		string name = nodeFactory->getObjName((*pos).second->getObjType());
		DOMElement *elem = doc->createElement(X(name.c_str()));
        parent->appendChild(elem);
		(*pos).second->marshal(elem);
	}
}

void CSCCmdDibuCollection::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdDibuCollection::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

	CSCCmdResult::unmarshal(parent);
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();

	for (DOMNode *child = parent->getFirstChild(); child != 0; child = child->getNextSibling()) {
		if ( child->getNodeType() == DOMNode::TEXT_NODE ) {
			continue;
		}
		char * name = XMLString::transcode(((DOMElement *)child)->getTagName());
		CSCCmdResult *param = nodeFactory->getObject(name);
		param->unmarshal((DOMElement *) child);
		addDibu((CSCCmdDibu *)param);
		XMLString::release(&name);
	}
}

// add dibu to collection, only one per signal
void CSCCmdDibuCollection::addDibu(CSCCmdDibu* dibu)
{
	string sigName = dibu->getSignalName();

	map<string,CSCCmdDibu*>::iterator pos = m_mapDibu.find(sigName.c_str());
	if (pos!=m_mapDibu.end()){
		delete pos->second;
		m_mapDibu.erase(pos);
	}

		m_mapDibu[sigName] = dibu;
	}


// remove all dibu in collection
void CSCCmdDibuCollection::removeAll()
{
	for (std::map<std::string,CSCCmdDibu*>::iterator pos = m_mapDibu.begin(); pos != m_mapDibu.end(); ++pos) {
		delete (pos->second);
	}
	m_mapDibu.clear();
}

