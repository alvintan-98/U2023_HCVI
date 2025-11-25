
// #define SHOW_DEBUG_BINNING

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <sstream>
#include <iostream>
#include <cmos_PrecisionTimer.h>
#include <curi_utils_thread.h>
#include <curi_utils_stack.h>

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

#define SRQ_VALID  0x40

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

enum {
    LISTEN_THREAD = 1,
    CMD_THREAD
};

class theHandler : public curi::plugins::equipment, public curi::utilities::CThreadCallback {
private:
    std::string m_lotID;
    int32_t m_lotNumber;
    std::vector <std::string> m_sitesToBin;
    std::string m_panelID;
    bool m_and_QA_Data;
    int32_t m_QA_offset;
    bool m_ibclr_handshake;
    bool m_showDebugInfo;
    bool m_binFT;
    bool m_binQA;
    int32_t m_FTonQA;
    bool m_doAgain;
    bool m_haveSync;
    bool m_extTempVer;
    bool m_extTempChecked;
    bool m_extPanVer;
    bool m_activeController;
    std::string m_extComms;
    std::string m_verifyStatus;
    std::string m_verifyReply;
    curi::utilities::CThread m_ctrlListenThread;
    curi::utilities::CThread m_ctrlCmdThread;
    curi::utilities::CDataStack m_extCtrlFifo;
    curi::utilities::CDataStack m_cmdListner;
    bool m_exitListener;
    std::string m_bufferedPanel;


public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    ~theHandler() {
        m_exitListener = true;
        m_ctrlListenThread.stop(); m_ctrlCmdThread.stop();
    }

