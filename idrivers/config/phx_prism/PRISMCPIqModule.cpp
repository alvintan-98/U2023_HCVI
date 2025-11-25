/*************************************************************************\
* (c) Copyright 2018-2018 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "PRISMCPIqModule.h" // Assure can compile standalone
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegVerilogSim.h"
#include "cosmos/cosmlib/bitmask/BitMask.h"
#include "core/testerbus/manager/TesterBusIf.h"

// Top-level instrument for our type is only place that should be installing the INSTALL_REGTABLE set.
#define INSTALL_REGTABLE 1
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"
#undef INSTALL_REGTABLE

using namespace LTXC;
using PHX_PRISM::PRISMCPIqModule;
using Phoenix::CPInativeModule;

// ---------------------------------------------------------------------------

// Register tables for the PRISMCPIq, PRISMCPLD only registers.

const XDB::RegisterTable &PRISMCPIqModule::seg0Regs()
{
    static XDB::RegisterTable *instance = new XDB::RegisterTable("PRISMBase_Seg0", PHX_PRISM::SEG0::installRegTable);
    return *instance;
}

const XDB::RegisterTable &PRISMCPIqModule::seg1Regs()
{
    static XDB::RegisterTable *instance = new XDB::RegisterTable("PRISMBase_Seg1", PHX_PRISM::SEG1::installRegTable);
    return *instance;
}

const XDB::RegisterTable &PRISMCPIqModule::seg2Regs()
{
    static XDB::RegisterTable *instance = new XDB::RegisterTable("PRISMBase_Seg2", PHX_PRISM::SEG2::installRegTable);
    return *instance;
}

const XDB::RegisterTable &PRISMCPIqModule::seg3Regs()
{
    static XDB::RegisterTable *instance = new XDB::RegisterTable("PRISMBase_Seg3", PHX_PRISM::SEG3::installRegTable);
    return *instance;
}

const XDB::RegisterTable &PRISMCPIqModule::seg4Regs()
{
    static XDB::RegisterTable *instance = new XDB::RegisterTable("PRISMBase_Seg4", PHX_PRISM::SEG4::installRegTable);
    return *instance;
}

const XDB::RegisterTable &PRISMCPIqModule::cpldRegs() {
    static XDB::RegisterTable *instance = new XDB::RegisterTable("PRISMCpld", PHX_PRISM::CPLD::HBDCPLD::installRegTable);
    return *instance;
}

// ---------------------------------------------------------------------------

namespace {
    //------------------------------------------------------------------------------
    // Custom PRISMRegBus to replace Phoenix::CpiRegBus to override setResource() API
    //------------------------------------------------------------------------------
    class PRISMRegBus : public Phoenix::CpiRegBus {
        PRISMRegBus(const PRISMRegBus&) = delete;            // Disallow copies of any kind.
        PRISMRegBus &operator=(const PRISMRegBus&) = delete; // Disallow copies of any kind.

    public:
        PRISMRegBus(const Core::InstrumentInfo &instInfo, int instId, Phoenix::InstrumentPciFabric& pci, const XDB::RegisterTable& rtbl) : CpiRegBus(instInfo, instId, pci, rtbl) { /* Intentionally left blank */ }
        ~PRISMRegBus() { /* Intentionally left blank */ }
        virtual void setResource(const Core::Resource&, Core::Register&);
        virtual void setupBusInfo(const Cosmos::BitMask&);
    };

    //----------------------------------------------------------------------------------------
    // Custom PRISMCpiRegMirror to replace Phoenix::CpiRegMirror to override setResource() API
    //----------------------------------------------------------------------------------------
    class PRISMCpiRegMirror : public Phoenix::CpiRegMirror {
        PRISMCpiRegMirror(const PRISMCpiRegMirror&);             // Disallow copies of any kind.
        PRISMCpiRegMirror &operator=(const PRISMCpiRegMirror&);  // Disallow copies of any kind.
    public:
        PRISMCpiRegMirror(const Core::InstrumentInfo &instInfo, int instId, Phoenix::InstrumentPciFabric& pci, const XDB::RegisterTable& rtbl) : CpiRegMirror(instInfo, instId, pci, rtbl) { /* Intentionally left blank */ }
        ~PRISMCpiRegMirror() { /* Intentionally left blank */ };
        virtual void setResource(const Core::Resource&, Core::Register&);
        virtual void setupBusInfo(const Cosmos::BitMask&);
    };

    //---------------------------------------------------------
    // BusAccess modules:
    //  Real HW module.
    class HwAccess : public CPInativeModule::BusAccess {
        Phoenix::InstrumentPciFabric &_instrPci;
        Phoenix::CpiRegBus _cpiBus0;
        PRISMRegBus _cpiBus1;
        PRISMRegBus _cpiBus2;
        PRISMRegBus _cpiBus3;
        PRISMRegBus _cpiBus4;
    public:
        HwAccess(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &pci) :
            _instrPci(pci),
            _cpiBus0(iInfo,0,_instrPci, PRISMCPIqModule::seg0Regs()),
            _cpiBus1(iInfo,1,_instrPci, PRISMCPIqModule::seg1Regs()),
            _cpiBus2(iInfo,2,_instrPci, PRISMCPIqModule::seg2Regs()),
            _cpiBus3(iInfo,3,_instrPci, PRISMCPIqModule::seg3Regs()),
            _cpiBus4(iInfo,4,_instrPci, PRISMCPIqModule::seg4Regs()) {
            cpiBuses.push_back(&_cpiBus0);
            cpiBuses.push_back(&_cpiBus1);
            cpiBuses.push_back(&_cpiBus2);
            cpiBuses.push_back(&_cpiBus3);
            cpiBuses.push_back(&_cpiBus4);
        }
        ~HwAccess() { /* Intentionally left blank */ }
        Phoenix::InstrumentPciFabric &instrFabric() { return _instrPci; }

    private: // Disallow copies of any kind.
        HwAccess(const HwAccess&) = delete;
        HwAccess &operator=(const HwAccess&) = delete;
    };
    //---------------------------------------------------------
    // Mirror Simulator Module
    class MirAccess : public CPInativeModule::BusAccess {
        Phoenix::InstrumentPciFabric &_instrPci;
        Phoenix::CpiRegMirror _cpiBus0;
        PRISMCpiRegMirror _cpiBus1;
        PRISMCpiRegMirror _cpiBus2;
        PRISMCpiRegMirror _cpiBus3;
        PRISMCpiRegMirror _cpiBus4;
    public:
        MirAccess(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &pci) :
            _instrPci(pci),
            _cpiBus0(iInfo,0,_instrPci, PRISMCPIqModule::seg0Regs()),
            _cpiBus1(iInfo,1,_instrPci, PRISMCPIqModule::seg1Regs()),
            _cpiBus2(iInfo,2,_instrPci, PRISMCPIqModule::seg2Regs()),
            _cpiBus3(iInfo,3,_instrPci, PRISMCPIqModule::seg3Regs()),
            _cpiBus4(iInfo,4,_instrPci, PRISMCPIqModule::seg4Regs()) {
            cpiBuses.push_back(&_cpiBus0);
            cpiBuses.push_back(&_cpiBus1);
            cpiBuses.push_back(&_cpiBus2);
            cpiBuses.push_back(&_cpiBus3);
            cpiBuses.push_back(&_cpiBus4);
        }
        ~MirAccess() { /* Intentionally left blank */ }
        Phoenix::InstrumentPciFabric &instrFabric() { return _instrPci; }
    private: // Disallow copies of any kind.
        MirAccess(const MirAccess&) = delete;
        MirAccess &operator=(const MirAccess&) = delete;
    };
    //---------------------------------------------------------
    // Verilog Simulator Module
    class VSimAccess : public CPInativeModule::BusAccess {
        Phoenix::VerilogInstrSim           _simFabric;
        Phoenix::VerilogInstrSim::CpiSegment _cpiBus0;
        Phoenix::VerilogInstrSim::CpiSegment _cpiBus1;
        Phoenix::VerilogInstrSim::CpiSegment _cpiBus2;
        Phoenix::VerilogInstrSim::CpiSegment _cpiBus3;
        Phoenix::VerilogInstrSim::CpiSegment _cpiBus4;
    public:
        VSimAccess(const Core::InstrumentInfo &iInfo,
                   Phoenix::InstrumentPciFabric &pci,
                   Cosmos::CapArea::Pointer cap) :
            _simFabric(pci, cap),
            _cpiBus0(_simFabric,0, PRISMCPIqModule::seg0Regs()),
            _cpiBus1(_simFabric,1, PRISMCPIqModule::seg1Regs()),
            _cpiBus2(_simFabric,2, PRISMCPIqModule::seg2Regs()),
            _cpiBus3(_simFabric,3, PRISMCPIqModule::seg3Regs()),
            _cpiBus4(_simFabric,4, PRISMCPIqModule::seg4Regs()) {
            cpiBuses.push_back(&_cpiBus0);
            cpiBuses.push_back(&_cpiBus1);
            cpiBuses.push_back(&_cpiBus2);
            cpiBuses.push_back(&_cpiBus3);
            cpiBuses.push_back(&_cpiBus4);
        }
        ~VSimAccess() { /* Intentionally left blank */ }
        Phoenix::InstrumentPciFabric &instrFabric() { return _simFabric; }
    private: // Disallow copies of any kind.
        VSimAccess(const VSimAccess&) = delete;
        VSimAccess &operator=(const VSimAccess&) = delete;
    };

    CPInativeModule::BusAccess *determineAccess(Core::InstrumentInfo const &iInfo,
                                                Phoenix::InstrumentPciFabric &instrPci) {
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

} // end anonymous namespace

