//-----------------------------------------------------------------------------------------------------
// WDSPJESDSupport.cpp
//-----------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *   WDSP/D JESD Support Module
*/

//-----------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------
#include "ADCRegisters.h"
#include "JESDINTRegisters.h"
#include "WDSPJESDSupport.h"
#include "WDSPHMCSupport.h"
#include "WDSPConfigSupport.h"
#include "config/icpi_wdsp/WDSPGlobals.h"
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SitelessHwResource.h"
#include "instrument_generic/generic/Instrument.h"
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
#include "Profiler/Region_Timer.hxx"
#endif

using namespace LTXC;
using WDSP_DIG::WDSPJESDSupport;

namespace {

  std::vector<LTXC::WDSP_DIG::WDSPSupport::initVals> expectData = {
    {FPGA_JESD_SCRAMBLING, INIT_FPGA_JESD_SCRAMBLING},
    {SYSREF_HANDLING, INIT_SYSREF_HANDLING},
    {FPGA_JESD_FRAMES, INIT_FPGA_JESD_FRAMES},
    {FPGA_JESD_MULTIFRAMES, INIT_FPGA_JESD_MULTIFRAMES},
    {FPGA_LANE_MASK, INIT_FPGA_LANE_MASK},
    {FPGA_SUBCLASS_MODE, INIT_FPGA_SUBCLASS_MODE} };

  static bool isSim = Core::TesterBusIf::isSimMode();

  bool isBetween(unsigned int low, unsigned int high, unsigned int val)
  {
    return ((val - low) <= (high-low));

  }
}

const WDSPJESDSupport &WDSPJESDSupport::reference() {
  static WDSPJESDSupport instance;
  return instance;
}

// ----------------------------------------------------------------------------
// Initialize the FPGA JESD
// ----------------------------------------------------------------------------
bool WDSPJESDSupport::Init(Core::HWContext& hwc) const {
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
  Region_Timer rt("WDSPJESDSupport::Init", __FILE__, __LINE__, 0);
#endif
  bool status(true);
  int retryCount(isSim ? 1 : 200);
  using namespace WDSP_DIG::SEG1::SAIL; // Set to SAILBOAT FPGA reg-space.
  Core::Register &reg(hwc.getRegister());
  const Core::Resource &rsrc(hwc.getResource());

  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    reg.setResource(segItr.getFirstResourceItem());
    reg.write(DIG_JESD_CSR, DIG_JESD_CSR_JESD_REG_RST); // Reset the Jesd Xilinx IP cores
    // Check DIG_JESD_CSR busy bit
    bool retry(!isSim);
    unsigned int rdata = 0;
    for (int count = 0; count < retryCount; ++count) {
      rdata = reg.read(DIG_JESD_CSR);
      if ((rdata & 0x1) != 0x0) {
        //std::cout << "In Jesd Xilinx Hard Reset Polling\n";
        Cosmos::MicroSecDelay::wait(100); // Wait 100 uS
      }
      else {
        retry = false;
        break;
      }
    }
    if (retry) {
      std::cout<<"**WDSP/D-JESD Busy error in : WDSPJESDSupport::Init(), DIG_JESD_CSR=0x"<<std::hex<<rdata<<std::dec<<" (";
      std::cout<<" BUSY";
      std::cout<<" )"<<std::endl;
      return false;
    }
  }

  status = PowerUpDownPllCircuits(hwc);
  status &= SetDefaultPllParams(hwc);
  status &= WriteToInternalJesd(hwc, FPGA_JESD_SCRAMBLING, INIT_FPGA_JESD_SCRAMBLING); // enable scrambling
  status &= WriteToInternalJesd(hwc, SYSREF_HANDLING, INIT_SYSREF_HANDLING); // enable sysref, align on all pulses
  status &= WriteToInternalJesd(hwc, FPGA_JESD_FRAMES, INIT_FPGA_JESD_FRAMES); // F-1
  status &= WriteToInternalJesd(hwc, FPGA_JESD_MULTIFRAMES, INIT_FPGA_JESD_MULTIFRAMES);  // K = 32, this is K-1
  status &= WriteToInternalJesd(hwc, FPGA_LANE_MASK, INIT_FPGA_LANE_MASK); // all 8 lanes in use
  status &= WriteToInternalJesd(hwc, FPGA_SUBCLASS_MODE, INIT_FPGA_SUBCLASS_MODE); // subclass 1

  return status;
}

