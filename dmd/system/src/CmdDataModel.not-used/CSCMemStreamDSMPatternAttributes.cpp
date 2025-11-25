#include "CSCMemStreamDSMPatternAttributes.h"

void CSCMemStreamDSMPatternAttributes::serialize()
{
	m_stream << *this;
}

void CSCMemStreamDSMPatternAttributes::unserialize()
{
	m_stream >> *this;
}

CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamDSMPatternAttributes& object)
{
	stream << object.m_patternName;
	stream << object.m_bitsPerWord;
	stream << object.m_size;
	stream << object.m_rowCount;
	stream << object.m_columnCount;
	stream << object.m_isFastColumn;
	stream << object.m_isMSB;

	return stream;
}

CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamDSMPatternAttributes& object)
{
	stream >> object.m_patternName;
	stream >> object.m_bitsPerWord;
	stream >> object.m_size;
	stream >> object.m_rowCount;
	stream >> object.m_columnCount;
	stream >> object.m_isFastColumn;
	stream >> object.m_isMSB;

	return stream;
}

void CSCMemStreamDSMPatternAttributes::copyData(const CSCMemStreamDSMPatternAttributes& source)
{
	m_patternName = source.m_patternName;
	m_bitsPerWord = source.m_bitsPerWord;
	m_size = source.m_size;
	m_rowCount = source.m_rowCount;
	m_columnCount = source.m_columnCount;
	m_isFastColumn = source.m_isFastColumn;
	m_isMSB = source.m_isMSB;

}




