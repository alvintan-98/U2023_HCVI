// 
//
#include <cmos_curi_platform.h>
#include <cmos_curi_communications.h>
#include "hotkey_dll_hook.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

/************************* Handler callback class and implementations **************/
/*       <boolSetting token="CTRL" value="TRUE"/>
 *       <boolSetting token="ALT" value="TRUE"/>
 *       <boolSetting token="WINDOWS_KEY" value="TRUE"/>
 *       <boolSetting token="SHIFT" value="TRUE"/>
 *       <stringSetting token="VIRTUAL_KEY" value="G"/>
 */

#ifdef CMOS_CURI_EXPORTS
class CMOS_CURI_API c_curiHotkey : public curi::plugins::comms
#else
class c_curiHotkey : public curi::plugins::comms
#endif
{
private:
	curi::plugins::comms_controller& m_ctrl;
	std::string bufferReply;
public:
    c_curiHotkey(curi::plugins::comms_controller& ctrl) : m_ctrl(ctrl)
        {
            ctrl.setS("driverID", "CURI Hotkey Communications");
            ctrl.setS("driverRevision", "1.0");
			bufferReply = "";
        }
	// Overloaded curi::plugins::comms class functions.
	bool initComms(void) { return true; }
	// Will add a clear all hotkeys to this later.
	bool clearComms(bool fullClear) { if (!fullClear) return true; return true; }

	bool settingUpdated(const std::string& token);

	// Both read and write are dis-allowed, must go through query.
	bool commsRead(std::string& reply) { return false; }
	bool commsWrite(const std::string& command) { return false; }

	bool commsQuery(const std::string& command, std::string& reply);

	// Direct command acts as a query.
	bool directCommand(const std::string& command, std::string& reply) { return commsQuery(command, reply); }

};


CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl) 
{

	c_curiHotkey *curiHotkey = new c_curiHotkey(ctrl);
    return curiHotkey;
}

CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* myComms)
{

	c_curiHotkey *curiHotkey = (c_curiHotkey *) myComms;

	bool ok = false;
	if (stopHotKeyListener() == FALSE) ok = false;

	delete myComms;

	return true;
}

bool c_curiHotkey::settingUpdated(const std::string& token)
{
#if 1

	bool l_ctrl = false, l_alt = false, l_shift = false, l_osKey = false;
	unsigned int chKey = 'G';

	std::string value = m_ctrl.getValue(token, std::string("TRIGGER:CTRL:ALT:SHIFT:OS:KEY=G"));
	// This seams to have a bug on getting the heap, (due to &value reference?) must check out further.
	//if (!m_ctrl.getS(token, value)) return false;

    size_t l_key = value.find("KEY=");
	if (l_key == std::string::npos) return false;
	if (value.find("CTRL") != std::string::npos) l_ctrl = true;
	if (value.find("ALT") != std::string::npos) l_alt = true;
	if (value.find("SHIFT") != std::string::npos) l_shift = true;
	if (value.find("OS") != std::string::npos) l_osKey = true;

	std::string l_keyVal = value.substr(l_key);
	chKey = l_keyVal.at(4);

	return ((startHotKeyListener(l_ctrl, l_shift, l_alt, l_osKey, chKey) == TRUE) ? true : false);
#else
	return ((startHotKeyListener(true, true, true, true, 'G') == TRUE) ? true : false);
#endif
}

bool c_curiHotkey::commsQuery(const std::string& command, std::string& reply)
{
	// For the moment, we are just checking global trigger, later we can add more hotkeys
	// based on the name


	return (HotKeyTriggered() ? true : false);
}



