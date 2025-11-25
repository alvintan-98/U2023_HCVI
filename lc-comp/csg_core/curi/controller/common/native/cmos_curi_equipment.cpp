/*!
 * \file cmos_curi_equipment.cpp
 *
 * \copyright 2011 LTX-Credence Corporation
 * \copyright 2003-2006 Credence Systems Corporation
 *
 * \example simulator.cpp
 * \example ismeca_ttl.cpp
 * \example aetrium_55v8.cpp
 * \example fullsites.cpp
 *
 * \internal
 *
 * \author Andrew Gilligan
 *
 * \date 10/24/2006
 *
 */

#include "cmos_curi_platform.h"
#include "cmos_curi_types.h"
#include "cmos_curi_equipment.h"


/*!
 * \defgroup globFuncs Global Functions
 * \ingroup curiAPIs
 */

/*!
 * \defgroup CuriDefines Global Definitions
 * \ingroup curiAPIs
 */

/*!
 * \defgroup requiredForCuriRobot Minimum set of functions required to build a CURI robot
 * \ingroup curiAPIs
 */

/*!
 * \defgroup optionalForCuriRobot Optional callback functions that can be used in a CURI robot
 * \ingroup curiAPIs
 */

/*!
 * \defgroup optionalForCuriMapping Optional callback functions that provide mapping information
 * \ingroup curiAPIs
 */

/*!
 * \defgroup curiEquipCtrlCommsApi Communication protocol access functions available to derived equipment
 * \ingroup curiAPIs
 *
 * The following functions are available to the derived equipment through the ctrl()
 * reference. The functionality available through the direct Commands will depend
 * on the protocol being accessed, eg, GPIB has "SERIAL_POLL" while TTL has a derivative
 * of "0xFF" to indicate write HEX values to lines. See the supported features of
 * the communication protocol for more details.
 *
 * \see
 * curi::plugins::equipment::ctrl()
 *
 */

/*!
 *
 * \defgroup describeMapping Mapping Environment
 * \ingroup curiAPIs
 *
 * Mapping equipment is any equipment that provides Map Names, Numbers 
 * and x/y/z coordinates. Not all equipment that can produce map 
 * information may be used in such a manner. An example of this is a 
 * prober that is communicating via TTL. In this case, the prober is 
 * capable of producing mapping information, however the equipment driver 
 * is not able to read this information.
 *
 * \see
 * optionalForCuriMapping
 *
 */

/*!
 * \internal
 * \brief equipment_controller
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \remarks
 * Write remarks for equipment_controller here.
 *
 * \see
 * Enter list of references separated by '|'
 *
 * \todo Complete the comments for equipment_controller or delete this reference.
 *
 */

curi::plugins::equipment_controller::equipment_controller()
{
}

/*!
 * \internal
 * \brief ~equipment_controller
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \remarks
 * Write remarks for ~equipment_controller here.
 *
 * \see
 * Enter list of references separated by '|'
 *
 * \todo Complete the comments for ~equipment_controller or delete this reference.
 *
 */

curi::plugins::equipment_controller::~equipment_controller()
{
}


/*!
 * \ingroup requiredForCuriRobot
 *
 * \remark
 * All equipment derived classes must provide a constructor that inherits the equipment_controller
 * for use in ctrl() and also overload the pure virtual functions
 * GetSitesReady() & BinOut() to be a valid CURI robot.
 *
 * \param eCtrl
 * A callback interface class that provides access the CURI system.
 * This should be passed back to the equipment constructor
 *
 * \par Example:
 * The following code segment is taken from simulator.cpp and shows how to
 * initialize a CURI equipment robot using the equipment class.
 *
 *
 * \dontinclude simulator.cpp
 * \skip class
 * \until {
 * \skip public:
 * \until theHandler
 * \skip }
 * \until ;
 * \par
 * Once the class is defined, the pass by reference ctrl variable
 * is passed back to equipment to complete the registration
 *
 * \skip theHandler::theHandler
 * \until driverRevision
 *
 * \par
 * \\\\ Now the user initialization of the class can be completed.
 *
 * \code } \endcode
 *
 * \see
 * ctrl(), GetSitesReady(), BinOut(), curi_register_equipment()
 * \n curi::plugins::equipment
 * \n optionalForCuriRobot
 * \n optionalForCuriMapping
 *
 */

curi::plugins::equipment::equipment(curi::plugins::equipment_controller& eCtrl) : m_ctrl(eCtrl)
{
    m_driverID = "Unknown";
    m_driverRevision = "NotSet";
    m_SoftErrorBin = 999;
    m_HardErrorBin = 7;

    tmpLotID = "";
    tmpMapID = "";
    tmpSubLotID = "";
    tmpLotNum = 1;
    tmpMapNum = 1;
    tmpSubLotNum = 1;
}

/*!
 * \internal
 * \brief ~equipment
 *
 * Add description comments
 * Use Extra Lines as needed
 *
 * \remarks
 * Write remarks for ~equipment here.
 *
 * \see
 * Enter list of references separated by '|'
 *
 * \todo Complete the comments for ~equipment or delete this reference.
 *
 */

curi::plugins::equipment::~equipment()
{
}

/*!
 * \ingroup optionalForCuriRobot
 *
 * InitEquipment is called once by CURI before any other event. It will always
 * be called out side of a lot, i.e. before a LOT_START event or after a LOT_END
 * event. While CURI will only call this function once, it is possible for
 * tester side callbacks to invoke this command.
 *
 * \note
 * While communications with the equipment can occur during this function, it
 * is recommended to only ever initialize or clear communication buffers, but not
 * directly communication with the robot during this function (A Listening/monitoring
 * thread is not considered direct communications). This allows the tester
 * to load the test program and prepare for test while the equipment/robot is still
 * setting up the product and has the port offline. Direct communications should
 * begin when the start button is pressed.
 *
 * \returns
 * \onTrue Initialization is successful
 * \onFalse Initialization failed, alarm event.
 *
 * \see
 * StartAutoTest(), queryForEvent(), GetSitesReady(), curi_register_equipment()
 * \n requiredForCuriRobot
 * \n optionalForCuriMapping
 *
 */

bool curi::plugins::equipment::InitEquipment(void)
{
    return true;
}

/*!
 * \ingroup optionalForCuriRobot
 *
 * Overloadable callback function to allow the derived equipment perform
 * any final cleanups before terminating.
 *
 * \returns
 * \onTrue Safe to destroy derived object
 * \onFalse Shutdown failed
 *
 * \see
 * curi_clear_equipment()
 * \n requiredForCuriRobot
 * \n optionalForCuriMapping
 *
 */

bool curi::plugins::equipment::ShutdownEquipment(void)
{
    return true;
}

/*!
 * \deprecated The functionality is now provided through ShutdownEquipment()
 *
 * \see
 * ShutdownEquipment()
 *
 */

bool curi::plugins::equipment::unloading(void)
{
    return true;
}

/*!
 * \ingroup optionalForCuriRobot
 *
 * This function, if defined, is called each time a start is issued from the
 * Tester. The "Start" can only be issued outside of a Lot, during lot testing,
 * "suspend" and "resume" are the commands issued. Therefore, this function can
 * be used to perform all equipment initialization communications such as querying
 * for the number of sites available on the equipment or site coordinate layout of
 * multi-site configurations.
 *
 * \returns
 * \onTrue The equipment is ready to be polled for test start and other events.
 * \onFalse The equipment is not ready, testing cannot start. This is an alarm event.
 * One the alarm is cleared, startAutoTest() will be called again.
 *
 * \par Example:
 * Taken from simulator.cpp
 * \dontinclude simulator.cpp
 * \skip theHandler::StartAutoTest
 * \until {
 * \skip setMapSize_uM
 * \until ;
 * \skip mapDieSize
 * \until ;
 * \skip mapOriginPosition
 * \until ;
 * \skip sitesSupported
 * \until return
 * \skipline }
 *
 * \see
 * ctrl(),
 * curi::plugins::equipment_controller,
 * curiEquipCtrlCommsApi
 * \n requiredForCuriRobot
 * \n optionalForCuriMapping
 *
 */

bool curi::plugins::equipment::StartAutoTest(void)
{
    return true;
}

/*!
 * \ingroup optionalForCuriMapping
 *
 * Retrieve the coordinates of the first site of one or more synchronous test sites
 * These coordinates will be used to calculate the site coordinates of all
 * synchronous sites currently being tested.
 *
 * \param x
 * X coordinate of the first site.
 *
 * \param y
 * Y coordinate of the first site.
 *
 * \param z
 * Z coordinate or micro step of the first site. Do not set if un-used.
 *
 * \returns
 * \onTrue Retrieved the first site coordinates.
 * \onFalse Failed to retrieve the first site coordinates. Alarm event
 *
 * \see
 * curi::plugins::equipment_controller::mapSiteCoOrds(),
 * curi::plugins::equipment_controller::getMapSiteCoOrds(),
 * curi::plugins::equipment_controller::mapSiteOffsetTranslation(),
 * curi::plugins::equipment_controller::useXmlLocationCode()
 * \n requiredForCuriRobot
 * \n optionalForCuriRobot
 *
 */

bool curi::plugins::equipment::getFirstSiteCoOrdinates(CURI_LONG& x, CURI_LONG& y, CURI_LONG& z)
{
    return false;
}

/*!
 * \ingroup optionalForCuriRobot
 *
 * onEquipment is called by a user invoke to run a specific sequence of equipment
 * commands as referenced by the command parameter.
 *
 * \param command
 * A free form string that the equipment uses to lookup the sequence to execute.
 *
 * \param param
 * A free form string that contains extra parameters for the command being executed.
 *
 * \param reply
 * A string to receive the equipment reply.
 *
 * \returns
 * \onTrue execute is successful
 * \onFalse execution failed.
 *
 * \see
 * \n requiredForCuriRobot
 * \n optionalForCuriMapping
 *
 */

bool curi::plugins::equipment::onEquipment(const std::string& command, const std::string& param, std::string& reply)
{
	reply = "FAILED: onEquipment not supported on this equipment";
	return false;
}

