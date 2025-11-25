/*************************************************************************\
* (c) Copyright 2017-2018 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "VI1SmartMatrix.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "XDB/Phoenix/derived/registers/PHX_VI1.h"
#include "boost/lexical_cast.hpp"

using namespace LTXC;
using Phoenix::VI1SmartMatrix;

VI1SmartMatrix::VI1SmartMatrix(Core::InstrumentInfo &iInfo, Core::SPI_Bus &spi, Core::JTagPort &jtag,
                               Core::RegisterBus &rbus, const XDB::RegisterTable &spiRegs) :
  InstrumentModule(iInfo, "Matrix"),
  _myFpga(iInfo, getName()),
  _rawBus(spi, rbus, "MatrixBus", 5, true, spiRegs),
  _mtxBus(_rawBus.registerToBusManager())
{ 
  registerFpga(_myFpga);

  _myFpga.setJTagDevice(*new Core::JTagDevice(jtag, getName(), 1, Core::JTagDevice::getControl("XC6S")));

  using namespace PHX_VI1x::SEG1::CPID;
  _iMtxErr     = rbus.registerStatusItem (new Core::HwRegisterStatus(rbus, GPIO, GPIO_GPIO1_RDAT, 0, true,
                                    "MtxERR",   Core::HwStatus::Error));
  _iMtxBusyDly = rbus.registerStatusItem (new Core::HwRegisterStatus(rbus, GPIO, GPIO_GPIO2_RDAT | GPIO_GPIO3_RDAT, 0, true,
                                    "MtxBusyDly",  Core::HwStatus::Busy));
}

VI1SmartMatrix::~VI1SmartMatrix()
{
}

void VI1SmartMatrix::finalizeConstruction()
{
  getInstrInfo().getInstr().getBus().registerRegBus(_mtxBus); // Make available to all.
}

void VI1SmartMatrix::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
  _rawBus.addTestRegisters(rset, getName()); // All we have is the FPGA_DIAG register provided by the IP module.
}

void VI1SmartMatrix::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
  _rawBus.addTestHydrants(hset, getName()); // All we have is the SPIIP_LFSR hydrant provided by the IP module.
}

void VI1SmartMatrix::initBus(const Cosmos::BitMask &mtxMask)
{
  Cosmos::BitMask mtxHw("0-31"); // VI1 SmartMatrix uses 32 HW resources.
  if (mtxMask.any())
    mtxHw.shift(mtxMask.first());
  _rawBus.setupBusInfo(mtxMask, mtxHw);
}

void VI1SmartMatrix::createMatrixHwResources()
{
  setRsrcList(_rawBus.getBaseMask()); // Build a RsrcId for our module.
  _rawBus.assignRsrcId(getRsrcId()); // Then assign it back to the Bus.

  Cosmos::BitMask hwHF("0-15");
  Cosmos::BitMask hwHS("16-31");
  Cosmos::BitMask hwChan1("0,16..31");
  Cosmos::BitMask hwChan2("1,17..31");
  Cosmos::BitMask hwChan3("2,18..31");
  Cosmos::BitMask hwChan4("3,19..31");
  Cosmos::BitMask hwChan5("4,20..31");
  Cosmos::BitMask hwChan6("5,21..31");
  Cosmos::BitMask hwChan7("6,22..31");
  Cosmos::BitMask hwChan8("7,23..31");
  Cosmos::BitMask hwChan9("8,24..31");
  Cosmos::BitMask hwChan10("9,25..31");
  Cosmos::BitMask hwChan11("10,26..31");
  Cosmos::BitMask hwChan12("11,27..31");
  Cosmos::BitMask hwChan13("12,28..31");
  Cosmos::BitMask hwChan14("13,29..31");
  Cosmos::BitMask hwChan15("14,30..31");
  Cosmos::BitMask hwChan16("15,31..31");
  hwHF.shift(_mtxBus.getBaseRsrc());
  hwHS.shift(_mtxBus.getBaseRsrc());
  hwChan1.shift(_mtxBus.getBaseRsrc());
  hwChan2.shift(_mtxBus.getBaseRsrc());
  hwChan3.shift(_mtxBus.getBaseRsrc());
  hwChan4.shift(_mtxBus.getBaseRsrc());
  hwChan5.shift(_mtxBus.getBaseRsrc());
  hwChan6.shift(_mtxBus.getBaseRsrc());
  hwChan7.shift(_mtxBus.getBaseRsrc());
  hwChan8.shift(_mtxBus.getBaseRsrc());
  hwChan9.shift(_mtxBus.getBaseRsrc());
  hwChan10.shift(_mtxBus.getBaseRsrc());
  hwChan11.shift(_mtxBus.getBaseRsrc());
  hwChan12.shift(_mtxBus.getBaseRsrc());
  hwChan13.shift(_mtxBus.getBaseRsrc());
  hwChan14.shift(_mtxBus.getBaseRsrc());
  hwChan15.shift(_mtxBus.getBaseRsrc());
  hwChan16.shift(_mtxBus.getBaseRsrc());

  Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
  rmgr.growResourceGroup("VI1_MtxHw",  _mtxBus.getBaseMask());
//    rmgr.growResourceGroup("VI1_MtxHw_Sense", hwHS|hwLS);
  rmgr.growResourceGroup("VI1_MtxHw_HF", hwHF);
  rmgr.growResourceGroup("VI1_MtxHw_HS", hwHS);
//    rmgr.growResourceGroup("VI1_MtxHw_LS", hwLS);
  rmgr.growResourceGroup("VI1_MtxHw_C1", hwChan1);
  rmgr.growResourceGroup("VI1_MtxHw_C2", hwChan2);
  rmgr.growResourceGroup("VI1_MtxHw_C3", hwChan3);
  rmgr.growResourceGroup("VI1_MtxHw_C4", hwChan4);
  rmgr.growResourceGroup("VI1_MtxHw_C5", hwChan5);
  rmgr.growResourceGroup("VI1_MtxHw_C6", hwChan6);
  rmgr.growResourceGroup("VI1_MtxHw_C7", hwChan7);
  rmgr.growResourceGroup("VI1_MtxHw_C8", hwChan8);
  rmgr.growResourceGroup("VI1_MtxHw_C9", hwChan9);
  rmgr.growResourceGroup("VI1_MtxHw_C10", hwChan10);
  rmgr.growResourceGroup("VI1_MtxHw_C11", hwChan11);
  rmgr.growResourceGroup("VI1_MtxHw_C12", hwChan12);
  rmgr.growResourceGroup("VI1_MtxHw_C13", hwChan13);
  rmgr.growResourceGroup("VI1_MtxHw_C14", hwChan14);
  rmgr.growResourceGroup("VI1_MtxHw_C15", hwChan15);
  rmgr.growResourceGroup("VI1_MtxHw_C16", hwChan16);

  // For System debug support add individual NODE resources for use with PeekPoke tool
  Cosmos::BitMask tMsk;
  for (int idx(0); idx < 32; ++idx) {
    tMsk = 0; tMsk += idx + getBaseRsrc();

    const char* suff[] = { "_HF", "_HS"};
    int chanId = (idx & 0xF);
    int suffId = (idx / 16);
     
    std::string chnName = "Slot";
    chnName += boost::lexical_cast<std::string>(getSlotId());
    chnName += ".MtxHw_C";
    chnName += boost::lexical_cast<std::string>(chanId +1);
    chnName += suff[suffId];
    rmgr.createResourceGroup(chnName, tMsk); // First name is the User AdapterBoard channel ID.
  }
}

bool VI1SmartMatrix::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
  if (!_iMtxErr->isSet()) return false; // Exit if no errs to process

  Core::HWContext hwc;
  Core::Register &reg(hwc.getRegister());
  if (reg.isSimMode()) return false;

  using namespace PHX_VI1x::SPIBUS::SMTX; // Set to SmartMatrix register space.
  reg.setRegisterBus(_mtxBus);

  unsigned int mtxStat(reg.read(STATUS)); // Read the raw status.

  // Process Mtx error status.
  std::stringstream detail;
  detail<<"MTXERR(0x"<<std::hex<<mtxStat<<std::dec<<"):";
  if (mtxStat & (STATUS_F_ERR | STATUS_F_OVF)) {
    if (mtxStat & STATUS_F_ERR) detail<<" ERR";
    if (mtxStat & STATUS_F_OVF) detail<<" OVF";
    // clear latched status.
    reg.write(STATUS, STATUS_F_ERR | STATUS_F_OVF);
  }
  estat.insertError(getSlotId(), 0x40000010, detail.str());
  return true;
}

//--------------------------------------------------------------------------

bool VI1SmartMatrix::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
  bool alive(false);
  if (_state >= Instanciated) {
    Core::Register &reg(hwc.getRegister());
    using namespace PHX_VI1x::SPIBUS::SMTX; // Set to SmartMatrix register space.
    reg.setRegisterBus(_mtxBus);
    unsigned int const mtxStat(reg.read(STATUS)); // Read the raw status, bit 15 should be hardwired to 0
    reg.write(FPGA_DIAG, 0x1717);
    unsigned int const hwr1(reg.read(FPGA_REV));
    unsigned int const dbg1(reg.read(FPGA_DIAG));  // this should read back the last value written to this register
    reg.write(FPGA_DIAG, 0x1b7f);
    unsigned int const hwr2(reg.read(FPGA_REV));
    unsigned int const dbg2(reg.read(FPGA_DIAG));  // this should read back the last value written to this register
    unsigned int const dbg3(reg.read(FPGA_DIAG));  // this should read back the last value written to this register with (LSN+1)%16
    alive = (
         (0xdeadbad1 != mtxStat) &&
         (0 == (mtxStat & 0x8000)) &&
         (hwr1 == hwr2) &&
         (dbg1 == 0x1717) &&
         (dbg2 == 0x1b7f) &&
         (dbg3 == 0x1b70));
    alive |= hwc.isSimMode();
    if (!alive && (str != 0))
      *str << std::hex << "( " << mtxStat << ", " << hwr1 << ", " << dbg1 << ", " << hwr2 << ", " << dbg2 << ", " << dbg3 << " ) " << std::dec;
  }
  if (str) *str << getStateString(alive);
  return alive;
}

void VI1SmartMatrix::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  if (_state != Configured) return; // Do no redo other than first time.

  if (isAlive(hwc)) {
    _state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
    using namespace PHX_VI1x::SPIBUS::SMTX; // Set to SmartMatrix register space.
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_mtxBus);
    unsigned int designRev(reg.read(FPGA_REV));
    unsigned int   pureRev(designRev & (FPGA_REV_MAJOR | FPGA_REV_MINOR));
    setFpgaDesignRev(_myFpga, designRev, pureRev);

    _rawBus.configFinalize(hwc);
  }
  else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
    _state = ConfigError;
}

//--------------------------------------------------------------------------
void VI1SmartMatrix::selfInit(Core::HWContext &hwc)
{
  selfReset(hwc);
}

namespace {
  // SMUX Dma-DSEL table, 2 values per 32-bit entry.
  //   Dly0= 50us, Dly1= 200us, Dly2= 300us, Dly3= 500us. Must be in ascending order.
  //          RELAY  Port:    Bb  Aa      Dd  Cc      Alt-Aa          Xx
  const int dselTbl[] = { 0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node  0 - Chan1_HF  0x00200020, 0x00200020, 0x00000020, 0x00000000
                          0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node  1 - Chan2_HF
                          0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node  2 - Chan3_HF
                          0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node  3 - Chan4_HF
                          0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node  4 - Chan5_HF
                          0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node  5 - Chan6_HF
                          0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node  6 - Chan7_HF
                          0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node  7 - Chan8_HF
                          0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node  8 - Chan9_HF
                          0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node  9 - Chan10_HF
                          0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node 10 - Chan11_HF
                          0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node 11 - Chan12_HF
                          0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node 12 - Chan13_HF
                          0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node 13 - Chan14_HF
                          0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node 14 - Chan13_HF
                          0x00200020, 0x00200020, 0x00000020, 0x00000000, // Node 15 - Chan16_HF

                          0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 16 - Chan1_HS  0x00310031, 0x00310031, 0x00000031, 0x00000000
                          0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 17 - Chan2_HS
                          0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 18 - Chan3_HS
                          0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 19 - Chan4_HS
                          0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 20 - Chan5_HS
                          0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 21 - Chan6_HS
                          0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 22 - Chan7_HS
                          0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 23 - Chan8_HS
                          0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 24 - Chan9_HS
                          0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 25 - Chan10_HS
                          0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 26 - Chan11_HS
                          0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 27 - Chan12_HS
                          0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 28 - Chan13_HS
                          0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 29 - Chan14_HS
                          0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 30 - Chan15_HS
                          0x00310031, 0x00310031, 0x00000031, 0x00000000, // Node 31 - Chan16_HS
  };
  const Cosmos::ConstArrayOfInt dselArr(dselTbl, sizeof(dselTbl)/sizeof(int), false);
}

void VI1SmartMatrix::selfReset(Core::HWContext &hwc)
{
  Core::Register &reg(hwc.getRegister());
  {
    using namespace PHX_VI1x::SEG1::CPID; // Point to Seg1 bus and assure GPIO settings are correct.
    reg.setRegisterBus(getInstrInfo().getInstr().getRegisterBusByIndex(1)); // Get Seg1 bus.
    reg.write(GPIO, GPIO_GPIO1_WE | GPIO_GPIO2_WE | GPIO_GPIO3_WE); // Force GPIO1-3 (err/dly/busy) to RD mode.
  }
  {
    using namespace PHX_VI1x::SPIBUS::SMTX; // Set to SmartMatrix register space.
    reg.setRegisterBus(_mtxBus);
    reg.write(DVAL_P, (DVAL_P_FIFO_RESET_WE | DVAL_P_FIFO_RESET | DVAL_P_PTR_WE));
    reg.write(DVAL,   50); // Val 0 = reed relay(1Amp)  open delay =   50us
    reg.write(DVAL,  200); // Val 1 = photoMos switch   open delay =  200us  
    reg.write(DVAL,  300); // Val 2 = reed relay(1Amp) close delay =  300us  
    reg.write(DVAL,  500); // Val 3 = photoMos switch  close delay =  500us

    reg.write(DSEL_P, (DSEL_P_ID_WE)); // Load the hard-wired table.
    try { // catch the exception in case of any issue in dmaWrite
      reg.dmaWrite(DSEL, dselArr);
    }
    catch (Cosmos::BaseException &exc) {
      std::cout<<std::endl
      <<"**** Warning: Failed doing dmaWrite in config."<<std::endl
      <<" Instrument="<<getInstrInfo().getName()
      <<" Slot="<<getInstrInfo().getSlotId()
      <<", error:"<<exc.getErrorData().getDetail()
      <<std::endl;
    }
    Cosmos::BaseException::clearException();
  }
}

//--------------------------------------------------------------------------
