/*************************************************************************\
 * (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
\*************************************************************************/

#include "RFDI_PogoBoard.h" // Assure can compile standalone.
#include <iomanip> 

using namespace LTXC;

//------------------------------------------------------------------------------
namespace {
    namespace ECBITS {  // ECBITS reg address
        enum { REV      = 0x0,
               BRD_CSR  = 0x1,
               GRP_ADDR = 0x4,
               GRP_CSR  = 0x5,
               CHIP0_HN = 0x8,
               CHIP0_LN = 0x9,
               CHIP1_HN = 0xA,
               CHIP1_LN = 0xB,
               CHIP0_RD = 0xC,
               CHIP1_RD = 0xD
        };
    }
    enum { IdSize=256, ScratchStart=0, ScratchSize=IdSize,
           IdStart=ScratchSize, SpareStart=IdStart+IdSize};
};

//--------------------------------------------------------------------------
RFDirectDock::PogoBoard::PogoBoard(Core::InstrumentInfo &iInfo, RFDirectDock::PogoBoard::ConfigHelper &cHlp):
    InstrumentModule(iInfo, "PogoBoard"),
    _eep(iInfo, "PogoBoard", cHlp.pogoBrdI2c(), 0, 2048, Core::I2C_Bus::S400k),
    _idEp(new Core::EepromSection(_eep, "PogoId", IdStart, IdSize)),
    _cbitCpld(iInfo, "CbitsCpld"),
    _cbitBus(cHlp.pogoBrdBus()),
    _lbrdHwIf(cHlp)
{
    _idEp.registerId(_modId);
    registerFpga(_cbitCpld);
}

RFDirectDock::PogoBoard::~PogoBoard()
{
}

bool RFDirectDock::PogoBoard::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
    bool alive(hwc.isSimMode() || _eep.isAvailable(hwc));
    if (str) *str << getStateString(alive);
    return alive;
}

Core::Eeprom *RFDirectDock::PogoBoard::findEeprom(const std::string &name, std::string *nameList)
{
    Cosmos::Token tok(name.c_str());
    if (tok == "Id") return &_eep;
    if (nameList && name.empty()) *nameList = "Id";
    return 0; 
}

void RFDirectDock::PogoBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    if (_state != Configured) return; // Do not redo if not existent first time.
    if (isAlive(hwc)) {
        _state = IsAlive;
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_cbitBus);
        //reset ecbits module so that CPLD design rev can be read back
        reg.write(3,0); //select ecbit module 0
        reg.write(1,1); //issue reset
        reg.waitForTag(reg.getTag(50)); //50 us
        int designRev(reg.read(0));
        setFpgaDesignRev(_cbitCpld, designRev, designRev);
        if (hwc.isSimMode() || _idEp.updateInstrId(hwc)) return;
    }
    _state = ConfigError;
}

void RFDirectDock::PogoBoard::hwProbe(Core::HWContext &hwc)
{
    if (!doesExist()) return;
    if (isConfigured() || (hwc.isSimMode() ? doesExist() : _eep.isAvailable(hwc))) {
        if (_state < Configured) _state = Configured; // Set our state to configured, we detected an eeprom.
    } 
}

//ECBIT- PDCD is now set to power on default for all ECbits
void RFDirectDock::PogoBoard::selfInit(Core::HWContext &hwc)
{
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_cbitBus);
    reg.write(ECBITS::BRD_CSR, 1);   // Clear all CBits.
    // Initialize PDCD for all channel groups explicitly.
    for(int grp(0); grp < 16; ++grp) {
        reg.write(ECBITS::GRP_ADDR, 0x10 | grp); //  Select group.
        reg.write(ECBITS::GRP_CSR,  0xa); // PullDownCurrentDisable to unused devices. Readback is still viable. 0xf
        //reg.write(ECBITS::GRP_CSR,  0xF);
    }
    reg.waitForTag(reg.getTag(100)); // 100us delay to load.
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
RFDirectDock::PogoBoard::LbrdIf::LbrdIf(RFDirectDock::PogoBoard::ConfigHelper &cHlp):
    _handler(&cHlp.getInstrInfo().getInstr()), // Default handler to our instrument to start with.
    _cfgHelper(cHlp)
{
}

RFDirectDock::PogoBoard::LbrdIf::~LbrdIf()
{
}

namespace {

