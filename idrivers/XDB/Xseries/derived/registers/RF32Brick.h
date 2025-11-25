#if !defined(_PHX_RF32_BRICK_H_)
#define _PHX_RF32_BRICK_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace PHX_RF32_BRICK {
    namespace BIG {
      namespace MSB { 
     // Begin Module MSB
        // Definitions for MSB_MSB::BDID
        constexpr  XDB::REG_ADDR_TYPE BDID = 0x0;
        constexpr   XDB::REG_MASK_TYPE BDID_MANUFACTURER = 0x4000;
        constexpr   int BDID_MANUFACTURER_OFFSET = 14;
        constexpr   int BDID_MANUFACTURER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BDID_BOARD_ID = 0x3fff;
        constexpr   int BDID_BOARD_ID_OFFSET = 0;
        constexpr   int BDID_BOARD_ID_RESET = 0x4eb;
        // Definitions for MSB_MSB::EEPROM_REV
        constexpr  XDB::REG_ADDR_TYPE EEPROM_REV = 0x1;
        constexpr   XDB::REG_MASK_TYPE EEPROM_REV_FPGA_REV = 0xff00;
        constexpr   int EEPROM_REV_FPGA_REV_OFFSET = 8;
        constexpr   int EEPROM_REV_FPGA_REV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EEPROM_REV_BRD_I2C_RD_DAT = 0x80;
        constexpr   int EEPROM_REV_BRD_I2C_RD_DAT_OFFSET = 7;
        constexpr   int EEPROM_REV_BRD_I2C_RD_DAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EEPROM_REV_BRD_I2C_WR_EN = 0x4;
        constexpr   int EEPROM_REV_BRD_I2C_WR_EN_OFFSET = 2;
        constexpr   int EEPROM_REV_BRD_I2C_WR_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EEPROM_REV_BRD_I2C_SCLK = 0x2;
        constexpr   int EEPROM_REV_BRD_I2C_SCLK_OFFSET = 1;
        constexpr   int EEPROM_REV_BRD_I2C_SCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EEPROM_REV_BRD_I2C_WR_DAT = 0x1;
        constexpr   int EEPROM_REV_BRD_I2C_WR_DAT_OFFSET = 0;
        constexpr   int EEPROM_REV_BRD_I2C_WR_DAT_RESET = 0x0;
        // Definitions for MSB_MSB::BRD_CSR
        constexpr  XDB::REG_ADDR_TYPE BRD_CSR = 0x9;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_MSB_FPGA_RST = 0x8000;
        constexpr   int BRD_CSR_MSB_FPGA_RST_OFFSET = 15;
        constexpr   int BRD_CSR_MSB_FPGA_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BRD_CSR_ALL_MOD_RST = 0x1;
        constexpr   int BRD_CSR_ALL_MOD_RST_OFFSET = 0;
        constexpr   int BRD_CSR_ALL_MOD_RST_RESET = 0x0;
        // Definitions for MSB_MSB::MOD0_EEPROM
        constexpr  XDB::REG_ADDR_TYPE MOD0_EEPROM = 0x10;
        constexpr   XDB::REG_MASK_TYPE MOD0_EEPROM_M0I2CRDAT = 0x80;
        constexpr   int MOD0_EEPROM_M0I2CRDAT_OFFSET = 7;
        constexpr   int MOD0_EEPROM_M0I2CRDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD0_EEPROM_M0I2CSCLK = 0x2;
        constexpr   int MOD0_EEPROM_M0I2CSCLK_OFFSET = 1;
        constexpr   int MOD0_EEPROM_M0I2CSCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD0_EEPROM_M0I2CWDAT = 0x1;
        constexpr   int MOD0_EEPROM_M0I2CWDAT_OFFSET = 0;
        constexpr   int MOD0_EEPROM_M0I2CWDAT_RESET = 0x0;
        // Definitions for MSB_MSB::MOD1_EEPROM
        constexpr  XDB::REG_ADDR_TYPE MOD1_EEPROM = 0x11;
        constexpr   XDB::REG_MASK_TYPE MOD1_EEPROM_M1I2CRDAT = 0x80;
        constexpr   int MOD1_EEPROM_M1I2CRDAT_OFFSET = 7;
        constexpr   int MOD1_EEPROM_M1I2CRDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD1_EEPROM_M1I2CSCLK = 0x2;
        constexpr   int MOD1_EEPROM_M1I2CSCLK_OFFSET = 1;
        constexpr   int MOD1_EEPROM_M1I2CSCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD1_EEPROM_M1I2CWDAT = 0x1;
        constexpr   int MOD1_EEPROM_M1I2CWDAT_OFFSET = 0;
        constexpr   int MOD1_EEPROM_M1I2CWDAT_RESET = 0x0;
        // Definitions for MSB_MSB::MOD2_EEPROM
        constexpr  XDB::REG_ADDR_TYPE MOD2_EEPROM = 0x12;
        constexpr   XDB::REG_MASK_TYPE MOD2_EEPROM_M2I2CRDAT = 0x80;
        constexpr   int MOD2_EEPROM_M2I2CRDAT_OFFSET = 7;
        constexpr   int MOD2_EEPROM_M2I2CRDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD2_EEPROM_M2I2CSCLK = 0x2;
        constexpr   int MOD2_EEPROM_M2I2CSCLK_OFFSET = 1;
        constexpr   int MOD2_EEPROM_M2I2CSCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD2_EEPROM_M2I2CWDAT = 0x1;
        constexpr   int MOD2_EEPROM_M2I2CWDAT_OFFSET = 0;
        constexpr   int MOD2_EEPROM_M2I2CWDAT_RESET = 0x0;
        // Definitions for MSB_MSB::MOD3_EEPROM
        constexpr  XDB::REG_ADDR_TYPE MOD3_EEPROM = 0x13;
        constexpr   XDB::REG_MASK_TYPE MOD3_EEPROM_M3I2CRDAT = 0x80;
        constexpr   int MOD3_EEPROM_M3I2CRDAT_OFFSET = 7;
        constexpr   int MOD3_EEPROM_M3I2CRDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD3_EEPROM_M3I2CSCLK = 0x2;
        constexpr   int MOD3_EEPROM_M3I2CSCLK_OFFSET = 1;
        constexpr   int MOD3_EEPROM_M3I2CSCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD3_EEPROM_M3I2CWDAT = 0x1;
        constexpr   int MOD3_EEPROM_M3I2CWDAT_OFFSET = 0;
        constexpr   int MOD3_EEPROM_M3I2CWDAT_RESET = 0x0;
        // Definitions for MSB_MSB::MOD4_EEPROM
        constexpr  XDB::REG_ADDR_TYPE MOD4_EEPROM = 0x14;
        constexpr   XDB::REG_MASK_TYPE MOD4_EEPROM_M4I2CRDAT = 0x80;
        constexpr   int MOD4_EEPROM_M4I2CRDAT_OFFSET = 7;
        constexpr   int MOD4_EEPROM_M4I2CRDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD4_EEPROM_M4I2CSCLK = 0x2;
        constexpr   int MOD4_EEPROM_M4I2CSCLK_OFFSET = 1;
        constexpr   int MOD4_EEPROM_M4I2CSCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD4_EEPROM_M4I2CWDAT = 0x1;
        constexpr   int MOD4_EEPROM_M4I2CWDAT_OFFSET = 0;
        constexpr   int MOD4_EEPROM_M4I2CWDAT_RESET = 0x0;
        // Definitions for MSB_MSB::MOD5_EEPROM
        constexpr  XDB::REG_ADDR_TYPE MOD5_EEPROM = 0x15;
        constexpr   XDB::REG_MASK_TYPE MOD5_EEPROM_M5I2CRDAT = 0x80;
        constexpr   int MOD5_EEPROM_M5I2CRDAT_OFFSET = 7;
        constexpr   int MOD5_EEPROM_M5I2CRDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD5_EEPROM_M5I2CSCLK = 0x2;
        constexpr   int MOD5_EEPROM_M5I2CSCLK_OFFSET = 1;
        constexpr   int MOD5_EEPROM_M5I2CSCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD5_EEPROM_M5I2CWDAT = 0x1;
        constexpr   int MOD5_EEPROM_M5I2CWDAT_OFFSET = 0;
        constexpr   int MOD5_EEPROM_M5I2CWDAT_RESET = 0x0;
        // Definitions for MSB_MSB::MOD6_EEPROM
        constexpr  XDB::REG_ADDR_TYPE MOD6_EEPROM = 0x16;
        constexpr   XDB::REG_MASK_TYPE MOD6_EEPROM_M6I2CRDAT = 0x80;
        constexpr   int MOD6_EEPROM_M6I2CRDAT_OFFSET = 7;
        constexpr   int MOD6_EEPROM_M6I2CRDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD6_EEPROM_M6I2CSCLK = 0x2;
        constexpr   int MOD6_EEPROM_M6I2CSCLK_OFFSET = 1;
        constexpr   int MOD6_EEPROM_M6I2CSCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD6_EEPROM_M6I2CWDAT = 0x1;
        constexpr   int MOD6_EEPROM_M6I2CWDAT_OFFSET = 0;
        constexpr   int MOD6_EEPROM_M6I2CWDAT_RESET = 0x0;
        // Definitions for MSB_MSB::MOD7_EEPROM
        constexpr  XDB::REG_ADDR_TYPE MOD7_EEPROM = 0x17;
        constexpr   XDB::REG_MASK_TYPE MOD7_EEPROM_M7I2CRDAT = 0x80;
        constexpr   int MOD7_EEPROM_M7I2CRDAT_OFFSET = 7;
        constexpr   int MOD7_EEPROM_M7I2CRDAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD7_EEPROM_M7I2CSCLK = 0x2;
        constexpr   int MOD7_EEPROM_M7I2CSCLK_OFFSET = 1;
        constexpr   int MOD7_EEPROM_M7I2CSCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD7_EEPROM_M7I2CWDAT = 0x1;
        constexpr   int MOD7_EEPROM_M7I2CWDAT_OFFSET = 0;
        constexpr   int MOD7_EEPROM_M7I2CWDAT_RESET = 0x0;
        // Definitions for MSB_MSB::TEST
        constexpr  XDB::REG_ADDR_TYPE TEST = 0x20;
        constexpr   XDB::REG_MASK_TYPE TEST_TEST = 0xffff;
        constexpr   int TEST_TEST_OFFSET = 0;
        constexpr   int TEST_TEST_RESET = 0x0;
        // Definitions for MSB_MSB::SWITCH0
        constexpr  XDB::REG_ADDR_TYPE SWITCH0 = 0x30;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_ANA_MOD_A_WE = 0x8000;
        constexpr   int SWITCH0_CTRL_ANA_MOD_A_WE_OFFSET = 15;
        constexpr   int SWITCH0_CTRL_ANA_MOD_A_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_ANA_MOD_A = 0x4000;
        constexpr   int SWITCH0_CTRL_ANA_MOD_A_OFFSET = 14;
        constexpr   int SWITCH0_CTRL_ANA_MOD_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_ANA_MOD_B_WE = 0x2000;
        constexpr   int SWITCH0_CTRL_ANA_MOD_B_WE_OFFSET = 13;
        constexpr   int SWITCH0_CTRL_ANA_MOD_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_ANA_MOD_B = 0x1000;
        constexpr   int SWITCH0_CTRL_ANA_MOD_B_OFFSET = 12;
        constexpr   int SWITCH0_CTRL_ANA_MOD_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_DIG1_USER_COAX_BA_WE = 0x800;
        constexpr   int SWITCH0_CTRL_DIG1_USER_COAX_BA_WE_OFFSET = 11;
        constexpr   int SWITCH0_CTRL_DIG1_USER_COAX_BA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_DIG1_USER_COAX_BA = 0x400;
        constexpr   int SWITCH0_CTRL_DIG1_USER_COAX_BA_OFFSET = 10;
        constexpr   int SWITCH0_CTRL_DIG1_USER_COAX_BA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_DIG2_USER_COAX_BA_WE = 0x200;
        constexpr   int SWITCH0_CTRL_DIG2_USER_COAX_BA_WE_OFFSET = 9;
        constexpr   int SWITCH0_CTRL_DIG2_USER_COAX_BA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_DIG2_USER_COAX_BA = 0x100;
        constexpr   int SWITCH0_CTRL_DIG2_USER_COAX_BA_OFFSET = 8;
        constexpr   int SWITCH0_CTRL_DIG2_USER_COAX_BA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_DIG1_SYS_COAX_AB_WE = 0x80;
        constexpr   int SWITCH0_CTRL_DIG1_SYS_COAX_AB_WE_OFFSET = 7;
        constexpr   int SWITCH0_CTRL_DIG1_SYS_COAX_AB_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_DIG1_SYS_COAX_AB = 0x40;
        constexpr   int SWITCH0_CTRL_DIG1_SYS_COAX_AB_OFFSET = 6;
        constexpr   int SWITCH0_CTRL_DIG1_SYS_COAX_AB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_DIG2_SYS_COAX_AB_WE = 0x20;
        constexpr   int SWITCH0_CTRL_DIG2_SYS_COAX_AB_WE_OFFSET = 5;
        constexpr   int SWITCH0_CTRL_DIG2_SYS_COAX_AB_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_DIG2_SYS_COAX_AB = 0x10;
        constexpr   int SWITCH0_CTRL_DIG2_SYS_COAX_AB_OFFSET = 4;
        constexpr   int SWITCH0_CTRL_DIG2_SYS_COAX_AB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_DIG3_SYS_COAX_AB_WE = 0x8;
        constexpr   int SWITCH0_CTRL_DIG3_SYS_COAX_AB_WE_OFFSET = 3;
        constexpr   int SWITCH0_CTRL_DIG3_SYS_COAX_AB_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_DIG3_SYS_COAX_AB = 0x4;
        constexpr   int SWITCH0_CTRL_DIG3_SYS_COAX_AB_OFFSET = 2;
        constexpr   int SWITCH0_CTRL_DIG3_SYS_COAX_AB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_DIG4_SYS_COAX_AB_WE = 0x2;
        constexpr   int SWITCH0_CTRL_DIG4_SYS_COAX_AB_WE_OFFSET = 1;
        constexpr   int SWITCH0_CTRL_DIG4_SYS_COAX_AB_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_DIG4_SYS_COAX_AB = 0x1;
        constexpr   int SWITCH0_CTRL_DIG4_SYS_COAX_AB_OFFSET = 0;
        constexpr   int SWITCH0_CTRL_DIG4_SYS_COAX_AB_RESET = 0x0;
        // Definitions for MSB_MSB::SWITCH1
        constexpr  XDB::REG_ADDR_TYPE SWITCH1 = 0x31;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_PMD_I_WE = 0x800;
        constexpr   int SWITCH1_CTRL_PMD_I_WE_OFFSET = 11;
        constexpr   int SWITCH1_CTRL_PMD_I_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_PMD_I_V2 = 0x400;
        constexpr   int SWITCH1_CTRL_PMD_I_V2_OFFSET = 10;
        constexpr   int SWITCH1_CTRL_PMD_I_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_PMD_I_V1 = 0x200;
        constexpr   int SWITCH1_CTRL_PMD_I_V1_OFFSET = 9;
        constexpr   int SWITCH1_CTRL_PMD_I_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_PMC_I_WE = 0x100;
        constexpr   int SWITCH1_CTRL_PMC_I_WE_OFFSET = 8;
        constexpr   int SWITCH1_CTRL_PMC_I_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_PMC_I_V2 = 0x80;
        constexpr   int SWITCH1_CTRL_PMC_I_V2_OFFSET = 7;
        constexpr   int SWITCH1_CTRL_PMC_I_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_PMC_I_V1 = 0x40;
        constexpr   int SWITCH1_CTRL_PMC_I_V1_OFFSET = 6;
        constexpr   int SWITCH1_CTRL_PMC_I_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_PMB_I_WE = 0x20;
        constexpr   int SWITCH1_CTRL_PMB_I_WE_OFFSET = 5;
        constexpr   int SWITCH1_CTRL_PMB_I_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_PMB_I_V2 = 0x10;
        constexpr   int SWITCH1_CTRL_PMB_I_V2_OFFSET = 4;
        constexpr   int SWITCH1_CTRL_PMB_I_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_PMB_I_V1 = 0x8;
        constexpr   int SWITCH1_CTRL_PMB_I_V1_OFFSET = 3;
        constexpr   int SWITCH1_CTRL_PMB_I_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_PMA_I_WE = 0x4;
        constexpr   int SWITCH1_CTRL_PMA_I_WE_OFFSET = 2;
        constexpr   int SWITCH1_CTRL_PMA_I_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_PMA_I_V2 = 0x2;
        constexpr   int SWITCH1_CTRL_PMA_I_V2_OFFSET = 1;
        constexpr   int SWITCH1_CTRL_PMA_I_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_PMA_I_V1 = 0x1;
        constexpr   int SWITCH1_CTRL_PMA_I_V1_OFFSET = 0;
        constexpr   int SWITCH1_CTRL_PMA_I_V1_RESET = 0x0;
        // Definitions for MSB_MSB::SWITCH2
        constexpr  XDB::REG_ADDR_TYPE SWITCH2 = 0x32;
        constexpr   XDB::REG_MASK_TYPE SWITCH2_CTRL_PMD_O_WE = 0x800;
        constexpr   int SWITCH2_CTRL_PMD_O_WE_OFFSET = 11;
        constexpr   int SWITCH2_CTRL_PMD_O_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH2_CTRL_PMD_O_V2 = 0x400;
        constexpr   int SWITCH2_CTRL_PMD_O_V2_OFFSET = 10;
        constexpr   int SWITCH2_CTRL_PMD_O_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH2_CTRL_PMD_O_V1 = 0x200;
        constexpr   int SWITCH2_CTRL_PMD_O_V1_OFFSET = 9;
        constexpr   int SWITCH2_CTRL_PMD_O_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH2_CTRL_PMC_O_WE = 0x100;
        constexpr   int SWITCH2_CTRL_PMC_O_WE_OFFSET = 8;
        constexpr   int SWITCH2_CTRL_PMC_O_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH2_CTRL_PMC_O_V2 = 0x80;
        constexpr   int SWITCH2_CTRL_PMC_O_V2_OFFSET = 7;
        constexpr   int SWITCH2_CTRL_PMC_O_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH2_CTRL_PMC_O_V1 = 0x40;
        constexpr   int SWITCH2_CTRL_PMC_O_V1_OFFSET = 6;
        constexpr   int SWITCH2_CTRL_PMC_O_V1_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH2_CTRL_PMB_O_WE = 0x20;
        constexpr   int SWITCH2_CTRL_PMB_O_WE_OFFSET = 5;
        constexpr   int SWITCH2_CTRL_PMB_O_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH2_CTRL_PMB_O_V2 = 0x10;
        constexpr   int SWITCH2_CTRL_PMB_O_V2_OFFSET = 4;
        constexpr   int SWITCH2_CTRL_PMB_O_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH2_CTRL_PMB_O_V1 = 0x8;
        constexpr   int SWITCH2_CTRL_PMB_O_V1_OFFSET = 3;
        constexpr   int SWITCH2_CTRL_PMB_O_V1_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH2_CTRL_PMA_O_WE = 0x4;
        constexpr   int SWITCH2_CTRL_PMA_O_WE_OFFSET = 2;
        constexpr   int SWITCH2_CTRL_PMA_O_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH2_CTRL_PMA_O_V2 = 0x2;
        constexpr   int SWITCH2_CTRL_PMA_O_V2_OFFSET = 1;
        constexpr   int SWITCH2_CTRL_PMA_O_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH2_CTRL_PMA_O_V1 = 0x1;
        constexpr   int SWITCH2_CTRL_PMA_O_V1_OFFSET = 0;
        constexpr   int SWITCH2_CTRL_PMA_O_V1_RESET = 0x1;
        // Definitions for MSB_MSB::SWITCH3
        constexpr  XDB::REG_ADDR_TYPE SWITCH3 = 0x33;
        constexpr   XDB::REG_MASK_TYPE SWITCH3_RF32MSB_POWER_10V_WE = 0x2000;
        constexpr   int SWITCH3_RF32MSB_POWER_10V_WE_OFFSET = 13;
        constexpr   int SWITCH3_RF32MSB_POWER_10V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH3_RF32MSB_POWER_10V = 0x1000;
        constexpr   int SWITCH3_RF32MSB_POWER_10V_OFFSET = 12;
        constexpr   int SWITCH3_RF32MSB_POWER_10V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH3_ANALOG_MSEL_3_WE = 0x80;
        constexpr   int SWITCH3_ANALOG_MSEL_3_WE_OFFSET = 7;
        constexpr   int SWITCH3_ANALOG_MSEL_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH3_ANALOG_MSEL_3 = 0x40;
        constexpr   int SWITCH3_ANALOG_MSEL_3_OFFSET = 6;
        constexpr   int SWITCH3_ANALOG_MSEL_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH3_ANALOG_MSEL_2_WE = 0x20;
        constexpr   int SWITCH3_ANALOG_MSEL_2_WE_OFFSET = 5;
        constexpr   int SWITCH3_ANALOG_MSEL_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH3_ANALOG_MSEL_2 = 0x10;
        constexpr   int SWITCH3_ANALOG_MSEL_2_OFFSET = 4;
        constexpr   int SWITCH3_ANALOG_MSEL_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH3_ANALOG_MSEL_1_WE = 0x8;
        constexpr   int SWITCH3_ANALOG_MSEL_1_WE_OFFSET = 3;
        constexpr   int SWITCH3_ANALOG_MSEL_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH3_ANALOG_MSEL_1 = 0x4;
        constexpr   int SWITCH3_ANALOG_MSEL_1_OFFSET = 2;
        constexpr   int SWITCH3_ANALOG_MSEL_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH3_ANALOG_MSEL_0_WE = 0x2;
        constexpr   int SWITCH3_ANALOG_MSEL_0_WE_OFFSET = 1;
        constexpr   int SWITCH3_ANALOG_MSEL_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH3_ANALOG_MSEL_0 = 0x1;
        constexpr   int SWITCH3_ANALOG_MSEL_0_OFFSET = 0;
        constexpr   int SWITCH3_ANALOG_MSEL_0_RESET = 0x0;
        // Definitions for MSB_MSB::SWITCH4
        constexpr  XDB::REG_ADDR_TYPE SWITCH4 = 0x34;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMD_WE = 0x8000;
        constexpr   int SWITCH4_CTRL_PMD_WE_OFFSET = 15;
        constexpr   int SWITCH4_CTRL_PMD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMD_I_GAIN = 0x4000;
        constexpr   int SWITCH4_CTRL_PMD_I_GAIN_OFFSET = 14;
        constexpr   int SWITCH4_CTRL_PMD_I_GAIN_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMD_RLY_OP = 0x2000;
        constexpr   int SWITCH4_CTRL_PMD_RLY_OP_OFFSET = 13;
        constexpr   int SWITCH4_CTRL_PMD_RLY_OP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMD_RLY_GAL = 0x1000;
        constexpr   int SWITCH4_CTRL_PMD_RLY_GAL_OFFSET = 12;
        constexpr   int SWITCH4_CTRL_PMD_RLY_GAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMC_WE = 0x800;
        constexpr   int SWITCH4_CTRL_PMC_WE_OFFSET = 11;
        constexpr   int SWITCH4_CTRL_PMC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMC_I_GAIN = 0x400;
        constexpr   int SWITCH4_CTRL_PMC_I_GAIN_OFFSET = 10;
        constexpr   int SWITCH4_CTRL_PMC_I_GAIN_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMC_RLY_OP = 0x200;
        constexpr   int SWITCH4_CTRL_PMC_RLY_OP_OFFSET = 9;
        constexpr   int SWITCH4_CTRL_PMC_RLY_OP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMC_RLY_GAL = 0x100;
        constexpr   int SWITCH4_CTRL_PMC_RLY_GAL_OFFSET = 8;
        constexpr   int SWITCH4_CTRL_PMC_RLY_GAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMB_WE = 0x80;
        constexpr   int SWITCH4_CTRL_PMB_WE_OFFSET = 7;
        constexpr   int SWITCH4_CTRL_PMB_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMB_I_GAIN = 0x40;
        constexpr   int SWITCH4_CTRL_PMB_I_GAIN_OFFSET = 6;
        constexpr   int SWITCH4_CTRL_PMB_I_GAIN_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMB_RLY_OP = 0x20;
        constexpr   int SWITCH4_CTRL_PMB_RLY_OP_OFFSET = 5;
        constexpr   int SWITCH4_CTRL_PMB_RLY_OP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMB_RLY_GAL = 0x10;
        constexpr   int SWITCH4_CTRL_PMB_RLY_GAL_OFFSET = 4;
        constexpr   int SWITCH4_CTRL_PMB_RLY_GAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMA_WE = 0x8;
        constexpr   int SWITCH4_CTRL_PMA_WE_OFFSET = 3;
        constexpr   int SWITCH4_CTRL_PMA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMA_I_GAIN = 0x4;
        constexpr   int SWITCH4_CTRL_PMA_I_GAIN_OFFSET = 2;
        constexpr   int SWITCH4_CTRL_PMA_I_GAIN_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMA_RLY_OP = 0x2;
        constexpr   int SWITCH4_CTRL_PMA_RLY_OP_OFFSET = 1;
        constexpr   int SWITCH4_CTRL_PMA_RLY_OP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMA_RLY_GAL = 0x1;
        constexpr   int SWITCH4_CTRL_PMA_RLY_GAL_OFFSET = 0;
        constexpr   int SWITCH4_CTRL_PMA_RLY_GAL_RESET = 0x0;
        // Definitions for MSB_MSB::JTAG_OVER
        constexpr  XDB::REG_ADDR_TYPE JTAG_OVER = 0x38;
        constexpr   XDB::REG_MASK_TYPE JTAG_OVER_ENA = 0x80;
        constexpr   int JTAG_OVER_ENA_OFFSET = 7;
        constexpr   int JTAG_OVER_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_OVER_TDI = 0x8;
        constexpr   int JTAG_OVER_TDI_OFFSET = 3;
        constexpr   int JTAG_OVER_TDI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_OVER_TDO = 0x4;
        constexpr   int JTAG_OVER_TDO_OFFSET = 2;
        constexpr   int JTAG_OVER_TDO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_OVER_TMS = 0x2;
        constexpr   int JTAG_OVER_TMS_OFFSET = 1;
        constexpr   int JTAG_OVER_TMS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE JTAG_OVER_TCK = 0x1;
        constexpr   int JTAG_OVER_TCK_OFFSET = 0;
        constexpr   int JTAG_OVER_TCK_RESET = 0x0;
        // Definitions for MSB_MSB::ADC_CONFIG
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
        // Definitions for MSB_MSB::ADC_DATA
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
        // Definitions for MSB_MSB::TEST_REG2
        constexpr  XDB::REG_ADDR_TYPE TEST_REG2 = 0x51;
        constexpr   XDB::REG_MASK_TYPE TEST_REG2_TR2 = 0xffff;
        constexpr   int TEST_REG2_TR2_OFFSET = 0;
        constexpr   int TEST_REG2_TR2_RESET = 0x0;
        // Definitions for MSB_MSB::TEST_REG3
        constexpr  XDB::REG_ADDR_TYPE TEST_REG3 = 0x52;
        constexpr   XDB::REG_MASK_TYPE TEST_REG3_TR3 = 0xffff;
        constexpr   int TEST_REG3_TR3_OFFSET = 0;
        constexpr   int TEST_REG3_TR3_RESET = 0x0;
        // Definitions for MSB_MSB::TEST_REG4
        constexpr  XDB::REG_ADDR_TYPE TEST_REG4 = 0x54;
        constexpr   XDB::REG_MASK_TYPE TEST_REG4_TR4 = 0xffff;
        constexpr   int TEST_REG4_TR4_OFFSET = 0;
        constexpr   int TEST_REG4_TR4_RESET = 0x0;
        // Definitions for MSB_MSB::TEST_REG5
        constexpr  XDB::REG_ADDR_TYPE TEST_REG5 = 0x58;
        constexpr   XDB::REG_MASK_TYPE TEST_REG5_TR5 = 0xffff;
        constexpr   int TEST_REG5_TR5_OFFSET = 0;
        constexpr   int TEST_REG5_TR5_RESET = 0x0;
        // Definitions for MSB_MSB::MOD0_CLKCNTV
        constexpr  XDB::REG_ADDR_TYPE MOD0_CLKCNTV = 0xc0;
        constexpr   XDB::REG_MASK_TYPE MOD0_CLKCNTV_MOD0_CLKCNTV = 0xffff;
        constexpr   int MOD0_CLKCNTV_MOD0_CLKCNTV_OFFSET = 0;
        constexpr   int MOD0_CLKCNTV_MOD0_CLKCNTV_RESET = 0x1964;
        // Definitions for MSB_MSB::MOD1_CLKCNTV
        constexpr  XDB::REG_ADDR_TYPE MOD1_CLKCNTV = 0xc1;
        constexpr   XDB::REG_MASK_TYPE MOD1_CLKCNTV_MOD1_CLKCNTV = 0xffff;
        constexpr   int MOD1_CLKCNTV_MOD1_CLKCNTV_OFFSET = 0;
        constexpr   int MOD1_CLKCNTV_MOD1_CLKCNTV_RESET = 0x1964;
        // Definitions for MSB_MSB::MOD2_CLKCNTV
        constexpr  XDB::REG_ADDR_TYPE MOD2_CLKCNTV = 0xc2;
        constexpr   XDB::REG_MASK_TYPE MOD2_CLKCNTV_MOD2_CLKCNTV = 0xffff;
        constexpr   int MOD2_CLKCNTV_MOD2_CLKCNTV_OFFSET = 0;
        constexpr   int MOD2_CLKCNTV_MOD2_CLKCNTV_RESET = 0x1964;
        // Definitions for MSB_MSB::MOD3_CLKCNTV
        constexpr  XDB::REG_ADDR_TYPE MOD3_CLKCNTV = 0xc3;
        constexpr   XDB::REG_MASK_TYPE MOD3_CLKCNTV_MOD3_CLKCNTV = 0xffff;
        constexpr   int MOD3_CLKCNTV_MOD3_CLKCNTV_OFFSET = 0;
        constexpr   int MOD3_CLKCNTV_MOD3_CLKCNTV_RESET = 0x1964;
        // Definitions for MSB_MSB::MOD4_CLKCNTV
        constexpr  XDB::REG_ADDR_TYPE MOD4_CLKCNTV = 0xc4;
        constexpr   XDB::REG_MASK_TYPE MOD4_CLKCNTV_MOD4_CLKCNTV = 0xffff;
        constexpr   int MOD4_CLKCNTV_MOD4_CLKCNTV_OFFSET = 0;
        constexpr   int MOD4_CLKCNTV_MOD4_CLKCNTV_RESET = 0x1964;
        // Definitions for MSB_MSB::MOD5_CLKCNTV
        constexpr  XDB::REG_ADDR_TYPE MOD5_CLKCNTV = 0xc5;
        constexpr   XDB::REG_MASK_TYPE MOD5_CLKCNTV_MOD5_CLKCNTV = 0xffff;
        constexpr   int MOD5_CLKCNTV_MOD5_CLKCNTV_OFFSET = 0;
        constexpr   int MOD5_CLKCNTV_MOD5_CLKCNTV_RESET = 0x1964;
        // Definitions for MSB_MSB::MOD6_CLKCNTV
        constexpr  XDB::REG_ADDR_TYPE MOD6_CLKCNTV = 0xc6;
        constexpr   XDB::REG_MASK_TYPE MOD6_CLKCNTV_MOD6_CLKCNTV = 0xffff;
        constexpr   int MOD6_CLKCNTV_MOD6_CLKCNTV_OFFSET = 0;
        constexpr   int MOD6_CLKCNTV_MOD6_CLKCNTV_RESET = 0x1964;
        // Definitions for MSB_MSB::MOD7_CLKCNTV
        constexpr  XDB::REG_ADDR_TYPE MOD7_CLKCNTV = 0xc7;
        constexpr   XDB::REG_MASK_TYPE MOD7_CLKCNTV_MOD7_CLKCNTV = 0xffff;
        constexpr   int MOD7_CLKCNTV_MOD7_CLKCNTV_OFFSET = 0;
        constexpr   int MOD7_CLKCNTV_MOD7_CLKCNTV_RESET = 0x1964;
        // Definitions for MSB_MSB::MOD0_CLKCNTS
        constexpr  XDB::REG_ADDR_TYPE MOD0_CLKCNTS = 0xc8;
        constexpr   XDB::REG_MASK_TYPE MOD0_CLKCNTS_MOD0_CLKCNTS = 0xffff;
        constexpr   int MOD0_CLKCNTS_MOD0_CLKCNTS_OFFSET = 0;
        constexpr   int MOD0_CLKCNTS_MOD0_CLKCNTS_RESET = 0x0;
        // Definitions for MSB_MSB::MOD1_CLKCNTS
        constexpr  XDB::REG_ADDR_TYPE MOD1_CLKCNTS = 0xc9;
        constexpr   XDB::REG_MASK_TYPE MOD1_CLKCNTS_MOD1_CLKCNTS = 0xffff;
        constexpr   int MOD1_CLKCNTS_MOD1_CLKCNTS_OFFSET = 0;
        constexpr   int MOD1_CLKCNTS_MOD1_CLKCNTS_RESET = 0x0;
        // Definitions for MSB_MSB::MOD2_CLKCNTS
        constexpr  XDB::REG_ADDR_TYPE MOD2_CLKCNTS = 0xca;
        constexpr   XDB::REG_MASK_TYPE MOD2_CLKCNTS_MOD2_CLKCNTS = 0xffff;
        constexpr   int MOD2_CLKCNTS_MOD2_CLKCNTS_OFFSET = 0;
        constexpr   int MOD2_CLKCNTS_MOD2_CLKCNTS_RESET = 0x0;
        // Definitions for MSB_MSB::MOD3_CLKCNTS
        constexpr  XDB::REG_ADDR_TYPE MOD3_CLKCNTS = 0xcb;
        constexpr   XDB::REG_MASK_TYPE MOD3_CLKCNTS_MOD3_CLKCNTS = 0xffff;
        constexpr   int MOD3_CLKCNTS_MOD3_CLKCNTS_OFFSET = 0;
        constexpr   int MOD3_CLKCNTS_MOD3_CLKCNTS_RESET = 0x0;
        // Definitions for MSB_MSB::MOD4_CLKCNTS
        constexpr  XDB::REG_ADDR_TYPE MOD4_CLKCNTS = 0xcc;
        constexpr   XDB::REG_MASK_TYPE MOD4_CLKCNTS_MOD4_CLKCNTS = 0xffff;
        constexpr   int MOD4_CLKCNTS_MOD4_CLKCNTS_OFFSET = 0;
        constexpr   int MOD4_CLKCNTS_MOD4_CLKCNTS_RESET = 0x0;
        // Definitions for MSB_MSB::MOD5_CLKCNTS
        constexpr  XDB::REG_ADDR_TYPE MOD5_CLKCNTS = 0xcd;
        constexpr   XDB::REG_MASK_TYPE MOD5_CLKCNTS_MOD5_CLKCNTS = 0xffff;
        constexpr   int MOD5_CLKCNTS_MOD5_CLKCNTS_OFFSET = 0;
        constexpr   int MOD5_CLKCNTS_MOD5_CLKCNTS_RESET = 0x0;
        // Definitions for MSB_MSB::MOD6_CLKCNTS
        constexpr  XDB::REG_ADDR_TYPE MOD6_CLKCNTS = 0xce;
        constexpr   XDB::REG_MASK_TYPE MOD6_CLKCNTS_MOD6_CLKCNTS = 0xffff;
        constexpr   int MOD6_CLKCNTS_MOD6_CLKCNTS_OFFSET = 0;
        constexpr   int MOD6_CLKCNTS_MOD6_CLKCNTS_RESET = 0x0;
        // Definitions for MSB_MSB::MOD7_CLKCNTS
        constexpr  XDB::REG_ADDR_TYPE MOD7_CLKCNTS = 0xcf;
        constexpr   XDB::REG_MASK_TYPE MOD7_CLKCNTS_MOD7_CLKCNTS = 0xffff;
        constexpr   int MOD7_CLKCNTS_MOD7_CLKCNTS_OFFSET = 0;
        constexpr   int MOD7_CLKCNTS_MOD7_CLKCNTS_RESET = 0x0;
        // Definitions for MSB_MSB::MOD_ALL_STAT
        constexpr  XDB::REG_ADDR_TYPE MOD_ALL_STAT = 0xd0;
        constexpr   XDB::REG_MASK_TYPE MOD_ALL_STAT_MOD7_CLK_ACTIVE = 0x80;
        constexpr   int MOD_ALL_STAT_MOD7_CLK_ACTIVE_OFFSET = 7;
        constexpr   int MOD_ALL_STAT_MOD7_CLK_ACTIVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_ALL_STAT_MOD6_CLK_ACTIVE = 0x40;
        constexpr   int MOD_ALL_STAT_MOD6_CLK_ACTIVE_OFFSET = 6;
        constexpr   int MOD_ALL_STAT_MOD6_CLK_ACTIVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_ALL_STAT_MOD5_CLK_ACTIVE = 0x20;
        constexpr   int MOD_ALL_STAT_MOD5_CLK_ACTIVE_OFFSET = 5;
        constexpr   int MOD_ALL_STAT_MOD5_CLK_ACTIVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_ALL_STAT_MOD4_CLK_ACTIVE = 0x10;
        constexpr   int MOD_ALL_STAT_MOD4_CLK_ACTIVE_OFFSET = 4;
        constexpr   int MOD_ALL_STAT_MOD4_CLK_ACTIVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_ALL_STAT_MOD3_CLK_ACTIVE = 0x8;
        constexpr   int MOD_ALL_STAT_MOD3_CLK_ACTIVE_OFFSET = 3;
        constexpr   int MOD_ALL_STAT_MOD3_CLK_ACTIVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_ALL_STAT_MOD2_CLK_ACTIVE = 0x4;
        constexpr   int MOD_ALL_STAT_MOD2_CLK_ACTIVE_OFFSET = 2;
        constexpr   int MOD_ALL_STAT_MOD2_CLK_ACTIVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_ALL_STAT_MOD1_CLK_ACTIVE = 0x2;
        constexpr   int MOD_ALL_STAT_MOD1_CLK_ACTIVE_OFFSET = 1;
        constexpr   int MOD_ALL_STAT_MOD1_CLK_ACTIVE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_ALL_STAT_MOD0_CLK_ACTIVE = 0x1;
        constexpr   int MOD_ALL_STAT_MOD0_CLK_ACTIVE_OFFSET = 0;
        constexpr   int MOD_ALL_STAT_MOD0_CLK_ACTIVE_RESET = 0x0;
        // Definitions for MSB_MSB::MOD_BWR_CFG
        constexpr  XDB::REG_ADDR_TYPE MOD_BWR_CFG = 0xdf;
        constexpr   XDB::REG_MASK_TYPE MOD_BWR_CFG_MOD7_BWR_SEL = 0x80;
        constexpr   int MOD_BWR_CFG_MOD7_BWR_SEL_OFFSET = 7;
        constexpr   int MOD_BWR_CFG_MOD7_BWR_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_BWR_CFG_MOD6_BWR_SEL = 0x40;
        constexpr   int MOD_BWR_CFG_MOD6_BWR_SEL_OFFSET = 6;
        constexpr   int MOD_BWR_CFG_MOD6_BWR_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_BWR_CFG_MOD5_BWR_SEL = 0x20;
        constexpr   int MOD_BWR_CFG_MOD5_BWR_SEL_OFFSET = 5;
        constexpr   int MOD_BWR_CFG_MOD5_BWR_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_BWR_CFG_MOD4_BWR_SEL = 0x10;
        constexpr   int MOD_BWR_CFG_MOD4_BWR_SEL_OFFSET = 4;
        constexpr   int MOD_BWR_CFG_MOD4_BWR_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_BWR_CFG_MOD3_BWR_SEL = 0x8;
        constexpr   int MOD_BWR_CFG_MOD3_BWR_SEL_OFFSET = 3;
        constexpr   int MOD_BWR_CFG_MOD3_BWR_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_BWR_CFG_MOD2_BWR_SEL = 0x4;
        constexpr   int MOD_BWR_CFG_MOD2_BWR_SEL_OFFSET = 2;
        constexpr   int MOD_BWR_CFG_MOD2_BWR_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_BWR_CFG_MOD1_BWR_SEL = 0x2;
        constexpr   int MOD_BWR_CFG_MOD1_BWR_SEL_OFFSET = 1;
        constexpr   int MOD_BWR_CFG_MOD1_BWR_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE MOD_BWR_CFG_MOD0_BWR_SEL = 0x1;
        constexpr   int MOD_BWR_CFG_MOD0_BWR_SEL_OFFSET = 0;
        constexpr   int MOD_BWR_CFG_MOD0_BWR_SEL_RESET = 0x0;
        // End Module MSB
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("MSB");
            // Module MSB
            myRegs.add(new XDB::RegisterInfo("ADC_CONFIG", ADC_CONFIG, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DATA", ADC_DATA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BDID", BDID, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BRD_CSR", BRD_CSR, 0, 0x8001),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(BRD_CSR_MSB_FPGA_RST), static_cast<unsigned int>(BRD_CSR_MSB_FPGA_RST),
                           "W", static_cast<unsigned int>(BRD_CSR_ALL_MOD_RST), static_cast<unsigned int>(BRD_CSR_ALL_MOD_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EEPROM_REV", EEPROM_REV, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("JTAG_OVER", JTAG_OVER, 0, 0x8b));
            myRegs.add(new XDB::RegisterInfo("MOD0_CLKCNTS", MOD0_CLKCNTS, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MOD0_CLKCNTV", MOD0_CLKCNTV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MOD0_EEPROM", MOD0_EEPROM, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("MOD1_CLKCNTS", MOD1_CLKCNTS, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MOD1_CLKCNTV", MOD1_CLKCNTV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MOD1_EEPROM", MOD1_EEPROM, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("MOD2_CLKCNTS", MOD2_CLKCNTS, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MOD2_CLKCNTV", MOD2_CLKCNTV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MOD2_EEPROM", MOD2_EEPROM, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("MOD3_CLKCNTS", MOD3_CLKCNTS, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MOD3_CLKCNTV", MOD3_CLKCNTV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MOD3_EEPROM", MOD3_EEPROM, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("MOD4_CLKCNTS", MOD4_CLKCNTS, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MOD4_CLKCNTV", MOD4_CLKCNTV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MOD4_EEPROM", MOD4_EEPROM, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("MOD5_CLKCNTS", MOD5_CLKCNTS, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MOD5_CLKCNTV", MOD5_CLKCNTV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MOD5_EEPROM", MOD5_EEPROM, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("MOD6_CLKCNTS", MOD6_CLKCNTS, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MOD6_CLKCNTV", MOD6_CLKCNTV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MOD6_EEPROM", MOD6_EEPROM, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("MOD7_CLKCNTS", MOD7_CLKCNTS, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MOD7_CLKCNTV", MOD7_CLKCNTV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("MOD7_EEPROM", MOD7_EEPROM, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("MOD_ALL_STAT", MOD_ALL_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("MOD_BWR_CFG", MOD_BWR_CFG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SWITCH0", SWITCH0, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH0_CTRL_ANA_MOD_A_WE), static_cast<unsigned int>(SWITCH0_CTRL_ANA_MOD_A),
                           "WE", static_cast<unsigned int>(SWITCH0_CTRL_ANA_MOD_B_WE), static_cast<unsigned int>(SWITCH0_CTRL_ANA_MOD_B),
                           "WE", static_cast<unsigned int>(SWITCH0_CTRL_DIG1_USER_COAX_BA_WE), static_cast<unsigned int>(SWITCH0_CTRL_DIG1_USER_COAX_BA),
                           "WE", static_cast<unsigned int>(SWITCH0_CTRL_DIG2_USER_COAX_BA_WE), static_cast<unsigned int>(SWITCH0_CTRL_DIG2_USER_COAX_BA),
                           "WE", static_cast<unsigned int>(SWITCH0_CTRL_DIG1_SYS_COAX_AB_WE), static_cast<unsigned int>(SWITCH0_CTRL_DIG1_SYS_COAX_AB),
                           "WE", static_cast<unsigned int>(SWITCH0_CTRL_DIG2_SYS_COAX_AB_WE), static_cast<unsigned int>(SWITCH0_CTRL_DIG2_SYS_COAX_AB),
                           "WE", static_cast<unsigned int>(SWITCH0_CTRL_DIG3_SYS_COAX_AB_WE), static_cast<unsigned int>(SWITCH0_CTRL_DIG3_SYS_COAX_AB),
                           "WE", static_cast<unsigned int>(SWITCH0_CTRL_DIG4_SYS_COAX_AB_WE), static_cast<unsigned int>(SWITCH0_CTRL_DIG4_SYS_COAX_AB), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH1", SWITCH1, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH1_CTRL_PMD_I_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH1_CTRL_PMC_I_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH1_CTRL_PMB_I_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH1_CTRL_PMA_I_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH2", SWITCH2, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH2_CTRL_PMD_O_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH2_CTRL_PMC_O_WE), static_cast<unsigned int>(0xc0),
                           "WE", static_cast<unsigned int>(SWITCH2_CTRL_PMB_O_WE), static_cast<unsigned int>(0x18),
                           "WE", static_cast<unsigned int>(SWITCH2_CTRL_PMA_O_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH3", SWITCH3, 0, 0x30ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH3_RF32MSB_POWER_10V_WE), static_cast<unsigned int>(SWITCH3_RF32MSB_POWER_10V),
                           "WE", static_cast<unsigned int>(SWITCH3_ANALOG_MSEL_3_WE), static_cast<unsigned int>(SWITCH3_ANALOG_MSEL_3),
                           "WE", static_cast<unsigned int>(SWITCH3_ANALOG_MSEL_2_WE), static_cast<unsigned int>(SWITCH3_ANALOG_MSEL_2),
                           "WE", static_cast<unsigned int>(SWITCH3_ANALOG_MSEL_1_WE), static_cast<unsigned int>(SWITCH3_ANALOG_MSEL_1),
                           "WE", static_cast<unsigned int>(SWITCH3_ANALOG_MSEL_0_WE), static_cast<unsigned int>(SWITCH3_ANALOG_MSEL_0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH4", SWITCH4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH4_CTRL_PMD_WE), static_cast<unsigned int>(0x7000),
                           "WE", static_cast<unsigned int>(SWITCH4_CTRL_PMC_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH4_CTRL_PMB_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(SWITCH4_CTRL_PMA_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST", TEST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TEST_REG2", TEST_REG2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TEST_REG3", TEST_REG3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TEST_REG4", TEST_REG4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TEST_REG5", TEST_REG5, 0, 0xffff));
        }
#endif // INSTALL_REGTABLE
      } // End MSB
      namespace RFM { 
     // Begin Module RFCOM
        // Definitions for RFCOM_RFC::TEST_BCAST
        constexpr  XDB::REG_ADDR_TYPE TEST_BCAST = 0xe0;
        constexpr   XDB::REG_MASK_TYPE TEST_BCAST_TEST = 0xffff;
        constexpr   int TEST_BCAST_TEST_OFFSET = 0;
        constexpr   int TEST_BCAST_TEST_RESET = 0x0;
        // Definitions for RFCOM_RFC::REV_RESET_BCAST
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
        constexpr   XDB::REG_MASK_TYPE REV_RESET_BCAST_MODTYPE = 0x700;
        constexpr   int REV_RESET_BCAST_MODTYPE_OFFSET = 8;
        constexpr   int REV_RESET_BCAST_MODTYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_BCAST_REV = 0xff;
        constexpr   int REV_RESET_BCAST_REV_OFFSET = 0;
        constexpr   int REV_RESET_BCAST_REV_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_SETUP_BCAST
        constexpr  XDB::REG_ADDR_TYPE UFM_SETUP_BCAST = 0xe2;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_BCAST_UFM_BUSY = 0x8000;
        constexpr   int UFM_SETUP_BCAST_UFM_BUSY_OFFSET = 15;
        constexpr   int UFM_SETUP_BCAST_UFM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_BCAST_UFM_DV = 0x4000;
        constexpr   int UFM_SETUP_BCAST_UFM_DV_OFFSET = 14;
        constexpr   int UFM_SETUP_BCAST_UFM_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_BCAST_UFM_RD_REQ = 0x2000;
        constexpr   int UFM_SETUP_BCAST_UFM_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SETUP_BCAST_UFM_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_BCAST_UFM_WR_REQ = 0x1000;
        constexpr   int UFM_SETUP_BCAST_UFM_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SETUP_BCAST_UFM_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_BCAST_UFM_ER_REQ = 0x800;
        constexpr   int UFM_SETUP_BCAST_UFM_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SETUP_BCAST_UFM_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_BCAST_UFM_ADDR_WE = 0x200;
        constexpr   int UFM_SETUP_BCAST_UFM_ADDR_WE_OFFSET = 9;
        constexpr   int UFM_SETUP_BCAST_UFM_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_BCAST_UFM_ADDR = 0x1ff;
        constexpr   int UFM_SETUP_BCAST_UFM_ADDR_OFFSET = 0;
        constexpr   int UFM_SETUP_BCAST_UFM_ADDR_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_WDAT_BCAST
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_BCAST = 0xe3;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_BCAST_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_BCAST_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_BCAST_UFM_WDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_RDAT_BCAST
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_BCAST = 0xe4;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_BCAST_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_BCAST_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_BCAST_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::ATTEN_BCAST
        constexpr  XDB::REG_ADDR_TYPE ATTEN_BCAST = 0xe5;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_ATEN7_LE = 0x4000;
        constexpr   int ATTEN_BCAST_ATEN7_LE_OFFSET = 14;
        constexpr   int ATTEN_BCAST_ATEN7_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_ATEN6_LE = 0x2000;
        constexpr   int ATTEN_BCAST_ATEN6_LE_OFFSET = 13;
        constexpr   int ATTEN_BCAST_ATEN6_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_ATEN5_LE = 0x1000;
        constexpr   int ATTEN_BCAST_ATEN5_LE_OFFSET = 12;
        constexpr   int ATTEN_BCAST_ATEN5_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_ATEN4_LE = 0x800;
        constexpr   int ATTEN_BCAST_ATEN4_LE_OFFSET = 11;
        constexpr   int ATTEN_BCAST_ATEN4_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_ATEN3_LE = 0x400;
        constexpr   int ATTEN_BCAST_ATEN3_LE_OFFSET = 10;
        constexpr   int ATTEN_BCAST_ATEN3_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_ATEN2_LE = 0x200;
        constexpr   int ATTEN_BCAST_ATEN2_LE_OFFSET = 9;
        constexpr   int ATTEN_BCAST_ATEN2_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_ATEN1_LE = 0x100;
        constexpr   int ATTEN_BCAST_ATEN1_LE_OFFSET = 8;
        constexpr   int ATTEN_BCAST_ATEN1_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_BCAST_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_BCAST_ATEN_DAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::DET_ENA_BCAST
        constexpr  XDB::REG_ADDR_TYPE DET_ENA_BCAST = 0xe6;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_BCAST_DETEN_WE = 0x20;
        constexpr   int DET_ENA_BCAST_DETEN_WE_OFFSET = 5;
        constexpr   int DET_ENA_BCAST_DETEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_BCAST_DETECT_5 = 0x10;
        constexpr   int DET_ENA_BCAST_DETECT_5_OFFSET = 4;
        constexpr   int DET_ENA_BCAST_DETECT_5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_BCAST_DETECT_4 = 0x8;
        constexpr   int DET_ENA_BCAST_DETECT_4_OFFSET = 3;
        constexpr   int DET_ENA_BCAST_DETECT_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_BCAST_DETECT_3 = 0x4;
        constexpr   int DET_ENA_BCAST_DETECT_3_OFFSET = 2;
        constexpr   int DET_ENA_BCAST_DETECT_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_BCAST_DETECT_2 = 0x2;
        constexpr   int DET_ENA_BCAST_DETECT_2_OFFSET = 1;
        constexpr   int DET_ENA_BCAST_DETECT_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_BCAST_DETECT_1 = 0x1;
        constexpr   int DET_ENA_BCAST_DETECT_1_OFFSET = 0;
        constexpr   int DET_ENA_BCAST_DETECT_1_RESET = 0x0;
        // Definitions for RFCOM_RFC::PWR_ENA_BCAST
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_BCAST = 0xe8;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_BCAST_POWER_10V_LO_WE = 0x200;
        constexpr   int PWR_ENA_BCAST_POWER_10V_LO_WE_OFFSET = 9;
        constexpr   int PWR_ENA_BCAST_POWER_10V_LO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_BCAST_POWER_10V_LO = 0x100;
        constexpr   int PWR_ENA_BCAST_POWER_10V_LO_OFFSET = 8;
        constexpr   int PWR_ENA_BCAST_POWER_10V_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_BCAST_POWER_10V_IF_WE = 0x80;
        constexpr   int PWR_ENA_BCAST_POWER_10V_IF_WE_OFFSET = 7;
        constexpr   int PWR_ENA_BCAST_POWER_10V_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_BCAST_POWER_10V_IF = 0x40;
        constexpr   int PWR_ENA_BCAST_POWER_10V_IF_OFFSET = 6;
        constexpr   int PWR_ENA_BCAST_POWER_10V_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_BCAST_POWER_4P5V_WE = 0x20;
        constexpr   int PWR_ENA_BCAST_POWER_4P5V_WE_OFFSET = 5;
        constexpr   int PWR_ENA_BCAST_POWER_4P5V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_BCAST_POWER_4P5V = 0x10;
        constexpr   int PWR_ENA_BCAST_POWER_4P5V_OFFSET = 4;
        constexpr   int PWR_ENA_BCAST_POWER_4P5V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_BCAST_POWER_8V_WE = 0x8;
        constexpr   int PWR_ENA_BCAST_POWER_8V_WE_OFFSET = 3;
        constexpr   int PWR_ENA_BCAST_POWER_8V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_BCAST_POWER_8V = 0x4;
        constexpr   int PWR_ENA_BCAST_POWER_8V_OFFSET = 2;
        constexpr   int PWR_ENA_BCAST_POWER_8V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_BCAST_POWER_10V_WE = 0x2;
        constexpr   int PWR_ENA_BCAST_POWER_10V_WE_OFFSET = 1;
        constexpr   int PWR_ENA_BCAST_POWER_10V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_BCAST_POWER_10V = 0x1;
        constexpr   int PWR_ENA_BCAST_POWER_10V_OFFSET = 0;
        constexpr   int PWR_ENA_BCAST_POWER_10V_RESET = 0x0;
        // Definitions for RFCOM_RFC::ADC_CONF_BCAST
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
        // Definitions for RFCOM_RFC::ADC_DAT_BCAST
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
        // Definitions for RFCOM_RFC::INVENTORY_BCAST
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_BCAST = 0xff;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_BCAST_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_BCAST_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_BCAST_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_BCAST_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_BCAST_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_BCAST_EEROM_SDA_RESET = 0x0;
      // End Module RFCOM
      // Begin Module RFDIST
        // Definitions for RFDIST_RFD::D_IN_MODE_BCAST
        constexpr  XDB::REG_ADDR_TYPE D_IN_MODE_BCAST = 0xec;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_BCAST_U16_WE = 0x80;
        constexpr   int D_IN_MODE_BCAST_U16_WE_OFFSET = 7;
        constexpr   int D_IN_MODE_BCAST_U16_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_BCAST_U16 = 0x40;
        constexpr   int D_IN_MODE_BCAST_U16_OFFSET = 6;
        constexpr   int D_IN_MODE_BCAST_U16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_BCAST_U15_WE = 0x20;
        constexpr   int D_IN_MODE_BCAST_U15_WE_OFFSET = 5;
        constexpr   int D_IN_MODE_BCAST_U15_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_BCAST_U15 = 0x10;
        constexpr   int D_IN_MODE_BCAST_U15_OFFSET = 4;
        constexpr   int D_IN_MODE_BCAST_U15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_BCAST_U12_WE = 0x8;
        constexpr   int D_IN_MODE_BCAST_U12_WE_OFFSET = 3;
        constexpr   int D_IN_MODE_BCAST_U12_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_BCAST_U12 = 0x4;
        constexpr   int D_IN_MODE_BCAST_U12_OFFSET = 2;
        constexpr   int D_IN_MODE_BCAST_U12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_BCAST_U11_WE = 0x2;
        constexpr   int D_IN_MODE_BCAST_U11_WE_OFFSET = 1;
        constexpr   int D_IN_MODE_BCAST_U11_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_BCAST_U11 = 0x1;
        constexpr   int D_IN_MODE_BCAST_U11_OFFSET = 0;
        constexpr   int D_IN_MODE_BCAST_U11_RESET = 0x0;
        // Definitions for RFDIST_RFD::D_OUT_MODE1_BCAST
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE1_BCAST = 0xed;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_U29_WE = 0x2000;
        constexpr   int D_OUT_MODE1_BCAST_U29_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE1_BCAST_U29_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_U29 = 0x1000;
        constexpr   int D_OUT_MODE1_BCAST_U29_OFFSET = 12;
        constexpr   int D_OUT_MODE1_BCAST_U29_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_J1_WE = 0x800;
        constexpr   int D_OUT_MODE1_BCAST_J1_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE1_BCAST_J1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_U25 = 0x400;
        constexpr   int D_OUT_MODE1_BCAST_U25_OFFSET = 10;
        constexpr   int D_OUT_MODE1_BCAST_U25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_U26 = 0x200;
        constexpr   int D_OUT_MODE1_BCAST_U26_OFFSET = 9;
        constexpr   int D_OUT_MODE1_BCAST_U26_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_U28 = 0x100;
        constexpr   int D_OUT_MODE1_BCAST_U28_OFFSET = 8;
        constexpr   int D_OUT_MODE1_BCAST_U28_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_U34_WE = 0x20;
        constexpr   int D_OUT_MODE1_BCAST_U34_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE1_BCAST_U34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_U34 = 0x10;
        constexpr   int D_OUT_MODE1_BCAST_U34_OFFSET = 4;
        constexpr   int D_OUT_MODE1_BCAST_U34_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_J2_WE = 0x8;
        constexpr   int D_OUT_MODE1_BCAST_J2_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE1_BCAST_J2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_U30 = 0x4;
        constexpr   int D_OUT_MODE1_BCAST_U30_OFFSET = 2;
        constexpr   int D_OUT_MODE1_BCAST_U30_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_U31 = 0x2;
        constexpr   int D_OUT_MODE1_BCAST_U31_OFFSET = 1;
        constexpr   int D_OUT_MODE1_BCAST_U31_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_U33 = 0x1;
        constexpr   int D_OUT_MODE1_BCAST_U33_OFFSET = 0;
        constexpr   int D_OUT_MODE1_BCAST_U33_RESET = 0x0;
        // Definitions for RFDIST_RFD::D_OUT_MODE2_BCAST
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE2_BCAST = 0xee;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_U39_WE = 0x2000;
        constexpr   int D_OUT_MODE2_BCAST_U39_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE2_BCAST_U39_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_U39 = 0x1000;
        constexpr   int D_OUT_MODE2_BCAST_U39_OFFSET = 12;
        constexpr   int D_OUT_MODE2_BCAST_U39_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_J3_WE = 0x800;
        constexpr   int D_OUT_MODE2_BCAST_J3_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE2_BCAST_J3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_U35 = 0x400;
        constexpr   int D_OUT_MODE2_BCAST_U35_OFFSET = 10;
        constexpr   int D_OUT_MODE2_BCAST_U35_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_U36 = 0x200;
        constexpr   int D_OUT_MODE2_BCAST_U36_OFFSET = 9;
        constexpr   int D_OUT_MODE2_BCAST_U36_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_U38 = 0x100;
        constexpr   int D_OUT_MODE2_BCAST_U38_OFFSET = 8;
        constexpr   int D_OUT_MODE2_BCAST_U38_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_U44_WE = 0x20;
        constexpr   int D_OUT_MODE2_BCAST_U44_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE2_BCAST_U44_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_U44 = 0x10;
        constexpr   int D_OUT_MODE2_BCAST_U44_OFFSET = 4;
        constexpr   int D_OUT_MODE2_BCAST_U44_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_J4_WE = 0x8;
        constexpr   int D_OUT_MODE2_BCAST_J4_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE2_BCAST_J4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_U40 = 0x4;
        constexpr   int D_OUT_MODE2_BCAST_U40_OFFSET = 2;
        constexpr   int D_OUT_MODE2_BCAST_U40_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_U41 = 0x2;
        constexpr   int D_OUT_MODE2_BCAST_U41_OFFSET = 1;
        constexpr   int D_OUT_MODE2_BCAST_U41_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_U43 = 0x1;
        constexpr   int D_OUT_MODE2_BCAST_U43_OFFSET = 0;
        constexpr   int D_OUT_MODE2_BCAST_U43_RESET = 0x0;
      // End Module RFDIST
      // Begin Module RFPORT
        // Definitions for RFPORT_RFP::P_SRC_IN_BCAST
        constexpr  XDB::REG_ADDR_TYPE P_SRC_IN_BCAST = 0xf0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_BCAST_NOISE_ON_WE = 0x200;
        constexpr   int P_SRC_IN_BCAST_NOISE_ON_WE_OFFSET = 9;
        constexpr   int P_SRC_IN_BCAST_NOISE_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_BCAST_NOISE_ON = 0x100;
        constexpr   int P_SRC_IN_BCAST_NOISE_ON_OFFSET = 8;
        constexpr   int P_SRC_IN_BCAST_NOISE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_BCAST_SRCIN1_WE = 0x80;
        constexpr   int P_SRC_IN_BCAST_SRCIN1_WE_OFFSET = 7;
        constexpr   int P_SRC_IN_BCAST_SRCIN1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_BCAST_U1 = 0x40;
        constexpr   int P_SRC_IN_BCAST_U1_OFFSET = 6;
        constexpr   int P_SRC_IN_BCAST_U1_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_BCAST_U8 = 0x20;
        constexpr   int P_SRC_IN_BCAST_U8_OFFSET = 5;
        constexpr   int P_SRC_IN_BCAST_U8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_BCAST_U37 = 0x10;
        constexpr   int P_SRC_IN_BCAST_U37_OFFSET = 4;
        constexpr   int P_SRC_IN_BCAST_U37_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_BCAST_SRCIN0_WE = 0x8;
        constexpr   int P_SRC_IN_BCAST_SRCIN0_WE_OFFSET = 3;
        constexpr   int P_SRC_IN_BCAST_SRCIN0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_BCAST_U14 = 0x4;
        constexpr   int P_SRC_IN_BCAST_U14_OFFSET = 2;
        constexpr   int P_SRC_IN_BCAST_U14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_BCAST_U19 = 0x2;
        constexpr   int P_SRC_IN_BCAST_U19_OFFSET = 1;
        constexpr   int P_SRC_IN_BCAST_U19_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_BCAST_U20 = 0x1;
        constexpr   int P_SRC_IN_BCAST_U20_OFFSET = 0;
        constexpr   int P_SRC_IN_BCAST_U20_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_SRC_PORT_BCAST
        constexpr  XDB::REG_ADDR_TYPE P_SRC_PORT_BCAST = 0xf1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_BCAST_U25U30U119_WE = 0x800;
        constexpr   int P_SRC_PORT_BCAST_U25U30U119_WE_OFFSET = 11;
        constexpr   int P_SRC_PORT_BCAST_U25U30U119_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_BCAST_U25 = 0x400;
        constexpr   int P_SRC_PORT_BCAST_U25_OFFSET = 10;
        constexpr   int P_SRC_PORT_BCAST_U25_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_BCAST_U30 = 0x200;
        constexpr   int P_SRC_PORT_BCAST_U30_OFFSET = 9;
        constexpr   int P_SRC_PORT_BCAST_U30_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_BCAST_U119 = 0x100;
        constexpr   int P_SRC_PORT_BCAST_U119_OFFSET = 8;
        constexpr   int P_SRC_PORT_BCAST_U119_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_BCAST_U26_WE = 0x80;
        constexpr   int P_SRC_PORT_BCAST_U26_WE_OFFSET = 7;
        constexpr   int P_SRC_PORT_BCAST_U26_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_BCAST_U26 = 0x40;
        constexpr   int P_SRC_PORT_BCAST_U26_OFFSET = 6;
        constexpr   int P_SRC_PORT_BCAST_U26_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_BCAST_U34_WE = 0x20;
        constexpr   int P_SRC_PORT_BCAST_U34_WE_OFFSET = 5;
        constexpr   int P_SRC_PORT_BCAST_U34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_BCAST_U34 = 0x10;
        constexpr   int P_SRC_PORT_BCAST_U34_OFFSET = 4;
        constexpr   int P_SRC_PORT_BCAST_U34_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_BCAST_U7_WE = 0x8;
        constexpr   int P_SRC_PORT_BCAST_U7_WE_OFFSET = 3;
        constexpr   int P_SRC_PORT_BCAST_U7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_BCAST_U7 = 0x4;
        constexpr   int P_SRC_PORT_BCAST_U7_OFFSET = 2;
        constexpr   int P_SRC_PORT_BCAST_U7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_BCAST_U31_WE = 0x2;
        constexpr   int P_SRC_PORT_BCAST_U31_WE_OFFSET = 1;
        constexpr   int P_SRC_PORT_BCAST_U31_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_BCAST_U31 = 0x1;
        constexpr   int P_SRC_PORT_BCAST_U31_OFFSET = 0;
        constexpr   int P_SRC_PORT_BCAST_U31_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_LNA1_BCAST
        constexpr  XDB::REG_ADDR_TYPE P_LNA1_BCAST = 0xf2;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_BCAST_LNA1_3_WE = 0x8000;
        constexpr   int P_LNA1_BCAST_LNA1_3_WE_OFFSET = 15;
        constexpr   int P_LNA1_BCAST_LNA1_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_BCAST_U50 = 0x4000;
        constexpr   int P_LNA1_BCAST_U50_OFFSET = 14;
        constexpr   int P_LNA1_BCAST_U50_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_BCAST_U52 = 0x2000;
        constexpr   int P_LNA1_BCAST_U52_OFFSET = 13;
        constexpr   int P_LNA1_BCAST_U52_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_BCAST_U53 = 0x1000;
        constexpr   int P_LNA1_BCAST_U53_OFFSET = 12;
        constexpr   int P_LNA1_BCAST_U53_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_BCAST_LNA1_2_WE = 0x800;
        constexpr   int P_LNA1_BCAST_LNA1_2_WE_OFFSET = 11;
        constexpr   int P_LNA1_BCAST_LNA1_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_BCAST_U45 = 0x400;
        constexpr   int P_LNA1_BCAST_U45_OFFSET = 10;
        constexpr   int P_LNA1_BCAST_U45_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_BCAST_U47 = 0x200;
        constexpr   int P_LNA1_BCAST_U47_OFFSET = 9;
        constexpr   int P_LNA1_BCAST_U47_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_BCAST_U48 = 0x100;
        constexpr   int P_LNA1_BCAST_U48_OFFSET = 8;
        constexpr   int P_LNA1_BCAST_U48_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_BCAST_LNA1_1_WE = 0x80;
        constexpr   int P_LNA1_BCAST_LNA1_1_WE_OFFSET = 7;
        constexpr   int P_LNA1_BCAST_LNA1_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_BCAST_U2 = 0x40;
        constexpr   int P_LNA1_BCAST_U2_OFFSET = 6;
        constexpr   int P_LNA1_BCAST_U2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_BCAST_U4 = 0x20;
        constexpr   int P_LNA1_BCAST_U4_OFFSET = 5;
        constexpr   int P_LNA1_BCAST_U4_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_BCAST_U67 = 0x10;
        constexpr   int P_LNA1_BCAST_U67_OFFSET = 4;
        constexpr   int P_LNA1_BCAST_U67_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_BCAST_LNA1_0_WE = 0x8;
        constexpr   int P_LNA1_BCAST_LNA1_0_WE_OFFSET = 3;
        constexpr   int P_LNA1_BCAST_LNA1_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_BCAST_U40 = 0x4;
        constexpr   int P_LNA1_BCAST_U40_OFFSET = 2;
        constexpr   int P_LNA1_BCAST_U40_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_BCAST_U42 = 0x2;
        constexpr   int P_LNA1_BCAST_U42_OFFSET = 1;
        constexpr   int P_LNA1_BCAST_U42_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_BCAST_U43 = 0x1;
        constexpr   int P_LNA1_BCAST_U43_OFFSET = 0;
        constexpr   int P_LNA1_BCAST_U43_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_LNA2_BCAST
        constexpr  XDB::REG_ADDR_TYPE P_LNA2_BCAST = 0xf3;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_BCAST_U54_WE = 0x20;
        constexpr   int P_LNA2_BCAST_U54_WE_OFFSET = 5;
        constexpr   int P_LNA2_BCAST_U54_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_BCAST_U54 = 0x10;
        constexpr   int P_LNA2_BCAST_U54_OFFSET = 4;
        constexpr   int P_LNA2_BCAST_U54_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_BCAST_U55_WE = 0x8;
        constexpr   int P_LNA2_BCAST_U55_WE_OFFSET = 3;
        constexpr   int P_LNA2_BCAST_U55_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_BCAST_U55 = 0x4;
        constexpr   int P_LNA2_BCAST_U55_OFFSET = 2;
        constexpr   int P_LNA2_BCAST_U55_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_BCAST_U13_WE = 0x2;
        constexpr   int P_LNA2_BCAST_U13_WE_OFFSET = 1;
        constexpr   int P_LNA2_BCAST_U13_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_BCAST_U13 = 0x1;
        constexpr   int P_LNA2_BCAST_U13_OFFSET = 0;
        constexpr   int P_LNA2_BCAST_U13_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_VECTOR_BCAST
        constexpr  XDB::REG_ADDR_TYPE P_VECTOR_BCAST = 0xf4;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_BCAST_U49_WE = 0x8000;
        constexpr   int P_VECTOR_BCAST_U49_WE_OFFSET = 15;
        constexpr   int P_VECTOR_BCAST_U49_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_BCAST_U49 = 0x4000;
        constexpr   int P_VECTOR_BCAST_U49_OFFSET = 14;
        constexpr   int P_VECTOR_BCAST_U49_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_BCAST_U27_WE = 0x2000;
        constexpr   int P_VECTOR_BCAST_U27_WE_OFFSET = 13;
        constexpr   int P_VECTOR_BCAST_U27_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_BCAST_U27 = 0x1000;
        constexpr   int P_VECTOR_BCAST_U27_OFFSET = 12;
        constexpr   int P_VECTOR_BCAST_U27_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_BCAST_U44_WE = 0x800;
        constexpr   int P_VECTOR_BCAST_U44_WE_OFFSET = 11;
        constexpr   int P_VECTOR_BCAST_U44_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_BCAST_U44 = 0x400;
        constexpr   int P_VECTOR_BCAST_U44_OFFSET = 10;
        constexpr   int P_VECTOR_BCAST_U44_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_BCAST_U35_WE = 0x200;
        constexpr   int P_VECTOR_BCAST_U35_WE_OFFSET = 9;
        constexpr   int P_VECTOR_BCAST_U35_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_BCAST_U35 = 0x100;
        constexpr   int P_VECTOR_BCAST_U35_OFFSET = 8;
        constexpr   int P_VECTOR_BCAST_U35_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_BCAST_U29_WE = 0x80;
        constexpr   int P_VECTOR_BCAST_U29_WE_OFFSET = 7;
        constexpr   int P_VECTOR_BCAST_U29_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_BCAST_U29 = 0x40;
        constexpr   int P_VECTOR_BCAST_U29_OFFSET = 6;
        constexpr   int P_VECTOR_BCAST_U29_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_BCAST_U10_WE = 0x20;
        constexpr   int P_VECTOR_BCAST_U10_WE_OFFSET = 5;
        constexpr   int P_VECTOR_BCAST_U10_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_BCAST_U10 = 0x10;
        constexpr   int P_VECTOR_BCAST_U10_OFFSET = 4;
        constexpr   int P_VECTOR_BCAST_U10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_BCAST_U39_WE = 0x8;
        constexpr   int P_VECTOR_BCAST_U39_WE_OFFSET = 3;
        constexpr   int P_VECTOR_BCAST_U39_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_BCAST_U39 = 0x4;
        constexpr   int P_VECTOR_BCAST_U39_OFFSET = 2;
        constexpr   int P_VECTOR_BCAST_U39_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_BCAST_U32_WE = 0x2;
        constexpr   int P_VECTOR_BCAST_U32_WE_OFFSET = 1;
        constexpr   int P_VECTOR_BCAST_U32_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_BCAST_U32 = 0x1;
        constexpr   int P_VECTOR_BCAST_U32_OFFSET = 0;
        constexpr   int P_VECTOR_BCAST_U32_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_RF1_BCAST
        constexpr  XDB::REG_ADDR_TYPE P_RF1_BCAST = 0xf5;
        constexpr   XDB::REG_MASK_TYPE P_RF1_BCAST_RF3_WE = 0x2000;
        constexpr   int P_RF1_BCAST_RF3_WE_OFFSET = 13;
        constexpr   int P_RF1_BCAST_RF3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_BCAST_U60 = 0x1000;
        constexpr   int P_RF1_BCAST_U60_OFFSET = 12;
        constexpr   int P_RF1_BCAST_U60_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_BCAST_U63 = 0x800;
        constexpr   int P_RF1_BCAST_U63_OFFSET = 11;
        constexpr   int P_RF1_BCAST_U63_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_BCAST_RF2_WE = 0x400;
        constexpr   int P_RF1_BCAST_RF2_WE_OFFSET = 10;
        constexpr   int P_RF1_BCAST_RF2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_BCAST_U61 = 0x200;
        constexpr   int P_RF1_BCAST_U61_OFFSET = 9;
        constexpr   int P_RF1_BCAST_U61_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_BCAST_U62 = 0x100;
        constexpr   int P_RF1_BCAST_U62_OFFSET = 8;
        constexpr   int P_RF1_BCAST_U62_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_BCAST_RF1_WE = 0x80;
        constexpr   int P_RF1_BCAST_RF1_WE_OFFSET = 7;
        constexpr   int P_RF1_BCAST_RF1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_BCAST_U70 = 0x40;
        constexpr   int P_RF1_BCAST_U70_OFFSET = 6;
        constexpr   int P_RF1_BCAST_U70_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_BCAST_U71 = 0x20;
        constexpr   int P_RF1_BCAST_U71_OFFSET = 5;
        constexpr   int P_RF1_BCAST_U71_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_BCAST_U73 = 0x10;
        constexpr   int P_RF1_BCAST_U73_OFFSET = 4;
        constexpr   int P_RF1_BCAST_U73_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_BCAST_RF0_WE = 0x8;
        constexpr   int P_RF1_BCAST_RF0_WE_OFFSET = 3;
        constexpr   int P_RF1_BCAST_RF0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_BCAST_U56 = 0x4;
        constexpr   int P_RF1_BCAST_U56_OFFSET = 2;
        constexpr   int P_RF1_BCAST_U56_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_BCAST_U57 = 0x2;
        constexpr   int P_RF1_BCAST_U57_OFFSET = 1;
        constexpr   int P_RF1_BCAST_U57_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_BCAST_U59 = 0x1;
        constexpr   int P_RF1_BCAST_U59_OFFSET = 0;
        constexpr   int P_RF1_BCAST_U59_RESET = 0x1;
        // Definitions for RFPORT_RFP::P_RF2_BCAST
        constexpr  XDB::REG_ADDR_TYPE P_RF2_BCAST = 0xf6;
        constexpr   XDB::REG_MASK_TYPE P_RF2_BCAST_U120_WE = 0x10;
        constexpr   int P_RF2_BCAST_U120_WE_OFFSET = 4;
        constexpr   int P_RF2_BCAST_U120_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_BCAST_U120 = 0x8;
        constexpr   int P_RF2_BCAST_U120_OFFSET = 3;
        constexpr   int P_RF2_BCAST_U120_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_BCAST_RF2_WE = 0x4;
        constexpr   int P_RF2_BCAST_RF2_WE_OFFSET = 2;
        constexpr   int P_RF2_BCAST_RF2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_BCAST_U100 = 0x2;
        constexpr   int P_RF2_BCAST_U100_OFFSET = 1;
        constexpr   int P_RF2_BCAST_U100_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_BCAST_U104 = 0x1;
        constexpr   int P_RF2_BCAST_U104_OFFSET = 0;
        constexpr   int P_RF2_BCAST_U104_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_IF_BCAST
        constexpr  XDB::REG_ADDR_TYPE P_IF_BCAST = 0xf7;
        constexpr   XDB::REG_MASK_TYPE P_IF_BCAST_IF3_WE = 0x8000;
        constexpr   int P_IF_BCAST_IF3_WE_OFFSET = 15;
        constexpr   int P_IF_BCAST_IF3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_BCAST_U90 = 0x4000;
        constexpr   int P_IF_BCAST_U90_OFFSET = 14;
        constexpr   int P_IF_BCAST_U90_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_BCAST_U92 = 0x2000;
        constexpr   int P_IF_BCAST_U92_OFFSET = 13;
        constexpr   int P_IF_BCAST_U92_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_BCAST_IF2_WE = 0x1000;
        constexpr   int P_IF_BCAST_IF2_WE_OFFSET = 12;
        constexpr   int P_IF_BCAST_IF2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_BCAST_U87 = 0x800;
        constexpr   int P_IF_BCAST_U87_OFFSET = 11;
        constexpr   int P_IF_BCAST_U87_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_BCAST_U93 = 0x400;
        constexpr   int P_IF_BCAST_U93_OFFSET = 10;
        constexpr   int P_IF_BCAST_U93_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_IF_BCAST_IF1_WE = 0x200;
        constexpr   int P_IF_BCAST_IF1_WE_OFFSET = 9;
        constexpr   int P_IF_BCAST_IF1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_BCAST_U5 = 0x100;
        constexpr   int P_IF_BCAST_U5_OFFSET = 8;
        constexpr   int P_IF_BCAST_U5_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_IF_BCAST_U88 = 0x80;
        constexpr   int P_IF_BCAST_U88_OFFSET = 7;
        constexpr   int P_IF_BCAST_U88_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_BCAST_U89 = 0x40;
        constexpr   int P_IF_BCAST_U89_OFFSET = 6;
        constexpr   int P_IF_BCAST_U89_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_IF_BCAST_U91 = 0x20;
        constexpr   int P_IF_BCAST_U91_OFFSET = 5;
        constexpr   int P_IF_BCAST_U91_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_BCAST_IF0_WE = 0x10;
        constexpr   int P_IF_BCAST_IF0_WE_OFFSET = 4;
        constexpr   int P_IF_BCAST_IF0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_BCAST_U94_V2 = 0x8;
        constexpr   int P_IF_BCAST_U94_V2_OFFSET = 3;
        constexpr   int P_IF_BCAST_U94_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_BCAST_U94_V1 = 0x4;
        constexpr   int P_IF_BCAST_U94_V1_OFFSET = 2;
        constexpr   int P_IF_BCAST_U94_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_BCAST_U95_V2 = 0x2;
        constexpr   int P_IF_BCAST_U95_V2_OFFSET = 1;
        constexpr   int P_IF_BCAST_U95_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_BCAST_U95_V1 = 0x1;
        constexpr   int P_IF_BCAST_U95_V1_OFFSET = 0;
        constexpr   int P_IF_BCAST_U95_V1_RESET = 0x1;
        // Definitions for RFPORT_RFP::P_DIGIPOT0_BCAST
        constexpr  XDB::REG_ADDR_TYPE P_DIGIPOT0_BCAST = 0xf8;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT0_BCAST_DP0_RDACBIT = 0x200;
        constexpr   int P_DIGIPOT0_BCAST_DP0_RDACBIT_OFFSET = 9;
        constexpr   int P_DIGIPOT0_BCAST_DP0_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT0_BCAST_DP0_SHUTDOWN = 0x100;
        constexpr   int P_DIGIPOT0_BCAST_DP0_SHUTDOWN_OFFSET = 8;
        constexpr   int P_DIGIPOT0_BCAST_DP0_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT0_BCAST_DP0_SCALE = 0xff;
        constexpr   int P_DIGIPOT0_BCAST_DP0_SCALE_OFFSET = 0;
        constexpr   int P_DIGIPOT0_BCAST_DP0_SCALE_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_DIGIPOT1_BCAST
        constexpr  XDB::REG_ADDR_TYPE P_DIGIPOT1_BCAST = 0xf9;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT1_BCAST_DP1_RDACBIT = 0x200;
        constexpr   int P_DIGIPOT1_BCAST_DP1_RDACBIT_OFFSET = 9;
        constexpr   int P_DIGIPOT1_BCAST_DP1_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT1_BCAST_DP1_SHUTDOWN = 0x100;
        constexpr   int P_DIGIPOT1_BCAST_DP1_SHUTDOWN_OFFSET = 8;
        constexpr   int P_DIGIPOT1_BCAST_DP1_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT1_BCAST_DP1_SCALE = 0xff;
        constexpr   int P_DIGIPOT1_BCAST_DP1_SCALE_OFFSET = 0;
        constexpr   int P_DIGIPOT1_BCAST_DP1_SCALE_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_ANA_MUX_BCAST
        constexpr  XDB::REG_ADDR_TYPE P_ANA_MUX_BCAST = 0xfa;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_BCAST_ANAMUX_C_WE = 0x4000;
        constexpr   int P_ANA_MUX_BCAST_ANAMUX_C_WE_OFFSET = 14;
        constexpr   int P_ANA_MUX_BCAST_ANAMUX_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_BCAST_ANAMUX_EN_C = 0x2000;
        constexpr   int P_ANA_MUX_BCAST_ANAMUX_EN_C_OFFSET = 13;
        constexpr   int P_ANA_MUX_BCAST_ANAMUX_EN_C_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_BCAST_ANAMUX_A_C = 0x1c00;
        constexpr   int P_ANA_MUX_BCAST_ANAMUX_A_C_OFFSET = 10;
        constexpr   int P_ANA_MUX_BCAST_ANAMUX_A_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_BCAST_ANAMUX_B_WE = 0x200;
        constexpr   int P_ANA_MUX_BCAST_ANAMUX_B_WE_OFFSET = 9;
        constexpr   int P_ANA_MUX_BCAST_ANAMUX_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_BCAST_ANAMUX_EN_B = 0x100;
        constexpr   int P_ANA_MUX_BCAST_ANAMUX_EN_B_OFFSET = 8;
        constexpr   int P_ANA_MUX_BCAST_ANAMUX_EN_B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_BCAST_ANAMUX_A_B = 0xe0;
        constexpr   int P_ANA_MUX_BCAST_ANAMUX_A_B_OFFSET = 5;
        constexpr   int P_ANA_MUX_BCAST_ANAMUX_A_B_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_P11P5_SW_CTRL_BCAST
        constexpr  XDB::REG_ADDR_TYPE P_P11P5_SW_CTRL_BCAST = 0xfb;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_BCAST_P11P5_WE = 0x2;
        constexpr   int P_P11P5_SW_CTRL_BCAST_P11P5_WE_OFFSET = 1;
        constexpr   int P_P11P5_SW_CTRL_BCAST_P11P5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_BCAST_P11P5 = 0x1;
        constexpr   int P_P11P5_SW_CTRL_BCAST_P11P5_OFFSET = 0;
        constexpr   int P_P11P5_SW_CTRL_BCAST_P11P5_RESET = 0x0;
      // End Module RFPORT
      // Begin Module RFCOM
        // Definitions for RFCOM_RFC::TEST_0
        constexpr  XDB::REG_ADDR_TYPE TEST_0 = 0x100;
        constexpr   XDB::REG_MASK_TYPE TEST_0_TEST = 0xffff;
        constexpr   int TEST_0_TEST_OFFSET = 0;
        constexpr   int TEST_0_TEST_RESET = 0x0;
        // Definitions for RFCOM_RFC::REV_RESET_0
        constexpr  XDB::REG_ADDR_TYPE REV_RESET_0 = 0x101;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_0_RESET = 0x8000;
        constexpr   int REV_RESET_0_RESET_OFFSET = 15;
        constexpr   int REV_RESET_0_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_0_UFMCLK_WE = 0x4000;
        constexpr   int REV_RESET_0_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RESET_0_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_0_UFMCLK = 0x2000;
        constexpr   int REV_RESET_0_UFMCLK_OFFSET = 13;
        constexpr   int REV_RESET_0_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_0_MODTYPE = 0x700;
        constexpr   int REV_RESET_0_MODTYPE_OFFSET = 8;
        constexpr   int REV_RESET_0_MODTYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_0_REV = 0xff;
        constexpr   int REV_RESET_0_REV_OFFSET = 0;
        constexpr   int REV_RESET_0_REV_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_SETUP_0
        constexpr  XDB::REG_ADDR_TYPE UFM_SETUP_0 = 0x102;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_0_UFM_BUSY = 0x8000;
        constexpr   int UFM_SETUP_0_UFM_BUSY_OFFSET = 15;
        constexpr   int UFM_SETUP_0_UFM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_0_UFM_DV = 0x4000;
        constexpr   int UFM_SETUP_0_UFM_DV_OFFSET = 14;
        constexpr   int UFM_SETUP_0_UFM_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_0_UFM_RD_REQ = 0x2000;
        constexpr   int UFM_SETUP_0_UFM_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SETUP_0_UFM_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_0_UFM_WR_REQ = 0x1000;
        constexpr   int UFM_SETUP_0_UFM_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SETUP_0_UFM_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_0_UFM_ER_REQ = 0x800;
        constexpr   int UFM_SETUP_0_UFM_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SETUP_0_UFM_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_0_UFM_ADDR_WE = 0x200;
        constexpr   int UFM_SETUP_0_UFM_ADDR_WE_OFFSET = 9;
        constexpr   int UFM_SETUP_0_UFM_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_0_UFM_ADDR = 0x1ff;
        constexpr   int UFM_SETUP_0_UFM_ADDR_OFFSET = 0;
        constexpr   int UFM_SETUP_0_UFM_ADDR_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_WDAT_0
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_0 = 0x103;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_0_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_0_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_0_UFM_WDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_RDAT_0
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_0 = 0x104;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_0_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_0_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_0_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::ATTEN_0
        constexpr  XDB::REG_ADDR_TYPE ATTEN_0 = 0x105;
        constexpr   XDB::REG_MASK_TYPE ATTEN_0_ATEN7_LE = 0x4000;
        constexpr   int ATTEN_0_ATEN7_LE_OFFSET = 14;
        constexpr   int ATTEN_0_ATEN7_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_0_ATEN6_LE = 0x2000;
        constexpr   int ATTEN_0_ATEN6_LE_OFFSET = 13;
        constexpr   int ATTEN_0_ATEN6_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_0_ATEN5_LE = 0x1000;
        constexpr   int ATTEN_0_ATEN5_LE_OFFSET = 12;
        constexpr   int ATTEN_0_ATEN5_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_0_ATEN4_LE = 0x800;
        constexpr   int ATTEN_0_ATEN4_LE_OFFSET = 11;
        constexpr   int ATTEN_0_ATEN4_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_0_ATEN3_LE = 0x400;
        constexpr   int ATTEN_0_ATEN3_LE_OFFSET = 10;
        constexpr   int ATTEN_0_ATEN3_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_0_ATEN2_LE = 0x200;
        constexpr   int ATTEN_0_ATEN2_LE_OFFSET = 9;
        constexpr   int ATTEN_0_ATEN2_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_0_ATEN1_LE = 0x100;
        constexpr   int ATTEN_0_ATEN1_LE_OFFSET = 8;
        constexpr   int ATTEN_0_ATEN1_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_0_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_0_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_0_ATEN_DAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::DET_ENA_0
        constexpr  XDB::REG_ADDR_TYPE DET_ENA_0 = 0x106;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_0_DETEN_WE = 0x20;
        constexpr   int DET_ENA_0_DETEN_WE_OFFSET = 5;
        constexpr   int DET_ENA_0_DETEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_0_DETECT_5 = 0x10;
        constexpr   int DET_ENA_0_DETECT_5_OFFSET = 4;
        constexpr   int DET_ENA_0_DETECT_5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_0_DETECT_4 = 0x8;
        constexpr   int DET_ENA_0_DETECT_4_OFFSET = 3;
        constexpr   int DET_ENA_0_DETECT_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_0_DETECT_3 = 0x4;
        constexpr   int DET_ENA_0_DETECT_3_OFFSET = 2;
        constexpr   int DET_ENA_0_DETECT_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_0_DETECT_2 = 0x2;
        constexpr   int DET_ENA_0_DETECT_2_OFFSET = 1;
        constexpr   int DET_ENA_0_DETECT_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_0_DETECT_1 = 0x1;
        constexpr   int DET_ENA_0_DETECT_1_OFFSET = 0;
        constexpr   int DET_ENA_0_DETECT_1_RESET = 0x0;
        // Definitions for RFCOM_RFC::PWR_ENA_0
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_0 = 0x108;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_0_POWER_10V_LO_WE = 0x200;
        constexpr   int PWR_ENA_0_POWER_10V_LO_WE_OFFSET = 9;
        constexpr   int PWR_ENA_0_POWER_10V_LO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_0_POWER_10V_LO = 0x100;
        constexpr   int PWR_ENA_0_POWER_10V_LO_OFFSET = 8;
        constexpr   int PWR_ENA_0_POWER_10V_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_0_POWER_10V_IF_WE = 0x80;
        constexpr   int PWR_ENA_0_POWER_10V_IF_WE_OFFSET = 7;
        constexpr   int PWR_ENA_0_POWER_10V_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_0_POWER_10V_IF = 0x40;
        constexpr   int PWR_ENA_0_POWER_10V_IF_OFFSET = 6;
        constexpr   int PWR_ENA_0_POWER_10V_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_0_POWER_4P5V_WE = 0x20;
        constexpr   int PWR_ENA_0_POWER_4P5V_WE_OFFSET = 5;
        constexpr   int PWR_ENA_0_POWER_4P5V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_0_POWER_4P5V = 0x10;
        constexpr   int PWR_ENA_0_POWER_4P5V_OFFSET = 4;
        constexpr   int PWR_ENA_0_POWER_4P5V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_0_POWER_8V_WE = 0x8;
        constexpr   int PWR_ENA_0_POWER_8V_WE_OFFSET = 3;
        constexpr   int PWR_ENA_0_POWER_8V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_0_POWER_8V = 0x4;
        constexpr   int PWR_ENA_0_POWER_8V_OFFSET = 2;
        constexpr   int PWR_ENA_0_POWER_8V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_0_POWER_10V_WE = 0x2;
        constexpr   int PWR_ENA_0_POWER_10V_WE_OFFSET = 1;
        constexpr   int PWR_ENA_0_POWER_10V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_0_POWER_10V = 0x1;
        constexpr   int PWR_ENA_0_POWER_10V_OFFSET = 0;
        constexpr   int PWR_ENA_0_POWER_10V_RESET = 0x0;
        // Definitions for RFCOM_RFC::ADC_CONF_0
        constexpr  XDB::REG_ADDR_TYPE ADC_CONF_0 = 0x109;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_0_CONFIG_UPDATE = 0x2000;
        constexpr   int ADC_CONF_0_CONFIG_UPDATE_OFFSET = 13;
        constexpr   int ADC_CONF_0_CONFIG_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_0_CHAN_CONFIG = 0x1c00;
        constexpr   int ADC_CONF_0_CHAN_CONFIG_OFFSET = 10;
        constexpr   int ADC_CONF_0_CHAN_CONFIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_0_CHAN_SEL = 0x380;
        constexpr   int ADC_CONF_0_CHAN_SEL_OFFSET = 7;
        constexpr   int ADC_CONF_0_CHAN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_0_BANDWIDTH = 0x40;
        constexpr   int ADC_CONF_0_BANDWIDTH_OFFSET = 6;
        constexpr   int ADC_CONF_0_BANDWIDTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_0_REF_BUF_SEL = 0x38;
        constexpr   int ADC_CONF_0_REF_BUF_SEL_OFFSET = 3;
        constexpr   int ADC_CONF_0_REF_BUF_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_0_SEQUENCER = 0x6;
        constexpr   int ADC_CONF_0_SEQUENCER_OFFSET = 1;
        constexpr   int ADC_CONF_0_SEQUENCER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_0_READ_CONFIG = 0x1;
        constexpr   int ADC_CONF_0_READ_CONFIG_OFFSET = 0;
        constexpr   int ADC_CONF_0_READ_CONFIG_RESET = 0x0;
        // Definitions for RFCOM_RFC::ADC_DAT_0
        constexpr  XDB::REG_ADDR_TYPE ADC_DAT_0 = 0x10a;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_0_SOFTINIT = 0x8000;
        constexpr   int ADC_DAT_0_SOFTINIT_OFFSET = 15;
        constexpr   int ADC_DAT_0_SOFTINIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_0_DATVAL = 0x4000;
        constexpr   int ADC_DAT_0_DATVAL_OFFSET = 14;
        constexpr   int ADC_DAT_0_DATVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_0_DATA = 0x3fff;
        constexpr   int ADC_DAT_0_DATA_OFFSET = 0;
        constexpr   int ADC_DAT_0_DATA_RESET = 0x0;
        // Definitions for RFCOM_RFC::INVENTORY_0
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_0 = 0x11f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_0_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_0_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_0_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_0_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_0_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_0_EEROM_SDA_RESET = 0x0;
      // End Module RFCOM
      // Begin Module RFDIST
        // Definitions for RFDIST_RFD::D_IN_MODE_0
        constexpr  XDB::REG_ADDR_TYPE D_IN_MODE_0 = 0x10c;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_0_U16_WE = 0x80;
        constexpr   int D_IN_MODE_0_U16_WE_OFFSET = 7;
        constexpr   int D_IN_MODE_0_U16_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_0_U16 = 0x40;
        constexpr   int D_IN_MODE_0_U16_OFFSET = 6;
        constexpr   int D_IN_MODE_0_U16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_0_U15_WE = 0x20;
        constexpr   int D_IN_MODE_0_U15_WE_OFFSET = 5;
        constexpr   int D_IN_MODE_0_U15_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_0_U15 = 0x10;
        constexpr   int D_IN_MODE_0_U15_OFFSET = 4;
        constexpr   int D_IN_MODE_0_U15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_0_U12_WE = 0x8;
        constexpr   int D_IN_MODE_0_U12_WE_OFFSET = 3;
        constexpr   int D_IN_MODE_0_U12_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_0_U12 = 0x4;
        constexpr   int D_IN_MODE_0_U12_OFFSET = 2;
        constexpr   int D_IN_MODE_0_U12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_0_U11_WE = 0x2;
        constexpr   int D_IN_MODE_0_U11_WE_OFFSET = 1;
        constexpr   int D_IN_MODE_0_U11_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_0_U11 = 0x1;
        constexpr   int D_IN_MODE_0_U11_OFFSET = 0;
        constexpr   int D_IN_MODE_0_U11_RESET = 0x0;
        // Definitions for RFDIST_RFD::D_OUT_MODE1_0
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE1_0 = 0x10d;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_U29_WE = 0x2000;
        constexpr   int D_OUT_MODE1_0_U29_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE1_0_U29_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_U29 = 0x1000;
        constexpr   int D_OUT_MODE1_0_U29_OFFSET = 12;
        constexpr   int D_OUT_MODE1_0_U29_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_J1_WE = 0x800;
        constexpr   int D_OUT_MODE1_0_J1_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE1_0_J1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_U25 = 0x400;
        constexpr   int D_OUT_MODE1_0_U25_OFFSET = 10;
        constexpr   int D_OUT_MODE1_0_U25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_U26 = 0x200;
        constexpr   int D_OUT_MODE1_0_U26_OFFSET = 9;
        constexpr   int D_OUT_MODE1_0_U26_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_U28 = 0x100;
        constexpr   int D_OUT_MODE1_0_U28_OFFSET = 8;
        constexpr   int D_OUT_MODE1_0_U28_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_U34_WE = 0x20;
        constexpr   int D_OUT_MODE1_0_U34_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE1_0_U34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_U34 = 0x10;
        constexpr   int D_OUT_MODE1_0_U34_OFFSET = 4;
        constexpr   int D_OUT_MODE1_0_U34_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_J2_WE = 0x8;
        constexpr   int D_OUT_MODE1_0_J2_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE1_0_J2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_U30 = 0x4;
        constexpr   int D_OUT_MODE1_0_U30_OFFSET = 2;
        constexpr   int D_OUT_MODE1_0_U30_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_U31 = 0x2;
        constexpr   int D_OUT_MODE1_0_U31_OFFSET = 1;
        constexpr   int D_OUT_MODE1_0_U31_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_U33 = 0x1;
        constexpr   int D_OUT_MODE1_0_U33_OFFSET = 0;
        constexpr   int D_OUT_MODE1_0_U33_RESET = 0x0;
        // Definitions for RFDIST_RFD::D_OUT_MODE2_0
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE2_0 = 0x10e;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_U39_WE = 0x2000;
        constexpr   int D_OUT_MODE2_0_U39_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE2_0_U39_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_U39 = 0x1000;
        constexpr   int D_OUT_MODE2_0_U39_OFFSET = 12;
        constexpr   int D_OUT_MODE2_0_U39_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_J3_WE = 0x800;
        constexpr   int D_OUT_MODE2_0_J3_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE2_0_J3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_U35 = 0x400;
        constexpr   int D_OUT_MODE2_0_U35_OFFSET = 10;
        constexpr   int D_OUT_MODE2_0_U35_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_U36 = 0x200;
        constexpr   int D_OUT_MODE2_0_U36_OFFSET = 9;
        constexpr   int D_OUT_MODE2_0_U36_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_U38 = 0x100;
        constexpr   int D_OUT_MODE2_0_U38_OFFSET = 8;
        constexpr   int D_OUT_MODE2_0_U38_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_U44_WE = 0x20;
        constexpr   int D_OUT_MODE2_0_U44_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE2_0_U44_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_U44 = 0x10;
        constexpr   int D_OUT_MODE2_0_U44_OFFSET = 4;
        constexpr   int D_OUT_MODE2_0_U44_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_J4_WE = 0x8;
        constexpr   int D_OUT_MODE2_0_J4_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE2_0_J4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_U40 = 0x4;
        constexpr   int D_OUT_MODE2_0_U40_OFFSET = 2;
        constexpr   int D_OUT_MODE2_0_U40_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_U41 = 0x2;
        constexpr   int D_OUT_MODE2_0_U41_OFFSET = 1;
        constexpr   int D_OUT_MODE2_0_U41_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_U43 = 0x1;
        constexpr   int D_OUT_MODE2_0_U43_OFFSET = 0;
        constexpr   int D_OUT_MODE2_0_U43_RESET = 0x0;
      // End Module RFDIST
      // Begin Module RFCOM
        // Definitions for RFCOM_RFC::TEST_1
        constexpr  XDB::REG_ADDR_TYPE TEST_1 = 0x120;
        constexpr   XDB::REG_MASK_TYPE TEST_1_TEST = 0xffff;
        constexpr   int TEST_1_TEST_OFFSET = 0;
        constexpr   int TEST_1_TEST_RESET = 0x0;
        // Definitions for RFCOM_RFC::REV_RESET_1
        constexpr  XDB::REG_ADDR_TYPE REV_RESET_1 = 0x121;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_1_RESET = 0x8000;
        constexpr   int REV_RESET_1_RESET_OFFSET = 15;
        constexpr   int REV_RESET_1_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_1_UFMCLK_WE = 0x4000;
        constexpr   int REV_RESET_1_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RESET_1_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_1_UFMCLK = 0x2000;
        constexpr   int REV_RESET_1_UFMCLK_OFFSET = 13;
        constexpr   int REV_RESET_1_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_1_MODTYPE = 0x700;
        constexpr   int REV_RESET_1_MODTYPE_OFFSET = 8;
        constexpr   int REV_RESET_1_MODTYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_1_REV = 0xff;
        constexpr   int REV_RESET_1_REV_OFFSET = 0;
        constexpr   int REV_RESET_1_REV_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_SETUP_1
        constexpr  XDB::REG_ADDR_TYPE UFM_SETUP_1 = 0x122;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_1_UFM_BUSY = 0x8000;
        constexpr   int UFM_SETUP_1_UFM_BUSY_OFFSET = 15;
        constexpr   int UFM_SETUP_1_UFM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_1_UFM_DV = 0x4000;
        constexpr   int UFM_SETUP_1_UFM_DV_OFFSET = 14;
        constexpr   int UFM_SETUP_1_UFM_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_1_UFM_RD_REQ = 0x2000;
        constexpr   int UFM_SETUP_1_UFM_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SETUP_1_UFM_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_1_UFM_WR_REQ = 0x1000;
        constexpr   int UFM_SETUP_1_UFM_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SETUP_1_UFM_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_1_UFM_ER_REQ = 0x800;
        constexpr   int UFM_SETUP_1_UFM_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SETUP_1_UFM_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_1_UFM_ADDR_WE = 0x200;
        constexpr   int UFM_SETUP_1_UFM_ADDR_WE_OFFSET = 9;
        constexpr   int UFM_SETUP_1_UFM_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_1_UFM_ADDR = 0x1ff;
        constexpr   int UFM_SETUP_1_UFM_ADDR_OFFSET = 0;
        constexpr   int UFM_SETUP_1_UFM_ADDR_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_WDAT_1
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_1 = 0x123;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_1_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_1_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_1_UFM_WDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_RDAT_1
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_1 = 0x124;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_1_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_1_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_1_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::ATTEN_1
        constexpr  XDB::REG_ADDR_TYPE ATTEN_1 = 0x125;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_ATEN7_LE = 0x4000;
        constexpr   int ATTEN_1_ATEN7_LE_OFFSET = 14;
        constexpr   int ATTEN_1_ATEN7_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_ATEN6_LE = 0x2000;
        constexpr   int ATTEN_1_ATEN6_LE_OFFSET = 13;
        constexpr   int ATTEN_1_ATEN6_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_ATEN5_LE = 0x1000;
        constexpr   int ATTEN_1_ATEN5_LE_OFFSET = 12;
        constexpr   int ATTEN_1_ATEN5_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_ATEN4_LE = 0x800;
        constexpr   int ATTEN_1_ATEN4_LE_OFFSET = 11;
        constexpr   int ATTEN_1_ATEN4_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_ATEN3_LE = 0x400;
        constexpr   int ATTEN_1_ATEN3_LE_OFFSET = 10;
        constexpr   int ATTEN_1_ATEN3_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_ATEN2_LE = 0x200;
        constexpr   int ATTEN_1_ATEN2_LE_OFFSET = 9;
        constexpr   int ATTEN_1_ATEN2_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_ATEN1_LE = 0x100;
        constexpr   int ATTEN_1_ATEN1_LE_OFFSET = 8;
        constexpr   int ATTEN_1_ATEN1_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_1_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_1_ATEN_DAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::DET_ENA_1
        constexpr  XDB::REG_ADDR_TYPE DET_ENA_1 = 0x126;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_1_DETEN_WE = 0x20;
        constexpr   int DET_ENA_1_DETEN_WE_OFFSET = 5;
        constexpr   int DET_ENA_1_DETEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_1_DETECT_5 = 0x10;
        constexpr   int DET_ENA_1_DETECT_5_OFFSET = 4;
        constexpr   int DET_ENA_1_DETECT_5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_1_DETECT_4 = 0x8;
        constexpr   int DET_ENA_1_DETECT_4_OFFSET = 3;
        constexpr   int DET_ENA_1_DETECT_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_1_DETECT_3 = 0x4;
        constexpr   int DET_ENA_1_DETECT_3_OFFSET = 2;
        constexpr   int DET_ENA_1_DETECT_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_1_DETECT_2 = 0x2;
        constexpr   int DET_ENA_1_DETECT_2_OFFSET = 1;
        constexpr   int DET_ENA_1_DETECT_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_1_DETECT_1 = 0x1;
        constexpr   int DET_ENA_1_DETECT_1_OFFSET = 0;
        constexpr   int DET_ENA_1_DETECT_1_RESET = 0x0;
        // Definitions for RFCOM_RFC::PWR_ENA_1
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_1 = 0x128;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_POWER_10V_LO_WE = 0x200;
        constexpr   int PWR_ENA_1_POWER_10V_LO_WE_OFFSET = 9;
        constexpr   int PWR_ENA_1_POWER_10V_LO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_POWER_10V_LO = 0x100;
        constexpr   int PWR_ENA_1_POWER_10V_LO_OFFSET = 8;
        constexpr   int PWR_ENA_1_POWER_10V_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_POWER_10V_IF_WE = 0x80;
        constexpr   int PWR_ENA_1_POWER_10V_IF_WE_OFFSET = 7;
        constexpr   int PWR_ENA_1_POWER_10V_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_POWER_10V_IF = 0x40;
        constexpr   int PWR_ENA_1_POWER_10V_IF_OFFSET = 6;
        constexpr   int PWR_ENA_1_POWER_10V_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_POWER_4P5V_WE = 0x20;
        constexpr   int PWR_ENA_1_POWER_4P5V_WE_OFFSET = 5;
        constexpr   int PWR_ENA_1_POWER_4P5V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_POWER_4P5V = 0x10;
        constexpr   int PWR_ENA_1_POWER_4P5V_OFFSET = 4;
        constexpr   int PWR_ENA_1_POWER_4P5V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_POWER_8V_WE = 0x8;
        constexpr   int PWR_ENA_1_POWER_8V_WE_OFFSET = 3;
        constexpr   int PWR_ENA_1_POWER_8V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_POWER_8V = 0x4;
        constexpr   int PWR_ENA_1_POWER_8V_OFFSET = 2;
        constexpr   int PWR_ENA_1_POWER_8V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_POWER_10V_WE = 0x2;
        constexpr   int PWR_ENA_1_POWER_10V_WE_OFFSET = 1;
        constexpr   int PWR_ENA_1_POWER_10V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_1_POWER_10V = 0x1;
        constexpr   int PWR_ENA_1_POWER_10V_OFFSET = 0;
        constexpr   int PWR_ENA_1_POWER_10V_RESET = 0x0;
        // Definitions for RFCOM_RFC::ADC_CONF_1
        constexpr  XDB::REG_ADDR_TYPE ADC_CONF_1 = 0x129;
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
        // Definitions for RFCOM_RFC::ADC_DAT_1
        constexpr  XDB::REG_ADDR_TYPE ADC_DAT_1 = 0x12a;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_1_SOFTINIT = 0x8000;
        constexpr   int ADC_DAT_1_SOFTINIT_OFFSET = 15;
        constexpr   int ADC_DAT_1_SOFTINIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_1_DATVAL = 0x4000;
        constexpr   int ADC_DAT_1_DATVAL_OFFSET = 14;
        constexpr   int ADC_DAT_1_DATVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_1_DATA = 0x3fff;
        constexpr   int ADC_DAT_1_DATA_OFFSET = 0;
        constexpr   int ADC_DAT_1_DATA_RESET = 0x0;
        // Definitions for RFCOM_RFC::INVENTORY_1
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_1 = 0x13f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_1_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_1_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_1_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_1_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_1_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_1_EEROM_SDA_RESET = 0x0;
      // End Module RFCOM
      // Begin Module RFPORT
        // Definitions for RFPORT_RFP::P_SRC_IN_1
        constexpr  XDB::REG_ADDR_TYPE P_SRC_IN_1 = 0x130;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_1_NOISE_ON_WE = 0x200;
        constexpr   int P_SRC_IN_1_NOISE_ON_WE_OFFSET = 9;
        constexpr   int P_SRC_IN_1_NOISE_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_1_NOISE_ON = 0x100;
        constexpr   int P_SRC_IN_1_NOISE_ON_OFFSET = 8;
        constexpr   int P_SRC_IN_1_NOISE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_1_SRCIN1_WE = 0x80;
        constexpr   int P_SRC_IN_1_SRCIN1_WE_OFFSET = 7;
        constexpr   int P_SRC_IN_1_SRCIN1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_1_U1 = 0x40;
        constexpr   int P_SRC_IN_1_U1_OFFSET = 6;
        constexpr   int P_SRC_IN_1_U1_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_1_U8 = 0x20;
        constexpr   int P_SRC_IN_1_U8_OFFSET = 5;
        constexpr   int P_SRC_IN_1_U8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_1_U37 = 0x10;
        constexpr   int P_SRC_IN_1_U37_OFFSET = 4;
        constexpr   int P_SRC_IN_1_U37_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_1_SRCIN0_WE = 0x8;
        constexpr   int P_SRC_IN_1_SRCIN0_WE_OFFSET = 3;
        constexpr   int P_SRC_IN_1_SRCIN0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_1_U14 = 0x4;
        constexpr   int P_SRC_IN_1_U14_OFFSET = 2;
        constexpr   int P_SRC_IN_1_U14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_1_U19 = 0x2;
        constexpr   int P_SRC_IN_1_U19_OFFSET = 1;
        constexpr   int P_SRC_IN_1_U19_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_1_U20 = 0x1;
        constexpr   int P_SRC_IN_1_U20_OFFSET = 0;
        constexpr   int P_SRC_IN_1_U20_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_SRC_PORT_1
        constexpr  XDB::REG_ADDR_TYPE P_SRC_PORT_1 = 0x131;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_1_U25U30U119_WE = 0x800;
        constexpr   int P_SRC_PORT_1_U25U30U119_WE_OFFSET = 11;
        constexpr   int P_SRC_PORT_1_U25U30U119_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_1_U25 = 0x400;
        constexpr   int P_SRC_PORT_1_U25_OFFSET = 10;
        constexpr   int P_SRC_PORT_1_U25_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_1_U30 = 0x200;
        constexpr   int P_SRC_PORT_1_U30_OFFSET = 9;
        constexpr   int P_SRC_PORT_1_U30_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_1_U119 = 0x100;
        constexpr   int P_SRC_PORT_1_U119_OFFSET = 8;
        constexpr   int P_SRC_PORT_1_U119_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_1_U26_WE = 0x80;
        constexpr   int P_SRC_PORT_1_U26_WE_OFFSET = 7;
        constexpr   int P_SRC_PORT_1_U26_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_1_U26 = 0x40;
        constexpr   int P_SRC_PORT_1_U26_OFFSET = 6;
        constexpr   int P_SRC_PORT_1_U26_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_1_U34_WE = 0x20;
        constexpr   int P_SRC_PORT_1_U34_WE_OFFSET = 5;
        constexpr   int P_SRC_PORT_1_U34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_1_U34 = 0x10;
        constexpr   int P_SRC_PORT_1_U34_OFFSET = 4;
        constexpr   int P_SRC_PORT_1_U34_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_1_U7_WE = 0x8;
        constexpr   int P_SRC_PORT_1_U7_WE_OFFSET = 3;
        constexpr   int P_SRC_PORT_1_U7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_1_U7 = 0x4;
        constexpr   int P_SRC_PORT_1_U7_OFFSET = 2;
        constexpr   int P_SRC_PORT_1_U7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_1_U31_WE = 0x2;
        constexpr   int P_SRC_PORT_1_U31_WE_OFFSET = 1;
        constexpr   int P_SRC_PORT_1_U31_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_1_U31 = 0x1;
        constexpr   int P_SRC_PORT_1_U31_OFFSET = 0;
        constexpr   int P_SRC_PORT_1_U31_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_LNA1_1
        constexpr  XDB::REG_ADDR_TYPE P_LNA1_1 = 0x132;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_1_LNA1_3_WE = 0x8000;
        constexpr   int P_LNA1_1_LNA1_3_WE_OFFSET = 15;
        constexpr   int P_LNA1_1_LNA1_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_1_U50 = 0x4000;
        constexpr   int P_LNA1_1_U50_OFFSET = 14;
        constexpr   int P_LNA1_1_U50_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_1_U52 = 0x2000;
        constexpr   int P_LNA1_1_U52_OFFSET = 13;
        constexpr   int P_LNA1_1_U52_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_1_U53 = 0x1000;
        constexpr   int P_LNA1_1_U53_OFFSET = 12;
        constexpr   int P_LNA1_1_U53_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_1_LNA1_2_WE = 0x800;
        constexpr   int P_LNA1_1_LNA1_2_WE_OFFSET = 11;
        constexpr   int P_LNA1_1_LNA1_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_1_U45 = 0x400;
        constexpr   int P_LNA1_1_U45_OFFSET = 10;
        constexpr   int P_LNA1_1_U45_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_1_U47 = 0x200;
        constexpr   int P_LNA1_1_U47_OFFSET = 9;
        constexpr   int P_LNA1_1_U47_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_1_U48 = 0x100;
        constexpr   int P_LNA1_1_U48_OFFSET = 8;
        constexpr   int P_LNA1_1_U48_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_1_LNA1_1_WE = 0x80;
        constexpr   int P_LNA1_1_LNA1_1_WE_OFFSET = 7;
        constexpr   int P_LNA1_1_LNA1_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_1_U2 = 0x40;
        constexpr   int P_LNA1_1_U2_OFFSET = 6;
        constexpr   int P_LNA1_1_U2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_1_U4 = 0x20;
        constexpr   int P_LNA1_1_U4_OFFSET = 5;
        constexpr   int P_LNA1_1_U4_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_1_U67 = 0x10;
        constexpr   int P_LNA1_1_U67_OFFSET = 4;
        constexpr   int P_LNA1_1_U67_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_1_LNA1_0_WE = 0x8;
        constexpr   int P_LNA1_1_LNA1_0_WE_OFFSET = 3;
        constexpr   int P_LNA1_1_LNA1_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_1_U40 = 0x4;
        constexpr   int P_LNA1_1_U40_OFFSET = 2;
        constexpr   int P_LNA1_1_U40_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_1_U42 = 0x2;
        constexpr   int P_LNA1_1_U42_OFFSET = 1;
        constexpr   int P_LNA1_1_U42_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_1_U43 = 0x1;
        constexpr   int P_LNA1_1_U43_OFFSET = 0;
        constexpr   int P_LNA1_1_U43_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_LNA2_1
        constexpr  XDB::REG_ADDR_TYPE P_LNA2_1 = 0x133;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_1_U54_WE = 0x20;
        constexpr   int P_LNA2_1_U54_WE_OFFSET = 5;
        constexpr   int P_LNA2_1_U54_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_1_U54 = 0x10;
        constexpr   int P_LNA2_1_U54_OFFSET = 4;
        constexpr   int P_LNA2_1_U54_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_1_U55_WE = 0x8;
        constexpr   int P_LNA2_1_U55_WE_OFFSET = 3;
        constexpr   int P_LNA2_1_U55_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_1_U55 = 0x4;
        constexpr   int P_LNA2_1_U55_OFFSET = 2;
        constexpr   int P_LNA2_1_U55_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_1_U13_WE = 0x2;
        constexpr   int P_LNA2_1_U13_WE_OFFSET = 1;
        constexpr   int P_LNA2_1_U13_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_1_U13 = 0x1;
        constexpr   int P_LNA2_1_U13_OFFSET = 0;
        constexpr   int P_LNA2_1_U13_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_VECTOR_1
        constexpr  XDB::REG_ADDR_TYPE P_VECTOR_1 = 0x134;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_1_U49_WE = 0x8000;
        constexpr   int P_VECTOR_1_U49_WE_OFFSET = 15;
        constexpr   int P_VECTOR_1_U49_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_1_U49 = 0x4000;
        constexpr   int P_VECTOR_1_U49_OFFSET = 14;
        constexpr   int P_VECTOR_1_U49_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_1_U27_WE = 0x2000;
        constexpr   int P_VECTOR_1_U27_WE_OFFSET = 13;
        constexpr   int P_VECTOR_1_U27_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_1_U27 = 0x1000;
        constexpr   int P_VECTOR_1_U27_OFFSET = 12;
        constexpr   int P_VECTOR_1_U27_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_1_U44_WE = 0x800;
        constexpr   int P_VECTOR_1_U44_WE_OFFSET = 11;
        constexpr   int P_VECTOR_1_U44_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_1_U44 = 0x400;
        constexpr   int P_VECTOR_1_U44_OFFSET = 10;
        constexpr   int P_VECTOR_1_U44_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_1_U35_WE = 0x200;
        constexpr   int P_VECTOR_1_U35_WE_OFFSET = 9;
        constexpr   int P_VECTOR_1_U35_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_1_U35 = 0x100;
        constexpr   int P_VECTOR_1_U35_OFFSET = 8;
        constexpr   int P_VECTOR_1_U35_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_1_U29_WE = 0x80;
        constexpr   int P_VECTOR_1_U29_WE_OFFSET = 7;
        constexpr   int P_VECTOR_1_U29_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_1_U29 = 0x40;
        constexpr   int P_VECTOR_1_U29_OFFSET = 6;
        constexpr   int P_VECTOR_1_U29_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_1_U10_WE = 0x20;
        constexpr   int P_VECTOR_1_U10_WE_OFFSET = 5;
        constexpr   int P_VECTOR_1_U10_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_1_U10 = 0x10;
        constexpr   int P_VECTOR_1_U10_OFFSET = 4;
        constexpr   int P_VECTOR_1_U10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_1_U39_WE = 0x8;
        constexpr   int P_VECTOR_1_U39_WE_OFFSET = 3;
        constexpr   int P_VECTOR_1_U39_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_1_U39 = 0x4;
        constexpr   int P_VECTOR_1_U39_OFFSET = 2;
        constexpr   int P_VECTOR_1_U39_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_1_U32_WE = 0x2;
        constexpr   int P_VECTOR_1_U32_WE_OFFSET = 1;
        constexpr   int P_VECTOR_1_U32_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_1_U32 = 0x1;
        constexpr   int P_VECTOR_1_U32_OFFSET = 0;
        constexpr   int P_VECTOR_1_U32_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_RF1_1
        constexpr  XDB::REG_ADDR_TYPE P_RF1_1 = 0x135;
        constexpr   XDB::REG_MASK_TYPE P_RF1_1_RF3_WE = 0x2000;
        constexpr   int P_RF1_1_RF3_WE_OFFSET = 13;
        constexpr   int P_RF1_1_RF3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_1_U60 = 0x1000;
        constexpr   int P_RF1_1_U60_OFFSET = 12;
        constexpr   int P_RF1_1_U60_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_1_U63 = 0x800;
        constexpr   int P_RF1_1_U63_OFFSET = 11;
        constexpr   int P_RF1_1_U63_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_1_RF2_WE = 0x400;
        constexpr   int P_RF1_1_RF2_WE_OFFSET = 10;
        constexpr   int P_RF1_1_RF2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_1_U61 = 0x200;
        constexpr   int P_RF1_1_U61_OFFSET = 9;
        constexpr   int P_RF1_1_U61_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_1_U62 = 0x100;
        constexpr   int P_RF1_1_U62_OFFSET = 8;
        constexpr   int P_RF1_1_U62_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_1_RF1_WE = 0x80;
        constexpr   int P_RF1_1_RF1_WE_OFFSET = 7;
        constexpr   int P_RF1_1_RF1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_1_U70 = 0x40;
        constexpr   int P_RF1_1_U70_OFFSET = 6;
        constexpr   int P_RF1_1_U70_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_1_U71 = 0x20;
        constexpr   int P_RF1_1_U71_OFFSET = 5;
        constexpr   int P_RF1_1_U71_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_1_U73 = 0x10;
        constexpr   int P_RF1_1_U73_OFFSET = 4;
        constexpr   int P_RF1_1_U73_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_1_RF0_WE = 0x8;
        constexpr   int P_RF1_1_RF0_WE_OFFSET = 3;
        constexpr   int P_RF1_1_RF0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_1_U56 = 0x4;
        constexpr   int P_RF1_1_U56_OFFSET = 2;
        constexpr   int P_RF1_1_U56_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_1_U57 = 0x2;
        constexpr   int P_RF1_1_U57_OFFSET = 1;
        constexpr   int P_RF1_1_U57_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_1_U59 = 0x1;
        constexpr   int P_RF1_1_U59_OFFSET = 0;
        constexpr   int P_RF1_1_U59_RESET = 0x1;
        // Definitions for RFPORT_RFP::P_RF2_1
        constexpr  XDB::REG_ADDR_TYPE P_RF2_1 = 0x136;
        constexpr   XDB::REG_MASK_TYPE P_RF2_1_U120_WE = 0x10;
        constexpr   int P_RF2_1_U120_WE_OFFSET = 4;
        constexpr   int P_RF2_1_U120_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_1_U120 = 0x8;
        constexpr   int P_RF2_1_U120_OFFSET = 3;
        constexpr   int P_RF2_1_U120_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_1_RF2_WE = 0x4;
        constexpr   int P_RF2_1_RF2_WE_OFFSET = 2;
        constexpr   int P_RF2_1_RF2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_1_U100 = 0x2;
        constexpr   int P_RF2_1_U100_OFFSET = 1;
        constexpr   int P_RF2_1_U100_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_1_U104 = 0x1;
        constexpr   int P_RF2_1_U104_OFFSET = 0;
        constexpr   int P_RF2_1_U104_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_IF_1
        constexpr  XDB::REG_ADDR_TYPE P_IF_1 = 0x137;
        constexpr   XDB::REG_MASK_TYPE P_IF_1_IF3_WE = 0x8000;
        constexpr   int P_IF_1_IF3_WE_OFFSET = 15;
        constexpr   int P_IF_1_IF3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_1_U90 = 0x4000;
        constexpr   int P_IF_1_U90_OFFSET = 14;
        constexpr   int P_IF_1_U90_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_1_U92 = 0x2000;
        constexpr   int P_IF_1_U92_OFFSET = 13;
        constexpr   int P_IF_1_U92_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_1_IF2_WE = 0x1000;
        constexpr   int P_IF_1_IF2_WE_OFFSET = 12;
        constexpr   int P_IF_1_IF2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_1_U87 = 0x800;
        constexpr   int P_IF_1_U87_OFFSET = 11;
        constexpr   int P_IF_1_U87_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_1_U93 = 0x400;
        constexpr   int P_IF_1_U93_OFFSET = 10;
        constexpr   int P_IF_1_U93_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_IF_1_IF1_WE = 0x200;
        constexpr   int P_IF_1_IF1_WE_OFFSET = 9;
        constexpr   int P_IF_1_IF1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_1_U5 = 0x100;
        constexpr   int P_IF_1_U5_OFFSET = 8;
        constexpr   int P_IF_1_U5_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_IF_1_U88 = 0x80;
        constexpr   int P_IF_1_U88_OFFSET = 7;
        constexpr   int P_IF_1_U88_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_1_U89 = 0x40;
        constexpr   int P_IF_1_U89_OFFSET = 6;
        constexpr   int P_IF_1_U89_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_IF_1_U91 = 0x20;
        constexpr   int P_IF_1_U91_OFFSET = 5;
        constexpr   int P_IF_1_U91_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_1_IF0_WE = 0x10;
        constexpr   int P_IF_1_IF0_WE_OFFSET = 4;
        constexpr   int P_IF_1_IF0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_1_U94_V2 = 0x8;
        constexpr   int P_IF_1_U94_V2_OFFSET = 3;
        constexpr   int P_IF_1_U94_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_1_U94_V1 = 0x4;
        constexpr   int P_IF_1_U94_V1_OFFSET = 2;
        constexpr   int P_IF_1_U94_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_1_U95_V2 = 0x2;
        constexpr   int P_IF_1_U95_V2_OFFSET = 1;
        constexpr   int P_IF_1_U95_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_1_U95_V1 = 0x1;
        constexpr   int P_IF_1_U95_V1_OFFSET = 0;
        constexpr   int P_IF_1_U95_V1_RESET = 0x1;
        // Definitions for RFPORT_RFP::P_DIGIPOT0_1
        constexpr  XDB::REG_ADDR_TYPE P_DIGIPOT0_1 = 0x138;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT0_1_DP0_RDACBIT = 0x200;
        constexpr   int P_DIGIPOT0_1_DP0_RDACBIT_OFFSET = 9;
        constexpr   int P_DIGIPOT0_1_DP0_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT0_1_DP0_SHUTDOWN = 0x100;
        constexpr   int P_DIGIPOT0_1_DP0_SHUTDOWN_OFFSET = 8;
        constexpr   int P_DIGIPOT0_1_DP0_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT0_1_DP0_SCALE = 0xff;
        constexpr   int P_DIGIPOT0_1_DP0_SCALE_OFFSET = 0;
        constexpr   int P_DIGIPOT0_1_DP0_SCALE_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_DIGIPOT1_1
        constexpr  XDB::REG_ADDR_TYPE P_DIGIPOT1_1 = 0x139;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT1_1_DP1_RDACBIT = 0x200;
        constexpr   int P_DIGIPOT1_1_DP1_RDACBIT_OFFSET = 9;
        constexpr   int P_DIGIPOT1_1_DP1_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT1_1_DP1_SHUTDOWN = 0x100;
        constexpr   int P_DIGIPOT1_1_DP1_SHUTDOWN_OFFSET = 8;
        constexpr   int P_DIGIPOT1_1_DP1_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT1_1_DP1_SCALE = 0xff;
        constexpr   int P_DIGIPOT1_1_DP1_SCALE_OFFSET = 0;
        constexpr   int P_DIGIPOT1_1_DP1_SCALE_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_ANA_MUX_1
        constexpr  XDB::REG_ADDR_TYPE P_ANA_MUX_1 = 0x13a;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_1_ANAMUX_C_WE = 0x4000;
        constexpr   int P_ANA_MUX_1_ANAMUX_C_WE_OFFSET = 14;
        constexpr   int P_ANA_MUX_1_ANAMUX_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_1_ANAMUX_EN_C = 0x2000;
        constexpr   int P_ANA_MUX_1_ANAMUX_EN_C_OFFSET = 13;
        constexpr   int P_ANA_MUX_1_ANAMUX_EN_C_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_1_ANAMUX_A_C = 0x1c00;
        constexpr   int P_ANA_MUX_1_ANAMUX_A_C_OFFSET = 10;
        constexpr   int P_ANA_MUX_1_ANAMUX_A_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_1_ANAMUX_B_WE = 0x200;
        constexpr   int P_ANA_MUX_1_ANAMUX_B_WE_OFFSET = 9;
        constexpr   int P_ANA_MUX_1_ANAMUX_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_1_ANAMUX_EN_B = 0x100;
        constexpr   int P_ANA_MUX_1_ANAMUX_EN_B_OFFSET = 8;
        constexpr   int P_ANA_MUX_1_ANAMUX_EN_B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_1_ANAMUX_A_B = 0xe0;
        constexpr   int P_ANA_MUX_1_ANAMUX_A_B_OFFSET = 5;
        constexpr   int P_ANA_MUX_1_ANAMUX_A_B_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_P11P5_SW_CTRL_1
        constexpr  XDB::REG_ADDR_TYPE P_P11P5_SW_CTRL_1 = 0x13b;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_1_P11P5_WE = 0x2;
        constexpr   int P_P11P5_SW_CTRL_1_P11P5_WE_OFFSET = 1;
        constexpr   int P_P11P5_SW_CTRL_1_P11P5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_1_P11P5 = 0x1;
        constexpr   int P_P11P5_SW_CTRL_1_P11P5_OFFSET = 0;
        constexpr   int P_P11P5_SW_CTRL_1_P11P5_RESET = 0x0;
      // End Module RFPORT
      // Begin Module RFCOM
        // Definitions for RFCOM_RFC::TEST_2
        constexpr  XDB::REG_ADDR_TYPE TEST_2 = 0x140;
        constexpr   XDB::REG_MASK_TYPE TEST_2_TEST = 0xffff;
        constexpr   int TEST_2_TEST_OFFSET = 0;
        constexpr   int TEST_2_TEST_RESET = 0x0;
        // Definitions for RFCOM_RFC::REV_RESET_2
        constexpr  XDB::REG_ADDR_TYPE REV_RESET_2 = 0x141;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_2_RESET = 0x8000;
        constexpr   int REV_RESET_2_RESET_OFFSET = 15;
        constexpr   int REV_RESET_2_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_2_UFMCLK_WE = 0x4000;
        constexpr   int REV_RESET_2_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RESET_2_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_2_UFMCLK = 0x2000;
        constexpr   int REV_RESET_2_UFMCLK_OFFSET = 13;
        constexpr   int REV_RESET_2_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_2_MODTYPE = 0x700;
        constexpr   int REV_RESET_2_MODTYPE_OFFSET = 8;
        constexpr   int REV_RESET_2_MODTYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_2_REV = 0xff;
        constexpr   int REV_RESET_2_REV_OFFSET = 0;
        constexpr   int REV_RESET_2_REV_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_SETUP_2
        constexpr  XDB::REG_ADDR_TYPE UFM_SETUP_2 = 0x142;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_2_UFM_BUSY = 0x8000;
        constexpr   int UFM_SETUP_2_UFM_BUSY_OFFSET = 15;
        constexpr   int UFM_SETUP_2_UFM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_2_UFM_DV = 0x4000;
        constexpr   int UFM_SETUP_2_UFM_DV_OFFSET = 14;
        constexpr   int UFM_SETUP_2_UFM_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_2_UFM_RD_REQ = 0x2000;
        constexpr   int UFM_SETUP_2_UFM_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SETUP_2_UFM_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_2_UFM_WR_REQ = 0x1000;
        constexpr   int UFM_SETUP_2_UFM_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SETUP_2_UFM_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_2_UFM_ER_REQ = 0x800;
        constexpr   int UFM_SETUP_2_UFM_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SETUP_2_UFM_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_2_UFM_ADDR_WE = 0x200;
        constexpr   int UFM_SETUP_2_UFM_ADDR_WE_OFFSET = 9;
        constexpr   int UFM_SETUP_2_UFM_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_2_UFM_ADDR = 0x1ff;
        constexpr   int UFM_SETUP_2_UFM_ADDR_OFFSET = 0;
        constexpr   int UFM_SETUP_2_UFM_ADDR_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_WDAT_2
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_2 = 0x143;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_2_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_2_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_2_UFM_WDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_RDAT_2
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_2 = 0x144;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_2_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_2_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_2_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::ATTEN_2
        constexpr  XDB::REG_ADDR_TYPE ATTEN_2 = 0x145;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_ATEN7_LE = 0x4000;
        constexpr   int ATTEN_2_ATEN7_LE_OFFSET = 14;
        constexpr   int ATTEN_2_ATEN7_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_ATEN6_LE = 0x2000;
        constexpr   int ATTEN_2_ATEN6_LE_OFFSET = 13;
        constexpr   int ATTEN_2_ATEN6_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_ATEN5_LE = 0x1000;
        constexpr   int ATTEN_2_ATEN5_LE_OFFSET = 12;
        constexpr   int ATTEN_2_ATEN5_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_ATEN4_LE = 0x800;
        constexpr   int ATTEN_2_ATEN4_LE_OFFSET = 11;
        constexpr   int ATTEN_2_ATEN4_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_ATEN3_LE = 0x400;
        constexpr   int ATTEN_2_ATEN3_LE_OFFSET = 10;
        constexpr   int ATTEN_2_ATEN3_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_ATEN2_LE = 0x200;
        constexpr   int ATTEN_2_ATEN2_LE_OFFSET = 9;
        constexpr   int ATTEN_2_ATEN2_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_ATEN1_LE = 0x100;
        constexpr   int ATTEN_2_ATEN1_LE_OFFSET = 8;
        constexpr   int ATTEN_2_ATEN1_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_2_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_2_ATEN_DAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::DET_ENA_2
        constexpr  XDB::REG_ADDR_TYPE DET_ENA_2 = 0x146;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_2_DETEN_WE = 0x20;
        constexpr   int DET_ENA_2_DETEN_WE_OFFSET = 5;
        constexpr   int DET_ENA_2_DETEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_2_DETECT_5 = 0x10;
        constexpr   int DET_ENA_2_DETECT_5_OFFSET = 4;
        constexpr   int DET_ENA_2_DETECT_5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_2_DETECT_4 = 0x8;
        constexpr   int DET_ENA_2_DETECT_4_OFFSET = 3;
        constexpr   int DET_ENA_2_DETECT_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_2_DETECT_3 = 0x4;
        constexpr   int DET_ENA_2_DETECT_3_OFFSET = 2;
        constexpr   int DET_ENA_2_DETECT_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_2_DETECT_2 = 0x2;
        constexpr   int DET_ENA_2_DETECT_2_OFFSET = 1;
        constexpr   int DET_ENA_2_DETECT_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_2_DETECT_1 = 0x1;
        constexpr   int DET_ENA_2_DETECT_1_OFFSET = 0;
        constexpr   int DET_ENA_2_DETECT_1_RESET = 0x0;
        // Definitions for RFCOM_RFC::PWR_ENA_2
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_2 = 0x148;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_POWER_10V_LO_WE = 0x200;
        constexpr   int PWR_ENA_2_POWER_10V_LO_WE_OFFSET = 9;
        constexpr   int PWR_ENA_2_POWER_10V_LO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_POWER_10V_LO = 0x100;
        constexpr   int PWR_ENA_2_POWER_10V_LO_OFFSET = 8;
        constexpr   int PWR_ENA_2_POWER_10V_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_POWER_10V_IF_WE = 0x80;
        constexpr   int PWR_ENA_2_POWER_10V_IF_WE_OFFSET = 7;
        constexpr   int PWR_ENA_2_POWER_10V_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_POWER_10V_IF = 0x40;
        constexpr   int PWR_ENA_2_POWER_10V_IF_OFFSET = 6;
        constexpr   int PWR_ENA_2_POWER_10V_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_POWER_4P5V_WE = 0x20;
        constexpr   int PWR_ENA_2_POWER_4P5V_WE_OFFSET = 5;
        constexpr   int PWR_ENA_2_POWER_4P5V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_POWER_4P5V = 0x10;
        constexpr   int PWR_ENA_2_POWER_4P5V_OFFSET = 4;
        constexpr   int PWR_ENA_2_POWER_4P5V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_POWER_8V_WE = 0x8;
        constexpr   int PWR_ENA_2_POWER_8V_WE_OFFSET = 3;
        constexpr   int PWR_ENA_2_POWER_8V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_POWER_8V = 0x4;
        constexpr   int PWR_ENA_2_POWER_8V_OFFSET = 2;
        constexpr   int PWR_ENA_2_POWER_8V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_POWER_10V_WE = 0x2;
        constexpr   int PWR_ENA_2_POWER_10V_WE_OFFSET = 1;
        constexpr   int PWR_ENA_2_POWER_10V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_2_POWER_10V = 0x1;
        constexpr   int PWR_ENA_2_POWER_10V_OFFSET = 0;
        constexpr   int PWR_ENA_2_POWER_10V_RESET = 0x0;
        // Definitions for RFCOM_RFC::ADC_CONF_2
        constexpr  XDB::REG_ADDR_TYPE ADC_CONF_2 = 0x149;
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
        // Definitions for RFCOM_RFC::ADC_DAT_2
        constexpr  XDB::REG_ADDR_TYPE ADC_DAT_2 = 0x14a;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_2_SOFTINIT = 0x8000;
        constexpr   int ADC_DAT_2_SOFTINIT_OFFSET = 15;
        constexpr   int ADC_DAT_2_SOFTINIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_2_DATVAL = 0x4000;
        constexpr   int ADC_DAT_2_DATVAL_OFFSET = 14;
        constexpr   int ADC_DAT_2_DATVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_2_DATA = 0x3fff;
        constexpr   int ADC_DAT_2_DATA_OFFSET = 0;
        constexpr   int ADC_DAT_2_DATA_RESET = 0x0;
        // Definitions for RFCOM_RFC::INVENTORY_2
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_2 = 0x15f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_2_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_2_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_2_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_2_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_2_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_2_EEROM_SDA_RESET = 0x0;
      // End Module RFCOM
      // Begin Module RFPORT
        // Definitions for RFPORT_RFP::P_SRC_IN_2
        constexpr  XDB::REG_ADDR_TYPE P_SRC_IN_2 = 0x150;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_2_NOISE_ON_WE = 0x200;
        constexpr   int P_SRC_IN_2_NOISE_ON_WE_OFFSET = 9;
        constexpr   int P_SRC_IN_2_NOISE_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_2_NOISE_ON = 0x100;
        constexpr   int P_SRC_IN_2_NOISE_ON_OFFSET = 8;
        constexpr   int P_SRC_IN_2_NOISE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_2_SRCIN1_WE = 0x80;
        constexpr   int P_SRC_IN_2_SRCIN1_WE_OFFSET = 7;
        constexpr   int P_SRC_IN_2_SRCIN1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_2_U1 = 0x40;
        constexpr   int P_SRC_IN_2_U1_OFFSET = 6;
        constexpr   int P_SRC_IN_2_U1_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_2_U8 = 0x20;
        constexpr   int P_SRC_IN_2_U8_OFFSET = 5;
        constexpr   int P_SRC_IN_2_U8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_2_U37 = 0x10;
        constexpr   int P_SRC_IN_2_U37_OFFSET = 4;
        constexpr   int P_SRC_IN_2_U37_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_2_SRCIN0_WE = 0x8;
        constexpr   int P_SRC_IN_2_SRCIN0_WE_OFFSET = 3;
        constexpr   int P_SRC_IN_2_SRCIN0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_2_U14 = 0x4;
        constexpr   int P_SRC_IN_2_U14_OFFSET = 2;
        constexpr   int P_SRC_IN_2_U14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_2_U19 = 0x2;
        constexpr   int P_SRC_IN_2_U19_OFFSET = 1;
        constexpr   int P_SRC_IN_2_U19_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_2_U20 = 0x1;
        constexpr   int P_SRC_IN_2_U20_OFFSET = 0;
        constexpr   int P_SRC_IN_2_U20_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_SRC_PORT_2
        constexpr  XDB::REG_ADDR_TYPE P_SRC_PORT_2 = 0x151;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_2_U25U30U119_WE = 0x800;
        constexpr   int P_SRC_PORT_2_U25U30U119_WE_OFFSET = 11;
        constexpr   int P_SRC_PORT_2_U25U30U119_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_2_U25 = 0x400;
        constexpr   int P_SRC_PORT_2_U25_OFFSET = 10;
        constexpr   int P_SRC_PORT_2_U25_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_2_U30 = 0x200;
        constexpr   int P_SRC_PORT_2_U30_OFFSET = 9;
        constexpr   int P_SRC_PORT_2_U30_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_2_U119 = 0x100;
        constexpr   int P_SRC_PORT_2_U119_OFFSET = 8;
        constexpr   int P_SRC_PORT_2_U119_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_2_U26_WE = 0x80;
        constexpr   int P_SRC_PORT_2_U26_WE_OFFSET = 7;
        constexpr   int P_SRC_PORT_2_U26_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_2_U26 = 0x40;
        constexpr   int P_SRC_PORT_2_U26_OFFSET = 6;
        constexpr   int P_SRC_PORT_2_U26_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_2_U34_WE = 0x20;
        constexpr   int P_SRC_PORT_2_U34_WE_OFFSET = 5;
        constexpr   int P_SRC_PORT_2_U34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_2_U34 = 0x10;
        constexpr   int P_SRC_PORT_2_U34_OFFSET = 4;
        constexpr   int P_SRC_PORT_2_U34_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_2_U7_WE = 0x8;
        constexpr   int P_SRC_PORT_2_U7_WE_OFFSET = 3;
        constexpr   int P_SRC_PORT_2_U7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_2_U7 = 0x4;
        constexpr   int P_SRC_PORT_2_U7_OFFSET = 2;
        constexpr   int P_SRC_PORT_2_U7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_2_U31_WE = 0x2;
        constexpr   int P_SRC_PORT_2_U31_WE_OFFSET = 1;
        constexpr   int P_SRC_PORT_2_U31_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_2_U31 = 0x1;
        constexpr   int P_SRC_PORT_2_U31_OFFSET = 0;
        constexpr   int P_SRC_PORT_2_U31_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_LNA1_2
        constexpr  XDB::REG_ADDR_TYPE P_LNA1_2 = 0x152;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_2_LNA1_3_WE = 0x8000;
        constexpr   int P_LNA1_2_LNA1_3_WE_OFFSET = 15;
        constexpr   int P_LNA1_2_LNA1_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_2_U50 = 0x4000;
        constexpr   int P_LNA1_2_U50_OFFSET = 14;
        constexpr   int P_LNA1_2_U50_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_2_U52 = 0x2000;
        constexpr   int P_LNA1_2_U52_OFFSET = 13;
        constexpr   int P_LNA1_2_U52_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_2_U53 = 0x1000;
        constexpr   int P_LNA1_2_U53_OFFSET = 12;
        constexpr   int P_LNA1_2_U53_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_2_LNA1_2_WE = 0x800;
        constexpr   int P_LNA1_2_LNA1_2_WE_OFFSET = 11;
        constexpr   int P_LNA1_2_LNA1_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_2_U45 = 0x400;
        constexpr   int P_LNA1_2_U45_OFFSET = 10;
        constexpr   int P_LNA1_2_U45_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_2_U47 = 0x200;
        constexpr   int P_LNA1_2_U47_OFFSET = 9;
        constexpr   int P_LNA1_2_U47_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_2_U48 = 0x100;
        constexpr   int P_LNA1_2_U48_OFFSET = 8;
        constexpr   int P_LNA1_2_U48_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_2_LNA1_1_WE = 0x80;
        constexpr   int P_LNA1_2_LNA1_1_WE_OFFSET = 7;
        constexpr   int P_LNA1_2_LNA1_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_2_U2 = 0x40;
        constexpr   int P_LNA1_2_U2_OFFSET = 6;
        constexpr   int P_LNA1_2_U2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_2_U4 = 0x20;
        constexpr   int P_LNA1_2_U4_OFFSET = 5;
        constexpr   int P_LNA1_2_U4_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_2_U67 = 0x10;
        constexpr   int P_LNA1_2_U67_OFFSET = 4;
        constexpr   int P_LNA1_2_U67_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_2_LNA1_0_WE = 0x8;
        constexpr   int P_LNA1_2_LNA1_0_WE_OFFSET = 3;
        constexpr   int P_LNA1_2_LNA1_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_2_U40 = 0x4;
        constexpr   int P_LNA1_2_U40_OFFSET = 2;
        constexpr   int P_LNA1_2_U40_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_2_U42 = 0x2;
        constexpr   int P_LNA1_2_U42_OFFSET = 1;
        constexpr   int P_LNA1_2_U42_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_2_U43 = 0x1;
        constexpr   int P_LNA1_2_U43_OFFSET = 0;
        constexpr   int P_LNA1_2_U43_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_LNA2_2
        constexpr  XDB::REG_ADDR_TYPE P_LNA2_2 = 0x153;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_2_U54_WE = 0x20;
        constexpr   int P_LNA2_2_U54_WE_OFFSET = 5;
        constexpr   int P_LNA2_2_U54_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_2_U54 = 0x10;
        constexpr   int P_LNA2_2_U54_OFFSET = 4;
        constexpr   int P_LNA2_2_U54_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_2_U55_WE = 0x8;
        constexpr   int P_LNA2_2_U55_WE_OFFSET = 3;
        constexpr   int P_LNA2_2_U55_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_2_U55 = 0x4;
        constexpr   int P_LNA2_2_U55_OFFSET = 2;
        constexpr   int P_LNA2_2_U55_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_2_U13_WE = 0x2;
        constexpr   int P_LNA2_2_U13_WE_OFFSET = 1;
        constexpr   int P_LNA2_2_U13_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_2_U13 = 0x1;
        constexpr   int P_LNA2_2_U13_OFFSET = 0;
        constexpr   int P_LNA2_2_U13_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_VECTOR_2
        constexpr  XDB::REG_ADDR_TYPE P_VECTOR_2 = 0x154;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_2_U49_WE = 0x8000;
        constexpr   int P_VECTOR_2_U49_WE_OFFSET = 15;
        constexpr   int P_VECTOR_2_U49_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_2_U49 = 0x4000;
        constexpr   int P_VECTOR_2_U49_OFFSET = 14;
        constexpr   int P_VECTOR_2_U49_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_2_U27_WE = 0x2000;
        constexpr   int P_VECTOR_2_U27_WE_OFFSET = 13;
        constexpr   int P_VECTOR_2_U27_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_2_U27 = 0x1000;
        constexpr   int P_VECTOR_2_U27_OFFSET = 12;
        constexpr   int P_VECTOR_2_U27_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_2_U44_WE = 0x800;
        constexpr   int P_VECTOR_2_U44_WE_OFFSET = 11;
        constexpr   int P_VECTOR_2_U44_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_2_U44 = 0x400;
        constexpr   int P_VECTOR_2_U44_OFFSET = 10;
        constexpr   int P_VECTOR_2_U44_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_2_U35_WE = 0x200;
        constexpr   int P_VECTOR_2_U35_WE_OFFSET = 9;
        constexpr   int P_VECTOR_2_U35_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_2_U35 = 0x100;
        constexpr   int P_VECTOR_2_U35_OFFSET = 8;
        constexpr   int P_VECTOR_2_U35_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_2_U29_WE = 0x80;
        constexpr   int P_VECTOR_2_U29_WE_OFFSET = 7;
        constexpr   int P_VECTOR_2_U29_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_2_U29 = 0x40;
        constexpr   int P_VECTOR_2_U29_OFFSET = 6;
        constexpr   int P_VECTOR_2_U29_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_2_U10_WE = 0x20;
        constexpr   int P_VECTOR_2_U10_WE_OFFSET = 5;
        constexpr   int P_VECTOR_2_U10_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_2_U10 = 0x10;
        constexpr   int P_VECTOR_2_U10_OFFSET = 4;
        constexpr   int P_VECTOR_2_U10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_2_U39_WE = 0x8;
        constexpr   int P_VECTOR_2_U39_WE_OFFSET = 3;
        constexpr   int P_VECTOR_2_U39_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_2_U39 = 0x4;
        constexpr   int P_VECTOR_2_U39_OFFSET = 2;
        constexpr   int P_VECTOR_2_U39_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_2_U32_WE = 0x2;
        constexpr   int P_VECTOR_2_U32_WE_OFFSET = 1;
        constexpr   int P_VECTOR_2_U32_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_2_U32 = 0x1;
        constexpr   int P_VECTOR_2_U32_OFFSET = 0;
        constexpr   int P_VECTOR_2_U32_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_RF1_2
        constexpr  XDB::REG_ADDR_TYPE P_RF1_2 = 0x155;
        constexpr   XDB::REG_MASK_TYPE P_RF1_2_RF3_WE = 0x2000;
        constexpr   int P_RF1_2_RF3_WE_OFFSET = 13;
        constexpr   int P_RF1_2_RF3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_2_U60 = 0x1000;
        constexpr   int P_RF1_2_U60_OFFSET = 12;
        constexpr   int P_RF1_2_U60_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_2_U63 = 0x800;
        constexpr   int P_RF1_2_U63_OFFSET = 11;
        constexpr   int P_RF1_2_U63_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_2_RF2_WE = 0x400;
        constexpr   int P_RF1_2_RF2_WE_OFFSET = 10;
        constexpr   int P_RF1_2_RF2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_2_U61 = 0x200;
        constexpr   int P_RF1_2_U61_OFFSET = 9;
        constexpr   int P_RF1_2_U61_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_2_U62 = 0x100;
        constexpr   int P_RF1_2_U62_OFFSET = 8;
        constexpr   int P_RF1_2_U62_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_2_RF1_WE = 0x80;
        constexpr   int P_RF1_2_RF1_WE_OFFSET = 7;
        constexpr   int P_RF1_2_RF1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_2_U70 = 0x40;
        constexpr   int P_RF1_2_U70_OFFSET = 6;
        constexpr   int P_RF1_2_U70_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_2_U71 = 0x20;
        constexpr   int P_RF1_2_U71_OFFSET = 5;
        constexpr   int P_RF1_2_U71_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_2_U73 = 0x10;
        constexpr   int P_RF1_2_U73_OFFSET = 4;
        constexpr   int P_RF1_2_U73_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_2_RF0_WE = 0x8;
        constexpr   int P_RF1_2_RF0_WE_OFFSET = 3;
        constexpr   int P_RF1_2_RF0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_2_U56 = 0x4;
        constexpr   int P_RF1_2_U56_OFFSET = 2;
        constexpr   int P_RF1_2_U56_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_2_U57 = 0x2;
        constexpr   int P_RF1_2_U57_OFFSET = 1;
        constexpr   int P_RF1_2_U57_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_2_U59 = 0x1;
        constexpr   int P_RF1_2_U59_OFFSET = 0;
        constexpr   int P_RF1_2_U59_RESET = 0x1;
        // Definitions for RFPORT_RFP::P_RF2_2
        constexpr  XDB::REG_ADDR_TYPE P_RF2_2 = 0x156;
        constexpr   XDB::REG_MASK_TYPE P_RF2_2_U120_WE = 0x10;
        constexpr   int P_RF2_2_U120_WE_OFFSET = 4;
        constexpr   int P_RF2_2_U120_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_2_U120 = 0x8;
        constexpr   int P_RF2_2_U120_OFFSET = 3;
        constexpr   int P_RF2_2_U120_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_2_RF2_WE = 0x4;
        constexpr   int P_RF2_2_RF2_WE_OFFSET = 2;
        constexpr   int P_RF2_2_RF2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_2_U100 = 0x2;
        constexpr   int P_RF2_2_U100_OFFSET = 1;
        constexpr   int P_RF2_2_U100_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_2_U104 = 0x1;
        constexpr   int P_RF2_2_U104_OFFSET = 0;
        constexpr   int P_RF2_2_U104_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_IF_2
        constexpr  XDB::REG_ADDR_TYPE P_IF_2 = 0x157;
        constexpr   XDB::REG_MASK_TYPE P_IF_2_IF3_WE = 0x8000;
        constexpr   int P_IF_2_IF3_WE_OFFSET = 15;
        constexpr   int P_IF_2_IF3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_2_U90 = 0x4000;
        constexpr   int P_IF_2_U90_OFFSET = 14;
        constexpr   int P_IF_2_U90_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_2_U92 = 0x2000;
        constexpr   int P_IF_2_U92_OFFSET = 13;
        constexpr   int P_IF_2_U92_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_2_IF2_WE = 0x1000;
        constexpr   int P_IF_2_IF2_WE_OFFSET = 12;
        constexpr   int P_IF_2_IF2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_2_U87 = 0x800;
        constexpr   int P_IF_2_U87_OFFSET = 11;
        constexpr   int P_IF_2_U87_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_2_U93 = 0x400;
        constexpr   int P_IF_2_U93_OFFSET = 10;
        constexpr   int P_IF_2_U93_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_IF_2_IF1_WE = 0x200;
        constexpr   int P_IF_2_IF1_WE_OFFSET = 9;
        constexpr   int P_IF_2_IF1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_2_U5 = 0x100;
        constexpr   int P_IF_2_U5_OFFSET = 8;
        constexpr   int P_IF_2_U5_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_IF_2_U88 = 0x80;
        constexpr   int P_IF_2_U88_OFFSET = 7;
        constexpr   int P_IF_2_U88_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_2_U89 = 0x40;
        constexpr   int P_IF_2_U89_OFFSET = 6;
        constexpr   int P_IF_2_U89_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_IF_2_U91 = 0x20;
        constexpr   int P_IF_2_U91_OFFSET = 5;
        constexpr   int P_IF_2_U91_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_2_IF0_WE = 0x10;
        constexpr   int P_IF_2_IF0_WE_OFFSET = 4;
        constexpr   int P_IF_2_IF0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_2_U94_V2 = 0x8;
        constexpr   int P_IF_2_U94_V2_OFFSET = 3;
        constexpr   int P_IF_2_U94_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_2_U94_V1 = 0x4;
        constexpr   int P_IF_2_U94_V1_OFFSET = 2;
        constexpr   int P_IF_2_U94_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_2_U95_V2 = 0x2;
        constexpr   int P_IF_2_U95_V2_OFFSET = 1;
        constexpr   int P_IF_2_U95_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_2_U95_V1 = 0x1;
        constexpr   int P_IF_2_U95_V1_OFFSET = 0;
        constexpr   int P_IF_2_U95_V1_RESET = 0x1;
        // Definitions for RFPORT_RFP::P_DIGIPOT0_2
        constexpr  XDB::REG_ADDR_TYPE P_DIGIPOT0_2 = 0x158;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT0_2_DP0_RDACBIT = 0x200;
        constexpr   int P_DIGIPOT0_2_DP0_RDACBIT_OFFSET = 9;
        constexpr   int P_DIGIPOT0_2_DP0_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT0_2_DP0_SHUTDOWN = 0x100;
        constexpr   int P_DIGIPOT0_2_DP0_SHUTDOWN_OFFSET = 8;
        constexpr   int P_DIGIPOT0_2_DP0_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT0_2_DP0_SCALE = 0xff;
        constexpr   int P_DIGIPOT0_2_DP0_SCALE_OFFSET = 0;
        constexpr   int P_DIGIPOT0_2_DP0_SCALE_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_DIGIPOT1_2
        constexpr  XDB::REG_ADDR_TYPE P_DIGIPOT1_2 = 0x159;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT1_2_DP1_RDACBIT = 0x200;
        constexpr   int P_DIGIPOT1_2_DP1_RDACBIT_OFFSET = 9;
        constexpr   int P_DIGIPOT1_2_DP1_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT1_2_DP1_SHUTDOWN = 0x100;
        constexpr   int P_DIGIPOT1_2_DP1_SHUTDOWN_OFFSET = 8;
        constexpr   int P_DIGIPOT1_2_DP1_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT1_2_DP1_SCALE = 0xff;
        constexpr   int P_DIGIPOT1_2_DP1_SCALE_OFFSET = 0;
        constexpr   int P_DIGIPOT1_2_DP1_SCALE_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_ANA_MUX_2
        constexpr  XDB::REG_ADDR_TYPE P_ANA_MUX_2 = 0x15a;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_2_ANAMUX_C_WE = 0x4000;
        constexpr   int P_ANA_MUX_2_ANAMUX_C_WE_OFFSET = 14;
        constexpr   int P_ANA_MUX_2_ANAMUX_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_2_ANAMUX_EN_C = 0x2000;
        constexpr   int P_ANA_MUX_2_ANAMUX_EN_C_OFFSET = 13;
        constexpr   int P_ANA_MUX_2_ANAMUX_EN_C_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_2_ANAMUX_A_C = 0x1c00;
        constexpr   int P_ANA_MUX_2_ANAMUX_A_C_OFFSET = 10;
        constexpr   int P_ANA_MUX_2_ANAMUX_A_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_2_ANAMUX_B_WE = 0x200;
        constexpr   int P_ANA_MUX_2_ANAMUX_B_WE_OFFSET = 9;
        constexpr   int P_ANA_MUX_2_ANAMUX_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_2_ANAMUX_EN_B = 0x100;
        constexpr   int P_ANA_MUX_2_ANAMUX_EN_B_OFFSET = 8;
        constexpr   int P_ANA_MUX_2_ANAMUX_EN_B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_2_ANAMUX_A_B = 0xe0;
        constexpr   int P_ANA_MUX_2_ANAMUX_A_B_OFFSET = 5;
        constexpr   int P_ANA_MUX_2_ANAMUX_A_B_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_P11P5_SW_CTRL_2
        constexpr  XDB::REG_ADDR_TYPE P_P11P5_SW_CTRL_2 = 0x15b;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_2_P11P5_WE = 0x2;
        constexpr   int P_P11P5_SW_CTRL_2_P11P5_WE_OFFSET = 1;
        constexpr   int P_P11P5_SW_CTRL_2_P11P5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_2_P11P5 = 0x1;
        constexpr   int P_P11P5_SW_CTRL_2_P11P5_OFFSET = 0;
        constexpr   int P_P11P5_SW_CTRL_2_P11P5_RESET = 0x0;
      // End Module RFPORT
      // Begin Module RFCOM
        // Definitions for RFCOM_RFC::TEST_3
        constexpr  XDB::REG_ADDR_TYPE TEST_3 = 0x160;
        constexpr   XDB::REG_MASK_TYPE TEST_3_TEST = 0xffff;
        constexpr   int TEST_3_TEST_OFFSET = 0;
        constexpr   int TEST_3_TEST_RESET = 0x0;
        // Definitions for RFCOM_RFC::REV_RESET_3
        constexpr  XDB::REG_ADDR_TYPE REV_RESET_3 = 0x161;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_3_RESET = 0x8000;
        constexpr   int REV_RESET_3_RESET_OFFSET = 15;
        constexpr   int REV_RESET_3_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_3_UFMCLK_WE = 0x4000;
        constexpr   int REV_RESET_3_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RESET_3_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_3_UFMCLK = 0x2000;
        constexpr   int REV_RESET_3_UFMCLK_OFFSET = 13;
        constexpr   int REV_RESET_3_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_3_MODTYPE = 0x700;
        constexpr   int REV_RESET_3_MODTYPE_OFFSET = 8;
        constexpr   int REV_RESET_3_MODTYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_3_REV = 0xff;
        constexpr   int REV_RESET_3_REV_OFFSET = 0;
        constexpr   int REV_RESET_3_REV_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_SETUP_3
        constexpr  XDB::REG_ADDR_TYPE UFM_SETUP_3 = 0x162;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_3_UFM_BUSY = 0x8000;
        constexpr   int UFM_SETUP_3_UFM_BUSY_OFFSET = 15;
        constexpr   int UFM_SETUP_3_UFM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_3_UFM_DV = 0x4000;
        constexpr   int UFM_SETUP_3_UFM_DV_OFFSET = 14;
        constexpr   int UFM_SETUP_3_UFM_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_3_UFM_RD_REQ = 0x2000;
        constexpr   int UFM_SETUP_3_UFM_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SETUP_3_UFM_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_3_UFM_WR_REQ = 0x1000;
        constexpr   int UFM_SETUP_3_UFM_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SETUP_3_UFM_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_3_UFM_ER_REQ = 0x800;
        constexpr   int UFM_SETUP_3_UFM_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SETUP_3_UFM_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_3_UFM_ADDR_WE = 0x200;
        constexpr   int UFM_SETUP_3_UFM_ADDR_WE_OFFSET = 9;
        constexpr   int UFM_SETUP_3_UFM_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_3_UFM_ADDR = 0x1ff;
        constexpr   int UFM_SETUP_3_UFM_ADDR_OFFSET = 0;
        constexpr   int UFM_SETUP_3_UFM_ADDR_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_WDAT_3
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_3 = 0x163;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_3_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_3_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_3_UFM_WDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_RDAT_3
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_3 = 0x164;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_3_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_3_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_3_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::ATTEN_3
        constexpr  XDB::REG_ADDR_TYPE ATTEN_3 = 0x165;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_ATEN7_LE = 0x4000;
        constexpr   int ATTEN_3_ATEN7_LE_OFFSET = 14;
        constexpr   int ATTEN_3_ATEN7_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_ATEN6_LE = 0x2000;
        constexpr   int ATTEN_3_ATEN6_LE_OFFSET = 13;
        constexpr   int ATTEN_3_ATEN6_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_ATEN5_LE = 0x1000;
        constexpr   int ATTEN_3_ATEN5_LE_OFFSET = 12;
        constexpr   int ATTEN_3_ATEN5_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_ATEN4_LE = 0x800;
        constexpr   int ATTEN_3_ATEN4_LE_OFFSET = 11;
        constexpr   int ATTEN_3_ATEN4_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_ATEN3_LE = 0x400;
        constexpr   int ATTEN_3_ATEN3_LE_OFFSET = 10;
        constexpr   int ATTEN_3_ATEN3_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_ATEN2_LE = 0x200;
        constexpr   int ATTEN_3_ATEN2_LE_OFFSET = 9;
        constexpr   int ATTEN_3_ATEN2_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_ATEN1_LE = 0x100;
        constexpr   int ATTEN_3_ATEN1_LE_OFFSET = 8;
        constexpr   int ATTEN_3_ATEN1_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_3_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_3_ATEN_DAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::DET_ENA_3
        constexpr  XDB::REG_ADDR_TYPE DET_ENA_3 = 0x166;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_3_DETEN_WE = 0x20;
        constexpr   int DET_ENA_3_DETEN_WE_OFFSET = 5;
        constexpr   int DET_ENA_3_DETEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_3_DETECT_5 = 0x10;
        constexpr   int DET_ENA_3_DETECT_5_OFFSET = 4;
        constexpr   int DET_ENA_3_DETECT_5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_3_DETECT_4 = 0x8;
        constexpr   int DET_ENA_3_DETECT_4_OFFSET = 3;
        constexpr   int DET_ENA_3_DETECT_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_3_DETECT_3 = 0x4;
        constexpr   int DET_ENA_3_DETECT_3_OFFSET = 2;
        constexpr   int DET_ENA_3_DETECT_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_3_DETECT_2 = 0x2;
        constexpr   int DET_ENA_3_DETECT_2_OFFSET = 1;
        constexpr   int DET_ENA_3_DETECT_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_3_DETECT_1 = 0x1;
        constexpr   int DET_ENA_3_DETECT_1_OFFSET = 0;
        constexpr   int DET_ENA_3_DETECT_1_RESET = 0x0;
        // Definitions for RFCOM_RFC::PWR_ENA_3
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_3 = 0x168;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_POWER_10V_LO_WE = 0x200;
        constexpr   int PWR_ENA_3_POWER_10V_LO_WE_OFFSET = 9;
        constexpr   int PWR_ENA_3_POWER_10V_LO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_POWER_10V_LO = 0x100;
        constexpr   int PWR_ENA_3_POWER_10V_LO_OFFSET = 8;
        constexpr   int PWR_ENA_3_POWER_10V_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_POWER_10V_IF_WE = 0x80;
        constexpr   int PWR_ENA_3_POWER_10V_IF_WE_OFFSET = 7;
        constexpr   int PWR_ENA_3_POWER_10V_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_POWER_10V_IF = 0x40;
        constexpr   int PWR_ENA_3_POWER_10V_IF_OFFSET = 6;
        constexpr   int PWR_ENA_3_POWER_10V_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_POWER_4P5V_WE = 0x20;
        constexpr   int PWR_ENA_3_POWER_4P5V_WE_OFFSET = 5;
        constexpr   int PWR_ENA_3_POWER_4P5V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_POWER_4P5V = 0x10;
        constexpr   int PWR_ENA_3_POWER_4P5V_OFFSET = 4;
        constexpr   int PWR_ENA_3_POWER_4P5V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_POWER_8V_WE = 0x8;
        constexpr   int PWR_ENA_3_POWER_8V_WE_OFFSET = 3;
        constexpr   int PWR_ENA_3_POWER_8V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_POWER_8V = 0x4;
        constexpr   int PWR_ENA_3_POWER_8V_OFFSET = 2;
        constexpr   int PWR_ENA_3_POWER_8V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_POWER_10V_WE = 0x2;
        constexpr   int PWR_ENA_3_POWER_10V_WE_OFFSET = 1;
        constexpr   int PWR_ENA_3_POWER_10V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_3_POWER_10V = 0x1;
        constexpr   int PWR_ENA_3_POWER_10V_OFFSET = 0;
        constexpr   int PWR_ENA_3_POWER_10V_RESET = 0x0;
        // Definitions for RFCOM_RFC::ADC_CONF_3
        constexpr  XDB::REG_ADDR_TYPE ADC_CONF_3 = 0x169;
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
        // Definitions for RFCOM_RFC::ADC_DAT_3
        constexpr  XDB::REG_ADDR_TYPE ADC_DAT_3 = 0x16a;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_3_SOFTINIT = 0x8000;
        constexpr   int ADC_DAT_3_SOFTINIT_OFFSET = 15;
        constexpr   int ADC_DAT_3_SOFTINIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_3_DATVAL = 0x4000;
        constexpr   int ADC_DAT_3_DATVAL_OFFSET = 14;
        constexpr   int ADC_DAT_3_DATVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_3_DATA = 0x3fff;
        constexpr   int ADC_DAT_3_DATA_OFFSET = 0;
        constexpr   int ADC_DAT_3_DATA_RESET = 0x0;
        // Definitions for RFCOM_RFC::INVENTORY_3
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_3 = 0x17f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_3_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_3_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_3_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_3_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_3_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_3_EEROM_SDA_RESET = 0x0;
      // End Module RFCOM
      // Begin Module RFDIST
        // Definitions for RFDIST_RFD::D_IN_MODE_3
        constexpr  XDB::REG_ADDR_TYPE D_IN_MODE_3 = 0x16c;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_3_U16_WE = 0x80;
        constexpr   int D_IN_MODE_3_U16_WE_OFFSET = 7;
        constexpr   int D_IN_MODE_3_U16_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_3_U16 = 0x40;
        constexpr   int D_IN_MODE_3_U16_OFFSET = 6;
        constexpr   int D_IN_MODE_3_U16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_3_U15_WE = 0x20;
        constexpr   int D_IN_MODE_3_U15_WE_OFFSET = 5;
        constexpr   int D_IN_MODE_3_U15_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_3_U15 = 0x10;
        constexpr   int D_IN_MODE_3_U15_OFFSET = 4;
        constexpr   int D_IN_MODE_3_U15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_3_U12_WE = 0x8;
        constexpr   int D_IN_MODE_3_U12_WE_OFFSET = 3;
        constexpr   int D_IN_MODE_3_U12_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_3_U12 = 0x4;
        constexpr   int D_IN_MODE_3_U12_OFFSET = 2;
        constexpr   int D_IN_MODE_3_U12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_3_U11_WE = 0x2;
        constexpr   int D_IN_MODE_3_U11_WE_OFFSET = 1;
        constexpr   int D_IN_MODE_3_U11_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_3_U11 = 0x1;
        constexpr   int D_IN_MODE_3_U11_OFFSET = 0;
        constexpr   int D_IN_MODE_3_U11_RESET = 0x0;
        // Definitions for RFDIST_RFD::D_OUT_MODE1_3
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE1_3 = 0x16d;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_U29_WE = 0x2000;
        constexpr   int D_OUT_MODE1_3_U29_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE1_3_U29_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_U29 = 0x1000;
        constexpr   int D_OUT_MODE1_3_U29_OFFSET = 12;
        constexpr   int D_OUT_MODE1_3_U29_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_J1_WE = 0x800;
        constexpr   int D_OUT_MODE1_3_J1_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE1_3_J1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_U25 = 0x400;
        constexpr   int D_OUT_MODE1_3_U25_OFFSET = 10;
        constexpr   int D_OUT_MODE1_3_U25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_U26 = 0x200;
        constexpr   int D_OUT_MODE1_3_U26_OFFSET = 9;
        constexpr   int D_OUT_MODE1_3_U26_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_U28 = 0x100;
        constexpr   int D_OUT_MODE1_3_U28_OFFSET = 8;
        constexpr   int D_OUT_MODE1_3_U28_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_U34_WE = 0x20;
        constexpr   int D_OUT_MODE1_3_U34_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE1_3_U34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_U34 = 0x10;
        constexpr   int D_OUT_MODE1_3_U34_OFFSET = 4;
        constexpr   int D_OUT_MODE1_3_U34_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_J2_WE = 0x8;
        constexpr   int D_OUT_MODE1_3_J2_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE1_3_J2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_U30 = 0x4;
        constexpr   int D_OUT_MODE1_3_U30_OFFSET = 2;
        constexpr   int D_OUT_MODE1_3_U30_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_U31 = 0x2;
        constexpr   int D_OUT_MODE1_3_U31_OFFSET = 1;
        constexpr   int D_OUT_MODE1_3_U31_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_U33 = 0x1;
        constexpr   int D_OUT_MODE1_3_U33_OFFSET = 0;
        constexpr   int D_OUT_MODE1_3_U33_RESET = 0x0;
        // Definitions for RFDIST_RFD::D_OUT_MODE2_3
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE2_3 = 0x16e;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_U39_WE = 0x2000;
        constexpr   int D_OUT_MODE2_3_U39_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE2_3_U39_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_U39 = 0x1000;
        constexpr   int D_OUT_MODE2_3_U39_OFFSET = 12;
        constexpr   int D_OUT_MODE2_3_U39_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_J3_WE = 0x800;
        constexpr   int D_OUT_MODE2_3_J3_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE2_3_J3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_U35 = 0x400;
        constexpr   int D_OUT_MODE2_3_U35_OFFSET = 10;
        constexpr   int D_OUT_MODE2_3_U35_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_U36 = 0x200;
        constexpr   int D_OUT_MODE2_3_U36_OFFSET = 9;
        constexpr   int D_OUT_MODE2_3_U36_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_U38 = 0x100;
        constexpr   int D_OUT_MODE2_3_U38_OFFSET = 8;
        constexpr   int D_OUT_MODE2_3_U38_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_U44_WE = 0x20;
        constexpr   int D_OUT_MODE2_3_U44_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE2_3_U44_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_U44 = 0x10;
        constexpr   int D_OUT_MODE2_3_U44_OFFSET = 4;
        constexpr   int D_OUT_MODE2_3_U44_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_J4_WE = 0x8;
        constexpr   int D_OUT_MODE2_3_J4_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE2_3_J4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_U40 = 0x4;
        constexpr   int D_OUT_MODE2_3_U40_OFFSET = 2;
        constexpr   int D_OUT_MODE2_3_U40_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_U41 = 0x2;
        constexpr   int D_OUT_MODE2_3_U41_OFFSET = 1;
        constexpr   int D_OUT_MODE2_3_U41_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_U43 = 0x1;
        constexpr   int D_OUT_MODE2_3_U43_OFFSET = 0;
        constexpr   int D_OUT_MODE2_3_U43_RESET = 0x0;
      // End Module RFDIST
      // Begin Module RFCOM
        // Definitions for RFCOM_RFC::TEST_4
        constexpr  XDB::REG_ADDR_TYPE TEST_4 = 0x180;
        constexpr   XDB::REG_MASK_TYPE TEST_4_TEST = 0xffff;
        constexpr   int TEST_4_TEST_OFFSET = 0;
        constexpr   int TEST_4_TEST_RESET = 0x0;
        // Definitions for RFCOM_RFC::REV_RESET_4
        constexpr  XDB::REG_ADDR_TYPE REV_RESET_4 = 0x181;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_4_RESET = 0x8000;
        constexpr   int REV_RESET_4_RESET_OFFSET = 15;
        constexpr   int REV_RESET_4_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_4_UFMCLK_WE = 0x4000;
        constexpr   int REV_RESET_4_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RESET_4_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_4_UFMCLK = 0x2000;
        constexpr   int REV_RESET_4_UFMCLK_OFFSET = 13;
        constexpr   int REV_RESET_4_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_4_MODTYPE = 0x700;
        constexpr   int REV_RESET_4_MODTYPE_OFFSET = 8;
        constexpr   int REV_RESET_4_MODTYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_4_REV = 0xff;
        constexpr   int REV_RESET_4_REV_OFFSET = 0;
        constexpr   int REV_RESET_4_REV_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_SETUP_4
        constexpr  XDB::REG_ADDR_TYPE UFM_SETUP_4 = 0x182;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_4_UFM_BUSY = 0x8000;
        constexpr   int UFM_SETUP_4_UFM_BUSY_OFFSET = 15;
        constexpr   int UFM_SETUP_4_UFM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_4_UFM_DV = 0x4000;
        constexpr   int UFM_SETUP_4_UFM_DV_OFFSET = 14;
        constexpr   int UFM_SETUP_4_UFM_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_4_UFM_RD_REQ = 0x2000;
        constexpr   int UFM_SETUP_4_UFM_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SETUP_4_UFM_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_4_UFM_WR_REQ = 0x1000;
        constexpr   int UFM_SETUP_4_UFM_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SETUP_4_UFM_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_4_UFM_ER_REQ = 0x800;
        constexpr   int UFM_SETUP_4_UFM_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SETUP_4_UFM_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_4_UFM_ADDR_WE = 0x200;
        constexpr   int UFM_SETUP_4_UFM_ADDR_WE_OFFSET = 9;
        constexpr   int UFM_SETUP_4_UFM_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_4_UFM_ADDR = 0x1ff;
        constexpr   int UFM_SETUP_4_UFM_ADDR_OFFSET = 0;
        constexpr   int UFM_SETUP_4_UFM_ADDR_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_WDAT_4
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_4 = 0x183;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_4_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_4_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_4_UFM_WDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_RDAT_4
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_4 = 0x184;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_4_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_4_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_4_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::ATTEN_4
        constexpr  XDB::REG_ADDR_TYPE ATTEN_4 = 0x185;
        constexpr   XDB::REG_MASK_TYPE ATTEN_4_ATEN7_LE = 0x4000;
        constexpr   int ATTEN_4_ATEN7_LE_OFFSET = 14;
        constexpr   int ATTEN_4_ATEN7_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_4_ATEN6_LE = 0x2000;
        constexpr   int ATTEN_4_ATEN6_LE_OFFSET = 13;
        constexpr   int ATTEN_4_ATEN6_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_4_ATEN5_LE = 0x1000;
        constexpr   int ATTEN_4_ATEN5_LE_OFFSET = 12;
        constexpr   int ATTEN_4_ATEN5_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_4_ATEN4_LE = 0x800;
        constexpr   int ATTEN_4_ATEN4_LE_OFFSET = 11;
        constexpr   int ATTEN_4_ATEN4_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_4_ATEN3_LE = 0x400;
        constexpr   int ATTEN_4_ATEN3_LE_OFFSET = 10;
        constexpr   int ATTEN_4_ATEN3_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_4_ATEN2_LE = 0x200;
        constexpr   int ATTEN_4_ATEN2_LE_OFFSET = 9;
        constexpr   int ATTEN_4_ATEN2_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_4_ATEN1_LE = 0x100;
        constexpr   int ATTEN_4_ATEN1_LE_OFFSET = 8;
        constexpr   int ATTEN_4_ATEN1_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_4_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_4_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_4_ATEN_DAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::DET_ENA_4
        constexpr  XDB::REG_ADDR_TYPE DET_ENA_4 = 0x186;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_4_DETEN_WE = 0x20;
        constexpr   int DET_ENA_4_DETEN_WE_OFFSET = 5;
        constexpr   int DET_ENA_4_DETEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_4_DETECT_5 = 0x10;
        constexpr   int DET_ENA_4_DETECT_5_OFFSET = 4;
        constexpr   int DET_ENA_4_DETECT_5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_4_DETECT_4 = 0x8;
        constexpr   int DET_ENA_4_DETECT_4_OFFSET = 3;
        constexpr   int DET_ENA_4_DETECT_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_4_DETECT_3 = 0x4;
        constexpr   int DET_ENA_4_DETECT_3_OFFSET = 2;
        constexpr   int DET_ENA_4_DETECT_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_4_DETECT_2 = 0x2;
        constexpr   int DET_ENA_4_DETECT_2_OFFSET = 1;
        constexpr   int DET_ENA_4_DETECT_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_4_DETECT_1 = 0x1;
        constexpr   int DET_ENA_4_DETECT_1_OFFSET = 0;
        constexpr   int DET_ENA_4_DETECT_1_RESET = 0x0;
        // Definitions for RFCOM_RFC::PWR_ENA_4
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_4 = 0x188;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_4_POWER_10V_LO_WE = 0x200;
        constexpr   int PWR_ENA_4_POWER_10V_LO_WE_OFFSET = 9;
        constexpr   int PWR_ENA_4_POWER_10V_LO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_4_POWER_10V_LO = 0x100;
        constexpr   int PWR_ENA_4_POWER_10V_LO_OFFSET = 8;
        constexpr   int PWR_ENA_4_POWER_10V_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_4_POWER_10V_IF_WE = 0x80;
        constexpr   int PWR_ENA_4_POWER_10V_IF_WE_OFFSET = 7;
        constexpr   int PWR_ENA_4_POWER_10V_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_4_POWER_10V_IF = 0x40;
        constexpr   int PWR_ENA_4_POWER_10V_IF_OFFSET = 6;
        constexpr   int PWR_ENA_4_POWER_10V_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_4_POWER_4P5V_WE = 0x20;
        constexpr   int PWR_ENA_4_POWER_4P5V_WE_OFFSET = 5;
        constexpr   int PWR_ENA_4_POWER_4P5V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_4_POWER_4P5V = 0x10;
        constexpr   int PWR_ENA_4_POWER_4P5V_OFFSET = 4;
        constexpr   int PWR_ENA_4_POWER_4P5V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_4_POWER_8V_WE = 0x8;
        constexpr   int PWR_ENA_4_POWER_8V_WE_OFFSET = 3;
        constexpr   int PWR_ENA_4_POWER_8V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_4_POWER_8V = 0x4;
        constexpr   int PWR_ENA_4_POWER_8V_OFFSET = 2;
        constexpr   int PWR_ENA_4_POWER_8V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_4_POWER_10V_WE = 0x2;
        constexpr   int PWR_ENA_4_POWER_10V_WE_OFFSET = 1;
        constexpr   int PWR_ENA_4_POWER_10V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_4_POWER_10V = 0x1;
        constexpr   int PWR_ENA_4_POWER_10V_OFFSET = 0;
        constexpr   int PWR_ENA_4_POWER_10V_RESET = 0x0;
        // Definitions for RFCOM_RFC::ADC_CONF_4
        constexpr  XDB::REG_ADDR_TYPE ADC_CONF_4 = 0x189;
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
        // Definitions for RFCOM_RFC::ADC_DAT_4
        constexpr  XDB::REG_ADDR_TYPE ADC_DAT_4 = 0x18a;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_4_SOFTINIT = 0x8000;
        constexpr   int ADC_DAT_4_SOFTINIT_OFFSET = 15;
        constexpr   int ADC_DAT_4_SOFTINIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_4_DATVAL = 0x4000;
        constexpr   int ADC_DAT_4_DATVAL_OFFSET = 14;
        constexpr   int ADC_DAT_4_DATVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_4_DATA = 0x3fff;
        constexpr   int ADC_DAT_4_DATA_OFFSET = 0;
        constexpr   int ADC_DAT_4_DATA_RESET = 0x0;
        // Definitions for RFCOM_RFC::INVENTORY_4
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_4 = 0x19f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_4_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_4_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_4_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_4_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_4_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_4_EEROM_SDA_RESET = 0x0;
      // End Module RFCOM
      // Begin Module RFPORT
        // Definitions for RFPORT_RFP::P_SRC_IN_4
        constexpr  XDB::REG_ADDR_TYPE P_SRC_IN_4 = 0x190;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_4_NOISE_ON_WE = 0x200;
        constexpr   int P_SRC_IN_4_NOISE_ON_WE_OFFSET = 9;
        constexpr   int P_SRC_IN_4_NOISE_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_4_NOISE_ON = 0x100;
        constexpr   int P_SRC_IN_4_NOISE_ON_OFFSET = 8;
        constexpr   int P_SRC_IN_4_NOISE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_4_SRCIN1_WE = 0x80;
        constexpr   int P_SRC_IN_4_SRCIN1_WE_OFFSET = 7;
        constexpr   int P_SRC_IN_4_SRCIN1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_4_U1 = 0x40;
        constexpr   int P_SRC_IN_4_U1_OFFSET = 6;
        constexpr   int P_SRC_IN_4_U1_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_4_U8 = 0x20;
        constexpr   int P_SRC_IN_4_U8_OFFSET = 5;
        constexpr   int P_SRC_IN_4_U8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_4_U37 = 0x10;
        constexpr   int P_SRC_IN_4_U37_OFFSET = 4;
        constexpr   int P_SRC_IN_4_U37_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_4_SRCIN0_WE = 0x8;
        constexpr   int P_SRC_IN_4_SRCIN0_WE_OFFSET = 3;
        constexpr   int P_SRC_IN_4_SRCIN0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_4_U14 = 0x4;
        constexpr   int P_SRC_IN_4_U14_OFFSET = 2;
        constexpr   int P_SRC_IN_4_U14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_4_U19 = 0x2;
        constexpr   int P_SRC_IN_4_U19_OFFSET = 1;
        constexpr   int P_SRC_IN_4_U19_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_4_U20 = 0x1;
        constexpr   int P_SRC_IN_4_U20_OFFSET = 0;
        constexpr   int P_SRC_IN_4_U20_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_SRC_PORT_4
        constexpr  XDB::REG_ADDR_TYPE P_SRC_PORT_4 = 0x191;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_4_U25U30U119_WE = 0x800;
        constexpr   int P_SRC_PORT_4_U25U30U119_WE_OFFSET = 11;
        constexpr   int P_SRC_PORT_4_U25U30U119_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_4_U25 = 0x400;
        constexpr   int P_SRC_PORT_4_U25_OFFSET = 10;
        constexpr   int P_SRC_PORT_4_U25_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_4_U30 = 0x200;
        constexpr   int P_SRC_PORT_4_U30_OFFSET = 9;
        constexpr   int P_SRC_PORT_4_U30_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_4_U119 = 0x100;
        constexpr   int P_SRC_PORT_4_U119_OFFSET = 8;
        constexpr   int P_SRC_PORT_4_U119_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_4_U26_WE = 0x80;
        constexpr   int P_SRC_PORT_4_U26_WE_OFFSET = 7;
        constexpr   int P_SRC_PORT_4_U26_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_4_U26 = 0x40;
        constexpr   int P_SRC_PORT_4_U26_OFFSET = 6;
        constexpr   int P_SRC_PORT_4_U26_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_4_U34_WE = 0x20;
        constexpr   int P_SRC_PORT_4_U34_WE_OFFSET = 5;
        constexpr   int P_SRC_PORT_4_U34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_4_U34 = 0x10;
        constexpr   int P_SRC_PORT_4_U34_OFFSET = 4;
        constexpr   int P_SRC_PORT_4_U34_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_4_U7_WE = 0x8;
        constexpr   int P_SRC_PORT_4_U7_WE_OFFSET = 3;
        constexpr   int P_SRC_PORT_4_U7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_4_U7 = 0x4;
        constexpr   int P_SRC_PORT_4_U7_OFFSET = 2;
        constexpr   int P_SRC_PORT_4_U7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_4_U31_WE = 0x2;
        constexpr   int P_SRC_PORT_4_U31_WE_OFFSET = 1;
        constexpr   int P_SRC_PORT_4_U31_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_4_U31 = 0x1;
        constexpr   int P_SRC_PORT_4_U31_OFFSET = 0;
        constexpr   int P_SRC_PORT_4_U31_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_LNA1_4
        constexpr  XDB::REG_ADDR_TYPE P_LNA1_4 = 0x192;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_4_LNA1_3_WE = 0x8000;
        constexpr   int P_LNA1_4_LNA1_3_WE_OFFSET = 15;
        constexpr   int P_LNA1_4_LNA1_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_4_U50 = 0x4000;
        constexpr   int P_LNA1_4_U50_OFFSET = 14;
        constexpr   int P_LNA1_4_U50_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_4_U52 = 0x2000;
        constexpr   int P_LNA1_4_U52_OFFSET = 13;
        constexpr   int P_LNA1_4_U52_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_4_U53 = 0x1000;
        constexpr   int P_LNA1_4_U53_OFFSET = 12;
        constexpr   int P_LNA1_4_U53_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_4_LNA1_2_WE = 0x800;
        constexpr   int P_LNA1_4_LNA1_2_WE_OFFSET = 11;
        constexpr   int P_LNA1_4_LNA1_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_4_U45 = 0x400;
        constexpr   int P_LNA1_4_U45_OFFSET = 10;
        constexpr   int P_LNA1_4_U45_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_4_U47 = 0x200;
        constexpr   int P_LNA1_4_U47_OFFSET = 9;
        constexpr   int P_LNA1_4_U47_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_4_U48 = 0x100;
        constexpr   int P_LNA1_4_U48_OFFSET = 8;
        constexpr   int P_LNA1_4_U48_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_4_LNA1_1_WE = 0x80;
        constexpr   int P_LNA1_4_LNA1_1_WE_OFFSET = 7;
        constexpr   int P_LNA1_4_LNA1_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_4_U2 = 0x40;
        constexpr   int P_LNA1_4_U2_OFFSET = 6;
        constexpr   int P_LNA1_4_U2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_4_U4 = 0x20;
        constexpr   int P_LNA1_4_U4_OFFSET = 5;
        constexpr   int P_LNA1_4_U4_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_4_U67 = 0x10;
        constexpr   int P_LNA1_4_U67_OFFSET = 4;
        constexpr   int P_LNA1_4_U67_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_4_LNA1_0_WE = 0x8;
        constexpr   int P_LNA1_4_LNA1_0_WE_OFFSET = 3;
        constexpr   int P_LNA1_4_LNA1_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_4_U40 = 0x4;
        constexpr   int P_LNA1_4_U40_OFFSET = 2;
        constexpr   int P_LNA1_4_U40_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_4_U42 = 0x2;
        constexpr   int P_LNA1_4_U42_OFFSET = 1;
        constexpr   int P_LNA1_4_U42_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_4_U43 = 0x1;
        constexpr   int P_LNA1_4_U43_OFFSET = 0;
        constexpr   int P_LNA1_4_U43_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_LNA2_4
        constexpr  XDB::REG_ADDR_TYPE P_LNA2_4 = 0x193;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_4_U54_WE = 0x20;
        constexpr   int P_LNA2_4_U54_WE_OFFSET = 5;
        constexpr   int P_LNA2_4_U54_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_4_U54 = 0x10;
        constexpr   int P_LNA2_4_U54_OFFSET = 4;
        constexpr   int P_LNA2_4_U54_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_4_U55_WE = 0x8;
        constexpr   int P_LNA2_4_U55_WE_OFFSET = 3;
        constexpr   int P_LNA2_4_U55_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_4_U55 = 0x4;
        constexpr   int P_LNA2_4_U55_OFFSET = 2;
        constexpr   int P_LNA2_4_U55_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_4_U13_WE = 0x2;
        constexpr   int P_LNA2_4_U13_WE_OFFSET = 1;
        constexpr   int P_LNA2_4_U13_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_4_U13 = 0x1;
        constexpr   int P_LNA2_4_U13_OFFSET = 0;
        constexpr   int P_LNA2_4_U13_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_VECTOR_4
        constexpr  XDB::REG_ADDR_TYPE P_VECTOR_4 = 0x194;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_4_U49_WE = 0x8000;
        constexpr   int P_VECTOR_4_U49_WE_OFFSET = 15;
        constexpr   int P_VECTOR_4_U49_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_4_U49 = 0x4000;
        constexpr   int P_VECTOR_4_U49_OFFSET = 14;
        constexpr   int P_VECTOR_4_U49_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_4_U27_WE = 0x2000;
        constexpr   int P_VECTOR_4_U27_WE_OFFSET = 13;
        constexpr   int P_VECTOR_4_U27_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_4_U27 = 0x1000;
        constexpr   int P_VECTOR_4_U27_OFFSET = 12;
        constexpr   int P_VECTOR_4_U27_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_4_U44_WE = 0x800;
        constexpr   int P_VECTOR_4_U44_WE_OFFSET = 11;
        constexpr   int P_VECTOR_4_U44_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_4_U44 = 0x400;
        constexpr   int P_VECTOR_4_U44_OFFSET = 10;
        constexpr   int P_VECTOR_4_U44_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_4_U35_WE = 0x200;
        constexpr   int P_VECTOR_4_U35_WE_OFFSET = 9;
        constexpr   int P_VECTOR_4_U35_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_4_U35 = 0x100;
        constexpr   int P_VECTOR_4_U35_OFFSET = 8;
        constexpr   int P_VECTOR_4_U35_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_4_U29_WE = 0x80;
        constexpr   int P_VECTOR_4_U29_WE_OFFSET = 7;
        constexpr   int P_VECTOR_4_U29_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_4_U29 = 0x40;
        constexpr   int P_VECTOR_4_U29_OFFSET = 6;
        constexpr   int P_VECTOR_4_U29_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_4_U10_WE = 0x20;
        constexpr   int P_VECTOR_4_U10_WE_OFFSET = 5;
        constexpr   int P_VECTOR_4_U10_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_4_U10 = 0x10;
        constexpr   int P_VECTOR_4_U10_OFFSET = 4;
        constexpr   int P_VECTOR_4_U10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_4_U39_WE = 0x8;
        constexpr   int P_VECTOR_4_U39_WE_OFFSET = 3;
        constexpr   int P_VECTOR_4_U39_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_4_U39 = 0x4;
        constexpr   int P_VECTOR_4_U39_OFFSET = 2;
        constexpr   int P_VECTOR_4_U39_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_4_U32_WE = 0x2;
        constexpr   int P_VECTOR_4_U32_WE_OFFSET = 1;
        constexpr   int P_VECTOR_4_U32_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_4_U32 = 0x1;
        constexpr   int P_VECTOR_4_U32_OFFSET = 0;
        constexpr   int P_VECTOR_4_U32_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_RF1_4
        constexpr  XDB::REG_ADDR_TYPE P_RF1_4 = 0x195;
        constexpr   XDB::REG_MASK_TYPE P_RF1_4_RF3_WE = 0x2000;
        constexpr   int P_RF1_4_RF3_WE_OFFSET = 13;
        constexpr   int P_RF1_4_RF3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_4_U60 = 0x1000;
        constexpr   int P_RF1_4_U60_OFFSET = 12;
        constexpr   int P_RF1_4_U60_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_4_U63 = 0x800;
        constexpr   int P_RF1_4_U63_OFFSET = 11;
        constexpr   int P_RF1_4_U63_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_4_RF2_WE = 0x400;
        constexpr   int P_RF1_4_RF2_WE_OFFSET = 10;
        constexpr   int P_RF1_4_RF2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_4_U61 = 0x200;
        constexpr   int P_RF1_4_U61_OFFSET = 9;
        constexpr   int P_RF1_4_U61_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_4_U62 = 0x100;
        constexpr   int P_RF1_4_U62_OFFSET = 8;
        constexpr   int P_RF1_4_U62_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_4_RF1_WE = 0x80;
        constexpr   int P_RF1_4_RF1_WE_OFFSET = 7;
        constexpr   int P_RF1_4_RF1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_4_U70 = 0x40;
        constexpr   int P_RF1_4_U70_OFFSET = 6;
        constexpr   int P_RF1_4_U70_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_4_U71 = 0x20;
        constexpr   int P_RF1_4_U71_OFFSET = 5;
        constexpr   int P_RF1_4_U71_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_4_U73 = 0x10;
        constexpr   int P_RF1_4_U73_OFFSET = 4;
        constexpr   int P_RF1_4_U73_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_4_RF0_WE = 0x8;
        constexpr   int P_RF1_4_RF0_WE_OFFSET = 3;
        constexpr   int P_RF1_4_RF0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_4_U56 = 0x4;
        constexpr   int P_RF1_4_U56_OFFSET = 2;
        constexpr   int P_RF1_4_U56_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_4_U57 = 0x2;
        constexpr   int P_RF1_4_U57_OFFSET = 1;
        constexpr   int P_RF1_4_U57_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_4_U59 = 0x1;
        constexpr   int P_RF1_4_U59_OFFSET = 0;
        constexpr   int P_RF1_4_U59_RESET = 0x1;
        // Definitions for RFPORT_RFP::P_RF2_4
        constexpr  XDB::REG_ADDR_TYPE P_RF2_4 = 0x196;
        constexpr   XDB::REG_MASK_TYPE P_RF2_4_U120_WE = 0x10;
        constexpr   int P_RF2_4_U120_WE_OFFSET = 4;
        constexpr   int P_RF2_4_U120_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_4_U120 = 0x8;
        constexpr   int P_RF2_4_U120_OFFSET = 3;
        constexpr   int P_RF2_4_U120_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_4_RF2_WE = 0x4;
        constexpr   int P_RF2_4_RF2_WE_OFFSET = 2;
        constexpr   int P_RF2_4_RF2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_4_U100 = 0x2;
        constexpr   int P_RF2_4_U100_OFFSET = 1;
        constexpr   int P_RF2_4_U100_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_4_U104 = 0x1;
        constexpr   int P_RF2_4_U104_OFFSET = 0;
        constexpr   int P_RF2_4_U104_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_IF_4
        constexpr  XDB::REG_ADDR_TYPE P_IF_4 = 0x197;
        constexpr   XDB::REG_MASK_TYPE P_IF_4_IF3_WE = 0x8000;
        constexpr   int P_IF_4_IF3_WE_OFFSET = 15;
        constexpr   int P_IF_4_IF3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_4_U90 = 0x4000;
        constexpr   int P_IF_4_U90_OFFSET = 14;
        constexpr   int P_IF_4_U90_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_4_U92 = 0x2000;
        constexpr   int P_IF_4_U92_OFFSET = 13;
        constexpr   int P_IF_4_U92_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_4_IF2_WE = 0x1000;
        constexpr   int P_IF_4_IF2_WE_OFFSET = 12;
        constexpr   int P_IF_4_IF2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_4_U87 = 0x800;
        constexpr   int P_IF_4_U87_OFFSET = 11;
        constexpr   int P_IF_4_U87_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_4_U93 = 0x400;
        constexpr   int P_IF_4_U93_OFFSET = 10;
        constexpr   int P_IF_4_U93_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_IF_4_IF1_WE = 0x200;
        constexpr   int P_IF_4_IF1_WE_OFFSET = 9;
        constexpr   int P_IF_4_IF1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_4_U5 = 0x100;
        constexpr   int P_IF_4_U5_OFFSET = 8;
        constexpr   int P_IF_4_U5_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_IF_4_U88 = 0x80;
        constexpr   int P_IF_4_U88_OFFSET = 7;
        constexpr   int P_IF_4_U88_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_4_U89 = 0x40;
        constexpr   int P_IF_4_U89_OFFSET = 6;
        constexpr   int P_IF_4_U89_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_IF_4_U91 = 0x20;
        constexpr   int P_IF_4_U91_OFFSET = 5;
        constexpr   int P_IF_4_U91_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_4_IF0_WE = 0x10;
        constexpr   int P_IF_4_IF0_WE_OFFSET = 4;
        constexpr   int P_IF_4_IF0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_4_U94_V2 = 0x8;
        constexpr   int P_IF_4_U94_V2_OFFSET = 3;
        constexpr   int P_IF_4_U94_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_4_U94_V1 = 0x4;
        constexpr   int P_IF_4_U94_V1_OFFSET = 2;
        constexpr   int P_IF_4_U94_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_4_U95_V2 = 0x2;
        constexpr   int P_IF_4_U95_V2_OFFSET = 1;
        constexpr   int P_IF_4_U95_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_4_U95_V1 = 0x1;
        constexpr   int P_IF_4_U95_V1_OFFSET = 0;
        constexpr   int P_IF_4_U95_V1_RESET = 0x1;
        // Definitions for RFPORT_RFP::P_DIGIPOT0_4
        constexpr  XDB::REG_ADDR_TYPE P_DIGIPOT0_4 = 0x198;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT0_4_DP0_RDACBIT = 0x200;
        constexpr   int P_DIGIPOT0_4_DP0_RDACBIT_OFFSET = 9;
        constexpr   int P_DIGIPOT0_4_DP0_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT0_4_DP0_SHUTDOWN = 0x100;
        constexpr   int P_DIGIPOT0_4_DP0_SHUTDOWN_OFFSET = 8;
        constexpr   int P_DIGIPOT0_4_DP0_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT0_4_DP0_SCALE = 0xff;
        constexpr   int P_DIGIPOT0_4_DP0_SCALE_OFFSET = 0;
        constexpr   int P_DIGIPOT0_4_DP0_SCALE_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_DIGIPOT1_4
        constexpr  XDB::REG_ADDR_TYPE P_DIGIPOT1_4 = 0x199;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT1_4_DP1_RDACBIT = 0x200;
        constexpr   int P_DIGIPOT1_4_DP1_RDACBIT_OFFSET = 9;
        constexpr   int P_DIGIPOT1_4_DP1_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT1_4_DP1_SHUTDOWN = 0x100;
        constexpr   int P_DIGIPOT1_4_DP1_SHUTDOWN_OFFSET = 8;
        constexpr   int P_DIGIPOT1_4_DP1_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT1_4_DP1_SCALE = 0xff;
        constexpr   int P_DIGIPOT1_4_DP1_SCALE_OFFSET = 0;
        constexpr   int P_DIGIPOT1_4_DP1_SCALE_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_ANA_MUX_4
        constexpr  XDB::REG_ADDR_TYPE P_ANA_MUX_4 = 0x19a;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_4_ANAMUX_C_WE = 0x4000;
        constexpr   int P_ANA_MUX_4_ANAMUX_C_WE_OFFSET = 14;
        constexpr   int P_ANA_MUX_4_ANAMUX_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_4_ANAMUX_EN_C = 0x2000;
        constexpr   int P_ANA_MUX_4_ANAMUX_EN_C_OFFSET = 13;
        constexpr   int P_ANA_MUX_4_ANAMUX_EN_C_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_4_ANAMUX_A_C = 0x1c00;
        constexpr   int P_ANA_MUX_4_ANAMUX_A_C_OFFSET = 10;
        constexpr   int P_ANA_MUX_4_ANAMUX_A_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_4_ANAMUX_B_WE = 0x200;
        constexpr   int P_ANA_MUX_4_ANAMUX_B_WE_OFFSET = 9;
        constexpr   int P_ANA_MUX_4_ANAMUX_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_4_ANAMUX_EN_B = 0x100;
        constexpr   int P_ANA_MUX_4_ANAMUX_EN_B_OFFSET = 8;
        constexpr   int P_ANA_MUX_4_ANAMUX_EN_B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_4_ANAMUX_A_B = 0xe0;
        constexpr   int P_ANA_MUX_4_ANAMUX_A_B_OFFSET = 5;
        constexpr   int P_ANA_MUX_4_ANAMUX_A_B_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_P11P5_SW_CTRL_4
        constexpr  XDB::REG_ADDR_TYPE P_P11P5_SW_CTRL_4 = 0x19b;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_4_P11P5_WE = 0x2;
        constexpr   int P_P11P5_SW_CTRL_4_P11P5_WE_OFFSET = 1;
        constexpr   int P_P11P5_SW_CTRL_4_P11P5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_4_P11P5 = 0x1;
        constexpr   int P_P11P5_SW_CTRL_4_P11P5_OFFSET = 0;
        constexpr   int P_P11P5_SW_CTRL_4_P11P5_RESET = 0x0;
      // End Module RFPORT
      // Begin Module RFCOM
        // Definitions for RFCOM_RFC::TEST_5
        constexpr  XDB::REG_ADDR_TYPE TEST_5 = 0x1a0;
        constexpr   XDB::REG_MASK_TYPE TEST_5_TEST = 0xffff;
        constexpr   int TEST_5_TEST_OFFSET = 0;
        constexpr   int TEST_5_TEST_RESET = 0x0;
        // Definitions for RFCOM_RFC::REV_RESET_5
        constexpr  XDB::REG_ADDR_TYPE REV_RESET_5 = 0x1a1;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_5_RESET = 0x8000;
        constexpr   int REV_RESET_5_RESET_OFFSET = 15;
        constexpr   int REV_RESET_5_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_5_UFMCLK_WE = 0x4000;
        constexpr   int REV_RESET_5_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RESET_5_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_5_UFMCLK = 0x2000;
        constexpr   int REV_RESET_5_UFMCLK_OFFSET = 13;
        constexpr   int REV_RESET_5_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_5_MODTYPE = 0x700;
        constexpr   int REV_RESET_5_MODTYPE_OFFSET = 8;
        constexpr   int REV_RESET_5_MODTYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_5_REV = 0xff;
        constexpr   int REV_RESET_5_REV_OFFSET = 0;
        constexpr   int REV_RESET_5_REV_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_SETUP_5
        constexpr  XDB::REG_ADDR_TYPE UFM_SETUP_5 = 0x1a2;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_5_UFM_BUSY = 0x8000;
        constexpr   int UFM_SETUP_5_UFM_BUSY_OFFSET = 15;
        constexpr   int UFM_SETUP_5_UFM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_5_UFM_DV = 0x4000;
        constexpr   int UFM_SETUP_5_UFM_DV_OFFSET = 14;
        constexpr   int UFM_SETUP_5_UFM_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_5_UFM_RD_REQ = 0x2000;
        constexpr   int UFM_SETUP_5_UFM_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SETUP_5_UFM_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_5_UFM_WR_REQ = 0x1000;
        constexpr   int UFM_SETUP_5_UFM_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SETUP_5_UFM_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_5_UFM_ER_REQ = 0x800;
        constexpr   int UFM_SETUP_5_UFM_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SETUP_5_UFM_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_5_UFM_ADDR_WE = 0x200;
        constexpr   int UFM_SETUP_5_UFM_ADDR_WE_OFFSET = 9;
        constexpr   int UFM_SETUP_5_UFM_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_5_UFM_ADDR = 0x1ff;
        constexpr   int UFM_SETUP_5_UFM_ADDR_OFFSET = 0;
        constexpr   int UFM_SETUP_5_UFM_ADDR_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_WDAT_5
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_5 = 0x1a3;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_5_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_5_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_5_UFM_WDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_RDAT_5
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_5 = 0x1a4;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_5_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_5_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_5_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::ATTEN_5
        constexpr  XDB::REG_ADDR_TYPE ATTEN_5 = 0x1a5;
        constexpr   XDB::REG_MASK_TYPE ATTEN_5_ATEN7_LE = 0x4000;
        constexpr   int ATTEN_5_ATEN7_LE_OFFSET = 14;
        constexpr   int ATTEN_5_ATEN7_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_5_ATEN6_LE = 0x2000;
        constexpr   int ATTEN_5_ATEN6_LE_OFFSET = 13;
        constexpr   int ATTEN_5_ATEN6_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_5_ATEN5_LE = 0x1000;
        constexpr   int ATTEN_5_ATEN5_LE_OFFSET = 12;
        constexpr   int ATTEN_5_ATEN5_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_5_ATEN4_LE = 0x800;
        constexpr   int ATTEN_5_ATEN4_LE_OFFSET = 11;
        constexpr   int ATTEN_5_ATEN4_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_5_ATEN3_LE = 0x400;
        constexpr   int ATTEN_5_ATEN3_LE_OFFSET = 10;
        constexpr   int ATTEN_5_ATEN3_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_5_ATEN2_LE = 0x200;
        constexpr   int ATTEN_5_ATEN2_LE_OFFSET = 9;
        constexpr   int ATTEN_5_ATEN2_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_5_ATEN1_LE = 0x100;
        constexpr   int ATTEN_5_ATEN1_LE_OFFSET = 8;
        constexpr   int ATTEN_5_ATEN1_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_5_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_5_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_5_ATEN_DAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::DET_ENA_5
        constexpr  XDB::REG_ADDR_TYPE DET_ENA_5 = 0x1a6;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_5_DETEN_WE = 0x20;
        constexpr   int DET_ENA_5_DETEN_WE_OFFSET = 5;
        constexpr   int DET_ENA_5_DETEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_5_DETECT_5 = 0x10;
        constexpr   int DET_ENA_5_DETECT_5_OFFSET = 4;
        constexpr   int DET_ENA_5_DETECT_5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_5_DETECT_4 = 0x8;
        constexpr   int DET_ENA_5_DETECT_4_OFFSET = 3;
        constexpr   int DET_ENA_5_DETECT_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_5_DETECT_3 = 0x4;
        constexpr   int DET_ENA_5_DETECT_3_OFFSET = 2;
        constexpr   int DET_ENA_5_DETECT_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_5_DETECT_2 = 0x2;
        constexpr   int DET_ENA_5_DETECT_2_OFFSET = 1;
        constexpr   int DET_ENA_5_DETECT_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_5_DETECT_1 = 0x1;
        constexpr   int DET_ENA_5_DETECT_1_OFFSET = 0;
        constexpr   int DET_ENA_5_DETECT_1_RESET = 0x0;
        // Definitions for RFCOM_RFC::PWR_ENA_5
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_5 = 0x1a8;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_5_POWER_10V_LO_WE = 0x200;
        constexpr   int PWR_ENA_5_POWER_10V_LO_WE_OFFSET = 9;
        constexpr   int PWR_ENA_5_POWER_10V_LO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_5_POWER_10V_LO = 0x100;
        constexpr   int PWR_ENA_5_POWER_10V_LO_OFFSET = 8;
        constexpr   int PWR_ENA_5_POWER_10V_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_5_POWER_10V_IF_WE = 0x80;
        constexpr   int PWR_ENA_5_POWER_10V_IF_WE_OFFSET = 7;
        constexpr   int PWR_ENA_5_POWER_10V_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_5_POWER_10V_IF = 0x40;
        constexpr   int PWR_ENA_5_POWER_10V_IF_OFFSET = 6;
        constexpr   int PWR_ENA_5_POWER_10V_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_5_POWER_4P5V_WE = 0x20;
        constexpr   int PWR_ENA_5_POWER_4P5V_WE_OFFSET = 5;
        constexpr   int PWR_ENA_5_POWER_4P5V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_5_POWER_4P5V = 0x10;
        constexpr   int PWR_ENA_5_POWER_4P5V_OFFSET = 4;
        constexpr   int PWR_ENA_5_POWER_4P5V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_5_POWER_8V_WE = 0x8;
        constexpr   int PWR_ENA_5_POWER_8V_WE_OFFSET = 3;
        constexpr   int PWR_ENA_5_POWER_8V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_5_POWER_8V = 0x4;
        constexpr   int PWR_ENA_5_POWER_8V_OFFSET = 2;
        constexpr   int PWR_ENA_5_POWER_8V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_5_POWER_10V_WE = 0x2;
        constexpr   int PWR_ENA_5_POWER_10V_WE_OFFSET = 1;
        constexpr   int PWR_ENA_5_POWER_10V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_5_POWER_10V = 0x1;
        constexpr   int PWR_ENA_5_POWER_10V_OFFSET = 0;
        constexpr   int PWR_ENA_5_POWER_10V_RESET = 0x0;
        // Definitions for RFCOM_RFC::ADC_CONF_5
        constexpr  XDB::REG_ADDR_TYPE ADC_CONF_5 = 0x1a9;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_5_CONFIG_UPDATE = 0x2000;
        constexpr   int ADC_CONF_5_CONFIG_UPDATE_OFFSET = 13;
        constexpr   int ADC_CONF_5_CONFIG_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_5_CHAN_CONFIG = 0x1c00;
        constexpr   int ADC_CONF_5_CHAN_CONFIG_OFFSET = 10;
        constexpr   int ADC_CONF_5_CHAN_CONFIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_5_CHAN_SEL = 0x380;
        constexpr   int ADC_CONF_5_CHAN_SEL_OFFSET = 7;
        constexpr   int ADC_CONF_5_CHAN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_5_BANDWIDTH = 0x40;
        constexpr   int ADC_CONF_5_BANDWIDTH_OFFSET = 6;
        constexpr   int ADC_CONF_5_BANDWIDTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_5_REF_BUF_SEL = 0x38;
        constexpr   int ADC_CONF_5_REF_BUF_SEL_OFFSET = 3;
        constexpr   int ADC_CONF_5_REF_BUF_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_5_SEQUENCER = 0x6;
        constexpr   int ADC_CONF_5_SEQUENCER_OFFSET = 1;
        constexpr   int ADC_CONF_5_SEQUENCER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_5_READ_CONFIG = 0x1;
        constexpr   int ADC_CONF_5_READ_CONFIG_OFFSET = 0;
        constexpr   int ADC_CONF_5_READ_CONFIG_RESET = 0x0;
        // Definitions for RFCOM_RFC::ADC_DAT_5
        constexpr  XDB::REG_ADDR_TYPE ADC_DAT_5 = 0x1aa;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_5_SOFTINIT = 0x8000;
        constexpr   int ADC_DAT_5_SOFTINIT_OFFSET = 15;
        constexpr   int ADC_DAT_5_SOFTINIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_5_DATVAL = 0x4000;
        constexpr   int ADC_DAT_5_DATVAL_OFFSET = 14;
        constexpr   int ADC_DAT_5_DATVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_5_DATA = 0x3fff;
        constexpr   int ADC_DAT_5_DATA_OFFSET = 0;
        constexpr   int ADC_DAT_5_DATA_RESET = 0x0;
        // Definitions for RFCOM_RFC::INVENTORY_5
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_5 = 0x1bf;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_5_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_5_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_5_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_5_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_5_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_5_EEROM_SDA_RESET = 0x0;
      // End Module RFCOM
      // Begin Module RFPORT
        // Definitions for RFPORT_RFP::P_SRC_IN_5
        constexpr  XDB::REG_ADDR_TYPE P_SRC_IN_5 = 0x1b0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_5_NOISE_ON_WE = 0x200;
        constexpr   int P_SRC_IN_5_NOISE_ON_WE_OFFSET = 9;
        constexpr   int P_SRC_IN_5_NOISE_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_5_NOISE_ON = 0x100;
        constexpr   int P_SRC_IN_5_NOISE_ON_OFFSET = 8;
        constexpr   int P_SRC_IN_5_NOISE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_5_SRCIN1_WE = 0x80;
        constexpr   int P_SRC_IN_5_SRCIN1_WE_OFFSET = 7;
        constexpr   int P_SRC_IN_5_SRCIN1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_5_U1 = 0x40;
        constexpr   int P_SRC_IN_5_U1_OFFSET = 6;
        constexpr   int P_SRC_IN_5_U1_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_5_U8 = 0x20;
        constexpr   int P_SRC_IN_5_U8_OFFSET = 5;
        constexpr   int P_SRC_IN_5_U8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_5_U37 = 0x10;
        constexpr   int P_SRC_IN_5_U37_OFFSET = 4;
        constexpr   int P_SRC_IN_5_U37_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_5_SRCIN0_WE = 0x8;
        constexpr   int P_SRC_IN_5_SRCIN0_WE_OFFSET = 3;
        constexpr   int P_SRC_IN_5_SRCIN0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_5_U14 = 0x4;
        constexpr   int P_SRC_IN_5_U14_OFFSET = 2;
        constexpr   int P_SRC_IN_5_U14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_5_U19 = 0x2;
        constexpr   int P_SRC_IN_5_U19_OFFSET = 1;
        constexpr   int P_SRC_IN_5_U19_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_5_U20 = 0x1;
        constexpr   int P_SRC_IN_5_U20_OFFSET = 0;
        constexpr   int P_SRC_IN_5_U20_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_SRC_PORT_5
        constexpr  XDB::REG_ADDR_TYPE P_SRC_PORT_5 = 0x1b1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_5_U25U30U119_WE = 0x800;
        constexpr   int P_SRC_PORT_5_U25U30U119_WE_OFFSET = 11;
        constexpr   int P_SRC_PORT_5_U25U30U119_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_5_U25 = 0x400;
        constexpr   int P_SRC_PORT_5_U25_OFFSET = 10;
        constexpr   int P_SRC_PORT_5_U25_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_5_U30 = 0x200;
        constexpr   int P_SRC_PORT_5_U30_OFFSET = 9;
        constexpr   int P_SRC_PORT_5_U30_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_5_U119 = 0x100;
        constexpr   int P_SRC_PORT_5_U119_OFFSET = 8;
        constexpr   int P_SRC_PORT_5_U119_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_5_U26_WE = 0x80;
        constexpr   int P_SRC_PORT_5_U26_WE_OFFSET = 7;
        constexpr   int P_SRC_PORT_5_U26_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_5_U26 = 0x40;
        constexpr   int P_SRC_PORT_5_U26_OFFSET = 6;
        constexpr   int P_SRC_PORT_5_U26_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_5_U34_WE = 0x20;
        constexpr   int P_SRC_PORT_5_U34_WE_OFFSET = 5;
        constexpr   int P_SRC_PORT_5_U34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_5_U34 = 0x10;
        constexpr   int P_SRC_PORT_5_U34_OFFSET = 4;
        constexpr   int P_SRC_PORT_5_U34_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_5_U7_WE = 0x8;
        constexpr   int P_SRC_PORT_5_U7_WE_OFFSET = 3;
        constexpr   int P_SRC_PORT_5_U7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_5_U7 = 0x4;
        constexpr   int P_SRC_PORT_5_U7_OFFSET = 2;
        constexpr   int P_SRC_PORT_5_U7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_5_U31_WE = 0x2;
        constexpr   int P_SRC_PORT_5_U31_WE_OFFSET = 1;
        constexpr   int P_SRC_PORT_5_U31_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_5_U31 = 0x1;
        constexpr   int P_SRC_PORT_5_U31_OFFSET = 0;
        constexpr   int P_SRC_PORT_5_U31_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_LNA1_5
        constexpr  XDB::REG_ADDR_TYPE P_LNA1_5 = 0x1b2;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_5_LNA1_3_WE = 0x8000;
        constexpr   int P_LNA1_5_LNA1_3_WE_OFFSET = 15;
        constexpr   int P_LNA1_5_LNA1_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_5_U50 = 0x4000;
        constexpr   int P_LNA1_5_U50_OFFSET = 14;
        constexpr   int P_LNA1_5_U50_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_5_U52 = 0x2000;
        constexpr   int P_LNA1_5_U52_OFFSET = 13;
        constexpr   int P_LNA1_5_U52_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_5_U53 = 0x1000;
        constexpr   int P_LNA1_5_U53_OFFSET = 12;
        constexpr   int P_LNA1_5_U53_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_5_LNA1_2_WE = 0x800;
        constexpr   int P_LNA1_5_LNA1_2_WE_OFFSET = 11;
        constexpr   int P_LNA1_5_LNA1_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_5_U45 = 0x400;
        constexpr   int P_LNA1_5_U45_OFFSET = 10;
        constexpr   int P_LNA1_5_U45_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_5_U47 = 0x200;
        constexpr   int P_LNA1_5_U47_OFFSET = 9;
        constexpr   int P_LNA1_5_U47_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_5_U48 = 0x100;
        constexpr   int P_LNA1_5_U48_OFFSET = 8;
        constexpr   int P_LNA1_5_U48_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_5_LNA1_1_WE = 0x80;
        constexpr   int P_LNA1_5_LNA1_1_WE_OFFSET = 7;
        constexpr   int P_LNA1_5_LNA1_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_5_U2 = 0x40;
        constexpr   int P_LNA1_5_U2_OFFSET = 6;
        constexpr   int P_LNA1_5_U2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_5_U4 = 0x20;
        constexpr   int P_LNA1_5_U4_OFFSET = 5;
        constexpr   int P_LNA1_5_U4_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_5_U67 = 0x10;
        constexpr   int P_LNA1_5_U67_OFFSET = 4;
        constexpr   int P_LNA1_5_U67_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_5_LNA1_0_WE = 0x8;
        constexpr   int P_LNA1_5_LNA1_0_WE_OFFSET = 3;
        constexpr   int P_LNA1_5_LNA1_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_5_U40 = 0x4;
        constexpr   int P_LNA1_5_U40_OFFSET = 2;
        constexpr   int P_LNA1_5_U40_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_5_U42 = 0x2;
        constexpr   int P_LNA1_5_U42_OFFSET = 1;
        constexpr   int P_LNA1_5_U42_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_5_U43 = 0x1;
        constexpr   int P_LNA1_5_U43_OFFSET = 0;
        constexpr   int P_LNA1_5_U43_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_LNA2_5
        constexpr  XDB::REG_ADDR_TYPE P_LNA2_5 = 0x1b3;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_5_U54_WE = 0x20;
        constexpr   int P_LNA2_5_U54_WE_OFFSET = 5;
        constexpr   int P_LNA2_5_U54_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_5_U54 = 0x10;
        constexpr   int P_LNA2_5_U54_OFFSET = 4;
        constexpr   int P_LNA2_5_U54_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_5_U55_WE = 0x8;
        constexpr   int P_LNA2_5_U55_WE_OFFSET = 3;
        constexpr   int P_LNA2_5_U55_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_5_U55 = 0x4;
        constexpr   int P_LNA2_5_U55_OFFSET = 2;
        constexpr   int P_LNA2_5_U55_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_5_U13_WE = 0x2;
        constexpr   int P_LNA2_5_U13_WE_OFFSET = 1;
        constexpr   int P_LNA2_5_U13_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_5_U13 = 0x1;
        constexpr   int P_LNA2_5_U13_OFFSET = 0;
        constexpr   int P_LNA2_5_U13_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_VECTOR_5
        constexpr  XDB::REG_ADDR_TYPE P_VECTOR_5 = 0x1b4;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_5_U49_WE = 0x8000;
        constexpr   int P_VECTOR_5_U49_WE_OFFSET = 15;
        constexpr   int P_VECTOR_5_U49_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_5_U49 = 0x4000;
        constexpr   int P_VECTOR_5_U49_OFFSET = 14;
        constexpr   int P_VECTOR_5_U49_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_5_U27_WE = 0x2000;
        constexpr   int P_VECTOR_5_U27_WE_OFFSET = 13;
        constexpr   int P_VECTOR_5_U27_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_5_U27 = 0x1000;
        constexpr   int P_VECTOR_5_U27_OFFSET = 12;
        constexpr   int P_VECTOR_5_U27_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_5_U44_WE = 0x800;
        constexpr   int P_VECTOR_5_U44_WE_OFFSET = 11;
        constexpr   int P_VECTOR_5_U44_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_5_U44 = 0x400;
        constexpr   int P_VECTOR_5_U44_OFFSET = 10;
        constexpr   int P_VECTOR_5_U44_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_5_U35_WE = 0x200;
        constexpr   int P_VECTOR_5_U35_WE_OFFSET = 9;
        constexpr   int P_VECTOR_5_U35_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_5_U35 = 0x100;
        constexpr   int P_VECTOR_5_U35_OFFSET = 8;
        constexpr   int P_VECTOR_5_U35_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_5_U29_WE = 0x80;
        constexpr   int P_VECTOR_5_U29_WE_OFFSET = 7;
        constexpr   int P_VECTOR_5_U29_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_5_U29 = 0x40;
        constexpr   int P_VECTOR_5_U29_OFFSET = 6;
        constexpr   int P_VECTOR_5_U29_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_5_U10_WE = 0x20;
        constexpr   int P_VECTOR_5_U10_WE_OFFSET = 5;
        constexpr   int P_VECTOR_5_U10_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_5_U10 = 0x10;
        constexpr   int P_VECTOR_5_U10_OFFSET = 4;
        constexpr   int P_VECTOR_5_U10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_5_U39_WE = 0x8;
        constexpr   int P_VECTOR_5_U39_WE_OFFSET = 3;
        constexpr   int P_VECTOR_5_U39_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_5_U39 = 0x4;
        constexpr   int P_VECTOR_5_U39_OFFSET = 2;
        constexpr   int P_VECTOR_5_U39_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_5_U32_WE = 0x2;
        constexpr   int P_VECTOR_5_U32_WE_OFFSET = 1;
        constexpr   int P_VECTOR_5_U32_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_5_U32 = 0x1;
        constexpr   int P_VECTOR_5_U32_OFFSET = 0;
        constexpr   int P_VECTOR_5_U32_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_RF1_5
        constexpr  XDB::REG_ADDR_TYPE P_RF1_5 = 0x1b5;
        constexpr   XDB::REG_MASK_TYPE P_RF1_5_RF3_WE = 0x2000;
        constexpr   int P_RF1_5_RF3_WE_OFFSET = 13;
        constexpr   int P_RF1_5_RF3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_5_U60 = 0x1000;
        constexpr   int P_RF1_5_U60_OFFSET = 12;
        constexpr   int P_RF1_5_U60_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_5_U63 = 0x800;
        constexpr   int P_RF1_5_U63_OFFSET = 11;
        constexpr   int P_RF1_5_U63_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_5_RF2_WE = 0x400;
        constexpr   int P_RF1_5_RF2_WE_OFFSET = 10;
        constexpr   int P_RF1_5_RF2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_5_U61 = 0x200;
        constexpr   int P_RF1_5_U61_OFFSET = 9;
        constexpr   int P_RF1_5_U61_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_5_U62 = 0x100;
        constexpr   int P_RF1_5_U62_OFFSET = 8;
        constexpr   int P_RF1_5_U62_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_5_RF1_WE = 0x80;
        constexpr   int P_RF1_5_RF1_WE_OFFSET = 7;
        constexpr   int P_RF1_5_RF1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_5_U70 = 0x40;
        constexpr   int P_RF1_5_U70_OFFSET = 6;
        constexpr   int P_RF1_5_U70_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_5_U71 = 0x20;
        constexpr   int P_RF1_5_U71_OFFSET = 5;
        constexpr   int P_RF1_5_U71_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_5_U73 = 0x10;
        constexpr   int P_RF1_5_U73_OFFSET = 4;
        constexpr   int P_RF1_5_U73_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_5_RF0_WE = 0x8;
        constexpr   int P_RF1_5_RF0_WE_OFFSET = 3;
        constexpr   int P_RF1_5_RF0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_5_U56 = 0x4;
        constexpr   int P_RF1_5_U56_OFFSET = 2;
        constexpr   int P_RF1_5_U56_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_5_U57 = 0x2;
        constexpr   int P_RF1_5_U57_OFFSET = 1;
        constexpr   int P_RF1_5_U57_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_5_U59 = 0x1;
        constexpr   int P_RF1_5_U59_OFFSET = 0;
        constexpr   int P_RF1_5_U59_RESET = 0x1;
        // Definitions for RFPORT_RFP::P_RF2_5
        constexpr  XDB::REG_ADDR_TYPE P_RF2_5 = 0x1b6;
        constexpr   XDB::REG_MASK_TYPE P_RF2_5_U120_WE = 0x10;
        constexpr   int P_RF2_5_U120_WE_OFFSET = 4;
        constexpr   int P_RF2_5_U120_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_5_U120 = 0x8;
        constexpr   int P_RF2_5_U120_OFFSET = 3;
        constexpr   int P_RF2_5_U120_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_5_RF2_WE = 0x4;
        constexpr   int P_RF2_5_RF2_WE_OFFSET = 2;
        constexpr   int P_RF2_5_RF2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_5_U100 = 0x2;
        constexpr   int P_RF2_5_U100_OFFSET = 1;
        constexpr   int P_RF2_5_U100_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_5_U104 = 0x1;
        constexpr   int P_RF2_5_U104_OFFSET = 0;
        constexpr   int P_RF2_5_U104_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_IF_5
        constexpr  XDB::REG_ADDR_TYPE P_IF_5 = 0x1b7;
        constexpr   XDB::REG_MASK_TYPE P_IF_5_IF3_WE = 0x8000;
        constexpr   int P_IF_5_IF3_WE_OFFSET = 15;
        constexpr   int P_IF_5_IF3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_5_U90 = 0x4000;
        constexpr   int P_IF_5_U90_OFFSET = 14;
        constexpr   int P_IF_5_U90_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_5_U92 = 0x2000;
        constexpr   int P_IF_5_U92_OFFSET = 13;
        constexpr   int P_IF_5_U92_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_5_IF2_WE = 0x1000;
        constexpr   int P_IF_5_IF2_WE_OFFSET = 12;
        constexpr   int P_IF_5_IF2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_5_U87 = 0x800;
        constexpr   int P_IF_5_U87_OFFSET = 11;
        constexpr   int P_IF_5_U87_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_5_U93 = 0x400;
        constexpr   int P_IF_5_U93_OFFSET = 10;
        constexpr   int P_IF_5_U93_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_IF_5_IF1_WE = 0x200;
        constexpr   int P_IF_5_IF1_WE_OFFSET = 9;
        constexpr   int P_IF_5_IF1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_5_U5 = 0x100;
        constexpr   int P_IF_5_U5_OFFSET = 8;
        constexpr   int P_IF_5_U5_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_IF_5_U88 = 0x80;
        constexpr   int P_IF_5_U88_OFFSET = 7;
        constexpr   int P_IF_5_U88_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_5_U89 = 0x40;
        constexpr   int P_IF_5_U89_OFFSET = 6;
        constexpr   int P_IF_5_U89_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_IF_5_U91 = 0x20;
        constexpr   int P_IF_5_U91_OFFSET = 5;
        constexpr   int P_IF_5_U91_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_5_IF0_WE = 0x10;
        constexpr   int P_IF_5_IF0_WE_OFFSET = 4;
        constexpr   int P_IF_5_IF0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_5_U94_V2 = 0x8;
        constexpr   int P_IF_5_U94_V2_OFFSET = 3;
        constexpr   int P_IF_5_U94_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_5_U94_V1 = 0x4;
        constexpr   int P_IF_5_U94_V1_OFFSET = 2;
        constexpr   int P_IF_5_U94_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_5_U95_V2 = 0x2;
        constexpr   int P_IF_5_U95_V2_OFFSET = 1;
        constexpr   int P_IF_5_U95_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_5_U95_V1 = 0x1;
        constexpr   int P_IF_5_U95_V1_OFFSET = 0;
        constexpr   int P_IF_5_U95_V1_RESET = 0x1;
        // Definitions for RFPORT_RFP::P_DIGIPOT0_5
        constexpr  XDB::REG_ADDR_TYPE P_DIGIPOT0_5 = 0x1b8;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT0_5_DP0_RDACBIT = 0x200;
        constexpr   int P_DIGIPOT0_5_DP0_RDACBIT_OFFSET = 9;
        constexpr   int P_DIGIPOT0_5_DP0_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT0_5_DP0_SHUTDOWN = 0x100;
        constexpr   int P_DIGIPOT0_5_DP0_SHUTDOWN_OFFSET = 8;
        constexpr   int P_DIGIPOT0_5_DP0_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT0_5_DP0_SCALE = 0xff;
        constexpr   int P_DIGIPOT0_5_DP0_SCALE_OFFSET = 0;
        constexpr   int P_DIGIPOT0_5_DP0_SCALE_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_DIGIPOT1_5
        constexpr  XDB::REG_ADDR_TYPE P_DIGIPOT1_5 = 0x1b9;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT1_5_DP1_RDACBIT = 0x200;
        constexpr   int P_DIGIPOT1_5_DP1_RDACBIT_OFFSET = 9;
        constexpr   int P_DIGIPOT1_5_DP1_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT1_5_DP1_SHUTDOWN = 0x100;
        constexpr   int P_DIGIPOT1_5_DP1_SHUTDOWN_OFFSET = 8;
        constexpr   int P_DIGIPOT1_5_DP1_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT1_5_DP1_SCALE = 0xff;
        constexpr   int P_DIGIPOT1_5_DP1_SCALE_OFFSET = 0;
        constexpr   int P_DIGIPOT1_5_DP1_SCALE_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_ANA_MUX_5
        constexpr  XDB::REG_ADDR_TYPE P_ANA_MUX_5 = 0x1ba;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_5_ANAMUX_C_WE = 0x4000;
        constexpr   int P_ANA_MUX_5_ANAMUX_C_WE_OFFSET = 14;
        constexpr   int P_ANA_MUX_5_ANAMUX_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_5_ANAMUX_EN_C = 0x2000;
        constexpr   int P_ANA_MUX_5_ANAMUX_EN_C_OFFSET = 13;
        constexpr   int P_ANA_MUX_5_ANAMUX_EN_C_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_5_ANAMUX_A_C = 0x1c00;
        constexpr   int P_ANA_MUX_5_ANAMUX_A_C_OFFSET = 10;
        constexpr   int P_ANA_MUX_5_ANAMUX_A_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_5_ANAMUX_B_WE = 0x200;
        constexpr   int P_ANA_MUX_5_ANAMUX_B_WE_OFFSET = 9;
        constexpr   int P_ANA_MUX_5_ANAMUX_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_5_ANAMUX_EN_B = 0x100;
        constexpr   int P_ANA_MUX_5_ANAMUX_EN_B_OFFSET = 8;
        constexpr   int P_ANA_MUX_5_ANAMUX_EN_B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_5_ANAMUX_A_B = 0xe0;
        constexpr   int P_ANA_MUX_5_ANAMUX_A_B_OFFSET = 5;
        constexpr   int P_ANA_MUX_5_ANAMUX_A_B_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_P11P5_SW_CTRL_5
        constexpr  XDB::REG_ADDR_TYPE P_P11P5_SW_CTRL_5 = 0x1bb;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_5_P11P5_WE = 0x2;
        constexpr   int P_P11P5_SW_CTRL_5_P11P5_WE_OFFSET = 1;
        constexpr   int P_P11P5_SW_CTRL_5_P11P5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_5_P11P5 = 0x1;
        constexpr   int P_P11P5_SW_CTRL_5_P11P5_OFFSET = 0;
        constexpr   int P_P11P5_SW_CTRL_5_P11P5_RESET = 0x0;
      // End Module RFPORT
      // Begin Module RFCOM
        // Definitions for RFCOM_RFC::TEST_6
        constexpr  XDB::REG_ADDR_TYPE TEST_6 = 0x1c0;
        constexpr   XDB::REG_MASK_TYPE TEST_6_TEST = 0xffff;
        constexpr   int TEST_6_TEST_OFFSET = 0;
        constexpr   int TEST_6_TEST_RESET = 0x0;
        // Definitions for RFCOM_RFC::REV_RESET_6
        constexpr  XDB::REG_ADDR_TYPE REV_RESET_6 = 0x1c1;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_6_RESET = 0x8000;
        constexpr   int REV_RESET_6_RESET_OFFSET = 15;
        constexpr   int REV_RESET_6_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_6_UFMCLK_WE = 0x4000;
        constexpr   int REV_RESET_6_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RESET_6_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_6_UFMCLK = 0x2000;
        constexpr   int REV_RESET_6_UFMCLK_OFFSET = 13;
        constexpr   int REV_RESET_6_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_6_MODTYPE = 0x700;
        constexpr   int REV_RESET_6_MODTYPE_OFFSET = 8;
        constexpr   int REV_RESET_6_MODTYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_6_REV = 0xff;
        constexpr   int REV_RESET_6_REV_OFFSET = 0;
        constexpr   int REV_RESET_6_REV_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_SETUP_6
        constexpr  XDB::REG_ADDR_TYPE UFM_SETUP_6 = 0x1c2;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_6_UFM_BUSY = 0x8000;
        constexpr   int UFM_SETUP_6_UFM_BUSY_OFFSET = 15;
        constexpr   int UFM_SETUP_6_UFM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_6_UFM_DV = 0x4000;
        constexpr   int UFM_SETUP_6_UFM_DV_OFFSET = 14;
        constexpr   int UFM_SETUP_6_UFM_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_6_UFM_RD_REQ = 0x2000;
        constexpr   int UFM_SETUP_6_UFM_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SETUP_6_UFM_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_6_UFM_WR_REQ = 0x1000;
        constexpr   int UFM_SETUP_6_UFM_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SETUP_6_UFM_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_6_UFM_ER_REQ = 0x800;
        constexpr   int UFM_SETUP_6_UFM_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SETUP_6_UFM_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_6_UFM_ADDR_WE = 0x200;
        constexpr   int UFM_SETUP_6_UFM_ADDR_WE_OFFSET = 9;
        constexpr   int UFM_SETUP_6_UFM_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_6_UFM_ADDR = 0x1ff;
        constexpr   int UFM_SETUP_6_UFM_ADDR_OFFSET = 0;
        constexpr   int UFM_SETUP_6_UFM_ADDR_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_WDAT_6
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_6 = 0x1c3;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_6_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_6_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_6_UFM_WDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_RDAT_6
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_6 = 0x1c4;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_6_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_6_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_6_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::ATTEN_6
        constexpr  XDB::REG_ADDR_TYPE ATTEN_6 = 0x1c5;
        constexpr   XDB::REG_MASK_TYPE ATTEN_6_ATEN7_LE = 0x4000;
        constexpr   int ATTEN_6_ATEN7_LE_OFFSET = 14;
        constexpr   int ATTEN_6_ATEN7_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_6_ATEN6_LE = 0x2000;
        constexpr   int ATTEN_6_ATEN6_LE_OFFSET = 13;
        constexpr   int ATTEN_6_ATEN6_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_6_ATEN5_LE = 0x1000;
        constexpr   int ATTEN_6_ATEN5_LE_OFFSET = 12;
        constexpr   int ATTEN_6_ATEN5_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_6_ATEN4_LE = 0x800;
        constexpr   int ATTEN_6_ATEN4_LE_OFFSET = 11;
        constexpr   int ATTEN_6_ATEN4_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_6_ATEN3_LE = 0x400;
        constexpr   int ATTEN_6_ATEN3_LE_OFFSET = 10;
        constexpr   int ATTEN_6_ATEN3_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_6_ATEN2_LE = 0x200;
        constexpr   int ATTEN_6_ATEN2_LE_OFFSET = 9;
        constexpr   int ATTEN_6_ATEN2_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_6_ATEN1_LE = 0x100;
        constexpr   int ATTEN_6_ATEN1_LE_OFFSET = 8;
        constexpr   int ATTEN_6_ATEN1_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_6_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_6_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_6_ATEN_DAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::DET_ENA_6
        constexpr  XDB::REG_ADDR_TYPE DET_ENA_6 = 0x1c6;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_6_DETEN_WE = 0x20;
        constexpr   int DET_ENA_6_DETEN_WE_OFFSET = 5;
        constexpr   int DET_ENA_6_DETEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_6_DETECT_5 = 0x10;
        constexpr   int DET_ENA_6_DETECT_5_OFFSET = 4;
        constexpr   int DET_ENA_6_DETECT_5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_6_DETECT_4 = 0x8;
        constexpr   int DET_ENA_6_DETECT_4_OFFSET = 3;
        constexpr   int DET_ENA_6_DETECT_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_6_DETECT_3 = 0x4;
        constexpr   int DET_ENA_6_DETECT_3_OFFSET = 2;
        constexpr   int DET_ENA_6_DETECT_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_6_DETECT_2 = 0x2;
        constexpr   int DET_ENA_6_DETECT_2_OFFSET = 1;
        constexpr   int DET_ENA_6_DETECT_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_6_DETECT_1 = 0x1;
        constexpr   int DET_ENA_6_DETECT_1_OFFSET = 0;
        constexpr   int DET_ENA_6_DETECT_1_RESET = 0x0;
        // Definitions for RFCOM_RFC::PWR_ENA_6
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_6 = 0x1c8;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_6_POWER_10V_LO_WE = 0x200;
        constexpr   int PWR_ENA_6_POWER_10V_LO_WE_OFFSET = 9;
        constexpr   int PWR_ENA_6_POWER_10V_LO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_6_POWER_10V_LO = 0x100;
        constexpr   int PWR_ENA_6_POWER_10V_LO_OFFSET = 8;
        constexpr   int PWR_ENA_6_POWER_10V_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_6_POWER_10V_IF_WE = 0x80;
        constexpr   int PWR_ENA_6_POWER_10V_IF_WE_OFFSET = 7;
        constexpr   int PWR_ENA_6_POWER_10V_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_6_POWER_10V_IF = 0x40;
        constexpr   int PWR_ENA_6_POWER_10V_IF_OFFSET = 6;
        constexpr   int PWR_ENA_6_POWER_10V_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_6_POWER_4P5V_WE = 0x20;
        constexpr   int PWR_ENA_6_POWER_4P5V_WE_OFFSET = 5;
        constexpr   int PWR_ENA_6_POWER_4P5V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_6_POWER_4P5V = 0x10;
        constexpr   int PWR_ENA_6_POWER_4P5V_OFFSET = 4;
        constexpr   int PWR_ENA_6_POWER_4P5V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_6_POWER_8V_WE = 0x8;
        constexpr   int PWR_ENA_6_POWER_8V_WE_OFFSET = 3;
        constexpr   int PWR_ENA_6_POWER_8V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_6_POWER_8V = 0x4;
        constexpr   int PWR_ENA_6_POWER_8V_OFFSET = 2;
        constexpr   int PWR_ENA_6_POWER_8V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_6_POWER_10V_WE = 0x2;
        constexpr   int PWR_ENA_6_POWER_10V_WE_OFFSET = 1;
        constexpr   int PWR_ENA_6_POWER_10V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_6_POWER_10V = 0x1;
        constexpr   int PWR_ENA_6_POWER_10V_OFFSET = 0;
        constexpr   int PWR_ENA_6_POWER_10V_RESET = 0x0;
        // Definitions for RFCOM_RFC::ADC_CONF_6
        constexpr  XDB::REG_ADDR_TYPE ADC_CONF_6 = 0x1c9;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_6_CONFIG_UPDATE = 0x2000;
        constexpr   int ADC_CONF_6_CONFIG_UPDATE_OFFSET = 13;
        constexpr   int ADC_CONF_6_CONFIG_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_6_CHAN_CONFIG = 0x1c00;
        constexpr   int ADC_CONF_6_CHAN_CONFIG_OFFSET = 10;
        constexpr   int ADC_CONF_6_CHAN_CONFIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_6_CHAN_SEL = 0x380;
        constexpr   int ADC_CONF_6_CHAN_SEL_OFFSET = 7;
        constexpr   int ADC_CONF_6_CHAN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_6_BANDWIDTH = 0x40;
        constexpr   int ADC_CONF_6_BANDWIDTH_OFFSET = 6;
        constexpr   int ADC_CONF_6_BANDWIDTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_6_REF_BUF_SEL = 0x38;
        constexpr   int ADC_CONF_6_REF_BUF_SEL_OFFSET = 3;
        constexpr   int ADC_CONF_6_REF_BUF_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_6_SEQUENCER = 0x6;
        constexpr   int ADC_CONF_6_SEQUENCER_OFFSET = 1;
        constexpr   int ADC_CONF_6_SEQUENCER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_6_READ_CONFIG = 0x1;
        constexpr   int ADC_CONF_6_READ_CONFIG_OFFSET = 0;
        constexpr   int ADC_CONF_6_READ_CONFIG_RESET = 0x0;
        // Definitions for RFCOM_RFC::ADC_DAT_6
        constexpr  XDB::REG_ADDR_TYPE ADC_DAT_6 = 0x1ca;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_6_SOFTINIT = 0x8000;
        constexpr   int ADC_DAT_6_SOFTINIT_OFFSET = 15;
        constexpr   int ADC_DAT_6_SOFTINIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_6_DATVAL = 0x4000;
        constexpr   int ADC_DAT_6_DATVAL_OFFSET = 14;
        constexpr   int ADC_DAT_6_DATVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_6_DATA = 0x3fff;
        constexpr   int ADC_DAT_6_DATA_OFFSET = 0;
        constexpr   int ADC_DAT_6_DATA_RESET = 0x0;
        // Definitions for RFCOM_RFC::INVENTORY_6
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_6 = 0x1df;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_6_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_6_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_6_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_6_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_6_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_6_EEROM_SDA_RESET = 0x0;
      // End Module RFCOM
      // Begin Module RFDIST
        // Definitions for RFDIST_RFD::D_IN_MODE_6
        constexpr  XDB::REG_ADDR_TYPE D_IN_MODE_6 = 0x1cc;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_6_U16_WE = 0x80;
        constexpr   int D_IN_MODE_6_U16_WE_OFFSET = 7;
        constexpr   int D_IN_MODE_6_U16_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_6_U16 = 0x40;
        constexpr   int D_IN_MODE_6_U16_OFFSET = 6;
        constexpr   int D_IN_MODE_6_U16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_6_U15_WE = 0x20;
        constexpr   int D_IN_MODE_6_U15_WE_OFFSET = 5;
        constexpr   int D_IN_MODE_6_U15_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_6_U15 = 0x10;
        constexpr   int D_IN_MODE_6_U15_OFFSET = 4;
        constexpr   int D_IN_MODE_6_U15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_6_U12_WE = 0x8;
        constexpr   int D_IN_MODE_6_U12_WE_OFFSET = 3;
        constexpr   int D_IN_MODE_6_U12_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_6_U12 = 0x4;
        constexpr   int D_IN_MODE_6_U12_OFFSET = 2;
        constexpr   int D_IN_MODE_6_U12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_6_U11_WE = 0x2;
        constexpr   int D_IN_MODE_6_U11_WE_OFFSET = 1;
        constexpr   int D_IN_MODE_6_U11_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_6_U11 = 0x1;
        constexpr   int D_IN_MODE_6_U11_OFFSET = 0;
        constexpr   int D_IN_MODE_6_U11_RESET = 0x0;
        // Definitions for RFDIST_RFD::D_OUT_MODE1_6
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE1_6 = 0x1cd;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_U29_WE = 0x2000;
        constexpr   int D_OUT_MODE1_6_U29_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE1_6_U29_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_U29 = 0x1000;
        constexpr   int D_OUT_MODE1_6_U29_OFFSET = 12;
        constexpr   int D_OUT_MODE1_6_U29_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_J1_WE = 0x800;
        constexpr   int D_OUT_MODE1_6_J1_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE1_6_J1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_U25 = 0x400;
        constexpr   int D_OUT_MODE1_6_U25_OFFSET = 10;
        constexpr   int D_OUT_MODE1_6_U25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_U26 = 0x200;
        constexpr   int D_OUT_MODE1_6_U26_OFFSET = 9;
        constexpr   int D_OUT_MODE1_6_U26_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_U28 = 0x100;
        constexpr   int D_OUT_MODE1_6_U28_OFFSET = 8;
        constexpr   int D_OUT_MODE1_6_U28_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_U34_WE = 0x20;
        constexpr   int D_OUT_MODE1_6_U34_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE1_6_U34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_U34 = 0x10;
        constexpr   int D_OUT_MODE1_6_U34_OFFSET = 4;
        constexpr   int D_OUT_MODE1_6_U34_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_J2_WE = 0x8;
        constexpr   int D_OUT_MODE1_6_J2_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE1_6_J2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_U30 = 0x4;
        constexpr   int D_OUT_MODE1_6_U30_OFFSET = 2;
        constexpr   int D_OUT_MODE1_6_U30_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_U31 = 0x2;
        constexpr   int D_OUT_MODE1_6_U31_OFFSET = 1;
        constexpr   int D_OUT_MODE1_6_U31_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_U33 = 0x1;
        constexpr   int D_OUT_MODE1_6_U33_OFFSET = 0;
        constexpr   int D_OUT_MODE1_6_U33_RESET = 0x0;
        // Definitions for RFDIST_RFD::D_OUT_MODE2_6
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE2_6 = 0x1ce;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_U39_WE = 0x2000;
        constexpr   int D_OUT_MODE2_6_U39_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE2_6_U39_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_U39 = 0x1000;
        constexpr   int D_OUT_MODE2_6_U39_OFFSET = 12;
        constexpr   int D_OUT_MODE2_6_U39_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_J3_WE = 0x800;
        constexpr   int D_OUT_MODE2_6_J3_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE2_6_J3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_U35 = 0x400;
        constexpr   int D_OUT_MODE2_6_U35_OFFSET = 10;
        constexpr   int D_OUT_MODE2_6_U35_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_U36 = 0x200;
        constexpr   int D_OUT_MODE2_6_U36_OFFSET = 9;
        constexpr   int D_OUT_MODE2_6_U36_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_U38 = 0x100;
        constexpr   int D_OUT_MODE2_6_U38_OFFSET = 8;
        constexpr   int D_OUT_MODE2_6_U38_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_U44_WE = 0x20;
        constexpr   int D_OUT_MODE2_6_U44_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE2_6_U44_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_U44 = 0x10;
        constexpr   int D_OUT_MODE2_6_U44_OFFSET = 4;
        constexpr   int D_OUT_MODE2_6_U44_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_J4_WE = 0x8;
        constexpr   int D_OUT_MODE2_6_J4_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE2_6_J4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_U40 = 0x4;
        constexpr   int D_OUT_MODE2_6_U40_OFFSET = 2;
        constexpr   int D_OUT_MODE2_6_U40_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_U41 = 0x2;
        constexpr   int D_OUT_MODE2_6_U41_OFFSET = 1;
        constexpr   int D_OUT_MODE2_6_U41_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_U43 = 0x1;
        constexpr   int D_OUT_MODE2_6_U43_OFFSET = 0;
        constexpr   int D_OUT_MODE2_6_U43_RESET = 0x0;
      // End Module RFDIST
      // Begin Module RFCOM
        // Definitions for RFCOM_RFC::TEST_7
        constexpr  XDB::REG_ADDR_TYPE TEST_7 = 0x1e0;
        constexpr   XDB::REG_MASK_TYPE TEST_7_TEST = 0xffff;
        constexpr   int TEST_7_TEST_OFFSET = 0;
        constexpr   int TEST_7_TEST_RESET = 0x0;
        // Definitions for RFCOM_RFC::REV_RESET_7
        constexpr  XDB::REG_ADDR_TYPE REV_RESET_7 = 0x1e1;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_7_RESET = 0x8000;
        constexpr   int REV_RESET_7_RESET_OFFSET = 15;
        constexpr   int REV_RESET_7_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_7_UFMCLK_WE = 0x4000;
        constexpr   int REV_RESET_7_UFMCLK_WE_OFFSET = 14;
        constexpr   int REV_RESET_7_UFMCLK_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_7_UFMCLK = 0x2000;
        constexpr   int REV_RESET_7_UFMCLK_OFFSET = 13;
        constexpr   int REV_RESET_7_UFMCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_7_MODTYPE = 0x700;
        constexpr   int REV_RESET_7_MODTYPE_OFFSET = 8;
        constexpr   int REV_RESET_7_MODTYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_7_REV = 0xff;
        constexpr   int REV_RESET_7_REV_OFFSET = 0;
        constexpr   int REV_RESET_7_REV_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_SETUP_7
        constexpr  XDB::REG_ADDR_TYPE UFM_SETUP_7 = 0x1e2;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_7_UFM_BUSY = 0x8000;
        constexpr   int UFM_SETUP_7_UFM_BUSY_OFFSET = 15;
        constexpr   int UFM_SETUP_7_UFM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_7_UFM_DV = 0x4000;
        constexpr   int UFM_SETUP_7_UFM_DV_OFFSET = 14;
        constexpr   int UFM_SETUP_7_UFM_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_7_UFM_RD_REQ = 0x2000;
        constexpr   int UFM_SETUP_7_UFM_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SETUP_7_UFM_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_7_UFM_WR_REQ = 0x1000;
        constexpr   int UFM_SETUP_7_UFM_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SETUP_7_UFM_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_7_UFM_ER_REQ = 0x800;
        constexpr   int UFM_SETUP_7_UFM_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SETUP_7_UFM_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_7_UFM_ADDR_WE = 0x200;
        constexpr   int UFM_SETUP_7_UFM_ADDR_WE_OFFSET = 9;
        constexpr   int UFM_SETUP_7_UFM_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_7_UFM_ADDR = 0x1ff;
        constexpr   int UFM_SETUP_7_UFM_ADDR_OFFSET = 0;
        constexpr   int UFM_SETUP_7_UFM_ADDR_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_WDAT_7
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_7 = 0x1e3;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_7_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_7_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_7_UFM_WDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_RDAT_7
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_7 = 0x1e4;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_7_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_7_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_7_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::ATTEN_7
        constexpr  XDB::REG_ADDR_TYPE ATTEN_7 = 0x1e5;
        constexpr   XDB::REG_MASK_TYPE ATTEN_7_ATEN7_LE = 0x4000;
        constexpr   int ATTEN_7_ATEN7_LE_OFFSET = 14;
        constexpr   int ATTEN_7_ATEN7_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_7_ATEN6_LE = 0x2000;
        constexpr   int ATTEN_7_ATEN6_LE_OFFSET = 13;
        constexpr   int ATTEN_7_ATEN6_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_7_ATEN5_LE = 0x1000;
        constexpr   int ATTEN_7_ATEN5_LE_OFFSET = 12;
        constexpr   int ATTEN_7_ATEN5_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_7_ATEN4_LE = 0x800;
        constexpr   int ATTEN_7_ATEN4_LE_OFFSET = 11;
        constexpr   int ATTEN_7_ATEN4_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_7_ATEN3_LE = 0x400;
        constexpr   int ATTEN_7_ATEN3_LE_OFFSET = 10;
        constexpr   int ATTEN_7_ATEN3_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_7_ATEN2_LE = 0x200;
        constexpr   int ATTEN_7_ATEN2_LE_OFFSET = 9;
        constexpr   int ATTEN_7_ATEN2_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_7_ATEN1_LE = 0x100;
        constexpr   int ATTEN_7_ATEN1_LE_OFFSET = 8;
        constexpr   int ATTEN_7_ATEN1_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_7_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_7_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_7_ATEN_DAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::DET_ENA_7
        constexpr  XDB::REG_ADDR_TYPE DET_ENA_7 = 0x1e6;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_7_DETEN_WE = 0x20;
        constexpr   int DET_ENA_7_DETEN_WE_OFFSET = 5;
        constexpr   int DET_ENA_7_DETEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_7_DETECT_5 = 0x10;
        constexpr   int DET_ENA_7_DETECT_5_OFFSET = 4;
        constexpr   int DET_ENA_7_DETECT_5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_7_DETECT_4 = 0x8;
        constexpr   int DET_ENA_7_DETECT_4_OFFSET = 3;
        constexpr   int DET_ENA_7_DETECT_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_7_DETECT_3 = 0x4;
        constexpr   int DET_ENA_7_DETECT_3_OFFSET = 2;
        constexpr   int DET_ENA_7_DETECT_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_7_DETECT_2 = 0x2;
        constexpr   int DET_ENA_7_DETECT_2_OFFSET = 1;
        constexpr   int DET_ENA_7_DETECT_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_7_DETECT_1 = 0x1;
        constexpr   int DET_ENA_7_DETECT_1_OFFSET = 0;
        constexpr   int DET_ENA_7_DETECT_1_RESET = 0x0;
        // Definitions for RFCOM_RFC::PWR_ENA_7
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA_7 = 0x1e8;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_7_POWER_10V_LO_WE = 0x200;
        constexpr   int PWR_ENA_7_POWER_10V_LO_WE_OFFSET = 9;
        constexpr   int PWR_ENA_7_POWER_10V_LO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_7_POWER_10V_LO = 0x100;
        constexpr   int PWR_ENA_7_POWER_10V_LO_OFFSET = 8;
        constexpr   int PWR_ENA_7_POWER_10V_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_7_POWER_10V_IF_WE = 0x80;
        constexpr   int PWR_ENA_7_POWER_10V_IF_WE_OFFSET = 7;
        constexpr   int PWR_ENA_7_POWER_10V_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_7_POWER_10V_IF = 0x40;
        constexpr   int PWR_ENA_7_POWER_10V_IF_OFFSET = 6;
        constexpr   int PWR_ENA_7_POWER_10V_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_7_POWER_4P5V_WE = 0x20;
        constexpr   int PWR_ENA_7_POWER_4P5V_WE_OFFSET = 5;
        constexpr   int PWR_ENA_7_POWER_4P5V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_7_POWER_4P5V = 0x10;
        constexpr   int PWR_ENA_7_POWER_4P5V_OFFSET = 4;
        constexpr   int PWR_ENA_7_POWER_4P5V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_7_POWER_8V_WE = 0x8;
        constexpr   int PWR_ENA_7_POWER_8V_WE_OFFSET = 3;
        constexpr   int PWR_ENA_7_POWER_8V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_7_POWER_8V = 0x4;
        constexpr   int PWR_ENA_7_POWER_8V_OFFSET = 2;
        constexpr   int PWR_ENA_7_POWER_8V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_7_POWER_10V_WE = 0x2;
        constexpr   int PWR_ENA_7_POWER_10V_WE_OFFSET = 1;
        constexpr   int PWR_ENA_7_POWER_10V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_7_POWER_10V = 0x1;
        constexpr   int PWR_ENA_7_POWER_10V_OFFSET = 0;
        constexpr   int PWR_ENA_7_POWER_10V_RESET = 0x0;
        // Definitions for RFCOM_RFC::ADC_CONF_7
        constexpr  XDB::REG_ADDR_TYPE ADC_CONF_7 = 0x1e9;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_7_CONFIG_UPDATE = 0x2000;
        constexpr   int ADC_CONF_7_CONFIG_UPDATE_OFFSET = 13;
        constexpr   int ADC_CONF_7_CONFIG_UPDATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_7_CHAN_CONFIG = 0x1c00;
        constexpr   int ADC_CONF_7_CHAN_CONFIG_OFFSET = 10;
        constexpr   int ADC_CONF_7_CHAN_CONFIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_7_CHAN_SEL = 0x380;
        constexpr   int ADC_CONF_7_CHAN_SEL_OFFSET = 7;
        constexpr   int ADC_CONF_7_CHAN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_7_BANDWIDTH = 0x40;
        constexpr   int ADC_CONF_7_BANDWIDTH_OFFSET = 6;
        constexpr   int ADC_CONF_7_BANDWIDTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_7_REF_BUF_SEL = 0x38;
        constexpr   int ADC_CONF_7_REF_BUF_SEL_OFFSET = 3;
        constexpr   int ADC_CONF_7_REF_BUF_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_7_SEQUENCER = 0x6;
        constexpr   int ADC_CONF_7_SEQUENCER_OFFSET = 1;
        constexpr   int ADC_CONF_7_SEQUENCER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_CONF_7_READ_CONFIG = 0x1;
        constexpr   int ADC_CONF_7_READ_CONFIG_OFFSET = 0;
        constexpr   int ADC_CONF_7_READ_CONFIG_RESET = 0x0;
        // Definitions for RFCOM_RFC::ADC_DAT_7
        constexpr  XDB::REG_ADDR_TYPE ADC_DAT_7 = 0x1ea;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_7_SOFTINIT = 0x8000;
        constexpr   int ADC_DAT_7_SOFTINIT_OFFSET = 15;
        constexpr   int ADC_DAT_7_SOFTINIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_7_DATVAL = 0x4000;
        constexpr   int ADC_DAT_7_DATVAL_OFFSET = 14;
        constexpr   int ADC_DAT_7_DATVAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ADC_DAT_7_DATA = 0x3fff;
        constexpr   int ADC_DAT_7_DATA_OFFSET = 0;
        constexpr   int ADC_DAT_7_DATA_RESET = 0x0;
        // Definitions for RFCOM_RFC::INVENTORY_7
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_7 = 0x1ff;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_7_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_7_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_7_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_7_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_7_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_7_EEROM_SDA_RESET = 0x0;
        // End Module RFCOM
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("RFM");
            // Module RFCOM_BCAST
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_BCAST", ADC_CONF_BCAST, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_BCAST", ADC_DAT_BCAST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN_BCAST", ATTEN_BCAST, 0, 0x7f7f));
            myRegs.add(new XDB::RegisterInfo("DET_ENA_BCAST", DET_ENA_BCAST, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DET_ENA_BCAST_DETEN_WE), static_cast<unsigned int>(DET_ENA_BCAST_DETEN_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY_BCAST", INVENTORY_BCAST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_BCAST", PWR_ENA_BCAST, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_BCAST_POWER_10V_LO_WE), static_cast<unsigned int>(PWR_ENA_BCAST_POWER_10V_LO),
                           "WE", static_cast<unsigned int>(PWR_ENA_BCAST_POWER_10V_IF_WE), static_cast<unsigned int>(PWR_ENA_BCAST_POWER_10V_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_BCAST_POWER_4P5V_WE), static_cast<unsigned int>(PWR_ENA_BCAST_POWER_4P5V),
                           "WE", static_cast<unsigned int>(PWR_ENA_BCAST_POWER_8V_WE), static_cast<unsigned int>(PWR_ENA_BCAST_POWER_8V),
                           "WE", static_cast<unsigned int>(PWR_ENA_BCAST_POWER_10V_WE), static_cast<unsigned int>(PWR_ENA_BCAST_POWER_10V), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RESET_BCAST", REV_RESET_BCAST, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RESET_BCAST_RESET), static_cast<unsigned int>(REV_RESET_BCAST_RESET),
                           "WE", static_cast<unsigned int>(REV_RESET_BCAST_UFMCLK_WE), static_cast<unsigned int>(REV_RESET_BCAST_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_BCAST", TEST_BCAST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT_BCAST", UFM_RDAT_BCAST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SETUP_BCAST", UFM_SETUP_BCAST, 0, 0x3bff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SETUP_BCAST_UFM_RD_REQ), static_cast<unsigned int>(UFM_SETUP_BCAST_UFM_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_BCAST_UFM_WR_REQ), static_cast<unsigned int>(UFM_SETUP_BCAST_UFM_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_BCAST_UFM_ER_REQ), static_cast<unsigned int>(UFM_SETUP_BCAST_UFM_ER_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_BCAST_UFM_ADDR_WE), static_cast<unsigned int>(UFM_SETUP_BCAST_UFM_ADDR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT_BCAST", UFM_WDAT_BCAST, 0, 0xffff));
            // Module RFDIST_BCAST
            myRegs.add(new XDB::RegisterInfo("D_IN_MODE_BCAST", D_IN_MODE_BCAST, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_IN_MODE_BCAST_U16_WE), static_cast<unsigned int>(D_IN_MODE_BCAST_U16),
                           "WE", static_cast<unsigned int>(D_IN_MODE_BCAST_U15_WE), static_cast<unsigned int>(D_IN_MODE_BCAST_U15),
                           "WE", static_cast<unsigned int>(D_IN_MODE_BCAST_U12_WE), static_cast<unsigned int>(D_IN_MODE_BCAST_U12),
                           "WE", static_cast<unsigned int>(D_IN_MODE_BCAST_U11_WE), static_cast<unsigned int>(D_IN_MODE_BCAST_U11), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE1_BCAST", D_OUT_MODE1_BCAST, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_BCAST_U29_WE), static_cast<unsigned int>(D_OUT_MODE1_BCAST_U29),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_BCAST_J1_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_BCAST_U34_WE), static_cast<unsigned int>(D_OUT_MODE1_BCAST_U34),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_BCAST_J2_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE2_BCAST", D_OUT_MODE2_BCAST, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_BCAST_U39_WE), static_cast<unsigned int>(D_OUT_MODE2_BCAST_U39),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_BCAST_J3_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_BCAST_U44_WE), static_cast<unsigned int>(D_OUT_MODE2_BCAST_U44),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_BCAST_J4_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            // Module RFPORT_BCAST
            myRegs.add(new XDB::RegisterInfo("P_ANA_MUX_BCAST", P_ANA_MUX_BCAST, 0, 0x7fe0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_ANA_MUX_BCAST_ANAMUX_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(P_ANA_MUX_BCAST_ANAMUX_B_WE), static_cast<unsigned int>(0x1e0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_DIGIPOT0_BCAST", P_DIGIPOT0_BCAST, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("P_DIGIPOT1_BCAST", P_DIGIPOT1_BCAST, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("P_IF_BCAST", P_IF_BCAST, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_IF_BCAST_IF3_WE), static_cast<unsigned int>(0x6000),
                           "WE", static_cast<unsigned int>(P_IF_BCAST_IF2_WE), static_cast<unsigned int>(0xc00),
                           "WE", static_cast<unsigned int>(P_IF_BCAST_IF1_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(P_IF_BCAST_IF0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_LNA1_BCAST", P_LNA1_BCAST, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_LNA1_BCAST_LNA1_3_WE), static_cast<unsigned int>(0x7000),
                           "WE", static_cast<unsigned int>(P_LNA1_BCAST_LNA1_2_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(P_LNA1_BCAST_LNA1_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(P_LNA1_BCAST_LNA1_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_LNA2_BCAST", P_LNA2_BCAST, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_LNA2_BCAST_U54_WE), static_cast<unsigned int>(P_LNA2_BCAST_U54),
                           "WE", static_cast<unsigned int>(P_LNA2_BCAST_U55_WE), static_cast<unsigned int>(P_LNA2_BCAST_U55),
                           "WE", static_cast<unsigned int>(P_LNA2_BCAST_U13_WE), static_cast<unsigned int>(P_LNA2_BCAST_U13), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_P11P5_SW_CTRL_BCAST", P_P11P5_SW_CTRL_BCAST, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(P_P11P5_SW_CTRL_BCAST_P11P5_WE), static_cast<unsigned int>(P_P11P5_SW_CTRL_BCAST_P11P5_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_RF1_BCAST", P_RF1_BCAST, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_RF1_BCAST_RF3_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(P_RF1_BCAST_RF2_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(P_RF1_BCAST_RF1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(P_RF1_BCAST_RF0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_RF2_BCAST", P_RF2_BCAST, 0, 0x1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_RF2_BCAST_U120_WE), static_cast<unsigned int>(P_RF2_BCAST_U120),
                           "WE", static_cast<unsigned int>(P_RF2_BCAST_RF2_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_SRC_IN_BCAST", P_SRC_IN_BCAST, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SRC_IN_BCAST_NOISE_ON_WE), static_cast<unsigned int>(P_SRC_IN_BCAST_NOISE_ON),
                           "WE", static_cast<unsigned int>(P_SRC_IN_BCAST_SRCIN1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(P_SRC_IN_BCAST_SRCIN0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_SRC_PORT_BCAST", P_SRC_PORT_BCAST, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SRC_PORT_BCAST_U25U30U119_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_BCAST_U26_WE), static_cast<unsigned int>(P_SRC_PORT_BCAST_U26),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_BCAST_U34_WE), static_cast<unsigned int>(P_SRC_PORT_BCAST_U34),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_BCAST_U7_WE), static_cast<unsigned int>(P_SRC_PORT_BCAST_U7),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_BCAST_U31_WE), static_cast<unsigned int>(P_SRC_PORT_BCAST_U31), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_VECTOR_BCAST", P_VECTOR_BCAST, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_VECTOR_BCAST_U49_WE), static_cast<unsigned int>(P_VECTOR_BCAST_U49),
                           "WE", static_cast<unsigned int>(P_VECTOR_BCAST_U27_WE), static_cast<unsigned int>(P_VECTOR_BCAST_U27),
                           "WE", static_cast<unsigned int>(P_VECTOR_BCAST_U44_WE), static_cast<unsigned int>(P_VECTOR_BCAST_U44),
                           "WE", static_cast<unsigned int>(P_VECTOR_BCAST_U35_WE), static_cast<unsigned int>(P_VECTOR_BCAST_U35),
                           "WE", static_cast<unsigned int>(P_VECTOR_BCAST_U29_WE), static_cast<unsigned int>(P_VECTOR_BCAST_U29),
                           "WE", static_cast<unsigned int>(P_VECTOR_BCAST_U10_WE), static_cast<unsigned int>(P_VECTOR_BCAST_U10),
                           "WE", static_cast<unsigned int>(P_VECTOR_BCAST_U39_WE), static_cast<unsigned int>(P_VECTOR_BCAST_U39),
                           "WE", static_cast<unsigned int>(P_VECTOR_BCAST_U32_WE), static_cast<unsigned int>(P_VECTOR_BCAST_U32), static_cast<const char*>(0)));
            // Module RFCOM_0
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_0", ADC_CONF_0, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_0", ADC_DAT_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN_0", ATTEN_0, 0, 0x7f7f));
            myRegs.add(new XDB::RegisterInfo("DET_ENA_0", DET_ENA_0, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DET_ENA_0_DETEN_WE), static_cast<unsigned int>(DET_ENA_0_DETEN_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY_0", INVENTORY_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_0", PWR_ENA_0, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_0_POWER_10V_LO_WE), static_cast<unsigned int>(PWR_ENA_0_POWER_10V_LO),
                           "WE", static_cast<unsigned int>(PWR_ENA_0_POWER_10V_IF_WE), static_cast<unsigned int>(PWR_ENA_0_POWER_10V_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_0_POWER_4P5V_WE), static_cast<unsigned int>(PWR_ENA_0_POWER_4P5V),
                           "WE", static_cast<unsigned int>(PWR_ENA_0_POWER_8V_WE), static_cast<unsigned int>(PWR_ENA_0_POWER_8V),
                           "WE", static_cast<unsigned int>(PWR_ENA_0_POWER_10V_WE), static_cast<unsigned int>(PWR_ENA_0_POWER_10V), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RESET_0", REV_RESET_0, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RESET_0_RESET), static_cast<unsigned int>(REV_RESET_0_RESET),
                           "WE", static_cast<unsigned int>(REV_RESET_0_UFMCLK_WE), static_cast<unsigned int>(REV_RESET_0_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_0", TEST_0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT_0", UFM_RDAT_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SETUP_0", UFM_SETUP_0, 0, 0x3bff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SETUP_0_UFM_RD_REQ), static_cast<unsigned int>(UFM_SETUP_0_UFM_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_0_UFM_WR_REQ), static_cast<unsigned int>(UFM_SETUP_0_UFM_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_0_UFM_ER_REQ), static_cast<unsigned int>(UFM_SETUP_0_UFM_ER_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_0_UFM_ADDR_WE), static_cast<unsigned int>(UFM_SETUP_0_UFM_ADDR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT_0", UFM_WDAT_0, 0, 0xffff));
            // Module RFDIST_0
            myRegs.add(new XDB::RegisterInfo("D_IN_MODE_0", D_IN_MODE_0, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_IN_MODE_0_U16_WE), static_cast<unsigned int>(D_IN_MODE_0_U16),
                           "WE", static_cast<unsigned int>(D_IN_MODE_0_U15_WE), static_cast<unsigned int>(D_IN_MODE_0_U15),
                           "WE", static_cast<unsigned int>(D_IN_MODE_0_U12_WE), static_cast<unsigned int>(D_IN_MODE_0_U12),
                           "WE", static_cast<unsigned int>(D_IN_MODE_0_U11_WE), static_cast<unsigned int>(D_IN_MODE_0_U11), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE1_0", D_OUT_MODE1_0, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_0_U29_WE), static_cast<unsigned int>(D_OUT_MODE1_0_U29),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_0_J1_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_0_U34_WE), static_cast<unsigned int>(D_OUT_MODE1_0_U34),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_0_J2_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE2_0", D_OUT_MODE2_0, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_0_U39_WE), static_cast<unsigned int>(D_OUT_MODE2_0_U39),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_0_J3_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_0_U44_WE), static_cast<unsigned int>(D_OUT_MODE2_0_U44),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_0_J4_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            // Module RFCOM_1
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_1", ADC_CONF_1, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_1", ADC_DAT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN_1", ATTEN_1, 0, 0x7f7f));
            myRegs.add(new XDB::RegisterInfo("DET_ENA_1", DET_ENA_1, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DET_ENA_1_DETEN_WE), static_cast<unsigned int>(DET_ENA_1_DETEN_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY_1", INVENTORY_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_1", PWR_ENA_1, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_1_POWER_10V_LO_WE), static_cast<unsigned int>(PWR_ENA_1_POWER_10V_LO),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_POWER_10V_IF_WE), static_cast<unsigned int>(PWR_ENA_1_POWER_10V_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_POWER_4P5V_WE), static_cast<unsigned int>(PWR_ENA_1_POWER_4P5V),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_POWER_8V_WE), static_cast<unsigned int>(PWR_ENA_1_POWER_8V),
                           "WE", static_cast<unsigned int>(PWR_ENA_1_POWER_10V_WE), static_cast<unsigned int>(PWR_ENA_1_POWER_10V), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RESET_1", REV_RESET_1, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RESET_1_RESET), static_cast<unsigned int>(REV_RESET_1_RESET),
                           "WE", static_cast<unsigned int>(REV_RESET_1_UFMCLK_WE), static_cast<unsigned int>(REV_RESET_1_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_1", TEST_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT_1", UFM_RDAT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SETUP_1", UFM_SETUP_1, 0, 0x3bff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SETUP_1_UFM_RD_REQ), static_cast<unsigned int>(UFM_SETUP_1_UFM_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_1_UFM_WR_REQ), static_cast<unsigned int>(UFM_SETUP_1_UFM_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_1_UFM_ER_REQ), static_cast<unsigned int>(UFM_SETUP_1_UFM_ER_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_1_UFM_ADDR_WE), static_cast<unsigned int>(UFM_SETUP_1_UFM_ADDR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT_1", UFM_WDAT_1, 0, 0xffff));
            // Module RFPORT_1
            myRegs.add(new XDB::RegisterInfo("P_ANA_MUX_1", P_ANA_MUX_1, 0, 0x7fe0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_ANA_MUX_1_ANAMUX_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(P_ANA_MUX_1_ANAMUX_B_WE), static_cast<unsigned int>(0x1e0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_DIGIPOT0_1", P_DIGIPOT0_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("P_DIGIPOT1_1", P_DIGIPOT1_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("P_IF_1", P_IF_1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_IF_1_IF3_WE), static_cast<unsigned int>(0x6000),
                           "WE", static_cast<unsigned int>(P_IF_1_IF2_WE), static_cast<unsigned int>(0xc00),
                           "WE", static_cast<unsigned int>(P_IF_1_IF1_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(P_IF_1_IF0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_LNA1_1", P_LNA1_1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_LNA1_1_LNA1_3_WE), static_cast<unsigned int>(0x7000),
                           "WE", static_cast<unsigned int>(P_LNA1_1_LNA1_2_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(P_LNA1_1_LNA1_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(P_LNA1_1_LNA1_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_LNA2_1", P_LNA2_1, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_LNA2_1_U54_WE), static_cast<unsigned int>(P_LNA2_1_U54),
                           "WE", static_cast<unsigned int>(P_LNA2_1_U55_WE), static_cast<unsigned int>(P_LNA2_1_U55),
                           "WE", static_cast<unsigned int>(P_LNA2_1_U13_WE), static_cast<unsigned int>(P_LNA2_1_U13), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_P11P5_SW_CTRL_1", P_P11P5_SW_CTRL_1, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(P_P11P5_SW_CTRL_1_P11P5_WE), static_cast<unsigned int>(P_P11P5_SW_CTRL_1_P11P5_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_RF1_1", P_RF1_1, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_RF1_1_RF3_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(P_RF1_1_RF2_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(P_RF1_1_RF1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(P_RF1_1_RF0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_RF2_1", P_RF2_1, 0, 0x1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_RF2_1_U120_WE), static_cast<unsigned int>(P_RF2_1_U120),
                           "WE", static_cast<unsigned int>(P_RF2_1_RF2_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_SRC_IN_1", P_SRC_IN_1, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SRC_IN_1_NOISE_ON_WE), static_cast<unsigned int>(P_SRC_IN_1_NOISE_ON),
                           "WE", static_cast<unsigned int>(P_SRC_IN_1_SRCIN1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(P_SRC_IN_1_SRCIN0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_SRC_PORT_1", P_SRC_PORT_1, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SRC_PORT_1_U25U30U119_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_1_U26_WE), static_cast<unsigned int>(P_SRC_PORT_1_U26),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_1_U34_WE), static_cast<unsigned int>(P_SRC_PORT_1_U34),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_1_U7_WE), static_cast<unsigned int>(P_SRC_PORT_1_U7),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_1_U31_WE), static_cast<unsigned int>(P_SRC_PORT_1_U31), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_VECTOR_1", P_VECTOR_1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_VECTOR_1_U49_WE), static_cast<unsigned int>(P_VECTOR_1_U49),
                           "WE", static_cast<unsigned int>(P_VECTOR_1_U27_WE), static_cast<unsigned int>(P_VECTOR_1_U27),
                           "WE", static_cast<unsigned int>(P_VECTOR_1_U44_WE), static_cast<unsigned int>(P_VECTOR_1_U44),
                           "WE", static_cast<unsigned int>(P_VECTOR_1_U35_WE), static_cast<unsigned int>(P_VECTOR_1_U35),
                           "WE", static_cast<unsigned int>(P_VECTOR_1_U29_WE), static_cast<unsigned int>(P_VECTOR_1_U29),
                           "WE", static_cast<unsigned int>(P_VECTOR_1_U10_WE), static_cast<unsigned int>(P_VECTOR_1_U10),
                           "WE", static_cast<unsigned int>(P_VECTOR_1_U39_WE), static_cast<unsigned int>(P_VECTOR_1_U39),
                           "WE", static_cast<unsigned int>(P_VECTOR_1_U32_WE), static_cast<unsigned int>(P_VECTOR_1_U32), static_cast<const char*>(0)));
            // Module RFCOM_2
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_2", ADC_CONF_2, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_2", ADC_DAT_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN_2", ATTEN_2, 0, 0x7f7f));
            myRegs.add(new XDB::RegisterInfo("DET_ENA_2", DET_ENA_2, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DET_ENA_2_DETEN_WE), static_cast<unsigned int>(DET_ENA_2_DETEN_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY_2", INVENTORY_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_2", PWR_ENA_2, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_2_POWER_10V_LO_WE), static_cast<unsigned int>(PWR_ENA_2_POWER_10V_LO),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_POWER_10V_IF_WE), static_cast<unsigned int>(PWR_ENA_2_POWER_10V_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_POWER_4P5V_WE), static_cast<unsigned int>(PWR_ENA_2_POWER_4P5V),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_POWER_8V_WE), static_cast<unsigned int>(PWR_ENA_2_POWER_8V),
                           "WE", static_cast<unsigned int>(PWR_ENA_2_POWER_10V_WE), static_cast<unsigned int>(PWR_ENA_2_POWER_10V), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RESET_2", REV_RESET_2, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RESET_2_RESET), static_cast<unsigned int>(REV_RESET_2_RESET),
                           "WE", static_cast<unsigned int>(REV_RESET_2_UFMCLK_WE), static_cast<unsigned int>(REV_RESET_2_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_2", TEST_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT_2", UFM_RDAT_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SETUP_2", UFM_SETUP_2, 0, 0x3bff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SETUP_2_UFM_RD_REQ), static_cast<unsigned int>(UFM_SETUP_2_UFM_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_2_UFM_WR_REQ), static_cast<unsigned int>(UFM_SETUP_2_UFM_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_2_UFM_ER_REQ), static_cast<unsigned int>(UFM_SETUP_2_UFM_ER_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_2_UFM_ADDR_WE), static_cast<unsigned int>(UFM_SETUP_2_UFM_ADDR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT_2", UFM_WDAT_2, 0, 0xffff));
            // Module RFPORT_2
            myRegs.add(new XDB::RegisterInfo("P_ANA_MUX_2", P_ANA_MUX_2, 0, 0x7fe0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_ANA_MUX_2_ANAMUX_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(P_ANA_MUX_2_ANAMUX_B_WE), static_cast<unsigned int>(0x1e0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_DIGIPOT0_2", P_DIGIPOT0_2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("P_DIGIPOT1_2", P_DIGIPOT1_2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("P_IF_2", P_IF_2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_IF_2_IF3_WE), static_cast<unsigned int>(0x6000),
                           "WE", static_cast<unsigned int>(P_IF_2_IF2_WE), static_cast<unsigned int>(0xc00),
                           "WE", static_cast<unsigned int>(P_IF_2_IF1_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(P_IF_2_IF0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_LNA1_2", P_LNA1_2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_LNA1_2_LNA1_3_WE), static_cast<unsigned int>(0x7000),
                           "WE", static_cast<unsigned int>(P_LNA1_2_LNA1_2_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(P_LNA1_2_LNA1_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(P_LNA1_2_LNA1_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_LNA2_2", P_LNA2_2, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_LNA2_2_U54_WE), static_cast<unsigned int>(P_LNA2_2_U54),
                           "WE", static_cast<unsigned int>(P_LNA2_2_U55_WE), static_cast<unsigned int>(P_LNA2_2_U55),
                           "WE", static_cast<unsigned int>(P_LNA2_2_U13_WE), static_cast<unsigned int>(P_LNA2_2_U13), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_P11P5_SW_CTRL_2", P_P11P5_SW_CTRL_2, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(P_P11P5_SW_CTRL_2_P11P5_WE), static_cast<unsigned int>(P_P11P5_SW_CTRL_2_P11P5_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_RF1_2", P_RF1_2, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_RF1_2_RF3_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(P_RF1_2_RF2_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(P_RF1_2_RF1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(P_RF1_2_RF0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_RF2_2", P_RF2_2, 0, 0x1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_RF2_2_U120_WE), static_cast<unsigned int>(P_RF2_2_U120),
                           "WE", static_cast<unsigned int>(P_RF2_2_RF2_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_SRC_IN_2", P_SRC_IN_2, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SRC_IN_2_NOISE_ON_WE), static_cast<unsigned int>(P_SRC_IN_2_NOISE_ON),
                           "WE", static_cast<unsigned int>(P_SRC_IN_2_SRCIN1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(P_SRC_IN_2_SRCIN0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_SRC_PORT_2", P_SRC_PORT_2, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SRC_PORT_2_U25U30U119_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_2_U26_WE), static_cast<unsigned int>(P_SRC_PORT_2_U26),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_2_U34_WE), static_cast<unsigned int>(P_SRC_PORT_2_U34),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_2_U7_WE), static_cast<unsigned int>(P_SRC_PORT_2_U7),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_2_U31_WE), static_cast<unsigned int>(P_SRC_PORT_2_U31), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_VECTOR_2", P_VECTOR_2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_VECTOR_2_U49_WE), static_cast<unsigned int>(P_VECTOR_2_U49),
                           "WE", static_cast<unsigned int>(P_VECTOR_2_U27_WE), static_cast<unsigned int>(P_VECTOR_2_U27),
                           "WE", static_cast<unsigned int>(P_VECTOR_2_U44_WE), static_cast<unsigned int>(P_VECTOR_2_U44),
                           "WE", static_cast<unsigned int>(P_VECTOR_2_U35_WE), static_cast<unsigned int>(P_VECTOR_2_U35),
                           "WE", static_cast<unsigned int>(P_VECTOR_2_U29_WE), static_cast<unsigned int>(P_VECTOR_2_U29),
                           "WE", static_cast<unsigned int>(P_VECTOR_2_U10_WE), static_cast<unsigned int>(P_VECTOR_2_U10),
                           "WE", static_cast<unsigned int>(P_VECTOR_2_U39_WE), static_cast<unsigned int>(P_VECTOR_2_U39),
                           "WE", static_cast<unsigned int>(P_VECTOR_2_U32_WE), static_cast<unsigned int>(P_VECTOR_2_U32), static_cast<const char*>(0)));
            // Module RFCOM_3
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_3", ADC_CONF_3, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_3", ADC_DAT_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN_3", ATTEN_3, 0, 0x7f7f));
            myRegs.add(new XDB::RegisterInfo("DET_ENA_3", DET_ENA_3, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DET_ENA_3_DETEN_WE), static_cast<unsigned int>(DET_ENA_3_DETEN_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY_3", INVENTORY_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_3", PWR_ENA_3, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_3_POWER_10V_LO_WE), static_cast<unsigned int>(PWR_ENA_3_POWER_10V_LO),
                           "WE", static_cast<unsigned int>(PWR_ENA_3_POWER_10V_IF_WE), static_cast<unsigned int>(PWR_ENA_3_POWER_10V_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_3_POWER_4P5V_WE), static_cast<unsigned int>(PWR_ENA_3_POWER_4P5V),
                           "WE", static_cast<unsigned int>(PWR_ENA_3_POWER_8V_WE), static_cast<unsigned int>(PWR_ENA_3_POWER_8V),
                           "WE", static_cast<unsigned int>(PWR_ENA_3_POWER_10V_WE), static_cast<unsigned int>(PWR_ENA_3_POWER_10V), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RESET_3", REV_RESET_3, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RESET_3_RESET), static_cast<unsigned int>(REV_RESET_3_RESET),
                           "WE", static_cast<unsigned int>(REV_RESET_3_UFMCLK_WE), static_cast<unsigned int>(REV_RESET_3_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_3", TEST_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT_3", UFM_RDAT_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SETUP_3", UFM_SETUP_3, 0, 0x3bff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SETUP_3_UFM_RD_REQ), static_cast<unsigned int>(UFM_SETUP_3_UFM_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_3_UFM_WR_REQ), static_cast<unsigned int>(UFM_SETUP_3_UFM_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_3_UFM_ER_REQ), static_cast<unsigned int>(UFM_SETUP_3_UFM_ER_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_3_UFM_ADDR_WE), static_cast<unsigned int>(UFM_SETUP_3_UFM_ADDR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT_3", UFM_WDAT_3, 0, 0xffff));
            // Module RFDIST_3
            myRegs.add(new XDB::RegisterInfo("D_IN_MODE_3", D_IN_MODE_3, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_IN_MODE_3_U16_WE), static_cast<unsigned int>(D_IN_MODE_3_U16),
                           "WE", static_cast<unsigned int>(D_IN_MODE_3_U15_WE), static_cast<unsigned int>(D_IN_MODE_3_U15),
                           "WE", static_cast<unsigned int>(D_IN_MODE_3_U12_WE), static_cast<unsigned int>(D_IN_MODE_3_U12),
                           "WE", static_cast<unsigned int>(D_IN_MODE_3_U11_WE), static_cast<unsigned int>(D_IN_MODE_3_U11), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE1_3", D_OUT_MODE1_3, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_3_U29_WE), static_cast<unsigned int>(D_OUT_MODE1_3_U29),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_3_J1_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_3_U34_WE), static_cast<unsigned int>(D_OUT_MODE1_3_U34),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_3_J2_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE2_3", D_OUT_MODE2_3, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_3_U39_WE), static_cast<unsigned int>(D_OUT_MODE2_3_U39),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_3_J3_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_3_U44_WE), static_cast<unsigned int>(D_OUT_MODE2_3_U44),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_3_J4_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            // Module RFCOM_4
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_4", ADC_CONF_4, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_4", ADC_DAT_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN_4", ATTEN_4, 0, 0x7f7f));
            myRegs.add(new XDB::RegisterInfo("DET_ENA_4", DET_ENA_4, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DET_ENA_4_DETEN_WE), static_cast<unsigned int>(DET_ENA_4_DETEN_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY_4", INVENTORY_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_4", PWR_ENA_4, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_4_POWER_10V_LO_WE), static_cast<unsigned int>(PWR_ENA_4_POWER_10V_LO),
                           "WE", static_cast<unsigned int>(PWR_ENA_4_POWER_10V_IF_WE), static_cast<unsigned int>(PWR_ENA_4_POWER_10V_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_4_POWER_4P5V_WE), static_cast<unsigned int>(PWR_ENA_4_POWER_4P5V),
                           "WE", static_cast<unsigned int>(PWR_ENA_4_POWER_8V_WE), static_cast<unsigned int>(PWR_ENA_4_POWER_8V),
                           "WE", static_cast<unsigned int>(PWR_ENA_4_POWER_10V_WE), static_cast<unsigned int>(PWR_ENA_4_POWER_10V), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RESET_4", REV_RESET_4, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RESET_4_RESET), static_cast<unsigned int>(REV_RESET_4_RESET),
                           "WE", static_cast<unsigned int>(REV_RESET_4_UFMCLK_WE), static_cast<unsigned int>(REV_RESET_4_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_4", TEST_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT_4", UFM_RDAT_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SETUP_4", UFM_SETUP_4, 0, 0x3bff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SETUP_4_UFM_RD_REQ), static_cast<unsigned int>(UFM_SETUP_4_UFM_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_4_UFM_WR_REQ), static_cast<unsigned int>(UFM_SETUP_4_UFM_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_4_UFM_ER_REQ), static_cast<unsigned int>(UFM_SETUP_4_UFM_ER_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_4_UFM_ADDR_WE), static_cast<unsigned int>(UFM_SETUP_4_UFM_ADDR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT_4", UFM_WDAT_4, 0, 0xffff));
            // Module RFPORT_4
            myRegs.add(new XDB::RegisterInfo("P_ANA_MUX_4", P_ANA_MUX_4, 0, 0x7fe0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_ANA_MUX_4_ANAMUX_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(P_ANA_MUX_4_ANAMUX_B_WE), static_cast<unsigned int>(0x1e0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_DIGIPOT0_4", P_DIGIPOT0_4, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("P_DIGIPOT1_4", P_DIGIPOT1_4, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("P_IF_4", P_IF_4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_IF_4_IF3_WE), static_cast<unsigned int>(0x6000),
                           "WE", static_cast<unsigned int>(P_IF_4_IF2_WE), static_cast<unsigned int>(0xc00),
                           "WE", static_cast<unsigned int>(P_IF_4_IF1_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(P_IF_4_IF0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_LNA1_4", P_LNA1_4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_LNA1_4_LNA1_3_WE), static_cast<unsigned int>(0x7000),
                           "WE", static_cast<unsigned int>(P_LNA1_4_LNA1_2_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(P_LNA1_4_LNA1_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(P_LNA1_4_LNA1_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_LNA2_4", P_LNA2_4, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_LNA2_4_U54_WE), static_cast<unsigned int>(P_LNA2_4_U54),
                           "WE", static_cast<unsigned int>(P_LNA2_4_U55_WE), static_cast<unsigned int>(P_LNA2_4_U55),
                           "WE", static_cast<unsigned int>(P_LNA2_4_U13_WE), static_cast<unsigned int>(P_LNA2_4_U13), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_P11P5_SW_CTRL_4", P_P11P5_SW_CTRL_4, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(P_P11P5_SW_CTRL_4_P11P5_WE), static_cast<unsigned int>(P_P11P5_SW_CTRL_4_P11P5_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_RF1_4", P_RF1_4, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_RF1_4_RF3_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(P_RF1_4_RF2_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(P_RF1_4_RF1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(P_RF1_4_RF0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_RF2_4", P_RF2_4, 0, 0x1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_RF2_4_U120_WE), static_cast<unsigned int>(P_RF2_4_U120),
                           "WE", static_cast<unsigned int>(P_RF2_4_RF2_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_SRC_IN_4", P_SRC_IN_4, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SRC_IN_4_NOISE_ON_WE), static_cast<unsigned int>(P_SRC_IN_4_NOISE_ON),
                           "WE", static_cast<unsigned int>(P_SRC_IN_4_SRCIN1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(P_SRC_IN_4_SRCIN0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_SRC_PORT_4", P_SRC_PORT_4, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SRC_PORT_4_U25U30U119_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_4_U26_WE), static_cast<unsigned int>(P_SRC_PORT_4_U26),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_4_U34_WE), static_cast<unsigned int>(P_SRC_PORT_4_U34),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_4_U7_WE), static_cast<unsigned int>(P_SRC_PORT_4_U7),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_4_U31_WE), static_cast<unsigned int>(P_SRC_PORT_4_U31), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_VECTOR_4", P_VECTOR_4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_VECTOR_4_U49_WE), static_cast<unsigned int>(P_VECTOR_4_U49),
                           "WE", static_cast<unsigned int>(P_VECTOR_4_U27_WE), static_cast<unsigned int>(P_VECTOR_4_U27),
                           "WE", static_cast<unsigned int>(P_VECTOR_4_U44_WE), static_cast<unsigned int>(P_VECTOR_4_U44),
                           "WE", static_cast<unsigned int>(P_VECTOR_4_U35_WE), static_cast<unsigned int>(P_VECTOR_4_U35),
                           "WE", static_cast<unsigned int>(P_VECTOR_4_U29_WE), static_cast<unsigned int>(P_VECTOR_4_U29),
                           "WE", static_cast<unsigned int>(P_VECTOR_4_U10_WE), static_cast<unsigned int>(P_VECTOR_4_U10),
                           "WE", static_cast<unsigned int>(P_VECTOR_4_U39_WE), static_cast<unsigned int>(P_VECTOR_4_U39),
                           "WE", static_cast<unsigned int>(P_VECTOR_4_U32_WE), static_cast<unsigned int>(P_VECTOR_4_U32), static_cast<const char*>(0)));
            // Module RFCOM_5
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_5", ADC_CONF_5, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_5", ADC_DAT_5, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN_5", ATTEN_5, 0, 0x7f7f));
            myRegs.add(new XDB::RegisterInfo("DET_ENA_5", DET_ENA_5, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DET_ENA_5_DETEN_WE), static_cast<unsigned int>(DET_ENA_5_DETEN_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY_5", INVENTORY_5, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_5", PWR_ENA_5, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_5_POWER_10V_LO_WE), static_cast<unsigned int>(PWR_ENA_5_POWER_10V_LO),
                           "WE", static_cast<unsigned int>(PWR_ENA_5_POWER_10V_IF_WE), static_cast<unsigned int>(PWR_ENA_5_POWER_10V_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_5_POWER_4P5V_WE), static_cast<unsigned int>(PWR_ENA_5_POWER_4P5V),
                           "WE", static_cast<unsigned int>(PWR_ENA_5_POWER_8V_WE), static_cast<unsigned int>(PWR_ENA_5_POWER_8V),
                           "WE", static_cast<unsigned int>(PWR_ENA_5_POWER_10V_WE), static_cast<unsigned int>(PWR_ENA_5_POWER_10V), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RESET_5", REV_RESET_5, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RESET_5_RESET), static_cast<unsigned int>(REV_RESET_5_RESET),
                           "WE", static_cast<unsigned int>(REV_RESET_5_UFMCLK_WE), static_cast<unsigned int>(REV_RESET_5_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_5", TEST_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT_5", UFM_RDAT_5, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SETUP_5", UFM_SETUP_5, 0, 0x3bff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SETUP_5_UFM_RD_REQ), static_cast<unsigned int>(UFM_SETUP_5_UFM_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_5_UFM_WR_REQ), static_cast<unsigned int>(UFM_SETUP_5_UFM_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_5_UFM_ER_REQ), static_cast<unsigned int>(UFM_SETUP_5_UFM_ER_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_5_UFM_ADDR_WE), static_cast<unsigned int>(UFM_SETUP_5_UFM_ADDR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT_5", UFM_WDAT_5, 0, 0xffff));
            // Module RFPORT_5
            myRegs.add(new XDB::RegisterInfo("P_ANA_MUX_5", P_ANA_MUX_5, 0, 0x7fe0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_ANA_MUX_5_ANAMUX_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(P_ANA_MUX_5_ANAMUX_B_WE), static_cast<unsigned int>(0x1e0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_DIGIPOT0_5", P_DIGIPOT0_5, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("P_DIGIPOT1_5", P_DIGIPOT1_5, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("P_IF_5", P_IF_5, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_IF_5_IF3_WE), static_cast<unsigned int>(0x6000),
                           "WE", static_cast<unsigned int>(P_IF_5_IF2_WE), static_cast<unsigned int>(0xc00),
                           "WE", static_cast<unsigned int>(P_IF_5_IF1_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(P_IF_5_IF0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_LNA1_5", P_LNA1_5, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_LNA1_5_LNA1_3_WE), static_cast<unsigned int>(0x7000),
                           "WE", static_cast<unsigned int>(P_LNA1_5_LNA1_2_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(P_LNA1_5_LNA1_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(P_LNA1_5_LNA1_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_LNA2_5", P_LNA2_5, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_LNA2_5_U54_WE), static_cast<unsigned int>(P_LNA2_5_U54),
                           "WE", static_cast<unsigned int>(P_LNA2_5_U55_WE), static_cast<unsigned int>(P_LNA2_5_U55),
                           "WE", static_cast<unsigned int>(P_LNA2_5_U13_WE), static_cast<unsigned int>(P_LNA2_5_U13), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_P11P5_SW_CTRL_5", P_P11P5_SW_CTRL_5, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(P_P11P5_SW_CTRL_5_P11P5_WE), static_cast<unsigned int>(P_P11P5_SW_CTRL_5_P11P5_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_RF1_5", P_RF1_5, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_RF1_5_RF3_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(P_RF1_5_RF2_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(P_RF1_5_RF1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(P_RF1_5_RF0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_RF2_5", P_RF2_5, 0, 0x1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_RF2_5_U120_WE), static_cast<unsigned int>(P_RF2_5_U120),
                           "WE", static_cast<unsigned int>(P_RF2_5_RF2_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_SRC_IN_5", P_SRC_IN_5, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SRC_IN_5_NOISE_ON_WE), static_cast<unsigned int>(P_SRC_IN_5_NOISE_ON),
                           "WE", static_cast<unsigned int>(P_SRC_IN_5_SRCIN1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(P_SRC_IN_5_SRCIN0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_SRC_PORT_5", P_SRC_PORT_5, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SRC_PORT_5_U25U30U119_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_5_U26_WE), static_cast<unsigned int>(P_SRC_PORT_5_U26),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_5_U34_WE), static_cast<unsigned int>(P_SRC_PORT_5_U34),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_5_U7_WE), static_cast<unsigned int>(P_SRC_PORT_5_U7),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_5_U31_WE), static_cast<unsigned int>(P_SRC_PORT_5_U31), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_VECTOR_5", P_VECTOR_5, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_VECTOR_5_U49_WE), static_cast<unsigned int>(P_VECTOR_5_U49),
                           "WE", static_cast<unsigned int>(P_VECTOR_5_U27_WE), static_cast<unsigned int>(P_VECTOR_5_U27),
                           "WE", static_cast<unsigned int>(P_VECTOR_5_U44_WE), static_cast<unsigned int>(P_VECTOR_5_U44),
                           "WE", static_cast<unsigned int>(P_VECTOR_5_U35_WE), static_cast<unsigned int>(P_VECTOR_5_U35),
                           "WE", static_cast<unsigned int>(P_VECTOR_5_U29_WE), static_cast<unsigned int>(P_VECTOR_5_U29),
                           "WE", static_cast<unsigned int>(P_VECTOR_5_U10_WE), static_cast<unsigned int>(P_VECTOR_5_U10),
                           "WE", static_cast<unsigned int>(P_VECTOR_5_U39_WE), static_cast<unsigned int>(P_VECTOR_5_U39),
                           "WE", static_cast<unsigned int>(P_VECTOR_5_U32_WE), static_cast<unsigned int>(P_VECTOR_5_U32), static_cast<const char*>(0)));
            // Module RFCOM_6
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_6", ADC_CONF_6, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_6", ADC_DAT_6, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN_6", ATTEN_6, 0, 0x7f7f));
            myRegs.add(new XDB::RegisterInfo("DET_ENA_6", DET_ENA_6, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DET_ENA_6_DETEN_WE), static_cast<unsigned int>(DET_ENA_6_DETEN_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY_6", INVENTORY_6, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_6", PWR_ENA_6, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_6_POWER_10V_LO_WE), static_cast<unsigned int>(PWR_ENA_6_POWER_10V_LO),
                           "WE", static_cast<unsigned int>(PWR_ENA_6_POWER_10V_IF_WE), static_cast<unsigned int>(PWR_ENA_6_POWER_10V_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_6_POWER_4P5V_WE), static_cast<unsigned int>(PWR_ENA_6_POWER_4P5V),
                           "WE", static_cast<unsigned int>(PWR_ENA_6_POWER_8V_WE), static_cast<unsigned int>(PWR_ENA_6_POWER_8V),
                           "WE", static_cast<unsigned int>(PWR_ENA_6_POWER_10V_WE), static_cast<unsigned int>(PWR_ENA_6_POWER_10V), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RESET_6", REV_RESET_6, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RESET_6_RESET), static_cast<unsigned int>(REV_RESET_6_RESET),
                           "WE", static_cast<unsigned int>(REV_RESET_6_UFMCLK_WE), static_cast<unsigned int>(REV_RESET_6_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_6", TEST_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT_6", UFM_RDAT_6, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SETUP_6", UFM_SETUP_6, 0, 0x3bff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SETUP_6_UFM_RD_REQ), static_cast<unsigned int>(UFM_SETUP_6_UFM_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_6_UFM_WR_REQ), static_cast<unsigned int>(UFM_SETUP_6_UFM_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_6_UFM_ER_REQ), static_cast<unsigned int>(UFM_SETUP_6_UFM_ER_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_6_UFM_ADDR_WE), static_cast<unsigned int>(UFM_SETUP_6_UFM_ADDR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT_6", UFM_WDAT_6, 0, 0xffff));
            // Module RFDIST_6
            myRegs.add(new XDB::RegisterInfo("D_IN_MODE_6", D_IN_MODE_6, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_IN_MODE_6_U16_WE), static_cast<unsigned int>(D_IN_MODE_6_U16),
                           "WE", static_cast<unsigned int>(D_IN_MODE_6_U15_WE), static_cast<unsigned int>(D_IN_MODE_6_U15),
                           "WE", static_cast<unsigned int>(D_IN_MODE_6_U12_WE), static_cast<unsigned int>(D_IN_MODE_6_U12),
                           "WE", static_cast<unsigned int>(D_IN_MODE_6_U11_WE), static_cast<unsigned int>(D_IN_MODE_6_U11), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE1_6", D_OUT_MODE1_6, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_6_U29_WE), static_cast<unsigned int>(D_OUT_MODE1_6_U29),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_6_J1_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_6_U34_WE), static_cast<unsigned int>(D_OUT_MODE1_6_U34),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_6_J2_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE2_6", D_OUT_MODE2_6, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_6_U39_WE), static_cast<unsigned int>(D_OUT_MODE2_6_U39),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_6_J3_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_6_U44_WE), static_cast<unsigned int>(D_OUT_MODE2_6_U44),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_6_J4_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            // Module RFCOM_7
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_7", ADC_CONF_7, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_7", ADC_DAT_7, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN_7", ATTEN_7, 0, 0x7f7f));
            myRegs.add(new XDB::RegisterInfo("DET_ENA_7", DET_ENA_7, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DET_ENA_7_DETEN_WE), static_cast<unsigned int>(DET_ENA_7_DETEN_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY_7", INVENTORY_7, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA_7", PWR_ENA_7, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_7_POWER_10V_LO_WE), static_cast<unsigned int>(PWR_ENA_7_POWER_10V_LO),
                           "WE", static_cast<unsigned int>(PWR_ENA_7_POWER_10V_IF_WE), static_cast<unsigned int>(PWR_ENA_7_POWER_10V_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_7_POWER_4P5V_WE), static_cast<unsigned int>(PWR_ENA_7_POWER_4P5V),
                           "WE", static_cast<unsigned int>(PWR_ENA_7_POWER_8V_WE), static_cast<unsigned int>(PWR_ENA_7_POWER_8V),
                           "WE", static_cast<unsigned int>(PWR_ENA_7_POWER_10V_WE), static_cast<unsigned int>(PWR_ENA_7_POWER_10V), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RESET_7", REV_RESET_7, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RESET_7_RESET), static_cast<unsigned int>(REV_RESET_7_RESET),
                           "WE", static_cast<unsigned int>(REV_RESET_7_UFMCLK_WE), static_cast<unsigned int>(REV_RESET_7_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST_7", TEST_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT_7", UFM_RDAT_7, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SETUP_7", UFM_SETUP_7, 0, 0x3bff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SETUP_7_UFM_RD_REQ), static_cast<unsigned int>(UFM_SETUP_7_UFM_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_7_UFM_WR_REQ), static_cast<unsigned int>(UFM_SETUP_7_UFM_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_7_UFM_ER_REQ), static_cast<unsigned int>(UFM_SETUP_7_UFM_ER_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_7_UFM_ADDR_WE), static_cast<unsigned int>(UFM_SETUP_7_UFM_ADDR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT_7", UFM_WDAT_7, 0, 0xffff));
        }
#endif // INSTALL_REGTABLE
      } // End RFM

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        MSB::installRegTable(tbl);

        RFM::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace BIG
    namespace MOD_ONLY {
      namespace RFM { 
     // Begin Module RFCOM
        // Definitions for RFCOM_RFC::TEST
        constexpr  XDB::REG_ADDR_TYPE TEST = 0x0;
        constexpr   XDB::REG_MASK_TYPE TEST_TEST = 0xffff;
        constexpr   int TEST_TEST_OFFSET = 0;
        constexpr   int TEST_TEST_RESET = 0x0;
        // Definitions for RFCOM_RFC::REV_RESET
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
        constexpr   XDB::REG_MASK_TYPE REV_RESET_MODTYPE = 0x700;
        constexpr   int REV_RESET_MODTYPE_OFFSET = 8;
        constexpr   int REV_RESET_MODTYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_REV = 0xff;
        constexpr   int REV_RESET_REV_OFFSET = 0;
        constexpr   int REV_RESET_REV_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_SETUP
        constexpr  XDB::REG_ADDR_TYPE UFM_SETUP = 0x2;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_BUSY = 0x8000;
        constexpr   int UFM_SETUP_UFM_BUSY_OFFSET = 15;
        constexpr   int UFM_SETUP_UFM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_DV = 0x4000;
        constexpr   int UFM_SETUP_UFM_DV_OFFSET = 14;
        constexpr   int UFM_SETUP_UFM_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_RD_REQ = 0x2000;
        constexpr   int UFM_SETUP_UFM_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SETUP_UFM_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_WR_REQ = 0x1000;
        constexpr   int UFM_SETUP_UFM_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SETUP_UFM_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_ER_REQ = 0x800;
        constexpr   int UFM_SETUP_UFM_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SETUP_UFM_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_ADDR_WE = 0x200;
        constexpr   int UFM_SETUP_UFM_ADDR_WE_OFFSET = 9;
        constexpr   int UFM_SETUP_UFM_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_ADDR = 0x1ff;
        constexpr   int UFM_SETUP_UFM_ADDR_OFFSET = 0;
        constexpr   int UFM_SETUP_UFM_ADDR_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_WDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT = 0x3;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_UFM_WDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_RDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT = 0x4;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::ATTEN
        constexpr  XDB::REG_ADDR_TYPE ATTEN = 0x5;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN7_LE = 0x4000;
        constexpr   int ATTEN_ATEN7_LE_OFFSET = 14;
        constexpr   int ATTEN_ATEN7_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN6_LE = 0x2000;
        constexpr   int ATTEN_ATEN6_LE_OFFSET = 13;
        constexpr   int ATTEN_ATEN6_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN5_LE = 0x1000;
        constexpr   int ATTEN_ATEN5_LE_OFFSET = 12;
        constexpr   int ATTEN_ATEN5_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN4_LE = 0x800;
        constexpr   int ATTEN_ATEN4_LE_OFFSET = 11;
        constexpr   int ATTEN_ATEN4_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN3_LE = 0x400;
        constexpr   int ATTEN_ATEN3_LE_OFFSET = 10;
        constexpr   int ATTEN_ATEN3_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN2_LE = 0x200;
        constexpr   int ATTEN_ATEN2_LE_OFFSET = 9;
        constexpr   int ATTEN_ATEN2_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN1_LE = 0x100;
        constexpr   int ATTEN_ATEN1_LE_OFFSET = 8;
        constexpr   int ATTEN_ATEN1_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_ATEN_DAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::DET_ENA
        constexpr  XDB::REG_ADDR_TYPE DET_ENA = 0x6;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETEN_WE = 0x20;
        constexpr   int DET_ENA_DETEN_WE_OFFSET = 5;
        constexpr   int DET_ENA_DETEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETECT_5 = 0x10;
        constexpr   int DET_ENA_DETECT_5_OFFSET = 4;
        constexpr   int DET_ENA_DETECT_5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETECT_4 = 0x8;
        constexpr   int DET_ENA_DETECT_4_OFFSET = 3;
        constexpr   int DET_ENA_DETECT_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETECT_3 = 0x4;
        constexpr   int DET_ENA_DETECT_3_OFFSET = 2;
        constexpr   int DET_ENA_DETECT_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETECT_2 = 0x2;
        constexpr   int DET_ENA_DETECT_2_OFFSET = 1;
        constexpr   int DET_ENA_DETECT_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETECT_1 = 0x1;
        constexpr   int DET_ENA_DETECT_1_OFFSET = 0;
        constexpr   int DET_ENA_DETECT_1_RESET = 0x0;
        // Definitions for RFCOM_RFC::PWR_ENA
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA = 0x8;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V_LO_WE = 0x200;
        constexpr   int PWR_ENA_POWER_10V_LO_WE_OFFSET = 9;
        constexpr   int PWR_ENA_POWER_10V_LO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V_LO = 0x100;
        constexpr   int PWR_ENA_POWER_10V_LO_OFFSET = 8;
        constexpr   int PWR_ENA_POWER_10V_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V_IF_WE = 0x80;
        constexpr   int PWR_ENA_POWER_10V_IF_WE_OFFSET = 7;
        constexpr   int PWR_ENA_POWER_10V_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V_IF = 0x40;
        constexpr   int PWR_ENA_POWER_10V_IF_OFFSET = 6;
        constexpr   int PWR_ENA_POWER_10V_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_4P5V_WE = 0x20;
        constexpr   int PWR_ENA_POWER_4P5V_WE_OFFSET = 5;
        constexpr   int PWR_ENA_POWER_4P5V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_4P5V = 0x10;
        constexpr   int PWR_ENA_POWER_4P5V_OFFSET = 4;
        constexpr   int PWR_ENA_POWER_4P5V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_8V_WE = 0x8;
        constexpr   int PWR_ENA_POWER_8V_WE_OFFSET = 3;
        constexpr   int PWR_ENA_POWER_8V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_8V = 0x4;
        constexpr   int PWR_ENA_POWER_8V_OFFSET = 2;
        constexpr   int PWR_ENA_POWER_8V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V_WE = 0x2;
        constexpr   int PWR_ENA_POWER_10V_WE_OFFSET = 1;
        constexpr   int PWR_ENA_POWER_10V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V = 0x1;
        constexpr   int PWR_ENA_POWER_10V_OFFSET = 0;
        constexpr   int PWR_ENA_POWER_10V_RESET = 0x0;
        // Definitions for RFCOM_RFC::ADC_CONF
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
        // Definitions for RFCOM_RFC::ADC_DAT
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
        // Definitions for RFCOM_RFC::INVENTORY
        constexpr  XDB::REG_ADDR_TYPE INVENTORY = 0x1f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_EEROM_SDA_RESET = 0x0;
        // End Module RFCOM
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("RFM");
            // Module RFCOM
            myRegs.add(new XDB::RegisterInfo("ADC_CONF", ADC_CONF, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT", ADC_DAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN", ATTEN, 0, 0x7f7f));
            myRegs.add(new XDB::RegisterInfo("DET_ENA", DET_ENA, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DET_ENA_DETEN_WE), static_cast<unsigned int>(DET_ENA_DETEN_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY", INVENTORY, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA", PWR_ENA, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_POWER_10V_LO_WE), static_cast<unsigned int>(PWR_ENA_POWER_10V_LO),
                           "WE", static_cast<unsigned int>(PWR_ENA_POWER_10V_IF_WE), static_cast<unsigned int>(PWR_ENA_POWER_10V_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_POWER_4P5V_WE), static_cast<unsigned int>(PWR_ENA_POWER_4P5V),
                           "WE", static_cast<unsigned int>(PWR_ENA_POWER_8V_WE), static_cast<unsigned int>(PWR_ENA_POWER_8V),
                           "WE", static_cast<unsigned int>(PWR_ENA_POWER_10V_WE), static_cast<unsigned int>(PWR_ENA_POWER_10V), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RESET", REV_RESET, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RESET_RESET), static_cast<unsigned int>(REV_RESET_RESET),
                           "WE", static_cast<unsigned int>(REV_RESET_UFMCLK_WE), static_cast<unsigned int>(REV_RESET_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST", TEST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT", UFM_RDAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SETUP", UFM_SETUP, 0, 0x3bff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SETUP_UFM_RD_REQ), static_cast<unsigned int>(UFM_SETUP_UFM_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_UFM_WR_REQ), static_cast<unsigned int>(UFM_SETUP_UFM_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_UFM_ER_REQ), static_cast<unsigned int>(UFM_SETUP_UFM_ER_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_UFM_ADDR_WE), static_cast<unsigned int>(UFM_SETUP_UFM_ADDR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT", UFM_WDAT, 0, 0xffff));
        }
#endif // INSTALL_REGTABLE
      } // End RFM

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        RFM::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace MOD_ONLY
    namespace PORT_ONLY {
      namespace RFM { 
     // Begin Module RFCOM
        // Definitions for RFCOM_RFC::TEST
        constexpr  XDB::REG_ADDR_TYPE TEST = 0x0;
        constexpr   XDB::REG_MASK_TYPE TEST_TEST = 0xffff;
        constexpr   int TEST_TEST_OFFSET = 0;
        constexpr   int TEST_TEST_RESET = 0x0;
        // Definitions for RFCOM_RFC::REV_RESET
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
        constexpr   XDB::REG_MASK_TYPE REV_RESET_MODTYPE = 0x700;
        constexpr   int REV_RESET_MODTYPE_OFFSET = 8;
        constexpr   int REV_RESET_MODTYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_REV = 0xff;
        constexpr   int REV_RESET_REV_OFFSET = 0;
        constexpr   int REV_RESET_REV_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_SETUP
        constexpr  XDB::REG_ADDR_TYPE UFM_SETUP = 0x2;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_BUSY = 0x8000;
        constexpr   int UFM_SETUP_UFM_BUSY_OFFSET = 15;
        constexpr   int UFM_SETUP_UFM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_DV = 0x4000;
        constexpr   int UFM_SETUP_UFM_DV_OFFSET = 14;
        constexpr   int UFM_SETUP_UFM_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_RD_REQ = 0x2000;
        constexpr   int UFM_SETUP_UFM_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SETUP_UFM_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_WR_REQ = 0x1000;
        constexpr   int UFM_SETUP_UFM_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SETUP_UFM_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_ER_REQ = 0x800;
        constexpr   int UFM_SETUP_UFM_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SETUP_UFM_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_ADDR_WE = 0x200;
        constexpr   int UFM_SETUP_UFM_ADDR_WE_OFFSET = 9;
        constexpr   int UFM_SETUP_UFM_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_ADDR = 0x1ff;
        constexpr   int UFM_SETUP_UFM_ADDR_OFFSET = 0;
        constexpr   int UFM_SETUP_UFM_ADDR_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_WDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT = 0x3;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_UFM_WDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_RDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT = 0x4;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::ATTEN
        constexpr  XDB::REG_ADDR_TYPE ATTEN = 0x5;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN7_LE = 0x4000;
        constexpr   int ATTEN_ATEN7_LE_OFFSET = 14;
        constexpr   int ATTEN_ATEN7_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN6_LE = 0x2000;
        constexpr   int ATTEN_ATEN6_LE_OFFSET = 13;
        constexpr   int ATTEN_ATEN6_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN5_LE = 0x1000;
        constexpr   int ATTEN_ATEN5_LE_OFFSET = 12;
        constexpr   int ATTEN_ATEN5_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN4_LE = 0x800;
        constexpr   int ATTEN_ATEN4_LE_OFFSET = 11;
        constexpr   int ATTEN_ATEN4_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN3_LE = 0x400;
        constexpr   int ATTEN_ATEN3_LE_OFFSET = 10;
        constexpr   int ATTEN_ATEN3_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN2_LE = 0x200;
        constexpr   int ATTEN_ATEN2_LE_OFFSET = 9;
        constexpr   int ATTEN_ATEN2_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN1_LE = 0x100;
        constexpr   int ATTEN_ATEN1_LE_OFFSET = 8;
        constexpr   int ATTEN_ATEN1_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_ATEN_DAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::DET_ENA
        constexpr  XDB::REG_ADDR_TYPE DET_ENA = 0x6;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETEN_WE = 0x20;
        constexpr   int DET_ENA_DETEN_WE_OFFSET = 5;
        constexpr   int DET_ENA_DETEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETECT_5 = 0x10;
        constexpr   int DET_ENA_DETECT_5_OFFSET = 4;
        constexpr   int DET_ENA_DETECT_5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETECT_4 = 0x8;
        constexpr   int DET_ENA_DETECT_4_OFFSET = 3;
        constexpr   int DET_ENA_DETECT_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETECT_3 = 0x4;
        constexpr   int DET_ENA_DETECT_3_OFFSET = 2;
        constexpr   int DET_ENA_DETECT_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETECT_2 = 0x2;
        constexpr   int DET_ENA_DETECT_2_OFFSET = 1;
        constexpr   int DET_ENA_DETECT_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETECT_1 = 0x1;
        constexpr   int DET_ENA_DETECT_1_OFFSET = 0;
        constexpr   int DET_ENA_DETECT_1_RESET = 0x0;
        // Definitions for RFCOM_RFC::PWR_ENA
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA = 0x8;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V_LO_WE = 0x200;
        constexpr   int PWR_ENA_POWER_10V_LO_WE_OFFSET = 9;
        constexpr   int PWR_ENA_POWER_10V_LO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V_LO = 0x100;
        constexpr   int PWR_ENA_POWER_10V_LO_OFFSET = 8;
        constexpr   int PWR_ENA_POWER_10V_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V_IF_WE = 0x80;
        constexpr   int PWR_ENA_POWER_10V_IF_WE_OFFSET = 7;
        constexpr   int PWR_ENA_POWER_10V_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V_IF = 0x40;
        constexpr   int PWR_ENA_POWER_10V_IF_OFFSET = 6;
        constexpr   int PWR_ENA_POWER_10V_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_4P5V_WE = 0x20;
        constexpr   int PWR_ENA_POWER_4P5V_WE_OFFSET = 5;
        constexpr   int PWR_ENA_POWER_4P5V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_4P5V = 0x10;
        constexpr   int PWR_ENA_POWER_4P5V_OFFSET = 4;
        constexpr   int PWR_ENA_POWER_4P5V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_8V_WE = 0x8;
        constexpr   int PWR_ENA_POWER_8V_WE_OFFSET = 3;
        constexpr   int PWR_ENA_POWER_8V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_8V = 0x4;
        constexpr   int PWR_ENA_POWER_8V_OFFSET = 2;
        constexpr   int PWR_ENA_POWER_8V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V_WE = 0x2;
        constexpr   int PWR_ENA_POWER_10V_WE_OFFSET = 1;
        constexpr   int PWR_ENA_POWER_10V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V = 0x1;
        constexpr   int PWR_ENA_POWER_10V_OFFSET = 0;
        constexpr   int PWR_ENA_POWER_10V_RESET = 0x0;
        // Definitions for RFCOM_RFC::ADC_CONF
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
        // Definitions for RFCOM_RFC::ADC_DAT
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
        // Definitions for RFCOM_RFC::INVENTORY
        constexpr  XDB::REG_ADDR_TYPE INVENTORY = 0x1f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_EEROM_SDA_RESET = 0x0;
      // End Module RFCOM
      // Begin Module RFPORT
        // Definitions for RFPORT_RFP::P_SRC_IN
        constexpr  XDB::REG_ADDR_TYPE P_SRC_IN = 0x10;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_NOISE_ON_WE = 0x200;
        constexpr   int P_SRC_IN_NOISE_ON_WE_OFFSET = 9;
        constexpr   int P_SRC_IN_NOISE_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_NOISE_ON = 0x100;
        constexpr   int P_SRC_IN_NOISE_ON_OFFSET = 8;
        constexpr   int P_SRC_IN_NOISE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_SRCIN1_WE = 0x80;
        constexpr   int P_SRC_IN_SRCIN1_WE_OFFSET = 7;
        constexpr   int P_SRC_IN_SRCIN1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_U1 = 0x40;
        constexpr   int P_SRC_IN_U1_OFFSET = 6;
        constexpr   int P_SRC_IN_U1_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_U8 = 0x20;
        constexpr   int P_SRC_IN_U8_OFFSET = 5;
        constexpr   int P_SRC_IN_U8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_U37 = 0x10;
        constexpr   int P_SRC_IN_U37_OFFSET = 4;
        constexpr   int P_SRC_IN_U37_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_SRCIN0_WE = 0x8;
        constexpr   int P_SRC_IN_SRCIN0_WE_OFFSET = 3;
        constexpr   int P_SRC_IN_SRCIN0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_U14 = 0x4;
        constexpr   int P_SRC_IN_U14_OFFSET = 2;
        constexpr   int P_SRC_IN_U14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_U19 = 0x2;
        constexpr   int P_SRC_IN_U19_OFFSET = 1;
        constexpr   int P_SRC_IN_U19_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_U20 = 0x1;
        constexpr   int P_SRC_IN_U20_OFFSET = 0;
        constexpr   int P_SRC_IN_U20_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_SRC_PORT
        constexpr  XDB::REG_ADDR_TYPE P_SRC_PORT = 0x11;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U25U30U119_WE = 0x800;
        constexpr   int P_SRC_PORT_U25U30U119_WE_OFFSET = 11;
        constexpr   int P_SRC_PORT_U25U30U119_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U25 = 0x400;
        constexpr   int P_SRC_PORT_U25_OFFSET = 10;
        constexpr   int P_SRC_PORT_U25_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U30 = 0x200;
        constexpr   int P_SRC_PORT_U30_OFFSET = 9;
        constexpr   int P_SRC_PORT_U30_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U119 = 0x100;
        constexpr   int P_SRC_PORT_U119_OFFSET = 8;
        constexpr   int P_SRC_PORT_U119_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U26_WE = 0x80;
        constexpr   int P_SRC_PORT_U26_WE_OFFSET = 7;
        constexpr   int P_SRC_PORT_U26_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U26 = 0x40;
        constexpr   int P_SRC_PORT_U26_OFFSET = 6;
        constexpr   int P_SRC_PORT_U26_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U34_WE = 0x20;
        constexpr   int P_SRC_PORT_U34_WE_OFFSET = 5;
        constexpr   int P_SRC_PORT_U34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U34 = 0x10;
        constexpr   int P_SRC_PORT_U34_OFFSET = 4;
        constexpr   int P_SRC_PORT_U34_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U7_WE = 0x8;
        constexpr   int P_SRC_PORT_U7_WE_OFFSET = 3;
        constexpr   int P_SRC_PORT_U7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U7 = 0x4;
        constexpr   int P_SRC_PORT_U7_OFFSET = 2;
        constexpr   int P_SRC_PORT_U7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U31_WE = 0x2;
        constexpr   int P_SRC_PORT_U31_WE_OFFSET = 1;
        constexpr   int P_SRC_PORT_U31_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U31 = 0x1;
        constexpr   int P_SRC_PORT_U31_OFFSET = 0;
        constexpr   int P_SRC_PORT_U31_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_LNA1
        constexpr  XDB::REG_ADDR_TYPE P_LNA1 = 0x12;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_LNA1_3_WE = 0x8000;
        constexpr   int P_LNA1_LNA1_3_WE_OFFSET = 15;
        constexpr   int P_LNA1_LNA1_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U50 = 0x4000;
        constexpr   int P_LNA1_U50_OFFSET = 14;
        constexpr   int P_LNA1_U50_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U52 = 0x2000;
        constexpr   int P_LNA1_U52_OFFSET = 13;
        constexpr   int P_LNA1_U52_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U53 = 0x1000;
        constexpr   int P_LNA1_U53_OFFSET = 12;
        constexpr   int P_LNA1_U53_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_LNA1_2_WE = 0x800;
        constexpr   int P_LNA1_LNA1_2_WE_OFFSET = 11;
        constexpr   int P_LNA1_LNA1_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U45 = 0x400;
        constexpr   int P_LNA1_U45_OFFSET = 10;
        constexpr   int P_LNA1_U45_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U47 = 0x200;
        constexpr   int P_LNA1_U47_OFFSET = 9;
        constexpr   int P_LNA1_U47_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U48 = 0x100;
        constexpr   int P_LNA1_U48_OFFSET = 8;
        constexpr   int P_LNA1_U48_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_LNA1_1_WE = 0x80;
        constexpr   int P_LNA1_LNA1_1_WE_OFFSET = 7;
        constexpr   int P_LNA1_LNA1_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U2 = 0x40;
        constexpr   int P_LNA1_U2_OFFSET = 6;
        constexpr   int P_LNA1_U2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U4 = 0x20;
        constexpr   int P_LNA1_U4_OFFSET = 5;
        constexpr   int P_LNA1_U4_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U67 = 0x10;
        constexpr   int P_LNA1_U67_OFFSET = 4;
        constexpr   int P_LNA1_U67_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_LNA1_0_WE = 0x8;
        constexpr   int P_LNA1_LNA1_0_WE_OFFSET = 3;
        constexpr   int P_LNA1_LNA1_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U40 = 0x4;
        constexpr   int P_LNA1_U40_OFFSET = 2;
        constexpr   int P_LNA1_U40_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U42 = 0x2;
        constexpr   int P_LNA1_U42_OFFSET = 1;
        constexpr   int P_LNA1_U42_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U43 = 0x1;
        constexpr   int P_LNA1_U43_OFFSET = 0;
        constexpr   int P_LNA1_U43_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_LNA2
        constexpr  XDB::REG_ADDR_TYPE P_LNA2 = 0x13;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_U54_WE = 0x20;
        constexpr   int P_LNA2_U54_WE_OFFSET = 5;
        constexpr   int P_LNA2_U54_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_U54 = 0x10;
        constexpr   int P_LNA2_U54_OFFSET = 4;
        constexpr   int P_LNA2_U54_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_U55_WE = 0x8;
        constexpr   int P_LNA2_U55_WE_OFFSET = 3;
        constexpr   int P_LNA2_U55_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_U55 = 0x4;
        constexpr   int P_LNA2_U55_OFFSET = 2;
        constexpr   int P_LNA2_U55_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_U13_WE = 0x2;
        constexpr   int P_LNA2_U13_WE_OFFSET = 1;
        constexpr   int P_LNA2_U13_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_U13 = 0x1;
        constexpr   int P_LNA2_U13_OFFSET = 0;
        constexpr   int P_LNA2_U13_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_VECTOR
        constexpr  XDB::REG_ADDR_TYPE P_VECTOR = 0x14;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U49_WE = 0x8000;
        constexpr   int P_VECTOR_U49_WE_OFFSET = 15;
        constexpr   int P_VECTOR_U49_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U49 = 0x4000;
        constexpr   int P_VECTOR_U49_OFFSET = 14;
        constexpr   int P_VECTOR_U49_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U27_WE = 0x2000;
        constexpr   int P_VECTOR_U27_WE_OFFSET = 13;
        constexpr   int P_VECTOR_U27_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U27 = 0x1000;
        constexpr   int P_VECTOR_U27_OFFSET = 12;
        constexpr   int P_VECTOR_U27_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U44_WE = 0x800;
        constexpr   int P_VECTOR_U44_WE_OFFSET = 11;
        constexpr   int P_VECTOR_U44_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U44 = 0x400;
        constexpr   int P_VECTOR_U44_OFFSET = 10;
        constexpr   int P_VECTOR_U44_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U35_WE = 0x200;
        constexpr   int P_VECTOR_U35_WE_OFFSET = 9;
        constexpr   int P_VECTOR_U35_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U35 = 0x100;
        constexpr   int P_VECTOR_U35_OFFSET = 8;
        constexpr   int P_VECTOR_U35_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U29_WE = 0x80;
        constexpr   int P_VECTOR_U29_WE_OFFSET = 7;
        constexpr   int P_VECTOR_U29_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U29 = 0x40;
        constexpr   int P_VECTOR_U29_OFFSET = 6;
        constexpr   int P_VECTOR_U29_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U10_WE = 0x20;
        constexpr   int P_VECTOR_U10_WE_OFFSET = 5;
        constexpr   int P_VECTOR_U10_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U10 = 0x10;
        constexpr   int P_VECTOR_U10_OFFSET = 4;
        constexpr   int P_VECTOR_U10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U39_WE = 0x8;
        constexpr   int P_VECTOR_U39_WE_OFFSET = 3;
        constexpr   int P_VECTOR_U39_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U39 = 0x4;
        constexpr   int P_VECTOR_U39_OFFSET = 2;
        constexpr   int P_VECTOR_U39_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U32_WE = 0x2;
        constexpr   int P_VECTOR_U32_WE_OFFSET = 1;
        constexpr   int P_VECTOR_U32_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U32 = 0x1;
        constexpr   int P_VECTOR_U32_OFFSET = 0;
        constexpr   int P_VECTOR_U32_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_RF1
        constexpr  XDB::REG_ADDR_TYPE P_RF1 = 0x15;
        constexpr   XDB::REG_MASK_TYPE P_RF1_RF3_WE = 0x2000;
        constexpr   int P_RF1_RF3_WE_OFFSET = 13;
        constexpr   int P_RF1_RF3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_U60 = 0x1000;
        constexpr   int P_RF1_U60_OFFSET = 12;
        constexpr   int P_RF1_U60_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_U63 = 0x800;
        constexpr   int P_RF1_U63_OFFSET = 11;
        constexpr   int P_RF1_U63_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_RF2_WE = 0x400;
        constexpr   int P_RF1_RF2_WE_OFFSET = 10;
        constexpr   int P_RF1_RF2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_U61 = 0x200;
        constexpr   int P_RF1_U61_OFFSET = 9;
        constexpr   int P_RF1_U61_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_U62 = 0x100;
        constexpr   int P_RF1_U62_OFFSET = 8;
        constexpr   int P_RF1_U62_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_RF1_WE = 0x80;
        constexpr   int P_RF1_RF1_WE_OFFSET = 7;
        constexpr   int P_RF1_RF1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_U70 = 0x40;
        constexpr   int P_RF1_U70_OFFSET = 6;
        constexpr   int P_RF1_U70_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_U71 = 0x20;
        constexpr   int P_RF1_U71_OFFSET = 5;
        constexpr   int P_RF1_U71_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_U73 = 0x10;
        constexpr   int P_RF1_U73_OFFSET = 4;
        constexpr   int P_RF1_U73_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_RF0_WE = 0x8;
        constexpr   int P_RF1_RF0_WE_OFFSET = 3;
        constexpr   int P_RF1_RF0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_U56 = 0x4;
        constexpr   int P_RF1_U56_OFFSET = 2;
        constexpr   int P_RF1_U56_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_U57 = 0x2;
        constexpr   int P_RF1_U57_OFFSET = 1;
        constexpr   int P_RF1_U57_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_U59 = 0x1;
        constexpr   int P_RF1_U59_OFFSET = 0;
        constexpr   int P_RF1_U59_RESET = 0x1;
        // Definitions for RFPORT_RFP::P_RF2
        constexpr  XDB::REG_ADDR_TYPE P_RF2 = 0x16;
        constexpr   XDB::REG_MASK_TYPE P_RF2_U120_WE = 0x10;
        constexpr   int P_RF2_U120_WE_OFFSET = 4;
        constexpr   int P_RF2_U120_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_U120 = 0x8;
        constexpr   int P_RF2_U120_OFFSET = 3;
        constexpr   int P_RF2_U120_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_RF2_WE = 0x4;
        constexpr   int P_RF2_RF2_WE_OFFSET = 2;
        constexpr   int P_RF2_RF2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_U100 = 0x2;
        constexpr   int P_RF2_U100_OFFSET = 1;
        constexpr   int P_RF2_U100_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_U104 = 0x1;
        constexpr   int P_RF2_U104_OFFSET = 0;
        constexpr   int P_RF2_U104_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_IF
        constexpr  XDB::REG_ADDR_TYPE P_IF = 0x17;
        constexpr   XDB::REG_MASK_TYPE P_IF_IF3_WE = 0x8000;
        constexpr   int P_IF_IF3_WE_OFFSET = 15;
        constexpr   int P_IF_IF3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_U90 = 0x4000;
        constexpr   int P_IF_U90_OFFSET = 14;
        constexpr   int P_IF_U90_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_U92 = 0x2000;
        constexpr   int P_IF_U92_OFFSET = 13;
        constexpr   int P_IF_U92_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_IF2_WE = 0x1000;
        constexpr   int P_IF_IF2_WE_OFFSET = 12;
        constexpr   int P_IF_IF2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_U87 = 0x800;
        constexpr   int P_IF_U87_OFFSET = 11;
        constexpr   int P_IF_U87_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_U93 = 0x400;
        constexpr   int P_IF_U93_OFFSET = 10;
        constexpr   int P_IF_U93_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_IF_IF1_WE = 0x200;
        constexpr   int P_IF_IF1_WE_OFFSET = 9;
        constexpr   int P_IF_IF1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_U5 = 0x100;
        constexpr   int P_IF_U5_OFFSET = 8;
        constexpr   int P_IF_U5_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_IF_U88 = 0x80;
        constexpr   int P_IF_U88_OFFSET = 7;
        constexpr   int P_IF_U88_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_U89 = 0x40;
        constexpr   int P_IF_U89_OFFSET = 6;
        constexpr   int P_IF_U89_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_IF_U91 = 0x20;
        constexpr   int P_IF_U91_OFFSET = 5;
        constexpr   int P_IF_U91_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_IF0_WE = 0x10;
        constexpr   int P_IF_IF0_WE_OFFSET = 4;
        constexpr   int P_IF_IF0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_U94_V2 = 0x8;
        constexpr   int P_IF_U94_V2_OFFSET = 3;
        constexpr   int P_IF_U94_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_U94_V1 = 0x4;
        constexpr   int P_IF_U94_V1_OFFSET = 2;
        constexpr   int P_IF_U94_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_U95_V2 = 0x2;
        constexpr   int P_IF_U95_V2_OFFSET = 1;
        constexpr   int P_IF_U95_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_U95_V1 = 0x1;
        constexpr   int P_IF_U95_V1_OFFSET = 0;
        constexpr   int P_IF_U95_V1_RESET = 0x1;
        // Definitions for RFPORT_RFP::P_DIGIPOT0
        constexpr  XDB::REG_ADDR_TYPE P_DIGIPOT0 = 0x18;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT0_DP0_RDACBIT = 0x200;
        constexpr   int P_DIGIPOT0_DP0_RDACBIT_OFFSET = 9;
        constexpr   int P_DIGIPOT0_DP0_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT0_DP0_SHUTDOWN = 0x100;
        constexpr   int P_DIGIPOT0_DP0_SHUTDOWN_OFFSET = 8;
        constexpr   int P_DIGIPOT0_DP0_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT0_DP0_SCALE = 0xff;
        constexpr   int P_DIGIPOT0_DP0_SCALE_OFFSET = 0;
        constexpr   int P_DIGIPOT0_DP0_SCALE_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_DIGIPOT1
        constexpr  XDB::REG_ADDR_TYPE P_DIGIPOT1 = 0x19;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT1_DP1_RDACBIT = 0x200;
        constexpr   int P_DIGIPOT1_DP1_RDACBIT_OFFSET = 9;
        constexpr   int P_DIGIPOT1_DP1_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT1_DP1_SHUTDOWN = 0x100;
        constexpr   int P_DIGIPOT1_DP1_SHUTDOWN_OFFSET = 8;
        constexpr   int P_DIGIPOT1_DP1_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT1_DP1_SCALE = 0xff;
        constexpr   int P_DIGIPOT1_DP1_SCALE_OFFSET = 0;
        constexpr   int P_DIGIPOT1_DP1_SCALE_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_ANA_MUX
        constexpr  XDB::REG_ADDR_TYPE P_ANA_MUX = 0x1a;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_ANAMUX_C_WE = 0x4000;
        constexpr   int P_ANA_MUX_ANAMUX_C_WE_OFFSET = 14;
        constexpr   int P_ANA_MUX_ANAMUX_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_ANAMUX_EN_C = 0x2000;
        constexpr   int P_ANA_MUX_ANAMUX_EN_C_OFFSET = 13;
        constexpr   int P_ANA_MUX_ANAMUX_EN_C_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_ANAMUX_A_C = 0x1c00;
        constexpr   int P_ANA_MUX_ANAMUX_A_C_OFFSET = 10;
        constexpr   int P_ANA_MUX_ANAMUX_A_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_ANAMUX_B_WE = 0x200;
        constexpr   int P_ANA_MUX_ANAMUX_B_WE_OFFSET = 9;
        constexpr   int P_ANA_MUX_ANAMUX_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_ANAMUX_EN_B = 0x100;
        constexpr   int P_ANA_MUX_ANAMUX_EN_B_OFFSET = 8;
        constexpr   int P_ANA_MUX_ANAMUX_EN_B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_ANAMUX_A_B = 0xe0;
        constexpr   int P_ANA_MUX_ANAMUX_A_B_OFFSET = 5;
        constexpr   int P_ANA_MUX_ANAMUX_A_B_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_P11P5_SW_CTRL
        constexpr  XDB::REG_ADDR_TYPE P_P11P5_SW_CTRL = 0x1b;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_P11P5_WE = 0x2;
        constexpr   int P_P11P5_SW_CTRL_P11P5_WE_OFFSET = 1;
        constexpr   int P_P11P5_SW_CTRL_P11P5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_P11P5 = 0x1;
        constexpr   int P_P11P5_SW_CTRL_P11P5_OFFSET = 0;
        constexpr   int P_P11P5_SW_CTRL_P11P5_RESET = 0x0;
        // End Module RFPORT
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("RFM");
            // Module RFCOM
            myRegs.add(new XDB::RegisterInfo("ADC_CONF", ADC_CONF, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT", ADC_DAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN", ATTEN, 0, 0x7f7f));
            myRegs.add(new XDB::RegisterInfo("DET_ENA", DET_ENA, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DET_ENA_DETEN_WE), static_cast<unsigned int>(DET_ENA_DETEN_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY", INVENTORY, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA", PWR_ENA, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_POWER_10V_LO_WE), static_cast<unsigned int>(PWR_ENA_POWER_10V_LO),
                           "WE", static_cast<unsigned int>(PWR_ENA_POWER_10V_IF_WE), static_cast<unsigned int>(PWR_ENA_POWER_10V_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_POWER_4P5V_WE), static_cast<unsigned int>(PWR_ENA_POWER_4P5V),
                           "WE", static_cast<unsigned int>(PWR_ENA_POWER_8V_WE), static_cast<unsigned int>(PWR_ENA_POWER_8V),
                           "WE", static_cast<unsigned int>(PWR_ENA_POWER_10V_WE), static_cast<unsigned int>(PWR_ENA_POWER_10V), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RESET", REV_RESET, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RESET_RESET), static_cast<unsigned int>(REV_RESET_RESET),
                           "WE", static_cast<unsigned int>(REV_RESET_UFMCLK_WE), static_cast<unsigned int>(REV_RESET_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST", TEST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT", UFM_RDAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SETUP", UFM_SETUP, 0, 0x3bff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SETUP_UFM_RD_REQ), static_cast<unsigned int>(UFM_SETUP_UFM_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_UFM_WR_REQ), static_cast<unsigned int>(UFM_SETUP_UFM_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_UFM_ER_REQ), static_cast<unsigned int>(UFM_SETUP_UFM_ER_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_UFM_ADDR_WE), static_cast<unsigned int>(UFM_SETUP_UFM_ADDR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT", UFM_WDAT, 0, 0xffff));
            // Module RFPORT
            myRegs.add(new XDB::RegisterInfo("P_ANA_MUX", P_ANA_MUX, 0, 0x7fe0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_ANA_MUX_ANAMUX_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(P_ANA_MUX_ANAMUX_B_WE), static_cast<unsigned int>(0x1e0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_DIGIPOT0", P_DIGIPOT0, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("P_DIGIPOT1", P_DIGIPOT1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("P_IF", P_IF, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_IF_IF3_WE), static_cast<unsigned int>(0x6000),
                           "WE", static_cast<unsigned int>(P_IF_IF2_WE), static_cast<unsigned int>(0xc00),
                           "WE", static_cast<unsigned int>(P_IF_IF1_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(P_IF_IF0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_LNA1", P_LNA1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_LNA1_LNA1_3_WE), static_cast<unsigned int>(0x7000),
                           "WE", static_cast<unsigned int>(P_LNA1_LNA1_2_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(P_LNA1_LNA1_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(P_LNA1_LNA1_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_LNA2", P_LNA2, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_LNA2_U54_WE), static_cast<unsigned int>(P_LNA2_U54),
                           "WE", static_cast<unsigned int>(P_LNA2_U55_WE), static_cast<unsigned int>(P_LNA2_U55),
                           "WE", static_cast<unsigned int>(P_LNA2_U13_WE), static_cast<unsigned int>(P_LNA2_U13), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_P11P5_SW_CTRL", P_P11P5_SW_CTRL, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(P_P11P5_SW_CTRL_P11P5_WE), static_cast<unsigned int>(P_P11P5_SW_CTRL_P11P5_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_RF1", P_RF1, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_RF1_RF3_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(P_RF1_RF2_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(P_RF1_RF1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(P_RF1_RF0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_RF2", P_RF2, 0, 0x1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_RF2_U120_WE), static_cast<unsigned int>(P_RF2_U120),
                           "WE", static_cast<unsigned int>(P_RF2_RF2_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_SRC_IN", P_SRC_IN, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SRC_IN_NOISE_ON_WE), static_cast<unsigned int>(P_SRC_IN_NOISE_ON),
                           "WE", static_cast<unsigned int>(P_SRC_IN_SRCIN1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(P_SRC_IN_SRCIN0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_SRC_PORT", P_SRC_PORT, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SRC_PORT_U25U30U119_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_U26_WE), static_cast<unsigned int>(P_SRC_PORT_U26),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_U34_WE), static_cast<unsigned int>(P_SRC_PORT_U34),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_U7_WE), static_cast<unsigned int>(P_SRC_PORT_U7),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_U31_WE), static_cast<unsigned int>(P_SRC_PORT_U31), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_VECTOR", P_VECTOR, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_VECTOR_U49_WE), static_cast<unsigned int>(P_VECTOR_U49),
                           "WE", static_cast<unsigned int>(P_VECTOR_U27_WE), static_cast<unsigned int>(P_VECTOR_U27),
                           "WE", static_cast<unsigned int>(P_VECTOR_U44_WE), static_cast<unsigned int>(P_VECTOR_U44),
                           "WE", static_cast<unsigned int>(P_VECTOR_U35_WE), static_cast<unsigned int>(P_VECTOR_U35),
                           "WE", static_cast<unsigned int>(P_VECTOR_U29_WE), static_cast<unsigned int>(P_VECTOR_U29),
                           "WE", static_cast<unsigned int>(P_VECTOR_U10_WE), static_cast<unsigned int>(P_VECTOR_U10),
                           "WE", static_cast<unsigned int>(P_VECTOR_U39_WE), static_cast<unsigned int>(P_VECTOR_U39),
                           "WE", static_cast<unsigned int>(P_VECTOR_U32_WE), static_cast<unsigned int>(P_VECTOR_U32), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End RFM

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        RFM::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace PORT_ONLY
    namespace MUX_ONLY {
      namespace RFM { 
     // Begin Module RFCOM
        // Definitions for RFCOM_RFC::TEST
        constexpr  XDB::REG_ADDR_TYPE TEST = 0x0;
        constexpr   XDB::REG_MASK_TYPE TEST_TEST = 0xffff;
        constexpr   int TEST_TEST_OFFSET = 0;
        constexpr   int TEST_TEST_RESET = 0x0;
        // Definitions for RFCOM_RFC::REV_RESET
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
        constexpr   XDB::REG_MASK_TYPE REV_RESET_MODTYPE = 0x700;
        constexpr   int REV_RESET_MODTYPE_OFFSET = 8;
        constexpr   int REV_RESET_MODTYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_REV = 0xff;
        constexpr   int REV_RESET_REV_OFFSET = 0;
        constexpr   int REV_RESET_REV_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_SETUP
        constexpr  XDB::REG_ADDR_TYPE UFM_SETUP = 0x2;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_BUSY = 0x8000;
        constexpr   int UFM_SETUP_UFM_BUSY_OFFSET = 15;
        constexpr   int UFM_SETUP_UFM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_DV = 0x4000;
        constexpr   int UFM_SETUP_UFM_DV_OFFSET = 14;
        constexpr   int UFM_SETUP_UFM_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_RD_REQ = 0x2000;
        constexpr   int UFM_SETUP_UFM_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SETUP_UFM_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_WR_REQ = 0x1000;
        constexpr   int UFM_SETUP_UFM_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SETUP_UFM_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_ER_REQ = 0x800;
        constexpr   int UFM_SETUP_UFM_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SETUP_UFM_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_ADDR_WE = 0x200;
        constexpr   int UFM_SETUP_UFM_ADDR_WE_OFFSET = 9;
        constexpr   int UFM_SETUP_UFM_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_ADDR = 0x1ff;
        constexpr   int UFM_SETUP_UFM_ADDR_OFFSET = 0;
        constexpr   int UFM_SETUP_UFM_ADDR_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_WDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT = 0x3;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_UFM_WDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_RDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT = 0x4;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::ATTEN
        constexpr  XDB::REG_ADDR_TYPE ATTEN = 0x5;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN7_LE = 0x4000;
        constexpr   int ATTEN_ATEN7_LE_OFFSET = 14;
        constexpr   int ATTEN_ATEN7_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN6_LE = 0x2000;
        constexpr   int ATTEN_ATEN6_LE_OFFSET = 13;
        constexpr   int ATTEN_ATEN6_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN5_LE = 0x1000;
        constexpr   int ATTEN_ATEN5_LE_OFFSET = 12;
        constexpr   int ATTEN_ATEN5_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN4_LE = 0x800;
        constexpr   int ATTEN_ATEN4_LE_OFFSET = 11;
        constexpr   int ATTEN_ATEN4_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN3_LE = 0x400;
        constexpr   int ATTEN_ATEN3_LE_OFFSET = 10;
        constexpr   int ATTEN_ATEN3_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN2_LE = 0x200;
        constexpr   int ATTEN_ATEN2_LE_OFFSET = 9;
        constexpr   int ATTEN_ATEN2_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN1_LE = 0x100;
        constexpr   int ATTEN_ATEN1_LE_OFFSET = 8;
        constexpr   int ATTEN_ATEN1_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_ATEN_DAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::DET_ENA
        constexpr  XDB::REG_ADDR_TYPE DET_ENA = 0x6;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETEN_WE = 0x20;
        constexpr   int DET_ENA_DETEN_WE_OFFSET = 5;
        constexpr   int DET_ENA_DETEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETECT_5 = 0x10;
        constexpr   int DET_ENA_DETECT_5_OFFSET = 4;
        constexpr   int DET_ENA_DETECT_5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETECT_4 = 0x8;
        constexpr   int DET_ENA_DETECT_4_OFFSET = 3;
        constexpr   int DET_ENA_DETECT_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETECT_3 = 0x4;
        constexpr   int DET_ENA_DETECT_3_OFFSET = 2;
        constexpr   int DET_ENA_DETECT_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETECT_2 = 0x2;
        constexpr   int DET_ENA_DETECT_2_OFFSET = 1;
        constexpr   int DET_ENA_DETECT_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETECT_1 = 0x1;
        constexpr   int DET_ENA_DETECT_1_OFFSET = 0;
        constexpr   int DET_ENA_DETECT_1_RESET = 0x0;
        // Definitions for RFCOM_RFC::PWR_ENA
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA = 0x8;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V_LO_WE = 0x200;
        constexpr   int PWR_ENA_POWER_10V_LO_WE_OFFSET = 9;
        constexpr   int PWR_ENA_POWER_10V_LO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V_LO = 0x100;
        constexpr   int PWR_ENA_POWER_10V_LO_OFFSET = 8;
        constexpr   int PWR_ENA_POWER_10V_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V_IF_WE = 0x80;
        constexpr   int PWR_ENA_POWER_10V_IF_WE_OFFSET = 7;
        constexpr   int PWR_ENA_POWER_10V_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V_IF = 0x40;
        constexpr   int PWR_ENA_POWER_10V_IF_OFFSET = 6;
        constexpr   int PWR_ENA_POWER_10V_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_4P5V_WE = 0x20;
        constexpr   int PWR_ENA_POWER_4P5V_WE_OFFSET = 5;
        constexpr   int PWR_ENA_POWER_4P5V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_4P5V = 0x10;
        constexpr   int PWR_ENA_POWER_4P5V_OFFSET = 4;
        constexpr   int PWR_ENA_POWER_4P5V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_8V_WE = 0x8;
        constexpr   int PWR_ENA_POWER_8V_WE_OFFSET = 3;
        constexpr   int PWR_ENA_POWER_8V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_8V = 0x4;
        constexpr   int PWR_ENA_POWER_8V_OFFSET = 2;
        constexpr   int PWR_ENA_POWER_8V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V_WE = 0x2;
        constexpr   int PWR_ENA_POWER_10V_WE_OFFSET = 1;
        constexpr   int PWR_ENA_POWER_10V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V = 0x1;
        constexpr   int PWR_ENA_POWER_10V_OFFSET = 0;
        constexpr   int PWR_ENA_POWER_10V_RESET = 0x0;
        // Definitions for RFCOM_RFC::ADC_CONF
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
        // Definitions for RFCOM_RFC::ADC_DAT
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
        // Definitions for RFCOM_RFC::INVENTORY
        constexpr  XDB::REG_ADDR_TYPE INVENTORY = 0x1f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_EEROM_SDA_RESET = 0x0;
      // End Module RFCOM
      // Begin Module RFDIST
        // Definitions for RFDIST_RFD::D_IN_MODE
        constexpr  XDB::REG_ADDR_TYPE D_IN_MODE = 0xc;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_U16_WE = 0x80;
        constexpr   int D_IN_MODE_U16_WE_OFFSET = 7;
        constexpr   int D_IN_MODE_U16_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_U16 = 0x40;
        constexpr   int D_IN_MODE_U16_OFFSET = 6;
        constexpr   int D_IN_MODE_U16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_U15_WE = 0x20;
        constexpr   int D_IN_MODE_U15_WE_OFFSET = 5;
        constexpr   int D_IN_MODE_U15_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_U15 = 0x10;
        constexpr   int D_IN_MODE_U15_OFFSET = 4;
        constexpr   int D_IN_MODE_U15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_U12_WE = 0x8;
        constexpr   int D_IN_MODE_U12_WE_OFFSET = 3;
        constexpr   int D_IN_MODE_U12_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_U12 = 0x4;
        constexpr   int D_IN_MODE_U12_OFFSET = 2;
        constexpr   int D_IN_MODE_U12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_U11_WE = 0x2;
        constexpr   int D_IN_MODE_U11_WE_OFFSET = 1;
        constexpr   int D_IN_MODE_U11_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_U11 = 0x1;
        constexpr   int D_IN_MODE_U11_OFFSET = 0;
        constexpr   int D_IN_MODE_U11_RESET = 0x0;
        // Definitions for RFDIST_RFD::D_OUT_MODE1
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE1 = 0xd;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_U29_WE = 0x2000;
        constexpr   int D_OUT_MODE1_U29_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE1_U29_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_U29 = 0x1000;
        constexpr   int D_OUT_MODE1_U29_OFFSET = 12;
        constexpr   int D_OUT_MODE1_U29_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_J1_WE = 0x800;
        constexpr   int D_OUT_MODE1_J1_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE1_J1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_U25 = 0x400;
        constexpr   int D_OUT_MODE1_U25_OFFSET = 10;
        constexpr   int D_OUT_MODE1_U25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_U26 = 0x200;
        constexpr   int D_OUT_MODE1_U26_OFFSET = 9;
        constexpr   int D_OUT_MODE1_U26_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_U28 = 0x100;
        constexpr   int D_OUT_MODE1_U28_OFFSET = 8;
        constexpr   int D_OUT_MODE1_U28_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_U34_WE = 0x20;
        constexpr   int D_OUT_MODE1_U34_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE1_U34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_U34 = 0x10;
        constexpr   int D_OUT_MODE1_U34_OFFSET = 4;
        constexpr   int D_OUT_MODE1_U34_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_J2_WE = 0x8;
        constexpr   int D_OUT_MODE1_J2_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE1_J2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_U30 = 0x4;
        constexpr   int D_OUT_MODE1_U30_OFFSET = 2;
        constexpr   int D_OUT_MODE1_U30_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_U31 = 0x2;
        constexpr   int D_OUT_MODE1_U31_OFFSET = 1;
        constexpr   int D_OUT_MODE1_U31_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_U33 = 0x1;
        constexpr   int D_OUT_MODE1_U33_OFFSET = 0;
        constexpr   int D_OUT_MODE1_U33_RESET = 0x0;
        // Definitions for RFDIST_RFD::D_OUT_MODE2
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE2 = 0xe;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_U39_WE = 0x2000;
        constexpr   int D_OUT_MODE2_U39_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE2_U39_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_U39 = 0x1000;
        constexpr   int D_OUT_MODE2_U39_OFFSET = 12;
        constexpr   int D_OUT_MODE2_U39_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_J3_WE = 0x800;
        constexpr   int D_OUT_MODE2_J3_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE2_J3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_U35 = 0x400;
        constexpr   int D_OUT_MODE2_U35_OFFSET = 10;
        constexpr   int D_OUT_MODE2_U35_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_U36 = 0x200;
        constexpr   int D_OUT_MODE2_U36_OFFSET = 9;
        constexpr   int D_OUT_MODE2_U36_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_U38 = 0x100;
        constexpr   int D_OUT_MODE2_U38_OFFSET = 8;
        constexpr   int D_OUT_MODE2_U38_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_U44_WE = 0x20;
        constexpr   int D_OUT_MODE2_U44_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE2_U44_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_U44 = 0x10;
        constexpr   int D_OUT_MODE2_U44_OFFSET = 4;
        constexpr   int D_OUT_MODE2_U44_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_J4_WE = 0x8;
        constexpr   int D_OUT_MODE2_J4_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE2_J4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_U40 = 0x4;
        constexpr   int D_OUT_MODE2_U40_OFFSET = 2;
        constexpr   int D_OUT_MODE2_U40_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_U41 = 0x2;
        constexpr   int D_OUT_MODE2_U41_OFFSET = 1;
        constexpr   int D_OUT_MODE2_U41_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_U43 = 0x1;
        constexpr   int D_OUT_MODE2_U43_OFFSET = 0;
        constexpr   int D_OUT_MODE2_U43_RESET = 0x0;
        // End Module RFDIST
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("RFM");
            // Module RFCOM
            myRegs.add(new XDB::RegisterInfo("ADC_CONF", ADC_CONF, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT", ADC_DAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN", ATTEN, 0, 0x7f7f));
            myRegs.add(new XDB::RegisterInfo("DET_ENA", DET_ENA, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DET_ENA_DETEN_WE), static_cast<unsigned int>(DET_ENA_DETEN_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY", INVENTORY, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA", PWR_ENA, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_POWER_10V_LO_WE), static_cast<unsigned int>(PWR_ENA_POWER_10V_LO),
                           "WE", static_cast<unsigned int>(PWR_ENA_POWER_10V_IF_WE), static_cast<unsigned int>(PWR_ENA_POWER_10V_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_POWER_4P5V_WE), static_cast<unsigned int>(PWR_ENA_POWER_4P5V),
                           "WE", static_cast<unsigned int>(PWR_ENA_POWER_8V_WE), static_cast<unsigned int>(PWR_ENA_POWER_8V),
                           "WE", static_cast<unsigned int>(PWR_ENA_POWER_10V_WE), static_cast<unsigned int>(PWR_ENA_POWER_10V), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RESET", REV_RESET, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RESET_RESET), static_cast<unsigned int>(REV_RESET_RESET),
                           "WE", static_cast<unsigned int>(REV_RESET_UFMCLK_WE), static_cast<unsigned int>(REV_RESET_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST", TEST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT", UFM_RDAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SETUP", UFM_SETUP, 0, 0x3bff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SETUP_UFM_RD_REQ), static_cast<unsigned int>(UFM_SETUP_UFM_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_UFM_WR_REQ), static_cast<unsigned int>(UFM_SETUP_UFM_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_UFM_ER_REQ), static_cast<unsigned int>(UFM_SETUP_UFM_ER_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_UFM_ADDR_WE), static_cast<unsigned int>(UFM_SETUP_UFM_ADDR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT", UFM_WDAT, 0, 0xffff));
            // Module RFDIST
            myRegs.add(new XDB::RegisterInfo("D_IN_MODE", D_IN_MODE, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_IN_MODE_U16_WE), static_cast<unsigned int>(D_IN_MODE_U16),
                           "WE", static_cast<unsigned int>(D_IN_MODE_U15_WE), static_cast<unsigned int>(D_IN_MODE_U15),
                           "WE", static_cast<unsigned int>(D_IN_MODE_U12_WE), static_cast<unsigned int>(D_IN_MODE_U12),
                           "WE", static_cast<unsigned int>(D_IN_MODE_U11_WE), static_cast<unsigned int>(D_IN_MODE_U11), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE1", D_OUT_MODE1, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_U29_WE), static_cast<unsigned int>(D_OUT_MODE1_U29),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_J1_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_U34_WE), static_cast<unsigned int>(D_OUT_MODE1_U34),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_J2_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE2", D_OUT_MODE2, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_U39_WE), static_cast<unsigned int>(D_OUT_MODE2_U39),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_J3_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_U44_WE), static_cast<unsigned int>(D_OUT_MODE2_U44),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_J4_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End RFM

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        RFM::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace MUX_ONLY
    namespace MOD_ANY {
      namespace RFM { 
     // Begin Module RFCOM
        // Definitions for RFCOM_RFC::TEST
        constexpr  XDB::REG_ADDR_TYPE TEST = 0x0;
        constexpr   XDB::REG_MASK_TYPE TEST_TEST = 0xffff;
        constexpr   int TEST_TEST_OFFSET = 0;
        constexpr   int TEST_TEST_RESET = 0x0;
        // Definitions for RFCOM_RFC::REV_RESET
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
        constexpr   XDB::REG_MASK_TYPE REV_RESET_MODTYPE = 0x700;
        constexpr   int REV_RESET_MODTYPE_OFFSET = 8;
        constexpr   int REV_RESET_MODTYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_REV = 0xff;
        constexpr   int REV_RESET_REV_OFFSET = 0;
        constexpr   int REV_RESET_REV_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_SETUP
        constexpr  XDB::REG_ADDR_TYPE UFM_SETUP = 0x2;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_BUSY = 0x8000;
        constexpr   int UFM_SETUP_UFM_BUSY_OFFSET = 15;
        constexpr   int UFM_SETUP_UFM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_DV = 0x4000;
        constexpr   int UFM_SETUP_UFM_DV_OFFSET = 14;
        constexpr   int UFM_SETUP_UFM_DV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_RD_REQ = 0x2000;
        constexpr   int UFM_SETUP_UFM_RD_REQ_OFFSET = 13;
        constexpr   int UFM_SETUP_UFM_RD_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_WR_REQ = 0x1000;
        constexpr   int UFM_SETUP_UFM_WR_REQ_OFFSET = 12;
        constexpr   int UFM_SETUP_UFM_WR_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_ER_REQ = 0x800;
        constexpr   int UFM_SETUP_UFM_ER_REQ_OFFSET = 11;
        constexpr   int UFM_SETUP_UFM_ER_REQ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_ADDR_WE = 0x200;
        constexpr   int UFM_SETUP_UFM_ADDR_WE_OFFSET = 9;
        constexpr   int UFM_SETUP_UFM_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE UFM_SETUP_UFM_ADDR = 0x1ff;
        constexpr   int UFM_SETUP_UFM_ADDR_OFFSET = 0;
        constexpr   int UFM_SETUP_UFM_ADDR_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_WDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT = 0x3;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_UFM_WDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::UFM_RDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT = 0x4;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::ATTEN
        constexpr  XDB::REG_ADDR_TYPE ATTEN = 0x5;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN7_LE = 0x4000;
        constexpr   int ATTEN_ATEN7_LE_OFFSET = 14;
        constexpr   int ATTEN_ATEN7_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN6_LE = 0x2000;
        constexpr   int ATTEN_ATEN6_LE_OFFSET = 13;
        constexpr   int ATTEN_ATEN6_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN5_LE = 0x1000;
        constexpr   int ATTEN_ATEN5_LE_OFFSET = 12;
        constexpr   int ATTEN_ATEN5_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN4_LE = 0x800;
        constexpr   int ATTEN_ATEN4_LE_OFFSET = 11;
        constexpr   int ATTEN_ATEN4_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN3_LE = 0x400;
        constexpr   int ATTEN_ATEN3_LE_OFFSET = 10;
        constexpr   int ATTEN_ATEN3_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN2_LE = 0x200;
        constexpr   int ATTEN_ATEN2_LE_OFFSET = 9;
        constexpr   int ATTEN_ATEN2_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN1_LE = 0x100;
        constexpr   int ATTEN_ATEN1_LE_OFFSET = 8;
        constexpr   int ATTEN_ATEN1_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_ATEN_DAT_RESET = 0x0;
        // Definitions for RFCOM_RFC::DET_ENA
        constexpr  XDB::REG_ADDR_TYPE DET_ENA = 0x6;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETEN_WE = 0x20;
        constexpr   int DET_ENA_DETEN_WE_OFFSET = 5;
        constexpr   int DET_ENA_DETEN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETECT_5 = 0x10;
        constexpr   int DET_ENA_DETECT_5_OFFSET = 4;
        constexpr   int DET_ENA_DETECT_5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETECT_4 = 0x8;
        constexpr   int DET_ENA_DETECT_4_OFFSET = 3;
        constexpr   int DET_ENA_DETECT_4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETECT_3 = 0x4;
        constexpr   int DET_ENA_DETECT_3_OFFSET = 2;
        constexpr   int DET_ENA_DETECT_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETECT_2 = 0x2;
        constexpr   int DET_ENA_DETECT_2_OFFSET = 1;
        constexpr   int DET_ENA_DETECT_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DET_ENA_DETECT_1 = 0x1;
        constexpr   int DET_ENA_DETECT_1_OFFSET = 0;
        constexpr   int DET_ENA_DETECT_1_RESET = 0x0;
        // Definitions for RFCOM_RFC::PWR_ENA
        constexpr  XDB::REG_ADDR_TYPE PWR_ENA = 0x8;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V_LO_WE = 0x200;
        constexpr   int PWR_ENA_POWER_10V_LO_WE_OFFSET = 9;
        constexpr   int PWR_ENA_POWER_10V_LO_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V_LO = 0x100;
        constexpr   int PWR_ENA_POWER_10V_LO_OFFSET = 8;
        constexpr   int PWR_ENA_POWER_10V_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V_IF_WE = 0x80;
        constexpr   int PWR_ENA_POWER_10V_IF_WE_OFFSET = 7;
        constexpr   int PWR_ENA_POWER_10V_IF_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V_IF = 0x40;
        constexpr   int PWR_ENA_POWER_10V_IF_OFFSET = 6;
        constexpr   int PWR_ENA_POWER_10V_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_4P5V_WE = 0x20;
        constexpr   int PWR_ENA_POWER_4P5V_WE_OFFSET = 5;
        constexpr   int PWR_ENA_POWER_4P5V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_4P5V = 0x10;
        constexpr   int PWR_ENA_POWER_4P5V_OFFSET = 4;
        constexpr   int PWR_ENA_POWER_4P5V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_8V_WE = 0x8;
        constexpr   int PWR_ENA_POWER_8V_WE_OFFSET = 3;
        constexpr   int PWR_ENA_POWER_8V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_8V = 0x4;
        constexpr   int PWR_ENA_POWER_8V_OFFSET = 2;
        constexpr   int PWR_ENA_POWER_8V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V_WE = 0x2;
        constexpr   int PWR_ENA_POWER_10V_WE_OFFSET = 1;
        constexpr   int PWR_ENA_POWER_10V_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PWR_ENA_POWER_10V = 0x1;
        constexpr   int PWR_ENA_POWER_10V_OFFSET = 0;
        constexpr   int PWR_ENA_POWER_10V_RESET = 0x0;
        // Definitions for RFCOM_RFC::ADC_CONF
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
        // Definitions for RFCOM_RFC::ADC_DAT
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
        // Definitions for RFCOM_RFC::INVENTORY
        constexpr  XDB::REG_ADDR_TYPE INVENTORY = 0x1f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_EEROM_SDA_RESET = 0x0;
      // End Module RFCOM
      // Begin Module RFDIST
        // Definitions for RFDIST_RFD::D_IN_MODE
        constexpr  XDB::REG_ADDR_TYPE D_IN_MODE = 0xc;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_U16_WE = 0x80;
        constexpr   int D_IN_MODE_U16_WE_OFFSET = 7;
        constexpr   int D_IN_MODE_U16_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_U16 = 0x40;
        constexpr   int D_IN_MODE_U16_OFFSET = 6;
        constexpr   int D_IN_MODE_U16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_U15_WE = 0x20;
        constexpr   int D_IN_MODE_U15_WE_OFFSET = 5;
        constexpr   int D_IN_MODE_U15_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_U15 = 0x10;
        constexpr   int D_IN_MODE_U15_OFFSET = 4;
        constexpr   int D_IN_MODE_U15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_U12_WE = 0x8;
        constexpr   int D_IN_MODE_U12_WE_OFFSET = 3;
        constexpr   int D_IN_MODE_U12_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_U12 = 0x4;
        constexpr   int D_IN_MODE_U12_OFFSET = 2;
        constexpr   int D_IN_MODE_U12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_U11_WE = 0x2;
        constexpr   int D_IN_MODE_U11_WE_OFFSET = 1;
        constexpr   int D_IN_MODE_U11_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_U11 = 0x1;
        constexpr   int D_IN_MODE_U11_OFFSET = 0;
        constexpr   int D_IN_MODE_U11_RESET = 0x0;
        // Definitions for RFDIST_RFD::D_OUT_MODE1
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE1 = 0xd;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_U29_WE = 0x2000;
        constexpr   int D_OUT_MODE1_U29_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE1_U29_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_U29 = 0x1000;
        constexpr   int D_OUT_MODE1_U29_OFFSET = 12;
        constexpr   int D_OUT_MODE1_U29_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_J1_WE = 0x800;
        constexpr   int D_OUT_MODE1_J1_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE1_J1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_U25 = 0x400;
        constexpr   int D_OUT_MODE1_U25_OFFSET = 10;
        constexpr   int D_OUT_MODE1_U25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_U26 = 0x200;
        constexpr   int D_OUT_MODE1_U26_OFFSET = 9;
        constexpr   int D_OUT_MODE1_U26_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_U28 = 0x100;
        constexpr   int D_OUT_MODE1_U28_OFFSET = 8;
        constexpr   int D_OUT_MODE1_U28_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_U34_WE = 0x20;
        constexpr   int D_OUT_MODE1_U34_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE1_U34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_U34 = 0x10;
        constexpr   int D_OUT_MODE1_U34_OFFSET = 4;
        constexpr   int D_OUT_MODE1_U34_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_J2_WE = 0x8;
        constexpr   int D_OUT_MODE1_J2_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE1_J2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_U30 = 0x4;
        constexpr   int D_OUT_MODE1_U30_OFFSET = 2;
        constexpr   int D_OUT_MODE1_U30_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_U31 = 0x2;
        constexpr   int D_OUT_MODE1_U31_OFFSET = 1;
        constexpr   int D_OUT_MODE1_U31_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_U33 = 0x1;
        constexpr   int D_OUT_MODE1_U33_OFFSET = 0;
        constexpr   int D_OUT_MODE1_U33_RESET = 0x0;
        // Definitions for RFDIST_RFD::D_OUT_MODE2
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE2 = 0xe;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_U39_WE = 0x2000;
        constexpr   int D_OUT_MODE2_U39_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE2_U39_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_U39 = 0x1000;
        constexpr   int D_OUT_MODE2_U39_OFFSET = 12;
        constexpr   int D_OUT_MODE2_U39_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_J3_WE = 0x800;
        constexpr   int D_OUT_MODE2_J3_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE2_J3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_U35 = 0x400;
        constexpr   int D_OUT_MODE2_U35_OFFSET = 10;
        constexpr   int D_OUT_MODE2_U35_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_U36 = 0x200;
        constexpr   int D_OUT_MODE2_U36_OFFSET = 9;
        constexpr   int D_OUT_MODE2_U36_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_U38 = 0x100;
        constexpr   int D_OUT_MODE2_U38_OFFSET = 8;
        constexpr   int D_OUT_MODE2_U38_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_U44_WE = 0x20;
        constexpr   int D_OUT_MODE2_U44_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE2_U44_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_U44 = 0x10;
        constexpr   int D_OUT_MODE2_U44_OFFSET = 4;
        constexpr   int D_OUT_MODE2_U44_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_J4_WE = 0x8;
        constexpr   int D_OUT_MODE2_J4_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE2_J4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_U40 = 0x4;
        constexpr   int D_OUT_MODE2_U40_OFFSET = 2;
        constexpr   int D_OUT_MODE2_U40_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_U41 = 0x2;
        constexpr   int D_OUT_MODE2_U41_OFFSET = 1;
        constexpr   int D_OUT_MODE2_U41_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_U43 = 0x1;
        constexpr   int D_OUT_MODE2_U43_OFFSET = 0;
        constexpr   int D_OUT_MODE2_U43_RESET = 0x0;
      // End Module RFDIST
      // Begin Module RFPORT
        // Definitions for RFPORT_RFP::P_SRC_IN
        constexpr  XDB::REG_ADDR_TYPE P_SRC_IN = 0x10;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_NOISE_ON_WE = 0x200;
        constexpr   int P_SRC_IN_NOISE_ON_WE_OFFSET = 9;
        constexpr   int P_SRC_IN_NOISE_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_NOISE_ON = 0x100;
        constexpr   int P_SRC_IN_NOISE_ON_OFFSET = 8;
        constexpr   int P_SRC_IN_NOISE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_SRCIN1_WE = 0x80;
        constexpr   int P_SRC_IN_SRCIN1_WE_OFFSET = 7;
        constexpr   int P_SRC_IN_SRCIN1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_U1 = 0x40;
        constexpr   int P_SRC_IN_U1_OFFSET = 6;
        constexpr   int P_SRC_IN_U1_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_U8 = 0x20;
        constexpr   int P_SRC_IN_U8_OFFSET = 5;
        constexpr   int P_SRC_IN_U8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_U37 = 0x10;
        constexpr   int P_SRC_IN_U37_OFFSET = 4;
        constexpr   int P_SRC_IN_U37_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_SRCIN0_WE = 0x8;
        constexpr   int P_SRC_IN_SRCIN0_WE_OFFSET = 3;
        constexpr   int P_SRC_IN_SRCIN0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_U14 = 0x4;
        constexpr   int P_SRC_IN_U14_OFFSET = 2;
        constexpr   int P_SRC_IN_U14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_U19 = 0x2;
        constexpr   int P_SRC_IN_U19_OFFSET = 1;
        constexpr   int P_SRC_IN_U19_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_IN_U20 = 0x1;
        constexpr   int P_SRC_IN_U20_OFFSET = 0;
        constexpr   int P_SRC_IN_U20_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_SRC_PORT
        constexpr  XDB::REG_ADDR_TYPE P_SRC_PORT = 0x11;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U25U30U119_WE = 0x800;
        constexpr   int P_SRC_PORT_U25U30U119_WE_OFFSET = 11;
        constexpr   int P_SRC_PORT_U25U30U119_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U25 = 0x400;
        constexpr   int P_SRC_PORT_U25_OFFSET = 10;
        constexpr   int P_SRC_PORT_U25_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U30 = 0x200;
        constexpr   int P_SRC_PORT_U30_OFFSET = 9;
        constexpr   int P_SRC_PORT_U30_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U119 = 0x100;
        constexpr   int P_SRC_PORT_U119_OFFSET = 8;
        constexpr   int P_SRC_PORT_U119_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U26_WE = 0x80;
        constexpr   int P_SRC_PORT_U26_WE_OFFSET = 7;
        constexpr   int P_SRC_PORT_U26_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U26 = 0x40;
        constexpr   int P_SRC_PORT_U26_OFFSET = 6;
        constexpr   int P_SRC_PORT_U26_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U34_WE = 0x20;
        constexpr   int P_SRC_PORT_U34_WE_OFFSET = 5;
        constexpr   int P_SRC_PORT_U34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U34 = 0x10;
        constexpr   int P_SRC_PORT_U34_OFFSET = 4;
        constexpr   int P_SRC_PORT_U34_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U7_WE = 0x8;
        constexpr   int P_SRC_PORT_U7_WE_OFFSET = 3;
        constexpr   int P_SRC_PORT_U7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U7 = 0x4;
        constexpr   int P_SRC_PORT_U7_OFFSET = 2;
        constexpr   int P_SRC_PORT_U7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U31_WE = 0x2;
        constexpr   int P_SRC_PORT_U31_WE_OFFSET = 1;
        constexpr   int P_SRC_PORT_U31_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_SRC_PORT_U31 = 0x1;
        constexpr   int P_SRC_PORT_U31_OFFSET = 0;
        constexpr   int P_SRC_PORT_U31_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_LNA1
        constexpr  XDB::REG_ADDR_TYPE P_LNA1 = 0x12;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_LNA1_3_WE = 0x8000;
        constexpr   int P_LNA1_LNA1_3_WE_OFFSET = 15;
        constexpr   int P_LNA1_LNA1_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U50 = 0x4000;
        constexpr   int P_LNA1_U50_OFFSET = 14;
        constexpr   int P_LNA1_U50_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U52 = 0x2000;
        constexpr   int P_LNA1_U52_OFFSET = 13;
        constexpr   int P_LNA1_U52_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U53 = 0x1000;
        constexpr   int P_LNA1_U53_OFFSET = 12;
        constexpr   int P_LNA1_U53_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_LNA1_2_WE = 0x800;
        constexpr   int P_LNA1_LNA1_2_WE_OFFSET = 11;
        constexpr   int P_LNA1_LNA1_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U45 = 0x400;
        constexpr   int P_LNA1_U45_OFFSET = 10;
        constexpr   int P_LNA1_U45_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U47 = 0x200;
        constexpr   int P_LNA1_U47_OFFSET = 9;
        constexpr   int P_LNA1_U47_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U48 = 0x100;
        constexpr   int P_LNA1_U48_OFFSET = 8;
        constexpr   int P_LNA1_U48_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_LNA1_1_WE = 0x80;
        constexpr   int P_LNA1_LNA1_1_WE_OFFSET = 7;
        constexpr   int P_LNA1_LNA1_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U2 = 0x40;
        constexpr   int P_LNA1_U2_OFFSET = 6;
        constexpr   int P_LNA1_U2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U4 = 0x20;
        constexpr   int P_LNA1_U4_OFFSET = 5;
        constexpr   int P_LNA1_U4_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U67 = 0x10;
        constexpr   int P_LNA1_U67_OFFSET = 4;
        constexpr   int P_LNA1_U67_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_LNA1_0_WE = 0x8;
        constexpr   int P_LNA1_LNA1_0_WE_OFFSET = 3;
        constexpr   int P_LNA1_LNA1_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U40 = 0x4;
        constexpr   int P_LNA1_U40_OFFSET = 2;
        constexpr   int P_LNA1_U40_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U42 = 0x2;
        constexpr   int P_LNA1_U42_OFFSET = 1;
        constexpr   int P_LNA1_U42_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA1_U43 = 0x1;
        constexpr   int P_LNA1_U43_OFFSET = 0;
        constexpr   int P_LNA1_U43_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_LNA2
        constexpr  XDB::REG_ADDR_TYPE P_LNA2 = 0x13;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_U54_WE = 0x20;
        constexpr   int P_LNA2_U54_WE_OFFSET = 5;
        constexpr   int P_LNA2_U54_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_U54 = 0x10;
        constexpr   int P_LNA2_U54_OFFSET = 4;
        constexpr   int P_LNA2_U54_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_U55_WE = 0x8;
        constexpr   int P_LNA2_U55_WE_OFFSET = 3;
        constexpr   int P_LNA2_U55_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_U55 = 0x4;
        constexpr   int P_LNA2_U55_OFFSET = 2;
        constexpr   int P_LNA2_U55_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_U13_WE = 0x2;
        constexpr   int P_LNA2_U13_WE_OFFSET = 1;
        constexpr   int P_LNA2_U13_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_LNA2_U13 = 0x1;
        constexpr   int P_LNA2_U13_OFFSET = 0;
        constexpr   int P_LNA2_U13_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_VECTOR
        constexpr  XDB::REG_ADDR_TYPE P_VECTOR = 0x14;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U49_WE = 0x8000;
        constexpr   int P_VECTOR_U49_WE_OFFSET = 15;
        constexpr   int P_VECTOR_U49_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U49 = 0x4000;
        constexpr   int P_VECTOR_U49_OFFSET = 14;
        constexpr   int P_VECTOR_U49_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U27_WE = 0x2000;
        constexpr   int P_VECTOR_U27_WE_OFFSET = 13;
        constexpr   int P_VECTOR_U27_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U27 = 0x1000;
        constexpr   int P_VECTOR_U27_OFFSET = 12;
        constexpr   int P_VECTOR_U27_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U44_WE = 0x800;
        constexpr   int P_VECTOR_U44_WE_OFFSET = 11;
        constexpr   int P_VECTOR_U44_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U44 = 0x400;
        constexpr   int P_VECTOR_U44_OFFSET = 10;
        constexpr   int P_VECTOR_U44_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U35_WE = 0x200;
        constexpr   int P_VECTOR_U35_WE_OFFSET = 9;
        constexpr   int P_VECTOR_U35_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U35 = 0x100;
        constexpr   int P_VECTOR_U35_OFFSET = 8;
        constexpr   int P_VECTOR_U35_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U29_WE = 0x80;
        constexpr   int P_VECTOR_U29_WE_OFFSET = 7;
        constexpr   int P_VECTOR_U29_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U29 = 0x40;
        constexpr   int P_VECTOR_U29_OFFSET = 6;
        constexpr   int P_VECTOR_U29_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U10_WE = 0x20;
        constexpr   int P_VECTOR_U10_WE_OFFSET = 5;
        constexpr   int P_VECTOR_U10_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U10 = 0x10;
        constexpr   int P_VECTOR_U10_OFFSET = 4;
        constexpr   int P_VECTOR_U10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U39_WE = 0x8;
        constexpr   int P_VECTOR_U39_WE_OFFSET = 3;
        constexpr   int P_VECTOR_U39_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U39 = 0x4;
        constexpr   int P_VECTOR_U39_OFFSET = 2;
        constexpr   int P_VECTOR_U39_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U32_WE = 0x2;
        constexpr   int P_VECTOR_U32_WE_OFFSET = 1;
        constexpr   int P_VECTOR_U32_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_VECTOR_U32 = 0x1;
        constexpr   int P_VECTOR_U32_OFFSET = 0;
        constexpr   int P_VECTOR_U32_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_RF1
        constexpr  XDB::REG_ADDR_TYPE P_RF1 = 0x15;
        constexpr   XDB::REG_MASK_TYPE P_RF1_RF3_WE = 0x2000;
        constexpr   int P_RF1_RF3_WE_OFFSET = 13;
        constexpr   int P_RF1_RF3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_U60 = 0x1000;
        constexpr   int P_RF1_U60_OFFSET = 12;
        constexpr   int P_RF1_U60_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_U63 = 0x800;
        constexpr   int P_RF1_U63_OFFSET = 11;
        constexpr   int P_RF1_U63_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_RF2_WE = 0x400;
        constexpr   int P_RF1_RF2_WE_OFFSET = 10;
        constexpr   int P_RF1_RF2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_U61 = 0x200;
        constexpr   int P_RF1_U61_OFFSET = 9;
        constexpr   int P_RF1_U61_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_U62 = 0x100;
        constexpr   int P_RF1_U62_OFFSET = 8;
        constexpr   int P_RF1_U62_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_RF1_WE = 0x80;
        constexpr   int P_RF1_RF1_WE_OFFSET = 7;
        constexpr   int P_RF1_RF1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_U70 = 0x40;
        constexpr   int P_RF1_U70_OFFSET = 6;
        constexpr   int P_RF1_U70_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_U71 = 0x20;
        constexpr   int P_RF1_U71_OFFSET = 5;
        constexpr   int P_RF1_U71_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_U73 = 0x10;
        constexpr   int P_RF1_U73_OFFSET = 4;
        constexpr   int P_RF1_U73_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_RF0_WE = 0x8;
        constexpr   int P_RF1_RF0_WE_OFFSET = 3;
        constexpr   int P_RF1_RF0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_U56 = 0x4;
        constexpr   int P_RF1_U56_OFFSET = 2;
        constexpr   int P_RF1_U56_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF1_U57 = 0x2;
        constexpr   int P_RF1_U57_OFFSET = 1;
        constexpr   int P_RF1_U57_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_RF1_U59 = 0x1;
        constexpr   int P_RF1_U59_OFFSET = 0;
        constexpr   int P_RF1_U59_RESET = 0x1;
        // Definitions for RFPORT_RFP::P_RF2
        constexpr  XDB::REG_ADDR_TYPE P_RF2 = 0x16;
        constexpr   XDB::REG_MASK_TYPE P_RF2_U120_WE = 0x10;
        constexpr   int P_RF2_U120_WE_OFFSET = 4;
        constexpr   int P_RF2_U120_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_U120 = 0x8;
        constexpr   int P_RF2_U120_OFFSET = 3;
        constexpr   int P_RF2_U120_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_RF2_WE = 0x4;
        constexpr   int P_RF2_RF2_WE_OFFSET = 2;
        constexpr   int P_RF2_RF2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_U100 = 0x2;
        constexpr   int P_RF2_U100_OFFSET = 1;
        constexpr   int P_RF2_U100_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_RF2_U104 = 0x1;
        constexpr   int P_RF2_U104_OFFSET = 0;
        constexpr   int P_RF2_U104_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_IF
        constexpr  XDB::REG_ADDR_TYPE P_IF = 0x17;
        constexpr   XDB::REG_MASK_TYPE P_IF_IF3_WE = 0x8000;
        constexpr   int P_IF_IF3_WE_OFFSET = 15;
        constexpr   int P_IF_IF3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_U90 = 0x4000;
        constexpr   int P_IF_U90_OFFSET = 14;
        constexpr   int P_IF_U90_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_U92 = 0x2000;
        constexpr   int P_IF_U92_OFFSET = 13;
        constexpr   int P_IF_U92_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_IF2_WE = 0x1000;
        constexpr   int P_IF_IF2_WE_OFFSET = 12;
        constexpr   int P_IF_IF2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_U87 = 0x800;
        constexpr   int P_IF_U87_OFFSET = 11;
        constexpr   int P_IF_U87_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_U93 = 0x400;
        constexpr   int P_IF_U93_OFFSET = 10;
        constexpr   int P_IF_U93_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_IF_IF1_WE = 0x200;
        constexpr   int P_IF_IF1_WE_OFFSET = 9;
        constexpr   int P_IF_IF1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_U5 = 0x100;
        constexpr   int P_IF_U5_OFFSET = 8;
        constexpr   int P_IF_U5_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_IF_U88 = 0x80;
        constexpr   int P_IF_U88_OFFSET = 7;
        constexpr   int P_IF_U88_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_U89 = 0x40;
        constexpr   int P_IF_U89_OFFSET = 6;
        constexpr   int P_IF_U89_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_IF_U91 = 0x20;
        constexpr   int P_IF_U91_OFFSET = 5;
        constexpr   int P_IF_U91_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_IF0_WE = 0x10;
        constexpr   int P_IF_IF0_WE_OFFSET = 4;
        constexpr   int P_IF_IF0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_U94_V2 = 0x8;
        constexpr   int P_IF_U94_V2_OFFSET = 3;
        constexpr   int P_IF_U94_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_U94_V1 = 0x4;
        constexpr   int P_IF_U94_V1_OFFSET = 2;
        constexpr   int P_IF_U94_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_U95_V2 = 0x2;
        constexpr   int P_IF_U95_V2_OFFSET = 1;
        constexpr   int P_IF_U95_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_IF_U95_V1 = 0x1;
        constexpr   int P_IF_U95_V1_OFFSET = 0;
        constexpr   int P_IF_U95_V1_RESET = 0x1;
        // Definitions for RFPORT_RFP::P_DIGIPOT0
        constexpr  XDB::REG_ADDR_TYPE P_DIGIPOT0 = 0x18;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT0_DP0_RDACBIT = 0x200;
        constexpr   int P_DIGIPOT0_DP0_RDACBIT_OFFSET = 9;
        constexpr   int P_DIGIPOT0_DP0_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT0_DP0_SHUTDOWN = 0x100;
        constexpr   int P_DIGIPOT0_DP0_SHUTDOWN_OFFSET = 8;
        constexpr   int P_DIGIPOT0_DP0_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT0_DP0_SCALE = 0xff;
        constexpr   int P_DIGIPOT0_DP0_SCALE_OFFSET = 0;
        constexpr   int P_DIGIPOT0_DP0_SCALE_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_DIGIPOT1
        constexpr  XDB::REG_ADDR_TYPE P_DIGIPOT1 = 0x19;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT1_DP1_RDACBIT = 0x200;
        constexpr   int P_DIGIPOT1_DP1_RDACBIT_OFFSET = 9;
        constexpr   int P_DIGIPOT1_DP1_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT1_DP1_SHUTDOWN = 0x100;
        constexpr   int P_DIGIPOT1_DP1_SHUTDOWN_OFFSET = 8;
        constexpr   int P_DIGIPOT1_DP1_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_DIGIPOT1_DP1_SCALE = 0xff;
        constexpr   int P_DIGIPOT1_DP1_SCALE_OFFSET = 0;
        constexpr   int P_DIGIPOT1_DP1_SCALE_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_ANA_MUX
        constexpr  XDB::REG_ADDR_TYPE P_ANA_MUX = 0x1a;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_ANAMUX_C_WE = 0x4000;
        constexpr   int P_ANA_MUX_ANAMUX_C_WE_OFFSET = 14;
        constexpr   int P_ANA_MUX_ANAMUX_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_ANAMUX_EN_C = 0x2000;
        constexpr   int P_ANA_MUX_ANAMUX_EN_C_OFFSET = 13;
        constexpr   int P_ANA_MUX_ANAMUX_EN_C_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_ANAMUX_A_C = 0x1c00;
        constexpr   int P_ANA_MUX_ANAMUX_A_C_OFFSET = 10;
        constexpr   int P_ANA_MUX_ANAMUX_A_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_ANAMUX_B_WE = 0x200;
        constexpr   int P_ANA_MUX_ANAMUX_B_WE_OFFSET = 9;
        constexpr   int P_ANA_MUX_ANAMUX_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_ANAMUX_EN_B = 0x100;
        constexpr   int P_ANA_MUX_ANAMUX_EN_B_OFFSET = 8;
        constexpr   int P_ANA_MUX_ANAMUX_EN_B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE P_ANA_MUX_ANAMUX_A_B = 0xe0;
        constexpr   int P_ANA_MUX_ANAMUX_A_B_OFFSET = 5;
        constexpr   int P_ANA_MUX_ANAMUX_A_B_RESET = 0x0;
        // Definitions for RFPORT_RFP::P_P11P5_SW_CTRL
        constexpr  XDB::REG_ADDR_TYPE P_P11P5_SW_CTRL = 0x1b;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_P11P5_WE = 0x2;
        constexpr   int P_P11P5_SW_CTRL_P11P5_WE_OFFSET = 1;
        constexpr   int P_P11P5_SW_CTRL_P11P5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_P11P5 = 0x1;
        constexpr   int P_P11P5_SW_CTRL_P11P5_OFFSET = 0;
        constexpr   int P_P11P5_SW_CTRL_P11P5_RESET = 0x0;
        // End Module RFPORT
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("RFM");
            // Module RFCOM
            myRegs.add(new XDB::RegisterInfo("ADC_CONF", ADC_CONF, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT", ADC_DAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN", ATTEN, 0, 0x7f7f));
            myRegs.add(new XDB::RegisterInfo("DET_ENA", DET_ENA, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DET_ENA_DETEN_WE), static_cast<unsigned int>(DET_ENA_DETEN_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("INVENTORY", INVENTORY, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PWR_ENA", PWR_ENA, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PWR_ENA_POWER_10V_LO_WE), static_cast<unsigned int>(PWR_ENA_POWER_10V_LO),
                           "WE", static_cast<unsigned int>(PWR_ENA_POWER_10V_IF_WE), static_cast<unsigned int>(PWR_ENA_POWER_10V_IF),
                           "WE", static_cast<unsigned int>(PWR_ENA_POWER_4P5V_WE), static_cast<unsigned int>(PWR_ENA_POWER_4P5V),
                           "WE", static_cast<unsigned int>(PWR_ENA_POWER_8V_WE), static_cast<unsigned int>(PWR_ENA_POWER_8V),
                           "WE", static_cast<unsigned int>(PWR_ENA_POWER_10V_WE), static_cast<unsigned int>(PWR_ENA_POWER_10V), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("REV_RESET", REV_RESET, 0, 0xe000),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(REV_RESET_RESET), static_cast<unsigned int>(REV_RESET_RESET),
                           "WE", static_cast<unsigned int>(REV_RESET_UFMCLK_WE), static_cast<unsigned int>(REV_RESET_UFMCLK), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST", TEST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("UFM_RDAT", UFM_RDAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("UFM_SETUP", UFM_SETUP, 0, 0x3bff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(UFM_SETUP_UFM_RD_REQ), static_cast<unsigned int>(UFM_SETUP_UFM_RD_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_UFM_WR_REQ), static_cast<unsigned int>(UFM_SETUP_UFM_WR_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_UFM_ER_REQ), static_cast<unsigned int>(UFM_SETUP_UFM_ER_REQ),
                           "W", static_cast<unsigned int>(UFM_SETUP_UFM_ADDR_WE), static_cast<unsigned int>(UFM_SETUP_UFM_ADDR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("UFM_WDAT", UFM_WDAT, 0, 0xffff));
            // Module RFDIST
            myRegs.add(new XDB::RegisterInfo("D_IN_MODE", D_IN_MODE, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_IN_MODE_U16_WE), static_cast<unsigned int>(D_IN_MODE_U16),
                           "WE", static_cast<unsigned int>(D_IN_MODE_U15_WE), static_cast<unsigned int>(D_IN_MODE_U15),
                           "WE", static_cast<unsigned int>(D_IN_MODE_U12_WE), static_cast<unsigned int>(D_IN_MODE_U12),
                           "WE", static_cast<unsigned int>(D_IN_MODE_U11_WE), static_cast<unsigned int>(D_IN_MODE_U11), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE1", D_OUT_MODE1, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_U29_WE), static_cast<unsigned int>(D_OUT_MODE1_U29),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_J1_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_U34_WE), static_cast<unsigned int>(D_OUT_MODE1_U34),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_J2_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE2", D_OUT_MODE2, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_U39_WE), static_cast<unsigned int>(D_OUT_MODE2_U39),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_J3_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_U44_WE), static_cast<unsigned int>(D_OUT_MODE2_U44),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_J4_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            // Module RFPORT
            myRegs.add(new XDB::RegisterInfo("P_ANA_MUX", P_ANA_MUX, 0, 0x7fe0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_ANA_MUX_ANAMUX_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(P_ANA_MUX_ANAMUX_B_WE), static_cast<unsigned int>(0x1e0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_DIGIPOT0", P_DIGIPOT0, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("P_DIGIPOT1", P_DIGIPOT1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("P_IF", P_IF, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_IF_IF3_WE), static_cast<unsigned int>(0x6000),
                           "WE", static_cast<unsigned int>(P_IF_IF2_WE), static_cast<unsigned int>(0xc00),
                           "WE", static_cast<unsigned int>(P_IF_IF1_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(P_IF_IF0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_LNA1", P_LNA1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_LNA1_LNA1_3_WE), static_cast<unsigned int>(0x7000),
                           "WE", static_cast<unsigned int>(P_LNA1_LNA1_2_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(P_LNA1_LNA1_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(P_LNA1_LNA1_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_LNA2", P_LNA2, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_LNA2_U54_WE), static_cast<unsigned int>(P_LNA2_U54),
                           "WE", static_cast<unsigned int>(P_LNA2_U55_WE), static_cast<unsigned int>(P_LNA2_U55),
                           "WE", static_cast<unsigned int>(P_LNA2_U13_WE), static_cast<unsigned int>(P_LNA2_U13), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_P11P5_SW_CTRL", P_P11P5_SW_CTRL, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(P_P11P5_SW_CTRL_P11P5_WE), static_cast<unsigned int>(P_P11P5_SW_CTRL_P11P5_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_RF1", P_RF1, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_RF1_RF3_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(P_RF1_RF2_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(P_RF1_RF1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(P_RF1_RF0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_RF2", P_RF2, 0, 0x1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_RF2_U120_WE), static_cast<unsigned int>(P_RF2_U120),
                           "WE", static_cast<unsigned int>(P_RF2_RF2_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_SRC_IN", P_SRC_IN, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SRC_IN_NOISE_ON_WE), static_cast<unsigned int>(P_SRC_IN_NOISE_ON),
                           "WE", static_cast<unsigned int>(P_SRC_IN_SRCIN1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(P_SRC_IN_SRCIN0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_SRC_PORT", P_SRC_PORT, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_SRC_PORT_U25U30U119_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_U26_WE), static_cast<unsigned int>(P_SRC_PORT_U26),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_U34_WE), static_cast<unsigned int>(P_SRC_PORT_U34),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_U7_WE), static_cast<unsigned int>(P_SRC_PORT_U7),
                           "WE", static_cast<unsigned int>(P_SRC_PORT_U31_WE), static_cast<unsigned int>(P_SRC_PORT_U31), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("P_VECTOR", P_VECTOR, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(P_VECTOR_U49_WE), static_cast<unsigned int>(P_VECTOR_U49),
                           "WE", static_cast<unsigned int>(P_VECTOR_U27_WE), static_cast<unsigned int>(P_VECTOR_U27),
                           "WE", static_cast<unsigned int>(P_VECTOR_U44_WE), static_cast<unsigned int>(P_VECTOR_U44),
                           "WE", static_cast<unsigned int>(P_VECTOR_U35_WE), static_cast<unsigned int>(P_VECTOR_U35),
                           "WE", static_cast<unsigned int>(P_VECTOR_U29_WE), static_cast<unsigned int>(P_VECTOR_U29),
                           "WE", static_cast<unsigned int>(P_VECTOR_U10_WE), static_cast<unsigned int>(P_VECTOR_U10),
                           "WE", static_cast<unsigned int>(P_VECTOR_U39_WE), static_cast<unsigned int>(P_VECTOR_U39),
                           "WE", static_cast<unsigned int>(P_VECTOR_U32_WE), static_cast<unsigned int>(P_VECTOR_U32), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End RFM

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        RFM::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace MOD_ANY
  } // namespace PHX_RF32_BRICK
} // namespace LTXC

#endif   // end of file
