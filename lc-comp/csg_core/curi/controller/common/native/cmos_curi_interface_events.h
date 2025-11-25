#ifndef __CMOS_CURI_INTERFACE_EVENTS_HEADER_INCLUDED__

#if __x86_64__
typedef int32_t FA_LONG;
typedef uint32_t FA_ULONG;
#else
typedef long FA_LONG;
typedef unsigned long FA_ULONG;
#endif


namespace isg {
	namespace platform_interface {
		class CMOS_CURI_API events {
		public:
			events();
			virtual ~events();
            /*! \defgroup CURIUserModule CURI User Module
                \ingroup TalkViaCURI
                \{
                
            \par About CURI User Modules
                    
            A CURI User Module is a library loaded into CURI that contains user code written to be
            called at specific CURI events. This allows for the customization of behavior in a factory
            automation environment. The event-driven callbacks listed here are in addition to the 
            @ref CURIUserAccess "CURI User Access Routines".

            The APIs defined are all virtual. Users should only implement the callbacks required. 
            
            \anchor EventEnable
            \par Event Enable
            Certain routines require an explicit invoke "event enable". For example, from the Unison faModule,
            \code
            cCtrl.invoke("enable event",  "group|state change|poll|on_command|user_errors|validate equipment name|alarms|log communications");
            \endcode
                    
            The event names are case-insensitive.
            <table>
               <tr><th>Event Enable</th><th>Required for Callback Routine</th></tr>
               <tr><td>DEVICE</td><td>deviceStart(), deviceEnd()</td></tr>
               <tr><td>GROUP</td><td>syncGroupStart(), syncGroupEnd()</td></tr>
               <tr><td>STATE CHANGE</td><td>stateChange()</td></tr>
               <tr><td>POLL</td><td>onPoll(), for Unison faproc only</td></tr>
               <tr><td>ON_COMMAND</td><td>onCommand()</td></tr>
               <tr><td>USER_ERRORS</td><td>onUserError()</td></tr>
               <tr><td>VALIDATE EQUIPMENT NAME</td><td>validateEquipmentName()</td></tr>
               <tr><td>ALARMS</td><td>onAlarm()</td></tr>
               <tr><td>LOG COMMUNICATIONS</td><td>onLogCommunications()</td></tr>
            </table>
            
            The event enables can be enabled or disabled at any time, they are continuously checked 
            during run time. However to be able to validate equipment names, the 
            enable for "VALIDATE EQUIPMENT NAME" should be in the user module constructor as there 
            may be no callback until the equipment or robot is loaded.

            */

			// Callback functions, if they exist:

			/// Equipment status change is called when an interface is loaded or unloaded, as
			/// indicated by the loadStatus parameter.
            /// \param[in] equipmentID Name of Equipment connected.
            /// \param[in] loadStatus true = loaded, false = unloaded.
			/// \param[in] mappingEquipment will indicate if xy data is available or not.
			/// \param[in] startTime is the time when the equipment is loaded.
			/// \param[in] runTime If loadstatus is false it is the time the equipment was active, if loadstatus is true it is the time since last unload or CURI start..
            /// \return true for good status
            ///
			/// This function is called at connect time to the CURI interface even if no equipment is selected
			/// If no equipment is selected, equipmentID will be a zero length string "". All non-equipment variables will still be available
			/// for query at this time.
			virtual bool equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);

			// For these functions, pass the reference to the ID so changes can be made to the value if needed.
            
            /// Called upon a start of lot.
            /// \param[in] lotID Name of the lot. The name is passed by reference so changes can be made to the value if needed.
			/// \param[in] startTime is the real time the lot started. 
            /// \param[in] runTime is the time from starting autoTest to the lot start condition.
            /// \return true for good status
            /// See \ref curiEventOrder "CURI Event Order".
			virtual bool lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);

