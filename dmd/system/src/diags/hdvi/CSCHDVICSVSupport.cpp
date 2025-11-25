
#include "CSCHDVICSVSupport.h"
#include <vector>

CSVDataSet::CSVDataSet(signed int nMaxPartCount)
{
	m_nMaxPartCount = nMaxPartCount;
	m_pPartInfo = new std::map<signed int, CSV_PARTINFO*>;
	m_pTestInfo = new std::map<signed int, CSV_TESTINFO*>;
	m_pMir = new CSV_MIR;
}

CSVDataSet::~CSVDataSet()
{
	std::map<signed int, CSV_PARTINFO*>::iterator iterPI;
	for(iterPI = m_pPartInfo->begin();
		iterPI != m_pPartInfo->end();
		++iterPI)
	{
		delete (iterPI->second);
	}
	delete m_pPartInfo;

	std::map<signed int, CSV_TESTINFO*>::iterator iterTI;
	for(iterTI = m_pTestInfo->begin();
		iterTI != m_pTestInfo->end();
		++iterTI)
	{
		delete (iterTI->second);
	}
	delete m_pTestInfo;

	delete m_pMir;
}


