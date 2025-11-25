#if !defined(_XSeries_DIGHSB_H_)
#define _XSeries_DIGHSB_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace XSeries_DIGHSB {
    namespace BIG {
      namespace DIGHSB { 
     // Begin Module DIGHSB
        // Definitions for DIGHSB_DIGHSB::SCB_BD_ID
        constexpr  XDB::REG_ADDR_TYPE SCB_BD_ID = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCB_BD_ID_BOARD_ID = 0xffff;
        constexpr   int SCB_BD_ID_BOARD_ID_OFFSET = 0;
        constexpr   int SCB_BD_ID_BOARD_ID_RESET = 0x3ec;
        // Definitions for DIGHSB_DIGHSB::SCB_PROM
        constexpr  XDB::REG_ADDR_TYPE SCB_PROM = 0x1;
        constexpr   XDB::REG_MASK_TYPE SCB_PROM_FPGA_REV = 0xff00;
        constexpr   int SCB_PROM_FPGA_REV_OFFSET = 8;
        constexpr   int SCB_PROM_FPGA_REV_RESET = 0x30;
        constexpr   XDB::REG_MASK_TYPE SCB_PROM_EE_READ = 0x80;
        constexpr   int SCB_PROM_EE_READ_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE SCB_PROM_EE_WE = 0x4;
        constexpr   int SCB_PROM_EE_WE_OFFSET = 2;
        constexpr   int SCB_PROM_EE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCB_PROM_EE_SCL = 0x2;
        constexpr   int SCB_PROM_EE_SCL_OFFSET = 1;
        constexpr   int SCB_PROM_EE_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCB_PROM_EE_WRITE = 0x1;
        constexpr   int SCB_PROM_EE_WRITE_OFFSET = 0;
        constexpr   int SCB_PROM_EE_WRITE_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::SCB_BCNT_H
        constexpr  XDB::REG_ADDR_TYPE SCB_BCNT_H = 0x4;
        constexpr   XDB::REG_MASK_TYPE SCB_BCNT_H_BCNT_H = 0xff;
        constexpr   int SCB_BCNT_H_BCNT_H_OFFSET = 0;
        constexpr   int SCB_BCNT_H_BCNT_H_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::SCB_BCNT_L
        constexpr  XDB::REG_ADDR_TYPE SCB_BCNT_L = 0x5;
        constexpr   XDB::REG_MASK_TYPE SCB_BCNT_L_BCNT_L = 0xffff;
        constexpr   int SCB_BCNT_L_BCNT_L_OFFSET = 0;
        constexpr   int SCB_BCNT_L_BCNT_L_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::DCM_REGTST
        constexpr  XDB::REG_ADDR_TYPE DCM_REGTST = 0x20;
        constexpr   XDB::REG_MASK_TYPE DCM_REGTST_DATA = 0xffff;
        constexpr   int DCM_REGTST_DATA_OFFSET = 0;
        constexpr   int DCM_REGTST_DATA_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::DCM_STAT
        constexpr  XDB::REG_ADDR_TYPE DCM_STAT = 0x21;
        constexpr   XDB::REG_MASK_TYPE DCM_STAT_CH2_MEM_INIT_DONE = 0x80;
        constexpr   int DCM_STAT_CH2_MEM_INIT_DONE_OFFSET = 7;
        constexpr   int DCM_STAT_CH2_MEM_INIT_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_STAT_CH1_MEM_INIT_DONE = 0x40;
        constexpr   int DCM_STAT_CH1_MEM_INIT_DONE_OFFSET = 6;
        constexpr   int DCM_STAT_CH1_MEM_INIT_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_STAT_DUT_SITE_ON = 0x20;
        constexpr   int DCM_STAT_DUT_SITE_ON_OFFSET = 5;
        constexpr   int DCM_STAT_DUT_SITE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_STAT_REF_IDY_RDY = 0x10;
        constexpr   int DCM_STAT_REF_IDY_RDY_OFFSET = 4;
        constexpr   int DCM_STAT_REF_IDY_RDY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_STAT_REF_DCM = 0x8;
        constexpr   int DCM_STAT_REF_DCM_OFFSET = 3;
        constexpr   int DCM_STAT_REF_DCM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_STAT_MEM_DCM_90 = 0x4;
        constexpr   int DCM_STAT_MEM_DCM_90_OFFSET = 2;
        constexpr   int DCM_STAT_MEM_DCM_90_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_STAT_MEM_DCM_X2 = 0x2;
        constexpr   int DCM_STAT_MEM_DCM_X2_OFFSET = 1;
        constexpr   int DCM_STAT_MEM_DCM_X2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_STAT_LCB_DCM = 0x1;
        constexpr   int DCM_STAT_LCB_DCM_OFFSET = 0;
        constexpr   int DCM_STAT_LCB_DCM_RESET = 0x1;
        // Definitions for DIGHSB_DIGHSB::DCM_CLKENA
        constexpr  XDB::REG_ADDR_TYPE DCM_CLKENA = 0x22;
        constexpr   XDB::REG_MASK_TYPE DCM_CLKENA_DSP_CLK_CH2_DISABLE = 0x8;
        constexpr   int DCM_CLKENA_DSP_CLK_CH2_DISABLE_OFFSET = 3;
        constexpr   int DCM_CLKENA_DSP_CLK_CH2_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_CLKENA_DSP_CLK_ENA = 0x4;
        constexpr   int DCM_CLKENA_DSP_CLK_ENA_OFFSET = 2;
        constexpr   int DCM_CLKENA_DSP_CLK_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_CLKENA_MEM_CLK_ENA = 0x2;
        constexpr   int DCM_CLKENA_MEM_CLK_ENA_OFFSET = 1;
        constexpr   int DCM_CLKENA_MEM_CLK_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_CLKENA_LCB_CLK_ENA = 0x1;
        constexpr   int DCM_CLKENA_LCB_CLK_ENA_OFFSET = 0;
        constexpr   int DCM_CLKENA_LCB_CLK_ENA_RESET = 0x1;
        // Definitions for DIGHSB_DIGHSB::QK_RDBCK
        constexpr  XDB::REG_ADDR_TYPE QK_RDBCK = 0x24;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH1_QK1_DAT = 0x8000;
        constexpr   int QK_RDBCK_CH1_QK1_DAT_OFFSET = 15;
        constexpr   int QK_RDBCK_CH1_QK1_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH1_QK1_EN_TRG = 0x4000;
        constexpr   int QK_RDBCK_CH1_QK1_EN_TRG_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH1_QK1_INC_SEL = 0x2000;
        constexpr   int QK_RDBCK_CH1_QK1_INC_SEL_OFFSET = 13;
        constexpr   int QK_RDBCK_CH1_QK1_INC_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH1_QK1_RST_TRG = 0x1000;
        constexpr   int QK_RDBCK_CH1_QK1_RST_TRG_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH1_QK0_DAT = 0x800;
        constexpr   int QK_RDBCK_CH1_QK0_DAT_OFFSET = 11;
        constexpr   int QK_RDBCK_CH1_QK0_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH1_QK0_EN_TRG = 0x400;
        constexpr   int QK_RDBCK_CH1_QK0_EN_TRG_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH1_QK0_INC_SEL = 0x200;
        constexpr   int QK_RDBCK_CH1_QK0_INC_SEL_OFFSET = 9;
        constexpr   int QK_RDBCK_CH1_QK0_INC_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH1_QK0_RST_TRG = 0x100;
        constexpr   int QK_RDBCK_CH1_QK0_RST_TRG_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH2_QK1_DAT = 0x80;
        constexpr   int QK_RDBCK_CH2_QK1_DAT_OFFSET = 7;
        constexpr   int QK_RDBCK_CH2_QK1_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH2_QK1_EN_TRG = 0x40;
        constexpr   int QK_RDBCK_CH2_QK1_EN_TRG_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH2_QK1_INC_SEL = 0x20;
        constexpr   int QK_RDBCK_CH2_QK1_INC_SEL_OFFSET = 5;
        constexpr   int QK_RDBCK_CH2_QK1_INC_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH2_QK1_RST_TRG = 0x10;
        constexpr   int QK_RDBCK_CH2_QK1_RST_TRG_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH2_QK0_DAT = 0x8;
        constexpr   int QK_RDBCK_CH2_QK0_DAT_OFFSET = 3;
        constexpr   int QK_RDBCK_CH2_QK0_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH2_QK0_EN_TRG = 0x4;
        constexpr   int QK_RDBCK_CH2_QK0_EN_TRG_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH2_QK0_INC_SEL = 0x2;
        constexpr   int QK_RDBCK_CH2_QK0_INC_SEL_OFFSET = 1;
        constexpr   int QK_RDBCK_CH2_QK0_INC_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QK_RDBCK_CH2_QK0_RST_TRG = 0x1;
        constexpr   int QK_RDBCK_CH2_QK0_RST_TRG_OFFSET = 0;
        constexpr   int QK_RDBCK_CH2_QK0_RST_TRG_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_QK_OVRRIDE
        constexpr  XDB::REG_ADDR_TYPE CH1_QK_OVRRIDE = 0x26;
        constexpr   XDB::REG_MASK_TYPE CH1_QK_OVRRIDE_CH1_OVRRIDE_MEMDMA = 0x8000;
        constexpr   int CH1_QK_OVRRIDE_CH1_OVRRIDE_MEMDMA_OFFSET = 15;
        constexpr   int CH1_QK_OVRRIDE_CH1_OVRRIDE_MEMDMA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_QK_OVRRIDE_CH1_QK1_LOAD_TRG = 0x4000;
        constexpr   int CH1_QK_OVRRIDE_CH1_QK1_LOAD_TRG_OFFSET = 14;
        constexpr   int CH1_QK_OVRRIDE_CH1_QK1_LOAD_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_QK_OVRRIDE_CH1_QK1_CNT = 0x3f00;
        constexpr   int CH1_QK_OVRRIDE_CH1_QK1_CNT_OFFSET = 8;
        constexpr   int CH1_QK_OVRRIDE_CH1_QK1_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_QK_OVRRIDE_CH1_EDGE_DETECTED = 0x80;
        constexpr   int CH1_QK_OVRRIDE_CH1_EDGE_DETECTED_OFFSET = 7;
        constexpr   int CH1_QK_OVRRIDE_CH1_EDGE_DETECTED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_QK_OVRRIDE_CH1_QK0_LOADP_TRG = 0x40;
        constexpr   int CH1_QK_OVRRIDE_CH1_QK0_LOADP_TRG_OFFSET = 6;
        constexpr   int CH1_QK_OVRRIDE_CH1_QK0_LOADP_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_QK_OVRRIDE_CH1_QK0_CNT = 0x3f;
        constexpr   int CH1_QK_OVRRIDE_CH1_QK0_CNT_OFFSET = 0;
        constexpr   int CH1_QK_OVRRIDE_CH1_QK0_CNT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_QK_OVRRIDE
        constexpr  XDB::REG_ADDR_TYPE CH2_QK_OVRRIDE = 0x27;
        constexpr   XDB::REG_MASK_TYPE CH2_QK_OVRRIDE_CH2_OVRRIDE_MEMDMA = 0x8000;
        constexpr   int CH2_QK_OVRRIDE_CH2_OVRRIDE_MEMDMA_OFFSET = 15;
        constexpr   int CH2_QK_OVRRIDE_CH2_OVRRIDE_MEMDMA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_QK_OVRRIDE_CH2_QK1_LOAD_TRG = 0x4000;
        constexpr   int CH2_QK_OVRRIDE_CH2_QK1_LOAD_TRG_OFFSET = 14;
        constexpr   int CH2_QK_OVRRIDE_CH2_QK1_LOAD_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_QK_OVRRIDE_CH2_QK1_CNT = 0x3f00;
        constexpr   int CH2_QK_OVRRIDE_CH2_QK1_CNT_OFFSET = 8;
        constexpr   int CH2_QK_OVRRIDE_CH2_QK1_CNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_QK_OVRRIDE_CH2_EDGE_DETECTED = 0x80;
        constexpr   int CH2_QK_OVRRIDE_CH2_EDGE_DETECTED_OFFSET = 7;
        constexpr   int CH2_QK_OVRRIDE_CH2_EDGE_DETECTED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_QK_OVRRIDE_CH2_QK0_LOADP_TRG = 0x40;
        constexpr   int CH2_QK_OVRRIDE_CH2_QK0_LOADP_TRG_OFFSET = 6;
        constexpr   int CH2_QK_OVRRIDE_CH2_QK0_LOADP_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_QK_OVRRIDE_CH2_QK0_CNT = 0x3f;
        constexpr   int CH2_QK_OVRRIDE_CH2_QK0_CNT_OFFSET = 0;
        constexpr   int CH2_QK_OVRRIDE_CH2_QK0_CNT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::SYN_INT_RCV
        constexpr  XDB::REG_ADDR_TYPE SYN_INT_RCV = 0x60;
        constexpr   XDB::REG_MASK_TYPE SYN_INT_RCV_SEL = 0xff;
        constexpr   int SYN_INT_RCV_SEL_OFFSET = 0;
        constexpr   int SYN_INT_RCV_SEL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::SYN_EXT_RCV
        constexpr  XDB::REG_ADDR_TYPE SYN_EXT_RCV = 0x62;
        constexpr   XDB::REG_MASK_TYPE SYN_EXT_RCV_SEL = 0xff;
        constexpr   int SYN_EXT_RCV_SEL_OFFSET = 0;
        constexpr   int SYN_EXT_RCV_SEL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::DIV_DDS_DAT1
        constexpr  XDB::REG_ADDR_TYPE DIV_DDS_DAT1 = 0x80;
        constexpr   XDB::REG_MASK_TYPE DIV_DDS_DAT1_DAT1 = 0xffff;
        constexpr   int DIV_DDS_DAT1_DAT1_OFFSET = 0;
        constexpr   int DIV_DDS_DAT1_DAT1_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::DIV_DDS_DAT2
        constexpr  XDB::REG_ADDR_TYPE DIV_DDS_DAT2 = 0x81;
        constexpr   XDB::REG_MASK_TYPE DIV_DDS_DAT2_DAT2 = 0xffff;
        constexpr   int DIV_DDS_DAT2_DAT2_OFFSET = 0;
        constexpr   int DIV_DDS_DAT2_DAT2_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::DIV_DDS_DAT3
        constexpr  XDB::REG_ADDR_TYPE DIV_DDS_DAT3 = 0x82;
        constexpr   XDB::REG_MASK_TYPE DIV_DDS_DAT3_DAT3 = 0xffff;
        constexpr   int DIV_DDS_DAT3_DAT3_OFFSET = 0;
        constexpr   int DIV_DDS_DAT3_DAT3_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::DIV_DDS_DAT4
        constexpr  XDB::REG_ADDR_TYPE DIV_DDS_DAT4 = 0x83;
        constexpr   XDB::REG_MASK_TYPE DIV_DDS_DAT4_DAT4 = 0xffff;
        constexpr   int DIV_DDS_DAT4_DAT4_OFFSET = 0;
        constexpr   int DIV_DDS_DAT4_DAT4_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::DIV_DDS_INST
        constexpr  XDB::REG_ADDR_TYPE DIV_DDS_INST = 0x84;
        constexpr   XDB::REG_MASK_TYPE DIV_DDS_INST_RWN = 0x80;
        constexpr   int DIV_DDS_INST_RWN_OFFSET = 7;
        constexpr   int DIV_DDS_INST_RWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIV_DDS_INST_INST_REG = 0x1f;
        constexpr   int DIV_DDS_INST_INST_REG_OFFSET = 0;
        constexpr   int DIV_DDS_INST_INST_REG_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::DIV_DDS_STAT
        constexpr  XDB::REG_ADDR_TYPE DIV_DDS_STAT = 0x85;
        constexpr   XDB::REG_MASK_TYPE DIV_DDS_STAT_STAT = 0x1;
        constexpr   int DIV_DDS_STAT_STAT_OFFSET = 0;
        constexpr   int DIV_DDS_STAT_STAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::DIV_DDS_CTRL
        constexpr  XDB::REG_ADDR_TYPE DIV_DDS_CTRL = 0x86;
        constexpr   XDB::REG_MASK_TYPE DIV_DDS_CTRL_OUTEN = 0x8;
        constexpr   int DIV_DDS_CTRL_OUTEN_OFFSET = 3;
        constexpr   int DIV_DDS_CTRL_OUTEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIV_DDS_CTRL_PS = 0x7;
        constexpr   int DIV_DDS_CTRL_PS_OFFSET = 0;
        constexpr   int DIV_DDS_CTRL_PS_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::DIV_DDS_IORST
        constexpr  XDB::REG_ADDR_TYPE DIV_DDS_IORST = 0x87;
        constexpr   XDB::REG_MASK_TYPE DIV_DDS_IORST_IORST = 0x1;
        constexpr   int DIV_DDS_IORST_IORST_OFFSET = 0;
        constexpr   int DIV_DDS_IORST_IORST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::DIV_DDS_IOUPD
        constexpr  XDB::REG_ADDR_TYPE DIV_DDS_IOUPD = 0x88;
        constexpr   XDB::REG_MASK_TYPE DIV_DDS_IOUPD_IOUPD = 0x1;
        constexpr   int DIV_DDS_IOUPD_IOUPD_OFFSET = 0;
        constexpr   int DIV_DDS_IOUPD_IOUPD_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::FR_DDS_DAT1
        constexpr  XDB::REG_ADDR_TYPE FR_DDS_DAT1 = 0xa0;
        constexpr   XDB::REG_MASK_TYPE FR_DDS_DAT1_DAT1 = 0xffff;
        constexpr   int FR_DDS_DAT1_DAT1_OFFSET = 0;
        constexpr   int FR_DDS_DAT1_DAT1_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::FR_DDS_DAT2
        constexpr  XDB::REG_ADDR_TYPE FR_DDS_DAT2 = 0xa1;
        constexpr   XDB::REG_MASK_TYPE FR_DDS_DAT2_DAT2 = 0xffff;
        constexpr   int FR_DDS_DAT2_DAT2_OFFSET = 0;
        constexpr   int FR_DDS_DAT2_DAT2_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::FR_DDS_DAT3
        constexpr  XDB::REG_ADDR_TYPE FR_DDS_DAT3 = 0xa2;
        constexpr   XDB::REG_MASK_TYPE FR_DDS_DAT3_DAT3 = 0xffff;
        constexpr   int FR_DDS_DAT3_DAT3_OFFSET = 0;
        constexpr   int FR_DDS_DAT3_DAT3_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::FR_DDS_DAT4
        constexpr  XDB::REG_ADDR_TYPE FR_DDS_DAT4 = 0xa3;
        constexpr   XDB::REG_MASK_TYPE FR_DDS_DAT4_DAT4 = 0xffff;
        constexpr   int FR_DDS_DAT4_DAT4_OFFSET = 0;
        constexpr   int FR_DDS_DAT4_DAT4_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::FR_DDS_INST
        constexpr  XDB::REG_ADDR_TYPE FR_DDS_INST = 0xa4;
        constexpr   XDB::REG_MASK_TYPE FR_DDS_INST_INST_RWN = 0x80;
        constexpr   int FR_DDS_INST_INST_RWN_OFFSET = 7;
        constexpr   int FR_DDS_INST_INST_RWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FR_DDS_INST_INST_REG = 0x1f;
        constexpr   int FR_DDS_INST_INST_REG_OFFSET = 0;
        constexpr   int FR_DDS_INST_INST_REG_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::FR_DDS_STAT
        constexpr  XDB::REG_ADDR_TYPE FR_DDS_STAT = 0xa5;
        constexpr   XDB::REG_MASK_TYPE FR_DDS_STAT_STAT = 0x1;
        constexpr   int FR_DDS_STAT_STAT_OFFSET = 0;
        constexpr   int FR_DDS_STAT_STAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::FR_DDS_CTRL
        constexpr  XDB::REG_ADDR_TYPE FR_DDS_CTRL = 0xa6;
        constexpr   XDB::REG_MASK_TYPE FR_DDS_CTRL_OUTEN = 0x8;
        constexpr   int FR_DDS_CTRL_OUTEN_OFFSET = 3;
        constexpr   int FR_DDS_CTRL_OUTEN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FR_DDS_CTRL_PS = 0x7;
        constexpr   int FR_DDS_CTRL_PS_OFFSET = 0;
        constexpr   int FR_DDS_CTRL_PS_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::FR_DDS_IORST
        constexpr  XDB::REG_ADDR_TYPE FR_DDS_IORST = 0xa7;
        constexpr   XDB::REG_MASK_TYPE FR_DDS_IORST_IORST = 0x1;
        constexpr   int FR_DDS_IORST_IORST_OFFSET = 0;
        constexpr   int FR_DDS_IORST_IORST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::FR_DDS_IOUPD
        constexpr  XDB::REG_ADDR_TYPE FR_DDS_IOUPD = 0xa8;
        constexpr   XDB::REG_MASK_TYPE FR_DDS_IOUPD_IOUPD = 0x1;
        constexpr   int FR_DDS_IOUPD_IOUPD_OFFSET = 0;
        constexpr   int FR_DDS_IOUPD_IOUPD_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CPLD1_STAT
        constexpr  XDB::REG_ADDR_TYPE CPLD1_STAT = 0xc0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_STAT_CPLD1_STAT = 0x1;
        constexpr   int CPLD1_STAT_CPLD1_STAT_OFFSET = 0;
        constexpr   int CPLD1_STAT_CPLD1_STAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DUT_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_DUT_RLY = 0xc1;
        constexpr   XDB::REG_MASK_TYPE CH1_DUT_RLY_CON_MTRX_N = 0x80;
        constexpr   int CH1_DUT_RLY_CON_MTRX_N_OFFSET = 7;
        constexpr   int CH1_DUT_RLY_CON_MTRX_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DUT_RLY_CON_MTRX_P = 0x40;
        constexpr   int CH1_DUT_RLY_CON_MTRX_P_OFFSET = 6;
        constexpr   int CH1_DUT_RLY_CON_MTRX_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DUT_RLY_CON_REF_B = 0x20;
        constexpr   int CH1_DUT_RLY_CON_REF_B_OFFSET = 5;
        constexpr   int CH1_DUT_RLY_CON_REF_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DUT_RLY_CON_B_N = 0x10;
        constexpr   int CH1_DUT_RLY_CON_B_N_OFFSET = 4;
        constexpr   int CH1_DUT_RLY_CON_B_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DUT_RLY_CON_B_P = 0x8;
        constexpr   int CH1_DUT_RLY_CON_B_P_OFFSET = 3;
        constexpr   int CH1_DUT_RLY_CON_B_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DUT_RLY_CON_REF_A = 0x4;
        constexpr   int CH1_DUT_RLY_CON_REF_A_OFFSET = 2;
        constexpr   int CH1_DUT_RLY_CON_REF_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DUT_RLY_CON_A_N = 0x2;
        constexpr   int CH1_DUT_RLY_CON_A_N_OFFSET = 1;
        constexpr   int CH1_DUT_RLY_CON_A_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DUT_RLY_CON_A_P = 0x1;
        constexpr   int CH1_DUT_RLY_CON_A_P_OFFSET = 0;
        constexpr   int CH1_DUT_RLY_CON_A_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_ABUS_CAL_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_ABUS_CAL_RLY = 0xc2;
        constexpr   XDB::REG_MASK_TYPE CH1_ABUS_CAL_RLY_CON_CAL_FL_N = 0x10;
        constexpr   int CH1_ABUS_CAL_RLY_CON_CAL_FL_N_OFFSET = 4;
        constexpr   int CH1_ABUS_CAL_RLY_CON_CAL_FL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ABUS_CAL_RLY_CON_CAL_FH_L = 0x8;
        constexpr   int CH1_ABUS_CAL_RLY_CON_CAL_FH_L_OFFSET = 3;
        constexpr   int CH1_ABUS_CAL_RLY_CON_CAL_FH_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ABUS_CAL_RLY_CON_CAL_FH_P = 0x4;
        constexpr   int CH1_ABUS_CAL_RLY_CON_CAL_FH_P_OFFSET = 2;
        constexpr   int CH1_ABUS_CAL_RLY_CON_CAL_FH_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ABUS_CAL_RLY_CON_ANALOG3_N = 0x2;
        constexpr   int CH1_ABUS_CAL_RLY_CON_ANALOG3_N_OFFSET = 1;
        constexpr   int CH1_ABUS_CAL_RLY_CON_ANALOG3_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ABUS_CAL_RLY_CON_ANALOG1_P = 0x1;
        constexpr   int CH1_ABUS_CAL_RLY_CON_ANALOG1_P_OFFSET = 0;
        constexpr   int CH1_ABUS_CAL_RLY_CON_ANALOG1_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEAS_OFFSET_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_MEAS_OFFSET_RLY = 0xc3;
        constexpr   XDB::REG_MASK_TYPE CH1_MEAS_OFFSET_RLY_SEL_LOC_GND_REF = 0x8;
        constexpr   int CH1_MEAS_OFFSET_RLY_SEL_LOC_GND_REF_OFFSET = 3;
        constexpr   int CH1_MEAS_OFFSET_RLY_SEL_LOC_GND_REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEAS_OFFSET_RLY_SEL_ANALOG1_REF = 0x4;
        constexpr   int CH1_MEAS_OFFSET_RLY_SEL_ANALOG1_REF_OFFSET = 2;
        constexpr   int CH1_MEAS_OFFSET_RLY_SEL_ANALOG1_REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEAS_OFFSET_RLY_SEL_EXT_OFS_REF = 0x2;
        constexpr   int CH1_MEAS_OFFSET_RLY_SEL_EXT_OFS_REF_OFFSET = 1;
        constexpr   int CH1_MEAS_OFFSET_RLY_SEL_EXT_OFS_REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEAS_OFFSET_RLY_SEL_INT_OFS_REF = 0x1;
        constexpr   int CH1_MEAS_OFFSET_RLY_SEL_INT_OFS_REF_OFFSET = 0;
        constexpr   int CH1_MEAS_OFFSET_RLY_SEL_INT_OFS_REF_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_ATTEN_3A_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_ATTEN_3A_RLY = 0xc5;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3A_RLY_CON_BYP_N = 0x20;
        constexpr   int CH1_ATTEN_3A_RLY_CON_BYP_N_OFFSET = 5;
        constexpr   int CH1_ATTEN_3A_RLY_CON_BYP_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3A_RLY_CON_BYP_P = 0x10;
        constexpr   int CH1_ATTEN_3A_RLY_CON_BYP_P_OFFSET = 4;
        constexpr   int CH1_ATTEN_3A_RLY_CON_BYP_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3A_RLY_CON_OUTPUT_N = 0x8;
        constexpr   int CH1_ATTEN_3A_RLY_CON_OUTPUT_N_OFFSET = 3;
        constexpr   int CH1_ATTEN_3A_RLY_CON_OUTPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3A_RLY_CON_INPUT_N = 0x4;
        constexpr   int CH1_ATTEN_3A_RLY_CON_INPUT_N_OFFSET = 2;
        constexpr   int CH1_ATTEN_3A_RLY_CON_INPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3A_RLY_CON_OUTPUT_P = 0x2;
        constexpr   int CH1_ATTEN_3A_RLY_CON_OUTPUT_P_OFFSET = 1;
        constexpr   int CH1_ATTEN_3A_RLY_CON_OUTPUT_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3A_RLY_CON_INPUT_P = 0x1;
        constexpr   int CH1_ATTEN_3A_RLY_CON_INPUT_P_OFFSET = 0;
        constexpr   int CH1_ATTEN_3A_RLY_CON_INPUT_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_ATTEN_3B_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_ATTEN_3B_RLY = 0xc6;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3B_RLY_CON_BYP_N = 0x20;
        constexpr   int CH1_ATTEN_3B_RLY_CON_BYP_N_OFFSET = 5;
        constexpr   int CH1_ATTEN_3B_RLY_CON_BYP_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3B_RLY_CON_BYP_P = 0x10;
        constexpr   int CH1_ATTEN_3B_RLY_CON_BYP_P_OFFSET = 4;
        constexpr   int CH1_ATTEN_3B_RLY_CON_BYP_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3B_RLY_CON_OUTPUT_N = 0x8;
        constexpr   int CH1_ATTEN_3B_RLY_CON_OUTPUT_N_OFFSET = 3;
        constexpr   int CH1_ATTEN_3B_RLY_CON_OUTPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3B_RLY_CON_INPUT_N = 0x4;
        constexpr   int CH1_ATTEN_3B_RLY_CON_INPUT_N_OFFSET = 2;
        constexpr   int CH1_ATTEN_3B_RLY_CON_INPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3B_RLY_CON_OUTPUT_P = 0x2;
        constexpr   int CH1_ATTEN_3B_RLY_CON_OUTPUT_P_OFFSET = 1;
        constexpr   int CH1_ATTEN_3B_RLY_CON_OUTPUT_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_3B_RLY_CON_INPUT_P = 0x1;
        constexpr   int CH1_ATTEN_3B_RLY_CON_INPUT_P_OFFSET = 0;
        constexpr   int CH1_ATTEN_3B_RLY_CON_INPUT_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_ATTEN_6C_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_ATTEN_6C_RLY = 0xc7;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_6C_RLY_CON_BYP_N = 0x20;
        constexpr   int CH1_ATTEN_6C_RLY_CON_BYP_N_OFFSET = 5;
        constexpr   int CH1_ATTEN_6C_RLY_CON_BYP_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_6C_RLY_CON_BYP_P = 0x10;
        constexpr   int CH1_ATTEN_6C_RLY_CON_BYP_P_OFFSET = 4;
        constexpr   int CH1_ATTEN_6C_RLY_CON_BYP_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_6C_RLY_CON_OUTPUT_N = 0x8;
        constexpr   int CH1_ATTEN_6C_RLY_CON_OUTPUT_N_OFFSET = 3;
        constexpr   int CH1_ATTEN_6C_RLY_CON_OUTPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_6C_RLY_CON_INPUT_N = 0x4;
        constexpr   int CH1_ATTEN_6C_RLY_CON_INPUT_N_OFFSET = 2;
        constexpr   int CH1_ATTEN_6C_RLY_CON_INPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_6C_RLY_CON_OUTPUT_P = 0x2;
        constexpr   int CH1_ATTEN_6C_RLY_CON_OUTPUT_P_OFFSET = 1;
        constexpr   int CH1_ATTEN_6C_RLY_CON_OUTPUT_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_ATTEN_6C_RLY_CON_INPUT_P = 0x1;
        constexpr   int CH1_ATTEN_6C_RLY_CON_INPUT_P_OFFSET = 0;
        constexpr   int CH1_ATTEN_6C_RLY_CON_INPUT_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_BYPASS_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_BYPASS_RLY = 0xc8;
        constexpr   XDB::REG_MASK_TYPE CH1_BYPASS_RLY_CON_BYP_INPUT_N = 0x8;
        constexpr   int CH1_BYPASS_RLY_CON_BYP_INPUT_N_OFFSET = 3;
        constexpr   int CH1_BYPASS_RLY_CON_BYP_INPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_BYPASS_RLY_CON_BYP_INPUT_P = 0x4;
        constexpr   int CH1_BYPASS_RLY_CON_BYP_INPUT_P_OFFSET = 2;
        constexpr   int CH1_BYPASS_RLY_CON_BYP_INPUT_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_BYPASS_RLY_CON_BYP_OUTPUT_N = 0x2;
        constexpr   int CH1_BYPASS_RLY_CON_BYP_OUTPUT_N_OFFSET = 1;
        constexpr   int CH1_BYPASS_RLY_CON_BYP_OUTPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_BYPASS_RLY_CON_BYP_OUTPUT_P = 0x1;
        constexpr   int CH1_BYPASS_RLY_CON_BYP_OUTPUT_P_OFFSET = 0;
        constexpr   int CH1_BYPASS_RLY_CON_BYP_OUTPUT_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_GAIN_IN_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_GAIN_IN_RLY = 0xc9;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_OFS_X16N = 0x800;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X16N_OFFSET = 11;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X16N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_OFS_X16P = 0x400;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X16P_OFFSET = 10;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X16P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_X16N = 0x200;
        constexpr   int CH1_GAIN_IN_RLY_CON_X16N_OFFSET = 9;
        constexpr   int CH1_GAIN_IN_RLY_CON_X16N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_X16P = 0x100;
        constexpr   int CH1_GAIN_IN_RLY_CON_X16P_OFFSET = 8;
        constexpr   int CH1_GAIN_IN_RLY_CON_X16P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_OFS_X4N = 0x80;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X4N_OFFSET = 7;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X4N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_OFS_X4P = 0x40;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X4P_OFFSET = 6;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X4P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_X4N = 0x20;
        constexpr   int CH1_GAIN_IN_RLY_CON_X4N_OFFSET = 5;
        constexpr   int CH1_GAIN_IN_RLY_CON_X4N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_X4P = 0x10;
        constexpr   int CH1_GAIN_IN_RLY_CON_X4P_OFFSET = 4;
        constexpr   int CH1_GAIN_IN_RLY_CON_X4P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_OFS_X1N = 0x8;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X1N_OFFSET = 3;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X1N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_OFS_X1P = 0x4;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X1P_OFFSET = 2;
        constexpr   int CH1_GAIN_IN_RLY_CON_OFS_X1P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_X1N = 0x2;
        constexpr   int CH1_GAIN_IN_RLY_CON_X1N_OFFSET = 1;
        constexpr   int CH1_GAIN_IN_RLY_CON_X1N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_IN_RLY_CON_X1P = 0x1;
        constexpr   int CH1_GAIN_IN_RLY_CON_X1P_OFFSET = 0;
        constexpr   int CH1_GAIN_IN_RLY_CON_X1P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_SENSE_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_SENSE_RLY = 0xca;
        constexpr   XDB::REG_MASK_TYPE CH1_SENSE_RLY_CON_CAL_LO_GND = 0x10;
        constexpr   int CH1_SENSE_RLY_CON_CAL_LO_GND_OFFSET = 4;
        constexpr   int CH1_SENSE_RLY_CON_CAL_LO_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_SENSE_RLY_CON_CAL_LO_FS = 0x8;
        constexpr   int CH1_SENSE_RLY_CON_CAL_LO_FS_OFFSET = 3;
        constexpr   int CH1_SENSE_RLY_CON_CAL_LO_FS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_SENSE_RLY_CON_CAL_HI_FS = 0x4;
        constexpr   int CH1_SENSE_RLY_CON_CAL_HI_FS_OFFSET = 2;
        constexpr   int CH1_SENSE_RLY_CON_CAL_HI_FS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_SENSE_RLY_CON_A4A3 = 0x2;
        constexpr   int CH1_SENSE_RLY_CON_A4A3_OFFSET = 1;
        constexpr   int CH1_SENSE_RLY_CON_A4A3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_SENSE_RLY_CON_A2A1 = 0x1;
        constexpr   int CH1_SENSE_RLY_CON_A2A1_OFFSET = 0;
        constexpr   int CH1_SENSE_RLY_CON_A2A1_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_COMP_POS_DAC
        constexpr  XDB::REG_ADDR_TYPE CH1_COMP_POS_DAC = 0xcb;
        constexpr   XDB::REG_MASK_TYPE CH1_COMP_POS_DAC_DAC_VAL = 0xffff;
        constexpr   int CH1_COMP_POS_DAC_DAC_VAL_OFFSET = 0;
        constexpr   int CH1_COMP_POS_DAC_DAC_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_COMP_NEG_DAC
        constexpr  XDB::REG_ADDR_TYPE CH1_COMP_NEG_DAC = 0xcc;
        constexpr   XDB::REG_MASK_TYPE CH1_COMP_NEG_DAC_DAC_VAL = 0xffff;
        constexpr   int CH1_COMP_NEG_DAC_DAC_VAL_OFFSET = 0;
        constexpr   int CH1_COMP_NEG_DAC_DAC_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CPLD1_FW_VER
        constexpr  XDB::REG_ADDR_TYPE CPLD1_FW_VER = 0xcf;
        constexpr   XDB::REG_MASK_TYPE CPLD1_FW_VER_RD_FW_VERSION = 0xff;
        constexpr   int CPLD1_FW_VER_RD_FW_VERSION_OFFSET = 0;
        // Definitions for DIGHSB_DIGHSB::CH2_DUT_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_DUT_RLY = 0xd1;
        constexpr   XDB::REG_MASK_TYPE CH2_DUT_RLY_CON_MTRX_N = 0x80;
        constexpr   int CH2_DUT_RLY_CON_MTRX_N_OFFSET = 7;
        constexpr   int CH2_DUT_RLY_CON_MTRX_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DUT_RLY_CON_MTRX_P = 0x40;
        constexpr   int CH2_DUT_RLY_CON_MTRX_P_OFFSET = 6;
        constexpr   int CH2_DUT_RLY_CON_MTRX_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DUT_RLY_CON_REF_B = 0x20;
        constexpr   int CH2_DUT_RLY_CON_REF_B_OFFSET = 5;
        constexpr   int CH2_DUT_RLY_CON_REF_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DUT_RLY_CON_B_N = 0x10;
        constexpr   int CH2_DUT_RLY_CON_B_N_OFFSET = 4;
        constexpr   int CH2_DUT_RLY_CON_B_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DUT_RLY_CON_B_P = 0x8;
        constexpr   int CH2_DUT_RLY_CON_B_P_OFFSET = 3;
        constexpr   int CH2_DUT_RLY_CON_B_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DUT_RLY_CON_REF_A = 0x4;
        constexpr   int CH2_DUT_RLY_CON_REF_A_OFFSET = 2;
        constexpr   int CH2_DUT_RLY_CON_REF_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DUT_RLY_CON_A_N = 0x2;
        constexpr   int CH2_DUT_RLY_CON_A_N_OFFSET = 1;
        constexpr   int CH2_DUT_RLY_CON_A_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DUT_RLY_CON_A_P = 0x1;
        constexpr   int CH2_DUT_RLY_CON_A_P_OFFSET = 0;
        constexpr   int CH2_DUT_RLY_CON_A_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_ABUS_CAL_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_ABUS_CAL_RLY = 0xd2;
        constexpr   XDB::REG_MASK_TYPE CH2_ABUS_CAL_RLY_CON_CAL_FL_N = 0x10;
        constexpr   int CH2_ABUS_CAL_RLY_CON_CAL_FL_N_OFFSET = 4;
        constexpr   int CH2_ABUS_CAL_RLY_CON_CAL_FL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ABUS_CAL_RLY_CON_CAL_FH_N = 0x8;
        constexpr   int CH2_ABUS_CAL_RLY_CON_CAL_FH_N_OFFSET = 3;
        constexpr   int CH2_ABUS_CAL_RLY_CON_CAL_FH_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ABUS_CAL_RLY_CON_CAL_FH_P = 0x4;
        constexpr   int CH2_ABUS_CAL_RLY_CON_CAL_FH_P_OFFSET = 2;
        constexpr   int CH2_ABUS_CAL_RLY_CON_CAL_FH_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ABUS_CAL_RLY_CON_ANALOG3_N = 0x2;
        constexpr   int CH2_ABUS_CAL_RLY_CON_ANALOG3_N_OFFSET = 1;
        constexpr   int CH2_ABUS_CAL_RLY_CON_ANALOG3_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ABUS_CAL_RLY_CON_ANALOG1_P = 0x1;
        constexpr   int CH2_ABUS_CAL_RLY_CON_ANALOG1_P_OFFSET = 0;
        constexpr   int CH2_ABUS_CAL_RLY_CON_ANALOG1_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEAS_OFFSET_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_MEAS_OFFSET_RLY = 0xd3;
        constexpr   XDB::REG_MASK_TYPE CH2_MEAS_OFFSET_RLY_SEL_LOC_GND_REF = 0x8;
        constexpr   int CH2_MEAS_OFFSET_RLY_SEL_LOC_GND_REF_OFFSET = 3;
        constexpr   int CH2_MEAS_OFFSET_RLY_SEL_LOC_GND_REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEAS_OFFSET_RLY_SEL_ANALOG1_REF = 0x4;
        constexpr   int CH2_MEAS_OFFSET_RLY_SEL_ANALOG1_REF_OFFSET = 2;
        constexpr   int CH2_MEAS_OFFSET_RLY_SEL_ANALOG1_REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEAS_OFFSET_RLY_SEL_EXT_OFS_REF = 0x2;
        constexpr   int CH2_MEAS_OFFSET_RLY_SEL_EXT_OFS_REF_OFFSET = 1;
        constexpr   int CH2_MEAS_OFFSET_RLY_SEL_EXT_OFS_REF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEAS_OFFSET_RLY_SEL_INT_OFS_REF = 0x1;
        constexpr   int CH2_MEAS_OFFSET_RLY_SEL_INT_OFS_REF_OFFSET = 0;
        constexpr   int CH2_MEAS_OFFSET_RLY_SEL_INT_OFS_REF_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_ATTEN_3A_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_ATTEN_3A_RLY = 0xd5;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3A_RLY_CON_BYP_N = 0x20;
        constexpr   int CH2_ATTEN_3A_RLY_CON_BYP_N_OFFSET = 5;
        constexpr   int CH2_ATTEN_3A_RLY_CON_BYP_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3A_RLY_CON_BYP_P = 0x10;
        constexpr   int CH2_ATTEN_3A_RLY_CON_BYP_P_OFFSET = 4;
        constexpr   int CH2_ATTEN_3A_RLY_CON_BYP_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3A_RLY_CON_OUTPUT_N = 0x8;
        constexpr   int CH2_ATTEN_3A_RLY_CON_OUTPUT_N_OFFSET = 3;
        constexpr   int CH2_ATTEN_3A_RLY_CON_OUTPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3A_RLY_CON_INPUT_N = 0x4;
        constexpr   int CH2_ATTEN_3A_RLY_CON_INPUT_N_OFFSET = 2;
        constexpr   int CH2_ATTEN_3A_RLY_CON_INPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3A_RLY_CON_OUTPUT_P = 0x2;
        constexpr   int CH2_ATTEN_3A_RLY_CON_OUTPUT_P_OFFSET = 1;
        constexpr   int CH2_ATTEN_3A_RLY_CON_OUTPUT_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3A_RLY_CON_INPUT_P = 0x1;
        constexpr   int CH2_ATTEN_3A_RLY_CON_INPUT_P_OFFSET = 0;
        constexpr   int CH2_ATTEN_3A_RLY_CON_INPUT_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_ATTEN_3B_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_ATTEN_3B_RLY = 0xd6;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3B_RLY_CON_BYP_N = 0x20;
        constexpr   int CH2_ATTEN_3B_RLY_CON_BYP_N_OFFSET = 5;
        constexpr   int CH2_ATTEN_3B_RLY_CON_BYP_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3B_RLY_CON_BYP_P = 0x10;
        constexpr   int CH2_ATTEN_3B_RLY_CON_BYP_P_OFFSET = 4;
        constexpr   int CH2_ATTEN_3B_RLY_CON_BYP_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3B_RLY_CON_OUTPUT_N = 0x8;
        constexpr   int CH2_ATTEN_3B_RLY_CON_OUTPUT_N_OFFSET = 3;
        constexpr   int CH2_ATTEN_3B_RLY_CON_OUTPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3B_RLY_CON_INPUT_N = 0x4;
        constexpr   int CH2_ATTEN_3B_RLY_CON_INPUT_N_OFFSET = 2;
        constexpr   int CH2_ATTEN_3B_RLY_CON_INPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3B_RLY_CON_OUTPUT_P = 0x2;
        constexpr   int CH2_ATTEN_3B_RLY_CON_OUTPUT_P_OFFSET = 1;
        constexpr   int CH2_ATTEN_3B_RLY_CON_OUTPUT_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_3B_RLY_CON_INPUT_P = 0x1;
        constexpr   int CH2_ATTEN_3B_RLY_CON_INPUT_P_OFFSET = 0;
        constexpr   int CH2_ATTEN_3B_RLY_CON_INPUT_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_ATTEN_6C_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_ATTEN_6C_RLY = 0xd7;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_6C_RLY_CON_BYP_N = 0x20;
        constexpr   int CH2_ATTEN_6C_RLY_CON_BYP_N_OFFSET = 5;
        constexpr   int CH2_ATTEN_6C_RLY_CON_BYP_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_6C_RLY_CON_BYP_P = 0x10;
        constexpr   int CH2_ATTEN_6C_RLY_CON_BYP_P_OFFSET = 4;
        constexpr   int CH2_ATTEN_6C_RLY_CON_BYP_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_6C_RLY_CON_OUTPUT_N = 0x8;
        constexpr   int CH2_ATTEN_6C_RLY_CON_OUTPUT_N_OFFSET = 3;
        constexpr   int CH2_ATTEN_6C_RLY_CON_OUTPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_6C_RLY_CON_INPUT_N = 0x4;
        constexpr   int CH2_ATTEN_6C_RLY_CON_INPUT_N_OFFSET = 2;
        constexpr   int CH2_ATTEN_6C_RLY_CON_INPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_6C_RLY_CON_OUTPUT_P = 0x2;
        constexpr   int CH2_ATTEN_6C_RLY_CON_OUTPUT_P_OFFSET = 1;
        constexpr   int CH2_ATTEN_6C_RLY_CON_OUTPUT_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_ATTEN_6C_RLY_CON_INPUT_P = 0x1;
        constexpr   int CH2_ATTEN_6C_RLY_CON_INPUT_P_OFFSET = 0;
        constexpr   int CH2_ATTEN_6C_RLY_CON_INPUT_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_BYPASS_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_BYPASS_RLY = 0xd8;
        constexpr   XDB::REG_MASK_TYPE CH2_BYPASS_RLY_CON_BYP_INPUT_N = 0x8;
        constexpr   int CH2_BYPASS_RLY_CON_BYP_INPUT_N_OFFSET = 3;
        constexpr   int CH2_BYPASS_RLY_CON_BYP_INPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_BYPASS_RLY_CON_BYP_INPUT_P = 0x4;
        constexpr   int CH2_BYPASS_RLY_CON_BYP_INPUT_P_OFFSET = 2;
        constexpr   int CH2_BYPASS_RLY_CON_BYP_INPUT_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_BYPASS_RLY_CON_BYP_OUTPUT_N = 0x2;
        constexpr   int CH2_BYPASS_RLY_CON_BYP_OUTPUT_N_OFFSET = 1;
        constexpr   int CH2_BYPASS_RLY_CON_BYP_OUTPUT_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_BYPASS_RLY_CON_BYP_OUTPUT_P = 0x1;
        constexpr   int CH2_BYPASS_RLY_CON_BYP_OUTPUT_P_OFFSET = 0;
        constexpr   int CH2_BYPASS_RLY_CON_BYP_OUTPUT_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_GAIN_IN_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_GAIN_IN_RLY = 0xd9;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_IN_RLY_CON_OFS_X16N = 0x800;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X16N_OFFSET = 11;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X16N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_IN_RLY_CON_OFS_X16P = 0x400;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X16P_OFFSET = 10;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X16P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_IN_RLY_CON_X16N = 0x200;
        constexpr   int CH2_GAIN_IN_RLY_CON_X16N_OFFSET = 9;
        constexpr   int CH2_GAIN_IN_RLY_CON_X16N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_IN_RLY_CON_X16P = 0x100;
        constexpr   int CH2_GAIN_IN_RLY_CON_X16P_OFFSET = 8;
        constexpr   int CH2_GAIN_IN_RLY_CON_X16P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_IN_RLY_CON_OFS_X4N = 0x80;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X4N_OFFSET = 7;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X4N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_IN_RLY_CON_OFS_X4P = 0x40;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X4P_OFFSET = 6;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X4P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_IN_RLY_CON_X4N = 0x20;
        constexpr   int CH2_GAIN_IN_RLY_CON_X4N_OFFSET = 5;
        constexpr   int CH2_GAIN_IN_RLY_CON_X4N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_IN_RLY_CON_X4P = 0x10;
        constexpr   int CH2_GAIN_IN_RLY_CON_X4P_OFFSET = 4;
        constexpr   int CH2_GAIN_IN_RLY_CON_X4P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_IN_RLY_CON_OFS_X1N = 0x8;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X1N_OFFSET = 3;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X1N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_IN_RLY_CON_OFS_X1P = 0x4;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X1P_OFFSET = 2;
        constexpr   int CH2_GAIN_IN_RLY_CON_OFS_X1P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_IN_RLY_CON_X1N = 0x2;
        constexpr   int CH2_GAIN_IN_RLY_CON_X1N_OFFSET = 1;
        constexpr   int CH2_GAIN_IN_RLY_CON_X1N_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_AC_SENSE_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_AC_SENSE_RLY = 0xda;
        constexpr   XDB::REG_MASK_TYPE CH2_AC_SENSE_RLY_CON_CAL_LO_GND = 0x10;
        constexpr   int CH2_AC_SENSE_RLY_CON_CAL_LO_GND_OFFSET = 4;
        constexpr   int CH2_AC_SENSE_RLY_CON_CAL_LO_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_AC_SENSE_RLY_CON_CAL_LO_FS = 0x8;
        constexpr   int CH2_AC_SENSE_RLY_CON_CAL_LO_FS_OFFSET = 3;
        constexpr   int CH2_AC_SENSE_RLY_CON_CAL_LO_FS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_AC_SENSE_RLY_CON_CAL_HI_FS = 0x4;
        constexpr   int CH2_AC_SENSE_RLY_CON_CAL_HI_FS_OFFSET = 2;
        constexpr   int CH2_AC_SENSE_RLY_CON_CAL_HI_FS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_AC_SENSE_RLY_CON_A4A3 = 0x2;
        constexpr   int CH2_AC_SENSE_RLY_CON_A4A3_OFFSET = 1;
        constexpr   int CH2_AC_SENSE_RLY_CON_A4A3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_AC_SENSE_RLY_CON_A2A1 = 0x1;
        constexpr   int CH2_AC_SENSE_RLY_CON_A2A1_OFFSET = 0;
        constexpr   int CH2_AC_SENSE_RLY_CON_A2A1_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_COMP_POS_DAC
        constexpr  XDB::REG_ADDR_TYPE CH2_COMP_POS_DAC = 0xdb;
        constexpr   XDB::REG_MASK_TYPE CH2_COMP_POS_DAC_DAC_VAL = 0xffff;
        constexpr   int CH2_COMP_POS_DAC_DAC_VAL_OFFSET = 0;
        constexpr   int CH2_COMP_POS_DAC_DAC_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_COMP_NEG_DAC
        constexpr  XDB::REG_ADDR_TYPE CH2_COMP_NEG_DAC = 0xdc;
        constexpr   XDB::REG_MASK_TYPE CH2_COMP_NEG_DAC_DAC_VAL = 0xffff;
        constexpr   int CH2_COMP_NEG_DAC_DAC_VAL_OFFSET = 0;
        constexpr   int CH2_COMP_NEG_DAC_DAC_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CPLD2_STAT
        constexpr  XDB::REG_ADDR_TYPE CPLD2_STAT = 0xe0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_STAT_STAT = 0x1;
        constexpr   int CPLD2_STAT_STAT_OFFSET = 0;
        constexpr   int CPLD2_STAT_STAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_GAIN_OUT_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_GAIN_OUT_RLY = 0xe1;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_OUT_RLY_X16N = 0x20;
        constexpr   int CH1_GAIN_OUT_RLY_X16N_OFFSET = 5;
        constexpr   int CH1_GAIN_OUT_RLY_X16N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_OUT_RLY_X16P = 0x10;
        constexpr   int CH1_GAIN_OUT_RLY_X16P_OFFSET = 4;
        constexpr   int CH1_GAIN_OUT_RLY_X16P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_OUT_RLY_X4N = 0x8;
        constexpr   int CH1_GAIN_OUT_RLY_X4N_OFFSET = 3;
        constexpr   int CH1_GAIN_OUT_RLY_X4N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_OUT_RLY_X4P = 0x4;
        constexpr   int CH1_GAIN_OUT_RLY_X4P_OFFSET = 2;
        constexpr   int CH1_GAIN_OUT_RLY_X4P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_OUT_RLY_X1N = 0x2;
        constexpr   int CH1_GAIN_OUT_RLY_X1N_OFFSET = 1;
        constexpr   int CH1_GAIN_OUT_RLY_X1N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GAIN_OUT_RLY_X1P = 0x1;
        constexpr   int CH1_GAIN_OUT_RLY_X1P_OFFSET = 0;
        constexpr   int CH1_GAIN_OUT_RLY_X1P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_FILTER_IN_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_FILTER_IN_RLY = 0xe2;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_IN_RLY_OUT2FIL_N = 0x200;
        constexpr   int CH1_FILTER_IN_RLY_OUT2FIL_N_OFFSET = 9;
        constexpr   int CH1_FILTER_IN_RLY_OUT2FIL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_IN_RLY_OUT2FIL_P = 0x100;
        constexpr   int CH1_FILTER_IN_RLY_OUT2FIL_P_OFFSET = 8;
        constexpr   int CH1_FILTER_IN_RLY_OUT2FIL_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_IN_RLY_CALIN2FIL_N = 0x80;
        constexpr   int CH1_FILTER_IN_RLY_CALIN2FIL_N_OFFSET = 7;
        constexpr   int CH1_FILTER_IN_RLY_CALIN2FIL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_IN_RLY_CALIN2FIL_P = 0x40;
        constexpr   int CH1_FILTER_IN_RLY_CALIN2FIL_P_OFFSET = 6;
        constexpr   int CH1_FILTER_IN_RLY_CALIN2FIL_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_IN_RLY_SYSIN2FIL_N = 0x20;
        constexpr   int CH1_FILTER_IN_RLY_SYSIN2FIL_N_OFFSET = 5;
        constexpr   int CH1_FILTER_IN_RLY_SYSIN2FIL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_IN_RLY_SYSIN2FIL_P = 0x10;
        constexpr   int CH1_FILTER_IN_RLY_SYSIN2FIL_P_OFFSET = 4;
        constexpr   int CH1_FILTER_IN_RLY_SYSIN2FIL_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_IN_RLY_USERIN2FIL_N = 0x8;
        constexpr   int CH1_FILTER_IN_RLY_USERIN2FIL_N_OFFSET = 3;
        constexpr   int CH1_FILTER_IN_RLY_USERIN2FIL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_IN_RLY_USERIN2FIL_P = 0x4;
        constexpr   int CH1_FILTER_IN_RLY_USERIN2FIL_P_OFFSET = 2;
        constexpr   int CH1_FILTER_IN_RLY_USERIN2FIL_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_IN_RLY_DIFAMP2FIL_N = 0x2;
        constexpr   int CH1_FILTER_IN_RLY_DIFAMP2FIL_N_OFFSET = 1;
        constexpr   int CH1_FILTER_IN_RLY_DIFAMP2FIL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_IN_RLY_DIFAMP2FIL_P = 0x1;
        constexpr   int CH1_FILTER_IN_RLY_DIFAMP2FIL_P_OFFSET = 0;
        constexpr   int CH1_FILTER_IN_RLY_DIFAMP2FIL_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_FILTER_RLY
        constexpr  XDB::REG_ADDR_TYPE CH1_FILTER_RLY = 0xe3;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_OUTPUT_BYP_N = 0x8000;
        constexpr   int CH1_FILTER_RLY_OUTPUT_BYP_N_OFFSET = 15;
        constexpr   int CH1_FILTER_RLY_OUTPUT_BYP_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_INPUT_BYP_N = 0x4000;
        constexpr   int CH1_FILTER_RLY_INPUT_BYP_N_OFFSET = 14;
        constexpr   int CH1_FILTER_RLY_INPUT_BYP_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_OUTPUT_BYP_P = 0x2000;
        constexpr   int CH1_FILTER_RLY_OUTPUT_BYP_P_OFFSET = 13;
        constexpr   int CH1_FILTER_RLY_OUTPUT_BYP_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_INPUT_BYP_P = 0x1000;
        constexpr   int CH1_FILTER_RLY_INPUT_BYP_P_OFFSET = 12;
        constexpr   int CH1_FILTER_RLY_INPUT_BYP_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_OUTPUT_40M_N = 0x800;
        constexpr   int CH1_FILTER_RLY_OUTPUT_40M_N_OFFSET = 11;
        constexpr   int CH1_FILTER_RLY_OUTPUT_40M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_INPUT_40M_N = 0x400;
        constexpr   int CH1_FILTER_RLY_INPUT_40M_N_OFFSET = 10;
        constexpr   int CH1_FILTER_RLY_INPUT_40M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_OUTPUT_40M_P = 0x200;
        constexpr   int CH1_FILTER_RLY_OUTPUT_40M_P_OFFSET = 9;
        constexpr   int CH1_FILTER_RLY_OUTPUT_40M_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_INPUT_40M_P = 0x100;
        constexpr   int CH1_FILTER_RLY_INPUT_40M_P_OFFSET = 8;
        constexpr   int CH1_FILTER_RLY_INPUT_40M_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_OUTPUT_28M_N = 0x80;
        constexpr   int CH1_FILTER_RLY_OUTPUT_28M_N_OFFSET = 7;
        constexpr   int CH1_FILTER_RLY_OUTPUT_28M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_INPUT_28M_N = 0x40;
        constexpr   int CH1_FILTER_RLY_INPUT_28M_N_OFFSET = 6;
        constexpr   int CH1_FILTER_RLY_INPUT_28M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_OUTPUT_28M_P = 0x20;
        constexpr   int CH1_FILTER_RLY_OUTPUT_28M_P_OFFSET = 5;
        constexpr   int CH1_FILTER_RLY_OUTPUT_28M_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_INPUT_28M_P = 0x10;
        constexpr   int CH1_FILTER_RLY_INPUT_28M_P_OFFSET = 4;
        constexpr   int CH1_FILTER_RLY_INPUT_28M_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_OUTPUT_22M_N = 0x8;
        constexpr   int CH1_FILTER_RLY_OUTPUT_22M_N_OFFSET = 3;
        constexpr   int CH1_FILTER_RLY_OUTPUT_22M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_INPUT_22M_N = 0x4;
        constexpr   int CH1_FILTER_RLY_INPUT_22M_N_OFFSET = 2;
        constexpr   int CH1_FILTER_RLY_INPUT_22M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_OUTPUT_22M_P = 0x2;
        constexpr   int CH1_FILTER_RLY_OUTPUT_22M_P_OFFSET = 1;
        constexpr   int CH1_FILTER_RLY_OUTPUT_22M_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_FILTER_RLY_INPUT_22M_P = 0x1;
        constexpr   int CH1_FILTER_RLY_INPUT_22M_P_OFFSET = 0;
        constexpr   int CH1_FILTER_RLY_INPUT_22M_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_GATE_ENABLE
        constexpr  XDB::REG_ADDR_TYPE CH1_GATE_ENABLE = 0xe4;
        constexpr   XDB::REG_MASK_TYPE CH1_GATE_ENABLE_EN_DIF = 0x8;
        constexpr   int CH1_GATE_ENABLE_EN_DIF_OFFSET = 3;
        constexpr   int CH1_GATE_ENABLE_EN_DIF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GATE_ENABLE_EN_X16 = 0x4;
        constexpr   int CH1_GATE_ENABLE_EN_X16_OFFSET = 2;
        constexpr   int CH1_GATE_ENABLE_EN_X16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GATE_ENABLE_EN_X4 = 0x2;
        constexpr   int CH1_GATE_ENABLE_EN_X4_OFFSET = 1;
        constexpr   int CH1_GATE_ENABLE_EN_X4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_GATE_ENABLE_EN_X1 = 0x1;
        constexpr   int CH1_GATE_ENABLE_EN_X1_OFFSET = 0;
        constexpr   int CH1_GATE_ENABLE_EN_X1_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_OFFSET_DAC_REG
        constexpr  XDB::REG_ADDR_TYPE CH1_OFFSET_DAC_REG = 0xe5;
        constexpr   XDB::REG_MASK_TYPE CH1_OFFSET_DAC_REG_DAT = 0xffff;
        constexpr   int CH1_OFFSET_DAC_REG_DAT_OFFSET = 0;
        constexpr   int CH1_OFFSET_DAC_REG_DAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CLK_SELECT
        constexpr  XDB::REG_ADDR_TYPE CLK_SELECT = 0xe6;
        constexpr   XDB::REG_MASK_TYPE CLK_SELECT_CLK_EN = 0x8;
        constexpr   int CLK_SELECT_CLK_EN_OFFSET = 3;
        constexpr   int CLK_SELECT_CLK_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLK_SELECT_EXT_SMP_CLK = 0x4;
        constexpr   int CLK_SELECT_EXT_SMP_CLK_OFFSET = 2;
        constexpr   int CLK_SELECT_EXT_SMP_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLK_SELECT_INT_SMP_CLK = 0x2;
        constexpr   int CLK_SELECT_INT_SMP_CLK_OFFSET = 1;
        constexpr   int CLK_SELECT_INT_SMP_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLK_SELECT_CONV_CLK = 0x1;
        constexpr   int CLK_SELECT_CONV_CLK_OFFSET = 0;
        constexpr   int CLK_SELECT_CONV_CLK_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CLK_DIV
        constexpr  XDB::REG_ADDR_TYPE CLK_DIV = 0xe7;
        constexpr   XDB::REG_MASK_TYPE CLK_DIV_VCO_DIV = 0x38;
        constexpr   int CLK_DIV_VCO_DIV_OFFSET = 3;
        constexpr   int CLK_DIV_VCO_DIV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLK_DIV_CLK_DIV = 0x7;
        constexpr   int CLK_DIV_CLK_DIV_OFFSET = 0;
        constexpr   int CLK_DIV_CLK_DIV_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::TEN_MHZ_SEL
        constexpr  XDB::REG_ADDR_TYPE TEN_MHZ_SEL = 0xe8;
        constexpr   XDB::REG_MASK_TYPE TEN_MHZ_SEL_SEL_10MREF = 0x1;
        constexpr   int TEN_MHZ_SEL_SEL_10MREF_OFFSET = 0;
        constexpr   int TEN_MHZ_SEL_SEL_10MREF_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CPLD2_FW_VER
        constexpr  XDB::REG_ADDR_TYPE CPLD2_FW_VER = 0xef;
        constexpr   XDB::REG_MASK_TYPE CPLD2_FW_VER_RD_FW_VERSION = 0xff;
        constexpr   int CPLD2_FW_VER_RD_FW_VERSION_OFFSET = 0;
        // Definitions for DIGHSB_DIGHSB::CH2_GAIN_OUT_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_GAIN_OUT_RLY = 0xf1;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_OUT_RLY_X16N = 0x20;
        constexpr   int CH2_GAIN_OUT_RLY_X16N_OFFSET = 5;
        constexpr   int CH2_GAIN_OUT_RLY_X16N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_OUT_RLY_X16P = 0x10;
        constexpr   int CH2_GAIN_OUT_RLY_X16P_OFFSET = 4;
        constexpr   int CH2_GAIN_OUT_RLY_X16P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_OUT_RLY_X4N = 0x8;
        constexpr   int CH2_GAIN_OUT_RLY_X4N_OFFSET = 3;
        constexpr   int CH2_GAIN_OUT_RLY_X4N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_OUT_RLY_X4P = 0x4;
        constexpr   int CH2_GAIN_OUT_RLY_X4P_OFFSET = 2;
        constexpr   int CH2_GAIN_OUT_RLY_X4P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_OUT_RLY_X1N = 0x2;
        constexpr   int CH2_GAIN_OUT_RLY_X1N_OFFSET = 1;
        constexpr   int CH2_GAIN_OUT_RLY_X1N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GAIN_OUT_RLY_X1P = 0x1;
        constexpr   int CH2_GAIN_OUT_RLY_X1P_OFFSET = 0;
        constexpr   int CH2_GAIN_OUT_RLY_X1P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_FILTER_IN_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_FILTER_IN_RLY = 0xf2;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_IN_RLY_OUT2FIL_N = 0x200;
        constexpr   int CH2_FILTER_IN_RLY_OUT2FIL_N_OFFSET = 9;
        constexpr   int CH2_FILTER_IN_RLY_OUT2FIL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_IN_RLY_OUT2FIL_P = 0x100;
        constexpr   int CH2_FILTER_IN_RLY_OUT2FIL_P_OFFSET = 8;
        constexpr   int CH2_FILTER_IN_RLY_OUT2FIL_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_IN_RLY_CALIN2FIL_N = 0x80;
        constexpr   int CH2_FILTER_IN_RLY_CALIN2FIL_N_OFFSET = 7;
        constexpr   int CH2_FILTER_IN_RLY_CALIN2FIL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_IN_RLY_CALIN2FIL_P = 0x40;
        constexpr   int CH2_FILTER_IN_RLY_CALIN2FIL_P_OFFSET = 6;
        constexpr   int CH2_FILTER_IN_RLY_CALIN2FIL_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_IN_RLY_SYSIN2FIL_N = 0x20;
        constexpr   int CH2_FILTER_IN_RLY_SYSIN2FIL_N_OFFSET = 5;
        constexpr   int CH2_FILTER_IN_RLY_SYSIN2FIL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_IN_RLY_SYSIN2FIL_P = 0x10;
        constexpr   int CH2_FILTER_IN_RLY_SYSIN2FIL_P_OFFSET = 4;
        constexpr   int CH2_FILTER_IN_RLY_SYSIN2FIL_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_IN_RLY_USERIN2FIL_N = 0x8;
        constexpr   int CH2_FILTER_IN_RLY_USERIN2FIL_N_OFFSET = 3;
        constexpr   int CH2_FILTER_IN_RLY_USERIN2FIL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_IN_RLY_USERIN2FIL_P = 0x4;
        constexpr   int CH2_FILTER_IN_RLY_USERIN2FIL_P_OFFSET = 2;
        constexpr   int CH2_FILTER_IN_RLY_USERIN2FIL_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_IN_RLY_DIFAMP2FIL_N = 0x2;
        constexpr   int CH2_FILTER_IN_RLY_DIFAMP2FIL_N_OFFSET = 1;
        constexpr   int CH2_FILTER_IN_RLY_DIFAMP2FIL_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_IN_RLY_DIFAMP2FIL_P = 0x1;
        constexpr   int CH2_FILTER_IN_RLY_DIFAMP2FIL_P_OFFSET = 0;
        constexpr   int CH2_FILTER_IN_RLY_DIFAMP2FIL_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_FILTER_RLY
        constexpr  XDB::REG_ADDR_TYPE CH2_FILTER_RLY = 0xf3;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_OUTPUT_BYP_N = 0x8000;
        constexpr   int CH2_FILTER_RLY_OUTPUT_BYP_N_OFFSET = 15;
        constexpr   int CH2_FILTER_RLY_OUTPUT_BYP_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_INPUT_BYP_N = 0x4000;
        constexpr   int CH2_FILTER_RLY_INPUT_BYP_N_OFFSET = 14;
        constexpr   int CH2_FILTER_RLY_INPUT_BYP_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_OUTPUT_BYP_P = 0x2000;
        constexpr   int CH2_FILTER_RLY_OUTPUT_BYP_P_OFFSET = 13;
        constexpr   int CH2_FILTER_RLY_OUTPUT_BYP_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_INPUT_BYP_P = 0x1000;
        constexpr   int CH2_FILTER_RLY_INPUT_BYP_P_OFFSET = 12;
        constexpr   int CH2_FILTER_RLY_INPUT_BYP_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_OUTPUT_40M_N = 0x800;
        constexpr   int CH2_FILTER_RLY_OUTPUT_40M_N_OFFSET = 11;
        constexpr   int CH2_FILTER_RLY_OUTPUT_40M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_INPUT_40M_N = 0x400;
        constexpr   int CH2_FILTER_RLY_INPUT_40M_N_OFFSET = 10;
        constexpr   int CH2_FILTER_RLY_INPUT_40M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_OUTPUT_40M_P = 0x200;
        constexpr   int CH2_FILTER_RLY_OUTPUT_40M_P_OFFSET = 9;
        constexpr   int CH2_FILTER_RLY_OUTPUT_40M_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_INPUT_40M_P = 0x100;
        constexpr   int CH2_FILTER_RLY_INPUT_40M_P_OFFSET = 8;
        constexpr   int CH2_FILTER_RLY_INPUT_40M_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_OUTPUT_28M_N = 0x80;
        constexpr   int CH2_FILTER_RLY_OUTPUT_28M_N_OFFSET = 7;
        constexpr   int CH2_FILTER_RLY_OUTPUT_28M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_INPUT_28M_N = 0x40;
        constexpr   int CH2_FILTER_RLY_INPUT_28M_N_OFFSET = 6;
        constexpr   int CH2_FILTER_RLY_INPUT_28M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_OUTPUT_28M_P = 0x20;
        constexpr   int CH2_FILTER_RLY_OUTPUT_28M_P_OFFSET = 5;
        constexpr   int CH2_FILTER_RLY_OUTPUT_28M_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_INPUT_28M_P = 0x10;
        constexpr   int CH2_FILTER_RLY_INPUT_28M_P_OFFSET = 4;
        constexpr   int CH2_FILTER_RLY_INPUT_28M_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_OUTPUT_22M_N = 0x8;
        constexpr   int CH2_FILTER_RLY_OUTPUT_22M_N_OFFSET = 3;
        constexpr   int CH2_FILTER_RLY_OUTPUT_22M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_INPUT_22M_N = 0x4;
        constexpr   int CH2_FILTER_RLY_INPUT_22M_N_OFFSET = 2;
        constexpr   int CH2_FILTER_RLY_INPUT_22M_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_OUTPUT_22M_P = 0x2;
        constexpr   int CH2_FILTER_RLY_OUTPUT_22M_P_OFFSET = 1;
        constexpr   int CH2_FILTER_RLY_OUTPUT_22M_P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_FILTER_RLY_INPUT_22M_P = 0x1;
        constexpr   int CH2_FILTER_RLY_INPUT_22M_P_OFFSET = 0;
        constexpr   int CH2_FILTER_RLY_INPUT_22M_P_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_GATE_ENABLE
        constexpr  XDB::REG_ADDR_TYPE CH2_GATE_ENABLE = 0xf4;
        constexpr   XDB::REG_MASK_TYPE CH2_GATE_ENABLE_EN_DIF = 0x8;
        constexpr   int CH2_GATE_ENABLE_EN_DIF_OFFSET = 3;
        constexpr   int CH2_GATE_ENABLE_EN_DIF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GATE_ENABLE_EN_X16 = 0x4;
        constexpr   int CH2_GATE_ENABLE_EN_X16_OFFSET = 2;
        constexpr   int CH2_GATE_ENABLE_EN_X16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GATE_ENABLE_EN_X4 = 0x2;
        constexpr   int CH2_GATE_ENABLE_EN_X4_OFFSET = 1;
        constexpr   int CH2_GATE_ENABLE_EN_X4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_GATE_ENABLE_EN_X1 = 0x1;
        constexpr   int CH2_GATE_ENABLE_EN_X1_OFFSET = 0;
        constexpr   int CH2_GATE_ENABLE_EN_X1_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_OFFSET_DAC_REG
        constexpr  XDB::REG_ADDR_TYPE CH2_OFFSET_DAC_REG = 0xf5;
        constexpr   XDB::REG_MASK_TYPE CH2_OFFSET_DAC_REG_DAT = 0xffff;
        constexpr   int CH2_OFFSET_DAC_REG_DAT_OFFSET = 0;
        constexpr   int CH2_OFFSET_DAC_REG_DAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMPRT_REGTST
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMPRT_REGTST = 0x100;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMPRT_REGTST_TEST = 0xffff;
        constexpr   int CH1_MEMPRT_REGTST_TEST_OFFSET = 0;
        constexpr   int CH1_MEMPRT_REGTST_TEST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMPRT_DATA
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMPRT_DATA = 0x104;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMPRT_DATA_DAT = 0xffff;
        constexpr   int CH1_MEMPRT_DATA_DAT_OFFSET = 0;
        constexpr   int CH1_MEMPRT_DATA_DAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMPRT_MKR
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMPRT_MKR = 0x105;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMPRT_MKR_DAT = 0xffff;
        constexpr   int CH1_MEMPRT_MKR_DAT_OFFSET = 0;
        constexpr   int CH1_MEMPRT_MKR_DAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMDMA_WR
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMDMA_WR = 0x120;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_WR_WR = 0x1;
        constexpr   int CH1_MEMDMA_WR_WR_OFFSET = 0;
        constexpr   int CH1_MEMDMA_WR_WR_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMDMA_RD
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMDMA_RD = 0x121;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_RD_RD = 0x1;
        constexpr   int CH1_MEMDMA_RD_RD_OFFSET = 0;
        constexpr   int CH1_MEMDMA_RD_RD_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMDMA_TST
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMDMA_TST = 0x122;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_TST_TST = 0x1;
        constexpr   int CH1_MEMDMA_TST_TST_OFFSET = 0;
        constexpr   int CH1_MEMDMA_TST_TST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMDMA_SRC
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMDMA_SRC = 0x123;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_SRC_DSP = 0x1;
        constexpr   int CH1_MEMDMA_SRC_DSP_OFFSET = 0;
        constexpr   int CH1_MEMDMA_SRC_DSP_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMDMA_LEN_L
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMDMA_LEN_L = 0x124;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_LEN_L_LEN_L = 0xffff;
        constexpr   int CH1_MEMDMA_LEN_L_LEN_L_OFFSET = 0;
        constexpr   int CH1_MEMDMA_LEN_L_LEN_L_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMDMA_LEN_H
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMDMA_LEN_H = 0x125;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_LEN_H_LEN_H = 0x1ff;
        constexpr   int CH1_MEMDMA_LEN_H_LEN_H_OFFSET = 0;
        constexpr   int CH1_MEMDMA_LEN_H_LEN_H_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMDMA_ADDR_L
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMDMA_ADDR_L = 0x126;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_ADDR_L_ADDR_L = 0xffff;
        constexpr   int CH1_MEMDMA_ADDR_L_ADDR_L_OFFSET = 0;
        constexpr   int CH1_MEMDMA_ADDR_L_ADDR_L_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMDMA_ADDR_H
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMDMA_ADDR_H = 0x127;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_ADDR_H_ADDR_H = 0xff;
        constexpr   int CH1_MEMDMA_ADDR_H_ADDR_H_OFFSET = 0;
        constexpr   int CH1_MEMDMA_ADDR_H_ADDR_H_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMDMA_STAT
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMDMA_STAT = 0x128;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_STAT_RDY = 0x8000;
        constexpr   int CH1_MEMDMA_STAT_RDY_OFFSET = 15;
        constexpr   int CH1_MEMDMA_STAT_RDY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_STAT_RDF_OVFL = 0x1000;
        constexpr   int CH1_MEMDMA_STAT_RDF_OVFL_OFFSET = 12;
        constexpr   int CH1_MEMDMA_STAT_RDF_OVFL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_STAT_TST_RDF_EMPTY_N = 0x800;
        constexpr   int CH1_MEMDMA_STAT_TST_RDF_EMPTY_N_OFFSET = 11;
        constexpr   int CH1_MEMDMA_STAT_TST_RDF_EMPTY_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_STAT_DSPDAT_RDF_EMPTY_N = 0x400;
        constexpr   int CH1_MEMDMA_STAT_DSPDAT_RDF_EMPTY_N_OFFSET = 10;
        constexpr   int CH1_MEMDMA_STAT_DSPDAT_RDF_EMPTY_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_STAT_MEMPRT_RDF_EMPTY_N = 0x200;
        constexpr   int CH1_MEMDMA_STAT_MEMPRT_RDF_EMPTY_N_OFFSET = 9;
        constexpr   int CH1_MEMDMA_STAT_MEMPRT_RDF_EMPTY_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_STAT_MEMPRT_WDF_EMPTY = 0x100;
        constexpr   int CH1_MEMDMA_STAT_MEMPRT_WDF_EMPTY_OFFSET = 8;
        constexpr   int CH1_MEMDMA_STAT_MEMPRT_WDF_EMPTY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_STAT_MEM_RDF_OVFL = 0x8;
        constexpr   int CH1_MEMDMA_STAT_MEM_RDF_OVFL_OFFSET = 3;
        constexpr   int CH1_MEMDMA_STAT_MEM_RDF_OVFL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_STAT_MEM_RDF_EMPTY_N = 0x4;
        constexpr   int CH1_MEMDMA_STAT_MEM_RDF_EMPTY_N_OFFSET = 2;
        constexpr   int CH1_MEMDMA_STAT_MEM_RDF_EMPTY_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_STAT_MEM_WDF_EMPTY_N = 0x2;
        constexpr   int CH1_MEMDMA_STAT_MEM_WDF_EMPTY_N_OFFSET = 1;
        constexpr   int CH1_MEMDMA_STAT_MEM_WDF_EMPTY_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_STAT_MEM_ACF_EMPTY_N = 0x1;
        constexpr   int CH1_MEMDMA_STAT_MEM_ACF_EMPTY_N_OFFSET = 0;
        constexpr   int CH1_MEMDMA_STAT_MEM_ACF_EMPTY_N_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMDMA_DELAY
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMDMA_DELAY = 0x129;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_DELAY_TAP_COUNT1 = 0x3f00;
        constexpr   int CH1_MEMDMA_DELAY_TAP_COUNT1_OFFSET = 8;
        constexpr   int CH1_MEMDMA_DELAY_TAP_COUNT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_DELAY_TAP_COUNT0 = 0x3f;
        constexpr   int CH1_MEMDMA_DELAY_TAP_COUNT0_OFFSET = 0;
        constexpr   int CH1_MEMDMA_DELAY_TAP_COUNT0_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_MEMDMA_RST
        constexpr  XDB::REG_ADDR_TYPE CH1_MEMDMA_RST = 0x12a;
        constexpr   XDB::REG_MASK_TYPE CH1_MEMDMA_RST_RST = 0x1;
        constexpr   int CH1_MEMDMA_RST_RST_OFFSET = 0;
        constexpr   int CH1_MEMDMA_RST_RST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_REGTST
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_REGTST = 0x140;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_REGTST_TEST = 0xffff;
        constexpr   int CH1_DSPDMA_REGTST_TEST_OFFSET = 0;
        constexpr   int CH1_DSPDMA_REGTST_TEST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_STAT
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_STAT = 0x141;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_STAT_STAT = 0x700;
        constexpr   int CH1_DSPDMA_STAT_STAT_OFFSET = 8;
        constexpr   int CH1_DSPDMA_STAT_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_STAT_RDY = 0x1;
        constexpr   int CH1_DSPDMA_STAT_RDY_OFFSET = 0;
        constexpr   int CH1_DSPDMA_STAT_RDY_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_RST
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_RST = 0x142;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_RST_RST = 0x1;
        constexpr   int CH1_DSPDMA_RST_RST_OFFSET = 0;
        constexpr   int CH1_DSPDMA_RST_RST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_MODE
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_MODE = 0x143;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_MODE_MODE = 0x1;
        constexpr   int CH1_DSPDMA_MODE_MODE_OFFSET = 0;
        constexpr   int CH1_DSPDMA_MODE_MODE_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_SYN_ENA
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_SYN_ENA = 0x144;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_SYN_ENA_SLAVE_STOP = 0x20;
        constexpr   int CH1_DSPDMA_SYN_ENA_SLAVE_STOP_OFFSET = 5;
        constexpr   int CH1_DSPDMA_SYN_ENA_SLAVE_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_SYN_ENA_SLAVE_TRIG = 0x10;
        constexpr   int CH1_DSPDMA_SYN_ENA_SLAVE_TRIG_OFFSET = 4;
        constexpr   int CH1_DSPDMA_SYN_ENA_SLAVE_TRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_SYN_ENA_SLAVE_ARM = 0x8;
        constexpr   int CH1_DSPDMA_SYN_ENA_SLAVE_ARM_OFFSET = 3;
        constexpr   int CH1_DSPDMA_SYN_ENA_SLAVE_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_SYN_ENA_SYNC_EN_STOP = 0x4;
        constexpr   int CH1_DSPDMA_SYN_ENA_SYNC_EN_STOP_OFFSET = 2;
        constexpr   int CH1_DSPDMA_SYN_ENA_SYNC_EN_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_SYN_ENA_SYNC_EN_TRIG = 0x2;
        constexpr   int CH1_DSPDMA_SYN_ENA_SYNC_EN_TRIG_OFFSET = 1;
        constexpr   int CH1_DSPDMA_SYN_ENA_SYNC_EN_TRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_SYN_ENA_SYNC_EN_ARM = 0x1;
        constexpr   int CH1_DSPDMA_SYN_ENA_SYNC_EN_ARM_OFFSET = 0;
        constexpr   int CH1_DSPDMA_SYN_ENA_SYNC_EN_ARM_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_SYN_SEL_ARM
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_SYN_SEL_ARM = 0x145;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_SYN_SEL_ARM_SYN_SEL_ARM = 0xff;
        constexpr   int CH1_DSPDMA_SYN_SEL_ARM_SYN_SEL_ARM_OFFSET = 0;
        constexpr   int CH1_DSPDMA_SYN_SEL_ARM_SYN_SEL_ARM_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_SYN_SEL_TRIG
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_SYN_SEL_TRIG = 0x146;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_SYN_SEL_TRIG_SYN_SEL_TRIG = 0xff;
        constexpr   int CH1_DSPDMA_SYN_SEL_TRIG_SYN_SEL_TRIG_OFFSET = 0;
        constexpr   int CH1_DSPDMA_SYN_SEL_TRIG_SYN_SEL_TRIG_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_SYN_SEL_STOP
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_SYN_SEL_STOP = 0x147;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_SYN_SEL_STOP_SYN_SEL_STOP = 0xff;
        constexpr   int CH1_DSPDMA_SYN_SEL_STOP_SYN_SEL_STOP_OFFSET = 0;
        constexpr   int CH1_DSPDMA_SYN_SEL_STOP_SYN_SEL_STOP_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_CPU_ARM
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_CPU_ARM = 0x148;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_CPU_ARM_CPU_ARM = 0x1;
        constexpr   int CH1_DSPDMA_CPU_ARM_CPU_ARM_OFFSET = 0;
        constexpr   int CH1_DSPDMA_CPU_ARM_CPU_ARM_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_CPU_TRIG
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_CPU_TRIG = 0x149;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_CPU_TRIG_CPU_TRIG = 0x1;
        constexpr   int CH1_DSPDMA_CPU_TRIG_CPU_TRIG_OFFSET = 0;
        constexpr   int CH1_DSPDMA_CPU_TRIG_CPU_TRIG_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_CPU_STOP
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_CPU_STOP = 0x14a;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_CPU_STOP_CPU_STOP = 0x1;
        constexpr   int CH1_DSPDMA_CPU_STOP_CPU_STOP_OFFSET = 0;
        constexpr   int CH1_DSPDMA_CPU_STOP_CPU_STOP_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_SMP_LEN_H
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_SMP_LEN_H = 0x14b;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_SMP_LEN_H_SMP_LEN_H = 0xff;
        constexpr   int CH1_DSPDMA_SMP_LEN_H_SMP_LEN_H_OFFSET = 0;
        constexpr   int CH1_DSPDMA_SMP_LEN_H_SMP_LEN_H_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_SMP_LEN_L
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_SMP_LEN_L = 0x14c;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_SMP_LEN_L_SMP_LEN_L = 0xffff;
        constexpr   int CH1_DSPDMA_SMP_LEN_L_SMP_LEN_L_OFFSET = 0;
        constexpr   int CH1_DSPDMA_SMP_LEN_L_SMP_LEN_L_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_LOOP_LEN
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_LOOP_LEN = 0x14d;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_LOOP_LEN_LOOP_LEN = 0xffff;
        constexpr   int CH1_DSPDMA_LOOP_LEN_LOOP_LEN_OFFSET = 0;
        constexpr   int CH1_DSPDMA_LOOP_LEN_LOOP_LEN_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_LOOP_CNT
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_LOOP_CNT = 0x14e;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_LOOP_CNT_LOOP_CNT = 0xffff;
        constexpr   int CH1_DSPDMA_LOOP_CNT_LOOP_CNT_OFFSET = 0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDMA_PCD_VAL
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDMA_PCD_VAL = 0x14f;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDMA_PCD_VAL_PCD_VAL = 0xfff;
        constexpr   int CH1_DSPDMA_PCD_VAL_PCD_VAL_OFFSET = 0;
        constexpr   int CH1_DSPDMA_PCD_VAL_PCD_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_REGTST
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_REGTST = 0x160;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_REGTST_TEST = 0xffff;
        constexpr   int CH1_DSPDAT_REGTST_TEST_OFFSET = 0;
        constexpr   int CH1_DSPDAT_REGTST_TEST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_STAT
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_STAT = 0x161;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_STAT_ADC_OR = 0x1;
        constexpr   int CH1_DSPDAT_STAT_ADC_OR_OFFSET = 0;
        constexpr   int CH1_DSPDAT_STAT_ADC_OR_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_ADC
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_ADC = 0x163;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_ADC_ADC_DATA = 0xfffc;
        constexpr   int CH1_DSPDAT_ADC_ADC_DATA_OFFSET = 2;
        constexpr   int CH1_DSPDAT_ADC_ADC_DATA_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_TUNE_W0
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_TUNE_W0 = 0x164;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_TUNE_W0_VAL = 0xffff;
        constexpr   int CH1_DSPDAT_TUNE_W0_VAL_OFFSET = 0;
        constexpr   int CH1_DSPDAT_TUNE_W0_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_TUNE_W1
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_TUNE_W1 = 0x165;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_TUNE_W1_VAL = 0xffff;
        constexpr   int CH1_DSPDAT_TUNE_W1_VAL_OFFSET = 0;
        constexpr   int CH1_DSPDAT_TUNE_W1_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_TUNE_W2
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_TUNE_W2 = 0x166;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_TUNE_W2_VAL = 0xffff;
        constexpr   int CH1_DSPDAT_TUNE_W2_VAL_OFFSET = 0;
        constexpr   int CH1_DSPDAT_TUNE_W2_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_MODE
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_MODE = 0x167;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_MODE_DEC = 0x1c;
        constexpr   int CH1_DSPDAT_MODE_DEC_OFFSET = 2;
        constexpr   int CH1_DSPDAT_MODE_DEC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_MODE_CPLX = 0x2;
        constexpr   int CH1_DSPDAT_MODE_CPLX_OFFSET = 1;
        constexpr   int CH1_DSPDAT_MODE_CPLX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_MODE_FORMAT = 0x1;
        constexpr   int CH1_DSPDAT_MODE_FORMAT_OFFSET = 0;
        constexpr   int CH1_DSPDAT_MODE_FORMAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_NUM_AVG
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_NUM_AVG = 0x168;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_NUM_AVG_VAL = 0x7ff;
        constexpr   int CH1_DSPDAT_NUM_AVG_VAL_OFFSET = 0;
        constexpr   int CH1_DSPDAT_NUM_AVG_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_UTP_LEN_H
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_UTP_LEN_H = 0x169;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_UTP_LEN_H_VAL = 0x7;
        constexpr   int CH1_DSPDAT_UTP_LEN_H_VAL_OFFSET = 0;
        constexpr   int CH1_DSPDAT_UTP_LEN_H_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_UTP_LEN_L
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_UTP_LEN_L = 0x16a;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_UTP_LEN_L_VAL = 0xffff;
        constexpr   int CH1_DSPDAT_UTP_LEN_L_VAL_OFFSET = 0;
        constexpr   int CH1_DSPDAT_UTP_LEN_L_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_UTP_PCD_VAL
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_UTP_PCD_VAL = 0x16b;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_UTP_PCD_VAL_VAL = 0xfff;
        constexpr   int CH1_DSPDAT_UTP_PCD_VAL_VAL_OFFSET = 0;
        constexpr   int CH1_DSPDAT_UTP_PCD_VAL_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_DSPCNTA
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_DSPCNTA = 0x16c;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_DSPCNTA_VAL = 0xffff;
        constexpr   int CH1_DSPDAT_DSPCNTA_VAL_OFFSET = 0;
        constexpr   int CH1_DSPDAT_DSPCNTA_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH1_DSPDAT_DSPCNTB
        constexpr  XDB::REG_ADDR_TYPE CH1_DSPDAT_DSPCNTB = 0x16d;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_DSPCNTB_MODE_WE = 0x8000;
        constexpr   int CH1_DSPDAT_DSPCNTB_MODE_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_DSPCNTB_EN = 0x4000;
        constexpr   int CH1_DSPDAT_DSPCNTB_EN_OFFSET = 14;
        constexpr   int CH1_DSPDAT_DSPCNTB_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_DSPCNTB_MODE = 0x2000;
        constexpr   int CH1_DSPDAT_DSPCNTB_MODE_OFFSET = 13;
        constexpr   int CH1_DSPDAT_DSPCNTB_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_DSPCNTB_VAL_WE = 0x1000;
        constexpr   int CH1_DSPDAT_DSPCNTB_VAL_WE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE CH1_DSPDAT_DSPCNTB_VAL = 0xfff;
        constexpr   int CH1_DSPDAT_DSPCNTB_VAL_OFFSET = 0;
        constexpr   int CH1_DSPDAT_DSPCNTB_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMPRT_REGTST
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMPRT_REGTST = 0x180;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMPRT_REGTST_TEST = 0xffff;
        constexpr   int CH2_MEMPRT_REGTST_TEST_OFFSET = 0;
        constexpr   int CH2_MEMPRT_REGTST_TEST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMPRT_DATA
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMPRT_DATA = 0x184;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMPRT_DATA_DAT = 0xffff;
        constexpr   int CH2_MEMPRT_DATA_DAT_OFFSET = 0;
        constexpr   int CH2_MEMPRT_DATA_DAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMPRT_MKR
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMPRT_MKR = 0x185;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMPRT_MKR_DAT = 0xffff;
        constexpr   int CH2_MEMPRT_MKR_DAT_OFFSET = 0;
        constexpr   int CH2_MEMPRT_MKR_DAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMDMA_WR
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMDMA_WR = 0x1a0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_WR_WR = 0x1;
        constexpr   int CH2_MEMDMA_WR_WR_OFFSET = 0;
        constexpr   int CH2_MEMDMA_WR_WR_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMDMA_RD
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMDMA_RD = 0x1a1;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_RD_RD = 0x1;
        constexpr   int CH2_MEMDMA_RD_RD_OFFSET = 0;
        constexpr   int CH2_MEMDMA_RD_RD_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMDMA_TST
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMDMA_TST = 0x1a2;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_TST_TST = 0x1;
        constexpr   int CH2_MEMDMA_TST_TST_OFFSET = 0;
        constexpr   int CH2_MEMDMA_TST_TST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMDMA_SRC
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMDMA_SRC = 0x1a3;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_SRC_DSP = 0x1;
        constexpr   int CH2_MEMDMA_SRC_DSP_OFFSET = 0;
        constexpr   int CH2_MEMDMA_SRC_DSP_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMDMA_LEN_L
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMDMA_LEN_L = 0x1a4;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_LEN_L_LEN_L = 0xffff;
        constexpr   int CH2_MEMDMA_LEN_L_LEN_L_OFFSET = 0;
        constexpr   int CH2_MEMDMA_LEN_L_LEN_L_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMDMA_LEN_H
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMDMA_LEN_H = 0x1a5;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_LEN_H_LEN_H = 0x1ff;
        constexpr   int CH2_MEMDMA_LEN_H_LEN_H_OFFSET = 0;
        constexpr   int CH2_MEMDMA_LEN_H_LEN_H_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMDMA_ADDR_L
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMDMA_ADDR_L = 0x1a6;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_ADDR_L_ADDR_L = 0xffff;
        constexpr   int CH2_MEMDMA_ADDR_L_ADDR_L_OFFSET = 0;
        constexpr   int CH2_MEMDMA_ADDR_L_ADDR_L_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMDMA_ADDR_H
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMDMA_ADDR_H = 0x1a7;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_ADDR_H_ADDR_H = 0xff;
        constexpr   int CH2_MEMDMA_ADDR_H_ADDR_H_OFFSET = 0;
        constexpr   int CH2_MEMDMA_ADDR_H_ADDR_H_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMDMA_STAT
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMDMA_STAT = 0x1a8;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_STAT_RDY = 0x8000;
        constexpr   int CH2_MEMDMA_STAT_RDY_OFFSET = 15;
        constexpr   int CH2_MEMDMA_STAT_RDY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_STAT_RDF_OVFL = 0x1000;
        constexpr   int CH2_MEMDMA_STAT_RDF_OVFL_OFFSET = 12;
        constexpr   int CH2_MEMDMA_STAT_RDF_OVFL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_STAT_TST_RDF_EMPTY_N = 0x800;
        constexpr   int CH2_MEMDMA_STAT_TST_RDF_EMPTY_N_OFFSET = 11;
        constexpr   int CH2_MEMDMA_STAT_TST_RDF_EMPTY_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_STAT_DSPDAT_RDF_EMPTY_N = 0x400;
        constexpr   int CH2_MEMDMA_STAT_DSPDAT_RDF_EMPTY_N_OFFSET = 10;
        constexpr   int CH2_MEMDMA_STAT_DSPDAT_RDF_EMPTY_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_STAT_MEMPRT_RDF_EMPTY_N = 0x200;
        constexpr   int CH2_MEMDMA_STAT_MEMPRT_RDF_EMPTY_N_OFFSET = 9;
        constexpr   int CH2_MEMDMA_STAT_MEMPRT_RDF_EMPTY_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_STAT_MEMPRT_WDF_EMPTY = 0x100;
        constexpr   int CH2_MEMDMA_STAT_MEMPRT_WDF_EMPTY_OFFSET = 8;
        constexpr   int CH2_MEMDMA_STAT_MEMPRT_WDF_EMPTY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_STAT_MEM_RDF_OVFL = 0x8;
        constexpr   int CH2_MEMDMA_STAT_MEM_RDF_OVFL_OFFSET = 3;
        constexpr   int CH2_MEMDMA_STAT_MEM_RDF_OVFL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_STAT_MEM_RDF_EMPTY_N = 0x4;
        constexpr   int CH2_MEMDMA_STAT_MEM_RDF_EMPTY_N_OFFSET = 2;
        constexpr   int CH2_MEMDMA_STAT_MEM_RDF_EMPTY_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_STAT_MEM_WDF_EMPTY_N = 0x2;
        constexpr   int CH2_MEMDMA_STAT_MEM_WDF_EMPTY_N_OFFSET = 1;
        constexpr   int CH2_MEMDMA_STAT_MEM_WDF_EMPTY_N_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_STAT_MEM_ACF_EMPTY_N = 0x1;
        constexpr   int CH2_MEMDMA_STAT_MEM_ACF_EMPTY_N_OFFSET = 0;
        constexpr   int CH2_MEMDMA_STAT_MEM_ACF_EMPTY_N_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMDMA_DELAY
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMDMA_DELAY = 0x1a9;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_DELAY_TAP_COUNT1 = 0x3f00;
        constexpr   int CH2_MEMDMA_DELAY_TAP_COUNT1_OFFSET = 8;
        constexpr   int CH2_MEMDMA_DELAY_TAP_COUNT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_DELAY_TAP_COUNT0 = 0x3f;
        constexpr   int CH2_MEMDMA_DELAY_TAP_COUNT0_OFFSET = 0;
        constexpr   int CH2_MEMDMA_DELAY_TAP_COUNT0_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_MEMDMA_RST
        constexpr  XDB::REG_ADDR_TYPE CH2_MEMDMA_RST = 0x1aa;
        constexpr   XDB::REG_MASK_TYPE CH2_MEMDMA_RST_RST = 0x1;
        constexpr   int CH2_MEMDMA_RST_RST_OFFSET = 0;
        constexpr   int CH2_MEMDMA_RST_RST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_REGTST
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_REGTST = 0x1c0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_REGTST_TEST = 0xffff;
        constexpr   int CH2_DSPDMA_REGTST_TEST_OFFSET = 0;
        constexpr   int CH2_DSPDMA_REGTST_TEST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_STAT
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_STAT = 0x1c1;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_STAT_STAT = 0x700;
        constexpr   int CH2_DSPDMA_STAT_STAT_OFFSET = 8;
        constexpr   int CH2_DSPDMA_STAT_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_STAT_RDY = 0x1;
        constexpr   int CH2_DSPDMA_STAT_RDY_OFFSET = 0;
        constexpr   int CH2_DSPDMA_STAT_RDY_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_RST
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_RST = 0x1c2;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_RST_RST = 0x1;
        constexpr   int CH2_DSPDMA_RST_RST_OFFSET = 0;
        constexpr   int CH2_DSPDMA_RST_RST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_MODE
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_MODE = 0x1c3;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_MODE_MODE = 0x1;
        constexpr   int CH2_DSPDMA_MODE_MODE_OFFSET = 0;
        constexpr   int CH2_DSPDMA_MODE_MODE_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_SYN_ENA
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_SYN_ENA = 0x1c4;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_SYN_ENA_SLAVE_STOP = 0x20;
        constexpr   int CH2_DSPDMA_SYN_ENA_SLAVE_STOP_OFFSET = 5;
        constexpr   int CH2_DSPDMA_SYN_ENA_SLAVE_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_SYN_ENA_SLAVE_TRIG = 0x10;
        constexpr   int CH2_DSPDMA_SYN_ENA_SLAVE_TRIG_OFFSET = 4;
        constexpr   int CH2_DSPDMA_SYN_ENA_SLAVE_TRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_SYN_ENA_SLAVE_ARM = 0x8;
        constexpr   int CH2_DSPDMA_SYN_ENA_SLAVE_ARM_OFFSET = 3;
        constexpr   int CH2_DSPDMA_SYN_ENA_SLAVE_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_SYN_ENA_SYNC_EN_STOP = 0x4;
        constexpr   int CH2_DSPDMA_SYN_ENA_SYNC_EN_STOP_OFFSET = 2;
        constexpr   int CH2_DSPDMA_SYN_ENA_SYNC_EN_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_SYN_ENA_SYNC_EN_TRIG = 0x2;
        constexpr   int CH2_DSPDMA_SYN_ENA_SYNC_EN_TRIG_OFFSET = 1;
        constexpr   int CH2_DSPDMA_SYN_ENA_SYNC_EN_TRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_SYN_ENA_SYNC_EN_ARM = 0x1;
        constexpr   int CH2_DSPDMA_SYN_ENA_SYNC_EN_ARM_OFFSET = 0;
        constexpr   int CH2_DSPDMA_SYN_ENA_SYNC_EN_ARM_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_SYN_SEL_ARM
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_SYN_SEL_ARM = 0x1c5;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_SYN_SEL_ARM_SYN_SEL_ARM = 0xff;
        constexpr   int CH2_DSPDMA_SYN_SEL_ARM_SYN_SEL_ARM_OFFSET = 0;
        constexpr   int CH2_DSPDMA_SYN_SEL_ARM_SYN_SEL_ARM_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_SYN_SEL_TRIG
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_SYN_SEL_TRIG = 0x1c6;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_SYN_SEL_TRIG_SYN_SEL_TRIG = 0xff;
        constexpr   int CH2_DSPDMA_SYN_SEL_TRIG_SYN_SEL_TRIG_OFFSET = 0;
        constexpr   int CH2_DSPDMA_SYN_SEL_TRIG_SYN_SEL_TRIG_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_SYN_SEL_STOP
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_SYN_SEL_STOP = 0x1c7;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_SYN_SEL_STOP_SYN_SEL_STOP = 0xff;
        constexpr   int CH2_DSPDMA_SYN_SEL_STOP_SYN_SEL_STOP_OFFSET = 0;
        constexpr   int CH2_DSPDMA_SYN_SEL_STOP_SYN_SEL_STOP_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_CPU_ARM
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_CPU_ARM = 0x1c8;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_CPU_ARM_CPU_ARM = 0x1;
        constexpr   int CH2_DSPDMA_CPU_ARM_CPU_ARM_OFFSET = 0;
        constexpr   int CH2_DSPDMA_CPU_ARM_CPU_ARM_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_CPU_TRIG
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_CPU_TRIG = 0x1c9;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_CPU_TRIG_CPU_TRIG = 0x1;
        constexpr   int CH2_DSPDMA_CPU_TRIG_CPU_TRIG_OFFSET = 0;
        constexpr   int CH2_DSPDMA_CPU_TRIG_CPU_TRIG_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_CPU_STOP
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_CPU_STOP = 0x1ca;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_CPU_STOP_CPU_STOP = 0x1;
        constexpr   int CH2_DSPDMA_CPU_STOP_CPU_STOP_OFFSET = 0;
        constexpr   int CH2_DSPDMA_CPU_STOP_CPU_STOP_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_SMP_LEN_H
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_SMP_LEN_H = 0x1cb;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_SMP_LEN_H_SMP_LEN_H = 0xff;
        constexpr   int CH2_DSPDMA_SMP_LEN_H_SMP_LEN_H_OFFSET = 0;
        constexpr   int CH2_DSPDMA_SMP_LEN_H_SMP_LEN_H_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_SMP_LEN_L
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_SMP_LEN_L = 0x1cc;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_SMP_LEN_L_SMP_LEN_L = 0xffff;
        constexpr   int CH2_DSPDMA_SMP_LEN_L_SMP_LEN_L_OFFSET = 0;
        constexpr   int CH2_DSPDMA_SMP_LEN_L_SMP_LEN_L_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_LOOP_LEN
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_LOOP_LEN = 0x1cd;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_LOOP_LEN_LOOP_LEN = 0xffff;
        constexpr   int CH2_DSPDMA_LOOP_LEN_LOOP_LEN_OFFSET = 0;
        constexpr   int CH2_DSPDMA_LOOP_LEN_LOOP_LEN_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_LOOP_CNT
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_LOOP_CNT = 0x1ce;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_LOOP_CNT_LOOP_CNT = 0xffff;
        constexpr   int CH2_DSPDMA_LOOP_CNT_LOOP_CNT_OFFSET = 0;
        constexpr   int CH2_DSPDMA_LOOP_CNT_LOOP_CNT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDMA_PCD_VAL
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDMA_PCD_VAL = 0x1cf;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDMA_PCD_VAL_PCD_VAL = 0xfff;
        constexpr   int CH2_DSPDMA_PCD_VAL_PCD_VAL_OFFSET = 0;
        constexpr   int CH2_DSPDMA_PCD_VAL_PCD_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_REGTST
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_REGTST = 0x1e0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_REGTST_TEST = 0xffff;
        constexpr   int CH2_DSPDAT_REGTST_TEST_OFFSET = 0;
        constexpr   int CH2_DSPDAT_REGTST_TEST_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_STAT
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_STAT = 0x1e1;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_STAT_ADC_OR = 0x1;
        constexpr   int CH2_DSPDAT_STAT_ADC_OR_OFFSET = 0;
        constexpr   int CH2_DSPDAT_STAT_ADC_OR_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_ADC
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_ADC = 0x1e3;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_ADC_ADC_DATA = 0xfffc;
        constexpr   int CH2_DSPDAT_ADC_ADC_DATA_OFFSET = 2;
        constexpr   int CH2_DSPDAT_ADC_ADC_DATA_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_TUNE_W0
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_TUNE_W0 = 0x1e4;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_TUNE_W0_VAL = 0xffff;
        constexpr   int CH2_DSPDAT_TUNE_W0_VAL_OFFSET = 0;
        constexpr   int CH2_DSPDAT_TUNE_W0_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_TUNE_W1
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_TUNE_W1 = 0x1e5;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_TUNE_W1_VAL = 0xffff;
        constexpr   int CH2_DSPDAT_TUNE_W1_VAL_OFFSET = 0;
        constexpr   int CH2_DSPDAT_TUNE_W1_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_TUNE_W2
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_TUNE_W2 = 0x1e6;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_TUNE_W2_VAL = 0xffff;
        constexpr   int CH2_DSPDAT_TUNE_W2_VAL_OFFSET = 0;
        constexpr   int CH2_DSPDAT_TUNE_W2_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_MODE
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_MODE = 0x1e7;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_MODE_DEC = 0x1c;
        constexpr   int CH2_DSPDAT_MODE_DEC_OFFSET = 2;
        constexpr   int CH2_DSPDAT_MODE_DEC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_MODE_CPLX = 0x2;
        constexpr   int CH2_DSPDAT_MODE_CPLX_OFFSET = 1;
        constexpr   int CH2_DSPDAT_MODE_CPLX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_MODE_FORMAT = 0x1;
        constexpr   int CH2_DSPDAT_MODE_FORMAT_OFFSET = 0;
        constexpr   int CH2_DSPDAT_MODE_FORMAT_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_NUM_AVG
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_NUM_AVG = 0x1e8;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_NUM_AVG_VAL = 0x7ff;
        constexpr   int CH2_DSPDAT_NUM_AVG_VAL_OFFSET = 0;
        constexpr   int CH2_DSPDAT_NUM_AVG_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_UTP_LEN_H
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_UTP_LEN_H = 0x1e9;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_UTP_LEN_H_VAL = 0x7;
        constexpr   int CH2_DSPDAT_UTP_LEN_H_VAL_OFFSET = 0;
        constexpr   int CH2_DSPDAT_UTP_LEN_H_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_UTP_LEN_L
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_UTP_LEN_L = 0x1ea;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_UTP_LEN_L_VAL = 0xffff;
        constexpr   int CH2_DSPDAT_UTP_LEN_L_VAL_OFFSET = 0;
        constexpr   int CH2_DSPDAT_UTP_LEN_L_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_UTP_PCD_VAL
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_UTP_PCD_VAL = 0x1eb;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_UTP_PCD_VAL_VAL = 0xfff;
        constexpr   int CH2_DSPDAT_UTP_PCD_VAL_VAL_OFFSET = 0;
        constexpr   int CH2_DSPDAT_UTP_PCD_VAL_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_DSPCNTA
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_DSPCNTA = 0x1ec;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_DSPCNTA_VAL = 0xffff;
        constexpr   int CH2_DSPDAT_DSPCNTA_VAL_OFFSET = 0;
        constexpr   int CH2_DSPDAT_DSPCNTA_VAL_RESET = 0x0;
        // Definitions for DIGHSB_DIGHSB::CH2_DSPDAT_DSPCNTB
        constexpr  XDB::REG_ADDR_TYPE CH2_DSPDAT_DSPCNTB = 0x1ed;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_DSPCNTB_MODE_WE = 0x8000;
        constexpr   int CH2_DSPDAT_DSPCNTB_MODE_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_DSPCNTB_EN = 0x4000;
        constexpr   int CH2_DSPDAT_DSPCNTB_EN_OFFSET = 14;
        constexpr   int CH2_DSPDAT_DSPCNTB_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_DSPCNTB_MODE = 0x2000;
        constexpr   int CH2_DSPDAT_DSPCNTB_MODE_OFFSET = 13;
        constexpr   int CH2_DSPDAT_DSPCNTB_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_DSPCNTB_VAL_WE = 0x1000;
        constexpr   int CH2_DSPDAT_DSPCNTB_VAL_WE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE CH2_DSPDAT_DSPCNTB_VAL = 0xfff;
        constexpr   int CH2_DSPDAT_DSPCNTB_VAL_OFFSET = 0;
        constexpr   int CH2_DSPDAT_DSPCNTB_VAL_RESET = 0x0;
        // End Module DIGHSB
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("DIGHSB");
            // Module DIGHSB
            myRegs.add(new XDB::RegisterInfo("CH1_ABUS_CAL_RLY", CH1_ABUS_CAL_RLY, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("CH1_ATTEN_3A_RLY", CH1_ATTEN_3A_RLY, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CH1_ATTEN_3B_RLY", CH1_ATTEN_3B_RLY, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CH1_ATTEN_6C_RLY", CH1_ATTEN_6C_RLY, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CH1_BYPASS_RLY", CH1_BYPASS_RLY, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("CH1_COMP_NEG_DAC", CH1_COMP_NEG_DAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_COMP_POS_DAC", CH1_COMP_POS_DAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_ADC", CH1_DSPDAT_ADC, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_DSPCNTA", CH1_DSPDAT_DSPCNTA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_DSPCNTB", CH1_DSPDAT_DSPCNTB, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CH1_DSPDAT_DSPCNTB_MODE_WE), static_cast<unsigned int>(0x6000),
                           "WE", static_cast<unsigned int>(CH1_DSPDAT_DSPCNTB_VAL_WE), static_cast<unsigned int>(CH1_DSPDAT_DSPCNTB_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_MODE", CH1_DSPDAT_MODE, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_NUM_AVG", CH1_DSPDAT_NUM_AVG, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_REGTST", CH1_DSPDAT_REGTST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_STAT", CH1_DSPDAT_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_TUNE_W0", CH1_DSPDAT_TUNE_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_TUNE_W1", CH1_DSPDAT_TUNE_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_TUNE_W2", CH1_DSPDAT_TUNE_W2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_UTP_LEN_H", CH1_DSPDAT_UTP_LEN_H, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_UTP_LEN_L", CH1_DSPDAT_UTP_LEN_L, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDAT_UTP_PCD_VAL", CH1_DSPDAT_UTP_PCD_VAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_CPU_ARM", CH1_DSPDMA_CPU_ARM, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH1_DSPDMA_CPU_ARM_CPU_ARM), static_cast<unsigned int>(CH1_DSPDMA_CPU_ARM_CPU_ARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_CPU_STOP", CH1_DSPDMA_CPU_STOP, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH1_DSPDMA_CPU_STOP_CPU_STOP), static_cast<unsigned int>(CH1_DSPDMA_CPU_STOP_CPU_STOP), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_CPU_TRIG", CH1_DSPDMA_CPU_TRIG, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH1_DSPDMA_CPU_TRIG_CPU_TRIG), static_cast<unsigned int>(CH1_DSPDMA_CPU_TRIG_CPU_TRIG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_LOOP_CNT", CH1_DSPDMA_LOOP_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_LOOP_LEN", CH1_DSPDMA_LOOP_LEN, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_MODE", CH1_DSPDMA_MODE, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_PCD_VAL", CH1_DSPDMA_PCD_VAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_REGTST", CH1_DSPDMA_REGTST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_RST", CH1_DSPDMA_RST, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH1_DSPDMA_RST_RST), static_cast<unsigned int>(CH1_DSPDMA_RST_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_SMP_LEN_H", CH1_DSPDMA_SMP_LEN_H, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_SMP_LEN_L", CH1_DSPDMA_SMP_LEN_L, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_STAT", CH1_DSPDMA_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_SYN_ENA", CH1_DSPDMA_SYN_ENA, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_SYN_SEL_ARM", CH1_DSPDMA_SYN_SEL_ARM, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_SYN_SEL_STOP", CH1_DSPDMA_SYN_SEL_STOP, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH1_DSPDMA_SYN_SEL_TRIG", CH1_DSPDMA_SYN_SEL_TRIG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH1_DUT_RLY", CH1_DUT_RLY, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH1_FILTER_IN_RLY", CH1_FILTER_IN_RLY, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("CH1_FILTER_RLY", CH1_FILTER_RLY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_GAIN_IN_RLY", CH1_GAIN_IN_RLY, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("CH1_GAIN_OUT_RLY", CH1_GAIN_OUT_RLY, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CH1_GATE_ENABLE", CH1_GATE_ENABLE, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("CH1_MEAS_OFFSET_RLY", CH1_MEAS_OFFSET_RLY, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMDMA_ADDR_H", CH1_MEMDMA_ADDR_H, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMDMA_ADDR_L", CH1_MEMDMA_ADDR_L, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMDMA_DELAY", CH1_MEMDMA_DELAY, 0, 0x3f3f));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMDMA_LEN_H", CH1_MEMDMA_LEN_H, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMDMA_LEN_L", CH1_MEMDMA_LEN_L, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMDMA_RD", CH1_MEMDMA_RD, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH1_MEMDMA_RD_RD), static_cast<unsigned int>(CH1_MEMDMA_RD_RD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMDMA_RST", CH1_MEMDMA_RST, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH1_MEMDMA_RST_RST), static_cast<unsigned int>(CH1_MEMDMA_RST_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMDMA_SRC", CH1_MEMDMA_SRC, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMDMA_STAT", CH1_MEMDMA_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMDMA_TST", CH1_MEMDMA_TST, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH1_MEMDMA_TST_TST), static_cast<unsigned int>(CH1_MEMDMA_TST_TST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMDMA_WR", CH1_MEMDMA_WR, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH1_MEMDMA_WR_WR), static_cast<unsigned int>(CH1_MEMDMA_WR_WR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMPRT_DATA", CH1_MEMPRT_DATA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMPRT_MKR", CH1_MEMPRT_MKR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH1_MEMPRT_REGTST", CH1_MEMPRT_REGTST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_OFFSET_DAC_REG", CH1_OFFSET_DAC_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH1_QK_OVRRIDE", CH1_QK_OVRRIDE, 0, 0xff7f));
            myRegs.add(new XDB::RegisterInfo("CH1_SENSE_RLY", CH1_SENSE_RLY, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("CH2_ABUS_CAL_RLY", CH2_ABUS_CAL_RLY, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("CH2_AC_SENSE_RLY", CH2_AC_SENSE_RLY, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("CH2_ATTEN_3A_RLY", CH2_ATTEN_3A_RLY, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CH2_ATTEN_3B_RLY", CH2_ATTEN_3B_RLY, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CH2_ATTEN_6C_RLY", CH2_ATTEN_6C_RLY, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CH2_BYPASS_RLY", CH2_BYPASS_RLY, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("CH2_COMP_NEG_DAC", CH2_COMP_NEG_DAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_COMP_POS_DAC", CH2_COMP_POS_DAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_ADC", CH2_DSPDAT_ADC, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_DSPCNTA", CH2_DSPDAT_DSPCNTA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_DSPCNTB", CH2_DSPDAT_DSPCNTB, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(CH2_DSPDAT_DSPCNTB_MODE_WE), static_cast<unsigned int>(0x6000),
                           "WE", static_cast<unsigned int>(CH2_DSPDAT_DSPCNTB_VAL_WE), static_cast<unsigned int>(CH2_DSPDAT_DSPCNTB_VAL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_MODE", CH2_DSPDAT_MODE, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_NUM_AVG", CH2_DSPDAT_NUM_AVG, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_REGTST", CH2_DSPDAT_REGTST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_STAT", CH2_DSPDAT_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_TUNE_W0", CH2_DSPDAT_TUNE_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_TUNE_W1", CH2_DSPDAT_TUNE_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_TUNE_W2", CH2_DSPDAT_TUNE_W2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_UTP_LEN_H", CH2_DSPDAT_UTP_LEN_H, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_UTP_LEN_L", CH2_DSPDAT_UTP_LEN_L, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDAT_UTP_PCD_VAL", CH2_DSPDAT_UTP_PCD_VAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_CPU_ARM", CH2_DSPDMA_CPU_ARM, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH2_DSPDMA_CPU_ARM_CPU_ARM), static_cast<unsigned int>(CH2_DSPDMA_CPU_ARM_CPU_ARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_CPU_STOP", CH2_DSPDMA_CPU_STOP, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH2_DSPDMA_CPU_STOP_CPU_STOP), static_cast<unsigned int>(CH2_DSPDMA_CPU_STOP_CPU_STOP), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_CPU_TRIG", CH2_DSPDMA_CPU_TRIG, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH2_DSPDMA_CPU_TRIG_CPU_TRIG), static_cast<unsigned int>(CH2_DSPDMA_CPU_TRIG_CPU_TRIG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_LOOP_CNT", CH2_DSPDMA_LOOP_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_LOOP_LEN", CH2_DSPDMA_LOOP_LEN, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_MODE", CH2_DSPDMA_MODE, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_PCD_VAL", CH2_DSPDMA_PCD_VAL, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_REGTST", CH2_DSPDMA_REGTST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_RST", CH2_DSPDMA_RST, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH2_DSPDMA_RST_RST), static_cast<unsigned int>(CH2_DSPDMA_RST_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_SMP_LEN_H", CH2_DSPDMA_SMP_LEN_H, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_SMP_LEN_L", CH2_DSPDMA_SMP_LEN_L, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_STAT", CH2_DSPDMA_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_SYN_ENA", CH2_DSPDMA_SYN_ENA, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_SYN_SEL_ARM", CH2_DSPDMA_SYN_SEL_ARM, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_SYN_SEL_STOP", CH2_DSPDMA_SYN_SEL_STOP, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH2_DSPDMA_SYN_SEL_TRIG", CH2_DSPDMA_SYN_SEL_TRIG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH2_DUT_RLY", CH2_DUT_RLY, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH2_FILTER_IN_RLY", CH2_FILTER_IN_RLY, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("CH2_FILTER_RLY", CH2_FILTER_RLY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_GAIN_IN_RLY", CH2_GAIN_IN_RLY, 0, 0xffe));
            myRegs.add(new XDB::RegisterInfo("CH2_GAIN_OUT_RLY", CH2_GAIN_OUT_RLY, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CH2_GATE_ENABLE", CH2_GATE_ENABLE, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("CH2_MEAS_OFFSET_RLY", CH2_MEAS_OFFSET_RLY, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMDMA_ADDR_H", CH2_MEMDMA_ADDR_H, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMDMA_ADDR_L", CH2_MEMDMA_ADDR_L, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMDMA_DELAY", CH2_MEMDMA_DELAY, 0, 0x3f3f));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMDMA_LEN_H", CH2_MEMDMA_LEN_H, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMDMA_LEN_L", CH2_MEMDMA_LEN_L, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMDMA_RD", CH2_MEMDMA_RD, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH2_MEMDMA_RD_RD), static_cast<unsigned int>(CH2_MEMDMA_RD_RD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMDMA_RST", CH2_MEMDMA_RST, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH2_MEMDMA_RST_RST), static_cast<unsigned int>(CH2_MEMDMA_RST_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMDMA_SRC", CH2_MEMDMA_SRC, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMDMA_STAT", CH2_MEMDMA_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMDMA_TST", CH2_MEMDMA_TST, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH2_MEMDMA_TST_TST), static_cast<unsigned int>(CH2_MEMDMA_TST_TST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMDMA_WR", CH2_MEMDMA_WR, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CH2_MEMDMA_WR_WR), static_cast<unsigned int>(CH2_MEMDMA_WR_WR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMPRT_DATA", CH2_MEMPRT_DATA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMPRT_MKR", CH2_MEMPRT_MKR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH2_MEMPRT_REGTST", CH2_MEMPRT_REGTST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_OFFSET_DAC_REG", CH2_OFFSET_DAC_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_QK_OVRRIDE", CH2_QK_OVRRIDE, 0, 0xff7f));
            myRegs.add(new XDB::RegisterInfo("CLK_DIV", CLK_DIV, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CLK_SELECT", CLK_SELECT, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("CPLD1_FW_VER", CPLD1_FW_VER, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CPLD1_STAT", CPLD1_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CPLD2_FW_VER", CPLD2_FW_VER, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CPLD2_STAT", CPLD2_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCM_CLKENA", DCM_CLKENA, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("DCM_REGTST", DCM_REGTST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCM_STAT", DCM_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DIV_DDS_CTRL", DIV_DDS_CTRL, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("DIV_DDS_DAT1", DIV_DDS_DAT1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DIV_DDS_DAT2", DIV_DDS_DAT2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DIV_DDS_DAT3", DIV_DDS_DAT3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DIV_DDS_DAT4", DIV_DDS_DAT4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DIV_DDS_INST", DIV_DDS_INST, 0, 0x9f));
            myRegs.add(new XDB::RegisterInfo("DIV_DDS_IORST", DIV_DDS_IORST, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DIV_DDS_IORST_IORST), static_cast<unsigned int>(DIV_DDS_IORST_IORST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIV_DDS_IOUPD", DIV_DDS_IOUPD, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DIV_DDS_IOUPD_IOUPD), static_cast<unsigned int>(DIV_DDS_IOUPD_IOUPD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIV_DDS_STAT", DIV_DDS_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("FR_DDS_CTRL", FR_DDS_CTRL, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("FR_DDS_DAT1", FR_DDS_DAT1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FR_DDS_DAT2", FR_DDS_DAT2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FR_DDS_DAT3", FR_DDS_DAT3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FR_DDS_DAT4", FR_DDS_DAT4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FR_DDS_INST", FR_DDS_INST, 0, 0x9f));
            myRegs.add(new XDB::RegisterInfo("FR_DDS_IORST", FR_DDS_IORST, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(FR_DDS_IORST_IORST), static_cast<unsigned int>(FR_DDS_IORST_IORST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FR_DDS_IOUPD", FR_DDS_IOUPD, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(FR_DDS_IOUPD_IOUPD), static_cast<unsigned int>(FR_DDS_IOUPD_IOUPD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FR_DDS_STAT", FR_DDS_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QK_RDBCK", QK_RDBCK, 0, 0x7777),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QK_RDBCK_CH1_QK1_EN_TRG), static_cast<unsigned int>(QK_RDBCK_CH1_QK1_EN_TRG),
                           "W", static_cast<unsigned int>(QK_RDBCK_CH1_QK1_RST_TRG), static_cast<unsigned int>(QK_RDBCK_CH1_QK1_RST_TRG),
                           "W", static_cast<unsigned int>(QK_RDBCK_CH1_QK0_EN_TRG), static_cast<unsigned int>(QK_RDBCK_CH1_QK0_EN_TRG),
                           "W", static_cast<unsigned int>(QK_RDBCK_CH1_QK0_RST_TRG), static_cast<unsigned int>(QK_RDBCK_CH1_QK0_RST_TRG),
                           "W", static_cast<unsigned int>(QK_RDBCK_CH2_QK1_EN_TRG), static_cast<unsigned int>(QK_RDBCK_CH2_QK1_EN_TRG),
                           "W", static_cast<unsigned int>(QK_RDBCK_CH2_QK1_RST_TRG), static_cast<unsigned int>(QK_RDBCK_CH2_QK1_RST_TRG),
                           "W", static_cast<unsigned int>(QK_RDBCK_CH2_QK0_EN_TRG), static_cast<unsigned int>(QK_RDBCK_CH2_QK0_EN_TRG),
                           "W", static_cast<unsigned int>(QK_RDBCK_CH2_QK0_RST_TRG), static_cast<unsigned int>(QK_RDBCK_CH2_QK0_RST_TRG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SCB_BCNT_H", SCB_BCNT_H, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("SCB_BCNT_L", SCB_BCNT_L, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SCB_BD_ID", SCB_BD_ID, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SCB_PROM", SCB_PROM, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("SYN_EXT_RCV", SYN_EXT_RCV, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("SYN_INT_RCV", SYN_INT_RCV, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("TEN_MHZ_SEL", TEN_MHZ_SEL, 0, 0x1));
        }
#endif // INSTALL_REGTABLE
      } // End DIGHSB

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        DIGHSB::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace BIG
  } // namespace XSeries_DIGHSB
} // namespace LTXC

#endif   // end of file