/*!
 * \ingroup optionalForCuriRobot
 *
 * When the equipment derived class overloads this function, it will be called each time
 * a valid lot start event is generated through CURI. The equipment can be queried to
 * retrieve the lot information if needed. If \c "Equipment Sets Lot ID" is not set or is
 * set to \c FALSE in the configuration file, this function will still be called,
 * however any updates to the pass parameters will be discarded.
 *
 * \param lotID
 * The current lot ID as set by the tester is passed to the equipment derived class, the
 * equipment derived class can update this information with that retrieved from a robot.
 *
 * \param lotNumber
 * The current lot number as set by the tester is passed to the equipment derived class, the
 * equipment derived class can update this information with that retrieved from a robot.
 *
 * \note
 * Sapphire D does not use the lotNumber parameter. This is to allow the user to parse the
 * information in any form desired through the test program/test library user_lot_start()
 * function.
 *
 * \returns
 * \onTrue If it has set the lot ID and/or lot number
 * \onFalse Can not set the lot ID and/or lot number. This is not an alarm event
 *
 * \remarks
 * The lot ID/Number is only used if the curi configuration file specifies that
 * it should use the lot information retrieved from the equipment, otherwise
 * the lot information provided through the OIC tool/test program is used.
 *
 * \par Configuration File Setting:
 * \dontinclude curi_conf.xml
 * \skip <Equipment
 * \skip EquipmentName="Simulate Probe"
 * \until /Equipment
 *
 * \par Example:
 * Taken from simulator.cpp
 * \dontinclude simulator.cpp
 * \skip theHandler::onLotStart
 * \until }
 *
 * \see
 * queryForEvent(), GetSitesReady(), onLotEnd(),
 * \n equipment
 * \n requiredForCuriRobot
 * \n optionalForCuriMapping
 *
 */

bool curi::plugins::equipment::onLotStart(std::string& lotID, CURI_LONG& lotNumber)
{

//  std::string value;
//  if (!m_ctrl.getS("Equipment Sets Lot ID", value)) return false; // If it is not set, then default to false.
//  if (_STRNICMP_("false", value.c_str()) == 0) return false;

    char buf[256];
    sprintf(buf, "UnknownLot_%d", tmpLotNum);
    lotID = buf;
    lotNumber = tmpLotNum;

    return true;
}

/*!
 * \ingroup optionalForCuriRobot
 *
 * When the equipment derived class overloads this function, it will be called each time
 * a valid sub lot start event is generated through CURI. The equipment can be queried to
 * retrieve the sub lot information if needed. If \c "Equipment Sets SubLot ID" is not set or is
 * set to \c FALSE in the configuration file, this function will still be called,
 * however any updates to the pass parameters will be discarded.
 *
 * \param subLotID
 * The current sub-lot ID as set by the tester is passed to the equipment derived class, the
 * equipment derived class can update this information with that retrieved from a robot.
 *
 * \param subLotNumber
 * The current sub-lot number as set by the tester is passed to the equipment derived class, the
 * equipment derived class can update this information with that retrieved from a robot.
 *
 * \returns
 * \onTrue If it has set the sub-lot ID and/or sub-lot number
 * \onFalse Can not set the sub-lot ID and/or sub-lot number. This is not an alarm event
 *
 * \remarks
 * The sub-lot ID/Number is only used if the curi configuration file specifies that
 * it should use the sib-lot information retrieved from the equipment, otherwise
 * the lot information provided through the OIC tool/test program is used.
 *
 * \par Configuration File Setting:
 * \dontinclude curi_conf.xml
 * \skip <Equipment
 * \skip EquipmentName="Simulate Probe"
 * \until /Equipment
 *
 * \see
 * queryForEvent(), GetSitesReady(), onSubLotEnd(),
 * \n equipment
 * \n requiredForCuriRobot
 * \n optionalForCuriMapping
 *
 */

bool curi::plugins::equipment::onSubLotStart(std::string& subLotID, CURI_LONG& subLotNumber)
{
//  std::string value;
//  if (!m_ctrl.getS("Equipment Sets SubLot ID", value)) return false; // If it is not set, then default to true.
//  if (_STRNICMP_("false", value.c_str()) == 0) return false;

    char buf[256];
    sprintf(buf, "UnknownSubLot_%d", tmpSubLotNum);
    subLotID = buf;
    subLotNumber = tmpSubLotNum;

    return true;
}

/*!
 * \ingroup optionalForCuriMapping
 *
 * When the equipment derived class overloads this function, it will be called each time
 * a valid map start event is generated through CURI. The equipment can be queried to
 * retrieve the map information if needed. If \c "Equipment Sets Map ID" is not set or is
 * set to \c FALSE in the configuration file, this function will still be called,
 * however any updates to the pass parameters will be discarded.
 *
 * \param mapID
 * The current Map ID as set by the tester is passed to the equipment derived class, the
 * equipment derived class can update this information with that retrieved from a robot.
 *
 * \param mapNumber
 * The current map number as set by the tester is passed to the equipment derived class, the
 * equipment derived class can update this information with that retrieved from a robot.
 *
 * \note
 * Sapphire D does not use the mapNumber parameter. This is to allow the user to parse the
 * information in any form desired through the test program/test library user_map_start()
 * function.
 *
 * \returns
 * \onTrue If it has set the Map ID and/or Map number
 * \onFalse Can not set the Map ID and/or Map number. This is not an alarm event
 *
 * \remarks
 * The map ID/Number is only used if the curi configuration file specifies that
 * it should use the map information retrieved from the equipment, otherwise
 * the lot information provided through the OIC tool/test program is used.
 *
 * \par Configuration File Setting:
 * \dontinclude curi_conf.xml
 * \skip <Equipment
 * \skip EquipmentName="Simulate Probe"
 * \until /Equipment
 *
 * \par Example:
 * Taken from simulator.cpp
 * \dontinclude simulator.cpp
 * \skip theHandler::onMapStart
 * \until }
 *
 * \see
 * queryForEvent(), GetSitesReady(), onMapEnd()
 * \n equipment
 * \n requiredForCuriRobot
 * \n optionalForCuriRobot
 *
 */

bool curi::plugins::equipment::onMapStart(std::string& mapID, CURI_LONG& mapNumber)
{
//  std::string value;
//  if (!m_ctrl.getS("Equipment Sets Map ID", value)) return false;  // If it is not set, then default to true.
//  if (_STRNICMP_("false", value.c_str()) == 0) return false;

    char buf[256];
    sprintf(buf, "UnknownMap_%d", tmpMapNum);
    mapID = buf;
    mapNumber = tmpMapNum;

    return true;
}


/*!
 * \ingroup optionalForCuriRobot
 *
 * When the equipment derived class overloads this function, it will be called each time
 * a valid lot end event is generated through CURI. This function will always be called
 * after a lot start condition has occurred and before the equipment is shutdown.
 *
 * \param[in] ID
 * The ID used to define this lot.
 *
 * \param[in] num
 * The number used to define this lot
 *
 * \returns
 * \onTrue Function exited normally
 * \onFalse An error occurred. Alarm condition
 *
 * \note
 * While the return event is defined, it is currently ignored.
 *
 * \remarks
 * See onLotStart() remarks with regard to Sapphire D
 *
 * \par Example:
 * Taken from simulator.cpp
 * \dontinclude simulator.cpp
 * \skip theHandler::onLotEnd
 * \until }
 *
 * \see
 * queryForEvent(), GetSitesReady(), onLotStart(), ShutdownEquipment()
 * \n equipment
 * \n requiredForCuriRobot
 * \n optionalForCuriMapping
 *
 */

bool curi::plugins::equipment::onLotEnd(const std::string& ID, CURI_LONG num)
{
    tmpLotNum++;
    return true;
}

/*!
 * \ingroup optionalForCuriRobot
 *
 * When the equipment derived class overloads this function, it will be called each time
 * a valid sub-lot end event is generated through CURI. This function will always be called
 * after a sub-lot start condition has occurred and before the lot is ended.
 *
 * \param[in] ID
 * The ID used to define this sub-lot.
 *
 * \param[in] num
 * The number used to define this sub-lot
 *
 * \returns
 * \onTrue Function exited normally
 * \onFalse An error occurred. Alarm condition
 *
 * \note
 * While the return event is defined, it is currently ignored.
 *
 * \see
 * queryForEvent(), GetSitesReady(), onSubLotStart(), ShutdownEquipment()
 * \n equipment
 * \n requiredForCuriRobot
 * \n optionalForCuriMapping
 *
 */

bool curi::plugins::equipment::onSubLotEnd(const std::string& ID, CURI_LONG num)
{
    tmpSubLotNum++;
    return true;
}

/*!
 * \ingroup optionalForCuriMapping
 *
 * When the equipment derived class overloads this function, it will be called each time
 * a valid map end event is generated through CURI. This function will always be called
 * after a map start condition has occurred and before the lot is ended.
 *
 * \param[in] ID
 * The ID used to define this map.
 *
 * \param[in] num
 * The number used to define this map
 *
 * \returns
 * \onTrue Function exited normally
 * \onFalse An error occurred. Alarm condition
 *
 * \note
 * While the return event is defined, it is currently ignored.
 *
 * \remarks
 * See onMapStart() remarks with regard to Sapphire D
 *
 * \par Example:
 * Taken from simulator.cpp
 * \dontinclude simulator.cpp
 * \skip theHandler::onMapEnd
 * \until }
 *
 * \see
 * queryForEvent(), GetSitesReady(), onMapStart(), ShutdownEquipment()
 * \n equipment
 * \n requiredForCuriRobot
 * \n optionalForCuriRobot
 *
 */

bool curi::plugins::equipment::onMapEnd(const std::string& ID, CURI_LONG num)
{
    tmpMapNum++;
    return true;
}

/*!
 * \ingroup optionalForCuriMapping
 *
 * When the equipment derived class overloads this function, it will be called each time
 * the controlling Tester issues the testing begun signal.
 *
 * \param[in] testingDuts
 * The devices that testing has started on, this list will contain one entry for each site
 * under test.
 *
 * \returns
 * \onTrue Function exited normally
 * \onFalse An error occurred. Alarm condition
 *
 * \par Example:
 * Taken from aetrium_55v8.cpp
 * \dontinclude aetrium_55v8.cpp
 * \skip theHandler::onTestingSites
 * \until return
 * \skipline }
 *
 * \see
 * queryForEvent(), GetSitesReady()
 * \n equipment
 * \n requiredForCuriRobot
 * \n optionalForCuriRobot
 *
 */

bool curi::plugins::equipment::onTestingSites(const i2iMap &testingDuts)
{
	return true;
}

