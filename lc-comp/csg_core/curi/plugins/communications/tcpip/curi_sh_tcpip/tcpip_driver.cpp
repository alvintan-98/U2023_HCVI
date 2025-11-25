#include "tcpip_driver.h"
#include "tcpip_socket.h"

#include <memory.h>
#include <sstream>


#include <iostream>

//=================================================

CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl); 
CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr);

//=================================================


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

//=================================================


comm_link::comm_link(curi::plugins::comms_controller& ctrl) : m_ctrl(ctrl)
{
    m_socketPort.clear();
    m_showDebugInfo = false;
    m_replyTimeout = 500; //leyk added the default timeout for tcp/ip replies 
}

bool comm_link::initComms(void)
{
    std::string tmpStr = "FALSE";
    m_ctrl.getValue("ShowDebugInfo", tmpStr);
    if (_STRNICMP_("TRUE", tmpStr.c_str()) == 0) m_showDebugInfo = true;
    else m_showDebugInfo = false;
    if (m_showDebugInfo) std::cout << "ShowDebugInfo: turned on" << std::endl;


    tmpStr = "8080";
    m_ctrl.getValue("Port", tmpStr);
    unsigned int ui;
    sscanf(tmpStr.c_str(), "%ud", &ui);
    m_socketPort.port(ui);

    tmpStr = "TARGET_FQN";
    bool b = ((m_ctrl.getValue("TargetLookup", tmpStr).compare("TARGET_FQN") == 0) ? true : false);
    m_socketPort.use_FQN(b);

    tmpStr = "CLIENT";
    b = ((m_ctrl.getValue("Mode", tmpStr).compare("SERVER") == 0) ? true : false);
    m_socketPort.serverMode(b);

    tmpStr = m_socketPort.FQN();
    m_ctrl.getValue("TARGET_FQN", tmpStr);
    m_socketPort.FQN(tmpStr);

    tmpStr = m_socketPort.ipAddress();
    m_ctrl.getValue("IP_ADDR", tmpStr);
    m_socketPort.ipAddress(tmpStr);

    tmpStr = m_socketPort.termination();
    m_ctrl.getValue("Termination", tmpStr);
    m_socketPort.termination(tmpStr);

    tmpStr = "500";
    m_ctrl.getValue("Timeout", tmpStr);
    sscanf(tmpStr.c_str(), "%ud", &ui);
    m_replyTimeout = (uint32_t)ui;


    if (m_showDebugInfo) {
        std::cout << "Init communication to robot:" << std::endl;
        std::cout << "    ip:  " << m_socketPort.ipAddress() << std::endl;
        std::cout << "  port:  " << m_socketPort.port() << std::endl;
        std::cout << "timeout: " << m_replyTimeout << std::endl;
    }
    return m_socketPort.startSocket();
}

bool comm_link::clearComms(bool fullClear)
{
    if (m_showDebugInfo) std::cout << "comm_link::clearComms:fullClear: >" << fullClear << std::endl;
    return true;
}

bool comm_link::settingUpdated(const std::string& token)
{
    if (m_showDebugInfo) std::cout << "comm_link::settingUpdated:token: >" << token << std::endl;
    return true;
}

bool comm_link::directCommand(const std::string& command, CURI_LONG& reply)
{
    bool ok = true;

    if (_STRNICMP_("QUEUE_SIZE", command.c_str()) == 0) {
        reply = (int32_t) m_socketPort.size();
    } else if (_STRNICMP_("CLEAR_QUEUE", command.c_str()) == 0) {
        reply = 1;
        m_socketPort.clear();
    } else ok = false;

    if (m_showDebugInfo) std::cout << "comm_link::directCommand >" << command << "< :reply (" _CURI_STRINGIFY_(_CURI_LONG_FS_) "): >" << reply << "<" << std::endl;

    return ok;
}

bool comm_link::directCommand(const std::string& command, std::string& reply)
{
    bool ok = true;

    if (_STRNICMP_("QUEUE_SIZE", command.c_str()) == 0) {
        int32_t l_reply = (int32_t) m_socketPort.size();
        char buf[1024];
        sprintf(buf, "%d", l_reply);
        reply = buf;
    } else if (_STRNICMP_("CLEAR_QUEUE", command.c_str()) == 0) {
        reply = "OK";
        m_socketPort.clear();
    }
//	else if (_STRNICMP_("USER_DIRECT", command.c_str()) == 0) {
    else { // Standard rta command, USER_DIRECT is not passed on from CURI
        ok = doUserCommand(command, reply);
        // Put this back into the main commands.
        if (ok && (reply.length() == 0)) reply = "OK";
    }

    if (m_showDebugInfo) std::cout << "comm_link::directCommand: >" << command << "< :reply: >" << reply << "<" << std::endl;

    return ok;
}

