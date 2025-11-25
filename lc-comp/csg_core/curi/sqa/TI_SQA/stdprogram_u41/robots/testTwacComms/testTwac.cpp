#include <cmos_curi_platform.h>
#include <cmos_curi_communications.h>
#include <cmos_PrecisionTimer.h>
#include <iostream>
#include <twac_comms.h>

curi::plugins::comms::comms() {}
curi::plugins::comms::~comms() {}

bool curi::plugins::comms::initComms(void) { return true; }
bool curi::plugins::comms::clearComms(bool fullClear) { return true; }


bool curi::plugins::comms::settingUpdated(const std::string& token) { return true; }
bool curi::plugins::comms::commsStatus(const std::string& token, std::string& reply) { return true; }

bool curi::plugins::comms::commsRead(std::string& reply) { return true; }
int  curi::plugins::comms::commsRead(BYTE buffer[], unsigned bufferLength) { return 0; }
bool curi::plugins::comms::commsWrite(const std::string& command) { return true; }
int  curi::plugins::comms::commsWrite(const BYTE buffer[], unsigned bufferLength) { return 0; }

                        // Internally this will call write then read if not overloaded.
bool curi::plugins::comms::commsQuery(const std::string& command, std::string& reply) { return true; }
bool curi::plugins::comms::commsQuery(const BYTE inBuffer[], unsigned inBufferSize,
                                        BYTE outBuffer[], unsigned outBufferSize,
                                        unsigned & actualRead) { return true; }


bool curi::plugins::comms::directCommand(const std::string& command, long& reply) { return true; }
bool curi::plugins::comms::directCommand(const std::string& command, unsigned char& reply) { return true; }
bool curi::plugins::comms::directCommand(const std::string& command, std::string& reply) { return true; }



class commsEmu : public curi::plugins::comms_controller {
public:
    std::string m_errorStr;

    commsEmu() {}
    virtual ~commsEmu() {}

    bool setS(const std::string& token, const std::string& value) {
        return true;
    }
    bool getS(const std::string& token, std::string& value) {
        return true;
    }

    /// These functions lookup the settings list and add the setting if it does not exist.
    long getValue(const std::string& token, long value) {
        return true;
    }
    /// This function will change the contents of value of string is found.
    std::string& getValue(const std::string& token, std::string& value) {
        return value;
    }
    bool getSettingsList(std::vector<std::string>& settingList) {
        return true;
    }
    bool setError(long ec, const std::string& es) {
        return true;
    }
    long errorCode(void) {
        return true;
    }
    const std::string& errorString(void) {
        return m_errorStr;
    }
};

int main (int argc, char *argv[], char *envp[])
{

    comm_link theComms(commsEmu);
    
    return(0);
}

