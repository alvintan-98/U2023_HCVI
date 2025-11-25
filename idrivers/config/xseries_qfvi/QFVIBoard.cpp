/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "QFVIBoard.h" // Assure can compile standalone.
#include "testerbus/manager/TesterBusIf.h"
#include "config/xseries_initMgr/UTLXInit.h"
#include "config/xseries_initMgr/XseriesBoardCalData.h"

#include "registers/QFVI.h"

using namespace LTXC;
using Xseries::QFVIBoard;

//-----------------------------------------------------------------------------
QFVIBoard::QFVIBoard(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus)
	: InstrumentModule(iInfo, "QFVI")
	, _BI_Fpga(iInfo, getName()+"_BI")
	, _myBus(rBus)
	, _cpld1(iInfo, "CPLD1", "CH_CPLD"), _cpld2(iInfo, "CPLD2", "CH_CPLD")
	, _cpld3(iInfo, "CPLD3", "CH_CPLD"), _cpld4(iInfo, "CPLD4", "CH_CPLD")
{
	registerFpga(_BI_Fpga);
	_BI_Fpga.setLoadDelay(200000);

	registerFpga(_cpld1);
	registerFpga(_cpld2);
	registerFpga(_cpld3);
	registerFpga(_cpld4);
}

//-----------------------------------------------------------------------------
QFVIBoard::~QFVIBoard()
{
}

//-----------------------------------------------------------------------------
void QFVIBoard::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
    using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace LTXC::XSeries_QFVI::BIG::QFVI;
	rset.insert(RegisterObj(getInstrTypeInfo(), "QFVI", 0x0000ffff, RegisterObj::DiagOnly, 
							_myBus.getRegisterTable().getReg(QFVI_TEST_REG), 
							&_myBus.getRegisterTable().getReg(QFVI_BST_CNT_4), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "QFVI", 0x0000ffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(QFVI_BST_CNT_4),
							&_myBus.getRegisterTable().getReg(QFVI_TEST_REG), mItr));
}

namespace {
    using namespace Core::TestSupport;
    class MeasFifoControl : public BaseHydControlReg {
        const RegisterObj _rdPort;
        const RegisterObj _wrPort;
        const RegisterObj _fifoCsr;
		const RegisterObj *_burstCnt; // Used on Xseries tester.  Built into interface for DMDx.

        ~MeasFifoControl() { } // Only deletable by destroy method.
    public:
        MeasFifoControl(const RegisterObj &rp, const RegisterObj &wp, const RegisterObj &fcsr, const RegisterObj *bcnt):
            _rdPort(rp), _wrPort(wp), _fifoCsr(fcsr), _burstCnt(bcnt) { }

        unsigned int minAccessSize() const { return 1; } // Lower limit is 1 32bit word.
        unsigned int maxMemSize()    const { return 0x07ff; } // 4k-16bit words (2k- 32bit words);
        bool needsControlledWr(bool) const { return true; } // Needs controlled write.
        bool needsControlledRd(bool) const { return true; } // Needs controlled read.

        void initForTest(Core::Register &reg, unsigned int, bool wflg) const {
            if (wflg)
                _fifoCsr.dataWrite(reg, 0x10); // Reset Fifo for new WriteBlock. Hard-coded for ch1 in section.
		}
		unsigned int getWordAccessCount(Core::Register&, unsigned int, unsigned int wsize) const { 
			return wsize; 
		}

