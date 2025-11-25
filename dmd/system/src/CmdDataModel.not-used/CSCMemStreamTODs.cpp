#include "CSCMemStreamTODs.h"

void CSCMemStreamTODs::serialize()
{
	m_stream << m_tods;
	m_stream << m_deletedTODs;
}

void CSCMemStreamTODs::unserialize()
{
	m_stream >> m_tods;
	m_stream >> m_deletedTODs;
}
