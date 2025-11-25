#include <cmos_curi_platform.h>
#include <cmos_curi_communications.h>
#include <curi_utils_thread.h>
#include <curi_utils_stack.h>
#include "curi_utils_serial.h"

CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl); 
CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr);


class comm_link : public curi::plugins::comms {
private:
	curi::plugins::comms_controller& m_ctrl;
	curi::utilities::CSerialPort m_serialPort;
	int32_t m_errorCode;
	std::string m_errorStr;

public:
	comm_link(curi::plugins::comms_controller& ctrl);
    virtual ~comm_link() {
		m_serialPort.stopPort();
    }

	bool testBoolSetting(const std::string& setting, bool defSetting);
	
	// Overloaded curi::plugins::comms class functions.
	bool initComms(void);
	bool clearComms(bool fullClear);
	bool settingUpdated(const std::string& token);

	bool directCommand(const std::string& command, CURI_LONG& reply);
	bool directCommand(const std::string& command, unsigned char& reply);
	bool directCommand(const std::string& command, std::string& reply);
	bool commsRead(std::string& reply);
	bool commsWrite(const std::string& command);
	bool commsQuery(const std::string& command, std::string& reply);

	bool setEquipCallback(const std::string& what, void* funcPtr);
};

comm_link::comm_link(curi::plugins::comms_controller& ctrl) : m_ctrl(ctrl), m_serialPort(m_errorCode, m_errorStr) 
{
	m_serialPort.timeout(10);
}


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

	return true;
}

bool comm_link::initComms(void)
{
	bool ok = m_serialPort.stopPort();

	std::string value("");

	m_ctrl.getS("Termination", value);
	m_serialPort.termination(value);

	if (m_ctrl.getS("Read Before Write", value)) {
		bool blockFirst = true;
		std::string tmpStr("");
		if (m_ctrl.getS("Block First Write", tmpStr)) {
			blockFirst = testBoolSetting("Block First Write", true);
		}
		m_serialPort.readBeforeWrite(value, blockFirst);
	}

	m_serialPort.findSerialDevice();
	value = "";
	if (m_ctrl.getS("Port", value)) m_serialPort.port(value);
	else if (m_ctrl.getS("PORT", value)) m_serialPort.port(value);

	value = "9600";
	if (ok) ok = m_serialPort.baud(m_ctrl.getValue("BAUD", value));
	value = "NONE";
	if (ok) ok = m_serialPort.parity(m_ctrl.getValue("Parity", value));
	value = "ONE";
	if (ok) ok = m_serialPort.stopBit(m_ctrl.getValue("StopBit", value));
	value = "8";
	if (ok) ok = m_serialPort.dataSize(m_ctrl.getValue("DataSize", value));

	if (ok) {
		int32_t l_wait_ms;
		bool setWait = true;
		if (m_ctrl.getS("Timeout", value)) {
			if (1 == sscanf(value.c_str(), "%d", &l_wait_ms)) {
				m_serialPort.timeout(l_wait_ms);
				setWait = false;
			}
		}
		if (setWait) {
			char buffer[256];
			sprintf(buffer, "%d", m_serialPort.timeout());
			m_ctrl.setS("Timeout", buffer);
		}
	}
	if (ok) {
		value = "";
		if (m_ctrl.getS("STX ETX", value)) {
			m_serialPort.stxEtx(testBoolSetting("STX ETX", false));
		}
	}
	if (ok) {
		value = "";
		if (m_ctrl.getS("Clear Read On Write", value)) {
			m_serialPort.clearReadOnWrite(testBoolSetting("Clear Read On Write", false));
		}
	}
	if (ok) {
		value = "";
		if (m_ctrl.getS("Clear Read On Query", value)) {
			m_serialPort.clearReadOnQuery(testBoolSetting("Clear Read On Query", false));
		}
	}
        if (ok) {
            value = "";
            if (m_ctrl.getS("RTS CTS", value)) {
                m_serialPort.rtsCts(testBoolSetting("RTS CTS", false));
            }
        }

	if (ok) {
		value = "";
		if (m_ctrl.getS("Full Duplex", value)) {
			m_serialPort.fullDuplex(testBoolSetting("Full Duplex", true));
		}
	}

        if (ok) m_serialPort.startPort();

	if (!ok) m_ctrl.setError(m_errorCode, m_errorStr);

	return ok;
}

