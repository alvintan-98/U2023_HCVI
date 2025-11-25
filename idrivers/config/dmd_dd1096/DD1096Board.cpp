/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "DD1096Board.h" // Assure can compile standalone.
#include "dmd_initMgr/UTLDMDInit.h"
#include "config/infrastructures/DmdInfrastruc/globals/DmdResourceHelper.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include "DD1096BoardCalData.h"

#include "registers/DPIN96.h"

using namespace LTXC;
using Diamond::DD1096Board;

namespace {
	//**** Map setup moved to DD1096BIModule **** 
}

//-----------------------------------------------------------------------------
DD1096Board::DD1096Board(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus, Core::PciDevice &pci, Core::IdEeprom *id) :
	InstrumentModule(iInfo, "DD1096"),
	_IC_Fpga(iInfo, getName()+"_IC"),
	_MC_1_Fpga(iInfo, getName()+"_MC"),
	_MC_2_Fpga(iInfo, getName()+"_MC"),
	_myBus(rBus), _brdId(!id?iInfo.getId():id->getId()), _pci(pci), _idEp(id), _mMeg(0)
{
	registerFpga(_IC_Fpga);
	registerFpga(_MC_1_Fpga);
	registerFpga(_MC_2_Fpga);

        if (atoi(_brdId.variationId().c_str()) >= 50)
                _mMeg = 64;
        else
                _mMeg = 32;

	int pollerMode(Cosmos::EnvAccess::getInt("CPID_STATPOLL_DPIN", 0xff)); // Default is all on.
	using namespace DMD_DPIN96::DMD;
	// HwRegisterStatus items must use atomic register access (non-Page) HW access.
	if (pollerMode & 0x01) // Poll BI
		rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, DPIN96_BI::BI_ALRM, 
														   0x4000000, 0, true, "BI::ALARM_FAULT"));
	if (pollerMode & 0x02) // Poll IC
		rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, DPIN96_IC_32MEG::IC_FIFO_STATUS, 
														   0x200, 0, false, "IC::FIFO_OVERFLOW"));
	if (pollerMode & 0x10) { // Poll VMC0 
		rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, DPIN96_VMC::VMC_VGEN_STAT_0, 
														   0x200, 0,true, "VMC0::PAT_TIMEOUT"));
		rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, DPIN96_VMC::VMC_VGEN_STAT_0, 
														   0x100000, 0,true, "VMC0::PAT_FAIL"));
	}
	if (pollerMode & 0x20) { // Poll VMC1
		rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, DPIN96_VMC::VMC_VGEN_STAT_1, 
														   0x200, 0,true, "VMC1::PAT_TIMEOUT"));
		rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, DPIN96_VMC::VMC_VGEN_STAT_1, 
														   0x100000, 0,true, "VMC1::PAT_FAIL"));
	}
	if (pollerMode & 0x40)  // Poll OMNI0
		rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, DPIN96_OMNI::PG_STAT_0, 
														   DPIN96_OMNI::PG_STAT_0_PG_BUSY, 0,true, "OMNI0:PG_BUSY"));
	if (pollerMode & 0x80)  // Poll OMNI1
		rBus.registerStatusItem(new Core::HwRegisterStatus(rBus, DPIN96_OMNI::PG_STAT_1, 
														   DPIN96_OMNI::PG_STAT_1_PG_BUSY, 0,true, "OMNI1:PG_BUSY"));
}

//-----------------------------------------------------------------------------
DD1096Board::~DD1096Board()
{
}

//-----------------------------------------------------------------------------
void DD1096Board::constructJtagChain(Core::JTagPort &chain)
{
	// Construct the JTag devices on each chain.

	// Diamond IC
	Core::JTagDevice *ic_jdev = new Core::JTagDevice(chain, "IC", 1, Core::JTagDevice::getControl("EP2S"));
	Core::JTagDevice *mc_1_jdev = new Core::JTagDevice(chain, "MC_1", 2, Core::JTagDevice::getControl("EP2S"));
	Core::JTagDevice *mc_2_jdev = new Core::JTagDevice(chain, "MC_2", 3, Core::JTagDevice::getControl("EP2S"));
	if(ic_jdev)
		_IC_Fpga.setJTagDevice(*ic_jdev);
	if(mc_1_jdev)
		_MC_1_Fpga.setJTagDevice(*mc_1_jdev);
	if(mc_2_jdev)
		_MC_2_Fpga.setJTagDevice(*mc_2_jdev);
	// No FPGA required since we do not want to reprogram this device with software release updates.
	new Core::JTagDevice(chain, "IC-MC_FLASH", 4, Core::JTagDevice::getControl("MAX7K"));
}

