/*!
 * \file curi_userHooks.h
 *
 * \copyright 2009 LTX-Credence Corporation
 *
 */

#ifndef __CURI_USER_HOOK_INTERFACE_CLASS__

#if (defined(WIN32) || defined(_WINDOWS))
#define ISG_REGISTER_USER_HOOKS extern "C" isg::platform_interface::CUserHooks * CALLBACK
#define ISG_DEREGISTER_USER_HOOKS extern "C" bool CALLBACK
#else
#define ISG_REGISTER_USER_HOOKS extern "C" isg::platform_interface::CUserHooks *
#define ISG_DEREGISTER_USER_HOOKS extern "C" bool
#endif

#include <isg_platform_plugins.h>

    /** @file
    @brief Defines CURI user access functions */
    /** @brief Class for CURI user access functions */

namespace isg {
    namespace platform_interface {

        class CMOS_CURI_API CUserInterface {
        public:
			virtual ~CUserInterface() {}

			// These are the origional CURI interface names.
	    /** @defgroup CURIUserAccess CURI User Access Routines
	        @{
	        @ingroup TalkViaCURI

	        These services allow the user to send queries and commands to CURI
	        and communicate with robots. There is access to these routines from
            ITE, ASL, and Unison tester operating systems. These commands may also
            be issued from a @ref CURIUserModule.
	    */
           /**
	       @par Synopsis

	       - Result = invoke (command);
	       - Result = invoke (command, param);
	       - Result = invoke (command, site);
	       - Result = invoke (command, param, site);

	       <table>
	       <tr><th>Argument <th>In/Out<th>Acceptable Values</tr>
           <tr><td>string command <td>I <td>The command to invoke</tr>
	       <tr><td>string param <td>I <td>The parameter that goes with the command</tr>
	       <tr><td>unsigned site<td>I <td>The site to send the command</tr>
	       <tr><td>bool Return<td> O <td>True if the call made it to the Equipment</tr>
	       </table>

	       @par Description

	       This statement executes the given command and a parameter for the command.
           
           Specific string commands are recognized by invoke()
           <table>
           <tr><th>Command String</th><th>Parameters</th><th>Default Parameter</th><th>Description</th></tr>
           <tr><td>"alarm on"</td><td>Reference ID for the alarm</td><td>"ALARM"</td><td>Sets the alarm on.</td></tr>
           <tr><td>"alarm off"</td><td>Reference ID for the alarm</td><td>"ALARM"</td><td>Turns off the alarm.</td></tr>
           <tr><td>"warning on"</td><td>Reference ID for the warning</td><td>"WARNING"</td><td>Turns on the warning</td></tr>
           <tr><td>"warning off"</td><td>Reference ID for the warning</td><td>"WARNING"</td><td>Turns off the warning</td></tr>
           <tr><td>"tie"</td><td>[&lt;variable name&gt;] [&lt;alias name&gt;]</td><td>none</td><td>Creates an alias name for a runtime variable. See \ref CURITieMaps</td></tr>
           <tr><td>"enable event"</td><td>Any combination of: <tt>group|state change|poll|on_command|user_errors|validate equipment name|alarms|log communications</tt></td><td>none</td><td>Some user module event-driven callbacks require enabling, see \ref CURIUserModule</td></tr>
           <tr><td>"clear poll"</td><td>Name of the timed event created using CfaModuleInterface::createPoll(), used by CURI to refer to this poll.</td><td>none</td><td>Disables the poll in the CURI polling loop.</td></tr>
           <tr><td>"start poll"</td><td>Name of the timed event created using CfaModuleInterface::createPoll(), used by CURI to refer to this poll.</td><td>none</td><td>Enables the poll in the CURI polling loop.</td></tr>
           <tr><td>"delete poll"</td><td>Name of the timed event created using CfaModuleInterface::createPoll(), used by CURI to refer to this poll.</td><td>none</td><td>Deletes the poll.</td></tr>
           <tr><td>\"<i>&lt;EquipmentName&gt;</i>:Equipment Command\"</td><td>arbitrary equipment command string</td><td>""</td><td>Calls the Equipment with invoke and the given command.</td></tr>
           <tr><td>\"<i>&lt;EquipmentName&gt;</i>:<i>&lt;AccessName&gt;</i>:<i>&lt;CommunicationCommand&gt;</i>\"</td><td>arbitrary communication module command string</td><td>""</td><td>Calls the Equipment communication module with invoke and the given command.</td></tr>
           </table>

	       @par Examples
           
	       @code
invoke("Current Equipment:Equipment Command", "GoToTemperature"); // send Equipment-specific command

invoke("Current Equipment:GPIB:Query", "*IDN?"); // send GPIB communication command
get("Current Equipment:GPIB:Query", result);

// make "tie" alias:
invoke("tie", "[Simulate Probe:Wafers Per Lot] [Number of Wafers]");
// allows this:
get("Number of Wafers);
// returns the same result as
get("Simulate Probe:Wafers Per Lot");
	       @endcode
            */

