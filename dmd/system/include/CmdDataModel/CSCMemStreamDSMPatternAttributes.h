#ifndef _CSC_MEM_STREAM_DSM_PATTERN_ATTRIBUTES_H_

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

class CSCMemStreamDSMPatternAttributes : public CSCMemStream
{
public:
	
	CSCMemStreamDSMPatternAttributes(){
		m_bitsPerWord = 0;
		m_size = 0;
		m_rowCount = 0;
		m_columnCount = 0;
		m_isFastColumn = true;
		m_isMSB = true;
	}
	CSCMemStreamDSMPatternAttributes(const CSCMemStreamDSMPatternAttributes& source) {
		if (&source != this) {
			copyData(source);
		}
	}

	~CSCMemStreamDSMPatternAttributes(){
	}
	CSCMemStreamDSMPatternAttributes& operator=(const CSCMemStreamDSMPatternAttributes& source){
		if (&source != this) {
			copyData(source);
			}
		return *this;
	}

	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::MemStreamDSMPatternAttributes;
	}

public:
	void setPatternName(std::string name) {m_patternName = name;}
	std::string getPatternName() const {return m_patternName;}

	void setBitsPerWord(unsigned int bitsPerWord) {m_bitsPerWord = bitsPerWord;}
	unsigned int  getBitsPerWord() {return m_bitsPerWord;}

	void setSize(unsigned int size) {m_size = size;}
	unsigned int  getSize() {return m_size;}

	void setRowCount(unsigned int rowCount) {m_rowCount = rowCount;}
	unsigned int  getRowCount() {return m_rowCount;}

	void setColumnCount(unsigned int columnCount) {m_columnCount = columnCount;}
	unsigned int  getColumnCount() {return m_columnCount;}

	void setFastColumn(bool isFastColumn) {m_isFastColumn = isFastColumn;}
	bool isFastColumn() {return m_isFastColumn;}

	void setMSB(bool isMSB) {m_isMSB = isMSB;}
	bool isMSB() {return m_isMSB;}

protected:

	void copyData(const CSCMemStreamDSMPatternAttributes& source);
	virtual void serialize();
	virtual void unserialize();

private:

	friend CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
	  const CSCMemStreamDSMPatternAttributes& object);
	friend CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
	  CSCMemStreamDSMPatternAttributes& object);

	std::string		m_patternName;
	unsigned int 	m_bitsPerWord;
	unsigned int 	m_size;
	unsigned int 	m_rowCount;
	unsigned int 	m_columnCount;
	bool			m_isFastColumn;
	bool			m_isMSB;

};

extern CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamDSMPatternAttributes& object);
extern CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamDSMPatternAttributes& object);


#define  _CSC_MEM_STREAM_DSM_PATTERN_ATTRIBUTES_H_
#endif //_CSC_MEM_STREAM_DSM_PATTERN_ATTRIBUTES_H_



