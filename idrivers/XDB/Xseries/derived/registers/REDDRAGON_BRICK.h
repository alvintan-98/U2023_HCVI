#if !defined(_REDDRAGON_BRICK_H_)
#define _REDDRAGON_BRICK_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace REDDRAGON_BRICK {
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
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_PMD_U23_SW223_FLT_IN_WE = 0x4000;
        constexpr   int SWITCH0_CTRL_PMD_U23_SW223_FLT_IN_WE_OFFSET = 14;
        constexpr   int SWITCH0_CTRL_PMD_U23_SW223_FLT_IN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_PMD_U23_SW223_V2_FLT_IN = 0x2000;
        constexpr   int SWITCH0_CTRL_PMD_U23_SW223_V2_FLT_IN_OFFSET = 13;
        constexpr   int SWITCH0_CTRL_PMD_U23_SW223_V2_FLT_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_PMD_U23_SW223_V1_FLT_IN = 0x1000;
        constexpr   int SWITCH0_CTRL_PMD_U23_SW223_V1_FLT_IN_OFFSET = 12;
        constexpr   int SWITCH0_CTRL_PMD_U23_SW223_V1_FLT_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_PMC_U20_SW220_FLT_IN_WE = 0x400;
        constexpr   int SWITCH0_CTRL_PMC_U20_SW220_FLT_IN_WE_OFFSET = 10;
        constexpr   int SWITCH0_CTRL_PMC_U20_SW220_FLT_IN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_PMC_U20_SW220_V2_FLT_IN = 0x200;
        constexpr   int SWITCH0_CTRL_PMC_U20_SW220_V2_FLT_IN_OFFSET = 9;
        constexpr   int SWITCH0_CTRL_PMC_U20_SW220_V2_FLT_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_PMC_U20_SW220_V1_FLT_IN = 0x100;
        constexpr   int SWITCH0_CTRL_PMC_U20_SW220_V1_FLT_IN_OFFSET = 8;
        constexpr   int SWITCH0_CTRL_PMC_U20_SW220_V1_FLT_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_PMB_U18_SW218_FLT_IN_WE = 0x40;
        constexpr   int SWITCH0_CTRL_PMB_U18_SW218_FLT_IN_WE_OFFSET = 6;
        constexpr   int SWITCH0_CTRL_PMB_U18_SW218_FLT_IN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_PMB_U18_SW218_V2_FLT_IN = 0x20;
        constexpr   int SWITCH0_CTRL_PMB_U18_SW218_V2_FLT_IN_OFFSET = 5;
        constexpr   int SWITCH0_CTRL_PMB_U18_SW218_V2_FLT_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_PMB_U18_SW218_V1_FLT_IN = 0x10;
        constexpr   int SWITCH0_CTRL_PMB_U18_SW218_V1_FLT_IN_OFFSET = 4;
        constexpr   int SWITCH0_CTRL_PMB_U18_SW218_V1_FLT_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_PMA_U16_SW216_FLT_IN_WE = 0x4;
        constexpr   int SWITCH0_CTRL_PMA_U16_SW216_FLT_IN_WE_OFFSET = 2;
        constexpr   int SWITCH0_CTRL_PMA_U16_SW216_FLT_IN_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_PMA_U16_SW216_V2_FLT_IN = 0x2;
        constexpr   int SWITCH0_CTRL_PMA_U16_SW216_V2_FLT_IN_OFFSET = 1;
        constexpr   int SWITCH0_CTRL_PMA_U16_SW216_V2_FLT_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH0_CTRL_PMA_U16_SW216_V1_FLT_IN = 0x1;
        constexpr   int SWITCH0_CTRL_PMA_U16_SW216_V1_FLT_IN_OFFSET = 0;
        constexpr   int SWITCH0_CTRL_PMA_U16_SW216_V1_FLT_IN_RESET = 0x0;
        // Definitions for MSB_MSB::SWITCH1
        constexpr  XDB::REG_ADDR_TYPE SWITCH1 = 0x31;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_SPDT_U8_SW208_WE = 0x8000;
        constexpr   int SWITCH1_CTRL_SPDT_U8_SW208_WE_OFFSET = 15;
        constexpr   int SWITCH1_CTRL_SPDT_U8_SW208_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_SPDT_U8_SW208 = 0x4000;
        constexpr   int SWITCH1_CTRL_SPDT_U8_SW208_OFFSET = 14;
        constexpr   int SWITCH1_CTRL_SPDT_U8_SW208_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_SPDT_U6_SW206_WE = 0x2000;
        constexpr   int SWITCH1_CTRL_SPDT_U6_SW206_WE_OFFSET = 13;
        constexpr   int SWITCH1_CTRL_SPDT_U6_SW206_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_SPDT_U6_SW206 = 0x1000;
        constexpr   int SWITCH1_CTRL_SPDT_U6_SW206_OFFSET = 12;
        constexpr   int SWITCH1_CTRL_SPDT_U6_SW206_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_SPDT_U4_SW204_WE = 0x800;
        constexpr   int SWITCH1_CTRL_SPDT_U4_SW204_WE_OFFSET = 11;
        constexpr   int SWITCH1_CTRL_SPDT_U4_SW204_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_SPDT_U4_SW204 = 0x400;
        constexpr   int SWITCH1_CTRL_SPDT_U4_SW204_OFFSET = 10;
        constexpr   int SWITCH1_CTRL_SPDT_U4_SW204_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_SPDT_U3_SW203_WE = 0x200;
        constexpr   int SWITCH1_CTRL_SPDT_U3_SW203_WE_OFFSET = 9;
        constexpr   int SWITCH1_CTRL_SPDT_U3_SW203_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_SPDT_U3_SW203 = 0x100;
        constexpr   int SWITCH1_CTRL_SPDT_U3_SW203_OFFSET = 8;
        constexpr   int SWITCH1_CTRL_SPDT_U3_SW203_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_SP4T_U1_SW201_WE = 0x10;
        constexpr   int SWITCH1_CTRL_SP4T_U1_SW201_WE_OFFSET = 4;
        constexpr   int SWITCH1_CTRL_SP4T_U1_SW201_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_SP4T_U1_SW201_V2 = 0x8;
        constexpr   int SWITCH1_CTRL_SP4T_U1_SW201_V2_OFFSET = 3;
        constexpr   int SWITCH1_CTRL_SP4T_U1_SW201_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_SP4T_U1_SW201_V1 = 0x4;
        constexpr   int SWITCH1_CTRL_SP4T_U1_SW201_V1_OFFSET = 2;
        constexpr   int SWITCH1_CTRL_SP4T_U1_SW201_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_SPDT_U2_SW202_WE = 0x2;
        constexpr   int SWITCH1_CTRL_SPDT_U2_SW202_WE_OFFSET = 1;
        constexpr   int SWITCH1_CTRL_SPDT_U2_SW202_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH1_CTRL_SPDT_U2_SW202 = 0x1;
        constexpr   int SWITCH1_CTRL_SPDT_U2_SW202_OFFSET = 0;
        constexpr   int SWITCH1_CTRL_SPDT_U2_SW202_RESET = 0x1;
        // Definitions for MSB_MSB::SWITCH2
        constexpr  XDB::REG_ADDR_TYPE SWITCH2 = 0x32;
        // Definitions for MSB_MSB::SWITCH3
        constexpr  XDB::REG_ADDR_TYPE SWITCH3 = 0x33;
        // Definitions for MSB_MSB::SWITCH4
        constexpr  XDB::REG_ADDR_TYPE SWITCH4 = 0x34;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMD_WE = 0x4000;
        constexpr   int SWITCH4_CTRL_PMD_WE_OFFSET = 14;
        constexpr   int SWITCH4_CTRL_PMD_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMD_U24_SW224_V2_FLT_OUT = 0x2000;
        constexpr   int SWITCH4_CTRL_PMD_U24_SW224_V2_FLT_OUT_OFFSET = 13;
        constexpr   int SWITCH4_CTRL_PMD_U24_SW224_V2_FLT_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMD_U24_SW224_V1_FLT_OUT = 0x1000;
        constexpr   int SWITCH4_CTRL_PMD_U24_SW224_V1_FLT_OUT_OFFSET = 12;
        constexpr   int SWITCH4_CTRL_PMD_U24_SW224_V1_FLT_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMC_WE = 0x400;
        constexpr   int SWITCH4_CTRL_PMC_WE_OFFSET = 10;
        constexpr   int SWITCH4_CTRL_PMC_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMC_U22_SW222_V2_FLT_OUT = 0x200;
        constexpr   int SWITCH4_CTRL_PMC_U22_SW222_V2_FLT_OUT_OFFSET = 9;
        constexpr   int SWITCH4_CTRL_PMC_U22_SW222_V2_FLT_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMC_U22_SW222_V1_FLT_OUT = 0x100;
        constexpr   int SWITCH4_CTRL_PMC_U22_SW222_V1_FLT_OUT_OFFSET = 8;
        constexpr   int SWITCH4_CTRL_PMC_U22_SW222_V1_FLT_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMB_WE = 0x40;
        constexpr   int SWITCH4_CTRL_PMB_WE_OFFSET = 6;
        constexpr   int SWITCH4_CTRL_PMB_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMB_U19_SW219_V2_FLT_OUT = 0x20;
        constexpr   int SWITCH4_CTRL_PMB_U19_SW219_V2_FLT_OUT_OFFSET = 5;
        constexpr   int SWITCH4_CTRL_PMB_U19_SW219_V2_FLT_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMB_U19_SW219_V1_FLT_OUT = 0x10;
        constexpr   int SWITCH4_CTRL_PMB_U19_SW219_V1_FLT_OUT_OFFSET = 4;
        constexpr   int SWITCH4_CTRL_PMB_U19_SW219_V1_FLT_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMA_WE = 0x4;
        constexpr   int SWITCH4_CTRL_PMA_WE_OFFSET = 2;
        constexpr   int SWITCH4_CTRL_PMA_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMA_U17_SW217_V2_FLT_OUT = 0x2;
        constexpr   int SWITCH4_CTRL_PMA_U17_SW217_V2_FLT_OUT_OFFSET = 1;
        constexpr   int SWITCH4_CTRL_PMA_U17_SW217_V2_FLT_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH4_CTRL_PMA_U17_SW217_V1_FLT_OUT = 0x1;
        constexpr   int SWITCH4_CTRL_PMA_U17_SW217_V1_FLT_OUT_OFFSET = 0;
        constexpr   int SWITCH4_CTRL_PMA_U17_SW217_V1_FLT_OUT_RESET = 0x0;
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
        // Definitions for MSB_MSB::DSA_CH_P
        constexpr  XDB::REG_ADDR_TYPE DSA_CH_P = 0x52;
        constexpr   XDB::REG_MASK_TYPE DSA_CH_P_ADR = 0xff;
        constexpr   int DSA_CH_P_ADR_OFFSET = 0;
        constexpr   int DSA_CH_P_ADR_RESET = 0x0;
        // Definitions for MSB_MSB::DSA_CH
        constexpr  XDB::REG_ADDR_TYPE DSA_CH = 0x54;
        constexpr   XDB::REG_MASK_TYPE DSA_CH_DAT = 0x7f;
        constexpr   int DSA_CH_DAT_OFFSET = 0;
        constexpr   int DSA_CH_DAT_RESET = 0x0;
        // Definitions for MSB_MSB::ATTEN
        constexpr  XDB::REG_ADDR_TYPE ATTEN = 0x58;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_LE = 0x2000;
        constexpr   int ATTEN_ATEN_LE_OFFSET = 13;
        constexpr   int ATTEN_ATEN_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_SEL_WE = 0x1000;
        constexpr   int ATTEN_ATEN_SEL_WE_OFFSET = 12;
        constexpr   int ATTEN_ATEN_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_SEL = 0xf00;
        constexpr   int ATTEN_ATEN_SEL_OFFSET = 8;
        constexpr   int ATTEN_ATEN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_DAT_WE = 0x80;
        constexpr   int ATTEN_ATEN_DAT_WE_OFFSET = 7;
        constexpr   int ATTEN_ATEN_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_ATEN_DAT_RESET = 0x0;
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
            myRegs.add(new XDB::RegisterInfo("ATTEN", ATTEN, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ATTEN_ATEN_SEL_WE), static_cast<unsigned int>(ATTEN_ATEN_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_ATEN_DAT_WE), static_cast<unsigned int>(ATTEN_ATEN_DAT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BDID", BDID, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BRD_CSR", BRD_CSR, 0, 0x8001),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(BRD_CSR_MSB_FPGA_RST), static_cast<unsigned int>(BRD_CSR_MSB_FPGA_RST),
                           "W", static_cast<unsigned int>(BRD_CSR_ALL_MOD_RST), static_cast<unsigned int>(BRD_CSR_ALL_MOD_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DSA_CH", DSA_CH, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("DSA_CH_P", DSA_CH_P, 0, 0xff));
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
            myRegs.add(new XDB::RegisterInfo("MOD_BWR_CFG", MOD_BWR_CFG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("SWITCH0", SWITCH0, 0, 0x7777),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH0_CTRL_PMD_U23_SW223_FLT_IN_WE), static_cast<unsigned int>(0x3000),
                           "WE", static_cast<unsigned int>(SWITCH0_CTRL_PMC_U20_SW220_FLT_IN_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(SWITCH0_CTRL_PMB_U18_SW218_FLT_IN_WE), static_cast<unsigned int>(0x30),
                           "WE", static_cast<unsigned int>(SWITCH0_CTRL_PMA_U16_SW216_FLT_IN_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH1", SWITCH1, 0, 0xff1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH1_CTRL_SPDT_U8_SW208_WE), static_cast<unsigned int>(SWITCH1_CTRL_SPDT_U8_SW208),
                           "WE", static_cast<unsigned int>(SWITCH1_CTRL_SPDT_U6_SW206_WE), static_cast<unsigned int>(SWITCH1_CTRL_SPDT_U6_SW206),
                           "WE", static_cast<unsigned int>(SWITCH1_CTRL_SPDT_U4_SW204_WE), static_cast<unsigned int>(SWITCH1_CTRL_SPDT_U4_SW204),
                           "WE", static_cast<unsigned int>(SWITCH1_CTRL_SPDT_U3_SW203_WE), static_cast<unsigned int>(SWITCH1_CTRL_SPDT_U3_SW203),
                           "WE", static_cast<unsigned int>(SWITCH1_CTRL_SP4T_U1_SW201_WE), static_cast<unsigned int>(0xc),
                           "WE", static_cast<unsigned int>(SWITCH1_CTRL_SPDT_U2_SW202_WE), static_cast<unsigned int>(SWITCH1_CTRL_SPDT_U2_SW202), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH2", SWITCH2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SWITCH3", SWITCH3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("SWITCH4", SWITCH4, 0, 0x7777),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH4_CTRL_PMD_WE), static_cast<unsigned int>(0x3000),
                           "WE", static_cast<unsigned int>(SWITCH4_CTRL_PMC_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(SWITCH4_CTRL_PMB_WE), static_cast<unsigned int>(0x30),
                           "WE", static_cast<unsigned int>(SWITCH4_CTRL_PMA_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("TEST", TEST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("TEST_REG2", TEST_REG2, 0, 0xffff));
        }
#endif // INSTALL_REGTABLE
      } // End MSB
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
        constexpr   XDB::REG_MASK_TYPE REV_RESET_BCAST_MODREV = 0x700;
        constexpr   int REV_RESET_BCAST_MODREV_OFFSET = 8;
        constexpr   int REV_RESET_BCAST_MODREV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_BCAST_REV = 0xff;
        constexpr   int REV_RESET_BCAST_REV_OFFSET = 0;
        constexpr   int REV_RESET_BCAST_REV_RESET = 0x0;
        // Definitions for PD_RFC::UFM_SETUP_BCAST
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
        // Definitions for PD_RFC::UFM_WDAT_BCAST
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_BCAST = 0xe3;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_BCAST_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_BCAST_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_BCAST_UFM_WDAT_RESET = 0x0;
        // Definitions for PD_RFC::UFM_RDAT_BCAST
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_BCAST = 0xe4;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_BCAST_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_BCAST_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_BCAST_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for PD_RFC::ATTEN_BCAST
        constexpr  XDB::REG_ADDR_TYPE ATTEN_BCAST = 0xe5;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_ATEN_LE = 0x2000;
        constexpr   int ATTEN_BCAST_ATEN_LE_OFFSET = 13;
        constexpr   int ATTEN_BCAST_ATEN_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_ATEN_SEL_WE = 0x1000;
        constexpr   int ATTEN_BCAST_ATEN_SEL_WE_OFFSET = 12;
        constexpr   int ATTEN_BCAST_ATEN_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_ATEN_SEL = 0xf00;
        constexpr   int ATTEN_BCAST_ATEN_SEL_OFFSET = 8;
        constexpr   int ATTEN_BCAST_ATEN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_ATEN_DAT_WE = 0x80;
        constexpr   int ATTEN_BCAST_ATEN_DAT_WE_OFFSET = 7;
        constexpr   int ATTEN_BCAST_ATEN_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_BCAST_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_BCAST_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_BCAST_ATEN_DAT_RESET = 0x0;
        // Definitions for PD_RFC::DET_ENA_BCAST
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
        // Definitions for PD_RFC::PWR_ENA_BCAST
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
      // End Module PD
      // Begin Module D
        // Definitions for D_RFD::D_IN_MODE_BCAST
        constexpr  XDB::REG_ADDR_TYPE D_IN_MODE_BCAST = 0xec;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_BCAST_SW116_WE = 0x80;
        constexpr   int D_IN_MODE_BCAST_SW116_WE_OFFSET = 7;
        constexpr   int D_IN_MODE_BCAST_SW116_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_BCAST_SW116 = 0x40;
        constexpr   int D_IN_MODE_BCAST_SW116_OFFSET = 6;
        constexpr   int D_IN_MODE_BCAST_SW116_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_BCAST_SW115_WE = 0x20;
        constexpr   int D_IN_MODE_BCAST_SW115_WE_OFFSET = 5;
        constexpr   int D_IN_MODE_BCAST_SW115_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_BCAST_SW115 = 0x10;
        constexpr   int D_IN_MODE_BCAST_SW115_OFFSET = 4;
        constexpr   int D_IN_MODE_BCAST_SW115_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_BCAST_SW112_WE = 0x8;
        constexpr   int D_IN_MODE_BCAST_SW112_WE_OFFSET = 3;
        constexpr   int D_IN_MODE_BCAST_SW112_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_BCAST_SW112 = 0x4;
        constexpr   int D_IN_MODE_BCAST_SW112_OFFSET = 2;
        constexpr   int D_IN_MODE_BCAST_SW112_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_BCAST_SW111_WE = 0x2;
        constexpr   int D_IN_MODE_BCAST_SW111_WE_OFFSET = 1;
        constexpr   int D_IN_MODE_BCAST_SW111_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_BCAST_SW111 = 0x1;
        constexpr   int D_IN_MODE_BCAST_SW111_OFFSET = 0;
        constexpr   int D_IN_MODE_BCAST_SW111_RESET = 0x0;
        // Definitions for D_RFD::D_OUT_MODE1_BCAST
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE1_BCAST = 0xed;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_SW129_WE = 0x2000;
        constexpr   int D_OUT_MODE1_BCAST_SW129_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE1_BCAST_SW129_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_SW129 = 0x1000;
        constexpr   int D_OUT_MODE1_BCAST_SW129_OFFSET = 12;
        constexpr   int D_OUT_MODE1_BCAST_SW129_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_J1_WE = 0x800;
        constexpr   int D_OUT_MODE1_BCAST_J1_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE1_BCAST_J1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_SW125 = 0x400;
        constexpr   int D_OUT_MODE1_BCAST_SW125_OFFSET = 10;
        constexpr   int D_OUT_MODE1_BCAST_SW125_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_SW126 = 0x200;
        constexpr   int D_OUT_MODE1_BCAST_SW126_OFFSET = 9;
        constexpr   int D_OUT_MODE1_BCAST_SW126_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_SW128 = 0x100;
        constexpr   int D_OUT_MODE1_BCAST_SW128_OFFSET = 8;
        constexpr   int D_OUT_MODE1_BCAST_SW128_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_SW134_WE = 0x20;
        constexpr   int D_OUT_MODE1_BCAST_SW134_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE1_BCAST_SW134_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_SW134 = 0x10;
        constexpr   int D_OUT_MODE1_BCAST_SW134_OFFSET = 4;
        constexpr   int D_OUT_MODE1_BCAST_SW134_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_J2_WE = 0x8;
        constexpr   int D_OUT_MODE1_BCAST_J2_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE1_BCAST_J2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_SW130 = 0x4;
        constexpr   int D_OUT_MODE1_BCAST_SW130_OFFSET = 2;
        constexpr   int D_OUT_MODE1_BCAST_SW130_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_SW131 = 0x2;
        constexpr   int D_OUT_MODE1_BCAST_SW131_OFFSET = 1;
        constexpr   int D_OUT_MODE1_BCAST_SW131_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_BCAST_SW133 = 0x1;
        constexpr   int D_OUT_MODE1_BCAST_SW133_OFFSET = 0;
        constexpr   int D_OUT_MODE1_BCAST_SW133_RESET = 0x0;
        // Definitions for D_RFD::D_OUT_MODE2_BCAST
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE2_BCAST = 0xee;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_SW139_WE = 0x2000;
        constexpr   int D_OUT_MODE2_BCAST_SW139_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE2_BCAST_SW139_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_SW139 = 0x1000;
        constexpr   int D_OUT_MODE2_BCAST_SW139_OFFSET = 12;
        constexpr   int D_OUT_MODE2_BCAST_SW139_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_J3_WE = 0x800;
        constexpr   int D_OUT_MODE2_BCAST_J3_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE2_BCAST_J3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_SW135 = 0x400;
        constexpr   int D_OUT_MODE2_BCAST_SW135_OFFSET = 10;
        constexpr   int D_OUT_MODE2_BCAST_SW135_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_SW136 = 0x200;
        constexpr   int D_OUT_MODE2_BCAST_SW136_OFFSET = 9;
        constexpr   int D_OUT_MODE2_BCAST_SW136_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_SW138 = 0x100;
        constexpr   int D_OUT_MODE2_BCAST_SW138_OFFSET = 8;
        constexpr   int D_OUT_MODE2_BCAST_SW138_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_SW144_WE = 0x20;
        constexpr   int D_OUT_MODE2_BCAST_SW144_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE2_BCAST_SW144_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_SW144 = 0x10;
        constexpr   int D_OUT_MODE2_BCAST_SW144_OFFSET = 4;
        constexpr   int D_OUT_MODE2_BCAST_SW144_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_J4_WE = 0x8;
        constexpr   int D_OUT_MODE2_BCAST_J4_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE2_BCAST_J4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_SW140 = 0x4;
        constexpr   int D_OUT_MODE2_BCAST_SW140_OFFSET = 2;
        constexpr   int D_OUT_MODE2_BCAST_SW140_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_SW141 = 0x2;
        constexpr   int D_OUT_MODE2_BCAST_SW141_OFFSET = 1;
        constexpr   int D_OUT_MODE2_BCAST_SW141_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_BCAST_SW143 = 0x1;
        constexpr   int D_OUT_MODE2_BCAST_SW143_OFFSET = 0;
        constexpr   int D_OUT_MODE2_BCAST_SW143_RESET = 0x0;
      // End Module D
      // Begin Module P
        // Definitions for P_RFP::SWITCH_A_BCAST
        constexpr  XDB::REG_ADDR_TYPE SWITCH_A_BCAST = 0xf0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_BCAST_NOISE_ON_WE = 0x200;
        constexpr   int SWITCH_A_BCAST_NOISE_ON_WE_OFFSET = 9;
        constexpr   int SWITCH_A_BCAST_NOISE_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_BCAST_NOISE_ON = 0x100;
        constexpr   int SWITCH_A_BCAST_NOISE_ON_OFFSET = 8;
        constexpr   int SWITCH_A_BCAST_NOISE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_BCAST_SWA_1_WE = 0x80;
        constexpr   int SWITCH_A_BCAST_SWA_1_WE_OFFSET = 7;
        constexpr   int SWITCH_A_BCAST_SWA_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_BCAST_SW01 = 0x40;
        constexpr   int SWITCH_A_BCAST_SW01_OFFSET = 6;
        constexpr   int SWITCH_A_BCAST_SW01_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_BCAST_SW15 = 0x20;
        constexpr   int SWITCH_A_BCAST_SW15_OFFSET = 5;
        constexpr   int SWITCH_A_BCAST_SW15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_BCAST_SW16 = 0x10;
        constexpr   int SWITCH_A_BCAST_SW16_OFFSET = 4;
        constexpr   int SWITCH_A_BCAST_SW16_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_BCAST_SWA_0_WE = 0x8;
        constexpr   int SWITCH_A_BCAST_SWA_0_WE_OFFSET = 3;
        constexpr   int SWITCH_A_BCAST_SWA_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_BCAST_SW10 = 0x4;
        constexpr   int SWITCH_A_BCAST_SW10_OFFSET = 2;
        constexpr   int SWITCH_A_BCAST_SW10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_BCAST_SW17 = 0x2;
        constexpr   int SWITCH_A_BCAST_SW17_OFFSET = 1;
        constexpr   int SWITCH_A_BCAST_SW17_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_BCAST_SW18 = 0x1;
        constexpr   int SWITCH_A_BCAST_SW18_OFFSET = 0;
        constexpr   int SWITCH_A_BCAST_SW18_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_B_BCAST
        constexpr  XDB::REG_ADDR_TYPE SWITCH_B_BCAST = 0xf1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_GRP_WE = 0x800;
        constexpr   int SWITCH_B_BCAST_GRP_WE_OFFSET = 11;
        constexpr   int SWITCH_B_BCAST_GRP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW11 = 0x400;
        constexpr   int SWITCH_B_BCAST_SW11_OFFSET = 10;
        constexpr   int SWITCH_B_BCAST_SW11_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW12 = 0x200;
        constexpr   int SWITCH_B_BCAST_SW12_OFFSET = 9;
        constexpr   int SWITCH_B_BCAST_SW12_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW19 = 0x100;
        constexpr   int SWITCH_B_BCAST_SW19_OFFSET = 8;
        constexpr   int SWITCH_B_BCAST_SW19_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW09_WE = 0x80;
        constexpr   int SWITCH_B_BCAST_SW09_WE_OFFSET = 7;
        constexpr   int SWITCH_B_BCAST_SW09_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW09 = 0x40;
        constexpr   int SWITCH_B_BCAST_SW09_OFFSET = 6;
        constexpr   int SWITCH_B_BCAST_SW09_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW02_WE = 0x20;
        constexpr   int SWITCH_B_BCAST_SW02_WE_OFFSET = 5;
        constexpr   int SWITCH_B_BCAST_SW02_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW02 = 0x10;
        constexpr   int SWITCH_B_BCAST_SW02_OFFSET = 4;
        constexpr   int SWITCH_B_BCAST_SW02_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW08_WE = 0x8;
        constexpr   int SWITCH_B_BCAST_SW08_WE_OFFSET = 3;
        constexpr   int SWITCH_B_BCAST_SW08_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW08 = 0x4;
        constexpr   int SWITCH_B_BCAST_SW08_OFFSET = 2;
        constexpr   int SWITCH_B_BCAST_SW08_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW04_WE = 0x2;
        constexpr   int SWITCH_B_BCAST_SW04_WE_OFFSET = 1;
        constexpr   int SWITCH_B_BCAST_SW04_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_BCAST_SW04 = 0x1;
        constexpr   int SWITCH_B_BCAST_SW04_OFFSET = 0;
        constexpr   int SWITCH_B_BCAST_SW04_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_C_BCAST
        constexpr  XDB::REG_ADDR_TYPE SWITCH_C_BCAST = 0xf2;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SWC_3_WE = 0x8000;
        constexpr   int SWITCH_C_BCAST_SWC_3_WE_OFFSET = 15;
        constexpr   int SWITCH_C_BCAST_SWC_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW20 = 0x4000;
        constexpr   int SWITCH_C_BCAST_SW20_OFFSET = 14;
        constexpr   int SWITCH_C_BCAST_SW20_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW21 = 0x2000;
        constexpr   int SWITCH_C_BCAST_SW21_OFFSET = 13;
        constexpr   int SWITCH_C_BCAST_SW21_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW22 = 0x1000;
        constexpr   int SWITCH_C_BCAST_SW22_OFFSET = 12;
        constexpr   int SWITCH_C_BCAST_SW22_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SWC_2_WE = 0x800;
        constexpr   int SWITCH_C_BCAST_SWC_2_WE_OFFSET = 11;
        constexpr   int SWITCH_C_BCAST_SWC_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW23 = 0x400;
        constexpr   int SWITCH_C_BCAST_SW23_OFFSET = 10;
        constexpr   int SWITCH_C_BCAST_SW23_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW24 = 0x200;
        constexpr   int SWITCH_C_BCAST_SW24_OFFSET = 9;
        constexpr   int SWITCH_C_BCAST_SW24_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW25 = 0x100;
        constexpr   int SWITCH_C_BCAST_SW25_OFFSET = 8;
        constexpr   int SWITCH_C_BCAST_SW25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SWC_1_WE = 0x80;
        constexpr   int SWITCH_C_BCAST_SWC_1_WE_OFFSET = 7;
        constexpr   int SWITCH_C_BCAST_SWC_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW26 = 0x40;
        constexpr   int SWITCH_C_BCAST_SW26_OFFSET = 6;
        constexpr   int SWITCH_C_BCAST_SW26_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW27 = 0x20;
        constexpr   int SWITCH_C_BCAST_SW27_OFFSET = 5;
        constexpr   int SWITCH_C_BCAST_SW27_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW28 = 0x10;
        constexpr   int SWITCH_C_BCAST_SW28_OFFSET = 4;
        constexpr   int SWITCH_C_BCAST_SW28_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SWC_0_WE = 0x8;
        constexpr   int SWITCH_C_BCAST_SWC_0_WE_OFFSET = 3;
        constexpr   int SWITCH_C_BCAST_SWC_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW29 = 0x4;
        constexpr   int SWITCH_C_BCAST_SW29_OFFSET = 2;
        constexpr   int SWITCH_C_BCAST_SW29_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW30 = 0x2;
        constexpr   int SWITCH_C_BCAST_SW30_OFFSET = 1;
        constexpr   int SWITCH_C_BCAST_SW30_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_BCAST_SW31 = 0x1;
        constexpr   int SWITCH_C_BCAST_SW31_OFFSET = 0;
        constexpr   int SWITCH_C_BCAST_SW31_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_D_BCAST
        constexpr  XDB::REG_ADDR_TYPE SWITCH_D_BCAST = 0xf3;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_BCAST_SW32_WE = 0x20;
        constexpr   int SWITCH_D_BCAST_SW32_WE_OFFSET = 5;
        constexpr   int SWITCH_D_BCAST_SW32_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_BCAST_SW32 = 0x10;
        constexpr   int SWITCH_D_BCAST_SW32_OFFSET = 4;
        constexpr   int SWITCH_D_BCAST_SW32_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_BCAST_SW33_WE = 0x8;
        constexpr   int SWITCH_D_BCAST_SW33_WE_OFFSET = 3;
        constexpr   int SWITCH_D_BCAST_SW33_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_BCAST_SW33 = 0x4;
        constexpr   int SWITCH_D_BCAST_SW33_OFFSET = 2;
        constexpr   int SWITCH_D_BCAST_SW33_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_BCAST_SW34_WE = 0x2;
        constexpr   int SWITCH_D_BCAST_SW34_WE_OFFSET = 1;
        constexpr   int SWITCH_D_BCAST_SW34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_BCAST_SW34 = 0x1;
        constexpr   int SWITCH_D_BCAST_SW34_OFFSET = 0;
        constexpr   int SWITCH_D_BCAST_SW34_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_E_BCAST
        constexpr  XDB::REG_ADDR_TYPE SWITCH_E_BCAST = 0xf4;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW35_WE = 0x8000;
        constexpr   int SWITCH_E_BCAST_SW35_WE_OFFSET = 15;
        constexpr   int SWITCH_E_BCAST_SW35_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW35 = 0x4000;
        constexpr   int SWITCH_E_BCAST_SW35_OFFSET = 14;
        constexpr   int SWITCH_E_BCAST_SW35_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW36_WE = 0x2000;
        constexpr   int SWITCH_E_BCAST_SW36_WE_OFFSET = 13;
        constexpr   int SWITCH_E_BCAST_SW36_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW36 = 0x1000;
        constexpr   int SWITCH_E_BCAST_SW36_OFFSET = 12;
        constexpr   int SWITCH_E_BCAST_SW36_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW37_WE = 0x800;
        constexpr   int SWITCH_E_BCAST_SW37_WE_OFFSET = 11;
        constexpr   int SWITCH_E_BCAST_SW37_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW37 = 0x400;
        constexpr   int SWITCH_E_BCAST_SW37_OFFSET = 10;
        constexpr   int SWITCH_E_BCAST_SW37_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW38_WE = 0x200;
        constexpr   int SWITCH_E_BCAST_SW38_WE_OFFSET = 9;
        constexpr   int SWITCH_E_BCAST_SW38_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW38 = 0x100;
        constexpr   int SWITCH_E_BCAST_SW38_OFFSET = 8;
        constexpr   int SWITCH_E_BCAST_SW38_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW07_WE = 0x80;
        constexpr   int SWITCH_E_BCAST_SW07_WE_OFFSET = 7;
        constexpr   int SWITCH_E_BCAST_SW07_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW07 = 0x40;
        constexpr   int SWITCH_E_BCAST_SW07_OFFSET = 6;
        constexpr   int SWITCH_E_BCAST_SW07_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW06_WE = 0x20;
        constexpr   int SWITCH_E_BCAST_SW06_WE_OFFSET = 5;
        constexpr   int SWITCH_E_BCAST_SW06_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW06 = 0x10;
        constexpr   int SWITCH_E_BCAST_SW06_OFFSET = 4;
        constexpr   int SWITCH_E_BCAST_SW06_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW05_WE = 0x8;
        constexpr   int SWITCH_E_BCAST_SW05_WE_OFFSET = 3;
        constexpr   int SWITCH_E_BCAST_SW05_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW05 = 0x4;
        constexpr   int SWITCH_E_BCAST_SW05_OFFSET = 2;
        constexpr   int SWITCH_E_BCAST_SW05_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW03_WE = 0x2;
        constexpr   int SWITCH_E_BCAST_SW03_WE_OFFSET = 1;
        constexpr   int SWITCH_E_BCAST_SW03_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_BCAST_SW03 = 0x1;
        constexpr   int SWITCH_E_BCAST_SW03_OFFSET = 0;
        constexpr   int SWITCH_E_BCAST_SW03_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_F_BCAST
        constexpr  XDB::REG_ADDR_TYPE SWITCH_F_BCAST = 0xf5;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SWF_3_WE = 0x2000;
        constexpr   int SWITCH_F_BCAST_SWF_3_WE_OFFSET = 13;
        constexpr   int SWITCH_F_BCAST_SWF_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SW39_V1 = 0x1000;
        constexpr   int SWITCH_F_BCAST_SW39_V1_OFFSET = 12;
        constexpr   int SWITCH_F_BCAST_SW39_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SW40_V1 = 0x800;
        constexpr   int SWITCH_F_BCAST_SW40_V1_OFFSET = 11;
        constexpr   int SWITCH_F_BCAST_SW40_V1_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SWF_2_WE = 0x400;
        constexpr   int SWITCH_F_BCAST_SWF_2_WE_OFFSET = 10;
        constexpr   int SWITCH_F_BCAST_SWF_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SW39_V2 = 0x200;
        constexpr   int SWITCH_F_BCAST_SW39_V2_OFFSET = 9;
        constexpr   int SWITCH_F_BCAST_SW39_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SW40_V2 = 0x100;
        constexpr   int SWITCH_F_BCAST_SW40_V2_OFFSET = 8;
        constexpr   int SWITCH_F_BCAST_SW40_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SWF_1_WE = 0x80;
        constexpr   int SWITCH_F_BCAST_SWF_1_WE_OFFSET = 7;
        constexpr   int SWITCH_F_BCAST_SWF_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SW43 = 0x40;
        constexpr   int SWITCH_F_BCAST_SW43_OFFSET = 6;
        constexpr   int SWITCH_F_BCAST_SW43_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SW44 = 0x20;
        constexpr   int SWITCH_F_BCAST_SW44_OFFSET = 5;
        constexpr   int SWITCH_F_BCAST_SW44_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SW45 = 0x10;
        constexpr   int SWITCH_F_BCAST_SW45_OFFSET = 4;
        constexpr   int SWITCH_F_BCAST_SW45_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SWF_0_WE = 0x8;
        constexpr   int SWITCH_F_BCAST_SWF_0_WE_OFFSET = 3;
        constexpr   int SWITCH_F_BCAST_SWF_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SW46 = 0x4;
        constexpr   int SWITCH_F_BCAST_SW46_OFFSET = 2;
        constexpr   int SWITCH_F_BCAST_SW46_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SW47 = 0x2;
        constexpr   int SWITCH_F_BCAST_SW47_OFFSET = 1;
        constexpr   int SWITCH_F_BCAST_SW47_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_BCAST_SW48 = 0x1;
        constexpr   int SWITCH_F_BCAST_SW48_OFFSET = 0;
        constexpr   int SWITCH_F_BCAST_SW48_RESET = 0x1;
        // Definitions for P_RFP::SWITCH_G_BCAST
        constexpr  XDB::REG_ADDR_TYPE SWITCH_G_BCAST = 0xf6;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_BCAST_SW49_WE = 0x10;
        constexpr   int SWITCH_G_BCAST_SW49_WE_OFFSET = 4;
        constexpr   int SWITCH_G_BCAST_SW49_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_BCAST_SW49 = 0x8;
        constexpr   int SWITCH_G_BCAST_SW49_OFFSET = 3;
        constexpr   int SWITCH_G_BCAST_SW49_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_BCAST_SWF_2_WE = 0x4;
        constexpr   int SWITCH_G_BCAST_SWF_2_WE_OFFSET = 2;
        constexpr   int SWITCH_G_BCAST_SWF_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_BCAST_SW50 = 0x2;
        constexpr   int SWITCH_G_BCAST_SW50_OFFSET = 1;
        constexpr   int SWITCH_G_BCAST_SW50_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_BCAST_SW51 = 0x1;
        constexpr   int SWITCH_G_BCAST_SW51_OFFSET = 0;
        constexpr   int SWITCH_G_BCAST_SW51_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_H_BCAST
        constexpr  XDB::REG_ADDR_TYPE SWITCH_H_BCAST = 0xf7;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_BCAST_SWH_3_WE = 0x8000;
        constexpr   int SWITCH_H_BCAST_SWH_3_WE_OFFSET = 15;
        constexpr   int SWITCH_H_BCAST_SWH_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_BCAST_SW56_V3 = 0x4000;
        constexpr   int SWITCH_H_BCAST_SW56_V3_OFFSET = 14;
        constexpr   int SWITCH_H_BCAST_SW56_V3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_BCAST_SW58_V3 = 0x2000;
        constexpr   int SWITCH_H_BCAST_SW58_V3_OFFSET = 13;
        constexpr   int SWITCH_H_BCAST_SW58_V3_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_BCAST_SWH_2_WE = 0x1000;
        constexpr   int SWITCH_H_BCAST_SWH_2_WE_OFFSET = 12;
        constexpr   int SWITCH_H_BCAST_SWH_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_BCAST_SW13_V3 = 0x800;
        constexpr   int SWITCH_H_BCAST_SW13_V3_OFFSET = 11;
        constexpr   int SWITCH_H_BCAST_SW13_V3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_BCAST_SW14_V3 = 0x400;
        constexpr   int SWITCH_H_BCAST_SW14_V3_OFFSET = 10;
        constexpr   int SWITCH_H_BCAST_SW14_V3_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_BCAST_SWH_1_WE = 0x200;
        constexpr   int SWITCH_H_BCAST_SWH_1_WE_OFFSET = 9;
        constexpr   int SWITCH_H_BCAST_SWH_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_BCAST_SW58_V1 = 0x100;
        constexpr   int SWITCH_H_BCAST_SW58_V1_OFFSET = 8;
        constexpr   int SWITCH_H_BCAST_SW58_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_BCAST_SW56_V1 = 0x80;
        constexpr   int SWITCH_H_BCAST_SW56_V1_OFFSET = 7;
        constexpr   int SWITCH_H_BCAST_SW56_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_BCAST_SW56_V2 = 0x40;
        constexpr   int SWITCH_H_BCAST_SW56_V2_OFFSET = 6;
        constexpr   int SWITCH_H_BCAST_SW56_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_BCAST_SW58_V2 = 0x20;
        constexpr   int SWITCH_H_BCAST_SW58_V2_OFFSET = 5;
        constexpr   int SWITCH_H_BCAST_SW58_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_BCAST_SWH_0_WE = 0x10;
        constexpr   int SWITCH_H_BCAST_SWH_0_WE_OFFSET = 4;
        constexpr   int SWITCH_H_BCAST_SWH_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_BCAST_SW13_V2 = 0x8;
        constexpr   int SWITCH_H_BCAST_SW13_V2_OFFSET = 3;
        constexpr   int SWITCH_H_BCAST_SW13_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_BCAST_SW13_V1 = 0x4;
        constexpr   int SWITCH_H_BCAST_SW13_V1_OFFSET = 2;
        constexpr   int SWITCH_H_BCAST_SW13_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_BCAST_SW14_V2 = 0x2;
        constexpr   int SWITCH_H_BCAST_SW14_V2_OFFSET = 1;
        constexpr   int SWITCH_H_BCAST_SW14_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_BCAST_SW14_V1 = 0x1;
        constexpr   int SWITCH_H_BCAST_SW14_V1_OFFSET = 0;
        constexpr   int SWITCH_H_BCAST_SW14_V1_RESET = 0x1;
        // Definitions for P_RFP::DIGIPOT0_BCAST
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT0_BCAST = 0xf8;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_BCAST_DP0_RDACBIT = 0x200;
        constexpr   int DIGIPOT0_BCAST_DP0_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT0_BCAST_DP0_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_BCAST_DP0_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT0_BCAST_DP0_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT0_BCAST_DP0_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_BCAST_DP0_SCALE = 0xff;
        constexpr   int DIGIPOT0_BCAST_DP0_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT0_BCAST_DP0_SCALE_RESET = 0x0;
        // Definitions for P_RFP::DIGIPOT1_BCAST
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT1_BCAST = 0xf9;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_BCAST_DP1_RDACBIT = 0x200;
        constexpr   int DIGIPOT1_BCAST_DP1_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT1_BCAST_DP1_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_BCAST_DP1_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT1_BCAST_DP1_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT1_BCAST_DP1_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_BCAST_DP1_SCALE = 0xff;
        constexpr   int DIGIPOT1_BCAST_DP1_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT1_BCAST_DP1_SCALE_RESET = 0x0;
        // Definitions for P_RFP::ANA_MUX_BCAST
        constexpr  XDB::REG_ADDR_TYPE ANA_MUX_BCAST = 0xfa;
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
        // Definitions for P_RFP::P_P11P5_SW_CTRL_BCAST
        constexpr  XDB::REG_ADDR_TYPE P_P11P5_SW_CTRL_BCAST = 0xfb;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_BCAST_P11P5_WE = 0x2;
        constexpr   int P_P11P5_SW_CTRL_BCAST_P11P5_WE_OFFSET = 1;
        constexpr   int P_P11P5_SW_CTRL_BCAST_P11P5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_BCAST_P11P5 = 0x1;
        constexpr   int P_P11P5_SW_CTRL_BCAST_P11P5_OFFSET = 0;
        constexpr   int P_P11P5_SW_CTRL_BCAST_P11P5_RESET = 0x0;
      // End Module P
      // Begin Module PD
        // Definitions for PD_RFC::TEST_0
        constexpr  XDB::REG_ADDR_TYPE TEST_0 = 0x100;
        constexpr   XDB::REG_MASK_TYPE TEST_0_TEST = 0xffff;
        constexpr   int TEST_0_TEST_OFFSET = 0;
        constexpr   int TEST_0_TEST_RESET = 0x0;
        // Definitions for PD_RFC::REV_RESET_0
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
        constexpr   XDB::REG_MASK_TYPE REV_RESET_0_MODREV = 0x700;
        constexpr   int REV_RESET_0_MODREV_OFFSET = 8;
        constexpr   int REV_RESET_0_MODREV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_0_REV = 0xff;
        constexpr   int REV_RESET_0_REV_OFFSET = 0;
        constexpr   int REV_RESET_0_REV_RESET = 0x0;
        // Definitions for PD_RFC::UFM_SETUP_0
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
        // Definitions for PD_RFC::UFM_WDAT_0
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_0 = 0x103;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_0_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_0_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_0_UFM_WDAT_RESET = 0x0;
        // Definitions for PD_RFC::UFM_RDAT_0
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_0 = 0x104;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_0_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_0_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_0_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for PD_RFC::ATTEN_0
        constexpr  XDB::REG_ADDR_TYPE ATTEN_0 = 0x105;
        constexpr   XDB::REG_MASK_TYPE ATTEN_0_ATEN_LE = 0x2000;
        constexpr   int ATTEN_0_ATEN_LE_OFFSET = 13;
        constexpr   int ATTEN_0_ATEN_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_0_ATEN_SEL_WE = 0x1000;
        constexpr   int ATTEN_0_ATEN_SEL_WE_OFFSET = 12;
        constexpr   int ATTEN_0_ATEN_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_0_ATEN_SEL = 0xf00;
        constexpr   int ATTEN_0_ATEN_SEL_OFFSET = 8;
        constexpr   int ATTEN_0_ATEN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_0_ATEN_DAT_WE = 0x80;
        constexpr   int ATTEN_0_ATEN_DAT_WE_OFFSET = 7;
        constexpr   int ATTEN_0_ATEN_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_0_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_0_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_0_ATEN_DAT_RESET = 0x0;
        // Definitions for PD_RFC::DET_ENA_0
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
        // Definitions for PD_RFC::PWR_ENA_0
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
        // Definitions for PD_RFC::ADC_CONF_0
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
        // Definitions for PD_RFC::ADC_DAT_0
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
        // Definitions for PD_RFC::INVENTORY_0
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_0 = 0x11f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_0_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_0_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_0_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_0_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_0_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_0_EEROM_SDA_RESET = 0x0;
      // End Module PD
      // Begin Module D
        // Definitions for D_RFD::D_IN_MODE_0
        constexpr  XDB::REG_ADDR_TYPE D_IN_MODE_0 = 0x10c;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_0_SW116_WE = 0x80;
        constexpr   int D_IN_MODE_0_SW116_WE_OFFSET = 7;
        constexpr   int D_IN_MODE_0_SW116_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_0_SW116 = 0x40;
        constexpr   int D_IN_MODE_0_SW116_OFFSET = 6;
        constexpr   int D_IN_MODE_0_SW116_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_0_SW115_WE = 0x20;
        constexpr   int D_IN_MODE_0_SW115_WE_OFFSET = 5;
        constexpr   int D_IN_MODE_0_SW115_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_0_SW115 = 0x10;
        constexpr   int D_IN_MODE_0_SW115_OFFSET = 4;
        constexpr   int D_IN_MODE_0_SW115_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_0_SW112_WE = 0x8;
        constexpr   int D_IN_MODE_0_SW112_WE_OFFSET = 3;
        constexpr   int D_IN_MODE_0_SW112_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_0_SW112 = 0x4;
        constexpr   int D_IN_MODE_0_SW112_OFFSET = 2;
        constexpr   int D_IN_MODE_0_SW112_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_0_SW111_WE = 0x2;
        constexpr   int D_IN_MODE_0_SW111_WE_OFFSET = 1;
        constexpr   int D_IN_MODE_0_SW111_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_0_SW111 = 0x1;
        constexpr   int D_IN_MODE_0_SW111_OFFSET = 0;
        constexpr   int D_IN_MODE_0_SW111_RESET = 0x0;
        // Definitions for D_RFD::D_OUT_MODE1_0
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE1_0 = 0x10d;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_SW129_WE = 0x2000;
        constexpr   int D_OUT_MODE1_0_SW129_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE1_0_SW129_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_SW129 = 0x1000;
        constexpr   int D_OUT_MODE1_0_SW129_OFFSET = 12;
        constexpr   int D_OUT_MODE1_0_SW129_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_J1_WE = 0x800;
        constexpr   int D_OUT_MODE1_0_J1_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE1_0_J1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_SW125 = 0x400;
        constexpr   int D_OUT_MODE1_0_SW125_OFFSET = 10;
        constexpr   int D_OUT_MODE1_0_SW125_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_SW126 = 0x200;
        constexpr   int D_OUT_MODE1_0_SW126_OFFSET = 9;
        constexpr   int D_OUT_MODE1_0_SW126_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_SW128 = 0x100;
        constexpr   int D_OUT_MODE1_0_SW128_OFFSET = 8;
        constexpr   int D_OUT_MODE1_0_SW128_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_SW134_WE = 0x20;
        constexpr   int D_OUT_MODE1_0_SW134_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE1_0_SW134_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_SW134 = 0x10;
        constexpr   int D_OUT_MODE1_0_SW134_OFFSET = 4;
        constexpr   int D_OUT_MODE1_0_SW134_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_J2_WE = 0x8;
        constexpr   int D_OUT_MODE1_0_J2_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE1_0_J2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_SW130 = 0x4;
        constexpr   int D_OUT_MODE1_0_SW130_OFFSET = 2;
        constexpr   int D_OUT_MODE1_0_SW130_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_SW131 = 0x2;
        constexpr   int D_OUT_MODE1_0_SW131_OFFSET = 1;
        constexpr   int D_OUT_MODE1_0_SW131_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_0_SW133 = 0x1;
        constexpr   int D_OUT_MODE1_0_SW133_OFFSET = 0;
        constexpr   int D_OUT_MODE1_0_SW133_RESET = 0x0;
        // Definitions for D_RFD::D_OUT_MODE2_0
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE2_0 = 0x10e;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_SW139_WE = 0x2000;
        constexpr   int D_OUT_MODE2_0_SW139_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE2_0_SW139_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_SW139 = 0x1000;
        constexpr   int D_OUT_MODE2_0_SW139_OFFSET = 12;
        constexpr   int D_OUT_MODE2_0_SW139_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_J3_WE = 0x800;
        constexpr   int D_OUT_MODE2_0_J3_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE2_0_J3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_SW135 = 0x400;
        constexpr   int D_OUT_MODE2_0_SW135_OFFSET = 10;
        constexpr   int D_OUT_MODE2_0_SW135_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_SW136 = 0x200;
        constexpr   int D_OUT_MODE2_0_SW136_OFFSET = 9;
        constexpr   int D_OUT_MODE2_0_SW136_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_SW138 = 0x100;
        constexpr   int D_OUT_MODE2_0_SW138_OFFSET = 8;
        constexpr   int D_OUT_MODE2_0_SW138_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_SW144_WE = 0x20;
        constexpr   int D_OUT_MODE2_0_SW144_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE2_0_SW144_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_SW144 = 0x10;
        constexpr   int D_OUT_MODE2_0_SW144_OFFSET = 4;
        constexpr   int D_OUT_MODE2_0_SW144_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_J4_WE = 0x8;
        constexpr   int D_OUT_MODE2_0_J4_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE2_0_J4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_SW140 = 0x4;
        constexpr   int D_OUT_MODE2_0_SW140_OFFSET = 2;
        constexpr   int D_OUT_MODE2_0_SW140_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_SW141 = 0x2;
        constexpr   int D_OUT_MODE2_0_SW141_OFFSET = 1;
        constexpr   int D_OUT_MODE2_0_SW141_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_0_SW143 = 0x1;
        constexpr   int D_OUT_MODE2_0_SW143_OFFSET = 0;
        constexpr   int D_OUT_MODE2_0_SW143_RESET = 0x0;
      // End Module D
      // Begin Module PD
        // Definitions for PD_RFC::TEST_1
        constexpr  XDB::REG_ADDR_TYPE TEST_1 = 0x120;
        constexpr   XDB::REG_MASK_TYPE TEST_1_TEST = 0xffff;
        constexpr   int TEST_1_TEST_OFFSET = 0;
        constexpr   int TEST_1_TEST_RESET = 0x0;
        // Definitions for PD_RFC::REV_RESET_1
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
        constexpr   XDB::REG_MASK_TYPE REV_RESET_1_MODREV = 0x700;
        constexpr   int REV_RESET_1_MODREV_OFFSET = 8;
        constexpr   int REV_RESET_1_MODREV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_1_REV = 0xff;
        constexpr   int REV_RESET_1_REV_OFFSET = 0;
        constexpr   int REV_RESET_1_REV_RESET = 0x0;
        // Definitions for PD_RFC::UFM_SETUP_1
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
        // Definitions for PD_RFC::UFM_WDAT_1
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_1 = 0x123;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_1_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_1_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_1_UFM_WDAT_RESET = 0x0;
        // Definitions for PD_RFC::UFM_RDAT_1
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_1 = 0x124;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_1_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_1_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_1_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for PD_RFC::ATTEN_1
        constexpr  XDB::REG_ADDR_TYPE ATTEN_1 = 0x125;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_ATEN_LE = 0x2000;
        constexpr   int ATTEN_1_ATEN_LE_OFFSET = 13;
        constexpr   int ATTEN_1_ATEN_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_ATEN_SEL_WE = 0x1000;
        constexpr   int ATTEN_1_ATEN_SEL_WE_OFFSET = 12;
        constexpr   int ATTEN_1_ATEN_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_ATEN_SEL = 0xf00;
        constexpr   int ATTEN_1_ATEN_SEL_OFFSET = 8;
        constexpr   int ATTEN_1_ATEN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_ATEN_DAT_WE = 0x80;
        constexpr   int ATTEN_1_ATEN_DAT_WE_OFFSET = 7;
        constexpr   int ATTEN_1_ATEN_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_1_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_1_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_1_ATEN_DAT_RESET = 0x0;
        // Definitions for PD_RFC::DET_ENA_1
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
        // Definitions for PD_RFC::PWR_ENA_1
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
        // Definitions for PD_RFC::ADC_CONF_1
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
        // Definitions for PD_RFC::ADC_DAT_1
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
        // Definitions for PD_RFC::INVENTORY_1
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_1 = 0x13f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_1_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_1_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_1_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_1_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_1_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_1_EEROM_SDA_RESET = 0x0;
      // End Module PD
      // Begin Module P
        // Definitions for P_RFP::SWITCH_A_1
        constexpr  XDB::REG_ADDR_TYPE SWITCH_A_1 = 0x130;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_1_NOISE_ON_WE = 0x200;
        constexpr   int SWITCH_A_1_NOISE_ON_WE_OFFSET = 9;
        constexpr   int SWITCH_A_1_NOISE_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_1_NOISE_ON = 0x100;
        constexpr   int SWITCH_A_1_NOISE_ON_OFFSET = 8;
        constexpr   int SWITCH_A_1_NOISE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_1_SWA_1_WE = 0x80;
        constexpr   int SWITCH_A_1_SWA_1_WE_OFFSET = 7;
        constexpr   int SWITCH_A_1_SWA_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_1_SW01 = 0x40;
        constexpr   int SWITCH_A_1_SW01_OFFSET = 6;
        constexpr   int SWITCH_A_1_SW01_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_1_SW15 = 0x20;
        constexpr   int SWITCH_A_1_SW15_OFFSET = 5;
        constexpr   int SWITCH_A_1_SW15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_1_SW16 = 0x10;
        constexpr   int SWITCH_A_1_SW16_OFFSET = 4;
        constexpr   int SWITCH_A_1_SW16_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_1_SWA_0_WE = 0x8;
        constexpr   int SWITCH_A_1_SWA_0_WE_OFFSET = 3;
        constexpr   int SWITCH_A_1_SWA_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_1_SW10 = 0x4;
        constexpr   int SWITCH_A_1_SW10_OFFSET = 2;
        constexpr   int SWITCH_A_1_SW10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_1_SW17 = 0x2;
        constexpr   int SWITCH_A_1_SW17_OFFSET = 1;
        constexpr   int SWITCH_A_1_SW17_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_1_SW18 = 0x1;
        constexpr   int SWITCH_A_1_SW18_OFFSET = 0;
        constexpr   int SWITCH_A_1_SW18_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_B_1
        constexpr  XDB::REG_ADDR_TYPE SWITCH_B_1 = 0x131;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_GRP_WE = 0x800;
        constexpr   int SWITCH_B_1_GRP_WE_OFFSET = 11;
        constexpr   int SWITCH_B_1_GRP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW11 = 0x400;
        constexpr   int SWITCH_B_1_SW11_OFFSET = 10;
        constexpr   int SWITCH_B_1_SW11_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW12 = 0x200;
        constexpr   int SWITCH_B_1_SW12_OFFSET = 9;
        constexpr   int SWITCH_B_1_SW12_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW19 = 0x100;
        constexpr   int SWITCH_B_1_SW19_OFFSET = 8;
        constexpr   int SWITCH_B_1_SW19_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW09_WE = 0x80;
        constexpr   int SWITCH_B_1_SW09_WE_OFFSET = 7;
        constexpr   int SWITCH_B_1_SW09_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW09 = 0x40;
        constexpr   int SWITCH_B_1_SW09_OFFSET = 6;
        constexpr   int SWITCH_B_1_SW09_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW02_WE = 0x20;
        constexpr   int SWITCH_B_1_SW02_WE_OFFSET = 5;
        constexpr   int SWITCH_B_1_SW02_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW02 = 0x10;
        constexpr   int SWITCH_B_1_SW02_OFFSET = 4;
        constexpr   int SWITCH_B_1_SW02_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW08_WE = 0x8;
        constexpr   int SWITCH_B_1_SW08_WE_OFFSET = 3;
        constexpr   int SWITCH_B_1_SW08_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW08 = 0x4;
        constexpr   int SWITCH_B_1_SW08_OFFSET = 2;
        constexpr   int SWITCH_B_1_SW08_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW04_WE = 0x2;
        constexpr   int SWITCH_B_1_SW04_WE_OFFSET = 1;
        constexpr   int SWITCH_B_1_SW04_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_1_SW04 = 0x1;
        constexpr   int SWITCH_B_1_SW04_OFFSET = 0;
        constexpr   int SWITCH_B_1_SW04_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_C_1
        constexpr  XDB::REG_ADDR_TYPE SWITCH_C_1 = 0x132;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SWC_3_WE = 0x8000;
        constexpr   int SWITCH_C_1_SWC_3_WE_OFFSET = 15;
        constexpr   int SWITCH_C_1_SWC_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW20 = 0x4000;
        constexpr   int SWITCH_C_1_SW20_OFFSET = 14;
        constexpr   int SWITCH_C_1_SW20_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW21 = 0x2000;
        constexpr   int SWITCH_C_1_SW21_OFFSET = 13;
        constexpr   int SWITCH_C_1_SW21_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW22 = 0x1000;
        constexpr   int SWITCH_C_1_SW22_OFFSET = 12;
        constexpr   int SWITCH_C_1_SW22_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SWC_2_WE = 0x800;
        constexpr   int SWITCH_C_1_SWC_2_WE_OFFSET = 11;
        constexpr   int SWITCH_C_1_SWC_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW23 = 0x400;
        constexpr   int SWITCH_C_1_SW23_OFFSET = 10;
        constexpr   int SWITCH_C_1_SW23_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW24 = 0x200;
        constexpr   int SWITCH_C_1_SW24_OFFSET = 9;
        constexpr   int SWITCH_C_1_SW24_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW25 = 0x100;
        constexpr   int SWITCH_C_1_SW25_OFFSET = 8;
        constexpr   int SWITCH_C_1_SW25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SWC_1_WE = 0x80;
        constexpr   int SWITCH_C_1_SWC_1_WE_OFFSET = 7;
        constexpr   int SWITCH_C_1_SWC_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW26 = 0x40;
        constexpr   int SWITCH_C_1_SW26_OFFSET = 6;
        constexpr   int SWITCH_C_1_SW26_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW27 = 0x20;
        constexpr   int SWITCH_C_1_SW27_OFFSET = 5;
        constexpr   int SWITCH_C_1_SW27_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW28 = 0x10;
        constexpr   int SWITCH_C_1_SW28_OFFSET = 4;
        constexpr   int SWITCH_C_1_SW28_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SWC_0_WE = 0x8;
        constexpr   int SWITCH_C_1_SWC_0_WE_OFFSET = 3;
        constexpr   int SWITCH_C_1_SWC_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW29 = 0x4;
        constexpr   int SWITCH_C_1_SW29_OFFSET = 2;
        constexpr   int SWITCH_C_1_SW29_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW30 = 0x2;
        constexpr   int SWITCH_C_1_SW30_OFFSET = 1;
        constexpr   int SWITCH_C_1_SW30_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_1_SW31 = 0x1;
        constexpr   int SWITCH_C_1_SW31_OFFSET = 0;
        constexpr   int SWITCH_C_1_SW31_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_D_1
        constexpr  XDB::REG_ADDR_TYPE SWITCH_D_1 = 0x133;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_1_SW32_WE = 0x20;
        constexpr   int SWITCH_D_1_SW32_WE_OFFSET = 5;
        constexpr   int SWITCH_D_1_SW32_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_1_SW32 = 0x10;
        constexpr   int SWITCH_D_1_SW32_OFFSET = 4;
        constexpr   int SWITCH_D_1_SW32_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_1_SW33_WE = 0x8;
        constexpr   int SWITCH_D_1_SW33_WE_OFFSET = 3;
        constexpr   int SWITCH_D_1_SW33_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_1_SW33 = 0x4;
        constexpr   int SWITCH_D_1_SW33_OFFSET = 2;
        constexpr   int SWITCH_D_1_SW33_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_1_SW34_WE = 0x2;
        constexpr   int SWITCH_D_1_SW34_WE_OFFSET = 1;
        constexpr   int SWITCH_D_1_SW34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_1_SW34 = 0x1;
        constexpr   int SWITCH_D_1_SW34_OFFSET = 0;
        constexpr   int SWITCH_D_1_SW34_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_E_1
        constexpr  XDB::REG_ADDR_TYPE SWITCH_E_1 = 0x134;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW35_WE = 0x8000;
        constexpr   int SWITCH_E_1_SW35_WE_OFFSET = 15;
        constexpr   int SWITCH_E_1_SW35_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW35 = 0x4000;
        constexpr   int SWITCH_E_1_SW35_OFFSET = 14;
        constexpr   int SWITCH_E_1_SW35_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW36_WE = 0x2000;
        constexpr   int SWITCH_E_1_SW36_WE_OFFSET = 13;
        constexpr   int SWITCH_E_1_SW36_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW36 = 0x1000;
        constexpr   int SWITCH_E_1_SW36_OFFSET = 12;
        constexpr   int SWITCH_E_1_SW36_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW37_WE = 0x800;
        constexpr   int SWITCH_E_1_SW37_WE_OFFSET = 11;
        constexpr   int SWITCH_E_1_SW37_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW37 = 0x400;
        constexpr   int SWITCH_E_1_SW37_OFFSET = 10;
        constexpr   int SWITCH_E_1_SW37_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW38_WE = 0x200;
        constexpr   int SWITCH_E_1_SW38_WE_OFFSET = 9;
        constexpr   int SWITCH_E_1_SW38_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW38 = 0x100;
        constexpr   int SWITCH_E_1_SW38_OFFSET = 8;
        constexpr   int SWITCH_E_1_SW38_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW07_WE = 0x80;
        constexpr   int SWITCH_E_1_SW07_WE_OFFSET = 7;
        constexpr   int SWITCH_E_1_SW07_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW07 = 0x40;
        constexpr   int SWITCH_E_1_SW07_OFFSET = 6;
        constexpr   int SWITCH_E_1_SW07_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW06_WE = 0x20;
        constexpr   int SWITCH_E_1_SW06_WE_OFFSET = 5;
        constexpr   int SWITCH_E_1_SW06_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW06 = 0x10;
        constexpr   int SWITCH_E_1_SW06_OFFSET = 4;
        constexpr   int SWITCH_E_1_SW06_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW05_WE = 0x8;
        constexpr   int SWITCH_E_1_SW05_WE_OFFSET = 3;
        constexpr   int SWITCH_E_1_SW05_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW05 = 0x4;
        constexpr   int SWITCH_E_1_SW05_OFFSET = 2;
        constexpr   int SWITCH_E_1_SW05_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW03_WE = 0x2;
        constexpr   int SWITCH_E_1_SW03_WE_OFFSET = 1;
        constexpr   int SWITCH_E_1_SW03_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_1_SW03 = 0x1;
        constexpr   int SWITCH_E_1_SW03_OFFSET = 0;
        constexpr   int SWITCH_E_1_SW03_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_F_1
        constexpr  XDB::REG_ADDR_TYPE SWITCH_F_1 = 0x135;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SWF_3_WE = 0x2000;
        constexpr   int SWITCH_F_1_SWF_3_WE_OFFSET = 13;
        constexpr   int SWITCH_F_1_SWF_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SW39_V1 = 0x1000;
        constexpr   int SWITCH_F_1_SW39_V1_OFFSET = 12;
        constexpr   int SWITCH_F_1_SW39_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SW40_V1 = 0x800;
        constexpr   int SWITCH_F_1_SW40_V1_OFFSET = 11;
        constexpr   int SWITCH_F_1_SW40_V1_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SWF_2_WE = 0x400;
        constexpr   int SWITCH_F_1_SWF_2_WE_OFFSET = 10;
        constexpr   int SWITCH_F_1_SWF_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SW39_V2 = 0x200;
        constexpr   int SWITCH_F_1_SW39_V2_OFFSET = 9;
        constexpr   int SWITCH_F_1_SW39_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SW40_V2 = 0x100;
        constexpr   int SWITCH_F_1_SW40_V2_OFFSET = 8;
        constexpr   int SWITCH_F_1_SW40_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SWF_1_WE = 0x80;
        constexpr   int SWITCH_F_1_SWF_1_WE_OFFSET = 7;
        constexpr   int SWITCH_F_1_SWF_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SW43 = 0x40;
        constexpr   int SWITCH_F_1_SW43_OFFSET = 6;
        constexpr   int SWITCH_F_1_SW43_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SW44 = 0x20;
        constexpr   int SWITCH_F_1_SW44_OFFSET = 5;
        constexpr   int SWITCH_F_1_SW44_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SW45 = 0x10;
        constexpr   int SWITCH_F_1_SW45_OFFSET = 4;
        constexpr   int SWITCH_F_1_SW45_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SWF_0_WE = 0x8;
        constexpr   int SWITCH_F_1_SWF_0_WE_OFFSET = 3;
        constexpr   int SWITCH_F_1_SWF_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SW46 = 0x4;
        constexpr   int SWITCH_F_1_SW46_OFFSET = 2;
        constexpr   int SWITCH_F_1_SW46_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SW47 = 0x2;
        constexpr   int SWITCH_F_1_SW47_OFFSET = 1;
        constexpr   int SWITCH_F_1_SW47_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_1_SW48 = 0x1;
        constexpr   int SWITCH_F_1_SW48_OFFSET = 0;
        constexpr   int SWITCH_F_1_SW48_RESET = 0x1;
        // Definitions for P_RFP::SWITCH_G_1
        constexpr  XDB::REG_ADDR_TYPE SWITCH_G_1 = 0x136;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_1_SW49_WE = 0x10;
        constexpr   int SWITCH_G_1_SW49_WE_OFFSET = 4;
        constexpr   int SWITCH_G_1_SW49_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_1_SW49 = 0x8;
        constexpr   int SWITCH_G_1_SW49_OFFSET = 3;
        constexpr   int SWITCH_G_1_SW49_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_1_SWF_2_WE = 0x4;
        constexpr   int SWITCH_G_1_SWF_2_WE_OFFSET = 2;
        constexpr   int SWITCH_G_1_SWF_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_1_SW50 = 0x2;
        constexpr   int SWITCH_G_1_SW50_OFFSET = 1;
        constexpr   int SWITCH_G_1_SW50_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_1_SW51 = 0x1;
        constexpr   int SWITCH_G_1_SW51_OFFSET = 0;
        constexpr   int SWITCH_G_1_SW51_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_H_1
        constexpr  XDB::REG_ADDR_TYPE SWITCH_H_1 = 0x137;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_1_SWH_3_WE = 0x8000;
        constexpr   int SWITCH_H_1_SWH_3_WE_OFFSET = 15;
        constexpr   int SWITCH_H_1_SWH_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_1_SW56_V3 = 0x4000;
        constexpr   int SWITCH_H_1_SW56_V3_OFFSET = 14;
        constexpr   int SWITCH_H_1_SW56_V3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_1_SW58_V3 = 0x2000;
        constexpr   int SWITCH_H_1_SW58_V3_OFFSET = 13;
        constexpr   int SWITCH_H_1_SW58_V3_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_1_SWH_2_WE = 0x1000;
        constexpr   int SWITCH_H_1_SWH_2_WE_OFFSET = 12;
        constexpr   int SWITCH_H_1_SWH_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_1_SW13_V3 = 0x800;
        constexpr   int SWITCH_H_1_SW13_V3_OFFSET = 11;
        constexpr   int SWITCH_H_1_SW13_V3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_1_SW14_V3 = 0x400;
        constexpr   int SWITCH_H_1_SW14_V3_OFFSET = 10;
        constexpr   int SWITCH_H_1_SW14_V3_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_1_SWH_1_WE = 0x200;
        constexpr   int SWITCH_H_1_SWH_1_WE_OFFSET = 9;
        constexpr   int SWITCH_H_1_SWH_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_1_SW58_V1 = 0x100;
        constexpr   int SWITCH_H_1_SW58_V1_OFFSET = 8;
        constexpr   int SWITCH_H_1_SW58_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_1_SW56_V1 = 0x80;
        constexpr   int SWITCH_H_1_SW56_V1_OFFSET = 7;
        constexpr   int SWITCH_H_1_SW56_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_1_SW56_V2 = 0x40;
        constexpr   int SWITCH_H_1_SW56_V2_OFFSET = 6;
        constexpr   int SWITCH_H_1_SW56_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_1_SW58_V2 = 0x20;
        constexpr   int SWITCH_H_1_SW58_V2_OFFSET = 5;
        constexpr   int SWITCH_H_1_SW58_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_1_SWH_0_WE = 0x10;
        constexpr   int SWITCH_H_1_SWH_0_WE_OFFSET = 4;
        constexpr   int SWITCH_H_1_SWH_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_1_SW13_V2 = 0x8;
        constexpr   int SWITCH_H_1_SW13_V2_OFFSET = 3;
        constexpr   int SWITCH_H_1_SW13_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_1_SW13_V1 = 0x4;
        constexpr   int SWITCH_H_1_SW13_V1_OFFSET = 2;
        constexpr   int SWITCH_H_1_SW13_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_1_SW14_V2 = 0x2;
        constexpr   int SWITCH_H_1_SW14_V2_OFFSET = 1;
        constexpr   int SWITCH_H_1_SW14_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_1_SW14_V1 = 0x1;
        constexpr   int SWITCH_H_1_SW14_V1_OFFSET = 0;
        constexpr   int SWITCH_H_1_SW14_V1_RESET = 0x1;
        // Definitions for P_RFP::DIGIPOT0_1
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT0_1 = 0x138;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_1_DP0_RDACBIT = 0x200;
        constexpr   int DIGIPOT0_1_DP0_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT0_1_DP0_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_1_DP0_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT0_1_DP0_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT0_1_DP0_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_1_DP0_SCALE = 0xff;
        constexpr   int DIGIPOT0_1_DP0_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT0_1_DP0_SCALE_RESET = 0x0;
        // Definitions for P_RFP::DIGIPOT1_1
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT1_1 = 0x139;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_1_DP1_RDACBIT = 0x200;
        constexpr   int DIGIPOT1_1_DP1_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT1_1_DP1_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_1_DP1_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT1_1_DP1_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT1_1_DP1_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_1_DP1_SCALE = 0xff;
        constexpr   int DIGIPOT1_1_DP1_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT1_1_DP1_SCALE_RESET = 0x0;
        // Definitions for P_RFP::ANA_MUX_1
        constexpr  XDB::REG_ADDR_TYPE ANA_MUX_1 = 0x13a;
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
        // Definitions for P_RFP::P_P11P5_SW_CTRL_1
        constexpr  XDB::REG_ADDR_TYPE P_P11P5_SW_CTRL_1 = 0x13b;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_1_P11P5_WE = 0x2;
        constexpr   int P_P11P5_SW_CTRL_1_P11P5_WE_OFFSET = 1;
        constexpr   int P_P11P5_SW_CTRL_1_P11P5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_1_P11P5 = 0x1;
        constexpr   int P_P11P5_SW_CTRL_1_P11P5_OFFSET = 0;
        constexpr   int P_P11P5_SW_CTRL_1_P11P5_RESET = 0x0;
      // End Module P
      // Begin Module PD
        // Definitions for PD_RFC::TEST_2
        constexpr  XDB::REG_ADDR_TYPE TEST_2 = 0x140;
        constexpr   XDB::REG_MASK_TYPE TEST_2_TEST = 0xffff;
        constexpr   int TEST_2_TEST_OFFSET = 0;
        constexpr   int TEST_2_TEST_RESET = 0x0;
        // Definitions for PD_RFC::REV_RESET_2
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
        constexpr   XDB::REG_MASK_TYPE REV_RESET_2_MODREV = 0x700;
        constexpr   int REV_RESET_2_MODREV_OFFSET = 8;
        constexpr   int REV_RESET_2_MODREV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_2_REV = 0xff;
        constexpr   int REV_RESET_2_REV_OFFSET = 0;
        constexpr   int REV_RESET_2_REV_RESET = 0x0;
        // Definitions for PD_RFC::UFM_SETUP_2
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
        // Definitions for PD_RFC::UFM_WDAT_2
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_2 = 0x143;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_2_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_2_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_2_UFM_WDAT_RESET = 0x0;
        // Definitions for PD_RFC::UFM_RDAT_2
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_2 = 0x144;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_2_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_2_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_2_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for PD_RFC::ATTEN_2
        constexpr  XDB::REG_ADDR_TYPE ATTEN_2 = 0x145;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_ATEN_LE = 0x2000;
        constexpr   int ATTEN_2_ATEN_LE_OFFSET = 13;
        constexpr   int ATTEN_2_ATEN_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_ATEN_SEL_WE = 0x1000;
        constexpr   int ATTEN_2_ATEN_SEL_WE_OFFSET = 12;
        constexpr   int ATTEN_2_ATEN_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_ATEN_SEL = 0xf00;
        constexpr   int ATTEN_2_ATEN_SEL_OFFSET = 8;
        constexpr   int ATTEN_2_ATEN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_ATEN_DAT_WE = 0x80;
        constexpr   int ATTEN_2_ATEN_DAT_WE_OFFSET = 7;
        constexpr   int ATTEN_2_ATEN_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_2_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_2_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_2_ATEN_DAT_RESET = 0x0;
        // Definitions for PD_RFC::DET_ENA_2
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
        // Definitions for PD_RFC::PWR_ENA_2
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
        // Definitions for PD_RFC::ADC_CONF_2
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
        // Definitions for PD_RFC::ADC_DAT_2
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
        // Definitions for PD_RFC::INVENTORY_2
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_2 = 0x15f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_2_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_2_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_2_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_2_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_2_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_2_EEROM_SDA_RESET = 0x0;
      // End Module PD
      // Begin Module P
        // Definitions for P_RFP::SWITCH_A_2
        constexpr  XDB::REG_ADDR_TYPE SWITCH_A_2 = 0x150;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_2_NOISE_ON_WE = 0x200;
        constexpr   int SWITCH_A_2_NOISE_ON_WE_OFFSET = 9;
        constexpr   int SWITCH_A_2_NOISE_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_2_NOISE_ON = 0x100;
        constexpr   int SWITCH_A_2_NOISE_ON_OFFSET = 8;
        constexpr   int SWITCH_A_2_NOISE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_2_SWA_1_WE = 0x80;
        constexpr   int SWITCH_A_2_SWA_1_WE_OFFSET = 7;
        constexpr   int SWITCH_A_2_SWA_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_2_SW01 = 0x40;
        constexpr   int SWITCH_A_2_SW01_OFFSET = 6;
        constexpr   int SWITCH_A_2_SW01_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_2_SW15 = 0x20;
        constexpr   int SWITCH_A_2_SW15_OFFSET = 5;
        constexpr   int SWITCH_A_2_SW15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_2_SW16 = 0x10;
        constexpr   int SWITCH_A_2_SW16_OFFSET = 4;
        constexpr   int SWITCH_A_2_SW16_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_2_SWA_0_WE = 0x8;
        constexpr   int SWITCH_A_2_SWA_0_WE_OFFSET = 3;
        constexpr   int SWITCH_A_2_SWA_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_2_SW10 = 0x4;
        constexpr   int SWITCH_A_2_SW10_OFFSET = 2;
        constexpr   int SWITCH_A_2_SW10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_2_SW17 = 0x2;
        constexpr   int SWITCH_A_2_SW17_OFFSET = 1;
        constexpr   int SWITCH_A_2_SW17_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_2_SW18 = 0x1;
        constexpr   int SWITCH_A_2_SW18_OFFSET = 0;
        constexpr   int SWITCH_A_2_SW18_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_B_2
        constexpr  XDB::REG_ADDR_TYPE SWITCH_B_2 = 0x151;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_GRP_WE = 0x800;
        constexpr   int SWITCH_B_2_GRP_WE_OFFSET = 11;
        constexpr   int SWITCH_B_2_GRP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW11 = 0x400;
        constexpr   int SWITCH_B_2_SW11_OFFSET = 10;
        constexpr   int SWITCH_B_2_SW11_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW12 = 0x200;
        constexpr   int SWITCH_B_2_SW12_OFFSET = 9;
        constexpr   int SWITCH_B_2_SW12_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW19 = 0x100;
        constexpr   int SWITCH_B_2_SW19_OFFSET = 8;
        constexpr   int SWITCH_B_2_SW19_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW09_WE = 0x80;
        constexpr   int SWITCH_B_2_SW09_WE_OFFSET = 7;
        constexpr   int SWITCH_B_2_SW09_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW09 = 0x40;
        constexpr   int SWITCH_B_2_SW09_OFFSET = 6;
        constexpr   int SWITCH_B_2_SW09_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW02_WE = 0x20;
        constexpr   int SWITCH_B_2_SW02_WE_OFFSET = 5;
        constexpr   int SWITCH_B_2_SW02_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW02 = 0x10;
        constexpr   int SWITCH_B_2_SW02_OFFSET = 4;
        constexpr   int SWITCH_B_2_SW02_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW08_WE = 0x8;
        constexpr   int SWITCH_B_2_SW08_WE_OFFSET = 3;
        constexpr   int SWITCH_B_2_SW08_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW08 = 0x4;
        constexpr   int SWITCH_B_2_SW08_OFFSET = 2;
        constexpr   int SWITCH_B_2_SW08_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW04_WE = 0x2;
        constexpr   int SWITCH_B_2_SW04_WE_OFFSET = 1;
        constexpr   int SWITCH_B_2_SW04_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_2_SW04 = 0x1;
        constexpr   int SWITCH_B_2_SW04_OFFSET = 0;
        constexpr   int SWITCH_B_2_SW04_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_C_2
        constexpr  XDB::REG_ADDR_TYPE SWITCH_C_2 = 0x152;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SWC_3_WE = 0x8000;
        constexpr   int SWITCH_C_2_SWC_3_WE_OFFSET = 15;
        constexpr   int SWITCH_C_2_SWC_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW20 = 0x4000;
        constexpr   int SWITCH_C_2_SW20_OFFSET = 14;
        constexpr   int SWITCH_C_2_SW20_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW21 = 0x2000;
        constexpr   int SWITCH_C_2_SW21_OFFSET = 13;
        constexpr   int SWITCH_C_2_SW21_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW22 = 0x1000;
        constexpr   int SWITCH_C_2_SW22_OFFSET = 12;
        constexpr   int SWITCH_C_2_SW22_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SWC_2_WE = 0x800;
        constexpr   int SWITCH_C_2_SWC_2_WE_OFFSET = 11;
        constexpr   int SWITCH_C_2_SWC_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW23 = 0x400;
        constexpr   int SWITCH_C_2_SW23_OFFSET = 10;
        constexpr   int SWITCH_C_2_SW23_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW24 = 0x200;
        constexpr   int SWITCH_C_2_SW24_OFFSET = 9;
        constexpr   int SWITCH_C_2_SW24_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW25 = 0x100;
        constexpr   int SWITCH_C_2_SW25_OFFSET = 8;
        constexpr   int SWITCH_C_2_SW25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SWC_1_WE = 0x80;
        constexpr   int SWITCH_C_2_SWC_1_WE_OFFSET = 7;
        constexpr   int SWITCH_C_2_SWC_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW26 = 0x40;
        constexpr   int SWITCH_C_2_SW26_OFFSET = 6;
        constexpr   int SWITCH_C_2_SW26_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW27 = 0x20;
        constexpr   int SWITCH_C_2_SW27_OFFSET = 5;
        constexpr   int SWITCH_C_2_SW27_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW28 = 0x10;
        constexpr   int SWITCH_C_2_SW28_OFFSET = 4;
        constexpr   int SWITCH_C_2_SW28_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SWC_0_WE = 0x8;
        constexpr   int SWITCH_C_2_SWC_0_WE_OFFSET = 3;
        constexpr   int SWITCH_C_2_SWC_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW29 = 0x4;
        constexpr   int SWITCH_C_2_SW29_OFFSET = 2;
        constexpr   int SWITCH_C_2_SW29_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW30 = 0x2;
        constexpr   int SWITCH_C_2_SW30_OFFSET = 1;
        constexpr   int SWITCH_C_2_SW30_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_2_SW31 = 0x1;
        constexpr   int SWITCH_C_2_SW31_OFFSET = 0;
        constexpr   int SWITCH_C_2_SW31_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_D_2
        constexpr  XDB::REG_ADDR_TYPE SWITCH_D_2 = 0x153;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_2_SW32_WE = 0x20;
        constexpr   int SWITCH_D_2_SW32_WE_OFFSET = 5;
        constexpr   int SWITCH_D_2_SW32_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_2_SW32 = 0x10;
        constexpr   int SWITCH_D_2_SW32_OFFSET = 4;
        constexpr   int SWITCH_D_2_SW32_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_2_SW33_WE = 0x8;
        constexpr   int SWITCH_D_2_SW33_WE_OFFSET = 3;
        constexpr   int SWITCH_D_2_SW33_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_2_SW33 = 0x4;
        constexpr   int SWITCH_D_2_SW33_OFFSET = 2;
        constexpr   int SWITCH_D_2_SW33_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_2_SW34_WE = 0x2;
        constexpr   int SWITCH_D_2_SW34_WE_OFFSET = 1;
        constexpr   int SWITCH_D_2_SW34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_2_SW34 = 0x1;
        constexpr   int SWITCH_D_2_SW34_OFFSET = 0;
        constexpr   int SWITCH_D_2_SW34_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_E_2
        constexpr  XDB::REG_ADDR_TYPE SWITCH_E_2 = 0x154;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW35_WE = 0x8000;
        constexpr   int SWITCH_E_2_SW35_WE_OFFSET = 15;
        constexpr   int SWITCH_E_2_SW35_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW35 = 0x4000;
        constexpr   int SWITCH_E_2_SW35_OFFSET = 14;
        constexpr   int SWITCH_E_2_SW35_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW36_WE = 0x2000;
        constexpr   int SWITCH_E_2_SW36_WE_OFFSET = 13;
        constexpr   int SWITCH_E_2_SW36_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW36 = 0x1000;
        constexpr   int SWITCH_E_2_SW36_OFFSET = 12;
        constexpr   int SWITCH_E_2_SW36_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW37_WE = 0x800;
        constexpr   int SWITCH_E_2_SW37_WE_OFFSET = 11;
        constexpr   int SWITCH_E_2_SW37_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW37 = 0x400;
        constexpr   int SWITCH_E_2_SW37_OFFSET = 10;
        constexpr   int SWITCH_E_2_SW37_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW38_WE = 0x200;
        constexpr   int SWITCH_E_2_SW38_WE_OFFSET = 9;
        constexpr   int SWITCH_E_2_SW38_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW38 = 0x100;
        constexpr   int SWITCH_E_2_SW38_OFFSET = 8;
        constexpr   int SWITCH_E_2_SW38_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW07_WE = 0x80;
        constexpr   int SWITCH_E_2_SW07_WE_OFFSET = 7;
        constexpr   int SWITCH_E_2_SW07_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW07 = 0x40;
        constexpr   int SWITCH_E_2_SW07_OFFSET = 6;
        constexpr   int SWITCH_E_2_SW07_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW06_WE = 0x20;
        constexpr   int SWITCH_E_2_SW06_WE_OFFSET = 5;
        constexpr   int SWITCH_E_2_SW06_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW06 = 0x10;
        constexpr   int SWITCH_E_2_SW06_OFFSET = 4;
        constexpr   int SWITCH_E_2_SW06_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW05_WE = 0x8;
        constexpr   int SWITCH_E_2_SW05_WE_OFFSET = 3;
        constexpr   int SWITCH_E_2_SW05_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW05 = 0x4;
        constexpr   int SWITCH_E_2_SW05_OFFSET = 2;
        constexpr   int SWITCH_E_2_SW05_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW03_WE = 0x2;
        constexpr   int SWITCH_E_2_SW03_WE_OFFSET = 1;
        constexpr   int SWITCH_E_2_SW03_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_2_SW03 = 0x1;
        constexpr   int SWITCH_E_2_SW03_OFFSET = 0;
        constexpr   int SWITCH_E_2_SW03_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_F_2
        constexpr  XDB::REG_ADDR_TYPE SWITCH_F_2 = 0x155;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SWF_3_WE = 0x2000;
        constexpr   int SWITCH_F_2_SWF_3_WE_OFFSET = 13;
        constexpr   int SWITCH_F_2_SWF_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SW39_V1 = 0x1000;
        constexpr   int SWITCH_F_2_SW39_V1_OFFSET = 12;
        constexpr   int SWITCH_F_2_SW39_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SW40_V1 = 0x800;
        constexpr   int SWITCH_F_2_SW40_V1_OFFSET = 11;
        constexpr   int SWITCH_F_2_SW40_V1_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SWF_2_WE = 0x400;
        constexpr   int SWITCH_F_2_SWF_2_WE_OFFSET = 10;
        constexpr   int SWITCH_F_2_SWF_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SW39_V2 = 0x200;
        constexpr   int SWITCH_F_2_SW39_V2_OFFSET = 9;
        constexpr   int SWITCH_F_2_SW39_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SW40_V2 = 0x100;
        constexpr   int SWITCH_F_2_SW40_V2_OFFSET = 8;
        constexpr   int SWITCH_F_2_SW40_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SWF_1_WE = 0x80;
        constexpr   int SWITCH_F_2_SWF_1_WE_OFFSET = 7;
        constexpr   int SWITCH_F_2_SWF_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SW43 = 0x40;
        constexpr   int SWITCH_F_2_SW43_OFFSET = 6;
        constexpr   int SWITCH_F_2_SW43_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SW44 = 0x20;
        constexpr   int SWITCH_F_2_SW44_OFFSET = 5;
        constexpr   int SWITCH_F_2_SW44_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SW45 = 0x10;
        constexpr   int SWITCH_F_2_SW45_OFFSET = 4;
        constexpr   int SWITCH_F_2_SW45_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SWF_0_WE = 0x8;
        constexpr   int SWITCH_F_2_SWF_0_WE_OFFSET = 3;
        constexpr   int SWITCH_F_2_SWF_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SW46 = 0x4;
        constexpr   int SWITCH_F_2_SW46_OFFSET = 2;
        constexpr   int SWITCH_F_2_SW46_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SW47 = 0x2;
        constexpr   int SWITCH_F_2_SW47_OFFSET = 1;
        constexpr   int SWITCH_F_2_SW47_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_2_SW48 = 0x1;
        constexpr   int SWITCH_F_2_SW48_OFFSET = 0;
        constexpr   int SWITCH_F_2_SW48_RESET = 0x1;
        // Definitions for P_RFP::SWITCH_G_2
        constexpr  XDB::REG_ADDR_TYPE SWITCH_G_2 = 0x156;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_2_SW49_WE = 0x10;
        constexpr   int SWITCH_G_2_SW49_WE_OFFSET = 4;
        constexpr   int SWITCH_G_2_SW49_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_2_SW49 = 0x8;
        constexpr   int SWITCH_G_2_SW49_OFFSET = 3;
        constexpr   int SWITCH_G_2_SW49_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_2_SWF_2_WE = 0x4;
        constexpr   int SWITCH_G_2_SWF_2_WE_OFFSET = 2;
        constexpr   int SWITCH_G_2_SWF_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_2_SW50 = 0x2;
        constexpr   int SWITCH_G_2_SW50_OFFSET = 1;
        constexpr   int SWITCH_G_2_SW50_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_2_SW51 = 0x1;
        constexpr   int SWITCH_G_2_SW51_OFFSET = 0;
        constexpr   int SWITCH_G_2_SW51_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_H_2
        constexpr  XDB::REG_ADDR_TYPE SWITCH_H_2 = 0x157;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_2_SWH_3_WE = 0x8000;
        constexpr   int SWITCH_H_2_SWH_3_WE_OFFSET = 15;
        constexpr   int SWITCH_H_2_SWH_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_2_SW56_V3 = 0x4000;
        constexpr   int SWITCH_H_2_SW56_V3_OFFSET = 14;
        constexpr   int SWITCH_H_2_SW56_V3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_2_SW58_V3 = 0x2000;
        constexpr   int SWITCH_H_2_SW58_V3_OFFSET = 13;
        constexpr   int SWITCH_H_2_SW58_V3_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_2_SWH_2_WE = 0x1000;
        constexpr   int SWITCH_H_2_SWH_2_WE_OFFSET = 12;
        constexpr   int SWITCH_H_2_SWH_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_2_SW13_V3 = 0x800;
        constexpr   int SWITCH_H_2_SW13_V3_OFFSET = 11;
        constexpr   int SWITCH_H_2_SW13_V3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_2_SW14_V3 = 0x400;
        constexpr   int SWITCH_H_2_SW14_V3_OFFSET = 10;
        constexpr   int SWITCH_H_2_SW14_V3_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_2_SWH_1_WE = 0x200;
        constexpr   int SWITCH_H_2_SWH_1_WE_OFFSET = 9;
        constexpr   int SWITCH_H_2_SWH_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_2_SW58_V1 = 0x100;
        constexpr   int SWITCH_H_2_SW58_V1_OFFSET = 8;
        constexpr   int SWITCH_H_2_SW58_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_2_SW56_V1 = 0x80;
        constexpr   int SWITCH_H_2_SW56_V1_OFFSET = 7;
        constexpr   int SWITCH_H_2_SW56_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_2_SW56_V2 = 0x40;
        constexpr   int SWITCH_H_2_SW56_V2_OFFSET = 6;
        constexpr   int SWITCH_H_2_SW56_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_2_SW58_V2 = 0x20;
        constexpr   int SWITCH_H_2_SW58_V2_OFFSET = 5;
        constexpr   int SWITCH_H_2_SW58_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_2_SWH_0_WE = 0x10;
        constexpr   int SWITCH_H_2_SWH_0_WE_OFFSET = 4;
        constexpr   int SWITCH_H_2_SWH_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_2_SW13_V2 = 0x8;
        constexpr   int SWITCH_H_2_SW13_V2_OFFSET = 3;
        constexpr   int SWITCH_H_2_SW13_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_2_SW13_V1 = 0x4;
        constexpr   int SWITCH_H_2_SW13_V1_OFFSET = 2;
        constexpr   int SWITCH_H_2_SW13_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_2_SW14_V2 = 0x2;
        constexpr   int SWITCH_H_2_SW14_V2_OFFSET = 1;
        constexpr   int SWITCH_H_2_SW14_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_2_SW14_V1 = 0x1;
        constexpr   int SWITCH_H_2_SW14_V1_OFFSET = 0;
        constexpr   int SWITCH_H_2_SW14_V1_RESET = 0x1;
        // Definitions for P_RFP::DIGIPOT0_2
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT0_2 = 0x158;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_2_DP0_RDACBIT = 0x200;
        constexpr   int DIGIPOT0_2_DP0_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT0_2_DP0_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_2_DP0_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT0_2_DP0_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT0_2_DP0_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_2_DP0_SCALE = 0xff;
        constexpr   int DIGIPOT0_2_DP0_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT0_2_DP0_SCALE_RESET = 0x0;
        // Definitions for P_RFP::DIGIPOT1_2
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT1_2 = 0x159;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_2_DP1_RDACBIT = 0x200;
        constexpr   int DIGIPOT1_2_DP1_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT1_2_DP1_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_2_DP1_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT1_2_DP1_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT1_2_DP1_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_2_DP1_SCALE = 0xff;
        constexpr   int DIGIPOT1_2_DP1_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT1_2_DP1_SCALE_RESET = 0x0;
        // Definitions for P_RFP::ANA_MUX_2
        constexpr  XDB::REG_ADDR_TYPE ANA_MUX_2 = 0x15a;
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
        // Definitions for P_RFP::P_P11P5_SW_CTRL_2
        constexpr  XDB::REG_ADDR_TYPE P_P11P5_SW_CTRL_2 = 0x15b;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_2_P11P5_WE = 0x2;
        constexpr   int P_P11P5_SW_CTRL_2_P11P5_WE_OFFSET = 1;
        constexpr   int P_P11P5_SW_CTRL_2_P11P5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_2_P11P5 = 0x1;
        constexpr   int P_P11P5_SW_CTRL_2_P11P5_OFFSET = 0;
        constexpr   int P_P11P5_SW_CTRL_2_P11P5_RESET = 0x0;
      // End Module P
      // Begin Module PD
        // Definitions for PD_RFC::TEST_3
        constexpr  XDB::REG_ADDR_TYPE TEST_3 = 0x160;
        constexpr   XDB::REG_MASK_TYPE TEST_3_TEST = 0xffff;
        constexpr   int TEST_3_TEST_OFFSET = 0;
        constexpr   int TEST_3_TEST_RESET = 0x0;
        // Definitions for PD_RFC::REV_RESET_3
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
        constexpr   XDB::REG_MASK_TYPE REV_RESET_3_MODREV = 0x700;
        constexpr   int REV_RESET_3_MODREV_OFFSET = 8;
        constexpr   int REV_RESET_3_MODREV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_3_REV = 0xff;
        constexpr   int REV_RESET_3_REV_OFFSET = 0;
        constexpr   int REV_RESET_3_REV_RESET = 0x0;
        // Definitions for PD_RFC::UFM_SETUP_3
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
        // Definitions for PD_RFC::UFM_WDAT_3
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_3 = 0x163;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_3_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_3_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_3_UFM_WDAT_RESET = 0x0;
        // Definitions for PD_RFC::UFM_RDAT_3
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_3 = 0x164;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_3_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_3_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_3_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for PD_RFC::ATTEN_3
        constexpr  XDB::REG_ADDR_TYPE ATTEN_3 = 0x165;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_ATEN_LE = 0x2000;
        constexpr   int ATTEN_3_ATEN_LE_OFFSET = 13;
        constexpr   int ATTEN_3_ATEN_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_ATEN_SEL_WE = 0x1000;
        constexpr   int ATTEN_3_ATEN_SEL_WE_OFFSET = 12;
        constexpr   int ATTEN_3_ATEN_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_ATEN_SEL = 0xf00;
        constexpr   int ATTEN_3_ATEN_SEL_OFFSET = 8;
        constexpr   int ATTEN_3_ATEN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_ATEN_DAT_WE = 0x80;
        constexpr   int ATTEN_3_ATEN_DAT_WE_OFFSET = 7;
        constexpr   int ATTEN_3_ATEN_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_3_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_3_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_3_ATEN_DAT_RESET = 0x0;
        // Definitions for PD_RFC::DET_ENA_3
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
        // Definitions for PD_RFC::PWR_ENA_3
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
        // Definitions for PD_RFC::ADC_CONF_3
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
        // Definitions for PD_RFC::ADC_DAT_3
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
        // Definitions for PD_RFC::INVENTORY_3
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_3 = 0x17f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_3_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_3_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_3_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_3_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_3_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_3_EEROM_SDA_RESET = 0x0;
      // End Module PD
      // Begin Module D
        // Definitions for D_RFD::D_IN_MODE_3
        constexpr  XDB::REG_ADDR_TYPE D_IN_MODE_3 = 0x16c;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_3_SW116_WE = 0x80;
        constexpr   int D_IN_MODE_3_SW116_WE_OFFSET = 7;
        constexpr   int D_IN_MODE_3_SW116_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_3_SW116 = 0x40;
        constexpr   int D_IN_MODE_3_SW116_OFFSET = 6;
        constexpr   int D_IN_MODE_3_SW116_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_3_SW115_WE = 0x20;
        constexpr   int D_IN_MODE_3_SW115_WE_OFFSET = 5;
        constexpr   int D_IN_MODE_3_SW115_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_3_SW115 = 0x10;
        constexpr   int D_IN_MODE_3_SW115_OFFSET = 4;
        constexpr   int D_IN_MODE_3_SW115_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_3_SW112_WE = 0x8;
        constexpr   int D_IN_MODE_3_SW112_WE_OFFSET = 3;
        constexpr   int D_IN_MODE_3_SW112_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_3_SW112 = 0x4;
        constexpr   int D_IN_MODE_3_SW112_OFFSET = 2;
        constexpr   int D_IN_MODE_3_SW112_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_3_SW111_WE = 0x2;
        constexpr   int D_IN_MODE_3_SW111_WE_OFFSET = 1;
        constexpr   int D_IN_MODE_3_SW111_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_3_SW111 = 0x1;
        constexpr   int D_IN_MODE_3_SW111_OFFSET = 0;
        constexpr   int D_IN_MODE_3_SW111_RESET = 0x0;
        // Definitions for D_RFD::D_OUT_MODE1_3
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE1_3 = 0x16d;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_SW129_WE = 0x2000;
        constexpr   int D_OUT_MODE1_3_SW129_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE1_3_SW129_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_SW129 = 0x1000;
        constexpr   int D_OUT_MODE1_3_SW129_OFFSET = 12;
        constexpr   int D_OUT_MODE1_3_SW129_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_J1_WE = 0x800;
        constexpr   int D_OUT_MODE1_3_J1_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE1_3_J1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_SW125 = 0x400;
        constexpr   int D_OUT_MODE1_3_SW125_OFFSET = 10;
        constexpr   int D_OUT_MODE1_3_SW125_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_SW126 = 0x200;
        constexpr   int D_OUT_MODE1_3_SW126_OFFSET = 9;
        constexpr   int D_OUT_MODE1_3_SW126_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_SW128 = 0x100;
        constexpr   int D_OUT_MODE1_3_SW128_OFFSET = 8;
        constexpr   int D_OUT_MODE1_3_SW128_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_SW134_WE = 0x20;
        constexpr   int D_OUT_MODE1_3_SW134_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE1_3_SW134_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_SW134 = 0x10;
        constexpr   int D_OUT_MODE1_3_SW134_OFFSET = 4;
        constexpr   int D_OUT_MODE1_3_SW134_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_J2_WE = 0x8;
        constexpr   int D_OUT_MODE1_3_J2_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE1_3_J2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_SW130 = 0x4;
        constexpr   int D_OUT_MODE1_3_SW130_OFFSET = 2;
        constexpr   int D_OUT_MODE1_3_SW130_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_SW131 = 0x2;
        constexpr   int D_OUT_MODE1_3_SW131_OFFSET = 1;
        constexpr   int D_OUT_MODE1_3_SW131_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_3_SW133 = 0x1;
        constexpr   int D_OUT_MODE1_3_SW133_OFFSET = 0;
        constexpr   int D_OUT_MODE1_3_SW133_RESET = 0x0;
        // Definitions for D_RFD::D_OUT_MODE2_3
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE2_3 = 0x16e;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_SW139_WE = 0x2000;
        constexpr   int D_OUT_MODE2_3_SW139_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE2_3_SW139_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_SW139 = 0x1000;
        constexpr   int D_OUT_MODE2_3_SW139_OFFSET = 12;
        constexpr   int D_OUT_MODE2_3_SW139_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_J3_WE = 0x800;
        constexpr   int D_OUT_MODE2_3_J3_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE2_3_J3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_SW135 = 0x400;
        constexpr   int D_OUT_MODE2_3_SW135_OFFSET = 10;
        constexpr   int D_OUT_MODE2_3_SW135_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_SW136 = 0x200;
        constexpr   int D_OUT_MODE2_3_SW136_OFFSET = 9;
        constexpr   int D_OUT_MODE2_3_SW136_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_SW138 = 0x100;
        constexpr   int D_OUT_MODE2_3_SW138_OFFSET = 8;
        constexpr   int D_OUT_MODE2_3_SW138_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_SW144_WE = 0x20;
        constexpr   int D_OUT_MODE2_3_SW144_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE2_3_SW144_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_SW144 = 0x10;
        constexpr   int D_OUT_MODE2_3_SW144_OFFSET = 4;
        constexpr   int D_OUT_MODE2_3_SW144_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_J4_WE = 0x8;
        constexpr   int D_OUT_MODE2_3_J4_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE2_3_J4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_SW140 = 0x4;
        constexpr   int D_OUT_MODE2_3_SW140_OFFSET = 2;
        constexpr   int D_OUT_MODE2_3_SW140_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_SW141 = 0x2;
        constexpr   int D_OUT_MODE2_3_SW141_OFFSET = 1;
        constexpr   int D_OUT_MODE2_3_SW141_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_3_SW143 = 0x1;
        constexpr   int D_OUT_MODE2_3_SW143_OFFSET = 0;
        constexpr   int D_OUT_MODE2_3_SW143_RESET = 0x0;
      // End Module D
      // Begin Module PD
        // Definitions for PD_RFC::TEST_4
        constexpr  XDB::REG_ADDR_TYPE TEST_4 = 0x180;
        constexpr   XDB::REG_MASK_TYPE TEST_4_TEST = 0xffff;
        constexpr   int TEST_4_TEST_OFFSET = 0;
        constexpr   int TEST_4_TEST_RESET = 0x0;
        // Definitions for PD_RFC::REV_RESET_4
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
        constexpr   XDB::REG_MASK_TYPE REV_RESET_4_MODREV = 0x700;
        constexpr   int REV_RESET_4_MODREV_OFFSET = 8;
        constexpr   int REV_RESET_4_MODREV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_4_REV = 0xff;
        constexpr   int REV_RESET_4_REV_OFFSET = 0;
        constexpr   int REV_RESET_4_REV_RESET = 0x0;
        // Definitions for PD_RFC::UFM_SETUP_4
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
        // Definitions for PD_RFC::UFM_WDAT_4
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_4 = 0x183;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_4_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_4_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_4_UFM_WDAT_RESET = 0x0;
        // Definitions for PD_RFC::UFM_RDAT_4
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_4 = 0x184;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_4_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_4_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_4_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for PD_RFC::ATTEN_4
        constexpr  XDB::REG_ADDR_TYPE ATTEN_4 = 0x185;
        constexpr   XDB::REG_MASK_TYPE ATTEN_4_ATEN_LE = 0x2000;
        constexpr   int ATTEN_4_ATEN_LE_OFFSET = 13;
        constexpr   int ATTEN_4_ATEN_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_4_ATEN_SEL_WE = 0x1000;
        constexpr   int ATTEN_4_ATEN_SEL_WE_OFFSET = 12;
        constexpr   int ATTEN_4_ATEN_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_4_ATEN_SEL = 0xf00;
        constexpr   int ATTEN_4_ATEN_SEL_OFFSET = 8;
        constexpr   int ATTEN_4_ATEN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_4_ATEN_DAT_WE = 0x80;
        constexpr   int ATTEN_4_ATEN_DAT_WE_OFFSET = 7;
        constexpr   int ATTEN_4_ATEN_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_4_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_4_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_4_ATEN_DAT_RESET = 0x0;
        // Definitions for PD_RFC::DET_ENA_4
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
        // Definitions for PD_RFC::PWR_ENA_4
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
        // Definitions for PD_RFC::ADC_CONF_4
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
        // Definitions for PD_RFC::ADC_DAT_4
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
        // Definitions for PD_RFC::INVENTORY_4
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_4 = 0x19f;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_4_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_4_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_4_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_4_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_4_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_4_EEROM_SDA_RESET = 0x0;
      // End Module PD
      // Begin Module P
        // Definitions for P_RFP::SWITCH_A_4
        constexpr  XDB::REG_ADDR_TYPE SWITCH_A_4 = 0x190;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_4_NOISE_ON_WE = 0x200;
        constexpr   int SWITCH_A_4_NOISE_ON_WE_OFFSET = 9;
        constexpr   int SWITCH_A_4_NOISE_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_4_NOISE_ON = 0x100;
        constexpr   int SWITCH_A_4_NOISE_ON_OFFSET = 8;
        constexpr   int SWITCH_A_4_NOISE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_4_SWA_1_WE = 0x80;
        constexpr   int SWITCH_A_4_SWA_1_WE_OFFSET = 7;
        constexpr   int SWITCH_A_4_SWA_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_4_SW01 = 0x40;
        constexpr   int SWITCH_A_4_SW01_OFFSET = 6;
        constexpr   int SWITCH_A_4_SW01_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_4_SW15 = 0x20;
        constexpr   int SWITCH_A_4_SW15_OFFSET = 5;
        constexpr   int SWITCH_A_4_SW15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_4_SW16 = 0x10;
        constexpr   int SWITCH_A_4_SW16_OFFSET = 4;
        constexpr   int SWITCH_A_4_SW16_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_4_SWA_0_WE = 0x8;
        constexpr   int SWITCH_A_4_SWA_0_WE_OFFSET = 3;
        constexpr   int SWITCH_A_4_SWA_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_4_SW10 = 0x4;
        constexpr   int SWITCH_A_4_SW10_OFFSET = 2;
        constexpr   int SWITCH_A_4_SW10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_4_SW17 = 0x2;
        constexpr   int SWITCH_A_4_SW17_OFFSET = 1;
        constexpr   int SWITCH_A_4_SW17_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_4_SW18 = 0x1;
        constexpr   int SWITCH_A_4_SW18_OFFSET = 0;
        constexpr   int SWITCH_A_4_SW18_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_B_4
        constexpr  XDB::REG_ADDR_TYPE SWITCH_B_4 = 0x191;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_GRP_WE = 0x800;
        constexpr   int SWITCH_B_4_GRP_WE_OFFSET = 11;
        constexpr   int SWITCH_B_4_GRP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW11 = 0x400;
        constexpr   int SWITCH_B_4_SW11_OFFSET = 10;
        constexpr   int SWITCH_B_4_SW11_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW12 = 0x200;
        constexpr   int SWITCH_B_4_SW12_OFFSET = 9;
        constexpr   int SWITCH_B_4_SW12_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW19 = 0x100;
        constexpr   int SWITCH_B_4_SW19_OFFSET = 8;
        constexpr   int SWITCH_B_4_SW19_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW09_WE = 0x80;
        constexpr   int SWITCH_B_4_SW09_WE_OFFSET = 7;
        constexpr   int SWITCH_B_4_SW09_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW09 = 0x40;
        constexpr   int SWITCH_B_4_SW09_OFFSET = 6;
        constexpr   int SWITCH_B_4_SW09_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW02_WE = 0x20;
        constexpr   int SWITCH_B_4_SW02_WE_OFFSET = 5;
        constexpr   int SWITCH_B_4_SW02_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW02 = 0x10;
        constexpr   int SWITCH_B_4_SW02_OFFSET = 4;
        constexpr   int SWITCH_B_4_SW02_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW08_WE = 0x8;
        constexpr   int SWITCH_B_4_SW08_WE_OFFSET = 3;
        constexpr   int SWITCH_B_4_SW08_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW08 = 0x4;
        constexpr   int SWITCH_B_4_SW08_OFFSET = 2;
        constexpr   int SWITCH_B_4_SW08_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW04_WE = 0x2;
        constexpr   int SWITCH_B_4_SW04_WE_OFFSET = 1;
        constexpr   int SWITCH_B_4_SW04_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_4_SW04 = 0x1;
        constexpr   int SWITCH_B_4_SW04_OFFSET = 0;
        constexpr   int SWITCH_B_4_SW04_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_C_4
        constexpr  XDB::REG_ADDR_TYPE SWITCH_C_4 = 0x192;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SWC_3_WE = 0x8000;
        constexpr   int SWITCH_C_4_SWC_3_WE_OFFSET = 15;
        constexpr   int SWITCH_C_4_SWC_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW20 = 0x4000;
        constexpr   int SWITCH_C_4_SW20_OFFSET = 14;
        constexpr   int SWITCH_C_4_SW20_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW21 = 0x2000;
        constexpr   int SWITCH_C_4_SW21_OFFSET = 13;
        constexpr   int SWITCH_C_4_SW21_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW22 = 0x1000;
        constexpr   int SWITCH_C_4_SW22_OFFSET = 12;
        constexpr   int SWITCH_C_4_SW22_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SWC_2_WE = 0x800;
        constexpr   int SWITCH_C_4_SWC_2_WE_OFFSET = 11;
        constexpr   int SWITCH_C_4_SWC_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW23 = 0x400;
        constexpr   int SWITCH_C_4_SW23_OFFSET = 10;
        constexpr   int SWITCH_C_4_SW23_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW24 = 0x200;
        constexpr   int SWITCH_C_4_SW24_OFFSET = 9;
        constexpr   int SWITCH_C_4_SW24_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW25 = 0x100;
        constexpr   int SWITCH_C_4_SW25_OFFSET = 8;
        constexpr   int SWITCH_C_4_SW25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SWC_1_WE = 0x80;
        constexpr   int SWITCH_C_4_SWC_1_WE_OFFSET = 7;
        constexpr   int SWITCH_C_4_SWC_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW26 = 0x40;
        constexpr   int SWITCH_C_4_SW26_OFFSET = 6;
        constexpr   int SWITCH_C_4_SW26_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW27 = 0x20;
        constexpr   int SWITCH_C_4_SW27_OFFSET = 5;
        constexpr   int SWITCH_C_4_SW27_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW28 = 0x10;
        constexpr   int SWITCH_C_4_SW28_OFFSET = 4;
        constexpr   int SWITCH_C_4_SW28_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SWC_0_WE = 0x8;
        constexpr   int SWITCH_C_4_SWC_0_WE_OFFSET = 3;
        constexpr   int SWITCH_C_4_SWC_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW29 = 0x4;
        constexpr   int SWITCH_C_4_SW29_OFFSET = 2;
        constexpr   int SWITCH_C_4_SW29_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW30 = 0x2;
        constexpr   int SWITCH_C_4_SW30_OFFSET = 1;
        constexpr   int SWITCH_C_4_SW30_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_4_SW31 = 0x1;
        constexpr   int SWITCH_C_4_SW31_OFFSET = 0;
        constexpr   int SWITCH_C_4_SW31_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_D_4
        constexpr  XDB::REG_ADDR_TYPE SWITCH_D_4 = 0x193;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_4_SW32_WE = 0x20;
        constexpr   int SWITCH_D_4_SW32_WE_OFFSET = 5;
        constexpr   int SWITCH_D_4_SW32_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_4_SW32 = 0x10;
        constexpr   int SWITCH_D_4_SW32_OFFSET = 4;
        constexpr   int SWITCH_D_4_SW32_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_4_SW33_WE = 0x8;
        constexpr   int SWITCH_D_4_SW33_WE_OFFSET = 3;
        constexpr   int SWITCH_D_4_SW33_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_4_SW33 = 0x4;
        constexpr   int SWITCH_D_4_SW33_OFFSET = 2;
        constexpr   int SWITCH_D_4_SW33_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_4_SW34_WE = 0x2;
        constexpr   int SWITCH_D_4_SW34_WE_OFFSET = 1;
        constexpr   int SWITCH_D_4_SW34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_4_SW34 = 0x1;
        constexpr   int SWITCH_D_4_SW34_OFFSET = 0;
        constexpr   int SWITCH_D_4_SW34_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_E_4
        constexpr  XDB::REG_ADDR_TYPE SWITCH_E_4 = 0x194;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW35_WE = 0x8000;
        constexpr   int SWITCH_E_4_SW35_WE_OFFSET = 15;
        constexpr   int SWITCH_E_4_SW35_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW35 = 0x4000;
        constexpr   int SWITCH_E_4_SW35_OFFSET = 14;
        constexpr   int SWITCH_E_4_SW35_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW36_WE = 0x2000;
        constexpr   int SWITCH_E_4_SW36_WE_OFFSET = 13;
        constexpr   int SWITCH_E_4_SW36_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW36 = 0x1000;
        constexpr   int SWITCH_E_4_SW36_OFFSET = 12;
        constexpr   int SWITCH_E_4_SW36_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW37_WE = 0x800;
        constexpr   int SWITCH_E_4_SW37_WE_OFFSET = 11;
        constexpr   int SWITCH_E_4_SW37_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW37 = 0x400;
        constexpr   int SWITCH_E_4_SW37_OFFSET = 10;
        constexpr   int SWITCH_E_4_SW37_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW38_WE = 0x200;
        constexpr   int SWITCH_E_4_SW38_WE_OFFSET = 9;
        constexpr   int SWITCH_E_4_SW38_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW38 = 0x100;
        constexpr   int SWITCH_E_4_SW38_OFFSET = 8;
        constexpr   int SWITCH_E_4_SW38_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW07_WE = 0x80;
        constexpr   int SWITCH_E_4_SW07_WE_OFFSET = 7;
        constexpr   int SWITCH_E_4_SW07_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW07 = 0x40;
        constexpr   int SWITCH_E_4_SW07_OFFSET = 6;
        constexpr   int SWITCH_E_4_SW07_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW06_WE = 0x20;
        constexpr   int SWITCH_E_4_SW06_WE_OFFSET = 5;
        constexpr   int SWITCH_E_4_SW06_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW06 = 0x10;
        constexpr   int SWITCH_E_4_SW06_OFFSET = 4;
        constexpr   int SWITCH_E_4_SW06_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW05_WE = 0x8;
        constexpr   int SWITCH_E_4_SW05_WE_OFFSET = 3;
        constexpr   int SWITCH_E_4_SW05_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW05 = 0x4;
        constexpr   int SWITCH_E_4_SW05_OFFSET = 2;
        constexpr   int SWITCH_E_4_SW05_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW03_WE = 0x2;
        constexpr   int SWITCH_E_4_SW03_WE_OFFSET = 1;
        constexpr   int SWITCH_E_4_SW03_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_4_SW03 = 0x1;
        constexpr   int SWITCH_E_4_SW03_OFFSET = 0;
        constexpr   int SWITCH_E_4_SW03_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_F_4
        constexpr  XDB::REG_ADDR_TYPE SWITCH_F_4 = 0x195;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SWF_3_WE = 0x2000;
        constexpr   int SWITCH_F_4_SWF_3_WE_OFFSET = 13;
        constexpr   int SWITCH_F_4_SWF_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SW39_V1 = 0x1000;
        constexpr   int SWITCH_F_4_SW39_V1_OFFSET = 12;
        constexpr   int SWITCH_F_4_SW39_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SW40_V1 = 0x800;
        constexpr   int SWITCH_F_4_SW40_V1_OFFSET = 11;
        constexpr   int SWITCH_F_4_SW40_V1_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SWF_2_WE = 0x400;
        constexpr   int SWITCH_F_4_SWF_2_WE_OFFSET = 10;
        constexpr   int SWITCH_F_4_SWF_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SW39_V2 = 0x200;
        constexpr   int SWITCH_F_4_SW39_V2_OFFSET = 9;
        constexpr   int SWITCH_F_4_SW39_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SW40_V2 = 0x100;
        constexpr   int SWITCH_F_4_SW40_V2_OFFSET = 8;
        constexpr   int SWITCH_F_4_SW40_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SWF_1_WE = 0x80;
        constexpr   int SWITCH_F_4_SWF_1_WE_OFFSET = 7;
        constexpr   int SWITCH_F_4_SWF_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SW43 = 0x40;
        constexpr   int SWITCH_F_4_SW43_OFFSET = 6;
        constexpr   int SWITCH_F_4_SW43_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SW44 = 0x20;
        constexpr   int SWITCH_F_4_SW44_OFFSET = 5;
        constexpr   int SWITCH_F_4_SW44_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SW45 = 0x10;
        constexpr   int SWITCH_F_4_SW45_OFFSET = 4;
        constexpr   int SWITCH_F_4_SW45_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SWF_0_WE = 0x8;
        constexpr   int SWITCH_F_4_SWF_0_WE_OFFSET = 3;
        constexpr   int SWITCH_F_4_SWF_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SW46 = 0x4;
        constexpr   int SWITCH_F_4_SW46_OFFSET = 2;
        constexpr   int SWITCH_F_4_SW46_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SW47 = 0x2;
        constexpr   int SWITCH_F_4_SW47_OFFSET = 1;
        constexpr   int SWITCH_F_4_SW47_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_4_SW48 = 0x1;
        constexpr   int SWITCH_F_4_SW48_OFFSET = 0;
        constexpr   int SWITCH_F_4_SW48_RESET = 0x1;
        // Definitions for P_RFP::SWITCH_G_4
        constexpr  XDB::REG_ADDR_TYPE SWITCH_G_4 = 0x196;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_4_SW49_WE = 0x10;
        constexpr   int SWITCH_G_4_SW49_WE_OFFSET = 4;
        constexpr   int SWITCH_G_4_SW49_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_4_SW49 = 0x8;
        constexpr   int SWITCH_G_4_SW49_OFFSET = 3;
        constexpr   int SWITCH_G_4_SW49_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_4_SWF_2_WE = 0x4;
        constexpr   int SWITCH_G_4_SWF_2_WE_OFFSET = 2;
        constexpr   int SWITCH_G_4_SWF_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_4_SW50 = 0x2;
        constexpr   int SWITCH_G_4_SW50_OFFSET = 1;
        constexpr   int SWITCH_G_4_SW50_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_4_SW51 = 0x1;
        constexpr   int SWITCH_G_4_SW51_OFFSET = 0;
        constexpr   int SWITCH_G_4_SW51_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_H_4
        constexpr  XDB::REG_ADDR_TYPE SWITCH_H_4 = 0x197;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_4_SWH_3_WE = 0x8000;
        constexpr   int SWITCH_H_4_SWH_3_WE_OFFSET = 15;
        constexpr   int SWITCH_H_4_SWH_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_4_SW56_V3 = 0x4000;
        constexpr   int SWITCH_H_4_SW56_V3_OFFSET = 14;
        constexpr   int SWITCH_H_4_SW56_V3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_4_SW58_V3 = 0x2000;
        constexpr   int SWITCH_H_4_SW58_V3_OFFSET = 13;
        constexpr   int SWITCH_H_4_SW58_V3_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_4_SWH_2_WE = 0x1000;
        constexpr   int SWITCH_H_4_SWH_2_WE_OFFSET = 12;
        constexpr   int SWITCH_H_4_SWH_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_4_SW13_V3 = 0x800;
        constexpr   int SWITCH_H_4_SW13_V3_OFFSET = 11;
        constexpr   int SWITCH_H_4_SW13_V3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_4_SW14_V3 = 0x400;
        constexpr   int SWITCH_H_4_SW14_V3_OFFSET = 10;
        constexpr   int SWITCH_H_4_SW14_V3_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_4_SWH_1_WE = 0x200;
        constexpr   int SWITCH_H_4_SWH_1_WE_OFFSET = 9;
        constexpr   int SWITCH_H_4_SWH_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_4_SW58_V1 = 0x100;
        constexpr   int SWITCH_H_4_SW58_V1_OFFSET = 8;
        constexpr   int SWITCH_H_4_SW58_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_4_SW56_V1 = 0x80;
        constexpr   int SWITCH_H_4_SW56_V1_OFFSET = 7;
        constexpr   int SWITCH_H_4_SW56_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_4_SW56_V2 = 0x40;
        constexpr   int SWITCH_H_4_SW56_V2_OFFSET = 6;
        constexpr   int SWITCH_H_4_SW56_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_4_SW58_V2 = 0x20;
        constexpr   int SWITCH_H_4_SW58_V2_OFFSET = 5;
        constexpr   int SWITCH_H_4_SW58_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_4_SWH_0_WE = 0x10;
        constexpr   int SWITCH_H_4_SWH_0_WE_OFFSET = 4;
        constexpr   int SWITCH_H_4_SWH_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_4_SW13_V2 = 0x8;
        constexpr   int SWITCH_H_4_SW13_V2_OFFSET = 3;
        constexpr   int SWITCH_H_4_SW13_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_4_SW13_V1 = 0x4;
        constexpr   int SWITCH_H_4_SW13_V1_OFFSET = 2;
        constexpr   int SWITCH_H_4_SW13_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_4_SW14_V2 = 0x2;
        constexpr   int SWITCH_H_4_SW14_V2_OFFSET = 1;
        constexpr   int SWITCH_H_4_SW14_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_4_SW14_V1 = 0x1;
        constexpr   int SWITCH_H_4_SW14_V1_OFFSET = 0;
        constexpr   int SWITCH_H_4_SW14_V1_RESET = 0x1;
        // Definitions for P_RFP::DIGIPOT0_4
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT0_4 = 0x198;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_4_DP0_RDACBIT = 0x200;
        constexpr   int DIGIPOT0_4_DP0_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT0_4_DP0_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_4_DP0_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT0_4_DP0_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT0_4_DP0_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_4_DP0_SCALE = 0xff;
        constexpr   int DIGIPOT0_4_DP0_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT0_4_DP0_SCALE_RESET = 0x0;
        // Definitions for P_RFP::DIGIPOT1_4
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT1_4 = 0x199;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_4_DP1_RDACBIT = 0x200;
        constexpr   int DIGIPOT1_4_DP1_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT1_4_DP1_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_4_DP1_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT1_4_DP1_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT1_4_DP1_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_4_DP1_SCALE = 0xff;
        constexpr   int DIGIPOT1_4_DP1_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT1_4_DP1_SCALE_RESET = 0x0;
        // Definitions for P_RFP::ANA_MUX_4
        constexpr  XDB::REG_ADDR_TYPE ANA_MUX_4 = 0x19a;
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
        // Definitions for P_RFP::P_P11P5_SW_CTRL_4
        constexpr  XDB::REG_ADDR_TYPE P_P11P5_SW_CTRL_4 = 0x19b;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_4_P11P5_WE = 0x2;
        constexpr   int P_P11P5_SW_CTRL_4_P11P5_WE_OFFSET = 1;
        constexpr   int P_P11P5_SW_CTRL_4_P11P5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_4_P11P5 = 0x1;
        constexpr   int P_P11P5_SW_CTRL_4_P11P5_OFFSET = 0;
        constexpr   int P_P11P5_SW_CTRL_4_P11P5_RESET = 0x0;
      // End Module P
      // Begin Module PD
        // Definitions for PD_RFC::TEST_5
        constexpr  XDB::REG_ADDR_TYPE TEST_5 = 0x1a0;
        constexpr   XDB::REG_MASK_TYPE TEST_5_TEST = 0xffff;
        constexpr   int TEST_5_TEST_OFFSET = 0;
        constexpr   int TEST_5_TEST_RESET = 0x0;
        // Definitions for PD_RFC::REV_RESET_5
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
        constexpr   XDB::REG_MASK_TYPE REV_RESET_5_MODREV = 0x700;
        constexpr   int REV_RESET_5_MODREV_OFFSET = 8;
        constexpr   int REV_RESET_5_MODREV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_5_REV = 0xff;
        constexpr   int REV_RESET_5_REV_OFFSET = 0;
        constexpr   int REV_RESET_5_REV_RESET = 0x0;
        // Definitions for PD_RFC::UFM_SETUP_5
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
        // Definitions for PD_RFC::UFM_WDAT_5
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_5 = 0x1a3;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_5_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_5_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_5_UFM_WDAT_RESET = 0x0;
        // Definitions for PD_RFC::UFM_RDAT_5
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_5 = 0x1a4;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_5_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_5_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_5_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for PD_RFC::ATTEN_5
        constexpr  XDB::REG_ADDR_TYPE ATTEN_5 = 0x1a5;
        constexpr   XDB::REG_MASK_TYPE ATTEN_5_ATEN_LE = 0x2000;
        constexpr   int ATTEN_5_ATEN_LE_OFFSET = 13;
        constexpr   int ATTEN_5_ATEN_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_5_ATEN_SEL_WE = 0x1000;
        constexpr   int ATTEN_5_ATEN_SEL_WE_OFFSET = 12;
        constexpr   int ATTEN_5_ATEN_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_5_ATEN_SEL = 0xf00;
        constexpr   int ATTEN_5_ATEN_SEL_OFFSET = 8;
        constexpr   int ATTEN_5_ATEN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_5_ATEN_DAT_WE = 0x80;
        constexpr   int ATTEN_5_ATEN_DAT_WE_OFFSET = 7;
        constexpr   int ATTEN_5_ATEN_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_5_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_5_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_5_ATEN_DAT_RESET = 0x0;
        // Definitions for PD_RFC::DET_ENA_5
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
        // Definitions for PD_RFC::PWR_ENA_5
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
        // Definitions for PD_RFC::ADC_CONF_5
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
        // Definitions for PD_RFC::ADC_DAT_5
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
        // Definitions for PD_RFC::INVENTORY_5
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_5 = 0x1bf;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_5_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_5_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_5_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_5_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_5_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_5_EEROM_SDA_RESET = 0x0;
      // End Module PD
      // Begin Module P
        // Definitions for P_RFP::SWITCH_A_5
        constexpr  XDB::REG_ADDR_TYPE SWITCH_A_5 = 0x1b0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_5_NOISE_ON_WE = 0x200;
        constexpr   int SWITCH_A_5_NOISE_ON_WE_OFFSET = 9;
        constexpr   int SWITCH_A_5_NOISE_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_5_NOISE_ON = 0x100;
        constexpr   int SWITCH_A_5_NOISE_ON_OFFSET = 8;
        constexpr   int SWITCH_A_5_NOISE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_5_SWA_1_WE = 0x80;
        constexpr   int SWITCH_A_5_SWA_1_WE_OFFSET = 7;
        constexpr   int SWITCH_A_5_SWA_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_5_SW01 = 0x40;
        constexpr   int SWITCH_A_5_SW01_OFFSET = 6;
        constexpr   int SWITCH_A_5_SW01_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_5_SW15 = 0x20;
        constexpr   int SWITCH_A_5_SW15_OFFSET = 5;
        constexpr   int SWITCH_A_5_SW15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_5_SW16 = 0x10;
        constexpr   int SWITCH_A_5_SW16_OFFSET = 4;
        constexpr   int SWITCH_A_5_SW16_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_5_SWA_0_WE = 0x8;
        constexpr   int SWITCH_A_5_SWA_0_WE_OFFSET = 3;
        constexpr   int SWITCH_A_5_SWA_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_5_SW10 = 0x4;
        constexpr   int SWITCH_A_5_SW10_OFFSET = 2;
        constexpr   int SWITCH_A_5_SW10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_5_SW17 = 0x2;
        constexpr   int SWITCH_A_5_SW17_OFFSET = 1;
        constexpr   int SWITCH_A_5_SW17_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_5_SW18 = 0x1;
        constexpr   int SWITCH_A_5_SW18_OFFSET = 0;
        constexpr   int SWITCH_A_5_SW18_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_B_5
        constexpr  XDB::REG_ADDR_TYPE SWITCH_B_5 = 0x1b1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_5_GRP_WE = 0x800;
        constexpr   int SWITCH_B_5_GRP_WE_OFFSET = 11;
        constexpr   int SWITCH_B_5_GRP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_5_SW11 = 0x400;
        constexpr   int SWITCH_B_5_SW11_OFFSET = 10;
        constexpr   int SWITCH_B_5_SW11_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_5_SW12 = 0x200;
        constexpr   int SWITCH_B_5_SW12_OFFSET = 9;
        constexpr   int SWITCH_B_5_SW12_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_5_SW19 = 0x100;
        constexpr   int SWITCH_B_5_SW19_OFFSET = 8;
        constexpr   int SWITCH_B_5_SW19_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_5_SW09_WE = 0x80;
        constexpr   int SWITCH_B_5_SW09_WE_OFFSET = 7;
        constexpr   int SWITCH_B_5_SW09_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_5_SW09 = 0x40;
        constexpr   int SWITCH_B_5_SW09_OFFSET = 6;
        constexpr   int SWITCH_B_5_SW09_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_5_SW02_WE = 0x20;
        constexpr   int SWITCH_B_5_SW02_WE_OFFSET = 5;
        constexpr   int SWITCH_B_5_SW02_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_5_SW02 = 0x10;
        constexpr   int SWITCH_B_5_SW02_OFFSET = 4;
        constexpr   int SWITCH_B_5_SW02_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_5_SW08_WE = 0x8;
        constexpr   int SWITCH_B_5_SW08_WE_OFFSET = 3;
        constexpr   int SWITCH_B_5_SW08_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_5_SW08 = 0x4;
        constexpr   int SWITCH_B_5_SW08_OFFSET = 2;
        constexpr   int SWITCH_B_5_SW08_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_5_SW04_WE = 0x2;
        constexpr   int SWITCH_B_5_SW04_WE_OFFSET = 1;
        constexpr   int SWITCH_B_5_SW04_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_5_SW04 = 0x1;
        constexpr   int SWITCH_B_5_SW04_OFFSET = 0;
        constexpr   int SWITCH_B_5_SW04_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_C_5
        constexpr  XDB::REG_ADDR_TYPE SWITCH_C_5 = 0x1b2;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_5_SWC_3_WE = 0x8000;
        constexpr   int SWITCH_C_5_SWC_3_WE_OFFSET = 15;
        constexpr   int SWITCH_C_5_SWC_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_5_SW20 = 0x4000;
        constexpr   int SWITCH_C_5_SW20_OFFSET = 14;
        constexpr   int SWITCH_C_5_SW20_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_5_SW21 = 0x2000;
        constexpr   int SWITCH_C_5_SW21_OFFSET = 13;
        constexpr   int SWITCH_C_5_SW21_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_5_SW22 = 0x1000;
        constexpr   int SWITCH_C_5_SW22_OFFSET = 12;
        constexpr   int SWITCH_C_5_SW22_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_5_SWC_2_WE = 0x800;
        constexpr   int SWITCH_C_5_SWC_2_WE_OFFSET = 11;
        constexpr   int SWITCH_C_5_SWC_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_5_SW23 = 0x400;
        constexpr   int SWITCH_C_5_SW23_OFFSET = 10;
        constexpr   int SWITCH_C_5_SW23_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_5_SW24 = 0x200;
        constexpr   int SWITCH_C_5_SW24_OFFSET = 9;
        constexpr   int SWITCH_C_5_SW24_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_5_SW25 = 0x100;
        constexpr   int SWITCH_C_5_SW25_OFFSET = 8;
        constexpr   int SWITCH_C_5_SW25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_5_SWC_1_WE = 0x80;
        constexpr   int SWITCH_C_5_SWC_1_WE_OFFSET = 7;
        constexpr   int SWITCH_C_5_SWC_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_5_SW26 = 0x40;
        constexpr   int SWITCH_C_5_SW26_OFFSET = 6;
        constexpr   int SWITCH_C_5_SW26_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_5_SW27 = 0x20;
        constexpr   int SWITCH_C_5_SW27_OFFSET = 5;
        constexpr   int SWITCH_C_5_SW27_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_5_SW28 = 0x10;
        constexpr   int SWITCH_C_5_SW28_OFFSET = 4;
        constexpr   int SWITCH_C_5_SW28_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_5_SWC_0_WE = 0x8;
        constexpr   int SWITCH_C_5_SWC_0_WE_OFFSET = 3;
        constexpr   int SWITCH_C_5_SWC_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_5_SW29 = 0x4;
        constexpr   int SWITCH_C_5_SW29_OFFSET = 2;
        constexpr   int SWITCH_C_5_SW29_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_5_SW30 = 0x2;
        constexpr   int SWITCH_C_5_SW30_OFFSET = 1;
        constexpr   int SWITCH_C_5_SW30_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_5_SW31 = 0x1;
        constexpr   int SWITCH_C_5_SW31_OFFSET = 0;
        constexpr   int SWITCH_C_5_SW31_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_D_5
        constexpr  XDB::REG_ADDR_TYPE SWITCH_D_5 = 0x1b3;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_5_SW32_WE = 0x20;
        constexpr   int SWITCH_D_5_SW32_WE_OFFSET = 5;
        constexpr   int SWITCH_D_5_SW32_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_5_SW32 = 0x10;
        constexpr   int SWITCH_D_5_SW32_OFFSET = 4;
        constexpr   int SWITCH_D_5_SW32_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_5_SW33_WE = 0x8;
        constexpr   int SWITCH_D_5_SW33_WE_OFFSET = 3;
        constexpr   int SWITCH_D_5_SW33_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_5_SW33 = 0x4;
        constexpr   int SWITCH_D_5_SW33_OFFSET = 2;
        constexpr   int SWITCH_D_5_SW33_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_5_SW34_WE = 0x2;
        constexpr   int SWITCH_D_5_SW34_WE_OFFSET = 1;
        constexpr   int SWITCH_D_5_SW34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_5_SW34 = 0x1;
        constexpr   int SWITCH_D_5_SW34_OFFSET = 0;
        constexpr   int SWITCH_D_5_SW34_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_E_5
        constexpr  XDB::REG_ADDR_TYPE SWITCH_E_5 = 0x1b4;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_5_SW35_WE = 0x8000;
        constexpr   int SWITCH_E_5_SW35_WE_OFFSET = 15;
        constexpr   int SWITCH_E_5_SW35_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_5_SW35 = 0x4000;
        constexpr   int SWITCH_E_5_SW35_OFFSET = 14;
        constexpr   int SWITCH_E_5_SW35_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_5_SW36_WE = 0x2000;
        constexpr   int SWITCH_E_5_SW36_WE_OFFSET = 13;
        constexpr   int SWITCH_E_5_SW36_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_5_SW36 = 0x1000;
        constexpr   int SWITCH_E_5_SW36_OFFSET = 12;
        constexpr   int SWITCH_E_5_SW36_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_5_SW37_WE = 0x800;
        constexpr   int SWITCH_E_5_SW37_WE_OFFSET = 11;
        constexpr   int SWITCH_E_5_SW37_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_5_SW37 = 0x400;
        constexpr   int SWITCH_E_5_SW37_OFFSET = 10;
        constexpr   int SWITCH_E_5_SW37_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_5_SW38_WE = 0x200;
        constexpr   int SWITCH_E_5_SW38_WE_OFFSET = 9;
        constexpr   int SWITCH_E_5_SW38_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_5_SW38 = 0x100;
        constexpr   int SWITCH_E_5_SW38_OFFSET = 8;
        constexpr   int SWITCH_E_5_SW38_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_5_SW07_WE = 0x80;
        constexpr   int SWITCH_E_5_SW07_WE_OFFSET = 7;
        constexpr   int SWITCH_E_5_SW07_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_5_SW07 = 0x40;
        constexpr   int SWITCH_E_5_SW07_OFFSET = 6;
        constexpr   int SWITCH_E_5_SW07_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_5_SW06_WE = 0x20;
        constexpr   int SWITCH_E_5_SW06_WE_OFFSET = 5;
        constexpr   int SWITCH_E_5_SW06_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_5_SW06 = 0x10;
        constexpr   int SWITCH_E_5_SW06_OFFSET = 4;
        constexpr   int SWITCH_E_5_SW06_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_5_SW05_WE = 0x8;
        constexpr   int SWITCH_E_5_SW05_WE_OFFSET = 3;
        constexpr   int SWITCH_E_5_SW05_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_5_SW05 = 0x4;
        constexpr   int SWITCH_E_5_SW05_OFFSET = 2;
        constexpr   int SWITCH_E_5_SW05_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_5_SW03_WE = 0x2;
        constexpr   int SWITCH_E_5_SW03_WE_OFFSET = 1;
        constexpr   int SWITCH_E_5_SW03_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_5_SW03 = 0x1;
        constexpr   int SWITCH_E_5_SW03_OFFSET = 0;
        constexpr   int SWITCH_E_5_SW03_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_F_5
        constexpr  XDB::REG_ADDR_TYPE SWITCH_F_5 = 0x1b5;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_5_SWF_3_WE = 0x2000;
        constexpr   int SWITCH_F_5_SWF_3_WE_OFFSET = 13;
        constexpr   int SWITCH_F_5_SWF_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_5_SW39_V1 = 0x1000;
        constexpr   int SWITCH_F_5_SW39_V1_OFFSET = 12;
        constexpr   int SWITCH_F_5_SW39_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_5_SW40_V1 = 0x800;
        constexpr   int SWITCH_F_5_SW40_V1_OFFSET = 11;
        constexpr   int SWITCH_F_5_SW40_V1_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_5_SWF_2_WE = 0x400;
        constexpr   int SWITCH_F_5_SWF_2_WE_OFFSET = 10;
        constexpr   int SWITCH_F_5_SWF_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_5_SW39_V2 = 0x200;
        constexpr   int SWITCH_F_5_SW39_V2_OFFSET = 9;
        constexpr   int SWITCH_F_5_SW39_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_5_SW40_V2 = 0x100;
        constexpr   int SWITCH_F_5_SW40_V2_OFFSET = 8;
        constexpr   int SWITCH_F_5_SW40_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_5_SWF_1_WE = 0x80;
        constexpr   int SWITCH_F_5_SWF_1_WE_OFFSET = 7;
        constexpr   int SWITCH_F_5_SWF_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_5_SW43 = 0x40;
        constexpr   int SWITCH_F_5_SW43_OFFSET = 6;
        constexpr   int SWITCH_F_5_SW43_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_5_SW44 = 0x20;
        constexpr   int SWITCH_F_5_SW44_OFFSET = 5;
        constexpr   int SWITCH_F_5_SW44_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_5_SW45 = 0x10;
        constexpr   int SWITCH_F_5_SW45_OFFSET = 4;
        constexpr   int SWITCH_F_5_SW45_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_5_SWF_0_WE = 0x8;
        constexpr   int SWITCH_F_5_SWF_0_WE_OFFSET = 3;
        constexpr   int SWITCH_F_5_SWF_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_5_SW46 = 0x4;
        constexpr   int SWITCH_F_5_SW46_OFFSET = 2;
        constexpr   int SWITCH_F_5_SW46_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_5_SW47 = 0x2;
        constexpr   int SWITCH_F_5_SW47_OFFSET = 1;
        constexpr   int SWITCH_F_5_SW47_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_5_SW48 = 0x1;
        constexpr   int SWITCH_F_5_SW48_OFFSET = 0;
        constexpr   int SWITCH_F_5_SW48_RESET = 0x1;
        // Definitions for P_RFP::SWITCH_G_5
        constexpr  XDB::REG_ADDR_TYPE SWITCH_G_5 = 0x1b6;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_5_SW49_WE = 0x10;
        constexpr   int SWITCH_G_5_SW49_WE_OFFSET = 4;
        constexpr   int SWITCH_G_5_SW49_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_5_SW49 = 0x8;
        constexpr   int SWITCH_G_5_SW49_OFFSET = 3;
        constexpr   int SWITCH_G_5_SW49_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_5_SWF_2_WE = 0x4;
        constexpr   int SWITCH_G_5_SWF_2_WE_OFFSET = 2;
        constexpr   int SWITCH_G_5_SWF_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_5_SW50 = 0x2;
        constexpr   int SWITCH_G_5_SW50_OFFSET = 1;
        constexpr   int SWITCH_G_5_SW50_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_5_SW51 = 0x1;
        constexpr   int SWITCH_G_5_SW51_OFFSET = 0;
        constexpr   int SWITCH_G_5_SW51_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_H_5
        constexpr  XDB::REG_ADDR_TYPE SWITCH_H_5 = 0x1b7;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_5_SWH_3_WE = 0x8000;
        constexpr   int SWITCH_H_5_SWH_3_WE_OFFSET = 15;
        constexpr   int SWITCH_H_5_SWH_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_5_SW56_V3 = 0x4000;
        constexpr   int SWITCH_H_5_SW56_V3_OFFSET = 14;
        constexpr   int SWITCH_H_5_SW56_V3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_5_SW58_V3 = 0x2000;
        constexpr   int SWITCH_H_5_SW58_V3_OFFSET = 13;
        constexpr   int SWITCH_H_5_SW58_V3_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_5_SWH_2_WE = 0x1000;
        constexpr   int SWITCH_H_5_SWH_2_WE_OFFSET = 12;
        constexpr   int SWITCH_H_5_SWH_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_5_SW13_V3 = 0x800;
        constexpr   int SWITCH_H_5_SW13_V3_OFFSET = 11;
        constexpr   int SWITCH_H_5_SW13_V3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_5_SW14_V3 = 0x400;
        constexpr   int SWITCH_H_5_SW14_V3_OFFSET = 10;
        constexpr   int SWITCH_H_5_SW14_V3_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_5_SWH_1_WE = 0x200;
        constexpr   int SWITCH_H_5_SWH_1_WE_OFFSET = 9;
        constexpr   int SWITCH_H_5_SWH_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_5_SW58_V1 = 0x100;
        constexpr   int SWITCH_H_5_SW58_V1_OFFSET = 8;
        constexpr   int SWITCH_H_5_SW58_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_5_SW56_V1 = 0x80;
        constexpr   int SWITCH_H_5_SW56_V1_OFFSET = 7;
        constexpr   int SWITCH_H_5_SW56_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_5_SW56_V2 = 0x40;
        constexpr   int SWITCH_H_5_SW56_V2_OFFSET = 6;
        constexpr   int SWITCH_H_5_SW56_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_5_SW58_V2 = 0x20;
        constexpr   int SWITCH_H_5_SW58_V2_OFFSET = 5;
        constexpr   int SWITCH_H_5_SW58_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_5_SWH_0_WE = 0x10;
        constexpr   int SWITCH_H_5_SWH_0_WE_OFFSET = 4;
        constexpr   int SWITCH_H_5_SWH_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_5_SW13_V2 = 0x8;
        constexpr   int SWITCH_H_5_SW13_V2_OFFSET = 3;
        constexpr   int SWITCH_H_5_SW13_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_5_SW13_V1 = 0x4;
        constexpr   int SWITCH_H_5_SW13_V1_OFFSET = 2;
        constexpr   int SWITCH_H_5_SW13_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_5_SW14_V2 = 0x2;
        constexpr   int SWITCH_H_5_SW14_V2_OFFSET = 1;
        constexpr   int SWITCH_H_5_SW14_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_5_SW14_V1 = 0x1;
        constexpr   int SWITCH_H_5_SW14_V1_OFFSET = 0;
        constexpr   int SWITCH_H_5_SW14_V1_RESET = 0x1;
        // Definitions for P_RFP::DIGIPOT0_5
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT0_5 = 0x1b8;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_5_DP0_RDACBIT = 0x200;
        constexpr   int DIGIPOT0_5_DP0_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT0_5_DP0_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_5_DP0_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT0_5_DP0_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT0_5_DP0_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_5_DP0_SCALE = 0xff;
        constexpr   int DIGIPOT0_5_DP0_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT0_5_DP0_SCALE_RESET = 0x0;
        // Definitions for P_RFP::DIGIPOT1_5
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT1_5 = 0x1b9;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_5_DP1_RDACBIT = 0x200;
        constexpr   int DIGIPOT1_5_DP1_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT1_5_DP1_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_5_DP1_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT1_5_DP1_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT1_5_DP1_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_5_DP1_SCALE = 0xff;
        constexpr   int DIGIPOT1_5_DP1_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT1_5_DP1_SCALE_RESET = 0x0;
        // Definitions for P_RFP::ANA_MUX_5
        constexpr  XDB::REG_ADDR_TYPE ANA_MUX_5 = 0x1ba;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_5_ANAMUX_C_WE = 0x4000;
        constexpr   int ANA_MUX_5_ANAMUX_C_WE_OFFSET = 14;
        constexpr   int ANA_MUX_5_ANAMUX_C_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_5_ANAMUX_EN_C = 0x2000;
        constexpr   int ANA_MUX_5_ANAMUX_EN_C_OFFSET = 13;
        constexpr   int ANA_MUX_5_ANAMUX_EN_C_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_5_ANAMUX_A_C = 0x1c00;
        constexpr   int ANA_MUX_5_ANAMUX_A_C_OFFSET = 10;
        constexpr   int ANA_MUX_5_ANAMUX_A_C_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_5_ANAMUX_B_WE = 0x200;
        constexpr   int ANA_MUX_5_ANAMUX_B_WE_OFFSET = 9;
        constexpr   int ANA_MUX_5_ANAMUX_B_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_5_ANAMUX_EN_B = 0x100;
        constexpr   int ANA_MUX_5_ANAMUX_EN_B_OFFSET = 8;
        constexpr   int ANA_MUX_5_ANAMUX_EN_B_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE ANA_MUX_5_ANAMUX_A_B = 0xe0;
        constexpr   int ANA_MUX_5_ANAMUX_A_B_OFFSET = 5;
        constexpr   int ANA_MUX_5_ANAMUX_A_B_RESET = 0x0;
        // Definitions for P_RFP::P_P11P5_SW_CTRL_5
        constexpr  XDB::REG_ADDR_TYPE P_P11P5_SW_CTRL_5 = 0x1bb;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_5_P11P5_WE = 0x2;
        constexpr   int P_P11P5_SW_CTRL_5_P11P5_WE_OFFSET = 1;
        constexpr   int P_P11P5_SW_CTRL_5_P11P5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_5_P11P5 = 0x1;
        constexpr   int P_P11P5_SW_CTRL_5_P11P5_OFFSET = 0;
        constexpr   int P_P11P5_SW_CTRL_5_P11P5_RESET = 0x0;
      // End Module P
      // Begin Module PD
        // Definitions for PD_RFC::TEST_6
        constexpr  XDB::REG_ADDR_TYPE TEST_6 = 0x1c0;
        constexpr   XDB::REG_MASK_TYPE TEST_6_TEST = 0xffff;
        constexpr   int TEST_6_TEST_OFFSET = 0;
        constexpr   int TEST_6_TEST_RESET = 0x0;
        // Definitions for PD_RFC::REV_RESET_6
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
        constexpr   XDB::REG_MASK_TYPE REV_RESET_6_MODREV = 0x700;
        constexpr   int REV_RESET_6_MODREV_OFFSET = 8;
        constexpr   int REV_RESET_6_MODREV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_6_REV = 0xff;
        constexpr   int REV_RESET_6_REV_OFFSET = 0;
        constexpr   int REV_RESET_6_REV_RESET = 0x0;
        // Definitions for PD_RFC::UFM_SETUP_6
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
        // Definitions for PD_RFC::UFM_WDAT_6
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_6 = 0x1c3;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_6_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_6_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_6_UFM_WDAT_RESET = 0x0;
        // Definitions for PD_RFC::UFM_RDAT_6
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_6 = 0x1c4;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_6_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_6_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_6_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for PD_RFC::ATTEN_6
        constexpr  XDB::REG_ADDR_TYPE ATTEN_6 = 0x1c5;
        constexpr   XDB::REG_MASK_TYPE ATTEN_6_ATEN_LE = 0x2000;
        constexpr   int ATTEN_6_ATEN_LE_OFFSET = 13;
        constexpr   int ATTEN_6_ATEN_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_6_ATEN_SEL_WE = 0x1000;
        constexpr   int ATTEN_6_ATEN_SEL_WE_OFFSET = 12;
        constexpr   int ATTEN_6_ATEN_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_6_ATEN_SEL = 0xf00;
        constexpr   int ATTEN_6_ATEN_SEL_OFFSET = 8;
        constexpr   int ATTEN_6_ATEN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_6_ATEN_DAT_WE = 0x80;
        constexpr   int ATTEN_6_ATEN_DAT_WE_OFFSET = 7;
        constexpr   int ATTEN_6_ATEN_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_6_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_6_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_6_ATEN_DAT_RESET = 0x0;
        // Definitions for PD_RFC::DET_ENA_6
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
        // Definitions for PD_RFC::PWR_ENA_6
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
        // Definitions for PD_RFC::ADC_CONF_6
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
        // Definitions for PD_RFC::ADC_DAT_6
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
        // Definitions for PD_RFC::INVENTORY_6
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_6 = 0x1df;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_6_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_6_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_6_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_6_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_6_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_6_EEROM_SDA_RESET = 0x0;
      // End Module PD
      // Begin Module D
        // Definitions for D_RFD::D_IN_MODE_6
        constexpr  XDB::REG_ADDR_TYPE D_IN_MODE_6 = 0x1cc;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_6_SW116_WE = 0x80;
        constexpr   int D_IN_MODE_6_SW116_WE_OFFSET = 7;
        constexpr   int D_IN_MODE_6_SW116_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_6_SW116 = 0x40;
        constexpr   int D_IN_MODE_6_SW116_OFFSET = 6;
        constexpr   int D_IN_MODE_6_SW116_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_6_SW115_WE = 0x20;
        constexpr   int D_IN_MODE_6_SW115_WE_OFFSET = 5;
        constexpr   int D_IN_MODE_6_SW115_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_6_SW115 = 0x10;
        constexpr   int D_IN_MODE_6_SW115_OFFSET = 4;
        constexpr   int D_IN_MODE_6_SW115_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_6_SW112_WE = 0x8;
        constexpr   int D_IN_MODE_6_SW112_WE_OFFSET = 3;
        constexpr   int D_IN_MODE_6_SW112_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_6_SW112 = 0x4;
        constexpr   int D_IN_MODE_6_SW112_OFFSET = 2;
        constexpr   int D_IN_MODE_6_SW112_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_6_SW111_WE = 0x2;
        constexpr   int D_IN_MODE_6_SW111_WE_OFFSET = 1;
        constexpr   int D_IN_MODE_6_SW111_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_6_SW111 = 0x1;
        constexpr   int D_IN_MODE_6_SW111_OFFSET = 0;
        constexpr   int D_IN_MODE_6_SW111_RESET = 0x0;
        // Definitions for D_RFD::D_OUT_MODE1_6
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE1_6 = 0x1cd;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_SW129_WE = 0x2000;
        constexpr   int D_OUT_MODE1_6_SW129_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE1_6_SW129_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_SW129 = 0x1000;
        constexpr   int D_OUT_MODE1_6_SW129_OFFSET = 12;
        constexpr   int D_OUT_MODE1_6_SW129_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_J1_WE = 0x800;
        constexpr   int D_OUT_MODE1_6_J1_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE1_6_J1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_SW125 = 0x400;
        constexpr   int D_OUT_MODE1_6_SW125_OFFSET = 10;
        constexpr   int D_OUT_MODE1_6_SW125_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_SW126 = 0x200;
        constexpr   int D_OUT_MODE1_6_SW126_OFFSET = 9;
        constexpr   int D_OUT_MODE1_6_SW126_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_SW128 = 0x100;
        constexpr   int D_OUT_MODE1_6_SW128_OFFSET = 8;
        constexpr   int D_OUT_MODE1_6_SW128_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_SW134_WE = 0x20;
        constexpr   int D_OUT_MODE1_6_SW134_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE1_6_SW134_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_SW134 = 0x10;
        constexpr   int D_OUT_MODE1_6_SW134_OFFSET = 4;
        constexpr   int D_OUT_MODE1_6_SW134_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_J2_WE = 0x8;
        constexpr   int D_OUT_MODE1_6_J2_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE1_6_J2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_SW130 = 0x4;
        constexpr   int D_OUT_MODE1_6_SW130_OFFSET = 2;
        constexpr   int D_OUT_MODE1_6_SW130_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_SW131 = 0x2;
        constexpr   int D_OUT_MODE1_6_SW131_OFFSET = 1;
        constexpr   int D_OUT_MODE1_6_SW131_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_6_SW133 = 0x1;
        constexpr   int D_OUT_MODE1_6_SW133_OFFSET = 0;
        constexpr   int D_OUT_MODE1_6_SW133_RESET = 0x0;
        // Definitions for D_RFD::D_OUT_MODE2_6
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE2_6 = 0x1ce;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_SW139_WE = 0x2000;
        constexpr   int D_OUT_MODE2_6_SW139_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE2_6_SW139_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_SW139 = 0x1000;
        constexpr   int D_OUT_MODE2_6_SW139_OFFSET = 12;
        constexpr   int D_OUT_MODE2_6_SW139_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_J3_WE = 0x800;
        constexpr   int D_OUT_MODE2_6_J3_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE2_6_J3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_SW135 = 0x400;
        constexpr   int D_OUT_MODE2_6_SW135_OFFSET = 10;
        constexpr   int D_OUT_MODE2_6_SW135_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_SW136 = 0x200;
        constexpr   int D_OUT_MODE2_6_SW136_OFFSET = 9;
        constexpr   int D_OUT_MODE2_6_SW136_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_SW138 = 0x100;
        constexpr   int D_OUT_MODE2_6_SW138_OFFSET = 8;
        constexpr   int D_OUT_MODE2_6_SW138_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_SW144_WE = 0x20;
        constexpr   int D_OUT_MODE2_6_SW144_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE2_6_SW144_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_SW144 = 0x10;
        constexpr   int D_OUT_MODE2_6_SW144_OFFSET = 4;
        constexpr   int D_OUT_MODE2_6_SW144_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_J4_WE = 0x8;
        constexpr   int D_OUT_MODE2_6_J4_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE2_6_J4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_SW140 = 0x4;
        constexpr   int D_OUT_MODE2_6_SW140_OFFSET = 2;
        constexpr   int D_OUT_MODE2_6_SW140_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_SW141 = 0x2;
        constexpr   int D_OUT_MODE2_6_SW141_OFFSET = 1;
        constexpr   int D_OUT_MODE2_6_SW141_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_6_SW143 = 0x1;
        constexpr   int D_OUT_MODE2_6_SW143_OFFSET = 0;
        constexpr   int D_OUT_MODE2_6_SW143_RESET = 0x0;
      // End Module D
      // Begin Module PD
        // Definitions for PD_RFC::TEST_7
        constexpr  XDB::REG_ADDR_TYPE TEST_7 = 0x1e0;
        constexpr   XDB::REG_MASK_TYPE TEST_7_TEST = 0xffff;
        constexpr   int TEST_7_TEST_OFFSET = 0;
        constexpr   int TEST_7_TEST_RESET = 0x0;
        // Definitions for PD_RFC::REV_RESET_7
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
        constexpr   XDB::REG_MASK_TYPE REV_RESET_7_MODREV = 0x700;
        constexpr   int REV_RESET_7_MODREV_OFFSET = 8;
        constexpr   int REV_RESET_7_MODREV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_7_REV = 0xff;
        constexpr   int REV_RESET_7_REV_OFFSET = 0;
        constexpr   int REV_RESET_7_REV_RESET = 0x0;
        // Definitions for PD_RFC::UFM_SETUP_7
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
        // Definitions for PD_RFC::UFM_WDAT_7
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT_7 = 0x1e3;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_7_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_7_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_7_UFM_WDAT_RESET = 0x0;
        // Definitions for PD_RFC::UFM_RDAT_7
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT_7 = 0x1e4;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_7_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_7_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_7_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for PD_RFC::ATTEN_7
        constexpr  XDB::REG_ADDR_TYPE ATTEN_7 = 0x1e5;
        constexpr   XDB::REG_MASK_TYPE ATTEN_7_ATEN_LE = 0x2000;
        constexpr   int ATTEN_7_ATEN_LE_OFFSET = 13;
        constexpr   int ATTEN_7_ATEN_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_7_ATEN_SEL_WE = 0x1000;
        constexpr   int ATTEN_7_ATEN_SEL_WE_OFFSET = 12;
        constexpr   int ATTEN_7_ATEN_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_7_ATEN_SEL = 0xf00;
        constexpr   int ATTEN_7_ATEN_SEL_OFFSET = 8;
        constexpr   int ATTEN_7_ATEN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_7_ATEN_DAT_WE = 0x80;
        constexpr   int ATTEN_7_ATEN_DAT_WE_OFFSET = 7;
        constexpr   int ATTEN_7_ATEN_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_7_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_7_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_7_ATEN_DAT_RESET = 0x0;
        // Definitions for PD_RFC::DET_ENA_7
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
        // Definitions for PD_RFC::PWR_ENA_7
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
        // Definitions for PD_RFC::ADC_CONF_7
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
        // Definitions for PD_RFC::ADC_DAT_7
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
        // Definitions for PD_RFC::INVENTORY_7
        constexpr  XDB::REG_ADDR_TYPE INVENTORY_7 = 0x1ff;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_7_EEPROM_SCL = 0x2;
        constexpr   int INVENTORY_7_EEPROM_SCL_OFFSET = 1;
        constexpr   int INVENTORY_7_EEPROM_SCL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE INVENTORY_7_EEROM_SDA = 0x1;
        constexpr   int INVENTORY_7_EEROM_SDA_OFFSET = 0;
        constexpr   int INVENTORY_7_EEROM_SDA_RESET = 0x0;
        // End Module PD
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("RF");
            // Module PD_BCAST
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_BCAST", ADC_CONF_BCAST, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_BCAST", ADC_DAT_BCAST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN_BCAST", ATTEN_BCAST, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ATTEN_BCAST_ATEN_SEL_WE), static_cast<unsigned int>(ATTEN_BCAST_ATEN_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_BCAST_ATEN_DAT_WE), static_cast<unsigned int>(ATTEN_BCAST_ATEN_DAT), static_cast<const char*>(0)));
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
            // Module D_BCAST
            myRegs.add(new XDB::RegisterInfo("D_IN_MODE_BCAST", D_IN_MODE_BCAST, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_IN_MODE_BCAST_SW116_WE), static_cast<unsigned int>(D_IN_MODE_BCAST_SW116),
                           "WE", static_cast<unsigned int>(D_IN_MODE_BCAST_SW115_WE), static_cast<unsigned int>(D_IN_MODE_BCAST_SW115),
                           "WE", static_cast<unsigned int>(D_IN_MODE_BCAST_SW112_WE), static_cast<unsigned int>(D_IN_MODE_BCAST_SW112),
                           "WE", static_cast<unsigned int>(D_IN_MODE_BCAST_SW111_WE), static_cast<unsigned int>(D_IN_MODE_BCAST_SW111), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE1_BCAST", D_OUT_MODE1_BCAST, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_BCAST_SW129_WE), static_cast<unsigned int>(D_OUT_MODE1_BCAST_SW129),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_BCAST_J1_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_BCAST_SW134_WE), static_cast<unsigned int>(D_OUT_MODE1_BCAST_SW134),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_BCAST_J2_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE2_BCAST", D_OUT_MODE2_BCAST, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_BCAST_SW139_WE), static_cast<unsigned int>(D_OUT_MODE2_BCAST_SW139),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_BCAST_J3_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_BCAST_SW144_WE), static_cast<unsigned int>(D_OUT_MODE2_BCAST_SW144),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_BCAST_J4_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            // Module P_BCAST
            myRegs.add(new XDB::RegisterInfo("ANA_MUX_BCAST", ANA_MUX_BCAST, 0, 0x7fe0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ANA_MUX_BCAST_ANAMUX_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(ANA_MUX_BCAST_ANAMUX_B_WE), static_cast<unsigned int>(0x1e0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT0_BCAST", DIGIPOT0_BCAST, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT1_BCAST", DIGIPOT1_BCAST, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("P_P11P5_SW_CTRL_BCAST", P_P11P5_SW_CTRL_BCAST, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(P_P11P5_SW_CTRL_BCAST_P11P5_WE), static_cast<unsigned int>(P_P11P5_SW_CTRL_BCAST_P11P5_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_A_BCAST", SWITCH_A_BCAST, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_A_BCAST_NOISE_ON_WE), static_cast<unsigned int>(SWITCH_A_BCAST_NOISE_ON),
                           "WE", static_cast<unsigned int>(SWITCH_A_BCAST_SWA_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(SWITCH_A_BCAST_SWA_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_B_BCAST", SWITCH_B_BCAST, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_B_BCAST_GRP_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_B_BCAST_SW09_WE), static_cast<unsigned int>(SWITCH_B_BCAST_SW09),
                           "WE", static_cast<unsigned int>(SWITCH_B_BCAST_SW02_WE), static_cast<unsigned int>(SWITCH_B_BCAST_SW02),
                           "WE", static_cast<unsigned int>(SWITCH_B_BCAST_SW08_WE), static_cast<unsigned int>(SWITCH_B_BCAST_SW08),
                           "WE", static_cast<unsigned int>(SWITCH_B_BCAST_SW04_WE), static_cast<unsigned int>(SWITCH_B_BCAST_SW04), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_C_BCAST", SWITCH_C_BCAST, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_C_BCAST_SWC_3_WE), static_cast<unsigned int>(0x7000),
                           "WE", static_cast<unsigned int>(SWITCH_C_BCAST_SWC_2_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_C_BCAST_SWC_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(SWITCH_C_BCAST_SWC_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_D_BCAST", SWITCH_D_BCAST, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_D_BCAST_SW32_WE), static_cast<unsigned int>(SWITCH_D_BCAST_SW32),
                           "WE", static_cast<unsigned int>(SWITCH_D_BCAST_SW33_WE), static_cast<unsigned int>(SWITCH_D_BCAST_SW33),
                           "WE", static_cast<unsigned int>(SWITCH_D_BCAST_SW34_WE), static_cast<unsigned int>(SWITCH_D_BCAST_SW34), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_E_BCAST", SWITCH_E_BCAST, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_E_BCAST_SW35_WE), static_cast<unsigned int>(SWITCH_E_BCAST_SW35),
                           "WE", static_cast<unsigned int>(SWITCH_E_BCAST_SW36_WE), static_cast<unsigned int>(SWITCH_E_BCAST_SW36),
                           "WE", static_cast<unsigned int>(SWITCH_E_BCAST_SW37_WE), static_cast<unsigned int>(SWITCH_E_BCAST_SW37),
                           "WE", static_cast<unsigned int>(SWITCH_E_BCAST_SW38_WE), static_cast<unsigned int>(SWITCH_E_BCAST_SW38),
                           "WE", static_cast<unsigned int>(SWITCH_E_BCAST_SW07_WE), static_cast<unsigned int>(SWITCH_E_BCAST_SW07),
                           "WE", static_cast<unsigned int>(SWITCH_E_BCAST_SW06_WE), static_cast<unsigned int>(SWITCH_E_BCAST_SW06),
                           "WE", static_cast<unsigned int>(SWITCH_E_BCAST_SW05_WE), static_cast<unsigned int>(SWITCH_E_BCAST_SW05),
                           "WE", static_cast<unsigned int>(SWITCH_E_BCAST_SW03_WE), static_cast<unsigned int>(SWITCH_E_BCAST_SW03), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_F_BCAST", SWITCH_F_BCAST, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_F_BCAST_SWF_3_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(SWITCH_F_BCAST_SWF_2_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(SWITCH_F_BCAST_SWF_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(SWITCH_F_BCAST_SWF_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_G_BCAST", SWITCH_G_BCAST, 0, 0x1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_G_BCAST_SW49_WE), static_cast<unsigned int>(SWITCH_G_BCAST_SW49),
                           "WE", static_cast<unsigned int>(SWITCH_G_BCAST_SWF_2_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_H_BCAST", SWITCH_H_BCAST, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_H_BCAST_SWH_3_WE), static_cast<unsigned int>(0x6000),
                           "WE", static_cast<unsigned int>(SWITCH_H_BCAST_SWH_2_WE), static_cast<unsigned int>(0xc00),
                           "WE", static_cast<unsigned int>(SWITCH_H_BCAST_SWH_1_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(SWITCH_H_BCAST_SWH_0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            // Module PD_0
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_0", ADC_CONF_0, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_0", ADC_DAT_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN_0", ATTEN_0, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ATTEN_0_ATEN_SEL_WE), static_cast<unsigned int>(ATTEN_0_ATEN_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_0_ATEN_DAT_WE), static_cast<unsigned int>(ATTEN_0_ATEN_DAT), static_cast<const char*>(0)));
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
            // Module D_0
            myRegs.add(new XDB::RegisterInfo("D_IN_MODE_0", D_IN_MODE_0, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_IN_MODE_0_SW116_WE), static_cast<unsigned int>(D_IN_MODE_0_SW116),
                           "WE", static_cast<unsigned int>(D_IN_MODE_0_SW115_WE), static_cast<unsigned int>(D_IN_MODE_0_SW115),
                           "WE", static_cast<unsigned int>(D_IN_MODE_0_SW112_WE), static_cast<unsigned int>(D_IN_MODE_0_SW112),
                           "WE", static_cast<unsigned int>(D_IN_MODE_0_SW111_WE), static_cast<unsigned int>(D_IN_MODE_0_SW111), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE1_0", D_OUT_MODE1_0, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_0_SW129_WE), static_cast<unsigned int>(D_OUT_MODE1_0_SW129),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_0_J1_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_0_SW134_WE), static_cast<unsigned int>(D_OUT_MODE1_0_SW134),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_0_J2_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE2_0", D_OUT_MODE2_0, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_0_SW139_WE), static_cast<unsigned int>(D_OUT_MODE2_0_SW139),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_0_J3_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_0_SW144_WE), static_cast<unsigned int>(D_OUT_MODE2_0_SW144),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_0_J4_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            // Module PD_1
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_1", ADC_CONF_1, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_1", ADC_DAT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN_1", ATTEN_1, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ATTEN_1_ATEN_SEL_WE), static_cast<unsigned int>(ATTEN_1_ATEN_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_1_ATEN_DAT_WE), static_cast<unsigned int>(ATTEN_1_ATEN_DAT), static_cast<const char*>(0)));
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
            // Module P_1
            myRegs.add(new XDB::RegisterInfo("ANA_MUX_1", ANA_MUX_1, 0, 0x7fe0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ANA_MUX_1_ANAMUX_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(ANA_MUX_1_ANAMUX_B_WE), static_cast<unsigned int>(0x1e0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT0_1", DIGIPOT0_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT1_1", DIGIPOT1_1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("P_P11P5_SW_CTRL_1", P_P11P5_SW_CTRL_1, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(P_P11P5_SW_CTRL_1_P11P5_WE), static_cast<unsigned int>(P_P11P5_SW_CTRL_1_P11P5_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_A_1", SWITCH_A_1, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_A_1_NOISE_ON_WE), static_cast<unsigned int>(SWITCH_A_1_NOISE_ON),
                           "WE", static_cast<unsigned int>(SWITCH_A_1_SWA_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(SWITCH_A_1_SWA_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_B_1", SWITCH_B_1, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_B_1_GRP_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_B_1_SW09_WE), static_cast<unsigned int>(SWITCH_B_1_SW09),
                           "WE", static_cast<unsigned int>(SWITCH_B_1_SW02_WE), static_cast<unsigned int>(SWITCH_B_1_SW02),
                           "WE", static_cast<unsigned int>(SWITCH_B_1_SW08_WE), static_cast<unsigned int>(SWITCH_B_1_SW08),
                           "WE", static_cast<unsigned int>(SWITCH_B_1_SW04_WE), static_cast<unsigned int>(SWITCH_B_1_SW04), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_C_1", SWITCH_C_1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_C_1_SWC_3_WE), static_cast<unsigned int>(0x7000),
                           "WE", static_cast<unsigned int>(SWITCH_C_1_SWC_2_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_C_1_SWC_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(SWITCH_C_1_SWC_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_D_1", SWITCH_D_1, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_D_1_SW32_WE), static_cast<unsigned int>(SWITCH_D_1_SW32),
                           "WE", static_cast<unsigned int>(SWITCH_D_1_SW33_WE), static_cast<unsigned int>(SWITCH_D_1_SW33),
                           "WE", static_cast<unsigned int>(SWITCH_D_1_SW34_WE), static_cast<unsigned int>(SWITCH_D_1_SW34), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_E_1", SWITCH_E_1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_E_1_SW35_WE), static_cast<unsigned int>(SWITCH_E_1_SW35),
                           "WE", static_cast<unsigned int>(SWITCH_E_1_SW36_WE), static_cast<unsigned int>(SWITCH_E_1_SW36),
                           "WE", static_cast<unsigned int>(SWITCH_E_1_SW37_WE), static_cast<unsigned int>(SWITCH_E_1_SW37),
                           "WE", static_cast<unsigned int>(SWITCH_E_1_SW38_WE), static_cast<unsigned int>(SWITCH_E_1_SW38),
                           "WE", static_cast<unsigned int>(SWITCH_E_1_SW07_WE), static_cast<unsigned int>(SWITCH_E_1_SW07),
                           "WE", static_cast<unsigned int>(SWITCH_E_1_SW06_WE), static_cast<unsigned int>(SWITCH_E_1_SW06),
                           "WE", static_cast<unsigned int>(SWITCH_E_1_SW05_WE), static_cast<unsigned int>(SWITCH_E_1_SW05),
                           "WE", static_cast<unsigned int>(SWITCH_E_1_SW03_WE), static_cast<unsigned int>(SWITCH_E_1_SW03), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_F_1", SWITCH_F_1, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_F_1_SWF_3_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(SWITCH_F_1_SWF_2_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(SWITCH_F_1_SWF_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(SWITCH_F_1_SWF_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_G_1", SWITCH_G_1, 0, 0x1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_G_1_SW49_WE), static_cast<unsigned int>(SWITCH_G_1_SW49),
                           "WE", static_cast<unsigned int>(SWITCH_G_1_SWF_2_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_H_1", SWITCH_H_1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_H_1_SWH_3_WE), static_cast<unsigned int>(0x6000),
                           "WE", static_cast<unsigned int>(SWITCH_H_1_SWH_2_WE), static_cast<unsigned int>(0xc00),
                           "WE", static_cast<unsigned int>(SWITCH_H_1_SWH_1_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(SWITCH_H_1_SWH_0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            // Module PD_2
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_2", ADC_CONF_2, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_2", ADC_DAT_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN_2", ATTEN_2, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ATTEN_2_ATEN_SEL_WE), static_cast<unsigned int>(ATTEN_2_ATEN_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_2_ATEN_DAT_WE), static_cast<unsigned int>(ATTEN_2_ATEN_DAT), static_cast<const char*>(0)));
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
            // Module P_2
            myRegs.add(new XDB::RegisterInfo("ANA_MUX_2", ANA_MUX_2, 0, 0x7fe0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ANA_MUX_2_ANAMUX_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(ANA_MUX_2_ANAMUX_B_WE), static_cast<unsigned int>(0x1e0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT0_2", DIGIPOT0_2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT1_2", DIGIPOT1_2, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("P_P11P5_SW_CTRL_2", P_P11P5_SW_CTRL_2, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(P_P11P5_SW_CTRL_2_P11P5_WE), static_cast<unsigned int>(P_P11P5_SW_CTRL_2_P11P5_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_A_2", SWITCH_A_2, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_A_2_NOISE_ON_WE), static_cast<unsigned int>(SWITCH_A_2_NOISE_ON),
                           "WE", static_cast<unsigned int>(SWITCH_A_2_SWA_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(SWITCH_A_2_SWA_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_B_2", SWITCH_B_2, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_B_2_GRP_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_B_2_SW09_WE), static_cast<unsigned int>(SWITCH_B_2_SW09),
                           "WE", static_cast<unsigned int>(SWITCH_B_2_SW02_WE), static_cast<unsigned int>(SWITCH_B_2_SW02),
                           "WE", static_cast<unsigned int>(SWITCH_B_2_SW08_WE), static_cast<unsigned int>(SWITCH_B_2_SW08),
                           "WE", static_cast<unsigned int>(SWITCH_B_2_SW04_WE), static_cast<unsigned int>(SWITCH_B_2_SW04), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_C_2", SWITCH_C_2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_C_2_SWC_3_WE), static_cast<unsigned int>(0x7000),
                           "WE", static_cast<unsigned int>(SWITCH_C_2_SWC_2_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_C_2_SWC_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(SWITCH_C_2_SWC_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_D_2", SWITCH_D_2, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_D_2_SW32_WE), static_cast<unsigned int>(SWITCH_D_2_SW32),
                           "WE", static_cast<unsigned int>(SWITCH_D_2_SW33_WE), static_cast<unsigned int>(SWITCH_D_2_SW33),
                           "WE", static_cast<unsigned int>(SWITCH_D_2_SW34_WE), static_cast<unsigned int>(SWITCH_D_2_SW34), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_E_2", SWITCH_E_2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_E_2_SW35_WE), static_cast<unsigned int>(SWITCH_E_2_SW35),
                           "WE", static_cast<unsigned int>(SWITCH_E_2_SW36_WE), static_cast<unsigned int>(SWITCH_E_2_SW36),
                           "WE", static_cast<unsigned int>(SWITCH_E_2_SW37_WE), static_cast<unsigned int>(SWITCH_E_2_SW37),
                           "WE", static_cast<unsigned int>(SWITCH_E_2_SW38_WE), static_cast<unsigned int>(SWITCH_E_2_SW38),
                           "WE", static_cast<unsigned int>(SWITCH_E_2_SW07_WE), static_cast<unsigned int>(SWITCH_E_2_SW07),
                           "WE", static_cast<unsigned int>(SWITCH_E_2_SW06_WE), static_cast<unsigned int>(SWITCH_E_2_SW06),
                           "WE", static_cast<unsigned int>(SWITCH_E_2_SW05_WE), static_cast<unsigned int>(SWITCH_E_2_SW05),
                           "WE", static_cast<unsigned int>(SWITCH_E_2_SW03_WE), static_cast<unsigned int>(SWITCH_E_2_SW03), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_F_2", SWITCH_F_2, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_F_2_SWF_3_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(SWITCH_F_2_SWF_2_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(SWITCH_F_2_SWF_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(SWITCH_F_2_SWF_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_G_2", SWITCH_G_2, 0, 0x1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_G_2_SW49_WE), static_cast<unsigned int>(SWITCH_G_2_SW49),
                           "WE", static_cast<unsigned int>(SWITCH_G_2_SWF_2_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_H_2", SWITCH_H_2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_H_2_SWH_3_WE), static_cast<unsigned int>(0x6000),
                           "WE", static_cast<unsigned int>(SWITCH_H_2_SWH_2_WE), static_cast<unsigned int>(0xc00),
                           "WE", static_cast<unsigned int>(SWITCH_H_2_SWH_1_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(SWITCH_H_2_SWH_0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            // Module PD_3
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_3", ADC_CONF_3, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_3", ADC_DAT_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN_3", ATTEN_3, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ATTEN_3_ATEN_SEL_WE), static_cast<unsigned int>(ATTEN_3_ATEN_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_3_ATEN_DAT_WE), static_cast<unsigned int>(ATTEN_3_ATEN_DAT), static_cast<const char*>(0)));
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
            // Module D_3
            myRegs.add(new XDB::RegisterInfo("D_IN_MODE_3", D_IN_MODE_3, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_IN_MODE_3_SW116_WE), static_cast<unsigned int>(D_IN_MODE_3_SW116),
                           "WE", static_cast<unsigned int>(D_IN_MODE_3_SW115_WE), static_cast<unsigned int>(D_IN_MODE_3_SW115),
                           "WE", static_cast<unsigned int>(D_IN_MODE_3_SW112_WE), static_cast<unsigned int>(D_IN_MODE_3_SW112),
                           "WE", static_cast<unsigned int>(D_IN_MODE_3_SW111_WE), static_cast<unsigned int>(D_IN_MODE_3_SW111), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE1_3", D_OUT_MODE1_3, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_3_SW129_WE), static_cast<unsigned int>(D_OUT_MODE1_3_SW129),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_3_J1_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_3_SW134_WE), static_cast<unsigned int>(D_OUT_MODE1_3_SW134),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_3_J2_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE2_3", D_OUT_MODE2_3, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_3_SW139_WE), static_cast<unsigned int>(D_OUT_MODE2_3_SW139),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_3_J3_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_3_SW144_WE), static_cast<unsigned int>(D_OUT_MODE2_3_SW144),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_3_J4_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            // Module PD_4
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_4", ADC_CONF_4, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_4", ADC_DAT_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN_4", ATTEN_4, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ATTEN_4_ATEN_SEL_WE), static_cast<unsigned int>(ATTEN_4_ATEN_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_4_ATEN_DAT_WE), static_cast<unsigned int>(ATTEN_4_ATEN_DAT), static_cast<const char*>(0)));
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
            // Module P_4
            myRegs.add(new XDB::RegisterInfo("ANA_MUX_4", ANA_MUX_4, 0, 0x7fe0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ANA_MUX_4_ANAMUX_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(ANA_MUX_4_ANAMUX_B_WE), static_cast<unsigned int>(0x1e0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT0_4", DIGIPOT0_4, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT1_4", DIGIPOT1_4, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("P_P11P5_SW_CTRL_4", P_P11P5_SW_CTRL_4, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(P_P11P5_SW_CTRL_4_P11P5_WE), static_cast<unsigned int>(P_P11P5_SW_CTRL_4_P11P5_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_A_4", SWITCH_A_4, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_A_4_NOISE_ON_WE), static_cast<unsigned int>(SWITCH_A_4_NOISE_ON),
                           "WE", static_cast<unsigned int>(SWITCH_A_4_SWA_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(SWITCH_A_4_SWA_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_B_4", SWITCH_B_4, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_B_4_GRP_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_B_4_SW09_WE), static_cast<unsigned int>(SWITCH_B_4_SW09),
                           "WE", static_cast<unsigned int>(SWITCH_B_4_SW02_WE), static_cast<unsigned int>(SWITCH_B_4_SW02),
                           "WE", static_cast<unsigned int>(SWITCH_B_4_SW08_WE), static_cast<unsigned int>(SWITCH_B_4_SW08),
                           "WE", static_cast<unsigned int>(SWITCH_B_4_SW04_WE), static_cast<unsigned int>(SWITCH_B_4_SW04), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_C_4", SWITCH_C_4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_C_4_SWC_3_WE), static_cast<unsigned int>(0x7000),
                           "WE", static_cast<unsigned int>(SWITCH_C_4_SWC_2_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_C_4_SWC_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(SWITCH_C_4_SWC_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_D_4", SWITCH_D_4, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_D_4_SW32_WE), static_cast<unsigned int>(SWITCH_D_4_SW32),
                           "WE", static_cast<unsigned int>(SWITCH_D_4_SW33_WE), static_cast<unsigned int>(SWITCH_D_4_SW33),
                           "WE", static_cast<unsigned int>(SWITCH_D_4_SW34_WE), static_cast<unsigned int>(SWITCH_D_4_SW34), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_E_4", SWITCH_E_4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_E_4_SW35_WE), static_cast<unsigned int>(SWITCH_E_4_SW35),
                           "WE", static_cast<unsigned int>(SWITCH_E_4_SW36_WE), static_cast<unsigned int>(SWITCH_E_4_SW36),
                           "WE", static_cast<unsigned int>(SWITCH_E_4_SW37_WE), static_cast<unsigned int>(SWITCH_E_4_SW37),
                           "WE", static_cast<unsigned int>(SWITCH_E_4_SW38_WE), static_cast<unsigned int>(SWITCH_E_4_SW38),
                           "WE", static_cast<unsigned int>(SWITCH_E_4_SW07_WE), static_cast<unsigned int>(SWITCH_E_4_SW07),
                           "WE", static_cast<unsigned int>(SWITCH_E_4_SW06_WE), static_cast<unsigned int>(SWITCH_E_4_SW06),
                           "WE", static_cast<unsigned int>(SWITCH_E_4_SW05_WE), static_cast<unsigned int>(SWITCH_E_4_SW05),
                           "WE", static_cast<unsigned int>(SWITCH_E_4_SW03_WE), static_cast<unsigned int>(SWITCH_E_4_SW03), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_F_4", SWITCH_F_4, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_F_4_SWF_3_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(SWITCH_F_4_SWF_2_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(SWITCH_F_4_SWF_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(SWITCH_F_4_SWF_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_G_4", SWITCH_G_4, 0, 0x1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_G_4_SW49_WE), static_cast<unsigned int>(SWITCH_G_4_SW49),
                           "WE", static_cast<unsigned int>(SWITCH_G_4_SWF_2_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_H_4", SWITCH_H_4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_H_4_SWH_3_WE), static_cast<unsigned int>(0x6000),
                           "WE", static_cast<unsigned int>(SWITCH_H_4_SWH_2_WE), static_cast<unsigned int>(0xc00),
                           "WE", static_cast<unsigned int>(SWITCH_H_4_SWH_1_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(SWITCH_H_4_SWH_0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            // Module PD_5
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_5", ADC_CONF_5, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_5", ADC_DAT_5, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN_5", ATTEN_5, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ATTEN_5_ATEN_SEL_WE), static_cast<unsigned int>(ATTEN_5_ATEN_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_5_ATEN_DAT_WE), static_cast<unsigned int>(ATTEN_5_ATEN_DAT), static_cast<const char*>(0)));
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
            // Module P_5
            myRegs.add(new XDB::RegisterInfo("ANA_MUX_5", ANA_MUX_5, 0, 0x7fe0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ANA_MUX_5_ANAMUX_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(ANA_MUX_5_ANAMUX_B_WE), static_cast<unsigned int>(0x1e0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT0_5", DIGIPOT0_5, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT1_5", DIGIPOT1_5, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("P_P11P5_SW_CTRL_5", P_P11P5_SW_CTRL_5, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(P_P11P5_SW_CTRL_5_P11P5_WE), static_cast<unsigned int>(P_P11P5_SW_CTRL_5_P11P5_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_A_5", SWITCH_A_5, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_A_5_NOISE_ON_WE), static_cast<unsigned int>(SWITCH_A_5_NOISE_ON),
                           "WE", static_cast<unsigned int>(SWITCH_A_5_SWA_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(SWITCH_A_5_SWA_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_B_5", SWITCH_B_5, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_B_5_GRP_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_B_5_SW09_WE), static_cast<unsigned int>(SWITCH_B_5_SW09),
                           "WE", static_cast<unsigned int>(SWITCH_B_5_SW02_WE), static_cast<unsigned int>(SWITCH_B_5_SW02),
                           "WE", static_cast<unsigned int>(SWITCH_B_5_SW08_WE), static_cast<unsigned int>(SWITCH_B_5_SW08),
                           "WE", static_cast<unsigned int>(SWITCH_B_5_SW04_WE), static_cast<unsigned int>(SWITCH_B_5_SW04), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_C_5", SWITCH_C_5, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_C_5_SWC_3_WE), static_cast<unsigned int>(0x7000),
                           "WE", static_cast<unsigned int>(SWITCH_C_5_SWC_2_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_C_5_SWC_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(SWITCH_C_5_SWC_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_D_5", SWITCH_D_5, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_D_5_SW32_WE), static_cast<unsigned int>(SWITCH_D_5_SW32),
                           "WE", static_cast<unsigned int>(SWITCH_D_5_SW33_WE), static_cast<unsigned int>(SWITCH_D_5_SW33),
                           "WE", static_cast<unsigned int>(SWITCH_D_5_SW34_WE), static_cast<unsigned int>(SWITCH_D_5_SW34), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_E_5", SWITCH_E_5, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_E_5_SW35_WE), static_cast<unsigned int>(SWITCH_E_5_SW35),
                           "WE", static_cast<unsigned int>(SWITCH_E_5_SW36_WE), static_cast<unsigned int>(SWITCH_E_5_SW36),
                           "WE", static_cast<unsigned int>(SWITCH_E_5_SW37_WE), static_cast<unsigned int>(SWITCH_E_5_SW37),
                           "WE", static_cast<unsigned int>(SWITCH_E_5_SW38_WE), static_cast<unsigned int>(SWITCH_E_5_SW38),
                           "WE", static_cast<unsigned int>(SWITCH_E_5_SW07_WE), static_cast<unsigned int>(SWITCH_E_5_SW07),
                           "WE", static_cast<unsigned int>(SWITCH_E_5_SW06_WE), static_cast<unsigned int>(SWITCH_E_5_SW06),
                           "WE", static_cast<unsigned int>(SWITCH_E_5_SW05_WE), static_cast<unsigned int>(SWITCH_E_5_SW05),
                           "WE", static_cast<unsigned int>(SWITCH_E_5_SW03_WE), static_cast<unsigned int>(SWITCH_E_5_SW03), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_F_5", SWITCH_F_5, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_F_5_SWF_3_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(SWITCH_F_5_SWF_2_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(SWITCH_F_5_SWF_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(SWITCH_F_5_SWF_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_G_5", SWITCH_G_5, 0, 0x1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_G_5_SW49_WE), static_cast<unsigned int>(SWITCH_G_5_SW49),
                           "WE", static_cast<unsigned int>(SWITCH_G_5_SWF_2_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_H_5", SWITCH_H_5, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_H_5_SWH_3_WE), static_cast<unsigned int>(0x6000),
                           "WE", static_cast<unsigned int>(SWITCH_H_5_SWH_2_WE), static_cast<unsigned int>(0xc00),
                           "WE", static_cast<unsigned int>(SWITCH_H_5_SWH_1_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(SWITCH_H_5_SWH_0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
            // Module PD_6
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_6", ADC_CONF_6, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_6", ADC_DAT_6, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN_6", ATTEN_6, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ATTEN_6_ATEN_SEL_WE), static_cast<unsigned int>(ATTEN_6_ATEN_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_6_ATEN_DAT_WE), static_cast<unsigned int>(ATTEN_6_ATEN_DAT), static_cast<const char*>(0)));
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
            // Module D_6
            myRegs.add(new XDB::RegisterInfo("D_IN_MODE_6", D_IN_MODE_6, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_IN_MODE_6_SW116_WE), static_cast<unsigned int>(D_IN_MODE_6_SW116),
                           "WE", static_cast<unsigned int>(D_IN_MODE_6_SW115_WE), static_cast<unsigned int>(D_IN_MODE_6_SW115),
                           "WE", static_cast<unsigned int>(D_IN_MODE_6_SW112_WE), static_cast<unsigned int>(D_IN_MODE_6_SW112),
                           "WE", static_cast<unsigned int>(D_IN_MODE_6_SW111_WE), static_cast<unsigned int>(D_IN_MODE_6_SW111), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE1_6", D_OUT_MODE1_6, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_6_SW129_WE), static_cast<unsigned int>(D_OUT_MODE1_6_SW129),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_6_J1_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_6_SW134_WE), static_cast<unsigned int>(D_OUT_MODE1_6_SW134),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_6_J2_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE2_6", D_OUT_MODE2_6, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_6_SW139_WE), static_cast<unsigned int>(D_OUT_MODE2_6_SW139),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_6_J3_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_6_SW144_WE), static_cast<unsigned int>(D_OUT_MODE2_6_SW144),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_6_J4_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            // Module PD_7
            myRegs.add(new XDB::RegisterInfo("ADC_CONF_7", ADC_CONF_7, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT_7", ADC_DAT_7, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN_7", ATTEN_7, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ATTEN_7_ATEN_SEL_WE), static_cast<unsigned int>(ATTEN_7_ATEN_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_7_ATEN_DAT_WE), static_cast<unsigned int>(ATTEN_7_ATEN_DAT), static_cast<const char*>(0)));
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
      } // End RF

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        MSB::installRegTable(tbl);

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
        constexpr   XDB::REG_MASK_TYPE REV_RESET_MODREV = 0x700;
        constexpr   int REV_RESET_MODREV_OFFSET = 8;
        constexpr   int REV_RESET_MODREV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_REV = 0xff;
        constexpr   int REV_RESET_REV_OFFSET = 0;
        constexpr   int REV_RESET_REV_RESET = 0x0;
        // Definitions for PD_RFC::UFM_SETUP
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
        // Definitions for PD_RFC::UFM_WDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT = 0x3;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_UFM_WDAT_RESET = 0x0;
        // Definitions for PD_RFC::UFM_RDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT = 0x4;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for PD_RFC::ATTEN
        constexpr  XDB::REG_ADDR_TYPE ATTEN = 0x5;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_LE = 0x2000;
        constexpr   int ATTEN_ATEN_LE_OFFSET = 13;
        constexpr   int ATTEN_ATEN_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_SEL_WE = 0x1000;
        constexpr   int ATTEN_ATEN_SEL_WE_OFFSET = 12;
        constexpr   int ATTEN_ATEN_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_SEL = 0xf00;
        constexpr   int ATTEN_ATEN_SEL_OFFSET = 8;
        constexpr   int ATTEN_ATEN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_DAT_WE = 0x80;
        constexpr   int ATTEN_ATEN_DAT_WE_OFFSET = 7;
        constexpr   int ATTEN_ATEN_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_ATEN_DAT_RESET = 0x0;
        // Definitions for PD_RFC::DET_ENA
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
        // Definitions for PD_RFC::PWR_ENA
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
        // End Module PD
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("RF");
            // Module PD
            myRegs.add(new XDB::RegisterInfo("ADC_CONF", ADC_CONF, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT", ADC_DAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN", ATTEN, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ATTEN_ATEN_SEL_WE), static_cast<unsigned int>(ATTEN_ATEN_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_ATEN_DAT_WE), static_cast<unsigned int>(ATTEN_ATEN_DAT), static_cast<const char*>(0)));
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
      } // End RF

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        RF::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace MOD_ONLY
    namespace PORT_ONLY {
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
        constexpr   XDB::REG_MASK_TYPE REV_RESET_MODREV = 0x700;
        constexpr   int REV_RESET_MODREV_OFFSET = 8;
        constexpr   int REV_RESET_MODREV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_REV = 0xff;
        constexpr   int REV_RESET_REV_OFFSET = 0;
        constexpr   int REV_RESET_REV_RESET = 0x0;
        // Definitions for PD_RFC::UFM_SETUP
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
        // Definitions for PD_RFC::UFM_WDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT = 0x3;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_UFM_WDAT_RESET = 0x0;
        // Definitions for PD_RFC::UFM_RDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT = 0x4;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for PD_RFC::ATTEN
        constexpr  XDB::REG_ADDR_TYPE ATTEN = 0x5;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_LE = 0x2000;
        constexpr   int ATTEN_ATEN_LE_OFFSET = 13;
        constexpr   int ATTEN_ATEN_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_SEL_WE = 0x1000;
        constexpr   int ATTEN_ATEN_SEL_WE_OFFSET = 12;
        constexpr   int ATTEN_ATEN_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_SEL = 0xf00;
        constexpr   int ATTEN_ATEN_SEL_OFFSET = 8;
        constexpr   int ATTEN_ATEN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_DAT_WE = 0x80;
        constexpr   int ATTEN_ATEN_DAT_WE_OFFSET = 7;
        constexpr   int ATTEN_ATEN_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_ATEN_DAT_RESET = 0x0;
        // Definitions for PD_RFC::DET_ENA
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
        // Definitions for PD_RFC::PWR_ENA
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
      // End Module PD
      // Begin Module P
        // Definitions for P_RFP::SWITCH_A
        constexpr  XDB::REG_ADDR_TYPE SWITCH_A = 0x10;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_NOISE_ON_WE = 0x200;
        constexpr   int SWITCH_A_NOISE_ON_WE_OFFSET = 9;
        constexpr   int SWITCH_A_NOISE_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_NOISE_ON = 0x100;
        constexpr   int SWITCH_A_NOISE_ON_OFFSET = 8;
        constexpr   int SWITCH_A_NOISE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SWA_1_WE = 0x80;
        constexpr   int SWITCH_A_SWA_1_WE_OFFSET = 7;
        constexpr   int SWITCH_A_SWA_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW01 = 0x40;
        constexpr   int SWITCH_A_SW01_OFFSET = 6;
        constexpr   int SWITCH_A_SW01_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW15 = 0x20;
        constexpr   int SWITCH_A_SW15_OFFSET = 5;
        constexpr   int SWITCH_A_SW15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW16 = 0x10;
        constexpr   int SWITCH_A_SW16_OFFSET = 4;
        constexpr   int SWITCH_A_SW16_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SWA_0_WE = 0x8;
        constexpr   int SWITCH_A_SWA_0_WE_OFFSET = 3;
        constexpr   int SWITCH_A_SWA_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW10 = 0x4;
        constexpr   int SWITCH_A_SW10_OFFSET = 2;
        constexpr   int SWITCH_A_SW10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW17 = 0x2;
        constexpr   int SWITCH_A_SW17_OFFSET = 1;
        constexpr   int SWITCH_A_SW17_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW18 = 0x1;
        constexpr   int SWITCH_A_SW18_OFFSET = 0;
        constexpr   int SWITCH_A_SW18_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_B
        constexpr  XDB::REG_ADDR_TYPE SWITCH_B = 0x11;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_GRP_WE = 0x800;
        constexpr   int SWITCH_B_GRP_WE_OFFSET = 11;
        constexpr   int SWITCH_B_GRP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW11 = 0x400;
        constexpr   int SWITCH_B_SW11_OFFSET = 10;
        constexpr   int SWITCH_B_SW11_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW12 = 0x200;
        constexpr   int SWITCH_B_SW12_OFFSET = 9;
        constexpr   int SWITCH_B_SW12_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW19 = 0x100;
        constexpr   int SWITCH_B_SW19_OFFSET = 8;
        constexpr   int SWITCH_B_SW19_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW09_WE = 0x80;
        constexpr   int SWITCH_B_SW09_WE_OFFSET = 7;
        constexpr   int SWITCH_B_SW09_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW09 = 0x40;
        constexpr   int SWITCH_B_SW09_OFFSET = 6;
        constexpr   int SWITCH_B_SW09_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW02_WE = 0x20;
        constexpr   int SWITCH_B_SW02_WE_OFFSET = 5;
        constexpr   int SWITCH_B_SW02_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW02 = 0x10;
        constexpr   int SWITCH_B_SW02_OFFSET = 4;
        constexpr   int SWITCH_B_SW02_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW08_WE = 0x8;
        constexpr   int SWITCH_B_SW08_WE_OFFSET = 3;
        constexpr   int SWITCH_B_SW08_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW08 = 0x4;
        constexpr   int SWITCH_B_SW08_OFFSET = 2;
        constexpr   int SWITCH_B_SW08_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW04_WE = 0x2;
        constexpr   int SWITCH_B_SW04_WE_OFFSET = 1;
        constexpr   int SWITCH_B_SW04_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW04 = 0x1;
        constexpr   int SWITCH_B_SW04_OFFSET = 0;
        constexpr   int SWITCH_B_SW04_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_C
        constexpr  XDB::REG_ADDR_TYPE SWITCH_C = 0x12;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SWC_3_WE = 0x8000;
        constexpr   int SWITCH_C_SWC_3_WE_OFFSET = 15;
        constexpr   int SWITCH_C_SWC_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW20 = 0x4000;
        constexpr   int SWITCH_C_SW20_OFFSET = 14;
        constexpr   int SWITCH_C_SW20_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW21 = 0x2000;
        constexpr   int SWITCH_C_SW21_OFFSET = 13;
        constexpr   int SWITCH_C_SW21_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW22 = 0x1000;
        constexpr   int SWITCH_C_SW22_OFFSET = 12;
        constexpr   int SWITCH_C_SW22_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SWC_2_WE = 0x800;
        constexpr   int SWITCH_C_SWC_2_WE_OFFSET = 11;
        constexpr   int SWITCH_C_SWC_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW23 = 0x400;
        constexpr   int SWITCH_C_SW23_OFFSET = 10;
        constexpr   int SWITCH_C_SW23_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW24 = 0x200;
        constexpr   int SWITCH_C_SW24_OFFSET = 9;
        constexpr   int SWITCH_C_SW24_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW25 = 0x100;
        constexpr   int SWITCH_C_SW25_OFFSET = 8;
        constexpr   int SWITCH_C_SW25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SWC_1_WE = 0x80;
        constexpr   int SWITCH_C_SWC_1_WE_OFFSET = 7;
        constexpr   int SWITCH_C_SWC_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW26 = 0x40;
        constexpr   int SWITCH_C_SW26_OFFSET = 6;
        constexpr   int SWITCH_C_SW26_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW27 = 0x20;
        constexpr   int SWITCH_C_SW27_OFFSET = 5;
        constexpr   int SWITCH_C_SW27_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW28 = 0x10;
        constexpr   int SWITCH_C_SW28_OFFSET = 4;
        constexpr   int SWITCH_C_SW28_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SWC_0_WE = 0x8;
        constexpr   int SWITCH_C_SWC_0_WE_OFFSET = 3;
        constexpr   int SWITCH_C_SWC_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW29 = 0x4;
        constexpr   int SWITCH_C_SW29_OFFSET = 2;
        constexpr   int SWITCH_C_SW29_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW30 = 0x2;
        constexpr   int SWITCH_C_SW30_OFFSET = 1;
        constexpr   int SWITCH_C_SW30_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW31 = 0x1;
        constexpr   int SWITCH_C_SW31_OFFSET = 0;
        constexpr   int SWITCH_C_SW31_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_D
        constexpr  XDB::REG_ADDR_TYPE SWITCH_D = 0x13;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW32_WE = 0x20;
        constexpr   int SWITCH_D_SW32_WE_OFFSET = 5;
        constexpr   int SWITCH_D_SW32_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW32 = 0x10;
        constexpr   int SWITCH_D_SW32_OFFSET = 4;
        constexpr   int SWITCH_D_SW32_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW33_WE = 0x8;
        constexpr   int SWITCH_D_SW33_WE_OFFSET = 3;
        constexpr   int SWITCH_D_SW33_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW33 = 0x4;
        constexpr   int SWITCH_D_SW33_OFFSET = 2;
        constexpr   int SWITCH_D_SW33_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW34_WE = 0x2;
        constexpr   int SWITCH_D_SW34_WE_OFFSET = 1;
        constexpr   int SWITCH_D_SW34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW34 = 0x1;
        constexpr   int SWITCH_D_SW34_OFFSET = 0;
        constexpr   int SWITCH_D_SW34_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_E
        constexpr  XDB::REG_ADDR_TYPE SWITCH_E = 0x14;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW35_WE = 0x8000;
        constexpr   int SWITCH_E_SW35_WE_OFFSET = 15;
        constexpr   int SWITCH_E_SW35_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW35 = 0x4000;
        constexpr   int SWITCH_E_SW35_OFFSET = 14;
        constexpr   int SWITCH_E_SW35_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW36_WE = 0x2000;
        constexpr   int SWITCH_E_SW36_WE_OFFSET = 13;
        constexpr   int SWITCH_E_SW36_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW36 = 0x1000;
        constexpr   int SWITCH_E_SW36_OFFSET = 12;
        constexpr   int SWITCH_E_SW36_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW37_WE = 0x800;
        constexpr   int SWITCH_E_SW37_WE_OFFSET = 11;
        constexpr   int SWITCH_E_SW37_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW37 = 0x400;
        constexpr   int SWITCH_E_SW37_OFFSET = 10;
        constexpr   int SWITCH_E_SW37_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW38_WE = 0x200;
        constexpr   int SWITCH_E_SW38_WE_OFFSET = 9;
        constexpr   int SWITCH_E_SW38_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW38 = 0x100;
        constexpr   int SWITCH_E_SW38_OFFSET = 8;
        constexpr   int SWITCH_E_SW38_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW07_WE = 0x80;
        constexpr   int SWITCH_E_SW07_WE_OFFSET = 7;
        constexpr   int SWITCH_E_SW07_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW07 = 0x40;
        constexpr   int SWITCH_E_SW07_OFFSET = 6;
        constexpr   int SWITCH_E_SW07_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW06_WE = 0x20;
        constexpr   int SWITCH_E_SW06_WE_OFFSET = 5;
        constexpr   int SWITCH_E_SW06_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW06 = 0x10;
        constexpr   int SWITCH_E_SW06_OFFSET = 4;
        constexpr   int SWITCH_E_SW06_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW05_WE = 0x8;
        constexpr   int SWITCH_E_SW05_WE_OFFSET = 3;
        constexpr   int SWITCH_E_SW05_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW05 = 0x4;
        constexpr   int SWITCH_E_SW05_OFFSET = 2;
        constexpr   int SWITCH_E_SW05_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW03_WE = 0x2;
        constexpr   int SWITCH_E_SW03_WE_OFFSET = 1;
        constexpr   int SWITCH_E_SW03_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW03 = 0x1;
        constexpr   int SWITCH_E_SW03_OFFSET = 0;
        constexpr   int SWITCH_E_SW03_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_F
        constexpr  XDB::REG_ADDR_TYPE SWITCH_F = 0x15;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SWF_3_WE = 0x2000;
        constexpr   int SWITCH_F_SWF_3_WE_OFFSET = 13;
        constexpr   int SWITCH_F_SWF_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW39_V1 = 0x1000;
        constexpr   int SWITCH_F_SW39_V1_OFFSET = 12;
        constexpr   int SWITCH_F_SW39_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW40_V1 = 0x800;
        constexpr   int SWITCH_F_SW40_V1_OFFSET = 11;
        constexpr   int SWITCH_F_SW40_V1_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SWF_2_WE = 0x400;
        constexpr   int SWITCH_F_SWF_2_WE_OFFSET = 10;
        constexpr   int SWITCH_F_SWF_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW39_V2 = 0x200;
        constexpr   int SWITCH_F_SW39_V2_OFFSET = 9;
        constexpr   int SWITCH_F_SW39_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW40_V2 = 0x100;
        constexpr   int SWITCH_F_SW40_V2_OFFSET = 8;
        constexpr   int SWITCH_F_SW40_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SWF_1_WE = 0x80;
        constexpr   int SWITCH_F_SWF_1_WE_OFFSET = 7;
        constexpr   int SWITCH_F_SWF_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW43 = 0x40;
        constexpr   int SWITCH_F_SW43_OFFSET = 6;
        constexpr   int SWITCH_F_SW43_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW44 = 0x20;
        constexpr   int SWITCH_F_SW44_OFFSET = 5;
        constexpr   int SWITCH_F_SW44_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW45 = 0x10;
        constexpr   int SWITCH_F_SW45_OFFSET = 4;
        constexpr   int SWITCH_F_SW45_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SWF_0_WE = 0x8;
        constexpr   int SWITCH_F_SWF_0_WE_OFFSET = 3;
        constexpr   int SWITCH_F_SWF_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW46 = 0x4;
        constexpr   int SWITCH_F_SW46_OFFSET = 2;
        constexpr   int SWITCH_F_SW46_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW47 = 0x2;
        constexpr   int SWITCH_F_SW47_OFFSET = 1;
        constexpr   int SWITCH_F_SW47_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW48 = 0x1;
        constexpr   int SWITCH_F_SW48_OFFSET = 0;
        constexpr   int SWITCH_F_SW48_RESET = 0x1;
        // Definitions for P_RFP::SWITCH_G
        constexpr  XDB::REG_ADDR_TYPE SWITCH_G = 0x16;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SW49_WE = 0x10;
        constexpr   int SWITCH_G_SW49_WE_OFFSET = 4;
        constexpr   int SWITCH_G_SW49_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SW49 = 0x8;
        constexpr   int SWITCH_G_SW49_OFFSET = 3;
        constexpr   int SWITCH_G_SW49_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SWF_2_WE = 0x4;
        constexpr   int SWITCH_G_SWF_2_WE_OFFSET = 2;
        constexpr   int SWITCH_G_SWF_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SW50 = 0x2;
        constexpr   int SWITCH_G_SW50_OFFSET = 1;
        constexpr   int SWITCH_G_SW50_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SW51 = 0x1;
        constexpr   int SWITCH_G_SW51_OFFSET = 0;
        constexpr   int SWITCH_G_SW51_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_H
        constexpr  XDB::REG_ADDR_TYPE SWITCH_H = 0x17;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SWH_3_WE = 0x8000;
        constexpr   int SWITCH_H_SWH_3_WE_OFFSET = 15;
        constexpr   int SWITCH_H_SWH_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW56_V3 = 0x4000;
        constexpr   int SWITCH_H_SW56_V3_OFFSET = 14;
        constexpr   int SWITCH_H_SW56_V3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW58_V3 = 0x2000;
        constexpr   int SWITCH_H_SW58_V3_OFFSET = 13;
        constexpr   int SWITCH_H_SW58_V3_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SWH_2_WE = 0x1000;
        constexpr   int SWITCH_H_SWH_2_WE_OFFSET = 12;
        constexpr   int SWITCH_H_SWH_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW13_V3 = 0x800;
        constexpr   int SWITCH_H_SW13_V3_OFFSET = 11;
        constexpr   int SWITCH_H_SW13_V3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW14_V3 = 0x400;
        constexpr   int SWITCH_H_SW14_V3_OFFSET = 10;
        constexpr   int SWITCH_H_SW14_V3_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SWH_1_WE = 0x200;
        constexpr   int SWITCH_H_SWH_1_WE_OFFSET = 9;
        constexpr   int SWITCH_H_SWH_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW58_V1 = 0x100;
        constexpr   int SWITCH_H_SW58_V1_OFFSET = 8;
        constexpr   int SWITCH_H_SW58_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW56_V1 = 0x80;
        constexpr   int SWITCH_H_SW56_V1_OFFSET = 7;
        constexpr   int SWITCH_H_SW56_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW56_V2 = 0x40;
        constexpr   int SWITCH_H_SW56_V2_OFFSET = 6;
        constexpr   int SWITCH_H_SW56_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW58_V2 = 0x20;
        constexpr   int SWITCH_H_SW58_V2_OFFSET = 5;
        constexpr   int SWITCH_H_SW58_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SWH_0_WE = 0x10;
        constexpr   int SWITCH_H_SWH_0_WE_OFFSET = 4;
        constexpr   int SWITCH_H_SWH_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW13_V2 = 0x8;
        constexpr   int SWITCH_H_SW13_V2_OFFSET = 3;
        constexpr   int SWITCH_H_SW13_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW13_V1 = 0x4;
        constexpr   int SWITCH_H_SW13_V1_OFFSET = 2;
        constexpr   int SWITCH_H_SW13_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW14_V2 = 0x2;
        constexpr   int SWITCH_H_SW14_V2_OFFSET = 1;
        constexpr   int SWITCH_H_SW14_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW14_V1 = 0x1;
        constexpr   int SWITCH_H_SW14_V1_OFFSET = 0;
        constexpr   int SWITCH_H_SW14_V1_RESET = 0x1;
        // Definitions for P_RFP::DIGIPOT0
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT0 = 0x18;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_DP0_RDACBIT = 0x200;
        constexpr   int DIGIPOT0_DP0_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT0_DP0_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_DP0_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT0_DP0_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT0_DP0_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_DP0_SCALE = 0xff;
        constexpr   int DIGIPOT0_DP0_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT0_DP0_SCALE_RESET = 0x0;
        // Definitions for P_RFP::DIGIPOT1
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT1 = 0x19;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_DP1_RDACBIT = 0x200;
        constexpr   int DIGIPOT1_DP1_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT1_DP1_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_DP1_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT1_DP1_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT1_DP1_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_DP1_SCALE = 0xff;
        constexpr   int DIGIPOT1_DP1_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT1_DP1_SCALE_RESET = 0x0;
        // Definitions for P_RFP::ANA_MUX
        constexpr  XDB::REG_ADDR_TYPE ANA_MUX = 0x1a;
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
        // Definitions for P_RFP::P_P11P5_SW_CTRL
        constexpr  XDB::REG_ADDR_TYPE P_P11P5_SW_CTRL = 0x1b;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_P11P5_WE = 0x2;
        constexpr   int P_P11P5_SW_CTRL_P11P5_WE_OFFSET = 1;
        constexpr   int P_P11P5_SW_CTRL_P11P5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_P11P5 = 0x1;
        constexpr   int P_P11P5_SW_CTRL_P11P5_OFFSET = 0;
        constexpr   int P_P11P5_SW_CTRL_P11P5_RESET = 0x0;
        // End Module P
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("RF");
            // Module PD
            myRegs.add(new XDB::RegisterInfo("ADC_CONF", ADC_CONF, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT", ADC_DAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN", ATTEN, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ATTEN_ATEN_SEL_WE), static_cast<unsigned int>(ATTEN_ATEN_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_ATEN_DAT_WE), static_cast<unsigned int>(ATTEN_ATEN_DAT), static_cast<const char*>(0)));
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
            // Module P
            myRegs.add(new XDB::RegisterInfo("ANA_MUX", ANA_MUX, 0, 0x7fe0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ANA_MUX_ANAMUX_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(ANA_MUX_ANAMUX_B_WE), static_cast<unsigned int>(0x1e0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT0", DIGIPOT0, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT1", DIGIPOT1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("P_P11P5_SW_CTRL", P_P11P5_SW_CTRL, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(P_P11P5_SW_CTRL_P11P5_WE), static_cast<unsigned int>(P_P11P5_SW_CTRL_P11P5_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_A", SWITCH_A, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_A_NOISE_ON_WE), static_cast<unsigned int>(SWITCH_A_NOISE_ON),
                           "WE", static_cast<unsigned int>(SWITCH_A_SWA_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(SWITCH_A_SWA_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_B", SWITCH_B, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_B_GRP_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_B_SW09_WE), static_cast<unsigned int>(SWITCH_B_SW09),
                           "WE", static_cast<unsigned int>(SWITCH_B_SW02_WE), static_cast<unsigned int>(SWITCH_B_SW02),
                           "WE", static_cast<unsigned int>(SWITCH_B_SW08_WE), static_cast<unsigned int>(SWITCH_B_SW08),
                           "WE", static_cast<unsigned int>(SWITCH_B_SW04_WE), static_cast<unsigned int>(SWITCH_B_SW04), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_C", SWITCH_C, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_C_SWC_3_WE), static_cast<unsigned int>(0x7000),
                           "WE", static_cast<unsigned int>(SWITCH_C_SWC_2_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_C_SWC_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(SWITCH_C_SWC_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_D", SWITCH_D, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_D_SW32_WE), static_cast<unsigned int>(SWITCH_D_SW32),
                           "WE", static_cast<unsigned int>(SWITCH_D_SW33_WE), static_cast<unsigned int>(SWITCH_D_SW33),
                           "WE", static_cast<unsigned int>(SWITCH_D_SW34_WE), static_cast<unsigned int>(SWITCH_D_SW34), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_E", SWITCH_E, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_E_SW35_WE), static_cast<unsigned int>(SWITCH_E_SW35),
                           "WE", static_cast<unsigned int>(SWITCH_E_SW36_WE), static_cast<unsigned int>(SWITCH_E_SW36),
                           "WE", static_cast<unsigned int>(SWITCH_E_SW37_WE), static_cast<unsigned int>(SWITCH_E_SW37),
                           "WE", static_cast<unsigned int>(SWITCH_E_SW38_WE), static_cast<unsigned int>(SWITCH_E_SW38),
                           "WE", static_cast<unsigned int>(SWITCH_E_SW07_WE), static_cast<unsigned int>(SWITCH_E_SW07),
                           "WE", static_cast<unsigned int>(SWITCH_E_SW06_WE), static_cast<unsigned int>(SWITCH_E_SW06),
                           "WE", static_cast<unsigned int>(SWITCH_E_SW05_WE), static_cast<unsigned int>(SWITCH_E_SW05),
                           "WE", static_cast<unsigned int>(SWITCH_E_SW03_WE), static_cast<unsigned int>(SWITCH_E_SW03), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_F", SWITCH_F, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_F_SWF_3_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(SWITCH_F_SWF_2_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(SWITCH_F_SWF_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(SWITCH_F_SWF_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_G", SWITCH_G, 0, 0x1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_G_SW49_WE), static_cast<unsigned int>(SWITCH_G_SW49),
                           "WE", static_cast<unsigned int>(SWITCH_G_SWF_2_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_H", SWITCH_H, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_H_SWH_3_WE), static_cast<unsigned int>(0x6000),
                           "WE", static_cast<unsigned int>(SWITCH_H_SWH_2_WE), static_cast<unsigned int>(0xc00),
                           "WE", static_cast<unsigned int>(SWITCH_H_SWH_1_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(SWITCH_H_SWH_0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End RF

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        RF::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace PORT_ONLY
    namespace MUX_ONLY {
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
        constexpr   XDB::REG_MASK_TYPE REV_RESET_MODREV = 0x700;
        constexpr   int REV_RESET_MODREV_OFFSET = 8;
        constexpr   int REV_RESET_MODREV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_REV = 0xff;
        constexpr   int REV_RESET_REV_OFFSET = 0;
        constexpr   int REV_RESET_REV_RESET = 0x0;
        // Definitions for PD_RFC::UFM_SETUP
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
        // Definitions for PD_RFC::UFM_WDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT = 0x3;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_UFM_WDAT_RESET = 0x0;
        // Definitions for PD_RFC::UFM_RDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT = 0x4;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for PD_RFC::ATTEN
        constexpr  XDB::REG_ADDR_TYPE ATTEN = 0x5;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_LE = 0x2000;
        constexpr   int ATTEN_ATEN_LE_OFFSET = 13;
        constexpr   int ATTEN_ATEN_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_SEL_WE = 0x1000;
        constexpr   int ATTEN_ATEN_SEL_WE_OFFSET = 12;
        constexpr   int ATTEN_ATEN_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_SEL = 0xf00;
        constexpr   int ATTEN_ATEN_SEL_OFFSET = 8;
        constexpr   int ATTEN_ATEN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_DAT_WE = 0x80;
        constexpr   int ATTEN_ATEN_DAT_WE_OFFSET = 7;
        constexpr   int ATTEN_ATEN_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_ATEN_DAT_RESET = 0x0;
        // Definitions for PD_RFC::DET_ENA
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
        // Definitions for PD_RFC::PWR_ENA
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
      // End Module PD
      // Begin Module D
        // Definitions for D_RFD::D_IN_MODE
        constexpr  XDB::REG_ADDR_TYPE D_IN_MODE = 0xc;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_SW116_WE = 0x80;
        constexpr   int D_IN_MODE_SW116_WE_OFFSET = 7;
        constexpr   int D_IN_MODE_SW116_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_SW116 = 0x40;
        constexpr   int D_IN_MODE_SW116_OFFSET = 6;
        constexpr   int D_IN_MODE_SW116_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_SW115_WE = 0x20;
        constexpr   int D_IN_MODE_SW115_WE_OFFSET = 5;
        constexpr   int D_IN_MODE_SW115_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_SW115 = 0x10;
        constexpr   int D_IN_MODE_SW115_OFFSET = 4;
        constexpr   int D_IN_MODE_SW115_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_SW112_WE = 0x8;
        constexpr   int D_IN_MODE_SW112_WE_OFFSET = 3;
        constexpr   int D_IN_MODE_SW112_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_SW112 = 0x4;
        constexpr   int D_IN_MODE_SW112_OFFSET = 2;
        constexpr   int D_IN_MODE_SW112_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_SW111_WE = 0x2;
        constexpr   int D_IN_MODE_SW111_WE_OFFSET = 1;
        constexpr   int D_IN_MODE_SW111_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_SW111 = 0x1;
        constexpr   int D_IN_MODE_SW111_OFFSET = 0;
        constexpr   int D_IN_MODE_SW111_RESET = 0x0;
        // Definitions for D_RFD::D_OUT_MODE1
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE1 = 0xd;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_SW129_WE = 0x2000;
        constexpr   int D_OUT_MODE1_SW129_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE1_SW129_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_SW129 = 0x1000;
        constexpr   int D_OUT_MODE1_SW129_OFFSET = 12;
        constexpr   int D_OUT_MODE1_SW129_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_J1_WE = 0x800;
        constexpr   int D_OUT_MODE1_J1_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE1_J1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_SW125 = 0x400;
        constexpr   int D_OUT_MODE1_SW125_OFFSET = 10;
        constexpr   int D_OUT_MODE1_SW125_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_SW126 = 0x200;
        constexpr   int D_OUT_MODE1_SW126_OFFSET = 9;
        constexpr   int D_OUT_MODE1_SW126_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_SW128 = 0x100;
        constexpr   int D_OUT_MODE1_SW128_OFFSET = 8;
        constexpr   int D_OUT_MODE1_SW128_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_SW134_WE = 0x20;
        constexpr   int D_OUT_MODE1_SW134_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE1_SW134_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_SW134 = 0x10;
        constexpr   int D_OUT_MODE1_SW134_OFFSET = 4;
        constexpr   int D_OUT_MODE1_SW134_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_J2_WE = 0x8;
        constexpr   int D_OUT_MODE1_J2_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE1_J2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_SW130 = 0x4;
        constexpr   int D_OUT_MODE1_SW130_OFFSET = 2;
        constexpr   int D_OUT_MODE1_SW130_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_SW131 = 0x2;
        constexpr   int D_OUT_MODE1_SW131_OFFSET = 1;
        constexpr   int D_OUT_MODE1_SW131_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_SW133 = 0x1;
        constexpr   int D_OUT_MODE1_SW133_OFFSET = 0;
        constexpr   int D_OUT_MODE1_SW133_RESET = 0x0;
        // Definitions for D_RFD::D_OUT_MODE2
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE2 = 0xe;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_SW139_WE = 0x2000;
        constexpr   int D_OUT_MODE2_SW139_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE2_SW139_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_SW139 = 0x1000;
        constexpr   int D_OUT_MODE2_SW139_OFFSET = 12;
        constexpr   int D_OUT_MODE2_SW139_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_J3_WE = 0x800;
        constexpr   int D_OUT_MODE2_J3_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE2_J3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_SW135 = 0x400;
        constexpr   int D_OUT_MODE2_SW135_OFFSET = 10;
        constexpr   int D_OUT_MODE2_SW135_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_SW136 = 0x200;
        constexpr   int D_OUT_MODE2_SW136_OFFSET = 9;
        constexpr   int D_OUT_MODE2_SW136_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_SW138 = 0x100;
        constexpr   int D_OUT_MODE2_SW138_OFFSET = 8;
        constexpr   int D_OUT_MODE2_SW138_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_SW144_WE = 0x20;
        constexpr   int D_OUT_MODE2_SW144_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE2_SW144_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_SW144 = 0x10;
        constexpr   int D_OUT_MODE2_SW144_OFFSET = 4;
        constexpr   int D_OUT_MODE2_SW144_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_J4_WE = 0x8;
        constexpr   int D_OUT_MODE2_J4_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE2_J4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_SW140 = 0x4;
        constexpr   int D_OUT_MODE2_SW140_OFFSET = 2;
        constexpr   int D_OUT_MODE2_SW140_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_SW141 = 0x2;
        constexpr   int D_OUT_MODE2_SW141_OFFSET = 1;
        constexpr   int D_OUT_MODE2_SW141_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_SW143 = 0x1;
        constexpr   int D_OUT_MODE2_SW143_OFFSET = 0;
        constexpr   int D_OUT_MODE2_SW143_RESET = 0x0;
        // End Module D
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("RF");
            // Module PD
            myRegs.add(new XDB::RegisterInfo("ADC_CONF", ADC_CONF, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT", ADC_DAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN", ATTEN, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ATTEN_ATEN_SEL_WE), static_cast<unsigned int>(ATTEN_ATEN_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_ATEN_DAT_WE), static_cast<unsigned int>(ATTEN_ATEN_DAT), static_cast<const char*>(0)));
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
            // Module D
            myRegs.add(new XDB::RegisterInfo("D_IN_MODE", D_IN_MODE, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_IN_MODE_SW116_WE), static_cast<unsigned int>(D_IN_MODE_SW116),
                           "WE", static_cast<unsigned int>(D_IN_MODE_SW115_WE), static_cast<unsigned int>(D_IN_MODE_SW115),
                           "WE", static_cast<unsigned int>(D_IN_MODE_SW112_WE), static_cast<unsigned int>(D_IN_MODE_SW112),
                           "WE", static_cast<unsigned int>(D_IN_MODE_SW111_WE), static_cast<unsigned int>(D_IN_MODE_SW111), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE1", D_OUT_MODE1, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_SW129_WE), static_cast<unsigned int>(D_OUT_MODE1_SW129),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_J1_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_SW134_WE), static_cast<unsigned int>(D_OUT_MODE1_SW134),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_J2_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE2", D_OUT_MODE2, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_SW139_WE), static_cast<unsigned int>(D_OUT_MODE2_SW139),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_J3_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_SW144_WE), static_cast<unsigned int>(D_OUT_MODE2_SW144),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_J4_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End RF

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        RF::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace MUX_ONLY
    namespace MOD_ANY {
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
        constexpr   XDB::REG_MASK_TYPE REV_RESET_MODREV = 0x700;
        constexpr   int REV_RESET_MODREV_OFFSET = 8;
        constexpr   int REV_RESET_MODREV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE REV_RESET_REV = 0xff;
        constexpr   int REV_RESET_REV_OFFSET = 0;
        constexpr   int REV_RESET_REV_RESET = 0x0;
        // Definitions for PD_RFC::UFM_SETUP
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
        // Definitions for PD_RFC::UFM_WDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_WDAT = 0x3;
        constexpr   XDB::REG_MASK_TYPE UFM_WDAT_UFM_WDAT = 0xffff;
        constexpr   int UFM_WDAT_UFM_WDAT_OFFSET = 0;
        constexpr   int UFM_WDAT_UFM_WDAT_RESET = 0x0;
        // Definitions for PD_RFC::UFM_RDAT
        constexpr  XDB::REG_ADDR_TYPE UFM_RDAT = 0x4;
        constexpr   XDB::REG_MASK_TYPE UFM_RDAT_RF32PD_UFM_RDAT = 0xffff;
        constexpr   int UFM_RDAT_RF32PD_UFM_RDAT_OFFSET = 0;
        constexpr   int UFM_RDAT_RF32PD_UFM_RDAT_RESET = 0x0;
        // Definitions for PD_RFC::ATTEN
        constexpr  XDB::REG_ADDR_TYPE ATTEN = 0x5;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_LE = 0x2000;
        constexpr   int ATTEN_ATEN_LE_OFFSET = 13;
        constexpr   int ATTEN_ATEN_LE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_SEL_WE = 0x1000;
        constexpr   int ATTEN_ATEN_SEL_WE_OFFSET = 12;
        constexpr   int ATTEN_ATEN_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_SEL = 0xf00;
        constexpr   int ATTEN_ATEN_SEL_OFFSET = 8;
        constexpr   int ATTEN_ATEN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_DAT_WE = 0x80;
        constexpr   int ATTEN_ATEN_DAT_WE_OFFSET = 7;
        constexpr   int ATTEN_ATEN_DAT_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ATTEN_ATEN_DAT = 0x7f;
        constexpr   int ATTEN_ATEN_DAT_OFFSET = 0;
        constexpr   int ATTEN_ATEN_DAT_RESET = 0x0;
        // Definitions for PD_RFC::DET_ENA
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
        // Definitions for PD_RFC::PWR_ENA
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
      // End Module PD
      // Begin Module D
        // Definitions for D_RFD::D_IN_MODE
        constexpr  XDB::REG_ADDR_TYPE D_IN_MODE = 0xc;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_SW116_WE = 0x80;
        constexpr   int D_IN_MODE_SW116_WE_OFFSET = 7;
        constexpr   int D_IN_MODE_SW116_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_SW116 = 0x40;
        constexpr   int D_IN_MODE_SW116_OFFSET = 6;
        constexpr   int D_IN_MODE_SW116_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_SW115_WE = 0x20;
        constexpr   int D_IN_MODE_SW115_WE_OFFSET = 5;
        constexpr   int D_IN_MODE_SW115_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_SW115 = 0x10;
        constexpr   int D_IN_MODE_SW115_OFFSET = 4;
        constexpr   int D_IN_MODE_SW115_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_SW112_WE = 0x8;
        constexpr   int D_IN_MODE_SW112_WE_OFFSET = 3;
        constexpr   int D_IN_MODE_SW112_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_SW112 = 0x4;
        constexpr   int D_IN_MODE_SW112_OFFSET = 2;
        constexpr   int D_IN_MODE_SW112_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_SW111_WE = 0x2;
        constexpr   int D_IN_MODE_SW111_WE_OFFSET = 1;
        constexpr   int D_IN_MODE_SW111_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_IN_MODE_SW111 = 0x1;
        constexpr   int D_IN_MODE_SW111_OFFSET = 0;
        constexpr   int D_IN_MODE_SW111_RESET = 0x0;
        // Definitions for D_RFD::D_OUT_MODE1
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE1 = 0xd;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_SW129_WE = 0x2000;
        constexpr   int D_OUT_MODE1_SW129_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE1_SW129_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_SW129 = 0x1000;
        constexpr   int D_OUT_MODE1_SW129_OFFSET = 12;
        constexpr   int D_OUT_MODE1_SW129_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_J1_WE = 0x800;
        constexpr   int D_OUT_MODE1_J1_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE1_J1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_SW125 = 0x400;
        constexpr   int D_OUT_MODE1_SW125_OFFSET = 10;
        constexpr   int D_OUT_MODE1_SW125_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_SW126 = 0x200;
        constexpr   int D_OUT_MODE1_SW126_OFFSET = 9;
        constexpr   int D_OUT_MODE1_SW126_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_SW128 = 0x100;
        constexpr   int D_OUT_MODE1_SW128_OFFSET = 8;
        constexpr   int D_OUT_MODE1_SW128_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_SW134_WE = 0x20;
        constexpr   int D_OUT_MODE1_SW134_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE1_SW134_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_SW134 = 0x10;
        constexpr   int D_OUT_MODE1_SW134_OFFSET = 4;
        constexpr   int D_OUT_MODE1_SW134_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_J2_WE = 0x8;
        constexpr   int D_OUT_MODE1_J2_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE1_J2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_SW130 = 0x4;
        constexpr   int D_OUT_MODE1_SW130_OFFSET = 2;
        constexpr   int D_OUT_MODE1_SW130_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_SW131 = 0x2;
        constexpr   int D_OUT_MODE1_SW131_OFFSET = 1;
        constexpr   int D_OUT_MODE1_SW131_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE1_SW133 = 0x1;
        constexpr   int D_OUT_MODE1_SW133_OFFSET = 0;
        constexpr   int D_OUT_MODE1_SW133_RESET = 0x0;
        // Definitions for D_RFD::D_OUT_MODE2
        constexpr  XDB::REG_ADDR_TYPE D_OUT_MODE2 = 0xe;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_SW139_WE = 0x2000;
        constexpr   int D_OUT_MODE2_SW139_WE_OFFSET = 13;
        constexpr   int D_OUT_MODE2_SW139_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_SW139 = 0x1000;
        constexpr   int D_OUT_MODE2_SW139_OFFSET = 12;
        constexpr   int D_OUT_MODE2_SW139_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_J3_WE = 0x800;
        constexpr   int D_OUT_MODE2_J3_WE_OFFSET = 11;
        constexpr   int D_OUT_MODE2_J3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_SW135 = 0x400;
        constexpr   int D_OUT_MODE2_SW135_OFFSET = 10;
        constexpr   int D_OUT_MODE2_SW135_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_SW136 = 0x200;
        constexpr   int D_OUT_MODE2_SW136_OFFSET = 9;
        constexpr   int D_OUT_MODE2_SW136_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_SW138 = 0x100;
        constexpr   int D_OUT_MODE2_SW138_OFFSET = 8;
        constexpr   int D_OUT_MODE2_SW138_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_SW144_WE = 0x20;
        constexpr   int D_OUT_MODE2_SW144_WE_OFFSET = 5;
        constexpr   int D_OUT_MODE2_SW144_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_SW144 = 0x10;
        constexpr   int D_OUT_MODE2_SW144_OFFSET = 4;
        constexpr   int D_OUT_MODE2_SW144_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_J4_WE = 0x8;
        constexpr   int D_OUT_MODE2_J4_WE_OFFSET = 3;
        constexpr   int D_OUT_MODE2_J4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_SW140 = 0x4;
        constexpr   int D_OUT_MODE2_SW140_OFFSET = 2;
        constexpr   int D_OUT_MODE2_SW140_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_SW141 = 0x2;
        constexpr   int D_OUT_MODE2_SW141_OFFSET = 1;
        constexpr   int D_OUT_MODE2_SW141_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE D_OUT_MODE2_SW143 = 0x1;
        constexpr   int D_OUT_MODE2_SW143_OFFSET = 0;
        constexpr   int D_OUT_MODE2_SW143_RESET = 0x0;
      // End Module D
      // Begin Module P
        // Definitions for P_RFP::SWITCH_A
        constexpr  XDB::REG_ADDR_TYPE SWITCH_A = 0x10;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_NOISE_ON_WE = 0x200;
        constexpr   int SWITCH_A_NOISE_ON_WE_OFFSET = 9;
        constexpr   int SWITCH_A_NOISE_ON_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_NOISE_ON = 0x100;
        constexpr   int SWITCH_A_NOISE_ON_OFFSET = 8;
        constexpr   int SWITCH_A_NOISE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SWA_1_WE = 0x80;
        constexpr   int SWITCH_A_SWA_1_WE_OFFSET = 7;
        constexpr   int SWITCH_A_SWA_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW01 = 0x40;
        constexpr   int SWITCH_A_SW01_OFFSET = 6;
        constexpr   int SWITCH_A_SW01_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW15 = 0x20;
        constexpr   int SWITCH_A_SW15_OFFSET = 5;
        constexpr   int SWITCH_A_SW15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW16 = 0x10;
        constexpr   int SWITCH_A_SW16_OFFSET = 4;
        constexpr   int SWITCH_A_SW16_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SWA_0_WE = 0x8;
        constexpr   int SWITCH_A_SWA_0_WE_OFFSET = 3;
        constexpr   int SWITCH_A_SWA_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW10 = 0x4;
        constexpr   int SWITCH_A_SW10_OFFSET = 2;
        constexpr   int SWITCH_A_SW10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW17 = 0x2;
        constexpr   int SWITCH_A_SW17_OFFSET = 1;
        constexpr   int SWITCH_A_SW17_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_A_SW18 = 0x1;
        constexpr   int SWITCH_A_SW18_OFFSET = 0;
        constexpr   int SWITCH_A_SW18_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_B
        constexpr  XDB::REG_ADDR_TYPE SWITCH_B = 0x11;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_GRP_WE = 0x800;
        constexpr   int SWITCH_B_GRP_WE_OFFSET = 11;
        constexpr   int SWITCH_B_GRP_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW11 = 0x400;
        constexpr   int SWITCH_B_SW11_OFFSET = 10;
        constexpr   int SWITCH_B_SW11_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW12 = 0x200;
        constexpr   int SWITCH_B_SW12_OFFSET = 9;
        constexpr   int SWITCH_B_SW12_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW19 = 0x100;
        constexpr   int SWITCH_B_SW19_OFFSET = 8;
        constexpr   int SWITCH_B_SW19_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW09_WE = 0x80;
        constexpr   int SWITCH_B_SW09_WE_OFFSET = 7;
        constexpr   int SWITCH_B_SW09_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW09 = 0x40;
        constexpr   int SWITCH_B_SW09_OFFSET = 6;
        constexpr   int SWITCH_B_SW09_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW02_WE = 0x20;
        constexpr   int SWITCH_B_SW02_WE_OFFSET = 5;
        constexpr   int SWITCH_B_SW02_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW02 = 0x10;
        constexpr   int SWITCH_B_SW02_OFFSET = 4;
        constexpr   int SWITCH_B_SW02_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW08_WE = 0x8;
        constexpr   int SWITCH_B_SW08_WE_OFFSET = 3;
        constexpr   int SWITCH_B_SW08_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW08 = 0x4;
        constexpr   int SWITCH_B_SW08_OFFSET = 2;
        constexpr   int SWITCH_B_SW08_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW04_WE = 0x2;
        constexpr   int SWITCH_B_SW04_WE_OFFSET = 1;
        constexpr   int SWITCH_B_SW04_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_B_SW04 = 0x1;
        constexpr   int SWITCH_B_SW04_OFFSET = 0;
        constexpr   int SWITCH_B_SW04_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_C
        constexpr  XDB::REG_ADDR_TYPE SWITCH_C = 0x12;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SWC_3_WE = 0x8000;
        constexpr   int SWITCH_C_SWC_3_WE_OFFSET = 15;
        constexpr   int SWITCH_C_SWC_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW20 = 0x4000;
        constexpr   int SWITCH_C_SW20_OFFSET = 14;
        constexpr   int SWITCH_C_SW20_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW21 = 0x2000;
        constexpr   int SWITCH_C_SW21_OFFSET = 13;
        constexpr   int SWITCH_C_SW21_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW22 = 0x1000;
        constexpr   int SWITCH_C_SW22_OFFSET = 12;
        constexpr   int SWITCH_C_SW22_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SWC_2_WE = 0x800;
        constexpr   int SWITCH_C_SWC_2_WE_OFFSET = 11;
        constexpr   int SWITCH_C_SWC_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW23 = 0x400;
        constexpr   int SWITCH_C_SW23_OFFSET = 10;
        constexpr   int SWITCH_C_SW23_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW24 = 0x200;
        constexpr   int SWITCH_C_SW24_OFFSET = 9;
        constexpr   int SWITCH_C_SW24_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW25 = 0x100;
        constexpr   int SWITCH_C_SW25_OFFSET = 8;
        constexpr   int SWITCH_C_SW25_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SWC_1_WE = 0x80;
        constexpr   int SWITCH_C_SWC_1_WE_OFFSET = 7;
        constexpr   int SWITCH_C_SWC_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW26 = 0x40;
        constexpr   int SWITCH_C_SW26_OFFSET = 6;
        constexpr   int SWITCH_C_SW26_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW27 = 0x20;
        constexpr   int SWITCH_C_SW27_OFFSET = 5;
        constexpr   int SWITCH_C_SW27_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW28 = 0x10;
        constexpr   int SWITCH_C_SW28_OFFSET = 4;
        constexpr   int SWITCH_C_SW28_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SWC_0_WE = 0x8;
        constexpr   int SWITCH_C_SWC_0_WE_OFFSET = 3;
        constexpr   int SWITCH_C_SWC_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW29 = 0x4;
        constexpr   int SWITCH_C_SW29_OFFSET = 2;
        constexpr   int SWITCH_C_SW29_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW30 = 0x2;
        constexpr   int SWITCH_C_SW30_OFFSET = 1;
        constexpr   int SWITCH_C_SW30_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_C_SW31 = 0x1;
        constexpr   int SWITCH_C_SW31_OFFSET = 0;
        constexpr   int SWITCH_C_SW31_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_D
        constexpr  XDB::REG_ADDR_TYPE SWITCH_D = 0x13;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW32_WE = 0x20;
        constexpr   int SWITCH_D_SW32_WE_OFFSET = 5;
        constexpr   int SWITCH_D_SW32_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW32 = 0x10;
        constexpr   int SWITCH_D_SW32_OFFSET = 4;
        constexpr   int SWITCH_D_SW32_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW33_WE = 0x8;
        constexpr   int SWITCH_D_SW33_WE_OFFSET = 3;
        constexpr   int SWITCH_D_SW33_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW33 = 0x4;
        constexpr   int SWITCH_D_SW33_OFFSET = 2;
        constexpr   int SWITCH_D_SW33_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW34_WE = 0x2;
        constexpr   int SWITCH_D_SW34_WE_OFFSET = 1;
        constexpr   int SWITCH_D_SW34_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_D_SW34 = 0x1;
        constexpr   int SWITCH_D_SW34_OFFSET = 0;
        constexpr   int SWITCH_D_SW34_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_E
        constexpr  XDB::REG_ADDR_TYPE SWITCH_E = 0x14;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW35_WE = 0x8000;
        constexpr   int SWITCH_E_SW35_WE_OFFSET = 15;
        constexpr   int SWITCH_E_SW35_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW35 = 0x4000;
        constexpr   int SWITCH_E_SW35_OFFSET = 14;
        constexpr   int SWITCH_E_SW35_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW36_WE = 0x2000;
        constexpr   int SWITCH_E_SW36_WE_OFFSET = 13;
        constexpr   int SWITCH_E_SW36_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW36 = 0x1000;
        constexpr   int SWITCH_E_SW36_OFFSET = 12;
        constexpr   int SWITCH_E_SW36_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW37_WE = 0x800;
        constexpr   int SWITCH_E_SW37_WE_OFFSET = 11;
        constexpr   int SWITCH_E_SW37_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW37 = 0x400;
        constexpr   int SWITCH_E_SW37_OFFSET = 10;
        constexpr   int SWITCH_E_SW37_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW38_WE = 0x200;
        constexpr   int SWITCH_E_SW38_WE_OFFSET = 9;
        constexpr   int SWITCH_E_SW38_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW38 = 0x100;
        constexpr   int SWITCH_E_SW38_OFFSET = 8;
        constexpr   int SWITCH_E_SW38_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW07_WE = 0x80;
        constexpr   int SWITCH_E_SW07_WE_OFFSET = 7;
        constexpr   int SWITCH_E_SW07_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW07 = 0x40;
        constexpr   int SWITCH_E_SW07_OFFSET = 6;
        constexpr   int SWITCH_E_SW07_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW06_WE = 0x20;
        constexpr   int SWITCH_E_SW06_WE_OFFSET = 5;
        constexpr   int SWITCH_E_SW06_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW06 = 0x10;
        constexpr   int SWITCH_E_SW06_OFFSET = 4;
        constexpr   int SWITCH_E_SW06_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW05_WE = 0x8;
        constexpr   int SWITCH_E_SW05_WE_OFFSET = 3;
        constexpr   int SWITCH_E_SW05_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW05 = 0x4;
        constexpr   int SWITCH_E_SW05_OFFSET = 2;
        constexpr   int SWITCH_E_SW05_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW03_WE = 0x2;
        constexpr   int SWITCH_E_SW03_WE_OFFSET = 1;
        constexpr   int SWITCH_E_SW03_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_E_SW03 = 0x1;
        constexpr   int SWITCH_E_SW03_OFFSET = 0;
        constexpr   int SWITCH_E_SW03_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_F
        constexpr  XDB::REG_ADDR_TYPE SWITCH_F = 0x15;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SWF_3_WE = 0x2000;
        constexpr   int SWITCH_F_SWF_3_WE_OFFSET = 13;
        constexpr   int SWITCH_F_SWF_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW39_V1 = 0x1000;
        constexpr   int SWITCH_F_SW39_V1_OFFSET = 12;
        constexpr   int SWITCH_F_SW39_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW40_V1 = 0x800;
        constexpr   int SWITCH_F_SW40_V1_OFFSET = 11;
        constexpr   int SWITCH_F_SW40_V1_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SWF_2_WE = 0x400;
        constexpr   int SWITCH_F_SWF_2_WE_OFFSET = 10;
        constexpr   int SWITCH_F_SWF_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW39_V2 = 0x200;
        constexpr   int SWITCH_F_SW39_V2_OFFSET = 9;
        constexpr   int SWITCH_F_SW39_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW40_V2 = 0x100;
        constexpr   int SWITCH_F_SW40_V2_OFFSET = 8;
        constexpr   int SWITCH_F_SW40_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SWF_1_WE = 0x80;
        constexpr   int SWITCH_F_SWF_1_WE_OFFSET = 7;
        constexpr   int SWITCH_F_SWF_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW43 = 0x40;
        constexpr   int SWITCH_F_SW43_OFFSET = 6;
        constexpr   int SWITCH_F_SW43_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW44 = 0x20;
        constexpr   int SWITCH_F_SW44_OFFSET = 5;
        constexpr   int SWITCH_F_SW44_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW45 = 0x10;
        constexpr   int SWITCH_F_SW45_OFFSET = 4;
        constexpr   int SWITCH_F_SW45_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SWF_0_WE = 0x8;
        constexpr   int SWITCH_F_SWF_0_WE_OFFSET = 3;
        constexpr   int SWITCH_F_SWF_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW46 = 0x4;
        constexpr   int SWITCH_F_SW46_OFFSET = 2;
        constexpr   int SWITCH_F_SW46_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW47 = 0x2;
        constexpr   int SWITCH_F_SW47_OFFSET = 1;
        constexpr   int SWITCH_F_SW47_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_F_SW48 = 0x1;
        constexpr   int SWITCH_F_SW48_OFFSET = 0;
        constexpr   int SWITCH_F_SW48_RESET = 0x1;
        // Definitions for P_RFP::SWITCH_G
        constexpr  XDB::REG_ADDR_TYPE SWITCH_G = 0x16;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SW49_WE = 0x10;
        constexpr   int SWITCH_G_SW49_WE_OFFSET = 4;
        constexpr   int SWITCH_G_SW49_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SW49 = 0x8;
        constexpr   int SWITCH_G_SW49_OFFSET = 3;
        constexpr   int SWITCH_G_SW49_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SWF_2_WE = 0x4;
        constexpr   int SWITCH_G_SWF_2_WE_OFFSET = 2;
        constexpr   int SWITCH_G_SWF_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SW50 = 0x2;
        constexpr   int SWITCH_G_SW50_OFFSET = 1;
        constexpr   int SWITCH_G_SW50_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_G_SW51 = 0x1;
        constexpr   int SWITCH_G_SW51_OFFSET = 0;
        constexpr   int SWITCH_G_SW51_RESET = 0x0;
        // Definitions for P_RFP::SWITCH_H
        constexpr  XDB::REG_ADDR_TYPE SWITCH_H = 0x17;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SWH_3_WE = 0x8000;
        constexpr   int SWITCH_H_SWH_3_WE_OFFSET = 15;
        constexpr   int SWITCH_H_SWH_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW56_V3 = 0x4000;
        constexpr   int SWITCH_H_SW56_V3_OFFSET = 14;
        constexpr   int SWITCH_H_SW56_V3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW58_V3 = 0x2000;
        constexpr   int SWITCH_H_SW58_V3_OFFSET = 13;
        constexpr   int SWITCH_H_SW58_V3_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SWH_2_WE = 0x1000;
        constexpr   int SWITCH_H_SWH_2_WE_OFFSET = 12;
        constexpr   int SWITCH_H_SWH_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW13_V3 = 0x800;
        constexpr   int SWITCH_H_SW13_V3_OFFSET = 11;
        constexpr   int SWITCH_H_SW13_V3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW14_V3 = 0x400;
        constexpr   int SWITCH_H_SW14_V3_OFFSET = 10;
        constexpr   int SWITCH_H_SW14_V3_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SWH_1_WE = 0x200;
        constexpr   int SWITCH_H_SWH_1_WE_OFFSET = 9;
        constexpr   int SWITCH_H_SWH_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW58_V1 = 0x100;
        constexpr   int SWITCH_H_SW58_V1_OFFSET = 8;
        constexpr   int SWITCH_H_SW58_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW56_V1 = 0x80;
        constexpr   int SWITCH_H_SW56_V1_OFFSET = 7;
        constexpr   int SWITCH_H_SW56_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW56_V2 = 0x40;
        constexpr   int SWITCH_H_SW56_V2_OFFSET = 6;
        constexpr   int SWITCH_H_SW56_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW58_V2 = 0x20;
        constexpr   int SWITCH_H_SW58_V2_OFFSET = 5;
        constexpr   int SWITCH_H_SW58_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SWH_0_WE = 0x10;
        constexpr   int SWITCH_H_SWH_0_WE_OFFSET = 4;
        constexpr   int SWITCH_H_SWH_0_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW13_V2 = 0x8;
        constexpr   int SWITCH_H_SW13_V2_OFFSET = 3;
        constexpr   int SWITCH_H_SW13_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW13_V1 = 0x4;
        constexpr   int SWITCH_H_SW13_V1_OFFSET = 2;
        constexpr   int SWITCH_H_SW13_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW14_V2 = 0x2;
        constexpr   int SWITCH_H_SW14_V2_OFFSET = 1;
        constexpr   int SWITCH_H_SW14_V2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE SWITCH_H_SW14_V1 = 0x1;
        constexpr   int SWITCH_H_SW14_V1_OFFSET = 0;
        constexpr   int SWITCH_H_SW14_V1_RESET = 0x1;
        // Definitions for P_RFP::DIGIPOT0
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT0 = 0x18;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_DP0_RDACBIT = 0x200;
        constexpr   int DIGIPOT0_DP0_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT0_DP0_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_DP0_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT0_DP0_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT0_DP0_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT0_DP0_SCALE = 0xff;
        constexpr   int DIGIPOT0_DP0_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT0_DP0_SCALE_RESET = 0x0;
        // Definitions for P_RFP::DIGIPOT1
        constexpr  XDB::REG_ADDR_TYPE DIGIPOT1 = 0x19;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_DP1_RDACBIT = 0x200;
        constexpr   int DIGIPOT1_DP1_RDACBIT_OFFSET = 9;
        constexpr   int DIGIPOT1_DP1_RDACBIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_DP1_SHUTDOWN = 0x100;
        constexpr   int DIGIPOT1_DP1_SHUTDOWN_OFFSET = 8;
        constexpr   int DIGIPOT1_DP1_SHUTDOWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DIGIPOT1_DP1_SCALE = 0xff;
        constexpr   int DIGIPOT1_DP1_SCALE_OFFSET = 0;
        constexpr   int DIGIPOT1_DP1_SCALE_RESET = 0x0;
        // Definitions for P_RFP::ANA_MUX
        constexpr  XDB::REG_ADDR_TYPE ANA_MUX = 0x1a;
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
        // Definitions for P_RFP::P_P11P5_SW_CTRL
        constexpr  XDB::REG_ADDR_TYPE P_P11P5_SW_CTRL = 0x1b;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_P11P5_WE = 0x2;
        constexpr   int P_P11P5_SW_CTRL_P11P5_WE_OFFSET = 1;
        constexpr   int P_P11P5_SW_CTRL_P11P5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE P_P11P5_SW_CTRL_P11P5 = 0x1;
        constexpr   int P_P11P5_SW_CTRL_P11P5_OFFSET = 0;
        constexpr   int P_P11P5_SW_CTRL_P11P5_RESET = 0x0;
        // End Module P
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("RF");
            // Module PD
            myRegs.add(new XDB::RegisterInfo("ADC_CONF", ADC_CONF, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("ADC_DAT", ADC_DAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("ATTEN", ATTEN, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ATTEN_ATEN_SEL_WE), static_cast<unsigned int>(ATTEN_ATEN_SEL),
                           "WE", static_cast<unsigned int>(ATTEN_ATEN_DAT_WE), static_cast<unsigned int>(ATTEN_ATEN_DAT), static_cast<const char*>(0)));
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
            // Module D
            myRegs.add(new XDB::RegisterInfo("D_IN_MODE", D_IN_MODE, 0, 0xff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_IN_MODE_SW116_WE), static_cast<unsigned int>(D_IN_MODE_SW116),
                           "WE", static_cast<unsigned int>(D_IN_MODE_SW115_WE), static_cast<unsigned int>(D_IN_MODE_SW115),
                           "WE", static_cast<unsigned int>(D_IN_MODE_SW112_WE), static_cast<unsigned int>(D_IN_MODE_SW112),
                           "WE", static_cast<unsigned int>(D_IN_MODE_SW111_WE), static_cast<unsigned int>(D_IN_MODE_SW111), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE1", D_OUT_MODE1, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_SW129_WE), static_cast<unsigned int>(D_OUT_MODE1_SW129),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_J1_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_SW134_WE), static_cast<unsigned int>(D_OUT_MODE1_SW134),
                           "WE", static_cast<unsigned int>(D_OUT_MODE1_J2_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("D_OUT_MODE2", D_OUT_MODE2, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_SW139_WE), static_cast<unsigned int>(D_OUT_MODE2_SW139),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_J3_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_SW144_WE), static_cast<unsigned int>(D_OUT_MODE2_SW144),
                           "WE", static_cast<unsigned int>(D_OUT_MODE2_J4_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            // Module P
            myRegs.add(new XDB::RegisterInfo("ANA_MUX", ANA_MUX, 0, 0x7fe0),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(ANA_MUX_ANAMUX_C_WE), static_cast<unsigned int>(0x3c00),
                           "WE", static_cast<unsigned int>(ANA_MUX_ANAMUX_B_WE), static_cast<unsigned int>(0x1e0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT0", DIGIPOT0, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("DIGIPOT1", DIGIPOT1, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("P_P11P5_SW_CTRL", P_P11P5_SW_CTRL, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(P_P11P5_SW_CTRL_P11P5_WE), static_cast<unsigned int>(P_P11P5_SW_CTRL_P11P5_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_A", SWITCH_A, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_A_NOISE_ON_WE), static_cast<unsigned int>(SWITCH_A_NOISE_ON),
                           "WE", static_cast<unsigned int>(SWITCH_A_SWA_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(SWITCH_A_SWA_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_B", SWITCH_B, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_B_GRP_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_B_SW09_WE), static_cast<unsigned int>(SWITCH_B_SW09),
                           "WE", static_cast<unsigned int>(SWITCH_B_SW02_WE), static_cast<unsigned int>(SWITCH_B_SW02),
                           "WE", static_cast<unsigned int>(SWITCH_B_SW08_WE), static_cast<unsigned int>(SWITCH_B_SW08),
                           "WE", static_cast<unsigned int>(SWITCH_B_SW04_WE), static_cast<unsigned int>(SWITCH_B_SW04), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_C", SWITCH_C, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_C_SWC_3_WE), static_cast<unsigned int>(0x7000),
                           "WE", static_cast<unsigned int>(SWITCH_C_SWC_2_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(SWITCH_C_SWC_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(SWITCH_C_SWC_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_D", SWITCH_D, 0, 0x3f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_D_SW32_WE), static_cast<unsigned int>(SWITCH_D_SW32),
                           "WE", static_cast<unsigned int>(SWITCH_D_SW33_WE), static_cast<unsigned int>(SWITCH_D_SW33),
                           "WE", static_cast<unsigned int>(SWITCH_D_SW34_WE), static_cast<unsigned int>(SWITCH_D_SW34), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_E", SWITCH_E, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_E_SW35_WE), static_cast<unsigned int>(SWITCH_E_SW35),
                           "WE", static_cast<unsigned int>(SWITCH_E_SW36_WE), static_cast<unsigned int>(SWITCH_E_SW36),
                           "WE", static_cast<unsigned int>(SWITCH_E_SW37_WE), static_cast<unsigned int>(SWITCH_E_SW37),
                           "WE", static_cast<unsigned int>(SWITCH_E_SW38_WE), static_cast<unsigned int>(SWITCH_E_SW38),
                           "WE", static_cast<unsigned int>(SWITCH_E_SW07_WE), static_cast<unsigned int>(SWITCH_E_SW07),
                           "WE", static_cast<unsigned int>(SWITCH_E_SW06_WE), static_cast<unsigned int>(SWITCH_E_SW06),
                           "WE", static_cast<unsigned int>(SWITCH_E_SW05_WE), static_cast<unsigned int>(SWITCH_E_SW05),
                           "WE", static_cast<unsigned int>(SWITCH_E_SW03_WE), static_cast<unsigned int>(SWITCH_E_SW03), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_F", SWITCH_F, 0, 0x3fff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_F_SWF_3_WE), static_cast<unsigned int>(0x1800),
                           "WE", static_cast<unsigned int>(SWITCH_F_SWF_2_WE), static_cast<unsigned int>(0x300),
                           "WE", static_cast<unsigned int>(SWITCH_F_SWF_1_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(SWITCH_F_SWF_0_WE), static_cast<unsigned int>(0x7), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_G", SWITCH_G, 0, 0x1f),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_G_SW49_WE), static_cast<unsigned int>(SWITCH_G_SW49),
                           "WE", static_cast<unsigned int>(SWITCH_G_SWF_2_WE), static_cast<unsigned int>(0x3), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("SWITCH_H", SWITCH_H, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(SWITCH_H_SWH_3_WE), static_cast<unsigned int>(0x6000),
                           "WE", static_cast<unsigned int>(SWITCH_H_SWH_2_WE), static_cast<unsigned int>(0xc00),
                           "WE", static_cast<unsigned int>(SWITCH_H_SWH_1_WE), static_cast<unsigned int>(0x1e0),
                           "WE", static_cast<unsigned int>(SWITCH_H_SWH_0_WE), static_cast<unsigned int>(0xf), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End RF

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        RF::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace MOD_ANY
  } // namespace REDDRAGON_BRICK
} // namespace LTXC

#endif   // end of file
