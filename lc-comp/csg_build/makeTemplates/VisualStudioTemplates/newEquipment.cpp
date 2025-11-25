// Copyright (c) <?php echo date("Y");?>, LTX-Credence Corporation
// Copyright (c) 2009, 2013 LTX-Credence Corporation
// 
//  <?php echo $moduleSettings['moduleName'];?>.cpp :
//    Supports the <?php echo $moduleSettings['moduleName'];?> protocol
//
//

#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>


//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

class theHandler : public curi::plugins::equipment {

public:
    theHandler(curi::plugins::equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void);
    bool StartAutoTest(void);
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt);
    bool BinOut(const binInfoArray& binMap);
};

//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl) 
{
	theHandler *handler = new theHandler(ctrl, <?php echo '"'.$moduleSettings['moduleName'].'"';?>, <?php echo '"'.$moduleSettings['moduleMajor'].'.'.$moduleSettings['moduleMinor'].'"';?>);
	return handler;
}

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
    driverID(name);
    driverRevision(rev);
}


//////////////////////////////////////////////////////////////////////////

bool theHandler::InitEquipment(void)
{

	return true;
}
//////////////////////////////////////////////////////////////////////////


bool theHandler::StartAutoTest(void)
{
	// This is called each time the start button on front panel is pressed.

	return true;
}


//////////////////////////////////////////////////////////////////////////

bool theHandler::GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt)
{
	return ((evt == START_DEVICE) ? true : false);
}

//////////////////////////////////////////////////////////////////////////

bool theHandler::BinOut(const binInfoArray& binMap)
{
    return true;
}
