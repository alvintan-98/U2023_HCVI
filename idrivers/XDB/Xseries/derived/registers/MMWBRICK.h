#if !defined(_XS_MMWBRICK_H_)
#define _XS_MMWBRICK_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace XS_MMWBRICK {
    namespace BIG {
      namespace MMW_MSB { 
     // Begin Module MSB
        // Definitions for MSB_rev0::BOARD_ID
        constexpr  XDB::REG_ADDR_TYPE BOARD_ID = 0x20;
        constexpr   XDB::REG_MASK_TYPE BOARD_ID_MF = 0x4000;
        constexpr   int BOARD_ID_MF_OFFSET = 14;
        constexpr   int BOARD_ID_MF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_ID_PN = 0x3fff;
        constexpr   int BOARD_ID_PN_OFFSET = 0;
        constexpr   int BOARD_ID_PN_RESET = 0x736;
        // Definitions for MSB_rev0::ID_EEPROM
        constexpr  XDB::REG_ADDR_TYPE ID_EEPROM = 0x21;
        constexpr   XDB::REG_MASK_TYPE ID_EEPROM_I2C_RDAT = 0x80;
        constexpr   int ID_EEPROM_I2C_RDAT_OFFSET = 7;
        constexpr   int ID_EEPROM_I2C_RDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ID_EEPROM_I2C_WE = 0x4;
        constexpr   int ID_EEPROM_I2C_WE_OFFSET = 2;
        constexpr   int ID_EEPROM_I2C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ID_EEPROM_I2C_SCLK = 0x2;
        constexpr   int ID_EEPROM_I2C_SCLK_OFFSET = 1;
        constexpr   int ID_EEPROM_I2C_SCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ID_EEPROM_I2C_DATA = 0x1;
        constexpr   int ID_EEPROM_I2C_DATA_OFFSET = 0;
        constexpr   int ID_EEPROM_I2C_DATA_RESET = 0x0;
        // Definitions for MSB_rev0::FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE FPGA_REV = 0x22;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
        constexpr   int FPGA_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff;
        constexpr   int FPGA_REV_MAJOR_OFFSET = 0;
        // Definitions for MSB_rev0::DIAG
        constexpr  XDB::REG_ADDR_TYPE DIAG = 0x23;
        constexpr   XDB::REG_MASK_TYPE DIAG_DAT = 0xffff;
        constexpr   int DIAG_DAT_OFFSET = 0;
        constexpr   int DIAG_DAT_RESET = 0x0;
        // Definitions for MSB_rev0::BRD_CSR
        constexpr  XDB::REG_ADDR_TYPE BRD_CSR = 0x24;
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
        // Definitions for MSB_rev0::RSU_DBG
        constexpr  XDB::REG_ADDR_TYPE RSU_DBG = 0x29;
        constexpr   XDB::REG_MASK_TYPE RSU_DBG_WR_RST_TIMER = 0x10;
        constexpr   int RSU_DBG_WR_RST_TIMER_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE RSU_DBG_RD_IN_REG = 0x8;
        constexpr   int RSU_DBG_RD_IN_REG_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE RSU_DBG_RD_PREV2 = 0x4;
        constexpr   int RSU_DBG_RD_PREV2_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE RSU_DBG_RD_PREV1 = 0x2;
        constexpr   int RSU_DBG_RD_PREV1_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE RSU_DBG_RD_WATCHDOG = 0x1;
        constexpr   int RSU_DBG_RD_WATCHDOG_OFFSET = 0;
        // Definitions for MSB_rev0::RSU_RDAT_L
        constexpr  XDB::REG_ADDR_TYPE RSU_RDAT_L = 0x2a;
        constexpr   XDB::REG_MASK_TYPE RSU_RDAT_L_D = 0xffff;
        constexpr   int RSU_RDAT_L_D_OFFSET = 0;
        constexpr   int RSU_RDAT_L_D_RESET = 0x0;
        // Definitions for MSB_rev0::RSU_RDAT_H
        constexpr  XDB::REG_ADDR_TYPE RSU_RDAT_H = 0x2b;
        constexpr   XDB::REG_MASK_TYPE RSU_RDAT_H_D = 0xffff;
        constexpr   int RSU_RDAT_H_D_OFFSET = 0;
        constexpr   int RSU_RDAT_H_D_RESET = 0x0;
        // Definitions for MSB_rev0::RSU_CSR
        constexpr  XDB::REG_ADDR_TYPE RSU_CSR = 0x2c;
        constexpr   XDB::REG_MASK_TYPE RSU_CSR_BUSY = 0x8000;
        constexpr   int RSU_CSR_BUSY_OFFSET = 15;
        constexpr   int RSU_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSU_CSR_DV = 0x4000;
        constexpr   int RSU_CSR_DV_OFFSET = 14;
        constexpr   int RSU_CSR_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSU_CSR_MSM_CS = 0xf0;
        constexpr   int RSU_CSR_MSM_CS_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE RSU_CSR_WDTMR = 0x8;
        constexpr   int RSU_CSR_WDTMR_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE RSU_CSR_CSEL_WE = 0x4;
        constexpr   int RSU_CSR_CSEL_WE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE RSU_CSR_CSEL = 0x2;
        constexpr   int RSU_CSR_CSEL_OFFSET = 1;
        constexpr   int RSU_CSR_CSEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSU_CSR_CFG = 0x1;
        constexpr   int RSU_CSR_CFG_OFFSET = 0;
        // Definitions for MSB_rev0::RSU_PSTAT1
        constexpr  XDB::REG_ADDR_TYPE RSU_PSTAT1 = 0x2d;
        constexpr   XDB::REG_MASK_TYPE RSU_PSTAT1_MSM_CS = 0xf0;
        constexpr   int RSU_PSTAT1_MSM_CS_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE RSU_PSTAT1_SRC = 0xf;
        constexpr   int RSU_PSTAT1_SRC_OFFSET = 0;
        // Definitions for MSB_rev0::RSU_PSTAT2
        constexpr  XDB::REG_ADDR_TYPE RSU_PSTAT2 = 0x2e;
        constexpr   XDB::REG_MASK_TYPE RSU_PSTAT2_MSM_CS = 0xf0;
        constexpr   int RSU_PSTAT2_MSM_CS_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE RSU_PSTAT2_SRC = 0xf;
        constexpr   int RSU_PSTAT2_SRC_OFFSET = 0;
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
        // Definitions for MSB_rev0::MOD1_EEPROM
        constexpr  XDB::REG_ADDR_TYPE MOD1_EEPROM = 0xb0;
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
        constexpr  XDB::REG_ADDR_TYPE MOD2_EEPROM = 0xb1;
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
        constexpr  XDB::REG_ADDR_TYPE MOD3_EEPROM = 0xb2;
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
        constexpr  XDB::REG_ADDR_TYPE MOD4_EEPROM = 0xb3;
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
        constexpr  XDB::REG_ADDR_TYPE JTAG1_OVER = 0xb4;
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
        constexpr  XDB::REG_ADDR_TYPE JTAG2_OVER = 0xb5;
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
        constexpr  XDB::REG_ADDR_TYPE JTAG3_OVER = 0xb6;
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
        constexpr  XDB::REG_ADDR_TYPE JTAG4_OVER = 0xb7;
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
            XDB::RegisterTable &myRegs = tbl->addLevel("MMW_MSB");
            // Module MSB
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
            myRegs.add(new XDB::RegisterInfo("RSU_CSR", RSU_CSR, 0, 0x7),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RSU_CSR_CSEL_WE), static_cast<unsigned int>(RSU_CSR_CSEL),
                           "W", static_cast<unsigned int>(RSU_CSR_CFG), static_cast<unsigned int>(RSU_CSR_CFG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSU_DBG", RSU_DBG, 0, 0x1f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(RSU_DBG_WR_RST_TIMER), static_cast<unsigned int>(RSU_DBG_WR_RST_TIMER),
                           "W", static_cast<unsigned int>(RSU_DBG_RD_IN_REG), static_cast<unsigned int>(RSU_DBG_RD_IN_REG),
                           "W", static_cast<unsigned int>(RSU_DBG_RD_PREV2), static_cast<unsigned int>(RSU_DBG_RD_PREV2),
                           "W", static_cast<unsigned int>(RSU_DBG_RD_PREV1), static_cast<unsigned int>(RSU_DBG_RD_PREV1),
                           "W", static_cast<unsigned int>(RSU_DBG_RD_WATCHDOG), static_cast<unsigned int>(RSU_DBG_RD_WATCHDOG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSU_PSTAT1", RSU_PSTAT1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSU_PSTAT2", RSU_PSTAT2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSU_RDAT_H", RSU_RDAT_H, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSU_RDAT_L", RSU_RDAT_L, 0, 0x0));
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
      } // End MMW_MSB
      namespace MMWSS { 
     // Begin Module BI
        // Definitions for BI_rev0::BOARD_ID
        constexpr  XDB::REG_ADDR_TYPE BOARD_ID = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_ID_MF = 0x4000;
        constexpr   int BOARD_ID_MF_OFFSET = 14;
        constexpr   int BOARD_ID_MF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_ID_PN = 0x3fff;
        constexpr   int BOARD_ID_PN_OFFSET = 0;
        constexpr   int BOARD_ID_PN_RESET = 0x734;
        // Definitions for BI_rev0::ID_EEPROM
        constexpr  XDB::REG_ADDR_TYPE ID_EEPROM = 0x1;
        constexpr   XDB::REG_MASK_TYPE ID_EEPROM_I2C_RDAT = 0x80;
        constexpr   int ID_EEPROM_I2C_RDAT_OFFSET = 7;
        constexpr   int ID_EEPROM_I2C_RDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ID_EEPROM_I2C_WE = 0x4;
        constexpr   int ID_EEPROM_I2C_WE_OFFSET = 2;
        constexpr   int ID_EEPROM_I2C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ID_EEPROM_I2C_SCLK = 0x2;
        constexpr   int ID_EEPROM_I2C_SCLK_OFFSET = 1;
        constexpr   int ID_EEPROM_I2C_SCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ID_EEPROM_I2C_DATA = 0x1;
        constexpr   int ID_EEPROM_I2C_DATA_OFFSET = 0;
        constexpr   int ID_EEPROM_I2C_DATA_RESET = 0x0;
        // Definitions for BI_rev0::FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE FPGA_REV = 0x2;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MINOR = 0xff00;
        constexpr   int FPGA_REV_MINOR_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE FPGA_REV_MAJOR = 0xff;
        constexpr   int FPGA_REV_MAJOR_OFFSET = 0;
        // Definitions for BI_rev0::DIAG
        constexpr  XDB::REG_ADDR_TYPE DIAG = 0x3;
        constexpr   XDB::REG_MASK_TYPE DIAG_DAT = 0xffff;
        constexpr   int DIAG_DAT_OFFSET = 0;
        constexpr   int DIAG_DAT_RESET = 0x0;
        // Definitions for BI_rev0::BOARD_CTRL
        constexpr  XDB::REG_ADDR_TYPE BOARD_CTRL = 0x4;
        constexpr   XDB::REG_MASK_TYPE BOARD_CTRL_BOX_PRES = 0x4000;
        constexpr   int BOARD_CTRL_BOX_PRES_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE BOARD_CTRL_MSB1 = 0x2000;
        constexpr   int BOARD_CTRL_MSB1_OFFSET = 13;
        constexpr   XDB::REG_MASK_TYPE BOARD_CTRL_MSB0 = 0x1000;
        constexpr   int BOARD_CTRL_MSB0_OFFSET = 12;
        constexpr   XDB::REG_MASK_TYPE BOARD_CTRL_CLKDIS_WE = 0x800;
        constexpr   int BOARD_CTRL_CLKDIS_WE_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE BOARD_CTRL_CLKDIS = 0x400;
        constexpr   int BOARD_CTRL_CLKDIS_OFFSET = 10;
        constexpr   int BOARD_CTRL_CLKDIS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_CTRL_TMO = 0x200;
        constexpr   int BOARD_CTRL_TMO_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE BOARD_CTRL_OVF = 0x100;
        constexpr   int BOARD_CTRL_OVF_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE BOARD_CTRL_PORT_SEL = 0x80;
        constexpr   int BOARD_CTRL_PORT_SEL_OFFSET = 7;
        constexpr   XDB::REG_MASK_TYPE BOARD_CTRL_ACT_PORT_WE = 0x40;
        constexpr   int BOARD_CTRL_ACT_PORT_WE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE BOARD_CTRL_ACT_PORT = 0x20;
        constexpr   int BOARD_CTRL_ACT_PORT_OFFSET = 5;
        constexpr   int BOARD_CTRL_ACT_PORT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_CTRL_WAIT_CNT_WE = 0x10;
        constexpr   int BOARD_CTRL_WAIT_CNT_WE_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE BOARD_CTRL_WAIT_CNT = 0xf;
        constexpr   int BOARD_CTRL_WAIT_CNT_OFFSET = 0;
        constexpr   int BOARD_CTRL_WAIT_CNT_RESET = 0x0;
        // Definitions for BI_rev0::BD_SB_EN
        constexpr  XDB::REG_ADDR_TYPE BD_SB_EN = 0x5;
        constexpr   XDB::REG_MASK_TYPE BD_SB_EN_R8 = 0x8000;
        constexpr   int BD_SB_EN_R8_OFFSET = 15;
        constexpr   int BD_SB_EN_R8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BD_SB_EN_R7 = 0x4000;
        constexpr   int BD_SB_EN_R7_OFFSET = 14;
        constexpr   int BD_SB_EN_R7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BD_SB_EN_R6 = 0x2000;
        constexpr   int BD_SB_EN_R6_OFFSET = 13;
        constexpr   int BD_SB_EN_R6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BD_SB_EN_R5 = 0x1000;
        constexpr   int BD_SB_EN_R5_OFFSET = 12;
        constexpr   int BD_SB_EN_R5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BD_SB_EN_R4 = 0x800;
        constexpr   int BD_SB_EN_R4_OFFSET = 11;
        constexpr   int BD_SB_EN_R4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BD_SB_EN_R3 = 0x400;
        constexpr   int BD_SB_EN_R3_OFFSET = 10;
        constexpr   int BD_SB_EN_R3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BD_SB_EN_R2 = 0x200;
        constexpr   int BD_SB_EN_R2_OFFSET = 9;
        constexpr   int BD_SB_EN_R2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BD_SB_EN_R1 = 0x100;
        constexpr   int BD_SB_EN_R1_OFFSET = 8;
        constexpr   int BD_SB_EN_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BD_SB_EN_D8 = 0x80;
        constexpr   int BD_SB_EN_D8_OFFSET = 7;
        constexpr   int BD_SB_EN_D8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BD_SB_EN_D7 = 0x40;
        constexpr   int BD_SB_EN_D7_OFFSET = 6;
        constexpr   int BD_SB_EN_D7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BD_SB_EN_D6 = 0x20;
        constexpr   int BD_SB_EN_D6_OFFSET = 5;
        constexpr   int BD_SB_EN_D6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BD_SB_EN_D5 = 0x10;
        constexpr   int BD_SB_EN_D5_OFFSET = 4;
        constexpr   int BD_SB_EN_D5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BD_SB_EN_D4 = 0x8;
        constexpr   int BD_SB_EN_D4_OFFSET = 3;
        constexpr   int BD_SB_EN_D4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BD_SB_EN_D3 = 0x4;
        constexpr   int BD_SB_EN_D3_OFFSET = 2;
        constexpr   int BD_SB_EN_D3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BD_SB_EN_D2 = 0x2;
        constexpr   int BD_SB_EN_D2_OFFSET = 1;
        constexpr   int BD_SB_EN_D2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BD_SB_EN_D1 = 0x1;
        constexpr   int BD_SB_EN_D1_OFFSET = 0;
        constexpr   int BD_SB_EN_D1_RESET = 0x0;
        // Definitions for BI_rev0::BD_SB_RD
        constexpr  XDB::REG_ADDR_TYPE BD_SB_RD = 0x6;
        constexpr   XDB::REG_MASK_TYPE BD_SB_RD_SBTRIG = 0xff00;
        constexpr   int BD_SB_RD_SBTRIG_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE BD_SB_RD_SBCLOCK = 0xff;
        constexpr   int BD_SB_RD_SBCLOCK_OFFSET = 0;
        // Definitions for BI_rev0::RESET
        constexpr  XDB::REG_ADDR_TYPE RESET = 0x7;
        constexpr   XDB::REG_MASK_TYPE RESET_PURST = 0x4;
        constexpr   int RESET_PURST_OFFSET = 2;
        constexpr   int RESET_PURST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RESET_MSB_RST = 0x2;
        constexpr   int RESET_MSB_RST_OFFSET = 1;
        constexpr   int RESET_MSB_RST_RESET = 0x0;
        // Definitions for BI_rev0::PWR_CTRL
        constexpr  XDB::REG_ADDR_TYPE PWR_CTRL = 0x8;
        constexpr   XDB::REG_MASK_TYPE PWR_CTRL_POGO_MODE_WE = 0x400;
        constexpr   int PWR_CTRL_POGO_MODE_WE_OFFSET = 10;
        constexpr   int PWR_CTRL_POGO_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_CTRL_POGO_MODE = 0x300;
        constexpr   int PWR_CTRL_POGO_MODE_OFFSET = 8;
        constexpr   int PWR_CTRL_POGO_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_CTRL_DUT_PWR_ON = 0x80;
        constexpr   int PWR_CTRL_DUT_PWR_ON_OFFSET = 7;
        constexpr   int PWR_CTRL_DUT_PWR_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_CTRL_PDB_48V_EN_WE = 0x40;
        constexpr   int PWR_CTRL_PDB_48V_EN_WE_OFFSET = 6;
        constexpr   int PWR_CTRL_PDB_48V_EN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_CTRL_PDB_48V_EN = 0x20;
        constexpr   int PWR_CTRL_PDB_48V_EN_OFFSET = 5;
        constexpr   int PWR_CTRL_PDB_48V_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_CTRL_PDB_OK = 0x10;
        constexpr   int PWR_CTRL_PDB_OK_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE PWR_CTRL_I2C_RDAT = 0x8;
        constexpr   int PWR_CTRL_I2C_RDAT_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE PWR_CTRL_I2C_WE = 0x4;
        constexpr   int PWR_CTRL_I2C_WE_OFFSET = 2;
        constexpr   int PWR_CTRL_I2C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_CTRL_I2C_SCLK = 0x2;
        constexpr   int PWR_CTRL_I2C_SCLK_OFFSET = 1;
        constexpr   int PWR_CTRL_I2C_SCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_CTRL_I2C_DATA = 0x1;
        constexpr   int PWR_CTRL_I2C_DATA_OFFSET = 0;
        constexpr   int PWR_CTRL_I2C_DATA_RESET = 0x0;
        // Definitions for BI_rev0::RSU_DBG
        constexpr  XDB::REG_ADDR_TYPE RSU_DBG = 0x9;
        constexpr   XDB::REG_MASK_TYPE RSU_DBG_RSU_ST = 0xf00;
        constexpr   int RSU_DBG_RSU_ST_OFFSET = 8;
        constexpr   int RSU_DBG_RSU_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSU_DBG_WR_RST_TIMER = 0x10;
        constexpr   int RSU_DBG_WR_RST_TIMER_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE RSU_DBG_RD_IN_REG = 0x8;
        constexpr   int RSU_DBG_RD_IN_REG_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE RSU_DBG_RD_PREV2 = 0x4;
        constexpr   int RSU_DBG_RD_PREV2_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE RSU_DBG_RD_PREV1 = 0x2;
        constexpr   int RSU_DBG_RD_PREV1_OFFSET = 1;
        constexpr   XDB::REG_MASK_TYPE RSU_DBG_RD_WATCHDOG = 0x1;
        constexpr   int RSU_DBG_RD_WATCHDOG_OFFSET = 0;
        // Definitions for BI_rev0::RSU_RDAT_L
        constexpr  XDB::REG_ADDR_TYPE RSU_RDAT_L = 0xa;
        constexpr   XDB::REG_MASK_TYPE RSU_RDAT_L_D = 0xffff;
        constexpr   int RSU_RDAT_L_D_OFFSET = 0;
        constexpr   int RSU_RDAT_L_D_RESET = 0x0;
        // Definitions for BI_rev0::RSU_RDAT_H
        constexpr  XDB::REG_ADDR_TYPE RSU_RDAT_H = 0xb;
        constexpr   XDB::REG_MASK_TYPE RSU_RDAT_H_D = 0xffff;
        constexpr   int RSU_RDAT_H_D_OFFSET = 0;
        constexpr   int RSU_RDAT_H_D_RESET = 0x0;
        // Definitions for BI_rev0::RSU_CSR
        constexpr  XDB::REG_ADDR_TYPE RSU_CSR = 0xc;
        constexpr   XDB::REG_MASK_TYPE RSU_CSR_BUSY = 0x8000;
        constexpr   int RSU_CSR_BUSY_OFFSET = 15;
        constexpr   int RSU_CSR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSU_CSR_DV = 0x4000;
        constexpr   int RSU_CSR_DV_OFFSET = 14;
        constexpr   int RSU_CSR_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSU_CSR_MSM_CS = 0xf0;
        constexpr   int RSU_CSR_MSM_CS_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE RSU_CSR_WDTMR = 0x8;
        constexpr   int RSU_CSR_WDTMR_OFFSET = 3;
        constexpr   XDB::REG_MASK_TYPE RSU_CSR_CSEL_WE = 0x4;
        constexpr   int RSU_CSR_CSEL_WE_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE RSU_CSR_CSEL = 0x2;
        constexpr   int RSU_CSR_CSEL_OFFSET = 1;
        constexpr   int RSU_CSR_CSEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE RSU_CSR_CFG = 0x1;
        constexpr   int RSU_CSR_CFG_OFFSET = 0;
        // Definitions for BI_rev0::RSU_PSTAT1
        constexpr  XDB::REG_ADDR_TYPE RSU_PSTAT1 = 0xd;
        constexpr   XDB::REG_MASK_TYPE RSU_PSTAT1_MSM_CS = 0xf0;
        constexpr   int RSU_PSTAT1_MSM_CS_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE RSU_PSTAT1_SRC = 0xf;
        constexpr   int RSU_PSTAT1_SRC_OFFSET = 0;
        // Definitions for BI_rev0::RSU_PSTAT2
        constexpr  XDB::REG_ADDR_TYPE RSU_PSTAT2 = 0xe;
        constexpr   XDB::REG_MASK_TYPE RSU_PSTAT2_MSM_CS = 0xf0;
        constexpr   int RSU_PSTAT2_MSM_CS_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE RSU_PSTAT2_SRC = 0xf;
        constexpr   int RSU_PSTAT2_SRC_OFFSET = 0;
        // Definitions for BI_rev0::UFM_SETUP
        constexpr  XDB::REG_ADDR_TYPE UFM_SETUP = 0xf;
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
        // Definitions for BI_rev0::UFM_WDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT = 0x10;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_D = 0xffff;
        constexpr   int UFM_WDAT_D_OFFSET = 0;
        constexpr   int UFM_WDAT_D_RESET = 0x0;
        // Definitions for BI_rev0::UFM_RDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT = 0x11;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_D = 0xffff;
        constexpr   int UFM_RDAT_D_OFFSET = 0;
        constexpr   int UFM_RDAT_D_RESET = 0x0;
        // Definitions for BI_rev0::UFM_EXTA
        constexpr  XDB::REG_ADDR_TYPE UFM_EXTA = 0x14;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_ADDR_WE = 0x400;
        constexpr   int UFM_EXTA_ADDR_WE_OFFSET = 10;
        constexpr   int UFM_EXTA_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_ADDR_ER = 0x300;
        constexpr   int UFM_EXTA_ADDR_ER_OFFSET = 8;
        constexpr   int UFM_EXTA_ADDR_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_ADDR = 0xff;
        constexpr   int UFM_EXTA_ADDR_OFFSET = 0;
        constexpr   int UFM_EXTA_ADDR_RESET = 0x0;
        // Definitions for BI_rev0::UFM_WDAT_EXT
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_EXT = 0x12;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_EXT_D = 0xffff;
        constexpr   int UFM_WDAT_EXT_D_OFFSET = 0;
        constexpr   int UFM_WDAT_EXT_D_RESET = 0x0;
        // Definitions for BI_rev0::UFM_RDAT_EXT
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_EXT = 0x13;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_EXT_D = 0xffff;
        constexpr   int UFM_RDAT_EXT_D_OFFSET = 0;
        constexpr   int UFM_RDAT_EXT_D_RESET = 0x0;
        // Definitions for BI_rev0::PXIE12_CSR
        constexpr  XDB::REG_ADDR_TYPE PXIE12_CSR = 0x15;
        constexpr   XDB::REG_MASK_TYPE PXIE12_CSR_P2_DET = 0x8000;
        constexpr   int PXIE12_CSR_P2_DET_OFFSET = 15;
        constexpr   int PXIE12_CSR_P2_DET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PXIE12_CSR_P2_GENTRG = 0x4000;
        constexpr   int PXIE12_CSR_P2_GENTRG_OFFSET = 14;
        constexpr   int PXIE12_CSR_P2_GENTRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PXIE12_CSR_P2_WE = 0x2000;
        constexpr   int PXIE12_CSR_P2_WE_OFFSET = 13;
        constexpr   int PXIE12_CSR_P2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PXIE12_CSR_P2_RCV_ENB = 0x1000;
        constexpr   int PXIE12_CSR_P2_RCV_ENB_OFFSET = 12;
        constexpr   int PXIE12_CSR_P2_RCV_ENB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PXIE12_CSR_P2_DRV_ENB = 0x800;
        constexpr   int PXIE12_CSR_P2_DRV_ENB_OFFSET = 11;
        constexpr   int PXIE12_CSR_P2_DRV_ENB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PXIE12_CSR_P2_SEL = 0x700;
        constexpr   int PXIE12_CSR_P2_SEL_OFFSET = 8;
        constexpr   int PXIE12_CSR_P2_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PXIE12_CSR_P1_DET = 0x80;
        constexpr   int PXIE12_CSR_P1_DET_OFFSET = 7;
        constexpr   int PXIE12_CSR_P1_DET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PXIE12_CSR_P1_GENTRIG = 0x40;
        constexpr   int PXIE12_CSR_P1_GENTRIG_OFFSET = 6;
        constexpr   int PXIE12_CSR_P1_GENTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PXIE12_CSR_P1_WE = 0x20;
        constexpr   int PXIE12_CSR_P1_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE PXIE12_CSR_P1_RCV_ENB = 0x10;
        constexpr   int PXIE12_CSR_P1_RCV_ENB_OFFSET = 4;
        constexpr   int PXIE12_CSR_P1_RCV_ENB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PXIE12_CSR_P1_DRV_ENB = 0x8;
        constexpr   int PXIE12_CSR_P1_DRV_ENB_OFFSET = 3;
        constexpr   int PXIE12_CSR_P1_DRV_ENB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PXIE12_CSR_P1_SEL = 0x7;
        constexpr   int PXIE12_CSR_P1_SEL_OFFSET = 0;
        constexpr   int PXIE12_CSR_P1_SEL_RESET = 0x0;
        // Definitions for BI_rev0::PXIE34_CSR
        constexpr  XDB::REG_ADDR_TYPE PXIE34_CSR = 0x16;
        constexpr   XDB::REG_MASK_TYPE PXIE34_CSR_P4_DET = 0x8000;
        constexpr   int PXIE34_CSR_P4_DET_OFFSET = 15;
        constexpr   int PXIE34_CSR_P4_DET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PXIE34_CSR_P4_GENTRG = 0x4000;
        constexpr   int PXIE34_CSR_P4_GENTRG_OFFSET = 14;
        constexpr   int PXIE34_CSR_P4_GENTRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PXIE34_CSR_P4_WE = 0x2000;
        constexpr   int PXIE34_CSR_P4_WE_OFFSET = 13;
        constexpr   int PXIE34_CSR_P4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PXIE34_CSR_P4_RCV_ENB = 0x1000;
        constexpr   int PXIE34_CSR_P4_RCV_ENB_OFFSET = 12;
        constexpr   int PXIE34_CSR_P4_RCV_ENB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PXIE34_CSR_P4_DRV_ENB = 0x800;
        constexpr   int PXIE34_CSR_P4_DRV_ENB_OFFSET = 11;
        constexpr   int PXIE34_CSR_P4_DRV_ENB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PXIE34_CSR_P4_SEL = 0x700;
        constexpr   int PXIE34_CSR_P4_SEL_OFFSET = 8;
        constexpr   int PXIE34_CSR_P4_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PXIE34_CSR_P3_DET = 0x80;
        constexpr   int PXIE34_CSR_P3_DET_OFFSET = 7;
        constexpr   int PXIE34_CSR_P3_DET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PXIE34_CSR_P3_GENTRIG = 0x40;
        constexpr   int PXIE34_CSR_P3_GENTRIG_OFFSET = 6;
        constexpr   int PXIE34_CSR_P3_GENTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PXIE34_CSR_P3_WE = 0x20;
        constexpr   int PXIE34_CSR_P3_WE_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE PXIE34_CSR_P3_RCV_ENB = 0x10;
        constexpr   int PXIE34_CSR_P3_RCV_ENB_OFFSET = 4;
        constexpr   int PXIE34_CSR_P3_RCV_ENB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PXIE34_CSR_P3_DRV_ENB = 0x8;
        constexpr   int PXIE34_CSR_P3_DRV_ENB_OFFSET = 3;
        constexpr   int PXIE34_CSR_P3_DRV_ENB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PXIE34_CSR_P3_SEL = 0x7;
        constexpr   int PXIE34_CSR_P3_SEL_OFFSET = 0;
        constexpr   int PXIE34_CSR_P3_SEL_RESET = 0x0;
        // End Module BI
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("MMWSS");
            // Module BI
            myRegs.add(new XDB::RegisterInfo("BD_SB_EN", BD_SB_EN, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BD_SB_RD", BD_SB_RD, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BOARD_CTRL", BOARD_CTRL, 0, 0xf7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(BOARD_CTRL_CLKDIS_WE), static_cast<unsigned int>(BOARD_CTRL_CLKDIS),
                           "RC", static_cast<unsigned int>(BOARD_CTRL_TMO), static_cast<unsigned int>(BOARD_CTRL_TMO),
                           "RC", static_cast<unsigned int>(BOARD_CTRL_OVF), static_cast<unsigned int>(BOARD_CTRL_OVF),
                           "WE", static_cast<unsigned int>(BOARD_CTRL_ACT_PORT_WE), static_cast<unsigned int>(BOARD_CTRL_ACT_PORT),
                           "WE", static_cast<unsigned int>(BOARD_CTRL_WAIT_CNT_WE), static_cast<unsigned int>(BOARD_CTRL_WAIT_CNT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BOARD_ID", BOARD_ID, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DIAG", DIAG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FPGA_REV", FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ID_EEPROM", ID_EEPROM, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("PWR_CTRL", PWR_CTRL, 0, 0x767),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_CTRL_POGO_MODE_WE), static_cast<unsigned int>(PWR_CTRL_POGO_MODE),
                           "WE", static_cast<unsigned int>(PWR_CTRL_PDB_48V_EN_WE), static_cast<unsigned int>(PWR_CTRL_PDB_48V_EN),
                           "WE", static_cast<unsigned int>(PWR_CTRL_I2C_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PXIE12_CSR", PXIE12_CSR, 0, 0xffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(PXIE12_CSR_P2_DET), static_cast<unsigned int>(PXIE12_CSR_P2_DET),
                           "W", static_cast<unsigned int>(PXIE12_CSR_P2_GENTRG), static_cast<unsigned int>(PXIE12_CSR_P2_GENTRG),
                           "WE", static_cast<unsigned int>(PXIE12_CSR_P2_WE), static_cast<unsigned int>(0x0),
                           "RC", static_cast<unsigned int>(PXIE12_CSR_P1_DET), static_cast<unsigned int>(PXIE12_CSR_P1_DET),
                           "W", static_cast<unsigned int>(PXIE12_CSR_P1_GENTRIG), static_cast<unsigned int>(PXIE12_CSR_P1_GENTRIG),
                           "WE", static_cast<unsigned int>(PXIE12_CSR_P1_WE), static_cast<unsigned int>(0x1f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PXIE34_CSR", PXIE34_CSR, 0, 0xffff),
                       new XDB::RWBitControl(
                           "RC", static_cast<unsigned int>(PXIE34_CSR_P4_DET), static_cast<unsigned int>(PXIE34_CSR_P4_DET),
                           "W", static_cast<unsigned int>(PXIE34_CSR_P4_GENTRG), static_cast<unsigned int>(PXIE34_CSR_P4_GENTRG),
                           "WE", static_cast<unsigned int>(PXIE34_CSR_P4_WE), static_cast<unsigned int>(0x0),
                           "RC", static_cast<unsigned int>(PXIE34_CSR_P3_DET), static_cast<unsigned int>(PXIE34_CSR_P3_DET),
                           "W", static_cast<unsigned int>(PXIE34_CSR_P3_GENTRIG), static_cast<unsigned int>(PXIE34_CSR_P3_GENTRIG),
                           "WE", static_cast<unsigned int>(PXIE34_CSR_P3_WE), static_cast<unsigned int>(0x1f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RESET", RESET, 0, 0x6),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(RESET_PURST), static_cast<unsigned int>(RESET_PURST),
                           "W", static_cast<unsigned int>(RESET_MSB_RST), static_cast<unsigned int>(RESET_MSB_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSU_CSR", RSU_CSR, 0, 0x7),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(RSU_CSR_CSEL_WE), static_cast<unsigned int>(RSU_CSR_CSEL),
                           "W", static_cast<unsigned int>(RSU_CSR_CFG), static_cast<unsigned int>(RSU_CSR_CFG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSU_DBG", RSU_DBG, 0, 0x1f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(RSU_DBG_WR_RST_TIMER), static_cast<unsigned int>(RSU_DBG_WR_RST_TIMER),
                           "W", static_cast<unsigned int>(RSU_DBG_RD_IN_REG), static_cast<unsigned int>(RSU_DBG_RD_IN_REG),
                           "W", static_cast<unsigned int>(RSU_DBG_RD_PREV2), static_cast<unsigned int>(RSU_DBG_RD_PREV2),
                           "W", static_cast<unsigned int>(RSU_DBG_RD_PREV1), static_cast<unsigned int>(RSU_DBG_RD_PREV1),
                           "W", static_cast<unsigned int>(RSU_DBG_RD_WATCHDOG), static_cast<unsigned int>(RSU_DBG_RD_WATCHDOG), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("RSU_PSTAT1", RSU_PSTAT1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSU_PSTAT2", RSU_PSTAT2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSU_RDAT_H", RSU_RDAT_H, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("RSU_RDAT_L", RSU_RDAT_L, 0, 0x0));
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
      } // End MMWSS
      namespace RF { 
     // Begin Module PD
        // Definitions for PD_RFC::TEST_BCAST
        constexpr  XDB::REG_ADDR_TYPE TEST_BCAST = 0xe0;
        constexpr   XDB::REG_MASK_TYPE TEST_BCAST_TEST = 0xffff;
        constexpr   int TEST_BCAST_TEST_OFFSET = 0;
        constexpr   int TEST_BCAST_TEST_RESET = 0x0;
        // Definitions for PD_RFC::REV_RESET_BCAST
        constexpr  XDB::REG_ADDR_TYPE REV_RESET_BCAST = 0xe1;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_BCAST_RESET = 0x8000;
        constexpr   int REV_RESET_BCAST_RESET_OFFSET = 15;
        constexpr   int REV_RESET_BCAST_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_BCAST_UFMCLK_WE = 0x4000;
        constexpr   int REV_RESET_BCAST_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RESET_BCAST_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_BCAST_UFMCLK = 0x2000;
        constexpr   int REV_RESET_BCAST_UFMCLK_OFFSET = 13;
        constexpr   int REV_RESET_BCAST_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_BCAST_MODREV = 0xf00;
        constexpr   int REV_RESET_BCAST_MODREV_OFFSET = 8;
        constexpr   int REV_RESET_BCAST_MODREV_RESET = 0xa;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_BCAST_REV = 0xff;
        constexpr   int REV_RESET_BCAST_REV_OFFSET = 0;
        constexpr   int REV_RESET_BCAST_REV_RESET = 0x0;
        // Definitions for PD_RFC::UFM_SETUP_BCAST
        constexpr  XDB::REG_ADDR_TYPE UFM_SETUP_BCAST = 0xe2;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_BCAST_BUSY = 0x8000;
        constexpr   int UFM_SETUP_BCAST_BUSY_OFFSET = 15;
        constexpr   int UFM_SETUP_BCAST_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_BCAST_DV = 0x4000;
        constexpr   int UFM_SETUP_BCAST_DV_OFFSET = 14;
        constexpr   int UFM_SETUP_BCAST_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_BCAST_RD_REQ = 0x2000;
        constexpr   int UFM_SETUP_BCAST_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SETUP_BCAST_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_BCAST_WR_REQ = 0x1000;
        constexpr   int UFM_SETUP_BCAST_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SETUP_BCAST_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_BCAST_ER_REQ = 0x800;
        constexpr   int UFM_SETUP_BCAST_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SETUP_BCAST_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_BCAST_ADDR_WE = 0x400;
        constexpr   int UFM_SETUP_BCAST_ADDR_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_BCAST_ADDR_ER = 0x200;
        constexpr   int UFM_SETUP_BCAST_ADDR_ER_OFFSET = 9;
        constexpr   int UFM_SETUP_BCAST_ADDR_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_BCAST_ADDR = 0x1ff;
        constexpr   int UFM_SETUP_BCAST_ADDR_OFFSET = 0;
        constexpr   int UFM_SETUP_BCAST_ADDR_RESET = 0x0;
        // Definitions for PD_RFC::UFM_WDAT_BCAST
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_BCAST = 0xe3;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_BCAST_D = 0xffff;
        constexpr   int UFM_WDAT_BCAST_D_OFFSET = 0;
        constexpr   int UFM_WDAT_BCAST_D_RESET = 0x0;
        // Definitions for PD_RFC::UFM_RDAT_BCAST
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_BCAST = 0xe4;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_BCAST_D = 0xffff;
        constexpr   int UFM_RDAT_BCAST_D_OFFSET = 0;
        constexpr   int UFM_RDAT_BCAST_D_RESET = 0x0;
        // Definitions for PD_RFC::ATTEN_BCAST
        constexpr  XDB::REG_ADDR_TYPE ATTEN_BCAST = 0xe5;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_LE = 0x2000;
        constexpr   int ATTEN_BCAST_LE_OFFSET = 13;
        constexpr   int ATTEN_BCAST_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_SEL_WE = 0x1000;
        constexpr   int ATTEN_BCAST_SEL_WE_OFFSET = 12;
        constexpr   int ATTEN_BCAST_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_SEL = 0xf00;
        constexpr   int ATTEN_BCAST_SEL_OFFSET = 8;
        constexpr   int ATTEN_BCAST_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_DAT_WE = 0x80;
        constexpr   int ATTEN_BCAST_DAT_WE_OFFSET = 7;
        constexpr   int ATTEN_BCAST_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_DAT = 0x7f;
        constexpr   int ATTEN_BCAST_DAT_OFFSET = 0;
        constexpr   int ATTEN_BCAST_DAT_RESET = 0x0;
        // Definitions for PD_RFC::PWR_ENA_1_BCAST
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_1_BCAST = 0xe6;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_BCAST_PWR15_WE = 0x200;
        constexpr   int PWR_ENA_1_BCAST_PWR15_WE_OFFSET = 9;
        constexpr   int PWR_ENA_1_BCAST_PWR15_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_BCAST_PWR15 = 0x100;
        constexpr   int PWR_ENA_1_BCAST_PWR15_OFFSET = 8;
        constexpr   int PWR_ENA_1_BCAST_PWR15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_BCAST_PWR14_WE = 0x80;
        constexpr   int PWR_ENA_1_BCAST_PWR14_WE_OFFSET = 7;
        constexpr   int PWR_ENA_1_BCAST_PWR14_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_BCAST_PWR14 = 0x40;
        constexpr   int PWR_ENA_1_BCAST_PWR14_OFFSET = 6;
        constexpr   int PWR_ENA_1_BCAST_PWR14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_BCAST_PWR13_WE = 0x20;
        constexpr   int PWR_ENA_1_BCAST_PWR13_WE_OFFSET = 5;
        constexpr   int PWR_ENA_1_BCAST_PWR13_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_BCAST_PWR13 = 0x10;
        constexpr   int PWR_ENA_1_BCAST_PWR13_OFFSET = 4;
        constexpr   int PWR_ENA_1_BCAST_PWR13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_BCAST_PWR12_WE = 0x8;
        constexpr   int PWR_ENA_1_BCAST_PWR12_WE_OFFSET = 3;
        constexpr   int PWR_ENA_1_BCAST_PWR12_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_BCAST_PWR12 = 0x4;
        constexpr   int PWR_ENA_1_BCAST_PWR12_OFFSET = 2;
        constexpr   int PWR_ENA_1_BCAST_PWR12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_BCAST_PWR11_WE = 0x2;
        constexpr   int PWR_ENA_1_BCAST_PWR11_WE_OFFSET = 1;
        constexpr   int PWR_ENA_1_BCAST_PWR11_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_BCAST_PWR11 = 0x1;
        constexpr   int PWR_ENA_1_BCAST_PWR11_OFFSET = 0;
        constexpr   int PWR_ENA_1_BCAST_PWR11_RESET = 0x0;
        // Definitions for PD_RFC::PWR_ENA_2_BCAST
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_2_BCAST = 0xe7;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_BCAST_PWR10_WE = 0x8000;
        constexpr   int PWR_ENA_2_BCAST_PWR10_WE_OFFSET = 15;
        constexpr   int PWR_ENA_2_BCAST_PWR10_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_BCAST_PWR10 = 0x4000;
        constexpr   int PWR_ENA_2_BCAST_PWR10_OFFSET = 14;
        constexpr   int PWR_ENA_2_BCAST_PWR10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_BCAST_PWR9_WE = 0x2000;
        constexpr   int PWR_ENA_2_BCAST_PWR9_WE_OFFSET = 13;
        constexpr   int PWR_ENA_2_BCAST_PWR9_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_BCAST_PWR9 = 0x1000;
        constexpr   int PWR_ENA_2_BCAST_PWR9_OFFSET = 12;
        constexpr   int PWR_ENA_2_BCAST_PWR9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_BCAST_PWR8_WE = 0x800;
        constexpr   int PWR_ENA_2_BCAST_PWR8_WE_OFFSET = 11;
        constexpr   int PWR_ENA_2_BCAST_PWR8_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_BCAST_PWR8 = 0x400;
        constexpr   int PWR_ENA_2_BCAST_PWR8_OFFSET = 10;
        constexpr   int PWR_ENA_2_BCAST_PWR8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_BCAST_PWR7_WE = 0x200;
        constexpr   int PWR_ENA_2_BCAST_PWR7_WE_OFFSET = 9;
        constexpr   int PWR_ENA_2_BCAST_PWR7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_BCAST_PWR7 = 0x100;
        constexpr   int PWR_ENA_2_BCAST_PWR7_OFFSET = 8;
        constexpr   int PWR_ENA_2_BCAST_PWR7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_BCAST_PWR6_WE = 0x80;
        constexpr   int PWR_ENA_2_BCAST_PWR6_WE_OFFSET = 7;
        constexpr   int PWR_ENA_2_BCAST_PWR6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_BCAST_PWR6 = 0x40;
        constexpr   int PWR_ENA_2_BCAST_PWR6_OFFSET = 6;
        constexpr   int PWR_ENA_2_BCAST_PWR6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_BCAST_PWR5_WE = 0x20;
        constexpr   int PWR_ENA_2_BCAST_PWR5_WE_OFFSET = 5;
        constexpr   int PWR_ENA_2_BCAST_PWR5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_BCAST_PWR5 = 0x10;
        constexpr   int PWR_ENA_2_BCAST_PWR5_OFFSET = 4;
        constexpr   int PWR_ENA_2_BCAST_PWR5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_BCAST_PWR4_WE = 0x8;
        constexpr   int PWR_ENA_2_BCAST_PWR4_WE_OFFSET = 3;
        constexpr   int PWR_ENA_2_BCAST_PWR4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_BCAST_PWR4 = 0x4;
        constexpr   int PWR_ENA_2_BCAST_PWR4_OFFSET = 2;
        constexpr   int PWR_ENA_2_BCAST_PWR4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_BCAST_PWR3_WE = 0x2;
        constexpr   int PWR_ENA_2_BCAST_PWR3_WE_OFFSET = 1;
        constexpr   int PWR_ENA_2_BCAST_PWR3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_BCAST_PWR3 = 0x1;
        constexpr   int PWR_ENA_2_BCAST_PWR3_OFFSET = 0;
        constexpr   int PWR_ENA_2_BCAST_PWR3_RESET = 0x0;
        // Definitions for PD_RFC::PWR_ENA_3_BCAST
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_3_BCAST = 0xe8;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_BCAST_PWR2_WE = 0x8;
        constexpr   int PWR_ENA_3_BCAST_PWR2_WE_OFFSET = 3;
        constexpr   int PWR_ENA_3_BCAST_PWR2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_BCAST_PWR2 = 0x4;
        constexpr   int PWR_ENA_3_BCAST_PWR2_OFFSET = 2;
        constexpr   int PWR_ENA_3_BCAST_PWR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_BCAST_PWR1_WE = 0x2;
        constexpr   int PWR_ENA_3_BCAST_PWR1_WE_OFFSET = 1;
        constexpr   int PWR_ENA_3_BCAST_PWR1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_BCAST_PWR1 = 0x1;
        constexpr   int PWR_ENA_3_BCAST_PWR1_OFFSET = 0;
        constexpr   int PWR_ENA_3_BCAST_PWR1_RESET = 0x0;
        // Definitions for PD_RFC::ADC_CONF_BCAST
        constexpr  XDB::REG_ADDR_TYPE ADC_CONF_BCAST = 0xe9;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_BCAST_CONFIG_UPDATE = 0x2000;
        constexpr   int ADC_CONF_BCAST_CONFIG_UPDATE_OFFSET = 13;
        constexpr   int ADC_CONF_BCAST_CONFIG_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_BCAST_CHAN_CONFIG = 0x1c00;
        constexpr   int ADC_CONF_BCAST_CHAN_CONFIG_OFFSET = 10;
        constexpr   int ADC_CONF_BCAST_CHAN_CONFIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_BCAST_CHAN_SEL = 0x380;
        constexpr   int ADC_CONF_BCAST_CHAN_SEL_OFFSET = 7;
        constexpr   int ADC_CONF_BCAST_CHAN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_BCAST_BANDWIDTH = 0x40;
        constexpr   int ADC_CONF_BCAST_BANDWIDTH_OFFSET = 6;
        constexpr   int ADC_CONF_BCAST_BANDWIDTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_BCAST_REF_BUF_SEL = 0x38;
        constexpr   int ADC_CONF_BCAST_REF_BUF_SEL_OFFSET = 3;
        constexpr   int ADC_CONF_BCAST_REF_BUF_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_BCAST_SEQUENCER = 0x6;
        constexpr   int ADC_CONF_BCAST_SEQUENCER_OFFSET = 1;
        constexpr   int ADC_CONF_BCAST_SEQUENCER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_BCAST_READ_CONFIG = 0x1;
        constexpr   int ADC_CONF_BCAST_READ_CONFIG_OFFSET = 0;
        constexpr   int ADC_CONF_BCAST_READ_CONFIG_RESET = 0x0;
        // Definitions for PD_RFC::ADC_DAT_BCAST
        constexpr  XDB::REG_ADDR_TYPE ADC_DAT_BCAST = 0xea;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_BCAST_SOFTINIT = 0x8000;
        constexpr   int ADC_DAT_BCAST_SOFTINIT_OFFSET = 15;
        constexpr   int ADC_DAT_BCAST_SOFTINIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_BCAST_DATVAL = 0x4000;
        constexpr   int ADC_DAT_BCAST_DATVAL_OFFSET = 14;
        constexpr   int ADC_DAT_BCAST_DATVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_BCAST_DATA = 0x3fff;
        constexpr   int ADC_DAT_BCAST_DATA_OFFSET = 0;
        constexpr   int ADC_DAT_BCAST_DATA_RESET = 0x0;
        // Definitions for PD_RFC::INVENTORY_BCAST
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_BCAST = 0xff;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_BCAST_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_BCAST_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_BCAST_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_BCAST_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_BCAST_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_BCAST_EEROM_SDA_RESET = 0x0;
        // Definitions for PD_RFC::SWITCH_A_BCAST
        constexpr  XDB::REG_ADDR_TYPE SWITCH_A_BCAST = 0xeb;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_BCAST_SW31_WE = 0x800;
        constexpr   int SWITCH_A_BCAST_SW31_WE_OFFSET = 11;
        constexpr   int SWITCH_A_BCAST_SW31_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_BCAST_SW31B = 0x400;
        constexpr   int SWITCH_A_BCAST_SW31B_OFFSET = 10;
        constexpr   int SWITCH_A_BCAST_SW31B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_BCAST_SW31A = 0x200;
        constexpr   int SWITCH_A_BCAST_SW31A_OFFSET = 9;
        constexpr   int SWITCH_A_BCAST_SW31A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_BCAST_SW3_WE = 0x100;
        constexpr   int SWITCH_A_BCAST_SW3_WE_OFFSET = 8;
        constexpr   int SWITCH_A_BCAST_SW3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_BCAST_SW3B = 0x80;
        constexpr   int SWITCH_A_BCAST_SW3B_OFFSET = 7;
        constexpr   int SWITCH_A_BCAST_SW3B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_BCAST_SW3A = 0x40;
        constexpr   int SWITCH_A_BCAST_SW3A_OFFSET = 6;
        constexpr   int SWITCH_A_BCAST_SW3A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_BCAST_SW2_WE = 0x20;
        constexpr   int SWITCH_A_BCAST_SW2_WE_OFFSET = 5;
        constexpr   int SWITCH_A_BCAST_SW2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_BCAST_SW2B = 0x10;
        constexpr   int SWITCH_A_BCAST_SW2B_OFFSET = 4;
        constexpr   int SWITCH_A_BCAST_SW2B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_BCAST_SW2A = 0x8;
        constexpr   int SWITCH_A_BCAST_SW2A_OFFSET = 3;
        constexpr   int SWITCH_A_BCAST_SW2A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_BCAST_SW1_WE = 0x4;
        constexpr   int SWITCH_A_BCAST_SW1_WE_OFFSET = 2;
        constexpr   int SWITCH_A_BCAST_SW1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_BCAST_SW1B = 0x2;
        constexpr   int SWITCH_A_BCAST_SW1B_OFFSET = 1;
        constexpr   int SWITCH_A_BCAST_SW1B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_BCAST_SW1A = 0x1;
        constexpr   int SWITCH_A_BCAST_SW1A_OFFSET = 0;
        constexpr   int SWITCH_A_BCAST_SW1A_RESET = 0x0;
        // Definitions for PD_RFC::SWITCH_B_BCAST
        constexpr  XDB::REG_ADDR_TYPE SWITCH_B_BCAST = 0xec;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW32_WE = 0x800;
        constexpr   int SWITCH_B_BCAST_SW32_WE_OFFSET = 11;
        constexpr   int SWITCH_B_BCAST_SW32_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW32B = 0x400;
        constexpr   int SWITCH_B_BCAST_SW32B_OFFSET = 10;
        constexpr   int SWITCH_B_BCAST_SW32B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW32A = 0x200;
        constexpr   int SWITCH_B_BCAST_SW32A_OFFSET = 9;
        constexpr   int SWITCH_B_BCAST_SW32A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW7_WE = 0x100;
        constexpr   int SWITCH_B_BCAST_SW7_WE_OFFSET = 8;
        constexpr   int SWITCH_B_BCAST_SW7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW7B = 0x80;
        constexpr   int SWITCH_B_BCAST_SW7B_OFFSET = 7;
        constexpr   int SWITCH_B_BCAST_SW7B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW7A = 0x40;
        constexpr   int SWITCH_B_BCAST_SW7A_OFFSET = 6;
        constexpr   int SWITCH_B_BCAST_SW7A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW6_WE = 0x20;
        constexpr   int SWITCH_B_BCAST_SW6_WE_OFFSET = 5;
        constexpr   int SWITCH_B_BCAST_SW6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW6B = 0x10;
        constexpr   int SWITCH_B_BCAST_SW6B_OFFSET = 4;
        constexpr   int SWITCH_B_BCAST_SW6B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW6A = 0x8;
        constexpr   int SWITCH_B_BCAST_SW6A_OFFSET = 3;
        constexpr   int SWITCH_B_BCAST_SW6A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW5_WE = 0x4;
        constexpr   int SWITCH_B_BCAST_SW5_WE_OFFSET = 2;
        constexpr   int SWITCH_B_BCAST_SW5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW5B = 0x2;
        constexpr   int SWITCH_B_BCAST_SW5B_OFFSET = 1;
        constexpr   int SWITCH_B_BCAST_SW5B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW5A = 0x1;
        constexpr   int SWITCH_B_BCAST_SW5A_OFFSET = 0;
        constexpr   int SWITCH_B_BCAST_SW5A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_C_BCAST
        constexpr  XDB::REG_ADDR_TYPE SWITCH_C_BCAST = 0xed;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW33_WE = 0x800;
        constexpr   int SWITCH_C_BCAST_SW33_WE_OFFSET = 11;
        constexpr   int SWITCH_C_BCAST_SW33_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW33B = 0x400;
        constexpr   int SWITCH_C_BCAST_SW33B_OFFSET = 10;
        constexpr   int SWITCH_C_BCAST_SW33B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW33A = 0x200;
        constexpr   int SWITCH_C_BCAST_SW33A_OFFSET = 9;
        constexpr   int SWITCH_C_BCAST_SW33A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW11_WE = 0x100;
        constexpr   int SWITCH_C_BCAST_SW11_WE_OFFSET = 8;
        constexpr   int SWITCH_C_BCAST_SW11_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW11B = 0x80;
        constexpr   int SWITCH_C_BCAST_SW11B_OFFSET = 7;
        constexpr   int SWITCH_C_BCAST_SW11B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW11A = 0x40;
        constexpr   int SWITCH_C_BCAST_SW11A_OFFSET = 6;
        constexpr   int SWITCH_C_BCAST_SW11A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW10_WE = 0x20;
        constexpr   int SWITCH_C_BCAST_SW10_WE_OFFSET = 5;
        constexpr   int SWITCH_C_BCAST_SW10_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW10B = 0x10;
        constexpr   int SWITCH_C_BCAST_SW10B_OFFSET = 4;
        constexpr   int SWITCH_C_BCAST_SW10B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW10A = 0x8;
        constexpr   int SWITCH_C_BCAST_SW10A_OFFSET = 3;
        constexpr   int SWITCH_C_BCAST_SW10A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW9_WE = 0x4;
        constexpr   int SWITCH_C_BCAST_SW9_WE_OFFSET = 2;
        constexpr   int SWITCH_C_BCAST_SW9_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW9B = 0x2;
        constexpr   int SWITCH_C_BCAST_SW9B_OFFSET = 1;
        constexpr   int SWITCH_C_BCAST_SW9B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW9A = 0x1;
        constexpr   int SWITCH_C_BCAST_SW9A_OFFSET = 0;
        constexpr   int SWITCH_C_BCAST_SW9A_RESET = 0x0;
        // Definitions for PD_RFC::SWITCH_D_BCAST
        constexpr  XDB::REG_ADDR_TYPE SWITCH_D_BCAST = 0xee;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_BCAST_SW34_WE = 0x800;
        constexpr   int SWITCH_D_BCAST_SW34_WE_OFFSET = 11;
        constexpr   int SWITCH_D_BCAST_SW34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_BCAST_SW34B = 0x400;
        constexpr   int SWITCH_D_BCAST_SW34B_OFFSET = 10;
        constexpr   int SWITCH_D_BCAST_SW34B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_BCAST_SW34A = 0x200;
        constexpr   int SWITCH_D_BCAST_SW34A_OFFSET = 9;
        constexpr   int SWITCH_D_BCAST_SW34A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_BCAST_SW15_WE = 0x100;
        constexpr   int SWITCH_D_BCAST_SW15_WE_OFFSET = 8;
        constexpr   int SWITCH_D_BCAST_SW15_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_BCAST_SW15B = 0x80;
        constexpr   int SWITCH_D_BCAST_SW15B_OFFSET = 7;
        constexpr   int SWITCH_D_BCAST_SW15B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_BCAST_SW15A = 0x40;
        constexpr   int SWITCH_D_BCAST_SW15A_OFFSET = 6;
        constexpr   int SWITCH_D_BCAST_SW15A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_BCAST_SW14_WE = 0x20;
        constexpr   int SWITCH_D_BCAST_SW14_WE_OFFSET = 5;
        constexpr   int SWITCH_D_BCAST_SW14_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_BCAST_SW14B = 0x10;
        constexpr   int SWITCH_D_BCAST_SW14B_OFFSET = 4;
        constexpr   int SWITCH_D_BCAST_SW14B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_BCAST_SW14A = 0x8;
        constexpr   int SWITCH_D_BCAST_SW14A_OFFSET = 3;
        constexpr   int SWITCH_D_BCAST_SW14A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_BCAST_SW13_WE = 0x4;
        constexpr   int SWITCH_D_BCAST_SW13_WE_OFFSET = 2;
        constexpr   int SWITCH_D_BCAST_SW13_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_BCAST_SW13B = 0x2;
        constexpr   int SWITCH_D_BCAST_SW13B_OFFSET = 1;
        constexpr   int SWITCH_D_BCAST_SW13B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_BCAST_SW13A = 0x1;
        constexpr   int SWITCH_D_BCAST_SW13A_OFFSET = 0;
        constexpr   int SWITCH_D_BCAST_SW13A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_E_BCAST
        constexpr  XDB::REG_ADDR_TYPE SWITCH_E_BCAST = 0xef;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_CHAN2_WE = 0x2000;
        constexpr   int SWITCH_E_BCAST_CHAN2_WE_OFFSET = 13;
        constexpr   int SWITCH_E_BCAST_CHAN2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW26B = 0x1000;
        constexpr   int SWITCH_E_BCAST_SW26B_OFFSET = 12;
        constexpr   int SWITCH_E_BCAST_SW26B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW26A = 0x800;
        constexpr   int SWITCH_E_BCAST_SW26A_OFFSET = 11;
        constexpr   int SWITCH_E_BCAST_SW26A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW25B = 0x400;
        constexpr   int SWITCH_E_BCAST_SW25B_OFFSET = 10;
        constexpr   int SWITCH_E_BCAST_SW25B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW25A = 0x200;
        constexpr   int SWITCH_E_BCAST_SW25A_OFFSET = 9;
        constexpr   int SWITCH_E_BCAST_SW25A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW8B = 0x100;
        constexpr   int SWITCH_E_BCAST_SW8B_OFFSET = 8;
        constexpr   int SWITCH_E_BCAST_SW8B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW8A = 0x80;
        constexpr   int SWITCH_E_BCAST_SW8A_OFFSET = 7;
        constexpr   int SWITCH_E_BCAST_SW8A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_CHAN1_WE = 0x40;
        constexpr   int SWITCH_E_BCAST_CHAN1_WE_OFFSET = 6;
        constexpr   int SWITCH_E_BCAST_CHAN1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW24B = 0x20;
        constexpr   int SWITCH_E_BCAST_SW24B_OFFSET = 5;
        constexpr   int SWITCH_E_BCAST_SW24B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW24A = 0x10;
        constexpr   int SWITCH_E_BCAST_SW24A_OFFSET = 4;
        constexpr   int SWITCH_E_BCAST_SW24A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW23B = 0x8;
        constexpr   int SWITCH_E_BCAST_SW23B_OFFSET = 3;
        constexpr   int SWITCH_E_BCAST_SW23B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW23A = 0x4;
        constexpr   int SWITCH_E_BCAST_SW23A_OFFSET = 2;
        constexpr   int SWITCH_E_BCAST_SW23A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW4B = 0x2;
        constexpr   int SWITCH_E_BCAST_SW4B_OFFSET = 1;
        constexpr   int SWITCH_E_BCAST_SW4B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW4A = 0x1;
        constexpr   int SWITCH_E_BCAST_SW4A_OFFSET = 0;
        constexpr   int SWITCH_E_BCAST_SW4A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_F_BCAST
        constexpr  XDB::REG_ADDR_TYPE SWITCH_F_BCAST = 0xf0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_CHAN4_WE = 0x2000;
        constexpr   int SWITCH_F_BCAST_CHAN4_WE_OFFSET = 13;
        constexpr   int SWITCH_F_BCAST_CHAN4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SW30B = 0x1000;
        constexpr   int SWITCH_F_BCAST_SW30B_OFFSET = 12;
        constexpr   int SWITCH_F_BCAST_SW30B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SW30A = 0x800;
        constexpr   int SWITCH_F_BCAST_SW30A_OFFSET = 11;
        constexpr   int SWITCH_F_BCAST_SW30A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SW29B = 0x400;
        constexpr   int SWITCH_F_BCAST_SW29B_OFFSET = 10;
        constexpr   int SWITCH_F_BCAST_SW29B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SW29A = 0x200;
        constexpr   int SWITCH_F_BCAST_SW29A_OFFSET = 9;
        constexpr   int SWITCH_F_BCAST_SW29A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SW16B = 0x100;
        constexpr   int SWITCH_F_BCAST_SW16B_OFFSET = 8;
        constexpr   int SWITCH_F_BCAST_SW16B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SW16A = 0x80;
        constexpr   int SWITCH_F_BCAST_SW16A_OFFSET = 7;
        constexpr   int SWITCH_F_BCAST_SW16A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_CHAN3_WE = 0x40;
        constexpr   int SWITCH_F_BCAST_CHAN3_WE_OFFSET = 6;
        constexpr   int SWITCH_F_BCAST_CHAN3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SW28B = 0x20;
        constexpr   int SWITCH_F_BCAST_SW28B_OFFSET = 5;
        constexpr   int SWITCH_F_BCAST_SW28B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SW28A = 0x10;
        constexpr   int SWITCH_F_BCAST_SW28A_OFFSET = 4;
        constexpr   int SWITCH_F_BCAST_SW28A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SW27B = 0x8;
        constexpr   int SWITCH_F_BCAST_SW27B_OFFSET = 3;
        constexpr   int SWITCH_F_BCAST_SW27B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SW27A = 0x4;
        constexpr   int SWITCH_F_BCAST_SW27A_OFFSET = 2;
        constexpr   int SWITCH_F_BCAST_SW27A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SW12B = 0x2;
        constexpr   int SWITCH_F_BCAST_SW12B_OFFSET = 1;
        constexpr   int SWITCH_F_BCAST_SW12B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SW12A = 0x1;
        constexpr   int SWITCH_F_BCAST_SW12A_OFFSET = 0;
        constexpr   int SWITCH_F_BCAST_SW12A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_G_BCAST
        constexpr  XDB::REG_ADDR_TYPE SWITCH_G_BCAST = 0xf1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_BCAST_MEASMUX_WE = 0x2000;
        constexpr   int SWITCH_G_BCAST_MEASMUX_WE_OFFSET = 13;
        constexpr   int SWITCH_G_BCAST_MEASMUX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_BCAST_SW22B = 0x1000;
        constexpr   int SWITCH_G_BCAST_SW22B_OFFSET = 12;
        constexpr   int SWITCH_G_BCAST_SW22B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_BCAST_SW22A = 0x800;
        constexpr   int SWITCH_G_BCAST_SW22A_OFFSET = 11;
        constexpr   int SWITCH_G_BCAST_SW22A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_BCAST_SW21B = 0x400;
        constexpr   int SWITCH_G_BCAST_SW21B_OFFSET = 10;
        constexpr   int SWITCH_G_BCAST_SW21B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_BCAST_SW21A = 0x200;
        constexpr   int SWITCH_G_BCAST_SW21A_OFFSET = 9;
        constexpr   int SWITCH_G_BCAST_SW21A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_BCAST_SW20B = 0x100;
        constexpr   int SWITCH_G_BCAST_SW20B_OFFSET = 8;
        constexpr   int SWITCH_G_BCAST_SW20B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_BCAST_SW20A = 0x80;
        constexpr   int SWITCH_G_BCAST_SW20A_OFFSET = 7;
        constexpr   int SWITCH_G_BCAST_SW20A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_BCAST_SRCMUX_WE = 0x40;
        constexpr   int SWITCH_G_BCAST_SRCMUX_WE_OFFSET = 6;
        constexpr   int SWITCH_G_BCAST_SRCMUX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_BCAST_SW19B = 0x20;
        constexpr   int SWITCH_G_BCAST_SW19B_OFFSET = 5;
        constexpr   int SWITCH_G_BCAST_SW19B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_BCAST_SW19A = 0x10;
        constexpr   int SWITCH_G_BCAST_SW19A_OFFSET = 4;
        constexpr   int SWITCH_G_BCAST_SW19A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_BCAST_SW18B = 0x8;
        constexpr   int SWITCH_G_BCAST_SW18B_OFFSET = 3;
        constexpr   int SWITCH_G_BCAST_SW18B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_BCAST_SW18A = 0x4;
        constexpr   int SWITCH_G_BCAST_SW18A_OFFSET = 2;
        constexpr   int SWITCH_G_BCAST_SW18A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_BCAST_SW17B = 0x2;
        constexpr   int SWITCH_G_BCAST_SW17B_OFFSET = 1;
        constexpr   int SWITCH_G_BCAST_SW17B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_BCAST_SW17A = 0x1;
        constexpr   int SWITCH_G_BCAST_SW17A_OFFSET = 0;
        constexpr   int SWITCH_G_BCAST_SW17A_RESET = 0x0;
        // Definitions for PD_RFC::DIGIPOT_BCAST
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT_BCAST = 0xf2;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_BCAST_P_WE = 0x4000;
        constexpr   int DIGIPOT_BCAST_P_WE_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_BCAST_DP_P = 0x3800;
        constexpr   int DIGIPOT_BCAST_DP_P_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_BCAST_DP_RDACBIT = 0x400;
        constexpr   int DIGIPOT_BCAST_DP_RDACBIT_OFFSET = 10;
        constexpr   int DIGIPOT_BCAST_DP_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_BCAST_DP_WE = 0x200;
        constexpr   int DIGIPOT_BCAST_DP_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_BCAST_DP_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT_BCAST_DP_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT_BCAST_DP_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_BCAST_DP_SCALE = 0xff;
        constexpr   int DIGIPOT_BCAST_DP_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT_BCAST_DP_SCALE_RESET = 0x0;
        // Definitions for PD_RFC::ANA_MUX_BCAST
        constexpr  XDB::REG_ADDR_TYPE ANA_MUX_BCAST = 0xf3;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_BCAST_ANAMUX_C_WE = 0x4000;
        constexpr   int ANA_MUX_BCAST_ANAMUX_C_WE_OFFSET = 14;
        constexpr   int ANA_MUX_BCAST_ANAMUX_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_BCAST_ANAMUX_EN_C = 0x2000;
        constexpr   int ANA_MUX_BCAST_ANAMUX_EN_C_OFFSET = 13;
        constexpr   int ANA_MUX_BCAST_ANAMUX_EN_C_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_BCAST_ANAMUX_A_C = 0x1c00;
        constexpr   int ANA_MUX_BCAST_ANAMUX_A_C_OFFSET = 10;
        constexpr   int ANA_MUX_BCAST_ANAMUX_A_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_BCAST_ANAMUX_B_WE = 0x200;
        constexpr   int ANA_MUX_BCAST_ANAMUX_B_WE_OFFSET = 9;
        constexpr   int ANA_MUX_BCAST_ANAMUX_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_BCAST_ANAMUX_EN_B = 0x100;
        constexpr   int ANA_MUX_BCAST_ANAMUX_EN_B_OFFSET = 8;
        constexpr   int ANA_MUX_BCAST_ANAMUX_EN_B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_BCAST_ANAMUX_A_B = 0xe0;
        constexpr   int ANA_MUX_BCAST_ANAMUX_A_B_OFFSET = 5;
        constexpr   int ANA_MUX_BCAST_ANAMUX_A_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_BCAST_ANAMUX_A_WE = 0x10;
        constexpr   int ANA_MUX_BCAST_ANAMUX_A_WE_OFFSET = 4;
        constexpr   int ANA_MUX_BCAST_ANAMUX_A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_BCAST_ANAMUX_EN_A = 0x8;
        constexpr   int ANA_MUX_BCAST_ANAMUX_EN_A_OFFSET = 3;
        constexpr   int ANA_MUX_BCAST_ANAMUX_EN_A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_BCAST_ANAMUX_A_A = 0x7;
        constexpr   int ANA_MUX_BCAST_ANAMUX_A_A_OFFSET = 0;
        constexpr   int ANA_MUX_BCAST_ANAMUX_A_A_RESET = 0x0;
        // Definitions for PD_RFC::UFM_EXTA_BCAST
        constexpr  XDB::REG_ADDR_TYPE UFM_EXTA_BCAST = 0xf4;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_BCAST_ADDR_WE = 0x40;
        constexpr   int UFM_EXTA_BCAST_ADDR_WE_OFFSET = 6;
        constexpr   int UFM_EXTA_BCAST_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_BCAST_ADDR = 0x3f;
        constexpr   int UFM_EXTA_BCAST_ADDR_OFFSET = 0;
        constexpr   int UFM_EXTA_BCAST_ADDR_RESET = 0x0;
      // End Module PD
      // Begin Module PD
        // Definitions for PD_RFC::TEST_1
        constexpr  XDB::REG_ADDR_TYPE TEST_1 = 0x100;
        constexpr   XDB::REG_MASK_TYPE TEST_1_TEST = 0xffff;
        constexpr   int TEST_1_TEST_OFFSET = 0;
        constexpr   int TEST_1_TEST_RESET = 0x0;
        // Definitions for PD_RFC::REV_RESET_1
        constexpr  XDB::REG_ADDR_TYPE REV_RESET_1 = 0x101;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_1_RESET = 0x8000;
        constexpr   int REV_RESET_1_RESET_OFFSET = 15;
        constexpr   int REV_RESET_1_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_1_UFMCLK_WE = 0x4000;
        constexpr   int REV_RESET_1_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RESET_1_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_1_UFMCLK = 0x2000;
        constexpr   int REV_RESET_1_UFMCLK_OFFSET = 13;
        constexpr   int REV_RESET_1_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_1_MODREV = 0xf00;
        constexpr   int REV_RESET_1_MODREV_OFFSET = 8;
        constexpr   int REV_RESET_1_MODREV_RESET = 0xa;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_1_REV = 0xff;
        constexpr   int REV_RESET_1_REV_OFFSET = 0;
        constexpr   int REV_RESET_1_REV_RESET = 0x0;
        // Definitions for PD_RFC::UFM_SETUP_1
        constexpr  XDB::REG_ADDR_TYPE UFM_SETUP_1 = 0x102;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_1_BUSY = 0x8000;
        constexpr   int UFM_SETUP_1_BUSY_OFFSET = 15;
        constexpr   int UFM_SETUP_1_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_1_DV = 0x4000;
        constexpr   int UFM_SETUP_1_DV_OFFSET = 14;
        constexpr   int UFM_SETUP_1_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_1_RD_REQ = 0x2000;
        constexpr   int UFM_SETUP_1_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SETUP_1_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_1_WR_REQ = 0x1000;
        constexpr   int UFM_SETUP_1_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SETUP_1_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_1_ER_REQ = 0x800;
        constexpr   int UFM_SETUP_1_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SETUP_1_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_1_ADDR_WE = 0x400;
        constexpr   int UFM_SETUP_1_ADDR_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_1_ADDR_ER = 0x200;
        constexpr   int UFM_SETUP_1_ADDR_ER_OFFSET = 9;
        constexpr   int UFM_SETUP_1_ADDR_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_1_ADDR = 0x1ff;
        constexpr   int UFM_SETUP_1_ADDR_OFFSET = 0;
        constexpr   int UFM_SETUP_1_ADDR_RESET = 0x0;
        // Definitions for PD_RFC::UFM_WDAT_1
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_1 = 0x103;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_1_D = 0xffff;
        constexpr   int UFM_WDAT_1_D_OFFSET = 0;
        constexpr   int UFM_WDAT_1_D_RESET = 0x0;
        // Definitions for PD_RFC::UFM_RDAT_1
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_1 = 0x104;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_1_D = 0xffff;
        constexpr   int UFM_RDAT_1_D_OFFSET = 0;
        constexpr   int UFM_RDAT_1_D_RESET = 0x0;
        // Definitions for PD_RFC::ATTEN_1
        constexpr  XDB::REG_ADDR_TYPE ATTEN_1 = 0x105;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_LE = 0x2000;
        constexpr   int ATTEN_1_LE_OFFSET = 13;
        constexpr   int ATTEN_1_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_SEL_WE = 0x1000;
        constexpr   int ATTEN_1_SEL_WE_OFFSET = 12;
        constexpr   int ATTEN_1_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_SEL = 0xf00;
        constexpr   int ATTEN_1_SEL_OFFSET = 8;
        constexpr   int ATTEN_1_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_DAT_WE = 0x80;
        constexpr   int ATTEN_1_DAT_WE_OFFSET = 7;
        constexpr   int ATTEN_1_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_DAT = 0x7f;
        constexpr   int ATTEN_1_DAT_OFFSET = 0;
        constexpr   int ATTEN_1_DAT_RESET = 0x0;
        // Definitions for PD_RFC::PWR_ENA_1_1
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_1_1 = 0x106;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_1_PWR15_WE = 0x200;
        constexpr   int PWR_ENA_1_1_PWR15_WE_OFFSET = 9;
        constexpr   int PWR_ENA_1_1_PWR15_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_1_PWR15 = 0x100;
        constexpr   int PWR_ENA_1_1_PWR15_OFFSET = 8;
        constexpr   int PWR_ENA_1_1_PWR15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_1_PWR14_WE = 0x80;
        constexpr   int PWR_ENA_1_1_PWR14_WE_OFFSET = 7;
        constexpr   int PWR_ENA_1_1_PWR14_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_1_PWR14 = 0x40;
        constexpr   int PWR_ENA_1_1_PWR14_OFFSET = 6;
        constexpr   int PWR_ENA_1_1_PWR14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_1_PWR13_WE = 0x20;
        constexpr   int PWR_ENA_1_1_PWR13_WE_OFFSET = 5;
        constexpr   int PWR_ENA_1_1_PWR13_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_1_PWR13 = 0x10;
        constexpr   int PWR_ENA_1_1_PWR13_OFFSET = 4;
        constexpr   int PWR_ENA_1_1_PWR13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_1_PWR12_WE = 0x8;
        constexpr   int PWR_ENA_1_1_PWR12_WE_OFFSET = 3;
        constexpr   int PWR_ENA_1_1_PWR12_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_1_PWR12 = 0x4;
        constexpr   int PWR_ENA_1_1_PWR12_OFFSET = 2;
        constexpr   int PWR_ENA_1_1_PWR12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_1_PWR11_WE = 0x2;
        constexpr   int PWR_ENA_1_1_PWR11_WE_OFFSET = 1;
        constexpr   int PWR_ENA_1_1_PWR11_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_1_PWR11 = 0x1;
        constexpr   int PWR_ENA_1_1_PWR11_OFFSET = 0;
        constexpr   int PWR_ENA_1_1_PWR11_RESET = 0x0;
        // Definitions for PD_RFC::PWR_ENA_2_1
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_2_1 = 0x107;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_1_PWR10_WE = 0x8000;
        constexpr   int PWR_ENA_2_1_PWR10_WE_OFFSET = 15;
        constexpr   int PWR_ENA_2_1_PWR10_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_1_PWR10 = 0x4000;
        constexpr   int PWR_ENA_2_1_PWR10_OFFSET = 14;
        constexpr   int PWR_ENA_2_1_PWR10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_1_PWR9_WE = 0x2000;
        constexpr   int PWR_ENA_2_1_PWR9_WE_OFFSET = 13;
        constexpr   int PWR_ENA_2_1_PWR9_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_1_PWR9 = 0x1000;
        constexpr   int PWR_ENA_2_1_PWR9_OFFSET = 12;
        constexpr   int PWR_ENA_2_1_PWR9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_1_PWR8_WE = 0x800;
        constexpr   int PWR_ENA_2_1_PWR8_WE_OFFSET = 11;
        constexpr   int PWR_ENA_2_1_PWR8_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_1_PWR8 = 0x400;
        constexpr   int PWR_ENA_2_1_PWR8_OFFSET = 10;
        constexpr   int PWR_ENA_2_1_PWR8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_1_PWR7_WE = 0x200;
        constexpr   int PWR_ENA_2_1_PWR7_WE_OFFSET = 9;
        constexpr   int PWR_ENA_2_1_PWR7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_1_PWR7 = 0x100;
        constexpr   int PWR_ENA_2_1_PWR7_OFFSET = 8;
        constexpr   int PWR_ENA_2_1_PWR7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_1_PWR6_WE = 0x80;
        constexpr   int PWR_ENA_2_1_PWR6_WE_OFFSET = 7;
        constexpr   int PWR_ENA_2_1_PWR6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_1_PWR6 = 0x40;
        constexpr   int PWR_ENA_2_1_PWR6_OFFSET = 6;
        constexpr   int PWR_ENA_2_1_PWR6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_1_PWR5_WE = 0x20;
        constexpr   int PWR_ENA_2_1_PWR5_WE_OFFSET = 5;
        constexpr   int PWR_ENA_2_1_PWR5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_1_PWR5 = 0x10;
        constexpr   int PWR_ENA_2_1_PWR5_OFFSET = 4;
        constexpr   int PWR_ENA_2_1_PWR5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_1_PWR4_WE = 0x8;
        constexpr   int PWR_ENA_2_1_PWR4_WE_OFFSET = 3;
        constexpr   int PWR_ENA_2_1_PWR4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_1_PWR4 = 0x4;
        constexpr   int PWR_ENA_2_1_PWR4_OFFSET = 2;
        constexpr   int PWR_ENA_2_1_PWR4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_1_PWR3_WE = 0x2;
        constexpr   int PWR_ENA_2_1_PWR3_WE_OFFSET = 1;
        constexpr   int PWR_ENA_2_1_PWR3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_1_PWR3 = 0x1;
        constexpr   int PWR_ENA_2_1_PWR3_OFFSET = 0;
        constexpr   int PWR_ENA_2_1_PWR3_RESET = 0x0;
        // Definitions for PD_RFC::PWR_ENA_3_1
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_3_1 = 0x108;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_1_PWR2_WE = 0x8;
        constexpr   int PWR_ENA_3_1_PWR2_WE_OFFSET = 3;
        constexpr   int PWR_ENA_3_1_PWR2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_1_PWR2 = 0x4;
        constexpr   int PWR_ENA_3_1_PWR2_OFFSET = 2;
        constexpr   int PWR_ENA_3_1_PWR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_1_PWR1_WE = 0x2;
        constexpr   int PWR_ENA_3_1_PWR1_WE_OFFSET = 1;
        constexpr   int PWR_ENA_3_1_PWR1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_1_PWR1 = 0x1;
        constexpr   int PWR_ENA_3_1_PWR1_OFFSET = 0;
        constexpr   int PWR_ENA_3_1_PWR1_RESET = 0x0;
        // Definitions for PD_RFC::ADC_CONF_1
        constexpr  XDB::REG_ADDR_TYPE ADC_CONF_1 = 0x109;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_1_CONFIG_UPDATE = 0x2000;
        constexpr   int ADC_CONF_1_CONFIG_UPDATE_OFFSET = 13;
        constexpr   int ADC_CONF_1_CONFIG_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_1_CHAN_CONFIG = 0x1c00;
        constexpr   int ADC_CONF_1_CHAN_CONFIG_OFFSET = 10;
        constexpr   int ADC_CONF_1_CHAN_CONFIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_1_CHAN_SEL = 0x380;
        constexpr   int ADC_CONF_1_CHAN_SEL_OFFSET = 7;
        constexpr   int ADC_CONF_1_CHAN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_1_BANDWIDTH = 0x40;
        constexpr   int ADC_CONF_1_BANDWIDTH_OFFSET = 6;
        constexpr   int ADC_CONF_1_BANDWIDTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_1_REF_BUF_SEL = 0x38;
        constexpr   int ADC_CONF_1_REF_BUF_SEL_OFFSET = 3;
        constexpr   int ADC_CONF_1_REF_BUF_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_1_SEQUENCER = 0x6;
        constexpr   int ADC_CONF_1_SEQUENCER_OFFSET = 1;
        constexpr   int ADC_CONF_1_SEQUENCER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_1_READ_CONFIG = 0x1;
        constexpr   int ADC_CONF_1_READ_CONFIG_OFFSET = 0;
        constexpr   int ADC_CONF_1_READ_CONFIG_RESET = 0x0;
        // Definitions for PD_RFC::ADC_DAT_1
        constexpr  XDB::REG_ADDR_TYPE ADC_DAT_1 = 0x10a;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_1_SOFTINIT = 0x8000;
        constexpr   int ADC_DAT_1_SOFTINIT_OFFSET = 15;
        constexpr   int ADC_DAT_1_SOFTINIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_1_DATVAL = 0x4000;
        constexpr   int ADC_DAT_1_DATVAL_OFFSET = 14;
        constexpr   int ADC_DAT_1_DATVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_1_DATA = 0x3fff;
        constexpr   int ADC_DAT_1_DATA_OFFSET = 0;
        constexpr   int ADC_DAT_1_DATA_RESET = 0x0;
        // Definitions for PD_RFC::INVENTORY_1
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_1 = 0x11f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_1_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_1_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_1_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_1_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_1_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_1_EEROM_SDA_RESET = 0x0;
        // Definitions for PD_RFC::SWITCH_A_1
        constexpr  XDB::REG_ADDR_TYPE SWITCH_A_1 = 0x10b;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_1_SW31_WE = 0x800;
        constexpr   int SWITCH_A_1_SW31_WE_OFFSET = 11;
        constexpr   int SWITCH_A_1_SW31_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_1_SW31B = 0x400;
        constexpr   int SWITCH_A_1_SW31B_OFFSET = 10;
        constexpr   int SWITCH_A_1_SW31B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_1_SW31A = 0x200;
        constexpr   int SWITCH_A_1_SW31A_OFFSET = 9;
        constexpr   int SWITCH_A_1_SW31A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_1_SW3_WE = 0x100;
        constexpr   int SWITCH_A_1_SW3_WE_OFFSET = 8;
        constexpr   int SWITCH_A_1_SW3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_1_SW3B = 0x80;
        constexpr   int SWITCH_A_1_SW3B_OFFSET = 7;
        constexpr   int SWITCH_A_1_SW3B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_1_SW3A = 0x40;
        constexpr   int SWITCH_A_1_SW3A_OFFSET = 6;
        constexpr   int SWITCH_A_1_SW3A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_1_SW2_WE = 0x20;
        constexpr   int SWITCH_A_1_SW2_WE_OFFSET = 5;
        constexpr   int SWITCH_A_1_SW2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_1_SW2B = 0x10;
        constexpr   int SWITCH_A_1_SW2B_OFFSET = 4;
        constexpr   int SWITCH_A_1_SW2B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_1_SW2A = 0x8;
        constexpr   int SWITCH_A_1_SW2A_OFFSET = 3;
        constexpr   int SWITCH_A_1_SW2A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_1_SW1_WE = 0x4;
        constexpr   int SWITCH_A_1_SW1_WE_OFFSET = 2;
        constexpr   int SWITCH_A_1_SW1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_1_SW1B = 0x2;
        constexpr   int SWITCH_A_1_SW1B_OFFSET = 1;
        constexpr   int SWITCH_A_1_SW1B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_1_SW1A = 0x1;
        constexpr   int SWITCH_A_1_SW1A_OFFSET = 0;
        constexpr   int SWITCH_A_1_SW1A_RESET = 0x0;
        // Definitions for PD_RFC::SWITCH_B_1
        constexpr  XDB::REG_ADDR_TYPE SWITCH_B_1 = 0x10c;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW32_WE = 0x800;
        constexpr   int SWITCH_B_1_SW32_WE_OFFSET = 11;
        constexpr   int SWITCH_B_1_SW32_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW32B = 0x400;
        constexpr   int SWITCH_B_1_SW32B_OFFSET = 10;
        constexpr   int SWITCH_B_1_SW32B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW32A = 0x200;
        constexpr   int SWITCH_B_1_SW32A_OFFSET = 9;
        constexpr   int SWITCH_B_1_SW32A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW7_WE = 0x100;
        constexpr   int SWITCH_B_1_SW7_WE_OFFSET = 8;
        constexpr   int SWITCH_B_1_SW7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW7B = 0x80;
        constexpr   int SWITCH_B_1_SW7B_OFFSET = 7;
        constexpr   int SWITCH_B_1_SW7B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW7A = 0x40;
        constexpr   int SWITCH_B_1_SW7A_OFFSET = 6;
        constexpr   int SWITCH_B_1_SW7A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW6_WE = 0x20;
        constexpr   int SWITCH_B_1_SW6_WE_OFFSET = 5;
        constexpr   int SWITCH_B_1_SW6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW6B = 0x10;
        constexpr   int SWITCH_B_1_SW6B_OFFSET = 4;
        constexpr   int SWITCH_B_1_SW6B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW6A = 0x8;
        constexpr   int SWITCH_B_1_SW6A_OFFSET = 3;
        constexpr   int SWITCH_B_1_SW6A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW5_WE = 0x4;
        constexpr   int SWITCH_B_1_SW5_WE_OFFSET = 2;
        constexpr   int SWITCH_B_1_SW5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW5B = 0x2;
        constexpr   int SWITCH_B_1_SW5B_OFFSET = 1;
        constexpr   int SWITCH_B_1_SW5B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW5A = 0x1;
        constexpr   int SWITCH_B_1_SW5A_OFFSET = 0;
        constexpr   int SWITCH_B_1_SW5A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_C_1
        constexpr  XDB::REG_ADDR_TYPE SWITCH_C_1 = 0x10d;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW33_WE = 0x800;
        constexpr   int SWITCH_C_1_SW33_WE_OFFSET = 11;
        constexpr   int SWITCH_C_1_SW33_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW33B = 0x400;
        constexpr   int SWITCH_C_1_SW33B_OFFSET = 10;
        constexpr   int SWITCH_C_1_SW33B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW33A = 0x200;
        constexpr   int SWITCH_C_1_SW33A_OFFSET = 9;
        constexpr   int SWITCH_C_1_SW33A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW11_WE = 0x100;
        constexpr   int SWITCH_C_1_SW11_WE_OFFSET = 8;
        constexpr   int SWITCH_C_1_SW11_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW11B = 0x80;
        constexpr   int SWITCH_C_1_SW11B_OFFSET = 7;
        constexpr   int SWITCH_C_1_SW11B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW11A = 0x40;
        constexpr   int SWITCH_C_1_SW11A_OFFSET = 6;
        constexpr   int SWITCH_C_1_SW11A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW10_WE = 0x20;
        constexpr   int SWITCH_C_1_SW10_WE_OFFSET = 5;
        constexpr   int SWITCH_C_1_SW10_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW10B = 0x10;
        constexpr   int SWITCH_C_1_SW10B_OFFSET = 4;
        constexpr   int SWITCH_C_1_SW10B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW10A = 0x8;
        constexpr   int SWITCH_C_1_SW10A_OFFSET = 3;
        constexpr   int SWITCH_C_1_SW10A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW9_WE = 0x4;
        constexpr   int SWITCH_C_1_SW9_WE_OFFSET = 2;
        constexpr   int SWITCH_C_1_SW9_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW9B = 0x2;
        constexpr   int SWITCH_C_1_SW9B_OFFSET = 1;
        constexpr   int SWITCH_C_1_SW9B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW9A = 0x1;
        constexpr   int SWITCH_C_1_SW9A_OFFSET = 0;
        constexpr   int SWITCH_C_1_SW9A_RESET = 0x0;
        // Definitions for PD_RFC::SWITCH_D_1
        constexpr  XDB::REG_ADDR_TYPE SWITCH_D_1 = 0x10e;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_1_SW34_WE = 0x800;
        constexpr   int SWITCH_D_1_SW34_WE_OFFSET = 11;
        constexpr   int SWITCH_D_1_SW34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_1_SW34B = 0x400;
        constexpr   int SWITCH_D_1_SW34B_OFFSET = 10;
        constexpr   int SWITCH_D_1_SW34B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_1_SW34A = 0x200;
        constexpr   int SWITCH_D_1_SW34A_OFFSET = 9;
        constexpr   int SWITCH_D_1_SW34A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_1_SW15_WE = 0x100;
        constexpr   int SWITCH_D_1_SW15_WE_OFFSET = 8;
        constexpr   int SWITCH_D_1_SW15_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_1_SW15B = 0x80;
        constexpr   int SWITCH_D_1_SW15B_OFFSET = 7;
        constexpr   int SWITCH_D_1_SW15B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_1_SW15A = 0x40;
        constexpr   int SWITCH_D_1_SW15A_OFFSET = 6;
        constexpr   int SWITCH_D_1_SW15A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_1_SW14_WE = 0x20;
        constexpr   int SWITCH_D_1_SW14_WE_OFFSET = 5;
        constexpr   int SWITCH_D_1_SW14_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_1_SW14B = 0x10;
        constexpr   int SWITCH_D_1_SW14B_OFFSET = 4;
        constexpr   int SWITCH_D_1_SW14B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_1_SW14A = 0x8;
        constexpr   int SWITCH_D_1_SW14A_OFFSET = 3;
        constexpr   int SWITCH_D_1_SW14A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_1_SW13_WE = 0x4;
        constexpr   int SWITCH_D_1_SW13_WE_OFFSET = 2;
        constexpr   int SWITCH_D_1_SW13_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_1_SW13B = 0x2;
        constexpr   int SWITCH_D_1_SW13B_OFFSET = 1;
        constexpr   int SWITCH_D_1_SW13B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_1_SW13A = 0x1;
        constexpr   int SWITCH_D_1_SW13A_OFFSET = 0;
        constexpr   int SWITCH_D_1_SW13A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_E_1
        constexpr  XDB::REG_ADDR_TYPE SWITCH_E_1 = 0x10f;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_CHAN2_WE = 0x2000;
        constexpr   int SWITCH_E_1_CHAN2_WE_OFFSET = 13;
        constexpr   int SWITCH_E_1_CHAN2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW26B = 0x1000;
        constexpr   int SWITCH_E_1_SW26B_OFFSET = 12;
        constexpr   int SWITCH_E_1_SW26B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW26A = 0x800;
        constexpr   int SWITCH_E_1_SW26A_OFFSET = 11;
        constexpr   int SWITCH_E_1_SW26A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW25B = 0x400;
        constexpr   int SWITCH_E_1_SW25B_OFFSET = 10;
        constexpr   int SWITCH_E_1_SW25B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW25A = 0x200;
        constexpr   int SWITCH_E_1_SW25A_OFFSET = 9;
        constexpr   int SWITCH_E_1_SW25A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW8B = 0x100;
        constexpr   int SWITCH_E_1_SW8B_OFFSET = 8;
        constexpr   int SWITCH_E_1_SW8B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW8A = 0x80;
        constexpr   int SWITCH_E_1_SW8A_OFFSET = 7;
        constexpr   int SWITCH_E_1_SW8A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_CHAN1_WE = 0x40;
        constexpr   int SWITCH_E_1_CHAN1_WE_OFFSET = 6;
        constexpr   int SWITCH_E_1_CHAN1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW24B = 0x20;
        constexpr   int SWITCH_E_1_SW24B_OFFSET = 5;
        constexpr   int SWITCH_E_1_SW24B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW24A = 0x10;
        constexpr   int SWITCH_E_1_SW24A_OFFSET = 4;
        constexpr   int SWITCH_E_1_SW24A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW23B = 0x8;
        constexpr   int SWITCH_E_1_SW23B_OFFSET = 3;
        constexpr   int SWITCH_E_1_SW23B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW23A = 0x4;
        constexpr   int SWITCH_E_1_SW23A_OFFSET = 2;
        constexpr   int SWITCH_E_1_SW23A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW4B = 0x2;
        constexpr   int SWITCH_E_1_SW4B_OFFSET = 1;
        constexpr   int SWITCH_E_1_SW4B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW4A = 0x1;
        constexpr   int SWITCH_E_1_SW4A_OFFSET = 0;
        constexpr   int SWITCH_E_1_SW4A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_F_1
        constexpr  XDB::REG_ADDR_TYPE SWITCH_F_1 = 0x110;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_CHAN4_WE = 0x2000;
        constexpr   int SWITCH_F_1_CHAN4_WE_OFFSET = 13;
        constexpr   int SWITCH_F_1_CHAN4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SW30B = 0x1000;
        constexpr   int SWITCH_F_1_SW30B_OFFSET = 12;
        constexpr   int SWITCH_F_1_SW30B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SW30A = 0x800;
        constexpr   int SWITCH_F_1_SW30A_OFFSET = 11;
        constexpr   int SWITCH_F_1_SW30A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SW29B = 0x400;
        constexpr   int SWITCH_F_1_SW29B_OFFSET = 10;
        constexpr   int SWITCH_F_1_SW29B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SW29A = 0x200;
        constexpr   int SWITCH_F_1_SW29A_OFFSET = 9;
        constexpr   int SWITCH_F_1_SW29A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SW16B = 0x100;
        constexpr   int SWITCH_F_1_SW16B_OFFSET = 8;
        constexpr   int SWITCH_F_1_SW16B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SW16A = 0x80;
        constexpr   int SWITCH_F_1_SW16A_OFFSET = 7;
        constexpr   int SWITCH_F_1_SW16A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_CHAN3_WE = 0x40;
        constexpr   int SWITCH_F_1_CHAN3_WE_OFFSET = 6;
        constexpr   int SWITCH_F_1_CHAN3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SW28B = 0x20;
        constexpr   int SWITCH_F_1_SW28B_OFFSET = 5;
        constexpr   int SWITCH_F_1_SW28B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SW28A = 0x10;
        constexpr   int SWITCH_F_1_SW28A_OFFSET = 4;
        constexpr   int SWITCH_F_1_SW28A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SW27B = 0x8;
        constexpr   int SWITCH_F_1_SW27B_OFFSET = 3;
        constexpr   int SWITCH_F_1_SW27B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SW27A = 0x4;
        constexpr   int SWITCH_F_1_SW27A_OFFSET = 2;
        constexpr   int SWITCH_F_1_SW27A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SW12B = 0x2;
        constexpr   int SWITCH_F_1_SW12B_OFFSET = 1;
        constexpr   int SWITCH_F_1_SW12B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SW12A = 0x1;
        constexpr   int SWITCH_F_1_SW12A_OFFSET = 0;
        constexpr   int SWITCH_F_1_SW12A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_G_1
        constexpr  XDB::REG_ADDR_TYPE SWITCH_G_1 = 0x111;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_1_MEASMUX_WE = 0x2000;
        constexpr   int SWITCH_G_1_MEASMUX_WE_OFFSET = 13;
        constexpr   int SWITCH_G_1_MEASMUX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_1_SW22B = 0x1000;
        constexpr   int SWITCH_G_1_SW22B_OFFSET = 12;
        constexpr   int SWITCH_G_1_SW22B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_1_SW22A = 0x800;
        constexpr   int SWITCH_G_1_SW22A_OFFSET = 11;
        constexpr   int SWITCH_G_1_SW22A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_1_SW21B = 0x400;
        constexpr   int SWITCH_G_1_SW21B_OFFSET = 10;
        constexpr   int SWITCH_G_1_SW21B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_1_SW21A = 0x200;
        constexpr   int SWITCH_G_1_SW21A_OFFSET = 9;
        constexpr   int SWITCH_G_1_SW21A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_1_SW20B = 0x100;
        constexpr   int SWITCH_G_1_SW20B_OFFSET = 8;
        constexpr   int SWITCH_G_1_SW20B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_1_SW20A = 0x80;
        constexpr   int SWITCH_G_1_SW20A_OFFSET = 7;
        constexpr   int SWITCH_G_1_SW20A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_1_SRCMUX_WE = 0x40;
        constexpr   int SWITCH_G_1_SRCMUX_WE_OFFSET = 6;
        constexpr   int SWITCH_G_1_SRCMUX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_1_SW19B = 0x20;
        constexpr   int SWITCH_G_1_SW19B_OFFSET = 5;
        constexpr   int SWITCH_G_1_SW19B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_1_SW19A = 0x10;
        constexpr   int SWITCH_G_1_SW19A_OFFSET = 4;
        constexpr   int SWITCH_G_1_SW19A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_1_SW18B = 0x8;
        constexpr   int SWITCH_G_1_SW18B_OFFSET = 3;
        constexpr   int SWITCH_G_1_SW18B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_1_SW18A = 0x4;
        constexpr   int SWITCH_G_1_SW18A_OFFSET = 2;
        constexpr   int SWITCH_G_1_SW18A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_1_SW17B = 0x2;
        constexpr   int SWITCH_G_1_SW17B_OFFSET = 1;
        constexpr   int SWITCH_G_1_SW17B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_1_SW17A = 0x1;
        constexpr   int SWITCH_G_1_SW17A_OFFSET = 0;
        constexpr   int SWITCH_G_1_SW17A_RESET = 0x0;
        // Definitions for PD_RFC::DIGIPOT_1
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT_1 = 0x112;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_1_P_WE = 0x4000;
        constexpr   int DIGIPOT_1_P_WE_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_1_DP_P = 0x3800;
        constexpr   int DIGIPOT_1_DP_P_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_1_DP_RDACBIT = 0x400;
        constexpr   int DIGIPOT_1_DP_RDACBIT_OFFSET = 10;
        constexpr   int DIGIPOT_1_DP_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_1_DP_WE = 0x200;
        constexpr   int DIGIPOT_1_DP_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_1_DP_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT_1_DP_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT_1_DP_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_1_DP_SCALE = 0xff;
        constexpr   int DIGIPOT_1_DP_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT_1_DP_SCALE_RESET = 0x0;
        // Definitions for PD_RFC::ANA_MUX_1
        constexpr  XDB::REG_ADDR_TYPE ANA_MUX_1 = 0x113;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_1_ANAMUX_C_WE = 0x4000;
        constexpr   int ANA_MUX_1_ANAMUX_C_WE_OFFSET = 14;
        constexpr   int ANA_MUX_1_ANAMUX_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_1_ANAMUX_EN_C = 0x2000;
        constexpr   int ANA_MUX_1_ANAMUX_EN_C_OFFSET = 13;
        constexpr   int ANA_MUX_1_ANAMUX_EN_C_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_1_ANAMUX_A_C = 0x1c00;
        constexpr   int ANA_MUX_1_ANAMUX_A_C_OFFSET = 10;
        constexpr   int ANA_MUX_1_ANAMUX_A_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_1_ANAMUX_B_WE = 0x200;
        constexpr   int ANA_MUX_1_ANAMUX_B_WE_OFFSET = 9;
        constexpr   int ANA_MUX_1_ANAMUX_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_1_ANAMUX_EN_B = 0x100;
        constexpr   int ANA_MUX_1_ANAMUX_EN_B_OFFSET = 8;
        constexpr   int ANA_MUX_1_ANAMUX_EN_B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_1_ANAMUX_A_B = 0xe0;
        constexpr   int ANA_MUX_1_ANAMUX_A_B_OFFSET = 5;
        constexpr   int ANA_MUX_1_ANAMUX_A_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_1_ANAMUX_A_WE = 0x10;
        constexpr   int ANA_MUX_1_ANAMUX_A_WE_OFFSET = 4;
        constexpr   int ANA_MUX_1_ANAMUX_A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_1_ANAMUX_EN_A = 0x8;
        constexpr   int ANA_MUX_1_ANAMUX_EN_A_OFFSET = 3;
        constexpr   int ANA_MUX_1_ANAMUX_EN_A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_1_ANAMUX_A_A = 0x7;
        constexpr   int ANA_MUX_1_ANAMUX_A_A_OFFSET = 0;
        constexpr   int ANA_MUX_1_ANAMUX_A_A_RESET = 0x0;
        // Definitions for PD_RFC::UFM_EXTA_1
        constexpr  XDB::REG_ADDR_TYPE UFM_EXTA_1 = 0x114;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_1_ADDR_WE = 0x40;
        constexpr   int UFM_EXTA_1_ADDR_WE_OFFSET = 6;
        constexpr   int UFM_EXTA_1_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_1_ADDR = 0x3f;
        constexpr   int UFM_EXTA_1_ADDR_OFFSET = 0;
        constexpr   int UFM_EXTA_1_ADDR_RESET = 0x0;
      // End Module PD
      // Begin Module PD
        // Definitions for PD_RFC::TEST_2
        constexpr  XDB::REG_ADDR_TYPE TEST_2 = 0x120;
        constexpr   XDB::REG_MASK_TYPE TEST_2_TEST = 0xffff;
        constexpr   int TEST_2_TEST_OFFSET = 0;
        constexpr   int TEST_2_TEST_RESET = 0x0;
        // Definitions for PD_RFC::REV_RESET_2
        constexpr  XDB::REG_ADDR_TYPE REV_RESET_2 = 0x121;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_2_RESET = 0x8000;
        constexpr   int REV_RESET_2_RESET_OFFSET = 15;
        constexpr   int REV_RESET_2_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_2_UFMCLK_WE = 0x4000;
        constexpr   int REV_RESET_2_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RESET_2_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_2_UFMCLK = 0x2000;
        constexpr   int REV_RESET_2_UFMCLK_OFFSET = 13;
        constexpr   int REV_RESET_2_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_2_MODREV = 0xf00;
        constexpr   int REV_RESET_2_MODREV_OFFSET = 8;
        constexpr   int REV_RESET_2_MODREV_RESET = 0xa;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_2_REV = 0xff;
        constexpr   int REV_RESET_2_REV_OFFSET = 0;
        constexpr   int REV_RESET_2_REV_RESET = 0x0;
        // Definitions for PD_RFC::UFM_SETUP_2
        constexpr  XDB::REG_ADDR_TYPE UFM_SETUP_2 = 0x122;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_2_BUSY = 0x8000;
        constexpr   int UFM_SETUP_2_BUSY_OFFSET = 15;
        constexpr   int UFM_SETUP_2_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_2_DV = 0x4000;
        constexpr   int UFM_SETUP_2_DV_OFFSET = 14;
        constexpr   int UFM_SETUP_2_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_2_RD_REQ = 0x2000;
        constexpr   int UFM_SETUP_2_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SETUP_2_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_2_WR_REQ = 0x1000;
        constexpr   int UFM_SETUP_2_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SETUP_2_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_2_ER_REQ = 0x800;
        constexpr   int UFM_SETUP_2_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SETUP_2_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_2_ADDR_WE = 0x400;
        constexpr   int UFM_SETUP_2_ADDR_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_2_ADDR_ER = 0x200;
        constexpr   int UFM_SETUP_2_ADDR_ER_OFFSET = 9;
        constexpr   int UFM_SETUP_2_ADDR_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_2_ADDR = 0x1ff;
        constexpr   int UFM_SETUP_2_ADDR_OFFSET = 0;
        constexpr   int UFM_SETUP_2_ADDR_RESET = 0x0;
        // Definitions for PD_RFC::UFM_WDAT_2
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_2 = 0x123;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_2_D = 0xffff;
        constexpr   int UFM_WDAT_2_D_OFFSET = 0;
        constexpr   int UFM_WDAT_2_D_RESET = 0x0;
        // Definitions for PD_RFC::UFM_RDAT_2
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_2 = 0x124;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_2_D = 0xffff;
        constexpr   int UFM_RDAT_2_D_OFFSET = 0;
        constexpr   int UFM_RDAT_2_D_RESET = 0x0;
        // Definitions for PD_RFC::ATTEN_2
        constexpr  XDB::REG_ADDR_TYPE ATTEN_2 = 0x125;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_LE = 0x2000;
        constexpr   int ATTEN_2_LE_OFFSET = 13;
        constexpr   int ATTEN_2_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_SEL_WE = 0x1000;
        constexpr   int ATTEN_2_SEL_WE_OFFSET = 12;
        constexpr   int ATTEN_2_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_SEL = 0xf00;
        constexpr   int ATTEN_2_SEL_OFFSET = 8;
        constexpr   int ATTEN_2_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_DAT_WE = 0x80;
        constexpr   int ATTEN_2_DAT_WE_OFFSET = 7;
        constexpr   int ATTEN_2_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_DAT = 0x7f;
        constexpr   int ATTEN_2_DAT_OFFSET = 0;
        constexpr   int ATTEN_2_DAT_RESET = 0x0;
        // Definitions for PD_RFC::PWR_ENA_1_2
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_1_2 = 0x126;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_2_PWR15_WE = 0x200;
        constexpr   int PWR_ENA_1_2_PWR15_WE_OFFSET = 9;
        constexpr   int PWR_ENA_1_2_PWR15_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_2_PWR15 = 0x100;
        constexpr   int PWR_ENA_1_2_PWR15_OFFSET = 8;
        constexpr   int PWR_ENA_1_2_PWR15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_2_PWR14_WE = 0x80;
        constexpr   int PWR_ENA_1_2_PWR14_WE_OFFSET = 7;
        constexpr   int PWR_ENA_1_2_PWR14_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_2_PWR14 = 0x40;
        constexpr   int PWR_ENA_1_2_PWR14_OFFSET = 6;
        constexpr   int PWR_ENA_1_2_PWR14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_2_PWR13_WE = 0x20;
        constexpr   int PWR_ENA_1_2_PWR13_WE_OFFSET = 5;
        constexpr   int PWR_ENA_1_2_PWR13_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_2_PWR13 = 0x10;
        constexpr   int PWR_ENA_1_2_PWR13_OFFSET = 4;
        constexpr   int PWR_ENA_1_2_PWR13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_2_PWR12_WE = 0x8;
        constexpr   int PWR_ENA_1_2_PWR12_WE_OFFSET = 3;
        constexpr   int PWR_ENA_1_2_PWR12_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_2_PWR12 = 0x4;
        constexpr   int PWR_ENA_1_2_PWR12_OFFSET = 2;
        constexpr   int PWR_ENA_1_2_PWR12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_2_PWR11_WE = 0x2;
        constexpr   int PWR_ENA_1_2_PWR11_WE_OFFSET = 1;
        constexpr   int PWR_ENA_1_2_PWR11_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_2_PWR11 = 0x1;
        constexpr   int PWR_ENA_1_2_PWR11_OFFSET = 0;
        constexpr   int PWR_ENA_1_2_PWR11_RESET = 0x0;
        // Definitions for PD_RFC::PWR_ENA_2_2
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_2_2 = 0x127;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_2_PWR10_WE = 0x8000;
        constexpr   int PWR_ENA_2_2_PWR10_WE_OFFSET = 15;
        constexpr   int PWR_ENA_2_2_PWR10_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_2_PWR10 = 0x4000;
        constexpr   int PWR_ENA_2_2_PWR10_OFFSET = 14;
        constexpr   int PWR_ENA_2_2_PWR10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_2_PWR9_WE = 0x2000;
        constexpr   int PWR_ENA_2_2_PWR9_WE_OFFSET = 13;
        constexpr   int PWR_ENA_2_2_PWR9_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_2_PWR9 = 0x1000;
        constexpr   int PWR_ENA_2_2_PWR9_OFFSET = 12;
        constexpr   int PWR_ENA_2_2_PWR9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_2_PWR8_WE = 0x800;
        constexpr   int PWR_ENA_2_2_PWR8_WE_OFFSET = 11;
        constexpr   int PWR_ENA_2_2_PWR8_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_2_PWR8 = 0x400;
        constexpr   int PWR_ENA_2_2_PWR8_OFFSET = 10;
        constexpr   int PWR_ENA_2_2_PWR8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_2_PWR7_WE = 0x200;
        constexpr   int PWR_ENA_2_2_PWR7_WE_OFFSET = 9;
        constexpr   int PWR_ENA_2_2_PWR7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_2_PWR7 = 0x100;
        constexpr   int PWR_ENA_2_2_PWR7_OFFSET = 8;
        constexpr   int PWR_ENA_2_2_PWR7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_2_PWR6_WE = 0x80;
        constexpr   int PWR_ENA_2_2_PWR6_WE_OFFSET = 7;
        constexpr   int PWR_ENA_2_2_PWR6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_2_PWR6 = 0x40;
        constexpr   int PWR_ENA_2_2_PWR6_OFFSET = 6;
        constexpr   int PWR_ENA_2_2_PWR6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_2_PWR5_WE = 0x20;
        constexpr   int PWR_ENA_2_2_PWR5_WE_OFFSET = 5;
        constexpr   int PWR_ENA_2_2_PWR5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_2_PWR5 = 0x10;
        constexpr   int PWR_ENA_2_2_PWR5_OFFSET = 4;
        constexpr   int PWR_ENA_2_2_PWR5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_2_PWR4_WE = 0x8;
        constexpr   int PWR_ENA_2_2_PWR4_WE_OFFSET = 3;
        constexpr   int PWR_ENA_2_2_PWR4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_2_PWR4 = 0x4;
        constexpr   int PWR_ENA_2_2_PWR4_OFFSET = 2;
        constexpr   int PWR_ENA_2_2_PWR4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_2_PWR3_WE = 0x2;
        constexpr   int PWR_ENA_2_2_PWR3_WE_OFFSET = 1;
        constexpr   int PWR_ENA_2_2_PWR3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_2_PWR3 = 0x1;
        constexpr   int PWR_ENA_2_2_PWR3_OFFSET = 0;
        constexpr   int PWR_ENA_2_2_PWR3_RESET = 0x0;
        // Definitions for PD_RFC::PWR_ENA_3_2
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_3_2 = 0x128;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_2_PWR2_WE = 0x8;
        constexpr   int PWR_ENA_3_2_PWR2_WE_OFFSET = 3;
        constexpr   int PWR_ENA_3_2_PWR2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_2_PWR2 = 0x4;
        constexpr   int PWR_ENA_3_2_PWR2_OFFSET = 2;
        constexpr   int PWR_ENA_3_2_PWR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_2_PWR1_WE = 0x2;
        constexpr   int PWR_ENA_3_2_PWR1_WE_OFFSET = 1;
        constexpr   int PWR_ENA_3_2_PWR1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_2_PWR1 = 0x1;
        constexpr   int PWR_ENA_3_2_PWR1_OFFSET = 0;
        constexpr   int PWR_ENA_3_2_PWR1_RESET = 0x0;
        // Definitions for PD_RFC::ADC_CONF_2
        constexpr  XDB::REG_ADDR_TYPE ADC_CONF_2 = 0x129;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_2_CONFIG_UPDATE = 0x2000;
        constexpr   int ADC_CONF_2_CONFIG_UPDATE_OFFSET = 13;
        constexpr   int ADC_CONF_2_CONFIG_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_2_CHAN_CONFIG = 0x1c00;
        constexpr   int ADC_CONF_2_CHAN_CONFIG_OFFSET = 10;
        constexpr   int ADC_CONF_2_CHAN_CONFIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_2_CHAN_SEL = 0x380;
        constexpr   int ADC_CONF_2_CHAN_SEL_OFFSET = 7;
        constexpr   int ADC_CONF_2_CHAN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_2_BANDWIDTH = 0x40;
        constexpr   int ADC_CONF_2_BANDWIDTH_OFFSET = 6;
        constexpr   int ADC_CONF_2_BANDWIDTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_2_REF_BUF_SEL = 0x38;
        constexpr   int ADC_CONF_2_REF_BUF_SEL_OFFSET = 3;
        constexpr   int ADC_CONF_2_REF_BUF_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_2_SEQUENCER = 0x6;
        constexpr   int ADC_CONF_2_SEQUENCER_OFFSET = 1;
        constexpr   int ADC_CONF_2_SEQUENCER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_2_READ_CONFIG = 0x1;
        constexpr   int ADC_CONF_2_READ_CONFIG_OFFSET = 0;
        constexpr   int ADC_CONF_2_READ_CONFIG_RESET = 0x0;
        // Definitions for PD_RFC::ADC_DAT_2
        constexpr  XDB::REG_ADDR_TYPE ADC_DAT_2 = 0x12a;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_2_SOFTINIT = 0x8000;
        constexpr   int ADC_DAT_2_SOFTINIT_OFFSET = 15;
        constexpr   int ADC_DAT_2_SOFTINIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_2_DATVAL = 0x4000;
        constexpr   int ADC_DAT_2_DATVAL_OFFSET = 14;
        constexpr   int ADC_DAT_2_DATVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_2_DATA = 0x3fff;
        constexpr   int ADC_DAT_2_DATA_OFFSET = 0;
        constexpr   int ADC_DAT_2_DATA_RESET = 0x0;
        // Definitions for PD_RFC::INVENTORY_2
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_2 = 0x13f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_2_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_2_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_2_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_2_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_2_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_2_EEROM_SDA_RESET = 0x0;
        // Definitions for PD_RFC::SWITCH_A_2
        constexpr  XDB::REG_ADDR_TYPE SWITCH_A_2 = 0x12b;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_2_SW31_WE = 0x800;
        constexpr   int SWITCH_A_2_SW31_WE_OFFSET = 11;
        constexpr   int SWITCH_A_2_SW31_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_2_SW31B = 0x400;
        constexpr   int SWITCH_A_2_SW31B_OFFSET = 10;
        constexpr   int SWITCH_A_2_SW31B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_2_SW31A = 0x200;
        constexpr   int SWITCH_A_2_SW31A_OFFSET = 9;
        constexpr   int SWITCH_A_2_SW31A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_2_SW3_WE = 0x100;
        constexpr   int SWITCH_A_2_SW3_WE_OFFSET = 8;
        constexpr   int SWITCH_A_2_SW3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_2_SW3B = 0x80;
        constexpr   int SWITCH_A_2_SW3B_OFFSET = 7;
        constexpr   int SWITCH_A_2_SW3B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_2_SW3A = 0x40;
        constexpr   int SWITCH_A_2_SW3A_OFFSET = 6;
        constexpr   int SWITCH_A_2_SW3A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_2_SW2_WE = 0x20;
        constexpr   int SWITCH_A_2_SW2_WE_OFFSET = 5;
        constexpr   int SWITCH_A_2_SW2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_2_SW2B = 0x10;
        constexpr   int SWITCH_A_2_SW2B_OFFSET = 4;
        constexpr   int SWITCH_A_2_SW2B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_2_SW2A = 0x8;
        constexpr   int SWITCH_A_2_SW2A_OFFSET = 3;
        constexpr   int SWITCH_A_2_SW2A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_2_SW1_WE = 0x4;
        constexpr   int SWITCH_A_2_SW1_WE_OFFSET = 2;
        constexpr   int SWITCH_A_2_SW1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_2_SW1B = 0x2;
        constexpr   int SWITCH_A_2_SW1B_OFFSET = 1;
        constexpr   int SWITCH_A_2_SW1B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_2_SW1A = 0x1;
        constexpr   int SWITCH_A_2_SW1A_OFFSET = 0;
        constexpr   int SWITCH_A_2_SW1A_RESET = 0x0;
        // Definitions for PD_RFC::SWITCH_B_2
        constexpr  XDB::REG_ADDR_TYPE SWITCH_B_2 = 0x12c;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW32_WE = 0x800;
        constexpr   int SWITCH_B_2_SW32_WE_OFFSET = 11;
        constexpr   int SWITCH_B_2_SW32_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW32B = 0x400;
        constexpr   int SWITCH_B_2_SW32B_OFFSET = 10;
        constexpr   int SWITCH_B_2_SW32B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW32A = 0x200;
        constexpr   int SWITCH_B_2_SW32A_OFFSET = 9;
        constexpr   int SWITCH_B_2_SW32A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW7_WE = 0x100;
        constexpr   int SWITCH_B_2_SW7_WE_OFFSET = 8;
        constexpr   int SWITCH_B_2_SW7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW7B = 0x80;
        constexpr   int SWITCH_B_2_SW7B_OFFSET = 7;
        constexpr   int SWITCH_B_2_SW7B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW7A = 0x40;
        constexpr   int SWITCH_B_2_SW7A_OFFSET = 6;
        constexpr   int SWITCH_B_2_SW7A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW6_WE = 0x20;
        constexpr   int SWITCH_B_2_SW6_WE_OFFSET = 5;
        constexpr   int SWITCH_B_2_SW6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW6B = 0x10;
        constexpr   int SWITCH_B_2_SW6B_OFFSET = 4;
        constexpr   int SWITCH_B_2_SW6B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW6A = 0x8;
        constexpr   int SWITCH_B_2_SW6A_OFFSET = 3;
        constexpr   int SWITCH_B_2_SW6A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW5_WE = 0x4;
        constexpr   int SWITCH_B_2_SW5_WE_OFFSET = 2;
        constexpr   int SWITCH_B_2_SW5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW5B = 0x2;
        constexpr   int SWITCH_B_2_SW5B_OFFSET = 1;
        constexpr   int SWITCH_B_2_SW5B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW5A = 0x1;
        constexpr   int SWITCH_B_2_SW5A_OFFSET = 0;
        constexpr   int SWITCH_B_2_SW5A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_C_2
        constexpr  XDB::REG_ADDR_TYPE SWITCH_C_2 = 0x12d;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW33_WE = 0x800;
        constexpr   int SWITCH_C_2_SW33_WE_OFFSET = 11;
        constexpr   int SWITCH_C_2_SW33_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW33B = 0x400;
        constexpr   int SWITCH_C_2_SW33B_OFFSET = 10;
        constexpr   int SWITCH_C_2_SW33B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW33A = 0x200;
        constexpr   int SWITCH_C_2_SW33A_OFFSET = 9;
        constexpr   int SWITCH_C_2_SW33A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW11_WE = 0x100;
        constexpr   int SWITCH_C_2_SW11_WE_OFFSET = 8;
        constexpr   int SWITCH_C_2_SW11_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW11B = 0x80;
        constexpr   int SWITCH_C_2_SW11B_OFFSET = 7;
        constexpr   int SWITCH_C_2_SW11B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW11A = 0x40;
        constexpr   int SWITCH_C_2_SW11A_OFFSET = 6;
        constexpr   int SWITCH_C_2_SW11A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW10_WE = 0x20;
        constexpr   int SWITCH_C_2_SW10_WE_OFFSET = 5;
        constexpr   int SWITCH_C_2_SW10_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW10B = 0x10;
        constexpr   int SWITCH_C_2_SW10B_OFFSET = 4;
        constexpr   int SWITCH_C_2_SW10B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW10A = 0x8;
        constexpr   int SWITCH_C_2_SW10A_OFFSET = 3;
        constexpr   int SWITCH_C_2_SW10A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW9_WE = 0x4;
        constexpr   int SWITCH_C_2_SW9_WE_OFFSET = 2;
        constexpr   int SWITCH_C_2_SW9_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW9B = 0x2;
        constexpr   int SWITCH_C_2_SW9B_OFFSET = 1;
        constexpr   int SWITCH_C_2_SW9B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW9A = 0x1;
        constexpr   int SWITCH_C_2_SW9A_OFFSET = 0;
        constexpr   int SWITCH_C_2_SW9A_RESET = 0x0;
        // Definitions for PD_RFC::SWITCH_D_2
        constexpr  XDB::REG_ADDR_TYPE SWITCH_D_2 = 0x12e;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_2_SW34_WE = 0x800;
        constexpr   int SWITCH_D_2_SW34_WE_OFFSET = 11;
        constexpr   int SWITCH_D_2_SW34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_2_SW34B = 0x400;
        constexpr   int SWITCH_D_2_SW34B_OFFSET = 10;
        constexpr   int SWITCH_D_2_SW34B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_2_SW34A = 0x200;
        constexpr   int SWITCH_D_2_SW34A_OFFSET = 9;
        constexpr   int SWITCH_D_2_SW34A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_2_SW15_WE = 0x100;
        constexpr   int SWITCH_D_2_SW15_WE_OFFSET = 8;
        constexpr   int SWITCH_D_2_SW15_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_2_SW15B = 0x80;
        constexpr   int SWITCH_D_2_SW15B_OFFSET = 7;
        constexpr   int SWITCH_D_2_SW15B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_2_SW15A = 0x40;
        constexpr   int SWITCH_D_2_SW15A_OFFSET = 6;
        constexpr   int SWITCH_D_2_SW15A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_2_SW14_WE = 0x20;
        constexpr   int SWITCH_D_2_SW14_WE_OFFSET = 5;
        constexpr   int SWITCH_D_2_SW14_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_2_SW14B = 0x10;
        constexpr   int SWITCH_D_2_SW14B_OFFSET = 4;
        constexpr   int SWITCH_D_2_SW14B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_2_SW14A = 0x8;
        constexpr   int SWITCH_D_2_SW14A_OFFSET = 3;
        constexpr   int SWITCH_D_2_SW14A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_2_SW13_WE = 0x4;
        constexpr   int SWITCH_D_2_SW13_WE_OFFSET = 2;
        constexpr   int SWITCH_D_2_SW13_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_2_SW13B = 0x2;
        constexpr   int SWITCH_D_2_SW13B_OFFSET = 1;
        constexpr   int SWITCH_D_2_SW13B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_2_SW13A = 0x1;
        constexpr   int SWITCH_D_2_SW13A_OFFSET = 0;
        constexpr   int SWITCH_D_2_SW13A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_E_2
        constexpr  XDB::REG_ADDR_TYPE SWITCH_E_2 = 0x12f;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_CHAN2_WE = 0x2000;
        constexpr   int SWITCH_E_2_CHAN2_WE_OFFSET = 13;
        constexpr   int SWITCH_E_2_CHAN2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW26B = 0x1000;
        constexpr   int SWITCH_E_2_SW26B_OFFSET = 12;
        constexpr   int SWITCH_E_2_SW26B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW26A = 0x800;
        constexpr   int SWITCH_E_2_SW26A_OFFSET = 11;
        constexpr   int SWITCH_E_2_SW26A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW25B = 0x400;
        constexpr   int SWITCH_E_2_SW25B_OFFSET = 10;
        constexpr   int SWITCH_E_2_SW25B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW25A = 0x200;
        constexpr   int SWITCH_E_2_SW25A_OFFSET = 9;
        constexpr   int SWITCH_E_2_SW25A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW8B = 0x100;
        constexpr   int SWITCH_E_2_SW8B_OFFSET = 8;
        constexpr   int SWITCH_E_2_SW8B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW8A = 0x80;
        constexpr   int SWITCH_E_2_SW8A_OFFSET = 7;
        constexpr   int SWITCH_E_2_SW8A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_CHAN1_WE = 0x40;
        constexpr   int SWITCH_E_2_CHAN1_WE_OFFSET = 6;
        constexpr   int SWITCH_E_2_CHAN1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW24B = 0x20;
        constexpr   int SWITCH_E_2_SW24B_OFFSET = 5;
        constexpr   int SWITCH_E_2_SW24B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW24A = 0x10;
        constexpr   int SWITCH_E_2_SW24A_OFFSET = 4;
        constexpr   int SWITCH_E_2_SW24A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW23B = 0x8;
        constexpr   int SWITCH_E_2_SW23B_OFFSET = 3;
        constexpr   int SWITCH_E_2_SW23B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW23A = 0x4;
        constexpr   int SWITCH_E_2_SW23A_OFFSET = 2;
        constexpr   int SWITCH_E_2_SW23A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW4B = 0x2;
        constexpr   int SWITCH_E_2_SW4B_OFFSET = 1;
        constexpr   int SWITCH_E_2_SW4B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW4A = 0x1;
        constexpr   int SWITCH_E_2_SW4A_OFFSET = 0;
        constexpr   int SWITCH_E_2_SW4A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_F_2
        constexpr  XDB::REG_ADDR_TYPE SWITCH_F_2 = 0x130;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_CHAN4_WE = 0x2000;
        constexpr   int SWITCH_F_2_CHAN4_WE_OFFSET = 13;
        constexpr   int SWITCH_F_2_CHAN4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SW30B = 0x1000;
        constexpr   int SWITCH_F_2_SW30B_OFFSET = 12;
        constexpr   int SWITCH_F_2_SW30B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SW30A = 0x800;
        constexpr   int SWITCH_F_2_SW30A_OFFSET = 11;
        constexpr   int SWITCH_F_2_SW30A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SW29B = 0x400;
        constexpr   int SWITCH_F_2_SW29B_OFFSET = 10;
        constexpr   int SWITCH_F_2_SW29B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SW29A = 0x200;
        constexpr   int SWITCH_F_2_SW29A_OFFSET = 9;
        constexpr   int SWITCH_F_2_SW29A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SW16B = 0x100;
        constexpr   int SWITCH_F_2_SW16B_OFFSET = 8;
        constexpr   int SWITCH_F_2_SW16B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SW16A = 0x80;
        constexpr   int SWITCH_F_2_SW16A_OFFSET = 7;
        constexpr   int SWITCH_F_2_SW16A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_CHAN3_WE = 0x40;
        constexpr   int SWITCH_F_2_CHAN3_WE_OFFSET = 6;
        constexpr   int SWITCH_F_2_CHAN3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SW28B = 0x20;
        constexpr   int SWITCH_F_2_SW28B_OFFSET = 5;
        constexpr   int SWITCH_F_2_SW28B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SW28A = 0x10;
        constexpr   int SWITCH_F_2_SW28A_OFFSET = 4;
        constexpr   int SWITCH_F_2_SW28A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SW27B = 0x8;
        constexpr   int SWITCH_F_2_SW27B_OFFSET = 3;
        constexpr   int SWITCH_F_2_SW27B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SW27A = 0x4;
        constexpr   int SWITCH_F_2_SW27A_OFFSET = 2;
        constexpr   int SWITCH_F_2_SW27A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SW12B = 0x2;
        constexpr   int SWITCH_F_2_SW12B_OFFSET = 1;
        constexpr   int SWITCH_F_2_SW12B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SW12A = 0x1;
        constexpr   int SWITCH_F_2_SW12A_OFFSET = 0;
        constexpr   int SWITCH_F_2_SW12A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_G_2
        constexpr  XDB::REG_ADDR_TYPE SWITCH_G_2 = 0x131;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_2_MEASMUX_WE = 0x2000;
        constexpr   int SWITCH_G_2_MEASMUX_WE_OFFSET = 13;
        constexpr   int SWITCH_G_2_MEASMUX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_2_SW22B = 0x1000;
        constexpr   int SWITCH_G_2_SW22B_OFFSET = 12;
        constexpr   int SWITCH_G_2_SW22B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_2_SW22A = 0x800;
        constexpr   int SWITCH_G_2_SW22A_OFFSET = 11;
        constexpr   int SWITCH_G_2_SW22A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_2_SW21B = 0x400;
        constexpr   int SWITCH_G_2_SW21B_OFFSET = 10;
        constexpr   int SWITCH_G_2_SW21B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_2_SW21A = 0x200;
        constexpr   int SWITCH_G_2_SW21A_OFFSET = 9;
        constexpr   int SWITCH_G_2_SW21A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_2_SW20B = 0x100;
        constexpr   int SWITCH_G_2_SW20B_OFFSET = 8;
        constexpr   int SWITCH_G_2_SW20B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_2_SW20A = 0x80;
        constexpr   int SWITCH_G_2_SW20A_OFFSET = 7;
        constexpr   int SWITCH_G_2_SW20A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_2_SRCMUX_WE = 0x40;
        constexpr   int SWITCH_G_2_SRCMUX_WE_OFFSET = 6;
        constexpr   int SWITCH_G_2_SRCMUX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_2_SW19B = 0x20;
        constexpr   int SWITCH_G_2_SW19B_OFFSET = 5;
        constexpr   int SWITCH_G_2_SW19B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_2_SW19A = 0x10;
        constexpr   int SWITCH_G_2_SW19A_OFFSET = 4;
        constexpr   int SWITCH_G_2_SW19A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_2_SW18B = 0x8;
        constexpr   int SWITCH_G_2_SW18B_OFFSET = 3;
        constexpr   int SWITCH_G_2_SW18B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_2_SW18A = 0x4;
        constexpr   int SWITCH_G_2_SW18A_OFFSET = 2;
        constexpr   int SWITCH_G_2_SW18A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_2_SW17B = 0x2;
        constexpr   int SWITCH_G_2_SW17B_OFFSET = 1;
        constexpr   int SWITCH_G_2_SW17B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_2_SW17A = 0x1;
        constexpr   int SWITCH_G_2_SW17A_OFFSET = 0;
        constexpr   int SWITCH_G_2_SW17A_RESET = 0x0;
        // Definitions for PD_RFC::DIGIPOT_2
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT_2 = 0x132;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_2_P_WE = 0x4000;
        constexpr   int DIGIPOT_2_P_WE_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_2_DP_P = 0x3800;
        constexpr   int DIGIPOT_2_DP_P_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_2_DP_RDACBIT = 0x400;
        constexpr   int DIGIPOT_2_DP_RDACBIT_OFFSET = 10;
        constexpr   int DIGIPOT_2_DP_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_2_DP_WE = 0x200;
        constexpr   int DIGIPOT_2_DP_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_2_DP_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT_2_DP_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT_2_DP_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_2_DP_SCALE = 0xff;
        constexpr   int DIGIPOT_2_DP_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT_2_DP_SCALE_RESET = 0x0;
        // Definitions for PD_RFC::ANA_MUX_2
        constexpr  XDB::REG_ADDR_TYPE ANA_MUX_2 = 0x133;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_2_ANAMUX_C_WE = 0x4000;
        constexpr   int ANA_MUX_2_ANAMUX_C_WE_OFFSET = 14;
        constexpr   int ANA_MUX_2_ANAMUX_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_2_ANAMUX_EN_C = 0x2000;
        constexpr   int ANA_MUX_2_ANAMUX_EN_C_OFFSET = 13;
        constexpr   int ANA_MUX_2_ANAMUX_EN_C_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_2_ANAMUX_A_C = 0x1c00;
        constexpr   int ANA_MUX_2_ANAMUX_A_C_OFFSET = 10;
        constexpr   int ANA_MUX_2_ANAMUX_A_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_2_ANAMUX_B_WE = 0x200;
        constexpr   int ANA_MUX_2_ANAMUX_B_WE_OFFSET = 9;
        constexpr   int ANA_MUX_2_ANAMUX_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_2_ANAMUX_EN_B = 0x100;
        constexpr   int ANA_MUX_2_ANAMUX_EN_B_OFFSET = 8;
        constexpr   int ANA_MUX_2_ANAMUX_EN_B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_2_ANAMUX_A_B = 0xe0;
        constexpr   int ANA_MUX_2_ANAMUX_A_B_OFFSET = 5;
        constexpr   int ANA_MUX_2_ANAMUX_A_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_2_ANAMUX_A_WE = 0x10;
        constexpr   int ANA_MUX_2_ANAMUX_A_WE_OFFSET = 4;
        constexpr   int ANA_MUX_2_ANAMUX_A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_2_ANAMUX_EN_A = 0x8;
        constexpr   int ANA_MUX_2_ANAMUX_EN_A_OFFSET = 3;
        constexpr   int ANA_MUX_2_ANAMUX_EN_A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_2_ANAMUX_A_A = 0x7;
        constexpr   int ANA_MUX_2_ANAMUX_A_A_OFFSET = 0;
        constexpr   int ANA_MUX_2_ANAMUX_A_A_RESET = 0x0;
        // Definitions for PD_RFC::UFM_EXTA_2
        constexpr  XDB::REG_ADDR_TYPE UFM_EXTA_2 = 0x134;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_2_ADDR_WE = 0x40;
        constexpr   int UFM_EXTA_2_ADDR_WE_OFFSET = 6;
        constexpr   int UFM_EXTA_2_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_2_ADDR = 0x3f;
        constexpr   int UFM_EXTA_2_ADDR_OFFSET = 0;
        constexpr   int UFM_EXTA_2_ADDR_RESET = 0x0;
      // End Module PD
      // Begin Module PD
        // Definitions for PD_RFC::TEST_3
        constexpr  XDB::REG_ADDR_TYPE TEST_3 = 0x140;
        constexpr   XDB::REG_MASK_TYPE TEST_3_TEST = 0xffff;
        constexpr   int TEST_3_TEST_OFFSET = 0;
        constexpr   int TEST_3_TEST_RESET = 0x0;
        // Definitions for PD_RFC::REV_RESET_3
        constexpr  XDB::REG_ADDR_TYPE REV_RESET_3 = 0x141;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_3_RESET = 0x8000;
        constexpr   int REV_RESET_3_RESET_OFFSET = 15;
        constexpr   int REV_RESET_3_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_3_UFMCLK_WE = 0x4000;
        constexpr   int REV_RESET_3_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RESET_3_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_3_UFMCLK = 0x2000;
        constexpr   int REV_RESET_3_UFMCLK_OFFSET = 13;
        constexpr   int REV_RESET_3_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_3_MODREV = 0xf00;
        constexpr   int REV_RESET_3_MODREV_OFFSET = 8;
        constexpr   int REV_RESET_3_MODREV_RESET = 0xa;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_3_REV = 0xff;
        constexpr   int REV_RESET_3_REV_OFFSET = 0;
        constexpr   int REV_RESET_3_REV_RESET = 0x0;
        // Definitions for PD_RFC::UFM_SETUP_3
        constexpr  XDB::REG_ADDR_TYPE UFM_SETUP_3 = 0x142;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_3_BUSY = 0x8000;
        constexpr   int UFM_SETUP_3_BUSY_OFFSET = 15;
        constexpr   int UFM_SETUP_3_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_3_DV = 0x4000;
        constexpr   int UFM_SETUP_3_DV_OFFSET = 14;
        constexpr   int UFM_SETUP_3_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_3_RD_REQ = 0x2000;
        constexpr   int UFM_SETUP_3_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SETUP_3_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_3_WR_REQ = 0x1000;
        constexpr   int UFM_SETUP_3_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SETUP_3_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_3_ER_REQ = 0x800;
        constexpr   int UFM_SETUP_3_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SETUP_3_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_3_ADDR_WE = 0x400;
        constexpr   int UFM_SETUP_3_ADDR_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_3_ADDR_ER = 0x200;
        constexpr   int UFM_SETUP_3_ADDR_ER_OFFSET = 9;
        constexpr   int UFM_SETUP_3_ADDR_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_3_ADDR = 0x1ff;
        constexpr   int UFM_SETUP_3_ADDR_OFFSET = 0;
        constexpr   int UFM_SETUP_3_ADDR_RESET = 0x0;
        // Definitions for PD_RFC::UFM_WDAT_3
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_3 = 0x143;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_3_D = 0xffff;
        constexpr   int UFM_WDAT_3_D_OFFSET = 0;
        constexpr   int UFM_WDAT_3_D_RESET = 0x0;
        // Definitions for PD_RFC::UFM_RDAT_3
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_3 = 0x144;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_3_D = 0xffff;
        constexpr   int UFM_RDAT_3_D_OFFSET = 0;
        constexpr   int UFM_RDAT_3_D_RESET = 0x0;
        // Definitions for PD_RFC::ATTEN_3
        constexpr  XDB::REG_ADDR_TYPE ATTEN_3 = 0x145;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_LE = 0x2000;
        constexpr   int ATTEN_3_LE_OFFSET = 13;
        constexpr   int ATTEN_3_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_SEL_WE = 0x1000;
        constexpr   int ATTEN_3_SEL_WE_OFFSET = 12;
        constexpr   int ATTEN_3_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_SEL = 0xf00;
        constexpr   int ATTEN_3_SEL_OFFSET = 8;
        constexpr   int ATTEN_3_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_DAT_WE = 0x80;
        constexpr   int ATTEN_3_DAT_WE_OFFSET = 7;
        constexpr   int ATTEN_3_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_DAT = 0x7f;
        constexpr   int ATTEN_3_DAT_OFFSET = 0;
        constexpr   int ATTEN_3_DAT_RESET = 0x0;
        // Definitions for PD_RFC::PWR_ENA_1_3
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_1_3 = 0x146;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_3_PWR15_WE = 0x200;
        constexpr   int PWR_ENA_1_3_PWR15_WE_OFFSET = 9;
        constexpr   int PWR_ENA_1_3_PWR15_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_3_PWR15 = 0x100;
        constexpr   int PWR_ENA_1_3_PWR15_OFFSET = 8;
        constexpr   int PWR_ENA_1_3_PWR15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_3_PWR14_WE = 0x80;
        constexpr   int PWR_ENA_1_3_PWR14_WE_OFFSET = 7;
        constexpr   int PWR_ENA_1_3_PWR14_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_3_PWR14 = 0x40;
        constexpr   int PWR_ENA_1_3_PWR14_OFFSET = 6;
        constexpr   int PWR_ENA_1_3_PWR14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_3_PWR13_WE = 0x20;
        constexpr   int PWR_ENA_1_3_PWR13_WE_OFFSET = 5;
        constexpr   int PWR_ENA_1_3_PWR13_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_3_PWR13 = 0x10;
        constexpr   int PWR_ENA_1_3_PWR13_OFFSET = 4;
        constexpr   int PWR_ENA_1_3_PWR13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_3_PWR12_WE = 0x8;
        constexpr   int PWR_ENA_1_3_PWR12_WE_OFFSET = 3;
        constexpr   int PWR_ENA_1_3_PWR12_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_3_PWR12 = 0x4;
        constexpr   int PWR_ENA_1_3_PWR12_OFFSET = 2;
        constexpr   int PWR_ENA_1_3_PWR12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_3_PWR11_WE = 0x2;
        constexpr   int PWR_ENA_1_3_PWR11_WE_OFFSET = 1;
        constexpr   int PWR_ENA_1_3_PWR11_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_3_PWR11 = 0x1;
        constexpr   int PWR_ENA_1_3_PWR11_OFFSET = 0;
        constexpr   int PWR_ENA_1_3_PWR11_RESET = 0x0;
        // Definitions for PD_RFC::PWR_ENA_2_3
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_2_3 = 0x147;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_3_PWR10_WE = 0x8000;
        constexpr   int PWR_ENA_2_3_PWR10_WE_OFFSET = 15;
        constexpr   int PWR_ENA_2_3_PWR10_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_3_PWR10 = 0x4000;
        constexpr   int PWR_ENA_2_3_PWR10_OFFSET = 14;
        constexpr   int PWR_ENA_2_3_PWR10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_3_PWR9_WE = 0x2000;
        constexpr   int PWR_ENA_2_3_PWR9_WE_OFFSET = 13;
        constexpr   int PWR_ENA_2_3_PWR9_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_3_PWR9 = 0x1000;
        constexpr   int PWR_ENA_2_3_PWR9_OFFSET = 12;
        constexpr   int PWR_ENA_2_3_PWR9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_3_PWR8_WE = 0x800;
        constexpr   int PWR_ENA_2_3_PWR8_WE_OFFSET = 11;
        constexpr   int PWR_ENA_2_3_PWR8_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_3_PWR8 = 0x400;
        constexpr   int PWR_ENA_2_3_PWR8_OFFSET = 10;
        constexpr   int PWR_ENA_2_3_PWR8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_3_PWR7_WE = 0x200;
        constexpr   int PWR_ENA_2_3_PWR7_WE_OFFSET = 9;
        constexpr   int PWR_ENA_2_3_PWR7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_3_PWR7 = 0x100;
        constexpr   int PWR_ENA_2_3_PWR7_OFFSET = 8;
        constexpr   int PWR_ENA_2_3_PWR7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_3_PWR6_WE = 0x80;
        constexpr   int PWR_ENA_2_3_PWR6_WE_OFFSET = 7;
        constexpr   int PWR_ENA_2_3_PWR6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_3_PWR6 = 0x40;
        constexpr   int PWR_ENA_2_3_PWR6_OFFSET = 6;
        constexpr   int PWR_ENA_2_3_PWR6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_3_PWR5_WE = 0x20;
        constexpr   int PWR_ENA_2_3_PWR5_WE_OFFSET = 5;
        constexpr   int PWR_ENA_2_3_PWR5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_3_PWR5 = 0x10;
        constexpr   int PWR_ENA_2_3_PWR5_OFFSET = 4;
        constexpr   int PWR_ENA_2_3_PWR5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_3_PWR4_WE = 0x8;
        constexpr   int PWR_ENA_2_3_PWR4_WE_OFFSET = 3;
        constexpr   int PWR_ENA_2_3_PWR4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_3_PWR4 = 0x4;
        constexpr   int PWR_ENA_2_3_PWR4_OFFSET = 2;
        constexpr   int PWR_ENA_2_3_PWR4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_3_PWR3_WE = 0x2;
        constexpr   int PWR_ENA_2_3_PWR3_WE_OFFSET = 1;
        constexpr   int PWR_ENA_2_3_PWR3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_3_PWR3 = 0x1;
        constexpr   int PWR_ENA_2_3_PWR3_OFFSET = 0;
        constexpr   int PWR_ENA_2_3_PWR3_RESET = 0x0;
        // Definitions for PD_RFC::PWR_ENA_3_3
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_3_3 = 0x148;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_3_PWR2_WE = 0x8;
        constexpr   int PWR_ENA_3_3_PWR2_WE_OFFSET = 3;
        constexpr   int PWR_ENA_3_3_PWR2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_3_PWR2 = 0x4;
        constexpr   int PWR_ENA_3_3_PWR2_OFFSET = 2;
        constexpr   int PWR_ENA_3_3_PWR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_3_PWR1_WE = 0x2;
        constexpr   int PWR_ENA_3_3_PWR1_WE_OFFSET = 1;
        constexpr   int PWR_ENA_3_3_PWR1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_3_PWR1 = 0x1;
        constexpr   int PWR_ENA_3_3_PWR1_OFFSET = 0;
        constexpr   int PWR_ENA_3_3_PWR1_RESET = 0x0;
        // Definitions for PD_RFC::ADC_CONF_3
        constexpr  XDB::REG_ADDR_TYPE ADC_CONF_3 = 0x149;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_3_CONFIG_UPDATE = 0x2000;
        constexpr   int ADC_CONF_3_CONFIG_UPDATE_OFFSET = 13;
        constexpr   int ADC_CONF_3_CONFIG_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_3_CHAN_CONFIG = 0x1c00;
        constexpr   int ADC_CONF_3_CHAN_CONFIG_OFFSET = 10;
        constexpr   int ADC_CONF_3_CHAN_CONFIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_3_CHAN_SEL = 0x380;
        constexpr   int ADC_CONF_3_CHAN_SEL_OFFSET = 7;
        constexpr   int ADC_CONF_3_CHAN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_3_BANDWIDTH = 0x40;
        constexpr   int ADC_CONF_3_BANDWIDTH_OFFSET = 6;
        constexpr   int ADC_CONF_3_BANDWIDTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_3_REF_BUF_SEL = 0x38;
        constexpr   int ADC_CONF_3_REF_BUF_SEL_OFFSET = 3;
        constexpr   int ADC_CONF_3_REF_BUF_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_3_SEQUENCER = 0x6;
        constexpr   int ADC_CONF_3_SEQUENCER_OFFSET = 1;
        constexpr   int ADC_CONF_3_SEQUENCER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_3_READ_CONFIG = 0x1;
        constexpr   int ADC_CONF_3_READ_CONFIG_OFFSET = 0;
        constexpr   int ADC_CONF_3_READ_CONFIG_RESET = 0x0;
        // Definitions for PD_RFC::ADC_DAT_3
        constexpr  XDB::REG_ADDR_TYPE ADC_DAT_3 = 0x14a;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_3_SOFTINIT = 0x8000;
        constexpr   int ADC_DAT_3_SOFTINIT_OFFSET = 15;
        constexpr   int ADC_DAT_3_SOFTINIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_3_DATVAL = 0x4000;
        constexpr   int ADC_DAT_3_DATVAL_OFFSET = 14;
        constexpr   int ADC_DAT_3_DATVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_3_DATA = 0x3fff;
        constexpr   int ADC_DAT_3_DATA_OFFSET = 0;
        constexpr   int ADC_DAT_3_DATA_RESET = 0x0;
        // Definitions for PD_RFC::INVENTORY_3
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_3 = 0x15f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_3_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_3_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_3_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_3_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_3_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_3_EEROM_SDA_RESET = 0x0;
        // Definitions for PD_RFC::SWITCH_A_3
        constexpr  XDB::REG_ADDR_TYPE SWITCH_A_3 = 0x14b;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_3_SW31_WE = 0x800;
        constexpr   int SWITCH_A_3_SW31_WE_OFFSET = 11;
        constexpr   int SWITCH_A_3_SW31_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_3_SW31B = 0x400;
        constexpr   int SWITCH_A_3_SW31B_OFFSET = 10;
        constexpr   int SWITCH_A_3_SW31B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_3_SW31A = 0x200;
        constexpr   int SWITCH_A_3_SW31A_OFFSET = 9;
        constexpr   int SWITCH_A_3_SW31A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_3_SW3_WE = 0x100;
        constexpr   int SWITCH_A_3_SW3_WE_OFFSET = 8;
        constexpr   int SWITCH_A_3_SW3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_3_SW3B = 0x80;
        constexpr   int SWITCH_A_3_SW3B_OFFSET = 7;
        constexpr   int SWITCH_A_3_SW3B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_3_SW3A = 0x40;
        constexpr   int SWITCH_A_3_SW3A_OFFSET = 6;
        constexpr   int SWITCH_A_3_SW3A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_3_SW2_WE = 0x20;
        constexpr   int SWITCH_A_3_SW2_WE_OFFSET = 5;
        constexpr   int SWITCH_A_3_SW2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_3_SW2B = 0x10;
        constexpr   int SWITCH_A_3_SW2B_OFFSET = 4;
        constexpr   int SWITCH_A_3_SW2B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_3_SW2A = 0x8;
        constexpr   int SWITCH_A_3_SW2A_OFFSET = 3;
        constexpr   int SWITCH_A_3_SW2A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_3_SW1_WE = 0x4;
        constexpr   int SWITCH_A_3_SW1_WE_OFFSET = 2;
        constexpr   int SWITCH_A_3_SW1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_3_SW1B = 0x2;
        constexpr   int SWITCH_A_3_SW1B_OFFSET = 1;
        constexpr   int SWITCH_A_3_SW1B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_3_SW1A = 0x1;
        constexpr   int SWITCH_A_3_SW1A_OFFSET = 0;
        constexpr   int SWITCH_A_3_SW1A_RESET = 0x0;
        // Definitions for PD_RFC::SWITCH_B_3
        constexpr  XDB::REG_ADDR_TYPE SWITCH_B_3 = 0x14c;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_3_SW32_WE = 0x800;
        constexpr   int SWITCH_B_3_SW32_WE_OFFSET = 11;
        constexpr   int SWITCH_B_3_SW32_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_3_SW32B = 0x400;
        constexpr   int SWITCH_B_3_SW32B_OFFSET = 10;
        constexpr   int SWITCH_B_3_SW32B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_3_SW32A = 0x200;
        constexpr   int SWITCH_B_3_SW32A_OFFSET = 9;
        constexpr   int SWITCH_B_3_SW32A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_3_SW7_WE = 0x100;
        constexpr   int SWITCH_B_3_SW7_WE_OFFSET = 8;
        constexpr   int SWITCH_B_3_SW7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_3_SW7B = 0x80;
        constexpr   int SWITCH_B_3_SW7B_OFFSET = 7;
        constexpr   int SWITCH_B_3_SW7B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_3_SW7A = 0x40;
        constexpr   int SWITCH_B_3_SW7A_OFFSET = 6;
        constexpr   int SWITCH_B_3_SW7A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_3_SW6_WE = 0x20;
        constexpr   int SWITCH_B_3_SW6_WE_OFFSET = 5;
        constexpr   int SWITCH_B_3_SW6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_3_SW6B = 0x10;
        constexpr   int SWITCH_B_3_SW6B_OFFSET = 4;
        constexpr   int SWITCH_B_3_SW6B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_3_SW6A = 0x8;
        constexpr   int SWITCH_B_3_SW6A_OFFSET = 3;
        constexpr   int SWITCH_B_3_SW6A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_3_SW5_WE = 0x4;
        constexpr   int SWITCH_B_3_SW5_WE_OFFSET = 2;
        constexpr   int SWITCH_B_3_SW5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_3_SW5B = 0x2;
        constexpr   int SWITCH_B_3_SW5B_OFFSET = 1;
        constexpr   int SWITCH_B_3_SW5B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_3_SW5A = 0x1;
        constexpr   int SWITCH_B_3_SW5A_OFFSET = 0;
        constexpr   int SWITCH_B_3_SW5A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_C_3
        constexpr  XDB::REG_ADDR_TYPE SWITCH_C_3 = 0x14d;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_3_SW33_WE = 0x800;
        constexpr   int SWITCH_C_3_SW33_WE_OFFSET = 11;
        constexpr   int SWITCH_C_3_SW33_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_3_SW33B = 0x400;
        constexpr   int SWITCH_C_3_SW33B_OFFSET = 10;
        constexpr   int SWITCH_C_3_SW33B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_3_SW33A = 0x200;
        constexpr   int SWITCH_C_3_SW33A_OFFSET = 9;
        constexpr   int SWITCH_C_3_SW33A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_3_SW11_WE = 0x100;
        constexpr   int SWITCH_C_3_SW11_WE_OFFSET = 8;
        constexpr   int SWITCH_C_3_SW11_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_3_SW11B = 0x80;
        constexpr   int SWITCH_C_3_SW11B_OFFSET = 7;
        constexpr   int SWITCH_C_3_SW11B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_3_SW11A = 0x40;
        constexpr   int SWITCH_C_3_SW11A_OFFSET = 6;
        constexpr   int SWITCH_C_3_SW11A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_3_SW10_WE = 0x20;
        constexpr   int SWITCH_C_3_SW10_WE_OFFSET = 5;
        constexpr   int SWITCH_C_3_SW10_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_3_SW10B = 0x10;
        constexpr   int SWITCH_C_3_SW10B_OFFSET = 4;
        constexpr   int SWITCH_C_3_SW10B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_3_SW10A = 0x8;
        constexpr   int SWITCH_C_3_SW10A_OFFSET = 3;
        constexpr   int SWITCH_C_3_SW10A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_3_SW9_WE = 0x4;
        constexpr   int SWITCH_C_3_SW9_WE_OFFSET = 2;
        constexpr   int SWITCH_C_3_SW9_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_3_SW9B = 0x2;
        constexpr   int SWITCH_C_3_SW9B_OFFSET = 1;
        constexpr   int SWITCH_C_3_SW9B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_3_SW9A = 0x1;
        constexpr   int SWITCH_C_3_SW9A_OFFSET = 0;
        constexpr   int SWITCH_C_3_SW9A_RESET = 0x0;
        // Definitions for PD_RFC::SWITCH_D_3
        constexpr  XDB::REG_ADDR_TYPE SWITCH_D_3 = 0x14e;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_3_SW34_WE = 0x800;
        constexpr   int SWITCH_D_3_SW34_WE_OFFSET = 11;
        constexpr   int SWITCH_D_3_SW34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_3_SW34B = 0x400;
        constexpr   int SWITCH_D_3_SW34B_OFFSET = 10;
        constexpr   int SWITCH_D_3_SW34B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_3_SW34A = 0x200;
        constexpr   int SWITCH_D_3_SW34A_OFFSET = 9;
        constexpr   int SWITCH_D_3_SW34A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_3_SW15_WE = 0x100;
        constexpr   int SWITCH_D_3_SW15_WE_OFFSET = 8;
        constexpr   int SWITCH_D_3_SW15_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_3_SW15B = 0x80;
        constexpr   int SWITCH_D_3_SW15B_OFFSET = 7;
        constexpr   int SWITCH_D_3_SW15B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_3_SW15A = 0x40;
        constexpr   int SWITCH_D_3_SW15A_OFFSET = 6;
        constexpr   int SWITCH_D_3_SW15A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_3_SW14_WE = 0x20;
        constexpr   int SWITCH_D_3_SW14_WE_OFFSET = 5;
        constexpr   int SWITCH_D_3_SW14_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_3_SW14B = 0x10;
        constexpr   int SWITCH_D_3_SW14B_OFFSET = 4;
        constexpr   int SWITCH_D_3_SW14B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_3_SW14A = 0x8;
        constexpr   int SWITCH_D_3_SW14A_OFFSET = 3;
        constexpr   int SWITCH_D_3_SW14A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_3_SW13_WE = 0x4;
        constexpr   int SWITCH_D_3_SW13_WE_OFFSET = 2;
        constexpr   int SWITCH_D_3_SW13_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_3_SW13B = 0x2;
        constexpr   int SWITCH_D_3_SW13B_OFFSET = 1;
        constexpr   int SWITCH_D_3_SW13B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_3_SW13A = 0x1;
        constexpr   int SWITCH_D_3_SW13A_OFFSET = 0;
        constexpr   int SWITCH_D_3_SW13A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_E_3
        constexpr  XDB::REG_ADDR_TYPE SWITCH_E_3 = 0x14f;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_3_CHAN2_WE = 0x2000;
        constexpr   int SWITCH_E_3_CHAN2_WE_OFFSET = 13;
        constexpr   int SWITCH_E_3_CHAN2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_3_SW26B = 0x1000;
        constexpr   int SWITCH_E_3_SW26B_OFFSET = 12;
        constexpr   int SWITCH_E_3_SW26B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_3_SW26A = 0x800;
        constexpr   int SWITCH_E_3_SW26A_OFFSET = 11;
        constexpr   int SWITCH_E_3_SW26A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_3_SW25B = 0x400;
        constexpr   int SWITCH_E_3_SW25B_OFFSET = 10;
        constexpr   int SWITCH_E_3_SW25B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_3_SW25A = 0x200;
        constexpr   int SWITCH_E_3_SW25A_OFFSET = 9;
        constexpr   int SWITCH_E_3_SW25A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_3_SW8B = 0x100;
        constexpr   int SWITCH_E_3_SW8B_OFFSET = 8;
        constexpr   int SWITCH_E_3_SW8B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_3_SW8A = 0x80;
        constexpr   int SWITCH_E_3_SW8A_OFFSET = 7;
        constexpr   int SWITCH_E_3_SW8A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_3_CHAN1_WE = 0x40;
        constexpr   int SWITCH_E_3_CHAN1_WE_OFFSET = 6;
        constexpr   int SWITCH_E_3_CHAN1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_3_SW24B = 0x20;
        constexpr   int SWITCH_E_3_SW24B_OFFSET = 5;
        constexpr   int SWITCH_E_3_SW24B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_3_SW24A = 0x10;
        constexpr   int SWITCH_E_3_SW24A_OFFSET = 4;
        constexpr   int SWITCH_E_3_SW24A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_3_SW23B = 0x8;
        constexpr   int SWITCH_E_3_SW23B_OFFSET = 3;
        constexpr   int SWITCH_E_3_SW23B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_3_SW23A = 0x4;
        constexpr   int SWITCH_E_3_SW23A_OFFSET = 2;
        constexpr   int SWITCH_E_3_SW23A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_3_SW4B = 0x2;
        constexpr   int SWITCH_E_3_SW4B_OFFSET = 1;
        constexpr   int SWITCH_E_3_SW4B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_3_SW4A = 0x1;
        constexpr   int SWITCH_E_3_SW4A_OFFSET = 0;
        constexpr   int SWITCH_E_3_SW4A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_F_3
        constexpr  XDB::REG_ADDR_TYPE SWITCH_F_3 = 0x150;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_3_CHAN4_WE = 0x2000;
        constexpr   int SWITCH_F_3_CHAN4_WE_OFFSET = 13;
        constexpr   int SWITCH_F_3_CHAN4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_3_SW30B = 0x1000;
        constexpr   int SWITCH_F_3_SW30B_OFFSET = 12;
        constexpr   int SWITCH_F_3_SW30B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_3_SW30A = 0x800;
        constexpr   int SWITCH_F_3_SW30A_OFFSET = 11;
        constexpr   int SWITCH_F_3_SW30A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_3_SW29B = 0x400;
        constexpr   int SWITCH_F_3_SW29B_OFFSET = 10;
        constexpr   int SWITCH_F_3_SW29B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_3_SW29A = 0x200;
        constexpr   int SWITCH_F_3_SW29A_OFFSET = 9;
        constexpr   int SWITCH_F_3_SW29A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_3_SW16B = 0x100;
        constexpr   int SWITCH_F_3_SW16B_OFFSET = 8;
        constexpr   int SWITCH_F_3_SW16B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_3_SW16A = 0x80;
        constexpr   int SWITCH_F_3_SW16A_OFFSET = 7;
        constexpr   int SWITCH_F_3_SW16A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_3_CHAN3_WE = 0x40;
        constexpr   int SWITCH_F_3_CHAN3_WE_OFFSET = 6;
        constexpr   int SWITCH_F_3_CHAN3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_3_SW28B = 0x20;
        constexpr   int SWITCH_F_3_SW28B_OFFSET = 5;
        constexpr   int SWITCH_F_3_SW28B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_3_SW28A = 0x10;
        constexpr   int SWITCH_F_3_SW28A_OFFSET = 4;
        constexpr   int SWITCH_F_3_SW28A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_3_SW27B = 0x8;
        constexpr   int SWITCH_F_3_SW27B_OFFSET = 3;
        constexpr   int SWITCH_F_3_SW27B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_3_SW27A = 0x4;
        constexpr   int SWITCH_F_3_SW27A_OFFSET = 2;
        constexpr   int SWITCH_F_3_SW27A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_3_SW12B = 0x2;
        constexpr   int SWITCH_F_3_SW12B_OFFSET = 1;
        constexpr   int SWITCH_F_3_SW12B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_3_SW12A = 0x1;
        constexpr   int SWITCH_F_3_SW12A_OFFSET = 0;
        constexpr   int SWITCH_F_3_SW12A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_G_3
        constexpr  XDB::REG_ADDR_TYPE SWITCH_G_3 = 0x151;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_3_MEASMUX_WE = 0x2000;
        constexpr   int SWITCH_G_3_MEASMUX_WE_OFFSET = 13;
        constexpr   int SWITCH_G_3_MEASMUX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_3_SW22B = 0x1000;
        constexpr   int SWITCH_G_3_SW22B_OFFSET = 12;
        constexpr   int SWITCH_G_3_SW22B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_3_SW22A = 0x800;
        constexpr   int SWITCH_G_3_SW22A_OFFSET = 11;
        constexpr   int SWITCH_G_3_SW22A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_3_SW21B = 0x400;
        constexpr   int SWITCH_G_3_SW21B_OFFSET = 10;
        constexpr   int SWITCH_G_3_SW21B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_3_SW21A = 0x200;
        constexpr   int SWITCH_G_3_SW21A_OFFSET = 9;
        constexpr   int SWITCH_G_3_SW21A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_3_SW20B = 0x100;
        constexpr   int SWITCH_G_3_SW20B_OFFSET = 8;
        constexpr   int SWITCH_G_3_SW20B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_3_SW20A = 0x80;
        constexpr   int SWITCH_G_3_SW20A_OFFSET = 7;
        constexpr   int SWITCH_G_3_SW20A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_3_SRCMUX_WE = 0x40;
        constexpr   int SWITCH_G_3_SRCMUX_WE_OFFSET = 6;
        constexpr   int SWITCH_G_3_SRCMUX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_3_SW19B = 0x20;
        constexpr   int SWITCH_G_3_SW19B_OFFSET = 5;
        constexpr   int SWITCH_G_3_SW19B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_3_SW19A = 0x10;
        constexpr   int SWITCH_G_3_SW19A_OFFSET = 4;
        constexpr   int SWITCH_G_3_SW19A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_3_SW18B = 0x8;
        constexpr   int SWITCH_G_3_SW18B_OFFSET = 3;
        constexpr   int SWITCH_G_3_SW18B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_3_SW18A = 0x4;
        constexpr   int SWITCH_G_3_SW18A_OFFSET = 2;
        constexpr   int SWITCH_G_3_SW18A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_3_SW17B = 0x2;
        constexpr   int SWITCH_G_3_SW17B_OFFSET = 1;
        constexpr   int SWITCH_G_3_SW17B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_3_SW17A = 0x1;
        constexpr   int SWITCH_G_3_SW17A_OFFSET = 0;
        constexpr   int SWITCH_G_3_SW17A_RESET = 0x0;
        // Definitions for PD_RFC::DIGIPOT_3
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT_3 = 0x152;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_3_P_WE = 0x4000;
        constexpr   int DIGIPOT_3_P_WE_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_3_DP_P = 0x3800;
        constexpr   int DIGIPOT_3_DP_P_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_3_DP_RDACBIT = 0x400;
        constexpr   int DIGIPOT_3_DP_RDACBIT_OFFSET = 10;
        constexpr   int DIGIPOT_3_DP_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_3_DP_WE = 0x200;
        constexpr   int DIGIPOT_3_DP_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_3_DP_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT_3_DP_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT_3_DP_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_3_DP_SCALE = 0xff;
        constexpr   int DIGIPOT_3_DP_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT_3_DP_SCALE_RESET = 0x0;
        // Definitions for PD_RFC::ANA_MUX_3
        constexpr  XDB::REG_ADDR_TYPE ANA_MUX_3 = 0x153;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_3_ANAMUX_C_WE = 0x4000;
        constexpr   int ANA_MUX_3_ANAMUX_C_WE_OFFSET = 14;
        constexpr   int ANA_MUX_3_ANAMUX_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_3_ANAMUX_EN_C = 0x2000;
        constexpr   int ANA_MUX_3_ANAMUX_EN_C_OFFSET = 13;
        constexpr   int ANA_MUX_3_ANAMUX_EN_C_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_3_ANAMUX_A_C = 0x1c00;
        constexpr   int ANA_MUX_3_ANAMUX_A_C_OFFSET = 10;
        constexpr   int ANA_MUX_3_ANAMUX_A_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_3_ANAMUX_B_WE = 0x200;
        constexpr   int ANA_MUX_3_ANAMUX_B_WE_OFFSET = 9;
        constexpr   int ANA_MUX_3_ANAMUX_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_3_ANAMUX_EN_B = 0x100;
        constexpr   int ANA_MUX_3_ANAMUX_EN_B_OFFSET = 8;
        constexpr   int ANA_MUX_3_ANAMUX_EN_B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_3_ANAMUX_A_B = 0xe0;
        constexpr   int ANA_MUX_3_ANAMUX_A_B_OFFSET = 5;
        constexpr   int ANA_MUX_3_ANAMUX_A_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_3_ANAMUX_A_WE = 0x10;
        constexpr   int ANA_MUX_3_ANAMUX_A_WE_OFFSET = 4;
        constexpr   int ANA_MUX_3_ANAMUX_A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_3_ANAMUX_EN_A = 0x8;
        constexpr   int ANA_MUX_3_ANAMUX_EN_A_OFFSET = 3;
        constexpr   int ANA_MUX_3_ANAMUX_EN_A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_3_ANAMUX_A_A = 0x7;
        constexpr   int ANA_MUX_3_ANAMUX_A_A_OFFSET = 0;
        constexpr   int ANA_MUX_3_ANAMUX_A_A_RESET = 0x0;
        // Definitions for PD_RFC::UFM_EXTA_3
        constexpr  XDB::REG_ADDR_TYPE UFM_EXTA_3 = 0x154;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_3_ADDR_WE = 0x40;
        constexpr   int UFM_EXTA_3_ADDR_WE_OFFSET = 6;
        constexpr   int UFM_EXTA_3_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_3_ADDR = 0x3f;
        constexpr   int UFM_EXTA_3_ADDR_OFFSET = 0;
        constexpr   int UFM_EXTA_3_ADDR_RESET = 0x0;
      // End Module PD
      // Begin Module PD
        // Definitions for PD_RFC::TEST_4
        constexpr  XDB::REG_ADDR_TYPE TEST_4 = 0x160;
        constexpr   XDB::REG_MASK_TYPE TEST_4_TEST = 0xffff;
        constexpr   int TEST_4_TEST_OFFSET = 0;
        constexpr   int TEST_4_TEST_RESET = 0x0;
        // Definitions for PD_RFC::REV_RESET_4
        constexpr  XDB::REG_ADDR_TYPE REV_RESET_4 = 0x161;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_4_RESET = 0x8000;
        constexpr   int REV_RESET_4_RESET_OFFSET = 15;
        constexpr   int REV_RESET_4_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_4_UFMCLK_WE = 0x4000;
        constexpr   int REV_RESET_4_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RESET_4_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_4_UFMCLK = 0x2000;
        constexpr   int REV_RESET_4_UFMCLK_OFFSET = 13;
        constexpr   int REV_RESET_4_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_4_MODREV = 0xf00;
        constexpr   int REV_RESET_4_MODREV_OFFSET = 8;
        constexpr   int REV_RESET_4_MODREV_RESET = 0xa;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_4_REV = 0xff;
        constexpr   int REV_RESET_4_REV_OFFSET = 0;
        constexpr   int REV_RESET_4_REV_RESET = 0x0;
        // Definitions for PD_RFC::UFM_SETUP_4
        constexpr  XDB::REG_ADDR_TYPE UFM_SETUP_4 = 0x162;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_4_BUSY = 0x8000;
        constexpr   int UFM_SETUP_4_BUSY_OFFSET = 15;
        constexpr   int UFM_SETUP_4_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_4_DV = 0x4000;
        constexpr   int UFM_SETUP_4_DV_OFFSET = 14;
        constexpr   int UFM_SETUP_4_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_4_RD_REQ = 0x2000;
        constexpr   int UFM_SETUP_4_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SETUP_4_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_4_WR_REQ = 0x1000;
        constexpr   int UFM_SETUP_4_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SETUP_4_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_4_ER_REQ = 0x800;
        constexpr   int UFM_SETUP_4_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SETUP_4_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_4_ADDR_WE = 0x400;
        constexpr   int UFM_SETUP_4_ADDR_WE_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_4_ADDR_ER = 0x200;
        constexpr   int UFM_SETUP_4_ADDR_ER_OFFSET = 9;
        constexpr   int UFM_SETUP_4_ADDR_ER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_4_ADDR = 0x1ff;
        constexpr   int UFM_SETUP_4_ADDR_OFFSET = 0;
        constexpr   int UFM_SETUP_4_ADDR_RESET = 0x0;
        // Definitions for PD_RFC::UFM_WDAT_4
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_4 = 0x163;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_4_D = 0xffff;
        constexpr   int UFM_WDAT_4_D_OFFSET = 0;
        constexpr   int UFM_WDAT_4_D_RESET = 0x0;
        // Definitions for PD_RFC::UFM_RDAT_4
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_4 = 0x164;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_4_D = 0xffff;
        constexpr   int UFM_RDAT_4_D_OFFSET = 0;
        constexpr   int UFM_RDAT_4_D_RESET = 0x0;
        // Definitions for PD_RFC::ATTEN_4
        constexpr  XDB::REG_ADDR_TYPE ATTEN_4 = 0x165;
        constexpr   XDB::REG_MASK_TYPE ATTEN_4_LE = 0x2000;
        constexpr   int ATTEN_4_LE_OFFSET = 13;
        constexpr   int ATTEN_4_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_4_SEL_WE = 0x1000;
        constexpr   int ATTEN_4_SEL_WE_OFFSET = 12;
        constexpr   int ATTEN_4_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_4_SEL = 0xf00;
        constexpr   int ATTEN_4_SEL_OFFSET = 8;
        constexpr   int ATTEN_4_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_4_DAT_WE = 0x80;
        constexpr   int ATTEN_4_DAT_WE_OFFSET = 7;
        constexpr   int ATTEN_4_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_4_DAT = 0x7f;
        constexpr   int ATTEN_4_DAT_OFFSET = 0;
        constexpr   int ATTEN_4_DAT_RESET = 0x0;
        // Definitions for PD_RFC::PWR_ENA_1_4
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_1_4 = 0x166;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_4_PWR15_WE = 0x200;
        constexpr   int PWR_ENA_1_4_PWR15_WE_OFFSET = 9;
        constexpr   int PWR_ENA_1_4_PWR15_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_4_PWR15 = 0x100;
        constexpr   int PWR_ENA_1_4_PWR15_OFFSET = 8;
        constexpr   int PWR_ENA_1_4_PWR15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_4_PWR14_WE = 0x80;
        constexpr   int PWR_ENA_1_4_PWR14_WE_OFFSET = 7;
        constexpr   int PWR_ENA_1_4_PWR14_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_4_PWR14 = 0x40;
        constexpr   int PWR_ENA_1_4_PWR14_OFFSET = 6;
        constexpr   int PWR_ENA_1_4_PWR14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_4_PWR13_WE = 0x20;
        constexpr   int PWR_ENA_1_4_PWR13_WE_OFFSET = 5;
        constexpr   int PWR_ENA_1_4_PWR13_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_4_PWR13 = 0x10;
        constexpr   int PWR_ENA_1_4_PWR13_OFFSET = 4;
        constexpr   int PWR_ENA_1_4_PWR13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_4_PWR12_WE = 0x8;
        constexpr   int PWR_ENA_1_4_PWR12_WE_OFFSET = 3;
        constexpr   int PWR_ENA_1_4_PWR12_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_4_PWR12 = 0x4;
        constexpr   int PWR_ENA_1_4_PWR12_OFFSET = 2;
        constexpr   int PWR_ENA_1_4_PWR12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_4_PWR11_WE = 0x2;
        constexpr   int PWR_ENA_1_4_PWR11_WE_OFFSET = 1;
        constexpr   int PWR_ENA_1_4_PWR11_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_4_PWR11 = 0x1;
        constexpr   int PWR_ENA_1_4_PWR11_OFFSET = 0;
        constexpr   int PWR_ENA_1_4_PWR11_RESET = 0x0;
        // Definitions for PD_RFC::PWR_ENA_2_4
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_2_4 = 0x167;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_4_PWR10_WE = 0x8000;
        constexpr   int PWR_ENA_2_4_PWR10_WE_OFFSET = 15;
        constexpr   int PWR_ENA_2_4_PWR10_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_4_PWR10 = 0x4000;
        constexpr   int PWR_ENA_2_4_PWR10_OFFSET = 14;
        constexpr   int PWR_ENA_2_4_PWR10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_4_PWR9_WE = 0x2000;
        constexpr   int PWR_ENA_2_4_PWR9_WE_OFFSET = 13;
        constexpr   int PWR_ENA_2_4_PWR9_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_4_PWR9 = 0x1000;
        constexpr   int PWR_ENA_2_4_PWR9_OFFSET = 12;
        constexpr   int PWR_ENA_2_4_PWR9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_4_PWR8_WE = 0x800;
        constexpr   int PWR_ENA_2_4_PWR8_WE_OFFSET = 11;
        constexpr   int PWR_ENA_2_4_PWR8_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_4_PWR8 = 0x400;
        constexpr   int PWR_ENA_2_4_PWR8_OFFSET = 10;
        constexpr   int PWR_ENA_2_4_PWR8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_4_PWR7_WE = 0x200;
        constexpr   int PWR_ENA_2_4_PWR7_WE_OFFSET = 9;
        constexpr   int PWR_ENA_2_4_PWR7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_4_PWR7 = 0x100;
        constexpr   int PWR_ENA_2_4_PWR7_OFFSET = 8;
        constexpr   int PWR_ENA_2_4_PWR7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_4_PWR6_WE = 0x80;
        constexpr   int PWR_ENA_2_4_PWR6_WE_OFFSET = 7;
        constexpr   int PWR_ENA_2_4_PWR6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_4_PWR6 = 0x40;
        constexpr   int PWR_ENA_2_4_PWR6_OFFSET = 6;
        constexpr   int PWR_ENA_2_4_PWR6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_4_PWR5_WE = 0x20;
        constexpr   int PWR_ENA_2_4_PWR5_WE_OFFSET = 5;
        constexpr   int PWR_ENA_2_4_PWR5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_4_PWR5 = 0x10;
        constexpr   int PWR_ENA_2_4_PWR5_OFFSET = 4;
        constexpr   int PWR_ENA_2_4_PWR5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_4_PWR4_WE = 0x8;
        constexpr   int PWR_ENA_2_4_PWR4_WE_OFFSET = 3;
        constexpr   int PWR_ENA_2_4_PWR4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_4_PWR4 = 0x4;
        constexpr   int PWR_ENA_2_4_PWR4_OFFSET = 2;
        constexpr   int PWR_ENA_2_4_PWR4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_4_PWR3_WE = 0x2;
        constexpr   int PWR_ENA_2_4_PWR3_WE_OFFSET = 1;
        constexpr   int PWR_ENA_2_4_PWR3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_4_PWR3 = 0x1;
        constexpr   int PWR_ENA_2_4_PWR3_OFFSET = 0;
        constexpr   int PWR_ENA_2_4_PWR3_RESET = 0x0;
        // Definitions for PD_RFC::PWR_ENA_3_4
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_3_4 = 0x168;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_4_PWR2_WE = 0x8;
        constexpr   int PWR_ENA_3_4_PWR2_WE_OFFSET = 3;
        constexpr   int PWR_ENA_3_4_PWR2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_4_PWR2 = 0x4;
        constexpr   int PWR_ENA_3_4_PWR2_OFFSET = 2;
        constexpr   int PWR_ENA_3_4_PWR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_4_PWR1_WE = 0x2;
        constexpr   int PWR_ENA_3_4_PWR1_WE_OFFSET = 1;
        constexpr   int PWR_ENA_3_4_PWR1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_4_PWR1 = 0x1;
        constexpr   int PWR_ENA_3_4_PWR1_OFFSET = 0;
        constexpr   int PWR_ENA_3_4_PWR1_RESET = 0x0;
        // Definitions for PD_RFC::ADC_CONF_4
        constexpr  XDB::REG_ADDR_TYPE ADC_CONF_4 = 0x169;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_4_CONFIG_UPDATE = 0x2000;
        constexpr   int ADC_CONF_4_CONFIG_UPDATE_OFFSET = 13;
        constexpr   int ADC_CONF_4_CONFIG_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_4_CHAN_CONFIG = 0x1c00;
        constexpr   int ADC_CONF_4_CHAN_CONFIG_OFFSET = 10;
        constexpr   int ADC_CONF_4_CHAN_CONFIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_4_CHAN_SEL = 0x380;
        constexpr   int ADC_CONF_4_CHAN_SEL_OFFSET = 7;
        constexpr   int ADC_CONF_4_CHAN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_4_BANDWIDTH = 0x40;
        constexpr   int ADC_CONF_4_BANDWIDTH_OFFSET = 6;
        constexpr   int ADC_CONF_4_BANDWIDTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_4_REF_BUF_SEL = 0x38;
        constexpr   int ADC_CONF_4_REF_BUF_SEL_OFFSET = 3;
        constexpr   int ADC_CONF_4_REF_BUF_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_4_SEQUENCER = 0x6;
        constexpr   int ADC_CONF_4_SEQUENCER_OFFSET = 1;
        constexpr   int ADC_CONF_4_SEQUENCER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_4_READ_CONFIG = 0x1;
        constexpr   int ADC_CONF_4_READ_CONFIG_OFFSET = 0;
        constexpr   int ADC_CONF_4_READ_CONFIG_RESET = 0x0;
        // Definitions for PD_RFC::ADC_DAT_4
        constexpr  XDB::REG_ADDR_TYPE ADC_DAT_4 = 0x16a;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_4_SOFTINIT = 0x8000;
        constexpr   int ADC_DAT_4_SOFTINIT_OFFSET = 15;
        constexpr   int ADC_DAT_4_SOFTINIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_4_DATVAL = 0x4000;
        constexpr   int ADC_DAT_4_DATVAL_OFFSET = 14;
        constexpr   int ADC_DAT_4_DATVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_4_DATA = 0x3fff;
        constexpr   int ADC_DAT_4_DATA_OFFSET = 0;
        constexpr   int ADC_DAT_4_DATA_RESET = 0x0;
        // Definitions for PD_RFC::INVENTORY_4
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_4 = 0x17f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_4_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_4_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_4_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_4_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_4_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_4_EEROM_SDA_RESET = 0x0;
        // Definitions for PD_RFC::SWITCH_A_4
        constexpr  XDB::REG_ADDR_TYPE SWITCH_A_4 = 0x16b;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_4_SW31_WE = 0x800;
        constexpr   int SWITCH_A_4_SW31_WE_OFFSET = 11;
        constexpr   int SWITCH_A_4_SW31_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_4_SW31B = 0x400;
        constexpr   int SWITCH_A_4_SW31B_OFFSET = 10;
        constexpr   int SWITCH_A_4_SW31B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_4_SW31A = 0x200;
        constexpr   int SWITCH_A_4_SW31A_OFFSET = 9;
        constexpr   int SWITCH_A_4_SW31A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_4_SW3_WE = 0x100;
        constexpr   int SWITCH_A_4_SW3_WE_OFFSET = 8;
        constexpr   int SWITCH_A_4_SW3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_4_SW3B = 0x80;
        constexpr   int SWITCH_A_4_SW3B_OFFSET = 7;
        constexpr   int SWITCH_A_4_SW3B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_4_SW3A = 0x40;
        constexpr   int SWITCH_A_4_SW3A_OFFSET = 6;
        constexpr   int SWITCH_A_4_SW3A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_4_SW2_WE = 0x20;
        constexpr   int SWITCH_A_4_SW2_WE_OFFSET = 5;
        constexpr   int SWITCH_A_4_SW2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_4_SW2B = 0x10;
        constexpr   int SWITCH_A_4_SW2B_OFFSET = 4;
        constexpr   int SWITCH_A_4_SW2B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_4_SW2A = 0x8;
        constexpr   int SWITCH_A_4_SW2A_OFFSET = 3;
        constexpr   int SWITCH_A_4_SW2A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_4_SW1_WE = 0x4;
        constexpr   int SWITCH_A_4_SW1_WE_OFFSET = 2;
        constexpr   int SWITCH_A_4_SW1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_4_SW1B = 0x2;
        constexpr   int SWITCH_A_4_SW1B_OFFSET = 1;
        constexpr   int SWITCH_A_4_SW1B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_4_SW1A = 0x1;
        constexpr   int SWITCH_A_4_SW1A_OFFSET = 0;
        constexpr   int SWITCH_A_4_SW1A_RESET = 0x0;
        // Definitions for PD_RFC::SWITCH_B_4
        constexpr  XDB::REG_ADDR_TYPE SWITCH_B_4 = 0x16c;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW32_WE = 0x800;
        constexpr   int SWITCH_B_4_SW32_WE_OFFSET = 11;
        constexpr   int SWITCH_B_4_SW32_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW32B = 0x400;
        constexpr   int SWITCH_B_4_SW32B_OFFSET = 10;
        constexpr   int SWITCH_B_4_SW32B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW32A = 0x200;
        constexpr   int SWITCH_B_4_SW32A_OFFSET = 9;
        constexpr   int SWITCH_B_4_SW32A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW7_WE = 0x100;
        constexpr   int SWITCH_B_4_SW7_WE_OFFSET = 8;
        constexpr   int SWITCH_B_4_SW7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW7B = 0x80;
        constexpr   int SWITCH_B_4_SW7B_OFFSET = 7;
        constexpr   int SWITCH_B_4_SW7B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW7A = 0x40;
        constexpr   int SWITCH_B_4_SW7A_OFFSET = 6;
        constexpr   int SWITCH_B_4_SW7A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW6_WE = 0x20;
        constexpr   int SWITCH_B_4_SW6_WE_OFFSET = 5;
        constexpr   int SWITCH_B_4_SW6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW6B = 0x10;
        constexpr   int SWITCH_B_4_SW6B_OFFSET = 4;
        constexpr   int SWITCH_B_4_SW6B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW6A = 0x8;
        constexpr   int SWITCH_B_4_SW6A_OFFSET = 3;
        constexpr   int SWITCH_B_4_SW6A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW5_WE = 0x4;
        constexpr   int SWITCH_B_4_SW5_WE_OFFSET = 2;
        constexpr   int SWITCH_B_4_SW5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW5B = 0x2;
        constexpr   int SWITCH_B_4_SW5B_OFFSET = 1;
        constexpr   int SWITCH_B_4_SW5B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW5A = 0x1;
        constexpr   int SWITCH_B_4_SW5A_OFFSET = 0;
        constexpr   int SWITCH_B_4_SW5A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_C_4
        constexpr  XDB::REG_ADDR_TYPE SWITCH_C_4 = 0x16d;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW33_WE = 0x800;
        constexpr   int SWITCH_C_4_SW33_WE_OFFSET = 11;
        constexpr   int SWITCH_C_4_SW33_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW33B = 0x400;
        constexpr   int SWITCH_C_4_SW33B_OFFSET = 10;
        constexpr   int SWITCH_C_4_SW33B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW33A = 0x200;
        constexpr   int SWITCH_C_4_SW33A_OFFSET = 9;
        constexpr   int SWITCH_C_4_SW33A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW11_WE = 0x100;
        constexpr   int SWITCH_C_4_SW11_WE_OFFSET = 8;
        constexpr   int SWITCH_C_4_SW11_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW11B = 0x80;
        constexpr   int SWITCH_C_4_SW11B_OFFSET = 7;
        constexpr   int SWITCH_C_4_SW11B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW11A = 0x40;
        constexpr   int SWITCH_C_4_SW11A_OFFSET = 6;
        constexpr   int SWITCH_C_4_SW11A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW10_WE = 0x20;
        constexpr   int SWITCH_C_4_SW10_WE_OFFSET = 5;
        constexpr   int SWITCH_C_4_SW10_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW10B = 0x10;
        constexpr   int SWITCH_C_4_SW10B_OFFSET = 4;
        constexpr   int SWITCH_C_4_SW10B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW10A = 0x8;
        constexpr   int SWITCH_C_4_SW10A_OFFSET = 3;
        constexpr   int SWITCH_C_4_SW10A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW9_WE = 0x4;
        constexpr   int SWITCH_C_4_SW9_WE_OFFSET = 2;
        constexpr   int SWITCH_C_4_SW9_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW9B = 0x2;
        constexpr   int SWITCH_C_4_SW9B_OFFSET = 1;
        constexpr   int SWITCH_C_4_SW9B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW9A = 0x1;
        constexpr   int SWITCH_C_4_SW9A_OFFSET = 0;
        constexpr   int SWITCH_C_4_SW9A_RESET = 0x0;
        // Definitions for PD_RFC::SWITCH_D_4
        constexpr  XDB::REG_ADDR_TYPE SWITCH_D_4 = 0x16e;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_4_SW34_WE = 0x800;
        constexpr   int SWITCH_D_4_SW34_WE_OFFSET = 11;
        constexpr   int SWITCH_D_4_SW34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_4_SW34B = 0x400;
        constexpr   int SWITCH_D_4_SW34B_OFFSET = 10;
        constexpr   int SWITCH_D_4_SW34B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_4_SW34A = 0x200;
        constexpr   int SWITCH_D_4_SW34A_OFFSET = 9;
        constexpr   int SWITCH_D_4_SW34A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_4_SW15_WE = 0x100;
        constexpr   int SWITCH_D_4_SW15_WE_OFFSET = 8;
        constexpr   int SWITCH_D_4_SW15_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_4_SW15B = 0x80;
        constexpr   int SWITCH_D_4_SW15B_OFFSET = 7;
        constexpr   int SWITCH_D_4_SW15B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_4_SW15A = 0x40;
        constexpr   int SWITCH_D_4_SW15A_OFFSET = 6;
        constexpr   int SWITCH_D_4_SW15A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_4_SW14_WE = 0x20;
        constexpr   int SWITCH_D_4_SW14_WE_OFFSET = 5;
        constexpr   int SWITCH_D_4_SW14_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_4_SW14B = 0x10;
        constexpr   int SWITCH_D_4_SW14B_OFFSET = 4;
        constexpr   int SWITCH_D_4_SW14B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_4_SW14A = 0x8;
        constexpr   int SWITCH_D_4_SW14A_OFFSET = 3;
        constexpr   int SWITCH_D_4_SW14A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_4_SW13_WE = 0x4;
        constexpr   int SWITCH_D_4_SW13_WE_OFFSET = 2;
        constexpr   int SWITCH_D_4_SW13_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_4_SW13B = 0x2;
        constexpr   int SWITCH_D_4_SW13B_OFFSET = 1;
        constexpr   int SWITCH_D_4_SW13B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_4_SW13A = 0x1;
        constexpr   int SWITCH_D_4_SW13A_OFFSET = 0;
        constexpr   int SWITCH_D_4_SW13A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_E_4
        constexpr  XDB::REG_ADDR_TYPE SWITCH_E_4 = 0x16f;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_CHAN2_WE = 0x2000;
        constexpr   int SWITCH_E_4_CHAN2_WE_OFFSET = 13;
        constexpr   int SWITCH_E_4_CHAN2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW26B = 0x1000;
        constexpr   int SWITCH_E_4_SW26B_OFFSET = 12;
        constexpr   int SWITCH_E_4_SW26B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW26A = 0x800;
        constexpr   int SWITCH_E_4_SW26A_OFFSET = 11;
        constexpr   int SWITCH_E_4_SW26A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW25B = 0x400;
        constexpr   int SWITCH_E_4_SW25B_OFFSET = 10;
        constexpr   int SWITCH_E_4_SW25B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW25A = 0x200;
        constexpr   int SWITCH_E_4_SW25A_OFFSET = 9;
        constexpr   int SWITCH_E_4_SW25A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW8B = 0x100;
        constexpr   int SWITCH_E_4_SW8B_OFFSET = 8;
        constexpr   int SWITCH_E_4_SW8B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW8A = 0x80;
        constexpr   int SWITCH_E_4_SW8A_OFFSET = 7;
        constexpr   int SWITCH_E_4_SW8A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_CHAN1_WE = 0x40;
        constexpr   int SWITCH_E_4_CHAN1_WE_OFFSET = 6;
        constexpr   int SWITCH_E_4_CHAN1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW24B = 0x20;
        constexpr   int SWITCH_E_4_SW24B_OFFSET = 5;
        constexpr   int SWITCH_E_4_SW24B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW24A = 0x10;
        constexpr   int SWITCH_E_4_SW24A_OFFSET = 4;
        constexpr   int SWITCH_E_4_SW24A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW23B = 0x8;
        constexpr   int SWITCH_E_4_SW23B_OFFSET = 3;
        constexpr   int SWITCH_E_4_SW23B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW23A = 0x4;
        constexpr   int SWITCH_E_4_SW23A_OFFSET = 2;
        constexpr   int SWITCH_E_4_SW23A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW4B = 0x2;
        constexpr   int SWITCH_E_4_SW4B_OFFSET = 1;
        constexpr   int SWITCH_E_4_SW4B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW4A = 0x1;
        constexpr   int SWITCH_E_4_SW4A_OFFSET = 0;
        constexpr   int SWITCH_E_4_SW4A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_F_4
        constexpr  XDB::REG_ADDR_TYPE SWITCH_F_4 = 0x170;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_CHAN4_WE = 0x2000;
        constexpr   int SWITCH_F_4_CHAN4_WE_OFFSET = 13;
        constexpr   int SWITCH_F_4_CHAN4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SW30B = 0x1000;
        constexpr   int SWITCH_F_4_SW30B_OFFSET = 12;
        constexpr   int SWITCH_F_4_SW30B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SW30A = 0x800;
        constexpr   int SWITCH_F_4_SW30A_OFFSET = 11;
        constexpr   int SWITCH_F_4_SW30A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SW29B = 0x400;
        constexpr   int SWITCH_F_4_SW29B_OFFSET = 10;
        constexpr   int SWITCH_F_4_SW29B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SW29A = 0x200;
        constexpr   int SWITCH_F_4_SW29A_OFFSET = 9;
        constexpr   int SWITCH_F_4_SW29A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SW16B = 0x100;
        constexpr   int SWITCH_F_4_SW16B_OFFSET = 8;
        constexpr   int SWITCH_F_4_SW16B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SW16A = 0x80;
        constexpr   int SWITCH_F_4_SW16A_OFFSET = 7;
        constexpr   int SWITCH_F_4_SW16A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_CHAN3_WE = 0x40;
        constexpr   int SWITCH_F_4_CHAN3_WE_OFFSET = 6;
        constexpr   int SWITCH_F_4_CHAN3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SW28B = 0x20;
        constexpr   int SWITCH_F_4_SW28B_OFFSET = 5;
        constexpr   int SWITCH_F_4_SW28B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SW28A = 0x10;
        constexpr   int SWITCH_F_4_SW28A_OFFSET = 4;
        constexpr   int SWITCH_F_4_SW28A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SW27B = 0x8;
        constexpr   int SWITCH_F_4_SW27B_OFFSET = 3;
        constexpr   int SWITCH_F_4_SW27B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SW27A = 0x4;
        constexpr   int SWITCH_F_4_SW27A_OFFSET = 2;
        constexpr   int SWITCH_F_4_SW27A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SW12B = 0x2;
        constexpr   int SWITCH_F_4_SW12B_OFFSET = 1;
        constexpr   int SWITCH_F_4_SW12B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SW12A = 0x1;
        constexpr   int SWITCH_F_4_SW12A_OFFSET = 0;
        constexpr   int SWITCH_F_4_SW12A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_G_4
        constexpr  XDB::REG_ADDR_TYPE SWITCH_G_4 = 0x171;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_4_MEASMUX_WE = 0x2000;
        constexpr   int SWITCH_G_4_MEASMUX_WE_OFFSET = 13;
        constexpr   int SWITCH_G_4_MEASMUX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_4_SW22B = 0x1000;
        constexpr   int SWITCH_G_4_SW22B_OFFSET = 12;
        constexpr   int SWITCH_G_4_SW22B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_4_SW22A = 0x800;
        constexpr   int SWITCH_G_4_SW22A_OFFSET = 11;
        constexpr   int SWITCH_G_4_SW22A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_4_SW21B = 0x400;
        constexpr   int SWITCH_G_4_SW21B_OFFSET = 10;
        constexpr   int SWITCH_G_4_SW21B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_4_SW21A = 0x200;
        constexpr   int SWITCH_G_4_SW21A_OFFSET = 9;
        constexpr   int SWITCH_G_4_SW21A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_4_SW20B = 0x100;
        constexpr   int SWITCH_G_4_SW20B_OFFSET = 8;
        constexpr   int SWITCH_G_4_SW20B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_4_SW20A = 0x80;
        constexpr   int SWITCH_G_4_SW20A_OFFSET = 7;
        constexpr   int SWITCH_G_4_SW20A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_4_SRCMUX_WE = 0x40;
        constexpr   int SWITCH_G_4_SRCMUX_WE_OFFSET = 6;
        constexpr   int SWITCH_G_4_SRCMUX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_4_SW19B = 0x20;
        constexpr   int SWITCH_G_4_SW19B_OFFSET = 5;
        constexpr   int SWITCH_G_4_SW19B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_4_SW19A = 0x10;
        constexpr   int SWITCH_G_4_SW19A_OFFSET = 4;
        constexpr   int SWITCH_G_4_SW19A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_4_SW18B = 0x8;
        constexpr   int SWITCH_G_4_SW18B_OFFSET = 3;
        constexpr   int SWITCH_G_4_SW18B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_4_SW18A = 0x4;
        constexpr   int SWITCH_G_4_SW18A_OFFSET = 2;
        constexpr   int SWITCH_G_4_SW18A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_4_SW17B = 0x2;
        constexpr   int SWITCH_G_4_SW17B_OFFSET = 1;
        constexpr   int SWITCH_G_4_SW17B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_4_SW17A = 0x1;
        constexpr   int SWITCH_G_4_SW17A_OFFSET = 0;
        constexpr   int SWITCH_G_4_SW17A_RESET = 0x0;
        // Definitions for PD_RFC::DIGIPOT_4
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT_4 = 0x172;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_4_P_WE = 0x4000;
        constexpr   int DIGIPOT_4_P_WE_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_4_DP_P = 0x3800;
        constexpr   int DIGIPOT_4_DP_P_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_4_DP_RDACBIT = 0x400;
        constexpr   int DIGIPOT_4_DP_RDACBIT_OFFSET = 10;
        constexpr   int DIGIPOT_4_DP_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_4_DP_WE = 0x200;
        constexpr   int DIGIPOT_4_DP_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_4_DP_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT_4_DP_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT_4_DP_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_4_DP_SCALE = 0xff;
        constexpr   int DIGIPOT_4_DP_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT_4_DP_SCALE_RESET = 0x0;
        // Definitions for PD_RFC::ANA_MUX_4
        constexpr  XDB::REG_ADDR_TYPE ANA_MUX_4 = 0x173;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_4_ANAMUX_C_WE = 0x4000;
        constexpr   int ANA_MUX_4_ANAMUX_C_WE_OFFSET = 14;
        constexpr   int ANA_MUX_4_ANAMUX_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_4_ANAMUX_EN_C = 0x2000;
        constexpr   int ANA_MUX_4_ANAMUX_EN_C_OFFSET = 13;
        constexpr   int ANA_MUX_4_ANAMUX_EN_C_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_4_ANAMUX_A_C = 0x1c00;
        constexpr   int ANA_MUX_4_ANAMUX_A_C_OFFSET = 10;
        constexpr   int ANA_MUX_4_ANAMUX_A_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_4_ANAMUX_B_WE = 0x200;
        constexpr   int ANA_MUX_4_ANAMUX_B_WE_OFFSET = 9;
        constexpr   int ANA_MUX_4_ANAMUX_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_4_ANAMUX_EN_B = 0x100;
        constexpr   int ANA_MUX_4_ANAMUX_EN_B_OFFSET = 8;
        constexpr   int ANA_MUX_4_ANAMUX_EN_B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_4_ANAMUX_A_B = 0xe0;
        constexpr   int ANA_MUX_4_ANAMUX_A_B_OFFSET = 5;
        constexpr   int ANA_MUX_4_ANAMUX_A_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_4_ANAMUX_A_WE = 0x10;
        constexpr   int ANA_MUX_4_ANAMUX_A_WE_OFFSET = 4;
        constexpr   int ANA_MUX_4_ANAMUX_A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_4_ANAMUX_EN_A = 0x8;
        constexpr   int ANA_MUX_4_ANAMUX_EN_A_OFFSET = 3;
        constexpr   int ANA_MUX_4_ANAMUX_EN_A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_4_ANAMUX_A_A = 0x7;
        constexpr   int ANA_MUX_4_ANAMUX_A_A_OFFSET = 0;
        constexpr   int ANA_MUX_4_ANAMUX_A_A_RESET = 0x0;
        // Definitions for PD_RFC::UFM_EXTA_4
        constexpr  XDB::REG_ADDR_TYPE UFM_EXTA_4 = 0x174;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_4_ADDR_WE = 0x40;
        constexpr   int UFM_EXTA_4_ADDR_WE_OFFSET = 6;
        constexpr   int UFM_EXTA_4_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_4_ADDR = 0x3f;
        constexpr   int UFM_EXTA_4_ADDR_OFFSET = 0;
        constexpr   int UFM_EXTA_4_ADDR_RESET = 0x0;
        // End Module PD
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("RF");
            // Module PD_BCAST
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_BCAST", ADC_CONF_BCAST, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_BCAST", ADC_DAT_BCAST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ANA_MUX_BCAST", ANA_MUX_BCAST, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ANA_MUX_BCAST_ANAMUX_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(ANA_MUX_BCAST_ANAMUX_B_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(ANA_MUX_BCAST_ANAMUX_A_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ATTEN_BCAST", ATTEN_BCAST, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ATTEN_BCAST_SEL_WE), static_cast<unsigned int>(ATTEN_BCAST_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_BCAST_DAT_WE), static_cast<unsigned int>(ATTEN_BCAST_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT_BCAST", DIGIPOT_BCAST, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIGIPOT_BCAST_P_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(DIGIPOT_BCAST_DP_WE), static_cast<unsigned int>(0x1ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY_BCAST", INVENTORY_BCAST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_1_BCAST", PWR_ENA_1_BCAST, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_1_BCAST_PWR15_WE), static_cast<unsigned int>(PWR_ENA_1_BCAST_PWR15),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_BCAST_PWR14_WE), static_cast<unsigned int>(PWR_ENA_1_BCAST_PWR14),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_BCAST_PWR13_WE), static_cast<unsigned int>(PWR_ENA_1_BCAST_PWR13),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_BCAST_PWR12_WE), static_cast<unsigned int>(PWR_ENA_1_BCAST_PWR12),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_BCAST_PWR11_WE), static_cast<unsigned int>(PWR_ENA_1_BCAST_PWR11), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_2_BCAST", PWR_ENA_2_BCAST, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_2_BCAST_PWR10_WE), static_cast<unsigned int>(PWR_ENA_2_BCAST_PWR10),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_BCAST_PWR9_WE), static_cast<unsigned int>(PWR_ENA_2_BCAST_PWR9),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_BCAST_PWR8_WE), static_cast<unsigned int>(PWR_ENA_2_BCAST_PWR8),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_BCAST_PWR7_WE), static_cast<unsigned int>(PWR_ENA_2_BCAST_PWR7),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_BCAST_PWR6_WE), static_cast<unsigned int>(PWR_ENA_2_BCAST_PWR6),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_BCAST_PWR5_WE), static_cast<unsigned int>(PWR_ENA_2_BCAST_PWR5),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_BCAST_PWR4_WE), static_cast<unsigned int>(PWR_ENA_2_BCAST_PWR4),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_BCAST_PWR3_WE), static_cast<unsigned int>(PWR_ENA_2_BCAST_PWR3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_3_BCAST", PWR_ENA_3_BCAST, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_3_BCAST_PWR2_WE), static_cast<unsigned int>(PWR_ENA_3_BCAST_PWR2),
                           "WE", static_cast<unsigned int>(PWR_ENA_3_BCAST_PWR1_WE), static_cast<unsigned int>(PWR_ENA_3_BCAST_PWR1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RESET_BCAST", REV_RESET_BCAST, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RESET_BCAST_RESET), static_cast<unsigned int>(REV_RESET_BCAST_RESET),
                           "WE", static_cast<unsigned int>(REV_RESET_BCAST_UFMCLK_WE), static_cast<unsigned int>(REV_RESET_BCAST_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_A_BCAST", SWITCH_A_BCAST, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_A_BCAST_SW31_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_A_BCAST_SW3_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_A_BCAST_SW2_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_A_BCAST_SW1_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_B_BCAST", SWITCH_B_BCAST, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_B_BCAST_SW32_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_B_BCAST_SW7_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_B_BCAST_SW6_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_B_BCAST_SW5_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_C_BCAST", SWITCH_C_BCAST, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_C_BCAST_SW33_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_C_BCAST_SW11_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_C_BCAST_SW10_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_C_BCAST_SW9_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_D_BCAST", SWITCH_D_BCAST, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_D_BCAST_SW34_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_D_BCAST_SW15_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_D_BCAST_SW14_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_D_BCAST_SW13_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_E_BCAST", SWITCH_E_BCAST, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_E_BCAST_CHAN2_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_E_BCAST_CHAN1_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_F_BCAST", SWITCH_F_BCAST, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_F_BCAST_CHAN4_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_F_BCAST_CHAN3_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_G_BCAST", SWITCH_G_BCAST, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_G_BCAST_MEASMUX_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_G_BCAST_SRCMUX_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_BCAST", TEST_BCAST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_EXTA_BCAST", UFM_EXTA_BCAST, 0, 0x7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(UFM_EXTA_BCAST_ADDR_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT_BCAST", UFM_RDAT_BCAST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SETUP_BCAST", UFM_SETUP_BCAST, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SETUP_BCAST_RD_REQ), static_cast<unsigned int>(UFM_SETUP_BCAST_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_BCAST_WR_REQ), static_cast<unsigned int>(UFM_SETUP_BCAST_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_BCAST_ER_REQ), static_cast<unsigned int>(UFM_SETUP_BCAST_ER_REQ),
                           "WE", static_cast<unsigned int>(UFM_SETUP_BCAST_ADDR_WE), static_cast<unsigned int>(0x3ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT_BCAST", UFM_WDAT_BCAST, 0, 0xffff));
            // Module PD_1
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_1", ADC_CONF_1, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_1", ADC_DAT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ANA_MUX_1", ANA_MUX_1, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ANA_MUX_1_ANAMUX_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(ANA_MUX_1_ANAMUX_B_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(ANA_MUX_1_ANAMUX_A_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ATTEN_1", ATTEN_1, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ATTEN_1_SEL_WE), static_cast<unsigned int>(ATTEN_1_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_1_DAT_WE), static_cast<unsigned int>(ATTEN_1_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT_1", DIGIPOT_1, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIGIPOT_1_P_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(DIGIPOT_1_DP_WE), static_cast<unsigned int>(0x1ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY_1", INVENTORY_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_1_1", PWR_ENA_1_1, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_1_1_PWR15_WE), static_cast<unsigned int>(PWR_ENA_1_1_PWR15),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_1_PWR14_WE), static_cast<unsigned int>(PWR_ENA_1_1_PWR14),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_1_PWR13_WE), static_cast<unsigned int>(PWR_ENA_1_1_PWR13),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_1_PWR12_WE), static_cast<unsigned int>(PWR_ENA_1_1_PWR12),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_1_PWR11_WE), static_cast<unsigned int>(PWR_ENA_1_1_PWR11), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_2_1", PWR_ENA_2_1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_2_1_PWR10_WE), static_cast<unsigned int>(PWR_ENA_2_1_PWR10),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_1_PWR9_WE), static_cast<unsigned int>(PWR_ENA_2_1_PWR9),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_1_PWR8_WE), static_cast<unsigned int>(PWR_ENA_2_1_PWR8),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_1_PWR7_WE), static_cast<unsigned int>(PWR_ENA_2_1_PWR7),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_1_PWR6_WE), static_cast<unsigned int>(PWR_ENA_2_1_PWR6),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_1_PWR5_WE), static_cast<unsigned int>(PWR_ENA_2_1_PWR5),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_1_PWR4_WE), static_cast<unsigned int>(PWR_ENA_2_1_PWR4),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_1_PWR3_WE), static_cast<unsigned int>(PWR_ENA_2_1_PWR3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_3_1", PWR_ENA_3_1, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_3_1_PWR2_WE), static_cast<unsigned int>(PWR_ENA_3_1_PWR2),
                           "WE", static_cast<unsigned int>(PWR_ENA_3_1_PWR1_WE), static_cast<unsigned int>(PWR_ENA_3_1_PWR1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RESET_1", REV_RESET_1, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RESET_1_RESET), static_cast<unsigned int>(REV_RESET_1_RESET),
                           "WE", static_cast<unsigned int>(REV_RESET_1_UFMCLK_WE), static_cast<unsigned int>(REV_RESET_1_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_A_1", SWITCH_A_1, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_A_1_SW31_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_A_1_SW3_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_A_1_SW2_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_A_1_SW1_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_B_1", SWITCH_B_1, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_B_1_SW32_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_B_1_SW7_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_B_1_SW6_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_B_1_SW5_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_C_1", SWITCH_C_1, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_C_1_SW33_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_C_1_SW11_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_C_1_SW10_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_C_1_SW9_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_D_1", SWITCH_D_1, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_D_1_SW34_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_D_1_SW15_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_D_1_SW14_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_D_1_SW13_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_E_1", SWITCH_E_1, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_E_1_CHAN2_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_E_1_CHAN1_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_F_1", SWITCH_F_1, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_F_1_CHAN4_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_F_1_CHAN3_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_G_1", SWITCH_G_1, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_G_1_MEASMUX_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_G_1_SRCMUX_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_1", TEST_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_EXTA_1", UFM_EXTA_1, 0, 0x7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(UFM_EXTA_1_ADDR_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT_1", UFM_RDAT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SETUP_1", UFM_SETUP_1, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SETUP_1_RD_REQ), static_cast<unsigned int>(UFM_SETUP_1_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_1_WR_REQ), static_cast<unsigned int>(UFM_SETUP_1_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_1_ER_REQ), static_cast<unsigned int>(UFM_SETUP_1_ER_REQ),
                           "WE", static_cast<unsigned int>(UFM_SETUP_1_ADDR_WE), static_cast<unsigned int>(0x3ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT_1", UFM_WDAT_1, 0, 0xffff));
            // Module PD_2
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_2", ADC_CONF_2, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_2", ADC_DAT_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ANA_MUX_2", ANA_MUX_2, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ANA_MUX_2_ANAMUX_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(ANA_MUX_2_ANAMUX_B_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(ANA_MUX_2_ANAMUX_A_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ATTEN_2", ATTEN_2, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ATTEN_2_SEL_WE), static_cast<unsigned int>(ATTEN_2_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_2_DAT_WE), static_cast<unsigned int>(ATTEN_2_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT_2", DIGIPOT_2, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIGIPOT_2_P_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(DIGIPOT_2_DP_WE), static_cast<unsigned int>(0x1ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY_2", INVENTORY_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_1_2", PWR_ENA_1_2, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_1_2_PWR15_WE), static_cast<unsigned int>(PWR_ENA_1_2_PWR15),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_2_PWR14_WE), static_cast<unsigned int>(PWR_ENA_1_2_PWR14),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_2_PWR13_WE), static_cast<unsigned int>(PWR_ENA_1_2_PWR13),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_2_PWR12_WE), static_cast<unsigned int>(PWR_ENA_1_2_PWR12),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_2_PWR11_WE), static_cast<unsigned int>(PWR_ENA_1_2_PWR11), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_2_2", PWR_ENA_2_2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_2_2_PWR10_WE), static_cast<unsigned int>(PWR_ENA_2_2_PWR10),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_2_PWR9_WE), static_cast<unsigned int>(PWR_ENA_2_2_PWR9),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_2_PWR8_WE), static_cast<unsigned int>(PWR_ENA_2_2_PWR8),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_2_PWR7_WE), static_cast<unsigned int>(PWR_ENA_2_2_PWR7),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_2_PWR6_WE), static_cast<unsigned int>(PWR_ENA_2_2_PWR6),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_2_PWR5_WE), static_cast<unsigned int>(PWR_ENA_2_2_PWR5),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_2_PWR4_WE), static_cast<unsigned int>(PWR_ENA_2_2_PWR4),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_2_PWR3_WE), static_cast<unsigned int>(PWR_ENA_2_2_PWR3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_3_2", PWR_ENA_3_2, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_3_2_PWR2_WE), static_cast<unsigned int>(PWR_ENA_3_2_PWR2),
                           "WE", static_cast<unsigned int>(PWR_ENA_3_2_PWR1_WE), static_cast<unsigned int>(PWR_ENA_3_2_PWR1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RESET_2", REV_RESET_2, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RESET_2_RESET), static_cast<unsigned int>(REV_RESET_2_RESET),
                           "WE", static_cast<unsigned int>(REV_RESET_2_UFMCLK_WE), static_cast<unsigned int>(REV_RESET_2_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_A_2", SWITCH_A_2, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_A_2_SW31_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_A_2_SW3_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_A_2_SW2_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_A_2_SW1_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_B_2", SWITCH_B_2, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_B_2_SW32_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_B_2_SW7_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_B_2_SW6_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_B_2_SW5_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_C_2", SWITCH_C_2, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_C_2_SW33_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_C_2_SW11_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_C_2_SW10_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_C_2_SW9_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_D_2", SWITCH_D_2, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_D_2_SW34_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_D_2_SW15_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_D_2_SW14_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_D_2_SW13_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_E_2", SWITCH_E_2, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_E_2_CHAN2_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_E_2_CHAN1_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_F_2", SWITCH_F_2, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_F_2_CHAN4_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_F_2_CHAN3_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_G_2", SWITCH_G_2, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_G_2_MEASMUX_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_G_2_SRCMUX_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_2", TEST_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_EXTA_2", UFM_EXTA_2, 0, 0x7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(UFM_EXTA_2_ADDR_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT_2", UFM_RDAT_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SETUP_2", UFM_SETUP_2, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SETUP_2_RD_REQ), static_cast<unsigned int>(UFM_SETUP_2_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_2_WR_REQ), static_cast<unsigned int>(UFM_SETUP_2_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_2_ER_REQ), static_cast<unsigned int>(UFM_SETUP_2_ER_REQ),
                           "WE", static_cast<unsigned int>(UFM_SETUP_2_ADDR_WE), static_cast<unsigned int>(0x3ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT_2", UFM_WDAT_2, 0, 0xffff));
            // Module PD_3
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_3", ADC_CONF_3, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_3", ADC_DAT_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ANA_MUX_3", ANA_MUX_3, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ANA_MUX_3_ANAMUX_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(ANA_MUX_3_ANAMUX_B_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(ANA_MUX_3_ANAMUX_A_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ATTEN_3", ATTEN_3, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ATTEN_3_SEL_WE), static_cast<unsigned int>(ATTEN_3_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_3_DAT_WE), static_cast<unsigned int>(ATTEN_3_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT_3", DIGIPOT_3, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIGIPOT_3_P_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(DIGIPOT_3_DP_WE), static_cast<unsigned int>(0x1ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY_3", INVENTORY_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_1_3", PWR_ENA_1_3, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_1_3_PWR15_WE), static_cast<unsigned int>(PWR_ENA_1_3_PWR15),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_3_PWR14_WE), static_cast<unsigned int>(PWR_ENA_1_3_PWR14),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_3_PWR13_WE), static_cast<unsigned int>(PWR_ENA_1_3_PWR13),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_3_PWR12_WE), static_cast<unsigned int>(PWR_ENA_1_3_PWR12),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_3_PWR11_WE), static_cast<unsigned int>(PWR_ENA_1_3_PWR11), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_2_3", PWR_ENA_2_3, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_2_3_PWR10_WE), static_cast<unsigned int>(PWR_ENA_2_3_PWR10),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_3_PWR9_WE), static_cast<unsigned int>(PWR_ENA_2_3_PWR9),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_3_PWR8_WE), static_cast<unsigned int>(PWR_ENA_2_3_PWR8),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_3_PWR7_WE), static_cast<unsigned int>(PWR_ENA_2_3_PWR7),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_3_PWR6_WE), static_cast<unsigned int>(PWR_ENA_2_3_PWR6),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_3_PWR5_WE), static_cast<unsigned int>(PWR_ENA_2_3_PWR5),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_3_PWR4_WE), static_cast<unsigned int>(PWR_ENA_2_3_PWR4),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_3_PWR3_WE), static_cast<unsigned int>(PWR_ENA_2_3_PWR3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_3_3", PWR_ENA_3_3, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_3_3_PWR2_WE), static_cast<unsigned int>(PWR_ENA_3_3_PWR2),
                           "WE", static_cast<unsigned int>(PWR_ENA_3_3_PWR1_WE), static_cast<unsigned int>(PWR_ENA_3_3_PWR1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RESET_3", REV_RESET_3, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RESET_3_RESET), static_cast<unsigned int>(REV_RESET_3_RESET),
                           "WE", static_cast<unsigned int>(REV_RESET_3_UFMCLK_WE), static_cast<unsigned int>(REV_RESET_3_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_A_3", SWITCH_A_3, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_A_3_SW31_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_A_3_SW3_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_A_3_SW2_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_A_3_SW1_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_B_3", SWITCH_B_3, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_B_3_SW32_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_B_3_SW7_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_B_3_SW6_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_B_3_SW5_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_C_3", SWITCH_C_3, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_C_3_SW33_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_C_3_SW11_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_C_3_SW10_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_C_3_SW9_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_D_3", SWITCH_D_3, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_D_3_SW34_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_D_3_SW15_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_D_3_SW14_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_D_3_SW13_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_E_3", SWITCH_E_3, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_E_3_CHAN2_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_E_3_CHAN1_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_F_3", SWITCH_F_3, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_F_3_CHAN4_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_F_3_CHAN3_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_G_3", SWITCH_G_3, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_G_3_MEASMUX_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_G_3_SRCMUX_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_3", TEST_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_EXTA_3", UFM_EXTA_3, 0, 0x7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(UFM_EXTA_3_ADDR_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT_3", UFM_RDAT_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SETUP_3", UFM_SETUP_3, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SETUP_3_RD_REQ), static_cast<unsigned int>(UFM_SETUP_3_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_3_WR_REQ), static_cast<unsigned int>(UFM_SETUP_3_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_3_ER_REQ), static_cast<unsigned int>(UFM_SETUP_3_ER_REQ),
                           "WE", static_cast<unsigned int>(UFM_SETUP_3_ADDR_WE), static_cast<unsigned int>(0x3ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT_3", UFM_WDAT_3, 0, 0xffff));
            // Module PD_4
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_4", ADC_CONF_4, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_4", ADC_DAT_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ANA_MUX_4", ANA_MUX_4, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ANA_MUX_4_ANAMUX_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(ANA_MUX_4_ANAMUX_B_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(ANA_MUX_4_ANAMUX_A_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ATTEN_4", ATTEN_4, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ATTEN_4_SEL_WE), static_cast<unsigned int>(ATTEN_4_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_4_DAT_WE), static_cast<unsigned int>(ATTEN_4_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT_4", DIGIPOT_4, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIGIPOT_4_P_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(DIGIPOT_4_DP_WE), static_cast<unsigned int>(0x1ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY_4", INVENTORY_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_1_4", PWR_ENA_1_4, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_1_4_PWR15_WE), static_cast<unsigned int>(PWR_ENA_1_4_PWR15),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_4_PWR14_WE), static_cast<unsigned int>(PWR_ENA_1_4_PWR14),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_4_PWR13_WE), static_cast<unsigned int>(PWR_ENA_1_4_PWR13),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_4_PWR12_WE), static_cast<unsigned int>(PWR_ENA_1_4_PWR12),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_4_PWR11_WE), static_cast<unsigned int>(PWR_ENA_1_4_PWR11), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_2_4", PWR_ENA_2_4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_2_4_PWR10_WE), static_cast<unsigned int>(PWR_ENA_2_4_PWR10),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_4_PWR9_WE), static_cast<unsigned int>(PWR_ENA_2_4_PWR9),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_4_PWR8_WE), static_cast<unsigned int>(PWR_ENA_2_4_PWR8),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_4_PWR7_WE), static_cast<unsigned int>(PWR_ENA_2_4_PWR7),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_4_PWR6_WE), static_cast<unsigned int>(PWR_ENA_2_4_PWR6),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_4_PWR5_WE), static_cast<unsigned int>(PWR_ENA_2_4_PWR5),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_4_PWR4_WE), static_cast<unsigned int>(PWR_ENA_2_4_PWR4),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_4_PWR3_WE), static_cast<unsigned int>(PWR_ENA_2_4_PWR3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_3_4", PWR_ENA_3_4, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_3_4_PWR2_WE), static_cast<unsigned int>(PWR_ENA_3_4_PWR2),
                           "WE", static_cast<unsigned int>(PWR_ENA_3_4_PWR1_WE), static_cast<unsigned int>(PWR_ENA_3_4_PWR1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RESET_4", REV_RESET_4, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RESET_4_RESET), static_cast<unsigned int>(REV_RESET_4_RESET),
                           "WE", static_cast<unsigned int>(REV_RESET_4_UFMCLK_WE), static_cast<unsigned int>(REV_RESET_4_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_A_4", SWITCH_A_4, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_A_4_SW31_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_A_4_SW3_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_A_4_SW2_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_A_4_SW1_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_B_4", SWITCH_B_4, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_B_4_SW32_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_B_4_SW7_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_B_4_SW6_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_B_4_SW5_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_C_4", SWITCH_C_4, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_C_4_SW33_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_C_4_SW11_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_C_4_SW10_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_C_4_SW9_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_D_4", SWITCH_D_4, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_D_4_SW34_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_D_4_SW15_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_D_4_SW14_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_D_4_SW13_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_E_4", SWITCH_E_4, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_E_4_CHAN2_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_E_4_CHAN1_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_F_4", SWITCH_F_4, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_F_4_CHAN4_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_F_4_CHAN3_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_G_4", SWITCH_G_4, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_G_4_MEASMUX_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_G_4_SRCMUX_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_4", TEST_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_EXTA_4", UFM_EXTA_4, 0, 0x7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(UFM_EXTA_4_ADDR_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT_4", UFM_RDAT_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SETUP_4", UFM_SETUP_4, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SETUP_4_RD_REQ), static_cast<unsigned int>(UFM_SETUP_4_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_4_WR_REQ), static_cast<unsigned int>(UFM_SETUP_4_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_4_ER_REQ), static_cast<unsigned int>(UFM_SETUP_4_ER_REQ),
                           "WE", static_cast<unsigned int>(UFM_SETUP_4_ADDR_WE), static_cast<unsigned int>(0x3ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT_4", UFM_WDAT_4, 0, 0xffff));
        }
#endif // INSTALL_REGTABLE
      } // End RF

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        MMW_MSB::installRegTable(tbl);

        MMWSS::installRegTable(tbl);

        RF::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace BIG
    namespace MOD_ONLY {
      namespace RF { 
     // Begin Module PD
        // Definitions for PD_RFC::TEST
        constexpr  XDB::REG_ADDR_TYPE TEST = 0x0;
        constexpr   XDB::REG_MASK_TYPE TEST_TEST = 0xffff;
        constexpr   int TEST_TEST_OFFSET = 0;
        constexpr   int TEST_TEST_RESET = 0x0;
        // Definitions for PD_RFC::REV_RESET
        constexpr  XDB::REG_ADDR_TYPE REV_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_RESET = 0x8000;
        constexpr   int REV_RESET_RESET_OFFSET = 15;
        constexpr   int REV_RESET_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_UFMCLK_WE = 0x4000;
        constexpr   int REV_RESET_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RESET_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_UFMCLK = 0x2000;
        constexpr   int REV_RESET_UFMCLK_OFFSET = 13;
        constexpr   int REV_RESET_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_MODREV = 0xf00;
        constexpr   int REV_RESET_MODREV_OFFSET = 8;
        constexpr   int REV_RESET_MODREV_RESET = 0xa;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_REV = 0xff;
        constexpr   int REV_RESET_REV_OFFSET = 0;
        constexpr   int REV_RESET_REV_RESET = 0x0;
        // Definitions for PD_RFC::UFM_SETUP
        constexpr  XDB::REG_ADDR_TYPE UFM_SETUP = 0x2;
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
        // Definitions for PD_RFC::UFM_WDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT = 0x3;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_D = 0xffff;
        constexpr   int UFM_WDAT_D_OFFSET = 0;
        constexpr   int UFM_WDAT_D_RESET = 0x0;
        // Definitions for PD_RFC::UFM_RDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT = 0x4;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_D = 0xffff;
        constexpr   int UFM_RDAT_D_OFFSET = 0;
        constexpr   int UFM_RDAT_D_RESET = 0x0;
        // Definitions for PD_RFC::ATTEN
        constexpr  XDB::REG_ADDR_TYPE ATTEN = 0x5;
        constexpr   XDB::REG_MASK_TYPE ATTEN_LE = 0x2000;
        constexpr   int ATTEN_LE_OFFSET = 13;
        constexpr   int ATTEN_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_SEL_WE = 0x1000;
        constexpr   int ATTEN_SEL_WE_OFFSET = 12;
        constexpr   int ATTEN_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_SEL = 0xf00;
        constexpr   int ATTEN_SEL_OFFSET = 8;
        constexpr   int ATTEN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_DAT_WE = 0x80;
        constexpr   int ATTEN_DAT_WE_OFFSET = 7;
        constexpr   int ATTEN_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_DAT = 0x7f;
        constexpr   int ATTEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_DAT_RESET = 0x0;
        // Definitions for PD_RFC::PWR_ENA_1
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_1 = 0x6;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_PWR15_WE = 0x200;
        constexpr   int PWR_ENA_1_PWR15_WE_OFFSET = 9;
        constexpr   int PWR_ENA_1_PWR15_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_PWR15 = 0x100;
        constexpr   int PWR_ENA_1_PWR15_OFFSET = 8;
        constexpr   int PWR_ENA_1_PWR15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_PWR14_WE = 0x80;
        constexpr   int PWR_ENA_1_PWR14_WE_OFFSET = 7;
        constexpr   int PWR_ENA_1_PWR14_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_PWR14 = 0x40;
        constexpr   int PWR_ENA_1_PWR14_OFFSET = 6;
        constexpr   int PWR_ENA_1_PWR14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_PWR13_WE = 0x20;
        constexpr   int PWR_ENA_1_PWR13_WE_OFFSET = 5;
        constexpr   int PWR_ENA_1_PWR13_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_PWR13 = 0x10;
        constexpr   int PWR_ENA_1_PWR13_OFFSET = 4;
        constexpr   int PWR_ENA_1_PWR13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_PWR12_WE = 0x8;
        constexpr   int PWR_ENA_1_PWR12_WE_OFFSET = 3;
        constexpr   int PWR_ENA_1_PWR12_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_PWR12 = 0x4;
        constexpr   int PWR_ENA_1_PWR12_OFFSET = 2;
        constexpr   int PWR_ENA_1_PWR12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_PWR11_WE = 0x2;
        constexpr   int PWR_ENA_1_PWR11_WE_OFFSET = 1;
        constexpr   int PWR_ENA_1_PWR11_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_PWR11 = 0x1;
        constexpr   int PWR_ENA_1_PWR11_OFFSET = 0;
        constexpr   int PWR_ENA_1_PWR11_RESET = 0x0;
        // Definitions for PD_RFC::PWR_ENA_2
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_2 = 0x7;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_PWR10_WE = 0x8000;
        constexpr   int PWR_ENA_2_PWR10_WE_OFFSET = 15;
        constexpr   int PWR_ENA_2_PWR10_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_PWR10 = 0x4000;
        constexpr   int PWR_ENA_2_PWR10_OFFSET = 14;
        constexpr   int PWR_ENA_2_PWR10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_PWR9_WE = 0x2000;
        constexpr   int PWR_ENA_2_PWR9_WE_OFFSET = 13;
        constexpr   int PWR_ENA_2_PWR9_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_PWR9 = 0x1000;
        constexpr   int PWR_ENA_2_PWR9_OFFSET = 12;
        constexpr   int PWR_ENA_2_PWR9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_PWR8_WE = 0x800;
        constexpr   int PWR_ENA_2_PWR8_WE_OFFSET = 11;
        constexpr   int PWR_ENA_2_PWR8_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_PWR8 = 0x400;
        constexpr   int PWR_ENA_2_PWR8_OFFSET = 10;
        constexpr   int PWR_ENA_2_PWR8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_PWR7_WE = 0x200;
        constexpr   int PWR_ENA_2_PWR7_WE_OFFSET = 9;
        constexpr   int PWR_ENA_2_PWR7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_PWR7 = 0x100;
        constexpr   int PWR_ENA_2_PWR7_OFFSET = 8;
        constexpr   int PWR_ENA_2_PWR7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_PWR6_WE = 0x80;
        constexpr   int PWR_ENA_2_PWR6_WE_OFFSET = 7;
        constexpr   int PWR_ENA_2_PWR6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_PWR6 = 0x40;
        constexpr   int PWR_ENA_2_PWR6_OFFSET = 6;
        constexpr   int PWR_ENA_2_PWR6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_PWR5_WE = 0x20;
        constexpr   int PWR_ENA_2_PWR5_WE_OFFSET = 5;
        constexpr   int PWR_ENA_2_PWR5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_PWR5 = 0x10;
        constexpr   int PWR_ENA_2_PWR5_OFFSET = 4;
        constexpr   int PWR_ENA_2_PWR5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_PWR4_WE = 0x8;
        constexpr   int PWR_ENA_2_PWR4_WE_OFFSET = 3;
        constexpr   int PWR_ENA_2_PWR4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_PWR4 = 0x4;
        constexpr   int PWR_ENA_2_PWR4_OFFSET = 2;
        constexpr   int PWR_ENA_2_PWR4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_PWR3_WE = 0x2;
        constexpr   int PWR_ENA_2_PWR3_WE_OFFSET = 1;
        constexpr   int PWR_ENA_2_PWR3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_PWR3 = 0x1;
        constexpr   int PWR_ENA_2_PWR3_OFFSET = 0;
        constexpr   int PWR_ENA_2_PWR3_RESET = 0x0;
        // Definitions for PD_RFC::PWR_ENA_3
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_3 = 0x8;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_PWR2_WE = 0x8;
        constexpr   int PWR_ENA_3_PWR2_WE_OFFSET = 3;
        constexpr   int PWR_ENA_3_PWR2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_PWR2 = 0x4;
        constexpr   int PWR_ENA_3_PWR2_OFFSET = 2;
        constexpr   int PWR_ENA_3_PWR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_PWR1_WE = 0x2;
        constexpr   int PWR_ENA_3_PWR1_WE_OFFSET = 1;
        constexpr   int PWR_ENA_3_PWR1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_PWR1 = 0x1;
        constexpr   int PWR_ENA_3_PWR1_OFFSET = 0;
        constexpr   int PWR_ENA_3_PWR1_RESET = 0x0;
        // Definitions for PD_RFC::ADC_CONF
        constexpr  XDB::REG_ADDR_TYPE ADC_CONF = 0x9;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_CONFIG_UPDATE = 0x2000;
        constexpr   int ADC_CONF_CONFIG_UPDATE_OFFSET = 13;
        constexpr   int ADC_CONF_CONFIG_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_CHAN_CONFIG = 0x1c00;
        constexpr   int ADC_CONF_CHAN_CONFIG_OFFSET = 10;
        constexpr   int ADC_CONF_CHAN_CONFIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_CHAN_SEL = 0x380;
        constexpr   int ADC_CONF_CHAN_SEL_OFFSET = 7;
        constexpr   int ADC_CONF_CHAN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_BANDWIDTH = 0x40;
        constexpr   int ADC_CONF_BANDWIDTH_OFFSET = 6;
        constexpr   int ADC_CONF_BANDWIDTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_REF_BUF_SEL = 0x38;
        constexpr   int ADC_CONF_REF_BUF_SEL_OFFSET = 3;
        constexpr   int ADC_CONF_REF_BUF_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_SEQUENCER = 0x6;
        constexpr   int ADC_CONF_SEQUENCER_OFFSET = 1;
        constexpr   int ADC_CONF_SEQUENCER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_READ_CONFIG = 0x1;
        constexpr   int ADC_CONF_READ_CONFIG_OFFSET = 0;
        constexpr   int ADC_CONF_READ_CONFIG_RESET = 0x0;
        // Definitions for PD_RFC::ADC_DAT
        constexpr  XDB::REG_ADDR_TYPE ADC_DAT = 0xa;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_SOFTINIT = 0x8000;
        constexpr   int ADC_DAT_SOFTINIT_OFFSET = 15;
        constexpr   int ADC_DAT_SOFTINIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_DATVAL = 0x4000;
        constexpr   int ADC_DAT_DATVAL_OFFSET = 14;
        constexpr   int ADC_DAT_DATVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_DATA = 0x3fff;
        constexpr   int ADC_DAT_DATA_OFFSET = 0;
        constexpr   int ADC_DAT_DATA_RESET = 0x0;
        // Definitions for PD_RFC::INVENTORY
        constexpr  XDB::REG_ADDR_TYPE INVENTORY = 0x1f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_EEROM_SDA_RESET = 0x0;
        // Definitions for PD_RFC::SWITCH_A
        constexpr  XDB::REG_ADDR_TYPE SWITCH_A = 0xb;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW31_WE = 0x800;
        constexpr   int SWITCH_A_SW31_WE_OFFSET = 11;
        constexpr   int SWITCH_A_SW31_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW31B = 0x400;
        constexpr   int SWITCH_A_SW31B_OFFSET = 10;
        constexpr   int SWITCH_A_SW31B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW31A = 0x200;
        constexpr   int SWITCH_A_SW31A_OFFSET = 9;
        constexpr   int SWITCH_A_SW31A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW3_WE = 0x100;
        constexpr   int SWITCH_A_SW3_WE_OFFSET = 8;
        constexpr   int SWITCH_A_SW3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW3B = 0x80;
        constexpr   int SWITCH_A_SW3B_OFFSET = 7;
        constexpr   int SWITCH_A_SW3B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW3A = 0x40;
        constexpr   int SWITCH_A_SW3A_OFFSET = 6;
        constexpr   int SWITCH_A_SW3A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW2_WE = 0x20;
        constexpr   int SWITCH_A_SW2_WE_OFFSET = 5;
        constexpr   int SWITCH_A_SW2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW2B = 0x10;
        constexpr   int SWITCH_A_SW2B_OFFSET = 4;
        constexpr   int SWITCH_A_SW2B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW2A = 0x8;
        constexpr   int SWITCH_A_SW2A_OFFSET = 3;
        constexpr   int SWITCH_A_SW2A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW1_WE = 0x4;
        constexpr   int SWITCH_A_SW1_WE_OFFSET = 2;
        constexpr   int SWITCH_A_SW1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW1B = 0x2;
        constexpr   int SWITCH_A_SW1B_OFFSET = 1;
        constexpr   int SWITCH_A_SW1B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW1A = 0x1;
        constexpr   int SWITCH_A_SW1A_OFFSET = 0;
        constexpr   int SWITCH_A_SW1A_RESET = 0x0;
        // Definitions for PD_RFC::SWITCH_B
        constexpr  XDB::REG_ADDR_TYPE SWITCH_B = 0xc;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW32_WE = 0x800;
        constexpr   int SWITCH_B_SW32_WE_OFFSET = 11;
        constexpr   int SWITCH_B_SW32_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW32B = 0x400;
        constexpr   int SWITCH_B_SW32B_OFFSET = 10;
        constexpr   int SWITCH_B_SW32B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW32A = 0x200;
        constexpr   int SWITCH_B_SW32A_OFFSET = 9;
        constexpr   int SWITCH_B_SW32A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW7_WE = 0x100;
        constexpr   int SWITCH_B_SW7_WE_OFFSET = 8;
        constexpr   int SWITCH_B_SW7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW7B = 0x80;
        constexpr   int SWITCH_B_SW7B_OFFSET = 7;
        constexpr   int SWITCH_B_SW7B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW7A = 0x40;
        constexpr   int SWITCH_B_SW7A_OFFSET = 6;
        constexpr   int SWITCH_B_SW7A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW6_WE = 0x20;
        constexpr   int SWITCH_B_SW6_WE_OFFSET = 5;
        constexpr   int SWITCH_B_SW6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW6B = 0x10;
        constexpr   int SWITCH_B_SW6B_OFFSET = 4;
        constexpr   int SWITCH_B_SW6B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW6A = 0x8;
        constexpr   int SWITCH_B_SW6A_OFFSET = 3;
        constexpr   int SWITCH_B_SW6A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW5_WE = 0x4;
        constexpr   int SWITCH_B_SW5_WE_OFFSET = 2;
        constexpr   int SWITCH_B_SW5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW5B = 0x2;
        constexpr   int SWITCH_B_SW5B_OFFSET = 1;
        constexpr   int SWITCH_B_SW5B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW5A = 0x1;
        constexpr   int SWITCH_B_SW5A_OFFSET = 0;
        constexpr   int SWITCH_B_SW5A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_C
        constexpr  XDB::REG_ADDR_TYPE SWITCH_C = 0xd;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW33_WE = 0x800;
        constexpr   int SWITCH_C_SW33_WE_OFFSET = 11;
        constexpr   int SWITCH_C_SW33_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW33B = 0x400;
        constexpr   int SWITCH_C_SW33B_OFFSET = 10;
        constexpr   int SWITCH_C_SW33B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW33A = 0x200;
        constexpr   int SWITCH_C_SW33A_OFFSET = 9;
        constexpr   int SWITCH_C_SW33A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW11_WE = 0x100;
        constexpr   int SWITCH_C_SW11_WE_OFFSET = 8;
        constexpr   int SWITCH_C_SW11_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW11B = 0x80;
        constexpr   int SWITCH_C_SW11B_OFFSET = 7;
        constexpr   int SWITCH_C_SW11B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW11A = 0x40;
        constexpr   int SWITCH_C_SW11A_OFFSET = 6;
        constexpr   int SWITCH_C_SW11A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW10_WE = 0x20;
        constexpr   int SWITCH_C_SW10_WE_OFFSET = 5;
        constexpr   int SWITCH_C_SW10_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW10B = 0x10;
        constexpr   int SWITCH_C_SW10B_OFFSET = 4;
        constexpr   int SWITCH_C_SW10B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW10A = 0x8;
        constexpr   int SWITCH_C_SW10A_OFFSET = 3;
        constexpr   int SWITCH_C_SW10A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW9_WE = 0x4;
        constexpr   int SWITCH_C_SW9_WE_OFFSET = 2;
        constexpr   int SWITCH_C_SW9_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW9B = 0x2;
        constexpr   int SWITCH_C_SW9B_OFFSET = 1;
        constexpr   int SWITCH_C_SW9B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW9A = 0x1;
        constexpr   int SWITCH_C_SW9A_OFFSET = 0;
        constexpr   int SWITCH_C_SW9A_RESET = 0x0;
        // Definitions for PD_RFC::SWITCH_D
        constexpr  XDB::REG_ADDR_TYPE SWITCH_D = 0xe;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW34_WE = 0x800;
        constexpr   int SWITCH_D_SW34_WE_OFFSET = 11;
        constexpr   int SWITCH_D_SW34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW34B = 0x400;
        constexpr   int SWITCH_D_SW34B_OFFSET = 10;
        constexpr   int SWITCH_D_SW34B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW34A = 0x200;
        constexpr   int SWITCH_D_SW34A_OFFSET = 9;
        constexpr   int SWITCH_D_SW34A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW15_WE = 0x100;
        constexpr   int SWITCH_D_SW15_WE_OFFSET = 8;
        constexpr   int SWITCH_D_SW15_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW15B = 0x80;
        constexpr   int SWITCH_D_SW15B_OFFSET = 7;
        constexpr   int SWITCH_D_SW15B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW15A = 0x40;
        constexpr   int SWITCH_D_SW15A_OFFSET = 6;
        constexpr   int SWITCH_D_SW15A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW14_WE = 0x20;
        constexpr   int SWITCH_D_SW14_WE_OFFSET = 5;
        constexpr   int SWITCH_D_SW14_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW14B = 0x10;
        constexpr   int SWITCH_D_SW14B_OFFSET = 4;
        constexpr   int SWITCH_D_SW14B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW14A = 0x8;
        constexpr   int SWITCH_D_SW14A_OFFSET = 3;
        constexpr   int SWITCH_D_SW14A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW13_WE = 0x4;
        constexpr   int SWITCH_D_SW13_WE_OFFSET = 2;
        constexpr   int SWITCH_D_SW13_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW13B = 0x2;
        constexpr   int SWITCH_D_SW13B_OFFSET = 1;
        constexpr   int SWITCH_D_SW13B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW13A = 0x1;
        constexpr   int SWITCH_D_SW13A_OFFSET = 0;
        constexpr   int SWITCH_D_SW13A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_E
        constexpr  XDB::REG_ADDR_TYPE SWITCH_E = 0xf;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_CHAN2_WE = 0x2000;
        constexpr   int SWITCH_E_CHAN2_WE_OFFSET = 13;
        constexpr   int SWITCH_E_CHAN2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW26B = 0x1000;
        constexpr   int SWITCH_E_SW26B_OFFSET = 12;
        constexpr   int SWITCH_E_SW26B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW26A = 0x800;
        constexpr   int SWITCH_E_SW26A_OFFSET = 11;
        constexpr   int SWITCH_E_SW26A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW25B = 0x400;
        constexpr   int SWITCH_E_SW25B_OFFSET = 10;
        constexpr   int SWITCH_E_SW25B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW25A = 0x200;
        constexpr   int SWITCH_E_SW25A_OFFSET = 9;
        constexpr   int SWITCH_E_SW25A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW8B = 0x100;
        constexpr   int SWITCH_E_SW8B_OFFSET = 8;
        constexpr   int SWITCH_E_SW8B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW8A = 0x80;
        constexpr   int SWITCH_E_SW8A_OFFSET = 7;
        constexpr   int SWITCH_E_SW8A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_CHAN1_WE = 0x40;
        constexpr   int SWITCH_E_CHAN1_WE_OFFSET = 6;
        constexpr   int SWITCH_E_CHAN1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW24B = 0x20;
        constexpr   int SWITCH_E_SW24B_OFFSET = 5;
        constexpr   int SWITCH_E_SW24B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW24A = 0x10;
        constexpr   int SWITCH_E_SW24A_OFFSET = 4;
        constexpr   int SWITCH_E_SW24A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW23B = 0x8;
        constexpr   int SWITCH_E_SW23B_OFFSET = 3;
        constexpr   int SWITCH_E_SW23B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW23A = 0x4;
        constexpr   int SWITCH_E_SW23A_OFFSET = 2;
        constexpr   int SWITCH_E_SW23A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW4B = 0x2;
        constexpr   int SWITCH_E_SW4B_OFFSET = 1;
        constexpr   int SWITCH_E_SW4B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW4A = 0x1;
        constexpr   int SWITCH_E_SW4A_OFFSET = 0;
        constexpr   int SWITCH_E_SW4A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_F
        constexpr  XDB::REG_ADDR_TYPE SWITCH_F = 0x10;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_CHAN4_WE = 0x2000;
        constexpr   int SWITCH_F_CHAN4_WE_OFFSET = 13;
        constexpr   int SWITCH_F_CHAN4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW30B = 0x1000;
        constexpr   int SWITCH_F_SW30B_OFFSET = 12;
        constexpr   int SWITCH_F_SW30B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW30A = 0x800;
        constexpr   int SWITCH_F_SW30A_OFFSET = 11;
        constexpr   int SWITCH_F_SW30A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW29B = 0x400;
        constexpr   int SWITCH_F_SW29B_OFFSET = 10;
        constexpr   int SWITCH_F_SW29B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW29A = 0x200;
        constexpr   int SWITCH_F_SW29A_OFFSET = 9;
        constexpr   int SWITCH_F_SW29A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW16B = 0x100;
        constexpr   int SWITCH_F_SW16B_OFFSET = 8;
        constexpr   int SWITCH_F_SW16B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW16A = 0x80;
        constexpr   int SWITCH_F_SW16A_OFFSET = 7;
        constexpr   int SWITCH_F_SW16A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_CHAN3_WE = 0x40;
        constexpr   int SWITCH_F_CHAN3_WE_OFFSET = 6;
        constexpr   int SWITCH_F_CHAN3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW28B = 0x20;
        constexpr   int SWITCH_F_SW28B_OFFSET = 5;
        constexpr   int SWITCH_F_SW28B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW28A = 0x10;
        constexpr   int SWITCH_F_SW28A_OFFSET = 4;
        constexpr   int SWITCH_F_SW28A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW27B = 0x8;
        constexpr   int SWITCH_F_SW27B_OFFSET = 3;
        constexpr   int SWITCH_F_SW27B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW27A = 0x4;
        constexpr   int SWITCH_F_SW27A_OFFSET = 2;
        constexpr   int SWITCH_F_SW27A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW12B = 0x2;
        constexpr   int SWITCH_F_SW12B_OFFSET = 1;
        constexpr   int SWITCH_F_SW12B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW12A = 0x1;
        constexpr   int SWITCH_F_SW12A_OFFSET = 0;
        constexpr   int SWITCH_F_SW12A_RESET = 0x1;
        // Definitions for PD_RFC::SWITCH_G
        constexpr  XDB::REG_ADDR_TYPE SWITCH_G = 0x11;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_MEASMUX_WE = 0x2000;
        constexpr   int SWITCH_G_MEASMUX_WE_OFFSET = 13;
        constexpr   int SWITCH_G_MEASMUX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SW22B = 0x1000;
        constexpr   int SWITCH_G_SW22B_OFFSET = 12;
        constexpr   int SWITCH_G_SW22B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SW22A = 0x800;
        constexpr   int SWITCH_G_SW22A_OFFSET = 11;
        constexpr   int SWITCH_G_SW22A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SW21B = 0x400;
        constexpr   int SWITCH_G_SW21B_OFFSET = 10;
        constexpr   int SWITCH_G_SW21B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SW21A = 0x200;
        constexpr   int SWITCH_G_SW21A_OFFSET = 9;
        constexpr   int SWITCH_G_SW21A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SW20B = 0x100;
        constexpr   int SWITCH_G_SW20B_OFFSET = 8;
        constexpr   int SWITCH_G_SW20B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SW20A = 0x80;
        constexpr   int SWITCH_G_SW20A_OFFSET = 7;
        constexpr   int SWITCH_G_SW20A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SRCMUX_WE = 0x40;
        constexpr   int SWITCH_G_SRCMUX_WE_OFFSET = 6;
        constexpr   int SWITCH_G_SRCMUX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SW19B = 0x20;
        constexpr   int SWITCH_G_SW19B_OFFSET = 5;
        constexpr   int SWITCH_G_SW19B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SW19A = 0x10;
        constexpr   int SWITCH_G_SW19A_OFFSET = 4;
        constexpr   int SWITCH_G_SW19A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SW18B = 0x8;
        constexpr   int SWITCH_G_SW18B_OFFSET = 3;
        constexpr   int SWITCH_G_SW18B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SW18A = 0x4;
        constexpr   int SWITCH_G_SW18A_OFFSET = 2;
        constexpr   int SWITCH_G_SW18A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SW17B = 0x2;
        constexpr   int SWITCH_G_SW17B_OFFSET = 1;
        constexpr   int SWITCH_G_SW17B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SW17A = 0x1;
        constexpr   int SWITCH_G_SW17A_OFFSET = 0;
        constexpr   int SWITCH_G_SW17A_RESET = 0x0;
        // Definitions for PD_RFC::DIGIPOT
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT = 0x12;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_P_WE = 0x4000;
        constexpr   int DIGIPOT_P_WE_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_DP_P = 0x3800;
        constexpr   int DIGIPOT_DP_P_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_DP_RDACBIT = 0x400;
        constexpr   int DIGIPOT_DP_RDACBIT_OFFSET = 10;
        constexpr   int DIGIPOT_DP_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_DP_WE = 0x200;
        constexpr   int DIGIPOT_DP_WE_OFFSET = 9;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_DP_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT_DP_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT_DP_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT_DP_SCALE = 0xff;
        constexpr   int DIGIPOT_DP_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT_DP_SCALE_RESET = 0x0;
        // Definitions for PD_RFC::ANA_MUX
        constexpr  XDB::REG_ADDR_TYPE ANA_MUX = 0x13;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_ANAMUX_C_WE = 0x4000;
        constexpr   int ANA_MUX_ANAMUX_C_WE_OFFSET = 14;
        constexpr   int ANA_MUX_ANAMUX_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_ANAMUX_EN_C = 0x2000;
        constexpr   int ANA_MUX_ANAMUX_EN_C_OFFSET = 13;
        constexpr   int ANA_MUX_ANAMUX_EN_C_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_ANAMUX_A_C = 0x1c00;
        constexpr   int ANA_MUX_ANAMUX_A_C_OFFSET = 10;
        constexpr   int ANA_MUX_ANAMUX_A_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_ANAMUX_B_WE = 0x200;
        constexpr   int ANA_MUX_ANAMUX_B_WE_OFFSET = 9;
        constexpr   int ANA_MUX_ANAMUX_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_ANAMUX_EN_B = 0x100;
        constexpr   int ANA_MUX_ANAMUX_EN_B_OFFSET = 8;
        constexpr   int ANA_MUX_ANAMUX_EN_B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_ANAMUX_A_B = 0xe0;
        constexpr   int ANA_MUX_ANAMUX_A_B_OFFSET = 5;
        constexpr   int ANA_MUX_ANAMUX_A_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_ANAMUX_A_WE = 0x10;
        constexpr   int ANA_MUX_ANAMUX_A_WE_OFFSET = 4;
        constexpr   int ANA_MUX_ANAMUX_A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_ANAMUX_EN_A = 0x8;
        constexpr   int ANA_MUX_ANAMUX_EN_A_OFFSET = 3;
        constexpr   int ANA_MUX_ANAMUX_EN_A_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_ANAMUX_A_A = 0x7;
        constexpr   int ANA_MUX_ANAMUX_A_A_OFFSET = 0;
        constexpr   int ANA_MUX_ANAMUX_A_A_RESET = 0x0;
        // Definitions for PD_RFC::UFM_EXTA
        constexpr  XDB::REG_ADDR_TYPE UFM_EXTA = 0x14;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_ADDR_WE = 0x40;
        constexpr   int UFM_EXTA_ADDR_WE_OFFSET = 6;
        constexpr   int UFM_EXTA_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_EXTA_ADDR = 0x3f;
        constexpr   int UFM_EXTA_ADDR_OFFSET = 0;
        constexpr   int UFM_EXTA_ADDR_RESET = 0x0;
        // End Module PD
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("RF");
            // Module PD
            myRegs.add(new XDB::RegisterInfo("ADC_CONF", ADC_CONF, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT", ADC_DAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ANA_MUX", ANA_MUX, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ANA_MUX_ANAMUX_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(ANA_MUX_ANAMUX_B_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(ANA_MUX_ANAMUX_A_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("ATTEN", ATTEN, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ATTEN_SEL_WE), static_cast<unsigned int>(ATTEN_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_DAT_WE), static_cast<unsigned int>(ATTEN_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT", DIGIPOT, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(DIGIPOT_P_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(DIGIPOT_DP_WE), static_cast<unsigned int>(0x1ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY", INVENTORY, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_1", PWR_ENA_1, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_1_PWR15_WE), static_cast<unsigned int>(PWR_ENA_1_PWR15),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_PWR14_WE), static_cast<unsigned int>(PWR_ENA_1_PWR14),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_PWR13_WE), static_cast<unsigned int>(PWR_ENA_1_PWR13),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_PWR12_WE), static_cast<unsigned int>(PWR_ENA_1_PWR12),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_PWR11_WE), static_cast<unsigned int>(PWR_ENA_1_PWR11), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_2", PWR_ENA_2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_2_PWR10_WE), static_cast<unsigned int>(PWR_ENA_2_PWR10),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_PWR9_WE), static_cast<unsigned int>(PWR_ENA_2_PWR9),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_PWR8_WE), static_cast<unsigned int>(PWR_ENA_2_PWR8),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_PWR7_WE), static_cast<unsigned int>(PWR_ENA_2_PWR7),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_PWR6_WE), static_cast<unsigned int>(PWR_ENA_2_PWR6),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_PWR5_WE), static_cast<unsigned int>(PWR_ENA_2_PWR5),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_PWR4_WE), static_cast<unsigned int>(PWR_ENA_2_PWR4),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_PWR3_WE), static_cast<unsigned int>(PWR_ENA_2_PWR3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_3", PWR_ENA_3, 0, 0xf),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_3_PWR2_WE), static_cast<unsigned int>(PWR_ENA_3_PWR2),
                           "WE", static_cast<unsigned int>(PWR_ENA_3_PWR1_WE), static_cast<unsigned int>(PWR_ENA_3_PWR1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RESET", REV_RESET, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RESET_RESET), static_cast<unsigned int>(REV_RESET_RESET),
                           "WE", static_cast<unsigned int>(REV_RESET_UFMCLK_WE), static_cast<unsigned int>(REV_RESET_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_A", SWITCH_A, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_A_SW31_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_A_SW3_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_A_SW2_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_A_SW1_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_B", SWITCH_B, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_B_SW32_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_B_SW7_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_B_SW6_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_B_SW5_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_C", SWITCH_C, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_C_SW33_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_C_SW11_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_C_SW10_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_C_SW9_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_D", SWITCH_D, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_D_SW34_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_D_SW15_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH_D_SW14_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH_D_SW13_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_E", SWITCH_E, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_E_CHAN2_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_E_CHAN1_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_F", SWITCH_F, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_F_CHAN4_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_F_CHAN3_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_G", SWITCH_G, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_G_MEASMUX_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_G_SRCMUX_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST", TEST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_EXTA", UFM_EXTA, 0, 0x7f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(UFM_EXTA_ADDR_WE), static_cast<unsigned int>(0x3f), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT", UFM_RDAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SETUP", UFM_SETUP, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SETUP_RD_REQ), static_cast<unsigned int>(UFM_SETUP_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_WR_REQ), static_cast<unsigned int>(UFM_SETUP_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_ER_REQ), static_cast<unsigned int>(UFM_SETUP_ER_REQ),
                           "WE", static_cast<unsigned int>(UFM_SETUP_ADDR_WE), static_cast<unsigned int>(0x3ff), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT", UFM_WDAT, 0, 0xffff));
        }
#endif // INSTALL_REGTABLE
      } // End RF

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        RF::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace MOD_ONLY
  } // namespace XS_MMWBRICK
} // namespace LTXC

#endif   // end of file
