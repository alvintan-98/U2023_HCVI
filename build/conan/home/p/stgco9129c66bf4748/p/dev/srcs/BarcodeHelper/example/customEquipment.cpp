/*************************************************************************\
* (c) Copyright 2022, Cohu Inc.                                           *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include <cmos_curi_platform.h>
#include <cmos_curi_types.h>
#include <cmos_curi_equipment.h>
#include "curi_logging.h"
#include "cmos_curi_barcode.h"
using namespace curi;
using namespace plugins;

/*
 * This is a bare-bones example of a curi::plugins::BarcodeHelper derived class.
 * At a minimum, you want to implement:
 * 1. constructor, that at least calls the base class constructor
 * 2. getAndSend[new protocol type]() (below as an example, this is getAndSendCustomBarcodeProtocol)
 * 3. process2DID that calls getAndSend[new protocol type]
 * 
 * Finally, you will need to pass a pointer to an object of your curi::plugins::BarcodeHelper derived class to the equipment constructor.
 * See theHandler::theHandler below for an example of how to do this.
 * 
 * See \ref curiBarcode for an overview and \ref barcodeHelperAPIs for details on the BarcodeHelper API
 */
class MyCustomBarcodeHelper : public BarcodeHelper
{
public:
    static MyCustomBarcodeHelper &instance(curi::plugins::equipment &handler);
    MyCustomBarcodeHelper(curi::plugins::equipment &equip);
    void getAndSendCustomBarcodeProtocol(const SiteVector &sites);
    void process2DID(const SiteVector &sites);
};

class theHandler : public curi::plugins::equipment {
public:
    theHandler(equipment_controller& cCtrl,
               const std::string& name,
               const std::string& rev);

    bool InitEquipment(void) { return true; }
    bool StartAutoTest(void) { return true; }
    bool GetSitesReady(i2iMap &activeDuts, InterfaceControlEvent & evt) { return true; }
    bool BinOut(const binInfoArray& binMap) { return true; }
};

CMOS_CURI_REGISTER_EQUIPMENT curi_register_equipment(curi::plugins::equipment_controller& ctrl)
{
        theHandler *handler = new theHandler(ctrl, "CustomEquipmentWithBarcode", "1.0");
        return handler;
}

CMOS_CURI_CLEAR_EQUIPMENT curi_clear_equipment(curi::plugins::equipment* thisRobot)
{
    if (NULL == thisRobot) return false;
    delete (theHandler *) thisRobot;
    return true;
}


Logger *createLogger(equipment_controller &ctrl)
{
    static Logger *logger(NULL);
    if (!logger)
    {
        std::string equipment_name("");
        bool logging_enable(false);
        ctrl.getB("CURI Logging", logging_enable);
        ctrl.getS("Validated Equipment Name", equipment_name);
        logger = new Logger(logging_enable, equipment_name);
    }
    return logger;
}

MyCustomBarcodeHelper::MyCustomBarcodeHelper(equipment &equip) : BarcodeHelper(
                                                                                "MyCustomProtocol"
                                                                                , equip
                                                                                , false
                                                                                , createLogger(equip.ctrl())
                                                                              )
{

}

MyCustomBarcodeHelper &MyCustomBarcodeHelper::instance(equipment &equip)
{
    static MyCustomBarcodeHelper barcodeHelper(equip);

    return barcodeHelper;
}

void MyCustomBarcodeHelper::getAndSendCustomBarcodeProtocol(const SiteVector &sites)
{
    std::string reply("");
    _equip.ctrl().curiQuery("CustomBarcodeProtocol?", reply);
    _equip.ctrl().setS("BarcodeStringFromRobot", reply);
}

void MyCustomBarcodeHelper::process2DID(const SiteVector &sites)
{
    getAndSendCustomBarcodeProtocol(sites);
}


theHandler::theHandler( equipment_controller& cCtrl,
                        const std::string& name,
                        const std::string& rev
                      ) : equipment(cCtrl, &MyCustomBarcodeHelper::instance(*this))
{

}