//-----------------------------------------------------------------------
void DD1096Board::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace DMD_DPIN96::DMD;
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0xffffffff, RegisterObj::DiagOnly, 
							_myBus.getRegisterTable().getReg(DPIN96_BI::BI_LB_CHK), 0, mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "IC", 0xffffffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(DPIN96_IC::IC_SCOP_TP1),
							&_myBus.getRegisterTable().getReg(DPIN96_IC::IC_SCOP_TP2), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "IC", 0xffffffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(DPIN96_IC::IC_SCOP_TP2),
							&_myBus.getRegisterTable().getReg(DPIN96_IC::IC_SCOP_TP1), mItr));

	rset.insert(RegisterObj(getInstrTypeInfo(), "VMC0", 0xffffffff, RegisterObj::DiagOnly, 
							_myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_TEST_REG_0),
							&_myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_CGEN_ARM_ADDR_0), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "VMC0", ((64 == _mMeg)?0x03ffffff:0x01ffffff), RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_CGEN_ARM_ADDR_0),
							&_myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_TEST_REG_0), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "VMC1", 0xffffffff, RegisterObj::DiagOnly, 
							_myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_TEST_REG_1),
							&_myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_CGEN_ARM_ADDR_1), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "VMC1", ((64 == _mMeg)?0x03ffffff:0x01ffffff), RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_CGEN_ARM_ADDR_1),
							&_myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_TEST_REG_1), mItr));

	rset.insert(RegisterObj(getInstrTypeInfo(), "OMN0", 0xffffffff, RegisterObj::DiagOnly, 
							_myBus.getRegisterTable().getReg(DPIN96_OMNI::PG_FLG_EN0_0),
							&_myBus.getRegisterTable().getReg(DPIN96_OMNI::PG_FLG0_0), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "OMN0", 0xffffffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(DPIN96_OMNI::PG_FLG0_0),
							&_myBus.getRegisterTable().getReg(DPIN96_OMNI::PG_FLG_EN0_0), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "OMN1", 0xffffffff, RegisterObj::DiagOnly, 
							_myBus.getRegisterTable().getReg(DPIN96_OMNI::PG_FLG_EN0_1),
							&_myBus.getRegisterTable().getReg(DPIN96_OMNI::PG_FLG0_1), mItr));
	rset.insert(RegisterObj(getInstrTypeInfo(), "OMN1", 0xffffffff, RegisterObj::BasicTest, 
							_myBus.getRegisterTable().getReg(DPIN96_OMNI::PG_FLG0_1),
							&_myBus.getRegisterTable().getReg(DPIN96_OMNI::PG_FLG_EN0_1), mItr));

	// add in the ErrorSync register using a Write BI_FW_REV=1.
	rset.insert(RegisterObj(getInstrTypeInfo(), "BI", 0x0000001, RegisterObj::WrErrSync, 
							_myBus.getRegisterTable().getReg(DPIN96_BI::BI_FW_REV)));
}

//-----------------------------------------------------------------------
namespace {
	using namespace Core::TestSupport;
	class VmcClcAddrReg : public BasicMemAddrReg {
		const RegisterObj _csrReg;
		const RegisterObj _incReg;

		~VmcClcAddrReg() {		// Only deletable by destroy method.
		}
	public:
		VmcClcAddrReg(const RegisterObj &areg, const RegisterObj &csr, const RegisterObj &ainc, unsigned int msz):
			BasicMemAddrReg(areg, msz), _csrReg(csr), _incReg(ainc) {
		}

		void initForTest(Core::Register &reg, unsigned int addr, bool wflg) const {
			_csrReg.dataWrite(reg, 0x8000);	// Reset CLC memory interface.
			_csrReg.dataWrite(reg, 0x0083);	// Set for auto flush/fill.
			_incReg.dataWrite(reg, 0x11);	// Set to auto-inc on DirectAccess0 usage.
			addr &= _maxSize;
			_addrReg.dataWrite(reg, addr);
		}

		unsigned int getWordAccessCount(Core::Register &reg, unsigned int startAddr,
										unsigned int writeSize) const {
			_csrReg.dataWrite(reg, 0x200);	// Trigger a flush to assure last data is written to memory.
			return BasicMemAddrReg::getWordAccessCount(reg, startAddr, writeSize);
		}

	private: // Disallow copies of any kind.
		VmcClcAddrReg(const VmcClcAddrReg&);
		VmcClcAddrReg &operator=(const VmcClcAddrReg&);
	};

	class VmcDcmScram : public BaseHydControlReg {
		const RegisterObj _vmcDcmCsr;
		const RegisterObj _vmcDcmSStrt;
		const RegisterObj _vmcDcmSStop;
		const RegisterObj _vmcClcCsr;
		const RegisterObj _vmcClcPtr;
		const RegisterObj _vmcClcPInc;
		const RegisterObj _vmcClcDat0;
		const RegisterObj _icDcmCsr0;
		const RegisterObj _icDcmCsr1;
		const RegisterObj _icDcmTrCsr;
		const RegisterObj _icDcmCurLen;

