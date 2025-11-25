#include "CSCMemStreamDCMConfig.h"

void CSCMemStreamDCMConfig::serialize()
{
	m_stream << *this;
}

void CSCMemStreamDCMConfig::unserialize()
{
	m_stream >> *this;
}

CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamDCMConfig& object)
{
	stream << object.m_configName;
	stream << object.m_deserialize;
	stream << object.m_hideRowColBits;
	stream << object.m_msbToLsb;
	stream << object.m_rowsCount;
	stream << object.m_columnsCount;
	stream << object.m_rowColBits;

	stream << object.m_rows;
	stream << object.m_columns;
	stream << object.m_fastRow;
	stream << object.m_dataSegments;
	stream << object.m_captureWidth;

	stream << object.m_rowWidth;
	stream << object.m_columnWidth;
	stream << object.m_internalDataWidth;

	return stream;
}

CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamDCMConfig& object)
{
	stream >> object.m_configName;
	stream >> object.m_deserialize;
	stream >> object.m_hideRowColBits;
	stream >> object.m_msbToLsb;
	stream >> object.m_rowsCount;
	stream >> object.m_columnsCount;
	stream >> object.m_rowColBits;

	stream >> object.m_rows;
	stream >> object.m_columns;
	stream >> object.m_fastRow;
	stream >> object.m_dataSegments;
	stream >> object.m_captureWidth;

	stream >> object.m_rowWidth;
	stream >> object.m_columnWidth;
	stream >> object.m_internalDataWidth;

	return stream;
}

void CSCMemStreamDCMConfig::copyData(const CSCMemStreamDCMConfig& source)
{
	m_configName = source.m_configName;
	m_deserialize = source.m_deserialize;
	m_hideRowColBits = source.m_hideRowColBits;
	m_msbToLsb = source.m_msbToLsb;
	m_rowsCount = source.m_rowsCount;
	m_columnsCount = source.m_columnsCount;
	m_rowColBits = source.m_rowColBits;

	m_rows = source.m_rows;
	m_columns = source.m_columns;
	m_fastRow = source.m_fastRow;
	m_dataSegments = source.m_dataSegments;
	m_captureWidth = source.m_captureWidth;

	m_rowWidth = source.m_rowWidth;
	m_columnWidth = source.m_columnWidth;
	m_internalDataWidth = source.m_internalDataWidth;
}

void CSCMemStreamDCMConfig::cleanUp()
{
	m_deserialize = false;
	m_hideRowColBits = false;
	m_msbToLsb = true;
	m_rowsCount = 0;
	m_columnsCount = 0;
	m_rowColBits.clear();

	m_rows.clear();
	m_columns.clear();
	m_fastRow = true;
	m_dataSegments.clear();
	m_captureWidth = 0;

	m_rowWidth = 0;
	m_columnWidth = 0;
	m_internalDataWidth = 0;
}