    bool InitEquipment(void);
    bool ShutdownEquipment(void);
    bool StartAutoTest(void);


    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);

    bool onLotStart(std::string& lotID, CURI_LONG& lotNumber) {
        lotID = m_lotID;
        m_lotNumber = lotNumber;
        return true;
    }

    bool onLotEnd(const std::string& lotID, CURI_LONG lotNumber) {
        return  true; // Not sure we need this overload.
    }

    inline bool doAgain(void) { return m_doAgain; }
    inline bool doAgain(bool b) { m_doAgain = b; return m_doAgain; }
    inline const std::string& verifyStatus(void) { return m_verifyStatus; }
    inline const std::string& verifyReply(void) { return m_verifyReply; }

    bool syncExt(bool forceSync = false) {
        if (!m_activeController) return false;
        if (forceSync) m_haveSync = false;

        m_doAgain = false;
        m_verifyStatus = "FAIL";
        m_verifyReply = "";

        if (!m_haveSync) {

            int32_t syncCnt = 0;
            CURI_LONG l_ignore = 0;
            CURI_LONG l_syncRef = rand();
            char buffer[1024];
       
            std::string reply("");
            do {
                if (m_extCtrlFifo.size() > 0) m_extCtrlFifo.clear(100); // wait max 100ms for clear.
                // while (m_extCtrlFifo.size() > 0) m_extCtrlFifo.pop(reply, 10);
                l_syncRef = rand();
                if (!ctrl().directCommand("CLEAR_QUEUE", l_ignore, m_extComms)) return false;
                sprintf(buffer, "MCT_SYNC %" _CURI_STRINGIFY_(_CURI_LONG_FS_) , l_syncRef);     
                if (!ctrl().curiWrite(buffer, m_extComms)) return false;
                if (m_extCtrlFifo.pop(reply, 200)) { // wait max 100ms for pop.
                        if (_STRNICMP_(buffer, reply.c_str()) == 0) m_haveSync = true;
                }
                syncCnt++;
            } while (!m_haveSync && (syncCnt < 5)); // 100ms*5 = 500ms
        }

        return m_haveSync;
    }


    bool verifyWithController(const std::string& data, int32_t timeout = 250) {
        if (!m_activeController) return true;
        if (!syncExt()) return false;

        CURI_LONG l_syncRef = rand();

        char buffer[1024];
        sprintf(buffer, "V %" _CURI_STRINGIFY_(_CURI_LONG_FS_) ":", l_syncRef);
        if (!ctrl().curiWrite(std::string(buffer) + data, m_extComms)) return false;
        bool l_haveVer = false;
        int32_t l_verCnt = 0;
        int32_t l_verCntMax = 10; // each timeout read is approx 10ms, this causes the loop below to terminate after 100ms.
        bool l_inSync = false;
        std::string reply("");
        do {
            if (m_extCtrlFifo.pop(reply, timeout)) { // wait max 50ms for pop.
                if (_STRNICMP_(buffer, reply.c_str()) == 0) {
                    // Got back V <rand>: string, review response.
                    // set getout flag
                    l_inSync = true;
                    l_verCnt = l_verCntMax+1;
                    size_t replyPos = reply.find_first_not_of(" \t:", strlen(buffer));
                    if (replyPos != std::string::npos) {
                        if (_STRNICMP_("OK", reply.substr(replyPos).c_str()) == 0) {
                            l_haveVer = true;
                        }
                        else if (_STRNICMP_("AGAIN", reply.substr(replyPos).c_str()) == 0) {
                            l_haveVer = true;
                            m_doAgain = true;
                        }
                        size_t splitMe = reply.find_first_of(":");
                        if (splitMe != std::string::npos) {
                            m_verifyStatus = reply.substr(0, splitMe);
                            m_verifyReply = reply.substr(splitMe+1);
                        }
                        else {
                            m_verifyStatus = m_verifyReply = reply;
                        } 
                    }
                }
            }
            l_verCnt++;
        } while (!l_haveVer && (l_verCnt < l_verCntMax));
        m_haveSync = l_inSync; // Will cause a buffer clear if we did not get a sync reply.
        return l_haveVer;
    }

    bool doSocketListener(void) {
        while (!m_exitListener && !stopRequested()) {
            std::string reply;
            if (ctrl().curiRead(reply, m_extComms)) {
                if (_STRNICMP_("GetTemp", reply.c_str()) == 0) m_cmdListner.push(reply);
                else m_extCtrlFifo.push(reply);
            }
        }
        return true;
    }

    bool doCmdListener(void) {
        std::string cmd("");
        while (!m_exitListener && !stopRequested()) {
            if (m_cmdListner.pop(cmd, 100)) {
                if (_STRNICMP_("GetTemp", cmd.c_str()) == 0) {
                   std::string reply("");
                   if (ctrl().curiQuery("GetTemperatureStatus", reply)) m_extTempChecked = verifyWithController(reply, 10000);
                }
            }
        }
        return true;
    }

    bool run(CURI_LONG userID, void *pUserData) {
        if (userID == LISTEN_THREAD) return doSocketListener();
        else if (userID == CMD_THREAD) return doCmdListener();

        return false;
    }

private:
};

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "MCT Tapestry", "1.0");
    return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

#ifdef WINDOWS_CURI

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#endif

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

