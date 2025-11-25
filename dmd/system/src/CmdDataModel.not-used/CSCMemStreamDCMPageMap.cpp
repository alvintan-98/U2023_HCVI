#include "CSCMemStreamDCMPageMap.h"

void CSCMemStreamDCMPageMap::serialize()
{
	m_stream << *this;
}

void CSCMemStreamDCMPageMap::unserialize()
{
	m_stream >> *this;
}

CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamDCMPageMap& object)
{
	stream << object.m_pageIndex;
	stream << object.m_pageSize;
	stream << object.m_startOfCaptured;
	stream << object.m_numOfCaptured;
	stream << object.m_startOfWindowRow;
	stream << object.m_endOfWindowRow;
	
	if (object.m_dcmPage) {
		std::string classSeperator = "#Y";
		stream << classSeperator;
		stream << *(object.m_dcmPage);
	}
	else {
		std::string classSeperator = "#N";
		stream << classSeperator;
	}
	
	return stream;
}

CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamDCMPageMap& object)
{
	stream >> object.m_pageIndex;
	stream >> object.m_pageSize;
	stream >> object.m_startOfCaptured;
	stream >> object.m_numOfCaptured;
	stream >> object.m_startOfWindowRow;
	stream >> object.m_endOfWindowRow;

	std::string classSeperator;
	stream >> classSeperator;
	if (classSeperator=="#Y") {
		if (object.m_dcmPage==0) {
			CSCMemStreamDCMPage* tmpPage = new CSCMemStreamDCMPage();
			stream >> *tmpPage;
			object.m_dcmPage = tmpPage;
		}
		else {
			stream >> *(object.m_dcmPage);
		}
	}

	return stream;
}

void CSCMemStreamDCMPageMap::copyData(const CSCMemStreamDCMPageMap& source)
{
	m_pageIndex = source.m_pageIndex;
	m_pageSize = source.m_pageSize;
	m_startOfCaptured = source.m_startOfCaptured;
	m_numOfCaptured = source.m_numOfCaptured;	
	m_startOfWindowRow = source.m_startOfWindowRow;
	m_endOfWindowRow = source.m_endOfWindowRow;
	
	if (source.m_dcmPage!=0) {
		m_dcmPage = new CSCMemStreamDCMPage(*(source.m_dcmPage));
	}
	else {
		m_dcmPage = 0;
	}
}

void CSCMemStreamDCMPageMap::cleanUp()
{
	m_pageIndex = 0;
	m_pageSize = 0;
	m_startOfCaptured = 0;
	m_numOfCaptured = 0;
	m_startOfWindowRow = 0;
	m_endOfWindowRow = 0;

	if (m_dcmPage!=0) {
		delete m_dcmPage;
		m_dcmPage = 0;
	}
}

