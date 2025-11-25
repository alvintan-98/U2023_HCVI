#ifndef _CSC_MEM_STREAM_DCMPAGE_H_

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

class CSCMemStreamDCMPage : public CSCMemStream
{
public:
	
	CSCMemStreamDCMPage(){
		m_errmsg.clear();
		m_status = CSC::DMD::EVENT_OK;

		m_pageIndex = 0;
		m_startOfCaptured = 0;
		m_pageSize = DEFAULT_PAGE_SIZE;
		
		m_wordWidthInBytes = 8;
		m_wordWidthInBits = 32;
		
		m_pRow = 0;
		m_pCol = 0;
		m_pData = 0;
	}
	CSCMemStreamDCMPage(const CSCMemStreamDCMPage& source) {
		if (&source != this) {
			copyData(source);
		}
	}

	~CSCMemStreamDCMPage(){cleanUp();}
	CSCMemStreamDCMPage& operator=(const CSCMemStreamDCMPage& source){
		if (&source != this) {
			copyData(source);
			}
		return *this;
	}

	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::MemStreamDCMPage;
	}

public:

	void setStatus(CSC::DMD::CSCCommandStatus status) {m_status = status;}
    CSC::DMD::CSCCommandStatus getStatus() const { return m_status;}

    void setErrMsg(const std::string &msg) { m_errmsg = msg; }
    std::string getErrMsg() const { return m_errmsg; }

	// --------------------------------------------------------------------------------------------

	unsigned int gePageIndex() {return m_pageIndex;}
	void sePageIndex(unsigned int pageIndex) {m_pageIndex = pageIndex;}

	unsigned int getStartOfCaptured() {return m_startOfCaptured;}
	void setStartOfCaptured(unsigned int startOfCaptured) {m_startOfCaptured = startOfCaptured;}

	unsigned int getPageSize() {return m_pageSize;}
	void setPageSize(unsigned int pageSize) {m_pageSize = pageSize;}

	// --------------------------------------------------------------------------------------------

	unsigned int getWordWidthInBytes() {return m_wordWidthInBytes;}
	void setWordWidthInBytes(unsigned int wordWidthInBytes) {m_wordWidthInBytes = wordWidthInBytes;}

	unsigned int getWordWidthInBits() {return m_wordWidthInBits;}
	void setWordWidthInBits(unsigned int wordWidthInBits) {m_wordWidthInBits = wordWidthInBits;}

	// --------------------------------------------------------------------------------------------

	unsigned short*	getRow() {return m_pRow;}
	unsigned short*	getCol() {return m_pCol;}
	unsigned long long*	getData() {return m_pData;}
	// --------------------------------------------------------------------------------------------
	void cleanUp();

public:

	enum {DEFAULT_PAGE_SIZE = 65536};

protected:
	
	void copyData(const CSCMemStreamDCMPage& source);
	virtual void serialize();
	virtual void unserialize();

private:

	friend CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
	  const CSCMemStreamDCMPage& object);
	friend CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
	  CSCMemStreamDCMPage& object);

	std::string					m_errmsg;
	CSC::DMD::CSCCommandStatus	m_status;

	unsigned int		m_pageIndex;			// page index for tool
	unsigned int		m_startOfCaptured;		// start fail count 
	unsigned int		m_pageSize;				// 64K or become less if less fail or in deserialize mode

	unsigned int		m_wordWidthInBytes;
	unsigned int		m_wordWidthInBits;

	unsigned short*			m_pRow;
	unsigned short*			m_pCol;
	unsigned long long*		m_pData;

};

extern CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamDCMPage& object);
extern CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamDCMPage& object);


#define  _CSC_MEM_STREAM_DCMPAGE_H_
#endif //_CSC_MEM_STREAM_DCMPAGE_H_



