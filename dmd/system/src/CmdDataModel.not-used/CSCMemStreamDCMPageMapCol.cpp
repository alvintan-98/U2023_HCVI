#include "CSCMemStreamDCMPageMapCol.h"

void CSCMemStreamDCMPageMapCol::serialize()
{
	m_stream << m_errmsg;
	m_stream << m_status;
	m_stream << m_dcmPageMapCol;
}

void CSCMemStreamDCMPageMapCol::unserialize()
{
	m_stream >> m_errmsg;
	m_stream >> m_status;
	m_stream >> m_dcmPageMapCol;
}


void CSCMemStreamDCMPageMapCol::cleanUp()
{
	m_errmsg.clear();
	m_status = CSC::DMD::EVENT_OK;

	std::map<unsigned int, CSCMemStreamDCMPageMap*>::const_iterator pos;
	for (pos = m_dcmPageMapCol.begin();pos != m_dcmPageMapCol.end(); ++pos) {
		delete (*pos).second;
	}
	m_dcmPageMapCol.clear();
}



