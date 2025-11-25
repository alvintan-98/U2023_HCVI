/*!
 * \file cmos_curi_equipment.h
 *
 * \copyright 2003-2006 Credence Systems Corporation
 *
 */

#ifndef __CMOS_CURI_EQUIPMENT_INTERFACE_CLASS__

#if (defined(WIN32) || defined(_WINDOWS))
#define CMOS_CURI_REGISTER_EQUIPMENT extern "C" curi::plugins::equipment * CALLBACK
#define CMOS_CURI_CLEAR_EQUIPMENT extern "C" bool CALLBACK
#else
#define CMOS_CURI_REGISTER_EQUIPMENT extern "C" curi::plugins::equipment *
#define CMOS_CURI_CLEAR_EQUIPMENT extern "C" bool
#endif

namespace curi {
    class LoggerBase; // forward declare for use in equipment constructor

    namespace plugins {

        class CMOS_CURI_API equipment_controller {
        public:
            equipment_controller();
            virtual ~equipment_controller();

            /// Clear all buffers for communciation protocols associated with a particular equipment interface.
            virtual bool clearAllComms(void) = 0;
            /// Clear the buffers associated with the named communications protocol.
            virtual bool clearComms(const std::string& commsAccessName) = 0;


            /// Set the number of sites supported by the equipment.
            virtual bool sitesSupported(CURI_LONG numberOfSites) = 0;
            /// Get the number of sites supported by the equipment.
            virtual CURI_LONG sitesSupported(void) = 0;

            /// Get the number of asynchronous groups supported by the Tester OS
            virtual CURI_LONG testerAsyncGroupSize(void) = 0;
            /// Get the number of synchronous groups supported by the Tester OS, Each async group contains this number of sync groups.
            virtual CURI_LONG testerSyncGroupSize(void) = 0;

            /// Create a token container to allow data to be passed from Equipment to Tester with get/set functions
            virtual bool addVariable(const std::string& token, const std::string& value) = 0;

            /// Set the string value associated with token.
            virtual bool setS(const std::string& token, const std::string& value) = 0;
            /// Get the string value associated with token. Return false if token does not exist.
            virtual bool getS(const std::string& token, std::string& value) = 0;

            /// Set the CURI_LONG value associated with token.
            virtual bool setL(const std::string& token, CURI_LONG value) = 0;
            /// Get the CURI_LONG value associated with token. Return false if token does not exist.
            virtual bool getL(const std::string& token, CURI_LONG& value) = 0;

            /// Set the floating point value associated with token.
            virtual bool setD(const std::string& token, double value) = 0;
            /// Get the floating point value associated with token. Return false if token does not exist.
            virtual bool getD(const std::string& token, double& value) = 0;

            /// Set the boolean value associated with token.
            virtual bool setB(const std::string& token, bool value) = 0;
            /// Get the boolean value associated with token. Return false if token does not exist.
            virtual bool getB(const std::string& token, bool& value) = 0;

            /// Perform a read operation on the default communications protocol layer.
            virtual bool curiRead(std::string& curiReply) = 0;
            /// Perform a read operation on the named communications protocol layer.
            virtual bool curiRead(std::string& curiReply, std::string& commsAccessName) = 0;

            /// Perform a write operation on the default communications protocol layer.
            virtual bool curiWrite(const std::string& curiCmd) = 0;
            /// Perform a write operation on the named communications protocol layer.
            virtual bool curiWrite(const std::string& curiCmd, const std::string& commsAccessName) = 0;

            /// Perform a query operation on the default communications protocol layer.
            virtual bool curiQuery(const std::string& curiCmd, std::string& curiReply) = 0;
            /// Perform a query operation on the named communications protocol layer.
            virtual bool curiQuery(const std::string& curiCmd, std::string& curiReply, std::string& commsAccessName) = 0;

            /// Perform a direct command operation on the default communications protocol layer.
            virtual bool directCommand(const std::string& command, CURI_LONG& curiReply) = 0;
            /// Perform a direct command operation on the named communications protocol layer.
            virtual bool directCommand(const std::string& command, CURI_LONG& curiReply, std::string& commsAccessName) = 0;

