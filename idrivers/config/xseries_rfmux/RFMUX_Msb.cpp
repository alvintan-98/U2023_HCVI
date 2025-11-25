/*
 * @file RFMUX_Msb.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2022, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          12/13/2022           Created skeleton config driver based on HMM.
 *
 */

#include "RFMUX_Globals.h"
#include <iomanip>
#include "RFMUX_Msb.h"

using namespace LTXC;
using namespace LTXC::Xseries;

namespace
{
    Core::InstrumentId simId("LTXC", "PORTMUX", "00", UTL_BOARD_PARTNUM_RFMUX, "00000000", "AA");

    Xseries::RF_BrickModule::NameSimId genSimId(int id)
    {
        if (id < 0)
            return Xseries::RF_BrickModule::NameSimId(Xseries::RF_BrickModule::NameSimId::NotExpected,
                                                      "NoopRFMux", "NoopRFMux", Core::InstrumentId());
        std::string fName("Fem");
        fName += std::to_string((id & 7) + 1);
        
        // mark modules over MSB slot 4 as not expected to avoid errors
        if (id > 3)
            return Xseries::RF_BrickModule::NameSimId(Xseries::RF_BrickModule::NameSimId::NotExpected, fName, fName, simId);
        else
            return Xseries::RF_BrickModule::NameSimId(Xseries::RF_BrickModule::NameSimId::OptionalPort, fName, fName, simId);
    }
}

RFMUX_Msb::RFMUX_Msb(const Core::InstrumentInfo &iInfo,
                     Core::RegisterBus &rbus,
                     Core::IdEeprom &idEeprom) : Xseries::RF_ModuleSupportBoard(iInfo, "MSB", rbus),
                                                 _idEep(idEeprom),
                                                 _module1(*this, genSimId(0), 0),
                                                 _module2(*this, genSimId(1), 1),
                                                 _module3(*this, genSimId(2), 2),
                                                 _module4(*this, genSimId(3), 3),
                                                 _module5(*this, genSimId(4), 4),
                                                 _module6(*this, genSimId(5), 5),
                                                 _module7(*this, genSimId(6), 6),
                                                 _module8(*this, genSimId(7), 7)
{
}

RFMUX_Msb::~RFMUX_Msb()
{
}

void RFMUX_Msb::finalizeConstruction()
{
    _module1.finalizeConstruction();
    _module2.finalizeConstruction();
    _module3.finalizeConstruction();
    _module4.finalizeConstruction();
    _module5.finalizeConstruction();
    _module6.finalizeConstruction();
    _module7.finalizeConstruction();
    _module8.finalizeConstruction();
}

const RFMUX_Module &RFMUX_Msb::getMsbModule(int idx) const
{
    switch (idx)
    {
    case 0:
        return _module1;
    case 1:
        return _module2;
    case 2:
        return _module3;
    case 3:
        return _module4;
    case 4:
        return _module5;
    case 5:
        return _module6;
    case 6:
        return _module7;
    case 7:
        return _module8;
    default:
        return _module4; // fail safe , crash protected
    }
}

void RFMUX_Msb::hwProbe(Core::HWContext& hwc)
{
    // Issue dummy reads to ensure ADC and DS1621 are initialized
    getConfigHelper().readAdc(hwc, -1, 8); //ADC temp
    getConfigHelper().readAdc(hwc, -1, 9); // DS1621 temp

    getConfigHelper().checkPower(hwc); // Assure power is applied before trying to read modules.
    getMsbModule(0).hwProbe(hwc);
    getMsbModule(1).hwProbe(hwc);
    getMsbModule(2).hwProbe(hwc);
    getMsbModule(3).hwProbe(hwc);
}

RFMUX_Module &RFMUX_Msb::getMsbModule(int idx)
{
    switch (idx)
    {
    case 0:
        return _module1;
    case 1:
        return _module2;
    case 2:
        return _module3;
    case 3:
        return _module4;
    case 4:
        return _module5;
    case 5:
        return _module6;
    case 6:
        return _module7;
    case 7:
        return _module8;
    default:
        return _module4; // fail safe , crash protected
    }
}
