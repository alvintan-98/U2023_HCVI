// #if (defined(WIN32) || defined(_WINDOWS))
// #else
// #endif

#define COMMS_NO_ERROR		0
#define COMMS_INIT_FAILED	-1

CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl); 
CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr);

// Forward declare.
class TWAC;

class comm_link : public curi::plugins::comms {
private:
    curi::plugins::comms_controller& m_ctrl;
    std::string m_termString;
    TWAC *m_twac;


public:
    comm_link(curi::plugins::comms_controller& ctrl);
    virtual ~comm_link();

    inline curi::plugins::comms_controller& ctrl(void) { return m_ctrl;}

    // Overloaded curi::plugins::comms class functions.
    bool initComms(void);
    bool clearComms(bool fullClear = true);

    bool verifyComms(void);

    bool settingUpdated(const std::string& token);

    bool commsRead(std::string& reply);
    bool commsWrite(const std::string& command);
    bool commsQuery(const std::string& command, std::string& reply);

    bool directCommand(const std::string& command, std::string& reply);
    bool directCommand(const std::string& command, long& reply);
    bool directCommand(const std::string& command, unsigned char& reply);
private:
    bool testBoolSetting(const std::string& setting, bool defSetting);
    std::string& termination(const std::string& term);
    void convertTermination(void);
};