            /// Perform a direct command operation on the default communications protocol layer.
            virtual bool directCommand(const std::string& command, unsigned char& curiReply) = 0;
            /// Perform a direct command operation on the named communications protocol layer.
            virtual bool directCommand(const std::string& command, unsigned char& curiReply, std::string& commsAccessName) = 0;

            /// Perform a direct command operation on the default communications protocol layer.
            virtual bool directCommand(const std::string& command, std::string& curiReply) = 0;
            /// Perform a direct command operation on the named communications protocol layer.
            virtual bool directCommand(const std::string& command, std::string& curiReply, std::string& commsAccessName) = 0;

            /// Pass a setting to the default communications protocol layer.
            virtual const std::string& communicationsSetting(const std::string& whichSetting, const std::string& setTo) = 0;
            /// Pass a setting to the named communications protocol layer.
            virtual const std::string& communicationsSetting(const std::string& whichSetting, const std::string& setTo, std::string& commsAccessName) = 0;

            /// Return True if the equipment is mapping equipment, this can be set in the configuration file.
            virtual bool isMapping(void) = 0;
            /// Set the equipment as mapping equipment, override other settings.
            virtual bool isMapping(bool b) = 0;
            /// Set the size of the map in micro meters.
            virtual bool setMapSize_uM(double mapSize) = 0;
            /// Set the size of the die in micro meters.
            virtual bool mapDieSize(double xSize, double ySize, double zSize = 0.0) = 0;

            /// Set the origin of the map in degrees with respect to the standard cartesian plane.
            virtual bool mapOriginPosition(double originPosition) = 0;
            /// Set the flat of the map in degrees with respect to the standard cartesian plane.
            virtual bool mapFlatPosition(double rotation) = 0;

            /// Set the offset of a die for a site with respect to the first die site.
            virtual bool siteOffset(CURI_LONG site, CURI_LONG x, CURI_LONG y, CURI_LONG z = 0) = 0;

            /// Set the real coordinates of the first die site under test. All other sites are updated by siteOffset references.
            virtual bool mapSiteCoOrds(CURI_LONG x, CURI_LONG y, CURI_LONG z = 0) = 0;

            /// Set the real coordinates of the n-th die site under test. All other sites are updated by siteOffset references.
            virtual bool mapSiteCoOrds(CURI_LONG site, CURI_LONG x, CURI_LONG y, CURI_LONG z) = 0;

            /// Get the site coordinates of a device under test.
            virtual bool getMapSiteCoOrds(CURI_LONG site, CURI_LONG& x, CURI_LONG& y, CURI_LONG& z) = 0;

            /// Set the global translation for all site offset coordinates.
            virtual bool mapSiteOffsetTranslation(CURI_LONG x, CURI_LONG y, CURI_LONG z) = 0;

            /// Use a location code specified in an xml file to build the site offset table.
            virtual bool useXmlLocationCode(const std::string& code) = 0;

            /// Inform CURI of an alarm condition.
            virtual bool setAlarm(const std::string& alarmToken, const std::string& alarmValue, CURI_LONG alarmCode = 0,  bool criticalAlarm = false) = 0;
            /// Inform CURI that the alarm condition has ended.
            virtual bool clearAlarm(const std::string& alarmToken) = 0;
			virtual bool getSettingsList(std::vector<std::string>& settingList) = 0;
			virtual bool setError(CURI_LONG ec, const std::string& es) = 0;
			virtual CURI_LONG errorCode(void) = 0;
			virtual const std::string& errorString(void) = 0;
			virtual bool setDeviceNumber(CURI_LONG site, CURI_LONG value) = 0;
			virtual bool getDeviceNumber(CURI_LONG site, CURI_LONG& value) = 0;
			virtual bool setRetestFlag(CURI_LONG site, bool value) = 0;
			virtual bool getRetestFlag(CURI_LONG site, bool& value) = 0;

            virtual bool setS(CURI_LONG site, const std::string& token, const std::string& value) = 0;
            virtual bool getS(CURI_LONG site, const std::string& token, std::string& value) = 0;

