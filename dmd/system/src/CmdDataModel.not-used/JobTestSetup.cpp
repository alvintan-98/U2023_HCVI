#include <sstream>
#include "JobTestSetup.h"
#include "CSCCmdXMLUtils.h"
#include "CSCTstExecException.h"
#include "CFatalException.h"
#include "CWarningException.h"

using namespace cscCmdData;


CSCJobTestSetup::CSCJobTestSetup(const std::string& jobName)
  : m_jobName(jobName),
	m_pauseMode(0),
    m_datalogCount(0),
	m_datalogSource(CSC::DMD::HRAM),
    m_datalogQueue(true),
    m_datalogCaptureTests(true),
    m_datalogExpandMode(false),
    m_realTimeDatalogMode(0),
    m_stdfDatalogMode(0),
    m_overrideMode(0),
	m_profileMode(0),
	m_profileQueue(true),
	m_saveStilSettings(0)
{
}


CSCJobTestSetup& CSCJobTestSetup::operator=(const
  CSCJobTestSetup &source)
{
	if (&source != this) {
		copyData(source);
	}
	return *this;
}


void CSCJobTestSetup::copyData(const CSCJobTestSetup &source)
{
	m_jobName = source.m_jobName;
	m_pauseMode = source.m_pauseMode;
	m_pauseTestName = source.m_pauseTestName;
	m_pauseTestNumber = source.m_pauseTestNumber;
	m_pauseTestObjects = source.m_pauseTestObjects;
	m_pauseFlowNodes = source.m_pauseFlowNodes;
	m_pauseAPI = source.m_pauseAPI;
	m_datalogCount = source.m_datalogCount;
	m_datalogSource = source.m_datalogSource;
	m_datalogQueue = source.m_datalogQueue;
	m_datalogCaptureTests = source.m_datalogCaptureTests;
	m_datalogExpandMode = source.m_datalogExpandMode;
	m_realTimeDatalogMode = source.m_realTimeDatalogMode;
	m_realTimeDatalogTestName = source.m_realTimeDatalogTestName;
	m_realTimeDatalogTestNumber = source.m_realTimeDatalogTestNumber;
	m_stdfDatalogMode = source.m_stdfDatalogMode;
	m_stdfDatalogTestName = source.m_stdfDatalogTestName;
	m_stdfDatalogTestNumber = source.m_stdfDatalogTestNumber;
	m_overrideMode = source.m_overrideMode;
	m_overrideTestName = source.m_overrideTestName;
	m_overrideTestNumber = source.m_overrideTestNumber;
	m_profileMode = source.m_profileMode;
	m_profileQueue = source.m_profileQueue;
	m_disabledSite = source.m_disabledSite;
	
	m_saveStilSettings = source.m_saveStilSettings;
}

