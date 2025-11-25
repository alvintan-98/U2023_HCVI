#include "faModule.h"
#include "fademo_hooks.h"


CFademoHooks::CFademoHooks(CfaModuleInterface& cCtrl, std::string& errStr, FA_LONG&errCode,
                const std::string& name,
                const std::string& versionStr,
				FA_LONG versionNum) : CFaModule(cCtrl, errStr, errCode, name, versionStr, versionNum)
{
        m_str2flow["EVOF_ON_START"] = EVOF_ON_START;
        m_str2flow["EVOF_ON_RESTART"] = EVOF_ON_RESTART;
        m_str2flow["EVOF_ON_LOAD"] = EVOF_ON_LOAD;
        m_str2flow["EVOF_ON_UNLOAD"] = EVOF_ON_UNLOAD;
        m_str2flow["EVOF_ON_RESET"] = EVOF_ON_RESET;
        m_str2flow["EVOF_ON_RUNTIME_ERROR"] = EVOF_ON_RUNTIME_ERROR;
        m_str2flow["EVOF_ON_HALT"] = EVOF_ON_HALT;
        m_str2flow["EVOF_ON_FAULT"] = EVOF_ON_FAULT;
        m_str2flow["EVOF_ON_POWERDOWN"] = EVOF_ON_POWERDOWN;
        m_str2flow["EVOF_ON_BEGIN_LOT"] = EVOF_ON_BEGIN_LOT;
        m_str2flow["EVOF_ON_END_LOT"] = EVOF_ON_END_LOT;
        m_str2flow["EVOF_ON_DEBUG"] = EVOF_ON_DEBUG;
        m_str2flow["EVOF_ON_GPIB_SRQ"] = EVOF_ON_GPIB_SRQ;
        m_str2flow["EVOF_ON_INIT_FLOW"] = EVOF_ON_INIT_FLOW;
        m_str2flow["EVOF_ON_AFTER_BIN"] = EVOF_ON_AFTER_BIN;
        m_str2flow["EVOF_START_OF_WAFER"] = EVOF_START_OF_WAFER;
        m_str2flow["EVOF_END_OF_WAFER"] = EVOF_END_OF_WAFER;
        m_str2flow["EVOF_BIN_OVERFLOW"] = EVOF_BIN_OVERFLOW ;
        m_str2flow["EVOF_SUSPEND"] = EVOF_SUSPEND;
        m_str2flow["EVOF_RESUME"] = EVOF_RESUME;
        m_str2flow["EVOF_USR_CAL"] = EVOF_USR_CAL;
        m_str2flow["EVOF_USR_DEF_0"] = EVOF_USR_DEF_0;
        m_str2flow["EVOF_USR_DEF_1"] = EVOF_USR_DEF_1;
        m_str2flow["EVOF_USR_DEF_2"] = EVOF_USR_DEF_2;
        m_str2flow["EVOF_USR_DEF_3"] = EVOF_USR_DEF_3;
        m_str2flow["EVOF_USR_DEF_4"] = EVOF_USR_DEF_4;
        m_str2flow["EVOF_USR_DEF_5"] = EVOF_USR_DEF_5;
        m_str2flow["EVOF_USR_DEF_6"] = EVOF_USR_DEF_6;
        m_str2flow["EVOF_USR_DEF_7"] = EVOF_USR_DEF_7;
        m_str2flow["EVOF_USR_DEF_8"] = EVOF_USR_DEF_8;
        m_str2flow["EVOF_USR_DEF_9"] = EVOF_USR_DEF_9;

        cCtrl.invoke("enable event",  "group|state change|poll|on_command|user_errors|validate equipment name|exit events|alarms|log communications");
	std::cerr << "CFademoHooks constructor" << std::endl;
}

CFademoHooks::~CFademoHooks()
{
}

bool CFademoHooks::equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	ctrl().debugStream("UserHooks: equipmentStatusChange", true);
	return true;
}

bool CFademoHooks::lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	ctrl().debugStream("UserHooks: lotStart", true);
	return true;
}

bool CFademoHooks::subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	ctrl().debugStream("UserHooks: subLotStart", true);
	return true;
}

bool CFademoHooks::mapStart(std::string &mapID, FA_LONG &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	ctrl().debugStream("UserHooks: mapStart", true);
	return true;
}

bool CFademoHooks::mapEnd(const std::string &mapID, const FA_LONG mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	ctrl().debugStream("UserHooks: mapEnd", true);
	return true;
}

