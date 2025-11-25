/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "DIGHSBBoard.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/IdEeprom.h"
#include "testerbus/manager/TesterBusIf.h"
#include "xseries_initMgr/UTLXInit.h"
#include "registers/DIGHSB.h"
#include "config/xseries_initMgr/XseriesBoardCalData.h"

using namespace LTXC;
using Xseries::DIGHSBBoard;

namespace {
  static const int DIGHSB_FPGA_REV = 0x1;
  static const int DIGHSB_REG_DIAG = 0x20;
}

//-----------------------------------------------------------------------------
DIGHSBBoard::DIGHSBBoard(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus, Core::IdEeprom *id) :
	InstrumentModule(iInfo, "DIGHSB"),
	_BI_Fpga(iInfo, getName()+"_BI"),
	_myBus(rBus), _brdId(!id?iInfo.getId():id->getId()), _idEp(id),
	_cpld1(iInfo, "CPLD1", "CH_CPLD"), _cpld2(iInfo, "CPLD2", "CH_CPLD")
{
	registerFpga(_BI_Fpga);
	_BI_Fpga.setLoadDelay(200000);
	registerFpga(_cpld1);
	registerFpga(_cpld2);
}

//-----------------------------------------------------------------------------
DIGHSBBoard::~DIGHSBBoard()
{
}

//-----------------------------------------------------------------------------
namespace {
	// TODO fill in
}

//-----------------------------------------------------------------------------
void DIGHSBBoard::constructJtagChain(Core::JTagPort &chain)
{
	// Xseries backplanes do not have JTag chains.
	// Construct the JTag devices on each chain.

	// Diamond BI
	// This file is also  used in the DiamondX config driver, and this function is used only in DiamondX 	
	Core::JTagDevice *bi_jdev = new Core::JTagDevice(chain, "BI_XC4V", 2, Core::JTagDevice::getControl("XC4V"));
	if(bi_jdev)
		_BI_Fpga.setJTagDevice(*bi_jdev);

	// No FPGA required since we do not want to reprogram this device with software release updates.
	new Core::JTagDevice(chain, "BI_FLASH", 1, Core::JTagDevice::getControl("XCF"));
	new Core::JTagDevice(chain, "CPLD1", 3, Core::JTagDevice::getControl("XC2C"));
	new Core::JTagDevice(chain, "CPLD2", 4, Core::JTagDevice::getControl("XC2C"));
}

//-----------------------------------------------------------------------
void DIGHSBBoard::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace LTXC::XSeries_DIGHSB::BIG;
	rset.insert(RegisterObj(getInstrTypeInfo(), "DIGHSB", 0x0000ffff, RegisterObj::DiagOnly, 
							_myBus.getRegisterTable().getReg(DIGHSB::DCM_REGTST), 0, mItr));

	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0x0000ffff, RegisterObj::DiagOnly, 
							_myBus.getRegisterTable().getReg(DIGHSB::CH1_DSPDMA_REGTST),
                            &_myBus.getRegisterTable().getReg(DIGHSB::CH2_DSPDMA_REGTST), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0x0000ffff, RegisterObj::DiagOnly, 
							_myBus.getRegisterTable().getReg(DIGHSB::CH2_DSPDMA_REGTST),
                            &_myBus.getRegisterTable().getReg(DIGHSB::CH1_DSPDMA_REGTST), mItr));

	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0x0000ffff, RegisterObj::DiagOnly, 
							_myBus.getRegisterTable().getReg(DIGHSB::CH1_MEMPRT_REGTST),
                            &_myBus.getRegisterTable().getReg(DIGHSB::CH2_MEMPRT_REGTST), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0x0000ffff, RegisterObj::DiagOnly, 
							_myBus.getRegisterTable().getReg(DIGHSB::CH2_MEMPRT_REGTST),
                            &_myBus.getRegisterTable().getReg(DIGHSB::CH1_MEMPRT_REGTST), mItr));
}

namespace {
	using namespace Core::TestSupport;
	class HsbMemControl : public BaseHydControlReg {
		const RegisterObj _memPort;
		const RegisterObj _memAddr;
		const RegisterObj _dataLen;
		const RegisterObj _dataSrc;
		const RegisterObj *_burstCnt; // Used on Xseries tester.  Built into interface for DMDx.

		~HsbMemControl() { } // Only deletable by destroy method.
	public:
		HsbMemControl(const RegisterObj &port, const RegisterObj &addr, 
					  const RegisterObj &dlen, const RegisterObj &cScr, const RegisterObj *bcnt):
            _memPort(port), _memAddr(addr), _dataLen(dlen), _dataSrc(cScr), _burstCnt(bcnt) { }

