#ifndef _CURI_SETTINGS_XML_PARSER_HEADER_INCLUDED_

#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/parserInternals.h>

namespace curi {
	namespace settings {
		namespace xml {
			// This is a temp class that is only used during scan.

			class invokeCommand {
			private:
				std::string m_command;
				std::string m_tieTo;
				std::string m_directCommand;
				bool m_mustWait;
			public:
				invokeCommand() {
					m_command = "";
					m_tieTo = "";
					m_directCommand = "";
					m_mustWait = false;
				}
				invokeCommand(const std::string& cmd, const std::string& tie, const std::string& dirCmd, bool mustWait) {
					m_command = cmd;
					m_tieTo = tie;
					m_directCommand = dirCmd;
					m_mustWait = mustWait;
				}
				virtual ~invokeCommand() {}
				const std::string command(void) const { return m_command; }
				const std::string directCommand(void) const { return m_directCommand; }
				const std::string tieTo(void) const { return m_tieTo; }
				bool  mustWait(void) const { return m_mustWait; }
			};


			class CMulitGroupSettings {
			
			private:
				class Cstr2strMap { // vc6 has issues with maps of maps
				private:
					std::map<std::string, std::string, std::less<std::string> > m_map;
				public:
					Cstr2strMap() {}
					virtual ~Cstr2strMap() {}

					void clear(void) {}
					std::map<std::string, std::string, std::less<std::string> >& getMap(void) { return m_map; }
					const std::map<std::string, std::string, std::less<std::string> >& getMapC(void) const { return m_map; }


				};

				std::map<std::string, Cstr2strMap, std::less<std::string> > m_settings;
				std::map<std::string, std::string, std::less<std::string> > m_emptyList;
				std::string m_emptyString;
			public:
				CMulitGroupSettings() {}
				virtual ~CMulitGroupSettings() {}

				const std::map<std::string, std::string, std::less<std::string> >& settings(const std::string& whichList) const {
					std::map<std::string, Cstr2strMap, std::less<std::string> >::const_iterator iter = m_settings.find(whichList);
					if (iter != m_settings.end()) return iter->second.getMapC();
					return m_emptyList;
				}

				void clear(void) {
					std::map<std::string, Cstr2strMap, std::less<std::string> >::iterator iter;
					for (iter = m_settings.begin(); iter != m_settings.end(); iter++) {
						try { iter->second.clear();	} catch (...) {}
					}
					try { m_settings.clear();	} catch (...) {}
				}

				std::map<std::string, std::string, std::less<std::string> >& defaultList(void) {
					return getList("default");
				}

				std::map<std::string, std::string, std::less<std::string> >& getList(const std::string& listName) {
					bool ok = true;
					std::map<std::string, Cstr2strMap, std::less<std::string> >::iterator findList = m_settings.find(listName);
					if (m_settings.end() == findList) {
						m_settings[listName] = Cstr2strMap();
						findList = m_settings.find(listName);
						if (m_settings.end() == findList) ok = false;
					}
					if (!ok) return m_emptyList;
					return findList->second.getMap();
				}

				std::string& operator[] (const std::string& token) {
					bool ok = true;
					std::map<std::string, Cstr2strMap, std::less<std::string> >::iterator iter = m_settings.find("default");
					std::map<std::string, std::string, std::less<std::string> >::iterator findToken;
					if (m_settings.end() == iter) {
						m_settings["default"] = Cstr2strMap();
						iter = m_settings.find("default");
						if (m_settings.end() == iter) ok = false;
					}

					if (ok) {
						findToken = iter->second.getMap().find(token);
						if ( iter->second.getMap().end() == findToken) {
							iter->second.getMap()[token] = std::string();
							findToken = iter->second.getMap().find(token);
							if ( iter->second.getMap().end() == findToken) ok = false;
						}
					}

					if (!ok) {
						m_emptyString = "";
						return m_emptyString;
					}
					return findToken->second;

				}
			};

			class communicationsSettings {
	            bool m_isDefault;
				std::string m_ifType;
	            std::string m_accessID;
				std::string m_driverID;
				std::string m_library;
				std::string m_shortLibraryName;

				CMulitGroupSettings m_settings;

				bool scanXml(xmlNodePtr p_xml);

			public:
				communicationsSettings() {
					m_isDefault = false;
					m_ifType = "Unknown";
					m_accessID = "Unknown";
					m_driverID = "";
					m_library = "";
					m_shortLibraryName = "";
					m_settings.clear();
				}
				communicationsSettings(xmlNodePtr p_xml);
				communicationsSettings(const communicationsSettings& comm, xmlNodePtr p_xml);
				virtual ~communicationsSettings() {}