// ----------------------------------------------------------------------------
// Helper function to write to the internal Jesd
// Accesses DIG_JESD_INTEG hydrant in the Sailboat FPGA
// ----------------------------------------------------------------------------
bool WDSPJESDSupport::WriteToInternalJesd(Core::HWContext& hwc, unsigned int addr, unsigned int data) const {
  using namespace WDSP_DIG::SEG1::SAIL; // Set to SAILBOAT FPGA reg-space.
  Core::Register &reg(hwc.getRegister());
  const Core::Resource &rsrc(hwc.getResource());

  if (isSim) // Validate addr to be written is a valid Jesd register addr (in Sim only)
  {
    bool isValidWrAddr = ((addr % 4) == 0) && (isBetween(0x004,0x034,addr) || isBetween(0x400,0x41c,addr) || isBetween(0x80c,0x81c,addr));
    if (!isValidWrAddr)
    {
      std::cout << "WDSP/D JESD Error: Not a valid JESD write address\n";
      return false;
    }
  }
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    reg.setResource(segItr.getFirstResourceItem());
    reg.write(DIG_JESD_INTREG_P, addr);
    reg.write(DIG_JESD_INTREG, data);
  }
  return true;
}

// ----------------------------------------------------------------------------
// Helper function to read from the internal Jesd
// Accesses DIG_JESD_INTEG hydrant in the Sailboat FPGA
// ----------------------------------------------------------------------------
bool WDSPJESDSupport::ReadFromInternalJesd(Core::HWContext& hwc, unsigned int addr, unsigned int& val) const {
  using namespace WDSP_DIG::SEG1::SAIL; // Set to SAILBOAT FPGA reg-space.
  Core::Register &reg(hwc.getRegister());
  reg.setResource(hwc.getResource());

  if (isSim) // Validate addr to be read is a valid Jesd register addr (in Sim only)
  {
    bool isValidRdAddr = ((addr % 4) == 0) && (isBetween(0x000,0x03c,addr) || isBetween(0x400,0x41c,addr) || isBetween(0x800,0x9fc,addr));
    if (!isValidRdAddr)
    {
      std::cout << "WDSP/D JESD Error: Not a valid JESD read address\n";
      return false;
    }
  }
  reg.write(DIG_JESD_INTREG_P, addr);
  val = reg.read(DIG_JESD_INTREG);
  return true;
}

// ----------------------------------------------------------------------------
// Helper function to write to the Rx Phy Jesd
// Accesses DIG_JESD_PHY_DAT hydrant in the Sailboat FPGA
// ----------------------------------------------------------------------------
bool WDSPJESDSupport::WriteToPhyJesd(Core::HWContext& hwc, unsigned int addr, unsigned int data) const {
  using namespace WDSP_DIG::SEG1::SAIL; // Set to SAILBOAT FPGA reg-space.
  Core::Register &reg(hwc.getRegister());
  const Core::Resource &rsrc(hwc.getResource());

  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    reg.setResource(segItr.getFirstResourceItem());
    reg.write(DIG_JESD_PHY_DAT_P, addr);
    reg.write(DIG_JESD_PHY_DAT, data);
  }
  return true;
}

// ----------------------------------------------------------------------------
// Helper function to read from the Rx Phy Jesd
// Accesses DIG_JESD_PHY_DAT hydrant in the Sailboat FPGA
// ----------------------------------------------------------------------------
bool WDSPJESDSupport::ReadFromPhyJesd(Core::HWContext& hwc, unsigned int addr, unsigned int& val) const {
  using namespace WDSP_DIG::SEG1::SAIL; // Set to SAILBOAT FPGA reg-space.
  Core::Register &reg(hwc.getRegister());
  reg.setResource(hwc.getResource());

  reg.write(DIG_JESD_PHY_DAT_P, addr);
  val = reg.read(DIG_JESD_PHY_DAT) & 0xffffffff;
  return true;
}

