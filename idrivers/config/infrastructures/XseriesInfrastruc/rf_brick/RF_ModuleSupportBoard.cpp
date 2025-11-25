/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "RF_ModuleSupportBoard.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"

#include "registers/RF32Brick.h" // For generic module registers.

using namespace LTXC;
using Xseries::RF_ModuleSupportBoard;
using Xseries::RF_ModuleSupportBoardV2;

//-----------------------------------------------------------------------------
namespace {
	class NoopConfigHelper : public RF_ModuleSupportBoardV2::ConfigHelper {
		NoopConfigHelper():ConfigHelper(0) {}
		virtual ~NoopConfigHelper() {}
	public:
		unsigned int readFpgaRev(Core::HWContext&) { return 0; }
		unsigned int readAdc(Core::HWContext&, int, int) { return -1; }
		void enableDataBusClock(Core::HWContext&, bool) { }
		static NoopConfigHelper &get() {
			static NoopConfigHelper *self(new NoopConfigHelper);
			return *self;
		}
	};

	class NoopSbcControl : public RF_ModuleSupportBoard::SBC_Control {
		NoopSbcControl():SBC_Control(Core::InstrumentInfo::getNullInfo()) {}
		virtual ~NoopSbcControl() {}
	public:
		bool isSupportedSlot(int) const { return false; }
		void enableDataBusClock(Core::HWContext&, bool) { }
		unsigned doDummyRead(Core::HWContext&) { return 0; }
		static NoopSbcControl &get() {
			static NoopSbcControl *self(new NoopSbcControl);
			return *self;
		}
	};

    class NullModuleIds {
        Xseries::RF_ModuleSupportBoard::ModuleIdTable tbl; 
        NullModuleIds() {
            using Xseries::RF_BrickModule;
            tbl[0].i2cName="Null0";     tbl[0].modState= Xseries::RF_BrickModule::NameSimId::NotExpected;
            tbl[1].i2cName="Null1";     tbl[1].modState= Xseries::RF_BrickModule::NameSimId::NotExpected;
            tbl[2].i2cName="Null2";     tbl[2].modState= Xseries::RF_BrickModule::NameSimId::NotExpected;
            tbl[3].i2cName="Null3";     tbl[3].modState= Xseries::RF_BrickModule::NameSimId::NotExpected;
            tbl[4].i2cName="Null4";     tbl[4].modState= Xseries::RF_BrickModule::NameSimId::NotExpected;
            tbl[5].i2cName="Null5";     tbl[5].modState= Xseries::RF_BrickModule::NameSimId::NotExpected;
            tbl[6].i2cName="Null6";     tbl[6].modState= Xseries::RF_BrickModule::NameSimId::NotExpected;
            tbl[7].i2cName="Null7";     tbl[7].modState= Xseries::RF_BrickModule::NameSimId::NotExpected;
        }
        ~NullModuleIds() {
        }

    public: 
        static Xseries::RF_ModuleSupportBoard::ModuleIdTable &get() {
            static NullModuleIds *self(new NullModuleIds);
            return self->tbl;
        }
    };
}

const RF_ModuleSupportBoard::ModuleIdTable &RF_ModuleSupportBoard::getNullModIds()
{
    return NullModuleIds::get();
}

//-----------------------------------------------------------------------------
RF_ModuleSupportBoard::RF_ModuleSupportBoard(const Core::InstrumentInfo &iInfo, const std::string &name, Core::RegisterBus &rBus,
                                             const RF_ModuleSupportBoard::ModuleIdTable &modTbl):
	InstrumentModule(iInfo, name),
	_BI_Fpga(iInfo, getName()+"_BI"),
	_myBus(rBus), 
	_i2cMutex(__FILE__),
    _mod0(iInfo, modTbl[0], 0, _i2cMutex, _myBus),
    _mod1(iInfo, modTbl[1], 1, _i2cMutex, _myBus),
    _mod2(iInfo, modTbl[2], 2, _i2cMutex, _myBus),
    _mod3(iInfo, modTbl[3], 3, _i2cMutex, _myBus),
    _mod4(iInfo, modTbl[4], 4, _i2cMutex, _myBus),
    _mod5(iInfo, modTbl[5], 5, _i2cMutex, _myBus),
    _mod6(iInfo, modTbl[6], 6, _i2cMutex, _myBus),
    _mod7(iInfo, modTbl[7], 7, _i2cMutex, _myBus),
	_configHelper(&NoopConfigHelper::get()) // Assure always a valid pointer.
{
	registerFpga(_BI_Fpga);
}

