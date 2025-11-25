/****************************************************************************\
* (c) Copyright 2012-2015, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
#include "MP1Module.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "support_lib/port_support/PortRsrcIter.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "MP1BoardCalData.h"

using namespace LTXC;
using Phoenix::MP1Instr::MP1Module;

namespace {

#if defined(MP1_DEBUG)
	int showDebug(1);
#else
	int showDebug(0);
#endif

  // Here are selected Register bit field definitions for the DDS.  The DDS
  // device is the AD9956.  Data sheet available from Analog Devices.  Since
  // the DDS is accessed only via the FPGA, the DDS register definitions do
  // not appear directly in the XDB bit charts.
  unsigned int const DDS_INST_CFR1 = 0x00; // DDS Control Function Register 1
  unsigned int const DDS_INST_CFR2 = 0x01; // DDS Control Function Register 2
  unsigned int const DDS_INST_PCR0 = 0x06; // DDS Profile Control  Register 0
  // DDS CFR1 bit field definitions.
  unsigned int const DDS_DATA_L_CFR1_SDIO_INPUT_ONLY  = 0x4000;
  unsigned int const DDS_DATA_L_CFR1_SYNC_CLK_DISABLE = 0x0010;

  // DDS_INST instruction register masks
  unsigned int const DDS_INST_RW_CTRL_W = PHX_MP1::SEG1::PAT::DDS_INST_INST_RESET;

  int const PORT_REV7(7);
}

//-----------------------------------------------------------------------------
MP1Module::MP1Module(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus, Core::InstrumentBusSM &bSM) :
  InstrumentModule(iInfo, "MP1" ),
  _myMPAT(iInfo, "MPAT"),
  _myXPAT(iInfo, "XPAT"),
  _myBus(rBus), _cpld1(iInfo, "CPLD1"), _cpld2(iInfo, "CPLD2"), _cpld3(iInfo, "CPLD3"), _cpld4(iInfo, "CPLD4")
{
  if(const char* env_p = std::getenv("UPDATE_TEST"))
  {
    std::cout << "MP1 UPDATED" << std::endl;
  }
  registerFpga(_myXPAT);
  registerFpga(_myMPAT);
  registerFpga(_cpld1);
  registerFpga(_cpld2);
  registerFpga(_cpld3);
  registerFpga(_cpld4);

  // Construct our JTag chain.  // Our fpga is a Xilinix Spartan 3,
  //  This jtag device handle is used to program the FPGA.
  _myMPAT.setJTagDevice(*new Core::JTagDevice( bSM.getJTagPort("JTag1_1"), _myMPAT.getName(), 1, Core::JTagDevice::getControl("XC7K")));
  _myXPAT.setJTagDevice(*new Core::JTagDevice( bSM.getJTagPort("JTag2_0"), _myXPAT.getName(), 1, Core::JTagDevice::getControl("XC7K")));
  // Construct CPLD chain
  Core::JTagPort &cpldChain(bSM.getJTagPort("JTag2_1"));
  _cpld1.setJTagDevice(*new Core::JTagDevice( cpldChain, _cpld1.getName(), 1, Core::JTagDevice::getControl("XC2C")));
  _cpld2.setJTagDevice(*new Core::JTagDevice( cpldChain, _cpld2.getName(), 2, Core::JTagDevice::getControl("XC2C")));
  _cpld3.setJTagDevice(*new Core::JTagDevice( cpldChain, _cpld3.getName(), 3, Core::JTagDevice::getControl("XC2C")));
  _cpld4.setJTagDevice(*new Core::JTagDevice( cpldChain, _cpld4.getName(), 4, Core::JTagDevice::getControl("XC2C")));

  // TODO: use MPAT latched (RC) error bits, not from CPI? (already done in CPI?Module)
  using namespace PHX_MP1::SEG1; // Set to FPGA register space.
  CpiRegBus &mir(static_cast<CpiRegBus &>(_myBus.wrappedBus()));

  //-------------------------------------------------------------------------
  //-- Register named poller registers.  These are read about once every 500ns.
  //--  If multiple registers are read, each adds another 500ns to loop time.
  //--  multiple status checks from 1 register handled in 1 read cycle.
  // MainErr Global register read, HW rolls all bits into 1.
  // SBUS_STAT bit 29 pick as an unused bit simply to have a
  // dummy status bit to read that should always be 0.
//  _iMainErr = mir.registerStatusItem("MAIN_ERR", Core::HwStatus::Error, MEVAL::STATUS, 0x20000000, 0, true));
  // This StatusItem mirrors several clock PLL status bits from the
  // MPAT_STATUS register.  Ideally, a StatusItem should look at latched
  // status bits.  The MPAT func spec isn't clear if these bits are latched.
  // Arg1:  status item name, must be unique for all drivers.
  // Arg2:  status item type (e.g. error flag, tag delay)
  // Arg3:  Register (function name)
  // Arg4:  Register bit-fields to look at
  // Arg5:  XOR mask (which bit-fields to invert when forming the status flag)
  // Arg6:  Whether the final one-bit status item should be active-high (true)
  // or active-low (false).
  // See section 3.9.1.1 of
  // http://pdeng.ltxc.com/projects/Phoenix/Phase_3_-_Design./Engineering/FPGA/CPIn/Phx_CPIn_FS.doc
  // for further details.

	// These lock bits are high to indicate the respective PLLs are locked.
  _iClockStatus = mir.registerStatusItem("CLOCK_STATUS", Core::HwStatus::Error, PAT::MPAT_STATUS,
                                         PAT::MPAT_STATUS_FIX200_LOCK | PAT::MPAT_STATUS_VAR200_LOCK |
                                         PAT::MPAT_STATUS_MGTCLK_LOCK | PAT::MPAT_STATUS_SEQCLK_LOCK |
                                         PAT::MPAT_STATUS_SEGCLK_LOCK | PAT::MPAT_STATUS_CLK100_LOCK |
                                         PAT::MPAT_STATUS_REF50_LOCK  | PAT::MPAT_STATUS_PE_PHASE_LOCK ,
                                         0, true);

  _iBurstErr = mir.registerStatusItem("BURST_ERR", Core::HwStatus::Error, PAT::VGEN_CSR,
                                      PAT::VGEN_CSR_ADR_ERR | PAT::VGEN_CSR_CACHE_ERR | PAT::VGEN_CSR_FRM_ERR | PAT::VGEN_CSR_MTCH_ERR,
                                      0, true);

  _iPatBusy = mir.registerStatusItem("PAT_BUSY", Core::HwStatus::Busy, PAT::MPAT_STATUS, PAT::MPAT_STATUS_BUSY, 0, true);
  _iPatBurstBusy = mir.registerStatusItem("PATBURST_BUSY", Core::HwStatus::Busy, PAT::MPAT_STATUS, PAT::MPAT_STATUS_BUSY | PAT::MPAT_STATUS_KAP | PAT::MPAT_STATUS_PDONE, 0, true);

  _iPatRunen = mir.registerStatusItem("PAT_RUN_EN", Core::HwStatus::Info, PAT::MPAT_STATUS, PAT::MPAT_STATUS_RUN_EN, 0, true);
  _iPatKap = mir.registerStatusItem("KEEP_ALIVE", Core::HwStatus::Info, PAT::MPAT_STATUS, PAT::MPAT_STATUS_KAP, 0, true);

  iVldBusy = mir.registerStatusItem("VLD_BUSY", Core::HwStatus::Busy, PAT::VLD_CSR, PAT::VLD_CSR_BUSY, 0, true);
  iVldStatus = mir.registerStatusItem("VLD_STATUS", Core::HwStatus::Error, PAT::VLD_CSR,
                                      PAT::VLD_CSR_END_ERR | PAT::VLD_CSR_HDR_ERR |
                                      PAT::VLD_CSR_LEN_ERR | PAT::VLD_CSR_CRC32_ERR,
                                      0, true);
  iDcmpBusy = mir.registerStatusItem("DCMP_BUSY", Core::HwStatus::Busy, PAT::DCMP_CSR, PAT::DCMP_CSR_BUSY, 0, true);
  iDcmpStatus = mir.registerStatusItem("DCMP_STATUS", Core::HwStatus::Error, PAT::DCMP_CSR,
                                       PAT::DCMP_CSR_VMIF_FIFO_FULL |
                                       PAT::DCMP_CSR_INST_ERR | PAT::DCMP_CSR_FRM_ERR |
                                       PAT::DCMP_CSR_CRC8_ERR | PAT::DCMP_CSR_CRC32_ERR,
                                       0, true);

  iCscBusy = mir.registerStatusItem("CSC_BUSY", Core::HwStatus::Busy, PAT::CSC_CSR, PAT::CSC_CSR_BUSY, 0, true);

  //  Instructions from Bill F follow.
  /*
To get the setup you are requesting, you need to register the StatusItem with
the item created with the constructor:

regBus.registerStatusItem(new Core::HwStatusItem(const Core::ResourceId& groupId, .... ));
This signature is in the: /vobs/lc-comp/core/testerbus/hwaccess/HwStatus.h file.
This will already be included from the standard testerbus/hwaccess/Register.h include.

The resourceID needs to be the ALL group for the segment.
This is available as:  regBus.getRsrcId()

*** NOTE:  This resource is setup at the end of hwProbe.  IE. step 5 in the
documented instrument boot cycle. (Section3.3 & Appendix 7.4) Due to this the
poller items needing the allRsrc selection cannot be defined in the module
constructor as a global register can.
They must be defined in the the instrument Config step, step 6.  For CPI
instruments they also must be define prior to the parent instrument doing the
mirrorStartup.   This is typically in the parent instrument finalizeConfig
method, which as documented in section 3.5.1 is the last step of the
instrument Config sequence. I would put this in the modules finalizeConfig
method as the document suggests, section 3.5.2, since this strategically
provided for this type of activity in the startup process.

Once the board is initialized, you can use the python script and verify the
poller is setup as you expect.
/u/wfritzsc/play/python/dumpPoller.py -s=<slot#>
NOTE: Not sure I spelled this name correctly.  Look in directory for something named "Poller".
NOTE: Not sure if the -s is -s or -slot.  Use -h to see options.
NOTE: This prints the raw poller table from HW, that you will need to decipher.
*/

  _iLvlBusy = mir.registerStatusItem("LVLBSY", Core::HwStatus::Busy, PAT::XPAT_STATUS,
                                     PAT::XPAT_STATUS_LVL_BUSY ,
                                     0, true);

  // For Moon alignment status
  _iPhaseAdjustLoopBusy = mir.registerStatusItem("TGEN_CTL_PH_ADJ_LOOP_STAT", Core::HwStatus::Busy, PAT::TGEN_CTL,
                                      PAT::TGEN_CTL_PH_ADJ_LOOP_STAT,
                                      0, true);
}

