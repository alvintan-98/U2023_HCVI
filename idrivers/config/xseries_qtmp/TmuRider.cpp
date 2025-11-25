/*************************************************************************\
 * (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
 *   This computer program includes Confidential, Proprietary Information
 *   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
 *   reproduction is prohibited unless authorized in writing by an officer
 *   of Ltx-Credence.  All Rights Reserved.
 \*************************************************************************/
#include "TmuRider.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"

#include "registers/QTMP.h" // Register defines.

using namespace LTXC;
using Xseries::TmuRider;

namespace {
    const Core::InstrumentId _simId("LTXC","FXTMU_RIDER" "00.AA", "956-1108","00000006");
}

//-----------------------------------------------------------------------------
TmuRider::TmuRider(const Core::InstrumentInfo &iInfo, int id, Core::RegisterBus &rBus):
    InstrumentModule(iInfo, ((id==0)?"TmuA":"TmuB")),
    _index(id),
    _myFpga(iInfo, "Tmu"),
    _myBus(rBus), 
    _i2cMutex(__FILE__),
    _i2cBus(_i2cMutex, (XSeries_QTMP::BIG::QTMP::TUBDEEPRM_0+(id*0x100)), getName()+"_I2C", _myBus),
    _eep(iInfo, getName()+"ID", _i2cBus, 0, 2048),
    _idEep(new Core::EepromSection(_eep, "Id", 0, 256), _simId),
    _temp(_i2cBus, 1)
{
    registerFpga(_myFpga);
    _idEep.registerId(_id);
    iInfo.getInstr().registerEeprom(*new Core::EepromSection(_eep, getName()+"-Scratch", 256, _eep.getSize()));
}

TmuRider::~TmuRider()
{
}

//-------------------------------------------------------------------------
void TmuRider::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
    using namespace Core::TestSupport;
    ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
    using namespace LTXC::XSeries_QTMP::BIG::QTMP;

    rset.insert(RegisterObj(getInstrTypeInfo(), "TMU", 0x0000ffff, RegisterObj::DiagOnly, 
                            _myBus.getRegisterTable().getReg(!_index?TUTEST_0:TUTEST_2), 0, mItr));

    rset.insert(RegisterObj(getInstrTypeInfo(), "TMU", 0x0000ffff, RegisterObj::BasicTest, 
                            _myBus.getRegisterTable().getReg(!_index?TUCH0SSAVG_0:TUCH0SSAVG_2),
                            &_myBus.getRegisterTable().getReg(!_index?TUCH1SSAVG_0:TUCH1SSAVG_2), mItr));
    rset.insert(RegisterObj(getInstrTypeInfo(), "TMU", 0x0000ffff, RegisterObj::BasicTest, 
                            _myBus.getRegisterTable().getReg(!_index?TUCH1SSAVG_0:TUCH1SSAVG_2),
                            &_myBus.getRegisterTable().getReg(!_index?TUCH0SSAVG_0:TUCH0SSAVG_2), mItr));
}

namespace {
    using namespace Core::TestSupport;
    class TmuMemControl : public BaseHydControlReg {
        const RegisterObj _memPort;
        const RegisterObj _memAddr;
        const RegisterObj _blkSize;
        const RegisterObj _hiHalf;
		const RegisterObj *_burstCnt; // Used on Xseries tester.  Built into interface for DMDx.

        ~TmuMemControl() { } // Only deletable by destroy method.

        unsigned int _read32(Core::Register &reg, unsigned int addr) const {
            unsigned int rval(reg.read(addr) & 0x0000ffff);
            rval |= ((_hiHalf.dataRead(reg) << 16) & 0xffff0000);
            return rval;
        }
        void _write32(Core::Register &reg, unsigned int addr, unsigned int data) const {
            _hiHalf.dataWrite(reg, (data & 0xffff0000) >> 16);
            reg.write(addr, data & 0x0000ffff);
        }

    public:
        TmuMemControl(const RegisterObj &port, const RegisterObj &addr, const RegisterObj &bsiz, const RegisterObj &hih, const RegisterObj *bcnt):
            _memPort(port), _memAddr(addr), _blkSize(bsiz), _hiHalf(hih), _burstCnt(bcnt) { }

        unsigned int minAccessSize() const { return 4; } // Block size is 128 bits.
        unsigned int maxMemSize()    const { return 0xffffff; } // 24bit address.
        bool needsControlledWr(bool) const { return true; } // Needs controlled write.
        bool needsControlledRd(bool) const { return true; } // Needs controlled read.

        void initForTest(Core::Register &reg, unsigned int baseAddr, bool) const {
            _write32(reg, _memAddr.getAddr(), (0xc1000000 | (baseAddr & 0x00ffffff))); // set memaddr diagMode
        }

        unsigned int getWordAccessCount(Core::Register&, unsigned int, unsigned int wsize) const { 
            return wsize; 
        }