			virtual bool invoke(const std::string& command) = 0;
            /** See @ref invoke() */
			virtual bool invoke(const std::string& command, CURI_ULONG site) = 0;
            /** See @ref invoke() */
			virtual bool invoke(const std::string& command, const std::string& param) = 0;
            /** See @ref invoke() */
			virtual bool invoke(const std::string& command, const std::string& param, CURI_ULONG site) = 0;

			// This is the compatibility with the Diamond names.
            /** See @ref invoke(). invokeCommand is an ITE-compatibility wrapper. */
			inline void invokeCommand(const std::string& command) {invoke(command); }
            /** See @ref invoke(). invokeCommand is an ITE-compatibility wrapper. */
			inline void invokeCommand(const std::string& command, CURI_ULONG site) {invoke(command, site); }
            /** See @ref invoke(). invokeCommand is an ITE-compatibility wrapper. */
			inline void invokeCommand(const std::string& command, const std::string& param) {invoke(command, param); }
            /** See @ref invoke(). invokeCommand is an ITE-compatibility wrapper. */
			inline void invokeCommand(const std::string& command, const std::string& param, CURI_ULONG site) {invoke(command, param, site); }

            /**
	       @par Synopsis

	       - Result = set (token, value);
	       - Result = set (token, value, site);

	       <table>
	       <tr><th>Argument <th>In/Out<th>Acceptable Values</tr>
           <tr><td>string token <td>I <td>The token to set in the Equipment.</tr>
	       <tr><td>string value <td>I <td>The value to set the token to in the Equipment.</tr>
	       <tr><td>unsigned site<td>I <td>The site to send the command</tr>
	       <tr><td>bool Return<td> O <td>True if the call made it to the Equipment</tr>
	       </table>

	       @par Description

	       This statement calls the Equipment with set and the given token and value to set.
           If the site argument is omitted, the command is applied to all sites.
                   
	       @par Examples
	       @code
    result = set("myVar", 1234);
	       @endcode
            */
			virtual bool set(const std::string& token, CURI_LONG value) = 0;
            /** See @ref set() */
			virtual bool set(const std::string& token, CURI_LONG value, CURI_ULONG site) = 0;
            /** See @ref set() */
			virtual bool set(const std::string& token, const std::string& value) = 0;
            /** See @ref set() */
			virtual bool set(const std::string& token, const std::string& value, CURI_ULONG site) = 0;