				bool isDefault(bool b)       { m_isDefault = b; return m_isDefault; }
				bool validate(const std::string& defaultPath, const std::string& libExt);
				bool showAll(std::ostream& output, const std::string& indentor);

				const std::string& accessID(void)         const { return m_accessID; }
				const std::string& driverID(void)         const { return m_driverID; }
				const std::string& ifType(void)           const { return m_ifType; }
				const std::string& library(void)          const { return m_library; }
				const std::string& shortLibraryName(void) const { return m_shortLibraryName; }
				bool               isDefault(void)        const { return m_isDefault; }
				const Str2Str& settings(const std::string& s = "default") const { return m_settings.settings(s);}

			};

			// This is a temp class that is only used during scan.
			class configEnv {
				std::string     m_comms_path;
				std::string     m_equipment_path;
				std::string     m_user_path;
				std::string     m_xml_settings_path;
				CMulitGroupSettings m_configSettings;
				std::map<std::string, communicationsSettings, std::less<std::string> > m_communicationInterfaceList;
				bool m_declaredCommsOnly;
			public:
				configEnv() {
					m_comms_path = ".";
					m_equipment_path = ".";
					m_user_path = ".";
					m_xml_settings_path = ".";
					m_communicationInterfaceList.clear();
					m_declaredCommsOnly = true;
				}

				configEnv(xmlNodePtr p_xml, const std::string& defaultPath);
				virtual ~configEnv() {}
				
				inline const std::string& communicationsPath(void) const { return m_comms_path; }
				inline const std::string& equipmentPath(void) const { return m_equipment_path; }
				inline const std::string& xmlSettingsPath(void) const { return m_xml_settings_path; }
				inline const std::string& userPath(void) const { return m_user_path; }
				inline bool  declaredCommsOnly(void) const { return m_declaredCommsOnly; }
				inline const std::map<std::string, communicationsSettings, std::less<std::string> > & communicationInterfaceList(void) const { return m_communicationInterfaceList; }
			};

			
			typedef std::map<std::string, communicationsSettings, std::less<std::string> > Str2CommSettings;
			typedef std::map<std::string, invokeCommand, std::less<std::string> > Str2IvkCmdSettings;

			class directAccessSettings {
			private:
				std::string m_accessID;
				std::string m_configuration;
				bool m_autoLoad;
				Str2CommSettings m_communicationInterfaceList;
				Str2IvkCmdSettings m_commands;
				CMulitGroupSettings m_settings;
				configEnv   m_config;
			public:

				directAccessSettings() {
					m_accessID = "Unknown";
					m_configuration = "";
					m_autoLoad = false;
					m_settings.clear();
					m_commands.clear();
					m_communicationInterfaceList.clear();
				};

				directAccessSettings(const std::string& accessID) : m_accessID(accessID) {
					m_configuration = "";
					m_autoLoad = false;
					m_settings.clear();
					m_commands.clear();
					m_communicationInterfaceList.clear();
				};

				directAccessSettings(xmlNodePtr p_xml, const std::map<std::string, configEnv, std::less<std::string> >& configEnvs);
				virtual ~directAccessSettings() {}

				bool validate(const std::string& libExt);

				const std::string& accessID(void) const { return m_accessID; }
				const Str2CommSettings& communicationsInterfaceList(void) const { return m_communicationInterfaceList; }
				const Str2IvkCmdSettings& invokeCommands(void) const { return m_commands; }
				void  addInvokeCommand(const invokeCommand& ivk) { m_commands[ivk.command()] = ivk; }
				bool  autoLoad(void) const { return m_autoLoad; }
				const std::string& configuration(void) const { return m_configuration; }
				const Str2Str& settings(const std::string& s = "default") const { return m_settings.settings(s);}

				bool showAll(std::ostream& output, const std::string& indentor);
			};


			class equipmentSettings {
				std::string m_equipmentName;
				std::string m_configuration;
				std::string m_library;
				std::string m_shortLibraryName;
				std::string m_xmlSettings;
				configEnv   m_config;
				bool m_isMapping;

				Str2CommSettings m_communicationInterfaceList;
				CMulitGroupSettings m_settings;
			public:
				equipmentSettings() {
					m_equipmentName = "";
					m_configuration = "";
					m_library = "";
					m_shortLibraryName = "";
					m_xmlSettings = "";
					m_isMapping = false;
					m_communicationInterfaceList.clear();
					m_settings.clear();
				};

				equipmentSettings(xmlNodePtr p_xml, const std::map<std::string, configEnv, std::less<std::string> >& configEnvs);
				virtual ~equipmentSettings() {}

