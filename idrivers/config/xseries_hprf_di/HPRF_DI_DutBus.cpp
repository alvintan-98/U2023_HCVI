/*************************************************************************\
 * (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
\*************************************************************************/

#include "HPRF_DI_DutBus.h"
#include "testerbus/resource/ResourceManager.h"
#include "testerbus/hwaccess/HWContext.h"
#include "instrument_generic/i2c/I2cBus.h"
#include <iomanip> 

using namespace LTXC;
using HPRF_DI::DutBus;
using HPRF_DI::BCastBus;

//------------------------------------------------------------------------------
namespace {
    Cosmos::Mutex _mutex;
    Core::RegisterBus *_oviSlot2(&Core::RegisterBus::getNullBus()); // Buss's are always valid.
    Core::RegisterBus *_mainBus (&Core::RegisterBus::getNullBus());
    Core::RegisterBus *_ssbaDut (&Core::RegisterBus::getNullBus());

    bool _dutBusLock(false);
    bool _i2cLock(false);

    // From /vobs/idrivers/config/xseries_ovi/OVIRegs.h
    const int OVI_CBIT (0x004B);
    const int VI_CONTROL_STATUS (0x0009);
};

//------------------------------------------------------------------------------
DutBus::DutBus(int id, const std::string &name):
    _id(id),
    _name(name)
{
}

DutBus::~DutBus()
{
}

void DutBus::establishBus(CommonSys::LoadBoard::HwInterface &hwIf, Core::RegisterBus &ovi, Core::RegisterBus &main)
{
    Cosmos::Mutex::Lock lock(_mutex);
    _oviSlot2 = &ovi;
    _mainBus  = &main;
    _ssbaDut  = &hwIf.regBus();
}

bool DutBus::isBusLockedOut()
{
    Cosmos::Mutex::Lock lock(_mutex);
    return (_dutBusLock || _i2cLock);
}

// Set relay enable on ovi in slot 2 in case of a DUT power cycle
bool DutBus::powerEnable(Core::HWContext &)
{
    Core::HwAccess regOvi;
    regOvi.setRegisterBus(*_oviSlot2);
    int val1 = regOvi.read(VI_CONTROL_STATUS);
    if (val1 & 1) return false; // Already enabled, no need for write.
    regOvi.write(VI_CONTROL_STATUS, 0x0001); // Relay enable
    int val2 = regOvi.read(VI_CONTROL_STATUS); // Re-read to see if hw actually changed. If DutPower is off register will stay 0.
    return ((val1 ^ val2) & 1); // Power-state changed.
}

std::string DutBus::getName(bool fullPath) const
{
    if (!fullPath) return _name;
    return _ssbaDut->getName(true)+_name;
}

void DutBus::setResource(const Core::Resource &rsrc, Core::Register &reg)
{
    reg.setRsrcCode(0);
}

void DutBus::write(unsigned int hwaddr, unsigned int hwdata)
{
    Cosmos::Mutex::Lock lock(_mutex);

    if (_dutBusLock && (hwaddr == 0x1) && (this == &_mainBus->wrappedBus())) return;
    if (_i2cLock    && (hwaddr == 0x2) && (this == &_mainBus->wrappedBus())) return;

    if(_id & 0xFF) 
        _mainBus->write(1, _id & 0xFF); // Thor enc selection 1..8 
    Core::HwAccess regOvi; // Need to trigger tracing on/off.
    regOvi.setRegisterBus(*_oviSlot2);
    regOvi.write(OVI_CBIT, (_id & 0x300) >> 2); // move cbit control to Cbit8 and Cbit7 (1-based numbering, CBIT1 = Bit0 .. CBit8 = Bit7)
    regOvi.waitForTag(regOvi.getTag(2));

    _ssbaDut->write(hwaddr, hwdata);
    
    if(_id & 0xFF) 
        _mainBus->write(1, 0); // Deselect the Thor modules.
    else 
        _oviSlot2->write(OVI_CBIT,0);  // Restore to point back to UserDut bus (loadboard.)
}

