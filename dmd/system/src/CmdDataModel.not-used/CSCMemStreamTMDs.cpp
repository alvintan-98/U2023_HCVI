#include "CSCMemStreamTMDs.h"

void CSCMemStreamTMDs::serialize()
{
	m_stream << m_tmds;
}

void CSCMemStreamTMDs::unserialize()
{
	m_stream >> m_tmds;
}
