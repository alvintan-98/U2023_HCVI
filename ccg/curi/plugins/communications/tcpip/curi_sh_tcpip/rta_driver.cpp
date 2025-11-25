#include "tcpip_driver.h"

#include <memory.h>
#include <sstream>


#ifdef DEBUG
    #include <iostream>
#endif

#define BUF_SIZE	256
#define BUF_US_SIZE     (BUF_SIZE / sizeof(unsigned short))



#define CONV_BUF_SIZE	32

union convertData {
    char c[CONV_BUF_SIZE];
    unsigned short uShort[(CONV_BUF_SIZE/sizeof(unsigned short))];
    unsigned long uLong[(CONV_BUF_SIZE/sizeof(unsigned long))];
    unsigned int uInt[(CONV_BUF_SIZE/sizeof(unsigned int))];
    float sFloat[(CONV_BUF_SIZE/sizeof(float))];
    double lFloat[(CONV_BUF_SIZE/sizeof(double))];
    int sInt[(CONV_BUF_SIZE/sizeof(int))];
    long sLong[(CONV_BUF_SIZE/sizeof(long))];
};



class rtaData {
private:
    union {
        BYTE c[BUF_SIZE];
        unsigned short us[(BUF_SIZE/sizeof(unsigned short))];
    } m_data;
    unsigned int m_readLoc;
    unsigned int m_len;
    unsigned int m_bufSize;
    long m_errorCode;
    std::string m_errorString;

public:
    rtaData() {
        m_bufSize = sizeof(m_data);
        memset(m_data.c, 0, sizeof(m_data));
        m_len = 0;
        m_readLoc = 4;
        m_errorCode = 0;
        m_errorString = "";
    }

    rtaData(unsigned int cmd, unsigned int ident) {
        m_bufSize = sizeof(m_data);
        memset(m_data.c, 0, sizeof(m_data));
        m_len = 4;
        m_data.us[0] = 2;
        m_readLoc = 4;
        m_data.c[2] = (unsigned char) cmd;
        m_data.c[3] = (unsigned char) ident;
        m_errorCode = 0;
        m_errorString = "";
    }

    BYTE *data(void) { return m_data.c;}
    unsigned int dataLen(void) { return m_len;}
    unsigned int availSize(void) { return m_bufSize;}
    unsigned int& setDataLen(void) { return m_len;}

    unsigned int command(void) { return(unsigned int) m_data.c[2];}

    bool add(unsigned char c) {
        if ((m_len < 1) || (m_len > (m_bufSize-sizeof(unsigned char)))) return false;
        m_data.c[m_len] = c;
        m_len++;
        m_data.us[0]++;
        return true;
    }

    bool add(double d) {
        if ((m_len < 1) || (m_len > (m_bufSize-sizeof(double)))) return false;
        convertData cv;
        cv.lFloat[0] = d;
        memcpy(&(m_data.c[m_len]), cv.c, sizeof(double));
        m_len += sizeof(double);
        m_data.us[0] += sizeof(double);
        return true;
    }

    bool add(int i) {
        if ((m_len < 1) || (m_len > (m_bufSize-sizeof(int)))) return false;
        convertData cv;
        cv.sInt[0] = i;
        memcpy(&(m_data.c[m_len]), cv.c, sizeof(int));
        m_len += sizeof(int);
        m_data.us[0] += sizeof(int);
        return true;
    }

    bool getNext(double& d) {
        bool ok = true;
        if ((m_readLoc + sizeof(double)) <= m_len) {
            convertData cv;
            memcpy(cv.c, &(m_data.c[m_readLoc]), sizeof(double));
            m_readLoc += sizeof(double);
            d = cv.lFloat[0];
        } else ok = false; // Set error codes later
        return ok;
    }

    bool getNext(int& i) {
        bool ok = true;
        if ((m_readLoc + sizeof(int)) <= m_len) {
            convertData cv;
            memcpy(cv.c, &(m_data.c[m_readLoc]), sizeof(int));
            m_readLoc += sizeof(int);
            i = cv.sInt[0];
        } else ok = false; // Set error codes later
        return ok;
    }

    bool getNext(unsigned char& c) {
        bool ok = true;
        if ((m_readLoc + sizeof(unsigned char)) <= m_len) {
            c = m_data.c[m_readLoc];
            m_readLoc += sizeof(unsigned char);
        } else ok = false; // Set error codes later
        return ok;
    }



    bool validateReply(rtaData& cmd) {
        return validateReply(cmd.command());
    }

    bool validateReply(unsigned int whichCmd);

