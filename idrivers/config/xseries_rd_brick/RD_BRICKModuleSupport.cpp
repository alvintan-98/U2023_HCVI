/*************************************************************************\
* (c) Copyright 2019-2021 Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/
#include "RD_BRICKModuleSupport.h" // 1st include to assure can compile standalone.
#include "instrument_generic/jtag/JTagDevice.h"
#include "instrument_generic/testsupport/RegisterObj.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/token/TokenCodeSet.h"

#include "registers/REDDRAGON_BRICK.h"

using namespace LTXC;
using Xseries::RD_ModuleSupport;

namespace {
    const Core::InstrumentId _simId("LTXC","REDDRAGON_MSB", "00", "974-1748", "00000000", "AA");

    int debugFlags(Cosmos::EnvAccess::getInt("UTL_RFConfigDebug",0));
    //--------------------------------------------------------------------------------------------
    //--------------------------------------------------------------------------------------------
    // Use TokenCodeSet to keep track of the different monitor ID's
    // The integer ID has a direct one-to-one mapping with RF_PORT_MONITOR enum values
    using namespace Xseries;
    class MonitorInfo {
        Cosmos::TokenCodeSet _monTSet;
        Cosmos::TokenCode _monCode00;
        Cosmos::TokenCode _monCode01;
        Cosmos::TokenCode _monCode02;
        Cosmos::TokenCode _monCode03;
        Cosmos::TokenCode _monAdcTmp;
        Cosmos::TokenCode _monBrdTmp;

        MonitorInfo():
            _monCode00( "V3p3_Brd",  0x00, _monTSet, "ADC-In0"),
            _monCode01( "V2p5_Brd",  0x01, _monTSet, "ADC-In1"),
            _monCode02( "V1p2Fppa",  0x02, _monTSet, "ADC-In2"),
            _monCode03( "Vdd_Amp",   0x03, _monTSet, "ADC-In3"),
            _monAdcTmp( "Adc_Temp",  0x08, _monTSet, "ADC-InternalTemp"),
            _monBrdTmp( "Brd_Temp",  0x09, _monTSet, "BrdI2c_TempSense" )

        { /* Intentionally left blank */ }

        ~MonitorInfo() { /* Intentionally left blank */ }
    public:
        static const Cosmos::TokenCodeSet &get() {
            static MonitorInfo *self(new MonitorInfo);
            return self->_monTSet;
        }
        static const char *monName(int id) {
            const Cosmos::TokenCode *tcode(get().find(id));
            if (tcode) return tcode->name();
            return "unknown";
        }
    };

    class NoopMsb : public Xseries::RD_ModuleSupport {
      NoopMsb(): Xseries::RD_ModuleSupport(Core::InstrumentInfo::getNullInfo(), Core::RegisterBus::getNullBus(), getNullModIds(), 0) {}
        ~NoopMsb() {}
    public:
		static NoopMsb &get() {
			static NoopMsb *self(new NoopMsb);
			return *self;
		}
    };
    //no op port module
    class NoopPM : public Xseries::RD_PortModuleBoard {
      NoopPM(): Xseries::RD_PortModuleBoard(NoopMsb::get(), Xseries::RF_ModuleSupportBoard::getNullModIds()[0], -1) {}
        ~NoopPM() {}
    public:
		static NoopPM &get() {
			static NoopPM *self(new NoopPM);
			return *self;
		}
    };
    
    //no op mux module
    class NoopMM : public Xseries::RD_MuxModuleBoard {
        NoopMM(): Xseries::RD_MuxModuleBoard(NoopMsb::get(), Xseries::RF_ModuleSupportBoard::getNullModIds()[0], -1) {}
        ~NoopMM() {}
    public:
		static NoopMM &get() {
			static NoopMM *self(new NoopMM);
			return *self;
		}
    };
}

//------------------------------------------------------------------------------------------------
RD_ModuleSupport::RD_ModuleSupport(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rbus, const Xseries::RF_ModuleSupportBoard::ModuleIdTable &tbl, BusSM *bsm):
  Xseries::RF_ModuleSupportBoardV2(iInfo, (bsm ? "RED_DRAGON" : "NullMsb"), rbus),
    _mod0(*this, tbl[0], 0), // MUX A
    _mod1(*this, tbl[1], 1), // PM1
    _mod2(*this, tbl[2], 2), // PM2
    _mod3(*this, tbl[3], 3), // LO MUX
    _mod4(*this, tbl[4], 4), // PM3
    _mod5(*this, tbl[5], 5), // PM4
    _mod6(*this, tbl[6], 6) // MUX B
{
}

RD_ModuleSupport::~RD_ModuleSupport()
{
}

void RD_ModuleSupport::finalizeConstruction()
{
    _mod0.finalizeConstruction();
    _mod1.finalizeConstruction();
    _mod2.finalizeConstruction();
    _mod3.finalizeConstruction();
    _mod4.finalizeConstruction();
    _mod5.finalizeConstruction();
    _mod6.finalizeConstruction();

}
const Xseries::RD_PortModuleBoard &RD_ModuleSupport::getMsbPortModule(int idx) const
{
    switch(idx) {
    case 0: return _mod1; //PM1
    case 1: return _mod2; //PM2
    case 2: return _mod4; //PM3
    case 3: return _mod5; //PM4
    default: return NoopPM::get();
    }
}

