#include "CSCMemStreamULongs.h"

void CSCMemStreamULongs::serialize()
{
	m_stream << m_data;
}

void CSCMemStreamULongs::unserialize()
{
	m_stream >> m_data;
}
