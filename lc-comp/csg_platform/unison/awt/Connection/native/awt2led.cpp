#include <cmos_curi_platform.h>
#include <iostream>

#include "awt2led.h"

#include <include/status.h>



#ifndef TC_AWT_NOT_AT_BREAK

    #define TC_AWT_NOT_AT_BREAK        (TC_STS + 0x012a)
    #define TC_AWT_NOT_AT_BREAK_M      "Cannot execute awt command, not at a cadence breakpoint (ltx/awt)"

    #define TC_AWT_WRONGSIZE           (TC_STS + 0x012b)
    #define TC_AWT_WRONGSIZE_M         "AWT array size different from tc  (ltx/awt)"

    #define TC_AWT_INVALID_CMD         (TC_STS + 0x012c)
    #define TC_AWT_INVALID_CMD_M       "AWT command is invalid  (ltx/awt)"

    #define TC_AWT_INVALID_WRITE       (TC_STS + 0x012d)
    #define TC_AWT_INVALID_WRITE_M     "AWT cannot modify read only array (ltx/awt)"

    #define TC_AWT_NAME_NOT_FOUND      (TC_STS + 0x012e)
    #define TC_AWT_NAME_NOT_FOUND_M    "AWT cannot find array name in procedure (ltx/awt)"

#endif


void setStatusString(CipcComms& comms, std::string& str);

//==========================================================
//==========================================================
//==========================================================

void CawtConnection::commonInit(void)
{
    m_socket = NULL;
    m_testerName = "";
    m_host = "";
    m_port = -1;
    m_statusStr = "";
    m_haveAutoUpdates = false;
    m_ledNotices.setAwt(this);
}

CawtConnection::CawtConnection() : CipcServer(64, true), m_ledCommsAllowed(true)
{
    commonInit();
}

CawtConnection::CawtConnection(const std::string& testerName) : CipcServer(64), m_ledCommsAllowed(true)
{
    commonInit();
    m_testerName = testerName;
}

CawtConnection::CawtConnection(const std::string& host, int port) : CipcServer(64), m_ledCommsAllowed(true)
{
    commonInit();
    m_host = host;
    m_port = port;
}

CawtConnection::~CawtConnection()
{
}

bool CawtConnection::connect(void)
{
    // Test server connection first.
    if (!CipcServer::isConnected(100)) return false;

    STS sts;
    bool ok = false;
    if (NULL != m_socket) {
        disconnect();
    }

    if (m_testerName.length() > 0) {
        m_socket = new SOCK_IPC((TEXT *)m_testerName.c_str(), eCadence_h1, sts);
        ok = sts.ok();
    }
    else if ((m_port > 0) && (m_host.length() > 0)) {
        m_socket = new SOCK_IPC((TEXT *)m_host.c_str(), m_port, FALSE, sts);
        ok = sts.ok();
    }
    else ok = false;

    if (ok) ok = putMyServer();

    return ok;
}

bool CawtConnection::connect(const std::string& testerName)
{
    m_testerName = testerName;
    m_host = "";
    m_port = -1;
    return connect();
}

bool CawtConnection::connect(const std::string& host, int port)
{
    m_testerName = "";
    m_host = host;
    m_port = port;
    return connect();
}


bool CawtConnection::isConnected(void)
{
    // Test server connection first.
    if (!CipcServer::isConnected(100)) return false;
    return(NULL != m_socket);
}


bool CawtConnection::disconnect(void)
{

    if (!m_ledCommsAllowed.lockStatus()) m_ledCommsAllowed.access(100);
    if (NULL != m_socket) {
        CipcComms l_comms(m_socket);
        l_comms.sendCommand(AWT_UI_STOP);

        delete m_socket;
        m_socket = NULL;
    }
    return true;
}

void setStatusString(CipcComms& comms, std::string& str)
{
    if (TC_AWT_NOT_AT_BREAK == comms.header().status)  str = "Cadence program is not at a breakpoint";
    else if (TC_AWT_WRONGSIZE == comms.header().status)     str = "AWT array size different from Cadence size";
    else if (TC_AWT_INVALID_CMD == comms.header().status)   str = "AWT command was invalid";
    else if (TC_AWT_INVALID_WRITE == comms.header().status) str = "AWT trying to write read only array";
    else if (TC_AWT_NAME_NOT_FOUND == comms.header().status) str = "AWT trying to read an array that does not exist";
    else {
        char buffer[4096];
        sprintf(buffer, "Error returned from AWT <-> LED: 0x%08x", (unsigned int)comms.header().status);
        str = buffer;
    }
}

