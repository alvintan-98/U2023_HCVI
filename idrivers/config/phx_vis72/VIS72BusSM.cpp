/*************************************************************************\
* (c) Copyright 2016-2016 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "VIS72BusSM.h" // Assure can compile standalone
#include "VIS72Globals.h"
#include "testerbus/manager/TesterBusIf.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegVerilogSim.h"

// Include HAWK register definitions.
// Top-level instrument for our type is only place 
//  which should include with INSTALL_REGTABLE set.
#define INSTALL_REGTABLE 1
#include "XDB/Phoenix/derived/registers/PHX_VIS72.h"
#undef INSTALL_REGTABLE
#include "XDB/Phoenix/derived/registers/CPIN_ONLY.h"

using namespace LTXC;
using Phoenix::PMVIxBusSM;
using Phoenix::CPInativeModule;

namespace {
    // Register tables for the entire PMVIx instrument.
    XDB::RegisterTable const &seg0Regs() {
        static XDB::RegisterTable *instance = new XDB::RegisterTable("PMVIxCPI_Seg0", PHX_VIS72::SEG0::installRegTable);
        return *instance;
    }

    XDB::RegisterTable const &seg1Regs() {
        static XDB::RegisterTable *instance = new XDB::RegisterTable("PMVIxCPI_Seg1", PHX_VIS72::SEG1::installRegTable);
        return *instance;
    }

    XDB::RegisterTable const &seg2Regs() {
        static XDB::RegisterTable *instance = new XDB::RegisterTable("PMVIxCPI_Seg2", PHX_VIS72::SEG1::installRegTable);
        return *instance;
    }

    class PMVIxRegBus : public Phoenix::CpiRegBus
    {
    public:
        PMVIxRegBus(Core::InstrumentInfo const &iInfo, int id, Phoenix::InstrumentPciFabric &pci, XDB::RegisterTable const &regs) :
            CpiRegBus(iInfo, id, pci, regs) {
        }

        virtual ~PMVIxRegBus() {} // Subclassed by Mirror and Verilog simulators

        void setupBusInfo(Cosmos::BitMask const &bmask) {
            Phoenix::CpiRegBus::setupBusInfo(bmask);
            if (_baseMsk.isSingle())
                return; // single rsrc at bus boot time

            Cosmos::BitMask bmaskCbit(_baseMsk);
            bmaskCbit.shift(PHX_VIS72::MAX_CHANNELS_PER_BOARD_PMVI); // cbit
            _baseMsk += bmaskCbit; // cbit + vi
        }

        void setResource(Core::Resource const &rsrc, Core::Register &reg) {
            if (!rsrc.any())
                reg.setRsrcCode(NoopRsrc & _hwMask);
            else if (_baseMsk.isSingle()) // We are a global only select.
                reg.setRsrcCode(0);
            else {
                Cosmos::BitMask tmpRsrc(_baseMsk);  // Mask to our resources.
                rsrc.andToMask(tmpRsrc, false); // First access without siteMask.
                if (!tmpRsrc.isSingle())
                    tmpRsrc &= rsrc.getSiteRsrcs(); // Not single, mask to site resources.
                if (tmpRsrc.isSingle()) {
                    int rval(tmpRsrc.first() - getBaseRsrc());
                    rval %= PHX_VIS72::MAX_CHANNELS_PER_BOARD_PMVI; // cbit
                    // std::cout<< getName() <<" HW setResource S "<<(tmpRsrc.first() - getBaseRsrc())<<" -> "<<rval<<std::endl;
                    // std::cout<<"getSiteRsrcs: " << rsrc.getSiteRsrcs() << std::endl;
                    reg.setRsrcCode(rval << RsrcShft);
                }
                else if (rsrc.isEquivalent(Core::ResourceManager::Reference().getAllSystemResourceGroup()))
                    reg.setRsrcCode(AllRsrc & _hwMask); // All rsrcs - hardwired selection.
                else { // We have rsrcMask, write it.
                    using namespace CPIN_ONLY::SEG1::CPIN; // Reset pointer and clear RsrcMask.
                    // combine both cbit & vi rsrcs
                    reg.setRsrcCode(0);
                    reg.write(RSRC_MSK_P, RSRC_MSK_P_CLR | RSRC_MSK_P_ADR_WE);
                    // only 16 hw rsrcs (32 sw rsrcs) so no need to loop
                    Cosmos::BitMask::RawBitVal rmask(tmpRsrc.extract(getBaseRsrc()));
                    Cosmos::BitMask::RawBitVal rmaskcbit(tmpRsrc.extract(getBaseRsrc() + PHX_VIS72::MAX_CHANNELS_PER_BOARD_PMVI));
                    rmask |= rmaskcbit; // vi & cbit
                    rmask &= 0xFFFFFFFFFFL;
                    // std::cout<< getName() <<" HW setResource G "<<std::hex<<(tmpRsrc.extract(getBaseRsrc()))<<" -> "<<rmask<<std::dec<<std::endl;
                    // std::cout<<"getSiteRsrcs: " << rsrc.getSiteRsrcs() << std::endl;
                    reg.write64(RSRC_MSK, rmask);
                    reg.setRsrcCode(RmskRsrc & _hwMask);
                }
            }
        }

    private: // Disallow copying of any type.
        PMVIxRegBus(PMVIxRegBus const &) = delete;
        PMVIxRegBus &operator=(PMVIxRegBus const &) = delete;
    };

    class PMVIxRegMirror : public Phoenix::CpiRegMirror
    {
    public:
        PMVIxRegMirror(Core::InstrumentInfo const &iInfo, int id, Phoenix::InstrumentPciFabric &pci, XDB::RegisterTable  const&regs) :
            CpiRegMirror(iInfo, id, pci, regs) {
        }

        ~PMVIxRegMirror() {}

        void setupBusInfo(Cosmos::BitMask const &bmask) {
            Phoenix::CpiRegMirror::setupBusInfo(bmask);
            if (_baseMsk.isSingle())
                return; // single rsrc at bus boot time

            Cosmos::BitMask bmaskCbit(_baseMsk);
            bmaskCbit.shift(PHX_VIS72::MAX_CHANNELS_PER_BOARD_PMVI); // cbit
            _baseMsk += bmaskCbit; // cbit + vi
        }

        void setResource(Core::Resource const &rsrc, Core::Register &reg) {
            if (!rsrc.any())
                reg.setRsrcCode(NoopRsrc & _hwMask);
            else if (_baseMsk.isSingle()) // We are a global only select.
                reg.setRsrcCode(0);
            else {
                Cosmos::BitMask tmpRsrc(_baseMsk);  // Mask to our resources.
                rsrc.andToMask(tmpRsrc, false); // First access without siteMask.
                if (!tmpRsrc.isSingle())
                    tmpRsrc &= rsrc.getSiteRsrcs(); // Not single, mask to site resources.
                if (tmpRsrc.isSingle()) {
                    int rval(tmpRsrc.first() - getBaseRsrc());
                    rval %= PHX_VIS72::MAX_CHANNELS_PER_BOARD_PMVI; // cbit
                    // std::cout<< getName() <<" SW setResource S "<<(tmpRsrc.first() - getBaseRsrc())<<" -> "<<rval<<std::endl;
                    reg.setRsrcCode(rval << RsrcShft);
                }
                else if (rsrc.isEquivalent(Core::ResourceManager::Reference().getAllSystemResourceGroup()))
                    reg.setRsrcCode(AllRsrc & _hwMask); // All rsrcs - hardwired selection.
                else { // We have rsrcMask, write it.
                    using namespace CPIN_ONLY::SEG1::CPIN; // Reset pointer and clear RsrcMask.
                    // combine both cbit & vi rsrcs
                    reg.setRsrcCode(0);
                    reg.write(RSRC_MSK_P, RSRC_MSK_P_CLR |RSRC_MSK_P_ADR_WE);
                    // only 16 hw rsrcs (32 sw rsrcs) so no need to loop
                    Cosmos::BitMask::RawBitVal rmask(tmpRsrc.extract(getBaseRsrc()));
                    Cosmos::BitMask::RawBitVal rmaskcbit(tmpRsrc.extract(getBaseRsrc() + PHX_VIS72::MAX_CHANNELS_PER_BOARD_PMVI));
                    rmask |= rmaskcbit; // vi & cbit
                    rmask &= 0xFFFFFFFFFFL;
                    // std::cout<< getName() <<" SW setResource G "<<std::hex<<(tmpRsrc.extract(getBaseRsrc()))<<" -> "<<rmask<<std::dec<<std::endl;
                    reg.write64(RSRC_MSK, rmask);
                    reg.setRsrcCode(RmskRsrc & _hwMask);
                }
            }
        }    
    private:
        // Disallow copying of any type.
        PMVIxRegMirror(PMVIxRegMirror const &) = delete;
        PMVIxRegMirror &operator=(PMVIxRegMirror const &) = delete;
    };

    //---------------------------------------------------------
    // BusAccess modules:
    //  Real HW module.
    class HwAccess : public CPInativeModule::BusAccess
    {
    public:
        HwAccess(Core::InstrumentInfo const &iInfo, Phoenix::InstrumentPciFabric &pci) :
            _instrPci(pci),
            _cpiBus0(iInfo,0,_instrPci, seg0Regs()),
            _cpiBus1(iInfo,1,_instrPci, seg1Regs()),
            _cpiBus2(iInfo,2,_instrPci, seg2Regs()) {
            cpiBuses.push_back(&_cpiBus0);
            cpiBuses.push_back(&_cpiBus1);
            cpiBuses.push_back(&_cpiBus2);
        }
        ~HwAccess() {}
        Phoenix::InstrumentPciFabric &instrFabric() { return _instrPci; }

    private:
        Phoenix::InstrumentPciFabric &_instrPci;
        Phoenix::CpiRegBus _cpiBus0;
        PMVIxRegBus _cpiBus1; // specialized to handle VI and CBIT
        PMVIxRegBus _cpiBus2; // specialized to handle VI and CBIT

        // Disallow copies of any kind.
        HwAccess(HwAccess const &) = delete;
        HwAccess &operator=(HwAccess const &) = delete;
    };
    //---------------------------------------------------------
    // Mirror Simulator Module
    class MirAccess : public CPInativeModule::BusAccess
    {
    public:
        MirAccess(Core::InstrumentInfo const &iInfo, Phoenix::InstrumentPciFabric &pci) :
            _instrPci(pci),
            _cpiBus0(iInfo,0,_instrPci, seg0Regs()),
            _cpiBus1(iInfo,1,_instrPci, seg1Regs()),
            _cpiBus2(iInfo,2,_instrPci, seg2Regs()) {
            cpiBuses.push_back(&_cpiBus0);
            cpiBuses.push_back(&_cpiBus1);
            cpiBuses.push_back(&_cpiBus2);
        }
        ~MirAccess() {}
        Phoenix::InstrumentPciFabric &instrFabric() { return _instrPci; }
    private:
        Phoenix::InstrumentPciFabric &_instrPci;
        Phoenix::CpiRegMirror _cpiBus0;
        PMVIxRegMirror _cpiBus1; // specialized to handle VI and CBIT
        PMVIxRegMirror _cpiBus2; // specialized to handle VI and CBIT

        // Disallow copies of any kind.
        MirAccess(MirAccess const &) = delete;
        MirAccess &operator=(MirAccess const &) = delete;
    };
    //---------------------------------------------------------
    // Verilog Simulator Module
    class VSimAccess : public CPInativeModule::BusAccess
    {
    public:
        VSimAccess(Core::InstrumentInfo const &iInfo, Phoenix::InstrumentPciFabric &pci, Cosmos::CapArea::Pointer cap) :
            _simFabric(pci, cap),
            _cpiBus0(_simFabric,0, seg0Regs()),
            _cpiBus1(_simFabric,1, seg1Regs()),
            _cpiBus2(_simFabric,2, seg2Regs()) {
            cpiBuses.push_back(&_cpiBus0);
            cpiBuses.push_back(&_cpiBus1);
            cpiBuses.push_back(&_cpiBus2);
        }
        ~VSimAccess() {}
        Phoenix::InstrumentPciFabric &instrFabric() { return _simFabric; }

    private:
        Phoenix::VerilogInstrSim           _simFabric;
        Phoenix::VerilogInstrSim::CpiSegment _cpiBus0;
        Phoenix::VerilogInstrSim::CpiSegment _cpiBus1; // FIXME Phoenix::VerilogInstrSim::PMVIxSegment _cpiBus1; // specialized to handle VI and CBIT
        Phoenix::VerilogInstrSim::CpiSegment _cpiBus2; // FIXME Phoenix::VerilogInstrSim::PMVIxSegment _cpiBus1; // specialized to handle VI and CBIT

        // Disallow copies of any kind.
        VSimAccess(VSimAccess const &) = delete;
        VSimAccess &operator=(VSimAccess const &) = delete;
    };

    CPInativeModule::BusAccess *determineAccess(Core::InstrumentInfo const &iInfo, Phoenix::InstrumentPciFabric &instrPci) {
        // Finalize the PCI info config at the earliest possible time.
        instrPci.finalizeConfig(iInfo);

        if (!Core::TesterBusIf().isSimMode()) 
            return new HwAccess(iInfo, instrPci);

        Cosmos::CapArea::Pointer _simCap;
        // Check for Verilog Sim request.
        // if requested, get CapConnect.
        if (_simCap.valid())
            return new VSimAccess(iInfo, instrPci, _simCap);

        // Always return a Mirror Access module if nothing else is available.
        return new MirAccess(iInfo, instrPci);
    }
}

PMVIxBusSM::PMVIxBusSM(Core::InstrumentInfo const &iInfo, Phoenix::InstrumentPciFabric &instrPci) :
    CPInativeModule(iInfo, instrPci, "CPIn", determineAccess(iInfo, instrPci)),
    _eventLink(iInfo, instrPci, _segBus0, _segBus1, _segBus2),
    _jtagMaster1(iInfo, "Master1", _serialMutexS1),
    _jtagPort1A(_jtagMaster1, 1, "JTag1_0", _segBus1),
    _jtagPort1B(_jtagMaster1, 2, "JTag1_1", _segBus1),
    _serialMutexS2((iInfo.getName()+"_SerialSeg2").c_str()),
    _jtagMaster2(iInfo, "Master2", _serialMutexS2),
    _jtagPort2A(_jtagMaster2, 1, "JTag2_0", _segBus2),
    _jtagPort2B(_jtagMaster2, 2, "JTag2_1", _segBus2)
{
    registerJTagPort(_jtagPort1A);
    registerJTagPort(_jtagPort1B);
    registerJTagPort(_jtagPort2A);
    registerJTagPort(_jtagPort2B);
}

PMVIxBusSM::~PMVIxBusSM()
{
}

void PMVIxBusSM::finalizeConstruction(Core::JTagDevice *jdev)
{
    if (jdev) _cpiFpga.setJTagDevice(*jdev); // Update our jtag device info.
    _jtagMaster1.configure(); // Then configure JTag (without HW access).
    _jtagMaster2.configure();

    // After all done, establish the Ima EventLink for our slot.
    getPciFabric().registerEventLink(_eventLink);
}

void PMVIxBusSM::validateJTag(Core::HWContext &hwc)
{
    _jtagMaster1.validatePorts(hwc); // Validate jtag chains to allow FPGA setup.
    _jtagMaster2.validatePorts(hwc);
}

void PMVIxBusSM::displayExtra(Core::HWContext &hwc, std::ostream &str, Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
    if (flgs & Core::ConfigDisplay::Extra) {
        _busAccess->instrFabric().displayConfig(str, true, offs);
        _jtagMaster1.displayConfig(hwc, str, flgs, offs);
        _jtagMaster2.displayConfig(hwc, str, flgs, offs);
    }
}
