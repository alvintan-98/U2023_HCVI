// 
//
#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>

bool checkBoolean(const std::string& str);


bool checkBoolean(const std::string& str)
{
	if (_STRNICMP_("true", str.c_str()) == 0) return true;
	if (_STRNICMP_("1", str.c_str()) == 0) return true;
	if (_STRNICMP_("yes", str.c_str()) == 0) return true;
	if (_STRNICMP_("on", str.c_str()) == 0) return true;
	return false;
}

/************************* Handler callback class and implementations **************/
/*       <boolSetting token="CTRL" value="TRUE"/>
 *       <boolSetting token="ALT" value="TRUE"/>
 *       <boolSetting token="WINDOWS_KEY" value="TRUE"/>
 *       <boolSetting token="SHIFT" value="TRUE"/>
 *       <stringSetting token="VIRTUAL_KEY" value="G"/>
 */

//class CMOS_CURI_API c_curiFootSwitch : public curi::plugins::equipment {
class c_curiFootSwitch : public curi::plugins::equipment {
    bool m_useCtrl;
    bool m_useShift;
    bool m_useAlt;
    bool m_useOSKey;
    unsigned int m_virtKey;
	std::string m_lookup;
public:
    c_curiFootSwitch(curi::plugins::equipment_controller& ctrl) : curi::plugins::equipment(ctrl)
        {
            driverID("Foot Switch");
            driverRevision("1.0") ;
            m_useCtrl = true;
            m_useShift = true;
            m_useAlt = true;
            m_useOSKey = false;
            m_virtKey = 'G';
			m_lookup = "ALL_SITES";
        }

    bool InitEquipment(void)     {
		std::string chk;
		if (ctrl().getS("CTRL", chk)) m_useCtrl = checkBoolean(chk);
		if (ctrl().getS("ALT", chk)) m_useAlt = checkBoolean(chk);
		if (ctrl().getS("SHIFT", chk)) m_useShift = checkBoolean(chk);
		if (ctrl().getS("OS", chk)) m_useOSKey = checkBoolean(chk);
		if (ctrl().getS("KEY", chk)) { m_virtKey =chk.at(0); m_virtKey &= ~0x20; }

		std::string cSet = "TRIGGER";
		if (m_useCtrl) cSet += std::string(":CTRL");
		if (m_useAlt) cSet += std::string(":ALT");
		if (m_useShift) cSet += std::string(":SHIFT");
		if (m_useOSKey) cSet += std::string(":OS");
		char keyBuf[64];
		sprintf(keyBuf, "%c", m_virtKey);
		cSet += std::string(":KEY=") + std::string(keyBuf);

		ctrl().communicationsSetting(m_lookup, cSet);
		return true; }

	bool ShutdownEquipment(void) {return true; }


    bool StartAutoTest(void) {
		int32_t s = ctrl().testerSyncGroupSize();
		int32_t a = ctrl().testerAsyncGroupSize();
		if (!s) s = 1;
		if (!a) a = 1;
        ctrl().sitesSupported(s*a);
        return true; }

    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap) { return true; }
};
  
CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl)
{
    c_curiFootSwitch *curiFootSwitch = new c_curiFootSwitch(ctrl);
    return curiFootSwitch;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (c_curiFootSwitch *) thisRobot;
    return true;
}



bool c_curiFootSwitch::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    if (activeDuts.size() < 1) return false;

	std::string reply;
	if (!ctrl().curiQuery(m_lookup, reply)) return false;
	if (reply.compare("false") == 0) return false;

    i2iMap::iterator iter;
    for (iter = activeDuts.begin(); iter != activeDuts.end(); iter++) iter->second = 1;

    evt = START_DEVICE;

    return true;
}
