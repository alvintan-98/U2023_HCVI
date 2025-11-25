//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// KayakModule.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2019-2020 Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *   WDSP_DIG Kayak Module
*/
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSP_DIG Kayak Module
#include "KayakModule.h"

#include "cosmlib/autolog/GenericLogControl.h"
// core
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/spi/SpiBus.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"

// WDSP_DIG XDB/Phoenix/derived registers.
#include "registers/WDSP_DIG.h"

// WDSP Support Lib
#include "support_lib/wdsp_dig/WDSPSupport.h"

// WDSP Global Defines
#include "config/icpi_wdsp/WDSPGlobals.h"

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace LTXC;
using WDSP_DIG::KayakModule;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// KayakModule methods
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// KayakModule::KayakModule
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
KayakModule::KayakModule(Core::InstrumentInfo& instr_info, Core::SPI_Bus& flashSpi, Core::RegisterBus& reg_bus, Core::RegisterBus& mybus, bool isDmdx):
  InstrumentModule(instr_info, "Kayak"),
  _myBus(mybus),
  _flashSpi(isDmdx ? 0 : (new KayakFlashSpi(instr_info, flashSpi, reg_bus))),
  _kayakFlash(isDmdx ? 0 : (new Core::SPI_FlashX25(instr_info, "kayakCode", *_flashSpi, 0x800000, 256, 5))), // Limit to 5MHz
  _loadAssist(isDmdx ? 0 : (new KayakLoadAssist(reg_bus))),
  _kayakFpga(isDmdx ? (new Core::JTagFpga(instr_info, "KayakWdsp")) : (new Core::SpiFlashFpga(instr_info, "KayakWdsp", *_kayakFlash, _loadAssist, false))),
  _cmiCpld(isDmdx ? 0 : (new Core::Fpga(instr_info, "CMICPLD"))),
  _rawDigClk(instr_info, _myBus, _clkMutex, true, "DigClkBus"),
  _digClkBus(_rawDigClk.registerToBusManager()),
  _isDmdx(isDmdx)
{
  if (_kayakFpga) registerFpga(*_kayakFpga);
  if (_kayakFlash) getInstrInfo().getInstr().registerEeprom(*_kayakFlash);
}

KayakModule::~KayakModule()
{
  if (_flashSpi) delete _flashSpi;
  _flashSpi = 0;

  if (_kayakFlash) delete _kayakFlash;
  _kayakFlash = 0;

  if (_kayakFpga) delete _kayakFpga;
  _kayakFpga = 0;

  if (_cmiCpld) delete _cmiCpld;
  _cmiCpld = 0;

  if (_loadAssist) delete _loadAssist;
  _loadAssist = 0;
}

//--------------------------------------------------------------------------------
namespace {
    class PAxWdsp_SlotReader {
        std::map <const KayakModule*, int> _slotTable;
        PAxWdsp_SlotReader() {}
        ~PAxWdsp_SlotReader() {}
    public:
        static PAxWdsp_SlotReader &get() {
            static PAxWdsp_SlotReader *self(new PAxWdsp_SlotReader()); // Compiler assures thread-safe intialization.
            return *self;
        }

        int slotId(const KayakModule *mod, Core::RegisterBus &rbus) {
            auto fitr(_slotTable.find(mod));
            if (fitr != _slotTable.end())
                return fitr->second;

            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            Core::Register& reg(hwc.getRegister());
            reg.setRegisterBus(rbus);
            using namespace WDSP_DIG::SPIBUS;
            reg.write(KAYAK::FPGA_DIAG_Kayak, 0xa382);
            int slot(31);
            if (reg.read(KAYAK::FPGA_DIAG_Kayak) == 0xa382)
                slot = reg.read(KAYAK::STATUS_Kayak);
            slot &= KAYAK::STATUS_Kayak_SLOTID;
            _slotTable[mod] = slot;

            return slot;
        }
    };
}

