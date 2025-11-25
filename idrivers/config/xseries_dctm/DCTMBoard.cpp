/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "DCTMBoard.h" // 1st include to assure can compile standalone.
#include "config/xseries_initMgr/UTLXInit.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "testerbus/manager/TesterBusIf.h"
#include "config/xseries_initMgr/XseriesBoardCalData.h"

#include "registers/DCTM.h"

using namespace LTXC;
using Xseries::DCTMBoard;

//-----------------------------------------------------------------------------
DCTMBoard::DCTMBoard(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus, Core::IdEeprom *id) :
	InstrumentModule(iInfo, "DCTM"),
	_hydraFpga(iInfo, "Hydra"),
	_myBus(rBus), _brdId(!id?iInfo.getId():id->getId()), _idEp(id)
{
	registerFpga(_hydraFpga);
	_hydraFpga.setLoadDelay(200000);
}

//-----------------------------------------------------------------------------
DCTMBoard::~DCTMBoard()
{
}

//-----------------------------------------------------------------------------
namespace {
	// TODO fill in
}

//-----------------------------------------------------------------------
void DCTMBoard::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace LTXC::XSeries_DCTM::BIG::DCTM;
	rset.insert(RegisterObj(getInstrTypeInfo(), "DCTM", 0x0000ffff, RegisterObj::DiagOnly, 
							_myBus.getRegisterTable().getReg(DCTM_TEST_REG), 
							&_myBus.getRegisterTable().getReg(DCTM_THMD_ACCUM_W0), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "DCTM", 0x0000ffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(DCTM_THMD_ACCUM_W0),
							&_myBus.getRegisterTable().getReg(DCTM_TEST_REG), mItr));

	rset.insert(RegisterObj(getInstrTypeInfo(), "DCTM", 0x0000ffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(DCTM_CH_ST_SG_FREQ_DIV_W1),
							&_myBus.getRegisterTable().getReg(DCTM_CH_ST_SG_FREQ_DIV), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "DCTM", 0x0000ffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(DCTM_CH_ST_SG_FREQ_DIV), 
							&_myBus.getRegisterTable().getReg(DCTM_CH_ST_SG_FREQ_DIV_W1), mItr));
}

//-----------------------------------------------------------------------
namespace {
	using namespace Core::TestSupport;
	class DctmMemControl : public BaseHydControlReg {
		const RegisterObj _memPort;
		const RegisterObj _memAddr;
		const RegisterObj *_burstCnt; // Used on Xseries tester.  Built into interface for DMDx.

		~DctmMemControl() { } // Only deletable by destroy method.
	public:
		DctmMemControl(const RegisterObj &port, const RegisterObj &addr, const RegisterObj *bcnt):
			_memPort(port), _memAddr(addr), _burstCnt(bcnt) { }

		unsigned int minAccessSize() const { return 2; } // Block size is 64 bits.
		unsigned int maxMemSize()    const { return 0xffffff; } // 24bit address.
		bool needsControlledWr(bool) const { return true; } // Needs controlled write.
		bool needsControlledRd(bool) const { return true; } // Needs controlled read.

		void initForTest(Core::Register &reg, unsigned int baseAddr, bool) const {
			_memAddr.dataWrite(reg, baseAddr & 0x0000ffff); // set memaddr
			reg.write(_memAddr.getAddr()+1, (baseAddr & 0xffff0000) >> 16);
		}
		unsigned int getWordAccessCount(Core::Register&, unsigned int, unsigned int wsize) const { 
			return wsize; 
		}

		void doControlledWr(Core::Register &reg, bool dmaReq, const Cosmos::ConstArrayOfInt &wdat) const { 
			unsigned int qwSize(wdat.size()/2 -1);
			for(int i(0); i < wdat.size(); ++i) {
				unsigned int wval(wdat[i]); // Due to 16bit interface, no possibility for DMA on load.
				_memPort.dataWrite(reg, wval & 0x0000ffff);
				wval >>= 16;
				_memPort.dataWrite(reg, wval & 0x0000ffff);
			}
		}
		void doControlledRd(Core::Register &reg, bool dmaReq, Cosmos::ArrayOfInt &rdat) const { 
			unsigned int qwSize(rdat.size()/2 -1);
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
		DctmMemControl(const DctmMemControl&);
		DctmMemControl &operator=(const DctmMemControl&);
	};
}

void DCTMBoard::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace LTXC::XSeries_DCTM::BIG::DCTM;