bool comm_link::commsRead(std::string& reply)
{
    // Start socket will return directly if already running
    bool ok = m_socketPort.startSocket();
    if (!ok) m_ctrl.setError(-100001, "Unable to connect socket to remote equipment");


    try {
        ok =  m_socketPort.pop_wait_front(reply, m_replyTimeout);
        if (!ok) m_ctrl.setError(m_socketPort.errorCode(), m_socketPort.errorStr());
        if (m_showDebugInfo) {
            if (!ok) {
                std::cout << "ERROR: recv: " << reply << " errorCode: " << m_socketPort.errorCode() << " errorStr: " << m_socketPort.errorStr().c_str() << std::endl;
            } else {
                std::cout << "recv: " << reply << std::endl;
            }
        }
    } catch (...) {
        ok = false;
        PRINT_EXCEPTION("comm_link::commsRead");
    }

    if (!ok) m_ctrl.setError(-10001, "Unknown Error during Ascii Read");

    return ok;
}

bool comm_link::commsWrite(const std::string& command)
{
    // Start socket will return directly if already running
    bool ok = m_socketPort.startSocket();
    if (!ok) m_ctrl.setError(-100001, "Unable to connect socket to remote equipment");

    try {
        if (m_showDebugInfo) std::cout << "send: " << command << std::endl;
        ok = m_socketPort.sendData(command);
        if (!ok) m_ctrl.setError(m_socketPort.errorCode(), m_socketPort.errorStr());
    } catch (...) {
        ok = false;
        PRINT_EXCEPTION("comm_link::commsWrite");
    }
    if (!ok) m_ctrl.setError(-10002, "Unknown Error during Ascii Write");

    return ok;
}

bool comm_link::commsQuery(const std::string& command, std::string& reply)
{
    // Start socket will return directly if already running
    bool ok = m_socketPort.startSocket();
    if (!ok) m_ctrl.setError(-100001, "Unable to connect socket to remote equipment");

    try {
        m_socketPort.clear();


        if (ok) ok = m_socketPort.pop_wait_front(reply, m_replyTimeout);
        if (m_showDebugInfo) {
            if (!ok) {
                std::cout << "ERROR: recv: " << reply << " errorCode: " << m_socketPort.errorCode() << " errorStr: " << m_socketPort.errorStr().c_str() << std::endl;
            } else {
                std::cout << "recv: " << reply << std::endl;
            }
        }

    } catch (...) {
        ok = false;
        PRINT_EXCEPTION("comm_link::commsQuery(const std::string& command, std::string& reply)");
    }

    if (!ok) m_ctrl.setError(-10003, "Unknown Error during Ascii Query");

    return ok;
}


bool comm_link::commsQuery(const BYTE inBuffer[], unsigned inBufferSize,
                           BYTE outBuffer[], unsigned outBufferSize,
                           unsigned & actualRead)
{
    // Start socket will return directly if already running
    bool ok = m_socketPort.startSocket();
    if (!ok) m_ctrl.setError(-100001, "Unable to connect socket to remote equipment");

    try {
        m_socketPort.clear();

        if (m_showDebugInfo) {
            std::cout << "send: " << std::hex;
            for (uint32_t k = 0; k < inBufferSize ; k++) {
                std::cout << " ([" << k << "] " << std::hex <<  (uint16_t)inBuffer[k] << ")";
            }
            std::cout << std::dec << std::endl;
        }

        ok = m_socketPort.sendData((const char *)inBuffer, (int) inBufferSize);
        if (!ok) m_ctrl.setError(m_socketPort.errorCode(), m_socketPort.errorStr());

        uint32_t rLen = outBufferSize;
        if (ok) ok = m_socketPort.pop_wait_front((char *)outBuffer, rLen, m_replyTimeout);
        if (ok) actualRead = rLen;
        else actualRead = 0;
        // May not be an error, just zero read.
        if (!ok) m_ctrl.setError(m_socketPort.errorCode(), m_socketPort.errorStr());

        if (m_showDebugInfo) {
            if (!ok)  std::cout << "ERROR:";
            std::cout << "recv: " << std::hex;
            for (uint32_t k = 0; k < actualRead ; k++) {
                std::cout << " ([" << k << "] " << std::hex <<  (unsigned short)outBuffer[k] << ")";
            }
            std::cout << std::dec << std::endl;
        }
    } catch (...) {
        ok = false;
        PRINT_EXCEPTION("comm_link::commsQuery(const BYTE inBuffer....");
    }
    if (!ok) m_ctrl.setError(-10006, "Unknown Error during Binary Query");

    return ok;
}