    const Cosmos::BitMask _CB0 ("  0-15");
    const Cosmos::BitMask _CB1 (" 16-31");
    const Cosmos::BitMask _CB2 (" 32-47");
    const Cosmos::BitMask _CB3 (" 48-63");
    const Cosmos::BitMask _CB4 (" 64-79");
    const Cosmos::BitMask _CB5 (" 80-95");
    const Cosmos::BitMask _CB6 (" 96-111");
    const Cosmos::BitMask _CB7 ("112-127");
    const Cosmos::BitMask _CB8 ("128-143");
    const Cosmos::BitMask _CB9 ("144-159");
    const Cosmos::BitMask _CB10("160-175");
    const Cosmos::BitMask _CB11("176-191");
    const Cosmos::BitMask _CB12("192-207");
    const Cosmos::BitMask _CB13("208-223");
    const Cosmos::BitMask _CB14("224-239");
    const Cosmos::BitMask _CB15("240-255");

    void programCBits(Core::Register &reg, const Cosmos::BitMask &ctl,
                      const Cosmos::BitMask &mask, const Cosmos::BitMask &data)
    {
        unsigned int groupId(ctl.first()/16);
        unsigned int weData(0); 
        for(Cosmos::BitMask::iterator bitr(ctl.begin()); !bitr.atEnd(); ++bitr)
            if (mask[*bitr]) { // Bit is to be written.
                weData |= 2 << ((*bitr %16) *2);  // OddBit is WriteEnable,
                if (data[*bitr]) 
                    weData |= 1 << ((*bitr %16) *2); // EvenBit is data 1 = On, 0 = Off.
            }
        reg.write(ECBITS::GRP_ADDR, 0x10 | groupId);  //  Select group.
        reg.write(ECBITS::CHIP0_LN,  weData        & 0xff);
        reg.write(ECBITS::CHIP0_HN, (weData >>  8) & 0xff);
        reg.write(ECBITS::CHIP1_LN, (weData >> 16) & 0xff);
        reg.write(ECBITS::CHIP1_HN, (weData >> 24) & 0xff);
    }

    void readCBits(Core::Register &reg, const Cosmos::BitMask &ctl,
                   const Cosmos::BitMask &mask, Cosmos::BitMask &data) 
    {
        unsigned int groupId(ctl.first()/16);
        unsigned int rmsk(mask.extract(ctl.first()));
        reg.write(ECBITS::GRP_ADDR, 0x10 | groupId);  //  Select group.
        reg.write(ECBITS::BRD_CSR, 0x2); // Trigger Load 
        reg.waitForTag(reg.getTag(12)); // 12us delay to load.
        unsigned int rdat(reg.read(ECBITS::CHIP1_RD) & 0xff);  // Read bits 8-15.
        rdat <<= 8; // Shift to position.
        rdat |= (reg.read(ECBITS::CHIP0_RD) & 0xff);  // Read and or in bits 0-7.
        rdat &= rmsk; // Mask to the bits to return.
        data.insert(ctl.first(), rdat); // Insert to the return data.
    }
}

void RFDirectDock::PogoBoard::LbrdIf::cBitControl(Core::HWContext &hwc, const Cosmos::BitMask &msk, const Cosmos::BitMask &data)
{
    if (msk.empty()) return;    // Nothing to do.
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_cfgHelper.pogoBrdBus());
    if (msk.hasIntersect(_CB0))  programCBits(reg, _CB0,  msk, data);
    if (msk.hasIntersect(_CB1))  programCBits(reg, _CB1,  msk, data);
    if (msk.hasIntersect(_CB2))  programCBits(reg, _CB2,  msk, data);
    if (msk.hasIntersect(_CB3))  programCBits(reg, _CB3,  msk, data);
    if (msk.hasIntersect(_CB4))  programCBits(reg, _CB4,  msk, data);
    if (msk.hasIntersect(_CB5))  programCBits(reg, _CB5,  msk, data);
    if (msk.hasIntersect(_CB6))  programCBits(reg, _CB6,  msk, data);
    if (msk.hasIntersect(_CB7))  programCBits(reg, _CB7,  msk, data);
    if (msk.hasIntersect(_CB8))  programCBits(reg, _CB8,  msk, data);
    if (msk.hasIntersect(_CB9))  programCBits(reg, _CB9,  msk, data);
    if (msk.hasIntersect(_CB10)) programCBits(reg, _CB10, msk, data);
    if (msk.hasIntersect(_CB11)) programCBits(reg, _CB11, msk, data);
    if (msk.hasIntersect(_CB12)) programCBits(reg, _CB12, msk, data);
    if (msk.hasIntersect(_CB13)) programCBits(reg, _CB13, msk, data);
    if (msk.hasIntersect(_CB14)) programCBits(reg, _CB14, msk, data);
    if (msk.hasIntersect(_CB15)) programCBits(reg, _CB15, msk, data);
    reg.write(ECBITS::BRD_CSR, 0x2); // Trigger Load 
    reg.waitForTag(reg.getTag(12)); // 12us delay to load
    reg.setRegisterBus(_cfgHelper.lbrdDutBus()); // Default back to lbrd
}