/*!
 * \ingroup optionalForCuriRobot
 *
 * Overload index to control how indexing occurs in a standalone function.
 * Indexing can be handled in binning and polling functions, however by separating
 * out the index() and indexTo() functions, skip die and directed testing can
 * be handled more effectively by CURI instead of the robot driver.
 *
 * \param[in] passIndex
 * True if all sites under test passed, else false.
 *
 * \returns
 * \onTrue Index issued successfully
 * \onFalse Failed to index. Alarm condition
 *
 * \see
 * GetSitesReady(), queryForEvent(), indexTo()
 * \n equipment
 * \n requiredForCuriRobot
 * \n optionalForCuriMapping
 *
 */

bool curi::plugins::equipment::index(bool passIndex)
{
    return true;
}

/*!
 * \ingroup optionalForCuriRobot
 *
 * Overloading indexTo() allows CURI to perform directed test without having
 * to index() through all DUTs to get to the desired test coordinates.
 * The other option is to perform directed test directly in the equipment/robot
 * derived class, in which case CURI has no knowledge of the directed test
 * functionality.
 *
 * \param[in] X
 * Desired site's X coordinate
 *
 * \param[in] Y
 * Desired site's Y coordinate
 *
 * \param[in] Z
 * Desired site's Z coordinate or micro step
 *
 * \returns
 * \onTrue IndexTo command issued successfully
 * \onFalse Failed to indexTo. Alarm condition
 *
 * \see
 * GetSitesReady(), queryForEvent(), index()
 * \n equipment
 * \n requiredForCuriRobot
 * \n optionalForCuriMapping
 *
 */

bool curi::plugins::equipment::indexTo(CURI_LONG X, CURI_LONG Y, CURI_LONG Z)
{
    return false;
}


/*!
 * \ingroup optionalForCuriRobot
 *
 * Overload to allow equipment to react to alarm conditions generated by CURI
 * or the tester/test program.
 *
 * \param[in] alarmToken
 * A free form string describing the alarm
 *
 * \param[in] strParam
 * A free form string setting extra parameters in conjunction with the alarm
 *
 * \param[in] longParam
 * An alarm code, or priority, if available.
 *
 * \param[in] critical_alarm
 * If true, testing must stop until the alarm is cleared.
 * Otherwise it is up to the equipment to decide if testing should continue.
 *
 * \returns
 * \onTrue Alarm handled, if non critical, alarm condition has been cleared.
 * \onFalse Alarm not handled. Testing stops.
 *
 * \see
 * clearAlarm(),
 * curi::plugins::equipment_controller::setAlarm(),
 * curi::plugins::equipment_controller::clearAlarm()
 * \n equipment
 * \n requiredForCuriRobot
 * \n optionalForCuriMapping
 *
 */

bool curi::plugins::equipment::onAlarm(const std::string& alarmToken, const std::string& strParam, CURI_LONG longParam, bool critical_alarm)
{
    return true;
}

/*!
 * \ingroup optionalForCuriRobot
 *
 * \param[in] alarmToken
 * The free form string describing the alarm as set in onAlarm()
 *
 * \returns
 * \onTrue Equipment can continue test.
 * \onFalse Equipment did not handle clear correctly.
 *
 * \see
 * onAlarm(),
 * curi::plugins::equipment_controller::setAlarm(),
 * curi::plugins::equipment_controller::clearAlarm()
 * \n equipment
 * \n requiredForCuriRobot
 * \n optionalForCuriMapping
 *
 */

bool curi::plugins::equipment::clearAlarm(const std::string& alarmToken)
{
    return true;
}


/*!
 * \brief setAlarm
 *
 * Trigger an alarm with the system after the equipment driver identifies an alarm condition.
 *
 * \param[in] alarmToken
 * The free form string describing the alarm
 *
 * \param[in] alarmValue
 * A free form string setting extra parameters in conjunction with the alarm
 *
 * \param[in] alarmCode
 * An alarm code, or priority, if available.
 *
 * \param[in] criticalAlarm
 * If true, testing must stop until the alarm is cleared.
 * Otherwise it is up to the system to decide if testing should continue.
 *
 * \returns
 * \onTrue The alarm is set
 * \onFalse The alarm is ignored.
 *
 * \see
 * clearAlarm(), curi::plugins::equipment::onAlarm(), curi::plugins::equipment::clearAlarm()
 *
 */

bool curi::plugins::equipment_controller::setAlarm(const std::string& alarmToken, const std::string& alarmValue, CURI_LONG alarmCode, bool criticalAlarm)
{
    return false;
}

/*!
 *
 * If the equipment driver is able to handle and clear an alarm, then this function is called after
 * the equipment is ready to test again and notifies the system that the alarm has been cleared.
 *
 * \param[in] alarmToken
 * The free form string describing the alarm as set in setAlarm() or onAlarm()
 *
 * \returns
 * \onTrue Alarm has been cleared.
 * \onFalse The alarm could not be cleared
 *
 * \see
 * setAlarm(), curi::plugins::equipment::onAlarm(), curi::plugins::equipment::clearAlarm()
 *
 */

bool curi::plugins::equipment_controller::clearAlarm(const std::string& alarmToken)
{
    return false;
}


/*!
 * \ingroup optionalForCuriRobot
 *
 * While GetSitsReady() can perform all the polling of events required,
 * this allows the polling function to be separated out and the logic simplified.
 * By using this function, a valid event can return directly without having to
 * also check for active sites.
 *
 * \remark
 * This function may be passed onto a separate thread to create a continuous
 * monitor, in such cases, CURI will handle all threading issues. GetSitesReady()
 * does not have the same ability to be separated out into a monitoring feature.
 *
 * \param evt
 * The current status the robot returned,
 * START_LOT, END_MAP etc.
 *
 * \returns
 * \onTrue An event has occurred.
 * \onFalse No event found during this poll
 *
 * \see
 * GetSitesReady()
 * \n equipment
 * \n requiredForCuriRobot
 * \n optionalForCuriMapping
 *
 */

bool curi::plugins::equipment::queryForEvent(InterfaceControlEvent & evt)
{
	evt = QUERY_GET_SITES;
    return true;
}


/* ------------------------ Add reference doxygen comments below here ------------- */


/*!
 *
 * \ingroup CuriDefines
 *
 * \def CMOS_CURI_REGISTER_EQUIPMENT
 * The define takes into account platform OS specific rules for loading functions
 * across dynamic library boundaries. It has the effect of making the return type
 * \code curi::plugins::equipment * \endcode
 *
 * \see
 * curi_register_equipment()
 *
 */

/*!
 *
 * \ingroup CuriDefines
 *
 * \def CMOS_CURI_CLEAR_EQUIPMENT
 * The define takes into account platform OS specific rules for loading functions
 * across dynamic library boundaries. It has the effect of making the return type
 * \code bool \endcode
 *
 * \see
 * curi_clear_equipment()
 *
 */

/*!
 * \ingroup requiredForCuriRobot
 *
 * \fn CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
 *
 * \brief The required interface mechanism for registering robots with CURI
 *
 * \param cCtrl
 * The pass by reference class that allows the derived equipment class to access CURI functions,
 * this should be passed directly onto the constructor of the equipment class. This pass by reference
 * is later accessed though the function ctrl()
 *
 * \returns
 * curi::plugins::equipment * A pointer to the newly derived equipment class.
 *
 * \par Example:
 * The following code segment is taken from simulator.cpp and shows how to
 * register a new CURI equipment robot.
 *
 *
 * \dontinclude simulator.cpp
 * \skip CMOS_CURI_REGISTER_EQUIPMENT
 * \until }
 *
 * \see
 * curi::plugins::equipment::equipment(), curi_clear_equipment(), CMOS_CURI_REGISTER_EQUIPMENT
 * \n curi::plugins::equipment
 * \n optionalForCuriRobot
 * \n optionalForCuriMapping
 *
 */

/*!
 * \ingroup globFuncs
 *
 * \fn CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment *thisRobot)
 *
 * \brief Called when CURI completes shutting down the equipment and indicates the class can
 * safely be destroyed.
 *
 * \param thisRobot
 * The robot that CURI is no longer using. This should be redefined to the local class type
 * before deleting the object to insure the heap is correctly released.
 *
 * \returns
 * \onTrue The class has been correctly released.
 * \onFalse The class could not be released, alarm condition.
 *
 * \par Example:
 * The following code segment is taken from simulator.cpp and shows how to
 * clear a CURI plugin class.
 *
 *
 * \dontinclude simulator.cpp
 * \skip CMOS_CURI_CLEAR_EQUIPMENT
 * \until }
 *
 * \see
 * curi_register_equipment(), CMOS_CURI_CLEAR_EQUIPMENT
 * \n curi::plugins::equipment
 * \n requiredForCuriRobot
 * \n optionalForCuriRobot
 * \n optionalForCuriMapping
 *
 */

/*!
 * \ingroup requiredForCuriRobot
 *
 * \class curi::plugins::equipment
 *
 * \brief Base class to derive new equipment/Robots.
 *
 * The Credence Unified Robot Interface uses plugin classes to implement interfaces
 * to third party equipment. Each robot is fully described through an inherited instance
 * of this class. CURI uses this class to call robot/equipment specific implementations
 * of specific events. The inherited class should only overload those functions specific to the
 * functionality of the equipment.
  *The configuration file curi_conf.xml is used to inform CURI what libraries
 * to load.
 *
 * The equipment class should overload any functions in this class to
 * implement the desired functionality.
 * For example, if the equipment has a mapping feature, then it should overload
 * getFirstSiteCoOrdinates();
 * To enhance the functionally of mapping, it could also overload onMapStart() & onMapEnd().
 *
 * \remarks
 * CURI can drive multiple robots at the same time, if these multiple robots are all the
 * the same type and use the same inherited class, then it is important to create the instance
 * with \c new in curi_register_equipment() and destroy it when de-scoped in curi_clear_equipment().
 * If the same global class is always passed back in curi_register_equipment(), then it is up to
 * the user to identify the different robots being accessed as CURI will not be able to distinguish
 * the difference.
 *
 * \par Example:
 * Using the following class:
 * \dontinclude simulator.cpp
 * \skip class
 * \until {
 * \skip public:
 * \until theHandler
 * \skip }
 * \until ;
 *
 * \par
 * In the following code, CURI can correctly identify the difference between two Robots:
 *
 * \par
 * Dynamically construct the class:
 * \par
 * \skip CMOS_CURI_REGISTER_EQUIPMENT
 * \until }
 *
 * \par
 * Clean up after CURI informs it is shutting down the Robot control.
 *
 * \par
 * \skip CMOS_CURI_CLEAR_EQUIPMENT
 * \until }
 *
 * \par
 * In the following code, CURI cannot identify the difference between two Robots:
 *
 * \par
 * \code
 * theHandler g_theHandler;
 *
 * CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
 * {
 *  return &g_theHandler; // Always returning the same global address pointer.
 * }
 * \endcode
 *
 * \par
 * When CURI creates two interfaces to the same equipment type with the above code,
 * because both reference the same global equipment reference, CURI has no idea if
 * it is addressing the correct instance, therefore it is up to the user to ensure
 * the correct robot is accessed in all callback functions.
 *
 * \see
 * curi_clear_equipment(), curi_conf.xml
 * \n requiredForCuriRobot
 * \n optionalForCuriRobot
 * \n optionalForCuriMapping
 *
 *
 */

