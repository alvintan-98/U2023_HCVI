/*!
 * \addtogroup geringerDriver geringer
 * \ingroup curiEquipModules
 *
 * \section curigeringerDriver geringer Module
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH>Communication Layer<TH>Mapping
 * <TR><TD>\ref curiTCPIPComms and \ref curiSerialComms <TD>No
 * </TABLE><br>
 * 
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">geringer Specific Settings
 * <TR><TH>Setting Token<th>Type</th><TH>Default Value<TH>Description
 * <tr><td>Sites Supported</td>       <td>long</td><td>16</td>  <td>Max number of supported sites.</td></tr>
 * <tr><td>ShowDebugInfo</td>         <td>bool</td><td>FALSE</td>  <td>Extra debug info is sent to stdout</td></tr>
 * <tr><td>ShowRS232Comms</td>        <td>bool</td><td>FALSE</td>  <td>RS232 comms is sent to stdout. Set both "Geringer Master" and "Geringer" to the same value</td></tr>
 * <tr><td>Mode</td>                  <td>string</td><td>""</td>  <td>"MASTER", or "SLAVE"</td></tr>
 * <tr><td>DirectLoad</td>            <td>string</td><td>""</td>  <td> </td></tr>
 * <tr><td>SPECIAL_2SOCKETS_1SITE</td><td>bool</td><td>FALSE</td>  <td>special handling condition when the LL command contains 2 sockets and 1 site</td></tr>
 * <tr><td>Error Status</td>          <td>string</td><td>""</td>  <td>Error message string</td></tr>
 * <tr><td>Lot Start Allowed</td>     <td>bool</td><td>FALSE</td>  <td>  </td></tr>
 * <tr><td>Lot Load Status</td>       <td>string</td><td>"Waiting for lot"</td>  <td>lot message string</td></tr>
 * <tr><td>Hostname</td>              <td>string</td><td>"localhost"</td>  <td>   </td></tr>
 * </TABLE>
 *
 * \sa \ref curiAllEquipSettings
 *
 * <TABLE border="1" frame="box" rules="all">
 * <TR><TH colspan="100%">Settings Retrieved from Robot
 * <TR><TH>Setting Token<th>Type</th><TH>Description
 * <tr><td>Equipment Model</td><td>string</td><td>Equipment Model</td></tr>
 * <tr><td>Lot Load Status</td><td>string</td><td>lot message string</td></tr>
 * <tr><td>DirectLoad</td><td>string</td><td> </td></tr>
 * <tr><td>Error Status</td><td>string</td><td>Error message string</td></tr>
 * <tr><td>Device ID</td><td>string</td><td>Device ID</td></tr>
 * <tr><td>Sockets</td><td>string</td><td>This is a flag to indicate the test program to use the old temperature</td></tr>
 * <tr><td>Sites</td><td>string</td><td>Sites</td></tr>
 * <tr><td>Temperature</td><td>string</td><td>Temperature</td></tr>
 * <tr><td>HandlerID</td><td>string</td><td>Handler ID</td></tr>
 * <tr><td>Device Number</td><td>string</td><td>Device Number</td></tr>
 * <tr><td>Previous Bin</td><td>string</td><td>Previous Bin</td></tr>
 * <tr><td>Log Flag</td><td>string</td><td></td></tr>
 * <tr><td>Transfer Info</td><td>string</td><td></td></tr>
 * <tr><td>Lot Start Allowed</td><td>bool</td><td>Set TRUE by driver if Mode is "MASTER"</td></tr>
 * </TABLE>
 *
 * \par Example Configuration File Entry
 *
 * \code
    <Equipment EquipmentName="Geringer Master"  Library="geringer">
        <CommunicationsList>
            <RS232_IF>
                <Settings>
                    <stringSetting token="Port" value="/dev/ttyS0"/>
                    <stringSetting token="BAUD" value="115200"/>
                    <stringSetting token="Parity" value="NONE"/>
                    <stringSetting token="StopBit" value="ONE"/>
                    <stringSetting token="DataSize" value="8"/>
                    <stringSetting token="Termination" value="\n"/>
                    <stringSetting token="Timeout" value="100"/>
                    <boolSetting token="RTS CTS" value="TRUE"/>
                    <boolSetting token="STX ETX" value="FALSE"/>
                    <boolSetting token="Full Duplex" value="TRUE"/>
                </Settings>
            </RS232_IF>
            <TCPIP_IF Port="34567" Mode="SERVER">
                <Settings>
                    <boolSetting token="LOCALHOST ONLY" value="TRUE"/>
                </Settings>
            </TCPIP_IF>
        </CommunicationsList>
        <Settings>
            <stringSetting token="Mode" value="Master"/>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="ShowDebugInfo" value="FALSE"/>
            <boolSetting token="ShowRS232Comms" value="FALSE"/>
            <boolSetting token="Stop On End Lot" value="FALSE"/>
        </Settings>
    </Equipment>

    <Equipment EquipmentName="Geringer"  Library="geringer">
        <CommunicationsList>
            <TCPIP_IF Port="34567" Mode="CLIENT">
                <Settings>
                    <boolSetting token="LOCALHOST ONLY" value="TRUE"/>
                </Settings>
            </TCPIP_IF>
        </CommunicationsList>
        <Settings>
            <stringSetting token="Mode" value="Slave"/>
            <ErrorHardBin> 7</ErrorHardBin>
            <ErrorSoftBin> 9999</ErrorSoftBin>
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="ShowDebugInfo" value="FALSE"/>
            <boolSetting token="ShowRS232Comms" value="FALSE"/>
            <boolSetting token="Stop On End Lot" value="FALSE"/>
        </Settings>
    </Equipment>
 * \endcode
 *
 */
/*!
 * \file geringer.cpp
 *
 * \copyright 2016, LTX-Credence Systems Corporation, ISG Applications
 *
 */

/* Revision 21 */

/*
    Build for debug  :   make  or  make CFG?=Debug
    Build for release:   make CFG?=Release   
 */

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <fstream>
#include <sstream>
#include <iostream>
#include <cstdlib>
#ifndef WINDOWS_CURI
#include <sys/time.h>
#include <unistd.h>
#endif
#include <cstdio>
#include <cmos_curi_barcode.h>


#define	NO_STATION_NR "0"

#define DEBUG_MSG(NR,MSG) \
if ( m_ShowDebugInfo )\
{\
    char _tmsg[40];\
    struct timeval _tv;\
    gettimeofday (&_tv, NULL);\
    struct tm* _ptm = localtime (&_tv.tv_sec);\
    std::sprintf(_tmsg, "%02d:%02d:%02d - ", _ptm->tm_hour, _ptm->tm_min, _ptm->tm_sec);\
    std::ostringstream logString;\
    logString << _tmsg << "[" << (NR) << "-";\
    if (m_mode == MASTER) {\
        logString << "MASTER ";\
    } else if (m_mode == SLAVE) {\
        logString << "SLAVE  ";\
    } else {\
        logString << "UNKNOWN_MODE";\
    }\
    logString << __FUNCTION__ << ">  ";\
    do\
    {\
        logString << MSG;\
    } while( false );\
    logString << std::endl;\
    std::cout << logString.str();\
    char FileName[1024];\
    sprintf(FileName, "%s/geringer.log", getenv("HOME"));\
    std::ofstream logFile ( FileName, std::ios::app );\
    logFile << logString.str();\
    logFile.close();\
}