MP1Module::~MP1Module()
{
}

//-----------------------------------------------------------------------
void MP1Module::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
  // Use basic segRsrc Iter for 1 register instance per FPGA.
  TestSupport::SegBusRegRsrcIter *sItr(new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(), 1));
  using namespace Core::TestSupport;
  using namespace PHX_MP1::SEG1; // Set to FPGA register space.

  const LTXC::XDB::RegisterInfo &pinData(_myBus.getRegisterTable().getReg( PAT::CMP_TH_REF)); // rsrc="0-83"
  rset.insert(RegisterObj(getInstrTypeInfo(), "FPGA",PAT::CMP_TH_REF_VAL , RegisterObj::BasicTest,
							pinData, 0, new ModMaskRegRsrcIter(getInstrTypeInfo(),pinData.getRsrcs(),getName())));

  const LTXC::XDB::RegisterInfo &pinData1(_myBus.getRegisterTable().getReg( PAT::TGEN_MOON_CAL_CNT)); // rsrc="0,12..83"
  rset.insert(RegisterObj(getInstrTypeInfo(), "FPGA",PAT::TGEN_MOON_CAL_CNT_CVAL , RegisterObj::BasicTest,
							pinData1, 0, new ModMaskRegRsrcIter(getInstrTypeInfo(),pinData1.getRsrcs(),getName())));

  rset.insert(RegisterObj(getInstrTypeInfo(), "FPGA", 0xfffffff0, RegisterObj::DiagOnly,
              _myBus.getRegisterTable().getReg(PAT::MPAT_FPGA_DIAG),
              0, sItr));

  // At a minimum include the SegBus remote Diag register.
  rset.insert(RegisterObj(getInstrTypeInfo(), "FPGA", 0xfffffff0, RegisterObj::DiagOnly,
              _myBus.getRegisterTable().getReg(CPIN::FPGA_DIAG),
              &_myBus.getRegisterTable().getReg(CPIN::I2C_RD), sItr));
  rset.insert(RegisterObj(getInstrTypeInfo(), "FPGA", 0xffffffff, RegisterObj::BasicTest,
              _myBus.getRegisterTable().getReg(CPIN::I2C_RD),
              &_myBus.getRegisterTable().getReg(CPIN::FPGA_DIAG), sItr));
}

namespace {

  class CLC_AddrReg : public Core::TestSupport::BasicMemAddrReg {
    virtual ~CLC_AddrReg() {} // Only deletable by destroy method.
  public:
    CLC_AddrReg(const Core::TestSupport::RegisterObj &robj):
      BasicMemAddrReg(robj, 0xffffffff, 0) { }

    void initForTest(Core::Register &reg, unsigned int addr, bool wflg) const {
      addr &= _maxSize;
      _addrReg.dataWrite(reg, addr);
      if (!wflg)  // For read, trigger a flush not.
        reg.write(PHX_MP1::SEG1::PAT::CLC_CSR, PHX_MP1::SEG1::PAT::CLC_CSR_FETCH_NOW);
      //reg.waitForTag(reg.getTag(0));
    }

    unsigned int getWordAccessCount(Core::Register &reg, unsigned int startAddr, unsigned int writeSize) const {
      reg.write(PHX_MP1::SEG1::PAT::CLC_CSR, PHX_MP1::SEG1::PAT::CLC_CSR_FLUSH_NOW);
      return writeSize;  // CLC_PTR is a page jumping register. Does not match write/read size.
    }

  private: // Disallow copies of any kind.
    CLC_AddrReg(const CLC_AddrReg&);
    CLC_AddrReg &operator=(const CLC_AddrReg&);
  };

  class MPat_TxrAddrReg : public Core::TestSupport::BasicMemAddrReg {
      virtual ~MPat_TxrAddrReg() {} // Only deletable by destroy method.
  public:
      MPat_TxrAddrReg(const Core::TestSupport::RegisterObj &robj):
          BasicMemAddrReg(robj, PHX_MP1::SEG1::PAT::TXR_DIR_ADR_ADDR, 0) { }

      bool needsControlledRd(bool) const { return true; } // Must always use controlled rd.
      void doControlledRd(Core::Register &reg, bool, Cosmos::ArrayOfInt &rData) const {
          for(int i(0); i < rData.size(); ++i) // Can only do PIO 32bit reads.
              rData[i] =  reg.read(PHX_MP1::SEG1::PAT::TXR_DIR_DAT);
      }

  private: // Disallow copies of any kind.
      MPat_TxrAddrReg(const MPat_TxrAddrReg&);
      MPat_TxrAddrReg &operator=(const MPat_TxrAddrReg&);
  };
}

