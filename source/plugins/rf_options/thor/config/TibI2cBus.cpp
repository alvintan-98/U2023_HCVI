/*************************************************************************\
 * (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
\*************************************************************************/

#include "TibI2cBus.h" // Assure can compile standalone.
#include <iomanip>

using namespace LTXC;
using TIB::TibI2cBus;

//------------------------------------------------------------------------------
namespace {
};

TibI2cBus::TibI2cBus(CommonSys::LoadBoard::HwInterface &hwIf, int id, const std::string &name, Core::RegisterBus& bus):
    I2C_Bus(name), _mainI2c(hwIf.i2cBus()), _myId(id), _regBus(bus)
{
}

TibI2cBus::~TibI2cBus()
{
}

void TibI2cBus::init (Core::HWContext &hwc, Core::I2C_Bus::Speed speed)
{
    Core::Register& reg(hwc.getRegister());
    reg.setRegisterBus(_regBus);
    reg.write(18, _myId);
    _mainI2c.init(hwc, speed);
}

void TibI2cBus::disable(Core::HWContext &hwc)
{
    Core::Register& reg(hwc.getRegister());
    reg.setRegisterBus(_regBus);
    reg.write(18, 0);
    _mainI2c.disable(hwc);
}