// ----------------------------------------------------------------------------
// Helper function to read modify write from the Rx Phy Jesd
// Accesses DIG_JESD_PHY_DAT hydrant in the Sailboat FPGA
//                                      phyAddr,      commonAddr,             readAddr,             writeAddr, dataAndVal, dataOrVal
// example: ReadModifyWriteToPhyJesd(hwc,  0x14, COMMON_DRP_ADDR, COMMON_DRP_DATA_READ, COMMON_DRP_DATA_WRITE,     0xff00,       78)
// ----------------------------------------------------------------------------
bool WDSPJESDSupport::ReadModifyWriteToPhyJesd(Core::HWContext& hwc, unsigned phyAddr, unsigned commonAddr,
                                                 unsigned readAddr, unsigned writeAddr, unsigned dataAndVal, unsigned dataOrVal) const
{
  using namespace WDSP_DIG::SEG1::SAIL; // Set to SAILBOAT FPGA reg-space.

  Core::Register &reg(hwc.getRegister());
  const Core::Resource &rsrc(hwc.getResource());

  // to save time read one resource per slot and write all resources of that slot
  // to the same value. Tim A says we should be able to read 1 resource per board.
  unsigned readVal(0);
  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {

    // use the first resource of the slot to do the read from
    Core::SitelessHwResource rsrcSiteLess(*slotItr);      
    Core::SegmentRsrcIter segItr(rsrcSiteLess);

    // set  resource and perform the read on the first resource from the segment.
    // DIG_JESD_PHY_DAT_P and DIG_JESD_PHY_DAT are per segment.
     reg.setResource(segItr.getFirstResourceItem());

    // write the read addr to read from phyJesd
    unsigned writeRAddrData(phyAddr | 0x40000000);
    reg.write(DIG_JESD_PHY_DAT_P, commonAddr);
    reg.write(DIG_JESD_PHY_DAT, writeRAddrData);

    // read the data from phyJesd
    reg.write(DIG_JESD_PHY_DAT_P, readAddr);
    readVal = (reg.read(DIG_JESD_PHY_DAT) & 0xffffffff);

    for (; !segItr.atEnd(); ++segItr) {

      // Set the rsource and perfrom the write to phyJesd
      reg.setResource(segItr.getFirstResourceItem());

      // Write the write data to phyJesd
      unsigned writeData((readVal & dataAndVal) | dataOrVal);
      reg.write(DIG_JESD_PHY_DAT_P, writeAddr);
      reg.write(DIG_JESD_PHY_DAT, writeData);

      // write the write addr to phyJesd
      unsigned writeAddrData(phyAddr | 0x80000000);
      reg.write(DIG_JESD_PHY_DAT_P, commonAddr);
      reg.write(DIG_JESD_PHY_DAT, writeAddrData);
    }
  }
  return true;
}

// ----------------------------------------------------------------------------
// Power up the QPLL circuit, and power sown the CPLL circuit
// ----------------------------------------------------------------------------
bool WDSPJESDSupport::PowerUpDownPllCircuits(Core::HWContext& hwc) const
{
  WriteToPhyJesd(hwc, SET_COMMON, 0); // Common 0 select
  WriteToPhyJesd(hwc, QPLL_CTRL, 0); // Pwr up QPLL0
  WriteToPhyJesd(hwc, SET_COMMON, 1); // Common 1 select
  WriteToPhyJesd(hwc, QPLL_CTRL, 0); // Pwr up QPLL1

  for(int xcvr_num(0); xcvr_num < 8; ++xcvr_num)
  {
    WriteToPhyJesd(hwc, SET_TRANSCEIVER, xcvr_num); // Transceiver select
    WriteToPhyJesd(hwc, CPLL_CTRL, 1); // Pwr down CPLL
    WriteToPhyJesd(hwc, TX_TRANSCEIVER_CTRL, 0x3); // Pwr down TX transceiver
  }
  return true;
}