void RFDirectDock::PogoBoard::LbrdIf::cBitStatus(Core::HWContext &hwc, const Cosmos::BitMask &msk, Cosmos::BitMask &data)
{
    data = 0; // Clear without memory release.
    if (msk.empty()) return;    // Nothing to do.
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_cfgHelper.pogoBrdBus());
    reg.write(ECBITS::BRD_CSR, 0x2); // Trigger Load Work around(SPR:181765)
    reg.waitForTag(reg.getTag(280)); // 280us delay to load.
    if (msk.hasIntersect(_CB0))  readCBits(reg, _CB0,  msk, data);
    if (msk.hasIntersect(_CB1))  readCBits(reg, _CB1,  msk, data);
    if (msk.hasIntersect(_CB2))  readCBits(reg, _CB2,  msk, data);
    if (msk.hasIntersect(_CB3))  readCBits(reg, _CB3,  msk, data);
    if (msk.hasIntersect(_CB4))  readCBits(reg, _CB4,  msk, data);
    if (msk.hasIntersect(_CB5))  readCBits(reg, _CB5,  msk, data);
    if (msk.hasIntersect(_CB6))  readCBits(reg, _CB6,  msk, data);
    if (msk.hasIntersect(_CB7))  readCBits(reg, _CB7,  msk, data);
    if (msk.hasIntersect(_CB8))  readCBits(reg, _CB8,  msk, data);
    if (msk.hasIntersect(_CB9))  readCBits(reg, _CB9,  msk, data);
    if (msk.hasIntersect(_CB10)) readCBits(reg, _CB10, msk, data);
    if (msk.hasIntersect(_CB11)) readCBits(reg, _CB11, msk, data);
    if (msk.hasIntersect(_CB12)) readCBits(reg, _CB12, msk, data);
    if (msk.hasIntersect(_CB13)) readCBits(reg, _CB13, msk, data);
    if (msk.hasIntersect(_CB14)) readCBits(reg, _CB14, msk, data);
    if (msk.hasIntersect(_CB15)) readCBits(reg, _CB15, msk, data);
    reg.setRegisterBus(_cfgHelper.lbrdDutBus()); // Default back to lbrd
}

bool RFDirectDock::PogoBoard::LbrdIf::isLbrdPresent(Core::HWContext &hwc)
{
    if(hwc.isSimMode())
        return _cfgHelper.getTestheadIf().isLbrdPresent(hwc);

    // If we are in context of bus lockout we force return loadboard present
    if (_cfgHelper.isDutBusLockedOut()) return true;

    CommonSys::LoadBoard::HwInterface &thIf(_cfgHelper.getTestheadIf());
    if(!thIf.isLbrdPowerEnable(hwc)) {
        if (!lbrdPowerEnable(hwc, thIf.lbrdPowerAvailable())) // Call our version of power-enable.
            return false; // PowerSwitch is off, lbrd cannot be present.
    }
    // LoadBoardPresent signal LB_PRESENT_N (41D) is wired to ECBIT 256 which is BitMask bit 255
    static Cosmos::BitMask isPresent("255");
    Cosmos::BitMask data;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_cfgHelper.pogoBrdBus());
    reg.write(ECBITS::BRD_CSR, 0x2); // Trigger Load Work around(SPR:181765)
    reg.waitForTag(reg.getTag(280)); // 280us delay to load.
    readCBits(reg, _CB15, isPresent, data);
    return data.any();
}

bool RFDirectDock::PogoBoard::LbrdIf::isHvAuthorized(Core::HWContext &hwc)
{
    if(hwc.isSimMode())
        return _cfgHelper.getTestheadIf().isHvAuthorized(hwc);
    // HvAuthorized signal HV_AUTHZD_N (37B) is wired to ECBIT 255 which is BitMask bit 254
    static Cosmos::BitMask isHv("254");
    Cosmos::BitMask data;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_cfgHelper.pogoBrdBus());
    reg.write(ECBITS::BRD_CSR, 0x2); // Trigger Load Work around(SPR:181765)
    reg.waitForTag(reg.getTag(280)); // 280us delay to load.
    readCBits(reg, _CB15, isHv, data);
    return data.any();
}

bool RFDirectDock::PogoBoard::LbrdIf::lbrdPowerEnable(Core::HWContext &hwc, int msk)
{
    bool changed(false);
    changed |= _cfgHelper.getTestheadIf().lbrdPowerEnable(hwc, msk);
    changed |= _cfgHelper.dutBusPowerEnable(hwc);
    if ((msk != 0) && changed) // Power turned on. Assure we are re-initialized:  
        _handler->initialize(hwc); // Setup the HPDI CBits to support HPDI loadboard detect.
    return changed;
}