void MP1Module::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
  using namespace Core::TestSupport;
  using namespace PHX_MP1::SEG1; // Set to FPGA register space.
  // Use basic segRsrc Iter for 1 register instance per FPGA.
  TestSupport::SegBusRegRsrcIter *sItr(new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(), 1));

  //The Lfsr hydrant CPIN::SBUS_LFSR is already covered in CPInativeModule.cpp.

  RegisterObj xpatDat(getInstrTypeInfo(), "XPAT", PAT::CLC_DAT_1_DATA, RegisterObj::MemoryPort,
					   _myBus.getRegisterTable().getReg(PAT::CLC_DAT_1), 0, sItr);

  RegisterObj xpatPtr(getInstrTypeInfo(), "XPAT", PAT::CLC_PTR_ADR,
					   RegisterObj::AddrPointer+RegisterObj::DoNotTest,
                     _myBus.getRegisterTable().getReg(PAT::CLC_PTR), 0, sItr);

  HydControlReg xpatHyd(new CLC_AddrReg(xpatPtr));
  hset.insert(TestHydrant("XPAT_SODIMM", xpatDat, xpatHyd));

  RegisterObj mpatDat(getInstrTypeInfo(), "MPAT", PAT::TXR_DIR_DAT_BITS, RegisterObj::MemoryPort, 
                      _myBus.getRegisterTable().getReg(PAT::TXR_DIR_DAT), 0, sItr);
  RegisterObj mpatPtr(getInstrTypeInfo(), "MPAT", PAT::TXR_DIR_ADR_ADDR,
                      RegisterObj::AddrPointer+RegisterObj::DoNotTest,
                      _myBus.getRegisterTable().getReg(PAT::TXR_DIR_ADR), 0, sItr);
  HydControlReg mpatHyd(new MPat_TxrAddrReg(mpatPtr));
  hset.insert(TestHydrant("MPAT_SODIMM", mpatDat, mpatHyd));

  RegisterObj mpRptDat(getInstrTypeInfo(), "MPAT", PAT::RPTI_MEM_DAT, RegisterObj::MemoryPort, 
                       _myBus.getRegisterTable().getReg(PAT::RPTI_MEM), 0, sItr);
  RegisterObj mpRptPtr(getInstrTypeInfo(), "MPAT", PAT::RPTI_MEM_P_ADR,
                       RegisterObj::AddrPointer+RegisterObj::DoNotTest,
                       _myBus.getRegisterTable().getReg(PAT::RPTI_MEM_P), 0, sItr);
  HydControlReg mpRptHyd(new BasicMemAddrReg(mpRptPtr, PAT::RPTI_MEM_P_ADR, 0));
  hset.insert(TestHydrant("MPAT_RPTI", mpRptDat, mpRptHyd));

  RegisterObj lfsrDat(getInstrTypeInfo(), "MPAT",
                      CPIN::SBUS_LFSR_SEED, RegisterObj::MemoryPort,
                      _myBus.getRegisterTable().getReg(PAT::MPAT_SBUS_LFSR), 0, sItr);
  RegisterObj lfsrCsr(getInstrTypeInfo(), "MPAT", 0,
                      RegisterObj::AddrPointer+RegisterObj::DoNotTest,
                      _myBus.getRegisterTable().getReg(PAT::MPAT_RSRC_MSK_P), 0, sItr);
  HydControlReg lfsrHyd(new Phoenix::TestSupport::CpiLfsrHydCtrlReg(lfsrDat, lfsrCsr, PAT::MPAT_RSRC_MSK_P_SBUS_LFSR_ERR));
  hset.insert(TestHydrant("MPAT_LFSR", lfsrDat, lfsrHyd));
}

// Read the current firmware revisions from hardware.
// The function returns the revision info as an array of integers, where the
// order of the array is implied by the fpga names in expFpgas, below.
void MP1Module::readFpgaRevs(
	Core::HWContext &hwc,
	unsigned fpgaRevs[] ) const
{
		char const *expFpgas[] = { "XPAT", "MPAT", 0 };  // the FPGA's of interest
		for (Core::SlotRsrcIter slotItr(hwc.getResource()); !slotItr.atEnd(); ++slotItr) {
			int slot = slotItr.getSlotId();
			std::ostringstream buff;
			buff << "Slot" << slot;
			Core::HWContext::ResourcePusher pushit(hwc, *slotItr);
			Core::FpgaList fpgas; // Container for installed FPGA's
			Core::Instrument &inst(slotItr.getInstrument());
			inst.gatherModuleFpgas(hwc, fpgas, "*");  // * means any/all
			int i=0;
			for (char const **nptr(&expFpgas[0]); *nptr != 0; ++nptr, ++i) {
				Core::Fpga *fpga(0);
				for (Core::FpgaList::iterator itr(fpgas.begin()), iEnd(fpgas.end()); itr != iEnd; ++itr) {
					if ((*itr)->getName() == *nptr) {
						fpga = *itr;
						fpgas.erase(itr); // Remove from list once it's been seen.
						break;
					}
				}
				if (!fpga) {
					COSMOS_THROW(Cosmos::RuntimeError, "MP1Module:  FPGA not found ",
											 (*nptr));
				}
				else {
						fpgaRevs[i] = fpga->getDesignRev();
						if (showDebug) {
							std::cout << "Slot " << slot << " " << *nptr
								<< " FPGA firmware rev = 0x"
								<< std::hex << fpgaRevs[i] << std::dec << std::endl;
						}
					}
			}  // for nptr
		}  // for slotItr
}

void MP1Module::displayExtra(Core::HWContext &hwc, std::ostream &str, Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
	using namespace std;
	const Cosmos::KeyNameToken &tMpatRev(Cosmos::KeyNameToken::get("MpatRev", true));
	const Cosmos::KeyNameToken &tXpatRev(Cosmos::KeyNameToken::get("XpatRev", true));

	// MP1Module has overridden the base class displayExtra() method, but it
	// still needs to display all of the info that the base class would normally
	// display.
	InstrumentModule::displayExtra(hwc, str, flgs, offs);

	if (((int) flgs & Core::ConfigDisplay::Errors)) {
		Core::InstrumentInfo const &iInfo = getInstrInfo();
		MP1::MP1BoardCalData &caldata(MP1::MP1BoardCalData::reference(iInfo));
		// If firmware revision attributes are present in the XML, and non-zero,
		// compare them against the currently loaded FPGAs.
		unsigned fpgaRevs[2];  // expected array order: XPAT, MPAT
		readFpgaRevs(hwc, fpgaRevs);
		Core::CalData::Element const &rootElem((caldata.getRoot()).getElement());
		Core::CalData::Attribute const &xpatRevAttr = rootElem.getAttribute(tXpatRev);
		Core::CalData::Attribute const &mpatRevAttr = rootElem.getAttribute(tMpatRev);
		if ((! xpatRevAttr.empty()) || (! mpatRevAttr.empty())) {
			// Convert hex value stored in a string to integer.
			signed int xpatRevCalFile = strtol(xpatRevAttr.value(), 0, 16); 
			signed int mpatRevCalFile = strtol(mpatRevAttr.value(), 0, 16); 
			if ((xpatRevCalFile != fpgaRevs[0])) {
				str << "\n\nERROR:  XPAT firmware rev 0x" << hex
					<< fpgaRevs[0] << " does not match rev stored in cal file: 0x"
					<< xpatRevCalFile << dec << " for slot " << iInfo.getSlotId()
					<< std::endl << std::endl ;
			}
			if ((mpatRevCalFile != fpgaRevs[1])) {
				str << "\n\nERROR:  MPAT firmware rev 0x" << hex
					<< fpgaRevs[1] << " does not match rev stored in cal file: 0x"
					<< mpatRevCalFile << dec << " for slot " << iInfo.getSlotId()
					<< std::endl << std::endl ;
			}
		}  // if ! empty()
	}  // if flgs
}

//--------------------------------------------------------------------------
bool MP1Module::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
  bool alive(false);
  if (_state >= Configured) {
    Core::Register &reg(hwc.getRegister());
    using namespace PHX_MP1::SEG1::CPIN; // Set to Segment1 fpga rev info..
    reg.setRegisterBus(_myBus);
    reg.write(FPGA_DIAG, 0xa382);  // Try to talk to FPGA fpga regs.
    unsigned int hwr1 = reg.read(FPGA_REV);
    unsigned int dbg1 = reg.read(FPGA_DIAG);
    reg.write(FPGA_DIAG, 0xdb91);
    unsigned int hwr2 = reg.read(FPGA_REV);
    unsigned int dbg2 = reg.read(FPGA_DIAG);
    alive = ((hwr1 == hwr2) &&
         ((dbg1 & 0xffff) == 0xa382) &&
         ((dbg2 & 0xffff) == 0xdb91));
  }
  if (str) *str << getStateString(alive);
  return alive || hwc.isSimMode();
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
void MP1Module::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  if (_state != Configured) return; // Do no redo other than first time.

   {
    using namespace PHX_MP1::SEG0::CPIN; // Set to Segment0 access.
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getInstrInfo().getInstr().getRegisterBusByName("Seg0"));
    reg.read(CKR_RST); // Read before to assure reset is processed next. ** Cannot read after until delay is pro
    reg.write(CKR_RST, CKR_RST_LCL_RST ); // Hard reset internal Fpga.
    Cosmos::MicroSecDelay::wait(50); // Wait 50us before any read/writes to CPI
    }

  // Issue a reset on our external interface, Not the HW / Instrument itself.
  static_cast<CpiRegBus &>(_myBus.wrappedBus()).resetExternalInterface(hwc.getRegister());

  if (isAlive(hwc)) {
    _state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_myBus);
    using namespace PHX_MP1::SEG1; // Set to Segment1 fpga rev info..
    {
      unsigned int designRev(reg.read(CPIN::FPGA_REV));
      unsigned int pureRev(designRev & (CPIN::FPGA_REV_MAJOR | CPIN::FPGA_REV_MINOR));
      setFpgaDesignRev(_myXPAT, designRev, pureRev);
    }
    {
      unsigned int designRev(reg.read(PAT::MPAT_FPGA_REV));
      unsigned int pureRev(designRev & (PAT::MPAT_FPGA_REV_MAJOR | PAT::MPAT_FPGA_REV_MINOR));
      setFpgaDesignRev(_myMPAT, designRev, pureRev);
    }

    {
      unsigned int designRev(_cpld1.jTagDevice()->userCode());
      unsigned int pureRev(designRev & 0xffffffff);
      setFpgaDesignRev(_cpld1,designRev, pureRev);
    }
    {
      unsigned int designRev(_cpld2.jTagDevice()->userCode());
      unsigned int pureRev(designRev & 0xffffffff);
      setFpgaDesignRev(_cpld2,designRev, pureRev);
    }

    {
      unsigned int designRev(_cpld3.jTagDevice()->userCode());
      unsigned int pureRev(designRev & 0xffffffff);
      setFpgaDesignRev(_cpld3,designRev, pureRev);
    }
    {
      unsigned int designRev(_cpld4.jTagDevice()->userCode());
      unsigned int pureRev(designRev & 0xffffffff);
      setFpgaDesignRev(_cpld4,designRev, pureRev);
    }

    Cosmos::BitMask portRev7AndNewerMask;
    for (PortRsrcIter portItr(hwc.getResource()); !portItr.atEnd(); ++portItr) {
      Core::Resource chanRsrcs(*portItr);
      Core::HWContext::ResourcePusher pushit(hwc, chanRsrcs);
      reg.setResource(hwc.getResource());
      int const dieRev((reg.read(PAT::PE_CEN_CHIP_ID) & PAT::PE_CEN_CHIP_ID_DIE_REV) >> PAT::PE_CEN_CHIP_ID_DIE_REV_OFFSET);
      if (dieRev >= PORT_REV7) {
        for (int idx = 0; idx < MAX_CHANNELS_PER_PORT_MP1; ++idx) {
	    portRev7AndNewerMask += idx + portItr.getIterId(); //getBaseRsrc();
        }
      }
      // std::cout << portRev7AndNewerMask << std::endl;
    }
    PHXResourceHelper::growResourceGroup("UTL_MP1_PORT_REV7_AND_NEWER", portRev7AndNewerMask);
  }
  else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
    _state = ConfigError;
}

