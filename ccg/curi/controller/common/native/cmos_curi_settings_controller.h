#ifndef _CURI_EQUIPMENT_CONTROLLER_HEADER_INCLUDED_

#include "cmos_curi_settings_libraries.h"

namespace curi {
	namespace settings {

		class directCommAccess;

// Helper classes declared elsewhere
		namespace xml {
			class equipmentSettings;
			class communicationsSettings;
			class directAccessSettings;
		}; // End Namespace xml

//		namespace manager {

		class communicationsEntry : public curi::plugins::comms_controller, public curi::settings::libraries::communicationLibrary {
		private:
			curi::settings::variableAccess m_variables;

			std::string     m_accessID;
			std::string     m_driverID;
			std::string     m_configuration;
			std::string     m_FullLibName;
			std::string     m_libraryName;
			std::string     m_commsType;
			bool            m_isDefault;
			long            m_error;
			std::string     m_errorStr;

			curi::plugins::comms* m_currentComms;


		public:
			communicationsEntry(curi::settings::variableAccess& variables, const std::string& eqAccessName, const std::string& configRef, const xml::communicationsSettings& commSettings);

			virtual ~communicationsEntry();

			const std::string& accessID(void) { return m_accessID; }
			inline curi::settings::variableAccess& variables(void) { return m_variables; }

			const std::string& libraryName(void) { return m_libraryName; }
			const std::string& fullLibraryName(void) { return m_FullLibName; }

			bool isDefault(void) { return m_isDefault; }

			bool unload_communications(void);
			bool load_communications(void);
			bool showInformation(std::ostream& output, const std::string& indentor);

			inline bool commsLoaded(void) { return (m_currentComms == NULL ? false : true); }
			inline curi::plugins::comms* currentComms(void) { return m_currentComms; }

			bool setS(const std::string& token, const std::string& value);
			bool getS(const std::string& token, std::string& value);

			long getValue(const std::string& token, long value);
			std::string& getValue(const std::string& token, std::string& value);
			bool getSettingsList(std::vector<std::string>& settingList) { return m_variables.getVariableList(settingList); }
			bool setError(long ec, const std::string& es) { m_error = ec; m_errorStr = es; return true; }
			long& error(void) { return m_error; }
			std::string& errorStr(void)    { return m_errorStr; }

			// Same as above, but do not allow modification of entry.
			long errorCode(void) { return m_error; }
			const std::string& errorString(void) { return m_errorStr; }


		};

		typedef std::map<std::string, communicationsEntry *, std::less<std::string> > Str2Communications;

		class communicationsHelper {
		private:
			Str2Communications  m_commsList;
			communicationsEntry* m_defaultComms;
		public:

			communicationsHelper() { m_commsList.clear(); m_defaultComms = NULL; }
			virtual ~communicationsHelper();

			inline bool haveCommunications(const std::string& accessName) {
				return (m_commsList.find(accessName) != m_commsList.end());
			}

			inline Str2Communications& commsList(void) { return m_commsList; }
			bool updateDefaultComms(void);
			inline curi::plugins::comms* comms(void) { return m_defaultComms->currentComms(); }
			inline curi::plugins::comms* comms(std::string& whichComms) { 
				Str2Communications::iterator findComm = m_commsList.find(whichComms);
				if (findComm == m_commsList.end()) return NULL;
				return findComm->second->currentComms();
			}

			inline communicationsEntry* commEntry(void) { return m_defaultComms; }
			inline communicationsEntry* commEntry(const std::string& whichComms) { 
				Str2Communications::iterator findComm = m_commsList.find(whichComms);
				if (findComm == m_commsList.end()) return NULL;
				return findComm->second;
			}

			bool loadCommLibraries(void);
			bool unloadCommLibraries(void);
			bool showCommInformation(std::ostream& output, const std::string& indentor);

		};


		class equipmentEntry : public communicationsHelper, public curi::plugins::equipment_controller, public curi::settings::libraries::equipmentLibrary {
		private:
			curi::settings::siteControl&  m_siteControl;
			curi::settings::variableAccess m_variables;

			std::string         m_accessID;
			std::string         m_configuration;
			std::string         m_xmlSettings;
			std::string         m_FullLibName;
			std::string         m_libraryName;
			bool                m_isMapping;
			long            m_error;
			std::string     m_errorStr;


			curi::plugins::equipment*     m_currentEquipment;

			const std::string m_EmptyStr;


		public:
			equipmentEntry(curi::settings::siteControl& ctrl, curi::settings::variableAccess& variables, const xml::equipmentSettings& eqSettings);
			equipmentEntry(curi::settings::siteControl& ctrl, curi::settings::variableAccess& variables, const xml::equipmentSettings& eqSettings, directCommAccess* dCommsList);


			virtual ~equipmentEntry();

			bool addComms(directCommAccess* dCommsList);

			inline const std::string& accessName(void) const {return m_accessID; }
			inline curi::settings::variableAccess& variables(void) { return m_variables; }

