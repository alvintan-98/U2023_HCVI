#ifndef _VATE_USER_PRODUCTION_HOOKS_HEADER_INCLUDED_

/* File: vate_user_production_hooks.h

Created: December 2, 2008

Version: 

Description:

*/

#define ISG_VATE_REGISTER_USER_HOOKS extern "C" isg::vate::production::CUserHooks * CALLBACK
#define ISG_VATE_DEREGISTER_USER_HOOKS extern "C" bool CALLBACK

namespace isg {
	namespace vate {
		namespace production {

			class VATE_BRIDGE_API_CLASS CPluginHeader : isg::platform_interface::plugins::CPluginError {
			private:
				CUserInterface& m_ctrl;
			public:
				CPluginHeader(CUserInterface& tCtrl) : m_ctrl(tCtrl) {}
				CPluginHeader(CUserInterface& tCtrl, std::string& erStr, long& erCode) : m_ctrl(tCtrl), isg::platform_interface::plugins::CPluginError(erStr, erCode) {}
				CUserInterface& ctrl(void) { return m_ctrl; }

			};

			
			class VATE_BRIDGE_API_CLASS CUserLaser :
				public CPluginHeader,
				public isg::platform_interface::production::CLaser {
			public:
				CUserLaser(CUserInterface& ctrl) 
					: CPluginHeader(ctrl)
				{}

				CUserLaser *getPtr(void) { return this; }

			};


			class VATE_BRIDGE_API_CLASS CUserHooks : public CPluginHeader {
			private:
				std::string m_name;
				std::string m_versionStr;
				long m_versionNum;

			public:
				CUserHooks(CUserInterface& ctrl, const std::string& name, const std::string& versionStr, long versionNum)
					: CPluginHeader(ctrl),
					m_name(name),
					m_versionStr(versionStr),
					m_versionNum(versionNum)
				{ user_hook_init(); } 

				CUserHooks(CUserInterface& ctrl, std::string& eStr, long& eCode, const std::string& name, const std::string& versionStr, long versionNum)
					: CPluginHeader(ctrl, eStr, eCode),
					m_name(name),
					m_versionStr(versionStr),
					m_versionNum(versionNum)
				{ user_hook_init(); } 

				virtual ~CUserHooks();

				virtual void user_hook_init(void) {}; // Allow user simple access to class inits.
				// CUserHook functions.

				// The following functions can be overloaded by the user to implement trigger events during production.
				// See the curi documentation for discription of each function.

				virtual bool equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
				virtual bool lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
				virtual bool subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
				virtual bool mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
				virtual bool mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime); // cannot reset name at end, only before end of map.
				virtual bool subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime); // cannot reset name at end, only before end of subLot.
				virtual bool lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime); // cannot reset name at end, only before end of Lot.
				virtual bool deviceStart(long site, long &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
				virtual bool deviceEnd(long deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
				virtual bool modifySitesReady(const std::vector<long> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut);
				virtual bool syncGroupStart(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime);
				virtual bool syncGroupEnd(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime);
				virtual bool onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmReference, const std::string& alarmStr, long alarmID, std::string& alarmReply, const _TIMEVAL_ &alarmTime);
				virtual bool clearAlarm(const std::string& alarmReference);
				virtual bool datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken = false);
				virtual bool onRobotCondition(const std::string& condition);

				// User Hook functions to enable laser trim features.

				// These will be called if the production interface finds the equipment has laser trim features.
				// The user can implement them with "new" or member references.

				virtual CUserLaser *getLaser(CUserInterface& cCtrl, const std::string& equipmentID, const std::string& driverID, const std::string& curiReference);
				// This will be called when the equipment is unloaded. If the class passed in getLaser() was
				// created with "new", it is upto the user hook to "delete" it.
				virtual bool clearLaser(CUserLaser *whichLaser);
			};


		}; // End namespace production
	}; // End namespace vate
}; // End namespace isg

#define _VATE_USER_PRODUCTION_HOOKS_HEADER_INCLUDED_
#endif // _VATE_USER_PRODUCTION_HOOKS_HEADER_INCLUDED_