bool CFademoHooks::subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	ctrl().debugStream("UserHooks: subLotEnd", true);
	return true;
}

bool CFademoHooks::lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	ctrl().debugStream("UserHooks: lotEnd", true);
	return true;
}

bool CFademoHooks::deviceStart(FA_LONG site, FA_LONG &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	ctrl().debugStream("UserHooks: deviceStart", true);
	return true;
}

bool CFademoHooks::deviceEnd(FA_LONG deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	ctrl().debugStream("UserHooks: deviceEnd", true);
	return true;
}


bool CFademoHooks::modifySitesReady(const std::vector<FA_LONG> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut)
{
	ctrl().debugStream("UserHooks: modifySitesReady", true);
	return true;
}

bool CFademoHooks::syncGroupStart(const std::vector<FA_LONG> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
	ctrl().debugStream("UserHooks: syncGroupStart", true);
	return true;
}

bool CFademoHooks::syncGroupEnd(const std::vector<FA_LONG> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
	ctrl().debugStream("UserHooks: syncGroupEnd", true);
	return true;
}

bool CFademoHooks::onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmReference, const std::string& alarmStr, FA_LONG alarmID, std::string& alarmReply, const _TIMEVAL_ &alarmTime)
{
	ctrl().debugStream("UserHooks: onAlarm", true);
	return true;
}

bool CFademoHooks::clearAlarm(const std::string& alarmReference)
{
	ctrl().debugStream("UserHooks: clearAlarm", true);
	return true;
}

bool CFademoHooks::datalogUpdate(const FA_LONG site, const std::string &token, const std::string &value, bool newToken)
{
	ctrl().debugStream("UserHooks: datalogUpdate", true);
	return true;
}

bool CFademoHooks::onRobotCondition(const std::string& condition)
{
	ctrl().debugStream("UserHooks: onRobotCondition", true);
	return true;
}

bool CFademoHooks::stateChange(const std::string& stateStr, const std::string& stateInfo, bool stateChanged, FA_LONG stateMajorKey,FA_LONG stateMinorKey, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
	ctrl().debugStream("UserHooks: stateChange", true);
	return true;
}

bool CFademoHooks::onPoll(const std::string& pollReference, const std::string& pollStr, FA_LONG pollID, std::string& pollReply, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
	ctrl().debugStream("UserHooks: onPoll", true);
	return true;
}

bool CFademoHooks::onCommand(const std::string& command, const std::string& param1, FA_ULONG param2, bool param3, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
    ctrl().debugStream("UserHooks: onCommand: ") << command;
    ctrl().debugStream(" : ") << param1;
    ctrl().debugStream(" : ") << param2;
    ctrl().debugStream((param3 ? " : TRUE" : " : false"), true);

    // example of how to call an user flow
    std::map<std::string, evo_flow_entry_point>::iterator flowIter = m_str2flow.find(command);
    if(m_str2flow.end() == flowIter) return true;

    // If we called onCommand with a flow name, then execute it, using the bool setting to wait/not wait.
    ctrl().programCtrl().executeFlow(flowIter->second, (param3 ? EVXA::WAIT : EVXA::NO_WAIT));
    return true;
}


bool CFademoHooks::onUserError(FA_LONG errorKey, const std::string& errMsg, FA_LONG code, const std::string& codeStr, const std::vector<std::string>& options, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
	ctrl().debugStream("UserHooks: onUserError ") << errMsg << std::endl;
	for (size_t idx = 0; idx < options.size(); idx++) {
	    ctrl().debugStream("                ") << idx << ". " <<options[idx] << std::endl;
	}
	return true;
}

bool CFademoHooks::onUserErrorResponse(FA_LONG errorKey, const std::vector<FA_LONG>& vVals, const std::vector<std::string>& vStrs, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
	ctrl().debugStream("UserHooks: onUserErrorResponse ") << vVals[0] << std::endl;
	return true;
}


bool CFademoHooks::evxioMessage(bool responseNeeded, bool responseAquired, const std::string& evxio_msg)
{
	ctrl().debugStream("UserHooks: evxioMessage", true);
	return true;
}

bool CFademoHooks::onLogCommunications(FA_LONG cmdType, FA_LONG errorCode, std::vector<std::string>& logData, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
	ctrl().debugStream("UserHooks: onLogCommunications", true);
	return true;
}