// ----------------------------------------------------------------------------
// Set default PLL paramters (QPLL 1 selected). To be called in JESD Init()
// ----------------------------------------------------------------------------
bool WDSPJESDSupport::SetDefaultPllParams(Core::HWContext& hwc) const
{
  WriteToPhyJesd(hwc, QPLL_SELECT, 2); // Select QPLL1
  for (int common(0); common < 2; ++common)
  {
    WriteToPhyJesd(hwc, SET_COMMON, common); // Common 0/1 select
    ReadModifyWriteToPhyJesd(hwc, 0x14, COMMON_DRP_ADDR, COMMON_DRP_DATA_READ, COMMON_DRP_DATA_WRITE, 0xff00, 78); // Set QPLL0 N=80  
    ReadModifyWriteToPhyJesd(hwc, 0x94, COMMON_DRP_ADDR, COMMON_DRP_DATA_READ, COMMON_DRP_DATA_WRITE, 0xff00, 38); // Set QPLL1 N=40  

    ReadModifyWriteToPhyJesd(hwc, 0x18, COMMON_DRP_ADDR, COMMON_DRP_DATA_READ, COMMON_DRP_DATA_WRITE, 0xf07f, (16 << 7)); // Set QPLL0 M=1  
    ReadModifyWriteToPhyJesd(hwc, 0x98, COMMON_DRP_ADDR, COMMON_DRP_DATA_READ, COMMON_DRP_DATA_WRITE, 0xf07f, (16 << 7)); // Set QPLL1 M=1  
  }

  for(int xcvr_num(0); xcvr_num < 8; ++xcvr_num)
  {
    WriteToPhyJesd(hwc, SET_TRANSCEIVER, xcvr_num); // Transceiver select
    ReadModifyWriteToPhyJesd(hwc, 0x63, XCVR_DRP_ADDR, XCVR_DRP_DATA_READ, XCVR_DRP_DATA_WRITE, 0xfff8, 0); // Set D=1  
  }
  return true;
}

// ----------------------------------------------------------------------------
// Change PLL paramters for QPLL1, QPLL0, or CPLL(not used)
// ----------------------------------------------------------------------------
bool WDSPJESDSupport::ChangePllParams(Core::HWContext& hwc, wdspPllSelect pllSel, uint32_t d) const
{
  if (pllSel == CPLL) {
    std::cout << "In WDSPJESDSupport::ChangePllParams(), CPLL is not supported\n";
    return false;
  }
  
  WriteToPhyJesd(hwc, QPLL_SELECT, pllSel); // Select QPLL0 or QPLL1
  for(int xcvr_num(0); xcvr_num < 8; ++xcvr_num)
  {
    WriteToPhyJesd(hwc, SET_TRANSCEIVER, xcvr_num); // Transceiver select
    ReadModifyWriteToPhyJesd(hwc, 0x63, XCVR_DRP_ADDR, XCVR_DRP_DATA_READ, XCVR_DRP_DATA_WRITE, 0xfff8, (d - 1)); // Set D=0 or D=1
  }
  return true;
}

