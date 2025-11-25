/*************************************************************************\
* (c) Copyright 2013-2014, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : GX1SpearTrain.cpp
// Purpose: GX1 Initialization of the STGPAT/SPEAR training
// History: 04/15/2014 R. Poffenberger  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include "cosmlib/time/CpuTickTime.h"
#include "GX1SpearTraining.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/TesterBusIf.h"
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include <math.h>
#include <iomanip>

using namespace LTXC;
using namespace LTXC::PHX_GX1;
using namespace LTXC::PHX_GX1::SEG1;

#include "SpearTrainPattern.h"

namespace {
  static const int PATx55All(0xAAA);
  static const int PATx55(2);
  static const int PATxFF(1);
  static const int PATx00(0);
  static const int LFSR8(3);
  static const int dbgTxCheck(0x1);
  static const int dbgRxCheck(0x2);
  static const int dbgTxBitAlign(0x4);
  static const int dbgRxBitAlign(0x8);
  static const int dbgTxWordAlign(0x10);
  static const int dbgRxWordAlign(0x20);
  static const int dbgDumpAlign(0x40);
  static const int dbgClkAlign(0x80);
  static const int dbgPassFailInfo(0x100);
  static int _debugFlag(0);
  static bool _timeFlag(false);
  static int _loopFlag(1);
  static const int ps625(64); // TG value for 625ps
  static const int ps1250(128); // TG value for 1.25ns
  static const int ns5(512); // TG value for 5ns
  static const int ns10(1024); // TG value for 10ns
  static const int ns20(2048); // TG value for 20ns
  static const unsigned int peTxTrainCsrErr(STG::PE_TX_TRAIN_CSR_MERR | STG::PE_TX_TRAIN_CSR_TERR | STG::PE_TX_TRAIN_CSR_BUSY);
  static const int _dfltTGFmtData[] = {0x00,0x0A,0x14,0x16,0x10,0x12,0x11,0x11};
  //  int _dfltTGFmtData[] = {0x21,0x29,0x14,0x16,0x10,0x12,0x11,0x11};
  Cosmos::ConstArrayOfInt dfltTGFmtData(_dfltTGFmtData,sizeof(_dfltTGFmtData)/sizeof(int),false);
  // The following table represents the starting range for the clock 200 phase alignment where we need to invert the clock phase
  static const unsigned char clk200InvRng[3][8] = {{5, 3, 5, 5, 5, 5, 5, 5}, {5, 5, 5, 5, 5, 5, 5, 5}, {5, 5, 5, 5, 5, 5, 5, 5}};
  static const unsigned int patExecErr = STG::VGEN_CSR_ADR_ERR | STG::VGEN_CSR_FRM_ERR
    | STG::VGEN_CSR_JSR_ERR | STG::VGEN_CSR_RET_ERR | STG::VGEN_CSR_LPH_ERR | STG::VGEN_CSR_LPT_ERR | STG::VGEN_CSR_SEQ_ERR;

  // Step 1 from SPEAR clock 200 align
  bool waitStatus(Core::Register &reg, const std::string &statItem, Core::HwStatus::Condition cmplStat, int timeout) {
    Core::HwStatus::ItemPtr reset(reg.getStatusItem(statItem).get());
    Core::HwStatus::TagPtr resetTag = reg.getTag(50).get();
    resetTag->append(Core::HwStatus::Event(reset, cmplStat), timeout); 
    reg.waitForTag(resetTag);
    return reset->isClear();
  }

  void spearRx(Core::HWContext &hwc) {
    Core::Resource rsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());
    reg.setResource(rsrc);
    reg.write(PE::TGFMT, PE::TGFMT_FIOE_WE | PE::TGFMT_FDAT_WE | (2 << PE::TGFMT_FIOE_OFFSET) | (2 << PE::TGFMT_FDAT_OFFSET)); // Driver force off, low. To prevent pulses on the output while training (0xD800)
    reg.write(PE::TXRX_ALIGN, PE::TXRX_ALIGN_ALGN_WE | (3 << PE::TXRX_ALIGN_ALGN_OFFSET)
              | PE::TXRX_ALIGN_LPBK_WE
              | PE::TXRX_ALIGN_LPBK_EN_WE | PE::TXRX_ALIGN_LPBK_EN);

    if (!waitStatus(reg, "LEVEL_BUSY", Core::HwStatus::IsClear, 10000)) {
      reg.setRegisterBus(rsrc.getRegisterBus());
      reg.write(CPIN::FPGA_DIAG, 0x10);
      COSMOS_THROW(Cosmos::RuntimeError, "GX1SpearTraining::spearRx", "Levels subsystem busy");
    }

    reg.write(STG::PE_TRAIN_EN, (STG::PE_TRAIN_EN_VAL_CH0 | STG::PE_TRAIN_EN_VAL_CL0
                                 | STG::PE_TRAIN_EN_VAL_CH1 | STG::PE_TRAIN_EN_VAL_CL1 ));
    reg.write(STG::PE_TX_FRC, (PATx55 << STG::PE_TX_FRC_DAT_DAT_OFFSET) | (PATx55 << STG::PE_TX_FRC_DAT_ST_OFFSET));
    reg.write(STG::PE_TX_FRC_MODE, STG::PE_TX_FRC_MODE_SEL_WE | STG::PE_TX_FRC_MODE_SEL
              | STG::PE_TX_FRC_MODE_DAT_WE | (0x55 <<  STG::PE_TX_FRC_MODE_DAT_OFFSET)
              | STG::PE_TX_FRC_MODE_EXP_WE | (0x55 <<  STG::PE_TX_FRC_MODE_EXP_OFFSET)); // Global

    reg.write(STG::PE_RX_TRAIN_CSR, STG::PE_RX_TRAIN_CSR_RX); // per 4 resource
    
    int i;
    Cosmos::MicroSecDelay::wait(reg.getTag(0).get());
    for (i = 0;i < 10 && (reg.read(STG::PE_RX_TRAIN_CSR) & STG::PE_RX_TRAIN_CSR_BUSY);i++) { // Todo - Make a status item for this bit if we use it in more than a couple places
      Cosmos::MicroSecDelay::wait(50);
    }
    if (i >= 10)
      COSMOS_THROW(Cosmos::RuntimeError, "GX1SpearTraining::spearRx:PE_RX_TRAIN", "Busy");
  }

  void spearTx(Core::HWContext &hwc, int sig_grp, int align_mode = 0) {
    unsigned int rxdat=0;
    unsigned int frcdat;
    unsigned int expdat;
    unsigned int lvl;
    Core::Resource rsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());
    reg.setResource(rsrc);
    if (align_mode == 0) {
    // first pass so use the path in Spear which loops back bit 0 on to all 4 CH CL bits
      frcdat = 0x55;
      expdat = 0xff;
      lvl = 1;
    }
    else {
      align_mode = 3;
      frcdat = 0x55;
      expdat = 0x55;
      lvl = 0;
    }
    reg.write(PE::TXRX_ALIGN , PE::TXRX_ALIGN_ALGN_WE | (align_mode << PE::TXRX_ALIGN_ALGN_OFFSET)
              | PE::TXRX_ALIGN_LPBK_WE | (sig_grp << PE::TXRX_ALIGN_LPBK_OFFSET)
              | PE::TXRX_ALIGN_LPBK_EN_WE | PE::TXRX_ALIGN_LPBK_EN);
            
    reg.write(STG::PE_TX_PHASE, 0x4);
    reg.write(STG::PE_TX_BIT_SHIFT, STG::PE_TX_BIT_SHIFT_BS_WE |STG::PE_TX_BIT_SHIFT_WS_WE);

      
    if (!waitStatus(reg, "LEVEL_BUSY", Core::HwStatus::IsClear, 10000)) {
      reg.setRegisterBus(rsrc.getRegisterBus());
      reg.write(CPIN::FPGA_DIAG, 0x10);
      COSMOS_THROW(Cosmos::RuntimeError, "GX1SpearTraining::spearTx", "Levels subsystem busy");
    }

    if (sig_grp == 1) {
      reg.write(STG::PE_TRAIN_EN, (STG::PE_TRAIN_EN_VAL_DAT0 | STG::PE_TRAIN_EN_VAL_ST0 |
                                   STG::PE_TRAIN_EN_VAL_DAT1 | STG::PE_TRAIN_EN_VAL_ST1));
      reg.write(STG::PE_TX_FRC, ((PATx55 << STG::PE_TX_FRC_DAT_DAT_OFFSET) |
                                 (PATx55 << STG::PE_TX_FRC_DAT_ST_OFFSET)));
    }
    else if (sig_grp == 2) {
      reg.write(STG::PE_TRAIN_EN, (STG::PE_TRAIN_EN_VAL_IOE0 | STG::PE_TRAIN_EN_VAL_IO0 |
                                   STG::PE_TRAIN_EN_VAL_IOE1 | STG::PE_TRAIN_EN_VAL_IO1));
      reg.write(STG::PE_TX_FRC, ((PATx55 << STG::PE_TX_FRC_DAT_IOE_OFFSET) |
                                 (PATx55 << STG::PE_TX_FRC_DAT_IO_OFFSET)));
    }
    else if (sig_grp == 3) {
      reg.write(STG::PE_TRAIN_EN, (STG::PE_TRAIN_EN_VAL_DR0 | STG::PE_TRAIN_EN_VAL_BOC |
                                   STG::PE_TRAIN_EN_VAL_DR1 | STG::PE_TRAIN_EN_VAL_TSA));
      reg.write(STG::PE_TX_FRC, ((PATx55 << STG::PE_TX_FRC_DAT_TSA_OFFSET) |
                                 (PATx55 << STG::PE_TX_FRC_DAT_DR_OFFSET)));
    }
    reg.write(STG::PE_TX_FRC_MODE,
              STG::PE_TX_FRC_MODE_SEL_WE | STG::PE_TX_FRC_MODE_SEL |
              STG::PE_TX_FRC_MODE_DAT_WE | (frcdat <<  STG::PE_TX_FRC_MODE_DAT_OFFSET) |
              STG::PE_TX_FRC_MODE_EXP_WE | (expdat <<  STG::PE_TX_FRC_MODE_EXP_OFFSET)); // Global

    reg.write(STG::PE_TX_TRAIN_CSR, STG::PE_TX_TRAIN_CSR_TX |
              STG::PE_TX_TRAIN_CSR_LVL_WE | (lvl << STG::PE_TX_TRAIN_CSR_LVL_OFFSET)); // per 4 resource
    int i;
    Cosmos::MicroSecDelay::wait(reg.getTag(0).get());
    for (i = 0;i < 10 && (reg.read(STG::PE_TX_TRAIN_CSR) & STG::PE_TX_TRAIN_CSR_BUSY);i++) { // Todo - Make a status item for this bit if we use it in more than a couple places
      Cosmos::MicroSecDelay::wait(50);
    }
    if (i >= 10)
      COSMOS_THROW(Cosmos::RuntimeError, "GX1SpearTraining::spearRx:PE_TX_TRAIN", "Busy");
  }

  void spearTxPhaseAlign(Core::HWContext &hwc, unsigned int align_mode, const GX1SpearTraining::RsrcList &rsrcList, const std::string from) {
    //    TxBs = range(self.maxSpear)
    // 3 drive the STB signal with 'b0001 with bit 0 loopback in spear and inc the phase until we get 'b1111 readback
    Core::Resource rsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());
    reg.setResource(rsrc);
    unsigned int frcdat(0x1);
    unsigned int expdat(0xf);
    if (align_mode) {
      frcdat = 0xd;
      expdat = frcdat;
    }
    reg.write(PE::TXRX_ALIGN , PE::TXRX_ALIGN_ALGN_WE | (align_mode << PE::TXRX_ALIGN_ALGN_OFFSET) |
              PE::TXRX_ALIGN_LPBK_WE | (1 << PE::TXRX_ALIGN_LPBK_OFFSET) |
              PE::TXRX_ALIGN_LPBK_EN_WE | PE::TXRX_ALIGN_LPBK_EN);
            
    if (!waitStatus(reg, "LEVEL_BUSY", Core::HwStatus::IsClear, 10000)) {
      reg.setRegisterBus(rsrc.getRegisterBus());
      reg.write(CPIN::FPGA_DIAG, 0x10);
      COSMOS_THROW(Cosmos::RuntimeError, "GX1SpearTraining::spearTxPhaseAlign", "Levels subsystem busy");
    }

    reg.write(STG::PE_TX_BIT_SHIFT, STG::PE_TX_BIT_SHIFT_BS_WE | STG::PE_TX_BIT_SHIFT_WS_WE);
    reg.write(STG::PE_TX_FRC, PATx55All); // Force mode to all

    reg.write(STG::PE_TX_FRC_MODE,
              STG::PE_TX_FRC_MODE_SEL_WE | STG::PE_TX_FRC_MODE_SEL |
              STG::PE_TX_FRC_MODE_DAT_WE | (frcdat <<  STG::PE_TX_FRC_MODE_DAT_OFFSET) |
              STG::PE_TX_FRC_MODE_EXP_WE | (expdat <<  STG::PE_TX_FRC_MODE_EXP_OFFSET)); // # Global

    // should be able read back expdat on input port, static. Adjust phase until correct
    for (int i(0);i < rsrcList.size();i++) {
      int chan = i*4;
      reg.setResource(*rsrcList[i]);
      if (_debugFlag & dbgTxBitAlign)
        std::cout << "Spear Group : " << *rsrcList[i] << std::endl;
      unsigned int phase;
      unsigned int rxdat;
      for (phase = 0;phase < 4;phase++) {
        unsigned int rdat;
        reg.write(STG::PE_TX_BIT_SHIFT, STG::PE_TX_BIT_SHIFT_BS_WE | (phase << STG::PE_TX_BIT_SHIFT_BS_OFFSET));
        reg.read(STG::PE_RX_RB);
        rdat = reg.read(STG::PE_RX_RB); // read twice to ensure loopback settled
        if (_debugFlag & dbgTxBitAlign)
          std::cout << "TX phase align PE_RX_RB : spear group " << *rsrcList[i] << std::hex << " is " << rdat << std::dec << std::endl;
        if (chan % 8)
          rxdat = (rdat & STG::PE_RX_RB_CL1) >> STG::PE_RX_RB_CL1_OFFSET;
        else
          rxdat = (rdat & STG::PE_RX_RB_CL0) >> STG::PE_RX_RB_CL0_OFFSET;
        if  (rxdat == expdat)
          break; // Found the correct phase, move on to next SPEAR resource
      }
      if (_debugFlag & dbgTxBitAlign)
        std::cout << "PE_TX_BIT_SHIFT : spear group " << *rsrcList[i] << " is " << phase;
      if (phase == 4) {
        if (_debugFlag & dbgTxBitAlign)
          std::cout << " ERROR";
      }
      if (_debugFlag & dbgTxBitAlign)
        std::cout << std::endl;
      if ((chan % 8) && (align_mode)) {
        for (int loop_back_mode = 3; loop_back_mode >= 1; --loop_back_mode) {
          reg.write(PE::TXRX_ALIGN , PE::TXRX_ALIGN_ALGN_WE | (align_mode << PE::TXRX_ALIGN_ALGN_OFFSET) |
                    PE::TXRX_ALIGN_LPBK_WE | (loop_back_mode << PE::TXRX_ALIGN_LPBK_OFFSET) |
                    PE::TXRX_ALIGN_LPBK_EN_WE | PE::TXRX_ALIGN_LPBK_EN);
          unsigned int rdat = reg.read(STG::PE_RX_RB);
          rdat = reg.read(STG::PE_RX_RB); // read twice to ensure loopback settled
          if (rdat != 0x0d0d0d0d) {
            if (_debugFlag & dbgTxBitAlign)
              std::cout << " ERROR: PE_TX_BIT_SHIFT : spear group " << *rsrcList[i] << ", called from " << from << ", rdat = 0x" << std::hex << rdat << std::dec << " for loop_back_mode = " << loop_back_mode << ", align_mode = " << align_mode << std::endl;
            COSMOS_THROW(Cosmos::RuntimeError, "GX1SpearTraining::spearTxPhaseAlign", "Lane out of sync error detected");
          }
        }
      }
    }
  }

  void spearRxPhaseAlign(Core::HWContext &hwc, const GX1SpearTraining::RsrcList &rsrcList) {
    Core::Resource rsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());
    reg.setResource(rsrc);
    unsigned int frcdat(0x1);
    unsigned int expdat(0x1);
    reg.write(PE::TXRX_ALIGN , PE::TXRX_ALIGN_ALGN_WE | (3 << PE::TXRX_ALIGN_ALGN_OFFSET) |
              PE::TXRX_ALIGN_LPBK_WE | (1 << PE::TXRX_ALIGN_LPBK_OFFSET) |
              PE::TXRX_ALIGN_LPBK_EN_WE | PE::TXRX_ALIGN_LPBK_EN);
            
    if (!waitStatus(reg, "LEVEL_BUSY", Core::HwStatus::IsClear, 10000)) {
      reg.setRegisterBus(rsrc.getRegisterBus());
      reg.write(CPIN::FPGA_DIAG, 0x10);
      COSMOS_THROW(Cosmos::RuntimeError, "GX1SpearTraining::spearRxPhaseAlign", "Levels subsystem busy");
    }

    reg.write(STG::PE_TX_FRC_MODE,
              STG::PE_TX_FRC_MODE_SEL_WE | STG::PE_TX_FRC_MODE_SEL |
              STG::PE_TX_FRC_MODE_DAT_WE | (frcdat <<  STG::PE_TX_FRC_MODE_DAT_OFFSET) |
              STG::PE_TX_FRC_MODE_EXP_WE | (expdat <<  STG::PE_TX_FRC_MODE_EXP_OFFSET)); // # Global

    reg.write(STG::PE_TX_FRC, (PATx55 << STG::PE_TX_FRC_DAT_DAT_OFFSET) | (PATx55 << STG::PE_TX_FRC_DAT_IOE_OFFSET) | 
              (PATx55 << STG::PE_TX_FRC_DAT_DR_OFFSET) | (PATx55 << STG::PE_TX_FRC_DAT_IO_OFFSET) | 
              (PATx55 << STG::PE_TX_FRC_DAT_ST_OFFSET) | (PATx55 << STG::PE_TX_FRC_DAT_TSA_OFFSET));

    for (int i(0);i < rsrcList.size();i++) {
      int chan = i*4;
      reg.setResource(*rsrcList[i]);
      if (_debugFlag & dbgRxBitAlign)
        std::cout << "Spear Group : " << *rsrcList[i] << std::endl;
      unsigned int phase;
      unsigned int rxdat;

      for (phase = 0;phase < 4;phase++) {
        unsigned int rdat;
        reg.write(STG::PE_RX_BIT_SHIFT, STG::PE_RX_BIT_SHIFT_BS_WE | (phase << STG::PE_RX_BIT_SHIFT_BS_OFFSET));
        reg.read(STG::PE_RX_RB);
        rdat = reg.read(STG::PE_RX_RB); // read twice to ensure loopback settled
        if (_debugFlag & dbgRxBitAlign)
          std::cout << "RX phase align PE_RX_RB : spear group " << *rsrcList[i] << std::hex << " is " << rdat << std::dec << std::endl;
        if (chan % 8)
          rxdat = (rdat & STG::PE_RX_RB_CL1) >> STG::PE_RX_RB_CL1_OFFSET;
        else
          rxdat = (rdat & STG::PE_RX_RB_CL0) >> STG::PE_RX_RB_CL0_OFFSET;
        if  (rxdat == expdat)
          break; // Found the correct phase, move on to next SPEAR resource
      }
      if (_debugFlag & dbgRxBitAlign)
        std::cout << "PE_RX_BIT_SHIFT : spear group " << *rsrcList[i] << " is " << phase;
      if (phase >= 4) {
        if (_debugFlag & dbgRxBitAlign)
          std::cout << " ERROR";
      }
      if (_debugFlag & dbgRxBitAlign)
        std::cout << std::endl;
    }
  }

  void checkRx(Core::HWContext &hwc, const GX1SpearTraining::RsrcList &rsrcList, Cosmos::BitMask &errRsrcs) {
    const Core::Resource rsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());
    reg.setResource(rsrc);
    unsigned int rdat(reg.read(STG::PE_RX_TRAIN_CSR) & 0x0F);
    if ((_debugFlag & dbgRxCheck) || rdat) { // Only if any SPEAR shows an error
      for (int i(0);i < rsrcList.size();i+=2) {
        reg.setResource(*rsrcList[i]);
        rdat = reg.read(STG::PE_RX_TRAIN_CSR) & 0x0F;
        if ((_debugFlag & dbgRxCheck) || rdat) {
          std::cout << "Spear Group : " << *rsrcList[i] << std::endl;
          std::cout << "PE_RX_TRAIN_CSR : " << std::hex << reg.read(STG::PE_RX_TRAIN_CSR) << std::endl;
          std::cout << "PE_RX_SWP_VAL_L : " << reg.read(STG::PE_RX_SWP_VAL_L) << std::endl;
          std::cout << "PE_RX_SWP_VAL_U : " << reg.read(STG::PE_RX_SWP_VAL_U) << std::endl;
          std::cout << "PE_RX_SWP_LTCH_L : " << reg.read(STG::PE_RX_SWP_LTCH_L) << std::endl;
          std::cout << "PE_RX_SWP_LTCH_U : " << reg.read(STG::PE_RX_SWP_LTCH_U) << std::endl;
          std::cout << "PE_RX_PHASE_MEAS : " << reg.read(STG::PE_RX_PHASE_MEAS) << std::endl;
          std::cout << "PE_RX_PHASE : " << reg.read(STG::PE_RX_PHASE) << std::dec << std::endl;
        }
        if (rdat) {
          errRsrcs += i;
          COSMOS_THROW(Cosmos::RuntimeError, "GX1SpearTraining::checkRx:PE_RX_TRAIN", "Error detected");
        }
      }
    }
  }

  void checkTx(Core::HWContext &hwc, unsigned int grp, unsigned int phase_adj, const GX1SpearTraining::RsrcList &rsrcList, Cosmos::BitMask &errRsrcs) {
    const Core::Resource rsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());
    reg.setResource(rsrc);
    unsigned int rdat(reg.read(STG::PE_TX_TRAIN_CSR));
    if ((_debugFlag & dbgTxCheck) || rdat) { // Only if any SPEAR shows an error
      for (int i(0);i < rsrcList.size();i++) {
        reg.setResource(*rsrcList[i]);
        rdat = reg.read(STG::PE_TX_TRAIN_CSR) & peTxTrainCsrErr; // Only look at the status bit, changed for STGPAT 1.1.21
        if (phase_adj) {
          if (rdat & STG::PE_TX_TRAIN_CSR_MERR)
            // bump the phase
            reg.write(STG::PE_TX_BIT_SHIFT, STG::PE_TX_BIT_SHIFT_BS_WE | (0x1 << STG::PE_TX_BIT_SHIFT_BS_OFFSET));
          continue;
        }
        if ((_debugFlag & dbgTxCheck) || rdat) {
          std::cout << "Spear Group : " << *rsrcList[i] << std::endl;
          std::cout << "PE_TX_TRAIN_CSR : " << std::hex << reg.read(STG::PE_TX_TRAIN_CSR) << std::endl;
          std::cout << "PE_TX_SWP_VAL_L : " << reg.read(STG::PE_TX_SWP_VAL_L) << std::endl;
          std::cout << "PE_TX_SWP_VAL_U : " << reg.read(STG::PE_TX_SWP_VAL_U) << std::endl;
          std::cout << "PE_TX_SWP_LTCH_L : " << reg.read(STG::PE_TX_SWP_LTCH_L) << std::endl;
          std::cout << "PE_TX_SWP_LTCH_U : " << reg.read(STG::PE_TX_SWP_LTCH_U) << std::endl;
          std::cout << "PE_TX_PHASE_MEAS : " << reg.read(STG::PE_TX_PHASE_MEAS) << std::endl;
          std::cout << "PE_TX_PHASE : " << reg.read(STG::PE_TX_PHASE) << std::dec << std::endl;
        }
        if (rdat) {
          errRsrcs += i;
          COSMOS_THROW(Cosmos::RuntimeError, "GX1SpearTraining::checkTx:PE_TX_TRAIN", "Error detected");
        }
      }
    }
  }

  // The following is based on Howard Maassen's 2.5ns (SPEAR 200Mhz clock align) document
  void doStrobeLoop(Core::HWContext &hwc, unsigned int edgeTime[], const GX1SpearTraining::RsrcList &rsrcList, unsigned int _debugFlag) {
    Core::Resource rsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());
    Core::Resource validRsrc;
    for (int i(0);i < rsrcList.size();i+=2) {
      validRsrc += *rsrcList[i+1];
      if (_debugFlag & dbgClkAlign) {
        if (!i)
          std::cout << "Chan         ";
        std::cout << std::setw(4) << (i*4+4);
      }
    }
    if (_debugFlag & dbgClkAlign)
      std::cout << std::endl;
    for (int strobeLoop(0);strobeLoop < 16;strobeLoop++) {
      reg.setResource(rsrc.getFirstResourceItem());
      reg.write(STG::HIST_CSR, 0x24F);
      reg.setResource(validRsrc); // Channel 4 resource on each SPEAR
      reg.write(STG::TG_TIMESET_P,STG::TG_TIMESET_P_ADR_WE | 0); // TS 0
      reg.write(STG::TG_STB, strobeLoop * ps625); // Strobe at multiple of 625ps.
      reg.write(STG::TG_TIMESET_P,STG::TG_TIMESET_P_ADR_WE | 32); // TS 32
      reg.write(STG::TG_STB, (strobeLoop * ps625) + ps1250); // Strobe at +1.25ns offset
      reg.setResource(rsrc.getFirstResourceItem());
      reg.write(STG::VGEN_CSR, patExecErr | STG::VGEN_CSR_CACHE_ERR); // Clear any state machine error flags
      reg.write(STG::VGEN_CSR, STG::VGEN_CSR_MODE_WE | STG::VGEN_CSR_INIT_SEQ | STG::VGEN_CSR_EN_KAP_WE | STG::VGEN_CSR_CLR_PAT); // Init and prime the pattern, no KAP
      // TODO: Can we somehow combine these actions and waits?
      if (waitStatus(reg, "PAT_RUN_EN", Core::HwStatus::IsSet, 10000)) {
        reg.write(STG::VGEN_CSR, STG::VGEN_CSR_CPU_HALT);
        COSMOS_THROW(Cosmos::RuntimeError, "GX1SpearTraining::doStrobeLoop", "Pattern did not PRIME");
      }
      reg.setResource(rsrc);
      reg.write(PE::GLBL_CTRL, PE::GLBL_CTRL_PIPERST);
      reg.read(PE::GLBL_CTRL);
      if (!waitStatus(reg, "LEVEL_BUSY", Core::HwStatus::IsClear, 10000000)) {
        reg.write(STG::VGEN_CSR, STG::VGEN_CSR_CPU_HALT);
        COSMOS_THROW(Cosmos::RuntimeError, "GX1SpearTraining::doStrobeLoop", "Levels subsystem busy");
      }
      reg.write(STG::VGEN_CSR, 1<<12); // Start the main pattern without using events
      if (!waitStatus(reg, "PAT_RUN_EN", Core::HwStatus::IsClear, 10000)) {
        reg.write(STG::VGEN_CSR, STG::VGEN_CSR_CPU_HALT);
        COSMOS_THROW(Cosmos::RuntimeError, "GX1SpearTraining::doStrobeLoop", "Pattern execution timed out");
      }
      unsigned int patStat = reg.read(STG::VGEN_CSR);
      reg.write(STG::VGEN_CSR, STG::VGEN_CSR_CPU_HALT);
      if (patStat & patExecErr) {
        if (_debugFlag & dbgClkAlign)
          std::cout << "VGEN_CSR got error " << std::hex << patStat << std::dec << std::endl;
        reg.write(STG::VGEN_CSR, patExecErr);
      }
      reg.write(STG::VGEN_CSR, STG::VGEN_CSR_CACHE_ERR); // Running from cacahe may set this bit. Clear it just in case
      int spearCount(0);
      for (int i(0);i < rsrcList.size();i+=2) {
        reg.setResource(*rsrcList[i+1]); // Use channel 4 on each SPEAR
        unsigned int fDat = reg.read(STG::PFC_FAIL_CNTA);
        if (_debugFlag & dbgClkAlign) {
          if (!i)
            std::cout << "stb@ " <<  std::setw(5) << strobeLoop * ps625 * 9.765625 << "ps  ";
          std::cout << std::setw(4) << fDat;
        }
        if (fDat >= 25 && fDat <= 75) {
          if (edgeTime[i/2] == 20) // Edge found, see if it was not recorded yet
            edgeTime[i/2] = strobeLoop & 7; // Record it, but we only care about it relative to 5ns placement
        }
      }
      if (_debugFlag & dbgClkAlign)
        std::cout << std::endl;
    }
  }

  void cleanUp(Core::HWContext &hwc) {
    Core::Resource rsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());
    reg.setResource(rsrc);
    reg.write(PE::TXRX_ALIGN,PE::TXRX_ALIGN_ALGN_WE |
              PE::TXRX_ALIGN_LPBK_WE |PE::TXRX_ALIGN_LPBK_EN_WE);

    reg.write(STG::PE_TX_FRC_MODE,
              STG::PE_TX_FRC_MODE_SEL_WE | 
              STG::PE_TX_FRC_MODE_DAT_WE | 
              STG::PE_TX_FRC_MODE_EXP_WE);

    reg.write(STG::PE_TX_FRC, 0);
    reg.write(PE::TGFMT, PE::TGFMT_SDAT_WE | PE::TGFMT_SIOE_WE); // Driver preset force off, low
    reg.write(PE::TGFMT, PE::TGFMT_FIOE_WE | PE::TGFMT_FDAT_WE); // Remove preset
            
    if (!waitStatus(reg, "LEVEL_BUSY", Core::HwStatus::IsClear, 10000))
      COSMOS_THROW(Cosmos::RuntimeError, "GX1SpearTraining::cleanUp", "Levels subsystem busy");
  }

  void adjWSLoopBack(Core::Register &reg, const GX1SpearTraining::RsrcList &rsrcList, unsigned int txrtRet[], unsigned int _debugFlag, unsigned int cal = 58) {
    //    unsigned int meas[16];
    if (_debugFlag & dbgTxWordAlign)
      std::cout << "TX_WS : ";
    for (int i(0);i < rsrcList.size();i++) {
      reg.setResource(*rsrcList[i]);
      unsigned int meas = cal - txrtRet[i];
      unsigned int ws = (int)ceil(meas/4.0);
      reg.write(STG::PE_TX_BIT_SHIFT, (ws << STG::PE_TX_BIT_SHIFT_WS_OFFSET) | STG::PE_TX_BIT_SHIFT_WS_WE);
      if (_debugFlag & dbgTxWordAlign)
        std::cout << ws << " ";
    }
    if (_debugFlag & dbgTxWordAlign)
      std::cout << std::endl;
  }

  void txDumpLoopBack(Core::Register &reg, const GX1SpearTraining::RsrcList &rsrcList, unsigned int txrtRet[], unsigned int _debugFlag, int check = 0, int post = 0) {
    unsigned int txrtphs[16];
    unsigned int txrt[16];
    for (int i(0);i < rsrcList.size();i++) {
      reg.setResource(*rsrcList[i]);
      txrt[i] = reg.read(STG::PE_LPBK_RSLT);
      txrtphs[i] = reg.read(STG::PE_LPBK_PHASE);
    }
    // display results
    if (_debugFlag & dbgTxWordAlign) {
      if (post)
        std::cout << "TX_SIG_LPBK_RSLT_CAL ";
      else
        std::cout << "TX_SIG_LPBK_RSLT     ";
      for (int i(0);i < rsrcList.size();i++)
        std::cout << txrt[i] << " ";
      std::cout << std::endl;
      if (post) {
        std::cout << "TX_SIG_LPBK_PHASE    ";
        for (int i(0);i < rsrcList.size();i++)
          std::cout << txrtphs[i] << " ";
      }
    }
    if  (check == 0)
      memcpy(txrtRet, txrt, sizeof(txrt));
    else { // ## test that the results were maintained on subsequent loops
      if (_debugFlag & dbgTxWordAlign) {
        for (int i(0);i < rsrcList.size();i++) {
          if (txrtRet[i] != txrt[i])
            std::cout << "txDumpLoopBack value changed on Rsrc " << (*rsrcList[i]) << " expected " << txrtRet[i] << " got " << txrt[i] << std::endl;
        }
      }
    }
  }

  void txMeasLoopBack(Core::HWContext &hwc, int initWS = -1) {
    Core::Resource rsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());
    reg.setResource(rsrc);
    if (initWS >= 0)
      reg.write(STG::PE_TX_BIT_SHIFT,  (initWS << STG::PE_TX_BIT_SHIFT_WS_OFFSET) | STG::PE_TX_BIT_SHIFT_WS_WE);
    reg.write(STG::PE_TX_FRC_MODE,
              STG::PE_TX_FRC_MODE_DAT_WE | (0 <<  STG::PE_TX_FRC_MODE_DAT_OFFSET) |
              STG::PE_TX_FRC_MODE_EXP_WE | (0 <<  STG::PE_TX_FRC_MODE_EXP_OFFSET) |
              STG::PE_TX_FRC_MODE_SEL_WE | STG::PE_TX_FRC_MODE_SEL );      
    reg.write(STG::PE_TX_FRC, 0xaaaaaaaa);
      
    reg.write(PE::TXRX_ALIGN,
              PE::TXRX_ALIGN_ALGN_WE | 2 << PE::TXRX_ALIGN_ALGN_OFFSET | // 0=D0input,1=D1input,2=clkref50,3=lpbk
              PE::TXRX_ALIGN_LPBK_WE    | 1 << PE::TXRX_ALIGN_LPBK_OFFSET | // 0=normal,1=group0,2=grp1,3=grp2
              PE::TXRX_ALIGN_LPBK_EN_WE | PE::TXRX_ALIGN_LPBK_EN); // 0=normal,1=select alignment data

    if (!waitStatus(reg, "LEVEL_BUSY", Core::HwStatus::IsClear, 10000)) {
      reg.setRegisterBus(rsrc.getRegisterBus());
      reg.write(CPIN::FPGA_DIAG, 0x10);
      COSMOS_THROW(Cosmos::RuntimeError, "GX1SpearTraining::cycleSlipTrain", "Levels subsystem busy");
    }
      
    reg.write(STG::PE_C2_TRAIN_CSR, STG::PE_C2_TRAIN_CSR_GO);
    reg.read(STG::PE_C2_TRAIN_CSR); // delay waiting for busy to rise
    int dlyCnt;
    Cosmos::MicroSecDelay::wait(reg.getTag(0).get());
    for (dlyCnt = 0;dlyCnt < 10 && (reg.read(STG::PE_C2_TRAIN_CSR) & STG::PE_C2_TRAIN_CSR_BUSY);dlyCnt++) { // Todo - Make a status item for this bit if we use it in more than a couple places
      Cosmos::MicroSecDelay::wait(50);
    }
    if (dlyCnt >= 10)
      COSMOS_THROW(Cosmos::RuntimeError, "GX1SpearTraining::doRxWordAlign:PE_C2_TRAIN_CSR", "Busy");
  }

  void txLoopBackCheck(Core::Register &reg, const GX1SpearTraining::RsrcList &rsrcList) {
    for (int i(0);i < rsrcList.size();i++) {
      reg.setResource(*rsrcList[i]);
      std::cout << "Rsrc " << (*rsrcList[i]) << std::hex << std::endl;
      std::cout << "  PE_TX_SWP_VAL_L = 0x" << reg.read(STG::PE_TX_SWP_VAL_L) << std::endl;
      std::cout << "  PE_TX_SWP_VAL_U = 0x" << reg.read(STG::PE_TX_SWP_VAL_U) << std::endl;
      std::cout << "  PE_TX_SWP_LTCH_L = 0x" << reg.read(STG::PE_TX_SWP_LTCH_L) << std::endl;
      std::cout << "  PE_TX_SWP_LTCH_U = 0x" << reg.read(STG::PE_TX_SWP_LTCH_U) << std::endl;
      std::cout << "  PE_TX_PHASE_MEAS = 0x" << reg.read(STG::PE_TX_PHASE_MEAS) << std::endl;
      std::cout << "  PE_TX_LPBK_PHASE = 0x" << reg.read(STG::PE_TX_PHASE) << std::dec << std::endl;
    }
  }

  void txLoopBackPhase(Core::Register &reg) {
    int rxdat(0);
    int align_mode(3);
    int frcdat(0x55);
    int expdat(0x55);
    int lvl(0);

    reg.write(STG::PE_TRAIN_EN, STG::PE_TRAIN_EN_VAL_LP0 | STG::PE_TRAIN_EN_VAL_LP1);
    reg.write(STG::PE_TX_FRC, PATx55 << STG::PE_TX_FRC_DAT_DAT_OFFSET);

    reg.write(STG::PE_TX_FRC_MODE,
              STG::PE_TX_FRC_MODE_SEL_WE | STG::PE_TX_FRC_MODE_SEL |
              STG::PE_TX_FRC_MODE_DAT_WE | (frcdat << STG::PE_TX_FRC_MODE_DAT_OFFSET) |
              STG::PE_TX_FRC_MODE_EXP_WE | (expdat << STG::PE_TX_FRC_MODE_EXP_OFFSET));

    reg.write(STG::PE_TX_TRAIN_CSR, STG::PE_TX_TRAIN_CSR_TX |
              STG::PE_TX_TRAIN_CSR_LVL_WE | (lvl << STG::PE_TX_TRAIN_CSR_LVL_OFFSET)); // per 4 resource
    int dlyCnt;
    Cosmos::MicroSecDelay::wait(reg.getTag(90).get());
    for (dlyCnt = 0;dlyCnt < 10 && (reg.read(STG::PE_TX_TRAIN_CSR) & STG::PE_TX_TRAIN_CSR_BUSY);dlyCnt++) { // Todo - Make a status item for this bit if we use it in more than a couple places
      Cosmos::MicroSecDelay::wait(50);
    }
    if (dlyCnt >= 10)
      COSMOS_THROW(Cosmos::RuntimeError, "GX1SpearTraining::spearRx:PE_TX_TRAIN", "Busy");
  }
}

void GX1SpearTraining::doRxWordAlign(Core::HWContext &hwc, const GX1SpearTraining::RsrcList &rsrcList) {
  Core::Resource rsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());
  int oldWS[16];

  for (int i(0);i < rsrcList.size();i+=4) {
    if (_debugFlag & dbgRxWordAlign) {
      reg.setResource(*rsrcList[i/4]);
      oldWS[i/4] = reg.read(STG::TG_RTDFF) >> STG::TG_RTDFF_WDLY_OFFSET;
    }
  }

  reg.setRegisterBus(rsrc.getInstrument().getRegisterBusByIndex(1)); // Set access to segment 1
  reg.write(STG::DDSCSR, STG::DDSCSR_EN_WE); // select clkref50

  reg.setResource(rsrc);
  reg.write(STG::PE_RX_BIT_SHIFT, STG::PE_RX_BIT_SHIFT_WS_WE); // Zero out word shift
  reg.write(STG::PE_TX_FRC_MODE,
            STG::PE_TX_FRC_MODE_DAT_WE |
            STG::PE_TX_FRC_MODE_EXP_WE |
            STG::PE_TX_FRC_MODE_SEL_WE | STG::PE_TX_FRC_MODE_SEL); // Global

  reg.write(STG::PE_TX_FRC, 0xaaaaaaaa);
      
  reg.write(PE::TXRX_ALIGN,
            PE::TXRX_ALIGN_ALGN_WE | 3 << PE::TXRX_ALIGN_ALGN_OFFSET | // 0=D0input,1=D1input,2=clkref50,3=lpbk
            PE::TXRX_ALIGN_LPBK_WE | 1 << PE::TXRX_ALIGN_LPBK_OFFSET | // 0=normal,1=group0,2=grp1,3=grp2
            PE::TXRX_ALIGN_LPBK_EN_WE | PE::TXRX_ALIGN_LPBK_EN); // 0=normal,1=select alignment data
  if (!waitStatus(reg, "LEVEL_BUSY", Core::HwStatus::IsClear, 10000)) {
    reg.setRegisterBus(rsrc.getRegisterBus());
    reg.write(CPIN::FPGA_DIAG, 0x10);
    COSMOS_THROW(Cosmos::RuntimeError, "GX1SpearTraining::doRxWordAlign", "Levels subsystem busy");
  }

  reg.write(STG::PAT_RST, STG::PAT_RST_TGPEPF_RST); // this operation takes 50ns to complete, no wait time required
  reg.write(STG::PE_C2_TRAIN_CSR, STG::PE_C2_TRAIN_CSR_GO | STG::PE_C2_TRAIN_CSR_PHS_TARGET_WE);
  int dlyCnt;
  Cosmos::MicroSecDelay::wait(reg.getTag(0).get());
  for (dlyCnt = 0;dlyCnt < 10 && (reg.read(STG::PE_C2_TRAIN_CSR) & STG::PE_C2_TRAIN_CSR_BUSY);dlyCnt++) { // Todo - Make a status item for this bit if we use it in more than a couple places
    Cosmos::MicroSecDelay::wait(50);
  }
  if (dlyCnt >= 10)
    COSMOS_THROW(Cosmos::RuntimeError, "GX1SpearTraining::doRxWordAlign:PE_C2_TRAIN_CSR", "Busy");
  
  int rxrt[16];
  int maxRxRt(0);
  const int target(27);
  for (int i(0);i < rsrcList.size();i+=4) {
    reg.setResource(*rsrcList[i]);
    rxrt[i/4] = (reg.read(STG::PE_C2_TRAIN_CSR) & STG::PE_C2_TRAIN_CSR_RXRT) >> STG::PE_C2_TRAIN_CSR_RXRT_OFFSET;
    if (rxrt[i/4] > maxRxRt)
      maxRxRt = rxrt[i/4];
  }
  for (int i(0);i < rsrcList.size();i++) {
    int rtdiff(rxrt[i/4] ? (rxrt[i/4]+12) : 39);
    reg.setResource(*rsrcList[i]);
    reg.write(STG::TG_RTDFF, rtdiff << STG::TG_RTDFF_WDLY_OFFSET);
    if (_debugFlag & dbgRxWordAlign) {
      std::cout << "Rsrc " << *rsrcList[i] << ": Start RTDFF = " << std::hex << " 0x" << oldWS[i/4] << " End = 0x" << rtdiff << std::dec << std::endl;
    }
  }
}

void GX1SpearTraining::doTxWordAlign(Core::HWContext &hwc, const GX1SpearTraining::RsrcList &rsrcList) {
  Core::Resource rsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());
  reg.setResource(rsrc);
  txLoopBackPhase(reg);
  if (_debugFlag & dbgTxWordAlign)
    txLoopBackCheck(reg, rsrcList);
  unsigned int txrt[16];
  txMeasLoopBack(hwc, 0);
  txDumpLoopBack(reg, rsrcList, txrt, _debugFlag, 0, 0);
  adjWSLoopBack(reg, rsrcList, txrt, _debugFlag);
  reg.setResource(rsrc);
  txMeasLoopBack(hwc, -1);
  txDumpLoopBack(reg, rsrcList, txrt, _debugFlag, 0, 1);
}

void GX1SpearTraining::dumpAlign(Core::HWContext &hwc, const RsrcList &rsrcList) {
  Core::Resource rsrc(hwc.getResource());
  if (!rsrcList.empty()) {
    if (errRsrcs.any()) {
      COSMOS_THROW(Cosmos::RuntimeError, "SPEAR alignment failed, failing resources: ", errRsrcs.str());
    }
    else if (_debugFlag & dbgPassFailInfo)
      std::cout << "// GX1 SPEAR DDR training passed for " << rsrc << std::endl;
  }
  else if (_debugFlag & dbgPassFailInfo)
    std::cout << "// GX1 SPEAR DDR training skipped for " << rsrc << " (No SPEAR's installed)." << std::endl;
  
  if (!(_debugFlag & dbgDumpAlign))
    return;
  Core::Register &reg(hwc.getRegister());
  for (int i(0);i < rsrcList.size();i++) {
    reg.setResource(*rsrcList[i]);
    std::cout << " CHN: " << std::setw(2) << i*4 << " PE_TX/RX_BIT_SHIFT 0x"
              << std::hex << std::setw(1) << reg.read(STG::PE_TX_BIT_SHIFT) << " 0x" << reg.read(STG::PE_RX_BIT_SHIFT)
              << " PE_TX/RX_PHASE 0x" << std::hex << std::setw(2) << reg.read(STG::PE_TX_PHASE)
              << " 0x" << reg.read(STG::PE_RX_PHASE) << std::dec << std::endl;
  }
}

void GX1SpearTraining::restoreTiming(Core::HWContext &hwc, const RsrcList &rsrcList, const RsrcList &perRsrcList) {
  Core::Resource rsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());
  for (int i(0);i < rsrcList.size();i+=2) {

      reg.setResource(*rsrcList[i+1]);
      reg.write(STG::TG_PERIOD_P, 0); // Restore period
      reg.write(STG::TG_PERIOD, saveMarkers[i*4]);
      reg.write(STG::TG_PERIOD_P, 32);
      reg.write(STG::TG_PERIOD, saveMarkers[(i*4)+1]);
      reg.write(STG::TG_TIMESET_P,STG::TG_TIMESET_P_ADR_WE | 0); // Restore markers
      reg.write(STG::TG_DRV, saveMarkers[(i*4)+2]);
      reg.write(STG::TG_TIMESET_P,STG::TG_TIMESET_P_ADR_WE | 32);
      reg.write(STG::TG_DRV, saveMarkers[(i*4)+3]);
      reg.write(STG::TG_TIMESET_P,STG::TG_TIMESET_P_ADR_WE | 0);
      reg.write(STG::TG_STB, saveMarkers[(i*4)+4]);
      reg.write(STG::TG_TIMESET_P,STG::TG_TIMESET_P_ADR_WE | 32);
      reg.write(STG::TG_STB, saveMarkers[(i*4)+5]);
      reg.write(STG::TG_TIMESET_P,STG::TG_TIMESET_P_ADR_WE | 0);
      reg.write(STG::TG_IOE, saveMarkers[(i*4)+6]);
      reg.write(STG::TG_TIMESET_P,STG::TG_TIMESET_P_ADR_WE | 32);
      reg.write(STG::TG_IOE, saveMarkers[(i*4)+7]);
      reg.write(PE::TGCAL_STB1A, saveSTB1A[i/2]);
      reg.write(PE::TGCAL_STB0A, saveSTB0A[i/2]);
      reg.write(STG::TG_STROBE_T0, saveTGSTB[i/2]);
      reg.write(PE::PWRCTL, savePwrCtl[i/2] | PE::PWRCTL_VERN_BYP_WE);
      
      // loop to recover from dma interrupt
      long long TryLimit = 3;
      for (int tryCount(TryLimit); tryCount > 0; ) {
          try {
              reg.setResource(*rsrcList[i+1]);
              reg.write(STG::TG_FMT_P, 0);
              reg.dmaWrite(STG::TG_FMT, saveFmt[i/2]); // Restore TG formats
              tryCount = 0; // Good dma, terminate try loop.
          }
          catch (LTXC::Cosmos::DmaInterrupt& err) {
              if (--tryCount <= 0) {
                  err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                  throw err;
              }
          }
          Cosmos::BaseException::clearException();
      }
      

    reg.write(PE::VERN_SPAN_P, 4); // Select STB1A
    reg.write(PE::VERN_FIX_SPAN_P, 4); // Select STB1A
    for (int st(0);st < 4;st++) {
      reg.write(PE::VERN_SPAN, saveVernSpan[i/2][st] | PE::VERN_SPAN_VAL_WE); // Restore VERN_SPAN
      reg.write(PE::VERN_FIX_SPAN, saveVernFixSpan[i/2][st]); // Restore VERN_FIX_SPAN
    }
  }
  for (int i(0);i < perRsrcList.size();i+=1) {
    reg.setResource(*perRsrcList[i]);
    reg.write(STG::TG_MODE_STB, saveTG_MODE_STB[i] | STG::TG_MODE_STB_FRCPTR_WE | STG::TG_MODE_STB_STB_SEL_WE | STG::TG_MODE_STB_STB_WE);
    // Restoring of PSR_MODE_STB must be after restoring of TG_MODE_STB as it overwrite its content
    reg.write(STG::PSR_MODE_STB, savePSR_MODE_STB[i] | STG::PSR_MODE_STB_WFCAP_WE | STG::PSR_MODE_STB_SYNC_WE | STG::PSR_MODE_STB_TSU_WE | STG::PSR_MODE_STB_MASK_WE);
    reg.write(PE::TGMODE_DRV, saveTGMODE_DRV[i] | PE::TGMODE_DRV_DRIVER_MODE_WE | PE::TGMODE_DRV_LJCDIV_WE);
    reg.write(PE::TGFMT, saveTGFMT[i] | PE::TGFMT_FIOE_WE | PE::TGFMT_FDAT_WE | PE::TGFMT_SDAT_WE | PE::TGFMT_SIOE_WE);
  }
  reg.setResource(rsrc.getFirstResourceItem());
  reg.write(STG::VMC_PRIME_DBG, STG::VMC_PRIME_DBG_NO_START_WE); // Restore prime function
}

void GX1SpearTraining::saveTiming(Core::HWContext &hwc, const RsrcList &rsrcList, const RsrcList &perRsrcList) {
  Core::Resource rsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());
  Core::Resource validRsrc;
  for (int i(0);i < rsrcList.size();i+=2) {
    validRsrc += *rsrcList[i+1];

    reg.setResource(*rsrcList[i+1]);
    reg.write(STG::TG_PERIOD_P, 0); // Save period
    saveMarkers[i*4] = reg.read(STG::TG_PERIOD);
    reg.write(STG::TG_PERIOD_P, 32);
    saveMarkers[(i*4)+1] = reg.read(STG::TG_PERIOD);
    reg.write(STG::TG_TIMESET_P,STG::TG_TIMESET_P_ADR_WE | 0);
    saveMarkers[(i*4)+2] = reg.read(STG::TG_DRV);
    reg.write(STG::TG_TIMESET_P,STG::TG_TIMESET_P_ADR_WE | 32);
    saveMarkers[(i*4)+3] = reg.read(STG::TG_DRV);
    reg.write(STG::TG_TIMESET_P,STG::TG_TIMESET_P_ADR_WE | 0);
    saveMarkers[(i*4)+4] = reg.read(STG::TG_STB);
    reg.write(STG::TG_TIMESET_P,STG::TG_TIMESET_P_ADR_WE | 32);
    saveMarkers[(i*4)+5] = reg.read(STG::TG_STB);
    reg.write(STG::TG_TIMESET_P,STG::TG_TIMESET_P_ADR_WE | 0);
    saveMarkers[(i*4)+6] = reg.read(STG::TG_IOE);
    reg.write(STG::TG_TIMESET_P,STG::TG_TIMESET_P_ADR_WE | 32);
    saveMarkers[(i*4)+7] = reg.read(STG::TG_IOE);
    saveSTB1A[i/2] = reg.read(PE::TGCAL_STB1A);
    saveSTB0A[i/2] = reg.read(PE::TGCAL_STB0A);
    saveTGSTB[i/2] = reg.read(STG::TG_STROBE_T0);
    savePwrCtl[i/2] = reg.read(PE::PWRCTL); // Runtime disables verniers on unused channels, we need them on
    reg.write(PE::TGCAL_STB1A, 0);
    reg.write(PE::TGCAL_STB0A, 0);
    reg.write(STG::TG_STROBE_T0, 0);
    reg.write(PE::PWRCTL, PE::PWRCTL_VERN_BYP_WE);
    saveFmt[i/2].resize(8);
            
    // loop to recover from dma interrupt
    long long TryLimit = 3;
    for (int tryCount(TryLimit); tryCount > 0; ) {
        try {
            reg.setResource(*rsrcList[i+1]);
            reg.write(STG::TG_FMT_P, 0);
            reg.dmaRead(STG::TG_FMT, saveFmt[i/2]); // Save TG formats
            tryCount = 0; // Good dma, terminate try loop.
        }
        catch (LTXC::Cosmos::DmaInterrupt& err) {
            if (--tryCount <= 0) {
                err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                throw err;
            }
        }
        Cosmos::BaseException::clearException();
    }
      
    saveVernSpan[i/2].resize(4);

    // loop to recover from dma interrupt
    for (int tryCount(TryLimit); tryCount > 0; ) {
        try {
            reg.setResource(*rsrcList[i+1]);
            reg.write(PE::VERN_SPAN_P, 4); // Select STB1A
            reg.dmaRead(PE::VERN_SPAN, saveVernSpan[i/2]); // Save vernier span
            tryCount = 0; // Good dma, terminate try loop.
        }
        catch (LTXC::Cosmos::DmaInterrupt& err) {
            if (--tryCount <= 0) {
                err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                throw err;
            }
        }
        Cosmos::BaseException::clearException();
    }
      
    saveVernFixSpan[i/2].resize(4);

    // loop to recover from dma interrupt
    for (int tryCount(TryLimit); tryCount > 0; ) {
        try {
            reg.setResource(*rsrcList[i+1]);
            reg.write(PE::VERN_FIX_SPAN_P, 4); // Select STB1A
            reg.dmaRead(PE::VERN_FIX_SPAN, saveVernFixSpan[i/2]);
            tryCount = 0; // Good dma, terminate try loop.
        }
        catch (LTXC::Cosmos::DmaInterrupt& err) {
            if (--tryCount <= 0) {
                err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                throw err;
            }
        }
        Cosmos::BaseException::clearException();
    }
  }
  for (int i(0);i < perRsrcList.size();i+=1) {
    reg.setResource(*perRsrcList[i]);
    saveTG_MODE_STB[i] = reg.read(STG::TG_MODE_STB);
    savePSR_MODE_STB[i] = reg.read(STG::PSR_MODE_STB);
    // Save the PSR_MODE_STB value before clearing it to Normal mode
    reg.write(STG::PSR_MODE_STB, STG::PSR_MODE_STB_WFCAP_WE | STG::PSR_MODE_STB_SYNC_WE | STG::PSR_MODE_STB_TSU_WE | STG::PSR_MODE_STB_MASK_WE);
    saveTGMODE_DRV[i] = reg.read(PE::TGMODE_DRV);
    saveTGFMT[i] = reg.read(PE::TGFMT);
  }
  // Step 1 from SPEAR clock 200 align
  reg.setResource(validRsrc);
  reg.write(PE::VERN_SPAN_P, 4); // Select STB1A
  reg.write(PE::VERN_SPAN, PE::VERN_SPAN_VAL_WE | 0x14A); // Load characterized default SPAN
  reg.write(PE::VERN_SPAN, PE::VERN_SPAN_VAL_WE | 0x14A); // Load characterized default SPAN
  reg.write(PE::VERN_SPAN, PE::VERN_SPAN_VAL_WE | 0x14A); // Load characterized default SPAN
  reg.write(PE::VERN_SPAN, PE::VERN_SPAN_VAL_WE | 0x14A); // Load characterized default SPAN

  reg.write(PE::VERN_FIX_SPAN_P, 4); // Select STB1A
  reg.write(PE::VERN_FIX_SPAN, 0x3FF); // Load characterized default FIX SPAN
  reg.write(PE::VERN_FIX_SPAN, 0x3FF); // Load characterized default FIX SPAN
  reg.write(PE::VERN_FIX_SPAN, 0x3FF); // Load characterized default FIX SPAN
  reg.write(PE::VERN_FIX_SPAN, 0x3FF); // Load characterized default FIX SPAN
}

void GX1SpearTraining::spearClock200Align(Core::HWContext &hwc, const RsrcList &rsrcList) {
  Core::Resource rsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());
  Core::Resource validRsrc;
  int segID = rsrc.getFirstResourceItem().getInstrRelativeId() / 64;
  for (int i(0);i < rsrcList.size();i+=2) {
    validRsrc += *rsrcList[i+1];
  }
  // Steps 3/4
  reg.setRegisterBus(rsrc.getInstrument().getRegisterBusByIndex(1)); // Set access to segment 1
  reg.write(STG::DDSCSR, STG::DDSCSR_EN_WE ); // select clkref50
  reg.setResource(rsrc);
  reg.write(PE::TGFMT, PE::TGFMT_FIOE_WE | (2 << PE::TGFMT_FIOE_OFFSET)); // Disable driver to prevent signals from reaching DUT
  // Step 5
  reg.write(PE::TGMODE_DRV, PE::TGMODE_DRV_DRIVER_MODE_WE | (1 << PE::TGMODE_DRV_DRIVER_MODE_OFFSET) | PE::TGMODE_DRV_LJCDIV_WE); // Use LJC for driver
  reg.write(PE::GLBL_CTRL, PE::GLBL_CTRL_LJC_FRC_WE | (4 << PE::GLBL_CTRL_LJC_FRC_OFFSET)); // Enable LJC on chan 4
  // Step 6/7
  reg.write(STG::TG_MODE_STB, STG::TG_MODE_STB_FRCPTR_WE | (2 << STG::TG_MODE_STB_FRCPTR_OFFSET)
            | STG::TG_MODE_STB_STB_SEL_WE | (1 << STG::TG_MODE_STB_HIGH_SEL_OFFSET)
            | STG::TG_MODE_STB_STB_WE); // Force use of only A strobe vernier and Strobe mode = Normal
  // Step 8


  // loop to recover from dma interrupt
  long long TryLimit = 3;
  for (int tryCount(TryLimit); tryCount > 0; ) {
      try {
          reg.setResource(rsrc.getFirstResourceItem()); // Only exists on first resource.
          reg.write(STG::VLC_CSR, STG::VLC_CSR_FLUSH); // Flush to prevent read timeout
          reg.write(STG::PVPC_MEM_P, 0);
          reg.dmaWrite(STG::PVPC_MEM, vecData); // Load the pattern directly into the cache so we don't have to save/restore pattern memory
          tryCount = 0; // Good dma, terminate try loop.
      }
      catch (LTXC::Cosmos::DmaInterrupt& err) {
          if (--tryCount <= 0) {
              err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
              throw err;
          }
      }
      Cosmos::BaseException::clearException();
  }

  reg.write(STG::PV_SOC_P, 0);
  reg.write(STG::PV_SOC, pat_begin0);
  reg.write(STG::PV_SOC, 0x01000001);
  reg.write(STG::PV_SOC, pat_end0);
  reg.write(STG::PV_SOC, 0x0E000000);
  reg.write(STG::PVSOT_LEN, 1 | STG::PVSOT_LEN_LGTH_WE | STG::PVSOT_LEN_EN_WE); // Set number of segment table entries and disable prime.
  reg.write(STG::PV_SOC_P, 0);
  reg.write(STG::VMC_PRIME_DBG, STG::VMC_PRIME_DBG_NO_START_WE | STG::VMC_PRIME_DBG_NO_START);
  // Step 9
  reg.setResource(validRsrc); // Channel 4 resource on each existing SPEAR
  reg.write(STG::TG_TIMESET_P,STG::TG_TIMESET_P_ADR_WE | 0); // Preset the unused markers for TS0 and TS32 to disabled.
  reg.write(STG::TG_DRV, STG::TG_DRV_MSK);
  reg.write(STG::TG_TIMESET_P,STG::TG_TIMESET_P_ADR_WE | 0);
  reg.write(STG::TG_IOE, STG::TG_IOE_MSK);
  reg.write(STG::TG_TIMESET_P,STG::TG_TIMESET_P_ADR_WE | 32);
  reg.write(STG::TG_DRV, STG::TG_DRV_MSK);
  reg.write(STG::TG_TIMESET_P,STG::TG_TIMESET_P_ADR_WE | 32);
  reg.write(STG::TG_IOE, STG::TG_IOE_MSK);
  reg.write(STG::TG_PERIOD_P, 0); // Set period to 20ns
  reg.write(STG::TG_PERIOD, ns20);
  reg.write(STG::TG_PERIOD_P, 32);
  reg.write(STG::TG_PERIOD, ns20);
  if (!waitStatus(reg, "LEVEL_BUSY", Core::HwStatus::IsClear, 10000))
    COSMOS_THROW(Cosmos::RuntimeError, "GX1SpearTraining::spearClock200Align", "Levels subsystem busy");


  // loop to recover from dma interrupt
  for (int tryCount(TryLimit); tryCount > 0; ) {
      try {
          reg.setResource(validRsrc); // Channel 4 resource on each existing SPEAR
          reg.write(STG::TG_FMT_P, 0);
          reg.dmaWrite(STG::TG_FMT, dfltTGFmtData); // Default TG formats
          tryCount = 0; // Good dma, terminate try loop.
      }
      catch (LTXC::Cosmos::DmaInterrupt& err) {
          if (--tryCount <= 0) {
              err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
              throw err;
          }
      }
      Cosmos::BaseException::clearException();
  }
      

  for (int i(0);i < _loopFlag;i++) {
  unsigned int edgeTimeN[8] = {20, 20, 20, 20, 20, 20, 20, 20}; // Init each to out of bounds
  if (_debugFlag & dbgClkAlign)
    std::cout << "Clk200_align, resource = " << rsrc << ", master clock = " << Core::TesterBusIf().getMasterClockFreq() << ", loop #" << i << std::endl;
  if (_debugFlag & dbgClkAlign)
    std::cout << "Performing strobes, NO invert" << std::endl;
  doStrobeLoop(hwc, edgeTimeN, rsrcList, _debugFlag);
  bool doInv;
  for (int i(0);i < rsrcList.size();i+=2) {
    doInv = false;
    if (edgeTimeN[i/2] == 20) {
      std::cout << "GX1SpearTraining::spearClock200Align - Could not find an edge for resource " << *rsrcList[i] << std::endl;
      errRsrcs += i;
      continue;
    }
    int startEdge = clk200InvRng[segID][i/2];
    int foundEdge = edgeTimeN[i/2];
    if (startEdge > 4) {
      if (foundEdge < startEdge && foundEdge > ((startEdge+3))%8)
        doInv = true;
    }
    else if (foundEdge < startEdge || foundEdge > (startEdge+3))
      doInv = true;
    if (doInv) {
      reg.setResource(*rsrcList[i]); // Select SPEAR, invert the clock phase
      reg.write(PE::GLBL_CTRL, PE::GLBL_CTRL_CLK200_INVERT_WE | PE::GLBL_CTRL_CLK200_INVERT); // Flip the 200Mhz clock phase
      reg.write(PE::GLBL_CTRL, PE::GLBL_CTRL_CLK200_INVERT_WE);
      if (_debugFlag & dbgClkAlign)
        std::cout << "Setting invert on SPEAR " << i/2 << std::endl;
    }
  }
  // Step 16
  spearTxPhaseAlign(hwc,0,rsrcList,"clk200"); // Phase (bit) alignment
  spearRxPhaseAlign(hwc,rsrcList);
  spearTxPhaseAlign(hwc,3,rsrcList,"clk200");
  cleanUp(hwc);
  }
  // Step 17
  reg.setResource(rsrc); // All resources
  reg.write(PE::TGMODE_DRV, PE::TGMODE_DRV_DRIVER_MODE_WE); // Reset registers we changed
  reg.write(STG::TG_MODE_STB, STG::TG_MODE_STB_FRCPTR_WE | STG::TG_MODE_STB_STB_SEL_WE | STG::TG_MODE_STB_STB_WE);
  reg.write(PE::GLBL_CTRL, PE::GLBL_CTRL_LJC_FRC_WE); // Disable LJC on all channels
  reg.write(PE::TGFMT, PE::TGFMT_FIOE_WE); // Re-enable driver
  // TODO: Do we need to restore pattern and marker memory?
}

void GX1SpearTraining::checkAlign(Core::HWContext &hwc, const RsrcList &rsrcList) {
  Core::Resource rsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());
  reg.setResource(rsrc);
  reg.write(PE::TXRX_ALIGN , PE::TXRX_ALIGN_ALGN_WE | (3 << PE::TXRX_ALIGN_ALGN_OFFSET) |
            PE::TXRX_ALIGN_LPBK_WE | (1 << PE::TXRX_ALIGN_LPBK_OFFSET) |
            PE::TXRX_ALIGN_LPBK_EN_WE | PE::TXRX_ALIGN_LPBK_EN);
  
  reg.write(STG::PE_TX_FRC, (PATx55 << STG::PE_TX_FRC_DAT_DAT_OFFSET) | (PATx55 << STG::PE_TX_FRC_DAT_IOE_OFFSET) | 
            (PATx55 << STG::PE_TX_FRC_DAT_DR_OFFSET) | (PATx55 << STG::PE_TX_FRC_DAT_IO_OFFSET) | 
            (PATx55 << STG::PE_TX_FRC_DAT_ST_OFFSET) | (PATx55 << STG::PE_TX_FRC_DAT_TSA_OFFSET));
  
  reg.write(STG::PE_TX_FRC_MODE,
            STG::PE_TX_FRC_MODE_SEL_WE | STG::PE_TX_FRC_MODE_SEL |
            STG::PE_TX_FRC_MODE_DAT_WE | (0 <<  STG::PE_TX_FRC_MODE_DAT_OFFSET) |
            STG::PE_TX_FRC_MODE_EXP_WE | (0 <<  STG::PE_TX_FRC_MODE_EXP_OFFSET)); // # Global
  
  if (!waitStatus(reg, "LEVEL_BUSY", Core::HwStatus::IsClear, 10000))
    COSMOS_THROW(Cosmos::RuntimeError, "GX1SpearTraining::checkAlign", "Levels subsystem busy");
  
  for (int idx(0);idx < rsrcList.size();idx+=2) {
    reg.setResource(*rsrcList[idx]);
    unsigned int bpat(1);
    for (int i(0);i < 4;i++,bpat <<= 1) {
      reg.write(STG::PE_TX_FRC_MODE,
                STG::PE_TX_FRC_MODE_DAT_WE | (bpat <<  STG::PE_TX_FRC_MODE_DAT_OFFSET) |
                STG::PE_TX_FRC_MODE_EXP_WE | (bpat <<  STG::PE_TX_FRC_MODE_EXP_OFFSET));
      
      reg.read(STG::PE_RX_RB);
      unsigned int expDat = bpat | (bpat<<8) | (bpat<<16) | (bpat<<24);
      int rdat= reg.read(STG::PE_RX_RB);
      if (rdat != expDat) {
	std::cout << "Error, check SPEAR alignment loopback test failed for resource " << (*rsrcList[idx]) << " expected 0x" << std::hex << std::setw(8) << std::setfill('0') << expDat << " got 0x" << std::setw(8) << std::setfill('0') << rdat << std::dec << std::setfill(' ') << std::endl;
        errRsrcs += i;
      }
    }
  }
}

GX1SpearTraining::GX1SpearTraining(const Core::ResourceId &rsrc) : _rsrc(rsrc), saveMarkers(64)
{
  std::string debugEnv;
  Cosmos::EnvAccess::getStr(debugEnv, "GX1_SPEAR_TRAIN_DEBUG");
  if (!debugEnv.empty())
    _debugFlag = strtoul(debugEnv.c_str(), NULL, 0);
  Cosmos::EnvAccess::getStr(debugEnv, "GX1_SPEAR_TRAIN_TIME");
  if (!debugEnv.empty())
    _timeFlag = true;
  Cosmos::EnvAccess::getStr(debugEnv, "GX1_SPEAR_CLK200_LOOP");
  if (!debugEnv.empty())
    _loopFlag = strtoul(debugEnv.c_str(), NULL, 0);
}



void writeScopeSync (Core::Register &reg, Core::Resource myRsrc, int value)
{
    // this code is used for debug purposes
#if debug    
    reg.setRegisterBus(myRsrc.getInstrument().getRegisterBusByIndex(1)); // Set access to segment 1
    reg.write(CPIN::FPGA_REV, value);
#endif    
}


void GX1SpearTraining::Train(Core::HWContext &hwc)
{

    //    std::cout << "Enter GX1SpearTraining::Train, rsrc =  " << _rsrc << std::endl;
    
  if (Core::TesterBusIf().isSimMode())
    return; // Can't train in SIM
  if(_rsrc.empty()) {
      return;
  }
  Cosmos::CpuTickTime startTime;
  //  Cosmos::BitMask spearValid;
  Core::Resource myRsrc(_rsrc);
  Core::Register &reg(hwc.getRegister());

  Core::HWContext::ResourcePusher pushit(hwc, myRsrc);
  RsrcList rsrcList;
  RsrcList perRsrcList;
  unsigned int peRev(0);
  for (Core::RsrcItemIter rIter(myRsrc);!rIter.atEnd();++rIter) {
    if ((rIter.getInstrRelativeId() % 4) == 0) {
      reg.setResource(*rIter);
      peRev = reg.read(PE::DEV_REV);
      if (peRev != 0)
        rsrcList.push_back(&(rIter.getRsrcId()));
    }
    if (peRev != 0)
      perRsrcList.push_back(&(rIter.getRsrcId()));
  }
#if 0
  for (Core::RsrcItemIter rIter(myRsrc);!rIter.atEnd();rIter += 4) {
    reg.setResource(*rIter);
    if (reg.read(PE::DEV_REV) != 0)
      rsrcList.push_back(&(rIter.getRsrcId()));
  }
#endif
  if (!rsrcList.empty())
    saveTiming(hwc, rsrcList, perRsrcList);
  reg.setRegisterBus(myRsrc.getRegisterBus());
  int saveFccCsr = reg.read(STG::FCC_CSR);
  reg.write(STG::FCC_CSR, STG::FCC_CSR_IF_WE | STG::FCC_CSR_ST_WE); // Disable stop on count and ignore fail on count
  int savePatCsr = reg.read(STG::PAT_START_CSR);
  reg.write(STG::PAT_START_CSR, STG::PAT_START_CSR_MOON_WE); // clear PAT_START_CSR for the training to pass.

  for (int i(0);i < 8;i++) {

      //      std::cout << "GX1SpearTraining::Train TRAINING,  loop index = " << i << std::endl;
      
    reg.setResource(myRsrc);
    reg.write(STG::PAT_RST,STG::PAT_RST_TGPEIF_RST);
    Cosmos::MicroSecDelay::wait(reg.getTag(10).get());
    reg.write(STG::PAT_RST,STG::PAT_RST_TGPEIF_RST << 1); // TODO: Change to PAT_RST_TGPEPH_RST when func spec updated
    try {
      reg.setResource(myRsrc);
      errRsrcs.clear();
      if (!rsrcList.empty())
        reg.write(STG::TG_RTDFF, 39);
      reg.write(PE::GLBL_CTRL, PE::GLBL_CTRL_CLK200_INVERT_WE); // Reset 200Mhz clock invert
      writeScopeSync(reg, myRsrc, 0x1);
      if (!rsrcList.empty())
        spearRx(hwc); // Initial receiver eye alignment
      writeScopeSync(reg, myRsrc, 0x2);
      checkRx(hwc,rsrcList, errRsrcs);
      writeScopeSync(reg, myRsrc, 0x3);
      if (!rsrcList.empty())
        spearTx(hwc,1,3); // Initial transmitter eye alignment
      
      writeScopeSync(reg, myRsrc, 0x4);
      checkTx(hwc,1,0,rsrcList, errRsrcs);
      writeScopeSync(reg, myRsrc, 0x5);
      spearTxPhaseAlign(hwc,0,rsrcList,"initial"); // Phase (bit) alignment
      writeScopeSync(reg, myRsrc, 0x6);
      spearRxPhaseAlign(hwc,rsrcList);
      writeScopeSync(reg, myRsrc, 0x7);
      spearTxPhaseAlign(hwc,3,rsrcList,"initial");
      writeScopeSync(reg, myRsrc, 0x8);
      checkAlign(hwc,rsrcList);
      writeScopeSync(reg, myRsrc, 0x9);
      cleanUp(hwc);
      writeScopeSync(reg, myRsrc, 0xA);

      
      if (!rsrcList.empty())
        spearClock200Align(hwc, rsrcList);
      writeScopeSync(reg, myRsrc, 0xB);
      doTxWordAlign(hwc,rsrcList); // TX Word alignment
      writeScopeSync(reg, myRsrc, 0xC);
      doRxWordAlign(hwc,perRsrcList); // RX Word alignment
      writeScopeSync(reg, myRsrc, 0x8);
      checkAlign(hwc,rsrcList);
      writeScopeSync(reg, myRsrc, 0xD);
      
      if (errRsrcs.any())
        COSMOS_THROW(Cosmos::RuntimeError, "SPEAR alignment failed.", "");
    }
    catch(Cosmos::RuntimeError &err) {
      if (i == 7) {
        // dumpAlign(hwc,spearValid);
        // std::cout << "Re-tried " << i << " times, aborting." << std::endl;
        // if (!errRsrcs.any())
        //   myRsrc.constructMask(errRsrcs, false);
        // break;
        std::string excepEnv;
        Cosmos::EnvAccess::getStr(excepEnv, "GX1_SPEAR_TRAIN_NOEXCEP");
        if (!excepEnv.empty())
          break;
        std::stringstream extra;
        extra << myRsrc << ", Master clock = " << Core::TesterBusIf().getMasterClockFreq();
        err.appendDetail(extra.str(), true);
        throw;
      }
      if (_debugFlag & dbgPassFailInfo) {
        std::cout << err.what() << ", Master clock = " << Core::TesterBusIf().getMasterClockFreq() << std::endl;
        std::cout << "Alignment failed, re-trying, attempt " << i+2 << std::endl;
      }
      continue;
    }
    break;
  }


  
  reg.setRegisterBus(myRsrc.getRegisterBus());
  reg.write(STG::FCC_CSR, saveFccCsr | STG::FCC_CSR_IF_WE | STG::FCC_CSR_ST_WE); // Restore stop on count and ignore fail on count
  reg.write(STG::PAT_START_CSR, savePatCsr | STG::PAT_START_CSR_MOON_WE);
  reg.setRegisterBus(myRsrc.getInstrument().getRegisterBusByIndex(1)); // Set access to segment 1
  reg.write(STG::DDSCSR, STG::DDSCSR_EN_WE | STG::DDSCSR_EN); // select DDS clock for LJC

  reg.setResource(myRsrc);
  cleanUp(hwc);
  if (!rsrcList.empty())
    restoreTiming(hwc,rsrcList, perRsrcList);
  dumpAlign(hwc,rsrcList);
  Cosmos::CpuTickTime stopTime;
  if (_timeFlag)
    std::cout << "Training time = " << stopTime.time(startTime) << std::endl;

  //  std::cout << "Exit GX1SpearTraining::Train" << std::endl;

}

