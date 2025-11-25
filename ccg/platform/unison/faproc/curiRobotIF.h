#ifndef _CURI_ROBOT_IF_API_HEADER_INCLUDED_

#include <isg_platform_plugins.h>

class CcuriRobotIF : public isg_interface, public isg::platform_interface::plugins::CPluginError {
private:
	// This class will wrap a sub set of functions used by CURI to update enVision/Unison.
	// We use this instead of the direct ProgramControl pointer as we may need to update
	// multiple heads and user library callback functions.
	CtesterAccess& m_testerAccess;

	CcuriRobotIF();
public:
	CcuriRobotIF(CtesterAccess& ta);
	virtual ~CcuriRobotIF();

	// Performs a single poll of the curi status and returns. If any sites are ready, testerAccess will 
	// be used to update the tester side.
	bool poll(void);

	// The following are overloaded from isg_interface, however they are held
	// virtual so that certain classes can overload them further to provide
	// multi head support.

                        // Equipment status change is called when an interface is loaded or unloaded, this will be
                        // indicated with the loadStatus parameter: true = loaded, false = unloaded.
                        // mapping equipment will indicate if xy data is available or not.
                        // startTime is the time when the equipment is loaded.
                        // runTime is the length of time the equipment was active for, this will be zero if loadStatus is true.

                        // This function will be called at connect time to the isg interface even if no equipment is selected
                        // In this case, equipmentID will be a zero length string "". All non equipment variables will be available
                        // for query at this time.

                        virtual bool equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);

                        // For these functions, pass the reference to the ID so changes can be made to the value if needed.
                        // startTime is the real time the lot started. runTime is the time from starting autoTest to the lot start condition.
                        virtual bool lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
                        // startTime is the real time the sublot started. runTime is the time from starting:
                        // either the lot or IF there was a previous sublot, then end of the previous sublot to the start subLot condtion.
                        virtual bool subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
                        // startTime is the real time the map started. runTime is the time from starting:
                        // either the lot or IF there was a previous map, then end of the previous map to the start map condtion.
                        virtual bool mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
                        // virtual bool device functions....
                        // For these functions, pass the direct IDs, changes cannot be made at this stage in the flow.
                        // endTime is the real time the map ended, run time is the time taken to run all tests in the map
                        virtual bool mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime); // cannot reset name at end, only before end of map.
                        // endTime is the real time the map ended, run time is the time taken to run all tests in the subLot
                        virtual bool subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime); // cannot reset name at end, only before end of subLot.
                        // endTime is the real time the map ended, run time is the time taken to run all tests in the lot
                        virtual bool lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime); // cannot reset name at end, only before end of Lot.

                        // DeviceNumber can be set in this function, if not set, internal counter will be used.
                        virtual bool deviceStart(long site, long &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
                        // deviceNumber of -1 indicates the site was not tested, but is being binned.
                        virtual bool deviceEnd(long deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);

                        // used for skip testing, called after index and before return to getSitesReady()
                        // Note, if testDut is false, binDut will be checked to see if the part should be set to
                        // a particular bin such as skip bin. If true, deviceEnd for the site will be called with
                        // deviceNumber of -1
                        virtual bool modifySitesReady(const std::vector<long> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut);

                        virtual bool syncGroupStart(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime);
                        virtual bool syncGroupEnd(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime);

                        virtual bool onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmReference, const std::string& alarmStr, long alarmID, std::string& alarmReply, const _TIMEVAL_ &alarmTime);

						virtual bool clearAlarm(const std::string& alarmReference);

                        virtual bool datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken = false);

                        // This function is a safe location to direct a robot to perform an action.
                        // NOTE: !!! The return status of this function affects how the robot will continue,
                        // true : Do default action (i.e. index, unload wafer etc).
                        // false : Do no action, assume callback did the required step.
                        // The following onRobotCondition() will be called if one of the following variables have been set:
                        // For the active equipment:
                        // set("AutoUnloadMap", "true");
                        // set("AutoEndLot", "true");
                        // set("AutoIndexDUT", "true");
                        //
                        // To set for an inactive equipment, in the equipment list.
                        // set("<equipment name>:AutoUnloadMap", "true");
                        // set("<equipment name>:AutoEndLot", "true");
                        // set("<equipment name>:AutoIndexDUT", "true");
                        //
                        // NOTE: This switch is case sensitive.
                        //
                        // The condition will always be case sensitive as listed above without equipment name,
                        // eg condition = "AutoIndexDUT" when the dut index condtion is being interupted
                        // with "AutoIndexDUT" = "false"
                        // this allows (condition.compare("AutoIndexDUT") == 0) to function easily without the
                        // need to perform a case tranform.
                        // The function will only be called if the condition is false to indicate normal
                        // flow is being interupted.
                        //
                        virtual bool onRobotCondition(const std::string& condition);

};

#define _CURI_ROBOT_IF_API_HEADER_INCLUDED_
#endif // _CURI_ROBOT_IF_API_HEADER_INCLUDED_

