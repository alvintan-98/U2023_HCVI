#if !defined(_XSeries_DCTM_H_)
#define _XSeries_DCTM_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace XSeries_DCTM {
    namespace BIG {
      namespace DCTM { 
     // Begin Module CS_0
        // Definitions for CS_0_rev0::DCTM_BDID
        constexpr  XDB::REG_ADDR_TYPE DCTM_BDID = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BDID_BOARD_MANUFACTURER = 0x4000;
        constexpr   int DCTM_BDID_BOARD_MANUFACTURER_OFFSET = 14;
        constexpr   int DCTM_BDID_BOARD_MANUFACTURER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BDID_BOARD_ID = 0x3fff;
        constexpr   int DCTM_BDID_BOARD_ID_OFFSET = 0;
        constexpr   int DCTM_BDID_BOARD_ID_RESET = 0x463;
        // Definitions for CS_0_rev0::DCTM_BDEEPROM
        constexpr  XDB::REG_ADDR_TYPE DCTM_BDEEPROM = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_BDEEPROM_FPGA_REVISION = 0xff00;
        constexpr   int DCTM_BDEEPROM_FPGA_REVISION_OFFSET = 8;
        constexpr   int DCTM_BDEEPROM_FPGA_REVISION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BDEEPROM_BRD_I2C_READ_DATA = 0x80;
        constexpr   int DCTM_BDEEPROM_BRD_I2C_READ_DATA_OFFSET = 7;
        constexpr   int DCTM_BDEEPROM_BRD_I2C_READ_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BDEEPROM_BRD_I2C_WRITE_ENABLE = 0x4;
        constexpr   int DCTM_BDEEPROM_BRD_I2C_WRITE_ENABLE_OFFSET = 2;
        constexpr   int DCTM_BDEEPROM_BRD_I2C_WRITE_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BDEEPROM_BRD_I2C_SCLK = 0x2;
        constexpr   int DCTM_BDEEPROM_BRD_I2C_SCLK_OFFSET = 1;
        constexpr   int DCTM_BDEEPROM_BRD_I2C_SCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BDEEPROM_BRD_I2C_WRITE_DATA = 0x1;
        constexpr   int DCTM_BDEEPROM_BRD_I2C_WRITE_DATA_OFFSET = 0;
        constexpr   int DCTM_BDEEPROM_BRD_I2C_WRITE_DATA_RESET = 0x0;
        // Definitions for CS_0_rev0::DCTM_BD_BCNT_H
        constexpr  XDB::REG_ADDR_TYPE DCTM_BD_BCNT_H = 0x4;
        constexpr   XDB::REG_MASK_TYPE DCTM_BD_BCNT_H_CNTH = 0xffff;
        constexpr   int DCTM_BD_BCNT_H_CNTH_OFFSET = 0;
        constexpr   int DCTM_BD_BCNT_H_CNTH_RESET = 0x0;
        // Definitions for CS_0_rev0::DCTM_BD_BCNT_L
        constexpr  XDB::REG_ADDR_TYPE DCTM_BD_BCNT_L = 0x5;
        constexpr   XDB::REG_MASK_TYPE DCTM_BD_BCNT_L_CNTL = 0xffff;
        constexpr   int DCTM_BD_BCNT_L_CNTL_OFFSET = 0;
        constexpr   int DCTM_BD_BCNT_L_CNTL_RESET = 0x0;
        // Definitions for CS_0_rev0::DCTM_BRD_CSR
        constexpr  XDB::REG_ADDR_TYPE DCTM_BRD_CSR = 0x9;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_CSR_BOARD_REV_INDICATOR = 0xc000;
        constexpr   int DCTM_BRD_CSR_BOARD_REV_INDICATOR_OFFSET = 14;
        constexpr   int DCTM_BRD_CSR_BOARD_REV_INDICATOR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_CSR_ACTM = 0x2000;
        constexpr   int DCTM_BRD_CSR_ACTM_OFFSET = 13;
        constexpr   int DCTM_BRD_CSR_ACTM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_CSR_INIT_DONE = 0x1000;
        constexpr   int DCTM_BRD_CSR_INIT_DONE_OFFSET = 12;
        constexpr   int DCTM_BRD_CSR_INIT_DONE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_CSR_LOCK10 = 0x200;
        constexpr   int DCTM_BRD_CSR_LOCK10_OFFSET = 9;
        constexpr   int DCTM_BRD_CSR_LOCK10_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_CSR_LOCK33 = 0x100;
        constexpr   int DCTM_BRD_CSR_LOCK33_OFFSET = 8;
        constexpr   int DCTM_BRD_CSR_LOCK33_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_CSR_BIT7 = 0x80;
        constexpr   int DCTM_BRD_CSR_BIT7_OFFSET = 7;
        constexpr   int DCTM_BRD_CSR_BIT7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_CSR_BIT6 = 0x40;
        constexpr   int DCTM_BRD_CSR_BIT6_OFFSET = 6;
        constexpr   int DCTM_BRD_CSR_BIT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_CSR_BIT5 = 0x20;
        constexpr   int DCTM_BRD_CSR_BIT5_OFFSET = 5;
        constexpr   int DCTM_BRD_CSR_BIT5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_CSR_BIT4 = 0x10;
        constexpr   int DCTM_BRD_CSR_BIT4_OFFSET = 4;
        constexpr   int DCTM_BRD_CSR_BIT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_CSR_RST_INTF = 0x2;
        constexpr   int DCTM_BRD_CSR_RST_INTF_OFFSET = 1;
        constexpr   int DCTM_BRD_CSR_RST_INTF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_CSR_RST_DC_FPGA = 0x1;
        constexpr   int DCTM_BRD_CSR_RST_DC_FPGA_OFFSET = 0;
        constexpr   int DCTM_BRD_CSR_RST_DC_FPGA_RESET = 0x0;
        // Definitions for CS_0_rev0::DCTM_SYNC_TRG_MODE
        constexpr  XDB::REG_ADDR_TYPE DCTM_SYNC_TRG_MODE = 0x10;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_WE14 = 0x8000;
        constexpr   int DCTM_SYNC_TRG_MODE_WE14_OFFSET = 15;
        constexpr   int DCTM_SYNC_TRG_MODE_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_BIT14 = 0x4000;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT14_OFFSET = 14;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_WE12 = 0x2000;
        constexpr   int DCTM_SYNC_TRG_MODE_WE12_OFFSET = 13;
        constexpr   int DCTM_SYNC_TRG_MODE_WE12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_BIT12 = 0x1000;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT12_OFFSET = 12;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_WE10 = 0x800;
        constexpr   int DCTM_SYNC_TRG_MODE_WE10_OFFSET = 11;
        constexpr   int DCTM_SYNC_TRG_MODE_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_BIT10 = 0x400;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT10_OFFSET = 10;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_WE8 = 0x200;
        constexpr   int DCTM_SYNC_TRG_MODE_WE8_OFFSET = 9;
        constexpr   int DCTM_SYNC_TRG_MODE_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_BIT8 = 0x100;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT8_OFFSET = 8;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_WE6 = 0x80;
        constexpr   int DCTM_SYNC_TRG_MODE_WE6_OFFSET = 7;
        constexpr   int DCTM_SYNC_TRG_MODE_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_BIT6 = 0x40;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT6_OFFSET = 6;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_WE4 = 0x20;
        constexpr   int DCTM_SYNC_TRG_MODE_WE4_OFFSET = 5;
        constexpr   int DCTM_SYNC_TRG_MODE_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_BIT4 = 0x10;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT4_OFFSET = 4;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_WE2 = 0x8;
        constexpr   int DCTM_SYNC_TRG_MODE_WE2_OFFSET = 3;
        constexpr   int DCTM_SYNC_TRG_MODE_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_BIT2 = 0x4;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT2_OFFSET = 2;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_WE0 = 0x2;
        constexpr   int DCTM_SYNC_TRG_MODE_WE0_OFFSET = 1;
        constexpr   int DCTM_SYNC_TRG_MODE_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TRG_MODE_BIT0 = 0x1;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT0_OFFSET = 0;
        constexpr   int DCTM_SYNC_TRG_MODE_BIT0_RESET = 0x0;
        // Definitions for CS_0_rev0::DCTM_SYNC_DRV
        constexpr  XDB::REG_ADDR_TYPE DCTM_SYNC_DRV = 0x11;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_WE14 = 0x8000;
        constexpr   int DCTM_SYNC_DRV_WE14_OFFSET = 15;
        constexpr   int DCTM_SYNC_DRV_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_BIT14 = 0x4000;
        constexpr   int DCTM_SYNC_DRV_BIT14_OFFSET = 14;
        constexpr   int DCTM_SYNC_DRV_BIT14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_WE12 = 0x2000;
        constexpr   int DCTM_SYNC_DRV_WE12_OFFSET = 13;
        constexpr   int DCTM_SYNC_DRV_WE12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_BIT12 = 0x1000;
        constexpr   int DCTM_SYNC_DRV_BIT12_OFFSET = 12;
        constexpr   int DCTM_SYNC_DRV_BIT12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_WE10 = 0x800;
        constexpr   int DCTM_SYNC_DRV_WE10_OFFSET = 11;
        constexpr   int DCTM_SYNC_DRV_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_BIT10 = 0x400;
        constexpr   int DCTM_SYNC_DRV_BIT10_OFFSET = 10;
        constexpr   int DCTM_SYNC_DRV_BIT10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_WE8 = 0x200;
        constexpr   int DCTM_SYNC_DRV_WE8_OFFSET = 9;
        constexpr   int DCTM_SYNC_DRV_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_BIT8 = 0x100;
        constexpr   int DCTM_SYNC_DRV_BIT8_OFFSET = 8;
        constexpr   int DCTM_SYNC_DRV_BIT8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_WE6 = 0x80;
        constexpr   int DCTM_SYNC_DRV_WE6_OFFSET = 7;
        constexpr   int DCTM_SYNC_DRV_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_BIT6 = 0x40;
        constexpr   int DCTM_SYNC_DRV_BIT6_OFFSET = 6;
        constexpr   int DCTM_SYNC_DRV_BIT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_WE4 = 0x20;
        constexpr   int DCTM_SYNC_DRV_WE4_OFFSET = 5;
        constexpr   int DCTM_SYNC_DRV_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_BIT4 = 0x10;
        constexpr   int DCTM_SYNC_DRV_BIT4_OFFSET = 4;
        constexpr   int DCTM_SYNC_DRV_BIT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_WE2 = 0x8;
        constexpr   int DCTM_SYNC_DRV_WE2_OFFSET = 3;
        constexpr   int DCTM_SYNC_DRV_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_BIT2 = 0x4;
        constexpr   int DCTM_SYNC_DRV_BIT2_OFFSET = 2;
        constexpr   int DCTM_SYNC_DRV_BIT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_WE0 = 0x2;
        constexpr   int DCTM_SYNC_DRV_WE0_OFFSET = 1;
        constexpr   int DCTM_SYNC_DRV_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_DRV_BIT0 = 0x1;
        constexpr   int DCTM_SYNC_DRV_BIT0_OFFSET = 0;
        constexpr   int DCTM_SYNC_DRV_BIT0_RESET = 0x0;
        // Definitions for CS_0_rev0::DCTM_SYNC_RCV
        constexpr  XDB::REG_ADDR_TYPE DCTM_SYNC_RCV = 0x12;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_WE14 = 0x8000;
        constexpr   int DCTM_SYNC_RCV_WE14_OFFSET = 15;
        constexpr   int DCTM_SYNC_RCV_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_BIT14 = 0x4000;
        constexpr   int DCTM_SYNC_RCV_BIT14_OFFSET = 14;
        constexpr   int DCTM_SYNC_RCV_BIT14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_WE12 = 0x2000;
        constexpr   int DCTM_SYNC_RCV_WE12_OFFSET = 13;
        constexpr   int DCTM_SYNC_RCV_WE12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_BIT12 = 0x1000;
        constexpr   int DCTM_SYNC_RCV_BIT12_OFFSET = 12;
        constexpr   int DCTM_SYNC_RCV_BIT12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_WE10 = 0x800;
        constexpr   int DCTM_SYNC_RCV_WE10_OFFSET = 11;
        constexpr   int DCTM_SYNC_RCV_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_BIT10 = 0x400;
        constexpr   int DCTM_SYNC_RCV_BIT10_OFFSET = 10;
        constexpr   int DCTM_SYNC_RCV_BIT10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_WE8 = 0x200;
        constexpr   int DCTM_SYNC_RCV_WE8_OFFSET = 9;
        constexpr   int DCTM_SYNC_RCV_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_BIT8 = 0x100;
        constexpr   int DCTM_SYNC_RCV_BIT8_OFFSET = 8;
        constexpr   int DCTM_SYNC_RCV_BIT8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_WE6 = 0x80;
        constexpr   int DCTM_SYNC_RCV_WE6_OFFSET = 7;
        constexpr   int DCTM_SYNC_RCV_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_BIT6 = 0x40;
        constexpr   int DCTM_SYNC_RCV_BIT6_OFFSET = 6;
        constexpr   int DCTM_SYNC_RCV_BIT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_WE4 = 0x20;
        constexpr   int DCTM_SYNC_RCV_WE4_OFFSET = 5;
        constexpr   int DCTM_SYNC_RCV_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_BIT4 = 0x10;
        constexpr   int DCTM_SYNC_RCV_BIT4_OFFSET = 4;
        constexpr   int DCTM_SYNC_RCV_BIT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_WE2 = 0x8;
        constexpr   int DCTM_SYNC_RCV_WE2_OFFSET = 3;
        constexpr   int DCTM_SYNC_RCV_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_BIT2 = 0x4;
        constexpr   int DCTM_SYNC_RCV_BIT2_OFFSET = 2;
        constexpr   int DCTM_SYNC_RCV_BIT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_WE0 = 0x2;
        constexpr   int DCTM_SYNC_RCV_WE0_OFFSET = 1;
        constexpr   int DCTM_SYNC_RCV_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_RCV_BIT0 = 0x1;
        constexpr   int DCTM_SYNC_RCV_BIT0_OFFSET = 0;
        constexpr   int DCTM_SYNC_RCV_BIT0_RESET = 0x0;
        // Definitions for CS_0_rev0::DCTM_SYNC_TEST
        constexpr  XDB::REG_ADDR_TYPE DCTM_SYNC_TEST = 0x13;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TEST_TRG = 0xff00;
        constexpr   int DCTM_SYNC_TEST_TRG_OFFSET = 8;
        constexpr   int DCTM_SYNC_TEST_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_TEST_CLK = 0xff;
        constexpr   int DCTM_SYNC_TEST_CLK_OFFSET = 0;
        constexpr   int DCTM_SYNC_TEST_CLK_RESET = 0x0;
        // Definitions for CS_0_rev0::DCTM_SYNC_READ
        constexpr  XDB::REG_ADDR_TYPE DCTM_SYNC_READ = 0x14;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_READ_RD_TRG = 0xff00;
        constexpr   int DCTM_SYNC_READ_RD_TRG_OFFSET = 8;
        constexpr   int DCTM_SYNC_READ_RD_TRG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SYNC_READ_RD_CLK = 0xff;
        constexpr   int DCTM_SYNC_READ_RD_CLK_OFFSET = 0;
        constexpr   int DCTM_SYNC_READ_RD_CLK_RESET = 0x0;
        // Definitions for CS_0_rev0::DCTM_AUDIO_SYNC_DRV
        constexpr  XDB::REG_ADDR_TYPE DCTM_AUDIO_SYNC_DRV = 0x15;
        constexpr   XDB::REG_MASK_TYPE DCTM_AUDIO_SYNC_DRV_WE1412 = 0x8000;
        constexpr   int DCTM_AUDIO_SYNC_DRV_WE1412_OFFSET = 15;
        constexpr   int DCTM_AUDIO_SYNC_DRV_WE1412_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AUDIO_SYNC_DRV_B1412 = 0x7000;
        constexpr   int DCTM_AUDIO_SYNC_DRV_B1412_OFFSET = 12;
        constexpr   int DCTM_AUDIO_SYNC_DRV_B1412_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AUDIO_SYNC_DRV_WE108 = 0x800;
        constexpr   int DCTM_AUDIO_SYNC_DRV_WE108_OFFSET = 11;
        constexpr   int DCTM_AUDIO_SYNC_DRV_WE108_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AUDIO_SYNC_DRV_B108 = 0x700;
        constexpr   int DCTM_AUDIO_SYNC_DRV_B108_OFFSET = 8;
        constexpr   int DCTM_AUDIO_SYNC_DRV_B108_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AUDIO_SYNC_DRV_WE64 = 0x80;
        constexpr   int DCTM_AUDIO_SYNC_DRV_WE64_OFFSET = 7;
        constexpr   int DCTM_AUDIO_SYNC_DRV_WE64_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AUDIO_SYNC_DRV_B64 = 0x70;
        constexpr   int DCTM_AUDIO_SYNC_DRV_B64_OFFSET = 4;
        constexpr   int DCTM_AUDIO_SYNC_DRV_B64_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AUDIO_SYNC_DRV_WE20 = 0x8;
        constexpr   int DCTM_AUDIO_SYNC_DRV_WE20_OFFSET = 3;
        constexpr   int DCTM_AUDIO_SYNC_DRV_WE20_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AUDIO_SYNC_DRV_B20 = 0x7;
        constexpr   int DCTM_AUDIO_SYNC_DRV_B20_OFFSET = 0;
        constexpr   int DCTM_AUDIO_SYNC_DRV_B20_RESET = 0x0;
      // End Module CS_0
      // Begin Module CS_1
        // Definitions for CS_1_rev0::DCTM_CPU_START_ADDR_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CPU_START_ADDR_W1 = 0x20;
        constexpr   XDB::REG_MASK_TYPE DCTM_CPU_START_ADDR_W1_MEM_STRT1 = 0xffff;
        constexpr   int DCTM_CPU_START_ADDR_W1_MEM_STRT1_OFFSET = 0;
        constexpr   int DCTM_CPU_START_ADDR_W1_MEM_STRT1_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_CPU_START_ADDR_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CPU_START_ADDR_W0 = 0x21;
        constexpr   XDB::REG_MASK_TYPE DCTM_CPU_START_ADDR_W0_MEM_STRT0 = 0xffff;
        constexpr   int DCTM_CPU_START_ADDR_W0_MEM_STRT0_OFFSET = 0;
        constexpr   int DCTM_CPU_START_ADDR_W0_MEM_STRT0_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_CPU_CUR_ADDR_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CPU_CUR_ADDR_W1 = 0x22;
        constexpr   XDB::REG_MASK_TYPE DCTM_CPU_CUR_ADDR_W1_MEM_CUR1 = 0xffff;
        constexpr   int DCTM_CPU_CUR_ADDR_W1_MEM_CUR1_OFFSET = 0;
        constexpr   int DCTM_CPU_CUR_ADDR_W1_MEM_CUR1_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_CPU_CPU_ADDR_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CPU_CPU_ADDR_W0 = 0x23;
        constexpr   XDB::REG_MASK_TYPE DCTM_CPU_CPU_ADDR_W0_MEM_CUR0 = 0xffff;
        constexpr   int DCTM_CPU_CPU_ADDR_W0_MEM_CUR0_OFFSET = 0;
        constexpr   int DCTM_CPU_CPU_ADDR_W0_MEM_CUR0_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_MEM_DAT_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_MEM_DAT_W0 = 0x25;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEM_DAT_W0_MEM_DATA = 0xffff;
        constexpr   int DCTM_MEM_DAT_W0_MEM_DATA_OFFSET = 0;
        constexpr   int DCTM_MEM_DAT_W0_MEM_DATA_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_LCB_RD_CNT_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_LCB_RD_CNT_W1 = 0x26;
        constexpr   XDB::REG_MASK_TYPE DCTM_LCB_RD_CNT_W1_MEM_DADA_LCB1 = 0xffff;
        constexpr   int DCTM_LCB_RD_CNT_W1_MEM_DADA_LCB1_OFFSET = 0;
        constexpr   int DCTM_LCB_RD_CNT_W1_MEM_DADA_LCB1_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_LCB_RD_CNT_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_LCB_RD_CNT_W0 = 0x27;
        constexpr   XDB::REG_MASK_TYPE DCTM_LCB_RD_CNT_W0_MEM_DADA_LCB0 = 0xffff;
        constexpr   int DCTM_LCB_RD_CNT_W0_MEM_DADA_LCB0_OFFSET = 0;
        constexpr   int DCTM_LCB_RD_CNT_W0_MEM_DADA_LCB0_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_LCB_WR_CNT_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_LCB_WR_CNT_W1 = 0x28;
        constexpr   XDB::REG_MASK_TYPE DCTM_LCB_WR_CNT_W1_WR_REM1 = 0xffff;
        constexpr   int DCTM_LCB_WR_CNT_W1_WR_REM1_OFFSET = 0;
        constexpr   int DCTM_LCB_WR_CNT_W1_WR_REM1_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_LCB_WR_CNT_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_LCB_WR_CNT_W0 = 0x29;
        constexpr   XDB::REG_MASK_TYPE DCTM_LCB_WR_CNT_W0_WR_REM0 = 0xffff;
        constexpr   int DCTM_LCB_WR_CNT_W0_WR_REM0_OFFSET = 0;
        constexpr   int DCTM_LCB_WR_CNT_W0_WR_REM0_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_MEM_MISC
        constexpr  XDB::REG_ADDR_TYPE DCTM_MEM_MISC = 0x2a;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEM_MISC_IDLE = 0xf000;
        constexpr   int DCTM_MEM_MISC_IDLE_OFFSET = 12;
        constexpr   int DCTM_MEM_MISC_IDLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEM_MISC_WE4 = 0x20;
        constexpr   int DCTM_MEM_MISC_WE4_OFFSET = 5;
        constexpr   int DCTM_MEM_MISC_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEM_MISC_LCB_MUX = 0x10;
        constexpr   int DCTM_MEM_MISC_LCB_MUX_OFFSET = 4;
        constexpr   int DCTM_MEM_MISC_LCB_MUX_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEM_MISC_WR_MEM = 0x1;
        constexpr   int DCTM_MEM_MISC_WR_MEM_OFFSET = 0;
        constexpr   int DCTM_MEM_MISC_WR_MEM_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_MEM_STATUS
        constexpr  XDB::REG_ADDR_TYPE DCTM_MEM_STATUS = 0x2b;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEM_STATUS_RFIFO_OV_CPU = 0x20;
        constexpr   int DCTM_MEM_STATUS_RFIFO_OV_CPU_OFFSET = 5;
        constexpr   int DCTM_MEM_STATUS_RFIFO_OV_CPU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEM_STATUS_WFIFO_OV_CPU = 0x10;
        constexpr   int DCTM_MEM_STATUS_WFIFO_OV_CPU_OFFSET = 4;
        constexpr   int DCTM_MEM_STATUS_WFIFO_OV_CPU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEM_STATUS_CH4_FIFO_OV = 0x8;
        constexpr   int DCTM_MEM_STATUS_CH4_FIFO_OV_OFFSET = 3;
        constexpr   int DCTM_MEM_STATUS_CH4_FIFO_OV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEM_STATUS_CH3_FIFO_OV = 0x4;
        constexpr   int DCTM_MEM_STATUS_CH3_FIFO_OV_OFFSET = 2;
        constexpr   int DCTM_MEM_STATUS_CH3_FIFO_OV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEM_STATUS_CH2_FIFO_OV = 0x2;
        constexpr   int DCTM_MEM_STATUS_CH2_FIFO_OV_OFFSET = 1;
        constexpr   int DCTM_MEM_STATUS_CH2_FIFO_OV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEM_STATUS_CH1_FIFO_OV = 0x1;
        constexpr   int DCTM_MEM_STATUS_CH1_FIFO_OV_OFFSET = 0;
        constexpr   int DCTM_MEM_STATUS_CH1_FIFO_OV_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_CHECKSUM_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CHECKSUM_W1 = 0x2c;
        constexpr   XDB::REG_MASK_TYPE DCTM_CHECKSUM_W1_CH_SUM_DCTM_W1 = 0xffff;
        constexpr   int DCTM_CHECKSUM_W1_CH_SUM_DCTM_W1_OFFSET = 0;
        constexpr   int DCTM_CHECKSUM_W1_CH_SUM_DCTM_W1_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_CHECKSUM_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CHECKSUM_W0 = 0x2d;
        constexpr   XDB::REG_MASK_TYPE DCTM_CHECKSUM_W0_CH_SUM_DCTM_W0 = 0xffff;
        constexpr   int DCTM_CHECKSUM_W0_CH_SUM_DCTM_W0_OFFSET = 0;
        constexpr   int DCTM_CHECKSUM_W0_CH_SUM_DCTM_W0_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_CH_START_ADDR_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_START_ADDR_W1 = 0x30;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_START_ADDR_W1_STARTING_ADDRESS1 = 0xffff;
        constexpr   int DCTM_CH_START_ADDR_W1_STARTING_ADDRESS1_OFFSET = 0;
        constexpr   int DCTM_CH_START_ADDR_W1_STARTING_ADDRESS1_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_CH_START_ADDR_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_START_ADDR_W0 = 0x31;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_START_ADDR_W0_STARTING_ADDRESS0 = 0xffff;
        constexpr   int DCTM_CH_START_ADDR_W0_STARTING_ADDRESS0_OFFSET = 0;
        constexpr   int DCTM_CH_START_ADDR_W0_STARTING_ADDRESS0_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_CH_CUR_ADDR_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_CUR_ADDR_W1 = 0x32;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CUR_ADDR_W1_CURRENT_ADDRESS1 = 0xffff;
        constexpr   int DCTM_CH_CUR_ADDR_W1_CURRENT_ADDRESS1_OFFSET = 0;
        constexpr   int DCTM_CH_CUR_ADDR_W1_CURRENT_ADDRESS1_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_CH_CUR_ADDR_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_CUR_ADDR_W0 = 0x33;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CUR_ADDR_W0_CURRENT_ADDRESS0 = 0xffff;
        constexpr   int DCTM_CH_CUR_ADDR_W0_CURRENT_ADDRESS0_OFFSET = 0;
        constexpr   int DCTM_CH_CUR_ADDR_W0_CURRENT_ADDRESS0_RESET = 0x0;
        // Definitions for CS_1_rev0::DCTM_BRD_TEST
        constexpr  XDB::REG_ADDR_TYPE DCTM_BRD_TEST = 0x3f;
        constexpr   XDB::REG_MASK_TYPE DCTM_BRD_TEST_BTEST = 0xffff;
        constexpr   int DCTM_BRD_TEST_BTEST_OFFSET = 0;
        constexpr   int DCTM_BRD_TEST_BTEST_RESET = 0x0;
      // End Module CS_1
      // Begin Module CS_2
        // Definitions for CS_2_rev0::DCTM_CHAN_SEL
        constexpr  XDB::REG_ADDR_TYPE DCTM_CHAN_SEL = 0x40;
        constexpr   XDB::REG_MASK_TYPE DCTM_CHAN_SEL_WE = 0x4;
        constexpr   int DCTM_CHAN_SEL_WE_OFFSET = 2;
        constexpr   int DCTM_CHAN_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CHAN_SEL_CHANNEL_INDEX = 0x3;
        constexpr   int DCTM_CHAN_SEL_CHANNEL_INDEX_OFFSET = 0;
        constexpr   int DCTM_CHAN_SEL_CHANNEL_INDEX_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_MISC_REG
        constexpr  XDB::REG_ADDR_TYPE DCTM_MISC_REG = 0x41;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_WE_BF1 = 0x8000;
        constexpr   int DCTM_MISC_REG_WE_BF1_OFFSET = 15;
        constexpr   int DCTM_MISC_REG_WE_BF1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_BUGFIX1_ENABLE = 0x4000;
        constexpr   int DCTM_MISC_REG_BUGFIX1_ENABLE_OFFSET = 14;
        constexpr   int DCTM_MISC_REG_BUGFIX1_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_WE_BF2 = 0x2000;
        constexpr   int DCTM_MISC_REG_WE_BF2_OFFSET = 13;
        constexpr   int DCTM_MISC_REG_WE_BF2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_BUGFIX2_ENABLE = 0x1000;
        constexpr   int DCTM_MISC_REG_BUGFIX2_ENABLE_OFFSET = 12;
        constexpr   int DCTM_MISC_REG_BUGFIX2_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_SBL_SR = 0x800;
        constexpr   int DCTM_MISC_REG_SBL_SR_OFFSET = 11;
        constexpr   int DCTM_MISC_REG_SBL_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_BP_SR = 0x400;
        constexpr   int DCTM_MISC_REG_BP_SR_OFFSET = 10;
        constexpr   int DCTM_MISC_REG_BP_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_SIO_SR = 0x200;
        constexpr   int DCTM_MISC_REG_SIO_SR_OFFSET = 9;
        constexpr   int DCTM_MISC_REG_SIO_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_BP_SM_BUSY = 0x100;
        constexpr   int DCTM_MISC_REG_BP_SM_BUSY_OFFSET = 8;
        constexpr   int DCTM_MISC_REG_BP_SM_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_SIO_SELFTEST = 0x80;
        constexpr   int DCTM_MISC_REG_SIO_SELFTEST_OFFSET = 7;
        constexpr   int DCTM_MISC_REG_SIO_SELFTEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_BP_SR_SELFTEST = 0x40;
        constexpr   int DCTM_MISC_REG_BP_SR_SELFTEST_OFFSET = 6;
        constexpr   int DCTM_MISC_REG_BP_SR_SELFTEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_WE_TC = 0x20;
        constexpr   int DCTM_MISC_REG_WE_TC_OFFSET = 5;
        constexpr   int DCTM_MISC_REG_WE_TC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_TC = 0x10;
        constexpr   int DCTM_MISC_REG_TC_OFFSET = 4;
        constexpr   int DCTM_MISC_REG_TC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_TC_SELFTEST = 0x8;
        constexpr   int DCTM_MISC_REG_TC_SELFTEST_OFFSET = 3;
        constexpr   int DCTM_MISC_REG_TC_SELFTEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MISC_REG_ACTM_IO_SR = 0x4;
        constexpr   int DCTM_MISC_REG_ACTM_IO_SR_OFFSET = 2;
        constexpr   int DCTM_MISC_REG_ACTM_IO_SR_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_THMD_TEMP
        constexpr  XDB::REG_ADDR_TYPE DCTM_THMD_TEMP = 0x42;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_TEMP_TM_DATA = 0xfff;
        constexpr   int DCTM_THMD_TEMP_TM_DATA_OFFSET = 0;
        constexpr   int DCTM_THMD_TEMP_TM_DATA_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_VREF_DAC_DATA
        constexpr  XDB::REG_ADDR_TYPE DCTM_VREF_DAC_DATA = 0x43;
        constexpr   XDB::REG_MASK_TYPE DCTM_VREF_DAC_DATA_DAC_DATA = 0xffff;
        constexpr   int DCTM_VREF_DAC_DATA_DAC_DATA_OFFSET = 0;
        constexpr   int DCTM_VREF_DAC_DATA_DAC_DATA_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_THMD_FREQ_ADDR
        constexpr  XDB::REG_ADDR_TYPE DCTM_THMD_FREQ_ADDR = 0x44;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_FREQ_ADDR_WE_PERIOD = 0x8000;
        constexpr   int DCTM_THMD_FREQ_ADDR_WE_PERIOD_OFFSET = 15;
        constexpr   int DCTM_THMD_FREQ_ADDR_WE_PERIOD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_FREQ_ADDR_PERIOD = 0x6000;
        constexpr   int DCTM_THMD_FREQ_ADDR_PERIOD_OFFSET = 13;
        constexpr   int DCTM_THMD_FREQ_ADDR_PERIOD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_FREQ_ADDR_WE = 0x1000;
        constexpr   int DCTM_THMD_FREQ_ADDR_WE_OFFSET = 12;
        constexpr   int DCTM_THMD_FREQ_ADDR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_FREQ_ADDR_DUTY = 0x800;
        constexpr   int DCTM_THMD_FREQ_ADDR_DUTY_OFFSET = 11;
        constexpr   int DCTM_THMD_FREQ_ADDR_DUTY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_FREQ_ADDR_DO = 0x7ff;
        constexpr   int DCTM_THMD_FREQ_ADDR_DO_OFFSET = 0;
        constexpr   int DCTM_THMD_FREQ_ADDR_DO_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_TP_CNTL_REG
        constexpr  XDB::REG_ADDR_TYPE DCTM_TP_CNTL_REG = 0x45;
        constexpr   XDB::REG_MASK_TYPE DCTM_TP_CNTL_REG_C3_DLYTP = 0x8000;
        constexpr   int DCTM_TP_CNTL_REG_C3_DLYTP_OFFSET = 15;
        constexpr   int DCTM_TP_CNTL_REG_C3_DLYTP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_TP_CNTL_REG_C3_ACQTP = 0x4000;
        constexpr   int DCTM_TP_CNTL_REG_C3_ACQTP_OFFSET = 14;
        constexpr   int DCTM_TP_CNTL_REG_C3_ACQTP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_TP_CNTL_REG_WE_TP1_MUX = 0x2000;
        constexpr   int DCTM_TP_CNTL_REG_WE_TP1_MUX_OFFSET = 13;
        constexpr   int DCTM_TP_CNTL_REG_WE_TP1_MUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_TP_CNTL_REG_TP1_MUX = 0x1f00;
        constexpr   int DCTM_TP_CNTL_REG_TP1_MUX_OFFSET = 8;
        constexpr   int DCTM_TP_CNTL_REG_TP1_MUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_TP_CNTL_REG_WE_TP2_MUX = 0x20;
        constexpr   int DCTM_TP_CNTL_REG_WE_TP2_MUX_OFFSET = 5;
        constexpr   int DCTM_TP_CNTL_REG_WE_TP2_MUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_TP_CNTL_REG_TP2_MUX = 0x1f;
        constexpr   int DCTM_TP_CNTL_REG_TP2_MUX_OFFSET = 0;
        constexpr   int DCTM_TP_CNTL_REG_TP2_MUX_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_VREF2_DAC_DATA
        constexpr  XDB::REG_ADDR_TYPE DCTM_VREF2_DAC_DATA = 0x46;
        constexpr   XDB::REG_MASK_TYPE DCTM_VREF2_DAC_DATA_TM_REF_SEL = 0xff;
        constexpr   int DCTM_VREF2_DAC_DATA_TM_REF_SEL_OFFSET = 0;
        constexpr   int DCTM_VREF2_DAC_DATA_TM_REF_SEL_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_SG_BUSY
        constexpr  XDB::REG_ADDR_TYPE DCTM_SG_BUSY = 0x48;
        constexpr   XDB::REG_MASK_TYPE DCTM_SG_BUSY_WE14 = 0x8000;
        constexpr   int DCTM_SG_BUSY_WE14_OFFSET = 15;
        constexpr   int DCTM_SG_BUSY_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SG_BUSY_BIT14 = 0x4000;
        constexpr   int DCTM_SG_BUSY_BIT14_OFFSET = 14;
        constexpr   int DCTM_SG_BUSY_BIT14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SG_BUSY_WE10 = 0x800;
        constexpr   int DCTM_SG_BUSY_WE10_OFFSET = 11;
        constexpr   int DCTM_SG_BUSY_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SG_BUSY_BIT10 = 0x400;
        constexpr   int DCTM_SG_BUSY_BIT10_OFFSET = 10;
        constexpr   int DCTM_SG_BUSY_BIT10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SG_BUSY_WE6 = 0x80;
        constexpr   int DCTM_SG_BUSY_WE6_OFFSET = 7;
        constexpr   int DCTM_SG_BUSY_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SG_BUSY_BIT6 = 0x40;
        constexpr   int DCTM_SG_BUSY_BIT6_OFFSET = 6;
        constexpr   int DCTM_SG_BUSY_BIT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SG_BUSY_WE2 = 0x8;
        constexpr   int DCTM_SG_BUSY_WE2_OFFSET = 3;
        constexpr   int DCTM_SG_BUSY_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SG_BUSY_BIT2 = 0x4;
        constexpr   int DCTM_SG_BUSY_BIT2_OFFSET = 2;
        constexpr   int DCTM_SG_BUSY_BIT2_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_MEAS_CSR
        constexpr  XDB::REG_ADDR_TYPE DCTM_MEAS_CSR = 0x49;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEAS_CSR_B1512 = 0xf000;
        constexpr   int DCTM_MEAS_CSR_B1512_OFFSET = 12;
        constexpr   int DCTM_MEAS_CSR_B1512_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEAS_CSR_B118 = 0xf00;
        constexpr   int DCTM_MEAS_CSR_B118_OFFSET = 8;
        constexpr   int DCTM_MEAS_CSR_B118_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEAS_CSR_B74 = 0xf0;
        constexpr   int DCTM_MEAS_CSR_B74_OFFSET = 4;
        constexpr   int DCTM_MEAS_CSR_B74_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_MEAS_CSR_STAT = 0xf;
        constexpr   int DCTM_MEAS_CSR_STAT_OFFSET = 0;
        constexpr   int DCTM_MEAS_CSR_STAT_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_THMD_ACCUM_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_THMD_ACCUM_W1 = 0x4a;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_ACCUM_W1_WE_DIVBY = 0x8000;
        constexpr   int DCTM_THMD_ACCUM_W1_WE_DIVBY_OFFSET = 15;
        constexpr   int DCTM_THMD_ACCUM_W1_WE_DIVBY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_ACCUM_W1_DIVBY = 0x1f00;
        constexpr   int DCTM_THMD_ACCUM_W1_DIVBY_OFFSET = 8;
        constexpr   int DCTM_THMD_ACCUM_W1_DIVBY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_ACCUM_W1_WE1916 = 0x80;
        constexpr   int DCTM_THMD_ACCUM_W1_WE1916_OFFSET = 7;
        constexpr   int DCTM_THMD_ACCUM_W1_WE1916_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_ACCUM_W1_NUM_H = 0xf;
        constexpr   int DCTM_THMD_ACCUM_W1_NUM_H_OFFSET = 0;
        constexpr   int DCTM_THMD_ACCUM_W1_NUM_H_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_THMD_ACCUM_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_THMD_ACCUM_W0 = 0x4b;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_ACCUM_W0_NUM_L = 0xffff;
        constexpr   int DCTM_THMD_ACCUM_W0_NUM_L_OFFSET = 0;
        constexpr   int DCTM_THMD_ACCUM_W0_NUM_L_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_THMD_SETPOINT
        constexpr  XDB::REG_ADDR_TYPE DCTM_THMD_SETPOINT = 0x4c;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_SETPOINT_WE_HIGHGAIN = 0x8000;
        constexpr   int DCTM_THMD_SETPOINT_WE_HIGHGAIN_OFFSET = 15;
        constexpr   int DCTM_THMD_SETPOINT_WE_HIGHGAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_SETPOINT_HIGHGAIN1 = 0x4000;
        constexpr   int DCTM_THMD_SETPOINT_HIGHGAIN1_OFFSET = 14;
        constexpr   int DCTM_THMD_SETPOINT_HIGHGAIN1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_SETPOINT_HIGHGAIN2 = 0x2000;
        constexpr   int DCTM_THMD_SETPOINT_HIGHGAIN2_OFFSET = 13;
        constexpr   int DCTM_THMD_SETPOINT_HIGHGAIN2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_SETPOINT_WE_SETPOINT = 0x1000;
        constexpr   int DCTM_THMD_SETPOINT_WE_SETPOINT_OFFSET = 12;
        constexpr   int DCTM_THMD_SETPOINT_WE_SETPOINT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_SETPOINT_SETPOINT = 0xfff;
        constexpr   int DCTM_THMD_SETPOINT_SETPOINT_OFFSET = 0;
        constexpr   int DCTM_THMD_SETPOINT_SETPOINT_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_THMD_CLAMP
        constexpr  XDB::REG_ADDR_TYPE DCTM_THMD_CLAMP = 0x4d;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_CLAMP_WE_CL_DIVBY = 0x80;
        constexpr   int DCTM_THMD_CLAMP_WE_CL_DIVBY_OFFSET = 7;
        constexpr   int DCTM_THMD_CLAMP_WE_CL_DIVBY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_CLAMP_CL_DIVBY = 0x1f;
        constexpr   int DCTM_THMD_CLAMP_CL_DIVBY_OFFSET = 0;
        constexpr   int DCTM_THMD_CLAMP_CL_DIVBY_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_THMD_BYPASS
        constexpr  XDB::REG_ADDR_TYPE DCTM_THMD_BYPASS = 0x4e;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_BYPASS_WE12 = 0x8000;
        constexpr   int DCTM_THMD_BYPASS_WE12_OFFSET = 15;
        constexpr   int DCTM_THMD_BYPASS_WE12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_BYPASS_B12 = 0x1000;
        constexpr   int DCTM_THMD_BYPASS_B12_OFFSET = 12;
        constexpr   int DCTM_THMD_BYPASS_B12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_BYPASS_WE60 = 0x800;
        constexpr   int DCTM_THMD_BYPASS_WE60_OFFSET = 11;
        constexpr   int DCTM_THMD_BYPASS_WE60_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_BYPASS_BP_DELTA = 0x40;
        constexpr   int DCTM_THMD_BYPASS_BP_DELTA_OFFSET = 6;
        constexpr   int DCTM_THMD_BYPASS_BP_DELTA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_BYPASS_BP_ACC = 0x20;
        constexpr   int DCTM_THMD_BYPASS_BP_ACC_OFFSET = 5;
        constexpr   int DCTM_THMD_BYPASS_BP_ACC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_BYPASS_BP_DIV = 0x10;
        constexpr   int DCTM_THMD_BYPASS_BP_DIV_OFFSET = 4;
        constexpr   int DCTM_THMD_BYPASS_BP_DIV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_BYPASS_BP_FILT1 = 0x8;
        constexpr   int DCTM_THMD_BYPASS_BP_FILT1_OFFSET = 3;
        constexpr   int DCTM_THMD_BYPASS_BP_FILT1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_BYPASS_BP_FILT2 = 0x4;
        constexpr   int DCTM_THMD_BYPASS_BP_FILT2_OFFSET = 2;
        constexpr   int DCTM_THMD_BYPASS_BP_FILT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_BYPASS_BP_CLAMP = 0x2;
        constexpr   int DCTM_THMD_BYPASS_BP_CLAMP_OFFSET = 1;
        constexpr   int DCTM_THMD_BYPASS_BP_CLAMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_THMD_BYPASS_BP_SQROOT = 0x1;
        constexpr   int DCTM_THMD_BYPASS_BP_SQROOT_OFFSET = 0;
        constexpr   int DCTM_THMD_BYPASS_BP_SQROOT_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_DC_DASP
        constexpr  XDB::REG_ADDR_TYPE DCTM_DC_DASP = 0x58;
        constexpr   XDB::REG_MASK_TYPE DCTM_DC_DASP_RD_ADSP = 0x1f00;
        constexpr   int DCTM_DC_DASP_RD_ADSP_OFFSET = 8;
        constexpr   int DCTM_DC_DASP_RD_ADSP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_DC_DASP_WR_ADSP = 0x1f;
        constexpr   int DCTM_DC_DASP_WR_ADSP_OFFSET = 0;
        constexpr   int DCTM_DC_DASP_WR_ADSP_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_SCB_ADDR
        constexpr  XDB::REG_ADDR_TYPE DCTM_SCB_ADDR = 0x59;
        constexpr   XDB::REG_MASK_TYPE DCTM_SCB_ADDR_PREV_SCB_ADDR = 0xffff;
        constexpr   int DCTM_SCB_ADDR_PREV_SCB_ADDR_OFFSET = 0;
        constexpr   int DCTM_SCB_ADDR_PREV_SCB_ADDR_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_TXD_COMM
        constexpr  XDB::REG_ADDR_TYPE DCTM_TXD_COMM = 0x5a;
        constexpr   XDB::REG_MASK_TYPE DCTM_TXD_COMM_CMD_AUDIO = 0xff00;
        constexpr   int DCTM_TXD_COMM_CMD_AUDIO_OFFSET = 8;
        constexpr   int DCTM_TXD_COMM_CMD_AUDIO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_TXD_COMM_ADDR_L_AUDIO = 0xff;
        constexpr   int DCTM_TXD_COMM_ADDR_L_AUDIO_OFFSET = 0;
        constexpr   int DCTM_TXD_COMM_ADDR_L_AUDIO_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_TXD_DATA
        constexpr  XDB::REG_ADDR_TYPE DCTM_TXD_DATA = 0x5b;
        constexpr   XDB::REG_MASK_TYPE DCTM_TXD_DATA_DATA = 0xffff;
        constexpr   int DCTM_TXD_DATA_DATA_OFFSET = 0;
        constexpr   int DCTM_TXD_DATA_DATA_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_RXD_COMM
        constexpr  XDB::REG_ADDR_TYPE DCTM_RXD_COMM = 0x5c;
        constexpr   XDB::REG_MASK_TYPE DCTM_RXD_COMM_CMD = 0xff00;
        constexpr   int DCTM_RXD_COMM_CMD_OFFSET = 8;
        constexpr   int DCTM_RXD_COMM_CMD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_RXD_COMM_ADDR = 0xff;
        constexpr   int DCTM_RXD_COMM_ADDR_OFFSET = 0;
        constexpr   int DCTM_RXD_COMM_ADDR_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_RXD_DATA
        constexpr  XDB::REG_ADDR_TYPE DCTM_RXD_DATA = 0x5d;
        constexpr   XDB::REG_MASK_TYPE DCTM_RXD_DATA_DATA = 0xffff;
        constexpr   int DCTM_RXD_DATA_DATA_OFFSET = 0;
        constexpr   int DCTM_RXD_DATA_DATA_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_ANY_REG
        constexpr  XDB::REG_ADDR_TYPE DCTM_ANY_REG = 0x5e;
        constexpr   XDB::REG_MASK_TYPE DCTM_ANY_REG_DATA = 0xffff;
        constexpr   int DCTM_ANY_REG_DATA_OFFSET = 0;
        constexpr   int DCTM_ANY_REG_DATA_RESET = 0x0;
        // Definitions for CS_2_rev0::DCTM_TEST_REG
        constexpr  XDB::REG_ADDR_TYPE DCTM_TEST_REG = 0x5f;
        constexpr   XDB::REG_MASK_TYPE DCTM_TEST_REG_DATA = 0xffff;
        constexpr   int DCTM_TEST_REG_DATA_OFFSET = 0;
        constexpr   int DCTM_TEST_REG_DATA_RESET = 0x0;
      // End Module CS_2
      // Begin Module CS_3
        // Definitions for CS_3_rev0::DCTM_GLB_THMD_SR
        constexpr  XDB::REG_ADDR_TYPE DCTM_GLB_THMD_SR = 0x60;
        constexpr   XDB::REG_MASK_TYPE DCTM_GLB_THMD_SR_WE = 0x100;
        constexpr   int DCTM_GLB_THMD_SR_WE_OFFSET = 8;
        constexpr   int DCTM_GLB_THMD_SR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_GLB_THMD_SR_DATA = 0xff;
        constexpr   int DCTM_GLB_THMD_SR_DATA_OFFSET = 0;
        constexpr   int DCTM_GLB_THMD_SR_DATA_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_GLB_THMD_SR_READ
        constexpr  XDB::REG_ADDR_TYPE DCTM_GLB_THMD_SR_READ = 0x61;
        constexpr   XDB::REG_MASK_TYPE DCTM_GLB_THMD_SR_READ_DATA = 0xff;
        constexpr   int DCTM_GLB_THMD_SR_READ_DATA_OFFSET = 0;
        constexpr   int DCTM_GLB_THMD_SR_READ_DATA_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_BKPL_CH_REG0
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_BKPL_CH_REG0 = 0x64;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_WE10 = 0x800;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE10_OFFSET = 11;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_BIT10 = 0x400;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT10_OFFSET = 10;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_WE8 = 0x200;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE8_OFFSET = 9;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_BIT8 = 0x100;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT8_OFFSET = 8;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_WE6 = 0x80;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE6_OFFSET = 7;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_BIT6 = 0x40;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT6_OFFSET = 6;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT6_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_WE4 = 0x20;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE4_OFFSET = 5;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_BIT4 = 0x10;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT4_OFFSET = 4;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT4_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_WE2 = 0x8;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE2_OFFSET = 3;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_BIT2 = 0x4;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT2_OFFSET = 2;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_WE0 = 0x2;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE0_OFFSET = 1;
        constexpr   int DCTM_SR_BKPL_CH_REG0_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG0_BIT0 = 0x1;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT0_OFFSET = 0;
        constexpr   int DCTM_SR_BKPL_CH_REG0_BIT0_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_BKPL_CH_REG1
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_BKPL_CH_REG1 = 0x65;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_WE1413 = 0x8000;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE1413_OFFSET = 15;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE1413_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_BIT14 = 0x4000;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT14_OFFSET = 14;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_BIT13 = 0x2000;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT13_OFFSET = 13;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_WE1110 = 0x1000;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE1110_OFFSET = 12;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE1110_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_BIT11 = 0x800;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT11_OFFSET = 11;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_BIT10 = 0x400;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT10_OFFSET = 10;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_WE8 = 0x200;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE8_OFFSET = 9;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_BIT8 = 0x100;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT8_OFFSET = 8;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT8_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_WE6 = 0x80;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE6_OFFSET = 7;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_BIT6 = 0x40;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT6_OFFSET = 6;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_WE4 = 0x20;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE4_OFFSET = 5;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_BIT4 = 0x10;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT4_OFFSET = 4;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_WE2 = 0x8;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE2_OFFSET = 3;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_BIT2 = 0x4;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT2_OFFSET = 2;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_WE0 = 0x2;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE0_OFFSET = 1;
        constexpr   int DCTM_SR_BKPL_CH_REG1_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_CH_REG1_BIT0 = 0x1;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT0_OFFSET = 0;
        constexpr   int DCTM_SR_BKPL_CH_REG1_BIT0_RESET = 0x1;
        // Definitions for CS_3_rev0::DCTM_SR_BKPL_REG2
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_BKPL_REG2 = 0x66;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_WE14 = 0x8000;
        constexpr   int DCTM_SR_BKPL_REG2_WE14_OFFSET = 15;
        constexpr   int DCTM_SR_BKPL_REG2_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_BIT14 = 0x4000;
        constexpr   int DCTM_SR_BKPL_REG2_BIT14_OFFSET = 14;
        constexpr   int DCTM_SR_BKPL_REG2_BIT14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_WE13 = 0x2000;
        constexpr   int DCTM_SR_BKPL_REG2_WE13_OFFSET = 13;
        constexpr   int DCTM_SR_BKPL_REG2_WE13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_BIT12 = 0x1000;
        constexpr   int DCTM_SR_BKPL_REG2_BIT12_OFFSET = 12;
        constexpr   int DCTM_SR_BKPL_REG2_BIT12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_WE10 = 0x800;
        constexpr   int DCTM_SR_BKPL_REG2_WE10_OFFSET = 11;
        constexpr   int DCTM_SR_BKPL_REG2_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_BIT10 = 0x400;
        constexpr   int DCTM_SR_BKPL_REG2_BIT10_OFFSET = 10;
        constexpr   int DCTM_SR_BKPL_REG2_BIT10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_WE8 = 0x200;
        constexpr   int DCTM_SR_BKPL_REG2_WE8_OFFSET = 9;
        constexpr   int DCTM_SR_BKPL_REG2_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_BIT8 = 0x100;
        constexpr   int DCTM_SR_BKPL_REG2_BIT8_OFFSET = 8;
        constexpr   int DCTM_SR_BKPL_REG2_BIT8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_WE6 = 0x80;
        constexpr   int DCTM_SR_BKPL_REG2_WE6_OFFSET = 7;
        constexpr   int DCTM_SR_BKPL_REG2_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_BIT6 = 0x40;
        constexpr   int DCTM_SR_BKPL_REG2_BIT6_OFFSET = 6;
        constexpr   int DCTM_SR_BKPL_REG2_BIT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_WE4 = 0x20;
        constexpr   int DCTM_SR_BKPL_REG2_WE4_OFFSET = 5;
        constexpr   int DCTM_SR_BKPL_REG2_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_BIT4 = 0x10;
        constexpr   int DCTM_SR_BKPL_REG2_BIT4_OFFSET = 4;
        constexpr   int DCTM_SR_BKPL_REG2_BIT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_WE2 = 0x8;
        constexpr   int DCTM_SR_BKPL_REG2_WE2_OFFSET = 3;
        constexpr   int DCTM_SR_BKPL_REG2_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_BIT2 = 0x4;
        constexpr   int DCTM_SR_BKPL_REG2_BIT2_OFFSET = 2;
        constexpr   int DCTM_SR_BKPL_REG2_BIT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_WE0 = 0x2;
        constexpr   int DCTM_SR_BKPL_REG2_WE0_OFFSET = 1;
        constexpr   int DCTM_SR_BKPL_REG2_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG2_BIT0 = 0x1;
        constexpr   int DCTM_SR_BKPL_REG2_BIT0_OFFSET = 0;
        constexpr   int DCTM_SR_BKPL_REG2_BIT0_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_BKPL_REG3
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_BKPL_REG3 = 0x67;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_WE14 = 0x8000;
        constexpr   int DCTM_SR_BKPL_REG3_WE14_OFFSET = 15;
        constexpr   int DCTM_SR_BKPL_REG3_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_BIT14 = 0x4000;
        constexpr   int DCTM_SR_BKPL_REG3_BIT14_OFFSET = 14;
        constexpr   int DCTM_SR_BKPL_REG3_BIT14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_WE12 = 0x2000;
        constexpr   int DCTM_SR_BKPL_REG3_WE12_OFFSET = 13;
        constexpr   int DCTM_SR_BKPL_REG3_WE12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_BIT12 = 0x1000;
        constexpr   int DCTM_SR_BKPL_REG3_BIT12_OFFSET = 12;
        constexpr   int DCTM_SR_BKPL_REG3_BIT12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_WE10 = 0x800;
        constexpr   int DCTM_SR_BKPL_REG3_WE10_OFFSET = 11;
        constexpr   int DCTM_SR_BKPL_REG3_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_BIT10 = 0x400;
        constexpr   int DCTM_SR_BKPL_REG3_BIT10_OFFSET = 10;
        constexpr   int DCTM_SR_BKPL_REG3_BIT10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_WE8 = 0x200;
        constexpr   int DCTM_SR_BKPL_REG3_WE8_OFFSET = 9;
        constexpr   int DCTM_SR_BKPL_REG3_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_BIT8 = 0x100;
        constexpr   int DCTM_SR_BKPL_REG3_BIT8_OFFSET = 8;
        constexpr   int DCTM_SR_BKPL_REG3_BIT8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_WE6 = 0x80;
        constexpr   int DCTM_SR_BKPL_REG3_WE6_OFFSET = 7;
        constexpr   int DCTM_SR_BKPL_REG3_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_BIT6 = 0x40;
        constexpr   int DCTM_SR_BKPL_REG3_BIT6_OFFSET = 6;
        constexpr   int DCTM_SR_BKPL_REG3_BIT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_WE4 = 0x20;
        constexpr   int DCTM_SR_BKPL_REG3_WE4_OFFSET = 5;
        constexpr   int DCTM_SR_BKPL_REG3_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_BIT4 = 0x10;
        constexpr   int DCTM_SR_BKPL_REG3_BIT4_OFFSET = 4;
        constexpr   int DCTM_SR_BKPL_REG3_BIT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_WE2 = 0x8;
        constexpr   int DCTM_SR_BKPL_REG3_WE2_OFFSET = 3;
        constexpr   int DCTM_SR_BKPL_REG3_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_BIT2 = 0x4;
        constexpr   int DCTM_SR_BKPL_REG3_BIT2_OFFSET = 2;
        constexpr   int DCTM_SR_BKPL_REG3_BIT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_WE0 = 0x2;
        constexpr   int DCTM_SR_BKPL_REG3_WE0_OFFSET = 1;
        constexpr   int DCTM_SR_BKPL_REG3_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_REG3_BIT0 = 0x1;
        constexpr   int DCTM_SR_BKPL_REG3_BIT0_OFFSET = 0;
        constexpr   int DCTM_SR_BKPL_REG3_BIT0_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_CABL_CH_REG0
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_CABL_CH_REG0 = 0x69;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_WE10 = 0x800;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE10_OFFSET = 11;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_BIT10 = 0x400;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT10_OFFSET = 10;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_WE8 = 0x200;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE8_OFFSET = 9;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_BIT8 = 0x100;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT8_OFFSET = 8;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_WE6 = 0x80;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE6_OFFSET = 7;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_BIT6 = 0x40;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT6_OFFSET = 6;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT6_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_WE4 = 0x20;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE4_OFFSET = 5;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_BIT4 = 0x10;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT4_OFFSET = 4;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT4_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_WE2 = 0x8;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE2_OFFSET = 3;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_BIT2 = 0x4;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT2_OFFSET = 2;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_WE0 = 0x2;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE0_OFFSET = 1;
        constexpr   int DCTM_SR_CABL_CH_REG0_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG0_BIT0 = 0x1;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT0_OFFSET = 0;
        constexpr   int DCTM_SR_CABL_CH_REG0_BIT0_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_CABL_CH_REG1
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_CABL_CH_REG1 = 0x6a;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG1_WE8 = 0x200;
        constexpr   int DCTM_SR_CABL_CH_REG1_WE8_OFFSET = 9;
        constexpr   int DCTM_SR_CABL_CH_REG1_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG1_BIT8 = 0x100;
        constexpr   int DCTM_SR_CABL_CH_REG1_BIT8_OFFSET = 8;
        constexpr   int DCTM_SR_CABL_CH_REG1_BIT8_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG1_WE6 = 0x80;
        constexpr   int DCTM_SR_CABL_CH_REG1_WE6_OFFSET = 7;
        constexpr   int DCTM_SR_CABL_CH_REG1_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG1_BIT6 = 0x40;
        constexpr   int DCTM_SR_CABL_CH_REG1_BIT6_OFFSET = 6;
        constexpr   int DCTM_SR_CABL_CH_REG1_BIT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG1_WE4 = 0x20;
        constexpr   int DCTM_SR_CABL_CH_REG1_WE4_OFFSET = 5;
        constexpr   int DCTM_SR_CABL_CH_REG1_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG1_BIT4 = 0x10;
        constexpr   int DCTM_SR_CABL_CH_REG1_BIT4_OFFSET = 4;
        constexpr   int DCTM_SR_CABL_CH_REG1_BIT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG1_WE2 = 0x8;
        constexpr   int DCTM_SR_CABL_CH_REG1_WE2_OFFSET = 3;
        constexpr   int DCTM_SR_CABL_CH_REG1_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG1_BIT2 = 0x4;
        constexpr   int DCTM_SR_CABL_CH_REG1_BIT2_OFFSET = 2;
        constexpr   int DCTM_SR_CABL_CH_REG1_BIT2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG1_WE0 = 0x2;
        constexpr   int DCTM_SR_CABL_CH_REG1_WE0_OFFSET = 1;
        constexpr   int DCTM_SR_CABL_CH_REG1_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG1_BIT0 = 0x1;
        constexpr   int DCTM_SR_CABL_CH_REG1_BIT0_OFFSET = 0;
        constexpr   int DCTM_SR_CABL_CH_REG1_BIT0_RESET = 0x1;
        // Definitions for CS_3_rev0::DCTM_SR_CABL_CH_REG2
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_CABL_CH_REG2 = 0x6b;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_WE14 = 0x8000;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE14_OFFSET = 15;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_BIT14 = 0x4000;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT14_OFFSET = 14;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT14_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_WE12 = 0x2000;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE12_OFFSET = 13;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_BIT12 = 0x1000;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT12_OFFSET = 12;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT12_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_WE8 = 0x200;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE8_OFFSET = 9;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_BIT8 = 0x100;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT8_OFFSET = 8;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT8_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_WE6 = 0x80;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE6_OFFSET = 7;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_BIT6 = 0x40;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT6_OFFSET = 6;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT6_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_WE4 = 0x20;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE4_OFFSET = 5;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_BIT4 = 0x10;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT4_OFFSET = 4;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT4_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_WE2 = 0x8;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE2_OFFSET = 3;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_BIT2 = 0x4;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT2_OFFSET = 2;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_WE0 = 0x2;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE0_OFFSET = 1;
        constexpr   int DCTM_SR_CABL_CH_REG2_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_CH_REG2_BIT0 = 0x1;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT0_OFFSET = 0;
        constexpr   int DCTM_SR_CABL_CH_REG2_BIT0_RESET = 0x1;
        // Definitions for CS_3_rev0::DCTM_SR_CABL_REG3
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_CABL_REG3 = 0x6c;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_REG3_WE8 = 0x200;
        constexpr   int DCTM_SR_CABL_REG3_WE8_OFFSET = 9;
        constexpr   int DCTM_SR_CABL_REG3_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_REG3_BIT8 = 0x100;
        constexpr   int DCTM_SR_CABL_REG3_BIT8_OFFSET = 8;
        constexpr   int DCTM_SR_CABL_REG3_BIT8_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_REG3_WE6 = 0x80;
        constexpr   int DCTM_SR_CABL_REG3_WE6_OFFSET = 7;
        constexpr   int DCTM_SR_CABL_REG3_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_REG3_BIT6 = 0x40;
        constexpr   int DCTM_SR_CABL_REG3_BIT6_OFFSET = 6;
        constexpr   int DCTM_SR_CABL_REG3_BIT6_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_REG3_WE4 = 0x20;
        constexpr   int DCTM_SR_CABL_REG3_WE4_OFFSET = 5;
        constexpr   int DCTM_SR_CABL_REG3_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_REG3_BIT4 = 0x10;
        constexpr   int DCTM_SR_CABL_REG3_BIT4_OFFSET = 4;
        constexpr   int DCTM_SR_CABL_REG3_BIT4_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_REG3_WE2 = 0x8;
        constexpr   int DCTM_SR_CABL_REG3_WE2_OFFSET = 3;
        constexpr   int DCTM_SR_CABL_REG3_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_REG3_BIT2 = 0x4;
        constexpr   int DCTM_SR_CABL_REG3_BIT2_OFFSET = 2;
        constexpr   int DCTM_SR_CABL_REG3_BIT2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_REG3_WE0 = 0x2;
        constexpr   int DCTM_SR_CABL_REG3_WE0_OFFSET = 1;
        constexpr   int DCTM_SR_CABL_REG3_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_REG3_BIT0 = 0x1;
        constexpr   int DCTM_SR_CABL_REG3_BIT0_OFFSET = 0;
        constexpr   int DCTM_SR_CABL_REG3_BIT0_RESET = 0x1;
        // Definitions for CS_3_rev0::DCTM_SR_IOCON_CH_REG0
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_IOCON_CH_REG0 = 0x6e;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_WE14 = 0x8000;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE14_OFFSET = 15;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_BIT14 = 0x4000;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT14_OFFSET = 14;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_WE12 = 0x2000;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE12_OFFSET = 13;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_BIT12 = 0x1000;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT12_OFFSET = 12;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_WE10 = 0x800;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE10_OFFSET = 11;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_BIT10 = 0x400;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT10_OFFSET = 10;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT10_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_WE8 = 0x200;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE8_OFFSET = 9;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_BIT8 = 0x100;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT8_OFFSET = 8;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT8_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_WE6 = 0x80;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE6_OFFSET = 7;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_BIT6 = 0x40;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT6_OFFSET = 6;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_WE4 = 0x20;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE4_OFFSET = 5;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_BIT4 = 0x10;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT4_OFFSET = 4;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_WE2 = 0x8;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE2_OFFSET = 3;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_BIT2 = 0x4;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT2_OFFSET = 2;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_WE0 = 0x2;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE0_OFFSET = 1;
        constexpr   int DCTM_SR_IOCON_CH_REG0_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_CH_REG0_BIT0 = 0x1;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT0_OFFSET = 0;
        constexpr   int DCTM_SR_IOCON_CH_REG0_BIT0_RESET = 0x1;
        // Definitions for CS_3_rev0::DCTM_SR_BKPL_READ_0
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_BKPL_READ_0 = 0x70;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_READ_0_SR = 0xff00;
        constexpr   int DCTM_SR_BKPL_READ_0_SR_OFFSET = 8;
        constexpr   int DCTM_SR_BKPL_READ_0_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_READ_0_SR_UPD = 0xff;
        constexpr   int DCTM_SR_BKPL_READ_0_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_SR_BKPL_READ_0_SR_UPD_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_BKPL_READ_1
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_BKPL_READ_1 = 0x71;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_READ_1_SR = 0xff00;
        constexpr   int DCTM_SR_BKPL_READ_1_SR_OFFSET = 8;
        constexpr   int DCTM_SR_BKPL_READ_1_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_READ_1_SR_UPD = 0xff;
        constexpr   int DCTM_SR_BKPL_READ_1_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_SR_BKPL_READ_1_SR_UPD_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_BKPL_READ_2
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_BKPL_READ_2 = 0x72;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_READ_2_SR = 0xff00;
        constexpr   int DCTM_SR_BKPL_READ_2_SR_OFFSET = 8;
        constexpr   int DCTM_SR_BKPL_READ_2_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_READ_2_SR_UPD = 0xff;
        constexpr   int DCTM_SR_BKPL_READ_2_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_SR_BKPL_READ_2_SR_UPD_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_BKPL_READ_3
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_BKPL_READ_3 = 0x73;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_READ_3_SR = 0xff00;
        constexpr   int DCTM_SR_BKPL_READ_3_SR_OFFSET = 8;
        constexpr   int DCTM_SR_BKPL_READ_3_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_BKPL_READ_3_SR_UPD = 0xff;
        constexpr   int DCTM_SR_BKPL_READ_3_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_SR_BKPL_READ_3_SR_UPD_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_CABL_READ_0
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_CABL_READ_0 = 0x76;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_READ_0_SR = 0xff00;
        constexpr   int DCTM_SR_CABL_READ_0_SR_OFFSET = 8;
        constexpr   int DCTM_SR_CABL_READ_0_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_READ_0_SR_UPD = 0xff;
        constexpr   int DCTM_SR_CABL_READ_0_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_SR_CABL_READ_0_SR_UPD_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_CABL_READ_1
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_CABL_READ_1 = 0x77;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_READ_1_SR = 0xff00;
        constexpr   int DCTM_SR_CABL_READ_1_SR_OFFSET = 8;
        constexpr   int DCTM_SR_CABL_READ_1_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_READ_1_SR_UPD = 0xff;
        constexpr   int DCTM_SR_CABL_READ_1_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_SR_CABL_READ_1_SR_UPD_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_CABL_READ_2
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_CABL_READ_2 = 0x78;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_READ_2_SR = 0xff00;
        constexpr   int DCTM_SR_CABL_READ_2_SR_OFFSET = 8;
        constexpr   int DCTM_SR_CABL_READ_2_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_READ_2_SR_UPD = 0xff;
        constexpr   int DCTM_SR_CABL_READ_2_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_SR_CABL_READ_2_SR_UPD_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_CABL_READ_3
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_CABL_READ_3 = 0x79;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_READ_3_SR = 0xff00;
        constexpr   int DCTM_SR_CABL_READ_3_SR_OFFSET = 8;
        constexpr   int DCTM_SR_CABL_READ_3_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_READ_3_SR_UPD = 0xff;
        constexpr   int DCTM_SR_CABL_READ_3_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_SR_CABL_READ_3_SR_UPD_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_CABL_READ_4
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_CABL_READ_4 = 0x7a;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_READ_4_SR = 0xff00;
        constexpr   int DCTM_SR_CABL_READ_4_SR_OFFSET = 8;
        constexpr   int DCTM_SR_CABL_READ_4_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_CABL_READ_4_SR_UPD = 0xff;
        constexpr   int DCTM_SR_CABL_READ_4_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_SR_CABL_READ_4_SR_UPD_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_IOCON_READ_0
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_IOCON_READ_0 = 0x7c;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_READ_0_SR = 0xff00;
        constexpr   int DCTM_SR_IOCON_READ_0_SR_OFFSET = 8;
        constexpr   int DCTM_SR_IOCON_READ_0_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_READ_0_SR_UPD = 0xff;
        constexpr   int DCTM_SR_IOCON_READ_0_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_SR_IOCON_READ_0_SR_UPD_RESET = 0x0;
        // Definitions for CS_3_rev0::DCTM_SR_IOCON_READ_1
        constexpr  XDB::REG_ADDR_TYPE DCTM_SR_IOCON_READ_1 = 0x7d;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_READ_1_SR = 0xff00;
        constexpr   int DCTM_SR_IOCON_READ_1_SR_OFFSET = 8;
        constexpr   int DCTM_SR_IOCON_READ_1_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_SR_IOCON_READ_1_SR_UPD = 0xff;
        constexpr   int DCTM_SR_IOCON_READ_1_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_SR_IOCON_READ_1_SR_UPD_RESET = 0x0;
      // End Module CS_3
      // Begin Module CS_4
        // Definitions for CS_4_rev0::DCTM_CH_CSR
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_CSR = 0x80;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_SR_CH_SELF_TEST_FAIL = 0x8000;
        constexpr   int DCTM_CH_CSR_SR_CH_SELF_TEST_FAIL_OFFSET = 15;
        constexpr   int DCTM_CH_CSR_SR_CH_SELF_TEST_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_CH_SR_SM_BUSY = 0x4000;
        constexpr   int DCTM_CH_CSR_CH_SR_SM_BUSY_OFFSET = 14;
        constexpr   int DCTM_CH_CSR_CH_SR_SM_BUSY_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_HIGH_MEASURE_OVER_RANGE_FLAG = 0x2000;
        constexpr   int DCTM_CH_CSR_HIGH_MEASURE_OVER_RANGE_FLAG_OFFSET = 13;
        constexpr   int DCTM_CH_CSR_HIGH_MEASURE_OVER_RANGE_FLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_HIGH_MEASURE_UNDER_RANGE_FLAG = 0x1000;
        constexpr   int DCTM_CH_CSR_HIGH_MEASURE_UNDER_RANGE_FLAG_OFFSET = 12;
        constexpr   int DCTM_CH_CSR_HIGH_MEASURE_UNDER_RANGE_FLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_LOW_MEASURE_OVER_RANGE_FLAG = 0x800;
        constexpr   int DCTM_CH_CSR_LOW_MEASURE_OVER_RANGE_FLAG_OFFSET = 11;
        constexpr   int DCTM_CH_CSR_LOW_MEASURE_OVER_RANGE_FLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_LOW_MEASURE_UNDER_RANGE_FLAG = 0x400;
        constexpr   int DCTM_CH_CSR_LOW_MEASURE_UNDER_RANGE_FLAG_OFFSET = 10;
        constexpr   int DCTM_CH_CSR_LOW_MEASURE_UNDER_RANGE_FLAG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_BIT9 = 0x200;
        constexpr   int DCTM_CH_CSR_BIT9_OFFSET = 9;
        constexpr   int DCTM_CH_CSR_BIT9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_BIT8 = 0x100;
        constexpr   int DCTM_CH_CSR_BIT8_OFFSET = 8;
        constexpr   int DCTM_CH_CSR_BIT8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_BIT7 = 0x80;
        constexpr   int DCTM_CH_CSR_BIT7_OFFSET = 7;
        constexpr   int DCTM_CH_CSR_BIT7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_MBB = 0x40;
        constexpr   int DCTM_CH_CSR_MBB_OFFSET = 6;
        constexpr   int DCTM_CH_CSR_MBB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_WE4 = 0x20;
        constexpr   int DCTM_CH_CSR_WE4_OFFSET = 5;
        constexpr   int DCTM_CH_CSR_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_BIT4 = 0x10;
        constexpr   int DCTM_CH_CSR_BIT4_OFFSET = 4;
        constexpr   int DCTM_CH_CSR_BIT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_WE2 = 0x8;
        constexpr   int DCTM_CH_CSR_WE2_OFFSET = 3;
        constexpr   int DCTM_CH_CSR_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_BIT2 = 0x4;
        constexpr   int DCTM_CH_CSR_BIT2_OFFSET = 2;
        constexpr   int DCTM_CH_CSR_BIT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_WE0 = 0x2;
        constexpr   int DCTM_CH_CSR_WE0_OFFSET = 1;
        constexpr   int DCTM_CH_CSR_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CSR_BIT0 = 0x1;
        constexpr   int DCTM_CH_CSR_BIT0_OFFSET = 0;
        constexpr   int DCTM_CH_CSR_BIT0_RESET = 0x0;
        // Definitions for CS_4_rev0::DCTM_CH_TRK_HLD
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_TRK_HLD = 0x81;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_TRK_HLD_WE14 = 0x8000;
        constexpr   int DCTM_CH_TRK_HLD_WE14_OFFSET = 15;
        constexpr   int DCTM_CH_TRK_HLD_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_TRK_HLD_DISABLE = 0x4000;
        constexpr   int DCTM_CH_TRK_HLD_DISABLE_OFFSET = 14;
        constexpr   int DCTM_CH_TRK_HLD_DISABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_TRK_HLD_WE70 = 0x100;
        constexpr   int DCTM_CH_TRK_HLD_WE70_OFFSET = 8;
        constexpr   int DCTM_CH_TRK_HLD_WE70_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_TRK_HLD_TIME = 0xff;
        constexpr   int DCTM_CH_TRK_HLD_TIME_OFFSET = 0;
        constexpr   int DCTM_CH_TRK_HLD_TIME_RESET = 0x84;
        // Definitions for CS_4_rev0::DCTM_CH_SYNC_SEL
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SYNC_SEL = 0x82;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SYNC_SEL_WE20 = 0x8;
        constexpr   int DCTM_CH_SYNC_SEL_WE20_OFFSET = 3;
        constexpr   int DCTM_CH_SYNC_SEL_WE20_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SYNC_SEL_SEL = 0x7;
        constexpr   int DCTM_CH_SYNC_SEL_SEL_OFFSET = 0;
        constexpr   int DCTM_CH_SYNC_SEL_SEL_RESET = 0x84;
        // Definitions for CS_4_rev0::DCTM_CH_ST_SG_FREQ_DIV_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_ST_SG_FREQ_DIV_W1 = 0x88;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_ST_SG_FREQ_DIV_W1_ST = 0xffff;
        constexpr   int DCTM_CH_ST_SG_FREQ_DIV_W1_ST_OFFSET = 0;
        constexpr   int DCTM_CH_ST_SG_FREQ_DIV_W1_ST_RESET = 0x0;
        // Definitions for CS_4_rev0::DCTM_CH_ST_SG_FREQ_DIV
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_ST_SG_FREQ_DIV = 0x89;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_ST_SG_FREQ_DIV_ST = 0xffff;
        constexpr   int DCTM_CH_ST_SG_FREQ_DIV_ST_OFFSET = 0;
        constexpr   int DCTM_CH_ST_SG_FREQ_DIV_ST_RESET = 0x0;
        // Definitions for CS_4_rev0::DCTM_CH_ST_SG_STEP_NUM_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_ST_SG_STEP_NUM_W1 = 0x8a;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_ST_SG_STEP_NUM_W1_ST = 0xffff;
        constexpr   int DCTM_CH_ST_SG_STEP_NUM_W1_ST_OFFSET = 0;
        constexpr   int DCTM_CH_ST_SG_STEP_NUM_W1_ST_RESET = 0x0;
        // Definitions for CS_4_rev0::DCTM_CH_ST_SG_STEP_NUM
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_ST_SG_STEP_NUM = 0x8b;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_ST_SG_STEP_NUM_ST = 0xffff;
        constexpr   int DCTM_CH_ST_SG_STEP_NUM_ST_OFFSET = 0;
        constexpr   int DCTM_CH_ST_SG_STEP_NUM_ST_RESET = 0x0;
        // Definitions for CS_4_rev0::DCTM_CH_ST_MEAS_FREQ_DIV_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_ST_MEAS_FREQ_DIV_W1 = 0x8c;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_ST_MEAS_FREQ_DIV_W1_ST = 0xffff;
        constexpr   int DCTM_CH_ST_MEAS_FREQ_DIV_W1_ST_OFFSET = 0;
        constexpr   int DCTM_CH_ST_MEAS_FREQ_DIV_W1_ST_RESET = 0x0;
        // Definitions for CS_4_rev0::DCTM_CH_ST_MEAS_FREQ_DIV
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_ST_MEAS_FREQ_DIV = 0x8d;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_ST_MEAS_FREQ_DIV_ST = 0xffff;
        constexpr   int DCTM_CH_ST_MEAS_FREQ_DIV_ST_OFFSET = 0;
        constexpr   int DCTM_CH_ST_MEAS_FREQ_DIV_ST_RESET = 0x0;
        // Definitions for CS_4_rev0::DCTM_CH_ST_MEAS_STEP_NUM_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_ST_MEAS_STEP_NUM_W1 = 0x8e;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_ST_MEAS_STEP_NUM_W1_ST = 0xffff;
        constexpr   int DCTM_CH_ST_MEAS_STEP_NUM_W1_ST_OFFSET = 0;
        constexpr   int DCTM_CH_ST_MEAS_STEP_NUM_W1_ST_RESET = 0x0;
        // Definitions for CS_4_rev0::DCTM_CH_ST_MEAS_STEP_NUM
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_ST_MEAS_STEP_NUM = 0x8f;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_ST_MEAS_STEP_NUM_ST = 0xffff;
        constexpr   int DCTM_CH_ST_MEAS_STEP_NUM_ST_OFFSET = 0;
        constexpr   int DCTM_CH_ST_MEAS_STEP_NUM_ST_RESET = 0x0;
      // End Module CS_4
      // Begin Module CS_5
        // Definitions for CS_5_rev0::DCTM_CH_SG_MODE
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_MODE = 0xa0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_MODE_WEM = 0x4000;
        constexpr   int DCTM_CH_SG_MODE_WEM_OFFSET = 14;
        constexpr   int DCTM_CH_SG_MODE_WEM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_MODE_MODE = 0x3000;
        constexpr   int DCTM_CH_SG_MODE_MODE_OFFSET = 12;
        constexpr   int DCTM_CH_SG_MODE_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_MODE_WET = 0x800;
        constexpr   int DCTM_CH_SG_MODE_WET_OFFSET = 11;
        constexpr   int DCTM_CH_SG_MODE_WET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_MODE_TRIGGER = 0x700;
        constexpr   int DCTM_CH_SG_MODE_TRIGGER_OFFSET = 8;
        constexpr   int DCTM_CH_SG_MODE_TRIGGER_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_CF_INDEX
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_CF_INDEX = 0xa1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CF_INDEX_WEP = 0x8000;
        constexpr   int DCTM_CH_SG_CF_INDEX_WEP_OFFSET = 15;
        constexpr   int DCTM_CH_SG_CF_INDEX_WEP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CF_INDEX_PTRD = 0x4000;
        constexpr   int DCTM_CH_SG_CF_INDEX_PTRD_OFFSET = 14;
        constexpr   int DCTM_CH_SG_CF_INDEX_PTRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CF_INDEX_PTRR = 0x3000;
        constexpr   int DCTM_CH_SG_CF_INDEX_PTRR_OFFSET = 12;
        constexpr   int DCTM_CH_SG_CF_INDEX_PTRR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CF_INDEX_WEI = 0x800;
        constexpr   int DCTM_CH_SG_CF_INDEX_WEI_OFFSET = 11;
        constexpr   int DCTM_CH_SG_CF_INDEX_WEI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CF_INDEX_INDEX_OF_CALIBRATION_FACTORS = 0x7ff;
        constexpr   int DCTM_CH_SG_CF_INDEX_INDEX_OF_CALIBRATION_FACTORS_OFFSET = 0;
        constexpr   int DCTM_CH_SG_CF_INDEX_INDEX_OF_CALIBRATION_FACTORS_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_CF_DATA_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_CF_DATA_W1 = 0xa2;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CF_DATA_W1_CF = 0xffff;
        constexpr   int DCTM_CH_SG_CF_DATA_W1_CF_OFFSET = 0;
        constexpr   int DCTM_CH_SG_CF_DATA_W1_CF_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_CF_DATA_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_CF_DATA_W0 = 0xa3;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CF_DATA_W0_CF = 0xffff;
        constexpr   int DCTM_CH_SG_CF_DATA_W0_CF_OFFSET = 0;
        constexpr   int DCTM_CH_SG_CF_DATA_W0_CF_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_STRT_VALUE_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_STRT_VALUE_W1 = 0xa4;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_STRT_VALUE_W1_SV = 0xffff;
        constexpr   int DCTM_CH_SG_STRT_VALUE_W1_SV_OFFSET = 0;
        constexpr   int DCTM_CH_SG_STRT_VALUE_W1_SV_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_STRT_VALUE_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_STRT_VALUE_W0 = 0xa5;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_STRT_VALUE_W0_SV = 0xffff;
        constexpr   int DCTM_CH_SG_STRT_VALUE_W0_SV_OFFSET = 0;
        constexpr   int DCTM_CH_SG_STRT_VALUE_W0_SV_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_PTS_SLOPE_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_PTS_SLOPE_W1 = 0xa6;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_PTS_SLOPE_W1_P = 0xffff;
        constexpr   int DCTM_CH_SG_PTS_SLOPE_W1_P_OFFSET = 0;
        constexpr   int DCTM_CH_SG_PTS_SLOPE_W1_P_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_PTS_SLOPE_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_PTS_SLOPE_W0 = 0xa7;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_PTS_SLOPE_W0_P = 0xffff;
        constexpr   int DCTM_CH_SG_PTS_SLOPE_W0_P_OFFSET = 0;
        constexpr   int DCTM_CH_SG_PTS_SLOPE_W0_P_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_STEP_VALUE_W2
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_STEP_VALUE_W2 = 0xa8;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_STEP_VALUE_W2_SV = 0xffff;
        constexpr   int DCTM_CH_SG_STEP_VALUE_W2_SV_OFFSET = 0;
        constexpr   int DCTM_CH_SG_STEP_VALUE_W2_SV_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_STEP_VALUE_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_STEP_VALUE_W1 = 0xa9;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_STEP_VALUE_W1_SV = 0xffff;
        constexpr   int DCTM_CH_SG_STEP_VALUE_W1_SV_OFFSET = 0;
        constexpr   int DCTM_CH_SG_STEP_VALUE_W1_SV_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_STEP_VALUE_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_STEP_VALUE_W0 = 0xaa;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_STEP_VALUE_W0_SV = 0xffff;
        constexpr   int DCTM_CH_SG_STEP_VALUE_W0_SV_OFFSET = 0;
        constexpr   int DCTM_CH_SG_STEP_VALUE_W0_SV_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_CNTL
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_CNTL = 0xab;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CNTL_WE14 = 0x8000;
        constexpr   int DCTM_CH_SG_CNTL_WE14_OFFSET = 15;
        constexpr   int DCTM_CH_SG_CNTL_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CNTL_BIT14 = 0x4000;
        constexpr   int DCTM_CH_SG_CNTL_BIT14_OFFSET = 14;
        constexpr   int DCTM_CH_SG_CNTL_BIT14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CNTL_WE8 = 0x200;
        constexpr   int DCTM_CH_SG_CNTL_WE8_OFFSET = 9;
        constexpr   int DCTM_CH_SG_CNTL_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CNTL_SIGNAL_GENERATOR_BUSY = 0x100;
        constexpr   int DCTM_CH_SG_CNTL_SIGNAL_GENERATOR_BUSY_OFFSET = 8;
        constexpr   int DCTM_CH_SG_CNTL_SIGNAL_GENERATOR_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CNTL_SIGNAL_CALIBRATION_FLAGS = 0xf0;
        constexpr   int DCTM_CH_SG_CNTL_SIGNAL_CALIBRATION_FLAGS_OFFSET = 4;
        constexpr   int DCTM_CH_SG_CNTL_SIGNAL_CALIBRATION_FLAGS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CNTL_SIGNAL_GENERATOR_ADDER_OVERFLOWED = 0x4;
        constexpr   int DCTM_CH_SG_CNTL_SIGNAL_GENERATOR_ADDER_OVERFLOWED_OFFSET = 2;
        constexpr   int DCTM_CH_SG_CNTL_SIGNAL_GENERATOR_ADDER_OVERFLOWED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CNTL_WE0 = 0x2;
        constexpr   int DCTM_CH_SG_CNTL_WE0_OFFSET = 1;
        constexpr   int DCTM_CH_SG_CNTL_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CNTL_BIT0 = 0x1;
        constexpr   int DCTM_CH_SG_CNTL_BIT0_OFFSET = 0;
        constexpr   int DCTM_CH_SG_CNTL_BIT0_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SG_CM_DAC
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SG_CM_DAC = 0xae;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SG_CM_DAC_DATA = 0xffff;
        constexpr   int DCTM_CH_SG_CM_DAC_DATA_OFFSET = 0;
        constexpr   int DCTM_CH_SG_CM_DAC_DATA_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_CM_CAL_DAC
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_CM_CAL_DAC = 0xaf;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CM_CAL_DAC_DAC7811_OPCODE = 0xf000;
        constexpr   int DCTM_CH_CM_CAL_DAC_DAC7811_OPCODE_OFFSET = 12;
        constexpr   int DCTM_CH_CM_CAL_DAC_DAC7811_OPCODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CM_CAL_DAC_DATA = 0xfff;
        constexpr   int DCTM_CH_CM_CAL_DAC_DATA_OFFSET = 0;
        constexpr   int DCTM_CH_CM_CAL_DAC_DATA_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_TC_CORS_8831
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_TC_CORS_8831 = 0xb0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_TC_CORS_8831_DATA = 0xffff;
        constexpr   int DCTM_CH_TC_CORS_8831_DATA_OFFSET = 0;
        constexpr   int DCTM_CH_TC_CORS_8831_DATA_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_TC_FINE_8830
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_TC_FINE_8830 = 0xb1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_TC_FINE_8830_DATA = 0xffff;
        constexpr   int DCTM_CH_TC_FINE_8830_DATA_OFFSET = 0;
        constexpr   int DCTM_CH_TC_FINE_8830_DATA_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SS_W2
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SS_W2 = 0xb2;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SS_W2_SV4732 = 0xffff;
        constexpr   int DCTM_CH_SS_W2_SV4732_OFFSET = 0;
        constexpr   int DCTM_CH_SS_W2_SV4732_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SS_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SS_W1 = 0xb3;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SS_W1_SV3116 = 0xffff;
        constexpr   int DCTM_CH_SS_W1_SV3116_OFFSET = 0;
        constexpr   int DCTM_CH_SS_W1_SV3116_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SS_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SS_W0 = 0xb4;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SS_W0_SV150 = 0xffff;
        constexpr   int DCTM_CH_SS_W0_SV150_OFFSET = 0;
        constexpr   int DCTM_CH_SS_W0_SV150_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SS_CORS_8831
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SS_CORS_8831 = 0xb5;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SS_CORS_8831_DATA = 0xffff;
        constexpr   int DCTM_CH_SS_CORS_8831_DATA_OFFSET = 0;
        constexpr   int DCTM_CH_SS_CORS_8831_DATA_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_SS_FINE_8830
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SS_FINE_8830 = 0xb6;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SS_FINE_8830_DATA = 0xffff;
        constexpr   int DCTM_CH_SS_FINE_8830_DATA_OFFSET = 0;
        constexpr   int DCTM_CH_SS_FINE_8830_DATA_RESET = 0x0;
        // Definitions for CS_5_rev0::DCTM_CH_COARSE_TRKHLD
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_COARSE_TRKHLD = 0xb7;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_COARSE_TRKHLD_WE14 = 0x8000;
        constexpr   int DCTM_CH_COARSE_TRKHLD_WE14_OFFSET = 15;
        constexpr   int DCTM_CH_COARSE_TRKHLD_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_COARSE_TRKHLD_TH = 0x4000;
        constexpr   int DCTM_CH_COARSE_TRKHLD_TH_OFFSET = 14;
        constexpr   int DCTM_CH_COARSE_TRKHLD_TH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_COARSE_TRKHLD_WE70 = 0x100;
        constexpr   int DCTM_CH_COARSE_TRKHLD_WE70_OFFSET = 8;
        constexpr   int DCTM_CH_COARSE_TRKHLD_WE70_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_COARSE_TRKHLD_HOLD = 0xff;
        constexpr   int DCTM_CH_COARSE_TRKHLD_HOLD_OFFSET = 0;
        constexpr   int DCTM_CH_COARSE_TRKHLD_HOLD_RESET = 0x22;
      // End Module CS_5
      // Begin Module CS_6
        // Definitions for CS_6_rev0::DCTM_CH_DSRC_SR_CHAN_REG0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_DSRC_SR_CHAN_REG0 = 0xc6;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG0_WE98 = 0x400;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_WE98_OFFSET = 10;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_WE98_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG0_BIT98 = 0x300;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_BIT98_OFFSET = 8;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_BIT98_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG0_WE6 = 0x80;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_WE6_OFFSET = 7;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG0_BIT6 = 0x40;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_BIT6_OFFSET = 6;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_BIT6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG0_WE4 = 0x20;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_WE4_OFFSET = 5;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG0_BIT4 = 0x10;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_BIT4_OFFSET = 4;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_BIT4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG0_WE2 = 0x8;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_WE2_OFFSET = 3;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG0_BIT2 = 0x4;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_BIT2_OFFSET = 2;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_BIT2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG0_WE0 = 0x2;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_WE0_OFFSET = 1;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG0_BIT0 = 0x1;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_BIT0_OFFSET = 0;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG0_BIT0_RESET = 0x0;
        // Definitions for CS_6_rev0::DCTM_CH_DSRC_SR_CHAN_REG1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_DSRC_SR_CHAN_REG1 = 0xc7;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG1_WE4 = 0x20;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_WE4_OFFSET = 5;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG1_BIT4 = 0x10;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_BIT4_OFFSET = 4;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_BIT4_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG1_WE2 = 0x8;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_WE2_OFFSET = 3;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG1_BIT2 = 0x4;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_BIT2_OFFSET = 2;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_BIT2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG1_WE0 = 0x2;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_WE0_OFFSET = 1;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DSRC_SR_CHAN_REG1_BIT0 = 0x1;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_BIT0_OFFSET = 0;
        constexpr   int DCTM_CH_DSRC_SR_CHAN_REG1_BIT0_RESET = 0x1;
        // Definitions for CS_6_rev0::DCTM_CH_DMTR_SR_CHAN_REG0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_DMTR_SR_CHAN_REG0 = 0xc9;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_WE14 = 0x8000;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE14_OFFSET = 15;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_BIT14 = 0x4000;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_BIT14_OFFSET = 14;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_BIT14_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_WE12 = 0x2000;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE12_OFFSET = 13;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_BIT12 = 0x1000;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_BIT12_OFFSET = 12;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_BIT12_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_WE10 = 0x800;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE10_OFFSET = 11;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_BIT10 = 0x400;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_BIT10_OFFSET = 10;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_BIT10_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_WE8 = 0x200;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE8_OFFSET = 9;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_C3_CHX_DMTR_S_FILT_OFF = 0x100;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_C3_CHX_DMTR_S_FILT_OFF_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_WE54 = 0x40;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE54_OFFSET = 6;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE54_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_BIT54 = 0x30;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_BIT54_OFFSET = 4;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_BIT54_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_WE2 = 0x8;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE2_OFFSET = 3;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_C3_CHX_DMTR_S_STG1_X10 = 0x4;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_C3_CHX_DMTR_S_STG1_X10_OFFSET = 2;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_C3_CHX_DMTR_S_STG1_X10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_WE0 = 0x2;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE0_OFFSET = 1;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG0_C3_CHX_DMTR_S_11VATT = 0x1;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_C3_CHX_DMTR_S_11VATT_OFFSET = 0;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG0_C3_CHX_DMTR_S_11VATT_RESET = 0x1;
        // Definitions for CS_6_rev0::DCTM_CH_DMTR_SR_CHAN_REG1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_DMTR_SR_CHAN_REG1 = 0xca;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_WE14 = 0x8000;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE14_OFFSET = 15;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_BIT14 = 0x4000;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT14_OFFSET = 14;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT14_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_WE12 = 0x2000;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE12_OFFSET = 13;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_BIT12 = 0x1000;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT12_OFFSET = 12;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT12_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_WE10 = 0x800;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE10_OFFSET = 11;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_BIT10 = 0x400;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT10_OFFSET = 10;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT10_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_WE8 = 0x200;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE8_OFFSET = 9;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_BIT8 = 0x100;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT8_OFFSET = 8;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT8_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_WE6 = 0x80;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE6_OFFSET = 7;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_BIT6 = 0x40;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT6_OFFSET = 6;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT6_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_WE4 = 0x20;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE4_OFFSET = 5;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_BIT4 = 0x10;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT4_OFFSET = 4;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT4_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_WE2 = 0x8;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE2_OFFSET = 3;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_BIT2 = 0x4;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT2_OFFSET = 2;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT2_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_WE0 = 0x2;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE0_OFFSET = 1;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DMTR_SR_CHAN_REG1_BIT0 = 0x1;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT0_OFFSET = 0;
        constexpr   int DCTM_CH_DMTR_SR_CHAN_REG1_BIT0_RESET = 0x1;
        // Definitions for CS_6_rev0::DCTM_CH_SR_READ_0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SR_READ_0 = 0xd0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SR_READ_0_SR = 0xff00;
        constexpr   int DCTM_CH_SR_READ_0_SR_OFFSET = 8;
        constexpr   int DCTM_CH_SR_READ_0_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SR_READ_0_SR_UPD = 0xff;
        constexpr   int DCTM_CH_SR_READ_0_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_CH_SR_READ_0_SR_UPD_RESET = 0x0;
        // Definitions for CS_6_rev0::DCTM_CH_SR_READ_1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_SR_READ_1 = 0xd1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SR_READ_1_SR = 0xff00;
        constexpr   int DCTM_CH_SR_READ_1_SR_OFFSET = 8;
        constexpr   int DCTM_CH_SR_READ_1_SR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_SR_READ_1_SR_UPD = 0xff;
        constexpr   int DCTM_CH_SR_READ_1_SR_UPD_OFFSET = 0;
        constexpr   int DCTM_CH_SR_READ_1_SR_UPD_RESET = 0x0;
      // End Module CS_6
      // Begin Module CS_7
        // Definitions for CS_7_rev0::DCTM_CH_MEAS_TRIG
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_MEAS_TRIG = 0xe1;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_TRIG_WE1312 = 0x4000;
        constexpr   int DCTM_CH_MEAS_TRIG_WE1312_OFFSET = 14;
        constexpr   int DCTM_CH_MEAS_TRIG_WE1312_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_TRIG_DCMSTM = 0x3000;
        constexpr   int DCTM_CH_MEAS_TRIG_DCMSTM_OFFSET = 12;
        constexpr   int DCTM_CH_MEAS_TRIG_DCMSTM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_TRIG_WE108 = 0x800;
        constexpr   int DCTM_CH_MEAS_TRIG_WE108_OFFSET = 11;
        constexpr   int DCTM_CH_MEAS_TRIG_WE108_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_TRIG_SBSEL = 0x700;
        constexpr   int DCTM_CH_MEAS_TRIG_SBSEL_OFFSET = 8;
        constexpr   int DCTM_CH_MEAS_TRIG_SBSEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_TRIG_WE6 = 0x80;
        constexpr   int DCTM_CH_MEAS_TRIG_WE6_OFFSET = 7;
        constexpr   int DCTM_CH_MEAS_TRIG_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_TRIG_ACQUIRE_MODE = 0x40;
        constexpr   int DCTM_CH_MEAS_TRIG_ACQUIRE_MODE_OFFSET = 6;
        constexpr   int DCTM_CH_MEAS_TRIG_ACQUIRE_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_TRIG_WE0 = 0x20;
        constexpr   int DCTM_CH_MEAS_TRIG_WE0_OFFSET = 5;
        constexpr   int DCTM_CH_MEAS_TRIG_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_TRIG_TIME = 0x1f;
        constexpr   int DCTM_CH_MEAS_TRIG_TIME_OFFSET = 0;
        constexpr   int DCTM_CH_MEAS_TRIG_TIME_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_DATA_DIV
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_DATA_DIV = 0xe2;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_DATA_DIV_DATA = 0xffff;
        constexpr   int DCTM_CH_DATA_DIV_DATA_OFFSET = 0;
        constexpr   int DCTM_CH_DATA_DIV_DATA_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_CAP_DELAY_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_CAP_DELAY_W1 = 0xe4;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CAP_DELAY_W1_DELAY = 0xffff;
        constexpr   int DCTM_CH_CAP_DELAY_W1_DELAY_OFFSET = 0;
        constexpr   int DCTM_CH_CAP_DELAY_W1_DELAY_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_CAP_DELAY_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_CAP_DELAY_W0 = 0xe5;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CAP_DELAY_W0_DELAY = 0xffff;
        constexpr   int DCTM_CH_CAP_DELAY_W0_DELAY_OFFSET = 0;
        constexpr   int DCTM_CH_CAP_DELAY_W0_DELAY_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_CAP_LENGTH_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_CAP_LENGTH_W1 = 0xe6;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CAP_LENGTH_W1_CL1 = 0xffff;
        constexpr   int DCTM_CH_CAP_LENGTH_W1_CL1_OFFSET = 0;
        constexpr   int DCTM_CH_CAP_LENGTH_W1_CL1_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_CAP_LENGTH_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_CAP_LENGTH_W0 = 0xe7;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CAP_LENGTH_W0_CL0 = 0xffff;
        constexpr   int DCTM_CH_CAP_LENGTH_W0_CL0_OFFSET = 0;
        constexpr   int DCTM_CH_CAP_LENGTH_W0_CL0_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_POINT_AVG_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_POINT_AVG_W1 = 0xe8;
        // Definitions for CS_7_rev0::DCTM_CH_POINT_AVG_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_POINT_AVG_W0 = 0xe9;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_POINT_AVG_W0_PAVG = 0xffff;
        constexpr   int DCTM_CH_POINT_AVG_W0_PAVG_OFFSET = 0;
        constexpr   int DCTM_CH_POINT_AVG_W0_PAVG_RESET = 0x1;
        // Definitions for CS_7_rev0::DCTM_CH_CAP_COUNT_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_CAP_COUNT_W1 = 0xea;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CAP_COUNT_W1_CNT = 0xffff;
        constexpr   int DCTM_CH_CAP_COUNT_W1_CNT_OFFSET = 0;
        constexpr   int DCTM_CH_CAP_COUNT_W1_CNT_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_CAP_COUNT_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_CAP_COUNT_W0 = 0xeb;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_CAP_COUNT_W0_CNT = 0xffff;
        constexpr   int DCTM_CH_CAP_COUNT_W0_CNT_OFFSET = 0;
        constexpr   int DCTM_CH_CAP_COUNT_W0_CNT_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_MEAS_DATA_HI_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_MEAS_DATA_HI_W1 = 0xec;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_DATA_HI_W1_DATA = 0xffff;
        constexpr   int DCTM_CH_MEAS_DATA_HI_W1_DATA_OFFSET = 0;
        constexpr   int DCTM_CH_MEAS_DATA_HI_W1_DATA_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_MEAS_DATA_HI_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_MEAS_DATA_HI_W0 = 0xed;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_DATA_HI_W0_DATA = 0xffff;
        constexpr   int DCTM_CH_MEAS_DATA_HI_W0_DATA_OFFSET = 0;
        constexpr   int DCTM_CH_MEAS_DATA_HI_W0_DATA_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_MEAS_DATA_LO_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_MEAS_DATA_LO_W1 = 0xee;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_DATA_LO_W1_DATA = 0xffff;
        constexpr   int DCTM_CH_MEAS_DATA_LO_W1_DATA_OFFSET = 0;
        constexpr   int DCTM_CH_MEAS_DATA_LO_W1_DATA_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_MEAS_DATA_LO_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_MEAS_DATA_LO_W0 = 0xef;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_MEAS_DATA_LO_W0_DATA = 0xffff;
        constexpr   int DCTM_CH_MEAS_DATA_LO_W0_DATA_OFFSET = 0;
        constexpr   int DCTM_CH_MEAS_DATA_LO_W0_DATA_RESET = 0x0;
        // Definitions for CS_7_rev0::DCTM_CH_TEST_REG
        constexpr  XDB::REG_ADDR_TYPE DCTM_CH_TEST_REG = 0xff;
        constexpr   XDB::REG_MASK_TYPE DCTM_CH_TEST_REG_CHANNEL_TEST_REGISTER = 0xffff;
        constexpr   int DCTM_CH_TEST_REG_CHANNEL_TEST_REGISTER_OFFSET = 0;
        constexpr   int DCTM_CH_TEST_REG_CHANNEL_TEST_REGISTER_RESET = 0x0;
        // End Module CS_7
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("DCTM");
            // Module CS_0
            myRegs.add(new XDB::RegisterInfo("DCTM_AUDIO_SYNC_DRV", DCTM_AUDIO_SYNC_DRV, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_AUDIO_SYNC_DRV_WE1412), static_cast<unsigned int>(DCTM_AUDIO_SYNC_DRV_WE1412),
                           "W", static_cast<unsigned int>(DCTM_AUDIO_SYNC_DRV_WE108), static_cast<unsigned int>(DCTM_AUDIO_SYNC_DRV_WE108),
                           "W", static_cast<unsigned int>(DCTM_AUDIO_SYNC_DRV_WE64), static_cast<unsigned int>(DCTM_AUDIO_SYNC_DRV_WE64),
                           "W", static_cast<unsigned int>(DCTM_AUDIO_SYNC_DRV_WE20), static_cast<unsigned int>(DCTM_AUDIO_SYNC_DRV_WE20), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_BDEEPROM", DCTM_BDEEPROM, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("DCTM_BDID", DCTM_BDID, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_BD_BCNT_H", DCTM_BD_BCNT_H, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_BD_BCNT_L", DCTM_BD_BCNT_L, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_BRD_CSR", DCTM_BRD_CSR, 0, 0x50));
            myRegs.add(new XDB::RegisterInfo("DCTM_SYNC_DRV", DCTM_SYNC_DRV, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SYNC_DRV_WE14), static_cast<unsigned int>(DCTM_SYNC_DRV_WE14),
                           "W", static_cast<unsigned int>(DCTM_SYNC_DRV_WE12), static_cast<unsigned int>(DCTM_SYNC_DRV_WE12),
                           "W", static_cast<unsigned int>(DCTM_SYNC_DRV_WE10), static_cast<unsigned int>(DCTM_SYNC_DRV_WE10),
                           "W", static_cast<unsigned int>(DCTM_SYNC_DRV_WE8), static_cast<unsigned int>(DCTM_SYNC_DRV_WE8),
                           "W", static_cast<unsigned int>(DCTM_SYNC_DRV_WE6), static_cast<unsigned int>(DCTM_SYNC_DRV_WE6),
                           "W", static_cast<unsigned int>(DCTM_SYNC_DRV_WE4), static_cast<unsigned int>(DCTM_SYNC_DRV_WE4),
                           "W", static_cast<unsigned int>(DCTM_SYNC_DRV_WE2), static_cast<unsigned int>(DCTM_SYNC_DRV_WE2),
                           "W", static_cast<unsigned int>(DCTM_SYNC_DRV_WE0), static_cast<unsigned int>(DCTM_SYNC_DRV_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_SYNC_RCV", DCTM_SYNC_RCV, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SYNC_RCV_WE14), static_cast<unsigned int>(DCTM_SYNC_RCV_WE14),
                           "W", static_cast<unsigned int>(DCTM_SYNC_RCV_WE12), static_cast<unsigned int>(DCTM_SYNC_RCV_WE12),
                           "W", static_cast<unsigned int>(DCTM_SYNC_RCV_WE10), static_cast<unsigned int>(DCTM_SYNC_RCV_WE10),
                           "W", static_cast<unsigned int>(DCTM_SYNC_RCV_WE8), static_cast<unsigned int>(DCTM_SYNC_RCV_WE8),
                           "W", static_cast<unsigned int>(DCTM_SYNC_RCV_WE6), static_cast<unsigned int>(DCTM_SYNC_RCV_WE6),
                           "W", static_cast<unsigned int>(DCTM_SYNC_RCV_WE4), static_cast<unsigned int>(DCTM_SYNC_RCV_WE4),
                           "W", static_cast<unsigned int>(DCTM_SYNC_RCV_WE2), static_cast<unsigned int>(DCTM_SYNC_RCV_WE2),
                           "W", static_cast<unsigned int>(DCTM_SYNC_RCV_WE0), static_cast<unsigned int>(DCTM_SYNC_RCV_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_SYNC_READ", DCTM_SYNC_READ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_SYNC_TEST", DCTM_SYNC_TEST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SYNC_TRG_MODE", DCTM_SYNC_TRG_MODE, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE14), static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE14),
                           "W", static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE12), static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE12),
                           "W", static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE10), static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE10),
                           "W", static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE8), static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE8),
                           "W", static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE6), static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE6),
                           "W", static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE4), static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE4),
                           "W", static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE2), static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE2),
                           "W", static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE0), static_cast<unsigned int>(DCTM_SYNC_TRG_MODE_WE0), static_cast<const char*>(0)));
            // Module CS_1
            myRegs.add(new XDB::RegisterInfo("DCTM_BRD_TEST", DCTM_BRD_TEST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CHECKSUM_W0", DCTM_CHECKSUM_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CHECKSUM_W1", DCTM_CHECKSUM_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_CUR_ADDR_W0", DCTM_CH_CUR_ADDR_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_CUR_ADDR_W1", DCTM_CH_CUR_ADDR_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_START_ADDR_W0", DCTM_CH_START_ADDR_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_START_ADDR_W1", DCTM_CH_START_ADDR_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CPU_CPU_ADDR_W0", DCTM_CPU_CPU_ADDR_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CPU_CUR_ADDR_W1", DCTM_CPU_CUR_ADDR_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CPU_START_ADDR_W0", DCTM_CPU_START_ADDR_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CPU_START_ADDR_W1", DCTM_CPU_START_ADDR_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_LCB_RD_CNT_W0", DCTM_LCB_RD_CNT_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_LCB_RD_CNT_W1", DCTM_LCB_RD_CNT_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_LCB_WR_CNT_W0", DCTM_LCB_WR_CNT_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_LCB_WR_CNT_W1", DCTM_LCB_WR_CNT_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_MEM_DAT_W0", DCTM_MEM_DAT_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_MEM_MISC", DCTM_MEM_MISC, 0, 0x31),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_MEM_MISC_WE4), static_cast<unsigned int>(DCTM_MEM_MISC_WE4),
                           "W", static_cast<unsigned int>(DCTM_MEM_MISC_WR_MEM), static_cast<unsigned int>(DCTM_MEM_MISC_WR_MEM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_MEM_STATUS", DCTM_MEM_STATUS, 0, 0x0));
            // Module CS_2
            myRegs.add(new XDB::RegisterInfo("DCTM_ANY_REG", DCTM_ANY_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CHAN_SEL", DCTM_CHAN_SEL, 0, 0x7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CHAN_SEL_WE), static_cast<unsigned int>(DCTM_CHAN_SEL_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_DC_DASP", DCTM_DC_DASP, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("DCTM_MEAS_CSR", DCTM_MEAS_CSR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_MISC_REG", DCTM_MISC_REG, 0, 0xf0fc),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_MISC_REG_WE_BF1), static_cast<unsigned int>(DCTM_MISC_REG_WE_BF1),
                           "W", static_cast<unsigned int>(DCTM_MISC_REG_WE_BF2), static_cast<unsigned int>(DCTM_MISC_REG_WE_BF2),
                           "W", static_cast<unsigned int>(DCTM_MISC_REG_WE_TC), static_cast<unsigned int>(DCTM_MISC_REG_WE_TC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_RXD_COMM", DCTM_RXD_COMM, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_RXD_DATA", DCTM_RXD_DATA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_SCB_ADDR", DCTM_SCB_ADDR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_SG_BUSY", DCTM_SG_BUSY, 0, 0xcccc),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SG_BUSY_WE14), static_cast<unsigned int>(DCTM_SG_BUSY_WE14),
                           "W", static_cast<unsigned int>(DCTM_SG_BUSY_WE10), static_cast<unsigned int>(DCTM_SG_BUSY_WE10),
                           "W", static_cast<unsigned int>(DCTM_SG_BUSY_WE6), static_cast<unsigned int>(DCTM_SG_BUSY_WE6),
                           "W", static_cast<unsigned int>(DCTM_SG_BUSY_WE2), static_cast<unsigned int>(DCTM_SG_BUSY_WE2), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_TEST_REG", DCTM_TEST_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_THMD_ACCUM_W0", DCTM_THMD_ACCUM_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_THMD_ACCUM_W1", DCTM_THMD_ACCUM_W1, 0, 0x9f8f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_THMD_ACCUM_W1_WE_DIVBY), static_cast<unsigned int>(DCTM_THMD_ACCUM_W1_WE_DIVBY),
                           "W", static_cast<unsigned int>(DCTM_THMD_ACCUM_W1_WE1916), static_cast<unsigned int>(DCTM_THMD_ACCUM_W1_WE1916), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_THMD_BYPASS", DCTM_THMD_BYPASS, 0, 0x987f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_THMD_BYPASS_WE12), static_cast<unsigned int>(DCTM_THMD_BYPASS_WE12),
                           "W", static_cast<unsigned int>(DCTM_THMD_BYPASS_WE60), static_cast<unsigned int>(DCTM_THMD_BYPASS_WE60), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_THMD_CLAMP", DCTM_THMD_CLAMP, 0, 0x9f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_THMD_CLAMP_WE_CL_DIVBY), static_cast<unsigned int>(DCTM_THMD_CLAMP_WE_CL_DIVBY), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_THMD_FREQ_ADDR", DCTM_THMD_FREQ_ADDR, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_THMD_FREQ_ADDR_WE_PERIOD), static_cast<unsigned int>(DCTM_THMD_FREQ_ADDR_WE_PERIOD),
                           "W", static_cast<unsigned int>(DCTM_THMD_FREQ_ADDR_WE), static_cast<unsigned int>(DCTM_THMD_FREQ_ADDR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_THMD_SETPOINT", DCTM_THMD_SETPOINT, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_THMD_SETPOINT_WE_HIGHGAIN), static_cast<unsigned int>(DCTM_THMD_SETPOINT_WE_HIGHGAIN),
                           "W", static_cast<unsigned int>(DCTM_THMD_SETPOINT_WE_SETPOINT), static_cast<unsigned int>(DCTM_THMD_SETPOINT_WE_SETPOINT), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_THMD_TEMP", DCTM_THMD_TEMP, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_TP_CNTL_REG", DCTM_TP_CNTL_REG, 0, 0x3f3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_TP_CNTL_REG_WE_TP1_MUX), static_cast<unsigned int>(DCTM_TP_CNTL_REG_WE_TP1_MUX),
                           "W", static_cast<unsigned int>(DCTM_TP_CNTL_REG_WE_TP2_MUX), static_cast<unsigned int>(DCTM_TP_CNTL_REG_WE_TP2_MUX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_TXD_COMM", DCTM_TXD_COMM, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_TXD_DATA", DCTM_TXD_DATA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_VREF2_DAC_DATA", DCTM_VREF2_DAC_DATA, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_VREF_DAC_DATA", DCTM_VREF_DAC_DATA, 0, 0xffff));
            // Module CS_3
            myRegs.add(new XDB::RegisterInfo("DCTM_GLB_THMD_SR", DCTM_GLB_THMD_SR, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_GLB_THMD_SR_WE), static_cast<unsigned int>(DCTM_GLB_THMD_SR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_GLB_THMD_SR_READ", DCTM_GLB_THMD_SR_READ, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_BKPL_CH_REG0", DCTM_SR_BKPL_CH_REG0, 0, 0xfff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE10), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE10),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE8), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE8),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE6), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE6),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE4), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE4),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE2), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE2),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE0), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG0_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_BKPL_CH_REG1", DCTM_SR_BKPL_CH_REG1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE1413), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE1413),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE1110), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE1110),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE8), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE8),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE6), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE6),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE4), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE4),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE2), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE2),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE0), static_cast<unsigned int>(DCTM_SR_BKPL_CH_REG1_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_BKPL_READ_0", DCTM_SR_BKPL_READ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_BKPL_READ_1", DCTM_SR_BKPL_READ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_BKPL_READ_2", DCTM_SR_BKPL_READ_2, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_BKPL_READ_3", DCTM_SR_BKPL_READ_3, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_BKPL_REG2", DCTM_SR_BKPL_REG2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE14), static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE14),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE13), static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE13),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE10), static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE10),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE8), static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE8),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE6), static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE6),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE4), static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE4),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE2), static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE2),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE0), static_cast<unsigned int>(DCTM_SR_BKPL_REG2_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_BKPL_REG3", DCTM_SR_BKPL_REG3, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE14), static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE14),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE12), static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE12),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE10), static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE10),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE8), static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE8),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE6), static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE6),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE4), static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE4),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE2), static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE2),
                           "W", static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE0), static_cast<unsigned int>(DCTM_SR_BKPL_REG3_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_CABL_CH_REG0", DCTM_SR_CABL_CH_REG0, 0, 0xfff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE10), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE10),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE8), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE8),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE6), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE6),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE4), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE4),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE2), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE2),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE0), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG0_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_CABL_CH_REG1", DCTM_SR_CABL_CH_REG1, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG1_WE8), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG1_WE8),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG1_WE6), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG1_WE6),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG1_WE4), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG1_WE4),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG1_WE2), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG1_WE2),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG1_WE0), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG1_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_CABL_CH_REG2", DCTM_SR_CABL_CH_REG2, 0, 0xf3ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE14), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE14),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE12), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE12),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE8), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE8),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE6), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE6),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE4), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE4),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE2), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE2),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE0), static_cast<unsigned int>(DCTM_SR_CABL_CH_REG2_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_CABL_READ_0", DCTM_SR_CABL_READ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_CABL_READ_1", DCTM_SR_CABL_READ_1, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_CABL_READ_2", DCTM_SR_CABL_READ_2, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_CABL_READ_3", DCTM_SR_CABL_READ_3, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_CABL_READ_4", DCTM_SR_CABL_READ_4, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_CABL_REG3", DCTM_SR_CABL_REG3, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_REG3_WE8), static_cast<unsigned int>(DCTM_SR_CABL_REG3_WE8),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_REG3_WE6), static_cast<unsigned int>(DCTM_SR_CABL_REG3_WE6),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_REG3_WE4), static_cast<unsigned int>(DCTM_SR_CABL_REG3_WE4),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_REG3_WE2), static_cast<unsigned int>(DCTM_SR_CABL_REG3_WE2),
                           "W", static_cast<unsigned int>(DCTM_SR_CABL_REG3_WE0), static_cast<unsigned int>(DCTM_SR_CABL_REG3_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_IOCON_CH_REG0", DCTM_SR_IOCON_CH_REG0, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE14), static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE14),
                           "W", static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE12), static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE12),
                           "W", static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE10), static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE10),
                           "W", static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE8), static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE8),
                           "W", static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE6), static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE6),
                           "W", static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE4), static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE4),
                           "W", static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE2), static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE2),
                           "W", static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE0), static_cast<unsigned int>(DCTM_SR_IOCON_CH_REG0_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_IOCON_READ_0", DCTM_SR_IOCON_READ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_SR_IOCON_READ_1", DCTM_SR_IOCON_READ_1, 0, 0xff));
            // Module CS_4
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_CSR", DCTM_CH_CSR, 0, 0xbfbf),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_CSR_WE4), static_cast<unsigned int>(DCTM_CH_CSR_WE4),
                           "W", static_cast<unsigned int>(DCTM_CH_CSR_WE2), static_cast<unsigned int>(DCTM_CH_CSR_WE2),
                           "W", static_cast<unsigned int>(DCTM_CH_CSR_WE0), static_cast<unsigned int>(DCTM_CH_CSR_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_ST_MEAS_FREQ_DIV", DCTM_CH_ST_MEAS_FREQ_DIV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_ST_MEAS_FREQ_DIV_W1", DCTM_CH_ST_MEAS_FREQ_DIV_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_ST_MEAS_STEP_NUM", DCTM_CH_ST_MEAS_STEP_NUM, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_ST_MEAS_STEP_NUM_W1", DCTM_CH_ST_MEAS_STEP_NUM_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_ST_SG_FREQ_DIV", DCTM_CH_ST_SG_FREQ_DIV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_ST_SG_FREQ_DIV_W1", DCTM_CH_ST_SG_FREQ_DIV_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_ST_SG_STEP_NUM", DCTM_CH_ST_SG_STEP_NUM, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_ST_SG_STEP_NUM_W1", DCTM_CH_ST_SG_STEP_NUM_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SYNC_SEL", DCTM_CH_SYNC_SEL, 0, 0xf),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_SYNC_SEL_WE20), static_cast<unsigned int>(DCTM_CH_SYNC_SEL_WE20), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_TRK_HLD", DCTM_CH_TRK_HLD, 0, 0xc1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_TRK_HLD_WE14), static_cast<unsigned int>(DCTM_CH_TRK_HLD_WE14),
                           "W", static_cast<unsigned int>(DCTM_CH_TRK_HLD_WE70), static_cast<unsigned int>(DCTM_CH_TRK_HLD_WE70), static_cast<const char*>(0)));
            // Module CS_5
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_CM_CAL_DAC", DCTM_CH_CM_CAL_DAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_COARSE_TRKHLD", DCTM_CH_COARSE_TRKHLD, 0, 0xc1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_COARSE_TRKHLD_WE14), static_cast<unsigned int>(DCTM_CH_COARSE_TRKHLD_WE14),
                           "W", static_cast<unsigned int>(DCTM_CH_COARSE_TRKHLD_WE70), static_cast<unsigned int>(DCTM_CH_COARSE_TRKHLD_WE70), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_CF_DATA_W0", DCTM_CH_SG_CF_DATA_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_CF_DATA_W1", DCTM_CH_SG_CF_DATA_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_CF_INDEX", DCTM_CH_SG_CF_INDEX, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_SG_CF_INDEX_WEP), static_cast<unsigned int>(DCTM_CH_SG_CF_INDEX_WEP),
                           "W", static_cast<unsigned int>(DCTM_CH_SG_CF_INDEX_WEI), static_cast<unsigned int>(DCTM_CH_SG_CF_INDEX_WEI), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_CM_DAC", DCTM_CH_SG_CM_DAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_CNTL", DCTM_CH_SG_CNTL, 0, 0xc3f7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_SG_CNTL_WE14), static_cast<unsigned int>(DCTM_CH_SG_CNTL_WE14),
                           "W", static_cast<unsigned int>(DCTM_CH_SG_CNTL_WE8), static_cast<unsigned int>(DCTM_CH_SG_CNTL_WE8),
                           "W", static_cast<unsigned int>(DCTM_CH_SG_CNTL_WE0), static_cast<unsigned int>(DCTM_CH_SG_CNTL_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_MODE", DCTM_CH_SG_MODE, 0, 0x7f00),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_SG_MODE_WEM), static_cast<unsigned int>(DCTM_CH_SG_MODE_WEM),
                           "W", static_cast<unsigned int>(DCTM_CH_SG_MODE_WET), static_cast<unsigned int>(DCTM_CH_SG_MODE_WET), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_PTS_SLOPE_W0", DCTM_CH_SG_PTS_SLOPE_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_PTS_SLOPE_W1", DCTM_CH_SG_PTS_SLOPE_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_STEP_VALUE_W0", DCTM_CH_SG_STEP_VALUE_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_STEP_VALUE_W1", DCTM_CH_SG_STEP_VALUE_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_STEP_VALUE_W2", DCTM_CH_SG_STEP_VALUE_W2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_STRT_VALUE_W0", DCTM_CH_SG_STRT_VALUE_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SG_STRT_VALUE_W1", DCTM_CH_SG_STRT_VALUE_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SS_CORS_8831", DCTM_CH_SS_CORS_8831, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SS_FINE_8830", DCTM_CH_SS_FINE_8830, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SS_W0", DCTM_CH_SS_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SS_W1", DCTM_CH_SS_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SS_W2", DCTM_CH_SS_W2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_TC_CORS_8831", DCTM_CH_TC_CORS_8831, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_TC_FINE_8830", DCTM_CH_TC_FINE_8830, 0, 0xffff));
            // Module CS_6
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_DMTR_SR_CHAN_REG0", DCTM_CH_DMTR_SR_CHAN_REG0, 0, 0xff7f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE14), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE14),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE12), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE12),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE10), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE10),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE8), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE8),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE54), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE54),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE2), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE2),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE0), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG0_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_DMTR_SR_CHAN_REG1", DCTM_CH_DMTR_SR_CHAN_REG1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE14), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE14),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE12), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE12),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE10), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE10),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE8), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE8),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE6), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE6),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE4), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE4),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE2), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE2),
                           "W", static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE0), static_cast<unsigned int>(DCTM_CH_DMTR_SR_CHAN_REG1_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_DSRC_SR_CHAN_REG0", DCTM_CH_DSRC_SR_CHAN_REG0, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG0_WE98), static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG0_WE98),
                           "W", static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG0_WE6), static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG0_WE6),
                           "W", static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG0_WE4), static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG0_WE4),
                           "W", static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG0_WE2), static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG0_WE2),
                           "W", static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG0_WE0), static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG0_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_DSRC_SR_CHAN_REG1", DCTM_CH_DSRC_SR_CHAN_REG1, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG1_WE4), static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG1_WE4),
                           "W", static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG1_WE2), static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG1_WE2),
                           "W", static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG1_WE0), static_cast<unsigned int>(DCTM_CH_DSRC_SR_CHAN_REG1_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SR_READ_0", DCTM_CH_SR_READ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_SR_READ_1", DCTM_CH_SR_READ_1, 0, 0xff));
            // Module CS_7
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_CAP_COUNT_W0", DCTM_CH_CAP_COUNT_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_CAP_COUNT_W1", DCTM_CH_CAP_COUNT_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_CAP_DELAY_W0", DCTM_CH_CAP_DELAY_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_CAP_DELAY_W1", DCTM_CH_CAP_DELAY_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_CAP_LENGTH_W0", DCTM_CH_CAP_LENGTH_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_CAP_LENGTH_W1", DCTM_CH_CAP_LENGTH_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_DATA_DIV", DCTM_CH_DATA_DIV, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_MEAS_DATA_HI_W0", DCTM_CH_MEAS_DATA_HI_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_MEAS_DATA_HI_W1", DCTM_CH_MEAS_DATA_HI_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_MEAS_DATA_LO_W0", DCTM_CH_MEAS_DATA_LO_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_MEAS_DATA_LO_W1", DCTM_CH_MEAS_DATA_LO_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_MEAS_TRIG", DCTM_CH_MEAS_TRIG, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_CH_MEAS_TRIG_WE1312), static_cast<unsigned int>(DCTM_CH_MEAS_TRIG_WE1312),
                           "W", static_cast<unsigned int>(DCTM_CH_MEAS_TRIG_WE108), static_cast<unsigned int>(DCTM_CH_MEAS_TRIG_WE108),
                           "W", static_cast<unsigned int>(DCTM_CH_MEAS_TRIG_WE6), static_cast<unsigned int>(DCTM_CH_MEAS_TRIG_WE6),
                           "W", static_cast<unsigned int>(DCTM_CH_MEAS_TRIG_WE0), static_cast<unsigned int>(DCTM_CH_MEAS_TRIG_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_POINT_AVG_W0", DCTM_CH_POINT_AVG_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_POINT_AVG_W1", DCTM_CH_POINT_AVG_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_CH_TEST_REG", DCTM_CH_TEST_REG, 0, 0x0));
        }