		unsigned int minAccessSize() const { return 2; } // Block size is 64 bits.
		unsigned int maxMemSize()    const { return 0xffffff; } // 24bit address.
		bool needsControlledWr(bool) const { return true; } // Needs controlled write.
		bool needsControlledRd(bool) const { return true; } // Needs controlled read.

		void initForTest(Core::Register &reg, unsigned int baseAddr, bool) const {
			reg.write(_memAddr.getAddr()+4, 1); // Reset the interface: upper/lower toggle = 0
			reg.read(_memAddr.getAddr()+4); // dummy read for propigation.
			_memAddr.dataWrite(reg, baseAddr & 0x0000ffff); // set memaddr
			reg.write(_memAddr.getAddr()+1, (baseAddr & 0xffff0000) >> 16);
			_dataSrc.dataWrite(reg, 0);  // Point to memPort
		}
		unsigned int getWordAccessCount(Core::Register&, unsigned int, unsigned int wsize) const { 
			return wsize; 
		}

		void doControlledWr(Core::Register &reg, bool dmaReq, const Cosmos::ConstArrayOfInt &wdat) const { 
			unsigned int qwSize(wdat.size()/2 -1);
			_dataLen.dataWrite(reg, qwSize & 0x0000ffff); // set data len.
			reg.write(_dataLen.getAddr()+1, (qwSize & 0xffff0000) >> 16);
			reg.write(_dataSrc.getAddr()-3, 1); // Trigger memory write operation
			for(int i(0); i < wdat.size(); ++i) {
				unsigned int wval(wdat[i]); // Due to 16bit interface, no possibility for DMA on load.
				_memPort.dataWrite(reg, wval & 0x0000ffff);
				wval >>= 16;
				_memPort.dataWrite(reg, wval & 0x0000ffff);
			}
		}
		void doControlledRd(Core::Register &reg, bool dmaReq, Cosmos::ArrayOfInt &rdat) const { 
			unsigned int qwSize(rdat.size()/2 -1);
			_dataLen.dataWrite(reg, qwSize & 0x0000ffff); // set data len.
			reg.write(_dataLen.getAddr()+1, (qwSize & 0xffff0000) >> 16);
			reg.write(_dataSrc.getAddr()-2, 1); // Trigger memory read operation
			if (dmaReq) {
                if (_burstCnt) { // For XSeries, include burst count programming for our board.
                    unsigned int wsz((rdat.size()*2)-1);
                    reg.write(_burstCnt->getAddr(),   (wsz & 0xffff0000) >> 16); // Upper
                    reg.write(_burstCnt->getAddr()+1, (wsz & 0x0000ffff));       // Lower
                }
				reg.dmaRead(_memPort.getAddr(), rdat); // Trigger memory read operation				
            }
			else
				for(int i(0); i < rdat.size(); ++i) {
					unsigned int rval(_memPort.dataRead(reg) & 0x0000ffff);
					rval |= (_memPort.dataRead(reg) & 0x0000ffff) << 16;
					rdat[i] = rval;
				}
		}

	private: // Disallow copies of any kind.
		HsbMemControl(const HsbMemControl&);
		HsbMemControl &operator=(const HsbMemControl&);
	};
}