// ---------------------------------------------------------------------------

PRISMCPIqModule::PRISMCPIqModule(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &instrPci) :
    CPInativeModule(iInfo, instrPci, "CPIq", determineAccess(iInfo, instrPci)),
    _eventLink(iInfo, instrPci, _segBus0, _segBus1, _segBus2, _segBus3, _segBus4),
    _jtagMaster1(iInfo, "Master1", _serialMutexS1),
    _jtagPort1A(_jtagMaster1, 1, "JTag1_0", _segBus1),
    _jtagPort1B(_jtagMaster1, 2, "JTag1_1", _segBus1),
    _serialMutexS2((iInfo.getName()+"_SerialSeg2").c_str()),
    _jtagMaster2(iInfo, "Master2", _serialMutexS2),
    _jtagPort2A(_jtagMaster2, 1, "JTag2_0", _segBus2),
    _jtagPort2B(_jtagMaster2, 2, "JTag2_1", _segBus2),
    _serialMutexS3((iInfo.getName()+"_SerialSeg3").c_str()),
    _jtagMaster3(iInfo, "Master3", _serialMutexS3),
    _jtagPort3A(_jtagMaster3, 1, "JTag3_0", _segBus3),
    _jtagPort3B(_jtagMaster3, 2, "JTag3_1", _segBus3),
    _serialMutexS4((iInfo.getName()+"_SerialSeg4").c_str()),
    _jtagMaster4(iInfo, "Master4", _serialMutexS4),
    _jtagPort4A(_jtagMaster4, 1, "JTag4_0", _segBus4),
    _jtagPort4B(_jtagMaster4, 2, "JTag4_1", _segBus4)
{
    registerJTagPort(_jtagPort1A);
    registerJTagPort(_jtagPort1B);
    registerJTagPort(_jtagPort2A);
    registerJTagPort(_jtagPort2B);
    registerJTagPort(_jtagPort3A);
    registerJTagPort(_jtagPort3B);
    registerJTagPort(_jtagPort4A);
    registerJTagPort(_jtagPort4B);
}