int KayakModule::getSlotId() const
{
    // SlotId identity MUST BE deferred to after object instantiation. 
    // This allows the configurator to set the indexId prior to the first register access.
    // Without this, register tracing to much of the WDSP is screwed up because the 
    //  registerBus name locks to the defaultName no matter how many instances of WDSP exist.
    int slot(getInstrInfo().getSlotId());
    if (slot >= 0 || _isDmdx) // On DMDx, the system knows the slotID at install time.
        return slot;

    return PAxWdsp_SlotReader::get().slotId(this, _myBus);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// KayakModule::isAlive
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool KayakModule::isAlive(Core::HWContext &hwc, std::ostream *str)
{
  bool alive(false);
  // WAF Comments 09/28/2022:
  // This is actually a NOOP method.  The method signature does not match the InstrumentModule baseclass signature so this method is never called.
  //  *** This is probably a good thing because the Unison WDSP runtime calls this API at multiple levels and each register read here is 30us.  
  //  *** isAlive total time = 4 *30us Reads, 10us for writes ~= 130us per isAlive call. 
  //  *** So if this were called, the Unison runtime would probably see upto a 1ms hit to every DSP./RF. api call that talks to the WDSP clock section.
  Cosmos::GenericLogControl::autoLogMark("Mark::WDSP_Kayak:isAlive:Slot"+std::to_string(getSlotId()));
  if (_state >= Configured) {
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_myBus);
    using namespace WDSP_DIG::SPIBUS;
    reg.write(KAYAK::FPGA_DIAG_Kayak, 0xa382);
    unsigned int hwr1 = reg.read(KAYAK::FPGA_REV_Kayak);
    unsigned int dbg1 = reg.read(KAYAK::FPGA_DIAG_Kayak);
    reg.write(KAYAK::FPGA_DIAG_Kayak, 0xdb91);
    unsigned int hwr2 = reg.read(KAYAK::FPGA_REV_Kayak);
    unsigned int dbg2 = reg.read(KAYAK::FPGA_DIAG_Kayak);
    alive = ((hwr1 == hwr2) && ((dbg1 & 0xffff) == 0xa382) && ((dbg2 & 0xffff) == 0xdb91));
    alive |= hwc.isSimMode();
  }
  Cosmos::GenericLogControl::autoLogMark("Mark::WDSP_Kayak:isAlive.end");
  if (str) *str << getStateString(alive);
  return alive;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// KayakModule::finalizeConstruction
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void KayakModule::finalizeConstruction(Core::JTagPort &chain)
{
  if (_cmiCpld)
    _cmiCpld->setJTagDevice(*new Core::JTagDevice(chain, "CMI", 2, *new Core::JTagDevice::DevControl("MAX2",   1,  10,   0x006,  0x007, 0x3fb, 0x151)));
  else // on DMDx
    _kayakFpga->setJTagDevice(*new Core::JTagDevice(chain, _kayakFpga->getName(), 1, Core::JTagDevice::getControl("XC6S")));
  getInstrInfo().getInstr().getBus().registerRegBus(_digClkBus);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// KayakModule::configFinalize
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void KayakModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode config_mode)
{
  if (_state == Configured) {
    if (isAlive(hwc)) {
      _state = IsAlive;
      if (_kayakFpga) {
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_myBus);
        using namespace WDSP_DIG::SPIBUS;
        unsigned int tmpRev(reg.read(KAYAK::FPGA_REV_Kayak));
        unsigned int design_rev = (tmpRev & 0xfff) | ((tmpRev &0xf000) << 4);
        unsigned int pure_rev(design_rev & (KAYAK::FPGA_REV_Kayak_MAJOR | KAYAK::FPGA_REV_Kayak_MINOR));
        setFpgaDesignRev(*_kayakFpga, design_rev, pure_rev);
      }
    }
    else if (_state != NeedsFpga)
      _state = ConfigError;
  }
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// KayakModule::selfReset()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void KayakModule::selfReset(Core::HWContext& hwc)
{
  if (!_isDmdx) {
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_myBus);
    using namespace WDSP_DIG::SPIBUS::KAYAK;
    // Initialize DCV_TRIG_MON regs for their non-zero bits
    reg.write(DCV_TRIG_MON_SEG1_Kayak, DCV_TRIG_MON_SEG1_Kayak_SEG1_OE_WE | DCV_TRIG_MON_SEG1_Kayak_SEG1_OE);
    reg.write(DCV_TRIG_MON_SEG2_Kayak, DCV_TRIG_MON_SEG2_Kayak_SEG2_OE_WE | DCV_TRIG_MON_SEG2_Kayak_SEG2_OE);
  }

  Core::Resource rsrc(hwc.getResource());
  Core::Resource rsrcWdsp(UTL_HWTYPE_WDSP_DIG);
  rsrcWdsp &= rsrc;
  Core::HWContext::ResourcePusher pushit(hwc, rsrcWdsp);
  const WDSPSupport &suppRef(WDSPSupport::reference());
  // InitClockSubsystem() will initialize the DDS, HMC, ADC, and JESD respectively
  suppRef.InitClockSubsystem(hwc);

}

