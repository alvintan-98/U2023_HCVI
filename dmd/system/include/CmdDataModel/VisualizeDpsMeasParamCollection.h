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
#ifndef _CMDDATAMODEL_VISUALIZE_DPS_MEASPARAM_COLLECTION_H
#define _CMDDATAMODEL_VISUALIZE_DPS_MEASPARAM_COLLECTION_H

#include <map>
#include <vector>
#include "VisualizeDpsMeasParam.h"

class CSCVisualizeDpsMeasParamCollection  : public CSCCmdResult
{
 public:
	CSCVisualizeDpsMeasParamCollection ();
	~CSCVisualizeDpsMeasParamCollection ();
	CSCVisualizeDpsMeasParamCollection(const CSCVisualizeDpsMeasParamCollection& source);
	CSCVisualizeDpsMeasParamCollection& operator=(const CSCVisualizeDpsMeasParamCollection& source);

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::VisualizeDpsMeasParamCollection;}

	void addDpsMeasParamToCollection(CSCVisualizeDpsMeasParam* measParam);
	std::map<unsigned int,CSCVisualizeDpsMeasParam*> getDpsMeasParamCollection()const
	{return m_paramCollection;}


private:
	void copyData(const CSCVisualizeDpsMeasParamCollection&	source);

	std::map<unsigned int,CSCVisualizeDpsMeasParam*> m_paramCollection;
	
};


#endif //_CMDDATAMODEL_VISUALIZE_DPS_MEASPARAM_COLLECTION_H
