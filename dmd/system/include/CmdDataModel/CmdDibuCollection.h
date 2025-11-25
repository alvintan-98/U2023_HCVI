//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2006
//
//   Version:        1.0
//
//   Date:           07/24/06
//
//   Author:         Hong Lin
//
//   Description:    dibu collection class 
//
//-----------------------------------------------------------------------------
#ifndef _CMDDATAMODEL_DIBU_COLLECTION_H
#define _CMDDATAMODEL_DIBU_COLLECTION_H


#include <map>
#include <vector>
#include "CmdDibu.h"

class CSCCmdDibuCollection  : public CSCCmdResult
{
 public:
	CSCCmdDibuCollection ();
	~CSCCmdDibuCollection ();


	CSCCmdDibuCollection& operator=(const CSCCmdDibuCollection& source);

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdDibuCollection;}

	void addDibu(CSCCmdDibu* dibu);


	void removeAll();


	std::map<std::string,CSCCmdDibu*> getDibuCollection()const {return m_mapDibu;}


private:
	void copyData(const CSCCmdDibuCollection&	collection);

	std::map<std::string,CSCCmdDibu*>		m_mapDibu;
};


#endif //_CMDDATAMODEL_DIBU_COLLECTION_H