void DIGHSBBoard::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace LTXC::XSeries_DIGHSB::BIG;

	RegisterObj *bcnt(0);
	if (Core::TesterBusIf().getSystemConfiguratorName() != "PHX") 
		bcnt = new RegisterObj(getInstrTypeInfo(), "DigHsb", 0x0000ffff, RegisterObj::DoNotTest, 
		                       _myBus.getRegisterTable().getReg(DIGHSB::SCB_BCNT_H), 0, mItr);

	RegisterObj c1Data(getInstrTypeInfo(), "CHAN1", 0xffffffff, RegisterObj::BasicTest, 
					   _myBus.getRegisterTable().getReg(DIGHSB::CH1_MEMPRT_DATA), 0, mItr);
	RegisterObj c1Addr(getInstrTypeInfo(), "CHAN1", 0x0000ffff, RegisterObj::BasicTest, 
					   _myBus.getRegisterTable().getReg(DIGHSB::CH1_MEMDMA_ADDR_L), 0, mItr);
	RegisterObj c1DLen(getInstrTypeInfo(), "CHAN1", 0x0000ffff, RegisterObj::BasicTest, 
					   _myBus.getRegisterTable().getReg(DIGHSB::CH1_MEMDMA_LEN_L), 0, mItr);
	RegisterObj c1DSrc(getInstrTypeInfo(), "CHAN1", 0x00000001, RegisterObj::BasicTest, 
					   _myBus.getRegisterTable().getReg(DIGHSB::CH1_MEMDMA_SRC), 0, mItr);
	hset.insert(TestHydrant("C1_RAM", c1Data, new HsbMemControl(c1Data, c1Addr, c1DLen, c1DSrc, bcnt)));

	RegisterObj c2Data(getInstrTypeInfo(), "CHAN2", 0x0000ffff, RegisterObj::BasicTest, 
					   _myBus.getRegisterTable().getReg(DIGHSB::CH2_MEMPRT_DATA), 0, mItr);
	RegisterObj c2Addr(getInstrTypeInfo(), "CHAN2", 0x0000ffff, RegisterObj::BasicTest, 
					   _myBus.getRegisterTable().getReg(DIGHSB::CH2_MEMDMA_ADDR_L), 0, mItr);
	RegisterObj c2DLen(getInstrTypeInfo(), "CHAN2", 0x0000ffff, RegisterObj::BasicTest, 
					   _myBus.getRegisterTable().getReg(DIGHSB::CH2_MEMDMA_LEN_L), 0, mItr);
	RegisterObj c2DSrc(getInstrTypeInfo(), "CHAN2", 0x00000001, RegisterObj::BasicTest, 
					   _myBus.getRegisterTable().getReg(DIGHSB::CH2_MEMDMA_SRC), 0, mItr);
	hset.insert(TestHydrant("C2_RAM", c2Data, new HsbMemControl(c2Data, c2Addr, c2DLen, c2DSrc, bcnt)));
}

//-----------------------------------------------------------------------
// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
// TODO: read/write tests should be implemented if/when dynamic loading is used
bool DIGHSBBoard::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Configured) {
	        using namespace LTXC::XSeries_DIGHSB::BIG::DIGHSB;
	        Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_myBus);
		reg.write(DCM_REGTST, 0x1936); // Overwrite with debug value
		unsigned int hwr1 = reg.read(SCB_PROM); // Read revision register
		unsigned int dbg1 = reg.read(DCM_REGTST) & 0xFFFF; // Read debug value
		reg.write(DCM_REGTST, 0xa2cf);
		unsigned int hwr2 = reg.read(SCB_PROM); // Read registers again
		unsigned int dbg2 = reg.read(DCM_REGTST) & 0xFFFF;
		alive = ((hwr1 == hwr2) && 
			 (dbg1 == 0x1936) &&
			 (dbg2 == 0xa2cf)); // Make sure everything matches
		alive |= hwc.isSimMode();
	}
	if (str) *str << getStateString(alive);
	return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
// Also sets the FPGA revisions for all FPGAs and CPLDs
void DIGHSBBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	if (isAlive(hwc)) {
	        using namespace LTXC::XSeries_DIGHSB::BIG::DIGHSB;
	        Core::Register &reg(hwc.getRegister());
	        reg.setRegisterBus(_myBus);
		unsigned int designRev = (reg.read(SCB_PROM) >> 8) & 0xFF;
		setFpgaDesignRev(_BI_Fpga, designRev, designRev);
		{
		        reg.read(CPLD1_FW_VER); // Dummy pipeline read.
			unsigned int designRev = (reg.read(CPLD1_FW_VER)) & 0xFF;
			setFpgaDesignRev(_cpld1, designRev, designRev);
		}
		{
		        reg.read(CPLD2_FW_VER); // Dummy pipeline read.
			unsigned int designRev = (reg.read(CPLD2_FW_VER)) & 0xFF;
			setFpgaDesignRev(_cpld2, designRev, designRev);
		}
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

// Instantiate and initialize legacy drivers (occurs 1 time object instance).
void DIGHSBBoard::instantiateDrivers(Core::InstrumentTypeInfo&)
{
	UTL_XInit();
}

//-----------------------------------------------------------------------
// Initalize the DIGHSB (may occur multiple times after power-on).
void DIGHSBBoard::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	if (_state >= Configured) {
		// Make sure the cal data object gets constructed before cal expired
		// checking occurs.
		try { // catch the exception in case of bad calData reference and output the error message
			XseriesBoardCalData &caldata(XseriesBoardCalData::reference(getInstrInfo(), "dighsb", Core::InstrCal::READONLY_CAL));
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
void DIGHSBBoard::selfReset(Core::HWContext &hwc)
{
}

//-----------------------------------------------------------------------
bool DIGHSBBoard::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false;
}

//-----------------------------------------------------------------------
void DIGHSBBoard::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------
void DIGHSBBoard::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------------
