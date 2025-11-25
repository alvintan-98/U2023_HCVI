#include "CSCMemStreamBools.h"

void CSCMemStreamBools::serialize()
{
	m_stream << m_data;
}

void CSCMemStreamBools::unserialize()
{
	m_stream >> m_data;
}
