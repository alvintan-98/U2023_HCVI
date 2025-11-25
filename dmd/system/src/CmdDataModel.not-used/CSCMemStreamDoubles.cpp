#include "CSCMemStreamDoubles.h"

void CSCMemStreamDoubles::serialize()
{
	m_stream << m_data;
}

void CSCMemStreamDoubles::unserialize()
{
	m_stream >> m_data;
}
