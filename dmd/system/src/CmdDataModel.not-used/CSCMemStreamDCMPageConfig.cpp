#include "CSCMemStreamDCMPageConfig.h"

void CSCMemStreamDCMPageConfig::serialize()
{
	m_stream << m_commandType;
	m_stream << m_site;

	if (m_dcmConfig) {
		std::string classSeperator = "##";
		m_stream << classSeperator;
		int classType = (int)m_dcmConfig->getObjType();
		m_stream << classType;
		m_stream << *m_dcmConfig;
	}

	if (m_dcmMap) {
		std::string classSeperator = "##";
		m_stream << classSeperator;
		int classType = (int)m_dcmMap->getObjType();
		m_stream << classType;
		m_stream << *m_dcmMap;
	}

}

void CSCMemStreamDCMPageConfig::unserialize()
{
	m_stream >> m_commandType;
	m_stream >> m_site;

	std::string classSeperator;
	m_stream >> classSeperator;
	while (classSeperator=="##") {
		int classType;
		m_stream >> classType;
		if (classType==cscCmdData::MemStreamDCMConfig) {
			if (m_dcmConfig==0) {
				m_dcmConfig = new CSCMemStreamDCMConfig();
			}
			m_stream >> *m_dcmConfig;
		}
		else if (classType==cscCmdData::MemStreamDCMPageMap) {
			if (m_dcmMap==0) {
				m_dcmMap = new CSCMemStreamDCMPageMap();
			}
			m_stream >> *m_dcmMap;
		}
		
		classSeperator.clear();
		m_stream >> classSeperator;
	}
}

void CSCMemStreamDCMPageConfig::copyData(const CSCMemStreamDCMPageConfig& source)
{
	m_commandType = source.m_commandType;
	m_site = source.m_site;
	
	if (source.m_dcmConfig!=0) {
		m_dcmConfig = new CSCMemStreamDCMConfig(*(source.m_dcmConfig));
	}
	else {
		m_dcmConfig= 0;
	}

	if (source.m_dcmMap!=0) {
		m_dcmMap = new CSCMemStreamDCMPageMap(*(source.m_dcmMap));
	}
	else {
		m_dcmMap= 0;
	}
}

void CSCMemStreamDCMPageConfig::cleanUp() 
{
	m_commandType = 0;
	m_site = 0;

	delete m_dcmConfig;
	m_dcmConfig = 0;

	delete m_dcmMap;
	m_dcmMap = 0;
}