RF_ModuleSupportBoard::~RF_ModuleSupportBoard()
{
}

void RF_ModuleSupportBoard::finalizeConstruction()
{
    getMsbModule(0).finalizeConstruction();
    getMsbModule(1).finalizeConstruction();
    getMsbModule(2).finalizeConstruction();
    getMsbModule(3).finalizeConstruction();
    getMsbModule(4).finalizeConstruction();
    getMsbModule(5).finalizeConstruction();
    getMsbModule(6).finalizeConstruction();
    getMsbModule(7).finalizeConstruction();
}

void RF_ModuleSupportBoard::assignJtagDevice(Core::JTagDevice &dev)
{
    if (!_BI_Fpga.jTagDevice()) // Only register if not already defined.
        _BI_Fpga.setJTagDevice(dev);
}

void RF_ModuleSupportBoard::constructJtagChain(Core::JTagPort &chain, int devId)
{
    if (devId <= 0) devId = 1;
    if (!_BI_Fpga.jTagDevice()) // Only register if not already defined.
        _BI_Fpga.setJTagDevice(*new Core::JTagDevice(chain, "RF_BI", devId, Core::JTagDevice::getControl("EP3C10")));
}

Xseries::RF_BrickModule &RF_ModuleSupportBoard::getBrickModule(int id)
{
    switch (id) {
    case 0: return _mod0;
    case 1: return _mod1;
    case 2: return _mod2;
    case 3: return _mod3;
    case 4: return _mod4;
    case 5: return _mod5;
    case 6: return _mod6;
    default: return _mod7;
    }
}

//-----------------------------------------------------------------------------
void RF_ModuleSupportBoard::hwProbe(Core::HWContext &hwc) 
{
	getConfigHelper().checkPower(hwc); // Assure power is applied before trying to read modules.
    getMsbModule(0).hwProbe(hwc);
    getMsbModule(1).hwProbe(hwc);
    getMsbModule(2).hwProbe(hwc);
    getMsbModule(3).hwProbe(hwc);
    getMsbModule(4).hwProbe(hwc);
    getMsbModule(5).hwProbe(hwc);
    getMsbModule(6).hwProbe(hwc);
    getMsbModule(7).hwProbe(hwc);
}

//-----------------------------------------------------------------------
// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
// TODO: read/write tests should be implemented if/when dynamic loading is used
bool RF_ModuleSupportBoard::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
    if (str && (_state < Configured)) {
        std::stringstream bstr;
        bool isAlive(getInstrInfo().getInstr().getBus().isAlive(hwc, &bstr));
        if (_state == NeedsFpga) {
            Core::JTagDevice *jdev(_BI_Fpga.jTagDevice());
            if (!jdev) *str << "NeedsFPGA: jtag not registered, "<<bstr.str();
            else {
                if (!jdev->isValid()) *str << "NeedsFPGA: jtag cable not connected, "<<bstr.str();
                else if (!jdev->isProgrammed()) *str << "NeedsFPGA: jtag shows fpga not programmed, "<<bstr.str();
            }
        }
        else *str << "MSBMod status= "<<getStateString(isAlive);
        return isAlive;
    }
	bool alive(true);
	alive |= hwc.isSimMode();
	if (str) *str << getStateString(alive);
	return alive;
}

void RF_ModuleSupportBoard::enableDataBusClock(Core::HWContext &hwc, bool on1_Off0)
{
	getConfigHelper().enableDataBusClock(hwc, on1_Off0);
}

//-----------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
// Also sets the FPGA revisions for all FPGAs and CPLDs
void RF_ModuleSupportBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	if (isAlive(hwc)) {
		unsigned int designRev = getConfigHelper().readFpgaRev(hwc);
        if (hwc.isSimMode()) designRev = _BI_Fpga.expectDesignRev();
		setFpgaDesignRev(_BI_Fpga, designRev, designRev);
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

//-----------------------------------------------------------------------
void RF_ModuleSupportBoard::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	getConfigHelper().addTestRegisters(rset);
}