// Initalize the FPGA (may occur multiple times after power-on).
void MP1Module::selfInit(Core::HWContext &hwc)
{
  selfReset(hwc);
}

// Reset from any condition.
void MP1Module::selfReset(Core::HWContext &hwc)
{
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus(_myBus);
  reg.setResource(hwc.getResource());

  hwc.usDelay() |= reg.getTag(100).get(); // post a 100us to let reset set out.

  initDDS(hwc);
  initPEs(hwc);
  initOther(hwc);
}

//-----------------------------------------------------------------------
bool MP1Module::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
  if (_iClockStatus->isSet())
    return false; // Exit if no errs to process

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  if (reg.isSimMode()) return false;

  reg.setRegisterBus(_myBus);

  using namespace PHX_MP1::SEG1::PAT; // Set to Segment1-FPGA register space.
  unsigned int status(reg.read(MPAT_STATUS)); // Read the raw status

  // Process error status
  std::ostringstream detail;
  detail << "MP1ERR(0x" << std::hex << status << std::dec << "):";

  unsigned int bitfields(MPAT_STATUS_FIX200_LOCK | MPAT_STATUS_VAR200_LOCK | MPAT_STATUS_MGTCLK_LOCK | MPAT_STATUS_SEQCLK_LOCK | MPAT_STATUS_SEGCLK_LOCK | MPAT_STATUS_CLK100_LOCK | MPAT_STATUS_REF50_LOCK);
  if ((status ^ bitfields) & bitfields) {
    if ((status & MPAT_STATUS_FIX200_LOCK)) detail << " FIX200";
    if ((status & MPAT_STATUS_VAR200_LOCK)) detail << " VAR200";
    if ((status & MPAT_STATUS_MGTCLK_LOCK)) detail << " MGTCLK";
    if ((status & MPAT_STATUS_SEQCLK_LOCK)) detail << " SEQCLK";
    if ((status & MPAT_STATUS_SEGCLK_LOCK)) detail << " SEGCLK";
    if ((status & MPAT_STATUS_CLK100_LOCK)) detail << " CLK100";
    if ((status & MPAT_STATUS_REF50_LOCK))  detail << " REF50";
    //XXXX Need to issue local reset to board.
  }

  estat.insertError(getSlotId(), 0x40000010, detail.str());
  return true;
}

// reset and initialize DDS and clckDiv 200 to default
void MP1Module::initDDS(Core::HWContext &hwc)
{
  Core::Register &reg(hwc.getRegister());
  std::string const thisRegSegName("Seg1");

  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    std::string rsrcSegName(segItr->currRegisterBus()->getName(false));
    if (rsrcSegName!=thisRegSegName) // Do it for seg1 only.
      continue;

    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    int slot = segItr.getSlotId();
    reg.setResource(hwc.getResource());

    using namespace PHX_MP1::SEG1::PAT;
    unsigned int const dly = 5;
    unsigned int const serdesDly = 100e3;

    int trial =0; //try few times
    int MaxTrials=10;
    bool done =false;
    int xpatSrds, mpatSrds, xpatStatus, mpatStatus;
    
    do {
      // reset the serdes link
      reg.write(MPAT_RST, MPAT_RST_SPB_RST);                    Cosmos::MicroSecDelay::wait(10);
      reg.write(XPAT_RST, 0x8);                                 Cosmos::MicroSecDelay::wait(10);

      reg.write(MPAT_RST, MPAT_RST_SPB_RST | MPAT_RST_SER_RST); Cosmos::MicroSecDelay::wait(10);
      reg.write(XPAT_RST, 0x8              | XPAT_RST_SER_RST); Cosmos::MicroSecDelay::wait(10);

      reg.write(MPAT_RST, MPAT_RST_SPB_RST);                    Cosmos::MicroSecDelay::wait(10);
      reg.write(XPAT_RST, 0x8);                                 Cosmos::MicroSecDelay::wait(10);

      reg.write(XPAT_RST, 0);                                   Cosmos::MicroSecDelay::wait(10);
      reg.write(MPAT_RST, 0);                                   Cosmos::MicroSecDelay::wait(10);

      // reset the DDS
      reg.write(XPAT_RST,  XPAT_RST_DDS_RST);                   Cosmos::MicroSecDelay::wait(10);

      Cosmos::MicroSecDelay::wait(400e3); // 330 msec delay was marginal. 350mS passed. Making it 400mS to be safe.
      
      xpatSrds =     reg.read(XPAT_SERDES_CSR);  
      mpatSrds =     reg.read(MPAT_SERDES_CSR);
      xpatStatus =     reg.read(XPAT_STATUS);  
      mpatStatus =     reg.read(MPAT_STATUS);
      
      if (((xpatSrds&0x7fffc) !=0x7fffc)||((mpatSrds&0x7fffc) !=0x7fffc)||((xpatStatus&0x47) !=0x47)||((mpatStatus&0x1af) !=0x1af)){
        done=false;
        // std::cout <<"^^^^^^^^^^^^^^^^^trial = " <<trial<<std::endl;//REMOVE ME
      }
      else
        done=true;
      
      trial++;
    } while ((trial < MaxTrials)&&(!done));
    
    //TODO Need to recheck the following.
    if ((!hwc.isSimMode())&& (((xpatSrds&0x7fffc) !=0x7fffc)||((mpatSrds&0x7fffc) !=0x7fffc)||((xpatStatus&0x47) !=0x47)||((mpatStatus&0x1af) !=0x1af))){
      std::cout <<"\n Slot="<<slot<<" mpatSrds = "<<std::hex<<"0x"<< mpatSrds<<std::dec;
      std::cout <<" xpatStatus = "<<std::hex<<"0x"<< xpatStatus<<std::dec;
      std::cout <<" mpatStatus = "<<std::hex<<"0x"<< mpatStatus<<std::dec;
      std::cout <<" xpatSrds = "<<std::hex<<"0x"<< xpatSrds<<std::dec<<std::endl;
    }
      
    // Write ref DDS Control Function Register 1 (CFR1) to 0x4010, sets up
    // proper serial communication.  The DDS device is the AD9956.
    reg.write(DDS_DATA_L, DDS_DATA_L_CFR1_SDIO_INPUT_ONLY | DDS_DATA_L_CFR1_SYNC_CLK_DISABLE);
    reg.write(DDS_DATA_U, DDS_DATA_U_DATA_U_RESET);
    reg.write(DDS_INST, DDS_INST_RW_CTRL_W | DDS_INST_CFR1); // write data to CFR1, a 4-byte transaction
    Cosmos::MicroSecDelay::wait(dly);

		// CFR2:  40 bits, default value = 0x0000780007:
		// bit  39:  DAC power-down
		// bit  33:  Internal band-gap power-down
		// bit  32:  Internal CML driver DRV_RSET
		// bits 29-31:  Clock driver rising edge
		// bits 26-28:  Clock driver falling edge control
		// bit  25:  PLL lock detect enable
		// bit  24:  PLL lock detect mode
		// bit  23:  RF divider power-down
		// bits 21-22:  RF divider ratio
		// bit  20:  clock driver power-down
		// bits 18-19:  Clock driver input select
		// bit  17:  Slew rate control
		// bit  16:  RF div Refclk mux bit
		// bits 12-15 sets the clock divider N control.
		// bits  8-11 sets the clock divider M control.
		// bit   5:  Charge pump polarity
		// bit   4:  Charge pump full power-down
		// bit   3:  Charge pump quick power-down
    // bits 0-2 controls the charge pump output current (0=min, 7=max).
		// New (lower) charge pump value for -01 boards reduces jitter, but
		// increases settling time.  See Dave Harris.
    reg.write(DDS_DATA_L, 0x00313001); // lower 32 bits of CFR2.
    reg.write(DDS_DATA_U, DDS_DATA_U_DATA_U_RESET);
    reg.write(DDS_INST, DDS_INST_RW_CTRL_W | DDS_INST_CFR2); // write data to CFR2, a 5-byte transaction
    // A longer settling delay is required due to lower charge pump value.
    Cosmos::MicroSecDelay::wait(50);

    // Write DDS reg 06 (FTW, Frequency Tuning Word) to 0x80000000000 (2**43),
    // sets reference loop to 133MHz, according to AD9956 equation
    // Fout = (FTW * F[s]) / (2**48), where 0 <= FTW <= 2**47
    reg.write(DDS_DATA_L, DDS_DATA_L_DATA_L_RESET);
    reg.write(DDS_DATA_U, 0x0C00);
    reg.write(DDS_INST, DDS_INST_RW_CTRL_W | DDS_INST_PCR0); // write to PCR0, a 8-byte transaction
    Cosmos::MicroSecDelay::wait(dly);

    unsigned int const dly_200mS = 200000; // 200mS for now
    hwc.usDelay() |= reg.getTag(dly_200mS).get();

    // This is from James 01-27-2014
    reg.write(MPAT_RST,  MPAT_RST_SEQ_RST); // MPAT Sequencer domain software reset; 
    Cosmos::MicroSecDelay::wait(dly); // 5us delay.
  }
}