// ----------------------------------------------------------------------------
// Sync the JESD interface across the FPGA, ADC, and HMC
// ----------------------------------------------------------------------------
bool WDSPJESDSupport::SyncJesd(Core::HWContext& hwc) const {
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
  Region_Timer rt("WDSPJESDSupport::SyncJesd", __FILE__, __LINE__, 0);
#endif
  using namespace WDSP_DIG::SEG1::SAIL; // Set to SAILBOAT FPGA reg-space
  Core::Register &reg(hwc.getRegister());
  const Core::Resource &rsrc(hwc.getResource());  
  const WDSPHMCSupport &hmcRef(WDSPHMCSupport::reference());
  int retryCount(isSim ? 1 : 200);
  unsigned int sysrefEvents[2] = {0,0};

  hmcRef.EnableTimer(hwc);

  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    Core::Instrument &instr(segItr.getInstrument());
    int slot = segItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    int instrRelId(segItr.getFirstResourceItem().getInstrRelativeId());
    WDSPConfigSupport::getAdcRsrcStrFromRelId(instrRelId, slot, adcRsrcName, adcRegbusName);
    reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
    sysrefEvents[instrRelId/MAX_RESOURCES_PER_SEGMENT] = reg.read(SYSREF_STATUS_3);
    unsigned int newVal = 0x2;
    unsigned int oldVal = reg.read(SYSREF_CTRL_1);
    unsigned int clearedVal = oldVal & ~(0x7); // Clear bits [0:2]
    newVal = (((newVal << 1) & 0x7)) | clearedVal; // Set bits [1:2]
    reg.write(SYSREF_CTRL_1, newVal); // Set N-shot sysref (ADC to wait for N sysref pulses)
    reg.write(DDC_SYNC_CTRL, 0x3); // Enable NCO sync

    // Check serdes PLL lock
    bool retry(!isSim);
    for (int count = 0; count < retryCount; ++count) {
      unsigned int val = reg.read(PLL_STAT);
      if ((val & PLL_LOCK) != PLL_LOCK) {
        //std::cout << "Did not obtain PLL lock for the " << count << " time\n";
        Cosmos::MicroSecDelay::wait(100); // Wait 100 uS
      }
      else {
        //std::cout << "Obtained PLL lock\n";
        retry = false;
        break;
      }
    }
    if (retry) {
      std::cout << "WDSP/D Error: Failed to get PLL lock after 200 tries in WDSPJESDSupport::SyncJesd()\n";
      return false;
    }

    reg.setResource(segItr.getFirstResourceItem()); // Set Sailboat resource    
    reg.write(DIG_JESD_CSR, 0x1); // Reset the Jesd interface to the Adc
  }

  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    reg.setResource(segItr.getFirstResourceItem()); // Set Sailboat resource    
    // Check DIG_JESD_CSR busy bit
    bool retry = !isSim;
    unsigned int rdata = 0;
    for (int count = 0; count < retryCount; ++count) {
      rdata = reg.read(DIG_JESD_CSR);
      if (rdata != 0x0) {
        //std::cout << "In Hard Reset Polling\n";
        Cosmos::MicroSecDelay::wait(100); // Wait 100 uS
      }
      else {
        retry = false;
        break;
      }
    }
    if (retry) {
      std::cout<<"**WDSP/D-JESD Busy error: DIG_JESD_CSR=0x"<<std::hex<<rdata<<std::dec<<" (";
      std::cout<<" BUSY";
      std::cout<<" )"<<std::endl;
      return false;
    }
  }

  hmcRef.SendSysrefPulse(hwc);

  bool keepWaiting(!isSim);
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    Core::Instrument &instr(segItr.getInstrument());
    int slot = segItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    int instrRelId(segItr.getFirstResourceItem().getInstrRelativeId());
    WDSPConfigSupport::getAdcRsrcStrFromRelId(instrRelId, slot, adcRsrcName, adcRegbusName);
    reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
    for (int count = 0; count < retryCount; ++count) {
      if ((reg.read(SYSREF_STATUS_3) == sysrefEvents[instrRelId/MAX_RESOURCES_PER_SEGMENT]) && keepWaiting){
        Cosmos::MicroSecDelay::wait(100); // Wait 100 uS
        //std::cout << "Waiting for Sysref Polling\n";
      }
      else {// received sysref events 
        keepWaiting = false;
        break;
      }
    }
    if (keepWaiting) {
      std::cout<<"**WDSP/D-JESD Sysref error in WDSPJESDSupport::SyncJesd()\n";
      return false;
    }
    
    // Block 2 Decimators will occasionally lock up with a freq change
    // To prevent this, the DSP datapath must be reset everytime a Jesd 
    // sync is performed.
    reg.setResource(Core::SitelessHwResource(*segItr)); // Set Sailboat resource
    reg.write(DIG_CONTROL, DIG_CONTROL_DSP_RST);
  }

  // Removed check for sysref alignment, since it is now done automatically in config

  bool retVal = true;
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    Core::Instrument &instr(segItr.getInstrument());
    int slot = segItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    int instrRelId(segItr.getFirstResourceItem().getInstrRelativeId());
    WDSPConfigSupport::getAdcRsrcStrFromRelId(instrRelId, slot, adcRsrcName, adcRegbusName);
    reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
    unsigned int lanes = (reg.read(JESD_LANES) & 0x1f) + 1;
    unsigned int expectDebugStatus(0);
    if (!isSim) {
      for (unsigned int i = 0; i < lanes; ++i) {
        expectDebugStatus |= (0xe << (i*4));
      }
    }

    bool syncAchieved(true);
    bool sysrefAchieved(true);
    uint32_t linkErrStatus(0);
    uint32_t debugStatus(0);
    Core::SitelessHwResource segRsrcSiteless(*segItr);   
    Core::HWContext::ResourcePusher pushit(hwc, segRsrcSiteless);    
    bool linkSuccess = GetFpgaJesdLinkStatus(hwc, syncAchieved, sysrefAchieved, linkErrStatus, debugStatus);
    if (!linkSuccess || !syncAchieved || !sysrefAchieved || (linkErrStatus != 0) || (expectDebugStatus != debugStatus)) {
      int seg = instrRelId / MAX_RESOURCES_PER_SEGMENT;
      std::cout<<"**WDSP/D-JESD Sync error in WDSPJESDSupport::SyncJesd() for segment " << seg << "\n";
      std::cout << "syncAchieved = " << syncAchieved << std::endl;
      std::cout << "sysrefAchieved = " << sysrefAchieved << std::endl;
      std::cout << "linkErrStatus = 0x" << std::hex <<  linkErrStatus << std::endl;
      std::cout << "debugStatus = 0x" << std::hex <<  debugStatus << std::dec << std::endl;
      retVal = false;
    }
  }
  return retVal;
}

