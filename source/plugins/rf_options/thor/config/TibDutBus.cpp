/*************************************************************************\
 * (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
\*************************************************************************/

#include "TibDutBus.h"
#include "testerbus/resource/ResourceManager.h"
#include "testerbus/hwaccess/HWContext.h"
#include "instrument_generic/i2c/I2cBus.h"
#include <iomanip>

using namespace LTXC;
using TIB::TibDutBus;
using TIB::TibBCastBus;

//------------------------------------------------------------------------------
namespace {

    Cosmos::Mutex _mutex;
    bool _dutBusLock(false);
    bool _i2cLock_ovi2(false);
    bool _i2cLock_ovi3(false);

    Core::RegisterBus *_oviSlot2(&Core::RegisterBus::getNullBus()); // Buss's are always valid.
    Core::RegisterBus *_oviSlot3(&Core::RegisterBus::getNullBus()); // Buss's are always valid.
    const int OVI_CBIT (0x004B); // From /vobs/idrivers/config/xseries_ovi/OVIRegs.h

    unsigned int tib1Decoder(unsigned int hwdata)
    {                        // OVI2-CBIT
        switch (hwdata) {    // 8765 4321
        case 0: return 0x30; // 0011 0000
        case 1: return 0x20; // 0010 0000
        case 2: return 0x10; // 0001 0000
        case 3: return 0x00; // 0000 0000
        default: return 0;
        }
    }

    unsigned int tib2Decoder(unsigned int hwdata)
    {                        // OVI3-CBIT
        switch (hwdata) {    // 8765 4321
        case 0: return 0x0F; // 0000 1111
        case 1: return 0x07; // 0000 0111
        case 2: return 0x0B; // 0000 1011
        case 3: return 0x03; // 0000 0011
        case 4: return 0x0D; // 0000 1101
        case 5: return 0x05; // 0000 0101
        case 6: return 0x09; // 0000 1001
        case 7: return 0x01; // 0000 0001
        default: return 0;
        }
    }
};

//------------------------------------------------------------------------------
TibDutBus::TibDutBus(CommonSys::LoadBoard::HwInterface &hwIf, int id, const std::string &name):
    _ssbaDutBus(hwIf.regBus()),
    _id(id),
    _name(name)
{
}

TibDutBus::~TibDutBus()
{
}

void TibDutBus::setOviBus(Core::RegisterBus &ovi2, Core::RegisterBus *ovi3)
{
    _oviSlot2 = &ovi2;
    if (ovi3) _oviSlot3 = ovi3; // Ovi3 is optional and flags if TIB2 config.
}

bool TibDutBus::isBusLockedOut()
{
    Cosmos::Mutex::Lock lock(_mutex);
    return (_dutBusLock || _i2cLock_ovi2 || _i2cLock_ovi3);
}

std::string TibDutBus::getName(bool fullPath) const
{
    if (!fullPath) return _name;
    return _ssbaDutBus.getName(true)+_name;
}

void TibDutBus::setResource(const Core::Resource &rsrc, Core::Register &reg)
{
    reg.setRsrcCode(0);
}

void TibDutBus::write(unsigned int hwaddr, unsigned int hwdata)
{
    Cosmos::Mutex::Lock lock(_mutex);
    Core::HwAccess regOvi, regSsba; // Need to trigger tracing on/off.
    regOvi.setRegisterBus(*_oviSlot2);
    regSsba.setRegisterBus(_ssbaDutBus);
    regOvi.write(OVI_CBIT, _id); // Point to Enclosure
    regOvi.waitForTag(regOvi.getTag(2));
    regSsba.write(hwaddr, hwdata);
    regOvi.write(OVI_CBIT, 0);   // Restore to point to bitBucket (Noop).
}

unsigned int TibDutBus::read(unsigned int hwaddr)
{
    Cosmos::Mutex::Lock lock(_mutex);
    Core::HwAccess regOvi, regSsba; // Need to trigger tracing on/off.
    regOvi.setRegisterBus(*_oviSlot2);
    regSsba.setRegisterBus(_ssbaDutBus);
    regOvi.write(OVI_CBIT, _id); // Point to Enclosure
    regOvi.waitForTag(regOvi.getTag(2));
    int rval(_ssbaDutBus.read(hwaddr));
    regOvi.write(OVI_CBIT,0);    // Restore to point to bitBucket (Noop).
    return rval;
}

Core::HwStatus::TagPtr TibDutBus::getTag(unsigned int usDly)
{
    return _ssbaDutBus.getTag(usDly);
}

