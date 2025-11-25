#if !defined(_PHX_HSI1X_H_)
#define _PHX_HSI1X_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace PHX_HSI1X {
    namespace SEG1 {
      namespace HELIOS { 
     // Begin Module CPI_SegIF_Pg0
        // Definitions for CPI_SegIF_Pg0_rev0::EVRGEN
        constexpr  XDB::REG_ADDR_TYPE EVRGEN = 0xe0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_FLDBG = 0x1000000;
        constexpr   int EVRGEN_FLDBG_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_DONE_WE = 0x800000;
        constexpr   int EVRGEN_DONE_WE_OFFSET = 23;
        constexpr   int EVRGEN_DONE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_DONE = 0x300000;
        constexpr   int EVRGEN_DONE_OFFSET = 20;
        constexpr   int EVRGEN_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_EV_WE = 0x10000;
        constexpr   int EVRGEN_EV_WE_OFFSET = 16;
        constexpr   int EVRGEN_EV_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_LEV = 0xff00;
        constexpr   int EVRGEN_LEV_OFFSET = 8;
        constexpr   int EVRGEN_LEV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRGEN_EV = 0xff;
        constexpr   int EVRGEN_EV_OFFSET = 0;
        constexpr   int EVRGEN_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_Pg0_rev0::EVRDBG
        constexpr  XDB::REG_ADDR_TYPE EVRDBG = 0xe4;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_ALGN_EN = 0x80000000;
        constexpr   int EVRDBG_ALGN_EN_OFFSET = 31;
        constexpr   int EVRDBG_ALGN_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_FRC_WE = 0x40000000;
        constexpr   int EVRDBG_FRC_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_FRC = 0x20000000;
        constexpr   int EVRDBG_FRC_OFFSET = 29;
        constexpr   int EVRDBG_FRC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_XDAT = 0x1f800000;
        constexpr   int EVRDBG_XDAT_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_FAIL = 0x300000;
        constexpr   int EVRDBG_FAIL_OFFSET = 20;
        constexpr   int EVRDBG_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_OPC = 0xf0000;
        constexpr   int EVRDBG_OPC_OFFSET = 16;
        constexpr   int EVRDBG_OPC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_OPR = 0xff00;
        constexpr   int EVRDBG_OPR_OFFSET = 8;
        constexpr   int EVRDBG_OPR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EVRDBG_EV = 0xff;
        constexpr   int EVRDBG_EV_OFFSET = 0;
        constexpr   int EVRDBG_EV_RESET = 0x0;
        // Definitions for CPI_SegIF_Pg0_rev0::SBUS_LFSR
        constexpr  XDB::REG_ADDR_TYPE SBUS_LFSR = 0xe8;
        constexpr   XDB::REG_MASK_TYPE SBUS_LFSR_SEED = 0xffffffff;
        constexpr   int SBUS_LFSR_SEED_OFFSET = 0;
        constexpr   int SBUS_LFSR_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Pg0_rev0::SBUS_LFSRU
        constexpr  XDB::REG_ADDR_TYPE SBUS_LFSRU = 0xec;
        constexpr   XDB::REG_MASK_TYPE SBUS_LFSRU_SEED = 0xffffffff;
        constexpr   int SBUS_LFSRU_SEED_OFFSET = 0;
        constexpr   int SBUS_LFSRU_SEED_RESET = 0x0;
        // Definitions for CPI_SegIF_Pg0_rev0::RSRC_MSK
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK = 0xf0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_DATA = 0xffffffff;
        constexpr   int RSRC_MSK_DATA_OFFSET = 0;
        constexpr   int RSRC_MSK_DATA_RESET = 0x0;
        // Definitions for CPI_SegIF_Pg0_rev0::RSRC_MSK_P
        constexpr  XDB::REG_ADDR_TYPE RSRC_MSK_P = 0xf4;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_SPD_WE = 0x200000;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_SPD_WE_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_SPD = 0x180000;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_SPD_OFFSET = 19;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_SBUS_LFSR_ERR = 0x40000;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_ERR_OFFSET = 18;
        constexpr   int RSRC_MSK_P_SBUS_LFSR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_MAXR = 0x3ff00;
        constexpr   int RSRC_MSK_P_MAXR_OFFSET = 8;
        constexpr   int RSRC_MSK_P_MAXR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_CLR = 0x80;
        constexpr   int RSRC_MSK_P_CLR_OFFSET = 7;
        constexpr   int RSRC_MSK_P_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_ADR_WE = 0x40;
        constexpr   int RSRC_MSK_P_ADR_WE_OFFSET = 6;
        constexpr   int RSRC_MSK_P_ADR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSRC_MSK_P_ADR = 0x3f;
        constexpr   int RSRC_MSK_P_ADR_OFFSET = 0;
        constexpr   int RSRC_MSK_P_ADR_RESET = 0x0;
        // Definitions for CPI_SegIF_Pg0_rev0::FPGA_DIAG
        constexpr  XDB::REG_ADDR_TYPE FPGA_DIAG = 0xf8;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_B3 = 0xff000000;
        constexpr   int FPGA_DIAG_B3_OFFSET = 24;
        constexpr   int FPGA_DIAG_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_B2 = 0xff0000;
        constexpr   int FPGA_DIAG_B2_OFFSET = 16;
        constexpr   int FPGA_DIAG_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_B1 = 0xff00;
        constexpr   int FPGA_DIAG_B1_OFFSET = 8;
        constexpr   int FPGA_DIAG_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_N1 = 0xf0;
        constexpr   int FPGA_DIAG_N1_OFFSET = 4;
        constexpr   int FPGA_DIAG_N1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_DIAG_N0 = 0xf;
        constexpr   int FPGA_DIAG_N0_OFFSET = 0;
        constexpr   int FPGA_DIAG_N0_RESET = 0x0;
        // Definitions for CPI_SegIF_Pg0_rev0::FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE FPGA_REV = 0xfc;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff0000;
        constexpr   int FPGA_REV_MAJOR_OFFSET = 16;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
        constexpr   int FPGA_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_REV = 0xff;
        constexpr   int FPGA_REV_REV_OFFSET = 0;
      // End Module CPI_SegIF_Pg0
      // Begin Module GLOBAL
        // Definitions for GLOBAL_rev0::STATUS
        constexpr  XDB::REG_ADDR_TYPE STATUS = 0x100;
        constexpr   XDB::REG_MASK_TYPE STATUS_TRIG_ERR_2 = 0x1000;
        constexpr   int STATUS_TRIG_ERR_2_OFFSET = 12;
        constexpr   int STATUS_TRIG_ERR_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_TRIG_ERR_1 = 0x800;
        constexpr   int STATUS_TRIG_ERR_1_OFFSET = 11;
        constexpr   int STATUS_TRIG_ERR_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_TRIG_CSR_ARM_2 = 0x400;
        constexpr   int STATUS_TRIG_CSR_ARM_2_OFFSET = 10;
        constexpr   int STATUS_TRIG_CSR_ARM_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_TRIG_CSR_ARM_1 = 0x200;
        constexpr   int STATUS_TRIG_CSR_ARM_1_OFFSET = 9;
        constexpr   int STATUS_TRIG_CSR_ARM_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_SV_CSR_OF = 0x100;
        constexpr   int STATUS_SV_CSR_OF_OFFSET = 8;
        constexpr   int STATUS_SV_CSR_OF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_SV_CSR_SV_BSY = 0x4;
        constexpr   int STATUS_SV_CSR_SV_BSY_OFFSET = 2;
        constexpr   int STATUS_SV_CSR_SV_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STATUS_SV_CSR_DB_RDYB = 0x2;
        constexpr   int STATUS_SV_CSR_DB_RDYB_OFFSET = 1;
        constexpr   int STATUS_SV_CSR_DB_RDYB_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE STATUS_SV_CSR_DB_RDYA = 0x1;
        constexpr   int STATUS_SV_CSR_DB_RDYA_OFFSET = 0;
        constexpr   int STATUS_SV_CSR_DB_RDYA_RESET = 0x1;
        // Definitions for GLOBAL_rev0::PLL_STAT
        constexpr  XDB::REG_ADDR_TYPE PLL_STAT = 0x104;
        constexpr   XDB::REG_MASK_TYPE PLL_STAT_PLL_CLK100_ERR = 0x2;
        constexpr   int PLL_STAT_PLL_CLK100_ERR_OFFSET = 1;
        constexpr   int PLL_STAT_PLL_CLK100_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PLL_STAT_PLL_CLK100_LOCK = 0x1;
        constexpr   int PLL_STAT_PLL_CLK100_LOCK_OFFSET = 0;
        constexpr   int PLL_STAT_PLL_CLK100_LOCK_RESET = 0x0;
      // End Module GLOBAL
      // Begin Module MODULE
        // Definitions for MODULE_rev0::SV_CSR
        constexpr  XDB::REG_ADDR_TYPE SV_CSR = 0x200;
        constexpr   XDB::REG_MASK_TYPE SV_CSR_RST = 0x800;
        constexpr   int SV_CSR_RST_OFFSET = 11;
        constexpr   int SV_CSR_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SV_CSR_OF = 0x400;
        constexpr   int SV_CSR_OF_OFFSET = 10;
        constexpr   int SV_CSR_OF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SV_CSR_SPI_SEL_WE = 0x200;
        constexpr   int SV_CSR_SPI_SEL_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE SV_CSR_SPI_SEL = 0x100;
        constexpr   int SV_CSR_SPI_SEL_OFFSET = 8;
        constexpr   int SV_CSR_SPI_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SV_CSR_SV_BSY = 0x4;
        constexpr   int SV_CSR_SV_BSY_OFFSET = 2;
        constexpr   int SV_CSR_SV_BSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SV_CSR_DB_RDYB = 0x2;
        constexpr   int SV_CSR_DB_RDYB_OFFSET = 1;
        constexpr   int SV_CSR_DB_RDYB_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SV_CSR_DB_RDYA = 0x1;
        constexpr   int SV_CSR_DB_RDYA_OFFSET = 0;
        constexpr   int SV_CSR_DB_RDYA_RESET = 0x1;
        // Definitions for MODULE_rev0::GPIO
        constexpr  XDB::REG_ADDR_TYPE GPIO = 0x204;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO8_RDAT = 0x80000000;
        constexpr   int GPIO_GPIO8_RDAT_OFFSET = 31;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO8_WE = 0x40000000;
        constexpr   int GPIO_GPIO8_WE_OFFSET = 30;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO8_RX = 0x20000000;
        constexpr   int GPIO_GPIO8_RX_OFFSET = 29;
        constexpr   int GPIO_GPIO8_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO8_WDAT = 0x10000000;
        constexpr   int GPIO_GPIO8_WDAT_OFFSET = 28;
        constexpr   int GPIO_GPIO8_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO7_RDAT = 0x8000000;
        constexpr   int GPIO_GPIO7_RDAT_OFFSET = 27;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO7_WE = 0x4000000;
        constexpr   int GPIO_GPIO7_WE_OFFSET = 26;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO7_RX = 0x2000000;
        constexpr   int GPIO_GPIO7_RX_OFFSET = 25;
        constexpr   int GPIO_GPIO7_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO7_WDAT = 0x1000000;
        constexpr   int GPIO_GPIO7_WDAT_OFFSET = 24;
        constexpr   int GPIO_GPIO7_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO6_RDAT = 0x800000;
        constexpr   int GPIO_GPIO6_RDAT_OFFSET = 23;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO6_WE = 0x400000;
        constexpr   int GPIO_GPIO6_WE_OFFSET = 22;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO6_RX = 0x200000;
        constexpr   int GPIO_GPIO6_RX_OFFSET = 21;
        constexpr   int GPIO_GPIO6_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO6_WDAT = 0x100000;
        constexpr   int GPIO_GPIO6_WDAT_OFFSET = 20;
        constexpr   int GPIO_GPIO6_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO5_RDAT = 0x80000;
        constexpr   int GPIO_GPIO5_RDAT_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO5_WE = 0x40000;
        constexpr   int GPIO_GPIO5_WE_OFFSET = 18;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO5_RX = 0x20000;
        constexpr   int GPIO_GPIO5_RX_OFFSET = 17;
        constexpr   int GPIO_GPIO5_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO5_WDAT = 0x10000;
        constexpr   int GPIO_GPIO5_WDAT_OFFSET = 16;
        constexpr   int GPIO_GPIO5_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO4_RDAT = 0x8000;
        constexpr   int GPIO_GPIO4_RDAT_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO4_WE = 0x4000;
        constexpr   int GPIO_GPIO4_WE_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO4_RX = 0x2000;
        constexpr   int GPIO_GPIO4_RX_OFFSET = 13;
        constexpr   int GPIO_GPIO4_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO4_WDAT = 0x1000;
        constexpr   int GPIO_GPIO4_WDAT_OFFSET = 12;
        constexpr   int GPIO_GPIO4_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO3_RDAT = 0x800;
        constexpr   int GPIO_GPIO3_RDAT_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO3_WE = 0x400;
        constexpr   int GPIO_GPIO3_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO3_RX = 0x200;
        constexpr   int GPIO_GPIO3_RX_OFFSET = 9;
        constexpr   int GPIO_GPIO3_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO3_WDAT = 0x100;
        constexpr   int GPIO_GPIO3_WDAT_OFFSET = 8;
        constexpr   int GPIO_GPIO3_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO2_RDAT = 0x80;
        constexpr   int GPIO_GPIO2_RDAT_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO2_WE = 0x40;
        constexpr   int GPIO_GPIO2_WE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO2_RX = 0x20;
        constexpr   int GPIO_GPIO2_RX_OFFSET = 5;
        constexpr   int GPIO_GPIO2_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO2_WDAT = 0x10;
        constexpr   int GPIO_GPIO2_WDAT_OFFSET = 4;
        constexpr   int GPIO_GPIO2_WDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO1_RDAT = 0x8;
        constexpr   int GPIO_GPIO1_RDAT_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO1_WE = 0x4;
        constexpr   int GPIO_GPIO1_WE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO1_RX = 0x2;
        constexpr   int GPIO_GPIO1_RX_OFFSET = 1;
        constexpr   int GPIO_GPIO1_RX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GPIO_GPIO1_WDAT = 0x1;
        constexpr   int GPIO_GPIO1_WDAT_OFFSET = 0;
        constexpr   int GPIO_GPIO1_WDAT_RESET = 0x0;
        // Definitions for MODULE_rev0::SV_DAT
        constexpr  XDB::REG_ADDR_TYPE SV_DAT = 0x208;
        constexpr   XDB::REG_MASK_TYPE SV_DAT_DAT = 0xffffffff;
        constexpr   int SV_DAT_DAT_OFFSET = 0;
        constexpr   int SV_DAT_DAT_RESET = 0x0;
        // Definitions for MODULE_rev0::SV_DAT_P
        constexpr  XDB::REG_ADDR_TYPE SV_DAT_P = 0x20c;
        constexpr   XDB::REG_MASK_TYPE SV_DAT_P_PTR_WE = 0x1000;
        constexpr   int SV_DAT_P_PTR_WE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE SV_DAT_P_PTR = 0xfff;
        constexpr   int SV_DAT_P_PTR_OFFSET = 0;
        constexpr   int SV_DAT_P_PTR_RESET = 0x0;
        // Definitions for MODULE_rev0::SV_PTI_P
        constexpr  XDB::REG_ADDR_TYPE SV_PTI_P = 0x210;
        constexpr   XDB::REG_MASK_TYPE SV_PTI_P_PTR_WE = 0x1000;
        constexpr   int SV_PTI_P_PTR_WE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE SV_PTI_P_PTR = 0xfff;
        constexpr   int SV_PTI_P_PTR_OFFSET = 0;
        constexpr   int SV_PTI_P_PTR_RESET = 0x0;
        // Definitions for MODULE_rev0::SV_PTI_CNT
        constexpr  XDB::REG_ADDR_TYPE SV_PTI_CNT = 0x214;
        constexpr   XDB::REG_MASK_TYPE SV_PTI_CNT_EN_WE = 0x8000;
        constexpr   int SV_PTI_CNT_EN_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE SV_PTI_CNT_EN = 0x4000;
        constexpr   int SV_PTI_CNT_EN_OFFSET = 14;
        constexpr   int SV_PTI_CNT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SV_PTI_CNT_VAL_WE = 0x2000;
        constexpr   int SV_PTI_CNT_VAL_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE SV_PTI_CNT_VAL = 0x1fff;
        constexpr   int SV_PTI_CNT_VAL_OFFSET = 0;
        constexpr   int SV_PTI_CNT_VAL_RESET = 0x0;
        // Definitions for MODULE_rev0::TRIG_CSR
        constexpr  XDB::REG_ADDR_TYPE TRIG_CSR = 0x218;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_EV_RB_2 = 0x2000000;
        constexpr   int TRIG_CSR_EV_RB_2_OFFSET = 25;
        constexpr   int TRIG_CSR_EV_RB_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_EV_RB_1 = 0x1000000;
        constexpr   int TRIG_CSR_EV_RB_1_OFFSET = 24;
        constexpr   int TRIG_CSR_EV_RB_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_TRIG_ERR_2 = 0x800000;
        constexpr   int TRIG_CSR_TRIG_ERR_2_OFFSET = 23;
        constexpr   int TRIG_CSR_TRIG_ERR_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_TRIG_ERR_1 = 0x400000;
        constexpr   int TRIG_CSR_TRIG_ERR_1_OFFSET = 22;
        constexpr   int TRIG_CSR_TRIG_ERR_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_HWTRIG_EN_2_WE = 0x200000;
        constexpr   int TRIG_CSR_HWTRIG_EN_2_WE_OFFSET = 21;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_HWTRIG_EN_2 = 0x100000;
        constexpr   int TRIG_CSR_HWTRIG_EN_2_OFFSET = 20;
        constexpr   int TRIG_CSR_HWTRIG_EN_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_HWTRIG_EN_1_WE = 0x80000;
        constexpr   int TRIG_CSR_HWTRIG_EN_1_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_HWTRIG_EN_1 = 0x40000;
        constexpr   int TRIG_CSR_HWTRIG_EN_1_OFFSET = 18;
        constexpr   int TRIG_CSR_HWTRIG_EN_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_SW_TRIG_2 = 0x20000;
        constexpr   int TRIG_CSR_SW_TRIG_2_OFFSET = 17;
        constexpr   int TRIG_CSR_SW_TRIG_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_SW_TRIG_1 = 0x10000;
        constexpr   int TRIG_CSR_SW_TRIG_1_OFFSET = 16;
        constexpr   int TRIG_CSR_SW_TRIG_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_ARM_2_WE = 0x8000;
        constexpr   int TRIG_CSR_ARM_2_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_ARM_2 = 0x4000;
        constexpr   int TRIG_CSR_ARM_2_OFFSET = 14;
        constexpr   int TRIG_CSR_ARM_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_ARM_1_WE = 0x2000;
        constexpr   int TRIG_CSR_ARM_1_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_ARM_1 = 0x1000;
        constexpr   int TRIG_CSR_ARM_1_OFFSET = 12;
        constexpr   int TRIG_CSR_ARM_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_TRIG_SEL_2_WE = 0x800;
        constexpr   int TRIG_CSR_TRIG_SEL_2_WE_OFFSET = 11;
        constexpr   int TRIG_CSR_TRIG_SEL_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_TRIG_SEL_2 = 0x400;
        constexpr   int TRIG_CSR_TRIG_SEL_2_OFFSET = 10;
        constexpr   int TRIG_CSR_TRIG_SEL_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_TRIG_SEL_1_WE = 0x200;
        constexpr   int TRIG_CSR_TRIG_SEL_1_WE_OFFSET = 9;
        constexpr   int TRIG_CSR_TRIG_SEL_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_TRIG_SEL_1 = 0x100;
        constexpr   int TRIG_CSR_TRIG_SEL_1_OFFSET = 8;
        constexpr   int TRIG_CSR_TRIG_SEL_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_EV_SEL_2_WE = 0x80;
        constexpr   int TRIG_CSR_EV_SEL_2_WE_OFFSET = 7;
        constexpr   int TRIG_CSR_EV_SEL_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_EV_SEL_2 = 0x70;
        constexpr   int TRIG_CSR_EV_SEL_2_OFFSET = 4;
        constexpr   int TRIG_CSR_EV_SEL_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_EV_SEL_1_WE = 0x8;
        constexpr   int TRIG_CSR_EV_SEL_1_WE_OFFSET = 3;
        constexpr   int TRIG_CSR_EV_SEL_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TRIG_CSR_EV_SEL_1 = 0x7;
        constexpr   int TRIG_CSR_EV_SEL_1_OFFSET = 0;
        constexpr   int TRIG_CSR_EV_SEL_1_RESET = 0x0;
        // Definitions for MODULE_rev0::TRIG_DLY_1
        constexpr  XDB::REG_ADDR_TYPE TRIG_DLY_1 = 0x21c;
        constexpr   XDB::REG_MASK_TYPE TRIG_DLY_1_DVAL_1_WE = 0x8000;
        constexpr   int TRIG_DLY_1_DVAL_1_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE TRIG_DLY_1_DVAL_1 = 0x7fff;
        constexpr   int TRIG_DLY_1_DVAL_1_OFFSET = 0;
        constexpr   int TRIG_DLY_1_DVAL_1_RESET = 0x0;
        // Definitions for MODULE_rev0::TRIG_DLY_2
        constexpr  XDB::REG_ADDR_TYPE TRIG_DLY_2 = 0x220;
        constexpr   XDB::REG_MASK_TYPE TRIG_DLY_2_DVAL_2_WE = 0x8000;
        constexpr   int TRIG_DLY_2_DVAL_2_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE TRIG_DLY_2_DVAL_2 = 0x7fff;
        constexpr   int TRIG_DLY_2_DVAL_2_OFFSET = 0;
        constexpr   int TRIG_DLY_2_DVAL_2_RESET = 0x0;
      // End Module MODULE
      // Begin Module LBILA
        // Definitions for LBILA_rev0::ILA_CSR
        constexpr  XDB::REG_ADDR_TYPE ILA_CSR = 0x1f00;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_DRST = 0x80000000;
        constexpr   int ILA_CSR_DRST_OFFSET = 31;
        constexpr   int ILA_CSR_DRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_MXB = 0x1f000000;
        constexpr   int ILA_CSR_MXB_OFFSET = 24;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_MXP = 0xf00000;
        constexpr   int ILA_CSR_MXP_OFFSET = 20;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_LEN_WE = 0x20000;
        constexpr   int ILA_CSR_LEN_WE_OFFSET = 17;
        constexpr   int ILA_CSR_LEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_LEN = 0x1fff0;
        constexpr   int ILA_CSR_LEN_OFFSET = 4;
        constexpr   int ILA_CSR_LEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_DONE = 0x8;
        constexpr   int ILA_CSR_DONE_OFFSET = 3;
        constexpr   int ILA_CSR_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_TRGD = 0x4;
        constexpr   int ILA_CSR_TRGD_OFFSET = 2;
        constexpr   int ILA_CSR_TRGD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_ARM_WE = 0x2;
        constexpr   int ILA_CSR_ARM_WE_OFFSET = 1;
        constexpr   int ILA_CSR_ARM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_CSR_ARM = 0x1;
        constexpr   int ILA_CSR_ARM_OFFSET = 0;
        constexpr   int ILA_CSR_ARM_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_DAT_P
        constexpr  XDB::REG_ADDR_TYPE ILA_DAT_P = 0x1f04;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_BLOCK_WE = 0x80000;
        constexpr   int ILA_DAT_P_BLOCK_WE_OFFSET = 19;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_BLOCK = 0x7c000;
        constexpr   int ILA_DAT_P_BLOCK_OFFSET = 14;
        constexpr   int ILA_DAT_P_BLOCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_PTR_WE = 0x2000;
        constexpr   int ILA_DAT_P_PTR_WE_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_P_PTR = 0x1fff;
        constexpr   int ILA_DAT_P_PTR_OFFSET = 0;
        constexpr   int ILA_DAT_P_PTR_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_DAT
        constexpr  XDB::REG_ADDR_TYPE ILA_DAT = 0x1f08;
        constexpr   XDB::REG_MASK_TYPE ILA_DAT_DAT = 0xffffffff;
        constexpr   int ILA_DAT_DAT_OFFSET = 0;
        constexpr   int ILA_DAT_DAT_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_LOC
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_LOC = 0x1f0c;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_LOC_ADR = 0x1fff;
        constexpr   int ILA_TRG_LOC_ADR_OFFSET = 0;
        constexpr   int ILA_TRG_LOC_ADR_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_VAL
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_VAL = 0x1f10;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_VAL_DAT = 0xffffffff;
        constexpr   int ILA_TRG_VAL_DAT_OFFSET = 0;
        constexpr   int ILA_TRG_VAL_DAT_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_MSK
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_MSK = 0x1f14;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_MSK_DAT = 0xffffffff;
        constexpr   int ILA_TRG_MSK_DAT_OFFSET = 0;
        constexpr   int ILA_TRG_MSK_DAT_RESET = 0x0;
        // Definitions for LBILA_rev0::ILA_TRG_HO
        constexpr  XDB::REG_ADDR_TYPE ILA_TRG_HO = 0x1f18;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_HO_MATCHNUM = 0xffff0000;
        constexpr   int ILA_TRG_HO_MATCHNUM_OFFSET = 16;
        constexpr   int ILA_TRG_HO_MATCHNUM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ILA_TRG_HO_DAT = 0xffff;
        constexpr   int ILA_TRG_HO_DAT_OFFSET = 0;
        constexpr   int ILA_TRG_HO_DAT_RESET = 0x0;
        // End Module LBILA
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("HELIOS");
            // Module CPI_SegIF_Pg0
            myRegs.add(new XDB::RegisterInfo("EVRDBG", EVRDBG, 0, 0xff800000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EVRDBG_ALGN_EN), static_cast<unsigned int>(EVRDBG_ALGN_EN),
                           "WE", static_cast<unsigned int>(EVRDBG_FRC_WE), static_cast<unsigned int>(0x3f800000), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EVRGEN", EVRGEN, 0, 0x1b1ffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EVRGEN_FLDBG), static_cast<unsigned int>(EVRGEN_FLDBG),
                           "WE", static_cast<unsigned int>(EVRGEN_DONE_WE), static_cast<unsigned int>(EVRGEN_DONE),
                           "WE", static_cast<unsigned int>(EVRGEN_EV_WE), static_cast<unsigned int>(0xffff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FPGA_DIAG", FPGA_DIAG, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK", RSRC_MSK, 0, 0xffffffff),
                       new XDB::MemHydrant(8,RSRC_MSK_P,RSRC_MSK_P_ADR));
            myRegs.add(new XDB::RegisterInfo("RSRC_MSK_P", RSRC_MSK_P, 0, 0x3c00ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_SPD_WE), static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_SPD_WE),
                           "RC", static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_ERR), static_cast<unsigned int>(RSRC_MSK_P_SBUS_LFSR_ERR),
                           "W", static_cast<unsigned int>(RSRC_MSK_P_CLR), static_cast<unsigned int>(RSRC_MSK_P_CLR),
                           "WE", static_cast<unsigned int>(RSRC_MSK_P_ADR_WE), static_cast<unsigned int>(RSRC_MSK_P_ADR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSR", SBUS_LFSR, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("SBUS_LFSRU", SBUS_LFSRU, 0, 0xffffffff));
            // Module GLOBAL
            myRegs.add(new XDB::RegisterInfo("PLL_STAT", PLL_STAT, 0, 0x2),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(PLL_STAT_PLL_CLK100_ERR), static_cast<unsigned int>(PLL_STAT_PLL_CLK100_ERR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("STATUS", STATUS, 0, 0x0));
            // Module MODULE
            myRegs.add(new XDB::RegisterInfo("GPIO", GPIO, 0, 0x77777777),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(GPIO_GPIO8_WE), static_cast<unsigned int>(0x30000000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO7_WE), static_cast<unsigned int>(0x3000000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO6_WE), static_cast<unsigned int>(0x300000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO5_WE), static_cast<unsigned int>(0x30000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO4_WE), static_cast<unsigned int>(0x3000),
                           "WE", static_cast<unsigned int>(GPIO_GPIO3_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(GPIO_GPIO2_WE), static_cast<unsigned int>(0x30),
                           "WE", static_cast<unsigned int>(GPIO_GPIO1_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SV_CSR", SV_CSR, 0, 0xf00),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SV_CSR_RST), static_cast<unsigned int>(SV_CSR_RST),
                           "RC", static_cast<unsigned int>(SV_CSR_OF), static_cast<unsigned int>(SV_CSR_OF),
                           "WE", static_cast<unsigned int>(SV_CSR_SPI_SEL_WE), static_cast<unsigned int>(SV_CSR_SPI_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SV_DAT", SV_DAT, 0, 0xffffffff),
                       new XDB::MemHydrant(4096,SV_DAT_P,SV_DAT_P_PTR));
            myRegs.add(new XDB::RegisterInfo("SV_DAT_P", SV_DAT_P, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SV_DAT_P_PTR_WE), static_cast<unsigned int>(SV_DAT_P_PTR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SV_PTI_CNT", SV_PTI_CNT, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SV_PTI_CNT_EN_WE), static_cast<unsigned int>(SV_PTI_CNT_EN),
                           "WE", static_cast<unsigned int>(SV_PTI_CNT_VAL_WE), static_cast<unsigned int>(SV_PTI_CNT_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SV_PTI_P", SV_PTI_P, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SV_PTI_P_PTR_WE), static_cast<unsigned int>(SV_PTI_P_PTR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TRIG_CSR", TRIG_CSR, 0, 0xffffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(TRIG_CSR_TRIG_ERR_2), static_cast<unsigned int>(TRIG_CSR_TRIG_ERR_2),
                           "RC", static_cast<unsigned int>(TRIG_CSR_TRIG_ERR_1), static_cast<unsigned int>(TRIG_CSR_TRIG_ERR_1),
                           "WE", static_cast<unsigned int>(TRIG_CSR_HWTRIG_EN_2_WE), static_cast<unsigned int>(TRIG_CSR_HWTRIG_EN_2),
                           "WE", static_cast<unsigned int>(TRIG_CSR_HWTRIG_EN_1_WE), static_cast<unsigned int>(TRIG_CSR_HWTRIG_EN_1),
                           "W", static_cast<unsigned int>(TRIG_CSR_SW_TRIG_2), static_cast<unsigned int>(TRIG_CSR_SW_TRIG_2),
                           "W", static_cast<unsigned int>(TRIG_CSR_SW_TRIG_1), static_cast<unsigned int>(TRIG_CSR_SW_TRIG_1),
                           "WE", static_cast<unsigned int>(TRIG_CSR_ARM_2_WE), static_cast<unsigned int>(TRIG_CSR_ARM_2),
                           "WE", static_cast<unsigned int>(TRIG_CSR_ARM_1_WE), static_cast<unsigned int>(TRIG_CSR_ARM_1),
                           "WE", static_cast<unsigned int>(TRIG_CSR_TRIG_SEL_2_WE), static_cast<unsigned int>(TRIG_CSR_TRIG_SEL_2),
                           "WE", static_cast<unsigned int>(TRIG_CSR_TRIG_SEL_1_WE), static_cast<unsigned int>(TRIG_CSR_TRIG_SEL_1),
                           "WE", static_cast<unsigned int>(TRIG_CSR_EV_SEL_2_WE), static_cast<unsigned int>(TRIG_CSR_EV_SEL_2),
                           "WE", static_cast<unsigned int>(TRIG_CSR_EV_SEL_1_WE), static_cast<unsigned int>(TRIG_CSR_EV_SEL_1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TRIG_DLY_1", TRIG_DLY_1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TRIG_DLY_1_DVAL_1_WE), static_cast<unsigned int>(TRIG_DLY_1_DVAL_1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TRIG_DLY_2", TRIG_DLY_2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(TRIG_DLY_2_DVAL_2_WE), static_cast<unsigned int>(TRIG_DLY_2_DVAL_2), static_cast<const char*>(0)));
            // Module LBILA
            myRegs.add(new XDB::RegisterInfo("ILA_CSR", ILA_CSR, 0, 0x8003fff3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(ILA_CSR_DRST), static_cast<unsigned int>(ILA_CSR_DRST),
                           "WE", static_cast<unsigned int>(ILA_CSR_LEN_WE), static_cast<unsigned int>(ILA_CSR_LEN),
                           "WE", static_cast<unsigned int>(ILA_CSR_ARM_WE), static_cast<unsigned int>(ILA_CSR_ARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ILA_DAT", ILA_DAT, 0, 0x0),
                       new XDB::MemHydrant(64,ILA_DAT_P,ILA_DAT_P_PTR));
            myRegs.add(new XDB::RegisterInfo("ILA_DAT_P", ILA_DAT_P, 0, 0xfffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ILA_DAT_P_BLOCK_WE), static_cast<unsigned int>(ILA_DAT_P_BLOCK),
                           "WE", static_cast<unsigned int>(ILA_DAT_P_PTR_WE), static_cast<unsigned int>(ILA_DAT_P_PTR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_HO", ILA_TRG_HO, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_LOC", ILA_TRG_LOC, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_MSK", ILA_TRG_MSK, 0, 0xffffffff),
                       new XDB::MemHydrant(32,ILA_DAT_P,ILA_DAT_P_BLOCK));
            myRegs.add(new XDB::RegisterInfo("ILA_TRG_VAL", ILA_TRG_VAL, 0, 0xffffffff),
                       new XDB::MemHydrant(32,ILA_DAT_P,ILA_DAT_P_BLOCK));
        }
#endif // INSTALL_REGTABLE
      } // End HELIOS

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        HELIOS::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace SEG1
  } // namespace PHX_HSI1X
} // namespace LTXC

#endif   // end of file
