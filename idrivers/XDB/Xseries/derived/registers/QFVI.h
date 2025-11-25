#if !defined(_XSeries_QFVI_H_)
#define _XSeries_QFVI_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace XSeries_QFVI {
    namespace BIG {
      namespace QFVI { 
     // Begin Module Big_Address
        // Definitions for Big_Address_rev0::QFVI_BDID
        constexpr  XDB::REG_ADDR_TYPE QFVI_BDID = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BDID_LTX = 0x4000;
        constexpr   int QFVI_BDID_LTX_OFFSET = 14;
        constexpr   int QFVI_BDID_LTX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BDID_PART_NUM = 0x3fff;
        constexpr   int QFVI_BDID_PART_NUM_OFFSET = 0;
        constexpr   int QFVI_BDID_PART_NUM_RESET = 0x61d;
        // Definitions for Big_Address_rev0::QFVI_BDEEPROM
        constexpr  XDB::REG_ADDR_TYPE QFVI_BDEEPROM = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_BDEEPROM_FPGA_REV = 0xff00;
        constexpr   int QFVI_BDEEPROM_FPGA_REV_OFFSET = 8;
        constexpr   int QFVI_BDEEPROM_FPGA_REV_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BDEEPROM_RD = 0x80;
        constexpr   int QFVI_BDEEPROM_RD_OFFSET = 7;
        constexpr   int QFVI_BDEEPROM_RD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BDEEPROM_WE = 0x4;
        constexpr   int QFVI_BDEEPROM_WE_OFFSET = 2;
        constexpr   int QFVI_BDEEPROM_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BDEEPROM_CLK = 0x2;
        constexpr   int QFVI_BDEEPROM_CLK_OFFSET = 1;
        constexpr   int QFVI_BDEEPROM_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BDEEPROM_WD = 0x1;
        constexpr   int QFVI_BDEEPROM_WD_OFFSET = 0;
        constexpr   int QFVI_BDEEPROM_WD_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_BRD_CSR
        constexpr  XDB::REG_ADDR_TYPE QFVI_BRD_CSR = 0x9;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_CPLD_IF_BUSY = 0xf000;
        constexpr   int QFVI_BRD_CSR_CPLD_IF_BUSY_OFFSET = 12;
        constexpr   int QFVI_BRD_CSR_CPLD_IF_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_CHAN_TIME_OUT = 0xf00;
        constexpr   int QFVI_BRD_CSR_CHAN_TIME_OUT_OFFSET = 8;
        constexpr   int QFVI_BRD_CSR_CHAN_TIME_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_DUT_SITE_ERR = 0x80;
        constexpr   int QFVI_BRD_CSR_DUT_SITE_ERR_OFFSET = 7;
        constexpr   int QFVI_BRD_CSR_DUT_SITE_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_DUT_SITE_ON = 0x40;
        constexpr   int QFVI_BRD_CSR_DUT_SITE_ON_OFFSET = 6;
        constexpr   int QFVI_BRD_CSR_DUT_SITE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_CABLE_ERR = 0x20;
        constexpr   int QFVI_BRD_CSR_CABLE_ERR_OFFSET = 5;
        constexpr   int QFVI_BRD_CSR_CABLE_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_CABLE_CHECK = 0x10;
        constexpr   int QFVI_BRD_CSR_CABLE_CHECK_OFFSET = 4;
        constexpr   int QFVI_BRD_CSR_CABLE_CHECK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_PS_FAN_ERR = 0x8;
        constexpr   int QFVI_BRD_CSR_PS_FAN_ERR_OFFSET = 3;
        constexpr   int QFVI_BRD_CSR_PS_FAN_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_PS_FAN_CHECK = 0x4;
        constexpr   int QFVI_BRD_CSR_PS_FAN_CHECK_OFFSET = 2;
        constexpr   int QFVI_BRD_CSR_PS_FAN_CHECK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_TO = 0x2;
        constexpr   int QFVI_BRD_CSR_TO_OFFSET = 1;
        constexpr   int QFVI_BRD_CSR_TO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_R0 = 0x1;
        constexpr   int QFVI_BRD_CSR_R0_OFFSET = 0;
        constexpr   int QFVI_BRD_CSR_R0_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_BRD_CSR_A
        constexpr  XDB::REG_ADDR_TYPE QFVI_BRD_CSR_A = 0x109;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_A_CPLD_IF_BUSY = 0xf000;
        constexpr   int QFVI_BRD_CSR_A_CPLD_IF_BUSY_OFFSET = 12;
        constexpr   int QFVI_BRD_CSR_A_CPLD_IF_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_A_CHAN_TIME_OUT = 0xf00;
        constexpr   int QFVI_BRD_CSR_A_CHAN_TIME_OUT_OFFSET = 8;
        constexpr   int QFVI_BRD_CSR_A_CHAN_TIME_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_BRD_CSR_A_BRD_CSR = 0xff;
        constexpr   int QFVI_BRD_CSR_A_BRD_CSR_OFFSET = 0;
        constexpr   int QFVI_BRD_CSR_A_BRD_CSR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CH_CSR_L
        constexpr  XDB::REG_ADDR_TYPE QFVI_CH_CSR_L = 0xa;
        constexpr   XDB::REG_MASK_TYPE QFVI_CH_CSR_L_LOAD_DAC = 0xf000;
        constexpr   int QFVI_CH_CSR_L_LOAD_DAC_OFFSET = 12;
        constexpr   int QFVI_CH_CSR_L_LOAD_DAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CH_CSR_L_TC_MEAS = 0xf00;
        constexpr   int QFVI_CH_CSR_L_TC_MEAS_OFFSET = 8;
        constexpr   int QFVI_CH_CSR_L_TC_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CH_CSR_L_FIFO_RST = 0xf0;
        constexpr   int QFVI_CH_CSR_L_FIFO_RST_OFFSET = 4;
        constexpr   int QFVI_CH_CSR_L_FIFO_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CH_CSR_L_RST = 0xf;
        constexpr   int QFVI_CH_CSR_L_RST_OFFSET = 0;
        constexpr   int QFVI_CH_CSR_L_RST_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CH_CSR_H
        constexpr  XDB::REG_ADDR_TYPE QFVI_CH_CSR_H = 0x10a;
        constexpr   XDB::REG_MASK_TYPE QFVI_CH_CSR_H_LOAD_DAC = 0xf000;
        constexpr   int QFVI_CH_CSR_H_LOAD_DAC_OFFSET = 12;
        constexpr   int QFVI_CH_CSR_H_LOAD_DAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CH_CSR_H_TC_MEAS = 0xf00;
        constexpr   int QFVI_CH_CSR_H_TC_MEAS_OFFSET = 8;
        constexpr   int QFVI_CH_CSR_H_TC_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CH_CSR_H_FIFO_RST = 0xf0;
        constexpr   int QFVI_CH_CSR_H_FIFO_RST_OFFSET = 4;
        constexpr   int QFVI_CH_CSR_H_FIFO_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CH_CSR_H_RST = 0xf;
        constexpr   int QFVI_CH_CSR_H_RST_OFFSET = 0;
        constexpr   int QFVI_CH_CSR_H_RST_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_ON
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_ON = 0xb;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_LIKE_POWER_UP_RESET = 0x8000;
        constexpr   int QFVI_GATE_ON_LIKE_POWER_UP_RESET_OFFSET = 15;
        constexpr   int QFVI_GATE_ON_LIKE_POWER_UP_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_W5 = 0x2000;
        constexpr   int QFVI_GATE_ON_W5_OFFSET = 13;
        constexpr   int QFVI_GATE_ON_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_IE = 0x1000;
        constexpr   int QFVI_GATE_ON_IE_OFFSET = 12;
        constexpr   int QFVI_GATE_ON_IE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_GATE_STATUS = 0xf00;
        constexpr   int QFVI_GATE_ON_GATE_STATUS_OFFSET = 8;
        constexpr   int QFVI_GATE_ON_GATE_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_W4 = 0x80;
        constexpr   int QFVI_GATE_ON_W4_OFFSET = 7;
        constexpr   int QFVI_GATE_ON_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_G4 = 0x40;
        constexpr   int QFVI_GATE_ON_G4_OFFSET = 6;
        constexpr   int QFVI_GATE_ON_G4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_W3 = 0x20;
        constexpr   int QFVI_GATE_ON_W3_OFFSET = 5;
        constexpr   int QFVI_GATE_ON_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_G3 = 0x10;
        constexpr   int QFVI_GATE_ON_G3_OFFSET = 4;
        constexpr   int QFVI_GATE_ON_G3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_W2 = 0x8;
        constexpr   int QFVI_GATE_ON_W2_OFFSET = 3;
        constexpr   int QFVI_GATE_ON_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_G2 = 0x4;
        constexpr   int QFVI_GATE_ON_G2_OFFSET = 2;
        constexpr   int QFVI_GATE_ON_G2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_W1 = 0x2;
        constexpr   int QFVI_GATE_ON_W1_OFFSET = 1;
        constexpr   int QFVI_GATE_ON_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_G1 = 0x1;
        constexpr   int QFVI_GATE_ON_G1_OFFSET = 0;
        constexpr   int QFVI_GATE_ON_G1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_ON_A
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_ON_A = 0x10b;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_A_GATE_ON = 0xf000;
        constexpr   int QFVI_GATE_ON_A_GATE_ON_OFFSET = 12;
        constexpr   int QFVI_GATE_ON_A_GATE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_A_GATE_STATUS = 0xf00;
        constexpr   int QFVI_GATE_ON_A_GATE_STATUS_OFFSET = 8;
        constexpr   int QFVI_GATE_ON_A_GATE_STATUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_A_W4 = 0x80;
        constexpr   int QFVI_GATE_ON_A_W4_OFFSET = 7;
        constexpr   int QFVI_GATE_ON_A_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_A_G4 = 0x40;
        constexpr   int QFVI_GATE_ON_A_G4_OFFSET = 6;
        constexpr   int QFVI_GATE_ON_A_G4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_A_W3 = 0x20;
        constexpr   int QFVI_GATE_ON_A_W3_OFFSET = 5;
        constexpr   int QFVI_GATE_ON_A_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_A_G3 = 0x10;
        constexpr   int QFVI_GATE_ON_A_G3_OFFSET = 4;
        constexpr   int QFVI_GATE_ON_A_G3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_A_W2 = 0x8;
        constexpr   int QFVI_GATE_ON_A_W2_OFFSET = 3;
        constexpr   int QFVI_GATE_ON_A_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_A_G2 = 0x4;
        constexpr   int QFVI_GATE_ON_A_G2_OFFSET = 2;
        constexpr   int QFVI_GATE_ON_A_G2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_A_W1 = 0x2;
        constexpr   int QFVI_GATE_ON_A_W1_OFFSET = 1;
        constexpr   int QFVI_GATE_ON_A_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_ON_A_G1 = 0x1;
        constexpr   int QFVI_GATE_ON_A_G1_OFFSET = 0;
        constexpr   int QFVI_GATE_ON_A_G1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_SYNC_DRV
        constexpr  XDB::REG_ADDR_TYPE QFVI_SYNC_DRV = 0xc;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_W8 = 0x8000;
        constexpr   int QFVI_SYNC_DRV_W8_OFFSET = 15;
        constexpr   int QFVI_SYNC_DRV_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_DE8 = 0x4000;
        constexpr   int QFVI_SYNC_DRV_DE8_OFFSET = 14;
        constexpr   int QFVI_SYNC_DRV_DE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_W7 = 0x2000;
        constexpr   int QFVI_SYNC_DRV_W7_OFFSET = 13;
        constexpr   int QFVI_SYNC_DRV_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_DE7 = 0x1000;
        constexpr   int QFVI_SYNC_DRV_DE7_OFFSET = 12;
        constexpr   int QFVI_SYNC_DRV_DE7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_W6 = 0x800;
        constexpr   int QFVI_SYNC_DRV_W6_OFFSET = 11;
        constexpr   int QFVI_SYNC_DRV_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_DE6 = 0x400;
        constexpr   int QFVI_SYNC_DRV_DE6_OFFSET = 10;
        constexpr   int QFVI_SYNC_DRV_DE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_W5 = 0x200;
        constexpr   int QFVI_SYNC_DRV_W5_OFFSET = 9;
        constexpr   int QFVI_SYNC_DRV_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_DE5 = 0x100;
        constexpr   int QFVI_SYNC_DRV_DE5_OFFSET = 8;
        constexpr   int QFVI_SYNC_DRV_DE5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_W4 = 0x80;
        constexpr   int QFVI_SYNC_DRV_W4_OFFSET = 7;
        constexpr   int QFVI_SYNC_DRV_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_DE4 = 0x40;
        constexpr   int QFVI_SYNC_DRV_DE4_OFFSET = 6;
        constexpr   int QFVI_SYNC_DRV_DE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_W3 = 0x20;
        constexpr   int QFVI_SYNC_DRV_W3_OFFSET = 5;
        constexpr   int QFVI_SYNC_DRV_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_DE3 = 0x10;
        constexpr   int QFVI_SYNC_DRV_DE3_OFFSET = 4;
        constexpr   int QFVI_SYNC_DRV_DE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_W2 = 0x8;
        constexpr   int QFVI_SYNC_DRV_W2_OFFSET = 3;
        constexpr   int QFVI_SYNC_DRV_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_DE2 = 0x4;
        constexpr   int QFVI_SYNC_DRV_DE2_OFFSET = 2;
        constexpr   int QFVI_SYNC_DRV_DE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_W1 = 0x2;
        constexpr   int QFVI_SYNC_DRV_W1_OFFSET = 1;
        constexpr   int QFVI_SYNC_DRV_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_DRV_DE1 = 0x1;
        constexpr   int QFVI_SYNC_DRV_DE1_OFFSET = 0;
        constexpr   int QFVI_SYNC_DRV_DE1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_SYNC_RCV
        constexpr  XDB::REG_ADDR_TYPE QFVI_SYNC_RCV = 0xd;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_W8 = 0x8000;
        constexpr   int QFVI_SYNC_RCV_W8_OFFSET = 15;
        constexpr   int QFVI_SYNC_RCV_W8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_RE8 = 0x4000;
        constexpr   int QFVI_SYNC_RCV_RE8_OFFSET = 14;
        constexpr   int QFVI_SYNC_RCV_RE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_W7 = 0x2000;
        constexpr   int QFVI_SYNC_RCV_W7_OFFSET = 13;
        constexpr   int QFVI_SYNC_RCV_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_RE7 = 0x1000;
        constexpr   int QFVI_SYNC_RCV_RE7_OFFSET = 12;
        constexpr   int QFVI_SYNC_RCV_RE7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_W6 = 0x800;
        constexpr   int QFVI_SYNC_RCV_W6_OFFSET = 11;
        constexpr   int QFVI_SYNC_RCV_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_RE6 = 0x400;
        constexpr   int QFVI_SYNC_RCV_RE6_OFFSET = 10;
        constexpr   int QFVI_SYNC_RCV_RE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_W5 = 0x200;
        constexpr   int QFVI_SYNC_RCV_W5_OFFSET = 9;
        constexpr   int QFVI_SYNC_RCV_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_RE5 = 0x100;
        constexpr   int QFVI_SYNC_RCV_RE5_OFFSET = 8;
        constexpr   int QFVI_SYNC_RCV_RE5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_W4 = 0x80;
        constexpr   int QFVI_SYNC_RCV_W4_OFFSET = 7;
        constexpr   int QFVI_SYNC_RCV_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_RE4 = 0x40;
        constexpr   int QFVI_SYNC_RCV_RE4_OFFSET = 6;
        constexpr   int QFVI_SYNC_RCV_RE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_W3 = 0x20;
        constexpr   int QFVI_SYNC_RCV_W3_OFFSET = 5;
        constexpr   int QFVI_SYNC_RCV_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_RE3 = 0x10;
        constexpr   int QFVI_SYNC_RCV_RE3_OFFSET = 4;
        constexpr   int QFVI_SYNC_RCV_RE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_W2 = 0x8;
        constexpr   int QFVI_SYNC_RCV_W2_OFFSET = 3;
        constexpr   int QFVI_SYNC_RCV_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_RE2 = 0x4;
        constexpr   int QFVI_SYNC_RCV_RE2_OFFSET = 2;
        constexpr   int QFVI_SYNC_RCV_RE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_W1 = 0x2;
        constexpr   int QFVI_SYNC_RCV_W1_OFFSET = 1;
        constexpr   int QFVI_SYNC_RCV_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_RCV_RE1 = 0x1;
        constexpr   int QFVI_SYNC_RCV_RE1_OFFSET = 0;
        constexpr   int QFVI_SYNC_RCV_RE1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_SYNC_TEST
        constexpr  XDB::REG_ADDR_TYPE QFVI_SYNC_TEST = 0xe;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_TEST_SYNC_TRIGGER_MASTER = 0x100;
        constexpr   int QFVI_SYNC_TEST_SYNC_TRIGGER_MASTER_OFFSET = 8;
        constexpr   int QFVI_SYNC_TEST_SYNC_TRIGGER_MASTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_TEST_SYNC_CLK_MASTER = 0x1;
        constexpr   int QFVI_SYNC_TEST_SYNC_CLK_MASTER_OFFSET = 0;
        constexpr   int QFVI_SYNC_TEST_SYNC_CLK_MASTER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_SYNC_READ
        constexpr  XDB::REG_ADDR_TYPE QFVI_SYNC_READ = 0xf;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_READ_SYNC_TRG_READ = 0xff00;
        constexpr   int QFVI_SYNC_READ_SYNC_TRG_READ_OFFSET = 8;
        constexpr   int QFVI_SYNC_READ_SYNC_TRG_READ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_SYNC_READ_SYNC_CLK_READ = 0xff;
        constexpr   int QFVI_SYNC_READ_SYNC_CLK_READ_OFFSET = 0;
        constexpr   int QFVI_SYNC_READ_SYNC_CLK_READ_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RAIL_MISC_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_RAIL_MISC_1 = 0x50;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_1_RP = 0x8000;
        constexpr   int QFVI_RAIL_MISC_1_RP_OFFSET = 15;
        constexpr   int QFVI_RAIL_MISC_1_RP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_1_W1 = 0x20;
        constexpr   int QFVI_RAIL_MISC_1_W1_OFFSET = 5;
        constexpr   int QFVI_RAIL_MISC_1_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_1_CH1_RAIL_SW_A = 0x18;
        constexpr   int QFVI_RAIL_MISC_1_CH1_RAIL_SW_A_OFFSET = 3;
        constexpr   int QFVI_RAIL_MISC_1_CH1_RAIL_SW_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_1_W0 = 0x4;
        constexpr   int QFVI_RAIL_MISC_1_W0_OFFSET = 2;
        constexpr   int QFVI_RAIL_MISC_1_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_1_R1_R0 = 0x3;
        constexpr   int QFVI_RAIL_MISC_1_R1_R0_OFFSET = 0;
        constexpr   int QFVI_RAIL_MISC_1_R1_R0_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RAIL_MISC_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_RAIL_MISC_2 = 0x51;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_2_RP = 0x8000;
        constexpr   int QFVI_RAIL_MISC_2_RP_OFFSET = 15;
        constexpr   int QFVI_RAIL_MISC_2_RP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_2_W1 = 0x20;
        constexpr   int QFVI_RAIL_MISC_2_W1_OFFSET = 5;
        constexpr   int QFVI_RAIL_MISC_2_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_2_CH2_RAIL_SW_A = 0x18;
        constexpr   int QFVI_RAIL_MISC_2_CH2_RAIL_SW_A_OFFSET = 3;
        constexpr   int QFVI_RAIL_MISC_2_CH2_RAIL_SW_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_2_W0 = 0x4;
        constexpr   int QFVI_RAIL_MISC_2_W0_OFFSET = 2;
        constexpr   int QFVI_RAIL_MISC_2_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_2_R1_R0 = 0x3;
        constexpr   int QFVI_RAIL_MISC_2_R1_R0_OFFSET = 0;
        constexpr   int QFVI_RAIL_MISC_2_R1_R0_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RAIL_MISC_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_RAIL_MISC_3 = 0x52;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_3_RP = 0x8000;
        constexpr   int QFVI_RAIL_MISC_3_RP_OFFSET = 15;
        constexpr   int QFVI_RAIL_MISC_3_RP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_3_W1 = 0x20;
        constexpr   int QFVI_RAIL_MISC_3_W1_OFFSET = 5;
        constexpr   int QFVI_RAIL_MISC_3_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_3_CH3_RAIL_SW_A = 0x18;
        constexpr   int QFVI_RAIL_MISC_3_CH3_RAIL_SW_A_OFFSET = 3;
        constexpr   int QFVI_RAIL_MISC_3_CH3_RAIL_SW_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_3_W0 = 0x4;
        constexpr   int QFVI_RAIL_MISC_3_W0_OFFSET = 2;
        constexpr   int QFVI_RAIL_MISC_3_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_3_R1_R0 = 0x3;
        constexpr   int QFVI_RAIL_MISC_3_R1_R0_OFFSET = 0;
        constexpr   int QFVI_RAIL_MISC_3_R1_R0_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RAIL_MISC_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_RAIL_MISC_4 = 0x53;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_4_RP = 0x8000;
        constexpr   int QFVI_RAIL_MISC_4_RP_OFFSET = 15;
        constexpr   int QFVI_RAIL_MISC_4_RP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_4_W1 = 0x20;
        constexpr   int QFVI_RAIL_MISC_4_W1_OFFSET = 5;
        constexpr   int QFVI_RAIL_MISC_4_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_4_CH4_RAIL_SW_A = 0x18;
        constexpr   int QFVI_RAIL_MISC_4_CH4_RAIL_SW_A_OFFSET = 3;
        constexpr   int QFVI_RAIL_MISC_4_CH4_RAIL_SW_A_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_4_W0 = 0x4;
        constexpr   int QFVI_RAIL_MISC_4_W0_OFFSET = 2;
        constexpr   int QFVI_RAIL_MISC_4_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RAIL_MISC_4_R1_R0 = 0x3;
        constexpr   int QFVI_RAIL_MISC_4_R1_R0_OFFSET = 0;
        constexpr   int QFVI_RAIL_MISC_4_R1_R0_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RDAC_DATA_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_RDAC_DATA_1 = 0x54;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_1_R1 = 0x8000;
        constexpr   int QFVI_RDAC_DATA_1_R1_OFFSET = 15;
        constexpr   int QFVI_RDAC_DATA_1_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_1_SPD = 0x4000;
        constexpr   int QFVI_RDAC_DATA_1_SPD_OFFSET = 14;
        constexpr   int QFVI_RDAC_DATA_1_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_1_PWR = 0x2000;
        constexpr   int QFVI_RDAC_DATA_1_PWR_OFFSET = 13;
        constexpr   int QFVI_RDAC_DATA_1_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_1_R0 = 0x1000;
        constexpr   int QFVI_RDAC_DATA_1_R0_OFFSET = 12;
        constexpr   int QFVI_RDAC_DATA_1_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_1_DATA = 0xfff;
        constexpr   int QFVI_RDAC_DATA_1_DATA_OFFSET = 0;
        constexpr   int QFVI_RDAC_DATA_1_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RDAC_DATA_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_RDAC_DATA_2 = 0x55;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_2_R1 = 0x8000;
        constexpr   int QFVI_RDAC_DATA_2_R1_OFFSET = 15;
        constexpr   int QFVI_RDAC_DATA_2_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_2_SPD = 0x4000;
        constexpr   int QFVI_RDAC_DATA_2_SPD_OFFSET = 14;
        constexpr   int QFVI_RDAC_DATA_2_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_2_PWR = 0x2000;
        constexpr   int QFVI_RDAC_DATA_2_PWR_OFFSET = 13;
        constexpr   int QFVI_RDAC_DATA_2_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_2_R0 = 0x1000;
        constexpr   int QFVI_RDAC_DATA_2_R0_OFFSET = 12;
        constexpr   int QFVI_RDAC_DATA_2_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_2_DATA = 0xfff;
        constexpr   int QFVI_RDAC_DATA_2_DATA_OFFSET = 0;
        constexpr   int QFVI_RDAC_DATA_2_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RDAC_DATA_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_RDAC_DATA_3 = 0x56;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_3_R1 = 0x8000;
        constexpr   int QFVI_RDAC_DATA_3_R1_OFFSET = 15;
        constexpr   int QFVI_RDAC_DATA_3_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_3_SPD = 0x4000;
        constexpr   int QFVI_RDAC_DATA_3_SPD_OFFSET = 14;
        constexpr   int QFVI_RDAC_DATA_3_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_3_PWR = 0x2000;
        constexpr   int QFVI_RDAC_DATA_3_PWR_OFFSET = 13;
        constexpr   int QFVI_RDAC_DATA_3_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_3_R0 = 0x1000;
        constexpr   int QFVI_RDAC_DATA_3_R0_OFFSET = 12;
        constexpr   int QFVI_RDAC_DATA_3_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_3_DATA = 0xfff;
        constexpr   int QFVI_RDAC_DATA_3_DATA_OFFSET = 0;
        constexpr   int QFVI_RDAC_DATA_3_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RDAC_DATA_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_RDAC_DATA_4 = 0x57;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_4_R1 = 0x8000;
        constexpr   int QFVI_RDAC_DATA_4_R1_OFFSET = 15;
        constexpr   int QFVI_RDAC_DATA_4_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_4_SPD = 0x4000;
        constexpr   int QFVI_RDAC_DATA_4_SPD_OFFSET = 14;
        constexpr   int QFVI_RDAC_DATA_4_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_4_PWR = 0x2000;
        constexpr   int QFVI_RDAC_DATA_4_PWR_OFFSET = 13;
        constexpr   int QFVI_RDAC_DATA_4_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_4_R0 = 0x1000;
        constexpr   int QFVI_RDAC_DATA_4_R0_OFFSET = 12;
        constexpr   int QFVI_RDAC_DATA_4_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RDAC_DATA_4_DATA = 0xfff;
        constexpr   int QFVI_RDAC_DATA_4_DATA_OFFSET = 0;
        constexpr   int QFVI_RDAC_DATA_4_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_I_SHARE_ERR
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_I_SHARE_ERR = 0x58;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_ERR_CHAN8MSTR_ERR = 0x80;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN8MSTR_ERR_OFFSET = 7;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN8MSTR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_ERR_CHAN7MSTR_ERR = 0x40;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN7MSTR_ERR_OFFSET = 6;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN7MSTR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_ERR_CHAN6MSTR_ERR = 0x20;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN6MSTR_ERR_OFFSET = 5;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN6MSTR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_ERR_CHAN5MSTR_ERR = 0x10;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN5MSTR_ERR_OFFSET = 4;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN5MSTR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_ERR_CHAN4MSTR_ERR = 0x8;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN4MSTR_ERR_OFFSET = 3;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN4MSTR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_ERR_CHAN3MSTR_ERR = 0x4;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN3MSTR_ERR_OFFSET = 2;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN3MSTR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_ERR_CHAN2MSTR_ERR = 0x2;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN2MSTR_ERR_OFFSET = 1;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN2MSTR_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_ERR_CHAN1MSTR_ERR = 0x1;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN1MSTR_ERR_OFFSET = 0;
        constexpr   int QFVI_RLY_I_SHARE_ERR_CHAN1MSTR_ERR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_SHADOW_REG
        constexpr  XDB::REG_ADDR_TYPE QFVI_SHADOW_REG = 0x59;
        constexpr   XDB::REG_MASK_TYPE QFVI_SHADOW_REG_RLY_MOD_IN = 0xff;
        constexpr   int QFVI_SHADOW_REG_RLY_MOD_IN_OFFSET = 0;
        constexpr   int QFVI_SHADOW_REG_RLY_MOD_IN_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_1 = 0x5a;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_W7 = 0x8000;
        constexpr   int QFVI_RLY_1_W7_OFFSET = 15;
        constexpr   int QFVI_RLY_1_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_HFC = 0x4000;
        constexpr   int QFVI_RLY_1_HFC_OFFSET = 14;
        constexpr   int QFVI_RLY_1_HFC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_W6 = 0x2000;
        constexpr   int QFVI_RLY_1_W6_OFFSET = 13;
        constexpr   int QFVI_RLY_1_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_LFC = 0x1000;
        constexpr   int QFVI_RLY_1_LFC_OFFSET = 12;
        constexpr   int QFVI_RLY_1_LFC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_W5 = 0x800;
        constexpr   int QFVI_RLY_1_W5_OFFSET = 11;
        constexpr   int QFVI_RLY_1_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_GC = 0x400;
        constexpr   int QFVI_RLY_1_GC_OFFSET = 10;
        constexpr   int QFVI_RLY_1_GC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_W4 = 0x200;
        constexpr   int QFVI_RLY_1_W4_OFFSET = 9;
        constexpr   int QFVI_RLY_1_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_LLS = 0x100;
        constexpr   int QFVI_RLY_1_LLS_OFFSET = 8;
        constexpr   int QFVI_RLY_1_LLS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_W3 = 0x80;
        constexpr   int QFVI_RLY_1_W3_OFFSET = 7;
        constexpr   int QFVI_RLY_1_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_RHS1 = 0x40;
        constexpr   int QFVI_RLY_1_RHS1_OFFSET = 6;
        constexpr   int QFVI_RLY_1_RHS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_W2 = 0x20;
        constexpr   int QFVI_RLY_1_W2_OFFSET = 5;
        constexpr   int QFVI_RLY_1_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_RLS1 = 0x10;
        constexpr   int QFVI_RLY_1_RLS1_OFFSET = 4;
        constexpr   int QFVI_RLY_1_RLS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_W1 = 0x8;
        constexpr   int QFVI_RLY_1_W1_OFFSET = 3;
        constexpr   int QFVI_RLY_1_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_FH1 = 0x4;
        constexpr   int QFVI_RLY_1_FH1_OFFSET = 2;
        constexpr   int QFVI_RLY_1_FH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_W0 = 0x2;
        constexpr   int QFVI_RLY_1_W0_OFFSET = 1;
        constexpr   int QFVI_RLY_1_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_1_FL1 = 0x1;
        constexpr   int QFVI_RLY_1_FL1_OFFSET = 0;
        constexpr   int QFVI_RLY_1_FL1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_2 = 0x5b;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_W7 = 0x8000;
        constexpr   int QFVI_RLY_2_W7_OFFSET = 15;
        constexpr   int QFVI_RLY_2_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_HFC = 0x4000;
        constexpr   int QFVI_RLY_2_HFC_OFFSET = 14;
        constexpr   int QFVI_RLY_2_HFC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_W6 = 0x2000;
        constexpr   int QFVI_RLY_2_W6_OFFSET = 13;
        constexpr   int QFVI_RLY_2_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_LFC = 0x1000;
        constexpr   int QFVI_RLY_2_LFC_OFFSET = 12;
        constexpr   int QFVI_RLY_2_LFC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_W5 = 0x800;
        constexpr   int QFVI_RLY_2_W5_OFFSET = 11;
        constexpr   int QFVI_RLY_2_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_GC = 0x400;
        constexpr   int QFVI_RLY_2_GC_OFFSET = 10;
        constexpr   int QFVI_RLY_2_GC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_W4 = 0x200;
        constexpr   int QFVI_RLY_2_W4_OFFSET = 9;
        constexpr   int QFVI_RLY_2_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_LLS = 0x100;
        constexpr   int QFVI_RLY_2_LLS_OFFSET = 8;
        constexpr   int QFVI_RLY_2_LLS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_W3 = 0x80;
        constexpr   int QFVI_RLY_2_W3_OFFSET = 7;
        constexpr   int QFVI_RLY_2_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_RHS1 = 0x40;
        constexpr   int QFVI_RLY_2_RHS1_OFFSET = 6;
        constexpr   int QFVI_RLY_2_RHS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_W2 = 0x20;
        constexpr   int QFVI_RLY_2_W2_OFFSET = 5;
        constexpr   int QFVI_RLY_2_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_RLS1 = 0x10;
        constexpr   int QFVI_RLY_2_RLS1_OFFSET = 4;
        constexpr   int QFVI_RLY_2_RLS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_W1 = 0x8;
        constexpr   int QFVI_RLY_2_W1_OFFSET = 3;
        constexpr   int QFVI_RLY_2_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_FH1 = 0x4;
        constexpr   int QFVI_RLY_2_FH1_OFFSET = 2;
        constexpr   int QFVI_RLY_2_FH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_W0 = 0x2;
        constexpr   int QFVI_RLY_2_W0_OFFSET = 1;
        constexpr   int QFVI_RLY_2_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_2_FL1 = 0x1;
        constexpr   int QFVI_RLY_2_FL1_OFFSET = 0;
        constexpr   int QFVI_RLY_2_FL1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_3 = 0x5c;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_W7 = 0x8000;
        constexpr   int QFVI_RLY_3_W7_OFFSET = 15;
        constexpr   int QFVI_RLY_3_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_HFC = 0x4000;
        constexpr   int QFVI_RLY_3_HFC_OFFSET = 14;
        constexpr   int QFVI_RLY_3_HFC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_W6 = 0x2000;
        constexpr   int QFVI_RLY_3_W6_OFFSET = 13;
        constexpr   int QFVI_RLY_3_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_LFC = 0x1000;
        constexpr   int QFVI_RLY_3_LFC_OFFSET = 12;
        constexpr   int QFVI_RLY_3_LFC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_W5 = 0x800;
        constexpr   int QFVI_RLY_3_W5_OFFSET = 11;
        constexpr   int QFVI_RLY_3_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_GC = 0x400;
        constexpr   int QFVI_RLY_3_GC_OFFSET = 10;
        constexpr   int QFVI_RLY_3_GC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_W4 = 0x200;
        constexpr   int QFVI_RLY_3_W4_OFFSET = 9;
        constexpr   int QFVI_RLY_3_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_LLS = 0x100;
        constexpr   int QFVI_RLY_3_LLS_OFFSET = 8;
        constexpr   int QFVI_RLY_3_LLS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_W3 = 0x80;
        constexpr   int QFVI_RLY_3_W3_OFFSET = 7;
        constexpr   int QFVI_RLY_3_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_RHS1 = 0x40;
        constexpr   int QFVI_RLY_3_RHS1_OFFSET = 6;
        constexpr   int QFVI_RLY_3_RHS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_W2 = 0x20;
        constexpr   int QFVI_RLY_3_W2_OFFSET = 5;
        constexpr   int QFVI_RLY_3_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_RLS1 = 0x10;
        constexpr   int QFVI_RLY_3_RLS1_OFFSET = 4;
        constexpr   int QFVI_RLY_3_RLS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_W1 = 0x8;
        constexpr   int QFVI_RLY_3_W1_OFFSET = 3;
        constexpr   int QFVI_RLY_3_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_FH1 = 0x4;
        constexpr   int QFVI_RLY_3_FH1_OFFSET = 2;
        constexpr   int QFVI_RLY_3_FH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_W0 = 0x2;
        constexpr   int QFVI_RLY_3_W0_OFFSET = 1;
        constexpr   int QFVI_RLY_3_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_3_FL1 = 0x1;
        constexpr   int QFVI_RLY_3_FL1_OFFSET = 0;
        constexpr   int QFVI_RLY_3_FL1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_4 = 0x5d;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_W7 = 0x8000;
        constexpr   int QFVI_RLY_4_W7_OFFSET = 15;
        constexpr   int QFVI_RLY_4_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_HFC = 0x4000;
        constexpr   int QFVI_RLY_4_HFC_OFFSET = 14;
        constexpr   int QFVI_RLY_4_HFC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_W6 = 0x2000;
        constexpr   int QFVI_RLY_4_W6_OFFSET = 13;
        constexpr   int QFVI_RLY_4_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_LFC = 0x1000;
        constexpr   int QFVI_RLY_4_LFC_OFFSET = 12;
        constexpr   int QFVI_RLY_4_LFC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_W5 = 0x800;
        constexpr   int QFVI_RLY_4_W5_OFFSET = 11;
        constexpr   int QFVI_RLY_4_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_GC = 0x400;
        constexpr   int QFVI_RLY_4_GC_OFFSET = 10;
        constexpr   int QFVI_RLY_4_GC_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_W4 = 0x200;
        constexpr   int QFVI_RLY_4_W4_OFFSET = 9;
        constexpr   int QFVI_RLY_4_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_LLS = 0x100;
        constexpr   int QFVI_RLY_4_LLS_OFFSET = 8;
        constexpr   int QFVI_RLY_4_LLS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_W3 = 0x80;
        constexpr   int QFVI_RLY_4_W3_OFFSET = 7;
        constexpr   int QFVI_RLY_4_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_RHS1 = 0x40;
        constexpr   int QFVI_RLY_4_RHS1_OFFSET = 6;
        constexpr   int QFVI_RLY_4_RHS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_W2 = 0x20;
        constexpr   int QFVI_RLY_4_W2_OFFSET = 5;
        constexpr   int QFVI_RLY_4_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_RLS1 = 0x10;
        constexpr   int QFVI_RLY_4_RLS1_OFFSET = 4;
        constexpr   int QFVI_RLY_4_RLS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_W1 = 0x8;
        constexpr   int QFVI_RLY_4_W1_OFFSET = 3;
        constexpr   int QFVI_RLY_4_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_FH1 = 0x4;
        constexpr   int QFVI_RLY_4_FH1_OFFSET = 2;
        constexpr   int QFVI_RLY_4_FH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_W0 = 0x2;
        constexpr   int QFVI_RLY_4_W0_OFFSET = 1;
        constexpr   int QFVI_RLY_4_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_4_FL1 = 0x1;
        constexpr   int QFVI_RLY_4_FL1_OFFSET = 0;
        constexpr   int QFVI_RLY_4_FL1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_5 = 0x15a;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_5_W7 = 0x8000;
        constexpr   int QFVI_RLY_5_W7_OFFSET = 15;
        constexpr   int QFVI_RLY_5_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_5_HFC = 0x4000;
        constexpr   int QFVI_RLY_5_HFC_OFFSET = 14;
        constexpr   int QFVI_RLY_5_HFC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_5_W4 = 0x200;
        constexpr   int QFVI_RLY_5_W4_OFFSET = 9;
        constexpr   int QFVI_RLY_5_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_5_LLS = 0x100;
        constexpr   int QFVI_RLY_5_LLS_OFFSET = 8;
        constexpr   int QFVI_RLY_5_LLS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_5_W3 = 0x80;
        constexpr   int QFVI_RLY_5_W3_OFFSET = 7;
        constexpr   int QFVI_RLY_5_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_5_RHS1 = 0x40;
        constexpr   int QFVI_RLY_5_RHS1_OFFSET = 6;
        constexpr   int QFVI_RLY_5_RHS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_5_W2 = 0x20;
        constexpr   int QFVI_RLY_5_W2_OFFSET = 5;
        constexpr   int QFVI_RLY_5_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_5_RLS1 = 0x10;
        constexpr   int QFVI_RLY_5_RLS1_OFFSET = 4;
        constexpr   int QFVI_RLY_5_RLS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_5_W1 = 0x8;
        constexpr   int QFVI_RLY_5_W1_OFFSET = 3;
        constexpr   int QFVI_RLY_5_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_5_FH1 = 0x4;
        constexpr   int QFVI_RLY_5_FH1_OFFSET = 2;
        constexpr   int QFVI_RLY_5_FH1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_6 = 0x15b;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_6_W7 = 0x8000;
        constexpr   int QFVI_RLY_6_W7_OFFSET = 15;
        constexpr   int QFVI_RLY_6_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_6_HFC = 0x4000;
        constexpr   int QFVI_RLY_6_HFC_OFFSET = 14;
        constexpr   int QFVI_RLY_6_HFC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_6_W4 = 0x200;
        constexpr   int QFVI_RLY_6_W4_OFFSET = 9;
        constexpr   int QFVI_RLY_6_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_6_LLS = 0x100;
        constexpr   int QFVI_RLY_6_LLS_OFFSET = 8;
        constexpr   int QFVI_RLY_6_LLS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_6_W3 = 0x80;
        constexpr   int QFVI_RLY_6_W3_OFFSET = 7;
        constexpr   int QFVI_RLY_6_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_6_RHS1 = 0x40;
        constexpr   int QFVI_RLY_6_RHS1_OFFSET = 6;
        constexpr   int QFVI_RLY_6_RHS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_6_W2 = 0x20;
        constexpr   int QFVI_RLY_6_W2_OFFSET = 5;
        constexpr   int QFVI_RLY_6_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_6_RLS1 = 0x10;
        constexpr   int QFVI_RLY_6_RLS1_OFFSET = 4;
        constexpr   int QFVI_RLY_6_RLS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_6_W1 = 0x8;
        constexpr   int QFVI_RLY_6_W1_OFFSET = 3;
        constexpr   int QFVI_RLY_6_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_6_FH1 = 0x4;
        constexpr   int QFVI_RLY_6_FH1_OFFSET = 2;
        constexpr   int QFVI_RLY_6_FH1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_7 = 0x15c;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_7_W7 = 0x8000;
        constexpr   int QFVI_RLY_7_W7_OFFSET = 15;
        constexpr   int QFVI_RLY_7_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_7_HFC = 0x4000;
        constexpr   int QFVI_RLY_7_HFC_OFFSET = 14;
        constexpr   int QFVI_RLY_7_HFC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_7_W4 = 0x200;
        constexpr   int QFVI_RLY_7_W4_OFFSET = 9;
        constexpr   int QFVI_RLY_7_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_7_LLS = 0x100;
        constexpr   int QFVI_RLY_7_LLS_OFFSET = 8;
        constexpr   int QFVI_RLY_7_LLS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_7_W3 = 0x80;
        constexpr   int QFVI_RLY_7_W3_OFFSET = 7;
        constexpr   int QFVI_RLY_7_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_7_RHS1 = 0x40;
        constexpr   int QFVI_RLY_7_RHS1_OFFSET = 6;
        constexpr   int QFVI_RLY_7_RHS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_7_W2 = 0x20;
        constexpr   int QFVI_RLY_7_W2_OFFSET = 5;
        constexpr   int QFVI_RLY_7_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_7_RLS1 = 0x10;
        constexpr   int QFVI_RLY_7_RLS1_OFFSET = 4;
        constexpr   int QFVI_RLY_7_RLS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_7_W1 = 0x8;
        constexpr   int QFVI_RLY_7_W1_OFFSET = 3;
        constexpr   int QFVI_RLY_7_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_7_FH1 = 0x4;
        constexpr   int QFVI_RLY_7_FH1_OFFSET = 2;
        constexpr   int QFVI_RLY_7_FH1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_8 = 0x15d;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_8_W7 = 0x8000;
        constexpr   int QFVI_RLY_8_W7_OFFSET = 15;
        constexpr   int QFVI_RLY_8_W7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_8_HFC = 0x4000;
        constexpr   int QFVI_RLY_8_HFC_OFFSET = 14;
        constexpr   int QFVI_RLY_8_HFC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_8_W4 = 0x200;
        constexpr   int QFVI_RLY_8_W4_OFFSET = 9;
        constexpr   int QFVI_RLY_8_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_8_LLS = 0x100;
        constexpr   int QFVI_RLY_8_LLS_OFFSET = 8;
        constexpr   int QFVI_RLY_8_LLS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_8_W3 = 0x80;
        constexpr   int QFVI_RLY_8_W3_OFFSET = 7;
        constexpr   int QFVI_RLY_8_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_8_RHS1 = 0x40;
        constexpr   int QFVI_RLY_8_RHS1_OFFSET = 6;
        constexpr   int QFVI_RLY_8_RHS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_8_W2 = 0x20;
        constexpr   int QFVI_RLY_8_W2_OFFSET = 5;
        constexpr   int QFVI_RLY_8_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_8_RLS1 = 0x10;
        constexpr   int QFVI_RLY_8_RLS1_OFFSET = 4;
        constexpr   int QFVI_RLY_8_RLS1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_8_W1 = 0x8;
        constexpr   int QFVI_RLY_8_W1_OFFSET = 3;
        constexpr   int QFVI_RLY_8_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_8_FH1 = 0x4;
        constexpr   int QFVI_RLY_8_FH1_OFFSET = 2;
        constexpr   int QFVI_RLY_8_FH1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_I_SHARE_L
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_I_SHARE_L = 0x5e;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_L_CH2MSTR_WE = 0x800;
        constexpr   int QFVI_RLY_I_SHARE_L_CH2MSTR_WE_OFFSET = 11;
        constexpr   int QFVI_RLY_I_SHARE_L_CH2MSTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_L_CH2MSTR = 0x700;
        constexpr   int QFVI_RLY_I_SHARE_L_CH2MSTR_OFFSET = 8;
        constexpr   int QFVI_RLY_I_SHARE_L_CH2MSTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_L_CH3MSTR_WE = 0x80;
        constexpr   int QFVI_RLY_I_SHARE_L_CH3MSTR_WE_OFFSET = 7;
        constexpr   int QFVI_RLY_I_SHARE_L_CH3MSTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_L_CH3MSTR = 0x70;
        constexpr   int QFVI_RLY_I_SHARE_L_CH3MSTR_OFFSET = 4;
        constexpr   int QFVI_RLY_I_SHARE_L_CH3MSTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_L_CH4MSTR_WE = 0x8;
        constexpr   int QFVI_RLY_I_SHARE_L_CH4MSTR_WE_OFFSET = 3;
        constexpr   int QFVI_RLY_I_SHARE_L_CH4MSTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_L_CH4MSTR = 0x7;
        constexpr   int QFVI_RLY_I_SHARE_L_CH4MSTR_OFFSET = 0;
        constexpr   int QFVI_RLY_I_SHARE_L_CH4MSTR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_I_SHARE_H
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_I_SHARE_H = 0x15e;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_H_CH5MSTR_WE = 0x8000;
        constexpr   int QFVI_RLY_I_SHARE_H_CH5MSTR_WE_OFFSET = 15;
        constexpr   int QFVI_RLY_I_SHARE_H_CH5MSTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_H_CH5MSTR = 0x7000;
        constexpr   int QFVI_RLY_I_SHARE_H_CH5MSTR_OFFSET = 12;
        constexpr   int QFVI_RLY_I_SHARE_H_CH5MSTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_H_CH6MSTR_WE = 0x800;
        constexpr   int QFVI_RLY_I_SHARE_H_CH6MSTR_WE_OFFSET = 11;
        constexpr   int QFVI_RLY_I_SHARE_H_CH6MSTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_H_CH6MSTR = 0x700;
        constexpr   int QFVI_RLY_I_SHARE_H_CH6MSTR_OFFSET = 8;
        constexpr   int QFVI_RLY_I_SHARE_H_CH6MSTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_H_CH7MSTR_WE = 0x80;
        constexpr   int QFVI_RLY_I_SHARE_H_CH7MSTR_WE_OFFSET = 7;
        constexpr   int QFVI_RLY_I_SHARE_H_CH7MSTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_H_CH7MSTR = 0x70;
        constexpr   int QFVI_RLY_I_SHARE_H_CH7MSTR_OFFSET = 4;
        constexpr   int QFVI_RLY_I_SHARE_H_CH7MSTR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_H_CH8MSTR_WE = 0x8;
        constexpr   int QFVI_RLY_I_SHARE_H_CH8MSTR_WE_OFFSET = 3;
        constexpr   int QFVI_RLY_I_SHARE_H_CH8MSTR_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_I_SHARE_H_CH8MSTR = 0x7;
        constexpr   int QFVI_RLY_I_SHARE_H_CH8MSTR_OFFSET = 0;
        constexpr   int QFVI_RLY_I_SHARE_H_CH8MSTR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_FORCE_CAL_L_DLY
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_FORCE_CAL_L_DLY = 0x5f;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_FORCE_CAL_L_DLY_WCS5 = 0xf0;
        constexpr   int QFVI_RLY_FORCE_CAL_L_DLY_WCS5_OFFSET = 4;
        constexpr   int QFVI_RLY_FORCE_CAL_L_DLY_WCS5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_FORCE_CAL_L_DLY_W4 = 0x8;
        constexpr   int QFVI_RLY_FORCE_CAL_L_DLY_W4_OFFSET = 3;
        constexpr   int QFVI_RLY_FORCE_CAL_L_DLY_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_FORCE_CAL_L_DLY_W3 = 0x4;
        constexpr   int QFVI_RLY_FORCE_CAL_L_DLY_W3_OFFSET = 2;
        constexpr   int QFVI_RLY_FORCE_CAL_L_DLY_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_FORCE_CAL_L_DLY_W2 = 0x2;
        constexpr   int QFVI_RLY_FORCE_CAL_L_DLY_W2_OFFSET = 1;
        constexpr   int QFVI_RLY_FORCE_CAL_L_DLY_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_FORCE_CAL_L_DLY_W1 = 0x1;
        constexpr   int QFVI_RLY_FORCE_CAL_L_DLY_W1_OFFSET = 0;
        constexpr   int QFVI_RLY_FORCE_CAL_L_DLY_W1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_SHADOW_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_SHADOW_1 = 0x60;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_SHADOW_1_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_SHADOW_1_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_SHADOW_1_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_SHADOW_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_SHADOW_2 = 0x61;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_SHADOW_2_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_SHADOW_2_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_SHADOW_2_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_SHADOW_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_SHADOW_3 = 0x62;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_SHADOW_3_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_SHADOW_3_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_SHADOW_3_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_SHADOW_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_SHADOW_4 = 0x63;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_SHADOW_4_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_SHADOW_4_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_SHADOW_4_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_SHADOW_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_SHADOW_5 = 0x160;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_SHADOW_5_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_SHADOW_5_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_SHADOW_5_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_SHADOW_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_SHADOW_6 = 0x161;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_SHADOW_6_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_SHADOW_6_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_SHADOW_6_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_SHADOW_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_SHADOW_7 = 0x162;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_SHADOW_7_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_SHADOW_7_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_SHADOW_7_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_SHADOW_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_SHADOW_8 = 0x163;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_SHADOW_8_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_SHADOW_8_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_SHADOW_8_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_SMPL_CNT_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_SMPL_CNT_1 = 0x64;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_SMPL_CNT_1_SAMPLE_NUMBER = 0xffff;
        constexpr   int QFVI_FIFO_SMPL_CNT_1_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_FIFO_SMPL_CNT_1_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_SMPL_CNT_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_SMPL_CNT_2 = 0x65;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_SMPL_CNT_2_SAMPLE_NUMBER = 0xffff;
        constexpr   int QFVI_FIFO_SMPL_CNT_2_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_FIFO_SMPL_CNT_2_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_SMPL_CNT_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_SMPL_CNT_3 = 0x66;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_SMPL_CNT_3_SAMPLE_NUMBER = 0xffff;
        constexpr   int QFVI_FIFO_SMPL_CNT_3_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_FIFO_SMPL_CNT_3_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_SMPL_CNT_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_SMPL_CNT_4 = 0x67;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_SMPL_CNT_4_SAMPLE_NUMBER = 0xffff;
        constexpr   int QFVI_FIFO_SMPL_CNT_4_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_FIFO_SMPL_CNT_4_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_SMPL_CNT_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_SMPL_CNT_5 = 0x164;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_SMPL_CNT_5_SAMPLE_NUMBER = 0xffff;
        constexpr   int QFVI_FIFO_SMPL_CNT_5_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_FIFO_SMPL_CNT_5_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_SMPL_CNT_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_SMPL_CNT_6 = 0x165;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_SMPL_CNT_6_SAMPLE_NUMBER = 0xffff;
        constexpr   int QFVI_FIFO_SMPL_CNT_6_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_FIFO_SMPL_CNT_6_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_SMPL_CNT_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_SMPL_CNT_7 = 0x166;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_SMPL_CNT_7_SAMPLE_NUMBER = 0xffff;
        constexpr   int QFVI_FIFO_SMPL_CNT_7_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_FIFO_SMPL_CNT_7_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_SMPL_CNT_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_SMPL_CNT_8 = 0x167;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_SMPL_CNT_8_SAMPLE_NUMBER = 0xffff;
        constexpr   int QFVI_FIFO_SMPL_CNT_8_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_FIFO_SMPL_CNT_8_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_1 = 0x68;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_1_DATA = 0xffff;
        constexpr   int QFVI_FIFO_1_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_1_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_2 = 0x69;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_2_DATA = 0xffff;
        constexpr   int QFVI_FIFO_2_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_2_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_3 = 0x6a;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_3_DATA = 0xffff;
        constexpr   int QFVI_FIFO_3_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_3_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_4 = 0x6b;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_4_DATA = 0xffff;
        constexpr   int QFVI_FIFO_4_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_4_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_5 = 0x168;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_5_DATA = 0xffff;
        constexpr   int QFVI_FIFO_5_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_5_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_6 = 0x169;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_6_DATA = 0xffff;
        constexpr   int QFVI_FIFO_6_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_6_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_7 = 0x16a;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_7_DATA = 0xffff;
        constexpr   int QFVI_FIFO_7_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_7_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_8 = 0x16b;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_8_DATA = 0xffff;
        constexpr   int QFVI_FIFO_8_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_8_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_BST_CNT_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_BST_CNT_1 = 0x6c;
        constexpr   XDB::REG_MASK_TYPE QFVI_BST_CNT_1_COUNTER = 0xffff;
        constexpr   int QFVI_BST_CNT_1_COUNTER_OFFSET = 0;
        constexpr   int QFVI_BST_CNT_1_COUNTER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_BST_CNT_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_BST_CNT_2 = 0x6d;
        constexpr   XDB::REG_MASK_TYPE QFVI_BST_CNT_2_COUNTER = 0xffff;
        constexpr   int QFVI_BST_CNT_2_COUNTER_OFFSET = 0;
        constexpr   int QFVI_BST_CNT_2_COUNTER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_BST_CNT_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_BST_CNT_3 = 0x6e;
        constexpr   XDB::REG_MASK_TYPE QFVI_BST_CNT_3_COUNTER = 0xffff;
        constexpr   int QFVI_BST_CNT_3_COUNTER_OFFSET = 0;
        constexpr   int QFVI_BST_CNT_3_COUNTER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_BST_CNT_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_BST_CNT_4 = 0x6f;
        constexpr   XDB::REG_MASK_TYPE QFVI_BST_CNT_4_COUNTER = 0xffff;
        constexpr   int QFVI_BST_CNT_4_COUNTER_OFFSET = 0;
        constexpr   int QFVI_BST_CNT_4_COUNTER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_BST_CNT_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_BST_CNT_5 = 0x16c;
        constexpr   XDB::REG_MASK_TYPE QFVI_BST_CNT_5_COUNTER = 0xffff;
        constexpr   int QFVI_BST_CNT_5_COUNTER_OFFSET = 0;
        constexpr   int QFVI_BST_CNT_5_COUNTER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_BST_CNT_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_BST_CNT_6 = 0x16d;
        constexpr   XDB::REG_MASK_TYPE QFVI_BST_CNT_6_COUNTER = 0xffff;
        constexpr   int QFVI_BST_CNT_6_COUNTER_OFFSET = 0;
        constexpr   int QFVI_BST_CNT_6_COUNTER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_BST_CNT_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_BST_CNT_7 = 0x16e;
        constexpr   XDB::REG_MASK_TYPE QFVI_BST_CNT_7_COUNTER = 0xffff;
        constexpr   int QFVI_BST_CNT_7_COUNTER_OFFSET = 0;
        constexpr   int QFVI_BST_CNT_7_COUNTER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_BST_CNT_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_BST_CNT_8 = 0x16f;
        constexpr   XDB::REG_MASK_TYPE QFVI_BST_CNT_8_COUNTER = 0xffff;
        constexpr   int QFVI_BST_CNT_8_COUNTER_OFFSET = 0;
        constexpr   int QFVI_BST_CNT_8_COUNTER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_STAT_41
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_STAT_41 = 0x70;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_STAT_41_FIFO_OVERFLOW = 0xf000;
        constexpr   int QFVI_FIFO_STAT_41_FIFO_OVERFLOW_OFFSET = 12;
        constexpr   int QFVI_FIFO_STAT_41_FIFO_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_STAT_41_FIFO_UNDERFLOW = 0xf00;
        constexpr   int QFVI_FIFO_STAT_41_FIFO_UNDERFLOW_OFFSET = 8;
        constexpr   int QFVI_FIFO_STAT_41_FIFO_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_STAT_41_FIFO_FULL = 0xf0;
        constexpr   int QFVI_FIFO_STAT_41_FIFO_FULL_OFFSET = 4;
        constexpr   int QFVI_FIFO_STAT_41_FIFO_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_STAT_41_FIFO_EMPTY = 0xf;
        constexpr   int QFVI_FIFO_STAT_41_FIFO_EMPTY_OFFSET = 0;
        constexpr   int QFVI_FIFO_STAT_41_FIFO_EMPTY_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_STAT_85
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_STAT_85 = 0x170;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_STAT_85_FIFO_OVERFLOW = 0xf000;
        constexpr   int QFVI_FIFO_STAT_85_FIFO_OVERFLOW_OFFSET = 12;
        constexpr   int QFVI_FIFO_STAT_85_FIFO_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_STAT_85_FIFO_UNDERFLOW = 0xf00;
        constexpr   int QFVI_FIFO_STAT_85_FIFO_UNDERFLOW_OFFSET = 8;
        constexpr   int QFVI_FIFO_STAT_85_FIFO_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_STAT_85_FIFO_FULL = 0xf0;
        constexpr   int QFVI_FIFO_STAT_85_FIFO_FULL_OFFSET = 4;
        constexpr   int QFVI_FIFO_STAT_85_FIFO_FULL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_STAT_85_FIFO_EMPTY = 0xf;
        constexpr   int QFVI_FIFO_STAT_85_FIFO_EMPTY_OFFSET = 0;
        constexpr   int QFVI_FIFO_STAT_85_FIFO_EMPTY_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MEAS_STAT
        constexpr  XDB::REG_ADDR_TYPE QFVI_MEAS_STAT = 0x71;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_STAT_MEAS_TRIG_RCVD = 0xff;
        constexpr   int QFVI_MEAS_STAT_MEAS_TRIG_RCVD_OFFSET = 0;
        constexpr   int QFVI_MEAS_STAT_MEAS_TRIG_RCVD_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MEAS_GATE_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_MEAS_GATE_1 = 0x74;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_1_MEAS_MODE = 0xc000;
        constexpr   int QFVI_MEAS_GATE_1_MEAS_MODE_OFFSET = 14;
        constexpr   int QFVI_MEAS_GATE_1_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_1_W2 = 0x400;
        constexpr   int QFVI_MEAS_GATE_1_W2_OFFSET = 10;
        constexpr   int QFVI_MEAS_GATE_1_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_1_SYNC_TRIG_SEL_MEAS = 0x380;
        constexpr   int QFVI_MEAS_GATE_1_SYNC_TRIG_SEL_MEAS_OFFSET = 7;
        constexpr   int QFVI_MEAS_GATE_1_SYNC_TRIG_SEL_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_1_W1 = 0x40;
        constexpr   int QFVI_MEAS_GATE_1_W1_OFFSET = 6;
        constexpr   int QFVI_MEAS_GATE_1_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_1_M0 = 0x30;
        constexpr   int QFVI_MEAS_GATE_1_M0_OFFSET = 4;
        constexpr   int QFVI_MEAS_GATE_1_M0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_1_W0 = 0x8;
        constexpr   int QFVI_MEAS_GATE_1_W0_OFFSET = 3;
        constexpr   int QFVI_MEAS_GATE_1_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_1_SYNC_TRIG_SEL = 0x7;
        constexpr   int QFVI_MEAS_GATE_1_SYNC_TRIG_SEL_OFFSET = 0;
        constexpr   int QFVI_MEAS_GATE_1_SYNC_TRIG_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MEAS_GATE_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_MEAS_GATE_2 = 0x75;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_2_MEAS_MODE = 0xc000;
        constexpr   int QFVI_MEAS_GATE_2_MEAS_MODE_OFFSET = 14;
        constexpr   int QFVI_MEAS_GATE_2_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_2_W2 = 0x400;
        constexpr   int QFVI_MEAS_GATE_2_W2_OFFSET = 10;
        constexpr   int QFVI_MEAS_GATE_2_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_2_SYNC_TRIG_SEL_MEAS = 0x380;
        constexpr   int QFVI_MEAS_GATE_2_SYNC_TRIG_SEL_MEAS_OFFSET = 7;
        constexpr   int QFVI_MEAS_GATE_2_SYNC_TRIG_SEL_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_2_W1 = 0x40;
        constexpr   int QFVI_MEAS_GATE_2_W1_OFFSET = 6;
        constexpr   int QFVI_MEAS_GATE_2_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_2_M0 = 0x30;
        constexpr   int QFVI_MEAS_GATE_2_M0_OFFSET = 4;
        constexpr   int QFVI_MEAS_GATE_2_M0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_2_W0 = 0x8;
        constexpr   int QFVI_MEAS_GATE_2_W0_OFFSET = 3;
        constexpr   int QFVI_MEAS_GATE_2_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_2_SYNC_TRIG_SEL = 0x7;
        constexpr   int QFVI_MEAS_GATE_2_SYNC_TRIG_SEL_OFFSET = 0;
        constexpr   int QFVI_MEAS_GATE_2_SYNC_TRIG_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MEAS_GATE_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_MEAS_GATE_3 = 0x76;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_3_MEAS_MODE = 0xc000;
        constexpr   int QFVI_MEAS_GATE_3_MEAS_MODE_OFFSET = 14;
        constexpr   int QFVI_MEAS_GATE_3_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_3_W2 = 0x400;
        constexpr   int QFVI_MEAS_GATE_3_W2_OFFSET = 10;
        constexpr   int QFVI_MEAS_GATE_3_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_3_SYNC_TRIG_SEL_MEAS = 0x380;
        constexpr   int QFVI_MEAS_GATE_3_SYNC_TRIG_SEL_MEAS_OFFSET = 7;
        constexpr   int QFVI_MEAS_GATE_3_SYNC_TRIG_SEL_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_3_W1 = 0x40;
        constexpr   int QFVI_MEAS_GATE_3_W1_OFFSET = 6;
        constexpr   int QFVI_MEAS_GATE_3_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_3_M0 = 0x30;
        constexpr   int QFVI_MEAS_GATE_3_M0_OFFSET = 4;
        constexpr   int QFVI_MEAS_GATE_3_M0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_3_W0 = 0x8;
        constexpr   int QFVI_MEAS_GATE_3_W0_OFFSET = 3;
        constexpr   int QFVI_MEAS_GATE_3_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_3_SYNC_TRIG_SEL = 0x7;
        constexpr   int QFVI_MEAS_GATE_3_SYNC_TRIG_SEL_OFFSET = 0;
        constexpr   int QFVI_MEAS_GATE_3_SYNC_TRIG_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MEAS_GATE_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_MEAS_GATE_4 = 0x77;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_4_MEAS_MODE = 0xc000;
        constexpr   int QFVI_MEAS_GATE_4_MEAS_MODE_OFFSET = 14;
        constexpr   int QFVI_MEAS_GATE_4_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_4_W2 = 0x400;
        constexpr   int QFVI_MEAS_GATE_4_W2_OFFSET = 10;
        constexpr   int QFVI_MEAS_GATE_4_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_4_SYNC_TRIG_SEL_MEAS = 0x380;
        constexpr   int QFVI_MEAS_GATE_4_SYNC_TRIG_SEL_MEAS_OFFSET = 7;
        constexpr   int QFVI_MEAS_GATE_4_SYNC_TRIG_SEL_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_4_W1 = 0x40;
        constexpr   int QFVI_MEAS_GATE_4_W1_OFFSET = 6;
        constexpr   int QFVI_MEAS_GATE_4_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_4_M0 = 0x30;
        constexpr   int QFVI_MEAS_GATE_4_M0_OFFSET = 4;
        constexpr   int QFVI_MEAS_GATE_4_M0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_4_W0 = 0x8;
        constexpr   int QFVI_MEAS_GATE_4_W0_OFFSET = 3;
        constexpr   int QFVI_MEAS_GATE_4_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_4_SYNC_TRIG_SEL = 0x7;
        constexpr   int QFVI_MEAS_GATE_4_SYNC_TRIG_SEL_OFFSET = 0;
        constexpr   int QFVI_MEAS_GATE_4_SYNC_TRIG_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MEAS_GATE_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_MEAS_GATE_5 = 0x174;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_5_MEAS_MODE = 0xc000;
        constexpr   int QFVI_MEAS_GATE_5_MEAS_MODE_OFFSET = 14;
        constexpr   int QFVI_MEAS_GATE_5_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_5_W2 = 0x400;
        constexpr   int QFVI_MEAS_GATE_5_W2_OFFSET = 10;
        constexpr   int QFVI_MEAS_GATE_5_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_5_SYNC_TRIG_SEL_MEAS = 0x380;
        constexpr   int QFVI_MEAS_GATE_5_SYNC_TRIG_SEL_MEAS_OFFSET = 7;
        constexpr   int QFVI_MEAS_GATE_5_SYNC_TRIG_SEL_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_5_W1 = 0x40;
        constexpr   int QFVI_MEAS_GATE_5_W1_OFFSET = 6;
        constexpr   int QFVI_MEAS_GATE_5_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_5_M0 = 0x30;
        constexpr   int QFVI_MEAS_GATE_5_M0_OFFSET = 4;
        constexpr   int QFVI_MEAS_GATE_5_M0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_5_W0 = 0x8;
        constexpr   int QFVI_MEAS_GATE_5_W0_OFFSET = 3;
        constexpr   int QFVI_MEAS_GATE_5_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_5_SYNC_TRIG_SEL = 0x7;
        constexpr   int QFVI_MEAS_GATE_5_SYNC_TRIG_SEL_OFFSET = 0;
        constexpr   int QFVI_MEAS_GATE_5_SYNC_TRIG_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MEAS_GATE_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_MEAS_GATE_6 = 0x175;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_6_MEAS_MODE = 0xc000;
        constexpr   int QFVI_MEAS_GATE_6_MEAS_MODE_OFFSET = 14;
        constexpr   int QFVI_MEAS_GATE_6_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_6_W2 = 0x400;
        constexpr   int QFVI_MEAS_GATE_6_W2_OFFSET = 10;
        constexpr   int QFVI_MEAS_GATE_6_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_6_SYNC_TRIG_SEL_MEAS = 0x380;
        constexpr   int QFVI_MEAS_GATE_6_SYNC_TRIG_SEL_MEAS_OFFSET = 7;
        constexpr   int QFVI_MEAS_GATE_6_SYNC_TRIG_SEL_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_6_W1 = 0x40;
        constexpr   int QFVI_MEAS_GATE_6_W1_OFFSET = 6;
        constexpr   int QFVI_MEAS_GATE_6_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_6_M0 = 0x30;
        constexpr   int QFVI_MEAS_GATE_6_M0_OFFSET = 4;
        constexpr   int QFVI_MEAS_GATE_6_M0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_6_W0 = 0x8;
        constexpr   int QFVI_MEAS_GATE_6_W0_OFFSET = 3;
        constexpr   int QFVI_MEAS_GATE_6_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_6_SYNC_TRIG_SEL = 0x7;
        constexpr   int QFVI_MEAS_GATE_6_SYNC_TRIG_SEL_OFFSET = 0;
        constexpr   int QFVI_MEAS_GATE_6_SYNC_TRIG_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MEAS_GATE_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_MEAS_GATE_7 = 0x176;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_7_MEAS_MODE = 0xc000;
        constexpr   int QFVI_MEAS_GATE_7_MEAS_MODE_OFFSET = 14;
        constexpr   int QFVI_MEAS_GATE_7_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_7_W2 = 0x400;
        constexpr   int QFVI_MEAS_GATE_7_W2_OFFSET = 10;
        constexpr   int QFVI_MEAS_GATE_7_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_7_SYNC_TRIG_SEL_MEAS = 0x380;
        constexpr   int QFVI_MEAS_GATE_7_SYNC_TRIG_SEL_MEAS_OFFSET = 7;
        constexpr   int QFVI_MEAS_GATE_7_SYNC_TRIG_SEL_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_7_W1 = 0x40;
        constexpr   int QFVI_MEAS_GATE_7_W1_OFFSET = 6;
        constexpr   int QFVI_MEAS_GATE_7_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_7_M0 = 0x30;
        constexpr   int QFVI_MEAS_GATE_7_M0_OFFSET = 4;
        constexpr   int QFVI_MEAS_GATE_7_M0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_7_W0 = 0x8;
        constexpr   int QFVI_MEAS_GATE_7_W0_OFFSET = 3;
        constexpr   int QFVI_MEAS_GATE_7_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_7_SYNC_TRIG_SEL = 0x7;
        constexpr   int QFVI_MEAS_GATE_7_SYNC_TRIG_SEL_OFFSET = 0;
        constexpr   int QFVI_MEAS_GATE_7_SYNC_TRIG_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MEAS_GATE_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_MEAS_GATE_8 = 0x177;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_8_MEAS_MODE = 0xc000;
        constexpr   int QFVI_MEAS_GATE_8_MEAS_MODE_OFFSET = 14;
        constexpr   int QFVI_MEAS_GATE_8_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_8_W2 = 0x400;
        constexpr   int QFVI_MEAS_GATE_8_W2_OFFSET = 10;
        constexpr   int QFVI_MEAS_GATE_8_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_8_SYNC_TRIG_SEL_MEAS = 0x380;
        constexpr   int QFVI_MEAS_GATE_8_SYNC_TRIG_SEL_MEAS_OFFSET = 7;
        constexpr   int QFVI_MEAS_GATE_8_SYNC_TRIG_SEL_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_8_W1 = 0x40;
        constexpr   int QFVI_MEAS_GATE_8_W1_OFFSET = 6;
        constexpr   int QFVI_MEAS_GATE_8_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_8_M0 = 0x30;
        constexpr   int QFVI_MEAS_GATE_8_M0_OFFSET = 4;
        constexpr   int QFVI_MEAS_GATE_8_M0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_8_W0 = 0x8;
        constexpr   int QFVI_MEAS_GATE_8_W0_OFFSET = 3;
        constexpr   int QFVI_MEAS_GATE_8_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MEAS_GATE_8_SYNC_TRIG_SEL = 0x7;
        constexpr   int QFVI_MEAS_GATE_8_SYNC_TRIG_SEL_OFFSET = 0;
        constexpr   int QFVI_MEAS_GATE_8_SYNC_TRIG_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_LO_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_LO_1 = 0x78;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_LO_1_GON_TIME = 0xffff;
        constexpr   int QFVI_GATE_TIME_LO_1_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_LO_1_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_LO_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_LO_2 = 0x79;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_LO_2_GON_TIME = 0xffff;
        constexpr   int QFVI_GATE_TIME_LO_2_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_LO_2_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_LO_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_LO_3 = 0x7a;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_LO_3_GON_TIME = 0xffff;
        constexpr   int QFVI_GATE_TIME_LO_3_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_LO_3_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_LO_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_LO_4 = 0x7b;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_LO_4_GON_TIME = 0xffff;
        constexpr   int QFVI_GATE_TIME_LO_4_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_LO_4_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_LO_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_LO_5 = 0x178;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_LO_5_GON_TIME = 0xffff;
        constexpr   int QFVI_GATE_TIME_LO_5_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_LO_5_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_LO_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_LO_6 = 0x179;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_LO_6_GON_TIME = 0xffff;
        constexpr   int QFVI_GATE_TIME_LO_6_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_LO_6_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_LO_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_LO_7 = 0x17a;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_LO_7_GON_TIME = 0xffff;
        constexpr   int QFVI_GATE_TIME_LO_7_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_LO_7_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_LO_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_LO_8 = 0x17b;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_LO_8_GON_TIME = 0xffff;
        constexpr   int QFVI_GATE_TIME_LO_8_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_LO_8_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_HI_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_HI_1 = 0x7c;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_1_W0 = 0x80;
        constexpr   int QFVI_GATE_TIME_HI_1_W0_OFFSET = 7;
        constexpr   int QFVI_GATE_TIME_HI_1_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_1_GON_TIME = 0x7f;
        constexpr   int QFVI_GATE_TIME_HI_1_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_HI_1_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_HI_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_HI_2 = 0x7d;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_2_W0 = 0x80;
        constexpr   int QFVI_GATE_TIME_HI_2_W0_OFFSET = 7;
        constexpr   int QFVI_GATE_TIME_HI_2_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_2_GON_TIME = 0x7f;
        constexpr   int QFVI_GATE_TIME_HI_2_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_HI_2_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_HI_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_HI_3 = 0x7e;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_3_W0 = 0x80;
        constexpr   int QFVI_GATE_TIME_HI_3_W0_OFFSET = 7;
        constexpr   int QFVI_GATE_TIME_HI_3_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_3_GON_TIME = 0x7f;
        constexpr   int QFVI_GATE_TIME_HI_3_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_HI_3_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_HI_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_HI_4 = 0x7f;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_4_W0 = 0x80;
        constexpr   int QFVI_GATE_TIME_HI_4_W0_OFFSET = 7;
        constexpr   int QFVI_GATE_TIME_HI_4_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_4_GON_TIME = 0x7f;
        constexpr   int QFVI_GATE_TIME_HI_4_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_HI_4_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_HI_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_HI_5 = 0x17c;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_5_W0 = 0x80;
        constexpr   int QFVI_GATE_TIME_HI_5_W0_OFFSET = 7;
        constexpr   int QFVI_GATE_TIME_HI_5_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_5_GON_TIME = 0x7f;
        constexpr   int QFVI_GATE_TIME_HI_5_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_HI_5_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_HI_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_HI_6 = 0x17d;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_6_W0 = 0x80;
        constexpr   int QFVI_GATE_TIME_HI_6_W0_OFFSET = 7;
        constexpr   int QFVI_GATE_TIME_HI_6_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_6_GON_TIME = 0x7f;
        constexpr   int QFVI_GATE_TIME_HI_6_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_HI_6_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_HI_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_HI_7 = 0x17e;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_7_W0 = 0x80;
        constexpr   int QFVI_GATE_TIME_HI_7_W0_OFFSET = 7;
        constexpr   int QFVI_GATE_TIME_HI_7_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_7_GON_TIME = 0x7f;
        constexpr   int QFVI_GATE_TIME_HI_7_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_HI_7_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_TIME_HI_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_TIME_HI_8 = 0x17f;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_8_W0 = 0x80;
        constexpr   int QFVI_GATE_TIME_HI_8_W0_OFFSET = 7;
        constexpr   int QFVI_GATE_TIME_HI_8_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_TIME_HI_8_GON_TIME = 0x7f;
        constexpr   int QFVI_GATE_TIME_HI_8_GON_TIME_OFFSET = 0;
        constexpr   int QFVI_GATE_TIME_HI_8_GON_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_WR_DATA_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_WR_DATA_1 = 0x80;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_WR_DATA_1_DATA = 0xffff;
        constexpr   int QFVI_FIFO_WR_DATA_1_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_WR_DATA_1_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_WR_DATA_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_WR_DATA_2 = 0x81;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_WR_DATA_2_DATA = 0xffff;
        constexpr   int QFVI_FIFO_WR_DATA_2_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_WR_DATA_2_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_WR_DATA_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_WR_DATA_3 = 0x82;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_WR_DATA_3_DATA = 0xffff;
        constexpr   int QFVI_FIFO_WR_DATA_3_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_WR_DATA_3_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_WR_DATA_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_WR_DATA_4 = 0x83;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_WR_DATA_4_DATA = 0xffff;
        constexpr   int QFVI_FIFO_WR_DATA_4_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_WR_DATA_4_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_WR_DATA_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_WR_DATA_5 = 0x180;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_WR_DATA_5_DATA = 0xffff;
        constexpr   int QFVI_FIFO_WR_DATA_5_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_WR_DATA_5_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_WR_DATA_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_WR_DATA_6 = 0x181;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_WR_DATA_6_DATA = 0xffff;
        constexpr   int QFVI_FIFO_WR_DATA_6_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_WR_DATA_6_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_WR_DATA_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_WR_DATA_7 = 0x182;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_WR_DATA_7_DATA = 0xffff;
        constexpr   int QFVI_FIFO_WR_DATA_7_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_WR_DATA_7_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_WR_DATA_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_WR_DATA_8 = 0x183;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_WR_DATA_8_DATA = 0xffff;
        constexpr   int QFVI_FIFO_WR_DATA_8_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_WR_DATA_8_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CHAN_RW_STAT_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_CHAN_RW_STAT_1 = 0x84;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_1_CHAN_WR_REQ_MEAS = 0xff00;
        constexpr   int QFVI_CHAN_RW_STAT_1_CHAN_WR_REQ_MEAS_OFFSET = 8;
        constexpr   int QFVI_CHAN_RW_STAT_1_CHAN_WR_REQ_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_1_MEAS_TRIG_RCVD = 0xff;
        constexpr   int QFVI_CHAN_RW_STAT_1_MEAS_TRIG_RCVD_OFFSET = 0;
        constexpr   int QFVI_CHAN_RW_STAT_1_MEAS_TRIG_RCVD_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CHAN_RW_STAT_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_CHAN_RW_STAT_2 = 0x85;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_2_CHAN_WR_REQ_MEAS = 0xff00;
        constexpr   int QFVI_CHAN_RW_STAT_2_CHAN_WR_REQ_MEAS_OFFSET = 8;
        constexpr   int QFVI_CHAN_RW_STAT_2_CHAN_WR_REQ_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_2_MEAS_TRIG_RCVD = 0xff;
        constexpr   int QFVI_CHAN_RW_STAT_2_MEAS_TRIG_RCVD_OFFSET = 0;
        constexpr   int QFVI_CHAN_RW_STAT_2_MEAS_TRIG_RCVD_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CHAN_RW_STAT_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_CHAN_RW_STAT_3 = 0x86;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_3_CHAN_WR_REQ_MEAS = 0xff00;
        constexpr   int QFVI_CHAN_RW_STAT_3_CHAN_WR_REQ_MEAS_OFFSET = 8;
        constexpr   int QFVI_CHAN_RW_STAT_3_CHAN_WR_REQ_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_3_MEAS_TRIG_RCVD = 0xff;
        constexpr   int QFVI_CHAN_RW_STAT_3_MEAS_TRIG_RCVD_OFFSET = 0;
        constexpr   int QFVI_CHAN_RW_STAT_3_MEAS_TRIG_RCVD_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CHAN_RW_STAT_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_CHAN_RW_STAT_4 = 0x87;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_4_CHAN_WR_REQ_MEAS = 0xff00;
        constexpr   int QFVI_CHAN_RW_STAT_4_CHAN_WR_REQ_MEAS_OFFSET = 8;
        constexpr   int QFVI_CHAN_RW_STAT_4_CHAN_WR_REQ_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_4_MEAS_TRIG_RCVD = 0xff;
        constexpr   int QFVI_CHAN_RW_STAT_4_MEAS_TRIG_RCVD_OFFSET = 0;
        constexpr   int QFVI_CHAN_RW_STAT_4_MEAS_TRIG_RCVD_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CHAN_RW_STAT_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_CHAN_RW_STAT_5 = 0x184;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_5_CHAN_WR_REQ_MEAS = 0xff00;
        constexpr   int QFVI_CHAN_RW_STAT_5_CHAN_WR_REQ_MEAS_OFFSET = 8;
        constexpr   int QFVI_CHAN_RW_STAT_5_CHAN_WR_REQ_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_5_MEAS_TRIG_RCVD = 0xff;
        constexpr   int QFVI_CHAN_RW_STAT_5_MEAS_TRIG_RCVD_OFFSET = 0;
        constexpr   int QFVI_CHAN_RW_STAT_5_MEAS_TRIG_RCVD_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CHAN_RW_STAT_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_CHAN_RW_STAT_6 = 0x185;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_6_CHAN_WR_REQ_MEAS = 0xff00;
        constexpr   int QFVI_CHAN_RW_STAT_6_CHAN_WR_REQ_MEAS_OFFSET = 8;
        constexpr   int QFVI_CHAN_RW_STAT_6_CHAN_WR_REQ_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_6_MEAS_TRIG_RCVD = 0xff;
        constexpr   int QFVI_CHAN_RW_STAT_6_MEAS_TRIG_RCVD_OFFSET = 0;
        constexpr   int QFVI_CHAN_RW_STAT_6_MEAS_TRIG_RCVD_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CHAN_RW_STAT_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_CHAN_RW_STAT_7 = 0x186;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_7_CHAN_WR_REQ_MEAS = 0xff00;
        constexpr   int QFVI_CHAN_RW_STAT_7_CHAN_WR_REQ_MEAS_OFFSET = 8;
        constexpr   int QFVI_CHAN_RW_STAT_7_CHAN_WR_REQ_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_7_MEAS_TRIG_RCVD = 0xff;
        constexpr   int QFVI_CHAN_RW_STAT_7_MEAS_TRIG_RCVD_OFFSET = 0;
        constexpr   int QFVI_CHAN_RW_STAT_7_MEAS_TRIG_RCVD_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CHAN_RW_STAT_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_CHAN_RW_STAT_8 = 0x187;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_8_CHAN_WR_REQ_MEAS = 0xff00;
        constexpr   int QFVI_CHAN_RW_STAT_8_CHAN_WR_REQ_MEAS_OFFSET = 8;
        constexpr   int QFVI_CHAN_RW_STAT_8_CHAN_WR_REQ_MEAS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CHAN_RW_STAT_8_MEAS_TRIG_RCVD = 0xff;
        constexpr   int QFVI_CHAN_RW_STAT_8_MEAS_TRIG_RCVD_OFFSET = 0;
        constexpr   int QFVI_CHAN_RW_STAT_8_MEAS_TRIG_RCVD_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_RLY_LF_CAL_DELAY
        constexpr  XDB::REG_ADDR_TYPE QFVI_RLY_LF_CAL_DELAY = 0x89;
        constexpr   XDB::REG_MASK_TYPE QFVI_RLY_LF_CAL_DELAY_DELAY = 0xffff;
        constexpr   int QFVI_RLY_LF_CAL_DELAY_DELAY_OFFSET = 0;
        constexpr   int QFVI_RLY_LF_CAL_DELAY_DELAY_RESET = 0x5161;
        // Definitions for Big_Address_rev0::QFVI_TEST_REG
        constexpr  XDB::REG_ADDR_TYPE QFVI_TEST_REG = 0x8e;
        constexpr   XDB::REG_MASK_TYPE QFVI_TEST_REG_DATA = 0xffff;
        constexpr   int QFVI_TEST_REG_DATA_OFFSET = 0;
        constexpr   int QFVI_TEST_REG_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_ANY_REG
        constexpr  XDB::REG_ADDR_TYPE QFVI_ANY_REG = 0x8f;
        constexpr   XDB::REG_MASK_TYPE QFVI_ANY_REG_DATA = 0xffff;
        constexpr   int QFVI_ANY_REG_DATA_OFFSET = 0;
        constexpr   int QFVI_ANY_REG_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_00
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_00 = 0x90;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_00_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_00_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_00_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_01
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_01 = 0x91;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_01_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_01_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_01_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_02
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_02 = 0x92;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_02_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_02_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_02_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_03
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_03 = 0x93;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_03_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_03_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_03_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_10
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_10 = 0x94;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_10_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_10_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_10_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_11
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_11 = 0x95;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_11_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_11_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_11_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_12
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_12 = 0x96;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_12_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_12_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_12_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_13
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_13 = 0x97;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_13_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_13_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_13_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_20
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_20 = 0x98;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_20_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_20_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_20_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_21
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_21 = 0x99;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_21_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_21_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_21_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_22
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_22 = 0x9a;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_22_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_22_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_22_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_23
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_23 = 0x9b;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_23_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_23_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_23_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_30
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_30 = 0x9c;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_30_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_30_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_30_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_31
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_31 = 0x9d;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_31_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_31_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_31_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_32
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_32 = 0x9e;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_32_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_32_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_32_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_33
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_33 = 0x9f;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_33_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_33_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_33_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_40
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_40 = 0x190;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_40_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_40_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_40_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_41
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_41 = 0x191;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_41_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_41_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_41_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_42
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_42 = 0x192;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_42_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_42_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_42_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_43
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_43 = 0x193;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_43_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_43_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_43_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_50
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_50 = 0x194;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_50_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_50_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_50_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_51
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_51 = 0x195;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_51_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_51_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_51_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_52
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_52 = 0x196;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_52_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_52_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_52_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_53
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_53 = 0x197;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_53_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_53_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_53_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_60
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_60 = 0x198;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_60_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_60_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_60_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_61
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_61 = 0x199;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_61_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_61_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_61_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_62
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_62 = 0x19a;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_62_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_62_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_62_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_63
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_63 = 0x19b;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_63_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_63_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_63_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_70
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_70 = 0x19c;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_70_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_70_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_70_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_71
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_71 = 0x19d;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_71_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_71_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_71_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_72
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_72 = 0x19e;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_72_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_72_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_72_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_DEBUG_REG_73
        constexpr  XDB::REG_ADDR_TYPE QFVI_DEBUG_REG_73 = 0x19f;
        constexpr   XDB::REG_MASK_TYPE QFVI_DEBUG_REG_73_DATA = 0xffff;
        constexpr   int QFVI_DEBUG_REG_73_DATA_OFFSET = 0;
        constexpr   int QFVI_DEBUG_REG_73_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_REV_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_REV_1 = 0x10;
        constexpr   XDB::REG_MASK_TYPE QFVI_REV_1_CPLD_REV = 0xff80;
        constexpr   int QFVI_REV_1_CPLD_REV_OFFSET = 7;
        constexpr   int QFVI_REV_1_CPLD_REV_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_REV_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_REV_2 = 0x20;
        constexpr   XDB::REG_MASK_TYPE QFVI_REV_2_CPLD_REV = 0xff80;
        constexpr   int QFVI_REV_2_CPLD_REV_OFFSET = 7;
        constexpr   int QFVI_REV_2_CPLD_REV_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_REV_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_REV_3 = 0x30;
        constexpr   XDB::REG_MASK_TYPE QFVI_REV_3_CPLD_REV = 0xff80;
        constexpr   int QFVI_REV_3_CPLD_REV_OFFSET = 7;
        constexpr   int QFVI_REV_3_CPLD_REV_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_REV_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_REV_4 = 0x40;
        constexpr   XDB::REG_MASK_TYPE QFVI_REV_4_CPLD_REV = 0xff80;
        constexpr   int QFVI_REV_4_CPLD_REV_OFFSET = 7;
        constexpr   int QFVI_REV_4_CPLD_REV_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_REV_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_REV_5 = 0x110;
        constexpr   XDB::REG_MASK_TYPE QFVI_REV_5_CPLD_REV = 0xff80;
        constexpr   int QFVI_REV_5_CPLD_REV_OFFSET = 7;
        constexpr   int QFVI_REV_5_CPLD_REV_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_REV_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_REV_6 = 0x120;
        constexpr   XDB::REG_MASK_TYPE QFVI_REV_6_CPLD_REV = 0xff80;
        constexpr   int QFVI_REV_6_CPLD_REV_OFFSET = 7;
        constexpr   int QFVI_REV_6_CPLD_REV_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_REV_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_REV_7 = 0x130;
        constexpr   XDB::REG_MASK_TYPE QFVI_REV_7_CPLD_REV = 0xff80;
        constexpr   int QFVI_REV_7_CPLD_REV_OFFSET = 7;
        constexpr   int QFVI_REV_7_CPLD_REV_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_REV_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_REV_8 = 0x140;
        constexpr   XDB::REG_MASK_TYPE QFVI_REV_8_CPLD_REV = 0xff80;
        constexpr   int QFVI_REV_8_CPLD_REV_OFFSET = 7;
        constexpr   int QFVI_REV_8_CPLD_REV_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CSR1_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR1_1 = 0x11;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_1_SM = 0x8000;
        constexpr   int QFVI_CSR1_1_SM_OFFSET = 15;
        constexpr   int QFVI_CSR1_1_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_1_SMPL_STAT = 0x4000;
        constexpr   int QFVI_CSR1_1_SMPL_STAT_OFFSET = 14;
        constexpr   int QFVI_CSR1_1_SMPL_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_1_MEAS_ERR = 0x3000;
        constexpr   int QFVI_CSR1_1_MEAS_ERR_OFFSET = 12;
        constexpr   int QFVI_CSR1_1_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_1_WE_CLT = 0x800;
        constexpr   int QFVI_CSR1_1_WE_CLT_OFFSET = 11;
        constexpr   int QFVI_CSR1_1_WE_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_1_CLT = 0x400;
        constexpr   int QFVI_CSR1_1_CLT_OFFSET = 10;
        constexpr   int QFVI_CSR1_1_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_1_GAET_STAT = 0x100;
        constexpr   int QFVI_CSR1_1_GAET_STAT_OFFSET = 8;
        constexpr   int QFVI_CSR1_1_GAET_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_1_WATCHDOG_SM = 0xe0;
        constexpr   int QFVI_CSR1_1_WATCHDOG_SM_OFFSET = 5;
        constexpr   int QFVI_CSR1_1_WATCHDOG_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_1_WD_ERR = 0x18;
        constexpr   int QFVI_CSR1_1_WD_ERR_OFFSET = 3;
        constexpr   int QFVI_CSR1_1_WD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_1_CLMP_ERR = 0x6;
        constexpr   int QFVI_CSR1_1_CLMP_ERR_OFFSET = 1;
        constexpr   int QFVI_CSR1_1_CLMP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_1_RST = 0x1;
        constexpr   int QFVI_CSR1_1_RST_OFFSET = 0;
        constexpr   int QFVI_CSR1_1_RST_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CSR1_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR1_2 = 0x21;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_2_SM = 0x8000;
        constexpr   int QFVI_CSR1_2_SM_OFFSET = 15;
        constexpr   int QFVI_CSR1_2_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_2_SMPL_STAT = 0x4000;
        constexpr   int QFVI_CSR1_2_SMPL_STAT_OFFSET = 14;
        constexpr   int QFVI_CSR1_2_SMPL_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_2_MEAS_ERR = 0x3000;
        constexpr   int QFVI_CSR1_2_MEAS_ERR_OFFSET = 12;
        constexpr   int QFVI_CSR1_2_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_2_WE_CLT = 0x800;
        constexpr   int QFVI_CSR1_2_WE_CLT_OFFSET = 11;
        constexpr   int QFVI_CSR1_2_WE_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_2_CLT = 0x400;
        constexpr   int QFVI_CSR1_2_CLT_OFFSET = 10;
        constexpr   int QFVI_CSR1_2_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_2_GAET_STAT = 0x100;
        constexpr   int QFVI_CSR1_2_GAET_STAT_OFFSET = 8;
        constexpr   int QFVI_CSR1_2_GAET_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_2_WATCHDOG_SM = 0xe0;
        constexpr   int QFVI_CSR1_2_WATCHDOG_SM_OFFSET = 5;
        constexpr   int QFVI_CSR1_2_WATCHDOG_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_2_WD_ERR = 0x18;
        constexpr   int QFVI_CSR1_2_WD_ERR_OFFSET = 3;
        constexpr   int QFVI_CSR1_2_WD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_2_CLMP_ERR = 0x6;
        constexpr   int QFVI_CSR1_2_CLMP_ERR_OFFSET = 1;
        constexpr   int QFVI_CSR1_2_CLMP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_2_RST = 0x1;
        constexpr   int QFVI_CSR1_2_RST_OFFSET = 0;
        constexpr   int QFVI_CSR1_2_RST_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CSR1_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR1_3 = 0x31;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_3_SM = 0x8000;
        constexpr   int QFVI_CSR1_3_SM_OFFSET = 15;
        constexpr   int QFVI_CSR1_3_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_3_SMPL_STAT = 0x4000;
        constexpr   int QFVI_CSR1_3_SMPL_STAT_OFFSET = 14;
        constexpr   int QFVI_CSR1_3_SMPL_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_3_MEAS_ERR = 0x3000;
        constexpr   int QFVI_CSR1_3_MEAS_ERR_OFFSET = 12;
        constexpr   int QFVI_CSR1_3_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_3_WE_CLT = 0x800;
        constexpr   int QFVI_CSR1_3_WE_CLT_OFFSET = 11;
        constexpr   int QFVI_CSR1_3_WE_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_3_CLT = 0x400;
        constexpr   int QFVI_CSR1_3_CLT_OFFSET = 10;
        constexpr   int QFVI_CSR1_3_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_3_GAET_STAT = 0x100;
        constexpr   int QFVI_CSR1_3_GAET_STAT_OFFSET = 8;
        constexpr   int QFVI_CSR1_3_GAET_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_3_WATCHDOG_SM = 0xe0;
        constexpr   int QFVI_CSR1_3_WATCHDOG_SM_OFFSET = 5;
        constexpr   int QFVI_CSR1_3_WATCHDOG_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_3_WD_ERR = 0x18;
        constexpr   int QFVI_CSR1_3_WD_ERR_OFFSET = 3;
        constexpr   int QFVI_CSR1_3_WD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_3_CLMP_ERR = 0x6;
        constexpr   int QFVI_CSR1_3_CLMP_ERR_OFFSET = 1;
        constexpr   int QFVI_CSR1_3_CLMP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_3_RST = 0x1;
        constexpr   int QFVI_CSR1_3_RST_OFFSET = 0;
        constexpr   int QFVI_CSR1_3_RST_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CSR1_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR1_4 = 0x41;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_4_SM = 0x8000;
        constexpr   int QFVI_CSR1_4_SM_OFFSET = 15;
        constexpr   int QFVI_CSR1_4_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_4_SMPL_STAT = 0x4000;
        constexpr   int QFVI_CSR1_4_SMPL_STAT_OFFSET = 14;
        constexpr   int QFVI_CSR1_4_SMPL_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_4_MEAS_ERR = 0x3000;
        constexpr   int QFVI_CSR1_4_MEAS_ERR_OFFSET = 12;
        constexpr   int QFVI_CSR1_4_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_4_WE_CLT = 0x800;
        constexpr   int QFVI_CSR1_4_WE_CLT_OFFSET = 11;
        constexpr   int QFVI_CSR1_4_WE_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_4_CLT = 0x400;
        constexpr   int QFVI_CSR1_4_CLT_OFFSET = 10;
        constexpr   int QFVI_CSR1_4_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_4_GAET_STAT = 0x100;
        constexpr   int QFVI_CSR1_4_GAET_STAT_OFFSET = 8;
        constexpr   int QFVI_CSR1_4_GAET_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_4_WATCHDOG_SM = 0xe0;
        constexpr   int QFVI_CSR1_4_WATCHDOG_SM_OFFSET = 5;
        constexpr   int QFVI_CSR1_4_WATCHDOG_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_4_WD_ERR = 0x18;
        constexpr   int QFVI_CSR1_4_WD_ERR_OFFSET = 3;
        constexpr   int QFVI_CSR1_4_WD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_4_CLMP_ERR = 0x6;
        constexpr   int QFVI_CSR1_4_CLMP_ERR_OFFSET = 1;
        constexpr   int QFVI_CSR1_4_CLMP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_4_RST = 0x1;
        constexpr   int QFVI_CSR1_4_RST_OFFSET = 0;
        constexpr   int QFVI_CSR1_4_RST_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CSR1_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR1_5 = 0x111;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_5_SM = 0x8000;
        constexpr   int QFVI_CSR1_5_SM_OFFSET = 15;
        constexpr   int QFVI_CSR1_5_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_5_SMPL_STAT = 0x4000;
        constexpr   int QFVI_CSR1_5_SMPL_STAT_OFFSET = 14;
        constexpr   int QFVI_CSR1_5_SMPL_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_5_MEAS_ERR = 0x3000;
        constexpr   int QFVI_CSR1_5_MEAS_ERR_OFFSET = 12;
        constexpr   int QFVI_CSR1_5_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_5_WE_CLT = 0x800;
        constexpr   int QFVI_CSR1_5_WE_CLT_OFFSET = 11;
        constexpr   int QFVI_CSR1_5_WE_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_5_CLT = 0x400;
        constexpr   int QFVI_CSR1_5_CLT_OFFSET = 10;
        constexpr   int QFVI_CSR1_5_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_5_GAET_STAT = 0x100;
        constexpr   int QFVI_CSR1_5_GAET_STAT_OFFSET = 8;
        constexpr   int QFVI_CSR1_5_GAET_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_5_WATCHDOG_SM = 0xe0;
        constexpr   int QFVI_CSR1_5_WATCHDOG_SM_OFFSET = 5;
        constexpr   int QFVI_CSR1_5_WATCHDOG_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_5_WD_ERR = 0x18;
        constexpr   int QFVI_CSR1_5_WD_ERR_OFFSET = 3;
        constexpr   int QFVI_CSR1_5_WD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_5_CLMP_ERR = 0x6;
        constexpr   int QFVI_CSR1_5_CLMP_ERR_OFFSET = 1;
        constexpr   int QFVI_CSR1_5_CLMP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_5_RST = 0x1;
        constexpr   int QFVI_CSR1_5_RST_OFFSET = 0;
        constexpr   int QFVI_CSR1_5_RST_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CSR1_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR1_6 = 0x121;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_6_SM = 0x8000;
        constexpr   int QFVI_CSR1_6_SM_OFFSET = 15;
        constexpr   int QFVI_CSR1_6_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_6_SMPL_STAT = 0x4000;
        constexpr   int QFVI_CSR1_6_SMPL_STAT_OFFSET = 14;
        constexpr   int QFVI_CSR1_6_SMPL_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_6_MEAS_ERR = 0x3000;
        constexpr   int QFVI_CSR1_6_MEAS_ERR_OFFSET = 12;
        constexpr   int QFVI_CSR1_6_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_6_WE_CLT = 0x800;
        constexpr   int QFVI_CSR1_6_WE_CLT_OFFSET = 11;
        constexpr   int QFVI_CSR1_6_WE_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_6_CLT = 0x400;
        constexpr   int QFVI_CSR1_6_CLT_OFFSET = 10;
        constexpr   int QFVI_CSR1_6_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_6_GAET_STAT = 0x100;
        constexpr   int QFVI_CSR1_6_GAET_STAT_OFFSET = 8;
        constexpr   int QFVI_CSR1_6_GAET_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_6_WATCHDOG_SM = 0xe0;
        constexpr   int QFVI_CSR1_6_WATCHDOG_SM_OFFSET = 5;
        constexpr   int QFVI_CSR1_6_WATCHDOG_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_6_WD_ERR = 0x18;
        constexpr   int QFVI_CSR1_6_WD_ERR_OFFSET = 3;
        constexpr   int QFVI_CSR1_6_WD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_6_CLMP_ERR = 0x6;
        constexpr   int QFVI_CSR1_6_CLMP_ERR_OFFSET = 1;
        constexpr   int QFVI_CSR1_6_CLMP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_6_RST = 0x1;
        constexpr   int QFVI_CSR1_6_RST_OFFSET = 0;
        constexpr   int QFVI_CSR1_6_RST_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CSR1_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR1_7 = 0x131;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_7_SM = 0x8000;
        constexpr   int QFVI_CSR1_7_SM_OFFSET = 15;
        constexpr   int QFVI_CSR1_7_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_7_SMPL_STAT = 0x4000;
        constexpr   int QFVI_CSR1_7_SMPL_STAT_OFFSET = 14;
        constexpr   int QFVI_CSR1_7_SMPL_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_7_MEAS_ERR = 0x3000;
        constexpr   int QFVI_CSR1_7_MEAS_ERR_OFFSET = 12;
        constexpr   int QFVI_CSR1_7_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_7_WE_CLT = 0x800;
        constexpr   int QFVI_CSR1_7_WE_CLT_OFFSET = 11;
        constexpr   int QFVI_CSR1_7_WE_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_7_CLT = 0x400;
        constexpr   int QFVI_CSR1_7_CLT_OFFSET = 10;
        constexpr   int QFVI_CSR1_7_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_7_GAET_STAT = 0x100;
        constexpr   int QFVI_CSR1_7_GAET_STAT_OFFSET = 8;
        constexpr   int QFVI_CSR1_7_GAET_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_7_WATCHDOG_SM = 0xe0;
        constexpr   int QFVI_CSR1_7_WATCHDOG_SM_OFFSET = 5;
        constexpr   int QFVI_CSR1_7_WATCHDOG_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_7_WD_ERR = 0x18;
        constexpr   int QFVI_CSR1_7_WD_ERR_OFFSET = 3;
        constexpr   int QFVI_CSR1_7_WD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_7_CLMP_ERR = 0x6;
        constexpr   int QFVI_CSR1_7_CLMP_ERR_OFFSET = 1;
        constexpr   int QFVI_CSR1_7_CLMP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_7_RST = 0x1;
        constexpr   int QFVI_CSR1_7_RST_OFFSET = 0;
        constexpr   int QFVI_CSR1_7_RST_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CSR1_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR1_8 = 0x141;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_8_SM = 0x8000;
        constexpr   int QFVI_CSR1_8_SM_OFFSET = 15;
        constexpr   int QFVI_CSR1_8_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_8_SMPL_STAT = 0x4000;
        constexpr   int QFVI_CSR1_8_SMPL_STAT_OFFSET = 14;
        constexpr   int QFVI_CSR1_8_SMPL_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_8_MEAS_ERR = 0x3000;
        constexpr   int QFVI_CSR1_8_MEAS_ERR_OFFSET = 12;
        constexpr   int QFVI_CSR1_8_MEAS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_8_WE_CLT = 0x800;
        constexpr   int QFVI_CSR1_8_WE_CLT_OFFSET = 11;
        constexpr   int QFVI_CSR1_8_WE_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_8_CLT = 0x400;
        constexpr   int QFVI_CSR1_8_CLT_OFFSET = 10;
        constexpr   int QFVI_CSR1_8_CLT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_8_GAET_STAT = 0x100;
        constexpr   int QFVI_CSR1_8_GAET_STAT_OFFSET = 8;
        constexpr   int QFVI_CSR1_8_GAET_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_8_WATCHDOG_SM = 0xe0;
        constexpr   int QFVI_CSR1_8_WATCHDOG_SM_OFFSET = 5;
        constexpr   int QFVI_CSR1_8_WATCHDOG_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_8_WD_ERR = 0x18;
        constexpr   int QFVI_CSR1_8_WD_ERR_OFFSET = 3;
        constexpr   int QFVI_CSR1_8_WD_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_8_CLMP_ERR = 0x6;
        constexpr   int QFVI_CSR1_8_CLMP_ERR_OFFSET = 1;
        constexpr   int QFVI_CSR1_8_CLMP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR1_8_RST = 0x1;
        constexpr   int QFVI_CSR1_8_RST_OFFSET = 0;
        constexpr   int QFVI_CSR1_8_RST_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CSR2_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR2_1 = 0x12;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_W6 = 0x8000;
        constexpr   int QFVI_CSR2_1_W6_OFFSET = 15;
        constexpr   int QFVI_CSR2_1_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_DM = 0x4000;
        constexpr   int QFVI_CSR2_1_DM_OFFSET = 14;
        constexpr   int QFVI_CSR2_1_DM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_W5 = 0x2000;
        constexpr   int QFVI_CSR2_1_W5_OFFSET = 13;
        constexpr   int QFVI_CSR2_1_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_PULSE = 0x1000;
        constexpr   int QFVI_CSR2_1_PULSE_OFFSET = 12;
        constexpr   int QFVI_CSR2_1_PULSE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_W4 = 0x800;
        constexpr   int QFVI_CSR2_1_W4_OFFSET = 11;
        constexpr   int QFVI_CSR2_1_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_IN = 0x400;
        constexpr   int QFVI_CSR2_1_IN_OFFSET = 10;
        constexpr   int QFVI_CSR2_1_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_W3 = 0x200;
        constexpr   int QFVI_CSR2_1_W3_OFFSET = 9;
        constexpr   int QFVI_CSR2_1_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_OM = 0x100;
        constexpr   int QFVI_CSR2_1_OM_OFFSET = 8;
        constexpr   int QFVI_CSR2_1_OM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_W2 = 0x40;
        constexpr   int QFVI_CSR2_1_W2_OFFSET = 6;
        constexpr   int QFVI_CSR2_1_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_R1_R0 = 0x30;
        constexpr   int QFVI_CSR2_1_R1_R0_OFFSET = 4;
        constexpr   int QFVI_CSR2_1_R1_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_W1 = 0x8;
        constexpr   int QFVI_CSR2_1_W1_OFFSET = 3;
        constexpr   int QFVI_CSR2_1_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_M_IN = 0x4;
        constexpr   int QFVI_CSR2_1_M_IN_OFFSET = 2;
        constexpr   int QFVI_CSR2_1_M_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_W0 = 0x2;
        constexpr   int QFVI_CSR2_1_W0_OFFSET = 1;
        constexpr   int QFVI_CSR2_1_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_1_HS = 0x1;
        constexpr   int QFVI_CSR2_1_HS_OFFSET = 0;
        constexpr   int QFVI_CSR2_1_HS_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_CSR2_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR2_2 = 0x22;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_W6 = 0x8000;
        constexpr   int QFVI_CSR2_2_W6_OFFSET = 15;
        constexpr   int QFVI_CSR2_2_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_DM = 0x4000;
        constexpr   int QFVI_CSR2_2_DM_OFFSET = 14;
        constexpr   int QFVI_CSR2_2_DM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_W5 = 0x2000;
        constexpr   int QFVI_CSR2_2_W5_OFFSET = 13;
        constexpr   int QFVI_CSR2_2_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_PULSE = 0x1000;
        constexpr   int QFVI_CSR2_2_PULSE_OFFSET = 12;
        constexpr   int QFVI_CSR2_2_PULSE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_W4 = 0x800;
        constexpr   int QFVI_CSR2_2_W4_OFFSET = 11;
        constexpr   int QFVI_CSR2_2_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_IN = 0x400;
        constexpr   int QFVI_CSR2_2_IN_OFFSET = 10;
        constexpr   int QFVI_CSR2_2_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_W3 = 0x200;
        constexpr   int QFVI_CSR2_2_W3_OFFSET = 9;
        constexpr   int QFVI_CSR2_2_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_OM = 0x100;
        constexpr   int QFVI_CSR2_2_OM_OFFSET = 8;
        constexpr   int QFVI_CSR2_2_OM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_W2 = 0x40;
        constexpr   int QFVI_CSR2_2_W2_OFFSET = 6;
        constexpr   int QFVI_CSR2_2_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_R1_R0 = 0x30;
        constexpr   int QFVI_CSR2_2_R1_R0_OFFSET = 4;
        constexpr   int QFVI_CSR2_2_R1_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_W1 = 0x8;
        constexpr   int QFVI_CSR2_2_W1_OFFSET = 3;
        constexpr   int QFVI_CSR2_2_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_M_IN = 0x4;
        constexpr   int QFVI_CSR2_2_M_IN_OFFSET = 2;
        constexpr   int QFVI_CSR2_2_M_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_W0 = 0x2;
        constexpr   int QFVI_CSR2_2_W0_OFFSET = 1;
        constexpr   int QFVI_CSR2_2_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_2_HS = 0x1;
        constexpr   int QFVI_CSR2_2_HS_OFFSET = 0;
        constexpr   int QFVI_CSR2_2_HS_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_CSR2_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR2_3 = 0x32;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_W6 = 0x8000;
        constexpr   int QFVI_CSR2_3_W6_OFFSET = 15;
        constexpr   int QFVI_CSR2_3_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_DM = 0x4000;
        constexpr   int QFVI_CSR2_3_DM_OFFSET = 14;
        constexpr   int QFVI_CSR2_3_DM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_W5 = 0x2000;
        constexpr   int QFVI_CSR2_3_W5_OFFSET = 13;
        constexpr   int QFVI_CSR2_3_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_PULSE = 0x1000;
        constexpr   int QFVI_CSR2_3_PULSE_OFFSET = 12;
        constexpr   int QFVI_CSR2_3_PULSE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_W4 = 0x800;
        constexpr   int QFVI_CSR2_3_W4_OFFSET = 11;
        constexpr   int QFVI_CSR2_3_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_IN = 0x400;
        constexpr   int QFVI_CSR2_3_IN_OFFSET = 10;
        constexpr   int QFVI_CSR2_3_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_W3 = 0x200;
        constexpr   int QFVI_CSR2_3_W3_OFFSET = 9;
        constexpr   int QFVI_CSR2_3_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_OM = 0x100;
        constexpr   int QFVI_CSR2_3_OM_OFFSET = 8;
        constexpr   int QFVI_CSR2_3_OM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_W2 = 0x40;
        constexpr   int QFVI_CSR2_3_W2_OFFSET = 6;
        constexpr   int QFVI_CSR2_3_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_R1_R0 = 0x30;
        constexpr   int QFVI_CSR2_3_R1_R0_OFFSET = 4;
        constexpr   int QFVI_CSR2_3_R1_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_W1 = 0x8;
        constexpr   int QFVI_CSR2_3_W1_OFFSET = 3;
        constexpr   int QFVI_CSR2_3_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_M_IN = 0x4;
        constexpr   int QFVI_CSR2_3_M_IN_OFFSET = 2;
        constexpr   int QFVI_CSR2_3_M_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_W0 = 0x2;
        constexpr   int QFVI_CSR2_3_W0_OFFSET = 1;
        constexpr   int QFVI_CSR2_3_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_3_HS = 0x1;
        constexpr   int QFVI_CSR2_3_HS_OFFSET = 0;
        constexpr   int QFVI_CSR2_3_HS_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_CSR2_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR2_4 = 0x42;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_W6 = 0x8000;
        constexpr   int QFVI_CSR2_4_W6_OFFSET = 15;
        constexpr   int QFVI_CSR2_4_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_DM = 0x4000;
        constexpr   int QFVI_CSR2_4_DM_OFFSET = 14;
        constexpr   int QFVI_CSR2_4_DM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_W5 = 0x2000;
        constexpr   int QFVI_CSR2_4_W5_OFFSET = 13;
        constexpr   int QFVI_CSR2_4_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_PULSE = 0x1000;
        constexpr   int QFVI_CSR2_4_PULSE_OFFSET = 12;
        constexpr   int QFVI_CSR2_4_PULSE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_W4 = 0x800;
        constexpr   int QFVI_CSR2_4_W4_OFFSET = 11;
        constexpr   int QFVI_CSR2_4_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_IN = 0x400;
        constexpr   int QFVI_CSR2_4_IN_OFFSET = 10;
        constexpr   int QFVI_CSR2_4_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_W3 = 0x200;
        constexpr   int QFVI_CSR2_4_W3_OFFSET = 9;
        constexpr   int QFVI_CSR2_4_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_OM = 0x100;
        constexpr   int QFVI_CSR2_4_OM_OFFSET = 8;
        constexpr   int QFVI_CSR2_4_OM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_W2 = 0x40;
        constexpr   int QFVI_CSR2_4_W2_OFFSET = 6;
        constexpr   int QFVI_CSR2_4_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_R1_R0 = 0x30;
        constexpr   int QFVI_CSR2_4_R1_R0_OFFSET = 4;
        constexpr   int QFVI_CSR2_4_R1_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_W1 = 0x8;
        constexpr   int QFVI_CSR2_4_W1_OFFSET = 3;
        constexpr   int QFVI_CSR2_4_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_M_IN = 0x4;
        constexpr   int QFVI_CSR2_4_M_IN_OFFSET = 2;
        constexpr   int QFVI_CSR2_4_M_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_W0 = 0x2;
        constexpr   int QFVI_CSR2_4_W0_OFFSET = 1;
        constexpr   int QFVI_CSR2_4_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_4_HS = 0x1;
        constexpr   int QFVI_CSR2_4_HS_OFFSET = 0;
        constexpr   int QFVI_CSR2_4_HS_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_CSR2_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR2_5 = 0x112;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_W6 = 0x8000;
        constexpr   int QFVI_CSR2_5_W6_OFFSET = 15;
        constexpr   int QFVI_CSR2_5_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_DM = 0x4000;
        constexpr   int QFVI_CSR2_5_DM_OFFSET = 14;
        constexpr   int QFVI_CSR2_5_DM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_W5 = 0x2000;
        constexpr   int QFVI_CSR2_5_W5_OFFSET = 13;
        constexpr   int QFVI_CSR2_5_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_PULSE = 0x1000;
        constexpr   int QFVI_CSR2_5_PULSE_OFFSET = 12;
        constexpr   int QFVI_CSR2_5_PULSE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_W4 = 0x800;
        constexpr   int QFVI_CSR2_5_W4_OFFSET = 11;
        constexpr   int QFVI_CSR2_5_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_IN = 0x400;
        constexpr   int QFVI_CSR2_5_IN_OFFSET = 10;
        constexpr   int QFVI_CSR2_5_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_W3 = 0x200;
        constexpr   int QFVI_CSR2_5_W3_OFFSET = 9;
        constexpr   int QFVI_CSR2_5_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_OM = 0x100;
        constexpr   int QFVI_CSR2_5_OM_OFFSET = 8;
        constexpr   int QFVI_CSR2_5_OM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_W2 = 0x40;
        constexpr   int QFVI_CSR2_5_W2_OFFSET = 6;
        constexpr   int QFVI_CSR2_5_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_R1_R0 = 0x30;
        constexpr   int QFVI_CSR2_5_R1_R0_OFFSET = 4;
        constexpr   int QFVI_CSR2_5_R1_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_W1 = 0x8;
        constexpr   int QFVI_CSR2_5_W1_OFFSET = 3;
        constexpr   int QFVI_CSR2_5_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_M_IN = 0x4;
        constexpr   int QFVI_CSR2_5_M_IN_OFFSET = 2;
        constexpr   int QFVI_CSR2_5_M_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_W0 = 0x2;
        constexpr   int QFVI_CSR2_5_W0_OFFSET = 1;
        constexpr   int QFVI_CSR2_5_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_5_HS = 0x1;
        constexpr   int QFVI_CSR2_5_HS_OFFSET = 0;
        constexpr   int QFVI_CSR2_5_HS_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_CSR2_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR2_6 = 0x122;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_W6 = 0x8000;
        constexpr   int QFVI_CSR2_6_W6_OFFSET = 15;
        constexpr   int QFVI_CSR2_6_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_DM = 0x4000;
        constexpr   int QFVI_CSR2_6_DM_OFFSET = 14;
        constexpr   int QFVI_CSR2_6_DM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_W5 = 0x2000;
        constexpr   int QFVI_CSR2_6_W5_OFFSET = 13;
        constexpr   int QFVI_CSR2_6_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_PULSE = 0x1000;
        constexpr   int QFVI_CSR2_6_PULSE_OFFSET = 12;
        constexpr   int QFVI_CSR2_6_PULSE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_W4 = 0x800;
        constexpr   int QFVI_CSR2_6_W4_OFFSET = 11;
        constexpr   int QFVI_CSR2_6_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_IN = 0x400;
        constexpr   int QFVI_CSR2_6_IN_OFFSET = 10;
        constexpr   int QFVI_CSR2_6_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_W3 = 0x200;
        constexpr   int QFVI_CSR2_6_W3_OFFSET = 9;
        constexpr   int QFVI_CSR2_6_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_OM = 0x100;
        constexpr   int QFVI_CSR2_6_OM_OFFSET = 8;
        constexpr   int QFVI_CSR2_6_OM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_W2 = 0x40;
        constexpr   int QFVI_CSR2_6_W2_OFFSET = 6;
        constexpr   int QFVI_CSR2_6_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_R1_R0 = 0x30;
        constexpr   int QFVI_CSR2_6_R1_R0_OFFSET = 4;
        constexpr   int QFVI_CSR2_6_R1_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_W1 = 0x8;
        constexpr   int QFVI_CSR2_6_W1_OFFSET = 3;
        constexpr   int QFVI_CSR2_6_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_M_IN = 0x4;
        constexpr   int QFVI_CSR2_6_M_IN_OFFSET = 2;
        constexpr   int QFVI_CSR2_6_M_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_W0 = 0x2;
        constexpr   int QFVI_CSR2_6_W0_OFFSET = 1;
        constexpr   int QFVI_CSR2_6_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_6_HS = 0x1;
        constexpr   int QFVI_CSR2_6_HS_OFFSET = 0;
        constexpr   int QFVI_CSR2_6_HS_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_CSR2_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR2_7 = 0x132;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_W6 = 0x8000;
        constexpr   int QFVI_CSR2_7_W6_OFFSET = 15;
        constexpr   int QFVI_CSR2_7_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_DM = 0x4000;
        constexpr   int QFVI_CSR2_7_DM_OFFSET = 14;
        constexpr   int QFVI_CSR2_7_DM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_W5 = 0x2000;
        constexpr   int QFVI_CSR2_7_W5_OFFSET = 13;
        constexpr   int QFVI_CSR2_7_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_PULSE = 0x1000;
        constexpr   int QFVI_CSR2_7_PULSE_OFFSET = 12;
        constexpr   int QFVI_CSR2_7_PULSE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_W4 = 0x800;
        constexpr   int QFVI_CSR2_7_W4_OFFSET = 11;
        constexpr   int QFVI_CSR2_7_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_IN = 0x400;
        constexpr   int QFVI_CSR2_7_IN_OFFSET = 10;
        constexpr   int QFVI_CSR2_7_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_W3 = 0x200;
        constexpr   int QFVI_CSR2_7_W3_OFFSET = 9;
        constexpr   int QFVI_CSR2_7_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_OM = 0x100;
        constexpr   int QFVI_CSR2_7_OM_OFFSET = 8;
        constexpr   int QFVI_CSR2_7_OM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_W2 = 0x40;
        constexpr   int QFVI_CSR2_7_W2_OFFSET = 6;
        constexpr   int QFVI_CSR2_7_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_R1_R0 = 0x30;
        constexpr   int QFVI_CSR2_7_R1_R0_OFFSET = 4;
        constexpr   int QFVI_CSR2_7_R1_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_W1 = 0x8;
        constexpr   int QFVI_CSR2_7_W1_OFFSET = 3;
        constexpr   int QFVI_CSR2_7_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_M_IN = 0x4;
        constexpr   int QFVI_CSR2_7_M_IN_OFFSET = 2;
        constexpr   int QFVI_CSR2_7_M_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_W0 = 0x2;
        constexpr   int QFVI_CSR2_7_W0_OFFSET = 1;
        constexpr   int QFVI_CSR2_7_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_7_HS = 0x1;
        constexpr   int QFVI_CSR2_7_HS_OFFSET = 0;
        constexpr   int QFVI_CSR2_7_HS_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_CSR2_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_CSR2_8 = 0x142;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_W6 = 0x8000;
        constexpr   int QFVI_CSR2_8_W6_OFFSET = 15;
        constexpr   int QFVI_CSR2_8_W6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_DM = 0x4000;
        constexpr   int QFVI_CSR2_8_DM_OFFSET = 14;
        constexpr   int QFVI_CSR2_8_DM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_W5 = 0x2000;
        constexpr   int QFVI_CSR2_8_W5_OFFSET = 13;
        constexpr   int QFVI_CSR2_8_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_PULSE = 0x1000;
        constexpr   int QFVI_CSR2_8_PULSE_OFFSET = 12;
        constexpr   int QFVI_CSR2_8_PULSE_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_W4 = 0x800;
        constexpr   int QFVI_CSR2_8_W4_OFFSET = 11;
        constexpr   int QFVI_CSR2_8_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_IN = 0x400;
        constexpr   int QFVI_CSR2_8_IN_OFFSET = 10;
        constexpr   int QFVI_CSR2_8_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_W3 = 0x200;
        constexpr   int QFVI_CSR2_8_W3_OFFSET = 9;
        constexpr   int QFVI_CSR2_8_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_OM = 0x100;
        constexpr   int QFVI_CSR2_8_OM_OFFSET = 8;
        constexpr   int QFVI_CSR2_8_OM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_W2 = 0x40;
        constexpr   int QFVI_CSR2_8_W2_OFFSET = 6;
        constexpr   int QFVI_CSR2_8_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_R1_R0 = 0x30;
        constexpr   int QFVI_CSR2_8_R1_R0_OFFSET = 4;
        constexpr   int QFVI_CSR2_8_R1_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_W1 = 0x8;
        constexpr   int QFVI_CSR2_8_W1_OFFSET = 3;
        constexpr   int QFVI_CSR2_8_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_M_IN = 0x4;
        constexpr   int QFVI_CSR2_8_M_IN_OFFSET = 2;
        constexpr   int QFVI_CSR2_8_M_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_W0 = 0x2;
        constexpr   int QFVI_CSR2_8_W0_OFFSET = 1;
        constexpr   int QFVI_CSR2_8_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CSR2_8_HS = 0x1;
        constexpr   int QFVI_CSR2_8_HS_OFFSET = 0;
        constexpr   int QFVI_CSR2_8_HS_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_FMODE_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_FMODE_1 = 0x13;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_1_LD = 0x8000;
        constexpr   int QFVI_FMODE_1_LD_OFFSET = 15;
        constexpr   int QFVI_FMODE_1_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_1_ST = 0x4000;
        constexpr   int QFVI_FMODE_1_ST_OFFSET = 14;
        constexpr   int QFVI_FMODE_1_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_1_W3 = 0x2000;
        constexpr   int QFVI_FMODE_1_W3_OFFSET = 13;
        constexpr   int QFVI_FMODE_1_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_1_AC = 0x1000;
        constexpr   int QFVI_FMODE_1_AC_OFFSET = 12;
        constexpr   int QFVI_FMODE_1_AC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_1_W2 = 0x800;
        constexpr   int QFVI_FMODE_1_W2_OFFSET = 11;
        constexpr   int QFVI_FMODE_1_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_1_I_RNG = 0x700;
        constexpr   int QFVI_FMODE_1_I_RNG_OFFSET = 8;
        constexpr   int QFVI_FMODE_1_I_RNG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_1_W1 = 0x80;
        constexpr   int QFVI_FMODE_1_W1_OFFSET = 7;
        constexpr   int QFVI_FMODE_1_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_1_BWMUX = 0x70;
        constexpr   int QFVI_FMODE_1_BWMUX_OFFSET = 4;
        constexpr   int QFVI_FMODE_1_BWMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_1_W0 = 0x8;
        constexpr   int QFVI_FMODE_1_W0_OFFSET = 3;
        constexpr   int QFVI_FMODE_1_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_1_FRC_RNG = 0x7;
        constexpr   int QFVI_FMODE_1_FRC_RNG_OFFSET = 0;
        constexpr   int QFVI_FMODE_1_FRC_RNG_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FMODE_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_FMODE_2 = 0x23;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_2_LD = 0x8000;
        constexpr   int QFVI_FMODE_2_LD_OFFSET = 15;
        constexpr   int QFVI_FMODE_2_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_2_ST = 0x4000;
        constexpr   int QFVI_FMODE_2_ST_OFFSET = 14;
        constexpr   int QFVI_FMODE_2_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_2_W3 = 0x2000;
        constexpr   int QFVI_FMODE_2_W3_OFFSET = 13;
        constexpr   int QFVI_FMODE_2_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_2_AC = 0x1000;
        constexpr   int QFVI_FMODE_2_AC_OFFSET = 12;
        constexpr   int QFVI_FMODE_2_AC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_2_W2 = 0x800;
        constexpr   int QFVI_FMODE_2_W2_OFFSET = 11;
        constexpr   int QFVI_FMODE_2_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_2_I_RNG = 0x700;
        constexpr   int QFVI_FMODE_2_I_RNG_OFFSET = 8;
        constexpr   int QFVI_FMODE_2_I_RNG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_2_W1 = 0x80;
        constexpr   int QFVI_FMODE_2_W1_OFFSET = 7;
        constexpr   int QFVI_FMODE_2_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_2_BWMUX = 0x70;
        constexpr   int QFVI_FMODE_2_BWMUX_OFFSET = 4;
        constexpr   int QFVI_FMODE_2_BWMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_2_W0 = 0x8;
        constexpr   int QFVI_FMODE_2_W0_OFFSET = 3;
        constexpr   int QFVI_FMODE_2_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_2_FRC_RNG = 0x7;
        constexpr   int QFVI_FMODE_2_FRC_RNG_OFFSET = 0;
        constexpr   int QFVI_FMODE_2_FRC_RNG_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FMODE_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_FMODE_3 = 0x33;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_3_LD = 0x8000;
        constexpr   int QFVI_FMODE_3_LD_OFFSET = 15;
        constexpr   int QFVI_FMODE_3_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_3_ST = 0x4000;
        constexpr   int QFVI_FMODE_3_ST_OFFSET = 14;
        constexpr   int QFVI_FMODE_3_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_3_W3 = 0x2000;
        constexpr   int QFVI_FMODE_3_W3_OFFSET = 13;
        constexpr   int QFVI_FMODE_3_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_3_AC = 0x1000;
        constexpr   int QFVI_FMODE_3_AC_OFFSET = 12;
        constexpr   int QFVI_FMODE_3_AC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_3_W2 = 0x800;
        constexpr   int QFVI_FMODE_3_W2_OFFSET = 11;
        constexpr   int QFVI_FMODE_3_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_3_I_RNG = 0x700;
        constexpr   int QFVI_FMODE_3_I_RNG_OFFSET = 8;
        constexpr   int QFVI_FMODE_3_I_RNG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_3_W1 = 0x80;
        constexpr   int QFVI_FMODE_3_W1_OFFSET = 7;
        constexpr   int QFVI_FMODE_3_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_3_BWMUX = 0x70;
        constexpr   int QFVI_FMODE_3_BWMUX_OFFSET = 4;
        constexpr   int QFVI_FMODE_3_BWMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_3_W0 = 0x8;
        constexpr   int QFVI_FMODE_3_W0_OFFSET = 3;
        constexpr   int QFVI_FMODE_3_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_3_FRC_RNG = 0x7;
        constexpr   int QFVI_FMODE_3_FRC_RNG_OFFSET = 0;
        constexpr   int QFVI_FMODE_3_FRC_RNG_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FMODE_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_FMODE_4 = 0x43;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_4_LD = 0x8000;
        constexpr   int QFVI_FMODE_4_LD_OFFSET = 15;
        constexpr   int QFVI_FMODE_4_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_4_ST = 0x4000;
        constexpr   int QFVI_FMODE_4_ST_OFFSET = 14;
        constexpr   int QFVI_FMODE_4_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_4_W3 = 0x2000;
        constexpr   int QFVI_FMODE_4_W3_OFFSET = 13;
        constexpr   int QFVI_FMODE_4_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_4_AC = 0x1000;
        constexpr   int QFVI_FMODE_4_AC_OFFSET = 12;
        constexpr   int QFVI_FMODE_4_AC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_4_W2 = 0x800;
        constexpr   int QFVI_FMODE_4_W2_OFFSET = 11;
        constexpr   int QFVI_FMODE_4_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_4_I_RNG = 0x700;
        constexpr   int QFVI_FMODE_4_I_RNG_OFFSET = 8;
        constexpr   int QFVI_FMODE_4_I_RNG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_4_W1 = 0x80;
        constexpr   int QFVI_FMODE_4_W1_OFFSET = 7;
        constexpr   int QFVI_FMODE_4_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_4_BWMUX = 0x70;
        constexpr   int QFVI_FMODE_4_BWMUX_OFFSET = 4;
        constexpr   int QFVI_FMODE_4_BWMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_4_W0 = 0x8;
        constexpr   int QFVI_FMODE_4_W0_OFFSET = 3;
        constexpr   int QFVI_FMODE_4_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_4_FRC_RNG = 0x7;
        constexpr   int QFVI_FMODE_4_FRC_RNG_OFFSET = 0;
        constexpr   int QFVI_FMODE_4_FRC_RNG_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FMODE_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_FMODE_5 = 0x113;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_5_LD = 0x8000;
        constexpr   int QFVI_FMODE_5_LD_OFFSET = 15;
        constexpr   int QFVI_FMODE_5_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_5_ST = 0x4000;
        constexpr   int QFVI_FMODE_5_ST_OFFSET = 14;
        constexpr   int QFVI_FMODE_5_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_5_W3 = 0x2000;
        constexpr   int QFVI_FMODE_5_W3_OFFSET = 13;
        constexpr   int QFVI_FMODE_5_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_5_AC = 0x1000;
        constexpr   int QFVI_FMODE_5_AC_OFFSET = 12;
        constexpr   int QFVI_FMODE_5_AC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_5_W2 = 0x800;
        constexpr   int QFVI_FMODE_5_W2_OFFSET = 11;
        constexpr   int QFVI_FMODE_5_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_5_I_RNG = 0x700;
        constexpr   int QFVI_FMODE_5_I_RNG_OFFSET = 8;
        constexpr   int QFVI_FMODE_5_I_RNG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_5_W1 = 0x80;
        constexpr   int QFVI_FMODE_5_W1_OFFSET = 7;
        constexpr   int QFVI_FMODE_5_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_5_BWMUX = 0x70;
        constexpr   int QFVI_FMODE_5_BWMUX_OFFSET = 4;
        constexpr   int QFVI_FMODE_5_BWMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_5_W0 = 0x8;
        constexpr   int QFVI_FMODE_5_W0_OFFSET = 3;
        constexpr   int QFVI_FMODE_5_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_5_FRC_RNG = 0x7;
        constexpr   int QFVI_FMODE_5_FRC_RNG_OFFSET = 0;
        constexpr   int QFVI_FMODE_5_FRC_RNG_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FMODE_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_FMODE_6 = 0x123;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_6_LD = 0x8000;
        constexpr   int QFVI_FMODE_6_LD_OFFSET = 15;
        constexpr   int QFVI_FMODE_6_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_6_ST = 0x4000;
        constexpr   int QFVI_FMODE_6_ST_OFFSET = 14;
        constexpr   int QFVI_FMODE_6_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_6_W3 = 0x2000;
        constexpr   int QFVI_FMODE_6_W3_OFFSET = 13;
        constexpr   int QFVI_FMODE_6_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_6_AC = 0x1000;
        constexpr   int QFVI_FMODE_6_AC_OFFSET = 12;
        constexpr   int QFVI_FMODE_6_AC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_6_W2 = 0x800;
        constexpr   int QFVI_FMODE_6_W2_OFFSET = 11;
        constexpr   int QFVI_FMODE_6_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_6_I_RNG = 0x700;
        constexpr   int QFVI_FMODE_6_I_RNG_OFFSET = 8;
        constexpr   int QFVI_FMODE_6_I_RNG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_6_W1 = 0x80;
        constexpr   int QFVI_FMODE_6_W1_OFFSET = 7;
        constexpr   int QFVI_FMODE_6_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_6_BWMUX = 0x70;
        constexpr   int QFVI_FMODE_6_BWMUX_OFFSET = 4;
        constexpr   int QFVI_FMODE_6_BWMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_6_W0 = 0x8;
        constexpr   int QFVI_FMODE_6_W0_OFFSET = 3;
        constexpr   int QFVI_FMODE_6_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_6_FRC_RNG = 0x7;
        constexpr   int QFVI_FMODE_6_FRC_RNG_OFFSET = 0;
        constexpr   int QFVI_FMODE_6_FRC_RNG_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FMODE_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_FMODE_7 = 0x133;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_7_LD = 0x8000;
        constexpr   int QFVI_FMODE_7_LD_OFFSET = 15;
        constexpr   int QFVI_FMODE_7_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_7_ST = 0x4000;
        constexpr   int QFVI_FMODE_7_ST_OFFSET = 14;
        constexpr   int QFVI_FMODE_7_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_7_W3 = 0x2000;
        constexpr   int QFVI_FMODE_7_W3_OFFSET = 13;
        constexpr   int QFVI_FMODE_7_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_7_AC = 0x1000;
        constexpr   int QFVI_FMODE_7_AC_OFFSET = 12;
        constexpr   int QFVI_FMODE_7_AC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_7_W2 = 0x800;
        constexpr   int QFVI_FMODE_7_W2_OFFSET = 11;
        constexpr   int QFVI_FMODE_7_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_7_I_RNG = 0x700;
        constexpr   int QFVI_FMODE_7_I_RNG_OFFSET = 8;
        constexpr   int QFVI_FMODE_7_I_RNG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_7_W1 = 0x80;
        constexpr   int QFVI_FMODE_7_W1_OFFSET = 7;
        constexpr   int QFVI_FMODE_7_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_7_BWMUX = 0x70;
        constexpr   int QFVI_FMODE_7_BWMUX_OFFSET = 4;
        constexpr   int QFVI_FMODE_7_BWMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_7_W0 = 0x8;
        constexpr   int QFVI_FMODE_7_W0_OFFSET = 3;
        constexpr   int QFVI_FMODE_7_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_7_FRC_RNG = 0x7;
        constexpr   int QFVI_FMODE_7_FRC_RNG_OFFSET = 0;
        constexpr   int QFVI_FMODE_7_FRC_RNG_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FMODE_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_FMODE_8 = 0x143;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_8_LD = 0x8000;
        constexpr   int QFVI_FMODE_8_LD_OFFSET = 15;
        constexpr   int QFVI_FMODE_8_LD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_8_ST = 0x4000;
        constexpr   int QFVI_FMODE_8_ST_OFFSET = 14;
        constexpr   int QFVI_FMODE_8_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_8_W3 = 0x2000;
        constexpr   int QFVI_FMODE_8_W3_OFFSET = 13;
        constexpr   int QFVI_FMODE_8_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_8_AC = 0x1000;
        constexpr   int QFVI_FMODE_8_AC_OFFSET = 12;
        constexpr   int QFVI_FMODE_8_AC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_8_W2 = 0x800;
        constexpr   int QFVI_FMODE_8_W2_OFFSET = 11;
        constexpr   int QFVI_FMODE_8_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_8_I_RNG = 0x700;
        constexpr   int QFVI_FMODE_8_I_RNG_OFFSET = 8;
        constexpr   int QFVI_FMODE_8_I_RNG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_8_W1 = 0x80;
        constexpr   int QFVI_FMODE_8_W1_OFFSET = 7;
        constexpr   int QFVI_FMODE_8_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_8_BWMUX = 0x70;
        constexpr   int QFVI_FMODE_8_BWMUX_OFFSET = 4;
        constexpr   int QFVI_FMODE_8_BWMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_8_W0 = 0x8;
        constexpr   int QFVI_FMODE_8_W0_OFFSET = 3;
        constexpr   int QFVI_FMODE_8_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_FMODE_8_FRC_RNG = 0x7;
        constexpr   int QFVI_FMODE_8_FRC_RNG_OFFSET = 0;
        constexpr   int QFVI_FMODE_8_FRC_RNG_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FDAC_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_FDAC_1 = 0x14;
        constexpr   XDB::REG_MASK_TYPE QFVI_FDAC_1_FORCE_DATA = 0xffff;
        constexpr   int QFVI_FDAC_1_FORCE_DATA_OFFSET = 0;
        constexpr   int QFVI_FDAC_1_FORCE_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FDAC_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_FDAC_2 = 0x24;
        constexpr   XDB::REG_MASK_TYPE QFVI_FDAC_2_FORCE_DATA = 0xffff;
        constexpr   int QFVI_FDAC_2_FORCE_DATA_OFFSET = 0;
        constexpr   int QFVI_FDAC_2_FORCE_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FDAC_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_FDAC_3 = 0x34;
        constexpr   XDB::REG_MASK_TYPE QFVI_FDAC_3_FORCE_DATA = 0xffff;
        constexpr   int QFVI_FDAC_3_FORCE_DATA_OFFSET = 0;
        constexpr   int QFVI_FDAC_3_FORCE_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FDAC_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_FDAC_4 = 0x44;
        constexpr   XDB::REG_MASK_TYPE QFVI_FDAC_4_FORCE_DATA = 0xffff;
        constexpr   int QFVI_FDAC_4_FORCE_DATA_OFFSET = 0;
        constexpr   int QFVI_FDAC_4_FORCE_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FDAC_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_FDAC_5 = 0x114;
        constexpr   XDB::REG_MASK_TYPE QFVI_FDAC_5_FORCE_DATA = 0xffff;
        constexpr   int QFVI_FDAC_5_FORCE_DATA_OFFSET = 0;
        constexpr   int QFVI_FDAC_5_FORCE_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FDAC_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_FDAC_6 = 0x124;
        constexpr   XDB::REG_MASK_TYPE QFVI_FDAC_6_FORCE_DATA = 0xffff;
        constexpr   int QFVI_FDAC_6_FORCE_DATA_OFFSET = 0;
        constexpr   int QFVI_FDAC_6_FORCE_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FDAC_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_FDAC_7 = 0x134;
        constexpr   XDB::REG_MASK_TYPE QFVI_FDAC_7_FORCE_DATA = 0xffff;
        constexpr   int QFVI_FDAC_7_FORCE_DATA_OFFSET = 0;
        constexpr   int QFVI_FDAC_7_FORCE_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FDAC_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_FDAC_8 = 0x144;
        constexpr   XDB::REG_MASK_TYPE QFVI_FDAC_8_FORCE_DATA = 0xffff;
        constexpr   int QFVI_FDAC_8_FORCE_DATA_OFFSET = 0;
        constexpr   int QFVI_FDAC_8_FORCE_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GDAC_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_GDAC_1 = 0x15;
        constexpr   XDB::REG_MASK_TYPE QFVI_GDAC_1_DATA = 0xffff;
        constexpr   int QFVI_GDAC_1_DATA_OFFSET = 0;
        constexpr   int QFVI_GDAC_1_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GDAC_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_GDAC_2 = 0x25;
        constexpr   XDB::REG_MASK_TYPE QFVI_GDAC_2_DATA = 0xffff;
        constexpr   int QFVI_GDAC_2_DATA_OFFSET = 0;
        constexpr   int QFVI_GDAC_2_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GDAC_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_GDAC_3 = 0x35;
        constexpr   XDB::REG_MASK_TYPE QFVI_GDAC_3_DATA = 0xffff;
        constexpr   int QFVI_GDAC_3_DATA_OFFSET = 0;
        constexpr   int QFVI_GDAC_3_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GDAC_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_GDAC_4 = 0x45;
        constexpr   XDB::REG_MASK_TYPE QFVI_GDAC_4_DATA = 0xffff;
        constexpr   int QFVI_GDAC_4_DATA_OFFSET = 0;
        constexpr   int QFVI_GDAC_4_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GDAC_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_GDAC_5 = 0x115;
        constexpr   XDB::REG_MASK_TYPE QFVI_GDAC_5_DATA = 0xffff;
        constexpr   int QFVI_GDAC_5_DATA_OFFSET = 0;
        constexpr   int QFVI_GDAC_5_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GDAC_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_GDAC_6 = 0x125;
        constexpr   XDB::REG_MASK_TYPE QFVI_GDAC_6_DATA = 0xffff;
        constexpr   int QFVI_GDAC_6_DATA_OFFSET = 0;
        constexpr   int QFVI_GDAC_6_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GDAC_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_GDAC_7 = 0x135;
        constexpr   XDB::REG_MASK_TYPE QFVI_GDAC_7_DATA = 0xffff;
        constexpr   int QFVI_GDAC_7_DATA_OFFSET = 0;
        constexpr   int QFVI_GDAC_7_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GDAC_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_GDAC_8 = 0x145;
        constexpr   XDB::REG_MASK_TYPE QFVI_GDAC_8_DATA = 0xffff;
        constexpr   int QFVI_GDAC_8_DATA_OFFSET = 0;
        constexpr   int QFVI_GDAC_8_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CDAC_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_CDAC_1 = 0x16;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_1_R1 = 0x8000;
        constexpr   int QFVI_CDAC_1_R1_OFFSET = 15;
        constexpr   int QFVI_CDAC_1_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_1_SPD = 0x4000;
        constexpr   int QFVI_CDAC_1_SPD_OFFSET = 14;
        constexpr   int QFVI_CDAC_1_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_1_PWR = 0x2000;
        constexpr   int QFVI_CDAC_1_PWR_OFFSET = 13;
        constexpr   int QFVI_CDAC_1_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_1_R0 = 0x1000;
        constexpr   int QFVI_CDAC_1_R0_OFFSET = 12;
        constexpr   int QFVI_CDAC_1_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_1_DATA = 0xfff;
        constexpr   int QFVI_CDAC_1_DATA_OFFSET = 0;
        constexpr   int QFVI_CDAC_1_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CDAC_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_CDAC_2 = 0x26;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_2_R1 = 0x8000;
        constexpr   int QFVI_CDAC_2_R1_OFFSET = 15;
        constexpr   int QFVI_CDAC_2_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_2_SPD = 0x4000;
        constexpr   int QFVI_CDAC_2_SPD_OFFSET = 14;
        constexpr   int QFVI_CDAC_2_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_2_PWR = 0x2000;
        constexpr   int QFVI_CDAC_2_PWR_OFFSET = 13;
        constexpr   int QFVI_CDAC_2_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_2_R0 = 0x1000;
        constexpr   int QFVI_CDAC_2_R0_OFFSET = 12;
        constexpr   int QFVI_CDAC_2_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_2_DATA = 0xfff;
        constexpr   int QFVI_CDAC_2_DATA_OFFSET = 0;
        constexpr   int QFVI_CDAC_2_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CDAC_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_CDAC_3 = 0x36;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_3_R1 = 0x8000;
        constexpr   int QFVI_CDAC_3_R1_OFFSET = 15;
        constexpr   int QFVI_CDAC_3_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_3_SPD = 0x4000;
        constexpr   int QFVI_CDAC_3_SPD_OFFSET = 14;
        constexpr   int QFVI_CDAC_3_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_3_PWR = 0x2000;
        constexpr   int QFVI_CDAC_3_PWR_OFFSET = 13;
        constexpr   int QFVI_CDAC_3_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_3_R0 = 0x1000;
        constexpr   int QFVI_CDAC_3_R0_OFFSET = 12;
        constexpr   int QFVI_CDAC_3_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_3_DATA = 0xfff;
        constexpr   int QFVI_CDAC_3_DATA_OFFSET = 0;
        constexpr   int QFVI_CDAC_3_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CDAC_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_CDAC_4 = 0x46;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_4_R1 = 0x8000;
        constexpr   int QFVI_CDAC_4_R1_OFFSET = 15;
        constexpr   int QFVI_CDAC_4_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_4_SPD = 0x4000;
        constexpr   int QFVI_CDAC_4_SPD_OFFSET = 14;
        constexpr   int QFVI_CDAC_4_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_4_PWR = 0x2000;
        constexpr   int QFVI_CDAC_4_PWR_OFFSET = 13;
        constexpr   int QFVI_CDAC_4_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_4_R0 = 0x1000;
        constexpr   int QFVI_CDAC_4_R0_OFFSET = 12;
        constexpr   int QFVI_CDAC_4_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_4_DATA = 0xfff;
        constexpr   int QFVI_CDAC_4_DATA_OFFSET = 0;
        constexpr   int QFVI_CDAC_4_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CDAC_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_CDAC_5 = 0x116;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_5_R1 = 0x8000;
        constexpr   int QFVI_CDAC_5_R1_OFFSET = 15;
        constexpr   int QFVI_CDAC_5_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_5_SPD = 0x4000;
        constexpr   int QFVI_CDAC_5_SPD_OFFSET = 14;
        constexpr   int QFVI_CDAC_5_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_5_PWR = 0x2000;
        constexpr   int QFVI_CDAC_5_PWR_OFFSET = 13;
        constexpr   int QFVI_CDAC_5_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_5_R0 = 0x1000;
        constexpr   int QFVI_CDAC_5_R0_OFFSET = 12;
        constexpr   int QFVI_CDAC_5_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_5_DATA = 0xfff;
        constexpr   int QFVI_CDAC_5_DATA_OFFSET = 0;
        constexpr   int QFVI_CDAC_5_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CDAC_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_CDAC_6 = 0x126;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_6_R1 = 0x8000;
        constexpr   int QFVI_CDAC_6_R1_OFFSET = 15;
        constexpr   int QFVI_CDAC_6_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_6_SPD = 0x4000;
        constexpr   int QFVI_CDAC_6_SPD_OFFSET = 14;
        constexpr   int QFVI_CDAC_6_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_6_PWR = 0x2000;
        constexpr   int QFVI_CDAC_6_PWR_OFFSET = 13;
        constexpr   int QFVI_CDAC_6_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_6_R0 = 0x1000;
        constexpr   int QFVI_CDAC_6_R0_OFFSET = 12;
        constexpr   int QFVI_CDAC_6_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_6_DATA = 0xfff;
        constexpr   int QFVI_CDAC_6_DATA_OFFSET = 0;
        constexpr   int QFVI_CDAC_6_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CDAC_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_CDAC_7 = 0x136;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_7_R1 = 0x8000;
        constexpr   int QFVI_CDAC_7_R1_OFFSET = 15;
        constexpr   int QFVI_CDAC_7_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_7_SPD = 0x4000;
        constexpr   int QFVI_CDAC_7_SPD_OFFSET = 14;
        constexpr   int QFVI_CDAC_7_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_7_PWR = 0x2000;
        constexpr   int QFVI_CDAC_7_PWR_OFFSET = 13;
        constexpr   int QFVI_CDAC_7_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_7_R0 = 0x1000;
        constexpr   int QFVI_CDAC_7_R0_OFFSET = 12;
        constexpr   int QFVI_CDAC_7_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_7_DATA = 0xfff;
        constexpr   int QFVI_CDAC_7_DATA_OFFSET = 0;
        constexpr   int QFVI_CDAC_7_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_CDAC_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_CDAC_8 = 0x146;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_8_R1 = 0x8000;
        constexpr   int QFVI_CDAC_8_R1_OFFSET = 15;
        constexpr   int QFVI_CDAC_8_R1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_8_SPD = 0x4000;
        constexpr   int QFVI_CDAC_8_SPD_OFFSET = 14;
        constexpr   int QFVI_CDAC_8_SPD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_8_PWR = 0x2000;
        constexpr   int QFVI_CDAC_8_PWR_OFFSET = 13;
        constexpr   int QFVI_CDAC_8_PWR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_8_R0 = 0x1000;
        constexpr   int QFVI_CDAC_8_R0_OFFSET = 12;
        constexpr   int QFVI_CDAC_8_R0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_CDAC_8_DATA = 0xfff;
        constexpr   int QFVI_CDAC_8_DATA_OFFSET = 0;
        constexpr   int QFVI_CDAC_8_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MMODE_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_MMODE_1 = 0x17;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_1_W3 = 0x400;
        constexpr   int QFVI_MMODE_1_W3_OFFSET = 10;
        constexpr   int QFVI_MMODE_1_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_1_MEAS_MODE = 0x300;
        constexpr   int QFVI_MMODE_1_MEAS_MODE_OFFSET = 8;
        constexpr   int QFVI_MMODE_1_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_1_W2 = 0x80;
        constexpr   int QFVI_MMODE_1_W2_OFFSET = 7;
        constexpr   int QFVI_MMODE_1_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_1_MEAS_GAIN = 0x70;
        constexpr   int QFVI_MMODE_1_MEAS_GAIN_OFFSET = 4;
        constexpr   int QFVI_MMODE_1_MEAS_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_1_W1 = 0x8;
        constexpr   int QFVI_MMODE_1_W1_OFFSET = 3;
        constexpr   int QFVI_MMODE_1_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_1_MR_SW = 0x4;
        constexpr   int QFVI_MMODE_1_MR_SW_OFFSET = 2;
        constexpr   int QFVI_MMODE_1_MR_SW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_1_W0 = 0x2;
        constexpr   int QFVI_MMODE_1_W0_OFFSET = 1;
        constexpr   int QFVI_MMODE_1_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_1_FLT = 0x1;
        constexpr   int QFVI_MMODE_1_FLT_OFFSET = 0;
        constexpr   int QFVI_MMODE_1_FLT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MMODE_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_MMODE_2 = 0x27;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_2_W3 = 0x400;
        constexpr   int QFVI_MMODE_2_W3_OFFSET = 10;
        constexpr   int QFVI_MMODE_2_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_2_MEAS_MODE = 0x300;
        constexpr   int QFVI_MMODE_2_MEAS_MODE_OFFSET = 8;
        constexpr   int QFVI_MMODE_2_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_2_W2 = 0x80;
        constexpr   int QFVI_MMODE_2_W2_OFFSET = 7;
        constexpr   int QFVI_MMODE_2_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_2_MEAS_GAIN = 0x70;
        constexpr   int QFVI_MMODE_2_MEAS_GAIN_OFFSET = 4;
        constexpr   int QFVI_MMODE_2_MEAS_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_2_W1 = 0x8;
        constexpr   int QFVI_MMODE_2_W1_OFFSET = 3;
        constexpr   int QFVI_MMODE_2_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_2_MR_SW = 0x4;
        constexpr   int QFVI_MMODE_2_MR_SW_OFFSET = 2;
        constexpr   int QFVI_MMODE_2_MR_SW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_2_W0 = 0x2;
        constexpr   int QFVI_MMODE_2_W0_OFFSET = 1;
        constexpr   int QFVI_MMODE_2_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_2_FLT = 0x1;
        constexpr   int QFVI_MMODE_2_FLT_OFFSET = 0;
        constexpr   int QFVI_MMODE_2_FLT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MMODE_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_MMODE_3 = 0x37;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_3_W3 = 0x400;
        constexpr   int QFVI_MMODE_3_W3_OFFSET = 10;
        constexpr   int QFVI_MMODE_3_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_3_MEAS_MODE = 0x300;
        constexpr   int QFVI_MMODE_3_MEAS_MODE_OFFSET = 8;
        constexpr   int QFVI_MMODE_3_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_3_W2 = 0x80;
        constexpr   int QFVI_MMODE_3_W2_OFFSET = 7;
        constexpr   int QFVI_MMODE_3_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_3_MEAS_GAIN = 0x70;
        constexpr   int QFVI_MMODE_3_MEAS_GAIN_OFFSET = 4;
        constexpr   int QFVI_MMODE_3_MEAS_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_3_W1 = 0x8;
        constexpr   int QFVI_MMODE_3_W1_OFFSET = 3;
        constexpr   int QFVI_MMODE_3_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_3_MR_SW = 0x4;
        constexpr   int QFVI_MMODE_3_MR_SW_OFFSET = 2;
        constexpr   int QFVI_MMODE_3_MR_SW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_3_W0 = 0x2;
        constexpr   int QFVI_MMODE_3_W0_OFFSET = 1;
        constexpr   int QFVI_MMODE_3_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_3_FLT = 0x1;
        constexpr   int QFVI_MMODE_3_FLT_OFFSET = 0;
        constexpr   int QFVI_MMODE_3_FLT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MMODE_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_MMODE_4 = 0x47;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_4_W3 = 0x400;
        constexpr   int QFVI_MMODE_4_W3_OFFSET = 10;
        constexpr   int QFVI_MMODE_4_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_4_MEAS_MODE = 0x300;
        constexpr   int QFVI_MMODE_4_MEAS_MODE_OFFSET = 8;
        constexpr   int QFVI_MMODE_4_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_4_W2 = 0x80;
        constexpr   int QFVI_MMODE_4_W2_OFFSET = 7;
        constexpr   int QFVI_MMODE_4_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_4_MEAS_GAIN = 0x70;
        constexpr   int QFVI_MMODE_4_MEAS_GAIN_OFFSET = 4;
        constexpr   int QFVI_MMODE_4_MEAS_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_4_W1 = 0x8;
        constexpr   int QFVI_MMODE_4_W1_OFFSET = 3;
        constexpr   int QFVI_MMODE_4_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_4_MR_SW = 0x4;
        constexpr   int QFVI_MMODE_4_MR_SW_OFFSET = 2;
        constexpr   int QFVI_MMODE_4_MR_SW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_4_W0 = 0x2;
        constexpr   int QFVI_MMODE_4_W0_OFFSET = 1;
        constexpr   int QFVI_MMODE_4_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_4_FLT = 0x1;
        constexpr   int QFVI_MMODE_4_FLT_OFFSET = 0;
        constexpr   int QFVI_MMODE_4_FLT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MMODE_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_MMODE_5 = 0x117;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_5_W3 = 0x400;
        constexpr   int QFVI_MMODE_5_W3_OFFSET = 10;
        constexpr   int QFVI_MMODE_5_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_5_MEAS_MODE = 0x300;
        constexpr   int QFVI_MMODE_5_MEAS_MODE_OFFSET = 8;
        constexpr   int QFVI_MMODE_5_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_5_W2 = 0x80;
        constexpr   int QFVI_MMODE_5_W2_OFFSET = 7;
        constexpr   int QFVI_MMODE_5_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_5_MEAS_GAIN = 0x70;
        constexpr   int QFVI_MMODE_5_MEAS_GAIN_OFFSET = 4;
        constexpr   int QFVI_MMODE_5_MEAS_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_5_W1 = 0x8;
        constexpr   int QFVI_MMODE_5_W1_OFFSET = 3;
        constexpr   int QFVI_MMODE_5_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_5_MR_SW = 0x4;
        constexpr   int QFVI_MMODE_5_MR_SW_OFFSET = 2;
        constexpr   int QFVI_MMODE_5_MR_SW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_5_W0 = 0x2;
        constexpr   int QFVI_MMODE_5_W0_OFFSET = 1;
        constexpr   int QFVI_MMODE_5_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_5_FLT = 0x1;
        constexpr   int QFVI_MMODE_5_FLT_OFFSET = 0;
        constexpr   int QFVI_MMODE_5_FLT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MMODE_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_MMODE_6 = 0x127;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_6_W3 = 0x400;
        constexpr   int QFVI_MMODE_6_W3_OFFSET = 10;
        constexpr   int QFVI_MMODE_6_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_6_MEAS_MODE = 0x300;
        constexpr   int QFVI_MMODE_6_MEAS_MODE_OFFSET = 8;
        constexpr   int QFVI_MMODE_6_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_6_W2 = 0x80;
        constexpr   int QFVI_MMODE_6_W2_OFFSET = 7;
        constexpr   int QFVI_MMODE_6_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_6_MEAS_GAIN = 0x70;
        constexpr   int QFVI_MMODE_6_MEAS_GAIN_OFFSET = 4;
        constexpr   int QFVI_MMODE_6_MEAS_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_6_W1 = 0x8;
        constexpr   int QFVI_MMODE_6_W1_OFFSET = 3;
        constexpr   int QFVI_MMODE_6_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_6_MR_SW = 0x4;
        constexpr   int QFVI_MMODE_6_MR_SW_OFFSET = 2;
        constexpr   int QFVI_MMODE_6_MR_SW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_6_W0 = 0x2;
        constexpr   int QFVI_MMODE_6_W0_OFFSET = 1;
        constexpr   int QFVI_MMODE_6_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_6_FLT = 0x1;
        constexpr   int QFVI_MMODE_6_FLT_OFFSET = 0;
        constexpr   int QFVI_MMODE_6_FLT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MMODE_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_MMODE_7 = 0x137;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_7_W3 = 0x400;
        constexpr   int QFVI_MMODE_7_W3_OFFSET = 10;
        constexpr   int QFVI_MMODE_7_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_7_MEAS_MODE = 0x300;
        constexpr   int QFVI_MMODE_7_MEAS_MODE_OFFSET = 8;
        constexpr   int QFVI_MMODE_7_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_7_W2 = 0x80;
        constexpr   int QFVI_MMODE_7_W2_OFFSET = 7;
        constexpr   int QFVI_MMODE_7_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_7_MEAS_GAIN = 0x70;
        constexpr   int QFVI_MMODE_7_MEAS_GAIN_OFFSET = 4;
        constexpr   int QFVI_MMODE_7_MEAS_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_7_W1 = 0x8;
        constexpr   int QFVI_MMODE_7_W1_OFFSET = 3;
        constexpr   int QFVI_MMODE_7_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_7_MR_SW = 0x4;
        constexpr   int QFVI_MMODE_7_MR_SW_OFFSET = 2;
        constexpr   int QFVI_MMODE_7_MR_SW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_7_W0 = 0x2;
        constexpr   int QFVI_MMODE_7_W0_OFFSET = 1;
        constexpr   int QFVI_MMODE_7_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_7_FLT = 0x1;
        constexpr   int QFVI_MMODE_7_FLT_OFFSET = 0;
        constexpr   int QFVI_MMODE_7_FLT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MMODE_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_MMODE_8 = 0x147;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_8_W3 = 0x400;
        constexpr   int QFVI_MMODE_8_W3_OFFSET = 10;
        constexpr   int QFVI_MMODE_8_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_8_MEAS_MODE = 0x300;
        constexpr   int QFVI_MMODE_8_MEAS_MODE_OFFSET = 8;
        constexpr   int QFVI_MMODE_8_MEAS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_8_W2 = 0x80;
        constexpr   int QFVI_MMODE_8_W2_OFFSET = 7;
        constexpr   int QFVI_MMODE_8_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_8_MEAS_GAIN = 0x70;
        constexpr   int QFVI_MMODE_8_MEAS_GAIN_OFFSET = 4;
        constexpr   int QFVI_MMODE_8_MEAS_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_8_W1 = 0x8;
        constexpr   int QFVI_MMODE_8_W1_OFFSET = 3;
        constexpr   int QFVI_MMODE_8_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_8_MR_SW = 0x4;
        constexpr   int QFVI_MMODE_8_MR_SW_OFFSET = 2;
        constexpr   int QFVI_MMODE_8_MR_SW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_8_W0 = 0x2;
        constexpr   int QFVI_MMODE_8_W0_OFFSET = 1;
        constexpr   int QFVI_MMODE_8_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MMODE_8_FLT = 0x1;
        constexpr   int QFVI_MMODE_8_FLT_OFFSET = 0;
        constexpr   int QFVI_MMODE_8_FLT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_1 = 0x18;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_1_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_1_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_1_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_2 = 0x28;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_2_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_2_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_2_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_3 = 0x38;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_3_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_3_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_3_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_4 = 0x48;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_4_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_4_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_4_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_5 = 0x118;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_5_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_5_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_5_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_6 = 0x128;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_6_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_6_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_6_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_7 = 0x138;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_7_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_7_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_7_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_8 = 0x148;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_8_SAMPLE_NUMBER = 0x7fff;
        constexpr   int QFVI_MSMPL_8_SAMPLE_NUMBER_OFFSET = 0;
        constexpr   int QFVI_MSMPL_8_SAMPLE_NUMBER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MDLY_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_MDLY_1 = 0x19;
        constexpr   XDB::REG_MASK_TYPE QFVI_MDLY_1_DELAY = 0x7fff;
        constexpr   int QFVI_MDLY_1_DELAY_OFFSET = 0;
        constexpr   int QFVI_MDLY_1_DELAY_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MDLY_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_MDLY_2 = 0x29;
        constexpr   XDB::REG_MASK_TYPE QFVI_MDLY_2_DELAY = 0x7fff;
        constexpr   int QFVI_MDLY_2_DELAY_OFFSET = 0;
        constexpr   int QFVI_MDLY_2_DELAY_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MDLY_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_MDLY_3 = 0x39;
        constexpr   XDB::REG_MASK_TYPE QFVI_MDLY_3_DELAY = 0x7fff;
        constexpr   int QFVI_MDLY_3_DELAY_OFFSET = 0;
        constexpr   int QFVI_MDLY_3_DELAY_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MDLY_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_MDLY_4 = 0x49;
        constexpr   XDB::REG_MASK_TYPE QFVI_MDLY_4_DELAY = 0x7fff;
        constexpr   int QFVI_MDLY_4_DELAY_OFFSET = 0;
        constexpr   int QFVI_MDLY_4_DELAY_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MDLY_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_MDLY_5 = 0x119;
        constexpr   XDB::REG_MASK_TYPE QFVI_MDLY_5_DELAY = 0x7fff;
        constexpr   int QFVI_MDLY_5_DELAY_OFFSET = 0;
        constexpr   int QFVI_MDLY_5_DELAY_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MDLY_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_MDLY_6 = 0x129;
        constexpr   XDB::REG_MASK_TYPE QFVI_MDLY_6_DELAY = 0x7fff;
        constexpr   int QFVI_MDLY_6_DELAY_OFFSET = 0;
        constexpr   int QFVI_MDLY_6_DELAY_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MDLY_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_MDLY_7 = 0x139;
        constexpr   XDB::REG_MASK_TYPE QFVI_MDLY_7_DELAY = 0x7fff;
        constexpr   int QFVI_MDLY_7_DELAY_OFFSET = 0;
        constexpr   int QFVI_MDLY_7_DELAY_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MDLY_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_MDLY_8 = 0x149;
        constexpr   XDB::REG_MASK_TYPE QFVI_MDLY_8_DELAY = 0x7fff;
        constexpr   int QFVI_MDLY_8_DELAY_OFFSET = 0;
        constexpr   int QFVI_MDLY_8_DELAY_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_CNT_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_CNT_1 = 0x1a;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_CNT_1_SAMPLE_COUNT = 0x7fff;
        constexpr   int QFVI_MSMPL_CNT_1_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int QFVI_MSMPL_CNT_1_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_CNT_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_CNT_2 = 0x2a;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_CNT_2_SAMPLE_COUNT = 0x7fff;
        constexpr   int QFVI_MSMPL_CNT_2_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int QFVI_MSMPL_CNT_2_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_CNT_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_CNT_3 = 0x3a;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_CNT_3_SAMPLE_COUNT = 0x7fff;
        constexpr   int QFVI_MSMPL_CNT_3_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int QFVI_MSMPL_CNT_3_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_CNT_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_CNT_4 = 0x4a;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_CNT_4_SAMPLE_COUNT = 0x7fff;
        constexpr   int QFVI_MSMPL_CNT_4_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int QFVI_MSMPL_CNT_4_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_CNT_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_CNT_5 = 0x11a;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_CNT_5_SAMPLE_COUNT = 0x7fff;
        constexpr   int QFVI_MSMPL_CNT_5_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int QFVI_MSMPL_CNT_5_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_CNT_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_CNT_6 = 0x12a;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_CNT_6_SAMPLE_COUNT = 0x7fff;
        constexpr   int QFVI_MSMPL_CNT_6_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int QFVI_MSMPL_CNT_6_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_CNT_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_CNT_7 = 0x13a;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_CNT_7_SAMPLE_COUNT = 0x7fff;
        constexpr   int QFVI_MSMPL_CNT_7_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int QFVI_MSMPL_CNT_7_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MSMPL_CNT_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_MSMPL_CNT_8 = 0x14a;
        constexpr   XDB::REG_MASK_TYPE QFVI_MSMPL_CNT_8_SAMPLE_COUNT = 0x7fff;
        constexpr   int QFVI_MSMPL_CNT_8_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int QFVI_MSMPL_CNT_8_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_OFF_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_OFF_1 = 0x1b;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_1_W1412 = 0x8000;
        constexpr   int QFVI_GATE_OFF_1_W1412_OFFSET = 15;
        constexpr   int QFVI_GATE_OFF_1_W1412_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_1_OFF_MODE = 0x7000;
        constexpr   int QFVI_GATE_OFF_1_OFF_MODE_OFFSET = 12;
        constexpr   int QFVI_GATE_OFF_1_OFF_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_1_W108 = 0x800;
        constexpr   int QFVI_GATE_OFF_1_W108_OFFSET = 11;
        constexpr   int QFVI_GATE_OFF_1_W108_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_1_OFF_IR = 0x700;
        constexpr   int QFVI_GATE_OFF_1_OFF_IR_OFFSET = 8;
        constexpr   int QFVI_GATE_OFF_1_OFF_IR_RESET = 0xb;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_1_W54 = 0x40;
        constexpr   int QFVI_GATE_OFF_1_W54_OFFSET = 6;
        constexpr   int QFVI_GATE_OFF_1_W54_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_1_MEAS_SEL = 0x30;
        constexpr   int QFVI_GATE_OFF_1_MEAS_SEL_OFFSET = 4;
        constexpr   int QFVI_GATE_OFF_1_MEAS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_1_W2 = 0x8;
        constexpr   int QFVI_GATE_OFF_1_W2_OFFSET = 3;
        constexpr   int QFVI_GATE_OFF_1_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_1_SP = 0x4;
        constexpr   int QFVI_GATE_OFF_1_SP_OFFSET = 2;
        constexpr   int QFVI_GATE_OFF_1_SP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_1_W0 = 0x2;
        constexpr   int QFVI_GATE_OFF_1_W0_OFFSET = 1;
        constexpr   int QFVI_GATE_OFF_1_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_1_IS = 0x1;
        constexpr   int QFVI_GATE_OFF_1_IS_OFFSET = 0;
        constexpr   int QFVI_GATE_OFF_1_IS_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_OFF_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_OFF_2 = 0x2b;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_2_W1412 = 0x8000;
        constexpr   int QFVI_GATE_OFF_2_W1412_OFFSET = 15;
        constexpr   int QFVI_GATE_OFF_2_W1412_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_2_OFF_MODE = 0x7000;
        constexpr   int QFVI_GATE_OFF_2_OFF_MODE_OFFSET = 12;
        constexpr   int QFVI_GATE_OFF_2_OFF_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_2_W108 = 0x800;
        constexpr   int QFVI_GATE_OFF_2_W108_OFFSET = 11;
        constexpr   int QFVI_GATE_OFF_2_W108_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_2_OFF_IR = 0x700;
        constexpr   int QFVI_GATE_OFF_2_OFF_IR_OFFSET = 8;
        constexpr   int QFVI_GATE_OFF_2_OFF_IR_RESET = 0xb;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_2_W54 = 0x40;
        constexpr   int QFVI_GATE_OFF_2_W54_OFFSET = 6;
        constexpr   int QFVI_GATE_OFF_2_W54_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_2_MEAS_SEL = 0x30;
        constexpr   int QFVI_GATE_OFF_2_MEAS_SEL_OFFSET = 4;
        constexpr   int QFVI_GATE_OFF_2_MEAS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_2_W2 = 0x8;
        constexpr   int QFVI_GATE_OFF_2_W2_OFFSET = 3;
        constexpr   int QFVI_GATE_OFF_2_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_2_SP = 0x4;
        constexpr   int QFVI_GATE_OFF_2_SP_OFFSET = 2;
        constexpr   int QFVI_GATE_OFF_2_SP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_2_W0 = 0x2;
        constexpr   int QFVI_GATE_OFF_2_W0_OFFSET = 1;
        constexpr   int QFVI_GATE_OFF_2_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_2_IS = 0x1;
        constexpr   int QFVI_GATE_OFF_2_IS_OFFSET = 0;
        constexpr   int QFVI_GATE_OFF_2_IS_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_OFF_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_OFF_3 = 0x3b;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_3_W1412 = 0x8000;
        constexpr   int QFVI_GATE_OFF_3_W1412_OFFSET = 15;
        constexpr   int QFVI_GATE_OFF_3_W1412_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_3_OFF_MODE = 0x7000;
        constexpr   int QFVI_GATE_OFF_3_OFF_MODE_OFFSET = 12;
        constexpr   int QFVI_GATE_OFF_3_OFF_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_3_W108 = 0x800;
        constexpr   int QFVI_GATE_OFF_3_W108_OFFSET = 11;
        constexpr   int QFVI_GATE_OFF_3_W108_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_3_OFF_IR = 0x700;
        constexpr   int QFVI_GATE_OFF_3_OFF_IR_OFFSET = 8;
        constexpr   int QFVI_GATE_OFF_3_OFF_IR_RESET = 0xb;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_3_W54 = 0x40;
        constexpr   int QFVI_GATE_OFF_3_W54_OFFSET = 6;
        constexpr   int QFVI_GATE_OFF_3_W54_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_3_MEAS_SEL = 0x30;
        constexpr   int QFVI_GATE_OFF_3_MEAS_SEL_OFFSET = 4;
        constexpr   int QFVI_GATE_OFF_3_MEAS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_3_W2 = 0x8;
        constexpr   int QFVI_GATE_OFF_3_W2_OFFSET = 3;
        constexpr   int QFVI_GATE_OFF_3_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_3_SP = 0x4;
        constexpr   int QFVI_GATE_OFF_3_SP_OFFSET = 2;
        constexpr   int QFVI_GATE_OFF_3_SP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_3_W0 = 0x2;
        constexpr   int QFVI_GATE_OFF_3_W0_OFFSET = 1;
        constexpr   int QFVI_GATE_OFF_3_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_3_IS = 0x1;
        constexpr   int QFVI_GATE_OFF_3_IS_OFFSET = 0;
        constexpr   int QFVI_GATE_OFF_3_IS_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_OFF_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_OFF_4 = 0x4b;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_4_W1412 = 0x8000;
        constexpr   int QFVI_GATE_OFF_4_W1412_OFFSET = 15;
        constexpr   int QFVI_GATE_OFF_4_W1412_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_4_OFF_MODE = 0x7000;
        constexpr   int QFVI_GATE_OFF_4_OFF_MODE_OFFSET = 12;
        constexpr   int QFVI_GATE_OFF_4_OFF_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_4_W108 = 0x800;
        constexpr   int QFVI_GATE_OFF_4_W108_OFFSET = 11;
        constexpr   int QFVI_GATE_OFF_4_W108_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_4_OFF_IR = 0x700;
        constexpr   int QFVI_GATE_OFF_4_OFF_IR_OFFSET = 8;
        constexpr   int QFVI_GATE_OFF_4_OFF_IR_RESET = 0xb;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_4_W54 = 0x40;
        constexpr   int QFVI_GATE_OFF_4_W54_OFFSET = 6;
        constexpr   int QFVI_GATE_OFF_4_W54_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_4_MEAS_SEL = 0x30;
        constexpr   int QFVI_GATE_OFF_4_MEAS_SEL_OFFSET = 4;
        constexpr   int QFVI_GATE_OFF_4_MEAS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_4_W2 = 0x8;
        constexpr   int QFVI_GATE_OFF_4_W2_OFFSET = 3;
        constexpr   int QFVI_GATE_OFF_4_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_4_SP = 0x4;
        constexpr   int QFVI_GATE_OFF_4_SP_OFFSET = 2;
        constexpr   int QFVI_GATE_OFF_4_SP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_4_W0 = 0x2;
        constexpr   int QFVI_GATE_OFF_4_W0_OFFSET = 1;
        constexpr   int QFVI_GATE_OFF_4_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_4_IS = 0x1;
        constexpr   int QFVI_GATE_OFF_4_IS_OFFSET = 0;
        constexpr   int QFVI_GATE_OFF_4_IS_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_OFF_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_OFF_5 = 0x11b;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_5_W1412 = 0x8000;
        constexpr   int QFVI_GATE_OFF_5_W1412_OFFSET = 15;
        constexpr   int QFVI_GATE_OFF_5_W1412_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_5_OFF_MODE = 0x7000;
        constexpr   int QFVI_GATE_OFF_5_OFF_MODE_OFFSET = 12;
        constexpr   int QFVI_GATE_OFF_5_OFF_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_5_W108 = 0x800;
        constexpr   int QFVI_GATE_OFF_5_W108_OFFSET = 11;
        constexpr   int QFVI_GATE_OFF_5_W108_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_5_OFF_IR = 0x700;
        constexpr   int QFVI_GATE_OFF_5_OFF_IR_OFFSET = 8;
        constexpr   int QFVI_GATE_OFF_5_OFF_IR_RESET = 0xb;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_5_W54 = 0x40;
        constexpr   int QFVI_GATE_OFF_5_W54_OFFSET = 6;
        constexpr   int QFVI_GATE_OFF_5_W54_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_5_MEAS_SEL = 0x30;
        constexpr   int QFVI_GATE_OFF_5_MEAS_SEL_OFFSET = 4;
        constexpr   int QFVI_GATE_OFF_5_MEAS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_5_W2 = 0x8;
        constexpr   int QFVI_GATE_OFF_5_W2_OFFSET = 3;
        constexpr   int QFVI_GATE_OFF_5_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_5_SP = 0x4;
        constexpr   int QFVI_GATE_OFF_5_SP_OFFSET = 2;
        constexpr   int QFVI_GATE_OFF_5_SP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_5_W0 = 0x2;
        constexpr   int QFVI_GATE_OFF_5_W0_OFFSET = 1;
        constexpr   int QFVI_GATE_OFF_5_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_5_IS = 0x1;
        constexpr   int QFVI_GATE_OFF_5_IS_OFFSET = 0;
        constexpr   int QFVI_GATE_OFF_5_IS_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_OFF_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_OFF_6 = 0x12b;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_6_W1412 = 0x8000;
        constexpr   int QFVI_GATE_OFF_6_W1412_OFFSET = 15;
        constexpr   int QFVI_GATE_OFF_6_W1412_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_6_OFF_MODE = 0x7000;
        constexpr   int QFVI_GATE_OFF_6_OFF_MODE_OFFSET = 12;
        constexpr   int QFVI_GATE_OFF_6_OFF_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_6_W108 = 0x800;
        constexpr   int QFVI_GATE_OFF_6_W108_OFFSET = 11;
        constexpr   int QFVI_GATE_OFF_6_W108_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_6_OFF_IR = 0x700;
        constexpr   int QFVI_GATE_OFF_6_OFF_IR_OFFSET = 8;
        constexpr   int QFVI_GATE_OFF_6_OFF_IR_RESET = 0xb;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_6_W54 = 0x40;
        constexpr   int QFVI_GATE_OFF_6_W54_OFFSET = 6;
        constexpr   int QFVI_GATE_OFF_6_W54_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_6_MEAS_SEL = 0x30;
        constexpr   int QFVI_GATE_OFF_6_MEAS_SEL_OFFSET = 4;
        constexpr   int QFVI_GATE_OFF_6_MEAS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_6_W2 = 0x8;
        constexpr   int QFVI_GATE_OFF_6_W2_OFFSET = 3;
        constexpr   int QFVI_GATE_OFF_6_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_6_SP = 0x4;
        constexpr   int QFVI_GATE_OFF_6_SP_OFFSET = 2;
        constexpr   int QFVI_GATE_OFF_6_SP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_6_W0 = 0x2;
        constexpr   int QFVI_GATE_OFF_6_W0_OFFSET = 1;
        constexpr   int QFVI_GATE_OFF_6_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_6_IS = 0x1;
        constexpr   int QFVI_GATE_OFF_6_IS_OFFSET = 0;
        constexpr   int QFVI_GATE_OFF_6_IS_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_OFF_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_OFF_7 = 0x13b;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_7_W1412 = 0x8000;
        constexpr   int QFVI_GATE_OFF_7_W1412_OFFSET = 15;
        constexpr   int QFVI_GATE_OFF_7_W1412_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_7_OFF_MODE = 0x7000;
        constexpr   int QFVI_GATE_OFF_7_OFF_MODE_OFFSET = 12;
        constexpr   int QFVI_GATE_OFF_7_OFF_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_7_W108 = 0x800;
        constexpr   int QFVI_GATE_OFF_7_W108_OFFSET = 11;
        constexpr   int QFVI_GATE_OFF_7_W108_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_7_OFF_IR = 0x700;
        constexpr   int QFVI_GATE_OFF_7_OFF_IR_OFFSET = 8;
        constexpr   int QFVI_GATE_OFF_7_OFF_IR_RESET = 0xb;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_7_W54 = 0x40;
        constexpr   int QFVI_GATE_OFF_7_W54_OFFSET = 6;
        constexpr   int QFVI_GATE_OFF_7_W54_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_7_MEAS_SEL = 0x30;
        constexpr   int QFVI_GATE_OFF_7_MEAS_SEL_OFFSET = 4;
        constexpr   int QFVI_GATE_OFF_7_MEAS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_7_W2 = 0x8;
        constexpr   int QFVI_GATE_OFF_7_W2_OFFSET = 3;
        constexpr   int QFVI_GATE_OFF_7_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_7_SP = 0x4;
        constexpr   int QFVI_GATE_OFF_7_SP_OFFSET = 2;
        constexpr   int QFVI_GATE_OFF_7_SP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_7_W0 = 0x2;
        constexpr   int QFVI_GATE_OFF_7_W0_OFFSET = 1;
        constexpr   int QFVI_GATE_OFF_7_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_7_IS = 0x1;
        constexpr   int QFVI_GATE_OFF_7_IS_OFFSET = 0;
        constexpr   int QFVI_GATE_OFF_7_IS_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_GATE_OFF_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_GATE_OFF_8 = 0x14b;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_8_W1412 = 0x8000;
        constexpr   int QFVI_GATE_OFF_8_W1412_OFFSET = 15;
        constexpr   int QFVI_GATE_OFF_8_W1412_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_8_OFF_MODE = 0x7000;
        constexpr   int QFVI_GATE_OFF_8_OFF_MODE_OFFSET = 12;
        constexpr   int QFVI_GATE_OFF_8_OFF_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_8_W108 = 0x800;
        constexpr   int QFVI_GATE_OFF_8_W108_OFFSET = 11;
        constexpr   int QFVI_GATE_OFF_8_W108_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_8_OFF_IR = 0x700;
        constexpr   int QFVI_GATE_OFF_8_OFF_IR_OFFSET = 8;
        constexpr   int QFVI_GATE_OFF_8_OFF_IR_RESET = 0xb;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_8_W54 = 0x40;
        constexpr   int QFVI_GATE_OFF_8_W54_OFFSET = 6;
        constexpr   int QFVI_GATE_OFF_8_W54_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_8_MEAS_SEL = 0x30;
        constexpr   int QFVI_GATE_OFF_8_MEAS_SEL_OFFSET = 4;
        constexpr   int QFVI_GATE_OFF_8_MEAS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_8_W2 = 0x8;
        constexpr   int QFVI_GATE_OFF_8_W2_OFFSET = 3;
        constexpr   int QFVI_GATE_OFF_8_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_8_SP = 0x4;
        constexpr   int QFVI_GATE_OFF_8_SP_OFFSET = 2;
        constexpr   int QFVI_GATE_OFF_8_SP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_8_W0 = 0x2;
        constexpr   int QFVI_GATE_OFF_8_W0_OFFSET = 1;
        constexpr   int QFVI_GATE_OFF_8_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_GATE_OFF_8_IS = 0x1;
        constexpr   int QFVI_GATE_OFF_8_IS_OFFSET = 0;
        constexpr   int QFVI_GATE_OFF_8_IS_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_CH_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_CH_1 = 0x1c;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_CH_1_DATA = 0xffff;
        constexpr   int QFVI_FIFO_CH_1_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_CH_1_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_CH_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_CH_2 = 0x2c;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_CH_2_DATA = 0xffff;
        constexpr   int QFVI_FIFO_CH_2_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_CH_2_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_CH_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_CH_3 = 0x3c;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_CH_3_DATA = 0xffff;
        constexpr   int QFVI_FIFO_CH_3_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_CH_3_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_CH_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_CH_4 = 0x4c;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_CH_4_DATA = 0xffff;
        constexpr   int QFVI_FIFO_CH_4_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_CH_4_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_CH_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_CH_5 = 0x11c;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_CH_5_DATA = 0xffff;
        constexpr   int QFVI_FIFO_CH_5_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_CH_5_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_CH_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_CH_6 = 0x12c;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_CH_6_DATA = 0xffff;
        constexpr   int QFVI_FIFO_CH_6_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_CH_6_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_CH_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_CH_7 = 0x13c;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_CH_7_DATA = 0xffff;
        constexpr   int QFVI_FIFO_CH_7_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_CH_7_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_FIFO_CH_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_FIFO_CH_8 = 0x14c;
        constexpr   XDB::REG_MASK_TYPE QFVI_FIFO_CH_8_DATA = 0xffff;
        constexpr   int QFVI_FIFO_CH_8_DATA_OFFSET = 0;
        constexpr   int QFVI_FIFO_CH_8_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MONITOR_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_MONITOR_1 = 0x1d;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_1_WE = 0x8000;
        constexpr   int QFVI_MONITOR_1_WE_OFFSET = 15;
        constexpr   int QFVI_MONITOR_1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_1_INDEX = 0x7000;
        constexpr   int QFVI_MONITOR_1_INDEX_OFFSET = 12;
        constexpr   int QFVI_MONITOR_1_INDEX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_1_WE_IMUX = 0x400;
        constexpr   int QFVI_MONITOR_1_WE_IMUX_OFFSET = 10;
        constexpr   int QFVI_MONITOR_1_WE_IMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_1_I_CLMP_TEST = 0x200;
        constexpr   int QFVI_MONITOR_1_I_CLMP_TEST_OFFSET = 9;
        constexpr   int QFVI_MONITOR_1_I_CLMP_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_1_I_MONITOR = 0x1f0;
        constexpr   int QFVI_MONITOR_1_I_MONITOR_OFFSET = 4;
        constexpr   int QFVI_MONITOR_1_I_MONITOR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_1_V_MONITOR = 0xf;
        constexpr   int QFVI_MONITOR_1_V_MONITOR_OFFSET = 0;
        constexpr   int QFVI_MONITOR_1_V_MONITOR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MONITOR_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_MONITOR_2 = 0x2d;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_2_WE = 0x8000;
        constexpr   int QFVI_MONITOR_2_WE_OFFSET = 15;
        constexpr   int QFVI_MONITOR_2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_2_INDEX = 0x7000;
        constexpr   int QFVI_MONITOR_2_INDEX_OFFSET = 12;
        constexpr   int QFVI_MONITOR_2_INDEX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_2_WE_IMUX = 0x400;
        constexpr   int QFVI_MONITOR_2_WE_IMUX_OFFSET = 10;
        constexpr   int QFVI_MONITOR_2_WE_IMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_2_I_CLMP_TEST = 0x200;
        constexpr   int QFVI_MONITOR_2_I_CLMP_TEST_OFFSET = 9;
        constexpr   int QFVI_MONITOR_2_I_CLMP_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_2_I_MONITOR = 0x1f0;
        constexpr   int QFVI_MONITOR_2_I_MONITOR_OFFSET = 4;
        constexpr   int QFVI_MONITOR_2_I_MONITOR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_2_V_MONITOR = 0xf;
        constexpr   int QFVI_MONITOR_2_V_MONITOR_OFFSET = 0;
        constexpr   int QFVI_MONITOR_2_V_MONITOR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MONITOR_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_MONITOR_3 = 0x3d;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_3_WE = 0x8000;
        constexpr   int QFVI_MONITOR_3_WE_OFFSET = 15;
        constexpr   int QFVI_MONITOR_3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_3_INDEX = 0x7000;
        constexpr   int QFVI_MONITOR_3_INDEX_OFFSET = 12;
        constexpr   int QFVI_MONITOR_3_INDEX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_3_WE_IMUX = 0x400;
        constexpr   int QFVI_MONITOR_3_WE_IMUX_OFFSET = 10;
        constexpr   int QFVI_MONITOR_3_WE_IMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_3_I_CLMP_TEST = 0x200;
        constexpr   int QFVI_MONITOR_3_I_CLMP_TEST_OFFSET = 9;
        constexpr   int QFVI_MONITOR_3_I_CLMP_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_3_I_MONITOR = 0x1f0;
        constexpr   int QFVI_MONITOR_3_I_MONITOR_OFFSET = 4;
        constexpr   int QFVI_MONITOR_3_I_MONITOR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_3_V_MONITOR = 0xf;
        constexpr   int QFVI_MONITOR_3_V_MONITOR_OFFSET = 0;
        constexpr   int QFVI_MONITOR_3_V_MONITOR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MONITOR_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_MONITOR_4 = 0x4d;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_4_WE = 0x8000;
        constexpr   int QFVI_MONITOR_4_WE_OFFSET = 15;
        constexpr   int QFVI_MONITOR_4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_4_INDEX = 0x7000;
        constexpr   int QFVI_MONITOR_4_INDEX_OFFSET = 12;
        constexpr   int QFVI_MONITOR_4_INDEX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_4_WE_IMUX = 0x400;
        constexpr   int QFVI_MONITOR_4_WE_IMUX_OFFSET = 10;
        constexpr   int QFVI_MONITOR_4_WE_IMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_4_I_CLMP_TEST = 0x200;
        constexpr   int QFVI_MONITOR_4_I_CLMP_TEST_OFFSET = 9;
        constexpr   int QFVI_MONITOR_4_I_CLMP_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_4_I_MONITOR = 0x1f0;
        constexpr   int QFVI_MONITOR_4_I_MONITOR_OFFSET = 4;
        constexpr   int QFVI_MONITOR_4_I_MONITOR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_4_V_MONITOR = 0xf;
        constexpr   int QFVI_MONITOR_4_V_MONITOR_OFFSET = 0;
        constexpr   int QFVI_MONITOR_4_V_MONITOR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MONITOR_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_MONITOR_5 = 0x11d;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_5_WE = 0x8000;
        constexpr   int QFVI_MONITOR_5_WE_OFFSET = 15;
        constexpr   int QFVI_MONITOR_5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_5_INDEX = 0x7000;
        constexpr   int QFVI_MONITOR_5_INDEX_OFFSET = 12;
        constexpr   int QFVI_MONITOR_5_INDEX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_5_WE_IMUX = 0x400;
        constexpr   int QFVI_MONITOR_5_WE_IMUX_OFFSET = 10;
        constexpr   int QFVI_MONITOR_5_WE_IMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_5_I_CLMP_TEST = 0x200;
        constexpr   int QFVI_MONITOR_5_I_CLMP_TEST_OFFSET = 9;
        constexpr   int QFVI_MONITOR_5_I_CLMP_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_5_I_MONITOR = 0x1f0;
        constexpr   int QFVI_MONITOR_5_I_MONITOR_OFFSET = 4;
        constexpr   int QFVI_MONITOR_5_I_MONITOR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_5_V_MONITOR = 0xf;
        constexpr   int QFVI_MONITOR_5_V_MONITOR_OFFSET = 0;
        constexpr   int QFVI_MONITOR_5_V_MONITOR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MONITOR_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_MONITOR_6 = 0x12d;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_6_WE = 0x8000;
        constexpr   int QFVI_MONITOR_6_WE_OFFSET = 15;
        constexpr   int QFVI_MONITOR_6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_6_INDEX = 0x7000;
        constexpr   int QFVI_MONITOR_6_INDEX_OFFSET = 12;
        constexpr   int QFVI_MONITOR_6_INDEX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_6_WE_IMUX = 0x400;
        constexpr   int QFVI_MONITOR_6_WE_IMUX_OFFSET = 10;
        constexpr   int QFVI_MONITOR_6_WE_IMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_6_I_CLMP_TEST = 0x200;
        constexpr   int QFVI_MONITOR_6_I_CLMP_TEST_OFFSET = 9;
        constexpr   int QFVI_MONITOR_6_I_CLMP_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_6_I_MONITOR = 0x1f0;
        constexpr   int QFVI_MONITOR_6_I_MONITOR_OFFSET = 4;
        constexpr   int QFVI_MONITOR_6_I_MONITOR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_6_V_MONITOR = 0xf;
        constexpr   int QFVI_MONITOR_6_V_MONITOR_OFFSET = 0;
        constexpr   int QFVI_MONITOR_6_V_MONITOR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MONITOR_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_MONITOR_7 = 0x13d;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_7_WE = 0x8000;
        constexpr   int QFVI_MONITOR_7_WE_OFFSET = 15;
        constexpr   int QFVI_MONITOR_7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_7_INDEX = 0x7000;
        constexpr   int QFVI_MONITOR_7_INDEX_OFFSET = 12;
        constexpr   int QFVI_MONITOR_7_INDEX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_7_WE_IMUX = 0x400;
        constexpr   int QFVI_MONITOR_7_WE_IMUX_OFFSET = 10;
        constexpr   int QFVI_MONITOR_7_WE_IMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_7_I_CLMP_TEST = 0x200;
        constexpr   int QFVI_MONITOR_7_I_CLMP_TEST_OFFSET = 9;
        constexpr   int QFVI_MONITOR_7_I_CLMP_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_7_I_MONITOR = 0x1f0;
        constexpr   int QFVI_MONITOR_7_I_MONITOR_OFFSET = 4;
        constexpr   int QFVI_MONITOR_7_I_MONITOR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_7_V_MONITOR = 0xf;
        constexpr   int QFVI_MONITOR_7_V_MONITOR_OFFSET = 0;
        constexpr   int QFVI_MONITOR_7_V_MONITOR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MONITOR_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_MONITOR_8 = 0x14d;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_8_WE = 0x8000;
        constexpr   int QFVI_MONITOR_8_WE_OFFSET = 15;
        constexpr   int QFVI_MONITOR_8_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_8_INDEX = 0x7000;
        constexpr   int QFVI_MONITOR_8_INDEX_OFFSET = 12;
        constexpr   int QFVI_MONITOR_8_INDEX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_8_WE_IMUX = 0x400;
        constexpr   int QFVI_MONITOR_8_WE_IMUX_OFFSET = 10;
        constexpr   int QFVI_MONITOR_8_WE_IMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_8_I_CLMP_TEST = 0x200;
        constexpr   int QFVI_MONITOR_8_I_CLMP_TEST_OFFSET = 9;
        constexpr   int QFVI_MONITOR_8_I_CLMP_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_8_I_MONITOR = 0x1f0;
        constexpr   int QFVI_MONITOR_8_I_MONITOR_OFFSET = 4;
        constexpr   int QFVI_MONITOR_8_I_MONITOR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_MONITOR_8_V_MONITOR = 0xf;
        constexpr   int QFVI_MONITOR_8_V_MONITOR_OFFSET = 0;
        constexpr   int QFVI_MONITOR_8_V_MONITOR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MISC_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_MISC_1 = 0x1e;
        constexpr   XDB::REG_MASK_TYPE QFVI_MISC_1_DATA = 0xffff;
        constexpr   int QFVI_MISC_1_DATA_OFFSET = 0;
        constexpr   int QFVI_MISC_1_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MISC_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_MISC_2 = 0x2e;
        constexpr   XDB::REG_MASK_TYPE QFVI_MISC_2_DATA = 0xffff;
        constexpr   int QFVI_MISC_2_DATA_OFFSET = 0;
        constexpr   int QFVI_MISC_2_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MISC_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_MISC_3 = 0x3e;
        constexpr   XDB::REG_MASK_TYPE QFVI_MISC_3_DATA = 0xffff;
        constexpr   int QFVI_MISC_3_DATA_OFFSET = 0;
        constexpr   int QFVI_MISC_3_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MISC_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_MISC_4 = 0x4e;
        constexpr   XDB::REG_MASK_TYPE QFVI_MISC_4_DATA = 0xffff;
        constexpr   int QFVI_MISC_4_DATA_OFFSET = 0;
        constexpr   int QFVI_MISC_4_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MISC_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_MISC_5 = 0x11e;
        constexpr   XDB::REG_MASK_TYPE QFVI_MISC_5_DATA = 0xffff;
        constexpr   int QFVI_MISC_5_DATA_OFFSET = 0;
        constexpr   int QFVI_MISC_5_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MISC_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_MISC_6 = 0x12e;
        constexpr   XDB::REG_MASK_TYPE QFVI_MISC_6_DATA = 0xffff;
        constexpr   int QFVI_MISC_6_DATA_OFFSET = 0;
        constexpr   int QFVI_MISC_6_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MISC_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_MISC_7 = 0x13e;
        constexpr   XDB::REG_MASK_TYPE QFVI_MISC_7_DATA = 0xffff;
        constexpr   int QFVI_MISC_7_DATA_OFFSET = 0;
        constexpr   int QFVI_MISC_7_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_MISC_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_MISC_8 = 0x14e;
        constexpr   XDB::REG_MASK_TYPE QFVI_MISC_8_DATA = 0xffff;
        constexpr   int QFVI_MISC_8_DATA_OFFSET = 0;
        constexpr   int QFVI_MISC_8_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_TEST_REG_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_TEST_REG_1 = 0x1f;
        constexpr   XDB::REG_MASK_TYPE QFVI_TEST_REG_1_TEST_DATA = 0xffff;
        constexpr   int QFVI_TEST_REG_1_TEST_DATA_OFFSET = 0;
        constexpr   int QFVI_TEST_REG_1_TEST_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_TEST_REG_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_TEST_REG_2 = 0x2f;
        constexpr   XDB::REG_MASK_TYPE QFVI_TEST_REG_2_TEST_DATA = 0xffff;
        constexpr   int QFVI_TEST_REG_2_TEST_DATA_OFFSET = 0;
        constexpr   int QFVI_TEST_REG_2_TEST_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_TEST_REG_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_TEST_REG_3 = 0x3f;
        constexpr   XDB::REG_MASK_TYPE QFVI_TEST_REG_3_TEST_DATA = 0xffff;
        constexpr   int QFVI_TEST_REG_3_TEST_DATA_OFFSET = 0;
        constexpr   int QFVI_TEST_REG_3_TEST_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_TEST_REG_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_TEST_REG_4 = 0x4f;
        constexpr   XDB::REG_MASK_TYPE QFVI_TEST_REG_4_TEST_DATA = 0xffff;
        constexpr   int QFVI_TEST_REG_4_TEST_DATA_OFFSET = 0;
        constexpr   int QFVI_TEST_REG_4_TEST_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_TEST_REG_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_TEST_REG_5 = 0x11f;
        constexpr   XDB::REG_MASK_TYPE QFVI_TEST_REG_5_TEST_DATA = 0xffff;
        constexpr   int QFVI_TEST_REG_5_TEST_DATA_OFFSET = 0;
        constexpr   int QFVI_TEST_REG_5_TEST_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_TEST_REG_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_TEST_REG_6 = 0x12f;
        constexpr   XDB::REG_MASK_TYPE QFVI_TEST_REG_6_TEST_DATA = 0xffff;
        constexpr   int QFVI_TEST_REG_6_TEST_DATA_OFFSET = 0;
        constexpr   int QFVI_TEST_REG_6_TEST_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_TEST_REG_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_TEST_REG_7 = 0x13f;
        constexpr   XDB::REG_MASK_TYPE QFVI_TEST_REG_7_TEST_DATA = 0xffff;
        constexpr   int QFVI_TEST_REG_7_TEST_DATA_OFFSET = 0;
        constexpr   int QFVI_TEST_REG_7_TEST_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_TEST_REG_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_TEST_REG_8 = 0x14f;
        constexpr   XDB::REG_MASK_TYPE QFVI_TEST_REG_8_TEST_DATA = 0xffff;
        constexpr   int QFVI_TEST_REG_8_TEST_DATA_OFFSET = 0;
        constexpr   int QFVI_TEST_REG_8_TEST_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_TDAC_DATA_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_TDAC_DATA_1 = 0x1a0;
        constexpr   XDB::REG_MASK_TYPE QFVI_TDAC_DATA_1_DATA = 0xffff;
        constexpr   int QFVI_TDAC_DATA_1_DATA_OFFSET = 0;
        constexpr   int QFVI_TDAC_DATA_1_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_THR_CTRL_1
        constexpr  XDB::REG_ADDR_TYPE QFVI_THR_CTRL_1 = 0x1a1;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_1_CLR = 0x4000;
        constexpr   int QFVI_THR_CTRL_1_CLR_OFFSET = 14;
        constexpr   int QFVI_THR_CTRL_1_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_1_LDAC = 0x2000;
        constexpr   int QFVI_THR_CTRL_1_LDAC_OFFSET = 13;
        constexpr   int QFVI_THR_CTRL_1_LDAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_1_WE_DR = 0x1000;
        constexpr   int QFVI_THR_CTRL_1_WE_DR_OFFSET = 12;
        constexpr   int QFVI_THR_CTRL_1_WE_DR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_1_DAC_REG = 0xc00;
        constexpr   int QFVI_THR_CTRL_1_DAC_REG_OFFSET = 10;
        constexpr   int QFVI_THR_CTRL_1_DAC_REG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_1_WE_DA = 0x200;
        constexpr   int QFVI_THR_CTRL_1_WE_DA_OFFSET = 9;
        constexpr   int QFVI_THR_CTRL_1_WE_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_1_DAC_ADR = 0x1c0;
        constexpr   int QFVI_THR_CTRL_1_DAC_ADR_OFFSET = 6;
        constexpr   int QFVI_THR_CTRL_1_DAC_ADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_1_LTCH_H = 0x20;
        constexpr   int QFVI_THR_CTRL_1_LTCH_H_OFFSET = 5;
        constexpr   int QFVI_THR_CTRL_1_LTCH_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_1_LTCH_L = 0x10;
        constexpr   int QFVI_THR_CTRL_1_LTCH_L_OFFSET = 4;
        constexpr   int QFVI_THR_CTRL_1_LTCH_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_1_WE_M = 0x8;
        constexpr   int QFVI_THR_CTRL_1_WE_M_OFFSET = 3;
        constexpr   int QFVI_THR_CTRL_1_WE_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_1_MUX = 0x7;
        constexpr   int QFVI_THR_CTRL_1_MUX_OFFSET = 0;
        constexpr   int QFVI_THR_CTRL_1_MUX_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_TDAC_DATA_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_TDAC_DATA_2 = 0x1a2;
        constexpr   XDB::REG_MASK_TYPE QFVI_TDAC_DATA_2_DATA = 0xffff;
        constexpr   int QFVI_TDAC_DATA_2_DATA_OFFSET = 0;
        constexpr   int QFVI_TDAC_DATA_2_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_THR_CTRL_2
        constexpr  XDB::REG_ADDR_TYPE QFVI_THR_CTRL_2 = 0x1a3;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_2_CLR = 0x4000;
        constexpr   int QFVI_THR_CTRL_2_CLR_OFFSET = 14;
        constexpr   int QFVI_THR_CTRL_2_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_2_LDAC = 0x2000;
        constexpr   int QFVI_THR_CTRL_2_LDAC_OFFSET = 13;
        constexpr   int QFVI_THR_CTRL_2_LDAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_2_WE_DR = 0x1000;
        constexpr   int QFVI_THR_CTRL_2_WE_DR_OFFSET = 12;
        constexpr   int QFVI_THR_CTRL_2_WE_DR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_2_DAC_REG = 0xc00;
        constexpr   int QFVI_THR_CTRL_2_DAC_REG_OFFSET = 10;
        constexpr   int QFVI_THR_CTRL_2_DAC_REG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_2_WE_DA = 0x200;
        constexpr   int QFVI_THR_CTRL_2_WE_DA_OFFSET = 9;
        constexpr   int QFVI_THR_CTRL_2_WE_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_2_DAC_ADR = 0x1c0;
        constexpr   int QFVI_THR_CTRL_2_DAC_ADR_OFFSET = 6;
        constexpr   int QFVI_THR_CTRL_2_DAC_ADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_2_LTCH_H = 0x20;
        constexpr   int QFVI_THR_CTRL_2_LTCH_H_OFFSET = 5;
        constexpr   int QFVI_THR_CTRL_2_LTCH_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_2_LTCH_L = 0x10;
        constexpr   int QFVI_THR_CTRL_2_LTCH_L_OFFSET = 4;
        constexpr   int QFVI_THR_CTRL_2_LTCH_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_2_WE_M = 0x8;
        constexpr   int QFVI_THR_CTRL_2_WE_M_OFFSET = 3;
        constexpr   int QFVI_THR_CTRL_2_WE_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_2_MUX = 0x7;
        constexpr   int QFVI_THR_CTRL_2_MUX_OFFSET = 0;
        constexpr   int QFVI_THR_CTRL_2_MUX_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_TDAC_DATA_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_TDAC_DATA_3 = 0x1a4;
        constexpr   XDB::REG_MASK_TYPE QFVI_TDAC_DATA_3_DATA = 0xffff;
        constexpr   int QFVI_TDAC_DATA_3_DATA_OFFSET = 0;
        constexpr   int QFVI_TDAC_DATA_3_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_THR_CTRL_3
        constexpr  XDB::REG_ADDR_TYPE QFVI_THR_CTRL_3 = 0x1a5;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_3_CLR = 0x4000;
        constexpr   int QFVI_THR_CTRL_3_CLR_OFFSET = 14;
        constexpr   int QFVI_THR_CTRL_3_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_3_LDAC = 0x2000;
        constexpr   int QFVI_THR_CTRL_3_LDAC_OFFSET = 13;
        constexpr   int QFVI_THR_CTRL_3_LDAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_3_WE_DR = 0x1000;
        constexpr   int QFVI_THR_CTRL_3_WE_DR_OFFSET = 12;
        constexpr   int QFVI_THR_CTRL_3_WE_DR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_3_DAC_REG = 0xc00;
        constexpr   int QFVI_THR_CTRL_3_DAC_REG_OFFSET = 10;
        constexpr   int QFVI_THR_CTRL_3_DAC_REG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_3_WE_DA = 0x200;
        constexpr   int QFVI_THR_CTRL_3_WE_DA_OFFSET = 9;
        constexpr   int QFVI_THR_CTRL_3_WE_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_3_DAC_ADR = 0x1c0;
        constexpr   int QFVI_THR_CTRL_3_DAC_ADR_OFFSET = 6;
        constexpr   int QFVI_THR_CTRL_3_DAC_ADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_3_LTCH_H = 0x20;
        constexpr   int QFVI_THR_CTRL_3_LTCH_H_OFFSET = 5;
        constexpr   int QFVI_THR_CTRL_3_LTCH_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_3_LTCH_L = 0x10;
        constexpr   int QFVI_THR_CTRL_3_LTCH_L_OFFSET = 4;
        constexpr   int QFVI_THR_CTRL_3_LTCH_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_3_WE_M = 0x8;
        constexpr   int QFVI_THR_CTRL_3_WE_M_OFFSET = 3;
        constexpr   int QFVI_THR_CTRL_3_WE_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_3_MUX = 0x7;
        constexpr   int QFVI_THR_CTRL_3_MUX_OFFSET = 0;
        constexpr   int QFVI_THR_CTRL_3_MUX_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_TDAC_DATA_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_TDAC_DATA_4 = 0x1a6;
        constexpr   XDB::REG_MASK_TYPE QFVI_TDAC_DATA_4_DATA = 0xffff;
        constexpr   int QFVI_TDAC_DATA_4_DATA_OFFSET = 0;
        constexpr   int QFVI_TDAC_DATA_4_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_THR_CTRL_4
        constexpr  XDB::REG_ADDR_TYPE QFVI_THR_CTRL_4 = 0x1a7;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_4_CLR = 0x4000;
        constexpr   int QFVI_THR_CTRL_4_CLR_OFFSET = 14;
        constexpr   int QFVI_THR_CTRL_4_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_4_LDAC = 0x2000;
        constexpr   int QFVI_THR_CTRL_4_LDAC_OFFSET = 13;
        constexpr   int QFVI_THR_CTRL_4_LDAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_4_WE_DR = 0x1000;
        constexpr   int QFVI_THR_CTRL_4_WE_DR_OFFSET = 12;
        constexpr   int QFVI_THR_CTRL_4_WE_DR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_4_DAC_REG = 0xc00;
        constexpr   int QFVI_THR_CTRL_4_DAC_REG_OFFSET = 10;
        constexpr   int QFVI_THR_CTRL_4_DAC_REG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_4_WE_DA = 0x200;
        constexpr   int QFVI_THR_CTRL_4_WE_DA_OFFSET = 9;
        constexpr   int QFVI_THR_CTRL_4_WE_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_4_DAC_ADR = 0x1c0;
        constexpr   int QFVI_THR_CTRL_4_DAC_ADR_OFFSET = 6;
        constexpr   int QFVI_THR_CTRL_4_DAC_ADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_4_LTCH_H = 0x20;
        constexpr   int QFVI_THR_CTRL_4_LTCH_H_OFFSET = 5;
        constexpr   int QFVI_THR_CTRL_4_LTCH_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_4_LTCH_L = 0x10;
        constexpr   int QFVI_THR_CTRL_4_LTCH_L_OFFSET = 4;
        constexpr   int QFVI_THR_CTRL_4_LTCH_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_4_WE_M = 0x8;
        constexpr   int QFVI_THR_CTRL_4_WE_M_OFFSET = 3;
        constexpr   int QFVI_THR_CTRL_4_WE_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_4_MUX = 0x7;
        constexpr   int QFVI_THR_CTRL_4_MUX_OFFSET = 0;
        constexpr   int QFVI_THR_CTRL_4_MUX_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_TDAC_DATA_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_TDAC_DATA_5 = 0x1a8;
        constexpr   XDB::REG_MASK_TYPE QFVI_TDAC_DATA_5_DATA = 0xffff;
        constexpr   int QFVI_TDAC_DATA_5_DATA_OFFSET = 0;
        constexpr   int QFVI_TDAC_DATA_5_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_THR_CTRL_5
        constexpr  XDB::REG_ADDR_TYPE QFVI_THR_CTRL_5 = 0x1a9;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_5_CLR = 0x4000;
        constexpr   int QFVI_THR_CTRL_5_CLR_OFFSET = 14;
        constexpr   int QFVI_THR_CTRL_5_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_5_LDAC = 0x2000;
        constexpr   int QFVI_THR_CTRL_5_LDAC_OFFSET = 13;
        constexpr   int QFVI_THR_CTRL_5_LDAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_5_WE_DR = 0x1000;
        constexpr   int QFVI_THR_CTRL_5_WE_DR_OFFSET = 12;
        constexpr   int QFVI_THR_CTRL_5_WE_DR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_5_DAC_REG = 0xc00;
        constexpr   int QFVI_THR_CTRL_5_DAC_REG_OFFSET = 10;
        constexpr   int QFVI_THR_CTRL_5_DAC_REG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_5_WE_DA = 0x200;
        constexpr   int QFVI_THR_CTRL_5_WE_DA_OFFSET = 9;
        constexpr   int QFVI_THR_CTRL_5_WE_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_5_DAC_ADR = 0x1c0;
        constexpr   int QFVI_THR_CTRL_5_DAC_ADR_OFFSET = 6;
        constexpr   int QFVI_THR_CTRL_5_DAC_ADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_5_LTCH_H = 0x20;
        constexpr   int QFVI_THR_CTRL_5_LTCH_H_OFFSET = 5;
        constexpr   int QFVI_THR_CTRL_5_LTCH_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_5_LTCH_L = 0x10;
        constexpr   int QFVI_THR_CTRL_5_LTCH_L_OFFSET = 4;
        constexpr   int QFVI_THR_CTRL_5_LTCH_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_5_WE_M = 0x8;
        constexpr   int QFVI_THR_CTRL_5_WE_M_OFFSET = 3;
        constexpr   int QFVI_THR_CTRL_5_WE_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_5_MUX = 0x7;
        constexpr   int QFVI_THR_CTRL_5_MUX_OFFSET = 0;
        constexpr   int QFVI_THR_CTRL_5_MUX_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_TDAC_DATA_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_TDAC_DATA_6 = 0x1aa;
        constexpr   XDB::REG_MASK_TYPE QFVI_TDAC_DATA_6_DATA = 0xffff;
        constexpr   int QFVI_TDAC_DATA_6_DATA_OFFSET = 0;
        constexpr   int QFVI_TDAC_DATA_6_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_THR_CTRL_6
        constexpr  XDB::REG_ADDR_TYPE QFVI_THR_CTRL_6 = 0x1ab;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_6_CLR = 0x4000;
        constexpr   int QFVI_THR_CTRL_6_CLR_OFFSET = 14;
        constexpr   int QFVI_THR_CTRL_6_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_6_LDAC = 0x2000;
        constexpr   int QFVI_THR_CTRL_6_LDAC_OFFSET = 13;
        constexpr   int QFVI_THR_CTRL_6_LDAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_6_WE_DR = 0x1000;
        constexpr   int QFVI_THR_CTRL_6_WE_DR_OFFSET = 12;
        constexpr   int QFVI_THR_CTRL_6_WE_DR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_6_DAC_REG = 0xc00;
        constexpr   int QFVI_THR_CTRL_6_DAC_REG_OFFSET = 10;
        constexpr   int QFVI_THR_CTRL_6_DAC_REG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_6_WE_DA = 0x200;
        constexpr   int QFVI_THR_CTRL_6_WE_DA_OFFSET = 9;
        constexpr   int QFVI_THR_CTRL_6_WE_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_6_DAC_ADR = 0x1c0;
        constexpr   int QFVI_THR_CTRL_6_DAC_ADR_OFFSET = 6;
        constexpr   int QFVI_THR_CTRL_6_DAC_ADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_6_LTCH_H = 0x20;
        constexpr   int QFVI_THR_CTRL_6_LTCH_H_OFFSET = 5;
        constexpr   int QFVI_THR_CTRL_6_LTCH_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_6_LTCH_L = 0x10;
        constexpr   int QFVI_THR_CTRL_6_LTCH_L_OFFSET = 4;
        constexpr   int QFVI_THR_CTRL_6_LTCH_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_6_WE_M = 0x8;
        constexpr   int QFVI_THR_CTRL_6_WE_M_OFFSET = 3;
        constexpr   int QFVI_THR_CTRL_6_WE_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_6_MUX = 0x7;
        constexpr   int QFVI_THR_CTRL_6_MUX_OFFSET = 0;
        constexpr   int QFVI_THR_CTRL_6_MUX_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_TDAC_DATA_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_TDAC_DATA_7 = 0x1ac;
        constexpr   XDB::REG_MASK_TYPE QFVI_TDAC_DATA_7_DATA = 0xffff;
        constexpr   int QFVI_TDAC_DATA_7_DATA_OFFSET = 0;
        constexpr   int QFVI_TDAC_DATA_7_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_THR_CTRL_7
        constexpr  XDB::REG_ADDR_TYPE QFVI_THR_CTRL_7 = 0x1ad;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_7_CLR = 0x4000;
        constexpr   int QFVI_THR_CTRL_7_CLR_OFFSET = 14;
        constexpr   int QFVI_THR_CTRL_7_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_7_LDAC = 0x2000;
        constexpr   int QFVI_THR_CTRL_7_LDAC_OFFSET = 13;
        constexpr   int QFVI_THR_CTRL_7_LDAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_7_WE_DR = 0x1000;
        constexpr   int QFVI_THR_CTRL_7_WE_DR_OFFSET = 12;
        constexpr   int QFVI_THR_CTRL_7_WE_DR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_7_DAC_REG = 0xc00;
        constexpr   int QFVI_THR_CTRL_7_DAC_REG_OFFSET = 10;
        constexpr   int QFVI_THR_CTRL_7_DAC_REG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_7_WE_DA = 0x200;
        constexpr   int QFVI_THR_CTRL_7_WE_DA_OFFSET = 9;
        constexpr   int QFVI_THR_CTRL_7_WE_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_7_DAC_ADR = 0x1c0;
        constexpr   int QFVI_THR_CTRL_7_DAC_ADR_OFFSET = 6;
        constexpr   int QFVI_THR_CTRL_7_DAC_ADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_7_LTCH_H = 0x20;
        constexpr   int QFVI_THR_CTRL_7_LTCH_H_OFFSET = 5;
        constexpr   int QFVI_THR_CTRL_7_LTCH_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_7_LTCH_L = 0x10;
        constexpr   int QFVI_THR_CTRL_7_LTCH_L_OFFSET = 4;
        constexpr   int QFVI_THR_CTRL_7_LTCH_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_7_WE_M = 0x8;
        constexpr   int QFVI_THR_CTRL_7_WE_M_OFFSET = 3;
        constexpr   int QFVI_THR_CTRL_7_WE_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_7_MUX = 0x7;
        constexpr   int QFVI_THR_CTRL_7_MUX_OFFSET = 0;
        constexpr   int QFVI_THR_CTRL_7_MUX_RESET = 0x1;
        // Definitions for Big_Address_rev0::QFVI_TDAC_DATA_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_TDAC_DATA_8 = 0x1ae;
        constexpr   XDB::REG_MASK_TYPE QFVI_TDAC_DATA_8_DATA = 0xffff;
        constexpr   int QFVI_TDAC_DATA_8_DATA_OFFSET = 0;
        constexpr   int QFVI_TDAC_DATA_8_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QFVI_THR_CTRL_8
        constexpr  XDB::REG_ADDR_TYPE QFVI_THR_CTRL_8 = 0x1af;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_8_CLR = 0x4000;
        constexpr   int QFVI_THR_CTRL_8_CLR_OFFSET = 14;
        constexpr   int QFVI_THR_CTRL_8_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_8_LDAC = 0x2000;
        constexpr   int QFVI_THR_CTRL_8_LDAC_OFFSET = 13;
        constexpr   int QFVI_THR_CTRL_8_LDAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_8_WE_DR = 0x1000;
        constexpr   int QFVI_THR_CTRL_8_WE_DR_OFFSET = 12;
        constexpr   int QFVI_THR_CTRL_8_WE_DR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_8_DAC_REG = 0xc00;
        constexpr   int QFVI_THR_CTRL_8_DAC_REG_OFFSET = 10;
        constexpr   int QFVI_THR_CTRL_8_DAC_REG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_8_WE_DA = 0x200;
        constexpr   int QFVI_THR_CTRL_8_WE_DA_OFFSET = 9;
        constexpr   int QFVI_THR_CTRL_8_WE_DA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_8_DAC_ADR = 0x1c0;
        constexpr   int QFVI_THR_CTRL_8_DAC_ADR_OFFSET = 6;
        constexpr   int QFVI_THR_CTRL_8_DAC_ADR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_8_LTCH_H = 0x20;
        constexpr   int QFVI_THR_CTRL_8_LTCH_H_OFFSET = 5;
        constexpr   int QFVI_THR_CTRL_8_LTCH_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_8_LTCH_L = 0x10;
        constexpr   int QFVI_THR_CTRL_8_LTCH_L_OFFSET = 4;
        constexpr   int QFVI_THR_CTRL_8_LTCH_L_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_8_WE_M = 0x8;
        constexpr   int QFVI_THR_CTRL_8_WE_M_OFFSET = 3;
        constexpr   int QFVI_THR_CTRL_8_WE_M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QFVI_THR_CTRL_8_MUX = 0x7;
        constexpr   int QFVI_THR_CTRL_8_MUX_OFFSET = 0;
        constexpr   int QFVI_THR_CTRL_8_MUX_RESET = 0x1;
        // End Module Big_Address
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("QFVI");
            // Module Big_Address
            myRegs.add(new XDB::RegisterInfo("QFVI_ANY_REG", QFVI_ANY_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_BDEEPROM", QFVI_BDEEPROM, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("QFVI_BDID", QFVI_BDID, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_BRD_CSR", QFVI_BRD_CSR, 0, 0xfab));
            myRegs.add(new XDB::RegisterInfo("QFVI_BRD_CSR_A", QFVI_BRD_CSR_A, 0, 0xf00));
            myRegs.add(new XDB::RegisterInfo("QFVI_BST_CNT_1", QFVI_BST_CNT_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_BST_CNT_2", QFVI_BST_CNT_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_BST_CNT_3", QFVI_BST_CNT_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_BST_CNT_4", QFVI_BST_CNT_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_BST_CNT_5", QFVI_BST_CNT_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_BST_CNT_6", QFVI_BST_CNT_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_BST_CNT_7", QFVI_BST_CNT_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_BST_CNT_8", QFVI_BST_CNT_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CDAC_1", QFVI_CDAC_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CDAC_2", QFVI_CDAC_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CDAC_3", QFVI_CDAC_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CDAC_4", QFVI_CDAC_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CDAC_5", QFVI_CDAC_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CDAC_6", QFVI_CDAC_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CDAC_7", QFVI_CDAC_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CDAC_8", QFVI_CDAC_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CHAN_RW_STAT_1", QFVI_CHAN_RW_STAT_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CHAN_RW_STAT_2", QFVI_CHAN_RW_STAT_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CHAN_RW_STAT_3", QFVI_CHAN_RW_STAT_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CHAN_RW_STAT_4", QFVI_CHAN_RW_STAT_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CHAN_RW_STAT_5", QFVI_CHAN_RW_STAT_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CHAN_RW_STAT_6", QFVI_CHAN_RW_STAT_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CHAN_RW_STAT_7", QFVI_CHAN_RW_STAT_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CHAN_RW_STAT_8", QFVI_CHAN_RW_STAT_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_CH_CSR_H", QFVI_CH_CSR_H, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CH_CSR_H_LOAD_DAC), static_cast<unsigned int>(QFVI_CH_CSR_H_LOAD_DAC),
                           "W", static_cast<unsigned int>(QFVI_CH_CSR_H_TC_MEAS), static_cast<unsigned int>(QFVI_CH_CSR_H_TC_MEAS),
                           "W", static_cast<unsigned int>(QFVI_CH_CSR_H_FIFO_RST), static_cast<unsigned int>(QFVI_CH_CSR_H_FIFO_RST),
                           "W", static_cast<unsigned int>(QFVI_CH_CSR_H_RST), static_cast<unsigned int>(QFVI_CH_CSR_H_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CH_CSR_L", QFVI_CH_CSR_L, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CH_CSR_L_LOAD_DAC), static_cast<unsigned int>(QFVI_CH_CSR_L_LOAD_DAC),
                           "W", static_cast<unsigned int>(QFVI_CH_CSR_L_TC_MEAS), static_cast<unsigned int>(QFVI_CH_CSR_L_TC_MEAS),
                           "W", static_cast<unsigned int>(QFVI_CH_CSR_L_FIFO_RST), static_cast<unsigned int>(QFVI_CH_CSR_L_FIFO_RST),
                           "W", static_cast<unsigned int>(QFVI_CH_CSR_L_RST), static_cast<unsigned int>(QFVI_CH_CSR_L_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR1_1", QFVI_CSR1_1, 0, 0x7d1f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR1_1_WE_CLT), static_cast<unsigned int>(QFVI_CSR1_1_WE_CLT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_1_GAET_STAT), static_cast<unsigned int>(QFVI_CSR1_1_GAET_STAT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_1_RST), static_cast<unsigned int>(QFVI_CSR1_1_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR1_2", QFVI_CSR1_2, 0, 0x7d1f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR1_2_WE_CLT), static_cast<unsigned int>(QFVI_CSR1_2_WE_CLT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_2_GAET_STAT), static_cast<unsigned int>(QFVI_CSR1_2_GAET_STAT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_2_RST), static_cast<unsigned int>(QFVI_CSR1_2_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR1_3", QFVI_CSR1_3, 0, 0x7d1f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR1_3_WE_CLT), static_cast<unsigned int>(QFVI_CSR1_3_WE_CLT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_3_GAET_STAT), static_cast<unsigned int>(QFVI_CSR1_3_GAET_STAT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_3_RST), static_cast<unsigned int>(QFVI_CSR1_3_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR1_4", QFVI_CSR1_4, 0, 0x7d1f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR1_4_WE_CLT), static_cast<unsigned int>(QFVI_CSR1_4_WE_CLT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_4_GAET_STAT), static_cast<unsigned int>(QFVI_CSR1_4_GAET_STAT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_4_RST), static_cast<unsigned int>(QFVI_CSR1_4_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR1_5", QFVI_CSR1_5, 0, 0x7d1f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR1_5_WE_CLT), static_cast<unsigned int>(QFVI_CSR1_5_WE_CLT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_5_GAET_STAT), static_cast<unsigned int>(QFVI_CSR1_5_GAET_STAT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_5_RST), static_cast<unsigned int>(QFVI_CSR1_5_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR1_6", QFVI_CSR1_6, 0, 0x7d1f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR1_6_WE_CLT), static_cast<unsigned int>(QFVI_CSR1_6_WE_CLT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_6_GAET_STAT), static_cast<unsigned int>(QFVI_CSR1_6_GAET_STAT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_6_RST), static_cast<unsigned int>(QFVI_CSR1_6_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR1_7", QFVI_CSR1_7, 0, 0x7d1f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR1_7_WE_CLT), static_cast<unsigned int>(QFVI_CSR1_7_WE_CLT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_7_GAET_STAT), static_cast<unsigned int>(QFVI_CSR1_7_GAET_STAT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_7_RST), static_cast<unsigned int>(QFVI_CSR1_7_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR1_8", QFVI_CSR1_8, 0, 0x7d1f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR1_8_WE_CLT), static_cast<unsigned int>(QFVI_CSR1_8_WE_CLT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_8_GAET_STAT), static_cast<unsigned int>(QFVI_CSR1_8_GAET_STAT),
                           "W", static_cast<unsigned int>(QFVI_CSR1_8_RST), static_cast<unsigned int>(QFVI_CSR1_8_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR2_1", QFVI_CSR2_1, 0, 0xff7f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR2_1_W6), static_cast<unsigned int>(QFVI_CSR2_1_W6),
                           "W", static_cast<unsigned int>(QFVI_CSR2_1_W5), static_cast<unsigned int>(QFVI_CSR2_1_W5),
                           "W", static_cast<unsigned int>(QFVI_CSR2_1_W4), static_cast<unsigned int>(QFVI_CSR2_1_W4),
                           "W", static_cast<unsigned int>(QFVI_CSR2_1_W3), static_cast<unsigned int>(QFVI_CSR2_1_W3),
                           "W", static_cast<unsigned int>(QFVI_CSR2_1_W2), static_cast<unsigned int>(QFVI_CSR2_1_W2),
                           "W", static_cast<unsigned int>(QFVI_CSR2_1_W1), static_cast<unsigned int>(QFVI_CSR2_1_W1),
                           "W", static_cast<unsigned int>(QFVI_CSR2_1_W0), static_cast<unsigned int>(QFVI_CSR2_1_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR2_2", QFVI_CSR2_2, 0, 0xff7f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR2_2_W6), static_cast<unsigned int>(QFVI_CSR2_2_W6),
                           "W", static_cast<unsigned int>(QFVI_CSR2_2_W5), static_cast<unsigned int>(QFVI_CSR2_2_W5),
                           "W", static_cast<unsigned int>(QFVI_CSR2_2_W4), static_cast<unsigned int>(QFVI_CSR2_2_W4),
                           "W", static_cast<unsigned int>(QFVI_CSR2_2_W3), static_cast<unsigned int>(QFVI_CSR2_2_W3),
                           "W", static_cast<unsigned int>(QFVI_CSR2_2_W2), static_cast<unsigned int>(QFVI_CSR2_2_W2),
                           "W", static_cast<unsigned int>(QFVI_CSR2_2_W1), static_cast<unsigned int>(QFVI_CSR2_2_W1),
                           "W", static_cast<unsigned int>(QFVI_CSR2_2_W0), static_cast<unsigned int>(QFVI_CSR2_2_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR2_3", QFVI_CSR2_3, 0, 0xff7f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR2_3_W6), static_cast<unsigned int>(QFVI_CSR2_3_W6),
                           "W", static_cast<unsigned int>(QFVI_CSR2_3_W5), static_cast<unsigned int>(QFVI_CSR2_3_W5),
                           "W", static_cast<unsigned int>(QFVI_CSR2_3_W4), static_cast<unsigned int>(QFVI_CSR2_3_W4),
                           "W", static_cast<unsigned int>(QFVI_CSR2_3_W3), static_cast<unsigned int>(QFVI_CSR2_3_W3),
                           "W", static_cast<unsigned int>(QFVI_CSR2_3_W2), static_cast<unsigned int>(QFVI_CSR2_3_W2),
                           "W", static_cast<unsigned int>(QFVI_CSR2_3_W1), static_cast<unsigned int>(QFVI_CSR2_3_W1),
                           "W", static_cast<unsigned int>(QFVI_CSR2_3_W0), static_cast<unsigned int>(QFVI_CSR2_3_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR2_4", QFVI_CSR2_4, 0, 0xff7f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR2_4_W6), static_cast<unsigned int>(QFVI_CSR2_4_W6),
                           "W", static_cast<unsigned int>(QFVI_CSR2_4_W5), static_cast<unsigned int>(QFVI_CSR2_4_W5),
                           "W", static_cast<unsigned int>(QFVI_CSR2_4_W4), static_cast<unsigned int>(QFVI_CSR2_4_W4),
                           "W", static_cast<unsigned int>(QFVI_CSR2_4_W3), static_cast<unsigned int>(QFVI_CSR2_4_W3),
                           "W", static_cast<unsigned int>(QFVI_CSR2_4_W2), static_cast<unsigned int>(QFVI_CSR2_4_W2),
                           "W", static_cast<unsigned int>(QFVI_CSR2_4_W1), static_cast<unsigned int>(QFVI_CSR2_4_W1),
                           "W", static_cast<unsigned int>(QFVI_CSR2_4_W0), static_cast<unsigned int>(QFVI_CSR2_4_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR2_5", QFVI_CSR2_5, 0, 0xff7f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR2_5_W6), static_cast<unsigned int>(QFVI_CSR2_5_W6),
                           "W", static_cast<unsigned int>(QFVI_CSR2_5_W5), static_cast<unsigned int>(QFVI_CSR2_5_W5),
                           "W", static_cast<unsigned int>(QFVI_CSR2_5_W4), static_cast<unsigned int>(QFVI_CSR2_5_W4),
                           "W", static_cast<unsigned int>(QFVI_CSR2_5_W3), static_cast<unsigned int>(QFVI_CSR2_5_W3),
                           "W", static_cast<unsigned int>(QFVI_CSR2_5_W2), static_cast<unsigned int>(QFVI_CSR2_5_W2),
                           "W", static_cast<unsigned int>(QFVI_CSR2_5_W1), static_cast<unsigned int>(QFVI_CSR2_5_W1),
                           "W", static_cast<unsigned int>(QFVI_CSR2_5_W0), static_cast<unsigned int>(QFVI_CSR2_5_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR2_6", QFVI_CSR2_6, 0, 0xff7f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR2_6_W6), static_cast<unsigned int>(QFVI_CSR2_6_W6),
                           "W", static_cast<unsigned int>(QFVI_CSR2_6_W5), static_cast<unsigned int>(QFVI_CSR2_6_W5),
                           "W", static_cast<unsigned int>(QFVI_CSR2_6_W4), static_cast<unsigned int>(QFVI_CSR2_6_W4),
                           "W", static_cast<unsigned int>(QFVI_CSR2_6_W3), static_cast<unsigned int>(QFVI_CSR2_6_W3),
                           "W", static_cast<unsigned int>(QFVI_CSR2_6_W2), static_cast<unsigned int>(QFVI_CSR2_6_W2),
                           "W", static_cast<unsigned int>(QFVI_CSR2_6_W1), static_cast<unsigned int>(QFVI_CSR2_6_W1),
                           "W", static_cast<unsigned int>(QFVI_CSR2_6_W0), static_cast<unsigned int>(QFVI_CSR2_6_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR2_7", QFVI_CSR2_7, 0, 0xff7f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR2_7_W6), static_cast<unsigned int>(QFVI_CSR2_7_W6),
                           "W", static_cast<unsigned int>(QFVI_CSR2_7_W5), static_cast<unsigned int>(QFVI_CSR2_7_W5),
                           "W", static_cast<unsigned int>(QFVI_CSR2_7_W4), static_cast<unsigned int>(QFVI_CSR2_7_W4),
                           "W", static_cast<unsigned int>(QFVI_CSR2_7_W3), static_cast<unsigned int>(QFVI_CSR2_7_W3),
                           "W", static_cast<unsigned int>(QFVI_CSR2_7_W2), static_cast<unsigned int>(QFVI_CSR2_7_W2),
                           "W", static_cast<unsigned int>(QFVI_CSR2_7_W1), static_cast<unsigned int>(QFVI_CSR2_7_W1),
                           "W", static_cast<unsigned int>(QFVI_CSR2_7_W0), static_cast<unsigned int>(QFVI_CSR2_7_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_CSR2_8", QFVI_CSR2_8, 0, 0xff7f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_CSR2_8_W6), static_cast<unsigned int>(QFVI_CSR2_8_W6),
                           "W", static_cast<unsigned int>(QFVI_CSR2_8_W5), static_cast<unsigned int>(QFVI_CSR2_8_W5),
                           "W", static_cast<unsigned int>(QFVI_CSR2_8_W4), static_cast<unsigned int>(QFVI_CSR2_8_W4),
                           "W", static_cast<unsigned int>(QFVI_CSR2_8_W3), static_cast<unsigned int>(QFVI_CSR2_8_W3),
                           "W", static_cast<unsigned int>(QFVI_CSR2_8_W2), static_cast<unsigned int>(QFVI_CSR2_8_W2),
                           "W", static_cast<unsigned int>(QFVI_CSR2_8_W1), static_cast<unsigned int>(QFVI_CSR2_8_W1),
                           "W", static_cast<unsigned int>(QFVI_CSR2_8_W0), static_cast<unsigned int>(QFVI_CSR2_8_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_00", QFVI_DEBUG_REG_00, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_01", QFVI_DEBUG_REG_01, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_02", QFVI_DEBUG_REG_02, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_03", QFVI_DEBUG_REG_03, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_10", QFVI_DEBUG_REG_10, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_11", QFVI_DEBUG_REG_11, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_12", QFVI_DEBUG_REG_12, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_13", QFVI_DEBUG_REG_13, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_20", QFVI_DEBUG_REG_20, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_21", QFVI_DEBUG_REG_21, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_22", QFVI_DEBUG_REG_22, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_23", QFVI_DEBUG_REG_23, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_30", QFVI_DEBUG_REG_30, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_31", QFVI_DEBUG_REG_31, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_32", QFVI_DEBUG_REG_32, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_33", QFVI_DEBUG_REG_33, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_40", QFVI_DEBUG_REG_40, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_41", QFVI_DEBUG_REG_41, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_42", QFVI_DEBUG_REG_42, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_43", QFVI_DEBUG_REG_43, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_50", QFVI_DEBUG_REG_50, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_51", QFVI_DEBUG_REG_51, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_52", QFVI_DEBUG_REG_52, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_53", QFVI_DEBUG_REG_53, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_60", QFVI_DEBUG_REG_60, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_61", QFVI_DEBUG_REG_61, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_62", QFVI_DEBUG_REG_62, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_63", QFVI_DEBUG_REG_63, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_70", QFVI_DEBUG_REG_70, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_71", QFVI_DEBUG_REG_71, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_72", QFVI_DEBUG_REG_72, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_DEBUG_REG_73", QFVI_DEBUG_REG_73, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FDAC_1", QFVI_FDAC_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FDAC_2", QFVI_FDAC_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FDAC_3", QFVI_FDAC_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FDAC_4", QFVI_FDAC_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FDAC_5", QFVI_FDAC_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FDAC_6", QFVI_FDAC_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FDAC_7", QFVI_FDAC_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FDAC_8", QFVI_FDAC_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_1", QFVI_FIFO_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_2", QFVI_FIFO_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_3", QFVI_FIFO_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_4", QFVI_FIFO_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_5", QFVI_FIFO_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_6", QFVI_FIFO_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_7", QFVI_FIFO_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_8", QFVI_FIFO_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_CH_1", QFVI_FIFO_CH_1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FIFO_CH_1_DATA), static_cast<unsigned int>(QFVI_FIFO_CH_1_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_CH_2", QFVI_FIFO_CH_2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FIFO_CH_2_DATA), static_cast<unsigned int>(QFVI_FIFO_CH_2_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_CH_3", QFVI_FIFO_CH_3, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FIFO_CH_3_DATA), static_cast<unsigned int>(QFVI_FIFO_CH_3_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_CH_4", QFVI_FIFO_CH_4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FIFO_CH_4_DATA), static_cast<unsigned int>(QFVI_FIFO_CH_4_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_CH_5", QFVI_FIFO_CH_5, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FIFO_CH_5_DATA), static_cast<unsigned int>(QFVI_FIFO_CH_5_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_CH_6", QFVI_FIFO_CH_6, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FIFO_CH_6_DATA), static_cast<unsigned int>(QFVI_FIFO_CH_6_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_CH_7", QFVI_FIFO_CH_7, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FIFO_CH_7_DATA), static_cast<unsigned int>(QFVI_FIFO_CH_7_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_CH_8", QFVI_FIFO_CH_8, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FIFO_CH_8_DATA), static_cast<unsigned int>(QFVI_FIFO_CH_8_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_SMPL_CNT_1", QFVI_FIFO_SMPL_CNT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_SMPL_CNT_2", QFVI_FIFO_SMPL_CNT_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_SMPL_CNT_3", QFVI_FIFO_SMPL_CNT_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_SMPL_CNT_4", QFVI_FIFO_SMPL_CNT_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_SMPL_CNT_5", QFVI_FIFO_SMPL_CNT_5, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_SMPL_CNT_6", QFVI_FIFO_SMPL_CNT_6, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_SMPL_CNT_7", QFVI_FIFO_SMPL_CNT_7, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_SMPL_CNT_8", QFVI_FIFO_SMPL_CNT_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_STAT_41", QFVI_FIFO_STAT_41, 0, 0xff00));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_STAT_85", QFVI_FIFO_STAT_85, 0, 0xff00));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_WR_DATA_1", QFVI_FIFO_WR_DATA_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_WR_DATA_2", QFVI_FIFO_WR_DATA_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_WR_DATA_3", QFVI_FIFO_WR_DATA_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_WR_DATA_4", QFVI_FIFO_WR_DATA_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_WR_DATA_5", QFVI_FIFO_WR_DATA_5, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_WR_DATA_6", QFVI_FIFO_WR_DATA_6, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_WR_DATA_7", QFVI_FIFO_WR_DATA_7, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FIFO_WR_DATA_8", QFVI_FIFO_WR_DATA_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_FMODE_1", QFVI_FMODE_1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FMODE_1_LD), static_cast<unsigned int>(QFVI_FMODE_1_LD),
                           "W", static_cast<unsigned int>(QFVI_FMODE_1_W3), static_cast<unsigned int>(QFVI_FMODE_1_W3),
                           "W", static_cast<unsigned int>(QFVI_FMODE_1_W2), static_cast<unsigned int>(QFVI_FMODE_1_W2),
                           "W", static_cast<unsigned int>(QFVI_FMODE_1_W1), static_cast<unsigned int>(QFVI_FMODE_1_W1),
                           "W", static_cast<unsigned int>(QFVI_FMODE_1_W0), static_cast<unsigned int>(QFVI_FMODE_1_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FMODE_2", QFVI_FMODE_2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FMODE_2_LD), static_cast<unsigned int>(QFVI_FMODE_2_LD),
                           "W", static_cast<unsigned int>(QFVI_FMODE_2_W3), static_cast<unsigned int>(QFVI_FMODE_2_W3),
                           "W", static_cast<unsigned int>(QFVI_FMODE_2_W2), static_cast<unsigned int>(QFVI_FMODE_2_W2),
                           "W", static_cast<unsigned int>(QFVI_FMODE_2_W1), static_cast<unsigned int>(QFVI_FMODE_2_W1),
                           "W", static_cast<unsigned int>(QFVI_FMODE_2_W0), static_cast<unsigned int>(QFVI_FMODE_2_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FMODE_3", QFVI_FMODE_3, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FMODE_3_LD), static_cast<unsigned int>(QFVI_FMODE_3_LD),
                           "W", static_cast<unsigned int>(QFVI_FMODE_3_W3), static_cast<unsigned int>(QFVI_FMODE_3_W3),
                           "W", static_cast<unsigned int>(QFVI_FMODE_3_W2), static_cast<unsigned int>(QFVI_FMODE_3_W2),
                           "W", static_cast<unsigned int>(QFVI_FMODE_3_W1), static_cast<unsigned int>(QFVI_FMODE_3_W1),
                           "W", static_cast<unsigned int>(QFVI_FMODE_3_W0), static_cast<unsigned int>(QFVI_FMODE_3_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FMODE_4", QFVI_FMODE_4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FMODE_4_LD), static_cast<unsigned int>(QFVI_FMODE_4_LD),
                           "W", static_cast<unsigned int>(QFVI_FMODE_4_W3), static_cast<unsigned int>(QFVI_FMODE_4_W3),
                           "W", static_cast<unsigned int>(QFVI_FMODE_4_W2), static_cast<unsigned int>(QFVI_FMODE_4_W2),
                           "W", static_cast<unsigned int>(QFVI_FMODE_4_W1), static_cast<unsigned int>(QFVI_FMODE_4_W1),
                           "W", static_cast<unsigned int>(QFVI_FMODE_4_W0), static_cast<unsigned int>(QFVI_FMODE_4_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FMODE_5", QFVI_FMODE_5, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FMODE_5_LD), static_cast<unsigned int>(QFVI_FMODE_5_LD),
                           "W", static_cast<unsigned int>(QFVI_FMODE_5_W3), static_cast<unsigned int>(QFVI_FMODE_5_W3),
                           "W", static_cast<unsigned int>(QFVI_FMODE_5_W2), static_cast<unsigned int>(QFVI_FMODE_5_W2),
                           "W", static_cast<unsigned int>(QFVI_FMODE_5_W1), static_cast<unsigned int>(QFVI_FMODE_5_W1),
                           "W", static_cast<unsigned int>(QFVI_FMODE_5_W0), static_cast<unsigned int>(QFVI_FMODE_5_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FMODE_6", QFVI_FMODE_6, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FMODE_6_LD), static_cast<unsigned int>(QFVI_FMODE_6_LD),
                           "W", static_cast<unsigned int>(QFVI_FMODE_6_W3), static_cast<unsigned int>(QFVI_FMODE_6_W3),
                           "W", static_cast<unsigned int>(QFVI_FMODE_6_W2), static_cast<unsigned int>(QFVI_FMODE_6_W2),
                           "W", static_cast<unsigned int>(QFVI_FMODE_6_W1), static_cast<unsigned int>(QFVI_FMODE_6_W1),
                           "W", static_cast<unsigned int>(QFVI_FMODE_6_W0), static_cast<unsigned int>(QFVI_FMODE_6_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FMODE_7", QFVI_FMODE_7, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FMODE_7_LD), static_cast<unsigned int>(QFVI_FMODE_7_LD),
                           "W", static_cast<unsigned int>(QFVI_FMODE_7_W3), static_cast<unsigned int>(QFVI_FMODE_7_W3),
                           "W", static_cast<unsigned int>(QFVI_FMODE_7_W2), static_cast<unsigned int>(QFVI_FMODE_7_W2),
                           "W", static_cast<unsigned int>(QFVI_FMODE_7_W1), static_cast<unsigned int>(QFVI_FMODE_7_W1),
                           "W", static_cast<unsigned int>(QFVI_FMODE_7_W0), static_cast<unsigned int>(QFVI_FMODE_7_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_FMODE_8", QFVI_FMODE_8, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_FMODE_8_LD), static_cast<unsigned int>(QFVI_FMODE_8_LD),
                           "W", static_cast<unsigned int>(QFVI_FMODE_8_W3), static_cast<unsigned int>(QFVI_FMODE_8_W3),
                           "W", static_cast<unsigned int>(QFVI_FMODE_8_W2), static_cast<unsigned int>(QFVI_FMODE_8_W2),
                           "W", static_cast<unsigned int>(QFVI_FMODE_8_W1), static_cast<unsigned int>(QFVI_FMODE_8_W1),
                           "W", static_cast<unsigned int>(QFVI_FMODE_8_W0), static_cast<unsigned int>(QFVI_FMODE_8_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_OFF_1", QFVI_GATE_OFF_1, 0, 0xff73),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_1_W1412), static_cast<unsigned int>(QFVI_GATE_OFF_1_W1412),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_1_W108), static_cast<unsigned int>(QFVI_GATE_OFF_1_W108),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_1_W54), static_cast<unsigned int>(QFVI_GATE_OFF_1_W54),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_1_W0), static_cast<unsigned int>(QFVI_GATE_OFF_1_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_OFF_2", QFVI_GATE_OFF_2, 0, 0xff73),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_2_W1412), static_cast<unsigned int>(QFVI_GATE_OFF_2_W1412),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_2_W108), static_cast<unsigned int>(QFVI_GATE_OFF_2_W108),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_2_W54), static_cast<unsigned int>(QFVI_GATE_OFF_2_W54),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_2_W0), static_cast<unsigned int>(QFVI_GATE_OFF_2_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_OFF_3", QFVI_GATE_OFF_3, 0, 0xff73),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_3_W1412), static_cast<unsigned int>(QFVI_GATE_OFF_3_W1412),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_3_W108), static_cast<unsigned int>(QFVI_GATE_OFF_3_W108),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_3_W54), static_cast<unsigned int>(QFVI_GATE_OFF_3_W54),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_3_W0), static_cast<unsigned int>(QFVI_GATE_OFF_3_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_OFF_4", QFVI_GATE_OFF_4, 0, 0xff73),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_4_W1412), static_cast<unsigned int>(QFVI_GATE_OFF_4_W1412),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_4_W108), static_cast<unsigned int>(QFVI_GATE_OFF_4_W108),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_4_W54), static_cast<unsigned int>(QFVI_GATE_OFF_4_W54),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_4_W0), static_cast<unsigned int>(QFVI_GATE_OFF_4_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_OFF_5", QFVI_GATE_OFF_5, 0, 0xff73),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_5_W1412), static_cast<unsigned int>(QFVI_GATE_OFF_5_W1412),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_5_W108), static_cast<unsigned int>(QFVI_GATE_OFF_5_W108),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_5_W54), static_cast<unsigned int>(QFVI_GATE_OFF_5_W54),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_5_W0), static_cast<unsigned int>(QFVI_GATE_OFF_5_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_OFF_6", QFVI_GATE_OFF_6, 0, 0xff73),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_6_W1412), static_cast<unsigned int>(QFVI_GATE_OFF_6_W1412),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_6_W108), static_cast<unsigned int>(QFVI_GATE_OFF_6_W108),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_6_W54), static_cast<unsigned int>(QFVI_GATE_OFF_6_W54),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_6_W0), static_cast<unsigned int>(QFVI_GATE_OFF_6_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_OFF_7", QFVI_GATE_OFF_7, 0, 0xff73),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_7_W1412), static_cast<unsigned int>(QFVI_GATE_OFF_7_W1412),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_7_W108), static_cast<unsigned int>(QFVI_GATE_OFF_7_W108),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_7_W54), static_cast<unsigned int>(QFVI_GATE_OFF_7_W54),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_7_W0), static_cast<unsigned int>(QFVI_GATE_OFF_7_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_OFF_8", QFVI_GATE_OFF_8, 0, 0xff73),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_8_W1412), static_cast<unsigned int>(QFVI_GATE_OFF_8_W1412),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_8_W108), static_cast<unsigned int>(QFVI_GATE_OFF_8_W108),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_8_W54), static_cast<unsigned int>(QFVI_GATE_OFF_8_W54),
                           "W", static_cast<unsigned int>(QFVI_GATE_OFF_8_W0), static_cast<unsigned int>(QFVI_GATE_OFF_8_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_ON", QFVI_GATE_ON, 0, 0xb0ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_ON_LIKE_POWER_UP_RESET), static_cast<unsigned int>(QFVI_GATE_ON_LIKE_POWER_UP_RESET),
                           "W", static_cast<unsigned int>(QFVI_GATE_ON_W5), static_cast<unsigned int>(QFVI_GATE_ON_W5),
                           "W", static_cast<unsigned int>(QFVI_GATE_ON_W4), static_cast<unsigned int>(QFVI_GATE_ON_W4),
                           "W", static_cast<unsigned int>(QFVI_GATE_ON_W3), static_cast<unsigned int>(QFVI_GATE_ON_W3),
                           "W", static_cast<unsigned int>(QFVI_GATE_ON_W2), static_cast<unsigned int>(QFVI_GATE_ON_W2),
                           "W", static_cast<unsigned int>(QFVI_GATE_ON_W1), static_cast<unsigned int>(QFVI_GATE_ON_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_ON_A", QFVI_GATE_ON_A, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_ON_A_W4), static_cast<unsigned int>(QFVI_GATE_ON_A_W4),
                           "W", static_cast<unsigned int>(QFVI_GATE_ON_A_W3), static_cast<unsigned int>(QFVI_GATE_ON_A_W3),
                           "W", static_cast<unsigned int>(QFVI_GATE_ON_A_W2), static_cast<unsigned int>(QFVI_GATE_ON_A_W2),
                           "W", static_cast<unsigned int>(QFVI_GATE_ON_A_W1), static_cast<unsigned int>(QFVI_GATE_ON_A_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_HI_1", QFVI_GATE_TIME_HI_1, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_TIME_HI_1_W0), static_cast<unsigned int>(QFVI_GATE_TIME_HI_1_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_HI_2", QFVI_GATE_TIME_HI_2, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_TIME_HI_2_W0), static_cast<unsigned int>(QFVI_GATE_TIME_HI_2_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_HI_3", QFVI_GATE_TIME_HI_3, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_TIME_HI_3_W0), static_cast<unsigned int>(QFVI_GATE_TIME_HI_3_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_HI_4", QFVI_GATE_TIME_HI_4, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_TIME_HI_4_W0), static_cast<unsigned int>(QFVI_GATE_TIME_HI_4_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_HI_5", QFVI_GATE_TIME_HI_5, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_TIME_HI_5_W0), static_cast<unsigned int>(QFVI_GATE_TIME_HI_5_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_HI_6", QFVI_GATE_TIME_HI_6, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_TIME_HI_6_W0), static_cast<unsigned int>(QFVI_GATE_TIME_HI_6_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_HI_7", QFVI_GATE_TIME_HI_7, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_TIME_HI_7_W0), static_cast<unsigned int>(QFVI_GATE_TIME_HI_7_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_HI_8", QFVI_GATE_TIME_HI_8, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_GATE_TIME_HI_8_W0), static_cast<unsigned int>(QFVI_GATE_TIME_HI_8_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_LO_1", QFVI_GATE_TIME_LO_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_LO_2", QFVI_GATE_TIME_LO_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_LO_3", QFVI_GATE_TIME_LO_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_LO_4", QFVI_GATE_TIME_LO_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_LO_5", QFVI_GATE_TIME_LO_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_LO_6", QFVI_GATE_TIME_LO_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_LO_7", QFVI_GATE_TIME_LO_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GATE_TIME_LO_8", QFVI_GATE_TIME_LO_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GDAC_1", QFVI_GDAC_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GDAC_2", QFVI_GDAC_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GDAC_3", QFVI_GDAC_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GDAC_4", QFVI_GDAC_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GDAC_5", QFVI_GDAC_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GDAC_6", QFVI_GDAC_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GDAC_7", QFVI_GDAC_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_GDAC_8", QFVI_GDAC_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MDLY_1", QFVI_MDLY_1, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MDLY_2", QFVI_MDLY_2, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MDLY_3", QFVI_MDLY_3, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MDLY_4", QFVI_MDLY_4, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MDLY_5", QFVI_MDLY_5, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MDLY_6", QFVI_MDLY_6, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MDLY_7", QFVI_MDLY_7, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MDLY_8", QFVI_MDLY_8, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MEAS_GATE_1", QFVI_MEAS_GATE_1, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_1_W2), static_cast<unsigned int>(QFVI_MEAS_GATE_1_W2),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_1_W1), static_cast<unsigned int>(QFVI_MEAS_GATE_1_W1),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_1_W0), static_cast<unsigned int>(QFVI_MEAS_GATE_1_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MEAS_GATE_2", QFVI_MEAS_GATE_2, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_2_W2), static_cast<unsigned int>(QFVI_MEAS_GATE_2_W2),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_2_W1), static_cast<unsigned int>(QFVI_MEAS_GATE_2_W1),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_2_W0), static_cast<unsigned int>(QFVI_MEAS_GATE_2_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MEAS_GATE_3", QFVI_MEAS_GATE_3, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_3_W2), static_cast<unsigned int>(QFVI_MEAS_GATE_3_W2),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_3_W1), static_cast<unsigned int>(QFVI_MEAS_GATE_3_W1),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_3_W0), static_cast<unsigned int>(QFVI_MEAS_GATE_3_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MEAS_GATE_4", QFVI_MEAS_GATE_4, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_4_W2), static_cast<unsigned int>(QFVI_MEAS_GATE_4_W2),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_4_W1), static_cast<unsigned int>(QFVI_MEAS_GATE_4_W1),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_4_W0), static_cast<unsigned int>(QFVI_MEAS_GATE_4_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MEAS_GATE_5", QFVI_MEAS_GATE_5, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_5_W2), static_cast<unsigned int>(QFVI_MEAS_GATE_5_W2),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_5_W1), static_cast<unsigned int>(QFVI_MEAS_GATE_5_W1),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_5_W0), static_cast<unsigned int>(QFVI_MEAS_GATE_5_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MEAS_GATE_6", QFVI_MEAS_GATE_6, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_6_W2), static_cast<unsigned int>(QFVI_MEAS_GATE_6_W2),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_6_W1), static_cast<unsigned int>(QFVI_MEAS_GATE_6_W1),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_6_W0), static_cast<unsigned int>(QFVI_MEAS_GATE_6_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MEAS_GATE_7", QFVI_MEAS_GATE_7, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_7_W2), static_cast<unsigned int>(QFVI_MEAS_GATE_7_W2),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_7_W1), static_cast<unsigned int>(QFVI_MEAS_GATE_7_W1),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_7_W0), static_cast<unsigned int>(QFVI_MEAS_GATE_7_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MEAS_GATE_8", QFVI_MEAS_GATE_8, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_8_W2), static_cast<unsigned int>(QFVI_MEAS_GATE_8_W2),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_8_W1), static_cast<unsigned int>(QFVI_MEAS_GATE_8_W1),
                           "W", static_cast<unsigned int>(QFVI_MEAS_GATE_8_W0), static_cast<unsigned int>(QFVI_MEAS_GATE_8_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MEAS_STAT", QFVI_MEAS_STAT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MISC_1", QFVI_MISC_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MISC_2", QFVI_MISC_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MISC_3", QFVI_MISC_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MISC_4", QFVI_MISC_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MISC_5", QFVI_MISC_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MISC_6", QFVI_MISC_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MISC_7", QFVI_MISC_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MISC_8", QFVI_MISC_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MMODE_1", QFVI_MMODE_1, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MMODE_1_W3), static_cast<unsigned int>(QFVI_MMODE_1_W3),
                           "W", static_cast<unsigned int>(QFVI_MMODE_1_W2), static_cast<unsigned int>(QFVI_MMODE_1_W2),
                           "W", static_cast<unsigned int>(QFVI_MMODE_1_W1), static_cast<unsigned int>(QFVI_MMODE_1_W1),
                           "W", static_cast<unsigned int>(QFVI_MMODE_1_W0), static_cast<unsigned int>(QFVI_MMODE_1_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MMODE_2", QFVI_MMODE_2, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MMODE_2_W3), static_cast<unsigned int>(QFVI_MMODE_2_W3),
                           "W", static_cast<unsigned int>(QFVI_MMODE_2_W2), static_cast<unsigned int>(QFVI_MMODE_2_W2),
                           "W", static_cast<unsigned int>(QFVI_MMODE_2_W1), static_cast<unsigned int>(QFVI_MMODE_2_W1),
                           "W", static_cast<unsigned int>(QFVI_MMODE_2_W0), static_cast<unsigned int>(QFVI_MMODE_2_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MMODE_3", QFVI_MMODE_3, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MMODE_3_W3), static_cast<unsigned int>(QFVI_MMODE_3_W3),
                           "W", static_cast<unsigned int>(QFVI_MMODE_3_W2), static_cast<unsigned int>(QFVI_MMODE_3_W2),
                           "W", static_cast<unsigned int>(QFVI_MMODE_3_W1), static_cast<unsigned int>(QFVI_MMODE_3_W1),
                           "W", static_cast<unsigned int>(QFVI_MMODE_3_W0), static_cast<unsigned int>(QFVI_MMODE_3_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MMODE_4", QFVI_MMODE_4, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MMODE_4_W3), static_cast<unsigned int>(QFVI_MMODE_4_W3),
                           "W", static_cast<unsigned int>(QFVI_MMODE_4_W2), static_cast<unsigned int>(QFVI_MMODE_4_W2),
                           "W", static_cast<unsigned int>(QFVI_MMODE_4_W1), static_cast<unsigned int>(QFVI_MMODE_4_W1),
                           "W", static_cast<unsigned int>(QFVI_MMODE_4_W0), static_cast<unsigned int>(QFVI_MMODE_4_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MMODE_5", QFVI_MMODE_5, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MMODE_5_W3), static_cast<unsigned int>(QFVI_MMODE_5_W3),
                           "W", static_cast<unsigned int>(QFVI_MMODE_5_W2), static_cast<unsigned int>(QFVI_MMODE_5_W2),
                           "W", static_cast<unsigned int>(QFVI_MMODE_5_W1), static_cast<unsigned int>(QFVI_MMODE_5_W1),
                           "W", static_cast<unsigned int>(QFVI_MMODE_5_W0), static_cast<unsigned int>(QFVI_MMODE_5_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MMODE_6", QFVI_MMODE_6, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MMODE_6_W3), static_cast<unsigned int>(QFVI_MMODE_6_W3),
                           "W", static_cast<unsigned int>(QFVI_MMODE_6_W2), static_cast<unsigned int>(QFVI_MMODE_6_W2),
                           "W", static_cast<unsigned int>(QFVI_MMODE_6_W1), static_cast<unsigned int>(QFVI_MMODE_6_W1),
                           "W", static_cast<unsigned int>(QFVI_MMODE_6_W0), static_cast<unsigned int>(QFVI_MMODE_6_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MMODE_7", QFVI_MMODE_7, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MMODE_7_W3), static_cast<unsigned int>(QFVI_MMODE_7_W3),
                           "W", static_cast<unsigned int>(QFVI_MMODE_7_W2), static_cast<unsigned int>(QFVI_MMODE_7_W2),
                           "W", static_cast<unsigned int>(QFVI_MMODE_7_W1), static_cast<unsigned int>(QFVI_MMODE_7_W1),
                           "W", static_cast<unsigned int>(QFVI_MMODE_7_W0), static_cast<unsigned int>(QFVI_MMODE_7_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MMODE_8", QFVI_MMODE_8, 0, 0x7ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MMODE_8_W3), static_cast<unsigned int>(QFVI_MMODE_8_W3),
                           "W", static_cast<unsigned int>(QFVI_MMODE_8_W2), static_cast<unsigned int>(QFVI_MMODE_8_W2),
                           "W", static_cast<unsigned int>(QFVI_MMODE_8_W1), static_cast<unsigned int>(QFVI_MMODE_8_W1),
                           "W", static_cast<unsigned int>(QFVI_MMODE_8_W0), static_cast<unsigned int>(QFVI_MMODE_8_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MONITOR_1", QFVI_MONITOR_1, 0, 0x7600),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MONITOR_1_WE_IMUX), static_cast<unsigned int>(QFVI_MONITOR_1_WE_IMUX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MONITOR_2", QFVI_MONITOR_2, 0, 0x7600),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MONITOR_2_WE_IMUX), static_cast<unsigned int>(QFVI_MONITOR_2_WE_IMUX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MONITOR_3", QFVI_MONITOR_3, 0, 0x7600),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MONITOR_3_WE_IMUX), static_cast<unsigned int>(QFVI_MONITOR_3_WE_IMUX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MONITOR_4", QFVI_MONITOR_4, 0, 0x7600),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MONITOR_4_WE_IMUX), static_cast<unsigned int>(QFVI_MONITOR_4_WE_IMUX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MONITOR_5", QFVI_MONITOR_5, 0, 0x7600),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MONITOR_5_WE_IMUX), static_cast<unsigned int>(QFVI_MONITOR_5_WE_IMUX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MONITOR_6", QFVI_MONITOR_6, 0, 0x7600),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MONITOR_6_WE_IMUX), static_cast<unsigned int>(QFVI_MONITOR_6_WE_IMUX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MONITOR_7", QFVI_MONITOR_7, 0, 0x7600),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MONITOR_7_WE_IMUX), static_cast<unsigned int>(QFVI_MONITOR_7_WE_IMUX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MONITOR_8", QFVI_MONITOR_8, 0, 0x7600),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_MONITOR_8_WE_IMUX), static_cast<unsigned int>(QFVI_MONITOR_8_WE_IMUX), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_1", QFVI_MSMPL_1, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_2", QFVI_MSMPL_2, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_3", QFVI_MSMPL_3, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_4", QFVI_MSMPL_4, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_5", QFVI_MSMPL_5, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_6", QFVI_MSMPL_6, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_7", QFVI_MSMPL_7, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_8", QFVI_MSMPL_8, 0, 0x7fff));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_CNT_1", QFVI_MSMPL_CNT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_CNT_2", QFVI_MSMPL_CNT_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_CNT_3", QFVI_MSMPL_CNT_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_CNT_4", QFVI_MSMPL_CNT_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_CNT_5", QFVI_MSMPL_CNT_5, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_CNT_6", QFVI_MSMPL_CNT_6, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_CNT_7", QFVI_MSMPL_CNT_7, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_CNT_8", QFVI_MSMPL_CNT_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_SHADOW_1", QFVI_MSMPL_SHADOW_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_SHADOW_2", QFVI_MSMPL_SHADOW_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_SHADOW_3", QFVI_MSMPL_SHADOW_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_SHADOW_4", QFVI_MSMPL_SHADOW_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_SHADOW_5", QFVI_MSMPL_SHADOW_5, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_SHADOW_6", QFVI_MSMPL_SHADOW_6, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_SHADOW_7", QFVI_MSMPL_SHADOW_7, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_MSMPL_SHADOW_8", QFVI_MSMPL_SHADOW_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_RAIL_MISC_1", QFVI_RAIL_MISC_1, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RAIL_MISC_1_W1), static_cast<unsigned int>(QFVI_RAIL_MISC_1_W1),
                           "W", static_cast<unsigned int>(QFVI_RAIL_MISC_1_W0), static_cast<unsigned int>(QFVI_RAIL_MISC_1_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RAIL_MISC_2", QFVI_RAIL_MISC_2, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RAIL_MISC_2_W1), static_cast<unsigned int>(QFVI_RAIL_MISC_2_W1),
                           "W", static_cast<unsigned int>(QFVI_RAIL_MISC_2_W0), static_cast<unsigned int>(QFVI_RAIL_MISC_2_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RAIL_MISC_3", QFVI_RAIL_MISC_3, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RAIL_MISC_3_W1), static_cast<unsigned int>(QFVI_RAIL_MISC_3_W1),
                           "W", static_cast<unsigned int>(QFVI_RAIL_MISC_3_W0), static_cast<unsigned int>(QFVI_RAIL_MISC_3_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RAIL_MISC_4", QFVI_RAIL_MISC_4, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RAIL_MISC_4_W1), static_cast<unsigned int>(QFVI_RAIL_MISC_4_W1),
                           "W", static_cast<unsigned int>(QFVI_RAIL_MISC_4_W0), static_cast<unsigned int>(QFVI_RAIL_MISC_4_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RDAC_DATA_1", QFVI_RDAC_DATA_1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RDAC_DATA_1_R0), static_cast<unsigned int>(QFVI_RDAC_DATA_1_R0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RDAC_DATA_2", QFVI_RDAC_DATA_2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RDAC_DATA_2_R0), static_cast<unsigned int>(QFVI_RDAC_DATA_2_R0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RDAC_DATA_3", QFVI_RDAC_DATA_3, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RDAC_DATA_3_R0), static_cast<unsigned int>(QFVI_RDAC_DATA_3_R0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RDAC_DATA_4", QFVI_RDAC_DATA_4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RDAC_DATA_4_R0), static_cast<unsigned int>(QFVI_RDAC_DATA_4_R0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_REV_1", QFVI_REV_1, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("QFVI_REV_2", QFVI_REV_2, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("QFVI_REV_3", QFVI_REV_3, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("QFVI_REV_4", QFVI_REV_4, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("QFVI_REV_5", QFVI_REV_5, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("QFVI_REV_6", QFVI_REV_6, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("QFVI_REV_7", QFVI_REV_7, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("QFVI_REV_8", QFVI_REV_8, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_1", QFVI_RLY_1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RLY_1_W7), static_cast<unsigned int>(QFVI_RLY_1_W7),
                           "W", static_cast<unsigned int>(QFVI_RLY_1_W6), static_cast<unsigned int>(QFVI_RLY_1_W6),
                           "W", static_cast<unsigned int>(QFVI_RLY_1_W5), static_cast<unsigned int>(QFVI_RLY_1_W5),
                           "W", static_cast<unsigned int>(QFVI_RLY_1_W4), static_cast<unsigned int>(QFVI_RLY_1_W4),
                           "W", static_cast<unsigned int>(QFVI_RLY_1_W3), static_cast<unsigned int>(QFVI_RLY_1_W3),
                           "W", static_cast<unsigned int>(QFVI_RLY_1_W2), static_cast<unsigned int>(QFVI_RLY_1_W2),
                           "W", static_cast<unsigned int>(QFVI_RLY_1_W1), static_cast<unsigned int>(QFVI_RLY_1_W1),
                           "W", static_cast<unsigned int>(QFVI_RLY_1_W0), static_cast<unsigned int>(QFVI_RLY_1_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_2", QFVI_RLY_2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RLY_2_W7), static_cast<unsigned int>(QFVI_RLY_2_W7),
                           "W", static_cast<unsigned int>(QFVI_RLY_2_W6), static_cast<unsigned int>(QFVI_RLY_2_W6),
                           "W", static_cast<unsigned int>(QFVI_RLY_2_W5), static_cast<unsigned int>(QFVI_RLY_2_W5),
                           "W", static_cast<unsigned int>(QFVI_RLY_2_W4), static_cast<unsigned int>(QFVI_RLY_2_W4),
                           "W", static_cast<unsigned int>(QFVI_RLY_2_W3), static_cast<unsigned int>(QFVI_RLY_2_W3),
                           "W", static_cast<unsigned int>(QFVI_RLY_2_W2), static_cast<unsigned int>(QFVI_RLY_2_W2),
                           "W", static_cast<unsigned int>(QFVI_RLY_2_W1), static_cast<unsigned int>(QFVI_RLY_2_W1),
                           "W", static_cast<unsigned int>(QFVI_RLY_2_W0), static_cast<unsigned int>(QFVI_RLY_2_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_3", QFVI_RLY_3, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RLY_3_W7), static_cast<unsigned int>(QFVI_RLY_3_W7),
                           "W", static_cast<unsigned int>(QFVI_RLY_3_W6), static_cast<unsigned int>(QFVI_RLY_3_W6),
                           "W", static_cast<unsigned int>(QFVI_RLY_3_W5), static_cast<unsigned int>(QFVI_RLY_3_W5),
                           "W", static_cast<unsigned int>(QFVI_RLY_3_W4), static_cast<unsigned int>(QFVI_RLY_3_W4),
                           "W", static_cast<unsigned int>(QFVI_RLY_3_W3), static_cast<unsigned int>(QFVI_RLY_3_W3),
                           "W", static_cast<unsigned int>(QFVI_RLY_3_W2), static_cast<unsigned int>(QFVI_RLY_3_W2),
                           "W", static_cast<unsigned int>(QFVI_RLY_3_W1), static_cast<unsigned int>(QFVI_RLY_3_W1),
                           "W", static_cast<unsigned int>(QFVI_RLY_3_W0), static_cast<unsigned int>(QFVI_RLY_3_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_4", QFVI_RLY_4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RLY_4_W7), static_cast<unsigned int>(QFVI_RLY_4_W7),
                           "W", static_cast<unsigned int>(QFVI_RLY_4_W6), static_cast<unsigned int>(QFVI_RLY_4_W6),
                           "W", static_cast<unsigned int>(QFVI_RLY_4_W5), static_cast<unsigned int>(QFVI_RLY_4_W5),
                           "W", static_cast<unsigned int>(QFVI_RLY_4_W4), static_cast<unsigned int>(QFVI_RLY_4_W4),
                           "W", static_cast<unsigned int>(QFVI_RLY_4_W3), static_cast<unsigned int>(QFVI_RLY_4_W3),
                           "W", static_cast<unsigned int>(QFVI_RLY_4_W2), static_cast<unsigned int>(QFVI_RLY_4_W2),
                           "W", static_cast<unsigned int>(QFVI_RLY_4_W1), static_cast<unsigned int>(QFVI_RLY_4_W1),
                           "W", static_cast<unsigned int>(QFVI_RLY_4_W0), static_cast<unsigned int>(QFVI_RLY_4_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_5", QFVI_RLY_5, 0, 0xc3fc),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RLY_5_W7), static_cast<unsigned int>(QFVI_RLY_5_W7),
                           "W", static_cast<unsigned int>(QFVI_RLY_5_W4), static_cast<unsigned int>(QFVI_RLY_5_W4),
                           "W", static_cast<unsigned int>(QFVI_RLY_5_W3), static_cast<unsigned int>(QFVI_RLY_5_W3),
                           "W", static_cast<unsigned int>(QFVI_RLY_5_W2), static_cast<unsigned int>(QFVI_RLY_5_W2),
                           "W", static_cast<unsigned int>(QFVI_RLY_5_W1), static_cast<unsigned int>(QFVI_RLY_5_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_6", QFVI_RLY_6, 0, 0xc3fc),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RLY_6_W7), static_cast<unsigned int>(QFVI_RLY_6_W7),
                           "W", static_cast<unsigned int>(QFVI_RLY_6_W4), static_cast<unsigned int>(QFVI_RLY_6_W4),
                           "W", static_cast<unsigned int>(QFVI_RLY_6_W3), static_cast<unsigned int>(QFVI_RLY_6_W3),
                           "W", static_cast<unsigned int>(QFVI_RLY_6_W2), static_cast<unsigned int>(QFVI_RLY_6_W2),
                           "W", static_cast<unsigned int>(QFVI_RLY_6_W1), static_cast<unsigned int>(QFVI_RLY_6_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_7", QFVI_RLY_7, 0, 0xc3fc),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RLY_7_W7), static_cast<unsigned int>(QFVI_RLY_7_W7),
                           "W", static_cast<unsigned int>(QFVI_RLY_7_W4), static_cast<unsigned int>(QFVI_RLY_7_W4),
                           "W", static_cast<unsigned int>(QFVI_RLY_7_W3), static_cast<unsigned int>(QFVI_RLY_7_W3),
                           "W", static_cast<unsigned int>(QFVI_RLY_7_W2), static_cast<unsigned int>(QFVI_RLY_7_W2),
                           "W", static_cast<unsigned int>(QFVI_RLY_7_W1), static_cast<unsigned int>(QFVI_RLY_7_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_8", QFVI_RLY_8, 0, 0xc3fc),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_RLY_8_W7), static_cast<unsigned int>(QFVI_RLY_8_W7),
                           "W", static_cast<unsigned int>(QFVI_RLY_8_W4), static_cast<unsigned int>(QFVI_RLY_8_W4),
                           "W", static_cast<unsigned int>(QFVI_RLY_8_W3), static_cast<unsigned int>(QFVI_RLY_8_W3),
                           "W", static_cast<unsigned int>(QFVI_RLY_8_W2), static_cast<unsigned int>(QFVI_RLY_8_W2),
                           "W", static_cast<unsigned int>(QFVI_RLY_8_W1), static_cast<unsigned int>(QFVI_RLY_8_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_FORCE_CAL_L_DLY", QFVI_RLY_FORCE_CAL_L_DLY, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_I_SHARE_ERR", QFVI_RLY_I_SHARE_ERR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_I_SHARE_H", QFVI_RLY_I_SHARE_H, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(QFVI_RLY_I_SHARE_H_CH5MSTR_WE), static_cast<unsigned int>(0x7000),
                           "WE", static_cast<unsigned int>(QFVI_RLY_I_SHARE_H_CH6MSTR_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(QFVI_RLY_I_SHARE_H_CH7MSTR_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(QFVI_RLY_I_SHARE_H_CH8MSTR_WE), static_cast<unsigned int>(QFVI_RLY_I_SHARE_H_CH8MSTR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_I_SHARE_L", QFVI_RLY_I_SHARE_L, 0, 0xfff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(QFVI_RLY_I_SHARE_L_CH2MSTR_WE), static_cast<unsigned int>(0x0),
                           "WE", static_cast<unsigned int>(QFVI_RLY_I_SHARE_L_CH3MSTR_WE), static_cast<unsigned int>(0x70),
                           "WE", static_cast<unsigned int>(QFVI_RLY_I_SHARE_L_CH4MSTR_WE), static_cast<unsigned int>(QFVI_RLY_I_SHARE_L_CH4MSTR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_RLY_LF_CAL_DELAY", QFVI_RLY_LF_CAL_DELAY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_SHADOW_REG", QFVI_SHADOW_REG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_SYNC_DRV", QFVI_SYNC_DRV, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_SYNC_DRV_W8), static_cast<unsigned int>(QFVI_SYNC_DRV_W8),
                           "W", static_cast<unsigned int>(QFVI_SYNC_DRV_W7), static_cast<unsigned int>(QFVI_SYNC_DRV_W7),
                           "W", static_cast<unsigned int>(QFVI_SYNC_DRV_W6), static_cast<unsigned int>(QFVI_SYNC_DRV_W6),
                           "W", static_cast<unsigned int>(QFVI_SYNC_DRV_W5), static_cast<unsigned int>(QFVI_SYNC_DRV_W5),
                           "W", static_cast<unsigned int>(QFVI_SYNC_DRV_W4), static_cast<unsigned int>(QFVI_SYNC_DRV_W4),
                           "W", static_cast<unsigned int>(QFVI_SYNC_DRV_W3), static_cast<unsigned int>(QFVI_SYNC_DRV_W3),
                           "W", static_cast<unsigned int>(QFVI_SYNC_DRV_W2), static_cast<unsigned int>(QFVI_SYNC_DRV_W2),
                           "W", static_cast<unsigned int>(QFVI_SYNC_DRV_W1), static_cast<unsigned int>(QFVI_SYNC_DRV_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_SYNC_RCV", QFVI_SYNC_RCV, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_SYNC_RCV_W8), static_cast<unsigned int>(QFVI_SYNC_RCV_W8),
                           "W", static_cast<unsigned int>(QFVI_SYNC_RCV_W7), static_cast<unsigned int>(QFVI_SYNC_RCV_W7),
                           "W", static_cast<unsigned int>(QFVI_SYNC_RCV_W6), static_cast<unsigned int>(QFVI_SYNC_RCV_W6),
                           "W", static_cast<unsigned int>(QFVI_SYNC_RCV_W5), static_cast<unsigned int>(QFVI_SYNC_RCV_W5),
                           "W", static_cast<unsigned int>(QFVI_SYNC_RCV_W4), static_cast<unsigned int>(QFVI_SYNC_RCV_W4),
                           "W", static_cast<unsigned int>(QFVI_SYNC_RCV_W3), static_cast<unsigned int>(QFVI_SYNC_RCV_W3),
                           "W", static_cast<unsigned int>(QFVI_SYNC_RCV_W2), static_cast<unsigned int>(QFVI_SYNC_RCV_W2),
                           "W", static_cast<unsigned int>(QFVI_SYNC_RCV_W1), static_cast<unsigned int>(QFVI_SYNC_RCV_W1), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_SYNC_READ", QFVI_SYNC_READ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QFVI_SYNC_TEST", QFVI_SYNC_TEST, 0, 0x101));
            myRegs.add(new XDB::RegisterInfo("QFVI_TDAC_DATA_1", QFVI_TDAC_DATA_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TDAC_DATA_2", QFVI_TDAC_DATA_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TDAC_DATA_3", QFVI_TDAC_DATA_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TDAC_DATA_4", QFVI_TDAC_DATA_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TDAC_DATA_5", QFVI_TDAC_DATA_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TDAC_DATA_6", QFVI_TDAC_DATA_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TDAC_DATA_7", QFVI_TDAC_DATA_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TDAC_DATA_8", QFVI_TDAC_DATA_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TEST_REG", QFVI_TEST_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TEST_REG_1", QFVI_TEST_REG_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TEST_REG_2", QFVI_TEST_REG_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TEST_REG_3", QFVI_TEST_REG_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TEST_REG_4", QFVI_TEST_REG_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TEST_REG_5", QFVI_TEST_REG_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TEST_REG_6", QFVI_TEST_REG_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TEST_REG_7", QFVI_TEST_REG_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_TEST_REG_8", QFVI_TEST_REG_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QFVI_THR_CTRL_1", QFVI_THR_CTRL_1, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_1_CLR), static_cast<unsigned int>(QFVI_THR_CTRL_1_CLR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_1_LDAC), static_cast<unsigned int>(QFVI_THR_CTRL_1_LDAC),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_1_WE_DR), static_cast<unsigned int>(QFVI_THR_CTRL_1_WE_DR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_1_WE_DA), static_cast<unsigned int>(QFVI_THR_CTRL_1_WE_DA),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_1_WE_M), static_cast<unsigned int>(QFVI_THR_CTRL_1_WE_M), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_THR_CTRL_2", QFVI_THR_CTRL_2, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_2_CLR), static_cast<unsigned int>(QFVI_THR_CTRL_2_CLR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_2_LDAC), static_cast<unsigned int>(QFVI_THR_CTRL_2_LDAC),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_2_WE_DR), static_cast<unsigned int>(QFVI_THR_CTRL_2_WE_DR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_2_WE_DA), static_cast<unsigned int>(QFVI_THR_CTRL_2_WE_DA),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_2_WE_M), static_cast<unsigned int>(QFVI_THR_CTRL_2_WE_M), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_THR_CTRL_3", QFVI_THR_CTRL_3, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_3_CLR), static_cast<unsigned int>(QFVI_THR_CTRL_3_CLR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_3_LDAC), static_cast<unsigned int>(QFVI_THR_CTRL_3_LDAC),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_3_WE_DR), static_cast<unsigned int>(QFVI_THR_CTRL_3_WE_DR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_3_WE_DA), static_cast<unsigned int>(QFVI_THR_CTRL_3_WE_DA),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_3_WE_M), static_cast<unsigned int>(QFVI_THR_CTRL_3_WE_M), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_THR_CTRL_4", QFVI_THR_CTRL_4, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_4_CLR), static_cast<unsigned int>(QFVI_THR_CTRL_4_CLR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_4_LDAC), static_cast<unsigned int>(QFVI_THR_CTRL_4_LDAC),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_4_WE_DR), static_cast<unsigned int>(QFVI_THR_CTRL_4_WE_DR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_4_WE_DA), static_cast<unsigned int>(QFVI_THR_CTRL_4_WE_DA),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_4_WE_M), static_cast<unsigned int>(QFVI_THR_CTRL_4_WE_M), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_THR_CTRL_5", QFVI_THR_CTRL_5, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_5_CLR), static_cast<unsigned int>(QFVI_THR_CTRL_5_CLR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_5_LDAC), static_cast<unsigned int>(QFVI_THR_CTRL_5_LDAC),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_5_WE_DR), static_cast<unsigned int>(QFVI_THR_CTRL_5_WE_DR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_5_WE_DA), static_cast<unsigned int>(QFVI_THR_CTRL_5_WE_DA),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_5_WE_M), static_cast<unsigned int>(QFVI_THR_CTRL_5_WE_M), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_THR_CTRL_6", QFVI_THR_CTRL_6, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_6_CLR), static_cast<unsigned int>(QFVI_THR_CTRL_6_CLR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_6_LDAC), static_cast<unsigned int>(QFVI_THR_CTRL_6_LDAC),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_6_WE_DR), static_cast<unsigned int>(QFVI_THR_CTRL_6_WE_DR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_6_WE_DA), static_cast<unsigned int>(QFVI_THR_CTRL_6_WE_DA),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_6_WE_M), static_cast<unsigned int>(QFVI_THR_CTRL_6_WE_M), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_THR_CTRL_7", QFVI_THR_CTRL_7, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_7_CLR), static_cast<unsigned int>(QFVI_THR_CTRL_7_CLR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_7_LDAC), static_cast<unsigned int>(QFVI_THR_CTRL_7_LDAC),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_7_WE_DR), static_cast<unsigned int>(QFVI_THR_CTRL_7_WE_DR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_7_WE_DA), static_cast<unsigned int>(QFVI_THR_CTRL_7_WE_DA),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_7_WE_M), static_cast<unsigned int>(QFVI_THR_CTRL_7_WE_M), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QFVI_THR_CTRL_8", QFVI_THR_CTRL_8, 0, 0x7fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_8_CLR), static_cast<unsigned int>(QFVI_THR_CTRL_8_CLR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_8_LDAC), static_cast<unsigned int>(QFVI_THR_CTRL_8_LDAC),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_8_WE_DR), static_cast<unsigned int>(QFVI_THR_CTRL_8_WE_DR),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_8_WE_DA), static_cast<unsigned int>(QFVI_THR_CTRL_8_WE_DA),
                           "W", static_cast<unsigned int>(QFVI_THR_CTRL_8_WE_M), static_cast<unsigned int>(QFVI_THR_CTRL_8_WE_M), static_cast<const char*>(0)));
        }
#endif // INSTALL_REGTABLE
      } // End QFVI

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        QFVI::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace BIG
  } // namespace XSeries_QFVI
} // namespace LTXC

#endif   // end of file