/*!
 *
 * \fn inline curi::plugins::equipment_controller& curi::plugins::equipment::ctrl(void)
 *
 * The equipment class provides CURI with a method of accessing functions to address
 * particular events.
 * This function Provides a path in the other direction and allows the equipment to
 * access methods and functions available in the CURI API.
 *
 * \returns
 * A reference to the equipment_controller that allows access to CURI functions.
 *
 * \remarks
 * If the constructor of the class does not correctly pass the equipment_controller reference
 * back to the equipment base class, the library will have no access to the CURI API.
 *
 * \par Example:
 * Taken from StartAutoTest() in simulator.cpp, showing how to tell CURI how many sites
 * the equipment supports:
 *
 * \dontinclude simulator.cpp
 * \skip theHandler::StartAutoTest
 * \until {
 * \par
 * \\\\ Now read from the Robot to dynamically calculate\n
 * \\\\ the sites supported and other initilization code
 *
 * \skip sitesSupported
 * \until ;
 * \skip return
 * \until }
 *
 * \see
 * curi::plugins::equipment_controller, curi::plugins::equipment::equipment()
 * \n requiredForCuriRobot
 * \n optionalForCuriRobot
 * \n optionalForCuriMapping
 *
 */


/*!
 *
 * \fn inline const std::string& curi::plugins::equipment::driverID(const std::string& dID)
 *
 * The DriverID is an internal free form string that is generally compiled/hard-coded into the library.
 *
 * \param[in] dID
 * A free form string that can be used to identify the equipment
 *
 * \returns
 * The free form string that identifies the Equipment/Robot.
 *
 * \remarks
 * This describes the library driver ID, this is different to the free form string that
 * can be set in curi_conf.xml as the Equipment Name used in selecting the equipment in
 * the OIC tools of the testers.
 *
 * \par Example:
 * Taken from theHandler::theHandler() constructor in simulator.cpp
 *
 * \par
 * \dontinclude simulator.cpp
 * \skip theHandler::theHandler
 * \until {
 * \skip driverID
 * \until ;
 * \\\\ Other constructor code
 * \code
 * }
 * \endcode
 *
 * \see
 * curi::plugins::equipment::equipment(), driverID(void),
 * driverRevision(const std::string& drID), curi_conf.xml
 * \n requiredForCuriRobot
 * \n optionalForCuriRobot
 * \n optionalForCuriMapping
 *
 */

/*!
 *
 * \fn inline const std::string& curi::plugins::equipment::driverID(void)
 *
 * The DriverID is an internal free form string that is generally compiled/hard-coded into the library.
 *
 * \returns
 * The free form string that identifies the Equipment/Robot.
 *
 * \remarks
 * This describes the library driver ID, this is different to the free form string that
 * can be set in curi_conf.xml as the Equipment Name used in selecting the equipment in
 * the OIC tools of the testers.
 *
 * \par Example:
 * Taken from theHandler::theHandler() constructor in simulator.cpp
 *
 * \par
 * \dontinclude simulator.cpp
 * \skip theHandler::theHandler
 * \until {
 * \skip driverID
 * \until ;
 * \\\\ Other constructor code
 * \code
 * }
 * \endcode
 *
 * \see
 * curi::plugins::equipment::equipment(), driverID(const std::string& dID),
 * driverRevision(void), curi_conf.xml
 * \n requiredForCuriRobot
 * \n optionalForCuriRobot
 * \n optionalForCuriMapping
 *
 * \todo Generate example that actually uses this function.
 */

/*!
 *
 * \fn inline const std::string& curi::plugins::equipment::driverRevision(const std::string& drID)
 *
 * The driver revision is an internal free form string that is
 * generally compiled/hard-coded into the library and describes the revision of the library.
 *
 * \param[in] drID
 * A free form string that can be used to identify the revision of the equipment
 *
 * \returns
 * The free form string that identifies the revision of the Equipment/Robot.
 *
 * \par Example:
 * Taken from theHandler::theHandler() constructor in simulator.cpp
 *
 * \par
 * \dontinclude simulator.cpp
 * \skip theHandler::theHandler
 * \until {
 * \skip driverRevision
 * \until ;
 * \\\\ Other constructor code
 * \code
 * }
 * \endcode
 *
 * \see
 * curi::plugins::equipment::equipment(), driverID(const std::string& dID), driverRevision(void)
 * \n requiredForCuriRobot
 * \n optionalForCuriRobot
 * \n optionalForCuriMapping
 *
 */

/*!
 *
 * \fn inline const std::string& curi::plugins::equipment::driverRevision(void)
 *
 * The driver revision is an internal free form string that is
 * generally compiled/hard-coded into the library and describes the revision of the library.
 *
 * \par Example:
 * Taken from theHandler::theHandler() constructor in simulator.cpp
 *
 * \par
 * \dontinclude simulator.cpp
 * \skip theHandler::theHandler
 * \until {
 * \skip driverRevision
 * \until ;
 * \\\\ Other constructor code
 * \code
 * }
 * \endcode
 *
 * \see
 * curi::plugins::equipment::equipment(), driverID(void), driverRevision(const std::string& drID)
 * \n requiredForCuriRobot
 * \n optionalForCuriRobot
 * \n optionalForCuriMapping
 *
 * \todo Generate example that actually uses this function.
 */


/*!
 *
 * \fn inline void curi::plugins::equipment::setErrorBins(int sBin, int hBin)
 *
 * This function sets the bins to use in the event of an unknown condition error such
 * as a system error to use when binning a part that has had the testing aborted.
 *
 * \param[in] sBin
 * The soft bin to use in an abort/system error condition
 *
 * \param[in] hBin
 * The category/hard bin to use in an abort/system error condition
 *
 * \remarks
 * The derived equipment class can set the bins in the constructor or initialization function,
 * however, if the bins are declared in the configuration file, then these values will override
 * those hard-coded in the library.
 *
 * \par Configuration File Setting:
 * \dontinclude curi_conf.xml
 * \skip <Equipment
 * \skip EquipmentName="Simulate Probe"
 * \until ErrorSoftBin
 * \skip /Settings
 * \until /Equipment
 *
 * \par Example:
 * Taken from theHandler::InitEquipment() in simulator.cpp
 *
 * \par
 * \dontinclude simulator.cpp
 * \skip theHandler::InitEquipment
 * \until {
 * \skip setErrorBins
 * \until }
 *
 * \see
 * BinOut(), InitEquipment(), equipment()
 * \n requiredForCuriRobot
 * \n optionalForCuriRobot
 * \n optionalForCuriMapping
 *
 */

/*!
 *
 * \fn inline int curi::plugins::equipment::getSoftErrorBin(void)
 *
 * \returns
 * The error soft bin set in the derived class or the overloaded value from the configuration file.
 *
 * \par Configuration File Setting:
 * \dontinclude curi_conf.xml
 * \skip <Equipment
 * \skip EquipmentName="Simulate Probe"
 * \until ErrorSoftBin
 * \skip /Settings
 * \until /Equipment
 *
 * \see
 * setErrorBins()
 * \n requiredForCuriRobot
 * \n optionalForCuriRobot
 * \n optionalForCuriMapping
 *
 */

/*!
 *
 * \fn inline int curi::plugins::equipment::getHardErrorBin(void)
 *
 * \returns
 * The error hard/category bin set in the derived class or the overloaded value from the configuration file.
 *
 * \par Configuration File Setting:
 * \dontinclude curi_conf.xml
 * \skip <Equipment
 * \skip EquipmentName="Simulate Probe"
 * \until ErrorSoftBin
 * \skip /Settings
 * \until /Equipment
 *
 * \see
 * setErrorBins()
 * \n requiredForCuriRobot
 * \n optionalForCuriRobot
 * \n optionalForCuriMapping
 *
 */





/*!
 * \ingroup requiredForCuriRobot
 *
 * \fn bool curi::plugins::equipment::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
 *
 * Query the robot to see what sites are available to test. If the function queryForEvent() is not
 * overloaded, then this is the main polling function and should inform the CURI system of all events.
 *
 * \param activeDuts
 * A map of site to site ready that is populated by this function to indicate what sites can be tested.
 *
 * \param evt
 * The current status the robot returned, START_LOT, END_MAP etc. If the queryForEvent() function is
 * also used, then this function will only be called after queryForEvent() returns the START_DEVICE event.
 *
 * \returns
 * \onTrue Parts are ready to test.
 * \onFalse No parts are ready to test.
 *
 * \par Example:
 * The following code segment is taken from simulator.cpp and shows how to
 * set all sites available as testable.
 *
 *
 * \dontinclude simulator.cpp
 * \skip theHandler::GetSitesReady
 * \until {
 * \skip i2iMap
 * \until ;
 * \skip for
 * \until }
 * \skip evt
 * \until ;
 * \skip m_curX += m_xStep;
 * \skip return
 * \until }
 *
 * \see
 * queryForEvent(), InterfaceControlEvent, i2iMap
 * \n curi::plugins::equipment
 * \n optionalForCuriRobot
 * \n optionalForCuriMapping
 */