theHandler::theHandler(curi::plugins::equipment_controller& cCtrl,
                       const std::string& name,
                       const std::string& rev) : equipment(cCtrl)
{
    driverID(name);
    driverRevision(rev);

    m_lotID = "Unknown Lot";
    m_lotNumber = 1;
    try { m_sitesToBin.clear(); } catch (...) {}
    m_panelID = "";
    m_and_QA_Data = false;
    m_QA_offset = 999;
    m_ibclr_handshake = false;
    m_showDebugInfo = false;
    m_binFT = true;
    m_binQA = true;
    m_FTonQA = -1;
    m_haveSync = false;
    m_extTempVer = false;
    m_extTempChecked = false;
    m_extPanVer = false;
    srand(time(NULL));
    m_extComms = "ExtCtrl";
    m_exitListener = false;
    m_activeController = false;
    m_bufferedPanel = "";
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::InitEquipment(void)
{

	CURI_LONG value = 4;
	ctrl().getL("Sites Supported", value);
	ctrl().sitesSupported(value);

    // This should not be needed, kept here in case of lessons learned in the field.
    // Basically the GPIB config setting "IbcUnAddr" correctly unlistens the handler.
    ctrl().getB("Use IBCLR in Handshake", m_ibclr_handshake);
    ctrl().getB("ShowDebugInfo", m_showDebugInfo);
    ctrl().getB("Bin With QA Data", m_and_QA_Data);
    ctrl().getB("Bin FT", m_binFT);
    ctrl().getB("Bin QA", m_binQA);
    CURI_LONG tempQAoffSet = m_QA_offset;
    ctrl().getL("Bin QA Offset", tempQAoffSet);
    m_QA_offset = tempQAoffSet;
    m_FTonQA = -1;
    CURI_LONG tempFTonQA = m_FTonQA;
    ctrl().getL("FT Bin when QA", tempFTonQA);
    m_FTonQA = tempFTonQA;
    ctrl().getB("External Temperature Validation", m_extTempVer);
    ctrl().getB("External Panel ID Validation", m_extPanVer);
    m_bufferedPanel = "";

    m_extTempChecked = false;

    m_activeController = m_extTempVer || m_extPanVer;

    if (m_activeController) {
        m_ctrlListenThread.setCallback(this);
        m_ctrlListenThread.setUserData(LISTEN_THREAD);
        m_ctrlCmdThread.setCallback(this);
        m_ctrlCmdThread.setUserData(CMD_THREAD);
        m_ctrlListenThread.start();
        m_ctrlCmdThread.start();
        syncExt(true);
    }
    else {
        m_ctrlListenThread.stop(); m_ctrlCmdThread.stop();
    }

// Testing first failure

    return true;
}

bool theHandler::ShutdownEquipment(void)
{
    m_ctrlListenThread.stop(); m_ctrlCmdThread.stop();
    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::StartAutoTest(void)
{

    try { m_sitesToBin.clear(); } catch (...) {}
    m_panelID = "";
    if (m_activeController) {
        m_ctrlListenThread.start(); m_ctrlCmdThread.start(); syncExt();
    }
    m_bufferedPanel = "";
    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    if (m_activeController) {
        m_ctrlListenThread.start(); m_ctrlCmdThread.start(); syncExt();
    }
    CURI_LONG l_spoll = 0;

    if (!ctrl().directCommand("SERIAL_POLL", l_spoll)) return false;


    std::string reply("");

    if (((l_spoll & SRQ_VALID) != SRQ_VALID) && (m_bufferedPanel.length() == 0)) return 0;

    if (m_bufferedPanel.length()) {
        reply = m_bufferedPanel;
        m_bufferedPanel = ""; // Will get reset again if sync fails.
    }
    else if (!ctrl().curiRead(reply)) return false;


    if (reply.length() == 0) return false;

    if (_STRNICMP_("SetTemperatureStatus", reply.c_str()) == 0) {
        if (!m_extTempVer) return false; // Ignoring if not verifying, re-enter poll.
        m_extTempChecked = verifyWithController(reply);
        if (doAgain()) ctrl().curiWrite("GetTemperatureStatus");
    }

    if (_STRNICMP_("Set PanelComplete", reply.c_str()) == 0) {
            if (m_extPanVer) verifyWithController(std::string("PanelComplete ") + m_panelID);
	    m_panelID = "";
            return false;
	}

    if (_STRNICMP_("Set StartTest", reply.c_str()) != 0) return false;

    if (m_extTempVer && !m_extTempChecked) return false;

    size_t l_startStripID = reply.find_first_of('\"');
    size_t l_endStripID = reply.find_last_of('\"');

    // Check for badly formatted lot ID strings, can cause parsing to go out later.
    if ((std::string::npos == l_startStripID) || (std::string::npos == l_endStripID)) return false;

    m_panelID = reply.substr(l_startStripID+1, (l_endStripID - l_startStripID - 1));
    ctrl().setS("Panel ID", m_panelID);
    if (m_extPanVer) {
        bool ok = false;
        do {
            ok = verifyWithController(std::string("PanelID ") + m_panelID);
        } while (!ok && doAgain());
        if (!ok) {
            // need to buffer.
            m_bufferedPanel = reply;
            return false;
        }
    }
    if (m_sitesToBin.size()) m_sitesToBin.clear(); // Prevent excetptions from vector

    // The tapestry takes care of the tester site translation, the first entry will
    // always be site 1, 2nd site 2 etc.
    // If a site is being tested, it will contain the Reference co-ordinate of the device under test, ie A1, C7 etc.

    // Make sure we remove any white space from the start, the spec says there will
    // be no white space in teh sites ready string.
    // 
    size_t l_startSitesReady = reply.find_first_not_of(" \t", l_endStripID+1);
    std::istringstream l_siteData(reply.substr(l_startSitesReady, std::string::npos));

    while (!l_siteData.eof()) {
        std::string l_curSite("");
        std::getline(l_siteData, l_curSite, ',');
        if (l_curSite.length() > 0) {
            activeDuts[m_sitesToBin.size()] = 1;
            evt = START_DEVICE;

        }
        m_sitesToBin.push_back(l_curSite);
    }

    if (m_ibclr_handshake) {
        CURI_LONG l_ignore = 0;
        ctrl().directCommand("IBCLR", l_ignore); // Just send the ibclr, do not spin on reads.
    }

    if (m_showDebugInfo) {
        std::cout << "Strip ID: " << m_panelID << std::endl;
        for (size_t idx = 0; idx < m_sitesToBin.size(); idx++) {
            std::cout << "Site " << idx+1 << ": " << m_sitesToBin[idx] << std::endl;
        }
    }
    return (START_DEVICE == evt);
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

bool theHandler::BinOut(const binInfoArray& binMap)
{
    bool ok = true;

    binInfoArray::const_iterator binIter;

    for (binIter = binMap.begin(); binIter != binMap.end(); binIter++) {

        try {
            if (m_sitesToBin[binIter->second.siteNumber].length() > 0) { // Don't bin an unmarked site
                CURI_LONG l_ftBin = -1;
                CURI_LONG l_qaBin = -1;

                if (m_binFT) {
                    l_ftBin = binIter->second.hardBin;
                    if ((m_binQA) && (binIter->second.softBin > m_QA_offset)) {
                        l_qaBin = binIter->second.softBin;
                        if (m_FTonQA > -1) l_ftBin = m_FTonQA;
                    }
                }
                else if (m_binQA) l_qaBin = binIter->second.softBin;


                char buffer[128];
                if (m_and_QA_Data) sprintf(buffer, ",%" _CURI_STRINGIFY_(_CURI_LONG_FS_) ",%" _CURI_STRINGIFY_(_CURI_LONG_FS_) , l_ftBin, l_qaBin);
                else               sprintf(buffer, ",%" _CURI_STRINGIFY_(_CURI_LONG_FS_) , l_ftBin);

                m_sitesToBin[binIter->second.siteNumber] += buffer;
            }
        } catch (...) {} // Array out of bounds, should not happen, but easier to catch than check.
	}

    std::string l_binning("Set Bin ");

    if (m_and_QA_Data) l_binning += "And QA Data ";
    l_binning+= "\"" + m_panelID + "\" ";

    bool l_binnedOne = false;
    for (size_t idx = 0; idx < m_sitesToBin.size(); idx++) {
        if (m_sitesToBin[idx].length() > 0 ) {
            if (l_binnedOne) l_binning += ",";
            else l_binnedOne = true;
            l_binning += m_sitesToBin[idx];
        }
    }


    if (m_showDebugInfo) std::cout << "Bin String: " << l_binning << std::endl;

    ok = ctrl().curiWrite(l_binning);

    try { m_sitesToBin.clear(); } catch (...) {}

    if (m_ibclr_handshake) {
        _SLEEP_MSEC_(30);
        CURI_LONG l_ignore = 0;
        ctrl().directCommand("IBCLR", l_ignore); // Just send the ibclr, do not spin on reads, the handler really needs this... strange.
    }

    return ok;
}
