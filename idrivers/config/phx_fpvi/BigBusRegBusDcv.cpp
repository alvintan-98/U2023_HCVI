/*************************************************************************\
* (c) Copyright 2022-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include <unordered_map>
#include "BigBusRegBusDcv.h"
#include "cosmlib/time/MicroSecDelay.h"
#include "testerbus/resource/ResourceManager.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "XDB/Xseries/derived/registers/QFVI.h"
#include "XDB/Phoenix/derived/registers/PHX_FPVI.h"

#define FPVI_DEBUG 0

using namespace LTXC;
using namespace LTXC::PHX_FPVI::SEG1;
using namespace LTXC::XSeries_QFVI::BIG::QFVI;
using LTXC::PHX_FPVI::BigBusRegisterBus;

namespace{
  const int CH1_CH5_KEYOFFSET=0x1000;
  const int CH2_CH6_KEYOFFSET=0x2000;
  const int CH3_CH7_KEYOFFSET=0x3000;
  const int CH4_CH8_KEYOFFSET=0x4000;
}

BigBusRegisterBus::BigBusRegisterBus(Core::RegisterBus &segBus) :
  seg1Bus(segBus)
{
}

void BigBusRegisterBus::initBigBus2SegBusMap()
{
  // Fill in the BigBusToSegBus translation table
  unsigned int uResIds = seg1Bus.getBaseMask().first();
  // TODO: Verify accessing outside of index throws error
  Core::ResourceManager &rsrcMgr = Core::ResourceManager::Reference();
  segBusFuncByBigBusFunc.emplace( QFVI_BDID,      SegBusInfo(FPVI::STATUS,  rsrcMgr.getResourceItem(uResIds)) ); // Not equivalent registers
  segBusFuncByBigBusFunc.emplace( QFVI_BDEEPROM,  SegBusInfo(FPVI::FPGA_REV,rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_BRD_CSR,   SegBusInfo(FPVI::BRD_CSR, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_BRD_CSR_A, SegBusInfo(FPVI::BRD_CSR, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CH_CSR_L,                    SegBusInfo(FPVI::CH_CSR, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CH_CSR_L+CH1_CH5_KEYOFFSET,  SegBusInfo(FPVI::CH_CSR, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CH_CSR_L+CH2_CH6_KEYOFFSET,  SegBusInfo(FPVI::CH_CSR, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CH_CSR_L+CH3_CH7_KEYOFFSET,  SegBusInfo(FPVI::CH_CSR, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CH_CSR_L+CH4_CH8_KEYOFFSET,  SegBusInfo(FPVI::CH_CSR, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CH_CSR_H,                    SegBusInfo(FPVI::CH_CSR, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CH_CSR_H+CH1_CH5_KEYOFFSET,  SegBusInfo(FPVI::CH_CSR, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CH_CSR_H+CH2_CH6_KEYOFFSET,  SegBusInfo(FPVI::CH_CSR, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CH_CSR_H+CH3_CH7_KEYOFFSET,  SegBusInfo(FPVI::CH_CSR, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CH_CSR_H+CH4_CH8_KEYOFFSET,  SegBusInfo(FPVI::CH_CSR, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_ON,                     SegBusInfo(FPVI::GATE_ON, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_ON+CH1_CH5_KEYOFFSET,   SegBusInfo(FPVI::GATE_ON, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_ON+CH2_CH6_KEYOFFSET,   SegBusInfo(FPVI::GATE_ON, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_ON+CH3_CH7_KEYOFFSET,   SegBusInfo(FPVI::GATE_ON, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_ON+CH4_CH8_KEYOFFSET,   SegBusInfo(FPVI::GATE_ON, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_ON_A,                   SegBusInfo(FPVI::GATE_ON, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_ON_A+CH1_CH5_KEYOFFSET, SegBusInfo(FPVI::GATE_ON, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_ON_A+CH2_CH6_KEYOFFSET, SegBusInfo(FPVI::GATE_ON, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_ON_A+CH3_CH7_KEYOFFSET, SegBusInfo(FPVI::GATE_ON, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_ON_A+CH4_CH8_KEYOFFSET, SegBusInfo(FPVI::GATE_ON, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_RAIL_MISC_1, SegBusInfo(FPVI::RAIL_MISC, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_RAIL_MISC_2, SegBusInfo(FPVI::RAIL_MISC, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_RAIL_MISC_3, SegBusInfo(FPVI::RAIL_MISC, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_RAIL_MISC_4, SegBusInfo(FPVI::RAIL_MISC, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_RDAC_DATA_1, SegBusInfo(FPVI::RDAC_DATA, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_RDAC_DATA_2, SegBusInfo(FPVI::RDAC_DATA, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_RDAC_DATA_3, SegBusInfo(FPVI::RDAC_DATA, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_RDAC_DATA_4, SegBusInfo(FPVI::RDAC_DATA, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_RLY_I_SHARE_ERR, SegBusInfo(FPVI::RLY_I_SHARE_ERR, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_SHADOW_REG,      SegBusInfo(FPVI::SHADOW_REG, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_RLY_1,           SegBusInfo(FPVI::RLY, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_RLY_2,           SegBusInfo(FPVI::RLY, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_RLY_3,           SegBusInfo(FPVI::RLY, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_RLY_4,           SegBusInfo(FPVI::RLY, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_RLY_5,           SegBusInfo(FPVI::RLY, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_RLY_6,           SegBusInfo(FPVI::RLY, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_RLY_7,           SegBusInfo(FPVI::RLY, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_RLY_8,           SegBusInfo(FPVI::RLY, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_RLY_I_SHARE_L,       SegBusInfo(FPVI::RLY_I_SHARE, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_RLY_I_SHARE_H,       SegBusInfo(FPVI::RLY_I_SHARE, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_RLY_FORCE_CAL_L_DLY, SegBusInfo(FPVI::RLY_LFC_DLY, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_SHADOW_1,  SegBusInfo(FPVI::MSMPL_REQ, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_SHADOW_2,  SegBusInfo(FPVI::MSMPL_REQ, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_SHADOW_3,  SegBusInfo(FPVI::MSMPL_REQ, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_SHADOW_4,  SegBusInfo(FPVI::MSMPL_REQ, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_SHADOW_5,  SegBusInfo(FPVI::MSMPL_REQ, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_SHADOW_6,  SegBusInfo(FPVI::MSMPL_REQ, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_SHADOW_7,  SegBusInfo(FPVI::MSMPL_REQ, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_SHADOW_8,  SegBusInfo(FPVI::MSMPL_REQ, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_SMPL_CNT_1, SegBusInfo(FPVI::FIFO_SMPL_CNT, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_SMPL_CNT_2, SegBusInfo(FPVI::FIFO_SMPL_CNT, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_SMPL_CNT_3, SegBusInfo(FPVI::FIFO_SMPL_CNT, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_SMPL_CNT_4, SegBusInfo(FPVI::FIFO_SMPL_CNT, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_SMPL_CNT_5, SegBusInfo(FPVI::FIFO_SMPL_CNT, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_SMPL_CNT_6, SegBusInfo(FPVI::FIFO_SMPL_CNT, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_SMPL_CNT_7, SegBusInfo(FPVI::FIFO_SMPL_CNT, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_SMPL_CNT_8, SegBusInfo(FPVI::FIFO_SMPL_CNT, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_1, SegBusInfo(FPVI::FIFO_RD_DATA, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_2, SegBusInfo(FPVI::FIFO_RD_DATA, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_3, SegBusInfo(FPVI::FIFO_RD_DATA, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_4, SegBusInfo(FPVI::FIFO_RD_DATA, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_5, SegBusInfo(FPVI::FIFO_RD_DATA, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_6, SegBusInfo(FPVI::FIFO_RD_DATA, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_7, SegBusInfo(FPVI::FIFO_RD_DATA, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_8, SegBusInfo(FPVI::FIFO_RD_DATA, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_STAT_41,                   SegBusInfo(FPVI::FIFO_STAT, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_STAT_41+CH1_CH5_KEYOFFSET, SegBusInfo(FPVI::FIFO_STAT, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_STAT_41+CH2_CH6_KEYOFFSET, SegBusInfo(FPVI::FIFO_STAT, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_STAT_41+CH3_CH7_KEYOFFSET, SegBusInfo(FPVI::FIFO_STAT, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_STAT_41+CH4_CH8_KEYOFFSET, SegBusInfo(FPVI::FIFO_STAT, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_STAT_85,                   SegBusInfo(FPVI::FIFO_STAT, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_STAT_85+CH1_CH5_KEYOFFSET, SegBusInfo(FPVI::FIFO_STAT, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_STAT_85+CH2_CH6_KEYOFFSET, SegBusInfo(FPVI::FIFO_STAT, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_STAT_85+CH3_CH7_KEYOFFSET, SegBusInfo(FPVI::FIFO_STAT, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_STAT_85+CH4_CH8_KEYOFFSET, SegBusInfo(FPVI::FIFO_STAT, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MEAS_STAT,    SegBusInfo(FPVI::MEAS_STAT, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MEAS_GATE_1,  SegBusInfo(FPVI::MEAS_GATE, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MEAS_GATE_2,  SegBusInfo(FPVI::MEAS_GATE, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MEAS_GATE_3,  SegBusInfo(FPVI::MEAS_GATE, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MEAS_GATE_4,  SegBusInfo(FPVI::MEAS_GATE, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MEAS_GATE_5,  SegBusInfo(FPVI::MEAS_GATE, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MEAS_GATE_6,  SegBusInfo(FPVI::MEAS_GATE, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MEAS_GATE_7,  SegBusInfo(FPVI::MEAS_GATE, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MEAS_GATE_8,  SegBusInfo(FPVI::MEAS_GATE, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_TIME_LO_1, SegBusInfo(FPVI::GATE_TIME, rsrcMgr.getResourceItem(uResIds  )) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_TIME_LO_2, SegBusInfo(FPVI::GATE_TIME, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_TIME_LO_3, SegBusInfo(FPVI::GATE_TIME, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_TIME_LO_4, SegBusInfo(FPVI::GATE_TIME, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_TIME_LO_5, SegBusInfo(FPVI::GATE_TIME, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_TIME_LO_6, SegBusInfo(FPVI::GATE_TIME, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_TIME_LO_7, SegBusInfo(FPVI::GATE_TIME, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_TIME_LO_8, SegBusInfo(FPVI::GATE_TIME, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_TIME_HI_1, SegBusInfo(FPVI::GATE_TIME, rsrcMgr.getResourceItem(uResIds  )) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_TIME_HI_2, SegBusInfo(FPVI::GATE_TIME, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_TIME_HI_3, SegBusInfo(FPVI::GATE_TIME, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_TIME_HI_4, SegBusInfo(FPVI::GATE_TIME, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_TIME_HI_5, SegBusInfo(FPVI::GATE_TIME, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_TIME_HI_6, SegBusInfo(FPVI::GATE_TIME, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_TIME_HI_7, SegBusInfo(FPVI::GATE_TIME, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_TIME_HI_8, SegBusInfo(FPVI::GATE_TIME, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_WR_DATA_1, SegBusInfo(FPVI::FIFO_WR_DATA, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_WR_DATA_2, SegBusInfo(FPVI::FIFO_WR_DATA, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_WR_DATA_3, SegBusInfo(FPVI::FIFO_WR_DATA, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_WR_DATA_4, SegBusInfo(FPVI::FIFO_WR_DATA, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_WR_DATA_5, SegBusInfo(FPVI::FIFO_WR_DATA, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_WR_DATA_6, SegBusInfo(FPVI::FIFO_WR_DATA, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_WR_DATA_7, SegBusInfo(FPVI::FIFO_WR_DATA, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_WR_DATA_8, SegBusInfo(FPVI::FIFO_WR_DATA, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CHAN_RW_STAT_1, SegBusInfo(FPVI::CHAN_RW_STAT, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CHAN_RW_STAT_2, SegBusInfo(FPVI::CHAN_RW_STAT, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CHAN_RW_STAT_3, SegBusInfo(FPVI::CHAN_RW_STAT, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CHAN_RW_STAT_4, SegBusInfo(FPVI::CHAN_RW_STAT, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CHAN_RW_STAT_5, SegBusInfo(FPVI::CHAN_RW_STAT, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CHAN_RW_STAT_6, SegBusInfo(FPVI::CHAN_RW_STAT, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CHAN_RW_STAT_7, SegBusInfo(FPVI::CHAN_RW_STAT, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CHAN_RW_STAT_8, SegBusInfo(FPVI::CHAN_RW_STAT, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_RLY_LF_CAL_DELAY, SegBusInfo(FPVI::RLY_LFC_DELAY, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_TEST_REG,         SegBusInfo(FPVI::DBG_TEST_REG, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_ANY_REG,          SegBusInfo(FPVI::DBG_ANY_REG, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_00,     SegBusInfo(FPVI::DEBUG_WR_FRAME, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_01,     SegBusInfo(FPVI::DEBUG_WR_FRAME, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_02,     SegBusInfo(FPVI::DEBUG_RD_FRAME, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_03,     SegBusInfo(FPVI::DEBUG_RD_FRAME, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_10, SegBusInfo(FPVI::DEBUG_WR_FRAME, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_11, SegBusInfo(FPVI::DEBUG_WR_FRAME, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_12, SegBusInfo(FPVI::DEBUG_RD_FRAME, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_13, SegBusInfo(FPVI::DEBUG_RD_FRAME, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_20, SegBusInfo(FPVI::DEBUG_WR_FRAME, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_21, SegBusInfo(FPVI::DEBUG_WR_FRAME, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_22, SegBusInfo(FPVI::DEBUG_RD_FRAME, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_23, SegBusInfo(FPVI::DEBUG_RD_FRAME, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_30, SegBusInfo(FPVI::DEBUG_WR_FRAME, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_31, SegBusInfo(FPVI::DEBUG_WR_FRAME, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_32, SegBusInfo(FPVI::DEBUG_RD_FRAME, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_33, SegBusInfo(FPVI::DEBUG_RD_FRAME, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_40, SegBusInfo(FPVI::DEBUG_WR_FRAME, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_41, SegBusInfo(FPVI::DEBUG_WR_FRAME, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_42, SegBusInfo(FPVI::DEBUG_RD_FRAME, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_43, SegBusInfo(FPVI::DEBUG_RD_FRAME, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_50, SegBusInfo(FPVI::DEBUG_WR_FRAME, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_51, SegBusInfo(FPVI::DEBUG_WR_FRAME, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_52, SegBusInfo(FPVI::DEBUG_RD_FRAME, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_53, SegBusInfo(FPVI::DEBUG_RD_FRAME, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_60, SegBusInfo(FPVI::DEBUG_WR_FRAME, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_61, SegBusInfo(FPVI::DEBUG_WR_FRAME, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_62, SegBusInfo(FPVI::DEBUG_RD_FRAME, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_63, SegBusInfo(FPVI::DEBUG_RD_FRAME, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_70, SegBusInfo(FPVI::DEBUG_WR_FRAME, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_71, SegBusInfo(FPVI::DEBUG_WR_FRAME, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_72, SegBusInfo(FPVI::DEBUG_RD_FRAME, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_DEBUG_REG_73, SegBusInfo(FPVI::DEBUG_RD_FRAME, rsrcMgr.getResourceItem(uResIds+7)) );

  segBusFuncByBigBusFunc.emplace( QFVI_REV_1, SegBusInfo(FPVI::CH_REV, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_REV_2, SegBusInfo(FPVI::CH_REV, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_REV_3, SegBusInfo(FPVI::CH_REV, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_REV_4, SegBusInfo(FPVI::CH_REV, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_REV_5, SegBusInfo(FPVI::CH_REV, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_REV_6, SegBusInfo(FPVI::CH_REV, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_REV_7, SegBusInfo(FPVI::CH_REV, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_REV_8, SegBusInfo(FPVI::CH_REV, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CSR1_1, SegBusInfo(FPVI::CH_CSR1, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CSR1_2, SegBusInfo(FPVI::CH_CSR1, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CSR1_3, SegBusInfo(FPVI::CH_CSR1, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CSR1_4, SegBusInfo(FPVI::CH_CSR1, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CSR1_5, SegBusInfo(FPVI::CH_CSR1, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CSR1_6, SegBusInfo(FPVI::CH_CSR1, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CSR1_7, SegBusInfo(FPVI::CH_CSR1, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CSR1_8, SegBusInfo(FPVI::CH_CSR1, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CSR2_1, SegBusInfo(FPVI::CH_CSR2, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CSR2_2, SegBusInfo(FPVI::CH_CSR2, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CSR2_3, SegBusInfo(FPVI::CH_CSR2, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CSR2_4, SegBusInfo(FPVI::CH_CSR2, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CSR2_5, SegBusInfo(FPVI::CH_CSR2, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CSR2_6, SegBusInfo(FPVI::CH_CSR2, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CSR2_7, SegBusInfo(FPVI::CH_CSR2, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CSR2_8, SegBusInfo(FPVI::CH_CSR2, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FMODE_1, SegBusInfo(FPVI::CH_FMODE, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FMODE_2, SegBusInfo(FPVI::CH_FMODE, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FMODE_3, SegBusInfo(FPVI::CH_FMODE, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FMODE_4, SegBusInfo(FPVI::CH_FMODE, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FMODE_5, SegBusInfo(FPVI::CH_FMODE, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FMODE_6, SegBusInfo(FPVI::CH_FMODE, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FMODE_7, SegBusInfo(FPVI::CH_FMODE, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FMODE_8, SegBusInfo(FPVI::CH_FMODE, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FDAC_1, SegBusInfo(FPVI::CH_FDAC, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FDAC_2, SegBusInfo(FPVI::CH_FDAC, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FDAC_3, SegBusInfo(FPVI::CH_FDAC, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FDAC_4, SegBusInfo(FPVI::CH_FDAC, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FDAC_5, SegBusInfo(FPVI::CH_FDAC, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FDAC_6, SegBusInfo(FPVI::CH_FDAC, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FDAC_7, SegBusInfo(FPVI::CH_FDAC, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FDAC_8, SegBusInfo(FPVI::CH_FDAC, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GDAC_1, SegBusInfo(FPVI::CH_GDAC, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GDAC_2, SegBusInfo(FPVI::CH_GDAC, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GDAC_3, SegBusInfo(FPVI::CH_GDAC, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GDAC_4, SegBusInfo(FPVI::CH_GDAC, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GDAC_5, SegBusInfo(FPVI::CH_GDAC, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GDAC_6, SegBusInfo(FPVI::CH_GDAC, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GDAC_7, SegBusInfo(FPVI::CH_GDAC, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GDAC_8, SegBusInfo(FPVI::CH_GDAC, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CDAC_1, SegBusInfo(FPVI::CH_CDAC, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CDAC_2, SegBusInfo(FPVI::CH_CDAC, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CDAC_3, SegBusInfo(FPVI::CH_CDAC, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CDAC_4, SegBusInfo(FPVI::CH_CDAC, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CDAC_5, SegBusInfo(FPVI::CH_CDAC, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CDAC_6, SegBusInfo(FPVI::CH_CDAC, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CDAC_7, SegBusInfo(FPVI::CH_CDAC, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_CDAC_8, SegBusInfo(FPVI::CH_CDAC, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MMODE_1, SegBusInfo(FPVI::CH_MMODE, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MMODE_2, SegBusInfo(FPVI::CH_MMODE, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MMODE_3, SegBusInfo(FPVI::CH_MMODE, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MMODE_4, SegBusInfo(FPVI::CH_MMODE, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MMODE_5, SegBusInfo(FPVI::CH_MMODE, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MMODE_6, SegBusInfo(FPVI::CH_MMODE, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MMODE_7, SegBusInfo(FPVI::CH_MMODE, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MMODE_8, SegBusInfo(FPVI::CH_MMODE, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_1, SegBusInfo(FPVI::CH_MSMPL, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_2, SegBusInfo(FPVI::CH_MSMPL, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_3, SegBusInfo(FPVI::CH_MSMPL, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_4, SegBusInfo(FPVI::CH_MSMPL, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_5, SegBusInfo(FPVI::CH_MSMPL, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_6, SegBusInfo(FPVI::CH_MSMPL, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_7, SegBusInfo(FPVI::CH_MSMPL, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_8, SegBusInfo(FPVI::CH_MSMPL, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MDLY_1, SegBusInfo(FPVI::CH_MDLY, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MDLY_2, SegBusInfo(FPVI::CH_MDLY, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MDLY_3, SegBusInfo(FPVI::CH_MDLY, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MDLY_4, SegBusInfo(FPVI::CH_MDLY, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MDLY_5, SegBusInfo(FPVI::CH_MDLY, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MDLY_6, SegBusInfo(FPVI::CH_MDLY, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MDLY_7, SegBusInfo(FPVI::CH_MDLY, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MDLY_8, SegBusInfo(FPVI::CH_MDLY, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_CNT_1, SegBusInfo(FPVI::CH_MSMPL_CNT, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_CNT_2, SegBusInfo(FPVI::CH_MSMPL_CNT, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_CNT_3, SegBusInfo(FPVI::CH_MSMPL_CNT, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_CNT_4, SegBusInfo(FPVI::CH_MSMPL_CNT, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_CNT_5, SegBusInfo(FPVI::CH_MSMPL_CNT, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_CNT_6, SegBusInfo(FPVI::CH_MSMPL_CNT, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_CNT_7, SegBusInfo(FPVI::CH_MSMPL_CNT, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MSMPL_CNT_8, SegBusInfo(FPVI::CH_MSMPL_CNT, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_OFF_1, SegBusInfo(FPVI::CH_GATE_OFF, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_OFF_2, SegBusInfo(FPVI::CH_GATE_OFF, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_OFF_3, SegBusInfo(FPVI::CH_GATE_OFF, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_OFF_4, SegBusInfo(FPVI::CH_GATE_OFF, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_OFF_5, SegBusInfo(FPVI::CH_GATE_OFF, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_OFF_6, SegBusInfo(FPVI::CH_GATE_OFF, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_OFF_7, SegBusInfo(FPVI::CH_GATE_OFF, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_GATE_OFF_8, SegBusInfo(FPVI::CH_GATE_OFF, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_CH_1, SegBusInfo(FPVI::DBG_CH_FIFO, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_CH_2, SegBusInfo(FPVI::DBG_CH_FIFO, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_CH_3, SegBusInfo(FPVI::DBG_CH_FIFO, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_CH_4, SegBusInfo(FPVI::DBG_CH_FIFO, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_CH_5, SegBusInfo(FPVI::DBG_CH_FIFO, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_CH_6, SegBusInfo(FPVI::DBG_CH_FIFO, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_CH_7, SegBusInfo(FPVI::DBG_CH_FIFO, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_FIFO_CH_8, SegBusInfo(FPVI::DBG_CH_FIFO, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MONITOR_1, SegBusInfo(FPVI::CH_MONITOR, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MONITOR_2, SegBusInfo(FPVI::CH_MONITOR, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MONITOR_3, SegBusInfo(FPVI::CH_MONITOR, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MONITOR_4, SegBusInfo(FPVI::CH_MONITOR, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MONITOR_5, SegBusInfo(FPVI::CH_MONITOR, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MONITOR_6, SegBusInfo(FPVI::CH_MONITOR, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MONITOR_7, SegBusInfo(FPVI::CH_MONITOR, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MONITOR_8, SegBusInfo(FPVI::CH_MONITOR, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MISC_1, SegBusInfo(FPVI::CH_MISC, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MISC_2, SegBusInfo(FPVI::CH_MISC, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MISC_3, SegBusInfo(FPVI::CH_MISC, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MISC_4, SegBusInfo(FPVI::CH_MISC, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MISC_5, SegBusInfo(FPVI::CH_MISC, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MISC_6, SegBusInfo(FPVI::CH_MISC, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MISC_7, SegBusInfo(FPVI::CH_MISC, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_MISC_8, SegBusInfo(FPVI::CH_MISC, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_TEST_REG_1, SegBusInfo(FPVI::DBG_CH_TEST_REG, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_TEST_REG_2, SegBusInfo(FPVI::DBG_CH_TEST_REG, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_TEST_REG_3, SegBusInfo(FPVI::DBG_CH_TEST_REG, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_TEST_REG_4, SegBusInfo(FPVI::DBG_CH_TEST_REG, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_TEST_REG_5, SegBusInfo(FPVI::DBG_CH_TEST_REG, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_TEST_REG_6, SegBusInfo(FPVI::DBG_CH_TEST_REG, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_TEST_REG_7, SegBusInfo(FPVI::DBG_CH_TEST_REG, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_TEST_REG_8, SegBusInfo(FPVI::DBG_CH_TEST_REG, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_TDAC_DATA_1, SegBusInfo(FPVI::CH_TDAC_DATA, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_THR_CTRL_1,  SegBusInfo(FPVI::CH_THR_CTRL, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_TDAC_DATA_2, SegBusInfo(FPVI::CH_TDAC_DATA, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_THR_CTRL_2,  SegBusInfo(FPVI::CH_THR_CTRL, rsrcMgr.getResourceItem(uResIds+1)) );
  segBusFuncByBigBusFunc.emplace( QFVI_TDAC_DATA_3, SegBusInfo(FPVI::CH_TDAC_DATA, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_THR_CTRL_3,  SegBusInfo(FPVI::CH_THR_CTRL, rsrcMgr.getResourceItem(uResIds+2)) );
  segBusFuncByBigBusFunc.emplace( QFVI_TDAC_DATA_4, SegBusInfo(FPVI::CH_TDAC_DATA, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_THR_CTRL_4,  SegBusInfo(FPVI::CH_THR_CTRL, rsrcMgr.getResourceItem(uResIds+3)) );
  segBusFuncByBigBusFunc.emplace( QFVI_TDAC_DATA_5, SegBusInfo(FPVI::CH_TDAC_DATA, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_THR_CTRL_5,  SegBusInfo(FPVI::CH_THR_CTRL, rsrcMgr.getResourceItem(uResIds+4)) );
  segBusFuncByBigBusFunc.emplace( QFVI_TDAC_DATA_6, SegBusInfo(FPVI::CH_TDAC_DATA, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_THR_CTRL_6,  SegBusInfo(FPVI::CH_THR_CTRL, rsrcMgr.getResourceItem(uResIds+5)) );
  segBusFuncByBigBusFunc.emplace( QFVI_TDAC_DATA_7, SegBusInfo(FPVI::CH_TDAC_DATA, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_THR_CTRL_7,  SegBusInfo(FPVI::CH_THR_CTRL, rsrcMgr.getResourceItem(uResIds+6)) );
  segBusFuncByBigBusFunc.emplace( QFVI_TDAC_DATA_8, SegBusInfo(FPVI::CH_TDAC_DATA, rsrcMgr.getResourceItem(uResIds+7)) );
  segBusFuncByBigBusFunc.emplace( QFVI_THR_CTRL_8,  SegBusInfo(FPVI::CH_THR_CTRL, rsrcMgr.getResourceItem(uResIds+7)) );
  // Since the QFVI_BSR_CNT_x is missing in stepBus, use dummy DBG_TEST_REG instead.
  segBusFuncByBigBusFunc.emplace( QFVI_BST_CNT_1,   SegBusInfo(FPVI::DBG_TEST_REG, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_BST_CNT_2,   SegBusInfo(FPVI::DBG_TEST_REG, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_BST_CNT_3,   SegBusInfo(FPVI::DBG_TEST_REG, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_BST_CNT_4,   SegBusInfo(FPVI::DBG_TEST_REG, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_BST_CNT_5,   SegBusInfo(FPVI::DBG_TEST_REG, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_BST_CNT_6,   SegBusInfo(FPVI::DBG_TEST_REG, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_BST_CNT_7,   SegBusInfo(FPVI::DBG_TEST_REG, rsrcMgr.getResourceItem(uResIds)) );
  segBusFuncByBigBusFunc.emplace( QFVI_BST_CNT_8,   SegBusInfo(FPVI::DBG_TEST_REG, rsrcMgr.getResourceItem(uResIds)) );
}

BigBusRegisterBus::~BigBusRegisterBus()
{
}

std::string BigBusRegisterBus::getName(bool fullPath) const
{
  return "BigBus";
}

void BigBusRegisterBus::setResource(Core::Resource const &rsrc, Core::Register &reg)
{
  seg1Bus.setResource(rsrc, reg);
#if FPVI_DEBUG
  std::cout << " BigBusRegisterBus::setResource " << rsrc << std::endl;
#endif
}

void BigBusRegisterBus::write(unsigned int bigBusFunc, unsigned int value)
{
  // For multi-channel, CpiRegBus::SegBusRsrcWriter::setResource will call BigBusRegisterBus::write,
  // it should execute write function only.
  if (bigBusFunc == FPVI::RSRC_MSK_P || bigBusFunc == FPVI::RSRC_MSK) {
    seg1Bus.write(bigBusFunc, value);
    return;
  }

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  SegBusInfo segBusInfo = translateToSegBus(bigBusFunc);
  bigBusInfo2SegBusInfo(bigBusFunc, value, segBusInfo);

  // If the stepbus register is missing in segbus and the segbusinfo.rsrc set as "Null". Return directly.
  if(segBusInfo.rsrc.empty()) {
    std::cout << " BigBusRegisterBus::write Error! The segBusInfo.rsrc is empty" << std::endl;
    return;
  }
  seg1Bus.setResource(segBusInfo.rsrc, reg);

  segBusInfo.segBusFunc = segBusInfo.segBusFunc | reg.getRsrcCode();
  if(segBusInfo.segBusFunc == FPVI::BRD_CSR && segBusInfo.segBusRegValue == FPVI::BRD_CSR_SW_RST) {
    //Because BRD_CSR bits are registered as status items, the status poller must be stopped before BRD_CSR_SW_RST is set.
    //Otherwise, the fgpa will enter a bad state and only return 0xdeadbad1.
    seg1Bus.write(CPIN::SBUS_CTL, CPIN::SBUS_CTL_ST_STP | CPIN::SBUS_CTL_ST_STP_WE);
    seg1Bus.read(CPIN::SBUS_CTL);

    seg1Bus.write(segBusInfo.segBusFunc, segBusInfo.segBusRegValue);
    Cosmos::MicroSecDelay::wait(10);

    //BRD_CSR_SW_RST is complete, resume status poller.
    seg1Bus.write(CPIN::SBUS_CTL, CPIN::SBUS_CTL_ST_STP_WE);
    seg1Bus.read(CPIN::SBUS_CTL);
  } else {
    seg1Bus.write(segBusInfo.segBusFunc, segBusInfo.segBusRegValue);
  }
#if FPVI_DEBUG
  std::cout << " BigBusRegisterBus::write"
    << " bigBusFunc 0x" << std::hex << bigBusFunc << ",bigBusRegValue 0x" << value
    << ",segBusFunc 0x" << segBusInfo.segBusFunc  << ",segBusRegValue 0x" << segBusInfo.segBusRegValue 
    << ",segBusInfo.rsrc 0x" << segBusInfo.rsrc << std::dec << std::endl;
#endif
}

// TODO: Once FW support 32-bit valid FIFO_RD_DATA. Rewite by calling Core::DmaAccessBuffer.
void  BigBusRegisterBus::dmaRead(unsigned int bigBusFunc, Cosmos::ArrayOfInt &arr)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  SegBusInfo segBusInfo = translateToSegBus(bigBusFunc);

  // If the stepbus register is missing in segbus and the segbusinfo.rsrc set as "Null". Return directly.
  if(segBusInfo.rsrc.empty()) {
    std::cout << " BigBusRegisterBus::dmaRead Error! The segBusInfo.rsrc is empty" << std::endl;
    return;
  }
  seg1Bus.setResource(segBusInfo.rsrc, reg);

  segBusInfo.segBusFunc = segBusInfo.segBusFunc | reg.getRsrcCode();

  // Since FIFO_RD_DATA is valid on bit[15:0].
  // Therefore, read FIFO_RD_DATA twice time and combine the two 16-bit data into 32-bit.
  unsigned int segBusRegValueRd1(0);
  unsigned int segBusRegValueRd2(0);
  unsigned int bigBusRegValueRd1(0);
  unsigned int bigBusRegValueRd2(0);
  for(int i=0; i<arr.size(); ++i ) {
    segBusRegValueRd1 = seg1Bus.read(segBusInfo.segBusFunc);
    bigBusRegValueRd1 = segBusValue2bigBusValue(bigBusFunc, segBusRegValueRd1);
    segBusRegValueRd2 = seg1Bus.read(segBusInfo.segBusFunc);
    bigBusRegValueRd2 = segBusValue2bigBusValue(bigBusFunc, segBusRegValueRd2);
    arr[i] = (bigBusRegValueRd2 << 16) | bigBusRegValueRd1;
  }
}

unsigned int BigBusRegisterBus::read(unsigned int bigBusFunc)
{
  unsigned int segBusRegValue = 0;
  unsigned int bigBusRegValue = 0;
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  SegBusInfo segBusInfo = translateToSegBus(bigBusFunc);

  // If the stepbus register is missing in segbus and the segbusinfo.rsrc set as "Null". Return directly.
  if(segBusInfo.rsrc.empty()) {
    std::cout << " BigBusRegisterBus::read Error! The segBusInfo.rsrc is empty" << std::endl;
    return 0;
  }
  seg1Bus.setResource(segBusInfo.rsrc, reg);

  segBusInfo.segBusFunc = segBusInfo.segBusFunc | reg.getRsrcCode();
  segBusRegValue = seg1Bus.read(segBusInfo.segBusFunc);
  bigBusRegValue = segBusValue2bigBusValue(bigBusFunc, segBusRegValue);
#if FPVI_DEBUG
  std::cout << " BigBusRegisterBus::read"
    << " bigBusFunc 0x" << std::hex << bigBusFunc << ",bigBusRegValue 0x" << bigBusRegValue
    << ",segBusFunc 0x" << segBusInfo.segBusFunc  << ",segBusRegValue 0x" << segBusRegValue
    << ",segBusInfo.rsrc=" << segBusInfo.rsrc << std::dec << std::endl;
#endif

  return bigBusRegValue;
}

Core::HwStatus::TagPtr BigBusRegisterBus::getTag(unsigned int usDly)
{
#if FPVI_DEBUG
  std::cout << " BigBusRegisterBus::getTag " << usDly << std::endl;
#endif
  return seg1Bus.getTag(usDly);
}

BigBusRegisterBus::SegBusInfo::SegBusInfo(unsigned int segBusFunc, Core::Resource rsrc,
  unsigned int segBusRegValue) :
  segBusFunc(segBusFunc), rsrc(rsrc), segBusRegValue(segBusRegValue)
{
}

BigBusRegisterBus::SegBusInfo BigBusRegisterBus::translateToSegBus(unsigned int bigBusFunc)
{
  // TODO: needs rework to avoid returning local variable
  SegBusInfo emptySegBusInfo = { 0xdeadbad1, Core::ResourceManager::Reference().getNullResourceItem() };

  SegBusFuncByBigBusFunc::iterator itr = segBusFuncByBigBusFunc.find(bigBusFunc);
  if(itr != segBusFuncByBigBusFunc.end())
    return itr->second;

  std::cout << " BigBusRegisterBus::translateToSegBus Error! The bigBusFunc is missing in segbus" << std::endl;
  return emptySegBusInfo;
}

unsigned int BigBusRegisterBus::segBusValue2bigBusValue(unsigned int bigBusFunc, unsigned int segBusRegValue)
{
  unsigned int bigBusRegValue (0);
  switch (bigBusFunc) {
    // BigBus H/L register + SegBus segment-base register
    case QFVI_BRD_CSR:                 //0x009
      // CPLD_IF_BUSY[23:16]
      bigBusRegValue |= (((segBusRegValue & FPVI::BRD_CSR_CPLD_IF_BUSY) >> FPVI::BRD_CSR_CPLD_IF_BUSY_OFFSET) & 0x0F)
        << QFVI_BRD_CSR_CPLD_IF_BUSY_OFFSET;
      // CH_TO[15:8]
      bigBusRegValue |= (((segBusRegValue & FPVI::BRD_CSR_CH_TO) >> FPVI::BRD_CSR_CH_TO_OFFSET) & 0x0F)
        << QFVI_BRD_CSR_CHAN_TIME_OUT_OFFSET;
      // DUT_SITE_ERR[7]
      bigBusRegValue |= ((segBusRegValue & FPVI::BRD_CSR_LB_PRESENT_ERR) >> FPVI::BRD_CSR_LB_PRESENT_ERR_OFFSET)
        << QFVI_BRD_CSR_DUT_SITE_ERR_OFFSET;
      // DUT_SITE_ON[6]
      bigBusRegValue |= ((segBusRegValue & FPVI::BRD_CSR_LB_PRESENT) >> FPVI::BRD_CSR_LB_PRESENT_OFFSET)
        << QFVI_BRD_CSR_DUT_SITE_ON_OFFSET;
      // CABLE_ERROR[5]
      bigBusRegValue |= ((segBusRegValue & FPVI::BRD_CSR_CABLE_ERR) >> FPVI::BRD_CSR_CABLE_ERR_OFFSET)
        << QFVI_BRD_CSR_CABLE_ERR_OFFSET;
      // CABLE_CHECK[4]
      bigBusRegValue |= ((segBusRegValue & FPVI::BRD_CSR_CABLE_CHECK) >> FPVI::BRD_CSR_CABLE_CHECK_OFFSET)
        << QFVI_BRD_CSR_CABLE_CHECK_OFFSET;
      // PS_FAN_ERR[3]
      bigBusRegValue |= ((segBusRegValue & FPVI::BRD_CSR_PS_FAN_ERR) >> FPVI::BRD_CSR_PS_FAN_ERR_OFFSET)
        << QFVI_BRD_CSR_PS_FAN_ERR_OFFSET;
      // PS_FAN_CHECK[2]
      bigBusRegValue |= ((segBusRegValue & FPVI::BRD_CSR_PS_FAN_CHECK) >> FPVI::BRD_CSR_PS_FAN_CHECK_OFFSET)
        << QFVI_BRD_CSR_PS_FAN_CHECK_OFFSET;
      // TO[1]
      bigBusRegValue |= ((segBusRegValue & FPVI::BRD_CSR_TO) >> FPVI::BRD_CSR_TO_OFFSET)
        << QFVI_BRD_CSR_TO_OFFSET;
      // SW_RST[0]
      bigBusRegValue |= ((segBusRegValue & FPVI::BRD_CSR_SW_RST) >> FPVI::BRD_CSR_SW_RST_OFFSET)
        << QFVI_BRD_CSR_R0_OFFSET;
      break;
    case QFVI_BRD_CSR_A:               //0x109
      // CPLD_IF_BUSY[15:12]
      bigBusRegValue |= ((((segBusRegValue & FPVI::BRD_CSR_CPLD_IF_BUSY) >> FPVI::BRD_CSR_CPLD_IF_BUSY_OFFSET) & 0xF0) >> 4)
        << QFVI_BRD_CSR_A_CPLD_IF_BUSY_OFFSET;
      // CH_TO[11:8]
      bigBusRegValue |= ((((segBusRegValue & FPVI::BRD_CSR_CH_TO) >> FPVI::BRD_CSR_CH_TO_OFFSET) & 0xF0) >> 4)
        << QFVI_BRD_CSR_A_CHAN_TIME_OUT_OFFSET;
      // BRD_CSR[7:0]
      bigBusRegValue |= (segBusRegValue & QFVI_BRD_CSR_A_BRD_CSR) << QFVI_BRD_CSR_A_BRD_CSR_OFFSET;
      break;
    // FPVI::FPGA_REV use [23:0] to present FPGA revision information.
    // Use FPVI::FPGA_REV LSB-8bit to set QFVI_BDEEPROM_FPGA_REV.
    case QFVI_BDEEPROM:                //0x001
      // FPGA_Rev
      bigBusRegValue |= ((segBusRegValue & FPVI::FPGA_REV_REV) >> FPVI::FPGA_REV_REV_OFFSET)
        << QFVI_BDEEPROM_FPGA_REV_OFFSET;
      break;
    case QFVI_RLY_I_SHARE_L:           //0x05E
      //[15:12] Reserved
      //[11]CH2MSTR_WE
      bigBusRegValue |= ((segBusRegValue & FPVI::RLY_I_SHARE_CH2MSTR_WE) >> FPVI::RLY_I_SHARE_CH2MSTR_WE_OFFSET)
        << QFVI_RLY_I_SHARE_L_CH2MSTR_WE_OFFSET;
      //[10:8]CH2MSTR
      bigBusRegValue |= ((segBusRegValue & FPVI::RLY_I_SHARE_CH2MSTR) >> FPVI::RLY_I_SHARE_CH2MSTR_OFFSET)
        << QFVI_RLY_I_SHARE_L_CH2MSTR_OFFSET;
      //[7]CH3MSTR_WE
      bigBusRegValue |= ((segBusRegValue & FPVI::RLY_I_SHARE_CH3MSTR_WE) >> FPVI::RLY_I_SHARE_CH3MSTR_WE_OFFSET)
        << QFVI_RLY_I_SHARE_L_CH3MSTR_WE_OFFSET;
      //[6:4]CH3MSTR
      bigBusRegValue |= ((segBusRegValue & FPVI::RLY_I_SHARE_CH3MSTR) >> FPVI::RLY_I_SHARE_CH3MSTR_OFFSET)
        << QFVI_RLY_I_SHARE_L_CH3MSTR_OFFSET;
      //[3]CH4MSTR_WE
      bigBusRegValue |= ((segBusRegValue & FPVI::RLY_I_SHARE_CH4MSTR_WE) >> FPVI::RLY_I_SHARE_CH4MSTR_WE_OFFSET)
        << QFVI_RLY_I_SHARE_L_CH4MSTR_WE_OFFSET;
      //[2:0]CH4MSTR
      bigBusRegValue |= ((segBusRegValue & FPVI::RLY_I_SHARE_CH4MSTR) >> FPVI::RLY_I_SHARE_CH4MSTR_OFFSET)
        << QFVI_RLY_I_SHARE_L_CH4MSTR_OFFSET;
      break;
    case QFVI_RLY_I_SHARE_H:           //0x15E
      //[15]CH5MSTR_WE
      bigBusRegValue |= ((segBusRegValue & FPVI::RLY_I_SHARE_CH5MSTR_WE) >> FPVI::RLY_I_SHARE_CH5MSTR_WE_OFFSET)
        << QFVI_RLY_I_SHARE_H_CH5MSTR_WE_OFFSET;
      //[14:12]CH5MSTR
      bigBusRegValue |= ((segBusRegValue & FPVI::RLY_I_SHARE_CH5MSTR) >> FPVI::RLY_I_SHARE_CH5MSTR_OFFSET)
        << QFVI_RLY_I_SHARE_H_CH5MSTR_OFFSET;
      //[11]CH6MSTR_WE
      bigBusRegValue |= ((segBusRegValue & FPVI::RLY_I_SHARE_CH6MSTR_WE) >> FPVI::RLY_I_SHARE_CH6MSTR_WE_OFFSET)
        << QFVI_RLY_I_SHARE_H_CH6MSTR_WE_OFFSET;
      //[10:8]CH6MSTR
      bigBusRegValue |= ((segBusRegValue & FPVI::RLY_I_SHARE_CH6MSTR) >> FPVI::RLY_I_SHARE_CH6MSTR_OFFSET)
        << QFVI_RLY_I_SHARE_H_CH6MSTR_OFFSET;
      //[7]CH7MSTR_WE
      bigBusRegValue |= ((segBusRegValue & FPVI::RLY_I_SHARE_CH7MSTR_WE) >> FPVI::RLY_I_SHARE_CH7MSTR_WE_OFFSET)
        << QFVI_RLY_I_SHARE_H_CH7MSTR_WE_OFFSET;
      //[6:4]CH7MSTR
      bigBusRegValue |= ((segBusRegValue & FPVI::RLY_I_SHARE_CH7MSTR) >> FPVI::RLY_I_SHARE_CH7MSTR_OFFSET)
        << QFVI_RLY_I_SHARE_H_CH7MSTR_OFFSET;
      //[3]CH8MSTR_WE
      bigBusRegValue |= ((segBusRegValue & FPVI::RLY_I_SHARE_CH8MSTR_WE) >> FPVI::RLY_I_SHARE_CH8MSTR_WE_OFFSET)
        << QFVI_RLY_I_SHARE_H_CH8MSTR_WE_OFFSET;
      //[2:0]CH8MSTR
      bigBusRegValue |= ((segBusRegValue & FPVI::RLY_I_SHARE_CH8MSTR) >> FPVI::RLY_I_SHARE_CH8MSTR_OFFSET)
        << QFVI_RLY_I_SHARE_H_CH8MSTR_OFFSET;
      break;
    case QFVI_RLY_FORCE_CAL_L_DLY:     //0x05F
      //[15:8]Reserved
      //[7:4]WCS5: Mapping to FPVI::RLY_LFC_DLY[11:8]
      bigBusRegValue |= ((segBusRegValue & 0x0f00) >> FPVI::RLY_LFC_DLY_RLY_LFC_DLY_ST_OFFSET)
        << QFVI_RLY_FORCE_CAL_L_DLY_WCS5_OFFSET;
      //[3]W4: Mapping to FPVI::RLY_LFC_DLY_RLY_LFC_DLY_EN[3]
      bigBusRegValue |= (segBusRegValue & QFVI_RLY_FORCE_CAL_L_DLY_W4);
      //[2]W3: Mapping to FPVI::RLY_LFC_DLY_RLY_LFC_DLY_EN[2]
      bigBusRegValue |= (segBusRegValue & QFVI_RLY_FORCE_CAL_L_DLY_W3);
      //[1]W2: Mapping to FPVI::RLY_LFC_DLY_RLY_LFC_DLY_EN[2]
      bigBusRegValue |= (segBusRegValue & QFVI_RLY_FORCE_CAL_L_DLY_W2);
      //[0]W1: Mapping to FPVI::RLY_LFC_DLY_RLY_LFC_DLY_EN[0]
      bigBusRegValue |= (segBusRegValue & QFVI_RLY_FORCE_CAL_L_DLY_W1);
      break;
    case QFVI_CSR2_1:                  //0x012
    case QFVI_CSR2_2:                  //0x022
    case QFVI_CSR2_3:                  //0x032
    case QFVI_CSR2_4:                  //0x042
    case QFVI_CSR2_5:                  //0x112
    case QFVI_CSR2_6:                  //0x122
    case QFVI_CSR2_7:                  //0x132
    case QFVI_CSR2_8:                  //0x142
      // For simulation, set QFVI_CSR2_x.OM=0 as default to present the measure data is close to 0V.
      if (Core::TesterBusIf().isSimMode())
        bigBusRegValue = segBusRegValue & (~FPVI::CH_CSR2_OM);
      else
        bigBusRegValue = segBusRegValue;
      break;
    // BigBus single-resource registir + Bit field matching: No need for translation.
    case QFVI_RAIL_MISC_1:             //0x050
    case QFVI_RAIL_MISC_2:             //0x051
    case QFVI_RAIL_MISC_3:             //0x052
    case QFVI_RAIL_MISC_4:             //0x053
    case QFVI_RDAC_DATA_1:             //0x054
    case QFVI_RDAC_DATA_2:             //0x055
    case QFVI_RDAC_DATA_3:             //0x056
    case QFVI_RDAC_DATA_4:             //0x057
    case QFVI_RLY_1:                   //0x05A
    case QFVI_RLY_2:                   //0x05B
    case QFVI_RLY_3:                   //0x05C
    case QFVI_RLY_4:                   //0x05D
    case QFVI_RLY_5:                   //0x15A
    case QFVI_RLY_6:                   //0x15B
    case QFVI_RLY_7:                   //0x15C
    case QFVI_RLY_8:                   //0x15D
    case QFVI_MSMPL_SHADOW_1:          //0x060
    case QFVI_MSMPL_SHADOW_2:          //0x061
    case QFVI_MSMPL_SHADOW_3:          //0x062
    case QFVI_MSMPL_SHADOW_4:          //0x063
    case QFVI_MSMPL_SHADOW_5:          //0x160
    case QFVI_MSMPL_SHADOW_6:          //0x161
    case QFVI_MSMPL_SHADOW_7:          //0x162
    case QFVI_MSMPL_SHADOW_8:          //0x163
    case QFVI_FIFO_SMPL_CNT_1:         //0x064
    case QFVI_FIFO_SMPL_CNT_2:         //0x065
    case QFVI_FIFO_SMPL_CNT_3:         //0x066
    case QFVI_FIFO_SMPL_CNT_4:         //0x067
    case QFVI_FIFO_SMPL_CNT_5:         //0x164
    case QFVI_FIFO_SMPL_CNT_6:         //0x165
    case QFVI_FIFO_SMPL_CNT_7:         //0x166
    case QFVI_FIFO_SMPL_CNT_8:         //0x167
    case QFVI_FIFO_1:                  //0x068
    case QFVI_FIFO_2:                  //0x069
    case QFVI_FIFO_3:                  //0x06A
    case QFVI_FIFO_4:                  //0x06B
    case QFVI_FIFO_5:                  //0x168
    case QFVI_FIFO_6:                  //0x169
    case QFVI_FIFO_7:                  //0x16A
    case QFVI_FIFO_8:                  //0x16B
    case QFVI_MEAS_GATE_1:             //0x074
    case QFVI_MEAS_GATE_2:             //0x075
    case QFVI_MEAS_GATE_3:             //0x076
    case QFVI_MEAS_GATE_4:             //0x077
    case QFVI_MEAS_GATE_5:             //0x174
    case QFVI_MEAS_GATE_6:             //0x175
    case QFVI_MEAS_GATE_7:             //0x176
    case QFVI_MEAS_GATE_8:             //0x177
    case QFVI_FIFO_WR_DATA_1:          //0x080
    case QFVI_FIFO_WR_DATA_2:          //0x081
    case QFVI_FIFO_WR_DATA_3:          //0x082
    case QFVI_FIFO_WR_DATA_4:          //0x083
    case QFVI_FIFO_WR_DATA_5:          //0x180
    case QFVI_FIFO_WR_DATA_6:          //0x181
    case QFVI_FIFO_WR_DATA_7:          //0x182
    case QFVI_FIFO_WR_DATA_8:          //0x183
    case QFVI_CHAN_RW_STAT_1:          //0x084
    case QFVI_CHAN_RW_STAT_2:          //0x085
    case QFVI_CHAN_RW_STAT_3:          //0x086
    case QFVI_CHAN_RW_STAT_4:          //0x087
    case QFVI_CHAN_RW_STAT_5:          //0x184
    case QFVI_CHAN_RW_STAT_6:          //0x185
    case QFVI_CHAN_RW_STAT_7:          //0x186
    case QFVI_CHAN_RW_STAT_8:          //0x187
    case QFVI_REV_1:                   //0x010
    case QFVI_REV_2:                   //0x020
    case QFVI_REV_3:                   //0x030
    case QFVI_REV_4:                   //0x040
    case QFVI_REV_5:                   //0x110
    case QFVI_REV_6:                   //0x120
    case QFVI_REV_7:                   //0x130
    case QFVI_REV_8:                   //0x140
    case QFVI_CSR1_1:                  //0x011
    case QFVI_CSR1_2:                  //0x021
    case QFVI_CSR1_3:                  //0x031
    case QFVI_CSR1_4:                  //0x041
    case QFVI_CSR1_5:                  //0x111
    case QFVI_CSR1_6:                  //0x121
    case QFVI_CSR1_7:                  //0x131
    case QFVI_CSR1_8:                  //0x141
    case QFVI_FMODE_1:                 //0x013
    case QFVI_FMODE_2:                 //0x023
    case QFVI_FMODE_3:                 //0x033
    case QFVI_FMODE_4:                 //0x043
    case QFVI_FMODE_5:                 //0x113
    case QFVI_FMODE_6:                 //0x123
    case QFVI_FMODE_7:                 //0x133
    case QFVI_FMODE_8:                 //0x143
    case QFVI_FDAC_1:                  //0x014
    case QFVI_FDAC_2:                  //0x024
    case QFVI_FDAC_3:                  //0x034
    case QFVI_FDAC_4:                  //0x044
    case QFVI_FDAC_5:                  //0x114
    case QFVI_FDAC_6:                  //0x124
    case QFVI_FDAC_7:                  //0x134
    case QFVI_FDAC_8:                  //0x144
    case QFVI_GDAC_1:                  //0x015
    case QFVI_GDAC_2:                  //0x025
    case QFVI_GDAC_3:                  //0x035
    case QFVI_GDAC_4:                  //0x045
    case QFVI_GDAC_5:                  //0x115
    case QFVI_GDAC_6:                  //0x125
    case QFVI_GDAC_7:                  //0x135
    case QFVI_GDAC_8:                  //0x145
    case QFVI_CDAC_1:                  //0x016
    case QFVI_CDAC_2:                  //0x026
    case QFVI_CDAC_3:                  //0x036
    case QFVI_CDAC_4:                  //0x046
    case QFVI_CDAC_5:                  //0x116
    case QFVI_CDAC_6:                  //0x126
    case QFVI_CDAC_7:                  //0x136
    case QFVI_CDAC_8:                  //0x146
    case QFVI_MMODE_1:                 //0x017
    case QFVI_MMODE_2:                 //0x027
    case QFVI_MMODE_3:                 //0x037
    case QFVI_MMODE_4:                 //0x047
    case QFVI_MMODE_5:                 //0x117
    case QFVI_MMODE_6:                 //0x127
    case QFVI_MMODE_7:                 //0x137
    case QFVI_MMODE_8:                 //0x147
    case QFVI_MDLY_1:                  //0x019
    case QFVI_MDLY_2:                  //0x029
    case QFVI_MDLY_3:                  //0x039
    case QFVI_MDLY_4:                  //0x049
    case QFVI_MDLY_5:                  //0x119
    case QFVI_MDLY_6:                  //0x129
    case QFVI_MDLY_7:                  //0x139
    case QFVI_MDLY_8:                  //0x149
    case QFVI_MSMPL_CNT_1:             //0x01A
    case QFVI_MSMPL_CNT_2:             //0x02A
    case QFVI_MSMPL_CNT_3:             //0x03A
    case QFVI_MSMPL_CNT_4:             //0x04A
    case QFVI_MSMPL_CNT_5:             //0x11A
    case QFVI_MSMPL_CNT_6:             //0x12A
    case QFVI_MSMPL_CNT_7:             //0x13A
    case QFVI_MSMPL_CNT_8:             //0x14A
    case QFVI_FIFO_CH_1:               //0x01C
    case QFVI_FIFO_CH_2:               //0x02C
    case QFVI_FIFO_CH_3:               //0x03C
    case QFVI_FIFO_CH_4:               //0x04C
    case QFVI_FIFO_CH_5:               //0x11C
    case QFVI_FIFO_CH_6:               //0x12C
    case QFVI_FIFO_CH_7:               //0x13C
    case QFVI_FIFO_CH_8:               //0x14C
    case QFVI_MONITOR_1:               //0x01D
    case QFVI_MONITOR_2:               //0x02D
    case QFVI_MONITOR_3:               //0x03D
    case QFVI_MONITOR_4:               //0x04D
    case QFVI_MONITOR_5:               //0x11D
    case QFVI_MONITOR_6:               //0x12D
    case QFVI_MONITOR_7:               //0x13D
    case QFVI_MONITOR_8:               //0x14D
    case QFVI_MISC_1:                  //0x01E
    case QFVI_MISC_2:                  //0x02E
    case QFVI_MISC_3:                  //0x03E
    case QFVI_MISC_4:                  //0x04E
    case QFVI_MISC_5:                  //0x11E
    case QFVI_MISC_6:                  //0x12E
    case QFVI_MISC_7:                  //0x13E
    case QFVI_MISC_8:                  //0x14E
    case QFVI_TEST_REG_1:              //0x01F
    case QFVI_TEST_REG_2:              //0x02F
    case QFVI_TEST_REG_3:              //0x03F
    case QFVI_TEST_REG_4:              //0x04F
    case QFVI_TEST_REG_5:              //0x11F
    case QFVI_TEST_REG_6:              //0x12F
    case QFVI_TEST_REG_7:              //0x13F
    case QFVI_TEST_REG_8:              //0x14F
    case QFVI_TDAC_DATA_1:             //0x1A0
    case QFVI_THR_CTRL_1:              //0x1A1
    case QFVI_TDAC_DATA_2:             //0x1A2
    case QFVI_THR_CTRL_2:              //0x1A3
    case QFVI_TDAC_DATA_3:             //0x1A4
    case QFVI_THR_CTRL_3:              //0x1A5
    case QFVI_TDAC_DATA_4:             //0x1A6
    case QFVI_THR_CTRL_4:              //0x1A7
    case QFVI_TDAC_DATA_5:             //0x1A8
    case QFVI_THR_CTRL_5:              //0x1A9
    case QFVI_TDAC_DATA_6:             //0x1AA
    case QFVI_THR_CTRL_6:              //0x1AB
    case QFVI_TDAC_DATA_7:             //0x1AC
    case QFVI_THR_CTRL_7:              //0x1AD
    case QFVI_TDAC_DATA_8:             //0x1AE
    case QFVI_THR_CTRL_8:              //0x1AF

    // BigBus global registir + Bit field matching: No need for translation.
    case QFVI_RLY_I_SHARE_ERR:         //0x058
    case QFVI_SHADOW_REG:              //0x059
    case QFVI_MEAS_STAT:               //0x071
    case QFVI_RLY_LF_CAL_DELAY:        //0x089
    case QFVI_TEST_REG:                //0x08E
    case QFVI_ANY_REG:                 //0x08F

    // BigBus global registir + Bit[12] is differ.
    // No usage of bit[12], therefore no need for translation.
    case QFVI_GATE_OFF_1:              //0x01B
    case QFVI_GATE_OFF_2:              //0x02B
    case QFVI_GATE_OFF_3:              //0x03B
    case QFVI_GATE_OFF_4:              //0x04B
    case QFVI_GATE_OFF_5:              //0x11B
    case QFVI_GATE_OFF_6:              //0x12B
    case QFVI_GATE_OFF_7:              //0x13B
    case QFVI_GATE_OFF_8:              //0x14B

      bigBusRegValue = segBusRegValue;
#if FPVI_DEBUG
  std::cout << " BigBusRegisterBus::segBusValue2bigBusValue Copy segBusRegValue to bigBusRegValue." << std::endl;
#endif
      break;
    // No read operation, therefore no need for translation.
    case QFVI_CH_CSR_L:                //0x00A
    case QFVI_CH_CSR_H:                //0x10A
    case QFVI_GATE_ON:                 //0x00B
    case QFVI_GATE_ON_A:               //0x10B
    case QFVI_GATE_TIME_LO_1:          //0x078
    case QFVI_GATE_TIME_LO_2:          //0x079
    case QFVI_GATE_TIME_LO_3:          //0x07A
    case QFVI_GATE_TIME_LO_4:          //0x07B
    case QFVI_GATE_TIME_LO_5:          //0x178
    case QFVI_GATE_TIME_LO_6:          //0x179
    case QFVI_GATE_TIME_LO_7:          //0x17A
    case QFVI_GATE_TIME_LO_8:          //0x17B
    case QFVI_GATE_TIME_HI_1:          //0x07C
    case QFVI_GATE_TIME_HI_2:          //0x07D
    case QFVI_GATE_TIME_HI_3:          //0x07E
    case QFVI_GATE_TIME_HI_4:          //0x07F
    case QFVI_GATE_TIME_HI_5:          //0x17C
    case QFVI_GATE_TIME_HI_6:          //0x17D
    case QFVI_GATE_TIME_HI_7:          //0x17E
    case QFVI_GATE_TIME_HI_8:          //0x17F
    case QFVI_DEBUG_REG_00:            //0x090
    case QFVI_DEBUG_REG_01:            //0x091
    case QFVI_DEBUG_REG_02:            //0x092
    case QFVI_DEBUG_REG_03:            //0x093
    case QFVI_DEBUG_REG_10:            //0x094
    case QFVI_DEBUG_REG_11:            //0x095
    case QFVI_DEBUG_REG_12:            //0x096
    case QFVI_DEBUG_REG_13:            //0x097
    case QFVI_DEBUG_REG_20:            //0x098
    case QFVI_DEBUG_REG_21:            //0x099
    case QFVI_DEBUG_REG_22:            //0x09A
    case QFVI_DEBUG_REG_23:            //0x09B
    case QFVI_DEBUG_REG_30:            //0x09C
    case QFVI_DEBUG_REG_31:            //0x09D
    case QFVI_DEBUG_REG_32:            //0x09E
    case QFVI_DEBUG_REG_33:            //0x09F
    case QFVI_DEBUG_REG_40:            //0x190
    case QFVI_DEBUG_REG_41:            //0x191
    case QFVI_DEBUG_REG_42:            //0x192
    case QFVI_DEBUG_REG_43:            //0x193
    case QFVI_DEBUG_REG_50:            //0x194
    case QFVI_DEBUG_REG_51:            //0x195
    case QFVI_DEBUG_REG_52:            //0x196
    case QFVI_DEBUG_REG_53:            //0x197
    case QFVI_DEBUG_REG_60:            //0x198
    case QFVI_DEBUG_REG_61:            //0x199
    case QFVI_DEBUG_REG_62:            //0x19A
    case QFVI_DEBUG_REG_63:            //0x19B
    case QFVI_DEBUG_REG_70:            //0x19C
    case QFVI_DEBUG_REG_71:            //0x19D
    case QFVI_DEBUG_REG_72:            //0x19E
    case QFVI_DEBUG_REG_73:            //0x19F
    case QFVI_MSMPL_1:                 //0x018
    case QFVI_MSMPL_2:                 //0x028
    case QFVI_MSMPL_3:                 //0x038
    case QFVI_MSMPL_4:                 //0x048
    case QFVI_MSMPL_5:                 //0x118
    case QFVI_MSMPL_6:                 //0x128
    case QFVI_MSMPL_7:                 //0x138
    case QFVI_MSMPL_8:                 //0x148
    case QFVI_BST_CNT_1:               //0x06C
    case QFVI_BST_CNT_2:               //0x06D
    case QFVI_BST_CNT_3:               //0x06E
    case QFVI_BST_CNT_4:               //0x06F
    case QFVI_BST_CNT_5:               //0x16C
    case QFVI_BST_CNT_6:               //0x16D
    case QFVI_BST_CNT_7:               //0x16E
    case QFVI_BST_CNT_8:               //0x16F
    // BigBus H/L register + SegBus resource base register.
    // It could not be translated, since resource item is unknown.
    case QFVI_FIFO_STAT_41:            //0x070
    case QFVI_FIFO_STAT_85:            //0x170
  std::cout << " BigBusRegisterBus::segBusValue2bigBusValue Error! BigBusFunc=0x"
    << std::hex << bigBusFunc << " is not supported." << std::dec << std::endl;
      break;
    // Without equal segBus register
    case QFVI_BDID:                    //0x000
    case QFVI_SYNC_DRV:                //0x00C
    case QFVI_SYNC_RCV:                //0x00D
    case QFVI_SYNC_TEST:               //0x00E
    case QFVI_SYNC_READ:               //0x00F
  std::cout << " BigBusRegisterBus::segBusValue2bigBusValue Error! BigBusFunc=0x"
    << std::hex << bigBusFunc << " without equal SegBus register." << std::dec << std::endl;
    break;
    default:
  std::cout << " BigBusRegisterBus::segBusValue2bigBusValue Error! Exception case BigBusFunc=0x"
    << std::hex << bigBusFunc << std::dec << std::endl;
      break;
  }
  return bigBusRegValue;
}

void BigBusRegisterBus::bigBusInfo2SegBusInfo(unsigned int bigBusFunc, unsigned int bigBusRegValue, SegBusInfo& segBusInfo)
{
  // For bigBusFunc is the segment register. Save the keyOffset for the active channel.
  std::vector<int> keyOffsetGroup {}; // Empty

  // Translation for bit field mismatch
  unsigned int segBusRegValue (0);
  switch(bigBusFunc) {
    case QFVI_BRD_CSR:                 //0x009
      segBusRegValue |= ((bigBusRegValue & QFVI_BRD_CSR_CPLD_IF_BUSY) >> QFVI_BRD_CSR_CPLD_IF_BUSY_OFFSET)
        << FPVI::BRD_CSR_CPLD_IF_BUSY_OFFSET;
      segBusRegValue |= ((bigBusRegValue & QFVI_BRD_CSR_CHAN_TIME_OUT) >> QFVI_BRD_CSR_CHAN_TIME_OUT_OFFSET)
        << FPVI::BRD_CSR_CH_TO_OFFSET;
      segBusRegValue |= bigBusRegValue & 0xFF;
      break;
    case QFVI_BRD_CSR_A:               //0x109
      // CPLD_IF_BUSY[15:12]
      segBusRegValue |= ((bigBusRegValue & QFVI_BRD_CSR_A_CPLD_IF_BUSY) >> QFVI_BRD_CSR_A_CPLD_IF_BUSY_OFFSET)
        << (FPVI::BRD_CSR_CPLD_IF_BUSY_OFFSET + 4);
      // CHAN_TIME_OUT[11:8]
      segBusRegValue |= ((bigBusRegValue & QFVI_BRD_CSR_A_CHAN_TIME_OUT) >> QFVI_BRD_CSR_A_CHAN_TIME_OUT_OFFSET)
        << (FPVI::BRD_CSR_CH_TO_OFFSET + 4);
      // BRD_CSR[7:0]
      segBusRegValue |= bigBusRegValue & 0xFF;
      break;
    // Since QFVI_CH_CSR_x::TC_MEAS is replaced with FPVI::MSMPL_REQ::TRG.
    // When QFVI_CH_CSR_x::TC_MEAS = 1. Set 1 to FPVI::MSMPL_REQ TRG_WE[19],TRG[18],ARM_WE[17]and ARM[16] instead of FPVI::CH_CSR.
    case QFVI_CH_CSR_L:{               //0x00A
      unsigned int valTC_MEAS = (bigBusRegValue & QFVI_CH_CSR_L_TC_MEAS) >> QFVI_CH_CSR_L_TC_MEAS_OFFSET;
      if(valTC_MEAS == 0) {
        // For bigBusFunc is the segment register.
        // Add offset on the active channel's "Key" value to search different segBus resources.
        // Bit field of QFVI_CH_CSR_x:
        // bit[15],bit[11],bit[7],bit[3] for channel4 and channel8
        // bit[14],bit[10],bit[6],bit[2] for channel3 and channel7
        // bit[13],bit[9], bit[5],bit[1] for channel2 and channel6
        // bit[12],bit[8], bit[4],bit[0] for channel1 and channel5
        if((bigBusRegValue & 0x8888) != 0)
          keyOffsetGroup.push_back(CH4_CH8_KEYOFFSET);
        if((bigBusRegValue & 0x4444) != 0)
          keyOffsetGroup.push_back(CH3_CH7_KEYOFFSET);
        if((bigBusRegValue & 0x2222) != 0)
          keyOffsetGroup.push_back(CH2_CH6_KEYOFFSET);
        if((bigBusRegValue & 0x1111) != 0)
          keyOffsetGroup.push_back(CH1_CH5_KEYOFFSET);
        if(keyOffsetGroup.size() == 0)
          std::cout << "BigBusRegisterBus::bigBusInfo2SegBusInfo Error! Case QFVI_CH_CSR_L No resource has been specified" << std::endl;
          
        segBusRegValue |= ((bigBusRegValue & QFVI_CH_CSR_L_LOAD_DAC) == 0) ? 0 : FPVI::CH_CSR_LOAD_DAC;
        segBusRegValue |= ((bigBusRegValue & QFVI_CH_CSR_L_FIFO_RST) == 0) ? 0 : FPVI::CH_CSR_FIFO_RST;
        segBusRegValue |= ((bigBusRegValue & QFVI_CH_CSR_L_RST     ) == 0) ? 0 : FPVI::CH_CSR_RST;
      }
      else if(valTC_MEAS != 0) {
        // Use default resource item.
        keyOffsetGroup.push_back(0x0);
        
        segBusRegValue |= FPVI::MSMPL_REQ_TRG | FPVI::MSMPL_REQ_ARM_WE | FPVI::MSMPL_REQ_ARM;
        
        // Set bigBusRegFunc as QFVI_MSMPL_SHADOW_x
        switch (valTC_MEAS) {
          case 0x8:
            bigBusFunc = QFVI_MSMPL_SHADOW_4;
          break;
          case 0x4:
            bigBusFunc = QFVI_MSMPL_SHADOW_3;
          break;
          case 0x2:
            bigBusFunc = QFVI_MSMPL_SHADOW_2;
          break;
          case 0x1:
            bigBusFunc = QFVI_MSMPL_SHADOW_1;
          break;
        }
      }
      // Reset the segBusInfo.rsrc before segBusFuncByBigBusFunc.find
      segBusInfo.rsrc.clear(); 
      SegBusFuncByBigBusFunc::const_iterator itr;
      for(unsigned int i=0; i<keyOffsetGroup.size(); ++i) {
        itr = segBusFuncByBigBusFunc.find(bigBusFunc + keyOffsetGroup[i]);
        segBusInfo.segBusFunc = itr->second.segBusFunc;
        segBusInfo.rsrc      += itr->second.rsrc;
      };
      break;
    }
    case QFVI_CH_CSR_H: {              //0x10A
      // Same operation as QFVI_CH_CSR_L
      unsigned int valTC_MEAS = (bigBusRegValue & QFVI_CH_CSR_H_TC_MEAS) >> QFVI_CH_CSR_H_TC_MEAS_OFFSET;
      if(valTC_MEAS == 0) {
        if((bigBusRegValue & 0x8888) != 0)
          keyOffsetGroup.push_back(CH4_CH8_KEYOFFSET);
        if((bigBusRegValue & 0x4444) != 0)
          keyOffsetGroup.push_back(CH3_CH7_KEYOFFSET);
        if((bigBusRegValue & 0x2222) != 0)
          keyOffsetGroup.push_back(CH2_CH6_KEYOFFSET);
        if((bigBusRegValue & 0x1111) != 0)
          keyOffsetGroup.push_back(CH1_CH5_KEYOFFSET);
        if(keyOffsetGroup.size() == 0)
          std::cout << "BigBusRegisterBus::bigBusInfo2SegBusInfo Error! Case QFVI_CH_CSR_H No resource has been specified" << std::endl;
        
        segBusRegValue |= ((bigBusRegValue & QFVI_CH_CSR_H_LOAD_DAC) == 0) ? 0 : FPVI::CH_CSR_LOAD_DAC;
        segBusRegValue |= ((bigBusRegValue & QFVI_CH_CSR_H_FIFO_RST) == 0) ? 0 : FPVI::CH_CSR_FIFO_RST;
        segBusRegValue |= ((bigBusRegValue & QFVI_CH_CSR_H_RST     ) == 0) ? 0 : FPVI::CH_CSR_RST;
      }
      else if(valTC_MEAS != 0) {
        // Use default resource item.
        keyOffsetGroup.push_back(0x0);

        segBusRegValue |= FPVI::MSMPL_REQ_TRG | FPVI::MSMPL_REQ_ARM_WE | FPVI::MSMPL_REQ_ARM;
        
        // Set bigBusRegFunc = QFVI_MSMPL_SHADOW_x
        switch (valTC_MEAS) {
          case 0x8:
            bigBusFunc = QFVI_MSMPL_SHADOW_8;
          break;
          case 0x4:
            bigBusFunc = QFVI_MSMPL_SHADOW_7;
          break;
          case 0x2:
            bigBusFunc = QFVI_MSMPL_SHADOW_6;
          break;
          case 0x1:
            bigBusFunc = QFVI_MSMPL_SHADOW_5;
          break;
        }
      }
      // Reset the segBusInfo.rsrc before segBusFuncByBigBusFunc.find
      segBusInfo.rsrc.clear(); 
      SegBusFuncByBigBusFunc::const_iterator itr;
      for(unsigned int i=0; i<keyOffsetGroup.size(); ++i) {
        itr = segBusFuncByBigBusFunc.find(bigBusFunc + keyOffsetGroup[i]);
        segBusInfo.segBusFunc = itr->second.segBusFunc;
        segBusInfo.rsrc      += itr->second.rsrc;
      };
      break;
    }
    case QFVI_GATE_ON:{                  //0x00B
      // GATE_ON_WE
      segBusRegValue |= (((bigBusRegValue & QFVI_GATE_ON_W4) >> QFVI_GATE_ON_W4_OFFSET) == 0) ? 0 : FPVI::GATE_ON_GATE_ON_WE;
      segBusRegValue |= (((bigBusRegValue & QFVI_GATE_ON_W3) >> QFVI_GATE_ON_W3_OFFSET) == 0) ? 0 : FPVI::GATE_ON_GATE_ON_WE;
      segBusRegValue |= (((bigBusRegValue & QFVI_GATE_ON_W2) >> QFVI_GATE_ON_W2_OFFSET) == 0) ? 0 : FPVI::GATE_ON_GATE_ON_WE;
      segBusRegValue |= (((bigBusRegValue & QFVI_GATE_ON_W1) >> QFVI_GATE_ON_W1_OFFSET) == 0) ? 0 : FPVI::GATE_ON_GATE_ON_WE;
      // GATE_ON
      segBusRegValue |= (((bigBusRegValue & QFVI_GATE_ON_G4) >> QFVI_GATE_ON_G4_OFFSET) == 0) ? 0 : FPVI::GATE_ON_GATE_ON;
      segBusRegValue |= (((bigBusRegValue & QFVI_GATE_ON_G3) >> QFVI_GATE_ON_G3_OFFSET) == 0) ? 0 : FPVI::GATE_ON_GATE_ON;
      segBusRegValue |= (((bigBusRegValue & QFVI_GATE_ON_G2) >> QFVI_GATE_ON_G2_OFFSET) == 0) ? 0 : FPVI::GATE_ON_GATE_ON;
      segBusRegValue |= (((bigBusRegValue & QFVI_GATE_ON_G1) >> QFVI_GATE_ON_G1_OFFSET) == 0) ? 0 : FPVI::GATE_ON_GATE_ON;

      // For the segment register. Add offset on the active channel's "Key" value to match different segBus resources.
      if((bigBusRegValue & QFVI_GATE_ON_W4) != 0)
         keyOffsetGroup.push_back(CH4_CH8_KEYOFFSET);
      if((bigBusRegValue & QFVI_GATE_ON_W3) != 0)
         keyOffsetGroup.push_back(CH3_CH7_KEYOFFSET);
      if((bigBusRegValue & QFVI_GATE_ON_W2) != 0)
         keyOffsetGroup.push_back(CH2_CH6_KEYOFFSET);
      if((bigBusRegValue & QFVI_GATE_ON_W1) != 0)
         keyOffsetGroup.push_back(CH1_CH5_KEYOFFSET);
      if(keyOffsetGroup.size() == 0)
        std::cout << "BigBusRegisterBus::bigBusInfo2SegBusInfo Error! Case QFVI_GATE_ON No resource has been specified" << std::endl;
      
      // Reset the segBusInfo.rsrc before segBusFuncByBigBusFunc.find
      segBusInfo.rsrc.clear(); 
      SegBusFuncByBigBusFunc::const_iterator itr;
      for(unsigned int i=0; i<keyOffsetGroup.size(); ++i) {
        itr = segBusFuncByBigBusFunc.find(bigBusFunc + keyOffsetGroup[i]);
        segBusInfo.rsrc      += itr->second.rsrc;
      };
      break;
    }
    case QFVI_GATE_ON_A:{             //0x10B
      // GATE_ON_WE
      segBusRegValue |= (((bigBusRegValue & QFVI_GATE_ON_A_W4) >> QFVI_GATE_ON_A_W4_OFFSET) == 0) ? 0 : FPVI::GATE_ON_GATE_ON_WE;
      segBusRegValue |= (((bigBusRegValue & QFVI_GATE_ON_A_W3) >> QFVI_GATE_ON_A_W3_OFFSET) == 0) ? 0 : FPVI::GATE_ON_GATE_ON_WE;
      segBusRegValue |= (((bigBusRegValue & QFVI_GATE_ON_A_W2) >> QFVI_GATE_ON_A_W2_OFFSET) == 0) ? 0 : FPVI::GATE_ON_GATE_ON_WE;
      segBusRegValue |= (((bigBusRegValue & QFVI_GATE_ON_A_W1) >> QFVI_GATE_ON_A_W1_OFFSET) == 0) ? 0 : FPVI::GATE_ON_GATE_ON_WE;
      // GATE_ON
      segBusRegValue |= (((bigBusRegValue & QFVI_GATE_ON_A_G4) >> QFVI_GATE_ON_A_G4_OFFSET) == 0) ? 0 : FPVI::GATE_ON_GATE_ON;
      segBusRegValue |= (((bigBusRegValue & QFVI_GATE_ON_A_G3) >> QFVI_GATE_ON_A_G3_OFFSET) == 0) ? 0 : FPVI::GATE_ON_GATE_ON;
      segBusRegValue |= (((bigBusRegValue & QFVI_GATE_ON_A_G2) >> QFVI_GATE_ON_A_G2_OFFSET) == 0) ? 0 : FPVI::GATE_ON_GATE_ON;
      segBusRegValue |= (((bigBusRegValue & QFVI_GATE_ON_A_G1) >> QFVI_GATE_ON_A_G1_OFFSET) == 0) ? 0 : FPVI::GATE_ON_GATE_ON;

      // For the segment register. Add offset on the active channel's "Key" value to match different segBus resources.
      if((bigBusRegValue & QFVI_GATE_ON_W4) != 0)
         keyOffsetGroup.push_back(CH4_CH8_KEYOFFSET);
      if((bigBusRegValue & QFVI_GATE_ON_W3) != 0)
         keyOffsetGroup.push_back(CH3_CH7_KEYOFFSET);
      if((bigBusRegValue & QFVI_GATE_ON_W2) != 0)
         keyOffsetGroup.push_back(CH2_CH6_KEYOFFSET);
      if((bigBusRegValue & QFVI_GATE_ON_W1) != 0)
         keyOffsetGroup.push_back(CH1_CH5_KEYOFFSET);
      if(keyOffsetGroup.size() == 0)
        std::cout << "BigBusRegisterBus::bigBusInfo2SegBusInfo Error! Case QFVI_GATE_ON_A No resource has been specified" << std::endl;
      
      // Reset the segBusInfo.rsrc before segBusFuncByBigBusFunc.find
      segBusInfo.rsrc.clear(); 
      SegBusFuncByBigBusFunc::const_iterator itr;
      for(unsigned int i=0; i<keyOffsetGroup.size(); ++i) {
        itr = segBusFuncByBigBusFunc.find(bigBusFunc + keyOffsetGroup[i]);
        segBusInfo.rsrc      += itr->second.rsrc;
      };
      break;
    }
    case QFVI_RLY_I_SHARE_L:           //0x05E
      // Skip Ch1: Ch1 can't be a slave
      segBusRegValue |= ((bigBusRegValue & QFVI_RLY_I_SHARE_L_CH2MSTR_WE) >> QFVI_RLY_I_SHARE_L_CH2MSTR_WE_OFFSET) << FPVI::RLY_I_SHARE_CH2MSTR_WE_OFFSET;
      segBusRegValue |= ((bigBusRegValue & QFVI_RLY_I_SHARE_L_CH2MSTR)    >> QFVI_RLY_I_SHARE_L_CH2MSTR_OFFSET)    << FPVI::RLY_I_SHARE_CH2MSTR_OFFSET;
      segBusRegValue |= ((bigBusRegValue & QFVI_RLY_I_SHARE_L_CH3MSTR_WE) >> QFVI_RLY_I_SHARE_L_CH3MSTR_WE_OFFSET) << FPVI::RLY_I_SHARE_CH3MSTR_WE_OFFSET;
      segBusRegValue |= ((bigBusRegValue & QFVI_RLY_I_SHARE_L_CH3MSTR)    >> QFVI_RLY_I_SHARE_L_CH3MSTR_OFFSET)    << FPVI::RLY_I_SHARE_CH3MSTR_OFFSET;
      segBusRegValue |= ((bigBusRegValue & QFVI_RLY_I_SHARE_L_CH4MSTR_WE) >> QFVI_RLY_I_SHARE_L_CH4MSTR_WE_OFFSET) << FPVI::RLY_I_SHARE_CH4MSTR_WE_OFFSET;
      segBusRegValue |= ((bigBusRegValue & QFVI_RLY_I_SHARE_L_CH4MSTR)    >> QFVI_RLY_I_SHARE_L_CH4MSTR_OFFSET)    << FPVI::RLY_I_SHARE_CH4MSTR_OFFSET;
      break;
    case QFVI_RLY_I_SHARE_H:           //0x15E
      segBusRegValue |= ((bigBusRegValue & QFVI_RLY_I_SHARE_H_CH5MSTR_WE) >> QFVI_RLY_I_SHARE_H_CH5MSTR_WE_OFFSET) << FPVI::RLY_I_SHARE_CH5MSTR_WE_OFFSET;
      segBusRegValue |= ((bigBusRegValue & QFVI_RLY_I_SHARE_H_CH5MSTR)    >> QFVI_RLY_I_SHARE_H_CH5MSTR_OFFSET)    << FPVI::RLY_I_SHARE_CH5MSTR_OFFSET;
      segBusRegValue |= ((bigBusRegValue & QFVI_RLY_I_SHARE_H_CH6MSTR_WE) >> QFVI_RLY_I_SHARE_H_CH6MSTR_WE_OFFSET) << FPVI::RLY_I_SHARE_CH6MSTR_WE_OFFSET;
      segBusRegValue |= ((bigBusRegValue & QFVI_RLY_I_SHARE_H_CH6MSTR)    >> QFVI_RLY_I_SHARE_H_CH6MSTR_OFFSET)    << FPVI::RLY_I_SHARE_CH6MSTR_OFFSET;
      segBusRegValue |= ((bigBusRegValue & QFVI_RLY_I_SHARE_H_CH7MSTR_WE) >> QFVI_RLY_I_SHARE_H_CH7MSTR_WE_OFFSET) << FPVI::RLY_I_SHARE_CH7MSTR_WE_OFFSET;
      segBusRegValue |= ((bigBusRegValue & QFVI_RLY_I_SHARE_H_CH7MSTR)    >> QFVI_RLY_I_SHARE_H_CH7MSTR_OFFSET)    << FPVI::RLY_I_SHARE_CH7MSTR_OFFSET;
      segBusRegValue |= ((bigBusRegValue & QFVI_RLY_I_SHARE_H_CH8MSTR_WE) >> QFVI_RLY_I_SHARE_H_CH8MSTR_WE_OFFSET) << FPVI::RLY_I_SHARE_CH8MSTR_WE_OFFSET;
      segBusRegValue |= ((bigBusRegValue & QFVI_RLY_I_SHARE_H_CH8MSTR)    >> QFVI_RLY_I_SHARE_H_CH8MSTR_OFFSET)    << FPVI::RLY_I_SHARE_CH8MSTR_OFFSET;
      break;
    // The translation of QFVI_GATE_TIME_xx_x base on following condition
    // 1. Write QFVI_GATE_TIME_LO_x first and then QFVI_GATE_TIME_HI_x
    // 2. Write one channel per time
    case QFVI_GATE_TIME_LO_1:          //0x078
    case QFVI_GATE_TIME_LO_2:          //0x079
    case QFVI_GATE_TIME_LO_3:          //0x07A
    case QFVI_GATE_TIME_LO_4:          //0x07B
    case QFVI_GATE_TIME_LO_5:          //0x178
    case QFVI_GATE_TIME_LO_6:          //0x179
    case QFVI_GATE_TIME_LO_7:          //0x17A
    case QFVI_GATE_TIME_LO_8:          //0x17B
      // Save GATE_TIME_LO in order to combine hi/lo data into one write.
      gateTimeLoValue = bigBusRegValue;
      segBusRegValue = FPVI::GATE_TIME_TIME_WE_RESET << FPVI::GATE_TIME_TIME_WE_OFFSET;
      break;
    case QFVI_GATE_TIME_HI_1:          //0x07C
    case QFVI_GATE_TIME_HI_2:          //0x07D
    case QFVI_GATE_TIME_HI_3:          //0x07E
    case QFVI_GATE_TIME_HI_4:          //0x07F
    case QFVI_GATE_TIME_HI_5:          //0x17C
    case QFVI_GATE_TIME_HI_6:          //0x17D
    case QFVI_GATE_TIME_HI_7:          //0x17E
    case QFVI_GATE_TIME_HI_8:          //0x17F
      segBusRegValue |= ((bigBusRegValue & QFVI_GATE_TIME_HI_1_W0) >> QFVI_GATE_TIME_HI_1_W0_OFFSET) << FPVI::GATE_TIME_TIME_WE_OFFSET;
      segBusRegValue |= ((bigBusRegValue & QFVI_GATE_TIME_HI_1_GON_TIME) >> QFVI_GATE_TIME_HI_1_GON_TIME_OFFSET) << 16;
      segBusRegValue |= (gateTimeLoValue & QFVI_GATE_TIME_LO_1_GON_TIME) >> QFVI_GATE_TIME_LO_1_GON_TIME_OFFSET;
      break;
    case QFVI_RLY_FORCE_CAL_L_DLY:     //0x05F
      // WCS5: RLY_FORCE_CAL_L_DLY status
      segBusRegValue |= ((bigBusRegValue & QFVI_RLY_FORCE_CAL_L_DLY_WCS5) >> QFVI_RLY_FORCE_CAL_L_DLY_WCS5_OFFSET) << FPVI::RLY_LFC_DLY_RLY_LFC_DLY_ST_OFFSET;
      // W4
      segBusRegValue |= bigBusRegValue & QFVI_RLY_FORCE_CAL_L_DLY_W4;
      // W3
      segBusRegValue |= bigBusRegValue & QFVI_RLY_FORCE_CAL_L_DLY_W3;
      // W2
      segBusRegValue |= bigBusRegValue & QFVI_RLY_FORCE_CAL_L_DLY_W2;
      // W1
      segBusRegValue |= bigBusRegValue & QFVI_RLY_FORCE_CAL_L_DLY_W1;
      break;
      // Use QFVI_BDEEPROM[15:8]FPGA_REV to set FPVI::FPGA_REV[7:0]
    case QFVI_BDEEPROM:                //0x001
      segBusRegValue |= (bigBusRegValue & QFVI_BDEEPROM_FPGA_REV) >> QFVI_BDEEPROM_FPGA_REV_OFFSET;
      break;
    case QFVI_MSMPL_1:                 //0x018
    case QFVI_MSMPL_2:                 //0x028
    case QFVI_MSMPL_3:                 //0x038
    case QFVI_MSMPL_4:                 //0x048
    case QFVI_MSMPL_5:                 //0x118
    case QFVI_MSMPL_6:                 //0x128
    case QFVI_MSMPL_7:                 //0x138
    case QFVI_MSMPL_8:                 //0x148
      segBusRegValue = bigBusRegValue;
      break;
    case QFVI_FIFO_STAT_41:{           //0x070
      // FIFO_OVERFLOW
      segBusRegValue |= ((bigBusRegValue & QFVI_FIFO_STAT_41_FIFO_OVERFLOW) == 0) ? 0 : FPVI::FIFO_STAT_FIFO_OVERFLOW;
      // FIFO_UNDERFLOW
      segBusRegValue |= ((bigBusRegValue & QFVI_FIFO_STAT_41_FIFO_UNDERFLOW) == 0) ? 0 : FPVI::FIFO_STAT_FIFO_UNDERFLOW;
      // FIFO_FULL
      segBusRegValue |= ((bigBusRegValue & QFVI_FIFO_STAT_41_FIFO_FULL) == 0) ? 0 : FPVI::FIFO_STAT_FIFO_FULL;
      // FIFO_EMPTY
      segBusRegValue |= ((bigBusRegValue & QFVI_FIFO_STAT_41_FIFO_EMPTY) == 0) ? 0 : FPVI::FIFO_STAT_FIFO_EMPTY;
      
      // For the segment register. Add offset on the active channel's "Key" value to match different segBus resources.
      if((bigBusRegValue & 0x8888) != 0)
        keyOffsetGroup.push_back(CH4_CH8_KEYOFFSET);
      if((bigBusRegValue & 0x4444) != 0)
        keyOffsetGroup.push_back(CH3_CH7_KEYOFFSET);
      if((bigBusRegValue & 0x2222) != 0)
        keyOffsetGroup.push_back(CH2_CH6_KEYOFFSET);
      if((bigBusRegValue & 0x1111) != 0)
        keyOffsetGroup.push_back(CH1_CH5_KEYOFFSET);
      if(keyOffsetGroup.size() == 0)
        std::cout << "BigBusRegisterBus::bigBusInfo2SegBusInfo Error! Case QFVI_CH_CSR_H No resource has been specified" << std::endl;
      
      // Reset the segBusInfo.rsrc before segBusFuncByBigBusFunc.find
      segBusInfo.rsrc.clear(); 
      SegBusFuncByBigBusFunc::const_iterator itr;
      for(unsigned int i=0; i<keyOffsetGroup.size(); ++i) {
        itr = segBusFuncByBigBusFunc.find(bigBusFunc + keyOffsetGroup[i]);
        segBusInfo.rsrc      += itr->second.rsrc;
      };

      break;
    }
    case QFVI_FIFO_STAT_85:{           //0x170
      // FIFO_OVERFLOW
      segBusRegValue |= ((bigBusRegValue & QFVI_FIFO_STAT_85_FIFO_OVERFLOW) == 0) ? 0 : FPVI::FIFO_STAT_FIFO_OVERFLOW;
      // FIFO_UNDERFLOW
      segBusRegValue |= ((bigBusRegValue & QFVI_FIFO_STAT_85_FIFO_UNDERFLOW) == 0) ? 0 : FPVI::FIFO_STAT_FIFO_UNDERFLOW;
      // FIFO_FULL
      segBusRegValue |= ((bigBusRegValue & QFVI_FIFO_STAT_85_FIFO_FULL) == 0) ? 0 : FPVI::FIFO_STAT_FIFO_FULL;
      // FIFO_EMPTY
      segBusRegValue |= ((bigBusRegValue & QFVI_FIFO_STAT_85_FIFO_EMPTY) == 0) ? 0 : FPVI::FIFO_STAT_FIFO_EMPTY;
      
      // For the segment register. Add offset on the active channel's "Key" value to match different segBus resources.
      if((bigBusRegValue & 0x8888) != 0)
        keyOffsetGroup.push_back(CH4_CH8_KEYOFFSET);
      if((bigBusRegValue & 0x4444) != 0)
        keyOffsetGroup.push_back(CH3_CH7_KEYOFFSET);
      if((bigBusRegValue & 0x2222) != 0)
        keyOffsetGroup.push_back(CH2_CH6_KEYOFFSET);
      if((bigBusRegValue & 0x1111) != 0)
        keyOffsetGroup.push_back(CH1_CH5_KEYOFFSET);
      if(keyOffsetGroup.size() == 0)
        std::cout << "BigBusRegisterBus::bigBusInfo2SegBusInfo Error! Case QFVI_CH_CSR_H No resource has been specified" << std::endl;
      
      // Reset the segBusInfo.rsrc before segBusFuncByBigBusFunc.find
      segBusInfo.rsrc.clear(); 
      SegBusFuncByBigBusFunc::const_iterator itr;
      for(unsigned int i=0; i<keyOffsetGroup.size(); ++i) {
        itr = segBusFuncByBigBusFunc.find(bigBusFunc + keyOffsetGroup[i]);
        segBusInfo.rsrc      += itr->second.rsrc;
      };
      
      break;
    }
    // Bit filed is matching. Copy bigBusRegValue to segBusRegValue.
    case QFVI_RAIL_MISC_1:             //0x050
    case QFVI_RAIL_MISC_2:             //0x051
    case QFVI_RAIL_MISC_3:             //0x052
    case QFVI_RAIL_MISC_4:             //0x053
    case QFVI_RDAC_DATA_1:             //0x054
    case QFVI_RDAC_DATA_2:             //0x055
    case QFVI_RDAC_DATA_3:             //0x056
    case QFVI_RDAC_DATA_4:             //0x057
    case QFVI_RLY_I_SHARE_ERR:         //0x058
    case QFVI_SHADOW_REG:              //0x059
    case QFVI_RLY_1:                   //0x05A
    case QFVI_RLY_2:                   //0x05B
    case QFVI_RLY_3:                   //0x05C
    case QFVI_RLY_4:                   //0x05D
    case QFVI_RLY_5:                   //0x15A
    case QFVI_RLY_6:                   //0x15B
    case QFVI_RLY_7:                   //0x15C
    case QFVI_RLY_8:                   //0x15D
    case QFVI_MSMPL_SHADOW_1:          //0x060
    case QFVI_MSMPL_SHADOW_2:          //0x061
    case QFVI_MSMPL_SHADOW_3:          //0x062
    case QFVI_MSMPL_SHADOW_4:          //0x063
    case QFVI_MSMPL_SHADOW_5:          //0x160
    case QFVI_MSMPL_SHADOW_6:          //0x161
    case QFVI_MSMPL_SHADOW_7:          //0x162
    case QFVI_MSMPL_SHADOW_8:          //0x163
    case QFVI_FIFO_SMPL_CNT_1:         //0x064
    case QFVI_FIFO_SMPL_CNT_2:         //0x065
    case QFVI_FIFO_SMPL_CNT_3:         //0x066
    case QFVI_FIFO_SMPL_CNT_4:         //0x067
    case QFVI_FIFO_SMPL_CNT_5:         //0x164
    case QFVI_FIFO_SMPL_CNT_6:         //0x165
    case QFVI_FIFO_SMPL_CNT_7:         //0x166
    case QFVI_FIFO_SMPL_CNT_8:         //0x167
    case QFVI_FIFO_1:                  //0x068
    case QFVI_FIFO_2:                  //0x069
    case QFVI_FIFO_3:                  //0x06A
    case QFVI_FIFO_4:                  //0x06B
    case QFVI_FIFO_5:                  //0x168
    case QFVI_FIFO_6:                  //0x169
    case QFVI_FIFO_7:                  //0x16A
    case QFVI_FIFO_8:                  //0x16B
    case QFVI_MEAS_STAT:               //0x071
    case QFVI_MEAS_GATE_1:             //0x074
    case QFVI_MEAS_GATE_2:             //0x075
    case QFVI_MEAS_GATE_3:             //0x076
    case QFVI_MEAS_GATE_4:             //0x077
    case QFVI_MEAS_GATE_5:             //0x174
    case QFVI_MEAS_GATE_6:             //0x175
    case QFVI_MEAS_GATE_7:             //0x176
    case QFVI_MEAS_GATE_8:             //0x177
    case QFVI_FIFO_WR_DATA_1:          //0x080
    case QFVI_FIFO_WR_DATA_2:          //0x081
    case QFVI_FIFO_WR_DATA_3:          //0x082
    case QFVI_FIFO_WR_DATA_4:          //0x083
    case QFVI_FIFO_WR_DATA_5:          //0x180
    case QFVI_FIFO_WR_DATA_6:          //0x181
    case QFVI_FIFO_WR_DATA_7:          //0x182
    case QFVI_FIFO_WR_DATA_8:          //0x183
    case QFVI_CHAN_RW_STAT_1:          //0x084
    case QFVI_CHAN_RW_STAT_2:          //0x085
    case QFVI_CHAN_RW_STAT_3:          //0x086
    case QFVI_CHAN_RW_STAT_4:          //0x087
    case QFVI_CHAN_RW_STAT_5:          //0x184
    case QFVI_CHAN_RW_STAT_6:          //0x185
    case QFVI_CHAN_RW_STAT_7:          //0x186
    case QFVI_CHAN_RW_STAT_8:          //0x187
    case QFVI_RLY_LF_CAL_DELAY:        //0x089
    case QFVI_TEST_REG:                //0x08E
    case QFVI_ANY_REG:                 //0x08F
    case QFVI_REV_1:                   //0x010
    case QFVI_REV_2:                   //0x020
    case QFVI_REV_3:                   //0x030
    case QFVI_REV_4:                   //0x040
    case QFVI_REV_5:                   //0x110
    case QFVI_REV_6:                   //0x120
    case QFVI_REV_7:                   //0x130
    case QFVI_REV_8:                   //0x140
    case QFVI_CSR1_1:                  //0x011
    case QFVI_CSR1_2:                  //0x021
    case QFVI_CSR1_3:                  //0x031
    case QFVI_CSR1_4:                  //0x041
    case QFVI_CSR1_5:                  //0x111
    case QFVI_CSR1_6:                  //0x121
    case QFVI_CSR1_7:                  //0x131
    case QFVI_CSR1_8:                  //0x141
    case QFVI_CSR2_1:                  //0x012
    case QFVI_CSR2_2:                  //0x022
    case QFVI_CSR2_3:                  //0x032
    case QFVI_CSR2_4:                  //0x042
    case QFVI_CSR2_5:                  //0x112
    case QFVI_CSR2_6:                  //0x122
    case QFVI_CSR2_7:                  //0x132
    case QFVI_CSR2_8:                  //0x142
    case QFVI_FMODE_1:                 //0x013
    case QFVI_FMODE_2:                 //0x023
    case QFVI_FMODE_3:                 //0x033
    case QFVI_FMODE_4:                 //0x043
    case QFVI_FMODE_5:                 //0x113
    case QFVI_FMODE_6:                 //0x123
    case QFVI_FMODE_7:                 //0x133
    case QFVI_FMODE_8:                 //0x143
    case QFVI_FDAC_1:                  //0x014
    case QFVI_FDAC_2:                  //0x024
    case QFVI_FDAC_3:                  //0x034
    case QFVI_FDAC_4:                  //0x044
    case QFVI_FDAC_5:                  //0x114
    case QFVI_FDAC_6:                  //0x124
    case QFVI_FDAC_7:                  //0x134
    case QFVI_FDAC_8:                  //0x144
    case QFVI_GDAC_1:                  //0x015
    case QFVI_GDAC_2:                  //0x025
    case QFVI_GDAC_3:                  //0x035
    case QFVI_GDAC_4:                  //0x045
    case QFVI_GDAC_5:                  //0x115
    case QFVI_GDAC_6:                  //0x125
    case QFVI_GDAC_7:                  //0x135
    case QFVI_GDAC_8:                  //0x145
    case QFVI_CDAC_1:                  //0x016
    case QFVI_CDAC_2:                  //0x026
    case QFVI_CDAC_3:                  //0x036
    case QFVI_CDAC_4:                  //0x046
    case QFVI_CDAC_5:                  //0x116
    case QFVI_CDAC_6:                  //0x126
    case QFVI_CDAC_7:                  //0x136
    case QFVI_CDAC_8:                  //0x146
    case QFVI_MMODE_1:                 //0x017
    case QFVI_MMODE_2:                 //0x027
    case QFVI_MMODE_3:                 //0x037
    case QFVI_MMODE_4:                 //0x047
    case QFVI_MMODE_5:                 //0x117
    case QFVI_MMODE_6:                 //0x127
    case QFVI_MMODE_7:                 //0x137
    case QFVI_MMODE_8:                 //0x147
    case QFVI_MDLY_1:                  //0x019
    case QFVI_MDLY_2:                  //0x029
    case QFVI_MDLY_3:                  //0x039
    case QFVI_MDLY_4:                  //0x049
    case QFVI_MDLY_5:                  //0x119
    case QFVI_MDLY_6:                  //0x129
    case QFVI_MDLY_7:                  //0x139
    case QFVI_MDLY_8:                  //0x149
    case QFVI_MSMPL_CNT_1:             //0x01A
    case QFVI_MSMPL_CNT_2:             //0x02A
    case QFVI_MSMPL_CNT_3:             //0x03A
    case QFVI_MSMPL_CNT_4:             //0x04A
    case QFVI_MSMPL_CNT_5:             //0x11A
    case QFVI_MSMPL_CNT_6:             //0x12A
    case QFVI_MSMPL_CNT_7:             //0x13A
    case QFVI_MSMPL_CNT_8:             //0x14A
    case QFVI_GATE_OFF_1:              //0x01B
    case QFVI_GATE_OFF_2:              //0x02B
    case QFVI_GATE_OFF_3:              //0x03B
    case QFVI_GATE_OFF_4:              //0x04B
    case QFVI_GATE_OFF_5:              //0x11B
    case QFVI_GATE_OFF_6:              //0x12B
    case QFVI_GATE_OFF_7:              //0x13B
    case QFVI_GATE_OFF_8:              //0x14B
    case QFVI_FIFO_CH_1:               //0x01C
    case QFVI_FIFO_CH_2:               //0x02C
    case QFVI_FIFO_CH_3:               //0x03C
    case QFVI_FIFO_CH_4:               //0x04C
    case QFVI_FIFO_CH_5:               //0x11C
    case QFVI_FIFO_CH_6:               //0x12C
    case QFVI_FIFO_CH_7:               //0x13C
    case QFVI_FIFO_CH_8:               //0x14C
    case QFVI_MONITOR_1:               //0x01D
    case QFVI_MONITOR_2:               //0x02D
    case QFVI_MONITOR_3:               //0x03D
    case QFVI_MONITOR_4:               //0x04D
    case QFVI_MONITOR_5:               //0x11D
    case QFVI_MONITOR_6:               //0x12D
    case QFVI_MONITOR_7:               //0x13D
    case QFVI_MONITOR_8:               //0x14D
    case QFVI_MISC_1:                  //0x01E
    case QFVI_MISC_2:                  //0x02E
    case QFVI_MISC_3:                  //0x03E
    case QFVI_MISC_4:                  //0x04E
    case QFVI_MISC_5:                  //0x11E
    case QFVI_MISC_6:                  //0x12E
    case QFVI_MISC_7:                  //0x13E
    case QFVI_MISC_8:                  //0x14E
    case QFVI_TEST_REG_1:              //0x01F
    case QFVI_TEST_REG_2:              //0x02F
    case QFVI_TEST_REG_3:              //0x03F
    case QFVI_TEST_REG_4:              //0x04F
    case QFVI_TEST_REG_5:              //0x11F
    case QFVI_TEST_REG_6:              //0x12F
    case QFVI_TEST_REG_7:              //0x13F
    case QFVI_TEST_REG_8:              //0x14F
    case QFVI_TDAC_DATA_1:             //0x1a0
    case QFVI_THR_CTRL_1:              //0x1a1
    case QFVI_TDAC_DATA_2:             //0x1a2
    case QFVI_THR_CTRL_2:              //0x1a3
    case QFVI_TDAC_DATA_3:             //0x1a4
    case QFVI_THR_CTRL_3:              //0x1a5
    case QFVI_TDAC_DATA_4:             //0x1a6
    case QFVI_THR_CTRL_4:              //0x1a7
    case QFVI_TDAC_DATA_5:             //0x1a8
    case QFVI_THR_CTRL_5:              //0x1a9
    case QFVI_TDAC_DATA_6:             //0x1aa
    case QFVI_THR_CTRL_6:              //0x1ab
    case QFVI_TDAC_DATA_7:             //0x1ac
    case QFVI_THR_CTRL_7:              //0x1ad
    case QFVI_TDAC_DATA_8:             //0x1ae
    case QFVI_THR_CTRL_8:              //0x1af
    // QFVI_BST_CNT_x is missing in stepBus. No more use in fpvi.
    // Translate to the dummy register FPVI::DEG_TEST_REG
    case QFVI_BST_CNT_1:               //0x06C
    case QFVI_BST_CNT_2:               //0x06D
    case QFVI_BST_CNT_3:               //0x06E
    case QFVI_BST_CNT_4:               //0x06F
    case QFVI_BST_CNT_5:               //0x16C
    case QFVI_BST_CNT_6:               //0x16D
    case QFVI_BST_CNT_7:               //0x16E
    case QFVI_BST_CNT_8:               //0x16F
      segBusRegValue = bigBusRegValue;
#if FPVI_DEBUG
  std::cout << " BigBusRegisterBus::bigBusInfo2SegBusInfo Copy bigBusRegValue to segBusRegValue." << std::endl;
#endif
      break;
    // QFVI_DEBUG_REG_xx is no used.
    case QFVI_DEBUG_REG_00:            //0x090
    case QFVI_DEBUG_REG_01:            //0x091
    case QFVI_DEBUG_REG_02:            //0x092
    case QFVI_DEBUG_REG_03:            //0x093
    case QFVI_DEBUG_REG_10:            //0x094
    case QFVI_DEBUG_REG_11:            //0x095
    case QFVI_DEBUG_REG_12:            //0x096
    case QFVI_DEBUG_REG_13:            //0x097
    case QFVI_DEBUG_REG_20:            //0x098
    case QFVI_DEBUG_REG_21:            //0x099
    case QFVI_DEBUG_REG_22:            //0x09A
    case QFVI_DEBUG_REG_23:            //0x09B
    case QFVI_DEBUG_REG_30:            //0x09C
    case QFVI_DEBUG_REG_31:            //0x09D
    case QFVI_DEBUG_REG_32:            //0x09E
    case QFVI_DEBUG_REG_33:            //0x09F
    case QFVI_DEBUG_REG_40:            //0x190
    case QFVI_DEBUG_REG_41:            //0x191
    case QFVI_DEBUG_REG_42:            //0x192
    case QFVI_DEBUG_REG_43:            //0x193
    case QFVI_DEBUG_REG_50:            //0x194
    case QFVI_DEBUG_REG_51:            //0x195
    case QFVI_DEBUG_REG_52:            //0x196
    case QFVI_DEBUG_REG_53:            //0x197
    case QFVI_DEBUG_REG_60:            //0x198
    case QFVI_DEBUG_REG_61:            //0x199
    case QFVI_DEBUG_REG_62:            //0x19A
    case QFVI_DEBUG_REG_63:            //0x19B
    case QFVI_DEBUG_REG_70:            //0x19C
    case QFVI_DEBUG_REG_71:            //0x19D
    case QFVI_DEBUG_REG_72:            //0x19E
    case QFVI_DEBUG_REG_73:            //0x19F
  std::cout << " BigBusRegisterBus::bigBusInfo2SegBusInfo Error! BigBusFunc=0x" 
    << std::hex << bigBusFunc << " is not sopported"<< std::dec << std::endl;
      break;
    // Without equal segBus register
    case QFVI_BDID:                    //0x000
    case QFVI_SYNC_DRV:                //0x00C
    case QFVI_SYNC_RCV:                //0x00D
    case QFVI_SYNC_TEST:               //0x00E
    case QFVI_SYNC_READ:               //0x00F
  std::cout << " BigBusRegisterBus::bigBusInfo2SegBusInfo Error! BigBusFunc=0x"
    << std::hex << bigBusFunc << " without equal SegBus register." << std::dec << std::endl;
    break;
    default:
  std::cout << " BigBusRegisterBus::bigBusInfo2SegBusInfo Error! Exception case. BigBusFunc=0x"
    << std::hex << bigBusFunc << std::dec <<std::endl;
      break;
  } //switch (bigBusFunc)

  // Update segBusRegValue
  segBusInfo.segBusRegValue = segBusRegValue;
}

Core::DataSequencer* BigBusRegisterBus::createDataSequencer()
{
  return seg1Bus.createDataSequencer();
}
