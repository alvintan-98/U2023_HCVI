//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2007
//
//   Version:        1.0
//
//   Date:           05/07/07
//
//   Author:         Hong Lin
//
//   Description:    hdvi waveform collectionclass
//
//-----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------
#include <xercesc/util/XMLString.hpp>
#include "CmdNodeFactory.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdHDVIWaveformCollection.h"

using namespace CSC::DMD;
using namespace std;

//----------------------------------------------------------------------------
// CSCCmdHDVIWaveformCollection
//----------------------------------------------------------------------------


CSCCmdHDVIWaveformCollection::~CSCCmdHDVIWaveformCollection()
{
	clearUp();
}


CSCCmdHDVIWaveformCollection &CSCCmdHDVIWaveformCollection::operator=(const CSCCmdHDVIWaveformCollection&	source)
{
    if (&source != this) {
       copyData(source);
    }
    return *this;
}

void CSCCmdHDVIWaveformCollection::copyData(const CSCCmdHDVIWaveformCollection&	source)
{
	clearUp();
	m_mapHDVIWaveform = source.m_mapHDVIWaveform;
}

void CSCCmdHDVIWaveformCollection::marshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdHDVIWaveformCollection::marshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

	DOMDocument *doc = parent->getOwnerDocument();;
	map<string,CSCCmdHDVIWaveform*>::const_iterator pos;
	CSCCmdResult::marshal(parent);
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (pos = m_mapHDVIWaveform.begin(); pos != m_mapHDVIWaveform.end(); ++pos) {
		string name = nodeFactory->getObjName(pos->second->getObjType());
		DOMElement * elem = doc->createElement(X(name.c_str()));
		pos->second->marshal(elem);
		parent->appendChild(elem);
	}
}

void CSCCmdHDVIWaveformCollection::unmarshal(DOMElement *parent)
{
    if ( parent == 0 ) {
        CSCErrorInvalidPointerException e("CSCCmdHDVIWaveformCollection::unmarshal - Null pointer");
        e.setFormattedMessage(e.getFormat(), "Test Executive");
        THROW_FORMAT(e);
    }

 	DOMNode *child;
	CSCCmdResult::unmarshal(parent);
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	clearUp();
	for ( child = parent->getFirstChild(); child != 0; child = child->getNextSibling()) {
		// skip empty text node.
		if ( child->getNodeType() == DOMNode::TEXT_NODE ) {
			continue;
		}
		char * name = XMLString::transcode(((DOMElement *)child)->getTagName());
		CSCCmdResult *param = nodeFactory->getObject(name);
		param->unmarshal((DOMElement *) child);
		addHDVIWaveform((CSCCmdHDVIWaveform *)param);
		XMLString::release(&name);
	}
}

void CSCCmdHDVIWaveformCollection::clearUp()
{
	map<string,CSCCmdHDVIWaveform*>::const_iterator pos;
	for (pos=m_mapHDVIWaveform.begin(); pos!=m_mapHDVIWaveform.end(); ++pos) {
		delete pos->second;
	}
	m_mapHDVIWaveform.clear();
}

void CSCCmdHDVIWaveformCollection::addHDVIWaveform(CSCCmdHDVIWaveform* hdviWaveform)
{
	m_mapHDVIWaveform[hdviWaveform->getWaveformName().c_str()] = hdviWaveform;
}


