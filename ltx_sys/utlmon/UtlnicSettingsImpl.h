#include "uxi/UxiIf.h"
#include "uxi/UxiInternal.h"
#include "StatePublisherImpl.h"


//-----------------------------------------------------------------------------
//
// This class implements the UtlnicSettings servant.
//
//-----------------------------------------------------------------------------

class UtlnicSettingsImpl : public LTXC::UxiUtils::UtlnicSettingsServant
{
public:
    UtlnicSettingsImpl(StatePublisherImpl* statePublisherImpl) : pStatePublisherImpl(statePublisherImpl) {}

	virtual void set_user_name(const std::string &userName);
	virtual void set_start_time(const std::string &startTime);
	virtual void set_display(const std::string &displayStr);
	virtual void set_program_running(bool pgm_running);
	virtual void set_envif_pid(int32_t envifPid);

    virtual void notifyGemRunning();
    virtual void notifyGemStateChange(bool linkState, bool controlState, bool spoolState, const std::string &textMessage);
    virtual void notifyGemTerminalMessage(const std::string &pcMessage);

    //Special functions for testing EVXA notification calls in UIPC
    virtual void testerMessage(LTXC::Uxi::TesterMessageType messageType, const std::string &textMessage);
    virtual void datalogChange(LTXC::Uxi::DatalogState state, const std::string &datalogType, const std::string &identifier, const std::string &interim);
    virtual void alarmChange(LTXC::Uxi::AlarmState alarmState, LTXC::Uxi::AlarmType alarmType, int32_t timeOccurred, const std::string &description);
    virtual void generateNotification_waferChange(int32_t waferState, const std::string &waferId);

private:
	std::string overflowText(const char *functionName, int len, int bufLen);

    StatePublisherImpl* pStatePublisherImpl;
};