unsigned int DutBus::read(unsigned int hwaddr)
{
    Cosmos::Mutex::Lock lock(_mutex);
    if(_id & 0xFF) 
        _mainBus->write(1, _id & 0xFF); // Thor enc selection 1..8
    Core::HwAccess regOvi; // Need to trigger tracing on/off.
    regOvi.setRegisterBus(*_oviSlot2);
    regOvi.write(OVI_CBIT, (_id & 0x300) >> 2); // move cbit control to Cbit8 and Cbit7 (1-based numbering, CBIT1 = Bit0 .. CBit8 = Bit7)
    regOvi.waitForTag(regOvi.getTag(2));
    int rval(_ssbaDut->read(hwaddr));

    if(_id & 0xFF)
        _mainBus->write(1, 0); // Deselect the Thor modules.
    else
        _oviSlot2->write(OVI_CBIT,0);  // Restore to point back to UserDut bus (loadboard.)

    return rval;
}

Core::HwStatus::TagPtr DutBus::getTag(unsigned int usDly)
{
    return _ssbaDut->getTag(usDly);
}

//------------------------------------------------------------------------------
BCastBus::BCastBus(int id, const std::string &name):
    DutBus(id, name), _enclosureSelect(0)
{
}

BCastBus::~BCastBus()
{
}

void BCastBus::write(unsigned int hwaddr, unsigned int hwdata)
{
    Cosmos::Mutex::Lock lock(_mutex); 
    Core::HwAccess regMain, regOvi, regSsba; // Need to trigger tracing on/off.
    regMain.setRegisterBus(*_mainBus); // setRegbus triggers activation lookup.
    regOvi.setRegisterBus(*_oviSlot2);
    regSsba.setRegisterBus(*_ssbaDut);
    if (hwaddr >= 16) {
        if (hwaddr == 16)
            _enclosureSelect = hwdata & 0xff;
        else {
            // Special case to handle StackContext setup for Ricky Apps code.
            if (hwdata == 0) { // 0 Data ==> Context done, restore to 0.
                regMain.write(1, 0); // Disable enc selection 1..8, also leaves OVI at 0.
                regMain.write(2, 0); // Point I2c to default (loadboard pass-thru), also leaves OVI at 0.
                _dutBusLock = _i2cLock = false;
            }
            else if (hwaddr == 17) { // Point SYS.<rd/wr>DUTBus to selected enclosures.
                regMain.write(3, 0); // New mode select.
                regMain.write(1, hwdata & 0xff); // Thor enc selection 1..8 
                regOvi.write(OVI_CBIT, 0x80); // Leave DutBus pointed to Thor enclosures.
                _dutBusLock = true;
            }
            else if (hwaddr == 18) { // Point SYS.<rd/wr>DUTBoardInfo (AUX1) to selected position.
                regMain.write(3, 0); // New mode select.
                regMain.write(2, hwdata & 0x37); // Leave User(Aux1) I2c to pointed to Thor Enclosure / Pogo.
                _i2cLock = true;
            }
            regOvi.waitForTag(regOvi.getTag(2));
        }
        return; // No other access.
    }

    regMain.write(1, _enclosureSelect); // Thor enc selection 1..8 
    regOvi.write(OVI_CBIT, (_id & 0x300) >> 2); // move cbit control to Cbit8 and Cbit7 (1-based numbering, CBIT1 = Bit0 .. CBit8 = Bit7)
    regOvi.waitForTag(regOvi.getTag(2));
    regSsba.write(hwaddr, hwdata);    // Broadcast to all enclosures.
    regMain.write(1, 0); // Deselect enclosure and set OVI back to 0.
}

unsigned int BCastBus::read(unsigned int hwaddr)
{
    if (hwaddr == 16) 
        return _enclosureSelect;

    return -1;  // BroadCast read not applicable, return no-op value.
}