            /**
	       @par Synopsis

	       - Value = get (token);
	       - Value = get (token, site);

	       <table>
	       <tr><th>Argument <th>In/Out<th>Acceptable Values</tr>
           <tr><td>string token <td>I <td>The token to get the value of.</tr>
	       <tr><td>unsigned site<td>I <td>The site to send the command.</tr>
	       <tr><td>bool Return<td> O <td>The value of the token</tr>
	       </table>

	       @par Description

	       This statement gets the value of the given token.
           If the site argument is omitted, the token is assumed to be the same value for all sites.

	       @par Examples
	       @code
    myValue = get("myVar");
	       @endcode
            */
			virtual const std::string& get(const std::string& token) = 0;
            /** See @ref set() */
			virtual const std::string& get(const std::string& token, CURI_ULONG site) = 0;
            /**
            @anchor getReturnBool
	       @par Synopsis

	       - result = get (token, value);
	       - result = get (token, value, site);

	       <table>
	       <tr><th>Argument <th>In/Out<th>Acceptable Values</tr>
           <tr><td>string token <td>I <td>The token to get the value of.</tr>
	       <tr><td>string value <td>I <td>The value of the token.</tr>
	       <tr><td>unsigned site<td>I <td>The site to send the command.</tr>
	       <tr><td>bool Return<td> O <td>True on success.</tr>
	       </table>

	       @par Description

	       This statement gets the value of the given token.
           If the site argument is omitted, the token is assumed to be the same value for all sites.

	       @par Examples
	       @code
    success = get("myVar", myValue);
	       @endcode
            */
			virtual bool               get(const std::string& token, CURI_LONG& value) = 0;
            /** See @ref getReturnBool "get(token, value)" */
			virtual bool               get(const std::string& token, CURI_LONG& value, CURI_ULONG site) = 0;

			// This function is not declared in the Diamond list, however csc_production_share.h has a function
			// set_xy() that can use it, so we are adding it to the Robot list of available functions.
            /**
            Index the robot to this map location.
            \param[in] X X coordinate
            \param[in] Y Y coordinate
            \param[in] site Site to set the index to.
            \return True on success.            
            */
			virtual bool indexTo(CURI_LONG X, CURI_LONG Y, CURI_LONG site = 0) = 0;
            /**
            Index the robot to this map location.
            \param[in] X
            \param[in] Y
            \param[in] Z
            \param[in] site Site to set the index to
            \return True on success.            
            */
			virtual bool indexToZ(CURI_LONG X, CURI_LONG Y, CURI_LONG Z, CURI_LONG site = 0) = 0;

            /**
            Sets the device number at this device and site.
            
            \param[in] value The device number to set.
            \param[in] site Site to set the device number of.
            \return True on success.            
            */
			virtual bool setDeviceNumber(CURI_LONG value, CURI_LONG site) = 0;
            /**
            Gets the device number at this device and site.
            
            \param[in] value The returned device number.
            \param[in] site Site to get the device number of.
            \return True on success.            
            */
			virtual bool getDeviceNumber(CURI_LONG& value, CURI_LONG site) = 0;
            
                        // virtual const mapInfoArray& getMapCoOrdinates(const i2iMap &siteMap) = 0;
                        /**
                        Get the map coordinates for this test run.
                        
                        \return mapInfoArray of coordinates.
                        */
                        virtual const mapInfoArray& getTestingMapCoOrdinates(void) = 0;
                        /**
                        Get the site coordinates for this site of this test run.
                        \param[in] site Which site to get the coordinates of.
                        \param[out] X X coordinate.
                        \param[out] Y Y coordinate.
                        \param[out] Z Z coordinate.
                        \return mapInfoArray of coordinates.
                        */
                        virtual bool getMapCoOrdinates(CURI_LONG site, CURI_LONG &X, CURI_LONG &Y, CURI_LONG &Z) = 0;

                        // virtual const siteInfoArray& getTesterSiteInfo(const i2iMap &siteMap) = 0; // gets sites declared.

                        /**
                        Get the site info array for this test run.
                        
                        \return siteInfoArray of coordinates.
                        */
                        virtual const siteInfoArray& getSiteInfo(void) = 0; // gets matched sites
                        // virtual const siteInfoArray& getSiteInfo(const i2iMap &siteMap) = 0; // gets matched sites