    unsigned long errorCode(void)         { return m_errorCode;}
    const std::string& errorString(void)  { return m_errorString;}

};



bool RtaPower(comm_link& cl, unsigned long ID, bool state); // Power on or off
bool RtaState(comm_link& cl, unsigned long ID, bool state, unsigned long port, unsigned long nAxis = 1); // init or close
bool RtaWaitUntilReady(comm_link& cl, unsigned long ID, double timeout);
bool RtaHome(comm_link& cl, unsigned long ID, unsigned long mode, bool sync);
bool RtaPosition(comm_link& cl, unsigned long ID, bool isSet, double& angle, bool sync);
bool RtaTilt(comm_link& cl, unsigned long ID, bool isSet, unsigned long& mode, bool sync);
bool RtaRotate(comm_link& cl, unsigned long ID, double angle, double rps, int trigger, bool sync);
bool RtaRotateTilt(comm_link& cl, unsigned long ID, double rotation, double tilt);
bool RtaStatus(comm_link& cl, unsigned long ID, int& iStatus, std::string& strStatus);
bool RtaKeepAlive(comm_link& cl, bool enable, bool runState);


bool comm_link::doUserCommand(const std::string& cmd, std::string& io)
{
    bool ok = true;

    std::vector <std::string> l_split;
    bool state = false;
    unsigned long ident = 0;

    { // Just puts the istring stream into a scoped block.
        std::istringstream l_inCmd(cmd);
        std::string readStr;
        while (!l_inCmd.eof()) {
            std::string rs;
            l_inCmd >> rs;
            l_split.push_back(rs);
        }
    }

    if (l_split.size() < 1) {
        ok = false;
        setError(-100, "ERROR: Missing command");
    }

    // Make the assumption that RTA1/RTA2 etc always is the last word if in the list.

    if (_STRNICMP_("RTA", l_split[(l_split.size()-1)].c_str()) == 0) {
        std::string w = l_split[(l_split.size()-1)].substr(3);
        if (sscanf(w.c_str(), "%ld", &ident) == 1) ident--;
        else ident = 0;
        l_split.pop_back();
    }


    try {

        if (_STRNICMP_("Power", l_split[0].c_str()) == 0) {
            if (l_split.size() < 2) {
                ok = false;
                setError(-101, "ERROR: Missing Parameter: Power [on|off] <RTA1|RTA2>");
            } else {
                if (_STRNICMP_("on", l_split[1].c_str()) == 0) state = true;
                else state = false;
            }

            if (ok) ok = RtaPower(*this, ident, state);
        } else if (_STRNICMP_("Comms", l_split[0].c_str()) == 0) {
            unsigned long commPort = 0x01;
            if (l_split.size() < 3) {
                ok = false;
                setError(-101, "ERROR: Missing Parameter: Comms [1|2] [Open|Close] <RTA1|RTA2>");
            } else {
                if (sscanf(l_split[1].c_str(), "%ld", &commPort) != 1)  commPort = 0x01; // need more checks here...
                if (_STRNICMP_("open", l_split[2].c_str()) == 0) state = true;
                else state = false;

            }

            if (ok) ok = RtaState(*this, ident, state, commPort);
        } else if (_STRNICMP_("WaitUntilReady", l_split[0].c_str()) == 0) {
            double timeout = 0.0;
            if (l_split.size() < 2) {
                ok = false;
                setError(-101, "ERROR: Missing Parameter: WaitUntilReady [timeout] <RTA1|RTA2>");
            } else {
                if (sscanf(l_split[1].c_str(), "%lf", &timeout) != 1) {
                    ok = false;
                    setError(-101, "ERROR: Bad Parameter:Wait, [timeout] must be a double");
                }
            }

            if (ok) ok = RtaWaitUntilReady(*this, ident, timeout);
        } else if (_STRNICMP_("Home", l_split[0].c_str()) == 0) {
            unsigned long mode = 0;
            bool sync = true;
            if (l_split.size() < 2) {
                ok = false;
                setError(-101, "ERROR: Missing Parameter: home [BreakOn|BreakOff] <sync|async> <RTA1|RTA2>");
            } else {
                if (_STRNICMP_("BreakOn", l_split[1].c_str()) == 0) mode = 1;
                else if (_STRNICMP_("BreakOff", l_split[1].c_str()) == 0) mode = 0;
                else {
                    ok = false;
                    setError(-101, "ERROR: Bad Parameter: Break condition not understood use one of [BreakOn|BreakOff]");
                }
                if (l_split.size() > 2) if (_STRNICMP_("async", l_split[2].c_str()) == 0) sync = false;
            }

            if (ok) ok = RtaHome(*this, ident, mode, sync);
        } else if (_STRNICMP_("GetStatus", l_split[0].c_str()) == 0) {
            int val = 0;
            if (ok) ok = RtaStatus(*this, ident, val, io);
        }

        else if (_STRNICMP_("Position", l_split[0].c_str()) == 0) {
            bool setPos = false;
            bool sync = true;

            double angle = 0.0;
            if (l_split.size() < 2) {
                ok = false;
                setError(-101, "ERROR: Missing Parameter: Position [set|get] ([angle] <sync|async>) <RTA1|RTA2>");
            } else {
                if (_STRNICMP_("set", l_split[1].c_str()) == 0) {
                    setPos = true;
                    if (l_split.size() < 3) {
                        ok = false;
                        setError(-101, "ERROR: Missing Parameter: Position set [angle] <sync|async> <RTA1|RTA2>");
                    } else {
                        if (sscanf(l_split[2].c_str(), "%lf", &angle) != 1) {
                            ok = false;
                            setError(-101, "ERROR: Bad Parameter: Position set, [angle] must be a double");
                        }

                        if (l_split.size() > 3) if (_STRNICMP_("async", l_split[3].c_str()) == 0) sync = false;

                    }
                } else setPos = false;
            }

            if (ok) ok = RtaPosition(*this, ident, setPos, angle, sync);
            if (ok && !setPos) {
                char buf[256];
                sprintf(buf, "%lf", angle);
                io = buf;
            }
        } else if (_STRNICMP_("Tilt", l_split[0].c_str()) == 0) {
            bool setTilt = false;
            bool sync = true;

            unsigned long mode = 0;
            if (l_split.size() < 2) {
                ok = false;
                setError(-101, "ERROR: Missing Parameter: Tilt [set|get] ([0|90]) <RTA1|RTA2>");
            } else {
                if (_STRNICMP_("set", l_split[1].c_str()) == 0) {
                    setTilt = true;
                    if (l_split.size() < 3) {
                        ok = false;
                        setError(-101, "ERROR: Missing Parameter: Tilt set [0|90] <sync|async> <RTA1|RTA2>");
                    } else {
                        if (sscanf(l_split[2].c_str(), "%ld", &mode) != 1) {
                            ok = false;
                            setError(-101, "ERROR: Bad Parameter: Tilt set, [mode] must be a number");
                        } else mode /= 90;
                        if (l_split.size() > 3) if (_STRNICMP_("async", l_split[3].c_str()) == 0) sync = false;
                    }
                } else setTilt = false;
            }

            if (ok) ok = RtaTilt(*this, ident, setTilt, mode, sync);

            if (ok && !setTilt) {
                switch (mode) {
                case 0:
                    io = "0";
                    break;
                case 1:
                    io = "90";
                    break;
                default:
                    io = "Unknown Tilt Mode";
                }
            }
        } else if (_STRNICMP_("RotateTilt", l_split[0].c_str()) == 0) {
            double rotation = 0.0;
            double tilt = 0.0;

            if (l_split.size() < 3) {
                ok = false;
                setError(-101, "ERROR: Missing Parameter: Goto [angle] [tilt] <RTA1|RTA2>");
            } else {
                if ((sscanf(l_split[1].c_str(), "%lf", &rotation) != 1) ||
                    (sscanf(l_split[2].c_str(), "%lf", &tilt) != 1)) {
                    ok = false;
                    setError(-101, "ERROR: Bad Parameter: RotateTilt [rotate] [tilt]");
                }
            }

            if (ok) ok = RtaRotateTilt(*this, ident, rotation, tilt);
        } else if (_STRNICMP_("Rotate", l_split[0].c_str()) == 0) {
            bool sync = true;
            double angle = 0.0;
            double rps = 0.0;
            int trigger = 0;

            if (l_split.size() < 4) {
                ok = false;
                setError(-101, "ERROR: Missing Parameter: Rotate [start angle] [RPS] [Trigger] <sync|async> <RTA1|RTA2>");
            } else {
                if ((sscanf(l_split[1].c_str(), "%lf", &angle) != 1) ||
                    (sscanf(l_split[2].c_str(), "%lf", &rps) != 1) ||
                    (sscanf(l_split[3].c_str(), "%d", &trigger) != 1)) {
                    ok = false;
                    setError(-101, "ERROR: Bad Parameter: Rotate [start angle] [RPS] [Trigger]");
                }
                if (l_split.size() > 4) if (_STRNICMP_("async", l_split[4].c_str()) == 0) sync = false;
            }

            if (ok) ok = RtaRotate(*this, ident, angle, rps, trigger, sync);
        } else if (_STRNICMP_("KeepAlive", l_split[0].c_str()) == 0) {
            bool enable = false;
            bool runState = true;
            if (l_split.size() < 2) {
                ok = false;
                setError(-101, "ERROR: Missing Parameter: KeepAlive [on|off] <pause|resume>");
            } else {
                if (_STRNICMP_("on", l_split[1].c_str()) == 0) enable = true;
                if (l_split.size() > 2) {
                    if (_STRNICMP_("pause", l_split[2].c_str()) == 0) runState = false;
                }
            }
            if (ok) ok = RtaKeepAlive(*this, enable, runState);
        }

    } catch (...) {
        PRINT_EXCEPTION("comm_link::doUserCommand");
    }

    return ok;
}


