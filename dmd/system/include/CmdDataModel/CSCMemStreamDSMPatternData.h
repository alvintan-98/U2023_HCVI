#ifndef _CSC_MEM_STREAM_DSM_PATTERN_DATA_H_

#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <stdio.h>
#include <xercesc/util/PlatformUtils.hpp>
#include "CSCCmdDataDefs.h"
#include <string>
#include <vector>
#include "CmdResult.h"
#include "TstExecCmd.h"
#include <iostream>
#include "CscDmdApi.h"
#include "CSCMemStream.h"

class CSCMemStreamDSMPatternData : public CSCMemStream
{
public:
	
	CSCMemStreamDSMPatternData(){
		m_patternData.clear();
		m_siteNumber = 0;
		m_mode = 0;				
		m_wordSizeByte = 0;
		m_patternSize = 0;
		m_rowCount = 0;
		m_colCount = 0;
	}
	CSCMemStreamDSMPatternData(const CSCMemStreamDSMPatternData& source) {
		if (&source != this) {
			copyData(source);
		}
	}

	~CSCMemStreamDSMPatternData(){
		m_patternData.clear();
	}
	CSCMemStreamDSMPatternData& operator=(const CSCMemStreamDSMPatternData& source){
		if (&source != this) {
			copyData(source);
			}
		return *this;
	}

	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::MemStreamDSMPatternData;
	}

public:
	void setConfigName(std::string name) {m_configName = name;}
	std::string getConfigName() const {return m_configName;}

	void setSignalName(std::string name) {m_signalName = name;}
	std::string getSignalName() const {return m_signalName;}

	void setPatternName(std::string name) {m_patternName = name;}
	std::string getPatternName() const {return m_patternName;}

	void setSiteNumber(unsigned int site) {m_siteNumber = site;}
	unsigned int  getSiteNumber() {return m_siteNumber;}

	void setMode(unsigned int mode) {m_mode = mode;}
	unsigned int getMode() {return m_mode;}

	void setWordSizeByte(unsigned int wordSizeByte) {m_wordSizeByte=wordSizeByte;}
	unsigned int getWordSizeByte() {return m_wordSizeByte;}

	void setPatternSize(unsigned int patternSize) {m_patternSize=patternSize;}
	unsigned int getPatternSize() {return m_patternSize;}

	void setRowCount(unsigned int count) {m_rowCount=count;}
	unsigned int getRowCount() {return m_rowCount;}

	void setColCount(unsigned int count) {m_colCount=count;}
	unsigned int getColCount() {return m_colCount;}

	void setPatternData(const std::vector<unsigned long long>& data){
		m_patternData = data;
	}
	void addPatternData(unsigned long long data) {
		m_patternData.push_back(data);
	}
	void getPatternData(std::vector<unsigned long long>& data){
		data = m_patternData;
	}


protected:
	void copyData(const CSCMemStreamDSMPatternData& source);
	virtual void serialize();
	virtual void unserialize();

private:

	friend CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
	  const CSCMemStreamDSMPatternData& object);
	friend CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
	  CSCMemStreamDSMPatternData& object);

	std::string		m_configName;
	std::string		m_signalName;
	std::string		m_patternName;
	unsigned int 	m_siteNumber;
	unsigned int	m_mode;				//0-linear; 1-array

	unsigned int 	m_wordSizeByte;
	unsigned int	m_patternSize;
	unsigned int 	m_rowCount;
	unsigned int	m_colCount;

	std::vector<unsigned long long>		m_patternData;
};

extern CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamDSMPatternData& object);
extern CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamDSMPatternData& object);


#define  _CSC_MEM_STREAM_DSM_PATTERN_DATA_H_
#endif  //_CSC_MEM_STREAM_DSM_PATTERN_DATA_H_



