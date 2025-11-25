#if !defined(_DMD_MULTIWAVE_H_)
#define _DMD_MULTIWAVE_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace DMD_MULTIWAVE {
    namespace DMD {
      namespace MW_BI { 
     // Begin Module Calprom
        // Definitions for Calprom_Calprom::BI_CAL_PROM_MODE
        constexpr  XDB::REG_ADDR_TYPE BI_CAL_PROM_MODE = 0x1240;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_PROM_MODE_BI_CAL_PROM_MODE_W = 0x1;
        constexpr   int BI_CAL_PROM_MODE_BI_CAL_PROM_MODE_W_OFFSET = 0;
        constexpr   int BI_CAL_PROM_MODE_BI_CAL_PROM_MODE_W_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_PROM_MODE_BI_CAL_PROM_MODE_R = 0x2;
        constexpr   int BI_CAL_PROM_MODE_BI_CAL_PROM_MODE_R_OFFSET = 1;
        constexpr   int BI_CAL_PROM_MODE_BI_CAL_PROM_MODE_R_RESET = 0x0;
        // Definitions for Calprom_Calprom::BI_CAL_PROM_ADDR
        constexpr  XDB::REG_ADDR_TYPE BI_CAL_PROM_ADDR = 0x1244;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_PROM_ADDR_BI_CAL_PROM_ADDR = 0xfff;
        constexpr   int BI_CAL_PROM_ADDR_BI_CAL_PROM_ADDR_OFFSET = 0;
        constexpr   int BI_CAL_PROM_ADDR_BI_CAL_PROM_ADDR_RESET = 0x0;
        // Definitions for Calprom_Calprom::BI_CAL_PROM_DATA
        constexpr  XDB::REG_ADDR_TYPE BI_CAL_PROM_DATA = 0x1248;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_PROM_DATA_BI_CAL_PROM_DATA = 0xffffff;
        constexpr   int BI_CAL_PROM_DATA_BI_CAL_PROM_DATA_OFFSET = 0;
        constexpr   int BI_CAL_PROM_DATA_BI_CAL_PROM_DATA_RESET = 0x0;
        // Definitions for Calprom_Calprom::BI_CAL_PROM_STAT
        constexpr  XDB::REG_ADDR_TYPE BI_CAL_PROM_STAT = 0x124c;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WIP = 0x1;
        constexpr   int BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WIP_OFFSET = 0;
        constexpr   int BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WIP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WEL = 0x2;
        constexpr   int BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WEL_OFFSET = 1;
        constexpr   int BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_BL0 = 0x4;
        constexpr   int BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_BL0_OFFSET = 2;
        constexpr   int BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_BL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_BL1 = 0x8;
        constexpr   int BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_BL1_OFFSET = 3;
        constexpr   int BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_BL1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WPEN = 0x80;
        constexpr   int BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WPEN_OFFSET = 7;
        constexpr   int BI_CAL_PROM_STAT_BI_CAL_PROM_STAT_WPEN_RESET = 0x0;
      // End Module Calprom
      // Begin Module Channel
        // Definitions for Channel_Channel::BI_CH_MASK
        constexpr  XDB::REG_ADDR_TYPE BI_CH_MASK = 0x1040;
        constexpr   XDB::REG_MASK_TYPE BI_CH_MASK_BI_IC0_SELECT = 0x1;
        constexpr   int BI_CH_MASK_BI_IC0_SELECT_OFFSET = 0;
        constexpr   int BI_CH_MASK_BI_IC0_SELECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CH_MASK_BI_IC1_SELECT = 0x2;
        constexpr   int BI_CH_MASK_BI_IC1_SELECT_OFFSET = 1;
        constexpr   int BI_CH_MASK_BI_IC1_SELECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CH_MASK_BI_IC2_SELECT = 0x4;
        constexpr   int BI_CH_MASK_BI_IC2_SELECT_OFFSET = 2;
        constexpr   int BI_CH_MASK_BI_IC2_SELECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CH_MASK_BI_IC3_SELECT = 0x8;
        constexpr   int BI_CH_MASK_BI_IC3_SELECT_OFFSET = 3;
        constexpr   int BI_CH_MASK_BI_IC3_SELECT_RESET = 0x0;
      // End Module Channel
      // Begin Module Debug
        // Definitions for Debug_Debug::BI_REG_TEST
        constexpr  XDB::REG_ADDR_TYPE BI_REG_TEST = 0x1038;
        constexpr   XDB::REG_MASK_TYPE BI_REG_TEST_BI_REG_TEST = 0xffffffff;
        constexpr   int BI_REG_TEST_BI_REG_TEST_OFFSET = 0;
        constexpr   int BI_REG_TEST_BI_REG_TEST_RESET = 0x0;
        // Definitions for Debug_Debug::BI_STATUS
        constexpr  XDB::REG_ADDR_TYPE BI_STATUS = 0x1048;
        constexpr   XDB::REG_MASK_TYPE BI_STATUS_BI_FLOAT_ALIVE = 0x1;
        constexpr   int BI_STATUS_BI_FLOAT_ALIVE_OFFSET = 0;
        constexpr   int BI_STATUS_BI_FLOAT_ALIVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_STATUS_BI_MGT_READY0 = 0x2;
        constexpr   int BI_STATUS_BI_MGT_READY0_OFFSET = 1;
        constexpr   int BI_STATUS_BI_MGT_READY0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_STATUS_BI_MGT_READY1 = 0x4;
        constexpr   int BI_STATUS_BI_MGT_READY1_OFFSET = 2;
        constexpr   int BI_STATUS_BI_MGT_READY1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_STATUS_BI_MGT_READY2 = 0x8;
        constexpr   int BI_STATUS_BI_MGT_READY2_OFFSET = 3;
        constexpr   int BI_STATUS_BI_MGT_READY2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_STATUS_BI_MGT_READY3 = 0x10;
        constexpr   int BI_STATUS_BI_MGT_READY3_OFFSET = 4;
        constexpr   int BI_STATUS_BI_MGT_READY3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_STATUS_BI_ALL_MGT_READY = 0x20;
        constexpr   int BI_STATUS_BI_ALL_MGT_READY_OFFSET = 5;
        constexpr   int BI_STATUS_BI_ALL_MGT_READY_RESET = 0x0;
        // Definitions for Debug_Debug::BI_TRG_IC_READ
        constexpr  XDB::REG_ADDR_TYPE BI_TRG_IC_READ = 0x10a0;
        constexpr   XDB::REG_MASK_TYPE BI_TRG_IC_READ_BI_TRG_IC_READ = 0xffffffff;
        constexpr   int BI_TRG_IC_READ_BI_TRG_IC_READ_OFFSET = 0;
        constexpr   int BI_TRG_IC_READ_BI_TRG_IC_READ_RESET = 0x0;
        // Definitions for Debug_Debug::BI_TRG_BP_READ
        constexpr  XDB::REG_ADDR_TYPE BI_TRG_BP_READ = 0x10b0;
        constexpr   XDB::REG_MASK_TYPE BI_TRG_BP_READ_BI_TRG_BP_READ = 0x3fffffff;
        constexpr   int BI_TRG_BP_READ_BI_TRG_BP_READ_OFFSET = 0;
        constexpr   int BI_TRG_BP_READ_BI_TRG_BP_READ_RESET = 0x0;
        // Definitions for Debug_Debug::BI_TRG_PULSE
        constexpr  XDB::REG_ADDR_TYPE BI_TRG_PULSE = 0x10b4;
        constexpr   XDB::REG_MASK_TYPE BI_TRG_PULSE_BI_TRG_PULSE = 0xfffff;
        constexpr   int BI_TRG_PULSE_BI_TRG_PULSE_OFFSET = 0;
        constexpr   int BI_TRG_PULSE_BI_TRG_PULSE_RESET = 0x0;
        // Definitions for Debug_Debug::BI_TRG_RSFF
        constexpr  XDB::REG_ADDR_TYPE BI_TRG_RSFF = 0x10b8;
        constexpr   XDB::REG_MASK_TYPE BI_TRG_RSFF_BI_TRG_RSFF = 0xfffff;
        constexpr   int BI_TRG_RSFF_BI_TRG_RSFF_OFFSET = 0;
        constexpr   int BI_TRG_RSFF_BI_TRG_RSFF_RESET = 0x0;
        // Definitions for Debug_Debug::BI_MGT0_ADDR_CNT
        constexpr  XDB::REG_ADDR_TYPE BI_MGT0_ADDR_CNT = 0x10c8;
        constexpr   XDB::REG_MASK_TYPE BI_MGT0_ADDR_CNT_BI_MGT0_ADDR_CNT = 0xfffff;
        constexpr   int BI_MGT0_ADDR_CNT_BI_MGT0_ADDR_CNT_OFFSET = 0;
        constexpr   int BI_MGT0_ADDR_CNT_BI_MGT0_ADDR_CNT_RESET = 0x0;
        // Definitions for Debug_Debug::BI_MGT0_DATA_CNT
        constexpr  XDB::REG_ADDR_TYPE BI_MGT0_DATA_CNT = 0x10cc;
        constexpr   XDB::REG_MASK_TYPE BI_MGT0_DATA_CNT_BI_MGT0_DATA_CNT = 0xfffff;
        constexpr   int BI_MGT0_DATA_CNT_BI_MGT0_DATA_CNT_OFFSET = 0;
        constexpr   int BI_MGT0_DATA_CNT_BI_MGT0_DATA_CNT_RESET = 0x0;
        // Definitions for Debug_Debug::BI_MGT0_ADDR
        constexpr  XDB::REG_ADDR_TYPE BI_MGT0_ADDR = 0x10c0;
        constexpr   XDB::REG_MASK_TYPE BI_MGT0_ADDR_BI_MGT0_ADDR = 0xfffff;
        constexpr   int BI_MGT0_ADDR_BI_MGT0_ADDR_OFFSET = 0;
        constexpr   int BI_MGT0_ADDR_BI_MGT0_ADDR_RESET = 0x0;
        // Definitions for Debug_Debug::BI_MGT0_DATA
        constexpr  XDB::REG_ADDR_TYPE BI_MGT0_DATA = 0x10c4;
        constexpr   XDB::REG_MASK_TYPE BI_MGT0_DATA_BI_MGT0_DATA = 0xfffff;
        constexpr   int BI_MGT0_DATA_BI_MGT0_DATA_OFFSET = 0;
        constexpr   int BI_MGT0_DATA_BI_MGT0_DATA_RESET = 0x0;
      // End Module Debug
      // Begin Module JTAG
        // Definitions for JTAG_JTAG::BI_JTAG_IF_VER
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_IF_VER = 0x1200;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_IF_VER_BI_JTAG_IF_VER = 0xffff;
        constexpr   int BI_JTAG_IF_VER_BI_JTAG_IF_VER_OFFSET = 0;
        constexpr   int BI_JTAG_IF_VER_BI_JTAG_IF_VER_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_CSR
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_CSR = 0x1204;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_CSR_BI_JTAG_CSR_TRIG = 0x1;
        constexpr   int BI_JTAG_CSR_BI_JTAG_CSR_TRIG_OFFSET = 0;
        constexpr   int BI_JTAG_CSR_BI_JTAG_CSR_TRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_CSR_BI_JTAG_CSR_STAT = 0x7ff;
        constexpr   int BI_JTAG_CSR_BI_JTAG_CSR_STAT_OFFSET = 0;
        constexpr   int BI_JTAG_CSR_BI_JTAG_CSR_STAT_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_TMS
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_TMS = 0x1208;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_TMS_BI_JTAG_TMS = 0xffffffff;
        constexpr   int BI_JTAG_TMS_BI_JTAG_TMS_OFFSET = 0;
        constexpr   int BI_JTAG_TMS_BI_JTAG_TMS_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_TDI
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_TDI = 0x120c;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_TDI_BI_JTAG_TDI = 0xffffffff;
        constexpr   int BI_JTAG_TDI_BI_JTAG_TDI_OFFSET = 0;
        constexpr   int BI_JTAG_TDI_BI_JTAG_TDI_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_TDO
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_TDO = 0x1210;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_TDO_BI_JTAG_TDO = 0xffffffff;
        constexpr   int BI_JTAG_TDO_BI_JTAG_TDO_OFFSET = 0;
        constexpr   int BI_JTAG_TDO_BI_JTAG_TDO_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_TCK
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_TCK = 0x1214;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_TCK_BI_JTAG_TCK = 0x1ff;
        constexpr   int BI_JTAG_TCK_BI_JTAG_TCK_OFFSET = 0;
        constexpr   int BI_JTAG_TCK_BI_JTAG_TCK_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_PORT
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_PORT = 0x1218;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_PORT_BI_JTAG_PORT = 0x1;
        constexpr   int BI_JTAG_PORT_BI_JTAG_PORT_OFFSET = 0;
        constexpr   int BI_JTAG_PORT_BI_JTAG_PORT_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_BIT_CNT
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_BIT_CNT = 0x121c;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_BIT_CNT_BI_JTAG_BIT_CNT = 0x1f;
        constexpr   int BI_JTAG_BIT_CNT_BI_JTAG_BIT_CNT_OFFSET = 0;
        constexpr   int BI_JTAG_BIT_CNT_BI_JTAG_BIT_CNT_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_MODE
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_MODE = 0x1220;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_MODE_BI_JTAG_MODE = 0x1;
        constexpr   int BI_JTAG_MODE_BI_JTAG_MODE_OFFSET = 0;
        constexpr   int BI_JTAG_MODE_BI_JTAG_MODE_RESET = 0x0;
      // End Module JTAG
      // Begin Module Localbus
        // Definitions for Localbus_Localbus::BI_READ_WRITE_CNT
        constexpr  XDB::REG_ADDR_TYPE BI_READ_WRITE_CNT = 0x24;
        constexpr   XDB::REG_MASK_TYPE BI_READ_WRITE_CNT_BI_READ_CNT = 0xffff;
        constexpr   int BI_READ_WRITE_CNT_BI_READ_CNT_OFFSET = 0;
        constexpr   int BI_READ_WRITE_CNT_BI_READ_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_READ_WRITE_CNT_BI_WRITE_CNT = 0xffff0000;
        constexpr   int BI_READ_WRITE_CNT_BI_WRITE_CNT_OFFSET = 16;
        constexpr   int BI_READ_WRITE_CNT_BI_WRITE_CNT_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_TIMEOUT_INFO
        constexpr  XDB::REG_ADDR_TYPE BI_TIMEOUT_INFO = 0x28;
        constexpr   XDB::REG_MASK_TYPE BI_TIMEOUT_INFO_BI_TIMEOUT_WR_ADDR = 0xffffff;
        constexpr   int BI_TIMEOUT_INFO_BI_TIMEOUT_WR_ADDR_OFFSET = 0;
        constexpr   int BI_TIMEOUT_INFO_BI_TIMEOUT_WR_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TIMEOUT_INFO_BI_WRITE_TIMEOUT_CNT = 0xf000000;
        constexpr   int BI_TIMEOUT_INFO_BI_WRITE_TIMEOUT_CNT_OFFSET = 24;
        constexpr   int BI_TIMEOUT_INFO_BI_WRITE_TIMEOUT_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TIMEOUT_INFO_BI_READ_TIMEOUT_CNT = 0xf0000000;
        constexpr   int BI_TIMEOUT_INFO_BI_READ_TIMEOUT_CNT_OFFSET = 28;
        constexpr   int BI_TIMEOUT_INFO_BI_READ_TIMEOUT_CNT_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_CLK50_DEL_CNT
        constexpr  XDB::REG_ADDR_TYPE BI_CLK50_DEL_CNT = 0x2c;
        constexpr   XDB::REG_MASK_TYPE BI_CLK50_DEL_CNT_BI_CLK50_DEL_CNT = 0xf;
        constexpr   int BI_CLK50_DEL_CNT_BI_CLK50_DEL_CNT_OFFSET = 0;
        constexpr   int BI_CLK50_DEL_CNT_BI_CLK50_DEL_CNT_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_MASTER_PHYS_ADDR
        constexpr  XDB::REG_ADDR_TYPE BI_MASTER_PHYS_ADDR = 0x1c0;
        constexpr   XDB::REG_MASK_TYPE BI_MASTER_PHYS_ADDR_BI_MASTER_PHYS_ADDR = 0xffffffff;
        constexpr   int BI_MASTER_PHYS_ADDR_BI_MASTER_PHYS_ADDR_OFFSET = 0;
        constexpr   int BI_MASTER_PHYS_ADDR_BI_MASTER_PHYS_ADDR_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_MASTER_CURR_ADDR
        constexpr  XDB::REG_ADDR_TYPE BI_MASTER_CURR_ADDR = 0x1c4;
        constexpr   XDB::REG_MASK_TYPE BI_MASTER_CURR_ADDR_BI_MASTER_CURR_ADDR = 0xffffffff;
        constexpr   int BI_MASTER_CURR_ADDR_BI_MASTER_CURR_ADDR_OFFSET = 0;
        constexpr   int BI_MASTER_CURR_ADDR_BI_MASTER_CURR_ADDR_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_MASTER_CSR0
        constexpr  XDB::REG_ADDR_TYPE BI_MASTER_CSR0 = 0x1c8;
        constexpr   XDB::REG_MASK_TYPE BI_MASTER_CSR0_BI_MASTER_ENA = 0x1;
        constexpr   int BI_MASTER_CSR0_BI_MASTER_ENA_OFFSET = 0;
        constexpr   int BI_MASTER_CSR0_BI_MASTER_ENA_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_BURST_PAGE_CSR0
        constexpr  XDB::REG_ADDR_TYPE BI_BURST_PAGE_CSR0 = 0x1d0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_CSR0_BI_BURST_PAGE_RST = 0x1;
        constexpr   int BI_BURST_PAGE_CSR0_BI_BURST_PAGE_RST_OFFSET = 0;
        constexpr   int BI_BURST_PAGE_CSR0_BI_BURST_PAGE_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_CSR0_BI_BURST_PAGE_FORCE_FLUSH = 0x2;
        constexpr   int BI_BURST_PAGE_CSR0_BI_BURST_PAGE_FORCE_FLUSH_OFFSET = 1;
        constexpr   int BI_BURST_PAGE_CSR0_BI_BURST_PAGE_FORCE_FLUSH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_CSR0_BI_BURST_PAGE_DEST_AUTOINC = 0x4;
        constexpr   int BI_BURST_PAGE_CSR0_BI_BURST_PAGE_DEST_AUTOINC_OFFSET = 2;
        constexpr   int BI_BURST_PAGE_CSR0_BI_BURST_PAGE_DEST_AUTOINC_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_BURST_PAGE_DEST_ADDR
        constexpr  XDB::REG_ADDR_TYPE BI_BURST_PAGE_DEST_ADDR = 0x1d4;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_DEST_ADDR_BI_BURST_PAGE_DEST_ADDR = 0xffffff;
        constexpr   int BI_BURST_PAGE_DEST_ADDR_BI_BURST_PAGE_DEST_ADDR_OFFSET = 0;
        constexpr   int BI_BURST_PAGE_DEST_ADDR_BI_BURST_PAGE_DEST_ADDR_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_BURST_PAGE_INFO1
        constexpr  XDB::REG_ADDR_TYPE BI_BURST_PAGE_INFO1 = 0x1d8;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO1_BI_BURST_PAGE_NUM = 0xf000000;
        constexpr   int BI_BURST_PAGE_INFO1_BI_BURST_PAGE_NUM_OFFSET = 24;
        constexpr   int BI_BURST_PAGE_INFO1_BI_BURST_PAGE_NUM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO1_BI_BURST_PAGE_BASE_ADDR = 0xffffff;
        constexpr   int BI_BURST_PAGE_INFO1_BI_BURST_PAGE_BASE_ADDR_OFFSET = 0;
        constexpr   int BI_BURST_PAGE_INFO1_BI_BURST_PAGE_BASE_ADDR_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_BURST_PAGE_INFO2
        constexpr  XDB::REG_ADDR_TYPE BI_BURST_PAGE_INFO2 = 0x1dc;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE0_STATE = 0x3;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE0_STATE_OFFSET = 0;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE0_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE1_STATE = 0xc;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE1_STATE_OFFSET = 2;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE1_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE2_STATE = 0x30;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE2_STATE_OFFSET = 4;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE2_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE3_STATE = 0xc0;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE3_STATE_OFFSET = 6;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE3_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE4_STATE = 0x300;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE4_STATE_OFFSET = 8;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE4_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE5_STATE = 0xc00;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE5_STATE_OFFSET = 10;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE5_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE6_STATE = 0x3000;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE6_STATE_OFFSET = 12;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE6_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE7_STATE = 0xc000;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE7_STATE_OFFSET = 14;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE7_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE8_STATE = 0x30000;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE8_STATE_OFFSET = 16;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE8_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE9_STATE = 0xc0000;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE9_STATE_OFFSET = 18;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE9_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE10_STATE = 0x300000;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE10_STATE_OFFSET = 20;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE10_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE11_STATE = 0xc00000;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE11_STATE_OFFSET = 22;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE11_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE12_STATE = 0x3000000;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE12_STATE_OFFSET = 24;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE12_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE13_STATE = 0xc000000;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE13_STATE_OFFSET = 26;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE13_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE14_STATE = 0x30000000;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE14_STATE_OFFSET = 28;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE14_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BURST_PAGE_INFO2_BI_BURST_PAGE15_STATE = 0xc0000000;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE15_STATE_OFFSET = 30;
        constexpr   int BI_BURST_PAGE_INFO2_BI_BURST_PAGE15_STATE_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_MASTER_BURST_LEN
        constexpr  XDB::REG_ADDR_TYPE BI_MASTER_BURST_LEN = 0x1f4;
        constexpr   XDB::REG_MASK_TYPE BI_MASTER_BURST_LEN_BI_MASTER_BURST_LEN = 0xf;
        constexpr   int BI_MASTER_BURST_LEN_BI_MASTER_BURST_LEN_OFFSET = 0;
        constexpr   int BI_MASTER_BURST_LEN_BI_MASTER_BURST_LEN_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_MASTER_TEST_REG
        constexpr  XDB::REG_ADDR_TYPE BI_MASTER_TEST_REG = 0x1f8;
        constexpr   XDB::REG_MASK_TYPE BI_MASTER_TEST_REG_BI_MASTER_TEST_REG_VAL = 0x7fffffff;
        constexpr   int BI_MASTER_TEST_REG_BI_MASTER_TEST_REG_VAL_OFFSET = 0;
        constexpr   int BI_MASTER_TEST_REG_BI_MASTER_TEST_REG_VAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_MASTER_TEST_REG_BI_MASTER_FORCE_SB = 0x80000000;
        constexpr   int BI_MASTER_TEST_REG_BI_MASTER_FORCE_SB_OFFSET = 31;
        constexpr   int BI_MASTER_TEST_REG_BI_MASTER_FORCE_SB_RESET = 0x0;
        // Definitions for Localbus_Localbus::BI_MASTER_TEST_REG2
        constexpr  XDB::REG_ADDR_TYPE BI_MASTER_TEST_REG2 = 0x1fc;
        constexpr   XDB::REG_MASK_TYPE BI_MASTER_TEST_REG2_BI_MASTER_TEST_REG2 = 0x1ffffff;
        constexpr   int BI_MASTER_TEST_REG2_BI_MASTER_TEST_REG2_OFFSET = 0;
        constexpr   int BI_MASTER_TEST_REG2_BI_MASTER_TEST_REG2_RESET = 0x0;
      // End Module Localbus
      // Begin Module Status
        // Definitions for Status_Status::BI_TEMP5_IIC
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP5_IIC = 0x1050;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_RWN = 0x1;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_RWN_OFFSET = 0;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_RWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_POINTER_REG = 0xff00;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_POINTER_REG_OFFSET = 8;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_POINTER_REG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_DATA = 0xff0000;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_DATA_OFFSET = 16;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_WRITE_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP5_IIC_BI_TEMP5_IIC_READ_DEVICE_ADDR = 0xfe;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_READ_DEVICE_ADDR_OFFSET = 1;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_READ_DEVICE_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP5_IIC_BI_TEMP5_IIC_READ_DEVICE_DATA = 0xff0000;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_READ_DEVICE_DATA_OFFSET = 16;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_READ_DEVICE_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP5_IIC_BI_TEMP5_IIC_READ_WR_BUSY = 0x1000000;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_READ_WR_BUSY_OFFSET = 24;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_READ_WR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP5_IIC_BI_TEMP5_IIC_READ_RD_BUSY = 0x2000000;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_READ_RD_BUSY_OFFSET = 25;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_READ_RD_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP5_IIC_BI_TEMP5_IIC_READ_INITIALIZED = 0x4000000;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_READ_INITIALIZED_OFFSET = 26;
        constexpr   int BI_TEMP5_IIC_BI_TEMP5_IIC_READ_INITIALIZED_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP1_SENSOR
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP1_SENSOR = 0x1100;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP1_SENSOR_BI_TEMP1_SENSOR = 0xff80;
        constexpr   int BI_TEMP1_SENSOR_BI_TEMP1_SENSOR_OFFSET = 7;
        constexpr   int BI_TEMP1_SENSOR_BI_TEMP1_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP1_CFG
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP1_CFG = 0x1104;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP1_CFG_BI_TEMP1_CFG = 0xff;
        constexpr   int BI_TEMP1_CFG_BI_TEMP1_CFG_OFFSET = 0;
        constexpr   int BI_TEMP1_CFG_BI_TEMP1_CFG_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP1_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP1_LOW_LIMIT = 0x1108;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP1_LOW_LIMIT_BI_TEMP1_LOW_LIMIT = 0xff80;
        constexpr   int BI_TEMP1_LOW_LIMIT_BI_TEMP1_LOW_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP1_LOW_LIMIT_BI_TEMP1_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP1_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP1_HIGH_LIMIT = 0x110c;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP1_HIGH_LIMIT_BI_TEMP1_HIGH_LIMIT = 0xff80;
        constexpr   int BI_TEMP1_HIGH_LIMIT_BI_TEMP1_HIGH_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP1_HIGH_LIMIT_BI_TEMP1_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP2_SENSOR
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP2_SENSOR = 0x1110;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP2_SENSOR_BI_TEMP2_SENSOR = 0xff80;
        constexpr   int BI_TEMP2_SENSOR_BI_TEMP2_SENSOR_OFFSET = 7;
        constexpr   int BI_TEMP2_SENSOR_BI_TEMP2_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP2_CFG
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP2_CFG = 0x1114;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP2_CFG_BI_TEMP2_CFG = 0xff;
        constexpr   int BI_TEMP2_CFG_BI_TEMP2_CFG_OFFSET = 0;
        constexpr   int BI_TEMP2_CFG_BI_TEMP2_CFG_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP2_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP2_LOW_LIMIT = 0x1118;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP2_LOW_LIMIT_BI_TEMP2_LOW_LIMIT = 0xff80;
        constexpr   int BI_TEMP2_LOW_LIMIT_BI_TEMP2_LOW_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP2_LOW_LIMIT_BI_TEMP2_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP2_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP2_HIGH_LIMIT = 0x111c;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP2_HIGH_LIMIT_BI_TEMP2_HIGH_LIMIT = 0xff80;
        constexpr   int BI_TEMP2_HIGH_LIMIT_BI_TEMP2_HIGH_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP2_HIGH_LIMIT_BI_TEMP2_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP3_SENSOR
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP3_SENSOR = 0x1120;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP3_SENSOR_BI_TEMP3_SENSOR = 0xff80;
        constexpr   int BI_TEMP3_SENSOR_BI_TEMP3_SENSOR_OFFSET = 7;
        constexpr   int BI_TEMP3_SENSOR_BI_TEMP3_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP3_CFG
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP3_CFG = 0x1124;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP3_CFG_BI_TEMP3_CFG = 0xff;
        constexpr   int BI_TEMP3_CFG_BI_TEMP3_CFG_OFFSET = 0;
        constexpr   int BI_TEMP3_CFG_BI_TEMP3_CFG_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP3_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP3_LOW_LIMIT = 0x1128;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP3_LOW_LIMIT_BI_TEMP3_LOW_LIMIT = 0xff80;
        constexpr   int BI_TEMP3_LOW_LIMIT_BI_TEMP3_LOW_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP3_LOW_LIMIT_BI_TEMP3_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP3_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP3_HIGH_LIMIT = 0x112c;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP3_HIGH_LIMIT_BI_TEMP3_HIGH_LIMIT = 0xff80;
        constexpr   int BI_TEMP3_HIGH_LIMIT_BI_TEMP3_HIGH_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP3_HIGH_LIMIT_BI_TEMP3_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP4_SENSOR
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP4_SENSOR = 0x1130;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP4_SENSOR_BI_TEMP4_SENSOR = 0xff80;
        constexpr   int BI_TEMP4_SENSOR_BI_TEMP4_SENSOR_OFFSET = 7;
        constexpr   int BI_TEMP4_SENSOR_BI_TEMP4_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP4_CFG
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP4_CFG = 0x1134;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP4_CFG_BI_TEMP4_CFG = 0xff;
        constexpr   int BI_TEMP4_CFG_BI_TEMP4_CFG_OFFSET = 0;
        constexpr   int BI_TEMP4_CFG_BI_TEMP4_CFG_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP4_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP4_LOW_LIMIT = 0x1138;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP4_LOW_LIMIT_BI_TEMP4_LOW_LIMIT = 0xff80;
        constexpr   int BI_TEMP4_LOW_LIMIT_BI_TEMP4_LOW_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP4_LOW_LIMIT_BI_TEMP4_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP4_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP4_HIGH_LIMIT = 0x113c;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP4_HIGH_LIMIT_BI_TEMP4_HIGH_LIMIT = 0xff80;
        constexpr   int BI_TEMP4_HIGH_LIMIT_BI_TEMP4_HIGH_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP4_HIGH_LIMIT_BI_TEMP4_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_OVR_TEMP
        constexpr  XDB::REG_ADDR_TYPE BI_OVR_TEMP = 0x1140;
        constexpr   XDB::REG_MASK_TYPE BI_OVR_TEMP_BI_OVR_TEMP = 0xf;
        constexpr   int BI_OVR_TEMP_BI_OVR_TEMP_OFFSET = 0;
        constexpr   int BI_OVR_TEMP_BI_OVR_TEMP_RESET = 0x0;
        // Definitions for Status_Status::BI_ALARM
        constexpr  XDB::REG_ADDR_TYPE BI_ALARM = 0x1310;
        constexpr   XDB::REG_MASK_TYPE BI_ALARM_BI_ALARM_OVR_TEMP = 0xf;
        constexpr   int BI_ALARM_BI_ALARM_OVR_TEMP_OFFSET = 0;
        constexpr   int BI_ALARM_BI_ALARM_OVR_TEMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ALARM_BI_ALARM_SUPPLY = 0x10;
        constexpr   int BI_ALARM_BI_ALARM_SUPPLY_OFFSET = 4;
        constexpr   int BI_ALARM_BI_ALARM_SUPPLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ALARM_BI_ALARM_GND = 0x60;
        constexpr   int BI_ALARM_BI_ALARM_GND_OFFSET = 5;
        constexpr   int BI_ALARM_BI_ALARM_GND_RESET = 0x0;
        // Definitions for Status_Status::BI_ALARM_STORE
        constexpr  XDB::REG_ADDR_TYPE BI_ALARM_STORE = 0x1314;
        constexpr   XDB::REG_MASK_TYPE BI_ALARM_STORE_BI_ALARM_STORE_OVR_TEMP = 0xf;
        constexpr   int BI_ALARM_STORE_BI_ALARM_STORE_OVR_TEMP_OFFSET = 0;
        constexpr   int BI_ALARM_STORE_BI_ALARM_STORE_OVR_TEMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ALARM_STORE_BI_ALARM_STORE_SUPPLY = 0x10;
        constexpr   int BI_ALARM_STORE_BI_ALARM_STORE_SUPPLY_OFFSET = 4;
        constexpr   int BI_ALARM_STORE_BI_ALARM_STORE_SUPPLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ALARM_STORE_BI_ALARM_STORE_GND = 0x60;
        constexpr   int BI_ALARM_STORE_BI_ALARM_STORE_GND_OFFSET = 5;
        constexpr   int BI_ALARM_STORE_BI_ALARM_STORE_GND_RESET = 0x0;
        // Definitions for Status_Status::BI_SUM_ALARM_EN
        constexpr  XDB::REG_ADDR_TYPE BI_SUM_ALARM_EN = 0x1318;
        constexpr   XDB::REG_MASK_TYPE BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_OVR_TEMP = 0xf;
        constexpr   int BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_OVR_TEMP_OFFSET = 0;
        constexpr   int BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_OVR_TEMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_SUPPLY = 0x10;
        constexpr   int BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_SUPPLY_OFFSET = 4;
        constexpr   int BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_SUPPLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_GND = 0x60;
        constexpr   int BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_GND_OFFSET = 5;
        constexpr   int BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_GND_RESET = 0x0;
        // Definitions for Status_Status::BI_SUM_STORE_EN
        constexpr  XDB::REG_ADDR_TYPE BI_SUM_STORE_EN = 0x131c;
        constexpr   XDB::REG_MASK_TYPE BI_SUM_STORE_EN_BI_SUM_STORE_EN_OVR_TEMP = 0xf;
        constexpr   int BI_SUM_STORE_EN_BI_SUM_STORE_EN_OVR_TEMP_OFFSET = 0;
        constexpr   int BI_SUM_STORE_EN_BI_SUM_STORE_EN_OVR_TEMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUM_STORE_EN_BI_SUM_STORE_EN_SUPPLY = 0x10;
        constexpr   int BI_SUM_STORE_EN_BI_SUM_STORE_EN_SUPPLY_OFFSET = 4;
        constexpr   int BI_SUM_STORE_EN_BI_SUM_STORE_EN_SUPPLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUM_STORE_EN_BI_SUM_STORE_EN_GND = 0x60;
        constexpr   int BI_SUM_STORE_EN_BI_SUM_STORE_EN_GND_OFFSET = 5;
        constexpr   int BI_SUM_STORE_EN_BI_SUM_STORE_EN_GND_RESET = 0x0;
        // Definitions for Status_Status::BI_STORE_ALARM_EN
        constexpr  XDB::REG_ADDR_TYPE BI_STORE_ALARM_EN = 0x1320;
        constexpr   XDB::REG_MASK_TYPE BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_OVR_TEMP = 0xf;
        constexpr   int BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_OVR_TEMP_OFFSET = 0;
        constexpr   int BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_OVR_TEMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_SUPPLY = 0x10;
        constexpr   int BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_SUPPLY_OFFSET = 4;
        constexpr   int BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_SUPPLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_GND = 0x60;
        constexpr   int BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_GND_OFFSET = 5;
        constexpr   int BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_GND_RESET = 0x0;
        // Definitions for Status_Status::BI_CLEAR_ALARMS
        constexpr  XDB::REG_ADDR_TYPE BI_CLEAR_ALARMS = 0x1324;
        constexpr   XDB::REG_MASK_TYPE BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_OVR_TEMP = 0xf;
        constexpr   int BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_OVR_TEMP_OFFSET = 0;
        constexpr   int BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_OVR_TEMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_SUPPLY = 0x10;
        constexpr   int BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_SUPPLY_OFFSET = 4;
        constexpr   int BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_SUPPLY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_GND = 0x60;
        constexpr   int BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_GND_OFFSET = 5;
        constexpr   int BI_CLEAR_ALARMS_BI_CLEAR_ALARMS_GND_RESET = 0x0;
      // End Module Status
      // Begin Module System
        // Definitions for System_System::BI_REV_LEGACY
        constexpr  XDB::REG_ADDR_TYPE BI_REV_LEGACY = 0x30;
        constexpr   XDB::REG_MASK_TYPE BI_REV_LEGACY_BI_REV_LEGACY = 0xffffffff;
        constexpr   int BI_REV_LEGACY_BI_REV_LEGACY_OFFSET = 0;
        constexpr   int BI_REV_LEGACY_BI_REV_LEGACY_RESET = 0x0;
        // Definitions for System_System::BI_REV
        constexpr  XDB::REG_ADDR_TYPE BI_REV = 0x1030;
        constexpr   XDB::REG_MASK_TYPE BI_REV_BI_REV_BOARD_REV = 0xf;
        constexpr   int BI_REV_BI_REV_BOARD_REV_OFFSET = 0;
        constexpr   int BI_REV_BI_REV_BOARD_REV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_REV_BI_REV_SLOT_NUMBER = 0xf000000;
        constexpr   int BI_REV_BI_REV_SLOT_NUMBER_OFFSET = 24;
        constexpr   int BI_REV_BI_REV_SLOT_NUMBER_RESET = 0x0;
        // Definitions for System_System::BI_PLD_VER
        constexpr  XDB::REG_ADDR_TYPE BI_PLD_VER = 0x1034;
        constexpr   XDB::REG_MASK_TYPE BI_PLD_VER_BI_PLD_VER_SEL = 0xf;
        constexpr   int BI_PLD_VER_BI_PLD_VER_SEL_OFFSET = 0;
        constexpr   int BI_PLD_VER_BI_PLD_VER_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_PLD_VER_BI_PLD_VER_RB = 0xffff;
        constexpr   int BI_PLD_VER_BI_PLD_VER_RB_OFFSET = 0;
        constexpr   int BI_PLD_VER_BI_PLD_VER_RB_RESET = 0x0;
        // Definitions for System_System::BI_RST
        constexpr  XDB::REG_ADDR_TYPE BI_RST = 0x1074;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_RESET_IF = 0x1;
        constexpr   int BI_RST_BI_RST_RESET_IF_OFFSET = 0;
        constexpr   int BI_RST_BI_RST_RESET_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_INIT_REG_IF = 0x2;
        constexpr   int BI_RST_BI_RST_INIT_REG_IF_OFFSET = 1;
        constexpr   int BI_RST_BI_RST_INIT_REG_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_INIT_OPT_IF = 0x4;
        constexpr   int BI_RST_BI_RST_INIT_OPT_IF_OFFSET = 2;
        constexpr   int BI_RST_BI_RST_INIT_OPT_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_WAIT_POW = 0x8;
        constexpr   int BI_RST_BI_RST_WAIT_POW_OFFSET = 3;
        constexpr   int BI_RST_BI_RST_WAIT_POW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_RESET_F = 0x10;
        constexpr   int BI_RST_BI_RST_RESET_F_OFFSET = 4;
        constexpr   int BI_RST_BI_RST_RESET_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_INIT_REG_F = 0x20;
        constexpr   int BI_RST_BI_RST_INIT_REG_F_OFFSET = 5;
        constexpr   int BI_RST_BI_RST_INIT_REG_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_INIT_OPT_F = 0x40;
        constexpr   int BI_RST_BI_RST_INIT_OPT_F_OFFSET = 6;
        constexpr   int BI_RST_BI_RST_INIT_OPT_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_RDY = 0x80;
        constexpr   int BI_RST_BI_RST_RDY_OFFSET = 7;
        constexpr   int BI_RST_BI_RST_RDY_RESET = 0x0;
        // Definitions for System_System::BI_CONNECT_GND
        constexpr  XDB::REG_ADDR_TYPE BI_CONNECT_GND = 0x1328;
        constexpr   XDB::REG_MASK_TYPE BI_CONNECT_GND_BI_CONNECT_GND = 0x1;
        constexpr   int BI_CONNECT_GND_BI_CONNECT_GND_OFFSET = 0;
        constexpr   int BI_CONNECT_GND_BI_CONNECT_GND_RESET = 0x0;
        // Definitions for System_System::BI_CAL_RLYS
        constexpr  XDB::REG_ADDR_TYPE BI_CAL_RLYS = 0x19d0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_RLYS_BI_CAL_RLYS_HI_GUARD = 0x1;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_HI_GUARD_OFFSET = 0;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_HI_GUARD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_RLYS_BI_CAL_RLYS_LO_GUARD = 0x2;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_LO_GUARD_OFFSET = 1;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_LO_GUARD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_RLYS_BI_CAL_RLYS_FH = 0x4;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_FH_OFFSET = 2;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_FH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_RLYS_BI_CAL_RLYS_FL = 0x8;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_FL_OFFSET = 3;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_FL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_RLYS_BI_CAL_RLYS_SL = 0x10;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_SL_OFFSET = 4;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_SL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_RLYS_BI_CAL_RLYS_SH = 0x20;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_SH_OFFSET = 5;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_SH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_RLYS_BI_CAL_RLYS_LO_F_AGND = 0x40;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_LO_F_AGND_OFFSET = 6;
        constexpr   int BI_CAL_RLYS_BI_CAL_RLYS_LO_F_AGND_RESET = 0x0;
      // End Module System
      // Begin Module Supply
        // Definitions for Supply_Supply::BI_SUP_MON_TRSH_33_48
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_MON_TRSH_33_48 = 0x1600;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_MON_TRSH_33_48_BI_SUP_MON_TRSH_33_48_MIN = 0xfff;
        constexpr   int BI_SUP_MON_TRSH_33_48_BI_SUP_MON_TRSH_33_48_MIN_OFFSET = 0;
        constexpr   int BI_SUP_MON_TRSH_33_48_BI_SUP_MON_TRSH_33_48_MIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_MON_TRSH_33_48_BI_SUP_MON_TRSH_33_48_MAX = 0xfff000;
        constexpr   int BI_SUP_MON_TRSH_33_48_BI_SUP_MON_TRSH_33_48_MAX_OFFSET = 12;
        constexpr   int BI_SUP_MON_TRSH_33_48_BI_SUP_MON_TRSH_33_48_MAX_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_MEAS_33_48
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_MEAS_33_48 = 0x1680;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_MEAS_33_48_BI_SUP_MEAS_33_48 = 0xfff;
        constexpr   int BI_SUP_MEAS_33_48_BI_SUP_MEAS_33_48_OFFSET = 0;
        constexpr   int BI_SUP_MEAS_33_48_BI_SUP_MEAS_33_48_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_STO_33_48
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_STO_33_48 = 0x1700;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_STO_33_48_BI_SUP_STO_33_48 = 0xfff;
        constexpr   int BI_SUP_STO_33_48_BI_SUP_STO_33_48_OFFSET = 0;
        constexpr   int BI_SUP_STO_33_48_BI_SUP_STO_33_48_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_ALARM_33_48
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_ALARM_33_48 = 0x1780;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_ALARM_33_48_BI_SUP_ALARM_33_48 = 0xffff;
        constexpr   int BI_SUP_ALARM_33_48_BI_SUP_ALARM_33_48_OFFSET = 0;
        constexpr   int BI_SUP_ALARM_33_48_BI_SUP_ALARM_33_48_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_MON_TRSH_1_32
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_MON_TRSH_1_32 = 0x1800;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_MON_TRSH_1_32_BI_SUP_MON_TRSH_1_32_MIN = 0xfff;
        constexpr   int BI_SUP_MON_TRSH_1_32_BI_SUP_MON_TRSH_1_32_MIN_OFFSET = 0;
        constexpr   int BI_SUP_MON_TRSH_1_32_BI_SUP_MON_TRSH_1_32_MIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_MON_TRSH_1_32_BI_SUP_MON_TRSH_1_32_MAX = 0xfff000;
        constexpr   int BI_SUP_MON_TRSH_1_32_BI_SUP_MON_TRSH_1_32_MAX_OFFSET = 12;
        constexpr   int BI_SUP_MON_TRSH_1_32_BI_SUP_MON_TRSH_1_32_MAX_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_MEAS_1_32
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_MEAS_1_32 = 0x1880;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_MEAS_1_32_BI_SUP_MEAS_1_32 = 0xfff;
        constexpr   int BI_SUP_MEAS_1_32_BI_SUP_MEAS_1_32_OFFSET = 0;
        constexpr   int BI_SUP_MEAS_1_32_BI_SUP_MEAS_1_32_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_STO_1_32
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_STO_1_32 = 0x1900;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_STO_1_32_BI_SUP_STO_1_32 = 0xfff;
        constexpr   int BI_SUP_STO_1_32_BI_SUP_STO_1_32_OFFSET = 0;
        constexpr   int BI_SUP_STO_1_32_BI_SUP_STO_1_32_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_ALARM_1_32
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_ALARM_1_32 = 0x1980;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_ALARM_1_32_BI_SUP_ALARM_1_32 = 0xffffffff;
        constexpr   int BI_SUP_ALARM_1_32_BI_SUP_ALARM_1_32_OFFSET = 0;
        constexpr   int BI_SUP_ALARM_1_32_BI_SUP_ALARM_1_32_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_STO_MEAS
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_STO_MEAS = 0x1984;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_STO_MEAS_BI_SUP_STO_MEAS = 0x3f;
        constexpr   int BI_SUP_STO_MEAS_BI_SUP_STO_MEAS_OFFSET = 0;
        constexpr   int BI_SUP_STO_MEAS_BI_SUP_STO_MEAS_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_SW
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_SW = 0x1988;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_SW_BI_SUP_SW = 0xffff;
        constexpr   int BI_SUP_SW_BI_SUP_SW_OFFSET = 0;
        constexpr   int BI_SUP_SW_BI_SUP_SW_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_MEAS_CNTR
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_MEAS_CNTR = 0x198c;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_MEAS_CNTR_BI_SUP_MEAS_CNTR_CNT = 0x3f;
        constexpr   int BI_SUP_MEAS_CNTR_BI_SUP_MEAS_CNTR_CNT_OFFSET = 0;
        constexpr   int BI_SUP_MEAS_CNTR_BI_SUP_MEAS_CNTR_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_MEAS_CNTR_BI_SUP_MEAS_CNTR_EN = 0x80;
        constexpr   int BI_SUP_MEAS_CNTR_BI_SUP_MEAS_CNTR_EN_OFFSET = 7;
        constexpr   int BI_SUP_MEAS_CNTR_BI_SUP_MEAS_CNTR_EN_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_SW_COMMON
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_SW_COMMON = 0x19c0;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_EN = 0x1;
        constexpr   int BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_EN_OFFSET = 0;
        constexpr   int BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_OFF = 0x2;
        constexpr   int BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_OFF_OFFSET = 1;
        constexpr   int BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_ON_MON = 0x4;
        constexpr   int BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_ON_MON_OFFSET = 2;
        constexpr   int BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_ON_MON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_ON_NOMON = 0x8;
        constexpr   int BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_ON_NOMON_OFFSET = 3;
        constexpr   int BI_SUP_SW_COMMON_BI_SUP_SW_COMMON_ON_NOMON_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_STAT
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_STAT = 0x19c4;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_STAT_BI_SUP_STAT_ALARM = 0x1;
        constexpr   int BI_SUP_STAT_BI_SUP_STAT_ALARM_OFFSET = 0;
        constexpr   int BI_SUP_STAT_BI_SUP_STAT_ALARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_STAT_BI_SUP_STAT_OK = 0x2;
        constexpr   int BI_SUP_STAT_BI_SUP_STAT_OK_OFFSET = 1;
        constexpr   int BI_SUP_STAT_BI_SUP_STAT_OK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_STAT_BI_SUP_STAT_ON = 0x4;
        constexpr   int BI_SUP_STAT_BI_SUP_STAT_ON_OFFSET = 2;
        constexpr   int BI_SUP_STAT_BI_SUP_STAT_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_STAT_BI_SUP_STAT_SUM_ALM = 0x8;
        constexpr   int BI_SUP_STAT_BI_SUP_STAT_SUM_ALM_OFFSET = 3;
        constexpr   int BI_SUP_STAT_BI_SUP_STAT_SUM_ALM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_STAT_BI_SUP_STAT_PWR_DN = 0x10;
        constexpr   int BI_SUP_STAT_BI_SUP_STAT_PWR_DN_OFFSET = 4;
        constexpr   int BI_SUP_STAT_BI_SUP_STAT_PWR_DN_RESET = 0x0;
        // Definitions for Supply_Supply::BI_SUP_PHASE
        constexpr  XDB::REG_ADDR_TYPE BI_SUP_PHASE = 0x1a00;
        constexpr   XDB::REG_MASK_TYPE BI_SUP_PHASE_BI_SUP_PHASE = 0x7fffff;
        constexpr   int BI_SUP_PHASE_BI_SUP_PHASE_OFFSET = 0;
        constexpr   int BI_SUP_PHASE_BI_SUP_PHASE_RESET = 0x0;
      // End Module Supply
      // Begin Module Trigger
        // Definitions for Trigger_Trigger::BI_DAC_START_SEL
        constexpr  XDB::REG_ADDR_TYPE BI_DAC_START_SEL = 0x1500;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_START_SEL_BI_DAC_START_SEL_CH0 = 0xf;
        constexpr   int BI_DAC_START_SEL_BI_DAC_START_SEL_CH0_OFFSET = 0;
        constexpr   int BI_DAC_START_SEL_BI_DAC_START_SEL_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_START_SEL_BI_DAC_START_SEL_CH1 = 0xf0;
        constexpr   int BI_DAC_START_SEL_BI_DAC_START_SEL_CH1_OFFSET = 4;
        constexpr   int BI_DAC_START_SEL_BI_DAC_START_SEL_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_START_SEL_BI_DAC_START_SEL_CH2 = 0xf00;
        constexpr   int BI_DAC_START_SEL_BI_DAC_START_SEL_CH2_OFFSET = 8;
        constexpr   int BI_DAC_START_SEL_BI_DAC_START_SEL_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_START_SEL_BI_DAC_START_SEL_CH3 = 0xf000;
        constexpr   int BI_DAC_START_SEL_BI_DAC_START_SEL_CH3_OFFSET = 12;
        constexpr   int BI_DAC_START_SEL_BI_DAC_START_SEL_CH3_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_DAC_TRIG_SEL
        constexpr  XDB::REG_ADDR_TYPE BI_DAC_TRIG_SEL = 0x1504;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH0 = 0xf;
        constexpr   int BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH0_OFFSET = 0;
        constexpr   int BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH1 = 0xf0;
        constexpr   int BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH1_OFFSET = 4;
        constexpr   int BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH2 = 0xf00;
        constexpr   int BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH2_OFFSET = 8;
        constexpr   int BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH3 = 0xf000;
        constexpr   int BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH3_OFFSET = 12;
        constexpr   int BI_DAC_TRIG_SEL_BI_DAC_TRIG_SEL_CH3_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_DAC_LOOP_SEL
        constexpr  XDB::REG_ADDR_TYPE BI_DAC_LOOP_SEL = 0x1508;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH0 = 0xf;
        constexpr   int BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH0_OFFSET = 0;
        constexpr   int BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH1 = 0xf0;
        constexpr   int BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH1_OFFSET = 4;
        constexpr   int BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH2 = 0xf00;
        constexpr   int BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH2_OFFSET = 8;
        constexpr   int BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH3 = 0xf000;
        constexpr   int BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH3_OFFSET = 12;
        constexpr   int BI_DAC_LOOP_SEL_BI_DAC_LOOP_SEL_CH3_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_ADC_START_SEL
        constexpr  XDB::REG_ADDR_TYPE BI_ADC_START_SEL = 0x150c;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_START_SEL_BI_ADC_START_SEL_CH0 = 0xf;
        constexpr   int BI_ADC_START_SEL_BI_ADC_START_SEL_CH0_OFFSET = 0;
        constexpr   int BI_ADC_START_SEL_BI_ADC_START_SEL_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_START_SEL_BI_ADC_START_SEL_CH1 = 0xf0;
        constexpr   int BI_ADC_START_SEL_BI_ADC_START_SEL_CH1_OFFSET = 4;
        constexpr   int BI_ADC_START_SEL_BI_ADC_START_SEL_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_START_SEL_BI_ADC_START_SEL_CH2 = 0xf00;
        constexpr   int BI_ADC_START_SEL_BI_ADC_START_SEL_CH2_OFFSET = 8;
        constexpr   int BI_ADC_START_SEL_BI_ADC_START_SEL_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_START_SEL_BI_ADC_START_SEL_CH3 = 0xf000;
        constexpr   int BI_ADC_START_SEL_BI_ADC_START_SEL_CH3_OFFSET = 12;
        constexpr   int BI_ADC_START_SEL_BI_ADC_START_SEL_CH3_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_ADC_TRIG_SEL
        constexpr  XDB::REG_ADDR_TYPE BI_ADC_TRIG_SEL = 0x1510;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH0 = 0xf;
        constexpr   int BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH0_OFFSET = 0;
        constexpr   int BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH1 = 0xf0;
        constexpr   int BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH1_OFFSET = 4;
        constexpr   int BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH2 = 0xf00;
        constexpr   int BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH2_OFFSET = 8;
        constexpr   int BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH3 = 0xf000;
        constexpr   int BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH3_OFFSET = 12;
        constexpr   int BI_ADC_TRIG_SEL_BI_ADC_TRIG_SEL_CH3_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_DAC_PMU_GATE_SEL
        constexpr  XDB::REG_ADDR_TYPE BI_DAC_PMU_GATE_SEL = 0x1514;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH0 = 0xf;
        constexpr   int BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH0_OFFSET = 0;
        constexpr   int BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH1 = 0xf0;
        constexpr   int BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH1_OFFSET = 4;
        constexpr   int BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH2 = 0xf00;
        constexpr   int BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH2_OFFSET = 8;
        constexpr   int BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH3 = 0xf000;
        constexpr   int BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH3_OFFSET = 12;
        constexpr   int BI_DAC_PMU_GATE_SEL_BI_DAC_PMU_GATE_SEL_CH3_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_DAC_PMU_TRIG_SEL
        constexpr  XDB::REG_ADDR_TYPE BI_DAC_PMU_TRIG_SEL = 0x1518;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH0 = 0xf;
        constexpr   int BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH0_OFFSET = 0;
        constexpr   int BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH1 = 0xf0;
        constexpr   int BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH1_OFFSET = 4;
        constexpr   int BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH2 = 0xf00;
        constexpr   int BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH2_OFFSET = 8;
        constexpr   int BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH3 = 0xf000;
        constexpr   int BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH3_OFFSET = 12;
        constexpr   int BI_DAC_PMU_TRIG_SEL_BI_DAC_PMU_TRIG_SEL_CH3_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_ADC_PMU_GATE_SEL
        constexpr  XDB::REG_ADDR_TYPE BI_ADC_PMU_GATE_SEL = 0x151c;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH0 = 0xf;
        constexpr   int BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH0_OFFSET = 0;
        constexpr   int BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH1 = 0xf0;
        constexpr   int BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH1_OFFSET = 4;
        constexpr   int BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH2 = 0xf00;
        constexpr   int BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH2_OFFSET = 8;
        constexpr   int BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH3 = 0xf000;
        constexpr   int BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH3_OFFSET = 12;
        constexpr   int BI_ADC_PMU_GATE_SEL_BI_ADC_PMU_GATE_SEL_CH3_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_ADC_PMU_TRIG_SEL
        constexpr  XDB::REG_ADDR_TYPE BI_ADC_PMU_TRIG_SEL = 0x1520;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH0 = 0xf;
        constexpr   int BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH0_OFFSET = 0;
        constexpr   int BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH1 = 0xf0;
        constexpr   int BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH1_OFFSET = 4;
        constexpr   int BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH2 = 0xf00;
        constexpr   int BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH2_OFFSET = 8;
        constexpr   int BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH3 = 0xf000;
        constexpr   int BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH3_OFFSET = 12;
        constexpr   int BI_ADC_PMU_TRIG_SEL_BI_ADC_PMU_TRIG_SEL_CH3_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_BP_LINE0_SRC
        constexpr  XDB::REG_ADDR_TYPE BI_BP_LINE0_SRC = 0x1540;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_EN = 0x1;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_EN_OFFSET = 0;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_SEL = 0xfe;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_SEL_OFFSET = 1;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGOUT_INV = 0x100;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGOUT_INV_OFFSET = 8;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGOUT_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGOUT = 0x200;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGOUT_OFFSET = 9;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGOUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_LOOPBACK = 0x400;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_LOOPBACK_OFFSET = 10;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_LOOPBACK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGIN_INV = 0x800;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGIN_INV_OFFSET = 11;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGIN_INV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGIN = 0x1000;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGIN_OFFSET = 12;
        constexpr   int BI_BP_LINE0_SRC_BI_BP_LINE0_SRC_TRIGIN_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_BP_LINE1_SRC
        constexpr  XDB::REG_ADDR_TYPE BI_BP_LINE1_SRC = 0x1544;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE1_SRC_BI_BP_LINE1_SRC_EN = 0x1;
        constexpr   int BI_BP_LINE1_SRC_BI_BP_LINE1_SRC_EN_OFFSET = 0;
        constexpr   int BI_BP_LINE1_SRC_BI_BP_LINE1_SRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE1_SRC_BI_BP_LINE1_SRC_SEL = 0x3e;
        constexpr   int BI_BP_LINE1_SRC_BI_BP_LINE1_SRC_SEL_OFFSET = 1;
        constexpr   int BI_BP_LINE1_SRC_BI_BP_LINE1_SRC_SEL_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_BP_LINE2_SRC
        constexpr  XDB::REG_ADDR_TYPE BI_BP_LINE2_SRC = 0x1548;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE2_SRC_BI_BP_LINE2_SRC_EN = 0x1;
        constexpr   int BI_BP_LINE2_SRC_BI_BP_LINE2_SRC_EN_OFFSET = 0;
        constexpr   int BI_BP_LINE2_SRC_BI_BP_LINE2_SRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE2_SRC_BI_BP_LINE2_SRC_SEL = 0x3e;
        constexpr   int BI_BP_LINE2_SRC_BI_BP_LINE2_SRC_SEL_OFFSET = 1;
        constexpr   int BI_BP_LINE2_SRC_BI_BP_LINE2_SRC_SEL_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_BP_LINE3_SRC
        constexpr  XDB::REG_ADDR_TYPE BI_BP_LINE3_SRC = 0x154c;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE3_SRC_BI_BP_LINE3_SRC_EN = 0x1;
        constexpr   int BI_BP_LINE3_SRC_BI_BP_LINE3_SRC_EN_OFFSET = 0;
        constexpr   int BI_BP_LINE3_SRC_BI_BP_LINE3_SRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE3_SRC_BI_BP_LINE3_SRC_SEL = 0x3e;
        constexpr   int BI_BP_LINE3_SRC_BI_BP_LINE3_SRC_SEL_OFFSET = 1;
        constexpr   int BI_BP_LINE3_SRC_BI_BP_LINE3_SRC_SEL_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_BP_LINE4_SRC
        constexpr  XDB::REG_ADDR_TYPE BI_BP_LINE4_SRC = 0x1550;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE4_SRC_BI_BP_LINE4_SRC_EN = 0x1;
        constexpr   int BI_BP_LINE4_SRC_BI_BP_LINE4_SRC_EN_OFFSET = 0;
        constexpr   int BI_BP_LINE4_SRC_BI_BP_LINE4_SRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE4_SRC_BI_BP_LINE4_SRC_SEL = 0x3e;
        constexpr   int BI_BP_LINE4_SRC_BI_BP_LINE4_SRC_SEL_OFFSET = 1;
        constexpr   int BI_BP_LINE4_SRC_BI_BP_LINE4_SRC_SEL_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_BP_LINE5_SRC
        constexpr  XDB::REG_ADDR_TYPE BI_BP_LINE5_SRC = 0x1554;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE5_SRC_BI_BP_LINE5_SRC_EN = 0x1;
        constexpr   int BI_BP_LINE5_SRC_BI_BP_LINE5_SRC_EN_OFFSET = 0;
        constexpr   int BI_BP_LINE5_SRC_BI_BP_LINE5_SRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE5_SRC_BI_BP_LINE5_SRC_SEL = 0x3e;
        constexpr   int BI_BP_LINE5_SRC_BI_BP_LINE5_SRC_SEL_OFFSET = 1;
        constexpr   int BI_BP_LINE5_SRC_BI_BP_LINE5_SRC_SEL_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_BP_LINE6_SRC
        constexpr  XDB::REG_ADDR_TYPE BI_BP_LINE6_SRC = 0x1558;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE6_SRC_BI_BP_LINE6_SRC_EN = 0x1;
        constexpr   int BI_BP_LINE6_SRC_BI_BP_LINE6_SRC_EN_OFFSET = 0;
        constexpr   int BI_BP_LINE6_SRC_BI_BP_LINE6_SRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE6_SRC_BI_BP_LINE6_SRC_SEL = 0x3e;
        constexpr   int BI_BP_LINE6_SRC_BI_BP_LINE6_SRC_SEL_OFFSET = 1;
        constexpr   int BI_BP_LINE6_SRC_BI_BP_LINE6_SRC_SEL_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_BP_LINE7_SRC
        constexpr  XDB::REG_ADDR_TYPE BI_BP_LINE7_SRC = 0x155c;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE7_SRC_BI_BP_LINE7_SRC_EN = 0x1;
        constexpr   int BI_BP_LINE7_SRC_BI_BP_LINE7_SRC_EN_OFFSET = 0;
        constexpr   int BI_BP_LINE7_SRC_BI_BP_LINE7_SRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE7_SRC_BI_BP_LINE7_SRC_SEL = 0x3e;
        constexpr   int BI_BP_LINE7_SRC_BI_BP_LINE7_SRC_SEL_OFFSET = 1;
        constexpr   int BI_BP_LINE7_SRC_BI_BP_LINE7_SRC_SEL_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_BP_LINE8_SRC
        constexpr  XDB::REG_ADDR_TYPE BI_BP_LINE8_SRC = 0x1560;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE8_SRC_BI_BP_LINE8_SRC_EN = 0x1;
        constexpr   int BI_BP_LINE8_SRC_BI_BP_LINE8_SRC_EN_OFFSET = 0;
        constexpr   int BI_BP_LINE8_SRC_BI_BP_LINE8_SRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE8_SRC_BI_BP_LINE8_SRC_SEL = 0x3e;
        constexpr   int BI_BP_LINE8_SRC_BI_BP_LINE8_SRC_SEL_OFFSET = 1;
        constexpr   int BI_BP_LINE8_SRC_BI_BP_LINE8_SRC_SEL_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_BP_LINE9_SRC
        constexpr  XDB::REG_ADDR_TYPE BI_BP_LINE9_SRC = 0x1564;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE9_SRC_BI_BP_LINE9_SRC_EN = 0x1;
        constexpr   int BI_BP_LINE9_SRC_BI_BP_LINE9_SRC_EN_OFFSET = 0;
        constexpr   int BI_BP_LINE9_SRC_BI_BP_LINE9_SRC_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_BP_LINE9_SRC_BI_BP_LINE9_SRC_SEL = 0x3e;
        constexpr   int BI_BP_LINE9_SRC_BI_BP_LINE9_SRC_SEL_OFFSET = 1;
        constexpr   int BI_BP_LINE9_SRC_BI_BP_LINE9_SRC_SEL_RESET = 0x0;
        // End Module Trigger
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("MW_BI");
            // Module Calprom
            myRegs.add(new XDB::RegisterInfo("BI_CAL_PROM_ADDR", BI_CAL_PROM_ADDR, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("BI_CAL_PROM_DATA", BI_CAL_PROM_DATA, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_CAL_PROM_MODE", BI_CAL_PROM_MODE, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("BI_CAL_PROM_STAT", BI_CAL_PROM_STAT, 0, 0x0));
            // Module Channel
            myRegs.add(new XDB::RegisterInfo("BI_CH_MASK", BI_CH_MASK, 0, 0xf));
            // Module Debug
            myRegs.add(new XDB::RegisterInfo("BI_MGT0_ADDR", BI_MGT0_ADDR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_MGT0_ADDR_CNT", BI_MGT0_ADDR_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_MGT0_DATA", BI_MGT0_DATA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_MGT0_DATA_CNT", BI_MGT0_DATA_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_REG_TEST", BI_REG_TEST, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_STATUS", BI_STATUS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TRG_BP_READ", BI_TRG_BP_READ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TRG_IC_READ", BI_TRG_IC_READ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TRG_PULSE", BI_TRG_PULSE, 0, 0xfffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(BI_TRG_PULSE_BI_TRG_PULSE), static_cast<unsigned int>(BI_TRG_PULSE_BI_TRG_PULSE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BI_TRG_RSFF", BI_TRG_RSFF, 0, 0xfffff));
            // Module JTAG
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_BIT_CNT", BI_JTAG_BIT_CNT, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_CSR", BI_JTAG_CSR, 0, 0x800));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_IF_VER", BI_JTAG_IF_VER, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_MODE", BI_JTAG_MODE, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_PORT", BI_JTAG_PORT, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_TCK", BI_JTAG_TCK, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_TDI", BI_JTAG_TDI, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_TDO", BI_JTAG_TDO, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_TMS", BI_JTAG_TMS, 0, 0xffffffff));
            // Module Localbus
            myRegs.add(new XDB::RegisterInfo("BI_BURST_PAGE_CSR0", BI_BURST_PAGE_CSR0, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("BI_BURST_PAGE_DEST_ADDR", BI_BURST_PAGE_DEST_ADDR, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_BURST_PAGE_INFO1", BI_BURST_PAGE_INFO1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_BURST_PAGE_INFO2", BI_BURST_PAGE_INFO2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_CLK50_DEL_CNT", BI_CLK50_DEL_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_MASTER_BURST_LEN", BI_MASTER_BURST_LEN, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("BI_MASTER_CSR0", BI_MASTER_CSR0, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("BI_MASTER_CURR_ADDR", BI_MASTER_CURR_ADDR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_MASTER_PHYS_ADDR", BI_MASTER_PHYS_ADDR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_MASTER_TEST_REG", BI_MASTER_TEST_REG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_MASTER_TEST_REG2", BI_MASTER_TEST_REG2, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("BI_READ_WRITE_CNT", BI_READ_WRITE_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TIMEOUT_INFO", BI_TIMEOUT_INFO, 0, 0x0));
            // Module Status
            myRegs.add(new XDB::RegisterInfo("BI_ALARM", BI_ALARM, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_ALARM_STORE", BI_ALARM_STORE, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_CLEAR_ALARMS", BI_CLEAR_ALARMS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_OVR_TEMP", BI_OVR_TEMP, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_STORE_ALARM_EN", BI_STORE_ALARM_EN, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_SUM_ALARM_EN", BI_SUM_ALARM_EN, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_SUM_STORE_EN", BI_SUM_STORE_EN, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP1_CFG", BI_TEMP1_CFG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP1_HIGH_LIMIT", BI_TEMP1_HIGH_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP1_LOW_LIMIT", BI_TEMP1_LOW_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP1_SENSOR", BI_TEMP1_SENSOR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP2_CFG", BI_TEMP2_CFG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP2_HIGH_LIMIT", BI_TEMP2_HIGH_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP2_LOW_LIMIT", BI_TEMP2_LOW_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP2_SENSOR", BI_TEMP2_SENSOR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP3_CFG", BI_TEMP3_CFG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP3_HIGH_LIMIT", BI_TEMP3_HIGH_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP3_LOW_LIMIT", BI_TEMP3_LOW_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP3_SENSOR", BI_TEMP3_SENSOR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP4_CFG", BI_TEMP4_CFG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP4_HIGH_LIMIT", BI_TEMP4_HIGH_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP4_LOW_LIMIT", BI_TEMP4_LOW_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP4_SENSOR", BI_TEMP4_SENSOR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP5_IIC", BI_TEMP5_IIC, 0, 0x8feffff));
            // Module System
            myRegs.add(new XDB::RegisterInfo("BI_CAL_RLYS", BI_CAL_RLYS, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("BI_CONNECT_GND", BI_CONNECT_GND, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("BI_PLD_VER", BI_PLD_VER, 0, 0x1000e));
            myRegs.add(new XDB::RegisterInfo("BI_REV", BI_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_REV_LEGACY", BI_REV_LEGACY, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_RST", BI_RST, 0, 0xff));
            // Module Supply
            myRegs.add(new XDB::RegisterInfo("BI_SUP_ALARM_1_32", BI_SUP_ALARM_1_32, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_ALARM_33_48", BI_SUP_ALARM_33_48, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_MEAS_1_32", BI_SUP_MEAS_1_32, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_MEAS_33_48", BI_SUP_MEAS_33_48, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_MEAS_CNTR", BI_SUP_MEAS_CNTR, 0, 0xbf));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_MON_TRSH_1_32", BI_SUP_MON_TRSH_1_32, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_MON_TRSH_33_48", BI_SUP_MON_TRSH_33_48, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_PHASE", BI_SUP_PHASE, 0, 0x7fffff));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_STAT", BI_SUP_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_STO_1_32", BI_SUP_STO_1_32, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_STO_33_48", BI_SUP_STO_33_48, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_STO_MEAS", BI_SUP_STO_MEAS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_SW", BI_SUP_SW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_SUP_SW_COMMON", BI_SUP_SW_COMMON, 0, 0xf));
            // Module Trigger
            myRegs.add(new XDB::RegisterInfo("BI_ADC_PMU_GATE_SEL", BI_ADC_PMU_GATE_SEL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_ADC_PMU_TRIG_SEL", BI_ADC_PMU_TRIG_SEL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_ADC_START_SEL", BI_ADC_START_SEL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_ADC_TRIG_SEL", BI_ADC_TRIG_SEL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_BP_LINE0_SRC", BI_BP_LINE0_SRC, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("BI_BP_LINE1_SRC", BI_BP_LINE1_SRC, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_BP_LINE2_SRC", BI_BP_LINE2_SRC, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_BP_LINE3_SRC", BI_BP_LINE3_SRC, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_BP_LINE4_SRC", BI_BP_LINE4_SRC, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_BP_LINE5_SRC", BI_BP_LINE5_SRC, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_BP_LINE6_SRC", BI_BP_LINE6_SRC, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_BP_LINE7_SRC", BI_BP_LINE7_SRC, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_BP_LINE8_SRC", BI_BP_LINE8_SRC, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_BP_LINE9_SRC", BI_BP_LINE9_SRC, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_DAC_LOOP_SEL", BI_DAC_LOOP_SEL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_DAC_PMU_GATE_SEL", BI_DAC_PMU_GATE_SEL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_DAC_PMU_TRIG_SEL", BI_DAC_PMU_TRIG_SEL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_DAC_START_SEL", BI_DAC_START_SEL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_DAC_TRIG_SEL", BI_DAC_TRIG_SEL, 0, 0xffff));
        }
#endif // INSTALL_REGTABLE
      } // End MW_BI
      namespace MW_IC { 
     // Begin Module CalLoads
        // Definitions for CalLoads_CalLoads::IC_CAL_LOADS
        constexpr  XDB::REG_ADDR_TYPE IC_CAL_LOADS = 0x48300;
        constexpr   XDB::REG_MASK_TYPE IC_CAL_LOADS_IC_CAL_LOADS_R = 0x7;
        constexpr   int IC_CAL_LOADS_IC_CAL_LOADS_R_OFFSET = 0;
        constexpr   int IC_CAL_LOADS_IC_CAL_LOADS_R_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CAL_LOADS_IC_CAL_LOADS_ENA = 0x8;
        constexpr   int IC_CAL_LOADS_IC_CAL_LOADS_ENA_OFFSET = 3;
        constexpr   int IC_CAL_LOADS_IC_CAL_LOADS_ENA_RESET = 0x0;
        // Definitions for CalLoads_CalLoads::IC_PMU_RELAYS_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_RELAYS_CAL = 0x50304;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_RELAYS_CAL_IC_PMU_RELAYS_CAL_SENSE = 0x7;
        constexpr   int IC_PMU_RELAYS_CAL_IC_PMU_RELAYS_CAL_SENSE_OFFSET = 0;
        constexpr   int IC_PMU_RELAYS_CAL_IC_PMU_RELAYS_CAL_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_RELAYS_CAL_IC_PMU_RELAYS_CAL_ENA = 0x8;
        constexpr   int IC_PMU_RELAYS_CAL_IC_PMU_RELAYS_CAL_ENA_OFFSET = 3;
        constexpr   int IC_PMU_RELAYS_CAL_IC_PMU_RELAYS_CAL_ENA_RESET = 0x0;
      // End Module CalLoads
      // Begin Module Alarm
        // Definitions for Alarm_Alarm::IC_ALARM_READ
        constexpr  XDB::REG_ADDR_TYPE IC_ALARM_READ = 0x40310;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_CLAMP_5P = 0x1;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_5P_OFFSET = 0;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_5P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_CLAMP_5N = 0x2;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_5N_OFFSET = 1;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_5N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_CLAMP_12P = 0x4;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_12P_OFFSET = 2;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_12P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_CLAMP_12N = 0x8;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_12N_OFFSET = 3;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_12N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_CLAMP_18P = 0x10;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_18P_OFFSET = 4;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_18P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_CLAMP_18N = 0x20;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_18N_OFFSET = 5;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_CLAMP_18N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_RAM_CLK_LSYNC = 0x80;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_RAM_CLK_LSYNC_OFFSET = 7;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_RAM_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_DDS_LSYNC = 0x100;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_DDS_LSYNC_OFFSET = 8;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_DDS_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_ADC_CLK_LSYNC = 0x200;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_ADC_CLK_LSYNC_OFFSET = 9;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_ADC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_DAC_CLK_LSYNC = 0x400;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_DAC_CLK_LSYNC_OFFSET = 10;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_DAC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_TRIGGER_STATUS = 0x1800;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_TRIGGER_STATUS_OFFSET = 11;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_TRIGGER_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_DATA_STATUS = 0x6000;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_DATA_STATUS_OFFSET = 13;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_DATA_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_READ_IC_ALARM_READ_DAC_CLK_INT_LSYNC = 0x8000;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_DAC_CLK_INT_LSYNC_OFFSET = 15;
        constexpr   int IC_ALARM_READ_IC_ALARM_READ_DAC_CLK_INT_LSYNC_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_STORED_ALARM_READ
        constexpr  XDB::REG_ADDR_TYPE IC_STORED_ALARM_READ = 0x40314;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_5P = 0x1;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_5P_OFFSET = 0;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_5P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_5N = 0x2;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_5N_OFFSET = 1;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_5N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_12P = 0x4;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_12P_OFFSET = 2;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_12P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_12N = 0x8;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_12N_OFFSET = 3;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_12N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_18P = 0x10;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_18P_OFFSET = 4;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_18P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_18N = 0x20;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_18N_OFFSET = 5;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_CLAMP_18N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_RAM_CLK_LSYNC = 0x80;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_RAM_CLK_LSYNC_OFFSET = 7;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_RAM_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DDS_LSYNC = 0x100;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DDS_LSYNC_OFFSET = 8;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DDS_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_ADC_CLK_LSYNC = 0x200;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_ADC_CLK_LSYNC_OFFSET = 9;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_ADC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DAC_CLK_LSYNC = 0x400;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DAC_CLK_LSYNC_OFFSET = 10;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DAC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_TRIGGER_STATUS = 0x1800;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_TRIGGER_STATUS_OFFSET = 11;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_TRIGGER_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DATA_STATUS = 0x6000;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DATA_STATUS_OFFSET = 13;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DATA_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC = 0x8000;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC_OFFSET = 15;
        constexpr   int IC_STORED_ALARM_READ_IC_STORED_ALARM_READ_DAC_CLK_INT_LSYNC_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_SUM_ALARM_ENA
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_ALARM_ENA = 0x40318;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENA_IC_SUM_ALARM_ENA = 0xffff;
        constexpr   int IC_SUM_ALARM_ENA_IC_SUM_ALARM_ENA_OFFSET = 0;
        constexpr   int IC_SUM_ALARM_ENA_IC_SUM_ALARM_ENA_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_SUM_STORED_ENA
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_STORED_ENA = 0x4031c;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORED_ENA_IC_SUM_STORED_ENA = 0xffff;
        constexpr   int IC_SUM_STORED_ENA_IC_SUM_STORED_ENA_OFFSET = 0;
        constexpr   int IC_SUM_STORED_ENA_IC_SUM_STORED_ENA_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_STORED_ALARM_ENA
        constexpr  XDB::REG_ADDR_TYPE IC_STORED_ALARM_ENA = 0x40320;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_5P = 0x1;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_5P_OFFSET = 0;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_5P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_5N = 0x2;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_5N_OFFSET = 1;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_5N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_12P = 0x4;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_12P_OFFSET = 2;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_12P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_12N = 0x8;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_12N_OFFSET = 3;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_12N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_18P = 0x10;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_18P_OFFSET = 4;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_18P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_18N = 0x20;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_18N_OFFSET = 5;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_CLAMP_18N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC = 0x80;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC_OFFSET = 7;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_RAM_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DDS_LSYNC = 0x100;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DDS_LSYNC_OFFSET = 8;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DDS_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC = 0x200;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC_OFFSET = 9;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_ADC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC = 0x400;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC_OFFSET = 10;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DAC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_TRIGGER_STATUS = 0x1800;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_TRIGGER_STATUS_OFFSET = 11;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_TRIGGER_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DATA_STATUS = 0x6000;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DATA_STATUS_OFFSET = 13;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DATA_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC = 0x8000;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC_OFFSET = 15;
        constexpr   int IC_STORED_ALARM_ENA_IC_STORED_ALARM_ENA_DAC_CLK_INT_LSYNC_RESET = 0x0;
        // Definitions for Alarm_Alarm::IC_ALARM_CLEAR
        constexpr  XDB::REG_ADDR_TYPE IC_ALARM_CLEAR = 0x40324;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_5P = 0x1;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_5P_OFFSET = 0;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_5P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_5N = 0x2;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_5N_OFFSET = 1;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_5N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_12P = 0x4;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_12P_OFFSET = 2;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_12P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_12N = 0x8;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_12N_OFFSET = 3;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_12N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_18P = 0x10;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_18P_OFFSET = 4;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_18P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_18N = 0x20;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_18N_OFFSET = 5;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_CLAMP_18N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_RAM_CLK_LSYNC = 0x80;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_RAM_CLK_LSYNC_OFFSET = 7;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_RAM_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_DDS_LSYNC = 0x100;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_DDS_LSYNC_OFFSET = 8;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_DDS_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_ADC_CLK_LSYNC = 0x200;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_ADC_CLK_LSYNC_OFFSET = 9;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_ADC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_DAC_CLK_LSYNC = 0x400;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_DAC_CLK_LSYNC_OFFSET = 10;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_DAC_CLK_LSYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_TRIGGER_STATUS = 0x1800;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_TRIGGER_STATUS_OFFSET = 11;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_TRIGGER_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_DATA_STATUS = 0x6000;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_DATA_STATUS_OFFSET = 13;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_DATA_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ALARM_CLEAR_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC = 0x8000;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC_OFFSET = 15;
        constexpr   int IC_ALARM_CLEAR_IC_ALARM_CLEAR_DAC_CLK_INT_LSYNC_RESET = 0x0;
      // End Module Alarm
      // Begin Module Analog
        // Definitions for Analog_Analog::IC_DAC_TRIGGER_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_TRIGGER_CTRL = 0x40060;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_SRC = 0x1;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_SRC_OFFSET = 0;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_MODE = 0x6;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_MODE_OFFSET = 1;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_EDGE = 0x18;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_EDGE_OFFSET = 3;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_START_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC = 0x20;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC_OFFSET = 5;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_TRIGGER_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE = 0xc0;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE_OFFSET = 6;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_TRIGGER_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_LOOP_SRC = 0x100;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_LOOP_SRC_OFFSET = 8;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_LOOP_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_LOOP_MODE = 0x600;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_LOOP_MODE_OFFSET = 9;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_LOOP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE = 0x800;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE_OFFSET = 11;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_SINGLE_STEP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER = 0x8000;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER_OFFSET = 15;
        constexpr   int IC_DAC_TRIGGER_CTRL_IC_DAC_TRIGGER_CTRL_SW_DO_TRIGGER_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CTRL = 0x401c4;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_CLK_PD = 0x1;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_CLK_PD_OFFSET = 0;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_CLK_PD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_CLK_SEL = 0x2;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_CLK_SEL_OFFSET = 1;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_CLK_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_LF_ENA = 0x4;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_LF_ENA_OFFSET = 2;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_LF_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_ARM = 0x8;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_ARM_OFFSET = 3;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_SAMPLE = 0x10;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_SAMPLE_OFFSET = 4;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_SAMPLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_DIRECTION = 0x20;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_DIRECTION_OFFSET = 5;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_DIRECTION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_RAM = 0x40;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_RAM_OFFSET = 6;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_RAM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_TYPE = 0x80;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_TYPE_OFFSET = 7;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_TYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_WAVE = 0x100;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_WAVE_OFFSET = 8;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_WAVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_RAM_CLK_RESET = 0x200;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_RAM_CLK_RESET_OFFSET = 9;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_RAM_CLK_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_DAC_CLK_RESET = 0x400;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_DAC_CLK_RESET_OFFSET = 10;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_DAC_CLK_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CTRL_IC_DAC_CTRL_UP_DN_MODE = 0x800;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_UP_DN_MODE_OFFSET = 11;
        constexpr   int IC_DAC_CTRL_IC_DAC_CTRL_UP_DN_MODE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_AC_PMU_DAC_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_AC_PMU_DAC_CTRL = 0x401e0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE = 0x1;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE_OFFSET = 0;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE = 0x2;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE_OFFSET = 1;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE = 0x4;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE_OFFSET = 2;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE = 0x8;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE_OFFSET = 3;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE = 0x10;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE_OFFSET = 4;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE = 0x20;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE_OFFSET = 5;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_DDS = 0x40;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_DDS_OFFSET = 6;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_DDS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE = 0x80;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE_OFFSET = 7;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_GND_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM = 0x100;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM_OFFSET = 8;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_HF_VCOM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER = 0xe00;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER_OFFSET = 9;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_FILTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE = 0x3000;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE_OFFSET = 12;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM = 0x4000;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM_OFFSET = 14;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_LF_VCOM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_HF_PD = 0x8000;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_HF_PD_OFFSET = 15;
        constexpr   int IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_DAC_HF_PD_RESET = 0x0;
        // Definitions for Analog_Analog::IC_AC_LF_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_AC_LF_CTRL = 0x401e4;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_DDS = 0x1;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_DDS_OFFSET = 0;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_DDS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_GND_SENSE = 0x2;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_GND_SENSE_OFFSET = 1;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_GND_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_DIFF = 0xc;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_DIFF_OFFSET = 2;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_DIFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_FILTER = 0x70;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_FILTER_OFFSET = 4;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_FILTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_GND = 0x80;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_GND_OFFSET = 7;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_INPUT = 0x100;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_INPUT_OFFSET = 8;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_INPUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_RANGE = 0x600;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_RANGE_OFFSET = 9;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_LF_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_HF_SHDN = 0x800;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_HF_SHDN_OFFSET = 11;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_ADC_HF_SHDN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_GBS_CLK = 0x1000;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_GBS_CLK_OFFSET = 12;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_GBS_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_DAC_KELVIN_P = 0x2000;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_DAC_KELVIN_P_OFFSET = 13;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_DAC_KELVIN_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_DAC_KELVIN_N = 0x4000;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_DAC_KELVIN_N_OFFSET = 14;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_DAC_KELVIN_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_LF_CTRL_IC_AC_LF_CTRL_X1001 = 0x8000;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_X1001_OFFSET = 15;
        constexpr   int IC_AC_LF_CTRL_IC_AC_LF_CTRL_X1001_RESET = 0x0;
        // Definitions for Analog_Analog::IC_AC_HF_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_AC_HF_CTRL = 0x40208;
        constexpr   XDB::REG_MASK_TYPE IC_AC_HF_CTRL_IC_AC_HF_CTRL_ADC_RANGE = 0xff;
        constexpr   int IC_AC_HF_CTRL_IC_AC_HF_CTRL_ADC_RANGE_OFFSET = 0;
        constexpr   int IC_AC_HF_CTRL_IC_AC_HF_CTRL_ADC_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_HF_CTRL_IC_AC_HF_CTRL_ADC_FILTER = 0x3c;
        constexpr   int IC_AC_HF_CTRL_IC_AC_HF_CTRL_ADC_FILTER_OFFSET = 2;
        constexpr   int IC_AC_HF_CTRL_IC_AC_HF_CTRL_ADC_FILTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_HF_CTRL_IC_AC_HF_CTRL_DAC_RANGE = 0x300;
        constexpr   int IC_AC_HF_CTRL_IC_AC_HF_CTRL_DAC_RANGE_OFFSET = 8;
        constexpr   int IC_AC_HF_CTRL_IC_AC_HF_CTRL_DAC_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_AC_HF_CTRL_IC_AC_HF_CTRL_DAC_FILTER = 0x3c00;
        constexpr   int IC_AC_HF_CTRL_IC_AC_HF_CTRL_DAC_FILTER_OFFSET = 10;
        constexpr   int IC_AC_HF_CTRL_IC_AC_HF_CTRL_DAC_FILTER_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_LF_BASE_P
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_P = 0x40340;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_P_IC_DAC_LF_BASE_P = 0xffff;
        constexpr   int IC_DAC_LF_BASE_P_IC_DAC_LF_BASE_P_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_P_IC_DAC_LF_BASE_P_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_LF_BASE_N
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_N = 0x40344;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_N_IC_DAC_LF_BASE_N = 0xffff;
        constexpr   int IC_DAC_LF_BASE_N_IC_DAC_LF_BASE_N_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_N_IC_DAC_LF_BASE_N_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_HF_BASE_P
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_P = 0x40348;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_P_IC_DAC_HF_BASE_P = 0xffff;
        constexpr   int IC_DAC_HF_BASE_P_IC_DAC_HF_BASE_P_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_P_IC_DAC_HF_BASE_P_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_HF_BASE_N
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_N = 0x4034c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_N_IC_DAC_HF_BASE_N = 0xffff;
        constexpr   int IC_DAC_HF_BASE_N_IC_DAC_HF_BASE_N_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_N_IC_DAC_HF_BASE_N_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_AD7760_CTRL_REG1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_AD7760_CTRL_REG1 = 0x40404;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR2 = 0x7;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR2_OFFSET = 0;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR1 = 0x8;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR1_OFFSET = 3;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR3 = 0x10;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR3_OFFSET = 4;
        constexpr   int IC_ADC_AD7760_CTRL_REG1_IC_ADC_AD7760_CTRL_REG1_FIR3_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_AD7760_CTRL_REG2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_AD7760_CTRL_REG2 = 0x40408;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_D1PD = 0x1;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_D1PD_OFFSET = 0;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_D1PD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_BIT1 = 0x2;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_BIT1_OFFSET = 1;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_BIT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_LPWR = 0x4;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_LPWR_OFFSET = 2;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_LPWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_PD = 0x8;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_PD_OFFSET = 3;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_PD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_CDIV = 0x20;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_CDIV_OFFSET = 5;
        constexpr   int IC_ADC_AD7760_CTRL_REG2_IC_ADC_AD7760_CTRL_REG2_CDIV_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_AD7760_RESET_REG
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_AD7760_RESET_REG = 0x40418;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_RESET_REG_IC_ADC_AD7760_RESET_REG_RESET_ = 0x1;
        constexpr   int IC_ADC_AD7760_RESET_REG_IC_ADC_AD7760_RESET_REG_RESET__OFFSET = 0;
        constexpr   int IC_ADC_AD7760_RESET_REG_IC_ADC_AD7760_RESET_REG_RESET__RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_AD7760_RESET_REG_IC_ADC_AD7760_RESET_REG_SYNC = 0x2;
        constexpr   int IC_ADC_AD7760_RESET_REG_IC_ADC_AD7760_RESET_REG_SYNC_OFFSET = 1;
        constexpr   int IC_ADC_AD7760_RESET_REG_IC_ADC_AD7760_RESET_REG_SYNC_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_LF_DIRECT
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_LF_DIRECT = 0x40420;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_LF_DIRECT_IC_ADC_LF_DIRECT = 0xffffffff;
        constexpr   int IC_ADC_LF_DIRECT_IC_ADC_LF_DIRECT_OFFSET = 0;
        constexpr   int IC_ADC_LF_DIRECT_IC_ADC_LF_DIRECT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_HF_DIRECT
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_HF_DIRECT = 0x40480;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_HF_DIRECT_IC_ADC_HF_DIRECT = 0xffff;
        constexpr   int IC_ADC_HF_DIRECT_IC_ADC_HF_DIRECT_OFFSET = 0;
        constexpr   int IC_ADC_HF_DIRECT_IC_ADC_HF_DIRECT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_ACCU_DATA_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_ACCU_DATA_LOW = 0x40540;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_ACCU_DATA_LOW_IC_ADC_ACCU_DATA_LOW = 0xffffffff;
        constexpr   int IC_ADC_ACCU_DATA_LOW_IC_ADC_ACCU_DATA_LOW_OFFSET = 0;
        constexpr   int IC_ADC_ACCU_DATA_LOW_IC_ADC_ACCU_DATA_LOW_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_ACCU_DATA_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_ACCU_DATA_HIGH = 0x40544;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_ACCU_DATA_HIGH_IC_ADC_ACCU_DATA_HIGH = 0xffff;
        constexpr   int IC_ADC_ACCU_DATA_HIGH_IC_ADC_ACCU_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_ADC_ACCU_DATA_HIGH_IC_ADC_ACCU_DATA_HIGH_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP_MIN
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP_MIN = 0x40548;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_DATA = 0x1ffffff;
        constexpr   int IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_DATA_OFFSET = 0;
        constexpr   int IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_HYST = 0xc000000;
        constexpr   int IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_HYST_OFFSET = 26;
        constexpr   int IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_HYST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_LINES = 0xf0000000;
        constexpr   int IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_LINES_OFFSET = 28;
        constexpr   int IC_ADC_COMP_MIN_IC_ADC_COMP_MIN_LINES_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_MAX
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MAX = 0x4054c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MAX_IC_ADC_MAX = 0x1ffffff;
        constexpr   int IC_ADC_MAX_IC_ADC_MAX_OFFSET = 0;
        constexpr   int IC_ADC_MAX_IC_ADC_MAX_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP1_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP1_LOW = 0x40550;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP1_LOW_IC_ADC_COMP1_LOW = 0x1ffffff;
        constexpr   int IC_ADC_COMP1_LOW_IC_ADC_COMP1_LOW_OFFSET = 0;
        constexpr   int IC_ADC_COMP1_LOW_IC_ADC_COMP1_LOW_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP1_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP1_HIGH = 0x40554;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP1_HIGH_IC_ADC_COMP1_HIGH = 0x1ffffff;
        constexpr   int IC_ADC_COMP1_HIGH_IC_ADC_COMP1_HIGH_OFFSET = 0;
        constexpr   int IC_ADC_COMP1_HIGH_IC_ADC_COMP1_HIGH_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP2_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP2_LOW = 0x40558;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP2_LOW_IC_ADC_COMP2_LOW = 0x1ffffff;
        constexpr   int IC_ADC_COMP2_LOW_IC_ADC_COMP2_LOW_OFFSET = 0;
        constexpr   int IC_ADC_COMP2_LOW_IC_ADC_COMP2_LOW_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_COMP2_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_COMP2_HIGH = 0x4055c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_COMP2_HIGH_IC_ADC_COMP2_HIGH = 0x1ffffff;
        constexpr   int IC_ADC_COMP2_HIGH_IC_ADC_COMP2_HIGH_OFFSET = 0;
        constexpr   int IC_ADC_COMP2_HIGH_IC_ADC_COMP2_HIGH_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CTRL = 0x40580;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_IC_ADC_CTRL_CLK_SEL = 0x2;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_CLK_SEL_OFFSET = 1;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_CLK_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_IC_ADC_CTRL_LF_ENA = 0x4;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_LF_ENA_OFFSET = 2;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_LF_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_IC_ADC_CTRL_ARM = 0x8;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_ARM_OFFSET = 3;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_IC_ADC_CTRL_SAMPLE = 0x10;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_SAMPLE_OFFSET = 4;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_SAMPLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_IC_ADC_CTRL_RAM = 0x20;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_RAM_OFFSET = 5;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_RAM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_IC_ADC_CTRL_LF_READY = 0x40;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_LF_READY_OFFSET = 6;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_LF_READY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_IC_ADC_CTRL_COMP1 = 0x80;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_COMP1_OFFSET = 7;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_COMP1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CTRL_IC_ADC_CTRL_COMP2 = 0x100;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_COMP2_OFFSET = 8;
        constexpr   int IC_ADC_CTRL_IC_ADC_CTRL_COMP2_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_SAMPLE_START_ADDR
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_SAMPLE_START_ADDR = 0x40584;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_SAMPLE_START_ADDR_IC_ADC_SAMPLE_START_ADDR = 0x1fffff;
        constexpr   int IC_ADC_SAMPLE_START_ADDR_IC_ADC_SAMPLE_START_ADDR_OFFSET = 0;
        constexpr   int IC_ADC_SAMPLE_START_ADDR_IC_ADC_SAMPLE_START_ADDR_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_SAMPLE_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_SAMPLE_COUNT = 0x40588;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_SAMPLE_COUNT_IC_ADC_SAMPLE_COUNT = 0xffffffff;
        constexpr   int IC_ADC_SAMPLE_COUNT_IC_ADC_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_SAMPLE_COUNT_IC_ADC_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_DECIMATION
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_DECIMATION = 0x4058c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_DECIMATION_IC_ADC_DECIMATION = 0xffffffff;
        constexpr   int IC_ADC_DECIMATION_IC_ADC_DECIMATION_OFFSET = 0;
        constexpr   int IC_ADC_DECIMATION_IC_ADC_DECIMATION_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_ACTUAL_SAMPLE_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_ACTUAL_SAMPLE_COUNT = 0x40590;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_ACTUAL_SAMPLE_COUNT_IC_ADC_ACTUAL_SAMPLE_COUNT = 0xffffffff;
        constexpr   int IC_ADC_ACTUAL_SAMPLE_COUNT_IC_ADC_ACTUAL_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_ACTUAL_SAMPLE_COUNT_IC_ADC_ACTUAL_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_RAM_SIZE
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_RAM_SIZE = 0x40594;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_RAM_SIZE_IC_ADC_RAM_SIZE = 0xffffffff;
        constexpr   int IC_ADC_RAM_SIZE_IC_ADC_RAM_SIZE_OFFSET = 0;
        constexpr   int IC_ADC_RAM_SIZE_IC_ADC_RAM_SIZE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_ADC_SEGMENT_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_SEGMENT_COUNT = 0x40598;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_SEGMENT_COUNT_IC_ADC_SEGMENT_COUNT = 0xffff;
        constexpr   int IC_ADC_SEGMENT_COUNT_IC_ADC_SEGMENT_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_SEGMENT_COUNT_IC_ADC_SEGMENT_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_START_ADDR
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_START_ADDR = 0x40740;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_START_ADDR_IC_DAC_SAMPLE_START_ADDR = 0x1fffff;
        constexpr   int IC_DAC_SAMPLE_START_ADDR_IC_DAC_SAMPLE_START_ADDR_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_START_ADDR_IC_DAC_SAMPLE_START_ADDR_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_END_ADDR
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_END_ADDR = 0x40744;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_END_ADDR_IC_DAC_SAMPLE_END_ADDR = 0x1fffff;
        constexpr   int IC_DAC_SAMPLE_END_ADDR_IC_DAC_SAMPLE_END_ADDR_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_END_ADDR_IC_DAC_SAMPLE_END_ADDR_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_INCREMENT_POS
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_INCREMENT_POS = 0x40748;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_INCREMENT_POS_IC_DAC_SAMPLE_INCREMENT_POS = 0xffffffff;
        constexpr   int IC_DAC_SAMPLE_INCREMENT_POS_IC_DAC_SAMPLE_INCREMENT_POS_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_INCREMENT_POS_IC_DAC_SAMPLE_INCREMENT_POS_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_START_OFFSET
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_START_OFFSET = 0x4074c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_START_OFFSET_IC_DAC_SAMPLE_START_OFFSET = 0x1fffff;
        constexpr   int IC_DAC_SAMPLE_START_OFFSET_IC_DAC_SAMPLE_START_OFFSET_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_START_OFFSET_IC_DAC_SAMPLE_START_OFFSET_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_COUNT_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_COUNT_LOW = 0x40750;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_COUNT_LOW_IC_DAC_SAMPLE_COUNT_LOW = 0xffffffff;
        constexpr   int IC_DAC_SAMPLE_COUNT_LOW_IC_DAC_SAMPLE_COUNT_LOW_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_COUNT_LOW_IC_DAC_SAMPLE_COUNT_LOW_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SAMPLE_COUNT_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SAMPLE_COUNT_HIGH = 0x40754;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_COUNT_HIGH_IC_DAC_SAMPLE_COUNT_HIGH_COUNT = 0x1f;
        constexpr   int IC_DAC_SAMPLE_COUNT_HIGH_IC_DAC_SAMPLE_COUNT_HIGH_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_SAMPLE_COUNT_HIGH_IC_DAC_SAMPLE_COUNT_HIGH_COUNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SAMPLE_COUNT_HIGH_IC_DAC_SAMPLE_COUNT_HIGH_ENA = 0x20;
        constexpr   int IC_DAC_SAMPLE_COUNT_HIGH_IC_DAC_SAMPLE_COUNT_HIGH_ENA_OFFSET = 5;
        constexpr   int IC_DAC_SAMPLE_COUNT_HIGH_IC_DAC_SAMPLE_COUNT_HIGH_ENA_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_ACTUAL_SAMPLE_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_ACTUAL_SAMPLE_COUNT = 0x40758;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_ACTUAL_SAMPLE_COUNT_IC_DAC_ACTUAL_SAMPLE_COUNT = 0x1fffff;
        constexpr   int IC_DAC_ACTUAL_SAMPLE_COUNT_IC_DAC_ACTUAL_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_ACTUAL_SAMPLE_COUNT_IC_DAC_ACTUAL_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_START_VALUE
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_START_VALUE = 0x40760;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_START_VALUE_IC_DAC_RAMP_START_VALUE = 0xffffff;
        constexpr   int IC_DAC_RAMP_START_VALUE_IC_DAC_RAMP_START_VALUE_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_START_VALUE_IC_DAC_RAMP_START_VALUE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_END_VALUE
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_END_VALUE = 0x40764;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_END_VALUE_IC_DAC_RAMP_END_VALUE = 0xffffff;
        constexpr   int IC_DAC_RAMP_END_VALUE_IC_DAC_RAMP_END_VALUE_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_END_VALUE_IC_DAC_RAMP_END_VALUE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_INCREMENT_POS
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_INCREMENT_POS = 0x40768;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_INCREMENT_POS_IC_DAC_RAMP_INCREMENT_POS = 0xffffff;
        constexpr   int IC_DAC_RAMP_INCREMENT_POS_IC_DAC_RAMP_INCREMENT_POS_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_INCREMENT_POS_IC_DAC_RAMP_INCREMENT_POS_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_START_OFFSET_VALUE
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_START_OFFSET_VALUE = 0x4076c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_START_OFFSET_VALUE_IC_DAC_RAMP_START_OFFSET_VALUE = 0xffffff;
        constexpr   int IC_DAC_RAMP_START_OFFSET_VALUE_IC_DAC_RAMP_START_OFFSET_VALUE_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_START_OFFSET_VALUE_IC_DAC_RAMP_START_OFFSET_VALUE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAMP_INCREMENT_NEG
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAMP_INCREMENT_NEG = 0x40770;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAMP_INCREMENT_NEG_IC_DAC_RAMP_INCREMENT_NEG = 0xffffff;
        constexpr   int IC_DAC_RAMP_INCREMENT_NEG_IC_DAC_RAMP_INCREMENT_NEG_OFFSET = 0;
        constexpr   int IC_DAC_RAMP_INCREMENT_NEG_IC_DAC_RAMP_INCREMENT_NEG_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_SCALE
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_SCALE = 0x40780;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_SCALE_IC_DAC_SCALE = 0x1ffff;
        constexpr   int IC_DAC_SCALE_IC_DAC_SCALE_OFFSET = 0;
        constexpr   int IC_DAC_SCALE_IC_DAC_SCALE_RESET = 0x0;
        // Definitions for Analog_Analog::IC_UP_DOWN_CHANGE_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_UP_DOWN_CHANGE_COUNT = 0x40784;
        constexpr   XDB::REG_MASK_TYPE IC_UP_DOWN_CHANGE_COUNT_IC_UP_DOWN_CHANGE_COUNT = 0xff;
        constexpr   int IC_UP_DOWN_CHANGE_COUNT_IC_UP_DOWN_CHANGE_COUNT_OFFSET = 0;
        constexpr   int IC_UP_DOWN_CHANGE_COUNT_IC_UP_DOWN_CHANGE_COUNT_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_STATUS
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_STATUS = 0x40788;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_STATUS_IC_DAC_STATUS = 0x1;
        constexpr   int IC_DAC_STATUS_IC_DAC_STATUS_OFFSET = 0;
        constexpr   int IC_DAC_STATUS_IC_DAC_STATUS_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_PICO
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PICO = 0x4078c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PICO_IC_DAC_PICO = 0xffffffff;
        constexpr   int IC_DAC_PICO_IC_DAC_PICO_OFFSET = 0;
        constexpr   int IC_DAC_PICO_IC_DAC_PICO_RESET = 0x0;
        // Definitions for Analog_Analog::IC_DAC_RAM_SIZE
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_RAM_SIZE = 0x40790;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_RAM_SIZE_IC_DAC_RAM_SIZE = 0xffffffff;
        constexpr   int IC_DAC_RAM_SIZE_IC_DAC_RAM_SIZE_OFFSET = 0;
        constexpr   int IC_DAC_RAM_SIZE_IC_DAC_RAM_SIZE_RESET = 0x0;
      // End Module Analog
      // Begin Module Cal
        // Definitions for Cal_Cal::IC_TESTLOADS_SPI
        constexpr  XDB::REG_ADDR_TYPE IC_TESTLOADS_SPI = 0x40048;
        constexpr   XDB::REG_MASK_TYPE IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_RESETN = 0x1;
        constexpr   int IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_RESETN_OFFSET = 0;
        constexpr   int IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_RESETN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_CLK = 0x2;
        constexpr   int IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_CLK_OFFSET = 1;
        constexpr   int IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_SDI = 0x4;
        constexpr   int IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_SDI_OFFSET = 2;
        constexpr   int IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_SDI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_SDO = 0x8;
        constexpr   int IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_SDO_OFFSET = 3;
        constexpr   int IC_TESTLOADS_SPI_IC_TESTLOADS_SPI_SDO_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_LF_GAIN_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_LF_GAIN_CAL = 0x40800;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_LF_GAIN_CAL_IC_ADC_LF_GAIN_CAL = 0xfffff;
        constexpr   int IC_ADC_LF_GAIN_CAL_IC_ADC_LF_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_ADC_LF_GAIN_CAL_IC_ADC_LF_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_LF_OFFSET_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_LF_OFFSET_CAL = 0x40900;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_LF_OFFSET_CAL_IC_ADC_LF_OFFSET_CAL = 0xfffff;
        constexpr   int IC_ADC_LF_OFFSET_CAL_IC_ADC_LF_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_ADC_LF_OFFSET_CAL_IC_ADC_LF_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_HF_GAIN_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_HF_GAIN_CAL = 0x40a00;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_HF_GAIN_CAL_IC_ADC_HF_GAIN_CAL = 0x1fff;
        constexpr   int IC_ADC_HF_GAIN_CAL_IC_ADC_HF_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_ADC_HF_GAIN_CAL_IC_ADC_HF_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_HF_OFFSET_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_HF_OFFSET_CAL = 0x40a80;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_HF_OFFSET_CAL_IC_ADC_HF_OFFSET_CAL = 0x1fff;
        constexpr   int IC_ADC_HF_OFFSET_CAL_IC_ADC_HF_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_ADC_HF_OFFSET_CAL_IC_ADC_HF_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_GAIN_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_GAIN_CAL = 0x40b00;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_GAIN_CAL_IC_DAC_LF_GAIN_CAL = 0x3ffff;
        constexpr   int IC_DAC_LF_GAIN_CAL_IC_DAC_LF_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_GAIN_CAL_IC_DAC_LF_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_OFFSET_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_OFFSET_CAL = 0x40b80;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_OFFSET_CAL_IC_DAC_LF_OFFSET_CAL = 0xfffff;
        constexpr   int IC_DAC_LF_OFFSET_CAL_IC_DAC_LF_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_OFFSET_CAL_IC_DAC_LF_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_GAIN_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_GAIN_CAL = 0x40c00;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_GAIN_CAL_IC_DAC_HF_GAIN_CAL = 0xfff;
        constexpr   int IC_DAC_HF_GAIN_CAL_IC_DAC_HF_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_GAIN_CAL_IC_DAC_HF_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_OFFSET_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_OFFSET_CAL = 0x40c40;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_OFFSET_CAL_IC_DAC_HF_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_HF_OFFSET_CAL_IC_DAC_HF_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_OFFSET_CAL_IC_DAC_HF_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_PMU_MEAS_GAIN_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_MEAS_GAIN_CAL = 0x40c80;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_MEAS_GAIN_CAL_IC_ADC_PMU_MEAS_GAIN_CAL = 0xfff;
        constexpr   int IC_ADC_PMU_MEAS_GAIN_CAL_IC_ADC_PMU_MEAS_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_ADC_PMU_MEAS_GAIN_CAL_IC_ADC_PMU_MEAS_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_PMU_MEAS_OFFSET_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_MEAS_OFFSET_CAL = 0x40ca0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_MEAS_OFFSET_CAL_IC_ADC_PMU_MEAS_OFFSET_CAL = 0xfff;
        constexpr   int IC_ADC_PMU_MEAS_OFFSET_CAL_IC_ADC_PMU_MEAS_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_ADC_PMU_MEAS_OFFSET_CAL_IC_ADC_PMU_MEAS_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_PMU_MEAS_GAIN_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_MEAS_GAIN_CAL = 0x40cc0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_MEAS_GAIN_CAL_IC_DAC_PMU_MEAS_GAIN_CAL = 0xfff;
        constexpr   int IC_DAC_PMU_MEAS_GAIN_CAL_IC_DAC_PMU_MEAS_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_PMU_MEAS_GAIN_CAL_IC_DAC_PMU_MEAS_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_PMU_MEAS_OFFSET_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_MEAS_OFFSET_CAL = 0x40ce0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_MEAS_OFFSET_CAL_IC_DAC_PMU_MEAS_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_PMU_MEAS_OFFSET_CAL_IC_DAC_PMU_MEAS_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_PMU_MEAS_OFFSET_CAL_IC_DAC_PMU_MEAS_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_PMU_GAIN_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_GAIN_CAL = 0x40d00;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_GAIN_CAL_IC_PMU_GAIN_CAL = 0xfff;
        constexpr   int IC_PMU_GAIN_CAL_IC_PMU_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_PMU_GAIN_CAL_IC_PMU_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_PMU_OFFSET_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_OFFSET_CAL = 0x40d40;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_OFFSET_CAL_IC_PMU_OFFSET_CAL = 0xfff;
        constexpr   int IC_PMU_OFFSET_CAL_IC_PMU_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_PMU_OFFSET_CAL_IC_PMU_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_BASE_N_OFFSET_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_N_OFFSET_CAL = 0x40d80;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_N_OFFSET_CAL_IC_DAC_HF_BASE_N_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_HF_BASE_N_OFFSET_CAL_IC_DAC_HF_BASE_N_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_N_OFFSET_CAL_IC_DAC_HF_BASE_N_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_BASE_P_OFFSET_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_P_OFFSET_CAL = 0x40dc0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_P_OFFSET_CAL_IC_DAC_HF_BASE_P_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_HF_BASE_P_OFFSET_CAL_IC_DAC_HF_BASE_P_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_P_OFFSET_CAL_IC_DAC_HF_BASE_P_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_BASE_N_OFFSET_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_N_OFFSET_CAL = 0x40e00;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_N_OFFSET_CAL_IC_DAC_LF_BASE_N_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_LF_BASE_N_OFFSET_CAL_IC_DAC_LF_BASE_N_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_N_OFFSET_CAL_IC_DAC_LF_BASE_N_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_BASE_P_OFFSET_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_P_OFFSET_CAL = 0x40e80;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_P_OFFSET_CAL_IC_DAC_LF_BASE_P_OFFSET_CAL = 0xfff;
        constexpr   int IC_DAC_LF_BASE_P_OFFSET_CAL_IC_DAC_LF_BASE_P_OFFSET_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_P_OFFSET_CAL_IC_DAC_LF_BASE_P_OFFSET_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_BASE_N_GAIN_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_N_GAIN_CAL = 0x40f00;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_N_GAIN_CAL_IC_DAC_HF_BASE_N_GAIN_CAL = 0xffffffff;
        constexpr   int IC_DAC_HF_BASE_N_GAIN_CAL_IC_DAC_HF_BASE_N_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_N_GAIN_CAL_IC_DAC_HF_BASE_N_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_HF_BASE_P_GAIN_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HF_BASE_P_GAIN_CAL = 0x40f04;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HF_BASE_P_GAIN_CAL_IC_DAC_HF_BASE_P_GAIN_CAL = 0xffffffff;
        constexpr   int IC_DAC_HF_BASE_P_GAIN_CAL_IC_DAC_HF_BASE_P_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_HF_BASE_P_GAIN_CAL_IC_DAC_HF_BASE_P_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_BASE_N_GAIN_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_N_GAIN_CAL = 0x40f08;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_N_GAIN_CAL_IC_DAC_LF_BASE_N_GAIN_CAL = 0xffffffff;
        constexpr   int IC_DAC_LF_BASE_N_GAIN_CAL_IC_DAC_LF_BASE_N_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_N_GAIN_CAL_IC_DAC_LF_BASE_N_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_LF_BASE_P_GAIN_CAL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LF_BASE_P_GAIN_CAL = 0x40f0c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LF_BASE_P_GAIN_CAL_IC_DAC_LF_BASE_P_GAIN_CAL = 0xffffffff;
        constexpr   int IC_DAC_LF_BASE_P_GAIN_CAL_IC_DAC_LF_BASE_P_GAIN_CAL_OFFSET = 0;
        constexpr   int IC_DAC_LF_BASE_P_GAIN_CAL_IC_DAC_LF_BASE_P_GAIN_CAL_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_CAL_RAM_IDELAY
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CAL_RAM_IDELAY = 0x40f80;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE0 = 0x3f;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE0_OFFSET = 0;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT0 = 0x40;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT0_OFFSET = 6;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN0 = 0x80;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN0_OFFSET = 7;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE1 = 0x3f00;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE1_OFFSET = 8;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT1 = 0x4000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT1_OFFSET = 14;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN1 = 0x8000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN1_OFFSET = 15;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE2 = 0x3f0000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE2_OFFSET = 16;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT2 = 0x400000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT2_OFFSET = 22;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN2 = 0x800000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN2_OFFSET = 23;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE3 = 0x3f000000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE3_OFFSET = 24;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_TAP_VALUE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT3 = 0x40000000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT3_OFFSET = 30;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_DEFAULT3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN3 = 0x80000000;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN3_OFFSET = 31;
        constexpr   int IC_DAC_CAL_RAM_IDELAY_IC_DAC_RAM_IDELAY_WR_EN3_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_CAL_RAM_PIPE_SEL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CAL_RAM_PIPE_SEL = 0x40fa4;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL0 = 0x3;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL0_OFFSET = 0;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE0 = 0x4;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE0_OFFSET = 2;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL1 = 0x18;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL1_OFFSET = 3;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE1 = 0x20;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE1_OFFSET = 5;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL2 = 0xc0;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL2_OFFSET = 6;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE2 = 0x100;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE2_OFFSET = 8;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL3 = 0x600;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL3_OFFSET = 9;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE3 = 0x800;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE3_OFFSET = 11;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL4 = 0x3000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL4_OFFSET = 12;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE4 = 0x4000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE4_OFFSET = 14;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL5 = 0x18000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL5_OFFSET = 15;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE5 = 0x20000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE5_OFFSET = 17;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL6 = 0xc0000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL6_OFFSET = 18;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE6 = 0x100000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE6_OFFSET = 20;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL7 = 0x600000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL7_OFFSET = 21;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE7 = 0x800000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE7_OFFSET = 23;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL8 = 0x3000000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL8_OFFSET = 24;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE8 = 0x4000000;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE8_OFFSET = 26;
        constexpr   int IC_DAC_CAL_RAM_PIPE_SEL_IC_DAC_CAL_RAM_PIPE_SEL_WE8_RESET = 0x0;
        // Definitions for Cal_Cal::IC_DAC_CAL_RAM_CSR
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CAL_RAM_CSR = 0x40fbc;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_UPDATE = 0x1;
        constexpr   int IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_UPDATE_OFFSET = 0;
        constexpr   int IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN = 0x2;
        constexpr   int IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN_OFFSET = 1;
        constexpr   int IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_UPDATE_WR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_BUSY = 0x4;
        constexpr   int IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_BUSY_OFFSET = 2;
        constexpr   int IC_DAC_CAL_RAM_CSR_IC_DAC_CAL_RAM_CSR_BUSY_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_CAL_RAM_IDELAY
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CAL_RAM_IDELAY = 0x40fc0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE0 = 0x3f;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE0_OFFSET = 0;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT0 = 0x40;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT0_OFFSET = 6;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN0 = 0x80;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN0_OFFSET = 7;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE1 = 0x3f00;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE1_OFFSET = 8;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT1 = 0x4000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT1_OFFSET = 14;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN1 = 0x8000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN1_OFFSET = 15;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE2 = 0x3f0000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE2_OFFSET = 16;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT2 = 0x400000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT2_OFFSET = 22;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN2 = 0x800000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN2_OFFSET = 23;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE3 = 0x3f000000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE3_OFFSET = 24;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_TAP_VALUE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT3 = 0x40000000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT3_OFFSET = 30;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_DEFAULT3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN3 = 0x80000000;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN3_OFFSET = 31;
        constexpr   int IC_ADC_CAL_RAM_IDELAY_IC_ADC_RAM_IDELAY_WR_EN3_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_CAL_RAM_PIPE_SEL
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CAL_RAM_PIPE_SEL = 0x40fe4;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL0 = 0x3;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL0_OFFSET = 0;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE0 = 0x4;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE0_OFFSET = 2;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL1 = 0x18;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL1_OFFSET = 3;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE1 = 0x20;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE1_OFFSET = 5;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL2 = 0xc0;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL2_OFFSET = 6;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE2 = 0x100;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE2_OFFSET = 8;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL3 = 0x600;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL3_OFFSET = 9;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE3 = 0x800;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE3_OFFSET = 11;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL4 = 0x3000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL4_OFFSET = 12;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE4 = 0x4000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE4_OFFSET = 14;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL5 = 0x18000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL5_OFFSET = 15;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE5 = 0x20000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE5_OFFSET = 17;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL6 = 0xc0000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL6_OFFSET = 18;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE6 = 0x100000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE6_OFFSET = 20;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL7 = 0x600000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL7_OFFSET = 21;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE7 = 0x800000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE7_OFFSET = 23;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL8 = 0x3000000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL8_OFFSET = 24;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE8 = 0x4000000;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE8_OFFSET = 26;
        constexpr   int IC_ADC_CAL_RAM_PIPE_SEL_IC_ADC_CAL_RAM_PIPE_SEL_WE8_RESET = 0x0;
        // Definitions for Cal_Cal::IC_ADC_CAL_RAM_CSR
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CAL_RAM_CSR = 0x40ffc;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_UPDATE = 0x1;
        constexpr   int IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_UPDATE_OFFSET = 0;
        constexpr   int IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN = 0x2;
        constexpr   int IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN_OFFSET = 1;
        constexpr   int IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_UPDATE_WR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_BUSY = 0x4;
        constexpr   int IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_BUSY_OFFSET = 2;
        constexpr   int IC_ADC_CAL_RAM_CSR_IC_ADC_CAL_RAM_CSR_BUSY_RESET = 0x0;
      // End Module Cal
      // Begin Module Clock
        // Definitions for Clock_Clock::IC_CLK_ENA
        constexpr  XDB::REG_ADDR_TYPE IC_CLK_ENA = 0x40220;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_IC_CLK_ENA_ADC_HF = 0x1;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_ADC_HF_OFFSET = 0;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_ADC_HF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_IC_CLK_ENA_ADC_LF = 0x2;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_ADC_LF_OFFSET = 1;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_ADC_LF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_IC_CLK_ENA_DAC_HF = 0x4;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_DAC_HF_OFFSET = 2;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_DAC_HF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_IC_CLK_ENA_DAC_LF = 0x8;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_DAC_LF_OFFSET = 3;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_DAC_LF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_IC_CLK_ENA_GBS_SEL = 0x10;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_GBS_SEL_OFFSET = 4;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_GBS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_ENA_IC_CLK_ENA_GBS = 0x20;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_GBS_OFFSET = 5;
        constexpr   int IC_CLK_ENA_IC_CLK_ENA_GBS_RESET = 0x0;
        // Definitions for Clock_Clock::IC_CLK_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_CLK_CTRL = 0x40224;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_IC_CLK_CTRL_DAC_LD = 0x1;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_DAC_LD_OFFSET = 0;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_DAC_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_IC_CLK_CTRL_DAC_ENA = 0x2;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_DAC_ENA_OFFSET = 1;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_DAC_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_IC_CLK_CTRL_DAC_MGT_PWR_DOWN = 0x4;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_DAC_MGT_PWR_DOWN_OFFSET = 2;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_DAC_MGT_PWR_DOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_IC_CLK_CTRL_GGS_LD = 0x10;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_GGS_LD_OFFSET = 4;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_GGS_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_IC_CLK_CTRL_GGS_ENA = 0x20;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_GGS_ENA_OFFSET = 5;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_GGS_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_IC_CLK_CTRL_GGS_MGT_PWR_DOWN = 0x40;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_GGS_MGT_PWR_DOWN_OFFSET = 6;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_GGS_MGT_PWR_DOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_IC_CLK_CTRL_ADC_LD = 0x100;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_ADC_LD_OFFSET = 8;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_ADC_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_IC_CLK_CTRL_ADC_ENA = 0x200;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_ADC_ENA_OFFSET = 9;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_ADC_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CLK_CTRL_IC_CLK_CTRL_ADC_MGT_PWR_DOWN = 0x400;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_ADC_MGT_PWR_DOWN_OFFSET = 10;
        constexpr   int IC_CLK_CTRL_IC_CLK_CTRL_ADC_MGT_PWR_DOWN_RESET = 0x0;
        // Definitions for Clock_Clock::IC_DAC_HIGH_CNT
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_HIGH_CNT = 0x40240;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_HIGH_CNT_IC_DAC_HIGH_CNT = 0x1ffffff;
        constexpr   int IC_DAC_HIGH_CNT_IC_DAC_HIGH_CNT_OFFSET = 0;
        constexpr   int IC_DAC_HIGH_CNT_IC_DAC_HIGH_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_DAC_LOW_CNT
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_LOW_CNT = 0x40244;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_LOW_CNT_IC_DAC_LOW_CNT = 0x1ffffff;
        constexpr   int IC_DAC_LOW_CNT_IC_DAC_LOW_CNT_OFFSET = 0;
        constexpr   int IC_DAC_LOW_CNT_IC_DAC_LOW_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_DAC_CLK_START_PHASE
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_CLK_START_PHASE = 0x4024c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_CLK_START_PHASE_IC_DAC_CLK_START_PHASE = 0x3ffffff;
        constexpr   int IC_DAC_CLK_START_PHASE_IC_DAC_CLK_START_PHASE_OFFSET = 0;
        constexpr   int IC_DAC_CLK_START_PHASE_IC_DAC_CLK_START_PHASE_RESET = 0x0;
        // Definitions for Clock_Clock::IC_ADC_HIGH_CNT
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_HIGH_CNT = 0x40260;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_HIGH_CNT_IC_ADC_HIGH_CNT = 0x1ffffff;
        constexpr   int IC_ADC_HIGH_CNT_IC_ADC_HIGH_CNT_OFFSET = 0;
        constexpr   int IC_ADC_HIGH_CNT_IC_ADC_HIGH_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_ADC_LOW_CNT
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_LOW_CNT = 0x40264;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_LOW_CNT_IC_ADC_LOW_CNT = 0x1ffffff;
        constexpr   int IC_ADC_LOW_CNT_IC_ADC_LOW_CNT_OFFSET = 0;
        constexpr   int IC_ADC_LOW_CNT_IC_ADC_LOW_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_ADC_CLK_START_PHASE
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_CLK_START_PHASE = 0x4026c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_CLK_START_PHASE_IC_ADC_CLK_START_PHASE = 0x3ffffff;
        constexpr   int IC_ADC_CLK_START_PHASE_IC_ADC_CLK_START_PHASE_OFFSET = 0;
        constexpr   int IC_ADC_CLK_START_PHASE_IC_ADC_CLK_START_PHASE_RESET = 0x0;
        // Definitions for Clock_Clock::IC_GGS_HIGH_CNT
        constexpr  XDB::REG_ADDR_TYPE IC_GGS_HIGH_CNT = 0x40270;
        constexpr   XDB::REG_MASK_TYPE IC_GGS_HIGH_CNT_IC_GGS_HIGH_CNT = 0x1ffffff;
        constexpr   int IC_GGS_HIGH_CNT_IC_GGS_HIGH_CNT_OFFSET = 0;
        constexpr   int IC_GGS_HIGH_CNT_IC_GGS_HIGH_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_GGS_LOW_CNT
        constexpr  XDB::REG_ADDR_TYPE IC_GGS_LOW_CNT = 0x40274;
        constexpr   XDB::REG_MASK_TYPE IC_GGS_LOW_CNT_IC_GGS_LOW_CNT = 0x1ffffff;
        constexpr   int IC_GGS_LOW_CNT_IC_GGS_LOW_CNT_OFFSET = 0;
        constexpr   int IC_GGS_LOW_CNT_IC_GGS_LOW_CNT_RESET = 0x0;
        // Definitions for Clock_Clock::IC_GGS_CLK_START_PHASE
        constexpr  XDB::REG_ADDR_TYPE IC_GGS_CLK_START_PHASE = 0x4027c;
        constexpr   XDB::REG_MASK_TYPE IC_GGS_CLK_START_PHASE_IC_GGS_CLK_START_PHASE = 0x3ffffff;
        constexpr   int IC_GGS_CLK_START_PHASE_IC_GGS_CLK_START_PHASE_OFFSET = 0;
        constexpr   int IC_GGS_CLK_START_PHASE_IC_GGS_CLK_START_PHASE_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_ADC_CLK
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_ADC_CLK = 0x40380;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_ADC_CLK_IC_MEAS_ADC_CLK = 0xffffffff;
        constexpr   int IC_MEAS_ADC_CLK_IC_MEAS_ADC_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_ADC_CLK_IC_MEAS_ADC_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DAC_CLK
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DAC_CLK = 0x40384;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DAC_CLK_IC_MEAS_DAC_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DAC_CLK_IC_MEAS_DAC_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DAC_CLK_IC_MEAS_DAC_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_ADC_PAR_CLK
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_ADC_PAR_CLK = 0x40388;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_ADC_PAR_CLK_IC_MEAS_ADC_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_ADC_PAR_CLK_IC_MEAS_ADC_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_ADC_PAR_CLK_IC_MEAS_ADC_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DAC_PAR_CLK
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DAC_PAR_CLK = 0x4038c;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DAC_PAR_CLK_IC_MEAS_DAC_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DAC_PAR_CLK_IC_MEAS_DAC_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DAC_PAR_CLK_IC_MEAS_DAC_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DAC_RAM_DATA_CLK
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DAC_RAM_DATA_CLK = 0x40390;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DAC_RAM_DATA_CLK_IC_MEAS_DAC_RAM_DATA_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DAC_RAM_DATA_CLK_IC_MEAS_DAC_RAM_DATA_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DAC_RAM_DATA_CLK_IC_MEAS_DAC_RAM_DATA_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DCM_DAC_CLK
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DCM_DAC_CLK = 0x40394;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DCM_DAC_CLK_IC_MEAS_DCM_DAC_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DCM_DAC_CLK_IC_MEAS_DCM_DAC_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DCM_DAC_CLK_IC_MEAS_DCM_DAC_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_ADC_RAM_DATA_CLK
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_ADC_RAM_DATA_CLK = 0x40398;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_ADC_RAM_DATA_CLK_IC_MEAS_ADC_RAM_DATA_CLK = 0xffffffff;
        constexpr   int IC_MEAS_ADC_RAM_DATA_CLK_IC_MEAS_ADC_RAM_DATA_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_ADC_RAM_DATA_CLK_IC_MEAS_ADC_RAM_DATA_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DATA_TX_PAR_CLK
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_TX_PAR_CLK = 0x403a0;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_TX_PAR_CLK_IC_MEAS_DATA_TX_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DATA_TX_PAR_CLK_IC_MEAS_DATA_TX_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_TX_PAR_CLK_IC_MEAS_DATA_TX_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_DATA_RX_PAR_CLK
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_RX_PAR_CLK = 0x403a4;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_RX_PAR_CLK_IC_MEAS_DATA_RX_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_DATA_RX_PAR_CLK_IC_MEAS_DATA_RX_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_RX_PAR_CLK_IC_MEAS_DATA_RX_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_TRIGGER_TX_PAR_CLK
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_TRIGGER_TX_PAR_CLK = 0x403a8;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_TRIGGER_TX_PAR_CLK_IC_MEAS_TRIGGER_TX_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_TRIGGER_TX_PAR_CLK_IC_MEAS_TRIGGER_TX_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_TRIGGER_TX_PAR_CLK_IC_MEAS_TRIGGER_TX_PAR_CLK_RESET = 0x0;
        // Definitions for Clock_Clock::IC_MEAS_TRIGGER_RX_PAR_CLK
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_TRIGGER_RX_PAR_CLK = 0x403ac;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_TRIGGER_RX_PAR_CLK_IC_MEAS_TRIGGER_RX_PAR_CLK = 0xffffffff;
        constexpr   int IC_MEAS_TRIGGER_RX_PAR_CLK_IC_MEAS_TRIGGER_RX_PAR_CLK_OFFSET = 0;
        constexpr   int IC_MEAS_TRIGGER_RX_PAR_CLK_IC_MEAS_TRIGGER_RX_PAR_CLK_RESET = 0x0;
      // End Module Clock
      // Begin Module Dds
        // Definitions for Dds_Dds::IC_CFR1
        constexpr  XDB::REG_ADDR_TYPE IC_CFR1 = 0x40280;
        constexpr   XDB::REG_MASK_TYPE IC_CFR1_IC_CFR1 = 0xffffffff;
        constexpr   int IC_CFR1_IC_CFR1_OFFSET = 0;
        constexpr   int IC_CFR1_IC_CFR1_RESET = 0x0;
        // Definitions for Dds_Dds::IC_CFR2_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_CFR2_LOW = 0x40288;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_CHARGE_PUMP = 0x38;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CHARGE_PUMP_OFFSET = 3;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CHARGE_PUMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_CLK2_DIVIDER = 0xf00;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK2_DIVIDER_OFFSET = 8;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK2_DIVIDER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_REFIN_DIVIDER = 0xf000;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_REFIN_DIVIDER_OFFSET = 12;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_REFIN_DIVIDER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_SYS_CLK_SEL = 0x10000;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_SYS_CLK_SEL_OFFSET = 16;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_SYS_CLK_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_INPUT = 0xc0000;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_INPUT_OFFSET = 18;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_INPUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN = 0x100000;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN_OFFSET = 20;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_PWR_DOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_CLK_DIVIDER_RATIO = 0x600000;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DIVIDER_RATIO_OFFSET = 21;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DIVIDER_RATIO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN = 0x800000;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN_OFFSET = 23;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DIVIDER_PWR_DOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_LOCK_DETECT_MODE = 0x1000000;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_LOCK_DETECT_MODE_OFFSET = 24;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_LOCK_DETECT_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_LOCK_DETECT_ENA = 0x2000000;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_LOCK_DETECT_ENA_OFFSET = 25;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_LOCK_DETECT_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE = 0x1c000000;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE_OFFSET = 26;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_FALLING_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE = 0xe0000000;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE_OFFSET = 29;
        constexpr   int IC_CFR2_LOW_IC_CFR2_LOW_CLK_DRIVER_RISING_EDGE_RESET = 0x0;
        // Definitions for Dds_Dds::IC_CFR2_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_CFR2_HIGH = 0x4028c;
        constexpr   XDB::REG_MASK_TYPE IC_CFR2_HIGH_IC_CFR2_HIGH = 0xffffffff;
        constexpr   int IC_CFR2_HIGH_IC_CFR2_HIGH_OFFSET = 0;
        constexpr   int IC_CFR2_HIGH_IC_CFR2_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_RDFTW
        constexpr  XDB::REG_ADDR_TYPE IC_RDFTW = 0x40290;
        constexpr   XDB::REG_MASK_TYPE IC_RDFTW_IC_RDFTW = 0xffffffff;
        constexpr   int IC_RDFTW_IC_RDFTW_OFFSET = 0;
        constexpr   int IC_RDFTW_IC_RDFTW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_FDFTW
        constexpr  XDB::REG_ADDR_TYPE IC_FDFTW = 0x40298;
        constexpr   XDB::REG_MASK_TYPE IC_FDFTW_IC_FDFTW = 0xffffffff;
        constexpr   int IC_FDFTW_IC_FDFTW_OFFSET = 0;
        constexpr   int IC_FDFTW_IC_FDFTW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_RSRR
        constexpr  XDB::REG_ADDR_TYPE IC_RSRR = 0x402a0;
        constexpr   XDB::REG_MASK_TYPE IC_RSRR_IC_RSRR = 0xffffffff;
        constexpr   int IC_RSRR_IC_RSRR_OFFSET = 0;
        constexpr   int IC_RSRR_IC_RSRR_RESET = 0x0;
        // Definitions for Dds_Dds::IC_FSRR
        constexpr  XDB::REG_ADDR_TYPE IC_FSRR = 0x402a8;
        constexpr   XDB::REG_MASK_TYPE IC_FSRR_IC_FSRR = 0xffffffff;
        constexpr   int IC_FSRR_IC_FSRR_OFFSET = 0;
        constexpr   int IC_FSRR_IC_FSRR_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR0_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_PCR0_LOW = 0x402b0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR0_LOW_IC_PCR0_LOW = 0xffffffff;
        constexpr   int IC_PCR0_LOW_IC_PCR0_LOW_OFFSET = 0;
        constexpr   int IC_PCR0_LOW_IC_PCR0_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR0_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_PCR0_HIGH = 0x402b4;
        constexpr   XDB::REG_MASK_TYPE IC_PCR0_HIGH_IC_PCR0_HIGH = 0x1ffff;
        constexpr   int IC_PCR0_HIGH_IC_PCR0_HIGH_OFFSET = 0;
        constexpr   int IC_PCR0_HIGH_IC_PCR0_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR1_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_PCR1_LOW = 0x402b8;
        constexpr   XDB::REG_MASK_TYPE IC_PCR1_LOW_IC_PCR1_LOW = 0xffffffff;
        constexpr   int IC_PCR1_LOW_IC_PCR1_LOW_OFFSET = 0;
        constexpr   int IC_PCR1_LOW_IC_PCR1_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR1_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_PCR1_HIGH = 0x402bc;
        constexpr   XDB::REG_MASK_TYPE IC_PCR1_HIGH_IC_PCR1_HIGH = 0x1ffff;
        constexpr   int IC_PCR1_HIGH_IC_PCR1_HIGH_OFFSET = 0;
        constexpr   int IC_PCR1_HIGH_IC_PCR1_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR2_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_PCR2_LOW = 0x402c0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR2_LOW_IC_PCR2_LOW = 0xffffffff;
        constexpr   int IC_PCR2_LOW_IC_PCR2_LOW_OFFSET = 0;
        constexpr   int IC_PCR2_LOW_IC_PCR2_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR2_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_PCR2_HIGH = 0x402c4;
        constexpr   XDB::REG_MASK_TYPE IC_PCR2_HIGH_IC_PCR2_HIGH = 0x1ffff;
        constexpr   int IC_PCR2_HIGH_IC_PCR2_HIGH_OFFSET = 0;
        constexpr   int IC_PCR2_HIGH_IC_PCR2_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR3_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_PCR3_LOW = 0x402c8;
        constexpr   XDB::REG_MASK_TYPE IC_PCR3_LOW_IC_PCR3_LOW = 0xffffffff;
        constexpr   int IC_PCR3_LOW_IC_PCR3_LOW_OFFSET = 0;
        constexpr   int IC_PCR3_LOW_IC_PCR3_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR3_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_PCR3_HIGH = 0x402cc;
        constexpr   XDB::REG_MASK_TYPE IC_PCR3_HIGH_IC_PCR3_HIGH = 0x1ffff;
        constexpr   int IC_PCR3_HIGH_IC_PCR3_HIGH_OFFSET = 0;
        constexpr   int IC_PCR3_HIGH_IC_PCR3_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR4_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_PCR4_LOW = 0x402d0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR4_LOW_IC_PCR4_LOW = 0xffffffff;
        constexpr   int IC_PCR4_LOW_IC_PCR4_LOW_OFFSET = 0;
        constexpr   int IC_PCR4_LOW_IC_PCR4_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR4_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_PCR4_HIGH = 0x402d4;
        constexpr   XDB::REG_MASK_TYPE IC_PCR4_HIGH_IC_PCR4_HIGH = 0x1ffff;
        constexpr   int IC_PCR4_HIGH_IC_PCR4_HIGH_OFFSET = 0;
        constexpr   int IC_PCR4_HIGH_IC_PCR4_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR5_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_PCR5_LOW = 0x402d8;
        constexpr   XDB::REG_MASK_TYPE IC_PCR5_LOW_IC_PCR5_LOW = 0xffffffff;
        constexpr   int IC_PCR5_LOW_IC_PCR5_LOW_OFFSET = 0;
        constexpr   int IC_PCR5_LOW_IC_PCR5_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR5_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_PCR5_HIGH = 0x402dc;
        constexpr   XDB::REG_MASK_TYPE IC_PCR5_HIGH_IC_PCR5_HIGH = 0x1ffff;
        constexpr   int IC_PCR5_HIGH_IC_PCR5_HIGH_OFFSET = 0;
        constexpr   int IC_PCR5_HIGH_IC_PCR5_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR6_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_PCR6_LOW = 0x402e0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR6_LOW_IC_PCR6_LOW = 0xffffffff;
        constexpr   int IC_PCR6_LOW_IC_PCR6_LOW_OFFSET = 0;
        constexpr   int IC_PCR6_LOW_IC_PCR6_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR6_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_PCR6_HIGH = 0x402e4;
        constexpr   XDB::REG_MASK_TYPE IC_PCR6_HIGH_IC_PCR6_HIGH = 0x1ffff;
        constexpr   int IC_PCR6_HIGH_IC_PCR6_HIGH_OFFSET = 0;
        constexpr   int IC_PCR6_HIGH_IC_PCR6_HIGH_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR7_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_PCR7_LOW = 0x402e8;
        constexpr   XDB::REG_MASK_TYPE IC_PCR7_LOW_IC_PCR7_LOW = 0xffffffff;
        constexpr   int IC_PCR7_LOW_IC_PCR7_LOW_OFFSET = 0;
        constexpr   int IC_PCR7_LOW_IC_PCR7_LOW_RESET = 0x0;
        // Definitions for Dds_Dds::IC_PCR7_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_PCR7_HIGH = 0x402ec;
        constexpr   XDB::REG_MASK_TYPE IC_PCR7_HIGH_IC_PCR7_HIGH_CLK_FREQ = 0xffff;
        constexpr   int IC_PCR7_HIGH_IC_PCR7_HIGH_CLK_FREQ_OFFSET = 0;
        constexpr   int IC_PCR7_HIGH_IC_PCR7_HIGH_CLK_FREQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PCR7_HIGH_IC_PCR7_HIGH_CLK_PHASE = 0x3fff0000;
        constexpr   int IC_PCR7_HIGH_IC_PCR7_HIGH_CLK_PHASE_OFFSET = 16;
        constexpr   int IC_PCR7_HIGH_IC_PCR7_HIGH_CLK_PHASE_RESET = 0x0;
      // End Module Dds
      // Begin Module Memory
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_W
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BUS_W = 0x40500;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BUS_W_IC_ADC_MEM_ADDR_BUS_W = 0x1fffff;
        constexpr   int IC_ADC_MEM_ADDR_BUS_W_IC_ADC_MEM_ADDR_BUS_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BUS_W_IC_ADC_MEM_ADDR_BUS_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_R
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BUS_R = 0x40504;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BUS_R_IC_ADC_MEM_ADDR_BUS_R = 0x1fffff;
        constexpr   int IC_ADC_MEM_ADDR_BUS_R_IC_ADC_MEM_ADDR_BUS_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BUS_R_IC_ADC_MEM_ADDR_BUS_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_DATA_W
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_DATA_W = 0x40508;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_DATA_W_IC_ADC_MEM_DATA_W = 0xffffffff;
        constexpr   int IC_ADC_MEM_DATA_W_IC_ADC_MEM_DATA_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_DATA_W_IC_ADC_MEM_DATA_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_SYNC_W
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_SYNC_W = 0x4050c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_SYNC_W_IC_ADC_MEM_SYNC_W = 0xf;
        constexpr   int IC_ADC_MEM_SYNC_W_IC_ADC_MEM_SYNC_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_SYNC_W_IC_ADC_MEM_SYNC_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_DATA_R
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_DATA_R = 0x40510;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_DATA_R_IC_ADC_MEM_DATA_R = 0xffffffff;
        constexpr   int IC_ADC_MEM_DATA_R_IC_ADC_MEM_DATA_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_DATA_R_IC_ADC_MEM_DATA_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_SYNC_R
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_SYNC_R = 0x40514;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_SYNC_R_IC_ADC_MEM_SYNC_R = 0xf;
        constexpr   int IC_ADC_MEM_SYNC_R_IC_ADC_MEM_SYNC_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_SYNC_R_IC_ADC_MEM_SYNC_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BLOCK_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BLOCK_COUNT = 0x40518;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BLOCK_COUNT_IC_ADC_MEM_ADDR_BLOCK_COUNT = 0xffffffff;
        constexpr   int IC_ADC_MEM_ADDR_BLOCK_COUNT_IC_ADC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BLOCK_COUNT_IC_ADC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_BLOCK_XFER_CSR
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_BLOCK_XFER_CSR = 0x4051c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_BLOCK_XFER_CSR_IC_ADC_MEM_BLOCK_XFER_CSR = 0x7;
        constexpr   int IC_ADC_MEM_BLOCK_XFER_CSR_IC_ADC_MEM_BLOCK_XFER_CSR_OFFSET = 0;
        constexpr   int IC_ADC_MEM_BLOCK_XFER_CSR_IC_ADC_MEM_BLOCK_XFER_CSR_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_W
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BUS_W = 0x40700;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BUS_W_IC_DAC_MEM_ADDR_BUS_W = 0x1fffff;
        constexpr   int IC_DAC_MEM_ADDR_BUS_W_IC_DAC_MEM_ADDR_BUS_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BUS_W_IC_DAC_MEM_ADDR_BUS_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_R
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BUS_R = 0x40704;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BUS_R_IC_DAC_MEM_ADDR_BUS_R = 0x1fffff;
        constexpr   int IC_DAC_MEM_ADDR_BUS_R_IC_DAC_MEM_ADDR_BUS_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BUS_R_IC_DAC_MEM_ADDR_BUS_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_DATA_W
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_DATA_W = 0x40708;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_DATA_W_IC_DAC_MEM_DATA_W = 0xffffffff;
        constexpr   int IC_DAC_MEM_DATA_W_IC_DAC_MEM_DATA_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_DATA_W_IC_DAC_MEM_DATA_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_SYNC_W
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_SYNC_W = 0x4070c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_SYNC_W_IC_DAC_MEM_SYNC_W = 0xf;
        constexpr   int IC_DAC_MEM_SYNC_W_IC_DAC_MEM_SYNC_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_SYNC_W_IC_DAC_MEM_SYNC_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_DATA_R
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_DATA_R = 0x40710;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_DATA_R_IC_DAC_MEM_DATA_R = 0xffffffff;
        constexpr   int IC_DAC_MEM_DATA_R_IC_DAC_MEM_DATA_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_DATA_R_IC_DAC_MEM_DATA_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_SYNC_R
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_SYNC_R = 0x40714;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_SYNC_R_IC_DAC_MEM_SYNC_R = 0xf;
        constexpr   int IC_DAC_MEM_SYNC_R_IC_DAC_MEM_SYNC_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_SYNC_R_IC_DAC_MEM_SYNC_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BLOCK_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BLOCK_COUNT = 0x40718;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BLOCK_COUNT_IC_DAC_MEM_ADDR_BLOCK_COUNT = 0xffffffff;
        constexpr   int IC_DAC_MEM_ADDR_BLOCK_COUNT_IC_DAC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BLOCK_COUNT_IC_DAC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_BLOCK_XFER_CSR
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_BLOCK_XFER_CSR = 0x4071c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_BLOCK_XFER_CSR_IC_DAC_MEM_BLOCK_XFER_CSR = 0xffffffff;
        constexpr   int IC_DAC_MEM_BLOCK_XFER_CSR_IC_DAC_MEM_BLOCK_XFER_CSR_OFFSET = 0;
        constexpr   int IC_DAC_MEM_BLOCK_XFER_CSR_IC_DAC_MEM_BLOCK_XFER_CSR_RESET = 0x0;
      // End Module Memory
      // Begin Module Mux
        // Definitions for Mux_Mux::IC_IO_MUX_RELAYS1
        constexpr  XDB::REG_ADDR_TYPE IC_IO_MUX_RELAYS1 = 0x40200;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_ADC_CH = 0x1;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_ADC_CH_OFFSET = 0;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_ADC_CH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_P_LOOP = 0x2;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_P_LOOP_OFFSET = 1;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_P_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_HF_HI = 0x4;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_HF_HI_OFFSET = 2;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_HF_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_HI = 0x8;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_HI_OFFSET = 3;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_HS_P = 0x10;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_HS_P_OFFSET = 4;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_HS_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_S_DAC_P = 0x20;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_S_DAC_P_OFFSET = 5;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_S_DAC_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_F_DAC_P = 0x40;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_F_DAC_P_OFFSET = 6;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_F_DAC_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_CH_S_P = 0x80;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_CH_S_P_OFFSET = 7;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_CH_S_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_CH = 0x100;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_CH_OFFSET = 8;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_CH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_HF_LO = 0x200;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_HF_LO_OFFSET = 9;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_HF_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_N_LOOP = 0x400;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_N_LOOP_OFFSET = 10;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_N_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_LO = 0x800;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_LO_OFFSET = 11;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_LS = 0x1000;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_LS_OFFSET = 12;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_LF_LS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_S_DAC_N = 0x2000;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_S_DAC_N_OFFSET = 13;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_S_DAC_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_F_DAC_N = 0x4000;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_F_DAC_N_OFFSET = 14;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_PMU_F_DAC_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_COMM = 0x8000;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_COMM_OFFSET = 15;
        constexpr   int IC_IO_MUX_RELAYS1_IC_IO_MUX_RELAYS1_DAC_COMM_RESET = 0x0;
        // Definitions for Mux_Mux::IC_IO_MUX_RELAYS2
        constexpr  XDB::REG_ADDR_TYPE IC_IO_MUX_RELAYS2 = 0x40204;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_S_ADC_P = 0x1;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_S_ADC_P_OFFSET = 0;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_S_ADC_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_F_ADC_P = 0x2;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_F_ADC_P_OFFSET = 1;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_F_ADC_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_P_LOOP = 0x4;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_P_LOOP_OFFSET = 2;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_P_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_LF_HI = 0x8;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_LF_HI_OFFSET = 3;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_LF_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_HI = 0x10;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_HI_OFFSET = 4;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_LF_LO = 0x20;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_LF_LO_OFFSET = 5;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_LF_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_LO = 0x40;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_LO_OFFSET = 6;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_N_LOOP = 0x80;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_N_LOOP_OFFSET = 7;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_N_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_F_ADC_N = 0x100;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_F_ADC_N_OFFSET = 8;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_F_ADC_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_S_ADC_N = 0x200;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_S_ADC_N_OFFSET = 9;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_PMU_S_ADC_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_CAL_P_LOOP = 0x400;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_CAL_P_LOOP_OFFSET = 10;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_CAL_P_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_CAL_N_LOOP = 0x800;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_CAL_N_LOOP_OFFSET = 11;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_CAL_N_LOOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE = 0x1000;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE_OFFSET = 12;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_TERM_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM = 0x2000;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM_OFFSET = 13;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_HI_TERM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM = 0x4000;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM_OFFSET = 14;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_ADC_HF_LO_TERM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_DAC_CH_S_N = 0x8000;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_DAC_CH_S_N_OFFSET = 15;
        constexpr   int IC_IO_MUX_RELAYS2_IC_IO_MUX_RELAYS2_DAC_CH_S_N_RESET = 0x0;
      // End Module Mux
      // Begin Module Pmu
        // Definitions for Pmu_Pmu::IC_DAC_PMU_VFORCE
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_VFORCE = 0x40100;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_VFORCE_IC_DAC_PMU_VFORCE = 0xffff;
        constexpr   int IC_DAC_PMU_VFORCE_IC_DAC_PMU_VFORCE_OFFSET = 0;
        constexpr   int IC_DAC_PMU_VFORCE_IC_DAC_PMU_VFORCE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_IFORCE
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_IFORCE = 0x40104;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_IFORCE_IC_DAC_PMU_IFORCE = 0xffff;
        constexpr   int IC_DAC_PMU_IFORCE_IC_DAC_PMU_IFORCE_OFFSET = 0;
        constexpr   int IC_DAC_PMU_IFORCE_IC_DAC_PMU_IFORCE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_CLAMP_P
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_CLAMP_P = 0x40108;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CLAMP_P_IC_DAC_PMU_CLAMP_P = 0xffff;
        constexpr   int IC_DAC_PMU_CLAMP_P_IC_DAC_PMU_CLAMP_P_OFFSET = 0;
        constexpr   int IC_DAC_PMU_CLAMP_P_IC_DAC_PMU_CLAMP_P_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_CLAMP_N
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_CLAMP_N = 0x4010c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CLAMP_N_IC_DAC_PMU_CLAMP_N = 0xffff;
        constexpr   int IC_DAC_PMU_CLAMP_N_IC_DAC_PMU_CLAMP_N_OFFSET = 0;
        constexpr   int IC_DAC_PMU_CLAMP_N_IC_DAC_PMU_CLAMP_N_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_VFORCE
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_VFORCE = 0x40110;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_VFORCE_IC_ADC_PMU_VFORCE = 0xffff;
        constexpr   int IC_ADC_PMU_VFORCE_IC_ADC_PMU_VFORCE_OFFSET = 0;
        constexpr   int IC_ADC_PMU_VFORCE_IC_ADC_PMU_VFORCE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_IFORCE
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_IFORCE = 0x40114;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_IFORCE_IC_ADC_PMU_IFORCE = 0xffff;
        constexpr   int IC_ADC_PMU_IFORCE_IC_ADC_PMU_IFORCE_OFFSET = 0;
        constexpr   int IC_ADC_PMU_IFORCE_IC_ADC_PMU_IFORCE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_CLAMP_P
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_CLAMP_P = 0x40118;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CLAMP_P_IC_ADC_PMU_CLAMP_P = 0xffff;
        constexpr   int IC_ADC_PMU_CLAMP_P_IC_ADC_PMU_CLAMP_P_OFFSET = 0;
        constexpr   int IC_ADC_PMU_CLAMP_P_IC_ADC_PMU_CLAMP_P_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_CLAMP_N
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_CLAMP_N = 0x4011c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CLAMP_N_IC_ADC_PMU_CLAMP_N = 0xffff;
        constexpr   int IC_ADC_PMU_CLAMP_N_IC_ADC_PMU_CLAMP_N_OFFSET = 0;
        constexpr   int IC_ADC_PMU_CLAMP_N_IC_ADC_PMU_CLAMP_N_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_CTRL = 0x40120;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_ENA = 0xf;
        constexpr   int IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_ENA_OFFSET = 0;
        constexpr   int IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_RANGE = 0x70;
        constexpr   int IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_RANGE_OFFSET = 4;
        constexpr   int IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_MODE = 0x380;
        constexpr   int IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_MODE_OFFSET = 7;
        constexpr   int IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_MODE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_CTRL = 0x40124;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_ENA = 0xf;
        constexpr   int IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_ENA_OFFSET = 0;
        constexpr   int IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_RANGE = 0x70;
        constexpr   int IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_RANGE_OFFSET = 4;
        constexpr   int IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_MODE = 0x380;
        constexpr   int IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_MODE_OFFSET = 7;
        constexpr   int IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_MODE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RD
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RD = 0x40128;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RD_IC_PMU_DBG_RD_DAT = 0xffffffff;
        constexpr   int IC_PMU_DBG_RD_IC_PMU_DBG_RD_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RD_IC_PMU_DBG_RD_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_DAT
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_DAT = 0x4012c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAT = 0xffffff;
        constexpr   int IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV = 0x40000000;
        constexpr   int IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV_OFFSET = 30;
        constexpr   int IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_ACTIVE = 0x80000000;
        constexpr   int IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_ACTIVE_OFFSET = 31;
        constexpr   int IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_ACTIVE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_WRREQ
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_WRREQ = 0x40130;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_WRREQ_IC_PMU_DBG_WRREQ_VAL = 0xffffffff;
        constexpr   int IC_PMU_DBG_WRREQ_IC_PMU_DBG_WRREQ_VAL_OFFSET = 0;
        constexpr   int IC_PMU_DBG_WRREQ_IC_PMU_DBG_WRREQ_VAL_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_CLMP_V
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_CLMP_V = 0x40134;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_CLMP_V_IC_PMU_DBG_GO_CLMP_V_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_CLMP_IOTH
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_CLMP_IOTH = 0x40138;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_CLMP_IOTH_IC_PMU_DBG_GO_CLMP_IOTH_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_V
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_FRC_V = 0x4013c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_FRC_V_IC_PMU_DBG_GO_FRC_V_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_DATA
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_DATA = 0x40140;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_DATA_IC_DAC_PMU_DATA = 0xffffffff;
        constexpr   int IC_DAC_PMU_DATA_IC_DAC_PMU_DATA_OFFSET = 0;
        constexpr   int IC_DAC_PMU_DATA_IC_DAC_PMU_DATA_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_I2UA
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_FRC_I2UA = 0x40144;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_FRC_I2UA_IC_PMU_DBG_GO_FRC_I2UA_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_SAMPLE_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_SAMPLE_COUNT = 0x40148;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_SAMPLE_COUNT_IC_DAC_PMU_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_DAC_PMU_SAMPLE_COUNT_IC_DAC_PMU_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_PMU_SAMPLE_COUNT_IC_DAC_PMU_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_STATUS
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_STATUS = 0x4014c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_BUSY = 0x1;
        constexpr   int IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_BUSY_OFFSET = 0;
        constexpr   int IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_UNDERFLOW = 0x2;
        constexpr   int IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_OVERFLOW = 0x4;
        constexpr   int IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_OVERFLOW_OFFSET = 2;
        constexpr   int IC_DAC_PMU_STATUS_IC_DAC_PMU_STATUS_OVERFLOW_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_SAMPLE_FREQ
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_SAMPLE_FREQ = 0x40150;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_SAMPLE_FREQ_IC_DAC_PMU_SAMPLE_FREQ = 0xffffffff;
        constexpr   int IC_DAC_PMU_SAMPLE_FREQ_IC_DAC_PMU_SAMPLE_FREQ_OFFSET = 0;
        constexpr   int IC_DAC_PMU_SAMPLE_FREQ_IC_DAC_PMU_SAMPLE_FREQ_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_ACTUAL_SAMPLE_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_ACTUAL_SAMPLE_COUNT = 0x40154;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_IC_DAC_PMU_ACTUAL_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_GO_FRC_IOTH
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_GO_FRC_IOTH = 0x40158;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_DISABLE = 0x1;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_DISABLE_OFFSET = 0;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_GAIN = 0xfffe;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_GAIN_OFFSET = 1;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_OFFSET = 0xffff0000;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_OFFSET_OFFSET = 16;
        constexpr   int IC_PMU_DBG_GO_FRC_IOTH_IC_PMU_DBG_GO_FRC_IOTH_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_OFFSET_DAC
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_OFFSET_DAC = 0x4015c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_OFFSET_DAC_IC_PMU_DBG_OFFSET_DAC_OFFSET = 0xffff;
        constexpr   int IC_PMU_DBG_OFFSET_DAC_IC_PMU_DBG_OFFSET_DAC_OFFSET_OFFSET = 0;
        constexpr   int IC_PMU_DBG_OFFSET_DAC_IC_PMU_DBG_OFFSET_DAC_OFFSET_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_CSR
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_CSR = 0x40160;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_LOAD_MC = 0x1;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_LOAD_MC_OFFSET = 0;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_LOAD_MC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_LOAD_SCR = 0x2;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_LOAD_SCR_OFFSET = 1;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_LOAD_SCR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_RST = 0x4;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_RST_OFFSET = 2;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_CSR_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_IC_PMU_DBG_DIRTY_MC = 0x8;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_DIRTY_MC_OFFSET = 3;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_DIRTY_MC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_IC_PMU_DBG_DIRTY_SCR = 0x10;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_DIRTY_SCR_OFFSET = 4;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_DIRTY_SCR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_CSR_IC_PMU_DBG_ACTIVE = 0x20;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_ACTIVE_OFFSET = 5;
        constexpr   int IC_PMU_DBG_CSR_IC_PMU_DBG_ACTIVE_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_SCR
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_SCR = 0x40164;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_SCR_IC_PMU_DBG_SCR_DAT = 0x3fffff;
        constexpr   int IC_PMU_DBG_SCR_IC_PMU_DBG_SCR_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_SCR_IC_PMU_DBG_SCR_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_PMUCNTR
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_PMUCNTR = 0x40168;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_PMUCNTR_IC_PMU_DBG_PMUCNTR_DAT = 0x3fffff;
        constexpr   int IC_PMU_DBG_PMUCNTR_IC_PMU_DBG_PMUCNTR_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_PMUCNTR_IC_PMU_DBG_PMUCNTR_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_VM
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_VM = 0x4016c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_VM_IC_PMU_DBG_RAWGAIN_VM_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_VM_IC_PMU_DBG_RAWGAIN_VM_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_VM_IC_PMU_DBG_RAWGAIN_VM_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I2UA
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I2UA = 0x40170;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I2UA_IC_PMU_DBG_RAWGAIN_I2UA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I2UA_IC_PMU_DBG_RAWGAIN_I2UA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I2UA_IC_PMU_DBG_RAWGAIN_I2UA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I20UA
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I20UA = 0x40174;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I20UA_IC_PMU_DBG_RAWGAIN_I20UA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I20UA_IC_PMU_DBG_RAWGAIN_I20UA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I20UA_IC_PMU_DBG_RAWGAIN_I20UA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I200UA
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I200UA = 0x40178;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I200UA_IC_PMU_DBG_RAWGAIN_I200UA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I200UA_IC_PMU_DBG_RAWGAIN_I200UA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I200UA_IC_PMU_DBG_RAWGAIN_I200UA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I2MA
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I2MA = 0x4017c;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I2MA_IC_PMU_DBG_RAWGAIN_I2MA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I2MA_IC_PMU_DBG_RAWGAIN_I2MA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I2MA_IC_PMU_DBG_RAWGAIN_I2MA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_DATA
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_DATA = 0x40180;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_DATA_IC_ADC_PMU_DATA = 0xffffffff;
        constexpr   int IC_ADC_PMU_DATA_IC_ADC_PMU_DATA_OFFSET = 0;
        constexpr   int IC_ADC_PMU_DATA_IC_ADC_PMU_DATA_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_DBG_RAWGAIN_I25MA
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_DBG_RAWGAIN_I25MA = 0x40184;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_DBG_RAWGAIN_I25MA_IC_PMU_DBG_RAWGAIN_I25MA_DAT = 0xffff;
        constexpr   int IC_PMU_DBG_RAWGAIN_I25MA_IC_PMU_DBG_RAWGAIN_I25MA_DAT_OFFSET = 0;
        constexpr   int IC_PMU_DBG_RAWGAIN_I25MA_IC_PMU_DBG_RAWGAIN_I25MA_DAT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_SAMPLE_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_SAMPLE_COUNT = 0x40188;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_SAMPLE_COUNT_IC_ADC_PMU_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_ADC_PMU_SAMPLE_COUNT_IC_ADC_PMU_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_PMU_SAMPLE_COUNT_IC_ADC_PMU_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_STATUS
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_STATUS = 0x4018c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_BUSY = 0x1;
        constexpr   int IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_BUSY_OFFSET = 0;
        constexpr   int IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_UNDERFLOW = 0x2;
        constexpr   int IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_OVERFLOW = 0x4;
        constexpr   int IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_OVERFLOW_OFFSET = 2;
        constexpr   int IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_OVERFLOW_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_SAMPLE_FREQ
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_SAMPLE_FREQ = 0x40190;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_SAMPLE_FREQ_IC_ADC_PMU_SAMPLE_FREQ = 0xffffffff;
        constexpr   int IC_ADC_PMU_SAMPLE_FREQ_IC_ADC_PMU_SAMPLE_FREQ_OFFSET = 0;
        constexpr   int IC_ADC_PMU_SAMPLE_FREQ_IC_ADC_PMU_SAMPLE_FREQ_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_ACTUAL_SAMPLE_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_ACTUAL_SAMPLE_COUNT = 0x40194;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_IC_ADC_PMU_ACTUAL_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_PMU_MEAS_START
        constexpr  XDB::REG_ADDR_TYPE IC_PMU_MEAS_START = 0x401b0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_MEAS_START_IC_PMU_MEAS_START_DAC = 0x1;
        constexpr   int IC_PMU_MEAS_START_IC_PMU_MEAS_START_DAC_OFFSET = 0;
        constexpr   int IC_PMU_MEAS_START_IC_PMU_MEAS_START_DAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PMU_MEAS_START_IC_PMU_MEAS_START_ADC = 0x2;
        constexpr   int IC_PMU_MEAS_START_IC_PMU_MEAS_START_ADC_OFFSET = 1;
        constexpr   int IC_PMU_MEAS_START_IC_PMU_MEAS_START_ADC_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_DAC_PMU_START_DLY
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_PMU_START_DLY = 0x401ac;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_PMU_START_DLY_IC_DAC_PMU_START_DLY_DLY = 0x1ff;
        constexpr   int IC_DAC_PMU_START_DLY_IC_DAC_PMU_START_DLY_DLY_OFFSET = 0;
        constexpr   int IC_DAC_PMU_START_DLY_IC_DAC_PMU_START_DLY_DLY_RESET = 0x0;
        // Definitions for Pmu_Pmu::IC_ADC_PMU_START_DLY
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_PMU_START_DLY = 0x401b4;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_PMU_START_DLY_IC_ADC_PMU_START_DLY_DLY = 0x1ff;
        constexpr   int IC_ADC_PMU_START_DLY_IC_ADC_PMU_START_DLY_DLY_OFFSET = 0;
        constexpr   int IC_ADC_PMU_START_DLY_IC_ADC_PMU_START_DLY_DLY_RESET = 0x0;
      // End Module Pmu
      // Begin Module System
        // Definitions for System_System::IC_PLD_VER
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_VER = 0x40034;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_IC_PLD_VER_SEL = 0xf;
        constexpr   int IC_PLD_VER_IC_PLD_VER_SEL_OFFSET = 0;
        constexpr   int IC_PLD_VER_IC_PLD_VER_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_IC_PLD_VER_RB = 0xffff;
        constexpr   int IC_PLD_VER_IC_PLD_VER_RB_OFFSET = 0;
        constexpr   int IC_PLD_VER_IC_PLD_VER_RB_RESET = 0x0;
        // Definitions for System_System::IC_REG_TEST
        constexpr  XDB::REG_ADDR_TYPE IC_REG_TEST = 0x40038;
        constexpr   XDB::REG_MASK_TYPE IC_REG_TEST_IC_REG_TEST = 0xffffffff;
        constexpr   int IC_REG_TEST_IC_REG_TEST_OFFSET = 0;
        constexpr   int IC_REG_TEST_IC_REG_TEST_RESET = 0x0;
        // Definitions for System_System::IC_POWERDOWN_REG
        constexpr  XDB::REG_ADDR_TYPE IC_POWERDOWN_REG = 0x40040;
        constexpr   XDB::REG_MASK_TYPE IC_POWERDOWN_REG_IC_POWERDOWN_REG = 0xffffffff;
        constexpr   int IC_POWERDOWN_REG_IC_POWERDOWN_REG_OFFSET = 0;
        constexpr   int IC_POWERDOWN_REG_IC_POWERDOWN_REG_RESET = 0x0;
        // Definitions for System_System::IC_TOP_CSR0
        constexpr  XDB::REG_ADDR_TYPE IC_TOP_CSR0 = 0x40044;
        constexpr   XDB::REG_MASK_TYPE IC_TOP_CSR0_IC_TOP_CSR0_DAC_DCM_CLK = 0x1;
        constexpr   int IC_TOP_CSR0_IC_TOP_CSR0_DAC_DCM_CLK_OFFSET = 0;
        constexpr   int IC_TOP_CSR0_IC_TOP_CSR0_DAC_DCM_CLK_RESET = 0x0;
        // Definitions for System_System::IC_ADC_TRIGGER_CTRL
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_TRIGGER_CTRL = 0x40070;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_SRC = 0x1;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_SRC_OFFSET = 0;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_MODE = 0x6;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_MODE_OFFSET = 1;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_EDGE = 0x18;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_EDGE_OFFSET = 3;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_START_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC = 0x20;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_OFFSET = 5;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE = 0xc0;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_OFFSET = 6;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE = 0x800;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_OFFSET = 11;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER = 0x8000;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_OFFSET = 15;
        constexpr   int IC_ADC_TRIGGER_CTRL_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_RESET = 0x0;
      // End Module System
      // Begin Module System
        // Definitions for System_System::IC_PLD_VER_1
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_VER_1 = 0x48034;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_1_IC_PLD_VER_SEL = 0xf;
        constexpr   int IC_PLD_VER_1_IC_PLD_VER_SEL_OFFSET = 0;
        constexpr   int IC_PLD_VER_1_IC_PLD_VER_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_1_IC_PLD_VER_RB = 0xffff;
        constexpr   int IC_PLD_VER_1_IC_PLD_VER_RB_OFFSET = 0;
        constexpr   int IC_PLD_VER_1_IC_PLD_VER_RB_RESET = 0x0;
        // Definitions for System_System::IC_REG_TEST_1
        constexpr  XDB::REG_ADDR_TYPE IC_REG_TEST_1 = 0x48038;
        constexpr   XDB::REG_MASK_TYPE IC_REG_TEST_1_IC_REG_TEST = 0xffffffff;
        constexpr   int IC_REG_TEST_1_IC_REG_TEST_OFFSET = 0;
        constexpr   int IC_REG_TEST_1_IC_REG_TEST_RESET = 0x0;
        // Definitions for System_System::IC_POWERDOWN_REG_1
        constexpr  XDB::REG_ADDR_TYPE IC_POWERDOWN_REG_1 = 0x48040;
        constexpr   XDB::REG_MASK_TYPE IC_POWERDOWN_REG_1_IC_POWERDOWN_REG = 0xffffffff;
        constexpr   int IC_POWERDOWN_REG_1_IC_POWERDOWN_REG_OFFSET = 0;
        constexpr   int IC_POWERDOWN_REG_1_IC_POWERDOWN_REG_RESET = 0x0;
        // Definitions for System_System::IC_TOP_CSR0_1
        constexpr  XDB::REG_ADDR_TYPE IC_TOP_CSR0_1 = 0x48044;
        constexpr   XDB::REG_MASK_TYPE IC_TOP_CSR0_1_IC_TOP_CSR0_DAC_DCM_CLK = 0x1;
        constexpr   int IC_TOP_CSR0_1_IC_TOP_CSR0_DAC_DCM_CLK_OFFSET = 0;
        constexpr   int IC_TOP_CSR0_1_IC_TOP_CSR0_DAC_DCM_CLK_RESET = 0x0;
        // Definitions for System_System::IC_ADC_TRIGGER_CTRL_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_TRIGGER_CTRL_1 = 0x48070;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_SRC = 0x1;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_SRC_OFFSET = 0;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_MODE = 0x6;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_MODE_OFFSET = 1;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_EDGE = 0x18;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_EDGE_OFFSET = 3;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_START_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC = 0x20;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_OFFSET = 5;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE = 0xc0;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_OFFSET = 6;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE = 0x800;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_OFFSET = 11;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER = 0x8000;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_OFFSET = 15;
        constexpr   int IC_ADC_TRIGGER_CTRL_1_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_RESET = 0x0;
      // End Module System
      // Begin Module System
        // Definitions for System_System::IC_PLD_VER_2
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_VER_2 = 0x50034;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_2_IC_PLD_VER_SEL = 0xf;
        constexpr   int IC_PLD_VER_2_IC_PLD_VER_SEL_OFFSET = 0;
        constexpr   int IC_PLD_VER_2_IC_PLD_VER_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_2_IC_PLD_VER_RB = 0xffff;
        constexpr   int IC_PLD_VER_2_IC_PLD_VER_RB_OFFSET = 0;
        constexpr   int IC_PLD_VER_2_IC_PLD_VER_RB_RESET = 0x0;
        // Definitions for System_System::IC_REG_TEST_2
        constexpr  XDB::REG_ADDR_TYPE IC_REG_TEST_2 = 0x50038;
        constexpr   XDB::REG_MASK_TYPE IC_REG_TEST_2_IC_REG_TEST = 0xffffffff;
        constexpr   int IC_REG_TEST_2_IC_REG_TEST_OFFSET = 0;
        constexpr   int IC_REG_TEST_2_IC_REG_TEST_RESET = 0x0;
        // Definitions for System_System::IC_POWERDOWN_REG_2
        constexpr  XDB::REG_ADDR_TYPE IC_POWERDOWN_REG_2 = 0x50040;
        constexpr   XDB::REG_MASK_TYPE IC_POWERDOWN_REG_2_IC_POWERDOWN_REG = 0xffffffff;
        constexpr   int IC_POWERDOWN_REG_2_IC_POWERDOWN_REG_OFFSET = 0;
        constexpr   int IC_POWERDOWN_REG_2_IC_POWERDOWN_REG_RESET = 0x0;
        // Definitions for System_System::IC_TOP_CSR0_2
        constexpr  XDB::REG_ADDR_TYPE IC_TOP_CSR0_2 = 0x50044;
        constexpr   XDB::REG_MASK_TYPE IC_TOP_CSR0_2_IC_TOP_CSR0_DAC_DCM_CLK = 0x1;
        constexpr   int IC_TOP_CSR0_2_IC_TOP_CSR0_DAC_DCM_CLK_OFFSET = 0;
        constexpr   int IC_TOP_CSR0_2_IC_TOP_CSR0_DAC_DCM_CLK_RESET = 0x0;
        // Definitions for System_System::IC_ADC_TRIGGER_CTRL_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_TRIGGER_CTRL_2 = 0x50070;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_SRC = 0x1;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_SRC_OFFSET = 0;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_MODE = 0x6;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_MODE_OFFSET = 1;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_EDGE = 0x18;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_EDGE_OFFSET = 3;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_START_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC = 0x20;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_OFFSET = 5;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE = 0xc0;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_OFFSET = 6;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE = 0x800;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_OFFSET = 11;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER = 0x8000;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_OFFSET = 15;
        constexpr   int IC_ADC_TRIGGER_CTRL_2_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_RESET = 0x0;
      // End Module System
      // Begin Module System
        // Definitions for System_System::IC_PLD_VER_3
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_VER_3 = 0x58034;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_3_IC_PLD_VER_SEL = 0xf;
        constexpr   int IC_PLD_VER_3_IC_PLD_VER_SEL_OFFSET = 0;
        constexpr   int IC_PLD_VER_3_IC_PLD_VER_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_3_IC_PLD_VER_RB = 0xffff;
        constexpr   int IC_PLD_VER_3_IC_PLD_VER_RB_OFFSET = 0;
        constexpr   int IC_PLD_VER_3_IC_PLD_VER_RB_RESET = 0x0;
        // Definitions for System_System::IC_REG_TEST_3
        constexpr  XDB::REG_ADDR_TYPE IC_REG_TEST_3 = 0x58038;
        constexpr   XDB::REG_MASK_TYPE IC_REG_TEST_3_IC_REG_TEST = 0xffffffff;
        constexpr   int IC_REG_TEST_3_IC_REG_TEST_OFFSET = 0;
        constexpr   int IC_REG_TEST_3_IC_REG_TEST_RESET = 0x0;
        // Definitions for System_System::IC_POWERDOWN_REG_3
        constexpr  XDB::REG_ADDR_TYPE IC_POWERDOWN_REG_3 = 0x58040;
        constexpr   XDB::REG_MASK_TYPE IC_POWERDOWN_REG_3_IC_POWERDOWN_REG = 0xffffffff;
        constexpr   int IC_POWERDOWN_REG_3_IC_POWERDOWN_REG_OFFSET = 0;
        constexpr   int IC_POWERDOWN_REG_3_IC_POWERDOWN_REG_RESET = 0x0;
        // Definitions for System_System::IC_TOP_CSR0_3
        constexpr  XDB::REG_ADDR_TYPE IC_TOP_CSR0_3 = 0x58044;
        constexpr   XDB::REG_MASK_TYPE IC_TOP_CSR0_3_IC_TOP_CSR0_DAC_DCM_CLK = 0x1;
        constexpr   int IC_TOP_CSR0_3_IC_TOP_CSR0_DAC_DCM_CLK_OFFSET = 0;
        constexpr   int IC_TOP_CSR0_3_IC_TOP_CSR0_DAC_DCM_CLK_RESET = 0x0;
        // Definitions for System_System::IC_ADC_TRIGGER_CTRL_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_TRIGGER_CTRL_3 = 0x58070;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_SRC = 0x1;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_SRC_OFFSET = 0;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_MODE = 0x6;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_MODE_OFFSET = 1;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_EDGE = 0x18;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_EDGE_OFFSET = 3;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_START_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC = 0x20;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_OFFSET = 5;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_TRIGGER_SRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE = 0xc0;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_OFFSET = 6;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_TRIGGER_EDGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE = 0x800;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_OFFSET = 11;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_SINGLE_STEP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER = 0x8000;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_OFFSET = 15;
        constexpr   int IC_ADC_TRIGGER_CTRL_3_IC_ADC_TRIGGER_CTRL_SW_DO_TRIGGER_RESET = 0x0;
      // End Module System
      // Begin Module Memory
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_W_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BUS_W_1 = 0x48500;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BUS_W_1_IC_ADC_MEM_ADDR_BUS_W = 0x1fffff;
        constexpr   int IC_ADC_MEM_ADDR_BUS_W_1_IC_ADC_MEM_ADDR_BUS_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BUS_W_1_IC_ADC_MEM_ADDR_BUS_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_R_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BUS_R_1 = 0x48504;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BUS_R_1_IC_ADC_MEM_ADDR_BUS_R = 0x1fffff;
        constexpr   int IC_ADC_MEM_ADDR_BUS_R_1_IC_ADC_MEM_ADDR_BUS_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BUS_R_1_IC_ADC_MEM_ADDR_BUS_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_DATA_W_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_DATA_W_1 = 0x48508;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_DATA_W_1_IC_ADC_MEM_DATA_W = 0xffffffff;
        constexpr   int IC_ADC_MEM_DATA_W_1_IC_ADC_MEM_DATA_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_DATA_W_1_IC_ADC_MEM_DATA_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_SYNC_W_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_SYNC_W_1 = 0x4850c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_SYNC_W_1_IC_ADC_MEM_SYNC_W = 0xf;
        constexpr   int IC_ADC_MEM_SYNC_W_1_IC_ADC_MEM_SYNC_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_SYNC_W_1_IC_ADC_MEM_SYNC_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_DATA_R_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_DATA_R_1 = 0x48510;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_DATA_R_1_IC_ADC_MEM_DATA_R = 0xffffffff;
        constexpr   int IC_ADC_MEM_DATA_R_1_IC_ADC_MEM_DATA_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_DATA_R_1_IC_ADC_MEM_DATA_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_SYNC_R_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_SYNC_R_1 = 0x48514;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_SYNC_R_1_IC_ADC_MEM_SYNC_R = 0xf;
        constexpr   int IC_ADC_MEM_SYNC_R_1_IC_ADC_MEM_SYNC_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_SYNC_R_1_IC_ADC_MEM_SYNC_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BLOCK_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BLOCK_COUNT_1 = 0x48518;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BLOCK_COUNT_1_IC_ADC_MEM_ADDR_BLOCK_COUNT = 0xffffffff;
        constexpr   int IC_ADC_MEM_ADDR_BLOCK_COUNT_1_IC_ADC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BLOCK_COUNT_1_IC_ADC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_BLOCK_XFER_CSR_1
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_BLOCK_XFER_CSR_1 = 0x4851c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_BLOCK_XFER_CSR_1_IC_ADC_MEM_BLOCK_XFER_CSR = 0x7;
        constexpr   int IC_ADC_MEM_BLOCK_XFER_CSR_1_IC_ADC_MEM_BLOCK_XFER_CSR_OFFSET = 0;
        constexpr   int IC_ADC_MEM_BLOCK_XFER_CSR_1_IC_ADC_MEM_BLOCK_XFER_CSR_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_W_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BUS_W_1 = 0x48700;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BUS_W_1_IC_DAC_MEM_ADDR_BUS_W = 0x1fffff;
        constexpr   int IC_DAC_MEM_ADDR_BUS_W_1_IC_DAC_MEM_ADDR_BUS_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BUS_W_1_IC_DAC_MEM_ADDR_BUS_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_R_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BUS_R_1 = 0x48704;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BUS_R_1_IC_DAC_MEM_ADDR_BUS_R = 0x1fffff;
        constexpr   int IC_DAC_MEM_ADDR_BUS_R_1_IC_DAC_MEM_ADDR_BUS_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BUS_R_1_IC_DAC_MEM_ADDR_BUS_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_DATA_W_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_DATA_W_1 = 0x48708;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_DATA_W_1_IC_DAC_MEM_DATA_W = 0xffffffff;
        constexpr   int IC_DAC_MEM_DATA_W_1_IC_DAC_MEM_DATA_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_DATA_W_1_IC_DAC_MEM_DATA_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_SYNC_W_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_SYNC_W_1 = 0x4870c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_SYNC_W_1_IC_DAC_MEM_SYNC_W = 0xf;
        constexpr   int IC_DAC_MEM_SYNC_W_1_IC_DAC_MEM_SYNC_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_SYNC_W_1_IC_DAC_MEM_SYNC_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_DATA_R_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_DATA_R_1 = 0x48710;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_DATA_R_1_IC_DAC_MEM_DATA_R = 0xffffffff;
        constexpr   int IC_DAC_MEM_DATA_R_1_IC_DAC_MEM_DATA_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_DATA_R_1_IC_DAC_MEM_DATA_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_SYNC_R_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_SYNC_R_1 = 0x48714;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_SYNC_R_1_IC_DAC_MEM_SYNC_R = 0xf;
        constexpr   int IC_DAC_MEM_SYNC_R_1_IC_DAC_MEM_SYNC_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_SYNC_R_1_IC_DAC_MEM_SYNC_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BLOCK_COUNT_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BLOCK_COUNT_1 = 0x48718;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BLOCK_COUNT_1_IC_DAC_MEM_ADDR_BLOCK_COUNT = 0xffffffff;
        constexpr   int IC_DAC_MEM_ADDR_BLOCK_COUNT_1_IC_DAC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BLOCK_COUNT_1_IC_DAC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_BLOCK_XFER_CSR_1
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_BLOCK_XFER_CSR_1 = 0x4871c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_BLOCK_XFER_CSR_1_IC_DAC_MEM_BLOCK_XFER_CSR = 0xffffffff;
        constexpr   int IC_DAC_MEM_BLOCK_XFER_CSR_1_IC_DAC_MEM_BLOCK_XFER_CSR_OFFSET = 0;
        constexpr   int IC_DAC_MEM_BLOCK_XFER_CSR_1_IC_DAC_MEM_BLOCK_XFER_CSR_RESET = 0x0;
      // End Module Memory
      // Begin Module Memory
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_W_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BUS_W_2 = 0x50500;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BUS_W_2_IC_ADC_MEM_ADDR_BUS_W = 0x1fffff;
        constexpr   int IC_ADC_MEM_ADDR_BUS_W_2_IC_ADC_MEM_ADDR_BUS_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BUS_W_2_IC_ADC_MEM_ADDR_BUS_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_R_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BUS_R_2 = 0x50504;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BUS_R_2_IC_ADC_MEM_ADDR_BUS_R = 0x1fffff;
        constexpr   int IC_ADC_MEM_ADDR_BUS_R_2_IC_ADC_MEM_ADDR_BUS_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BUS_R_2_IC_ADC_MEM_ADDR_BUS_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_DATA_W_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_DATA_W_2 = 0x50508;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_DATA_W_2_IC_ADC_MEM_DATA_W = 0xffffffff;
        constexpr   int IC_ADC_MEM_DATA_W_2_IC_ADC_MEM_DATA_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_DATA_W_2_IC_ADC_MEM_DATA_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_SYNC_W_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_SYNC_W_2 = 0x5050c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_SYNC_W_2_IC_ADC_MEM_SYNC_W = 0xf;
        constexpr   int IC_ADC_MEM_SYNC_W_2_IC_ADC_MEM_SYNC_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_SYNC_W_2_IC_ADC_MEM_SYNC_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_DATA_R_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_DATA_R_2 = 0x50510;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_DATA_R_2_IC_ADC_MEM_DATA_R = 0xffffffff;
        constexpr   int IC_ADC_MEM_DATA_R_2_IC_ADC_MEM_DATA_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_DATA_R_2_IC_ADC_MEM_DATA_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_SYNC_R_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_SYNC_R_2 = 0x50514;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_SYNC_R_2_IC_ADC_MEM_SYNC_R = 0xf;
        constexpr   int IC_ADC_MEM_SYNC_R_2_IC_ADC_MEM_SYNC_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_SYNC_R_2_IC_ADC_MEM_SYNC_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BLOCK_COUNT_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BLOCK_COUNT_2 = 0x50518;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BLOCK_COUNT_2_IC_ADC_MEM_ADDR_BLOCK_COUNT = 0xffffffff;
        constexpr   int IC_ADC_MEM_ADDR_BLOCK_COUNT_2_IC_ADC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BLOCK_COUNT_2_IC_ADC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_BLOCK_XFER_CSR_2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_BLOCK_XFER_CSR_2 = 0x5051c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_BLOCK_XFER_CSR_2_IC_ADC_MEM_BLOCK_XFER_CSR = 0x7;
        constexpr   int IC_ADC_MEM_BLOCK_XFER_CSR_2_IC_ADC_MEM_BLOCK_XFER_CSR_OFFSET = 0;
        constexpr   int IC_ADC_MEM_BLOCK_XFER_CSR_2_IC_ADC_MEM_BLOCK_XFER_CSR_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_W_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BUS_W_2 = 0x50700;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BUS_W_2_IC_DAC_MEM_ADDR_BUS_W = 0x1fffff;
        constexpr   int IC_DAC_MEM_ADDR_BUS_W_2_IC_DAC_MEM_ADDR_BUS_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BUS_W_2_IC_DAC_MEM_ADDR_BUS_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_R_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BUS_R_2 = 0x50704;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BUS_R_2_IC_DAC_MEM_ADDR_BUS_R = 0x1fffff;
        constexpr   int IC_DAC_MEM_ADDR_BUS_R_2_IC_DAC_MEM_ADDR_BUS_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BUS_R_2_IC_DAC_MEM_ADDR_BUS_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_DATA_W_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_DATA_W_2 = 0x50708;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_DATA_W_2_IC_DAC_MEM_DATA_W = 0xffffffff;
        constexpr   int IC_DAC_MEM_DATA_W_2_IC_DAC_MEM_DATA_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_DATA_W_2_IC_DAC_MEM_DATA_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_SYNC_W_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_SYNC_W_2 = 0x5070c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_SYNC_W_2_IC_DAC_MEM_SYNC_W = 0xf;
        constexpr   int IC_DAC_MEM_SYNC_W_2_IC_DAC_MEM_SYNC_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_SYNC_W_2_IC_DAC_MEM_SYNC_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_DATA_R_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_DATA_R_2 = 0x50710;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_DATA_R_2_IC_DAC_MEM_DATA_R = 0xffffffff;
        constexpr   int IC_DAC_MEM_DATA_R_2_IC_DAC_MEM_DATA_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_DATA_R_2_IC_DAC_MEM_DATA_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_SYNC_R_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_SYNC_R_2 = 0x50714;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_SYNC_R_2_IC_DAC_MEM_SYNC_R = 0xf;
        constexpr   int IC_DAC_MEM_SYNC_R_2_IC_DAC_MEM_SYNC_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_SYNC_R_2_IC_DAC_MEM_SYNC_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BLOCK_COUNT_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BLOCK_COUNT_2 = 0x50718;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BLOCK_COUNT_2_IC_DAC_MEM_ADDR_BLOCK_COUNT = 0xffffffff;
        constexpr   int IC_DAC_MEM_ADDR_BLOCK_COUNT_2_IC_DAC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BLOCK_COUNT_2_IC_DAC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_BLOCK_XFER_CSR_2
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_BLOCK_XFER_CSR_2 = 0x5071c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_BLOCK_XFER_CSR_2_IC_DAC_MEM_BLOCK_XFER_CSR = 0xffffffff;
        constexpr   int IC_DAC_MEM_BLOCK_XFER_CSR_2_IC_DAC_MEM_BLOCK_XFER_CSR_OFFSET = 0;
        constexpr   int IC_DAC_MEM_BLOCK_XFER_CSR_2_IC_DAC_MEM_BLOCK_XFER_CSR_RESET = 0x0;
      // End Module Memory
      // Begin Module Memory
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_W_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BUS_W_3 = 0x58500;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BUS_W_3_IC_ADC_MEM_ADDR_BUS_W = 0x1fffff;
        constexpr   int IC_ADC_MEM_ADDR_BUS_W_3_IC_ADC_MEM_ADDR_BUS_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BUS_W_3_IC_ADC_MEM_ADDR_BUS_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BUS_R_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BUS_R_3 = 0x58504;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BUS_R_3_IC_ADC_MEM_ADDR_BUS_R = 0x1fffff;
        constexpr   int IC_ADC_MEM_ADDR_BUS_R_3_IC_ADC_MEM_ADDR_BUS_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BUS_R_3_IC_ADC_MEM_ADDR_BUS_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_DATA_W_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_DATA_W_3 = 0x58508;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_DATA_W_3_IC_ADC_MEM_DATA_W = 0xffffffff;
        constexpr   int IC_ADC_MEM_DATA_W_3_IC_ADC_MEM_DATA_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_DATA_W_3_IC_ADC_MEM_DATA_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_SYNC_W_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_SYNC_W_3 = 0x5850c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_SYNC_W_3_IC_ADC_MEM_SYNC_W = 0xf;
        constexpr   int IC_ADC_MEM_SYNC_W_3_IC_ADC_MEM_SYNC_W_OFFSET = 0;
        constexpr   int IC_ADC_MEM_SYNC_W_3_IC_ADC_MEM_SYNC_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_DATA_R_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_DATA_R_3 = 0x58510;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_DATA_R_3_IC_ADC_MEM_DATA_R = 0xffffffff;
        constexpr   int IC_ADC_MEM_DATA_R_3_IC_ADC_MEM_DATA_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_DATA_R_3_IC_ADC_MEM_DATA_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_SYNC_R_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_SYNC_R_3 = 0x58514;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_SYNC_R_3_IC_ADC_MEM_SYNC_R = 0xf;
        constexpr   int IC_ADC_MEM_SYNC_R_3_IC_ADC_MEM_SYNC_R_OFFSET = 0;
        constexpr   int IC_ADC_MEM_SYNC_R_3_IC_ADC_MEM_SYNC_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_ADDR_BLOCK_COUNT_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_ADDR_BLOCK_COUNT_3 = 0x58518;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_ADDR_BLOCK_COUNT_3_IC_ADC_MEM_ADDR_BLOCK_COUNT = 0xffffffff;
        constexpr   int IC_ADC_MEM_ADDR_BLOCK_COUNT_3_IC_ADC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0;
        constexpr   int IC_ADC_MEM_ADDR_BLOCK_COUNT_3_IC_ADC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0;
        // Definitions for Memory_Memory::IC_ADC_MEM_BLOCK_XFER_CSR_3
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_MEM_BLOCK_XFER_CSR_3 = 0x5851c;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_MEM_BLOCK_XFER_CSR_3_IC_ADC_MEM_BLOCK_XFER_CSR = 0x7;
        constexpr   int IC_ADC_MEM_BLOCK_XFER_CSR_3_IC_ADC_MEM_BLOCK_XFER_CSR_OFFSET = 0;
        constexpr   int IC_ADC_MEM_BLOCK_XFER_CSR_3_IC_ADC_MEM_BLOCK_XFER_CSR_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_W_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BUS_W_3 = 0x58700;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BUS_W_3_IC_DAC_MEM_ADDR_BUS_W = 0x1fffff;
        constexpr   int IC_DAC_MEM_ADDR_BUS_W_3_IC_DAC_MEM_ADDR_BUS_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BUS_W_3_IC_DAC_MEM_ADDR_BUS_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BUS_R_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BUS_R_3 = 0x58704;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BUS_R_3_IC_DAC_MEM_ADDR_BUS_R = 0x1fffff;
        constexpr   int IC_DAC_MEM_ADDR_BUS_R_3_IC_DAC_MEM_ADDR_BUS_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BUS_R_3_IC_DAC_MEM_ADDR_BUS_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_DATA_W_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_DATA_W_3 = 0x58708;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_DATA_W_3_IC_DAC_MEM_DATA_W = 0xffffffff;
        constexpr   int IC_DAC_MEM_DATA_W_3_IC_DAC_MEM_DATA_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_DATA_W_3_IC_DAC_MEM_DATA_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_SYNC_W_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_SYNC_W_3 = 0x5870c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_SYNC_W_3_IC_DAC_MEM_SYNC_W = 0xf;
        constexpr   int IC_DAC_MEM_SYNC_W_3_IC_DAC_MEM_SYNC_W_OFFSET = 0;
        constexpr   int IC_DAC_MEM_SYNC_W_3_IC_DAC_MEM_SYNC_W_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_DATA_R_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_DATA_R_3 = 0x58710;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_DATA_R_3_IC_DAC_MEM_DATA_R = 0xffffffff;
        constexpr   int IC_DAC_MEM_DATA_R_3_IC_DAC_MEM_DATA_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_DATA_R_3_IC_DAC_MEM_DATA_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_SYNC_R_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_SYNC_R_3 = 0x58714;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_SYNC_R_3_IC_DAC_MEM_SYNC_R = 0xf;
        constexpr   int IC_DAC_MEM_SYNC_R_3_IC_DAC_MEM_SYNC_R_OFFSET = 0;
        constexpr   int IC_DAC_MEM_SYNC_R_3_IC_DAC_MEM_SYNC_R_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_ADDR_BLOCK_COUNT_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_ADDR_BLOCK_COUNT_3 = 0x58718;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_ADDR_BLOCK_COUNT_3_IC_DAC_MEM_ADDR_BLOCK_COUNT = 0xffffffff;
        constexpr   int IC_DAC_MEM_ADDR_BLOCK_COUNT_3_IC_DAC_MEM_ADDR_BLOCK_COUNT_OFFSET = 0;
        constexpr   int IC_DAC_MEM_ADDR_BLOCK_COUNT_3_IC_DAC_MEM_ADDR_BLOCK_COUNT_RESET = 0x0;
        // Definitions for Memory_Memory::IC_DAC_MEM_BLOCK_XFER_CSR_3
        constexpr  XDB::REG_ADDR_TYPE IC_DAC_MEM_BLOCK_XFER_CSR_3 = 0x5871c;
        constexpr   XDB::REG_MASK_TYPE IC_DAC_MEM_BLOCK_XFER_CSR_3_IC_DAC_MEM_BLOCK_XFER_CSR = 0xffffffff;
        constexpr   int IC_DAC_MEM_BLOCK_XFER_CSR_3_IC_DAC_MEM_BLOCK_XFER_CSR_OFFSET = 0;
        constexpr   int IC_DAC_MEM_BLOCK_XFER_CSR_3_IC_DAC_MEM_BLOCK_XFER_CSR_RESET = 0x0;
        // End Module Memory
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("MW_IC");
            // Module CalLoads
            myRegs.add(new XDB::RegisterInfo("IC_CAL_LOADS", IC_CAL_LOADS, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_RELAYS_CAL", IC_PMU_RELAYS_CAL, 0, 0xf));
            // Module Alarm
            myRegs.add(new XDB::RegisterInfo("IC_ALARM_CLEAR", IC_ALARM_CLEAR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ALARM_READ", IC_ALARM_READ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_STORED_ALARM_ENA", IC_STORED_ALARM_ENA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_STORED_ALARM_READ", IC_STORED_ALARM_READ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_ALARM_ENA", IC_SUM_ALARM_ENA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_STORED_ENA", IC_SUM_STORED_ENA, 0, 0xffff));
            // Module Analog
            myRegs.add(new XDB::RegisterInfo("IC_AC_HF_CTRL", IC_AC_HF_CTRL, 0, 0x403b));
            myRegs.add(new XDB::RegisterInfo("IC_AC_LF_CTRL", IC_AC_LF_CTRL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_AC_PMU_DAC_CTRL", IC_AC_PMU_DAC_CTRL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_ACCU_DATA_HIGH", IC_ADC_ACCU_DATA_HIGH, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_ACCU_DATA_LOW", IC_ADC_ACCU_DATA_LOW, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_ACTUAL_SAMPLE_COUNT", IC_ADC_ACTUAL_SAMPLE_COUNT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_AD7760_CTRL_REG1", IC_ADC_AD7760_CTRL_REG1, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_AD7760_CTRL_REG2", IC_ADC_AD7760_CTRL_REG2, 0, 0x2f));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_AD7760_RESET_REG", IC_ADC_AD7760_RESET_REG, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP1_HIGH", IC_ADC_COMP1_HIGH, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP1_LOW", IC_ADC_COMP1_LOW, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP2_HIGH", IC_ADC_COMP2_HIGH, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP2_LOW", IC_ADC_COMP2_LOW, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_COMP_MIN", IC_ADC_COMP_MIN, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CTRL", IC_ADC_CTRL, 0, 0x1fe));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_DECIMATION", IC_ADC_DECIMATION, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_HF_DIRECT", IC_ADC_HF_DIRECT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_LF_DIRECT", IC_ADC_LF_DIRECT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MAX", IC_ADC_MAX, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_RAM_SIZE", IC_ADC_RAM_SIZE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_SAMPLE_COUNT", IC_ADC_SAMPLE_COUNT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_SAMPLE_START_ADDR", IC_ADC_SAMPLE_START_ADDR, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_SEGMENT_COUNT", IC_ADC_SEGMENT_COUNT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_ACTUAL_SAMPLE_COUNT", IC_DAC_ACTUAL_SAMPLE_COUNT, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CTRL", IC_DAC_CTRL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_N", IC_DAC_HF_BASE_N, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_P", IC_DAC_HF_BASE_P, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_N", IC_DAC_LF_BASE_N, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_P", IC_DAC_LF_BASE_P, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PICO", IC_DAC_PICO, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_END_VALUE", IC_DAC_RAMP_END_VALUE, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_INCREMENT_NEG", IC_DAC_RAMP_INCREMENT_NEG, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_INCREMENT_POS", IC_DAC_RAMP_INCREMENT_POS, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_START_OFFSET_VALUE", IC_DAC_RAMP_START_OFFSET_VALUE, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAMP_START_VALUE", IC_DAC_RAMP_START_VALUE, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_RAM_SIZE", IC_DAC_RAM_SIZE, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_COUNT_HIGH", IC_DAC_SAMPLE_COUNT_HIGH, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_COUNT_LOW", IC_DAC_SAMPLE_COUNT_LOW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_END_ADDR", IC_DAC_SAMPLE_END_ADDR, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_INCREMENT_POS", IC_DAC_SAMPLE_INCREMENT_POS, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_START_ADDR", IC_DAC_SAMPLE_START_ADDR, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SAMPLE_START_OFFSET", IC_DAC_SAMPLE_START_OFFSET, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_SCALE", IC_DAC_SCALE, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_STATUS", IC_DAC_STATUS, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_TRIGGER_CTRL", IC_DAC_TRIGGER_CTRL, 0, 0x8fff));
            myRegs.add(new XDB::RegisterInfo("IC_UP_DOWN_CHANGE_COUNT", IC_UP_DOWN_CHANGE_COUNT, 0, 0xff));
            // Module Cal
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CAL_RAM_CSR", IC_ADC_CAL_RAM_CSR, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CAL_RAM_IDELAY", IC_ADC_CAL_RAM_IDELAY, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CAL_RAM_PIPE_SEL", IC_ADC_CAL_RAM_PIPE_SEL, 0, 0x7ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_HF_GAIN_CAL", IC_ADC_HF_GAIN_CAL, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_HF_OFFSET_CAL", IC_ADC_HF_OFFSET_CAL, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_LF_GAIN_CAL", IC_ADC_LF_GAIN_CAL, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_LF_OFFSET_CAL", IC_ADC_LF_OFFSET_CAL, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_MEAS_GAIN_CAL", IC_ADC_PMU_MEAS_GAIN_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_MEAS_OFFSET_CAL", IC_ADC_PMU_MEAS_OFFSET_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CAL_RAM_CSR", IC_DAC_CAL_RAM_CSR, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CAL_RAM_IDELAY", IC_DAC_CAL_RAM_IDELAY, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CAL_RAM_PIPE_SEL", IC_DAC_CAL_RAM_PIPE_SEL, 0, 0x7ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_N_GAIN_CAL", IC_DAC_HF_BASE_N_GAIN_CAL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_N_OFFSET_CAL", IC_DAC_HF_BASE_N_OFFSET_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_P_GAIN_CAL", IC_DAC_HF_BASE_P_GAIN_CAL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_BASE_P_OFFSET_CAL", IC_DAC_HF_BASE_P_OFFSET_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_GAIN_CAL", IC_DAC_HF_GAIN_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HF_OFFSET_CAL", IC_DAC_HF_OFFSET_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_N_GAIN_CAL", IC_DAC_LF_BASE_N_GAIN_CAL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_N_OFFSET_CAL", IC_DAC_LF_BASE_N_OFFSET_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_P_GAIN_CAL", IC_DAC_LF_BASE_P_GAIN_CAL, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_BASE_P_OFFSET_CAL", IC_DAC_LF_BASE_P_OFFSET_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_GAIN_CAL", IC_DAC_LF_GAIN_CAL, 0, 0x3ffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LF_OFFSET_CAL", IC_DAC_LF_OFFSET_CAL, 0, 0xfffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_MEAS_GAIN_CAL", IC_DAC_PMU_MEAS_GAIN_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_MEAS_OFFSET_CAL", IC_DAC_PMU_MEAS_OFFSET_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_GAIN_CAL", IC_PMU_GAIN_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_OFFSET_CAL", IC_PMU_OFFSET_CAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("IC_TESTLOADS_SPI", IC_TESTLOADS_SPI, 0, 0xf));
            // Module Clock
            myRegs.add(new XDB::RegisterInfo("IC_ADC_CLK_START_PHASE", IC_ADC_CLK_START_PHASE, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_HIGH_CNT", IC_ADC_HIGH_CNT, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_LOW_CNT", IC_ADC_LOW_CNT, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_CLK_CTRL", IC_CLK_CTRL, 0, 0x777));
            myRegs.add(new XDB::RegisterInfo("IC_CLK_ENA", IC_CLK_ENA, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_CLK_START_PHASE", IC_DAC_CLK_START_PHASE, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_HIGH_CNT", IC_DAC_HIGH_CNT, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_LOW_CNT", IC_DAC_LOW_CNT, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_GGS_CLK_START_PHASE", IC_GGS_CLK_START_PHASE, 0, 0x3ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_GGS_HIGH_CNT", IC_GGS_HIGH_CNT, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_GGS_LOW_CNT", IC_GGS_LOW_CNT, 0, 0x1ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_ADC_CLK", IC_MEAS_ADC_CLK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_ADC_PAR_CLK", IC_MEAS_ADC_PAR_CLK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_ADC_RAM_DATA_CLK", IC_MEAS_ADC_RAM_DATA_CLK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DAC_CLK", IC_MEAS_DAC_CLK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DAC_PAR_CLK", IC_MEAS_DAC_PAR_CLK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DAC_RAM_DATA_CLK", IC_MEAS_DAC_RAM_DATA_CLK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_RX_PAR_CLK", IC_MEAS_DATA_RX_PAR_CLK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_TX_PAR_CLK", IC_MEAS_DATA_TX_PAR_CLK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DCM_DAC_CLK", IC_MEAS_DCM_DAC_CLK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_TRIGGER_RX_PAR_CLK", IC_MEAS_TRIGGER_RX_PAR_CLK, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_TRIGGER_TX_PAR_CLK", IC_MEAS_TRIGGER_TX_PAR_CLK, 0, 0xffffffff));
            // Module Dds
            myRegs.add(new XDB::RegisterInfo("IC_CFR1", IC_CFR1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_CFR2_HIGH", IC_CFR2_HIGH, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_CFR2_LOW", IC_CFR2_LOW, 0, 0xfffdff38));
            myRegs.add(new XDB::RegisterInfo("IC_FDFTW", IC_FDFTW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_FSRR", IC_FSRR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR0_HIGH", IC_PCR0_HIGH, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR0_LOW", IC_PCR0_LOW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR1_HIGH", IC_PCR1_HIGH, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR1_LOW", IC_PCR1_LOW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR2_HIGH", IC_PCR2_HIGH, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR2_LOW", IC_PCR2_LOW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR3_HIGH", IC_PCR3_HIGH, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR3_LOW", IC_PCR3_LOW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR4_HIGH", IC_PCR4_HIGH, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR4_LOW", IC_PCR4_LOW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR5_HIGH", IC_PCR5_HIGH, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR5_LOW", IC_PCR5_LOW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR6_HIGH", IC_PCR6_HIGH, 0, 0x1ffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR6_LOW", IC_PCR6_LOW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR7_HIGH", IC_PCR7_HIGH, 0, 0x3fffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PCR7_LOW", IC_PCR7_LOW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_RDFTW", IC_RDFTW, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_RSRR", IC_RSRR, 0, 0xffffffff));
            // Module Memory
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BLOCK_COUNT", IC_ADC_MEM_ADDR_BLOCK_COUNT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BUS_R", IC_ADC_MEM_ADDR_BUS_R, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_ADC_MEM_ADDR_BUS_R_IC_ADC_MEM_ADDR_BUS_R), static_cast<unsigned int>(IC_ADC_MEM_ADDR_BUS_R_IC_ADC_MEM_ADDR_BUS_R), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BUS_W", IC_ADC_MEM_ADDR_BUS_W, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_BLOCK_XFER_CSR", IC_ADC_MEM_BLOCK_XFER_CSR, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_DATA_R", IC_ADC_MEM_DATA_R, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_DATA_W", IC_ADC_MEM_DATA_W, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_SYNC_R", IC_ADC_MEM_SYNC_R, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_SYNC_W", IC_ADC_MEM_SYNC_W, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BLOCK_COUNT", IC_DAC_MEM_ADDR_BLOCK_COUNT, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BUS_R", IC_DAC_MEM_ADDR_BUS_R, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_DAC_MEM_ADDR_BUS_R_IC_DAC_MEM_ADDR_BUS_R), static_cast<unsigned int>(IC_DAC_MEM_ADDR_BUS_R_IC_DAC_MEM_ADDR_BUS_R), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BUS_W", IC_DAC_MEM_ADDR_BUS_W, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_BLOCK_XFER_CSR", IC_DAC_MEM_BLOCK_XFER_CSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_DATA_R", IC_DAC_MEM_DATA_R, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_DATA_W", IC_DAC_MEM_DATA_W, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_SYNC_R", IC_DAC_MEM_SYNC_R, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_SYNC_W", IC_DAC_MEM_SYNC_W, 0, 0xf));
            // Module Mux
            myRegs.add(new XDB::RegisterInfo("IC_IO_MUX_RELAYS1", IC_IO_MUX_RELAYS1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_IO_MUX_RELAYS2", IC_IO_MUX_RELAYS2, 0, 0xffff));
            // Module Pmu
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_ACTUAL_SAMPLE_COUNT", IC_ADC_PMU_ACTUAL_SAMPLE_COUNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_CLAMP_N", IC_ADC_PMU_CLAMP_N, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_CLAMP_P", IC_ADC_PMU_CLAMP_P, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_CTRL", IC_ADC_PMU_CTRL, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_DATA", IC_ADC_PMU_DATA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_IFORCE", IC_ADC_PMU_IFORCE, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_SAMPLE_COUNT", IC_ADC_PMU_SAMPLE_COUNT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_SAMPLE_FREQ", IC_ADC_PMU_SAMPLE_FREQ, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_START_DLY", IC_ADC_PMU_START_DLY, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_STATUS", IC_ADC_PMU_STATUS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_PMU_VFORCE", IC_ADC_PMU_VFORCE, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_ACTUAL_SAMPLE_COUNT", IC_DAC_PMU_ACTUAL_SAMPLE_COUNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_CLAMP_N", IC_DAC_PMU_CLAMP_N, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_CLAMP_P", IC_DAC_PMU_CLAMP_P, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_CTRL", IC_DAC_PMU_CTRL, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_DATA", IC_DAC_PMU_DATA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_IFORCE", IC_DAC_PMU_IFORCE, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_SAMPLE_COUNT", IC_DAC_PMU_SAMPLE_COUNT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_SAMPLE_FREQ", IC_DAC_PMU_SAMPLE_FREQ, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_START_DLY", IC_DAC_PMU_START_DLY, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_STATUS", IC_DAC_PMU_STATUS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_PMU_VFORCE", IC_DAC_PMU_VFORCE, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_CSR", IC_PMU_DBG_CSR, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_DAT", IC_PMU_DBG_DAT, 0, 0xc0ffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_CLMP_IOTH", IC_PMU_DBG_GO_CLMP_IOTH, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_CLMP_V", IC_PMU_DBG_GO_CLMP_V, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_FRC_I2UA", IC_PMU_DBG_GO_FRC_I2UA, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_FRC_IOTH", IC_PMU_DBG_GO_FRC_IOTH, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_GO_FRC_V", IC_PMU_DBG_GO_FRC_V, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_OFFSET_DAC", IC_PMU_DBG_OFFSET_DAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_PMUCNTR", IC_PMU_DBG_PMUCNTR, 0, 0x3fffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I200UA", IC_PMU_DBG_RAWGAIN_I200UA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I20UA", IC_PMU_DBG_RAWGAIN_I20UA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I25MA", IC_PMU_DBG_RAWGAIN_I25MA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I2MA", IC_PMU_DBG_RAWGAIN_I2MA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_I2UA", IC_PMU_DBG_RAWGAIN_I2UA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RAWGAIN_VM", IC_PMU_DBG_RAWGAIN_VM, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_RD", IC_PMU_DBG_RD, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_SCR", IC_PMU_DBG_SCR, 0, 0x3fffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_DBG_WRREQ", IC_PMU_DBG_WRREQ, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_PMU_MEAS_START", IC_PMU_MEAS_START, 0, 0x3));
            // Module System
            myRegs.add(new XDB::RegisterInfo("IC_ADC_TRIGGER_CTRL", IC_ADC_TRIGGER_CTRL, 0, 0x88ff));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_VER", IC_PLD_VER, 0, 0x1000e));
            myRegs.add(new XDB::RegisterInfo("IC_POWERDOWN_REG", IC_POWERDOWN_REG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_REG_TEST", IC_REG_TEST, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_TOP_CSR0", IC_TOP_CSR0, 0, 0x1));
            // Module System_1
            myRegs.add(new XDB::RegisterInfo("IC_ADC_TRIGGER_CTRL_1", IC_ADC_TRIGGER_CTRL_1, 0, 0x88ff));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_VER_1", IC_PLD_VER_1, 0, 0x1000e));
            myRegs.add(new XDB::RegisterInfo("IC_POWERDOWN_REG_1", IC_POWERDOWN_REG_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_REG_TEST_1", IC_REG_TEST_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_TOP_CSR0_1", IC_TOP_CSR0_1, 0, 0x1));
            // Module System_2
            myRegs.add(new XDB::RegisterInfo("IC_ADC_TRIGGER_CTRL_2", IC_ADC_TRIGGER_CTRL_2, 0, 0x88ff));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_VER_2", IC_PLD_VER_2, 0, 0x1000e));
            myRegs.add(new XDB::RegisterInfo("IC_POWERDOWN_REG_2", IC_POWERDOWN_REG_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_REG_TEST_2", IC_REG_TEST_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_TOP_CSR0_2", IC_TOP_CSR0_2, 0, 0x1));
            // Module System_3
            myRegs.add(new XDB::RegisterInfo("IC_ADC_TRIGGER_CTRL_3", IC_ADC_TRIGGER_CTRL_3, 0, 0x88ff));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_VER_3", IC_PLD_VER_3, 0, 0x1000e));
            myRegs.add(new XDB::RegisterInfo("IC_POWERDOWN_REG_3", IC_POWERDOWN_REG_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_REG_TEST_3", IC_REG_TEST_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_TOP_CSR0_3", IC_TOP_CSR0_3, 0, 0x1));
            // Module Memory_1
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BLOCK_COUNT_1", IC_ADC_MEM_ADDR_BLOCK_COUNT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BUS_R_1", IC_ADC_MEM_ADDR_BUS_R_1, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_ADC_MEM_ADDR_BUS_R_1_IC_ADC_MEM_ADDR_BUS_R), static_cast<unsigned int>(IC_ADC_MEM_ADDR_BUS_R_1_IC_ADC_MEM_ADDR_BUS_R), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BUS_W_1", IC_ADC_MEM_ADDR_BUS_W_1, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_BLOCK_XFER_CSR_1", IC_ADC_MEM_BLOCK_XFER_CSR_1, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_DATA_R_1", IC_ADC_MEM_DATA_R_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_DATA_W_1", IC_ADC_MEM_DATA_W_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_SYNC_R_1", IC_ADC_MEM_SYNC_R_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_SYNC_W_1", IC_ADC_MEM_SYNC_W_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BLOCK_COUNT_1", IC_DAC_MEM_ADDR_BLOCK_COUNT_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BUS_R_1", IC_DAC_MEM_ADDR_BUS_R_1, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_DAC_MEM_ADDR_BUS_R_1_IC_DAC_MEM_ADDR_BUS_R), static_cast<unsigned int>(IC_DAC_MEM_ADDR_BUS_R_1_IC_DAC_MEM_ADDR_BUS_R), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BUS_W_1", IC_DAC_MEM_ADDR_BUS_W_1, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_BLOCK_XFER_CSR_1", IC_DAC_MEM_BLOCK_XFER_CSR_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_DATA_R_1", IC_DAC_MEM_DATA_R_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_DATA_W_1", IC_DAC_MEM_DATA_W_1, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_SYNC_R_1", IC_DAC_MEM_SYNC_R_1, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_SYNC_W_1", IC_DAC_MEM_SYNC_W_1, 0, 0xf));
            // Module Memory_2
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BLOCK_COUNT_2", IC_ADC_MEM_ADDR_BLOCK_COUNT_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BUS_R_2", IC_ADC_MEM_ADDR_BUS_R_2, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_ADC_MEM_ADDR_BUS_R_2_IC_ADC_MEM_ADDR_BUS_R), static_cast<unsigned int>(IC_ADC_MEM_ADDR_BUS_R_2_IC_ADC_MEM_ADDR_BUS_R), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BUS_W_2", IC_ADC_MEM_ADDR_BUS_W_2, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_BLOCK_XFER_CSR_2", IC_ADC_MEM_BLOCK_XFER_CSR_2, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_DATA_R_2", IC_ADC_MEM_DATA_R_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_DATA_W_2", IC_ADC_MEM_DATA_W_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_SYNC_R_2", IC_ADC_MEM_SYNC_R_2, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_SYNC_W_2", IC_ADC_MEM_SYNC_W_2, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BLOCK_COUNT_2", IC_DAC_MEM_ADDR_BLOCK_COUNT_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BUS_R_2", IC_DAC_MEM_ADDR_BUS_R_2, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_DAC_MEM_ADDR_BUS_R_2_IC_DAC_MEM_ADDR_BUS_R), static_cast<unsigned int>(IC_DAC_MEM_ADDR_BUS_R_2_IC_DAC_MEM_ADDR_BUS_R), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BUS_W_2", IC_DAC_MEM_ADDR_BUS_W_2, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_BLOCK_XFER_CSR_2", IC_DAC_MEM_BLOCK_XFER_CSR_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_DATA_R_2", IC_DAC_MEM_DATA_R_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_DATA_W_2", IC_DAC_MEM_DATA_W_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_SYNC_R_2", IC_DAC_MEM_SYNC_R_2, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_SYNC_W_2", IC_DAC_MEM_SYNC_W_2, 0, 0xf));
            // Module Memory_3
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BLOCK_COUNT_3", IC_ADC_MEM_ADDR_BLOCK_COUNT_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BUS_R_3", IC_ADC_MEM_ADDR_BUS_R_3, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_ADC_MEM_ADDR_BUS_R_3_IC_ADC_MEM_ADDR_BUS_R), static_cast<unsigned int>(IC_ADC_MEM_ADDR_BUS_R_3_IC_ADC_MEM_ADDR_BUS_R), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_ADDR_BUS_W_3", IC_ADC_MEM_ADDR_BUS_W_3, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_BLOCK_XFER_CSR_3", IC_ADC_MEM_BLOCK_XFER_CSR_3, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_DATA_R_3", IC_ADC_MEM_DATA_R_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_DATA_W_3", IC_ADC_MEM_DATA_W_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_SYNC_R_3", IC_ADC_MEM_SYNC_R_3, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_MEM_SYNC_W_3", IC_ADC_MEM_SYNC_W_3, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BLOCK_COUNT_3", IC_DAC_MEM_ADDR_BLOCK_COUNT_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BUS_R_3", IC_DAC_MEM_ADDR_BUS_R_3, 0, 0x1fffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_DAC_MEM_ADDR_BUS_R_3_IC_DAC_MEM_ADDR_BUS_R), static_cast<unsigned int>(IC_DAC_MEM_ADDR_BUS_R_3_IC_DAC_MEM_ADDR_BUS_R), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_ADDR_BUS_W_3", IC_DAC_MEM_ADDR_BUS_W_3, 0, 0x1fffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_BLOCK_XFER_CSR_3", IC_DAC_MEM_BLOCK_XFER_CSR_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_DATA_R_3", IC_DAC_MEM_DATA_R_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_DATA_W_3", IC_DAC_MEM_DATA_W_3, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_SYNC_R_3", IC_DAC_MEM_SYNC_R_3, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_DAC_MEM_SYNC_W_3", IC_DAC_MEM_SYNC_W_3, 0, 0xf));
        }
#endif // INSTALL_REGTABLE
      } // End MW_IC

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        MW_BI::installRegTable(tbl);

        MW_IC::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace DMD
  } // namespace DMD_MULTIWAVE
} // namespace LTXC

#endif   // end of file
