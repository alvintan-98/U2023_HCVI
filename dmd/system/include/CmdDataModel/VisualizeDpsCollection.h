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
#ifndef _CMDDATAMODEL_VISUALIZE_DPS_COLLECTION_H
#define _CMDDATAMODEL_VISUALIZE_DPS_COLLECTION_H

#include <map>
#include <vector>
#include "VisualizeDps.h"

class CSCVisualizeDpsCollection  : public CSCCmdResult
{
 public:
	CSCVisualizeDpsCollection ();
	~CSCVisualizeDpsCollection ();


	CSCVisualizeDpsCollection& operator=(const CSCVisualizeDpsCollection& source);

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::VisualizeDpsCollection;}

	void addDpsToCollection(CSCVisualizeDps* dps);


	std::map<std::string,CSCVisualizeDps*> getDpsCollection()const {return m_mapDps;}
	
private:
	void copyData(const CSCVisualizeDpsCollection&	collection);
	std::map<std::string,CSCVisualizeDps*> m_mapDps;
};


#endif //_CMDDATAMODEL_VISUALIZE_DPS_COLLECTION_H