#endif // INSTALL_REGTABLE
      } // End DCTM
      namespace AUDIO { 
     // Begin Module CS_8
        // Definitions for CS_8_rev0::DCTM_AC_BDID
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_BDID = 0x100;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BDID_BOARD_MANUFACTURER = 0x4000;
        constexpr   int DCTM_AC_BDID_BOARD_MANUFACTURER_OFFSET = 14;
        constexpr   int DCTM_AC_BDID_BOARD_MANUFACTURER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BDID_BOARD_ID = 0x3fff;
        constexpr   int DCTM_AC_BDID_BOARD_ID_OFFSET = 0;
        constexpr   int DCTM_AC_BDID_BOARD_ID_RESET = 0x48e;
        // Definitions for CS_8_rev0::DCTM_AC_BDEEPROM
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_BDEEPROM = 0x101;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BDEEPROM_FPGA_REVISION = 0xff00;
        constexpr   int DCTM_AC_BDEEPROM_FPGA_REVISION_OFFSET = 8;
        constexpr   int DCTM_AC_BDEEPROM_FPGA_REVISION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BDEEPROM_BRD_I2C_READ_DATA = 0x80;
        constexpr   int DCTM_AC_BDEEPROM_BRD_I2C_READ_DATA_OFFSET = 7;
        constexpr   int DCTM_AC_BDEEPROM_BRD_I2C_READ_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BDEEPROM_BRD_I2C_WRITE_ENABLE = 0x4;
        constexpr   int DCTM_AC_BDEEPROM_BRD_I2C_WRITE_ENABLE_OFFSET = 2;
        constexpr   int DCTM_AC_BDEEPROM_BRD_I2C_WRITE_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BDEEPROM_BRD_I2C_SCLK = 0x2;
        constexpr   int DCTM_AC_BDEEPROM_BRD_I2C_SCLK_OFFSET = 1;
        constexpr   int DCTM_AC_BDEEPROM_BRD_I2C_SCLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BDEEPROM_BRD_I2C_WRITE_DATA = 0x1;
        constexpr   int DCTM_AC_BDEEPROM_BRD_I2C_WRITE_DATA_OFFSET = 0;
        constexpr   int DCTM_AC_BDEEPROM_BRD_I2C_WRITE_DATA_RESET = 0x0;
        // Definitions for CS_8_rev0::DCTM_BD_BCNT_H
        constexpr  XDB::REG_ADDR_TYPE DCTM_BD_BCNT_H = 0x104;
        constexpr   XDB::REG_MASK_TYPE DCTM_BD_BCNT_H_CNTH = 0xffff;
        constexpr   int DCTM_BD_BCNT_H_CNTH_OFFSET = 0;
        constexpr   int DCTM_BD_BCNT_H_CNTH_RESET = 0x0;
        // Definitions for CS_8_rev0::DCTM_BD_BCNT_L
        constexpr  XDB::REG_ADDR_TYPE DCTM_BD_BCNT_L = 0x105;
        constexpr   XDB::REG_MASK_TYPE DCTM_BD_BCNT_L_CNTL = 0xffff;
        constexpr   int DCTM_BD_BCNT_L_CNTL_OFFSET = 0;
        constexpr   int DCTM_BD_BCNT_L_CNTL_RESET = 0x0;
        // Definitions for CS_8_rev0::DCTM_AC_BRD_CSR
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_BRD_CSR = 0x109;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_WE9 = 0x8000;
        constexpr   int DCTM_AC_BRD_CSR_WE9_OFFSET = 15;
        constexpr   int DCTM_AC_BRD_CSR_WE9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_P9 = 0x4000;
        constexpr   int DCTM_AC_BRD_CSR_P9_OFFSET = 14;
        constexpr   int DCTM_AC_BRD_CSR_P9_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_IO = 0x1000;
        constexpr   int DCTM_AC_BRD_CSR_IO_OFFSET = 12;
        constexpr   int DCTM_AC_BRD_CSR_IO_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_P3 = 0x800;
        constexpr   int DCTM_AC_BRD_CSR_P3_OFFSET = 11;
        constexpr   int DCTM_AC_BRD_CSR_P3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_P2 = 0x400;
        constexpr   int DCTM_AC_BRD_CSR_P2_OFFSET = 10;
        constexpr   int DCTM_AC_BRD_CSR_P2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_P1 = 0x200;
        constexpr   int DCTM_AC_BRD_CSR_P1_OFFSET = 9;
        constexpr   int DCTM_AC_BRD_CSR_P1_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_P0 = 0x100;
        constexpr   int DCTM_AC_BRD_CSR_P0_OFFSET = 8;
        constexpr   int DCTM_AC_BRD_CSR_P0_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_E0 = 0x20;
        constexpr   int DCTM_AC_BRD_CSR_E0_OFFSET = 5;
        constexpr   int DCTM_AC_BRD_CSR_E0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_DP = 0x10;
        constexpr   int DCTM_AC_BRD_CSR_DP_OFFSET = 4;
        constexpr   int DCTM_AC_BRD_CSR_DP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_W0 = 0x8;
        constexpr   int DCTM_AC_BRD_CSR_W0_OFFSET = 3;
        constexpr   int DCTM_AC_BRD_CSR_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_CE = 0x4;
        constexpr   int DCTM_AC_BRD_CSR_CE_OFFSET = 2;
        constexpr   int DCTM_AC_BRD_CSR_CE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_CSR_R0 = 0x1;
        constexpr   int DCTM_AC_BRD_CSR_R0_OFFSET = 0;
        constexpr   int DCTM_AC_BRD_CSR_R0_RESET = 0x0;
      // End Module CS_8
      // Begin Module CS_9
        // Definitions for CS_9_rev0::DCTM_AC_CPU_START_ADDR_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_CPU_START_ADDR_W1 = 0x120;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_CPU_START_ADDR_W1_MEM_STRT1 = 0xffff;
        constexpr   int DCTM_AC_CPU_START_ADDR_W1_MEM_STRT1_OFFSET = 0;
        constexpr   int DCTM_AC_CPU_START_ADDR_W1_MEM_STRT1_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_AC_CPU_START_ADDR_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_CPU_START_ADDR_W0 = 0x121;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_CPU_START_ADDR_W0_MEM_STRT0 = 0xffff;
        constexpr   int DCTM_AC_CPU_START_ADDR_W0_MEM_STRT0_OFFSET = 0;
        constexpr   int DCTM_AC_CPU_START_ADDR_W0_MEM_STRT0_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_AC_CPU_CUR_ADDR_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_CPU_CUR_ADDR_W1 = 0x122;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_CPU_CUR_ADDR_W1_MEM_CUR1 = 0xffff;
        constexpr   int DCTM_AC_CPU_CUR_ADDR_W1_MEM_CUR1_OFFSET = 0;
        constexpr   int DCTM_AC_CPU_CUR_ADDR_W1_MEM_CUR1_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_AC_CPU_CUR_ADDR_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_CPU_CUR_ADDR_W0 = 0x123;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_CPU_CUR_ADDR_W0_MEM_CUR0 = 0xffff;
        constexpr   int DCTM_AC_CPU_CUR_ADDR_W0_MEM_CUR0_OFFSET = 0;
        constexpr   int DCTM_AC_CPU_CUR_ADDR_W0_MEM_CUR0_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_AC_MEM_DAT_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_MEM_DAT_W0 = 0x125;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_DAT_W0_MEM_DATA = 0xffff;
        constexpr   int DCTM_AC_MEM_DAT_W0_MEM_DATA_OFFSET = 0;
        constexpr   int DCTM_AC_MEM_DAT_W0_MEM_DATA_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_ACB_RD_CNT_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACB_RD_CNT_W1 = 0x126;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACB_RD_CNT_W1_MEM_DADA_LCB1 = 0xffff;
        constexpr   int DCTM_ACB_RD_CNT_W1_MEM_DADA_LCB1_OFFSET = 0;
        constexpr   int DCTM_ACB_RD_CNT_W1_MEM_DADA_LCB1_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_ACB_RD_CNT_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACB_RD_CNT_W0 = 0x127;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACB_RD_CNT_W0_MEM_DADA_LCB0 = 0xffff;
        constexpr   int DCTM_ACB_RD_CNT_W0_MEM_DADA_LCB0_OFFSET = 0;
        constexpr   int DCTM_ACB_RD_CNT_W0_MEM_DADA_LCB0_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_ACB_WR_CNT_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACB_WR_CNT_W1 = 0x128;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACB_WR_CNT_W1_WR_REM1 = 0xffff;
        constexpr   int DCTM_ACB_WR_CNT_W1_WR_REM1_OFFSET = 0;
        constexpr   int DCTM_ACB_WR_CNT_W1_WR_REM1_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_ACB_WR_CNT_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACB_WR_CNT_W0 = 0x129;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACB_WR_CNT_W0_WR_REM0 = 0xffff;
        constexpr   int DCTM_ACB_WR_CNT_W0_WR_REM0_OFFSET = 0;
        constexpr   int DCTM_ACB_WR_CNT_W0_WR_REM0_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_AC_MEM_MISC
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_MEM_MISC = 0x12a;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_MISC_IDLE = 0xf000;
        constexpr   int DCTM_AC_MEM_MISC_IDLE_OFFSET = 12;
        constexpr   int DCTM_AC_MEM_MISC_IDLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_MISC_W0 = 0x20;
        constexpr   int DCTM_AC_MEM_MISC_W0_OFFSET = 5;
        constexpr   int DCTM_AC_MEM_MISC_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_MISC_LM = 0x10;
        constexpr   int DCTM_AC_MEM_MISC_LM_OFFSET = 4;
        constexpr   int DCTM_AC_MEM_MISC_LM_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_MISC_WM = 0x1;
        constexpr   int DCTM_AC_MEM_MISC_WM_OFFSET = 0;
        constexpr   int DCTM_AC_MEM_MISC_WM_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_AC_MEM_STATUS
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_MEM_STATUS = 0x12b;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_STATUS_CH4_DDR_WRITE_PATH_BUSY = 0x8000;
        constexpr   int DCTM_AC_MEM_STATUS_CH4_DDR_WRITE_PATH_BUSY_OFFSET = 15;
        constexpr   int DCTM_AC_MEM_STATUS_CH4_DDR_WRITE_PATH_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_STATUS_CH3_DDR_WRITE_PATH_BUSY = 0x4000;
        constexpr   int DCTM_AC_MEM_STATUS_CH3_DDR_WRITE_PATH_BUSY_OFFSET = 14;
        constexpr   int DCTM_AC_MEM_STATUS_CH3_DDR_WRITE_PATH_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_STATUS_CH2_DDR_WRITE_PATH_BUSY = 0x2000;
        constexpr   int DCTM_AC_MEM_STATUS_CH2_DDR_WRITE_PATH_BUSY_OFFSET = 13;
        constexpr   int DCTM_AC_MEM_STATUS_CH2_DDR_WRITE_PATH_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_STATUS_CH1_DDR_WRITE_PATH_BUSY = 0x1000;
        constexpr   int DCTM_AC_MEM_STATUS_CH1_DDR_WRITE_PATH_BUSY_OFFSET = 12;
        constexpr   int DCTM_AC_MEM_STATUS_CH1_DDR_WRITE_PATH_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_STATUS_RFIFO_OV_CPU = 0x20;
        constexpr   int DCTM_AC_MEM_STATUS_RFIFO_OV_CPU_OFFSET = 5;
        constexpr   int DCTM_AC_MEM_STATUS_RFIFO_OV_CPU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_STATUS_WFIFO_OV_CPU = 0x10;
        constexpr   int DCTM_AC_MEM_STATUS_WFIFO_OV_CPU_OFFSET = 4;
        constexpr   int DCTM_AC_MEM_STATUS_WFIFO_OV_CPU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_STATUS_CH4_FIFO_OV = 0x8;
        constexpr   int DCTM_AC_MEM_STATUS_CH4_FIFO_OV_OFFSET = 3;
        constexpr   int DCTM_AC_MEM_STATUS_CH4_FIFO_OV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_STATUS_CH3_FIFO_OV = 0x4;
        constexpr   int DCTM_AC_MEM_STATUS_CH3_FIFO_OV_OFFSET = 2;
        constexpr   int DCTM_AC_MEM_STATUS_CH3_FIFO_OV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_STATUS_CH2_FIFO_OV = 0x2;
        constexpr   int DCTM_AC_MEM_STATUS_CH2_FIFO_OV_OFFSET = 1;
        constexpr   int DCTM_AC_MEM_STATUS_CH2_FIFO_OV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MEM_STATUS_CH1_FIFO_OV = 0x1;
        constexpr   int DCTM_AC_MEM_STATUS_CH1_FIFO_OV_OFFSET = 0;
        constexpr   int DCTM_AC_MEM_STATUS_CH1_FIFO_OV_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_AC_CHECKSUM_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_CHECKSUM_W1 = 0x12c;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_CHECKSUM_W1_CH_SUM_DCTM_W1 = 0xffff;
        constexpr   int DCTM_AC_CHECKSUM_W1_CH_SUM_DCTM_W1_OFFSET = 0;
        constexpr   int DCTM_AC_CHECKSUM_W1_CH_SUM_DCTM_W1_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_AC_CHECKSUM_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_CHECKSUM_W0 = 0x12d;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_CHECKSUM_W0_CH_SUM_DCTM_W0 = 0xffff;
        constexpr   int DCTM_AC_CHECKSUM_W0_CH_SUM_DCTM_W0_OFFSET = 0;
        constexpr   int DCTM_AC_CHECKSUM_W0_CH_SUM_DCTM_W0_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_ACH_START_ADDR_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_START_ADDR_W1 = 0x130;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_START_ADDR_W1_STARTING_ADDRESS1 = 0xffff;
        constexpr   int DCTM_ACH_START_ADDR_W1_STARTING_ADDRESS1_OFFSET = 0;
        constexpr   int DCTM_ACH_START_ADDR_W1_STARTING_ADDRESS1_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_ACH_START_ADDR_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_START_ADDR_W0 = 0x131;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_START_ADDR_W0_STARTING_ADDRESS0 = 0xffff;
        constexpr   int DCTM_ACH_START_ADDR_W0_STARTING_ADDRESS0_OFFSET = 0;
        constexpr   int DCTM_ACH_START_ADDR_W0_STARTING_ADDRESS0_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_ACH_CUR_ADDR_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_CUR_ADDR_W1 = 0x132;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CUR_ADDR_W1_CURRENT_ADDRESS1 = 0xffff;
        constexpr   int DCTM_ACH_CUR_ADDR_W1_CURRENT_ADDRESS1_OFFSET = 0;
        constexpr   int DCTM_ACH_CUR_ADDR_W1_CURRENT_ADDRESS1_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_ACH_CUR_ADDR_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_CUR_ADDR_W0 = 0x133;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CUR_ADDR_W0_CURRENT_ADDRESS0 = 0xffff;
        constexpr   int DCTM_ACH_CUR_ADDR_W0_CURRENT_ADDRESS0_OFFSET = 0;
        constexpr   int DCTM_ACH_CUR_ADDR_W0_CURRENT_ADDRESS0_RESET = 0x0;
        // Definitions for CS_9_rev0::DCTM_AC_BRD_TEST
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_BRD_TEST = 0x13f;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_BRD_TEST_BTEST = 0xffff;
        constexpr   int DCTM_AC_BRD_TEST_BTEST_OFFSET = 0;
        constexpr   int DCTM_AC_BRD_TEST_BTEST_RESET = 0x0;
      // End Module CS_9
      // Begin Module CS_10
        // Definitions for CS_10_rev0::DCTM_AC_CHAN_SEL
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_CHAN_SEL = 0x140;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_CHAN_SEL_WE = 0x4;
        constexpr   int DCTM_AC_CHAN_SEL_WE_OFFSET = 2;
        constexpr   int DCTM_AC_CHAN_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_CHAN_SEL_CHANNEL_INDEX = 0x3;
        constexpr   int DCTM_AC_CHAN_SEL_CHANNEL_INDEX_OFFSET = 0;
        constexpr   int DCTM_AC_CHAN_SEL_CHANNEL_INDEX_RESET = 0x0;
        // Definitions for CS_10_rev0::DCTM_AC_MISC_REG
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_MISC_REG = 0x141;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MISC_REG_F1 = 0x40;
        constexpr   int DCTM_AC_MISC_REG_F1_OFFSET = 6;
        constexpr   int DCTM_AC_MISC_REG_F1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MISC_REG_F0 = 0x8;
        constexpr   int DCTM_AC_MISC_REG_F0_OFFSET = 3;
        constexpr   int DCTM_AC_MISC_REG_F0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MISC_REG_W0 = 0x4;
        constexpr   int DCTM_AC_MISC_REG_W0_OFFSET = 2;
        constexpr   int DCTM_AC_MISC_REG_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_MISC_REG_SEL_CH = 0x1;
        constexpr   int DCTM_AC_MISC_REG_SEL_CH_OFFSET = 0;
        constexpr   int DCTM_AC_MISC_REG_SEL_CH_RESET = 0x0;
        // Definitions for CS_10_rev0::DCTM_AC_PWR_MON_SR
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_PWR_MON_SR = 0x142;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_PWR_MON_SR_WE = 0x100;
        constexpr   int DCTM_AC_PWR_MON_SR_WE_OFFSET = 8;
        constexpr   int DCTM_AC_PWR_MON_SR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_PWR_MON_SR_PWRMON_A = 0xff;
        constexpr   int DCTM_AC_PWR_MON_SR_PWRMON_A_OFFSET = 0;
        constexpr   int DCTM_AC_PWR_MON_SR_PWRMON_A_RESET = 0x0;
        // Definitions for CS_10_rev0::DCTM_AC_PWR_MON_SR_READ
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_PWR_MON_SR_READ = 0x143;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_PWR_MON_SR_READ_DATA = 0xffff;
        constexpr   int DCTM_AC_PWR_MON_SR_READ_DATA_OFFSET = 0;
        constexpr   int DCTM_AC_PWR_MON_SR_READ_DATA_RESET = 0x0;
        // Definitions for CS_10_rev0::DCTM_AC_ABUS_SR
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_ABUS_SR = 0x144;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_WE1312 = 0x4000;
        constexpr   int DCTM_AC_ABUS_SR_WE1312_OFFSET = 14;
        constexpr   int DCTM_AC_ABUS_SR_WE1312_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_NOTCH_FILTER = 0x3000;
        constexpr   int DCTM_AC_ABUS_SR_NOTCH_FILTER_OFFSET = 12;
        constexpr   int DCTM_AC_ABUS_SR_NOTCH_FILTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_WE10 = 0x800;
        constexpr   int DCTM_AC_ABUS_SR_WE10_OFFSET = 11;
        constexpr   int DCTM_AC_ABUS_SR_WE10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_ABUS3_ABUS4 = 0x400;
        constexpr   int DCTM_AC_ABUS_SR_ABUS3_ABUS4_OFFSET = 10;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_WE8 = 0x200;
        constexpr   int DCTM_AC_ABUS_SR_WE8_OFFSET = 9;
        constexpr   int DCTM_AC_ABUS_SR_WE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_ABUS1_ABUS2 = 0x100;
        constexpr   int DCTM_AC_ABUS_SR_ABUS1_ABUS2_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_WE6 = 0x80;
        constexpr   int DCTM_AC_ABUS_SR_WE6_OFFSET = 7;
        constexpr   int DCTM_AC_ABUS_SR_WE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_ABUS4 = 0x40;
        constexpr   int DCTM_AC_ABUS_SR_ABUS4_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_WE4 = 0x20;
        constexpr   int DCTM_AC_ABUS_SR_WE4_OFFSET = 5;
        constexpr   int DCTM_AC_ABUS_SR_WE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_ABUS3 = 0x10;
        constexpr   int DCTM_AC_ABUS_SR_ABUS3_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_WE2 = 0x8;
        constexpr   int DCTM_AC_ABUS_SR_WE2_OFFSET = 3;
        constexpr   int DCTM_AC_ABUS_SR_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_ABUS2 = 0x4;
        constexpr   int DCTM_AC_ABUS_SR_ABUS2_OFFSET = 2;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_WE0 = 0x2;
        constexpr   int DCTM_AC_ABUS_SR_WE0_OFFSET = 1;
        constexpr   int DCTM_AC_ABUS_SR_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_ABUS1 = 0x1;
        constexpr   int DCTM_AC_ABUS_SR_ABUS1_OFFSET = 0;
        // Definitions for CS_10_rev0::DCTM_AC_ABUS_SR_READ
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_ABUS_SR_READ = 0x145;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ABUS_SR_READ_DATA = 0xffff;
        constexpr   int DCTM_AC_ABUS_SR_READ_DATA_OFFSET = 0;
        constexpr   int DCTM_AC_ABUS_SR_READ_DATA_RESET = 0x0;
        // Definitions for CS_10_rev0::DCTM_AC_TPSEL
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_TPSEL = 0x157;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_TPSEL_WE2 = 0x8000;
        constexpr   int DCTM_AC_TPSEL_WE2_OFFSET = 15;
        constexpr   int DCTM_AC_TPSEL_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_TPSEL_AC_TP2_SEL = 0x7f00;
        constexpr   int DCTM_AC_TPSEL_AC_TP2_SEL_OFFSET = 8;
        constexpr   int DCTM_AC_TPSEL_AC_TP2_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_TPSEL_WE1 = 0x80;
        constexpr   int DCTM_AC_TPSEL_WE1_OFFSET = 7;
        constexpr   int DCTM_AC_TPSEL_WE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_TPSEL_AC_TP1_SEL = 0x7f;
        constexpr   int DCTM_AC_TPSEL_AC_TP1_SEL_OFFSET = 0;
        constexpr   int DCTM_AC_TPSEL_AC_TP1_SEL_RESET = 0x0;
        // Definitions for CS_10_rev0::DCTM_AC_DASP
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_DASP = 0x158;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_DASP_ADSP = 0x1f00;
        constexpr   int DCTM_AC_DASP_ADSP_OFFSET = 8;
        constexpr   int DCTM_AC_DASP_ADSP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_DASP_DASP = 0x1f;
        constexpr   int DCTM_AC_DASP_DASP_OFFSET = 0;
        constexpr   int DCTM_AC_DASP_DASP_RESET = 0x0;
        // Definitions for CS_10_rev0::DCTM_AC_ANY_REG
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_ANY_REG = 0x15e;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_ANY_REG_DATA = 0xffff;
        constexpr   int DCTM_AC_ANY_REG_DATA_OFFSET = 0;
        constexpr   int DCTM_AC_ANY_REG_DATA_RESET = 0x0;
        // Definitions for CS_10_rev0::DCTM_AC_TEST_REG
        constexpr  XDB::REG_ADDR_TYPE DCTM_AC_TEST_REG = 0x15f;
        constexpr   XDB::REG_MASK_TYPE DCTM_AC_TEST_REG_DATA = 0xffff;
        constexpr   int DCTM_AC_TEST_REG_DATA_OFFSET = 0;
        constexpr   int DCTM_AC_TEST_REG_DATA_RESET = 0x0;
      // End Module CS_10
      // Begin Module CS_11
        // Definitions for CS_11_rev0::DCTM_ADIV_DDS_W3
        constexpr  XDB::REG_ADDR_TYPE DCTM_ADIV_DDS_W3 = 0x160;
        constexpr   XDB::REG_MASK_TYPE DCTM_ADIV_DDS_W3_DDS_DW6348 = 0xffff;
        constexpr   int DCTM_ADIV_DDS_W3_DDS_DW6348_OFFSET = 0;
        constexpr   int DCTM_ADIV_DDS_W3_DDS_DW6348_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ADIV_DDS_W2
        constexpr  XDB::REG_ADDR_TYPE DCTM_ADIV_DDS_W2 = 0x161;
        constexpr   XDB::REG_MASK_TYPE DCTM_ADIV_DDS_W2_DDS_DW4732 = 0xffff;
        constexpr   int DCTM_ADIV_DDS_W2_DDS_DW4732_OFFSET = 0;
        constexpr   int DCTM_ADIV_DDS_W2_DDS_DW4732_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ADIV_DDS_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ADIV_DDS_W1 = 0x162;
        constexpr   XDB::REG_MASK_TYPE DCTM_ADIV_DDS_W1_DDS_DW3116 = 0xffff;
        constexpr   int DCTM_ADIV_DDS_W1_DDS_DW3116_OFFSET = 0;
        constexpr   int DCTM_ADIV_DDS_W1_DDS_DW3116_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ADIV_DDS_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ADIV_DDS_W0 = 0x163;
        constexpr   XDB::REG_MASK_TYPE DCTM_ADIV_DDS_W0_DDS_DW150 = 0xffff;
        constexpr   int DCTM_ADIV_DDS_W0_DDS_DW150_OFFSET = 0;
        constexpr   int DCTM_ADIV_DDS_W0_DDS_DW150_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ADIV_DDS_INST
        constexpr  XDB::REG_ADDR_TYPE DCTM_ADIV_DDS_INST = 0x164;
        constexpr   XDB::REG_MASK_TYPE DCTM_ADIV_DDS_INST_RWN = 0x80;
        constexpr   int DCTM_ADIV_DDS_INST_RWN_OFFSET = 7;
        constexpr   int DCTM_ADIV_DDS_INST_RWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ADIV_DDS_INST_REGADD = 0x1f;
        constexpr   int DCTM_ADIV_DDS_INST_REGADD_OFFSET = 0;
        constexpr   int DCTM_ADIV_DDS_INST_REGADD_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ADIV_DDS_STAT
        constexpr  XDB::REG_ADDR_TYPE DCTM_ADIV_DDS_STAT = 0x165;
        constexpr   XDB::REG_MASK_TYPE DCTM_ADIV_DDS_STAT_ST = 0x1;
        constexpr   int DCTM_ADIV_DDS_STAT_ST_OFFSET = 0;
        constexpr   int DCTM_ADIV_DDS_STAT_ST_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ADIV_DDS_CTRL
        constexpr  XDB::REG_ADDR_TYPE DCTM_ADIV_DDS_CTRL = 0x166;
        constexpr   XDB::REG_MASK_TYPE DCTM_ADIV_DDS_CTRL_OE = 0x8;
        constexpr   int DCTM_ADIV_DDS_CTRL_OE_OFFSET = 3;
        constexpr   int DCTM_ADIV_DDS_CTRL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ADIV_DDS_CTRL_P20 = 0x7;
        constexpr   int DCTM_ADIV_DDS_CTRL_P20_OFFSET = 0;
        constexpr   int DCTM_ADIV_DDS_CTRL_P20_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ADIV_DDS_IORST
        constexpr  XDB::REG_ADDR_TYPE DCTM_ADIV_DDS_IORST = 0x167;
        constexpr   XDB::REG_MASK_TYPE DCTM_ADIV_DDS_IORST_RS = 0x1;
        constexpr   int DCTM_ADIV_DDS_IORST_RS_OFFSET = 0;
        constexpr   int DCTM_ADIV_DDS_IORST_RS_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ADIV_DDS_IOUPD
        constexpr  XDB::REG_ADDR_TYPE DCTM_ADIV_DDS_IOUPD = 0x168;
        constexpr   XDB::REG_MASK_TYPE DCTM_ADIV_DDS_IOUPD_RS = 0x1;
        constexpr   int DCTM_ADIV_DDS_IOUPD_RS_OFFSET = 0;
        constexpr   int DCTM_ADIV_DDS_IOUPD_RS_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ASRC_DDS_W3
        constexpr  XDB::REG_ADDR_TYPE DCTM_ASRC_DDS_W3 = 0x169;
        constexpr   XDB::REG_MASK_TYPE DCTM_ASRC_DDS_W3_DDS_DW6348 = 0xffff;
        constexpr   int DCTM_ASRC_DDS_W3_DDS_DW6348_OFFSET = 0;
        constexpr   int DCTM_ASRC_DDS_W3_DDS_DW6348_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ASRC_DDS_W2
        constexpr  XDB::REG_ADDR_TYPE DCTM_ASRC_DDS_W2 = 0x16a;
        constexpr   XDB::REG_MASK_TYPE DCTM_ASRC_DDS_W2_DDS_DW4732 = 0xffff;
        constexpr   int DCTM_ASRC_DDS_W2_DDS_DW4732_OFFSET = 0;
        constexpr   int DCTM_ASRC_DDS_W2_DDS_DW4732_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ASRC_DDS_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ASRC_DDS_W1 = 0x16b;
        constexpr   XDB::REG_MASK_TYPE DCTM_ASRC_DDS_W1_DDS_DW3116 = 0xffff;
        constexpr   int DCTM_ASRC_DDS_W1_DDS_DW3116_OFFSET = 0;
        constexpr   int DCTM_ASRC_DDS_W1_DDS_DW3116_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ASRC_DDS_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ASRC_DDS_W0 = 0x16c;
        constexpr   XDB::REG_MASK_TYPE DCTM_ASRC_DDS_W0_DDS_DW150 = 0xffff;
        constexpr   int DCTM_ASRC_DDS_W0_DDS_DW150_OFFSET = 0;
        constexpr   int DCTM_ASRC_DDS_W0_DDS_DW150_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ASRC_DDS_INST
        constexpr  XDB::REG_ADDR_TYPE DCTM_ASRC_DDS_INST = 0x16d;
        constexpr   XDB::REG_MASK_TYPE DCTM_ASRC_DDS_INST_RWN = 0x80;
        constexpr   int DCTM_ASRC_DDS_INST_RWN_OFFSET = 7;
        constexpr   int DCTM_ASRC_DDS_INST_RWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ASRC_DDS_INST_REGADD = 0x1f;
        constexpr   int DCTM_ASRC_DDS_INST_REGADD_OFFSET = 0;
        constexpr   int DCTM_ASRC_DDS_INST_REGADD_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ASRC_DDS_STAT
        constexpr  XDB::REG_ADDR_TYPE DCTM_ASRC_DDS_STAT = 0x16e;
        constexpr   XDB::REG_MASK_TYPE DCTM_ASRC_DDS_STAT_ST = 0x1;
        constexpr   int DCTM_ASRC_DDS_STAT_ST_OFFSET = 0;
        constexpr   int DCTM_ASRC_DDS_STAT_ST_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ASRC_DDS_CTRL
        constexpr  XDB::REG_ADDR_TYPE DCTM_ASRC_DDS_CTRL = 0x16f;
        constexpr   XDB::REG_MASK_TYPE DCTM_ASRC_DDS_CTRL_OE = 0x8;
        constexpr   int DCTM_ASRC_DDS_CTRL_OE_OFFSET = 3;
        constexpr   int DCTM_ASRC_DDS_CTRL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ASRC_DDS_CTRL_P20 = 0x7;
        constexpr   int DCTM_ASRC_DDS_CTRL_P20_OFFSET = 0;
        constexpr   int DCTM_ASRC_DDS_CTRL_P20_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_ASRC_DDS_IORST
        constexpr  XDB::REG_ADDR_TYPE DCTM_ASRC_DDS_IORST = 0x170;
        constexpr   XDB::REG_MASK_TYPE DCTM_ASRC_DDS_IORST_RS = 0x1;
        constexpr   int DCTM_ASRC_DDS_IORST_RS_OFFSET = 0;
        constexpr   int DCTM_ASRC_DDS_IORST_RS_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_AMTR_DDS_W3
        constexpr  XDB::REG_ADDR_TYPE DCTM_AMTR_DDS_W3 = 0x172;
        constexpr   XDB::REG_MASK_TYPE DCTM_AMTR_DDS_W3_DDS_DW6348 = 0xffff;
        constexpr   int DCTM_AMTR_DDS_W3_DDS_DW6348_OFFSET = 0;
        constexpr   int DCTM_AMTR_DDS_W3_DDS_DW6348_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_AMTR_DDS_W2
        constexpr  XDB::REG_ADDR_TYPE DCTM_AMTR_DDS_W2 = 0x173;
        constexpr   XDB::REG_MASK_TYPE DCTM_AMTR_DDS_W2_DDS_DW4732 = 0xffff;
        constexpr   int DCTM_AMTR_DDS_W2_DDS_DW4732_OFFSET = 0;
        constexpr   int DCTM_AMTR_DDS_W2_DDS_DW4732_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_AMTR_DDS_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_AMTR_DDS_W1 = 0x174;
        constexpr   XDB::REG_MASK_TYPE DCTM_AMTR_DDS_W1_DDS_DW3116 = 0xffff;
        constexpr   int DCTM_AMTR_DDS_W1_DDS_DW3116_OFFSET = 0;
        constexpr   int DCTM_AMTR_DDS_W1_DDS_DW3116_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_AMTR_DDS_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_AMTR_DDS_W0 = 0x175;
        constexpr   XDB::REG_MASK_TYPE DCTM_AMTR_DDS_W0_DDS_DW150 = 0xffff;
        constexpr   int DCTM_AMTR_DDS_W0_DDS_DW150_OFFSET = 0;
        constexpr   int DCTM_AMTR_DDS_W0_DDS_DW150_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_AMTR_DDS_INST
        constexpr  XDB::REG_ADDR_TYPE DCTM_AMTR_DDS_INST = 0x176;
        constexpr   XDB::REG_MASK_TYPE DCTM_AMTR_DDS_INST_RWN = 0x80;
        constexpr   int DCTM_AMTR_DDS_INST_RWN_OFFSET = 7;
        constexpr   int DCTM_AMTR_DDS_INST_RWN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AMTR_DDS_INST_REGADD = 0x1f;
        constexpr   int DCTM_AMTR_DDS_INST_REGADD_OFFSET = 0;
        constexpr   int DCTM_AMTR_DDS_INST_REGADD_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_AMTR_DDS_STAT
        constexpr  XDB::REG_ADDR_TYPE DCTM_AMTR_DDS_STAT = 0x177;
        constexpr   XDB::REG_MASK_TYPE DCTM_AMTR_DDS_STAT_ST = 0x1;
        constexpr   int DCTM_AMTR_DDS_STAT_ST_OFFSET = 0;
        constexpr   int DCTM_AMTR_DDS_STAT_ST_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_AMTR_DDS_CTRL
        constexpr  XDB::REG_ADDR_TYPE DCTM_AMTR_DDS_CTRL = 0x178;
        constexpr   XDB::REG_MASK_TYPE DCTM_AMTR_DDS_CTRL_OE = 0x8;
        constexpr   int DCTM_AMTR_DDS_CTRL_OE_OFFSET = 3;
        constexpr   int DCTM_AMTR_DDS_CTRL_OE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_AMTR_DDS_CTRL_P20 = 0x7;
        constexpr   int DCTM_AMTR_DDS_CTRL_P20_OFFSET = 0;
        constexpr   int DCTM_AMTR_DDS_CTRL_P20_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_AMTR_DDS_IORST
        constexpr  XDB::REG_ADDR_TYPE DCTM_AMTR_DDS_IORST = 0x179;
        constexpr   XDB::REG_MASK_TYPE DCTM_AMTR_DDS_IORST_RS = 0x1;
        constexpr   int DCTM_AMTR_DDS_IORST_RS_OFFSET = 0;
        constexpr   int DCTM_AMTR_DDS_IORST_RS_RESET = 0x0;
        // Definitions for CS_11_rev0::DCTM_AMTR_DDS_IOUPD
        constexpr  XDB::REG_ADDR_TYPE DCTM_AMTR_DDS_IOUPD = 0x17a;
        constexpr   XDB::REG_MASK_TYPE DCTM_AMTR_DDS_IOUPD_RS = 0x1;
        constexpr   int DCTM_AMTR_DDS_IOUPD_RS_OFFSET = 0;
        constexpr   int DCTM_AMTR_DDS_IOUPD_RS_RESET = 0x0;
      // End Module CS_11
      // Begin Module CS_12
        // Definitions for CS_12_rev0::DCTM_ACH_CSR
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_CSR = 0x180;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_SR_SELF_TEST_FAIL = 0x8000;
        constexpr   int DCTM_ACH_CSR_SR_SELF_TEST_FAIL_OFFSET = 15;
        constexpr   int DCTM_ACH_CSR_SR_SELF_TEST_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_MO = 0x2000;
        constexpr   int DCTM_ACH_CSR_MO_OFFSET = 13;
        constexpr   int DCTM_ACH_CSR_MO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_MU = 0x1000;
        constexpr   int DCTM_ACH_CSR_MU_OFFSET = 12;
        constexpr   int DCTM_ACH_CSR_MU_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_WE2 = 0x800;
        constexpr   int DCTM_ACH_CSR_WE2_OFFSET = 11;
        constexpr   int DCTM_ACH_CSR_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_SF = 0x400;
        constexpr   int DCTM_ACH_CSR_SF_OFFSET = 10;
        constexpr   int DCTM_ACH_CSR_SF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_WE1 = 0x200;
        constexpr   int DCTM_ACH_CSR_WE1_OFFSET = 9;
        constexpr   int DCTM_ACH_CSR_WE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_SO = 0x100;
        constexpr   int DCTM_ACH_CSR_SO_OFFSET = 8;
        constexpr   int DCTM_ACH_CSR_SO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_WE = 0x80;
        constexpr   int DCTM_ACH_CSR_WE_OFFSET = 7;
        constexpr   int DCTM_ACH_CSR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_CLKSEL_ADC = 0x40;
        constexpr   int DCTM_ACH_CSR_CLKSEL_ADC_OFFSET = 6;
        constexpr   int DCTM_ACH_CSR_CLKSEL_ADC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_WE3 = 0x20;
        constexpr   int DCTM_ACH_CSR_WE3_OFFSET = 5;
        constexpr   int DCTM_ACH_CSR_WE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_MB = 0x10;
        constexpr   int DCTM_ACH_CSR_MB_OFFSET = 4;
        constexpr   int DCTM_ACH_CSR_MB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_LB = 0x8;
        constexpr   int DCTM_ACH_CSR_LB_OFFSET = 3;
        constexpr   int DCTM_ACH_CSR_LB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_FH = 0x4;
        constexpr   int DCTM_ACH_CSR_FH_OFFSET = 2;
        constexpr   int DCTM_ACH_CSR_FH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_WE0 = 0x2;
        constexpr   int DCTM_ACH_CSR_WE0_OFFSET = 1;
        constexpr   int DCTM_ACH_CSR_WE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CSR_RO = 0x1;
        constexpr   int DCTM_ACH_CSR_RO_OFFSET = 0;
        constexpr   int DCTM_ACH_CSR_RO_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_INTRVL_W2
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_INTRVL_W2 = 0x181;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_INTRVL_W2_INTPHASE = 0x3;
        constexpr   int DCTM_ACH_INTRVL_W2_INTPHASE_OFFSET = 0;
        constexpr   int DCTM_ACH_INTRVL_W2_INTPHASE_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_INTRVL_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_INTRVL_W1 = 0x182;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_INTRVL_W1_INTERVALVALUE_H = 0xffff;
        constexpr   int DCTM_ACH_INTRVL_W1_INTERVALVALUE_H_OFFSET = 0;
        constexpr   int DCTM_ACH_INTRVL_W1_INTERVALVALUE_H_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_INTRVL_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_INTRVL_W0 = 0x183;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_INTRVL_W0_INTERVALVALUE_L = 0xffff;
        constexpr   int DCTM_ACH_INTRVL_W0_INTERVALVALUE_L_OFFSET = 0;
        constexpr   int DCTM_ACH_INTRVL_W0_INTERVALVALUE_L_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_DAC_CM_V
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_DAC_CM_V = 0x18a;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_DAC_CM_V_CM_OFFSET = 0xffff;
        constexpr   int DCTM_ACH_DAC_CM_V_CM_OFFSET_OFFSET = 0;
        constexpr   int DCTM_ACH_DAC_CM_V_CM_OFFSET_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_DAC_CM_CAL_V
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_DAC_CM_CAL_V = 0x18b;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_DAC_CM_CAL_V_DAC_7811_OPCODE = 0xf000;
        constexpr   int DCTM_ACH_DAC_CM_CAL_V_DAC_7811_OPCODE_OFFSET = 12;
        constexpr   int DCTM_ACH_DAC_CM_CAL_V_DAC_7811_OPCODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_DAC_CM_CAL_V_DATA = 0xfff;
        constexpr   int DCTM_ACH_DAC_CM_CAL_V_DATA_OFFSET = 0;
        constexpr   int DCTM_ACH_DAC_CM_CAL_V_DATA_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_CNTL
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_CNTL = 0x18d;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_CNTL_F4 = 0x800;
        constexpr   int DCTM_ACH_WAVE_CNTL_F4_OFFSET = 11;
        constexpr   int DCTM_ACH_WAVE_CNTL_F4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_CNTL_F3 = 0x400;
        constexpr   int DCTM_ACH_WAVE_CNTL_F3_OFFSET = 10;
        constexpr   int DCTM_ACH_WAVE_CNTL_F3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_CNTL_F2 = 0x200;
        constexpr   int DCTM_ACH_WAVE_CNTL_F2_OFFSET = 9;
        constexpr   int DCTM_ACH_WAVE_CNTL_F2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_CNTL_F1 = 0x100;
        constexpr   int DCTM_ACH_WAVE_CNTL_F1_OFFSET = 8;
        constexpr   int DCTM_ACH_WAVE_CNTL_F1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_CNTL_F0 = 0x80;
        constexpr   int DCTM_ACH_WAVE_CNTL_F0_OFFSET = 7;
        constexpr   int DCTM_ACH_WAVE_CNTL_F0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_CNTL_W1 = 0x40;
        constexpr   int DCTM_ACH_WAVE_CNTL_W1_OFFSET = 6;
        constexpr   int DCTM_ACH_WAVE_CNTL_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_CNTL_CG_MODE = 0x30;
        constexpr   int DCTM_ACH_WAVE_CNTL_CG_MODE_OFFSET = 4;
        constexpr   int DCTM_ACH_WAVE_CNTL_CG_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_CNTL_W0 = 0x8;
        constexpr   int DCTM_ACH_WAVE_CNTL_W0_OFFSET = 3;
        constexpr   int DCTM_ACH_WAVE_CNTL_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_CNTL_CG_SYNC_SEL = 0x7;
        constexpr   int DCTM_ACH_WAVE_CNTL_CG_SYNC_SEL_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_CNTL_CG_SYNC_SEL_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_INTVL_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_INTVL_W1 = 0x18e;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_INTVL_W1_WAVE_INTVL_H = 0xffff;
        constexpr   int DCTM_ACH_WAVE_INTVL_W1_WAVE_INTVL_H_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_INTVL_W1_WAVE_INTVL_H_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_INTVL_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_INTVL_W0 = 0x18f;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_INTVL_W0_WAVE_INTVL_L = 0xffff;
        constexpr   int DCTM_ACH_WAVE_INTVL_W0_WAVE_INTVL_L_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_INTVL_W0_WAVE_INTVL_L_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_DC_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_DC_W1 = 0x190;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_DC_W1_WAVE_DC_W1 = 0xffff;
        constexpr   int DCTM_ACH_WAVE_DC_W1_WAVE_DC_W1_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_DC_W1_WAVE_DC_W1_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_DC_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_DC_W0 = 0x191;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_DC_W0_WAVE_DC_W0 = 0xff80;
        constexpr   int DCTM_ACH_WAVE_DC_W0_WAVE_DC_W0_OFFSET = 7;
        constexpr   int DCTM_ACH_WAVE_DC_W0_WAVE_DC_W0_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_SINE_INDEX
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_SINE_INDEX = 0x193;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SINE_INDEX_WE = 0x10;
        constexpr   int DCTM_ACH_WAVE_SINE_INDEX_WE_OFFSET = 4;
        constexpr   int DCTM_ACH_WAVE_SINE_INDEX_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SINE_INDEX_SINE_INDEX = 0xf;
        constexpr   int DCTM_ACH_WAVE_SINE_INDEX_SINE_INDEX_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_SINE_INDEX_SINE_INDEX_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_STEP_W2
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_STEP_W2 = 0x194;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_STEP_W2_WAVE_STEP_W2 = 0xffff;
        constexpr   int DCTM_ACH_WAVE_STEP_W2_WAVE_STEP_W2_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_STEP_W2_WAVE_STEP_W2_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_STEP_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_STEP_W1 = 0x195;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_STEP_W1_WAVE_STEP_W1 = 0xffff;
        constexpr   int DCTM_ACH_WAVE_STEP_W1_WAVE_STEP_W1_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_STEP_W1_WAVE_STEP_W1_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_STEP_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_STEP_W0 = 0x196;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_STEP_W0_WAVE_STEP_W0 = 0xffff;
        constexpr   int DCTM_ACH_WAVE_STEP_W0_WAVE_STEP_W0_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_STEP_W0_WAVE_STEP_W0_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_PHASE_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_PHASE_W1 = 0x198;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_PHASE_W1_WAVE_PHASE_W1 = 0xffff;
        constexpr   int DCTM_ACH_WAVE_PHASE_W1_WAVE_PHASE_W1_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_PHASE_W1_WAVE_PHASE_W1_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_PHASE_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_PHASE_W0 = 0x199;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_PHASE_W0_WAVE_PHASE_W0 = 0xffff;
        constexpr   int DCTM_ACH_WAVE_PHASE_W0_WAVE_PHASE_W0_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_PHASE_W0_WAVE_PHASE_W0_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_SCALE_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_SCALE_W1 = 0x19a;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SCALE_W1_WAVE_SCALE_W1 = 0xffff;
        constexpr   int DCTM_ACH_WAVE_SCALE_W1_WAVE_SCALE_W1_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_SCALE_W1_WAVE_SCALE_W1_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_SCALE_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_SCALE_W0 = 0x19b;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SCALE_W0_WAVE_SCALE_W0 = 0xff80;
        constexpr   int DCTM_ACH_WAVE_SCALE_W0_WAVE_SCALE_W0_OFFSET = 7;
        constexpr   int DCTM_ACH_WAVE_SCALE_W0_WAVE_SCALE_W0_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_SRCSEL_A
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_SRCSEL_A = 0x19c;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_W7 = 0x8000;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W7_OFFSET = 15;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_O9 = 0x4000;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O9_OFFSET = 14;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_W6 = 0x2000;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W6_OFFSET = 13;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_O8 = 0x1000;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O8_OFFSET = 12;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_O7 = 0x800;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O7_OFFSET = 11;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_O6 = 0x400;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O6_OFFSET = 10;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_W5 = 0x200;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W5_OFFSET = 9;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_O5 = 0x100;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O5_OFFSET = 8;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_W4 = 0x80;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W4_OFFSET = 7;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_O4 = 0x40;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O4_OFFSET = 6;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_W3 = 0x20;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W3_OFFSET = 5;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_O3 = 0x10;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O3_OFFSET = 4;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_W2 = 0x8;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W2_OFFSET = 3;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_O2 = 0x4;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O2_OFFSET = 2;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_W1 = 0x2;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W1_OFFSET = 1;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_A_O1 = 0x1;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O1_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_A_O1_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_ACH_WAVE_SRCSEL_B
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_WAVE_SRCSEL_B = 0x19d;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_B_OA = 0x400;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_OA_OFFSET = 10;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_OA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_B_O9 = 0x200;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O9_OFFSET = 9;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_B_O8 = 0x100;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O8_OFFSET = 8;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_B_O7 = 0x80;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O7_OFFSET = 7;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_B_O6 = 0x40;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O6_OFFSET = 6;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_B_O5 = 0x20;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O5_OFFSET = 5;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_B_O4 = 0x10;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O4_OFFSET = 4;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_B_O3 = 0x8;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O3_OFFSET = 3;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_B_O2 = 0x4;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O2_OFFSET = 2;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_B_O1 = 0x2;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O1_OFFSET = 1;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_WAVE_SRCSEL_B_O0 = 0x1;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O0_OFFSET = 0;
        constexpr   int DCTM_ACH_WAVE_SRCSEL_B_O0_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_IDLE_VAL_A
        constexpr  XDB::REG_ADDR_TYPE DCTM_IDLE_VAL_A = 0x19e;
        constexpr   XDB::REG_MASK_TYPE DCTM_IDLE_VAL_A_WE3 = 0x8000;
        constexpr   int DCTM_IDLE_VAL_A_WE3_OFFSET = 15;
        constexpr   int DCTM_IDLE_VAL_A_WE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_IDLE_VAL_A_WV = 0x4000;
        constexpr   int DCTM_IDLE_VAL_A_WV_OFFSET = 14;
        constexpr   int DCTM_IDLE_VAL_A_WV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_IDLE_VAL_A_WE2 = 0x2000;
        constexpr   int DCTM_IDLE_VAL_A_WE2_OFFSET = 13;
        constexpr   int DCTM_IDLE_VAL_A_WE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_IDLE_VAL_A_ST = 0x1000;
        constexpr   int DCTM_IDLE_VAL_A_ST_OFFSET = 12;
        constexpr   int DCTM_IDLE_VAL_A_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_IDLE_VAL_A_WE1 = 0x100;
        constexpr   int DCTM_IDLE_VAL_A_WE1_OFFSET = 8;
        constexpr   int DCTM_IDLE_VAL_A_WE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_IDLE_VAL_A_IDLE_VAL = 0xff;
        constexpr   int DCTM_IDLE_VAL_A_IDLE_VAL_OFFSET = 0;
        constexpr   int DCTM_IDLE_VAL_A_IDLE_VAL_RESET = 0x0;
        // Definitions for CS_12_rev0::DCTM_IDLE_VAL_B
        constexpr  XDB::REG_ADDR_TYPE DCTM_IDLE_VAL_B = 0x19f;
        constexpr   XDB::REG_MASK_TYPE DCTM_IDLE_VAL_B_IDLE_VAL = 0xffff;
        constexpr   int DCTM_IDLE_VAL_B_IDLE_VAL_OFFSET = 0;
        constexpr   int DCTM_IDLE_VAL_B_IDLE_VAL_RESET = 0x0;
      // End Module CS_12
      // Begin Module CS_14
        // Definitions for CS_14_rev0::DCTM_ACH_SRC_SR_CHAN_REG0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_SRC_SR_CHAN_REG0 = 0x1c6;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_W8 = 0x8000;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W8_OFFSET = 15;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_O8 = 0x4000;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O8_OFFSET = 14;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_W7 = 0x2000;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W7_OFFSET = 13;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_O7 = 0x1000;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O7_OFFSET = 12;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_W6 = 0x800;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W6_OFFSET = 11;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_O6 = 0x400;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O6_OFFSET = 10;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_W5 = 0x200;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W5_OFFSET = 9;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_O5 = 0x100;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O5_OFFSET = 8;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_W4 = 0x80;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W4_OFFSET = 7;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_O4 = 0x40;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O4_OFFSET = 6;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_W3 = 0x20;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W3_OFFSET = 5;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_O3 = 0x10;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O3_OFFSET = 4;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_W2 = 0x8;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W2_OFFSET = 3;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_O2 = 0x4;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O2_OFFSET = 2;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_W1 = 0x2;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W1_OFFSET = 1;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG0_O1 = 0x1;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O1_OFFSET = 0;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG0_O1_RESET = 0x0;
        // Definitions for CS_14_rev0::DCTM_ACH_SRC_SR_CHAN_REG1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_SRC_SR_CHAN_REG1 = 0x1c7;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_W8 = 0x4000;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W8_OFFSET = 14;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_GMUX_A = 0x3000;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_GMUX_A_OFFSET = 12;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_GMUX_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_W6 = 0x800;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W6_OFFSET = 11;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_O6 = 0x400;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O6_OFFSET = 10;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_W5 = 0x200;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W5_OFFSET = 9;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_O5 = 0x100;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O5_OFFSET = 8;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_W4 = 0x80;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W4_OFFSET = 7;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_O4 = 0x40;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O4_OFFSET = 6;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_W3 = 0x20;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W3_OFFSET = 5;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_O3 = 0x10;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O3_OFFSET = 4;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_W2 = 0x8;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W2_OFFSET = 3;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_O2 = 0x4;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O2_OFFSET = 2;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_W1 = 0x2;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W1_OFFSET = 1;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SRC_SR_CHAN_REG1_O1 = 0x1;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O1_OFFSET = 0;
        constexpr   int DCTM_ACH_SRC_SR_CHAN_REG1_O1_RESET = 0x0;
        // Definitions for CS_14_rev0::DCTM_ACH_MTR_SR_CHAN_REG0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_MTR_SR_CHAN_REG0 = 0x1c9;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_W8 = 0x8000;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W8_OFFSET = 15;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_O8 = 0x4000;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O8_OFFSET = 14;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O8_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_W7 = 0x2000;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W7_OFFSET = 13;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_O7 = 0x1000;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O7_OFFSET = 12;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O7_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_W6 = 0x800;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W6_OFFSET = 11;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_O6 = 0x400;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O6_OFFSET = 10;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O6_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_W5 = 0x200;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W5_OFFSET = 9;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_O5 = 0x100;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O5_OFFSET = 8;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O5_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_W4 = 0x80;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W4_OFFSET = 7;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_O4 = 0x40;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O4_OFFSET = 6;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_W3 = 0x20;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W3_OFFSET = 5;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_O3 = 0x10;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O3_OFFSET = 4;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_W2 = 0x8;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W2_OFFSET = 3;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_O2 = 0x4;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O2_OFFSET = 2;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_W1 = 0x2;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W1_OFFSET = 1;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG0_O1 = 0x1;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O1_OFFSET = 0;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG0_O1_RESET = 0x0;
        // Definitions for CS_14_rev0::DCTM_ACH_MTR_SR_CHAN_REG1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_MTR_SR_CHAN_REG1 = 0x1ca;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_W8 = 0x8000;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W8_OFFSET = 15;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_O8 = 0x4000;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O8_OFFSET = 14;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_W7 = 0x2000;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W7_OFFSET = 13;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_O7 = 0x1000;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O7_OFFSET = 12;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_W6 = 0x800;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W6_OFFSET = 11;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_O6 = 0x400;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O6_OFFSET = 10;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_W5 = 0x200;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W5_OFFSET = 9;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_O5 = 0x100;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O5_OFFSET = 8;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_W4 = 0x80;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W4_OFFSET = 7;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_O4 = 0x40;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O4_OFFSET = 6;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_W3 = 0x20;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W3_OFFSET = 5;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_O3 = 0x10;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O3_OFFSET = 4;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O3_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_W2 = 0x8;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W2_OFFSET = 3;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_O2 = 0x4;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O2_OFFSET = 2;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_W1 = 0x2;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W1_OFFSET = 1;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MTR_SR_CHAN_REG1_O1 = 0x1;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O1_OFFSET = 0;
        constexpr   int DCTM_ACH_MTR_SR_CHAN_REG1_O1_RESET = 0x1;
        // Definitions for CS_14_rev0::DCTM_ACH_SR_READ_0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_SR_READ_0 = 0x1d0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SR_READ_0_RSR13 = 0xff00;
        constexpr   int DCTM_ACH_SR_READ_0_RSR13_OFFSET = 8;
        constexpr   int DCTM_ACH_SR_READ_0_RSR13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SR_READ_0_RSR02 = 0xff;
        constexpr   int DCTM_ACH_SR_READ_0_RSR02_OFFSET = 0;
        constexpr   int DCTM_ACH_SR_READ_0_RSR02_RESET = 0x0;
        // Definitions for CS_14_rev0::DCTM_ACH_SR_READ_1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_SR_READ_1 = 0x1d1;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SR_READ_1_RSR13 = 0xff00;
        constexpr   int DCTM_ACH_SR_READ_1_RSR13_OFFSET = 8;
        constexpr   int DCTM_ACH_SR_READ_1_RSR13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_SR_READ_1_RSR02 = 0xff;
        constexpr   int DCTM_ACH_SR_READ_1_RSR02_OFFSET = 0;
        constexpr   int DCTM_ACH_SR_READ_1_RSR02_RESET = 0x0;
      // End Module CS_14
      // Begin Module CS_15
        // Definitions for CS_15_rev0::DCTM_ACH_MEAS_TRIG
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_MEAS_TRIG = 0x1e1;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MEAS_TRIG_MB = 0x8000;
        constexpr   int DCTM_ACH_MEAS_TRIG_MB_OFFSET = 15;
        constexpr   int DCTM_ACH_MEAS_TRIG_MB_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MEAS_TRIG_W3 = 0x4000;
        constexpr   int DCTM_ACH_MEAS_TRIG_W3_OFFSET = 14;
        constexpr   int DCTM_ACH_MEAS_TRIG_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MEAS_TRIG_TRG_MODE = 0x3000;
        constexpr   int DCTM_ACH_MEAS_TRIG_TRG_MODE_OFFSET = 12;
        constexpr   int DCTM_ACH_MEAS_TRIG_TRG_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MEAS_TRIG_W2 = 0x800;
        constexpr   int DCTM_ACH_MEAS_TRIG_W2_OFFSET = 11;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MEAS_TRIG_TRG_SYNC_SEL = 0x700;
        constexpr   int DCTM_ACH_MEAS_TRIG_TRG_SYNC_SEL_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MEAS_TRIG_W0 = 0x20;
        constexpr   int DCTM_ACH_MEAS_TRIG_W0_OFFSET = 5;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MEAS_TRIG_IDLE_CNT = 0x1f;
        constexpr   int DCTM_ACH_MEAS_TRIG_IDLE_CNT_OFFSET = 0;
        // Definitions for CS_15_rev0::DCTM_ACH_CAP_DELAY_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_CAP_DELAY_W1 = 0x1e4;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CAP_DELAY_W1_CAP_DELAY_W1 = 0xffff;
        constexpr   int DCTM_ACH_CAP_DELAY_W1_CAP_DELAY_W1_OFFSET = 0;
        constexpr   int DCTM_ACH_CAP_DELAY_W1_CAP_DELAY_W1_RESET = 0x0;
        // Definitions for CS_15_rev0::DCTM_ACH_CAP_DELAY_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_CAP_DELAY_W0 = 0x1e5;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CAP_DELAY_W0_CAP_DELAY_W1 = 0xffff;
        constexpr   int DCTM_ACH_CAP_DELAY_W0_CAP_DELAY_W1_OFFSET = 0;
        constexpr   int DCTM_ACH_CAP_DELAY_W0_CAP_DELAY_W1_RESET = 0x0;
        // Definitions for CS_15_rev0::DCTM_ACH_CAP_LENGTH_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_CAP_LENGTH_W1 = 0x1e6;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CAP_LENGTH_W1_CAP_LENGTH_W1 = 0xffff;
        constexpr   int DCTM_ACH_CAP_LENGTH_W1_CAP_LENGTH_W1_OFFSET = 0;
        constexpr   int DCTM_ACH_CAP_LENGTH_W1_CAP_LENGTH_W1_RESET = 0x0;
        // Definitions for CS_15_rev0::DCTM_ACH_CAP_LENGTH_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_CAP_LENGTH_W0 = 0x1e7;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CAP_LENGTH_W0_CAP_LENGTH_W0 = 0xffff;
        constexpr   int DCTM_ACH_CAP_LENGTH_W0_CAP_LENGTH_W0_OFFSET = 0;
        constexpr   int DCTM_ACH_CAP_LENGTH_W0_CAP_LENGTH_W0_RESET = 0x0;
        // Definitions for CS_15_rev0::DCTM_ACH_UTP_LENGTH_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_UTP_LENGTH_W1 = 0x1e8;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_UTP_LENGTH_W1_UTP_LENGTH_W1 = 0xffff;
        constexpr   int DCTM_ACH_UTP_LENGTH_W1_UTP_LENGTH_W1_OFFSET = 0;
        constexpr   int DCTM_ACH_UTP_LENGTH_W1_UTP_LENGTH_W1_RESET = 0x0;
        // Definitions for CS_15_rev0::DCTM_ACH_UTP_LENGTH_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_UTP_LENGTH_W0 = 0x1e9;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_UTP_LENGTH_W0_UTP_LENGTH_W0 = 0xffff;
        constexpr   int DCTM_ACH_UTP_LENGTH_W0_UTP_LENGTH_W0_OFFSET = 0;
        constexpr   int DCTM_ACH_UTP_LENGTH_W0_UTP_LENGTH_W0_RESET = 0x0;
        // Definitions for CS_15_rev0::DCTM_ACH_UTP_AVG
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_UTP_AVG = 0x1eb;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_UTP_AVG_UTP_AVG = 0xffff;
        constexpr   int DCTM_ACH_UTP_AVG_UTP_AVG_OFFSET = 0;
        constexpr   int DCTM_ACH_UTP_AVG_UTP_AVG_RESET = 0x0;
        // Definitions for CS_15_rev0::DCTM_ACH_CAP_COUNT_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_CAP_COUNT_W1 = 0x1ec;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CAP_COUNT_W1_CAP_COUNT = 0xffff;
        constexpr   int DCTM_ACH_CAP_COUNT_W1_CAP_COUNT_OFFSET = 0;
        constexpr   int DCTM_ACH_CAP_COUNT_W1_CAP_COUNT_RESET = 0x0;
        // Definitions for CS_15_rev0::DCTM_ACH_CAP_COUNT_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_CAP_COUNT_W0 = 0x1ed;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_CAP_COUNT_W0_CAP_COUNT = 0xffff;
        constexpr   int DCTM_ACH_CAP_COUNT_W0_CAP_COUNT_OFFSET = 0;
        constexpr   int DCTM_ACH_CAP_COUNT_W0_CAP_COUNT_RESET = 0x0;
        // Definitions for CS_15_rev0::DCTM_ACH_MEAS_DATA_W1
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_MEAS_DATA_W1 = 0x1ee;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MEAS_DATA_W1_MEAS_DATA_W1 = 0xffff;
        constexpr   int DCTM_ACH_MEAS_DATA_W1_MEAS_DATA_W1_OFFSET = 0;
        constexpr   int DCTM_ACH_MEAS_DATA_W1_MEAS_DATA_W1_RESET = 0x0;
        // Definitions for CS_15_rev0::DCTM_ACH_MEAS_DATA_W0
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_MEAS_DATA_W0 = 0x1ef;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_MEAS_DATA_W0_MEAS_DATA_W0 = 0xffff;
        constexpr   int DCTM_ACH_MEAS_DATA_W0_MEAS_DATA_W0_OFFSET = 0;
        constexpr   int DCTM_ACH_MEAS_DATA_W0_MEAS_DATA_W0_RESET = 0x0;
        // Definitions for CS_15_rev0::DCTM_ACH_TEST_REG
        constexpr  XDB::REG_ADDR_TYPE DCTM_ACH_TEST_REG = 0x1ff;
        constexpr   XDB::REG_MASK_TYPE DCTM_ACH_TEST_REG_DATA = 0xffff;
        constexpr   int DCTM_ACH_TEST_REG_DATA_OFFSET = 0;
        constexpr   int DCTM_ACH_TEST_REG_DATA_RESET = 0x0;
        // End Module CS_15
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("AUDIO");
            // Module CS_8
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_BDEEPROM", DCTM_AC_BDEEPROM, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_BDID", DCTM_AC_BDID, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_BRD_CSR", DCTM_AC_BRD_CSR, 0, 0xc01c),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_AC_BRD_CSR_WE9), static_cast<unsigned int>(DCTM_AC_BRD_CSR_WE9),
                           "W", static_cast<unsigned int>(DCTM_AC_BRD_CSR_W0), static_cast<unsigned int>(DCTM_AC_BRD_CSR_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_BD_BCNT_H", DCTM_BD_BCNT_H, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_BD_BCNT_L", DCTM_BD_BCNT_L, 0, 0xffff));
            // Module CS_9
            myRegs.add(new XDB::RegisterInfo("DCTM_ACB_RD_CNT_W0", DCTM_ACB_RD_CNT_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACB_RD_CNT_W1", DCTM_ACB_RD_CNT_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACB_WR_CNT_W0", DCTM_ACB_WR_CNT_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACB_WR_CNT_W1", DCTM_ACB_WR_CNT_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_CUR_ADDR_W0", DCTM_ACH_CUR_ADDR_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_CUR_ADDR_W1", DCTM_ACH_CUR_ADDR_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_START_ADDR_W0", DCTM_ACH_START_ADDR_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_START_ADDR_W1", DCTM_ACH_START_ADDR_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_BRD_TEST", DCTM_AC_BRD_TEST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_CHECKSUM_W0", DCTM_AC_CHECKSUM_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_CHECKSUM_W1", DCTM_AC_CHECKSUM_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_CPU_CUR_ADDR_W0", DCTM_AC_CPU_CUR_ADDR_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_CPU_CUR_ADDR_W1", DCTM_AC_CPU_CUR_ADDR_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_CPU_START_ADDR_W0", DCTM_AC_CPU_START_ADDR_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_CPU_START_ADDR_W1", DCTM_AC_CPU_START_ADDR_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_MEM_DAT_W0", DCTM_AC_MEM_DAT_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_MEM_MISC", DCTM_AC_MEM_MISC, 0, 0x31),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_AC_MEM_MISC_W0), static_cast<unsigned int>(DCTM_AC_MEM_MISC_W0),
                           "W", static_cast<unsigned int>(DCTM_AC_MEM_MISC_WM), static_cast<unsigned int>(DCTM_AC_MEM_MISC_WM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_MEM_STATUS", DCTM_AC_MEM_STATUS, 0, 0x3f));
            // Module CS_10
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_ABUS_SR", DCTM_AC_ABUS_SR, 0, 0x7aaa),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE1312), static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE1312),
                           "W", static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE10), static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE10),
                           "W", static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE8), static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE8),
                           "W", static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE6), static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE6),
                           "W", static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE4), static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE4),
                           "W", static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE2), static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE2),
                           "W", static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE0), static_cast<unsigned int>(DCTM_AC_ABUS_SR_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_ABUS_SR_READ", DCTM_AC_ABUS_SR_READ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_ANY_REG", DCTM_AC_ANY_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_CHAN_SEL", DCTM_AC_CHAN_SEL, 0, 0x7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_AC_CHAN_SEL_WE), static_cast<unsigned int>(DCTM_AC_CHAN_SEL_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_DASP", DCTM_AC_DASP, 0, 0x1f00));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_MISC_REG", DCTM_AC_MISC_REG, 0, 0x4c),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_AC_MISC_REG_W0), static_cast<unsigned int>(DCTM_AC_MISC_REG_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_PWR_MON_SR", DCTM_AC_PWR_MON_SR, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_AC_PWR_MON_SR_WE), static_cast<unsigned int>(DCTM_AC_PWR_MON_SR_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_PWR_MON_SR_READ", DCTM_AC_PWR_MON_SR_READ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_TEST_REG", DCTM_AC_TEST_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_AC_TPSEL", DCTM_AC_TPSEL, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_AC_TPSEL_WE2), static_cast<unsigned int>(DCTM_AC_TPSEL_WE2),
                           "W", static_cast<unsigned int>(DCTM_AC_TPSEL_WE1), static_cast<unsigned int>(DCTM_AC_TPSEL_WE1), static_cast<const char*>(0)));
            // Module CS_11
            myRegs.add(new XDB::RegisterInfo("DCTM_ADIV_DDS_CTRL", DCTM_ADIV_DDS_CTRL, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("DCTM_ADIV_DDS_INST", DCTM_ADIV_DDS_INST, 0, 0x9f));
            myRegs.add(new XDB::RegisterInfo("DCTM_ADIV_DDS_IORST", DCTM_ADIV_DDS_IORST, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_ADIV_DDS_IORST_RS), static_cast<unsigned int>(DCTM_ADIV_DDS_IORST_RS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_ADIV_DDS_IOUPD", DCTM_ADIV_DDS_IOUPD, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_ADIV_DDS_IOUPD_RS), static_cast<unsigned int>(DCTM_ADIV_DDS_IOUPD_RS), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_ADIV_DDS_STAT", DCTM_ADIV_DDS_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ADIV_DDS_W0", DCTM_ADIV_DDS_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ADIV_DDS_W1", DCTM_ADIV_DDS_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ADIV_DDS_W2", DCTM_ADIV_DDS_W2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ADIV_DDS_W3", DCTM_ADIV_DDS_W3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_AMTR_DDS_CTRL", DCTM_AMTR_DDS_CTRL, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("DCTM_AMTR_DDS_INST", DCTM_AMTR_DDS_INST, 0, 0x9f));
            myRegs.add(new XDB::RegisterInfo("DCTM_AMTR_DDS_IORST", DCTM_AMTR_DDS_IORST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_AMTR_DDS_IOUPD", DCTM_AMTR_DDS_IOUPD, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_AMTR_DDS_STAT", DCTM_AMTR_DDS_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_AMTR_DDS_W0", DCTM_AMTR_DDS_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_AMTR_DDS_W1", DCTM_AMTR_DDS_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_AMTR_DDS_W2", DCTM_AMTR_DDS_W2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_AMTR_DDS_W3", DCTM_AMTR_DDS_W3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ASRC_DDS_CTRL", DCTM_ASRC_DDS_CTRL, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("DCTM_ASRC_DDS_INST", DCTM_ASRC_DDS_INST, 0, 0x9f));
            myRegs.add(new XDB::RegisterInfo("DCTM_ASRC_DDS_IORST", DCTM_ASRC_DDS_IORST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ASRC_DDS_STAT", DCTM_ASRC_DDS_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ASRC_DDS_W0", DCTM_ASRC_DDS_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ASRC_DDS_W1", DCTM_ASRC_DDS_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ASRC_DDS_W2", DCTM_ASRC_DDS_W2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ASRC_DDS_W3", DCTM_ASRC_DDS_W3, 0, 0xffff));
            // Module CS_12
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_CSR", DCTM_ACH_CSR, 0, 0xbbef),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_ACH_CSR_WE2), static_cast<unsigned int>(DCTM_ACH_CSR_WE2),
                           "W", static_cast<unsigned int>(DCTM_ACH_CSR_WE1), static_cast<unsigned int>(DCTM_ACH_CSR_WE1),
                           "W", static_cast<unsigned int>(DCTM_ACH_CSR_WE), static_cast<unsigned int>(DCTM_ACH_CSR_WE),
                           "W", static_cast<unsigned int>(DCTM_ACH_CSR_WE3), static_cast<unsigned int>(DCTM_ACH_CSR_WE3),
                           "W", static_cast<unsigned int>(DCTM_ACH_CSR_WE0), static_cast<unsigned int>(DCTM_ACH_CSR_WE0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_DAC_CM_CAL_V", DCTM_ACH_DAC_CM_CAL_V, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_DAC_CM_V", DCTM_ACH_DAC_CM_V, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_INTRVL_W0", DCTM_ACH_INTRVL_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_INTRVL_W1", DCTM_ACH_INTRVL_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_INTRVL_W2", DCTM_ACH_INTRVL_W2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_CNTL", DCTM_ACH_WAVE_CNTL, 0, 0xfb7));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_DC_W0", DCTM_ACH_WAVE_DC_W0, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_DC_W1", DCTM_ACH_WAVE_DC_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_INTVL_W0", DCTM_ACH_WAVE_INTVL_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_INTVL_W1", DCTM_ACH_WAVE_INTVL_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_PHASE_W0", DCTM_ACH_WAVE_PHASE_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_PHASE_W1", DCTM_ACH_WAVE_PHASE_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_SCALE_W0", DCTM_ACH_WAVE_SCALE_W0, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_SCALE_W1", DCTM_ACH_WAVE_SCALE_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_SINE_INDEX", DCTM_ACH_WAVE_SINE_INDEX, 0, 0x1f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_ACH_WAVE_SINE_INDEX_WE), static_cast<unsigned int>(DCTM_ACH_WAVE_SINE_INDEX_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_SRCSEL_A", DCTM_ACH_WAVE_SRCSEL_A, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W7), static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W7),
                           "W", static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W6), static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W6),
                           "W", static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W5), static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W5),
                           "W", static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W4), static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W4),
                           "W", static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W3), static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W3),
                           "W", static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W2), static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W2),
                           "W", static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W1), static_cast<unsigned int>(DCTM_ACH_WAVE_SRCSEL_A_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_SRCSEL_B", DCTM_ACH_WAVE_SRCSEL_B, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_STEP_W0", DCTM_ACH_WAVE_STEP_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_STEP_W1", DCTM_ACH_WAVE_STEP_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_WAVE_STEP_W2", DCTM_ACH_WAVE_STEP_W2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_IDLE_VAL_A", DCTM_IDLE_VAL_A, 0, 0xf1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_IDLE_VAL_A_WE3), static_cast<unsigned int>(DCTM_IDLE_VAL_A_WE3),
                           "W", static_cast<unsigned int>(DCTM_IDLE_VAL_A_WE2), static_cast<unsigned int>(DCTM_IDLE_VAL_A_WE2),
                           "W", static_cast<unsigned int>(DCTM_IDLE_VAL_A_WE1), static_cast<unsigned int>(DCTM_IDLE_VAL_A_WE1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_IDLE_VAL_B", DCTM_IDLE_VAL_B, 0, 0xffff));
            // Module CS_14
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_MTR_SR_CHAN_REG0", DCTM_ACH_MTR_SR_CHAN_REG0, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W8), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W8),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W7), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W7),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W6), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W6),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W5), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W5),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W4), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W4),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W3), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W3),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W2), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W2),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W1), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG0_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_MTR_SR_CHAN_REG1", DCTM_ACH_MTR_SR_CHAN_REG1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W8), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W8),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W7), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W7),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W6), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W6),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W5), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W5),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W4), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W4),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W3), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W3),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W2), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W2),
                           "W", static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W1), static_cast<unsigned int>(DCTM_ACH_MTR_SR_CHAN_REG1_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_SRC_SR_CHAN_REG0", DCTM_ACH_SRC_SR_CHAN_REG0, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W8), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W8),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W7), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W7),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W6), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W6),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W5), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W5),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W4), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W4),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W3), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W3),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W2), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W2),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W1), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG0_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_SRC_SR_CHAN_REG1", DCTM_ACH_SRC_SR_CHAN_REG1, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W8), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W8),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W6), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W6),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W5), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W5),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W4), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W4),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W3), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W3),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W2), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W2),
                           "W", static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W1), static_cast<unsigned int>(DCTM_ACH_SRC_SR_CHAN_REG1_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_SR_READ_0", DCTM_ACH_SR_READ_0, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_SR_READ_1", DCTM_ACH_SR_READ_1, 0, 0x0));
            // Module CS_15
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_CAP_COUNT_W0", DCTM_ACH_CAP_COUNT_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_CAP_COUNT_W1", DCTM_ACH_CAP_COUNT_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_CAP_DELAY_W0", DCTM_ACH_CAP_DELAY_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_CAP_DELAY_W1", DCTM_ACH_CAP_DELAY_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_CAP_LENGTH_W0", DCTM_ACH_CAP_LENGTH_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_CAP_LENGTH_W1", DCTM_ACH_CAP_LENGTH_W1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_MEAS_DATA_W0", DCTM_ACH_MEAS_DATA_W0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_MEAS_DATA_W1", DCTM_ACH_MEAS_DATA_W1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_MEAS_TRIG", DCTM_ACH_MEAS_TRIG, 0, 0x7f3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DCTM_ACH_MEAS_TRIG_W3), static_cast<unsigned int>(DCTM_ACH_MEAS_TRIG_W3),
                           "W", static_cast<unsigned int>(DCTM_ACH_MEAS_TRIG_W2), static_cast<unsigned int>(DCTM_ACH_MEAS_TRIG_W2),
                           "W", static_cast<unsigned int>(DCTM_ACH_MEAS_TRIG_W0), static_cast<unsigned int>(DCTM_ACH_MEAS_TRIG_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_TEST_REG", DCTM_ACH_TEST_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_UTP_AVG", DCTM_ACH_UTP_AVG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_UTP_LENGTH_W0", DCTM_ACH_UTP_LENGTH_W0, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DCTM_ACH_UTP_LENGTH_W1", DCTM_ACH_UTP_LENGTH_W1, 0, 0xffff));
        }
#endif // INSTALL_REGTABLE
      } // End AUDIO

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        DCTM::installRegTable(tbl);

        AUDIO::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace BIG
  } // namespace XSeries_DCTM
} // namespace LTXC

#endif   // end of file
