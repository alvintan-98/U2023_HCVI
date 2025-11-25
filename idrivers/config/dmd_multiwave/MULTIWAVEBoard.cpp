/*************************************************************************\
* (c) Copyright 2010-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "MULTIWAVEBoard.h" // Assure can compile standalone.
#include "MwaveBoardCalData.h"
#include "config/dmd_initMgr/UTLDMDInit.h"
#include "config/infrastructures/DmdInfrastruc/databus/BusSM.h"
#include "instrument_generic/jtag/JTagMaster.h"
#include "XDB/DMD/derived/registers/MultiWave.h"

using namespace LTXC;
using Diamond::MULTIWAVEBoard;

//-----------------------------------------------------------------------------
MULTIWAVEBoard::MULTIWAVEBoard(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus, Core::PciDevice &pci, Core::IdEeprom *id) :
	InstrumentModule(iInfo, "MULTIWAVE"),
	_IC_1_Fpga(iInfo, getName()+"_IC"),
	_IC_2_Fpga(iInfo, getName()+"_IC"),
	_IC_3_Fpga(iInfo, getName()+"_IC"),
	_IC_4_Fpga(iInfo, getName()+"_IC"),
	_myBus(rBus), _brdId(!id?iInfo.getId():id->getId()), _pci(pci), _idEp(id)
{
	registerFpga(_IC_1_Fpga);
	registerFpga(_IC_2_Fpga);
	registerFpga(_IC_3_Fpga);
	registerFpga(_IC_4_Fpga);
	_IC_4_Fpga.setLoadDelay(50000); // Let IC FPGA load settle before configFinalize

	using namespace DMD_MULTIWAVE::DMD;
	// HwRegisterStatus items must use atomic register access (non-Page) HW access.
	rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, MW_BI::BI_ALARM, 
													   0x007f, 0, true, "BI::ALARM_FAULT"));
	rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, MW_IC::IC_ALARM_READ + 0*0x8000,
													   0x0780, 0, true, "IC0::ALARM"));
	rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, MW_IC::IC_ALARM_READ + 1*0x8000,
													   0x0780, 0, true, "IC1::ALARM"));
	rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, MW_IC::IC_ALARM_READ + 2*0x8000,
													   0x0780, 0, true, "IC2::ALARM"));
	rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, MW_IC::IC_ALARM_READ + 3*0x8000,
													   0x0780, 0, true, "IC3::ALARM"));
	rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, MW_IC::IC_ADC_MEM_BLOCK_XFER_CSR + 0*0x8000, 
													   0x0001, 0, true, "IC0::ADC_BLOCK_XFER_CSR"));
	rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, MW_IC::IC_ADC_MEM_BLOCK_XFER_CSR + 1*0x8000, 
													   0x0001, 0, true, "IC1::ADC_BLOCK_XFER_CSR"));
	rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, MW_IC::IC_ADC_MEM_BLOCK_XFER_CSR + 2*0x8000, 
													   0x0001, 0, true, "IC2::ADC_BLOCK_XFER_CSR"));
	rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, MW_IC::IC_ADC_MEM_BLOCK_XFER_CSR + 3*0x8000, 
													   0x0001, 0, true, "IC3::ADC_BLOCK_XFER_CSR"));
	rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, MW_IC::IC_DAC_MEM_BLOCK_XFER_CSR + 0*0x8000, 
													   0x0001, 0, true, "IC0::DAC_BLOCK_XFER_CSR"));
	rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, MW_IC::IC_DAC_MEM_BLOCK_XFER_CSR + 1*0x8000, 
													   0x0001, 0, true, "IC1::DAC_BLOCK_XFER_CSR"));
	rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, MW_IC::IC_DAC_MEM_BLOCK_XFER_CSR + 2*0x8000, 
													   0x0001, 0, true, "IC2::DAC_BLOCK_XFER_CSR"));
	rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, MW_IC::IC_DAC_MEM_BLOCK_XFER_CSR + 3*0x8000, 
													   0x0001, 0, true, "IC3::DAC_BLOCK_XFER_CSR"));
}

//-----------------------------------------------------------------------------
MULTIWAVEBoard::~MULTIWAVEBoard()
{
}

//-----------------------------------------------------------------------------
namespace {
	// DevControl constructor:
	//const std::string &name   // Device family name.
	//unsigned int       speed  // JTag Speed supported by device family.
	//unsigned int       iLen   // Instruction register length.
	//unsigned int       idCode // DeviceID Instruction code.
	//unsigned int       ucCode // UserCode Instruction code.
	//unsigned int       iPMask // Istatus Programmed mask.
	//unsigned int       iPExp  // Istatus Programmed expect value.

        // /csc/proj/Diamond/PROJECTS/NGDB/Background_Data/PLX_Tech_info/PCI_9656BA_Data_Book_v1.3_13Jan09.pdf
        Core::JTagDevice::DevControl devControl_PLX9656 ("PLX9656", 5, 2, 0x1, 0x1, 0, 0); // Force 5 MHZ because of board limitations
        Core::JTagDevice::DevControl devControl_SRAM("SRAM", 5, 3, 0x1, 0x0, 0, 0); // Force 5 MHZ because of board limitations
        // Temporary register definitions until XDB available
        static const int MW_CH_OFFSET = 0x8000;

	unsigned int getMultiWaveRev(Core::Register &reg, unsigned int addr) {
		reg.write(addr, 1); // Get version build number
		unsigned int rev = reg.read(addr);
		reg.write(addr, 0); // Clear Seg0 timeout status.
		rev |= reg.read(addr) << 8;
		return rev;
	}
}

//-----------------------------------------------------------------------------
void MULTIWAVEBoard::constructJtagChains(Core::JTagPort &chain)
{
    // Construct the JTag devices on each chain.

    // Multiwave IC
    int plxJtagOffset(0);
    if (getId().variationId() > "40") // New MWAVE with PLX9656 removed from chain
            plxJtagOffset = -1;
    Core::JTagDevice *ic_1_jdev = new Core::JTagDevice(chain, "IC_CH1", plxJtagOffset + 7,   Core::JTagDevice::getControl("XC4V2"), true);
    Core::JTagDevice *ic_2_jdev = new Core::JTagDevice(chain, "IC_CH2", plxJtagOffset + 10,  Core::JTagDevice::getControl("XC4V2"), true);
    Core::JTagDevice *ic_3_jdev = new Core::JTagDevice(chain, "IC_CH3", plxJtagOffset + 13,  Core::JTagDevice::getControl("XC4V2"), true);
    Core::JTagDevice *ic_4_jdev = new Core::JTagDevice(chain, "IC_CH4", plxJtagOffset + 16,  Core::JTagDevice::getControl("XC4V2"), true);
    if(ic_1_jdev)
		_IC_1_Fpga.setJTagDevice(*ic_1_jdev);
    if(ic_2_jdev)
		_IC_2_Fpga.setJTagDevice(*ic_2_jdev);
    if(ic_3_jdev)
		_IC_3_Fpga.setJTagDevice(*ic_3_jdev);
    if(ic_4_jdev)
		_IC_4_Fpga.setJTagDevice(*ic_4_jdev);

    // No FPGA required since we do not want to reprogram this device with software release updates.
    new Core::JTagDevice(chain, "IC_FLASH",   plxJtagOffset + 5,  Core::JTagDevice::getControl("XCF"), true);
    new Core::JTagDevice(chain, "CH1_ADC_RAM",plxJtagOffset + 6,  devControl_SRAM, true);
    new Core::JTagDevice(chain, "CH1_DAC_RAM",plxJtagOffset + 8,  devControl_SRAM, true);
    new Core::JTagDevice(chain, "CH2_ADC_RAM",plxJtagOffset + 9,  devControl_SRAM, true);
    new Core::JTagDevice(chain, "CH2_DAC_RAM",plxJtagOffset + 11, devControl_SRAM, true);
    new Core::JTagDevice(chain, "CH3_ADC_RAM",plxJtagOffset + 12, devControl_SRAM, true);
    new Core::JTagDevice(chain, "CH3_DAC_RAM",plxJtagOffset + 14, devControl_SRAM, true);
    new Core::JTagDevice(chain, "CH4_ADC_RAM",plxJtagOffset + 15, devControl_SRAM, true);
    new Core::JTagDevice(chain, "CH4_DAC_RAM",plxJtagOffset + 17, devControl_SRAM, true);
    new Core::JTagDevice(chain, "CH4_DAC_CTL",plxJtagOffset + 18, Core::JTagDevice::getControl("XC2C"), true);
    new Core::JTagDevice(chain, "CH4_ADC_CTL",plxJtagOffset + 19, Core::JTagDevice::getControl("XC2C"), true);
    new Core::JTagDevice(chain, "CH3_DAC_CTL",plxJtagOffset + 20, Core::JTagDevice::getControl("XC2C"), true);
    new Core::JTagDevice(chain, "CH3_ADC_CTL",plxJtagOffset + 21, Core::JTagDevice::getControl("XC2C"), true);
    new Core::JTagDevice(chain, "CH2_DAC_CTL",plxJtagOffset + 22, Core::JTagDevice::getControl("XC2C"), true);
    new Core::JTagDevice(chain, "CH2_ADC_CTL",plxJtagOffset + 23, Core::JTagDevice::getControl("XC2C"), true);
    new Core::JTagDevice(chain, "CH1_DAC_CTL",plxJtagOffset + 24, Core::JTagDevice::getControl("XC2C"), true);
    new Core::JTagDevice(chain, "CH1_ADC_CTL",plxJtagOffset + 25, Core::JTagDevice::getControl("XC2C"), true);

}

//-----------------------------------------------------------------------
void MULTIWAVEBoard::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace DMD_MULTIWAVE::DMD;
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0xffffffff, RegisterObj::DiagOnly + RegisterObj::InvertRd, 
							_myBus.getRegisterTable().getReg(MW_BI::BI_REG_TEST),
							&_myBus.getRegisterTable().getReg(MW_BI::BI_JTAG_TDI), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0xffffffff, RegisterObj::BasicTest,
							_myBus.getRegisterTable().getReg(MW_BI::BI_JTAG_TDI),
							&_myBus.getRegisterTable().getReg(MW_BI::BI_REG_TEST), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "IC0", 0xffffffff, RegisterObj::DiagOnly + RegisterObj::InvertRd, 
							_myBus.getRegisterTable().getReg(MW_IC::IC_REG_TEST),
							&_myBus.getRegisterTable().getReg(MW_IC::IC_REG_TEST_1), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "IC1", 0xffffffff, RegisterObj::DiagOnly + RegisterObj::InvertRd, 
							_myBus.getRegisterTable().getReg(MW_IC::IC_REG_TEST_1),
							&_myBus.getRegisterTable().getReg(MW_IC::IC_REG_TEST), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "IC2", 0xffffffff, RegisterObj::DiagOnly + RegisterObj::InvertRd, 
							_myBus.getRegisterTable().getReg(MW_IC::IC_REG_TEST_2),
							&_myBus.getRegisterTable().getReg(MW_IC::IC_REG_TEST_3), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "IC3", 0xffffffff, RegisterObj::DiagOnly + RegisterObj::InvertRd, 
							_myBus.getRegisterTable().getReg(MW_IC::IC_REG_TEST_3),
							&_myBus.getRegisterTable().getReg(MW_IC::IC_REG_TEST_2), mItr));
}

//-----------------------------------------------------------------------
namespace {
	using namespace Core::TestSupport;
	class MWaveAddrReg : public BasicMemAddrReg {
		const RegisterObj _rptrReg;
		const RegisterObj _wdatReg;

		~MWaveAddrReg() {		// Only deletable by destroy method.
		}
	public:
		MWaveAddrReg(const RegisterObj &wptr, const RegisterObj &rptr, const RegisterObj &dat, unsigned int msz):
			BasicMemAddrReg(wptr, msz), _rptrReg(rptr), _wdatReg(dat) {
		}

		void initForTest(Core::Register &reg, unsigned int addr, bool wflg) const {
			addr &= _maxSize;
			if (!wflg) _rptrReg.dataWrite(reg, addr);
			else _addrReg.dataWrite(reg, addr);
		}

		unsigned int getWordAccessCount(Core::Register &reg, unsigned int startAddr, unsigned int wsz) const {
			return wsz;
		}

	private: // Disallow copies of any kind.
		MWaveAddrReg(const MWaveAddrReg&);
		MWaveAddrReg &operator=(const MWaveAddrReg&);
	};
}

void MULTIWAVEBoard::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace DMD_MULTIWAVE::DMD;

	RegisterObj ic0Ptr(getInstrTypeInfo(), "IC0", 0x001fffff, RegisterObj::DoNotTest, 
					   _myBus.getRegisterTable().getReg(MW_IC::IC_ADC_MEM_ADDR_BUS_W), 0, mItr);
	RegisterObj ic0Csr(getInstrTypeInfo(), "IC0", 0x001fffff, RegisterObj::DoNotTest, 
					   _myBus.getRegisterTable().getReg(MW_IC::IC_ADC_MEM_BLOCK_XFER_CSR), 0, mItr);
	RegisterObj ic0Rptr(getInstrTypeInfo(), "IC0", 0x001fffff, RegisterObj::DoNotTest, 
					   _myBus.getRegisterTable().getReg(MW_IC::IC_ADC_MEM_ADDR_BUS_R), 0, mItr);
	RegisterObj ic0WData(getInstrTypeInfo(), "IC0", 0xffffffff, RegisterObj::MemoryPort, 
						_myBus.getRegisterTable().getReg(MW_IC::IC_ADC_MEM_DATA_W), 0, mItr);
	RegisterObj ic0RData(getInstrTypeInfo(), "IC0", 0xffffffff, RegisterObj::MemoryPort, 
						_myBus.getRegisterTable().getReg(MW_IC::IC_ADC_MEM_DATA_R), 0, mItr);
	HydControlReg ic0Hyd(new MWaveAddrReg(ic0Ptr, ic0Rptr, ic0WData, 0x1fffff));
	hset.insert(TestHydrant("IC0_RAM", ic0WData, ic0Hyd, &ic0RData));

	RegisterObj ic1Ptr(getInstrTypeInfo(), "IC1", 0x001fffff, RegisterObj::DoNotTest, 
					   _myBus.getRegisterTable().getReg(MW_IC::IC_ADC_MEM_ADDR_BUS_W_1), 0, mItr);
	RegisterObj ic1Csr(getInstrTypeInfo(), "IC1", 0x001fffff, RegisterObj::DoNotTest, 
					   _myBus.getRegisterTable().getReg(MW_IC::IC_ADC_MEM_BLOCK_XFER_CSR_1), 0, mItr);
	RegisterObj ic1Rptr(getInstrTypeInfo(), "IC1", 0x001fffff, RegisterObj::DoNotTest, 
					   _myBus.getRegisterTable().getReg(MW_IC::IC_ADC_MEM_ADDR_BUS_R_1), 0, mItr);
	RegisterObj ic1WData(getInstrTypeInfo(), "IC1", 0xffffffff, RegisterObj::MemoryPort, 
						_myBus.getRegisterTable().getReg(MW_IC::IC_ADC_MEM_DATA_W_1), 0, mItr);
	RegisterObj ic1RData(getInstrTypeInfo(), "IC1", 0xffffffff, RegisterObj::MemoryPort, 
						_myBus.getRegisterTable().getReg(MW_IC::IC_ADC_MEM_DATA_R_1), 0, mItr);
	HydControlReg ic1Hyd(new MWaveAddrReg(ic1Ptr, ic1Rptr, ic1WData, 0x1fffff));
	hset.insert(TestHydrant("IC1_RAM", ic1WData, ic1Hyd, &ic1RData));

	RegisterObj ic2Ptr(getInstrTypeInfo(), "IC2", 0x001fffff, RegisterObj::DoNotTest, 
					   _myBus.getRegisterTable().getReg(MW_IC::IC_ADC_MEM_ADDR_BUS_W_2), 0, mItr);
	RegisterObj ic2Csr(getInstrTypeInfo(), "IC2", 0x001fffff, RegisterObj::DoNotTest, 
					   _myBus.getRegisterTable().getReg(MW_IC::IC_ADC_MEM_BLOCK_XFER_CSR_2), 0, mItr);
	RegisterObj ic2Rptr(getInstrTypeInfo(), "IC2", 0x001fffff, RegisterObj::DoNotTest, 
					   _myBus.getRegisterTable().getReg(MW_IC::IC_ADC_MEM_ADDR_BUS_R_2), 0, mItr);
	RegisterObj ic2WData(getInstrTypeInfo(), "IC2", 0xffffffff, RegisterObj::MemoryPort, 
						_myBus.getRegisterTable().getReg(MW_IC::IC_ADC_MEM_DATA_W_2), 0, mItr);
	RegisterObj ic2RData(getInstrTypeInfo(), "IC2", 0xffffffff, RegisterObj::MemoryPort, 
						_myBus.getRegisterTable().getReg(MW_IC::IC_ADC_MEM_DATA_R_2), 0, mItr);
	HydControlReg ic2Hyd(new MWaveAddrReg(ic2Ptr, ic2Rptr, ic2WData, 0x1fffff));
	hset.insert(TestHydrant("IC2_RAM", ic2WData, ic2Hyd, &ic2RData));

	RegisterObj ic3Ptr(getInstrTypeInfo(), "IC3", 0x001fffff, RegisterObj::DoNotTest, 
					   _myBus.getRegisterTable().getReg(MW_IC::IC_ADC_MEM_ADDR_BUS_W_3), 0, mItr);
	RegisterObj ic3Csr(getInstrTypeInfo(), "IC3", 0x001fffff, RegisterObj::DoNotTest, 
					   _myBus.getRegisterTable().getReg(MW_IC::IC_ADC_MEM_BLOCK_XFER_CSR_3), 0, mItr);
	RegisterObj ic3Rptr(getInstrTypeInfo(), "IC3", 0x001fffff, RegisterObj::DoNotTest, 
					   _myBus.getRegisterTable().getReg(MW_IC::IC_ADC_MEM_ADDR_BUS_R_3), 0, mItr);
	RegisterObj ic3WData(getInstrTypeInfo(), "IC3", 0xffffffff, RegisterObj::MemoryPort, 
						_myBus.getRegisterTable().getReg(MW_IC::IC_ADC_MEM_DATA_W_3), 0, mItr);
	RegisterObj ic3RData(getInstrTypeInfo(), "IC3", 0xffffffff, RegisterObj::MemoryPort, 
						_myBus.getRegisterTable().getReg(MW_IC::IC_ADC_MEM_DATA_R_3), 0, mItr);
	HydControlReg ic3Hyd(new MWaveAddrReg(ic3Ptr, ic3Rptr, ic3WData, 0x1fffff));
	hset.insert(TestHydrant("IC3_RAM", ic3WData, ic3Hyd, &ic3RData));
}

//-----------------------------------------------------------------------
bool MULTIWAVEBoard::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Instanciated) {
		Core::PciDevice::InvokeToken protBus(hwc, _pci, "Plx8112Protect");
		Core::Register &reg(hwc.getRegister());
		using namespace DMD_MULTIWAVE::DMD::MW_IC;
		reg.setRegisterBus(_myBus);
		for (int i = 0;i < 4;i++) {
		  unsigned int regOffset = (i*MW_CH_OFFSET);
		  reg.write(IC_REG_TEST+regOffset, 0x1936);
		  unsigned int hwr1 = reg.read(IC_PLD_VER+regOffset);
		  unsigned int dbg1 = reg.read(IC_REG_TEST+regOffset);
		  reg.write(IC_REG_TEST+regOffset, 0xa2cf);
		  unsigned int hwr2 = reg.read(IC_PLD_VER+regOffset);
		  unsigned int dbg2 = reg.read(IC_REG_TEST+regOffset);
		  alive = ((hwr1 == hwr2) && 
				   (dbg1 == ~0x1936) &&
				   (dbg2 == ~0xa2cf));
		  if (!alive)
			  break;
		}
		alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
void MULTIWAVEBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do no redo other than first time.

	if (isAlive(hwc)) {
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
		Core::PciDevice::InvokeToken protBus(hwc, _pci, "Plx8112Protect");
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_myBus);
		for (int i = 0;i <= 3;i++) {
		  Core::Fpga &myFpga(*getFpgaList()[i]);
		  unsigned int designRev;
		  designRev = getMultiWaveRev(reg, DMD_MULTIWAVE::DMD::MW_IC::IC_PLD_VER + (i * MW_CH_OFFSET));
		  setFpgaDesignRev(myFpga, designRev, designRev & 0xFFFFFF00);
		}
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

// Instantiate and initialize legacy drivers (occurs 1 time object instance).
void MULTIWAVEBoard::instantiateDrivers(Core::InstrumentTypeInfo&)
{
	UTL_DMDInit();
}

//-----------------------------------------------------------------------
// Initalize the MULTIWAVE (may occur multiple times after power-on).
void MULTIWAVEBoard::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);

	if (_state >= Configured) {
		// Make sure the cal data object gets constructed before cal expired
		// checking occurs.
		// Don't want to do it unless the instrument is configured and Fpga is loaded.
		try { // catch the exception in case of bad calData reference and output the error message
			MwaveBoardCalData &caldata(MwaveBoardCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
		}
		catch (Cosmos::BaseException &exc) {
			std::cout<<std::endl
				<<"**** Warning: Failed to reference calData."<<std::endl
				<<" Instrument="<<getInstrInfo().getName()
				<<" Slot="<<getInstrInfo().getSlotId()
				<<", error:"<<exc.getErrorData().getDetail()
				<<std::endl;
		}
		Cosmos::BaseException::clearException();
	}
}

//-----------------------------------------------------------------------
// Reset from any condition.
void MULTIWAVEBoard::selfReset(Core::HWContext &hwc)
{
}

//-----------------------------------------------------------------------
bool MULTIWAVEBoard::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false;
}

//-----------------------------------------------------------------------
void MULTIWAVEBoard::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------
void MULTIWAVEBoard::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------------