bool CawtConnection::getArrayNames(std::vector<std::string>& arrNames, const std::string& pathSeed)
{
    if (!m_ledCommsAllowed.waitForAccess(100)) return false;

    bool seedCheck = (pathSeed.length() > 0);
    std::map<std::string, CtesterArray>::iterator iter;
    for (iter = m_testerArrays.begin(); iter != m_testerArrays.end(); iter++) {
        if (iter->second.active()) {
            if (seedCheck) {
                if (_STRNICMP_(pathSeed.c_str(), iter->first.c_str()) == 0) {
                    arrNames.push_back(iter->first.substr(pathSeed.length()));
                }
            }
            else arrNames.push_back(iter->first);
        }
    }
    return true;
}

bool CawtConnection::onDisableBreakPoint(void)
{
    if (!m_ledCommsAllowed.lockStatus()) m_ledCommsAllowed.access(100);

    std::map<std::string, CtesterArray>::iterator iter;
    for (iter=m_testerArrays.begin(); iter != m_testerArrays.end(); iter++) {
        iter->second.deactivate();
    }

    return true;
}


bool CawtConnection::onEnableBreakPoint(void)
{
    m_statusStr = "";
    CipcComms l_comms(m_socket);

    std::vector<std::string> la_names;
    std::vector<unsigned long> la_nElems;
    std::vector<unsigned long> la_flags;

    bool ok = l_comms.sendCommand(AWT_GET_ARRAY_NAMES, true, AWT_R_GET_ARRAY_NAMES);

    if (!ok) setStatusString(l_comms, m_statusStr);
    else {
        unsigned long numArrays = 0, l_nElems = 0, l_flags = 0;
        ok = l_comms.readUnsignedLong(numArrays);
        if (ok) {
            for (unsigned long idx = 0; idx < numArrays; idx++) {
                std::string data;
                if (ok) ok = l_comms.readUnsignedLong(l_nElems);
                if (ok) ok = l_comms.readUnsignedLong(l_flags);
                if (ok) ok = l_comms.readStr(data);
                if (ok) {
		    la_names.push_back(data);
		    la_nElems.push_back(l_nElems);
		    la_flags.push_back(l_flags);
                }
            }
        }
        if (ok) ok = l_comms.readHandshake(ok);
    }

    if (m_ledCommsAllowed.lockStatus()) m_ledCommsAllowed.release();

    if (!ok) return false;

    if (la_names.size() == 0) return true; // No arrays, so just go back.

    std::map<std::string, CtesterArray>::iterator iter;

    for (size_t idx=0; idx < la_names.size(); idx++) {
        if (m_testerArrays.end() == (iter = m_testerArrays.find(la_names[idx])) ) {
            m_testerArrays[la_names[idx]] = CtesterArray(la_names[idx], la_nElems[idx], la_flags[idx]);
            iter = m_testerArrays.find(la_names[idx]);
        }
        else iter->second.update(la_nElems[idx], la_flags[idx]);

        if (iter->second.active() && iter->second.notifyOnChange()) {
            CtesterArray la;
            if (get(iter->first, la)) {
                m_haveAutoUpdates |= iter->second.testForUpdate(la);
            }
        }
    }

    return ok;
}

const std::string& CawtConnection::getDefaultArrayName(void)
{
    if (m_testerArrays.size() > 0) {
        try {
            const std::string& dName = m_testerArrays.begin()->first;
            return dName;
        }
        catch (...) {
        }
    }

    return m_emptyArray.name();
}


CawtConnection::CtesterArray& CawtConnection::get(const std::string& arrayName)
{
    std::map<std::string, CtesterArray>::iterator iter = m_testerArrays.find(arrayName);
    if (m_testerArrays.end() == iter) {
        return m_emptyArray;
    }

    if (!iter->second.changed()) return iter->second;

    CtesterArray& l_array = iter->second;

    // Array is marked changed, so reload from tester.

    if (!get(arrayName, l_array)) return m_emptyArray;

    return l_array;
}

bool CawtConnection::get(const std::string& arrayName, CawtConnection::CtesterArray& target)
{
    m_statusStr = "";

    if (target.m_haveData && target.notifyOnChange()) {
        target.m_changed = false;

        return true; // Updated by the polling loop.
    }

    if (!m_ledCommsAllowed.waitForAccess(10)) return false;
    CipcComms l_comms(m_socket);

    bool ok = l_comms.sendCommand(AWT_GET_ARRAY_VALUE, arrayName, true, AWT_R_GET_ARRAY_VALUE);

    if (!ok) setStatusString(l_comms, m_statusStr);
    else {
        unsigned long aSize = 0;
        unsigned long aType = 0;
        if (ok) ok = l_comms.readUnsignedLong(aSize);
        if (ok) ok = l_comms.readUnsignedLong(aType);

        unsigned char *rdArr = target.setSize(aSize, aType, true);

        if (ok && (NULL != rdArr)) {
            ok = l_comms.readDataBlock(rdArr, target.m_sizeofSize, true);
            if (ok) {
                target.m_changed = false;
                target.m_haveData = true;
            }
        }
    }

    return ok;
}