		class VmcDcmAutoClear {
			const VmcDcmScram &_par;
			Core::Register &_reg;
		public:
			VmcDcmAutoClear(const VmcDcmScram &p, Core::Register &r): _par(p), _reg(r) {
				_par._vmcDcmCsr.dataWrite(_reg, 0x100000); // Reset VMC_DCM
			}
			~VmcDcmAutoClear() { // Assure VMC_DCM is reset even if exception
				_par._vmcDcmCsr.dataWrite(_reg, 0x100000); // Reset VMC_DCM
			}
		private: // Disallow copies of any kind.
			VmcDcmAutoClear(const VmcDcmAutoClear&);
			VmcDcmAutoClear &operator=(const VmcDcmAutoClear&);
		};

		~VmcDcmScram() { } // Only deletable by destroy method.
	public:
		VmcDcmScram(const RegisterObj &dCsr, const RegisterObj &sStr, const RegisterObj &sStp,
					const RegisterObj &lCsr, const RegisterObj &lPtr, const RegisterObj &lInc, const RegisterObj &lDat,
					const RegisterObj &iCsr, const RegisterObj &iSel, const RegisterObj &iMod, const RegisterObj &iLen):
			_vmcDcmCsr(dCsr), _vmcDcmSStrt(sStr), _vmcDcmSStop(sStp),
			_vmcClcCsr(lCsr), _vmcClcPtr(lPtr), _vmcClcPInc(lInc), _vmcClcDat0(lDat),
			_icDcmCsr0(iCsr), _icDcmCsr1(iSel), _icDcmTrCsr(iMod), _icDcmCurLen(iLen) { }

		unsigned int minAccessSize() const { return 3; } // Capture mem is 96bits (3 words) wide.
		unsigned int maxMemSize()    const { return _vmcClcPtr.getMask()*minAccessSize(); }
		bool needsControlledWr(bool) const { return true; } // Needs controlled write.
		bool needsControlledRd(bool) const { return true; } // Needs controlled read.

		void initForTest(Core::Register &reg, unsigned int baseAddr, bool wflg) const {
			if (wflg) { // Doing load setup
				_vmcClcCsr.dataWrite(reg, 0x8000);	// Reset CLC memory interface.
				_vmcClcCsr.dataRead(reg); // Dummy read to assure processed.
				_vmcClcCsr.dataWrite(reg, 0x83);	// Set to auto fill/flush.
			}
			else { // Doing read setup, Set to VCM 0/1 in 32bit mode.
				_icDcmCsr1.dataWrite(reg, 0x100 | ((_vmcDcmCsr.getAddr() & 0x400000)?9:8));
				_icDcmTrCsr.dataWrite(reg, 1); // Raw 96bit mode.
			}
			_vmcClcPtr.dataWrite(reg, baseAddr); // Set Base address pointer.
			_vmcClcPInc.dataWrite(reg, 0x44); // Auto inc on word2 access.
		}
		unsigned int getWordAccessCount(Core::Register&, unsigned int, unsigned int wsize) const { 
			return wsize; 
		}

		void doControlledWr(Core::Register &reg, bool dmaReq, const Cosmos::ConstArrayOfInt &wdat) const { 
			int j(0);
			for(int i(0); i < wdat.size(); ++i) { // No possibility for DMA on load.
				reg.write(_vmcClcDat0.getAddr()+j*8, wdat[i]);
				if (++j > 2) j = 0;
			}
			_vmcClcCsr.dataWrite(reg, 0x200); // Flush remainder.
		}
		void doControlledRd(Core::Register &reg, bool dmaReq, Cosmos::ArrayOfInt &rdat) const { 
			unsigned int strVec(_vmcClcPtr.dataRead(reg));
			if (dmaReq) {
				for(unsigned int rpos(0); rpos < rdat.size(); ) {
					unsigned int rsize(rdat.size() - rpos);
					VmcDcmAutoClear autoClr(*this, reg); // Reset VMC_DCM
					_vmcDcmSStrt.dataWrite(reg, strVec); // Set start/stop
					_vmcDcmSStop.dataWrite(reg, _vmcDcmSStop.getMask());
					_vmcDcmCsr.dataWrite(reg, 0x208000); // Select all data, start search.
					
					Cosmos::ArrayOfInt rsec(&rdat[rpos], rsize, false);
					reg.dmaRead(_icDcmCsr0.getAddr(), rsec);
					unsigned int rdByte(_icDcmCurLen.dataRead(reg));
					unsigned int vecCnt(rdByte/12); // 96bit mode must read in multiples of 12bytes.
					if (!vecCnt) break;	// Error, terminate loop.
					strVec += vecCnt;
					rpos   += (vecCnt *3);
				}
			}
			else { // Non dma, simple read directly from capture memory with manual incs.
				int j(0);
				for(int i(0); i < rdat.size(); ++i) {
					rdat[i] = reg.read(_vmcClcDat0.getAddr()+j*8);
					if (++j > 2) j = 0;
				}
			}
		}

