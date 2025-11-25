/*!
 * \file geringer.cpp
 *
 * \copyright 2008, LTX-Credence Systems Corporation, ISG Applications
 *
 */

/* Revision 13 */

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <sstream>
// #ifdef DEBUG
    #include <iostream>
// #endif

class theHandler : public curi::plugins::equipment {
private:
    enum geringerMode {
        DIRECT,
        MASTER,
        SLAVE
    };

    bool m_showDebugInfo;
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

    // This controls whether or not a special mode is implement:
    // For a A handler with 2 sockets and 1 site/socket
    // the sites 1 and 2 will be swapped
    // IMPORTANT: Whenever the current setup is changed, the test program must be changed as well
    bool m_Special2Sockets1Site;

public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void);
    bool ShutdownEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);
    /// bool setEndTest(long site, endTestStatus status, long softBin, long hardBin, bool retest = false, const std::string &softBinID = "", const std::string &hardBinID = "");

    bool onLotStart(std::string& lotID, long& lotNumber) {
        m_inTest = false;
        lotID = m_lotId;
        if (m_showDebugInfo) {
            if (m_mode == MASTER) {
                std::cout << "MASTER::onLotStart: " << lotID.c_str() << std::endl;
            } else {
                std::cout << "SLAVE::onLotStart: " << lotID.c_str()  << std::endl;
            }
        }

        // Going to let variables and get sites ready dictate the master settings.

        if (m_mode != MASTER) m_inLot = true;
        else {
            ctrl().setS("Lot Load Status", "Waiting for lot");
            m_programLoading = true;
        }
        // We are not really using this variable, need to see if we keep it or change it.
        if (m_mode != MASTER) ctrl().setB("Lot Start Allowed", true); // this variable will later be used and set from the controlling app to indicate the correct program is set.
        if (m_mode == (SLAVE)) {
            return true;
        }
        if (m_mode == DIRECT) {
            std::string reply("TS|1|LotLoading");
            if (addChecksum(reply)) {
                if (m_showDebugInfo) {
                    if (m_mode == MASTER) {
                        std::cout << "MASTER::onLotStart: write: " << reply.c_str() << std::endl;
                    } else {
                        std::cout << "SLAVE::onLotStart: write: " << reply.c_str()  << std::endl;
                    }
                }
                if (!ctrl().curiWrite(reply)) return false;
            }
        }
        return true;
    }

    bool onLotEnd(const std::string& ID, long num) {
        m_programLoading = false; // Just to be sure.
        ctrl().setS("Lot Load Status", "");
        if (m_showDebugInfo) {
            if (m_mode == MASTER) {
                std::cout << "MASTER::onLotEnd: " << ID << std::endl;
            } else {
                std::cout << "SLAVE::onLotEnd: " << ID  << std::endl;
            }
        }
        m_inTest = false;
        ctrl().setB("Lot Start Allowed", false);
        m_inLot = false;
        std::string reply("TS|0|OK");
        if (addChecksum(reply)) {
            if (m_showDebugInfo) {
                if (m_mode == MASTER) {
                    std::cout << "MASTER::onLotEnd: write: " << reply << std::endl;
                } else {
                    std::cout << "SLAVE::onLotEnd: write: " << reply  << std::endl;
                }
            }
            if (!ctrl().curiWrite(reply)) return false;
        }
        return true;
    }

    bool parseInput(const std::string& csStr, std::vector<std::string>& outData);
    bool addChecksum(std::string& csStr);

};

//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "Geringer", "1.13");
    return handler;
}

