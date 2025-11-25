#if !defined(_XSeries_HVVI_H_)
#define _XSeries_HVVI_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace XSeries_HVVI {
    namespace BIG {
      namespace HVVI { 
     // Begin Module Big_Address
        // Definitions for Big_Address_rev0::BOARD_ID
        constexpr  XDB::REG_ADDR_TYPE BOARD_ID = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_ID_BOARD_MANUFACTURER = 0x4000;
        constexpr   int BOARD_ID_BOARD_MANUFACTURER_OFFSET = 14;
        constexpr   int BOARD_ID_BOARD_MANUFACTURER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_ID_BOARD_ID = 0x3fff;
        constexpr   int BOARD_ID_BOARD_ID_OFFSET = 0;
        constexpr   int BOARD_ID_BOARD_ID_RESET = 0x61d;
        // Definitions for Big_Address_rev0::EEPROM
        constexpr  XDB::REG_ADDR_TYPE EEPROM = 0x1;
        constexpr   XDB::REG_MASK_TYPE EEPROM_FPGA_REVISION = 0xff00;
        constexpr   int EEPROM_FPGA_REVISION_OFFSET = 8;
        constexpr   int EEPROM_FPGA_REVISION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EEPROM_EE_READ_DATA = 0x80;
        constexpr   int EEPROM_EE_READ_DATA_OFFSET = 7;
        constexpr   int EEPROM_EE_READ_DATA_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE EEPROM_EE_WRITE_ENABLE = 0x4;
        constexpr   int EEPROM_EE_WRITE_ENABLE_OFFSET = 2;
        constexpr   int EEPROM_EE_WRITE_ENABLE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EEPROM_EE_CLOCK = 0x2;
        constexpr   int EEPROM_EE_CLOCK_OFFSET = 1;
        constexpr   int EEPROM_EE_CLOCK_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE EEPROM_EE_WRITE_DATA = 0x1;
        constexpr   int EEPROM_EE_WRITE_DATA_OFFSET = 0;
        constexpr   int EEPROM_EE_WRITE_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::BCNT_L
        constexpr  XDB::REG_ADDR_TYPE BCNT_L = 0x5;
        constexpr   XDB::REG_MASK_TYPE BCNT_L_BCNT_L = 0xffff;
        constexpr   int BCNT_L_BCNT_L_OFFSET = 0;
        constexpr   int BCNT_L_BCNT_L_RESET = 0x0;
        // Definitions for Big_Address_rev0::BI_FPGA_REV
        constexpr  XDB::REG_ADDR_TYPE BI_FPGA_REV = 0x7;
        constexpr   XDB::REG_MASK_TYPE BI_FPGA_REV_MA = 0xff00;
        constexpr   int BI_FPGA_REV_MA_OFFSET = 8;
        constexpr   XDB::REG_MASK_TYPE BI_FPGA_REV_MI = 0xff;
        constexpr   int BI_FPGA_REV_MI_OFFSET = 0;
        // Definitions for Big_Address_rev0::STEP_BUS_CS
        constexpr  XDB::REG_ADDR_TYPE STEP_BUS_CS = 0x8;
        constexpr   XDB::REG_MASK_TYPE STEP_BUS_CS_ST_EN = 0x10;
        constexpr   int STEP_BUS_CS_ST_EN_OFFSET = 4;
        constexpr   int STEP_BUS_CS_ST_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STEP_BUS_CS_TS_SM = 0x8;
        constexpr   int STEP_BUS_CS_TS_SM_OFFSET = 3;
        constexpr   int STEP_BUS_CS_TS_SM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STEP_BUS_CS_TL2 = 0x4;
        constexpr   int STEP_BUS_CS_TL2_OFFSET = 2;
        constexpr   int STEP_BUS_CS_TL2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STEP_BUS_CS_TL1 = 0x2;
        constexpr   int STEP_BUS_CS_TL1_OFFSET = 1;
        constexpr   int STEP_BUS_CS_TL1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE STEP_BUS_CS_TL0 = 0x1;
        constexpr   int STEP_BUS_CS_TL0_OFFSET = 0;
        constexpr   int STEP_BUS_CS_TL0_RESET = 0x0;
        // Definitions for Big_Address_rev0::BOARD_CS
        constexpr  XDB::REG_ADDR_TYPE BOARD_CS = 0x9;
        constexpr   XDB::REG_MASK_TYPE BOARD_CS_BR = 0x8000;
        constexpr   int BOARD_CS_BR_OFFSET = 15;
        constexpr   int BOARD_CS_BR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_CS_C_DAC = 0x4000;
        constexpr   int BOARD_CS_C_DAC_OFFSET = 14;
        constexpr   int BOARD_CS_C_DAC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_CS_C_CL = 0x2000;
        constexpr   int BOARD_CS_C_CL_OFFSET = 13;
        constexpr   int BOARD_CS_C_CL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_CS_FF_RST = 0x1000;
        constexpr   int BOARD_CS_FF_RST_OFFSET = 12;
        constexpr   int BOARD_CS_FF_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_CS_C_ALRMC = 0x800;
        constexpr   int BOARD_CS_C_ALRMC_OFFSET = 11;
        constexpr   int BOARD_CS_C_ALRMC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_CS_TC_MM = 0x400;
        constexpr   int BOARD_CS_TC_MM_OFFSET = 10;
        constexpr   int BOARD_CS_TC_MM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_CS_CPU_TRIGGER_START = 0x200;
        constexpr   int BOARD_CS_CPU_TRIGGER_START_OFFSET = 9;
        constexpr   int BOARD_CS_CPU_TRIGGER_START_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_CS_D_FF = 0x100;
        constexpr   int BOARD_CS_D_FF_OFFSET = 8;
        constexpr   int BOARD_CS_D_FF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_CS_C_E = 0x80;
        constexpr   int BOARD_CS_C_E_OFFSET = 7;
        constexpr   int BOARD_CS_C_E_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_CS_ADC_DIS = 0x40;
        constexpr   int BOARD_CS_ADC_DIS_OFFSET = 6;
        constexpr   int BOARD_CS_ADC_DIS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_CS_TP = 0x10;
        constexpr   int BOARD_CS_TP_OFFSET = 4;
        constexpr   int BOARD_CS_TP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_CS_DUT_SITE_ON = 0x8;
        constexpr   int BOARD_CS_DUT_SITE_ON_OFFSET = 3;
        constexpr   int BOARD_CS_DUT_SITE_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_CS_E_RST_EN = 0x4;
        constexpr   int BOARD_CS_E_RST_EN_OFFSET = 2;
        constexpr   int BOARD_CS_E_RST_EN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_CS_A_E = 0x2;
        constexpr   int BOARD_CS_A_E_OFFSET = 1;
        constexpr   int BOARD_CS_A_E_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BOARD_CS_GR_EN = 0x1;
        constexpr   int BOARD_CS_GR_EN_OFFSET = 0;
        constexpr   int BOARD_CS_GR_EN_RESET = 0x0;
        // Definitions for Big_Address_rev0::CLAMP_ALARM_BITS
        constexpr  XDB::REG_ADDR_TYPE CLAMP_ALARM_BITS = 0xa;
        constexpr   XDB::REG_MASK_TYPE CLAMP_ALARM_BITS_CH8M = 0x8000;
        constexpr   int CLAMP_ALARM_BITS_CH8M_OFFSET = 15;
        constexpr   int CLAMP_ALARM_BITS_CH8M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLAMP_ALARM_BITS_CH8P = 0x4000;
        constexpr   int CLAMP_ALARM_BITS_CH8P_OFFSET = 14;
        constexpr   int CLAMP_ALARM_BITS_CH8P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLAMP_ALARM_BITS_CH7M = 0x2000;
        constexpr   int CLAMP_ALARM_BITS_CH7M_OFFSET = 13;
        constexpr   int CLAMP_ALARM_BITS_CH7M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLAMP_ALARM_BITS_CH7P = 0x1000;
        constexpr   int CLAMP_ALARM_BITS_CH7P_OFFSET = 12;
        constexpr   int CLAMP_ALARM_BITS_CH7P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLAMP_ALARM_BITS_CH6M = 0x800;
        constexpr   int CLAMP_ALARM_BITS_CH6M_OFFSET = 11;
        constexpr   int CLAMP_ALARM_BITS_CH6M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLAMP_ALARM_BITS_CH6P = 0x400;
        constexpr   int CLAMP_ALARM_BITS_CH6P_OFFSET = 10;
        constexpr   int CLAMP_ALARM_BITS_CH6P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLAMP_ALARM_BITS_CH5M = 0x200;
        constexpr   int CLAMP_ALARM_BITS_CH5M_OFFSET = 9;
        constexpr   int CLAMP_ALARM_BITS_CH5M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLAMP_ALARM_BITS_CH5P = 0x100;
        constexpr   int CLAMP_ALARM_BITS_CH5P_OFFSET = 8;
        constexpr   int CLAMP_ALARM_BITS_CH5P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLAMP_ALARM_BITS_CH4M = 0x80;
        constexpr   int CLAMP_ALARM_BITS_CH4M_OFFSET = 7;
        constexpr   int CLAMP_ALARM_BITS_CH4M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLAMP_ALARM_BITS_CH4P = 0x40;
        constexpr   int CLAMP_ALARM_BITS_CH4P_OFFSET = 6;
        constexpr   int CLAMP_ALARM_BITS_CH4P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLAMP_ALARM_BITS_CH3M = 0x20;
        constexpr   int CLAMP_ALARM_BITS_CH3M_OFFSET = 5;
        constexpr   int CLAMP_ALARM_BITS_CH3M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLAMP_ALARM_BITS_CH3P = 0x10;
        constexpr   int CLAMP_ALARM_BITS_CH3P_OFFSET = 4;
        constexpr   int CLAMP_ALARM_BITS_CH3P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLAMP_ALARM_BITS_CH2M = 0x8;
        constexpr   int CLAMP_ALARM_BITS_CH2M_OFFSET = 3;
        constexpr   int CLAMP_ALARM_BITS_CH2M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLAMP_ALARM_BITS_CH2P = 0x4;
        constexpr   int CLAMP_ALARM_BITS_CH2P_OFFSET = 2;
        constexpr   int CLAMP_ALARM_BITS_CH2P_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLAMP_ALARM_BITS_CH1M = 0x2;
        constexpr   int CLAMP_ALARM_BITS_CH1M_OFFSET = 1;
        constexpr   int CLAMP_ALARM_BITS_CH1M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLAMP_ALARM_BITS_CH1P = 0x1;
        constexpr   int CLAMP_ALARM_BITS_CH1P_OFFSET = 0;
        constexpr   int CLAMP_ALARM_BITS_CH1P_RESET = 0x0;
        // Definitions for Big_Address_rev0::DELAY_VALUE
        constexpr  XDB::REG_ADDR_TYPE DELAY_VALUE = 0xb;
        constexpr   XDB::REG_MASK_TYPE DELAY_VALUE_DELAY = 0xffff;
        constexpr   int DELAY_VALUE_DELAY_OFFSET = 0;
        constexpr   int DELAY_VALUE_DELAY_RESET = 0x0;
        // Definitions for Big_Address_rev0::AVERAGE_NUMBER
        constexpr  XDB::REG_ADDR_TYPE AVERAGE_NUMBER = 0xc;
        constexpr   XDB::REG_MASK_TYPE AVERAGE_NUMBER_AVG = 0xffff;
        constexpr   int AVERAGE_NUMBER_AVG_OFFSET = 0;
        constexpr   int AVERAGE_NUMBER_AVG_RESET = 0x0;
        // Definitions for Big_Address_rev0::SAMPLE_COUNT
        constexpr  XDB::REG_ADDR_TYPE SAMPLE_COUNT = 0xd;
        constexpr   XDB::REG_MASK_TYPE SAMPLE_COUNT_SC = 0xffff;
        constexpr   int SAMPLE_COUNT_SC_OFFSET = 0;
        constexpr   int SAMPLE_COUNT_SC_RESET = 0x0;
        // Definitions for Big_Address_rev0::DATA_ACQUISITION_I
        constexpr  XDB::REG_ADDR_TYPE DATA_ACQUISITION_I = 0xe;
        constexpr   XDB::REG_MASK_TYPE DATA_ACQUISITION_I_GS = 0xc000;
        constexpr   int DATA_ACQUISITION_I_GS_OFFSET = 14;
        constexpr   int DATA_ACQUISITION_I_GS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DATA_ACQUISITION_I_PMUX = 0x1f00;
        constexpr   int DATA_ACQUISITION_I_PMUX_OFFSET = 8;
        constexpr   int DATA_ACQUISITION_I_PMUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DATA_ACQUISITION_I_NMUX = 0x1f;
        constexpr   int DATA_ACQUISITION_I_NMUX_OFFSET = 0;
        constexpr   int DATA_ACQUISITION_I_NMUX_RESET = 0x0;
        // Definitions for Big_Address_rev0::DATA_ACQUISITION_II
        constexpr  XDB::REG_ADDR_TYPE DATA_ACQUISITION_II = 0xf;
        constexpr   XDB::REG_MASK_TYPE DATA_ACQUISITION_II_NDIFF = 0xf00;
        constexpr   int DATA_ACQUISITION_II_NDIFF_OFFSET = 8;
        constexpr   int DATA_ACQUISITION_II_NDIFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE DATA_ACQUISITION_II_PDIFF = 0x7;
        constexpr   int DATA_ACQUISITION_II_PDIFF_OFFSET = 0;
        constexpr   int DATA_ACQUISITION_II_PDIFF_RESET = 0x0;
        // Definitions for Big_Address_rev0::FORCE_MODE_CH_1
        constexpr  XDB::REG_ADDR_TYPE FORCE_MODE_CH_1 = 0x10;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_1_AMC = 0x8000;
        constexpr   int FORCE_MODE_CH_1_AMC_OFFSET = 15;
        constexpr   int FORCE_MODE_CH_1_AMC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_1_IR = 0x700;
        constexpr   int FORCE_MODE_CH_1_IR_OFFSET = 8;
        constexpr   int FORCE_MODE_CH_1_IR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_1_FM = 0xf;
        constexpr   int FORCE_MODE_CH_1_FM_OFFSET = 0;
        constexpr   int FORCE_MODE_CH_1_FM_RESET = 0x0;
        // Definitions for Big_Address_rev0::FORCE_MODE_CH_2
        constexpr  XDB::REG_ADDR_TYPE FORCE_MODE_CH_2 = 0x11;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_2_AMC = 0x8000;
        constexpr   int FORCE_MODE_CH_2_AMC_OFFSET = 15;
        constexpr   int FORCE_MODE_CH_2_AMC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_2_IR = 0x700;
        constexpr   int FORCE_MODE_CH_2_IR_OFFSET = 8;
        constexpr   int FORCE_MODE_CH_2_IR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_2_FM = 0xf;
        constexpr   int FORCE_MODE_CH_2_FM_OFFSET = 0;
        constexpr   int FORCE_MODE_CH_2_FM_RESET = 0x0;
        // Definitions for Big_Address_rev0::FORCE_MODE_CH_3
        constexpr  XDB::REG_ADDR_TYPE FORCE_MODE_CH_3 = 0x12;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_3_AMC = 0x8000;
        constexpr   int FORCE_MODE_CH_3_AMC_OFFSET = 15;
        constexpr   int FORCE_MODE_CH_3_AMC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_3_IR = 0x700;
        constexpr   int FORCE_MODE_CH_3_IR_OFFSET = 8;
        constexpr   int FORCE_MODE_CH_3_IR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_3_FM = 0xf;
        constexpr   int FORCE_MODE_CH_3_FM_OFFSET = 0;
        constexpr   int FORCE_MODE_CH_3_FM_RESET = 0x0;
        // Definitions for Big_Address_rev0::FORCE_MODE_CH_4
        constexpr  XDB::REG_ADDR_TYPE FORCE_MODE_CH_4 = 0x13;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_4_AMC = 0x8000;
        constexpr   int FORCE_MODE_CH_4_AMC_OFFSET = 15;
        constexpr   int FORCE_MODE_CH_4_AMC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_4_IR = 0x700;
        constexpr   int FORCE_MODE_CH_4_IR_OFFSET = 8;
        constexpr   int FORCE_MODE_CH_4_IR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_4_FM = 0xf;
        constexpr   int FORCE_MODE_CH_4_FM_OFFSET = 0;
        constexpr   int FORCE_MODE_CH_4_FM_RESET = 0x0;
        // Definitions for Big_Address_rev0::FORCE_MODE_CH_5
        constexpr  XDB::REG_ADDR_TYPE FORCE_MODE_CH_5 = 0x14;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_5_AMC = 0x8000;
        constexpr   int FORCE_MODE_CH_5_AMC_OFFSET = 15;
        constexpr   int FORCE_MODE_CH_5_AMC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_5_IR = 0x700;
        constexpr   int FORCE_MODE_CH_5_IR_OFFSET = 8;
        constexpr   int FORCE_MODE_CH_5_IR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_5_FM = 0xf;
        constexpr   int FORCE_MODE_CH_5_FM_OFFSET = 0;
        constexpr   int FORCE_MODE_CH_5_FM_RESET = 0x0;
        // Definitions for Big_Address_rev0::FORCE_MODE_CH_6
        constexpr  XDB::REG_ADDR_TYPE FORCE_MODE_CH_6 = 0x15;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_6_AMC = 0x8000;
        constexpr   int FORCE_MODE_CH_6_AMC_OFFSET = 15;
        constexpr   int FORCE_MODE_CH_6_AMC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_6_IR = 0x700;
        constexpr   int FORCE_MODE_CH_6_IR_OFFSET = 8;
        constexpr   int FORCE_MODE_CH_6_IR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_6_FM = 0xf;
        constexpr   int FORCE_MODE_CH_6_FM_OFFSET = 0;
        constexpr   int FORCE_MODE_CH_6_FM_RESET = 0x0;
        // Definitions for Big_Address_rev0::FORCE_MODE_CH_7
        constexpr  XDB::REG_ADDR_TYPE FORCE_MODE_CH_7 = 0x16;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_7_AMC = 0x8000;
        constexpr   int FORCE_MODE_CH_7_AMC_OFFSET = 15;
        constexpr   int FORCE_MODE_CH_7_AMC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_7_IR = 0x700;
        constexpr   int FORCE_MODE_CH_7_IR_OFFSET = 8;
        constexpr   int FORCE_MODE_CH_7_IR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_7_FM = 0xf;
        constexpr   int FORCE_MODE_CH_7_FM_OFFSET = 0;
        constexpr   int FORCE_MODE_CH_7_FM_RESET = 0x0;
        // Definitions for Big_Address_rev0::FORCE_MODE_CH_8
        constexpr  XDB::REG_ADDR_TYPE FORCE_MODE_CH_8 = 0x17;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_8_AMC = 0x8000;
        constexpr   int FORCE_MODE_CH_8_AMC_OFFSET = 15;
        constexpr   int FORCE_MODE_CH_8_AMC_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_8_IR = 0x700;
        constexpr   int FORCE_MODE_CH_8_IR_OFFSET = 8;
        constexpr   int FORCE_MODE_CH_8_IR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE FORCE_MODE_CH_8_FM = 0xf;
        constexpr   int FORCE_MODE_CH_8_FM_OFFSET = 0;
        constexpr   int FORCE_MODE_CH_8_FM_RESET = 0x0;
        // Definitions for Big_Address_rev0::BAND_WIDTH_CH_1
        constexpr  XDB::REG_ADDR_TYPE BAND_WIDTH_CH_1 = 0x18;
        constexpr   XDB::REG_MASK_TYPE BAND_WIDTH_CH_1_BW = 0x7;
        constexpr   int BAND_WIDTH_CH_1_BW_OFFSET = 0;
        constexpr   int BAND_WIDTH_CH_1_BW_RESET = 0x0;
        // Definitions for Big_Address_rev0::BAND_WIDTH_CH_2
        constexpr  XDB::REG_ADDR_TYPE BAND_WIDTH_CH_2 = 0x19;
        constexpr   XDB::REG_MASK_TYPE BAND_WIDTH_CH_2_BW = 0x7;
        constexpr   int BAND_WIDTH_CH_2_BW_OFFSET = 0;
        constexpr   int BAND_WIDTH_CH_2_BW_RESET = 0x0;
        // Definitions for Big_Address_rev0::BAND_WIDTH_CH_4
        constexpr  XDB::REG_ADDR_TYPE BAND_WIDTH_CH_4 = 0x1b;
        constexpr   XDB::REG_MASK_TYPE BAND_WIDTH_CH_4_BW = 0x7;
        constexpr   int BAND_WIDTH_CH_4_BW_OFFSET = 0;
        constexpr   int BAND_WIDTH_CH_4_BW_RESET = 0x0;
        // Definitions for Big_Address_rev0::BAND_WIDTH_CH_5
        constexpr  XDB::REG_ADDR_TYPE BAND_WIDTH_CH_5 = 0x1c;
        constexpr   XDB::REG_MASK_TYPE BAND_WIDTH_CH_5_BW = 0x7;
        constexpr   int BAND_WIDTH_CH_5_BW_OFFSET = 0;
        constexpr   int BAND_WIDTH_CH_5_BW_RESET = 0x0;
        // Definitions for Big_Address_rev0::BAND_WIDTH_CH_6
        constexpr  XDB::REG_ADDR_TYPE BAND_WIDTH_CH_6 = 0x1d;
        constexpr   XDB::REG_MASK_TYPE BAND_WIDTH_CH_6_BW = 0x7;
        constexpr   int BAND_WIDTH_CH_6_BW_OFFSET = 0;
        constexpr   int BAND_WIDTH_CH_6_BW_RESET = 0x0;
        // Definitions for Big_Address_rev0::BAND_WIDTH_CH_7
        constexpr  XDB::REG_ADDR_TYPE BAND_WIDTH_CH_7 = 0x1e;
        constexpr   XDB::REG_MASK_TYPE BAND_WIDTH_CH_7_BW = 0x7;
        constexpr   int BAND_WIDTH_CH_7_BW_OFFSET = 0;
        constexpr   int BAND_WIDTH_CH_7_BW_RESET = 0x0;
        // Definitions for Big_Address_rev0::BAND_WIDTH_CH_8
        constexpr  XDB::REG_ADDR_TYPE BAND_WIDTH_CH_8 = 0x1f;
        constexpr   XDB::REG_MASK_TYPE BAND_WIDTH_CH_8_BW = 0x7;
        constexpr   int BAND_WIDTH_CH_8_BW_OFFSET = 0;
        constexpr   int BAND_WIDTH_CH_8_BW_RESET = 0x0;
        // Definitions for Big_Address_rev0::CLAMP_DAC_DATA_12
        constexpr  XDB::REG_ADDR_TYPE CLAMP_DAC_DATA_12 = 0x20;
        constexpr   XDB::REG_MASK_TYPE CLAMP_DAC_DATA_12_REG_SELECT = 0xf000;
        constexpr   int CLAMP_DAC_DATA_12_REG_SELECT_OFFSET = 12;
        constexpr   int CLAMP_DAC_DATA_12_REG_SELECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLAMP_DAC_DATA_12_DATA = 0xfff;
        constexpr   int CLAMP_DAC_DATA_12_DATA_OFFSET = 0;
        constexpr   int CLAMP_DAC_DATA_12_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::CLAMP_DAC_DATA_34
        constexpr  XDB::REG_ADDR_TYPE CLAMP_DAC_DATA_34 = 0x21;
        constexpr   XDB::REG_MASK_TYPE CLAMP_DAC_DATA_34_REG_SELECT = 0xf000;
        constexpr   int CLAMP_DAC_DATA_34_REG_SELECT_OFFSET = 12;
        constexpr   int CLAMP_DAC_DATA_34_REG_SELECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLAMP_DAC_DATA_34_DATA = 0xfff;
        constexpr   int CLAMP_DAC_DATA_34_DATA_OFFSET = 0;
        constexpr   int CLAMP_DAC_DATA_34_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::CLAMP_DAC_DATA_56
        constexpr  XDB::REG_ADDR_TYPE CLAMP_DAC_DATA_56 = 0x22;
        constexpr   XDB::REG_MASK_TYPE CLAMP_DAC_DATA_56_REG_SELECT = 0xf000;
        constexpr   int CLAMP_DAC_DATA_56_REG_SELECT_OFFSET = 12;
        constexpr   int CLAMP_DAC_DATA_56_REG_SELECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLAMP_DAC_DATA_56_DATA = 0xfff;
        constexpr   int CLAMP_DAC_DATA_56_DATA_OFFSET = 0;
        constexpr   int CLAMP_DAC_DATA_56_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::CLAMP_DAC_DATA_78
        constexpr  XDB::REG_ADDR_TYPE CLAMP_DAC_DATA_78 = 0x23;
        constexpr   XDB::REG_MASK_TYPE CLAMP_DAC_DATA_78_REG_SELECT = 0xf000;
        constexpr   int CLAMP_DAC_DATA_78_REG_SELECT_OFFSET = 12;
        constexpr   int CLAMP_DAC_DATA_78_REG_SELECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE CLAMP_DAC_DATA_78_DATA = 0xfff;
        constexpr   int CLAMP_DAC_DATA_78_DATA_OFFSET = 0;
        constexpr   int CLAMP_DAC_DATA_78_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::GATE_OFF_MODE_CH_1
        constexpr  XDB::REG_ADDR_TYPE GATE_OFF_MODE_CH_1 = 0x30;
        constexpr   XDB::REG_MASK_TYPE GATE_OFF_MODE_CH_1_GATE = 0x30;
        constexpr   int GATE_OFF_MODE_CH_1_GATE_OFFSET = 4;
        constexpr   int GATE_OFF_MODE_CH_1_GATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATE_OFF_MODE_CH_1_F = 0x7;
        constexpr   int GATE_OFF_MODE_CH_1_F_OFFSET = 0;
        constexpr   int GATE_OFF_MODE_CH_1_F_RESET = 0x0;
        // Definitions for Big_Address_rev0::GATE_OFF_MODE_CH_2
        constexpr  XDB::REG_ADDR_TYPE GATE_OFF_MODE_CH_2 = 0x31;
        constexpr   XDB::REG_MASK_TYPE GATE_OFF_MODE_CH_2_GATE = 0x30;
        constexpr   int GATE_OFF_MODE_CH_2_GATE_OFFSET = 4;
        constexpr   int GATE_OFF_MODE_CH_2_GATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATE_OFF_MODE_CH_2_F = 0x7;
        constexpr   int GATE_OFF_MODE_CH_2_F_OFFSET = 0;
        constexpr   int GATE_OFF_MODE_CH_2_F_RESET = 0x0;
        // Definitions for Big_Address_rev0::GATE_OFF_MODE_CH_3
        constexpr  XDB::REG_ADDR_TYPE GATE_OFF_MODE_CH_3 = 0x32;
        constexpr   XDB::REG_MASK_TYPE GATE_OFF_MODE_CH_3_GATE = 0x30;
        constexpr   int GATE_OFF_MODE_CH_3_GATE_OFFSET = 4;
        constexpr   int GATE_OFF_MODE_CH_3_GATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATE_OFF_MODE_CH_3_F = 0x7;
        constexpr   int GATE_OFF_MODE_CH_3_F_OFFSET = 0;
        constexpr   int GATE_OFF_MODE_CH_3_F_RESET = 0x0;
        // Definitions for Big_Address_rev0::GATE_OFF_MODE_CH_4
        constexpr  XDB::REG_ADDR_TYPE GATE_OFF_MODE_CH_4 = 0x33;
        constexpr   XDB::REG_MASK_TYPE GATE_OFF_MODE_CH_4_GATE = 0x30;
        constexpr   int GATE_OFF_MODE_CH_4_GATE_OFFSET = 4;
        constexpr   int GATE_OFF_MODE_CH_4_GATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATE_OFF_MODE_CH_4_F = 0x7;
        constexpr   int GATE_OFF_MODE_CH_4_F_OFFSET = 0;
        constexpr   int GATE_OFF_MODE_CH_4_F_RESET = 0x0;
        // Definitions for Big_Address_rev0::GATE_OFF_MODE_CH_5
        constexpr  XDB::REG_ADDR_TYPE GATE_OFF_MODE_CH_5 = 0x34;
        constexpr   XDB::REG_MASK_TYPE GATE_OFF_MODE_CH_5_GATE = 0x30;
        constexpr   int GATE_OFF_MODE_CH_5_GATE_OFFSET = 4;
        constexpr   int GATE_OFF_MODE_CH_5_GATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATE_OFF_MODE_CH_5_F = 0x7;
        constexpr   int GATE_OFF_MODE_CH_5_F_OFFSET = 0;
        constexpr   int GATE_OFF_MODE_CH_5_F_RESET = 0x0;
        // Definitions for Big_Address_rev0::GATE_OFF_MODE_CH_6
        constexpr  XDB::REG_ADDR_TYPE GATE_OFF_MODE_CH_6 = 0x35;
        constexpr   XDB::REG_MASK_TYPE GATE_OFF_MODE_CH_6_GATE = 0x30;
        constexpr   int GATE_OFF_MODE_CH_6_GATE_OFFSET = 4;
        constexpr   int GATE_OFF_MODE_CH_6_GATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATE_OFF_MODE_CH_6_F = 0x7;
        constexpr   int GATE_OFF_MODE_CH_6_F_OFFSET = 0;
        constexpr   int GATE_OFF_MODE_CH_6_F_RESET = 0x0;
        // Definitions for Big_Address_rev0::GATE_OFF_MODE_CH_7
        constexpr  XDB::REG_ADDR_TYPE GATE_OFF_MODE_CH_7 = 0x36;
        constexpr   XDB::REG_MASK_TYPE GATE_OFF_MODE_CH_7_GATE = 0x30;
        constexpr   int GATE_OFF_MODE_CH_7_GATE_OFFSET = 4;
        constexpr   int GATE_OFF_MODE_CH_7_GATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATE_OFF_MODE_CH_7_F = 0x7;
        constexpr   int GATE_OFF_MODE_CH_7_F_OFFSET = 0;
        constexpr   int GATE_OFF_MODE_CH_7_F_RESET = 0x0;
        // Definitions for Big_Address_rev0::GATE_OFF_MODE_CH_8
        constexpr  XDB::REG_ADDR_TYPE GATE_OFF_MODE_CH_8 = 0x37;
        constexpr   XDB::REG_MASK_TYPE GATE_OFF_MODE_CH_8_GATE = 0x30;
        constexpr   int GATE_OFF_MODE_CH_8_GATE_OFFSET = 4;
        constexpr   int GATE_OFF_MODE_CH_8_GATE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATE_OFF_MODE_CH_8_F = 0x7;
        constexpr   int GATE_OFF_MODE_CH_8_F_OFFSET = 0;
        constexpr   int GATE_OFF_MODE_CH_8_F_RESET = 0x0;
        // Definitions for Big_Address_rev0::GATE_CONTROL
        constexpr  XDB::REG_ADDR_TYPE GATE_CONTROL = 0x38;
        constexpr   XDB::REG_MASK_TYPE GATE_CONTROL_EN_CH = 0xff00;
        constexpr   int GATE_CONTROL_EN_CH_OFFSET = 8;
        constexpr   int GATE_CONTROL_EN_CH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATE_CONTROL_TM = 0x8;
        constexpr   int GATE_CONTROL_TM_OFFSET = 3;
        constexpr   int GATE_CONTROL_TM_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE GATE_CONTROL_ST_SEL = 0x7;
        constexpr   int GATE_CONTROL_ST_SEL_OFFSET = 0;
        constexpr   int GATE_CONTROL_ST_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::RAIL120_CONTROL
        constexpr  XDB::REG_ADDR_TYPE RAIL120_CONTROL = 0x39;
        constexpr   XDB::REG_MASK_TYPE RAIL120_CONTROL_P120 = 0xff00;
        constexpr   int RAIL120_CONTROL_P120_OFFSET = 8;
        constexpr   int RAIL120_CONTROL_P120_RESET = 0xff;
        constexpr   XDB::REG_MASK_TYPE RAIL120_CONTROL_N120 = 0xff;
        constexpr   int RAIL120_CONTROL_N120_OFFSET = 0;
        constexpr   int RAIL120_CONTROL_N120_RESET = 0x0;
        // Definitions for Big_Address_rev0::GATE_ON_TIME_LO
        constexpr  XDB::REG_ADDR_TYPE GATE_ON_TIME_LO = 0x3a;
        constexpr   XDB::REG_MASK_TYPE GATE_ON_TIME_LO_GOT_L = 0xffff;
        constexpr   int GATE_ON_TIME_LO_GOT_L_OFFSET = 0;
        constexpr   int GATE_ON_TIME_LO_GOT_L_RESET = 0x0;
        // Definitions for Big_Address_rev0::GATE_ON_TIME_HI
        constexpr  XDB::REG_ADDR_TYPE GATE_ON_TIME_HI = 0x3b;
        constexpr   XDB::REG_MASK_TYPE GATE_ON_TIME_HI_GOT_H = 0xffff;
        constexpr   int GATE_ON_TIME_HI_GOT_H_OFFSET = 0;
        constexpr   int GATE_ON_TIME_HI_GOT_H_RESET = 0x0;
        // Definitions for Big_Address_rev0::CPU_GATE_ON
        constexpr  XDB::REG_ADDR_TYPE CPU_GATE_ON = 0x3c;
        constexpr   XDB::REG_MASK_TYPE CPU_GATE_ON_G_ON = 0xff;
        constexpr   int CPU_GATE_ON_G_ON_OFFSET = 0;
        constexpr   int CPU_GATE_ON_G_ON_RESET = 0x0;
        // Definitions for Big_Address_rev0::CPU_GATE_OFF
        constexpr  XDB::REG_ADDR_TYPE CPU_GATE_OFF = 0x3d;
        constexpr   XDB::REG_MASK_TYPE CPU_GATE_OFF_G_OFF = 0xff;
        constexpr   int CPU_GATE_OFF_G_OFF_OFFSET = 0;
        constexpr   int CPU_GATE_OFF_G_OFF_RESET = 0x0;
        // Definitions for Big_Address_rev0::WATCHDOG_RESET_N
        constexpr  XDB::REG_ADDR_TYPE WATCHDOG_RESET_N = 0x40;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_RESET_N_DCE8 = 0x8000;
        constexpr   int WATCHDOG_RESET_N_DCE8_OFFSET = 15;
        constexpr   int WATCHDOG_RESET_N_DCE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_RESET_N_GOE8 = 0x4000;
        constexpr   int WATCHDOG_RESET_N_GOE8_OFFSET = 14;
        constexpr   int WATCHDOG_RESET_N_GOE8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_RESET_N_DCE7 = 0x2000;
        constexpr   int WATCHDOG_RESET_N_DCE7_OFFSET = 13;
        constexpr   int WATCHDOG_RESET_N_DCE7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_RESET_N_GOE7 = 0x1000;
        constexpr   int WATCHDOG_RESET_N_GOE7_OFFSET = 12;
        constexpr   int WATCHDOG_RESET_N_GOE7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_RESET_N_DCE6 = 0x800;
        constexpr   int WATCHDOG_RESET_N_DCE6_OFFSET = 11;
        constexpr   int WATCHDOG_RESET_N_DCE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_RESET_N_GOE6 = 0x400;
        constexpr   int WATCHDOG_RESET_N_GOE6_OFFSET = 10;
        constexpr   int WATCHDOG_RESET_N_GOE6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_RESET_N_DCE5 = 0x200;
        constexpr   int WATCHDOG_RESET_N_DCE5_OFFSET = 9;
        constexpr   int WATCHDOG_RESET_N_DCE5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_RESET_N_GOE5 = 0x100;
        constexpr   int WATCHDOG_RESET_N_GOE5_OFFSET = 8;
        constexpr   int WATCHDOG_RESET_N_GOE5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_RESET_N_DCE4 = 0x80;
        constexpr   int WATCHDOG_RESET_N_DCE4_OFFSET = 7;
        constexpr   int WATCHDOG_RESET_N_DCE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_RESET_N_GOE4 = 0x40;
        constexpr   int WATCHDOG_RESET_N_GOE4_OFFSET = 6;
        constexpr   int WATCHDOG_RESET_N_GOE4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_RESET_N_DCE3 = 0x20;
        constexpr   int WATCHDOG_RESET_N_DCE3_OFFSET = 5;
        constexpr   int WATCHDOG_RESET_N_DCE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_RESET_N_GOE3 = 0x10;
        constexpr   int WATCHDOG_RESET_N_GOE3_OFFSET = 4;
        constexpr   int WATCHDOG_RESET_N_GOE3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_RESET_N_DCE2 = 0x8;
        constexpr   int WATCHDOG_RESET_N_DCE2_OFFSET = 3;
        constexpr   int WATCHDOG_RESET_N_DCE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_RESET_N_GOE2 = 0x4;
        constexpr   int WATCHDOG_RESET_N_GOE2_OFFSET = 2;
        constexpr   int WATCHDOG_RESET_N_GOE2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_RESET_N_DCE1 = 0x2;
        constexpr   int WATCHDOG_RESET_N_DCE1_OFFSET = 1;
        constexpr   int WATCHDOG_RESET_N_DCE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_RESET_N_GOE1 = 0x1;
        constexpr   int WATCHDOG_RESET_N_GOE1_OFFSET = 0;
        constexpr   int WATCHDOG_RESET_N_GOE1_RESET = 0x0;
        // Definitions for Big_Address_rev0::WATCHDOG_SM_1
        constexpr  XDB::REG_ADDR_TYPE WATCHDOG_SM_1 = 0x48;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_1_GOFF_ERR = 0x10;
        constexpr   int WATCHDOG_SM_1_GOFF_ERR_OFFSET = 4;
        constexpr   int WATCHDOG_SM_1_GOFF_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_1_GON_ERR = 0x8;
        constexpr   int WATCHDOG_SM_1_GON_ERR_OFFSET = 3;
        constexpr   int WATCHDOG_SM_1_GON_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_1_G_OFF = 0x4;
        constexpr   int WATCHDOG_SM_1_G_OFF_OFFSET = 2;
        constexpr   int WATCHDOG_SM_1_G_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_1_G_ON = 0x2;
        constexpr   int WATCHDOG_SM_1_G_ON_OFFSET = 1;
        constexpr   int WATCHDOG_SM_1_G_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_1_I = 0x1;
        constexpr   int WATCHDOG_SM_1_I_OFFSET = 0;
        constexpr   int WATCHDOG_SM_1_I_RESET = 0x0;
        // Definitions for Big_Address_rev0::WATCHDOG_SM_2
        constexpr  XDB::REG_ADDR_TYPE WATCHDOG_SM_2 = 0x49;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_2_GOFF_ERR = 0x10;
        constexpr   int WATCHDOG_SM_2_GOFF_ERR_OFFSET = 4;
        constexpr   int WATCHDOG_SM_2_GOFF_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_2_GON_ERR = 0x8;
        constexpr   int WATCHDOG_SM_2_GON_ERR_OFFSET = 3;
        constexpr   int WATCHDOG_SM_2_GON_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_2_G_OFF = 0x4;
        constexpr   int WATCHDOG_SM_2_G_OFF_OFFSET = 2;
        constexpr   int WATCHDOG_SM_2_G_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_2_G_ON = 0x2;
        constexpr   int WATCHDOG_SM_2_G_ON_OFFSET = 1;
        constexpr   int WATCHDOG_SM_2_G_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_2_I = 0x1;
        constexpr   int WATCHDOG_SM_2_I_OFFSET = 0;
        constexpr   int WATCHDOG_SM_2_I_RESET = 0x0;
        // Definitions for Big_Address_rev0::WATCHDOG_SM_3
        constexpr  XDB::REG_ADDR_TYPE WATCHDOG_SM_3 = 0x4a;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_3_GOFF_ERR = 0x10;
        constexpr   int WATCHDOG_SM_3_GOFF_ERR_OFFSET = 4;
        constexpr   int WATCHDOG_SM_3_GOFF_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_3_GON_ERR = 0x8;
        constexpr   int WATCHDOG_SM_3_GON_ERR_OFFSET = 3;
        constexpr   int WATCHDOG_SM_3_GON_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_3_G_OFF = 0x4;
        constexpr   int WATCHDOG_SM_3_G_OFF_OFFSET = 2;
        constexpr   int WATCHDOG_SM_3_G_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_3_G_ON = 0x2;
        constexpr   int WATCHDOG_SM_3_G_ON_OFFSET = 1;
        constexpr   int WATCHDOG_SM_3_G_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_3_I = 0x1;
        constexpr   int WATCHDOG_SM_3_I_OFFSET = 0;
        constexpr   int WATCHDOG_SM_3_I_RESET = 0x0;
        // Definitions for Big_Address_rev0::WATCHDOG_SM_4
        constexpr  XDB::REG_ADDR_TYPE WATCHDOG_SM_4 = 0x4b;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_4_GOFF_ERR = 0x10;
        constexpr   int WATCHDOG_SM_4_GOFF_ERR_OFFSET = 4;
        constexpr   int WATCHDOG_SM_4_GOFF_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_4_GON_ERR = 0x8;
        constexpr   int WATCHDOG_SM_4_GON_ERR_OFFSET = 3;
        constexpr   int WATCHDOG_SM_4_GON_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_4_G_OFF = 0x4;
        constexpr   int WATCHDOG_SM_4_G_OFF_OFFSET = 2;
        constexpr   int WATCHDOG_SM_4_G_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_4_G_ON = 0x2;
        constexpr   int WATCHDOG_SM_4_G_ON_OFFSET = 1;
        constexpr   int WATCHDOG_SM_4_G_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_4_I = 0x1;
        constexpr   int WATCHDOG_SM_4_I_OFFSET = 0;
        constexpr   int WATCHDOG_SM_4_I_RESET = 0x0;
        // Definitions for Big_Address_rev0::WATCHDOG_SM_5
        constexpr  XDB::REG_ADDR_TYPE WATCHDOG_SM_5 = 0x4c;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_5_GOFF_ERR = 0x10;
        constexpr   int WATCHDOG_SM_5_GOFF_ERR_OFFSET = 4;
        constexpr   int WATCHDOG_SM_5_GOFF_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_5_GON_ERR = 0x8;
        constexpr   int WATCHDOG_SM_5_GON_ERR_OFFSET = 3;
        constexpr   int WATCHDOG_SM_5_GON_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_5_G_OFF = 0x4;
        constexpr   int WATCHDOG_SM_5_G_OFF_OFFSET = 2;
        constexpr   int WATCHDOG_SM_5_G_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_5_G_ON = 0x2;
        constexpr   int WATCHDOG_SM_5_G_ON_OFFSET = 1;
        constexpr   int WATCHDOG_SM_5_G_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_5_I = 0x1;
        constexpr   int WATCHDOG_SM_5_I_OFFSET = 0;
        constexpr   int WATCHDOG_SM_5_I_RESET = 0x0;
        // Definitions for Big_Address_rev0::WATCHDOG_SM_6
        constexpr  XDB::REG_ADDR_TYPE WATCHDOG_SM_6 = 0x4d;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_6_GOFF_ERR = 0x10;
        constexpr   int WATCHDOG_SM_6_GOFF_ERR_OFFSET = 4;
        constexpr   int WATCHDOG_SM_6_GOFF_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_6_GON_ERR = 0x8;
        constexpr   int WATCHDOG_SM_6_GON_ERR_OFFSET = 3;
        constexpr   int WATCHDOG_SM_6_GON_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_6_G_OFF = 0x4;
        constexpr   int WATCHDOG_SM_6_G_OFF_OFFSET = 2;
        constexpr   int WATCHDOG_SM_6_G_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_6_G_ON = 0x2;
        constexpr   int WATCHDOG_SM_6_G_ON_OFFSET = 1;
        constexpr   int WATCHDOG_SM_6_G_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_6_I = 0x1;
        constexpr   int WATCHDOG_SM_6_I_OFFSET = 0;
        constexpr   int WATCHDOG_SM_6_I_RESET = 0x0;
        // Definitions for Big_Address_rev0::WATCHDOG_SM_7
        constexpr  XDB::REG_ADDR_TYPE WATCHDOG_SM_7 = 0x4e;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_7_GOFF_ERR = 0x10;
        constexpr   int WATCHDOG_SM_7_GOFF_ERR_OFFSET = 4;
        constexpr   int WATCHDOG_SM_7_GOFF_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_7_GON_ERR = 0x8;
        constexpr   int WATCHDOG_SM_7_GON_ERR_OFFSET = 3;
        constexpr   int WATCHDOG_SM_7_GON_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_7_G_OFF = 0x4;
        constexpr   int WATCHDOG_SM_7_G_OFF_OFFSET = 2;
        constexpr   int WATCHDOG_SM_7_G_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_7_G_ON = 0x2;
        constexpr   int WATCHDOG_SM_7_G_ON_OFFSET = 1;
        constexpr   int WATCHDOG_SM_7_G_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_7_I = 0x1;
        constexpr   int WATCHDOG_SM_7_I_OFFSET = 0;
        constexpr   int WATCHDOG_SM_7_I_RESET = 0x0;
        // Definitions for Big_Address_rev0::WATCHDOG_SM_8
        constexpr  XDB::REG_ADDR_TYPE WATCHDOG_SM_8 = 0x4f;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_8_GOFF_ERR = 0x10;
        constexpr   int WATCHDOG_SM_8_GOFF_ERR_OFFSET = 4;
        constexpr   int WATCHDOG_SM_8_GOFF_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_8_GON_ERR = 0x8;
        constexpr   int WATCHDOG_SM_8_GON_ERR_OFFSET = 3;
        constexpr   int WATCHDOG_SM_8_GON_ERR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_8_G_OFF = 0x4;
        constexpr   int WATCHDOG_SM_8_G_OFF_OFFSET = 2;
        constexpr   int WATCHDOG_SM_8_G_OFF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_8_G_ON = 0x2;
        constexpr   int WATCHDOG_SM_8_G_ON_OFFSET = 1;
        constexpr   int WATCHDOG_SM_8_G_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE WATCHDOG_SM_8_I = 0x1;
        constexpr   int WATCHDOG_SM_8_I_OFFSET = 0;
        constexpr   int WATCHDOG_SM_8_I_RESET = 0x0;
        // Definitions for Big_Address_rev0::FIFO_READ
        constexpr  XDB::REG_ADDR_TYPE FIFO_READ = 0x50;
        constexpr   XDB::REG_MASK_TYPE FIFO_READ_FIFO_READ = 0xffff;
        constexpr   int FIFO_READ_FIFO_READ_OFFSET = 0;
        constexpr   int FIFO_READ_FIFO_READ_RESET = 0x0;
        // Definitions for Big_Address_rev0::ADC_DIAGNOSTICS
        constexpr  XDB::REG_ADDR_TYPE ADC_DIAGNOSTICS = 0x51;
        constexpr   XDB::REG_MASK_TYPE ADC_DIAGNOSTICS_DIAG = 0xffff;
        constexpr   int ADC_DIAGNOSTICS_DIAG_OFFSET = 0;
        constexpr   int ADC_DIAGNOSTICS_DIAG_RESET = 0x0;
        // Definitions for Big_Address_rev0::RELAY_FS
        constexpr  XDB::REG_ADDR_TYPE RELAY_FS = 0x60;
        constexpr   XDB::REG_MASK_TYPE RELAY_FS_SENSE = 0xff00;
        constexpr   int RELAY_FS_SENSE_OFFSET = 8;
        constexpr   int RELAY_FS_SENSE_RESET = 0xff;
        constexpr   XDB::REG_MASK_TYPE RELAY_FS_FORCE = 0xff;
        constexpr   int RELAY_FS_FORCE_OFFSET = 0;
        constexpr   int RELAY_FS_FORCE_RESET = 0xff;
        // Definitions for Big_Address_rev0::RELAY_CAL_MOD
        constexpr  XDB::REG_ADDR_TYPE RELAY_CAL_MOD = 0x61;
        constexpr   XDB::REG_MASK_TYPE RELAY_CAL_MOD_FC_RELAY = 0xff00;
        constexpr   int RELAY_CAL_MOD_FC_RELAY_OFFSET = 8;
        constexpr   int RELAY_CAL_MOD_FC_RELAY_RESET = 0xf;
        constexpr   XDB::REG_MASK_TYPE RELAY_CAL_MOD_C_TO_GND = 0x80;
        constexpr   int RELAY_CAL_MOD_C_TO_GND_OFFSET = 7;
        constexpr   int RELAY_CAL_MOD_C_TO_GND_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE RELAY_CAL_MOD_GS_TO_GND = 0x10;
        constexpr   int RELAY_CAL_MOD_GS_TO_GND_OFFSET = 4;
        constexpr   int RELAY_CAL_MOD_GS_TO_GND_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE RELAY_CAL_MOD_M_TO_DGS = 0x8;
        constexpr   int RELAY_CAL_MOD_M_TO_DGS_OFFSET = 3;
        constexpr   int RELAY_CAL_MOD_M_TO_DGS_RESET = 0x1;
        constexpr   XDB::REG_MASK_TYPE RELAY_CAL_MOD_M_TO_DUT = 0x2;
        constexpr   int RELAY_CAL_MOD_M_TO_DUT_OFFSET = 1;
        constexpr   int RELAY_CAL_MOD_M_TO_DUT_RESET = 0x1;
        // Definitions for Big_Address_rev0::FORCE_DAC_EVEN_CH_1
        constexpr  XDB::REG_ADDR_TYPE FORCE_DAC_EVEN_CH_1 = 0x80;
        constexpr   XDB::REG_MASK_TYPE FORCE_DAC_EVEN_CH_1_DATA = 0xffff;
        constexpr   int FORCE_DAC_EVEN_CH_1_DATA_OFFSET = 0;
        constexpr   int FORCE_DAC_EVEN_CH_1_DATA_RESET = 0x8000;
        // Definitions for Big_Address_rev0::GT_OFF_DAC_ODD_CH_1
        constexpr  XDB::REG_ADDR_TYPE GT_OFF_DAC_ODD_CH_1 = 0x81;
        constexpr   XDB::REG_MASK_TYPE GT_OFF_DAC_ODD_CH_1_DATA = 0xffff;
        constexpr   int GT_OFF_DAC_ODD_CH_1_DATA_OFFSET = 0;
        constexpr   int GT_OFF_DAC_ODD_CH_1_DATA_RESET = 0x8000;
        // Definitions for Big_Address_rev0::FORCE_DAC_EVEN_CH_2
        constexpr  XDB::REG_ADDR_TYPE FORCE_DAC_EVEN_CH_2 = 0x82;
        constexpr   XDB::REG_MASK_TYPE FORCE_DAC_EVEN_CH_2_DATA = 0xffff;
        constexpr   int FORCE_DAC_EVEN_CH_2_DATA_OFFSET = 0;
        constexpr   int FORCE_DAC_EVEN_CH_2_DATA_RESET = 0x8000;
        // Definitions for Big_Address_rev0::GT_OFF_DAC_ODD_CH_2
        constexpr  XDB::REG_ADDR_TYPE GT_OFF_DAC_ODD_CH_2 = 0x83;
        constexpr   XDB::REG_MASK_TYPE GT_OFF_DAC_ODD_CH_2_DATA = 0xffff;
        constexpr   int GT_OFF_DAC_ODD_CH_2_DATA_OFFSET = 0;
        constexpr   int GT_OFF_DAC_ODD_CH_2_DATA_RESET = 0x8000;
        // Definitions for Big_Address_rev0::FORCE_DAC_EVEN_CH_3
        constexpr  XDB::REG_ADDR_TYPE FORCE_DAC_EVEN_CH_3 = 0x84;
        constexpr   XDB::REG_MASK_TYPE FORCE_DAC_EVEN_CH_3_DATA = 0xffff;
        constexpr   int FORCE_DAC_EVEN_CH_3_DATA_OFFSET = 0;
        constexpr   int FORCE_DAC_EVEN_CH_3_DATA_RESET = 0x8000;
        // Definitions for Big_Address_rev0::GT_OFF_DAC_ODD_CH_3
        constexpr  XDB::REG_ADDR_TYPE GT_OFF_DAC_ODD_CH_3 = 0x85;
        constexpr   XDB::REG_MASK_TYPE GT_OFF_DAC_ODD_CH_3_DATA = 0xffff;
        constexpr   int GT_OFF_DAC_ODD_CH_3_DATA_OFFSET = 0;
        constexpr   int GT_OFF_DAC_ODD_CH_3_DATA_RESET = 0x8000;
        // Definitions for Big_Address_rev0::FORCE_DAC_EVEN_CH_4
        constexpr  XDB::REG_ADDR_TYPE FORCE_DAC_EVEN_CH_4 = 0x86;
        constexpr   XDB::REG_MASK_TYPE FORCE_DAC_EVEN_CH_4_DATA = 0xffff;
        constexpr   int FORCE_DAC_EVEN_CH_4_DATA_OFFSET = 0;
        constexpr   int FORCE_DAC_EVEN_CH_4_DATA_RESET = 0x8000;
        // Definitions for Big_Address_rev0::GT_OFF_DAC_ODD_CH_4
        constexpr  XDB::REG_ADDR_TYPE GT_OFF_DAC_ODD_CH_4 = 0x87;
        constexpr   XDB::REG_MASK_TYPE GT_OFF_DAC_ODD_CH_4_DATA = 0xffff;
        constexpr   int GT_OFF_DAC_ODD_CH_4_DATA_OFFSET = 0;
        constexpr   int GT_OFF_DAC_ODD_CH_4_DATA_RESET = 0x8000;
        // Definitions for Big_Address_rev0::FORCE_DAC_EVEN_CH_5
        constexpr  XDB::REG_ADDR_TYPE FORCE_DAC_EVEN_CH_5 = 0x88;
        constexpr   XDB::REG_MASK_TYPE FORCE_DAC_EVEN_CH_5_DATA = 0xffff;
        constexpr   int FORCE_DAC_EVEN_CH_5_DATA_OFFSET = 0;
        constexpr   int FORCE_DAC_EVEN_CH_5_DATA_RESET = 0x8000;
        // Definitions for Big_Address_rev0::GT_OFF_DAC_ODD_CH_5
        constexpr  XDB::REG_ADDR_TYPE GT_OFF_DAC_ODD_CH_5 = 0x89;
        constexpr   XDB::REG_MASK_TYPE GT_OFF_DAC_ODD_CH_5_DATA = 0xffff;
        constexpr   int GT_OFF_DAC_ODD_CH_5_DATA_OFFSET = 0;
        constexpr   int GT_OFF_DAC_ODD_CH_5_DATA_RESET = 0x8000;
        // Definitions for Big_Address_rev0::FORCE_DAC_EVEN_CH_6
        constexpr  XDB::REG_ADDR_TYPE FORCE_DAC_EVEN_CH_6 = 0x8a;
        constexpr   XDB::REG_MASK_TYPE FORCE_DAC_EVEN_CH_6_DATA = 0xffff;
        constexpr   int FORCE_DAC_EVEN_CH_6_DATA_OFFSET = 0;
        constexpr   int FORCE_DAC_EVEN_CH_6_DATA_RESET = 0x8000;
        // Definitions for Big_Address_rev0::GT_OFF_DAC_ODD_CH_6
        constexpr  XDB::REG_ADDR_TYPE GT_OFF_DAC_ODD_CH_6 = 0x8b;
        constexpr   XDB::REG_MASK_TYPE GT_OFF_DAC_ODD_CH_6_DATA = 0xffff;
        constexpr   int GT_OFF_DAC_ODD_CH_6_DATA_OFFSET = 0;
        constexpr   int GT_OFF_DAC_ODD_CH_6_DATA_RESET = 0x8000;
        // Definitions for Big_Address_rev0::FORCE_DAC_EVEN_CH_7
        constexpr  XDB::REG_ADDR_TYPE FORCE_DAC_EVEN_CH_7 = 0x8c;
        constexpr   XDB::REG_MASK_TYPE FORCE_DAC_EVEN_CH_7_DATA = 0xffff;
        constexpr   int FORCE_DAC_EVEN_CH_7_DATA_OFFSET = 0;
        constexpr   int FORCE_DAC_EVEN_CH_7_DATA_RESET = 0x8000;
        // Definitions for Big_Address_rev0::GT_OFF_DAC_ODD_CH_7
        constexpr  XDB::REG_ADDR_TYPE GT_OFF_DAC_ODD_CH_7 = 0x8d;
        constexpr   XDB::REG_MASK_TYPE GT_OFF_DAC_ODD_CH_7_DATA = 0xffff;
        constexpr   int GT_OFF_DAC_ODD_CH_7_DATA_OFFSET = 0;
        constexpr   int GT_OFF_DAC_ODD_CH_7_DATA_RESET = 0x8000;
        // Definitions for Big_Address_rev0::FORCE_DAC_EVEN_CH_8
        constexpr  XDB::REG_ADDR_TYPE FORCE_DAC_EVEN_CH_8 = 0x8e;
        constexpr   XDB::REG_MASK_TYPE FORCE_DAC_EVEN_CH_8_DATA = 0xffff;
        constexpr   int FORCE_DAC_EVEN_CH_8_DATA_OFFSET = 0;
        constexpr   int FORCE_DAC_EVEN_CH_8_DATA_RESET = 0x8000;
        // Definitions for Big_Address_rev0::GT_OFF_DAC_ODD_CH_8
        constexpr  XDB::REG_ADDR_TYPE GT_OFF_DAC_ODD_CH_8 = 0x8f;
        constexpr   XDB::REG_MASK_TYPE GT_OFF_DAC_ODD_CH_8_DATA = 0xffff;
        constexpr   int GT_OFF_DAC_ODD_CH_8_DATA_OFFSET = 0;
        constexpr   int GT_OFF_DAC_ODD_CH_8_DATA_RESET = 0x8000;
        // Definitions for Big_Address_rev0::CMR_DAC_CH_1
        constexpr  XDB::REG_ADDR_TYPE CMR_DAC_CH_1 = 0x90;
        constexpr   XDB::REG_MASK_TYPE CMR_DAC_CH_1_DATA = 0xfff0;
        constexpr   int CMR_DAC_CH_1_DATA_OFFSET = 4;
        constexpr   int CMR_DAC_CH_1_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::CMR_DAC_CH_2
        constexpr  XDB::REG_ADDR_TYPE CMR_DAC_CH_2 = 0x91;
        constexpr   XDB::REG_MASK_TYPE CMR_DAC_CH_2_DATA = 0xfff0;
        constexpr   int CMR_DAC_CH_2_DATA_OFFSET = 4;
        constexpr   int CMR_DAC_CH_2_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::CMR_DAC_CH_3
        constexpr  XDB::REG_ADDR_TYPE CMR_DAC_CH_3 = 0x92;
        constexpr   XDB::REG_MASK_TYPE CMR_DAC_CH_3_DATA = 0xfff0;
        constexpr   int CMR_DAC_CH_3_DATA_OFFSET = 4;
        constexpr   int CMR_DAC_CH_3_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::CMR_DAC_CH_4
        constexpr  XDB::REG_ADDR_TYPE CMR_DAC_CH_4 = 0x93;
        constexpr   XDB::REG_MASK_TYPE CMR_DAC_CH_4_DATA = 0xfff0;
        constexpr   int CMR_DAC_CH_4_DATA_OFFSET = 4;
        constexpr   int CMR_DAC_CH_4_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::CMR_DAC_CH_5
        constexpr  XDB::REG_ADDR_TYPE CMR_DAC_CH_5 = 0x94;
        constexpr   XDB::REG_MASK_TYPE CMR_DAC_CH_5_DATA = 0xfff0;
        constexpr   int CMR_DAC_CH_5_DATA_OFFSET = 4;
        constexpr   int CMR_DAC_CH_5_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::CMR_DAC_CH_6
        constexpr  XDB::REG_ADDR_TYPE CMR_DAC_CH_6 = 0x95;
        constexpr   XDB::REG_MASK_TYPE CMR_DAC_CH_6_DATA = 0xfff0;
        constexpr   int CMR_DAC_CH_6_DATA_OFFSET = 4;
        constexpr   int CMR_DAC_CH_6_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::CMR_DAC_CH_7
        constexpr  XDB::REG_ADDR_TYPE CMR_DAC_CH_7 = 0x96;
        constexpr   XDB::REG_MASK_TYPE CMR_DAC_CH_7_DATA = 0xfff0;
        constexpr   int CMR_DAC_CH_7_DATA_OFFSET = 4;
        constexpr   int CMR_DAC_CH_7_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::CMR_DAC_CH_8
        constexpr  XDB::REG_ADDR_TYPE CMR_DAC_CH_8 = 0x97;
        constexpr   XDB::REG_MASK_TYPE CMR_DAC_CH_8_DATA = 0xfff0;
        constexpr   int CMR_DAC_CH_8_DATA_OFFSET = 4;
        constexpr   int CMR_DAC_CH_8_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::DIFF_MEAS_CMR_DAC
        constexpr  XDB::REG_ADDR_TYPE DIFF_MEAS_CMR_DAC = 0x98;
        constexpr   XDB::REG_MASK_TYPE DIFF_MEAS_CMR_DAC_DATA = 0xfff0;
        constexpr   int DIFF_MEAS_CMR_DAC_DATA_OFFSET = 4;
        constexpr   int DIFF_MEAS_CMR_DAC_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::DIFF_MEAS_SPARE_DAC
        constexpr  XDB::REG_ADDR_TYPE DIFF_MEAS_SPARE_DAC = 0x99;
        constexpr   XDB::REG_MASK_TYPE DIFF_MEAS_SPARE_DAC_DATA = 0xfff0;
        constexpr   int DIFF_MEAS_SPARE_DAC_DATA_OFFSET = 4;
        constexpr   int DIFF_MEAS_SPARE_DAC_DATA_RESET = 0x0;
        // Definitions for Big_Address_rev0::HVVIX_TR_CTL1
        constexpr  XDB::REG_ADDR_TYPE HVVIX_TR_CTL1 = 0xa0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL1_TDETECT_HI = 0x20;
        constexpr   int HVVIX_TR_CTL1_TDETECT_HI_OFFSET = 5;
        constexpr   int HVVIX_TR_CTL1_TDETECT_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL1_TDETECT_LO = 0x10;
        constexpr   int HVVIX_TR_CTL1_TDETECT_LO_OFFSET = 4;
        constexpr   int HVVIX_TR_CTL1_TDETECT_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL1_WE = 0x8;
        constexpr   int HVVIX_TR_CTL1_WE_OFFSET = 3;
        constexpr   int HVVIX_TR_CTL1_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL1_TMUX = 0x7;
        constexpr   int HVVIX_TR_CTL1_TMUX_OFFSET = 0;
        constexpr   int HVVIX_TR_CTL1_TMUX_RESET = 0x1;
        // Definitions for Big_Address_rev0::HVVIX_TR_CTL2
        constexpr  XDB::REG_ADDR_TYPE HVVIX_TR_CTL2 = 0xa1;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL2_TDETECT_HI = 0x20;
        constexpr   int HVVIX_TR_CTL2_TDETECT_HI_OFFSET = 5;
        constexpr   int HVVIX_TR_CTL2_TDETECT_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL2_TDETECT_LO = 0x10;
        constexpr   int HVVIX_TR_CTL2_TDETECT_LO_OFFSET = 4;
        constexpr   int HVVIX_TR_CTL2_TDETECT_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL2_WE = 0x8;
        constexpr   int HVVIX_TR_CTL2_WE_OFFSET = 3;
        constexpr   int HVVIX_TR_CTL2_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL2_TMUX = 0x7;
        constexpr   int HVVIX_TR_CTL2_TMUX_OFFSET = 0;
        constexpr   int HVVIX_TR_CTL2_TMUX_RESET = 0x1;
        // Definitions for Big_Address_rev0::HVVIX_TR_CTL3
        constexpr  XDB::REG_ADDR_TYPE HVVIX_TR_CTL3 = 0xa2;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL3_TDETECT_HI = 0x20;
        constexpr   int HVVIX_TR_CTL3_TDETECT_HI_OFFSET = 5;
        constexpr   int HVVIX_TR_CTL3_TDETECT_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL3_TDETECT_LO = 0x10;
        constexpr   int HVVIX_TR_CTL3_TDETECT_LO_OFFSET = 4;
        constexpr   int HVVIX_TR_CTL3_TDETECT_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL3_WE = 0x8;
        constexpr   int HVVIX_TR_CTL3_WE_OFFSET = 3;
        constexpr   int HVVIX_TR_CTL3_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL3_TMUX = 0x7;
        constexpr   int HVVIX_TR_CTL3_TMUX_OFFSET = 0;
        constexpr   int HVVIX_TR_CTL3_TMUX_RESET = 0x1;
        // Definitions for Big_Address_rev0::HVVIX_TR_CTL4
        constexpr  XDB::REG_ADDR_TYPE HVVIX_TR_CTL4 = 0xa3;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL4_TDETECT_HI = 0x20;
        constexpr   int HVVIX_TR_CTL4_TDETECT_HI_OFFSET = 5;
        constexpr   int HVVIX_TR_CTL4_TDETECT_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL4_TDETECT_LO = 0x10;
        constexpr   int HVVIX_TR_CTL4_TDETECT_LO_OFFSET = 4;
        constexpr   int HVVIX_TR_CTL4_TDETECT_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL4_WE = 0x8;
        constexpr   int HVVIX_TR_CTL4_WE_OFFSET = 3;
        constexpr   int HVVIX_TR_CTL4_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL4_TMUX = 0x7;
        constexpr   int HVVIX_TR_CTL4_TMUX_OFFSET = 0;
        constexpr   int HVVIX_TR_CTL4_TMUX_RESET = 0x1;
        // Definitions for Big_Address_rev0::HVVIX_TR_CTL5
        constexpr  XDB::REG_ADDR_TYPE HVVIX_TR_CTL5 = 0xa4;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL5_TDETECT_HI = 0x20;
        constexpr   int HVVIX_TR_CTL5_TDETECT_HI_OFFSET = 5;
        constexpr   int HVVIX_TR_CTL5_TDETECT_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL5_TDETECT_LO = 0x10;
        constexpr   int HVVIX_TR_CTL5_TDETECT_LO_OFFSET = 4;
        constexpr   int HVVIX_TR_CTL5_TDETECT_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL5_WE = 0x8;
        constexpr   int HVVIX_TR_CTL5_WE_OFFSET = 3;
        constexpr   int HVVIX_TR_CTL5_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL5_TMUX = 0x7;
        constexpr   int HVVIX_TR_CTL5_TMUX_OFFSET = 0;
        constexpr   int HVVIX_TR_CTL5_TMUX_RESET = 0x1;
        // Definitions for Big_Address_rev0::HVVIX_TR_CTL6
        constexpr  XDB::REG_ADDR_TYPE HVVIX_TR_CTL6 = 0xa5;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL6_TDETECT_HI = 0x20;
        constexpr   int HVVIX_TR_CTL6_TDETECT_HI_OFFSET = 5;
        constexpr   int HVVIX_TR_CTL6_TDETECT_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL6_TDETECT_LO = 0x10;
        constexpr   int HVVIX_TR_CTL6_TDETECT_LO_OFFSET = 4;
        constexpr   int HVVIX_TR_CTL6_TDETECT_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL6_WE = 0x8;
        constexpr   int HVVIX_TR_CTL6_WE_OFFSET = 3;
        constexpr   int HVVIX_TR_CTL6_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL6_TMUX = 0x7;
        constexpr   int HVVIX_TR_CTL6_TMUX_OFFSET = 0;
        constexpr   int HVVIX_TR_CTL6_TMUX_RESET = 0x1;
        // Definitions for Big_Address_rev0::HVVIX_TR_CTL7
        constexpr  XDB::REG_ADDR_TYPE HVVIX_TR_CTL7 = 0xa6;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL7_TDETECT_HI = 0x20;
        constexpr   int HVVIX_TR_CTL7_TDETECT_HI_OFFSET = 5;
        constexpr   int HVVIX_TR_CTL7_TDETECT_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL7_TDETECT_LO = 0x10;
        constexpr   int HVVIX_TR_CTL7_TDETECT_LO_OFFSET = 4;
        constexpr   int HVVIX_TR_CTL7_TDETECT_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL7_WE = 0x8;
        constexpr   int HVVIX_TR_CTL7_WE_OFFSET = 3;
        constexpr   int HVVIX_TR_CTL7_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL7_TMUX = 0x7;
        constexpr   int HVVIX_TR_CTL7_TMUX_OFFSET = 0;
        constexpr   int HVVIX_TR_CTL7_TMUX_RESET = 0x1;
        // Definitions for Big_Address_rev0::HVVIX_TR_CTL8
        constexpr  XDB::REG_ADDR_TYPE HVVIX_TR_CTL8 = 0xa7;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL8_TDETECT_HI = 0x20;
        constexpr   int HVVIX_TR_CTL8_TDETECT_HI_OFFSET = 5;
        constexpr   int HVVIX_TR_CTL8_TDETECT_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL8_TDETECT_LO = 0x10;
        constexpr   int HVVIX_TR_CTL8_TDETECT_LO_OFFSET = 4;
        constexpr   int HVVIX_TR_CTL8_TDETECT_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL8_WE = 0x8;
        constexpr   int HVVIX_TR_CTL8_WE_OFFSET = 3;
        constexpr   int HVVIX_TR_CTL8_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_CTL8_TMUX = 0x7;
        constexpr   int HVVIX_TR_CTL8_TMUX_OFFSET = 0;
        constexpr   int HVVIX_TR_CTL8_TMUX_RESET = 0x1;
        // Definitions for Big_Address_rev0::HVVIX_TR_DDAT
        constexpr  XDB::REG_ADDR_TYPE HVVIX_TR_DDAT = 0xa8;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_DDAT_DATA_L = 0xffff;
        constexpr   int HVVIX_TR_DDAT_DATA_L_OFFSET = 0;
        constexpr   int HVVIX_TR_DDAT_DATA_L_RESET = 0x0;
        // Definitions for Big_Address_rev0::HVVIX_TR_DCTL
        constexpr  XDB::REG_ADDR_TYPE HVVIX_TR_DCTL = 0xa9;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_DCTL_BUSY = 0x8000;
        constexpr   int HVVIX_TR_DCTL_BUSY_OFFSET = 15;
        constexpr   int HVVIX_TR_DCTL_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_DCTL_DAC_RST = 0x4000;
        constexpr   int HVVIX_TR_DCTL_DAC_RST_OFFSET = 14;
        constexpr   int HVVIX_TR_DCTL_DAC_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_DCTL_DAC_FIFO_OVF = 0x2000;
        constexpr   int HVVIX_TR_DCTL_DAC_FIFO_OVF_OFFSET = 13;
        constexpr   int HVVIX_TR_DCTL_DAC_FIFO_OVF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_DCTL_WE = 0x100;
        constexpr   int HVVIX_TR_DCTL_WE_OFFSET = 8;
        constexpr   int HVVIX_TR_DCTL_WE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TR_DCTL_DATA_H = 0xff;
        constexpr   int HVVIX_TR_DCTL_DATA_H_OFFSET = 0;
        constexpr   int HVVIX_TR_DCTL_DATA_H_RESET = 0x0;
        // Definitions for Big_Address_rev0::HVVIX_MADC_CMD
        constexpr  XDB::REG_ADDR_TYPE HVVIX_MADC_CMD = 0xaa;
        constexpr   XDB::REG_MASK_TYPE HVVIX_MADC_CMD_MADC = 0xffff;
        constexpr   int HVVIX_MADC_CMD_MADC_OFFSET = 0;
        constexpr   int HVVIX_MADC_CMD_MADC_RESET = 0x0;
        // Definitions for Big_Address_rev0::HVVIX_MADC_MODE
        constexpr  XDB::REG_ADDR_TYPE HVVIX_MADC_MODE = 0xab;
        constexpr   XDB::REG_MASK_TYPE HVVIX_MADC_MODE_TIMER = 0xfffc;
        constexpr   int HVVIX_MADC_MODE_TIMER_OFFSET = 2;
        constexpr   int HVVIX_MADC_MODE_TIMER_RESET = 0x1933;
        constexpr   XDB::REG_MASK_TYPE HVVIX_MADC_MODE_START = 0x2;
        constexpr   int HVVIX_MADC_MODE_START_OFFSET = 1;
        constexpr   int HVVIX_MADC_MODE_START_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_MADC_MODE_CONT = 0x1;
        constexpr   int HVVIX_MADC_MODE_CONT_OFFSET = 0;
        constexpr   int HVVIX_MADC_MODE_CONT_RESET = 0x1;
        // Definitions for Big_Address_rev0::HVVIX_MMEM_SEL
        constexpr  XDB::REG_ADDR_TYPE HVVIX_MMEM_SEL = 0xac;
        constexpr   XDB::REG_MASK_TYPE HVVIX_MMEM_SEL_FIFIO_RST = 0x8000;
        constexpr   int HVVIX_MMEM_SEL_FIFIO_RST_OFFSET = 15;
        constexpr   int HVVIX_MMEM_SEL_FIFIO_RST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_MMEM_SEL_OH = 0x4000;
        constexpr   int HVVIX_MMEM_SEL_OH_OFFSET = 14;
        constexpr   int HVVIX_MMEM_SEL_OH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_MMEM_SEL_ADC_DIRECT = 0x10;
        constexpr   int HVVIX_MMEM_SEL_ADC_DIRECT_OFFSET = 4;
        constexpr   int HVVIX_MMEM_SEL_ADC_DIRECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_MMEM_SEL_RDTHIS = 0x8;
        constexpr   int HVVIX_MMEM_SEL_RDTHIS_OFFSET = 3;
        constexpr   int HVVIX_MMEM_SEL_RDTHIS_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_MMEM_SEL_CH_SEL = 0x7;
        constexpr   int HVVIX_MMEM_SEL_CH_SEL_OFFSET = 0;
        constexpr   int HVVIX_MMEM_SEL_CH_SEL_RESET = 0x0;
        // Definitions for Big_Address_rev0::HVVIX_MPWRTHR
        constexpr  XDB::REG_ADDR_TYPE HVVIX_MPWRTHR = 0xad;
        constexpr   XDB::REG_MASK_TYPE HVVIX_MPWRTHR_PTHR = 0xffff;
        constexpr   int HVVIX_MPWRTHR_PTHR_OFFSET = 0;
        constexpr   int HVVIX_MPWRTHR_PTHR_RESET = 0x699;
        // Definitions for Big_Address_rev0::HVVIX_MVZERO
        constexpr  XDB::REG_ADDR_TYPE HVVIX_MVZERO = 0xae;
        constexpr   XDB::REG_MASK_TYPE HVVIX_MVZERO_VZERO = 0xfff;
        constexpr   int HVVIX_MVZERO_VZERO_OFFSET = 0;
        constexpr   int HVVIX_MVZERO_VZERO_RESET = 0x7eb;
        // Definitions for Big_Address_rev0::HVVIX_MIZERO
        constexpr  XDB::REG_ADDR_TYPE HVVIX_MIZERO = 0xaf;
        constexpr   XDB::REG_MASK_TYPE HVVIX_MIZERO_IZERO = 0xfff;
        constexpr   int HVVIX_MIZERO_IZERO_OFFSET = 0;
        constexpr   int HVVIX_MIZERO_IZERO_RESET = 0x7ff;
        // Definitions for Big_Address_rev0::HVVIX_COOLCRG
        constexpr  XDB::REG_ADDR_TYPE HVVIX_COOLCRG = 0xb0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_COOLCRG_CC = 0xffff;
        constexpr   int HVVIX_COOLCRG_CC_OFFSET = 0;
        constexpr   int HVVIX_COOLCRG_CC_RESET = 0x400;
        // Definitions for Big_Address_rev0::HVVIX_PVSRATE
        constexpr  XDB::REG_ADDR_TYPE HVVIX_PVSRATE = 0xb1;
        constexpr   XDB::REG_MASK_TYPE HVVIX_PVSRATE_SR = 0xffff;
        constexpr   int HVVIX_PVSRATE_SR_OFFSET = 0;
        constexpr   int HVVIX_PVSRATE_SR_RESET = 0x19;
        // Definitions for Big_Address_rev0::HVVIX_PVCHCTL
        constexpr  XDB::REG_ADDR_TYPE HVVIX_PVCHCTL = 0xb2;
        constexpr   XDB::REG_MASK_TYPE HVVIX_PVCHCTL_ST_MBUSY = 0x200;
        constexpr   int HVVIX_PVCHCTL_ST_MBUSY_OFFSET = 9;
        constexpr   int HVVIX_PVCHCTL_ST_MBUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_PVCHCTL_ST_EXTBUSY = 0x100;
        constexpr   int HVVIX_PVCHCTL_ST_EXTBUSY_OFFSET = 8;
        constexpr   int HVVIX_PVCHCTL_ST_EXTBUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_PVCHCTL_STRT = 0x80;
        constexpr   int HVVIX_PVCHCTL_STRT_OFFSET = 7;
        constexpr   int HVVIX_PVCHCTL_STRT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_PVCHCTL_ET_WE = 0x40;
        constexpr   int HVVIX_PVCHCTL_ET_WE_OFFSET = 6;
        constexpr   XDB::REG_MASK_TYPE HVVIX_PVCHCTL_ET = 0x20;
        constexpr   int HVVIX_PVCHCTL_ET_OFFSET = 5;
        constexpr   int HVVIX_PVCHCTL_ET_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE HVVIX_PVCHCTL_ADCCR_WE = 0x10;
        constexpr   int HVVIX_PVCHCTL_ADCCR_WE_OFFSET = 4;
        constexpr   XDB::REG_MASK_TYPE HVVIX_PVCHCTL_ADCCR = 0xf;
        constexpr   int HVVIX_PVCHCTL_ADCCR_OFFSET = 0;
        constexpr   int HVVIX_PVCHCTL_ADCCR_RESET = 0x4;
        // Definitions for Big_Address_rev0::HVVIX_PVCHSHI
        constexpr  XDB::REG_ADDR_TYPE HVVIX_PVCHSHI = 0xb7;
        constexpr   XDB::REG_MASK_TYPE HVVIX_PVCHSHI_DAT = 0xffff;
        constexpr   int HVVIX_PVCHSHI_DAT_OFFSET = 0;
        constexpr   int HVVIX_PVCHSHI_DAT_RESET = 0x0;
        // Definitions for Big_Address_rev0::HVVIX_TPT
        constexpr  XDB::REG_ADDR_TYPE HVVIX_TPT = 0xb8;
        constexpr   XDB::REG_MASK_TYPE HVVIX_TPT_TPT = 0xff;
        constexpr   int HVVIX_TPT_TPT_OFFSET = 0;
        constexpr   int HVVIX_TPT_TPT_RESET = 0x0;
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
        constexpr  XDB::REG_ADDR_TYPE PAR_FIFO_RESULT_3 = 0x1a;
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
            XDB::RegisterTable &myRegs = tbl->addLevel("HVVI");
            // Module Big_Address
            myRegs.add(new XDB::RegisterInfo("ADC_DIAGNOSTICS", ADC_DIAGNOSTICS, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("AVERAGE_NUMBER", AVERAGE_NUMBER, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BAND_WIDTH_CH_1", BAND_WIDTH_CH_1, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("BAND_WIDTH_CH_2", BAND_WIDTH_CH_2, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("BAND_WIDTH_CH_4", BAND_WIDTH_CH_4, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("BAND_WIDTH_CH_5", BAND_WIDTH_CH_5, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("BAND_WIDTH_CH_6", BAND_WIDTH_CH_6, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("BAND_WIDTH_CH_7", BAND_WIDTH_CH_7, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("BAND_WIDTH_CH_8", BAND_WIDTH_CH_8, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("BCNT_L", BCNT_L, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_FPGA_REV", BI_FPGA_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BOARD_CS", BOARD_CS, 0, 0xffd7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(BOARD_CS_BR), static_cast<unsigned int>(BOARD_CS_BR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BOARD_ID", BOARD_ID, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CLAMP_ALARM_BITS", CLAMP_ALARM_BITS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("CLAMP_DAC_DATA_12", CLAMP_DAC_DATA_12, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CLAMP_DAC_DATA_12_REG_SELECT), static_cast<unsigned int>(CLAMP_DAC_DATA_12_REG_SELECT),
                           "W", static_cast<unsigned int>(CLAMP_DAC_DATA_12_DATA), static_cast<unsigned int>(CLAMP_DAC_DATA_12_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CLAMP_DAC_DATA_34", CLAMP_DAC_DATA_34, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CLAMP_DAC_DATA_34_REG_SELECT), static_cast<unsigned int>(CLAMP_DAC_DATA_34_REG_SELECT),
                           "W", static_cast<unsigned int>(CLAMP_DAC_DATA_34_DATA), static_cast<unsigned int>(CLAMP_DAC_DATA_34_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CLAMP_DAC_DATA_56", CLAMP_DAC_DATA_56, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CLAMP_DAC_DATA_56_REG_SELECT), static_cast<unsigned int>(CLAMP_DAC_DATA_56_REG_SELECT),
                           "W", static_cast<unsigned int>(CLAMP_DAC_DATA_56_DATA), static_cast<unsigned int>(CLAMP_DAC_DATA_56_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CLAMP_DAC_DATA_78", CLAMP_DAC_DATA_78, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CLAMP_DAC_DATA_78_REG_SELECT), static_cast<unsigned int>(CLAMP_DAC_DATA_78_REG_SELECT),
                           "W", static_cast<unsigned int>(CLAMP_DAC_DATA_78_DATA), static_cast<unsigned int>(CLAMP_DAC_DATA_78_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CMR_DAC_CH_1", CMR_DAC_CH_1, 0, 0xfff0),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CMR_DAC_CH_1_DATA), static_cast<unsigned int>(CMR_DAC_CH_1_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CMR_DAC_CH_2", CMR_DAC_CH_2, 0, 0xfff0),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CMR_DAC_CH_2_DATA), static_cast<unsigned int>(CMR_DAC_CH_2_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CMR_DAC_CH_3", CMR_DAC_CH_3, 0, 0xfff0),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CMR_DAC_CH_3_DATA), static_cast<unsigned int>(CMR_DAC_CH_3_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CMR_DAC_CH_4", CMR_DAC_CH_4, 0, 0xfff0),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CMR_DAC_CH_4_DATA), static_cast<unsigned int>(CMR_DAC_CH_4_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CMR_DAC_CH_5", CMR_DAC_CH_5, 0, 0xfff0),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CMR_DAC_CH_5_DATA), static_cast<unsigned int>(CMR_DAC_CH_5_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CMR_DAC_CH_6", CMR_DAC_CH_6, 0, 0xfff0),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CMR_DAC_CH_6_DATA), static_cast<unsigned int>(CMR_DAC_CH_6_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CMR_DAC_CH_7", CMR_DAC_CH_7, 0, 0xfff0),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CMR_DAC_CH_7_DATA), static_cast<unsigned int>(CMR_DAC_CH_7_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CMR_DAC_CH_8", CMR_DAC_CH_8, 0, 0xfff0),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CMR_DAC_CH_8_DATA), static_cast<unsigned int>(CMR_DAC_CH_8_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CPU_GATE_OFF", CPU_GATE_OFF, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CPU_GATE_OFF_G_OFF), static_cast<unsigned int>(CPU_GATE_OFF_G_OFF), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("CPU_GATE_ON", CPU_GATE_ON, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(CPU_GATE_ON_G_ON), static_cast<unsigned int>(CPU_GATE_ON_G_ON), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DATA_ACQUISITION_I", DATA_ACQUISITION_I, 0, 0xdf1f));
            myRegs.add(new XDB::RegisterInfo("DATA_ACQUISITION_II", DATA_ACQUISITION_II, 0, 0xf07));
            myRegs.add(new XDB::RegisterInfo("DELAY_VALUE", DELAY_VALUE, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("DIFF_MEAS_CMR_DAC", DIFF_MEAS_CMR_DAC, 0, 0xfff0),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DIFF_MEAS_CMR_DAC_DATA), static_cast<unsigned int>(DIFF_MEAS_CMR_DAC_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("DIFF_MEAS_SPARE_DAC", DIFF_MEAS_SPARE_DAC, 0, 0xfff0),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(DIFF_MEAS_SPARE_DAC_DATA), static_cast<unsigned int>(DIFF_MEAS_SPARE_DAC_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("EEPROM", EEPROM, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(EEPROM_EE_CLOCK), static_cast<unsigned int>(EEPROM_EE_CLOCK),
                           "W", static_cast<unsigned int>(EEPROM_EE_WRITE_DATA), static_cast<unsigned int>(EEPROM_EE_WRITE_DATA), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("FIFO_READ", FIFO_READ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("FORCE_DAC_EVEN_CH_1", FORCE_DAC_EVEN_CH_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FORCE_DAC_EVEN_CH_2", FORCE_DAC_EVEN_CH_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FORCE_DAC_EVEN_CH_3", FORCE_DAC_EVEN_CH_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FORCE_DAC_EVEN_CH_4", FORCE_DAC_EVEN_CH_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FORCE_DAC_EVEN_CH_5", FORCE_DAC_EVEN_CH_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FORCE_DAC_EVEN_CH_6", FORCE_DAC_EVEN_CH_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FORCE_DAC_EVEN_CH_7", FORCE_DAC_EVEN_CH_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FORCE_DAC_EVEN_CH_8", FORCE_DAC_EVEN_CH_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("FORCE_MODE_CH_1", FORCE_MODE_CH_1, 0, 0x870f));
            myRegs.add(new XDB::RegisterInfo("FORCE_MODE_CH_2", FORCE_MODE_CH_2, 0, 0x870f));
            myRegs.add(new XDB::RegisterInfo("FORCE_MODE_CH_3", FORCE_MODE_CH_3, 0, 0x870f));
            myRegs.add(new XDB::RegisterInfo("FORCE_MODE_CH_4", FORCE_MODE_CH_4, 0, 0x870f));
            myRegs.add(new XDB::RegisterInfo("FORCE_MODE_CH_5", FORCE_MODE_CH_5, 0, 0x870f));
            myRegs.add(new XDB::RegisterInfo("FORCE_MODE_CH_6", FORCE_MODE_CH_6, 0, 0x870f));
            myRegs.add(new XDB::RegisterInfo("FORCE_MODE_CH_7", FORCE_MODE_CH_7, 0, 0x870f));
            myRegs.add(new XDB::RegisterInfo("FORCE_MODE_CH_8", FORCE_MODE_CH_8, 0, 0x870f));
            myRegs.add(new XDB::RegisterInfo("GATE_CONTROL", GATE_CONTROL, 0, 0xff0f));
            myRegs.add(new XDB::RegisterInfo("GATE_OFF_MODE_CH_1", GATE_OFF_MODE_CH_1, 0, 0x37));
            myRegs.add(new XDB::RegisterInfo("GATE_OFF_MODE_CH_2", GATE_OFF_MODE_CH_2, 0, 0x37));
            myRegs.add(new XDB::RegisterInfo("GATE_OFF_MODE_CH_3", GATE_OFF_MODE_CH_3, 0, 0x37));
            myRegs.add(new XDB::RegisterInfo("GATE_OFF_MODE_CH_4", GATE_OFF_MODE_CH_4, 0, 0x37));
            myRegs.add(new XDB::RegisterInfo("GATE_OFF_MODE_CH_5", GATE_OFF_MODE_CH_5, 0, 0x37));
            myRegs.add(new XDB::RegisterInfo("GATE_OFF_MODE_CH_6", GATE_OFF_MODE_CH_6, 0, 0x37));
            myRegs.add(new XDB::RegisterInfo("GATE_OFF_MODE_CH_7", GATE_OFF_MODE_CH_7, 0, 0x37));
            myRegs.add(new XDB::RegisterInfo("GATE_OFF_MODE_CH_8", GATE_OFF_MODE_CH_8, 0, 0x37));
            myRegs.add(new XDB::RegisterInfo("GATE_ON_TIME_HI", GATE_ON_TIME_HI, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("GATE_ON_TIME_LO", GATE_ON_TIME_LO, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("GT_OFF_DAC_ODD_CH_1", GT_OFF_DAC_ODD_CH_1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("GT_OFF_DAC_ODD_CH_2", GT_OFF_DAC_ODD_CH_2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("GT_OFF_DAC_ODD_CH_3", GT_OFF_DAC_ODD_CH_3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("GT_OFF_DAC_ODD_CH_4", GT_OFF_DAC_ODD_CH_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("GT_OFF_DAC_ODD_CH_5", GT_OFF_DAC_ODD_CH_5, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("GT_OFF_DAC_ODD_CH_6", GT_OFF_DAC_ODD_CH_6, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("GT_OFF_DAC_ODD_CH_7", GT_OFF_DAC_ODD_CH_7, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("GT_OFF_DAC_ODD_CH_8", GT_OFF_DAC_ODD_CH_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("HVVIX_COOLCRG", HVVIX_COOLCRG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("HVVIX_MADC_CMD", HVVIX_MADC_CMD, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("HVVIX_MADC_MODE", HVVIX_MADC_MODE, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("HVVIX_MIZERO", HVVIX_MIZERO, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("HVVIX_MMEM_SEL", HVVIX_MMEM_SEL, 0, 0xc01f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(HVVIX_MMEM_SEL_FIFIO_RST), static_cast<unsigned int>(HVVIX_MMEM_SEL_FIFIO_RST), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HVVIX_MPWRTHR", HVVIX_MPWRTHR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("HVVIX_MVZERO", HVVIX_MVZERO, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("HVVIX_PVCHCTL", HVVIX_PVCHCTL, 0, 0xff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(HVVIX_PVCHCTL_STRT), static_cast<unsigned int>(HVVIX_PVCHCTL_STRT),
                           "WE", static_cast<unsigned int>(HVVIX_PVCHCTL_ET_WE), static_cast<unsigned int>(HVVIX_PVCHCTL_ET),
                           "WE", static_cast<unsigned int>(HVVIX_PVCHCTL_ADCCR_WE), static_cast<unsigned int>(HVVIX_PVCHCTL_ADCCR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HVVIX_PVCHSHI", HVVIX_PVCHSHI, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("HVVIX_PVSRATE", HVVIX_PVSRATE, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("HVVIX_TPT", HVVIX_TPT, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("HVVIX_TR_CTL1", HVVIX_TR_CTL1, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(HVVIX_TR_CTL1_WE), static_cast<unsigned int>(HVVIX_TR_CTL1_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HVVIX_TR_CTL2", HVVIX_TR_CTL2, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(HVVIX_TR_CTL2_WE), static_cast<unsigned int>(HVVIX_TR_CTL2_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HVVIX_TR_CTL3", HVVIX_TR_CTL3, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(HVVIX_TR_CTL3_WE), static_cast<unsigned int>(HVVIX_TR_CTL3_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HVVIX_TR_CTL4", HVVIX_TR_CTL4, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(HVVIX_TR_CTL4_WE), static_cast<unsigned int>(HVVIX_TR_CTL4_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HVVIX_TR_CTL5", HVVIX_TR_CTL5, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(HVVIX_TR_CTL5_WE), static_cast<unsigned int>(HVVIX_TR_CTL5_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HVVIX_TR_CTL6", HVVIX_TR_CTL6, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(HVVIX_TR_CTL6_WE), static_cast<unsigned int>(HVVIX_TR_CTL6_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HVVIX_TR_CTL7", HVVIX_TR_CTL7, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(HVVIX_TR_CTL7_WE), static_cast<unsigned int>(HVVIX_TR_CTL7_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HVVIX_TR_CTL8", HVVIX_TR_CTL8, 0, 0x3f),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(HVVIX_TR_CTL8_WE), static_cast<unsigned int>(HVVIX_TR_CTL8_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HVVIX_TR_DCTL", HVVIX_TR_DCTL, 0, 0x61ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(HVVIX_TR_DCTL_DAC_RST), static_cast<unsigned int>(HVVIX_TR_DCTL_DAC_RST),
                           "RC", static_cast<unsigned int>(HVVIX_TR_DCTL_DAC_FIFO_OVF), static_cast<unsigned int>(HVVIX_TR_DCTL_DAC_FIFO_OVF),
                           "W", static_cast<unsigned int>(HVVIX_TR_DCTL_WE), static_cast<unsigned int>(HVVIX_TR_DCTL_WE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("HVVIX_TR_DDAT", HVVIX_TR_DDAT, 0, 0xffff));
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
            myRegs.add(new XDB::RegisterInfo("RAIL120_CONTROL", RAIL120_CONTROL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("RELAY_CAL_MOD", RELAY_CAL_MOD, 0, 0xff9a));
            myRegs.add(new XDB::RegisterInfo("RELAY_FS", RELAY_FS, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("SAMPLE_COUNT", SAMPLE_COUNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("STEP_BUS_CS", STEP_BUS_CS, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("WATCHDOG_RESET_N", WATCHDOG_RESET_N, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("WATCHDOG_SM_1", WATCHDOG_SM_1, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("WATCHDOG_SM_2", WATCHDOG_SM_2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("WATCHDOG_SM_3", WATCHDOG_SM_3, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("WATCHDOG_SM_4", WATCHDOG_SM_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("WATCHDOG_SM_5", WATCHDOG_SM_5, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("WATCHDOG_SM_6", WATCHDOG_SM_6, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("WATCHDOG_SM_7", WATCHDOG_SM_7, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("WATCHDOG_SM_8", WATCHDOG_SM_8, 0, 0x0));
        }
#endif // INSTALL_REGTABLE
      } // End HVVI

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        HVVI::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace BIG
  } // namespace XSeries_HVVI
} // namespace LTXC

#endif   // end of file
