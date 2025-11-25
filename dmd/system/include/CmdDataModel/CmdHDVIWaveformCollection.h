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
//   Description:    HDVI collection class 
//
//-----------------------------------------------------------------------------
#ifndef _CMDDATAMODEL_HDVI_WAVEFORM_COLLECTION_H
#define _CMDDATAMODEL_HDVI_WAVEFORM_COLLECTION_H


#include <map>
#include <vector>
#include "CmdHDVIWaveform.h"

class CSCCmdHDVIWaveformCollection  : public CSCCmdResult
{
 public:


	~CSCCmdHDVIWaveformCollection ();


	CSCCmdHDVIWaveformCollection& operator=(const CSCCmdHDVIWaveformCollection& source);

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdHDVIWaveformCollection;}

	void addHDVIWaveform(CSCCmdHDVIWaveform* hdviWaveform);

	
	std::map<std::string,CSCCmdHDVIWaveform*> getHDVIWaveformMap()const {return m_mapHDVIWaveform;}
	int getHDVIWaveformNumber() const {return m_mapHDVIWaveform.size();}

	void clearUp();

private:
	void copyData(const CSCCmdHDVIWaveformCollection&	collection);

	// key - waveform name, val - CSCCmdHDVIWaveform
	std::map<std::string,CSCCmdHDVIWaveform*>		m_mapHDVIWaveform;
};


#endif //_CMDDATAMODEL_HDVI_WAVEFORM_COLLECTION_H