#ifdef UNUSED_CODE
// ----------------------------------------------------------------------------
// Resync Jesd (similar to SyncJesd(), except only the sysref timer is turned
// on (EnableTimer() rather than Reseed()).
// ----------------------------------------------------------------------------
bool WDSPJESDSupport::ResyncJesd(Core::HWContext& hwc) const {
  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(hwc.getResource());
  const WDSPHMCSupport &hmcRef(WDSPHMCSupport::reference());
  int retryCount(isSim ? 1 : 200);
  unsigned int sysrefEvents[2] = {0,0};

  hmcRef.EnableTimer(hwc);

  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    Core::Instrument &instr(segItr.getInstrument());
    int slot = segItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    int instrRelId(segItr.getFirstResourceItem().getInstrRelativeId());
    WDSPConfigSupport::getAdcRsrcStrFromRelId(instrRelId, slot, adcRsrcName, adcRegbusName);
    reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
    sysrefEvents[instrRelId/MAX_RESOURCES_PER_SEGMENT] = reg.read(SYSREF_STATUS_3); // Read and store SYSREF_STATUS_3
    unsigned int newVal = 0x2;
    unsigned int oldVal = reg.read(SYSREF_CTRL_1);
    unsigned int clearedVal = oldVal & ~(0x7); // Clear bits [0:2]
    newVal = (((newVal << 1) & 0x7)) | clearedVal; // Set bits [1:2]
    reg.write(SYSREF_CTRL_1, newVal); // Set N-shot sysref (ADC to wait for N sysref pulses)
    reg.write(DDC_SYNC_CTRL, 0x3); // Enable NCO sync , DDC_SYNC_CTRL TODO:Fix comment

    // Check serdes PLL lock
    bool retry(!isSim);
    for (int count = 0; count < retryCount; ++count) {
      unsigned int val = reg.read(PLL_STAT);
      if ((val & PLL_LOCK) != PLL_LOCK) {
        //std::cout << "Did not obtain PLL lock for the " << count << " time\n";
        Cosmos::MicroSecDelay::wait(100); // Wait 100 uS
      }
      else {
        //std::cout << "Obtained PLL lock\n";
        retry = false;
        break;
      }
    }
    if (retry) {
      std::cout << "WDSP/D Error: Failed to get PLL lock after 200 tries in WDSPJESDSupport::ResyncJesd()\n";
      return false;
    }

    WriteToInternalJesd(hwc, FPGA_JESD_RESET, 0x1); // Soft reset
    // Check FPGA_JESD_RESET is clear
    retry= !isSim;
    unsigned int rdata = 0;
    for (int count = 0; count < retryCount; ++count) {
      ReadFromInternalJesd(hwc, FPGA_JESD_RESET, rdata);
      if ((rdata & 0x1) != 0x0) {
        //std::cout << "In Soft Reset Polling\n";
        Cosmos::MicroSecDelay::wait(100); // Wait 100 uS
      }
      else {
        retry = false;
        break;
      }
    }
    if (retry) {
      std::cout<<"**WDSP/D-JESD Busy error: FPGA_JESD_RESET=0x"<<std::hex<<rdata<<std::dec<<" (";
      std::cout<<" BUSY";
      std::cout<<" )"<<std::endl;
      return false;
    }
  }
  
  hmcRef.SendSysrefPulse(hwc);

  bool keepWaiting(!isSim);  
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    Core::Instrument &instr(segItr.getInstrument());
    int slot = segItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    int instrRelId(segItr.getFirstResourceItem().getInstrRelativeId());
    WDSPConfigSupport::getAdcRsrcStrFromRelId(instrRelId, slot, adcRsrcName, adcRegbusName);
    reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
    for (int count = 0; count < retryCount; ++count) {
      if ((reg.read(SYSREF_STATUS_3) == sysrefEvents[instrRelId/MAX_RESOURCES_PER_SEGMENT]) && keepWaiting){
        Cosmos::MicroSecDelay::wait(100); // Wait 100 uS
        //std::cout << "Waiting for Sysref Polling\n";
      }
      else {// recieved sysref events 
        keepWaiting = false;
        break;
      }
    }
    if (keepWaiting) {
      std::cout<<"**WDSP/D-JESD Sysref error in WDSPJESDSupport::ResyncJesd()\n";
      return false;
    }
  }

  // Removed check for sysref alignment, since it is now done automatically

  bool retVal = true;
  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    Core::Instrument &instr(segItr.getInstrument());
    int slot = segItr.getSlotId();
    std::string adcRsrcName, adcRegbusName;
    int instrRelId(segItr.getFirstResourceItem().getInstrRelativeId());
    WDSPConfigSupport::getAdcRsrcStrFromRelId(instrRelId, slot, adcRsrcName, adcRegbusName);
    reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
    unsigned int lanes = (reg.read(JESD_LANES) & 0x1f) + 1;
    unsigned int expectDebugStatus(0);
    if (!isSim) {
      for (unsigned int i = 0; i < lanes; ++i) {
        expectDebugStatus |= (0xe << (i*4));
      }
    }

    bool syncAchieved(true);
    bool sysrefAchieved(true);
    uint32_t linkErrStatus(0);
    uint32_t debugStatus(0);
    bool linkSuccess = GetFpgaJesdLinkStatus(hwc, syncAchieved, sysrefAchieved, linkErrStatus, debugStatus);
    if (!linkSuccess || !syncAchieved || !sysrefAchieved || (linkErrStatus != 0) || (expectDebugStatus != debugStatus)) {
      int seg = instrRelId / MAX_RESOURCES_PER_SEGMENT;
      std::cout<<"**WDSP/D-JESD Sync error in WDSPJESDSupport::ResyncJesd() for segment " << seg << "\n";
      std::cout << "syncAchieved = " << syncAchieved << std::endl;
      std::cout << "sysrefAchieved = " << sysrefAchieved << std::endl;
      std::cout << "linkErrStatus = 0x" << std::hex <<  linkErrStatus << std::endl;
      std::cout << "debugStatus = 0x" << std::hex <<  debugStatus << std::dec << std::endl;
      retVal = false;
    }
  }
  return retVal;
}