class theHandler : public curi::plugins::equipment {
private:
    enum geringerMode {
        MASTER,
        SLAVE,
        UNKNOWN_MODE
    };

    bool m_ShowDebugInfo;
    bool m_ShowRS232Comms;
    std::string m_lotId;
    std::string m_lotString;
    bool m_inTest;
    bool m_multiModeET;
    bool m_multipleMultiModeET;
    bool m_inLot;
    bool m_programLoading;
    geringerMode m_mode;
    std::string m_slaveAccessID;
    std::vector<std::string> m_cmdVec; // Do not use this when answering queries during test as it holds the default info for the ET command.
    std::string m_equipmentName;
    std::string m_equipmentRev;
    std::string m_equipmentId;
    std::string m_station;

    // This controls whether or not a special mode is implement:
    // For a A handler with 2 sockets and 1 site/socket
    // the sites 1 and 2 will be swapped
    // IMPORTANT: Whenever the current setup is changed, the test program must be changed as well
    bool m_Special2Sockets1Site;
    SUBSTRATE_TYPE m_substratetype;

public:
    theHandler(curi::plugins::equipment_controller& cCtrl, const std::string& name, const std::string& rev);

    bool InitEquipment(void);
    bool ShutdownEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool GetSitesReady_Master(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool GetSitesReady_Slave(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);

    bool onLotStart(std::string& lotID, CURI_LONG& lotNumber) {
		#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "onLotStart= " << lotID.c_str() )
		#endif
        m_inTest = false;
        lotID = m_lotId;
        m_inLot = true;

        if (m_mode == MASTER) {
            // Going to let variables and get sites ready dictate the master settings.
            ctrl().setS("Lot Load Status", "Waiting for lot");
            m_programLoading = true;
        } else if (m_mode == SLAVE) {
            // We are not really using this variable, need to see if we keep it or change it.
            ctrl().setB("Lot Start Allowed", true); // this variable will later be used and set from the controlling app to indicate the correct program is set.
            /// [FMM-20160920] Only send the TS|0|OK when the slave is ready
            std::string l_handlerReply("TS|0|OK");
            if (addChecksum(l_handlerReply)) {
				#ifndef WINDOWS_CURI
                DEBUG_MSG ( __LINE__ , "Send to handler: " << l_handlerReply )
				#endif
                if (!WRITE_MASTER(__LINE__ , l_handlerReply)) {
                    return false;
                }
            }
        } else {
#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , "Invalid m_mode = " << m_mode )
#endif
        }

        return true;
    }

    bool onLotEnd(const std::string& ID, CURI_LONG num) {
	#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "ID=  " << ID )
	#endif
        ctrl().setS("Lot Load Status", "");
        ctrl().setB("Lot Start Allowed", false);
        m_inTest = false;
        m_inLot = false;

        if (m_mode == MASTER) {
            std::string reply("TS|0|OK");
            if (addChecksum(reply)) {
			#ifndef WINDOWS_CURI
                DEBUG_MSG ( __LINE__ , "write= " << reply )
			#endif
                if (!WRITE_MASTER(__LINE__ , reply)) {
                    return false;
                }
            }
        }

        return true;
    }

    bool parseInput(const std::string& csStr, std::vector<std::string>& outData);
    bool addChecksum(std::string& csStr);
    bool WRITE_MASTER(int LineNr, std::string& Message);
    bool WRITE_SLAVE(int LineNr, std::string& Message);
};

//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "Geringer", "1.22");
    return handler;
}

//////////////////////////////////////////////////////////////////////////

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) {
        return false;
    }
    delete (theHandler *) thisRobot;
    return true;
}



//////////////////////////////////////////////////////////////////////////

