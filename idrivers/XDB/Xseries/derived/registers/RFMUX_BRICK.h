#if !defined(_RFMUX_BRICK_H_)
#define _RFMUX_BRICK_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace RFMUX_BRICK {
    namespace BIG {
      namespace RFPX_MSB { 
     // Begin Module MSB
        // Definitions for MSB_rev0::BOARD_ID
        constexpr  XDB::REG_ADDR_TYPE BOARD_ID = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_ID_MF = 0x4000;
        constexpr   int BOARD_ID_MF_OFFSET = 14;
        constexpr   int BOARD_ID_MF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_ID_PN = 0x3fff;
        constexpr   int BOARD_ID_PN_OFFSET = 0;
        constexpr   int BOARD_ID_PN_RESET = 0x7ec;
        // Definitions for MSB_rev0::ID_EEPROM
        constexpr  XDB::REG_ADDR_TYPE ID_EEPROM = 0x1;
        constexpr   XDB::REG_MASK_TYPE ID_EEPROM_I2C_RDAT = 0x80;
        constexpr   int ID_EEPROM_I2C_RDAT_OFFSET = 7;
        constexpr   int ID_EEPROM_I2C_RDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ID_EEPROM_I2C_WP = 0x4;
        constexpr   int ID_EEPROM_I2C_WP_OFFSET = 2;
        constexpr   int ID_EEPROM_I2C_WP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ID_EEPROM_I2C_SCLK = 0x2;
        constexpr   int ID_EEPROM_I2C_SCLK_OFFSET = 1;
        constexpr   int ID_EEPROM_I2C_SCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ID_EEPROM_I2C_DATA = 0x1;
        constexpr   int ID_EEPROM_I2C_DATA_OFFSET = 0;
        constexpr   int ID_EEPROM_I2C_DATA_RESET = 0x0;
        // Definitions for MSB_rev0::FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE FPGA_REV = 0x8;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
        constexpr   int FPGA_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff;
        constexpr   int FPGA_REV_MAJOR_OFFSET = 0;
        // Definitions for MSB_rev0::DIAG
        constexpr  XDB::REG_ADDR_TYPE DIAG = 0x20;
        constexpr   XDB::REG_MASK_TYPE DIAG_DAT = 0xffff;
        constexpr   int DIAG_DAT_OFFSET = 0;
        constexpr   int DIAG_DAT_RESET = 0x0;
        // Definitions for MSB_rev0::BRD_CSR
        constexpr  XDB::REG_ADDR_TYPE BRD_CSR = 0x9;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_MSB_FPGA_RST = 0x8000;
        constexpr   int BRD_CSR_MSB_FPGA_RST_OFFSET = 15;
        constexpr   int BRD_CSR_MSB_FPGA_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_UFMCLK_WE = 0x4;
        constexpr   int BRD_CSR_UFMCLK_WE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_UFMCLK = 0x2;
        constexpr   int BRD_CSR_UFMCLK_OFFSET = 1;
        constexpr   int BRD_CSR_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_ALL_MOD_RST = 0x1;
        constexpr   int BRD_CSR_ALL_MOD_RST_OFFSET = 0;
        constexpr   int BRD_CSR_ALL_MOD_RST_RESET = 0x0;
        // Definitions for MSB_rev0::UFM_SETUP
        constexpr  XDB::REG_ADDR_TYPE UFM_SETUP = 0x2f;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_BUSY = 0x8000;
        constexpr   int UFM_SETUP_BUSY_OFFSET = 15;
        constexpr   int UFM_SETUP_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_DV = 0x4000;
        constexpr   int UFM_SETUP_DV_OFFSET = 14;
        constexpr   int UFM_SETUP_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_RD_REQ = 0x2000;
        constexpr   int UFM_SETUP_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SETUP_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_WR_REQ = 0x1000;
        constexpr   int UFM_SETUP_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SETUP_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_ER_REQ = 0x800;
        constexpr   int UFM_SETUP_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SETUP_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_ADDR_WE = 0x400;
        constexpr   int UFM_SETUP_ADDR_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_ADDR_ER = 0x200;
        constexpr   int UFM_SETUP_ADDR_ER_OFFSET = 9;
        constexpr   int UFM_SETUP_ADDR_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_ADDR = 0x1ff;
        constexpr   int UFM_SETUP_ADDR_OFFSET = 0;
        constexpr   int UFM_SETUP_ADDR_RESET = 0x0;
        // Definitions for MSB_rev0::UFM_WDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT = 0x30;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_D = 0xffff;
        constexpr   int UFM_WDAT_D_OFFSET = 0;
        constexpr   int UFM_WDAT_D_RESET = 0x0;
        // Definitions for MSB_rev0::UFM_RDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT = 0x31;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_D = 0xffff;
        constexpr   int UFM_RDAT_D_OFFSET = 0;
        constexpr   int UFM_RDAT_D_RESET = 0x0;
        // Definitions for MSB_rev0::UFM_EXTA
        constexpr  XDB::REG_ADDR_TYPE UFM_EXTA = 0x32;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_ADDR_WE = 0x400;
        constexpr   int UFM_EXTA_ADDR_WE_OFFSET = 10;
        constexpr   int UFM_EXTA_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_ADDR_ER = 0x300;
        constexpr   int UFM_EXTA_ADDR_ER_OFFSET = 8;
        constexpr   int UFM_EXTA_ADDR_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_ADDR = 0xff;
        constexpr   int UFM_EXTA_ADDR_OFFSET = 0;
        constexpr   int UFM_EXTA_ADDR_RESET = 0x0;
        // Definitions for MSB_rev0::UFM_WDAT_EXT
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_EXT = 0x33;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_EXT_D = 0xffff;
        constexpr   int UFM_WDAT_EXT_D_OFFSET = 0;
        constexpr   int UFM_WDAT_EXT_D_RESET = 0x0;
        // Definitions for MSB_rev0::UFM_RDAT_EXT
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_EXT = 0x34;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_EXT_D = 0xffff;
        constexpr   int UFM_RDAT_EXT_D_OFFSET = 0;
        constexpr   int UFM_RDAT_EXT_D_RESET = 0x0;
        // Definitions for MSB_rev0::ADC_CONFIG
        constexpr  XDB::REG_ADDR_TYPE ADC_CONFIG = 0x40;
        constexpr   XDB::REG_MASK_TYPE ADC_CONFIG_UPDATE = 0x2000;
        constexpr   int ADC_CONFIG_UPDATE_OFFSET = 13;
        constexpr   int ADC_CONFIG_UPDATE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ADC_CONFIG_CHAN_CFG = 0x1c00;
        constexpr   int ADC_CONFIG_CHAN_CFG_OFFSET = 10;
        constexpr   int ADC_CONFIG_CHAN_CFG_RESET = 0x7;
        constexpr   XDB::REG_MASK_TYPE ADC_CONFIG_CHAN_SEL = 0x380;
        constexpr   int ADC_CONFIG_CHAN_SEL_OFFSET = 7;
        constexpr   int ADC_CONFIG_CHAN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONFIG_BANDWIDTH = 0x40;
        constexpr   int ADC_CONFIG_BANDWIDTH_OFFSET = 6;
        constexpr   int ADC_CONFIG_BANDWIDTH_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ADC_CONFIG_REF_BUF_SEL = 0x38;
        constexpr   int ADC_CONFIG_REF_BUF_SEL_OFFSET = 3;
        constexpr   int ADC_CONFIG_REF_BUF_SEL_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ADC_CONFIG_SEQUENCER = 0x6;
        constexpr   int ADC_CONFIG_SEQUENCER_OFFSET = 1;
        constexpr   int ADC_CONFIG_SEQUENCER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONFIG_READ_CFG = 0x1;
        constexpr   int ADC_CONFIG_READ_CFG_OFFSET = 0;
        constexpr   int ADC_CONFIG_READ_CFG_RESET = 0x1;
        // Definitions for MSB_rev0::ADC_DATA
        constexpr  XDB::REG_ADDR_TYPE ADC_DATA = 0x41;
        constexpr   XDB::REG_MASK_TYPE ADC_DATA_MSB_ADC_SOFTINIT_DONE = 0x8000;
        constexpr   int ADC_DATA_MSB_ADC_SOFTINIT_DONE_OFFSET = 15;
        constexpr   int ADC_DATA_MSB_ADC_SOFTINIT_DONE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DATA_MSB_ADC_DATVAL = 0x4000;
        constexpr   int ADC_DATA_MSB_ADC_DATVAL_OFFSET = 14;
        constexpr   int ADC_DATA_MSB_ADC_DATVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DATA_MSB_ADC_DATA = 0x3fff;
        constexpr   int ADC_DATA_MSB_ADC_DATA_OFFSET = 0;
        constexpr   int ADC_DATA_MSB_ADC_DATA_RESET = 0x0;
        // Definitions for MSB_rev0::MOD1_EEPROM
        constexpr  XDB::REG_ADDR_TYPE MOD1_EEPROM = 0x10;
        constexpr   XDB::REG_MASK_TYPE MOD1_EEPROM_M1I2CRDAT = 0x80;
        constexpr   int MOD1_EEPROM_M1I2CRDAT_OFFSET = 7;
        constexpr   int MOD1_EEPROM_M1I2CRDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD1_EEPROM_M1I2CSCLK = 0x2;
        constexpr   int MOD1_EEPROM_M1I2CSCLK_OFFSET = 1;
        constexpr   int MOD1_EEPROM_M1I2CSCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD1_EEPROM_M1I2CWDAT = 0x1;
        constexpr   int MOD1_EEPROM_M1I2CWDAT_OFFSET = 0;
        constexpr   int MOD1_EEPROM_M1I2CWDAT_RESET = 0x0;
        // Definitions for MSB_rev0::MOD2_EEPROM
        constexpr  XDB::REG_ADDR_TYPE MOD2_EEPROM = 0x11;
        constexpr   XDB::REG_MASK_TYPE MOD2_EEPROM_M2I2CRDAT = 0x80;
        constexpr   int MOD2_EEPROM_M2I2CRDAT_OFFSET = 7;
        constexpr   int MOD2_EEPROM_M2I2CRDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD2_EEPROM_M2I2CSCLK = 0x2;
        constexpr   int MOD2_EEPROM_M2I2CSCLK_OFFSET = 1;
        constexpr   int MOD2_EEPROM_M2I2CSCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD2_EEPROM_M2I2CWDAT = 0x1;
        constexpr   int MOD2_EEPROM_M2I2CWDAT_OFFSET = 0;
        constexpr   int MOD2_EEPROM_M2I2CWDAT_RESET = 0x0;
        // Definitions for MSB_rev0::MOD3_EEPROM
        constexpr  XDB::REG_ADDR_TYPE MOD3_EEPROM = 0x12;
        constexpr   XDB::REG_MASK_TYPE MOD3_EEPROM_M3I2CRDAT = 0x80;
        constexpr   int MOD3_EEPROM_M3I2CRDAT_OFFSET = 7;
        constexpr   int MOD3_EEPROM_M3I2CRDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD3_EEPROM_M3I2CSCLK = 0x2;
        constexpr   int MOD3_EEPROM_M3I2CSCLK_OFFSET = 1;
        constexpr   int MOD3_EEPROM_M3I2CSCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD3_EEPROM_M3I2CWDAT = 0x1;
        constexpr   int MOD3_EEPROM_M3I2CWDAT_OFFSET = 0;
        constexpr   int MOD3_EEPROM_M3I2CWDAT_RESET = 0x0;
        // Definitions for MSB_rev0::MOD4_EEPROM
        constexpr  XDB::REG_ADDR_TYPE MOD4_EEPROM = 0x13;
        constexpr   XDB::REG_MASK_TYPE MOD4_EEPROM_M4I2CRDAT = 0x80;
        constexpr   int MOD4_EEPROM_M4I2CRDAT_OFFSET = 7;
        constexpr   int MOD4_EEPROM_M4I2CRDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD4_EEPROM_M4I2CSCLK = 0x2;
        constexpr   int MOD4_EEPROM_M4I2CSCLK_OFFSET = 1;
        constexpr   int MOD4_EEPROM_M4I2CSCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD4_EEPROM_M4I2CWDAT = 0x1;
        constexpr   int MOD4_EEPROM_M4I2CWDAT_OFFSET = 0;
        constexpr   int MOD4_EEPROM_M4I2CWDAT_RESET = 0x0;
        // Definitions for MSB_rev0::JTAG1_OVER
        constexpr  XDB::REG_ADDR_TYPE JTAG1_OVER = 0x38;
        constexpr   XDB::REG_MASK_TYPE JTAG1_OVER_ENA = 0x80;
        constexpr   int JTAG1_OVER_ENA_OFFSET = 7;
        constexpr   int JTAG1_OVER_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG1_OVER_TDI = 0x8;
        constexpr   int JTAG1_OVER_TDI_OFFSET = 3;
        constexpr   int JTAG1_OVER_TDI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG1_OVER_TDO = 0x4;
        constexpr   int JTAG1_OVER_TDO_OFFSET = 2;
        constexpr   int JTAG1_OVER_TDO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG1_OVER_TMS = 0x2;
        constexpr   int JTAG1_OVER_TMS_OFFSET = 1;
        constexpr   int JTAG1_OVER_TMS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG1_OVER_TCK = 0x1;
        constexpr   int JTAG1_OVER_TCK_OFFSET = 0;
        constexpr   int JTAG1_OVER_TCK_RESET = 0x0;
        // Definitions for MSB_rev0::JTAG2_OVER
        constexpr  XDB::REG_ADDR_TYPE JTAG2_OVER = 0x39;
        constexpr   XDB::REG_MASK_TYPE JTAG2_OVER_ENA = 0x80;
        constexpr   int JTAG2_OVER_ENA_OFFSET = 7;
        constexpr   int JTAG2_OVER_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG2_OVER_TDI = 0x8;
        constexpr   int JTAG2_OVER_TDI_OFFSET = 3;
        constexpr   int JTAG2_OVER_TDI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG2_OVER_TDO = 0x4;
        constexpr   int JTAG2_OVER_TDO_OFFSET = 2;
        constexpr   int JTAG2_OVER_TDO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG2_OVER_TMS = 0x2;
        constexpr   int JTAG2_OVER_TMS_OFFSET = 1;
        constexpr   int JTAG2_OVER_TMS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG2_OVER_TCK = 0x1;
        constexpr   int JTAG2_OVER_TCK_OFFSET = 0;
        constexpr   int JTAG2_OVER_TCK_RESET = 0x0;
        // Definitions for MSB_rev0::JTAG3_OVER
        constexpr  XDB::REG_ADDR_TYPE JTAG3_OVER = 0x3a;
        constexpr   XDB::REG_MASK_TYPE JTAG3_OVER_ENA = 0x80;
        constexpr   int JTAG3_OVER_ENA_OFFSET = 7;
        constexpr   int JTAG3_OVER_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG3_OVER_TDI = 0x8;
        constexpr   int JTAG3_OVER_TDI_OFFSET = 3;
        constexpr   int JTAG3_OVER_TDI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG3_OVER_TDO = 0x4;
        constexpr   int JTAG3_OVER_TDO_OFFSET = 2;
        constexpr   int JTAG3_OVER_TDO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG3_OVER_TMS = 0x2;
        constexpr   int JTAG3_OVER_TMS_OFFSET = 1;
        constexpr   int JTAG3_OVER_TMS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG3_OVER_TCK = 0x1;
        constexpr   int JTAG3_OVER_TCK_OFFSET = 0;
        constexpr   int JTAG3_OVER_TCK_RESET = 0x0;
        // Definitions for MSB_rev0::JTAG4_OVER
        constexpr  XDB::REG_ADDR_TYPE JTAG4_OVER = 0x3b;
        constexpr   XDB::REG_MASK_TYPE JTAG4_OVER_ENA = 0x80;
        constexpr   int JTAG4_OVER_ENA_OFFSET = 7;
        constexpr   int JTAG4_OVER_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG4_OVER_TDI = 0x8;
        constexpr   int JTAG4_OVER_TDI_OFFSET = 3;
        constexpr   int JTAG4_OVER_TDI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG4_OVER_TDO = 0x4;
        constexpr   int JTAG4_OVER_TDO_OFFSET = 2;
        constexpr   int JTAG4_OVER_TDO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG4_OVER_TMS = 0x2;
        constexpr   int JTAG4_OVER_TMS_OFFSET = 1;
        constexpr   int JTAG4_OVER_TMS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG4_OVER_TCK = 0x1;
        constexpr   int JTAG4_OVER_TCK_OFFSET = 0;
        constexpr   int JTAG4_OVER_TCK_RESET = 0x0;
        // Definitions for MSB_rev0::MOD1_CLKCNTV
        constexpr  XDB::REG_ADDR_TYPE MOD1_CLKCNTV = 0xc0;
        constexpr   XDB::REG_MASK_TYPE MOD1_CLKCNTV_MOD1_CLKCNTV = 0xffff;
        constexpr   int MOD1_CLKCNTV_MOD1_CLKCNTV_OFFSET = 0;
        constexpr   int MOD1_CLKCNTV_MOD1_CLKCNTV_RESET = 0x1964;
        // Definitions for MSB_rev0::MOD2_CLKCNTV
        constexpr  XDB::REG_ADDR_TYPE MOD2_CLKCNTV = 0xc1;
        constexpr   XDB::REG_MASK_TYPE MOD2_CLKCNTV_MOD2_CLKCNTV = 0xffff;
        constexpr   int MOD2_CLKCNTV_MOD2_CLKCNTV_OFFSET = 0;
        constexpr   int MOD2_CLKCNTV_MOD2_CLKCNTV_RESET = 0x1964;
        // Definitions for MSB_rev0::MOD3_CLKCNTV
        constexpr  XDB::REG_ADDR_TYPE MOD3_CLKCNTV = 0xc2;
        constexpr   XDB::REG_MASK_TYPE MOD3_CLKCNTV_MOD3_CLKCNTV = 0xffff;
        constexpr   int MOD3_CLKCNTV_MOD3_CLKCNTV_OFFSET = 0;
        constexpr   int MOD3_CLKCNTV_MOD3_CLKCNTV_RESET = 0x1964;
        // Definitions for MSB_rev0::MOD4_CLKCNTV
        constexpr  XDB::REG_ADDR_TYPE MOD4_CLKCNTV = 0xc3;
        constexpr   XDB::REG_MASK_TYPE MOD4_CLKCNTV_MOD4_CLKCNTV = 0xffff;
        constexpr   int MOD4_CLKCNTV_MOD4_CLKCNTV_OFFSET = 0;
        constexpr   int MOD4_CLKCNTV_MOD4_CLKCNTV_RESET = 0x1964;
        // Definitions for MSB_rev0::MOD1_CLKCNTS
        constexpr  XDB::REG_ADDR_TYPE MOD1_CLKCNTS = 0xc8;
        constexpr   XDB::REG_MASK_TYPE MOD1_CLKCNTS_MOD1_CLKCNTS = 0xffff;
        constexpr   int MOD1_CLKCNTS_MOD1_CLKCNTS_OFFSET = 0;
        constexpr   int MOD1_CLKCNTS_MOD1_CLKCNTS_RESET = 0x0;
        // Definitions for MSB_rev0::MOD2_CLKCNTS
        constexpr  XDB::REG_ADDR_TYPE MOD2_CLKCNTS = 0xc9;
        constexpr   XDB::REG_MASK_TYPE MOD2_CLKCNTS_MOD2_CLKCNTS = 0xffff;
        constexpr   int MOD2_CLKCNTS_MOD2_CLKCNTS_OFFSET = 0;
        constexpr   int MOD2_CLKCNTS_MOD2_CLKCNTS_RESET = 0x0;
        // Definitions for MSB_rev0::MOD3_CLKCNTS
        constexpr  XDB::REG_ADDR_TYPE MOD3_CLKCNTS = 0xca;
        constexpr   XDB::REG_MASK_TYPE MOD3_CLKCNTS_MOD3_CLKCNTS = 0xffff;
        constexpr   int MOD3_CLKCNTS_MOD3_CLKCNTS_OFFSET = 0;
        constexpr   int MOD3_CLKCNTS_MOD3_CLKCNTS_RESET = 0x0;
        // Definitions for MSB_rev0::MOD4_CLKCNTS
        constexpr  XDB::REG_ADDR_TYPE MOD4_CLKCNTS = 0xcb;
        constexpr   XDB::REG_MASK_TYPE MOD4_CLKCNTS_MOD4_CLKCNTS = 0xffff;
        constexpr   int MOD4_CLKCNTS_MOD4_CLKCNTS_OFFSET = 0;
        constexpr   int MOD4_CLKCNTS_MOD4_CLKCNTS_RESET = 0x0;
        // Definitions for MSB_rev0::MOD_ALL_STAT
        constexpr  XDB::REG_ADDR_TYPE MOD_ALL_STAT = 0xd0;
        constexpr   XDB::REG_MASK_TYPE MOD_ALL_STAT_MOD4_CLK_ACTIVE = 0x8;
        constexpr   int MOD_ALL_STAT_MOD4_CLK_ACTIVE_OFFSET = 3;
        constexpr   int MOD_ALL_STAT_MOD4_CLK_ACTIVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_ALL_STAT_MOD3_CLK_ACTIVE = 0x4;
        constexpr   int MOD_ALL_STAT_MOD3_CLK_ACTIVE_OFFSET = 2;
        constexpr   int MOD_ALL_STAT_MOD3_CLK_ACTIVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_ALL_STAT_MOD2_CLK_ACTIVE = 0x2;
        constexpr   int MOD_ALL_STAT_MOD2_CLK_ACTIVE_OFFSET = 1;
        constexpr   int MOD_ALL_STAT_MOD2_CLK_ACTIVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_ALL_STAT_MOD1_CLK_ACTIVE = 0x1;
        constexpr   int MOD_ALL_STAT_MOD1_CLK_ACTIVE_OFFSET = 0;
        constexpr   int MOD_ALL_STAT_MOD1_CLK_ACTIVE_RESET = 0x0;
        // Definitions for MSB_rev0::MOD_BWR_CFG
        constexpr  XDB::REG_ADDR_TYPE MOD_BWR_CFG = 0xdf;
        constexpr   XDB::REG_MASK_TYPE MOD_BWR_CFG_MOD4_BWR_SEL = 0x8;
        constexpr   int MOD_BWR_CFG_MOD4_BWR_SEL_OFFSET = 3;
        constexpr   int MOD_BWR_CFG_MOD4_BWR_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_BWR_CFG_MOD3_BWR_SEL = 0x4;
        constexpr   int MOD_BWR_CFG_MOD3_BWR_SEL_OFFSET = 2;
        constexpr   int MOD_BWR_CFG_MOD3_BWR_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_BWR_CFG_MOD2_BWR_SEL = 0x2;
        constexpr   int MOD_BWR_CFG_MOD2_BWR_SEL_OFFSET = 1;
        constexpr   int MOD_BWR_CFG_MOD2_BWR_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_BWR_CFG_MOD1_BWR_SEL = 0x1;
        constexpr   int MOD_BWR_CFG_MOD1_BWR_SEL_OFFSET = 0;
        constexpr   int MOD_BWR_CFG_MOD1_BWR_SEL_RESET = 0x0;
        // End Module MSB
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("RFPX_MSB");
            // Module MSB
            myRegs.add(new XDB::RegisterInfo("ADC_CONFIG", ADC_CONFIG, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DATA", ADC_DATA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BOARD_ID", BOARD_ID, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BRD_CSR", BRD_CSR, 0, 0x8007),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(BRD_CSR_MSB_FPGA_RST), static_cast<unsigned int>(BRD_CSR_MSB_FPGA_RST),
                           "WE", static_cast<unsigned int>(BRD_CSR_UFMCLK_WE), static_cast<unsigned int>(BRD_CSR_UFMCLK),
                           "W", static_cast<unsigned int>(BRD_CSR_ALL_MOD_RST), static_cast<unsigned int>(BRD_CSR_ALL_MOD_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIAG", DIAG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ID_EEPROM", ID_EEPROM, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("JTAG1_OVER", JTAG1_OVER, 0, 0x8b));
            myRegs.add(new XDB::RegisterInfo("JTAG2_OVER", JTAG2_OVER, 0, 0x8b));
            myRegs.add(new XDB::RegisterInfo("JTAG3_OVER", JTAG3_OVER, 0, 0x8b));
            myRegs.add(new XDB::RegisterInfo("JTAG4_OVER", JTAG4_OVER, 0, 0x8b));
            myRegs.add(new XDB::RegisterInfo("MOD1_CLKCNTS", MOD1_CLKCNTS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MOD1_CLKCNTV", MOD1_CLKCNTV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MOD1_EEPROM", MOD1_EEPROM, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("MOD2_CLKCNTS", MOD2_CLKCNTS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MOD2_CLKCNTV", MOD2_CLKCNTV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MOD2_EEPROM", MOD2_EEPROM, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("MOD3_CLKCNTS", MOD3_CLKCNTS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MOD3_CLKCNTV", MOD3_CLKCNTV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MOD3_EEPROM", MOD3_EEPROM, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("MOD4_CLKCNTS", MOD4_CLKCNTS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MOD4_CLKCNTV", MOD4_CLKCNTV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MOD4_EEPROM", MOD4_EEPROM, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("MOD_ALL_STAT", MOD_ALL_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MOD_BWR_CFG", MOD_BWR_CFG, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("UFM_EXTA", UFM_EXTA, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(UFM_EXTA_ADDR_WE), static_cast<unsigned int>(0x3ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT", UFM_RDAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT_EXT", UFM_RDAT_EXT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SETUP", UFM_SETUP, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SETUP_RD_REQ), static_cast<unsigned int>(UFM_SETUP_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_WR_REQ), static_cast<unsigned int>(UFM_SETUP_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_ER_REQ), static_cast<unsigned int>(UFM_SETUP_ER_REQ),
                           "WE", static_cast<unsigned int>(UFM_SETUP_ADDR_WE), static_cast<unsigned int>(0x3ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT", UFM_WDAT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT_EXT", UFM_WDAT_EXT, 0, 0xffff));
        }
#endif // INSTALL_REGTABLE
      } // End RFPX_MSB
      namespace RFPX { 
     // Begin Module PD
        // Definitions for PD_rev0::TEST_BCAST
        constexpr  XDB::REG_ADDR_TYPE TEST_BCAST = 0xe0;
        constexpr   XDB::REG_MASK_TYPE TEST_BCAST_DATA = 0xffff;
        constexpr   int TEST_BCAST_DATA_OFFSET = 0;
        constexpr   int TEST_BCAST_DATA_RESET = 0x0;
        // Definitions for PD_rev0::REV_RST_BCAST
        constexpr  XDB::REG_ADDR_TYPE REV_RST_BCAST = 0xe1;
        constexpr   XDB::REG_MASK_TYPE REV_RST_BCAST_RESET = 0x8000;
        constexpr   int REV_RST_BCAST_RESET_OFFSET = 15;
        constexpr   int REV_RST_BCAST_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_BCAST_UFMCLK_WE = 0x4000;
        constexpr   int REV_RST_BCAST_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RST_BCAST_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_BCAST_UFMCLK = 0x2000;
        constexpr   int REV_RST_BCAST_UFMCLK_OFFSET = 13;
        constexpr   int REV_RST_BCAST_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_BCAST_REV = 0xff;
        constexpr   int REV_RST_BCAST_REV_OFFSET = 0;
        constexpr   int REV_RST_BCAST_REV_RESET = 0x0;
        // Definitions for PD_rev0::UFM_SET_BCAST
        constexpr  XDB::REG_ADDR_TYPE UFM_SET_BCAST = 0xe2;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_BCAST_BUSY = 0x8000;
        constexpr   int UFM_SET_BCAST_BUSY_OFFSET = 15;
        constexpr   int UFM_SET_BCAST_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_BCAST_DV = 0x4000;
        constexpr   int UFM_SET_BCAST_DV_OFFSET = 14;
        constexpr   int UFM_SET_BCAST_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_BCAST_RD_REQ = 0x2000;
        constexpr   int UFM_SET_BCAST_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SET_BCAST_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_BCAST_WR_REQ = 0x1000;
        constexpr   int UFM_SET_BCAST_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SET_BCAST_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_BCAST_ER_REQ = 0x800;
        constexpr   int UFM_SET_BCAST_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SET_BCAST_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_BCAST_ADDR_WE = 0x400;
        constexpr   int UFM_SET_BCAST_ADDR_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_BCAST_ADDR_ER = 0x200;
        constexpr   int UFM_SET_BCAST_ADDR_ER_OFFSET = 9;
        constexpr   int UFM_SET_BCAST_ADDR_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_BCAST_ADDR = 0x1ff;
        constexpr   int UFM_SET_BCAST_ADDR_OFFSET = 0;
        constexpr   int UFM_SET_BCAST_ADDR_RESET = 0x0;
        // Definitions for PD_rev0::UFM_WDAT_BCAST
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_BCAST = 0xe3;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_BCAST_D = 0xffff;
        constexpr   int UFM_WDAT_BCAST_D_OFFSET = 0;
        constexpr   int UFM_WDAT_BCAST_D_RESET = 0x0;
        // Definitions for PD_rev0::UFM_RDAT_BCAST
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_BCAST = 0xe4;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_BCAST_D = 0xffff;
        constexpr   int UFM_RDAT_BCAST_D_OFFSET = 0;
        constexpr   int UFM_RDAT_BCAST_D_RESET = 0x0;
        // Definitions for PD_rev0::UFM_EXTA_BCAST
        constexpr  XDB::REG_ADDR_TYPE UFM_EXTA_BCAST = 0xe5;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_BCAST_ADDR_WE = 0x40;
        constexpr   int UFM_EXTA_BCAST_ADDR_WE_OFFSET = 6;
        constexpr   int UFM_EXTA_BCAST_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_BCAST_ADDR = 0x3f;
        constexpr   int UFM_EXTA_BCAST_ADDR_OFFSET = 0;
        constexpr   int UFM_EXTA_BCAST_ADDR_RESET = 0x0;
        // Definitions for PD_rev0::ATTEN_BCAST
        constexpr  XDB::REG_ADDR_TYPE ATTEN_BCAST = 0xe6;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_LE = 0x1000;
        constexpr   int ATTEN_BCAST_LE_OFFSET = 12;
        constexpr   int ATTEN_BCAST_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_SEL_WE = 0x800;
        constexpr   int ATTEN_BCAST_SEL_WE_OFFSET = 11;
        constexpr   int ATTEN_BCAST_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_SEL = 0x780;
        constexpr   int ATTEN_BCAST_SEL_OFFSET = 7;
        constexpr   int ATTEN_BCAST_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_DAT_WE = 0x40;
        constexpr   int ATTEN_BCAST_DAT_WE_OFFSET = 6;
        constexpr   int ATTEN_BCAST_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_DAT = 0x3f;
        constexpr   int ATTEN_BCAST_DAT_OFFSET = 0;
        constexpr   int ATTEN_BCAST_DAT_RESET = 0x0;
        // Definitions for PD_rev0::INVENTORY_BCAST
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_BCAST = 0xff;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_BCAST_RDAT = 0x80;
        constexpr   int INVENTORY_BCAST_RDAT_OFFSET = 7;
        constexpr   int INVENTORY_BCAST_RDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_BCAST_SCL = 0x2;
        constexpr   int INVENTORY_BCAST_SCL_OFFSET = 1;
        constexpr   int INVENTORY_BCAST_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_BCAST_SDA = 0x1;
        constexpr   int INVENTORY_BCAST_SDA_OFFSET = 0;
        constexpr   int INVENTORY_BCAST_SDA_RESET = 0x0;
      // End Module PD
      // Begin Module PORT
        // Definitions for PORT_rev0::P_SWITCH_A_0
        constexpr  XDB::REG_ADDR_TYPE P_SWITCH_A_0 = 0x107;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_0_SW4_IN1_WE = 0x2000;
        constexpr   int P_SWITCH_A_0_SW4_IN1_WE_OFFSET = 13;
        constexpr   int P_SWITCH_A_0_SW4_IN1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_0_SW4_IN1_CV2 = 0x1000;
        constexpr   int P_SWITCH_A_0_SW4_IN1_CV2_OFFSET = 12;
        constexpr   int P_SWITCH_A_0_SW4_IN1_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_0_SW4_IN1_CV1 = 0x800;
        constexpr   int P_SWITCH_A_0_SW4_IN1_CV1_OFFSET = 11;
        constexpr   int P_SWITCH_A_0_SW4_IN1_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_0_SW4_WAY1_WE = 0x400;
        constexpr   int P_SWITCH_A_0_SW4_WAY1_WE_OFFSET = 10;
        constexpr   int P_SWITCH_A_0_SW4_WAY1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_0_SW4_WAY1_CV2 = 0x200;
        constexpr   int P_SWITCH_A_0_SW4_WAY1_CV2_OFFSET = 9;
        constexpr   int P_SWITCH_A_0_SW4_WAY1_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_0_SW4_WAY1_CV1 = 0x100;
        constexpr   int P_SWITCH_A_0_SW4_WAY1_CV1_OFFSET = 8;
        constexpr   int P_SWITCH_A_0_SW4_WAY1_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_0_SW2_4_WE = 0x80;
        constexpr   int P_SWITCH_A_0_SW2_4_WE_OFFSET = 7;
        constexpr   int P_SWITCH_A_0_SW2_4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_0_SW2_4 = 0x40;
        constexpr   int P_SWITCH_A_0_SW2_4_OFFSET = 6;
        constexpr   int P_SWITCH_A_0_SW2_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_0_SW2_3_WE = 0x20;
        constexpr   int P_SWITCH_A_0_SW2_3_WE_OFFSET = 5;
        constexpr   int P_SWITCH_A_0_SW2_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_0_SW2_3 = 0x10;
        constexpr   int P_SWITCH_A_0_SW2_3_OFFSET = 4;
        constexpr   int P_SWITCH_A_0_SW2_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_0_SW2_2_WE = 0x8;
        constexpr   int P_SWITCH_A_0_SW2_2_WE_OFFSET = 3;
        constexpr   int P_SWITCH_A_0_SW2_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_0_SW2_2 = 0x4;
        constexpr   int P_SWITCH_A_0_SW2_2_OFFSET = 2;
        constexpr   int P_SWITCH_A_0_SW2_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_0_SW2_1_WE = 0x2;
        constexpr   int P_SWITCH_A_0_SW2_1_WE_OFFSET = 1;
        constexpr   int P_SWITCH_A_0_SW2_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_0_SW2_1 = 0x1;
        constexpr   int P_SWITCH_A_0_SW2_1_OFFSET = 0;
        constexpr   int P_SWITCH_A_0_SW2_1_RESET = 0x0;
        // Definitions for PORT_rev0::P_SWITCH_B_0
        constexpr  XDB::REG_ADDR_TYPE P_SWITCH_B_0 = 0x108;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_0_SW4_IN2_WE = 0x2000;
        constexpr   int P_SWITCH_B_0_SW4_IN2_WE_OFFSET = 13;
        constexpr   int P_SWITCH_B_0_SW4_IN2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_0_SW4_IN2_CV2 = 0x1000;
        constexpr   int P_SWITCH_B_0_SW4_IN2_CV2_OFFSET = 12;
        constexpr   int P_SWITCH_B_0_SW4_IN2_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_0_SW4_IN2_CV1 = 0x800;
        constexpr   int P_SWITCH_B_0_SW4_IN2_CV1_OFFSET = 11;
        constexpr   int P_SWITCH_B_0_SW4_IN2_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_0_SW4_WAY2_WE = 0x400;
        constexpr   int P_SWITCH_B_0_SW4_WAY2_WE_OFFSET = 10;
        constexpr   int P_SWITCH_B_0_SW4_WAY2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_0_SW4_WAY2_CV2 = 0x200;
        constexpr   int P_SWITCH_B_0_SW4_WAY2_CV2_OFFSET = 9;
        constexpr   int P_SWITCH_B_0_SW4_WAY2_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_0_SW4_WAY2_CV1 = 0x100;
        constexpr   int P_SWITCH_B_0_SW4_WAY2_CV1_OFFSET = 8;
        constexpr   int P_SWITCH_B_0_SW4_WAY2_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_0_SW2_8_WE = 0x80;
        constexpr   int P_SWITCH_B_0_SW2_8_WE_OFFSET = 7;
        constexpr   int P_SWITCH_B_0_SW2_8_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_0_SW2_8 = 0x40;
        constexpr   int P_SWITCH_B_0_SW2_8_OFFSET = 6;
        constexpr   int P_SWITCH_B_0_SW2_8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_0_SW2_7_WE = 0x20;
        constexpr   int P_SWITCH_B_0_SW2_7_WE_OFFSET = 5;
        constexpr   int P_SWITCH_B_0_SW2_7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_0_SW2_7 = 0x10;
        constexpr   int P_SWITCH_B_0_SW2_7_OFFSET = 4;
        constexpr   int P_SWITCH_B_0_SW2_7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_0_SW2_6_WE = 0x8;
        constexpr   int P_SWITCH_B_0_SW2_6_WE_OFFSET = 3;
        constexpr   int P_SWITCH_B_0_SW2_6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_0_SW2_6 = 0x4;
        constexpr   int P_SWITCH_B_0_SW2_6_OFFSET = 2;
        constexpr   int P_SWITCH_B_0_SW2_6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_0_SW2_5_WE = 0x2;
        constexpr   int P_SWITCH_B_0_SW2_5_WE_OFFSET = 1;
        constexpr   int P_SWITCH_B_0_SW2_5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_0_SW2_5 = 0x1;
        constexpr   int P_SWITCH_B_0_SW2_5_OFFSET = 0;
        constexpr   int P_SWITCH_B_0_SW2_5_RESET = 0x0;
      // End Module PORT
      // Begin Module PD
        // Definitions for PD_rev0::TEST_0
        constexpr  XDB::REG_ADDR_TYPE TEST_0 = 0x100;
        constexpr   XDB::REG_MASK_TYPE TEST_0_DATA = 0xffff;
        constexpr   int TEST_0_DATA_OFFSET = 0;
        constexpr   int TEST_0_DATA_RESET = 0x0;
        // Definitions for PD_rev0::REV_RST_0
        constexpr  XDB::REG_ADDR_TYPE REV_RST_0 = 0x101;
        constexpr   XDB::REG_MASK_TYPE REV_RST_0_RESET = 0x8000;
        constexpr   int REV_RST_0_RESET_OFFSET = 15;
        constexpr   int REV_RST_0_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_0_UFMCLK_WE = 0x4000;
        constexpr   int REV_RST_0_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RST_0_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_0_UFMCLK = 0x2000;
        constexpr   int REV_RST_0_UFMCLK_OFFSET = 13;
        constexpr   int REV_RST_0_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_0_REV = 0xff;
        constexpr   int REV_RST_0_REV_OFFSET = 0;
        constexpr   int REV_RST_0_REV_RESET = 0x0;
        // Definitions for PD_rev0::UFM_SET_0
        constexpr  XDB::REG_ADDR_TYPE UFM_SET_0 = 0x102;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_0_BUSY = 0x8000;
        constexpr   int UFM_SET_0_BUSY_OFFSET = 15;
        constexpr   int UFM_SET_0_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_0_DV = 0x4000;
        constexpr   int UFM_SET_0_DV_OFFSET = 14;
        constexpr   int UFM_SET_0_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_0_RD_REQ = 0x2000;
        constexpr   int UFM_SET_0_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SET_0_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_0_WR_REQ = 0x1000;
        constexpr   int UFM_SET_0_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SET_0_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_0_ER_REQ = 0x800;
        constexpr   int UFM_SET_0_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SET_0_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_0_ADDR_WE = 0x400;
        constexpr   int UFM_SET_0_ADDR_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_0_ADDR_ER = 0x200;
        constexpr   int UFM_SET_0_ADDR_ER_OFFSET = 9;
        constexpr   int UFM_SET_0_ADDR_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_0_ADDR = 0x1ff;
        constexpr   int UFM_SET_0_ADDR_OFFSET = 0;
        constexpr   int UFM_SET_0_ADDR_RESET = 0x0;
        // Definitions for PD_rev0::UFM_WDAT_0
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_0 = 0x103;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_0_D = 0xffff;
        constexpr   int UFM_WDAT_0_D_OFFSET = 0;
        constexpr   int UFM_WDAT_0_D_RESET = 0x0;
        // Definitions for PD_rev0::UFM_RDAT_0
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_0 = 0x104;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_0_D = 0xffff;
        constexpr   int UFM_RDAT_0_D_OFFSET = 0;
        constexpr   int UFM_RDAT_0_D_RESET = 0x0;
        // Definitions for PD_rev0::UFM_EXTA_0
        constexpr  XDB::REG_ADDR_TYPE UFM_EXTA_0 = 0x105;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_0_ADDR_WE = 0x40;
        constexpr   int UFM_EXTA_0_ADDR_WE_OFFSET = 6;
        constexpr   int UFM_EXTA_0_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_0_ADDR = 0x3f;
        constexpr   int UFM_EXTA_0_ADDR_OFFSET = 0;
        constexpr   int UFM_EXTA_0_ADDR_RESET = 0x0;
        // Definitions for PD_rev0::ATTEN_0
        constexpr  XDB::REG_ADDR_TYPE ATTEN_0 = 0x106;
        constexpr   XDB::REG_MASK_TYPE ATTEN_0_LE = 0x1000;
        constexpr   int ATTEN_0_LE_OFFSET = 12;
        constexpr   int ATTEN_0_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_0_SEL_WE = 0x800;
        constexpr   int ATTEN_0_SEL_WE_OFFSET = 11;
        constexpr   int ATTEN_0_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_0_SEL = 0x780;
        constexpr   int ATTEN_0_SEL_OFFSET = 7;
        constexpr   int ATTEN_0_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_0_DAT_WE = 0x40;
        constexpr   int ATTEN_0_DAT_WE_OFFSET = 6;
        constexpr   int ATTEN_0_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_0_DAT = 0x3f;
        constexpr   int ATTEN_0_DAT_OFFSET = 0;
        constexpr   int ATTEN_0_DAT_RESET = 0x0;
        // Definitions for PD_rev0::INVENTORY_0
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_0 = 0x11f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_0_RDAT = 0x80;
        constexpr   int INVENTORY_0_RDAT_OFFSET = 7;
        constexpr   int INVENTORY_0_RDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_0_SCL = 0x2;
        constexpr   int INVENTORY_0_SCL_OFFSET = 1;
        constexpr   int INVENTORY_0_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_0_SDA = 0x1;
        constexpr   int INVENTORY_0_SDA_OFFSET = 0;
        constexpr   int INVENTORY_0_SDA_RESET = 0x0;
      // End Module PD
      // Begin Module PORT
        // Definitions for PORT_rev0::P_SWITCH_A_1
        constexpr  XDB::REG_ADDR_TYPE P_SWITCH_A_1 = 0x127;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_1_SW4_IN1_WE = 0x2000;
        constexpr   int P_SWITCH_A_1_SW4_IN1_WE_OFFSET = 13;
        constexpr   int P_SWITCH_A_1_SW4_IN1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_1_SW4_IN1_CV2 = 0x1000;
        constexpr   int P_SWITCH_A_1_SW4_IN1_CV2_OFFSET = 12;
        constexpr   int P_SWITCH_A_1_SW4_IN1_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_1_SW4_IN1_CV1 = 0x800;
        constexpr   int P_SWITCH_A_1_SW4_IN1_CV1_OFFSET = 11;
        constexpr   int P_SWITCH_A_1_SW4_IN1_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_1_SW4_WAY1_WE = 0x400;
        constexpr   int P_SWITCH_A_1_SW4_WAY1_WE_OFFSET = 10;
        constexpr   int P_SWITCH_A_1_SW4_WAY1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_1_SW4_WAY1_CV2 = 0x200;
        constexpr   int P_SWITCH_A_1_SW4_WAY1_CV2_OFFSET = 9;
        constexpr   int P_SWITCH_A_1_SW4_WAY1_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_1_SW4_WAY1_CV1 = 0x100;
        constexpr   int P_SWITCH_A_1_SW4_WAY1_CV1_OFFSET = 8;
        constexpr   int P_SWITCH_A_1_SW4_WAY1_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_1_SW2_4_WE = 0x80;
        constexpr   int P_SWITCH_A_1_SW2_4_WE_OFFSET = 7;
        constexpr   int P_SWITCH_A_1_SW2_4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_1_SW2_4 = 0x40;
        constexpr   int P_SWITCH_A_1_SW2_4_OFFSET = 6;
        constexpr   int P_SWITCH_A_1_SW2_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_1_SW2_3_WE = 0x20;
        constexpr   int P_SWITCH_A_1_SW2_3_WE_OFFSET = 5;
        constexpr   int P_SWITCH_A_1_SW2_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_1_SW2_3 = 0x10;
        constexpr   int P_SWITCH_A_1_SW2_3_OFFSET = 4;
        constexpr   int P_SWITCH_A_1_SW2_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_1_SW2_2_WE = 0x8;
        constexpr   int P_SWITCH_A_1_SW2_2_WE_OFFSET = 3;
        constexpr   int P_SWITCH_A_1_SW2_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_1_SW2_2 = 0x4;
        constexpr   int P_SWITCH_A_1_SW2_2_OFFSET = 2;
        constexpr   int P_SWITCH_A_1_SW2_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_1_SW2_1_WE = 0x2;
        constexpr   int P_SWITCH_A_1_SW2_1_WE_OFFSET = 1;
        constexpr   int P_SWITCH_A_1_SW2_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_1_SW2_1 = 0x1;
        constexpr   int P_SWITCH_A_1_SW2_1_OFFSET = 0;
        constexpr   int P_SWITCH_A_1_SW2_1_RESET = 0x0;
        // Definitions for PORT_rev0::P_SWITCH_B_1
        constexpr  XDB::REG_ADDR_TYPE P_SWITCH_B_1 = 0x128;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_1_SW4_IN2_WE = 0x2000;
        constexpr   int P_SWITCH_B_1_SW4_IN2_WE_OFFSET = 13;
        constexpr   int P_SWITCH_B_1_SW4_IN2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_1_SW4_IN2_CV2 = 0x1000;
        constexpr   int P_SWITCH_B_1_SW4_IN2_CV2_OFFSET = 12;
        constexpr   int P_SWITCH_B_1_SW4_IN2_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_1_SW4_IN2_CV1 = 0x800;
        constexpr   int P_SWITCH_B_1_SW4_IN2_CV1_OFFSET = 11;
        constexpr   int P_SWITCH_B_1_SW4_IN2_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_1_SW4_WAY2_WE = 0x400;
        constexpr   int P_SWITCH_B_1_SW4_WAY2_WE_OFFSET = 10;
        constexpr   int P_SWITCH_B_1_SW4_WAY2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_1_SW4_WAY2_CV2 = 0x200;
        constexpr   int P_SWITCH_B_1_SW4_WAY2_CV2_OFFSET = 9;
        constexpr   int P_SWITCH_B_1_SW4_WAY2_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_1_SW4_WAY2_CV1 = 0x100;
        constexpr   int P_SWITCH_B_1_SW4_WAY2_CV1_OFFSET = 8;
        constexpr   int P_SWITCH_B_1_SW4_WAY2_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_1_SW2_8_WE = 0x80;
        constexpr   int P_SWITCH_B_1_SW2_8_WE_OFFSET = 7;
        constexpr   int P_SWITCH_B_1_SW2_8_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_1_SW2_8 = 0x40;
        constexpr   int P_SWITCH_B_1_SW2_8_OFFSET = 6;
        constexpr   int P_SWITCH_B_1_SW2_8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_1_SW2_7_WE = 0x20;
        constexpr   int P_SWITCH_B_1_SW2_7_WE_OFFSET = 5;
        constexpr   int P_SWITCH_B_1_SW2_7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_1_SW2_7 = 0x10;
        constexpr   int P_SWITCH_B_1_SW2_7_OFFSET = 4;
        constexpr   int P_SWITCH_B_1_SW2_7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_1_SW2_6_WE = 0x8;
        constexpr   int P_SWITCH_B_1_SW2_6_WE_OFFSET = 3;
        constexpr   int P_SWITCH_B_1_SW2_6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_1_SW2_6 = 0x4;
        constexpr   int P_SWITCH_B_1_SW2_6_OFFSET = 2;
        constexpr   int P_SWITCH_B_1_SW2_6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_1_SW2_5_WE = 0x2;
        constexpr   int P_SWITCH_B_1_SW2_5_WE_OFFSET = 1;
        constexpr   int P_SWITCH_B_1_SW2_5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_1_SW2_5 = 0x1;
        constexpr   int P_SWITCH_B_1_SW2_5_OFFSET = 0;
        constexpr   int P_SWITCH_B_1_SW2_5_RESET = 0x0;
      // End Module PORT
      // Begin Module PD
        // Definitions for PD_rev0::TEST_1
        constexpr  XDB::REG_ADDR_TYPE TEST_1 = 0x120;
        constexpr   XDB::REG_MASK_TYPE TEST_1_DATA = 0xffff;
        constexpr   int TEST_1_DATA_OFFSET = 0;
        constexpr   int TEST_1_DATA_RESET = 0x0;
        // Definitions for PD_rev0::REV_RST_1
        constexpr  XDB::REG_ADDR_TYPE REV_RST_1 = 0x121;
        constexpr   XDB::REG_MASK_TYPE REV_RST_1_RESET = 0x8000;
        constexpr   int REV_RST_1_RESET_OFFSET = 15;
        constexpr   int REV_RST_1_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_1_UFMCLK_WE = 0x4000;
        constexpr   int REV_RST_1_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RST_1_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_1_UFMCLK = 0x2000;
        constexpr   int REV_RST_1_UFMCLK_OFFSET = 13;
        constexpr   int REV_RST_1_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_1_REV = 0xff;
        constexpr   int REV_RST_1_REV_OFFSET = 0;
        constexpr   int REV_RST_1_REV_RESET = 0x0;
        // Definitions for PD_rev0::UFM_SET_1
        constexpr  XDB::REG_ADDR_TYPE UFM_SET_1 = 0x122;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_1_BUSY = 0x8000;
        constexpr   int UFM_SET_1_BUSY_OFFSET = 15;
        constexpr   int UFM_SET_1_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_1_DV = 0x4000;
        constexpr   int UFM_SET_1_DV_OFFSET = 14;
        constexpr   int UFM_SET_1_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_1_RD_REQ = 0x2000;
        constexpr   int UFM_SET_1_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SET_1_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_1_WR_REQ = 0x1000;
        constexpr   int UFM_SET_1_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SET_1_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_1_ER_REQ = 0x800;
        constexpr   int UFM_SET_1_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SET_1_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_1_ADDR_WE = 0x400;
        constexpr   int UFM_SET_1_ADDR_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_1_ADDR_ER = 0x200;
        constexpr   int UFM_SET_1_ADDR_ER_OFFSET = 9;
        constexpr   int UFM_SET_1_ADDR_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_1_ADDR = 0x1ff;
        constexpr   int UFM_SET_1_ADDR_OFFSET = 0;
        constexpr   int UFM_SET_1_ADDR_RESET = 0x0;
        // Definitions for PD_rev0::UFM_WDAT_1
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_1 = 0x123;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_1_D = 0xffff;
        constexpr   int UFM_WDAT_1_D_OFFSET = 0;
        constexpr   int UFM_WDAT_1_D_RESET = 0x0;
        // Definitions for PD_rev0::UFM_RDAT_1
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_1 = 0x124;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_1_D = 0xffff;
        constexpr   int UFM_RDAT_1_D_OFFSET = 0;
        constexpr   int UFM_RDAT_1_D_RESET = 0x0;
        // Definitions for PD_rev0::UFM_EXTA_1
        constexpr  XDB::REG_ADDR_TYPE UFM_EXTA_1 = 0x125;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_1_ADDR_WE = 0x40;
        constexpr   int UFM_EXTA_1_ADDR_WE_OFFSET = 6;
        constexpr   int UFM_EXTA_1_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_1_ADDR = 0x3f;
        constexpr   int UFM_EXTA_1_ADDR_OFFSET = 0;
        constexpr   int UFM_EXTA_1_ADDR_RESET = 0x0;
        // Definitions for PD_rev0::ATTEN_1
        constexpr  XDB::REG_ADDR_TYPE ATTEN_1 = 0x126;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_LE = 0x1000;
        constexpr   int ATTEN_1_LE_OFFSET = 12;
        constexpr   int ATTEN_1_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_SEL_WE = 0x800;
        constexpr   int ATTEN_1_SEL_WE_OFFSET = 11;
        constexpr   int ATTEN_1_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_SEL = 0x780;
        constexpr   int ATTEN_1_SEL_OFFSET = 7;
        constexpr   int ATTEN_1_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_DAT_WE = 0x40;
        constexpr   int ATTEN_1_DAT_WE_OFFSET = 6;
        constexpr   int ATTEN_1_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_DAT = 0x3f;
        constexpr   int ATTEN_1_DAT_OFFSET = 0;
        constexpr   int ATTEN_1_DAT_RESET = 0x0;
        // Definitions for PD_rev0::INVENTORY_1
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_1 = 0x13f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_1_RDAT = 0x80;
        constexpr   int INVENTORY_1_RDAT_OFFSET = 7;
        constexpr   int INVENTORY_1_RDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_1_SCL = 0x2;
        constexpr   int INVENTORY_1_SCL_OFFSET = 1;
        constexpr   int INVENTORY_1_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_1_SDA = 0x1;
        constexpr   int INVENTORY_1_SDA_OFFSET = 0;
        constexpr   int INVENTORY_1_SDA_RESET = 0x0;
      // End Module PD
      // Begin Module PORT
        // Definitions for PORT_rev0::P_SWITCH_A_2
        constexpr  XDB::REG_ADDR_TYPE P_SWITCH_A_2 = 0x147;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_2_SW4_IN1_WE = 0x2000;
        constexpr   int P_SWITCH_A_2_SW4_IN1_WE_OFFSET = 13;
        constexpr   int P_SWITCH_A_2_SW4_IN1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_2_SW4_IN1_CV2 = 0x1000;
        constexpr   int P_SWITCH_A_2_SW4_IN1_CV2_OFFSET = 12;
        constexpr   int P_SWITCH_A_2_SW4_IN1_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_2_SW4_IN1_CV1 = 0x800;
        constexpr   int P_SWITCH_A_2_SW4_IN1_CV1_OFFSET = 11;
        constexpr   int P_SWITCH_A_2_SW4_IN1_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_2_SW4_WAY1_WE = 0x400;
        constexpr   int P_SWITCH_A_2_SW4_WAY1_WE_OFFSET = 10;
        constexpr   int P_SWITCH_A_2_SW4_WAY1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_2_SW4_WAY1_CV2 = 0x200;
        constexpr   int P_SWITCH_A_2_SW4_WAY1_CV2_OFFSET = 9;
        constexpr   int P_SWITCH_A_2_SW4_WAY1_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_2_SW4_WAY1_CV1 = 0x100;
        constexpr   int P_SWITCH_A_2_SW4_WAY1_CV1_OFFSET = 8;
        constexpr   int P_SWITCH_A_2_SW4_WAY1_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_2_SW2_4_WE = 0x80;
        constexpr   int P_SWITCH_A_2_SW2_4_WE_OFFSET = 7;
        constexpr   int P_SWITCH_A_2_SW2_4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_2_SW2_4 = 0x40;
        constexpr   int P_SWITCH_A_2_SW2_4_OFFSET = 6;
        constexpr   int P_SWITCH_A_2_SW2_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_2_SW2_3_WE = 0x20;
        constexpr   int P_SWITCH_A_2_SW2_3_WE_OFFSET = 5;
        constexpr   int P_SWITCH_A_2_SW2_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_2_SW2_3 = 0x10;
        constexpr   int P_SWITCH_A_2_SW2_3_OFFSET = 4;
        constexpr   int P_SWITCH_A_2_SW2_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_2_SW2_2_WE = 0x8;
        constexpr   int P_SWITCH_A_2_SW2_2_WE_OFFSET = 3;
        constexpr   int P_SWITCH_A_2_SW2_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_2_SW2_2 = 0x4;
        constexpr   int P_SWITCH_A_2_SW2_2_OFFSET = 2;
        constexpr   int P_SWITCH_A_2_SW2_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_2_SW2_1_WE = 0x2;
        constexpr   int P_SWITCH_A_2_SW2_1_WE_OFFSET = 1;
        constexpr   int P_SWITCH_A_2_SW2_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_2_SW2_1 = 0x1;
        constexpr   int P_SWITCH_A_2_SW2_1_OFFSET = 0;
        constexpr   int P_SWITCH_A_2_SW2_1_RESET = 0x0;
        // Definitions for PORT_rev0::P_SWITCH_B_2
        constexpr  XDB::REG_ADDR_TYPE P_SWITCH_B_2 = 0x148;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_2_SW4_IN2_WE = 0x2000;
        constexpr   int P_SWITCH_B_2_SW4_IN2_WE_OFFSET = 13;
        constexpr   int P_SWITCH_B_2_SW4_IN2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_2_SW4_IN2_CV2 = 0x1000;
        constexpr   int P_SWITCH_B_2_SW4_IN2_CV2_OFFSET = 12;
        constexpr   int P_SWITCH_B_2_SW4_IN2_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_2_SW4_IN2_CV1 = 0x800;
        constexpr   int P_SWITCH_B_2_SW4_IN2_CV1_OFFSET = 11;
        constexpr   int P_SWITCH_B_2_SW4_IN2_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_2_SW4_WAY2_WE = 0x400;
        constexpr   int P_SWITCH_B_2_SW4_WAY2_WE_OFFSET = 10;
        constexpr   int P_SWITCH_B_2_SW4_WAY2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_2_SW4_WAY2_CV2 = 0x200;
        constexpr   int P_SWITCH_B_2_SW4_WAY2_CV2_OFFSET = 9;
        constexpr   int P_SWITCH_B_2_SW4_WAY2_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_2_SW4_WAY2_CV1 = 0x100;
        constexpr   int P_SWITCH_B_2_SW4_WAY2_CV1_OFFSET = 8;
        constexpr   int P_SWITCH_B_2_SW4_WAY2_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_2_SW2_8_WE = 0x80;
        constexpr   int P_SWITCH_B_2_SW2_8_WE_OFFSET = 7;
        constexpr   int P_SWITCH_B_2_SW2_8_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_2_SW2_8 = 0x40;
        constexpr   int P_SWITCH_B_2_SW2_8_OFFSET = 6;
        constexpr   int P_SWITCH_B_2_SW2_8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_2_SW2_7_WE = 0x20;
        constexpr   int P_SWITCH_B_2_SW2_7_WE_OFFSET = 5;
        constexpr   int P_SWITCH_B_2_SW2_7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_2_SW2_7 = 0x10;
        constexpr   int P_SWITCH_B_2_SW2_7_OFFSET = 4;
        constexpr   int P_SWITCH_B_2_SW2_7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_2_SW2_6_WE = 0x8;
        constexpr   int P_SWITCH_B_2_SW2_6_WE_OFFSET = 3;
        constexpr   int P_SWITCH_B_2_SW2_6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_2_SW2_6 = 0x4;
        constexpr   int P_SWITCH_B_2_SW2_6_OFFSET = 2;
        constexpr   int P_SWITCH_B_2_SW2_6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_2_SW2_5_WE = 0x2;
        constexpr   int P_SWITCH_B_2_SW2_5_WE_OFFSET = 1;
        constexpr   int P_SWITCH_B_2_SW2_5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_2_SW2_5 = 0x1;
        constexpr   int P_SWITCH_B_2_SW2_5_OFFSET = 0;
        constexpr   int P_SWITCH_B_2_SW2_5_RESET = 0x0;
      // End Module PORT
      // Begin Module PD
        // Definitions for PD_rev0::TEST_2
        constexpr  XDB::REG_ADDR_TYPE TEST_2 = 0x140;
        constexpr   XDB::REG_MASK_TYPE TEST_2_DATA = 0xffff;
        constexpr   int TEST_2_DATA_OFFSET = 0;
        constexpr   int TEST_2_DATA_RESET = 0x0;
        // Definitions for PD_rev0::REV_RST_2
        constexpr  XDB::REG_ADDR_TYPE REV_RST_2 = 0x141;
        constexpr   XDB::REG_MASK_TYPE REV_RST_2_RESET = 0x8000;
        constexpr   int REV_RST_2_RESET_OFFSET = 15;
        constexpr   int REV_RST_2_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_2_UFMCLK_WE = 0x4000;
        constexpr   int REV_RST_2_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RST_2_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_2_UFMCLK = 0x2000;
        constexpr   int REV_RST_2_UFMCLK_OFFSET = 13;
        constexpr   int REV_RST_2_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_2_REV = 0xff;
        constexpr   int REV_RST_2_REV_OFFSET = 0;
        constexpr   int REV_RST_2_REV_RESET = 0x0;
        // Definitions for PD_rev0::UFM_SET_2
        constexpr  XDB::REG_ADDR_TYPE UFM_SET_2 = 0x142;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_2_BUSY = 0x8000;
        constexpr   int UFM_SET_2_BUSY_OFFSET = 15;
        constexpr   int UFM_SET_2_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_2_DV = 0x4000;
        constexpr   int UFM_SET_2_DV_OFFSET = 14;
        constexpr   int UFM_SET_2_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_2_RD_REQ = 0x2000;
        constexpr   int UFM_SET_2_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SET_2_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_2_WR_REQ = 0x1000;
        constexpr   int UFM_SET_2_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SET_2_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_2_ER_REQ = 0x800;
        constexpr   int UFM_SET_2_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SET_2_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_2_ADDR_WE = 0x400;
        constexpr   int UFM_SET_2_ADDR_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_2_ADDR_ER = 0x200;
        constexpr   int UFM_SET_2_ADDR_ER_OFFSET = 9;
        constexpr   int UFM_SET_2_ADDR_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_2_ADDR = 0x1ff;
        constexpr   int UFM_SET_2_ADDR_OFFSET = 0;
        constexpr   int UFM_SET_2_ADDR_RESET = 0x0;
        // Definitions for PD_rev0::UFM_WDAT_2
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_2 = 0x143;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_2_D = 0xffff;
        constexpr   int UFM_WDAT_2_D_OFFSET = 0;
        constexpr   int UFM_WDAT_2_D_RESET = 0x0;
        // Definitions for PD_rev0::UFM_RDAT_2
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_2 = 0x144;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_2_D = 0xffff;
        constexpr   int UFM_RDAT_2_D_OFFSET = 0;
        constexpr   int UFM_RDAT_2_D_RESET = 0x0;
        // Definitions for PD_rev0::UFM_EXTA_2
        constexpr  XDB::REG_ADDR_TYPE UFM_EXTA_2 = 0x145;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_2_ADDR_WE = 0x40;
        constexpr   int UFM_EXTA_2_ADDR_WE_OFFSET = 6;
        constexpr   int UFM_EXTA_2_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_2_ADDR = 0x3f;
        constexpr   int UFM_EXTA_2_ADDR_OFFSET = 0;
        constexpr   int UFM_EXTA_2_ADDR_RESET = 0x0;
        // Definitions for PD_rev0::ATTEN_2
        constexpr  XDB::REG_ADDR_TYPE ATTEN_2 = 0x146;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_LE = 0x1000;
        constexpr   int ATTEN_2_LE_OFFSET = 12;
        constexpr   int ATTEN_2_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_SEL_WE = 0x800;
        constexpr   int ATTEN_2_SEL_WE_OFFSET = 11;
        constexpr   int ATTEN_2_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_SEL = 0x780;
        constexpr   int ATTEN_2_SEL_OFFSET = 7;
        constexpr   int ATTEN_2_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_DAT_WE = 0x40;
        constexpr   int ATTEN_2_DAT_WE_OFFSET = 6;
        constexpr   int ATTEN_2_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_DAT = 0x3f;
        constexpr   int ATTEN_2_DAT_OFFSET = 0;
        constexpr   int ATTEN_2_DAT_RESET = 0x0;
        // Definitions for PD_rev0::INVENTORY_2
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_2 = 0x15f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_2_RDAT = 0x80;
        constexpr   int INVENTORY_2_RDAT_OFFSET = 7;
        constexpr   int INVENTORY_2_RDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_2_SCL = 0x2;
        constexpr   int INVENTORY_2_SCL_OFFSET = 1;
        constexpr   int INVENTORY_2_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_2_SDA = 0x1;
        constexpr   int INVENTORY_2_SDA_OFFSET = 0;
        constexpr   int INVENTORY_2_SDA_RESET = 0x0;
      // End Module PD
      // Begin Module PORT
        // Definitions for PORT_rev0::P_SWITCH_A_3
        constexpr  XDB::REG_ADDR_TYPE P_SWITCH_A_3 = 0x167;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_3_SW4_IN1_WE = 0x2000;
        constexpr   int P_SWITCH_A_3_SW4_IN1_WE_OFFSET = 13;
        constexpr   int P_SWITCH_A_3_SW4_IN1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_3_SW4_IN1_CV2 = 0x1000;
        constexpr   int P_SWITCH_A_3_SW4_IN1_CV2_OFFSET = 12;
        constexpr   int P_SWITCH_A_3_SW4_IN1_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_3_SW4_IN1_CV1 = 0x800;
        constexpr   int P_SWITCH_A_3_SW4_IN1_CV1_OFFSET = 11;
        constexpr   int P_SWITCH_A_3_SW4_IN1_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_3_SW4_WAY1_WE = 0x400;
        constexpr   int P_SWITCH_A_3_SW4_WAY1_WE_OFFSET = 10;
        constexpr   int P_SWITCH_A_3_SW4_WAY1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_3_SW4_WAY1_CV2 = 0x200;
        constexpr   int P_SWITCH_A_3_SW4_WAY1_CV2_OFFSET = 9;
        constexpr   int P_SWITCH_A_3_SW4_WAY1_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_3_SW4_WAY1_CV1 = 0x100;
        constexpr   int P_SWITCH_A_3_SW4_WAY1_CV1_OFFSET = 8;
        constexpr   int P_SWITCH_A_3_SW4_WAY1_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_3_SW2_4_WE = 0x80;
        constexpr   int P_SWITCH_A_3_SW2_4_WE_OFFSET = 7;
        constexpr   int P_SWITCH_A_3_SW2_4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_3_SW2_4 = 0x40;
        constexpr   int P_SWITCH_A_3_SW2_4_OFFSET = 6;
        constexpr   int P_SWITCH_A_3_SW2_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_3_SW2_3_WE = 0x20;
        constexpr   int P_SWITCH_A_3_SW2_3_WE_OFFSET = 5;
        constexpr   int P_SWITCH_A_3_SW2_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_3_SW2_3 = 0x10;
        constexpr   int P_SWITCH_A_3_SW2_3_OFFSET = 4;
        constexpr   int P_SWITCH_A_3_SW2_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_3_SW2_2_WE = 0x8;
        constexpr   int P_SWITCH_A_3_SW2_2_WE_OFFSET = 3;
        constexpr   int P_SWITCH_A_3_SW2_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_3_SW2_2 = 0x4;
        constexpr   int P_SWITCH_A_3_SW2_2_OFFSET = 2;
        constexpr   int P_SWITCH_A_3_SW2_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_3_SW2_1_WE = 0x2;
        constexpr   int P_SWITCH_A_3_SW2_1_WE_OFFSET = 1;
        constexpr   int P_SWITCH_A_3_SW2_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_3_SW2_1 = 0x1;
        constexpr   int P_SWITCH_A_3_SW2_1_OFFSET = 0;
        constexpr   int P_SWITCH_A_3_SW2_1_RESET = 0x0;
        // Definitions for PORT_rev0::P_SWITCH_B_3
        constexpr  XDB::REG_ADDR_TYPE P_SWITCH_B_3 = 0x168;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_3_SW4_IN2_WE = 0x2000;
        constexpr   int P_SWITCH_B_3_SW4_IN2_WE_OFFSET = 13;
        constexpr   int P_SWITCH_B_3_SW4_IN2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_3_SW4_IN2_CV2 = 0x1000;
        constexpr   int P_SWITCH_B_3_SW4_IN2_CV2_OFFSET = 12;
        constexpr   int P_SWITCH_B_3_SW4_IN2_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_3_SW4_IN2_CV1 = 0x800;
        constexpr   int P_SWITCH_B_3_SW4_IN2_CV1_OFFSET = 11;
        constexpr   int P_SWITCH_B_3_SW4_IN2_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_3_SW4_WAY2_WE = 0x400;
        constexpr   int P_SWITCH_B_3_SW4_WAY2_WE_OFFSET = 10;
        constexpr   int P_SWITCH_B_3_SW4_WAY2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_3_SW4_WAY2_CV2 = 0x200;
        constexpr   int P_SWITCH_B_3_SW4_WAY2_CV2_OFFSET = 9;
        constexpr   int P_SWITCH_B_3_SW4_WAY2_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_3_SW4_WAY2_CV1 = 0x100;
        constexpr   int P_SWITCH_B_3_SW4_WAY2_CV1_OFFSET = 8;
        constexpr   int P_SWITCH_B_3_SW4_WAY2_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_3_SW2_8_WE = 0x80;
        constexpr   int P_SWITCH_B_3_SW2_8_WE_OFFSET = 7;
        constexpr   int P_SWITCH_B_3_SW2_8_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_3_SW2_8 = 0x40;
        constexpr   int P_SWITCH_B_3_SW2_8_OFFSET = 6;
        constexpr   int P_SWITCH_B_3_SW2_8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_3_SW2_7_WE = 0x20;
        constexpr   int P_SWITCH_B_3_SW2_7_WE_OFFSET = 5;
        constexpr   int P_SWITCH_B_3_SW2_7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_3_SW2_7 = 0x10;
        constexpr   int P_SWITCH_B_3_SW2_7_OFFSET = 4;
        constexpr   int P_SWITCH_B_3_SW2_7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_3_SW2_6_WE = 0x8;
        constexpr   int P_SWITCH_B_3_SW2_6_WE_OFFSET = 3;
        constexpr   int P_SWITCH_B_3_SW2_6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_3_SW2_6 = 0x4;
        constexpr   int P_SWITCH_B_3_SW2_6_OFFSET = 2;
        constexpr   int P_SWITCH_B_3_SW2_6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_3_SW2_5_WE = 0x2;
        constexpr   int P_SWITCH_B_3_SW2_5_WE_OFFSET = 1;
        constexpr   int P_SWITCH_B_3_SW2_5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_3_SW2_5 = 0x1;
        constexpr   int P_SWITCH_B_3_SW2_5_OFFSET = 0;
        constexpr   int P_SWITCH_B_3_SW2_5_RESET = 0x0;
      // End Module PORT
      // Begin Module PD
        // Definitions for PD_rev0::TEST_3
        constexpr  XDB::REG_ADDR_TYPE TEST_3 = 0x160;
        constexpr   XDB::REG_MASK_TYPE TEST_3_DATA = 0xffff;
        constexpr   int TEST_3_DATA_OFFSET = 0;
        constexpr   int TEST_3_DATA_RESET = 0x0;
        // Definitions for PD_rev0::REV_RST_3
        constexpr  XDB::REG_ADDR_TYPE REV_RST_3 = 0x161;
        constexpr   XDB::REG_MASK_TYPE REV_RST_3_RESET = 0x8000;
        constexpr   int REV_RST_3_RESET_OFFSET = 15;
        constexpr   int REV_RST_3_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_3_UFMCLK_WE = 0x4000;
        constexpr   int REV_RST_3_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RST_3_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_3_UFMCLK = 0x2000;
        constexpr   int REV_RST_3_UFMCLK_OFFSET = 13;
        constexpr   int REV_RST_3_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_3_REV = 0xff;
        constexpr   int REV_RST_3_REV_OFFSET = 0;
        constexpr   int REV_RST_3_REV_RESET = 0x0;
        // Definitions for PD_rev0::UFM_SET_3
        constexpr  XDB::REG_ADDR_TYPE UFM_SET_3 = 0x162;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_3_BUSY = 0x8000;
        constexpr   int UFM_SET_3_BUSY_OFFSET = 15;
        constexpr   int UFM_SET_3_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_3_DV = 0x4000;
        constexpr   int UFM_SET_3_DV_OFFSET = 14;
        constexpr   int UFM_SET_3_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_3_RD_REQ = 0x2000;
        constexpr   int UFM_SET_3_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SET_3_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_3_WR_REQ = 0x1000;
        constexpr   int UFM_SET_3_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SET_3_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_3_ER_REQ = 0x800;
        constexpr   int UFM_SET_3_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SET_3_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_3_ADDR_WE = 0x400;
        constexpr   int UFM_SET_3_ADDR_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_3_ADDR_ER = 0x200;
        constexpr   int UFM_SET_3_ADDR_ER_OFFSET = 9;
        constexpr   int UFM_SET_3_ADDR_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_3_ADDR = 0x1ff;
        constexpr   int UFM_SET_3_ADDR_OFFSET = 0;
        constexpr   int UFM_SET_3_ADDR_RESET = 0x0;
        // Definitions for PD_rev0::UFM_WDAT_3
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_3 = 0x163;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_3_D = 0xffff;
        constexpr   int UFM_WDAT_3_D_OFFSET = 0;
        constexpr   int UFM_WDAT_3_D_RESET = 0x0;
        // Definitions for PD_rev0::UFM_RDAT_3
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_3 = 0x164;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_3_D = 0xffff;
        constexpr   int UFM_RDAT_3_D_OFFSET = 0;
        constexpr   int UFM_RDAT_3_D_RESET = 0x0;
        // Definitions for PD_rev0::UFM_EXTA_3
        constexpr  XDB::REG_ADDR_TYPE UFM_EXTA_3 = 0x165;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_3_ADDR_WE = 0x40;
        constexpr   int UFM_EXTA_3_ADDR_WE_OFFSET = 6;
        constexpr   int UFM_EXTA_3_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_3_ADDR = 0x3f;
        constexpr   int UFM_EXTA_3_ADDR_OFFSET = 0;
        constexpr   int UFM_EXTA_3_ADDR_RESET = 0x0;
        // Definitions for PD_rev0::ATTEN_3
        constexpr  XDB::REG_ADDR_TYPE ATTEN_3 = 0x166;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_LE = 0x1000;
        constexpr   int ATTEN_3_LE_OFFSET = 12;
        constexpr   int ATTEN_3_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_SEL_WE = 0x800;
        constexpr   int ATTEN_3_SEL_WE_OFFSET = 11;
        constexpr   int ATTEN_3_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_SEL = 0x780;
        constexpr   int ATTEN_3_SEL_OFFSET = 7;
        constexpr   int ATTEN_3_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_DAT_WE = 0x40;
        constexpr   int ATTEN_3_DAT_WE_OFFSET = 6;
        constexpr   int ATTEN_3_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_DAT = 0x3f;
        constexpr   int ATTEN_3_DAT_OFFSET = 0;
        constexpr   int ATTEN_3_DAT_RESET = 0x0;
        // Definitions for PD_rev0::INVENTORY_3
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_3 = 0x17f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_3_RDAT = 0x80;
        constexpr   int INVENTORY_3_RDAT_OFFSET = 7;
        constexpr   int INVENTORY_3_RDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_3_SCL = 0x2;
        constexpr   int INVENTORY_3_SCL_OFFSET = 1;
        constexpr   int INVENTORY_3_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_3_SDA = 0x1;
        constexpr   int INVENTORY_3_SDA_OFFSET = 0;
        constexpr   int INVENTORY_3_SDA_RESET = 0x0;
        // End Module PD
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("RFPX");
            // Module PD_BCAST
            myRegs.add(new XDB::RegisterInfo("ATTEN_BCAST", ATTEN_BCAST, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ATTEN_BCAST_LE), static_cast<unsigned int>(ATTEN_BCAST_LE),
                           "WE", static_cast<unsigned int>(ATTEN_BCAST_SEL_WE), static_cast<unsigned int>(ATTEN_BCAST_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_BCAST_DAT_WE), static_cast<unsigned int>(ATTEN_BCAST_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY_BCAST", INVENTORY_BCAST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("REV_RST_BCAST", REV_RST_BCAST, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RST_BCAST_RESET), static_cast<unsigned int>(REV_RST_BCAST_RESET),
                           "WE", static_cast<unsigned int>(REV_RST_BCAST_UFMCLK_WE), static_cast<unsigned int>(REV_RST_BCAST_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_BCAST", TEST_BCAST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_EXTA_BCAST", UFM_EXTA_BCAST, 0, 0x7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(UFM_EXTA_BCAST_ADDR_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT_BCAST", UFM_RDAT_BCAST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SET_BCAST", UFM_SET_BCAST, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SET_BCAST_RD_REQ), static_cast<unsigned int>(UFM_SET_BCAST_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SET_BCAST_WR_REQ), static_cast<unsigned int>(UFM_SET_BCAST_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SET_BCAST_ER_REQ), static_cast<unsigned int>(UFM_SET_BCAST_ER_REQ),
                           "WE", static_cast<unsigned int>(UFM_SET_BCAST_ADDR_WE), static_cast<unsigned int>(0x3ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT_BCAST", UFM_WDAT_BCAST, 0, 0xffff));
            // Module PORT_0
            myRegs.add(new XDB::RegisterInfo("P_SWITCH_A_0", P_SWITCH_A_0, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SWITCH_A_0_SW4_IN1_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_0_SW4_WAY1_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_0_SW2_4_WE), static_cast<unsigned int>(P_SWITCH_A_0_SW2_4),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_0_SW2_3_WE), static_cast<unsigned int>(P_SWITCH_A_0_SW2_3),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_0_SW2_2_WE), static_cast<unsigned int>(P_SWITCH_A_0_SW2_2),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_0_SW2_1_WE), static_cast<unsigned int>(P_SWITCH_A_0_SW2_1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_SWITCH_B_0", P_SWITCH_B_0, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SWITCH_B_0_SW4_IN2_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_0_SW4_WAY2_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_0_SW2_8_WE), static_cast<unsigned int>(P_SWITCH_B_0_SW2_8),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_0_SW2_7_WE), static_cast<unsigned int>(P_SWITCH_B_0_SW2_7),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_0_SW2_6_WE), static_cast<unsigned int>(P_SWITCH_B_0_SW2_6),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_0_SW2_5_WE), static_cast<unsigned int>(P_SWITCH_B_0_SW2_5), static_cast<const char*>(0)));
            // Module PD_0
            myRegs.add(new XDB::RegisterInfo("ATTEN_0", ATTEN_0, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ATTEN_0_LE), static_cast<unsigned int>(ATTEN_0_LE),
                           "WE", static_cast<unsigned int>(ATTEN_0_SEL_WE), static_cast<unsigned int>(ATTEN_0_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_0_DAT_WE), static_cast<unsigned int>(ATTEN_0_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY_0", INVENTORY_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("REV_RST_0", REV_RST_0, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RST_0_RESET), static_cast<unsigned int>(REV_RST_0_RESET),
                           "WE", static_cast<unsigned int>(REV_RST_0_UFMCLK_WE), static_cast<unsigned int>(REV_RST_0_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_0", TEST_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_EXTA_0", UFM_EXTA_0, 0, 0x7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(UFM_EXTA_0_ADDR_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT_0", UFM_RDAT_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SET_0", UFM_SET_0, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SET_0_RD_REQ), static_cast<unsigned int>(UFM_SET_0_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SET_0_WR_REQ), static_cast<unsigned int>(UFM_SET_0_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SET_0_ER_REQ), static_cast<unsigned int>(UFM_SET_0_ER_REQ),
                           "WE", static_cast<unsigned int>(UFM_SET_0_ADDR_WE), static_cast<unsigned int>(0x3ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT_0", UFM_WDAT_0, 0, 0xffff));
            // Module PORT_1
            myRegs.add(new XDB::RegisterInfo("P_SWITCH_A_1", P_SWITCH_A_1, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SWITCH_A_1_SW4_IN1_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_1_SW4_WAY1_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_1_SW2_4_WE), static_cast<unsigned int>(P_SWITCH_A_1_SW2_4),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_1_SW2_3_WE), static_cast<unsigned int>(P_SWITCH_A_1_SW2_3),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_1_SW2_2_WE), static_cast<unsigned int>(P_SWITCH_A_1_SW2_2),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_1_SW2_1_WE), static_cast<unsigned int>(P_SWITCH_A_1_SW2_1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_SWITCH_B_1", P_SWITCH_B_1, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SWITCH_B_1_SW4_IN2_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_1_SW4_WAY2_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_1_SW2_8_WE), static_cast<unsigned int>(P_SWITCH_B_1_SW2_8),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_1_SW2_7_WE), static_cast<unsigned int>(P_SWITCH_B_1_SW2_7),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_1_SW2_6_WE), static_cast<unsigned int>(P_SWITCH_B_1_SW2_6),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_1_SW2_5_WE), static_cast<unsigned int>(P_SWITCH_B_1_SW2_5), static_cast<const char*>(0)));
            // Module PD_1
            myRegs.add(new XDB::RegisterInfo("ATTEN_1", ATTEN_1, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ATTEN_1_LE), static_cast<unsigned int>(ATTEN_1_LE),
                           "WE", static_cast<unsigned int>(ATTEN_1_SEL_WE), static_cast<unsigned int>(ATTEN_1_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_1_DAT_WE), static_cast<unsigned int>(ATTEN_1_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY_1", INVENTORY_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("REV_RST_1", REV_RST_1, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RST_1_RESET), static_cast<unsigned int>(REV_RST_1_RESET),
                           "WE", static_cast<unsigned int>(REV_RST_1_UFMCLK_WE), static_cast<unsigned int>(REV_RST_1_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_1", TEST_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_EXTA_1", UFM_EXTA_1, 0, 0x7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(UFM_EXTA_1_ADDR_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT_1", UFM_RDAT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SET_1", UFM_SET_1, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SET_1_RD_REQ), static_cast<unsigned int>(UFM_SET_1_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SET_1_WR_REQ), static_cast<unsigned int>(UFM_SET_1_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SET_1_ER_REQ), static_cast<unsigned int>(UFM_SET_1_ER_REQ),
                           "WE", static_cast<unsigned int>(UFM_SET_1_ADDR_WE), static_cast<unsigned int>(0x3ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT_1", UFM_WDAT_1, 0, 0xffff));
            // Module PORT_2
            myRegs.add(new XDB::RegisterInfo("P_SWITCH_A_2", P_SWITCH_A_2, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SWITCH_A_2_SW4_IN1_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_2_SW4_WAY1_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_2_SW2_4_WE), static_cast<unsigned int>(P_SWITCH_A_2_SW2_4),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_2_SW2_3_WE), static_cast<unsigned int>(P_SWITCH_A_2_SW2_3),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_2_SW2_2_WE), static_cast<unsigned int>(P_SWITCH_A_2_SW2_2),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_2_SW2_1_WE), static_cast<unsigned int>(P_SWITCH_A_2_SW2_1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_SWITCH_B_2", P_SWITCH_B_2, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SWITCH_B_2_SW4_IN2_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_2_SW4_WAY2_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_2_SW2_8_WE), static_cast<unsigned int>(P_SWITCH_B_2_SW2_8),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_2_SW2_7_WE), static_cast<unsigned int>(P_SWITCH_B_2_SW2_7),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_2_SW2_6_WE), static_cast<unsigned int>(P_SWITCH_B_2_SW2_6),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_2_SW2_5_WE), static_cast<unsigned int>(P_SWITCH_B_2_SW2_5), static_cast<const char*>(0)));
            // Module PD_2
            myRegs.add(new XDB::RegisterInfo("ATTEN_2", ATTEN_2, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ATTEN_2_LE), static_cast<unsigned int>(ATTEN_2_LE),
                           "WE", static_cast<unsigned int>(ATTEN_2_SEL_WE), static_cast<unsigned int>(ATTEN_2_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_2_DAT_WE), static_cast<unsigned int>(ATTEN_2_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY_2", INVENTORY_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("REV_RST_2", REV_RST_2, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RST_2_RESET), static_cast<unsigned int>(REV_RST_2_RESET),
                           "WE", static_cast<unsigned int>(REV_RST_2_UFMCLK_WE), static_cast<unsigned int>(REV_RST_2_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_2", TEST_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_EXTA_2", UFM_EXTA_2, 0, 0x7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(UFM_EXTA_2_ADDR_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT_2", UFM_RDAT_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SET_2", UFM_SET_2, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SET_2_RD_REQ), static_cast<unsigned int>(UFM_SET_2_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SET_2_WR_REQ), static_cast<unsigned int>(UFM_SET_2_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SET_2_ER_REQ), static_cast<unsigned int>(UFM_SET_2_ER_REQ),
                           "WE", static_cast<unsigned int>(UFM_SET_2_ADDR_WE), static_cast<unsigned int>(0x3ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT_2", UFM_WDAT_2, 0, 0xffff));
            // Module PORT_3
            myRegs.add(new XDB::RegisterInfo("P_SWITCH_A_3", P_SWITCH_A_3, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SWITCH_A_3_SW4_IN1_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_3_SW4_WAY1_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_3_SW2_4_WE), static_cast<unsigned int>(P_SWITCH_A_3_SW2_4),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_3_SW2_3_WE), static_cast<unsigned int>(P_SWITCH_A_3_SW2_3),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_3_SW2_2_WE), static_cast<unsigned int>(P_SWITCH_A_3_SW2_2),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_3_SW2_1_WE), static_cast<unsigned int>(P_SWITCH_A_3_SW2_1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_SWITCH_B_3", P_SWITCH_B_3, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SWITCH_B_3_SW4_IN2_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_3_SW4_WAY2_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_3_SW2_8_WE), static_cast<unsigned int>(P_SWITCH_B_3_SW2_8),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_3_SW2_7_WE), static_cast<unsigned int>(P_SWITCH_B_3_SW2_7),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_3_SW2_6_WE), static_cast<unsigned int>(P_SWITCH_B_3_SW2_6),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_3_SW2_5_WE), static_cast<unsigned int>(P_SWITCH_B_3_SW2_5), static_cast<const char*>(0)));
            // Module PD_3
            myRegs.add(new XDB::RegisterInfo("ATTEN_3", ATTEN_3, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ATTEN_3_LE), static_cast<unsigned int>(ATTEN_3_LE),
                           "WE", static_cast<unsigned int>(ATTEN_3_SEL_WE), static_cast<unsigned int>(ATTEN_3_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_3_DAT_WE), static_cast<unsigned int>(ATTEN_3_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY_3", INVENTORY_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("REV_RST_3", REV_RST_3, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RST_3_RESET), static_cast<unsigned int>(REV_RST_3_RESET),
                           "WE", static_cast<unsigned int>(REV_RST_3_UFMCLK_WE), static_cast<unsigned int>(REV_RST_3_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_3", TEST_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_EXTA_3", UFM_EXTA_3, 0, 0x7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(UFM_EXTA_3_ADDR_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT_3", UFM_RDAT_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SET_3", UFM_SET_3, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SET_3_RD_REQ), static_cast<unsigned int>(UFM_SET_3_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SET_3_WR_REQ), static_cast<unsigned int>(UFM_SET_3_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SET_3_ER_REQ), static_cast<unsigned int>(UFM_SET_3_ER_REQ),
                           "WE", static_cast<unsigned int>(UFM_SET_3_ADDR_WE), static_cast<unsigned int>(0x3ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT_3", UFM_WDAT_3, 0, 0xffff));
        }
#endif // INSTALL_REGTABLE
      } // End RFPX

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        RFPX_MSB::installRegTable(tbl);

        RFPX::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace BIG
    namespace MOD_ONLY {
      namespace RFPX { 
     // Begin Module PD
        // Definitions for PD_rev0::TEST
        constexpr  XDB::REG_ADDR_TYPE TEST = 0x0;
        constexpr   XDB::REG_MASK_TYPE TEST_DATA = 0xffff;
        constexpr   int TEST_DATA_OFFSET = 0;
        constexpr   int TEST_DATA_RESET = 0x0;
        // Definitions for PD_rev0::REV_RST
        constexpr  XDB::REG_ADDR_TYPE REV_RST = 0x1;
        constexpr   XDB::REG_MASK_TYPE REV_RST_RESET = 0x8000;
        constexpr   int REV_RST_RESET_OFFSET = 15;
        constexpr   int REV_RST_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_UFMCLK_WE = 0x4000;
        constexpr   int REV_RST_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RST_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_UFMCLK = 0x2000;
        constexpr   int REV_RST_UFMCLK_OFFSET = 13;
        constexpr   int REV_RST_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_REV = 0xff;
        constexpr   int REV_RST_REV_OFFSET = 0;
        constexpr   int REV_RST_REV_RESET = 0x0;
        // Definitions for PD_rev0::UFM_SET
        constexpr  XDB::REG_ADDR_TYPE UFM_SET = 0x2;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_BUSY = 0x8000;
        constexpr   int UFM_SET_BUSY_OFFSET = 15;
        constexpr   int UFM_SET_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_DV = 0x4000;
        constexpr   int UFM_SET_DV_OFFSET = 14;
        constexpr   int UFM_SET_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_RD_REQ = 0x2000;
        constexpr   int UFM_SET_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SET_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_WR_REQ = 0x1000;
        constexpr   int UFM_SET_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SET_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_ER_REQ = 0x800;
        constexpr   int UFM_SET_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SET_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_ADDR_WE = 0x400;
        constexpr   int UFM_SET_ADDR_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_ADDR_ER = 0x200;
        constexpr   int UFM_SET_ADDR_ER_OFFSET = 9;
        constexpr   int UFM_SET_ADDR_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_ADDR = 0x1ff;
        constexpr   int UFM_SET_ADDR_OFFSET = 0;
        constexpr   int UFM_SET_ADDR_RESET = 0x0;
        // Definitions for PD_rev0::UFM_WDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT = 0x3;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_D = 0xffff;
        constexpr   int UFM_WDAT_D_OFFSET = 0;
        constexpr   int UFM_WDAT_D_RESET = 0x0;
        // Definitions for PD_rev0::UFM_RDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT = 0x4;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_D = 0xffff;
        constexpr   int UFM_RDAT_D_OFFSET = 0;
        constexpr   int UFM_RDAT_D_RESET = 0x0;
        // Definitions for PD_rev0::UFM_EXTA
        constexpr  XDB::REG_ADDR_TYPE UFM_EXTA = 0x5;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_ADDR_WE = 0x40;
        constexpr   int UFM_EXTA_ADDR_WE_OFFSET = 6;
        constexpr   int UFM_EXTA_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_ADDR = 0x3f;
        constexpr   int UFM_EXTA_ADDR_OFFSET = 0;
        constexpr   int UFM_EXTA_ADDR_RESET = 0x0;
        // Definitions for PD_rev0::ATTEN
        constexpr  XDB::REG_ADDR_TYPE ATTEN = 0x6;
        constexpr   XDB::REG_MASK_TYPE ATTEN_LE = 0x1000;
        constexpr   int ATTEN_LE_OFFSET = 12;
        constexpr   int ATTEN_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_SEL_WE = 0x800;
        constexpr   int ATTEN_SEL_WE_OFFSET = 11;
        constexpr   int ATTEN_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_SEL = 0x780;
        constexpr   int ATTEN_SEL_OFFSET = 7;
        constexpr   int ATTEN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_DAT_WE = 0x40;
        constexpr   int ATTEN_DAT_WE_OFFSET = 6;
        constexpr   int ATTEN_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_DAT = 0x3f;
        constexpr   int ATTEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_DAT_RESET = 0x0;
        // Definitions for PD_rev0::INVENTORY
        constexpr  XDB::REG_ADDR_TYPE INVENTORY = 0x1f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_RDAT = 0x80;
        constexpr   int INVENTORY_RDAT_OFFSET = 7;
        constexpr   int INVENTORY_RDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_SCL = 0x2;
        constexpr   int INVENTORY_SCL_OFFSET = 1;
        constexpr   int INVENTORY_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_SDA = 0x1;
        constexpr   int INVENTORY_SDA_OFFSET = 0;
        constexpr   int INVENTORY_SDA_RESET = 0x0;
        // End Module PD
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("RFPX");
            // Module PD
            myRegs.add(new XDB::RegisterInfo("ATTEN", ATTEN, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ATTEN_LE), static_cast<unsigned int>(ATTEN_LE),
                           "WE", static_cast<unsigned int>(ATTEN_SEL_WE), static_cast<unsigned int>(ATTEN_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_DAT_WE), static_cast<unsigned int>(ATTEN_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY", INVENTORY, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("REV_RST", REV_RST, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RST_RESET), static_cast<unsigned int>(REV_RST_RESET),
                           "WE", static_cast<unsigned int>(REV_RST_UFMCLK_WE), static_cast<unsigned int>(REV_RST_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST", TEST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_EXTA", UFM_EXTA, 0, 0x7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(UFM_EXTA_ADDR_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT", UFM_RDAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SET", UFM_SET, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SET_RD_REQ), static_cast<unsigned int>(UFM_SET_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SET_WR_REQ), static_cast<unsigned int>(UFM_SET_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SET_ER_REQ), static_cast<unsigned int>(UFM_SET_ER_REQ),
                           "WE", static_cast<unsigned int>(UFM_SET_ADDR_WE), static_cast<unsigned int>(0x3ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT", UFM_WDAT, 0, 0xffff));
        }
#endif // INSTALL_REGTABLE
      } // End RFPX

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        RFPX::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace MOD_ONLY
    namespace MUX_ONLY {
      namespace RFPX { 
     // Begin Module PORT
        // Definitions for PORT_rev0::P_SWITCH_A
        constexpr  XDB::REG_ADDR_TYPE P_SWITCH_A = 0x7;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW4_IN1_WE = 0x2000;
        constexpr   int P_SWITCH_A_SW4_IN1_WE_OFFSET = 13;
        constexpr   int P_SWITCH_A_SW4_IN1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW4_IN1_CV2 = 0x1000;
        constexpr   int P_SWITCH_A_SW4_IN1_CV2_OFFSET = 12;
        constexpr   int P_SWITCH_A_SW4_IN1_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW4_IN1_CV1 = 0x800;
        constexpr   int P_SWITCH_A_SW4_IN1_CV1_OFFSET = 11;
        constexpr   int P_SWITCH_A_SW4_IN1_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW4_WAY1_WE = 0x400;
        constexpr   int P_SWITCH_A_SW4_WAY1_WE_OFFSET = 10;
        constexpr   int P_SWITCH_A_SW4_WAY1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW4_WAY1_CV2 = 0x200;
        constexpr   int P_SWITCH_A_SW4_WAY1_CV2_OFFSET = 9;
        constexpr   int P_SWITCH_A_SW4_WAY1_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW4_WAY1_CV1 = 0x100;
        constexpr   int P_SWITCH_A_SW4_WAY1_CV1_OFFSET = 8;
        constexpr   int P_SWITCH_A_SW4_WAY1_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW2_4_WE = 0x80;
        constexpr   int P_SWITCH_A_SW2_4_WE_OFFSET = 7;
        constexpr   int P_SWITCH_A_SW2_4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW2_4 = 0x40;
        constexpr   int P_SWITCH_A_SW2_4_OFFSET = 6;
        constexpr   int P_SWITCH_A_SW2_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW2_3_WE = 0x20;
        constexpr   int P_SWITCH_A_SW2_3_WE_OFFSET = 5;
        constexpr   int P_SWITCH_A_SW2_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW2_3 = 0x10;
        constexpr   int P_SWITCH_A_SW2_3_OFFSET = 4;
        constexpr   int P_SWITCH_A_SW2_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW2_2_WE = 0x8;
        constexpr   int P_SWITCH_A_SW2_2_WE_OFFSET = 3;
        constexpr   int P_SWITCH_A_SW2_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW2_2 = 0x4;
        constexpr   int P_SWITCH_A_SW2_2_OFFSET = 2;
        constexpr   int P_SWITCH_A_SW2_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW2_1_WE = 0x2;
        constexpr   int P_SWITCH_A_SW2_1_WE_OFFSET = 1;
        constexpr   int P_SWITCH_A_SW2_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW2_1 = 0x1;
        constexpr   int P_SWITCH_A_SW2_1_OFFSET = 0;
        constexpr   int P_SWITCH_A_SW2_1_RESET = 0x0;
        // Definitions for PORT_rev0::P_SWITCH_B
        constexpr  XDB::REG_ADDR_TYPE P_SWITCH_B = 0x8;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW4_IN2_WE = 0x2000;
        constexpr   int P_SWITCH_B_SW4_IN2_WE_OFFSET = 13;
        constexpr   int P_SWITCH_B_SW4_IN2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW4_IN2_CV2 = 0x1000;
        constexpr   int P_SWITCH_B_SW4_IN2_CV2_OFFSET = 12;
        constexpr   int P_SWITCH_B_SW4_IN2_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW4_IN2_CV1 = 0x800;
        constexpr   int P_SWITCH_B_SW4_IN2_CV1_OFFSET = 11;
        constexpr   int P_SWITCH_B_SW4_IN2_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW4_WAY2_WE = 0x400;
        constexpr   int P_SWITCH_B_SW4_WAY2_WE_OFFSET = 10;
        constexpr   int P_SWITCH_B_SW4_WAY2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW4_WAY2_CV2 = 0x200;
        constexpr   int P_SWITCH_B_SW4_WAY2_CV2_OFFSET = 9;
        constexpr   int P_SWITCH_B_SW4_WAY2_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW4_WAY2_CV1 = 0x100;
        constexpr   int P_SWITCH_B_SW4_WAY2_CV1_OFFSET = 8;
        constexpr   int P_SWITCH_B_SW4_WAY2_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW2_8_WE = 0x80;
        constexpr   int P_SWITCH_B_SW2_8_WE_OFFSET = 7;
        constexpr   int P_SWITCH_B_SW2_8_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW2_8 = 0x40;
        constexpr   int P_SWITCH_B_SW2_8_OFFSET = 6;
        constexpr   int P_SWITCH_B_SW2_8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW2_7_WE = 0x20;
        constexpr   int P_SWITCH_B_SW2_7_WE_OFFSET = 5;
        constexpr   int P_SWITCH_B_SW2_7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW2_7 = 0x10;
        constexpr   int P_SWITCH_B_SW2_7_OFFSET = 4;
        constexpr   int P_SWITCH_B_SW2_7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW2_6_WE = 0x8;
        constexpr   int P_SWITCH_B_SW2_6_WE_OFFSET = 3;
        constexpr   int P_SWITCH_B_SW2_6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW2_6 = 0x4;
        constexpr   int P_SWITCH_B_SW2_6_OFFSET = 2;
        constexpr   int P_SWITCH_B_SW2_6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW2_5_WE = 0x2;
        constexpr   int P_SWITCH_B_SW2_5_WE_OFFSET = 1;
        constexpr   int P_SWITCH_B_SW2_5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW2_5 = 0x1;
        constexpr   int P_SWITCH_B_SW2_5_OFFSET = 0;
        constexpr   int P_SWITCH_B_SW2_5_RESET = 0x0;
        // End Module PORT
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("RFPX");
            // Module PORT
            myRegs.add(new XDB::RegisterInfo("P_SWITCH_A", P_SWITCH_A, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SWITCH_A_SW4_IN1_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_SW4_WAY1_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_SW2_4_WE), static_cast<unsigned int>(P_SWITCH_A_SW2_4),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_SW2_3_WE), static_cast<unsigned int>(P_SWITCH_A_SW2_3),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_SW2_2_WE), static_cast<unsigned int>(P_SWITCH_A_SW2_2),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_SW2_1_WE), static_cast<unsigned int>(P_SWITCH_A_SW2_1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_SWITCH_B", P_SWITCH_B, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SWITCH_B_SW4_IN2_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_SW4_WAY2_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_SW2_8_WE), static_cast<unsigned int>(P_SWITCH_B_SW2_8),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_SW2_7_WE), static_cast<unsigned int>(P_SWITCH_B_SW2_7),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_SW2_6_WE), static_cast<unsigned int>(P_SWITCH_B_SW2_6),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_SW2_5_WE), static_cast<unsigned int>(P_SWITCH_B_SW2_5), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End RFPX

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        RFPX::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace MUX_ONLY
    namespace MOD_ANY {
      namespace RFPX { 
     // Begin Module PORT
        // Definitions for PORT_rev0::P_SWITCH_A
        constexpr  XDB::REG_ADDR_TYPE P_SWITCH_A = 0x7;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW4_IN1_WE = 0x2000;
        constexpr   int P_SWITCH_A_SW4_IN1_WE_OFFSET = 13;
        constexpr   int P_SWITCH_A_SW4_IN1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW4_IN1_CV2 = 0x1000;
        constexpr   int P_SWITCH_A_SW4_IN1_CV2_OFFSET = 12;
        constexpr   int P_SWITCH_A_SW4_IN1_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW4_IN1_CV1 = 0x800;
        constexpr   int P_SWITCH_A_SW4_IN1_CV1_OFFSET = 11;
        constexpr   int P_SWITCH_A_SW4_IN1_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW4_WAY1_WE = 0x400;
        constexpr   int P_SWITCH_A_SW4_WAY1_WE_OFFSET = 10;
        constexpr   int P_SWITCH_A_SW4_WAY1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW4_WAY1_CV2 = 0x200;
        constexpr   int P_SWITCH_A_SW4_WAY1_CV2_OFFSET = 9;
        constexpr   int P_SWITCH_A_SW4_WAY1_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW4_WAY1_CV1 = 0x100;
        constexpr   int P_SWITCH_A_SW4_WAY1_CV1_OFFSET = 8;
        constexpr   int P_SWITCH_A_SW4_WAY1_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW2_4_WE = 0x80;
        constexpr   int P_SWITCH_A_SW2_4_WE_OFFSET = 7;
        constexpr   int P_SWITCH_A_SW2_4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW2_4 = 0x40;
        constexpr   int P_SWITCH_A_SW2_4_OFFSET = 6;
        constexpr   int P_SWITCH_A_SW2_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW2_3_WE = 0x20;
        constexpr   int P_SWITCH_A_SW2_3_WE_OFFSET = 5;
        constexpr   int P_SWITCH_A_SW2_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW2_3 = 0x10;
        constexpr   int P_SWITCH_A_SW2_3_OFFSET = 4;
        constexpr   int P_SWITCH_A_SW2_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW2_2_WE = 0x8;
        constexpr   int P_SWITCH_A_SW2_2_WE_OFFSET = 3;
        constexpr   int P_SWITCH_A_SW2_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW2_2 = 0x4;
        constexpr   int P_SWITCH_A_SW2_2_OFFSET = 2;
        constexpr   int P_SWITCH_A_SW2_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW2_1_WE = 0x2;
        constexpr   int P_SWITCH_A_SW2_1_WE_OFFSET = 1;
        constexpr   int P_SWITCH_A_SW2_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_A_SW2_1 = 0x1;
        constexpr   int P_SWITCH_A_SW2_1_OFFSET = 0;
        constexpr   int P_SWITCH_A_SW2_1_RESET = 0x0;
        // Definitions for PORT_rev0::P_SWITCH_B
        constexpr  XDB::REG_ADDR_TYPE P_SWITCH_B = 0x8;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW4_IN2_WE = 0x2000;
        constexpr   int P_SWITCH_B_SW4_IN2_WE_OFFSET = 13;
        constexpr   int P_SWITCH_B_SW4_IN2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW4_IN2_CV2 = 0x1000;
        constexpr   int P_SWITCH_B_SW4_IN2_CV2_OFFSET = 12;
        constexpr   int P_SWITCH_B_SW4_IN2_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW4_IN2_CV1 = 0x800;
        constexpr   int P_SWITCH_B_SW4_IN2_CV1_OFFSET = 11;
        constexpr   int P_SWITCH_B_SW4_IN2_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW4_WAY2_WE = 0x400;
        constexpr   int P_SWITCH_B_SW4_WAY2_WE_OFFSET = 10;
        constexpr   int P_SWITCH_B_SW4_WAY2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW4_WAY2_CV2 = 0x200;
        constexpr   int P_SWITCH_B_SW4_WAY2_CV2_OFFSET = 9;
        constexpr   int P_SWITCH_B_SW4_WAY2_CV2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW4_WAY2_CV1 = 0x100;
        constexpr   int P_SWITCH_B_SW4_WAY2_CV1_OFFSET = 8;
        constexpr   int P_SWITCH_B_SW4_WAY2_CV1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW2_8_WE = 0x80;
        constexpr   int P_SWITCH_B_SW2_8_WE_OFFSET = 7;
        constexpr   int P_SWITCH_B_SW2_8_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW2_8 = 0x40;
        constexpr   int P_SWITCH_B_SW2_8_OFFSET = 6;
        constexpr   int P_SWITCH_B_SW2_8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW2_7_WE = 0x20;
        constexpr   int P_SWITCH_B_SW2_7_WE_OFFSET = 5;
        constexpr   int P_SWITCH_B_SW2_7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW2_7 = 0x10;
        constexpr   int P_SWITCH_B_SW2_7_OFFSET = 4;
        constexpr   int P_SWITCH_B_SW2_7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW2_6_WE = 0x8;
        constexpr   int P_SWITCH_B_SW2_6_WE_OFFSET = 3;
        constexpr   int P_SWITCH_B_SW2_6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW2_6 = 0x4;
        constexpr   int P_SWITCH_B_SW2_6_OFFSET = 2;
        constexpr   int P_SWITCH_B_SW2_6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW2_5_WE = 0x2;
        constexpr   int P_SWITCH_B_SW2_5_WE_OFFSET = 1;
        constexpr   int P_SWITCH_B_SW2_5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SWITCH_B_SW2_5 = 0x1;
        constexpr   int P_SWITCH_B_SW2_5_OFFSET = 0;
        constexpr   int P_SWITCH_B_SW2_5_RESET = 0x0;
      // End Module PORT
      // Begin Module PD
        // Definitions for PD_rev0::TEST
        constexpr  XDB::REG_ADDR_TYPE TEST = 0x0;
        constexpr   XDB::REG_MASK_TYPE TEST_DATA = 0xffff;
        constexpr   int TEST_DATA_OFFSET = 0;
        constexpr   int TEST_DATA_RESET = 0x0;
        // Definitions for PD_rev0::REV_RST
        constexpr  XDB::REG_ADDR_TYPE REV_RST = 0x1;
        constexpr   XDB::REG_MASK_TYPE REV_RST_RESET = 0x8000;
        constexpr   int REV_RST_RESET_OFFSET = 15;
        constexpr   int REV_RST_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_UFMCLK_WE = 0x4000;
        constexpr   int REV_RST_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RST_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_UFMCLK = 0x2000;
        constexpr   int REV_RST_UFMCLK_OFFSET = 13;
        constexpr   int REV_RST_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RST_REV = 0xff;
        constexpr   int REV_RST_REV_OFFSET = 0;
        constexpr   int REV_RST_REV_RESET = 0x0;
        // Definitions for PD_rev0::UFM_SET
        constexpr  XDB::REG_ADDR_TYPE UFM_SET = 0x2;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_BUSY = 0x8000;
        constexpr   int UFM_SET_BUSY_OFFSET = 15;
        constexpr   int UFM_SET_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_DV = 0x4000;
        constexpr   int UFM_SET_DV_OFFSET = 14;
        constexpr   int UFM_SET_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_RD_REQ = 0x2000;
        constexpr   int UFM_SET_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SET_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_WR_REQ = 0x1000;
        constexpr   int UFM_SET_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SET_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_ER_REQ = 0x800;
        constexpr   int UFM_SET_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SET_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_ADDR_WE = 0x400;
        constexpr   int UFM_SET_ADDR_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_ADDR_ER = 0x200;
        constexpr   int UFM_SET_ADDR_ER_OFFSET = 9;
        constexpr   int UFM_SET_ADDR_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SET_ADDR = 0x1ff;
        constexpr   int UFM_SET_ADDR_OFFSET = 0;
        constexpr   int UFM_SET_ADDR_RESET = 0x0;
        // Definitions for PD_rev0::UFM_WDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT = 0x3;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_D = 0xffff;
        constexpr   int UFM_WDAT_D_OFFSET = 0;
        constexpr   int UFM_WDAT_D_RESET = 0x0;
        // Definitions for PD_rev0::UFM_RDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT = 0x4;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_D = 0xffff;
        constexpr   int UFM_RDAT_D_OFFSET = 0;
        constexpr   int UFM_RDAT_D_RESET = 0x0;
        // Definitions for PD_rev0::UFM_EXTA
        constexpr  XDB::REG_ADDR_TYPE UFM_EXTA = 0x5;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_ADDR_WE = 0x40;
        constexpr   int UFM_EXTA_ADDR_WE_OFFSET = 6;
        constexpr   int UFM_EXTA_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_ADDR = 0x3f;
        constexpr   int UFM_EXTA_ADDR_OFFSET = 0;
        constexpr   int UFM_EXTA_ADDR_RESET = 0x0;
        // Definitions for PD_rev0::ATTEN
        constexpr  XDB::REG_ADDR_TYPE ATTEN = 0x6;
        constexpr   XDB::REG_MASK_TYPE ATTEN_LE = 0x1000;
        constexpr   int ATTEN_LE_OFFSET = 12;
        constexpr   int ATTEN_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_SEL_WE = 0x800;
        constexpr   int ATTEN_SEL_WE_OFFSET = 11;
        constexpr   int ATTEN_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_SEL = 0x780;
        constexpr   int ATTEN_SEL_OFFSET = 7;
        constexpr   int ATTEN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_DAT_WE = 0x40;
        constexpr   int ATTEN_DAT_WE_OFFSET = 6;
        constexpr   int ATTEN_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_DAT = 0x3f;
        constexpr   int ATTEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_DAT_RESET = 0x0;
        // Definitions for PD_rev0::INVENTORY
        constexpr  XDB::REG_ADDR_TYPE INVENTORY = 0x1f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_RDAT = 0x80;
        constexpr   int INVENTORY_RDAT_OFFSET = 7;
        constexpr   int INVENTORY_RDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_SCL = 0x2;
        constexpr   int INVENTORY_SCL_OFFSET = 1;
        constexpr   int INVENTORY_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_SDA = 0x1;
        constexpr   int INVENTORY_SDA_OFFSET = 0;
        constexpr   int INVENTORY_SDA_RESET = 0x0;
        // End Module PD
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("RFPX");
            // Module PORT
            myRegs.add(new XDB::RegisterInfo("P_SWITCH_A", P_SWITCH_A, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SWITCH_A_SW4_IN1_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_SW4_WAY1_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_SW2_4_WE), static_cast<unsigned int>(P_SWITCH_A_SW2_4),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_SW2_3_WE), static_cast<unsigned int>(P_SWITCH_A_SW2_3),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_SW2_2_WE), static_cast<unsigned int>(P_SWITCH_A_SW2_2),
                           "WE", static_cast<unsigned int>(P_SWITCH_A_SW2_1_WE), static_cast<unsigned int>(P_SWITCH_A_SW2_1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_SWITCH_B", P_SWITCH_B, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SWITCH_B_SW4_IN2_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_SW4_WAY2_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_SW2_8_WE), static_cast<unsigned int>(P_SWITCH_B_SW2_8),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_SW2_7_WE), static_cast<unsigned int>(P_SWITCH_B_SW2_7),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_SW2_6_WE), static_cast<unsigned int>(P_SWITCH_B_SW2_6),
                           "WE", static_cast<unsigned int>(P_SWITCH_B_SW2_5_WE), static_cast<unsigned int>(P_SWITCH_B_SW2_5), static_cast<const char*>(0)));
            // Module PD
            myRegs.add(new XDB::RegisterInfo("ATTEN", ATTEN, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(ATTEN_LE), static_cast<unsigned int>(ATTEN_LE),
                           "WE", static_cast<unsigned int>(ATTEN_SEL_WE), static_cast<unsigned int>(ATTEN_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_DAT_WE), static_cast<unsigned int>(ATTEN_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY", INVENTORY, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("REV_RST", REV_RST, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RST_RESET), static_cast<unsigned int>(REV_RST_RESET),
                           "WE", static_cast<unsigned int>(REV_RST_UFMCLK_WE), static_cast<unsigned int>(REV_RST_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST", TEST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_EXTA", UFM_EXTA, 0, 0x7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(UFM_EXTA_ADDR_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT", UFM_RDAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SET", UFM_SET, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SET_RD_REQ), static_cast<unsigned int>(UFM_SET_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SET_WR_REQ), static_cast<unsigned int>(UFM_SET_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SET_ER_REQ), static_cast<unsigned int>(UFM_SET_ER_REQ),
                           "WE", static_cast<unsigned int>(UFM_SET_ADDR_WE), static_cast<unsigned int>(0x3ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT", UFM_WDAT, 0, 0xffff));
        }
#endif // INSTALL_REGTABLE
      } // End RFPX

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        RFPX::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace MOD_ANY
  } // namespace RFMUX_BRICK
} // namespace LTXC

#endif   // end of file