//------------------------------------------------------------------------------
TibBCastBus::TibBCastBus(CommonSys::LoadBoard::HwInterface &hwIf, int id, const std::string &name):
    TibDutBus(hwIf, id, name), _enclosureSelect(0)
{
}

TibBCastBus::~TibBCastBus()
{
}

void TibBCastBus::write(unsigned int hwaddr, unsigned int hwdata)
{
    static unsigned int i2c_lock_ovi2_cbit = 0, i2c_lock_ovi3_cbit = 0, dutbus_lock_ovi_cbit = 0;

    Cosmos::Mutex::Lock lock(_mutex);
    Core::HwAccess regOvi, regSsba; // Need to trigger tracing on/off.
    regOvi.setRegisterBus(*_oviSlot2);
    regSsba.setRegisterBus(_ssbaDutBus);
    if (hwaddr >= 16) {
        if (hwaddr == 16) {
            if (_oviSlot3 == &Core::RegisterBus::getNullBus())
                _enclosureSelect = hwdata & 0xf; // Tib1 CBIT mask
            else
                _enclosureSelect = hwdata & 0xff; // Tib2 CBIT mask
        }
        else {
            // Special case to handle StackContext setup for Ricky Apps code.
            if (hwdata == 0) { // 0 Data ==> Context done, restore to 0.
                if (_i2cLock_ovi2) {
                    regOvi.write(OVI_CBIT, i2c_lock_ovi2_cbit);        // Restore it back.
                }
                if (_i2cLock_ovi3) {
                    Core::HwAccess regOvi3; // Need to trigger tracing on/off.
                    regOvi3.setRegisterBus(*_oviSlot3);
                    regOvi3.write(OVI_CBIT, i2c_lock_ovi3_cbit);        // Restore it back.
                }
                if (_dutBusLock) {
                    regOvi.write(OVI_CBIT, dutbus_lock_ovi_cbit);        // Restore it back.
                }
                _dutBusLock = _i2cLock_ovi2 = _i2cLock_ovi3 = false;
            }
            else if (hwaddr == 17) { // Point SYS.<rd/wr>DUTBus to selected enclosures.
                if (_oviSlot3 == &Core::RegisterBus::getNullBus())
                    hwdata &= 0xf; // TIB1 mask to enclosures 1-4, CBit 1..4
                if (_dutBusLock == false) { // back-up the OVI_CBIT before chaning, so we can restore when (hwdata == 0) above
                    dutbus_lock_ovi_cbit = regOvi.read(OVI_CBIT);
                }
                regOvi.write(OVI_CBIT, hwdata);  // Write active CBits Tib1:1..4  Tib2:1..8
                _dutBusLock = true;
            }
            else if (hwaddr == 18) { // Point SYS.<rd/wr>DUTBoardInfo (AUX1) to selected position.
                if (_oviSlot3 != &Core::RegisterBus::getNullBus()) {
                    Core::HwAccess regOvi3; // Need to trigger tracing on/off.
                    regOvi3.setRegisterBus(*_oviSlot3);
                    if (_i2cLock_ovi3 == false) { // back-up the OVI_CBIT before chaning, so we can restore when (hwdata == 0) above
                        i2c_lock_ovi3_cbit = regOvi3.read(OVI_CBIT);
                    }
                    unsigned int tib2Decode(tib2Decoder(hwdata & 0x7));
                    regOvi3.write(OVI_CBIT, tib2Decode); // Select the I2c for Tib2 using Ovi3 CBits(1-4)
                    _i2cLock_ovi3 = true;
                }
                else {
                    if (_i2cLock_ovi2 == false) { // back-up the OVI_CBIT before chaning, so we can restore when (hwdata == 0) above
                        i2c_lock_ovi2_cbit = regOvi.read(OVI_CBIT);
                    }
                    unsigned int tib1Decode(tib1Decoder(hwdata & 0x3));
                    regOvi.write(OVI_CBIT, tib1Decode); // Select the I2c for Tib1 using Ovi2 CBits(5.6)
                    _i2cLock_ovi2 = true;
                }
            }
            regOvi.waitForTag(regOvi.getTag(2));
        }
        return; // No other access.
    }

    regOvi.write(OVI_CBIT, _enclosureSelect); // Tib enc selection 1..8
    regOvi.waitForTag(regOvi.getTag(2));
    regSsba.write(hwaddr, hwdata);    // Broadcast to all enclosures.
    regOvi.write(OVI_CBIT, 0);        // Restore to point to bitBucket (Noop).
}

unsigned int TibBCastBus::read(unsigned int hwaddr)
{
    if (hwaddr == 16)
        return _enclosureSelect;

    return -1;  // BroadCast read not applicable, return no-op value.
}