/*!
 * \ingroup requiredForCuriRobot
 *
 * \fn bool curi::plugins::equipment::BinOut(const binInfoArray& binMap)
 *
 * The end of test information is stored in the per site array and may be used to
 * reference information of interest to the Robot.
 *
 * \param[in] binMap
 * Per site binning/end of test information of all synchronous DUTs tested.
 *
 * \returns
 * \onTrue End of test for all synchronous DUTs successfully completed
 * \onFalse Error during binning, will cause alarm.
 *
 * \par Example:
 * The following code segment is taken from simulator.cpp and shows how to
 * emulate binning to a robot and also access some of the test result fields.
 *
 * \dontinclude simulator.cpp
 * \skip theHandler::BinOut
 * \until {
 * \skip binInfoArray
 * \until }
 * \skip return
 * \until }
 *
 * \see
 * binInfo, binInfoArray
 * \n curi::plugins::equipment
 * \n optionalForCuriRobot
 * \n optionalForCuriMapping
 *
 */

/*!
 * \ingroup requiredForCuriRobot
 *
 * \class curi::plugins::equipment_controller
 *
 * \brief Interface class allowing access back into the CURI environment.
 *
 * The equipment_controller gives the equipment derived class a set of methods
 * to communicate events back to CURI. The reference to this class is passed to
 * the derived equipment class during curi_register_equipment() and should be
 * inherited during initialization of any new equipment derived class. The reference
 * passed during initialization should not be stored or accessed outside of the
 * equipment class as the reference is only valid in the context of the equipment
 * derived class.
 *
 * \see curi::plugins::equipment,\n
 * requiredForCuriRobot
 *
 * \section curiVariables Passing Variables Between Modules
 *
 * CURI allows variables to be passed between modules, plugins and other
 * areas that can access the CURI system. In some cases this includes the
 * test program, in others it may be a custom operator interface system.
 *
 * \par Type Casting
 * All CURI variables are stored as stringified representations of their
 * values, i.e., a double is stored as the string "1.234" or "1.234e-6", a bool
 * is stored as "true" or "false" etc. In order to simplify using the variables,
 * a set of wrappers are provided convert to the destination type. Only setS() &
 * getS() set and return values as stored directly in the variable maps.
 *
 * \par Coding with and without wrapper:
 *  With Wrapper:
 * \code
 * {
 *     double dValue = 0.0;
 *     if (ctrl().getD("some timeout", dValue)) {
 *           std::cout << "some timeout: " << dValue std::endl;
 * }
 * \endcode
 * Without Wrapper:
 * \code
 * {
 *     double dValue = 0.0;
 *     std::string strValue;
 *     if (ctrl().getS("some timeout", strValue)) {
 *           if (sscanf(strValue.c_str(), "%lf", &dValue) == 1) { // Scanned one item
 *               std::cout << "some timeout: " << dValue std::endl;
 *           }
 * }
 * \endcode
 *
 * \see
 * setS(), getS(), setL(), getL(), setD(), getD(), setB(), getB()
 *
 */

/*!
 * \ingroup curiEquipCtrlCommsApi
 *
 * \fn bool curi::plugins::equipment_controller::clearAllComms(void)
 *
 * CURI allows for more than one protocol to be associated with 3rd party equipment. This function will
 * call the clear function for each protocol assigned to the equipment.
 *
 * \returns
 * \onTrue All equipment cleared.
 * \onFalse Some equipment could not be cleared.
 *
 * \par Example:
 * If using a multi protocol robot such as that declared in the "Multi Access Robot" outlined in
 * \ref curiMultiAccess
 *
 * \par
 * then
 * \code
 *   ctrl().clearAllComms();
 * \endcode
 * Would call the clear function for each of the interfaces and be equivalent to:
 * \code
 *   ctrl().clearComms(); // The default equipment, same as ctrl().clearComms("GPIB");
 *   ctrl().clearComms("Temperature Unit");
 *   ctrl().clearComms("ETTL Port");
 * \endcode
 *
 * \see
 * clearComms()
 * \n curiConfigFile
 *
 */

/*!
 * \ingroup curiEquipCtrlCommsApi
 *
 * \fn bool curi::plugins::equipment_controller::clearComms(std::string& commsAccessName)
 *
 * All communication protocols have an access ID, using this function directly accesses
 * and clears the protocol stacks associated with the name.
 *
 * \param commsAccessName
 * The Access name used to identify the communications protocol.
 *
 * \returns
 * \onTrue The clear was successful
 * \onFalse The clear failed.
 *
 * \remarks
 * It is better practice to use clearAllComms(), as the access name, which can be changed
 * in the configuration file, is not needed in the clearAllComms() function.
 *
 * \par Example:
 * Using the \ref curiHotkeyAccess as an example, then clearing the communication layer would be as follows:
 *
 * \par
    <b>To directly clear the equipment we can use:</b>
 * \code
 *    ctrl().clearComms("HOTKEY");
 * \endcode
 *
 *\par
 * \b or
 * \code
 *    ctrl().clearAllComms();
 * \endcode
 *
 * \see
 * clearAllComms()
 * \n \ref curiConfigDefaultCommAccess
 * \n curiConfigFile
 *
 */

/*!
 *
 * \fn bool curi::plugins::equipment_controller::sitesSupported(CURI_LONG numberOfSites)
 *
 * \param[in] numberOfSites
 * The number of sites supported by the equipment driver.
 *
 * \returns Sites Supported set in CURI
 * \onTrue
 * \onFalse
 *
 * \par Example:
 * Taken from simulator.cpp
 * \dontinclude simulator.cpp
 * \skip theHandler::StartAutoTest
 * \until {
 * Other setup code, including declaring m_nSites and it's value.
 * \skip sitesSupported
 * \until ;
 * \skip return
 * \until }
 *
 * \see
 * sitesSupported(void),
 * curi::plugins::equipment::StartAutoTest()
 *
 */

/*!
 *
 * \fn CURI_LONG curi::plugins::equipment_controller::sitesSupported(void)
 *
 * \returns
 * The number of sites currently supported by the equipment.
 *
 * \par Example:
 * A general example that could be used in any code:
 * \code
 *     CURI_LONG nSites = ctrl().sitesSupported();
 * \endcode
 * or...
 * \code
 *     if (ctrl().sitesSupported() > MAX_ALLOWED_SITES) errorOutFunc();
 * \endcode
 *
 * \see
 * sitesSupported(CURI_LONG numberOfSites);
 *
 */

/*!
 *
 * \fn CURI_LONG curi::plugins::equipment_controller::testerAsyncGroupSize(void)
 *
 * Each asynchronous group will contain an equal number of synchronous sites.
 * The total number of sites supported is the product of sync & async groups.

 *
 * \returns
 * The number of asynchronous groups supported by the Tester.
 *
 * \remarks
 * Many testers only have one asynchronous group, containing all
 * sites, some have hardware (eg Kalos) that allow full asynchronous test.
 * There are however, other methods where a tester may support pseudo
 * asynchronous groupings, the most notable being the case of Ping-Pong
 * test methods.
 *
 * \par Example:
 * A general example that could be used in any code, taken from simulator.cpp:
 * \dontinclude simulator.cpp
 * \skip theHandler::StartAutoTest
 * \until {
 * Get the sync & async group info:
 * \skip m_xStep
 * \until m_yStep
 * The simulator uses the sync and async groups to set the multisite
 * box shape:
 * \skip for
 * \until return
 * \skipline }
 *
 * \see
 * testerSyncGroupSize(), sitesSupported(CURI_LONG numberOfSites),
 * sitesSupported(void)
 *
 */

/*!
 *
 * \fn CURI_LONG curi::plugins::equipment_controller::testerSyncGroupSize(void)
 *
 * The number of sites that share the same start of test signal and must be
 * binned out together is a single synchronous group
 *
 * \returns
 * The number of synchronous sites in a group.
 *
 * \remarks
 * The number of sites that share a test start signal is not always the same
 * as the number of sites ready to test. Sites 1 through 4 can all share a test
 * start event, however, for example, sites 1 & 2 may only be ready to test.
 * In this case, sites 3 & 4 will not be checked for a ready to test until
 * the shared bin out of sites 1 & 2 is completed.
 *
 *
 * \par Example:
 * A general example that could be used in any code, taken from simulator.cpp:
 * \dontinclude simulator.cpp
 * \skip theHandler::StartAutoTest
 * \until {
 * Get the sync & async group info:
 * \skip m_xStep
 * \until m_yStep
 * The simulator uses the sync and async groups to set the multisite
 * box shape:
 * \skip for
 * \until return
 * \skipline }
 *
 * \see
 * testerAsyncGroupSize(), sitesSupported(CURI_LONG numberOfSites),
 * sitesSupported(void)
 *
 */

/*!
 * \fn bool curi::plugins::equipment_controller::setS(const std::string& token, const std::string& value)
 *
 * \param[in] token
 * The case sensitive token to set.
 *
 * \param[in] value
 * The string value to assign to  token.
 *
 * \returns
 * \onTrue The token has been updated/created with the new value.
 * \onFalse The token could not be found/created/updated.
 *
 * \see
 * \ref curiVariables\n
 * getS(), setL(), getL(), setD(), getD(), setB(), getB()
 *
 */

/*!
 * \fn bool curi::plugins::equipment_controller::getS(const std::string& token, std::string& value)
 *
 * \param[in] token
 * The case sensitive token to get.
 *
 * \param value
 * Location where to place the value of token
 *
 * \returns
 * \onTrue The token exists and value has been updated.
 * \onFalse The token does not exist.
 *
 * \see
 * \ref curiVariables\n
 * setS(), setL(), getL(), setD(), getD(), setB(), getB()
 *
 */

/*!
 *
 * \fn bool curi::plugins::equipment_controller::setL(const std::string& token, CURI_LONG value)
 *
 * All CURI variables are stringified token/value pairs, this is a wrapper
 * function to convert and set a token to a stringified CURI_LONG value.
 *
 * \param[in] token
 * The case sensitive token to set.
 *
 * \param[in] value
 * The CURI_LONG value to assign to token.
 *
 * \returns
 * \onTrue The token has been updated/created with the new value.
 * \onFalse The token could not be found/created/updated.
 *
 * \see
 * \ref curiVariables\n
 * setS(), getS(), getL(), setD(), getD(), setB(), getB()
 *
 */

/*!
 * \fn bool curi::plugins::equipment_controller::getL(const std::string& token, CURI_LONG& value)
 *
 * All CURI variables are stringified token/value pairs, this is a wrapper
 * function to get the string value of token and convert it to a CURI_LONG value.
 *
 * \param[in] token
 * The case sensitive token to get.
 *
 * \param value
 * Location where to place the value of token
 *
 * \returns
 * \onTrue The token exists and value has been updated.
 * \onFalse The token does not exist or could not be converted to a CURI_LONG.
 *
 * \see
 * \ref curiVariables\n
 * setS(), getS(), setL(), setD(), getD(), setB(), getB()
 *
 */