bool CawtConnection::getUpdatedArrayNames(std::vector<std::string>& arrNames, const std::string& pathSeed)
{
    try {
        arrNames.clear();
    }
    catch (...) {
    }


    std::map<std::string, CtesterArray>::iterator iter;

    for (iter = m_testerArrays.begin(); iter != m_testerArrays.end(); iter++) {
        if (iter->second.notifyOnChange() && iter->second.changed()) arrNames.push_back(iter->first);
    }

    m_haveAutoUpdates = false;

    return(arrNames.size() > 0);
}


bool CawtConnection::put(const std::string& arrayName)
{
    std::map<std::string, CtesterArray>::iterator iter = m_testerArrays.find(arrayName);
    if (m_testerArrays.end() == iter) {
        return false;
    }

    if (!iter->second.changed()) return false;

    CtesterArray& l_array = iter->second;

    // Array is marked changed, so write to tester.

    if (!m_ledCommsAllowed.waitForAccess(10)) return false;

    m_statusStr = "";
    CipcComms l_comms(m_socket);

    bool ok = l_comms.sendCommand(AWT_SET_ARRAY_VALUE, arrayName, false);

    if (!ok) setStatusString(l_comms, m_statusStr);
    else {
        if (ok) ok = l_comms.writeUnsignedLong(l_array.m_sizeofSize);
        if (ok) ok = l_comms.writeDataBlock(l_array.m_arrayData.puChar, l_array.m_sizeofSize);
        if (ok) ok = l_comms.writeHandshake(true, AWT_R_SET_ARRAY_VALUE);
        if (ok) l_array.m_changed = false;
    }

    return ok;
}

bool CawtConnection::putMyServer(void)
{
    if (!CipcServer::isConnected(100)) return false;

    CipcComms l_comms(m_socket);
    bool ok = l_comms.sendCommand(AWT_UI_START, ipAddr(), false);
    if (ok) ok = l_comms.writeUnsignedLong(port(), true);
    if (ok) ok = l_comms.writeHandshake(true, AWT_R_UI_START);
    // unsigned long hs = 0;
    // if (ok) ok = l_comms.readUnsignedLong(hs, true);
    if (ok) onEnableBreakPoint();
    return ok;
}

bool CawtConnection::processServiceCommand(SOCK_IPC *theSocket, bool publishedService, LTXService whichService)
{
    CipcComms l_comms(theSocket);

    if (!l_comms.processHeader()) return false;

    bool ok = true;

    unsigned long l_cmd = l_comms.header().cmd;
    switch (l_cmd) { // Just buffering the command for now.
    case AWT_BREAKPOINT:
        if (ok) ok = l_comms.readHandshake(true);
        if (ok) ok = l_comms.writeInt(AWT_R_BREAKPOINT, true);
        break;
    case AWT_RESUME:
        if (ok) ok = l_comms.readHandshake(true);
        if (ok) ok = l_comms.writeInt(AWT_R_RESUME, true);
        break;
    case AWT_LED_SHUTDOWN:
        if (ok) ok = l_comms.readHandshake(true);
        break;
    default:
        ok = false;
    }

    if (ok) m_ledNotices.notify(l_cmd);
    return ok;
}

bool CawtConnection::CledServicer::processLedServiceStack(void)
{
    unsigned long l_notice = 0;
    bool didPop = m_ledNotices.pop(l_notice, 100); // wait max 100ms

    if (!didPop) return true;

    if (AWT_BREAKPOINT == l_notice) {
        unsigned long l_nextNotice = AWT_BREAKPOINT;
        if (m_ledNotices.peek(l_nextNotice, 10)) { // check if new notice came in within 10ms
            if (AWT_RESUME == l_nextNotice) {
		m_ledNotices.pop(l_nextNotice); // ignoring BREAKPOINT/RESUME pair
                return true;
            }
        }
    }

    if (NULL == m_awtConnection) return false;

    try {
	m_awtConnection->processNextiLedEvent(l_notice);
    } catch (...) {}

    return true;
}

bool CawtConnection::processNextiLedEvent(unsigned long event)
{

    bool ok = true;

    switch (event) {
    case AWT_BREAKPOINT:
        onEnableBreakPoint();
        ok = onServerEvent(RW_ENABLE);
        if (m_haveAutoUpdates) {
            ok = onServerEvent(UPDATED_ARRAYS);
            m_haveAutoUpdates = false;
        }
        break;
    case AWT_RESUME:
        onDisableBreakPoint();
        ok = onServerEvent(RW_DISABLE);
        break;
    case AWT_LED_SHUTDOWN:
        disconnect();
        ok = onServerEvent(LED_DISCONNECT);
        break;
    }

    return ok;
}