// Initialize other registers (such as moon-related timing registers).
void MP1Module::initOther(Core::HWContext &hwc)
{
  Core::Register &reg(hwc.getRegister());
  std::string  thisRegSegName("Seg1");

  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    std::string rsrcSegName(segItr->currRegisterBus()->getName(false));
    if (rsrcSegName!=thisRegSegName) // Do it for seg1 only.
      continue;

    reg.setRegisterBus(*(segItr->currRegisterBus()));
    using namespace PHX_MP1::SEG1::PAT;
    reg.write(PAT_START_PM, (MP1_TO_DPIN96_PRE_MOON_LATENCY << PAT_START_PM_DLY_OFFSET) & PAT_START_PM_DLY);
    // Program the post-moon pattern start delay.  This will align pattern
    // start approximately with the DPIN96 pattern start.  As long as this is
    // aligned within 200 nsec (the TREF period), it should be good.  Precise
    // alignment is done by slot-to-slot calibration.
    reg.write(ST_LAT_DLY, MP1_TO_DPIN96_POST_MOON_LATENCY);

    // initialize Timing Deskew txT0OffsetCm
    reg.write(T0_OFFSET_CM, 0); // default is 0

    // initialize vrefTemperatureCal
    for (PortRsrcIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
      reg.setResource(*rItr);
      reg.write(PE_CEN_BGTC_ADJ, PE_CEN_BGTC_ADJ_BG_TC_ADJ_WE); // default is 0
    }

    int const RANGEI_MAX(5);
    double const COEFF_LSB_PPMUCI_C1(1.0/0x8000);
    double const PpmuCiDefaultC1(1.078); // same for all rangei
    unsigned int const regValueC1(PMU_CAL_CALDAT & (static_cast<unsigned int>(static_cast<int>(PpmuCiDefaultC1 / COEFF_LSB_PPMUCI_C1 + 0.5)) << PMU_CAL_CALDAT_OFFSET));
    for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
      reg.setResource(*rItr);
      // initialize MICMRR
      reg.write(ADC_CAL_P, 24); // auto-increment
      for (int rdx(0); rdx < RANGEI_MAX; ++rdx)
        reg.write(ADC_CAL, 0); // C0 = 0.0, same for all rangei

      // initialize CI
      reg.write(PMU_CAL_P, 48); // auto-increment
      for (int rdx(0); rdx < RANGEI_MAX; ++rdx) { // same for all rangei
        reg.write(PMU_CAL, 0); // C0 = 0
        reg.write(PMU_CAL, regValueC1); // C1
        reg.write(PMU_CAL, 0); // C2 = 0
        reg.write(PMU_CAL, 0); // C3 = 0
      }
    }
  }
}

