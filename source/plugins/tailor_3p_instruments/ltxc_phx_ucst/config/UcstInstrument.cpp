/*************************************************************************\    
* (c) Copyright 2014-2022 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "UcstInstrument.h" // Assure can compile standalone
#include "UcstCommon.h" // Assure can compile standalone
#include <algorithm>
#include "boost/lexical_cast.hpp"
#include "config/infrastructures/PhxInfrastruc/databus/CPInativeModule.h" // Assure can compile standalone
#include "instrument_generic/jtag/JTagMaster.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"

#define INSTALL_REGTABLE 1
#include "XDB/Phoenix/derived/registers/PHX_UCST.h" // UCST register definition
#undef INSTALL_REGTABLE

using namespace LTXC;
using Tailor::UcstInstrument;
using namespace PHX_UCST;
using namespace PHX_UCST::SEG1;

namespace {
  const XDB::RegisterTable rTbl1("UCSTCPI_Seg1", PHX_UCST::SEG1::installRegTable);
  const XDB::RegisterTable spiTbl("UCSTSPI", PHX_UCST::SPIBUS::installRegTable);

  Core::InstrumentId _UcstId("LTXC","PHX_UCST","00.AA","969-1642","0");
    Tailor::TailorFactory<UcstInstrument> 
    myFac(_UcstId.getFullName().c_str(), Tailor::TailorFactoryItf::TopHat_V1);
  std::string formatFpgaStr(int chan, const char *aorb)
  {
    std::stringstream chanStr;
    chanStr << "UCST_C" << chan << aorb ;
    return chanStr.str();
  }

  class UcstEventExtender : public Tailor::TailorInstrModule::EventExtender {
  private:
    Core::RegisterBus& myBus;
  public:
    UcstEventExtender(Core::RegisterBus& rbus) : myBus(rbus)
    {
      // Intentionally left blank
    }
    virtual bool evEventAlign(Core::HWContext &hwc, std::ostream *ostr)
    {
      using namespace PHX_UCST::SEG1;
      Core::Register &reg(hwc.getRegister());
      reg.setRegisterBus(myBus);

      if (!ostr) {
        // Enable alignment mode in external segment.
        reg.write(UCST_B::TH_EVRDBG, UCST_B::TH_EVRDBG_ALGN_EN);
        unsigned int rstat(reg.read(UCST_B::TH_EVRDBG)); // Dummy read to assure data flush for TH_EVRDBG
        return false;
      }

      // //  Generate the alignment event. FPGA HardCodes this to event Bit#1.
      // reg.write(CPIN::EVGEN, (CPIN::EVGEN_EV_WE | (2 << CPIN::EVGEN_EV_OFFSET)));
      // reg.read(CPIN::EVGEN); 	// Dummy read

      // Read / verify the result.
      unsigned int rstat(reg.read(UCST_B::TH_EVRDBG));
      bool err((rstat & UCST_B::TH_EVRDBG_ALGN_EN) != 0);
      *ostr<<", UCST-B="<<std::hex<<rstat<<std::dec;
      return err;
    }
  };
}

//-----------------------------------------------------------------------------
UcstInstrument::UcstInstrument(const Core::InstrumentId &id, Tailor::TailorHwInterface &hwif):
    TailorInstrModule(id, hwif),
    _UCSTFpgaLoadPort(*this),
    _baseFpga(getInstrInfo(), "UCST_B", &_UCSTFpgaLoadPort),
    _chan0(id, *this, 0),
    _chan1(id, *this, 1),
    _chan2(id, *this, 2),
    _chan3(id, *this, 3),
    _chan4(id, *this, 4),
    _chan5(id, *this, 5),
    _chan6(id, *this, 6),
    _chan7(id, *this, 7)
{
  if(const char* env_p = std::getenv("UPDATE_TEST"))
  {
      std::cout << "UCST UPDATED" << std::endl;
  }
  registerFpga(_baseFpga, true);
    Core::JTagPort &chain(getTailorHwInterface().getJTagPort(0));
    Core::JTagDevice *base_jdev(new Core::JTagDevice(chain, "UCST-B_FLASH", 1, Core::JTagDevice::getControl("XCF")));
    _baseFpga.setJTagDevice(*new Core::JTagDevice(chain, _baseFpga.getName(), 2, Core::JTagDevice::getControl("XC6S")));
    static_cast<Phoenix::CpiRegBus&>(getTailorHwInterface().getRegisterBus().wrappedBus()).mergeRegTable(rTbl1);
}

UcstInstrument::~UcstInstrument()
{
}


void UcstInstrument::finalizeConstruction()
{
    registerModule(_chan0);
    registerModule(_chan1);
    registerModule(_chan2);
    registerModule(_chan3);
    registerModule(_chan4);
    registerModule(_chan5);
    registerModule(_chan6);
    registerModule(_chan7);

    _chan0.finalizeConstruction();
    _chan1.finalizeConstruction();
    _chan2.finalizeConstruction();
    _chan3.finalizeConstruction();
    _chan4.finalizeConstruction();
    _chan5.finalizeConstruction();
    _chan6.finalizeConstruction();
    _chan7.finalizeConstruction();

    registerEventExtender(*new UcstEventExtender(getTailorHwInterface().getRegisterBus()));
}

void UcstInstrument::identifyUnisonIDrivers()
{
}

void UcstInstrument::instantiateDrivers()
{
}

const std::string &UcstInstrument::getInstallDir() const
{
	return myFac.findInstallDir();
}

const std::string &UcstInstrument::getFactoryName() const
{
	return myFac.name();
}

//-----------------------------------------------------------------------------
bool UcstInstrument::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Configured) {
	  Core::Register &reg(hwc.getRegister());
	  reg.setRegisterBus(getTailorHwInterface().getRegisterBus());

      using namespace PHX_UCST::SEG1::UCST_B;
	  reg.write(TH_FPGA_DIAG, 0xa382);  // Try to talk to seg diag fpga regs.
	  unsigned int hwr1 = reg.read(TH_FPGA_REV);
	  unsigned int dbg1 = reg.read(TH_FPGA_DIAG);
	  reg.write(TH_FPGA_DIAG, 0xdb91);
	  unsigned int hwr2 = reg.read(TH_FPGA_REV);
	  unsigned int dbg2 = reg.read(TH_FPGA_DIAG);
	  alive = ((hwr1 == hwr2) &&
		   ((dbg1 & 0xffff) == 0xa382) &&
		   ((dbg2 & 0xffff) == 0xdb91));

	  if (!alive) // Reading remote segbus registers that are not alive will kill CPI segbus, reset it.
	    static_cast<Phoenix::CpiRegBus&>(getTailorHwInterface().getRegisterBus().wrappedBus()).resetExternalInterface(hwc.getRegister());
	  alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

void UcstInstrument::configInitialize(Core::HWContext &hwc, ConfigMode cmode)
{
        Tailor::TailorInstrModule::configInitialize(hwc, cmode); // Need this to get proper instrument state set
	// The following call avoids error messages when the previous COBT FPGA was older (without segbus control)
	getTailorHwInterface().enableRegBusInterface(hwc, true); // UCST uses segbus to tophat, make sure it is enabled
}

void UcstInstrument::configFinalize(Core::HWContext &hwc, ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	getTailorHwInterface().enableRegBusInterface(hwc, true); // UCST uses segbus to tophat, make sure it is enabled

	if (isAlive(hwc)) {
	  _state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
	  Core::Register &reg(hwc.getRegister());
	  reg.setRegisterBus(getTailorHwInterface().getRegisterBus());
	  using namespace PHX_UCST::SEG1::UCST_B;
	  unsigned int designRev(reg.read(TH_FPGA_REV));
	  unsigned int   pureRev(designRev & (TH_FPGA_REV_MAJOR | TH_FPGA_REV_MINOR));
	  setFpgaDesignRev(_baseFpga, designRev, pureRev);
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

void UcstInstrument::selfReset(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(getTailorHwInterface().getRegisterBus());
	reg.write(UCST_B::ST_SW_OFF_DLY, 0); // No specified minimum
	reg.write(UCST_B::EVNT_TO_HV_OFF_DLY, 500000/20); // 500us max ST on
}

// Create the special Resource Groups for the instrument.
void UcstInstrument::createSpecialGroups()
{
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	Cosmos::BitMask tMsk;

	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	std::string tailorBase("Slot");
	std::string hwtypeName(getName());
	if (std::string::npos != hwtypeName.find("PHX_"))
		hwtypeName.erase(0, 4);

	tailorBase += boost::lexical_cast<std::string>(getSlotId()) + "." + hwtypeName + "_";
	tMsk = "0";
	tMsk.shift(getBaseRsrc()); // Shift into proper position.
	rMgr.createResourceGroup(tailorBase+boost::lexical_cast<std::string>(1), tMsk);
	rMgr.growResourceGroup(hwtypeName, tMsk);
	// Each Tophat instrument must create this resource group, so SMC+ can
	// associate the Tophat instrument with all applicable tasks.
	rMgr.growResourceGroup("CLIPON", tMsk);

	int module;
	Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
	translator.systemSlot2physicalCageSlot(getSlotId(), module);
	int const moduleOffset(translator.getMaxLogicalSlotsPerCage() * module);
	int const assignedClipon(18);
	if (getSlotId() == assignedClipon + moduleOffset) {
		// Create UCST rsrc per IMA and associated GX resourceGroups per IMA
		tailorBase = "IMA"+boost::lexical_cast<std::string>(module)+'_'+hwtypeName;
		Core::Resource rsrcUcst(tailorBase);
		if (rsrcUcst.any())
			COSMOS_THROW(Cosmos::RuntimeError, "UcstInstrument::createSpecialGroups() error",
			             tailorBase + " resource already created.");

		// find installed Gx slots associated to UCST
		// factory/board name, not any group created in createSpecialGroups
		// There is no guarantee that GX1 special groups will be created before
		// UCST special groups.  Therefore, look for the board name resource.
		Core::Resource rsrcGxAll("PHX_GX1");
		rsrcGxAll |= Core::Resource("PHX_GX1_256");
		Cosmos::BitMask const rsrcGxAllMask(rsrcGxAll.constructMask()); // used to strip out slot rsrcs returned by getCurrIterMask()
		for (Core::SlotRsrcIter slotItr(rsrcGxAll); !slotItr.atEnd(); ++slotItr)
			if (std::find(TailorUcst::ucstChannelsToGxSlots, TailorUcst::aEnd, slotItr.getSlotId() - moduleOffset) != TailorUcst::aEnd)
				rMgr.growResourceGroup(tailorBase+"_GX", slotItr.getCurrIterMask() & rsrcGxAllMask);

		rMgr.createResourceGroup(tailorBase, tMsk);
		rMgr.growResourceGroup("IMAS_"+hwtypeName, tMsk);
		rMgr.growResourceGroup("GLOBAL_CONTROL", tMsk);
	}
}

void UcstInstrument::validateChanPorts(Core::HWContext &hwc) const
{
  _chan0.validatePorts(hwc);
  _chan1.validatePorts(hwc);
  _chan2.validatePorts(hwc);
  _chan3.validatePorts(hwc);
  _chan4.validatePorts(hwc);
  _chan5.validatePorts(hwc);
  _chan6.validatePorts(hwc);
  _chan7.validatePorts(hwc);
}

namespace {
    std::string makePortName(const std::string &base, int id) {
        std::stringstream str;
        str<<base<<"M"<<id;
        return str.str();
    }
}
        
//-----------------------------------------------------------------------------
UcstInstrument::UcstJTagPort::UcstJTagPort(Core::JTagPort &port, int muxId, Core::RegisterBus &bus) :
    Core::JTagPort(port.master(), port.id(), makePortName(port.name(), muxId)), _basePort(port), _muxId(muxId), _regBus(bus)
{
    registerPort();
}

UcstInstrument::UcstJTagPort::~UcstJTagPort()
{
}

//-----------------------------------------------------------------------------
UcstInstrument::UCSTBaseFpga::UCSTBaseFpga(const Core::InstrumentInfo &i, const std::string &n, Core::Fpga::LoadAssist *lda):
        JTagFpga(i, n), _loadPort(lda)
{
}

UcstInstrument::UCSTBaseFpga::~UCSTBaseFpga()
{
}

int UcstInstrument::UcstJTagPort::init(Core::HWContext &hwc)
{
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_regBus);
    reg.write(UCST_B::JTAG_SEL, (_muxId << UCST_B::JTAG_SEL_CH_OFFSET) | UCST_B::JTAG_SEL_CH_WE); // Set chain we are talking to.
    return _basePort.init(hwc);
} // Returns MHz speed capability.

void UcstInstrument::UcstJTagPort::write(Core::HWContext &hwc, unsigned int data, bool fastFlg)
{
    _basePort.write(hwc, data, fastFlg);
}

unsigned int UcstInstrument::UcstJTagPort::read(Core::HWContext &hwc, int numBits) const
{
    return _basePort.read(hwc, numBits);
}

UcstInstrument::UCSTBaseLoadPort::UCSTBaseLoadPort(const UcstInstrument &inst) :
  _inst(inst)
{
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UcstInstrument::UCSTBaseLoadPort::triggerLoad
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UcstInstrument::UCSTBaseLoadPort::triggerLoad(Core::HWContext& hwc)
{
  Cosmos::MicroSecDelay::wait(10000); // 10ms wait to make sure UCST_B come up
  static_cast <Phoenix::CPInativeModule&> (_inst.getInstrInfo().getInstr().getBus()).issueLocalReset(hwc);
  _inst.validateChanPorts(hwc);
}

//-----------------------------------------------------------------------------
UcstInstrument::UcstChannel::UcstChannel(const Core::InstrumentId &id, UcstInstrument &parent, int chanNum):
    Core::InstrumentModule(parent.getInstrInfo(), formatFpgaStr(chanNum, "")),
    _hwItf(parent.getTailorHwInterface()),
    _parent(parent),
    _chanNum(chanNum),
    _chanJTagPort(_hwItf.getJTagPort(1), chanNum, _hwItf.getRegisterBus()),
    _chFpgaA(_parent.getInstrInfo(), getName()+"A", "UCST_C"),
    _chFpgaB(_parent.getInstrInfo(), getName()+"B", "UCST_C"),
    _spiBusA(_serialMutex, 0, getName()+"_SpiA", _hwItf.getRegisterBus(), UCST_B::SPI_0_CSR + chanNum * 0x100),
    _spiBusB(_serialMutex, 1, getName()+"_SpiB", _hwItf.getRegisterBus(), UCST_B::SPI_0_CSR + chanNum * 0x100),
    _spiRegBusA(_spiBusA,_hwItf.getRegisterBus(),getName()+"BusA",10, true, spiTbl, UCST_B::SPI_0_CSR - CPIN::SPI_CSR + chanNum * 0x100),
    _spiRegBusB(_spiBusB,_hwItf.getRegisterBus(),getName()+"BusB",10, true, spiTbl, UCST_B::SPI_0_CSR - CPIN::SPI_CSR + chanNum * 0x100),
    _busA(_spiRegBusA.registerToBusManager()),
    _busB(_spiRegBusB.registerToBusManager())
{
    registerFpga(_chFpgaA);
    registerFpga(_chFpgaB);
    _chFpgaB.setLoadDelay(1000);
    _chFpgaA.setJTagDevice(*new Core::JTagDevice(_chanJTagPort, _chFpgaA.getName(), 1, Core::JTagDevice::getControl("XC6S")));
    _chFpgaB.setJTagDevice(*new Core::JTagDevice(_chanJTagPort, _chFpgaB.getName(), 2, Core::JTagDevice::getControl("XC6S")));
}

UcstInstrument::UcstChannel::~UcstChannel()
{
}

void UcstInstrument::UcstChannel::finalizeConstruction()
{
	Core::InstrumentBusSM &busSM(getInstrInfo().getInstr().getBus());
    // Register the regBus not the spiBus used to implement this.
	busSM.registerRegBus(_busA);
	busSM.registerRegBus(_busB);

    // Register the regBus not the spiBus used to implement this.
	busSM.registerJTagPort(_chanJTagPort);
}

bool UcstInstrument::UcstChannel::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Instanciated) {
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_busA);
		reg.write(SPIBUS::UCST_C::FPGA_DIAG, 0xa382);  // Try to talk to UCST-C channel A fpga regs.
		unsigned int hwr1 = reg.read(SPIBUS::UCST_C::FPGA_REV);
		unsigned int dbg1 = reg.read(SPIBUS::UCST_C::FPGA_DIAG);
		reg.write(SPIBUS::UCST_C::FPGA_DIAG, 0xdb91);
		unsigned int hwr2 = reg.read(SPIBUS::UCST_C::FPGA_REV);
		unsigned int dbg2 = reg.read(SPIBUS::UCST_C::FPGA_DIAG);
		alive = ((hwr1 == hwr2) &&
				 ((dbg1 & 0xffff) == 0xa382) &&
				 ((dbg2 & 0xffff) == 0xdb91));
		reg.setRegisterBus(_busB);
		reg.write(SPIBUS::UCST_C::FPGA_DIAG, 0xa348);  // Try to talk to UCST-C channel B fpga regs.
		hwr1 = reg.read(SPIBUS::UCST_C::FPGA_REV);
		dbg1 = reg.read(SPIBUS::UCST_C::FPGA_DIAG);
		reg.write(SPIBUS::UCST_C::FPGA_DIAG, 0xdb31);
		hwr2 = reg.read(SPIBUS::UCST_C::FPGA_REV);
		dbg2 = reg.read(SPIBUS::UCST_C::FPGA_DIAG);
		alive &= ((hwr1 == hwr2) &&
				 ((dbg1 & 0xffff) == 0xa348) &&
				 ((dbg2 & 0xffff) == 0xdb31));
		alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

void UcstInstrument::UcstChannel::configFinalize(Core::HWContext &hwc, ConfigMode cmode)
{
  //	if (_state != Configured) return; // Do no redo other than first time.

	if (isAlive(hwc)) {
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_busA);
		unsigned int tmpRev(reg.read(SPIBUS::UCST_C::FPGA_REV));
		unsigned int designRev(((tmpRev&0xf000) << 4) | (tmpRev&0xfff)); // Only 16 bit readback on channel, move MS nibble of rev to conform
		unsigned int   pureRev(designRev & (SPIBUS::UCST_C::FPGA_REV_MAJOR | SPIBUS::UCST_C::FPGA_REV_MINOR));
		setFpgaDesignRev(_chFpgaA, designRev, pureRev);

		reg.setRegisterBus(_busB);
		tmpRev = reg.read(SPIBUS::UCST_C::FPGA_REV);
		designRev = ((tmpRev&0xf000) << 4) | (tmpRev&0xfff); // Only 16 bit readback on channel, move MS nibble of rev to conform
		pureRev = designRev & (SPIBUS::UCST_C::FPGA_REV_MAJOR | SPIBUS::UCST_C::FPGA_REV_MINOR);
		setFpgaDesignRev(_chFpgaB, designRev, pureRev);
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

void UcstInstrument::UcstChannel::selfReset(Core::HWContext &hwc)
{
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_hwItf.getRegisterBus());
    static double const UCST_DAC_LEVEL_LSB(4.1 * 4.096 / 65536.0);
    unsigned int regVal(static_cast<unsigned int>(6.0 / UCST_DAC_LEVEL_LSB + 0.5));
    reg.write(UCST_B::DAC_SPI, regVal & UCST_B::DAC_SPI_DATA);

    // initialize to connect for normal mode of operation (either HV switch or ST switch enabled)
    for (char abx('A'); abx <= 'B'; ++abx) { // 'A' channel is for pins 0-95, 'B' channel is 96-191
        if (abx == 'A')
            reg.setRegisterBus(_busA);
        else if (abx == 'B')
            reg.setRegisterBus(_busB);
        for (int cdx(0); cdx < TailorUcst::MAX_NUM_OF_PER_CHAN_UCST_REGISTERS; ++cdx) {
            const int offset(cdx << 2);  // 4*cdx
            reg.write(SPIBUS::UCST_C::DISC_0 + offset, SPIBUS::UCST_C::DISC_0_DATA_WE); // initialize to connect
            reg.write(SPIBUS::UCST_C::HV_MODE_0 + offset, SPIBUS::UCST_C::HV_MODE_0_DATA_WE); // initialize to HV disable
        }
    }

    // Write the DISCONNECT register to push DISC data out at the last UCST channel index (7) since 
    // this register is per UCST module.
    if ((_chanNum+1) == TailorUcst::MAX_ASSOC_GX_SLOTS) {
        reg.setRegisterBus(_parent.getTailorHwInterface().getRegisterBus());
        reg.write(UCST_B::DISCONNECT,
            UCST_B::DISCONNECT_CH7_WE |
            UCST_B::DISCONNECT_CH6_WE |
            UCST_B::DISCONNECT_CH5_WE |
            UCST_B::DISCONNECT_CH4_WE |
            UCST_B::DISCONNECT_CH3_WE |
            UCST_B::DISCONNECT_CH2_WE |
            UCST_B::DISCONNECT_CH1_WE |
            UCST_B::DISCONNECT_CH0_WE);
    }
}

void UcstInstrument::UcstChannel::validatePorts(Core::HWContext &hwc) const
{
  _chanJTagPort.master().validatePorts(hwc);
}
