#include <cmos_curi_platform.h>
#include <cmos_curi_communications.h>
#include <cmos_PrecisionTimer.h>
#include <iostream>
#include "twac_comms.h"
#include <TWAC.hxx>


CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl)
{
    comm_link *cLink = new comm_link(ctrl);
    return cLink;
}


CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr)
{
    if (commPtr == NULL) return false;
    comm_link *cPtr = (comm_link *)(commPtr);
    delete cPtr;

    commPtr = NULL;

    return true;
}
//////////////////////////////////////////////


comm_link::comm_link(curi::plugins::comms_controller& ctrl) : m_ctrl(ctrl), m_twac(NULL)
{
    m_termString = "\r\n";
}


comm_link::~comm_link()
{
    if (NULL != m_twac) {
        delete m_twac; m_twac = NULL;
    }
}



bool comm_link::testBoolSetting(const std::string& setting, bool defSetting)
{
    std::string l_setting = (defSetting ? "true" : "false");
    m_ctrl.getValue(setting, l_setting);

    if (_STRNICMP_("true", l_setting.c_str()) == 0) defSetting = true;
    else if (_STRNICMP_("yes", l_setting.c_str()) == 0) defSetting = true;
    else if (_STRNICMP_("on", l_setting.c_str()) == 0) defSetting = true;
    else if (_STRNICMP_("1", l_setting.c_str()) == 0) defSetting = true;

    else if (_STRNICMP_("false", l_setting.c_str()) == 0) defSetting = false;
    else if (_STRNICMP_("no", l_setting.c_str()) == 0) defSetting = false;
    else if (_STRNICMP_("off", l_setting.c_str()) == 0) defSetting = false;
    else if (_STRNICMP_("0", l_setting.c_str()) == 0) defSetting = false;

    return defSetting;
}

bool comm_link::initComms(void)
{
    if (!m_ctrl.getS("Termination", m_termString)) termination(std::string("\r\n"));
    else convertTermination();

    if (NULL != m_twac) {
        delete m_twac;
        m_twac = NULL;
    }

    std::string l_TWAC_in("");
    std::string l_TWAC_out("");
    if (!m_ctrl.getS("TWAC In", l_TWAC_in) || !m_ctrl.getS("TWAC Out", l_TWAC_out)) return false;

    m_twac = new TWAC(l_TWAC_in.c_str(), l_TWAC_out.c_str());

    if (!m_twac->Open(l_TWAC_in.c_str(), l_TWAC_out.c_str())) {
        delete m_twac;
        m_twac = NULL;
        return false;
    }

    bool ok = clearComms();
    return ok;
}

bool comm_link::clearComms(bool fullClear)
{
    bool ok = true;

    char rcvstr[5];
    char errstr[50];
    int pipestat = m_twac->Recv();

    switch (pipestat) {
    case 1: strcpy(rcvstr, m_twac->GetRecvMsg());           // Unexpecte data, read it so pipe is clean
        sprintf(errstr, "Clearing unexpected data on TestWare pipe 0x%d 0x%d", rcvstr[0], rcvstr[1]);
//        LogTestWareError(errstr, "", 0);
        break;                
    case 2: break;                //   Pipe can be read, and no data sitting on it. Everything OK.
    default: 
//    LogTestWareError("Read pipe FAILED in TestWareClearPipe", "", 0);
        ok = false;
    }
    return ok;
}

bool comm_link::verifyComms(void)
{
    if (NULL == m_twac) {
        if (!initComms()) return false;
    }
    return true;
}

bool comm_link::settingUpdated(const std::string& token)
{
    bool handledUpdate = false;
    if (_STRNICMP_("termination", token.c_str()) == 0) {
        std::string str("\r\n");
        m_ctrl.getS("Termination", str);
        termination(str);
        handledUpdate = true;
    }

    return handledUpdate;
}

bool comm_link::directCommand(const std::string& command, std::string& reply)
{
    if (!verifyComms()) return false;
    bool ok = true;

    if (_STRNICMP_("ACK", command.c_str()) == 0) m_twac->SendACK();
    else if (_STRNICMP_("NACK", command.c_str()) == 0) m_twac->SendNACK();


    return ok;
}