		void doControlledWr(Core::Register &reg, bool dmaReq, const Cosmos::ConstArrayOfInt &wdat) const { 
			for(int i(0); i < wdat.size(); ++i) {
				unsigned int wval(wdat[i]); // Due to 16bit interface, no possibility for DMA on load.
				_wrPort.dataWrite(reg, wval & 0x0000ffff);
				wval >>= 16;
				_wrPort.dataWrite(reg, wval & 0x0000ffff);
			}
		}
		void doControlledRd(Core::Register &reg, bool dmaReq, Cosmos::ArrayOfInt &rdat) const { 
			if (dmaReq) {
                if (_burstCnt) { // For XSeries, include burst count programming for our board.
                    unsigned int wsz((rdat.size()*2));
                    reg.write(_burstCnt->getAddr(), (wsz & 0x0000ffff)); // Lower
                }
				reg.dmaRead(_rdPort.getAddr(), rdat); // Trigger memory read operation				
            }
			else
				for(int i(0); i < rdat.size(); ++i) {
					unsigned int rval(_rdPort.dataRead(reg) & 0x0000ffff);
					rval |= (_rdPort.dataRead(reg) & 0x0000ffff) << 16;
					rdat[i] = rval;
				}
		}
        /* Chan 4-1, add 0x100 for chan 5-8
           0x00a   QFVI_CH_CSR_L        = FIFO_RST[7:4] = chan 4-1
           0x070   QFVI_FIFO_STAT_41    = Status.
           0x01c   QFVI_FIFO_CH_1       = Fifo write port
           0x02c   QFVI_FIFO_CH_2       = Fifo write port
           0x03c   QFVI_FIFO_CH_3       = Fifo write port
           0x04c   QFVI_FIFO_CH_4       = Fifo write port

           0x064   QFVI_FIFO_SMPL_CNT_X = # samples in fifo (
           0x068   QFVI_FIFO_X          = Fifo read port.
           0x06c   QFVI_BST_CNT_X       = BurstCount.
           0x080   QFVI_FIFO_WR_DATA_X  = Last value written
        */

    private: // Disallow copies of any kind.
        MeasFifoControl(const MeasFifoControl&);
        MeasFifoControl &operator=(const MeasFifoControl&);
    };
}

void QFVIBoard::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
    using namespace Core::TestSupport;
    ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
    using namespace LTXC::XSeries_QFVI::BIG::QFVI;

	RegisterObj *bcnt1(0);
    if (Core::TesterBusIf().getSystemConfiguratorName() != "PHX") 
        bcnt1 = new RegisterObj(getInstrTypeInfo(), "QFVI", 0x0000ffff, RegisterObj::DoNotTest, 
                                _myBus.getRegisterTable().getReg(QFVI_BST_CNT_1), 0, mItr);

    RegisterObj rport1(getInstrTypeInfo(), "QFVI", 0xffffffff, RegisterObj::BasicTest, 
                       _myBus.getRegisterTable().getReg(QFVI_FIFO_1), 0, mItr);
    RegisterObj wport1(getInstrTypeInfo(), "QFVI", 0xffffffff, RegisterObj::BasicTest, 
                       _myBus.getRegisterTable().getReg(QFVI_FIFO_CH_1), 0, mItr);
    RegisterObj fcsrL (getInstrTypeInfo(), "QFVI", 0xffffffff, RegisterObj::BasicTest, 
                       _myBus.getRegisterTable().getReg(QFVI_CH_CSR_L), 0, mItr);
    hset.insert(TestHydrant("C1_MFIFO", rport1, new MeasFifoControl(rport1, wport1, fcsrL, bcnt1)));

	RegisterObj *bcnt5(0);
    if (Core::TesterBusIf().getSystemConfiguratorName() != "PHX") 
        bcnt5 = new RegisterObj(getInstrTypeInfo(), "QFVI", 0x0000ffff, RegisterObj::DoNotTest, 
                                _myBus.getRegisterTable().getReg(QFVI_BST_CNT_5), 0, mItr);

    RegisterObj rport5(getInstrTypeInfo(), "QFVI", 0xffffffff, RegisterObj::BasicTest, 
                      _myBus.getRegisterTable().getReg(QFVI_FIFO_5), 0, mItr);
    RegisterObj wport5(getInstrTypeInfo(), "QFVI", 0xffffffff, RegisterObj::BasicTest, 
                       _myBus.getRegisterTable().getReg(QFVI_FIFO_CH_5), 0, mItr);
    RegisterObj fcsrH (getInstrTypeInfo(), "QFVI", 0xffffffff, RegisterObj::BasicTest, 
                       _myBus.getRegisterTable().getReg(QFVI_CH_CSR_H), 0, mItr);
    hset.insert(TestHydrant("C5_MFIFO", rport5, new MeasFifoControl(rport5, wport5, fcsrH, bcnt5)));
}