                        /**
                        Get the number of sites supported by the Equipment.
                        
                        \return site maximum.
                        */
                        virtual CURI_LONG getEquipmentSitesSupported(void) = 0;
                        /**
                        Find if the Equipment supports mapping, such as a wafer prober or mapping handler.
                        
                        \return True for mapping equipment
                        */
                        virtual bool isMappingEquipment(void) = 0;
                        /**
                        Get the Equipment map info.
                        \param[out] units Units for the die dimensions.
                        \param[out] mapSize
                        \param[out] dieHeight Height of a dice
                        \param[out] dieWidth Width of a dice
                        \param[out] mapOrientation
                        \param[out] centerX
                        \param[out] centerY
                        \param[out] upPositive True for up-is-positive, otherwise, down-is-positive
                        \param[out] rightPositive True for right-is-positive, otherwise, left-is-positive
                        \return True for if successful
                        */
                        virtual bool getMapInfo(std::string& units, double& mapSize, double& dieHeight, double& dieWidth, std::string& mapOrientation, CURI_LONG& centerX, CURI_LONG& centerY, bool& upPositive, bool& rightPositive) = 0;

                        /**
                        Used to mark a fail dut and remove the tester site from any onSite logic.
                        \param[in] site Site to enable or disable.
                        \param[in] isActive True to leave active, false to disable.
                        \return True on success
                        */
                        virtual bool setSiteActiveState(CURI_LONG site, bool isActive) = 0;
                        
                        /**
                        Get the bin info array for this test run.
                        
                        \return binInfoArray per-site bins.
                        */
			virtual const binInfoArray& binsCollected(void) = 0;
            /** @} */
        };


		class CMOS_CURI_API CUserHooks : public plugins::CPluginError, public events {
        private:
            CUserInterface& m_ctrl;
			std::string m_name;
			std::string m_version;
			int32_t m_versionNumber;
        public:
			CUserHooks(CUserInterface& eCtrl) : m_ctrl(eCtrl), m_name("UnknownHooks"), m_version("1"), m_versionNumber(1)
			{};

            CUserHooks(CUserInterface& eCtrl, std::string& erStr, CURI_LONG& erCode)
				 : plugins::CPluginError(erStr, erCode), m_ctrl(eCtrl), m_name("UnknownHooks"), m_version("1"), m_versionNumber((CURI_LONG)1)
			{};

			CUserHooks(CUserInterface& eCtrl, std::string& erStr, CURI_LONG& erCode, const std::string& hName, const std::string& hVersion, CURI_LONG hVerNum)
				 : plugins::CPluginError(erStr, erCode), m_ctrl(eCtrl),
				 m_name(hName), m_version(hVersion), m_versionNumber(hVerNum)
			{};

			virtual ~CUserHooks() {};

			CUserInterface& ctrl(void) { return m_ctrl; };
        };


        class CMOS_CURI_API CModifyHooks {
	private:
		std::string m_accessID;
	public:
	    CModifyHooks() : m_accessID("Generic User Hooks") {}
	    CModifyHooks(const std::string& id) : m_accessID(id) {}
	    virtual ~CModifyHooks() {}

	    const std::string& hookAccessID(void) { return m_accessID; }
	    const std::string& hookAccessID(const std::string& id) { m_accessID = id; return m_accessID; }

	    virtual CURI_LONG& getErrorCodeRef(void) = 0;
	    virtual std::string& getErrorStringRef(void) = 0;
	    virtual void * getHookSystemRef(void) = 0;
	    virtual CUserInterface * getUserHookRef(void) = 0;
	};

        bool registerHooksModifier(const std::string& ID, CModifyHooks *hm);

    }; // End of namespace plugins
}; // End of namespace curi

#define __CURI_USER_HOOK_INTERFACE_CLASS__
#endif // __CURI_USER_HOOK_INTERFACE_CLASS__

