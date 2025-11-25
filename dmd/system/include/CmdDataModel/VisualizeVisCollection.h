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
#ifndef _CMDDATAMODEL_VISUALIZE_VIS_COLLECTION_H
#define _CMDDATAMODEL_VISUALIZE_VIS_COLLECTION_H

#include <map>
#include <vector>
#include "VisualizeVis.h"

class CSCVisualizeVisCollection  : public CSCCmdResult
{
 public:
	CSCVisualizeVisCollection ();
	~CSCVisualizeVisCollection ();


	CSCVisualizeVisCollection& operator=(const CSCVisualizeVisCollection& source);

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::VisualizeVisCollection;}

	void addVisToCollection(CSCVisualizeVis* vis);


	std::map<std::string,CSCVisualizeVis*> getVisCollection()const {return m_mapVis;}
	
private:
	void copyData(const CSCVisualizeVisCollection&	collection);
	std::map<std::string,CSCVisualizeVis*> m_mapVis;
};


#endif //_CMDDATAMODEL_VISUALIZE_VIS_COLLECTION_H