/*!
 *
 * \fn bool curi::plugins::equipment_controller::setD(const std::string& token, double value)
 *
 * All CURI variables are stringified token/value pairs, this is a wrapper
 * function to convert and set a token to a stringified double
 * (engineering notation) value.
 *
 *
 * \param[in] token
 * The case sensitive token to set.
 *
 * \param[in] value
 * The double value to assign to token.
 *
 * \returns
 * \onTrue The token has been updated/created with the new value.
 * \onFalse The token could not be found/created/updated.
 *
 * \see
 * \ref curiVariables\n
 * setS(), getS(), setL(), getL(), getD(), setB(), getB()
 *
 */

/*!
 * \fn bool curi::plugins::equipment_controller::getD(const std::string& token, double& value)
 *
 * All CURI variables are stringified token/value pairs, this is a wrapper
 * function to get the string value of token and convert it to a double value.
 *
 * \param[in] token
 * The case sensitive token to get.
 *
 * \param value
 * Location where to place the value of token
 *
 * \returns
 * \onTrue The token exists and value has been updated.
 * \onFalse The token does not exist or could not be converted to a double.
 *
 * \see
 * \ref curiVariables\n
 * setS(), getS(), setL(), getL(), setD(), setB(), getB()
 *
 */

/*!
 *
 * \fn bool curi::plugins::equipment_controller::setB(const std::string& token, bool value)
 *
 * All CURI variables are stringified token/value pairs, this is a wrapper
 * function to convert and set a token to a stringified boolean ("true"/"false")
 * value.
 *
 * \param[in] token
 * The case sensitive token to set.
 *
 * \param[in] value
 * The double value to assign to token.
 *
 * \returns
 * \onTrue The token has been updated/created with the new value.
 * \onFalse The token could not be found/created/updated.
 *
 * \see
 * \ref curiVariables\n
 * setS(), getS(), setL(), getL(), setD(), getD(), getB()
 *
 */

/*!
 * \fn bool curi::plugins::equipment_controller::getB(const std::string& token, bool& value)
 *
 * All CURI variables are stringified token/value pairs, this is a wrapper
 * function to get the string value of token and convert it to a boolean value.\n
 * Acceptable values of "true" are (case insensitive): true, yes, on, 1.\n
 * All others & value not set are considered false.
 *
 * \param[in] token
 * The case sensitive token to get.
 *
 * \param value
 * Location where to place the value of token
 *
 * \returns
 * \onTrue The token exists and value has been updated.
 * \onFalse The token does not exist or could not be converted to a boolean.
 *
 * \see
 * \ref curiVariables\n
 * setS(), getS(), setL(), getL(), setD(), getD(), setB()
 *
 */

/*!
 * \ingroup curiEquipCtrlCommsApi
 *
 * \fn bool curi::plugins::equipment_controller::curiRead(std::string& curiReply)
 *
 * \param curiReply
 * A pass by reference string to hold the return value of the read operation.
 *
 * \returns
 * \onTrue The read succeeded and curiReply contains valid data.
 * \onFalse The read operation failed, either due to lack of data or some other reason.
 *
 * \par Example:
 * Taken from GetSitesReady() in ismeca_tll.cpp
 * \dontinclude ismeca_ttl.cpp
 * \skip c_ismeca_ttl::GetSitesReady
 * \until return true
 * \until }
 *
 * \see
 * curiRead(std::string& curiReply, std::string& commsAccessName)
 * \n curiConfigFile
 *
 */

/*!
 * \ingroup curiEquipCtrlCommsApi
 *
 * \fn bool curi::plugins::equipment_controller::curiRead(std::string& curiReply, std::string& commsAccessName)
 *
 * \param curiReply
 * A pass by reference string to hold the return value of the read operation.
 *
 * \param commsAccessName
 * The "AccessName" to use for the read operation.
 *
 * \returns
 * \onTrue The read succeeded and curiReply contains valid data.
 * \onFalse The read operation failed, either due to lack of data or some other reason.
 *
 * \remarks
 * The "AccessName" is a free form string declared in the configuration file.
 *
 * \par Example:
 * Taken from GetSitesReady() in ismeca_tll.cpp
 * \dontinclude ismeca_ttl.cpp
 * \skip c_ismeca_ttl::GetSitesReady
 * \until readVal
 * Instead of using the default communications protocol, we could name it here:
 * \code
 *     if (!ctrl().curiRead(readVal, "TTL")) return false;
 * \endcode
 * The rest of the function is the same as that used in the curiRead() example.
 * \skip unsigned
 * \until }
 *
 * \see
 * curiRead()
 * \n \ref curiConfigDefaultCommAccess
 * \n curiConfigFile
 *
 */

/*!
 * \ingroup curiEquipCtrlCommsApi
 *
 * \fn bool curi::plugins::equipment_controller::curiWrite(const std::string& curiCmd)
 *
 * The curiWrite() function will send data to the default communications protocol layer
 * and not wait for any reply. If the write generates a response from the remote equipment,
 * it is up to the user to poll and handle this response correctly.
 *
 * \param[in] curiCmd
 * A pass by reference string with the date for the write operation.
 *
 * \returns
 * \onTrue The write succeeded.
 * \onFalse The write operation failed, either due to lack of data or some other reason.
 *
 * \par Example:
 * Taken from BinOut() in ismeca_tll.cpp
 * \dontinclude ismeca_ttl.cpp
 * \skip c_ismeca_ttl::BinOut
 * \until {
 * The Binning routine would create output string desired.
 * \code
 *     std::string binStr;
 *     //// Build up binStr to be the output for binning, eg binStr = "0xFA";
 * \endcode
 * Once the output string is completed, send it to the port without waiting for a reply.
 * \skip curiWrite
 * \until ;
 * \skip return
 * \until }
 *
 * \see
 * curiWrite(const std::string& curiCmd, std::string& commsAccessName)
 * \n \ref curiConfigDefaultCommAccess
 * \n curiConfigFile
 *
 */

/*!
 * \ingroup curiEquipCtrlCommsApi
 *
 * \fn bool curi::plugins::equipment_controller::curiWrite(const std::string &curiCmd, const std::string &commsAccessName)=0
 *
 * The curiWrite() function will send data to the named communications protocol layer
 * and not wait for any reply. If the write generates a response from the remote equipment,
 * it is up to the user to poll and handle this response correctly.
 *
 * \param[in] curiCmd
 * A pass by reference string with the date for the write operation.
 *
 * \param commsAccessName
 * The "AccessName" to use for the write operation.
 *
 * \returns
 * \onTrue The write succeeded.
 * \onFalse The write operation failed, either due to lack of data or some other reason.
 *
 * \remarks
 * The "AccessName" is a free form string declared in the configuration file.
 *
 * \par Example:
 * Taken from BinOut() in ismeca_tll.cpp
 * \dontinclude ismeca_ttl.cpp
 * \skip c_ismeca_ttl::BinOut
 * \until {
 * The Binning routine would create output string desired.
 * \code
 *     std::string binStr;
 *     //// Build up binStr to be the output for binning, eg binStr = "0xFA";
 * \endcode
 * Once the output string is completed, send it to the Named port without waiting for a reply.
 * \code
 *     ctrl().curiWrite(binStr, "TTL");
 *     return true;
 * \endcode
 *
 * \see
 * curiWrite()
 * \n \ref curiConfigDefaultCommAccess
 * \n curiConfigFile
 *
 */

/*!
 * \ingroup curiEquipCtrlCommsApi
 *
 * \fn bool curi::plugins::equipment_controller::curiQuery(const std::string& curiCmd, std::string& curiReply)
 *
 * In it's simplest form, a query performs a curiWrite() followed by a curiRead(). However, depending
 * on the protocol layer, there may be extra steps to the query, such as perform a serial poll,
 * switch a bus direction etc. that are performed in the background in order to allow the query
 * to function as a single command. In most cases, performing a query will always be easier than
 * the user directly specifying the steps required between the write and read, as these steps can
 * depend on the communications protocol in use.
 *
 * \param[in] curiCmd
 * A pass by reference string with the date for the write operation.
 *
 * \param curiReply
 * A pass by reference string to hold the return value of the read operation.
 *
 * \returns
 * \onTrue The query succeeded.
 * \onFalse The query operation failed, either due to lack of data or some other reason.
 *
 * \remarks
 * It is better practice to use curiQuery() instead of curiWrite() & curiRead() as this
 * allows the communications protocol to more easily switched as needed
 * (eg. GPIB vs. RS232 vs. TCP/IP).
 *
 * \see
 * curiWrite()
 * \n \ref curiConfigDefaultCommAccess
 * \n curiConfigFile
 *
 * \todo Complete the example for curiQuery or delete this reference.
 *
 */

/*!
 * \ingroup curiEquipCtrlCommsApi
 *
 * \fn bool curi::plugins::equipment_controller::curiQuery(const std::string& curiCmd, std::string& curiReply, std::string& commsAccessName)
 *
 * In it's simplest form, a query performs a curiWrite() followed by a curiRead() on a named
 * communications protocol layer. However, depending
 * on the protocol layer, there may be extra steps to the query, such as perform a serial poll,
 * switch a bus direction etc. that are performed in the background in order to allow the query
 * to function as a single command. In most cases, performing a query will always be easier than
 * the user directly specifying the steps required between the write and read, as these steps can
 * depend on the communications protocol in use.
 *
 * \param[in] curiCmd
 * A pass by reference string with the date for the write operation.
 *
 * \param curiReply
 * A pass by reference string to hold the return value of the read operation.
 *
 * \param commsAccessName
 * The "AccessName" to use for the query operation.
 *
 * \returns
 * \onTrue The query succeeded.
 * \onFalse The query operation failed, either due to lack of data or some other reason.
 *
 * \remarks
 * It is better practice to use curiQuery() instead of curiWrite() & curiRead() as this
 * allows the communications protocol to more easily switched as needed
 * (eg. GPIB vs. RS232 vs. TCP/IP).
 *
 * \see
 * curiQuery(),\n
 * \n \ref curiConfigDefaultCommAccess
 * \n curiConfigFile
 *
 * \todo Complete the example for curiQuery or delete this reference.
 *
 */