//-----------------------------------------------------------------------
// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
// TODO: read/write tests should be implemented if/when dynamic loading is used
bool QFVIBoard::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Instanciated) {
		Core::Register &reg(hwc.getRegister());
		using namespace XSeries_QFVI::BIG::QFVI; // Set to QFVI-BI register namespace.
		reg.setRegisterBus(_myBus);
		unsigned int sav1 = reg.read(QFVI_TEST_REG);
		reg.write(QFVI_TEST_REG, 0x1936);
		unsigned int hwr1 = reg.read(QFVI_BDID);
		unsigned int dbg1 = reg.read(QFVI_TEST_REG);
		reg.write(QFVI_TEST_REG, 0xa2cf);
		unsigned int hwr2 = reg.read(QFVI_BDID);
		unsigned int dbg2 = reg.read(QFVI_TEST_REG);
		reg.write(QFVI_TEST_REG, sav1);
		alive = ((hwr1 == hwr2) &&
				 ((dbg1 & 0xffff) == 0x1936) &&
				 ((dbg2 & 0xffff) == 0xa2cf));

		alive |= reg.isSimMode();  // Simulator not functional currently.
		if (!alive && (str != 0))
			*str<<std::hex<<"BI("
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
void QFVIBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	if (isAlive(hwc)) {
		Core::Register &reg(hwc.getRegister());
		using namespace XSeries_QFVI::BIG::QFVI;
		reg.setRegisterBus(_myBus);

		unsigned int designRev((reg.read(QFVI_BDEEPROM) & QFVI_BDEEPROM_FPGA_REV)
							   >> QFVI_BDEEPROM_FPGA_REV_OFFSET);
		setFpgaDesignRev(_BI_Fpga, designRev, designRev);
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.

		{
            reg.read(QFVI_REV_1); // Dummy pipeline read.
			unsigned int designRev = (reg.read(QFVI_REV_1)) & 0xFF;
			setFpgaDesignRev(_cpld1, designRev, designRev);
		}
		{
            reg.read(QFVI_REV_2); // Dummy pipeline read.
			unsigned int designRev = (reg.read(QFVI_REV_2)) & 0xFF;
			setFpgaDesignRev(_cpld2, designRev, designRev);
		}
		{
            reg.read(QFVI_REV_3); // Dummy pipeline read.
			unsigned int designRev = (reg.read(QFVI_REV_3)) & 0xFF;
			setFpgaDesignRev(_cpld3, designRev, designRev);
		}
		{
            reg.read(QFVI_REV_4); // Dummy pipeline read.
			unsigned int designRev = (reg.read(QFVI_REV_4)) & 0xFF;
			setFpgaDesignRev(_cpld4, designRev, designRev);
		}
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;
}

// Instantiate and initialize legacy drivers (occurs 1 time object instance).
void QFVIBoard::instantiateDrivers(Core::InstrumentTypeInfo&)
{
	UTL_XInit();
}

//-----------------------------------------------------------------------
// Initalize the QFVI (may occur multiple times after power-on).
void QFVIBoard::selfInit(Core::HWContext &hwc)
{
	if (_state >= Configured) {
		// Make sure the cal data object gets constructed before cal expired
		// checking occurs.
		try { // catch the exception in case of bad calData reference and output the error message
			XseriesBoardCalData &caldata(XseriesBoardCalData::reference(getInstrInfo(), "qfvi", Core::InstrCal::READONLY_CAL));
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
void QFVIBoard::selfReset(Core::HWContext &hwc)
{
}

//-----------------------------------------------------------------------
bool QFVIBoard::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false;
}

//-----------------------------------------------------------------------------
