//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2005
//
//   Version:        1.0
//
//   Date:           04/16/05
//
//   Author:         Hong Lin
//
//   Description:    visualize dps meas param colleciton class
//
//-----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------
#include "VisualizeDpsMeasParamCollection.h"
#include "CSCGenericException.h"
#include "CFatalException.h"
#include "CmdNodeFactory.h"

//----------------------------------------------------------------------------
// declarations
//----------------------------------------------------------------------------


 using namespace std;                                                   
//----------------------------------------------------------------------------
// CSCVisualizeDpsMeasParamCollection
//----------------------------------------------------------------------------
CSCVisualizeDpsMeasParamCollection::CSCVisualizeDpsMeasParamCollection()
{


}

CSCVisualizeDpsMeasParamCollection::~CSCVisualizeDpsMeasParamCollection()
{
 	// clean up map
	map<unsigned int,CSCVisualizeDpsMeasParam*>::const_iterator pos;
	for (pos = m_paramCollection.begin();pos != m_paramCollection.end(); ++pos) {
		delete (*pos).second;
	}
	m_paramCollection.clear();
}

CSCVisualizeDpsMeasParamCollection::CSCVisualizeDpsMeasParamCollection(const CSCVisualizeDpsMeasParamCollection&	source)
{
    if ( &source != this ) {
        copyData(source);
    }
}

CSCVisualizeDpsMeasParamCollection &CSCVisualizeDpsMeasParamCollection::operator=(const CSCVisualizeDpsMeasParamCollection&	source)
{
    if ( &source != this ) {
       copyData(source);
    }
    return *this;
}

void CSCVisualizeDpsMeasParamCollection::copyData(const CSCVisualizeDpsMeasParamCollection&	source)
{
	// clean up map
	map<unsigned int,CSCVisualizeDpsMeasParam*>::const_iterator pos;
	for (pos = m_paramCollection.begin();pos != m_paramCollection.end(); ++pos) {
		delete (*pos).second;
	}
	m_paramCollection.clear();
	
	// copy new data to map
	map<unsigned int,CSCVisualizeDpsMeasParam*> newCollection = source.getDpsMeasParamCollection();
	for (pos = newCollection.begin(); pos != newCollection.end(); ++pos) {
		CSCVisualizeDpsMeasParam* measParam = new CSCVisualizeDpsMeasParam(*((*pos).second));
		unsigned int index = measParam->getParamIndex();
		m_paramCollection[index] = measParam;
	}
}

void CSCVisualizeDpsMeasParamCollection::marshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCVisualizeDpsMeasParamCollection::marshal - Null pointer");
		e.setFormattedMessage(e.getFormat(), "Test Executive");
		THROW_FORMAT(e);
	}

	DOMDocument *doc = parent->getOwnerDocument();;
	std::map<unsigned int,CSCVisualizeDpsMeasParam*>::iterator pos;
	CSCCmdResult::marshal(parent);
	CSCCmdNodeFactory *nodeFactory = CSCCmdNodeFactory::getInstance();
	for (pos = m_paramCollection.begin(); pos != m_paramCollection.end(); ++pos) {
		string name = nodeFactory->getObjName((*pos).second->getObjType());
		DOMElement * elem = doc->createElement(X(name.c_str()));
        parent->appendChild(elem);
		(*pos).second->marshal(elem);

	}
}

void CSCVisualizeDpsMeasParamCollection::unmarshal(DOMElement *parent)
{
	if ( parent == 0 ) {
		CSCErrorInvalidPointerException e(
		  "CSCVisualizeDpsMeasParamCollection::marshal - Null pointer");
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
		addDpsMeasParamToCollection((CSCVisualizeDpsMeasParam *)param);
		XMLString::release(&name);
	}
}

void CSCVisualizeDpsMeasParamCollection::addDpsMeasParamToCollection(CSCVisualizeDpsMeasParam* measParam)
{
	unsigned int index = measParam->getParamIndex();
	m_paramCollection[index] = measParam;
}