	private: // Disallow copies of any kind.
		VmcDcmScram(const VmcDcmScram&);
		VmcDcmScram &operator=(const VmcDcmScram&);
	};

	// VMC control register for LFSR support.
	class VmcLfsrHydCtrlReg : public Core::TestSupport::BaseHydControlReg {
		~VmcLfsrHydCtrlReg() {} // Only deletable by destroy method.
	public:
		VmcLfsrHydCtrlReg(const Core::TestSupport::RegisterObj &dreg, 
						  const Core::TestSupport::RegisterObj &creg, unsigned int statMsk):
			_lfsrDat(dreg), _lfsrCsr(creg), _statusMsk(statMsk) { }
		bool isLfsr() const { return true; }
		unsigned int nextValue(unsigned int currVal) const {
			int lsb = currVal & 0x00000001; // lfsr[0]
			lsb ^= (((currVal & 0x00000002) == 0) ? 0 : 1); // lfsr[1]
			lsb ^= (((currVal & 0x00200000) == 0) ? 0 : 1); // lfsr[21]
			lsb ^= (((currVal & 0x80000000) == 0) ? 0 : 1); // lfsr[31]
			return (currVal<<1)+lsb;
		}
		void initForTest(Core::Register &reg, unsigned int seed, bool) const {
			// Clear the LFSR error for start of test, the seed has already been written.
			reg.read(_lfsrCsr.getAddr()); // Dummy read to help with "ChipScope" arming for error capture.
			reg.write(_lfsrDat.getAddr(), seed); // Set seed and
			reg.write(_lfsrCsr.getAddr(), _statusMsk); // clear errors for start of test.
		}
		bool getErrorStatus(Core::Register &reg) const {
			return (reg.read(_lfsrCsr.getAddr()) & _statusMsk) != 0;
		}
		unsigned int maxMemSize() const { return 0xffffffff; }
	private:
		const Core::TestSupport::RegisterObj _lfsrDat;
		const Core::TestSupport::RegisterObj _lfsrCsr;
		unsigned int _statusMsk;
		// Disallow copies of any kind.
		VmcLfsrHydCtrlReg(const VmcLfsrHydCtrlReg&);
		VmcLfsrHydCtrlReg &operator=(const VmcLfsrHydCtrlReg&);
	};

	enum { lclVMC_VLC_CSR_LFSR_ERR = 0x2000,
		   lclVMC_VLC_LFSR_0 = 0x0084088,
		   lclVMC_VLC_LFSR_1 = 0x0484088 };
	const XDB::RegisterInfo _regVMC_VLC_LFSR_0("VMC_VLC_LFSR_0", lclVMC_VLC_LFSR_0, 0, 0xffffffff);
	const XDB::RegisterInfo _regVMC_VLC_LFSR_1("VMC_VLC_LFSR_1", lclVMC_VLC_LFSR_1, 0, 0xffffffff);
}

