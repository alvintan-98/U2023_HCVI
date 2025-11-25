/*************************************************************************\
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "at1xCPIqModule.h" // Assure can compile standalone
#include "testerbus/manager/TesterBusIf.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegVerilogSim.h"

// Top-level instrument for our type is only place that should be installing the INSTALL_REGTABLE set.
#define INSTALL_REGTABLE 1
#include "XDB/Phoenix/derived/registers/PHX_AT1x.h"
#undef INSTALL_REGTABLE

using namespace LTXC;
using Phoenix::AT1xCPIqModule;
using Phoenix::CPInativeModule;


// Register tables for the AT1xCPIq only registers.

static const XDB::RegisterTable &seg0Regs()
{
    static XDB::RegisterTable *instance = new XDB::RegisterTable("AT1xBase_Seg0", PHX_AT1x::SEG0::installRegTable);
    return *instance;
}

static const XDB::RegisterTable &seg1Regs()
{
    static XDB::RegisterTable *instance = new XDB::RegisterTable("AT1xBase_Seg1", PHX_AT1x::SEG1::installRegTable);
    return *instance;
}

static const XDB::RegisterTable &seg2Regs()
{
    static XDB::RegisterTable *instance = new XDB::RegisterTable("AT1xBase_Seg2", PHX_AT1x::SEG2::installRegTable);
    return *instance;
}

static const XDB::RegisterTable &seg3Regs()
{
    static XDB::RegisterTable *instance = new XDB::RegisterTable("AT1xBase_Seg3", PHX_AT1x::SEG3::installRegTable);
    return *instance;
}

static const XDB::RegisterTable &seg4Regs()
{
    static XDB::RegisterTable *instance = new XDB::RegisterTable("AT1xBase_Seg4", PHX_AT1x::SEG4::installRegTable);
    return *instance;
}


namespace {
    //---------------------------------------------------------
    // Custom AT1xRegBus to replace Phoenix::CpiRegBus to override setResource() API
    //---------------------------------------------------------
    class AT1xRegBus : public Phoenix::CpiRegBus {
        AT1xRegBus(const AT1xRegBus&);             // Disallow copies of any kind.
        AT1xRegBus &operator=(const AT1xRegBus&);  // Disallow copies of any kind.
    public:
        AT1xRegBus(const Core::InstrumentInfo &iInfo, int id, Phoenix::InstrumentPciFabric& pci, const XDB::RegisterTable& rtbl) : CpiRegBus(iInfo, id, pci,rtbl) { /* Intentionally left blank */ }
        ~AT1xRegBus() { /* Intentionally left blank */ }
        // Finally the one which we need to over-write
        virtual void setResource(const Core::Resource&, Core::Register&);
        virtual void setupBusInfo(const Cosmos::BitMask&);
    };

    //---------------------------------------------------------
    // Custom AT1xCpiRegMirror to replace Phoenix::CpiRegMirror to override setResource() API
    //---------------------------------------------------------
    class AT1xCpiRegMirror : public Phoenix::CpiRegMirror {
        AT1xCpiRegMirror(const AT1xCpiRegMirror&);             // Disallow copies of any kind.
        AT1xCpiRegMirror &operator=(const AT1xCpiRegMirror&);  // Disallow copies of any kind.
    public:
        AT1xCpiRegMirror(const Core::InstrumentInfo &iInfo, int id, Phoenix::InstrumentPciFabric& pci, const XDB::RegisterTable& rtbl) : CpiRegMirror(iInfo, id, pci,rtbl) { /* Intentionally left blank */ }
        ~AT1xCpiRegMirror() { /* Intentionally left blank */ }
        // Finally the one which we need to over-write
        virtual void setResource(const Core::Resource&, Core::Register&);
        virtual void setupBusInfo(const Cosmos::BitMask&);
    };

    //---------------------------------------------------------
    // BusAccess modules:
    //  Real HW module.
    class HwAccess : public CPInativeModule::BusAccess {
        Phoenix::InstrumentPciFabric &_instrPci;
        Phoenix::CpiRegBus _cpiBus0;
        AT1xRegBus _cpiBus1;
        AT1xRegBus _cpiBus2;
        AT1xRegBus _cpiBus3;
        AT1xRegBus _cpiBus4;
    public:
        HwAccess(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &pci) :
            _instrPci(pci),
            _cpiBus0(iInfo,0,_instrPci, seg0Regs()),
            _cpiBus1(iInfo,1,_instrPci, seg1Regs()),
            _cpiBus2(iInfo,2,_instrPci, seg2Regs()),
            _cpiBus3(iInfo,3,_instrPci, seg3Regs()),
            _cpiBus4(iInfo,4,_instrPci, seg4Regs()) {
            cpiBuses.push_back(&_cpiBus0);
            cpiBuses.push_back(&_cpiBus1);
            cpiBuses.push_back(&_cpiBus2);
            cpiBuses.push_back(&_cpiBus3);
            cpiBuses.push_back(&_cpiBus4);
        }
        ~HwAccess() {}
        Phoenix::InstrumentPciFabric &instrFabric() { return _instrPci; }

    private: // Disallow copies of any kind.
        HwAccess(const HwAccess&);
        HwAccess &operator=(const HwAccess&);
    };
    //---------------------------------------------------------
    // Mirror Simulator Module
    class MirAccess : public CPInativeModule::BusAccess {
        Phoenix::InstrumentPciFabric &_instrPci;
        Phoenix::CpiRegMirror _cpiBus0;
        AT1xCpiRegMirror _cpiBus1;
        AT1xCpiRegMirror _cpiBus2;
        AT1xCpiRegMirror _cpiBus3;
        AT1xCpiRegMirror _cpiBus4;
    public:
        MirAccess(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &pci) :
            _instrPci(pci),
            _cpiBus0(iInfo,0,_instrPci, seg0Regs()),
            _cpiBus1(iInfo,1,_instrPci, seg1Regs()),
            _cpiBus2(iInfo,2,_instrPci, seg2Regs()),
            _cpiBus3(iInfo,3,_instrPci, seg3Regs()),
            _cpiBus4(iInfo,4,_instrPci, seg4Regs()) {
            cpiBuses.push_back(&_cpiBus0);
            cpiBuses.push_back(&_cpiBus1);
            cpiBuses.push_back(&_cpiBus2);
            cpiBuses.push_back(&_cpiBus3);
            cpiBuses.push_back(&_cpiBus4);
        }
        ~MirAccess() {}
        Phoenix::InstrumentPciFabric &instrFabric() { return _instrPci; }
    private: // Disallow copies of any kind.
        MirAccess(const MirAccess&);
        MirAccess &operator=(const MirAccess&);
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
            _cpiBus0(_simFabric,0, seg0Regs()),
            _cpiBus1(_simFabric,1, seg1Regs()),
            _cpiBus2(_simFabric,2, seg2Regs()),
            _cpiBus3(_simFabric,3, seg3Regs()),
            _cpiBus4(_simFabric,4, seg4Regs()) {
            cpiBuses.push_back(&_cpiBus0);
            cpiBuses.push_back(&_cpiBus1);
            cpiBuses.push_back(&_cpiBus2);
            cpiBuses.push_back(&_cpiBus3);
            cpiBuses.push_back(&_cpiBus4);
        }
        ~VSimAccess() {}
        Phoenix::InstrumentPciFabric &instrFabric() { return _simFabric; }
    private: // Disallow copies of any kind.
        VSimAccess(const VSimAccess&);
        VSimAccess &operator=(const VSimAccess&);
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
}