        void doControlledWr(Core::Register &reg, bool dmaReq, const Cosmos::ConstArrayOfInt &wdat) const { 
            unsigned int baseAddr(_read32(reg, _memAddr.getAddr()) & 0x00fffffc);
            for(int i(0); i < wdat.size(); i+=4) {
                for(int x(0); x < 4; ++x) { // Load 4 transfer registers for 128bits of data.
                    unsigned int data = wdat[i+x]; 
                    _hiHalf.dataWrite(reg, (data & 0x0000ffff)); // Format data so DMA reads matches CPU data format.
                    reg.write(_memPort.getAddr()-6+x, ((data >> 16) & 0x0000ffff));
                }
                // Trigger data write to memory.
                _write32(reg, _memAddr.getAddr()-6, (0x21000000 | ((baseAddr+i) & 0x00ffffff)));
            }
        }
        void doControlledRd(Core::Register &reg, bool dmaReq, Cosmos::ArrayOfInt &rdat) const { 
            if (dmaReq) {
                _write32(reg, _blkSize.getAddr(), ((rdat.size()*2) -1));
                if (_burstCnt) { // For XSeries, include burst count programming for our board.
                    unsigned int wsz((rdat.size()*2)-1);
                    reg.write(_burstCnt->getAddr(),   (wsz & 0xffff0000) >> 16); // Upper
                    reg.write(_burstCnt->getAddr()+1, (wsz & 0x0000ffff));       // Lower
                }
                reg.dmaRead(_memPort.getAddr(), rdat); // Trigger memory read operation				
            }
            else {
                unsigned int baseAddr(_read32(reg, _memAddr.getAddr()) & 0x00fffffc);
                for(int i(0); i < rdat.size(); i+=4) {
                    // Trigger data read from memory.
                    _write32(reg, _memAddr.getAddr()-6, (0x31000000 | ((baseAddr+i) & 0x00ffffff)));
                    for(int x(0); x < 4; ++x) { // Read 4 transfer registers for 128bits of data.
                        unsigned int rval((reg.read(_memPort.getAddr()-6+x) << 16) & 0xffff0000);
                        rval |= (_hiHalf.dataRead(reg) & 0x0000ffff);
                        rdat[i+x] = rval;
                    }
                }
            }
        }

    private: // Disallow copies of any kind.
        TmuMemControl(const TmuMemControl&);
        TmuMemControl &operator=(const TmuMemControl&);
    };
}

void TmuRider::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
    using namespace Core::TestSupport;
    ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
    using namespace LTXC::XSeries_QTMP::BIG::QTMP;

    RegisterObj *bcnt(0);
    if (Core::TesterBusIf().getSystemConfiguratorName() != "PHX") 
        bcnt = new RegisterObj(getInstrTypeInfo(), "TMU", 0x0000ffff, RegisterObj::DoNotTest, 
                               _myBus.getRegisterTable().getReg(QTMU_BD_BCNT_H), 0, mItr);

    RegisterObj dport(getInstrTypeInfo(), "TMU", 0xffffffff, RegisterObj::BasicTest, 
                      _myBus.getRegisterTable().getReg(!_index?TUMEMDATA_0:TUMEMDATA_2), 0, mItr);
    RegisterObj daddr(getInstrTypeInfo(), "TMU", 0xffffffff, RegisterObj::BasicTest, 
                      _myBus.getRegisterTable().getReg(!_index?TUMEMADDR_0:TUMEMADDR_2), 0, mItr);
    RegisterObj bsize(getInstrTypeInfo(), "TMU", 0xffffffff, RegisterObj::BasicTest, 
                      _myBus.getRegisterTable().getReg(!_index?TUMEMBCNT_0:TUMEMBCNT_2), 0, mItr);
    RegisterObj hhalf(getInstrTypeInfo(), "TMU", 0x0000ffff, RegisterObj::BasicTest, 
                      _myBus.getRegisterTable().getReg(QTMU_HIHALF), 0, mItr);
    hset.insert(TestHydrant(getName()+"_MEM", dport, new TmuMemControl(dport, daddr, bsize, hhalf, bcnt)));
}

//-----------------------------------------------------------------------
bool TmuRider::validId(Core::HWContext&)
{
    return doesExist();
}

Core::IdEeprom *TmuRider::findIdEeprom()
{
    if (doesExist()) return &_idEep;
    return 0;
}

Core::Eeprom *TmuRider::findEeprom(const std::string &name, std::string *nameList)
{
    Cosmos::Token tok(name.c_str());
    if (tok == "Id") return &_eep;
    if (nameList && name.empty()) *nameList = "Id";
    return 0; 
}

//-----------------------------------------------------------------------------
namespace { 
    // For huge 32bit access, the HIHALF register must be used.
    // It's not currently transparent.
    unsigned int huge32Rd(Core::Register &reg, int addr, int id) {
        using namespace XSeries_QTMP::BIG::QTMP; // Set to QTMP_BI.
        unsigned int rval = reg.read(addr + (id * 0x100));
        if ((rval & 0xffff0000) == 0) // If bus does not have data, or in upper 32.
            rval |= (reg.read(QTMU_HIHALF) & 0xffff) << 16;
        return rval;
    }
    void huge32Wr(Core::Register &reg, int addr, int id, unsigned int data) {
        using namespace XSeries_QTMP::BIG::QTMP; // Set to QTMP_BI.
        reg.write(QTMU_HIHALF,  (data >> 16) & 0xffff);
        reg.write(addr + (id * 0x100), data); // Write whole value, incase bus handles it.
    }
}