bool RF_ModuleSupportBoard::checkAndClearStatus(Core::TesterBus::ErrorStatus &stat)
{
	return getConfigHelper().checkAndClearStatus(stat);
}

void RF_ModuleSupportBoard::selfReset(Core::HWContext &hwc)
{
	getConfigHelper().selfReset(hwc);
}

double RF_ModuleSupportBoard::readMonitor(Core::HWContext &hwc, int monId) const 
{
	return getConfigHelper().readMonitor(hwc, -1, monId); // MSB module index is -1.
}

const Cosmos::TokenCodeSet &RF_ModuleSupportBoard::getMonitorIds() const
{
    return Cosmos::TokenCodeSet::emptySet();
}

double RF_ModuleSupportBoard::readMonitor(Core::HWContext &hwc, const Cosmos::Token &tok)
{
    const Cosmos::TokenCode *tcode(getMonitorIds().find(tok));
    if (tcode) 
        return readMonitor(hwc, tcode->code());

    return -1e23;
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------------
RF_ModuleSupportBoardV2::RF_ModuleSupportBoardV2(const Core::InstrumentInfo &iInfo, const std::string &name, Core::RegisterBus &rBus):
    RF_ModuleSupportBoard(iInfo, name, rBus), _modTable(0)
{
}
	
RF_ModuleSupportBoardV2::~RF_ModuleSupportBoardV2()
{
    if (_modTable) delete _modTable;
}

void RF_ModuleSupportBoardV2::finalizeConstruction(RF_ModuleSupportBoardV2::ModTable *mTbl)
{
    if (!mTbl) return;
    _modTable = mTbl;
    _modTable->getModule(0).finalizeConstruction();
    _modTable->getModule(1).finalizeConstruction();
    _modTable->getModule(2).finalizeConstruction();
    _modTable->getModule(3).finalizeConstruction();
    _modTable->getModule(4).finalizeConstruction();
    _modTable->getModule(5).finalizeConstruction();
    _modTable->getModule(6).finalizeConstruction();
    _modTable->getModule(7).finalizeConstruction();
}

Xseries::RF_BrickModule &RF_ModuleSupportBoardV2::getMsbModule(int id)
{
    if (_modTable) return _modTable->getModule(id);
    // Should never happen but crash protect.
    static Xseries::RF_BrickModuleV2 *tmpMod(new Xseries::RF_BrickModuleV2(*this, NullModuleIds::get()[0], 0));
    return *tmpMod;
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
namespace {
    class V2ModTable : public RF_ModuleSupportBoardV2::ModTable {
        Xseries::RF_BrickModuleV2 _mod0;
        Xseries::RF_BrickModuleV2 _mod1;
        Xseries::RF_BrickModuleV2 _mod2;
        Xseries::RF_BrickModuleV2 _mod3;
        Xseries::RF_BrickModuleV2 _mod4;
        Xseries::RF_BrickModuleV2 _mod5;
        Xseries::RF_BrickModuleV2 _mod6;
        Xseries::RF_BrickModuleV2 _mod7; // Not typically used.
    public:
        V2ModTable(RF_ModuleSupportBoardV2 &par, const RF_ModuleSupportBoard::ModuleIdTable &modTbl):
            _mod0(par, modTbl[0], 0),
            _mod1(par, modTbl[1], 1),
            _mod2(par, modTbl[2], 2),
            _mod3(par, modTbl[3], 3),
            _mod4(par, modTbl[4], 4),
            _mod5(par, modTbl[5], 5),
            _mod6(par, modTbl[6], 6),
            _mod7(par, modTbl[7], 7) { }
        ~V2ModTable() { }

        Xseries::RF_BrickModuleV2 &getModule(int id) {
            switch (id) {
            case 0: return _mod0;
            case 1: return _mod1;
            case 2: return _mod2;
            case 3: return _mod3;
            case 4: return _mod4;
            case 5: return _mod5;
            case 6: return _mod6;
            default: return _mod7;
            }
        }
    };

	class SbcClockTable {
		std::vector<RF_ModuleSupportBoard::SBC_Control*> _controllers;
		SbcClockTable() {}
		~SbcClockTable() {}
	public:
		static SbcClockTable &get() {
			static SbcClockTable *self(new SbcClockTable); // Compiler assures one time instantiation.
			return *self;
		}
		void registerController(RF_ModuleSupportBoard::SBC_Control *obj) {
			if (obj) 
				_controllers.push_back(obj);
		}
		RF_ModuleSupportBoard::SBC_Control *findController(int slotId) {
            for(unsigned int i(0); i < _controllers.size(); ++i) 
                if (_controllers[i]->isSupportedSlot(slotId)) {
                    return _controllers[i];
                }
			return 0;
		}

		SbcClockTable(const SbcClockTable&);
		SbcClockTable &operator=(const SbcClockTable&);
	};
	class NoopMsbBoardV2 : public RF_ModuleSupportBoardV2 {
        NoopMsbBoardV2():
            RF_ModuleSupportBoardV2(Core::InstrumentInfo::getNullInfo(), "NullMsbBoard", Core::RegisterBus::getNullBus()) {}
        virtual ~NoopMsbBoardV2() {}
    public:
		static NoopMsbBoardV2 &get() {
			static NoopMsbBoardV2 *self(new NoopMsbBoardV2);
			return *self;
		}
    };
}

//-----------------------------------------------------------------------
RF_ModuleSupportBoard::SBC_Control::SBC_Control(const Core::InstrumentInfo &i):
	_iInfo(i)
{
	SbcClockTable::get().registerController(this);
}

RF_ModuleSupportBoard::SBC_Control *RF_ModuleSupportBoard::SBC_Control::findController(int msbSlot)
{
    return SbcClockTable::get().findController(msbSlot);
}

//-----------------------------------------------------------------------
RF_ModuleSupportBoard::ConfigHelper::ConfigHelper(RF_ModuleSupportBoard *p):
	_parent(p), _sbcControl(0)
{
	if (_parent != 0) {
		_parent->_configHelper = this;
        _sbcControl = SbcClockTable::get().findController(_parent->getSlotId());
	}
}

RF_ModuleSupportBoard::SBC_Control &RF_ModuleSupportBoard::ConfigHelper::getSbcControl()
{
	if (!_sbcControl && _parent != 0)
        _sbcControl = SbcClockTable::get().findController(_parent->getSlotId());

    if (!_sbcControl) return NoopSbcControl::get();
    return *_sbcControl;
}

void RF_ModuleSupportBoard::ConfigHelper::enableDataBusClock(Core::HWContext &hwc, bool on1_Off0)
{
    getSbcControl().enableDataBusClock(hwc, on1_Off0);
}

Core::RegisterBus &RF_ModuleSupportBoard::ConfigHelper::getRegBus()
{
	if (_parent != 0) return _parent->getRegBus();
	return Core::RegisterBus::getNullBus();
}

RF_ModuleSupportBoard &RF_ModuleSupportBoard::ConfigHelper::parent() const
{
    if (_parent) return *_parent;
    return NoopMsbBoardV2::get();
}

//----------------------------------------------------------------------------------------------
namespace {
    // Standard AD7949 ADC used on all RF modules 
    enum { ADC_SETUP_DATA = 0x3C49, // Unipolar Gnd Ref, Internal 4.096V Fullscale, full BW
           ADC_TEMP_SEL   = 0x2C49, // Temp select, Unipolar Gnd Ref, Internal 4.096V Fullscale, full BW
           ADC_DAT_VALID = (PHX_RF32_BRICK::MOD_ONLY::RFM::ADC_DAT_SOFTINIT | PHX_RF32_BRICK::MOD_ONLY::RFM::ADC_DAT_DATVAL),
    };
    const double ADC_REFERENCE = 4.096;

    int debugFlags(Cosmos::EnvAccess::getInt("UTL_RFConfigDebug",0));
}

unsigned int RF_ModuleSupportBoard::ConfigHelper::readAdc(Core::HWContext &hwc, int moduleSelect, int adcChanSelect)
{
    unsigned adcIn(adcChanSelect); // Switch to unsigned to eliminate need the check lower limit. It's always 0 for unsigned.
    unsigned modId(moduleSelect);

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(parent().getRegBus());

    // setRegister offset to Point to the ADC (AD7949), relative to MOD_ONLY address space (0-0x1f), ADC= 9,0xa
    if (modId > 7) reg.setOffs(PHX_RF32_BRICK::BIG::MSB::ADC_CONFIG - PHX_RF32_BRICK::MOD_ONLY::RFM::ADC_CONF);
    else reg.setOffs(0x100 + (modId*0x20));

    using namespace PHX_RF32_BRICK::MOD_ONLY::RFM;
    // Select adcInput 0-7 or InternalTemp
    if (adcIn > (int)(ADC_CONF_CHAN_SEL>>ADC_CONF_CHAN_SEL_OFFSET)) reg.write(ADC_CONF, ADC_TEMP_SEL); // Select ADC internal temp sensor
    else reg.write(ADC_CONF, ADC_SETUP_DATA | ((adcIn << ADC_CONF_CHAN_SEL_OFFSET) & ADC_CONF_CHAN_SEL));

    unsigned int frsVal(0), lstVal(0), minVal(0xffff), maxVal(0), sum(0), numC(0);
    int sampleDelay(500);
    for(int samples(reg.isSimMode()?1:10); --samples >= 0; ++numC) {
        Cosmos::MicroSecDelay::wait(sampleDelay);
        reg.write(ADC_DAT,  0); // Trigger ADC sample.
        unsigned int rval(0);
        int tcnt(20);
        while(--tcnt >= 0) {
            rval = reg.read(ADC_DAT);
            if (reg.isSimMode()) rval = ADC_DAT_VALID; 
            if ((rval & ADC_DAT_VALID) == ADC_DAT_VALID) 
                break;
        }
        rval &= ADC_DAT_DATA;
        sum += rval;
        if (rval < minVal) minVal = rval;
        if (rval > maxVal) maxVal = rval;
        if (!numC) frsVal = rval;
        lstVal = rval;
    }
    unsigned int avg(sum / numC);
    if (numC > 8) {
        sum -= minVal;
        sum -= maxVal;
        numC -= 2;
    }
    unsigned int aavg(sum / numC); // Adjusted average, knocking off worst-case min / max value.
    if (debugFlags & 4) {
        double mVal((double)aavg * ADC_REFERENCE / ((1 << 14) - 1)); // Convert to 4V unipolar value.
        int dval(maxVal-minVal);
        double noise((double)dval * ADC_REFERENCE / ((1 << 14) - 1)); // Convert to 4V unipolar value.
        int fval((int)frsVal-(int)lstVal);
        std::cout<<" "<<parent().getIndexName();
        if (modId > 7) std::cout<<"MSB";
        else           std::cout<<"MOD"<<modId;
        if (adcIn > 7) std::cout<<":ADCTemp";
        else           std::cout<<":ADC["<<adcIn<<"]";
        std::cout<<" aavg="<<aavg
                 <<" avg="<<avg
                 <<" min="<<minVal
                 <<" max="<<maxVal
                 <<" first="<<frsVal
                 <<" last="<<lstVal
                 <<std::dec
                 <<" diff="<<dval
                 <<" flst="<<fval
                 <<" numS="<<numC
                 <<" SmplDly="<<sampleDelay
                 <<" MeasVal="<<Cosmos::VoltageValue(mVal)
                 <<" Noise="<<Cosmos::VoltageValue(noise)
                 <<" Pcnt="<<((noise/mVal)*100.0)
                 <<std::endl;
    }
    return aavg; // Return adjusted average.
}

double RF_ModuleSupportBoard::ConfigHelper::readAdcV(Core::HWContext &hwc, int modId, int adcChan)
{
    return ((double)readAdc(hwc, modId, adcChan) * ADC_REFERENCE / ((1 << 14) - 1)); // Convert to 4V unipolar value.
}

//-----------------------------------------------------------------------------
RF_ModuleSupportBoardV2::ModTable::ModTable()
{ 
} 

RF_ModuleSupportBoardV2::ModTable::~ModTable()
{ 
} 

RF_ModuleSupportBoardV2::ModTable *RF_ModuleSupportBoardV2::ModTable::getDefault(RF_ModuleSupportBoardV2 &par, const RF_ModuleSupportBoard::ModuleIdTable &ids)
{
    return new V2ModTable(par, ids);
}

//-----------------------------------------------------------------------