AT1xCPIqModule::AT1xCPIqModule(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &instrPci) :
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

AT1xCPIqModule::~AT1xCPIqModule()
{
}

void AT1xCPIqModule::finalizeConstruction(Core::JTagDevice *jdev)
{
    if (jdev) _cpiFpga.setJTagDevice(*jdev); // Update our jtag device info.
    _jtagMaster1.configure(); // Then configure JTag (without HW access).
    _jtagMaster2.configure();
    _jtagMaster3.configure();
    _jtagMaster4.configure();

    // After all done, establish the Ima EventLink for our slot.
    getPciFabric().registerEventLink(_eventLink);
}

void AT1xCPIqModule::validateJTag(Core::HWContext &hwc)
{
    _jtagMaster1.validatePorts(hwc); // Validate jtag chains to allow FPGA setup.
    _jtagMaster2.validatePorts(hwc);
    _jtagMaster3.validatePorts(hwc);
    _jtagMaster4.validatePorts(hwc);
}

void AT1xCPIqModule::displayExtra(Core::HWContext &hwc, std::ostream &str, Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
    if (flgs & Core::ConfigDisplay::Extra) {
        _busAccess->instrFabric().displayConfig(str, true, offs);
        _jtagMaster1.displayConfig(hwc, str, flgs, offs);
        _jtagMaster2.displayConfig(hwc, str, flgs, offs);
        _jtagMaster3.displayConfig(hwc, str, flgs, offs);
        _jtagMaster4.displayConfig(hwc, str, flgs, offs);
    }
}