bool rtaData::validateReply(unsigned int whichCmd)
{
    bool ok = true;

    m_errorCode = 0;
    m_errorString = "";


    std::ostringstream l_os;

    if (m_len < 4) {
        ok = false;
        m_errorCode = -1001;
        l_os << "Handler returned short/incomplete buffer (" << m_len << ")";
    } else if (m_len != (unsigned int)(m_data.us[0] + 2)) {
        ok = false;
        m_errorCode = -1002;
        l_os << "Handler buffer sizes do not match(" << m_len << ", " << m_data.us[0] <<")";
    } else if (m_data.c[2] != (unsigned char) whichCmd) {
        ok = false; // Got an answer to some other command
        m_errorCode = -1003;
        l_os << "Handler returned an unexpected command/result (Expected: 0x";
        l_os << std::hex;
        l_os << whichCmd;
        l_os << "Received: 0x";
        l_os << command();
        l_os << std::dec << ")";
    } else if (m_data.c[3] != 0) { // Did not get ACK
        ok = false; // Got an answer to some other command
        m_errorCode = -1004;
        l_os << "Handler did not ACK command 0x" << std::hex << whichCmd << std::dec;
        if (m_len >= 8) {
            // grab the int error code.
            convertData cv;
            memcpy(cv.c, &(m_data.c[4]), sizeof(int));
            l_os << ": Error Code (0x";
            l_os << std::hex << cv.sInt[0] << std::dec;
            l_os << ")";
        } else l_os << " - Unknown Error";
    }

    if (!ok) m_errorString = l_os.str();

    return ok;
}