void DD1096Board::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
	using namespace Core::TestSupport;
	ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));
	using namespace DMD_DPIN96::DMD;

	RegisterObj vmc0Ptr(getInstrTypeInfo(), "VMC0",((64 == _mMeg) ? 0x03ffffff : 0x01ffffff), RegisterObj::DoNotTest, 
					   _myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_CLC_PTR_0), 0, mItr);
	RegisterObj vmc0Csr(getInstrTypeInfo(), "VMC0", 0xffffffff, RegisterObj::DoNotTest, 
						_myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_CLC_CSR_0), 0, mItr);
	RegisterObj vmc0Ainc(getInstrTypeInfo(), "VMC0", 0xffffffff, RegisterObj::DoNotTest, 
						 _myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_CLC_AUTO_INC_0), 0, mItr);
	RegisterObj vmc0Data(getInstrTypeInfo(), "VMC0", 0xffffffff, RegisterObj::MemoryPort, 
						 _myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_CLC_DIRECT_ACCESS_0_0), 0, mItr);
	hset.insert(TestHydrant("VMC0_RAM", vmc0Data, new VmcClcAddrReg(vmc0Ptr, vmc0Csr, vmc0Ainc, ((64 == _mMeg) ? 0x3ffffff : 0x1ffffff))));

	RegisterObj vmc1Ptr(getInstrTypeInfo(), "VMC1", ((64 == _mMeg) ? 0x03ffffff : 0x01ffffff), RegisterObj::DoNotTest, 
					   _myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_CLC_PTR_1), 0, mItr);
	RegisterObj vmc1Csr(getInstrTypeInfo(), "VMC1", 0xffffffff, RegisterObj::DoNotTest, 
						_myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_CLC_CSR_1), 0, mItr);
	RegisterObj vmc1Ainc(getInstrTypeInfo(), "VMC1", 0xffffffff, RegisterObj::DoNotTest, 
						 _myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_CLC_AUTO_INC_1), 0, mItr);
	RegisterObj vmc1Data(getInstrTypeInfo(), "VMC1", 0xffffffff, RegisterObj::MemoryPort, 
						 _myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_CLC_DIRECT_ACCESS_0_1), 0, mItr);
	hset.insert(TestHydrant("VMC1_RAM", vmc1Data, new VmcClcAddrReg(vmc1Ptr, vmc1Csr, vmc1Ainc, ((64 == _mMeg) ? 0x3ffffff : 0x1ffffff))));

	// DPin Capture memory DMA unloader (scrambler).
	RegisterObj icDcmCsr(getInstrTypeInfo(), "IC", 0x00003fff, RegisterObj::DoNotTest, 
						 _myBus.getRegisterTable().getReg(DPIN96_IC::IC_DCM_SCRAM_CSR0), 0, mItr);
	RegisterObj icDcmSel(getInstrTypeInfo(), "IC", 0x000003ff, RegisterObj::DoNotTest, 
						 _myBus.getRegisterTable().getReg(DPIN96_IC::IC_DCM_SCRAM_CSR1), 0, mItr);
	RegisterObj icDcmMod(getInstrTypeInfo(), "IC", 0x000f003f, RegisterObj::DoNotTest, 
						 _myBus.getRegisterTable().getReg(DPIN96_IC::IC_DCM_TRANSFER_CSR0), 0, mItr);
	RegisterObj icXfrLen(getInstrTypeInfo(), "IC", 0x000ffff8, RegisterObj::DoNotTest, 
						 _myBus.getRegisterTable().getReg(DPIN96_IC::IC_DCM_SCRAM_CURR_LENGTH), 0, mItr);

	RegisterObj vmc0DCsr(getInstrTypeInfo(), "VMC0", 0xffffffff, RegisterObj::DoNotTest, 
						 _myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_DCM_CSR_0), 0, mItr);
	RegisterObj vmc0DStr(getInstrTypeInfo(), "VMC0", ((64 == _mMeg) ? 0x03ffffff : 0x01ffffff), RegisterObj::DoNotTest, 
						 _myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_DCM_RANGE_START_0), 0, mItr);
	RegisterObj vmc0DStp(getInstrTypeInfo(), "VMC0", ((64 == _mMeg) ? 0x03ffffff : 0x01ffffff), RegisterObj::DoNotTest, 
						 _myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_DCM_RANGE_STOP_0), 0, mItr);
	hset.insert(TestHydrant("VMC0_DCM", vmc0DCsr, new VmcDcmScram(vmc0DCsr,vmc0DStr,vmc0DStp,
																  vmc0Csr, vmc0Ptr, vmc0Ainc,vmc0Data, 
																  icDcmCsr,icDcmSel,icDcmMod,icXfrLen)));

	RegisterObj vmc1DCsr(getInstrTypeInfo(), "VMC1", 0xffffffff, RegisterObj::DoNotTest, 
						 _myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_DCM_CSR_1), 0, mItr);
	RegisterObj vmc1DStr(getInstrTypeInfo(), "VMC1", ((64 == _mMeg) ? 0x03ffffff : 0x01ffffff), RegisterObj::DoNotTest, 
						 _myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_DCM_RANGE_START_1), 0, mItr);
	RegisterObj vmc1DStp(getInstrTypeInfo(), "VMC1", ((64 == _mMeg) ? 0x03ffffff : 0x01ffffff), RegisterObj::DoNotTest, 
						 _myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_DCM_RANGE_STOP_1), 0, mItr);
	hset.insert(TestHydrant("VMC1_DCM", vmc1DCsr, new VmcDcmScram(vmc1DCsr,vmc1DStr,vmc1DStp,
																  vmc1Csr, vmc1Ptr, vmc1Ainc,vmc1Data,
																  icDcmCsr,icDcmSel,icDcmMod,icXfrLen)));

	const XDB::RegisterInfo *_vmcLfsr0(_myBus.getRegisterTable().findReg(lclVMC_VLC_LFSR_0));
	const XDB::RegisterInfo *_vmcLfsr1(_myBus.getRegisterTable().findReg(lclVMC_VLC_LFSR_1));
	if (!_vmcLfsr0) _vmcLfsr0 = &_regVMC_VLC_LFSR_0;
	if (!_vmcLfsr1) _vmcLfsr1 = &_regVMC_VLC_LFSR_1;
	RegisterObj v0LfsrDat(getInstrTypeInfo(), "VMC0", 0xffffffff, RegisterObj::MemoryPort, *_vmcLfsr0, 0, mItr);
	RegisterObj v0LfsrCsr(getInstrTypeInfo(), "VMC0", 0, RegisterObj::AddrPointer+RegisterObj::DoNotTest,
						  _myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_VLC_CSR_0), 0, mItr);
	HydControlReg v0LfsrHyd(new VmcLfsrHydCtrlReg(v0LfsrDat, v0LfsrCsr, lclVMC_VLC_CSR_LFSR_ERR));
	hset.insert(TestHydrant("VMC0_LFSR", v0LfsrDat, v0LfsrHyd));

	RegisterObj v1LfsrDat(getInstrTypeInfo(), "VMC1", 0xffffffff, RegisterObj::MemoryPort, *_vmcLfsr1, 0, mItr);
	RegisterObj v1LfsrCsr(getInstrTypeInfo(), "VMC1", 0, RegisterObj::AddrPointer+RegisterObj::DoNotTest,
						  _myBus.getRegisterTable().getReg(DPIN96_VMC::VMC_VLC_CSR_1), 0, mItr);
	HydControlReg v1LfsrHyd(new VmcLfsrHydCtrlReg(v1LfsrDat, v1LfsrCsr, lclVMC_VLC_CSR_LFSR_ERR));
	hset.insert(TestHydrant("VMC1_LFSR", v1LfsrDat, v1LfsrHyd));

	RegisterObj icVPRam(getInstrTypeInfo(), "IC", 0x00ffffff, RegisterObj::MemoryPort, 
						 _myBus.getRegisterTable().getReg(DPIN96_IC::IC_VP_MAP_RAM), 0, mItr);
	hset.insert(TestHydrant("IC_VPRAM", icVPRam, new MemBlkHydCtrl(0x7fff)));

	RegisterObj omni0VPRam(getInstrTypeInfo(), "OMNI0", 0x00ffffff, RegisterObj::MemoryPort, 
						   _myBus.getRegisterTable().getReg(DPIN96_OMNI::OM_VP_RAM0_0), 0, mItr);
	hset.insert(TestHydrant("OMNI0_VPRAM", omni0VPRam, new MemBlkHydCtrl(0x3fff)));

	RegisterObj omni1VPRam(getInstrTypeInfo(), "OMNI1", 0x00ffffff, RegisterObj::MemoryPort, 
						   _myBus.getRegisterTable().getReg(DPIN96_OMNI::OM_VP_RAM0_1), 0, mItr);
	hset.insert(TestHydrant("OMNI1_VPRAM", omni1VPRam, new MemBlkHydCtrl(0x3fff)));
}

