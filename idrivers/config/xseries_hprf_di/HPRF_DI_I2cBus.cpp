/*************************************************************************\
 * (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
\*************************************************************************/

#include "HPRF_DI_I2cBus.h" // Assure can compile standalone.
#include <iomanip>

using namespace LTXC;
using HPRF_DI::I2cBus;

//------------------------------------------------------------------------------
namespace {
    Core::I2C_Bus *_mainI2c(&Core::I2C_Bus::getNullBus());
};

I2cBus::I2cBus(int id, const std::string &name, Core::RegisterBus& bus):
    I2C_Bus(name), _myId(id), _regBus(bus)
{
}

I2cBus::~I2cBus()
{
}

void I2cBus::establishBus(Core::I2C_Bus &bus)
{
    _mainI2c = &bus;
}

Cosmos::Mutex &I2cBus::getMutex()
{ 
    return _mainI2c->getMutex(); 
}

void I2cBus::init (Core::HWContext &hwc, Core::I2C_Bus::Speed speed)
{
    Core::Register& reg(hwc.getRegister());
    reg.setRegisterBus(_regBus);
    reg.write(2, _myId);
    _mainI2c->init(hwc, speed);
}

void I2cBus::disable(Core::HWContext &hwc)
{
    Core::Register& reg(hwc.getRegister());
    reg.setRegisterBus(_regBus);
    reg.write(2, 0);
    _mainI2c->disable(hwc);
}

bool I2cBus::hasError(Core::HWContext &hwc, std::string *str)
{
    return _mainI2c->hasError(hwc, str); 
}

bool I2cBus::hasCollision(Core::HWContext &hwc)
{
    return _mainI2c->hasCollision(hwc);
}

bool I2cBus::write(Core::HWContext &hwc, const unsigned char data[], int size, bool isb, bool isa)
{ 
    return _mainI2c->write(hwc, data, size, isb, isa); 
}

bool I2cBus::read (Core::HWContext &hwc, unsigned char data[], int size, bool isb, bool isa)
{ 
    return _mainI2c->read(hwc, data, size, isb, isa);
}