				bool validate(const std::string& libExt);
				bool showAll(std::ostream& output, const std::string& indentor);
				const std::string& accessID(void)         const { return m_equipmentName; }
				const std::string& configuration(void)    const { return m_configuration; }
				const std::string& xmlSettings(void)      const { return m_xmlSettings; }
				const std::string& library(void)          const { return m_library; }
				const std::string& shortLibraryName(void) const { return m_shortLibraryName; }
				bool               isMapping(void)        const { return m_isMapping; }
				const Str2CommSettings& communicationsInterfaceList(void) const { return m_communicationInterfaceList; }
				const Str2Str& settings(const std::string& s = "default") const { return m_settings.settings(s);}
			};

			class userInterface {
				std::string m_accessID;
				std::string m_configuration;
				std::string m_library;
				std::string m_shortLibraryName;
				std::string m_xmlSettings;
				bool m_ReferencesOnly;
				configEnv   m_config;
				Str2CommSettings m_communicationInterfaceList;
				CMulitGroupSettings m_settings;
				Str2IvkCmdSettings m_commands;
			public:
				userInterface() {
					m_accessID = "";
					m_configuration = "";
					m_library = "";
					m_shortLibraryName = "";
					m_xmlSettings = "";
				    m_ReferencesOnly = true;
					m_communicationInterfaceList.clear();
					m_settings.clear();
					m_commands.clear();
				};

				userInterface(xmlNodePtr p_xml, const std::map<std::string, configEnv, std::less<std::string> >& configEnvs);
				virtual ~userInterface();

				bool validate(const std::string& libExt);
				bool showAll(std::ostream& output, const std::string& indentor);
				const std::string& accessID(void)         const { return m_accessID; }
				const std::string& configuration(void)    const { return m_configuration; }
				const std::string& xmlSettings(void)      const { return m_xmlSettings; }
				const std::string& library(void)          const { return m_library; }
				const std::string& shortLibraryName(void) const { return m_shortLibraryName; }
				const bool ReferencesOnly(void)           const { return m_ReferencesOnly; }
				const Str2CommSettings& communicationsInterfaceList(void) const { return m_communicationInterfaceList; }
				const Str2Str& settings(const std::string& s = "default") const { return m_settings.settings(s);}
				const Str2IvkCmdSettings& invokeCommands(void) const { return m_commands; }
				void  addInvokeCommand(const invokeCommand& ivk) { m_commands[ivk.command()] = ivk; }
			};

			typedef std::map<std::string, equipmentSettings, std::less<std::string> > Str2EquipmentSettings;
			typedef std::map<std::string, directAccessSettings, std::less<std::string> > Str2DirectAccessSettings;
			typedef std::map<std::string, userInterface, std::less<std::string> > Str2UserSettings;

			class curiConfiguration {
			private:
				bool m_scanned_xml;
				int32_t m_error;
				std::string m_errorStr;
				std::string m_defaultEquipment;
				std::string m_configFile;
				std::string m_defaultPath;
				std::string m_doc_header;
				std::string m_default_lib_extension;

				Str2EquipmentSettings m_equipmentList;
				Str2DirectAccessSettings m_directAccessList;
				Str2UserSettings m_userLibraryList;
				CMulitGroupSettings m_defaultSettings;

				void commonInit(void);
				bool doScan(void);

				void getDefaultConfigFile(void);
				bool scanConfigsAndDefaults(xmlNodePtr p_xml, std::map<std::string, configEnv, std::less<std::string> >& configs, std::string& defaultEquipment);
			public:
				curiConfiguration();
				curiConfiguration(const std::string& configurationFile, const std::string& docHeader);
				virtual ~curiConfiguration() {}

				inline bool scan(void)                         { return doScan(); }
				inline bool scan(const std::string& docHeader) { m_doc_header = docHeader; return doScan(); }

				bool showAll(std::ostream& output, const std::string& indentor);

				int32_t errorCode(std::string& errorStr) { errorStr = m_errorStr; return m_error; }

				inline const std::string& configFile(void) const { return m_configFile; }
				inline const std::string& docHeader (void) const { return m_doc_header; }
				inline const std::string& defaultEquipment(void) const { return m_defaultEquipment; }

				const Str2EquipmentSettings& equipmentList(void) const { return m_equipmentList; }
				const Str2DirectAccessSettings& directAccessList(void) { return m_directAccessList; }
				const Str2UserSettings& userLibraryList(void) { return m_userLibraryList; }
				const Str2Str& defaultSettings(void) { return m_defaultSettings.settings("default"); }

			};

