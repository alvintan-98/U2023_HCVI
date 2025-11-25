#include <sstream>
#include "JobVisualizeSetting.h"
#include "CSCCmdXMLUtils.h"
#include "CSCTstExecException.h"
#include "CFatalException.h"
#include "CWarningException.h"

using namespace cscCmdData;


CSCJobVisualizeSetting::CSCJobVisualizeSetting(const std::string& jobName)
{
	m_jobName = jobName;
	m_pinstateSignalName.clear();
	m_pinstateParamName.clear();
	m_pinpmuSignalName.clear();
	m_pinpmuParamName.clear();
	m_timingParamName.clear();
	m_dpsSignalName.clear();
	m_dpsParamName.clear();
	m_visSignalName.clear();
	m_visParamName.clear();
	m_dibuSignalName.clear();
	m_dibuParamName.clear();
	m_hdviSignalName.clear();
	m_hdviParamName.clear();
	m_timingName.clear();
}


CSCJobVisualizeSetting& CSCJobVisualizeSetting::operator=(const
  CSCJobVisualizeSetting &source)
{
	if (&source != this) {
		copyData(source);
	}
	return *this;
}


void CSCJobVisualizeSetting::copyData(const CSCJobVisualizeSetting &source)
{
	m_jobName = source.m_jobName;
	m_pinstateSignalName = source.m_pinstateSignalName;
	m_pinstateParamName = source.m_pinstateParamName;
	m_pinpmuSignalName = source.m_pinpmuSignalName;
	m_pinpmuParamName = source.m_pinpmuParamName;
	m_timingName = source.m_timingName;
	m_timingParamName = source.m_timingParamName;
	m_dpsSignalName = source.m_dpsSignalName;
	m_dpsParamName = source.m_dpsParamName;
	m_visSignalName = source.m_visSignalName;
	m_visParamName = source.m_visParamName;
	m_dibuSignalName = source.m_dibuSignalName;
	m_dibuParamName = source.m_dibuParamName;
	m_hdviSignalName = source.m_hdviSignalName;
	m_hdviParamName = source.m_hdviParamName;
}