// KayakModule::addTestHydrants
void KayakModule::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
  _rawDigClk.addTestRegisters(rset);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// KayakModule::checkAndClearStatus
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//bool KayakModule::checkAndClearStatus(Core::TesterBus::ErrorStatus &error_status)
//{
//  if (_status_error->isSet())
//  {
//    Core::HWContext hwc;
//    Core::Register &reg(hwc.getRegister());
//    if (!reg.isSimMode())
//    {
//      reg.setRegisterBus(_bus);
//      unsigned int status = reg.read(STAT);
//      std::stringstream detail;
//      detail<<"WDSPERR(0x"<<std::hex<<status<<std::dec<<"):";
//      //if (status & (STAT_ERR_MASK | STATUS_BUSY_MASK))
//      //  reg.write();
//      error_status.insertError(getSlotId(), 0x40000010, detail.str());
//    }
//  }
//  return false;
//}

KayakModule::KayakLoadAssist::KayakLoadAssist(Core::RegisterBus &cpiBus):
  Core::Fpga::LoadAssist(), _cpiBus(cpiBus)
{
  // Intentionally left blank
}

KayakModule::KayakLoadAssist::~KayakLoadAssist()
{
  // Intentionally left blank
}

void KayakModule::KayakLoadAssist::triggerLoad(Core::HWContext &hwc)
{
  // Reloading the Kayak from flash, make sure the SPI MUX is set to default
  Core::Register &cpiReg(hwc.getRegister());
  cpiReg.setRegisterBus(_cpiBus);
  using namespace WDSP_DIG::SEG1::CPIN;
  cpiReg.write(GPIO, GPIO_GPIO1_WE);
  cpiReg.write(GPIO, GPIO_GPIO2_WE | GPIO_GPIO2_RX |  GPIO_GPIO2_WDAT); // Toggle the program pin
  Cosmos::MicroSecDelay::wait(50);
  cpiReg.write(GPIO, GPIO_GPIO2_WE);
  Cosmos::MicroSecDelay::wait(2500000); // Wait for FPGA to load from FLASH. 4Mbits@2Mhz
}

KayakModule::KayakFlashSpi::KayakFlashSpi(const Core::InstrumentInfo &iInfo, Core::SPI_Bus& flashSpi, Core::RegisterBus &cpiBus):
  Phoenix::CpiShadowSpi(iInfo), _cpiBus(cpiBus)
{
  setShadow(flashSpi);
}

KayakModule::KayakFlashSpi::~KayakFlashSpi()
{
  // Intentionally left blank
}

void KayakModule::KayakFlashSpi::init (Core::HWContext &hwc, int speed, Core::SPI_Bus::SpiMode mode)
{
  // Set CPI GPIO ports for flash programming
  Core::Register &cpiReg(hwc.getRegister());
  cpiReg.setRegisterBus(_cpiBus);
  using namespace WDSP_DIG::SEG1::CPIN;
  cpiReg.write(GPIO, GPIO_GPIO1_WE | GPIO_GPIO1_RX |  GPIO_GPIO1_WDAT);
  getShadow().init(hwc, speed, mode); // defer to base object
}

void KayakModule::KayakFlashSpi::disable(Core::HWContext &hwc)
{
  // First do a read handshake to assure all data is transfered.
  getShadow().hasError(hwc);
  // Then let the spiBus driver disable itself.
  getShadow().disable(hwc); // defer to base object
  // De-select CPI GPIO ports to normal
  Core::Register &cpiReg(hwc.getRegister());
  cpiReg.setRegisterBus(_cpiBus);
  using namespace WDSP_DIG::SEG1::CPIN;
  cpiReg.write(GPIO, GPIO_GPIO1_WE);
}