//-----------------------------------------------------------------------
// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
// TODO: read/write tests should be implemented if/when dynamic loading is used
bool TmuRider::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
    bool alive(false);
    if (_state >= Instanciated) {
        Core::Register &reg(hwc.getRegister());
        using namespace XSeries_QTMP::BIG::QTMP; // Set to RiderFpga register namespace.
        reg.setRegisterBus(_myBus);
        unsigned int sav1 = huge32Rd(reg, TUTEST_0, _index);
        huge32Wr(reg, TUTEST_0, _index, 0x12345678); // Try to talk to TMU fpga Huge-space regs.
        unsigned int hwr1 = huge32Rd(reg, TUREV_0, _index);
        unsigned int dbg1 = huge32Rd(reg, TUTEST_0, _index);
        huge32Wr(reg, TUTEST_0, _index, 0xc85be9d1);
        unsigned int hwr2 = huge32Rd(reg, TUREV_0, _index);
        unsigned int dbg2 = huge32Rd(reg, TUTEST_0, _index);
        huge32Wr(reg, TUTEST_0, _index, sav1);
        alive = ((hwr1 == hwr2) &&
                 ((dbg1 & 0xffffffff) == 0x12345678) &&
                 ((dbg2 & 0xffffffff) == 0xc85be9d1));
        alive |= reg.isSimMode();  // Simulator not functional currently.
        if (!alive && (str != 0))
            *str<<std::hex<<"TMU("
                <<sav1<<","
                <<hwr1<<","<<dbg1<<","
                <<hwr2<<","<<dbg2<<") "<<std::dec;
    }
    if (str) *str << getStateString(alive);
    return alive;
}

bool TmuRider::hasTemp(bool hot) const
{
    return doesExist() && hot;
}

double TmuRider::getTemp(Core::HWContext &hwc, bool) const
{
    return _temp.readTemp(hwc);
}

//--------------------------------------------------------------------------
void TmuRider::hwProbe(Core::HWContext &hwc)
{
    if (_state == Instanciated) {
        if (hwc.getResource().empty()) // Parent give use a empty resource if we do not exist.
            _state = NonExistent;
        else 
            _state = Configured;
    }
}

// Finalize the config (occurs 1 time object instance).
// Also sets the FPGA revisions for all FPGAs and CPLDs
void TmuRider::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    if (_state != Configured) return; // Do not redo other than first time.

    Core::Register &reg(hwc.getRegister());
    using namespace XSeries_QTMP::BIG::QTMP; // Set to RiderFpga register namespace.
    reg.setRegisterBus(_myBus);

    reg.read(TUREV_0 + (_index * 0x100));
    unsigned int rval(reg.read(TUREV_0 + (_index * 0x100)));
    if ((rval & 0xfffffff0) == 0xdeadbad0) {
        Cosmos::MicroSecDelay::wait(150000); // Wait 150ms for initial load to settle out.
        reg.read(TUREV_0 + (_index * 0x100));
        rval = reg.read(TUREV_0 + (_index * 0x100));

        if (((rval & 0xfffffff0) == 0xdeadbad0) && (cmode >= Core::InstrumentConfig::Load)) {
            reg.write(QTMU_BDCTRL, (_index ? QTMU_BDCTRL_TBR : QTMU_BDCTRL_TAR)); // Issue our reset.
            reg.read(TUREV_0 + (_index * 0x100));
            for(int x(200); ((--x >= 0) && ((rval & 0xfffffff0) == 0xdeadbad0)); ) {
                Cosmos::MicroSecDelay::wait(25000); // Wait 25ms for test.
                reg.read(TUREV_0 + (_index * 0x100));
                rval = reg.read(TUREV_0 + (_index * 0x100));
            }
        }
    }

    if (isAlive(hwc)) {
        unsigned int designRev(reg.read(TUREV_0 + (_index * 0x100))); // Rev is only 16bits so do direct.
        setFpgaDesignRev(_myFpga, designRev, designRev);

        _temp.init(hwc);  // Init temp sensor;

        _state = IsAlive;
        if (_idEep.updateInstrId(hwc))  // If Id eeprom has error on a Rider Card it is a config err.
            return;
    }
    else if (_state == NeedsFpga)
        return; // Let NeedsFpga state remain if already set.

    _state = ConfigError; // Anything else is a configerror.
}

void TmuRider::instantiateDrivers(Core::InstrumentTypeInfo&)
{
}

//-----------------------------------------------------------------------
// Initalize the ACTM (may occur multiple times after power-on).
void TmuRider::selfInit(Core::HWContext &hwc)
{
    selfReset(hwc);
}

//-----------------------------------------------------------------------
// Reset from any condition.
void TmuRider::selfReset(Core::HWContext &hwc)
{
}

//-----------------------------------------------------------------------
bool TmuRider::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
    return false;
}

//-----------------------------------------------------------------------------
