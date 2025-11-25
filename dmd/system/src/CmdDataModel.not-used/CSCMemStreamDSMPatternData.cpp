#include "CSCMemStreamDSMPatternData.h"

void CSCMemStreamDSMPatternData::serialize()
{
	m_stream << *this;
}

void CSCMemStreamDSMPatternData::unserialize()
{
	m_stream >> *this;
}

CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamDSMPatternData& object)
{
	stream << object.m_configName;
	stream << object.m_signalName;
	stream << object.m_patternName;
	stream << object.m_siteNumber;
	stream << object.m_mode;
	stream << object.m_wordSizeByte;
	stream << object.m_patternSize;
	stream << object.m_rowCount;
	stream << object.m_colCount;
	stream << object.m_patternData;

	return stream;
}

CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamDSMPatternData& object)
{
	stream >> object.m_configName;
	stream >> object.m_signalName;
	stream >> object.m_patternName;
	stream >> object.m_siteNumber;
	stream >> object.m_mode;
	stream >> object.m_wordSizeByte;
	stream >> object.m_patternSize;
	stream >> object.m_rowCount;
	stream >> object.m_colCount;
	stream >> object.m_patternData;

	return stream;
}

void CSCMemStreamDSMPatternData::copyData(const CSCMemStreamDSMPatternData& source)
{
	m_configName = source.m_configName;
	m_signalName = source.m_signalName;
	m_patternName = source.m_patternName;
	m_siteNumber = source.m_siteNumber;
	m_mode = source.m_mode;
	m_wordSizeByte = source.m_wordSizeByte;
	m_patternSize = source.m_patternSize;
	m_rowCount = source.m_rowCount;
	m_colCount = source.m_colCount;
	m_patternData = source.m_patternData;

}




