#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#include <cmos_curi_types.h>
#include <cmos_curi_interface_events.h>
#include <curi_userHooks.h>
#include <isg_platform_plugins.h>


#define UH_NAME "Demo User Hooks"
#define UH_VERSION_NUMBER 1

class CDemoHooks : public isg::platform_interface::CUserHooks {
private:
public:
	CDemoHooks(
		isg::platform_interface::CUserInterface& cCtrl,
		std::string& errStr,
		CURI_LONG& errCode,
		const std::string& name,
		const std::string& versionStr,
		CURI_LONG versionNum);

	virtual ~CDemoHooks();

        inline std::ostream& debugOut(void) { return std::cout; }
        std::ostream& debugOut(const std::string& text, bool eos = false) { 
            std::ostream& os = debugOut();
            os << text;
            if (eos) os << std::endl;
            return os;
        }
      

	bool equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool mapStart(std::string &mapID, CURI_LONG &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool mapEnd(const std::string &mapID, const CURI_LONG mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	bool subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	bool lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	bool deviceStart(CURI_LONG site, CURI_LONG &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	bool deviceEnd(CURI_LONG deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	bool modifySitesReady(const std::vector<CURI_LONG> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut);
	bool syncGroupStart(const std::vector<CURI_LONG> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime);
	bool syncGroupEnd(const std::vector<CURI_LONG> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime);
	bool onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmReference, const std::string& alarmStr, CURI_LONG alarmID, std::string& alarmReply, const _TIMEVAL_ &alarmTime);
	bool clearAlarm(const std::string& alarmReference);
	bool datalogUpdate(const CURI_LONG site, const std::string &token, const std::string &value, bool newToken);
	bool onRobotCondition(const std::string& condition);

	bool stateChange(const std::string& stateStr, const std::string& stateInfo, bool stateChanged, CURI_LONG stateMajorKey,CURI_LONG stateMinorKey, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);
	bool onPoll(const std::string& pollReference, const std::string& pollStr, CURI_LONG pollID, std::string& pollReply, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);
	bool onCommand(const std::string& command, const std::string& param1, CURI_ULONG param2, bool param3, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);

	bool onUserError(CURI_LONG errorKey, const std::string& errMsg, CURI_LONG code, const std::string& codeStr, const std::vector<std::string>& options, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);
	bool onUserErrorResponse(CURI_LONG errorKey, const std::vector<CURI_LONG>& vVals, const std::vector<std::string>& vStrs, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);

};