            /// Called upon a start of a sublot.
            /// \param[in] subLotID Name of the sublot. The name is passed by reference so changes can be made to the value if needed.
			/// \param[in] startTime is the real time the sublot started.
            /// \param[in] runTime is the time from starting:
			/// either the lot or if there was a previous sublot, then end of the previous sublot to the start subLot condition.
            /// \return true for good status
            /// See \ref curiEventOrder "CURI Event Order".
			virtual bool subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
            
            /// Called upon a start of a map, such as a wafer prober wafer, or the x,y map on certain handlers.
            /// \param[in] mapID Name of the wafer or map, as set by the probing robot. The name is passed by reference so changes can be made to the value if needed.
            /// \param[in] mapNumber Number of the wafer or map, as set by the probing robot.
			/// \param[in] startTime is the real time the map started.
            /// \param[in] runTime is the time from starting:
			/// either the map or if there was a previous map, otherwise it is from end of the previous map to the start map condition.
            /// \return true for good status
            /// See \ref curiEventOrder "CURI Event Order".
			virtual bool mapStart(std::string &mapID, CURI_LONG &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);

  			// virtual bool device functions....
			// For these functions, pass the direct IDs, changes cannot be made at this stage in the flow.
            
            /// Called upon reaching the end of a map, such as a wafer prober wafer, or the x,y map on certain handlers.
            /// \param[in] mapID Name of the wafer or map, as set by the probing robot. Changes cannot be made to the name at this stage in the flow.
            /// \param[in] mapNumber Number of the wafer or map, as set by the probing robot.
			/// \param[in] endTime is the real time the map ended.
            /// \param[in] runTime is the time taken to run all tests in the map.
            /// \return true for good status
            /// See \ref curiEventOrder "CURI Event Order".
			virtual bool mapEnd(const std::string &mapID, const CURI_LONG mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime); // cannot reset name at end, only before end of map.
            
