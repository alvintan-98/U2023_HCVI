
#ifndef _CSC_CMD_WaveformToolScanInfo_H_
#define _CSC_CMD_WaveformToolScanInfo_H_

#include <string>
#include <vector>
#include "CmdResult.h"
#include "CscDmdApi.h"

class CSCCmdWaveformToolScanInfo : public CSCCmdResult
{
public:
	CSCCmdWaveformToolScanInfo(){
		m_addr = -1;
		m_cycleCnt = -1;
		m_cellCnt = -1;
		m_scanType = (CSC::DMD::CSCSignalScanType)0;
	};
	~CSCCmdWaveformToolScanInfo() { 
		m_signalName.clear();
		m_stilXref.clear();
		m_cellName.clear();
	}

	CSCCmdWaveformToolScanInfo(const CSCCmdWaveformToolScanInfo& source) {
		copyData(source);
	}
	CSCCmdWaveformToolScanInfo& operator=(const CSCCmdWaveformToolScanInfo& source) {
		if (this != &source) {
			copyData(source);
		}
		return *this;
	}

	virtual void marshal(DOMElement *parent);
	virtual void unmarshal(DOMElement *parent);
	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::WaveformToolScanInfo;
	}

	void setSignalName(const std::string& name) { m_signalName = name; }
	std::string getSignalName() const { return m_signalName; }
	
	void setVecAddr(unsigned long long addr ) { m_addr  = addr; }
	unsigned long long getVecAddr() { return m_addr; }

	void setCycleCnt(unsigned long long cycleCnt ) { m_cycleCnt  = cycleCnt; }
	unsigned long long getCycleCnt() { return m_cycleCnt; }

	void setCellCnt(unsigned long long cellCnt ) { m_cellCnt  = cellCnt; }
	unsigned long long getCellCnt() { return m_cellCnt; }

	void setScanType(CSC::DMD::CSCSignalScanType scanType) {m_scanType = scanType;}
	CSC::DMD::CSCSignalScanType getScanType() {return m_scanType;}

	void setCellName(std::string cellName) {m_cellName = cellName;}
	std::string getCellName() {return m_cellName;}

	void setStilXref(std::string stilXref) {m_stilXref = stilXref;}
	std::string getStilXref() {return m_stilXref;}

private:
	void copyData(const CSCCmdWaveformToolScanInfo& source) {
		m_signalName = source.m_signalName;
		m_addr = source.m_addr;
		m_cycleCnt = source.m_cycleCnt;
		m_cellCnt = source.m_cellCnt;
		m_stilXref = source.m_stilXref;
		m_scanType = source.m_scanType;
		m_cellName = source.m_cellName;
	}

	std::string						m_signalName;
	std::string						m_stilXref;
	std::string						m_cellName;
	long long						m_addr;
	long long						m_cycleCnt;
	long long						m_cellCnt;
	CSC::DMD::CSCSignalScanType		m_scanType;
};

#endif //_CSC_CMD_WaveformToolScanInfo_H_