/*!
 * \ingroup curiEquipCtrlCommsApi
 *
 * \fn bool curi::plugins::equipment_controller::directCommand(const std::string& command, CURI_LONG& curiReply)
 *
 * In order to support the many differing commands that each protocol can support, a
 * generic direct_command is made available. If the communications protocol supports the
 * command, then it will be performed, otherwise the function will return false. This keeps
 * the api simple and compatible with all communication layers.
 *
 * \param[in] command
 * The Direct Command to execute. The available commands differ per communications type.
 *
 * \param curiReply
 * The reply to the direct command execution.
 *
 * \returns
 * \onTrue The direct command completed successfully.
 * \onFalse The direct command does not exist or did not complete.
 *
 * \remarks
 *
 * \see
 * directCommand(const std::string& command, std::string& curiReply),
 * \n directCommand(const std::string& command, unsigned char& curiReply),
 * \n \ref curiConfigDefaultCommAccess
 * \n curiConfigFile
 *
 * \todo Complete the comments for directCommand or delete this reference.
 *
 */

/*!
 * \ingroup curiEquipCtrlCommsApi
 *
 * \fn bool curi::plugins::equipment_controller::directCommand(const std::string& command, CURI_LONG& curiReply, std::string& commsAccessName)
 *
 * In order to support the many differing commands that each protocol can support, a
 * generic direct_command is made available. If the communications protocol supports the
 * command, then it will be performed, otherwise the function will return false. This keeps
 * the api simple and compatible with all communication layers.
 *
 * \param[in] command
 * The Direct Command to execute. The available commands differ per communications type.
 *
 * \param curiReply
 * The reply to the direct command execution.
 *
 * \param commsAccessName
 * The "AccessName" to use for the query operation.
 *
 * \returns
 * \onTrue The direct command completed successfully.
 * \onFalse The direct command does not exist or did not complete.
 *
 * \remarks
 *
 * \see
 * directCommand(const std::string& command, std::string& curiReply, std::string& commsAccessName),
 * \n directCommand(const std::string& command, unsigned char& curiReply, std::string& commsAccessName),
 * \n \ref curiConfigDefaultCommAccess
 * \n curiConfigFile
 *
 * \todo Complete the comments for directCommand or delete this reference.
 *
 */

/*!
 * \ingroup curiEquipCtrlCommsApi
 *
 * \fn bool curi::plugins::equipment_controller::directCommand(const std::string& command, unsigned char& curiReply)
 *
 * In order to support the many differing commands that each protocol can support, a
 * generic direct_command is made available. If the communications protocol supports the
 * command, then it will be performed, otherwise the function will return false. This keeps
 * the api simple and compatible with all communication layers.
 *
 * \param[in] command
 * The Direct Command to execute. The available commands differ per communications type.
 *
 * \param curiReply
 * The reply to the direct command execution.
 *
 * \returns
 * \onTrue The direct command completed successfully.
 * \onFalse The direct command does not exist or did not complete.
 *
 * \remarks
 *
 * \see
 * directCommand(const std::string& command, std::string& curiReply),
 * \n directCommand(const std::string& command, CURI_LONG& curiReply),
 * \n \ref curiConfigDefaultCommAccess
 * \n curiConfigFile
 *
 * \todo Complete the comments for directCommand or delete this reference.
 *
 */

/*!
 * \ingroup curiEquipCtrlCommsApi
 *
 * \fn bool curi::plugins::equipment_controller::directCommand(const std::string& command, unsigned char& curiReply, std::string& commsAccessName)
 *
 * In order to support the many differing commands that each protocol can support, a
 * generic direct_command is made available. If the communications protocol supports the
 * command, then it will be performed, otherwise the function will return false. This keeps
 * the api simple and compatible with all communication layers.
 *
 * \param[in] command
 * The Direct Command to execute. The available commands differ per communications type.
 *
 * \param curiReply
 * The reply to the direct command execution.
 *
 * \param commsAccessName
 * The "AccessName" to use for the query operation.
 *
 * \returns
 * \onTrue The direct command completed successfully.
 * \onFalse The direct command does not exist or did not complete.
 *
 * \remarks
 *
 * \see
 * directCommand(const std::string& command, std::string& curiReply, std::string& commsAccessName),
 * \n directCommand(const std::string& command, CURI_LONG& curiReply, std::string& commsAccessName),
 * \n \ref curiConfigDefaultCommAccess
 * \n curiConfigFile
 *
 * \todo Complete the comments for directCommand or delete this reference.
 *
 */

/*!
 * \ingroup curiEquipCtrlCommsApi
 *
 * \fn bool curi::plugins::equipment_controller::directCommand(const std::string& command, std::string& curiReply)
 *
 * In order to support the many differing commands that each protocol can support, a
 * generic direct_command is made available. If the communications protocol supports the
 * command, then it will be performed, otherwise the function will return false. This keeps
 * the api simple and compatible with all communication layers.
 *
 * \param[in] command
 * The Direct Command to execute. The available commands differ per communications type.
 *
 * \param curiReply
 * The reply to the direct command execution.
 *
 * \returns
 * \onTrue The direct command completed successfully.
 * \onFalse The direct command does not exist or did not complete.
 *
 * \remarks
 *
 * \see
 * directCommand(const std::string& command, CURI_LONG& curiReply),
 * \n directCommand(const std::string& command, unsigned char& curiReply),
 * \n \ref curiConfigDefaultCommAccess
 * \n curiConfigFile
 *
 * \todo Complete the comments for directCommand or delete this reference.
 *
 */

/*!
 * \ingroup curiEquipCtrlCommsApi
 *
 * \fn bool curi::plugins::equipment_controller::directCommand(const std::string& command, std::string& curiReply, std::string& commsAccessName)
 *
 * In order to support the many differing commands that each protocol can support, a
 * generic direct_command is made available. If the communications protocol supports the
 * command, then it will be performed, otherwise the function will return false. This keeps
 * the api simple and compatible with all communication layers.
 *
 * \param[in] command
 * The Direct Command to execute. The available commands differ per communications type.
 *
 * \param curiReply
 * The reply to the direct command execution.
 *
 * \param commsAccessName
 * The "AccessName" to use for the query operation.
 *
 * \returns
 * \onTrue The direct command completed successfully.
 * \onFalse The direct command does not exist or did not complete.
 *
 * \remarks
 *
 * \see
 * directCommand(const std::string& command, CURI_LONG& curiReply, std::string& commsAccessName),
 * \n directCommand(const std::string& command, unsigned char& curiReply, std::string& commsAccessName),
 * \n \ref curiConfigDefaultCommAccess
 * \n curiConfigFile
 *
 * \todo Complete the comments for directCommand or delete this reference.
 *
 */

/*!
 *
 * \fn const std::string& curi::plugins::equipment_controller::communicationsSetting(const std::string& whichSetting, const std::string& setTo)
 *
 * This function will trigger the curi::plugins::comms::settingUpdated(const std::string& token) event in the default communications module.
 * It is a method for the equipment to register a communications setting.
 *
 * \param[in] whichSetting
 * The case sensitive token to set.
 *
 * \param[in] setTo
 * The string value to assign to  token.
 *
 * \returns
 * \onTrue The token has been updated/created with the new value.
 * \onFalse The token could not be found/created/updated.
 *
 * \remarks
 * Communication modules are able to access the variable tables as described in \ref curiVariables, this function creates an event that
 * communications module can use to update settings.
 *
 * \par Example:
 * Taken from InitEquipment() in ismeca_tll.cpp
 * \dontinclude ismeca_ttl.cpp
 * \skip class c_ismeca_ttl
 * \until {
 * \skip public
 * \until return true;
 * \skipline };
 *
 * \see
 * \ref curiVariables\n
 * communicationsSetting(const std::string& whichSetting, const std::string& setTo, std::string& commsAccessName)
 *
 */

/*!
 *
 * \fn const std::string& curi::plugins::equipment_controller::communicationsSetting(const std::string& whichSetting, const std::string& setTo, std::string& commsAccessName)
 *
 * This function will trigger the curi::plugins::comms::settingUpdated(const std::string& token) event in the named communications module.
 * It is a method for the equipment to register a communications setting.
 *
 *
 * \param[in] whichSetting
 * The case sensitive token to set.
 *
 * \param[in] setTo
 * The string value to assign to token.
 *
 * \param commsAccessName
 * The "AccessName" to use for the setting update operation.
 *
 * \returns
 * \onTrue The token has been updated/created with the new value.
 * \onFalse The token could not be found/created/updated.
 *
 * \remarks
 * Communication modules are able to access the variable tables as described in the \ref curiVariables, this function creates and event that
 * communications module can use to update settings.
 * The "AccessName" is a free form string declared in the configuration file.
 *
 * \par Example:
 * Taken from InitEquipment() in ismeca_tll.cpp
 * \dontinclude ismeca_ttl.cpp
 * \skip class c_ismeca_ttl
 * \until {
 * \skip public
 * \until sitesSupported
 * Use the named access instead of the default Access:
 * \code
 *         ctrl().communicationsSetting("READ_MODE", "STROBE_READ", "TTL");
 *         return true;
 *     }
 * };
 * \endcode
 *
 * \see
 * \n \ref curiConfigDefaultCommAccess
 * \n curiConfigFile
 * \n \ref curiVariables
 * \n communicationsSetting(const std::string& whichSetting, const std::string& setTo)
 *
 */

/*!
 *
 * \ingroup describeMapping
 *
 * \fn bool curi::plugins::equipment_controller::isMapping(void)
 *
 * Mapping equipment is any equipment that provides Map Names, Numbers and x/y/z coordinates.
 * Not all equipment that can produce map information may be used in such a manner. An example
 * of this is a prober that is communicating via TTL. In this case, the prober is capable of
 * producing mapping information, however the equipment driver is not able to read this information.
 * Hence it would return false to this query.
 *
 * \returns
 * \onTrue Equipment is mapping equipment
 * \onFalse Not mapping equipment.
 *
 * \par Example:
 * Taken from GetSitesReady() in simulator.cpp
 * \dontinclude simulator.cpp
 * \skip theHandler::GetSitesReady
 * \until START_DEVICE
 * \until }
 * \skip return (START_DEVICE == evt);
 * \skipline }
 *
 * \see
 * isMapping(bool b) \n
 * optionalForCuriMapping
 *
 */