            /// Called upon reaching the end of a sublot.
            /// \param[in] subLotID Name of the sublot. Changes cannot be made to the name at this stage in the flow.
			/// \param[in] endTime is the real time the sublot ended.
            /// \param[in] runTime is the time taken to run all tests in the subLot
            /// \return true for good status
            /// See \ref curiEventOrder "CURI Event Order".
			virtual bool subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime); // cannot reset name at end, only before end of subLot.
            
            /// Called upon reaching the end of a lot.
            /// \param[in] lotID Name of the lot. Changes cannot be made to the name at this stage in the flow.
			/// \param[in] endTime is the real time the lot ended.
            /// \param[in] runTime is the time taken to run all tests in the lot.
            /// \return true for good status
            /// See \ref curiEventOrder "CURI Event Order".
			virtual bool lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime); // cannot reset name at end, only before end of Lot.

            /// Called upon start, for each device. On a multisite test, it is called individually for the 
            /// devices at each enabled site. Calls to this routine require the "device" event be enabled,
            /// see @ref EventEnable "Event Enable".
            /// \param[in] site The device site number.
			/// \param[out] deviceNumber The device number can be set in this function, if not set, an internal counter will be used.
            /// \param[in] isMap Set true for a mapping device such as a wafer prober.
            /// \param[in] currentMapInfo returns the current map info for the device.
            /// \param[in] isRetest This is set true if the device is a retest.
            /// \param[in] startTime Timestamp for when test execution started.
            /// \param[in] runTime Time duration since the last device end.
            /// \return true for good status
            ///
            /// \anchor curiEventOrder
            /// \par Event Order
            /// Events within a lot are called in this order:
            /// -# lotStart()
            /// -# subLotStart()
            /// -# mapStart()
            /// -# modifySitesReady()
            /// -# syncGroupStart()
            /// -# deviceStart()
            /// -# deviceEnd()
            /// -# syncGroupEnd()
            /// -# mapEnd()
            /// -# subLotEnd()
            /// -# lotEnd()<br>
            /// These are all driven by CURI, except for deviceEnd(), which
            /// comes from the tester.
			virtual bool deviceStart(CURI_LONG site, CURI_LONG &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
            
            /// Called upon end of test, for each device. On a multisite test, it is called individually for the 
            /// devices at each enabled site. Calls to this routine require the "device" event be enabled,
            /// see @ref EventEnable "Event Enable".
			/// \param[in] deviceNumber deviceNumber of -1 indicates the site was not tested, but is being binned. See modifySitesReady().
            /// \param[in] currentBinInfo Bin info for the device.
            /// \param[in] isMap Set true for a mapping device such as a wafer prober.
            /// \param[in] currentMapInfo returns the current map info for the device.
            /// \param[in] endTime Timestamp for when test execution ended.
            /// \param[in] runTime Duration since deviceStart().
            /// \return true for good status
            /// See \ref curiEventOrder "CURI Event Order".
			virtual bool deviceEnd(CURI_LONG deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);

			/// Called after index and before return to getSitesReady().
            /// It can be used for skip testing.
            /// \param[in] siteReadyList List of sites ready to test.
            /// \param[out] testDut Corresponding list of booleans to enable the site or not.
            /// \param[out] binDut Corresponding list of booleans to bin a device not being tested.
            /// \return true for good status
			/// \note If testDut is false, binDut will be checked to see if the part should be set to
			/// a particular bin such as skip bin. If binDut is true, deviceEnd() for the site will be called with
			/// deviceNumber of -1.
            /// See \ref curiEventOrder "CURI Event Order".
			virtual bool modifySitesReady(const std::vector<CURI_LONG> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut);

            /// Called upon start, for each test program run.
            /// A group is considered to be a set of sites acted upon all at once in a single touch-down, as is
            /// common for a multisite test program. On a multisite test, this routine is called once for the 
            /// whole set of devices at all enabled sites. It is called before the individual deviceStart(). Calls to this routine require the "group" event be enabled,
            /// see @ref EventEnable "Event Enable".
            /// \param[in] syncSites List of sites ready to test.
            /// \param[in] markTime Timestamp for when test for this group started.
            /// \param[in] runTime  Time duration since the last group end.
            /// \return true for good status
            /// See \ref curiEventOrder "CURI Event Order".
			virtual bool syncGroupStart(const std::vector<CURI_LONG> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime);

            /// Called upon test program done, for each test program run.
            /// A group is considered to be a set of sites acted upon all at once in a single touch-down, as is
            /// common for a multisite test program. On a multisite test, this routine is called once for the 
            /// whole set of devices at all enabled sites. It is called after the individual deviceEnd(). Calls to this routine require the "group" event be enabled,
            /// see @ref EventEnable "Event Enable".
            /// \param[in] syncSites List of sites tested.
            /// \param[in] markTime Timestamp for when this group completed test.
            /// \param[in] runTime Time duration since syncGroupStart().
            /// \return true for good status
            /// See \ref curiEventOrder "CURI Event Order".
			virtual bool syncGroupEnd(const std::vector<CURI_LONG> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime);

            /// Called if an alarm occurs in the CURI, the CURI robot, or the tester.
            /// Calls to this routine require the "alarm" event be enabled,
            /// see @ref EventEnable "Event Enable".
            /// \param[in] system_alarm False if the alarm came from the equipment, otherwise true.
            /// \param[in] critical_alarm A critical alarm (true) will halt production, a false indicates a warning, production may continue.
            /// \param[in] alarmReference Name of the alarm. The alarm reference is what is used by CURI to find or track the alarm and set or clear it.
            /// \param[in] alarmStr Description of the alarm, for the user to set as they wish.
            /// \param[in] alarmID Alarm identifier number, for the user to set as they wish.
            /// \param[out] alarmReply Information that is processed and/or passed to the object 
            /// that started the alarm. The valid alarmReply strings are
            ///     - "clear" - Clears the alarm.
            ///     - "ignore" - mark the alarm non-critical.
            /// All non-"clear" responses will also be passed to the object that triggered the alarm
            /// \param[in] alarmTime Timestamp when the alarm occurred.
            /// \return true for good status
			virtual bool onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmReference, const std::string& alarmStr, CURI_LONG alarmID, std::string& alarmReply, const _TIMEVAL_ &alarmTime);

            /// Called whenever an alarm needs to be cleared.
            /// This is user code in which the user attempts to clear the named alarm.
            /// \param[in] alarmReference Name of the alarm. The alarm reference is what is used by CURI to find or track the alarm and set or clear it.
            /// \return true for good status
            virtual bool clearAlarm(const std::string& alarmReference);

            /// This function is called when CURI variables get updated. It is unrelated to
            /// the tester device datalog.
            /// \param[in] site -1 means global for all sites, otherwise this is the site number.
            /// \param[in] token The CURI variable name.
            /// \param[in] value The CURI variable value.
            /// \param[in] newToken Set true if this variable is being created.
            /// \return true for good status
			virtual bool datalogUpdate(const CURI_LONG site, const std::string &token, const std::string &value, bool newToken = false);

			/// This function will only be called if the named condition is false, meaning normal
			/// flow is being interrupted.
			/// This function is a safe location to direct a robot to perform an action.
            /// \param[in] condition Condition name, one of "AutoUnloadMap", "AutoEndLot", or "AutoIndexDUT"
			/// \return The return status of this function affects how the robot will continue,<br>
			/// true : Do default action (i.e. index, unload wafer etc).<br>
			/// false : Do no action, assume callback did the required step.
            ///
			/// The following onRobotCondition() will be called if one of the following variables have been set
			/// for the active equipment:
			/// - set("AutoUnloadMap", "true");
			/// - set("AutoEndLot", "true");
			/// - set("AutoIndexDUT", "true");
			///
			/// To set for an inactive equipment, in the equipment list.
			/// - set("<equipment name>:AutoUnloadMap", "true");
			/// - set("<equipment name>:AutoEndLot", "true");
			/// - set("<equipment name>:AutoIndexDUT", "true");
			///
			/// \note This switch is case sensitive.
			///
			/// The condition will always be case sensitive as listed above without equipment name,
			/// e.g., condition = "AutoIndexDUT" when the dut index condition is being interrupted
			/// with "AutoIndexDUT" = "false".
			/// This allows (condition.compare("AutoIndexDUT") == 0) to function easily without the
			/// need to perform a case transform.
			virtual bool onRobotCondition(const std::string& condition);
                        
			/// This function will be called upon a tester OS state change. It is only valid for the
            /// Unison and enVision tester operating systems.
            /// This function is called upon the occurrence of tester state notifications.
            /// Calls to this routine require the "state change" event be enabled,
            /// see @ref EventEnable "Event Enable".
            /// \param[in] stateStr Name of the state that is changing.
            /// \param[in] stateInfo Description of the state change.
            /// \param[in] stateChanged Set true if the new state is different from the prior state.
            /// \param[in] stateMajorKey Major enumeration of the state that is changing. See the EVX_STATE enumeration in $LTXHOME/include/evxa/EVX_Types.hxx.
            /// \param[in] stateMinorKey For each of the possible major states, there is an enumeration of minor state changes. See the sub-state enumerations for each EVX_STATE in EVX_Types.hxx.
            /// \param[in] markTime Timestamp for when this change occurred.
            /// \param[in] runTime Time duration since the last state change.
            /// \return true for good status
            /// \note Only program the stateChange for the MajorKey and MinorKey
            /// events that are required, do not try to program for them all.
            /// \par Example:
            /// \code
            /// switch (stateMajorKey) {
            ///     case EVX_PROGRAM_CHANGE:
            ///         {
            /// 	switch (stateMinorKey) {
            ///             	case EVX_PROGRAM_LOADED:  handleProgramLoaded();   break;
            ///             	case EVX_PROGRAM_BEGIN_CALIBRATION:  handleBeforeCalibration();   break;
            ///             	case EVX_PROGRAM_CALIBRATING_DONE:  handleAfterCalibration();   break;
            ///             	case EVX_PROGRAM_ROBOT_CHANGE:  handleRobotChange();  break;
            ///             	case EVX_PROGRAM_RESET: handleProgramReset(stateInfo);   break;	    
            ///             	default:   break;
            ///             }
            ///         }
            /// 	break;
            /// 	case  EVX_WAFER_CHANGE:  //fprintf(stderr, "EVX_WAFER_CHANGE state %ld\n", stateMinorKey);   break;
            ///     	default:    break;
            ///     }
            /// \endcode 
            /// \note ProgramControl allows only one call at a time per 
            /// process. During state changes EVX_PROGRAM_BEGIN_CALIBRATION, 
            /// EVX_PROGRAM_CALIBRATING_DONE, EVX_PROGRAM_LOADED, and 
            /// EVX_PROGRAM_ROBOT_CHANGE, faproc is using ProgramControl. 
            /// Attempts to perform faModule activity based on these state 
            /// changes may cause the actions performed to be in the order 
            /// faproc first and then faModule.
            ///         
            /// \note The minor key EVX_PROGRAM_READY can occur multiple 
            /// times during the load of a program. During program load it 
            /// can occur when the tester is busy, which will block the 
            /// execution of ProgramControl commands issued from the faModule.
			virtual bool stateChange(const std::string& stateStr, const std::string& stateInfo, bool stateChanged, CURI_LONG stateMajorKey,CURI_LONG stateMinorKey, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);
            
            /// This routine is called when a timed event created with the CURI createPoll() occurs.
            /// Calls to this routine require the "poll" event be enabled,
            /// see @ref EventEnable "Event Enable".
            /// \param[in] pollReference Name of the timed event created using createPoll(), used by CURI to refer to this poll.
            /// \param[in] pollStr User-defined description of the timed event.
            /// \param[in] pollID User-defined numeric identifier for the timed event.
            /// \param[out] pollReply Reply string as created by createPoll.
            /// \param[in] markTime Timestamp for when this change occurred.
            /// \param[in] runTime Actual time duration since the poll was started.
            /// \return 
            ///     - If true, it tells the poll to re-arm, meaning another time period will begin, and onPoll will be called again
            ///     - If false the poll does not re-arm.
            /// To restart an existing poll, call invoke("start poll", pollReference).
			virtual bool onPoll(const std::string& pollReference, const std::string& pollStr, CURI_LONG pollID, std::string& pollReply, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);
            
            /// This routine is called when a command is sent from the tester operating process or from the Equipment.
            /// It is triggered by a call to hookCommand(), or
            /// Unison EVXA faprocSendCommand(), and equipment can trigger it with 
            /// triggerCommand().<br>
            /// Calls to this routine require the "on_command" event be enabled,
            /// see @ref EventEnable "Event Enable".
            /// \param[in] command Command string.
            /// \param[in] param1 Command string parameter.
            /// \param[in] param2 Command parameter, CURI_LONG.
            /// \param[in] param3 Command parameter, bool.
            /// \param[in] markTime Timestamp for when this command occurred.
            /// \param[in] runTime Time duration
            /// \return true for good status
            ///
            /// This allows the passing of a command with arbitrary string, CURI_LONG, and/or bool parameters as required.
            /// The user can parse these as required and perform appropriate activities accordingly.
			virtual bool onCommand(const std::string& command, const std::string& param1, CURI_ULONG param2, bool param3, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);
            
            
            /// This routine is called when an error occurs in the user module code, such as from the tester.
            /// This routine is supported for the Unison faproc only. It ties into the same stream as the Unison errorTool.
            /// \param[in] errorKey Error identifying number.
            /// \param[in] errMsg Error message string.
            /// \param[in] code Severity level number.
            /// \param[in] codeStr String for the severity level.
            /// \param[in] options List of user available responses for responding to the error.
            /// \param[in] markTime Timestamp for when this command occurred.
            /// \param[in] runTime Time duration since the last onUserError().
            /// \return true for good status
            ///
            /// \sa onUserErrorResponse()
			virtual bool onUserError(CURI_LONG errorKey, const std::string& errMsg, CURI_LONG code, const std::string& codeStr, const std::vector<std::string>& options, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);
            
            /// This routine is called when an error occurs in the user module code, such as from the tester,
            /// and there has been a user response, such as from the errorTool.
            /// This routine is supported for the Unison faproc only.
            /// Calls to this routine require the "user errors" event be enabled,
            /// see @ref EventEnable "Event Enable".
            /// \param[in] errorKey Error identifying number.
            /// \param[in] vVals Error response numbers.
            /// \param[in] vStrs Error response strings.
            /// \param[in] markTime Timestamp for when this command occurred.
            /// \param[in] runTime Time duration
            /// \return true for good status
            ///
            /// \sa onUserError()
			virtual bool onUserErrorResponse(CURI_LONG errorKey, const std::vector<CURI_LONG>& vVals, const std::vector<std::string>& vStrs, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);
            

	    // This version is mispelled but kept for existing customers until marketing wants to remove it.
            /// \deprecated Use \ref isg::platform_interface::events::validateEquipmentName() "validateEquipmentName()" instead.
            virtual bool validateEqupmentName(std::string& equipmentName,  const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);
           
            /// \cond OMIT
            // Do not document getAltEvents, they are for tester use the moment.
            // This routine returns the altEvents
            // \param[out] altEvents Returns the altEvents
            // \return true for good status
			virtual bool getAltEvents(isg::platform_interface::events* &altEvents);
            /// \endcond
            
            /// Called whenever there is a communication between the CURI and the robot.
            /// All communications logging is passed to the user module.
            /// Calls to this routine require the "log communications" event be enabled,
            /// see @ref EventEnable "Event Enable".
            /// \param[in] cmdType Command type, one of \ref curi::plugins::types::commsCommand
            /// \param[in] errorCode Error code, communications module specific
            /// \param[in] logData logdata contains: 
            ///            - logData[0] Container name
            ///            - logDeta[1] Access name
            ///            - logData[2] Data In (Write command)
            ///            - logData[3] Data Out (Read Command)
            ///            - logData[4] empty or decode errors, one of curi::plugins::types::commErrors
            /// \param[in] markTime Timestamp for when this command occurred.
            /// \param[in] runTime Time duration since last onLogCommunications().
            /// \return true for good status
			virtual bool onLogCommunications(CURI_LONG cmdType, CURI_LONG errorCode, std::vector<std::string>& logData, const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);
            
 		      
            // Add new APIs at the bottom to not mess up the virtual table

            /// Called before the equipment is set, allows the user to translate the equipment name if needed.
            /// Calls to this routine require the "validate equipment name" event be enabled,
            /// see @ref EventEnable "Event Enable".
            /// \param[in] equipmentName The chosen Equipment can be changed.
            /// \param[in] markTime Timestamp for when this command occurred.
            /// \param[in] runTime Time duration since the last validate.
            /// \return true for good status
	    virtual bool validateEquipmentName(std::string& equipmentName,  const _TIMEVAL_& markTime, const _TIMEVAL_& runTime);

           /// \}

		};

		// An inheritable exception that can be used to tell CURI how to process
		// a rethrow event from within an event virtual function.
		class eventContinueException {
		private:
			// If not critical, the callback event will be popped from the stack and the
			// exception rethrown, otherwise the event will not be popped from the stack
			// and the exception rethrown
			bool m_critical; 
		public:
			eventContinueException() : m_critical(false) {}
			eventContinueException(bool isCritical) : m_critical(isCritical) {}
			virtual ~eventContinueException() {}

			inline bool critical(void) const { return m_critical; }
			inline bool critical(bool b) { m_critical = b; return m_critical; }
		};
	};
};

#define __CMOS_CURI_INTERFACE_EVENTS_HEADER_INCLUDED__
#endif // __CMOS_CURI_INTERFACE_EVENTS_HEADER_INCLUDED__

