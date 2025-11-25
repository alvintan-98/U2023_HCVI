#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include <cmos_PrecisionTimer.h>
#include <iostream>



//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {
private:
    bool m_doExit;


public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);
};

//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& cCtrl)
{
    theHandler *handler = new theHandler(cCtrl, "TEST TCPIP", "1.0");
    return handler;
}


//////////////////////////////////////////////////////////////////////////

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

theHandler::theHandler(curi::plugins::equipment_controller& cCtrl,
                       const std::string& name,
                       const std::string& rev) : equipment(cCtrl)
{
	m_doExit = false;
    driverID(name);
    driverRevision(rev);
}

bool theHandler::InitEquipment(void)
{
	m_doExit = false;
    return true;
}


bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
    std::string cmd("");
    std::string reply("");

    if (!ctrl().curiRead(cmd)) {
       return false;
    }

    if (_STRNICMP_("Hello", cmd.c_str()) == 0) reply = "World";
	else if (_STRNICMP_("doExit", cmd.c_str()) == 0) {
		reply = "doing exit";
		m_doExit = true;
	}
	else reply = "Unknown";

	ctrl().curiWrite (reply);

	std::cout << "Test Tcpip: " << cmd << " : " << reply << std::endl;

	if (m_doExit) {
		std::cout << "Test Tcpip: " << "EXITING" << std::endl;
		exit(0);
	}

	return false;
}

bool theHandler::BinOut(const binInfoArray& binMap)
{
    return true;
}