            virtual bool setL(CURI_LONG site, const std::string& token, CURI_LONG value) = 0;
            virtual bool getL(CURI_LONG site, const std::string& token, CURI_LONG& value) = 0;

            virtual bool setD(CURI_LONG site, const std::string& token, double value) = 0;
            virtual bool getD(CURI_LONG site, const std::string& token, double& value) = 0;

            virtual bool setB(CURI_LONG site, const std::string& token, bool value) = 0;
            virtual bool getB(CURI_LONG site, const std::string& token, bool& value) = 0;

			virtual bool triggerCommand(const std::string& command, const std::string& s_param1="", const CURI_LONG l_param2=0, const bool b_param3=false) = 0;
			virtual bool getList(const std::string& token, const std::string& whichList, std::vector<std::string>& listElements) = 0;

			virtual bool setEquipCallback(const std::string& what, void* funcPtr) = 0;
            virtual bool sendCuriMessage(const std::string &messageType, const std::string &message) = 0;
            virtual int sendCuriQuestion(const std::string &message) = 0;
            virtual bool setCommunicationSettings(const std::string& which, const std::string& val) { return false; };
	    
            /// Set Equipment Model Name
            virtual bool equipmentModel(const std::string eModel) = 0;
            virtual bool getEquipmentModel(std::string& eModel) = 0;
            /// Set Equipment Chuck temperature.
            virtual bool chuckTemperature(int32_t cTemp) = 0;
            /// Set the number of the die.
            virtual bool mapNumDie(int32_t xNum,int32_t yNum) = 0;
            /// Set SubstrateType Wafer/Tray/Strip
            virtual bool mapSubstrateType(SUBSTRATE_TYPE subStrateType) = 0;
            /// Set X/Y Center
            virtual bool mapXYCenter(int32_t xCenter,int32_t yCenter) = 0;
            /// Set Wafer Name
            virtual bool waferName(const std::string wName) = 0;
            /// set preset XY
            virtual bool mapXYPreset(int32_t presetX, int32_t presetY) = 0;
            /// Set Machine Number
            virtual bool machineNumber(const std::string mNumber) = 0;
            /// set XY Reference / Coords
            virtual bool mapXYReference(int32_t xReference, int32_t yReference) = 0;
            /// Set Over Drive
            virtual bool overDrive(int32_t oDrive) = 0;
            /// Set Edge Correction
            virtual bool edgeCorrection(const std::string eCorrection) = 0;
            /// Set Consecutive Fail Mode
            virtual bool consecutiveFailMode(const std::string cFailMode) = 0;
            /// Set Consecutive Fail Count
            virtual bool consecutiveFailCount(int32_t cFailCount) = 0;
            /// Set Consecutive Fail Skip
            virtual bool consecutiveFailSkip(int32_t cFailSkip) = 0;
            /// Set Handler ID    
            virtual bool handlerID(const std::string hID) = 0;
            /// set Cassette and slot number
            virtual bool cassetteSlotNumber(int32_t cassette, int32_t slot) = 0;
            /// Set Number of Wafers
            virtual bool numWafers(int32_t nWafers) = 0;
            /// Set Device ID    
            virtual bool deviceID(const std::string dID) = 0;

            virtual bool parseScribeAutoScan(std::vector<std::string> listElements, std::string reply, std::string& l_lotID, std::string& l_wafID, std::string& l_checkSum) = 0;

            std::string number2HexStr(int32_t number);
        };

        class BarcodeHelper;

        class CMOS_CURI_API equipment {
        private:
            std::string tmpLotID, tmpMapID, tmpSubLotID;
            int32_t tmpLotNum, tmpMapNum, tmpSubLotNum;
            std::string m_driverID;
            std::string m_driverRevision;
            int m_SoftErrorBin;
            int m_HardErrorBin;
            curi::plugins::equipment_controller& m_ctrl;
            LoggerBase &m_loggerRef;

        public:
            /// Create a new equipment derived class, eCtrl gives the class access to CURI functions
            equipment(equipment_controller& eCtrl, BarcodeHelper *barcodeHelper = 0, curi::LoggerBase *logger = 0);
            virtual ~equipment();

            /// Access reference to CURI functions and features.
            inline curi::plugins::equipment_controller& ctrl(void) { return m_ctrl; }

