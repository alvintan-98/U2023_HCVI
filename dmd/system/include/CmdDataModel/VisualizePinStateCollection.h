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
#ifndef _CMDDATAMODEL_VISUALIZE_PINSTATE_COLLECTION_H
#define _CMDDATAMODEL_VISUALIZE_PINSTATE_COLLECTION_H

#include <map>
#include <vector>
#include "VisualizePinState.h"

class CSCVisualizePinStateCollection  : public CSCCmdResult
{
 public:
	CSCVisualizePinStateCollection ();
	~CSCVisualizePinStateCollection ();


	CSCVisualizePinStateCollection& operator=(const CSCVisualizePinStateCollection& source);

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::VisualizePinStateCollection;}

	void addPinStateToCollection(CSCVisualizePinState* pinState);


	std::map<std::string,CSCVisualizePinState*> getPinStateCollection()const {return m_mapPinState;}
	
private:
	void copyData(const CSCVisualizePinStateCollection&	collection);
	std::map<std::string,CSCVisualizePinState*> m_mapPinState;
};


#endif //_CMDDATAMODEL_VISUALIZE_PINSTATE_COLLECTION_H