bool comm_link::clearComms(bool fullClear)
{
	m_serialPort.clearPort();
	return true;
}

bool comm_link::testBoolSetting(const std::string& setting, bool defSetting)
{
    std::string l_setting = (defSetting ? "true" : "false");
    m_ctrl.getValue(setting, l_setting);

    if      (_STRNICMP_("true", l_setting.c_str()) == 0) defSetting = true;
    else if (_STRNICMP_("yes", l_setting.c_str()) == 0) defSetting = true;
    else if (_STRNICMP_("on", l_setting.c_str()) == 0) defSetting = true;
    else if (_STRNICMP_("1", l_setting.c_str()) == 0) defSetting = true;

    else if (_STRNICMP_("false", l_setting.c_str()) == 0) defSetting = false;
    else if (_STRNICMP_("no", l_setting.c_str()) == 0) defSetting = false;
    else if (_STRNICMP_("off", l_setting.c_str()) == 0) defSetting = false;
    else if (_STRNICMP_("0", l_setting.c_str()) == 0) defSetting = false;

    return defSetting;
}


bool comm_link::settingUpdated(const std::string& token)
{
	std::string value;
	if (!m_ctrl.getS(token, value)) return false;

	bool ok = false;

	ok = m_serialPort.stopPort();

	if      (_STRNICMP_("Termination", token.c_str()) == 0) ok = (value.compare(m_serialPort.termination(value)) == 0);
	else if (_STRNICMP_("BAUD", token.c_str()) == 0) ok = m_serialPort.baud(value);
	else if (_STRNICMP_("Port", token.c_str()) == 0) ok = (value.compare(m_serialPort.port(value)) == 0);
	else if (_STRNICMP_("DataSize", token.c_str()) == 0) ok = m_serialPort.dataSize(value);
	else if (_STRNICMP_("Parity", token.c_str()) == 0) ok = m_serialPort.parity(value);
	else if (_STRNICMP_("StopBit", token.c_str()) == 0) ok = m_serialPort.stopBit(value);
	else if (_STRNICMP_("STX ETX", token.c_str()) == 0) {
		m_serialPort.stxEtx(testBoolSetting(token, false));
		ok = true;
	}

	if (ok) ok = m_serialPort.startPort();
	return ok;
}

bool comm_link::directCommand(const std::string& command, CURI_LONG& reply)
{
	bool ok = true;

        reply = 0;

	if   (_STRNICMP_("SERIAL_POLL", command.c_str()) == 0) {
		if (m_serialPort.haveData()) reply = 0x40;
	}
	else ok = false;

	return ok;
}

bool comm_link::directCommand(const std::string& command, unsigned char& reply)
{
	bool ok = true;

        reply = 0x00;

	if   (_STRNICMP_("DIRECT_RSP", command.c_str()) == 0) {
		if (m_serialPort.haveData()) reply = 0x40;
	}
	else ok = false;
	return ok;
}

bool comm_link::directCommand(const std::string& command, std::string& reply)
{
	bool ok = true;

	if (_STRNICMP_("Enable Wait On Write", command.c_str()) == 0) {
		m_serialPort.waitOnWrite(true);
	}
	else if (_STRNICMP_("Disable Wait On Write", command.c_str()) == 0) {
		m_serialPort.waitOnWrite(false);
	}
	else ok = false;
	return ok;
}

bool comm_link::commsRead(std::string& reply)
{
	reply="";
	return m_serialPort.read(reply);
}

bool comm_link::commsWrite(const std::string& command)
{
	return m_serialPort.write(command, false);
}


bool comm_link::commsQuery(const std::string& command, std::string& reply)
{
	reply="";
	bool ok = m_serialPort.write(command, true);
    if (ok)
		ok = m_serialPort.read(reply, true);

	return ok;
}


bool comm_link::setEquipCallback(const std::string& what, void* funcPtr)
{
	if(0 == strcmp("EQUIP_CMDS_FILTER", what.c_str()))
	{
		m_serialPort.setFilterHandler((curi::plugins::EQUIP_CMDS_FILTER*)funcPtr);
	}
	return true;
}

