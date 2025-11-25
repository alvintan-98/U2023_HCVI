#ifndef _CMOS_CURI_TCPIP_DRIVER_H_INCLUDED_

#include <cmos_curi_platform.h>
#include <cmos_curi_communications.h>
#include <cmos_PrecisionTimer.h>
#include "tcpip_socket.h"


class comm_link : public curi::plugins::comms {
private:
	curi::plugins::comms_controller& m_ctrl;
	bool m_showDebugInfo;
        uint32_t m_replyTimeout; //leyk added the default timeout for tcp/ip replies 


	curi::plugins::socketPort m_socketPort;

public:
	comm_link(curi::plugins::comms_controller& ctrl);

	// Overloaded curi::plugins::comms class functions.
	bool initComms(void);
	bool clearComms(bool fullClear);

	bool settingUpdated(const std::string& token);

	bool commsRead(std::string& reply);
	bool commsWrite(const std::string& command);
	bool commsQuery(const std::string& command, std::string& reply);

	bool directCommand(const std::string& command, CURI_LONG& reply);
	bool directCommand(const std::string& command, std::string& reply);
	bool doUserCommand(const std::string& cmd, std::string& io);

	// Used for raw data transfer.
	bool commsQuery(const BYTE inBuffer[], unsigned inBufferSize,
                        BYTE outBuffer[], unsigned outBufferSize,
                        unsigned & actualRead);


	bool setError(CURI_LONG ec, const std::string& es) { return m_ctrl.setError(ec, es); }
	bool stopListener(void) { return m_socketPort.stopListener(); }
	bool ListenerPing(const std::string& pingStr, int32_t ms, bool runState) {return m_socketPort.ListenerPing(pingStr, ms, runState);}
};

#define _CMOS_CURI_TCPIP_DRIVER_H_INCLUDED_
#endif // _CMOS_CURI_TCPIP_DRIVER_H_INCLUDED_

