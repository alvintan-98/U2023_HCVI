/*
 * @file RFMUX_Module.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2022, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          12/13/2022           Created skeleton config driver based on HMM.
 *
 */

#include <iomanip>
#include "RFMUX_Module.h"
#include "RFMUX_Msb.h"
#include "instrument_generic/i2c/I2cHDC3022.h"

using namespace LTXC;
using namespace LTXC::Xseries;

RFMUX_Module::RFMUX_Module(RFMUX_Msb &msb, const NameSimId &nameSimId, int id) : RF_BrickModule(msb.getInstrInfo(), nameSimId, id, msb.hwMutex(), msb.getRegBus()),
                                                                                 _cpldUFM(*this),
                                                                                 _parent(msb)
{
}

RFMUX_Module::~RFMUX_Module()
{
}

Core::Eeprom *RFMUX_Module::findEeprom(const std::string &name, std::string *nameList)
{
    Cosmos::Token tok(name.c_str());
    if (tok == "Id")
        return RF_BrickModule::findEeprom(name, 0);
    if (tok == "UFM")
        return &_cpldUFM;
    if (nameList && name.empty())
        *nameList = "Id,UFM";
    return 0;
}

double RFMUX_Module::getTemp(Core::HWContext& hwc, bool hot) const
{
    return readMonitor(hwc, 2); //read monitor RF_MUX_TEMP_1
}

double RFMUX_Module::readMonitor(Core::HWContext& hwc, int monId) const
{
    //only accept RF_MUX_TEMP_1, RF_MUX_TEMP_2, RF_MUX_HUMIDITY_1, RF_MUX_HUMIDITY_2
    if (monId != 2 && monId != 3 && monId != 11 && monId != 12)
    {
        std::cout << "Monitor Id=" << monId << " not supported in PORTMUX. PORTMUX module only supports RF_MUX_TEMP_1, RF_MUX_TEMP_2, "
                  << "RF_MUX_HUMIDITY_1, and RF_MUX_HUMIDITY_2 monitors.";
        return -1.0;
    }
    
    // get this module's I2C bus
    int modNum = getModNum() + 1;
    std::string i2cBusName = "Fem" + std::to_string(modNum);
    Core::I2C_Bus *ibus(getInstrInfo().getInstr().getBus().findI2cBus(i2cBusName));
    if (!ibus) 
        return -1.0;
    
    int chipId = 0;
    
    //if using second sensor via RF_MUX_TEMP_2 or RF_MUX_HUMIDITY_2
    if (monId == 3 || monId == 12)
    {
        chipId = 1;
    }
    
    Core::I2C_HDC3022Sensor sIc(*ibus, chipId);
    if (!sIc.isAvailable(hwc)) 
        return -1.0;
    
    double result = -1.0;
    
    switch (monId)
    {
        case 2:
        case 3:
            result = sIc.readTemp(hwc);
            break;

        case 11:
        case 12:
            result = sIc.readHumidity(hwc);
            break;
    }

    return result;
}

void RFMUX_Module::hwProbe(Core::HWContext& hwc)
{
    // dummy read of temp sensors to make sure they're initialized
    readMonitor(hwc, 2);
    readMonitor(hwc, 3);

    RF_BrickModule::hwProbe(hwc);
}


