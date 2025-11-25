#include "fa_userhooks.h"
#include <string>


FA_UserHooks::FA_UserHooks(CfaModuleInterface& cCtrl, std::string& errStr, long& errCode,
                const std::string& name,
                const std::string& versionStr,
				long versionNum) : CFaModule(cCtrl, errStr, errCode, name, versionStr, versionNum)
{
	fprintf(stderr, "FA_UserHooks constructor\n");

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
	m_lotID.clear();
	m_waferID.clear();
	m_waferInfoSet = false;
}

FA_UserHooks::~FA_UserHooks()
{
}

bool FA_UserHooks::equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	ctrl().debugStream("UserHooks: equipmentStatusChange", true);
	return true;
}

bool FA_UserHooks::lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	ctrl().debugStream("UserHooks: lotStart", true);
	if (!m_waferInfoSet && !parseWaferAndLot()) return false;
        if (!m_waferInfoSet) return false;
	lotID = m_lotID;
	
	return true;
}

bool FA_UserHooks::subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	ctrl().debugStream("UserHooks: subLotStart", true);
	return true;
}

bool FA_UserHooks::mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	ctrl().debugStream("UserHooks: mapStart", true);
        if (!m_waferInfoSet && !parseWaferAndLot()) return false;
        if (!m_waferInfoSet) return false;
	mapID = m_waferID;
	mapNumber = atoi(m_waferID.c_str());
	
	return true;
}

bool FA_UserHooks::mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	ctrl().debugStream("UserHooks: mapEnd", true);
	m_waferInfoSet = false;
	return true;
}

bool FA_UserHooks::subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	ctrl().debugStream("UserHooks: subLotEnd", true);
	return true;
}

bool FA_UserHooks::lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	ctrl().debugStream("UserHooks: lotEnd", true);
	m_waferInfoSet = false;
	return true;
}

bool FA_UserHooks::deviceStart(long site, long &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	ctrl().debugStream("UserHooks: deviceStart", true);
	return true;
}

bool FA_UserHooks::deviceEnd(long deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	ctrl().debugStream("UserHooks: deviceEnd", true);
	return true;
}


bool FA_UserHooks::modifySitesReady(const std::vector<long> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut)
{
	ctrl().debugStream("UserHooks: modifySitesReady", true);
	return true;
}

bool FA_UserHooks::syncGroupStart(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
	ctrl().debugStream("UserHooks: syncGroupStart", true);
	return true;
}

bool FA_UserHooks::syncGroupEnd(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
	ctrl().debugStream("UserHooks: syncGroupEnd", true);
	return true;
}

bool FA_UserHooks::onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmReference, const std::string& alarmStr, long alarmID, std::string& alarmReply, const _TIMEVAL_ &alarmTime)
{
	ctrl().debugStream("UserHooks: onAlarm", true);
	return true;
}

bool FA_UserHooks::clearAlarm(const std::string& alarmReference)
{
	ctrl().debugStream("UserHooks: clearAlarm", true);
	return true;
}

bool FA_UserHooks::datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken)
{
	ctrl().debugStream("UserHooks: datalogUpdate", true);
	return true;
}

bool FA_UserHooks::onRobotCondition(const std::string& condition)
{
	ctrl().debugStream("UserHooks: onRobotCondition", true);
	return true;
}

bool FA_UserHooks::stateChange(const std::string& stateStr, const std::string& stateInfo, bool stateChanged, long stateMajorKey,long stateMinorKey, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
	ctrl().debugStream("UserHooks: stateChange", true);
	return true;
}

bool FA_UserHooks::onPoll(const std::string& pollReference, const std::string& pollStr, long pollID, std::string& pollReply, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
	ctrl().debugStream("UserHooks: onPoll", true);
	return true;
}

bool FA_UserHooks::onCommand(const std::string& command, const std::string& param1, unsigned long param2, bool param3, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
    ctrl().debugStream("UserHooks: onCommand: ") << command;
    ctrl().debugStream(" : ") << param1;
    ctrl().debugStream(" : ") << param2;
    ctrl().debugStream((param3 ? " : TRUE" : " : false"), true);

#if 0
    // example of how to call an user flow
    std::map<std::string, evo_flow_entry_point>::iterator flowIter = m_str2flow.find(command);
    if(m_str2flow.end() == flowIter) return true;

    // If we called onCommand with a flow name, then execute it, using the bool setting to wait/not wait.
    ctrl().programCtrl().executeFlow(flowIter->second, (param3 ? EVXA::WAIT : EVXA::NO_WAIT));
#endif

    return true;
}


bool FA_UserHooks::onUserError(long errorKey, const std::string& errMsg, long code, const std::string& codeStr, const std::vector<std::string>& options, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
	ctrl().debugStream("UserHooks: onUserError ") << errMsg << std::endl;
	for (size_t idx = 0; idx < options.size(); idx++) {
	    ctrl().debugStream("                ") << idx << ". " <<options[idx] << std::endl;
	}
	return true;
}

bool FA_UserHooks::onUserErrorResponse(long errorKey, const std::vector<long>& vVals, const std::vector<std::string>& vStrs, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
	ctrl().debugStream("UserHooks: onUserErrorResponse ") << vVals[0] << std::endl;
	return true;
}


bool FA_UserHooks::evxioMessage(bool responseNeeded, bool responseAquired, const std::string& evxio_msg)
{
	ctrl().debugStream("UserHooks: evxioMessage", true);
	return true;
}

bool FA_UserHooks::onLogCommunications(long cmdType, long errorCode, std::vector<std::string>& logData, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime)
{
        
	ctrl().debugStream("UserHooks: onLogCommunications", true);
	return true;
}

bool FA_UserHooks::parseWaferAndLot(void)
{
    ctrl().debugStream("UserHooks: parseWaferAndLot", true);
    
    std::string  gpib_query("Current Equipment:GPIB:Query");

    // send the "b" command to get the scribe data
    if (!ctrl().invoke(gpib_query, "b")) return false;
    std::string reply = ctrl().get(gpib_query);

    // fprintf(stderr, "userhook scribe_data: %s\n", reply.c_str());
    std::string::size_type startPos = 1, endPos = std::string::npos;
    std::vector<std::string> l_elems;
    do {
	endPos = reply.find_first_of(" ._-=/", startPos);
	if (std::string::npos != endPos) {
	    l_elems.push_back(reply.substr(startPos, (endPos - startPos)));
	    startPos = endPos + 1;
	}
	else l_elems.push_back(reply.substr(startPos));
    } while (std::string::npos != endPos);
	
    // Check to see what data comes from the scribe
    int elem_size = l_elems.size();
    for (int ii=0; ii<elem_size; ii++) {
	switch (ii) {
	case 0: // lot id
	    m_lotID =  l_elems[ii];
	    break;
	case 1:  // wafer id
	    m_waferID = l_elems[ii];
	    break;
	}
    }

    //  fprintf(stderr, "m_waferID: %s  m_lotID: %s\n", m_waferID.c_str(), m_lotID.c_str());
    m_waferInfoSet = true;
    return  m_waferInfoSet;
}