	RegisterObj *bcnt(0);
	if (Core::TesterBusIf().getSystemConfiguratorName() != "PHX") 
		bcnt = new RegisterObj(getInstrTypeInfo(), "AUDIO", 0x0000ffff, RegisterObj::DoNotTest, 
		                       _myBus.getRegisterTable().getReg(DCTM_BD_BCNT_H), 0, mItr);

	RegisterObj dport(getInstrTypeInfo(), "DCTM", 0xffffffff, RegisterObj::BasicTest, 
					  _myBus.getRegisterTable().getReg(DCTM_MEM_DAT_W0), 0, mItr);
	RegisterObj daddr(getInstrTypeInfo(), "DCTM", 0xffffffff, RegisterObj::BasicTest, 
					  _myBus.getRegisterTable().getReg(DCTM_CPU_START_ADDR_W1), 0, mItr);
	hset.insert(TestHydrant("HYDRA_MEM", dport, new DctmMemControl(dport, daddr, bcnt)));
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
// TODO: read/write tests should be implemented if/when dynamic loading is used
bool DCTMBoard::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Instanciated) {
		Core::Register &reg(hwc.getRegister());
		using namespace XSeries_DCTM::BIG::DCTM; // Set to Hydra register namespace.
		reg.setRegisterBus(_myBus);
		unsigned int sav1 = reg.read(DCTM_TEST_REG);
		reg.write(DCTM_TEST_REG, 0x5c32);  // Try to talk to SDU fpga regs.
		unsigned int hwr1 = reg.read(DCTM_BDID);
		unsigned int dbg1 = reg.read(DCTM_TEST_REG);
		reg.write(DCTM_TEST_REG, 0xa941);
		unsigned int hwr2 = reg.read(DCTM_BDID);
		unsigned int dbg2 = reg.read(DCTM_TEST_REG);
		reg.write(DCTM_TEST_REG, sav1);
		alive = ((hwr1 == hwr2) &&
				 ((dbg1 & 0xffff) == 0x5c32) &&
				 ((dbg2 & 0xffff) == 0xa941));

		alive |= reg.isSimMode();  // Simulator not functional currently.
		if (!alive && (str != 0))
			*str<<std::hex<<"HYDRA("
				<<sav1<<","
				<<hwr1<<","<<dbg1<<","
				<<hwr2<<","<<dbg2<<") "<<std::dec;
	}
	if (str) *str << getStateString(alive);
	return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
// Also sets the FPGA revisions for all FPGAs and CPLDs
void DCTMBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	if (isAlive(hwc)) {
		Core::Register &reg(hwc.getRegister());
		using namespace XSeries_DCTM::BIG::DCTM; // Set to Hydra register namespace.
		reg.setRegisterBus(_myBus);
		unsigned int designRev((reg.read(DCTM_BDEEPROM) & DCTM_BDEEPROM_FPGA_REVISION)
							   >> DCTM_BDEEPROM_FPGA_REVISION_OFFSET);
		setFpgaDesignRev(_hydraFpga, designRev, designRev);
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

// Instantiate and initialize legacy drivers (occurs 1 time object instance).
void DCTMBoard::instantiateDrivers(Core::InstrumentTypeInfo&)
{
	UTL_XInit();
}

//-----------------------------------------------------------------------
// Initalize the DCTM (may occur multiple times after power-on).
void DCTMBoard::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);
	if (_state >= Configured) {
		// Make sure the cal data object gets constructed before cal expired
		// checking occurs.
		try { // catch the exception in case of bad calData reference and output the error message
			XseriesBoardCalData &caldata(XseriesBoardCalData::reference(getInstrInfo(), "dctm", Core::InstrCal::READONLY_CAL));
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
void DCTMBoard::selfReset(Core::HWContext &hwc)
{
    Core::Register &reg(hwc.getRegister());
    using namespace XSeries_DCTM::BIG::DCTM; // Set to BI Fpga register namespace.
    reg.setRegisterBus(_myBus);
    reg.write(DCTM_BRD_CSR, (DCTM_BRD_CSR_RST_DC_FPGA));

    int slotId = getSlotId();
    

}

//-----------------------------------------------------------------------
bool DCTMBoard::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false;
}

//-----------------------------------------------------------------------