bool comm_link::directCommand(const std::string& command, long& reply)
{
    if (!verifyComms()) return false;
    bool ok = true;

    return ok;
}

bool comm_link::directCommand(const std::string& command, unsigned char& reply)
{
    if (!verifyComms()) return false;
    bool ok = true;

    return ok;
}

std::string& comm_link::termination(const std::string& term)
{
    m_termString = term;

    convertTermination();

    return m_termString;
}

void comm_link::convertTermination(void)
{
    std::string newTerm = "";
    if (m_termString.size() > 0) {
        size_t i;
        for (i = 0; i < m_termString.size(); i++) {
            if (m_termString[i] == '\\') {
                i++;
                if (i < m_termString.size()) {
                    if ((m_termString[i] == 'r') || (m_termString[i] == 'R')) newTerm += "\r";
                    else if ((m_termString[i] == 'n') || (m_termString[i] == 'N')) newTerm += "\n";
                    else {
                        newTerm += m_termString[i-1]; newTerm += m_termString[i];
                    } // Just pass on the data
                } else newTerm =+ m_termString[i-1]; // somehow got past the end of string, pass last char over.
            } else newTerm += m_termString[i];
        }
        m_termString = newTerm;
    }
    m_ctrl.setS("Termination", m_termString);
}

bool comm_link::commsRead(std::string& reply)
{
    if (!verifyComms()) return false;

    reply = "";

    try {
        // Returns 0 Error, 1, Data, 2, waiting on data

        if (1 == m_twac->Recv()) {
            reply =  m_twac->GetRecvMsg();
        }

    } catch (...) {
        reply = "";
    }

    return(reply.size() > 0 ? true : false);
}

bool comm_link::commsWrite(const std::string& command)
{
    if (!verifyComms()) return false;

    bool writeOk = false;

   std::string lSend = command + m_termString;
    try {
        // Returns 0 Error, 1, Data, 2, waiting on data
        writeOk = (0 != m_twac->Send(lSend.c_str()));
    } catch (...) {
        writeOk = false;
    }

    return writeOk;
}

#define RETRY_DELAY_ms 10
#define USER_LOG_INTERVAL 100

bool comm_link::commsQuery(const std::string& command, std::string& reply)
{
    if (!verifyComms()) return false;

    bool queryOk = false;

    int l_rw = 0;

   std::string lSend = command + m_termString;
    try {
        // Returns 0 Error, 1, Data, 2, waiting on data
        queryOk = (0 != (l_rw =  m_twac->SendAndRecv(lSend.c_str())));
    } catch (...) {
    }


    bool l_waiting = false;
    cmos_PrecisionTimer l_timer;
    unsigned int l_userNotify;
//    while ((2 == l_rw) && (idx < 10)) 
    while (2 == l_rw) {
        _SLEEP_MSEC_(RETRY_DELAY_ms);
        l_rw = m_twac->Recv();
        l_userNotify++;
        if ((l_userNotify % USER_LOG_INTERVAL) == 0) {
            // if (!l_waiting) { // log only once
//                LogTestWareError("Waiting on TWAC response", cmd, rtnval);
std::cerr << "1. Waiting on TWAC response: " << command << std::endl;
                l_waiting = true;
            // }
//            NotifyUser("Waiting on TWAC response"); // keep bugging user till they fix it (no other way out of this loop!)
        }
    }


    if (l_waiting) { // log the recovery
        l_timer.mark();
        //recmsg << "TWAC responded after " << l_timer.getTimeStr() << std::endl;
//        LogTestWareError(recmsg, cmd, rtnval);
std::cerr << "2. Waiting on TWAC response: " << command << std::endl;
    }
queryOk = (1 == l_rw);
    if (l_rw == 0) {
//        LogError("HandlerQuery Failed Send : %s", cmd);
//        return FALSE;
    } else if (l_rw == 1) {
        reply =  m_twac->GetRecvMsg();
    }

    return queryOk;
}
