#ifndef _CURI_EQUIPMENT_CONTROLLER_HEADER_INCLUDED_
#define _CURI_EQUIPMENT_CONTROLLER_HEADER_INCLUDED_

#include <iostream>
#include "cmos_curi_settings_libraries.h"

class cmos_curi;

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

		class alarmControl;

		class CBridgeClassesApi {
		public:
			virtual ~CBridgeClassesApi() {}

			virtual cmos_curi *getCuri(void) = 0;
		    virtual commandEventManager *getEventManager(void) = 0;
			virtual curi::settings::alarmControl *getAlarmControl(void) = 0;

		};

		class communicationsEntry : public curi::plugins::comms_controller, public curi::settings::libraries::communicationLibrary {
		private:

            class logAndLock : public curi::plugins::comms { 
            private:
				curi::settings::CBridgeClassesApi& m_bridge;
                curi::plugins::comms* m_comms;
                curi::utilities::CsemaphoreCtrl m_lockComms;
                uint32_t m_waitTime; // Time to wait for comm access, should be sane based on comms protocol.
                bool _m_logIt;
                bool& m_logIt;
                bool m_showZeroReplies;
                cmos_PrecisionTimer m_timer;
				std::string m_containerID;
				std::string m_accessID;

                void commonInit(const std::string& containerID, const std::string& accessID) {
                    _m_logIt = false;
                    m_showZeroReplies = false;
		m_containerID = containerID;
	    	m_accessID = accessID;
                }


                const std::string& failReason(std::string& inStr, bool isOk, curi::plugins::comms *cComms, bool haveLock) {
                    if (!isOk) {
                        inStr += " - Failed";
                        if (NULL == cComms) inStr += " - No Comms";
                        if (!haveLock) inStr += " - No Access";
                    }
                    return inStr;
                }

                const std::string& commsTime(std::string& inStr) {
                    uint32_t l_diffTime = (m_timer.getDiffTime().tv_sec * 1000) + (m_timer.getDiffTime().tv_usec / 1000);
                    char buffer[4096];
                    sprintf(buffer, " - %ums", l_diffTime);
                    inStr += buffer;
                    return inStr;
                }

				bool logEvents(bool commStatus, bool lockStatus, curi::plugins::types::commsCommand cmd, const std::string& dataIn, const std::string& dataOut);

				logAndLock();
            public:
				logAndLock(curi::settings::CBridgeClassesApi& bridgeApi, const std::string& containerID, const std::string& accessID) : m_bridge(bridgeApi), m_comms(NULL), m_lockComms(false), m_waitTime(5000), m_logIt(_m_logIt) { commonInit(containerID, m_accessID); } ;
                logAndLock(curi::settings::CBridgeClassesApi& bridgeApi, const std::string& containerID, const std::string& accessID, curi::plugins::comms* commLink, bool& logFlag) : m_bridge(bridgeApi), m_comms(commLink), m_lockComms(false), m_waitTime(5000), m_logIt(logFlag) { commonInit(containerID, m_accessID); }
                logAndLock(curi::settings::CBridgeClassesApi& bridgeApi, const std::string& containerID, const std::string& accessID, curi::plugins::comms* commLink) : m_bridge(bridgeApi), m_comms(commLink), m_lockComms(false), m_waitTime(5000), m_logIt(_m_logIt) { commonInit(containerID, m_accessID); }

                virtual ~logAndLock() {}

                bool haveCommsPtr(void) { return (NULL != m_comms); }
				curi::plugins::comms* getCommsPtr(void) { return m_comms; }

                bool logIt(void) { return m_logIt; }
                bool logIt(bool b) { m_logIt = b; return m_logIt; }


                virtual bool clearComms(bool fullClear) {
                    bool ok = false, l = false;
                    if (m_comms) {
					    curi::utilities::EntryLock<curi::utilities::CsemaphoreCtrl> lockMe(m_lockComms, m_waitTime);
                        if ((l = lockMe.locked())) {
                            try {
								m_timer.reStart();
                                ok = m_comms->clearComms(fullClear); 
                                m_timer.mark();
                            } catch (...) {
                                ok = false;
                            }
                        }
                    }
					logEvents(ok, l, curi::plugins::types::COMM_INIT_COMMAND, (fullClear ? "full" : ""), "");

					if (m_logIt) {
                        std::string failStr(""), timeStr("");
                        std::cerr << "clearComms(" << (fullClear ? "true" : "false") << ")" << commsTime(timeStr) << failReason(failStr, ok, m_comms, l) << std::endl;
                    }
                    return ok;
                }

				// Internally this will call write then read if not overloaded.
                virtual bool commsQuery(const std::string &command, std::string &reply) {
                    bool ok = false, l = false;
                    if (m_comms) {
                        curi::utilities::EntryLock<curi::utilities::CsemaphoreCtrl> lockMe(m_lockComms, m_waitTime*2); // query does read/write, so double time
                        if ((l = lockMe.locked())) {
                            try {
                                m_timer.reStart();
                                ok = m_comms->commsQuery(command, reply); 
                                m_timer.mark();
                            } catch (...) {
                                ok = false;
                            }
                        }
                    }
					logEvents(ok, l, curi::plugins::types::COMM_QUERY_COMMAND, command, reply);
                    if (m_logIt) {
                        std::string failStr(""), timeStr("");
                        std::cerr << "bool commsQuery(\"" << command << "\", \"" << reply << "\")" <<  commsTime(timeStr) << failReason(failStr, ok, m_comms, l) << std::endl;
                    }
                    return ok;
                }
                virtual bool commsQuery(const BYTE inBuffer[], unsigned inBufferSize, BYTE outBuffer[], unsigned outBufferSize, unsigned &actualRead) {
                    bool ok = false, l = false;
                    if (m_comms) {
                        curi::utilities::EntryLock<curi::utilities::CsemaphoreCtrl> lockMe(m_lockComms, m_waitTime*2); // query does read/write, so double time
                        if ((l = lockMe.locked())) {
                            try {
                                m_timer.reStart();
                                ok = m_comms->commsQuery(inBuffer, inBufferSize, outBuffer, outBufferSize, actualRead);
                                m_timer.mark();
                            } catch (...) {
                                ok = false;
                            }
                        }
                    }
					logEvents(ok, l, curi::plugins::types::COMM_QUERY_COMMAND, "", "");
                    if (m_logIt) {
                        std::string failStr(""), timeStr("");
                        std::cerr << "bool commsQuery(\"" << inBuffer << "\", " <<  inBufferSize << ", \"" << outBuffer << "\", " << outBufferSize << ", " << actualRead << ")" << commsTime(timeStr) << failReason(failStr, ok, m_comms, l) << std::endl;
                    }
                    return ok;
                }
                virtual bool commsRead(std::string &reply) {
                    bool ok = false, l = false;
                    if (m_comms) {
                        curi::utilities::EntryLock<curi::utilities::CsemaphoreCtrl> lockMe(m_lockComms, m_waitTime);
                        if ((l = lockMe.locked())) {
                            try {
                                m_timer.reStart();
                                ok = m_comms->commsRead(reply);
                                m_timer.mark();
                            } catch (...) {
                                ok = false;
                            }
                        }
                    }
					logEvents(ok, l, curi::plugins::types::COMM_READ_COMMAND, "", reply);
                    std::string failStr(""), timeStr("");
                    // if (m_logIt) if (!ok || reply.length() || m_showZeroReplies) std::cerr << "bool commsRead(\"" << reply << "\")" <<  commsTime(timeStr) << failReason(failStr, ok, m_comms, l) << std::endl;
                    if (m_logIt) std::cerr << "bool commsRead(\"" << reply << "\")" <<  commsTime(timeStr) << failReason(failStr, ok, m_comms, l) << std::endl;
                    return ok;
                }
                virtual int commsRead(BYTE buffer[], unsigned bufferLength) {
                    bool ok = false, l = false;
					int len = -1;
                    if (m_comms) {
                        curi::utilities::EntryLock<curi::utilities::CsemaphoreCtrl> lockMe(m_lockComms, m_waitTime);
                        if ((l = lockMe.locked())) {
                            try {
                                m_timer.reStart();
                                ok = ((len = m_comms->commsRead(buffer, bufferLength)) > -1);
                                m_timer.mark();
                            } catch (...) {
                                ok = false;
                            }
                        }
                    }
					logEvents(ok, l, curi::plugins::types::COMM_READ_COMMAND, "", "");
                    if (m_logIt) {
                        std::string failStr(""), timeStr("");
                        // if (!ok || bufferLength || m_showZeroReplies) std::cerr << "int commsRead(\"" << buffer << "\", " << bufferLength << ")" <<  commsTime(timeStr) << failReason(failStr, ok, m_comms, l) << std::endl;
                        std::cerr << "int commsRead(\"" << buffer << "\", " << bufferLength << ")" <<  commsTime(timeStr) << failReason(failStr, ok, m_comms, l) << std::endl;
                    }
                    return len;
                }
                virtual bool commsStatus(const std::string &token, std::string &reply) {
                    bool ok = false, l = false;
                    if (m_comms) {
                        curi::utilities::EntryLock<curi::utilities::CsemaphoreCtrl> lockMe(m_lockComms, m_waitTime);
                        if ((l = lockMe.locked())) {
                            try {
                                m_timer.reStart();
                                ok = m_comms->commsStatus(token, reply);
                                m_timer.mark();
                            } catch (...) {
                                ok = false;
                            }
                        }
                    }
					logEvents(ok, l, curi::plugins::types::COMM_STATUS_COMMAND, token, reply);
                    std::string failStr(""), timeStr("");
                    if (m_logIt) std::cerr << "bool commsStatus(\"" << token << "\", \""  << reply << "\")" <<  commsTime(timeStr) << failReason(failStr, ok, m_comms, l) << std::endl;
                    return ok;
                }
                virtual bool commsWrite(const std::string &command) {
                    bool ok = false, l = false;
                    if (m_comms) {
                        curi::utilities::EntryLock<curi::utilities::CsemaphoreCtrl> lockMe(m_lockComms, m_waitTime);
                        if ((l = lockMe.locked())) {
                            try {
                                m_timer.reStart();
                                ok = m_comms->commsWrite(command); 
                                m_timer.mark();
                            } catch (...) {
                                ok = false;
                            }
                        }
                    }
					logEvents(ok, l, curi::plugins::types::COMM_WRITE_COMMAND, command, "");
                    std::string failStr(""), timeStr("");
                    if (m_logIt) std::cerr << "bool commsWrite(\"" << command << "\")" <<  commsTime(timeStr) << failReason(failStr, ok, m_comms, l) << std::endl;
                    return ok;
                }
                virtual int commsWrite(const BYTE buffer[], unsigned bufferLength) {
                    bool ok = false, l = false;
					int len = -1;
                    if (m_comms) {
                        curi::utilities::EntryLock<curi::utilities::CsemaphoreCtrl> lockMe(m_lockComms, m_waitTime);
                        if ((l = lockMe.locked())) {
                            try {
                                m_timer.reStart();
                                ok = ((len = m_comms->commsWrite(buffer, bufferLength)) > -1); 
                                m_timer.mark();
                            } catch (...) {
                                ok = false;
                            }
                        }
                    }
					logEvents(ok, l, curi::plugins::types::COMM_WRITE_COMMAND, "", "");
                    std::string failStr(""), timeStr("");
                    if (m_logIt) std::cerr << "int commsWrite(\"" << buffer << "\", " << bufferLength << ")" <<  commsTime(timeStr) << failReason(failStr, ok, m_comms, l) << std::endl;
                    return len;
                }
                virtual bool directCommand(const std::string &command, CURI_LONG &reply) {
                    bool ok = false, l = false;
                    char buf[10];
                    if (m_comms) {
                        curi::utilities::EntryLock<curi::utilities::CsemaphoreCtrl> lockMe(m_lockComms, m_waitTime);
                        if ((l = lockMe.locked())) {
                            try {
                                m_timer.reStart();
                                ok = m_comms->directCommand(command, reply);
                                m_timer.mark();
                            } catch (...) {
                                ok = false;
                            }
                        }
                    }
                    sprintf(buf,"0x%x",(int32_t)reply);
                    std::string reply_str(buf);
                    		logEvents(ok, l, curi::plugins::types::COMM_DIRECT_COMMAND, command, reply_str.c_str());
                    std::string failStr(""), timeStr("");
                    if (m_logIt) std::cerr << "bool directCommand(\"" << command << "\", \"" << reply << "\")" <<  commsTime(timeStr) << failReason(failStr, ok, m_comms, l) << std::endl;
                    return ok;
                }
                virtual bool directCommand(const std::string &command, unsigned char &reply) {
                    bool ok = false, l = false;
                    if (m_comms) {
                        curi::utilities::EntryLock<curi::utilities::CsemaphoreCtrl> lockMe(m_lockComms, m_waitTime);
                        if ((l = lockMe.locked())) {
                            try {
                                m_timer.reStart();
                                ok = m_comms->directCommand(command, reply); 
                                m_timer.mark();
                            } catch (...) {
                                ok = false;
                            }
                        }
                    }
					logEvents(ok, l, curi::plugins::types::COMM_DIRECT_COMMAND, command, "");
                    std::string failStr(""), timeStr("");
                    if (m_logIt) std::cerr << "bool directCommand(\"" << command << "\", " << reply << ")" <<  commsTime(timeStr) << failReason(failStr, ok, m_comms, l) << std::endl;
                    return ok;
                }
                virtual bool directCommand(const std::string &command, std::string& reply) {
                    bool ok = false, l = false;
                    if (m_comms) {
                        curi::utilities::EntryLock<curi::utilities::CsemaphoreCtrl> lockMe(m_lockComms, m_waitTime);
                        if ((l = lockMe.locked())) {
                            try {
                                m_timer.reStart();
                                ok = m_comms->directCommand(command, reply); 
                                m_timer.mark();
                            } catch (...) {
                                ok = false;
                            }
                        }
                    }
					logEvents(ok, l, curi::plugins::types::COMM_DIRECT_COMMAND, command, reply);
                    std::string failStr(""), timeStr("");
                    if (m_logIt) std::cerr << "bool directCommand(\"" << command << "\", " << reply << ")" <<  commsTime(timeStr) << failReason(failStr, ok, m_comms, l) << std::endl;
                    return ok;
                }
				// The comms library must have some parts of the class implemented,
				// others can be skipped. Those marked as pure virtual are those required.
				
                virtual bool initComms(void) {
                    bool ok = false, l = false;
                    if (m_comms) {
                        curi::utilities::EntryLock<curi::utilities::CsemaphoreCtrl> lockMe(m_lockComms, m_waitTime);
                        if ((l = lockMe.locked())) {
                            try {
                                m_timer.reStart();
                                ok = m_comms->initComms();
                                m_timer.mark();
                            } catch (...) {
                                ok = false;
                            }
                        }
                    }
					logEvents(ok, l, curi::plugins::types::COMM_INIT_COMMAND, "", "");
                    std::string failStr(""), timeStr("");
                    if (m_logIt) std::cerr << "bool initComms(void)" <<  commsTime(timeStr) << failReason(failStr, ok, m_comms, l) << std::endl;
                    return ok;
                }
                virtual bool settingUpdated(const std::string &token) {
                    bool ok = false, l = false;
                    if (m_comms) {
                        curi::utilities::EntryLock<curi::utilities::CsemaphoreCtrl> lockMe(m_lockComms, m_waitTime);
                        if ((l = lockMe.locked())) {
                            try {
                                m_timer.reStart();
                                ok = m_comms->settingUpdated(token); 
                                m_timer.mark();
                            } catch (...) {
                                ok = false;
                            }
                        }
                    }
                    std::string failStr(""), timeStr("");
                    if (m_logIt) std::cerr << "bool settingUpdated(\"" << token << "\")" <<  commsTime(timeStr) << failReason(failStr, ok, m_comms, l) << std::endl;
                    return ok;
                }

				bool setEquipCallback(const std::string& what, void* funcPtr)
				{
					return m_comms->setEquipCallback(what, funcPtr);
				}
            };


			curi::settings::variableAccess m_variables;
			curi::settings::CBridgeClassesApi& m_bridge;

			std::string     m_accessID;
			std::string     m_driverID;
			std::string     m_configuration;
			std::string     m_FullLibName;
			std::string     m_libraryName;
			std::string     m_commsType;
			bool            m_isDefault;
			CURI_LONG       m_error;
			std::string     m_errorStr;
            bool            m_logComms;

			logAndLock* m_currentComms;


		public:
			communicationsEntry(curi::settings::variableAccess& variables, const std::string& eqAccessName, const std::string& configRef, const xml::communicationsSettings& commSettings, curi::settings::CBridgeClassesApi& bridgeApi);

			virtual ~communicationsEntry();

			const std::string& accessID(void) { return m_accessID; }
			inline curi::settings::variableAccess& variables(void) { return m_variables; }

			const std::string& libraryName(void) { return m_libraryName; }
			const std::string& fullLibraryName(void) { return m_FullLibName; }

			bool isDefault(void) { return m_isDefault; }

			bool unload_communications(void);
			bool load_communications(const std::string& containerID);
			bool showInformation(std::ostream& output, const std::string& indentor);

			inline bool commsLoaded(void) { return (m_currentComms == NULL ? false : true); }
			inline curi::plugins::comms* currentComms(void) { return m_currentComms; }

			bool setS(const std::string& token, const std::string& value);
			bool getS(const std::string& token, std::string& value);

			CURI_LONG getValue(const std::string& token, CURI_LONG value);
			std::string& getValue(const std::string& token, std::string& value);
			bool getSettingsList(std::vector<std::string>& settingList) { return m_variables.getVariableList(settingList); }
			bool setError(CURI_LONG ec, const std::string& es) { m_error = ec; m_errorStr = es; return true; }
			CURI_LONG& error(void) { return m_error; }
			std::string& errorStr(void)    { return m_errorStr; }

			// Same as above, but do not allow modification of entry.
			CURI_LONG errorCode(void) { return m_error; }
			const std::string& errorString(void) { return m_errorStr; }
			bool getList(const std::string& token, const std::string& whichList, std::vector<std::string>& listElements);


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
			inline curi::plugins::comms* comms(void) { return (m_defaultComms ? m_defaultComms->currentComms() : NULL); }
			inline curi::plugins::comms* comms(const std::string& whichComms) { 
				Str2Communications::iterator findComm = m_commsList.find(whichComms);
				if (findComm == m_commsList.end()) throw CMOS_CURI_exception();
				if (NULL == findComm->second) throw CMOS_CURI_exception(); 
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
			curi::settings::CBridgeClassesApi& m_bridge;

			std::string         m_accessID;
			std::string         m_configuration;
			std::string         m_xmlSettings;
			std::string         m_FullLibName;
			std::string         m_libraryName;
			bool                m_isMapping;
			CURI_LONG             m_error;
			std::string     m_errorStr;


			curi::plugins::equipment*     m_currentEquipment;

			const std::string m_EmptyStr;


		public:
			equipmentEntry(curi::settings::siteControl& ctrl, curi::settings::variableAccess& variables, const xml::equipmentSettings& eqSettings, curi::settings::CBridgeClassesApi& bridgeApi);
			equipmentEntry(curi::settings::siteControl& ctrl, curi::settings::variableAccess& variables, const xml::equipmentSettings& eqSettings, directCommAccess* dCommsList, curi::settings::CBridgeClassesApi& bridgeApi);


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
			bool clearComms(const std::string& commsAccessName);

			bool sitesSupported(CURI_LONG numberOfSites);
			CURI_LONG sitesSupported(void);
			CURI_LONG testerAsyncGroupSize(void);
			CURI_LONG testerSyncGroupSize(void);

			bool addVariable(const std::string& token, const std::string& value);

			bool getS(const std::string& token, std::string& value);
			bool setS(const std::string& token, const std::string& value);

			bool setL(const std::string& token, CURI_LONG value);
            bool getL(const std::string& token, CURI_LONG& value);

            bool setD(const std::string& token, double value);
            bool getD(const std::string& token, double& value);

            bool setB(const std::string& token, bool value);
            bool getB(const std::string& token, bool& value);

            bool setS(CURI_LONG site, const std::string& token, const std::string& value);
            bool getS(CURI_LONG site, const std::string& token, std::string& value);

            bool setL(CURI_LONG site, const std::string& token, CURI_LONG value);
            bool getL(CURI_LONG site, const std::string& token, CURI_LONG& value);

            bool setD(CURI_LONG site, const std::string& token, double value);
            bool getD(CURI_LONG site, const std::string& token, double& value);

            bool setB(CURI_LONG site, const std::string& token, bool value);
            bool getB(CURI_LONG site, const std::string& token, bool& value);

			bool curiRead(std::string& curiReply);
			bool curiRead(std::string& curiReply, std::string& commsAccessName);

			bool curiWrite(const std::string& curiCmd);
			bool curiWrite(const std::string& curiCmd, const std::string& commsAccessName);

			bool curiQuery(const std::string& curiCmd, std::string& curiReply);
			bool curiQuery(const std::string& curiCmd, std::string& curiReply, std::string& commsAccessName);

			bool directCommand(const std::string& command, CURI_LONG& curiReply);
			bool directCommand(const std::string& command, CURI_LONG& curiReply, std::string& commsAccessName);

			bool directCommand(const std::string& command, unsigned char& curiReply);
			bool directCommand(const std::string& command, unsigned char& curiReply, std::string& commsAccessName);

			bool directCommand(const std::string& command, std::string& curiReply);
			bool directCommand(const std::string& command, std::string& curiReply, std::string& commsAccessName);

			const std::string& communicationsSetting(const std::string& whichSetting, const std::string& setTo);
			const std::string& communicationsSetting(const std::string& whichSetting, const std::string& setTo, std::string& commsAccessName);

			bool setEquipCallback(const std::string& what, void* funcPtr);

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
			bool siteOffset(CURI_LONG site, CURI_LONG x, CURI_LONG y, CURI_LONG z);
			bool mapSiteCoOrds(CURI_LONG site, CURI_LONG x, CURI_LONG y, CURI_LONG z);
			bool mapSiteCoOrds(CURI_LONG x, CURI_LONG y, CURI_LONG z);
			bool getMapSiteCoOrds(CURI_LONG site, CURI_LONG& x, CURI_LONG& y, CURI_LONG& z);
			bool mapSiteOffsetTranslation(CURI_LONG x, CURI_LONG y, CURI_LONG z);
			bool useXmlLocationCode(const std::string& code);
            bool setAlarm(const std::string& alarmToken, const std::string& alarmValue, CURI_LONG alarmCode = 0,  bool criticalAlarm = false);
            bool clearAlarm(const std::string& alarmToken);
			bool getSettingsList(std::vector<std::string>& settingList) { return m_variables.getVariableList(settingList); }
			bool setError(CURI_LONG ec, const std::string& es) { m_error = ec; m_errorStr = es; return true; }
			CURI_LONG& error(void) { return m_error; }
			std::string& errorStr(void)    { return m_errorStr; }

			// Same as above, but do not allow modification of entry.
			CURI_LONG errorCode(void) { return m_error; }
			const std::string& errorString(void) { return m_errorStr; }
			bool setDeviceNumber(CURI_LONG site, CURI_LONG value);
			bool getDeviceNumber(CURI_LONG site, CURI_LONG& value);
			bool setRetestFlag(CURI_LONG site, bool value);
			bool getRetestFlag(CURI_LONG site, bool& value);

		private:
			void commonInit(const curi::settings::xml::equipmentSettings& eqSettings);

		public:
			bool triggerCommand(const std::string& command, const std::string& s_param1, const CURI_LONG l_param2, const bool b_param3);
			bool getList(const std::string& token, const std::string& whichList, std::vector<std::string>& listElements);
		};

		class invokeCommandEntry {
		private:
			communicationsEntry& m_commEntry;
			curi::settings::variableAccess& m_variables;
			curi::plugins::types::commsCommand m_commType;
			std::string m_directCmd;
			std::string m_replyTo;
			bool m_waitFor;
			CURI_LONG& m_error;
			std::string& m_errorStr;
			std::string m_containerID;


		public:
			invokeCommandEntry(const std::string& cid, communicationsEntry& commEntry, curi::settings::variableAccess& variables, CURI_LONG& errStat, std::string& errStr, const std::string& tie, const std::string& cmd, const std::string &dirCmd, bool mWait);
			virtual ~invokeCommandEntry();
			bool doCommand(const std::string& param);

			inline const std::string& directCmd(void) const { return m_directCmd; }
			inline const std::string& replyTo(void) const { return m_replyTo; }
			inline curi::plugins::types::commsCommand commType(void) const { return m_commType; }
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
			directCommAccessEntry(curi::settings::variableAccess& variables, const std::string& daAccessName, const std::string& configRef, const xml::communicationsSettings& commSettings, curi::settings::CBridgeClassesApi& bridgeApi)
				: communicationsEntry(variables, daAccessName, configRef, commSettings, bridgeApi)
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
			curi::settings::CBridgeClassesApi& m_bridge;
			std::string m_accessID;
			//curi::settings::variableAccess m_variables;
			Str2directCommAccessEnrty m_str2AccessEntry;
		public:
		    directCommAccess(curi::settings::variableAccess& variables, Str2CuriInvokeAccess& ivkList, const xml::directAccessSettings& daSettings, curi::settings::CBridgeClassesApi& bridgeApi);
		    directCommAccess(curi::settings::variableAccess& variables, Str2CuriInvokeAccess& ivkList, const xml::equipmentSettings& eqSettings, curi::settings::CBridgeClassesApi& bridgeApi);
			Str2directCommAccessEnrty& getList(void) { return m_str2AccessEntry; }
		    virtual ~directCommAccess();
		};

		typedef std::map<std::string, equipmentEntry *, std::less<std::string> > Str2CuriEquipment;
		typedef std::map<std::string, directCommAccess *, std::less<std::string> > Str2CuriDirectAccess;


		class masterSettings {
		private:
			curi::settings::siteControl& m_siteControl;
			curi::settings::variableAccess m_variables;
			curi::settings::CBridgeClassesApi& m_bridge;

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
			masterSettings(curi::settings::siteControl& ctrl, curi::settings::variableAccess& variables, curi::settings::CBridgeClassesApi& bApi);
			virtual ~masterSettings();

			bool scan_settings_file(void);
			bool set_config_file(const std::string& configFile, const std::string& docHeader = "CURI_CONF") { m_configFile = configFile; m_docHeader = docHeader; return true; }
			bool get_equipment_list( std::vector<std::string> &equipList, bool rescan = false);

			bool isEquipment(const std::string &eq) { return ( m_curiEquipmentList.find(eq) == m_curiEquipmentList.end() ? false : true); }

			bool equipment_loaded(void) { if (NULL == m_currentEquipment) return false; try { return m_currentEquipment->equipmentLoaded(); } catch (...) { return false; } }
			bool unload_equipment(void);
			bool load_equipment(void);
			bool load_equipment(const std::string& equipID);

			const std::string&  getEquipmentLibraryName(const std::string& whichIF);
			const std::string&  getCommunicationsLibraryName(const std::string& whichIF);


			equipmentEntry* getEquipment(void) { return m_currentEquipment; }

			const std::string& accessName(void);
			bool commInvoke(const std::vector<std::string>& command, const std::string& param);
			bool equipInvoke(const std::vector<std::string>& command, const std::string& param, bool onCurrentEquip = false);

			bool showInformation(std::ostream& output, const std::string& indentor);
			bool showWhichCuriFile(std::ostream& output);
			bool showInformation(std::ostream& output, const std::string& indentor, const std::string& Equipment);			
			bool showAllVariables(std::ostream& output, const std::string& indentor);
			const std::string& defaultEquipmentName(void);
			curi::settings::variableAccess& getVariableReference(curi::settings::variableAccess& defaultVars, const std::string& token, const std::vector<std::string>& searchTree, const std::string& subToken, bool &isNewToken);

		};
//};
	};  // End Namespace settings
};  // End Namespace curi

#endif // _CURI_EQUIPMENT_CONTROLLER_HEADER_INCLUDED_

