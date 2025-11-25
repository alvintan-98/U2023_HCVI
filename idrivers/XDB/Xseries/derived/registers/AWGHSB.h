#if !defined(_XSeries_AWGHSB_H_)
#define _XSeries_AWGHSB_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace XSeries_AWGHSB {
    namespace BIG {
      namespace AWGHSB { 
     // Begin Module SCB2LCB
        // Definitions for SCB2LCB_AWGHSB::SCB_BD_ID
        constexpr  XDB::REG_ADDR_TYPE SCB_BD_ID = 0x0;
        constexpr   XDB::REG_MASK_TYPE SCB_BD_ID_BOARD_ID = 0xffff;
        constexpr   int SCB_BD_ID_BOARD_ID_OFFSET = 0;
        constexpr   int SCB_BD_ID_BOARD_ID_RESET = 0x3ec;
        // Definitions for SCB2LCB_AWGHSB::FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE FPGA_REV = 0x1;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_REV_ID = 0xff00;
        constexpr   int FPGA_REV_REV_ID_OFFSET = 8;
        constexpr   int FPGA_REV_REV_ID_RESET = 0x47;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_EE_RDAT = 0x80;
        constexpr   int FPGA_REV_EE_RDAT_OFFSET = 7;
        constexpr   int FPGA_REV_EE_RDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_EE_WREN = 0x4;
        constexpr   int FPGA_REV_EE_WREN_OFFSET = 2;
        constexpr   int FPGA_REV_EE_WREN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_EE_CLK = 0x2;
        constexpr   int FPGA_REV_EE_CLK_OFFSET = 1;
        constexpr   int FPGA_REV_EE_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_EE_WDAT = 0x1;
        constexpr   int FPGA_REV_EE_WDAT_OFFSET = 0;
        constexpr   int FPGA_REV_EE_WDAT_RESET = 0x0;
        // Definitions for SCB2LCB_AWGHSB::BURST_CNTH
        constexpr  XDB::REG_ADDR_TYPE BURST_CNTH = 0x4;
        constexpr   XDB::REG_MASK_TYPE BURST_CNTH_DAT = 0xffff;
        constexpr   int BURST_CNTH_DAT_OFFSET = 0;
        constexpr   int BURST_CNTH_DAT_RESET = 0x0;
        // Definitions for SCB2LCB_AWGHSB::BURST_CNTL
        constexpr  XDB::REG_ADDR_TYPE BURST_CNTL = 0x5;
        constexpr   XDB::REG_MASK_TYPE BURST_CNTL_DAT = 0xffff;
        constexpr   int BURST_CNTL_DAT_OFFSET = 0;
        constexpr   int BURST_CNTL_DAT_RESET = 0x0;
      // End Module SCB2LCB
      // Begin Module DCMDAC
        // Definitions for DCMDAC_AWGHSB::DCM_TEST
        constexpr  XDB::REG_ADDR_TYPE DCM_TEST = 0x20;
        constexpr   XDB::REG_MASK_TYPE DCM_TEST_DAT = 0xffff;
        constexpr   int DCM_TEST_DAT_OFFSET = 0;
        constexpr   int DCM_TEST_DAT_RESET = 0x0;
        // Definitions for DCMDAC_AWGHSB::DCM_STAT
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
        constexpr   int DCM_STAT_LCB_DCM_RESET = 0x0;
        // Definitions for DCMDAC_AWGHSB::DCM_CLKENA
        constexpr  XDB::REG_ADDR_TYPE DCM_CLKENA = 0x22;
        constexpr   XDB::REG_MASK_TYPE DCM_CLKENA_DSP_CLK_ENA = 0x4;
        constexpr   int DCM_CLKENA_DSP_CLK_ENA_OFFSET = 2;
        constexpr   int DCM_CLKENA_DSP_CLK_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_CLKENA_MEM_CLK_ENA = 0x2;
        constexpr   int DCM_CLKENA_MEM_CLK_ENA_OFFSET = 1;
        constexpr   int DCM_CLKENA_MEM_CLK_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCM_CLKENA_LCB_CLK_ENA = 0x1;
        constexpr   int DCM_CLKENA_LCB_CLK_ENA_OFFSET = 0;
        constexpr   int DCM_CLKENA_LCB_CLK_ENA_RESET = 0x0;
        // Definitions for DCMDAC_AWGHSB::DCM_QKCAL
        constexpr  XDB::REG_ADDR_TYPE DCM_QKCAL = 0x24;
        constexpr   XDB::REG_MASK_TYPE DCM_QKCAL_FIRST = 0x10;
        constexpr   int DCM_QKCAL_FIRST_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE DCM_QKCAL_CH2_INC = 0x8;
        constexpr   int DCM_QKCAL_CH2_INC_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE DCM_QKCAL_CH2_RST = 0x4;
        constexpr   int DCM_QKCAL_CH2_RST_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE DCM_QKCAL_CH1_INC = 0x2;
        constexpr   int DCM_QKCAL_CH1_INC_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE DCM_QKCAL_CH1_RST = 0x1;
        constexpr   int DCM_QKCAL_CH1_RST_OFFSET = 0;
        // Definitions for DCMDAC_AWGHSB::CH1_DAC_DATA
        constexpr  XDB::REG_ADDR_TYPE CH1_DAC_DATA = 0x30;
        constexpr   XDB::REG_MASK_TYPE CH1_DAC_DATA_DAT = 0xff;
        constexpr   int CH1_DAC_DATA_DAT_OFFSET = 0;
        constexpr   int CH1_DAC_DATA_DAT_RESET = 0x0;
        // Definitions for DCMDAC_AWGHSB::CH1_DAC_INST
        constexpr  XDB::REG_ADDR_TYPE CH1_DAC_INST = 0x31;
        constexpr   XDB::REG_MASK_TYPE CH1_DAC_INST_DAT = 0x1f;
        constexpr   int CH1_DAC_INST_DAT_OFFSET = 0;
        constexpr   int CH1_DAC_INST_DAT_RESET = 0x0;
        // Definitions for DCMDAC_AWGHSB::CH1_DAC_STAT
        constexpr  XDB::REG_ADDR_TYPE CH1_DAC_STAT = 0x32;
        constexpr   XDB::REG_MASK_TYPE CH1_DAC_STAT_STAT = 0x1;
        constexpr   int CH1_DAC_STAT_STAT_OFFSET = 0;
        constexpr   int CH1_DAC_STAT_STAT_RESET = 0x0;
        // Definitions for DCMDAC_AWGHSB::CH2_DAC_DATA
        constexpr  XDB::REG_ADDR_TYPE CH2_DAC_DATA = 0x34;
        constexpr   XDB::REG_MASK_TYPE CH2_DAC_DATA_DAT = 0xff;
        constexpr   int CH2_DAC_DATA_DAT_OFFSET = 0;
        constexpr   int CH2_DAC_DATA_DAT_RESET = 0x0;
        // Definitions for DCMDAC_AWGHSB::CH2_DAC_INST
        constexpr  XDB::REG_ADDR_TYPE CH2_DAC_INST = 0x35;
        constexpr   XDB::REG_MASK_TYPE CH2_DAC_INST_DAT = 0x1f;
        constexpr   int CH2_DAC_INST_DAT_OFFSET = 0;
        constexpr   int CH2_DAC_INST_DAT_RESET = 0x0;
        // Definitions for DCMDAC_AWGHSB::CH2_DAC_STAT
        constexpr  XDB::REG_ADDR_TYPE CH2_DAC_STAT = 0x36;
        constexpr   XDB::REG_MASK_TYPE CH2_DAC_STAT_STAT = 0x1;
        constexpr   int CH2_DAC_STAT_STAT_OFFSET = 0;
        constexpr   int CH2_DAC_STAT_STAT_RESET = 0x0;
      // End Module DCMDAC
      // Begin Module SYNC
        // Definitions for SYNC_AWGHSB::SYN_INT_RCV
        constexpr  XDB::REG_ADDR_TYPE SYN_INT_RCV = 0x60;
        constexpr   XDB::REG_MASK_TYPE SYN_INT_RCV_DAT = 0xff;
        constexpr   int SYN_INT_RCV_DAT_OFFSET = 0;
        constexpr   int SYN_INT_RCV_DAT_RESET = 0x0;
        // Definitions for SYNC_AWGHSB::SYN_INT_DRV
        constexpr  XDB::REG_ADDR_TYPE SYN_INT_DRV = 0x61;
        constexpr   XDB::REG_MASK_TYPE SYN_INT_DRV_DAT = 0xff;
        constexpr   int SYN_INT_DRV_DAT_OFFSET = 0;
        constexpr   int SYN_INT_DRV_DAT_RESET = 0x0;
        // Definitions for SYNC_AWGHSB::SYN_EXT_RCV
        constexpr  XDB::REG_ADDR_TYPE SYN_EXT_RCV = 0x62;
        constexpr   XDB::REG_MASK_TYPE SYN_EXT_RCV_DAT = 0xff;
        constexpr   int SYN_EXT_RCV_DAT_OFFSET = 0;
        constexpr   int SYN_EXT_RCV_DAT_RESET = 0xff;
        // Definitions for SYNC_AWGHSB::SYN_EXT_DRV
        constexpr  XDB::REG_ADDR_TYPE SYN_EXT_DRV = 0x63;
        constexpr   XDB::REG_MASK_TYPE SYN_EXT_DRV_DAT = 0xff;
        constexpr   int SYN_EXT_DRV_DAT_OFFSET = 0;
        constexpr   int SYN_EXT_DRV_DAT_RESET = 0x0;
      // End Module SYNC
      // Begin Module AD9956
        // Definitions for AD9956_AWGHSB::DDS_DAT1_DIV
        constexpr  XDB::REG_ADDR_TYPE DDS_DAT1_DIV = 0x80;
        constexpr   XDB::REG_MASK_TYPE DDS_DAT1_DIV_DAT = 0xffff;
        constexpr   int DDS_DAT1_DIV_DAT_OFFSET = 0;
        constexpr   int DDS_DAT1_DIV_DAT_RESET = 0x0;
        // Definitions for AD9956_AWGHSB::DDS_DAT2_DIV
        constexpr  XDB::REG_ADDR_TYPE DDS_DAT2_DIV = 0x81;
        constexpr   XDB::REG_MASK_TYPE DDS_DAT2_DIV_DAT = 0xffff;
        constexpr   int DDS_DAT2_DIV_DAT_OFFSET = 0;
        constexpr   int DDS_DAT2_DIV_DAT_RESET = 0x0;
        // Definitions for AD9956_AWGHSB::DDS_DAT3_DIV
        constexpr  XDB::REG_ADDR_TYPE DDS_DAT3_DIV = 0x82;
        constexpr   XDB::REG_MASK_TYPE DDS_DAT3_DIV_DAT = 0xffff;
        constexpr   int DDS_DAT3_DIV_DAT_OFFSET = 0;
        constexpr   int DDS_DAT3_DIV_DAT_RESET = 0x0;
        // Definitions for AD9956_AWGHSB::DDS_DAT4_DIV
        constexpr  XDB::REG_ADDR_TYPE DDS_DAT4_DIV = 0x83;
        constexpr   XDB::REG_MASK_TYPE DDS_DAT4_DIV_DAT = 0xffff;
        constexpr   int DDS_DAT4_DIV_DAT_OFFSET = 0;
        constexpr   int DDS_DAT4_DIV_DAT_RESET = 0x0;
        // Definitions for AD9956_AWGHSB::DDS_INST_DIV
        constexpr  XDB::REG_ADDR_TYPE DDS_INST_DIV = 0x84;
        constexpr   XDB::REG_MASK_TYPE DDS_INST_DIV_READ = 0x80;
        constexpr   int DDS_INST_DIV_READ_OFFSET = 7;
        constexpr   int DDS_INST_DIV_READ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDS_INST_DIV_ADDR = 0x1f;
        constexpr   int DDS_INST_DIV_ADDR_OFFSET = 0;
        constexpr   int DDS_INST_DIV_ADDR_RESET = 0x0;
        // Definitions for AD9956_AWGHSB::DDS_STAT_DIV
        constexpr  XDB::REG_ADDR_TYPE DDS_STAT_DIV = 0x85;
        constexpr   XDB::REG_MASK_TYPE DDS_STAT_DIV_STAT = 0x1;
        constexpr   int DDS_STAT_DIV_STAT_OFFSET = 0;
        constexpr   int DDS_STAT_DIV_STAT_RESET = 0x0;
        // Definitions for AD9956_AWGHSB::DDS_CTRL_DIV
        constexpr  XDB::REG_ADDR_TYPE DDS_CTRL_DIV = 0x86;
        constexpr   XDB::REG_MASK_TYPE DDS_CTRL_DIV_OE = 0x8;
        constexpr   int DDS_CTRL_DIV_OE_OFFSET = 3;
        constexpr   int DDS_CTRL_DIV_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDS_CTRL_DIV_WORD = 0x7;
        constexpr   int DDS_CTRL_DIV_WORD_OFFSET = 0;
        constexpr   int DDS_CTRL_DIV_WORD_RESET = 0x0;
        // Definitions for AD9956_AWGHSB::DDS_IORST_DIV
        constexpr  XDB::REG_ADDR_TYPE DDS_IORST_DIV = 0x87;
        constexpr   XDB::REG_MASK_TYPE DDS_IORST_DIV_RST = 0xffff;
        constexpr   int DDS_IORST_DIV_RST_OFFSET = 0;
        constexpr   int DDS_IORST_DIV_RST_RESET = 0x0;
        // Definitions for AD9956_AWGHSB::DDS_IOUPD_DIV
        constexpr  XDB::REG_ADDR_TYPE DDS_IOUPD_DIV = 0x88;
        constexpr   XDB::REG_MASK_TYPE DDS_IOUPD_DIV_DAT = 0xffff;
        constexpr   int DDS_IOUPD_DIV_DAT_OFFSET = 0;
        constexpr   int DDS_IOUPD_DIV_DAT_RESET = 0x0;
      // End Module AD9956
      // Begin Module AD9956
        // Definitions for AD9956_AWGHSB::DDS_DAT1_FR
        constexpr  XDB::REG_ADDR_TYPE DDS_DAT1_FR = 0xa0;
        constexpr   XDB::REG_MASK_TYPE DDS_DAT1_FR_DAT = 0xffff;
        constexpr   int DDS_DAT1_FR_DAT_OFFSET = 0;
        constexpr   int DDS_DAT1_FR_DAT_RESET = 0x0;
        // Definitions for AD9956_AWGHSB::DDS_DAT2_FR
        constexpr  XDB::REG_ADDR_TYPE DDS_DAT2_FR = 0xa1;
        constexpr   XDB::REG_MASK_TYPE DDS_DAT2_FR_DAT = 0xffff;
        constexpr   int DDS_DAT2_FR_DAT_OFFSET = 0;
        constexpr   int DDS_DAT2_FR_DAT_RESET = 0x0;
        // Definitions for AD9956_AWGHSB::DDS_DAT3_FR
        constexpr  XDB::REG_ADDR_TYPE DDS_DAT3_FR = 0xa2;
        constexpr   XDB::REG_MASK_TYPE DDS_DAT3_FR_DAT = 0xffff;
        constexpr   int DDS_DAT3_FR_DAT_OFFSET = 0;
        constexpr   int DDS_DAT3_FR_DAT_RESET = 0x0;
        // Definitions for AD9956_AWGHSB::DDS_DAT4_FR
        constexpr  XDB::REG_ADDR_TYPE DDS_DAT4_FR = 0xa3;
        constexpr   XDB::REG_MASK_TYPE DDS_DAT4_FR_DAT = 0xffff;
        constexpr   int DDS_DAT4_FR_DAT_OFFSET = 0;
        constexpr   int DDS_DAT4_FR_DAT_RESET = 0x0;
        // Definitions for AD9956_AWGHSB::DDS_INST_FR
        constexpr  XDB::REG_ADDR_TYPE DDS_INST_FR = 0xa4;
        constexpr   XDB::REG_MASK_TYPE DDS_INST_FR_READ = 0x80;
        constexpr   int DDS_INST_FR_READ_OFFSET = 7;
        constexpr   int DDS_INST_FR_READ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDS_INST_FR_ADDR = 0x1f;
        constexpr   int DDS_INST_FR_ADDR_OFFSET = 0;
        constexpr   int DDS_INST_FR_ADDR_RESET = 0x0;
        // Definitions for AD9956_AWGHSB::DDS_STAT_FR
        constexpr  XDB::REG_ADDR_TYPE DDS_STAT_FR = 0xa5;
        constexpr   XDB::REG_MASK_TYPE DDS_STAT_FR_STAT = 0x1;
        constexpr   int DDS_STAT_FR_STAT_OFFSET = 0;
        constexpr   int DDS_STAT_FR_STAT_RESET = 0x0;
        // Definitions for AD9956_AWGHSB::DDS_CTRL_FR
        constexpr  XDB::REG_ADDR_TYPE DDS_CTRL_FR = 0xa6;
        constexpr   XDB::REG_MASK_TYPE DDS_CTRL_FR_OE = 0x8;
        constexpr   int DDS_CTRL_FR_OE_OFFSET = 3;
        constexpr   int DDS_CTRL_FR_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DDS_CTRL_FR_WORD = 0x7;
        constexpr   int DDS_CTRL_FR_WORD_OFFSET = 0;
        constexpr   int DDS_CTRL_FR_WORD_RESET = 0x0;
        // Definitions for AD9956_AWGHSB::DDS_IORST_FR
        constexpr  XDB::REG_ADDR_TYPE DDS_IORST_FR = 0xa7;
        constexpr   XDB::REG_MASK_TYPE DDS_IORST_FR_RST = 0xffff;
        constexpr   int DDS_IORST_FR_RST_OFFSET = 0;
        constexpr   int DDS_IORST_FR_RST_RESET = 0x0;
        // Definitions for AD9956_AWGHSB::DDS_IOUPD_FR
        constexpr  XDB::REG_ADDR_TYPE DDS_IOUPD_FR = 0xa8;
        constexpr   XDB::REG_MASK_TYPE DDS_IOUPD_FR_DAT = 0xffff;
        constexpr   int DDS_IOUPD_FR_DAT_OFFSET = 0;
        constexpr   int DDS_IOUPD_FR_DAT_RESET = 0x0;
      // End Module AD9956
      // Begin Module CPLD1
        // Definitions for CPLD1_AWGHSB::CPLD1_STAT
        constexpr  XDB::REG_ADDR_TYPE CPLD1_STAT = 0xc0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_STAT_STATUS = 0x1;
        constexpr   int CPLD1_STAT_STATUS_OFFSET = 0;
        constexpr   int CPLD1_STAT_STATUS_RESET = 0x0;
        // Definitions for CPLD1_AWGHSB::CPLD1_CH1_DUTIO
        constexpr  XDB::REG_ADDR_TYPE CPLD1_CH1_DUTIO = 0xc1;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_DUTIO_B7 = 0x80;
        constexpr   int CPLD1_CH1_DUTIO_B7_OFFSET = 7;
        constexpr   int CPLD1_CH1_DUTIO_B7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_DUTIO_B6 = 0x40;
        constexpr   int CPLD1_CH1_DUTIO_B6_OFFSET = 6;
        constexpr   int CPLD1_CH1_DUTIO_B6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_DUTIO_B5 = 0x20;
        constexpr   int CPLD1_CH1_DUTIO_B5_OFFSET = 5;
        constexpr   int CPLD1_CH1_DUTIO_B5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_DUTIO_B4 = 0x10;
        constexpr   int CPLD1_CH1_DUTIO_B4_OFFSET = 4;
        constexpr   int CPLD1_CH1_DUTIO_B4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_DUTIO_B3 = 0x8;
        constexpr   int CPLD1_CH1_DUTIO_B3_OFFSET = 3;
        constexpr   int CPLD1_CH1_DUTIO_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_DUTIO_B2 = 0x4;
        constexpr   int CPLD1_CH1_DUTIO_B2_OFFSET = 2;
        constexpr   int CPLD1_CH1_DUTIO_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_DUTIO_B1 = 0x2;
        constexpr   int CPLD1_CH1_DUTIO_B1_OFFSET = 1;
        constexpr   int CPLD1_CH1_DUTIO_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_DUTIO_B0 = 0x1;
        constexpr   int CPLD1_CH1_DUTIO_B0_OFFSET = 0;
        constexpr   int CPLD1_CH1_DUTIO_B0_RESET = 0x0;
        // Definitions for CPLD1_AWGHSB::CPLD1_CH1_ABUSCAL
        constexpr  XDB::REG_ADDR_TYPE CPLD1_CH1_ABUSCAL = 0xc2;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_ABUSCAL_B4 = 0x10;
        constexpr   int CPLD1_CH1_ABUSCAL_B4_OFFSET = 4;
        constexpr   int CPLD1_CH1_ABUSCAL_B4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_ABUSCAL_B3 = 0x8;
        constexpr   int CPLD1_CH1_ABUSCAL_B3_OFFSET = 3;
        constexpr   int CPLD1_CH1_ABUSCAL_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_ABUSCAL_B2 = 0x4;
        constexpr   int CPLD1_CH1_ABUSCAL_B2_OFFSET = 2;
        constexpr   int CPLD1_CH1_ABUSCAL_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_ABUSCAL_B1 = 0x2;
        constexpr   int CPLD1_CH1_ABUSCAL_B1_OFFSET = 1;
        constexpr   int CPLD1_CH1_ABUSCAL_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_ABUSCAL_B0 = 0x1;
        constexpr   int CPLD1_CH1_ABUSCAL_B0_OFFSET = 0;
        constexpr   int CPLD1_CH1_ABUSCAL_B0_RESET = 0x0;
        // Definitions for CPLD1_AWGHSB::CPLD1_CH1_ABUSSENS
        constexpr  XDB::REG_ADDR_TYPE CPLD1_CH1_ABUSSENS = 0xc3;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_ABUSSENS_B4 = 0x10;
        constexpr   int CPLD1_CH1_ABUSSENS_B4_OFFSET = 4;
        constexpr   int CPLD1_CH1_ABUSSENS_B4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_ABUSSENS_B3 = 0x8;
        constexpr   int CPLD1_CH1_ABUSSENS_B3_OFFSET = 3;
        constexpr   int CPLD1_CH1_ABUSSENS_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_ABUSSENS_B2 = 0x4;
        constexpr   int CPLD1_CH1_ABUSSENS_B2_OFFSET = 2;
        constexpr   int CPLD1_CH1_ABUSSENS_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_ABUSSENS_B1 = 0x2;
        constexpr   int CPLD1_CH1_ABUSSENS_B1_OFFSET = 1;
        constexpr   int CPLD1_CH1_ABUSSENS_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_ABUSSENS_B0 = 0x1;
        constexpr   int CPLD1_CH1_ABUSSENS_B0_OFFSET = 0;
        constexpr   int CPLD1_CH1_ABUSSENS_B0_RESET = 0x0;
        // Definitions for CPLD1_AWGHSB::CPLD1_CH1_SRCSEL
        constexpr  XDB::REG_ADDR_TYPE CPLD1_CH1_SRCSEL = 0xc4;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_SRCSEL_B3 = 0x8;
        constexpr   int CPLD1_CH1_SRCSEL_B3_OFFSET = 3;
        constexpr   int CPLD1_CH1_SRCSEL_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_SRCSEL_B2 = 0x4;
        constexpr   int CPLD1_CH1_SRCSEL_B2_OFFSET = 2;
        constexpr   int CPLD1_CH1_SRCSEL_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_SRCSEL_B1 = 0x2;
        constexpr   int CPLD1_CH1_SRCSEL_B1_OFFSET = 1;
        constexpr   int CPLD1_CH1_SRCSEL_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_SRCSEL_B0 = 0x1;
        constexpr   int CPLD1_CH1_SRCSEL_B0_OFFSET = 0;
        constexpr   int CPLD1_CH1_SRCSEL_B0_RESET = 0x0;
        // Definitions for CPLD1_AWGHSB::CPLD1_CH1_ATTEN
        constexpr  XDB::REG_ADDR_TYPE CPLD1_CH1_ATTEN = 0xc5;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_ATTEN_K11 = 0x800;
        constexpr   int CPLD1_CH1_ATTEN_K11_OFFSET = 11;
        constexpr   int CPLD1_CH1_ATTEN_K11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_ATTEN_K33 = 0x400;
        constexpr   int CPLD1_CH1_ATTEN_K33_OFFSET = 10;
        constexpr   int CPLD1_CH1_ATTEN_K33_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_ATTEN_K10 = 0x200;
        constexpr   int CPLD1_CH1_ATTEN_K10_OFFSET = 9;
        constexpr   int CPLD1_CH1_ATTEN_K10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_ATTEN_K12 = 0x100;
        constexpr   int CPLD1_CH1_ATTEN_K12_OFFSET = 8;
        constexpr   int CPLD1_CH1_ATTEN_K12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_ATTEN_K20 = 0x80;
        constexpr   int CPLD1_CH1_ATTEN_K20_OFFSET = 7;
        constexpr   int CPLD1_CH1_ATTEN_K20_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_ATTEN_K29 = 0x40;
        constexpr   int CPLD1_CH1_ATTEN_K29_OFFSET = 6;
        constexpr   int CPLD1_CH1_ATTEN_K29_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_ATTEN_K30 = 0x20;
        constexpr   int CPLD1_CH1_ATTEN_K30_OFFSET = 5;
        constexpr   int CPLD1_CH1_ATTEN_K30_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_ATTEN_K7 = 0x10;
        constexpr   int CPLD1_CH1_ATTEN_K7_OFFSET = 4;
        constexpr   int CPLD1_CH1_ATTEN_K7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_ATTEN_K19 = 0x8;
        constexpr   int CPLD1_CH1_ATTEN_K19_OFFSET = 3;
        constexpr   int CPLD1_CH1_ATTEN_K19_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_ATTEN_K16 = 0x4;
        constexpr   int CPLD1_CH1_ATTEN_K16_OFFSET = 2;
        constexpr   int CPLD1_CH1_ATTEN_K16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_ATTEN_K1 = 0x2;
        constexpr   int CPLD1_CH1_ATTEN_K1_OFFSET = 1;
        constexpr   int CPLD1_CH1_ATTEN_K1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_ATTEN_K34 = 0x1;
        constexpr   int CPLD1_CH1_ATTEN_K34_OFFSET = 0;
        constexpr   int CPLD1_CH1_ATTEN_K34_RESET = 0x0;
        // Definitions for CPLD1_AWGHSB::CPLD1_CH1_POSCOMP
        constexpr  XDB::REG_ADDR_TYPE CPLD1_CH1_POSCOMP = 0xc6;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_POSCOMP_DAT = 0xffff;
        constexpr   int CPLD1_CH1_POSCOMP_DAT_OFFSET = 0;
        constexpr   int CPLD1_CH1_POSCOMP_DAT_RESET = 0x0;
        // Definitions for CPLD1_AWGHSB::CPLD1_CH1_NEGCOMP
        constexpr  XDB::REG_ADDR_TYPE CPLD1_CH1_NEGCOMP = 0xc7;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH1_NEGCOMP_DAT = 0xffff;
        constexpr   int CPLD1_CH1_NEGCOMP_DAT_OFFSET = 0;
        constexpr   int CPLD1_CH1_NEGCOMP_DAT_RESET = 0x0;
        // Definitions for CPLD1_AWGHSB::CPLD1_REV
        constexpr  XDB::REG_ADDR_TYPE CPLD1_REV = 0xcf;
        constexpr   XDB::REG_MASK_TYPE CPLD1_REV_REV = 0xff;
        constexpr   int CPLD1_REV_REV_OFFSET = 0;
        // Definitions for CPLD1_AWGHSB::CPLD1_CH2_DUTIO
        constexpr  XDB::REG_ADDR_TYPE CPLD1_CH2_DUTIO = 0xd1;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_DUTIO_B7 = 0x80;
        constexpr   int CPLD1_CH2_DUTIO_B7_OFFSET = 7;
        constexpr   int CPLD1_CH2_DUTIO_B7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_DUTIO_B6 = 0x40;
        constexpr   int CPLD1_CH2_DUTIO_B6_OFFSET = 6;
        constexpr   int CPLD1_CH2_DUTIO_B6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_DUTIO_B5 = 0x20;
        constexpr   int CPLD1_CH2_DUTIO_B5_OFFSET = 5;
        constexpr   int CPLD1_CH2_DUTIO_B5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_DUTIO_B4 = 0x10;
        constexpr   int CPLD1_CH2_DUTIO_B4_OFFSET = 4;
        constexpr   int CPLD1_CH2_DUTIO_B4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_DUTIO_B3 = 0x8;
        constexpr   int CPLD1_CH2_DUTIO_B3_OFFSET = 3;
        constexpr   int CPLD1_CH2_DUTIO_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_DUTIO_B2 = 0x4;
        constexpr   int CPLD1_CH2_DUTIO_B2_OFFSET = 2;
        constexpr   int CPLD1_CH2_DUTIO_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_DUTIO_B1 = 0x2;
        constexpr   int CPLD1_CH2_DUTIO_B1_OFFSET = 1;
        constexpr   int CPLD1_CH2_DUTIO_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_DUTIO_B0 = 0x1;
        constexpr   int CPLD1_CH2_DUTIO_B0_OFFSET = 0;
        constexpr   int CPLD1_CH2_DUTIO_B0_RESET = 0x0;
        // Definitions for CPLD1_AWGHSB::CPLD1_CH2_ABUSCAL
        constexpr  XDB::REG_ADDR_TYPE CPLD1_CH2_ABUSCAL = 0xd2;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_ABUSCAL_B4 = 0x10;
        constexpr   int CPLD1_CH2_ABUSCAL_B4_OFFSET = 4;
        constexpr   int CPLD1_CH2_ABUSCAL_B4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_ABUSCAL_B3 = 0x8;
        constexpr   int CPLD1_CH2_ABUSCAL_B3_OFFSET = 3;
        constexpr   int CPLD1_CH2_ABUSCAL_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_ABUSCAL_B2 = 0x4;
        constexpr   int CPLD1_CH2_ABUSCAL_B2_OFFSET = 2;
        constexpr   int CPLD1_CH2_ABUSCAL_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_ABUSCAL_B1 = 0x2;
        constexpr   int CPLD1_CH2_ABUSCAL_B1_OFFSET = 1;
        constexpr   int CPLD1_CH2_ABUSCAL_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_ABUSCAL_B0 = 0x1;
        constexpr   int CPLD1_CH2_ABUSCAL_B0_OFFSET = 0;
        constexpr   int CPLD1_CH2_ABUSCAL_B0_RESET = 0x0;
        // Definitions for CPLD1_AWGHSB::CPLD1_CH2_SRCSEL
        constexpr  XDB::REG_ADDR_TYPE CPLD1_CH2_SRCSEL = 0xd4;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_SRCSEL_B3 = 0x8;
        constexpr   int CPLD1_CH2_SRCSEL_B3_OFFSET = 3;
        constexpr   int CPLD1_CH2_SRCSEL_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_SRCSEL_B2 = 0x4;
        constexpr   int CPLD1_CH2_SRCSEL_B2_OFFSET = 2;
        constexpr   int CPLD1_CH2_SRCSEL_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_SRCSEL_B1 = 0x2;
        constexpr   int CPLD1_CH2_SRCSEL_B1_OFFSET = 1;
        constexpr   int CPLD1_CH2_SRCSEL_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_SRCSEL_B0 = 0x1;
        constexpr   int CPLD1_CH2_SRCSEL_B0_OFFSET = 0;
        constexpr   int CPLD1_CH2_SRCSEL_B0_RESET = 0x0;
        // Definitions for CPLD1_AWGHSB::CPLD1_CH2_ATTEN
        constexpr  XDB::REG_ADDR_TYPE CPLD1_CH2_ATTEN = 0xd5;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_ATTEN_K116 = 0x800;
        constexpr   int CPLD1_CH2_ATTEN_K116_OFFSET = 11;
        constexpr   int CPLD1_CH2_ATTEN_K116_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_ATTEN_K87 = 0x400;
        constexpr   int CPLD1_CH2_ATTEN_K87_OFFSET = 10;
        constexpr   int CPLD1_CH2_ATTEN_K87_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_ATTEN_K110 = 0x200;
        constexpr   int CPLD1_CH2_ATTEN_K110_OFFSET = 9;
        constexpr   int CPLD1_CH2_ATTEN_K110_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_ATTEN_K67 = 0x100;
        constexpr   int CPLD1_CH2_ATTEN_K67_OFFSET = 8;
        constexpr   int CPLD1_CH2_ATTEN_K67_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_ATTEN_K118 = 0x80;
        constexpr   int CPLD1_CH2_ATTEN_K118_OFFSET = 7;
        constexpr   int CPLD1_CH2_ATTEN_K118_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_ATTEN_K88 = 0x40;
        constexpr   int CPLD1_CH2_ATTEN_K88_OFFSET = 6;
        constexpr   int CPLD1_CH2_ATTEN_K88_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_ATTEN_K93 = 0x20;
        constexpr   int CPLD1_CH2_ATTEN_K93_OFFSET = 5;
        constexpr   int CPLD1_CH2_ATTEN_K93_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_ATTEN_K96A_WHY2 = 0x10;
        constexpr   int CPLD1_CH2_ATTEN_K96A_WHY2_OFFSET = 4;
        constexpr   int CPLD1_CH2_ATTEN_K96A_WHY2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_ATTEN_K98 = 0x8;
        constexpr   int CPLD1_CH2_ATTEN_K98_OFFSET = 3;
        constexpr   int CPLD1_CH2_ATTEN_K98_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_ATTEN_K90 = 0x4;
        constexpr   int CPLD1_CH2_ATTEN_K90_OFFSET = 2;
        constexpr   int CPLD1_CH2_ATTEN_K90_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_ATTEN_K121 = 0x2;
        constexpr   int CPLD1_CH2_ATTEN_K121_OFFSET = 1;
        constexpr   int CPLD1_CH2_ATTEN_K121_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_ATTEN_K96B_WHY2 = 0x1;
        constexpr   int CPLD1_CH2_ATTEN_K96B_WHY2_OFFSET = 0;
        constexpr   int CPLD1_CH2_ATTEN_K96B_WHY2_RESET = 0x0;
        // Definitions for CPLD1_AWGHSB::CPLD1_CH2_POSCOMP
        constexpr  XDB::REG_ADDR_TYPE CPLD1_CH2_POSCOMP = 0xd6;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_POSCOMP_DAT = 0xffff;
        constexpr   int CPLD1_CH2_POSCOMP_DAT_OFFSET = 0;
        constexpr   int CPLD1_CH2_POSCOMP_DAT_RESET = 0x0;
        // Definitions for CPLD1_AWGHSB::CPLD1_CH2_NEGCOMP
        constexpr  XDB::REG_ADDR_TYPE CPLD1_CH2_NEGCOMP = 0xd7;
        constexpr   XDB::REG_MASK_TYPE CPLD1_CH2_NEGCOMP_DAT = 0xffff;
        constexpr   int CPLD1_CH2_NEGCOMP_DAT_OFFSET = 0;
        constexpr   int CPLD1_CH2_NEGCOMP_DAT_RESET = 0x0;
      // End Module CPLD1
      // Begin Module CPLD2
        // Definitions for CPLD2_AWGHSB::CPLD2_STAT
        constexpr  XDB::REG_ADDR_TYPE CPLD2_STAT = 0xe0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_STAT_STATUS = 0x1;
        constexpr   int CPLD2_STAT_STATUS_OFFSET = 0;
        constexpr   int CPLD2_STAT_STATUS_RESET = 0x0;
        // Definitions for CPLD2_AWGHSB::CPLD2_CH1_ATTEN1
        constexpr  XDB::REG_ADDR_TYPE CPLD2_CH1_ATTEN1 = 0xe1;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN1_K57 = 0x800;
        constexpr   int CPLD2_CH1_ATTEN1_K57_OFFSET = 11;
        constexpr   int CPLD2_CH1_ATTEN1_K57_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN1_K49 = 0x400;
        constexpr   int CPLD2_CH1_ATTEN1_K49_OFFSET = 10;
        constexpr   int CPLD2_CH1_ATTEN1_K49_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN1_K61 = 0x200;
        constexpr   int CPLD2_CH1_ATTEN1_K61_OFFSET = 9;
        constexpr   int CPLD2_CH1_ATTEN1_K61_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN1_K53 = 0x100;
        constexpr   int CPLD2_CH1_ATTEN1_K53_OFFSET = 8;
        constexpr   int CPLD2_CH1_ATTEN1_K53_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN1_K60 = 0x80;
        constexpr   int CPLD2_CH1_ATTEN1_K60_OFFSET = 7;
        constexpr   int CPLD2_CH1_ATTEN1_K60_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN1_K51 = 0x40;
        constexpr   int CPLD2_CH1_ATTEN1_K51_OFFSET = 6;
        constexpr   int CPLD2_CH1_ATTEN1_K51_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN1_K65 = 0x20;
        constexpr   int CPLD2_CH1_ATTEN1_K65_OFFSET = 5;
        constexpr   int CPLD2_CH1_ATTEN1_K65_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN1_K62 = 0x10;
        constexpr   int CPLD2_CH1_ATTEN1_K62_OFFSET = 4;
        constexpr   int CPLD2_CH1_ATTEN1_K62_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN1_K47 = 0x8;
        constexpr   int CPLD2_CH1_ATTEN1_K47_OFFSET = 3;
        constexpr   int CPLD2_CH1_ATTEN1_K47_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN1_K54 = 0x4;
        constexpr   int CPLD2_CH1_ATTEN1_K54_OFFSET = 2;
        constexpr   int CPLD2_CH1_ATTEN1_K54_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN1_K58 = 0x2;
        constexpr   int CPLD2_CH1_ATTEN1_K58_OFFSET = 1;
        constexpr   int CPLD2_CH1_ATTEN1_K58_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN1_K50 = 0x1;
        constexpr   int CPLD2_CH1_ATTEN1_K50_OFFSET = 0;
        constexpr   int CPLD2_CH1_ATTEN1_K50_RESET = 0x0;
        // Definitions for CPLD2_AWGHSB::CPLD2_CH1_ATTEN3
        constexpr  XDB::REG_ADDR_TYPE CPLD2_CH1_ATTEN3 = 0xe2;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN3_K37 = 0x20;
        constexpr   int CPLD2_CH1_ATTEN3_K37_OFFSET = 5;
        constexpr   int CPLD2_CH1_ATTEN3_K37_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN3_K4 = 0x10;
        constexpr   int CPLD2_CH1_ATTEN3_K4_OFFSET = 4;
        constexpr   int CPLD2_CH1_ATTEN3_K4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN3_K44 = 0x8;
        constexpr   int CPLD2_CH1_ATTEN3_K44_OFFSET = 3;
        constexpr   int CPLD2_CH1_ATTEN3_K44_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN3_K14 = 0x4;
        constexpr   int CPLD2_CH1_ATTEN3_K14_OFFSET = 2;
        constexpr   int CPLD2_CH1_ATTEN3_K14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN3_K41 = 0x2;
        constexpr   int CPLD2_CH1_ATTEN3_K41_OFFSET = 1;
        constexpr   int CPLD2_CH1_ATTEN3_K41_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN3_K27 = 0x1;
        constexpr   int CPLD2_CH1_ATTEN3_K27_OFFSET = 0;
        constexpr   int CPLD2_CH1_ATTEN3_K27_RESET = 0x0;
        // Definitions for CPLD2_AWGHSB::CPLD2_CH1_ATTEN4
        constexpr  XDB::REG_ADDR_TYPE CPLD2_CH1_ATTEN4 = 0xe3;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN4_K39 = 0x20;
        constexpr   int CPLD2_CH1_ATTEN4_K39_OFFSET = 5;
        constexpr   int CPLD2_CH1_ATTEN4_K39_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN4_K31 = 0x10;
        constexpr   int CPLD2_CH1_ATTEN4_K31_OFFSET = 4;
        constexpr   int CPLD2_CH1_ATTEN4_K31_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN4_K46 = 0x8;
        constexpr   int CPLD2_CH1_ATTEN4_K46_OFFSET = 3;
        constexpr   int CPLD2_CH1_ATTEN4_K46_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN4_K5 = 0x4;
        constexpr   int CPLD2_CH1_ATTEN4_K5_OFFSET = 2;
        constexpr   int CPLD2_CH1_ATTEN4_K5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN4_K38 = 0x2;
        constexpr   int CPLD2_CH1_ATTEN4_K38_OFFSET = 1;
        constexpr   int CPLD2_CH1_ATTEN4_K38_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_ATTEN4_K2 = 0x1;
        constexpr   int CPLD2_CH1_ATTEN4_K2_OFFSET = 0;
        constexpr   int CPLD2_CH1_ATTEN4_K2_RESET = 0x0;
        // Definitions for CPLD2_AWGHSB::CPLD2_CH1_FILTREL
        constexpr  XDB::REG_ADDR_TYPE CPLD2_CH1_FILTREL = 0xe4;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_FILTREL_K83 = 0x8000;
        constexpr   int CPLD2_CH1_FILTREL_K83_OFFSET = 15;
        constexpr   int CPLD2_CH1_FILTREL_K83_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_FILTREL_K82 = 0x4000;
        constexpr   int CPLD2_CH1_FILTREL_K82_OFFSET = 14;
        constexpr   int CPLD2_CH1_FILTREL_K82_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_FILTREL_K81 = 0x2000;
        constexpr   int CPLD2_CH1_FILTREL_K81_OFFSET = 13;
        constexpr   int CPLD2_CH1_FILTREL_K81_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_FILTREL_K80 = 0x1000;
        constexpr   int CPLD2_CH1_FILTREL_K80_OFFSET = 12;
        constexpr   int CPLD2_CH1_FILTREL_K80_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_FILTREL_K77 = 0x800;
        constexpr   int CPLD2_CH1_FILTREL_K77_OFFSET = 11;
        constexpr   int CPLD2_CH1_FILTREL_K77_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_FILTREL_K76 = 0x400;
        constexpr   int CPLD2_CH1_FILTREL_K76_OFFSET = 10;
        constexpr   int CPLD2_CH1_FILTREL_K76_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_FILTREL_K79 = 0x200;
        constexpr   int CPLD2_CH1_FILTREL_K79_OFFSET = 9;
        constexpr   int CPLD2_CH1_FILTREL_K79_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_FILTREL_K78 = 0x100;
        constexpr   int CPLD2_CH1_FILTREL_K78_OFFSET = 8;
        constexpr   int CPLD2_CH1_FILTREL_K78_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_FILTREL_K75 = 0x80;
        constexpr   int CPLD2_CH1_FILTREL_K75_OFFSET = 7;
        constexpr   int CPLD2_CH1_FILTREL_K75_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_FILTREL_K74 = 0x40;
        constexpr   int CPLD2_CH1_FILTREL_K74_OFFSET = 6;
        constexpr   int CPLD2_CH1_FILTREL_K74_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_FILTREL_K73 = 0x20;
        constexpr   int CPLD2_CH1_FILTREL_K73_OFFSET = 5;
        constexpr   int CPLD2_CH1_FILTREL_K73_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_FILTREL_K72 = 0x10;
        constexpr   int CPLD2_CH1_FILTREL_K72_OFFSET = 4;
        constexpr   int CPLD2_CH1_FILTREL_K72_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_FILTREL_K69 = 0x8;
        constexpr   int CPLD2_CH1_FILTREL_K69_OFFSET = 3;
        constexpr   int CPLD2_CH1_FILTREL_K69_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_FILTREL_K68 = 0x4;
        constexpr   int CPLD2_CH1_FILTREL_K68_OFFSET = 2;
        constexpr   int CPLD2_CH1_FILTREL_K68_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_FILTREL_K71 = 0x2;
        constexpr   int CPLD2_CH1_FILTREL_K71_OFFSET = 1;
        constexpr   int CPLD2_CH1_FILTREL_K71_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_FILTREL_K70 = 0x1;
        constexpr   int CPLD2_CH1_FILTREL_K70_OFFSET = 0;
        constexpr   int CPLD2_CH1_FILTREL_K70_RESET = 0x0;
        // Definitions for CPLD2_AWGHSB::CPLD2_CH1_COAX
        constexpr  XDB::REG_ADDR_TYPE CPLD2_CH1_COAX = 0xe5;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_COAX_NOTSURE = 0xffff;
        constexpr   int CPLD2_CH1_COAX_NOTSURE_OFFSET = 0;
        constexpr   int CPLD2_CH1_COAX_NOTSURE_RESET = 0x0;
        // Definitions for CPLD2_AWGHSB::CPLD2_CH1_COMSELREL
        constexpr  XDB::REG_ADDR_TYPE CPLD2_CH1_COMSELREL = 0xe6;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_COMSELREL_K28 = 0x20;
        constexpr   int CPLD2_CH1_COMSELREL_K28_OFFSET = 5;
        constexpr   int CPLD2_CH1_COMSELREL_K28_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_COMSELREL_K40 = 0x10;
        constexpr   int CPLD2_CH1_COMSELREL_K40_OFFSET = 4;
        constexpr   int CPLD2_CH1_COMSELREL_K40_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_COMSELREL_K55 = 0x8;
        constexpr   int CPLD2_CH1_COMSELREL_K55_OFFSET = 3;
        constexpr   int CPLD2_CH1_COMSELREL_K55_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_COMSELREL_K64 = 0x4;
        constexpr   int CPLD2_CH1_COMSELREL_K64_OFFSET = 2;
        constexpr   int CPLD2_CH1_COMSELREL_K64_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_COMSELREL_K63 = 0x2;
        constexpr   int CPLD2_CH1_COMSELREL_K63_OFFSET = 1;
        constexpr   int CPLD2_CH1_COMSELREL_K63_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_COMSELREL_K56 = 0x1;
        constexpr   int CPLD2_CH1_COMSELREL_K56_OFFSET = 0;
        constexpr   int CPLD2_CH1_COMSELREL_K56_RESET = 0x0;
        // Definitions for CPLD2_AWGHSB::CPLD2_CH1_OFFDAC
        constexpr  XDB::REG_ADDR_TYPE CPLD2_CH1_OFFDAC = 0xe7;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH1_OFFDAC_VAL = 0xffff;
        constexpr   int CPLD2_CH1_OFFDAC_VAL_OFFSET = 0;
        constexpr   int CPLD2_CH1_OFFDAC_VAL_RESET = 0x0;
        // Definitions for CPLD2_AWGHSB::CPLD2_CLKSEL
        constexpr  XDB::REG_ADDR_TYPE CPLD2_CLKSEL = 0xe8;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CLKSEL_B3 = 0x8;
        constexpr   int CPLD2_CLKSEL_B3_OFFSET = 3;
        constexpr   int CPLD2_CLKSEL_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CLKSEL_B2 = 0x4;
        constexpr   int CPLD2_CLKSEL_B2_OFFSET = 2;
        constexpr   int CPLD2_CLKSEL_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CLKSEL_B1 = 0x2;
        constexpr   int CPLD2_CLKSEL_B1_OFFSET = 1;
        constexpr   int CPLD2_CLKSEL_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CLKSEL_B0 = 0x1;
        constexpr   int CPLD2_CLKSEL_B0_OFFSET = 0;
        constexpr   int CPLD2_CLKSEL_B0_RESET = 0x0;
        // Definitions for CPLD2_AWGHSB::CPLD2_ISMPL
        constexpr  XDB::REG_ADDR_TYPE CPLD2_ISMPL = 0xe9;
        constexpr   XDB::REG_MASK_TYPE CPLD2_ISMPL_ISCDIV = 0x38;
        constexpr   int CPLD2_ISMPL_ISCDIV_OFFSET = 3;
        constexpr   int CPLD2_ISMPL_ISCDIV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_ISMPL_CCDIV = 0x7;
        constexpr   int CPLD2_ISMPL_CCDIV_OFFSET = 0;
        constexpr   int CPLD2_ISMPL_CCDIV_RESET = 0x0;
        // Definitions for CPLD2_AWGHSB::CPLD2_CLKGEN
        constexpr  XDB::REG_ADDR_TYPE CPLD2_CLKGEN = 0xea;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CLKGEN_EXTERN = 0x1;
        constexpr   int CPLD2_CLKGEN_EXTERN_OFFSET = 0;
        constexpr   int CPLD2_CLKGEN_EXTERN_RESET = 0x0;
        // Definitions for CPLD2_AWGHSB::CPLD2_REV
        constexpr  XDB::REG_ADDR_TYPE CPLD2_REV = 0xef;
        constexpr   XDB::REG_MASK_TYPE CPLD2_REV_REV = 0xff;
        constexpr   int CPLD2_REV_REV_OFFSET = 0;
        // Definitions for CPLD2_AWGHSB::CPLD2_CH2_ATTEN1
        constexpr  XDB::REG_ADDR_TYPE CPLD2_CH2_ATTEN1 = 0xf1;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN1_K141 = 0x800;
        constexpr   int CPLD2_CH2_ATTEN1_K141_OFFSET = 11;
        constexpr   int CPLD2_CH2_ATTEN1_K141_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN1_K137 = 0x400;
        constexpr   int CPLD2_CH2_ATTEN1_K137_OFFSET = 10;
        constexpr   int CPLD2_CH2_ATTEN1_K137_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN1_K139 = 0x200;
        constexpr   int CPLD2_CH2_ATTEN1_K139_OFFSET = 9;
        constexpr   int CPLD2_CH2_ATTEN1_K139_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN1_K132 = 0x100;
        constexpr   int CPLD2_CH2_ATTEN1_K132_OFFSET = 8;
        constexpr   int CPLD2_CH2_ATTEN1_K132_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN1_K133 = 0x80;
        constexpr   int CPLD2_CH2_ATTEN1_K133_OFFSET = 7;
        constexpr   int CPLD2_CH2_ATTEN1_K133_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN1_K140 = 0x40;
        constexpr   int CPLD2_CH2_ATTEN1_K140_OFFSET = 6;
        constexpr   int CPLD2_CH2_ATTEN1_K140_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN1_K128 = 0x20;
        constexpr   int CPLD2_CH2_ATTEN1_K128_OFFSET = 5;
        constexpr   int CPLD2_CH2_ATTEN1_K128_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN1_K144 = 0x10;
        constexpr   int CPLD2_CH2_ATTEN1_K144_OFFSET = 4;
        constexpr   int CPLD2_CH2_ATTEN1_K144_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN1_K134 = 0x8;
        constexpr   int CPLD2_CH2_ATTEN1_K134_OFFSET = 3;
        constexpr   int CPLD2_CH2_ATTEN1_K134_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN1_K147 = 0x4;
        constexpr   int CPLD2_CH2_ATTEN1_K147_OFFSET = 2;
        constexpr   int CPLD2_CH2_ATTEN1_K147_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN1_K146 = 0x2;
        constexpr   int CPLD2_CH2_ATTEN1_K146_OFFSET = 1;
        constexpr   int CPLD2_CH2_ATTEN1_K146_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN1_K131 = 0x1;
        constexpr   int CPLD2_CH2_ATTEN1_K131_OFFSET = 0;
        constexpr   int CPLD2_CH2_ATTEN1_K131_RESET = 0x0;
        // Definitions for CPLD2_AWGHSB::CPLD2_CH2_ATTEN3
        constexpr  XDB::REG_ADDR_TYPE CPLD2_CH2_ATTEN3 = 0xf2;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN3_K123 = 0x20;
        constexpr   int CPLD2_CH2_ATTEN3_K123_OFFSET = 5;
        constexpr   int CPLD2_CH2_ATTEN3_K123_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN3_K89 = 0x10;
        constexpr   int CPLD2_CH2_ATTEN3_K89_OFFSET = 4;
        constexpr   int CPLD2_CH2_ATTEN3_K89_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN3_K112 = 0x8;
        constexpr   int CPLD2_CH2_ATTEN3_K112_OFFSET = 3;
        constexpr   int CPLD2_CH2_ATTEN3_K112_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN3_K113 = 0x4;
        constexpr   int CPLD2_CH2_ATTEN3_K113_OFFSET = 2;
        constexpr   int CPLD2_CH2_ATTEN3_K113_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN3_K115 = 0x2;
        constexpr   int CPLD2_CH2_ATTEN3_K115_OFFSET = 1;
        constexpr   int CPLD2_CH2_ATTEN3_K115_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN3_K103 = 0x1;
        constexpr   int CPLD2_CH2_ATTEN3_K103_OFFSET = 0;
        constexpr   int CPLD2_CH2_ATTEN3_K103_RESET = 0x0;
        // Definitions for CPLD2_AWGHSB::CPLD2_CH2_ATTEN4
        constexpr  XDB::REG_ADDR_TYPE CPLD2_CH2_ATTEN4 = 0xf3;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN4_K194 = 0x20;
        constexpr   int CPLD2_CH2_ATTEN4_K194_OFFSET = 5;
        constexpr   int CPLD2_CH2_ATTEN4_K194_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN4_K99 = 0x10;
        constexpr   int CPLD2_CH2_ATTEN4_K99_OFFSET = 4;
        constexpr   int CPLD2_CH2_ATTEN4_K99_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN4_K122 = 0x8;
        constexpr   int CPLD2_CH2_ATTEN4_K122_OFFSET = 3;
        constexpr   int CPLD2_CH2_ATTEN4_K122_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN4_K111 = 0x4;
        constexpr   int CPLD2_CH2_ATTEN4_K111_OFFSET = 2;
        constexpr   int CPLD2_CH2_ATTEN4_K111_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN4_K84 = 0x2;
        constexpr   int CPLD2_CH2_ATTEN4_K84_OFFSET = 1;
        constexpr   int CPLD2_CH2_ATTEN4_K84_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_ATTEN4_K127 = 0x1;
        constexpr   int CPLD2_CH2_ATTEN4_K127_OFFSET = 0;
        constexpr   int CPLD2_CH2_ATTEN4_K127_RESET = 0x0;
        // Definitions for CPLD2_AWGHSB::CPLD2_CH2_FILTREL
        constexpr  XDB::REG_ADDR_TYPE CPLD2_CH2_FILTREL = 0xf4;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_FILTREL_K164 = 0x8000;
        constexpr   int CPLD2_CH2_FILTREL_K164_OFFSET = 15;
        constexpr   int CPLD2_CH2_FILTREL_K164_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_FILTREL_K165 = 0x4000;
        constexpr   int CPLD2_CH2_FILTREL_K165_OFFSET = 14;
        constexpr   int CPLD2_CH2_FILTREL_K165_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_FILTREL_K166 = 0x2000;
        constexpr   int CPLD2_CH2_FILTREL_K166_OFFSET = 13;
        constexpr   int CPLD2_CH2_FILTREL_K166_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_FILTREL_K167 = 0x1000;
        constexpr   int CPLD2_CH2_FILTREL_K167_OFFSET = 12;
        constexpr   int CPLD2_CH2_FILTREL_K167_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_FILTREL_K156 = 0x800;
        constexpr   int CPLD2_CH2_FILTREL_K156_OFFSET = 11;
        constexpr   int CPLD2_CH2_FILTREL_K156_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_FILTREL_K157 = 0x400;
        constexpr   int CPLD2_CH2_FILTREL_K157_OFFSET = 10;
        constexpr   int CPLD2_CH2_FILTREL_K157_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_FILTREL_K158 = 0x200;
        constexpr   int CPLD2_CH2_FILTREL_K158_OFFSET = 9;
        constexpr   int CPLD2_CH2_FILTREL_K158_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_FILTREL_K159 = 0x100;
        constexpr   int CPLD2_CH2_FILTREL_K159_OFFSET = 8;
        constexpr   int CPLD2_CH2_FILTREL_K159_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_FILTREL_K162 = 0x80;
        constexpr   int CPLD2_CH2_FILTREL_K162_OFFSET = 7;
        constexpr   int CPLD2_CH2_FILTREL_K162_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_FILTREL_K163 = 0x40;
        constexpr   int CPLD2_CH2_FILTREL_K163_OFFSET = 6;
        constexpr   int CPLD2_CH2_FILTREL_K163_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_FILTREL_K160 = 0x20;
        constexpr   int CPLD2_CH2_FILTREL_K160_OFFSET = 5;
        constexpr   int CPLD2_CH2_FILTREL_K160_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_FILTREL_K161 = 0x10;
        constexpr   int CPLD2_CH2_FILTREL_K161_OFFSET = 4;
        constexpr   int CPLD2_CH2_FILTREL_K161_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_FILTREL_K154 = 0x8;
        constexpr   int CPLD2_CH2_FILTREL_K154_OFFSET = 3;
        constexpr   int CPLD2_CH2_FILTREL_K154_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_FILTREL_K155 = 0x4;
        constexpr   int CPLD2_CH2_FILTREL_K155_OFFSET = 2;
        constexpr   int CPLD2_CH2_FILTREL_K155_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_FILTREL_K152 = 0x2;
        constexpr   int CPLD2_CH2_FILTREL_K152_OFFSET = 1;
        constexpr   int CPLD2_CH2_FILTREL_K152_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_FILTREL_K153 = 0x1;
        constexpr   int CPLD2_CH2_FILTREL_K153_OFFSET = 0;
        constexpr   int CPLD2_CH2_FILTREL_K153_RESET = 0x0;
        // Definitions for CPLD2_AWGHSB::CPLD2_CH2_COAX
        constexpr  XDB::REG_ADDR_TYPE CPLD2_CH2_COAX = 0xf5;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_COAX_NOTSURE = 0xffff;
        constexpr   int CPLD2_CH2_COAX_NOTSURE_OFFSET = 0;
        // Definitions for CPLD2_AWGHSB::CPLD2_CH2_COMSELREL
        constexpr  XDB::REG_ADDR_TYPE CPLD2_CH2_COMSELREL = 0xf6;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_COMSELREL_K117 = 0x20;
        constexpr   int CPLD2_CH2_COMSELREL_K117_OFFSET = 5;
        constexpr   int CPLD2_CH2_COMSELREL_K117_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_COMSELREL_K104 = 0x10;
        constexpr   int CPLD2_CH2_COMSELREL_K104_OFFSET = 4;
        constexpr   int CPLD2_CH2_COMSELREL_K104_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_COMSELREL_K145 = 0x8;
        constexpr   int CPLD2_CH2_COMSELREL_K145_OFFSET = 3;
        constexpr   int CPLD2_CH2_COMSELREL_K145_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_COMSELREL_K142 = 0x4;
        constexpr   int CPLD2_CH2_COMSELREL_K142_OFFSET = 2;
        constexpr   int CPLD2_CH2_COMSELREL_K142_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_COMSELREL_K130 = 0x2;
        constexpr   int CPLD2_CH2_COMSELREL_K130_OFFSET = 1;
        constexpr   int CPLD2_CH2_COMSELREL_K130_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_COMSELREL_K136 = 0x1;
        constexpr   int CPLD2_CH2_COMSELREL_K136_OFFSET = 0;
        constexpr   int CPLD2_CH2_COMSELREL_K136_RESET = 0x0;
        // Definitions for CPLD2_AWGHSB::CPLD2_CH2_OFFDAC
        constexpr  XDB::REG_ADDR_TYPE CPLD2_CH2_OFFDAC = 0xf7;
        constexpr   XDB::REG_MASK_TYPE CPLD2_CH2_OFFDAC_VAL = 0xffff;
        constexpr   int CPLD2_CH2_OFFDAC_VAL_OFFSET = 0;
        constexpr   int CPLD2_CH2_OFFDAC_VAL_RESET = 0x0;
      // End Module CPLD2
      // Begin Module MEMPRT
        // Definitions for MEMPRT_AWGHSB::MEMPRT_TEST_CH1
        constexpr  XDB::REG_ADDR_TYPE MEMPRT_TEST_CH1 = 0x100;
        constexpr   XDB::REG_MASK_TYPE MEMPRT_TEST_CH1_DAT = 0xffff;
        constexpr   int MEMPRT_TEST_CH1_DAT_OFFSET = 0;
        constexpr   int MEMPRT_TEST_CH1_DAT_RESET = 0x0;
        // Definitions for MEMPRT_AWGHSB::MEMPRT_DAT_CH1
        constexpr  XDB::REG_ADDR_TYPE MEMPRT_DAT_CH1 = 0x104;
        constexpr   XDB::REG_MASK_TYPE MEMPRT_DAT_CH1_DAT = 0xffff;
        constexpr   int MEMPRT_DAT_CH1_DAT_OFFSET = 0;
        constexpr   int MEMPRT_DAT_CH1_DAT_RESET = 0x0;
      // End Module MEMPRT
      // Begin Module MEMPRT
        // Definitions for MEMPRT_AWGHSB::MEMPRT_TEST_CH2
        constexpr  XDB::REG_ADDR_TYPE MEMPRT_TEST_CH2 = 0x180;
        constexpr   XDB::REG_MASK_TYPE MEMPRT_TEST_CH2_DAT = 0xffff;
        constexpr   int MEMPRT_TEST_CH2_DAT_OFFSET = 0;
        constexpr   int MEMPRT_TEST_CH2_DAT_RESET = 0x0;
        // Definitions for MEMPRT_AWGHSB::MEMPRT_DAT_CH2
        constexpr  XDB::REG_ADDR_TYPE MEMPRT_DAT_CH2 = 0x184;
        constexpr   XDB::REG_MASK_TYPE MEMPRT_DAT_CH2_DAT = 0xffff;
        constexpr   int MEMPRT_DAT_CH2_DAT_OFFSET = 0;
        constexpr   int MEMPRT_DAT_CH2_DAT_RESET = 0x0;
      // End Module MEMPRT
      // Begin Module MEMDMA
        // Definitions for MEMDMA_AWGHSB::MEMDMA_WR_CH1
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_WR_CH1 = 0x120;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_WR_CH1_MEMDMA_WR = 0x1;
        constexpr   int MEMDMA_WR_CH1_MEMDMA_WR_OFFSET = 0;
        constexpr   int MEMDMA_WR_CH1_MEMDMA_WR_RESET = 0x0;
        // Definitions for MEMDMA_AWGHSB::MEMDMA_RD_CH1
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_RD_CH1 = 0x121;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_RD_CH1_MEMDMA_RD = 0x1;
        constexpr   int MEMDMA_RD_CH1_MEMDMA_RD_OFFSET = 0;
        constexpr   int MEMDMA_RD_CH1_MEMDMA_RD_RESET = 0x0;
        // Definitions for MEMDMA_AWGHSB::MEMDMA_TST_CH1
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_TST_CH1 = 0x122;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_TST_CH1_MEMDMA_TST = 0x1;
        constexpr   int MEMDMA_TST_CH1_MEMDMA_TST_OFFSET = 0;
        constexpr   int MEMDMA_TST_CH1_MEMDMA_TST_RESET = 0x0;
        // Definitions for MEMDMA_AWGHSB::MEMDMA_SRC_CH1
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_SRC_CH1 = 0x123;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_SRC_CH1_SRC = 0x1;
        constexpr   int MEMDMA_SRC_CH1_SRC_OFFSET = 0;
        constexpr   int MEMDMA_SRC_CH1_SRC_RESET = 0x0;
        // Definitions for MEMDMA_AWGHSB::MEMDMA_LENL_CH1
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_LENL_CH1 = 0x124;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_LENL_CH1_MEMDMA_LEN_L = 0xffff;
        constexpr   int MEMDMA_LENL_CH1_MEMDMA_LEN_L_OFFSET = 0;
        constexpr   int MEMDMA_LENL_CH1_MEMDMA_LEN_L_RESET = 0x0;
        // Definitions for MEMDMA_AWGHSB::MEMDMA_LENH_CH1
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_LENH_CH1 = 0x125;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_LENH_CH1_MEMDMA_LEN_H = 0x1ff;
        constexpr   int MEMDMA_LENH_CH1_MEMDMA_LEN_H_OFFSET = 0;
        constexpr   int MEMDMA_LENH_CH1_MEMDMA_LEN_H_RESET = 0x0;
        // Definitions for MEMDMA_AWGHSB::MEMDMA_ADDRL_CH1
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_ADDRL_CH1 = 0x126;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_ADDRL_CH1_MEMDMA_ADDR_L = 0xffff;
        constexpr   int MEMDMA_ADDRL_CH1_MEMDMA_ADDR_L_OFFSET = 0;
        constexpr   int MEMDMA_ADDRL_CH1_MEMDMA_ADDR_L_RESET = 0x0;
        // Definitions for MEMDMA_AWGHSB::MEMDMA_ADDRH_CH1
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_ADDRH_CH1 = 0x127;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_ADDRH_CH1_MEMDMA_ADDR_H = 0xff;
        constexpr   int MEMDMA_ADDRH_CH1_MEMDMA_ADDR_H_OFFSET = 0;
        constexpr   int MEMDMA_ADDRH_CH1_MEMDMA_ADDR_H_RESET = 0x0;
        // Definitions for MEMDMA_AWGHSB::MEMDMA_STAT_CH1
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_STAT_CH1 = 0x128;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH1_B15 = 0x8000;
        constexpr   int MEMDMA_STAT_CH1_B15_OFFSET = 15;
        constexpr   int MEMDMA_STAT_CH1_B15_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH1_B14 = 0x4000;
        constexpr   int MEMDMA_STAT_CH1_B14_OFFSET = 14;
        constexpr   int MEMDMA_STAT_CH1_B14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH1_B13 = 0x2000;
        constexpr   int MEMDMA_STAT_CH1_B13_OFFSET = 13;
        constexpr   int MEMDMA_STAT_CH1_B13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH1_B12 = 0x1000;
        constexpr   int MEMDMA_STAT_CH1_B12_OFFSET = 12;
        constexpr   int MEMDMA_STAT_CH1_B12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH1_B11 = 0x800;
        constexpr   int MEMDMA_STAT_CH1_B11_OFFSET = 11;
        constexpr   int MEMDMA_STAT_CH1_B11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH1_B10 = 0x400;
        constexpr   int MEMDMA_STAT_CH1_B10_OFFSET = 10;
        constexpr   int MEMDMA_STAT_CH1_B10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH1_B9 = 0x200;
        constexpr   int MEMDMA_STAT_CH1_B9_OFFSET = 9;
        constexpr   int MEMDMA_STAT_CH1_B9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH1_B8 = 0x100;
        constexpr   int MEMDMA_STAT_CH1_B8_OFFSET = 8;
        constexpr   int MEMDMA_STAT_CH1_B8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH1_B7 = 0x80;
        constexpr   int MEMDMA_STAT_CH1_B7_OFFSET = 7;
        constexpr   int MEMDMA_STAT_CH1_B7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH1_B6 = 0x40;
        constexpr   int MEMDMA_STAT_CH1_B6_OFFSET = 6;
        constexpr   int MEMDMA_STAT_CH1_B6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH1_B5 = 0x20;
        constexpr   int MEMDMA_STAT_CH1_B5_OFFSET = 5;
        constexpr   int MEMDMA_STAT_CH1_B5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH1_B4 = 0x10;
        constexpr   int MEMDMA_STAT_CH1_B4_OFFSET = 4;
        constexpr   int MEMDMA_STAT_CH1_B4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH1_B3 = 0x8;
        constexpr   int MEMDMA_STAT_CH1_B3_OFFSET = 3;
        constexpr   int MEMDMA_STAT_CH1_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH1_B2 = 0x4;
        constexpr   int MEMDMA_STAT_CH1_B2_OFFSET = 2;
        constexpr   int MEMDMA_STAT_CH1_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH1_B1 = 0x2;
        constexpr   int MEMDMA_STAT_CH1_B1_OFFSET = 1;
        constexpr   int MEMDMA_STAT_CH1_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH1_B0 = 0x1;
        constexpr   int MEMDMA_STAT_CH1_B0_OFFSET = 0;
        constexpr   int MEMDMA_STAT_CH1_B0_RESET = 0x0;
        // Definitions for MEMDMA_AWGHSB::MEMDMA_DELAY_CH1
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_DELAY_CH1 = 0x129;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_DELAY_CH1_MEMDMA_DELAY = 0x3;
        constexpr   int MEMDMA_DELAY_CH1_MEMDMA_DELAY_OFFSET = 0;
        // Definitions for MEMDMA_AWGHSB::MEMDMA_RST_CH1
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_RST_CH1 = 0x12a;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_RST_CH1_MEMDMA_RST = 0x1;
        constexpr   int MEMDMA_RST_CH1_MEMDMA_RST_OFFSET = 0;
        constexpr   int MEMDMA_RST_CH1_MEMDMA_RST_RESET = 0x0;
        // Definitions for MEMDMA_AWGHSB::MEMDMA_HOVR_CH1
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_HOVR_CH1 = 0x12b;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_HOVR_CH1_HARDWARE_OVERRIDE = 0x1;
        constexpr   int MEMDMA_HOVR_CH1_HARDWARE_OVERRIDE_OFFSET = 0;
        constexpr   int MEMDMA_HOVR_CH1_HARDWARE_OVERRIDE_RESET = 0x0;
      // End Module MEMDMA
      // Begin Module MEMDMA
        // Definitions for MEMDMA_AWGHSB::MEMDMA_WR_CH2
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_WR_CH2 = 0x1a0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_WR_CH2_MEMDMA_WR = 0x1;
        constexpr   int MEMDMA_WR_CH2_MEMDMA_WR_OFFSET = 0;
        constexpr   int MEMDMA_WR_CH2_MEMDMA_WR_RESET = 0x0;
        // Definitions for MEMDMA_AWGHSB::MEMDMA_RD_CH2
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_RD_CH2 = 0x1a1;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_RD_CH2_MEMDMA_RD = 0x1;
        constexpr   int MEMDMA_RD_CH2_MEMDMA_RD_OFFSET = 0;
        constexpr   int MEMDMA_RD_CH2_MEMDMA_RD_RESET = 0x0;
        // Definitions for MEMDMA_AWGHSB::MEMDMA_TST_CH2
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_TST_CH2 = 0x1a2;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_TST_CH2_MEMDMA_TST = 0x1;
        constexpr   int MEMDMA_TST_CH2_MEMDMA_TST_OFFSET = 0;
        constexpr   int MEMDMA_TST_CH2_MEMDMA_TST_RESET = 0x0;
        // Definitions for MEMDMA_AWGHSB::MEMDMA_SRC_CH2
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_SRC_CH2 = 0x1a3;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_SRC_CH2_SRC = 0x1;
        constexpr   int MEMDMA_SRC_CH2_SRC_OFFSET = 0;
        constexpr   int MEMDMA_SRC_CH2_SRC_RESET = 0x0;
        // Definitions for MEMDMA_AWGHSB::MEMDMA_LENL_CH2
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_LENL_CH2 = 0x1a4;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_LENL_CH2_MEMDMA_LEN_L = 0xffff;
        constexpr   int MEMDMA_LENL_CH2_MEMDMA_LEN_L_OFFSET = 0;
        constexpr   int MEMDMA_LENL_CH2_MEMDMA_LEN_L_RESET = 0x0;
        // Definitions for MEMDMA_AWGHSB::MEMDMA_LENH_CH2
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_LENH_CH2 = 0x1a5;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_LENH_CH2_MEMDMA_LEN_H = 0x1ff;
        constexpr   int MEMDMA_LENH_CH2_MEMDMA_LEN_H_OFFSET = 0;
        constexpr   int MEMDMA_LENH_CH2_MEMDMA_LEN_H_RESET = 0x0;
        // Definitions for MEMDMA_AWGHSB::MEMDMA_ADDRL_CH2
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_ADDRL_CH2 = 0x1a6;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_ADDRL_CH2_MEMDMA_ADDR_L = 0xffff;
        constexpr   int MEMDMA_ADDRL_CH2_MEMDMA_ADDR_L_OFFSET = 0;
        constexpr   int MEMDMA_ADDRL_CH2_MEMDMA_ADDR_L_RESET = 0x0;
        // Definitions for MEMDMA_AWGHSB::MEMDMA_ADDRH_CH2
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_ADDRH_CH2 = 0x1a7;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_ADDRH_CH2_MEMDMA_ADDR_H = 0xff;
        constexpr   int MEMDMA_ADDRH_CH2_MEMDMA_ADDR_H_OFFSET = 0;
        constexpr   int MEMDMA_ADDRH_CH2_MEMDMA_ADDR_H_RESET = 0x0;
        // Definitions for MEMDMA_AWGHSB::MEMDMA_STAT_CH2
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_STAT_CH2 = 0x1a8;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH2_B15 = 0x8000;
        constexpr   int MEMDMA_STAT_CH2_B15_OFFSET = 15;
        constexpr   int MEMDMA_STAT_CH2_B15_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH2_B14 = 0x4000;
        constexpr   int MEMDMA_STAT_CH2_B14_OFFSET = 14;
        constexpr   int MEMDMA_STAT_CH2_B14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH2_B13 = 0x2000;
        constexpr   int MEMDMA_STAT_CH2_B13_OFFSET = 13;
        constexpr   int MEMDMA_STAT_CH2_B13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH2_B12 = 0x1000;
        constexpr   int MEMDMA_STAT_CH2_B12_OFFSET = 12;
        constexpr   int MEMDMA_STAT_CH2_B12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH2_B11 = 0x800;
        constexpr   int MEMDMA_STAT_CH2_B11_OFFSET = 11;
        constexpr   int MEMDMA_STAT_CH2_B11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH2_B10 = 0x400;
        constexpr   int MEMDMA_STAT_CH2_B10_OFFSET = 10;
        constexpr   int MEMDMA_STAT_CH2_B10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH2_B9 = 0x200;
        constexpr   int MEMDMA_STAT_CH2_B9_OFFSET = 9;
        constexpr   int MEMDMA_STAT_CH2_B9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH2_B8 = 0x100;
        constexpr   int MEMDMA_STAT_CH2_B8_OFFSET = 8;
        constexpr   int MEMDMA_STAT_CH2_B8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH2_B7 = 0x80;
        constexpr   int MEMDMA_STAT_CH2_B7_OFFSET = 7;
        constexpr   int MEMDMA_STAT_CH2_B7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH2_B6 = 0x40;
        constexpr   int MEMDMA_STAT_CH2_B6_OFFSET = 6;
        constexpr   int MEMDMA_STAT_CH2_B6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH2_B5 = 0x20;
        constexpr   int MEMDMA_STAT_CH2_B5_OFFSET = 5;
        constexpr   int MEMDMA_STAT_CH2_B5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH2_B4 = 0x10;
        constexpr   int MEMDMA_STAT_CH2_B4_OFFSET = 4;
        constexpr   int MEMDMA_STAT_CH2_B4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH2_B3 = 0x8;
        constexpr   int MEMDMA_STAT_CH2_B3_OFFSET = 3;
        constexpr   int MEMDMA_STAT_CH2_B3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH2_B2 = 0x4;
        constexpr   int MEMDMA_STAT_CH2_B2_OFFSET = 2;
        constexpr   int MEMDMA_STAT_CH2_B2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH2_B1 = 0x2;
        constexpr   int MEMDMA_STAT_CH2_B1_OFFSET = 1;
        constexpr   int MEMDMA_STAT_CH2_B1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_STAT_CH2_B0 = 0x1;
        constexpr   int MEMDMA_STAT_CH2_B0_OFFSET = 0;
        constexpr   int MEMDMA_STAT_CH2_B0_RESET = 0x0;
        // Definitions for MEMDMA_AWGHSB::MEMDMA_DELAY_CH2
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_DELAY_CH2 = 0x1a9;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_DELAY_CH2_MEMDMA_DELAY = 0x3;
        constexpr   int MEMDMA_DELAY_CH2_MEMDMA_DELAY_OFFSET = 0;
        // Definitions for MEMDMA_AWGHSB::MEMDMA_RST_CH2
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_RST_CH2 = 0x1aa;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_RST_CH2_MEMDMA_RST = 0x1;
        constexpr   int MEMDMA_RST_CH2_MEMDMA_RST_OFFSET = 0;
        constexpr   int MEMDMA_RST_CH2_MEMDMA_RST_RESET = 0x0;
        // Definitions for MEMDMA_AWGHSB::MEMDMA_HOVR_CH2
        constexpr  XDB::REG_ADDR_TYPE MEMDMA_HOVR_CH2 = 0x1ab;
        constexpr   XDB::REG_MASK_TYPE MEMDMA_HOVR_CH2_HARDWARE_OVERRIDE = 0x1;
        constexpr   int MEMDMA_HOVR_CH2_HARDWARE_OVERRIDE_OFFSET = 0;
        constexpr   int MEMDMA_HOVR_CH2_HARDWARE_OVERRIDE_RESET = 0x0;
      // End Module MEMDMA
      // Begin Module SEQDMA
        // Definitions for SEQDMA_AWGHSB::SEQDMA_WIOL_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_WIOL_CH1 = 0x140;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_WIOL_CH1_WAVE_INDEX_OFF_L = 0xffff;
        constexpr   int SEQDMA_WIOL_CH1_WAVE_INDEX_OFF_L_OFFSET = 0;
        constexpr   int SEQDMA_WIOL_CH1_WAVE_INDEX_OFF_L_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_WIOH_IJDMA_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_WIOH_IJDMA_CH1 = 0x141;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_WIOH_IJDMA_CH1_WAVE_INDEX_OFF_H = 0x3000;
        constexpr   int SEQDMA_WIOH_IJDMA_CH1_WAVE_INDEX_OFF_H_OFFSET = 12;
        constexpr   int SEQDMA_WIOH_IJDMA_CH1_WAVE_INDEX_OFF_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_WIOH_IJDMA_CH1_INIT_JUMP_DMA = 0x7ff;
        constexpr   int SEQDMA_WIOH_IJDMA_CH1_INIT_JUMP_DMA_OFFSET = 0;
        constexpr   int SEQDMA_WIOH_IJDMA_CH1_INIT_JUMP_DMA_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_DUAL_OVER_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_DUAL_OVER_CH1 = 0x142;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DUAL_OVER_CH1_DUAL_SELECTION = 0xc000;
        constexpr   int SEQDMA_DUAL_OVER_CH1_DUAL_SELECTION_OFFSET = 14;
        constexpr   int SEQDMA_DUAL_OVER_CH1_DUAL_SELECTION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DUAL_OVER_CH1_OVER_FLAG = 0x1000;
        constexpr   int SEQDMA_DUAL_OVER_CH1_OVER_FLAG_OFFSET = 12;
        constexpr   int SEQDMA_DUAL_OVER_CH1_OVER_FLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DUAL_OVER_CH1_OVER_JUMP_DMA = 0x7ff;
        constexpr   int SEQDMA_DUAL_OVER_CH1_OVER_JUMP_DMA_OFFSET = 0;
        constexpr   int SEQDMA_DUAL_OVER_CH1_OVER_JUMP_DMA_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_CPU_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_CPU_CH1 = 0x143;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_CPU_CH1_CPU_STOP = 0x8;
        constexpr   int SEQDMA_CPU_CH1_CPU_STOP_OFFSET = 3;
        constexpr   int SEQDMA_CPU_CH1_CPU_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_CPU_CH1_CPU_NEXT = 0x4;
        constexpr   int SEQDMA_CPU_CH1_CPU_NEXT_OFFSET = 2;
        constexpr   int SEQDMA_CPU_CH1_CPU_NEXT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_CPU_CH1_CPU_ARM = 0x2;
        constexpr   int SEQDMA_CPU_CH1_CPU_ARM_OFFSET = 1;
        constexpr   int SEQDMA_CPU_CH1_CPU_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_CPU_CH1_CPU_WRDMA = 0x1;
        constexpr   int SEQDMA_CPU_CH1_CPU_WRDMA_OFFSET = 0;
        constexpr   int SEQDMA_CPU_CH1_CPU_WRDMA_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_FLAG_DUAL_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_FLAG_DUAL_CH1 = 0x144;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_FLAG_DUAL_CH1_TRIG_SYNC = 0x1000;
        constexpr   int SEQDMA_FLAG_DUAL_CH1_TRIG_SYNC_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_FLAG_DUAL_CH1_FLAGDUAL_WE = 0x200;
        constexpr   int SEQDMA_FLAG_DUAL_CH1_FLAGDUAL_WE_OFFSET = 9;
        constexpr   int SEQDMA_FLAG_DUAL_CH1_FLAGDUAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_FLAG_DUAL_CH1_DUAL_LINK = 0x100;
        constexpr   int SEQDMA_FLAG_DUAL_CH1_DUAL_LINK_OFFSET = 8;
        constexpr   int SEQDMA_FLAG_DUAL_CH1_DUAL_LINK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_FLAG_DUAL_CH1_FLAGS = 0xff;
        constexpr   int SEQDMA_FLAG_DUAL_CH1_FLAGS_OFFSET = 0;
        constexpr   int SEQDMA_FLAG_DUAL_CH1_FLAGS_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_STATUS_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_STATUS_CH1 = 0x145;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_STATUS_CH1_ECFF = 0x8000;
        constexpr   int SEQDMA_STATUS_CH1_ECFF_OFFSET = 15;
        constexpr   int SEQDMA_STATUS_CH1_ECFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_STATUS_CH1_M2DFHF = 0x4000;
        constexpr   int SEQDMA_STATUS_CH1_M2DFHF_OFFSET = 14;
        constexpr   int SEQDMA_STATUS_CH1_M2DFHF_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_STATUS_CH1_M2DFE = 0x2000;
        constexpr   int SEQDMA_STATUS_CH1_M2DFE_OFFSET = 13;
        constexpr   int SEQDMA_STATUS_CH1_M2DFE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_STATUS_CH1_WORDS = 0x1fe0;
        constexpr   int SEQDMA_STATUS_CH1_WORDS_OFFSET = 5;
        constexpr   int SEQDMA_STATUS_CH1_WORDS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_STATUS_CH1_SEQSTATE = 0x1f;
        constexpr   int SEQDMA_STATUS_CH1_SEQSTATE_OFFSET = 0;
        constexpr   int SEQDMA_STATUS_CH1_SEQSTATE_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_CURDMA_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_CURDMA_CH1 = 0x146;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_CURDMA_CH1_CUR_DMA = 0x7ff;
        constexpr   int SEQDMA_CURDMA_CH1_CUR_DMA_OFFSET = 0;
        constexpr   int SEQDMA_CURDMA_CH1_CUR_DMA_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_DMA1_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_DMA1_CH1 = 0x147;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA1_CH1_WAVE_ADDR_OFFSET_M = 0xffff;
        constexpr   int SEQDMA_DMA1_CH1_WAVE_ADDR_OFFSET_M_OFFSET = 0;
        constexpr   int SEQDMA_DMA1_CH1_WAVE_ADDR_OFFSET_M_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_DMA2_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_DMA2_CH1 = 0x148;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA2_CH1_WAVE_LEN_L = 0xffff;
        constexpr   int SEQDMA_DMA2_CH1_WAVE_LEN_L_OFFSET = 0;
        constexpr   int SEQDMA_DMA2_CH1_WAVE_LEN_L_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_DMA3_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_DMA3_CH1 = 0x149;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA3_CH1_STOP_OFFSET_L = 0xffff;
        constexpr   int SEQDMA_DMA3_CH1_STOP_OFFSET_L_OFFSET = 0;
        constexpr   int SEQDMA_DMA3_CH1_STOP_OFFSET_L_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_DMA4_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_DMA4_CH1 = 0x14a;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA4_CH1_WAVE_ADDR_OFFSET_H = 0xc000;
        constexpr   int SEQDMA_DMA4_CH1_WAVE_ADDR_OFFSET_H_OFFSET = 14;
        constexpr   int SEQDMA_DMA4_CH1_WAVE_ADDR_OFFSET_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA4_CH1_WAVE_LEN_H = 0x3000;
        constexpr   int SEQDMA_DMA4_CH1_WAVE_LEN_H_OFFSET = 12;
        constexpr   int SEQDMA_DMA4_CH1_WAVE_LEN_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA4_CH1_STOP_OFFSET_H = 0xc00;
        constexpr   int SEQDMA_DMA4_CH1_STOP_OFFSET_H_OFFSET = 10;
        constexpr   int SEQDMA_DMA4_CH1_STOP_OFFSET_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA4_CH1_WAVE_REPEAT = 0x3ff;
        constexpr   int SEQDMA_DMA4_CH1_WAVE_REPEAT_OFFSET = 0;
        constexpr   int SEQDMA_DMA4_CH1_WAVE_REPEAT_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_DMA5_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_DMA5_CH1 = 0x14b;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA5_CH1_SET_FLAG = 0xff00;
        constexpr   int SEQDMA_DMA5_CH1_SET_FLAG_OFFSET = 8;
        constexpr   int SEQDMA_DMA5_CH1_SET_FLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA5_CH1_RST_FLAG = 0xff;
        constexpr   int SEQDMA_DMA5_CH1_RST_FLAG_OFFSET = 0;
        constexpr   int SEQDMA_DMA5_CH1_RST_FLAG_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_DMA6_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_DMA6_CH1 = 0x14c;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA6_CH1_MARKER_OFFSET_L = 0xffff;
        constexpr   int SEQDMA_DMA6_CH1_MARKER_OFFSET_L_OFFSET = 0;
        constexpr   int SEQDMA_DMA6_CH1_MARKER_OFFSET_L_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_DMA7_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_DMA7_CH1 = 0x14d;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA7_CH1_MARKER_OFFSET_H = 0xc000;
        constexpr   int SEQDMA_DMA7_CH1_MARKER_OFFSET_H_OFFSET = 14;
        constexpr   int SEQDMA_DMA7_CH1_MARKER_OFFSET_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA7_CH1_MARKER_FLAG = 0x2000;
        constexpr   int SEQDMA_DMA7_CH1_MARKER_FLAG_OFFSET = 13;
        constexpr   int SEQDMA_DMA7_CH1_MARKER_FLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA7_CH1_MARKER_SS = 0x1000;
        constexpr   int SEQDMA_DMA7_CH1_MARKER_SS_OFFSET = 12;
        constexpr   int SEQDMA_DMA7_CH1_MARKER_SS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA7_CH1_FRAME_FLAG = 0x800;
        constexpr   int SEQDMA_DMA7_CH1_FRAME_FLAG_OFFSET = 11;
        constexpr   int SEQDMA_DMA7_CH1_FRAME_FLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA7_CH1_STOP_FLAG = 0x400;
        constexpr   int SEQDMA_DMA7_CH1_STOP_FLAG_OFFSET = 10;
        constexpr   int SEQDMA_DMA7_CH1_STOP_FLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA7_CH1_RST_OFFSET = 0x200;
        constexpr   int SEQDMA_DMA7_CH1_RST_OFFSET_OFFSET = 9;
        constexpr   int SEQDMA_DMA7_CH1_RST_OFFSET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA7_CH1_NEXT_IMMEDIATE = 0x100;
        constexpr   int SEQDMA_DMA7_CH1_NEXT_IMMEDIATE_OFFSET = 8;
        constexpr   int SEQDMA_DMA7_CH1_NEXT_IMMEDIATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA7_CH1_CAD_OVER_DIS = 0x2;
        constexpr   int SEQDMA_DMA7_CH1_CAD_OVER_DIS_OFFSET = 1;
        constexpr   int SEQDMA_DMA7_CH1_CAD_OVER_DIS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA7_CH1_NEXT_ENABLE = 0x1;
        constexpr   int SEQDMA_DMA7_CH1_NEXT_ENABLE_OFFSET = 0;
        constexpr   int SEQDMA_DMA7_CH1_NEXT_ENABLE_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_DMA8_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_DMA8_CH1 = 0x14e;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA8_CH1_JUMP_DMA = 0x7ff;
        constexpr   int SEQDMA_DMA8_CH1_JUMP_DMA_OFFSET = 0;
        constexpr   int SEQDMA_DMA8_CH1_JUMP_DMA_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_DMA9_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_DMA9_CH1 = 0x14f;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA9_CH1_WAVE_ADDR_OFFSET_L = 0xf000;
        constexpr   int SEQDMA_DMA9_CH1_WAVE_ADDR_OFFSET_L_OFFSET = 12;
        constexpr   int SEQDMA_DMA9_CH1_WAVE_ADDR_OFFSET_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA9_CH1_LOOP_COUNT = 0x3ff;
        constexpr   int SEQDMA_DMA9_CH1_LOOP_COUNT_OFFSET = 0;
        constexpr   int SEQDMA_DMA9_CH1_LOOP_COUNT_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_SYNSEL1_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_SYNSEL1_CH1 = 0x150;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_SYNSEL1_CH1_SYN_SEL_ARM = 0x7;
        constexpr   int SEQDMA_SYNSEL1_CH1_SYN_SEL_ARM_OFFSET = 0;
        constexpr   int SEQDMA_SYNSEL1_CH1_SYN_SEL_ARM_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_SYNSEL2_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_SYNSEL2_CH1 = 0x151;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_SYNSEL2_CH1_SYN_SEL_NEXT = 0x70;
        constexpr   int SEQDMA_SYNSEL2_CH1_SYN_SEL_NEXT_OFFSET = 4;
        constexpr   int SEQDMA_SYNSEL2_CH1_SYN_SEL_NEXT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_SYNSEL2_CH1_SYN_SEL_STOP = 0x7;
        constexpr   int SEQDMA_SYNSEL2_CH1_SYN_SEL_STOP_OFFSET = 0;
        constexpr   int SEQDMA_SYNSEL2_CH1_SYN_SEL_STOP_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_SYNEN_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_SYNEN_CH1 = 0x152;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_SYNEN_CH1_SYNENA_NEXT = 0x20;
        constexpr   int SEQDMA_SYNEN_CH1_SYNENA_NEXT_OFFSET = 5;
        constexpr   int SEQDMA_SYNEN_CH1_SYNENA_NEXT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_SYNEN_CH1_SLAVE_NEXT = 0x10;
        constexpr   int SEQDMA_SYNEN_CH1_SLAVE_NEXT_OFFSET = 4;
        constexpr   int SEQDMA_SYNEN_CH1_SLAVE_NEXT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_SYNEN_CH1_SYNENA_ARM = 0x8;
        constexpr   int SEQDMA_SYNEN_CH1_SYNENA_ARM_OFFSET = 3;
        constexpr   int SEQDMA_SYNEN_CH1_SYNENA_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_SYNEN_CH1_SYNENA_STOP = 0x4;
        constexpr   int SEQDMA_SYNEN_CH1_SYNENA_STOP_OFFSET = 2;
        constexpr   int SEQDMA_SYNEN_CH1_SYNENA_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_SYNEN_CH1_SLAVE_ARM = 0x2;
        constexpr   int SEQDMA_SYNEN_CH1_SLAVE_ARM_OFFSET = 1;
        constexpr   int SEQDMA_SYNEN_CH1_SLAVE_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_SYNEN_CH1_SLAVE_STOP = 0x1;
        constexpr   int SEQDMA_SYNEN_CH1_SLAVE_STOP_OFFSET = 0;
        constexpr   int SEQDMA_SYNEN_CH1_SLAVE_STOP_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_RST_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_RST_CH1 = 0x153;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_RST_CH1_RST = 0x1;
        constexpr   int SEQDMA_RST_CH1_RST_OFFSET = 0;
        constexpr   int SEQDMA_RST_CH1_RST_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_MODE_MARK_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_MODE_MARK_CH1 = 0x154;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_MODE_MARK_CH1_SEQ_MODE = 0x8000;
        constexpr   int SEQDMA_MODE_MARK_CH1_SEQ_MODE_OFFSET = 15;
        constexpr   int SEQDMA_MODE_MARK_CH1_SEQ_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_MODE_MARK_CH1_MARKER_SYN = 0xff;
        constexpr   int SEQDMA_MODE_MARK_CH1_MARKER_SYN_OFFSET = 0;
        constexpr   int SEQDMA_MODE_MARK_CH1_MARKER_SYN_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_AWG1_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_AWG1_CH1 = 0x155;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_AWG1_CH1_AWG_WAVE_LEN_H = 0xf000;
        constexpr   int SEQDMA_AWG1_CH1_AWG_WAVE_LEN_H_OFFSET = 12;
        constexpr   int SEQDMA_AWG1_CH1_AWG_WAVE_LEN_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_AWG1_CH1_AWG_WAVE_LEN_L = 0x300;
        constexpr   int SEQDMA_AWG1_CH1_AWG_WAVE_LEN_L_OFFSET = 8;
        constexpr   int SEQDMA_AWG1_CH1_AWG_WAVE_LEN_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_AWG1_CH1_MARKER_OFFSET_H2 = 0xf0;
        constexpr   int SEQDMA_AWG1_CH1_MARKER_OFFSET_H2_OFFSET = 4;
        constexpr   int SEQDMA_AWG1_CH1_MARKER_OFFSET_H2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_AWG1_CH1_MARKER_OFFSET_L2 = 0x3;
        constexpr   int SEQDMA_AWG1_CH1_MARKER_OFFSET_L2_OFFSET = 0;
        constexpr   int SEQDMA_AWG1_CH1_MARKER_OFFSET_L2_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_AWG2_CH1
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_AWG2_CH1 = 0x156;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_AWG2_CH1_AWG_WAVE_ADDR_OFFSET_L = 0x3;
        constexpr   int SEQDMA_AWG2_CH1_AWG_WAVE_ADDR_OFFSET_L_OFFSET = 0;
        constexpr   int SEQDMA_AWG2_CH1_AWG_WAVE_ADDR_OFFSET_L_RESET = 0x0;
      // End Module SEQDMA
      // Begin Module SEQDMA
        // Definitions for SEQDMA_AWGHSB::SEQDMA_WIOL_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_WIOL_CH2 = 0x1c0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_WIOL_CH2_WAVE_INDEX_OFF_L = 0xffff;
        constexpr   int SEQDMA_WIOL_CH2_WAVE_INDEX_OFF_L_OFFSET = 0;
        constexpr   int SEQDMA_WIOL_CH2_WAVE_INDEX_OFF_L_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_WIOH_IJDMA_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_WIOH_IJDMA_CH2 = 0x1c1;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_WIOH_IJDMA_CH2_WAVE_INDEX_OFF_H = 0x3000;
        constexpr   int SEQDMA_WIOH_IJDMA_CH2_WAVE_INDEX_OFF_H_OFFSET = 12;
        constexpr   int SEQDMA_WIOH_IJDMA_CH2_WAVE_INDEX_OFF_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_WIOH_IJDMA_CH2_INIT_JUMP_DMA = 0x7ff;
        constexpr   int SEQDMA_WIOH_IJDMA_CH2_INIT_JUMP_DMA_OFFSET = 0;
        constexpr   int SEQDMA_WIOH_IJDMA_CH2_INIT_JUMP_DMA_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_DUAL_OVER_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_DUAL_OVER_CH2 = 0x1c2;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DUAL_OVER_CH2_DUAL_SELECTION = 0xc000;
        constexpr   int SEQDMA_DUAL_OVER_CH2_DUAL_SELECTION_OFFSET = 14;
        constexpr   int SEQDMA_DUAL_OVER_CH2_DUAL_SELECTION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DUAL_OVER_CH2_OVER_FLAG = 0x1000;
        constexpr   int SEQDMA_DUAL_OVER_CH2_OVER_FLAG_OFFSET = 12;
        constexpr   int SEQDMA_DUAL_OVER_CH2_OVER_FLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DUAL_OVER_CH2_OVER_JUMP_DMA = 0x7ff;
        constexpr   int SEQDMA_DUAL_OVER_CH2_OVER_JUMP_DMA_OFFSET = 0;
        constexpr   int SEQDMA_DUAL_OVER_CH2_OVER_JUMP_DMA_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_CPU_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_CPU_CH2 = 0x1c3;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_CPU_CH2_CPU_STOP = 0x8;
        constexpr   int SEQDMA_CPU_CH2_CPU_STOP_OFFSET = 3;
        constexpr   int SEQDMA_CPU_CH2_CPU_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_CPU_CH2_CPU_NEXT = 0x4;
        constexpr   int SEQDMA_CPU_CH2_CPU_NEXT_OFFSET = 2;
        constexpr   int SEQDMA_CPU_CH2_CPU_NEXT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_CPU_CH2_CPU_ARM = 0x2;
        constexpr   int SEQDMA_CPU_CH2_CPU_ARM_OFFSET = 1;
        constexpr   int SEQDMA_CPU_CH2_CPU_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_CPU_CH2_CPU_WRDMA = 0x1;
        constexpr   int SEQDMA_CPU_CH2_CPU_WRDMA_OFFSET = 0;
        constexpr   int SEQDMA_CPU_CH2_CPU_WRDMA_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_FLAG_DUAL_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_FLAG_DUAL_CH2 = 0x1c4;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_FLAG_DUAL_CH2_TRIG_SYNC = 0x1000;
        constexpr   int SEQDMA_FLAG_DUAL_CH2_TRIG_SYNC_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_FLAG_DUAL_CH2_FLAGDUAL_WE = 0x200;
        constexpr   int SEQDMA_FLAG_DUAL_CH2_FLAGDUAL_WE_OFFSET = 9;
        constexpr   int SEQDMA_FLAG_DUAL_CH2_FLAGDUAL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_FLAG_DUAL_CH2_DUAL_LINK = 0x100;
        constexpr   int SEQDMA_FLAG_DUAL_CH2_DUAL_LINK_OFFSET = 8;
        constexpr   int SEQDMA_FLAG_DUAL_CH2_DUAL_LINK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_FLAG_DUAL_CH2_FLAGS = 0xff;
        constexpr   int SEQDMA_FLAG_DUAL_CH2_FLAGS_OFFSET = 0;
        constexpr   int SEQDMA_FLAG_DUAL_CH2_FLAGS_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_STATUS_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_STATUS_CH2 = 0x1c5;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_STATUS_CH2_ECFF = 0x8000;
        constexpr   int SEQDMA_STATUS_CH2_ECFF_OFFSET = 15;
        constexpr   int SEQDMA_STATUS_CH2_ECFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_STATUS_CH2_M2DFHF = 0x4000;
        constexpr   int SEQDMA_STATUS_CH2_M2DFHF_OFFSET = 14;
        constexpr   int SEQDMA_STATUS_CH2_M2DFHF_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_STATUS_CH2_M2DFE = 0x2000;
        constexpr   int SEQDMA_STATUS_CH2_M2DFE_OFFSET = 13;
        constexpr   int SEQDMA_STATUS_CH2_M2DFE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_STATUS_CH2_WORDS = 0x1fe0;
        constexpr   int SEQDMA_STATUS_CH2_WORDS_OFFSET = 5;
        constexpr   int SEQDMA_STATUS_CH2_WORDS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_STATUS_CH2_SEQSTATE = 0x1f;
        constexpr   int SEQDMA_STATUS_CH2_SEQSTATE_OFFSET = 0;
        constexpr   int SEQDMA_STATUS_CH2_SEQSTATE_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_CURDMA_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_CURDMA_CH2 = 0x1c6;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_CURDMA_CH2_CUR_DMA = 0x7ff;
        constexpr   int SEQDMA_CURDMA_CH2_CUR_DMA_OFFSET = 0;
        constexpr   int SEQDMA_CURDMA_CH2_CUR_DMA_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_DMA1_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_DMA1_CH2 = 0x1c7;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA1_CH2_WAVE_ADDR_OFFSET_M = 0xffff;
        constexpr   int SEQDMA_DMA1_CH2_WAVE_ADDR_OFFSET_M_OFFSET = 0;
        constexpr   int SEQDMA_DMA1_CH2_WAVE_ADDR_OFFSET_M_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_DMA2_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_DMA2_CH2 = 0x1c8;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA2_CH2_WAVE_LEN_L = 0xffff;
        constexpr   int SEQDMA_DMA2_CH2_WAVE_LEN_L_OFFSET = 0;
        constexpr   int SEQDMA_DMA2_CH2_WAVE_LEN_L_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_DMA3_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_DMA3_CH2 = 0x1c9;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA3_CH2_STOP_OFFSET_L = 0xffff;
        constexpr   int SEQDMA_DMA3_CH2_STOP_OFFSET_L_OFFSET = 0;
        constexpr   int SEQDMA_DMA3_CH2_STOP_OFFSET_L_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_DMA4_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_DMA4_CH2 = 0x1ca;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA4_CH2_WAVE_ADDR_OFFSET_H = 0xc000;
        constexpr   int SEQDMA_DMA4_CH2_WAVE_ADDR_OFFSET_H_OFFSET = 14;
        constexpr   int SEQDMA_DMA4_CH2_WAVE_ADDR_OFFSET_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA4_CH2_WAVE_LEN_H = 0x3000;
        constexpr   int SEQDMA_DMA4_CH2_WAVE_LEN_H_OFFSET = 12;
        constexpr   int SEQDMA_DMA4_CH2_WAVE_LEN_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA4_CH2_STOP_OFFSET_H = 0xc00;
        constexpr   int SEQDMA_DMA4_CH2_STOP_OFFSET_H_OFFSET = 10;
        constexpr   int SEQDMA_DMA4_CH2_STOP_OFFSET_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA4_CH2_WAVE_REPEAT = 0x3ff;
        constexpr   int SEQDMA_DMA4_CH2_WAVE_REPEAT_OFFSET = 0;
        constexpr   int SEQDMA_DMA4_CH2_WAVE_REPEAT_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_DMA5_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_DMA5_CH2 = 0x1cb;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA5_CH2_SET_FLAG = 0xff00;
        constexpr   int SEQDMA_DMA5_CH2_SET_FLAG_OFFSET = 8;
        constexpr   int SEQDMA_DMA5_CH2_SET_FLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA5_CH2_RST_FLAG = 0xff;
        constexpr   int SEQDMA_DMA5_CH2_RST_FLAG_OFFSET = 0;
        constexpr   int SEQDMA_DMA5_CH2_RST_FLAG_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_DMA6_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_DMA6_CH2 = 0x1cc;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA6_CH2_MARKER_OFFSET_L = 0xffff;
        constexpr   int SEQDMA_DMA6_CH2_MARKER_OFFSET_L_OFFSET = 0;
        constexpr   int SEQDMA_DMA6_CH2_MARKER_OFFSET_L_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_DMA7_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_DMA7_CH2 = 0x1cd;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA7_CH2_MARKER_OFFSET_H = 0xc000;
        constexpr   int SEQDMA_DMA7_CH2_MARKER_OFFSET_H_OFFSET = 14;
        constexpr   int SEQDMA_DMA7_CH2_MARKER_OFFSET_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA7_CH2_MARKER_FLAG = 0x2000;
        constexpr   int SEQDMA_DMA7_CH2_MARKER_FLAG_OFFSET = 13;
        constexpr   int SEQDMA_DMA7_CH2_MARKER_FLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA7_CH2_MARKER_SS = 0x1000;
        constexpr   int SEQDMA_DMA7_CH2_MARKER_SS_OFFSET = 12;
        constexpr   int SEQDMA_DMA7_CH2_MARKER_SS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA7_CH2_FRAME_FLAG = 0x800;
        constexpr   int SEQDMA_DMA7_CH2_FRAME_FLAG_OFFSET = 11;
        constexpr   int SEQDMA_DMA7_CH2_FRAME_FLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA7_CH2_STOP_FLAG = 0x400;
        constexpr   int SEQDMA_DMA7_CH2_STOP_FLAG_OFFSET = 10;
        constexpr   int SEQDMA_DMA7_CH2_STOP_FLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA7_CH2_RST_OFFSET = 0x200;
        constexpr   int SEQDMA_DMA7_CH2_RST_OFFSET_OFFSET = 9;
        constexpr   int SEQDMA_DMA7_CH2_RST_OFFSET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA7_CH2_NEXT_IMMEDIATE = 0x100;
        constexpr   int SEQDMA_DMA7_CH2_NEXT_IMMEDIATE_OFFSET = 8;
        constexpr   int SEQDMA_DMA7_CH2_NEXT_IMMEDIATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA7_CH2_CAD_OVER_DIS = 0x2;
        constexpr   int SEQDMA_DMA7_CH2_CAD_OVER_DIS_OFFSET = 1;
        constexpr   int SEQDMA_DMA7_CH2_CAD_OVER_DIS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA7_CH2_NEXT_ENABLE = 0x1;
        constexpr   int SEQDMA_DMA7_CH2_NEXT_ENABLE_OFFSET = 0;
        constexpr   int SEQDMA_DMA7_CH2_NEXT_ENABLE_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_DMA8_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_DMA8_CH2 = 0x1ce;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA8_CH2_JUMP_DMA = 0x7ff;
        constexpr   int SEQDMA_DMA8_CH2_JUMP_DMA_OFFSET = 0;
        constexpr   int SEQDMA_DMA8_CH2_JUMP_DMA_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_DMA9_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_DMA9_CH2 = 0x1cf;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA9_CH2_WAVE_ADDR_OFFSET_L = 0xf000;
        constexpr   int SEQDMA_DMA9_CH2_WAVE_ADDR_OFFSET_L_OFFSET = 12;
        constexpr   int SEQDMA_DMA9_CH2_WAVE_ADDR_OFFSET_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_DMA9_CH2_LOOP_COUNT = 0x3ff;
        constexpr   int SEQDMA_DMA9_CH2_LOOP_COUNT_OFFSET = 0;
        constexpr   int SEQDMA_DMA9_CH2_LOOP_COUNT_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_SYNSEL1_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_SYNSEL1_CH2 = 0x1d0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_SYNSEL1_CH2_SYN_SEL_ARM = 0x7;
        constexpr   int SEQDMA_SYNSEL1_CH2_SYN_SEL_ARM_OFFSET = 0;
        constexpr   int SEQDMA_SYNSEL1_CH2_SYN_SEL_ARM_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_SYNSEL2_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_SYNSEL2_CH2 = 0x1d1;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_SYNSEL2_CH2_SYN_SEL_NEXT = 0x70;
        constexpr   int SEQDMA_SYNSEL2_CH2_SYN_SEL_NEXT_OFFSET = 4;
        constexpr   int SEQDMA_SYNSEL2_CH2_SYN_SEL_NEXT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_SYNSEL2_CH2_SYN_SEL_STOP = 0x7;
        constexpr   int SEQDMA_SYNSEL2_CH2_SYN_SEL_STOP_OFFSET = 0;
        constexpr   int SEQDMA_SYNSEL2_CH2_SYN_SEL_STOP_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_SYNEN_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_SYNEN_CH2 = 0x1d2;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_SYNEN_CH2_SYNENA_NEXT = 0x20;
        constexpr   int SEQDMA_SYNEN_CH2_SYNENA_NEXT_OFFSET = 5;
        constexpr   int SEQDMA_SYNEN_CH2_SYNENA_NEXT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_SYNEN_CH2_SLAVE_NEXT = 0x10;
        constexpr   int SEQDMA_SYNEN_CH2_SLAVE_NEXT_OFFSET = 4;
        constexpr   int SEQDMA_SYNEN_CH2_SLAVE_NEXT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_SYNEN_CH2_SYNENA_ARM = 0x8;
        constexpr   int SEQDMA_SYNEN_CH2_SYNENA_ARM_OFFSET = 3;
        constexpr   int SEQDMA_SYNEN_CH2_SYNENA_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_SYNEN_CH2_SYNENA_STOP = 0x4;
        constexpr   int SEQDMA_SYNEN_CH2_SYNENA_STOP_OFFSET = 2;
        constexpr   int SEQDMA_SYNEN_CH2_SYNENA_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_SYNEN_CH2_SLAVE_ARM = 0x2;
        constexpr   int SEQDMA_SYNEN_CH2_SLAVE_ARM_OFFSET = 1;
        constexpr   int SEQDMA_SYNEN_CH2_SLAVE_ARM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_SYNEN_CH2_SLAVE_STOP = 0x1;
        constexpr   int SEQDMA_SYNEN_CH2_SLAVE_STOP_OFFSET = 0;
        constexpr   int SEQDMA_SYNEN_CH2_SLAVE_STOP_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_RST_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_RST_CH2 = 0x1d3;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_RST_CH2_RST = 0x1;
        constexpr   int SEQDMA_RST_CH2_RST_OFFSET = 0;
        constexpr   int SEQDMA_RST_CH2_RST_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_MODE_MARK_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_MODE_MARK_CH2 = 0x1d4;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_MODE_MARK_CH2_SEQ_MODE = 0x8000;
        constexpr   int SEQDMA_MODE_MARK_CH2_SEQ_MODE_OFFSET = 15;
        constexpr   int SEQDMA_MODE_MARK_CH2_SEQ_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_MODE_MARK_CH2_MARKER_SYN = 0xff;
        constexpr   int SEQDMA_MODE_MARK_CH2_MARKER_SYN_OFFSET = 0;
        constexpr   int SEQDMA_MODE_MARK_CH2_MARKER_SYN_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_AWG1_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_AWG1_CH2 = 0x1d5;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_AWG1_CH2_AWG_WAVE_LEN_H = 0xf000;
        constexpr   int SEQDMA_AWG1_CH2_AWG_WAVE_LEN_H_OFFSET = 12;
        constexpr   int SEQDMA_AWG1_CH2_AWG_WAVE_LEN_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_AWG1_CH2_AWG_WAVE_LEN_L = 0x300;
        constexpr   int SEQDMA_AWG1_CH2_AWG_WAVE_LEN_L_OFFSET = 8;
        constexpr   int SEQDMA_AWG1_CH2_AWG_WAVE_LEN_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_AWG1_CH2_MARKER_OFFSET_H2 = 0xf0;
        constexpr   int SEQDMA_AWG1_CH2_MARKER_OFFSET_H2_OFFSET = 4;
        constexpr   int SEQDMA_AWG1_CH2_MARKER_OFFSET_H2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_AWG1_CH2_MARKER_OFFSET_L2 = 0x3;
        constexpr   int SEQDMA_AWG1_CH2_MARKER_OFFSET_L2_OFFSET = 0;
        constexpr   int SEQDMA_AWG1_CH2_MARKER_OFFSET_L2_RESET = 0x0;
        // Definitions for SEQDMA_AWGHSB::SEQDMA_AWG2_CH2
        constexpr  XDB::REG_ADDR_TYPE SEQDMA_AWG2_CH2 = 0x1d6;
        constexpr   XDB::REG_MASK_TYPE SEQDMA_AWG2_CH2_AWG_WAVE_ADDR_OFFSET_L = 0x3;
        constexpr   int SEQDMA_AWG2_CH2_AWG_WAVE_ADDR_OFFSET_L_OFFSET = 0;
        constexpr   int SEQDMA_AWG2_CH2_AWG_WAVE_ADDR_OFFSET_L_RESET = 0x0;
      // End Module SEQDMA
      // Begin Module DSPDAT
        // Definitions for DSPDAT_AWGHSB::DSPDAT_TEST_CH1
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_TEST_CH1 = 0x160;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_TEST_CH1_DAT = 0xffff;
        constexpr   int DSPDAT_TEST_CH1_DAT_OFFSET = 0;
        constexpr   int DSPDAT_TEST_CH1_DAT_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_STAT_CH1
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_STAT_CH1 = 0x161;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_STAT_CH1_DSP_STATE = 0xf0;
        constexpr   int DSPDAT_STAT_CH1_DSP_STATE_OFFSET = 4;
        constexpr   int DSPDAT_STAT_CH1_DSP_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_STAT_CH1_INT_MUXSEL = 0x4;
        constexpr   int DSPDAT_STAT_CH1_INT_MUXSEL_OFFSET = 2;
        constexpr   int DSPDAT_STAT_CH1_INT_MUXSEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_STAT_CH1_NORMAL_RUN = 0x2;
        constexpr   int DSPDAT_STAT_CH1_NORMAL_RUN_OFFSET = 1;
        constexpr   int DSPDAT_STAT_CH1_NORMAL_RUN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_STAT_CH1_SSRUN = 0x1;
        constexpr   int DSPDAT_STAT_CH1_SSRUN_OFFSET = 0;
        constexpr   int DSPDAT_STAT_CH1_SSRUN_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_CPU_CH1
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_CPU_CH1 = 0x162;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_CPU_CH1_CPU_TRIG = 0x1;
        constexpr   int DSPDAT_CPU_CH1_CPU_TRIG_OFFSET = 0;
        constexpr   int DSPDAT_CPU_CH1_CPU_TRIG_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_SYNC_CH1
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_SYNC_CH1 = 0x163;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_SYNC_CH1_SYNC_EN_TRIG = 0x200;
        constexpr   int DSPDAT_SYNC_CH1_SYNC_EN_TRIG_OFFSET = 9;
        constexpr   int DSPDAT_SYNC_CH1_SYNC_EN_TRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_SYNC_CH1_SLAVE_TRIG = 0x100;
        constexpr   int DSPDAT_SYNC_CH1_SLAVE_TRIG_OFFSET = 8;
        constexpr   int DSPDAT_SYNC_CH1_SLAVE_TRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_SYNC_CH1_SYN_SEL_TRIG = 0x7;
        constexpr   int DSPDAT_SYNC_CH1_SYN_SEL_TRIG_OFFSET = 0;
        constexpr   int DSPDAT_SYNC_CH1_SYN_SEL_TRIG_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_TWRDL_CH1
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_TWRDL_CH1 = 0x164;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_TWRDL_CH1_TUNING_WORD1 = 0xffff;
        constexpr   int DSPDAT_TWRDL_CH1_TUNING_WORD1_OFFSET = 0;
        constexpr   int DSPDAT_TWRDL_CH1_TUNING_WORD1_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_TWRDM_CH1
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_TWRDM_CH1 = 0x165;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_TWRDM_CH1_TUNING_WORD2 = 0xffff;
        constexpr   int DSPDAT_TWRDM_CH1_TUNING_WORD2_OFFSET = 0;
        constexpr   int DSPDAT_TWRDM_CH1_TUNING_WORD2_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_TWRDH_CH1
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_TWRDH_CH1 = 0x166;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_TWRDH_CH1_TUNING_WORD3 = 0xffff;
        constexpr   int DSPDAT_TWRDH_CH1_TUNING_WORD3_OFFSET = 0;
        constexpr   int DSPDAT_TWRDH_CH1_TUNING_WORD3_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_MISC_CH1
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_MISC_CH1 = 0x167;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_MISC_CH1_SS = 0x80;
        constexpr   int DSPDAT_MISC_CH1_SS_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_MISC_CH1_TEST_IDLE = 0x20;
        constexpr   int DSPDAT_MISC_CH1_TEST_IDLE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_MISC_CH1_COMPLEX = 0x2;
        constexpr   int DSPDAT_MISC_CH1_COMPLEX_OFFSET = 1;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_PCD_CH1
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_PCD_CH1 = 0x168;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_PCD_CH1_PCD = 0xffff;
        constexpr   int DSPDAT_PCD_CH1_PCD_OFFSET = 0;
        constexpr   int DSPDAT_PCD_CH1_PCD_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_INTERP_CH1
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_INTERP_CH1 = 0x169;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_INTERP_CH1_DAT = 0x3;
        constexpr   int DSPDAT_INTERP_CH1_DAT_OFFSET = 0;
        constexpr   int DSPDAT_INTERP_CH1_DAT_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_DELAY_CH1
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_DELAY_CH1 = 0x16a;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DELAY_CH1_MARKER_DELAY = 0xff00;
        constexpr   int DSPDAT_DELAY_CH1_MARKER_DELAY_OFFSET = 8;
        constexpr   int DSPDAT_DELAY_CH1_MARKER_DELAY_RESET = 0x19;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DELAY_CH1_OOR_ERR = 0x80;
        constexpr   int DSPDAT_DELAY_CH1_OOR_ERR_OFFSET = 7;
        constexpr   int DSPDAT_DELAY_CH1_OOR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DELAY_CH1_FINE_DELAY_SELECT = 0x3;
        constexpr   int DSPDAT_DELAY_CH1_FINE_DELAY_SELECT_OFFSET = 0;
        constexpr   int DSPDAT_DELAY_CH1_FINE_DELAY_SELECT_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_SCALE_CH1
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_SCALE_CH1 = 0x16b;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_SCALE_CH1_DAT = 0xffff;
        constexpr   int DSPDAT_SCALE_CH1_DAT_OFFSET = 0;
        constexpr   int DSPDAT_SCALE_CH1_DAT_RESET = 0x7fff;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_MODSIGN_CH1
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_MODSIGN_CH1 = 0x16c;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_MODSIGN_CH1_MODULATOR_SIGN = 0x1;
        constexpr   int DSPDAT_MODSIGN_CH1_MODULATOR_SIGN_OFFSET = 0;
        constexpr   int DSPDAT_MODSIGN_CH1_MODULATOR_SIGN_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_DDSRST_CH1
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_DDSRST_CH1 = 0x16d;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DDSRST_CH1_DUAL_DDSRST_WE = 0x200;
        constexpr   int DSPDAT_DDSRST_CH1_DUAL_DDSRST_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DDSRST_CH1_DUAL_DDSRST = 0x100;
        constexpr   int DSPDAT_DDSRST_CH1_DUAL_DDSRST_OFFSET = 8;
        constexpr   int DSPDAT_DDSRST_CH1_DUAL_DDSRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DDSRST_CH1_LOCAL_DDSRST = 0x1;
        constexpr   int DSPDAT_DDSRST_CH1_LOCAL_DDSRST_OFFSET = 0;
        constexpr   int DSPDAT_DDSRST_CH1_LOCAL_DDSRST_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_DSPCNT1_CH1
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_DSPCNT1_CH1 = 0x16e;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DSPCNT1_CH1_DSPCNT_L = 0xffff;
        constexpr   int DSPDAT_DSPCNT1_CH1_DSPCNT_L_OFFSET = 0;
        constexpr   int DSPDAT_DSPCNT1_CH1_DSPCNT_L_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_DSPCNT2_CH1
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_DSPCNT2_CH1 = 0x16f;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DSPCNT2_CH1_MODE_WE = 0x8000;
        constexpr   int DSPDAT_DSPCNT2_CH1_MODE_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DSPCNT2_CH1_ENA = 0x4000;
        constexpr   int DSPDAT_DSPCNT2_CH1_ENA_OFFSET = 14;
        constexpr   int DSPDAT_DSPCNT2_CH1_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DSPCNT2_CH1_DUAL = 0x2000;
        constexpr   int DSPDAT_DSPCNT2_CH1_DUAL_OFFSET = 13;
        constexpr   int DSPDAT_DSPCNT2_CH1_DUAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DSPCNT2_CH1_DSPCNTH_WE = 0x1000;
        constexpr   int DSPDAT_DSPCNT2_CH1_DSPCNTH_WE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DSPCNT2_CH1_DSPCNTH = 0xfff;
        constexpr   int DSPDAT_DSPCNT2_CH1_DSPCNTH_OFFSET = 0;
        constexpr   int DSPDAT_DSPCNT2_CH1_DSPCNTH_RESET = 0x0;
      // End Module DSPDAT
      // Begin Module DSPDAT
        // Definitions for DSPDAT_AWGHSB::DSPDAT_TEST_CH2
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_TEST_CH2 = 0x1e0;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_TEST_CH2_DAT = 0xffff;
        constexpr   int DSPDAT_TEST_CH2_DAT_OFFSET = 0;
        constexpr   int DSPDAT_TEST_CH2_DAT_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_STAT_CH2
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_STAT_CH2 = 0x1e1;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_STAT_CH2_DSP_STATE = 0xf0;
        constexpr   int DSPDAT_STAT_CH2_DSP_STATE_OFFSET = 4;
        constexpr   int DSPDAT_STAT_CH2_DSP_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_STAT_CH2_INT_MUXSEL = 0x4;
        constexpr   int DSPDAT_STAT_CH2_INT_MUXSEL_OFFSET = 2;
        constexpr   int DSPDAT_STAT_CH2_INT_MUXSEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_STAT_CH2_NORMAL_RUN = 0x2;
        constexpr   int DSPDAT_STAT_CH2_NORMAL_RUN_OFFSET = 1;
        constexpr   int DSPDAT_STAT_CH2_NORMAL_RUN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_STAT_CH2_SSRUN = 0x1;
        constexpr   int DSPDAT_STAT_CH2_SSRUN_OFFSET = 0;
        constexpr   int DSPDAT_STAT_CH2_SSRUN_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_CPU_CH2
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_CPU_CH2 = 0x1e2;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_CPU_CH2_CPU_TRIG = 0x1;
        constexpr   int DSPDAT_CPU_CH2_CPU_TRIG_OFFSET = 0;
        constexpr   int DSPDAT_CPU_CH2_CPU_TRIG_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_SYNC_CH2
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_SYNC_CH2 = 0x1e3;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_SYNC_CH2_SYNC_EN_TRIG = 0x200;
        constexpr   int DSPDAT_SYNC_CH2_SYNC_EN_TRIG_OFFSET = 9;
        constexpr   int DSPDAT_SYNC_CH2_SYNC_EN_TRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_SYNC_CH2_SLAVE_TRIG = 0x100;
        constexpr   int DSPDAT_SYNC_CH2_SLAVE_TRIG_OFFSET = 8;
        constexpr   int DSPDAT_SYNC_CH2_SLAVE_TRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_SYNC_CH2_SYN_SEL_TRIG = 0x7;
        constexpr   int DSPDAT_SYNC_CH2_SYN_SEL_TRIG_OFFSET = 0;
        constexpr   int DSPDAT_SYNC_CH2_SYN_SEL_TRIG_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_TWRDL_CH2
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_TWRDL_CH2 = 0x1e4;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_TWRDL_CH2_TUNING_WORD1 = 0xffff;
        constexpr   int DSPDAT_TWRDL_CH2_TUNING_WORD1_OFFSET = 0;
        constexpr   int DSPDAT_TWRDL_CH2_TUNING_WORD1_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_TWRDM_CH2
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_TWRDM_CH2 = 0x1e5;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_TWRDM_CH2_TUNING_WORD2 = 0xffff;
        constexpr   int DSPDAT_TWRDM_CH2_TUNING_WORD2_OFFSET = 0;
        constexpr   int DSPDAT_TWRDM_CH2_TUNING_WORD2_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_TWRDH_CH2
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_TWRDH_CH2 = 0x1e6;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_TWRDH_CH2_TUNING_WORD3 = 0xffff;
        constexpr   int DSPDAT_TWRDH_CH2_TUNING_WORD3_OFFSET = 0;
        constexpr   int DSPDAT_TWRDH_CH2_TUNING_WORD3_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_MISC_CH2
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_MISC_CH2 = 0x1e7;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_MISC_CH2_SS = 0x80;
        constexpr   int DSPDAT_MISC_CH2_SS_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_MISC_CH2_TEST_IDLE = 0x20;
        constexpr   int DSPDAT_MISC_CH2_TEST_IDLE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_MISC_CH2_COMPLEX = 0x2;
        constexpr   int DSPDAT_MISC_CH2_COMPLEX_OFFSET = 1;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_PCD_CH2
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_PCD_CH2 = 0x1e8;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_PCD_CH2_PCD = 0xffff;
        constexpr   int DSPDAT_PCD_CH2_PCD_OFFSET = 0;
        constexpr   int DSPDAT_PCD_CH2_PCD_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_INTERP_CH2
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_INTERP_CH2 = 0x1e9;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_INTERP_CH2_DAT = 0x3;
        constexpr   int DSPDAT_INTERP_CH2_DAT_OFFSET = 0;
        constexpr   int DSPDAT_INTERP_CH2_DAT_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_DELAY_CH2
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_DELAY_CH2 = 0x1ea;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DELAY_CH2_MARKER_DELAY = 0xff00;
        constexpr   int DSPDAT_DELAY_CH2_MARKER_DELAY_OFFSET = 8;
        constexpr   int DSPDAT_DELAY_CH2_MARKER_DELAY_RESET = 0x19;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DELAY_CH2_OOR_ERR = 0x80;
        constexpr   int DSPDAT_DELAY_CH2_OOR_ERR_OFFSET = 7;
        constexpr   int DSPDAT_DELAY_CH2_OOR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DELAY_CH2_FINE_DELAY_SELECT = 0x3;
        constexpr   int DSPDAT_DELAY_CH2_FINE_DELAY_SELECT_OFFSET = 0;
        constexpr   int DSPDAT_DELAY_CH2_FINE_DELAY_SELECT_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_SCALE_CH2
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_SCALE_CH2 = 0x1eb;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_SCALE_CH2_DAT = 0xffff;
        constexpr   int DSPDAT_SCALE_CH2_DAT_OFFSET = 0;
        constexpr   int DSPDAT_SCALE_CH2_DAT_RESET = 0x7fff;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_MODSIGN_CH2
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_MODSIGN_CH2 = 0x1ec;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_MODSIGN_CH2_MODULATOR_SIGN = 0x1;
        constexpr   int DSPDAT_MODSIGN_CH2_MODULATOR_SIGN_OFFSET = 0;
        constexpr   int DSPDAT_MODSIGN_CH2_MODULATOR_SIGN_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_DDSRST_CH2
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_DDSRST_CH2 = 0x1ed;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DDSRST_CH2_DUAL_DDSRST_WE = 0x200;
        constexpr   int DSPDAT_DDSRST_CH2_DUAL_DDSRST_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DDSRST_CH2_DUAL_DDSRST = 0x100;
        constexpr   int DSPDAT_DDSRST_CH2_DUAL_DDSRST_OFFSET = 8;
        constexpr   int DSPDAT_DDSRST_CH2_DUAL_DDSRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DDSRST_CH2_LOCAL_DDSRST = 0x1;
        constexpr   int DSPDAT_DDSRST_CH2_LOCAL_DDSRST_OFFSET = 0;
        constexpr   int DSPDAT_DDSRST_CH2_LOCAL_DDSRST_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_DSPCNT1_CH2
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_DSPCNT1_CH2 = 0x1ee;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DSPCNT1_CH2_DSPCNT_L = 0xffff;
        constexpr   int DSPDAT_DSPCNT1_CH2_DSPCNT_L_OFFSET = 0;
        constexpr   int DSPDAT_DSPCNT1_CH2_DSPCNT_L_RESET = 0x0;
        // Definitions for DSPDAT_AWGHSB::DSPDAT_DSPCNT2_CH2
        constexpr  XDB::REG_ADDR_TYPE DSPDAT_DSPCNT2_CH2 = 0x1ef;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DSPCNT2_CH2_MODE_WE = 0x8000;
        constexpr   int DSPDAT_DSPCNT2_CH2_MODE_WE_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DSPCNT2_CH2_ENA = 0x4000;
        constexpr   int DSPDAT_DSPCNT2_CH2_ENA_OFFSET = 14;
        constexpr   int DSPDAT_DSPCNT2_CH2_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DSPCNT2_CH2_DUAL = 0x2000;
        constexpr   int DSPDAT_DSPCNT2_CH2_DUAL_OFFSET = 13;
        constexpr   int DSPDAT_DSPCNT2_CH2_DUAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DSPCNT2_CH2_DSPCNTH_WE = 0x1000;
        constexpr   int DSPDAT_DSPCNT2_CH2_DSPCNTH_WE_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE DSPDAT_DSPCNT2_CH2_DSPCNTH = 0xfff;
        constexpr   int DSPDAT_DSPCNT2_CH2_DSPCNTH_OFFSET = 0;
        constexpr   int DSPDAT_DSPCNT2_CH2_DSPCNTH_RESET = 0x0;
        // End Module DSPDAT
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("AWGHSB");
            // Module SCB2LCB
            myRegs.add(new XDB::RegisterInfo("BURST_CNTH", BURST_CNTH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BURST_CNTL", BURST_CNTL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(FPGA_REV_EE_WDAT), static_cast<unsigned int>(FPGA_REV_EE_WDAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SCB_BD_ID", SCB_BD_ID, 0, 0x0));
            // Module DCMDAC
            myRegs.add(new XDB::RegisterInfo("CH1_DAC_DATA", CH1_DAC_DATA, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH1_DAC_INST", CH1_DAC_INST, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("CH1_DAC_STAT", CH1_DAC_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CH2_DAC_DATA", CH2_DAC_DATA, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH2_DAC_INST", CH2_DAC_INST, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("CH2_DAC_STAT", CH2_DAC_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCM_CLKENA", DCM_CLKENA, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("DCM_QKCAL", DCM_QKCAL, 0, 0x1f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCM_QKCAL_FIRST), static_cast<unsigned int>(DCM_QKCAL_FIRST),
                           "W", static_cast<unsigned int>(DCM_QKCAL_CH2_INC), static_cast<unsigned int>(DCM_QKCAL_CH2_INC),
                           "W", static_cast<unsigned int>(DCM_QKCAL_CH2_RST), static_cast<unsigned int>(DCM_QKCAL_CH2_RST),
                           "W", static_cast<unsigned int>(DCM_QKCAL_CH1_INC), static_cast<unsigned int>(DCM_QKCAL_CH1_INC),
                           "W", static_cast<unsigned int>(DCM_QKCAL_CH1_RST), static_cast<unsigned int>(DCM_QKCAL_CH1_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCM_STAT", DCM_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCM_TEST", DCM_TEST, 0, 0xffff));
            // Module SYNC
            myRegs.add(new XDB::RegisterInfo("SYN_EXT_DRV", SYN_EXT_DRV, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("SYN_EXT_RCV", SYN_EXT_RCV, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("SYN_INT_DRV", SYN_INT_DRV, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("SYN_INT_RCV", SYN_INT_RCV, 0, 0xff));
            // Module AD9956_DIV
            myRegs.add(new XDB::RegisterInfo("DDS_CTRL_DIV", DDS_CTRL_DIV, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("DDS_DAT1_DIV", DDS_DAT1_DIV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DDS_DAT2_DIV", DDS_DAT2_DIV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DDS_DAT3_DIV", DDS_DAT3_DIV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DDS_DAT4_DIV", DDS_DAT4_DIV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DDS_INST_DIV", DDS_INST_DIV, 0, 0x9f));
            myRegs.add(new XDB::RegisterInfo("DDS_IORST_DIV", DDS_IORST_DIV, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DDS_IORST_DIV_RST), static_cast<unsigned int>(DDS_IORST_DIV_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DDS_IOUPD_DIV", DDS_IOUPD_DIV, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DDS_IOUPD_DIV_DAT), static_cast<unsigned int>(DDS_IOUPD_DIV_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DDS_STAT_DIV", DDS_STAT_DIV, 0, 0x0));
            // Module AD9956_FR
            myRegs.add(new XDB::RegisterInfo("DDS_CTRL_FR", DDS_CTRL_FR, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("DDS_DAT1_FR", DDS_DAT1_FR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DDS_DAT2_FR", DDS_DAT2_FR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DDS_DAT3_FR", DDS_DAT3_FR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DDS_DAT4_FR", DDS_DAT4_FR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DDS_INST_FR", DDS_INST_FR, 0, 0x9f));
            myRegs.add(new XDB::RegisterInfo("DDS_IORST_FR", DDS_IORST_FR, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DDS_IORST_FR_RST), static_cast<unsigned int>(DDS_IORST_FR_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DDS_IOUPD_FR", DDS_IOUPD_FR, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DDS_IOUPD_FR_DAT), static_cast<unsigned int>(DDS_IOUPD_FR_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DDS_STAT_FR", DDS_STAT_FR, 0, 0x0));
            // Module CPLD1
            myRegs.add(new XDB::RegisterInfo("CPLD1_CH1_ABUSCAL", CPLD1_CH1_ABUSCAL, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("CPLD1_CH1_ABUSSENS", CPLD1_CH1_ABUSSENS, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("CPLD1_CH1_ATTEN", CPLD1_CH1_ATTEN, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("CPLD1_CH1_DUTIO", CPLD1_CH1_DUTIO, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CPLD1_CH1_NEGCOMP", CPLD1_CH1_NEGCOMP, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CPLD1_CH1_POSCOMP", CPLD1_CH1_POSCOMP, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CPLD1_CH1_SRCSEL", CPLD1_CH1_SRCSEL, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("CPLD1_CH2_ABUSCAL", CPLD1_CH2_ABUSCAL, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("CPLD1_CH2_ATTEN", CPLD1_CH2_ATTEN, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("CPLD1_CH2_DUTIO", CPLD1_CH2_DUTIO, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CPLD1_CH2_NEGCOMP", CPLD1_CH2_NEGCOMP, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CPLD1_CH2_POSCOMP", CPLD1_CH2_POSCOMP, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CPLD1_CH2_SRCSEL", CPLD1_CH2_SRCSEL, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("CPLD1_REV", CPLD1_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CPLD1_STAT", CPLD1_STAT, 0, 0x0));
            // Module CPLD2
            myRegs.add(new XDB::RegisterInfo("CPLD2_CH1_ATTEN1", CPLD2_CH1_ATTEN1, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("CPLD2_CH1_ATTEN3", CPLD2_CH1_ATTEN3, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CPLD2_CH1_ATTEN4", CPLD2_CH1_ATTEN4, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CPLD2_CH1_COAX", CPLD2_CH1_COAX, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CPLD2_CH1_COMSELREL", CPLD2_CH1_COMSELREL, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CPLD2_CH1_FILTREL", CPLD2_CH1_FILTREL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CPLD2_CH1_OFFDAC", CPLD2_CH1_OFFDAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CPLD2_CH2_ATTEN1", CPLD2_CH2_ATTEN1, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("CPLD2_CH2_ATTEN3", CPLD2_CH2_ATTEN3, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CPLD2_CH2_ATTEN4", CPLD2_CH2_ATTEN4, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CPLD2_CH2_COAX", CPLD2_CH2_COAX, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CPLD2_CH2_COMSELREL", CPLD2_CH2_COMSELREL, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CPLD2_CH2_FILTREL", CPLD2_CH2_FILTREL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CPLD2_CH2_OFFDAC", CPLD2_CH2_OFFDAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CPLD2_CLKGEN", CPLD2_CLKGEN, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("CPLD2_CLKSEL", CPLD2_CLKSEL, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("CPLD2_ISMPL", CPLD2_ISMPL, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("CPLD2_REV", CPLD2_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CPLD2_STAT", CPLD2_STAT, 0, 0x0));
            // Module MEMPRT_CH1
            myRegs.add(new XDB::RegisterInfo("MEMPRT_DAT_CH1", MEMPRT_DAT_CH1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MEMPRT_TEST_CH1", MEMPRT_TEST_CH1, 0, 0xffff));
            // Module MEMPRT_CH2
            myRegs.add(new XDB::RegisterInfo("MEMPRT_DAT_CH2", MEMPRT_DAT_CH2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MEMPRT_TEST_CH2", MEMPRT_TEST_CH2, 0, 0xffff));
            // Module MEMDMA_CH1
            myRegs.add(new XDB::RegisterInfo("MEMDMA_ADDRH_CH1", MEMDMA_ADDRH_CH1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("MEMDMA_ADDRL_CH1", MEMDMA_ADDRL_CH1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MEMDMA_DELAY_CH1", MEMDMA_DELAY_CH1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MEMDMA_HOVR_CH1", MEMDMA_HOVR_CH1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("MEMDMA_LENH_CH1", MEMDMA_LENH_CH1, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("MEMDMA_LENL_CH1", MEMDMA_LENL_CH1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MEMDMA_RD_CH1", MEMDMA_RD_CH1, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(MEMDMA_RD_CH1_MEMDMA_RD), static_cast<unsigned int>(MEMDMA_RD_CH1_MEMDMA_RD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MEMDMA_RST_CH1", MEMDMA_RST_CH1, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(MEMDMA_RST_CH1_MEMDMA_RST), static_cast<unsigned int>(MEMDMA_RST_CH1_MEMDMA_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MEMDMA_SRC_CH1", MEMDMA_SRC_CH1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("MEMDMA_STAT_CH1", MEMDMA_STAT_CH1, 0, 0x70));
            myRegs.add(new XDB::RegisterInfo("MEMDMA_TST_CH1", MEMDMA_TST_CH1, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(MEMDMA_TST_CH1_MEMDMA_TST), static_cast<unsigned int>(MEMDMA_TST_CH1_MEMDMA_TST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MEMDMA_WR_CH1", MEMDMA_WR_CH1, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(MEMDMA_WR_CH1_MEMDMA_WR), static_cast<unsigned int>(MEMDMA_WR_CH1_MEMDMA_WR), static_cast<const char*>(0)));
            // Module MEMDMA_CH2
            myRegs.add(new XDB::RegisterInfo("MEMDMA_ADDRH_CH2", MEMDMA_ADDRH_CH2, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("MEMDMA_ADDRL_CH2", MEMDMA_ADDRL_CH2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MEMDMA_DELAY_CH2", MEMDMA_DELAY_CH2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MEMDMA_HOVR_CH2", MEMDMA_HOVR_CH2, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("MEMDMA_LENH_CH2", MEMDMA_LENH_CH2, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("MEMDMA_LENL_CH2", MEMDMA_LENL_CH2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MEMDMA_RD_CH2", MEMDMA_RD_CH2, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(MEMDMA_RD_CH2_MEMDMA_RD), static_cast<unsigned int>(MEMDMA_RD_CH2_MEMDMA_RD), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MEMDMA_RST_CH2", MEMDMA_RST_CH2, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(MEMDMA_RST_CH2_MEMDMA_RST), static_cast<unsigned int>(MEMDMA_RST_CH2_MEMDMA_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MEMDMA_SRC_CH2", MEMDMA_SRC_CH2, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("MEMDMA_STAT_CH2", MEMDMA_STAT_CH2, 0, 0x70));
            myRegs.add(new XDB::RegisterInfo("MEMDMA_TST_CH2", MEMDMA_TST_CH2, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(MEMDMA_TST_CH2_MEMDMA_TST), static_cast<unsigned int>(MEMDMA_TST_CH2_MEMDMA_TST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("MEMDMA_WR_CH2", MEMDMA_WR_CH2, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(MEMDMA_WR_CH2_MEMDMA_WR), static_cast<unsigned int>(MEMDMA_WR_CH2_MEMDMA_WR), static_cast<const char*>(0)));
            // Module SEQDMA_CH1
            myRegs.add(new XDB::RegisterInfo("SEQDMA_AWG1_CH1", SEQDMA_AWG1_CH1, 0, 0xf3f3));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_AWG2_CH1", SEQDMA_AWG2_CH1, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_CPU_CH1", SEQDMA_CPU_CH1, 0, 0xf),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SEQDMA_CPU_CH1_CPU_STOP), static_cast<unsigned int>(SEQDMA_CPU_CH1_CPU_STOP),
                           "W", static_cast<unsigned int>(SEQDMA_CPU_CH1_CPU_NEXT), static_cast<unsigned int>(SEQDMA_CPU_CH1_CPU_NEXT),
                           "W", static_cast<unsigned int>(SEQDMA_CPU_CH1_CPU_ARM), static_cast<unsigned int>(SEQDMA_CPU_CH1_CPU_ARM),
                           "W", static_cast<unsigned int>(SEQDMA_CPU_CH1_CPU_WRDMA), static_cast<unsigned int>(SEQDMA_CPU_CH1_CPU_WRDMA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_CURDMA_CH1", SEQDMA_CURDMA_CH1, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_DMA1_CH1", SEQDMA_DMA1_CH1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_DMA2_CH1", SEQDMA_DMA2_CH1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_DMA3_CH1", SEQDMA_DMA3_CH1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_DMA4_CH1", SEQDMA_DMA4_CH1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_DMA5_CH1", SEQDMA_DMA5_CH1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_DMA6_CH1", SEQDMA_DMA6_CH1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_DMA7_CH1", SEQDMA_DMA7_CH1, 0, 0xff03));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_DMA8_CH1", SEQDMA_DMA8_CH1, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_DMA9_CH1", SEQDMA_DMA9_CH1, 0, 0xf3ff));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_DUAL_OVER_CH1", SEQDMA_DUAL_OVER_CH1, 0, 0xd7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SEQDMA_DUAL_OVER_CH1_DUAL_SELECTION), static_cast<unsigned int>(SEQDMA_DUAL_OVER_CH1_DUAL_SELECTION), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_FLAG_DUAL_CH1", SEQDMA_FLAG_DUAL_CH1, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SEQDMA_FLAG_DUAL_CH1_FLAGDUAL_WE), static_cast<unsigned int>(0x1ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_MODE_MARK_CH1", SEQDMA_MODE_MARK_CH1, 0, 0x80ff));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_RST_CH1", SEQDMA_RST_CH1, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SEQDMA_RST_CH1_RST), static_cast<unsigned int>(SEQDMA_RST_CH1_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_STATUS_CH1", SEQDMA_STATUS_CH1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_SYNEN_CH1", SEQDMA_SYNEN_CH1, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_SYNSEL1_CH1", SEQDMA_SYNSEL1_CH1, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_SYNSEL2_CH1", SEQDMA_SYNSEL2_CH1, 0, 0x77));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_WIOH_IJDMA_CH1", SEQDMA_WIOH_IJDMA_CH1, 0, 0x37ff));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_WIOL_CH1", SEQDMA_WIOL_CH1, 0, 0xffff));
            // Module SEQDMA_CH2
            myRegs.add(new XDB::RegisterInfo("SEQDMA_AWG1_CH2", SEQDMA_AWG1_CH2, 0, 0xf3f3));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_AWG2_CH2", SEQDMA_AWG2_CH2, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_CPU_CH2", SEQDMA_CPU_CH2, 0, 0xf),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SEQDMA_CPU_CH2_CPU_STOP), static_cast<unsigned int>(SEQDMA_CPU_CH2_CPU_STOP),
                           "W", static_cast<unsigned int>(SEQDMA_CPU_CH2_CPU_NEXT), static_cast<unsigned int>(SEQDMA_CPU_CH2_CPU_NEXT),
                           "W", static_cast<unsigned int>(SEQDMA_CPU_CH2_CPU_ARM), static_cast<unsigned int>(SEQDMA_CPU_CH2_CPU_ARM),
                           "W", static_cast<unsigned int>(SEQDMA_CPU_CH2_CPU_WRDMA), static_cast<unsigned int>(SEQDMA_CPU_CH2_CPU_WRDMA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_CURDMA_CH2", SEQDMA_CURDMA_CH2, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_DMA1_CH2", SEQDMA_DMA1_CH2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_DMA2_CH2", SEQDMA_DMA2_CH2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_DMA3_CH2", SEQDMA_DMA3_CH2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_DMA4_CH2", SEQDMA_DMA4_CH2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_DMA5_CH2", SEQDMA_DMA5_CH2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_DMA6_CH2", SEQDMA_DMA6_CH2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_DMA7_CH2", SEQDMA_DMA7_CH2, 0, 0xff03));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_DMA8_CH2", SEQDMA_DMA8_CH2, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_DMA9_CH2", SEQDMA_DMA9_CH2, 0, 0xf3ff));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_DUAL_OVER_CH2", SEQDMA_DUAL_OVER_CH2, 0, 0xd7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SEQDMA_DUAL_OVER_CH2_DUAL_SELECTION), static_cast<unsigned int>(SEQDMA_DUAL_OVER_CH2_DUAL_SELECTION), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_FLAG_DUAL_CH2", SEQDMA_FLAG_DUAL_CH2, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SEQDMA_FLAG_DUAL_CH2_FLAGDUAL_WE), static_cast<unsigned int>(0x1ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_MODE_MARK_CH2", SEQDMA_MODE_MARK_CH2, 0, 0x80ff));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_RST_CH2", SEQDMA_RST_CH2, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(SEQDMA_RST_CH2_RST), static_cast<unsigned int>(SEQDMA_RST_CH2_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_STATUS_CH2", SEQDMA_STATUS_CH2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_SYNEN_CH2", SEQDMA_SYNEN_CH2, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_SYNSEL1_CH2", SEQDMA_SYNSEL1_CH2, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_SYNSEL2_CH2", SEQDMA_SYNSEL2_CH2, 0, 0x77));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_WIOH_IJDMA_CH2", SEQDMA_WIOH_IJDMA_CH2, 0, 0x37ff));
            myRegs.add(new XDB::RegisterInfo("SEQDMA_WIOL_CH2", SEQDMA_WIOL_CH2, 0, 0xffff));
            // Module DSPDAT_CH1
            myRegs.add(new XDB::RegisterInfo("DSPDAT_CPU_CH1", DSPDAT_CPU_CH1, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DSPDAT_CPU_CH1_CPU_TRIG), static_cast<unsigned int>(DSPDAT_CPU_CH1_CPU_TRIG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_DDSRST_CH1", DSPDAT_DDSRST_CH1, 0, 0x301),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DSPDAT_DDSRST_CH1_DUAL_DDSRST_WE), static_cast<unsigned int>(DSPDAT_DDSRST_CH1_DUAL_DDSRST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_DELAY_CH1", DSPDAT_DELAY_CH1, 0, 0xff03));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_DSPCNT1_CH1", DSPDAT_DSPCNT1_CH1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_DSPCNT2_CH1", DSPDAT_DSPCNT2_CH1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DSPDAT_DSPCNT2_CH1_MODE_WE), static_cast<unsigned int>(0x6000),
                           "WE", static_cast<unsigned int>(DSPDAT_DSPCNT2_CH1_DSPCNTH_WE), static_cast<unsigned int>(DSPDAT_DSPCNT2_CH1_DSPCNTH), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_INTERP_CH1", DSPDAT_INTERP_CH1, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_MISC_CH1", DSPDAT_MISC_CH1, 0, 0xa2));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_MODSIGN_CH1", DSPDAT_MODSIGN_CH1, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_PCD_CH1", DSPDAT_PCD_CH1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_SCALE_CH1", DSPDAT_SCALE_CH1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_STAT_CH1", DSPDAT_STAT_CH1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_SYNC_CH1", DSPDAT_SYNC_CH1, 0, 0x307));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_TEST_CH1", DSPDAT_TEST_CH1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_TWRDH_CH1", DSPDAT_TWRDH_CH1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_TWRDL_CH1", DSPDAT_TWRDL_CH1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_TWRDM_CH1", DSPDAT_TWRDM_CH1, 0, 0xffff));
            // Module DSPDAT_CH2
            myRegs.add(new XDB::RegisterInfo("DSPDAT_CPU_CH2", DSPDAT_CPU_CH2, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DSPDAT_CPU_CH2_CPU_TRIG), static_cast<unsigned int>(DSPDAT_CPU_CH2_CPU_TRIG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_DDSRST_CH2", DSPDAT_DDSRST_CH2, 0, 0x301),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DSPDAT_DDSRST_CH2_DUAL_DDSRST_WE), static_cast<unsigned int>(DSPDAT_DDSRST_CH2_DUAL_DDSRST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_DELAY_CH2", DSPDAT_DELAY_CH2, 0, 0xff03));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_DSPCNT1_CH2", DSPDAT_DSPCNT1_CH2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_DSPCNT2_CH2", DSPDAT_DSPCNT2_CH2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DSPDAT_DSPCNT2_CH2_MODE_WE), static_cast<unsigned int>(0x6000),
                           "WE", static_cast<unsigned int>(DSPDAT_DSPCNT2_CH2_DSPCNTH_WE), static_cast<unsigned int>(DSPDAT_DSPCNT2_CH2_DSPCNTH), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_INTERP_CH2", DSPDAT_INTERP_CH2, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_MISC_CH2", DSPDAT_MISC_CH2, 0, 0xa2));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_MODSIGN_CH2", DSPDAT_MODSIGN_CH2, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_PCD_CH2", DSPDAT_PCD_CH2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_SCALE_CH2", DSPDAT_SCALE_CH2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_STAT_CH2", DSPDAT_STAT_CH2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_SYNC_CH2", DSPDAT_SYNC_CH2, 0, 0x307));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_TEST_CH2", DSPDAT_TEST_CH2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_TWRDH_CH2", DSPDAT_TWRDH_CH2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_TWRDL_CH2", DSPDAT_TWRDL_CH2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DSPDAT_TWRDM_CH2", DSPDAT_TWRDM_CH2, 0, 0xffff));
        }
#endif // INSTALL_REGTABLE
      } // End AWGHSB

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        AWGHSB::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace BIG
  } // namespace XSeries_AWGHSB
} // namespace LTXC

#endif   // end of file
