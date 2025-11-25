
/*************************************************************************\
* (c) Copyright 2017-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*                                                                         *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: AT1xDcvHwAccess.cpp
//
// Purpose: Utility functions for use by AT1x diags.
//
// History:
//   11/30/2017 Anthony T.     Created
//
//////////////////////////////////////////////////////////////////////////



// Linux system header files
#include <math.h>
#include <ostream>
#include <sstream>
#include <map>
#include <set>
#include <string.h>   // memcmp
#include <iostream>
#include <iomanip>

// Unison & LTXC header files
#include "AT1xDcvHwAccess.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/RsrcItemIter.h"         // for RsrcItemIter
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "testerbus/resource/SegmentRsrcIter.h"      // for SegmentRsrcIter
#include "AT1xCalData.h"
#include <core/testerbus/resource/SitelessHwResource.h>

using std::vector;
using namespace LTXC;
using namespace LTXC::AT1x;
using namespace LTXC::Core;
using namespace LTXC::Cosmos;
using namespace LTXC::PHX_AT1x;
//using namespace LTXC::PHX_AT1x::SEG1::CHEZ;
using LTXC::Cosmos::MicroSecDelay;

// using mask and offset extracts bit field value from 32 bit argument, extends sign for  and multiplies by lsb;
// in compile time the operations  '* ((0x100000000LL >> offset) / ((mask >> offset) + 1))'
// and '/  ((0x100000000LL >> offset) / ((mask >> offset) + 1)) >> offset)'  are substituted by left and right shift by constant.
#define  decodeADC(reg_value, mask, offset, adc_lsb) \
  (((signed int) ((unsigned int)reg_value * ((0x100000000LL >> offset) / ((mask >> offset) + 1))) / \
   ((0x100000000LL >> offset) / ((mask >> offset) + 1)) >> offset) * adc_lsb)

// Copy constructor
PinInfoStatusData::PinInfoStatusData(const PinInfoStatusData &from)
{
  slot = from.slot;
  chNum = from.chNum;
  meas1D = from.meas1D;
  expect1D = from.expect1D;
  isPass = from.isPass;
}

PinInfoStatusData& PinInfoStatusData::operator=(const PinInfoStatusData &rhs)
{
  if (this != &rhs) {
    slot = rhs.slot;
    chNum = rhs.chNum;
    meas1D = rhs.meas1D;
    expect1D = rhs.expect1D;
    isPass = rhs.isPass;
  }
  return *this;
}

AT1xDcvHwAccess *AT1xDcvHwAccess::getInstance()
{
  static AT1xDcvHwAccess *instance = 0;

  if (instance == 0) {
    instance = new AT1xDcvHwAccess();
  }
  return instance;
}

AT1xDcvHwAccess::~AT1xDcvHwAccess()
{
  // Do not delete the singleton instance in the destructor (nor from anywhere
  // else).  As a singleton, it is not a significant memory leak.  More
  // importantly, I suspect that deleting it is not thread-safe.
}

bool AT1xDcvHwAccess::connectDutRly(Core::HWContext & hwc, int dutConn, AT1xSwitchState state)
{
  using namespace LTXC::PHX_AT1x::SEG1::CHEZ;
  Core::Register &reg(hwc.getRegister());
  reg.setResource(hwc.getResource());

  int swDutConn(0);
  
  if (state == CONNECT) {
    swDutConn =
      (dutConn & DUT_CONN_DUT_SAFE     ? SW_DUT_CONNECT_DUT_SAFE_WE       | SW_DUT_CONNECT_DUT_SAFE       : 0) |
      (dutConn & DUT_CONN_MATRIX_DC    ? SW_DUT_CONNECT_MATRIX_DC_WE      | SW_DUT_CONNECT_MATRIX_DC      : 0) |
      (dutConn & DUT_CONN_MATRIX_DIG   ? SW_DUT_CONNECT_MATRIX_DIGITAL_WE | SW_DUT_CONNECT_MATRIX_DIGITAL : 0) |
      (dutConn & DUT_CONN_DIG_CAN      ? SW_DUT_CONNECT_DIGITAL_CAN_WE    | SW_DUT_CONNECT_DIGITAL_CAN    : 0) |
      (dutConn & DUT_CONN_DIG_LIN      ? SW_DUT_CONNECT_DIGITAL_LIN_WE    | SW_DUT_CONNECT_DIGITAL_LIN    : 0) |
      (dutConn & DUT_CONN_TMU_WFMS     ? SW_DUT_CONNECT_TMU_WFMS_WE       | SW_DUT_CONNECT_TMU_WFMS       : 0) |
      (dutConn & DUT_CONN_VI_DISCHARGE ? SW_DUT_CONNECT_VI_DISCHARGE_WE   | SW_DUT_CONNECT_VI_DISCHARGE   : 0) |
      (dutConn & DUT_CONN_VI_TRANSIENT ? SW_DUT_CONNECT_VI_TRANSIENT_WE   | SW_DUT_CONNECT_VI_TRANSIENT   : 0) |
      (dutConn & DUT_CONN_VI_BDMS      ? SW_DUT_CONNECT_VI_BDMS_WE        | SW_DUT_CONNECT_VI_BDMS        : 0);
  } else {
    swDutConn =
      (dutConn & DUT_CONN_DUT_SAFE     ? SW_DUT_CONNECT_DUT_SAFE_WE       : 0) |
      (dutConn & DUT_CONN_MATRIX_DC    ? SW_DUT_CONNECT_MATRIX_DC_WE      : 0) |
      (dutConn & DUT_CONN_MATRIX_DIG   ? SW_DUT_CONNECT_MATRIX_DIGITAL_WE : 0) |
      (dutConn & DUT_CONN_DIG_CAN      ? SW_DUT_CONNECT_DIGITAL_CAN_WE    : 0) |
      (dutConn & DUT_CONN_DIG_LIN      ? SW_DUT_CONNECT_DIGITAL_LIN_WE    : 0) |
      (dutConn & DUT_CONN_TMU_WFMS     ? SW_DUT_CONNECT_TMU_WFMS_WE       : 0) |
      (dutConn & DUT_CONN_VI_DISCHARGE ? SW_DUT_CONNECT_VI_DISCHARGE_WE   : 0) |
      (dutConn & DUT_CONN_VI_TRANSIENT ? SW_DUT_CONNECT_VI_TRANSIENT_WE   : 0) |
      (dutConn & DUT_CONN_VI_BDMS      ? SW_DUT_CONNECT_VI_BDMS_WE        : 0);
  }

  if (swDutConn) {
    // do a polling before connect in case the runtime is in the middle of the sequence
    hwc.usDelay().wait();

    reg.write(SEG1::CHEZ::SW_DUT_CONNECT, swDutConn);
  }
  return true;
}

void AT1xDcvHwAccess::displayDutRly(Core::HWContext & hwc, std::string const & msg)
{
  using namespace LTXC::PHX_AT1x;
  const Core::Resource groupRsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());

  // do a polling before connect in case the runtime is in the middle of the sequence
  hwc.usDelay().wait();

  std::cout << std::endl << "displayDutRly: " << msg << std::endl;
  //loop per segment and then per pin and write to HW
  int segIdx(0);
  for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr, ++segIdx){     
    Core::HWContext::ResourcePusher rsrcPush(hwc, *segItr);
    std::cout << "begin: segIdx=" << segIdx << std::endl;
    for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
      // Push resource into the hardware context for access.Node
      Core::HWContext::ResourcePusher slotPush(hwc, *rItr);
      reg.setResource(hwc.getResource()); 
      int const swDutConn(reg.read(SEG1::CHEZ::SW_DUT_CONNECT));
      int const bdCsc(reg.read(SEG1::CHEZ::BD_CSR));
      int const mode((reg.read(SEG1::CHEZ::LDR_DRIVE_CSR) & SEG1::CHEZ::LDR_DRIVE_CSR_DRIVE_MODE)
        >> SEG1::CHEZ::LDR_DRIVE_CSR_DRIVE_MODE_OFFSET);
      double const vil(convertSignInt2Double(
        reg.read(SEG1::CHEZ::LDR_DAC_DRIVE_LVL_LO),
        SEG1::CHEZ::LDR_DAC_DRIVE_LVL_LO_VAL_LSB,
        SEG1::CHEZ::LDR_DAC_DRIVE_LVL_LO_VAL,
        0x1000));
      double const vih(convertSignInt2Double(
        reg.read(SEG1::CHEZ::LDR_DAC_DRIVE_LVL_HI),
        SEG1::CHEZ::LDR_DAC_DRIVE_LVL_HI_VAL_LSB,
        SEG1::CHEZ::LDR_DAC_DRIVE_LVL_HI_VAL,
        0x1000));
      std::cout << "chan="   << ((*rItr).getInstrRelativeId()+1)
        << ", swDutConn=0x"  << std::hex << swDutConn << std::dec
        << ", DUT_SAFE="     << (swDutConn & SEG1::CHEZ::SW_DUT_CONNECT_DUT_SAFE ?       "1" : "0")
        << ", MATRIX_DC="    << (swDutConn & SEG1::CHEZ::SW_DUT_CONNECT_MATRIX_DC ?      "1" : "0")
        << ", MATRIX_DIG="   << (swDutConn & SEG1::CHEZ::SW_DUT_CONNECT_MATRIX_DIGITAL ? "1" : "0")
        << ", DIG_CAN="      << (swDutConn & SEG1::CHEZ::SW_DUT_CONNECT_DIGITAL_CAN ?    "1" : "0")
        << ", DIG_LIN="      << (swDutConn & SEG1::CHEZ::SW_DUT_CONNECT_DIGITAL_LIN ?    "1" : "0")
        << ", TMU_WFMS="     << (swDutConn & SEG1::CHEZ::SW_DUT_CONNECT_TMU_WFMS ?       "1" : "0")
        << ", VI_DISCHARGE=" << (swDutConn & SEG1::CHEZ::SW_DUT_CONNECT_VI_DISCHARGE ?   "1" : "0")
        << ", VI_TRANSIENT=" << (swDutConn & SEG1::CHEZ::SW_DUT_CONNECT_VI_TRANSIENT ?   "1" : "0")
        << ", VI_BDMS="      << (swDutConn & SEG1::CHEZ::SW_DUT_CONNECT_VI_BDMS ?        "1" : "0")
        << ", BD_CSR_DPOL="  << (bdCsc     & SEG1::CHEZ::BD_CSR_DPOL ?                   "1" : "0")
        << ", mode="         << (mode == 0x3 ? "Lo" : (mode == 0x2 ? "hi" : "on"))
        << ", vil="          << vil
        << ", vih="          << vih
        << std::endl;
    }  // for rItr
    std::cout << "end: segIdx=" << segIdx << std::endl;
  }//for (SegmentRsrcIter 
}

bool AT1xDcvHwAccess::connectSlmsRly(Core::HWContext & hwc, AT1xSlmsType slmsType, AT1xSwitchState state)
{
  using namespace LTXC::PHX_AT1x;
  const Core::Resource groupRsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());

  // do a polling before connect in case the runtime is in the middle of the sequence
  hwc.usDelay().wait();

  if (slmsType == SLMS_HV) {
    if (state == CONNECT) {
      //loop per segment and then per pin and write to HW
      for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr){
        for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
          // Push resource into the hardware context for access.Node
          Core::HWContext::ResourcePusher slotPush(hwc, *rItr);
          reg.setResource(hwc.getResource());
          reg.write(SEG1::CHEZ::DBG_CHSW_STATE, SEG1::CHEZ::DBG_CHSW_STATE_BDMS_LV_WE | SEG1::CHEZ::DBG_CHSW_STATE_BDMS_LV);
        }  // for rItr
      }//for (SegmentRsrcIter

      hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

      //loop per segment and then per pin and write to HW
      for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr){
        for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
          // Push resource into the hardware context for access.Node
          Core::HWContext::ResourcePusher slotPush(hwc, *rItr);
          reg.setResource(hwc.getResource());
          reg.write(SEG1::CHEZ::DBG_CHSW_STATE, SEG1::CHEZ::DBG_CHSW_STATE_BDMS_WE | SEG1::CHEZ::DBG_CHSW_STATE_BDMS);
        }  // for rItr
      }//for (SegmentRsrcIter
    }
    else if (state == DISCONNECT) {
      //loop per segment and then per pin and write to HW
      for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr){
        for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
          // Push resource into the hardware context for access.Node
          Core::HWContext::ResourcePusher slotPush(hwc, *rItr);
          reg.setResource(hwc.getResource());
          reg.write(SEG1::CHEZ::DBG_CHSW_STATE, SEG1::CHEZ::DBG_CHSW_STATE_BDMS_WE);
        }  // for rItr
      }//for (SegmentRsrcIter
    }
  } else if (slmsType == SLMS_LV) {
    if (state == CONNECT) {
      //loop per segment and then per pin and write to HW
      for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr){
        for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
          // Push resource into the hardware context for access.Node
          Core::HWContext::ResourcePusher slotPush(hwc, *rItr);
          reg.setResource(hwc.getResource());
          reg.write(SEG1::CHEZ::DBG_CHSW_STATE, SEG1::CHEZ::DBG_CHSW_STATE_BDMS_LV_WE | SEG1::CHEZ::DBG_CHSW_STATE_BDMS_LV);
        }  // for rItr
      }//for (SegmentRsrcIter
    }
    else if (state == DISCONNECT) {
      //loop per segment and then per pin and write to HW
      for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr){
        for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
          // Push resource into the hardware context for access.Node
          Core::HWContext::ResourcePusher slotPush(hwc, *rItr);
          reg.setResource(hwc.getResource());
          reg.write(SEG1::CHEZ::DBG_CHSW_STATE, SEG1::CHEZ::DBG_CHSW_STATE_BDMS_WE);
        }  // for rItr
      }//for (SegmentRsrcIter

      hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

      //loop per segment and then per pin and write to HW
      for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr){
        for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
          // Push resource into the hardware context for access.Node
          Core::HWContext::ResourcePusher slotPush(hwc, *rItr);
          reg.setResource(hwc.getResource());
          reg.write(SEG1::CHEZ::DBG_CHSW_STATE, SEG1::CHEZ::DBG_CHSW_STATE_BDMS_LV_WE);
        }  // for rItr
      }//for (SegmentRsrcIter
    }
  }

  return true;
}

bool AT1xDcvHwAccess::connectSlmsRly(Core::Resource const & rsrc, AT1xSlmsType slmsType, AT1xSwitchState state)
{
  using namespace LTXC::PHX_AT1x;
  
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setResource(rsrc);

  // do a polling before connect in case the runtime is in the middle of the sequence
  hwc.usDelay().wait();

  if (slmsType == SLMS_HV) {
    if (state == CONNECT) {
      reg.write(SEG1::CHEZ::DBG_CHSW_STATE, SEG1::CHEZ::DBG_CHSW_STATE_BDMS_LV_WE | SEG1::CHEZ::DBG_CHSW_STATE_BDMS_LV);

      hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

      reg.write(SEG1::CHEZ::DBG_CHSW_STATE, SEG1::CHEZ::DBG_CHSW_STATE_BDMS_WE | SEG1::CHEZ::DBG_CHSW_STATE_BDMS);
    }
    else if (state == DISCONNECT) {
      reg.write(SEG1::CHEZ::DBG_CHSW_STATE, SEG1::CHEZ::DBG_CHSW_STATE_BDMS_WE);
    }
  } else if (slmsType == SLMS_LV) {
    if (state == CONNECT) {
      reg.write(SEG1::CHEZ::DBG_CHSW_STATE, SEG1::CHEZ::DBG_CHSW_STATE_BDMS_LV_WE | SEG1::CHEZ::DBG_CHSW_STATE_BDMS_LV);
    }
    else if (state == DISCONNECT) {
      reg.write(SEG1::CHEZ::DBG_CHSW_STATE, SEG1::CHEZ::DBG_CHSW_STATE_BDMS_WE);

      hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

      reg.write(SEG1::CHEZ::DBG_CHSW_STATE, SEG1::CHEZ::DBG_CHSW_STATE_BDMS_LV_WE);
    }
  }

  return true;
}

bool AT1xDcvHwAccess::connectMechaRly(
  Core::HWContext & hwc,
  int mechaRly,
  AT1xSwitchState state,
  std::vector <ErrorMsg> & errorMsgs,
  bool fixViolation)
{
  using namespace LTXC::PHX_AT1x;
  bool status(true);

  const Core::Resource groupRsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());

  // do a polling before connect in case the runtime is in the middle of the sequence
  hwc.usDelay().wait();

  int chSwState(0);
  int calBus(0);
  std::map <int, bool> calHfStates;
  std::map <int, bool> attenHfStates;
  std::map <int, bool> digStates;
  std::map <int, bool> hvTermStates;
  std::map <int, bool> r100DiffStates;
  std::map <int, bool> r60DiffStates;
  std::map <int, bool> c100DiffStates;
  std::map <int, bool> viStates;
  std::map <int, bool> calStates;
  std::map <int, bool> slmsStates;
  std::map <int, bool> slmsLvStates;

  if (mechaRly & MECHA_ALL) {
    bool needDelay(false);
    //loop per segment and then per pin and write to HW
    int segIdx(0);
    for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr, ++segIdx) {     
      int const slot(segItr.getSlotId());
      if (mechaRly & CALBUS_BHF) {
        Core::HWContext::ResourcePusher slotPush(hwc, *segItr);
        reg.setResource(hwc.getResource()); 
        int const calSwState(reg.read(SEG1::CHEZ::DBG_CALSW_STATE));

        bool const isCalHf(calSwState & SEG1::CHEZ::DBG_CALSW_STATE_CAL_HF);
        bool const isAttenHf(calSwState & SEG1::CHEZ::DBG_CALSW_STATE_ATTEN_HF);

        // BHF is sensitive to CAL_HF and ATTEN_HF
        // They need to be opened before closing or opening BHF
        if (isCalHf || isAttenHf) {
          if (fixViolation) {
            calHfStates[segIdx] = isCalHf;
            attenHfStates[segIdx] = isAttenHf;
            int const calSwWrite(
              (isCalHf   ? SEG1::CHEZ::DBG_CALSW_STATE_CAL_HF_WE   : 0) |
              (isAttenHf ? SEG1::CHEZ::DBG_CALSW_STATE_ATTEN_HF_WE : 0));
            reg.write(SEG1::CHEZ::DBG_CALSW_STATE, calSwWrite);
            needDelay = true;
          } else {
            std::ostringstream buff1;
            buff1 << "Cannot" << (state == CONNECT ? " close" : " open") << " BHF";
            std::ostringstream buff2;
            buff2 << " " << "Must open the following switches:"
              << (isCalHf ? " CAL_HF" : "")
              << (isAttenHf && isCalHf ? "," : "")
              << (isAttenHf ? " ATTEN_HF" : "");
            //std::cout << buff1.str().c_str() << buff2.str().c_str() << std::endl;
            ErrorMsg errMsg;
            errMsg.slot = slot;
            errMsg.chan = 1;
            errMsg.buff1 = buff1.str();
            errMsg.buff2 = buff2.str();
            errorMsgs.push_back(errMsg);
            status = false;
          }
        }
      }

      if (mechaRly & (CHSW_K_AC | CHSW_K_DC)) {
        for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
          int const chan(rItr.getInstrRelativeId());
          // Push resource into the hardware context for access.Node
          Core::HWContext::ResourcePusher slotPush(hwc, *rItr);
          reg.setResource(hwc.getResource());
          int const chSwState(reg.read(SEG1::CHEZ::DBG_CHSW_STATE));

          // K_AC is sensitive to DIG, HV_Term, 180R_DIFF, 60R_DIFF, and 100C_DIFF
          // They need to be opened before closing or opening K_AC
          if (mechaRly & CHSW_K_AC) {
            bool const isDig(chSwState & SEG1::CHEZ::DBG_CHSW_STATE_DIG);
            bool const isHvTerm(chSwState & SEG1::CHEZ::DBG_CHSW_STATE_HV_TERM);
            bool const isR180Diff(chSwState & SEG1::CHEZ::DBG_CHSW_STATE_180R_DIFF);
            bool const isR60Diff(chSwState & SEG1::CHEZ::DBG_CHSW_STATE_60R_DIFF);
            bool const isC100Diff(chSwState & SEG1::CHEZ::DBG_CHSW_STATE_100C_DIFF);
            bool const isCal(chSwState & SEG1::CHEZ::DBG_CHSW_STATE_CAL);
            bool const isVi(chSwState & SEG1::CHEZ::DBG_CHSW_STATE_VI);
            bool const isSlms(chSwState & SEG1::CHEZ::DBG_CHSW_STATE_BDMS);
            bool const isSlmsLv(chSwState & SEG1::CHEZ::DBG_CHSW_STATE_BDMS_LV);
            if (isDig || isHvTerm || isR180Diff || isR60Diff || isC100Diff || isCal || isVi || isSlms || isSlmsLv) {
              if (fixViolation) {
                digStates[chan] = isDig;
                hvTermStates[chan] = isHvTerm;
                r100DiffStates[chan] = isR180Diff;
                r60DiffStates[chan] = isR60Diff;
                c100DiffStates[chan] = isC100Diff;
                calStates[chan] = isCal;
                viStates[chan] = isVi;
                slmsStates[chan] = isSlms;
                slmsLvStates[chan] = isSlmsLv;
                int const chSwWrite(
                  (isDig      ? SEG1::CHEZ::DBG_CHSW_STATE_DIG_WE       : 0) |
                  (isHvTerm   ? SEG1::CHEZ::DBG_CHSW_STATE_HV_TERM_WE   : 0) |
                  (isR180Diff ? SEG1::CHEZ::DBG_CHSW_STATE_180R_DIFF_WE : 0) |
                  (isR60Diff  ? SEG1::CHEZ::DBG_CHSW_STATE_60R_DIFF_WE  : 0) |
                  (isC100Diff ? SEG1::CHEZ::DBG_CHSW_STATE_100C_DIFF_WE : 0) |
                  (isCal      ? SEG1::CHEZ::DBG_CHSW_STATE_CAL_WE       : 0) |
                  (isVi       ? SEG1::CHEZ::DBG_CHSW_STATE_VI_WE        : 0));
                if (chSwWrite)
                  reg.write(SEG1::CHEZ::DBG_CHSW_STATE, chSwWrite);

                if (isSlms || isSlmsLv)
                  connectSlmsRly(*rItr, SLMS_LV, DISCONNECT);

                needDelay = true;
              } else {
                std::ostringstream buff1;
                buff1 << "Cannot" << (state == CONNECT ? " close" : " open") << " K_AC";
                std::ostringstream buff2;
                buff2 << " " << "Must open the following switches:"
                  << (isDig ? " DIG" : "")
                  << (isHvTerm && isDig ? "," : "")
                  << (isHvTerm ? " HV_TERM" : "")
                  << (isR180Diff && isDig || isR180Diff && isHvTerm ? "," : "")
                  << (isR180Diff ? " 180R_DIFF" : "")
                  << (isR60Diff && isDig || isR60Diff && isHvTerm || isR60Diff && isR180Diff ? "," : "")
                  << (isR60Diff ? " 60R_DIFF" : "")
                  << (isC100Diff && isDig || isC100Diff && isHvTerm || isC100Diff && isR180Diff || isC100Diff && isR60Diff ? "," : "")
                  << (isC100Diff ? " 100C_DIFF" : "")
                  << (isCal && isDig || isCal && isHvTerm || isCal && isR180Diff || isCal && isR60Diff || isCal && isC100Diff ? "," : "")
                  << (isCal ? " CAL" : "")
                  << (isVi && isDig || isVi && isHvTerm || isVi && isR180Diff || isVi && isR60Diff || isVi && isC100Diff || isVi && isCal ? "," : "")
                  << (isVi ? " VI" : "")
                  << (isSlms && isDig || isSlms && isHvTerm || isSlms && isR180Diff || isSlms && isR60Diff || isSlms && isC100Diff || isSlms && isCal || isSlms && isVi ? "," : "")
                  << (isSlms ? " SLMS" : "")
                  << (isSlmsLv && isDig || isSlmsLv && isHvTerm || isSlmsLv && isR180Diff || isSlmsLv && isR60Diff || isSlmsLv && isC100Diff || isSlmsLv && isCal || isSlmsLv && isVi || isSlmsLv && isSlms ? "," : "")
                  << (isSlmsLv ? " SLMS_LV" : "")
                  ;
                //std::cout << buff1.str().c_str() << buff2.str().c_str() << std::endl;
                ErrorMsg errMsg;
                errMsg.slot = slot;
                errMsg.chan = chan+1;
                errMsg.buff1 = buff1.str();
                errMsg.buff2 = buff2.str();
                errorMsgs.push_back(errMsg);
                status = false;
              }
            }
          }

          // K_DC is sensitive to VI and CAL.
          // They need to be opened before closing or opening K_DC
          if (mechaRly & CHSW_K_DC) {
            bool const isVi(chSwState & SEG1::CHEZ::DBG_CHSW_STATE_VI);
            bool const isCal(chSwState & SEG1::CHEZ::DBG_CHSW_STATE_CAL);
            if (isVi || isCal) {
              if (fixViolation) {
                viStates[chan] = isVi;
                calStates[chan] = isCal;
                int const chSwWrite(
                  (isVi  ? SEG1::CHEZ::DBG_CHSW_STATE_VI_WE  : 0) |
                  (isCal ? SEG1::CHEZ::DBG_CHSW_STATE_CAL_WE : 0));
                reg.write(SEG1::CHEZ::DBG_CHSW_STATE, chSwWrite);
                needDelay = true;
              } else {
                std::ostringstream buff1;
                buff1 << "Cannot" << (state == CONNECT ? " close" : " open") << " K_DC";
                std::ostringstream buff2;
                buff2 << " " << "Must open the following switches:"
                  << (isVi ? " VI" : "")
                  << (isCal && isVi ? "," : "")
                  << (isCal ? " CAL" : "");
                //std::cout << buff1.str().c_str() << buff2.str().c_str() << std::endl;
                ErrorMsg errMsg;
                errMsg.slot = slot;
                errMsg.chan = chan+1;
                errMsg.buff1 = buff1.str();
                errMsg.buff2 = buff2.str();
                errorMsgs.push_back(errMsg);
                status = false;
              }
            }
          }
        } // for rItr
      }
    }
    if (needDelay)
      hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
  }

  // fix violation or skip close/open the mechanical relays due to the violation
  if (fixViolation || status) {
    if (state == CONNECT) {
      chSwState = 
        (mechaRly & CHSW_K_AC ? SEG1::CHEZ::DBG_CHSW_STATE_K_AC_WE | SEG1::CHEZ::DBG_CHSW_STATE_K_AC : 0) |
        (mechaRly & CHSW_K_DC ? SEG1::CHEZ::DBG_CHSW_STATE_K_DC_WE | SEG1::CHEZ::DBG_CHSW_STATE_K_DC : 0);
      calBus =
        (mechaRly & CALBUS_BHF ? SEG0::CPIN::CALBUS_HF_WE | SEG0::CPIN::CALBUS_HF : 0);
    }
    else if (state == DISCONNECT) {
      chSwState |= 
        (mechaRly & CHSW_K_AC ? SEG1::CHEZ::DBG_CHSW_STATE_K_AC_WE : 0) |
        (mechaRly & CHSW_K_DC ? SEG1::CHEZ::DBG_CHSW_STATE_K_DC_WE : 0);
      calBus =
        (mechaRly & CALBUS_BHF ? SEG0::CPIN::CALBUS_HF_WE : 0);
    }
    if (chSwState) {
      //loop per segment and then per pin and write to HW
      for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr){
        for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
          // Push resource into the hardware context for access.Node
          Core::HWContext::ResourcePusher slotPush(hwc, *rItr);
          reg.setResource(hwc.getResource());
          reg.write(SEG1::CHEZ::DBG_CHSW_STATE, chSwState);
        } // for rItr
      } //for (SegmentRsrcIter 
    }

    if (calBus) {
      const unsigned seg0(0);
      // Loop through all selected boards.
      // This iterator selects one pin per board from the pin (resource) list.
      // That's appropriate, because the cal bus relays, are per-board resources.
      for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
        // Push resource into the hardware context for access.
        Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
        Core::Register &reg(hwc.getRegister());
        reg.setResource(hwc.getResource());

        int slot = (*sItr).getSlotId();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (! instr) {
          std::stringstream detail;
          detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
          COSMOS_THROW(Cosmos::RuntimeError,
            "Core::Instrument object not found", detail.str());
        }  // if instr

        Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
        reg.setRegisterBus( regBus  );
        reg.write(SEG0::CPIN::CALBUS, calBus);
      } // for sItr
    }
  }

  if (fixViolation && (mechaRly & MECHA_ALL)) {
    status = true; // no fail since violation is fixed
    hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

    //loop per segment and then per pin and write to HW
    int segIdx(0);
    for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr, ++segIdx) {     
      if (mechaRly & CALBUS_BHF) {
        bool const isCalHf(calHfStates[segIdx]);
        bool const isAttenHf(attenHfStates[segIdx]);
        int const calSwWrite(
          (isCalHf   ? SEG1::CHEZ::DBG_CALSW_STATE_CAL_HF_WE   | SEG1::CHEZ::DBG_CALSW_STATE_CAL_HF   : 0) |
          (isAttenHf ? SEG1::CHEZ::DBG_CALSW_STATE_ATTEN_HF_WE | SEG1::CHEZ::DBG_CALSW_STATE_ATTEN_HF : 0));
        if (calSwWrite) {
          Core::HWContext::ResourcePusher slotPush(hwc, *segItr);
          reg.setResource(hwc.getResource()); 
          reg.write(SEG1::CHEZ::DBG_CALSW_STATE, calSwWrite);
        }
      }

      if (mechaRly & (CHSW_K_AC | CHSW_K_DC)) {
        for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
          // Push resource into the hardware context for access.Node
          Core::HWContext::ResourcePusher slotPush(hwc, *rItr);

          int const chan(rItr.getInstrRelativeId());
          bool const isDig(digStates[chan]);
          bool const isHvTerm(hvTermStates[chan]);
          bool const isR180Diff(r100DiffStates[chan]);
          bool const isR60Diff(r60DiffStates[chan]);
          bool const isC100Diff(c100DiffStates[chan]);
          bool const isVi(viStates[chan]);
          bool const isCal(calStates[chan]);
          bool const isSlms(slmsStates[chan]);
          bool const isSlmsLv(slmsLvStates[chan]);
          int const chSwWrite(
            (isDig      ? SEG1::CHEZ::DBG_CHSW_STATE_DIG_WE       | SEG1::CHEZ::DBG_CHSW_STATE_DIG       : 0) |
            (isHvTerm   ? SEG1::CHEZ::DBG_CHSW_STATE_HV_TERM_WE   | SEG1::CHEZ::DBG_CHSW_STATE_HV_TERM   : 0) |
            (isR180Diff ? SEG1::CHEZ::DBG_CHSW_STATE_180R_DIFF_WE | SEG1::CHEZ::DBG_CHSW_STATE_180R_DIFF : 0) |
            (isR60Diff  ? SEG1::CHEZ::DBG_CHSW_STATE_60R_DIFF_WE  | SEG1::CHEZ::DBG_CHSW_STATE_60R_DIFF  : 0) |
            (isC100Diff ? SEG1::CHEZ::DBG_CHSW_STATE_100C_DIFF_WE | SEG1::CHEZ::DBG_CHSW_STATE_100C_DIFF : 0) |
            (isVi       ? SEG1::CHEZ::DBG_CHSW_STATE_VI_WE        | SEG1::CHEZ::DBG_CHSW_STATE_VI        : 0) |
            (isCal      ? SEG1::CHEZ::DBG_CHSW_STATE_CAL_WE       | SEG1::CHEZ::DBG_CHSW_STATE_CAL       : 0));
        
          if (chSwWrite) {
            reg.setResource(hwc.getResource());
            reg.write(SEG1::CHEZ::DBG_CHSW_STATE, chSwWrite);
          }
          if (isSlms && isSlmsLv || isSlms)
            connectSlmsRly(*rItr, SLMS_HV, CONNECT);
          else if (isSlmsLv)
            connectSlmsRly(*rItr, SLMS_LV, CONNECT);
        }
      }
    }
  }
  
  return status;
}

bool AT1xDcvHwAccess::connectMechaRly(
  Core::HWContext & hwc,
  int mechaRly,
  AT1xSwitchState state,
  bool fixViolation)
{
  std::vector<AT1x::ErrorMsg> errorMsgs;
  bool status(connectMechaRly(hwc, mechaRly, state, errorMsgs, fixViolation));
  if (!status) {
    for (std::vector<AT1x::ErrorMsg>::iterator itr(errorMsgs.begin()); itr != errorMsgs.end(); ++itr) {
      std::cout << "On slot (" << itr->slot 
        << ") and chan (" << itr->chan
        << "), " << itr->buff1
        << " " << itr->buff2
        << std::endl;
    }
  }
  
  return status;
}

void AT1xDcvHwAccess::displayMechaRly(Core::HWContext & hwc, std::string const & msg)
{
  using namespace LTXC::PHX_AT1x;
  const Core::Resource groupRsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());

  // do a polling before connect in case the runtime is in the middle of the sequence
  hwc.usDelay().wait();

  std::cout << std::endl << "displayMechaRly: " << msg << std::endl;
  //loop per segment and then per pin and write to HW
  for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr){     
    for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
      // Push resource into the hardware context for access.Node
      Core::HWContext::ResourcePusher slotPush(hwc, *rItr);
      reg.setResource(hwc.getResource()); 
      int const chSwState(reg.read(SEG1::CHEZ::DBG_CHSW_STATE));
      std::cout << "chan=" << ((*rItr).getInstrRelativeId()+1)
        << ", chSwState=0x" << std::hex << chSwState << std::dec
        << ", K_AC=" << (chSwState & SEG1::CHEZ::DBG_CHSW_STATE_K_AC ? "1" : "0")
        << ", K_DC=" << (chSwState & SEG1::CHEZ::DBG_CHSW_STATE_K_DC ? "1" : "0")
        << ", SLMS_LV=" << (chSwState & SEG1::CHEZ::DBG_CHSW_STATE_BDMS_LV ? "1" : "0")
        << std::endl;
    }  // for rItr
  }//for (SegmentRsrcIter 

  const unsigned seg0(0);
  // Loop through all selected boards.
  // This iterator selects one pin per board from the pin (resource) list.
  // That's appropriate, because the cal bus relays, are per-board resources.
  for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
    // Push resource into the hardware context for access.
    Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource());

    int slot = (*sItr).getSlotId();
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    if (! instr) {
      std::stringstream detail;
      detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
      COSMOS_THROW(Cosmos::RuntimeError,
                   "Core::Instrument object not found", detail.str());
    }  // if instr

    Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
    reg.setRegisterBus( regBus  );
    int const calBus(reg.read(SEG0::CPIN::CALBUS));
    std::cout << "calBus=0x" << std::hex << calBus << std::dec
      << ", BHF=" << (calBus & SEG0::CPIN::CALBUS_HF ? "1" : "0")
      << std::endl; 
  }  // for sItr
}

bool AT1xDcvHwAccess::connectPerBoardPhotoRly(Core::Resource const & rsrc, int photoRly, AT1xSwitchState state)
{
  using namespace LTXC::PHX_AT1x;

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher rsrcPush(hwc, rsrc);
  
  Core::Register &reg(hwc.getRegister());
  reg.setResource(hwc.getResource());

  // do a polling before connect in case the runtime is in the middle of the sequence
  hwc.usDelay().wait();

  int calSwState(0);
  
  if (state == CONNECT) {
    calSwState = 
      (photoRly & CALSW_CAL_100UA_LOAD ? SEG1::CHEZ::DBG_CALSW_STATE_CAL_100UA_LOAD_WE | SEG1::CHEZ::DBG_CALSW_STATE_CAL_100UA_LOAD : 0) |
      (photoRly & CALSW_DAC_DIAG_MON   ? SEG1::CHEZ::DBG_CALSW_STATE_DAC_DIAG_MON_WE   | SEG1::CHEZ::DBG_CALSW_STATE_DAC_DIAG_MON   : 0) |
      (photoRly & CALSW_CAL_HS         ? SEG1::CHEZ::DBG_CALSW_STATE_CAL_HS_WE         | SEG1::CHEZ::DBG_CALSW_STATE_CAL_HS         : 0) |
      (photoRly & CALSW_CAL_HF         ? SEG1::CHEZ::DBG_CALSW_STATE_CAL_HF_WE         | SEG1::CHEZ::DBG_CALSW_STATE_CAL_HF         : 0) |
      (photoRly & CALSW_CAL_ATTEN_ENA  ? SEG1::CHEZ::DBG_CALSW_STATE_CAL_ATTEN_ENA_WE  | SEG1::CHEZ::DBG_CALSW_STATE_CAL_ATTEN_ENA  : 0) |
      (photoRly & CALSW_CAL_ATTEN_HS   ? SEG1::CHEZ::DBG_CALSW_STATE_CAL_ATTEN_HS_WE   | SEG1::CHEZ::DBG_CALSW_STATE_CAL_ATTEN_HS   : 0) |
      (photoRly & CALSW_ATTEN_HF       ? SEG1::CHEZ::DBG_CALSW_STATE_ATTEN_HF_WE       | SEG1::CHEZ::DBG_CALSW_STATE_ATTEN_HF       : 0) |
      (photoRly & CALSW_CLAMP_6_8V     ? SEG1::CHEZ::DBG_CALSW_STATE_CLAMP_6_8V_WE     | SEG1::CHEZ::DBG_CALSW_STATE_CLAMP_6_8V     : 0) |
      (photoRly & CALSW_TREF_CONNECT   ? SEG1::CHEZ::DBG_CALSW_STATE_TREF_CONNECT_WE   | SEG1::CHEZ::DBG_CALSW_STATE_TREF_CONNECT   : 0) |
      (photoRly & CALSW_LOADBOARD_CLK_PWR_ENA ? SEG1::CHEZ::DBG_CALSW_STATE_LOADBOARD_CLK_PWR_ENA_WE | SEG1::CHEZ::DBG_CALSW_STATE_LOADBOARD_CLK_PWR_ENA : 0);
  }
  else if (state == DISCONNECT) {
    calSwState = 
      (photoRly & CALSW_CAL_100UA_LOAD ? SEG1::CHEZ::DBG_CALSW_STATE_CAL_100UA_LOAD_WE : 0) |
      (photoRly & CALSW_DAC_DIAG_MON   ? SEG1::CHEZ::DBG_CALSW_STATE_DAC_DIAG_MON_WE   : 0) |
      (photoRly & CALSW_CAL_HS         ? SEG1::CHEZ::DBG_CALSW_STATE_CAL_HS_WE         : 0) |
      (photoRly & CALSW_CAL_HF         ? SEG1::CHEZ::DBG_CALSW_STATE_CAL_HF_WE         : 0) |
      (photoRly & CALSW_CAL_ATTEN_ENA  ? SEG1::CHEZ::DBG_CALSW_STATE_CAL_ATTEN_ENA_WE  : 0) |
      (photoRly & CALSW_CAL_ATTEN_HS   ? SEG1::CHEZ::DBG_CALSW_STATE_CAL_ATTEN_HS_WE   : 0) |
      (photoRly & CALSW_ATTEN_HF       ? SEG1::CHEZ::DBG_CALSW_STATE_ATTEN_HF_WE       : 0) |
      (photoRly & CALSW_CLAMP_6_8V     ? SEG1::CHEZ::DBG_CALSW_STATE_CLAMP_6_8V_WE     : 0) |
      (photoRly & CALSW_TREF_CONNECT   ? SEG1::CHEZ::DBG_CALSW_STATE_TREF_CONNECT_WE   : 0) |
      (photoRly & CALSW_LOADBOARD_CLK_PWR_ENA ? SEG1::CHEZ::DBG_CALSW_STATE_LOADBOARD_CLK_PWR_ENA_WE : 0);
  }
  if (calSwState)
    reg.write(SEG1::CHEZ::DBG_CALSW_STATE, calSwState);

  return true;
}

bool AT1xDcvHwAccess::connectPhotoRly(Core::HWContext & hwc, int photoRly, AT1xSwitchState  state)
{
  using namespace LTXC::PHX_AT1x;
  const Core::Resource groupRsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());

  // do a polling before connect in case the runtime is in the middle of the sequence
  hwc.usDelay().wait();

  int chSwState(0);
  int calSwState(0);
  int calBus(0);
  
  if (state == CONNECT) {
    chSwState = 
      (photoRly & CHSW_DIG          ? SEG1::CHEZ::DBG_CHSW_STATE_DIG_WE          | SEG1::CHEZ::DBG_CHSW_STATE_DIG          : 0) |
      (photoRly & CHSW_VI           ? SEG1::CHEZ::DBG_CHSW_STATE_VI_WE           | SEG1::CHEZ::DBG_CHSW_STATE_VI           : 0) |
      (photoRly & CHSW_WFMS         ? SEG1::CHEZ::DBG_CHSW_STATE_WFMS_WE         | SEG1::CHEZ::DBG_CHSW_STATE_WFMS         : 0) |
      (photoRly & CHSW_HV_TERM      ? SEG1::CHEZ::DBG_CHSW_STATE_HV_TERM_WE      | SEG1::CHEZ::DBG_CHSW_STATE_HV_TERM      : 0) |
      (photoRly & CHSW_HV_TERM_500  ? SEG1::CHEZ::DBG_CHSW_STATE_HV_TERM_500_WE  | SEG1::CHEZ::DBG_CHSW_STATE_HV_TERM_500  : 0) |
      (photoRly & CHSW_HV_TERM_10NF ? SEG1::CHEZ::DBG_CHSW_STATE_HV_TERM_10NF_WE | SEG1::CHEZ::DBG_CHSW_STATE_HV_TERM_10NF : 0) |
      (photoRly & CHSW_TRANSIENT    ? SEG1::CHEZ::DBG_CHSW_STATE_TRANSIENT_WE    | SEG1::CHEZ::DBG_CHSW_STATE_TRANSIENT    : 0) |
      (photoRly & CHSW_CAL          ? SEG1::CHEZ::DBG_CHSW_STATE_CAL_WE          | SEG1::CHEZ::DBG_CHSW_STATE_CAL          : 0) |
      (photoRly & CHSW_180R_DIFF    ? SEG1::CHEZ::DBG_CHSW_STATE_180R_DIFF_WE    | SEG1::CHEZ::DBG_CHSW_STATE_180R_DIFF    : 0) |
      (photoRly & CHSW_60R_DIFF     ? SEG1::CHEZ::DBG_CHSW_STATE_60R_DIFF_WE     | SEG1::CHEZ::DBG_CHSW_STATE_60R_DIFF     : 0) |
      (photoRly & CHSW_100C_DIFF    ? SEG1::CHEZ::DBG_CHSW_STATE_100C_DIFF_WE    | SEG1::CHEZ::DBG_CHSW_STATE_100C_DIFF    : 0) |
      (photoRly & CHSW_LDR          ? SEG1::CHEZ::DBG_CHSW_STATE_LDR_WE          | SEG1::CHEZ::DBG_CHSW_STATE_LDR          : 0);
    calSwState = 
      (photoRly & CALSW_SEG_CAL        ? SEG1::CHEZ::DBG_CALSW_STATE_SEG_CAL_WE        | SEG1::CHEZ::DBG_CALSW_STATE_SEG_CAL        : 0);
    calBus =
      (photoRly & CALBUS_G   ? SEG0::CPIN::CALBUS_G_WE  | SEG0::CPIN::CALBUS_G  : 0) |
      (photoRly & CALBUS_BHS ? SEG0::CPIN::CALBUS_HS_WE | SEG0::CPIN::CALBUS_HS : 0) |
      (photoRly & CALBUS_BLS ? SEG0::CPIN::CALBUS_LS_WE | SEG0::CPIN::CALBUS_LS : 0) |
      (photoRly & CALBUS_BLF ? SEG0::CPIN::CALBUS_LF_WE | SEG0::CPIN::CALBUS_LF : 0);
  }
  else if (state == DISCONNECT) {
    chSwState = 
      (photoRly & CHSW_DIG          ? SEG1::CHEZ::DBG_CHSW_STATE_DIG_WE          : 0) |
      (photoRly & CHSW_VI           ? SEG1::CHEZ::DBG_CHSW_STATE_VI_WE           : 0) |
      (photoRly & CHSW_WFMS         ? SEG1::CHEZ::DBG_CHSW_STATE_WFMS_WE         : 0) |
      (photoRly & CHSW_HV_TERM      ? SEG1::CHEZ::DBG_CHSW_STATE_HV_TERM_WE      : 0) |
      (photoRly & CHSW_HV_TERM_500  ? SEG1::CHEZ::DBG_CHSW_STATE_HV_TERM_500_WE  : 0) |
      (photoRly & CHSW_HV_TERM_10NF ? SEG1::CHEZ::DBG_CHSW_STATE_HV_TERM_10NF_WE : 0) |
      (photoRly & CHSW_TRANSIENT    ? SEG1::CHEZ::DBG_CHSW_STATE_TRANSIENT_WE    : 0) |
      (photoRly & CHSW_CAL          ? SEG1::CHEZ::DBG_CHSW_STATE_CAL_WE          : 0) |
      (photoRly & CHSW_180R_DIFF    ? SEG1::CHEZ::DBG_CHSW_STATE_180R_DIFF_WE    : 0) |
      (photoRly & CHSW_60R_DIFF     ? SEG1::CHEZ::DBG_CHSW_STATE_60R_DIFF_WE     : 0) |
      (photoRly & CHSW_100C_DIFF    ? SEG1::CHEZ::DBG_CHSW_STATE_100C_DIFF_WE    : 0) |
      (photoRly & CHSW_LDR          ? SEG1::CHEZ::DBG_CHSW_STATE_LDR_WE          : 0);
    calSwState = 
      (photoRly & CALSW_SEG_CAL        ? SEG1::CHEZ::DBG_CALSW_STATE_SEG_CAL_WE        : 0);
    calBus =
      (photoRly & CALBUS_G   ? SEG0::CPIN::CALBUS_G_WE  : 0) |
      (photoRly & CALBUS_BHS ? SEG0::CPIN::CALBUS_HS_WE : 0) |
      (photoRly & CALBUS_BLS ? SEG0::CPIN::CALBUS_LS_WE : 0) |
      (photoRly & CALBUS_BLF ? SEG0::CPIN::CALBUS_LF_WE : 0); 
  }
  if (chSwState | calSwState) {
    //loop per segment and then per pin and write to HW
    for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {     
      if (calSwState) {
        Core::HWContext::ResourcePusher slotPush(hwc, *segItr);
        reg.setResource(hwc.getResource()); 
        reg.write(SEG1::CHEZ::DBG_CALSW_STATE, calSwState);
      }

      if (chSwState) {
        for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
          // Push resource into the hardware context for access.Node
          Core::HWContext::ResourcePusher slotPush(hwc, *rItr);
          reg.setResource(hwc.getResource()); 
          reg.write(SEG1::CHEZ::DBG_CHSW_STATE, chSwState);
        }  // for rItr
      }
    }//for (SegmentRsrcIter 
  }

  if (calBus) {
    const unsigned seg0(0);
    // Loop through all selected boards.
    // This iterator selects one pin per board from the pin (resource) list.
    // That's appropriate, because the cal bus relays, are per-board resources.
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
      // Push resource into the hardware context for access.
      Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource());

      int slot = (*sItr).getSlotId();
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
      if (! instr) {
        std::stringstream detail;
        detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
        COSMOS_THROW(Cosmos::RuntimeError,
                     "Core::Instrument object not found", detail.str());
      }  // if instr

      Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
      reg.setRegisterBus( regBus  );
      reg.write(SEG0::CPIN::CALBUS, calBus);
    }  // for sItr
  }
  
  return true;
}

void AT1xDcvHwAccess::displayPhotoRly(Core::HWContext & hwc, std::string const & msg)
{
  using namespace LTXC::PHX_AT1x;
  const Core::Resource groupRsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());

  // do a polling before connect in case the runtime is in the middle of the sequence
  hwc.usDelay().wait();
  
  std::cout << std::endl << "displayPhotoRly: " << msg << std::endl;
  //loop per segment and then per pin and write to HW
  for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {     
    Core::HWContext::ResourcePusher slotPush(hwc, *segItr);
    reg.setResource(hwc.getResource()); 
    int const calSwState(reg.read(SEG1::CHEZ::DBG_CALSW_STATE));
    std::cout << "calSwState=0x" << std::hex << calSwState << std::dec
      << ", SEG_CAL=" << (calSwState & SEG1::CHEZ::DBG_CALSW_STATE_SEG_CAL ? "1" : "0")
      << ", 100UA_LOAD=" << (calSwState & SEG1::CHEZ::DBG_CALSW_STATE_CAL_100UA_LOAD ? "1" : "0")
      << ", DIAG_MON=" << (calSwState & SEG1::CHEZ::DBG_CALSW_STATE_DAC_DIAG_MON ? "1" : "0")
      << ", CAL_HS=" << (calSwState & SEG1::CHEZ::DBG_CALSW_STATE_CAL_HS ? "1" : "0")
      << ", CAL_HF=" << (calSwState & SEG1::CHEZ::DBG_CALSW_STATE_CAL_HF ? "1" : "0")
      << ", ATTEN_ENA=" << (calSwState & SEG1::CHEZ::DBG_CALSW_STATE_CAL_ATTEN_ENA ? "1" : "0")
      << ", ATTEN_HS=" << (calSwState & SEG1::CHEZ::DBG_CALSW_STATE_CAL_ATTEN_HS  ? "1" : "0")
      << ", ATTEN_HF=" << (calSwState & SEG1::CHEZ::DBG_CALSW_STATE_ATTEN_HF ? "1" : "0")
      << ", CLAMP_6_8V=" << (calSwState & SEG1::CHEZ::DBG_CALSW_STATE_CLAMP_6_8V  ? "1" : "0")
      << ", TREF_CONNECT=" << (calSwState & SEG1::CHEZ::DBG_CALSW_STATE_TREF_CONNECT ? "1" : "0")
      << ", CLK_PWR_ENA=" << (calSwState & SEG1::CHEZ::DBG_CALSW_STATE_LOADBOARD_CLK_PWR_ENA ? "1" : "0")
      << std::endl << std::endl;

    for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
      // Push resource into the hardware context for access.Node
      Core::HWContext::ResourcePusher slotPush(hwc, *rItr);
      reg.setResource(hwc.getResource()); 
      int const chSwState(reg.read(SEG1::CHEZ::DBG_CHSW_STATE));
      std::cout << "chan=" << ((*rItr).getInstrRelativeId()+1)
        << ", chSwState=0x" << std::hex << chSwState << std::dec
        << ", DIG=" << (chSwState & SEG1::CHEZ::DBG_CHSW_STATE_DIG ? "1" : "0")
        << ", VI=" << (chSwState & SEG1::CHEZ::DBG_CHSW_STATE_VI ? "1" : "0")
        << ", WFMS=" << (chSwState & SEG1::CHEZ::DBG_CHSW_STATE_WFMS ? "1" : "0")
        << ", HV_TERM=" << (chSwState & SEG1::CHEZ::DBG_CHSW_STATE_HV_TERM ? "1" : "0")
        << ", HV_TERM_500=" << (chSwState & SEG1::CHEZ::DBG_CHSW_STATE_HV_TERM_500 ? "1" : "0")
        << ", HV_TERM_10NF=" << (chSwState & SEG1::CHEZ::DBG_CHSW_STATE_HV_TERM_10NF ? "1" : "0")
        << ", SLMS=" << (chSwState & SEG1::CHEZ::DBG_CHSW_STATE_BDMS ? "1" : "0")
        << ", TRANSIENT=" << (chSwState & SEG1::CHEZ::DBG_CHSW_STATE_TRANSIENT ? "1" : "0")
        << ", CAL=" << (chSwState & SEG1::CHEZ::DBG_CHSW_STATE_CAL ? "1" : "0")
        << ", 180R_DIFF=" << (chSwState & SEG1::CHEZ::DBG_CHSW_STATE_180R_DIFF ? "1" : "0")
        << ", 60R_DIFF=" << (chSwState & SEG1::CHEZ::DBG_CHSW_STATE_60R_DIFF ? "1" : "0")
        << ", 100C_DIFF=" << (chSwState & SEG1::CHEZ::DBG_CHSW_STATE_100C_DIFF ? "1" : "0")
        << ", LDR=" << (chSwState & SEG1::CHEZ::DBG_CHSW_STATE_LDR ? "1" : "0")
        << std::endl;
    }  // for rItr
  }//for (SegmentRsrcIter 

  const unsigned seg0(0);
  // Loop through all selected boards.
  // This iterator selects one pin per board from the pin (resource) list.
  // That's appropriate, because the cal bus relays, are per-board resources.
  for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
    // Push resource into the hardware context for access.
    Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource());

    int slot = (*sItr).getSlotId();
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    if (! instr) {
      std::stringstream detail;
      detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
      COSMOS_THROW(Cosmos::RuntimeError,
                   "Core::Instrument object not found", detail.str());
    }  // if instr

    Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
    reg.setRegisterBus( regBus  );
    int const calBus(reg.read(SEG0::CPIN::CALBUS));
    std::cout << "calBus=0x" << std::hex << calBus << std::dec
      << ", G="   << (calBus & SEG0::CPIN::CALBUS_G  ? "1" : "0")
      << ", BHS=" << (calBus & SEG0::CPIN::CALBUS_HS ? "1" : "0")
      << ", BLS=" << (calBus & SEG0::CPIN::CALBUS_LS ? "1" : "0")
      << ", BLF=" << (calBus & SEG0::CPIN::CALBUS_LF ? "1" : "0")
      << std::endl;
  }  // for sItr
}

void AT1xDcvHwAccess::displayAllRly(Core::HWContext & hwc, std::string const & msg)
{
  displayDutRly(hwc, msg);
  std::cout << std::endl;
  displayMechaRly(hwc, msg);
  std::cout << std::endl;
  displayPhotoRly(hwc, msg);
}

bool AT1xDcvHwAccess::disconnectAll(Core::HWContext & hwc)
{
  bool stat(true);
  const unsigned seg0(0);

  using namespace LTXC::PHX_AT1x::SEG1::CHEZ;
  // get Core::Resource from hwc
  const Core::Resource groupRsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());

  int chSwState =
    DBG_CHSW_STATE_DIG_WE          |
    DBG_CHSW_STATE_VI_WE           |
    DBG_CHSW_STATE_WFMS_WE         |
    DBG_CHSW_STATE_HV_TERM_WE      |
    DBG_CHSW_STATE_HV_TERM_500_WE  |
    DBG_CHSW_STATE_HV_TERM_10NF_WE |
    DBG_CHSW_STATE_BDMS_WE         |
    DBG_CHSW_STATE_TRANSIENT_WE    |
    DBG_CHSW_STATE_CAL_WE          |
    DBG_CHSW_STATE_180R_DIFF_WE    |
    DBG_CHSW_STATE_60R_DIFF_WE     |
    DBG_CHSW_STATE_100C_DIFF_WE    |
    DBG_CHSW_STATE_LDR_WE;

  int calSwState = 
    DBG_CALSW_STATE_SEG_CAL_WE        |
    DBG_CALSW_STATE_CAL_100UA_LOAD_WE |
    DBG_CALSW_STATE_DAC_DIAG_MON_WE   |
    DBG_CALSW_STATE_CAL_HS_WE         |
    DBG_CALSW_STATE_CAL_HF_WE         |
    DBG_CALSW_STATE_CAL_ATTEN_ENA_WE  |
    DBG_CALSW_STATE_CAL_ATTEN_HS_WE   |
    DBG_CALSW_STATE_ATTEN_HF_WE       |
    DBG_CALSW_STATE_CLAMP_6_8V_WE     |
    DBG_CALSW_STATE_TREF_CONNECT_WE   |
    DBG_CALSW_STATE_LOADBOARD_CLK_PWR_ENA_WE;

  int calBus =
    SEG0::CPIN::CALBUS_G_WE  |
    SEG0::CPIN::CALBUS_HS_WE |
    SEG0::CPIN::CALBUS_LS_WE ;
    
  //loop per segment and then per pin and write to HW
  for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr){     
    Core::HWContext::ResourcePusher slotPush(hwc, *segItr);
    reg.setResource(hwc.getResource()); 
    reg.write(SEG1::CHEZ::DBG_CALSW_STATE, calSwState);

    for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
      // Push resource into the hardware context for access.Node
      Core::HWContext::ResourcePusher slotPush(hwc, *rItr);
      reg.setResource(hwc.getResource()); 
      reg.write(SEG1::CHEZ::DBG_CHSW_STATE, chSwState);
    }  // for rItr
  }//for (SegmentRsrcIter

  // Loop through all selected boards.
  // This iterator selects one pin per board from the pin (resource) list.
  // That's appropriate, because the cal bus relays, are per-board resources.
  for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
    // Push resource into the hardware context for access.
    Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource());

    int slot = (*sItr).getSlotId();
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    if (! instr) {
      std::stringstream detail;
      detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
      COSMOS_THROW(Cosmos::RuntimeError,
        "Core::Instrument object not found", detail.str());
    }  // if instr

    Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
    reg.setRegisterBus( regBus  );
    reg.write(SEG0::CPIN::CALBUS, calBus);
  }  // for sItr

  hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

  chSwState =
    DBG_CHSW_STATE_K_AC_WE         |
    DBG_CHSW_STATE_K_DC_WE         |
    DBG_CHSW_STATE_BDMS_LV_WE;

  //loop per segment and then per pin and write to HW
  for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr){     
    for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
      // Push resource into the hardware context for access.Node
      Core::HWContext::ResourcePusher slotPush(hwc, *rItr);
      reg.setResource(hwc.getResource()); 
      reg.write(SEG1::CHEZ::DBG_CHSW_STATE, chSwState);
    }  // for rItr
  }//for (SegmentRsrcIter

  calBus =
    SEG0::CPIN::CALBUS_HF_WE |
    SEG0::CPIN::CALBUS_LF_WE;
  // Loop through all selected boards.
  // This iterator selects one pin per board from the pin (resource) list.
  // That's appropriate, because the cal bus relays, are per-board resources.
  for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
    // Push resource into the hardware context for access.
    Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource());

    int slot = (*sItr).getSlotId();
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    if (! instr) {
      std::stringstream detail;
      detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
      COSMOS_THROW(Cosmos::RuntimeError,
                   "Core::Instrument object not found", detail.str());
    }  // if instr

    Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
    reg.setRegisterBus( regBus  );
    reg.write(SEG0::CPIN::CALBUS, calBus);
  }  // for sItr

  //loop per segment and then per pin and write to HW
  for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr){     
    // Push resource into the hardware context for access.Node
    Core::HWContext::ResourcePusher slotPush(hwc, *segItr); 
    reg.setResource(hwc.getResource()); 
    reg.write(SEG1::CHEZ::SW_DUT_CONNECT,
      SW_DUT_CONNECT_DUT_SAFE_WE       |
      SW_DUT_CONNECT_MATRIX_DC_WE      |
      SW_DUT_CONNECT_MATRIX_DIGITAL_WE |
      SW_DUT_CONNECT_DIGITAL_CAN_WE    |
      SW_DUT_CONNECT_DIGITAL_LIN_WE    |
      SW_DUT_CONNECT_TMU_WFMS_WE       |
      SW_DUT_CONNECT_VI_DISCHARGE_WE   |
      SW_DUT_CONNECT_VI_TRANSIENT_WE   |
      SW_DUT_CONNECT_VI_BDMS_WE);
  }
  hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

  return stat;
}

void AT1xDcvHwAccess::saveConnectState(LTXC::Core::HWContext & hwc)
{
  using namespace LTXC::PHX_AT1x::SEG1::CHEZ;
  // get Core::Resource from hwc
  const Core::Resource groupRsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());

  dutStateSave.clear();
  calSwStateSave.clear();

  //loop per segment and then per pin and write to HW
  for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr){     
    Core::HWContext::ResourcePusher slotPush(hwc, *segItr);
    reg.setResource(hwc.getResource());
    dutStateSave[hwc.getResource()] = reg.read(SEG1::CHEZ::SW_DUT_CONNECT);
    calSwStateSave[hwc.getResource()] = reg.read(SEG1::CHEZ::DBG_CALSW_STATE);
  }
}

void AT1xDcvHwAccess::restoreConnectState(LTXC::Core::HWContext & hwc)
{
  using namespace LTXC::PHX_AT1x::SEG1::CHEZ;
  // get Core::Resource from hwc
  const Core::Resource groupRsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());

  std::map <LTXC::Core::Resource, int>::iterator dutStateItr(dutStateSave.begin());
  std::map <LTXC::Core::Resource, int>::iterator calSwStateItr(calSwStateSave.begin());

  // loop per segment and then per pin and write to HW
  for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr, ++dutStateItr, ++calSwStateItr){     
    Core::HWContext::ResourcePusher slotPush(hwc, *segItr);
    reg.setResource(hwc.getResource());
    if (dutStateItr->first == hwc.getResource()) {
      reg.write(SEG1::CHEZ::SW_DUT_CONNECT,
        dutStateItr->second              |
        SW_DUT_CONNECT_DUT_SAFE_WE       |
        SW_DUT_CONNECT_MATRIX_DC_WE      |
        SW_DUT_CONNECT_MATRIX_DIGITAL_WE |
        SW_DUT_CONNECT_DIGITAL_CAN_WE    |
        SW_DUT_CONNECT_DIGITAL_LIN_WE    |
        SW_DUT_CONNECT_TMU_WFMS_WE       |
        SW_DUT_CONNECT_VI_DISCHARGE_WE   |
        SW_DUT_CONNECT_VI_TRANSIENT_WE   |
        SW_DUT_CONNECT_VI_BDMS_WE
      );
    }
    if (calSwStateItr->first == hwc.getResource()) {
      reg.write(SEG1::CHEZ::DBG_CALSW_STATE,
        calSwStateItr->second             |
        DBG_CALSW_STATE_SEG_CAL_WE        |
        DBG_CALSW_STATE_CAL_100UA_LOAD_WE |
        DBG_CALSW_STATE_DAC_DIAG_MON_WE   |
        DBG_CALSW_STATE_CAL_HS_WE         |
        DBG_CALSW_STATE_CAL_HF_WE         |
        DBG_CALSW_STATE_CAL_ATTEN_ENA_WE  |
        DBG_CALSW_STATE_CAL_ATTEN_HS_WE   | 
        DBG_CALSW_STATE_ATTEN_HF_WE       |
        DBG_CALSW_STATE_CLAMP_6_8V_WE     |
        DBG_CALSW_STATE_TREF_CONNECT_WE   |
        DBG_CALSW_STATE_LOADBOARD_CLK_PWR_ENA_WE
      );
    }
  }
}

void AT1xDcvHwAccess::minimizeCrosstalkFromTdComparator(LTXC::Core::HWContext & hwc)
{
  using namespace LTXC::PHX_AT1x::SEG1::CHEZ;
  // get Core::Resource from hwc
  const Core::Resource groupRsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());

  //loop per segment and then per pin and write to HW
  for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr){     
    Core::HWContext::ResourcePusher slotPush(hwc, *segItr);
    reg.setResource(hwc.getResource());
    reg.write(TD_DAC_REF,
      ((encodeDAC(TD_DAC_REF_MINIMIZE_CROSSTALK, TD_DAC_REF_VAL_LSB) << TD_DAC_REF_VAL_OFFSET) & TD_DAC_REF_VAL));
  }
}

void AT1xDcvHwAccess::getPerBoardFirstSegRsrcMap(std::map<int, Core::Resource> & perBoardFirstSegRsrcMap)
{
  const Core::Resource allAT1xRsrc("AT1x");
  for (Core::SlotRsrcIter slotItr(allAT1xRsrc); !slotItr.atEnd(); ++slotItr) {
    for (Core::SegmentRsrcIter segItr(*slotItr); !segItr.atEnd(); ++segItr) {
      int const slot(segItr.getSlotId());
      //std::cout << "slot=" << slot << ", rsrc=" << (*segItr) << std::endl;
      perBoardFirstSegRsrcMap[slot] = *segItr;
      break;
    }
  }
}

void AT1xDcvHwAccess::getPerBoardRsrcMap(std::map<int, Core::Resource> & perBoardRsrcMap)
{
  const Core::Resource allAT1xRsrc("AT1x");
  for (Core::SlotRsrcIter slotItr(allAT1xRsrc); !slotItr.atEnd(); ++slotItr) {
    int const slot(slotItr.getSlotId());
    //std::cout << "slot=" << slot << ", rsrc=" << (*slotItr) << std::endl;
    perBoardRsrcMap[slot] = *slotItr;
  }
}

void AT1xDcvHwAccess::waitForHwBusy(Core::HWContext & hwc, std::string const & statusName, double timeout)
{
  Register &reg(hwc.getRegister());
  HwStatus::TagPtr tag(reg.getTag(0));
  tag->append(Core::HwStatus::Event(reg.getStatusItem(statusName), Core::HwStatus::IsClear), (int)timeout);

  reg.waitForTag(tag);
}

void AT1xDcvHwAccess::waitForAdcTraining(Core::HWContext & hwc, double timeout)
{
  Register &reg(hwc.getRegister());
  Resource rsrc(hwc.getResource());
  double const stepDelay(1e3); // 1 ms step delay
  bool isDone(false);
  double timeElapsed(0.0);
  while (!isDone) {
    isDone = true;
    for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
      for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
        int const chan(rItr.getInstrRelativeId());
        // Push resource into the hardware context for access.Node
        Core::HWContext::ResourcePusher slotPush(hwc, *rItr);
        reg.setResource(hwc.getResource());
        unsigned int const uncalVal(reg.read(SEG1::CHEZ::DBG_WF_SAMP_UNCAL) & SEG1::CHEZ::DBG_WF_SAMP_UNCAL_VAL);
        if (uncalVal == 0)
          isDone = false;
      }
    }
    if (!isDone) {
      hwc.usDelay().wait(reg.getTag((int)stepDelay).get());
      timeElapsed += stepDelay;
    }
    if (timeElapsed > timeout) {
      isDone = true;
      std::cout << "Error: timeout waiting for ADC training to complete" << std::endl;
    }
  }
}

void AT1xDcvHwAccess::ForceV(Core::HWContext & hwc, double vforce, double vrange)
{
  Register &reg(hwc.getRegister());
  std::string const statusBusy("BDMS_BUSY");
  Resource rsrc(hwc.getResource());
  for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    HWContext::ResourcePusher pushit(hwc,*sItr );
    reg.setResource(hwc.getResource());
    if (vrange >= 0.0)
      // positive range (0 to +100)
      reg.write(SEG1::CHEZ::BD_CSR, SEG1::CHEZ::BD_CSR_DPOL_WE);
    else
      // negative range (0 to -100)
      reg.write(SEG1::CHEZ::BD_CSR, SEG1::CHEZ::BD_CSR_DPOL_WE | SEG1::CHEZ::BD_CSR_DPOL);
    waitForHwBusy(hwc, statusBusy, AT1x_US_TIMEOUT);

    reg.write(SEG1::CHEZ::BD_DAC_REF,
      SEG1::CHEZ::BD_DAC_REF_VAL_WE |
      (SEG1::CHEZ::BD_DAC_REF_VAL & convertDouble2Int(vforce, SEG1::CHEZ::BD_DAC_REF_VAL_LSB)));
    waitForHwBusy(hwc, statusBusy, AT1x_US_TIMEOUT);
  }
}

void AT1xDcvHwAccess::SetVih(LTXC::Core::HWContext & hwc, double value)
{
  Register &reg(hwc.getRegister());
  std::string const statusBusy("LIN_BUSY");
  Resource rsrc(hwc.getResource());

  for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    HWContext::ResourcePusher pushit(hwc,*sItr );
    reg.setResource(hwc.getResource());
    reg.write(SEG1::CHEZ::LDR_DAC_DRIVE_LVL_HI,
      SEG1::CHEZ::LDR_DAC_DRIVE_LVL_HI_VAL_WE |
      ((encodeDAC(value, SEG1::CHEZ::LDR_DAC_DRIVE_LVL_HI_VAL_LSB)
       << SEG1::CHEZ::LDR_DAC_DRIVE_LVL_HI_VAL_OFFSET) & SEG1::CHEZ::LDR_DAC_DRIVE_LVL_HI_VAL));
    waitForHwBusy(hwc, statusBusy, AT1x_US_TIMEOUT);
  }
}

void AT1xDcvHwAccess::SetVil(LTXC::Core::HWContext & hwc, double value)
{
  Register &reg(hwc.getRegister());
  std::string const statusBusy("LIN_BUSY");
  Resource rsrc(hwc.getResource());

  for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    HWContext::ResourcePusher pushit(hwc,*sItr );
    reg.setResource(hwc.getResource());

    reg.write(SEG1::CHEZ::LDR_DAC_DRIVE_LVL_LO,
      SEG1::CHEZ::LDR_DAC_DRIVE_LVL_LO_VAL_WE |
      ((encodeDAC(value, SEG1::CHEZ::LDR_DAC_DRIVE_LVL_LO_VAL_LSB)
       << SEG1::CHEZ::LDR_DAC_DRIVE_LVL_LO_VAL_OFFSET) & SEG1::CHEZ::LDR_DAC_DRIVE_LVL_LO_VAL));
    waitForHwBusy(hwc, statusBusy, AT1x_US_TIMEOUT);
  }
}

void AT1xDcvHwAccess::SetDriveMode(LTXC::Core::HWContext & hwc, AT1x_DIGITAL_DRV_MODE drvMode)
{
  unsigned int regValue(SEG1::CHEZ::LDR_DRIVE_CSR_DRIVE_MODE_WE); // DIGITAL_DRV_MODE_OFF
  switch (drvMode)
  {
    case AT1x_DIGITAL_DRV_MODE_ON:
      regValue |= ((0x1 << SEG1::CHEZ::LDR_DRIVE_CSR_DRIVE_MODE_OFFSET) & SEG1::CHEZ::LDR_DRIVE_CSR_DRIVE_MODE);
      break;
    case AT1x_DIGITAL_DRV_MODE_HIGH:
      regValue |= ((0x2 << SEG1::CHEZ::LDR_DRIVE_CSR_DRIVE_MODE_OFFSET) & SEG1::CHEZ::LDR_DRIVE_CSR_DRIVE_MODE);
      break;
    case AT1x_DIGITAL_DRV_MODE_LOW:
      regValue |= ((0x3 << SEG1::CHEZ::LDR_DRIVE_CSR_DRIVE_MODE_OFFSET) & SEG1::CHEZ::LDR_DRIVE_CSR_DRIVE_MODE);
      break;
    default:
      break;
  }

  Register &reg(hwc.getRegister());
  Resource rsrc(hwc.getResource());

  for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    HWContext::ResourcePusher pushit(hwc,*sItr );
    reg.setResource(hwc.getResource());
    reg.write(SEG1::CHEZ::LDR_DRIVE_CSR, regValue);
  }
}

double AT1xDcvHwAccess::calculateRealResolution(double resolution)
{
  if ((resolution + 1e-12) < AT1x_LO_RES)
    return AT1x_HI_RES;
  else
    return trunc((resolution + 1e-12) / AT1x_LO_RES) * AT1x_LO_RES;
}

unsigned int AT1xDcvHwAccess::calculateCaptureMemorySize(double waveformPeriod, double resolution)
{
  double const actualResolution(calculateRealResolution(resolution));
  unsigned int const memSize(round(waveformPeriod / actualResolution));
  return memSize;
}

void AT1xDcvHwAccess::MeasureWaveform(
  LTXC::Core::HWContext & hwc,
  double riseVol,
  double riseVmid,
  double riseVoh,
  double fallVol,
  double fallVmid,
  double fallVoh,
  double period,
  double resolution,
  double invalidValue,
  int timeout, // in usec
  std::map<int, double> & wfDataMap)
{
  int const realResolution((int) round(calculateRealResolution(resolution) * 1e9));
  int const waveformCount(calculateCaptureMemorySize(period, resolution));
  unsigned int wfCsrRegValue(SEG1::CHEZ::WF_CSR_POST_PROC_WE |
    (1 << SEG1::CHEZ::WF_CSR_POST_PROC_OFFSET) | SEG1::CHEZ::WF_CSR_ARM_WE | SEG1::CHEZ::WF_CSR_ARM);
  // 0 for input event to the segment and 1 for WFMS event number
  unsigned int evMapRegValue((SEG1::CPIN::EVMAP_PTR_WE |
    (((0 << SEG1::CPIN::EVMAP_OUT_OFFSET) & SEG1::CPIN::EVMAP_OUT) |   
    ((1 << SEG1::CPIN::EVMAP_PTR_OFFSET) & SEG1::CPIN::EVMAP_PTR))));
  unsigned int wfPinsRegValue(SEG1::CHEZ::WF_PINS_ENABLE_WE | SEG1::CHEZ::WF_PINS_ENABLE);

  // support TMU_TRIGGER_IMMEDIATE only
  wfCsrRegValue |= SEG1::CHEZ::WF_CSR_SWTRIG;
  // No backplane trigger line (use last line as default
  evMapRegValue |= (SEG1::CPIN::EVMAP_EV_WE | ((7 << SEG1::CPIN::EVMAP_EV_OFFSET) & SEG1::CPIN::EVMAP_EV));  

  unsigned int wfSampleSzRegValue = 0;
  unsigned int wfSampleSkipSzRegValue = 0;

  if (fabs(realResolution - AT1x_HI_RES) > 1e-16) {
    // 20ns resolution
    unsigned int skipSamples(static_cast<unsigned int>(static_cast<int>(round(realResolution / AT1x_LO_RES))) - 1);
    wfSampleSzRegValue = SEG1::CHEZ::WF_SAMP_SZ_VAL_WE |
      ((waveformCount << SEG1::CHEZ::WF_SAMP_SZ_VAL_OFFSET) & SEG1::CHEZ::WF_SAMP_SZ_VAL);
    wfSampleSkipSzRegValue = SEG1::CHEZ::WF_SAMP_SKIP_SZ_VAL_WE |
      ((skipSamples << SEG1::CHEZ::WF_SAMP_SKIP_SZ_VAL_OFFSET) & SEG1::CHEZ::WF_SAMP_SKIP_SZ_VAL);
    wfCsrRegValue |= SEG1::CHEZ::WF_CSR_EQ_TIME_SAMPLING_WE | (0 << SEG1::CHEZ::WF_CSR_EQ_TIME_SAMPLING_OFFSET);
  } else {
    wfSampleSzRegValue = SEG1::CHEZ::WF_SAMP_SZ_VAL_WE |
      (((waveformCount / 20) << SEG1::CHEZ::WF_SAMP_SZ_VAL_OFFSET) & SEG1::CHEZ::WF_SAMP_SZ_VAL);
    wfSampleSkipSzRegValue = SEG1::CHEZ::WF_SAMP_SKIP_SZ_VAL_WE |
      ((0 << SEG1::CHEZ::WF_SAMP_SKIP_SZ_VAL_OFFSET) & SEG1::CHEZ::WF_SAMP_SKIP_SZ_VAL);
    wfCsrRegValue |= SEG1::CHEZ::WF_CSR_EQ_TIME_SAMPLING_WE | (1 << SEG1::CHEZ::WF_CSR_EQ_TIME_SAMPLING_OFFSET);
  }

  // Don't change arbitrary the values of WF_POST_PROC_SAMP_SZ and WF_LEVEL_DETECT_SAMP_SZ registers.
  // These values affect fpga post processing algorithm and were carefully chosen in the discussion with
  // Ben Brown, Howard Maassen, and David McConnell.
  unsigned int numPostProcessSamples((realResolution < AT1x_LO_RES) ? 10 : 3);

  // support REPETITVIE only
  unsigned int const wfPostProcSampSzRegValue(SEG1::CHEZ::WF_POST_PROC_SAMP_SZ_VAL_WE |
    (((waveformCount + numPostProcessSamples + 1) << SEG1::CHEZ::WF_POST_PROC_SAMP_SZ_VAL_OFFSET) & SEG1::CHEZ::WF_POST_PROC_SAMP_SZ_VAL));

  unsigned int const wfDetectSampSzRegValue(SEG1::CHEZ::WF_LEVEL_DETECT_SAMP_SZ_VAL_WE |
    (((numPostProcessSamples) << SEG1::CHEZ::WF_LEVEL_DETECT_SAMP_SZ_VAL_OFFSET) & SEG1::CHEZ::WF_LEVEL_DETECT_SAMP_SZ_VAL));


  Register &reg(hwc.getRegister());
  Resource rsrc(hwc.getResource());

  for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    HWContext::ResourcePusher pushit(hwc,*sItr );
    reg.setResource(hwc.getResource());

    // set up waveform

    reg.write(SEG1::CHEZ::WF_RISE_LEVEL_LOW,
      SEG1::CHEZ::WF_RISE_LEVEL_LOW_VAL_WE |
      ((encodeDAC(riseVol, SEG1::CHEZ::WF_RISE_LEVEL_LOW_VAL_LSB) <<
        SEG1::CHEZ::WF_RISE_LEVEL_LOW_VAL_OFFSET) & SEG1::CHEZ::WF_RISE_LEVEL_LOW_VAL));
    reg.write(SEG1::CHEZ::WF_RISE_LEVEL_MID,
      SEG1::CHEZ::WF_RISE_LEVEL_MID_VAL_WE |
      ((encodeDAC(riseVmid, SEG1::CHEZ::WF_RISE_LEVEL_MID_VAL_LSB) <<
        SEG1::CHEZ::WF_RISE_LEVEL_MID_VAL_OFFSET) & SEG1::CHEZ::WF_RISE_LEVEL_MID_VAL));
    reg.write(SEG1::CHEZ::WF_RISE_LEVEL_HIGH,
      SEG1::CHEZ::WF_RISE_LEVEL_HIGH_VAL_WE |
      ((encodeDAC(riseVoh, SEG1::CHEZ::WF_RISE_LEVEL_HIGH_VAL_LSB) <<
        SEG1::CHEZ::WF_RISE_LEVEL_HIGH_VAL_OFFSET) & SEG1::CHEZ::WF_RISE_LEVEL_HIGH_VAL));
    reg.write(SEG1::CHEZ::WF_FALL_LEVEL_LOW,
      SEG1::CHEZ::WF_FALL_LEVEL_LOW_VAL_WE |
      ((encodeDAC(fallVol, SEG1::CHEZ::WF_FALL_LEVEL_LOW_VAL_LSB) <<
        SEG1::CHEZ::WF_FALL_LEVEL_LOW_VAL_OFFSET) & SEG1::CHEZ::WF_FALL_LEVEL_LOW_VAL));
    reg.write(SEG1::CHEZ::WF_FALL_LEVEL_MID,
      SEG1::CHEZ::WF_FALL_LEVEL_MID_VAL_WE |
      ((encodeDAC(fallVmid, SEG1::CHEZ::WF_FALL_LEVEL_MID_VAL_LSB) <<
        SEG1::CHEZ::WF_FALL_LEVEL_MID_VAL_OFFSET) & SEG1::CHEZ::WF_FALL_LEVEL_MID_VAL));
    reg.write(SEG1::CHEZ::WF_FALL_LEVEL_HIGH,
      SEG1::CHEZ::WF_FALL_LEVEL_HIGH_VAL_WE |
      ((encodeDAC(fallVoh, SEG1::CHEZ::WF_FALL_LEVEL_HIGH_VAL_LSB) <<
        SEG1::CHEZ::WF_FALL_LEVEL_HIGH_VAL_OFFSET) & SEG1::CHEZ::WF_FALL_LEVEL_HIGH_VAL));

    // Start waveform
    // support TMU_MEASURE_SE only
    reg.write(SEG1::CHEZ::WF_PINS, SEG1::CHEZ::WF_PINS_DIFFERENTIAL_WE | (0 << SEG1::CHEZ::WF_PINS_DIFFERENTIAL_OFFSET));

    SitelessHwResource sitelessHwResource(sItr->getRegisterBus().getRsrcId());
    reg.setResource(sitelessHwResource);
    reg.write(SEG1::CHEZ::WF_PINS, SEG1::CHEZ::WF_PINS_ENABLE_WE | 0);

    reg.setResource(*sItr);

    reg.write(SEG1::CHEZ::WF_CSR, SEG1::CHEZ::WF_CSR_ABORT);
    reg.write(SEG1::CHEZ::WF_SAMP_SZ, wfSampleSzRegValue);
    reg.write(SEG1::CHEZ::WF_SAMP_SKIP_SZ, wfSampleSkipSzRegValue);
    reg.write(SEG1::CHEZ::WF_POST_PROC_SAMP_SZ, wfPostProcSampSzRegValue);
    reg.write(SEG1::CHEZ::WF_LEVEL_DETECT_SAMP_SZ, wfDetectSampSzRegValue);
    reg.write(SEG1::CHEZ::WF_PINS, wfPinsRegValue);
    reg.write(SEG1::CPIN::EVMAP, evMapRegValue);
    reg.write(SEG1::CHEZ::WF_CSR, wfCsrRegValue);

    Core::HwStatus::TagPtr tag(reg.getTag(0));
    tag->append(Core::HwStatus::Event(reg.getStatusItem("WFMS_BUSY"), Core::HwStatus::IsClear), timeout);   // wait in us
    hwc.usDelay() |= tag.get();
  }
  // Wait for measurement done or all segment timeout to expired
  hwc.usDelay().wait();

  // Read measure waveform

  // get max count
  int maxSampleCount(0);
  for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
      // Push resource into the hardware context for access.Node
      Core::HWContext::ResourcePusher slotPush(hwc, *rItr);
      reg.setResource(hwc.getResource());
      int const sampleCount((reg.read(SEG1::CHEZ::WF_SAMP_CNT) & SEG1::CHEZ::WF_SAMP_CNT_VAL) >> SEG1::CHEZ::WF_SAMP_CNT_VAL_OFFSET);
      if (sampleCount > maxSampleCount)
        maxSampleCount = sampleCount;
    }
  }

  for (SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    int const slot(sItr.getSlotId());
    int numOfChans((*sItr).getNumResourceItems());
  
    std::vector<int> samples;
    samples.resize(maxSampleCount * numOfChans);
    ArrayOfInt dmaBuffer(samples.data(), samples.size(), false);

    SitelessHwResource sitelessHwResource(sItr->getRegisterBus().getRsrcId());
    reg.setResource(sitelessHwResource);
    reg.write(SEG1::CHEZ::WF_SAMP_MEM_DMA_CHANS, SEG1::CHEZ::WF_SAMP_MEM_DMA_CHANS_ENABLE_WE | 0);
    reg.setResource(*sItr);
    reg.write(SEG1::CHEZ::WF_SAMP_MEM_DMA_CHANS,
      SEG1::CHEZ::WF_SAMP_MEM_DMA_CHANS_ENABLE_WE | SEG1::CHEZ::WF_SAMP_MEM_DMA_CHANS_ENABLE);

    reg.setRegisterBus(sItr->getRegisterBus());   // set first resource of the segment
    reg.write(SEG1::CHEZ::WF_SAMP_MEM_DMA_STADR,
              SEG1::CHEZ::WF_SAMP_MEM_DMA_STADR_VAL_WE |
              ((0 << SEG1::CHEZ::WF_SAMP_MEM_DMA_STADR_VAL_OFFSET) & SEG1::CHEZ::WF_SAMP_MEM_DMA_STADR_VAL));
    reg.write(SEG1::CHEZ::WF_SAMP_MEM_DMA_RDSIZE,
              SEG1::CHEZ::WF_SAMP_MEM_DMA_RDSIZE_VAL_WE |
              ((maxSampleCount << SEG1::CHEZ::WF_SAMP_MEM_DMA_RDSIZE_VAL_OFFSET) & SEG1::CHEZ::WF_SAMP_MEM_DMA_RDSIZE_VAL));
    
    // loop to recover from dma interrupt
    long long TryLimit = 3;
    for (int tryCount(TryLimit); tryCount > 0; ) {
        try {
            reg.setRegisterBus(sItr->getRegisterBus());   // set first resource of the segment
            
            reg.write(SEG1::CHEZ::WF_SAMP_MEM_DMA_P, 0);

            reg.dmaRead(SEG1::CHEZ::WF_SAMP_MEM_DMA, dmaBuffer);
            tryCount = 0; // Good dma, terminate try loop.
        }
        catch (LTXC::Cosmos::DmaInterrupt &err) {
            if (--tryCount <= 0) {
                err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                throw err;
            }
        }
        Cosmos::BaseException::clearException();
    }


    int chanIdx(0);
    for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr, ++chanIdx) {
      int const chan(rItr.getInstrRelativeId());
      Core::HWContext::ResourcePusher rsrcPush(hwc, *rItr);
      reg.setResource(hwc.getResource());

      int actualSampleCount = (reg.read(SEG1::CHEZ::WF_SAMP_CNT) & SEG1::CHEZ::WF_SAMP_CNT_VAL) >> SEG1::CHEZ::WF_SAMP_CNT_VAL_OFFSET;

      const int* perChanSamples = samples.data() + chanIdx * maxSampleCount;

      if (perChanSamples == 0) {
        wfDataMap[chan] = invalidValue;
      } else {
        bool samplesAreSaturated = false;
        int sampleNo(0);
        double measSum(0.0);
        for (; sampleNo < actualSampleCount; ++sampleNo) {
          int const & meas(perChanSamples[sampleNo]);
          measSum += decodeADC(meas,
            SEG1::CHEZ::WF_SAMP_MEM_DMA_VAL,
            SEG1::CHEZ::WF_SAMP_MEM_DMA_VAL_OFFSET,
            SEG1::CHEZ::WF_SAMP_MEM_DMA_VAL_LSB);

          if (meas & SEG1::CHEZ::WF_SAMP_MEM_DMA_UNF_OVF) {
            samplesAreSaturated = true;
          }
        }
        wfDataMap[chan] = measSum / actualSampleCount;

        if (samplesAreSaturated) {
          std::stringstream s;
          s << "Warning: AT1x: some of waveform samples on slot " << slot
            << " chan " << chan
            << " is saturated." << std::endl;
          std::cout << s.str();
        }
      }
    }
  }
}