			inline bool equipmentLoaded(void) const { return (m_currentEquipment == NULL ? false : true); }
			inline const std::string& xmlSettings(void) const { return m_xmlSettings; }

			inline const std::string& libraryName(void) const { return m_libraryName; }
			inline const std::string& fullLibraryName(void) const { return m_FullLibName; }

			inline const std::string& configuration(void) const { return m_configuration; }

			inline const bool isMapping(void) const { return m_isMapping; }
			bool unload_equipment(void);
			bool load_equipment(void);

			inline curi::plugins::equipment* getController(void) { return m_currentEquipment; }
			bool getEquipmentSetting(const std::string& token, std::string& value);

			bool showInformation(std::ostream& output, const std::string& indentor);

			// The following functions are the extension of the plugin::equipment controller class
			// to provide callback features for the driver.
		public:
			bool clearAllComms(void);
			bool clearComms(std::string& commsAccessName);

			bool sitesSupported(long numberOfSites);
			long sitesSupported(void);
			long testerAsyncGroupSize(void);
			long testerSyncGroupSize(void);

			bool addVariable(const std::string& token, const std::string& value);

			bool getS(const std::string& token, std::string& value);
			bool setS(const std::string& token, const std::string& value);

			bool setL(const std::string& token, long value);
            bool getL(const std::string& token, long& value);

            bool setD(const std::string& token, double value);
            bool getD(const std::string& token, double& value);

            bool setB(const std::string& token, bool value);
            bool getB(const std::string& token, bool& value);

			bool curiRead(std::string& curiReply);
			bool curiRead(std::string& curiReply, std::string& commsAccessName);

			bool curiWrite(const std::string& curiCmd);
			bool curiWrite(const std::string& curiCmd, std::string& commsAccessName);

			bool curiQuery(const std::string& curiCmd, std::string& curiReply);
			bool curiQuery(const std::string& curiCmd, std::string& curiReply, std::string& commsAccessName);

			bool directCommand(const std::string& command, long& curiReply);
			bool directCommand(const std::string& command, long& curiReply, std::string& commsAccessName);

			bool directCommand(const std::string& command, unsigned char& curiReply);
			bool directCommand(const std::string& command, unsigned char& curiReply, std::string& commsAccessName);

			bool directCommand(const std::string& command, std::string& curiReply);
			bool directCommand(const std::string& command, std::string& curiReply, std::string& commsAccessName);

			const std::string& communicationsSetting(const std::string& whichSetting, const std::string& setTo);
			const std::string& communicationsSetting(const std::string& whichSetting, const std::string& setTo, std::string& commsAccessName);

#if 0 // Need to figure this out later
			bool inLot(void);
			bool inSubLot(void);
			bool inMap(void);
			bool inDevice(void);
			bool inDevice(long site);
#endif

			bool isMapping(void);
			bool isMapping(bool b);

			bool setMapSize_uM(double waferSize);
			bool mapDieSize(double xSize, double ySize, double zSize);
			bool mapOriginPosition(double originPosition);
			bool mapFlatPosition(double rotation);
			bool siteOffset(long site, long x, long y, long z);
			bool mapSiteCoOrds(long site, long x, long y, long z);
			bool mapSiteCoOrds(long x, long y, long z);
			bool getMapSiteCoOrds(long site, long& x, long& y, long& z);
			bool mapSiteOffsetTranslation(long x, long y, long z);
			bool useXmlLocationCode(const std::string& code);
            bool setAlarm(const std::string& alarmToken, const std::string& alarmValue, long alarmCode = 0,  bool criticalAlarm = false);
            bool clearAlarm(const std::string& alarmToken);
			bool getSettingsList(std::vector<std::string>& settingList) { return m_variables.getVariableList(settingList); }
			bool setError(long ec, const std::string& es) { m_error = ec; m_errorStr = es; return true; }
			long& error(void) { return m_error; }
			std::string& errorStr(void)    { return m_errorStr; }

			// Same as above, but do not allow modification of entry.
			long errorCode(void) { return m_error; }
			const std::string& errorString(void) { return m_errorStr; }
			bool setDeviceNumber(long site, long value);
			bool getDeviceNumber(long site, long& value);
			bool setRetestFlag(long site, bool value);
			bool getRetestFlag(long site, bool& value);

		private:
			void commonInit(const curi::settings::xml::equipmentSettings& eqSettings);


		};

		enum _COMM_COMMAND_TYPE_ {
			COMM_INIT_COMMAND,
			COMM_CLEAR_COMMAND,
			COMM_READ_COMMAND,
			COMM_WRITE_COMMAND,
			COMM_QUERY_COMMAND,
			COMM_DIRECT_COMMAND,
			COMM_STATUS_COMMAND,
			COMM_WAIT_EVENT_COMMAND
		};

		class invokeCommandEntry {
		private:
			communicationsEntry& m_commEntry;
			curi::settings::variableAccess& m_variables;
			_COMM_COMMAND_TYPE_ m_commType;
			std::string m_directCmd;
			std::string m_replyTo;
			bool m_waitFor;
			long& m_error;
			std::string& m_errorStr;