//-----------------------------------------------------------------------
namespace {
	bool _checkAlive(Core::Register &reg, std::ostream *str) {
		using namespace DMD_DPIN96::DMD;
		unsigned int saveReg = reg.read(DPIN96_IC::IC_SCOP_TP2); // Save to restore later
		reg.write(DPIN96_IC::IC_SCOP_TP2, 0x193600 | (saveReg & 0xFF)); // Overwrite with debug value
		unsigned int hwr1 = reg.read(DPIN96_IC::IC_FW_REV); // Read revision register
		unsigned int dbg1 = reg.read(DPIN96_IC::IC_SCOP_TP2); // Read debug value
		reg.write(DPIN96_IC::IC_SCOP_TP2, 0xa2cf00 | (saveReg & 0xFF));
		unsigned int hwr2 = reg.read(DPIN96_IC::IC_FW_REV); // Read registers again
		unsigned int dbg2 = reg.read(DPIN96_IC::IC_SCOP_TP2);
		reg.write(DPIN96_IC::IC_SCOP_TP2, saveReg); // Restore
		bool alive = ((hwr1 == hwr2) && 
					  (dbg1 == (0x193600 | (saveReg & 0xFF))) &&
					  (dbg2 == (0xa2cf00 | (saveReg & 0xFF)))); // Make sure everything matches
		if (!alive && (str != 0))
			*str<<std::hex<<"IC("
				<<saveReg<<","
				<<hwr1<<","<<dbg1<<","
				<<hwr2<<","<<dbg2<<") "<<std::dec;
		
		if (alive) { // Do VMC 0 read.
			reg.write(DPIN96_VMC::VMC_TEST_REG_0, 0x1936); // Overwrite with debug value
			hwr1 = reg.read(DPIN96_VMC::VMC_FW_REV_0); // Read revision register
			dbg1 = reg.read(DPIN96_VMC::VMC_TEST_REG_0); // Read debug value
			reg.write(DPIN96_VMC::VMC_TEST_REG_0, 0xa2cf);
			hwr2 = reg.read(DPIN96_VMC::VMC_FW_REV_0); // Read registers again
			dbg2 = reg.read(DPIN96_VMC::VMC_TEST_REG_0);
			alive = ((hwr1 == hwr2) && 
					 (dbg1 == 0x1936) &&
					 (dbg2 == 0xa2cf)); // Make sure everything matches
			if (!alive && (str != 0))
				*str<<std::hex<<"V0("
					<<hwr1<<","<<dbg1<<","
					<<hwr2<<","<<dbg2<<") "<<std::dec;
		}
		if (alive) { // Do VMC 1 read.
			reg.write(DPIN96_VMC::VMC_TEST_REG_1, 0x19360); // Overwrite with debug value
			hwr1 = reg.read(DPIN96_VMC::VMC_FW_REV_1); // Read revision register
			dbg1 = reg.read(DPIN96_VMC::VMC_TEST_REG_1); // Read debug value
			reg.write(DPIN96_VMC::VMC_TEST_REG_1, 0xa2cf0);
			hwr2 = reg.read(DPIN96_VMC::VMC_FW_REV_1); // Read registers again
			dbg2 = reg.read(DPIN96_VMC::VMC_TEST_REG_1);
			alive = ((hwr1 == hwr2) && 
					 (dbg1 == 0x19360) &&
					 (dbg2 == 0xa2cf0)); // Make sure everything matches
			if (!alive && (str != 0))
				*str<<std::hex<<"V1("
					<<hwr1<<","<<dbg1<<","
					<<hwr2<<","<<dbg2<<") "<<std::dec;
		}
		return alive;
	}
}

