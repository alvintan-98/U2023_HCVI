#include "CSCMemStreamFlowNode.h"

void CSCMemStreamFlowNode::serialize()
{
	m_stream << *this;
}

void CSCMemStreamFlowNode::unserialize()
{
	m_stream >> *this;
}

CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamFlowNode& node)
{
	stream << node.m_name;
	stream << node.m_newName;
	stream << node.m_testName;
	stream << node.m_testNumber;
	stream << node.m_testObject;
	stream << node.m_testFlow;
	stream << node.m_testFunction;
	stream << node.m_forcePort;
	stream << node.m_bypassPort;
	stream << node.m_maxLoops;
	stream << node.m_loopExit;
	stream << node.m_lineNo;
	stream << node.m_id;
	stream << node.m_conditions;
	stream << node.m_exitPorts;

	return stream;
}

CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamFlowNode& node)
{
	stream >> node.m_name;
	stream >> node.m_newName;
	stream >> node.m_testName;
	stream >> node.m_testNumber;
	stream >> node.m_testObject;
	stream >> node.m_testFlow;
	stream >> node.m_testFunction;
	stream >> node.m_forcePort;
	stream >> node.m_bypassPort;
	stream >> node.m_maxLoops;
	stream >> node.m_loopExit;
	stream >> node.m_lineNo;
	stream >> node.m_id;
	stream >> node.m_conditions;
	stream >> node.m_exitPorts;

	return stream;
}

CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamFlowNode::Condition& condition)
{
	stream << condition.m_commands;
	stream << condition.m_paramTable;
	stream << condition.m_exitPort;

	return stream;
}

CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamFlowNode::Condition& condition)
{
	stream >> condition.m_commands;
	stream >> condition.m_paramTable;
	stream >> condition.m_exitPort;

	return stream;
}

                                                                                
CSCMemStream::Stream& operator<<(CSCMemStream::Stream& stream,
  const CSCMemStreamFlowNode::ExitPort& port)
{
	stream << port.m_name;
	stream << port.m_nextNode;
	stream << port.m_stop;
	stream << port.m_returnPort;
	stream << port.m_bin;
	stream << port.m_index;

	return stream;
}

CSCMemStream::Stream& operator>>(CSCMemStream::Stream& stream,
  CSCMemStreamFlowNode::ExitPort& port)
{
	stream >> port.m_name;
	stream >> port.m_nextNode;
	stream >> port.m_stop;
	stream >> port.m_returnPort;
	stream >> port.m_bin;
	stream >> port.m_index;

	return stream;
}