const Xseries::RD_MuxModuleBoard &RD_ModuleSupport::getMsbMuxModule(int idx)  const
{
    switch(idx) {
    case 0: return _mod6; //Mux A
    case 1: return _mod0; //Mux B
    case 2: return _mod3; // LO Mux
    default: return NoopMM::get();
    }
}

const Xseries::RF_BrickModuleV2 &RD_ModuleSupport::getMsbModule(int idx) const
{
    switch(idx) {
    case 0: return _mod0;
    case 1: return _mod1;
    case 2: return _mod2;
    case 3: return _mod3;
    case 4: return _mod4;
    case 5: return _mod5;
    case 6: return _mod6;
    default: return NoopMM::get();
    }
}

Xseries::RF_BrickModuleV2 &RD_ModuleSupport::getMsbModule(int idx)
{
    switch(idx) {
    case 0: return _mod0;
    case 1: return _mod1;
    case 2: return _mod2;
    case 3: return _mod3;
    case 4: return _mod4;
    case 5: return _mod5;
    case 6: return _mod6;
    default: return NoopMM::get();
    }
}

bool RD_ModuleSupport::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
    if (str && (_state < Configured)) {
        std::stringstream bstr;
        bool isAlive(getInstrInfo().getInstr().getBus().isAlive(hwc, &bstr));
        if (_state == NeedsFpga) {
            Core::JTagDevice *jdev(getFpgaList()[0]->jTagDevice());
            if (!jdev) *str << "NeedsFPGA: jtag not registered, "<<bstr.str();
            else {
                if (!jdev->isValid()) *str << "NeedsFPGA: jtag cable not connected, "<<bstr.str();
                else if (!jdev->isProgrammed()) *str << "NeedsFPGA: jtag shows fpga not programmed, "<<bstr.str();
            }
        }
        else *str << "RD_MSB status= "<<getStateString(isAlive);
        return isAlive;
    }
    bool isAlive(getInstrInfo().getInstr().getBus().isAlive(hwc, str));
    return isAlive;
}

void RD_ModuleSupport::hwProbe(Core::HWContext &hwc)
{
    using namespace LTXC::REDDRAGON_BRICK::BIG;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getRegBus());

    //First reset FPGA so proper access is acheived.
    reg.write(MSB::BRD_CSR, MSB::BRD_CSR_MSB_FPGA_RST);
    if (!reg.isSimMode())
        reg.waitForTag(reg.getTag(1000)); // Wait 1ms.

    getConfigHelper().readAdc(hwc, -1, 8); // Issue dummy Adc read (ADC_Temp) to assure ADC is initialized.

    if (debugFlags & 2) {
        const char *sep("  ");
        std::stringstream sstr; // Use an independent stream to keep other debug conditions from messing up the output.
        sstr<<" "<<getIndexName()<<":"<<getName()<<":hwProbe";
        for(auto tcode : getMonitorIds().orderTable()) {
            sstr<<sep<<tcode->c_str()<<"="<<readMonitor(hwc,tcode->code());
            sep = ", ";
        }
        std::cout<<sstr.str()<<std::endl;
    }
    // Now that basic FPGA reset is done, probe for modules.
    if (getSlotId() >= 230) { // If manufacturing testBrick, set module1,6 reconfigurable. others not expected.
        getMsbModule(0).setState(RF_BrickModule::NameSimId::NotExpected);
        getMsbModule(1).setState((RF_BrickModule::NameSimId::CfgFlags)(RF_BrickModule::NameSimId::PortMod | RF_BrickModule::NameSimId::Reconfigurable));
        getMsbModule(2).setState(RF_BrickModule::NameSimId::NotExpected);
        getMsbModule(3).setState(RF_BrickModule::NameSimId::NotExpected);
        getMsbModule(4).setState(RF_BrickModule::NameSimId::NotExpected);
        getMsbModule(5).setState(RF_BrickModule::NameSimId::NotExpected);
        getMsbModule(6).setState((RF_BrickModule::NameSimId::CfgFlags)(RF_BrickModule::NameSimId::DistMod | RF_BrickModule::NameSimId::Reconfigurable));
    }
    RF_ModuleSupportBoardV2::hwProbe(hwc);
}

void RD_ModuleSupport::selfInit(Core::HWContext &hwc)
{
    //std::cout << "Reached RD MSB self init!" << std::endl;
    if (!isConfigured()) return;
}

bool RD_ModuleSupport::hasTemp(bool hot) const
{
    return hot; // Only has 1(hot) sensor.
}

double RD_ModuleSupport::getTemp(Core::HWContext &hwc, bool hot) const
{
    return getInstrInfo().getInstr().getBus().getTemp(hwc, hot);
}

const Cosmos::TokenCodeSet &RD_ModuleSupport::getMonitorIds() const
{
    return MonitorInfo::get();
}

double RD_ModuleSupport::readMonitor(Core::HWContext &hwc, int monId) const
{
    // MSB DS1621 temp sensor
    if (monId > 8) 
        return getInstrInfo().getInstr().getBus().getTemp(hwc, true);

    double result(getConfigHelper().readAdcV(hwc, -1, monId)); 
    if (monId == 3) result /= 2;
    
    // ADC_Temp: 1mV/C, 25C = 0.283mv
    // delta from reference 25C
    // same as: result = 25 - ((result * 1e3) - 283);
    if (monId == 8) result = (result * -1000) + 308;

    return result;
}