theHandler::theHandler(curi::plugins::equipment_controller& cCtrl,
                       const std::string& name,
                       const std::string& rev) : equipment(cCtrl)
{
    driverID(name);
    driverRevision(rev);
    m_lotId = "";
    m_inTest = false;
    m_multiModeET = false;
    m_multipleMultiModeET = false;
    m_mode = UNKNOWN_MODE;
    m_slaveAccessID = "TCPIP";
    m_equipmentName = name;
    m_equipmentRev = rev;
    m_equipmentId = "";
    m_station = "";
    m_programLoading = false;
    m_Special2Sockets1Site = false;
    m_ShowDebugInfo = false;
    m_ShowRS232Comms = false;
    m_substratetype = SUBSTRATETYPE_TRAY;
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::InitEquipment(void)
{
    CURI_LONG value = 16;
    ctrl().getL("Sites Supported", value);

    ctrl().sitesSupported(value);

    ctrl().getB("ShowDebugInfo", m_ShowDebugInfo);
    ctrl().getB("ShowRS232Comms", m_ShowRS232Comms);
	#ifndef WINDOWS_CURI
    DEBUG_MSG ( __LINE__ , m_equipmentName << ", rev " << m_equipmentRev )
    DEBUG_MSG ( __LINE__ , "Sites Supported= " << value )
	#endif
	
    std::string tmpStr;
    if (ctrl().getS("Mode", tmpStr)) {
        if (_STRNICMP_("MASTER", tmpStr.c_str()) == 0) {
            m_mode = MASTER;
        }
        else if (_STRNICMP_("SLAVE", tmpStr.c_str()) == 0) {
            m_mode = SLAVE;
        } else {
            m_mode = UNKNOWN_MODE;
        }
		#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "Mode= " << tmpStr << " m_mode=" << m_mode )
		#endif
    }

    m_inLot = false;
    ctrl().addVariable("Lot Start Allowed", "false");
    ctrl().addVariable("Lot Load Status", "Waiting for lot"); // The MOIC should set this if there is an error to be passed to the handler.
    ctrl().addVariable("Device ID", "false");
    ctrl().addVariable("Temperature", "");                  // Used to be "false" in geringer_15 and earlier
    ctrl().addVariable("Device Number", "");
    ctrl().addVariable("Previous Bin", "");
    ctrl().addVariable("Log Flag", "");
    ctrl().addVariable("Transfer Info", "");
    ctrl().addVariable("HandlerID", "");
    ctrl().addVariable("Error Status", ""); 

    // Variables for the Multiple Multisite mode
    ctrl().addVariable("Sockets", "");
    ctrl().addVariable("Sites", "");
    ctrl().addVariable("Temperature_0",  "");
    ctrl().addVariable("Temperature_1",  "");
    ctrl().addVariable("Temperature_2",  "");
    ctrl().addVariable("Temperature_3",  "");           // 3 sockets should be more than sufficient
    ctrl().addVariable("DirectLoad", "");
    ctrl().addVariable("SPECIAL_2SOCKETS_1SITE", "FALSE");
    ctrl().addVariable("Station", NO_STATION_NR);          // The new parameter for the modified single/dual protocol that contains the station number

    return true;
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::ShutdownEquipment(void)
{
#ifndef WINDOWS_CURI
    DEBUG_MSG ( __LINE__ , "" )
#endif
    return true;
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::StartAutoTest(void)
{
#ifndef WINDOWS_CURI
    DEBUG_MSG ( __LINE__ , "" )
#endif

    ctrl().mapSubstrateType(m_substratetype);

    if (m_mode == MASTER) {
        // Ask handler for its tester station nr
        std::string queryTn("TN?|");
        if (addChecksum(queryTn)) {
		#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , " TN?= " << queryTn )
		#endif
            if (!WRITE_MASTER(__LINE__ , queryTn)) {
                return false;
            }
        }

        // Ask for the handler ID
        ctrl().setS("HandlerID", "NoHandlerID");
        //ask handler for its ID
        std::string queryId("ID?|");
        std::string handlerID("NoHandlerID");
        if (addChecksum(queryId)) {
		#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , " ID?= " << queryId )
		#endif
            if (!WRITE_MASTER(__LINE__ , queryId)) {
                return false;
            }
        }
    }

    return true;
}

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    if (m_mode == MASTER) {
        return GetSitesReady_Master(activeDuts, evt);
    } else if (m_mode == SLAVE) {
        return GetSitesReady_Slave(activeDuts, evt);
    } else {
	#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "Invalid m_mode = " << m_mode )
	#endif
    }

    return false;
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::GetSitesReady_Master(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    std::string readVal;

    bool l_haveReadVal = false;

    // In that case the LL command comes from JMOIC and not from the master
    // The LL command comes from the JMOIC gui
    std::string directLoad;
    if (ctrl().getS("DirectLoad", directLoad)) {
        if(!directLoad.empty()) {
		#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , "DirectLoad= " << directLoad )
		#endif
            ctrl().setS("DirectLoad", "");
            readVal = directLoad;
            l_haveReadVal = true;
        }
     }

    // Check for the flag that controls the special handling condition
    // when the LL command contains 2 sockets and 1 site
    std::string strSpecialSocketCount;
    if (ctrl().getS("SPECIAL_2SOCKETS_1SITE", strSpecialSocketCount)) {
        if (strSpecialSocketCount == "TRUE") {
            m_Special2Sockets1Site = true;
        }
    }

    // Check if JMOIC has set an error
    std::string oicError;
    ctrl().getS("Error Status", oicError);
    if (oicError.length() > 0) {
        //send a TS to the handler
        std::string reply("TS|-15|");
        reply += oicError;
        if (addChecksum(reply)) {
		#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , "send error= " << reply.c_str() )
		#endif
            WRITE_MASTER(__LINE__ , reply);
            ctrl().setS("Error Status", "");
            return false;
        }
    }
    
    // Check for any message received from the Slave.
    if (ctrl().curiRead(readVal, m_slaveAccessID)) {
        if (_STRNICMP_("ET", readVal.c_str()) == 0) {
            // Slave passed ET back to Master.
            m_inTest = false;
			#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , "From slave to handler= " << readVal )
			#endif
            if (!WRITE_MASTER(__LINE__ , readVal)) {
                return false; // Send on it's way.
            }
        } else if (_STRNICMP_("TN?", readVal.c_str()) == 0) {
            std::string reply("TN|");
            std::string l_station(NO_STATION_NR);
            ctrl().getS("Station", l_station);
            reply += l_station;
            if (addChecksum(reply)) {
			#ifndef WINDOWS_CURI
                DEBUG_MSG ( __LINE__ , "TN? from slave= " << readVal.c_str()  << " ,reply= " << reply.c_str() )
			#endif
                // Send from master to slave
                if (!WRITE_SLAVE( __LINE__ , reply)) {
                    return false;
                }
            }
        /// [FMM-20160920] Send the TS|0|OK only when the slave is ready
        } else if (_STRNICMP_("TS", readVal.c_str()) == 0) {
            // TS gets send by the slave once the lot is started in the slave
            std::string reply("TS|0|OK");
            if (addChecksum(reply)) {
			#ifndef WINDOWS_CURI
                DEBUG_MSG ( __LINE__ , "TS from slave= " << readVal.c_str()  << " ,reply= " << reply.c_str() )
			#endif
                // Send from master to slave
                if (!WRITE_MASTER( __LINE__ , reply)) {
                    return false;
                }
            }
        /// [FMM-20160920] Send the TS|0|OK only when the slave is ready
        } else if (readVal.compare("Slave Testing") == 0) {
            m_inTest = true;
            std::string reply("TS|0|OK");
            if (addChecksum(reply)) {
			#ifndef WINDOWS_CURI
                DEBUG_MSG ( __LINE__ , "From slave= " << readVal << ", send to slave: " << reply )
			#endif
                if (!WRITE_SLAVE( __LINE__ , reply)) {
                    return false;
                }
            }
        } else if (_STRNICMP_("Lot Status?", readVal.c_str()) == 0) {
            int cnt=0;
            while (ctrl().curiRead(readVal, m_slaveAccessID)) {
			#ifndef WINDOWS_CURI
                DEBUG_MSG ( __LINE__ , "From slave= Lot Status? while loop: " << cnt << " read= " << readVal )
			#endif
                    /// [FMM-20160920] Send the TS|0|OK only when the slave is ready
                    if (_STRNICMP_("TS", readVal.c_str()) == 0) {
                        // TS gets send by the slave once the lot is started in the slave
                        std::string reply("TS|0|OK");
                        if (addChecksum(reply)) {
						#ifndef WINDOWS_CURI
                            DEBUG_MSG ( __LINE__ , "TS from slave= " << readVal.c_str()  << " ,reply= " << reply.c_str() )
						#endif
                            // Send from master to slave
                            if (!WRITE_MASTER( __LINE__ , reply)) {
                                return false;
                            }
                        } 
                    }
                    /// [FMM-20160920] Send the TS|0|OK only when the slave is ready
                if (cnt>=20) {
					#ifndef WINDOWS_CURI
                    DEBUG_MSG ( __LINE__ , "break out ERROR:read from slave:Lot Status? while loop break, last read= " << readVal )
					#endif
                    break;
                } else {
                    //DEBUG_MSG ( __LINE__ , "LotStatus?: cnt=" << cnt )
                }
                cnt++;
                if (!ctrl().curiQuery("Lot Status?", readVal, m_slaveAccessID)) {
                    return false;
                }
				#ifndef WINDOWS_CURI
                DEBUG_MSG ( __LINE__ , "curiQuery from slave:Lot Status? while loop:read= " << readVal )
				#endif
            }
            std::string l_statusReply("Waiting"); 
            if (m_programLoading) {
                // OK, lets check if the program is loaded.
                bool b = false;
                std::string tmp;
                ctrl().getS("Lot Start Allowed", tmp);
				#ifndef WINDOWS_CURI
                DEBUG_MSG ( __LINE__ , ".....Lot Start Allowed string is= " << tmp.c_str() )
				#endif
                ctrl().getB("Lot Start Allowed", b);
				#ifndef WINDOWS_CURI
                DEBUG_MSG ( __LINE__ , ".....Lot Start Allowed is= " << (b?"TRUE":"FALSE" ))
				#endif

                std::string l_mylotLoadStatus("failed");
                ctrl().getS("Lot Load Status", l_mylotLoadStatus);
				#ifndef WINDOWS_CURI
                DEBUG_MSG ( __LINE__ , ".....Lot Load Status= " << l_mylotLoadStatus.c_str() )
				#endif
				
                // if the above is true, then we pass through the LL to the slave and send TS|0 to the handler.
                if (b) {
                    m_programLoading = false;
                    l_statusReply = m_lotString;
                } else {
                    std::string l_lotLoadStatus("failed");
                    ctrl().getS("Lot Load Status", l_lotLoadStatus);
					#ifndef WINDOWS_CURI
                    DEBUG_MSG ( __LINE__ , "............Lot Load Status " << l_lotLoadStatus )
					#endif
                    if (l_lotLoadStatus.compare("failed") == 0) { //in case of error string will be failed:
                        m_programLoading = false;
                        std::string l_handlerReply("TS|-67|Lot Load Failed");
                        if (addChecksum(l_handlerReply)) {
						#ifndef WINDOWS_CURI
                            DEBUG_MSG ( __LINE__ , "Send to handler= " << l_handlerReply )
						#endif
                            if (!WRITE_MASTER(__LINE__ , l_handlerReply)) {
                                return false;
                            }
                        }
                    }
                }
            }
            //DEBUG_MSG ( __LINE__ , "read from slave 'Lot Status?',  write to slave: " << l_statusReply )
            if (!WRITE_SLAVE( __LINE__ , l_statusReply)) {
                return false;
            }
            return false;
       } else { 
            // Pass through
			#ifndef WINDOWS_CURI
           DEBUG_MSG ( __LINE__ , "!!!!!!!skip this read from slave::Pass through to handler: " << readVal )
		   #endif
           //if (!WRITE_MASTER(__LINE__ , readVal)) {
           //    return false; // Send on it's way.
           //}
       }
    }


    if (!l_haveReadVal) {
        if (!ctrl ().curiRead(readVal)) {
            return false;
        }
    }

    if (!parseInput(readVal, m_cmdVec)) {
        return false;
    }

    if (m_cmdVec[0].compare("LL") == 0) { // Lot load, ignoring for the moment and pretending all ok.

        // process lot parameters here.
        m_lotString = readVal;
        m_lotId = m_cmdVec[1];
        ctrl().setS("Device ID", m_cmdVec[2]);

		#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "LL: m_cmdVec.size() = " << m_cmdVec.size() )
		#endif
        // When we're inside a lot delay the next LL (happens when no LE was received
        if (m_inLot) {
		#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , "LL: Sleeping" )		
            sleep(5);
		#endif
        }

        // Reset the temperatures to clean previous LL commands
        ctrl().setS("Temperature", "");
        ctrl().setS("Temperature_0", "");
        ctrl().setS("Temperature_1", "");
        ctrl().setS("Temperature_2", "");
        ctrl().setS("Temperature_3", "");


        if (m_cmdVec.size() == 4) {
            // Old LL command with only 1 temperature
            ctrl().setS("Sockets", "0");    // This is a flag to indicate the test program to use the old temperature
            ctrl().setS("Sites", "");
            ctrl().setS("Temperature", m_cmdVec[3]);
        } else {
            // New LL command with multiple temperatures
            char buf[20];
            ctrl().setS("Sockets", m_cmdVec[3]);
            ctrl().setS("Sites", m_cmdVec[4]);
            ctrl().setS("Station", NO_STATION_NR);    // Just to be safe		// Was 0 in second try
			#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , "LL:   " << "Sockets= " << m_cmdVec[3] )
            DEBUG_MSG ( __LINE__ , "LL:   " << "Sites= " << m_cmdVec[4] )
			#endif
            for (int i=0; i < atoi(m_cmdVec[3].c_str()) && i<4; i++) {
                sprintf(buf, "Temperature_%d", i);
                ctrl().setS(buf , m_cmdVec[i+5]);
				#ifndef WINDOWS_CURI
                DEBUG_MSG ( __LINE__ , "LL:   " << buf << " = " << m_cmdVec[i+5] )
				#endif
            }
        }

        evt = START_LOT;

        // sending it accross for the moment.
        std::string reply;

        if (m_ShowDebugInfo) {
            bool b = false;
            ctrl().getB("Lot Start Allowed", b);
			#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , "LL: " << readVal.c_str()  << " ,reply= " << reply.c_str() )
            DEBUG_MSG ( __LINE__ , "LL:Lot Start Allowed= " << (b?"TRUE":"FALSE") )
			#endif
        }
		#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "LL evt == START_LOT: " << readVal.c_str() )
		#endif
        // It is upto controller app to pass the info on after the program is loaded.
        
        return false;
    } else if (m_cmdVec[0].compare("LE") == 0) {
		#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "LE: " << readVal.c_str() )
		#endif
        if(m_inLot) {
            evt = END_LOT;
			#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , "LE: evt = END_LOT " << readVal.c_str() )
			#endif
            if (!WRITE_SLAVE( __LINE__ , readVal)) {
                return false;
            }
        }

        return false;
    } else if (m_cmdVec[0].compare("TS?") == 0) { // Status function, never handled by slave.
        std::string reply("TS|");

        std::string l_mylotLoadStatus("failed");
        ctrl().getS("Lot Load Status", l_mylotLoadStatus);
        #ifndef WINDOWS_CURI
		DEBUG_MSG ( __LINE__ , "............Lot Load Status " << l_mylotLoadStatus.c_str() )
		#endif

        if (m_programLoading) {
            std::string l_lotLoadStatus("failed");
            ctrl().getS("Lot Load Status", l_lotLoadStatus);
            if (l_lotLoadStatus.compare("failed") == 0) {
                m_programLoading = false;
                reply += "-67|Lot Load Failed";
            }
        } else if (!m_inLot) {
            reply += "-68|No Lot Started!";
        } else if (m_inTest) {
            reply += "1|Measurement busy";
        } else {
            reply += "0|OK";
        }
        if (addChecksum(reply)) {
			#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , "TS?: " << readVal.c_str()  << " ,reply= " << reply.c_str() )
			#endif
            if (!WRITE_MASTER(__LINE__ , reply)) {
                return false;
            }
        }

        //ask handler for its ID
        std::string queryId("ID?|");
        std::string handlerID("NoHandlerID");
        if (addChecksum(queryId)) {
			#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , "TS?   " << queryId )
			#endif
            if (!WRITE_MASTER(__LINE__ , queryId)) {
                return false;
            }
        }
        //ask handler for its tester station
        queryId = "TN?|";
        if (addChecksum(queryId)) {
			#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , "TN?   " << queryId )
			#endif
            if (!WRITE_MASTER(__LINE__ , queryId)) {
                return false;
            }
        }
    } else if (m_cmdVec[0].compare("ID?") == 0) { // Status function, never handled by slave.
        std::string reply("ID|");
        std::string l_host("localhost");
        ctrl().getS("Hostname", l_host);
        reply += l_host;
        if (addChecksum(reply)) {
			#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , "ID?: " << readVal.c_str()  << " ,reply= " << reply.c_str() )
			#endif
            if (!WRITE_MASTER(__LINE__ , reply)) {
                return false;
            }
        }

        //ask handler for its ID
        std::string queryId("ID?|");
        std::string handlerID("NoHandlerID");
        if (addChecksum(queryId)) {
			#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , "ID?   " << queryId )
			#endif
            if (!WRITE_MASTER(__LINE__ , queryId)) {
                return false;
            }
        }
    } else if (m_cmdVec[0].compare("ID") == 0) { // Received the handler ID.
        m_equipmentId = m_cmdVec[1];
        ctrl().setS("HandlerID", m_equipmentId);
		#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "HandlerID= " << m_equipmentId )
		#endif
        // Send from master to slave
        if (!WRITE_SLAVE( __LINE__ , readVal)) {
            return false;
        }
    } else if (m_cmdVec[0].compare("TN?") == 0) { // Pass message on.
        if (m_mode == MASTER) {
            std::string reply("TN|");
            std::string l_station(NO_STATION_NR);             // Was 0 in second try
            ctrl().getS("Station", l_station);
            reply += l_station;
            if (addChecksum(reply)) {
				#ifndef WINDOWS_CURI
                DEBUG_MSG ( __LINE__ , "TN?: " << readVal.c_str()  << " ,reply= " << reply.c_str() )
				#endif
                ///FMM DEBUG 20160419
                if (!WRITE_MASTER(__LINE__ , reply)) {
                    return false;
                }
                ///FMM DEBUG 20160419
            }
            // Send from master to slave
            if (!WRITE_SLAVE( __LINE__ , readVal)) {
                return false;
            }
        }
        return false;

    } else if (m_cmdVec[0].compare("TN") == 0) { // Received the tester station number.
        m_station = m_cmdVec[1];
        ctrl().setS("Station", m_station);
		#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "Station= " << m_station )
		#endif
        // Send from master to slave
        if (!WRITE_SLAVE( __LINE__ , readVal)) {
            return false;
        }
        return false;

    } else if (m_cmdVec[0].compare("ST") == 0) {
        bool b = false;
        ctrl().getB("Lot Start Allowed", b);
        if ((!b) || (m_cmdVec.size() < 5)) {
            std::string reply("TS|-68|No Lot Started");
            if (addChecksum(reply)) {
				#ifndef WINDOWS_CURI
                DEBUG_MSG ( __LINE__ , "ST:Lot Start Allowed " << readVal.c_str()  << " ,reply= " << reply.c_str() )
				#endif
                if (!WRITE_MASTER(__LINE__ , reply)) {
                    return false;
                }
            }
            return false;
        } else if (m_inTest) {
            std::string reply("TS|1|Measurement busy");
            if (addChecksum(reply)) {
				#ifndef WINDOWS_CURI
                DEBUG_MSG ( __LINE__ , "ST:m_inTest " << readVal.c_str()  << " ,reply= " << reply.c_str() )
				#endif
                if (!WRITE_MASTER(__LINE__ , reply)) {
                    return false;
                }
            }
            return false;
        }

        // pass through to slave, check response
		#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "write to slave= " << readVal.c_str() )
		#endif
        WRITE_SLAVE( __LINE__ , readVal);
        return false;
    }

    return m_inTest;
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::GetSitesReady_Slave(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    std::string readVal;

    bool l_haveReadVal = false;
    if (!m_inLot) {
        if (!ctrl().curiQuery("Lot Status?", readVal)) {
            return false; // Send on it's way.
        }
		#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "curiQuery:Lot Status?= " << readVal.c_str() )
		#endif

        // In some cases this gets returned:
        //    Lot Status?Lot Status?LL|999999.001|501A|2|2|25.0|140.0|004
        // or
        //    Lot Status?LL|999999.001|501A|2|2|25.0|140.0|004
        // This will then endup in an infinite loop from which the driver does not recover
        // It is not clear why this happens, but the code below will strip it down to:
        // LL|999999.001|501A|2|2|25.0|140.0|004
        std::string stripMsg("Lot Status?");
        while (readVal.length() > stripMsg.length() && (_STRNICMP_(stripMsg.c_str(), readVal.c_str()) == 0)) {
            readVal = readVal.substr(stripMsg.length());
			#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , "Stripped message= " << readVal.c_str() )
			#endif
        };

        if (readVal.compare("Waiting") == 0) {
            return false;
        }
        l_haveReadVal = true;
    }

    // Check for the flag that controls the special handling condition
    // when the LL command contains 2 sockets and 1 site
    std::string strSpecialSocketCount;
    if (ctrl().getS("SPECIAL_2SOCKETS_1SITE", strSpecialSocketCount)) {
        if (strSpecialSocketCount == "TRUE") {
            m_Special2Sockets1Site = true;
        }
    }

    if (!l_haveReadVal) {
        if (!ctrl ().curiRead(readVal)) {
            return false;
        }
    }

    if (!parseInput(readVal, m_cmdVec)) {
        return false;
    }

    if (m_cmdVec[0].compare("LL") == 0) { // Lot load, ignoring for the moment and pretending all ok.
        // process lot parameters here.
        m_lotString = readVal;
        m_lotId = m_cmdVec[1];
        ctrl().setS("Device ID", m_cmdVec[2]);
		#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "LL: m_cmdVec.size() = " << m_cmdVec.size() )
		#endif
        // Reset the temperatures to clean previous LL commands
        ctrl().setS("Temperature", "");
        ctrl().setS("Temperature_0", "");
        ctrl().setS("Temperature_1", "");
        ctrl().setS("Temperature_2", "");
        ctrl().setS("Temperature_3", "");


        if (m_cmdVec.size() == 4) {
            // Old LL command with only 1 temperature
            ctrl().setS("Sockets", "0");    // This is a flag to indicate the test program to use the old temperature
            ctrl().setS("Sites", "");
            ctrl().setS("Temperature", m_cmdVec[3]);
        } else {
            // New LL command with multiple temperatures
            char buf[20];
            ctrl().setS("Sockets", m_cmdVec[3]);
            ctrl().setS("Sites", m_cmdVec[4]);
            ctrl().setS("Station", NO_STATION_NR);    // Just to be safe		// Was 0 in second try
			#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , "LL:   " << "Sockets= " << m_cmdVec[3] )
            DEBUG_MSG ( __LINE__ , "LL:   " << "Sites= " << m_cmdVec[4] )
			#endif
            for (int i=0; i < atoi(m_cmdVec[3].c_str()) && i<4; i++) {
                sprintf(buf, "Temperature_%d", i);
                ctrl().setS(buf , m_cmdVec[i+5]);
				#ifndef WINDOWS_CURI
                DEBUG_MSG ( __LINE__ , "LL:   " << buf << " = " << m_cmdVec[i+5] )
				#endif
            }
        }

        evt = START_LOT;

        // sending it accross for the moment.
        std::string reply;

        if (m_ShowDebugInfo) {
            bool b = false;
            ctrl().getB("Lot Start Allowed", b);
			#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , "LL: " << readVal.c_str()  << " ,reply= " << reply.c_str() )
            DEBUG_MSG ( __LINE__ , "LL:Lot Start Allowed= " << (b?"TRUE":"FALSE") )
			#endif
        }

        return false;
		#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "LL evt == START_LOT: " << readVal.c_str() )
		#endif
        // It is upto controller app to pass the info on after the program is loaded.
        
        return false;

    } else if (m_cmdVec[0].compare("LE") == 0) {
        evt = END_LOT;
		#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "LE: " << readVal.c_str() )
		#endif
        return false;
    } else if (m_cmdVec[0].compare("TS?") == 0) { // Status function, never handled by slave.
        std::string reply("TS|");

        std::string l_mylotLoadStatus("failed");
        ctrl().getS("Lot Load Status", l_mylotLoadStatus);
		#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "............Lot Load Status " << l_mylotLoadStatus.c_str() )
		#endif
        if (m_programLoading) {
            std::string l_lotLoadStatus("failed");
            ctrl().getS("Lot Load Status", l_lotLoadStatus);
            if (l_lotLoadStatus.compare("failed") == 0) {
                m_programLoading = false;
                reply += "-67|Lot Load Failed";
            }
        } else if (!m_inLot) {
            reply += "-68|No Lot Started!";
        } else if (m_inTest) {
            reply += "1|Measurement busy";
        } else {
            reply += "0|OK";
        }
        if (addChecksum(reply)) {
			#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , "TS?: " << readVal.c_str()  << " ,reply= " << reply.c_str() )
			#endif
            if (!WRITE_MASTER(__LINE__ , reply)) {
                return false;
            }
        }

        //ask handler for its ID
        std::string queryId("ID?|");
        std::string handlerID("NoHandlerID");
        if (addChecksum(queryId)) {
			#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , "TS?   " << queryId )
			#endif
            if (!WRITE_MASTER(__LINE__ , queryId)) {
                return false;
            }
        }
        //ask handler for its tester station
        queryId = "TN?|";
        if (addChecksum(queryId)) {
			#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , "TN?   " << queryId )
			#endif
            if (!WRITE_MASTER(__LINE__ , queryId)) {
                return false;
            }
        }
    } else if (m_cmdVec[0].compare("ID?") == 0) { // Status function, never handled by slave.
        std::string reply("ID|");
        std::string l_host("localhost");
        ctrl().getS("Hostname", l_host);
        reply += l_host;
        if (addChecksum(reply)) {
			#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , "ID?: " << readVal.c_str()  << " ,reply= " << reply.c_str() )
			#endif
            if (!WRITE_MASTER(__LINE__ , reply)) {
                return false;
            }
        }

        //ask handler for its ID
        std::string queryId("ID?|");
        std::string handlerID("NoHandlerID");
        if (addChecksum(queryId)) {
			#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , "ID?   " << queryId )
			#endif
            if (!WRITE_MASTER(__LINE__ , queryId)) {
                return false;
            }
        }
    } else if (m_cmdVec[0].compare("ID") == 0) { // Received the handler ID.
        m_equipmentId = m_cmdVec[1];
        ctrl().setS("HandlerID", m_equipmentId);
		#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "HandlerID= " << m_equipmentId )
		#endif
        // Send from master to slave
        if (!WRITE_SLAVE( __LINE__ , readVal)) {
            return false;
        }
    } else if (m_cmdVec[0].compare("TN?") == 0) { // Pass message on.
        if (m_mode == MASTER) {
            std::string reply("TN|");
            std::string l_station(NO_STATION_NR);             // Was 0 in second try
            ctrl().getS("Station", l_station);
            reply += l_station;
            if (addChecksum(reply)) {
				#ifndef WINDOWS_CURI
                DEBUG_MSG ( __LINE__ , "TN?: " << readVal.c_str()  << " ,reply= " << reply.c_str() )
				#endif
                ///FMM DEBUG 20160419
                if (!WRITE_MASTER(__LINE__ , reply)) {
                    return false;
                }
                ///FMM DEBUG 20160419
            }
            // Send from master to slave
            if (!WRITE_SLAVE( __LINE__ , readVal)) {
                return false;
            }
        }
        return false;

    } else if (m_cmdVec[0].compare("TN") == 0) { // Received the tester station number.
        m_station = m_cmdVec[1];
        ctrl().setS("Station", m_station);
		#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "Station= " << m_station )
		#endif
        return false;

    } else if (m_cmdVec[0].compare("ST") == 0) {
        bool b = false;
        ctrl().getB("Lot Start Allowed", b);
        if ((!b) || (m_cmdVec.size() < 5)) {
            std::string reply("TS|-68|No Lot Started");
            if (addChecksum(reply)) {
			#ifndef WINDOWS_CURI
                DEBUG_MSG ( __LINE__ , "ST:Lot Start Allowed " << readVal.c_str()  << " ,reply= " << reply.c_str() )
			#endif
                if (!WRITE_MASTER(__LINE__ , reply)) {
                    return false;
                }
            }
            return false;
        } else if (m_inTest) {
            std::string reply("TS|1|Measurement busy");
            if (addChecksum(reply)) {
				#ifndef WINDOWS_CURI
                DEBUG_MSG ( __LINE__ , "ST:m_inTest " << readVal.c_str()  << " ,reply= " << reply.c_str() )
				#endif
                if (!WRITE_MASTER(__LINE__ , reply)) {
                    return false;
                }
            }
            return false;
        }

        // Let the master do this calculation also, that way it has all the device info
        // and sites testing available for the controller applicaiton.
        std::vector<uint32_t> l_allSites;
        if (m_cmdVec.size() == 5) { // Single site operation, I am ignoring most of the information at this point, just passing it to variables & ET stack
            activeDuts[0] = 1; // Site 1 active.
            l_allSites.push_back(0);
            getBarcodeHelper().process2DID(l_allSites);
            m_multiModeET = false;
            std::string siteStr("0:"); // info will be for first tester site.
            ctrl().setS("Device Number", siteStr + m_cmdVec[1]);
            ctrl().setS("Previous Bin", siteStr + m_cmdVec[2]);
            ctrl().setS("Log Flag", siteStr + m_cmdVec[3]);
            ctrl().setS("Transfer Info", siteStr + m_cmdVec[4]);
            evt = START_DEVICE;
        } else { // Merge the above in the for loop later, site enable flag needs to be managed.
            m_multiModeET = true;
            if (m_multipleMultiModeET) {
                uint32_t l_reportedSockets = 0;
                uint32_t l_reportedSites = 0;
                sscanf(m_cmdVec[1].c_str(), "%d", &l_reportedSockets);
                sscanf(m_cmdVec[2].c_str(), "%d", &l_reportedSites);
                size_t l_siteRef = 4;
                std::string l_sep;
                std::string l_devNum;
                std::string l_prevBin;
                std::string l_logFlag;
                std::string l_tranInfo;
                uint32_t site = 0;
                for (uint32_t socketIdx = 0; socketIdx < l_reportedSockets; socketIdx++, l_siteRef++) {
                    for (uint32_t siteIdx = 0; siteIdx < l_reportedSites; siteIdx++, l_siteRef += 5) {
                        if (m_cmdVec[l_siteRef].compare("0") != 0) { // Site active.
                            std::string l_siteStr(l_sep);
                            if (m_Special2Sockets1Site) {
                                if ((l_reportedSockets == 2) && (l_reportedSites == 1) && (site == 1)) {
                                    activeDuts[2] = 1;
                                    l_allSites.push_back(2);
                                    l_siteStr += "2:";
                                } else {
                                    char buffer[32];
                                    sprintf(buffer, "%u:", site);
                                    l_siteStr += buffer;
                                    activeDuts[site] = 1;
                                    l_allSites.push_back(site);
                                }
                            } else {
                                char buffer[32];
                                sprintf(buffer, "%u:", site);
                                l_siteStr += buffer;
                                activeDuts[site] = 1;
                                l_allSites.push_back(site);
                            }   // End if m_Special2Sockets1Site
                            l_devNum += l_siteStr + m_cmdVec[l_siteRef+1];
                            l_prevBin += l_siteStr + m_cmdVec[l_siteRef+2];
                            l_logFlag += l_siteStr + m_cmdVec[l_siteRef+3];
                            l_tranInfo += l_siteStr + m_cmdVec[l_siteRef+4];
                            l_sep = " ";
                            evt = START_DEVICE;
                        }
                        site++;
                    }
                }

                ctrl().setS("Device Number", l_devNum);
                ctrl().setS("Previous Bin", l_prevBin);
                ctrl().setS("Log Flag", l_logFlag);
                ctrl().setS("Transfer Info", l_tranInfo);
            } else {
                uint32_t l_reportedSites = 0;
                sscanf(m_cmdVec[1].c_str(), "%d", &l_reportedSites);
                size_t l_siteRef = 2;
                std::string l_sep;
                std::string l_devNum;
                std::string l_prevBin;
                std::string l_logFlag;
                std::string l_tranInfo;
                for (uint32_t idx = 0; idx < l_reportedSites; idx++, l_siteRef += 5) {
                    if (m_cmdVec[l_siteRef].compare("0") != 0) { // Site active.
                        char buffer[32];
                        sprintf(buffer, "%u:", idx);
                        std::string l_siteStr(l_sep);
                        l_siteStr += buffer;
                        activeDuts[idx] = 1;
                        l_allSites.push_back(idx);
                        l_devNum += l_siteStr + m_cmdVec[l_siteRef+1];
                        l_prevBin += l_siteStr + m_cmdVec[l_siteRef+2];
                        l_logFlag += l_siteStr + m_cmdVec[l_siteRef+3];
                        l_tranInfo += l_siteStr + m_cmdVec[l_siteRef+4];
                        l_sep = " ";
                        evt = START_DEVICE;
                    }
                }
                ctrl().setS("Device Number", l_devNum);
                ctrl().setS("Previous Bin", l_prevBin);
                ctrl().setS("Log Flag", l_logFlag);
                ctrl().setS("Transfer Info", l_tranInfo);
            }
        }
        //DEBUG_MSG ( __LINE__ , "m_multiModeET = " << (m_multiModeET ? "true" : "false") )
        //DEBUG_MSG ( __LINE__ , "m_multipleMultiModeET = " << (m_multipleMultiModeET ? "true" : "false") )

		#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "send: 'Slave Testing'" )
		#endif
        if (!ctrl().curiWrite("Slave Testing")) {
            return false;
        }

        m_inTest = (START_DEVICE == evt);
        if (!m_inTest) { // For some reason the emulator sent ST with all sites deactivated. Just pass it back as an ET...
            std::string l_writeET;
            m_cmdVec[0] = "ET";
            for (size_t idx = 0; idx < m_cmdVec.size(); idx++) {
                if (idx) {
                    l_writeET += "|";
                }
                l_writeET += m_cmdVec[idx];
            }

            if (addChecksum(l_writeET)) {
				#ifndef WINDOWS_CURI
                DEBUG_MSG ( __LINE__ , "For some reason the emulator sent ET, but we are testing already...': " << l_writeET.c_str() )
				#endif
                if (!WRITE_MASTER(__LINE__ , l_writeET)) {
                    return false;
                }
            }

        }

        if (m_inTest) {
            getBarcodeHelper().process2DID(l_allSites);
            if (m_ShowDebugInfo) {
				#ifndef WINDOWS_CURI
                DEBUG_MSG ( __LINE__ , "START_DEVICE: " << readVal.c_str() )
				#endif
            }
        }
    }

    return m_inTest;
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::BinOut(const binInfoArray& binMap)
{
    m_inTest = false;
    if (m_mode == MASTER) return true; // The slave will deal with this.

    binInfoArray::const_iterator binIter = binMap.begin();
    if (binIter == binMap.end()) return false; // should never happen.
    // Change the ST to an ET
    m_cmdVec[0] = "ET";
    if (!m_multiModeET) {
        char buffer[32];
        sprintf(buffer, "%d", static_cast<int32_t>(binIter->second.hardBin));
        m_cmdVec[2] = buffer;
    } else {
        if (m_multipleMultiModeET) {
            uint32_t l_reportedSockets = 0;
            uint32_t l_reportedSites = 0;
            sscanf(m_cmdVec[1].c_str(), "%d", &l_reportedSockets);
            sscanf(m_cmdVec[2].c_str(), "%d", &l_reportedSites);
            size_t l_siteRef = 4;

            int32_t site = 0;
            for (uint32_t socketIdx = 0; socketIdx < l_reportedSockets; socketIdx++, l_siteRef++) {
                for (uint32_t siteIdx = 0; siteIdx < l_reportedSites; siteIdx++, l_siteRef += 5) {
                    if (m_cmdVec[l_siteRef].compare("0") != 0) { // Site active.
                        for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
                            if (m_Special2Sockets1Site) {
                                if ((l_reportedSockets == 2) && (l_reportedSites == 1) && (site == 1)) {
                                    if (binIter->second.siteNumber == 2) {
                                        char buffer[32];
                                        sprintf(buffer, "%d", static_cast<int32_t>(binIter->second.hardBin));
                                        m_cmdVec[l_siteRef+2] = buffer;
                                        break;
                                    }
                                } else {
                                    if (binIter->second.siteNumber == site) {
                                        char buffer[32];
                                        sprintf(buffer, "%d", static_cast<int32_t>(binIter->second.hardBin));
                                        m_cmdVec[l_siteRef+2] = buffer;
                                        break;
                                    }
                                }   // End if l_reportedSockets
                            } else {
                                if (binIter->second.siteNumber == site) {
                                    char buffer[32];
                                    sprintf(buffer, "%d", static_cast<int32_t>(binIter->second.hardBin));
                                    m_cmdVec[l_siteRef+2] = buffer;
                                    break;
                                }
                            }   // End if m_Special2Sockets1Site
                        }   // End for binIter
                    } else {
                        // Always return a '0' in the bin when device is not tested
                        m_cmdVec[l_siteRef+2] = "0";
                    }// End if active site
                    site++;

                }
            }
        } else {
            uint32_t l_firstBinLoc = 4;
            for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
                char buffer[32];
                sprintf(buffer, "%d", static_cast<int32_t>(binIter->second.hardBin));
                m_cmdVec[(l_firstBinLoc + (5*binIter->second.siteNumber))] = buffer;
            }
        }
    }
    std::string l_writeET;
    for (size_t idx = 0; idx < m_cmdVec.size(); idx++) {
        if (idx) {
            l_writeET += "|";
        }
        l_writeET += m_cmdVec[idx];
    }

    if (m_multipleMultiModeET) {
        l_writeET += "|";
    }

    if (addChecksum(l_writeET)) {
		#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "send binning: " << l_writeET.c_str() )
		#endif
        if (!WRITE_MASTER(__LINE__ , l_writeET)) {
            return false;
        }
    }

    return true;
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::parseInput(const std::string& csStr, std::vector<std::string>& outData)
{ // IF slave mode, then the check sum has already been removed.
    if (csStr.length() == 0) return false;
    std::istringstream l_parts(csStr);
    std::string tmpStr;
    bool foundDoubleSeparator = false;

    try {
        outData.clear();
    } catch (...) {
		#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "Exception on outData.clear()" )
		#endif
    }
    while (!l_parts.eof()) {
        std::getline(l_parts, tmpStr, '|');
        outData.push_back(tmpStr);

        //In Multiple Multisite mode there will be cases of || inside the string
        if (tmpStr.empty()) {
            foundDoubleSeparator = true;
        }
    }

    // Check if a real Geringer command was found (needs to contain the '|' character
    if (outData.size() < 2) {
		#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "outData.size() < 2   outData.size()=" << outData.size())
		#endif
        if (outData.size() == 1) {
			#ifndef WINDOWS_CURI
            DEBUG_MSG ( __LINE__ , "outData[0]=" << outData[0])
			#endif
        }
        return false; // need at least 2 entries, the command and the checksum
    }
    unsigned l_strChecksum = 0;
    if (!sscanf(outData.back().c_str(), "%ud", &l_strChecksum)) {
		#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "Did not scan a number, therefore bad checksum: l_strChecksum=" << l_strChecksum)
		#endif
        return false; // did not scan a number, therefore bad checksum
    }
    outData.pop_back(); // clear the checksum from the outData list.

    // Store the local Multiple Multisite mode when an ST command received
    if (outData[0].compare("ST") == 0) {
        m_multipleMultiModeET = foundDoubleSeparator;
    }

    // Now calculate the checksum
    unsigned l_cs = 0;
    for (size_t idx = 0; idx < outData.size(); idx++) {
        for (size_t strPos = 0; strPos < outData[idx].length(); strPos++) {
            l_cs += (unsigned) outData[idx][strPos];
        }
    }

    // Now add in the '|' checksum.
    l_cs += (outData.size() * (unsigned) '|');
    l_cs &= 0x0FF;

//    DEBUG_MSG ( __LINE__ , "csStr.c_str()=" << csStr.c_str() )
    if (m_mode == MASTER) {
        if (m_ShowRS232Comms) {
            std::cout << "RS232>:" << csStr.c_str() << std::endl;
        }
		#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "\t\t\t\t\t\t\t\tRS232>:" << csStr.c_str() )
		#endif
    }

//    // Frans Mosselveld UPDATE 31 Mar 2016
//    // Possibly the checksum error is causing the endless loop and fails starting a second lot
//    DEBUG_MSG ( __LINE__ , "l_cs=" << l_cs << "   l_strChecksum=" << l_strChecksum )
    return(l_cs == l_strChecksum);
}

bool theHandler::addChecksum(std::string& csStr)
{
    if (csStr.length() == 0) return false;

    if (csStr[csStr.length()-1] != '|') {
        csStr += "|";
    }
    unsigned l_cs = 0;
    for (size_t idx = 0; idx < csStr.length(); idx++) {
        l_cs += (unsigned) csStr[idx];
    }

    l_cs &= 0x0FF;
    char buf[8];
    sprintf(buf, "%03u", l_cs);
    csStr += buf;

    return true;
}

bool theHandler::WRITE_MASTER(int LineNr, std::string& Message)
{
    bool status = ctrl().curiWrite(Message);

    // Only show the traffic on the real RS232 port
    if (m_mode == MASTER) {
        if ( m_ShowRS232Comms ) {
            std::cout << "RS232<:" << (Message) << std::endl;
        }
		#ifndef WINDOWS_CURI
        DEBUG_MSG ( __LINE__ , "\t\t\t\t\t\t\t\tRS232<:" << (Message) )
		#endif
    }
    return status;
}

bool theHandler::WRITE_SLAVE(int LineNr, std::string& Message)
{
    bool status = ctrl().curiWrite(Message, m_slaveAccessID);
	#ifndef WINDOWS_CURI
    DEBUG_MSG ( LineNr , Message )
	#endif
    return status;
}

