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
//   Description:    waveform infor per signal data class
//
//-----------------------------------------------------------------------------

#ifndef _CMDDATAMODEL_HDVI_WAVEFORM_H
#define _CMDDATAMODEL_HDVI_WAVEFORM_H

#include <string>
#include "CmdResult.h"
#include "CmdSignal.h"
#include "CmdIntCollection.h"
#include "CscDmdApi.h"

class CSCCmdHDVIWaveform : public CSCCmdResult
{
public:


	virtual ~ CSCCmdHDVIWaveform ();


	CSCCmdHDVIWaveform& operator=(const CSCCmdHDVIWaveform& source);

	void marshal(DOMElement *root);
	void unmarshal(DOMElement *root);
	cscCmdData::eXMLObjectType getObjType() const { return cscCmdData::CmdHDVIWaveform;}

	void setWaveformName(const std::string&  waveformName){m_waveformName = waveformName;}
	std::string getWaveformName() const {return m_waveformName;}

	void setWaveformAddr(unsigned int waveformAddr){m_waveformAddr = waveformAddr;}
	unsigned int getWaveformAddr() const {return m_waveformAddr;}

	void setWaveformSize(unsigned int waveformSize){m_waveformSize = waveformSize;}
	unsigned int getWaveformSize() const {return m_waveformSize;}

private:
	void copyData(const CSCCmdHDVIWaveform &WaveformInfo); 

	std::string					m_waveformName;
	unsigned int				m_waveformAddr;
	unsigned int				m_waveformSize;
};

#endif //_CMDDATAMODEL_HDVI_WAVEFORM_H

