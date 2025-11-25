#include "CSCMemStreamDCMPage.h"

void CSCMemStreamDCMPage::serialize()
{
	m_stream << *this;
}

void CSCMemStreamDCMPage::unserialize()
{
	m_stream >> *this;
}

CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamDCMPage& object)
{
	stream << object.m_errmsg;
	stream << object.m_status;

	stream << object.m_pageIndex;
	stream << object.m_startOfCaptured;
	stream << object.m_pageSize;
	
	stream << object.m_wordWidthInBytes;
	stream << object.m_wordWidthInBits;

	if (object.m_pageSize>0) {
		unsigned int num = object.m_pageSize;
		for (unsigned int i=0; i<num;i++) {
			stream << object.m_pRow[i];
		}
		for (unsigned int i=0; i<num;i++) {
			stream << object.m_pCol[i];
		}
		for (unsigned int i=0; i<num;i++) {
			stream << object.m_pData[i];
		}
	}

	return stream;
}

CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamDCMPage& object)
{
	object.cleanUp();

	stream >> object.m_errmsg;
	stream >> object.m_status;

	stream >> object.m_pageIndex;
	stream >> object.m_startOfCaptured;
	stream >> object.m_pageSize;
	
	stream >> object.m_wordWidthInBytes;
	stream >> object.m_wordWidthInBits;

	if (object.m_pageSize>0) {
		unsigned int num=object.m_pageSize;
		object.m_pRow = new unsigned short[num];
		for (unsigned int i=0; i<num;i++) {
			stream >> object.m_pRow[i];
		}
		object.m_pCol = new unsigned short[num];
		for (unsigned int i=0; i<num;i++) {
			stream >> object.m_pCol[i];
		}	
		object.m_pData = new unsigned long long[num];
		for (unsigned int i=0; i<num;i++) {
			stream >> object.m_pData[i];
		}	
	}
		
	return stream;
}

void CSCMemStreamDCMPage::copyData(const CSCMemStreamDCMPage& source)
{
	m_errmsg = source.m_pageIndex;
	m_status = source.m_status;

	m_pageIndex = source.m_pageIndex;
	m_startOfCaptured = source.m_startOfCaptured;
	m_pageSize = source.m_pageSize;

	m_wordWidthInBytes = source.m_wordWidthInBytes;
	m_wordWidthInBits = source.m_wordWidthInBits;
	
	if (source.m_pRow!=0 && source.m_pageSize!=0) {
		unsigned int num = source.m_pageSize;
		m_pRow = new unsigned short[num];
		for (unsigned int i=0; i<num;i++) {
			m_pRow[i] = source.m_pRow[i];
		}
		m_pCol = new unsigned short[num];
		for (unsigned int i=0; i<num;i++) {
			m_pCol[i] = source.m_pCol[i];
		}
		m_pData = new unsigned long long [num];
		for (unsigned int i=0; i<num;i++) {
			m_pData[i] = source.m_pData[i];
		}

	}
	else {
		m_pRow = 0;
		m_pCol = 0;
		m_pData = 0;
	}

}

void CSCMemStreamDCMPage::cleanUp()
{
	m_errmsg.clear();
	m_status = CSC::DMD::EVENT_OK;

	m_pageIndex = 0;
	m_startOfCaptured = 0;
	m_pageSize = DEFAULT_PAGE_SIZE;
	
	m_wordWidthInBytes = 8;
	m_wordWidthInBits = 32;
	
	if (m_pRow!=0) {
		delete [] m_pRow;
		m_pRow = 0;
	}
	if (m_pCol!=0) {
		delete [] m_pCol;
		m_pCol = 0;
	}
	if (m_pData!=0) {
		delete [] m_pData;
		m_pData = 0;
	}
}