//////////////////////////////////////////////////////////////////////////

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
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
    m_mode = DIRECT;
    m_slaveAccessID = "TCPIP";
    m_equipmentName = name;
    m_equipmentRev = rev;
    m_equipmentId = "";
    m_programLoading = false;
    m_Special2Sockets1Site = false;
    m_showDebugInfo = false;
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::InitEquipment(void)
{
    long value = 16;
    ctrl().getL("Sites Supported", value);

    ctrl().sitesSupported(value);

    ctrl().getB("ShowDebugInfo", m_showDebugInfo);
    if (m_showDebugInfo) {
        std::cout << "theHandler::InitEquipment: " << m_equipmentName << ", rev " << m_equipmentRev << std::endl;
        std::cout << "theHandler::Sites Supported " << value << std::endl;
    }

    std::string tmpStr("");
    if (ctrl().getS("Mode", tmpStr)) {
        if (_STRNICMP_("DIRECT", tmpStr.c_str()) == 0) m_mode = DIRECT;
        else if (_STRNICMP_("MASTER", tmpStr.c_str()) == 0) m_mode = MASTER;
        else if (_STRNICMP_("SLAVE", tmpStr.c_str()) == 0)  m_mode = SLAVE;
    }

    m_inLot = false;
    ctrl().addVariable("Lot Start Allowed", "false");
    ctrl().addVariable("Lot Load Status", "Waiting for lot"); // The MOIC should set this if there is an error to be passed to the handler.
    ctrl().addVariable("Device ID", "false");
    ctrl().addVariable("Temperature", "false");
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
    ctrl().addVariable("Temperature_3",  "");   // 3 sockets should be more than sufficient
    ctrl().addVariable("DirectLoad", "");
    ctrl().addVariable("SPECIAL_2SOCKETS_1SITE", "FALSE");

    return true;
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::ShutdownEquipment(void)
{
    if (m_showDebugInfo) std::cout << "theHandler::ShutdownEquipment" << std::endl;
    return true;
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::StartAutoTest(void)
{
    if (m_showDebugInfo) std::cout << "theHandler::StartAutoTest" << std::endl;
    return true;
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    std::string readVal("");

    bool l_haveReadVal = false;
    if (m_mode == SLAVE) {
        if (!m_inLot) {
            if (!ctrl().curiQuery("Lot Status?", readVal)) return false; // Send on it's way.
            //if (m_showDebugInfo) std::cout << "SLAVE:curiQuery:Lot Status?: read from MASTER: " << readVal.c_str() << std::endl;

            if (readVal.compare("Waiting") == 0) return false;
            l_haveReadVal = true;
        }
    }

    // The LL command comes from the JMOIC gui
    std::string directLoad("");
    if (ctrl().getS("DirectLoad", directLoad)) {
        if(!directLoad.empty()) {
            std::cout << "GetSitesReady DirectLoad= " << directLoad << std::endl;
            ctrl().setS("DirectLoad", "");
            readVal = directLoad;
            l_haveReadVal = true;
        }
     }

    // Check for the flag that controls the special handling condition
    // when the LL command contains 2 sockets and 1 site
    std::string strSpecialSocketCount("");
    if (ctrl().getS("SPECIAL_2SOCKETS_1SITE", strSpecialSocketCount)) {
        if (strSpecialSocketCount == "TRUE") {
            m_Special2Sockets1Site = true;
        }
    }

    //check if the Master has set an error
    std::string oicError = "";
    ctrl().getS("Error Status", oicError);
    if (oicError.length() > 0) {
        //send a TS to the handler
        std::string reply("TS|-15|");
        reply += oicError;
        if (addChecksum(reply)) {
            if (m_showDebugInfo) std::cout << "MASTER::send error: " << reply.c_str() << std::endl;
            ctrl().curiWrite(reply);
            ctrl().setS("Error Status", "");
            return false;
        }
    }

    // Check if the Slave has sent the binning info first.
    if ((m_mode == MASTER) && (ctrl().curiRead(readVal, m_slaveAccessID))) {
        //if (m_showDebugInfo) std::cout << "MASTER::read from slave: " << readVal << std::endl;

        if (_STRNICMP_("ET", readVal.c_str()) == 0) {
            // Slave passed ET back to Master.
            m_inTest = false;
            if (m_showDebugInfo) std::cout << "MASTER::write to handler: " << readVal << std::endl;
            if (!ctrl().curiWrite(readVal)) return false; // Send on it's way.
        } else if (readVal.compare("Slave Testing") == 0) {
            m_inTest = true;
            std::string reply("TS|0|OK");
            if (addChecksum(reply)) {
                if (m_showDebugInfo) std::cout << "MASTER::read from slave: " << readVal << " ,send to slave: " << reply << std::endl;
                if (!ctrl().curiWrite(reply, m_slaveAccessID)) return false;
            }
        } else if (_STRNICMP_("Lot Status?", readVal.c_str()) == 0) {
            int cnt=0;
            while (ctrl().curiRead(readVal, m_slaveAccessID)) {
                if (m_showDebugInfo) std::cout << "MASTER::read from slave:Lot Status? while loop:read: " << readVal << std::endl;
                if (cnt>=20) {
                    if (m_showDebugInfo) std::cout << "MASTER::break out ERROR:read from slave:Lot Status? while loop breack, last read " << readVal << std::endl;
                    break;
                } else {
                    if (m_showDebugInfo) std::cout << "MASTER:: LotStatus?: cnt " << cnt << std::endl;
                }
                cnt++;
                if (!ctrl().curiQuery("Lot Status?", readVal, m_slaveAccessID)) return false;
                if (m_showDebugInfo) std::cout << "MASTER::curiQuery from slave:Lot Status? while loop:read: " << readVal << std::endl;
            }
            std::string l_statusReply("Waiting"); 
            if (m_programLoading) {
                // OK, lets check if the program is loaded.
                bool b = false;
                std::string tmp = "";
                ctrl().getS("Lot Start Allowed", tmp);
                if (m_showDebugInfo) std::cout << ".....Lot Start Allowed string is: " << tmp.c_str() << std::endl;
                ctrl().getB("Lot Start Allowed", b);
                if (m_showDebugInfo) std::cout << ".....Lot Start Allowed is: " << b << std::endl;

                std::string l_mylotLoadStatus("failed");
                ctrl().getS("Lot Load Status", l_mylotLoadStatus);
                if (m_showDebugInfo) std::cout << "............Lot Load Status " << l_mylotLoadStatus.c_str() << std::endl;

                // if the above is true, then we pass through the LL to the slave and send TS|0 to the handler.
                if (b) {
                    m_inLot = true; // will sync the master
                    m_programLoading = false;
                    l_statusReply = m_lotString;
                    std::string l_handlerReply("TS|0|OK");
                    if (addChecksum(l_handlerReply)) {
                        if (m_showDebugInfo) std::cout << "MASTER::Send to handler: " << l_handlerReply << std::endl;
                        if (!ctrl().curiWrite(l_handlerReply)) return false;
                    }

                } else {
                    std::string l_lotLoadStatus("failed");
                    ctrl().getS("Lot Load Status", l_lotLoadStatus);
                    if (m_showDebugInfo) std::cout << "............Lot Load Status " << l_lotLoadStatus << std::endl;
                    if (l_lotLoadStatus.compare("failed") == 0) { //in case of error string will be failed:
                        m_programLoading = false;
                        std::string l_handlerReply("TS|-67|Lot Load Failed");
                        if (addChecksum(l_handlerReply)) {
                            if (m_showDebugInfo) std::cout << "MASTER::Send to handler: " << l_handlerReply << std::endl;
                            if (!ctrl().curiWrite(l_handlerReply)) return false;
                        }
                    }
                }
            }
            //if (m_showDebugInfo) std::cout << "MASTER::read from slave 'Lot Status?',  write to slave: " << l_statusReply << std::endl;
            if (!ctrl().curiWrite(l_statusReply, m_slaveAccessID)) return false;
            return false;
        } else { // Pass through
            if (m_showDebugInfo) std::cout << "MASTER:: !!!!!!!skip this read from slave::Pass through to handler: " << readVal << std::endl;
            /// if (!ctrl().curiWrite(readVal)) return false; // Send on it's way.
        }
    }


    //if (!l_haveReadVal && !ctrl().curiRead(readVal)) return false;
    if (!l_haveReadVal) {
        if (!ctrl ().curiRead(readVal)) return false;
    }

    if (!parseInput(readVal, m_cmdVec)) return false;

    if (m_cmdVec[0].compare("LL") == 0) { // Lot load, ignoring for the moment and pretending all ok.
        ///leyk removed to try consecutive LL's
        //if (m_inLot) return false;

        // process lot parameters here.
        m_lotString = readVal;
        m_lotId = m_cmdVec[1];
        ctrl().setS("Device ID", m_cmdVec[2]);

        if (m_showDebugInfo) std::cout << "GERINGER::LL: m_cmdVec.size() = " << m_cmdVec.size() << std::endl;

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
            if (m_showDebugInfo) std::cout << "GERINGER::LL:   " << "Sockets = " << m_cmdVec[3] << std::endl;
            if (m_showDebugInfo) std::cout << "GERINGER::LL:   " << "Sites = " << m_cmdVec[4] << std::endl;
            for (int i=0; i < atoi(m_cmdVec[3].c_str()) && i<4; i++) {
                sprintf(buf, "Temperature_%d", i);
                ctrl().setS(buf , m_cmdVec[i+5]);
                if (m_showDebugInfo) std::cout << "GERINGER::LL:   " << buf << " = " << m_cmdVec[i+5] << std::endl;
            }
        }

        evt = START_LOT;

        // sending it accross for the moment.
        std::string reply("");

        if (m_showDebugInfo) {
            bool b = false;
            ctrl().getB("Lot Start Allowed", b);
            if (m_mode == MASTER) {
                std::cout << "MASTER::LL: " << readVal.c_str()  << " ,reply: " << reply.c_str() << std::endl;
                std::cout << "MASTER::LL:Lot Start Allowed: " << b << std::endl;
            } else {
                std::cout << "SLAVE::LL: " << readVal.c_str()  << " ,reply: " << reply.c_str() << std::endl;
                std::cout << "SLAVE::LL:Lot Start Allowed: " << b << std::endl;
            }
        }


        if (m_mode == SLAVE) return false;

        if (m_showDebugInfo) std::cout << "MASTER::LL evt == START_LOT: " << readVal.c_str() << std::endl;
        // It is upto controller app to pass the info on after the program is loaded.
        return false;
    } else if (m_cmdVec[0].compare("LE") == 0) {
        evt = END_LOT;
        if (m_mode == MASTER) { // Pass command onto SLAVE.
            std::string reply(""); // technically we should verify, will do later.
            if (m_showDebugInfo)  std::cout << "MASTER: to slave at :LE: " << readVal.c_str()  << " ,reply: " << reply.c_str() << std::endl;
            ctrl().curiQuery(readVal, reply, m_slaveAccessID);
            if (m_showDebugInfo)  std::cout << "MASTER: to slave at :LE: " << readVal.c_str()  << " ,reply: " << reply.c_str() << std::endl;
        }

        if (m_showDebugInfo) {
            if (m_mode == MASTER) {
                std::cout << "MASTER::LE: " << readVal.c_str() << std::endl;
            } else {
                std::cout << "SLAVE::LE: " << readVal.c_str()  << std::endl;
            }
        }

        return false;
    } else if (m_cmdVec[0].compare("TS?") == 0) { // Status function, never handled by slave.
        std::string reply("TS|");
        //bool b = false;

        std::string l_mylotLoadStatus("failed");
        ctrl().getS("Lot Load Status", l_mylotLoadStatus);
        if (m_showDebugInfo) std::cout << "............Lot Load Status " << l_mylotLoadStatus.c_str() << std::endl;

        if (m_programLoading) {
            std::string l_lotLoadStatus("failed");
            ctrl().getS("Lot Load Status", l_lotLoadStatus);
            if (l_lotLoadStatus.compare("failed") == 0) {
                m_programLoading = false;
                reply += "-67|Lot Load Failed";
            }
        } else if (!m_inLot) reply += "-68|No Lot Started!";
        else if (m_inTest) reply += "1|Measurement busy";
        else reply += "0|OK";
        if (addChecksum(reply)) {
            if (m_showDebugInfo) {
                if (m_mode == MASTER) {
                    std::cout << "MASTER::TS?: " << readVal.c_str()  << " ,reply: " << reply.c_str() << std::endl;
                } else {
                    std::cout << "SLAVE::TS?: " << readVal.c_str()  << " ,reply: " << reply.c_str() << std::endl;
                }
            }
            if (!ctrl().curiWrite(reply)) return false;
        }

        //ask handler for its ID
        std::string queryId("ID?|");
        std::string handlerID("NoHandlerID");
        std::vector<std::string> l_cmdVec;
        if (addChecksum(queryId)) {
            ctrl().curiQuery(queryId, handlerID);
            parseInput(handlerID, l_cmdVec);
            if (l_cmdVec[0].compare("ID") == 0) {
                m_equipmentId = l_cmdVec[1];
                ctrl().setS("HandlerID", m_equipmentId);
            }
            if (m_showDebugInfo) std::cout << "... and the Handler ID: " << m_equipmentId.c_str() << std::endl;
        }
    } else if (m_cmdVec[0].compare("ID?") == 0) { // Status function, never handled by slave.
        std::string reply("ID|");
        std::string l_host("localhost");
        ctrl().getS("Hostname", l_host);
        reply += l_host;
        if (addChecksum(reply)) {
            if (m_showDebugInfo) {
                if (m_mode == MASTER) {
                    std::cout << "MASTER::ID?: " << readVal.c_str()  << " ,reply: " << reply.c_str() << std::endl;
                } else {
                    std::cout << "SLAVE::ID?: " << readVal.c_str()  << " ,reply: " << reply.c_str() << std::endl;
                }
            }
            if (!ctrl().curiWrite(reply)) return false;
        }

        //ask handler for its ID
        std::string queryId("ID?|");
        std::string handlerID("NoHandlerID");
        std::vector<std::string> l_cmdVec;
        if (addChecksum(queryId)) {
            ctrl().curiQuery(queryId, handlerID);
            parseInput(handlerID, l_cmdVec);
            if (l_cmdVec[0].compare("ID") == 0) {
                m_equipmentId = l_cmdVec[1];
                ctrl().setS("HandlerID", m_equipmentId);
            }
            if (m_showDebugInfo) std::cout << "... and the Handler ID: " << m_equipmentId.c_str() << std::endl;
        }
    } else if (m_cmdVec[0].compare("ST") == 0) {
        bool b = false;
        ctrl().getB("Lot Start Allowed", b);
        if ((!b) || (m_cmdVec.size() < 5)) {
            std::string reply("TS|-68|No Lot Started");
            if (addChecksum(reply)) {
                if (m_showDebugInfo) {
                    if (m_mode == MASTER) {
                        std::cout << "MASTER::ST:Lot Start Allowed " << readVal.c_str()  << " ,reply: " << reply.c_str() << std::endl;
                    } else {
                        std::cout << "SLAVE::ST:Lot Start Allowed " << readVal.c_str()  << " ,reply: " << reply.c_str() << std::endl;
                    }
                }
                if (!ctrl().curiWrite(reply)) return false;
            }
            return false;
        } else if (m_inTest) {
            std::string reply("TS|1|Measurement busy");
            if (addChecksum(reply)) {
                if (m_showDebugInfo) {
                    if (m_mode == MASTER) {
                        std::cout << "MASTER::ST:m_inTest " << readVal.c_str()  << " ,reply: " << reply.c_str() << std::endl;
                    } else {
                        std::cout << "SLAVE::ST:m_inTest " << readVal.c_str()  << " ,reply: " << reply.c_str() << std::endl;
                    }
                }
                if (!ctrl().curiWrite(reply)) return false;
            }
            return false;
        }

        if (m_mode == MASTER) {
            // pass through to slave, check response
            if (m_showDebugInfo) std::cout << "MASTER:write to slave: " << readVal.c_str()  << std::endl;
            ctrl().curiWrite(readVal, m_slaveAccessID); // Will work on this again tomorrow, just get simple function today.
            return false;
#if 0
            if (ctrl().curiQuery(readVal, reply, m_slaveAccessID)) {
                if (reply.compare("Slave Testing") != 0) {
                    reply = "TS|-68|Could not start test"; // Need to find correct code.
                    if (addChecksum(reply)) {
                        ctrl().curiWrite(reply);
                    }
                    return false;
                } else m_inTest = true;
            }
#endif
        }

        // Let the master do this calculation also, that way it has all the device info
        // and sites testing available for the controller applicaiton.

        if (m_cmdVec.size() == 5) { // Single site operation, I am ignoring most of the information at this point, just passing it to variables & ET stack
            activeDuts[0] = 1; // Site 1 active.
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
                unsigned long l_reportedSockets = 0;
                unsigned long l_reportedSites = 0;
                sscanf(m_cmdVec[1].c_str(), "%ld", &l_reportedSockets);
                sscanf(m_cmdVec[2].c_str(), "%ld", &l_reportedSites);
                size_t l_siteRef = 4;
                std::string l_sep = "";
                std::string l_devNum(""), l_prevBin(""), l_logFlag(""), l_tranInfo("");
                unsigned long site = 0;
                for (unsigned long socketIdx = 0; socketIdx < l_reportedSockets; socketIdx++, l_siteRef++) {
                    for (unsigned long siteIdx = 0; siteIdx < l_reportedSites; siteIdx++, l_siteRef += 5) {
                        if (m_cmdVec[l_siteRef].compare("0") != 0) { // Site active.
                            std::string l_siteStr(l_sep);
                            if (m_Special2Sockets1Site) {
                                if ((l_reportedSockets == 2) && (l_reportedSites == 1) && (site == 1)) {
                                    activeDuts[2] = 1;
                                    l_siteStr += "2:";
                                } else {
                                    char buffer[32];
                                    sprintf(buffer, "%lu:", site);
                                    l_siteStr += buffer;
                                    activeDuts[site] = 1;
                                }
                            } else {
                                char buffer[32];
                                sprintf(buffer, "%lu:", site);
                                l_siteStr += buffer;
                                activeDuts[site] = 1;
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
                unsigned long l_reportedSites = 0;
                sscanf(m_cmdVec[1].c_str(), "%ld", &l_reportedSites);
                size_t l_siteRef = 2;
                std::string l_sep = "";
                std::string l_devNum(""), l_prevBin(""), l_logFlag(""), l_tranInfo("");
                for (unsigned long idx = 0; idx < l_reportedSites; idx++, l_siteRef += 5) {
                    if (m_cmdVec[l_siteRef].compare("0") != 0) { // Site active.
                        char buffer[32];
                        sprintf(buffer, "%lu:", idx);
                        std::string l_siteStr(l_sep);
                        l_siteStr += buffer;
                        activeDuts[idx] = 1;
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
        //if (m_showDebugInfo) {
        //    std::cout << "m_multiModeET = " << (m_multiModeET ? "true" : "false") << std::endl;
        //    std::cout << "m_multipleMultiModeET = " << (m_multipleMultiModeET ? "true" : "false") << std::endl;
        //}



        if (m_mode == DIRECT) {
            std::string reply("TS|0|OK");
            if (addChecksum(reply)) {
                if (m_showDebugInfo) std::cout << "DIRECT::send: " << reply.c_str() << std::endl;
                if (!ctrl().curiWrite(reply)) return false;
            }
        } else {
            if (m_showDebugInfo) {
                if (m_mode == MASTER)
                    std::cout << "MASTER::send: 'Slave Testing'" << std::endl;
                else if (m_mode == SLAVE)
                    std::cout << "SLAVE::send: 'Slave Testing'" << std::endl;
            }
            if (!ctrl().curiWrite("Slave Testing")) return false;

            m_inTest = (START_DEVICE == evt);
            if (!m_inTest) { // For some reason the emulator sent ST with all sites deactivated. Just pass it back as an ET...
                std::string l_writeET("");
                m_cmdVec[0] = "ET";
                for (size_t idx = 0; idx < m_cmdVec.size(); idx++) {
                    if (idx) l_writeET += "|";
                    l_writeET += m_cmdVec[idx];
                }

                if (addChecksum(l_writeET)) {
                    if (m_showDebugInfo) std::cout << "theHandler::in 'For some reason the emulator sent ET, but we are testing already...': " << l_writeET.c_str() << std::endl;
                    if (!ctrl().curiWrite(l_writeET)) return false;
                }

            }
        }
        //debug leyk
        if (m_inTest && m_showDebugInfo) {
            if (evt == START_DEVICE) {
                if (m_mode == MASTER) {
                    std::cout << "MASTER::START_DEVICE: " << readVal.c_str() << std::endl;
                } else {
                    std::cout << "SLAVE::START_DEVICE: " << readVal.c_str() << std::endl;
                }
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
        sprintf(buffer, "%ld", binIter->second.hardBin);
        m_cmdVec[2] = buffer;
    } else {
        if (m_multipleMultiModeET) {
            unsigned long l_reportedSockets = 0;
            unsigned long l_reportedSites = 0;
            sscanf(m_cmdVec[1].c_str(), "%ld", &l_reportedSockets);
            sscanf(m_cmdVec[2].c_str(), "%ld", &l_reportedSites);
            size_t l_siteRef = 4;

            long site = 0;
            for (unsigned long socketIdx = 0; socketIdx < l_reportedSockets; socketIdx++, l_siteRef++) {
                for (unsigned long siteIdx = 0; siteIdx < l_reportedSites; siteIdx++, l_siteRef += 5) {
                    if (m_cmdVec[l_siteRef].compare("0") != 0) { // Site active.
                        for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
                            if (m_Special2Sockets1Site) {
                                if ((l_reportedSockets == 2) && (l_reportedSites == 1) && (site == 1)) {
                                    if (binIter->second.siteNumber == 2) {
                                        char buffer[32];
                                        sprintf(buffer, "%ld", binIter->second.hardBin);
                                        m_cmdVec[l_siteRef+2] = buffer;
                                        break;
                                    }
                                } else {
                                    if (binIter->second.siteNumber == site) {
                                        char buffer[32];
                                        sprintf(buffer, "%ld", binIter->second.hardBin);
                                        m_cmdVec[l_siteRef+2] = buffer;
                                        break;
                                    }
                                }   // End if l_reportedSockets
                            } else {
                                if (binIter->second.siteNumber == site) {
                                    char buffer[32];
                                    sprintf(buffer, "%ld", binIter->second.hardBin);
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
            unsigned long l_firstBinLoc = 4;
            for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {
                char buffer[32];
                sprintf(buffer, "%ld", binIter->second.hardBin);
                m_cmdVec[(l_firstBinLoc + (5*binIter->second.siteNumber))] = buffer;
            }
        }
    }
    std::string l_writeET("");
    for (size_t idx = 0; idx < m_cmdVec.size(); idx++) {
        if (idx) l_writeET += "|";
        l_writeET += m_cmdVec[idx];
    }

    if (m_multipleMultiModeET) {
        l_writeET += "|";
    }

    if (addChecksum(l_writeET)) {
        if (m_showDebugInfo) std::cout << "SLAVE::send binning: " << l_writeET.c_str() << std::endl;
        if (!ctrl().curiWrite(l_writeET)) return false;
    }

    return true;
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::parseInput(const std::string& csStr, std::vector<std::string>& outData)
{ // IF slave mode, then the check sum has already been removed.
    if (csStr.length() == 0) return false;
    std::istringstream l_parts(csStr);
    std::string tmpStr("");
    bool foundDoubleSeparator = false;

    try {
        outData.clear();
    } catch (...) {
    }
    while (!l_parts.eof()) {
		std::getline(l_parts, tmpStr, '|');
        outData.push_back(tmpStr);

        //In Multiple Multisite mode there will be cases of || inside the string
        if (tmpStr.empty()) {
            foundDoubleSeparator = true;
        }
    }


    if (outData.size() < 2) return false; // need at least 2 entries, the command and the checksum
    unsigned l_strChecksum = 0;
    if (!sscanf(outData.back().c_str(), "%ud", &l_strChecksum)) return false; // did not scan a number, therefore bad checksum
    outData.pop_back(); // clear the checksum from the outData list.

    // Store the local Multiple Multisite mode when an ST command received
    if (outData[0].compare("ST") == 0) {
        m_multipleMultiModeET = foundDoubleSeparator;
    }

    // Now calculate the checksum
    unsigned l_cs = 0;
    for (size_t idx = 0; idx < outData.size(); idx++) {
        for (size_t strPos = 0; strPos < outData[idx].length(); strPos++) l_cs += (unsigned) outData[idx][strPos];
    }

    // Now add in the '|' checksum.
    l_cs += (outData.size() * (unsigned) '|');
    l_cs &= 0x0FF;

    if (m_showDebugInfo) {
        if (m_mode == MASTER) {
            std::cout << "MASTER::parseInput: " << csStr.c_str() << std::endl;
        } else {
            std::cout << "SLAVE::parseInput: " << csStr.c_str() << std::endl;
        }
        //std::vector<std::string>::const_iterator iterOut;
        //int i=0;
        //for (iterOut = outData.begin(); iterOut != outData.end(); ++iterOut, i++) {
        //    std::cout << i << " [" << (*iterOut).c_str() << "]" << std::endl;
        //}
    }

    return(l_cs == l_strChecksum);
}

bool theHandler::addChecksum(std::string& csStr)
{
    if (csStr.length() == 0) return false;

    if (csStr[csStr.length()-1] != '|') csStr += "|";
    unsigned l_cs = 0;
    for (size_t idx = 0; idx < csStr.length(); idx++) l_cs += (unsigned) csStr[idx];
    l_cs &= 0x0FF;
    char buf[8];
    sprintf(buf, "%03u", l_cs);
    csStr += buf;


    return true;
}

//
//bool theHandler::setEndTest(long site, endTestStatus status, long softBin, long hardBin, bool retest = false, const std::string &softBinID = "", const std::string &hardBinID = "")
//{
//    if (m_showDebugInfo) {
//        if (m_mode == MASTER) {
//            std::cout << "MASTER::setEndTest:retest: " << retest << std::endl;
//        } else {
//            std::cout << "SLAVE::setEndTest:retest: " << retest  << std::endl;
//        }
//    }
//
//
//    return true;
//}
//







