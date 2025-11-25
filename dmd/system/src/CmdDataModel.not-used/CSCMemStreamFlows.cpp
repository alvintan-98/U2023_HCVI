#include "CSCMemStreamFlows.h"

void CSCMemStreamFlows::serialize()
{
	m_stream << m_flows;
	m_stream << m_userMainFlow;
	m_stream << m_deletedFlows;
}

void CSCMemStreamFlows::unserialize()
{
	m_stream >> m_flows;
	m_stream >> m_userMainFlow;
	m_stream >> m_deletedFlows;
}