PRISMCPIqModule::~PRISMCPIqModule()
{ /* Intentionally left blank */ }

void PRISMCPIqModule::finalizeConstruction(Core::JTagDevice *jdev)
{
    if (jdev) _cpiFpga.setJTagDevice(*jdev); // Update our jtag device info.
    _jtagMaster1.configure(); // Then configure JTag (without HW access).
    _jtagMaster2.configure();
    _jtagMaster3.configure();
    _jtagMaster4.configure();

    // After all done, establish the Ima EventLink for our slot.
    getPciFabric().registerEventLink(_eventLink);
}

void PRISMCPIqModule::validateJTag(Core::HWContext &hwc)
{
    _jtagMaster1.validatePorts(hwc); // Validate jtag chains to allow FPGA setup.
    _jtagMaster2.validatePorts(hwc);
    _jtagMaster3.validatePorts(hwc);
    _jtagMaster4.validatePorts(hwc);
}

void PRISMCPIqModule::displayExtra(Core::HWContext &hwc, std::ostream &str, Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
    if (flgs & Core::ConfigDisplay::Extra) {
        _busAccess->instrFabric().displayConfig(str, true, offs);
        _jtagMaster1.displayConfig(hwc, str, flgs, offs);
        _jtagMaster2.displayConfig(hwc, str, flgs, offs);
        _jtagMaster3.displayConfig(hwc, str, flgs, offs);
        _jtagMaster4.displayConfig(hwc, str, flgs, offs);
    }
}