// ---------------------------------------------------------------------------

// WARNING: Any change here should also be reflected in the Mirror below (AT1xCpiRegMirror::setResource)
void AT1xRegBus::setResource(const Core::Resource &rsrc, Core::Register &reg)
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
            // Grab 64bit chunks with both TX/R channels, the fold
            union {
                unsigned short itbl[4];   // 4 - 16bit values
                unsigned long long whole; // 1 - 64bit value
            } splitter;
            splitter.whole = tmpRsrc.extract(getBaseRsrc()); // Get the 64-bit resource mask per segment (only lower 48 bits are used)
            unsigned int msk(splitter.itbl[0]); // Start with AT_#
            msk |= splitter.itbl[1];            // Overlay AT_#_DIGITAL
            msk |= splitter.itbl[2];            // Overlay AT_#_DC
            if (msk == 0xFFFF) {                // Check if all 16 resources are selected on segment
                reg.setRsrcCode((AllRsrc & _hwMask)); // All rsrcs - hardwired selection.
            }
            else { // We have rsrcMask, write it.
                using namespace PHX_AT1x::SEG1::CPIN; // Reset pointer and clear RsrcMask.
                reg.setRsrcCode(0);
                reg.write(RSRC_MSK_P, RSRC_MSK_P_CLR | RSRC_MSK_P_ADR_WE);
                reg.write(RSRC_MSK, msk);
                reg.setRsrcCode((RmskRsrc & _hwMask));
            }
        }
    }
}

// Overloaded the setupBusInfo() as for regitration of bus, we want to use on 16 HW resources as compared to all 48 (AT_#, AT_#_DIGITAL, AT_#_DC)
// WARNING: Any change here should also be reflected in the Mirror below (AT1xCpiRegMirror::setupBusInfo)
void AT1xRegBus::setupBusInfo(const Cosmos::BitMask &bmask)
{
    Cosmos::BitMask hwMask("0-15");
    hwMask.shift(bmask.first()); 

    // Setup needs the true Segment HW size to create the PCIe resource modifier added to the mem-mapped register address.
    CpiRegBus::setupBusInfo(hwMask);

    _baseMsk = bmask; // Save/overwrite the _baseMsk with all 48 resources
}

// ---------------------------------------------------------------------------

// WARNING: This is exact copy of the AT1xRegBus::setResource() above
void AT1xCpiRegMirror::setResource(const Core::Resource &rsrc, Core::Register &reg)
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
            // Grab 64bit chunks with both TX/R channels, the fold
            union {
                unsigned short itbl[4];   // 4 - 16bit values
                unsigned long long whole; // 1 - 64bit value
            } splitter;
            splitter.whole = tmpRsrc.extract(getBaseRsrc()); // Get the 64-bit resource mask per segment (only lower 48 bits are used)
            unsigned int msk(splitter.itbl[0]); // Start with AT_#
            msk |= splitter.itbl[1];            // Overlay AT_#_DIGITAL
            msk |= splitter.itbl[2];            // Overlay AT_#_DC
            if (msk == 0xFFFF) {                // Check if all 16 resources are selected on segment
                reg.setRsrcCode((AllRsrc & _hwMask)); // All rsrcs - hardwired selection.
            }
            else { // We have rsrcMask, write it.
                using namespace PHX_AT1x::SEG1::CPIN; // Reset pointer and clear RsrcMask.
                reg.setRsrcCode(0);
                reg.write(RSRC_MSK_P, RSRC_MSK_P_CLR | RSRC_MSK_P_ADR_WE);
                reg.write(RSRC_MSK, msk);
                reg.setRsrcCode((RmskRsrc & _hwMask));
            }
        }
    }
}

// Overloaded the setupBusInfo() as for regitration of bus, we want to use on 16 HW resources as compared to all 48 (AT_#, AT_#_DIGITAL, AT_#_DC)
// WARNING: This is exact copy of the AT1xRegBus::setupBusInfo() above
void AT1xCpiRegMirror::setupBusInfo(const Cosmos::BitMask &bmask)
{
    Cosmos::BitMask hwMask("0-15");
    hwMask.shift(bmask.first()); 

    // Setup needs the true Segment HW size to create the PCIe resource modifier added to the mem-mapped register address.
    CpiRegMirror::setupBusInfo(hwMask);

    _baseMsk = bmask; // Save/overwrite the _baseMsk with all 48 resources
}

// ---------------------------------------------------------------------------
