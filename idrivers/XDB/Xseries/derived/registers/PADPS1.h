#if !defined(_XSeries_PADPS1_H_)
#define _XSeries_PADPS1_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace XSeries_PADPS1 {
    namespace BIG {
      namespace PADPS1 { 
     // Begin Module Big_Address
        // Definitions for Big_Address_rev0::IDENT
        constexpr  XDB::REG_ADDR_TYPE IDENT = 0x0;
        constexpr   XDB::REG_MASK_TYPE IDENT_BOARD_TYPE = 0xffff;
        constexpr   int IDENT_BOARD_TYPE_OFFSET = 0;
        // Definitions for Big_Address_rev0::IDPROM
        constexpr  XDB::REG_ADDR_TYPE IDPROM = 0x1;
        constexpr   XDB::REG_MASK_TYPE IDPROM_FPGA_REV = 0xff00;
        constexpr   int IDPROM_FPGA_REV_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE IDPROM_EE_RD_DATA = 0x80;
        constexpr   int IDPROM_EE_RD_DATA_OFFSET = 7;
        constexpr   int IDPROM_EE_RD_DATA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IDPROM_EE_WRITE_EN = 0x4;
        constexpr   int IDPROM_EE_WRITE_EN_OFFSET = 2;
        constexpr   int IDPROM_EE_WRITE_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IDPROM_EE_CLOCK = 0x2;
        constexpr   int IDPROM_EE_CLOCK_OFFSET = 1;
        constexpr   int IDPROM_EE_CLOCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IDPROM_EE_WR_DATA = 0x1;
        constexpr   int IDPROM_EE_WR_DATA_OFFSET = 0;
        constexpr   int IDPROM_EE_WR_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::BOARD_CSR
        constexpr  XDB::REG_ADDR_TYPE BOARD_CSR = 0x9;
        constexpr   XDB::REG_MASK_TYPE BOARD_CSR_BOARD_RESET = 0x8000;
        constexpr   int BOARD_CSR_BOARD_RESET_OFFSET = 15;
        constexpr   int BOARD_CSR_BOARD_RESET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_CSR_CLAMP_FLAG_SET = 0x4000;
        constexpr   int BOARD_CSR_CLAMP_FLAG_SET_OFFSET = 14;
        constexpr   XDB::REG_MASK_TYPE BOARD_CSR_CPU_TRIG_START = 0x1000;
        constexpr   int BOARD_CSR_CPU_TRIG_START_OFFSET = 12;
        constexpr   int BOARD_CSR_CPU_TRIG_START_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_CSR_ALARM_CLEAR = 0x800;
        constexpr   int BOARD_CSR_ALARM_CLEAR_OFFSET = 11;
        constexpr   int BOARD_CSR_ALARM_CLEAR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_CSR_CLR_TEMP_ERR = 0x200;
        constexpr   int BOARD_CSR_CLR_TEMP_ERR_OFFSET = 9;
        constexpr   int BOARD_CSR_CLR_TEMP_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_CSR_EXT_RESET_EN = 0x4;
        constexpr   int BOARD_CSR_EXT_RESET_EN_OFFSET = 2;
        constexpr   int BOARD_CSR_EXT_RESET_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_CSR_ALARM_EN = 0x2;
        constexpr   int BOARD_CSR_ALARM_EN_OFFSET = 1;
        constexpr   int BOARD_CSR_ALARM_EN_RESET = 0x0;
        // Definitions for Big_Address_rev0::ALARM
        constexpr  XDB::REG_ADDR_TYPE ALARM = 0xa;
        constexpr   XDB::REG_MASK_TYPE ALARM_CH8_MINUS_ERR = 0x8000;
        constexpr   int ALARM_CH8_MINUS_ERR_OFFSET = 15;
        constexpr   int ALARM_CH8_MINUS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ALARM_CH8_PLUS_ERR = 0x4000;
        constexpr   int ALARM_CH8_PLUS_ERR_OFFSET = 14;
        constexpr   int ALARM_CH8_PLUS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ALARM_CH7_MINUS_ERR = 0x2000;
        constexpr   int ALARM_CH7_MINUS_ERR_OFFSET = 13;
        constexpr   int ALARM_CH7_MINUS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ALARM_CH7_PLUS_ERR = 0x1000;
        constexpr   int ALARM_CH7_PLUS_ERR_OFFSET = 12;
        constexpr   int ALARM_CH7_PLUS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ALARM_CH6_MINUS_ERR = 0x800;
        constexpr   int ALARM_CH6_MINUS_ERR_OFFSET = 11;
        constexpr   int ALARM_CH6_MINUS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ALARM_CH6_PLUS_ERR = 0x400;
        constexpr   int ALARM_CH6_PLUS_ERR_OFFSET = 10;
        constexpr   int ALARM_CH6_PLUS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ALARM_CH5_MINUS_ERR = 0x200;
        constexpr   int ALARM_CH5_MINUS_ERR_OFFSET = 9;
        constexpr   int ALARM_CH5_MINUS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ALARM_CH5_PLUS_ERR = 0x100;
        constexpr   int ALARM_CH5_PLUS_ERR_OFFSET = 8;
        constexpr   int ALARM_CH5_PLUS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ALARM_CH4_MINUS_ERR = 0x80;
        constexpr   int ALARM_CH4_MINUS_ERR_OFFSET = 7;
        constexpr   int ALARM_CH4_MINUS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ALARM_CH4_PLUS_ERR = 0x40;
        constexpr   int ALARM_CH4_PLUS_ERR_OFFSET = 6;
        constexpr   int ALARM_CH4_PLUS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ALARM_CH3_MINUS_ERR = 0x20;
        constexpr   int ALARM_CH3_MINUS_ERR_OFFSET = 5;
        constexpr   int ALARM_CH3_MINUS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ALARM_CH3_PLUS_ERR = 0x10;
        constexpr   int ALARM_CH3_PLUS_ERR_OFFSET = 4;
        constexpr   int ALARM_CH3_PLUS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ALARM_CH2_MINUS_ERR = 0x8;
        constexpr   int ALARM_CH2_MINUS_ERR_OFFSET = 3;
        constexpr   int ALARM_CH2_MINUS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ALARM_CH2_PLUS_ERR = 0x4;
        constexpr   int ALARM_CH2_PLUS_ERR_OFFSET = 2;
        constexpr   int ALARM_CH2_PLUS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ALARM_CH1_MINUS_ERR = 0x2;
        constexpr   int ALARM_CH1_MINUS_ERR_OFFSET = 1;
        constexpr   int ALARM_CH1_MINUS_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ALARM_CH1_PLUS_ERR = 0x1;
        constexpr   int ALARM_CH1_PLUS_ERR_OFFSET = 0;
        constexpr   int ALARM_CH1_PLUS_ERR_RESET = 0x0;
        // Definitions for Big_Address_rev0::MELTDOWN
        constexpr  XDB::REG_ADDR_TYPE MELTDOWN = 0xf;
        constexpr   XDB::REG_MASK_TYPE MELTDOWN_TFLAG = 0xff;
        constexpr   int MELTDOWN_TFLAG_OFFSET = 0;
        constexpr   int MELTDOWN_TFLAG_RESET = 0x0;
        // Definitions for Big_Address_rev0::FO_RELAY
        constexpr  XDB::REG_ADDR_TYPE FO_RELAY = 0x48;
        constexpr   XDB::REG_MASK_TYPE FO_RELAY_FORCE_RLY = 0xff;
        constexpr   int FO_RELAY_FORCE_RLY_OFFSET = 0;
        constexpr   int FO_RELAY_FORCE_RLY_RESET = 0x0;
        // Definitions for Big_Address_rev0::SE_RELAY
        constexpr  XDB::REG_ADDR_TYPE SE_RELAY = 0x49;
        constexpr   XDB::REG_MASK_TYPE SE_RELAY_GS_TO_GND = 0x8000;
        constexpr   int SE_RELAY_GS_TO_GND_OFFSET = 15;
        constexpr   XDB::REG_MASK_TYPE SE_RELAY_SENSE_RLY = 0xff;
        constexpr   int SE_RELAY_SENSE_RLY_OFFSET = 0;
        constexpr   int SE_RELAY_SENSE_RLY_RESET = 0x0;
        // Definitions for Big_Address_rev0::AB_RELAY
        constexpr  XDB::REG_ADDR_TYPE AB_RELAY = 0x4a;
        constexpr   XDB::REG_MASK_TYPE AB_RELAY_CALBUS = 0x10;
        constexpr   int AB_RELAY_CALBUS_OFFSET = 4;
        constexpr   int AB_RELAY_CALBUS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AB_RELAY_AB_RLY4 = 0x8;
        constexpr   int AB_RELAY_AB_RLY4_OFFSET = 3;
        constexpr   int AB_RELAY_AB_RLY4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AB_RELAY_AB_RLY3 = 0x4;
        constexpr   int AB_RELAY_AB_RLY3_OFFSET = 2;
        constexpr   int AB_RELAY_AB_RLY3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AB_RELAY_AB_RLY2 = 0x2;
        constexpr   int AB_RELAY_AB_RLY2_OFFSET = 1;
        constexpr   int AB_RELAY_AB_RLY2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE AB_RELAY_AB_RLY1 = 0x1;
        constexpr   int AB_RELAY_AB_RLY1_OFFSET = 0;
        constexpr   int AB_RELAY_AB_RLY1_RESET = 0x0;
        // Definitions for Big_Address_rev0::CA_RELAY
        constexpr  XDB::REG_ADDR_TYPE CA_RELAY = 0x4b;
        constexpr   XDB::REG_MASK_TYPE CA_RELAY_CH = 0xff;
        constexpr   int CA_RELAY_CH_OFFSET = 0;
        constexpr   int CA_RELAY_CH_RESET = 0x0;
        // Definitions for Big_Address_rev0::DIFF_RELAY
        constexpr  XDB::REG_ADDR_TYPE DIFF_RELAY = 0x4c;
        constexpr   XDB::REG_MASK_TYPE DIFF_RELAY_CH = 0xff;
        constexpr   int DIFF_RELAY_CH_OFFSET = 0;
        constexpr   int DIFF_RELAY_CH_RESET = 0x0;
        // Definitions for Big_Address_rev0::P20V_POS_RAIL_EN
        constexpr  XDB::REG_ADDR_TYPE P20V_POS_RAIL_EN = 0x4d;
        constexpr   XDB::REG_MASK_TYPE P20V_POS_RAIL_EN_CH = 0xff;
        constexpr   int P20V_POS_RAIL_EN_CH_OFFSET = 0;
        constexpr   int P20V_POS_RAIL_EN_CH_RESET = 0x0;
        // Definitions for Big_Address_rev0::ISHARE_INTERNAL
        constexpr  XDB::REG_ADDR_TYPE ISHARE_INTERNAL = 0x50;
        constexpr   XDB::REG_MASK_TYPE ISHARE_INTERNAL_M7_S8 = 0x8000;
        constexpr   int ISHARE_INTERNAL_M7_S8_OFFSET = 15;
        constexpr   int ISHARE_INTERNAL_M7_S8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ISHARE_INTERNAL_M3_S4 = 0x2000;
        constexpr   int ISHARE_INTERNAL_M3_S4_OFFSET = 13;
        constexpr   int ISHARE_INTERNAL_M3_S4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ISHARE_INTERNAL_M5_S8 = 0x800;
        constexpr   int ISHARE_INTERNAL_M5_S8_OFFSET = 11;
        constexpr   int ISHARE_INTERNAL_M5_S8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ISHARE_INTERNAL_M5_S7 = 0x400;
        constexpr   int ISHARE_INTERNAL_M5_S7_OFFSET = 10;
        constexpr   int ISHARE_INTERNAL_M5_S7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ISHARE_INTERNAL_M5_S6 = 0x200;
        constexpr   int ISHARE_INTERNAL_M5_S6_OFFSET = 9;
        constexpr   int ISHARE_INTERNAL_M5_S6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ISHARE_INTERNAL_M1_S8 = 0x80;
        constexpr   int ISHARE_INTERNAL_M1_S8_OFFSET = 7;
        constexpr   int ISHARE_INTERNAL_M1_S8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ISHARE_INTERNAL_M1_S7 = 0x40;
        constexpr   int ISHARE_INTERNAL_M1_S7_OFFSET = 6;
        constexpr   int ISHARE_INTERNAL_M1_S7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ISHARE_INTERNAL_M1_S6 = 0x20;
        constexpr   int ISHARE_INTERNAL_M1_S6_OFFSET = 5;
        constexpr   int ISHARE_INTERNAL_M1_S6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ISHARE_INTERNAL_M1_S5 = 0x10;
        constexpr   int ISHARE_INTERNAL_M1_S5_OFFSET = 4;
        constexpr   int ISHARE_INTERNAL_M1_S5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ISHARE_INTERNAL_M1_S4 = 0x8;
        constexpr   int ISHARE_INTERNAL_M1_S4_OFFSET = 3;
        constexpr   int ISHARE_INTERNAL_M1_S4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ISHARE_INTERNAL_M1_S3 = 0x4;
        constexpr   int ISHARE_INTERNAL_M1_S3_OFFSET = 2;
        constexpr   int ISHARE_INTERNAL_M1_S3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ISHARE_INTERNAL_M1_S2 = 0x2;
        constexpr   int ISHARE_INTERNAL_M1_S2_OFFSET = 1;
        constexpr   int ISHARE_INTERNAL_M1_S2_RESET = 0x0;
        // Definitions for Big_Address_rev0::ISHARE_EXTERNAL
        constexpr  XDB::REG_ADDR_TYPE ISHARE_EXTERNAL = 0x51;
        constexpr   XDB::REG_MASK_TYPE ISHARE_EXTERNAL_MST_OUT_EN = 0xf000;
        constexpr   int ISHARE_EXTERNAL_MST_OUT_EN_OFFSET = 12;
        constexpr   int ISHARE_EXTERNAL_MST_OUT_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE ISHARE_EXTERNAL_MST_IN_EN = 0xf00;
        constexpr   int ISHARE_EXTERNAL_MST_IN_EN_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE ISHARE_EXTERNAL_M_EXT_SLV = 0xff;
        constexpr   int ISHARE_EXTERNAL_M_EXT_SLV_OFFSET = 0;
        constexpr   int ISHARE_EXTERNAL_M_EXT_SLV_RESET = 0x0;
        // Definitions for Big_Address_rev0::GATEON
        constexpr  XDB::REG_ADDR_TYPE GATEON = 0x52;
        constexpr   XDB::REG_MASK_TYPE GATEON_LED_ON = 0x8000;
        constexpr   int GATEON_LED_ON_OFFSET = 15;
        constexpr   int GATEON_LED_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATEON_CH = 0xff;
        constexpr   int GATEON_CH_OFFSET = 0;
        constexpr   int GATEON_CH_RESET = 0x0;
        // Definitions for Big_Address_rev0::GATEOFF
        constexpr  XDB::REG_ADDR_TYPE GATEOFF = 0x53;
        constexpr   XDB::REG_MASK_TYPE GATEOFF_LED_OFF = 0x8000;
        constexpr   int GATEOFF_LED_OFF_OFFSET = 15;
        constexpr   int GATEOFF_LED_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATEOFF_CH = 0xff;
        constexpr   int GATEOFF_CH_OFFSET = 0;
        constexpr   int GATEOFF_CH_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH1_CSR
        constexpr  XDB::REG_ADDR_TYPE CH1_CSR = 0x60;
        constexpr   XDB::REG_MASK_TYPE CH1_CSR_I_RANGE = 0x70;
        constexpr   int CH1_CSR_I_RANGE_OFFSET = 4;
        constexpr   int CH1_CSR_I_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_CSR_FV_RANGE = 0xc;
        constexpr   int CH1_CSR_FV_RANGE_OFFSET = 2;
        constexpr   int CH1_CSR_FV_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_CSR_FORCE_VOLTAGE = 0x2;
        constexpr   int CH1_CSR_FORCE_VOLTAGE_OFFSET = 1;
        constexpr   int CH1_CSR_FORCE_VOLTAGE_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH2_CSR
        constexpr  XDB::REG_ADDR_TYPE CH2_CSR = 0x61;
        constexpr   XDB::REG_MASK_TYPE CH2_CSR_I_RANGE = 0x70;
        constexpr   int CH2_CSR_I_RANGE_OFFSET = 4;
        constexpr   int CH2_CSR_I_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_CSR_FV_RANGE = 0xc;
        constexpr   int CH2_CSR_FV_RANGE_OFFSET = 2;
        constexpr   int CH2_CSR_FV_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_CSR_FORCE_VOLTAGE = 0x2;
        constexpr   int CH2_CSR_FORCE_VOLTAGE_OFFSET = 1;
        constexpr   int CH2_CSR_FORCE_VOLTAGE_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH3_CSR
        constexpr  XDB::REG_ADDR_TYPE CH3_CSR = 0x62;
        constexpr   XDB::REG_MASK_TYPE CH3_CSR_I_RANGE = 0x70;
        constexpr   int CH3_CSR_I_RANGE_OFFSET = 4;
        constexpr   int CH3_CSR_I_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH3_CSR_FV_RANGE = 0xc;
        constexpr   int CH3_CSR_FV_RANGE_OFFSET = 2;
        constexpr   int CH3_CSR_FV_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH3_CSR_FORCE_VOLTAGE = 0x2;
        constexpr   int CH3_CSR_FORCE_VOLTAGE_OFFSET = 1;
        constexpr   int CH3_CSR_FORCE_VOLTAGE_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH4_CSR
        constexpr  XDB::REG_ADDR_TYPE CH4_CSR = 0x63;
        constexpr   XDB::REG_MASK_TYPE CH4_CSR_I_RANGE = 0x70;
        constexpr   int CH4_CSR_I_RANGE_OFFSET = 4;
        constexpr   int CH4_CSR_I_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH4_CSR_FV_RANGE = 0xc;
        constexpr   int CH4_CSR_FV_RANGE_OFFSET = 2;
        constexpr   int CH4_CSR_FV_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH4_CSR_FORCE_VOLTAGE = 0x2;
        constexpr   int CH4_CSR_FORCE_VOLTAGE_OFFSET = 1;
        constexpr   int CH4_CSR_FORCE_VOLTAGE_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH5_CSR
        constexpr  XDB::REG_ADDR_TYPE CH5_CSR = 0x64;
        constexpr   XDB::REG_MASK_TYPE CH5_CSR_I_RANGE = 0x70;
        constexpr   int CH5_CSR_I_RANGE_OFFSET = 4;
        constexpr   int CH5_CSR_I_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH5_CSR_FV_RANGE = 0xc;
        constexpr   int CH5_CSR_FV_RANGE_OFFSET = 2;
        constexpr   int CH5_CSR_FV_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH5_CSR_FORCE_VOLTAGE = 0x2;
        constexpr   int CH5_CSR_FORCE_VOLTAGE_OFFSET = 1;
        constexpr   int CH5_CSR_FORCE_VOLTAGE_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH6_CSR
        constexpr  XDB::REG_ADDR_TYPE CH6_CSR = 0x65;
        constexpr   XDB::REG_MASK_TYPE CH6_CSR_I_RANGE = 0x70;
        constexpr   int CH6_CSR_I_RANGE_OFFSET = 4;
        constexpr   int CH6_CSR_I_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH6_CSR_FV_RANGE = 0xc;
        constexpr   int CH6_CSR_FV_RANGE_OFFSET = 2;
        constexpr   int CH6_CSR_FV_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH6_CSR_FORCE_VOLTAGE = 0x2;
        constexpr   int CH6_CSR_FORCE_VOLTAGE_OFFSET = 1;
        constexpr   int CH6_CSR_FORCE_VOLTAGE_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH7_CSR
        constexpr  XDB::REG_ADDR_TYPE CH7_CSR = 0x66;
        constexpr   XDB::REG_MASK_TYPE CH7_CSR_I_RANGE = 0x70;
        constexpr   int CH7_CSR_I_RANGE_OFFSET = 4;
        constexpr   int CH7_CSR_I_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH7_CSR_FV_RANGE = 0xc;
        constexpr   int CH7_CSR_FV_RANGE_OFFSET = 2;
        constexpr   int CH7_CSR_FV_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH7_CSR_FORCE_VOLTAGE = 0x2;
        constexpr   int CH7_CSR_FORCE_VOLTAGE_OFFSET = 1;
        constexpr   int CH7_CSR_FORCE_VOLTAGE_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH8_CSR
        constexpr  XDB::REG_ADDR_TYPE CH8_CSR = 0x67;
        constexpr   XDB::REG_MASK_TYPE CH8_CSR_I_RANGE = 0x70;
        constexpr   int CH8_CSR_I_RANGE_OFFSET = 4;
        constexpr   int CH8_CSR_I_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH8_CSR_FV_RANGE = 0xc;
        constexpr   int CH8_CSR_FV_RANGE_OFFSET = 2;
        constexpr   int CH8_CSR_FV_RANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH8_CSR_FORCE_VOLTAGE = 0x2;
        constexpr   int CH8_CSR_FORCE_VOLTAGE_OFFSET = 1;
        constexpr   int CH8_CSR_FORCE_VOLTAGE_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH1_FORCEDAC
        constexpr  XDB::REG_ADDR_TYPE CH1_FORCEDAC = 0x68;
        constexpr   XDB::REG_MASK_TYPE CH1_FORCEDAC_DATA = 0xffff;
        constexpr   int CH1_FORCEDAC_DATA_OFFSET = 0;
        constexpr   int CH1_FORCEDAC_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH2_FORCEDAC
        constexpr  XDB::REG_ADDR_TYPE CH2_FORCEDAC = 0x69;
        constexpr   XDB::REG_MASK_TYPE CH2_FORCEDAC_DATA = 0xffff;
        constexpr   int CH2_FORCEDAC_DATA_OFFSET = 0;
        constexpr   int CH2_FORCEDAC_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH3_FORCEDAC
        constexpr  XDB::REG_ADDR_TYPE CH3_FORCEDAC = 0x6a;
        constexpr   XDB::REG_MASK_TYPE CH3_FORCEDAC_DATA = 0xffff;
        constexpr   int CH3_FORCEDAC_DATA_OFFSET = 0;
        constexpr   int CH3_FORCEDAC_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH4_FORCEDAC
        constexpr  XDB::REG_ADDR_TYPE CH4_FORCEDAC = 0x6b;
        constexpr   XDB::REG_MASK_TYPE CH4_FORCEDAC_DATA = 0xffff;
        constexpr   int CH4_FORCEDAC_DATA_OFFSET = 0;
        constexpr   int CH4_FORCEDAC_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH5_FORCEDAC
        constexpr  XDB::REG_ADDR_TYPE CH5_FORCEDAC = 0x6c;
        constexpr   XDB::REG_MASK_TYPE CH5_FORCEDAC_DATA = 0xffff;
        constexpr   int CH5_FORCEDAC_DATA_OFFSET = 0;
        constexpr   int CH5_FORCEDAC_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH6_FORCEDAC
        constexpr  XDB::REG_ADDR_TYPE CH6_FORCEDAC = 0x6d;
        constexpr   XDB::REG_MASK_TYPE CH6_FORCEDAC_DATA = 0xffff;
        constexpr   int CH6_FORCEDAC_DATA_OFFSET = 0;
        constexpr   int CH6_FORCEDAC_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH7_FORCEDAC
        constexpr  XDB::REG_ADDR_TYPE CH7_FORCEDAC = 0x6e;
        constexpr   XDB::REG_MASK_TYPE CH7_FORCEDAC_DATA = 0xffff;
        constexpr   int CH7_FORCEDAC_DATA_OFFSET = 0;
        constexpr   int CH7_FORCEDAC_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH8_FORCEDAC
        constexpr  XDB::REG_ADDR_TYPE CH8_FORCEDAC = 0x6f;
        constexpr   XDB::REG_MASK_TYPE CH8_FORCEDAC_DATA = 0xffff;
        constexpr   int CH8_FORCEDAC_DATA_OFFSET = 0;
        constexpr   int CH8_FORCEDAC_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH1_COMP
        constexpr  XDB::REG_ADDR_TYPE CH1_COMP = 0x70;
        constexpr   XDB::REG_MASK_TYPE CH1_COMP_DC_TEST = 0x1000;
        constexpr   int CH1_COMP_DC_TEST_OFFSET = 12;
        constexpr   int CH1_COMP_DC_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_COMP_COMP9_ = 0x100;
        constexpr   int CH1_COMP_COMP9__OFFSET = 8;
        constexpr   int CH1_COMP_COMP9__RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_COMP_COMP_GAIN = 0xf0;
        constexpr   int CH1_COMP_COMP_GAIN_OFFSET = 4;
        constexpr   int CH1_COMP_COMP_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH1_COMP_COMP_TIME = 0xf;
        constexpr   int CH1_COMP_COMP_TIME_OFFSET = 0;
        constexpr   int CH1_COMP_COMP_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH2_COMP
        constexpr  XDB::REG_ADDR_TYPE CH2_COMP = 0x71;
        constexpr   XDB::REG_MASK_TYPE CH2_COMP_DC_TEST = 0x1000;
        constexpr   int CH2_COMP_DC_TEST_OFFSET = 12;
        constexpr   int CH2_COMP_DC_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_COMP_COMP9_ = 0x100;
        constexpr   int CH2_COMP_COMP9__OFFSET = 8;
        constexpr   int CH2_COMP_COMP9__RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_COMP_COMP_GAIN = 0xf0;
        constexpr   int CH2_COMP_COMP_GAIN_OFFSET = 4;
        constexpr   int CH2_COMP_COMP_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH2_COMP_COMP_TIME = 0xf;
        constexpr   int CH2_COMP_COMP_TIME_OFFSET = 0;
        constexpr   int CH2_COMP_COMP_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH3_COMP
        constexpr  XDB::REG_ADDR_TYPE CH3_COMP = 0x72;
        constexpr   XDB::REG_MASK_TYPE CH3_COMP_DC_TEST = 0x1000;
        constexpr   int CH3_COMP_DC_TEST_OFFSET = 12;
        constexpr   int CH3_COMP_DC_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH3_COMP_COMP9_ = 0x100;
        constexpr   int CH3_COMP_COMP9__OFFSET = 8;
        constexpr   int CH3_COMP_COMP9__RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH3_COMP_COMP_GAIN = 0xf0;
        constexpr   int CH3_COMP_COMP_GAIN_OFFSET = 4;
        constexpr   int CH3_COMP_COMP_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH3_COMP_COMP_TIME = 0xf;
        constexpr   int CH3_COMP_COMP_TIME_OFFSET = 0;
        constexpr   int CH3_COMP_COMP_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH4_COMP
        constexpr  XDB::REG_ADDR_TYPE CH4_COMP = 0x73;
        constexpr   XDB::REG_MASK_TYPE CH4_COMP_DC_TEST = 0x1000;
        constexpr   int CH4_COMP_DC_TEST_OFFSET = 12;
        constexpr   int CH4_COMP_DC_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH4_COMP_COMP9_ = 0x100;
        constexpr   int CH4_COMP_COMP9__OFFSET = 8;
        constexpr   int CH4_COMP_COMP9__RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH4_COMP_COMP_GAIN = 0xf0;
        constexpr   int CH4_COMP_COMP_GAIN_OFFSET = 4;
        constexpr   int CH4_COMP_COMP_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH4_COMP_COMP_TIME = 0xf;
        constexpr   int CH4_COMP_COMP_TIME_OFFSET = 0;
        constexpr   int CH4_COMP_COMP_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH5_COMP
        constexpr  XDB::REG_ADDR_TYPE CH5_COMP = 0x74;
        constexpr   XDB::REG_MASK_TYPE CH5_COMP_DC_TEST = 0x1000;
        constexpr   int CH5_COMP_DC_TEST_OFFSET = 12;
        constexpr   int CH5_COMP_DC_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH5_COMP_COMP9_ = 0x100;
        constexpr   int CH5_COMP_COMP9__OFFSET = 8;
        constexpr   int CH5_COMP_COMP9__RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH5_COMP_COMP_GAIN = 0xf0;
        constexpr   int CH5_COMP_COMP_GAIN_OFFSET = 4;
        constexpr   int CH5_COMP_COMP_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH5_COMP_COMP_TIME = 0xf;
        constexpr   int CH5_COMP_COMP_TIME_OFFSET = 0;
        constexpr   int CH5_COMP_COMP_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH6_COMP
        constexpr  XDB::REG_ADDR_TYPE CH6_COMP = 0x75;
        constexpr   XDB::REG_MASK_TYPE CH6_COMP_DC_TEST = 0x1000;
        constexpr   int CH6_COMP_DC_TEST_OFFSET = 12;
        constexpr   int CH6_COMP_DC_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH6_COMP_COMP9_ = 0x100;
        constexpr   int CH6_COMP_COMP9__OFFSET = 8;
        constexpr   int CH6_COMP_COMP9__RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH6_COMP_COMP_GAIN = 0xf0;
        constexpr   int CH6_COMP_COMP_GAIN_OFFSET = 4;
        constexpr   int CH6_COMP_COMP_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH6_COMP_COMP_TIME = 0xf;
        constexpr   int CH6_COMP_COMP_TIME_OFFSET = 0;
        constexpr   int CH6_COMP_COMP_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH7_COMP
        constexpr  XDB::REG_ADDR_TYPE CH7_COMP = 0x76;
        constexpr   XDB::REG_MASK_TYPE CH7_COMP_DC_TEST = 0x1000;
        constexpr   int CH7_COMP_DC_TEST_OFFSET = 12;
        constexpr   int CH7_COMP_DC_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH7_COMP_COMP9_ = 0x100;
        constexpr   int CH7_COMP_COMP9__OFFSET = 8;
        constexpr   int CH7_COMP_COMP9__RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH7_COMP_COMP_GAIN = 0xf0;
        constexpr   int CH7_COMP_COMP_GAIN_OFFSET = 4;
        constexpr   int CH7_COMP_COMP_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH7_COMP_COMP_TIME = 0xf;
        constexpr   int CH7_COMP_COMP_TIME_OFFSET = 0;
        constexpr   int CH7_COMP_COMP_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::CH8_COMP
        constexpr  XDB::REG_ADDR_TYPE CH8_COMP = 0x77;
        constexpr   XDB::REG_MASK_TYPE CH8_COMP_DC_TEST = 0x1000;
        constexpr   int CH8_COMP_DC_TEST_OFFSET = 12;
        constexpr   int CH8_COMP_DC_TEST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH8_COMP_COMP9_ = 0x100;
        constexpr   int CH8_COMP_COMP9__OFFSET = 8;
        constexpr   int CH8_COMP_COMP9__RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH8_COMP_COMP_GAIN = 0xf0;
        constexpr   int CH8_COMP_COMP_GAIN_OFFSET = 4;
        constexpr   int CH8_COMP_COMP_GAIN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CH8_COMP_COMP_TIME = 0xf;
        constexpr   int CH8_COMP_COMP_TIME_OFFSET = 0;
        constexpr   int CH8_COMP_COMP_TIME_RESET = 0x0;
        // Definitions for Big_Address_rev0::CLAMPDAC_1_4
        constexpr  XDB::REG_ADDR_TYPE CLAMPDAC_1_4 = 0x80;
        constexpr   XDB::REG_MASK_TYPE CLAMPDAC_1_4_REG_SEL = 0xf000;
        constexpr   int CLAMPDAC_1_4_REG_SEL_OFFSET = 12;
        constexpr   int CLAMPDAC_1_4_REG_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLAMPDAC_1_4_DATA = 0xfff;
        constexpr   int CLAMPDAC_1_4_DATA_OFFSET = 0;
        constexpr   int CLAMPDAC_1_4_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::CLAMPDAC_5_8
        constexpr  XDB::REG_ADDR_TYPE CLAMPDAC_5_8 = 0x81;
        constexpr   XDB::REG_MASK_TYPE CLAMPDAC_5_8_REG_SEL = 0xf000;
        constexpr   int CLAMPDAC_5_8_REG_SEL_OFFSET = 12;
        constexpr   int CLAMPDAC_5_8_REG_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLAMPDAC_5_8_DATA = 0xfff;
        constexpr   int CLAMPDAC_5_8_DATA_OFFSET = 0;
        constexpr   int CLAMPDAC_5_8_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_SRATE
        constexpr  XDB::REG_ADDR_TYPE PAR_SRATE = 0xb1;
        constexpr   XDB::REG_MASK_TYPE PAR_SRATE_SR = 0xffff;
        constexpr   int PAR_SRATE_SR_OFFSET = 0;
        constexpr   int PAR_SRATE_SR_RESET = 0x19;
        // Definitions for Big_Address_rev0::PAR_ADC_CSR
        constexpr  XDB::REG_ADDR_TYPE PAR_ADC_CSR = 0xb2;
        constexpr   XDB::REG_MASK_TYPE PAR_ADC_CSR_ADC_SM = 0x7000;
        constexpr   int PAR_ADC_CSR_ADC_SM_OFFSET = 12;
        constexpr   int PAR_ADC_CSR_ADC_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_ADC_CSR_ST_MBUSY = 0x200;
        constexpr   int PAR_ADC_CSR_ST_MBUSY_OFFSET = 9;
        constexpr   int PAR_ADC_CSR_ST_MBUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_ADC_CSR_STRT = 0x80;
        constexpr   int PAR_ADC_CSR_STRT_OFFSET = 7;
        constexpr   int PAR_ADC_CSR_STRT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_ADC_CSR_ET_WE = 0x40;
        constexpr   int PAR_ADC_CSR_ET_WE_OFFSET = 6;
        constexpr   int PAR_ADC_CSR_ET_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_ADC_CSR_ET = 0x20;
        constexpr   int PAR_ADC_CSR_ET_OFFSET = 5;
        constexpr   int PAR_ADC_CSR_ET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_ADC_CSR_WEADCCR = 0x10;
        constexpr   int PAR_ADC_CSR_WEADCCR_OFFSET = 4;
        constexpr   int PAR_ADC_CSR_WEADCCR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_ADC_CSR_ADCCR = 0xf;
        constexpr   int PAR_ADC_CSR_ADCCR_OFFSET = 0;
        constexpr   int PAR_ADC_CSR_ADCCR_RESET = 0x4;
        // Definitions for Big_Address_rev0::PAR_NUM_SAMPLES_1
        constexpr  XDB::REG_ADDR_TYPE PAR_NUM_SAMPLES_1 = 0x100;
        constexpr   XDB::REG_MASK_TYPE PAR_NUM_SAMPLES_1_SAMPLES = 0xffff;
        constexpr   int PAR_NUM_SAMPLES_1_SAMPLES_OFFSET = 0;
        constexpr   int PAR_NUM_SAMPLES_1_SAMPLES_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_NUM_SAMPLES_2
        constexpr  XDB::REG_ADDR_TYPE PAR_NUM_SAMPLES_2 = 0x101;
        constexpr   XDB::REG_MASK_TYPE PAR_NUM_SAMPLES_2_SAMPLES = 0xffff;
        constexpr   int PAR_NUM_SAMPLES_2_SAMPLES_OFFSET = 0;
        constexpr   int PAR_NUM_SAMPLES_2_SAMPLES_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_NUM_SAMPLES_3
        constexpr  XDB::REG_ADDR_TYPE PAR_NUM_SAMPLES_3 = 0x102;
        constexpr   XDB::REG_MASK_TYPE PAR_NUM_SAMPLES_3_SAMPLES = 0xffff;
        constexpr   int PAR_NUM_SAMPLES_3_SAMPLES_OFFSET = 0;
        constexpr   int PAR_NUM_SAMPLES_3_SAMPLES_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_NUM_SAMPLES_4
        constexpr  XDB::REG_ADDR_TYPE PAR_NUM_SAMPLES_4 = 0x103;
        constexpr   XDB::REG_MASK_TYPE PAR_NUM_SAMPLES_4_SAMPLES = 0xffff;
        constexpr   int PAR_NUM_SAMPLES_4_SAMPLES_OFFSET = 0;
        constexpr   int PAR_NUM_SAMPLES_4_SAMPLES_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_NUM_SAMPLES_5
        constexpr  XDB::REG_ADDR_TYPE PAR_NUM_SAMPLES_5 = 0x104;
        constexpr   XDB::REG_MASK_TYPE PAR_NUM_SAMPLES_5_SAMPLES = 0xffff;
        constexpr   int PAR_NUM_SAMPLES_5_SAMPLES_OFFSET = 0;
        constexpr   int PAR_NUM_SAMPLES_5_SAMPLES_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_NUM_SAMPLES_6
        constexpr  XDB::REG_ADDR_TYPE PAR_NUM_SAMPLES_6 = 0x105;
        constexpr   XDB::REG_MASK_TYPE PAR_NUM_SAMPLES_6_SAMPLES = 0xffff;
        constexpr   int PAR_NUM_SAMPLES_6_SAMPLES_OFFSET = 0;
        constexpr   int PAR_NUM_SAMPLES_6_SAMPLES_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_NUM_SAMPLES_7
        constexpr  XDB::REG_ADDR_TYPE PAR_NUM_SAMPLES_7 = 0x106;
        constexpr   XDB::REG_MASK_TYPE PAR_NUM_SAMPLES_7_SAMPLES = 0xffff;
        constexpr   int PAR_NUM_SAMPLES_7_SAMPLES_OFFSET = 0;
        constexpr   int PAR_NUM_SAMPLES_7_SAMPLES_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_NUM_SAMPLES_8
        constexpr  XDB::REG_ADDR_TYPE PAR_NUM_SAMPLES_8 = 0x107;
        constexpr   XDB::REG_MASK_TYPE PAR_NUM_SAMPLES_8_SAMPLES = 0xffff;
        constexpr   int PAR_NUM_SAMPLES_8_SAMPLES_OFFSET = 0;
        constexpr   int PAR_NUM_SAMPLES_8_SAMPLES_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_SKIP_1
        constexpr  XDB::REG_ADDR_TYPE PAR_SKIP_1 = 0x108;
        constexpr   XDB::REG_MASK_TYPE PAR_SKIP_1_COUNT = 0xffff;
        constexpr   int PAR_SKIP_1_COUNT_OFFSET = 0;
        constexpr   int PAR_SKIP_1_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_SKIP_2
        constexpr  XDB::REG_ADDR_TYPE PAR_SKIP_2 = 0x109;
        constexpr   XDB::REG_MASK_TYPE PAR_SKIP_2_COUNT = 0xffff;
        constexpr   int PAR_SKIP_2_COUNT_OFFSET = 0;
        constexpr   int PAR_SKIP_2_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_SKIP_3
        constexpr  XDB::REG_ADDR_TYPE PAR_SKIP_3 = 0x10a;
        constexpr   XDB::REG_MASK_TYPE PAR_SKIP_3_COUNT = 0xffff;
        constexpr   int PAR_SKIP_3_COUNT_OFFSET = 0;
        constexpr   int PAR_SKIP_3_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_SKIP_4
        constexpr  XDB::REG_ADDR_TYPE PAR_SKIP_4 = 0x10b;
        constexpr   XDB::REG_MASK_TYPE PAR_SKIP_4_COUNT = 0xffff;
        constexpr   int PAR_SKIP_4_COUNT_OFFSET = 0;
        constexpr   int PAR_SKIP_4_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_SKIP_5
        constexpr  XDB::REG_ADDR_TYPE PAR_SKIP_5 = 0x10c;
        constexpr   XDB::REG_MASK_TYPE PAR_SKIP_5_COUNT = 0xffff;
        constexpr   int PAR_SKIP_5_COUNT_OFFSET = 0;
        constexpr   int PAR_SKIP_5_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_SKIP_6
        constexpr  XDB::REG_ADDR_TYPE PAR_SKIP_6 = 0x10d;
        constexpr   XDB::REG_MASK_TYPE PAR_SKIP_6_COUNT = 0xffff;
        constexpr   int PAR_SKIP_6_COUNT_OFFSET = 0;
        constexpr   int PAR_SKIP_6_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_SKIP_7
        constexpr  XDB::REG_ADDR_TYPE PAR_SKIP_7 = 0x10e;
        constexpr   XDB::REG_MASK_TYPE PAR_SKIP_7_COUNT = 0xffff;
        constexpr   int PAR_SKIP_7_COUNT_OFFSET = 0;
        constexpr   int PAR_SKIP_7_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_SKIP_8
        constexpr  XDB::REG_ADDR_TYPE PAR_SKIP_8 = 0x10f;
        constexpr   XDB::REG_MASK_TYPE PAR_SKIP_8_COUNT = 0xffff;
        constexpr   int PAR_SKIP_8_COUNT_OFFSET = 0;
        constexpr   int PAR_SKIP_8_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_CSR_1
        constexpr  XDB::REG_ADDR_TYPE PAR_CSR_1 = 0x110;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_1_MEAS_CLR = 0x8000;
        constexpr   int PAR_CSR_1_MEAS_CLR_OFFSET = 15;
        constexpr   int PAR_CSR_1_MEAS_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_1_CAP_STATE = 0x7000;
        constexpr   int PAR_CSR_1_CAP_STATE_OFFSET = 12;
        constexpr   int PAR_CSR_1_CAP_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_1_CAP_MODE_WE = 0x800;
        constexpr   int PAR_CSR_1_CAP_MODE_WE_OFFSET = 11;
        constexpr   int PAR_CSR_1_CAP_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_1_CAP_MODE = 0x600;
        constexpr   int PAR_CSR_1_CAP_MODE_OFFSET = 9;
        constexpr   int PAR_CSR_1_CAP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_1_MRANGE_WE = 0x100;
        constexpr   int PAR_CSR_1_MRANGE_WE_OFFSET = 8;
        constexpr   int PAR_CSR_1_MRANGE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_1_MRANGE = 0xf0;
        constexpr   int PAR_CSR_1_MRANGE_OFFSET = 4;
        constexpr   int PAR_CSR_1_MRANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_1_SYNC_SEL_WE = 0x8;
        constexpr   int PAR_CSR_1_SYNC_SEL_WE_OFFSET = 3;
        constexpr   int PAR_CSR_1_SYNC_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_1_SYNC_SEL = 0x7;
        constexpr   int PAR_CSR_1_SYNC_SEL_OFFSET = 0;
        constexpr   int PAR_CSR_1_SYNC_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_CSR_2
        constexpr  XDB::REG_ADDR_TYPE PAR_CSR_2 = 0x111;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_2_MEAS_CLR = 0x8000;
        constexpr   int PAR_CSR_2_MEAS_CLR_OFFSET = 15;
        constexpr   int PAR_CSR_2_MEAS_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_2_CAP_STATE = 0x7000;
        constexpr   int PAR_CSR_2_CAP_STATE_OFFSET = 12;
        constexpr   int PAR_CSR_2_CAP_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_2_CAP_MODE_WE = 0x800;
        constexpr   int PAR_CSR_2_CAP_MODE_WE_OFFSET = 11;
        constexpr   int PAR_CSR_2_CAP_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_2_CAP_MODE = 0x600;
        constexpr   int PAR_CSR_2_CAP_MODE_OFFSET = 9;
        constexpr   int PAR_CSR_2_CAP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_2_MRANGE_WE = 0x100;
        constexpr   int PAR_CSR_2_MRANGE_WE_OFFSET = 8;
        constexpr   int PAR_CSR_2_MRANGE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_2_MRANGE = 0xf0;
        constexpr   int PAR_CSR_2_MRANGE_OFFSET = 4;
        constexpr   int PAR_CSR_2_MRANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_2_SYNC_SEL_WE = 0x8;
        constexpr   int PAR_CSR_2_SYNC_SEL_WE_OFFSET = 3;
        constexpr   int PAR_CSR_2_SYNC_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_2_SYNC_SEL = 0x7;
        constexpr   int PAR_CSR_2_SYNC_SEL_OFFSET = 0;
        constexpr   int PAR_CSR_2_SYNC_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_CSR_3
        constexpr  XDB::REG_ADDR_TYPE PAR_CSR_3 = 0x112;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_3_MEAS_CLR = 0x8000;
        constexpr   int PAR_CSR_3_MEAS_CLR_OFFSET = 15;
        constexpr   int PAR_CSR_3_MEAS_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_3_CAP_STATE = 0x7000;
        constexpr   int PAR_CSR_3_CAP_STATE_OFFSET = 12;
        constexpr   int PAR_CSR_3_CAP_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_3_CAP_MODE_WE = 0x800;
        constexpr   int PAR_CSR_3_CAP_MODE_WE_OFFSET = 11;
        constexpr   int PAR_CSR_3_CAP_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_3_CAP_MODE = 0x600;
        constexpr   int PAR_CSR_3_CAP_MODE_OFFSET = 9;
        constexpr   int PAR_CSR_3_CAP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_3_MRANGE_WE = 0x100;
        constexpr   int PAR_CSR_3_MRANGE_WE_OFFSET = 8;
        constexpr   int PAR_CSR_3_MRANGE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_3_MRANGE = 0xf0;
        constexpr   int PAR_CSR_3_MRANGE_OFFSET = 4;
        constexpr   int PAR_CSR_3_MRANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_3_SYNC_SEL_WE = 0x8;
        constexpr   int PAR_CSR_3_SYNC_SEL_WE_OFFSET = 3;
        constexpr   int PAR_CSR_3_SYNC_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_3_SYNC_SEL = 0x7;
        constexpr   int PAR_CSR_3_SYNC_SEL_OFFSET = 0;
        constexpr   int PAR_CSR_3_SYNC_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_CSR_4
        constexpr  XDB::REG_ADDR_TYPE PAR_CSR_4 = 0x113;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_4_MEAS_CLR = 0x8000;
        constexpr   int PAR_CSR_4_MEAS_CLR_OFFSET = 15;
        constexpr   int PAR_CSR_4_MEAS_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_4_CAP_STATE = 0x7000;
        constexpr   int PAR_CSR_4_CAP_STATE_OFFSET = 12;
        constexpr   int PAR_CSR_4_CAP_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_4_CAP_MODE_WE = 0x800;
        constexpr   int PAR_CSR_4_CAP_MODE_WE_OFFSET = 11;
        constexpr   int PAR_CSR_4_CAP_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_4_CAP_MODE = 0x600;
        constexpr   int PAR_CSR_4_CAP_MODE_OFFSET = 9;
        constexpr   int PAR_CSR_4_CAP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_4_MRANGE_WE = 0x100;
        constexpr   int PAR_CSR_4_MRANGE_WE_OFFSET = 8;
        constexpr   int PAR_CSR_4_MRANGE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_4_MRANGE = 0xf0;
        constexpr   int PAR_CSR_4_MRANGE_OFFSET = 4;
        constexpr   int PAR_CSR_4_MRANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_4_SYNC_SEL_WE = 0x8;
        constexpr   int PAR_CSR_4_SYNC_SEL_WE_OFFSET = 3;
        constexpr   int PAR_CSR_4_SYNC_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_4_SYNC_SEL = 0x7;
        constexpr   int PAR_CSR_4_SYNC_SEL_OFFSET = 0;
        constexpr   int PAR_CSR_4_SYNC_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_CSR_5
        constexpr  XDB::REG_ADDR_TYPE PAR_CSR_5 = 0x114;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_5_MEAS_CLR = 0x8000;
        constexpr   int PAR_CSR_5_MEAS_CLR_OFFSET = 15;
        constexpr   int PAR_CSR_5_MEAS_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_5_CAP_STATE = 0x7000;
        constexpr   int PAR_CSR_5_CAP_STATE_OFFSET = 12;
        constexpr   int PAR_CSR_5_CAP_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_5_CAP_MODE_WE = 0x800;
        constexpr   int PAR_CSR_5_CAP_MODE_WE_OFFSET = 11;
        constexpr   int PAR_CSR_5_CAP_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_5_CAP_MODE = 0x600;
        constexpr   int PAR_CSR_5_CAP_MODE_OFFSET = 9;
        constexpr   int PAR_CSR_5_CAP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_5_MRANGE_WE = 0x100;
        constexpr   int PAR_CSR_5_MRANGE_WE_OFFSET = 8;
        constexpr   int PAR_CSR_5_MRANGE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_5_MRANGE = 0xf0;
        constexpr   int PAR_CSR_5_MRANGE_OFFSET = 4;
        constexpr   int PAR_CSR_5_MRANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_5_SYNC_SEL_WE = 0x8;
        constexpr   int PAR_CSR_5_SYNC_SEL_WE_OFFSET = 3;
        constexpr   int PAR_CSR_5_SYNC_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_5_SYNC_SEL = 0x7;
        constexpr   int PAR_CSR_5_SYNC_SEL_OFFSET = 0;
        constexpr   int PAR_CSR_5_SYNC_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_CSR_6
        constexpr  XDB::REG_ADDR_TYPE PAR_CSR_6 = 0x115;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_6_MEAS_CLR = 0x8000;
        constexpr   int PAR_CSR_6_MEAS_CLR_OFFSET = 15;
        constexpr   int PAR_CSR_6_MEAS_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_6_CAP_STATE = 0x7000;
        constexpr   int PAR_CSR_6_CAP_STATE_OFFSET = 12;
        constexpr   int PAR_CSR_6_CAP_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_6_CAP_MODE_WE = 0x800;
        constexpr   int PAR_CSR_6_CAP_MODE_WE_OFFSET = 11;
        constexpr   int PAR_CSR_6_CAP_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_6_CAP_MODE = 0x600;
        constexpr   int PAR_CSR_6_CAP_MODE_OFFSET = 9;
        constexpr   int PAR_CSR_6_CAP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_6_MRANGE_WE = 0x100;
        constexpr   int PAR_CSR_6_MRANGE_WE_OFFSET = 8;
        constexpr   int PAR_CSR_6_MRANGE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_6_MRANGE = 0xf0;
        constexpr   int PAR_CSR_6_MRANGE_OFFSET = 4;
        constexpr   int PAR_CSR_6_MRANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_6_SYNC_SEL_WE = 0x8;
        constexpr   int PAR_CSR_6_SYNC_SEL_WE_OFFSET = 3;
        constexpr   int PAR_CSR_6_SYNC_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_6_SYNC_SEL = 0x7;
        constexpr   int PAR_CSR_6_SYNC_SEL_OFFSET = 0;
        constexpr   int PAR_CSR_6_SYNC_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_CSR_7
        constexpr  XDB::REG_ADDR_TYPE PAR_CSR_7 = 0x116;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_7_MEAS_CLR = 0x8000;
        constexpr   int PAR_CSR_7_MEAS_CLR_OFFSET = 15;
        constexpr   int PAR_CSR_7_MEAS_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_7_CAP_STATE = 0x7000;
        constexpr   int PAR_CSR_7_CAP_STATE_OFFSET = 12;
        constexpr   int PAR_CSR_7_CAP_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_7_CAP_MODE_WE = 0x800;
        constexpr   int PAR_CSR_7_CAP_MODE_WE_OFFSET = 11;
        constexpr   int PAR_CSR_7_CAP_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_7_CAP_MODE = 0x600;
        constexpr   int PAR_CSR_7_CAP_MODE_OFFSET = 9;
        constexpr   int PAR_CSR_7_CAP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_7_MRANGE_WE = 0x100;
        constexpr   int PAR_CSR_7_MRANGE_WE_OFFSET = 8;
        constexpr   int PAR_CSR_7_MRANGE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_7_MRANGE = 0xf0;
        constexpr   int PAR_CSR_7_MRANGE_OFFSET = 4;
        constexpr   int PAR_CSR_7_MRANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_7_SYNC_SEL_WE = 0x8;
        constexpr   int PAR_CSR_7_SYNC_SEL_WE_OFFSET = 3;
        constexpr   int PAR_CSR_7_SYNC_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_7_SYNC_SEL = 0x7;
        constexpr   int PAR_CSR_7_SYNC_SEL_OFFSET = 0;
        constexpr   int PAR_CSR_7_SYNC_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_CSR_8
        constexpr  XDB::REG_ADDR_TYPE PAR_CSR_8 = 0x117;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_8_MEAS_CLR = 0x8000;
        constexpr   int PAR_CSR_8_MEAS_CLR_OFFSET = 15;
        constexpr   int PAR_CSR_8_MEAS_CLR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_8_CAP_STATE = 0x7000;
        constexpr   int PAR_CSR_8_CAP_STATE_OFFSET = 12;
        constexpr   int PAR_CSR_8_CAP_STATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_8_CAP_MODE_WE = 0x800;
        constexpr   int PAR_CSR_8_CAP_MODE_WE_OFFSET = 11;
        constexpr   int PAR_CSR_8_CAP_MODE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_8_CAP_MODE = 0x600;
        constexpr   int PAR_CSR_8_CAP_MODE_OFFSET = 9;
        constexpr   int PAR_CSR_8_CAP_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_8_MRANGE_WE = 0x100;
        constexpr   int PAR_CSR_8_MRANGE_WE_OFFSET = 8;
        constexpr   int PAR_CSR_8_MRANGE_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_8_MRANGE = 0xf0;
        constexpr   int PAR_CSR_8_MRANGE_OFFSET = 4;
        constexpr   int PAR_CSR_8_MRANGE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_8_SYNC_SEL_WE = 0x8;
        constexpr   int PAR_CSR_8_SYNC_SEL_WE_OFFSET = 3;
        constexpr   int PAR_CSR_8_SYNC_SEL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_CSR_8_SYNC_SEL = 0x7;
        constexpr   int PAR_CSR_8_SYNC_SEL_OFFSET = 0;
        constexpr   int PAR_CSR_8_SYNC_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_SAMPLES_1
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_SAMPLES_1 = 0x118;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_SAMPLES_1_COUNT = 0xfff;
        constexpr   int PAR_FIFO_SAMPLES_1_COUNT_OFFSET = 0;
        constexpr   int PAR_FIFO_SAMPLES_1_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_SAMPLES_2
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_SAMPLES_2 = 0x119;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_SAMPLES_2_COUNT = 0xfff;
        constexpr   int PAR_FIFO_SAMPLES_2_COUNT_OFFSET = 0;
        constexpr   int PAR_FIFO_SAMPLES_2_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_SAMPLES_3
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_SAMPLES_3 = 0x11a;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_SAMPLES_3_COUNT = 0xfff;
        constexpr   int PAR_FIFO_SAMPLES_3_COUNT_OFFSET = 0;
        constexpr   int PAR_FIFO_SAMPLES_3_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_SAMPLES_4
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_SAMPLES_4 = 0x11b;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_SAMPLES_4_COUNT = 0xfff;
        constexpr   int PAR_FIFO_SAMPLES_4_COUNT_OFFSET = 0;
        constexpr   int PAR_FIFO_SAMPLES_4_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_SAMPLES_5
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_SAMPLES_5 = 0x11c;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_SAMPLES_5_COUNT = 0xfff;
        constexpr   int PAR_FIFO_SAMPLES_5_COUNT_OFFSET = 0;
        constexpr   int PAR_FIFO_SAMPLES_5_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_SAMPLES_6
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_SAMPLES_6 = 0x11d;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_SAMPLES_6_COUNT = 0xfff;
        constexpr   int PAR_FIFO_SAMPLES_6_COUNT_OFFSET = 0;
        constexpr   int PAR_FIFO_SAMPLES_6_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_SAMPLES_7
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_SAMPLES_7 = 0x11e;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_SAMPLES_7_COUNT = 0xfff;
        constexpr   int PAR_FIFO_SAMPLES_7_COUNT_OFFSET = 0;
        constexpr   int PAR_FIFO_SAMPLES_7_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_SAMPLES_8
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_SAMPLES_8 = 0x11f;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_SAMPLES_8_COUNT = 0xfff;
        constexpr   int PAR_FIFO_SAMPLES_8_COUNT_OFFSET = 0;
        constexpr   int PAR_FIFO_SAMPLES_8_COUNT_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_MTAG_1
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_MTAG_1 = 0x120;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_1_FIRST = 0x80;
        constexpr   int PAR_FIFO_MTAG_1_FIRST_OFFSET = 7;
        constexpr   int PAR_FIFO_MTAG_1_FIRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_1_SYNC = 0x40;
        constexpr   int PAR_FIFO_MTAG_1_SYNC_OFFSET = 6;
        constexpr   int PAR_FIFO_MTAG_1_SYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_1_LAST = 0x20;
        constexpr   int PAR_FIFO_MTAG_1_LAST_OFFSET = 5;
        constexpr   int PAR_FIFO_MTAG_1_LAST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_1_MRANGE = 0xf;
        constexpr   int PAR_FIFO_MTAG_1_MRANGE_OFFSET = 0;
        constexpr   int PAR_FIFO_MTAG_1_MRANGE_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_MTAG_2
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_MTAG_2 = 0x121;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_2_FIRST = 0x80;
        constexpr   int PAR_FIFO_MTAG_2_FIRST_OFFSET = 7;
        constexpr   int PAR_FIFO_MTAG_2_FIRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_2_SYNC = 0x40;
        constexpr   int PAR_FIFO_MTAG_2_SYNC_OFFSET = 6;
        constexpr   int PAR_FIFO_MTAG_2_SYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_2_LAST = 0x20;
        constexpr   int PAR_FIFO_MTAG_2_LAST_OFFSET = 5;
        constexpr   int PAR_FIFO_MTAG_2_LAST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_2_MRANGE = 0xf;
        constexpr   int PAR_FIFO_MTAG_2_MRANGE_OFFSET = 0;
        constexpr   int PAR_FIFO_MTAG_2_MRANGE_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_MTAG_3
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_MTAG_3 = 0x122;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_3_FIRST = 0x80;
        constexpr   int PAR_FIFO_MTAG_3_FIRST_OFFSET = 7;
        constexpr   int PAR_FIFO_MTAG_3_FIRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_3_SYNC = 0x40;
        constexpr   int PAR_FIFO_MTAG_3_SYNC_OFFSET = 6;
        constexpr   int PAR_FIFO_MTAG_3_SYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_3_LAST = 0x20;
        constexpr   int PAR_FIFO_MTAG_3_LAST_OFFSET = 5;
        constexpr   int PAR_FIFO_MTAG_3_LAST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_3_MRANGE = 0xf;
        constexpr   int PAR_FIFO_MTAG_3_MRANGE_OFFSET = 0;
        constexpr   int PAR_FIFO_MTAG_3_MRANGE_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_MTAG_4
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_MTAG_4 = 0x123;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_4_FIRST = 0x80;
        constexpr   int PAR_FIFO_MTAG_4_FIRST_OFFSET = 7;
        constexpr   int PAR_FIFO_MTAG_4_FIRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_4_SYNC = 0x40;
        constexpr   int PAR_FIFO_MTAG_4_SYNC_OFFSET = 6;
        constexpr   int PAR_FIFO_MTAG_4_SYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_4_LAST = 0x20;
        constexpr   int PAR_FIFO_MTAG_4_LAST_OFFSET = 5;
        constexpr   int PAR_FIFO_MTAG_4_LAST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_4_MRANGE = 0xf;
        constexpr   int PAR_FIFO_MTAG_4_MRANGE_OFFSET = 0;
        constexpr   int PAR_FIFO_MTAG_4_MRANGE_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_MTAG_5
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_MTAG_5 = 0x124;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_5_FIRST = 0x80;
        constexpr   int PAR_FIFO_MTAG_5_FIRST_OFFSET = 7;
        constexpr   int PAR_FIFO_MTAG_5_FIRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_5_SYNC = 0x40;
        constexpr   int PAR_FIFO_MTAG_5_SYNC_OFFSET = 6;
        constexpr   int PAR_FIFO_MTAG_5_SYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_5_LAST = 0x20;
        constexpr   int PAR_FIFO_MTAG_5_LAST_OFFSET = 5;
        constexpr   int PAR_FIFO_MTAG_5_LAST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_5_MRANGE = 0xf;
        constexpr   int PAR_FIFO_MTAG_5_MRANGE_OFFSET = 0;
        constexpr   int PAR_FIFO_MTAG_5_MRANGE_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_MTAG_6
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_MTAG_6 = 0x125;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_6_FIRST = 0x80;
        constexpr   int PAR_FIFO_MTAG_6_FIRST_OFFSET = 7;
        constexpr   int PAR_FIFO_MTAG_6_FIRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_6_SYNC = 0x40;
        constexpr   int PAR_FIFO_MTAG_6_SYNC_OFFSET = 6;
        constexpr   int PAR_FIFO_MTAG_6_SYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_6_LAST = 0x20;
        constexpr   int PAR_FIFO_MTAG_6_LAST_OFFSET = 5;
        constexpr   int PAR_FIFO_MTAG_6_LAST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_6_MRANGE = 0xf;
        constexpr   int PAR_FIFO_MTAG_6_MRANGE_OFFSET = 0;
        constexpr   int PAR_FIFO_MTAG_6_MRANGE_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_MTAG_7
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_MTAG_7 = 0x126;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_7_FIRST = 0x80;
        constexpr   int PAR_FIFO_MTAG_7_FIRST_OFFSET = 7;
        constexpr   int PAR_FIFO_MTAG_7_FIRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_7_SYNC = 0x40;
        constexpr   int PAR_FIFO_MTAG_7_SYNC_OFFSET = 6;
        constexpr   int PAR_FIFO_MTAG_7_SYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_7_LAST = 0x20;
        constexpr   int PAR_FIFO_MTAG_7_LAST_OFFSET = 5;
        constexpr   int PAR_FIFO_MTAG_7_LAST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_7_MRANGE = 0xf;
        constexpr   int PAR_FIFO_MTAG_7_MRANGE_OFFSET = 0;
        constexpr   int PAR_FIFO_MTAG_7_MRANGE_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_MTAG_8
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_MTAG_8 = 0x127;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_8_FIRST = 0x80;
        constexpr   int PAR_FIFO_MTAG_8_FIRST_OFFSET = 7;
        constexpr   int PAR_FIFO_MTAG_8_FIRST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_8_SYNC = 0x40;
        constexpr   int PAR_FIFO_MTAG_8_SYNC_OFFSET = 6;
        constexpr   int PAR_FIFO_MTAG_8_SYNC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_8_LAST = 0x20;
        constexpr   int PAR_FIFO_MTAG_8_LAST_OFFSET = 5;
        constexpr   int PAR_FIFO_MTAG_8_LAST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_MTAG_8_MRANGE = 0xf;
        constexpr   int PAR_FIFO_MTAG_8_MRANGE_OFFSET = 0;
        constexpr   int PAR_FIFO_MTAG_8_MRANGE_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_RESULT_1
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_RESULT_1 = 0x128;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_RESULT_1_ADC = 0xffff;
        constexpr   int PAR_FIFO_RESULT_1_ADC_OFFSET = 0;
        constexpr   int PAR_FIFO_RESULT_1_ADC_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_RESULT_2
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_RESULT_2 = 0x129;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_RESULT_2_ADC = 0xffff;
        constexpr   int PAR_FIFO_RESULT_2_ADC_OFFSET = 0;
        constexpr   int PAR_FIFO_RESULT_2_ADC_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_RESULT_3
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_RESULT_3 = 0x12a;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_RESULT_3_ADC = 0xffff;
        constexpr   int PAR_FIFO_RESULT_3_ADC_OFFSET = 0;
        constexpr   int PAR_FIFO_RESULT_3_ADC_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_RESULT_4
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_RESULT_4 = 0x12b;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_RESULT_4_ADC = 0xffff;
        constexpr   int PAR_FIFO_RESULT_4_ADC_OFFSET = 0;
        constexpr   int PAR_FIFO_RESULT_4_ADC_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_RESULT_5
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_RESULT_5 = 0x12c;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_RESULT_5_ADC = 0xffff;
        constexpr   int PAR_FIFO_RESULT_5_ADC_OFFSET = 0;
        constexpr   int PAR_FIFO_RESULT_5_ADC_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_RESULT_6
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_RESULT_6 = 0x12d;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_RESULT_6_ADC = 0xffff;
        constexpr   int PAR_FIFO_RESULT_6_ADC_OFFSET = 0;
        constexpr   int PAR_FIFO_RESULT_6_ADC_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_RESULT_7
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_RESULT_7 = 0x12e;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_RESULT_7_ADC = 0xffff;
        constexpr   int PAR_FIFO_RESULT_7_ADC_OFFSET = 0;
        constexpr   int PAR_FIFO_RESULT_7_ADC_RESET = 0x0;
        // Definitions for Big_Address_rev0::PAR_FIFO_RESULT_8
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_RESULT_8 = 0x12f;
        constexpr   XDB::REG_MASK_TYPE PAR_FIFO_RESULT_8_ADC = 0xffff;
        constexpr   int PAR_FIFO_RESULT_8_ADC_OFFSET = 0;
        constexpr   int PAR_FIFO_RESULT_8_ADC_RESET = 0x0;
        // End Module Big_Address
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("PADPS1");
            // Module Big_Address
            myRegs.add(new XDB::RegisterInfo("AB_RELAY", AB_RELAY, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("ALARM", ALARM, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BOARD_CSR", BOARD_CSR, 0, 0x1a06));
            myRegs.add(new XDB::RegisterInfo("CA_RELAY", CA_RELAY, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("CH1_COMP", CH1_COMP, 0, 0x11ff));
            myRegs.add(new XDB::RegisterInfo("CH1_CSR", CH1_CSR, 0, 0x7e));
            myRegs.add(new XDB::RegisterInfo("CH1_FORCEDAC", CH1_FORCEDAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH2_COMP", CH2_COMP, 0, 0x11ff));
            myRegs.add(new XDB::RegisterInfo("CH2_CSR", CH2_CSR, 0, 0x7e));
            myRegs.add(new XDB::RegisterInfo("CH2_FORCEDAC", CH2_FORCEDAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH3_COMP", CH3_COMP, 0, 0x11ff));
            myRegs.add(new XDB::RegisterInfo("CH3_CSR", CH3_CSR, 0, 0x7e));
            myRegs.add(new XDB::RegisterInfo("CH3_FORCEDAC", CH3_FORCEDAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH4_COMP", CH4_COMP, 0, 0x11ff));
            myRegs.add(new XDB::RegisterInfo("CH4_CSR", CH4_CSR, 0, 0x7e));
            myRegs.add(new XDB::RegisterInfo("CH4_FORCEDAC", CH4_FORCEDAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH5_COMP", CH5_COMP, 0, 0x11ff));
            myRegs.add(new XDB::RegisterInfo("CH5_CSR", CH5_CSR, 0, 0x7e));
            myRegs.add(new XDB::RegisterInfo("CH5_FORCEDAC", CH5_FORCEDAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH6_COMP", CH6_COMP, 0, 0x11ff));
            myRegs.add(new XDB::RegisterInfo("CH6_CSR", CH6_CSR, 0, 0x7e));
            myRegs.add(new XDB::RegisterInfo("CH6_FORCEDAC", CH6_FORCEDAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH7_COMP", CH7_COMP, 0, 0x11ff));
            myRegs.add(new XDB::RegisterInfo("CH7_CSR", CH7_CSR, 0, 0x7e));
            myRegs.add(new XDB::RegisterInfo("CH7_FORCEDAC", CH7_FORCEDAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CH8_COMP", CH8_COMP, 0, 0x11ff));
            myRegs.add(new XDB::RegisterInfo("CH8_CSR", CH8_CSR, 0, 0x7e));
            myRegs.add(new XDB::RegisterInfo("CH8_FORCEDAC", CH8_FORCEDAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CLAMPDAC_1_4", CLAMPDAC_1_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("CLAMPDAC_5_8", CLAMPDAC_5_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DIFF_RELAY", DIFF_RELAY, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("FO_RELAY", FO_RELAY, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("GATEOFF", GATEOFF, 0, 0x80ff));
            myRegs.add(new XDB::RegisterInfo("GATEON", GATEON, 0, 0x80ff));
            myRegs.add(new XDB::RegisterInfo("IDENT", IDENT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IDPROM", IDPROM, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("ISHARE_EXTERNAL", ISHARE_EXTERNAL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("ISHARE_INTERNAL", ISHARE_INTERNAL, 0, 0xaefe));
            myRegs.add(new XDB::RegisterInfo("MELTDOWN", MELTDOWN, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("P20V_POS_RAIL_EN", P20V_POS_RAIL_EN, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("PAR_ADC_CSR", PAR_ADC_CSR, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(PAR_ADC_CSR_ET_WE), static_cast<unsigned int>(PAR_ADC_CSR_ET_WE),
                           "W", static_cast<unsigned int>(PAR_ADC_CSR_WEADCCR), static_cast<unsigned int>(PAR_ADC_CSR_WEADCCR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PAR_CSR_1", PAR_CSR_1, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PAR_CSR_1_CAP_MODE_WE), static_cast<unsigned int>(PAR_CSR_1_CAP_MODE),
                           "WE", static_cast<unsigned int>(PAR_CSR_1_MRANGE_WE), static_cast<unsigned int>(PAR_CSR_1_MRANGE),
                           "WE", static_cast<unsigned int>(PAR_CSR_1_SYNC_SEL_WE), static_cast<unsigned int>(PAR_CSR_1_SYNC_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PAR_CSR_2", PAR_CSR_2, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PAR_CSR_2_CAP_MODE_WE), static_cast<unsigned int>(PAR_CSR_2_CAP_MODE),
                           "WE", static_cast<unsigned int>(PAR_CSR_2_MRANGE_WE), static_cast<unsigned int>(PAR_CSR_2_MRANGE),
                           "WE", static_cast<unsigned int>(PAR_CSR_2_SYNC_SEL_WE), static_cast<unsigned int>(PAR_CSR_2_SYNC_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PAR_CSR_3", PAR_CSR_3, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PAR_CSR_3_CAP_MODE_WE), static_cast<unsigned int>(PAR_CSR_3_CAP_MODE),
                           "WE", static_cast<unsigned int>(PAR_CSR_3_MRANGE_WE), static_cast<unsigned int>(PAR_CSR_3_MRANGE),
                           "WE", static_cast<unsigned int>(PAR_CSR_3_SYNC_SEL_WE), static_cast<unsigned int>(PAR_CSR_3_SYNC_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PAR_CSR_4", PAR_CSR_4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PAR_CSR_4_CAP_MODE_WE), static_cast<unsigned int>(PAR_CSR_4_CAP_MODE),
                           "WE", static_cast<unsigned int>(PAR_CSR_4_MRANGE_WE), static_cast<unsigned int>(PAR_CSR_4_MRANGE),
                           "WE", static_cast<unsigned int>(PAR_CSR_4_SYNC_SEL_WE), static_cast<unsigned int>(PAR_CSR_4_SYNC_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PAR_CSR_5", PAR_CSR_5, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PAR_CSR_5_CAP_MODE_WE), static_cast<unsigned int>(PAR_CSR_5_CAP_MODE),
                           "WE", static_cast<unsigned int>(PAR_CSR_5_MRANGE_WE), static_cast<unsigned int>(PAR_CSR_5_MRANGE),
                           "WE", static_cast<unsigned int>(PAR_CSR_5_SYNC_SEL_WE), static_cast<unsigned int>(PAR_CSR_5_SYNC_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PAR_CSR_6", PAR_CSR_6, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PAR_CSR_6_CAP_MODE_WE), static_cast<unsigned int>(PAR_CSR_6_CAP_MODE),
                           "WE", static_cast<unsigned int>(PAR_CSR_6_MRANGE_WE), static_cast<unsigned int>(PAR_CSR_6_MRANGE),
                           "WE", static_cast<unsigned int>(PAR_CSR_6_SYNC_SEL_WE), static_cast<unsigned int>(PAR_CSR_6_SYNC_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PAR_CSR_7", PAR_CSR_7, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PAR_CSR_7_CAP_MODE_WE), static_cast<unsigned int>(PAR_CSR_7_CAP_MODE),
                           "WE", static_cast<unsigned int>(PAR_CSR_7_MRANGE_WE), static_cast<unsigned int>(PAR_CSR_7_MRANGE),
                           "WE", static_cast<unsigned int>(PAR_CSR_7_SYNC_SEL_WE), static_cast<unsigned int>(PAR_CSR_7_SYNC_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PAR_CSR_8", PAR_CSR_8, 0, 0xffff),
                       new XDB::RWBitControl(
                           "WE", static_cast<unsigned int>(PAR_CSR_8_CAP_MODE_WE), static_cast<unsigned int>(PAR_CSR_8_CAP_MODE),
                           "WE", static_cast<unsigned int>(PAR_CSR_8_MRANGE_WE), static_cast<unsigned int>(PAR_CSR_8_MRANGE),
                           "WE", static_cast<unsigned int>(PAR_CSR_8_SYNC_SEL_WE), static_cast<unsigned int>(PAR_CSR_8_SYNC_SEL), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_MTAG_1", PAR_FIFO_MTAG_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_MTAG_2", PAR_FIFO_MTAG_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_MTAG_3", PAR_FIFO_MTAG_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_MTAG_4", PAR_FIFO_MTAG_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_MTAG_5", PAR_FIFO_MTAG_5, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_MTAG_6", PAR_FIFO_MTAG_6, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_MTAG_7", PAR_FIFO_MTAG_7, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_MTAG_8", PAR_FIFO_MTAG_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_RESULT_1", PAR_FIFO_RESULT_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_RESULT_2", PAR_FIFO_RESULT_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_RESULT_3", PAR_FIFO_RESULT_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_RESULT_4", PAR_FIFO_RESULT_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_RESULT_5", PAR_FIFO_RESULT_5, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_RESULT_6", PAR_FIFO_RESULT_6, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_RESULT_7", PAR_FIFO_RESULT_7, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_RESULT_8", PAR_FIFO_RESULT_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_SAMPLES_1", PAR_FIFO_SAMPLES_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_SAMPLES_2", PAR_FIFO_SAMPLES_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_SAMPLES_3", PAR_FIFO_SAMPLES_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_SAMPLES_4", PAR_FIFO_SAMPLES_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_SAMPLES_5", PAR_FIFO_SAMPLES_5, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_SAMPLES_6", PAR_FIFO_SAMPLES_6, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_SAMPLES_7", PAR_FIFO_SAMPLES_7, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_FIFO_SAMPLES_8", PAR_FIFO_SAMPLES_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("PAR_NUM_SAMPLES_1", PAR_NUM_SAMPLES_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PAR_NUM_SAMPLES_2", PAR_NUM_SAMPLES_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PAR_NUM_SAMPLES_3", PAR_NUM_SAMPLES_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PAR_NUM_SAMPLES_4", PAR_NUM_SAMPLES_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PAR_NUM_SAMPLES_5", PAR_NUM_SAMPLES_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PAR_NUM_SAMPLES_6", PAR_NUM_SAMPLES_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PAR_NUM_SAMPLES_7", PAR_NUM_SAMPLES_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PAR_NUM_SAMPLES_8", PAR_NUM_SAMPLES_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PAR_SKIP_1", PAR_SKIP_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PAR_SKIP_2", PAR_SKIP_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PAR_SKIP_3", PAR_SKIP_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PAR_SKIP_4", PAR_SKIP_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PAR_SKIP_5", PAR_SKIP_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PAR_SKIP_6", PAR_SKIP_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PAR_SKIP_7", PAR_SKIP_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PAR_SKIP_8", PAR_SKIP_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("PAR_SRATE", PAR_SRATE, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SE_RELAY", SE_RELAY, 0, 0x80ff));
        }
#endif // INSTALL_REGTABLE
      } // End PADPS1

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        PADPS1::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace BIG
  } // namespace XSeries_PADPS1
} // namespace LTXC

#endif   // end of file