/*!
 *
 * \ingroup describeMapping
 *
 * \fn bool curi::plugins::equipment_controller::isMapping(bool b)
 *
 * Mapping equipment is any equipment that provides Map Names, Numbers and x/y/z coordinates.
 *
 * \param[in] b
 * Specify if is a mapping driver (true) or not (false).
 *
 * \returns
 * \onTrue Equipment is mapping equipment
 * \onFalse Not mapping equipment.
 *
 * \see
 * isMapping(void) \n
 * optionalForCuriMapping
 *
 */

/*!
 *
 * \ingroup describeMapping
 *
 * \fn bool curi::plugins::equipment_controller::setMapSize_uM(double waferSize)
 *
 * Some probers use different size systems for different data points, eg, 8 inches for
 * wafer size, 2048mil for die size. To simplify the system, CURI only uses microMeters and
 * all values describing size with respect to a mapping space should be converted to this
 * size system.
 *
 * \param[in] waferSize
 * Size of wafer in Micro Meters
 *
 * \returns
 * \onTrue The size has been set
 * \onFalse An error occurred while setting the size.
 *
 * \remarks
 * All sizes are in uMeters to keep one metric system. So to convert from inches:\n
 * 8 inch = 8 * 2.54 (to centimeters) * 1e4 (to microMeters) = 203200
 *
 * \see
 * mapDieSize(),
 * isMapping(void) \n
 *
 */

/*!
 *
 * \ingroup describeMapping
 *
 * \fn bool curi::plugins::equipment_controller::mapDieSize(double xSize, double ySize, double zSize = 0.0)
 *
 * Some probers use different size systems for different data points, eg, 8 inches for
 * wafer size, 2048mil for die size. To simplify the system, CURI only uses microMeters and
 * all values describing size with respect to a mapping space should be converted to this
 * size system.
 *
 * \param[in] xSize
 * The x size of the die in microMeters.
 *
 * \param[in] ySize
 * The y size of the die in microMeters.
 *
 * \param[in] zSize
 * The z (or micro step) size of the die in microMeters.
 *
 * \returns
 * \onTrue The size has been set
 * \onFalse An error occurred while setting the size.
 *
 * \see
 * setMapSize_uM(),
 * isMapping(void)
 *
 */

/*!
 *
 * \ingroup describeMapping
 *
 * \fn bool curi::plugins::equipment_controller::mapOriginPosition(double originPosition)
 *
 * The origin Position is the rotation angle (0-360) of a standard cartesian plane
 * in a clockwise direction
 *
 * \image html rotations.jpg "Common rotation angles"
 *
 * \param[in] originPosition
 * The rotation angle
 *
 * \returns
 * \onTrue Rotation set
 * \onFalse Rotation angle could not be set.
 *
 * \par Example:
 * Taken from simulator.cpp
 * \dontinclude simulator.cpp
 * \skip theHandler::StartAutoTest
 * \until {
 * \skip mapOriginPosition
 * \until ;
 * \skip return
 * \skipline }
 *
 * \see
 * mapFlatPosition(), siteOffset(), mapSiteOffsetTranslation()
 *
 */

/*!
 *
 * \ingroup describeMapping
 *
 * \fn bool curi::plugins::equipment_controller::mapFlatPosition(double rotation)
 *
 * Rotation of flat position or notch of a wafer, _clockwise_.
 * 0.0 is flat at bottom of wafer
 * \image html flat.jpg "Common flat angles"
 *
 * \param[in] rotation
 * Angel of rotation of flat in a clockwise rotation
 *
 * \returns
 * \onTrue Flat angle set.
 * \onFalse Flat angle not set
 *
 * \par Example:
 * Taken from simulator.cpp
 * \dontinclude simulator.cpp
 * \skip theHandler::StartAutoTest
 * \until {
 * \skip mapFlatPosition
 * \until ;
 * \skip return
 * \skipline }
 *
 * \see
 * mapOriginPosition(), siteOffset(), mapSiteOffsetTranslation()
 *
 */

/*!
 *
 * \ingroup describeMapping
 *
 * \fn bool curi::plugins::equipment_controller::siteOffset(CURI_LONG site, CURI_LONG x, CURI_LONG y, CURI_LONG z = 0)
 *
 * Mapping equipment is able to track devices in 3D space. To reduce to overhead
 * during test, only the coordinates of the first site are transmitted. In multi-site device test, the
 * coordinates for sites 2 -> max Sites are calculated from the first site and the siteOffset.
 *
 * \param[in] site
 * The site for which the offsets apply
 *
 * \param[in] x
 * Site N's X offset from the first site
 *
 * \param[in] y
 * Site N's Y offset from the first site
 *
 * \param[in] z
 * Site N's Z offset from the first site
 *
 * \returns
 * \onTrue Offset set
 * \onFalse Failed to set site offset.
 *
 * \par Example:
 * \image html siteOffset.jpg "Example Multi-site configuration"
 * \code
 * bool theHandler::StartAutoTest(void)
 * {
 *      ctrl().siteOffset(2, 1, 1, 0); // No Z
 *      ctrl().siteOffset(3, 2, 0, 0); // No Z
 *      ctrl().siteOffset(4, 3, 1, 0); // No Z
 *      return true;
 * }
 * \endcode
 *
 * \see
 * mapSiteCoOrds(), getMapSiteCoOrds(), mapSiteOffsetTranslation(), useXmlLocationCode()
 *
 */

/*!
 *
 * \ingroup describeMapping
 *
 * \fn bool curi::plugins::equipment_controller::mapSiteCoOrds(CURI_LONG x, CURI_LONG y, CURI_LONG z = 0)
 *
 * \param[in] x
 * X coordinate of Device Under Test.
 *
 * \param[in] y
 * Y coordinate of Device Under Test.
 *
 * \param[in] z
 * Z coordinate of Device Under Test, Defaults to 0
 *
 * \returns
 * \onTrue Coordinates updated
 * \onFalse Failed to update coordinates.
 *
 * \remarks
 * This function is not needed if the equipment driver provides the callback function
 * getFirstSiteCoOrdinates().
 *
 * \par Example:
 * Taken from simulator.cpp
 * \dontinclude simulator.cpp
 * \skip theHandler::GetSitesReady
 * \until {
 * \skip mapSiteCoOrds
 * \until ;
 * \skip return
 * \until }
 *
 * \see
 * curi::plugins::equipment::getFirstSiteCoOrdinates(),
 * siteOffset(), getMapSiteCoOrds(), mapSiteOffsetTranslation(), useXmlLocationCode()
 *
 */

/*!
 *
 * \ingroup describeMapping
 *
 * \fn bool curi::plugins::equipment_controller::mapSiteCoOrds(CURI_LONG site, CURI_LONG x, CURI_LONG y, CURI_LONG z)
 *
 * This version of the function sets the coordinates for a particular site. This function is
 * targeted for directed test/retest usage, for example, if directed test is in use and site 4 is
 * being retested at x=3, y=5, then we would call this function so as to not need to calculate the first
 * site reference\n
 * NOTE: All other sites will be updated with respect to the offsets set in siteOffset().
 *
 * \param[in] site
 * The site for which the coordinates reference.
 *
 * \param[in] x
 * X coordinate of Device Under Test
 *
 * \param[in] y
 * Y coordinate of Device Under Test
 *
 * \param[in] z
 * Z coordinate of Device Under Test
 *
 * \returns
 * \onTrue Site set
 * \onFalse Failed to set coordinates
 *
 * \see
 * curi::plugins::equipment::getFirstSiteCoOrdinates(),
 * siteOffset(), getMapSiteCoOrds(), mapSiteOffsetTranslation(), useXmlLocationCode()
 *
 */

/*!
 *
 * \ingroup describeMapping
 *
 * \fn bool curi::plugins::equipment_controller::getMapSiteCoOrds(CURI_LONG site, CURI_LONG& x, CURI_LONG& y, CURI_LONG& z)
 *
 * \param[in] site
 * The site to retrieve the coordinates of the device under test.
 *
 * \param x
 * A Pass by reference CURI_LONG for the DUT X location
 *
 * \param y
 * A Pass by reference CURI_LONG for the DUT Y location
 *
 * \param z
 * A Pass by reference CURI_LONG for the DUT Z location
 *
 * \returns
 * \onTrue coordinates returned.
 * \onFalse Failed to get site coordinates.
 *
 * \par Example:
 * Taken from simulator.cpp, shows how the simulator tests for on-wafer conditions.
 * \dontinclude simulator.cpp
 * \skip theHandler::GetSitesReady
 * \until {
 * \skip mapSiteCoOrds
 * \until START_DEVICE
 * \skipline }
 * \skipline }
 * \skipline }
 * \skip return
 * \until }
 *
 * \see
 * curi::plugins::equipment::getFirstSiteCoOrdinates(),
 * siteOffset(), mapSiteCoOrds(), mapSiteOffsetTranslation(), useXmlLocationCode()
 *
 */

/*!
 *
 * \ingroup describeMapping
 *
 * \fn bool curi::plugins::equipment_controller::mapSiteOffsetTranslation(CURI_LONG x, CURI_LONG y, CURI_LONG z)
 *
 * Some mapping equipment return site offsets with the origin in a different location from bottom left.
 * This function allows the site offsets to be directly used and then translated over to the CURI
 * coordinate system.
 *
 * \param[in] x
 * Multiplier for X coordinates.
 *
 * \param[in] y
 * Multiplier for Y coordinates.
 *
 * \param[in] z
 * Multiplier for Z coordinates.
 *
 * \returns
 * \onTrue Site Offsets translated.
 * \onFalse Failed to translate coordinate system
 *
 * \par Example:
 * Flip all the y coordinates around the axis.
 * \code
 *  ctrl().mapSiteOffsetTranslation(1, -1, 1);
 * \endcode
 *
 * \see
 * siteOffset(), useXmlLocationCode()
 *
 */

/*!
 *
 * \ingroup describeMapping
 *
 * \fn bool curi::plugins::equipment_controller::useXmlLocationCode(const std::string& code)
 *
 * Some third party equipment do not return site offset information directly, instead they pass a location
 * code and this must be used as a lookup reference to calculate the site offsets.
 *
 * \param[in] code
 * The lookup code (string) to search for in an xml file.
 *
 * \returns
 * \onTrue The code was found in the xml file and the site offsets have been applied.
 * \onFalse The lookup failed. Site offset data is incorrect, the system can only test single site.
 *
 * \see
 * curi::plugins::equipment::getFirstSiteCoOrdinates(),
 * siteOffset(), mapSiteCoOrds(), getMapSiteCoOrds(), mapSiteOffsetTranslation()
 *
 */


