#ifndef _CSC_MEM_STREAM_DCMPAGEMAP_H_

#include <vector>
#include "CSCMemStream.h"
#include "CSCMemStreamDCMPage.h"

class CSCMemStreamDCMPageMap : public CSCMemStream
{
public:
	
	CSCMemStreamDCMPageMap(){
		m_pageIndex = 0;
		m_pageSize = 0;
		m_startOfCaptured = 0;
		m_numOfCaptured = 0;
		m_startOfWindowRow = 0;
		m_endOfWindowRow = 0;
		m_dcmPage = 0;
	}
	CSCMemStreamDCMPageMap(const CSCMemStreamDCMPageMap& source){
		if (&source != this) {
			copyData(source);
		}
	}
	~CSCMemStreamDCMPageMap(){
		cleanUp();
	}
	CSCMemStreamDCMPageMap& operator=(const CSCMemStreamDCMPageMap& source){
		if (&source != this) {
			copyData(source);
		}
		return *this;
	}

	virtual cscCmdData::eXMLObjectType getObjType() const {
		return cscCmdData::MemStreamDCMPageMap;
	}

public:

	unsigned int getPageIndex() {return m_pageIndex;}
	void setPageIndex(unsigned int pageIndex) {m_pageIndex = pageIndex;}

	unsigned int getPageSize() {return m_pageSize;}
	void setPageSize(unsigned int pageSize) {m_pageSize = pageSize;}

	unsigned int getStartOfCaptured() {return m_startOfCaptured;}
	void setStartOfCaptured(unsigned int startOfCaptured) {m_startOfCaptured = startOfCaptured;}

	unsigned int getNumOfCaptured() {return m_numOfCaptured;}
	void setNumOfCaptured(unsigned int numOfCaptured) {m_numOfCaptured = numOfCaptured;}

	unsigned int getStartOfWindowRow() {return m_startOfWindowRow;}
	void setStartOfWindowRow(unsigned int startOfWindowRow) {m_startOfWindowRow = startOfWindowRow;}

	unsigned int getEndOfWindowRow() {return m_endOfWindowRow;}
	void setEndOfWindowRow(unsigned int endOfWindowRow) {m_endOfWindowRow = endOfWindowRow;}

	//------------------------------------------------------------------------------------------
	CSCMemStreamDCMPage* getDCMPage() {return m_dcmPage;}
	void setDCMPage(CSCMemStreamDCMPage* page) {m_dcmPage = page;}

	//------------------------------------------------------------------------------------------
	void cleanUp();


protected:
	
	void copyData(const CSCMemStreamDCMPageMap& source);
	virtual void serialize();
	virtual void unserialize();

private:

	friend CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
	  const CSCMemStreamDCMPageMap& object);
	friend CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
	  CSCMemStreamDCMPageMap& object);

	unsigned int			m_pageIndex;			// page index for tool
	unsigned int			m_pageSize;				// == or less than m_numOfCaptured if in deserialize mode

	unsigned int			m_startOfCaptured;		// start captured count 
	unsigned int			m_numOfCaptured;		// num to capture 64k or less if less fails
													
	unsigned int			m_startOfWindowRow;		// for tool grid row
	unsigned int			m_endOfWindowRow;		// for tool grid row

	CSCMemStreamDCMPage*	m_dcmPage;				// link to dcm page
	
};

extern CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamDCMPageMap& object);
extern CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamDCMPageMap& object);

#define  _CSC_MEM_STREAM_DCMPAGEMAP_H_
#endif //_CSC_MEM_STREAM_DCMPAGEMAP_H_