// ----------------------------------------------------------------------------
// Sysref timer needs to already be enabled and needs to remain
// enabled. Only to be used in sysref cal.
// TODO: Fill out empty stub
// ----------------------------------------------------------------------------
bool WDSPJESDSupport::QuickSyncJesd(Core::HWContext& hwc) const {
  //Core::Register &reg(hwc.getRegister());
  //Core::Resource rsrc(hwc.getResource());
  //const WDSPHMCSupport &hmcRef(WDSPHMCSupport::reference());
  //const WDSPADCSupport &adcRef(WDSPADCSupport::reference());  
  return true;
}
#endif // UNUSED_CODE

// ----------------------------------------------------------------------------
// Change FPGA JESD settings for change in decimation
// ----------------------------------------------------------------------------
bool WDSPJESDSupport::UpdateJesdSettings(Core::HWContext& hwc, const Clk_Subsystem_Info& csi) const {
  bool writeSuccessful(true);
  writeSuccessful = ChangePllParams(hwc, csi.sail.PLL_Select, csi.sail.D);
  writeSuccessful &= WriteToInternalJesd(hwc, 0x020, (csi.sail.F - 1)); // Octets per frame
  writeSuccessful &= WriteToInternalJesd(hwc, 0x028, csi.sail.L); // Lane usage mask
  return writeSuccessful;
}