// ------------------------------------------------------------------------------------------------------

// WARNING: Any change here should also be reflected in the Mirror below (PRISMCpiRegMirror::setResource)
void PRISMRegBus::setResource(const Core::Resource &rsrc, Core::Register &reg)
{
    if (!rsrc.any())
        reg.setRsrcCode((NoopRsrc & _hwMask));
    else {
        Cosmos::BitMask tmpRsrc(_baseMsk);      // Mask to our resources.
        rsrc.andToMask(tmpRsrc, false); // First access without siteMask.
        if (!tmpRsrc.isSingle())
            tmpRsrc &= rsrc.getSiteRsrcs(); // Not single, mask to site resources.

        if (tmpRsrc.isSingle()) { // Directly use individual resource, siteless or sited.
            int rval((tmpRsrc.first() - getBaseRsrc()) % 16);
            reg.setRsrcCode(rval << RsrcShft);
        }
        else if (!tmpRsrc.any())
            reg.setRsrcCode((NoopRsrc & _hwMask)); // Nothing selected, use noop resource.
        else {
            // Grab 64bit chunks with both channels, then fold
            union {
                unsigned short itbl[4];   // 4 - 16bit values
                unsigned long long whole; // 1 - 64bit value
            } splitter;
            splitter.whole = tmpRsrc.extract(getBaseRsrc()); // Get the 64-bit resource mask per segment
            unsigned int msk(splitter.itbl[0]);          // Start with DSP
            msk |= splitter.itbl[1];                     // Overlay ALT
            unsigned short vcmResMask(splitter.itbl[2]); // Overlay VCM1/2 resources as VCM1 resources
            if (vcmResMask) {
                msk |= vcmResMask & 0x1111;              // Add VCM1 resources
                msk |= (vcmResMask >> 0x1) & 0x1111;     // Shift VCM2 resources to VCM1 location and add
            }
            msk |= splitter.itbl[3];                     // Overlay VCM_ALT
            if (msk == 0xFFFF) {                         // Check if all 16 resources are selected on segment
                reg.setRsrcCode((AllRsrc & _hwMask)); // All rsrcs - hardwired selection.
            }
            else { // We have rsrcMask, write it.
                using namespace PHX_PRISM::SEG1::CPIN; // Reset pointer and clear RsrcMask.
                reg.setRsrcCode(0);
                reg.write(RSRC_MSK_P, RSRC_MSK_P_CLR | RSRC_MSK_P_ADR_WE);
                reg.write(RSRC_MSK, msk);
                reg.setRsrcCode((RmskRsrc & _hwMask));
            }
        }
    }
}

