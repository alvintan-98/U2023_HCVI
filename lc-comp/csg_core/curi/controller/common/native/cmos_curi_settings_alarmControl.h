#ifndef _CURI_ALARM_CONTROLLER_HEADER_INCLUDED_

namespace curi {
	namespace settings {
		class alarmCounters {
		private:
			int32_t m_alarmID;
			int32_t m_sysAlarmCnt;
			int32_t m_equipAlarmCnt;

			int32_t m_critAlarmCnt;
			int32_t m_warnAlarmCnt;
		public:
			alarmCounters();
			virtual ~alarmCounters();

			int32_t& alarmID(void) { return m_alarmID; }

			int32_t& sysAlarmCnt(void) { return m_sysAlarmCnt; }
			int32_t& equipAlarmCnt(void) { return m_equipAlarmCnt; }

			int32_t& critAlarmCnt(void) { return m_critAlarmCnt; }
			int32_t& warnAlarmCnt(void) { return m_warnAlarmCnt; }

		};

		class alarmEntry {
		private:
			alarmCounters& m_alarmCounters;
			
			std::string m_alarmFrom;
			std::string m_token;
			std::string m_param;
			curi::plugins::equipment *m_alarmEquip;
			cmos_PrecisionTimer m_alarmTimer;
			int32_t m_alarmID;
			bool m_alarmReference;
			bool m_systemAlarm;
			bool m_criticalAlarm; // False indicates warnings, can be ignored

			bool switchAlarmInfo(bool& alarmSwitch, bool switchValue, int32_t& alarmCounter, int32_t& changeAlarmCounter) {
				if (m_alarmReference) return alarmSwitch; // Not allowed to switch the reference alarm.
				if (alarmSwitch == switchValue) return switchValue;

				if (switchValue) {
					alarmCounter++;
					changeAlarmCounter--;
				}
				else {
					alarmCounter--; 
					changeAlarmCounter++;
				}
				alarmSwitch = switchValue;
				return alarmSwitch;
			}

		public:
			alarmEntry(alarmCounters& alCtrs);
			alarmEntry(alarmCounters& alCtrs, const std::string& alarmFrom, const std::string& token, const std::string& param, curi::plugins::equipment *equip = NULL, int32_t alarmID = 0);
			virtual ~alarmEntry();

			bool criticalAlarm(void) { return m_criticalAlarm; }
			bool criticalAlarm(bool b) { return switchAlarmInfo(m_criticalAlarm, b, m_alarmCounters.critAlarmCnt(), m_alarmCounters.warnAlarmCnt()); }

			bool systemAlarm(void) { return m_systemAlarm; }
			bool systemAlarm(bool b) { return switchAlarmInfo(m_systemAlarm, b, m_alarmCounters.sysAlarmCnt(), m_alarmCounters.equipAlarmCnt()); }

			const std::string& alarmFrom(void) const { return m_alarmFrom; }
			const std::string& token(void) const { return m_token; }
			std::string& param(void) { return m_param; }
			int32_t& alarmID(void) { return m_alarmID; }
			cmos_PrecisionTimer alarmTimer(void) const { return m_alarmTimer; }
			bool clearEquipAlarm(void);
			bool setEquipAlarm(void);

		};

		typedef std::map<std::string, alarmEntry *, std::less<std::string> > Str2AlarmEntry;


		class alarmControl  {
			commandEventManager& m_evtMgr;
			alarmCounters m_alarmCounters;
			alarmEntry m_refAlarm;
			Str2AlarmEntry m_Alarms;
		private: 

		public:
			alarmControl(commandEventManager& mgr);
			virtual ~alarmControl();

			inline bool haveSystemAlarm(void) { return (m_alarmCounters.sysAlarmCnt() > 0 ? true : false); }
			inline bool haveEquipmentAlarm(void) { return (m_alarmCounters.equipAlarmCnt() > 0 ? true : false); }
			inline bool haveInfoAlarm(void) { return (m_alarmCounters.warnAlarmCnt() > 0 ? true : false); }
			inline bool haveCriticalAlarm(void) { return (m_alarmCounters.critAlarmCnt() > 0 ? true : false); }

			bool setAlarm(bool system_alarm, bool critical_alarm, const std::string& alarmFrom, const std::string& token, const std::string& param, curi::plugins::equipment *equip = NULL, int32_t alarmID = 0);
			bool clearAlarm(const std::string& alarmFrom, const std::string& token);
			bool clearAlarm(const std::string& alarmReference);
			alarmEntry& getAlarmEntry(const std::string& alarmReference);
			alarmEntry& getAlarmEntry(const std::string& alarmFrom, std::string& token);
			bool deleteAlarm(const std::string& alarmReference);

			bool allowedToTest(void);

		}; // End class alarmControl
	}; // End namespace settings
};  // End namespace curi


#define _CURI_ALARM_CONTROLLER_HEADER_INCLUDED_
#endif // _CURI_ALARM_CONTROLLER_HEADER_INCLUDED_