bool RtaPower(comm_link& cl, unsigned long ID, bool state)
{
    bool ok = false;

    rtaData cmd((state ? 0x03 : 0x04), ID);
    rtaData reply;

    ok = cl.commsQuery(cmd.data(), cmd.dataLen(), reply.data(), reply.availSize(), reply.setDataLen());
    if (ok) ok = reply.validateReply(cmd);
    if (!ok) cl.setError(reply.errorCode(), reply.errorString());

    return ok;
}

bool RtaState(comm_link& cl, unsigned long ID, bool state, unsigned long port, unsigned long nAxis)
{
    bool ok = false;

    rtaData cmd((state ? 0x01 : 0x02), ID);
    rtaData reply;

    cmd.add((unsigned char) port);
    cmd.add((unsigned char) nAxis);


    ok = cl.commsQuery(cmd.data(), cmd.dataLen(), reply.data(), reply.availSize(), reply.setDataLen());
    if (ok) ok = reply.validateReply(cmd);
    if (!ok) cl.setError(reply.errorCode(), reply.errorString());

    // We stop the listener on close, this prevents
    // race conditions, any other command after this close
    // will re-open the port.
    if (!state) cl.stopListener();

    return ok;
}

bool RtaPosition(comm_link& cl, unsigned long ID, bool isSet, double& angle, bool sync)
{
    bool ok = false;

    rtaData cmd((isSet ? 0x07 : 0x08), ID);
    rtaData reply;

    if (isSet) {
        cmd.add(angle);
        cmd.add((unsigned char) (sync ? 0x00 : 0x01));
    }


    ok = cl.commsQuery(cmd.data(), cmd.dataLen(), reply.data(), reply.availSize(), reply.setDataLen());
    if (ok) ok = reply.validateReply(cmd);
    if (!ok) cl.setError(reply.errorCode(), reply.errorString());

    if (ok && !isSet) { // Read the value back.
        ok = cmd.getNext(angle);
    }

    return ok;
}