// Overloaded the setupBusInfo() as for registration of bus, we want to use on 16 HW resources as compared to all 64
// (DSP, ALT, VCM, VCM_ALT)
// WARNING: Any change here should also be reflected in the Mirror below (PRISMCpiRegMirror::setupBusInfo)
void PRISMRegBus::setupBusInfo(const Cosmos::BitMask &bmask)
{
    Cosmos::BitMask hwMask("0-15");
    hwMask.shift(bmask.first());

    // Setup needs the true Segment HW size to create the PCIe resource modifier added to the mem-mapped register address.
    CpiRegBus::setupBusInfo(hwMask);

    _baseMsk = bmask; // Save/overwrite the _baseMsk with all 64 resources
}

// ---------------------------------------------------------------------------

// WARNING: This is an exact copy of the PRISMRegBus::setResource() above
void PRISMCpiRegMirror::setResource(const Core::Resource &rsrc, Core::Register &reg)
{
    if (!rsrc.any())
        reg.setRsrcCode((NoopRsrc & _hwMask));
    else {
        Cosmos::BitMask tmpRsrc(_baseMsk);      // Mask to our resources.
        rsrc.andToMask(tmpRsrc, false); // First access without siteMask.
        if (!tmpRsrc.isSingle())
            tmpRsrc &= rsrc.getSiteRsrcs(); // Not single, mask to site resources.

        if (tmpRsrc.isSingle()) { // Directly use individual resource, siteless or sited.
            int rval((tmpRsrc.first() - getBaseRsrc()) % 16);
            reg.setRsrcCode(rval << RsrcShft);
        }
        else if (!tmpRsrc.any())
            reg.setRsrcCode((NoopRsrc & _hwMask)); // Nothing selected, use noop resource.
        else {
            // Grab 64bit chunks with both channels, then fold
            union {
                unsigned short itbl[4];   // 4 - 16bit values
                unsigned long long whole; // 1 - 64bit value
            } splitter;
            splitter.whole = tmpRsrc.extract(getBaseRsrc()); // Get the 64-bit resource mask per segment
            unsigned int msk(splitter.itbl[0]);          // Start with DSP
            msk |= splitter.itbl[1];                     // Overlay ALT
            unsigned short vcmResMask(splitter.itbl[2]); // Overlay VCM1/2 resources as VCM1 resources
            if (vcmResMask) {
                msk |= vcmResMask & 0x1111;              // Add VCM1 resources
                msk |= (vcmResMask >> 0x1) & 0x1111;     // Shift VCM2 resources to VCM1 location and add
            }
            msk |= splitter.itbl[3];                     // Overlay VCM_ALT
            if (msk == 0xFFFF) {                         // Check if all 16 resources are selected on segment
                reg.setRsrcCode((AllRsrc & _hwMask)); // All rsrcs - hardwired selection.
            }
            else { // We have rsrcMask, write it.
                using namespace PHX_PRISM::SEG1::CPIN; // Reset pointer and clear RsrcMask.
                reg.setRsrcCode(0);
                reg.write(RSRC_MSK_P, RSRC_MSK_P_CLR | RSRC_MSK_P_ADR_WE);
                reg.write(RSRC_MSK, msk);
                reg.setRsrcCode((RmskRsrc & _hwMask));
            }
        }
    }
}

// Overloaded the setupBusInfo() as for registration of bus, we want to use on 16 HW resources as compared to all 64
// (DSP, ALT, VCM, VCM_ALT)
// WARNING: This is an exact copy of the PRISMRegBus::setupBusInfo() above
void PRISMCpiRegMirror::setupBusInfo(const Cosmos::BitMask &bmask)
{
    Cosmos::BitMask hwMask("0-15");
    hwMask.shift(bmask.first());

    // Setup needs the true Segment HW size to create the PCIe resource modifier added to the mem-mapped register address.
    CpiRegMirror::setupBusInfo(hwMask);

    _baseMsk = bmask; // Save/overwrite the _baseMsk with all 64 resources
}

// ---------------------------------------------------------------------------
