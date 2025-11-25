#include "mtplib/mtp_boolean.h"
#include <string.h>
#include <sstream>
#include "UtlnicSettingsImpl.h"


#define MAX_HEADS 2
#define MAX_PNAME   1025

extern char user_name[MAX_HEADS+1][MAX_PNAME];
extern char start_time[MAX_HEADS+1][MAX_PNAME];
extern char display[MAX_HEADS+1][MAX_PNAME];
extern pid_t envif_pid[MAX_HEADS+1];
extern BOOL is_pgm_running[MAX_HEADS+1];
extern BOOL is_gem_running[MAX_HEADS+1];

std::string UtlnicSettingsImpl::overflowText(const char *functionName, int len, int bufLen)
{
	std::stringstream str;
	str << functionName << ": String (" << len << " chars) would overflow buffer (" << bufLen << " chars)" << std::endl;
	return str.str();
}


void  UtlnicSettingsImpl::set_user_name(const std::string &userName)
{
	if (userName.size()> MAX_PNAME)
	{
		std::string str = overflowText(__PRETTY_FUNCTION__,userName.size(),MAX_PNAME);
		throw std::runtime_error(str);
	}
	strcpy(user_name[1],userName.c_str());
}


void UtlnicSettingsImpl::set_start_time(const std::string &startTime)
{
	if (startTime.size()> MAX_PNAME)
	{
		std::string str = overflowText(__PRETTY_FUNCTION__,startTime.size(),MAX_PNAME);
		throw std::runtime_error(str);
	}
	strcpy(start_time[1],startTime.c_str());
}

void UtlnicSettingsImpl::set_display(const std::string &displayStr)
{
	if (displayStr.size()> MAX_PNAME)
	{
		std::string str = overflowText(__PRETTY_FUNCTION__,displayStr.size(),MAX_PNAME);
		throw std::runtime_error(str);
	}
	strcpy(display[1],displayStr.c_str());
}

void UtlnicSettingsImpl::set_program_running(bool pgm_running)
{
	is_pgm_running[1] = pgm_running;
}

void UtlnicSettingsImpl::set_envif_pid(int32_t envifPid)
{
	envif_pid[1] = (pid_t)envifPid;
}


//////////////////////////////////////////////////////
/***
 Special functions for testing EVXA notification calls in UIPC

*/

void UtlnicSettingsImpl::testerMessage(LTXC::Uxi::TesterMessageType messageType, const std::string &textMessage)
{
	pStatePublisherImpl->testerMessage(messageType, textMessage);
}


void UtlnicSettingsImpl::datalogChange(LTXC::Uxi::DatalogState state, const std::string &datalogType, const std::string &identifier, const std::string &interim)
{
	pStatePublisherImpl->datalogChange(state, datalogType, identifier, interim);
}


void UtlnicSettingsImpl::alarmChange(LTXC::Uxi::AlarmState alarmState, LTXC::Uxi::AlarmType alarmType, int32_t timeOccurred, const std::string &description)
{
	pStatePublisherImpl->alarmChange(alarmState, alarmType, timeOccurred, description);
}

void UtlnicSettingsImpl::generateNotification_waferChange(int32_t waferState, const std::string &waferId)
{
	LTXC::Uxi::WaferState ws = (LTXC::Uxi::WAFER_START == waferState) ? LTXC::Uxi::WAFER_START : LTXC::Uxi::WAFER_END;
	pStatePublisherImpl->waferChange(ws, waferId);
}

void UtlnicSettingsImpl::notifyGemRunning()
{
    is_gem_running[1] = YES;
    pStatePublisherImpl->gemRunning();
}

void UtlnicSettingsImpl::notifyGemStateChange(bool linkState, bool controlState, bool spoolState, const std::string &textMessage)
{
    pStatePublisherImpl->gemStateChange(linkState, controlState, spoolState, textMessage);
}

void UtlnicSettingsImpl::notifyGemTerminalMessage(const std::string &pcMessage)
{
    pStatePublisherImpl->gemTerminalMessage(pcMessage);
}

