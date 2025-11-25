#include "CSCMemStreamStrings.h"

void CSCMemStreamStrings::serialize()
{
	m_stream << m_data;
}

void CSCMemStreamStrings::unserialize()
{
	m_stream >> m_data;
}