			class locationCodes {
			private:
				class locationData {
				private:
					class siteDiscription {
					private:
						int32_t m_x;
						int32_t m_y;
						int32_t m_z;
						int32_t m_syncSite;
						int32_t m_asyncGrp;
					public:
						siteDiscription() { m_x = 0; m_y = 0; m_z = 0; m_syncSite = 0; m_asyncGrp = 0; }
						siteDiscription(int32_t x, int32_t y, int32_t z, int32_t asyncGrp = 0, int32_t syncSite = 0) { setInfo(x, y, z, asyncGrp, syncSite); }
						inline void setInfo(int32_t x, int32_t y, int32_t z, int32_t asyncGrp, int32_t syncSite) { m_x = x; m_y = y; m_z = z; m_asyncGrp = asyncGrp; m_syncSite = syncSite; }
						inline void getInfo(int32_t& x, int32_t& y, int32_t& z) { x = m_x; y = m_y; z = m_z; }
						inline int32_t x(void) { return m_x; }
						inline int32_t y(void) { return m_y; }
						inline int32_t z(void) { return m_z; }
					};

					int32_t m_firstSite;
					std::map<int32_t, siteDiscription> m_siteInfo;
					std::map<int32_t, siteDiscription>::iterator m_curSiteInfo;
				public:
					locationData() { m_firstSite = 0; m_siteInfo.clear(); m_curSiteInfo = m_siteInfo.end(); }
					inline void clearAll(void) { m_firstSite = 0; m_siteInfo.clear(); m_curSiteInfo = m_siteInfo.end(); }
					inline int32_t numberOfSites(void) { return m_siteInfo.size(); }
					inline int32_t firstSite(void) { return m_firstSite; }
					inline int32_t firstSite(int32_t fs) { m_firstSite = fs; return m_firstSite; }
					inline void addSite(int32_t site, int32_t x, int32_t y, int32_t z, int32_t asyncGrp = 0, int32_t syncSite = 0 ) {
						std::map<int32_t, siteDiscription>::iterator iter = m_siteInfo.find(site);
						if (iter != m_siteInfo.end()) iter->second.setInfo(x, y, z, asyncGrp, syncSite); 
						else m_siteInfo[site] = siteDiscription(x, y, z, asyncGrp, syncSite);
					}
					
					inline bool getFirst(int32_t &site, int32_t& x, int32_t& y, int32_t& z) {
						m_curSiteInfo = m_siteInfo.begin();
						if (m_curSiteInfo == m_siteInfo.end()) return false;
						site = m_curSiteInfo->first;
						m_curSiteInfo->second.getInfo(x, y, z);
						return true;
					}

					inline bool getNext(int32_t &site, int32_t& x, int32_t& y, int32_t& z) {
						if (m_curSiteInfo == m_siteInfo.end()) return false;
						m_curSiteInfo++;
						if (m_curSiteInfo == m_siteInfo.end()) return false;
						site = m_curSiteInfo->first;
						m_curSiteInfo->second.getInfo(x, y, z);
						return true;
					}

					inline bool getSite(int32_t site, int32_t& x, int32_t& y, int32_t& z) {
						std::map<int32_t, siteDiscription>::iterator iter = m_siteInfo.find(site);
						if (iter == m_siteInfo.end()) return false;
						iter->second.getInfo(x, y, z); 
						return true;
					}
				};

			private:
				std::string m_xmlFile;
				std::string m_errorStr;
				int32_t m_errorCode;
				locationData m_siteLocData;
			public:
				locationCodes() {m_xmlFile = std::string(""); }
				locationCodes(const std::string& filename) {m_xmlFile = filename; }

				inline const std::string& xmlFile(void) { return m_xmlFile; }
				inline const std::string& xmlFile(const std::string& filename) { m_xmlFile = filename; return m_xmlFile; }

				inline int32_t errorCode(void) { return m_errorCode; }
				inline const std::string& errorStr(void) { return m_errorStr; }
				inline bool errorStatus(int32_t& code, std::string& str) { code = m_errorCode; str = m_errorStr; return ((m_errorCode < 0) ? true : false); }

				bool decodeLocation(const std::string& equipmentReference, const std::string& locationReference);
				inline int32_t numberOfSites(void) { return m_siteLocData.numberOfSites(); }
				inline int32_t firstSite(void) { return m_siteLocData.firstSite(); }
				inline bool getFirst(int32_t &site, int32_t& x, int32_t& y, int32_t& z) { return m_siteLocData.getFirst(site, x, y, z); }
				inline bool getNext(int32_t &site, int32_t& x, int32_t& y, int32_t& z) { return m_siteLocData.getNext(site, x, y, z); }
				inline bool getSite(int32_t site, int32_t& x, int32_t& y, int32_t& z) { return m_siteLocData.getSite(site, x, y, z); }

			}; // End class locationCodes

		}; // End Namespace xml
	};  // End Namespace settings
};  // End Namespace curi

#define _CURI_SETTINGS_XML_PARSER_HEADER_INCLUDED_
#endif // _CURI_SETTINGS_XML_PARSER_HEADER_INCLUDED_