// initialize the PE's to default
void MP1Module::initPEs(Core::HWContext &hwc)
{
  using namespace PHX_MP1::SEG1::PAT;
  std::string const thisRegSegName("Seg1");

  Core::Resource rsrcRev6AndOlder(hwc.getResource());
  Core::Resource rsrcRev7AndNewer(hwc.getResource());

  // All pins that participate in port rev7 and newer (defined by idriver/config objects).
  Core::Resource portRev7AndNewerRsrcs("UTL_MP1_PORT_REV7_AND_NEWER"); 

  // Scope the port rev6 and older resources to input ppmu resources
  rsrcRev6AndOlder -= portRev7AndNewerRsrcs;
  // Scope the port rev7 and newer resources to input ppmu resources
  rsrcRev7AndNewer &= portRev7AndNewerRsrcs;

  Core::Register &reg(hwc.getRegister());
  for (int portRevIdx = portRev6AndOlderIdx; portRevIdx < numOfPortRevIdx; ++portRevIdx) {
    Core::Resource &rsrc(portRevIdx == portRev6AndOlderIdx ? rsrcRev6AndOlder : rsrcRev7AndNewer);
    if (!rsrc.any())
      continue;

    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);
      reg.setResource(hwc.getResource());

      std::string rsrcSegName(segItr->currRegisterBus()->getName(false));
      if (rsrcSegName!=thisRegSegName) // Do it for seg1 only.
        continue;

      // make sure that the level is not busy before initializing the PE.
      Core::HwStatus::ItemPtr lvlBusy(segItr->currRegisterBus()->getStatusItem("LVLBSY").get());
      Core::HwStatus::TagPtr lvlTag(reg.getTag(0));
      if (!hwc.isSimMode())
        lvlTag->append(Core::HwStatus::Event(lvlBusy, Core::HwStatus::IsClear), 1000000);
      reg.waitForTag(lvlTag);

      // power up all sub circuits in PE, Enable Termination
      reg.write(PE_CEN_PWR_CTL,
                PE_CEN_PWR_CTL_AL_PU_WE         | PE_CEN_PWR_CTL_AL_PU         |
                PE_CEN_PWR_CTL_T_CK_TERM_WE     | PE_CEN_PWR_CTL_T_CK_TERM     |
                PE_CEN_PWR_CTL_CEN_BIAS_ON_WE   | PE_CEN_PWR_CTL_CEN_BIAS_ON   |
                PE_CEN_PWR_CTL_ALT_T_CK_TERM_WE | PE_CEN_PWR_CTL_ALT_T_CK_TERM |
                PE_CEN_PWR_CTL_IO_ON_WE         | PE_CEN_PWR_CTL_IO_ON         |
                PE_CEN_PWR_CTL_PLL_T_MAX_ON_WE  |
                PE_CEN_PWR_CTL_PLL_T_MIN_ON_WE  |
                PE_CEN_PWR_CTL_R_CK_TERM_WE     | PE_CEN_PWR_CTL_R_CK_TERM     );

      // Aux-Mon-BP enabled.
      reg.write(PE_CEN_MON_CTL,
                PE_CEN_MON_CTL_AUX_MON_ON_WE     | PE_CEN_MON_CTL_AUX_MON_ON |
                PE_CEN_MON_CTL_AUX_MON_BP_WE     | PE_CEN_MON_CTL_AUX_MON_BP |
                PE_CEN_MON_CTL_CON_INT_EF_EF_WE  |
                PE_CEN_MON_CTL_SEL_AUX_MON_WE    |
                PE_CEN_MON_CTL_AUX_MON_OE_WE     |
                PE_CEN_MON_CTL_CON_INT_ES_ES_WE  |
                PE_CEN_MON_CTL_SEL_MON_WE        |
                PE_CEN_MON_CTL_MON_OE_WE         );

      // Central TJ on, Vref On, Sel-OT-Threshold=110 degC
      reg.write(PE_CEN_PWR_DN1,
                PE_CEN_PWR_DN1_V_REF_ON_WE  | PE_CEN_PWR_DN1_V_REF_ON  |
                PE_CEN_PWR_DN1_CEN_TJ_ON_WE | PE_CEN_PWR_DN1_CEN_TJ_ON |
                PE_CEN_PWR_DN1_SEL_OT_TH_WE | (0x7 << PE_CEN_PWR_DN1_SEL_OT_TH_OFFSET) );

      // Fine Delay DAC Ctl
      reg.write(PE_CEN_FN_DLY_DAC_CTL,
                PE_CEN_FN_DLY_DAC_CTL_SEL_T_MIN_WE  | PE_CEN_FN_DLY_DAC_CTL_SEL_T_MIN |
                PE_CEN_FN_DLY_DAC_CTL_T_MIN_DAC_WE  | (0x1F << PE_CEN_FN_DLY_DAC_CTL_T_MIN_DAC_OFFSET)  |
                PE_CEN_FN_DLY_DAC_CTL_SEL_T_MAX_WE  | PE_CEN_FN_DLY_DAC_CTL_SEL_T_MAX |
                PE_CEN_FN_DLY_DAC_CTL_DLY_DAC_ON_WE | PE_CEN_FN_DLY_DAC_CTL_DLY_DAC_ON );


      // SPR 152363:  Do not reset PE_CEN_BGTC_ADJ_BG_TC_ADJ; it comes from the
      // cal file.  See <VrefTemperature>

      // Pwr Dn2
      reg.write(PE_CEN_PWR_DN2,
                PE_CEN_PWR_DN2_ALT_T_CK_ON_WE | PE_CEN_PWR_DN2_ALT_T_CK_ON |
                PE_CEN_PWR_DN2_ASYNC_EN_ON_WE | PE_CEN_PWR_DN2_ASYNC_EN_ON |
                PE_CEN_PWR_DN2_SYNC_EN_ON_WE  | PE_CEN_PWR_DN2_SYNC_EN_ON  |
                PE_CEN_PWR_DN2_R_CK_ON_WE     | PE_CEN_PWR_DN2_R_CK_ON     |
                PE_CEN_PWR_DN2_T_CK_ON_WE     | PE_CEN_PWR_DN2_T_CK_ON     |
                PE_CEN_PWR_DN2_T_REF_ON_WE    | PE_CEN_PWR_DN2_T_REF_ON    );

      reg.write(PE_CEN_PLL_CTL,
                PE_CEN_PLL_CTL_UNUSED1_WE  | ((0 << PE_CEN_PLL_CTL_UNUSED1_OFFSET) & PE_CEN_PLL_CTL_UNUSED1) |
                PE_CEN_PLL_CTL_UNUSED2_WE  | ((0 << PE_CEN_PLL_CTL_UNUSED2_OFFSET) & PE_CEN_PLL_CTL_UNUSED2) );

      // MPT_ALL_CH

      reg.write( PE_DRV_CTL,
        PE_DRV_CTL_DIG_CON_WE |                      // disconnect DCL
        PE_DRV_CTL_VI_CON_WE  |                      // disconnect PMU
        PE_DRV_CTL_SAFE_EN_WE | PE_DRV_CTL_SAFE_EN); // go to DUTSafe mode

      reg.write(DRH_REF, 0x0);    // VIH
      reg.write(DRL_REF, 0x0);    // VIL
      reg.write(CMP_TH_REF, 0x0); // VOL
      reg.write(VTERM_REF, 0x0);  // VREF

      // Rev 7 select
      if (portRevIdx == portRev6AndOlderIdx) {
	  reg.write(PE_REV7_SEL, 0);
      } else {
        // The IM bit is moved from PE_CH_LVL_SEL_PMU_CTL to PE_CH_ANALOG_CTL_REV7 for PE Rev7 or newer
	  reg.write(PE_REV7_SEL, 1 << PE_REV7_SEL_REV7_SEL_OFFSET);
      }

      if (portRevIdx == portRev6AndOlderIdx) {
        reg.write(PE_CH_ANALOG_CTL,
                  PE_CH_ANALOG_CTL_SEL_MI_0_4_WE  |
                  // SPR 152363:  Do not reset R_OUT_ADJ, it comes from the cal file (see <Impedance>).
                  PE_CH_ANALOG_CTL_SEL_S_GND_WE   | PE_CH_ANALOG_CTL_SEL_S_GND |
                  PE_CH_ANALOG_CTL_SEL_F_GND_WE   | PE_CH_ANALOG_CTL_SEL_F_GND);
      } else {
        // The IM bit is moved from PE_CH_LVL_SEL_PMU_CTL to PE_CH_ANALOG_CTL_REV7 for PE Rev7 or newer
        reg.write(PE_CH_ANALOG_CTL_REV7,
                  PE_CH_ANALOG_CTL_REV7_IM_WE          | (16 << PE_CH_ANALOG_CTL_REV7_IM_OFFSET ) |
                  PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_WE  |
                  // SPR 152363:  Do not reset R_OUT_ADJ, it comes from the cal file (see <Impedance>).
                  PE_CH_ANALOG_CTL_REV7_SEL_S_GND_WE   | PE_CH_ANALOG_CTL_REV7_SEL_S_GND |
                  PE_CH_ANALOG_CTL_REV7_SEL_F_GND_WE   | PE_CH_ANALOG_CTL_REV7_SEL_F_GND);
      }

      if (portRevIdx == portRev6AndOlderIdx) {
      // pmu ctl, PMU FV Src = F_GND, PMU disconnected
	  reg.write(PE_CH_PMU_CTL,
                    PE_CH_PMU_CTL_SEL_PMU_FV_WE   | (0x0 << PE_CH_PMU_CTL_SEL_PMU_FV_OFFSET) |
                    PE_CH_PMU_CTL_CON_C_INT_0_WE  | (1 << PE_CH_PMU_CTL_CON_C_INT_0_OFFSET) |
                    PE_CH_PMU_CTL_PMU_GM_WE |
                    PE_CH_PMU_CTL_PMU_AV_WE |
                    PE_CH_PMU_CTL_SEL_ICL_SINK_WE | PE_CH_PMU_CTL_SEL_ICL_SINK |
                    PE_CH_PMU_CTL_SEL_ICL_SRC_WE  | PE_CH_PMU_CTL_SEL_ICL_SRC  |
                    PE_CH_PMU_CTL_CON_PMU_FS_WE   | PE_CH_PMU_CTL_CON_PMU_FS |
                    PE_CH_PMU_CTL_CON_FS_S_WE     |
                    PE_CH_PMU_CTL_SEL_PMU_FB_WE   );
      } else {
      // pmu ctl, PMU FV Src = F_GND, PMU disconnected, PMU_CINT0 = 1,  PMU_GM = 2, PMU_AV = 1
         reg.write(PE_CH_PMU_CTL,
                    PE_CH_PMU_CTL_SEL_PMU_FV_WE   | (0x0 << PE_CH_PMU_CTL_SEL_PMU_FV_OFFSET) |
                    PE_CH_PMU_CTL_CON_C_INT_0_WE  | PE_CH_PMU_CTL_CON_C_INT_0 |
                    PE_CH_PMU_CTL_PMU_GM_WE       | (1 << PE_CH_PMU_CTL_PMU_GM_OFFSET) |
                    PE_CH_PMU_CTL_PMU_AV_WE       | (0 << PE_CH_PMU_CTL_PMU_AV_OFFSET) |
                    PE_CH_PMU_CTL_SEL_ICL_SINK_WE | PE_CH_PMU_CTL_SEL_ICL_SINK |
                    PE_CH_PMU_CTL_SEL_ICL_SRC_WE  | PE_CH_PMU_CTL_SEL_ICL_SRC  |
                    PE_CH_PMU_CTL_CON_PMU_FS_WE   | PE_CH_PMU_CTL_CON_PMU_FS |
                    PE_CH_PMU_CTL_CON_FS_S_WE     |
                    PE_CH_PMU_CTL_SEL_PMU_FB_WE   );
     }

      // pmu ctl
      if (portRevIdx == portRev6AndOlderIdx) {
        reg.write(PE_CH_LVL_SEL_PMU_CTL,
                  PE_CH_LVL_SEL_PMU_CTL_IM_WE               | (16 << PE_CH_LVL_SEL_PMU_CTL_IM_OFFSET ) |
                  PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1_WE      | (1 <<  PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1_OFFSET) |
                  PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP_WE |
                  PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL_WE       | PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL |
                  PE_CH_LVL_SEL_PMU_CTL_SEL_VTT_WE          |
                  PE_CH_LVL_SEL_PMU_CTL_SEL_CVA_WE          );
      } else {
        // The IM bit is moved from PE_CH_LVL_SEL_PMU_CTL to PE_CH_ANALOG_CTL_REV7 for PE Rev7 or newer
        reg.write(PE_CH_LVL_SEL_PMU_CTL_REV7,
                  PE_CH_LVL_SEL_PMU_CTL_REV7_CON_C_INT_1_WE      | PE_CH_LVL_SEL_PMU_CTL_REV7_CON_C_INT_1 |
                  PE_CH_LVL_SEL_PMU_CTL_REV7_CON_PMU_COMP_CAP_WE | PE_CH_LVL_SEL_PMU_CTL_REV7_CON_PMU_COMP_CAP |
                  PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_MI_ICL_WE       | PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_MI_ICL |
                  PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_VTT_WE          |
                  PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_CVA_WE          );
      }

      // Enable path ctl
      reg.write(PE_CH_EN_PATH_CTL,
                PE_CH_EN_PATH_CTL_SEL_FEA_EN_WE   | PE_CH_EN_PATH_CTL_SEL_FEA_EN  |
                PE_CH_EN_PATH_CTL_SEL_FD_EN_WE    | PE_CH_EN_PATH_CTL_SEL_FD_EN   |
                PE_CH_EN_PATH_CTL_SEL_SYNC_EN_WE  | PE_CH_EN_PATH_CTL_SEL_SYNC_EN |
                PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE |
                PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE   |
                PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE  |
                PE_CH_EN_PATH_CTL_SP_EN_WE        );

      // Data Path Ctl
      reg.write(PE_CH_DA_PATH_CTL,
                PE_CH_DA_PATH_CTL_1_2_POL_WE          |
                PE_CH_DA_PATH_CTL_HIZ_MD_WE           |
                PE_CH_DA_PATH_CTL_HOLD_DATA_WE        |
                PE_CH_DA_PATH_CTL_HOLD_EN_WE          |
                PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE       | PE_CH_DA_PATH_CTL_SEL_FEA_DA    |
                PE_CH_DA_PATH_CTL_SEL_FD_DA_WE        | PE_CH_DA_PATH_CTL_SEL_FD_DA  |
                PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE   |
                PE_CH_DA_PATH_CTL_SEL_PAT_FB_WE       |
                PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE     |
                PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE     |
                PE_CH_DA_PATH_CTL_SEL_T_CK_WE         |
                PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE       |
                PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE       |
                PE_CH_DA_PATH_CTL_SP_D_WE             );

      // Compare A path ctl
      reg.write(PE_CH_CMP_PATH_CTL,
                PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_WE       |
                PE_CH_CMP_PATH_CTL_COMP_CK_POLARITY_WE  |
                PE_CH_CMP_PATH_CTL_TOGGLE_MODE_WE       |
                PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE    | PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT |
		PE_CH_CMP_PATH_CTL_SEL_SYNCH_CA_OUT_WE  |
                PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE        |
                PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE        |                                        // CA-Source (FEA Bypassed)
                PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_WE   |
                PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE       |
                PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_WE       | PE_CH_CMP_PATH_CTL_SEL_PE_DIAG    |
                PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE        | PE_CH_CMP_PATH_CTL_SEL_CA_SRC     |
                PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE     |
                PE_CH_CMP_PATH_CTL_SEL_CA_WE            | PE_CH_CMP_PATH_CTL_SEL_CA         |
                PE_CH_CMP_PATH_CTL_SP_CA_WE             );

      // Reset,Alarm, Flag ctl
      reg.write(PE_CH_RAF_CTL,
                PE_CH_RAF_CTL_SP_OT_WE       |
                PE_CH_RAF_CTL_SEL_OT_WE      |
                PE_CH_RAF_CTL_OT_EN_WE       |
                PE_CH_RAF_CTL_SEL_ICL_WE     |
                PE_CH_RAF_CTL_ICL_FLG_EN_WE  |
                PE_CH_RAF_CTL_EXT_ALM_EN_WE  |
                PE_CH_RAF_CTL_INT_ALM_EN_WE  |
                PE_CH_RAF_CTL_SP_FLG_WE      |
                PE_CH_RAF_CTL_OT_RST_WE      |
                PE_CH_RAF_CTL_ICL_RST_WE     |
                PE_CH_RAF_CTL_SP_CH_RST_WE   );

      // Ring Osc
      reg.write(PE_CH_RNG_OSC,
                PE_CH_RNG_OSC_RO_RST_WE  |
                PE_CH_RNG_OSC_RO_DLY_WE  |
                PE_CH_RNG_OSC_RO_WD_WE   |
                PE_CH_RNG_OSC_RO_PL_WE   |
                PE_CH_RNG_OSC_RO_ST_WE   |
                PE_CH_RNG_OSC_RO_EN_WE   );

      // F0 lvl = 0V
      reg.write(PE_CH_F0_LVL, 0x4C06);

      // F1 lvl = 1V
      reg.write(PE_CH_F1_LVL, 0x60DB);

      // F2 lvl = 0.45V
      reg.write(PE_CH_F2_LVL, 0x5794);

      // Current Clamp, DPC ctl
      reg.write(PE_CH_ICLAMP_DPC_CTL,
                PE_CH_ICLAMP_DPC_CTL_DPC_RS_EN_WE |
                PE_CH_ICLAMP_DPC_CTL_DPC_FL_EN_WE |
                PE_CH_ICLAMP_DPC_CTL_DPC_FL_WE    |
                PE_CH_ICLAMP_DPC_CTL_DPC_RS_WE    |
                PE_CH_ICLAMP_DPC_CTL_ICLMP_WE     | (0x7F << PE_CH_ICLAMP_DPC_CTL_ICLMP_OFFSET) );

      // Ch pwr dn1
      reg.write(PE_CH_PWR_DN1,
                PE_CH_PWR_DN1_TJ_ON_WE         | PE_CH_PWR_DN1_TJ_ON |
                PE_CH_PWR_DN1_MI_ILC_ON_WE     |
                PE_CH_PWR_DN1_ILC_ON_WE        |
                PE_CH_PWR_DN1_S_GND_ON_WE      | PE_CH_PWR_DN1_S_GND_ON       |
                PE_CH_PWR_DN1_F_GND_ON_WE      | PE_CH_PWR_DN1_F_GND_ON       |
                PE_CH_PWR_DN1_F2_LVL_ON_WE     | PE_CH_PWR_DN1_F2_LVL_ON      |
                PE_CH_PWR_DN1_CLMP_LVL_ON_WE   | PE_CH_PWR_DN1_CLMP_LVL_ON    |
                PE_CH_PWR_DN1_VTT_LVL_ON_WE    | PE_CH_PWR_DN1_VTT_LVL_ON     |
                PE_CH_PWR_DN1_F1_LVL_ON_WE     | PE_CH_PWR_DN1_F1_LVL_ON      |
                PE_CH_PWR_DN1_F0_LVL_ON_WE     | PE_CH_PWR_DN1_F0_LVL_ON      |
                PE_CH_PWR_DN1_MI_FI_ICI_ON_WE  | PE_CH_PWR_DN1_MI_FI_ICI_ON   |
                PE_CH_PWR_DN1_ICL_ON_WE        | PE_CH_PWR_DN1_ICL_ON         |
                PE_CH_PWR_DN1_PMU_ON_WE        | PE_CH_PWR_DN1_PMU_ON         |
                PE_CH_PWR_DN1_DRV_ON_WE        | PE_CH_PWR_DN1_DRV_ON         |
                PE_CH_PWR_DN1_CH_BIAS_ON_WE    | PE_CH_PWR_DN1_CH_BIAS_ON     |
                PE_CH_PWR_DN1_DAC_CEN_ON_WE    | PE_CH_PWR_DN1_DAC_CEN_ON     );

      // ch pwr dn2
      reg.write(PE_CH_PWR_DN2,
                PE_CH_PWR_DN2_FD_FEA_SG_WE           | (0x1 << PE_CH_PWR_DN2_FD_FEA_SG_OFFSET) |
                PE_CH_PWR_DN2_RTIO_DA_BASE_ON_WE     | PE_CH_PWR_DN2_RTIO_DA_BASE_ON     |
                PE_CH_PWR_DN2_RTIO_DA_SYNC_MD_ON_WE  | PE_CH_PWR_DN2_RTIO_DA_SYNC_MD_ON  |
                PE_CH_PWR_DN2_RTIO_DA_ASYNC_MD_ON_WE | PE_CH_PWR_DN2_RTIO_DA_ASYNC_MD_ON |
                PE_CH_PWR_DN2_RTIO_DA_FO_MD_ON_WE    | PE_CH_PWR_DN2_RTIO_DA_FO_MD_ON    |
                PE_CH_PWR_DN2_RTIO_EN_BASE_ON_WE     | PE_CH_PWR_DN2_RTIO_EN_BASE_ON     |
                PE_CH_PWR_DN2_RTIO_EN_SYNC_MD_ON_WE  | PE_CH_PWR_DN2_RTIO_EN_SYNC_MD_ON  |
                PE_CH_PWR_DN2_RTIO_EN_ASYNC_MD_ON_WE | PE_CH_PWR_DN2_RTIO_EN_ASYNC_MD_ON |
                PE_CH_PWR_DN2_DA_FD_FEA_ON_WE        | PE_CH_PWR_DN2_DA_FD_FEA_ON        |
                PE_CH_PWR_DN2_EN_FD_FEA_ON_WE        | PE_CH_PWR_DN2_EN_FD_FEA_ON        );

      // ch pwr dn3
      reg.write(PE_CH_PWR_DN3,
                PE_CH_PWR_DN3_CA_FD_FEA_ON_WE        | PE_CH_PWR_DN3_CA_FD_FEA_ON      |
                PE_CH_PWR_DN3_RTIO_COMP_PH_2_ON_WE   | PE_CH_PWR_DN3_RTIO_COMP_PH_2_ON |
                PE_CH_PWR_DN3_RTIO_COMP_BASE_ON_WE   | PE_CH_PWR_DN3_RTIO_COMP_BASE_ON |
                PE_CH_PWR_DN3_DIFF_COMP_ON_WE        | PE_CH_PWR_DN3_DIFF_COMP_ON      |
                PE_CH_PWR_DN3_COMP_A_ON_WE           | PE_CH_PWR_DN3_COMP_A_ON         );

      // setup ForceV/MeasureI mode
      reg.write(PMU_CFG,
            PMU_CFG_FVFI_WE | (0 << PMU_CFG_FVFI_OFFSET) |
            PMU_CFG_MVMI_WE | (1 << PMU_CFG_MVMI_OFFSET) );

      // set ForceV to 0V
      reg.write(PMU_FV_REF, 0x0);

      // Set Iclamp to Imax -lsb
      reg.write(PMU_IC_REF, PMU_IC_REF_VAL);

      // Ch Monitor Ctl
      reg.write(PE_CH_MON_CTL,
                PE_CH_MON_CTL_SEL_AUX_MON_N_WE  | (0x7 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET) |
                PE_CH_MON_CTL_SEL_AUX_MON_P_WE  | (0x7 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) |
                PE_CH_MON_CTL_SEL_MON_N_WE      |
                PE_CH_MON_CTL_SEL_MON_P_WE      );

      // Ch Diagnostics
      reg.write(PE_CH_DIAG,
                PE_CH_DIAG_I_CL_FILTER_WE     | (1 << PE_CH_DIAG_I_CL_FILTER_OFFSET ) |
                PE_CH_DIAG_CON_PMU_INT_ES_WE  |
                PE_CH_DIAG_CON_PMU_INT_EF_WE  |
                PE_CH_DIAG_SEL_AD_WE          );

      reg.write(CAL_SWITCH_CTL,
                CAL_SWITCH_CTL_BD_CHS_WE |
                CAL_SWITCH_CTL_BD_CHF_WE |
                CAL_SWITCH_CTL_CCAL_WE);

      //To disconnect all External DAC connections.
      reg.write(CAL_LOAD_CTL,
                CAL_LOAD_CTL_CON_D_AN_IN_WE |
                CAL_LOAD_CTL_CON_D_CAL_WE |
                CAL_LOAD_CTL_CON_TCAL_LVL_WE  |
                CAL_LOAD_CTL_RCAL_40MA_WE     |
                CAL_LOAD_CTL_RCAL_4MA_WE      |
                CAL_LOAD_CTL_RCAL_400UA_WE    |
                CAL_LOAD_CTL_RCAL_40UA_WE     |
                CAL_LOAD_CTL_RCAL_4UA_WE      |
                CAL_LOAD_CTL_RCAL_LOAD_SWF_WE |
                CAL_LOAD_CTL_RCAL_LOAD_SWS_WE );
    }// for segment
  }// for portRevIdx

  //configure the Drive Data Differential N channels to receive the data from the P channels.
  //For example in PE0, pin channel 9 and 11 will get the inverted data from pin channel 8 and 10.
  Core::Resource diffNegRsrcs("MP1_IODIFF_NEG");//9,11,21,23,33,35,45,47,57,59,71,83
  diffNegRsrcs &= hwc.getResource(); // only select this segment.
  for (Core::SegmentRsrcIter segItr(diffNegRsrcs); !segItr.atEnd(); ++segItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    reg.setResource(hwc.getResource());

    // Data Path Ctl
    reg.write(PE_CH_DA_PATH_CTL,
              PE_CH_DA_PATH_CTL_1_2_POL_WE          | PE_CH_DA_PATH_CTL_1_2_POL |
              PE_CH_DA_PATH_CTL_HIZ_MD_WE           |
              PE_CH_DA_PATH_CTL_HOLD_DATA_WE        |
              PE_CH_DA_PATH_CTL_HOLD_EN_WE          |
              PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE       | PE_CH_DA_PATH_CTL_SEL_FEA_DA |
              PE_CH_DA_PATH_CTL_SEL_FD_DA_WE        | PE_CH_DA_PATH_CTL_SEL_FD_DA  |
              PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE   | (0x1 << PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_OFFSET) |
              PE_CH_DA_PATH_CTL_SEL_PAT_FB_WE       |
              PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE     |
              PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE     |
              PE_CH_DA_PATH_CTL_SEL_T_CK_WE         |
              PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE       | PE_CH_DA_PATH_CTL_SEL_PAT_DA |
              PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE       |
              PE_CH_DA_PATH_CTL_SP_D_WE             );

    Core::HwStatus::ItemPtr lvlBusy(segItr->currRegisterBus()->getStatusItem("LVLBSY").get());
    Core::HwStatus::TagPtr lvlTag(reg.getTag(0));
    if (!hwc.isSimMode())
      lvlTag->append(Core::HwStatus::Event(lvlBusy, Core::HwStatus::IsClear), 1000000);
    reg.waitForTag(lvlTag);
  }

  // Configure the clock channels to ALT_T_CK_P/N.
  // ALT_T_CK_P/N is the clock source (only available for differential clock PE channels 10 and 11, for normal data PE channels 0 to 9, this is set to low)
  // For example in PE0, pin channel 10 and 11 will be set to  ALT_T_CK_P/N.
  Core::Resource allClocksRsrcs("MP1_CLOCK");//10,11,22,23,34,35,46,47,58,59,70,71,82,83
  allClocksRsrcs &= hwc.getResource(); // only select this segment.
  for (Core::SegmentRsrcIter segItr(allClocksRsrcs); !segItr.atEnd(); ++segItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    reg.setResource(hwc.getResource());

    // Data Path Ctl
    reg.write(PE_CH_DA_PATH_CTL,
                PE_CH_DA_PATH_CTL_SEL_T_CK_WE |  PE_CH_DA_PATH_CTL_SEL_T_CK );

    Core::HwStatus::ItemPtr lvlBusy(segItr->currRegisterBus()->getStatusItem("LVLBSY").get());
    Core::HwStatus::TagPtr lvlTag(reg.getTag(0));
    if (!hwc.isSimMode())
      lvlTag->append(Core::HwStatus::Event(lvlBusy, Core::HwStatus::IsClear), 1000000);
    reg.waitForTag(lvlTag);
  }
}