bool DD1096Board::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(false);
	if (_state >= Instanciated) {
		Core::PciDevice::InvokeToken protBus(hwc, _pci, "Plx8112Protect");
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(_myBus);
		alive = _checkAlive(reg, str);
	}
	if (str) *str << getStateString(alive);
	return alive || hwc.isSimMode();
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
void DD1096Board::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state != Configured) return; // Do not redo other than first time.

	//**** Map setup moved to DD1096BIModule **** 
	Core::PciDevice::InvokeToken protBus(hwc, _pci, "Plx8112Protect");
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_myBus);
	using namespace DMD_DPIN96::DMD;

	reg.read(DPIN96_BI::BI_REV);
	reg.write(DPIN96_BI::BI_RST, 0x1); // Always issue BI reset to finalize board config.
	Cosmos::MicroSecDelay::wait(1000); // Wait 1ms for reset to settle.

	if (_checkAlive(reg,0)) {
		_state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.

		unsigned int designRev = reg.read(DPIN96_IC::IC_FW_REV); // Get the result
		setFpgaDesignRev(_IC_Fpga, designRev, designRev);

		designRev = reg.read(DPIN96_VMC::VMC_FW_REV_0); // Get the result for VMC0
		setFpgaDesignRev(_MC_1_Fpga, designRev, designRev);
		designRev = reg.read(DPIN96_VMC::VMC_FW_REV_1); // Get the result for VMC1
		setFpgaDesignRev(_MC_2_Fpga, designRev, designRev);

		// Dpin debug stuff for IC lockup condition.
		//   Enable Fifo for IC serial interface to prevent lockup.
		if (Cosmos::EnvAccess::getInt("DPIN_IC_FIFO_ENABLE", 0))
			reg.write(DPIN96_IC_32MEG::IC_FIFO_STATUS, 0xc000);

		unsigned int biFfDpth(reg.read(DPIN96_BI::BI_FF_DPTH));
		unsigned int biLbChk (reg.read(DPIN96_BI::BI_LB_CHK));
		unsigned int biLbChkL(reg.read(DPIN96_BI::BI_LB_CHK_LTCH));
		unsigned int icFfStat(reg.read(DPIN96_IC_32MEG::IC_FIFO_STATUS));
		unsigned int icSrdBsy(reg.read(DPIN96_IC::IC_SRDS_BSY));
		if ((biFfDpth != 0) || (icSrdBsy != 0)) {
			std::cout<<getIndexName()<<"."<<getName()<<".configFinal Error: "<<std::hex
					 <<" BIFFDPTH="<<biFfDpth
					 <<" BILBCHK=" <<biLbChk
					 <<" BILBCHKL="<<biLbChkL
					 <<" ICFFSTAT="<<icFfStat
					 <<" ICSRDBSY="<<icSrdBsy
					 <<std::dec<<std::endl;
		}
	}
	else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
		_state = ConfigError;

	// Do a partial init of IC_VP_RAM (aka the channel map, or signal map), so
	// we can read the Die ID register for each channel.  It will be a diagonal
	// signal map; this allows selection of each individual channel.
	for (int ch=0; ch<24; ch++) {
	    reg.write(DPIN96_IC::IC_VP_MAP_RAM +(ch*4), (1 << ch));
	}
	for (int ch=24; ch<48; ch++) {
	    reg.write(DPIN96_IC::IC_VP_MAP_RAM1+(ch*4), (1 << (ch-24)));
	}
	for (int ch=48; ch<72; ch++) {
	    reg.write(DPIN96_IC::IC_VP_MAP_RAM2+(ch*4), (1 << (ch-48)));
	}
	for (int ch=72; ch<MAX_CHANNELS_PER_BOARD_DD1096_32; ch++) {
	    reg.write(DPIN96_IC::IC_VP_MAP_RAM3+(ch*4), (1 << (ch-72)));
	}

	unsigned max_channels = 0;
	switch (is16_32_64Meg()) {
	case 32:
		max_channels = MAX_CHANNELS_PER_BOARD_DD1096_32;
		break;
	case 64:
		max_channels = MAX_CHANNELS_PER_BOARD_DD1096_64;
		break;
	default:
		max_channels = 96;
		break;
	};

	// Populate the PE type array for each PE chip on the board.
	for (int ch=0; ch<max_channels; ch++) {
	    reg.write(DPIN96_IC::IC_CH_REG, ch);
	    unsigned int peType = reg.read(DPIN96_IC::PE_DIE_ID) & DPIN96_IC::PE_DIE_ID_PE_DIE_ID;
			Cosmos::BitMask channelMask = peTypeMap[peType];
			channelMask += ch;
			peTypeMap[peType] = channelMask;
	}

}

