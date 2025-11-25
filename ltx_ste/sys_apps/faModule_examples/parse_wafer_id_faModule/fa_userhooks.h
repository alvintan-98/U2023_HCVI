#pragma once

#include <evxa/faModule.h>

#define UH_NAME "Unison FAPROC User Hooks"
#define UH_VERSION_NUMBER 1

class FA_UserHooks : public CFaModule {
private:
    std::map<std::string, evo_flow_entry_point>  m_str2flow;
    bool m_waferInfoSet;
    std::string m_waferID;
    std::string m_lotID;
    
public:
	FA_UserHooks(
		CfaModuleInterface& cCtrl,
		std::string& errStr,
		long& errCode,
		const std::string& name,
		const std::string& versionStr,
		long versionNum);

	virtual ~FA_UserHooks();


	bool equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	bool subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	bool lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	bool deviceStart(long site, long &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool deviceEnd(long deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	bool modifySitesReady(const std::vector<long> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut);
	bool syncGroupStart(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime);
	bool syncGroupEnd(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime);
	bool onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmReference, const std::string& alarmStr, long alarmID, std::string& alarmReply, const _TIMEVAL_ &alarmTime);
	bool clearAlarm(const std::string& alarmReference);
	bool datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken);
	bool onRobotCondition(const std::string& condition);

	bool stateChange(const std::string& stateStr, const std::string& stateInfo, bool stateChanged, long stateMajorKey,long stateMinorKey, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);
	bool onPoll(const std::string& pollReference, const std::string& pollStr, long pollID, std::string& pollReply, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);
	bool onCommand(const std::string& command, const std::string& param1, unsigned long param2, bool param3, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);

	bool onUserError(long errorKey, const std::string& errMsg, long code, const std::string& codeStr, const std::vector<std::string>& options, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);
	bool onUserErrorResponse(long errorKey, const std::vector<long>& vVals, const std::vector<std::string>& vStrs, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);
	bool evxioMessage(bool responseNeeded, bool responseAquired, const std::string& evxio_msg);
	bool onLogCommunications(long cmdType, long errorCode, std::vector<std::string>& logData, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);
	bool parseWaferAndLot(void);


};

