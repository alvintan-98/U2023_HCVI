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
//   Description:    visualize pin pmu data colleciton class
//
//-----------------------------------------------------------------------------
#ifndef _CMDDATAMODEL_VISUALIZE_PINPMU_COLLECTION_H
#define _CMDDATAMODEL_VISUALIZE_PINPMU_COLLECTION_H

#include <map>
#include <vector>
#include "VisualizePinPmu.h"

class CSCVisualizePinPmuCollection  : public CSCCmdResult
{
 public:
	CSCVisualizePinPmuCollection ();
	~CSCVisualizePinPmuCollection ();


	CSCVisualizePinPmuCollection& operator=(const CSCVisualizePinPmuCollection& source);

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::VisualizePinPmuCollection;}

	void addPinPmuToCollection(CSCVisualizePinPmu* pinState);


	std::map<std::string,CSCVisualizePinPmu*> getPinPmuCollection()const {return m_mapPinPmu;}
	
private:
	void copyData(const CSCVisualizePinPmuCollection&	collection);
	std::map<std::string,CSCVisualizePinPmu*> m_mapPinPmu;
};


#endif //_CMDDATAMODEL_VISUALIZE_PINPMU_COLLECTION_H