// Instantiate and initialize legacy drivers (occurs 1 time object instance).
void DD1096Board::instantiateDrivers(Core::InstrumentTypeInfo&)
{
	UTL_DMDInit();
}

//-----------------------------------------------------------------------
// Initalize the DD1096 (may occur multiple times after power-on).
void DD1096Board::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);

	if (_state >= Configured) {
		// Make sure the cal data object gets constructed before cal expired
		// checking occurs.
		// Don't want to do it unless the instrument is configured and Fpga is loaded.
		try { // catch the exception in case of bad calData reference and output the error message
			DD1096BoardCalData &caldata(DD1096BoardCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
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
void DD1096Board::selfReset(Core::HWContext &hwc)
{
}

//-----------------------------------------------------------------------
bool DD1096Board::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false;
}

//-----------------------------------------------------------------------
void DD1096Board::proValidateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------
void DD1096Board::proStoreStateValues(Core::HWContext &hwc, Core::InstrumentConfig::SystemState sstate)
{
}

//-----------------------------------------------------------------------------
// Create the special Resource Groups for the DD1096 board.
void DD1096Board::createSpecialGroups()
{
	Cosmos::BitMask tMsk;
	for (int idx(0); idx < 48; ++idx)
		tMsk += idx + getBaseRsrc();
	DMDResourceHelper::growResourceGroup("DD1096_Omni0", tMsk);
	tMsk = 0;
	for (int idx(0); idx < 48; ++idx)
		tMsk += idx + getBaseRsrc() + 48;
	DMDResourceHelper::growResourceGroup("DD1096_Omni1", tMsk);
}

//-----------------------------------------------------------------------------

void DD1096Board::displayExtra(Core::HWContext& context, std::ostream &str, 
							Core::ConfigDisplay::Flags flgs, const std::string &offsIn) const
{

	Core::Register &reg(context.getRegister());
	using namespace DMD_DPIN96::DMD::DPIN96_IC;
	reg.setRegisterBus(_myBus);

	InstrumentModule::displayExtra(context, str, flgs, offsIn);

		if (Cosmos::OStreamFlags::isXml(str)) {
			str <<offsIn<<"<Module>";
			if ((int) flgs & Core::ConfigDisplay::Id) {
				mapOfBitmasksItr bitMaskItr = peTypeMap.begin();
				for (; bitMaskItr != peTypeMap.end(); bitMaskItr++) {
					str << "<PEdieID " << std::hex << "0x" << bitMaskItr->first << ">"
						<< std::dec << bitMaskItr->second
						<<"</PEdieID>";
				}

			}
			return;
		}  // Xml

		if ((int) flgs & Core::ConfigDisplay::Id) {
			mapOfBitmasksItr bitMaskItr = peTypeMap.begin();
			for (; bitMaskItr != peTypeMap.end(); bitMaskItr++) {
				str << "  Venus PE Die ID: " << std::hex << "0x" << bitMaskItr->first
					<< std::dec << "  Channels " << bitMaskItr->second << std::endl;
			}
		}
}