// ----------------------------------------------------------------------------
// Return Jesd Link status
// ----------------------------------------------------------------------------
bool WDSPJESDSupport::GetFpgaJesdLinkStatus(Core::HWContext &hwc, bool& syncAchieved, bool& sysrefCaptured, uint32_t& linkErrorStatus, uint32_t& debugStatus) const {
#if defined(WDSP_ENABLE_REGION_TIMER_USAGE)
  Region_Timer rt("WDSPJESDSupport::GetFpgaJesdLinkStatus", __FILE__, __LINE__, 0);
#endif
  bool noErr(true);
  uint32_t temp;
  noErr &= ReadFromInternalJesd(hwc, SYSREF_SYNC_STATUS, temp);
  // First read and clear of Link Err Status register is ignored. If real
  // errors are present they should reappear on the second (and subsequent)
  // reads
  noErr &= ReadFromInternalJesd(hwc, LINK_ERROR_STATUS, linkErrorStatus); 
  Cosmos::MicroSecDelay::wait(10); // Wait 10us
  noErr &= ReadFromInternalJesd(hwc, LINK_ERROR_STATUS, linkErrorStatus);
  noErr &= ReadFromInternalJesd(hwc, DEBUG_STATUS, debugStatus);

  syncAchieved = temp & 0x1 ? true : false;
  sysrefCaptured = temp & 0x10000 ? true : false;
  if (isSim) {
    syncAchieved = true;
    sysrefCaptured = true;
    debugStatus = 0;
  }

  return noErr;
}

// ----------------------------------------------------------------------------
// Verify the Fpga JESD registers are at the correct intit state
// ----------------------------------------------------------------------------
bool WDSPJESDSupport::GetJesdIncorrectInitialHwRegStates(Core::HWContext &hwc, WDSPSupport::IncorrectClockHwStates &jesdHwState) const {
  bool testPassed(true);

  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    int slot = segItr.getSlotId();
    std::string regbusName = (*segItr).getRegisterBus().getName(false);
    for (std::vector<WDSPSupport::initVals>::iterator it = expectData.begin() ; it != expectData.end(); ++it){
      unsigned int readVal(0);
      ReadFromInternalJesd(hwc, (*it).addr, readVal);
      if (readVal !=  (*it).val){
        jesdHwState.push_back(std::tuple<std::string, unsigned, std::string, unsigned, unsigned, unsigned> ("JESD", slot, regbusName, (*it).addr, readVal, (*it).val));
        //std::cout << std::hex << "JESD Fail Addr: 0x" << (*it).addr << " ReadBack: 0x" << readVal << " Expect: 0x" << (*it).val << std::endl;
        testPassed = false;
      }
    }
  }
  return testPassed;
}
