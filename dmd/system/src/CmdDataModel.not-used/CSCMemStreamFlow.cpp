#include "CSCMemStreamFlow.h"

void CSCMemStreamFlow::serialize()
{
	m_stream << *this;
}

void CSCMemStreamFlow::unserialize()
{
	m_stream >> *this;
}

CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamFlow& flow)
{
	stream << flow.m_name;
	stream << flow.m_newName;
	stream << flow.m_sourceFile;
	stream << flow.m_lineNumber;
	stream << flow.m_title;
	stream << flow.m_firstNode;
	stream << flow.m_nextId;
	stream << flow.m_parameters;
	stream << flow.m_nodes;
	stream << flow.m_deletedNodes;

	return stream;
}

CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamFlow& flow)
{
	stream >> flow.m_name;
	stream >> flow.m_newName;
	stream >> flow.m_sourceFile;
	stream >> flow.m_lineNumber;
	stream >> flow.m_title;
	stream >> flow.m_firstNode;
	stream >> flow.m_nextId;
	stream >> flow.m_parameters;
	stream >> flow.m_nodes;
	stream >> flow.m_deletedNodes;

	return stream;
}

CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamFlow::Parameter& param)
{
	stream << param.m_type;
	stream << param.m_name;

	return stream;
}

extern CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamFlow::Parameter& param)
{
	stream >> param.m_type;
	stream >> param.m_name;

	return stream;
}