bool RtaTilt(comm_link& cl, unsigned long ID, bool isSet, unsigned long& mode, bool sync)
{
    bool ok = false;

    rtaData cmd((isSet ? 0x05 : 0x06), ID);
    rtaData reply;

    if (isSet) {
        cmd.add((unsigned char) mode);
        cmd.add((unsigned char) (sync ? 0x00 : 0x01));
    }


    ok = cl.commsQuery(cmd.data(), cmd.dataLen(), reply.data(), reply.availSize(), reply.setDataLen());
    if (ok) ok = reply.validateReply(cmd);
    if (!ok) cl.setError(reply.errorCode(), reply.errorString());

    if (ok && !isSet) { // Read the value back.
        unsigned char m;
        ok = cmd.getNext(m);
        if (ok) mode = m;
    }

    return ok;
}


bool RtaWaitUntilReady(comm_link& cl, unsigned long ID, double timeout)
{
    bool ok = false;

    rtaData cmd(0x0C, ID);
    rtaData reply;

    cmd.add(timeout);
    try {

        ok = cl.commsQuery(cmd.data(), cmd.dataLen(), reply.data(), reply.availSize(), reply.setDataLen());
        if (ok) ok = reply.validateReply(cmd);
        if (!ok) cl.setError(reply.errorCode(), reply.errorString());

    } catch (...) {
        PRINT_EXCEPTION("RtaWaitUntilReady");
    }

    return ok;
}

bool RtaHome(comm_link& cl, unsigned long ID, unsigned long mode, bool sync)
{
    bool ok = false;

    rtaData cmd(0x0B, ID);
    rtaData reply;

    cmd.add((unsigned char) mode);
    cmd.add((unsigned char) (sync ? 0x00 : 0x01));

    ok = cl.commsQuery(cmd.data(), cmd.dataLen(), reply.data(), reply.availSize(), reply.setDataLen());
    if (ok) ok = reply.validateReply(cmd);
    if (!ok) cl.setError(reply.errorCode(), reply.errorString());

    return ok;
}

bool RtaRotate(comm_link& cl, unsigned long ID, double angle, double rps, int trigger, bool sync)
{
    bool ok = false;

    rtaData cmd(0x09, ID);
    rtaData reply;

    cmd.add(angle);
    cmd.add(rps);
    cmd.add(trigger);
    cmd.add((unsigned char) (sync ? 0x00 : 0x01));

    ok = cl.commsQuery(cmd.data(), cmd.dataLen(), reply.data(), reply.availSize(), reply.setDataLen());
    if (ok) ok = reply.validateReply(cmd);
    if (!ok) cl.setError(reply.errorCode(), reply.errorString());

    return ok;
}


bool RtaStatus(comm_link& cl, unsigned long ID, int& iStatus, std::string& strStatus)
{
    bool ok = false;

    rtaData cmd(0x0A, ID);
    rtaData reply;

    ok = cl.commsQuery(cmd.data(), cmd.dataLen(), reply.data(), reply.availSize(), reply.setDataLen());
    if (ok) ok = reply.validateReply(cmd);


    if (!ok) cl.setError(reply.errorCode(), reply.errorString());
    else {
        std::string str;
        ok = reply.getNext(iStatus);
        if (ok) {
            switch (iStatus) {
            case 0:
                str = "Ready";
                break;
            case 1:
                str = "In Movement";
                break;
            case 2:
                str = "Error";
                break;
            case 3:
                str = "Park";
                break;
            case 4:
                str = "No first homing, It is not possible to move the Rate Table";
                break;
            case 5:
                str = "Error Driver";
                break;
            case 50:
                str = "Error Parameter";
                break;
            case 100:
                str = "Error Communications";
                break;
            default:
                str = "Unknown Status Code";
            }

            char buf[256];
            sprintf(buf, "%d ", iStatus);
            strStatus = std::string(buf) + str;
        } else strStatus = "Unknown Status";
    }

    return ok;
}


bool RtaRotateTilt(comm_link& cl, unsigned long ID, double rotation, double tilt)
{
    bool ok = false;

    rtaData cmd(0x0E, ID);
    rtaData reply;

    cmd.add(rotation);
    cmd.add(tilt);

    ok = cl.commsQuery(cmd.data(), cmd.dataLen(), reply.data(), reply.availSize(), reply.setDataLen());
    if (ok) ok = reply.validateReply(cmd);
    if (!ok) cl.setError(reply.errorCode(), reply.errorString());

    return ok;
}


bool RtaKeepAlive(comm_link& cl, bool enable, bool runState)
{
    bool ok = true;

#ifdef DEBUG
    std::cout << "RtaKeepAlive:(enable,runState) (" << enable << ", " << runState << ")" << std::endl;
#endif

    if (!enable) ok = cl.stopListener();
    else ok = cl.ListenerPing("QUERY", 100, runState);

    return ok;
}