            /// Set a free form string to identify the Equipment.
            inline const std::string& driverID(const std::string& dID) { m_driverID = dID; return m_driverID; }
            /// Get the free form string that identifies the Equipment
            inline const std::string& driverID(void)            { return m_driverID; }

            ///  Set a free form string to identify the revision of the Equipment
            inline const std::string& driverRevision(const std::string& drID) { m_driverRevision = drID; return m_driverRevision; }
            /// Get the free form string that identifies the revision of the Equipment
            inline const std::string& driverRevision(void)            { return m_driverRevision; }

            /// Overload to set equipment specific information at the lot start event.
            virtual bool onLotStart(std::string& lotID, CURI_LONG& lotNumber);
            /// Overload to set equipment specific information at the sublot start event.
            virtual bool onSubLotStart(std::string& subLotID, CURI_LONG& subLotNumber);
            /// Overload to set equipment specific information at the map start event.
            virtual bool onMapStart(std::string& mapID, CURI_LONG& mapNumber);

            /// Overload to set equipment specific information at the lot end event.
            virtual bool onLotEnd(const std::string& ID, CURI_LONG num);
            /// Overload to set equipment specific information at the sublot end event.
            virtual bool onSubLotEnd(const std::string& ID, CURI_LONG num);
            /// Overload to set equipment specific information at the map end event.
            virtual bool onMapEnd(const std::string& ID, CURI_LONG num);

			/// Allow the equipment to know when testing has begun.
            virtual bool onTestingSites(const i2iMap &activeDuts);

            /// Set the hard/category and soft bin to use in the event of an unknown bin condition (eg. system error)
            inline void setErrorBins(int sBin, int hBin) { m_SoftErrorBin = sBin; m_HardErrorBin = hBin; }
            /// Get the bin number currently set as the error soft bin.
            inline int getSoftErrorBin(void) {return m_SoftErrorBin; }
            /// Get the bin number currently set as the error hard/category bin.
            inline int getHardErrorBin(void) {return m_HardErrorBin; }

            /// Overload to set equipment specific information when "init" is invoked.
            virtual bool InitEquipment(void);
            /// Overload to clean up equipment specific information at the shutdown class event.
            virtual bool ShutdownEquipment(void);
            virtual bool unloading(void);
            /// Overload to set equipment specific information when "start" is invoked.
            virtual bool StartAutoTest(void);
            /// Overload for mapping equipment to retrieve the site coordinates at start of device test
            virtual bool getFirstSiteCoOrdinates(CURI_LONG& x, CURI_LONG& y, CURI_LONG& z);
            /// Overload for auto test or directed test indexing.
            virtual bool index(bool passIndex);
            /// Overload for directed test indexing.
            virtual bool indexTo(CURI_LONG X, CURI_LONG Y, CURI_LONG Z);

            /// Overload to handle alarm conditions.
            virtual bool onAlarm(const std::string& alarmToken, const std::string& strParam, CURI_LONG longParam = 0, bool critical_alarm = false);
            /// Overload for clear equipment alarm conditions.
            virtual bool clearAlarm(const std::string& alarmToken);


            /// Polling function to retrieve current equipment status.
            virtual bool queryForEvent(InterfaceControlEvent & evt);

			/// Polling function to retrieve sites ready to test, required.
            virtual bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt) = 0;
            /// Implementation of end test binning, required.
			virtual bool BinOut(const binInfoArray& binMap) = 0;

			// Execute a string referenced command and place the result in the runtime variable "<equipment>:onEquipment:<command>"
			virtual bool onEquipment(const std::string& command, const std::string& param, std::string& reply);

        protected:
            /// Get the curi::plugins::BarcodeHelper for this equipment (see \ref barcodeHelperAPIs and \ref curiBarcode)
            BarcodeHelper &getBarcodeHelper();
            friend class BarcodeHelper;

        };

    }; // End of namespace plugins
}; // End of namespace curi

#define __CMOS_CURI_EQUIPMENT_INTERFACE_CLASS__
#endif // __CMOS_CURI_EQUIPMENT_INTERFACE_CLASS__

