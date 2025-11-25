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
#ifndef _CMDDATAMODEL_VISUALIZE_SETNOTIFY_COLLECTION_H
#define _CMDDATAMODEL_VISUALIZE_SETNOTIFY_COLLECTION_H

#include <map>
#include <vector>
#include "VisualizeSetNotify.h"

class CSCVisualizeSetNotifyCollection  : public CSCCmdResult
{
 public:
	CSCVisualizeSetNotifyCollection ();
	~CSCVisualizeSetNotifyCollection ();


	CSCVisualizeSetNotifyCollection& operator=(const CSCVisualizeSetNotifyCollection& source);

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::VisualizeSetNotifyCollection;}

	void addNotify(CSCVisualizeSetNotify* setNotify);


	std::map<std::string,CSCVisualizeSetNotify*> getNotifyCollection()const {return m_mapNotify;}


private:
	void copyData(const CSCVisualizeSetNotifyCollection&	collection);
	std::map<std::string,CSCVisualizeSetNotify*> m_mapNotify;
};


#endif //_CMDDATAMODEL_VISUALIZE_SETNOTIFY_COLLECTION_H

