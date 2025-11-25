/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "DPS16Board.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/testsupport/TestHydrant.h"
#include "testerbus/hwaccess/HWContext.h"
#include "dmd_initMgr/UTLDMDInit.h"

#include "registers/DPS16.h"

using namespace LTXC;
using Diamond::DPS16Board;

namespace {
  int const DPS_SEQ_BSY_MAX = 40;
  int const DPS_IC_ADC_DELAY = 0x40;
  int const DPS_IC_FPGA_REV = 0x0;

  bool DPSSeqBusy(Core::Register &reg) {
    using namespace DMD_DPS16::DMD::DPS16_BI;
    for (int i = 0;i < DPS_SEQ_BSY_MAX;i++) { // Must first wait for the DPS sequencer to not be busy
      if (reg.read(SEQUENCERREADBACKREG) == 0)
	return false;
      Cosmos::MicroSecDelay::wait(5000);
    }
    return true;
  }
}

//-----------------------------------------------------------------------------
DPS16Board::DPS16Board(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus, Core::JTagFpga &IC_Fpga, Core::PciDevice &pci, Core::IdEeprom *id) :
	InstrumentModule(iInfo, "DPS16"),
	_IC_Fpga(IC_Fpga),
	_myBus(rBus), _brdId(!id?iInfo.getId():id->getId()), _pci(pci), _idEp(id)
{
	registerFpga(_IC_Fpga);
}

//-----------------------------------------------------------------------------
DPS16Board::~DPS16Board()
{
}

int DPS16Board::readIC(Core::Register &reg, unsigned int ICReg) const
{
  using namespace DMD_DPS16::DMD::DPS16_BI;
  if (DPSSeqBusy(reg))
    return -1;
  reg.write(CMDREADSERIALIZER | ICReg, 0); // Command to initiate read
  Cosmos::MicroSecDelay::wait(10);
  return (reg.read(CMDREADRESULTSERIALIZER | ICReg) & 0xFFFF); // Get the result
}

int DPS16Board::writeIC(Core::Register &reg, unsigned int ICReg, unsigned int ICData) const
{
  using namespace DMD_DPS16::DMD::DPS16_BI;
  if (DPSSeqBusy(reg))
    return -1;
  reg.write(CMDWRITESERIALIZER | ICReg, ICData); // Command to initiate write
  Cosmos::MicroSecDelay::wait(10);
  return 0;
}

//-----------------------------------------------------------------------------
void DPS16Board::constructJtagChain(Core::JTagPort &chain)
{
    // Construct the JTag devices on each chain.
    // Diamond IC
    // Note: IC devices are in reverse order (1,2) from the BI (2,1)
    Core::JTagDevice *ic_jdev, *ep_jdev;
    if (getId().variationId() >= "10") { // Variation >= 10 has Spartan 6
        ic_jdev = new Core::JTagDevice(chain, "IC_XC6S", 2, Core::JTagDevice::getControl("XC6S"));
        ep_jdev = new Core::JTagDevice(chain, "IC_XCF",  1, Core::JTagDevice::getControl("XCF"));
    }
    else {
        ic_jdev = new Core::JTagDevice(chain, "IC_XC2S", 2, Core::JTagDevice::getControl("XC2S"));
        ep_jdev = new Core::JTagDevice(chain, "IC_XC18", 1, Core::JTagDevice::getControl("XC18V"));
    }
    _IC_Fpga.setJTagDevice(*ic_jdev);
}

//-----------------------------------------------------------------------
void DPS16Board::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace DMD_DPS16::DMD;
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0xffffffff, RegisterObj::DiagOnly, 
							_myBus.getRegisterTable().getReg(DPS16_BI::BUSCHECKREG), 0, mItr));
	/*
	rset.insert(RegisterObj(getInstrTypeInfo(), "IC", 0xffffffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(DPIN96_IC::IC_SCOP_TP1),
							&_myBus.getRegisterTable().getReg(DPIN96_IC::IC_SCOP_TP2), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "IC", 0xffffffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(DPIN96_IC::IC_SCOP_TP2),
							&_myBus.getRegisterTable().getReg(DPIN96_IC::IC_SCOP_TP1), mItr));
	*/
}

//-----------------------------------------------------------------------
void DPS16Board::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace DMD_DPS16::DMD;

	RegisterObj adcMem(getInstrTypeInfo(), "IC", 0x0000ffff, RegisterObj::MemoryPort, 
					   _myBus.getRegisterTable().getReg(DPS16_BI::STATICMEMADC), 0, mItr);
	hset.insert(TestHydrant("IC_ADCMEM", adcMem, new MemBlkHydCtrl(0x1ffff)));
}

//-----------------------------------------------------------------------
bool DPS16Board::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Instanciated) {
		Core::PciDevice::InvokeToken protBus(hwc, _pci, "Plx8112Protect");
	        do {
		        Core::Register &reg(hwc.getRegister());
			reg.setRegisterBus(_myBus);
			int saveReg = readIC(reg, DPS_IC_ADC_DELAY); // Save to restore later
			if (saveReg < 0)
			  break;
			if (writeIC(reg, DPS_IC_ADC_DELAY, 0x36ab)) // Overwrite with debug value
			  break;
			int hwr1 = readIC(reg, DPS_IC_FPGA_REV); // Read revision register
			if (hwr1 < 0)
			  break;
			int dbg1 = readIC(reg, DPS_IC_ADC_DELAY); // Read debug value (16 bit register)
			if (dbg1 < 0)
			  break;
			if (writeIC(reg, DPS_IC_ADC_DELAY, 0xcf42))
			  break;
			int hwr2 = readIC(reg, DPS_IC_FPGA_REV); // Read registers again
			if (hwr2 < 0)
			  break;
			int dbg2 = readIC(reg, DPS_IC_ADC_DELAY);
			if (dbg2 < 0)
			  break;
			if (writeIC(reg, DPS_IC_ADC_DELAY, saveReg)) // restore
			  break;
			alive = ((hwr1 == hwr2) && 
				 (dbg1 == 0x36ab) &&
				 (dbg2 == 0xcf42)); // Make sure everything matches
		} while(0);
		alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
void DPS16Board::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	if (isAlive(hwc)) {
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
		Core::PciDevice::InvokeToken protBus(hwc, _pci, "Plx8112Protect");
		using namespace DMD_DPS16::DMD::DPS16_BI;
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_myBus);
		unsigned int i, regVal, designRev;
		designRev = 0x0FFFFFFF;
		int sRegVal = readIC(reg, 0);
		if (sRegVal >= 0) { // Only if sequencer not busy
		  designRev = (sRegVal&0xF000) << 4 | (sRegVal&0x0FFF);
		}
		setFpgaDesignRev(_IC_Fpga, designRev, designRev);
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

// Instantiate and initialize legacy drivers (occurs 1 time object instance).
void DPS16Board::instantiateDrivers(Core::InstrumentTypeInfo&)
{
	UTL_DMDInit();
}

//-----------------------------------------------------------------------
// Initalize the DPS16 (may occur multiple times after power-on).
void DPS16Board::selfInit(Core::HWContext &hwc)
{
}

//-----------------------------------------------------------------------
// Reset from any condition.
void DPS16Board::selfReset(Core::HWContext &hwc)
{
}

//-----------------------------------------------------------------------
bool DPS16Board::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false;
}

//-----------------------------------------------------------------------
void DPS16Board::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------
void DPS16Board::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------------