		public:
			invokeCommandEntry(communicationsEntry& commEntry, curi::settings::variableAccess& variables, long& errStat, std::string& errStr, const std::string& tie, const std::string& cmd, const std::string &dirCmd, bool mWait);
			virtual ~invokeCommandEntry();
			bool doCommand(const std::string& param);

			inline const std::string& directCmd(void) const { return m_directCmd; }
			inline const std::string& replyTo(void) const { return m_replyTo; }
			inline _COMM_COMMAND_TYPE_ commType(void) const { return m_commType; }
			inline bool waitFor(void) const  { return m_waitFor; }
		};

		// This is used as the master lookup table for extra commands.
		typedef std::map<std::string, invokeCommandEntry *, std::less<std::string> > Str2CuriInvokeAccess;

		class directCommAccessEntry : public communicationsEntry {
			// communications entry has m_variables, so dont reproduce.
			// This class needs a set of invoke commands
		private:
			Str2CuriInvokeAccess m_ivkCmds;
		public:
			directCommAccessEntry(curi::settings::variableAccess& variables, const std::string& daAccessName, const std::string& configRef, const xml::communicationsSettings& commSettings)
				: communicationsEntry(variables, daAccessName, configRef, commSettings)
			{ 
				m_ivkCmds.clear();
			}

			virtual ~directCommAccessEntry();

			bool updateCommands(Str2CuriInvokeAccess& ivkList, communicationsEntry& commEntry, const xml::directAccessSettings& daSettings);

			communicationsEntry* commsEntry(void) { return this; }
		};


 		typedef std::map<std::string, directCommAccessEntry *, std::less<std::string> > Str2directCommAccessEnrty;

		class directCommAccess {
		private:
			std::string m_accessID;
			//curi::settings::variableAccess m_variables;
			Str2directCommAccessEnrty m_str2AccessEntry;
		public:
		    directCommAccess(curi::settings::variableAccess& variables, Str2CuriInvokeAccess& ivkList, const xml::directAccessSettings& daSettings);
		    directCommAccess(curi::settings::variableAccess& variables, Str2CuriInvokeAccess& ivkList, const xml::equipmentSettings& eqSettings);
			Str2directCommAccessEnrty& getList(void) { return m_str2AccessEntry; }
		    virtual ~directCommAccess();
		};

		typedef std::map<std::string, equipmentEntry *, std::less<std::string> > Str2CuriEquipment;
		typedef std::map<std::string, directCommAccess *, std::less<std::string> > Str2CuriDirectAccess;


		class masterSettings {
		private:
			curi::settings::siteControl& m_siteControl;
			curi::settings::variableAccess m_variables;

			std::string m_configFile;
			std::string m_docHeader;
			bool m_scanned_xml;
            
			Str2CuriEquipment m_curiEquipmentList;
			Str2CuriDirectAccess m_curiDirectAccessList;
			// Str2CuriUserLibraries m_curiUserLibraryList;
			Str2CuriInvokeAccess m_curiInvokeAccessList;

			equipmentEntry *m_defaultEquipment;
			equipmentEntry *m_currentEquipment;

			int m_error;
			std::string m_errorStr;

			const std::string m_EmptyStr;
		    std::map<std::string, curi::settings::variableAccess* , std::less<std::string> > m_StrID2Settings;

		public:
			masterSettings(curi::settings::siteControl& ctrl, curi::settings::variableAccess& variables);
			virtual ~masterSettings();

			bool scan_settings_file(void);
			bool set_config_file(const std::string& configFile, const std::string& docHeader = "CURI_CONF") { m_configFile = configFile; m_docHeader = docHeader; return true; }
			bool get_equipment_list( std::vector<std::string> &equipList, bool rescan = false);

			bool isEquipment(const std::string &eq) { return ( m_curiEquipmentList.find(eq) == m_curiEquipmentList.end() ? false : true); }

			bool equipment_loaded(void) { try { return m_currentEquipment->equipmentLoaded(); } catch (...) { return false; } }
			bool unload_equipment(void);
			bool load_equipment(void);
			bool load_equipment(const std::string& equipID);

			const std::string&  getEquipmentLibraryName(const std::string& whichIF);
			const std::string&  getCommunicationsLibraryName(const std::string& whichIF);


			equipmentEntry* getEquipment(void) { return m_currentEquipment; }

			const std::string& accessName(void);
			bool commInvoke(const std::string& command, const std::string& param);

			bool showInformation(std::ostream& output, const std::string& indentor);
			bool showAllVariables(std::ostream& output, const std::string& indentor);
			const std::string& defaultEquipmentName(void);
			curi::settings::variableAccess& getVariableReference(curi::settings::variableAccess& defaultVars, const std::string& token, const std::vector<std::string>& searchTree, const std::string& subToken, bool &isNewToken);

		};
//};
	};  // End Namespace settings
};  // End Namespace curi

#define _CURI_EQUIPMENT_CONTROLLER_HEADER_INCLUDED_
#endif // _CURI_EQUIPMENT_CONTROLLER_HEADER_INCLUDED_

