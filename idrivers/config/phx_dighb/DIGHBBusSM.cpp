/*************************************************************************\
* (c) Copyright 2016-2016 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "DIGHBBusSM.h" // Assure can compile standalone
#include "testerbus/manager/TesterBusIf.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegVerilogSim.h"

#define INSTALL_REGTABLE 1
#include "registers/CPIN_ONLY.h"
#undef INSTALL_REGTABLE

using namespace LTXC;
using Phoenix::DIGHBBusSM;

extern Phoenix::CpiRegBus::SegBusRsrcWriter &phxDighbRsrcWriter(); // To maintian new usagemodel, make default writer.
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Internal private classes for DIGHB register specialization to handle port/resource mapping.
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace {
    // Register tables for the CPIn page0 registers.
    XDB::RegisterTable &seg0Regs() {
        static XDB::RegisterTable *instance = new XDB::RegisterTable("CPIN_Seg0", CPIN_ONLY::SEG0::installRegTable);
        return *instance;
    }
    XDB::RegisterTable &seg1Regs() {
        static XDB::RegisterTable *instance = new XDB::RegisterTable("CPIN_Seg1", CPIN_ONLY::SEG1::installRegTable);
        return *instance;
    }
    XDB::RegisterTable &seg2Regs() {
        static XDB::RegisterTable *instance = new XDB::RegisterTable("CPIN_Seg2", CPIN_ONLY::SEG2::installRegTable);
        return *instance;
    }

    class DIGHBRegBus : public Phoenix::CpiRegBus {
    public:
        DIGHBRegBus(Core::InstrumentInfo const &iInfo, int id, Phoenix::InstrumentPciFabric &pci, XDB::RegisterTable const &regs) :
            CpiRegBus(iInfo, id, pci, regs) {
        }
        virtual ~DIGHBRegBus() {} // Subclassed by Mirror and Verilog simulators

        void setupBusInfo(Cosmos::BitMask const &bmask) {
            Cosmos::BitMask hwMask("0-1");
            hwMask.shift(bmask.first());
            // Setup needs the true Segment HW size to create the PCIe resource modifier added to the mem-mapped register address.
            CpiRegBus::setupBusInfo(hwMask);

            _baseMsk = bmask; // Save/overwrite the _baseMsk with all channel A,B,C,D x2 channel resources
        }

        // Our worker method.  Need to fold A,B,C,D resources to the DigHB-FPGA-SegBus resource value 0,1 or both.
        void setResource(Core::Resource const &rsrc, Core::Register &reg) {
            if (!rsrc.any())
                reg.setRsrcCode(NoopRsrc & _hwMask);
            else if (_baseMsk.isSingle()) // We are a global only select.
                reg.setRsrcCode(0);
            else 
                phxDighbRsrcWriter().setResource(rsrc, reg, *this);
        }

    private: // Disallow copying of any type.
        DIGHBRegBus(DIGHBRegBus const &) = delete;
        DIGHBRegBus &operator=(DIGHBRegBus const &) = delete;
    };

    class DIGHBRegMirror : public Phoenix::CpiRegMirror {
    public:
        DIGHBRegMirror(Core::InstrumentInfo const &iInfo, int id, Phoenix::InstrumentPciFabric &pci, XDB::RegisterTable  const&regs) :
            CpiRegMirror(iInfo, id, pci, regs) {
        }
        ~DIGHBRegMirror() {}

        void setupBusInfo(Cosmos::BitMask const &bmask) {
            Cosmos::BitMask hwMask("0-1");
            hwMask.shift(bmask.first());
            // Setup needs the true Segment HW size to create the PCIe resource modifier added to the mem-mapped register address.
            CpiRegBus::setupBusInfo(hwMask);

            _baseMsk = bmask; // Save/overwrite the _baseMsk with all channel A,B,C,D x2 channel resources
        }

        void setResource(Core::Resource const &rsrc, Core::Register &reg) {
            if (!rsrc.any())
                reg.setRsrcCode(NoopRsrc & _hwMask);
            else if (_baseMsk.isSingle()) // We are a global only select.
                reg.setRsrcCode(0);
            else 
                phxDighbRsrcWriter().setResource(rsrc, reg, *this);
        }    

    private:
        // Disallow copying of any type.
        DIGHBRegMirror(DIGHBRegMirror const &) = delete;
        DIGHBRegMirror &operator=(DIGHBRegMirror const &) = delete;
    };

    //---------------------------------------------------------
    // BusAccess modules:
    //  Real HW module.
    class HwAccess : public Phoenix::CPInativeModule::BusAccess {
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
        DIGHBRegBus        _cpiBus1;
        DIGHBRegBus        _cpiBus2;

        // Disallow copies of any kind.
        HwAccess(HwAccess const &) = delete;
        HwAccess &operator=(HwAccess const &) = delete;
    };
    
    //---------------------------------------------------------
    // Mirror Simulator Module
    class MirAccess : public Phoenix::CPInativeModule::BusAccess {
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
        DIGHBRegMirror        _cpiBus1; // specialized to DigHB port to resource mapping.
        DIGHBRegMirror        _cpiBus2; // specialized to DigHB port to resource mapping.

        // Disallow copies of any kind.
        MirAccess(MirAccess const &) = delete;
        MirAccess &operator=(MirAccess const &) = delete;
    };
    //---------------------------------------------------------
    // Verilog Simulator Module
    class VSimAccess : public Phoenix::CPInativeModule::BusAccess {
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
        Phoenix::VerilogInstrSim::CpiSegment _cpiBus1;
        Phoenix::VerilogInstrSim::CpiSegment _cpiBus2;

        // Disallow copies of any kind.
        VSimAccess(VSimAccess const &) = delete;
        VSimAccess &operator=(VSimAccess const &) = delete;
    };

    Phoenix::CPInativeModule::BusAccess *determineAccess(Core::InstrumentInfo const &iInfo, Phoenix::InstrumentPciFabric &instrPci) {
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

DIGHBBusSM::DIGHBBusSM(Core::InstrumentInfo const &iInfo, Phoenix::InstrumentPciFabric &instrPci) :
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

DIGHBBusSM::~DIGHBBusSM()
{
}

void DIGHBBusSM::finalizeConstruction(Core::JTagDevice *jdev)
{
    if (jdev) _cpiFpga.setJTagDevice(*jdev); // Update our jtag device info.
    _jtagMaster1.configure(); // Then configure JTag (without HW access).
    _jtagMaster2.configure();

    // After all done, establish the Ima EventLink for our slot.
    getPciFabric().registerEventLink(_eventLink);
}

void DIGHBBusSM::validateJTag(Core::HWContext &hwc)
{
    _jtagMaster1.validatePorts(hwc); // Validate jtag chains to allow FPGA setup.
    _jtagMaster2.validatePorts(hwc);
}

void DIGHBBusSM::displayExtra(Core::HWContext &hwc, std::ostream &str, Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
    if (flgs & Core::ConfigDisplay::Extra) {
        _busAccess->instrFabric().displayConfig(str, true, offs);
        _jtagMaster1.displayConfig(hwc, str, flgs, offs);
        _jtagMaster2.displayConfig(hwc, str, flgs, offs);
    }
}













