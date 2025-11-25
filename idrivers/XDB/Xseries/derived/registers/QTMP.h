#if !defined(_XSeries_QTMP_H_)
#define _XSeries_QTMP_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace XSeries_QTMP {
    namespace BIG {
      namespace QTMP { 
     // Begin Module Big_Address
        // Definitions for Big_Address_rev0::QTMU_BDID
        constexpr  XDB::REG_ADDR_TYPE QTMU_BDID = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BDID_LTX = 0x4000;
        constexpr   int QTMU_BDID_LTX_OFFSET = 14;
        constexpr   int QTMU_BDID_LTX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BDID_PART_NUM = 0x3fff;
        constexpr   int QTMU_BDID_PART_NUM_OFFSET = 0;
        constexpr   int QTMU_BDID_PART_NUM_RESET = 0x415;
        // Definitions for Big_Address_rev0::QTMU_BDEEPROM
        constexpr  XDB::REG_ADDR_TYPE QTMU_BDEEPROM = 0x1;
        constexpr   XDB::REG_MASK_TYPE QTMU_BDEEPROM_BRD_I2C_READ_DATA = 0x80;
        constexpr   int QTMU_BDEEPROM_BRD_I2C_READ_DATA_OFFSET = 7;
        constexpr   int QTMU_BDEEPROM_BRD_I2C_READ_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BDEEPROM_BRD_I2C_WRITE_ENABLE = 0x4;
        constexpr   int QTMU_BDEEPROM_BRD_I2C_WRITE_ENABLE_OFFSET = 2;
        constexpr   int QTMU_BDEEPROM_BRD_I2C_WRITE_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BDEEPROM_CLK = 0x2;
        constexpr   int QTMU_BDEEPROM_CLK_OFFSET = 1;
        constexpr   int QTMU_BDEEPROM_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BDEEPROM_WD = 0x1;
        constexpr   int QTMU_BDEEPROM_WD_OFFSET = 0;
        constexpr   int QTMU_BDEEPROM_WD_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_BDINTENB
        constexpr  XDB::REG_ADDR_TYPE QTMU_BDINTENB = 0x2;
        constexpr   XDB::REG_MASK_TYPE QTMU_BDINTENB_IE4 = 0x10;
        constexpr   int QTMU_BDINTENB_IE4_OFFSET = 4;
        constexpr   int QTMU_BDINTENB_IE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BDINTENB_IE3 = 0x8;
        constexpr   int QTMU_BDINTENB_IE3_OFFSET = 3;
        constexpr   int QTMU_BDINTENB_IE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BDINTENB_IE2 = 0x4;
        constexpr   int QTMU_BDINTENB_IE2_OFFSET = 2;
        constexpr   int QTMU_BDINTENB_IE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BDINTENB_IE1 = 0x2;
        constexpr   int QTMU_BDINTENB_IE1_OFFSET = 1;
        constexpr   int QTMU_BDINTENB_IE1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_BDINT
        constexpr  XDB::REG_ADDR_TYPE QTMU_BDINT = 0x3;
        constexpr   XDB::REG_MASK_TYPE QTMU_BDINT_IR4 = 0x10;
        constexpr   int QTMU_BDINT_IR4_OFFSET = 4;
        constexpr   int QTMU_BDINT_IR4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BDINT_IR3 = 0x8;
        constexpr   int QTMU_BDINT_IR3_OFFSET = 3;
        constexpr   int QTMU_BDINT_IR3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BDINT_IR2 = 0x4;
        constexpr   int QTMU_BDINT_IR2_OFFSET = 2;
        constexpr   int QTMU_BDINT_IR2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BDINT_IR1 = 0x2;
        constexpr   int QTMU_BDINT_IR1_OFFSET = 1;
        constexpr   int QTMU_BDINT_IR1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BDINT_BIR = 0x1;
        constexpr   int QTMU_BDINT_BIR_OFFSET = 0;
        constexpr   int QTMU_BDINT_BIR_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_BD_BCNT_H
        constexpr  XDB::REG_ADDR_TYPE QTMU_BD_BCNT_H = 0x4;
        constexpr   XDB::REG_MASK_TYPE QTMU_BD_BCNT_H_COUNT_HI16 = 0xffff;
        constexpr   int QTMU_BD_BCNT_H_COUNT_HI16_OFFSET = 0;
        constexpr   int QTMU_BD_BCNT_H_COUNT_HI16_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_BD_BCNT_L
        constexpr  XDB::REG_ADDR_TYPE QTMU_BD_BCNT_L = 0x5;
        constexpr   XDB::REG_MASK_TYPE QTMU_BD_BCNT_L_COUNT_LO16 = 0xffff;
        constexpr   int QTMU_BD_BCNT_L_COUNT_LO16_OFFSET = 0;
        constexpr   int QTMU_BD_BCNT_L_COUNT_LO16_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_TMREV
        constexpr  XDB::REG_ADDR_TYPE QTMU_TMREV = 0x8;
        constexpr   XDB::REG_MASK_TYPE QTMU_TMREV_MAJOR_REVISION = 0xff00;
        constexpr   int QTMU_TMREV_MAJOR_REVISION_OFFSET = 8;
        constexpr   int QTMU_TMREV_MAJOR_REVISION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TMREV_MINOR_REVISION = 0xff;
        constexpr   int QTMU_TMREV_MINOR_REVISION_OFFSET = 0;
        constexpr   int QTMU_TMREV_MINOR_REVISION_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_DUT_SITE_ON
        constexpr  XDB::REG_ADDR_TYPE QTMU_DUT_SITE_ON = 0x9;
        constexpr   XDB::REG_MASK_TYPE QTMU_DUT_SITE_ON_DUT_SITE_ON = 0x1;
        constexpr   int QTMU_DUT_SITE_ON_DUT_SITE_ON_OFFSET = 0;
        constexpr   int QTMU_DUT_SITE_ON_DUT_SITE_ON_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_HIHALF
        constexpr  XDB::REG_ADDR_TYPE QTMU_HIHALF = 0xa;
        constexpr   XDB::REG_MASK_TYPE QTMU_HIHALF_HIGHER_16_BITS = 0xffff;
        constexpr   int QTMU_HIHALF_HIGHER_16_BITS_OFFSET = 0;
        constexpr   int QTMU_HIHALF_HIGHER_16_BITS_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_BDCTRL
        constexpr  XDB::REG_ADDR_TYPE QTMU_BDCTRL = 0xb;
        constexpr   XDB::REG_MASK_TYPE QTMU_BDCTRL_BUS_ENABLE = 0x6000;
        constexpr   int QTMU_BDCTRL_BUS_ENABLE_OFFSET = 13;
        constexpr   int QTMU_BDCTRL_BUS_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BDCTRL_BD_PRESENT = 0x600;
        constexpr   int QTMU_BDCTRL_BD_PRESENT_OFFSET = 9;
        constexpr   int QTMU_BDCTRL_BD_PRESENT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BDCTRL_TAR = 0x80;
        constexpr   int QTMU_BDCTRL_TAR_OFFSET = 7;
        constexpr   int QTMU_BDCTRL_TAR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BDCTRL_TBR = 0x40;
        constexpr   int QTMU_BDCTRL_TBR_OFFSET = 6;
        constexpr   int QTMU_BDCTRL_TBR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BDCTRL_BR = 0x20;
        constexpr   int QTMU_BDCTRL_BR_OFFSET = 5;
        constexpr   int QTMU_BDCTRL_BR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BDCTRL_WAIT_COUNT = 0xf;
        constexpr   int QTMU_BDCTRL_WAIT_COUNT_OFFSET = 0;
        constexpr   int QTMU_BDCTRL_WAIT_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_SYNC_MODE
        constexpr  XDB::REG_ADDR_TYPE QTMU_SYNC_MODE = 0xc;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_MODE_M8 = 0x80;
        constexpr   int QTMU_SYNC_MODE_M8_OFFSET = 7;
        constexpr   int QTMU_SYNC_MODE_M8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_MODE_M7 = 0x40;
        constexpr   int QTMU_SYNC_MODE_M7_OFFSET = 6;
        constexpr   int QTMU_SYNC_MODE_M7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_MODE_M6 = 0x20;
        constexpr   int QTMU_SYNC_MODE_M6_OFFSET = 5;
        constexpr   int QTMU_SYNC_MODE_M6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_MODE_M5 = 0x10;
        constexpr   int QTMU_SYNC_MODE_M5_OFFSET = 4;
        constexpr   int QTMU_SYNC_MODE_M5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_MODE_M4 = 0x8;
        constexpr   int QTMU_SYNC_MODE_M4_OFFSET = 3;
        constexpr   int QTMU_SYNC_MODE_M4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_MODE_M3 = 0x4;
        constexpr   int QTMU_SYNC_MODE_M3_OFFSET = 2;
        constexpr   int QTMU_SYNC_MODE_M3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_MODE_M2 = 0x2;
        constexpr   int QTMU_SYNC_MODE_M2_OFFSET = 1;
        constexpr   int QTMU_SYNC_MODE_M2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_MODE_M1 = 0x1;
        constexpr   int QTMU_SYNC_MODE_M1_OFFSET = 0;
        constexpr   int QTMU_SYNC_MODE_M1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_SYNC_EN
        constexpr  XDB::REG_ADDR_TYPE QTMU_SYNC_EN = 0xd;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_EN_RE8 = 0x8000;
        constexpr   int QTMU_SYNC_EN_RE8_OFFSET = 15;
        constexpr   int QTMU_SYNC_EN_RE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_EN_RE7 = 0x4000;
        constexpr   int QTMU_SYNC_EN_RE7_OFFSET = 14;
        constexpr   int QTMU_SYNC_EN_RE7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_EN_RE6 = 0x2000;
        constexpr   int QTMU_SYNC_EN_RE6_OFFSET = 13;
        constexpr   int QTMU_SYNC_EN_RE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_EN_RE5 = 0x1000;
        constexpr   int QTMU_SYNC_EN_RE5_OFFSET = 12;
        constexpr   int QTMU_SYNC_EN_RE5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_EN_RE4 = 0x800;
        constexpr   int QTMU_SYNC_EN_RE4_OFFSET = 11;
        constexpr   int QTMU_SYNC_EN_RE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_EN_RE3 = 0x400;
        constexpr   int QTMU_SYNC_EN_RE3_OFFSET = 10;
        constexpr   int QTMU_SYNC_EN_RE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_EN_RE2 = 0x200;
        constexpr   int QTMU_SYNC_EN_RE2_OFFSET = 9;
        constexpr   int QTMU_SYNC_EN_RE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_EN_RE1 = 0x100;
        constexpr   int QTMU_SYNC_EN_RE1_OFFSET = 8;
        constexpr   int QTMU_SYNC_EN_RE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_EN_DE8 = 0x80;
        constexpr   int QTMU_SYNC_EN_DE8_OFFSET = 7;
        constexpr   int QTMU_SYNC_EN_DE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_EN_DE7 = 0x40;
        constexpr   int QTMU_SYNC_EN_DE7_OFFSET = 6;
        constexpr   int QTMU_SYNC_EN_DE7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_EN_DE6 = 0x20;
        constexpr   int QTMU_SYNC_EN_DE6_OFFSET = 5;
        constexpr   int QTMU_SYNC_EN_DE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_EN_DE5 = 0x10;
        constexpr   int QTMU_SYNC_EN_DE5_OFFSET = 4;
        constexpr   int QTMU_SYNC_EN_DE5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_EN_DE4 = 0x8;
        constexpr   int QTMU_SYNC_EN_DE4_OFFSET = 3;
        constexpr   int QTMU_SYNC_EN_DE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_EN_DE3 = 0x4;
        constexpr   int QTMU_SYNC_EN_DE3_OFFSET = 2;
        constexpr   int QTMU_SYNC_EN_DE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_EN_DE2 = 0x2;
        constexpr   int QTMU_SYNC_EN_DE2_OFFSET = 1;
        constexpr   int QTMU_SYNC_EN_DE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_EN_DE1 = 0x1;
        constexpr   int QTMU_SYNC_EN_DE1_OFFSET = 0;
        constexpr   int QTMU_SYNC_EN_DE1_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_SYNC_READ
        constexpr  XDB::REG_ADDR_TYPE QTMU_SYNC_READ = 0xe;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_READ_SYNC_TRG_READ = 0xff00;
        constexpr   int QTMU_SYNC_READ_SYNC_TRG_READ_OFFSET = 8;
        constexpr   int QTMU_SYNC_READ_SYNC_TRG_READ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_READ_SYNC_CLK_READ = 0xff;
        constexpr   int QTMU_SYNC_READ_SYNC_CLK_READ_OFFSET = 0;
        constexpr   int QTMU_SYNC_READ_SYNC_CLK_READ_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_SYNC_TEST
        constexpr  XDB::REG_ADDR_TYPE QTMU_SYNC_TEST = 0xf;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_TEST_SYNC_TRIGGER_MASTER = 0x100;
        constexpr   int QTMU_SYNC_TEST_SYNC_TRIGGER_MASTER_OFFSET = 8;
        constexpr   int QTMU_SYNC_TEST_SYNC_TRIGGER_MASTER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYNC_TEST_SYNC_CLK_MASTER = 0x1;
        constexpr   int QTMU_SYNC_TEST_SYNC_CLK_MASTER_OFFSET = 0;
        constexpr   int QTMU_SYNC_TEST_SYNC_CLK_MASTER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_SYN_TRG_SEL
        constexpr  XDB::REG_ADDR_TYPE QTMU_SYN_TRG_SEL = 0x10;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYN_TRG_SEL_WE1412 = 0x8000;
        constexpr   int QTMU_SYN_TRG_SEL_WE1412_OFFSET = 15;
        constexpr   int QTMU_SYN_TRG_SEL_WE1412_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYN_TRG_SEL_SYNC_TRG_SEL_3 = 0x7000;
        constexpr   int QTMU_SYN_TRG_SEL_SYNC_TRG_SEL_3_OFFSET = 12;
        constexpr   int QTMU_SYN_TRG_SEL_SYNC_TRG_SEL_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYN_TRG_SEL_WE1008 = 0x800;
        constexpr   int QTMU_SYN_TRG_SEL_WE1008_OFFSET = 11;
        constexpr   int QTMU_SYN_TRG_SEL_WE1008_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYN_TRG_SEL_SYNC_TRG_SEL_2 = 0x700;
        constexpr   int QTMU_SYN_TRG_SEL_SYNC_TRG_SEL_2_OFFSET = 8;
        constexpr   int QTMU_SYN_TRG_SEL_SYNC_TRG_SEL_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYN_TRG_SEL_WE64 = 0x80;
        constexpr   int QTMU_SYN_TRG_SEL_WE64_OFFSET = 7;
        constexpr   int QTMU_SYN_TRG_SEL_WE64_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYN_TRG_SEL_SYNC_TRG_SEL_1 = 0x70;
        constexpr   int QTMU_SYN_TRG_SEL_SYNC_TRG_SEL_1_OFFSET = 4;
        constexpr   int QTMU_SYN_TRG_SEL_SYNC_TRG_SEL_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYN_TRG_SEL_WE20 = 0x8;
        constexpr   int QTMU_SYN_TRG_SEL_WE20_OFFSET = 3;
        constexpr   int QTMU_SYN_TRG_SEL_WE20_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYN_TRG_SEL_SYNC_TRG_SEL_0 = 0x7;
        constexpr   int QTMU_SYN_TRG_SEL_SYNC_TRG_SEL_0_OFFSET = 0;
        constexpr   int QTMU_SYN_TRG_SEL_SYNC_TRG_SEL_0_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_BUS_TRG_SEL
        constexpr  XDB::REG_ADDR_TYPE QTMU_BUS_TRG_SEL = 0x11;
        constexpr   XDB::REG_MASK_TYPE QTMU_BUS_TRG_SEL_WRITE_ENABLE6 = 0x80;
        constexpr   int QTMU_BUS_TRG_SEL_WRITE_ENABLE6_OFFSET = 7;
        constexpr   int QTMU_BUS_TRG_SEL_WRITE_ENABLE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BUS_TRG_SEL_SEL_3 = 0x40;
        constexpr   int QTMU_BUS_TRG_SEL_SEL_3_OFFSET = 6;
        constexpr   int QTMU_BUS_TRG_SEL_SEL_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BUS_TRG_SEL_WRITE_ENABLE4 = 0x20;
        constexpr   int QTMU_BUS_TRG_SEL_WRITE_ENABLE4_OFFSET = 5;
        constexpr   int QTMU_BUS_TRG_SEL_WRITE_ENABLE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BUS_TRG_SEL_SEL_2 = 0x10;
        constexpr   int QTMU_BUS_TRG_SEL_SEL_2_OFFSET = 4;
        constexpr   int QTMU_BUS_TRG_SEL_SEL_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BUS_TRG_SEL_WRITE_ENABLE2 = 0x8;
        constexpr   int QTMU_BUS_TRG_SEL_WRITE_ENABLE2_OFFSET = 3;
        constexpr   int QTMU_BUS_TRG_SEL_WRITE_ENABLE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BUS_TRG_SEL_SEL_1 = 0x4;
        constexpr   int QTMU_BUS_TRG_SEL_SEL_1_OFFSET = 2;
        constexpr   int QTMU_BUS_TRG_SEL_SEL_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BUS_TRG_SEL_WRITE_ENABLE0 = 0x2;
        constexpr   int QTMU_BUS_TRG_SEL_WRITE_ENABLE0_OFFSET = 1;
        constexpr   int QTMU_BUS_TRG_SEL_WRITE_ENABLE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BUS_TRG_SEL_SEL_0 = 0x1;
        constexpr   int QTMU_BUS_TRG_SEL_SEL_0_OFFSET = 0;
        constexpr   int QTMU_BUS_TRG_SEL_SEL_0_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_MISC_RLYS
        constexpr  XDB::REG_ADDR_TYPE QTMU_MISC_RLYS = 0x12;
        constexpr   XDB::REG_MASK_TYPE QTMU_MISC_RLYS_W5 = 0x8000;
        constexpr   int QTMU_MISC_RLYS_W5_OFFSET = 15;
        constexpr   int QTMU_MISC_RLYS_W5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_MISC_RLYS_RS = 0x4000;
        constexpr   int QTMU_MISC_RLYS_RS_OFFSET = 14;
        constexpr   int QTMU_MISC_RLYS_RS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_MISC_RLYS_W4 = 0x2000;
        constexpr   int QTMU_MISC_RLYS_W4_OFFSET = 13;
        constexpr   int QTMU_MISC_RLYS_W4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_MISC_RLYS_DG = 0x1000;
        constexpr   int QTMU_MISC_RLYS_DG_OFFSET = 12;
        constexpr   int QTMU_MISC_RLYS_DG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_MISC_RLYS_W3 = 0x400;
        constexpr   int QTMU_MISC_RLYS_W3_OFFSET = 10;
        constexpr   int QTMU_MISC_RLYS_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_MISC_RLYS_ST = 0x300;
        constexpr   int QTMU_MISC_RLYS_ST_OFFSET = 8;
        constexpr   int QTMU_MISC_RLYS_ST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_MISC_RLYS_W2 = 0x80;
        constexpr   int QTMU_MISC_RLYS_W2_OFFSET = 7;
        constexpr   int QTMU_MISC_RLYS_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_MISC_RLYS_ST2 = 0x40;
        constexpr   int QTMU_MISC_RLYS_ST2_OFFSET = 6;
        constexpr   int QTMU_MISC_RLYS_ST2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_MISC_RLYS_W1 = 0x20;
        constexpr   int QTMU_MISC_RLYS_W1_OFFSET = 5;
        constexpr   int QTMU_MISC_RLYS_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_MISC_RLYS_DT = 0x10;
        constexpr   int QTMU_MISC_RLYS_DT_OFFSET = 4;
        constexpr   int QTMU_MISC_RLYS_DT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_MISC_RLYS_W0 = 0x4;
        constexpr   int QTMU_MISC_RLYS_W0_OFFSET = 2;
        constexpr   int QTMU_MISC_RLYS_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_MISC_RLYS_CALBUS = 0x3;
        constexpr   int QTMU_MISC_RLYS_CALBUS_OFFSET = 0;
        constexpr   int QTMU_MISC_RLYS_CALBUS_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_TEST_REG
        constexpr  XDB::REG_ADDR_TYPE QTMU_TEST_REG = 0x13;
        constexpr   XDB::REG_MASK_TYPE QTMU_TEST_REG_TEST_DATA = 0xffff;
        constexpr   int QTMU_TEST_REG_TEST_DATA_OFFSET = 0;
        constexpr   int QTMU_TEST_REG_TEST_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_STRT_0
        constexpr  XDB::REG_ADDR_TYPE QTMU_STRT_0 = 0x14;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_0_W3 = 0x2000;
        constexpr   int QTMU_STRT_0_W3_OFFSET = 13;
        constexpr   int QTMU_STRT_0_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_0_TMU_BUS_SEL = 0x1800;
        constexpr   int QTMU_STRT_0_TMU_BUS_SEL_OFFSET = 11;
        constexpr   int QTMU_STRT_0_TMU_BUS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_0_W2 = 0x400;
        constexpr   int QTMU_STRT_0_W2_OFFSET = 10;
        constexpr   int QTMU_STRT_0_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_0_INPUT_SEL = 0x300;
        constexpr   int QTMU_STRT_0_INPUT_SEL_OFFSET = 8;
        constexpr   int QTMU_STRT_0_INPUT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_0_W1 = 0x80;
        constexpr   int QTMU_STRT_0_W1_OFFSET = 7;
        constexpr   int QTMU_STRT_0_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_0_RANGE_SETTING = 0x70;
        constexpr   int QTMU_STRT_0_RANGE_SETTING_OFFSET = 4;
        constexpr   int QTMU_STRT_0_RANGE_SETTING_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_0_W0 = 0x4;
        constexpr   int QTMU_STRT_0_W0_OFFSET = 2;
        constexpr   int QTMU_STRT_0_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_0_FILTER_SETTING = 0x3;
        constexpr   int QTMU_STRT_0_FILTER_SETTING_OFFSET = 0;
        constexpr   int QTMU_STRT_0_FILTER_SETTING_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_STOP_0
        constexpr  XDB::REG_ADDR_TYPE QTMU_STOP_0 = 0x15;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_0_W3 = 0x2000;
        constexpr   int QTMU_STOP_0_W3_OFFSET = 13;
        constexpr   int QTMU_STOP_0_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_0_TMU_BUS_SEL = 0x1800;
        constexpr   int QTMU_STOP_0_TMU_BUS_SEL_OFFSET = 11;
        constexpr   int QTMU_STOP_0_TMU_BUS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_0_W2 = 0x400;
        constexpr   int QTMU_STOP_0_W2_OFFSET = 10;
        constexpr   int QTMU_STOP_0_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_0_INPUT_SEL = 0x300;
        constexpr   int QTMU_STOP_0_INPUT_SEL_OFFSET = 8;
        constexpr   int QTMU_STOP_0_INPUT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_0_W1 = 0x80;
        constexpr   int QTMU_STOP_0_W1_OFFSET = 7;
        constexpr   int QTMU_STOP_0_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_0_RANGE_SETTING = 0x70;
        constexpr   int QTMU_STOP_0_RANGE_SETTING_OFFSET = 4;
        constexpr   int QTMU_STOP_0_RANGE_SETTING_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_0_W0 = 0x4;
        constexpr   int QTMU_STOP_0_W0_OFFSET = 2;
        constexpr   int QTMU_STOP_0_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_0_FILTER_SETTING = 0x3;
        constexpr   int QTMU_STOP_0_FILTER_SETTING_OFFSET = 0;
        constexpr   int QTMU_STOP_0_FILTER_SETTING_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_TRIG_0
        constexpr  XDB::REG_ADDR_TYPE QTMU_TRIG_0 = 0x16;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_0_W3 = 0x2000;
        constexpr   int QTMU_TRIG_0_W3_OFFSET = 13;
        constexpr   int QTMU_TRIG_0_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_0_TMU_BUS_SEL = 0x1800;
        constexpr   int QTMU_TRIG_0_TMU_BUS_SEL_OFFSET = 11;
        constexpr   int QTMU_TRIG_0_TMU_BUS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_0_W2 = 0x400;
        constexpr   int QTMU_TRIG_0_W2_OFFSET = 10;
        constexpr   int QTMU_TRIG_0_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_0_INPUT_SEL = 0x300;
        constexpr   int QTMU_TRIG_0_INPUT_SEL_OFFSET = 8;
        constexpr   int QTMU_TRIG_0_INPUT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_0_W1 = 0x80;
        constexpr   int QTMU_TRIG_0_W1_OFFSET = 7;
        constexpr   int QTMU_TRIG_0_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_0_RANGE_SETTING = 0x70;
        constexpr   int QTMU_TRIG_0_RANGE_SETTING_OFFSET = 4;
        constexpr   int QTMU_TRIG_0_RANGE_SETTING_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_0_W0 = 0x4;
        constexpr   int QTMU_TRIG_0_W0_OFFSET = 2;
        constexpr   int QTMU_TRIG_0_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_0_FILTER_SETTING = 0x3;
        constexpr   int QTMU_TRIG_0_FILTER_SETTING_OFFSET = 0;
        constexpr   int QTMU_TRIG_0_FILTER_SETTING_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_STRT_1
        constexpr  XDB::REG_ADDR_TYPE QTMU_STRT_1 = 0x17;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_1_W3 = 0x2000;
        constexpr   int QTMU_STRT_1_W3_OFFSET = 13;
        constexpr   int QTMU_STRT_1_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_1_TMU_BUS_SEL = 0x1800;
        constexpr   int QTMU_STRT_1_TMU_BUS_SEL_OFFSET = 11;
        constexpr   int QTMU_STRT_1_TMU_BUS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_1_W2 = 0x400;
        constexpr   int QTMU_STRT_1_W2_OFFSET = 10;
        constexpr   int QTMU_STRT_1_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_1_INPUT_SEL = 0x300;
        constexpr   int QTMU_STRT_1_INPUT_SEL_OFFSET = 8;
        constexpr   int QTMU_STRT_1_INPUT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_1_W1 = 0x80;
        constexpr   int QTMU_STRT_1_W1_OFFSET = 7;
        constexpr   int QTMU_STRT_1_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_1_RANGE_SETTING = 0x70;
        constexpr   int QTMU_STRT_1_RANGE_SETTING_OFFSET = 4;
        constexpr   int QTMU_STRT_1_RANGE_SETTING_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_1_W0 = 0x4;
        constexpr   int QTMU_STRT_1_W0_OFFSET = 2;
        constexpr   int QTMU_STRT_1_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_1_FILTER_SETTING = 0x3;
        constexpr   int QTMU_STRT_1_FILTER_SETTING_OFFSET = 0;
        constexpr   int QTMU_STRT_1_FILTER_SETTING_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_STOP_1
        constexpr  XDB::REG_ADDR_TYPE QTMU_STOP_1 = 0x18;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_1_W3 = 0x2000;
        constexpr   int QTMU_STOP_1_W3_OFFSET = 13;
        constexpr   int QTMU_STOP_1_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_1_TMU_BUS_SEL = 0x1800;
        constexpr   int QTMU_STOP_1_TMU_BUS_SEL_OFFSET = 11;
        constexpr   int QTMU_STOP_1_TMU_BUS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_1_W2 = 0x400;
        constexpr   int QTMU_STOP_1_W2_OFFSET = 10;
        constexpr   int QTMU_STOP_1_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_1_INPUT_SEL = 0x300;
        constexpr   int QTMU_STOP_1_INPUT_SEL_OFFSET = 8;
        constexpr   int QTMU_STOP_1_INPUT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_1_W1 = 0x80;
        constexpr   int QTMU_STOP_1_W1_OFFSET = 7;
        constexpr   int QTMU_STOP_1_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_1_RANGE_SETTING = 0x70;
        constexpr   int QTMU_STOP_1_RANGE_SETTING_OFFSET = 4;
        constexpr   int QTMU_STOP_1_RANGE_SETTING_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_1_W0 = 0x4;
        constexpr   int QTMU_STOP_1_W0_OFFSET = 2;
        constexpr   int QTMU_STOP_1_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_1_FILTER_SETTING = 0x3;
        constexpr   int QTMU_STOP_1_FILTER_SETTING_OFFSET = 0;
        constexpr   int QTMU_STOP_1_FILTER_SETTING_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_TRIG_1
        constexpr  XDB::REG_ADDR_TYPE QTMU_TRIG_1 = 0x19;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_1_W3 = 0x2000;
        constexpr   int QTMU_TRIG_1_W3_OFFSET = 13;
        constexpr   int QTMU_TRIG_1_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_1_TMU_BUS_SEL = 0x1800;
        constexpr   int QTMU_TRIG_1_TMU_BUS_SEL_OFFSET = 11;
        constexpr   int QTMU_TRIG_1_TMU_BUS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_1_W2 = 0x400;
        constexpr   int QTMU_TRIG_1_W2_OFFSET = 10;
        constexpr   int QTMU_TRIG_1_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_1_INPUT_SEL = 0x300;
        constexpr   int QTMU_TRIG_1_INPUT_SEL_OFFSET = 8;
        constexpr   int QTMU_TRIG_1_INPUT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_1_W1 = 0x80;
        constexpr   int QTMU_TRIG_1_W1_OFFSET = 7;
        constexpr   int QTMU_TRIG_1_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_1_RANGE_SETTING = 0x70;
        constexpr   int QTMU_TRIG_1_RANGE_SETTING_OFFSET = 4;
        constexpr   int QTMU_TRIG_1_RANGE_SETTING_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_1_W0 = 0x4;
        constexpr   int QTMU_TRIG_1_W0_OFFSET = 2;
        constexpr   int QTMU_TRIG_1_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_1_FILTER_SETTING = 0x3;
        constexpr   int QTMU_TRIG_1_FILTER_SETTING_OFFSET = 0;
        constexpr   int QTMU_TRIG_1_FILTER_SETTING_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_STRT_2
        constexpr  XDB::REG_ADDR_TYPE QTMU_STRT_2 = 0x1a;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_2_W3 = 0x2000;
        constexpr   int QTMU_STRT_2_W3_OFFSET = 13;
        constexpr   int QTMU_STRT_2_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_2_TMU_BUS_SEL = 0x1800;
        constexpr   int QTMU_STRT_2_TMU_BUS_SEL_OFFSET = 11;
        constexpr   int QTMU_STRT_2_TMU_BUS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_2_W2 = 0x400;
        constexpr   int QTMU_STRT_2_W2_OFFSET = 10;
        constexpr   int QTMU_STRT_2_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_2_INPUT_SEL = 0x300;
        constexpr   int QTMU_STRT_2_INPUT_SEL_OFFSET = 8;
        constexpr   int QTMU_STRT_2_INPUT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_2_W1 = 0x80;
        constexpr   int QTMU_STRT_2_W1_OFFSET = 7;
        constexpr   int QTMU_STRT_2_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_2_RANGE_SETTING = 0x70;
        constexpr   int QTMU_STRT_2_RANGE_SETTING_OFFSET = 4;
        constexpr   int QTMU_STRT_2_RANGE_SETTING_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_2_W0 = 0x4;
        constexpr   int QTMU_STRT_2_W0_OFFSET = 2;
        constexpr   int QTMU_STRT_2_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_2_FILTER_SETTING = 0x3;
        constexpr   int QTMU_STRT_2_FILTER_SETTING_OFFSET = 0;
        constexpr   int QTMU_STRT_2_FILTER_SETTING_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_STOP_2
        constexpr  XDB::REG_ADDR_TYPE QTMU_STOP_2 = 0x1b;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_2_W3 = 0x2000;
        constexpr   int QTMU_STOP_2_W3_OFFSET = 13;
        constexpr   int QTMU_STOP_2_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_2_TMU_BUS_SEL = 0x1800;
        constexpr   int QTMU_STOP_2_TMU_BUS_SEL_OFFSET = 11;
        constexpr   int QTMU_STOP_2_TMU_BUS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_2_W2 = 0x400;
        constexpr   int QTMU_STOP_2_W2_OFFSET = 10;
        constexpr   int QTMU_STOP_2_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_2_INPUT_SEL = 0x300;
        constexpr   int QTMU_STOP_2_INPUT_SEL_OFFSET = 8;
        constexpr   int QTMU_STOP_2_INPUT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_2_W1 = 0x80;
        constexpr   int QTMU_STOP_2_W1_OFFSET = 7;
        constexpr   int QTMU_STOP_2_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_2_RANGE_SETTING = 0x70;
        constexpr   int QTMU_STOP_2_RANGE_SETTING_OFFSET = 4;
        constexpr   int QTMU_STOP_2_RANGE_SETTING_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_2_W0 = 0x4;
        constexpr   int QTMU_STOP_2_W0_OFFSET = 2;
        constexpr   int QTMU_STOP_2_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_2_FILTER_SETTING = 0x3;
        constexpr   int QTMU_STOP_2_FILTER_SETTING_OFFSET = 0;
        constexpr   int QTMU_STOP_2_FILTER_SETTING_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_TRIG_2
        constexpr  XDB::REG_ADDR_TYPE QTMU_TRIG_2 = 0x1c;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_2_W3 = 0x2000;
        constexpr   int QTMU_TRIG_2_W3_OFFSET = 13;
        constexpr   int QTMU_TRIG_2_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_2_TMU_BUS_SEL = 0x1800;
        constexpr   int QTMU_TRIG_2_TMU_BUS_SEL_OFFSET = 11;
        constexpr   int QTMU_TRIG_2_TMU_BUS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_2_W2 = 0x400;
        constexpr   int QTMU_TRIG_2_W2_OFFSET = 10;
        constexpr   int QTMU_TRIG_2_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_2_INPUT_SEL = 0x300;
        constexpr   int QTMU_TRIG_2_INPUT_SEL_OFFSET = 8;
        constexpr   int QTMU_TRIG_2_INPUT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_2_W1 = 0x80;
        constexpr   int QTMU_TRIG_2_W1_OFFSET = 7;
        constexpr   int QTMU_TRIG_2_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_2_RANGE_SETTING = 0x70;
        constexpr   int QTMU_TRIG_2_RANGE_SETTING_OFFSET = 4;
        constexpr   int QTMU_TRIG_2_RANGE_SETTING_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_2_W0 = 0x4;
        constexpr   int QTMU_TRIG_2_W0_OFFSET = 2;
        constexpr   int QTMU_TRIG_2_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_2_FILTER_SETTING = 0x3;
        constexpr   int QTMU_TRIG_2_FILTER_SETTING_OFFSET = 0;
        constexpr   int QTMU_TRIG_2_FILTER_SETTING_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_STRT_3
        constexpr  XDB::REG_ADDR_TYPE QTMU_STRT_3 = 0x1d;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_3_W3 = 0x2000;
        constexpr   int QTMU_STRT_3_W3_OFFSET = 13;
        constexpr   int QTMU_STRT_3_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_3_TMU_BUS_SEL = 0x1800;
        constexpr   int QTMU_STRT_3_TMU_BUS_SEL_OFFSET = 11;
        constexpr   int QTMU_STRT_3_TMU_BUS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_3_W2 = 0x400;
        constexpr   int QTMU_STRT_3_W2_OFFSET = 10;
        constexpr   int QTMU_STRT_3_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_3_INPUT_SEL = 0x300;
        constexpr   int QTMU_STRT_3_INPUT_SEL_OFFSET = 8;
        constexpr   int QTMU_STRT_3_INPUT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_3_W1 = 0x80;
        constexpr   int QTMU_STRT_3_W1_OFFSET = 7;
        constexpr   int QTMU_STRT_3_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_3_RANGE_SETTING = 0x70;
        constexpr   int QTMU_STRT_3_RANGE_SETTING_OFFSET = 4;
        constexpr   int QTMU_STRT_3_RANGE_SETTING_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_3_W0 = 0x4;
        constexpr   int QTMU_STRT_3_W0_OFFSET = 2;
        constexpr   int QTMU_STRT_3_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STRT_3_FILTER_SETTING = 0x3;
        constexpr   int QTMU_STRT_3_FILTER_SETTING_OFFSET = 0;
        constexpr   int QTMU_STRT_3_FILTER_SETTING_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_STOP_3
        constexpr  XDB::REG_ADDR_TYPE QTMU_STOP_3 = 0x1e;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_3_W3 = 0x2000;
        constexpr   int QTMU_STOP_3_W3_OFFSET = 13;
        constexpr   int QTMU_STOP_3_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_3_TMU_BUS_SEL = 0x1800;
        constexpr   int QTMU_STOP_3_TMU_BUS_SEL_OFFSET = 11;
        constexpr   int QTMU_STOP_3_TMU_BUS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_3_W2 = 0x400;
        constexpr   int QTMU_STOP_3_W2_OFFSET = 10;
        constexpr   int QTMU_STOP_3_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_3_INPUT_SEL = 0x300;
        constexpr   int QTMU_STOP_3_INPUT_SEL_OFFSET = 8;
        constexpr   int QTMU_STOP_3_INPUT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_3_W1 = 0x80;
        constexpr   int QTMU_STOP_3_W1_OFFSET = 7;
        constexpr   int QTMU_STOP_3_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_3_RANGE_SETTING = 0x70;
        constexpr   int QTMU_STOP_3_RANGE_SETTING_OFFSET = 4;
        constexpr   int QTMU_STOP_3_RANGE_SETTING_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_3_W0 = 0x4;
        constexpr   int QTMU_STOP_3_W0_OFFSET = 2;
        constexpr   int QTMU_STOP_3_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_STOP_3_FILTER_SETTING = 0x3;
        constexpr   int QTMU_STOP_3_FILTER_SETTING_OFFSET = 0;
        constexpr   int QTMU_STOP_3_FILTER_SETTING_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_TRIG_3
        constexpr  XDB::REG_ADDR_TYPE QTMU_TRIG_3 = 0x1f;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_3_W3 = 0x2000;
        constexpr   int QTMU_TRIG_3_W3_OFFSET = 13;
        constexpr   int QTMU_TRIG_3_W3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_3_TMU_BUS_SEL = 0x1800;
        constexpr   int QTMU_TRIG_3_TMU_BUS_SEL_OFFSET = 11;
        constexpr   int QTMU_TRIG_3_TMU_BUS_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_3_W2 = 0x400;
        constexpr   int QTMU_TRIG_3_W2_OFFSET = 10;
        constexpr   int QTMU_TRIG_3_W2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_3_INPUT_SEL = 0x300;
        constexpr   int QTMU_TRIG_3_INPUT_SEL_OFFSET = 8;
        constexpr   int QTMU_TRIG_3_INPUT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_3_W1 = 0x80;
        constexpr   int QTMU_TRIG_3_W1_OFFSET = 7;
        constexpr   int QTMU_TRIG_3_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_3_RANGE_SETTING = 0x70;
        constexpr   int QTMU_TRIG_3_RANGE_SETTING_OFFSET = 4;
        constexpr   int QTMU_TRIG_3_RANGE_SETTING_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_3_W0 = 0x4;
        constexpr   int QTMU_TRIG_3_W0_OFFSET = 2;
        constexpr   int QTMU_TRIG_3_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_TRIG_3_FILTER_SETTING = 0x3;
        constexpr   int QTMU_TRIG_3_FILTER_SETTING_OFFSET = 0;
        constexpr   int QTMU_TRIG_3_FILTER_SETTING_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_RLY_STRT01
        constexpr  XDB::REG_ADDR_TYPE QTMU_RLY_STRT01 = 0x20;
        constexpr   XDB::REG_MASK_TYPE QTMU_RLY_STRT01_RLY_STRT_1 = 0xff00;
        constexpr   int QTMU_RLY_STRT01_RLY_STRT_1_OFFSET = 8;
        constexpr   int QTMU_RLY_STRT01_RLY_STRT_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_RLY_STRT01_RLY_STRT_0 = 0xff;
        constexpr   int QTMU_RLY_STRT01_RLY_STRT_0_OFFSET = 0;
        constexpr   int QTMU_RLY_STRT01_RLY_STRT_0_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_RLY_STOP01
        constexpr  XDB::REG_ADDR_TYPE QTMU_RLY_STOP01 = 0x21;
        constexpr   XDB::REG_MASK_TYPE QTMU_RLY_STOP01_RLY_STOP_1 = 0xff00;
        constexpr   int QTMU_RLY_STOP01_RLY_STOP_1_OFFSET = 8;
        constexpr   int QTMU_RLY_STOP01_RLY_STOP_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_RLY_STOP01_RLY_STOP_0 = 0xff;
        constexpr   int QTMU_RLY_STOP01_RLY_STOP_0_OFFSET = 0;
        constexpr   int QTMU_RLY_STOP01_RLY_STOP_0_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_RLY_TRIG01
        constexpr  XDB::REG_ADDR_TYPE QTMU_RLY_TRIG01 = 0x22;
        constexpr   XDB::REG_MASK_TYPE QTMU_RLY_TRIG01_RLY_TRIG_1 = 0xff00;
        constexpr   int QTMU_RLY_TRIG01_RLY_TRIG_1_OFFSET = 8;
        constexpr   int QTMU_RLY_TRIG01_RLY_TRIG_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_RLY_TRIG01_RLY_TRIG_0 = 0xff;
        constexpr   int QTMU_RLY_TRIG01_RLY_TRIG_0_OFFSET = 0;
        constexpr   int QTMU_RLY_TRIG01_RLY_TRIG_0_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_RLY_INP01
        constexpr  XDB::REG_ADDR_TYPE QTMU_RLY_INP01 = 0x23;
        constexpr   XDB::REG_MASK_TYPE QTMU_RLY_INP01_RLY_INP_1 = 0xff00;
        constexpr   int QTMU_RLY_INP01_RLY_INP_1_OFFSET = 8;
        constexpr   int QTMU_RLY_INP01_RLY_INP_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_RLY_INP01_RLY_INP_0 = 0xff;
        constexpr   int QTMU_RLY_INP01_RLY_INP_0_OFFSET = 0;
        constexpr   int QTMU_RLY_INP01_RLY_INP_0_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_RLY_STRT23
        constexpr  XDB::REG_ADDR_TYPE QTMU_RLY_STRT23 = 0x24;
        constexpr   XDB::REG_MASK_TYPE QTMU_RLY_STRT23_RLY_STRT_3 = 0xff00;
        constexpr   int QTMU_RLY_STRT23_RLY_STRT_3_OFFSET = 8;
        constexpr   int QTMU_RLY_STRT23_RLY_STRT_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_RLY_STRT23_RLY_STRT_2 = 0xff;
        constexpr   int QTMU_RLY_STRT23_RLY_STRT_2_OFFSET = 0;
        constexpr   int QTMU_RLY_STRT23_RLY_STRT_2_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_RLY_STOP23
        constexpr  XDB::REG_ADDR_TYPE QTMU_RLY_STOP23 = 0x25;
        constexpr   XDB::REG_MASK_TYPE QTMU_RLY_STOP23_RLY_STOP_3 = 0xff00;
        constexpr   int QTMU_RLY_STOP23_RLY_STOP_3_OFFSET = 8;
        constexpr   int QTMU_RLY_STOP23_RLY_STOP_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_RLY_STOP23_RLY_STOP_2 = 0xff;
        constexpr   int QTMU_RLY_STOP23_RLY_STOP_2_OFFSET = 0;
        constexpr   int QTMU_RLY_STOP23_RLY_STOP_2_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_RLY_TRIG23
        constexpr  XDB::REG_ADDR_TYPE QTMU_RLY_TRIG23 = 0x26;
        constexpr   XDB::REG_MASK_TYPE QTMU_RLY_TRIG23_RLY_TRIG_3 = 0xff00;
        constexpr   int QTMU_RLY_TRIG23_RLY_TRIG_3_OFFSET = 8;
        constexpr   int QTMU_RLY_TRIG23_RLY_TRIG_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_RLY_TRIG23_RLY_TRIG_2 = 0xff;
        constexpr   int QTMU_RLY_TRIG23_RLY_TRIG_2_OFFSET = 0;
        constexpr   int QTMU_RLY_TRIG23_RLY_TRIG_2_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_RLY_INP23
        constexpr  XDB::REG_ADDR_TYPE QTMU_RLY_INP23 = 0x27;
        constexpr   XDB::REG_MASK_TYPE QTMU_RLY_INP23_RLY_INP_3 = 0xff00;
        constexpr   int QTMU_RLY_INP23_RLY_INP_3_OFFSET = 8;
        constexpr   int QTMU_RLY_INP23_RLY_INP_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_RLY_INP23_RLY_INP_2 = 0xff;
        constexpr   int QTMU_RLY_INP23_RLY_INP_2_OFFSET = 0;
        constexpr   int QTMU_RLY_INP23_RLY_INP_2_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_RLY_C
        constexpr  XDB::REG_ADDR_TYPE QTMU_RLY_C = 0x28;
        constexpr   XDB::REG_MASK_TYPE QTMU_RLY_C_RLY_C = 0xff;
        constexpr   int QTMU_RLY_C_RLY_C_OFFSET = 0;
        constexpr   int QTMU_RLY_C_RLY_C_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_POT_CHAN
        constexpr  XDB::REG_ADDR_TYPE QTMU_POT_CHAN = 0x30;
        constexpr   XDB::REG_MASK_TYPE QTMU_POT_CHAN_CHAN = 0xc;
        constexpr   int QTMU_POT_CHAN_CHAN_OFFSET = 2;
        constexpr   int QTMU_POT_CHAN_CHAN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_POT_CHAN_LINE = 0x3;
        constexpr   int QTMU_POT_CHAN_LINE_OFFSET = 0;
        constexpr   int QTMU_POT_CHAN_LINE_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_POT_DATA
        constexpr  XDB::REG_ADDR_TYPE QTMU_POT_DATA = 0x31;
        constexpr   XDB::REG_MASK_TYPE QTMU_POT_DATA_A0 = 0x100;
        constexpr   int QTMU_POT_DATA_A0_OFFSET = 8;
        constexpr   int QTMU_POT_DATA_A0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_POT_DATA_DATA = 0xff;
        constexpr   int QTMU_POT_DATA_DATA_OFFSET = 0;
        constexpr   int QTMU_POT_DATA_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_DAC_CHAN
        constexpr  XDB::REG_ADDR_TYPE QTMU_DAC_CHAN = 0x32;
        constexpr   XDB::REG_MASK_TYPE QTMU_DAC_CHAN_W0 = 0x20;
        constexpr   int QTMU_DAC_CHAN_W0_OFFSET = 5;
        constexpr   int QTMU_DAC_CHAN_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_DAC_CHAN_CHAN = 0x18;
        constexpr   int QTMU_DAC_CHAN_CHAN_OFFSET = 3;
        constexpr   int QTMU_DAC_CHAN_CHAN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_DAC_CHAN_VOUT = 0x7;
        constexpr   int QTMU_DAC_CHAN_VOUT_OFFSET = 0;
        constexpr   int QTMU_DAC_CHAN_VOUT_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_DAC_DATA
        constexpr  XDB::REG_ADDR_TYPE QTMU_DAC_DATA = 0x33;
        constexpr   XDB::REG_MASK_TYPE QTMU_DAC_DATA_W0 = 0x1000;
        constexpr   int QTMU_DAC_DATA_W0_OFFSET = 12;
        constexpr   int QTMU_DAC_DATA_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_DAC_DATA_DATA = 0xfff;
        constexpr   int QTMU_DAC_DATA_DATA_OFFSET = 0;
        constexpr   int QTMU_DAC_DATA_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_BUS_DATA
        constexpr  XDB::REG_ADDR_TYPE QTMU_BUS_DATA = 0x3e;
        constexpr   XDB::REG_MASK_TYPE QTMU_BUS_DATA_DATA = 0xffff;
        constexpr   int QTMU_BUS_DATA_DATA_OFFSET = 0;
        constexpr   int QTMU_BUS_DATA_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_BUS_ACT
        constexpr  XDB::REG_ADDR_TYPE QTMU_BUS_ACT = 0x3f;
        constexpr   XDB::REG_MASK_TYPE QTMU_BUS_ACT_DATA = 0x1fff;
        constexpr   int QTMU_BUS_ACT_DATA_OFFSET = 0;
        constexpr   int QTMU_BUS_ACT_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_WAV_PER
        constexpr  XDB::REG_ADDR_TYPE QTMU_WAV_PER = 0x40;
        constexpr   XDB::REG_MASK_TYPE QTMU_WAV_PER_WAV_PER = 0xffff;
        constexpr   int QTMU_WAV_PER_WAV_PER_OFFSET = 0;
        constexpr   int QTMU_WAV_PER_WAV_PER_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_WAV_PWD
        constexpr  XDB::REG_ADDR_TYPE QTMU_WAV_PWD = 0x41;
        constexpr   XDB::REG_MASK_TYPE QTMU_WAV_PWD_WAV_PWD = 0xffff;
        constexpr   int QTMU_WAV_PWD_WAV_PWD_OFFSET = 0;
        constexpr   int QTMU_WAV_PWD_WAV_PWD_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_WAV_MOD
        constexpr  XDB::REG_ADDR_TYPE QTMU_WAV_MOD = 0x42;
        constexpr   XDB::REG_MASK_TYPE QTMU_WAV_MOD_REESRVED = 0xfffc;
        constexpr   int QTMU_WAV_MOD_REESRVED_OFFSET = 2;
        constexpr   int QTMU_WAV_MOD_REESRVED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_WAV_MOD_EN1 = 0x2;
        constexpr   int QTMU_WAV_MOD_EN1_OFFSET = 1;
        constexpr   int QTMU_WAV_MOD_EN1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_WAV_MOD_EN0 = 0x1;
        constexpr   int QTMU_WAV_MOD_EN0_OFFSET = 0;
        constexpr   int QTMU_WAV_MOD_EN0_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_PUL_NUM
        constexpr  XDB::REG_ADDR_TYPE QTMU_PUL_NUM = 0x43;
        constexpr   XDB::REG_MASK_TYPE QTMU_PUL_NUM_PUL_NUM = 0xffff;
        constexpr   int QTMU_PUL_NUM_PUL_NUM_OFFSET = 0;
        constexpr   int QTMU_PUL_NUM_PUL_NUM_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_SYN_RS_SEL
        constexpr  XDB::REG_ADDR_TYPE QTMU_SYN_RS_SEL = 0x44;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYN_RS_SEL_REESRVED = 0xff00;
        constexpr   int QTMU_SYN_RS_SEL_REESRVED_OFFSET = 8;
        constexpr   int QTMU_SYN_RS_SEL_REESRVED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYN_RS_SEL_W1 = 0x80;
        constexpr   int QTMU_SYN_RS_SEL_W1_OFFSET = 7;
        constexpr   int QTMU_SYN_RS_SEL_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYN_RS_SEL_RST_SYN_SEL = 0x70;
        constexpr   int QTMU_SYN_RS_SEL_RST_SYN_SEL_OFFSET = 4;
        constexpr   int QTMU_SYN_RS_SEL_RST_SYN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYN_RS_SEL_W0 = 0x8;
        constexpr   int QTMU_SYN_RS_SEL_W0_OFFSET = 3;
        constexpr   int QTMU_SYN_RS_SEL_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SYN_RS_SEL_SET_SYN_SEL = 0x7;
        constexpr   int QTMU_SYN_RS_SEL_SET_SYN_SEL_OFFSET = 0;
        constexpr   int QTMU_SYN_RS_SEL_SET_SYN_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_SELF_SEL
        constexpr  XDB::REG_ADDR_TYPE QTMU_SELF_SEL = 0x45;
        constexpr   XDB::REG_MASK_TYPE QTMU_SELF_SEL_REESRVED = 0xfffc;
        constexpr   int QTMU_SELF_SEL_REESRVED_OFFSET = 2;
        constexpr   int QTMU_SELF_SEL_REESRVED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SELF_SEL_ST_SEL = 0x3;
        constexpr   int QTMU_SELF_SEL_ST_SEL_OFFSET = 0;
        constexpr   int QTMU_SELF_SEL_ST_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_SELF_SEL1
        constexpr  XDB::REG_ADDR_TYPE QTMU_SELF_SEL1 = 0x46;
        constexpr   XDB::REG_MASK_TYPE QTMU_SELF_SEL1_REESRVED = 0xf000;
        constexpr   int QTMU_SELF_SEL1_REESRVED_OFFSET = 12;
        constexpr   int QTMU_SELF_SEL1_REESRVED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SELF_SEL1_W1 = 0x800;
        constexpr   int QTMU_SELF_SEL1_W1_OFFSET = 11;
        constexpr   int QTMU_SELF_SEL1_W1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SELF_SEL1_SEL_10_STOP = 0x7c0;
        constexpr   int QTMU_SELF_SEL1_SEL_10_STOP_OFFSET = 6;
        constexpr   int QTMU_SELF_SEL1_SEL_10_STOP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SELF_SEL1_W0 = 0x20;
        constexpr   int QTMU_SELF_SEL1_W0_OFFSET = 5;
        constexpr   int QTMU_SELF_SEL1_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SELF_SEL1_SEL_4_STOP = 0x1f;
        constexpr   int QTMU_SELF_SEL1_SEL_4_STOP_OFFSET = 0;
        constexpr   int QTMU_SELF_SEL1_SEL_4_STOP_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_SELF_SEL2
        constexpr  XDB::REG_ADDR_TYPE QTMU_SELF_SEL2 = 0x47;
        constexpr   XDB::REG_MASK_TYPE QTMU_SELF_SEL2_REESRVED = 0xffc0;
        constexpr   int QTMU_SELF_SEL2_REESRVED_OFFSET = 6;
        constexpr   int QTMU_SELF_SEL2_REESRVED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SELF_SEL2_W0 = 0x20;
        constexpr   int QTMU_SELF_SEL2_W0_OFFSET = 5;
        constexpr   int QTMU_SELF_SEL2_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_SELF_SEL2_SEL_4_TRIG = 0x1f;
        constexpr   int QTMU_SELF_SEL2_SEL_4_TRIG_OFFSET = 0;
        constexpr   int QTMU_SELF_SEL2_SEL_4_TRIG_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_CPUA_FIFO_0
        constexpr  XDB::REG_ADDR_TYPE QTMU_CPUA_FIFO_0 = 0x48;
        constexpr   XDB::REG_MASK_TYPE QTMU_CPUA_FIFO_0_DATA_L = 0xffff;
        constexpr   int QTMU_CPUA_FIFO_0_DATA_L_OFFSET = 0;
        constexpr   int QTMU_CPUA_FIFO_0_DATA_L_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_CPUA_FIFO_1
        constexpr  XDB::REG_ADDR_TYPE QTMU_CPUA_FIFO_1 = 0x49;
        constexpr   XDB::REG_MASK_TYPE QTMU_CPUA_FIFO_1_DATA_H = 0xffff;
        constexpr   int QTMU_CPUA_FIFO_1_DATA_H_OFFSET = 0;
        constexpr   int QTMU_CPUA_FIFO_1_DATA_H_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_CPUB_FIFO_0
        constexpr  XDB::REG_ADDR_TYPE QTMU_CPUB_FIFO_0 = 0x4a;
        constexpr   XDB::REG_MASK_TYPE QTMU_CPUB_FIFO_0_DATA_L = 0xffff;
        constexpr   int QTMU_CPUB_FIFO_0_DATA_L_OFFSET = 0;
        constexpr   int QTMU_CPUB_FIFO_0_DATA_L_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_CPUB_FIFO_1
        constexpr  XDB::REG_ADDR_TYPE QTMU_CPUB_FIFO_1 = 0x4b;
        constexpr   XDB::REG_MASK_TYPE QTMU_CPUB_FIFO_1_DATA_H = 0xffff;
        constexpr   int QTMU_CPUB_FIFO_1_DATA_H_OFFSET = 0;
        constexpr   int QTMU_CPUB_FIFO_1_DATA_H_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_BIG_STATES
        constexpr  XDB::REG_ADDR_TYPE QTMU_BIG_STATES = 0x4c;
        constexpr   XDB::REG_MASK_TYPE QTMU_BIG_STATES_SBB_STAT = 0xc000;
        constexpr   int QTMU_BIG_STATES_SBB_STAT_OFFSET = 14;
        constexpr   int QTMU_BIG_STATES_SBB_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BIG_STATES_BIG_STAT = 0x3000;
        constexpr   int QTMU_BIG_STATES_BIG_STAT_OFFSET = 12;
        constexpr   int QTMU_BIG_STATES_BIG_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BIG_STATES_W0 = 0x200;
        constexpr   int QTMU_BIG_STATES_W0_OFFSET = 9;
        constexpr   int QTMU_BIG_STATES_W0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BIG_STATES_SBB_IF_STATE = 0x1f0;
        constexpr   int QTMU_BIG_STATES_SBB_IF_STATE_OFFSET = 4;
        constexpr   int QTMU_BIG_STATES_SBB_IF_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_BIG_STATES_BIG_REG_STATE = 0xf;
        constexpr   int QTMU_BIG_STATES_BIG_REG_STATE_OFFSET = 0;
        constexpr   int QTMU_BIG_STATES_BIG_REG_STATE_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_HUG_STATES
        constexpr  XDB::REG_ADDR_TYPE QTMU_HUG_STATES = 0x4d;
        constexpr   XDB::REG_MASK_TYPE QTMU_HUG_STATES_SBB_STAT = 0xc000;
        constexpr   int QTMU_HUG_STATES_SBB_STAT_OFFSET = 14;
        constexpr   int QTMU_HUG_STATES_SBB_STAT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_HUG_STATES_SMI_IF_STATE = 0xf0;
        constexpr   int QTMU_HUG_STATES_SMI_IF_STATE_OFFSET = 4;
        constexpr   int QTMU_HUG_STATES_SMI_IF_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_HUG_STATES_CPU_IF_B = 0xc;
        constexpr   int QTMU_HUG_STATES_CPU_IF_B_OFFSET = 2;
        constexpr   int QTMU_HUG_STATES_CPU_IF_B_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE QTMU_HUG_STATES_CPU_IF_A = 0x3;
        constexpr   int QTMU_HUG_STATES_CPU_IF_A_OFFSET = 0;
        constexpr   int QTMU_HUG_STATES_CPU_IF_A_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_HUGADDR_LO
        constexpr  XDB::REG_ADDR_TYPE QTMU_HUGADDR_LO = 0x4e;
        constexpr   XDB::REG_MASK_TYPE QTMU_HUGADDR_LO_HUGADDR_LO = 0xffff;
        constexpr   int QTMU_HUGADDR_LO_HUGADDR_LO_OFFSET = 0;
        constexpr   int QTMU_HUGADDR_LO_HUGADDR_LO_RESET = 0x0;
        // Definitions for Big_Address_rev0::QTMU_HUGADDR_HI
        constexpr  XDB::REG_ADDR_TYPE QTMU_HUGADDR_HI = 0x4f;
        constexpr   XDB::REG_MASK_TYPE QTMU_HUGADDR_HI_HUGADDR_HI = 0xff;
        constexpr   int QTMU_HUGADDR_HI_HUGADDR_HI_OFFSET = 0;
        constexpr   int QTMU_HUGADDR_HI_HUGADDR_HI_RESET = 0x0;
      // End Module Big_Address
      // Begin Module Big_to_Huge_Addresses
        // Definitions for Big_to_Huge_Addresses_rev0::QTMU_BD_ACC_A
        constexpr  XDB::REG_ADDR_TYPE QTMU_BD_ACC_A = 0xff;
        constexpr   XDB::REG_MASK_TYPE QTMU_BD_ACC_A_BD_ACC_A = 0xffff;
        constexpr   int QTMU_BD_ACC_A_BD_ACC_A_OFFSET = 0;
        constexpr   int QTMU_BD_ACC_A_BD_ACC_A_RESET = 0x0;
        // Definitions for Big_to_Huge_Addresses_rev0::QTMU_BD_ACC_B
        constexpr  XDB::REG_ADDR_TYPE QTMU_BD_ACC_B = 0x1ff;
        constexpr   XDB::REG_MASK_TYPE QTMU_BD_ACC_B_BD_ACC_B = 0xffff;
        constexpr   int QTMU_BD_ACC_B_BD_ACC_B_OFFSET = 0;
        constexpr   int QTMU_BD_ACC_B_BD_ACC_B_RESET = 0x0;
      // End Module Big_to_Huge_Addresses
      // Begin Module TmuHugeMap
        // Definitions for TmuHugeMap_rev0::TUBDID_0
        constexpr  XDB::REG_ADDR_TYPE TUBDID_0 = 0x50;
        constexpr   XDB::REG_MASK_TYPE TUBDID_0_LTX = 0x4000;
        constexpr   int TUBDID_0_LTX_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE TUBDID_0_PART_NUM = 0x3fff;
        constexpr   int TUBDID_0_PART_NUM_OFFSET = 0;
        constexpr   int TUBDID_0_PART_NUM_RESET = 0x415;
        // Definitions for TmuHugeMap_rev0::TUBDEEPRM_0
        constexpr  XDB::REG_ADDR_TYPE TUBDEEPRM_0 = 0x51;
        constexpr   XDB::REG_MASK_TYPE TUBDEEPRM_0_BRD_I2C_READ_DATA = 0x80;
        constexpr   int TUBDEEPRM_0_BRD_I2C_READ_DATA_OFFSET = 7;
        constexpr   int TUBDEEPRM_0_BRD_I2C_READ_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TUBDEEPRM_0_BRD_I2C_WRITE_ENABLE = 0x4;
        constexpr   int TUBDEEPRM_0_BRD_I2C_WRITE_ENABLE_OFFSET = 2;
        constexpr   int TUBDEEPRM_0_BRD_I2C_WRITE_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TUBDEEPRM_0_CLK = 0x2;
        constexpr   int TUBDEEPRM_0_CLK_OFFSET = 1;
        constexpr   int TUBDEEPRM_0_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TUBDEEPRM_0_WD = 0x1;
        constexpr   int TUBDEEPRM_0_WD_OFFSET = 0;
        constexpr   int TUBDEEPRM_0_WD_RESET = 0x0;
        // Definitions for TmuHugeMap_rev0::TUTEST_0
        constexpr  XDB::REG_ADDR_TYPE TUTEST_0 = 0x52;
        constexpr   XDB::REG_MASK_TYPE TUTEST_0_DATA_H = 0xffff0000;
        constexpr   int TUTEST_0_DATA_H_OFFSET = 16;
        constexpr   int TUTEST_0_DATA_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TUTEST_0_DATA_L = 0xffff;
        constexpr   int TUTEST_0_DATA_L_OFFSET = 0;
        constexpr   int TUTEST_0_DATA_L_RESET = 0x0;
        // Definitions for TmuHugeMap_rev0::TUREV_0
        constexpr  XDB::REG_ADDR_TYPE TUREV_0 = 0x57;
        constexpr   XDB::REG_MASK_TYPE TUREV_0_MAJOR_REVISION = 0xff00;
        constexpr   int TUREV_0_MAJOR_REVISION_OFFSET = 8;
        constexpr   int TUREV_0_MAJOR_REVISION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TUREV_0_MINOR_REVISION = 0xff;
        constexpr   int TUREV_0_MINOR_REVISION_OFFSET = 0;
        constexpr   int TUREV_0_MINOR_REVISION_RESET = 0x0;
        // Definitions for TmuHugeMap_rev0::TUCH0SSAVG_0
        constexpr  XDB::REG_ADDR_TYPE TUCH0SSAVG_0 = 0xe2;
        constexpr   XDB::REG_MASK_TYPE TUCH0SSAVG_0_CNT_H = 0xffff0000;
        constexpr   int TUCH0SSAVG_0_CNT_H_OFFSET = 16;
        constexpr   int TUCH0SSAVG_0_CNT_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TUCH0SSAVG_0_CNT_L = 0xffff;
        constexpr   int TUCH0SSAVG_0_CNT_L_OFFSET = 0;
        constexpr   int TUCH0SSAVG_0_CNT_L_RESET = 0x0;
        // Definitions for TmuHugeMap_rev0::TUCH1SSAVG_0
        constexpr  XDB::REG_ADDR_TYPE TUCH1SSAVG_0 = 0xe3;
        constexpr   XDB::REG_MASK_TYPE TUCH1SSAVG_0_CNT_H = 0xffff0000;
        constexpr   int TUCH1SSAVG_0_CNT_H_OFFSET = 16;
        constexpr   int TUCH1SSAVG_0_CNT_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TUCH1SSAVG_0_CNT_L = 0xffff;
        constexpr   int TUCH1SSAVG_0_CNT_L_OFFSET = 0;
        constexpr   int TUCH1SSAVG_0_CNT_L_RESET = 0x0;
        // Definitions for TmuHugeMap_rev0::TUMEMBCNT_0
        constexpr  XDB::REG_ADDR_TYPE TUMEMBCNT_0 = 0xde;
        constexpr   XDB::REG_MASK_TYPE TUMEMBCNT_0_BLKSIZE_H = 0xff0000;
        constexpr   int TUMEMBCNT_0_BLKSIZE_H_OFFSET = 16;
        constexpr   int TUMEMBCNT_0_BLKSIZE_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TUMEMBCNT_0_BLKSIZE_L = 0xffff;
        constexpr   int TUMEMBCNT_0_BLKSIZE_L_OFFSET = 0;
        constexpr   int TUMEMBCNT_0_BLKSIZE_L_RESET = 0x0;
        // Definitions for TmuHugeMap_rev0::TUMEMADDR_0
        constexpr  XDB::REG_ADDR_TYPE TUMEMADDR_0 = 0xdf;
        constexpr   XDB::REG_MASK_TYPE TUMEMADDR_0_ADDR_H = 0xff0000;
        constexpr   int TUMEMADDR_0_ADDR_H_OFFSET = 16;
        constexpr   int TUMEMADDR_0_ADDR_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TUMEMADDR_0_ADDR_L = 0xffff;
        constexpr   int TUMEMADDR_0_ADDR_L_OFFSET = 0;
        constexpr   int TUMEMADDR_0_ADDR_L_RESET = 0x0;
        // Definitions for TmuHugeMap_rev0::TUMEMDATA_0
        constexpr  XDB::REG_ADDR_TYPE TUMEMDATA_0 = 0xe0;
        constexpr   XDB::REG_MASK_TYPE TUMEMDATA_0_DATA_U = 0xffff0000;
        constexpr   int TUMEMDATA_0_DATA_U_OFFSET = 16;
        constexpr   int TUMEMDATA_0_DATA_U_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TUMEMDATA_0_DATA_L = 0xffff;
        constexpr   int TUMEMDATA_0_DATA_L_OFFSET = 0;
        constexpr   int TUMEMDATA_0_DATA_L_RESET = 0x0;
      // End Module TmuHugeMap
      // Begin Module TmuHugeMap
        // Definitions for TmuHugeMap_rev0::TUBDID_2
        constexpr  XDB::REG_ADDR_TYPE TUBDID_2 = 0x150;
        constexpr   XDB::REG_MASK_TYPE TUBDID_2_LTX = 0x4000;
        constexpr   int TUBDID_2_LTX_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE TUBDID_2_PART_NUM = 0x3fff;
        constexpr   int TUBDID_2_PART_NUM_OFFSET = 0;
        constexpr   int TUBDID_2_PART_NUM_RESET = 0x415;
        // Definitions for TmuHugeMap_rev0::TUBDEEPRM_2
        constexpr  XDB::REG_ADDR_TYPE TUBDEEPRM_2 = 0x151;
        constexpr   XDB::REG_MASK_TYPE TUBDEEPRM_2_BRD_I2C_READ_DATA = 0x80;
        constexpr   int TUBDEEPRM_2_BRD_I2C_READ_DATA_OFFSET = 7;
        constexpr   int TUBDEEPRM_2_BRD_I2C_READ_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TUBDEEPRM_2_BRD_I2C_WRITE_ENABLE = 0x4;
        constexpr   int TUBDEEPRM_2_BRD_I2C_WRITE_ENABLE_OFFSET = 2;
        constexpr   int TUBDEEPRM_2_BRD_I2C_WRITE_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TUBDEEPRM_2_CLK = 0x2;
        constexpr   int TUBDEEPRM_2_CLK_OFFSET = 1;
        constexpr   int TUBDEEPRM_2_CLK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TUBDEEPRM_2_WD = 0x1;
        constexpr   int TUBDEEPRM_2_WD_OFFSET = 0;
        constexpr   int TUBDEEPRM_2_WD_RESET = 0x0;
        // Definitions for TmuHugeMap_rev0::TUTEST_2
        constexpr  XDB::REG_ADDR_TYPE TUTEST_2 = 0x152;
        constexpr   XDB::REG_MASK_TYPE TUTEST_2_DATA_H = 0xffff0000;
        constexpr   int TUTEST_2_DATA_H_OFFSET = 16;
        constexpr   int TUTEST_2_DATA_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TUTEST_2_DATA_L = 0xffff;
        constexpr   int TUTEST_2_DATA_L_OFFSET = 0;
        constexpr   int TUTEST_2_DATA_L_RESET = 0x0;
        // Definitions for TmuHugeMap_rev0::TUREV_2
        constexpr  XDB::REG_ADDR_TYPE TUREV_2 = 0x157;
        constexpr   XDB::REG_MASK_TYPE TUREV_2_MAJOR_REVISION = 0xff00;
        constexpr   int TUREV_2_MAJOR_REVISION_OFFSET = 8;
        constexpr   int TUREV_2_MAJOR_REVISION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TUREV_2_MINOR_REVISION = 0xff;
        constexpr   int TUREV_2_MINOR_REVISION_OFFSET = 0;
        constexpr   int TUREV_2_MINOR_REVISION_RESET = 0x0;
        // Definitions for TmuHugeMap_rev0::TUCH0SSAVG_2
        constexpr  XDB::REG_ADDR_TYPE TUCH0SSAVG_2 = 0x1e2;
        constexpr   XDB::REG_MASK_TYPE TUCH0SSAVG_2_CNT_H = 0xffff0000;
        constexpr   int TUCH0SSAVG_2_CNT_H_OFFSET = 16;
        constexpr   int TUCH0SSAVG_2_CNT_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TUCH0SSAVG_2_CNT_L = 0xffff;
        constexpr   int TUCH0SSAVG_2_CNT_L_OFFSET = 0;
        constexpr   int TUCH0SSAVG_2_CNT_L_RESET = 0x0;
        // Definitions for TmuHugeMap_rev0::TUCH1SSAVG_2
        constexpr  XDB::REG_ADDR_TYPE TUCH1SSAVG_2 = 0x1e3;
        constexpr   XDB::REG_MASK_TYPE TUCH1SSAVG_2_CNT_H = 0xffff0000;
        constexpr   int TUCH1SSAVG_2_CNT_H_OFFSET = 16;
        constexpr   int TUCH1SSAVG_2_CNT_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TUCH1SSAVG_2_CNT_L = 0xffff;
        constexpr   int TUCH1SSAVG_2_CNT_L_OFFSET = 0;
        constexpr   int TUCH1SSAVG_2_CNT_L_RESET = 0x0;
        // Definitions for TmuHugeMap_rev0::TUMEMBCNT_2
        constexpr  XDB::REG_ADDR_TYPE TUMEMBCNT_2 = 0x1de;
        constexpr   XDB::REG_MASK_TYPE TUMEMBCNT_2_BLKSIZE_H = 0xff0000;
        constexpr   int TUMEMBCNT_2_BLKSIZE_H_OFFSET = 16;
        constexpr   int TUMEMBCNT_2_BLKSIZE_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TUMEMBCNT_2_BLKSIZE_L = 0xffff;
        constexpr   int TUMEMBCNT_2_BLKSIZE_L_OFFSET = 0;
        constexpr   int TUMEMBCNT_2_BLKSIZE_L_RESET = 0x0;
        // Definitions for TmuHugeMap_rev0::TUMEMADDR_2
        constexpr  XDB::REG_ADDR_TYPE TUMEMADDR_2 = 0x1df;
        constexpr   XDB::REG_MASK_TYPE TUMEMADDR_2_ADDR_H = 0xff0000;
        constexpr   int TUMEMADDR_2_ADDR_H_OFFSET = 16;
        constexpr   int TUMEMADDR_2_ADDR_H_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TUMEMADDR_2_ADDR_L = 0xffff;
        constexpr   int TUMEMADDR_2_ADDR_L_OFFSET = 0;
        constexpr   int TUMEMADDR_2_ADDR_L_RESET = 0x0;
        // Definitions for TmuHugeMap_rev0::TUMEMDATA_2
        constexpr  XDB::REG_ADDR_TYPE TUMEMDATA_2 = 0x1e0;
        constexpr   XDB::REG_MASK_TYPE TUMEMDATA_2_DATA_U = 0xffff0000;
        constexpr   int TUMEMDATA_2_DATA_U_OFFSET = 16;
        constexpr   int TUMEMDATA_2_DATA_U_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE TUMEMDATA_2_DATA_L = 0xffff;
        constexpr   int TUMEMDATA_2_DATA_L_OFFSET = 0;
        constexpr   int TUMEMDATA_2_DATA_L_RESET = 0x0;
        // End Module TmuHugeMap
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("QTMP");
            // Module Big_Address
            myRegs.add(new XDB::RegisterInfo("QTMU_BDCTRL", QTMU_BDCTRL, 0, 0x60ef));
            myRegs.add(new XDB::RegisterInfo("QTMU_BDEEPROM", QTMU_BDEEPROM, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("QTMU_BDID", QTMU_BDID, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QTMU_BDINT", QTMU_BDINT, 0, 0x1e));
            myRegs.add(new XDB::RegisterInfo("QTMU_BDINTENB", QTMU_BDINTENB, 0, 0x1e));
            myRegs.add(new XDB::RegisterInfo("QTMU_BD_BCNT_H", QTMU_BD_BCNT_H, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QTMU_BD_BCNT_L", QTMU_BD_BCNT_L, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QTMU_BIG_STATES", QTMU_BIG_STATES, 0, 0x3ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QTMU_BIG_STATES_W0), static_cast<unsigned int>(QTMU_BIG_STATES_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QTMU_BUS_ACT", QTMU_BUS_ACT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QTMU_BUS_DATA", QTMU_BUS_DATA, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QTMU_BUS_TRG_SEL", QTMU_BUS_TRG_SEL, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("QTMU_CPUA_FIFO_0", QTMU_CPUA_FIFO_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QTMU_CPUA_FIFO_1", QTMU_CPUA_FIFO_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QTMU_CPUB_FIFO_0", QTMU_CPUB_FIFO_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QTMU_CPUB_FIFO_1", QTMU_CPUB_FIFO_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QTMU_DAC_CHAN", QTMU_DAC_CHAN, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QTMU_DAC_CHAN_W0), static_cast<unsigned int>(QTMU_DAC_CHAN_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QTMU_DAC_DATA", QTMU_DAC_DATA, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QTMU_DAC_DATA_W0), static_cast<unsigned int>(QTMU_DAC_DATA_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QTMU_DUT_SITE_ON", QTMU_DUT_SITE_ON, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QTMU_HIHALF", QTMU_HIHALF, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QTMU_HUGADDR_HI", QTMU_HUGADDR_HI, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("QTMU_HUGADDR_LO", QTMU_HUGADDR_LO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QTMU_HUG_STATES", QTMU_HUG_STATES, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QTMU_MISC_RLYS", QTMU_MISC_RLYS, 0, 0xf7f7));
            myRegs.add(new XDB::RegisterInfo("QTMU_POT_CHAN", QTMU_POT_CHAN, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("QTMU_POT_DATA", QTMU_POT_DATA, 0, 0x1ff));
            myRegs.add(new XDB::RegisterInfo("QTMU_PUL_NUM", QTMU_PUL_NUM, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QTMU_RLY_C", QTMU_RLY_C, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QTMU_RLY_INP01", QTMU_RLY_INP01, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QTMU_RLY_INP23", QTMU_RLY_INP23, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QTMU_RLY_STOP01", QTMU_RLY_STOP01, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QTMU_RLY_STOP23", QTMU_RLY_STOP23, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QTMU_RLY_STRT01", QTMU_RLY_STRT01, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QTMU_RLY_STRT23", QTMU_RLY_STRT23, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QTMU_RLY_TRIG01", QTMU_RLY_TRIG01, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QTMU_RLY_TRIG23", QTMU_RLY_TRIG23, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QTMU_SELF_SEL", QTMU_SELF_SEL, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QTMU_SELF_SEL_ST_SEL), static_cast<unsigned int>(QTMU_SELF_SEL_ST_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QTMU_SELF_SEL1", QTMU_SELF_SEL1, 0, 0xfff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QTMU_SELF_SEL1_W1), static_cast<unsigned int>(QTMU_SELF_SEL1_W1),
                           "W", static_cast<unsigned int>(QTMU_SELF_SEL1_W0), static_cast<unsigned int>(QTMU_SELF_SEL1_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QTMU_SELF_SEL2", QTMU_SELF_SEL2, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QTMU_SELF_SEL2_W0), static_cast<unsigned int>(QTMU_SELF_SEL2_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QTMU_STOP_0", QTMU_STOP_0, 0, 0x3ff7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QTMU_STOP_0_W3), static_cast<unsigned int>(QTMU_STOP_0_W3),
                           "W", static_cast<unsigned int>(QTMU_STOP_0_W2), static_cast<unsigned int>(QTMU_STOP_0_W2),
                           "W", static_cast<unsigned int>(QTMU_STOP_0_W1), static_cast<unsigned int>(QTMU_STOP_0_W1),
                           "W", static_cast<unsigned int>(QTMU_STOP_0_W0), static_cast<unsigned int>(QTMU_STOP_0_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QTMU_STOP_1", QTMU_STOP_1, 0, 0x3ff7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QTMU_STOP_1_W3), static_cast<unsigned int>(QTMU_STOP_1_W3),
                           "W", static_cast<unsigned int>(QTMU_STOP_1_W2), static_cast<unsigned int>(QTMU_STOP_1_W2),
                           "W", static_cast<unsigned int>(QTMU_STOP_1_W1), static_cast<unsigned int>(QTMU_STOP_1_W1),
                           "W", static_cast<unsigned int>(QTMU_STOP_1_W0), static_cast<unsigned int>(QTMU_STOP_1_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QTMU_STOP_2", QTMU_STOP_2, 0, 0x3ff7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QTMU_STOP_2_W3), static_cast<unsigned int>(QTMU_STOP_2_W3),
                           "W", static_cast<unsigned int>(QTMU_STOP_2_W2), static_cast<unsigned int>(QTMU_STOP_2_W2),
                           "W", static_cast<unsigned int>(QTMU_STOP_2_W1), static_cast<unsigned int>(QTMU_STOP_2_W1),
                           "W", static_cast<unsigned int>(QTMU_STOP_2_W0), static_cast<unsigned int>(QTMU_STOP_2_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QTMU_STOP_3", QTMU_STOP_3, 0, 0x3ff7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QTMU_STOP_3_W3), static_cast<unsigned int>(QTMU_STOP_3_W3),
                           "W", static_cast<unsigned int>(QTMU_STOP_3_W2), static_cast<unsigned int>(QTMU_STOP_3_W2),
                           "W", static_cast<unsigned int>(QTMU_STOP_3_W1), static_cast<unsigned int>(QTMU_STOP_3_W1),
                           "W", static_cast<unsigned int>(QTMU_STOP_3_W0), static_cast<unsigned int>(QTMU_STOP_3_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QTMU_STRT_0", QTMU_STRT_0, 0, 0x3ff7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QTMU_STRT_0_W3), static_cast<unsigned int>(QTMU_STRT_0_W3),
                           "W", static_cast<unsigned int>(QTMU_STRT_0_W2), static_cast<unsigned int>(QTMU_STRT_0_W2),
                           "W", static_cast<unsigned int>(QTMU_STRT_0_W1), static_cast<unsigned int>(QTMU_STRT_0_W1),
                           "W", static_cast<unsigned int>(QTMU_STRT_0_W0), static_cast<unsigned int>(QTMU_STRT_0_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QTMU_STRT_1", QTMU_STRT_1, 0, 0x3ff7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QTMU_STRT_1_W3), static_cast<unsigned int>(QTMU_STRT_1_W3),
                           "W", static_cast<unsigned int>(QTMU_STRT_1_W2), static_cast<unsigned int>(QTMU_STRT_1_W2),
                           "W", static_cast<unsigned int>(QTMU_STRT_1_W1), static_cast<unsigned int>(QTMU_STRT_1_W1),
                           "W", static_cast<unsigned int>(QTMU_STRT_1_W0), static_cast<unsigned int>(QTMU_STRT_1_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QTMU_STRT_2", QTMU_STRT_2, 0, 0x3ff7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QTMU_STRT_2_W3), static_cast<unsigned int>(QTMU_STRT_2_W3),
                           "W", static_cast<unsigned int>(QTMU_STRT_2_W2), static_cast<unsigned int>(QTMU_STRT_2_W2),
                           "W", static_cast<unsigned int>(QTMU_STRT_2_W1), static_cast<unsigned int>(QTMU_STRT_2_W1),
                           "W", static_cast<unsigned int>(QTMU_STRT_2_W0), static_cast<unsigned int>(QTMU_STRT_2_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QTMU_STRT_3", QTMU_STRT_3, 0, 0x3ff7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QTMU_STRT_3_W3), static_cast<unsigned int>(QTMU_STRT_3_W3),
                           "W", static_cast<unsigned int>(QTMU_STRT_3_W2), static_cast<unsigned int>(QTMU_STRT_3_W2),
                           "W", static_cast<unsigned int>(QTMU_STRT_3_W1), static_cast<unsigned int>(QTMU_STRT_3_W1),
                           "W", static_cast<unsigned int>(QTMU_STRT_3_W0), static_cast<unsigned int>(QTMU_STRT_3_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QTMU_SYNC_EN", QTMU_SYNC_EN, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QTMU_SYNC_MODE", QTMU_SYNC_MODE, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("QTMU_SYNC_READ", QTMU_SYNC_READ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QTMU_SYNC_TEST", QTMU_SYNC_TEST, 0, 0x101));
            myRegs.add(new XDB::RegisterInfo("QTMU_SYN_RS_SEL", QTMU_SYN_RS_SEL, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QTMU_SYN_RS_SEL_W1), static_cast<unsigned int>(QTMU_SYN_RS_SEL_W1),
                           "W", static_cast<unsigned int>(QTMU_SYN_RS_SEL_W0), static_cast<unsigned int>(QTMU_SYN_RS_SEL_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QTMU_SYN_TRG_SEL", QTMU_SYN_TRG_SEL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QTMU_TEST_REG", QTMU_TEST_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QTMU_TMREV", QTMU_TMREV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("QTMU_TRIG_0", QTMU_TRIG_0, 0, 0x3ff7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QTMU_TRIG_0_W3), static_cast<unsigned int>(QTMU_TRIG_0_W3),
                           "W", static_cast<unsigned int>(QTMU_TRIG_0_W2), static_cast<unsigned int>(QTMU_TRIG_0_W2),
                           "W", static_cast<unsigned int>(QTMU_TRIG_0_W1), static_cast<unsigned int>(QTMU_TRIG_0_W1),
                           "W", static_cast<unsigned int>(QTMU_TRIG_0_W0), static_cast<unsigned int>(QTMU_TRIG_0_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QTMU_TRIG_1", QTMU_TRIG_1, 0, 0x3ff7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QTMU_TRIG_1_W3), static_cast<unsigned int>(QTMU_TRIG_1_W3),
                           "W", static_cast<unsigned int>(QTMU_TRIG_1_W2), static_cast<unsigned int>(QTMU_TRIG_1_W2),
                           "W", static_cast<unsigned int>(QTMU_TRIG_1_W1), static_cast<unsigned int>(QTMU_TRIG_1_W1),
                           "W", static_cast<unsigned int>(QTMU_TRIG_1_W0), static_cast<unsigned int>(QTMU_TRIG_1_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QTMU_TRIG_2", QTMU_TRIG_2, 0, 0x3ff7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QTMU_TRIG_2_W3), static_cast<unsigned int>(QTMU_TRIG_2_W3),
                           "W", static_cast<unsigned int>(QTMU_TRIG_2_W2), static_cast<unsigned int>(QTMU_TRIG_2_W2),
                           "W", static_cast<unsigned int>(QTMU_TRIG_2_W1), static_cast<unsigned int>(QTMU_TRIG_2_W1),
                           "W", static_cast<unsigned int>(QTMU_TRIG_2_W0), static_cast<unsigned int>(QTMU_TRIG_2_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QTMU_TRIG_3", QTMU_TRIG_3, 0, 0x3ff7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(QTMU_TRIG_3_W3), static_cast<unsigned int>(QTMU_TRIG_3_W3),
                           "W", static_cast<unsigned int>(QTMU_TRIG_3_W2), static_cast<unsigned int>(QTMU_TRIG_3_W2),
                           "W", static_cast<unsigned int>(QTMU_TRIG_3_W1), static_cast<unsigned int>(QTMU_TRIG_3_W1),
                           "W", static_cast<unsigned int>(QTMU_TRIG_3_W0), static_cast<unsigned int>(QTMU_TRIG_3_W0), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("QTMU_WAV_MOD", QTMU_WAV_MOD, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("QTMU_WAV_PER", QTMU_WAV_PER, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QTMU_WAV_PWD", QTMU_WAV_PWD, 0, 0xffff));
            // Module Big_to_Huge_Addresses
            myRegs.add(new XDB::RegisterInfo("QTMU_BD_ACC_A", QTMU_BD_ACC_A, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("QTMU_BD_ACC_B", QTMU_BD_ACC_B, 0, 0xffff));
            // Module TmuHugeMap_0
            myRegs.add(new XDB::RegisterInfo("TUBDEEPRM_0", TUBDEEPRM_0, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("TUBDID_0", TUBDID_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TUCH0SSAVG_0", TUCH0SSAVG_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TUCH1SSAVG_0", TUCH1SSAVG_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TUMEMADDR_0", TUMEMADDR_0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TUMEMBCNT_0", TUMEMBCNT_0, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TUMEMDATA_0", TUMEMDATA_0, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TUREV_0", TUREV_0, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TUTEST_0", TUTEST_0, 0, 0xffffffff));
            // Module TmuHugeMap_2
            myRegs.add(new XDB::RegisterInfo("TUBDEEPRM_2", TUBDEEPRM_2, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("TUBDID_2", TUBDID_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TUCH0SSAVG_2", TUCH0SSAVG_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TUCH1SSAVG_2", TUCH1SSAVG_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TUMEMADDR_2", TUMEMADDR_2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TUMEMBCNT_2", TUMEMBCNT_2, 0, 0xffffff));
            myRegs.add(new XDB::RegisterInfo("TUMEMDATA_2", TUMEMDATA_2, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("TUREV_2", TUREV_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("TUTEST_2", TUTEST_2, 0, 0xffffffff));
        }
#endif // INSTALL_REGTABLE
      } // End QTMP

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        QTMP::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace BIG
  } // namespace XSeries_QTMP
} // namespace LTXC

#endif   // end of file
