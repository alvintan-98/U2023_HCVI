#if !defined(_DMD_VIS16_H_)
#define _DMD_VIS16_H_

#include "testerbus/xdb/RegTypes.h"

namespace LTXC {
  namespace DMD_VIS16 {
    namespace DMD {
      namespace VIS16_BI { 
     // Begin Module Cal
        // Definitions for Cal_Cal::BI_CALS_DMM_RLYS
        constexpr  XDB::REG_ADDR_TYPE BI_CALS_DMM_RLYS = 0x44;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_GUARD_LO = 0x1;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_GUARD_LO_OFFSET = 0;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_GUARD_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_SENSE_LO = 0x2;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_SENSE_LO_OFFSET = 1;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_SENSE_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_FORCE_LO = 0x4;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_FORCE_LO_OFFSET = 2;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_FORCE_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_FORCE_HI = 0x8;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_FORCE_HI_OFFSET = 3;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_FORCE_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_SENSE_HI = 0x10;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_SENSE_HI_OFFSET = 4;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_SENSE_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_GUARD_HI = 0x20;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_GUARD_HI_OFFSET = 5;
        constexpr   int BI_CALS_DMM_RLYS_BI_CALS_DMM_RLYS_GUARD_HI_RESET = 0x0;
        // Definitions for Cal_Cal::BI_CALS_CAL_RLYS
        constexpr  XDB::REG_ADDR_TYPE BI_CALS_CAL_RLYS = 0x48;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_FORCE_LO = 0x1;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_FORCE_LO_OFFSET = 0;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_FORCE_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_SENSE_LO = 0x2;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_SENSE_LO_OFFSET = 1;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_SENSE_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_SENSE_HI = 0x4;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_SENSE_HI_OFFSET = 2;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_SENSE_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_FORCE_HI = 0x8;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_FORCE_HI_OFFSET = 3;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_FORCE_HI_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_KELVIN_LO = 0x10;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_KELVIN_LO_OFFSET = 4;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_KELVIN_LO_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_KELVIN_HI = 0x20;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_KELVIN_HI_OFFSET = 5;
        constexpr   int BI_CALS_CAL_RLYS_BI_CALS_CAL_RLYS_KELVIN_HI_RESET = 0x0;
        // Definitions for Cal_Cal::BI_CAL_EEPROM_MODE
        constexpr  XDB::REG_ADDR_TYPE BI_CAL_EEPROM_MODE = 0x50;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_EEPROM_MODE_BI_CAL_EEPROM_MODE_WR = 0x1;
        constexpr   int BI_CAL_EEPROM_MODE_BI_CAL_EEPROM_MODE_WR_OFFSET = 0;
        constexpr   int BI_CAL_EEPROM_MODE_BI_CAL_EEPROM_MODE_WR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_EEPROM_MODE_BI_CAL_EEPROM_MODE_RD = 0x2;
        constexpr   int BI_CAL_EEPROM_MODE_BI_CAL_EEPROM_MODE_RD_OFFSET = 1;
        constexpr   int BI_CAL_EEPROM_MODE_BI_CAL_EEPROM_MODE_RD_RESET = 0x0;
        // Definitions for Cal_Cal::BI_CAL_EEPROM_ADDR
        constexpr  XDB::REG_ADDR_TYPE BI_CAL_EEPROM_ADDR = 0x54;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_EEPROM_ADDR_BI_CAL_EEPROM_ADDR = 0xfff;
        constexpr   int BI_CAL_EEPROM_ADDR_BI_CAL_EEPROM_ADDR_OFFSET = 0;
        constexpr   int BI_CAL_EEPROM_ADDR_BI_CAL_EEPROM_ADDR_RESET = 0x0;
        // Definitions for Cal_Cal::BI_CAL_EEPROM_DATA
        constexpr  XDB::REG_ADDR_TYPE BI_CAL_EEPROM_DATA = 0x58;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_EEPROM_DATA_BI_CAL_EEPROM_DATA = 0xffff;
        constexpr   int BI_CAL_EEPROM_DATA_BI_CAL_EEPROM_DATA_OFFSET = 0;
        constexpr   int BI_CAL_EEPROM_DATA_BI_CAL_EEPROM_DATA_RESET = 0x0;
        // Definitions for Cal_Cal::BI_CAL_EEPROM_STATUS
        constexpr  XDB::REG_ADDR_TYPE BI_CAL_EEPROM_STATUS = 0x5c;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WIP = 0x1;
        constexpr   int BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WIP_OFFSET = 0;
        constexpr   int BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WIP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WEL = 0x2;
        constexpr   int BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WEL_OFFSET = 1;
        constexpr   int BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_BL0 = 0x4;
        constexpr   int BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_BL0_OFFSET = 2;
        constexpr   int BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_BL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_BL1 = 0x8;
        constexpr   int BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_BL1_OFFSET = 3;
        constexpr   int BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_BL1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WPEN = 0x80;
        constexpr   int BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WPEN_OFFSET = 7;
        constexpr   int BI_CAL_EEPROM_STATUS_BI_CAL_EEPROM_STATUS_WPEN_RESET = 0x0;
      // End Module Cal
      // Begin Module Debug
        // Definitions for Debug_Debug::BI_REG_TEST
        constexpr  XDB::REG_ADDR_TYPE BI_REG_TEST = 0x38;
        constexpr   XDB::REG_MASK_TYPE BI_REG_TEST_BI_REG_TEST = 0xffffffff;
        constexpr   int BI_REG_TEST_BI_REG_TEST_OFFSET = 0;
        constexpr   int BI_REG_TEST_BI_REG_TEST_RESET = 0x0;
        // Definitions for Debug_Debug::BI_PCB_ID
        constexpr  XDB::REG_ADDR_TYPE BI_PCB_ID = 0x6c;
        constexpr   XDB::REG_MASK_TYPE BI_PCB_ID_BI_PCB_ID = 0x7;
        constexpr   int BI_PCB_ID_BI_PCB_ID_OFFSET = 0;
        constexpr   int BI_PCB_ID_BI_PCB_ID_RESET = 0x0;
        // Definitions for Debug_Debug::BI_SERBUS_TX_CNT
        constexpr  XDB::REG_ADDR_TYPE BI_SERBUS_TX_CNT = 0xe0;
        constexpr   XDB::REG_MASK_TYPE BI_SERBUS_TX_CNT_BI_SERBUS_TX_CNT = 0xffff;
        constexpr   int BI_SERBUS_TX_CNT_BI_SERBUS_TX_CNT_OFFSET = 0;
        constexpr   int BI_SERBUS_TX_CNT_BI_SERBUS_TX_CNT_RESET = 0x0;
        // Definitions for Debug_Debug::BI_SERBUS_RX_CNT
        constexpr  XDB::REG_ADDR_TYPE BI_SERBUS_RX_CNT = 0xe4;
        constexpr   XDB::REG_MASK_TYPE BI_SERBUS_RX_CNT_BI_SERBUS_RX_CNT = 0xffff;
        constexpr   int BI_SERBUS_RX_CNT_BI_SERBUS_RX_CNT_OFFSET = 0;
        constexpr   int BI_SERBUS_RX_CNT_BI_SERBUS_RX_CNT_RESET = 0x0;
        // Definitions for Debug_Debug::BI_SERBUS_ERR_CNT
        constexpr  XDB::REG_ADDR_TYPE BI_SERBUS_ERR_CNT = 0xe8;
        constexpr   XDB::REG_MASK_TYPE BI_SERBUS_ERR_CNT_BI_SERBUS_ERR_CNT = 0xffff;
        constexpr   int BI_SERBUS_ERR_CNT_BI_SERBUS_ERR_CNT_OFFSET = 0;
        constexpr   int BI_SERBUS_ERR_CNT_BI_SERBUS_ERR_CNT_RESET = 0x0;
        // Definitions for Debug_Debug::BI_CLK_SHIFT_TEST
        constexpr  XDB::REG_ADDR_TYPE BI_CLK_SHIFT_TEST = 0xf4;
        constexpr   XDB::REG_MASK_TYPE BI_CLK_SHIFT_TEST_BI_CLK_SHIFT_TEST = 0xffffffff;
        constexpr   int BI_CLK_SHIFT_TEST_BI_CLK_SHIFT_TEST_OFFSET = 0;
        constexpr   int BI_CLK_SHIFT_TEST_BI_CLK_SHIFT_TEST_RESET = 0x0;
        // Definitions for Debug_Debug::BI_CLK_COUNT_TEST
        constexpr  XDB::REG_ADDR_TYPE BI_CLK_COUNT_TEST = 0xf8;
        constexpr   XDB::REG_MASK_TYPE BI_CLK_COUNT_TEST_BI_CLK_COUNT_TEST = 0xffffffff;
        constexpr   int BI_CLK_COUNT_TEST_BI_CLK_COUNT_TEST_OFFSET = 0;
        constexpr   int BI_CLK_COUNT_TEST_BI_CLK_COUNT_TEST_RESET = 0x0;
        // Definitions for Debug_Debug::BI_PIN_TEST
        constexpr  XDB::REG_ADDR_TYPE BI_PIN_TEST = 0xfc;
        constexpr   XDB::REG_MASK_TYPE BI_PIN_TEST_BI_PIN_TEST = 0xf;
        constexpr   int BI_PIN_TEST_BI_PIN_TEST_OFFSET = 0;
        constexpr   int BI_PIN_TEST_BI_PIN_TEST_RESET = 0x0;
        // Definitions for Debug_Debug::BI_TRIG_RSFF_RB
        constexpr  XDB::REG_ADDR_TYPE BI_TRIG_RSFF_RB = 0xa0c;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_IN_DIRECT = 0xff;
        constexpr   int BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_IN_DIRECT_OFFSET = 0;
        constexpr   int BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_IN_DIRECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_OUT_DIRECT = 0xff00;
        constexpr   int BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_OUT_DIRECT_OFFSET = 8;
        constexpr   int BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_OUT_DIRECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_IN_PULSE = 0xff0000;
        constexpr   int BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_IN_PULSE_OFFSET = 16;
        constexpr   int BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_IN_PULSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_OUT_PULSE = 0xff000000;
        constexpr   int BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_OUT_PULSE_OFFSET = 24;
        constexpr   int BI_TRIG_RSFF_RB_BI_TRIG_BP_RSFF_OUT_PULSE_RESET = 0x0;
        // Definitions for Debug_Debug::BI_TRIG_CNT_RB
        constexpr  XDB::REG_ADDR_TYPE BI_TRIG_CNT_RB = 0xa10;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_CNT_RB_BI_TRIG_CNT_RB_TX = 0xffff;
        constexpr   int BI_TRIG_CNT_RB_BI_TRIG_CNT_RB_TX_OFFSET = 0;
        constexpr   int BI_TRIG_CNT_RB_BI_TRIG_CNT_RB_TX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_CNT_RB_BI_TRIG_CNT_RB_RX = 0xffff0000;
        constexpr   int BI_TRIG_CNT_RB_BI_TRIG_CNT_RB_RX_OFFSET = 16;
        constexpr   int BI_TRIG_CNT_RB_BI_TRIG_CNT_RB_RX_RESET = 0x0;
      // End Module Debug
      // Begin Module JTAG
        // Definitions for JTAG_JTAG::BI_JTAG_CSR
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_CSR = 0x200;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_CSR_BI_JTAG_CSR_WAIT = 0x1;
        constexpr   int BI_JTAG_CSR_BI_JTAG_CSR_WAIT_OFFSET = 0;
        constexpr   int BI_JTAG_CSR_BI_JTAG_CSR_WAIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_CSR_BI_JTAG_CSR_TX = 0x2;
        constexpr   int BI_JTAG_CSR_BI_JTAG_CSR_TX_OFFSET = 1;
        constexpr   int BI_JTAG_CSR_BI_JTAG_CSR_TX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_CSR_BI_JTAG_CSR_EOT = 0x4;
        constexpr   int BI_JTAG_CSR_BI_JTAG_CSR_EOT_OFFSET = 2;
        constexpr   int BI_JTAG_CSR_BI_JTAG_CSR_EOT_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_BIT_CNT
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_BIT_CNT = 0x204;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_BIT_CNT_BI_JTAG_BIT_CNT = 0xffff;
        constexpr   int BI_JTAG_BIT_CNT_BI_JTAG_BIT_CNT_OFFSET = 0;
        constexpr   int BI_JTAG_BIT_CNT_BI_JTAG_BIT_CNT_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_TMS
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_TMS = 0x208;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_TMS_BI_JTAG_TMS = 0xffff;
        constexpr   int BI_JTAG_TMS_BI_JTAG_TMS_OFFSET = 0;
        constexpr   int BI_JTAG_TMS_BI_JTAG_TMS_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_TDI
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_TDI = 0x20c;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_TDI_BI_JTAG_TDI = 0xffff;
        constexpr   int BI_JTAG_TDI_BI_JTAG_TDI_OFFSET = 0;
        constexpr   int BI_JTAG_TDI_BI_JTAG_TDI_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_TDO
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_TDO = 0x210;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_TDO_BI_JTAG_TDO = 0xffff;
        constexpr   int BI_JTAG_TDO_BI_JTAG_TDO_OFFSET = 0;
        constexpr   int BI_JTAG_TDO_BI_JTAG_TDO_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_TCK
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_TCK = 0x214;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_TCK_BI_JTAG_TCK = 0xffff;
        constexpr   int BI_JTAG_TCK_BI_JTAG_TCK_OFFSET = 0;
        constexpr   int BI_JTAG_TCK_BI_JTAG_TCK_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_DIR
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_DIR = 0x218;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_DIR_BI_JTAG_DIR = 0x1;
        constexpr   int BI_JTAG_DIR_BI_JTAG_DIR_OFFSET = 0;
        constexpr   int BI_JTAG_DIR_BI_JTAG_DIR_RESET = 0x0;
        // Definitions for JTAG_JTAG::BI_JTAG_BITCNT
        constexpr  XDB::REG_ADDR_TYPE BI_JTAG_BITCNT = 0x21c;
        constexpr   XDB::REG_MASK_TYPE BI_JTAG_BITCNT_BI_JTAG_BITCNT = 0x3fff;
        constexpr   int BI_JTAG_BITCNT_BI_JTAG_BITCNT_OFFSET = 0;
        constexpr   int BI_JTAG_BITCNT_BI_JTAG_BITCNT_RESET = 0x0;
      // End Module JTAG
      // Begin Module Status
        // Definitions for Status_Status::BI_ALARM
        constexpr  XDB::REG_ADDR_TYPE BI_ALARM = 0x80;
        constexpr   XDB::REG_MASK_TYPE BI_ALARM_BI_ALARM = 0xff;
        constexpr   int BI_ALARM_BI_ALARM_OFFSET = 0;
        constexpr   int BI_ALARM_BI_ALARM_RESET = 0x0;
        // Definitions for Status_Status::BI_STORED_ALARM
        constexpr  XDB::REG_ADDR_TYPE BI_STORED_ALARM = 0x84;
        constexpr   XDB::REG_MASK_TYPE BI_STORED_ALARM_BI_STORED_ALARM = 0x7;
        constexpr   int BI_STORED_ALARM_BI_STORED_ALARM_OFFSET = 0;
        constexpr   int BI_STORED_ALARM_BI_STORED_ALARM_RESET = 0x0;
        // Definitions for Status_Status::BI_SUM_ALARM_EN
        constexpr  XDB::REG_ADDR_TYPE BI_SUM_ALARM_EN = 0x88;
        constexpr   XDB::REG_MASK_TYPE BI_SUM_ALARM_EN_BI_SUM_ALARM_EN = 0x7;
        constexpr   int BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_OFFSET = 0;
        constexpr   int BI_SUM_ALARM_EN_BI_SUM_ALARM_EN_RESET = 0x0;
        // Definitions for Status_Status::BI_STORE_ALARM_EN
        constexpr  XDB::REG_ADDR_TYPE BI_STORE_ALARM_EN = 0x90;
        constexpr   XDB::REG_MASK_TYPE BI_STORE_ALARM_EN_BI_STORE_ALARM_EN = 0x7;
        constexpr   int BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_OFFSET = 0;
        constexpr   int BI_STORE_ALARM_EN_BI_STORE_ALARM_EN_RESET = 0x0;
        // Definitions for Status_Status::BI_ALARM_CLEAR
        constexpr  XDB::REG_ADDR_TYPE BI_ALARM_CLEAR = 0x94;
        constexpr   XDB::REG_MASK_TYPE BI_ALARM_CLEAR_BI_ALARM_CLEAR = 0x1;
        constexpr   int BI_ALARM_CLEAR_BI_ALARM_CLEAR_OFFSET = 0;
        constexpr   int BI_ALARM_CLEAR_BI_ALARM_CLEAR_RESET = 0x0;
        // Definitions for Status_Status::BI_ALARM_CLEAR2
        constexpr  XDB::REG_ADDR_TYPE BI_ALARM_CLEAR2 = 0x98;
        constexpr   XDB::REG_MASK_TYPE BI_ALARM_CLEAR2_BI_ALARM_CLEAR2 = 0x1;
        constexpr   int BI_ALARM_CLEAR2_BI_ALARM_CLEAR2_OFFSET = 0;
        constexpr   int BI_ALARM_CLEAR2_BI_ALARM_CLEAR2_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP1_SENSOR
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP1_SENSOR = 0x100;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP1_SENSOR_BI_TEMP1_SENSOR = 0xff80;
        constexpr   int BI_TEMP1_SENSOR_BI_TEMP1_SENSOR_OFFSET = 7;
        constexpr   int BI_TEMP1_SENSOR_BI_TEMP1_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP1_CFG
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP1_CFG = 0x104;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP1_CFG_BI_TEMP1_CFG = 0xff;
        constexpr   int BI_TEMP1_CFG_BI_TEMP1_CFG_OFFSET = 0;
        constexpr   int BI_TEMP1_CFG_BI_TEMP1_CFG_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP1_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP1_LOW_LIMIT = 0x108;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP1_LOW_LIMIT_BI_TEMP1_LOW_LIMIT = 0xff80;
        constexpr   int BI_TEMP1_LOW_LIMIT_BI_TEMP1_LOW_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP1_LOW_LIMIT_BI_TEMP1_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP1_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP1_HIGH_LIMIT = 0x10c;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP1_HIGH_LIMIT_BI_TEMP1_HIGH_LIMIT = 0xff80;
        constexpr   int BI_TEMP1_HIGH_LIMIT_BI_TEMP1_HIGH_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP1_HIGH_LIMIT_BI_TEMP1_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP2_SENSOR
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP2_SENSOR = 0x110;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP2_SENSOR_BI_TEMP2_SENSOR = 0xff80;
        constexpr   int BI_TEMP2_SENSOR_BI_TEMP2_SENSOR_OFFSET = 7;
        constexpr   int BI_TEMP2_SENSOR_BI_TEMP2_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP2_CFG
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP2_CFG = 0x114;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP2_CFG_BI_TEMP2_CFG = 0xff;
        constexpr   int BI_TEMP2_CFG_BI_TEMP2_CFG_OFFSET = 0;
        constexpr   int BI_TEMP2_CFG_BI_TEMP2_CFG_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP2_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP2_LOW_LIMIT = 0x118;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP2_LOW_LIMIT_BI_TEMP2_LOW_LIMIT = 0xff80;
        constexpr   int BI_TEMP2_LOW_LIMIT_BI_TEMP2_LOW_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP2_LOW_LIMIT_BI_TEMP2_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP2_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP2_HIGH_LIMIT = 0x11c;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP2_HIGH_LIMIT_BI_TEMP2_HIGH_LIMIT = 0xff80;
        constexpr   int BI_TEMP2_HIGH_LIMIT_BI_TEMP2_HIGH_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP2_HIGH_LIMIT_BI_TEMP2_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP3_SENSOR
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP3_SENSOR = 0x120;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP3_SENSOR_BI_TEMP3_SENSOR = 0xff80;
        constexpr   int BI_TEMP3_SENSOR_BI_TEMP3_SENSOR_OFFSET = 7;
        constexpr   int BI_TEMP3_SENSOR_BI_TEMP3_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP3_CFG
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP3_CFG = 0x124;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP3_CFG_BI_TEMP3_CFG = 0xff;
        constexpr   int BI_TEMP3_CFG_BI_TEMP3_CFG_OFFSET = 0;
        constexpr   int BI_TEMP3_CFG_BI_TEMP3_CFG_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP3_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP3_LOW_LIMIT = 0x128;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP3_LOW_LIMIT_BI_TEMP3_LOW_LIMIT = 0xff80;
        constexpr   int BI_TEMP3_LOW_LIMIT_BI_TEMP3_LOW_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP3_LOW_LIMIT_BI_TEMP3_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP3_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP3_HIGH_LIMIT = 0x12c;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP3_HIGH_LIMIT_BI_TEMP3_HIGH_LIMIT = 0xff80;
        constexpr   int BI_TEMP3_HIGH_LIMIT_BI_TEMP3_HIGH_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP3_HIGH_LIMIT_BI_TEMP3_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP4_SENSOR
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP4_SENSOR = 0x130;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP4_SENSOR_BI_TEMP4_SENSOR = 0xff80;
        constexpr   int BI_TEMP4_SENSOR_BI_TEMP4_SENSOR_OFFSET = 7;
        constexpr   int BI_TEMP4_SENSOR_BI_TEMP4_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP4_CFG
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP4_CFG = 0x134;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP4_CFG_BI_TEMP4_CFG = 0xff;
        constexpr   int BI_TEMP4_CFG_BI_TEMP4_CFG_OFFSET = 0;
        constexpr   int BI_TEMP4_CFG_BI_TEMP4_CFG_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP4_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP4_LOW_LIMIT = 0x138;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP4_LOW_LIMIT_BI_TEMP4_LOW_LIMIT = 0xff80;
        constexpr   int BI_TEMP4_LOW_LIMIT_BI_TEMP4_LOW_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP4_LOW_LIMIT_BI_TEMP4_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_TEMP4_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE BI_TEMP4_HIGH_LIMIT = 0x13c;
        constexpr   XDB::REG_MASK_TYPE BI_TEMP4_HIGH_LIMIT_BI_TEMP4_HIGH_LIMIT = 0xff80;
        constexpr   int BI_TEMP4_HIGH_LIMIT_BI_TEMP4_HIGH_LIMIT_OFFSET = 7;
        constexpr   int BI_TEMP4_HIGH_LIMIT_BI_TEMP4_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::BI_OVR_TEMP
        constexpr  XDB::REG_ADDR_TYPE BI_OVR_TEMP = 0x140;
        constexpr   XDB::REG_MASK_TYPE BI_OVR_TEMP_BI_OVR_TEMP = 0xf;
        constexpr   int BI_OVR_TEMP_BI_OVR_TEMP_OFFSET = 0;
        constexpr   int BI_OVR_TEMP_BI_OVR_TEMP_RESET = 0x0;
      // End Module Status
      // Begin Module System
        // Definitions for System_System::BI_REV
        constexpr  XDB::REG_ADDR_TYPE BI_REV = 0x30;
        constexpr   XDB::REG_MASK_TYPE BI_REV_BI_REV_REVISION = 0xff;
        constexpr   int BI_REV_BI_REV_REVISION_OFFSET = 0;
        constexpr   int BI_REV_BI_REV_REVISION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_REV_BI_REV_VERSION = 0xff00;
        constexpr   int BI_REV_BI_REV_VERSION_OFFSET = 8;
        constexpr   int BI_REV_BI_REV_VERSION_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_REV_BI_REV_TYPE = 0xff0000;
        constexpr   int BI_REV_BI_REV_TYPE_OFFSET = 16;
        constexpr   int BI_REV_BI_REV_TYPE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_REV_BI_REV_SLOT = 0xff000000;
        constexpr   int BI_REV_BI_REV_SLOT_OFFSET = 24;
        constexpr   int BI_REV_BI_REV_SLOT_RESET = 0x0;
        // Definitions for System_System::BI_PLD_VER
        constexpr  XDB::REG_ADDR_TYPE BI_PLD_VER = 0x34;
        constexpr   XDB::REG_MASK_TYPE BI_PLD_VER_BI_PLD_VER_SEL = 0xf;
        constexpr   int BI_PLD_VER_BI_PLD_VER_SEL_OFFSET = 0;
        constexpr   int BI_PLD_VER_BI_PLD_VER_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_PLD_VER_BI_PLD_VER_RB = 0xffff;
        constexpr   int BI_PLD_VER_BI_PLD_VER_RB_OFFSET = 0;
        constexpr   int BI_PLD_VER_BI_PLD_VER_RB_RESET = 0x0;
        // Definitions for System_System::BI_SUPPLY_EN
        constexpr  XDB::REG_ADDR_TYPE BI_SUPPLY_EN = 0x3c;
        constexpr   XDB::REG_MASK_TYPE BI_SUPPLY_EN_BI_SUPPLY_EN_N12 = 0x1;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_N12_OFFSET = 0;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_N12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUPPLY_EN_BI_SUPPLY_EN_N24 = 0x2;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_N24_OFFSET = 1;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_N24_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUPPLY_EN_BI_SUPPLY_EN_N36 = 0x4;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_N36_OFFSET = 2;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_N36_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUPPLY_EN_BI_SUPPLY_EN_N72 = 0x8;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_N72_OFFSET = 3;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_N72_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUPPLY_EN_BI_SUPPLY_EN_P12 = 0x10;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_P12_OFFSET = 4;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_P12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUPPLY_EN_BI_SUPPLY_EN_P24 = 0x20;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_P24_OFFSET = 5;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_P24_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUPPLY_EN_BI_SUPPLY_EN_P36 = 0x40;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_P36_OFFSET = 6;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_P36_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_SUPPLY_EN_BI_SUPPLY_EN_P72 = 0x80;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_P72_OFFSET = 7;
        constexpr   int BI_SUPPLY_EN_BI_SUPPLY_EN_P72_RESET = 0x0;
        // Definitions for System_System::BI_COVER_CLOSE_DISABLE
        constexpr  XDB::REG_ADDR_TYPE BI_COVER_CLOSE_DISABLE = 0x4c;
        constexpr   XDB::REG_MASK_TYPE BI_COVER_CLOSE_DISABLE_BI_COVER_CLOSE_DISABLE = 0x1;
        constexpr   int BI_COVER_CLOSE_DISABLE_BI_COVER_CLOSE_DISABLE_OFFSET = 0;
        constexpr   int BI_COVER_CLOSE_DISABLE_BI_COVER_CLOSE_DISABLE_RESET = 0x0;
        // Definitions for System_System::BI_PIC_CTRL
        constexpr  XDB::REG_ADDR_TYPE BI_PIC_CTRL = 0x70;
        constexpr   XDB::REG_MASK_TYPE BI_PIC_CTRL_BI_PIC_CTRL = 0x3;
        constexpr   int BI_PIC_CTRL_BI_PIC_CTRL_OFFSET = 0;
        constexpr   int BI_PIC_CTRL_BI_PIC_CTRL_RESET = 0x0;
        // Definitions for System_System::BI_RST
        constexpr  XDB::REG_ADDR_TYPE BI_RST = 0x74;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_RESET_IF = 0x1;
        constexpr   int BI_RST_BI_RST_RESET_IF_OFFSET = 0;
        constexpr   int BI_RST_BI_RST_RESET_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_INIT_REG_IF = 0x2;
        constexpr   int BI_RST_BI_RST_INIT_REG_IF_OFFSET = 1;
        constexpr   int BI_RST_BI_RST_INIT_REG_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_INIT_OPT_IF = 0x4;
        constexpr   int BI_RST_BI_RST_INIT_OPT_IF_OFFSET = 2;
        constexpr   int BI_RST_BI_RST_INIT_OPT_IF_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_WAIT_POW = 0x8;
        constexpr   int BI_RST_BI_RST_WAIT_POW_OFFSET = 3;
        constexpr   int BI_RST_BI_RST_WAIT_POW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_RESET_F = 0x10;
        constexpr   int BI_RST_BI_RST_RESET_F_OFFSET = 4;
        constexpr   int BI_RST_BI_RST_RESET_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_INIT_REG_F = 0x20;
        constexpr   int BI_RST_BI_RST_INIT_REG_F_OFFSET = 5;
        constexpr   int BI_RST_BI_RST_INIT_REG_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_INIT_OPT_F = 0x40;
        constexpr   int BI_RST_BI_RST_INIT_OPT_F_OFFSET = 6;
        constexpr   int BI_RST_BI_RST_INIT_OPT_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_RST_BI_RST_RDY = 0x80;
        constexpr   int BI_RST_BI_RST_RDY_OFFSET = 7;
        constexpr   int BI_RST_BI_RST_RDY_RESET = 0x0;
        // Definitions for System_System::BI_PLD_BUILD
        constexpr  XDB::REG_ADDR_TYPE BI_PLD_BUILD = 0xec;
        constexpr   XDB::REG_MASK_TYPE BI_PLD_BUILD_BI_PLD_BUILD = 0xffffffff;
        constexpr   int BI_PLD_BUILD_BI_PLD_BUILD_OFFSET = 0;
        constexpr   int BI_PLD_BUILD_BI_PLD_BUILD_RESET = 0x0;
        // Definitions for System_System::BI_CH_MASK
        constexpr  XDB::REG_ADDR_TYPE BI_CH_MASK = 0x3f4;
        constexpr   XDB::REG_MASK_TYPE BI_CH_MASK_BI_CH_MASK = 0xffff;
        constexpr   int BI_CH_MASK_BI_CH_MASK_OFFSET = 0;
        constexpr   int BI_CH_MASK_BI_CH_MASK_RESET = 0x0;
      // End Module System
      // Begin Module Trigger
        // Definitions for Trigger_Trigger::BI_TRIG_EXT_EN
        constexpr  XDB::REG_ADDR_TYPE BI_TRIG_EXT_EN = 0xa00;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_IN = 0xff;
        constexpr   int BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_IN_OFFSET = 0;
        constexpr   int BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_IN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_OUT = 0xff00;
        constexpr   int BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_OUT_OFFSET = 8;
        constexpr   int BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_OUT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_OUT_DRIVER = 0xff0000;
        constexpr   int BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_OUT_DRIVER_OFFSET = 16;
        constexpr   int BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_OUT_DRIVER_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_LOOPBACK = 0xff000000;
        constexpr   int BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_LOOPBACK_OFFSET = 24;
        constexpr   int BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_LOOPBACK_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_TRIG_IC_RB
        constexpr  XDB::REG_ADDR_TYPE BI_TRIG_IC_RB = 0xa04;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_IC_RB_BI_TRIG_IC_RB_IN_DIRECT = 0xff;
        constexpr   int BI_TRIG_IC_RB_BI_TRIG_IC_RB_IN_DIRECT_OFFSET = 0;
        constexpr   int BI_TRIG_IC_RB_BI_TRIG_IC_RB_IN_DIRECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_IC_RB_BI_TRIG_IC_RB_OUT_DIRECT = 0xff00;
        constexpr   int BI_TRIG_IC_RB_BI_TRIG_IC_RB_OUT_DIRECT_OFFSET = 8;
        constexpr   int BI_TRIG_IC_RB_BI_TRIG_IC_RB_OUT_DIRECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_IC_RB_BI_TRIG_IC_RB_IN_PULSE = 0xff0000;
        constexpr   int BI_TRIG_IC_RB_BI_TRIG_IC_RB_IN_PULSE_OFFSET = 16;
        constexpr   int BI_TRIG_IC_RB_BI_TRIG_IC_RB_IN_PULSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_IC_RB_BI_TRIG_IC_RB_OUT_PULSE = 0xff000000;
        constexpr   int BI_TRIG_IC_RB_BI_TRIG_IC_RB_OUT_PULSE_OFFSET = 24;
        constexpr   int BI_TRIG_IC_RB_BI_TRIG_IC_RB_OUT_PULSE_RESET = 0x0;
        // Definitions for Trigger_Trigger::BI_TRIG_BP_RB
        constexpr  XDB::REG_ADDR_TYPE BI_TRIG_BP_RB = 0xa08;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_BP_RB_BI_TRIG_BP_RB_IN_DIRECT = 0xff;
        constexpr   int BI_TRIG_BP_RB_BI_TRIG_BP_RB_IN_DIRECT_OFFSET = 0;
        constexpr   int BI_TRIG_BP_RB_BI_TRIG_BP_RB_IN_DIRECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_BP_RB_BI_TRIG_BP_RB_OUT_DIRECT = 0xff00;
        constexpr   int BI_TRIG_BP_RB_BI_TRIG_BP_RB_OUT_DIRECT_OFFSET = 8;
        constexpr   int BI_TRIG_BP_RB_BI_TRIG_BP_RB_OUT_DIRECT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_BP_RB_BI_TRIG_BP_RB_IN_PULSE = 0xff0000;
        constexpr   int BI_TRIG_BP_RB_BI_TRIG_BP_RB_IN_PULSE_OFFSET = 16;
        constexpr   int BI_TRIG_BP_RB_BI_TRIG_BP_RB_IN_PULSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE BI_TRIG_BP_RB_BI_TRIG_BP_RB_OUT_PULSE = 0xff000000;
        constexpr   int BI_TRIG_BP_RB_BI_TRIG_BP_RB_OUT_PULSE_OFFSET = 24;
        constexpr   int BI_TRIG_BP_RB_BI_TRIG_BP_RB_OUT_PULSE_RESET = 0x0;
        // End Module Trigger
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("VIS16_BI");
            // Module Cal
            myRegs.add(new XDB::RegisterInfo("BI_CALS_CAL_RLYS", BI_CALS_CAL_RLYS, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_CALS_DMM_RLYS", BI_CALS_DMM_RLYS, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("BI_CAL_EEPROM_ADDR", BI_CAL_EEPROM_ADDR, 0, 0xfff));
            myRegs.add(new XDB::RegisterInfo("BI_CAL_EEPROM_DATA", BI_CAL_EEPROM_DATA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_CAL_EEPROM_MODE", BI_CAL_EEPROM_MODE, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("BI_CAL_EEPROM_STATUS", BI_CAL_EEPROM_STATUS, 0, 0x0));
            // Module Debug
            myRegs.add(new XDB::RegisterInfo("BI_CLK_COUNT_TEST", BI_CLK_COUNT_TEST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_CLK_SHIFT_TEST", BI_CLK_SHIFT_TEST, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_PCB_ID", BI_PCB_ID, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_PIN_TEST", BI_PIN_TEST, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("BI_REG_TEST", BI_REG_TEST, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_SERBUS_ERR_CNT", BI_SERBUS_ERR_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_SERBUS_RX_CNT", BI_SERBUS_RX_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_SERBUS_TX_CNT", BI_SERBUS_TX_CNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TRIG_CNT_RB", BI_TRIG_CNT_RB, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TRIG_RSFF_RB", BI_TRIG_RSFF_RB, 0, 0x0));
            // Module JTAG
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_BITCNT", BI_JTAG_BITCNT, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_BIT_CNT", BI_JTAG_BIT_CNT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_CSR", BI_JTAG_CSR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_DIR", BI_JTAG_DIR, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_TCK", BI_JTAG_TCK, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_TDI", BI_JTAG_TDI, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_TDO", BI_JTAG_TDO, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_JTAG_TMS", BI_JTAG_TMS, 0, 0xffff));
            // Module Status
            myRegs.add(new XDB::RegisterInfo("BI_ALARM", BI_ALARM, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_ALARM_CLEAR", BI_ALARM_CLEAR, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(BI_ALARM_CLEAR_BI_ALARM_CLEAR), static_cast<unsigned int>(BI_ALARM_CLEAR_BI_ALARM_CLEAR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BI_ALARM_CLEAR2", BI_ALARM_CLEAR2, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(BI_ALARM_CLEAR2_BI_ALARM_CLEAR2), static_cast<unsigned int>(BI_ALARM_CLEAR2_BI_ALARM_CLEAR2), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BI_OVR_TEMP", BI_OVR_TEMP, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_STORED_ALARM", BI_STORED_ALARM, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_STORE_ALARM_EN", BI_STORE_ALARM_EN, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("BI_SUM_ALARM_EN", BI_SUM_ALARM_EN, 0, 0x7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(BI_SUM_ALARM_EN_BI_SUM_ALARM_EN), static_cast<unsigned int>(BI_SUM_ALARM_EN_BI_SUM_ALARM_EN), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP1_CFG", BI_TEMP1_CFG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP1_HIGH_LIMIT", BI_TEMP1_HIGH_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP1_LOW_LIMIT", BI_TEMP1_LOW_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP1_SENSOR", BI_TEMP1_SENSOR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP2_CFG", BI_TEMP2_CFG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP2_HIGH_LIMIT", BI_TEMP2_HIGH_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP2_LOW_LIMIT", BI_TEMP2_LOW_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP2_SENSOR", BI_TEMP2_SENSOR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP3_CFG", BI_TEMP3_CFG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP3_HIGH_LIMIT", BI_TEMP3_HIGH_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP3_LOW_LIMIT", BI_TEMP3_LOW_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP3_SENSOR", BI_TEMP3_SENSOR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP4_CFG", BI_TEMP4_CFG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP4_HIGH_LIMIT", BI_TEMP4_HIGH_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP4_LOW_LIMIT", BI_TEMP4_LOW_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("BI_TEMP4_SENSOR", BI_TEMP4_SENSOR, 0, 0x0));
            // Module System
            myRegs.add(new XDB::RegisterInfo("BI_CH_MASK", BI_CH_MASK, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("BI_COVER_CLOSE_DISABLE", BI_COVER_CLOSE_DISABLE, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("BI_PIC_CTRL", BI_PIC_CTRL, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_PLD_BUILD", BI_PLD_BUILD, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_PLD_VER", BI_PLD_VER, 0, 0x1000e));
            myRegs.add(new XDB::RegisterInfo("BI_REV", BI_REV, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_RST", BI_RST, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("BI_SUPPLY_EN", BI_SUPPLY_EN, 0, 0xff));
            // Module Trigger
            myRegs.add(new XDB::RegisterInfo("BI_TRIG_BP_RB", BI_TRIG_BP_RB, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("BI_TRIG_EXT_EN", BI_TRIG_EXT_EN, 0, 0xffffffff));
            myRegs.add(new XDB::RegisterInfo("BI_TRIG_IC_RB", BI_TRIG_IC_RB, 0, 0x0));
        }
#endif // INSTALL_REGTABLE
      } // End VIS16_BI
      namespace VIS16_IC { 
     // Begin Module Cal
        // Definitions for Cal_Cal::IC_CAL_GAIN_OFFSET
        constexpr  XDB::REG_ADDR_TYPE IC_CAL_GAIN_OFFSET = 0x180800;
        constexpr   XDB::REG_MASK_TYPE IC_CAL_GAIN_OFFSET_IC_CAL_GAIN_OFFSET = 0x7ff;
        constexpr   int IC_CAL_GAIN_OFFSET_IC_CAL_GAIN_OFFSET_OFFSET = 0;
        constexpr   int IC_CAL_GAIN_OFFSET_IC_CAL_GAIN_OFFSET_RESET = 0x0;
        // Definitions for Cal_Cal::IC_CAL_VOLTAGE_CMRR
        constexpr  XDB::REG_ADDR_TYPE IC_CAL_VOLTAGE_CMRR = 0x1809e0;
        constexpr   XDB::REG_MASK_TYPE IC_CAL_VOLTAGE_CMRR_IC_CAL_VOLTAGE_CMRR = 0xff;
        constexpr   int IC_CAL_VOLTAGE_CMRR_IC_CAL_VOLTAGE_CMRR_OFFSET = 0;
        constexpr   int IC_CAL_VOLTAGE_CMRR_IC_CAL_VOLTAGE_CMRR_RESET = 0x0;
        // Definitions for Cal_Cal::IC_CAL_CURRENT_CMRR
        constexpr  XDB::REG_ADDR_TYPE IC_CAL_CURRENT_CMRR = 0x1809e4;
        constexpr   XDB::REG_MASK_TYPE IC_CAL_CURRENT_CMRR_IC_CAL_CURRENT_CMRR = 0xff;
        constexpr   int IC_CAL_CURRENT_CMRR_IC_CAL_CURRENT_CMRR_OFFSET = 0;
        constexpr   int IC_CAL_CURRENT_CMRR_IC_CAL_CURRENT_CMRR_RESET = 0x0;
        // Definitions for Cal_Cal::IC_CAL_DIFFAMP_CMRR
        constexpr  XDB::REG_ADDR_TYPE IC_CAL_DIFFAMP_CMRR = 0x1809e8;
        constexpr   XDB::REG_MASK_TYPE IC_CAL_DIFFAMP_CMRR_IC_CAL_DIFFAMP_CMRR = 0xffff;
        constexpr   int IC_CAL_DIFFAMP_CMRR_IC_CAL_DIFFAMP_CMRR_OFFSET = 0;
        constexpr   int IC_CAL_DIFFAMP_CMRR_IC_CAL_DIFFAMP_CMRR_RESET = 0x0;
      // End Module Cal
      // Begin Module Comparator
        // Definitions for Comparator_Comparator::IC_COMP_V1_DAC
        constexpr  XDB::REG_ADDR_TYPE IC_COMP_V1_DAC = 0x180500;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_V1_DAC_IC_COMP_V1_DAC = 0xffff;
        constexpr   int IC_COMP_V1_DAC_IC_COMP_V1_DAC_OFFSET = 0;
        constexpr   int IC_COMP_V1_DAC_IC_COMP_V1_DAC_RESET = 0x0;
        // Definitions for Comparator_Comparator::IC_COMP_V2_DAC
        constexpr  XDB::REG_ADDR_TYPE IC_COMP_V2_DAC = 0x180504;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_V2_DAC_IC_COMP_V2_DAC = 0xffff;
        constexpr   int IC_COMP_V2_DAC_IC_COMP_V2_DAC_OFFSET = 0;
        constexpr   int IC_COMP_V2_DAC_IC_COMP_V2_DAC_RESET = 0x0;
        // Definitions for Comparator_Comparator::IC_COMP_I1_DAC
        constexpr  XDB::REG_ADDR_TYPE IC_COMP_I1_DAC = 0x180508;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_I1_DAC_IC_COMP_I1_DAC = 0xffff;
        constexpr   int IC_COMP_I1_DAC_IC_COMP_I1_DAC_OFFSET = 0;
        constexpr   int IC_COMP_I1_DAC_IC_COMP_I1_DAC_RESET = 0x0;
        // Definitions for Comparator_Comparator::IC_COMP_I2_DAC
        constexpr  XDB::REG_ADDR_TYPE IC_COMP_I2_DAC = 0x18050c;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_I2_DAC_IC_COMP_I2_DAC = 0xffff;
        constexpr   int IC_COMP_I2_DAC_IC_COMP_I2_DAC_OFFSET = 0;
        constexpr   int IC_COMP_I2_DAC_IC_COMP_I2_DAC_RESET = 0x0;
      // End Module Comparator
      // Begin Module Gate
        // Definitions for Gate_Gate::IC_SGT_EXT_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_SGT_EXT_SELECT = 0x180100;
        constexpr   XDB::REG_MASK_TYPE IC_SGT_EXT_SELECT_EXT_START_SEL = 0x1f;
        constexpr   int IC_SGT_EXT_SELECT_EXT_START_SEL_OFFSET = 0;
        constexpr   int IC_SGT_EXT_SELECT_EXT_START_SEL_RESET = 0x0;
        // Definitions for Gate_Gate::IC_SGT_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_SGT_SELECT = 0x180104;
        constexpr   XDB::REG_MASK_TYPE IC_SGT_SELECT_IC_SGT_SELECT = 0x7;
        constexpr   int IC_SGT_SELECT_IC_SGT_SELECT_OFFSET = 0;
        constexpr   int IC_SGT_SELECT_IC_SGT_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_SGT_TIMER
        constexpr  XDB::REG_ADDR_TYPE IC_SGT_TIMER = 0x180108;
        constexpr   XDB::REG_MASK_TYPE IC_SGT_TIMER_TIMER_START_IN_SEL = 0x3;
        constexpr   int IC_SGT_TIMER_TIMER_START_IN_SEL_OFFSET = 0;
        constexpr   int IC_SGT_TIMER_TIMER_START_IN_SEL_RESET = 0x0;
        // Definitions for Gate_Gate::IC_SGT_TIMER_PULSE_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_SGT_TIMER_PULSE_LOW = 0x18010c;
        constexpr   XDB::REG_MASK_TYPE IC_SGT_TIMER_PULSE_LOW_IC_SGT_TIMER_PULSE_LOW = 0xffff;
        constexpr   int IC_SGT_TIMER_PULSE_LOW_IC_SGT_TIMER_PULSE_LOW_OFFSET = 0;
        constexpr   int IC_SGT_TIMER_PULSE_LOW_IC_SGT_TIMER_PULSE_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_SGT_TIMER_PULSE_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_SGT_TIMER_PULSE_HIGH = 0x180110;
        constexpr   XDB::REG_MASK_TYPE IC_SGT_TIMER_PULSE_HIGH_IC_SGT_TIMER_PULSE_HIGH = 0x3ff;
        constexpr   int IC_SGT_TIMER_PULSE_HIGH_IC_SGT_TIMER_PULSE_HIGH_OFFSET = 0;
        constexpr   int IC_SGT_TIMER_PULSE_HIGH_IC_SGT_TIMER_PULSE_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_SGT_TIMER_DELAY_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_SGT_TIMER_DELAY_LOW = 0x180114;
        constexpr   XDB::REG_MASK_TYPE IC_SGT_TIMER_DELAY_LOW_IC_SGT_TIMER_DELAY_LOW = 0xffff;
        constexpr   int IC_SGT_TIMER_DELAY_LOW_IC_SGT_TIMER_DELAY_LOW_OFFSET = 0;
        constexpr   int IC_SGT_TIMER_DELAY_LOW_IC_SGT_TIMER_DELAY_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_SGT_TIMER_DELAY_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_SGT_TIMER_DELAY_HIGH = 0x180118;
        constexpr   XDB::REG_MASK_TYPE IC_SGT_TIMER_DELAY_HIGH_IC_SGT_TIMER_DELAY_HIGH = 0x3ff;
        constexpr   int IC_SGT_TIMER_DELAY_HIGH_IC_SGT_TIMER_DELAY_HIGH_OFFSET = 0;
        constexpr   int IC_SGT_TIMER_DELAY_HIGH_IC_SGT_TIMER_DELAY_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_SGT_POLARITY
        constexpr  XDB::REG_ADDR_TYPE IC_SGT_POLARITY = 0x18011c;
        constexpr   XDB::REG_MASK_TYPE IC_SGT_POLARITY_IC_SGT_POLARITY = 0xffff;
        constexpr   int IC_SGT_POLARITY_IC_SGT_POLARITY_OFFSET = 0;
        constexpr   int IC_SGT_POLARITY_IC_SGT_POLARITY_RESET = 0x0;
        // Definitions for Gate_Gate::IC_CGT_EXT_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_CGT_EXT_SELECT = 0x180120;
        constexpr   XDB::REG_MASK_TYPE IC_CGT_EXT_SELECT_IC_CGT_EXT_SELECT = 0xffff;
        constexpr   int IC_CGT_EXT_SELECT_IC_CGT_EXT_SELECT_OFFSET = 0;
        constexpr   int IC_CGT_EXT_SELECT_IC_CGT_EXT_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_CGT_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_CGT_SELECT = 0x180124;
        constexpr   XDB::REG_MASK_TYPE IC_CGT_SELECT_IC_CGT_SELECT = 0xffff;
        constexpr   int IC_CGT_SELECT_IC_CGT_SELECT_OFFSET = 0;
        constexpr   int IC_CGT_SELECT_IC_CGT_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_CGT_TIMER
        constexpr  XDB::REG_ADDR_TYPE IC_CGT_TIMER = 0x180128;
        constexpr   XDB::REG_MASK_TYPE IC_CGT_TIMER_IC_CGT_TIMER = 0xffff;
        constexpr   int IC_CGT_TIMER_IC_CGT_TIMER_OFFSET = 0;
        constexpr   int IC_CGT_TIMER_IC_CGT_TIMER_RESET = 0x0;
        // Definitions for Gate_Gate::IC_CGT_TIMER_PULSE_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_CGT_TIMER_PULSE_LOW = 0x18012c;
        constexpr   XDB::REG_MASK_TYPE IC_CGT_TIMER_PULSE_LOW_IC_CGT_TIMER_PULSE_LOW = 0xffff;
        constexpr   int IC_CGT_TIMER_PULSE_LOW_IC_CGT_TIMER_PULSE_LOW_OFFSET = 0;
        constexpr   int IC_CGT_TIMER_PULSE_LOW_IC_CGT_TIMER_PULSE_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_CGT_TIMER_PULSE_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_CGT_TIMER_PULSE_HIGH = 0x180130;
        constexpr   XDB::REG_MASK_TYPE IC_CGT_TIMER_PULSE_HIGH_IC_CGT_TIMER_PULSE_HIGH = 0xffff;
        constexpr   int IC_CGT_TIMER_PULSE_HIGH_IC_CGT_TIMER_PULSE_HIGH_OFFSET = 0;
        constexpr   int IC_CGT_TIMER_PULSE_HIGH_IC_CGT_TIMER_PULSE_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_CGT_TIMER_DELAY_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_CGT_TIMER_DELAY_LOW = 0x180134;
        constexpr   XDB::REG_MASK_TYPE IC_CGT_TIMER_DELAY_LOW_IC_CGT_TIMER_DELAY_LOW = 0xffff;
        constexpr   int IC_CGT_TIMER_DELAY_LOW_IC_CGT_TIMER_DELAY_LOW_OFFSET = 0;
        constexpr   int IC_CGT_TIMER_DELAY_LOW_IC_CGT_TIMER_DELAY_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_CGT_TIMER_DELAY_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_CGT_TIMER_DELAY_HIGH = 0x180138;
        constexpr   XDB::REG_MASK_TYPE IC_CGT_TIMER_DELAY_HIGH_IC_CGT_TIMER_DELAY_HIGH = 0xffff;
        constexpr   int IC_CGT_TIMER_DELAY_HIGH_IC_CGT_TIMER_DELAY_HIGH_OFFSET = 0;
        constexpr   int IC_CGT_TIMER_DELAY_HIGH_IC_CGT_TIMER_DELAY_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_CGT_POLARITY
        constexpr  XDB::REG_ADDR_TYPE IC_CGT_POLARITY = 0x18013c;
        constexpr   XDB::REG_MASK_TYPE IC_CGT_POLARITY_IC_CGT_POLARITY = 0xffff;
        constexpr   int IC_CGT_POLARITY_IC_CGT_POLARITY_OFFSET = 0;
        constexpr   int IC_CGT_POLARITY_IC_CGT_POLARITY_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MGT_EXT_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_MGT_EXT_SELECT = 0x180140;
        constexpr   XDB::REG_MASK_TYPE IC_MGT_EXT_SELECT_IC_MGT_EXT_SELECT = 0xffff;
        constexpr   int IC_MGT_EXT_SELECT_IC_MGT_EXT_SELECT_OFFSET = 0;
        constexpr   int IC_MGT_EXT_SELECT_IC_MGT_EXT_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MGT_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_MGT_SELECT = 0x180144;
        constexpr   XDB::REG_MASK_TYPE IC_MGT_SELECT_IC_MGT_SELECT = 0xffff;
        constexpr   int IC_MGT_SELECT_IC_MGT_SELECT_OFFSET = 0;
        constexpr   int IC_MGT_SELECT_IC_MGT_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MGT_TIMER
        constexpr  XDB::REG_ADDR_TYPE IC_MGT_TIMER = 0x180148;
        constexpr   XDB::REG_MASK_TYPE IC_MGT_TIMER_IC_MGT_TIMER = 0xffff;
        constexpr   int IC_MGT_TIMER_IC_MGT_TIMER_OFFSET = 0;
        constexpr   int IC_MGT_TIMER_IC_MGT_TIMER_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MGT_TIMER_PULSE_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_MGT_TIMER_PULSE_LOW = 0x18014c;
        constexpr   XDB::REG_MASK_TYPE IC_MGT_TIMER_PULSE_LOW_IC_MGT_TIMER_PULSE_LOW = 0xffff;
        constexpr   int IC_MGT_TIMER_PULSE_LOW_IC_MGT_TIMER_PULSE_LOW_OFFSET = 0;
        constexpr   int IC_MGT_TIMER_PULSE_LOW_IC_MGT_TIMER_PULSE_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MGT_TIMER_PULSE_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_MGT_TIMER_PULSE_HIGH = 0x180150;
        constexpr   XDB::REG_MASK_TYPE IC_MGT_TIMER_PULSE_HIGH_IC_MGT_TIMER_PULSE_HIGH = 0xffff;
        constexpr   int IC_MGT_TIMER_PULSE_HIGH_IC_MGT_TIMER_PULSE_HIGH_OFFSET = 0;
        constexpr   int IC_MGT_TIMER_PULSE_HIGH_IC_MGT_TIMER_PULSE_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MGT_TIMER_DELAY_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_MGT_TIMER_DELAY_LOW = 0x180154;
        constexpr   XDB::REG_MASK_TYPE IC_MGT_TIMER_DELAY_LOW_IC_MGT_TIMER_DELAY_LOW = 0xffff;
        constexpr   int IC_MGT_TIMER_DELAY_LOW_IC_MGT_TIMER_DELAY_LOW_OFFSET = 0;
        constexpr   int IC_MGT_TIMER_DELAY_LOW_IC_MGT_TIMER_DELAY_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MGT_TIMER_DELAY_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_MGT_TIMER_DELAY_HIGH = 0x180158;
        constexpr   XDB::REG_MASK_TYPE IC_MGT_TIMER_DELAY_HIGH_IC_MGT_TIMER_DELAY_HIGH = 0xffff;
        constexpr   int IC_MGT_TIMER_DELAY_HIGH_IC_MGT_TIMER_DELAY_HIGH_OFFSET = 0;
        constexpr   int IC_MGT_TIMER_DELAY_HIGH_IC_MGT_TIMER_DELAY_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MGT_POLARITY
        constexpr  XDB::REG_ADDR_TYPE IC_MGT_POLARITY = 0x18015c;
        constexpr   XDB::REG_MASK_TYPE IC_MGT_POLARITY_IC_MGT_POLARITY = 0xffff;
        constexpr   int IC_MGT_POLARITY_IC_MGT_POLARITY_OFFSET = 0;
        constexpr   int IC_MGT_POLARITY_IC_MGT_POLARITY_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTL_EXT_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_OGTL_EXT_SELECT = 0x180160;
        constexpr   XDB::REG_MASK_TYPE IC_OGTL_EXT_SELECT_IC_OGTL_EXT_SELECT = 0xffff;
        constexpr   int IC_OGTL_EXT_SELECT_IC_OGTL_EXT_SELECT_OFFSET = 0;
        constexpr   int IC_OGTL_EXT_SELECT_IC_OGTL_EXT_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTL_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_OGTL_SELECT = 0x180164;
        constexpr   XDB::REG_MASK_TYPE IC_OGTL_SELECT_IC_OGTL_SELECT = 0xffff;
        constexpr   int IC_OGTL_SELECT_IC_OGTL_SELECT_OFFSET = 0;
        constexpr   int IC_OGTL_SELECT_IC_OGTL_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTL_TIMER
        constexpr  XDB::REG_ADDR_TYPE IC_OGTL_TIMER = 0x180168;
        constexpr   XDB::REG_MASK_TYPE IC_OGTL_TIMER_IC_OGTL_TIMER = 0xffff;
        constexpr   int IC_OGTL_TIMER_IC_OGTL_TIMER_OFFSET = 0;
        constexpr   int IC_OGTL_TIMER_IC_OGTL_TIMER_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTL_TIMER_PULSE_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_OGTL_TIMER_PULSE_LOW = 0x18016c;
        constexpr   XDB::REG_MASK_TYPE IC_OGTL_TIMER_PULSE_LOW_IC_OGTL_TIMER_PULSE_LOW = 0xffff;
        constexpr   int IC_OGTL_TIMER_PULSE_LOW_IC_OGTL_TIMER_PULSE_LOW_OFFSET = 0;
        constexpr   int IC_OGTL_TIMER_PULSE_LOW_IC_OGTL_TIMER_PULSE_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTL_TIMER_PULSE_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_OGTL_TIMER_PULSE_HIGH = 0x180170;
        constexpr   XDB::REG_MASK_TYPE IC_OGTL_TIMER_PULSE_HIGH_IC_OGTL_TIMER_PULSE_HIGH = 0xffff;
        constexpr   int IC_OGTL_TIMER_PULSE_HIGH_IC_OGTL_TIMER_PULSE_HIGH_OFFSET = 0;
        constexpr   int IC_OGTL_TIMER_PULSE_HIGH_IC_OGTL_TIMER_PULSE_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTL_TIMER__DELAY_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_OGTL_TIMER__DELAY_LOW = 0x180174;
        constexpr   XDB::REG_MASK_TYPE IC_OGTL_TIMER__DELAY_LOW_IC_OGTL_TIMER__DELAY_LOW = 0xffff;
        constexpr   int IC_OGTL_TIMER__DELAY_LOW_IC_OGTL_TIMER__DELAY_LOW_OFFSET = 0;
        constexpr   int IC_OGTL_TIMER__DELAY_LOW_IC_OGTL_TIMER__DELAY_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTL_TIMER_DELAY_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_OGTL_TIMER_DELAY_HIGH = 0x180178;
        constexpr   XDB::REG_MASK_TYPE IC_OGTL_TIMER_DELAY_HIGH_IC_OGTL_TIMER_DELAY_HIGH = 0xffff;
        constexpr   int IC_OGTL_TIMER_DELAY_HIGH_IC_OGTL_TIMER_DELAY_HIGH_OFFSET = 0;
        constexpr   int IC_OGTL_TIMER_DELAY_HIGH_IC_OGTL_TIMER_DELAY_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTL_POLARITY
        constexpr  XDB::REG_ADDR_TYPE IC_OGTL_POLARITY = 0x18017c;
        constexpr   XDB::REG_MASK_TYPE IC_OGTL_POLARITY_IC_OGTL_POLARITY = 0xffff;
        constexpr   int IC_OGTL_POLARITY_IC_OGTL_POLARITY_OFFSET = 0;
        constexpr   int IC_OGTL_POLARITY_IC_OGTL_POLARITY_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTH_EXT_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_OGTH_EXT_SELECT = 0x180180;
        constexpr   XDB::REG_MASK_TYPE IC_OGTH_EXT_SELECT_IC_OGTH_EXT_SELECT = 0xffff;
        constexpr   int IC_OGTH_EXT_SELECT_IC_OGTH_EXT_SELECT_OFFSET = 0;
        constexpr   int IC_OGTH_EXT_SELECT_IC_OGTH_EXT_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTH_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_OGTH_SELECT = 0x180184;
        constexpr   XDB::REG_MASK_TYPE IC_OGTH_SELECT_IC_OGTH_SELECT = 0xffff;
        constexpr   int IC_OGTH_SELECT_IC_OGTH_SELECT_OFFSET = 0;
        constexpr   int IC_OGTH_SELECT_IC_OGTH_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTH_TIMER
        constexpr  XDB::REG_ADDR_TYPE IC_OGTH_TIMER = 0x180188;
        constexpr   XDB::REG_MASK_TYPE IC_OGTH_TIMER_IC_OGTH_TIMER = 0xffff;
        constexpr   int IC_OGTH_TIMER_IC_OGTH_TIMER_OFFSET = 0;
        constexpr   int IC_OGTH_TIMER_IC_OGTH_TIMER_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTH_TIMER_PULSE_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_OGTH_TIMER_PULSE_LOW = 0x18018c;
        constexpr   XDB::REG_MASK_TYPE IC_OGTH_TIMER_PULSE_LOW_IC_OGTH_TIMER_PULSE_LOW = 0xffff;
        constexpr   int IC_OGTH_TIMER_PULSE_LOW_IC_OGTH_TIMER_PULSE_LOW_OFFSET = 0;
        constexpr   int IC_OGTH_TIMER_PULSE_LOW_IC_OGTH_TIMER_PULSE_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTH_TIMER_PULSE_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_OGTH_TIMER_PULSE_HIGH = 0x180190;
        constexpr   XDB::REG_MASK_TYPE IC_OGTH_TIMER_PULSE_HIGH_IC_OGTH_TIMER_PULSE_HIGH = 0xffff;
        constexpr   int IC_OGTH_TIMER_PULSE_HIGH_IC_OGTH_TIMER_PULSE_HIGH_OFFSET = 0;
        constexpr   int IC_OGTH_TIMER_PULSE_HIGH_IC_OGTH_TIMER_PULSE_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTH_TIMER_DELAY_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_OGTH_TIMER_DELAY_LOW = 0x180194;
        constexpr   XDB::REG_MASK_TYPE IC_OGTH_TIMER_DELAY_LOW_IC_OGTH_TIMER_DELAY_LOW = 0xffff;
        constexpr   int IC_OGTH_TIMER_DELAY_LOW_IC_OGTH_TIMER_DELAY_LOW_OFFSET = 0;
        constexpr   int IC_OGTH_TIMER_DELAY_LOW_IC_OGTH_TIMER_DELAY_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTH_TIMER_DELAY_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_OGTH_TIMER_DELAY_HIGH = 0x180198;
        constexpr   XDB::REG_MASK_TYPE IC_OGTH_TIMER_DELAY_HIGH_IC_OGTH_TIMER_DELAY_HIGH = 0xffff;
        constexpr   int IC_OGTH_TIMER_DELAY_HIGH_IC_OGTH_TIMER_DELAY_HIGH_OFFSET = 0;
        constexpr   int IC_OGTH_TIMER_DELAY_HIGH_IC_OGTH_TIMER_DELAY_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_OGTH_POLARITY
        constexpr  XDB::REG_ADDR_TYPE IC_OGTH_POLARITY = 0x18019c;
        constexpr   XDB::REG_MASK_TYPE IC_OGTH_POLARITY_IC_OGTH_POLARITY = 0xffff;
        constexpr   int IC_OGTH_POLARITY_IC_OGTH_POLARITY_OFFSET = 0;
        constexpr   int IC_OGTH_POLARITY_IC_OGTH_POLARITY_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MEAS_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_SELECT = 0x180364;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_SELECT_SEL0 = 0x1;
        constexpr   int IC_MEAS_SELECT_SEL0_OFFSET = 0;
        constexpr   int IC_MEAS_SELECT_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_SELECT_SEL1 = 0x2;
        constexpr   int IC_MEAS_SELECT_SEL1_OFFSET = 1;
        constexpr   int IC_MEAS_SELECT_SEL1_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MEAS_TIMER
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_TIMER = 0x180368;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_TIMER_TIMER_IN_SEL = 0x1;
        constexpr   int IC_MEAS_TIMER_TIMER_IN_SEL_OFFSET = 0;
        constexpr   int IC_MEAS_TIMER_TIMER_IN_SEL_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MEAS_TIMER_PULSE_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_TIMER_PULSE_LOW = 0x18036c;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_TIMER_PULSE_LOW_IC_MEAS_TIMER_PULSE_LOW = 0xffff;
        constexpr   int IC_MEAS_TIMER_PULSE_LOW_IC_MEAS_TIMER_PULSE_LOW_OFFSET = 0;
        constexpr   int IC_MEAS_TIMER_PULSE_LOW_IC_MEAS_TIMER_PULSE_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MEAS_TIMER_PULSE_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_TIMER_PULSE_HIGH = 0x180370;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_TIMER_PULSE_HIGH_MEAS_PULSE = 0x3ff;
        constexpr   int IC_MEAS_TIMER_PULSE_HIGH_MEAS_PULSE_OFFSET = 0;
        constexpr   int IC_MEAS_TIMER_PULSE_HIGH_MEAS_PULSE_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MEAS_TIMER_DELAY_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_TIMER_DELAY_LOW = 0x180374;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_TIMER_DELAY_LOW_IC_MEAS_TIMER_DELAY_LOW = 0xffff;
        constexpr   int IC_MEAS_TIMER_DELAY_LOW_IC_MEAS_TIMER_DELAY_LOW_OFFSET = 0;
        constexpr   int IC_MEAS_TIMER_DELAY_LOW_IC_MEAS_TIMER_DELAY_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MEAS_TIMER_DELAY_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_TIMER_DELAY_HIGH = 0x180378;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_TIMER_DELAY_HIGH_MEAS_DELAY = 0x3ff;
        constexpr   int IC_MEAS_TIMER_DELAY_HIGH_MEAS_DELAY_OFFSET = 0;
        constexpr   int IC_MEAS_TIMER_DELAY_HIGH_MEAS_DELAY_RESET = 0x0;
        // Definitions for Gate_Gate::IC_MEAS_POLARITY
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_POLARITY = 0x18037c;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_POLARITY_TIMER_OUT_POLARITY = 0x1;
        constexpr   int IC_MEAS_POLARITY_TIMER_OUT_POLARITY_OFFSET = 0;
        constexpr   int IC_MEAS_POLARITY_TIMER_OUT_POLARITY_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GEN_EXT_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_EXT_SELECT = 0x180440;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_EXT_SELECT_EXT_SEL = 0x1f;
        constexpr   int IC_GEN_EXT_SELECT_EXT_SEL_OFFSET = 0;
        constexpr   int IC_GEN_EXT_SELECT_EXT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_EXT_SELECT_EXT_INVERT = 0x20;
        constexpr   int IC_GEN_EXT_SELECT_EXT_INVERT_OFFSET = 5;
        constexpr   int IC_GEN_EXT_SELECT_EXT_INVERT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GEN_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_SELECT = 0x180444;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_SELECT_SEL0 = 0x1;
        constexpr   int IC_GEN_SELECT_SEL0_OFFSET = 0;
        constexpr   int IC_GEN_SELECT_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_SELECT_SEL1 = 0x2;
        constexpr   int IC_GEN_SELECT_SEL1_OFFSET = 1;
        constexpr   int IC_GEN_SELECT_SEL1_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GEN_TIMER
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_TIMER = 0x180448;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_TIMER_TIMER_IN_SEL = 0x1;
        constexpr   int IC_GEN_TIMER_TIMER_IN_SEL_OFFSET = 0;
        constexpr   int IC_GEN_TIMER_TIMER_IN_SEL_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GEN_TIMER_PULSE_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_TIMER_PULSE_LOW = 0x18044c;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_TIMER_PULSE_LOW_IC_GEN_TIMER_PULSE_LOW = 0xffff;
        constexpr   int IC_GEN_TIMER_PULSE_LOW_IC_GEN_TIMER_PULSE_LOW_OFFSET = 0;
        constexpr   int IC_GEN_TIMER_PULSE_LOW_IC_GEN_TIMER_PULSE_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GEN_TIMER_PULSE_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_TIMER_PULSE_HIGH = 0x180450;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_TIMER_PULSE_HIGH_IC_GEN_TIMER_PULSE_HIGH = 0x3ff;
        constexpr   int IC_GEN_TIMER_PULSE_HIGH_IC_GEN_TIMER_PULSE_HIGH_OFFSET = 0;
        constexpr   int IC_GEN_TIMER_PULSE_HIGH_IC_GEN_TIMER_PULSE_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GEN_TIMER_DELAY_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_TIMER_DELAY_LOW = 0x180454;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_TIMER_DELAY_LOW_IC_GEN_TIMER_DELAY_LOW = 0xffff;
        constexpr   int IC_GEN_TIMER_DELAY_LOW_IC_GEN_TIMER_DELAY_LOW_OFFSET = 0;
        constexpr   int IC_GEN_TIMER_DELAY_LOW_IC_GEN_TIMER_DELAY_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GEN_TIMER_DELAY_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_TIMER_DELAY_HIGH = 0x180458;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_TIMER_DELAY_HIGH_GEN_DELAY = 0x3ff;
        constexpr   int IC_GEN_TIMER_DELAY_HIGH_GEN_DELAY_OFFSET = 0;
        constexpr   int IC_GEN_TIMER_DELAY_HIGH_GEN_DELAY_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GEN_POLARITY
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_POLARITY = 0x18045c;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_POLARITY_TIMER_OUT_POLARITY = 0x1;
        constexpr   int IC_GEN_POLARITY_TIMER_OUT_POLARITY_OFFSET = 0;
        constexpr   int IC_GEN_POLARITY_TIMER_OUT_POLARITY_RESET = 0x0;
        // Definitions for Gate_Gate::IC_TMU_EXT_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_EXT_SELECT = 0x180640;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_EXT_SELECT_IC_TMU_EXT_SELECT = 0xffff;
        constexpr   int IC_TMU_EXT_SELECT_IC_TMU_EXT_SELECT_OFFSET = 0;
        constexpr   int IC_TMU_EXT_SELECT_IC_TMU_EXT_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_TMU_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_SELECT = 0x180644;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_SELECT_IC_TMU_SELECT = 0xffff;
        constexpr   int IC_TMU_SELECT_IC_TMU_SELECT_OFFSET = 0;
        constexpr   int IC_TMU_SELECT_IC_TMU_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_TMU_TIMER
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_TIMER = 0x180648;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_TIMER_IC_TMU_TIMER = 0xffff;
        constexpr   int IC_TMU_TIMER_IC_TMU_TIMER_OFFSET = 0;
        constexpr   int IC_TMU_TIMER_IC_TMU_TIMER_RESET = 0x0;
        // Definitions for Gate_Gate::IC_TMU_TIMER_PULSE_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_TIMER_PULSE_LOW = 0x18064c;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_TIMER_PULSE_LOW_IC_TMU_TIMER_PULSE_LOW = 0xffff;
        constexpr   int IC_TMU_TIMER_PULSE_LOW_IC_TMU_TIMER_PULSE_LOW_OFFSET = 0;
        constexpr   int IC_TMU_TIMER_PULSE_LOW_IC_TMU_TIMER_PULSE_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_TMU_TIMER_PULSE_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_TIMER_PULSE_HIGH = 0x180650;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_TIMER_PULSE_HIGH_IC_TMU_TIMER_PULSE_HIGH = 0xffff;
        constexpr   int IC_TMU_TIMER_PULSE_HIGH_IC_TMU_TIMER_PULSE_HIGH_OFFSET = 0;
        constexpr   int IC_TMU_TIMER_PULSE_HIGH_IC_TMU_TIMER_PULSE_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_TMU_TIMER_DELAY_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_TIMER_DELAY_LOW = 0x180654;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_TIMER_DELAY_LOW_IC_TMU_TIMER_DELAY_LOW = 0xffff;
        constexpr   int IC_TMU_TIMER_DELAY_LOW_IC_TMU_TIMER_DELAY_LOW_OFFSET = 0;
        constexpr   int IC_TMU_TIMER_DELAY_LOW_IC_TMU_TIMER_DELAY_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_TMU_TIMER_DELAY_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_TIMER_DELAY_HIGH = 0x180658;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_TIMER_DELAY_HIGH_IC_TMU_TIMER_DELAY_HIGH = 0xffff;
        constexpr   int IC_TMU_TIMER_DELAY_HIGH_IC_TMU_TIMER_DELAY_HIGH_OFFSET = 0;
        constexpr   int IC_TMU_TIMER_DELAY_HIGH_IC_TMU_TIMER_DELAY_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_TMU_POLARITY
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_POLARITY = 0x18065c;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_POLARITY_IC_TMU_POLARITY = 0xffff;
        constexpr   int IC_TMU_POLARITY_IC_TMU_POLARITY_OFFSET = 0;
        constexpr   int IC_TMU_POLARITY_IC_TMU_POLARITY_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GCLK_EXT_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_GCLK_EXT_SELECT = 0x180460;
        constexpr   XDB::REG_MASK_TYPE IC_GCLK_EXT_SELECT_IC_GCLK_EXT_SELECT = 0xffff;
        constexpr   int IC_GCLK_EXT_SELECT_IC_GCLK_EXT_SELECT_OFFSET = 0;
        constexpr   int IC_GCLK_EXT_SELECT_IC_GCLK_EXT_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GCLK_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_GCLK_SELECT = 0x180464;
        constexpr   XDB::REG_MASK_TYPE IC_GCLK_SELECT_IC_GCLK_SELECT = 0xffff;
        constexpr   int IC_GCLK_SELECT_IC_GCLK_SELECT_OFFSET = 0;
        constexpr   int IC_GCLK_SELECT_IC_GCLK_SELECT_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GCLK_TIMER
        constexpr  XDB::REG_ADDR_TYPE IC_GCLK_TIMER = 0x180468;
        constexpr   XDB::REG_MASK_TYPE IC_GCLK_TIMER_IC_GCLK_TIMER = 0xffff;
        constexpr   int IC_GCLK_TIMER_IC_GCLK_TIMER_OFFSET = 0;
        constexpr   int IC_GCLK_TIMER_IC_GCLK_TIMER_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GCLK_TIMER_PULSE_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_GCLK_TIMER_PULSE_LOW = 0x18046c;
        constexpr   XDB::REG_MASK_TYPE IC_GCLK_TIMER_PULSE_LOW_IC_GCLK_TIMER_PULSE_LOW = 0xffff;
        constexpr   int IC_GCLK_TIMER_PULSE_LOW_IC_GCLK_TIMER_PULSE_LOW_OFFSET = 0;
        constexpr   int IC_GCLK_TIMER_PULSE_LOW_IC_GCLK_TIMER_PULSE_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GCLK_TIMER_PULSE_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_GCLK_TIMER_PULSE_HIGH = 0x180470;
        constexpr   XDB::REG_MASK_TYPE IC_GCLK_TIMER_PULSE_HIGH_IC_GCLK_TIMER_PULSE_HIGH = 0xffff;
        constexpr   int IC_GCLK_TIMER_PULSE_HIGH_IC_GCLK_TIMER_PULSE_HIGH_OFFSET = 0;
        constexpr   int IC_GCLK_TIMER_PULSE_HIGH_IC_GCLK_TIMER_PULSE_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GCLK_TIMER_DELAY_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_GCLK_TIMER_DELAY_LOW = 0x180474;
        constexpr   XDB::REG_MASK_TYPE IC_GCLK_TIMER_DELAY_LOW_IC_GCLK_TIMER_DELAY_LOW = 0xffff;
        constexpr   int IC_GCLK_TIMER_DELAY_LOW_IC_GCLK_TIMER_DELAY_LOW_OFFSET = 0;
        constexpr   int IC_GCLK_TIMER_DELAY_LOW_IC_GCLK_TIMER_DELAY_LOW_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GCLK_TIMER_DELAY_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_GCLK_TIMER_DELAY_HIGH = 0x180478;
        constexpr   XDB::REG_MASK_TYPE IC_GCLK_TIMER_DELAY_HIGH_IC_GCLK_TIMER_DELAY_HIGH = 0xffff;
        constexpr   int IC_GCLK_TIMER_DELAY_HIGH_IC_GCLK_TIMER_DELAY_HIGH_OFFSET = 0;
        constexpr   int IC_GCLK_TIMER_DELAY_HIGH_IC_GCLK_TIMER_DELAY_HIGH_RESET = 0x0;
        // Definitions for Gate_Gate::IC_GCLK_POLARITY
        constexpr  XDB::REG_ADDR_TYPE IC_GCLK_POLARITY = 0x18047c;
        constexpr   XDB::REG_MASK_TYPE IC_GCLK_POLARITY_IC_GCLK_POLARITY = 0xffff;
        constexpr   int IC_GCLK_POLARITY_IC_GCLK_POLARITY_OFFSET = 0;
        constexpr   int IC_GCLK_POLARITY_IC_GCLK_POLARITY_RESET = 0x0;
        // Definitions for Gate_Gate::IC_ERS_ARM_TIMER
        constexpr  XDB::REG_ADDR_TYPE IC_ERS_ARM_TIMER = 0x180660;
        constexpr   XDB::REG_MASK_TYPE IC_ERS_ARM_TIMER_IC_ERS_ARM_TIMER = 0xffff;
        constexpr   int IC_ERS_ARM_TIMER_IC_ERS_ARM_TIMER_OFFSET = 0;
        constexpr   int IC_ERS_ARM_TIMER_IC_ERS_ARM_TIMER_RESET = 0x0;
      // End Module Gate
      // Begin Module Generator
        // Definitions for Generator_Generator::IC_GEN_FREQ_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_FREQ_LOW = 0x180400;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_FREQ_LOW_IC_GEN_FREQ_LOW = 0xffff;
        constexpr   int IC_GEN_FREQ_LOW_IC_GEN_FREQ_LOW_OFFSET = 0;
        constexpr   int IC_GEN_FREQ_LOW_IC_GEN_FREQ_LOW_RESET = 0x0;
        // Definitions for Generator_Generator::IC_GEN_FREQ_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_FREQ_HIGH = 0x180404;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_FREQ_HIGH_IC_GEN_FREQ_HIGH = 0x3ff;
        constexpr   int IC_GEN_FREQ_HIGH_IC_GEN_FREQ_HIGH_OFFSET = 0;
        constexpr   int IC_GEN_FREQ_HIGH_IC_GEN_FREQ_HIGH_RESET = 0x0;
        // Definitions for Generator_Generator::IC_GEN_START_VALUE
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_START_VALUE = 0x180408;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_START_VALUE_IC_GEN_START_VALUE = 0xffff;
        constexpr   int IC_GEN_START_VALUE_IC_GEN_START_VALUE_OFFSET = 0;
        constexpr   int IC_GEN_START_VALUE_IC_GEN_START_VALUE_RESET = 0x0;
        // Definitions for Generator_Generator::IC_GEN_STOP_VALUE
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_STOP_VALUE = 0x18040c;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_STOP_VALUE_IC_GEN_STOP_VALUE = 0xffff;
        constexpr   int IC_GEN_STOP_VALUE_IC_GEN_STOP_VALUE_OFFSET = 0;
        constexpr   int IC_GEN_STOP_VALUE_IC_GEN_STOP_VALUE_RESET = 0x0;
        // Definitions for Generator_Generator::IC_GEN_AMPLITUDE
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_AMPLITUDE = 0x180410;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_AMPLITUDE_IC_GEN_AMPLITUDE = 0xffff;
        constexpr   int IC_GEN_AMPLITUDE_IC_GEN_AMPLITUDE_OFFSET = 0;
        constexpr   int IC_GEN_AMPLITUDE_IC_GEN_AMPLITUDE_RESET = 0x0;
        // Definitions for Generator_Generator::IC_GEN_INITIAL_POS
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_INITIAL_POS = 0x180414;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_INITIAL_POS_IC_GEN_INITIAL_POS = 0xffff;
        constexpr   int IC_GEN_INITIAL_POS_IC_GEN_INITIAL_POS_OFFSET = 0;
        constexpr   int IC_GEN_INITIAL_POS_IC_GEN_INITIAL_POS_RESET = 0x0;
        // Definitions for Generator_Generator::IC_GEN_MODE
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_MODE = 0x180418;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_MODE_UPDN_EXT_SEL = 0x1;
        constexpr   int IC_GEN_MODE_UPDN_EXT_SEL_OFFSET = 0;
        constexpr   int IC_GEN_MODE_UPDN_EXT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_MODE_UP_DNN_SEL = 0x2;
        constexpr   int IC_GEN_MODE_UP_DNN_SEL_OFFSET = 1;
        constexpr   int IC_GEN_MODE_UP_DNN_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_MODE_UNUSED = 0x4;
        constexpr   int IC_GEN_MODE_UNUSED_OFFSET = 2;
        constexpr   int IC_GEN_MODE_UNUSED_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_MODE_USE_LOOPCNT = 0x8;
        constexpr   int IC_GEN_MODE_USE_LOOPCNT_OFFSET = 3;
        constexpr   int IC_GEN_MODE_USE_LOOPCNT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_MODE_CLK_EXT_SEL = 0x10;
        constexpr   int IC_GEN_MODE_CLK_EXT_SEL_OFFSET = 4;
        constexpr   int IC_GEN_MODE_CLK_EXT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_MODE_MODE_SEL = 0x60;
        constexpr   int IC_GEN_MODE_MODE_SEL_OFFSET = 5;
        constexpr   int IC_GEN_MODE_MODE_SEL_RESET = 0x0;
        // Definitions for Generator_Generator::IC_GEN_INCREMENT
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_INCREMENT = 0x18041c;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_INCREMENT_GEN_INCR_UP = 0xff;
        constexpr   int IC_GEN_INCREMENT_GEN_INCR_UP_OFFSET = 0;
        constexpr   int IC_GEN_INCREMENT_GEN_INCR_UP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_INCREMENT_GEN_INCR_DN = 0xff00;
        constexpr   int IC_GEN_INCREMENT_GEN_INCR_DN_OFFSET = 8;
        constexpr   int IC_GEN_INCREMENT_GEN_INCR_DN_RESET = 0x0;
        // Definitions for Generator_Generator::IC_GEN_LOOPCNT_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_LOOPCNT_LOW = 0x180420;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_LOOPCNT_LOW_IC_GEN_LOOPCNT_LOW = 0xffff;
        constexpr   int IC_GEN_LOOPCNT_LOW_IC_GEN_LOOPCNT_LOW_OFFSET = 0;
        constexpr   int IC_GEN_LOOPCNT_LOW_IC_GEN_LOOPCNT_LOW_RESET = 0x0;
        // Definitions for Generator_Generator::IC_GEN_LOOPCNT_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_GEN_LOOPCNT_HIGH = 0x180424;
        constexpr   XDB::REG_MASK_TYPE IC_GEN_LOOPCNT_HIGH_IC_GEN_LOOPCNT_HIGH = 0xffff;
        constexpr   int IC_GEN_LOOPCNT_HIGH_IC_GEN_LOOPCNT_HIGH_OFFSET = 0;
        constexpr   int IC_GEN_LOOPCNT_HIGH_IC_GEN_LOOPCNT_HIGH_RESET = 0x0;
      // End Module Generator
      // Begin Module Memory
        // Definitions for Memory_Memory::IC_RAM_ADDR
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_ADDR = 0x1804a0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_RAM_ADDR = 0x1fff;
        constexpr   int IC_RAM_ADDR_RAM_ADDR_OFFSET = 0;
        constexpr   int IC_RAM_ADDR_RAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_RAM_ACCESS_MODE = 0x6000;
        constexpr   int IC_RAM_ADDR_RAM_ACCESS_MODE_OFFSET = 13;
        constexpr   int IC_RAM_ADDR_RAM_ACCESS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_UP_DN = 0x8000;
        constexpr   int IC_RAM_ADDR_UP_DN_OFFSET = 15;
        constexpr   int IC_RAM_ADDR_UP_DN_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DATA
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DATA = 0x1804a4;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DATA_IC_RAM_DATA = 0xffff;
        constexpr   int IC_RAM_DATA_IC_RAM_DATA_OFFSET = 0;
        constexpr   int IC_RAM_DATA_IC_RAM_DATA_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DATA_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DATA_HIGH = 0x1804a8;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DATA_HIGH_IC_RAM_DATA_HIGH = 0x3;
        constexpr   int IC_RAM_DATA_HIGH_IC_RAM_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_RAM_DATA_HIGH_IC_RAM_DATA_HIGH_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DISTRIBUTION
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DISTRIBUTION = 0x1804ac;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_RAM_BLOCK0 = 0x3;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK0_OFFSET = 0;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_RAM_BLOCK1 = 0xc;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK1_OFFSET = 2;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_RAM_BLOCK2 = 0x30;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK2_OFFSET = 4;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_RAM_BLOCK3 = 0xc0;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK3_OFFSET = 6;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_RAM_BLOCK4 = 0x300;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK4_OFFSET = 8;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_RAM_BLOCK5 = 0xc00;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK5_OFFSET = 10;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_RAM_BLOCK6 = 0x3000;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK6_OFFSET = 12;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_RAM_BLOCK7 = 0xc000;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK7_OFFSET = 14;
        constexpr   int IC_RAM_DISTRIBUTION_RAM_BLOCK7_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_GEN_ADDR_OFS
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_GEN_ADDR_OFS = 0x1804b0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_GEN_ADDR_OFS_IC_RAM_GEN_ADDR_OFS = 0x1fff;
        constexpr   int IC_RAM_GEN_ADDR_OFS_IC_RAM_GEN_ADDR_OFS_OFFSET = 0;
        constexpr   int IC_RAM_GEN_ADDR_OFS_IC_RAM_GEN_ADDR_OFS_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_TMU_ADDR_OFS
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_TMU_ADDR_OFS = 0x1804b4;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_TMU_ADDR_OFS_IC_RAM_TMU_ADDR_OFS = 0x1fff;
        constexpr   int IC_RAM_TMU_ADDR_OFS_IC_RAM_TMU_ADDR_OFS_OFFSET = 0;
        constexpr   int IC_RAM_TMU_ADDR_OFS_IC_RAM_TMU_ADDR_OFS_RESET = 0x0;
      // End Module Memory
      // Begin Module Mux
        // Definitions for Mux_Mux::IC_FS_LINK_RLYS
        constexpr  XDB::REG_ADDR_TYPE IC_FS_LINK_RLYS = 0x180040;
        constexpr   XDB::REG_MASK_TYPE IC_FS_LINK_RLYS_IC_FS_LINK_RLYS = 0x1;
        constexpr   int IC_FS_LINK_RLYS_IC_FS_LINK_RLYS_OFFSET = 0;
        constexpr   int IC_FS_LINK_RLYS_IC_FS_LINK_RLYS_RESET = 0x0;
      // End Module Mux
      // Begin Module System
        // Definitions for System_System::IC_PLD_VER
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_VER = 0x180034;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_IC_PLD_VER_SEL = 0x7;
        constexpr   int IC_PLD_VER_IC_PLD_VER_SEL_OFFSET = 0;
        constexpr   int IC_PLD_VER_IC_PLD_VER_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_IC_PLD_VER_RB = 0xffff;
        constexpr   int IC_PLD_VER_IC_PLD_VER_RB_OFFSET = 0;
        constexpr   int IC_PLD_VER_IC_PLD_VER_RB_RESET = 0x0;
        // Definitions for System_System::IC_REG_TEST
        constexpr  XDB::REG_ADDR_TYPE IC_REG_TEST = 0x180038;
        constexpr   XDB::REG_MASK_TYPE IC_REG_TEST_IC_REG_TEST = 0xffff;
        constexpr   int IC_REG_TEST_IC_REG_TEST_OFFSET = 0;
        constexpr   int IC_REG_TEST_IC_REG_TEST_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_RLYS
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_RLYS = 0x18003c;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_RLYS_IC_KELVIN_RLYS = 0x1;
        constexpr   int IC_KELVIN_RLYS_IC_KELVIN_RLYS_OFFSET = 0;
        constexpr   int IC_KELVIN_RLYS_IC_KELVIN_RLYS_RESET = 0x0;
        // Definitions for System_System::IC_REG_ST
        constexpr  XDB::REG_ADDR_TYPE IC_REG_ST = 0x180044;
        constexpr   XDB::REG_MASK_TYPE IC_REG_ST_IC_REG_ST = 0x3;
        constexpr   int IC_REG_ST_IC_REG_ST_OFFSET = 0;
        constexpr   int IC_REG_ST_IC_REG_ST_RESET = 0x0;
        // Definitions for System_System::IC_CAL_HI_GUARD
        constexpr  XDB::REG_ADDR_TYPE IC_CAL_HI_GUARD = 0x180048;
        constexpr   XDB::REG_MASK_TYPE IC_CAL_HI_GUARD_IC_CAL_HI_GUARD = 0x1;
        constexpr   int IC_CAL_HI_GUARD_IC_CAL_HI_GUARD_OFFSET = 0;
        constexpr   int IC_CAL_HI_GUARD_IC_CAL_HI_GUARD_RESET = 0x0;
        // Definitions for System_System::IC_REG_SR
        constexpr  XDB::REG_ADDR_TYPE IC_REG_SR = 0x18004c;
        constexpr   XDB::REG_MASK_TYPE IC_REG_SR_IC_REG_SR = 0x1;
        constexpr   int IC_REG_SR_IC_REG_SR_OFFSET = 0;
        constexpr   int IC_REG_SR_IC_REG_SR_RESET = 0x0;
        // Definitions for System_System::IC_FS_CLAMP_REG
        constexpr  XDB::REG_ADDR_TYPE IC_FS_CLAMP_REG = 0x180050;
        constexpr   XDB::REG_MASK_TYPE IC_FS_CLAMP_REG_IC_FS_CLAMP_REG = 0x1;
        constexpr   int IC_FS_CLAMP_REG_IC_FS_CLAMP_REG_OFFSET = 0;
        constexpr   int IC_FS_CLAMP_REG_IC_FS_CLAMP_REG_RESET = 0x0;
        // Definitions for System_System::IC_HI_LO_S_SHORT
        constexpr  XDB::REG_ADDR_TYPE IC_HI_LO_S_SHORT = 0x180054;
        constexpr   XDB::REG_MASK_TYPE IC_HI_LO_S_SHORT_IC_HI_LO_S_SHORT = 0xf;
        constexpr   int IC_HI_LO_S_SHORT_IC_HI_LO_S_SHORT_OFFSET = 0;
        constexpr   int IC_HI_LO_S_SHORT_IC_HI_LO_S_SHORT_RESET = 0x0;
        // Definitions for System_System::IC_FORCE_SECURITY_ALARM
        constexpr  XDB::REG_ADDR_TYPE IC_FORCE_SECURITY_ALARM = 0x180058;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_SECURITY_ALARM_IC_FORCE_SECURITY_ALARM = 0x1;
        constexpr   int IC_FORCE_SECURITY_ALARM_IC_FORCE_SECURITY_ALARM_OFFSET = 0;
        constexpr   int IC_FORCE_SECURITY_ALARM_IC_FORCE_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_FORCE_ALARMS
        constexpr  XDB::REG_ADDR_TYPE IC_FORCE_ALARMS = 0x18005c;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_CLP = 0x1;
        constexpr   int IC_FORCE_ALARMS_CLP_OFFSET = 0;
        constexpr   int IC_FORCE_ALARMS_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_CLN = 0x2;
        constexpr   int IC_FORCE_ALARMS_CLN_OFFSET = 1;
        constexpr   int IC_FORCE_ALARMS_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_SNRD = 0x4;
        constexpr   int IC_FORCE_ALARMS_SNRD_OFFSET = 2;
        constexpr   int IC_FORCE_ALARMS_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_TOV_AMP = 0x8;
        constexpr   int IC_FORCE_ALARMS_TOV_AMP_OFFSET = 3;
        constexpr   int IC_FORCE_ALARMS_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_ADC_OVERFLOW = 0x10;
        constexpr   int IC_FORCE_ALARMS_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_FORCE_ALARMS_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_FORCE_ALARMS_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_FORCE_ALARMS_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_SV_OVERFLOW = 0x40;
        constexpr   int IC_FORCE_ALARMS_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_FORCE_ALARMS_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_SV_UNDERFLOW = 0x80;
        constexpr   int IC_FORCE_ALARMS_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_FORCE_ALARMS_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_CP_OVERFLOW = 0x100;
        constexpr   int IC_FORCE_ALARMS_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_FORCE_ALARMS_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_CP_UNDERFLOW = 0x200;
        constexpr   int IC_FORCE_ALARMS_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_FORCE_ALARMS_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_CN_OVERFLOW = 0x400;
        constexpr   int IC_FORCE_ALARMS_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_FORCE_ALARMS_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_CN_UNDERFLOW = 0x800;
        constexpr   int IC_FORCE_ALARMS_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_FORCE_ALARMS_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_SECURITY_ALARM = 0x1000;
        constexpr   int IC_FORCE_ALARMS_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_FORCE_ALARMS_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_READ_ALARM
        constexpr  XDB::REG_ADDR_TYPE IC_READ_ALARM = 0x180060;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_CLP = 0x1;
        constexpr   int IC_READ_ALARM_CLP_OFFSET = 0;
        constexpr   int IC_READ_ALARM_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_CLN = 0x2;
        constexpr   int IC_READ_ALARM_CLN_OFFSET = 1;
        constexpr   int IC_READ_ALARM_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_SNRD = 0x4;
        constexpr   int IC_READ_ALARM_SNRD_OFFSET = 2;
        constexpr   int IC_READ_ALARM_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_TOV_AMP = 0x8;
        constexpr   int IC_READ_ALARM_TOV_AMP_OFFSET = 3;
        constexpr   int IC_READ_ALARM_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_ADC_OVERFLOW = 0x10;
        constexpr   int IC_READ_ALARM_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_READ_ALARM_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_READ_ALARM_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_READ_ALARM_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_SV_OVERFLOW = 0x40;
        constexpr   int IC_READ_ALARM_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_READ_ALARM_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_SV_UNDERFLOW = 0x80;
        constexpr   int IC_READ_ALARM_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_READ_ALARM_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_CP_OVERFLOW = 0x100;
        constexpr   int IC_READ_ALARM_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_READ_ALARM_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_CP_UNDERFLOW = 0x200;
        constexpr   int IC_READ_ALARM_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_READ_ALARM_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_CN_OVERFLOW = 0x400;
        constexpr   int IC_READ_ALARM_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_READ_ALARM_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_CN_UNDERFLOW = 0x800;
        constexpr   int IC_READ_ALARM_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_READ_ALARM_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_SECURITY_ALARM = 0x1000;
        constexpr   int IC_READ_ALARM_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_READ_ALARM_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_READ_STORED_ALARM
        constexpr  XDB::REG_ADDR_TYPE IC_READ_STORED_ALARM = 0x180064;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_CLP = 0x1;
        constexpr   int IC_READ_STORED_ALARM_CLP_OFFSET = 0;
        constexpr   int IC_READ_STORED_ALARM_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_CLN = 0x2;
        constexpr   int IC_READ_STORED_ALARM_CLN_OFFSET = 1;
        constexpr   int IC_READ_STORED_ALARM_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_SNRD = 0x4;
        constexpr   int IC_READ_STORED_ALARM_SNRD_OFFSET = 2;
        constexpr   int IC_READ_STORED_ALARM_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_TOV_AMP = 0x8;
        constexpr   int IC_READ_STORED_ALARM_TOV_AMP_OFFSET = 3;
        constexpr   int IC_READ_STORED_ALARM_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_TURNED_OFF_GATES = 0x10;
        constexpr   int IC_READ_STORED_ALARM_TURNED_OFF_GATES_OFFSET = 4;
        constexpr   int IC_READ_STORED_ALARM_TURNED_OFF_GATES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_ADC_OVERFLOW = 0x10;
        constexpr   int IC_READ_STORED_ALARM_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_READ_STORED_ALARM_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_READ_STORED_ALARM_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_READ_STORED_ALARM_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_SV_OVERFLOW = 0x40;
        constexpr   int IC_READ_STORED_ALARM_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_READ_STORED_ALARM_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_SV_UNDERFLOW = 0x80;
        constexpr   int IC_READ_STORED_ALARM_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_READ_STORED_ALARM_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_CP_OVERFLOW = 0x100;
        constexpr   int IC_READ_STORED_ALARM_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_READ_STORED_ALARM_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_CP_UNDERFLOW = 0x200;
        constexpr   int IC_READ_STORED_ALARM_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_READ_STORED_ALARM_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_CN_OVERFLOW = 0x400;
        constexpr   int IC_READ_STORED_ALARM_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_READ_STORED_ALARM_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_CN_UNDERFLOW = 0x800;
        constexpr   int IC_READ_STORED_ALARM_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_READ_STORED_ALARM_CN_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_SUM_ALARM_ENABLE
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_ALARM_ENABLE = 0x180068;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_CLP = 0x1;
        constexpr   int IC_SUM_ALARM_ENABLE_CLP_OFFSET = 0;
        constexpr   int IC_SUM_ALARM_ENABLE_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_CLN = 0x2;
        constexpr   int IC_SUM_ALARM_ENABLE_CLN_OFFSET = 1;
        constexpr   int IC_SUM_ALARM_ENABLE_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_SNRD = 0x4;
        constexpr   int IC_SUM_ALARM_ENABLE_SNRD_OFFSET = 2;
        constexpr   int IC_SUM_ALARM_ENABLE_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_TOV_AMP = 0x8;
        constexpr   int IC_SUM_ALARM_ENABLE_TOV_AMP_OFFSET = 3;
        constexpr   int IC_SUM_ALARM_ENABLE_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_ADC_OVERFLOW = 0x10;
        constexpr   int IC_SUM_ALARM_ENABLE_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_SUM_ALARM_ENABLE_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_SUM_ALARM_ENABLE_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_SUM_ALARM_ENABLE_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_SV_OVERFLOW = 0x40;
        constexpr   int IC_SUM_ALARM_ENABLE_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_SUM_ALARM_ENABLE_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_SV_UNDERFLOW = 0x80;
        constexpr   int IC_SUM_ALARM_ENABLE_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_SUM_ALARM_ENABLE_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_CP_OVERFLOW = 0x100;
        constexpr   int IC_SUM_ALARM_ENABLE_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_SUM_ALARM_ENABLE_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_CP_UNDERFLOW = 0x200;
        constexpr   int IC_SUM_ALARM_ENABLE_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_SUM_ALARM_ENABLE_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_CN_OVERFLOW = 0x400;
        constexpr   int IC_SUM_ALARM_ENABLE_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_SUM_ALARM_ENABLE_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_CN_UNDERFLOW = 0x800;
        constexpr   int IC_SUM_ALARM_ENABLE_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_SUM_ALARM_ENABLE_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_SECURITY_ALARM = 0x1000;
        constexpr   int IC_SUM_ALARM_ENABLE_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_SUM_ALARM_ENABLE_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_SUM_STORE_ENABLE
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_STORE_ENABLE = 0x18006c;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_CLP = 0x1;
        constexpr   int IC_SUM_STORE_ENABLE_CLP_OFFSET = 0;
        constexpr   int IC_SUM_STORE_ENABLE_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_CLN = 0x2;
        constexpr   int IC_SUM_STORE_ENABLE_CLN_OFFSET = 1;
        constexpr   int IC_SUM_STORE_ENABLE_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_SNRD = 0x4;
        constexpr   int IC_SUM_STORE_ENABLE_SNRD_OFFSET = 2;
        constexpr   int IC_SUM_STORE_ENABLE_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_TOV_AMP = 0x8;
        constexpr   int IC_SUM_STORE_ENABLE_TOV_AMP_OFFSET = 3;
        constexpr   int IC_SUM_STORE_ENABLE_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_ADC_OVERFLOW = 0x10;
        constexpr   int IC_SUM_STORE_ENABLE_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_SUM_STORE_ENABLE_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_SUM_STORE_ENABLE_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_SUM_STORE_ENABLE_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_SV_OVERFLOW = 0x40;
        constexpr   int IC_SUM_STORE_ENABLE_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_SUM_STORE_ENABLE_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_SV_UNDERFLOW = 0x80;
        constexpr   int IC_SUM_STORE_ENABLE_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_SUM_STORE_ENABLE_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_CP_OVERFLOW = 0x100;
        constexpr   int IC_SUM_STORE_ENABLE_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_SUM_STORE_ENABLE_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_CP_UNDERFLOW = 0x200;
        constexpr   int IC_SUM_STORE_ENABLE_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_SUM_STORE_ENABLE_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_CN_OVERFLOW = 0x400;
        constexpr   int IC_SUM_STORE_ENABLE_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_SUM_STORE_ENABLE_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_CN_UNDERFLOW = 0x800;
        constexpr   int IC_SUM_STORE_ENABLE_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_SUM_STORE_ENABLE_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_SECURITY_ALARM = 0x1000;
        constexpr   int IC_SUM_STORE_ENABLE_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_SUM_STORE_ENABLE_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_STORE_ALARM_ENABLE
        constexpr  XDB::REG_ADDR_TYPE IC_STORE_ALARM_ENABLE = 0x180070;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_CLP = 0x1;
        constexpr   int IC_STORE_ALARM_ENABLE_CLP_OFFSET = 0;
        constexpr   int IC_STORE_ALARM_ENABLE_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_CLN = 0x2;
        constexpr   int IC_STORE_ALARM_ENABLE_CLN_OFFSET = 1;
        constexpr   int IC_STORE_ALARM_ENABLE_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_SNRD = 0x4;
        constexpr   int IC_STORE_ALARM_ENABLE_SNRD_OFFSET = 2;
        constexpr   int IC_STORE_ALARM_ENABLE_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_TOV_AMP = 0x8;
        constexpr   int IC_STORE_ALARM_ENABLE_TOV_AMP_OFFSET = 3;
        constexpr   int IC_STORE_ALARM_ENABLE_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_ADC_OVERFLOW = 0x10;
        constexpr   int IC_STORE_ALARM_ENABLE_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_STORE_ALARM_ENABLE_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_STORE_ALARM_ENABLE_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_STORE_ALARM_ENABLE_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_SV_OVERFLOW = 0x40;
        constexpr   int IC_STORE_ALARM_ENABLE_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_STORE_ALARM_ENABLE_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_SV_UNDERFLOW = 0x80;
        constexpr   int IC_STORE_ALARM_ENABLE_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_STORE_ALARM_ENABLE_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_CP_OVERFLOW = 0x100;
        constexpr   int IC_STORE_ALARM_ENABLE_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_STORE_ALARM_ENABLE_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_CP_UNDERFLOW = 0x200;
        constexpr   int IC_STORE_ALARM_ENABLE_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_STORE_ALARM_ENABLE_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_CN_OVERFLOW = 0x400;
        constexpr   int IC_STORE_ALARM_ENABLE_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_STORE_ALARM_ENABLE_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_CN_UNDERFLOW = 0x800;
        constexpr   int IC_STORE_ALARM_ENABLE_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_STORE_ALARM_ENABLE_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_SECURITY_ALARM = 0x1000;
        constexpr   int IC_STORE_ALARM_ENABLE_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_STORE_ALARM_ENABLE_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_CLEAR_ALARMS
        constexpr  XDB::REG_ADDR_TYPE IC_CLEAR_ALARMS = 0x180074;
        constexpr   XDB::REG_MASK_TYPE IC_CLEAR_ALARMS_CLEAR = 0x1;
        constexpr   int IC_CLEAR_ALARMS_CLEAR_OFFSET = 0;
        constexpr   int IC_CLEAR_ALARMS_CLEAR_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_TX_CNT_LO
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_TX_CNT_LO = 0x180078;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_TX_CNT_LO_IC_SERBUS_TX_CNT_LO = 0xffff;
        constexpr   int IC_SERBUS_TX_CNT_LO_IC_SERBUS_TX_CNT_LO_OFFSET = 0;
        constexpr   int IC_SERBUS_TX_CNT_LO_IC_SERBUS_TX_CNT_LO_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_TX_CNT_HI
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_TX_CNT_HI = 0x18007c;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_TX_CNT_HI_IC_SERBUS_TX_CNT_HI = 0xffff;
        constexpr   int IC_SERBUS_TX_CNT_HI_IC_SERBUS_TX_CNT_HI_OFFSET = 0;
        constexpr   int IC_SERBUS_TX_CNT_HI_IC_SERBUS_TX_CNT_HI_RESET = 0x0;
        // Definitions for System_System::IC_I_RANGE
        constexpr  XDB::REG_ADDR_TYPE IC_I_RANGE = 0x180080;
        constexpr   XDB::REG_MASK_TYPE IC_I_RANGE_IC_I_RANGE = 0x3ff;
        constexpr   int IC_I_RANGE_IC_I_RANGE_OFFSET = 0;
        constexpr   int IC_I_RANGE_IC_I_RANGE_RESET = 0x0;
        // Definitions for System_System::IC_V_RANGE
        constexpr  XDB::REG_ADDR_TYPE IC_V_RANGE = 0x180084;
        constexpr   XDB::REG_MASK_TYPE IC_V_RANGE_IC_V_RANGE = 0xf;
        constexpr   int IC_V_RANGE_IC_V_RANGE_OFFSET = 0;
        constexpr   int IC_V_RANGE_IC_V_RANGE_RESET = 0x0;
        // Definitions for System_System::IC_HOLD_REGISTER
        constexpr  XDB::REG_ADDR_TYPE IC_HOLD_REGISTER = 0x180088;
        constexpr   XDB::REG_MASK_TYPE IC_HOLD_REGISTER_SOURCE_HOLD = 0x1;
        constexpr   int IC_HOLD_REGISTER_SOURCE_HOLD_OFFSET = 0;
        constexpr   int IC_HOLD_REGISTER_SOURCE_HOLD_RESET = 0x0;
        // Definitions for System_System::IC_MODULATION_MODE
        constexpr  XDB::REG_ADDR_TYPE IC_MODULATION_MODE = 0x18008c;
        constexpr   XDB::REG_MASK_TYPE IC_MODULATION_MODE_V_MODE = 0x1;
        constexpr   int IC_MODULATION_MODE_V_MODE_OFFSET = 0;
        constexpr   int IC_MODULATION_MODE_V_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_MODULATION_MODE_I_MODE = 0x2;
        constexpr   int IC_MODULATION_MODE_I_MODE_OFFSET = 1;
        constexpr   int IC_MODULATION_MODE_I_MODE_RESET = 0x0;
        // Definitions for System_System::IC_POWER_SUPPLY
        constexpr  XDB::REG_ADDR_TYPE IC_POWER_SUPPLY = 0x180090;
        constexpr   XDB::REG_MASK_TYPE IC_POWER_SUPPLY_P36V_ON = 0x1;
        constexpr   int IC_POWER_SUPPLY_P36V_ON_OFFSET = 0;
        constexpr   int IC_POWER_SUPPLY_P36V_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_POWER_SUPPLY_P72V_ON = 0x2;
        constexpr   int IC_POWER_SUPPLY_P72V_ON_OFFSET = 1;
        constexpr   int IC_POWER_SUPPLY_P72V_ON_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_READ
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_READ = 0x180094;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_READ_KEL_HI_READ = 0x1;
        constexpr   int IC_KELVIN_READ_KEL_HI_READ_OFFSET = 0;
        constexpr   int IC_KELVIN_READ_KEL_HI_READ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_READ_KEL_LO_READ = 0x2;
        constexpr   int IC_KELVIN_READ_KEL_LO_READ_OFFSET = 1;
        constexpr   int IC_KELVIN_READ_KEL_LO_READ_RESET = 0x0;
        // Definitions for System_System::IC_COMP_READ
        constexpr  XDB::REG_ADDR_TYPE IC_COMP_READ = 0x180098;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_COMP_V1 = 0x1;
        constexpr   int IC_COMP_READ_COMP_V1_OFFSET = 0;
        constexpr   int IC_COMP_READ_COMP_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_COMP_V2 = 0x2;
        constexpr   int IC_COMP_READ_COMP_V2_OFFSET = 1;
        constexpr   int IC_COMP_READ_COMP_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_COMP_I1 = 0x4;
        constexpr   int IC_COMP_READ_COMP_I1_OFFSET = 2;
        constexpr   int IC_COMP_READ_COMP_I1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_COMP_I2 = 0x8;
        constexpr   int IC_COMP_READ_COMP_I2_OFFSET = 3;
        constexpr   int IC_COMP_READ_COMP_I2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_COMP_V_HYST = 0x10;
        constexpr   int IC_COMP_READ_COMP_V_HYST_OFFSET = 4;
        constexpr   int IC_COMP_READ_COMP_V_HYST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_COMP_I_HYST = 0x20;
        constexpr   int IC_COMP_READ_COMP_I_HYST_OFFSET = 5;
        constexpr   int IC_COMP_READ_COMP_I_HYST_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_LATCH
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_LATCH = 0x18009c;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_LATCH_KEL_HI_LATCH = 0x1;
        constexpr   int IC_KELVIN_LATCH_KEL_HI_LATCH_OFFSET = 0;
        constexpr   int IC_KELVIN_LATCH_KEL_HI_LATCH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_LATCH_KEL_LO_LATCH = 0x2;
        constexpr   int IC_KELVIN_LATCH_KEL_LO_LATCH_OFFSET = 1;
        constexpr   int IC_KELVIN_LATCH_KEL_LO_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_SOURCE_VALUE_DAC
        constexpr  XDB::REG_ADDR_TYPE IC_SOURCE_VALUE_DAC = 0x1800a0;
        constexpr   XDB::REG_MASK_TYPE IC_SOURCE_VALUE_DAC_IC_SOURCE_VALUE_DAC = 0xffff;
        constexpr   int IC_SOURCE_VALUE_DAC_IC_SOURCE_VALUE_DAC_OFFSET = 0;
        constexpr   int IC_SOURCE_VALUE_DAC_IC_SOURCE_VALUE_DAC_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_POS_DAC
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_POS_DAC = 0x1800a4;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_POS_DAC_IC_CLAMP_POS_DAC = 0xffff;
        constexpr   int IC_CLAMP_POS_DAC_IC_CLAMP_POS_DAC_OFFSET = 0;
        constexpr   int IC_CLAMP_POS_DAC_IC_CLAMP_POS_DAC_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_NEG_DAC
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_NEG_DAC = 0x1800a8;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_NEG_DAC_IC_CLAMP_NEG_DAC = 0xffff;
        constexpr   int IC_CLAMP_NEG_DAC_IC_CLAMP_NEG_DAC_OFFSET = 0;
        constexpr   int IC_CLAMP_NEG_DAC_IC_CLAMP_NEG_DAC_RESET = 0x0;
        // Definitions for System_System::IC_SOURCE_VALUE_TARGET
        constexpr  XDB::REG_ADDR_TYPE IC_SOURCE_VALUE_TARGET = 0x1800b0;
        constexpr   XDB::REG_MASK_TYPE IC_SOURCE_VALUE_TARGET_IC_SOURCE_VALUE_TARGET = 0xffff;
        constexpr   int IC_SOURCE_VALUE_TARGET_IC_SOURCE_VALUE_TARGET_OFFSET = 0;
        constexpr   int IC_SOURCE_VALUE_TARGET_IC_SOURCE_VALUE_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_POS_TARGET
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_POS_TARGET = 0x1800b4;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_POS_TARGET_IC_CLAMP_POS_TARGET = 0xffff;
        constexpr   int IC_CLAMP_POS_TARGET_IC_CLAMP_POS_TARGET_OFFSET = 0;
        constexpr   int IC_CLAMP_POS_TARGET_IC_CLAMP_POS_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_NEG_TARGET
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_NEG_TARGET = 0x1800b8;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_NEG_TARGET_IC_CLAMP_NEG_TARGET = 0xffff;
        constexpr   int IC_CLAMP_NEG_TARGET_IC_CLAMP_NEG_TARGET_OFFSET = 0;
        constexpr   int IC_CLAMP_NEG_TARGET_IC_CLAMP_NEG_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_RX_CNT_LO
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_RX_CNT_LO = 0x1800e0;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_RX_CNT_LO_IC_SERBUS_RX_CNT_LO = 0xffff;
        constexpr   int IC_SERBUS_RX_CNT_LO_IC_SERBUS_RX_CNT_LO_OFFSET = 0;
        constexpr   int IC_SERBUS_RX_CNT_LO_IC_SERBUS_RX_CNT_LO_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_RX_CNT_HI
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_RX_CNT_HI = 0x1800e4;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_RX_CNT_HI_IC_SERBUS_RX_CNT_HI = 0xffff;
        constexpr   int IC_SERBUS_RX_CNT_HI_IC_SERBUS_RX_CNT_HI_OFFSET = 0;
        constexpr   int IC_SERBUS_RX_CNT_HI_IC_SERBUS_RX_CNT_HI_RESET = 0x0;
        // Definitions for System_System::IC_PLD_BUILD
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_BUILD = 0x1800ec;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_BUILD_IC_PLD_BUILD = 0xffff;
        constexpr   int IC_PLD_BUILD_IC_PLD_BUILD_OFFSET = 0;
        constexpr   int IC_PLD_BUILD_IC_PLD_BUILD_RESET = 0x0;
        // Definitions for System_System::IC_SV_OUT_OF_RANGE
        constexpr  XDB::REG_ADDR_TYPE IC_SV_OUT_OF_RANGE = 0x1800f0;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_OF_RANGE_SV_OVERFLOW = 0x1;
        constexpr   int IC_SV_OUT_OF_RANGE_SV_OVERFLOW_OFFSET = 0;
        constexpr   int IC_SV_OUT_OF_RANGE_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_OF_RANGE_SV_UNDERFLOW = 0x2;
        constexpr   int IC_SV_OUT_OF_RANGE_SV_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_SV_OUT_OF_RANGE_SV_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_SV_OUT
        constexpr  XDB::REG_ADDR_TYPE IC_SV_OUT = 0x1800f4;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_IC_SV_OUT = 0xffff;
        constexpr   int IC_SV_OUT_IC_SV_OUT_OFFSET = 0;
        constexpr   int IC_SV_OUT_IC_SV_OUT_RESET = 0x0;
        // Definitions for System_System::IC_CL_OUT_OF_RANGE
        constexpr  XDB::REG_ADDR_TYPE IC_CL_OUT_OF_RANGE = 0x1800f8;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_CLP_OVERFLOW = 0x1;
        constexpr   int IC_CL_OUT_OF_RANGE_CLP_OVERFLOW_OFFSET = 0;
        constexpr   int IC_CL_OUT_OF_RANGE_CLP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_CLP_UNDERFLOW = 0x2;
        constexpr   int IC_CL_OUT_OF_RANGE_CLP_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_CL_OUT_OF_RANGE_CLP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_CLN_OVERFLOW = 0x4;
        constexpr   int IC_CL_OUT_OF_RANGE_CLN_OVERFLOW_OFFSET = 2;
        constexpr   int IC_CL_OUT_OF_RANGE_CLN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_CLN_UNDERFLOW = 0x8;
        constexpr   int IC_CL_OUT_OF_RANGE_CLN_UNDERFLOW_OFFSET = 3;
        constexpr   int IC_CL_OUT_OF_RANGE_CLN_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_CL_OUT
        constexpr  XDB::REG_ADDR_TYPE IC_CL_OUT = 0x1800fc;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_IC_CL_OUT = 0xffff;
        constexpr   int IC_CL_OUT_IC_CL_OUT_OFFSET = 0;
        constexpr   int IC_CL_OUT_IC_CL_OUT_RESET = 0x0;
        // Definitions for System_System::IC_SOFT_TRIGGER
        constexpr  XDB::REG_ADDR_TYPE IC_SOFT_TRIGGER = 0x180200;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_SOFT_TRIGGER_SGT = 0x1;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_SGT_OFFSET = 0;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_SOFT_TRIGGER_CGT = 0x2;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_CGT_OFFSET = 1;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_SOFT_TRIGGER_MGT = 0x4;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_MGT_OFFSET = 2;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTL = 0x8;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTL_OFFSET = 3;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTH = 0x10;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTH_OFFSET = 4;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_SOFT_TRIGGER_GTRIG = 0x20;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_GTRIG_OFFSET = 5;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_SOFT_TRIGGER_DTRIG = 0x40;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_DTRIG_OFFSET = 6;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_DTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_SOFT_TRIGGER_EXTERNAL = 0x80;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_EXTERNAL_OFFSET = 7;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_SOFT_TRIGGER_TMU = 0x100;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_TMU_OFFSET = 8;
        constexpr   int IC_SOFT_TRIGGER_SOFT_TRIGGER_TMU_RESET = 0x0;
        // Definitions for System_System::IC_SOFT_STOP
        constexpr  XDB::REG_ADDR_TYPE IC_SOFT_STOP = 0x180204;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_SOFT_STOP_SGT = 0x1;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_SGT_OFFSET = 0;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_SOFT_STOP_CGT = 0x2;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_CGT_OFFSET = 1;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_SOFT_STOP_MGT = 0x4;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_MGT_OFFSET = 2;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_SOFT_STOP_OGTL = 0x8;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_OGTL_OFFSET = 3;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_SOFT_STOP_OGTH = 0x10;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_OGTH_OFFSET = 4;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_SOFT_STOP_GTRIG = 0x20;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_GTRIG_OFFSET = 5;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_SOFT_STOP_RES = 0x40;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_RES_OFFSET = 6;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_RES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_SOFT_STOP_EXTERNAL = 0x80;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_EXTERNAL_OFFSET = 7;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_SOFT_STOP_TMU = 0x100;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_TMU_OFFSET = 8;
        constexpr   int IC_SOFT_STOP_SOFT_STOP_TMU_RESET = 0x0;
        // Definitions for System_System::IC_OGT_SELFTEST
        constexpr  XDB::REG_ADDR_TYPE IC_OGT_SELFTEST = 0x180208;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_OGT_SELFTEST_ENA = 0x1;
        constexpr   int IC_OGT_SELFTEST_OGT_SELFTEST_ENA_OFFSET = 0;
        constexpr   int IC_OGT_SELFTEST_OGT_SELFTEST_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_OGT_HIGH_FORCE = 0x2;
        constexpr   int IC_OGT_SELFTEST_OGT_HIGH_FORCE_OFFSET = 1;
        constexpr   int IC_OGT_SELFTEST_OGT_HIGH_FORCE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_OGT_HIGH_SENSE = 0x4;
        constexpr   int IC_OGT_SELFTEST_OGT_HIGH_SENSE_OFFSET = 2;
        constexpr   int IC_OGT_SELFTEST_OGT_HIGH_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_GUARD = 0x8;
        constexpr   int IC_OGT_SELFTEST_GUARD_OFFSET = 3;
        constexpr   int IC_OGT_SELFTEST_GUARD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_OGT_LOW_SENSE = 0x10;
        constexpr   int IC_OGT_SELFTEST_OGT_LOW_SENSE_OFFSET = 4;
        constexpr   int IC_OGT_SELFTEST_OGT_LOW_SENSE_RESET = 0x0;
        // Definitions for System_System::IC_TIMER_STATUS
        constexpr  XDB::REG_ADDR_TYPE IC_TIMER_STATUS = 0x18020c;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_STATUS_IC_TIMER_STATUS = 0x7f;
        constexpr   int IC_TIMER_STATUS_IC_TIMER_STATUS_OFFSET = 0;
        constexpr   int IC_TIMER_STATUS_IC_TIMER_STATUS_RESET = 0x0;
        // Definitions for System_System::IC_TIMER_RESET
        constexpr  XDB::REG_ADDR_TYPE IC_TIMER_RESET = 0x180210;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_SOFT_STOP_SGT = 0x1;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_SGT_OFFSET = 0;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_SOFT_STOP_CGT = 0x2;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_CGT_OFFSET = 1;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_SOFT_STOP_MGT = 0x4;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_MGT_OFFSET = 2;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_SOFT_STOP_OGTL = 0x8;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_OGTL_OFFSET = 3;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_SOFT_STOP_OGTH = 0x10;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_OGTH_OFFSET = 4;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_SOFT_STOP_GTRIG = 0x20;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_GTRIG_OFFSET = 5;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_NONAME = 0x40;
        constexpr   int IC_TIMER_RESET_NONAME_OFFSET = 6;
        constexpr   int IC_TIMER_RESET_NONAME_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_SOFT_STOP_EXTERNAL = 0x80;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_EXTERNAL_OFFSET = 7;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_SOFT_STOP_TMU = 0x100;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_TMU_OFFSET = 8;
        constexpr   int IC_TIMER_RESET_SOFT_STOP_TMU_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_DATA_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_LOW = 0x180300;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_LOW_IC_MEAS_DATA_LOW = 0xffff;
        constexpr   int IC_MEAS_DATA_LOW_IC_MEAS_DATA_LOW_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_LOW_IC_MEAS_DATA_LOW_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_DATA_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_HIGH = 0x180304;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_HIGH_IC_MEAS_DATA_HIGH = 0xffff;
        constexpr   int IC_MEAS_DATA_HIGH_IC_MEAS_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_HIGH_IC_MEAS_DATA_HIGH_RESET = 0x0;
        // Definitions for System_System::IC_ADC_IN_SELECT
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_IN_SELECT = 0x180308;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_IN_SELECT_ADC_IN_SEL0 = 0x1;
        constexpr   int IC_ADC_IN_SELECT_ADC_IN_SEL0_OFFSET = 0;
        constexpr   int IC_ADC_IN_SELECT_ADC_IN_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_IN_SELECT_ADC_IN_SEL1 = 0x2;
        constexpr   int IC_ADC_IN_SELECT_ADC_IN_SEL1_OFFSET = 1;
        constexpr   int IC_ADC_IN_SELECT_ADC_IN_SEL1_RESET = 0x0;
        // Definitions for System_System::IC_FILTER_SEL
        constexpr  XDB::REG_ADDR_TYPE IC_FILTER_SEL = 0x18030c;
        constexpr   XDB::REG_MASK_TYPE IC_FILTER_SEL_FILTER_SEL0 = 0x1;
        constexpr   int IC_FILTER_SEL_FILTER_SEL0_OFFSET = 0;
        constexpr   int IC_FILTER_SEL_FILTER_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FILTER_SEL_FILTER_SEL1 = 0x2;
        constexpr   int IC_FILTER_SEL_FILTER_SEL1_OFFSET = 1;
        constexpr   int IC_FILTER_SEL_FILTER_SEL1_RESET = 0x0;
        // Definitions for System_System::IC_NUM_SAMPLES
        constexpr  XDB::REG_ADDR_TYPE IC_NUM_SAMPLES = 0x180310;
        constexpr   XDB::REG_MASK_TYPE IC_NUM_SAMPLES_IC_NUM_SAMPLES = 0xffff;
        constexpr   int IC_NUM_SAMPLES_IC_NUM_SAMPLES_OFFSET = 0;
        constexpr   int IC_NUM_SAMPLES_IC_NUM_SAMPLES_RESET = 0x0;
        // Definitions for System_System::IC_DIGITIZER_MODE
        constexpr  XDB::REG_ADDR_TYPE IC_DIGITIZER_MODE = 0x180314;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_BUSY = 0x1;
        constexpr   int IC_DIGITIZER_MODE_BUSY_OFFSET = 0;
        constexpr   int IC_DIGITIZER_MODE_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_UNDERFLOW = 0x2;
        constexpr   int IC_DIGITIZER_MODE_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_DIGITIZER_MODE_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_OVERFLOW = 0x4;
        constexpr   int IC_DIGITIZER_MODE_OVERFLOW_OFFSET = 2;
        constexpr   int IC_DIGITIZER_MODE_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_ADDR_RST_MODE = 0x8;
        constexpr   int IC_DIGITIZER_MODE_ADDR_RST_MODE_OFFSET = 3;
        constexpr   int IC_DIGITIZER_MODE_ADDR_RST_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_TRIGGER_LATCH = 0x10;
        constexpr   int IC_DIGITIZER_MODE_TRIGGER_LATCH_OFFSET = 4;
        constexpr   int IC_DIGITIZER_MODE_TRIGGER_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_FREQ_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_FREQ_LOW = 0x180318;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_FREQ_LOW_IC_SAMPLE_FREQ_LOW = 0xffff;
        constexpr   int IC_SAMPLE_FREQ_LOW_IC_SAMPLE_FREQ_LOW_OFFSET = 0;
        constexpr   int IC_SAMPLE_FREQ_LOW_IC_SAMPLE_FREQ_LOW_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_FREQ_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_FREQ_HIGH = 0x18031c;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_FREQ_HIGH_IC_SAMPLE_FREQ_HIGH = 0x7f;
        constexpr   int IC_SAMPLE_FREQ_HIGH_IC_SAMPLE_FREQ_HIGH_OFFSET = 0;
        constexpr   int IC_SAMPLE_FREQ_HIGH_IC_SAMPLE_FREQ_HIGH_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_COUNT
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_COUNT = 0x180320;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_COUNT_IC_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_SAMPLE_COUNT_IC_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_SAMPLE_COUNT_IC_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for System_System::IC_RESET_RAM_ADDR
        constexpr  XDB::REG_ADDR_TYPE IC_RESET_RAM_ADDR = 0x180324;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_RESET_SMPLRAM_ADDR = 0x1;
        constexpr   int IC_RESET_RAM_ADDR_RESET_SMPLRAM_ADDR_OFFSET = 0;
        constexpr   int IC_RESET_RAM_ADDR_RESET_SMPLRAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_RESET_MEASRAM_ADDR = 0x2;
        constexpr   int IC_RESET_RAM_ADDR_RESET_MEASRAM_ADDR_OFFSET = 1;
        constexpr   int IC_RESET_RAM_ADDR_RESET_MEASRAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_RESET_TRIGGER_LATCH = 0x4;
        constexpr   int IC_RESET_RAM_ADDR_RESET_TRIGGER_LATCH_OFFSET = 2;
        constexpr   int IC_RESET_RAM_ADDR_RESET_TRIGGER_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_RAM_ADDR
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_RAM_ADDR = 0x180328;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_RAM_ADDR_MEAS_RAM_ADDR = 0x1fff;
        constexpr   int IC_MEAS_RAM_ADDR_MEAS_RAM_ADDR_OFFSET = 0;
        constexpr   int IC_MEAS_RAM_ADDR_MEAS_RAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_RAM_ADDR_MEAS_RAM_ADDR_VALID = 0x2000;
        constexpr   int IC_MEAS_RAM_ADDR_MEAS_RAM_ADDR_VALID_OFFSET = 13;
        constexpr   int IC_MEAS_RAM_ADDR_MEAS_RAM_ADDR_VALID_RESET = 0x0;
        // Definitions for System_System::IC_DIG_RAM_POS
        constexpr  XDB::REG_ADDR_TYPE IC_DIG_RAM_POS = 0x18032c;
        constexpr   XDB::REG_MASK_TYPE IC_DIG_RAM_POS_IC_DIG_RAM_POS = 0x3fff;
        constexpr   int IC_DIG_RAM_POS_IC_DIG_RAM_POS_OFFSET = 0;
        constexpr   int IC_DIG_RAM_POS_IC_DIG_RAM_POS_RESET = 0x0;
        // Definitions for System_System::IC_ADC_VALUE
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_VALUE = 0x180330;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_VALUE_IC_ADC_VALUE = 0xffff;
        constexpr   int IC_ADC_VALUE_IC_ADC_VALUE_OFFSET = 0;
        constexpr   int IC_ADC_VALUE_IC_ADC_VALUE_RESET = 0x0;
        // Definitions for System_System::IC_ADC_TESTREG2
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_TESTREG2 = 0x180334;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TESTREG2_IC_ADC_TESTREG2 = 0xffff;
        constexpr   int IC_ADC_TESTREG2_IC_ADC_TESTREG2_OFFSET = 0;
        constexpr   int IC_ADC_TESTREG2_IC_ADC_TESTREG2_RESET = 0x0;
        // Definitions for System_System::IC_DA_TEST_REG
        constexpr  XDB::REG_ADDR_TYPE IC_DA_TEST_REG = 0x180338;
        constexpr   XDB::REG_MASK_TYPE IC_DA_TEST_REG_IC_DA_TEST_REG = 0xff;
        constexpr   int IC_DA_TEST_REG_IC_DA_TEST_REG_OFFSET = 0;
        constexpr   int IC_DA_TEST_REG_IC_DA_TEST_REG_RESET = 0x0;
        // Definitions for System_System::IC_DIFF_AMP_RANGE
        constexpr  XDB::REG_ADDR_TYPE IC_DIFF_AMP_RANGE = 0x180340;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_RANGE0 = 0x1;
        constexpr   int IC_DIFF_AMP_RANGE_RANGE0_OFFSET = 0;
        constexpr   int IC_DIFF_AMP_RANGE_RANGE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_RANGE1 = 0x2;
        constexpr   int IC_DIFF_AMP_RANGE_RANGE1_OFFSET = 1;
        constexpr   int IC_DIFF_AMP_RANGE_RANGE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_EXT_SEL = 0x1f;
        constexpr   int IC_DIFF_AMP_RANGE_EXT_SEL_OFFSET = 0;
        constexpr   int IC_DIFF_AMP_RANGE_EXT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_EXT_INVERT = 0x20;
        constexpr   int IC_DIFF_AMP_RANGE_EXT_INVERT_OFFSET = 5;
        constexpr   int IC_DIFF_AMP_RANGE_EXT_INVERT_RESET = 0x0;
      // End Module System
      // Begin Module Tmu
        // Definitions for Tmu_Tmu::IC_TMU_MODE
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_MODE = 0x180600;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_MODE_TMU_MODE = 0x1;
        constexpr   int IC_TMU_MODE_TMU_MODE_OFFSET = 0;
        constexpr   int IC_TMU_MODE_TMU_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_MODE_IC_START_POLARITY = 0x2;
        constexpr   int IC_TMU_MODE_IC_START_POLARITY_OFFSET = 1;
        constexpr   int IC_TMU_MODE_IC_START_POLARITY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_MODE_IC_STOP_POLARITY = 0x4;
        constexpr   int IC_TMU_MODE_IC_STOP_POLARITY_OFFSET = 2;
        constexpr   int IC_TMU_MODE_IC_STOP_POLARITY_RESET = 0x0;
        // Definitions for Tmu_Tmu::IC_TMU_START_STOP_SEL
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_START_STOP_SEL = 0x180604;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_START_STOP_SEL_IC_TMU_START_STOP_SEL = 0xffff;
        constexpr   int IC_TMU_START_STOP_SEL_IC_TMU_START_STOP_SEL_OFFSET = 0;
        constexpr   int IC_TMU_START_STOP_SEL_IC_TMU_START_STOP_SEL_RESET = 0x0;
        // Definitions for Tmu_Tmu::IC_TMU_DATA_HIGH
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_DATA_HIGH = 0x180608;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_DATA_HIGH_IC_TMU_DATA_HIGH = 0xffff;
        constexpr   int IC_TMU_DATA_HIGH_IC_TMU_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_TMU_DATA_HIGH_IC_TMU_DATA_HIGH_RESET = 0x0;
        // Definitions for Tmu_Tmu::IC_TMU_DATA_LOW
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_DATA_LOW = 0x18060c;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_DATA_LOW_IC_TMU_DATA_LOW = 0xffff;
        constexpr   int IC_TMU_DATA_LOW_IC_TMU_DATA_LOW_OFFSET = 0;
        constexpr   int IC_TMU_DATA_LOW_IC_TMU_DATA_LOW_RESET = 0x0;
        // Definitions for Tmu_Tmu::IC_TMU_STOP_CNT
        constexpr  XDB::REG_ADDR_TYPE IC_TMU_STOP_CNT = 0x180610;
        constexpr   XDB::REG_MASK_TYPE IC_TMU_STOP_CNT_IC_TMU_STOP_CNT = 0xffff;
        constexpr   int IC_TMU_STOP_CNT_IC_TMU_STOP_CNT_OFFSET = 0;
        constexpr   int IC_TMU_STOP_CNT_IC_TMU_STOP_CNT_RESET = 0x0;
      // End Module Tmu
      // Begin Module Trigger
        // Definitions for Trigger_Trigger::IC_TRIGGER_DIR_RD
        constexpr  XDB::REG_ADDR_TYPE IC_TRIGGER_DIR_RD = 0x180a00;
        constexpr   XDB::REG_MASK_TYPE IC_TRIGGER_DIR_RD_IC_TRIGGER_DIR_RD = 0xffff;
        constexpr   int IC_TRIGGER_DIR_RD_IC_TRIGGER_DIR_RD_OFFSET = 0;
        constexpr   int IC_TRIGGER_DIR_RD_IC_TRIGGER_DIR_RD_RESET = 0x0;
        // Definitions for Trigger_Trigger::IC_TRIGGER_MUX
        constexpr  XDB::REG_ADDR_TYPE IC_TRIGGER_MUX = 0x180a40;
        constexpr   XDB::REG_MASK_TYPE IC_TRIGGER_MUX_TRIGGERX_MUX = 0x7;
        constexpr   int IC_TRIGGER_MUX_TRIGGERX_MUX_OFFSET = 0;
        constexpr   int IC_TRIGGER_MUX_TRIGGERX_MUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TRIGGER_MUX_TRIGGERX_INV = 0x8;
        constexpr   int IC_TRIGGER_MUX_TRIGGERX_INV_OFFSET = 3;
        constexpr   int IC_TRIGGER_MUX_TRIGGERX_INV_RESET = 0x0;
      // End Module Trigger
      // Begin Module Memory
        // Definitions for Memory_Memory::IC_RAM_ADDR_4
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_ADDR_4 = 0x1a04a0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_4_RAM_ADDR = 0x1fff;
        constexpr   int IC_RAM_ADDR_4_RAM_ADDR_OFFSET = 0;
        constexpr   int IC_RAM_ADDR_4_RAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_4_RAM_ACCESS_MODE = 0x6000;
        constexpr   int IC_RAM_ADDR_4_RAM_ACCESS_MODE_OFFSET = 13;
        constexpr   int IC_RAM_ADDR_4_RAM_ACCESS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_4_UP_DN = 0x8000;
        constexpr   int IC_RAM_ADDR_4_UP_DN_OFFSET = 15;
        constexpr   int IC_RAM_ADDR_4_UP_DN_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DATA_4
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DATA_4 = 0x1a04a4;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DATA_4_IC_RAM_DATA = 0xffff;
        constexpr   int IC_RAM_DATA_4_IC_RAM_DATA_OFFSET = 0;
        constexpr   int IC_RAM_DATA_4_IC_RAM_DATA_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DATA_HIGH_4
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DATA_HIGH_4 = 0x1a04a8;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DATA_HIGH_4_IC_RAM_DATA_HIGH = 0x3;
        constexpr   int IC_RAM_DATA_HIGH_4_IC_RAM_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_RAM_DATA_HIGH_4_IC_RAM_DATA_HIGH_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DISTRIBUTION_4
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DISTRIBUTION_4 = 0x1a04ac;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_4_RAM_BLOCK0 = 0x3;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK0_OFFSET = 0;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_4_RAM_BLOCK1 = 0xc;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK1_OFFSET = 2;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_4_RAM_BLOCK2 = 0x30;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK2_OFFSET = 4;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_4_RAM_BLOCK3 = 0xc0;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK3_OFFSET = 6;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_4_RAM_BLOCK4 = 0x300;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK4_OFFSET = 8;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_4_RAM_BLOCK5 = 0xc00;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK5_OFFSET = 10;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_4_RAM_BLOCK6 = 0x3000;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK6_OFFSET = 12;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_4_RAM_BLOCK7 = 0xc000;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK7_OFFSET = 14;
        constexpr   int IC_RAM_DISTRIBUTION_4_RAM_BLOCK7_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_GEN_ADDR_OFS_4
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_GEN_ADDR_OFS_4 = 0x1a04b0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_GEN_ADDR_OFS_4_IC_RAM_GEN_ADDR_OFS = 0x1fff;
        constexpr   int IC_RAM_GEN_ADDR_OFS_4_IC_RAM_GEN_ADDR_OFS_OFFSET = 0;
        constexpr   int IC_RAM_GEN_ADDR_OFS_4_IC_RAM_GEN_ADDR_OFS_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_TMU_ADDR_OFS_4
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_TMU_ADDR_OFS_4 = 0x1a04b4;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_TMU_ADDR_OFS_4_IC_RAM_TMU_ADDR_OFS = 0x1fff;
        constexpr   int IC_RAM_TMU_ADDR_OFS_4_IC_RAM_TMU_ADDR_OFS_OFFSET = 0;
        constexpr   int IC_RAM_TMU_ADDR_OFS_4_IC_RAM_TMU_ADDR_OFS_RESET = 0x0;
      // End Module Memory
      // Begin Module Memory
        // Definitions for Memory_Memory::IC_RAM_ADDR_8
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_ADDR_8 = 0x1c04a0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_8_RAM_ADDR = 0x1fff;
        constexpr   int IC_RAM_ADDR_8_RAM_ADDR_OFFSET = 0;
        constexpr   int IC_RAM_ADDR_8_RAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_8_RAM_ACCESS_MODE = 0x6000;
        constexpr   int IC_RAM_ADDR_8_RAM_ACCESS_MODE_OFFSET = 13;
        constexpr   int IC_RAM_ADDR_8_RAM_ACCESS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_8_UP_DN = 0x8000;
        constexpr   int IC_RAM_ADDR_8_UP_DN_OFFSET = 15;
        constexpr   int IC_RAM_ADDR_8_UP_DN_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DATA_8
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DATA_8 = 0x1c04a4;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DATA_8_IC_RAM_DATA = 0xffff;
        constexpr   int IC_RAM_DATA_8_IC_RAM_DATA_OFFSET = 0;
        constexpr   int IC_RAM_DATA_8_IC_RAM_DATA_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DATA_HIGH_8
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DATA_HIGH_8 = 0x1c04a8;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DATA_HIGH_8_IC_RAM_DATA_HIGH = 0x3;
        constexpr   int IC_RAM_DATA_HIGH_8_IC_RAM_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_RAM_DATA_HIGH_8_IC_RAM_DATA_HIGH_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DISTRIBUTION_8
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DISTRIBUTION_8 = 0x1c04ac;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_8_RAM_BLOCK0 = 0x3;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK0_OFFSET = 0;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_8_RAM_BLOCK1 = 0xc;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK1_OFFSET = 2;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_8_RAM_BLOCK2 = 0x30;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK2_OFFSET = 4;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_8_RAM_BLOCK3 = 0xc0;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK3_OFFSET = 6;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_8_RAM_BLOCK4 = 0x300;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK4_OFFSET = 8;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_8_RAM_BLOCK5 = 0xc00;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK5_OFFSET = 10;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_8_RAM_BLOCK6 = 0x3000;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK6_OFFSET = 12;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_8_RAM_BLOCK7 = 0xc000;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK7_OFFSET = 14;
        constexpr   int IC_RAM_DISTRIBUTION_8_RAM_BLOCK7_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_GEN_ADDR_OFS_8
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_GEN_ADDR_OFS_8 = 0x1c04b0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_GEN_ADDR_OFS_8_IC_RAM_GEN_ADDR_OFS = 0x1fff;
        constexpr   int IC_RAM_GEN_ADDR_OFS_8_IC_RAM_GEN_ADDR_OFS_OFFSET = 0;
        constexpr   int IC_RAM_GEN_ADDR_OFS_8_IC_RAM_GEN_ADDR_OFS_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_TMU_ADDR_OFS_8
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_TMU_ADDR_OFS_8 = 0x1c04b4;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_TMU_ADDR_OFS_8_IC_RAM_TMU_ADDR_OFS = 0x1fff;
        constexpr   int IC_RAM_TMU_ADDR_OFS_8_IC_RAM_TMU_ADDR_OFS_OFFSET = 0;
        constexpr   int IC_RAM_TMU_ADDR_OFS_8_IC_RAM_TMU_ADDR_OFS_RESET = 0x0;
      // End Module Memory
      // Begin Module Memory
        // Definitions for Memory_Memory::IC_RAM_ADDR_12
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_ADDR_12 = 0x1e04a0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_12_RAM_ADDR = 0x1fff;
        constexpr   int IC_RAM_ADDR_12_RAM_ADDR_OFFSET = 0;
        constexpr   int IC_RAM_ADDR_12_RAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_12_RAM_ACCESS_MODE = 0x6000;
        constexpr   int IC_RAM_ADDR_12_RAM_ACCESS_MODE_OFFSET = 13;
        constexpr   int IC_RAM_ADDR_12_RAM_ACCESS_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_ADDR_12_UP_DN = 0x8000;
        constexpr   int IC_RAM_ADDR_12_UP_DN_OFFSET = 15;
        constexpr   int IC_RAM_ADDR_12_UP_DN_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DATA_12
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DATA_12 = 0x1e04a4;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DATA_12_IC_RAM_DATA = 0xffff;
        constexpr   int IC_RAM_DATA_12_IC_RAM_DATA_OFFSET = 0;
        constexpr   int IC_RAM_DATA_12_IC_RAM_DATA_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DATA_HIGH_12
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DATA_HIGH_12 = 0x1e04a8;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DATA_HIGH_12_IC_RAM_DATA_HIGH = 0x3;
        constexpr   int IC_RAM_DATA_HIGH_12_IC_RAM_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_RAM_DATA_HIGH_12_IC_RAM_DATA_HIGH_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_DISTRIBUTION_12
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_DISTRIBUTION_12 = 0x1e04ac;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_12_RAM_BLOCK0 = 0x3;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK0_OFFSET = 0;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_12_RAM_BLOCK1 = 0xc;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK1_OFFSET = 2;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_12_RAM_BLOCK2 = 0x30;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK2_OFFSET = 4;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_12_RAM_BLOCK3 = 0xc0;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK3_OFFSET = 6;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_12_RAM_BLOCK4 = 0x300;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK4_OFFSET = 8;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_12_RAM_BLOCK5 = 0xc00;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK5_OFFSET = 10;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_12_RAM_BLOCK6 = 0x3000;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK6_OFFSET = 12;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_DISTRIBUTION_12_RAM_BLOCK7 = 0xc000;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK7_OFFSET = 14;
        constexpr   int IC_RAM_DISTRIBUTION_12_RAM_BLOCK7_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_GEN_ADDR_OFS_12
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_GEN_ADDR_OFS_12 = 0x1e04b0;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_GEN_ADDR_OFS_12_IC_RAM_GEN_ADDR_OFS = 0x1fff;
        constexpr   int IC_RAM_GEN_ADDR_OFS_12_IC_RAM_GEN_ADDR_OFS_OFFSET = 0;
        constexpr   int IC_RAM_GEN_ADDR_OFS_12_IC_RAM_GEN_ADDR_OFS_RESET = 0x0;
        // Definitions for Memory_Memory::IC_RAM_TMU_ADDR_OFS_12
        constexpr  XDB::REG_ADDR_TYPE IC_RAM_TMU_ADDR_OFS_12 = 0x1e04b4;
        constexpr   XDB::REG_MASK_TYPE IC_RAM_TMU_ADDR_OFS_12_IC_RAM_TMU_ADDR_OFS = 0x1fff;
        constexpr   int IC_RAM_TMU_ADDR_OFS_12_IC_RAM_TMU_ADDR_OFS_OFFSET = 0;
        constexpr   int IC_RAM_TMU_ADDR_OFS_12_IC_RAM_TMU_ADDR_OFS_RESET = 0x0;
      // End Module Memory
      // Begin Module System
        // Definitions for System_System::IC_PLD_VER_4
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_VER_4 = 0x1a0034;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_4_IC_PLD_VER_SEL = 0x7;
        constexpr   int IC_PLD_VER_4_IC_PLD_VER_SEL_OFFSET = 0;
        constexpr   int IC_PLD_VER_4_IC_PLD_VER_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_4_IC_PLD_VER_RB = 0xffff;
        constexpr   int IC_PLD_VER_4_IC_PLD_VER_RB_OFFSET = 0;
        constexpr   int IC_PLD_VER_4_IC_PLD_VER_RB_RESET = 0x0;
        // Definitions for System_System::IC_REG_TEST_4
        constexpr  XDB::REG_ADDR_TYPE IC_REG_TEST_4 = 0x1a0038;
        constexpr   XDB::REG_MASK_TYPE IC_REG_TEST_4_IC_REG_TEST = 0xffff;
        constexpr   int IC_REG_TEST_4_IC_REG_TEST_OFFSET = 0;
        constexpr   int IC_REG_TEST_4_IC_REG_TEST_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_RLYS_4
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_RLYS_4 = 0x1a003c;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_RLYS_4_IC_KELVIN_RLYS = 0x1;
        constexpr   int IC_KELVIN_RLYS_4_IC_KELVIN_RLYS_OFFSET = 0;
        constexpr   int IC_KELVIN_RLYS_4_IC_KELVIN_RLYS_RESET = 0x0;
        // Definitions for System_System::IC_REG_ST_4
        constexpr  XDB::REG_ADDR_TYPE IC_REG_ST_4 = 0x1a0044;
        constexpr   XDB::REG_MASK_TYPE IC_REG_ST_4_IC_REG_ST = 0x3;
        constexpr   int IC_REG_ST_4_IC_REG_ST_OFFSET = 0;
        constexpr   int IC_REG_ST_4_IC_REG_ST_RESET = 0x0;
        // Definitions for System_System::IC_CAL_HI_GUARD_4
        constexpr  XDB::REG_ADDR_TYPE IC_CAL_HI_GUARD_4 = 0x1a0048;
        constexpr   XDB::REG_MASK_TYPE IC_CAL_HI_GUARD_4_IC_CAL_HI_GUARD = 0x1;
        constexpr   int IC_CAL_HI_GUARD_4_IC_CAL_HI_GUARD_OFFSET = 0;
        constexpr   int IC_CAL_HI_GUARD_4_IC_CAL_HI_GUARD_RESET = 0x0;
        // Definitions for System_System::IC_REG_SR_4
        constexpr  XDB::REG_ADDR_TYPE IC_REG_SR_4 = 0x1a004c;
        constexpr   XDB::REG_MASK_TYPE IC_REG_SR_4_IC_REG_SR = 0x1;
        constexpr   int IC_REG_SR_4_IC_REG_SR_OFFSET = 0;
        constexpr   int IC_REG_SR_4_IC_REG_SR_RESET = 0x0;
        // Definitions for System_System::IC_FS_CLAMP_REG_4
        constexpr  XDB::REG_ADDR_TYPE IC_FS_CLAMP_REG_4 = 0x1a0050;
        constexpr   XDB::REG_MASK_TYPE IC_FS_CLAMP_REG_4_IC_FS_CLAMP_REG = 0x1;
        constexpr   int IC_FS_CLAMP_REG_4_IC_FS_CLAMP_REG_OFFSET = 0;
        constexpr   int IC_FS_CLAMP_REG_4_IC_FS_CLAMP_REG_RESET = 0x0;
        // Definitions for System_System::IC_HI_LO_S_SHORT_4
        constexpr  XDB::REG_ADDR_TYPE IC_HI_LO_S_SHORT_4 = 0x1a0054;
        constexpr   XDB::REG_MASK_TYPE IC_HI_LO_S_SHORT_4_IC_HI_LO_S_SHORT = 0xf;
        constexpr   int IC_HI_LO_S_SHORT_4_IC_HI_LO_S_SHORT_OFFSET = 0;
        constexpr   int IC_HI_LO_S_SHORT_4_IC_HI_LO_S_SHORT_RESET = 0x0;
        // Definitions for System_System::IC_FORCE_SECURITY_ALARM_4
        constexpr  XDB::REG_ADDR_TYPE IC_FORCE_SECURITY_ALARM_4 = 0x1a0058;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_SECURITY_ALARM_4_IC_FORCE_SECURITY_ALARM = 0x1;
        constexpr   int IC_FORCE_SECURITY_ALARM_4_IC_FORCE_SECURITY_ALARM_OFFSET = 0;
        constexpr   int IC_FORCE_SECURITY_ALARM_4_IC_FORCE_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_FORCE_ALARMS_4
        constexpr  XDB::REG_ADDR_TYPE IC_FORCE_ALARMS_4 = 0x1a005c;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_CLP = 0x1;
        constexpr   int IC_FORCE_ALARMS_4_CLP_OFFSET = 0;
        constexpr   int IC_FORCE_ALARMS_4_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_CLN = 0x2;
        constexpr   int IC_FORCE_ALARMS_4_CLN_OFFSET = 1;
        constexpr   int IC_FORCE_ALARMS_4_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_SNRD = 0x4;
        constexpr   int IC_FORCE_ALARMS_4_SNRD_OFFSET = 2;
        constexpr   int IC_FORCE_ALARMS_4_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_TOV_AMP = 0x8;
        constexpr   int IC_FORCE_ALARMS_4_TOV_AMP_OFFSET = 3;
        constexpr   int IC_FORCE_ALARMS_4_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_ADC_OVERFLOW = 0x10;
        constexpr   int IC_FORCE_ALARMS_4_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_FORCE_ALARMS_4_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_FORCE_ALARMS_4_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_FORCE_ALARMS_4_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_SV_OVERFLOW = 0x40;
        constexpr   int IC_FORCE_ALARMS_4_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_FORCE_ALARMS_4_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_SV_UNDERFLOW = 0x80;
        constexpr   int IC_FORCE_ALARMS_4_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_FORCE_ALARMS_4_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_CP_OVERFLOW = 0x100;
        constexpr   int IC_FORCE_ALARMS_4_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_FORCE_ALARMS_4_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_CP_UNDERFLOW = 0x200;
        constexpr   int IC_FORCE_ALARMS_4_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_FORCE_ALARMS_4_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_CN_OVERFLOW = 0x400;
        constexpr   int IC_FORCE_ALARMS_4_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_FORCE_ALARMS_4_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_CN_UNDERFLOW = 0x800;
        constexpr   int IC_FORCE_ALARMS_4_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_FORCE_ALARMS_4_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_4_SECURITY_ALARM = 0x1000;
        constexpr   int IC_FORCE_ALARMS_4_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_FORCE_ALARMS_4_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_READ_ALARM_4
        constexpr  XDB::REG_ADDR_TYPE IC_READ_ALARM_4 = 0x1a0060;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_CLP = 0x1;
        constexpr   int IC_READ_ALARM_4_CLP_OFFSET = 0;
        constexpr   int IC_READ_ALARM_4_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_CLN = 0x2;
        constexpr   int IC_READ_ALARM_4_CLN_OFFSET = 1;
        constexpr   int IC_READ_ALARM_4_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_SNRD = 0x4;
        constexpr   int IC_READ_ALARM_4_SNRD_OFFSET = 2;
        constexpr   int IC_READ_ALARM_4_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_TOV_AMP = 0x8;
        constexpr   int IC_READ_ALARM_4_TOV_AMP_OFFSET = 3;
        constexpr   int IC_READ_ALARM_4_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_ADC_OVERFLOW = 0x10;
        constexpr   int IC_READ_ALARM_4_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_READ_ALARM_4_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_READ_ALARM_4_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_READ_ALARM_4_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_SV_OVERFLOW = 0x40;
        constexpr   int IC_READ_ALARM_4_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_READ_ALARM_4_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_SV_UNDERFLOW = 0x80;
        constexpr   int IC_READ_ALARM_4_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_READ_ALARM_4_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_CP_OVERFLOW = 0x100;
        constexpr   int IC_READ_ALARM_4_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_READ_ALARM_4_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_CP_UNDERFLOW = 0x200;
        constexpr   int IC_READ_ALARM_4_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_READ_ALARM_4_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_CN_OVERFLOW = 0x400;
        constexpr   int IC_READ_ALARM_4_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_READ_ALARM_4_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_CN_UNDERFLOW = 0x800;
        constexpr   int IC_READ_ALARM_4_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_READ_ALARM_4_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_4_SECURITY_ALARM = 0x1000;
        constexpr   int IC_READ_ALARM_4_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_READ_ALARM_4_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_READ_STORED_ALARM_4
        constexpr  XDB::REG_ADDR_TYPE IC_READ_STORED_ALARM_4 = 0x1a0064;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_CLP = 0x1;
        constexpr   int IC_READ_STORED_ALARM_4_CLP_OFFSET = 0;
        constexpr   int IC_READ_STORED_ALARM_4_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_CLN = 0x2;
        constexpr   int IC_READ_STORED_ALARM_4_CLN_OFFSET = 1;
        constexpr   int IC_READ_STORED_ALARM_4_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_SNRD = 0x4;
        constexpr   int IC_READ_STORED_ALARM_4_SNRD_OFFSET = 2;
        constexpr   int IC_READ_STORED_ALARM_4_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_TOV_AMP = 0x8;
        constexpr   int IC_READ_STORED_ALARM_4_TOV_AMP_OFFSET = 3;
        constexpr   int IC_READ_STORED_ALARM_4_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_TURNED_OFF_GATES = 0x10;
        constexpr   int IC_READ_STORED_ALARM_4_TURNED_OFF_GATES_OFFSET = 4;
        constexpr   int IC_READ_STORED_ALARM_4_TURNED_OFF_GATES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_ADC_OVERFLOW = 0x10;
        constexpr   int IC_READ_STORED_ALARM_4_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_READ_STORED_ALARM_4_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_READ_STORED_ALARM_4_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_READ_STORED_ALARM_4_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_SV_OVERFLOW = 0x40;
        constexpr   int IC_READ_STORED_ALARM_4_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_READ_STORED_ALARM_4_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_SV_UNDERFLOW = 0x80;
        constexpr   int IC_READ_STORED_ALARM_4_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_READ_STORED_ALARM_4_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_CP_OVERFLOW = 0x100;
        constexpr   int IC_READ_STORED_ALARM_4_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_READ_STORED_ALARM_4_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_CP_UNDERFLOW = 0x200;
        constexpr   int IC_READ_STORED_ALARM_4_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_READ_STORED_ALARM_4_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_CN_OVERFLOW = 0x400;
        constexpr   int IC_READ_STORED_ALARM_4_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_READ_STORED_ALARM_4_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_4_CN_UNDERFLOW = 0x800;
        constexpr   int IC_READ_STORED_ALARM_4_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_READ_STORED_ALARM_4_CN_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_SUM_ALARM_ENABLE_4
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_ALARM_ENABLE_4 = 0x1a0068;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_CLP = 0x1;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CLP_OFFSET = 0;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_CLN = 0x2;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CLN_OFFSET = 1;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_SNRD = 0x4;
        constexpr   int IC_SUM_ALARM_ENABLE_4_SNRD_OFFSET = 2;
        constexpr   int IC_SUM_ALARM_ENABLE_4_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_TOV_AMP = 0x8;
        constexpr   int IC_SUM_ALARM_ENABLE_4_TOV_AMP_OFFSET = 3;
        constexpr   int IC_SUM_ALARM_ENABLE_4_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_ADC_OVERFLOW = 0x10;
        constexpr   int IC_SUM_ALARM_ENABLE_4_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_SUM_ALARM_ENABLE_4_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_SUM_ALARM_ENABLE_4_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_SUM_ALARM_ENABLE_4_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_SV_OVERFLOW = 0x40;
        constexpr   int IC_SUM_ALARM_ENABLE_4_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_SUM_ALARM_ENABLE_4_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_SV_UNDERFLOW = 0x80;
        constexpr   int IC_SUM_ALARM_ENABLE_4_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_SUM_ALARM_ENABLE_4_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_CP_OVERFLOW = 0x100;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_CP_UNDERFLOW = 0x200;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_CN_OVERFLOW = 0x400;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_CN_UNDERFLOW = 0x800;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_SUM_ALARM_ENABLE_4_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_4_SECURITY_ALARM = 0x1000;
        constexpr   int IC_SUM_ALARM_ENABLE_4_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_SUM_ALARM_ENABLE_4_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_SUM_STORE_ENABLE_4
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_STORE_ENABLE_4 = 0x1a006c;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_CLP = 0x1;
        constexpr   int IC_SUM_STORE_ENABLE_4_CLP_OFFSET = 0;
        constexpr   int IC_SUM_STORE_ENABLE_4_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_CLN = 0x2;
        constexpr   int IC_SUM_STORE_ENABLE_4_CLN_OFFSET = 1;
        constexpr   int IC_SUM_STORE_ENABLE_4_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_SNRD = 0x4;
        constexpr   int IC_SUM_STORE_ENABLE_4_SNRD_OFFSET = 2;
        constexpr   int IC_SUM_STORE_ENABLE_4_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_TOV_AMP = 0x8;
        constexpr   int IC_SUM_STORE_ENABLE_4_TOV_AMP_OFFSET = 3;
        constexpr   int IC_SUM_STORE_ENABLE_4_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_ADC_OVERFLOW = 0x10;
        constexpr   int IC_SUM_STORE_ENABLE_4_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_SUM_STORE_ENABLE_4_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_SUM_STORE_ENABLE_4_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_SUM_STORE_ENABLE_4_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_SV_OVERFLOW = 0x40;
        constexpr   int IC_SUM_STORE_ENABLE_4_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_SUM_STORE_ENABLE_4_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_SV_UNDERFLOW = 0x80;
        constexpr   int IC_SUM_STORE_ENABLE_4_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_SUM_STORE_ENABLE_4_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_CP_OVERFLOW = 0x100;
        constexpr   int IC_SUM_STORE_ENABLE_4_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_SUM_STORE_ENABLE_4_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_CP_UNDERFLOW = 0x200;
        constexpr   int IC_SUM_STORE_ENABLE_4_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_SUM_STORE_ENABLE_4_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_CN_OVERFLOW = 0x400;
        constexpr   int IC_SUM_STORE_ENABLE_4_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_SUM_STORE_ENABLE_4_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_CN_UNDERFLOW = 0x800;
        constexpr   int IC_SUM_STORE_ENABLE_4_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_SUM_STORE_ENABLE_4_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_4_SECURITY_ALARM = 0x1000;
        constexpr   int IC_SUM_STORE_ENABLE_4_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_SUM_STORE_ENABLE_4_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_STORE_ALARM_ENABLE_4
        constexpr  XDB::REG_ADDR_TYPE IC_STORE_ALARM_ENABLE_4 = 0x1a0070;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_CLP = 0x1;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CLP_OFFSET = 0;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_CLN = 0x2;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CLN_OFFSET = 1;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_SNRD = 0x4;
        constexpr   int IC_STORE_ALARM_ENABLE_4_SNRD_OFFSET = 2;
        constexpr   int IC_STORE_ALARM_ENABLE_4_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_TOV_AMP = 0x8;
        constexpr   int IC_STORE_ALARM_ENABLE_4_TOV_AMP_OFFSET = 3;
        constexpr   int IC_STORE_ALARM_ENABLE_4_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_ADC_OVERFLOW = 0x10;
        constexpr   int IC_STORE_ALARM_ENABLE_4_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_STORE_ALARM_ENABLE_4_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_STORE_ALARM_ENABLE_4_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_STORE_ALARM_ENABLE_4_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_SV_OVERFLOW = 0x40;
        constexpr   int IC_STORE_ALARM_ENABLE_4_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_STORE_ALARM_ENABLE_4_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_SV_UNDERFLOW = 0x80;
        constexpr   int IC_STORE_ALARM_ENABLE_4_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_STORE_ALARM_ENABLE_4_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_CP_OVERFLOW = 0x100;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_CP_UNDERFLOW = 0x200;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_CN_OVERFLOW = 0x400;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_CN_UNDERFLOW = 0x800;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_STORE_ALARM_ENABLE_4_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_4_SECURITY_ALARM = 0x1000;
        constexpr   int IC_STORE_ALARM_ENABLE_4_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_STORE_ALARM_ENABLE_4_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_CLEAR_ALARMS_4
        constexpr  XDB::REG_ADDR_TYPE IC_CLEAR_ALARMS_4 = 0x1a0074;
        constexpr   XDB::REG_MASK_TYPE IC_CLEAR_ALARMS_4_CLEAR = 0x1;
        constexpr   int IC_CLEAR_ALARMS_4_CLEAR_OFFSET = 0;
        constexpr   int IC_CLEAR_ALARMS_4_CLEAR_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_TX_CNT_LO_4
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_TX_CNT_LO_4 = 0x1a0078;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_TX_CNT_LO_4_IC_SERBUS_TX_CNT_LO = 0xffff;
        constexpr   int IC_SERBUS_TX_CNT_LO_4_IC_SERBUS_TX_CNT_LO_OFFSET = 0;
        constexpr   int IC_SERBUS_TX_CNT_LO_4_IC_SERBUS_TX_CNT_LO_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_TX_CNT_HI_4
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_TX_CNT_HI_4 = 0x1a007c;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_TX_CNT_HI_4_IC_SERBUS_TX_CNT_HI = 0xffff;
        constexpr   int IC_SERBUS_TX_CNT_HI_4_IC_SERBUS_TX_CNT_HI_OFFSET = 0;
        constexpr   int IC_SERBUS_TX_CNT_HI_4_IC_SERBUS_TX_CNT_HI_RESET = 0x0;
        // Definitions for System_System::IC_I_RANGE_4
        constexpr  XDB::REG_ADDR_TYPE IC_I_RANGE_4 = 0x1a0080;
        constexpr   XDB::REG_MASK_TYPE IC_I_RANGE_4_IC_I_RANGE = 0x3ff;
        constexpr   int IC_I_RANGE_4_IC_I_RANGE_OFFSET = 0;
        constexpr   int IC_I_RANGE_4_IC_I_RANGE_RESET = 0x0;
        // Definitions for System_System::IC_V_RANGE_4
        constexpr  XDB::REG_ADDR_TYPE IC_V_RANGE_4 = 0x1a0084;
        constexpr   XDB::REG_MASK_TYPE IC_V_RANGE_4_IC_V_RANGE = 0xf;
        constexpr   int IC_V_RANGE_4_IC_V_RANGE_OFFSET = 0;
        constexpr   int IC_V_RANGE_4_IC_V_RANGE_RESET = 0x0;
        // Definitions for System_System::IC_HOLD_REGISTER_4
        constexpr  XDB::REG_ADDR_TYPE IC_HOLD_REGISTER_4 = 0x1a0088;
        constexpr   XDB::REG_MASK_TYPE IC_HOLD_REGISTER_4_SOURCE_HOLD = 0x1;
        constexpr   int IC_HOLD_REGISTER_4_SOURCE_HOLD_OFFSET = 0;
        constexpr   int IC_HOLD_REGISTER_4_SOURCE_HOLD_RESET = 0x0;
        // Definitions for System_System::IC_MODULATION_MODE_4
        constexpr  XDB::REG_ADDR_TYPE IC_MODULATION_MODE_4 = 0x1a008c;
        constexpr   XDB::REG_MASK_TYPE IC_MODULATION_MODE_4_V_MODE = 0x1;
        constexpr   int IC_MODULATION_MODE_4_V_MODE_OFFSET = 0;
        constexpr   int IC_MODULATION_MODE_4_V_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_MODULATION_MODE_4_I_MODE = 0x2;
        constexpr   int IC_MODULATION_MODE_4_I_MODE_OFFSET = 1;
        constexpr   int IC_MODULATION_MODE_4_I_MODE_RESET = 0x0;
        // Definitions for System_System::IC_POWER_SUPPLY_4
        constexpr  XDB::REG_ADDR_TYPE IC_POWER_SUPPLY_4 = 0x1a0090;
        constexpr   XDB::REG_MASK_TYPE IC_POWER_SUPPLY_4_P36V_ON = 0x1;
        constexpr   int IC_POWER_SUPPLY_4_P36V_ON_OFFSET = 0;
        constexpr   int IC_POWER_SUPPLY_4_P36V_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_POWER_SUPPLY_4_P72V_ON = 0x2;
        constexpr   int IC_POWER_SUPPLY_4_P72V_ON_OFFSET = 1;
        constexpr   int IC_POWER_SUPPLY_4_P72V_ON_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_READ_4
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_READ_4 = 0x1a0094;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_READ_4_KEL_HI_READ = 0x1;
        constexpr   int IC_KELVIN_READ_4_KEL_HI_READ_OFFSET = 0;
        constexpr   int IC_KELVIN_READ_4_KEL_HI_READ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_READ_4_KEL_LO_READ = 0x2;
        constexpr   int IC_KELVIN_READ_4_KEL_LO_READ_OFFSET = 1;
        constexpr   int IC_KELVIN_READ_4_KEL_LO_READ_RESET = 0x0;
        // Definitions for System_System::IC_COMP_READ_4
        constexpr  XDB::REG_ADDR_TYPE IC_COMP_READ_4 = 0x1a0098;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_4_COMP_V1 = 0x1;
        constexpr   int IC_COMP_READ_4_COMP_V1_OFFSET = 0;
        constexpr   int IC_COMP_READ_4_COMP_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_4_COMP_V2 = 0x2;
        constexpr   int IC_COMP_READ_4_COMP_V2_OFFSET = 1;
        constexpr   int IC_COMP_READ_4_COMP_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_4_COMP_I1 = 0x4;
        constexpr   int IC_COMP_READ_4_COMP_I1_OFFSET = 2;
        constexpr   int IC_COMP_READ_4_COMP_I1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_4_COMP_I2 = 0x8;
        constexpr   int IC_COMP_READ_4_COMP_I2_OFFSET = 3;
        constexpr   int IC_COMP_READ_4_COMP_I2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_4_COMP_V_HYST = 0x10;
        constexpr   int IC_COMP_READ_4_COMP_V_HYST_OFFSET = 4;
        constexpr   int IC_COMP_READ_4_COMP_V_HYST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_4_COMP_I_HYST = 0x20;
        constexpr   int IC_COMP_READ_4_COMP_I_HYST_OFFSET = 5;
        constexpr   int IC_COMP_READ_4_COMP_I_HYST_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_LATCH_4
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_LATCH_4 = 0x1a009c;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_LATCH_4_KEL_HI_LATCH = 0x1;
        constexpr   int IC_KELVIN_LATCH_4_KEL_HI_LATCH_OFFSET = 0;
        constexpr   int IC_KELVIN_LATCH_4_KEL_HI_LATCH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_LATCH_4_KEL_LO_LATCH = 0x2;
        constexpr   int IC_KELVIN_LATCH_4_KEL_LO_LATCH_OFFSET = 1;
        constexpr   int IC_KELVIN_LATCH_4_KEL_LO_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_SOURCE_VALUE_DAC_4
        constexpr  XDB::REG_ADDR_TYPE IC_SOURCE_VALUE_DAC_4 = 0x1a00a0;
        constexpr   XDB::REG_MASK_TYPE IC_SOURCE_VALUE_DAC_4_IC_SOURCE_VALUE_DAC = 0xffff;
        constexpr   int IC_SOURCE_VALUE_DAC_4_IC_SOURCE_VALUE_DAC_OFFSET = 0;
        constexpr   int IC_SOURCE_VALUE_DAC_4_IC_SOURCE_VALUE_DAC_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_POS_DAC_4
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_POS_DAC_4 = 0x1a00a4;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_POS_DAC_4_IC_CLAMP_POS_DAC = 0xffff;
        constexpr   int IC_CLAMP_POS_DAC_4_IC_CLAMP_POS_DAC_OFFSET = 0;
        constexpr   int IC_CLAMP_POS_DAC_4_IC_CLAMP_POS_DAC_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_NEG_DAC_4
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_NEG_DAC_4 = 0x1a00a8;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_NEG_DAC_4_IC_CLAMP_NEG_DAC = 0xffff;
        constexpr   int IC_CLAMP_NEG_DAC_4_IC_CLAMP_NEG_DAC_OFFSET = 0;
        constexpr   int IC_CLAMP_NEG_DAC_4_IC_CLAMP_NEG_DAC_RESET = 0x0;
        // Definitions for System_System::IC_SOURCE_VALUE_TARGET_4
        constexpr  XDB::REG_ADDR_TYPE IC_SOURCE_VALUE_TARGET_4 = 0x1a00b0;
        constexpr   XDB::REG_MASK_TYPE IC_SOURCE_VALUE_TARGET_4_IC_SOURCE_VALUE_TARGET = 0xffff;
        constexpr   int IC_SOURCE_VALUE_TARGET_4_IC_SOURCE_VALUE_TARGET_OFFSET = 0;
        constexpr   int IC_SOURCE_VALUE_TARGET_4_IC_SOURCE_VALUE_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_POS_TARGET_4
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_POS_TARGET_4 = 0x1a00b4;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_POS_TARGET_4_IC_CLAMP_POS_TARGET = 0xffff;
        constexpr   int IC_CLAMP_POS_TARGET_4_IC_CLAMP_POS_TARGET_OFFSET = 0;
        constexpr   int IC_CLAMP_POS_TARGET_4_IC_CLAMP_POS_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_NEG_TARGET_4
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_NEG_TARGET_4 = 0x1a00b8;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_NEG_TARGET_4_IC_CLAMP_NEG_TARGET = 0xffff;
        constexpr   int IC_CLAMP_NEG_TARGET_4_IC_CLAMP_NEG_TARGET_OFFSET = 0;
        constexpr   int IC_CLAMP_NEG_TARGET_4_IC_CLAMP_NEG_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_RX_CNT_LO_4
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_RX_CNT_LO_4 = 0x1a00e0;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_RX_CNT_LO_4_IC_SERBUS_RX_CNT_LO = 0xffff;
        constexpr   int IC_SERBUS_RX_CNT_LO_4_IC_SERBUS_RX_CNT_LO_OFFSET = 0;
        constexpr   int IC_SERBUS_RX_CNT_LO_4_IC_SERBUS_RX_CNT_LO_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_RX_CNT_HI_4
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_RX_CNT_HI_4 = 0x1a00e4;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_RX_CNT_HI_4_IC_SERBUS_RX_CNT_HI = 0xffff;
        constexpr   int IC_SERBUS_RX_CNT_HI_4_IC_SERBUS_RX_CNT_HI_OFFSET = 0;
        constexpr   int IC_SERBUS_RX_CNT_HI_4_IC_SERBUS_RX_CNT_HI_RESET = 0x0;
        // Definitions for System_System::IC_PLD_BUILD_4
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_BUILD_4 = 0x1a00ec;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_BUILD_4_IC_PLD_BUILD = 0xffff;
        constexpr   int IC_PLD_BUILD_4_IC_PLD_BUILD_OFFSET = 0;
        constexpr   int IC_PLD_BUILD_4_IC_PLD_BUILD_RESET = 0x0;
        // Definitions for System_System::IC_SV_OUT_OF_RANGE_4
        constexpr  XDB::REG_ADDR_TYPE IC_SV_OUT_OF_RANGE_4 = 0x1a00f0;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_OF_RANGE_4_SV_OVERFLOW = 0x1;
        constexpr   int IC_SV_OUT_OF_RANGE_4_SV_OVERFLOW_OFFSET = 0;
        constexpr   int IC_SV_OUT_OF_RANGE_4_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_OF_RANGE_4_SV_UNDERFLOW = 0x2;
        constexpr   int IC_SV_OUT_OF_RANGE_4_SV_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_SV_OUT_OF_RANGE_4_SV_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_SV_OUT_4
        constexpr  XDB::REG_ADDR_TYPE IC_SV_OUT_4 = 0x1a00f4;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_4_IC_SV_OUT = 0xffff;
        constexpr   int IC_SV_OUT_4_IC_SV_OUT_OFFSET = 0;
        constexpr   int IC_SV_OUT_4_IC_SV_OUT_RESET = 0x0;
        // Definitions for System_System::IC_CL_OUT_OF_RANGE_4
        constexpr  XDB::REG_ADDR_TYPE IC_CL_OUT_OF_RANGE_4 = 0x1a00f8;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_4_CLP_OVERFLOW = 0x1;
        constexpr   int IC_CL_OUT_OF_RANGE_4_CLP_OVERFLOW_OFFSET = 0;
        constexpr   int IC_CL_OUT_OF_RANGE_4_CLP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_4_CLP_UNDERFLOW = 0x2;
        constexpr   int IC_CL_OUT_OF_RANGE_4_CLP_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_CL_OUT_OF_RANGE_4_CLP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_4_CLN_OVERFLOW = 0x4;
        constexpr   int IC_CL_OUT_OF_RANGE_4_CLN_OVERFLOW_OFFSET = 2;
        constexpr   int IC_CL_OUT_OF_RANGE_4_CLN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_4_CLN_UNDERFLOW = 0x8;
        constexpr   int IC_CL_OUT_OF_RANGE_4_CLN_UNDERFLOW_OFFSET = 3;
        constexpr   int IC_CL_OUT_OF_RANGE_4_CLN_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_CL_OUT_4
        constexpr  XDB::REG_ADDR_TYPE IC_CL_OUT_4 = 0x1a00fc;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_4_IC_CL_OUT = 0xffff;
        constexpr   int IC_CL_OUT_4_IC_CL_OUT_OFFSET = 0;
        constexpr   int IC_CL_OUT_4_IC_CL_OUT_RESET = 0x0;
        // Definitions for System_System::IC_SOFT_TRIGGER_4
        constexpr  XDB::REG_ADDR_TYPE IC_SOFT_TRIGGER_4 = 0x1a0200;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_4_SOFT_TRIGGER_SGT = 0x1;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_SGT_OFFSET = 0;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_4_SOFT_TRIGGER_CGT = 0x2;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_CGT_OFFSET = 1;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_4_SOFT_TRIGGER_MGT = 0x4;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_MGT_OFFSET = 2;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTL = 0x8;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTL_OFFSET = 3;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTH = 0x10;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTH_OFFSET = 4;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_4_SOFT_TRIGGER_GTRIG = 0x20;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_GTRIG_OFFSET = 5;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_4_SOFT_TRIGGER_DTRIG = 0x40;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_DTRIG_OFFSET = 6;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_DTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_4_SOFT_TRIGGER_EXTERNAL = 0x80;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_EXTERNAL_OFFSET = 7;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_4_SOFT_TRIGGER_TMU = 0x100;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_TMU_OFFSET = 8;
        constexpr   int IC_SOFT_TRIGGER_4_SOFT_TRIGGER_TMU_RESET = 0x0;
        // Definitions for System_System::IC_SOFT_STOP_4
        constexpr  XDB::REG_ADDR_TYPE IC_SOFT_STOP_4 = 0x1a0204;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_4_SOFT_STOP_SGT = 0x1;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_SGT_OFFSET = 0;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_4_SOFT_STOP_CGT = 0x2;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_CGT_OFFSET = 1;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_4_SOFT_STOP_MGT = 0x4;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_MGT_OFFSET = 2;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_4_SOFT_STOP_OGTL = 0x8;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_OGTL_OFFSET = 3;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_4_SOFT_STOP_OGTH = 0x10;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_OGTH_OFFSET = 4;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_4_SOFT_STOP_GTRIG = 0x20;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_GTRIG_OFFSET = 5;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_4_SOFT_STOP_RES = 0x40;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_RES_OFFSET = 6;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_RES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_4_SOFT_STOP_EXTERNAL = 0x80;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_EXTERNAL_OFFSET = 7;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_4_SOFT_STOP_TMU = 0x100;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_TMU_OFFSET = 8;
        constexpr   int IC_SOFT_STOP_4_SOFT_STOP_TMU_RESET = 0x0;
        // Definitions for System_System::IC_OGT_SELFTEST_4
        constexpr  XDB::REG_ADDR_TYPE IC_OGT_SELFTEST_4 = 0x1a0208;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_4_OGT_SELFTEST_ENA = 0x1;
        constexpr   int IC_OGT_SELFTEST_4_OGT_SELFTEST_ENA_OFFSET = 0;
        constexpr   int IC_OGT_SELFTEST_4_OGT_SELFTEST_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_4_OGT_HIGH_FORCE = 0x2;
        constexpr   int IC_OGT_SELFTEST_4_OGT_HIGH_FORCE_OFFSET = 1;
        constexpr   int IC_OGT_SELFTEST_4_OGT_HIGH_FORCE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_4_OGT_HIGH_SENSE = 0x4;
        constexpr   int IC_OGT_SELFTEST_4_OGT_HIGH_SENSE_OFFSET = 2;
        constexpr   int IC_OGT_SELFTEST_4_OGT_HIGH_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_4_GUARD = 0x8;
        constexpr   int IC_OGT_SELFTEST_4_GUARD_OFFSET = 3;
        constexpr   int IC_OGT_SELFTEST_4_GUARD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_4_OGT_LOW_SENSE = 0x10;
        constexpr   int IC_OGT_SELFTEST_4_OGT_LOW_SENSE_OFFSET = 4;
        constexpr   int IC_OGT_SELFTEST_4_OGT_LOW_SENSE_RESET = 0x0;
        // Definitions for System_System::IC_TIMER_STATUS_4
        constexpr  XDB::REG_ADDR_TYPE IC_TIMER_STATUS_4 = 0x1a020c;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_STATUS_4_IC_TIMER_STATUS = 0x7f;
        constexpr   int IC_TIMER_STATUS_4_IC_TIMER_STATUS_OFFSET = 0;
        constexpr   int IC_TIMER_STATUS_4_IC_TIMER_STATUS_RESET = 0x0;
        // Definitions for System_System::IC_TIMER_RESET_4
        constexpr  XDB::REG_ADDR_TYPE IC_TIMER_RESET_4 = 0x1a0210;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_4_SOFT_STOP_SGT = 0x1;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_SGT_OFFSET = 0;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_4_SOFT_STOP_CGT = 0x2;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_CGT_OFFSET = 1;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_4_SOFT_STOP_MGT = 0x4;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_MGT_OFFSET = 2;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_4_SOFT_STOP_OGTL = 0x8;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_OGTL_OFFSET = 3;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_4_SOFT_STOP_OGTH = 0x10;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_OGTH_OFFSET = 4;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_4_SOFT_STOP_GTRIG = 0x20;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_GTRIG_OFFSET = 5;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_4_NONAME = 0x40;
        constexpr   int IC_TIMER_RESET_4_NONAME_OFFSET = 6;
        constexpr   int IC_TIMER_RESET_4_NONAME_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_4_SOFT_STOP_EXTERNAL = 0x80;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_EXTERNAL_OFFSET = 7;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_4_SOFT_STOP_TMU = 0x100;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_TMU_OFFSET = 8;
        constexpr   int IC_TIMER_RESET_4_SOFT_STOP_TMU_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_DATA_LOW_4
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_LOW_4 = 0x1a0300;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_LOW_4_IC_MEAS_DATA_LOW = 0xffff;
        constexpr   int IC_MEAS_DATA_LOW_4_IC_MEAS_DATA_LOW_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_LOW_4_IC_MEAS_DATA_LOW_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_DATA_HIGH_4
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_HIGH_4 = 0x1a0304;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_HIGH_4_IC_MEAS_DATA_HIGH = 0xffff;
        constexpr   int IC_MEAS_DATA_HIGH_4_IC_MEAS_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_HIGH_4_IC_MEAS_DATA_HIGH_RESET = 0x0;
        // Definitions for System_System::IC_ADC_IN_SELECT_4
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_IN_SELECT_4 = 0x1a0308;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_IN_SELECT_4_ADC_IN_SEL0 = 0x1;
        constexpr   int IC_ADC_IN_SELECT_4_ADC_IN_SEL0_OFFSET = 0;
        constexpr   int IC_ADC_IN_SELECT_4_ADC_IN_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_IN_SELECT_4_ADC_IN_SEL1 = 0x2;
        constexpr   int IC_ADC_IN_SELECT_4_ADC_IN_SEL1_OFFSET = 1;
        constexpr   int IC_ADC_IN_SELECT_4_ADC_IN_SEL1_RESET = 0x0;
        // Definitions for System_System::IC_FILTER_SEL_4
        constexpr  XDB::REG_ADDR_TYPE IC_FILTER_SEL_4 = 0x1a030c;
        constexpr   XDB::REG_MASK_TYPE IC_FILTER_SEL_4_FILTER_SEL0 = 0x1;
        constexpr   int IC_FILTER_SEL_4_FILTER_SEL0_OFFSET = 0;
        constexpr   int IC_FILTER_SEL_4_FILTER_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FILTER_SEL_4_FILTER_SEL1 = 0x2;
        constexpr   int IC_FILTER_SEL_4_FILTER_SEL1_OFFSET = 1;
        constexpr   int IC_FILTER_SEL_4_FILTER_SEL1_RESET = 0x0;
        // Definitions for System_System::IC_NUM_SAMPLES_4
        constexpr  XDB::REG_ADDR_TYPE IC_NUM_SAMPLES_4 = 0x1a0310;
        constexpr   XDB::REG_MASK_TYPE IC_NUM_SAMPLES_4_IC_NUM_SAMPLES = 0xffff;
        constexpr   int IC_NUM_SAMPLES_4_IC_NUM_SAMPLES_OFFSET = 0;
        constexpr   int IC_NUM_SAMPLES_4_IC_NUM_SAMPLES_RESET = 0x0;
        // Definitions for System_System::IC_DIGITIZER_MODE_4
        constexpr  XDB::REG_ADDR_TYPE IC_DIGITIZER_MODE_4 = 0x1a0314;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_4_BUSY = 0x1;
        constexpr   int IC_DIGITIZER_MODE_4_BUSY_OFFSET = 0;
        constexpr   int IC_DIGITIZER_MODE_4_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_4_UNDERFLOW = 0x2;
        constexpr   int IC_DIGITIZER_MODE_4_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_DIGITIZER_MODE_4_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_4_OVERFLOW = 0x4;
        constexpr   int IC_DIGITIZER_MODE_4_OVERFLOW_OFFSET = 2;
        constexpr   int IC_DIGITIZER_MODE_4_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_4_ADDR_RST_MODE = 0x8;
        constexpr   int IC_DIGITIZER_MODE_4_ADDR_RST_MODE_OFFSET = 3;
        constexpr   int IC_DIGITIZER_MODE_4_ADDR_RST_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_4_TRIGGER_LATCH = 0x10;
        constexpr   int IC_DIGITIZER_MODE_4_TRIGGER_LATCH_OFFSET = 4;
        constexpr   int IC_DIGITIZER_MODE_4_TRIGGER_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_FREQ_LOW_4
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_FREQ_LOW_4 = 0x1a0318;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_FREQ_LOW_4_IC_SAMPLE_FREQ_LOW = 0xffff;
        constexpr   int IC_SAMPLE_FREQ_LOW_4_IC_SAMPLE_FREQ_LOW_OFFSET = 0;
        constexpr   int IC_SAMPLE_FREQ_LOW_4_IC_SAMPLE_FREQ_LOW_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_FREQ_HIGH_4
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_FREQ_HIGH_4 = 0x1a031c;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_FREQ_HIGH_4_IC_SAMPLE_FREQ_HIGH = 0x7f;
        constexpr   int IC_SAMPLE_FREQ_HIGH_4_IC_SAMPLE_FREQ_HIGH_OFFSET = 0;
        constexpr   int IC_SAMPLE_FREQ_HIGH_4_IC_SAMPLE_FREQ_HIGH_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_COUNT_4
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_COUNT_4 = 0x1a0320;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_COUNT_4_IC_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_SAMPLE_COUNT_4_IC_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_SAMPLE_COUNT_4_IC_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for System_System::IC_RESET_RAM_ADDR_4
        constexpr  XDB::REG_ADDR_TYPE IC_RESET_RAM_ADDR_4 = 0x1a0324;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_4_RESET_SMPLRAM_ADDR = 0x1;
        constexpr   int IC_RESET_RAM_ADDR_4_RESET_SMPLRAM_ADDR_OFFSET = 0;
        constexpr   int IC_RESET_RAM_ADDR_4_RESET_SMPLRAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_4_RESET_MEASRAM_ADDR = 0x2;
        constexpr   int IC_RESET_RAM_ADDR_4_RESET_MEASRAM_ADDR_OFFSET = 1;
        constexpr   int IC_RESET_RAM_ADDR_4_RESET_MEASRAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_4_RESET_TRIGGER_LATCH = 0x4;
        constexpr   int IC_RESET_RAM_ADDR_4_RESET_TRIGGER_LATCH_OFFSET = 2;
        constexpr   int IC_RESET_RAM_ADDR_4_RESET_TRIGGER_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_RAM_ADDR_4
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_RAM_ADDR_4 = 0x1a0328;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_RAM_ADDR_4_MEAS_RAM_ADDR = 0x1fff;
        constexpr   int IC_MEAS_RAM_ADDR_4_MEAS_RAM_ADDR_OFFSET = 0;
        constexpr   int IC_MEAS_RAM_ADDR_4_MEAS_RAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_RAM_ADDR_4_MEAS_RAM_ADDR_VALID = 0x2000;
        constexpr   int IC_MEAS_RAM_ADDR_4_MEAS_RAM_ADDR_VALID_OFFSET = 13;
        constexpr   int IC_MEAS_RAM_ADDR_4_MEAS_RAM_ADDR_VALID_RESET = 0x0;
        // Definitions for System_System::IC_DIG_RAM_POS_4
        constexpr  XDB::REG_ADDR_TYPE IC_DIG_RAM_POS_4 = 0x1a032c;
        constexpr   XDB::REG_MASK_TYPE IC_DIG_RAM_POS_4_IC_DIG_RAM_POS = 0x3fff;
        constexpr   int IC_DIG_RAM_POS_4_IC_DIG_RAM_POS_OFFSET = 0;
        constexpr   int IC_DIG_RAM_POS_4_IC_DIG_RAM_POS_RESET = 0x0;
        // Definitions for System_System::IC_ADC_VALUE_4
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_VALUE_4 = 0x1a0330;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_VALUE_4_IC_ADC_VALUE = 0xffff;
        constexpr   int IC_ADC_VALUE_4_IC_ADC_VALUE_OFFSET = 0;
        constexpr   int IC_ADC_VALUE_4_IC_ADC_VALUE_RESET = 0x0;
        // Definitions for System_System::IC_ADC_TESTREG2_4
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_TESTREG2_4 = 0x1a0334;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TESTREG2_4_IC_ADC_TESTREG2 = 0xffff;
        constexpr   int IC_ADC_TESTREG2_4_IC_ADC_TESTREG2_OFFSET = 0;
        constexpr   int IC_ADC_TESTREG2_4_IC_ADC_TESTREG2_RESET = 0x0;
        // Definitions for System_System::IC_DA_TEST_REG_4
        constexpr  XDB::REG_ADDR_TYPE IC_DA_TEST_REG_4 = 0x1a0338;
        constexpr   XDB::REG_MASK_TYPE IC_DA_TEST_REG_4_IC_DA_TEST_REG = 0xff;
        constexpr   int IC_DA_TEST_REG_4_IC_DA_TEST_REG_OFFSET = 0;
        constexpr   int IC_DA_TEST_REG_4_IC_DA_TEST_REG_RESET = 0x0;
        // Definitions for System_System::IC_DIFF_AMP_RANGE_4
        constexpr  XDB::REG_ADDR_TYPE IC_DIFF_AMP_RANGE_4 = 0x1a0340;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_4_RANGE0 = 0x1;
        constexpr   int IC_DIFF_AMP_RANGE_4_RANGE0_OFFSET = 0;
        constexpr   int IC_DIFF_AMP_RANGE_4_RANGE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_4_RANGE1 = 0x2;
        constexpr   int IC_DIFF_AMP_RANGE_4_RANGE1_OFFSET = 1;
        constexpr   int IC_DIFF_AMP_RANGE_4_RANGE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_4_EXT_SEL = 0x1f;
        constexpr   int IC_DIFF_AMP_RANGE_4_EXT_SEL_OFFSET = 0;
        constexpr   int IC_DIFF_AMP_RANGE_4_EXT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_4_EXT_INVERT = 0x20;
        constexpr   int IC_DIFF_AMP_RANGE_4_EXT_INVERT_OFFSET = 5;
        constexpr   int IC_DIFF_AMP_RANGE_4_EXT_INVERT_RESET = 0x0;
      // End Module System
      // Begin Module System
        // Definitions for System_System::IC_PLD_VER_8
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_VER_8 = 0x1c0034;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_8_IC_PLD_VER_SEL = 0x7;
        constexpr   int IC_PLD_VER_8_IC_PLD_VER_SEL_OFFSET = 0;
        constexpr   int IC_PLD_VER_8_IC_PLD_VER_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_8_IC_PLD_VER_RB = 0xffff;
        constexpr   int IC_PLD_VER_8_IC_PLD_VER_RB_OFFSET = 0;
        constexpr   int IC_PLD_VER_8_IC_PLD_VER_RB_RESET = 0x0;
        // Definitions for System_System::IC_REG_TEST_8
        constexpr  XDB::REG_ADDR_TYPE IC_REG_TEST_8 = 0x1c0038;
        constexpr   XDB::REG_MASK_TYPE IC_REG_TEST_8_IC_REG_TEST = 0xffff;
        constexpr   int IC_REG_TEST_8_IC_REG_TEST_OFFSET = 0;
        constexpr   int IC_REG_TEST_8_IC_REG_TEST_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_RLYS_8
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_RLYS_8 = 0x1c003c;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_RLYS_8_IC_KELVIN_RLYS = 0x1;
        constexpr   int IC_KELVIN_RLYS_8_IC_KELVIN_RLYS_OFFSET = 0;
        constexpr   int IC_KELVIN_RLYS_8_IC_KELVIN_RLYS_RESET = 0x0;
        // Definitions for System_System::IC_REG_ST_8
        constexpr  XDB::REG_ADDR_TYPE IC_REG_ST_8 = 0x1c0044;
        constexpr   XDB::REG_MASK_TYPE IC_REG_ST_8_IC_REG_ST = 0x3;
        constexpr   int IC_REG_ST_8_IC_REG_ST_OFFSET = 0;
        constexpr   int IC_REG_ST_8_IC_REG_ST_RESET = 0x0;
        // Definitions for System_System::IC_CAL_HI_GUARD_8
        constexpr  XDB::REG_ADDR_TYPE IC_CAL_HI_GUARD_8 = 0x1c0048;
        constexpr   XDB::REG_MASK_TYPE IC_CAL_HI_GUARD_8_IC_CAL_HI_GUARD = 0x1;
        constexpr   int IC_CAL_HI_GUARD_8_IC_CAL_HI_GUARD_OFFSET = 0;
        constexpr   int IC_CAL_HI_GUARD_8_IC_CAL_HI_GUARD_RESET = 0x0;
        // Definitions for System_System::IC_REG_SR_8
        constexpr  XDB::REG_ADDR_TYPE IC_REG_SR_8 = 0x1c004c;
        constexpr   XDB::REG_MASK_TYPE IC_REG_SR_8_IC_REG_SR = 0x1;
        constexpr   int IC_REG_SR_8_IC_REG_SR_OFFSET = 0;
        constexpr   int IC_REG_SR_8_IC_REG_SR_RESET = 0x0;
        // Definitions for System_System::IC_FS_CLAMP_REG_8
        constexpr  XDB::REG_ADDR_TYPE IC_FS_CLAMP_REG_8 = 0x1c0050;
        constexpr   XDB::REG_MASK_TYPE IC_FS_CLAMP_REG_8_IC_FS_CLAMP_REG = 0x1;
        constexpr   int IC_FS_CLAMP_REG_8_IC_FS_CLAMP_REG_OFFSET = 0;
        constexpr   int IC_FS_CLAMP_REG_8_IC_FS_CLAMP_REG_RESET = 0x0;
        // Definitions for System_System::IC_HI_LO_S_SHORT_8
        constexpr  XDB::REG_ADDR_TYPE IC_HI_LO_S_SHORT_8 = 0x1c0054;
        constexpr   XDB::REG_MASK_TYPE IC_HI_LO_S_SHORT_8_IC_HI_LO_S_SHORT = 0xf;
        constexpr   int IC_HI_LO_S_SHORT_8_IC_HI_LO_S_SHORT_OFFSET = 0;
        constexpr   int IC_HI_LO_S_SHORT_8_IC_HI_LO_S_SHORT_RESET = 0x0;
        // Definitions for System_System::IC_FORCE_SECURITY_ALARM_8
        constexpr  XDB::REG_ADDR_TYPE IC_FORCE_SECURITY_ALARM_8 = 0x1c0058;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_SECURITY_ALARM_8_IC_FORCE_SECURITY_ALARM = 0x1;
        constexpr   int IC_FORCE_SECURITY_ALARM_8_IC_FORCE_SECURITY_ALARM_OFFSET = 0;
        constexpr   int IC_FORCE_SECURITY_ALARM_8_IC_FORCE_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_FORCE_ALARMS_8
        constexpr  XDB::REG_ADDR_TYPE IC_FORCE_ALARMS_8 = 0x1c005c;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_CLP = 0x1;
        constexpr   int IC_FORCE_ALARMS_8_CLP_OFFSET = 0;
        constexpr   int IC_FORCE_ALARMS_8_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_CLN = 0x2;
        constexpr   int IC_FORCE_ALARMS_8_CLN_OFFSET = 1;
        constexpr   int IC_FORCE_ALARMS_8_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_SNRD = 0x4;
        constexpr   int IC_FORCE_ALARMS_8_SNRD_OFFSET = 2;
        constexpr   int IC_FORCE_ALARMS_8_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_TOV_AMP = 0x8;
        constexpr   int IC_FORCE_ALARMS_8_TOV_AMP_OFFSET = 3;
        constexpr   int IC_FORCE_ALARMS_8_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_ADC_OVERFLOW = 0x10;
        constexpr   int IC_FORCE_ALARMS_8_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_FORCE_ALARMS_8_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_FORCE_ALARMS_8_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_FORCE_ALARMS_8_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_SV_OVERFLOW = 0x40;
        constexpr   int IC_FORCE_ALARMS_8_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_FORCE_ALARMS_8_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_SV_UNDERFLOW = 0x80;
        constexpr   int IC_FORCE_ALARMS_8_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_FORCE_ALARMS_8_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_CP_OVERFLOW = 0x100;
        constexpr   int IC_FORCE_ALARMS_8_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_FORCE_ALARMS_8_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_CP_UNDERFLOW = 0x200;
        constexpr   int IC_FORCE_ALARMS_8_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_FORCE_ALARMS_8_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_CN_OVERFLOW = 0x400;
        constexpr   int IC_FORCE_ALARMS_8_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_FORCE_ALARMS_8_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_CN_UNDERFLOW = 0x800;
        constexpr   int IC_FORCE_ALARMS_8_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_FORCE_ALARMS_8_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_8_SECURITY_ALARM = 0x1000;
        constexpr   int IC_FORCE_ALARMS_8_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_FORCE_ALARMS_8_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_READ_ALARM_8
        constexpr  XDB::REG_ADDR_TYPE IC_READ_ALARM_8 = 0x1c0060;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_CLP = 0x1;
        constexpr   int IC_READ_ALARM_8_CLP_OFFSET = 0;
        constexpr   int IC_READ_ALARM_8_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_CLN = 0x2;
        constexpr   int IC_READ_ALARM_8_CLN_OFFSET = 1;
        constexpr   int IC_READ_ALARM_8_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_SNRD = 0x4;
        constexpr   int IC_READ_ALARM_8_SNRD_OFFSET = 2;
        constexpr   int IC_READ_ALARM_8_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_TOV_AMP = 0x8;
        constexpr   int IC_READ_ALARM_8_TOV_AMP_OFFSET = 3;
        constexpr   int IC_READ_ALARM_8_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_ADC_OVERFLOW = 0x10;
        constexpr   int IC_READ_ALARM_8_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_READ_ALARM_8_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_READ_ALARM_8_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_READ_ALARM_8_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_SV_OVERFLOW = 0x40;
        constexpr   int IC_READ_ALARM_8_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_READ_ALARM_8_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_SV_UNDERFLOW = 0x80;
        constexpr   int IC_READ_ALARM_8_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_READ_ALARM_8_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_CP_OVERFLOW = 0x100;
        constexpr   int IC_READ_ALARM_8_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_READ_ALARM_8_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_CP_UNDERFLOW = 0x200;
        constexpr   int IC_READ_ALARM_8_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_READ_ALARM_8_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_CN_OVERFLOW = 0x400;
        constexpr   int IC_READ_ALARM_8_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_READ_ALARM_8_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_CN_UNDERFLOW = 0x800;
        constexpr   int IC_READ_ALARM_8_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_READ_ALARM_8_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_8_SECURITY_ALARM = 0x1000;
        constexpr   int IC_READ_ALARM_8_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_READ_ALARM_8_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_READ_STORED_ALARM_8
        constexpr  XDB::REG_ADDR_TYPE IC_READ_STORED_ALARM_8 = 0x1c0064;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_CLP = 0x1;
        constexpr   int IC_READ_STORED_ALARM_8_CLP_OFFSET = 0;
        constexpr   int IC_READ_STORED_ALARM_8_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_CLN = 0x2;
        constexpr   int IC_READ_STORED_ALARM_8_CLN_OFFSET = 1;
        constexpr   int IC_READ_STORED_ALARM_8_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_SNRD = 0x4;
        constexpr   int IC_READ_STORED_ALARM_8_SNRD_OFFSET = 2;
        constexpr   int IC_READ_STORED_ALARM_8_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_TOV_AMP = 0x8;
        constexpr   int IC_READ_STORED_ALARM_8_TOV_AMP_OFFSET = 3;
        constexpr   int IC_READ_STORED_ALARM_8_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_TURNED_OFF_GATES = 0x10;
        constexpr   int IC_READ_STORED_ALARM_8_TURNED_OFF_GATES_OFFSET = 4;
        constexpr   int IC_READ_STORED_ALARM_8_TURNED_OFF_GATES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_ADC_OVERFLOW = 0x10;
        constexpr   int IC_READ_STORED_ALARM_8_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_READ_STORED_ALARM_8_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_READ_STORED_ALARM_8_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_READ_STORED_ALARM_8_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_SV_OVERFLOW = 0x40;
        constexpr   int IC_READ_STORED_ALARM_8_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_READ_STORED_ALARM_8_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_SV_UNDERFLOW = 0x80;
        constexpr   int IC_READ_STORED_ALARM_8_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_READ_STORED_ALARM_8_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_CP_OVERFLOW = 0x100;
        constexpr   int IC_READ_STORED_ALARM_8_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_READ_STORED_ALARM_8_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_CP_UNDERFLOW = 0x200;
        constexpr   int IC_READ_STORED_ALARM_8_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_READ_STORED_ALARM_8_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_CN_OVERFLOW = 0x400;
        constexpr   int IC_READ_STORED_ALARM_8_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_READ_STORED_ALARM_8_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_8_CN_UNDERFLOW = 0x800;
        constexpr   int IC_READ_STORED_ALARM_8_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_READ_STORED_ALARM_8_CN_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_SUM_ALARM_ENABLE_8
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_ALARM_ENABLE_8 = 0x1c0068;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_CLP = 0x1;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CLP_OFFSET = 0;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_CLN = 0x2;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CLN_OFFSET = 1;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_SNRD = 0x4;
        constexpr   int IC_SUM_ALARM_ENABLE_8_SNRD_OFFSET = 2;
        constexpr   int IC_SUM_ALARM_ENABLE_8_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_TOV_AMP = 0x8;
        constexpr   int IC_SUM_ALARM_ENABLE_8_TOV_AMP_OFFSET = 3;
        constexpr   int IC_SUM_ALARM_ENABLE_8_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_ADC_OVERFLOW = 0x10;
        constexpr   int IC_SUM_ALARM_ENABLE_8_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_SUM_ALARM_ENABLE_8_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_SUM_ALARM_ENABLE_8_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_SUM_ALARM_ENABLE_8_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_SV_OVERFLOW = 0x40;
        constexpr   int IC_SUM_ALARM_ENABLE_8_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_SUM_ALARM_ENABLE_8_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_SV_UNDERFLOW = 0x80;
        constexpr   int IC_SUM_ALARM_ENABLE_8_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_SUM_ALARM_ENABLE_8_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_CP_OVERFLOW = 0x100;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_CP_UNDERFLOW = 0x200;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_CN_OVERFLOW = 0x400;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_CN_UNDERFLOW = 0x800;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_SUM_ALARM_ENABLE_8_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_8_SECURITY_ALARM = 0x1000;
        constexpr   int IC_SUM_ALARM_ENABLE_8_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_SUM_ALARM_ENABLE_8_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_SUM_STORE_ENABLE_8
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_STORE_ENABLE_8 = 0x1c006c;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_CLP = 0x1;
        constexpr   int IC_SUM_STORE_ENABLE_8_CLP_OFFSET = 0;
        constexpr   int IC_SUM_STORE_ENABLE_8_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_CLN = 0x2;
        constexpr   int IC_SUM_STORE_ENABLE_8_CLN_OFFSET = 1;
        constexpr   int IC_SUM_STORE_ENABLE_8_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_SNRD = 0x4;
        constexpr   int IC_SUM_STORE_ENABLE_8_SNRD_OFFSET = 2;
        constexpr   int IC_SUM_STORE_ENABLE_8_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_TOV_AMP = 0x8;
        constexpr   int IC_SUM_STORE_ENABLE_8_TOV_AMP_OFFSET = 3;
        constexpr   int IC_SUM_STORE_ENABLE_8_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_ADC_OVERFLOW = 0x10;
        constexpr   int IC_SUM_STORE_ENABLE_8_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_SUM_STORE_ENABLE_8_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_SUM_STORE_ENABLE_8_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_SUM_STORE_ENABLE_8_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_SV_OVERFLOW = 0x40;
        constexpr   int IC_SUM_STORE_ENABLE_8_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_SUM_STORE_ENABLE_8_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_SV_UNDERFLOW = 0x80;
        constexpr   int IC_SUM_STORE_ENABLE_8_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_SUM_STORE_ENABLE_8_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_CP_OVERFLOW = 0x100;
        constexpr   int IC_SUM_STORE_ENABLE_8_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_SUM_STORE_ENABLE_8_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_CP_UNDERFLOW = 0x200;
        constexpr   int IC_SUM_STORE_ENABLE_8_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_SUM_STORE_ENABLE_8_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_CN_OVERFLOW = 0x400;
        constexpr   int IC_SUM_STORE_ENABLE_8_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_SUM_STORE_ENABLE_8_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_CN_UNDERFLOW = 0x800;
        constexpr   int IC_SUM_STORE_ENABLE_8_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_SUM_STORE_ENABLE_8_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_8_SECURITY_ALARM = 0x1000;
        constexpr   int IC_SUM_STORE_ENABLE_8_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_SUM_STORE_ENABLE_8_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_STORE_ALARM_ENABLE_8
        constexpr  XDB::REG_ADDR_TYPE IC_STORE_ALARM_ENABLE_8 = 0x1c0070;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_CLP = 0x1;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CLP_OFFSET = 0;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_CLN = 0x2;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CLN_OFFSET = 1;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_SNRD = 0x4;
        constexpr   int IC_STORE_ALARM_ENABLE_8_SNRD_OFFSET = 2;
        constexpr   int IC_STORE_ALARM_ENABLE_8_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_TOV_AMP = 0x8;
        constexpr   int IC_STORE_ALARM_ENABLE_8_TOV_AMP_OFFSET = 3;
        constexpr   int IC_STORE_ALARM_ENABLE_8_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_ADC_OVERFLOW = 0x10;
        constexpr   int IC_STORE_ALARM_ENABLE_8_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_STORE_ALARM_ENABLE_8_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_STORE_ALARM_ENABLE_8_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_STORE_ALARM_ENABLE_8_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_SV_OVERFLOW = 0x40;
        constexpr   int IC_STORE_ALARM_ENABLE_8_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_STORE_ALARM_ENABLE_8_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_SV_UNDERFLOW = 0x80;
        constexpr   int IC_STORE_ALARM_ENABLE_8_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_STORE_ALARM_ENABLE_8_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_CP_OVERFLOW = 0x100;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_CP_UNDERFLOW = 0x200;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_CN_OVERFLOW = 0x400;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_CN_UNDERFLOW = 0x800;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_STORE_ALARM_ENABLE_8_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_8_SECURITY_ALARM = 0x1000;
        constexpr   int IC_STORE_ALARM_ENABLE_8_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_STORE_ALARM_ENABLE_8_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_CLEAR_ALARMS_8
        constexpr  XDB::REG_ADDR_TYPE IC_CLEAR_ALARMS_8 = 0x1c0074;
        constexpr   XDB::REG_MASK_TYPE IC_CLEAR_ALARMS_8_CLEAR = 0x1;
        constexpr   int IC_CLEAR_ALARMS_8_CLEAR_OFFSET = 0;
        constexpr   int IC_CLEAR_ALARMS_8_CLEAR_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_TX_CNT_LO_8
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_TX_CNT_LO_8 = 0x1c0078;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_TX_CNT_LO_8_IC_SERBUS_TX_CNT_LO = 0xffff;
        constexpr   int IC_SERBUS_TX_CNT_LO_8_IC_SERBUS_TX_CNT_LO_OFFSET = 0;
        constexpr   int IC_SERBUS_TX_CNT_LO_8_IC_SERBUS_TX_CNT_LO_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_TX_CNT_HI_8
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_TX_CNT_HI_8 = 0x1c007c;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_TX_CNT_HI_8_IC_SERBUS_TX_CNT_HI = 0xffff;
        constexpr   int IC_SERBUS_TX_CNT_HI_8_IC_SERBUS_TX_CNT_HI_OFFSET = 0;
        constexpr   int IC_SERBUS_TX_CNT_HI_8_IC_SERBUS_TX_CNT_HI_RESET = 0x0;
        // Definitions for System_System::IC_I_RANGE_8
        constexpr  XDB::REG_ADDR_TYPE IC_I_RANGE_8 = 0x1c0080;
        constexpr   XDB::REG_MASK_TYPE IC_I_RANGE_8_IC_I_RANGE = 0x3ff;
        constexpr   int IC_I_RANGE_8_IC_I_RANGE_OFFSET = 0;
        constexpr   int IC_I_RANGE_8_IC_I_RANGE_RESET = 0x0;
        // Definitions for System_System::IC_V_RANGE_8
        constexpr  XDB::REG_ADDR_TYPE IC_V_RANGE_8 = 0x1c0084;
        constexpr   XDB::REG_MASK_TYPE IC_V_RANGE_8_IC_V_RANGE = 0xf;
        constexpr   int IC_V_RANGE_8_IC_V_RANGE_OFFSET = 0;
        constexpr   int IC_V_RANGE_8_IC_V_RANGE_RESET = 0x0;
        // Definitions for System_System::IC_HOLD_REGISTER_8
        constexpr  XDB::REG_ADDR_TYPE IC_HOLD_REGISTER_8 = 0x1c0088;
        constexpr   XDB::REG_MASK_TYPE IC_HOLD_REGISTER_8_SOURCE_HOLD = 0x1;
        constexpr   int IC_HOLD_REGISTER_8_SOURCE_HOLD_OFFSET = 0;
        constexpr   int IC_HOLD_REGISTER_8_SOURCE_HOLD_RESET = 0x0;
        // Definitions for System_System::IC_MODULATION_MODE_8
        constexpr  XDB::REG_ADDR_TYPE IC_MODULATION_MODE_8 = 0x1c008c;
        constexpr   XDB::REG_MASK_TYPE IC_MODULATION_MODE_8_V_MODE = 0x1;
        constexpr   int IC_MODULATION_MODE_8_V_MODE_OFFSET = 0;
        constexpr   int IC_MODULATION_MODE_8_V_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_MODULATION_MODE_8_I_MODE = 0x2;
        constexpr   int IC_MODULATION_MODE_8_I_MODE_OFFSET = 1;
        constexpr   int IC_MODULATION_MODE_8_I_MODE_RESET = 0x0;
        // Definitions for System_System::IC_POWER_SUPPLY_8
        constexpr  XDB::REG_ADDR_TYPE IC_POWER_SUPPLY_8 = 0x1c0090;
        constexpr   XDB::REG_MASK_TYPE IC_POWER_SUPPLY_8_P36V_ON = 0x1;
        constexpr   int IC_POWER_SUPPLY_8_P36V_ON_OFFSET = 0;
        constexpr   int IC_POWER_SUPPLY_8_P36V_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_POWER_SUPPLY_8_P72V_ON = 0x2;
        constexpr   int IC_POWER_SUPPLY_8_P72V_ON_OFFSET = 1;
        constexpr   int IC_POWER_SUPPLY_8_P72V_ON_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_READ_8
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_READ_8 = 0x1c0094;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_READ_8_KEL_HI_READ = 0x1;
        constexpr   int IC_KELVIN_READ_8_KEL_HI_READ_OFFSET = 0;
        constexpr   int IC_KELVIN_READ_8_KEL_HI_READ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_READ_8_KEL_LO_READ = 0x2;
        constexpr   int IC_KELVIN_READ_8_KEL_LO_READ_OFFSET = 1;
        constexpr   int IC_KELVIN_READ_8_KEL_LO_READ_RESET = 0x0;
        // Definitions for System_System::IC_COMP_READ_8
        constexpr  XDB::REG_ADDR_TYPE IC_COMP_READ_8 = 0x1c0098;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_8_COMP_V1 = 0x1;
        constexpr   int IC_COMP_READ_8_COMP_V1_OFFSET = 0;
        constexpr   int IC_COMP_READ_8_COMP_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_8_COMP_V2 = 0x2;
        constexpr   int IC_COMP_READ_8_COMP_V2_OFFSET = 1;
        constexpr   int IC_COMP_READ_8_COMP_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_8_COMP_I1 = 0x4;
        constexpr   int IC_COMP_READ_8_COMP_I1_OFFSET = 2;
        constexpr   int IC_COMP_READ_8_COMP_I1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_8_COMP_I2 = 0x8;
        constexpr   int IC_COMP_READ_8_COMP_I2_OFFSET = 3;
        constexpr   int IC_COMP_READ_8_COMP_I2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_8_COMP_V_HYST = 0x10;
        constexpr   int IC_COMP_READ_8_COMP_V_HYST_OFFSET = 4;
        constexpr   int IC_COMP_READ_8_COMP_V_HYST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_8_COMP_I_HYST = 0x20;
        constexpr   int IC_COMP_READ_8_COMP_I_HYST_OFFSET = 5;
        constexpr   int IC_COMP_READ_8_COMP_I_HYST_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_LATCH_8
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_LATCH_8 = 0x1c009c;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_LATCH_8_KEL_HI_LATCH = 0x1;
        constexpr   int IC_KELVIN_LATCH_8_KEL_HI_LATCH_OFFSET = 0;
        constexpr   int IC_KELVIN_LATCH_8_KEL_HI_LATCH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_LATCH_8_KEL_LO_LATCH = 0x2;
        constexpr   int IC_KELVIN_LATCH_8_KEL_LO_LATCH_OFFSET = 1;
        constexpr   int IC_KELVIN_LATCH_8_KEL_LO_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_SOURCE_VALUE_DAC_8
        constexpr  XDB::REG_ADDR_TYPE IC_SOURCE_VALUE_DAC_8 = 0x1c00a0;
        constexpr   XDB::REG_MASK_TYPE IC_SOURCE_VALUE_DAC_8_IC_SOURCE_VALUE_DAC = 0xffff;
        constexpr   int IC_SOURCE_VALUE_DAC_8_IC_SOURCE_VALUE_DAC_OFFSET = 0;
        constexpr   int IC_SOURCE_VALUE_DAC_8_IC_SOURCE_VALUE_DAC_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_POS_DAC_8
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_POS_DAC_8 = 0x1c00a4;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_POS_DAC_8_IC_CLAMP_POS_DAC = 0xffff;
        constexpr   int IC_CLAMP_POS_DAC_8_IC_CLAMP_POS_DAC_OFFSET = 0;
        constexpr   int IC_CLAMP_POS_DAC_8_IC_CLAMP_POS_DAC_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_NEG_DAC_8
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_NEG_DAC_8 = 0x1c00a8;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_NEG_DAC_8_IC_CLAMP_NEG_DAC = 0xffff;
        constexpr   int IC_CLAMP_NEG_DAC_8_IC_CLAMP_NEG_DAC_OFFSET = 0;
        constexpr   int IC_CLAMP_NEG_DAC_8_IC_CLAMP_NEG_DAC_RESET = 0x0;
        // Definitions for System_System::IC_SOURCE_VALUE_TARGET_8
        constexpr  XDB::REG_ADDR_TYPE IC_SOURCE_VALUE_TARGET_8 = 0x1c00b0;
        constexpr   XDB::REG_MASK_TYPE IC_SOURCE_VALUE_TARGET_8_IC_SOURCE_VALUE_TARGET = 0xffff;
        constexpr   int IC_SOURCE_VALUE_TARGET_8_IC_SOURCE_VALUE_TARGET_OFFSET = 0;
        constexpr   int IC_SOURCE_VALUE_TARGET_8_IC_SOURCE_VALUE_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_POS_TARGET_8
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_POS_TARGET_8 = 0x1c00b4;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_POS_TARGET_8_IC_CLAMP_POS_TARGET = 0xffff;
        constexpr   int IC_CLAMP_POS_TARGET_8_IC_CLAMP_POS_TARGET_OFFSET = 0;
        constexpr   int IC_CLAMP_POS_TARGET_8_IC_CLAMP_POS_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_NEG_TARGET_8
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_NEG_TARGET_8 = 0x1c00b8;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_NEG_TARGET_8_IC_CLAMP_NEG_TARGET = 0xffff;
        constexpr   int IC_CLAMP_NEG_TARGET_8_IC_CLAMP_NEG_TARGET_OFFSET = 0;
        constexpr   int IC_CLAMP_NEG_TARGET_8_IC_CLAMP_NEG_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_RX_CNT_LO_8
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_RX_CNT_LO_8 = 0x1c00e0;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_RX_CNT_LO_8_IC_SERBUS_RX_CNT_LO = 0xffff;
        constexpr   int IC_SERBUS_RX_CNT_LO_8_IC_SERBUS_RX_CNT_LO_OFFSET = 0;
        constexpr   int IC_SERBUS_RX_CNT_LO_8_IC_SERBUS_RX_CNT_LO_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_RX_CNT_HI_8
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_RX_CNT_HI_8 = 0x1c00e4;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_RX_CNT_HI_8_IC_SERBUS_RX_CNT_HI = 0xffff;
        constexpr   int IC_SERBUS_RX_CNT_HI_8_IC_SERBUS_RX_CNT_HI_OFFSET = 0;
        constexpr   int IC_SERBUS_RX_CNT_HI_8_IC_SERBUS_RX_CNT_HI_RESET = 0x0;
        // Definitions for System_System::IC_PLD_BUILD_8
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_BUILD_8 = 0x1c00ec;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_BUILD_8_IC_PLD_BUILD = 0xffff;
        constexpr   int IC_PLD_BUILD_8_IC_PLD_BUILD_OFFSET = 0;
        constexpr   int IC_PLD_BUILD_8_IC_PLD_BUILD_RESET = 0x0;
        // Definitions for System_System::IC_SV_OUT_OF_RANGE_8
        constexpr  XDB::REG_ADDR_TYPE IC_SV_OUT_OF_RANGE_8 = 0x1c00f0;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_OF_RANGE_8_SV_OVERFLOW = 0x1;
        constexpr   int IC_SV_OUT_OF_RANGE_8_SV_OVERFLOW_OFFSET = 0;
        constexpr   int IC_SV_OUT_OF_RANGE_8_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_OF_RANGE_8_SV_UNDERFLOW = 0x2;
        constexpr   int IC_SV_OUT_OF_RANGE_8_SV_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_SV_OUT_OF_RANGE_8_SV_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_SV_OUT_8
        constexpr  XDB::REG_ADDR_TYPE IC_SV_OUT_8 = 0x1c00f4;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_8_IC_SV_OUT = 0xffff;
        constexpr   int IC_SV_OUT_8_IC_SV_OUT_OFFSET = 0;
        constexpr   int IC_SV_OUT_8_IC_SV_OUT_RESET = 0x0;
        // Definitions for System_System::IC_CL_OUT_OF_RANGE_8
        constexpr  XDB::REG_ADDR_TYPE IC_CL_OUT_OF_RANGE_8 = 0x1c00f8;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_8_CLP_OVERFLOW = 0x1;
        constexpr   int IC_CL_OUT_OF_RANGE_8_CLP_OVERFLOW_OFFSET = 0;
        constexpr   int IC_CL_OUT_OF_RANGE_8_CLP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_8_CLP_UNDERFLOW = 0x2;
        constexpr   int IC_CL_OUT_OF_RANGE_8_CLP_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_CL_OUT_OF_RANGE_8_CLP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_8_CLN_OVERFLOW = 0x4;
        constexpr   int IC_CL_OUT_OF_RANGE_8_CLN_OVERFLOW_OFFSET = 2;
        constexpr   int IC_CL_OUT_OF_RANGE_8_CLN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_8_CLN_UNDERFLOW = 0x8;
        constexpr   int IC_CL_OUT_OF_RANGE_8_CLN_UNDERFLOW_OFFSET = 3;
        constexpr   int IC_CL_OUT_OF_RANGE_8_CLN_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_CL_OUT_8
        constexpr  XDB::REG_ADDR_TYPE IC_CL_OUT_8 = 0x1c00fc;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_8_IC_CL_OUT = 0xffff;
        constexpr   int IC_CL_OUT_8_IC_CL_OUT_OFFSET = 0;
        constexpr   int IC_CL_OUT_8_IC_CL_OUT_RESET = 0x0;
        // Definitions for System_System::IC_SOFT_TRIGGER_8
        constexpr  XDB::REG_ADDR_TYPE IC_SOFT_TRIGGER_8 = 0x1c0200;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_8_SOFT_TRIGGER_SGT = 0x1;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_SGT_OFFSET = 0;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_8_SOFT_TRIGGER_CGT = 0x2;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_CGT_OFFSET = 1;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_8_SOFT_TRIGGER_MGT = 0x4;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_MGT_OFFSET = 2;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTL = 0x8;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTL_OFFSET = 3;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTH = 0x10;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTH_OFFSET = 4;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_8_SOFT_TRIGGER_GTRIG = 0x20;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_GTRIG_OFFSET = 5;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_8_SOFT_TRIGGER_DTRIG = 0x40;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_DTRIG_OFFSET = 6;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_DTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_8_SOFT_TRIGGER_EXTERNAL = 0x80;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_EXTERNAL_OFFSET = 7;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_8_SOFT_TRIGGER_TMU = 0x100;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_TMU_OFFSET = 8;
        constexpr   int IC_SOFT_TRIGGER_8_SOFT_TRIGGER_TMU_RESET = 0x0;
        // Definitions for System_System::IC_SOFT_STOP_8
        constexpr  XDB::REG_ADDR_TYPE IC_SOFT_STOP_8 = 0x1c0204;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_8_SOFT_STOP_SGT = 0x1;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_SGT_OFFSET = 0;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_8_SOFT_STOP_CGT = 0x2;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_CGT_OFFSET = 1;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_8_SOFT_STOP_MGT = 0x4;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_MGT_OFFSET = 2;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_8_SOFT_STOP_OGTL = 0x8;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_OGTL_OFFSET = 3;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_8_SOFT_STOP_OGTH = 0x10;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_OGTH_OFFSET = 4;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_8_SOFT_STOP_GTRIG = 0x20;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_GTRIG_OFFSET = 5;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_8_SOFT_STOP_RES = 0x40;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_RES_OFFSET = 6;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_RES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_8_SOFT_STOP_EXTERNAL = 0x80;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_EXTERNAL_OFFSET = 7;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_8_SOFT_STOP_TMU = 0x100;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_TMU_OFFSET = 8;
        constexpr   int IC_SOFT_STOP_8_SOFT_STOP_TMU_RESET = 0x0;
        // Definitions for System_System::IC_OGT_SELFTEST_8
        constexpr  XDB::REG_ADDR_TYPE IC_OGT_SELFTEST_8 = 0x1c0208;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_8_OGT_SELFTEST_ENA = 0x1;
        constexpr   int IC_OGT_SELFTEST_8_OGT_SELFTEST_ENA_OFFSET = 0;
        constexpr   int IC_OGT_SELFTEST_8_OGT_SELFTEST_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_8_OGT_HIGH_FORCE = 0x2;
        constexpr   int IC_OGT_SELFTEST_8_OGT_HIGH_FORCE_OFFSET = 1;
        constexpr   int IC_OGT_SELFTEST_8_OGT_HIGH_FORCE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_8_OGT_HIGH_SENSE = 0x4;
        constexpr   int IC_OGT_SELFTEST_8_OGT_HIGH_SENSE_OFFSET = 2;
        constexpr   int IC_OGT_SELFTEST_8_OGT_HIGH_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_8_GUARD = 0x8;
        constexpr   int IC_OGT_SELFTEST_8_GUARD_OFFSET = 3;
        constexpr   int IC_OGT_SELFTEST_8_GUARD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_8_OGT_LOW_SENSE = 0x10;
        constexpr   int IC_OGT_SELFTEST_8_OGT_LOW_SENSE_OFFSET = 4;
        constexpr   int IC_OGT_SELFTEST_8_OGT_LOW_SENSE_RESET = 0x0;
        // Definitions for System_System::IC_TIMER_STATUS_8
        constexpr  XDB::REG_ADDR_TYPE IC_TIMER_STATUS_8 = 0x1c020c;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_STATUS_8_IC_TIMER_STATUS = 0x7f;
        constexpr   int IC_TIMER_STATUS_8_IC_TIMER_STATUS_OFFSET = 0;
        constexpr   int IC_TIMER_STATUS_8_IC_TIMER_STATUS_RESET = 0x0;
        // Definitions for System_System::IC_TIMER_RESET_8
        constexpr  XDB::REG_ADDR_TYPE IC_TIMER_RESET_8 = 0x1c0210;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_8_SOFT_STOP_SGT = 0x1;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_SGT_OFFSET = 0;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_8_SOFT_STOP_CGT = 0x2;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_CGT_OFFSET = 1;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_8_SOFT_STOP_MGT = 0x4;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_MGT_OFFSET = 2;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_8_SOFT_STOP_OGTL = 0x8;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_OGTL_OFFSET = 3;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_8_SOFT_STOP_OGTH = 0x10;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_OGTH_OFFSET = 4;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_8_SOFT_STOP_GTRIG = 0x20;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_GTRIG_OFFSET = 5;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_8_NONAME = 0x40;
        constexpr   int IC_TIMER_RESET_8_NONAME_OFFSET = 6;
        constexpr   int IC_TIMER_RESET_8_NONAME_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_8_SOFT_STOP_EXTERNAL = 0x80;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_EXTERNAL_OFFSET = 7;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_8_SOFT_STOP_TMU = 0x100;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_TMU_OFFSET = 8;
        constexpr   int IC_TIMER_RESET_8_SOFT_STOP_TMU_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_DATA_LOW_8
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_LOW_8 = 0x1c0300;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_LOW_8_IC_MEAS_DATA_LOW = 0xffff;
        constexpr   int IC_MEAS_DATA_LOW_8_IC_MEAS_DATA_LOW_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_LOW_8_IC_MEAS_DATA_LOW_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_DATA_HIGH_8
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_HIGH_8 = 0x1c0304;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_HIGH_8_IC_MEAS_DATA_HIGH = 0xffff;
        constexpr   int IC_MEAS_DATA_HIGH_8_IC_MEAS_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_HIGH_8_IC_MEAS_DATA_HIGH_RESET = 0x0;
        // Definitions for System_System::IC_ADC_IN_SELECT_8
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_IN_SELECT_8 = 0x1c0308;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_IN_SELECT_8_ADC_IN_SEL0 = 0x1;
        constexpr   int IC_ADC_IN_SELECT_8_ADC_IN_SEL0_OFFSET = 0;
        constexpr   int IC_ADC_IN_SELECT_8_ADC_IN_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_IN_SELECT_8_ADC_IN_SEL1 = 0x2;
        constexpr   int IC_ADC_IN_SELECT_8_ADC_IN_SEL1_OFFSET = 1;
        constexpr   int IC_ADC_IN_SELECT_8_ADC_IN_SEL1_RESET = 0x0;
        // Definitions for System_System::IC_FILTER_SEL_8
        constexpr  XDB::REG_ADDR_TYPE IC_FILTER_SEL_8 = 0x1c030c;
        constexpr   XDB::REG_MASK_TYPE IC_FILTER_SEL_8_FILTER_SEL0 = 0x1;
        constexpr   int IC_FILTER_SEL_8_FILTER_SEL0_OFFSET = 0;
        constexpr   int IC_FILTER_SEL_8_FILTER_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FILTER_SEL_8_FILTER_SEL1 = 0x2;
        constexpr   int IC_FILTER_SEL_8_FILTER_SEL1_OFFSET = 1;
        constexpr   int IC_FILTER_SEL_8_FILTER_SEL1_RESET = 0x0;
        // Definitions for System_System::IC_NUM_SAMPLES_8
        constexpr  XDB::REG_ADDR_TYPE IC_NUM_SAMPLES_8 = 0x1c0310;
        constexpr   XDB::REG_MASK_TYPE IC_NUM_SAMPLES_8_IC_NUM_SAMPLES = 0xffff;
        constexpr   int IC_NUM_SAMPLES_8_IC_NUM_SAMPLES_OFFSET = 0;
        constexpr   int IC_NUM_SAMPLES_8_IC_NUM_SAMPLES_RESET = 0x0;
        // Definitions for System_System::IC_DIGITIZER_MODE_8
        constexpr  XDB::REG_ADDR_TYPE IC_DIGITIZER_MODE_8 = 0x1c0314;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_8_BUSY = 0x1;
        constexpr   int IC_DIGITIZER_MODE_8_BUSY_OFFSET = 0;
        constexpr   int IC_DIGITIZER_MODE_8_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_8_UNDERFLOW = 0x2;
        constexpr   int IC_DIGITIZER_MODE_8_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_DIGITIZER_MODE_8_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_8_OVERFLOW = 0x4;
        constexpr   int IC_DIGITIZER_MODE_8_OVERFLOW_OFFSET = 2;
        constexpr   int IC_DIGITIZER_MODE_8_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_8_ADDR_RST_MODE = 0x8;
        constexpr   int IC_DIGITIZER_MODE_8_ADDR_RST_MODE_OFFSET = 3;
        constexpr   int IC_DIGITIZER_MODE_8_ADDR_RST_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_8_TRIGGER_LATCH = 0x10;
        constexpr   int IC_DIGITIZER_MODE_8_TRIGGER_LATCH_OFFSET = 4;
        constexpr   int IC_DIGITIZER_MODE_8_TRIGGER_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_FREQ_LOW_8
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_FREQ_LOW_8 = 0x1c0318;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_FREQ_LOW_8_IC_SAMPLE_FREQ_LOW = 0xffff;
        constexpr   int IC_SAMPLE_FREQ_LOW_8_IC_SAMPLE_FREQ_LOW_OFFSET = 0;
        constexpr   int IC_SAMPLE_FREQ_LOW_8_IC_SAMPLE_FREQ_LOW_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_FREQ_HIGH_8
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_FREQ_HIGH_8 = 0x1c031c;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_FREQ_HIGH_8_IC_SAMPLE_FREQ_HIGH = 0x7f;
        constexpr   int IC_SAMPLE_FREQ_HIGH_8_IC_SAMPLE_FREQ_HIGH_OFFSET = 0;
        constexpr   int IC_SAMPLE_FREQ_HIGH_8_IC_SAMPLE_FREQ_HIGH_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_COUNT_8
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_COUNT_8 = 0x1c0320;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_COUNT_8_IC_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_SAMPLE_COUNT_8_IC_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_SAMPLE_COUNT_8_IC_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for System_System::IC_RESET_RAM_ADDR_8
        constexpr  XDB::REG_ADDR_TYPE IC_RESET_RAM_ADDR_8 = 0x1c0324;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_8_RESET_SMPLRAM_ADDR = 0x1;
        constexpr   int IC_RESET_RAM_ADDR_8_RESET_SMPLRAM_ADDR_OFFSET = 0;
        constexpr   int IC_RESET_RAM_ADDR_8_RESET_SMPLRAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_8_RESET_MEASRAM_ADDR = 0x2;
        constexpr   int IC_RESET_RAM_ADDR_8_RESET_MEASRAM_ADDR_OFFSET = 1;
        constexpr   int IC_RESET_RAM_ADDR_8_RESET_MEASRAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_8_RESET_TRIGGER_LATCH = 0x4;
        constexpr   int IC_RESET_RAM_ADDR_8_RESET_TRIGGER_LATCH_OFFSET = 2;
        constexpr   int IC_RESET_RAM_ADDR_8_RESET_TRIGGER_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_RAM_ADDR_8
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_RAM_ADDR_8 = 0x1c0328;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_RAM_ADDR_8_MEAS_RAM_ADDR = 0x1fff;
        constexpr   int IC_MEAS_RAM_ADDR_8_MEAS_RAM_ADDR_OFFSET = 0;
        constexpr   int IC_MEAS_RAM_ADDR_8_MEAS_RAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_RAM_ADDR_8_MEAS_RAM_ADDR_VALID = 0x2000;
        constexpr   int IC_MEAS_RAM_ADDR_8_MEAS_RAM_ADDR_VALID_OFFSET = 13;
        constexpr   int IC_MEAS_RAM_ADDR_8_MEAS_RAM_ADDR_VALID_RESET = 0x0;
        // Definitions for System_System::IC_DIG_RAM_POS_8
        constexpr  XDB::REG_ADDR_TYPE IC_DIG_RAM_POS_8 = 0x1c032c;
        constexpr   XDB::REG_MASK_TYPE IC_DIG_RAM_POS_8_IC_DIG_RAM_POS = 0x3fff;
        constexpr   int IC_DIG_RAM_POS_8_IC_DIG_RAM_POS_OFFSET = 0;
        constexpr   int IC_DIG_RAM_POS_8_IC_DIG_RAM_POS_RESET = 0x0;
        // Definitions for System_System::IC_ADC_VALUE_8
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_VALUE_8 = 0x1c0330;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_VALUE_8_IC_ADC_VALUE = 0xffff;
        constexpr   int IC_ADC_VALUE_8_IC_ADC_VALUE_OFFSET = 0;
        constexpr   int IC_ADC_VALUE_8_IC_ADC_VALUE_RESET = 0x0;
        // Definitions for System_System::IC_ADC_TESTREG2_8
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_TESTREG2_8 = 0x1c0334;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TESTREG2_8_IC_ADC_TESTREG2 = 0xffff;
        constexpr   int IC_ADC_TESTREG2_8_IC_ADC_TESTREG2_OFFSET = 0;
        constexpr   int IC_ADC_TESTREG2_8_IC_ADC_TESTREG2_RESET = 0x0;
        // Definitions for System_System::IC_DA_TEST_REG_8
        constexpr  XDB::REG_ADDR_TYPE IC_DA_TEST_REG_8 = 0x1c0338;
        constexpr   XDB::REG_MASK_TYPE IC_DA_TEST_REG_8_IC_DA_TEST_REG = 0xff;
        constexpr   int IC_DA_TEST_REG_8_IC_DA_TEST_REG_OFFSET = 0;
        constexpr   int IC_DA_TEST_REG_8_IC_DA_TEST_REG_RESET = 0x0;
        // Definitions for System_System::IC_DIFF_AMP_RANGE_8
        constexpr  XDB::REG_ADDR_TYPE IC_DIFF_AMP_RANGE_8 = 0x1c0340;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_8_RANGE0 = 0x1;
        constexpr   int IC_DIFF_AMP_RANGE_8_RANGE0_OFFSET = 0;
        constexpr   int IC_DIFF_AMP_RANGE_8_RANGE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_8_RANGE1 = 0x2;
        constexpr   int IC_DIFF_AMP_RANGE_8_RANGE1_OFFSET = 1;
        constexpr   int IC_DIFF_AMP_RANGE_8_RANGE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_8_EXT_SEL = 0x1f;
        constexpr   int IC_DIFF_AMP_RANGE_8_EXT_SEL_OFFSET = 0;
        constexpr   int IC_DIFF_AMP_RANGE_8_EXT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_8_EXT_INVERT = 0x20;
        constexpr   int IC_DIFF_AMP_RANGE_8_EXT_INVERT_OFFSET = 5;
        constexpr   int IC_DIFF_AMP_RANGE_8_EXT_INVERT_RESET = 0x0;
      // End Module System
      // Begin Module System
        // Definitions for System_System::IC_PLD_VER_12
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_VER_12 = 0x1e0034;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_12_IC_PLD_VER_SEL = 0x7;
        constexpr   int IC_PLD_VER_12_IC_PLD_VER_SEL_OFFSET = 0;
        constexpr   int IC_PLD_VER_12_IC_PLD_VER_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_VER_12_IC_PLD_VER_RB = 0xffff;
        constexpr   int IC_PLD_VER_12_IC_PLD_VER_RB_OFFSET = 0;
        constexpr   int IC_PLD_VER_12_IC_PLD_VER_RB_RESET = 0x0;
        // Definitions for System_System::IC_REG_TEST_12
        constexpr  XDB::REG_ADDR_TYPE IC_REG_TEST_12 = 0x1e0038;
        constexpr   XDB::REG_MASK_TYPE IC_REG_TEST_12_IC_REG_TEST = 0xffff;
        constexpr   int IC_REG_TEST_12_IC_REG_TEST_OFFSET = 0;
        constexpr   int IC_REG_TEST_12_IC_REG_TEST_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_RLYS_12
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_RLYS_12 = 0x1e003c;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_RLYS_12_IC_KELVIN_RLYS = 0x1;
        constexpr   int IC_KELVIN_RLYS_12_IC_KELVIN_RLYS_OFFSET = 0;
        constexpr   int IC_KELVIN_RLYS_12_IC_KELVIN_RLYS_RESET = 0x0;
        // Definitions for System_System::IC_REG_ST_12
        constexpr  XDB::REG_ADDR_TYPE IC_REG_ST_12 = 0x1e0044;
        constexpr   XDB::REG_MASK_TYPE IC_REG_ST_12_IC_REG_ST = 0x3;
        constexpr   int IC_REG_ST_12_IC_REG_ST_OFFSET = 0;
        constexpr   int IC_REG_ST_12_IC_REG_ST_RESET = 0x0;
        // Definitions for System_System::IC_CAL_HI_GUARD_12
        constexpr  XDB::REG_ADDR_TYPE IC_CAL_HI_GUARD_12 = 0x1e0048;
        constexpr   XDB::REG_MASK_TYPE IC_CAL_HI_GUARD_12_IC_CAL_HI_GUARD = 0x1;
        constexpr   int IC_CAL_HI_GUARD_12_IC_CAL_HI_GUARD_OFFSET = 0;
        constexpr   int IC_CAL_HI_GUARD_12_IC_CAL_HI_GUARD_RESET = 0x0;
        // Definitions for System_System::IC_REG_SR_12
        constexpr  XDB::REG_ADDR_TYPE IC_REG_SR_12 = 0x1e004c;
        constexpr   XDB::REG_MASK_TYPE IC_REG_SR_12_IC_REG_SR = 0x1;
        constexpr   int IC_REG_SR_12_IC_REG_SR_OFFSET = 0;
        constexpr   int IC_REG_SR_12_IC_REG_SR_RESET = 0x0;
        // Definitions for System_System::IC_FS_CLAMP_REG_12
        constexpr  XDB::REG_ADDR_TYPE IC_FS_CLAMP_REG_12 = 0x1e0050;
        constexpr   XDB::REG_MASK_TYPE IC_FS_CLAMP_REG_12_IC_FS_CLAMP_REG = 0x1;
        constexpr   int IC_FS_CLAMP_REG_12_IC_FS_CLAMP_REG_OFFSET = 0;
        constexpr   int IC_FS_CLAMP_REG_12_IC_FS_CLAMP_REG_RESET = 0x0;
        // Definitions for System_System::IC_HI_LO_S_SHORT_12
        constexpr  XDB::REG_ADDR_TYPE IC_HI_LO_S_SHORT_12 = 0x1e0054;
        constexpr   XDB::REG_MASK_TYPE IC_HI_LO_S_SHORT_12_IC_HI_LO_S_SHORT = 0xf;
        constexpr   int IC_HI_LO_S_SHORT_12_IC_HI_LO_S_SHORT_OFFSET = 0;
        constexpr   int IC_HI_LO_S_SHORT_12_IC_HI_LO_S_SHORT_RESET = 0x0;
        // Definitions for System_System::IC_FORCE_SECURITY_ALARM_12
        constexpr  XDB::REG_ADDR_TYPE IC_FORCE_SECURITY_ALARM_12 = 0x1e0058;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_SECURITY_ALARM_12_IC_FORCE_SECURITY_ALARM = 0x1;
        constexpr   int IC_FORCE_SECURITY_ALARM_12_IC_FORCE_SECURITY_ALARM_OFFSET = 0;
        constexpr   int IC_FORCE_SECURITY_ALARM_12_IC_FORCE_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_FORCE_ALARMS_12
        constexpr  XDB::REG_ADDR_TYPE IC_FORCE_ALARMS_12 = 0x1e005c;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_CLP = 0x1;
        constexpr   int IC_FORCE_ALARMS_12_CLP_OFFSET = 0;
        constexpr   int IC_FORCE_ALARMS_12_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_CLN = 0x2;
        constexpr   int IC_FORCE_ALARMS_12_CLN_OFFSET = 1;
        constexpr   int IC_FORCE_ALARMS_12_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_SNRD = 0x4;
        constexpr   int IC_FORCE_ALARMS_12_SNRD_OFFSET = 2;
        constexpr   int IC_FORCE_ALARMS_12_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_TOV_AMP = 0x8;
        constexpr   int IC_FORCE_ALARMS_12_TOV_AMP_OFFSET = 3;
        constexpr   int IC_FORCE_ALARMS_12_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_ADC_OVERFLOW = 0x10;
        constexpr   int IC_FORCE_ALARMS_12_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_FORCE_ALARMS_12_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_FORCE_ALARMS_12_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_FORCE_ALARMS_12_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_SV_OVERFLOW = 0x40;
        constexpr   int IC_FORCE_ALARMS_12_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_FORCE_ALARMS_12_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_SV_UNDERFLOW = 0x80;
        constexpr   int IC_FORCE_ALARMS_12_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_FORCE_ALARMS_12_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_CP_OVERFLOW = 0x100;
        constexpr   int IC_FORCE_ALARMS_12_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_FORCE_ALARMS_12_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_CP_UNDERFLOW = 0x200;
        constexpr   int IC_FORCE_ALARMS_12_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_FORCE_ALARMS_12_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_CN_OVERFLOW = 0x400;
        constexpr   int IC_FORCE_ALARMS_12_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_FORCE_ALARMS_12_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_CN_UNDERFLOW = 0x800;
        constexpr   int IC_FORCE_ALARMS_12_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_FORCE_ALARMS_12_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FORCE_ALARMS_12_SECURITY_ALARM = 0x1000;
        constexpr   int IC_FORCE_ALARMS_12_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_FORCE_ALARMS_12_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_READ_ALARM_12
        constexpr  XDB::REG_ADDR_TYPE IC_READ_ALARM_12 = 0x1e0060;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_CLP = 0x1;
        constexpr   int IC_READ_ALARM_12_CLP_OFFSET = 0;
        constexpr   int IC_READ_ALARM_12_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_CLN = 0x2;
        constexpr   int IC_READ_ALARM_12_CLN_OFFSET = 1;
        constexpr   int IC_READ_ALARM_12_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_SNRD = 0x4;
        constexpr   int IC_READ_ALARM_12_SNRD_OFFSET = 2;
        constexpr   int IC_READ_ALARM_12_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_TOV_AMP = 0x8;
        constexpr   int IC_READ_ALARM_12_TOV_AMP_OFFSET = 3;
        constexpr   int IC_READ_ALARM_12_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_ADC_OVERFLOW = 0x10;
        constexpr   int IC_READ_ALARM_12_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_READ_ALARM_12_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_READ_ALARM_12_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_READ_ALARM_12_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_SV_OVERFLOW = 0x40;
        constexpr   int IC_READ_ALARM_12_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_READ_ALARM_12_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_SV_UNDERFLOW = 0x80;
        constexpr   int IC_READ_ALARM_12_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_READ_ALARM_12_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_CP_OVERFLOW = 0x100;
        constexpr   int IC_READ_ALARM_12_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_READ_ALARM_12_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_CP_UNDERFLOW = 0x200;
        constexpr   int IC_READ_ALARM_12_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_READ_ALARM_12_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_CN_OVERFLOW = 0x400;
        constexpr   int IC_READ_ALARM_12_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_READ_ALARM_12_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_CN_UNDERFLOW = 0x800;
        constexpr   int IC_READ_ALARM_12_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_READ_ALARM_12_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_ALARM_12_SECURITY_ALARM = 0x1000;
        constexpr   int IC_READ_ALARM_12_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_READ_ALARM_12_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_READ_STORED_ALARM_12
        constexpr  XDB::REG_ADDR_TYPE IC_READ_STORED_ALARM_12 = 0x1e0064;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_CLP = 0x1;
        constexpr   int IC_READ_STORED_ALARM_12_CLP_OFFSET = 0;
        constexpr   int IC_READ_STORED_ALARM_12_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_CLN = 0x2;
        constexpr   int IC_READ_STORED_ALARM_12_CLN_OFFSET = 1;
        constexpr   int IC_READ_STORED_ALARM_12_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_SNRD = 0x4;
        constexpr   int IC_READ_STORED_ALARM_12_SNRD_OFFSET = 2;
        constexpr   int IC_READ_STORED_ALARM_12_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_TOV_AMP = 0x8;
        constexpr   int IC_READ_STORED_ALARM_12_TOV_AMP_OFFSET = 3;
        constexpr   int IC_READ_STORED_ALARM_12_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_TURNED_OFF_GATES = 0x10;
        constexpr   int IC_READ_STORED_ALARM_12_TURNED_OFF_GATES_OFFSET = 4;
        constexpr   int IC_READ_STORED_ALARM_12_TURNED_OFF_GATES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_ADC_OVERFLOW = 0x10;
        constexpr   int IC_READ_STORED_ALARM_12_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_READ_STORED_ALARM_12_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_READ_STORED_ALARM_12_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_READ_STORED_ALARM_12_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_SV_OVERFLOW = 0x40;
        constexpr   int IC_READ_STORED_ALARM_12_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_READ_STORED_ALARM_12_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_SV_UNDERFLOW = 0x80;
        constexpr   int IC_READ_STORED_ALARM_12_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_READ_STORED_ALARM_12_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_CP_OVERFLOW = 0x100;
        constexpr   int IC_READ_STORED_ALARM_12_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_READ_STORED_ALARM_12_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_CP_UNDERFLOW = 0x200;
        constexpr   int IC_READ_STORED_ALARM_12_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_READ_STORED_ALARM_12_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_CN_OVERFLOW = 0x400;
        constexpr   int IC_READ_STORED_ALARM_12_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_READ_STORED_ALARM_12_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_READ_STORED_ALARM_12_CN_UNDERFLOW = 0x800;
        constexpr   int IC_READ_STORED_ALARM_12_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_READ_STORED_ALARM_12_CN_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_SUM_ALARM_ENABLE_12
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_ALARM_ENABLE_12 = 0x1e0068;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_CLP = 0x1;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CLP_OFFSET = 0;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_CLN = 0x2;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CLN_OFFSET = 1;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_SNRD = 0x4;
        constexpr   int IC_SUM_ALARM_ENABLE_12_SNRD_OFFSET = 2;
        constexpr   int IC_SUM_ALARM_ENABLE_12_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_TOV_AMP = 0x8;
        constexpr   int IC_SUM_ALARM_ENABLE_12_TOV_AMP_OFFSET = 3;
        constexpr   int IC_SUM_ALARM_ENABLE_12_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_ADC_OVERFLOW = 0x10;
        constexpr   int IC_SUM_ALARM_ENABLE_12_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_SUM_ALARM_ENABLE_12_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_SUM_ALARM_ENABLE_12_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_SUM_ALARM_ENABLE_12_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_SV_OVERFLOW = 0x40;
        constexpr   int IC_SUM_ALARM_ENABLE_12_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_SUM_ALARM_ENABLE_12_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_SV_UNDERFLOW = 0x80;
        constexpr   int IC_SUM_ALARM_ENABLE_12_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_SUM_ALARM_ENABLE_12_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_CP_OVERFLOW = 0x100;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_CP_UNDERFLOW = 0x200;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_CN_OVERFLOW = 0x400;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_CN_UNDERFLOW = 0x800;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_SUM_ALARM_ENABLE_12_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_ALARM_ENABLE_12_SECURITY_ALARM = 0x1000;
        constexpr   int IC_SUM_ALARM_ENABLE_12_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_SUM_ALARM_ENABLE_12_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_SUM_STORE_ENABLE_12
        constexpr  XDB::REG_ADDR_TYPE IC_SUM_STORE_ENABLE_12 = 0x1e006c;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_CLP = 0x1;
        constexpr   int IC_SUM_STORE_ENABLE_12_CLP_OFFSET = 0;
        constexpr   int IC_SUM_STORE_ENABLE_12_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_CLN = 0x2;
        constexpr   int IC_SUM_STORE_ENABLE_12_CLN_OFFSET = 1;
        constexpr   int IC_SUM_STORE_ENABLE_12_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_SNRD = 0x4;
        constexpr   int IC_SUM_STORE_ENABLE_12_SNRD_OFFSET = 2;
        constexpr   int IC_SUM_STORE_ENABLE_12_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_TOV_AMP = 0x8;
        constexpr   int IC_SUM_STORE_ENABLE_12_TOV_AMP_OFFSET = 3;
        constexpr   int IC_SUM_STORE_ENABLE_12_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_ADC_OVERFLOW = 0x10;
        constexpr   int IC_SUM_STORE_ENABLE_12_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_SUM_STORE_ENABLE_12_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_SUM_STORE_ENABLE_12_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_SUM_STORE_ENABLE_12_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_SV_OVERFLOW = 0x40;
        constexpr   int IC_SUM_STORE_ENABLE_12_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_SUM_STORE_ENABLE_12_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_SV_UNDERFLOW = 0x80;
        constexpr   int IC_SUM_STORE_ENABLE_12_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_SUM_STORE_ENABLE_12_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_CP_OVERFLOW = 0x100;
        constexpr   int IC_SUM_STORE_ENABLE_12_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_SUM_STORE_ENABLE_12_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_CP_UNDERFLOW = 0x200;
        constexpr   int IC_SUM_STORE_ENABLE_12_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_SUM_STORE_ENABLE_12_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_CN_OVERFLOW = 0x400;
        constexpr   int IC_SUM_STORE_ENABLE_12_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_SUM_STORE_ENABLE_12_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_CN_UNDERFLOW = 0x800;
        constexpr   int IC_SUM_STORE_ENABLE_12_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_SUM_STORE_ENABLE_12_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SUM_STORE_ENABLE_12_SECURITY_ALARM = 0x1000;
        constexpr   int IC_SUM_STORE_ENABLE_12_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_SUM_STORE_ENABLE_12_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_STORE_ALARM_ENABLE_12
        constexpr  XDB::REG_ADDR_TYPE IC_STORE_ALARM_ENABLE_12 = 0x1e0070;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_CLP = 0x1;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CLP_OFFSET = 0;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CLP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_CLN = 0x2;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CLN_OFFSET = 1;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CLN_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_SNRD = 0x4;
        constexpr   int IC_STORE_ALARM_ENABLE_12_SNRD_OFFSET = 2;
        constexpr   int IC_STORE_ALARM_ENABLE_12_SNRD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_TOV_AMP = 0x8;
        constexpr   int IC_STORE_ALARM_ENABLE_12_TOV_AMP_OFFSET = 3;
        constexpr   int IC_STORE_ALARM_ENABLE_12_TOV_AMP_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_ADC_OVERFLOW = 0x10;
        constexpr   int IC_STORE_ALARM_ENABLE_12_ADC_OVERFLOW_OFFSET = 4;
        constexpr   int IC_STORE_ALARM_ENABLE_12_ADC_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_ADC_UNDERFLOW = 0x20;
        constexpr   int IC_STORE_ALARM_ENABLE_12_ADC_UNDERFLOW_OFFSET = 5;
        constexpr   int IC_STORE_ALARM_ENABLE_12_ADC_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_SV_OVERFLOW = 0x40;
        constexpr   int IC_STORE_ALARM_ENABLE_12_SV_OVERFLOW_OFFSET = 6;
        constexpr   int IC_STORE_ALARM_ENABLE_12_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_SV_UNDERFLOW = 0x80;
        constexpr   int IC_STORE_ALARM_ENABLE_12_SV_UNDERFLOW_OFFSET = 7;
        constexpr   int IC_STORE_ALARM_ENABLE_12_SV_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_CP_OVERFLOW = 0x100;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CP_OVERFLOW_OFFSET = 8;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_CP_UNDERFLOW = 0x200;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CP_UNDERFLOW_OFFSET = 9;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_CN_OVERFLOW = 0x400;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CN_OVERFLOW_OFFSET = 10;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_CN_UNDERFLOW = 0x800;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CN_UNDERFLOW_OFFSET = 11;
        constexpr   int IC_STORE_ALARM_ENABLE_12_CN_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_STORE_ALARM_ENABLE_12_SECURITY_ALARM = 0x1000;
        constexpr   int IC_STORE_ALARM_ENABLE_12_SECURITY_ALARM_OFFSET = 12;
        constexpr   int IC_STORE_ALARM_ENABLE_12_SECURITY_ALARM_RESET = 0x0;
        // Definitions for System_System::IC_CLEAR_ALARMS_12
        constexpr  XDB::REG_ADDR_TYPE IC_CLEAR_ALARMS_12 = 0x1e0074;
        constexpr   XDB::REG_MASK_TYPE IC_CLEAR_ALARMS_12_CLEAR = 0x1;
        constexpr   int IC_CLEAR_ALARMS_12_CLEAR_OFFSET = 0;
        constexpr   int IC_CLEAR_ALARMS_12_CLEAR_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_TX_CNT_LO_12
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_TX_CNT_LO_12 = 0x1e0078;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_TX_CNT_LO_12_IC_SERBUS_TX_CNT_LO = 0xffff;
        constexpr   int IC_SERBUS_TX_CNT_LO_12_IC_SERBUS_TX_CNT_LO_OFFSET = 0;
        constexpr   int IC_SERBUS_TX_CNT_LO_12_IC_SERBUS_TX_CNT_LO_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_TX_CNT_HI_12
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_TX_CNT_HI_12 = 0x1e007c;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_TX_CNT_HI_12_IC_SERBUS_TX_CNT_HI = 0xffff;
        constexpr   int IC_SERBUS_TX_CNT_HI_12_IC_SERBUS_TX_CNT_HI_OFFSET = 0;
        constexpr   int IC_SERBUS_TX_CNT_HI_12_IC_SERBUS_TX_CNT_HI_RESET = 0x0;
        // Definitions for System_System::IC_I_RANGE_12
        constexpr  XDB::REG_ADDR_TYPE IC_I_RANGE_12 = 0x1e0080;
        constexpr   XDB::REG_MASK_TYPE IC_I_RANGE_12_IC_I_RANGE = 0x3ff;
        constexpr   int IC_I_RANGE_12_IC_I_RANGE_OFFSET = 0;
        constexpr   int IC_I_RANGE_12_IC_I_RANGE_RESET = 0x0;
        // Definitions for System_System::IC_V_RANGE_12
        constexpr  XDB::REG_ADDR_TYPE IC_V_RANGE_12 = 0x1e0084;
        constexpr   XDB::REG_MASK_TYPE IC_V_RANGE_12_IC_V_RANGE = 0xf;
        constexpr   int IC_V_RANGE_12_IC_V_RANGE_OFFSET = 0;
        constexpr   int IC_V_RANGE_12_IC_V_RANGE_RESET = 0x0;
        // Definitions for System_System::IC_HOLD_REGISTER_12
        constexpr  XDB::REG_ADDR_TYPE IC_HOLD_REGISTER_12 = 0x1e0088;
        constexpr   XDB::REG_MASK_TYPE IC_HOLD_REGISTER_12_SOURCE_HOLD = 0x1;
        constexpr   int IC_HOLD_REGISTER_12_SOURCE_HOLD_OFFSET = 0;
        constexpr   int IC_HOLD_REGISTER_12_SOURCE_HOLD_RESET = 0x0;
        // Definitions for System_System::IC_MODULATION_MODE_12
        constexpr  XDB::REG_ADDR_TYPE IC_MODULATION_MODE_12 = 0x1e008c;
        constexpr   XDB::REG_MASK_TYPE IC_MODULATION_MODE_12_V_MODE = 0x1;
        constexpr   int IC_MODULATION_MODE_12_V_MODE_OFFSET = 0;
        constexpr   int IC_MODULATION_MODE_12_V_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_MODULATION_MODE_12_I_MODE = 0x2;
        constexpr   int IC_MODULATION_MODE_12_I_MODE_OFFSET = 1;
        constexpr   int IC_MODULATION_MODE_12_I_MODE_RESET = 0x0;
        // Definitions for System_System::IC_POWER_SUPPLY_12
        constexpr  XDB::REG_ADDR_TYPE IC_POWER_SUPPLY_12 = 0x1e0090;
        constexpr   XDB::REG_MASK_TYPE IC_POWER_SUPPLY_12_P36V_ON = 0x1;
        constexpr   int IC_POWER_SUPPLY_12_P36V_ON_OFFSET = 0;
        constexpr   int IC_POWER_SUPPLY_12_P36V_ON_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_POWER_SUPPLY_12_P72V_ON = 0x2;
        constexpr   int IC_POWER_SUPPLY_12_P72V_ON_OFFSET = 1;
        constexpr   int IC_POWER_SUPPLY_12_P72V_ON_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_READ_12
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_READ_12 = 0x1e0094;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_READ_12_KEL_HI_READ = 0x1;
        constexpr   int IC_KELVIN_READ_12_KEL_HI_READ_OFFSET = 0;
        constexpr   int IC_KELVIN_READ_12_KEL_HI_READ_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_READ_12_KEL_LO_READ = 0x2;
        constexpr   int IC_KELVIN_READ_12_KEL_LO_READ_OFFSET = 1;
        constexpr   int IC_KELVIN_READ_12_KEL_LO_READ_RESET = 0x0;
        // Definitions for System_System::IC_COMP_READ_12
        constexpr  XDB::REG_ADDR_TYPE IC_COMP_READ_12 = 0x1e0098;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_12_COMP_V1 = 0x1;
        constexpr   int IC_COMP_READ_12_COMP_V1_OFFSET = 0;
        constexpr   int IC_COMP_READ_12_COMP_V1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_12_COMP_V2 = 0x2;
        constexpr   int IC_COMP_READ_12_COMP_V2_OFFSET = 1;
        constexpr   int IC_COMP_READ_12_COMP_V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_12_COMP_I1 = 0x4;
        constexpr   int IC_COMP_READ_12_COMP_I1_OFFSET = 2;
        constexpr   int IC_COMP_READ_12_COMP_I1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_12_COMP_I2 = 0x8;
        constexpr   int IC_COMP_READ_12_COMP_I2_OFFSET = 3;
        constexpr   int IC_COMP_READ_12_COMP_I2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_12_COMP_V_HYST = 0x10;
        constexpr   int IC_COMP_READ_12_COMP_V_HYST_OFFSET = 4;
        constexpr   int IC_COMP_READ_12_COMP_V_HYST_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_COMP_READ_12_COMP_I_HYST = 0x20;
        constexpr   int IC_COMP_READ_12_COMP_I_HYST_OFFSET = 5;
        constexpr   int IC_COMP_READ_12_COMP_I_HYST_RESET = 0x0;
        // Definitions for System_System::IC_KELVIN_LATCH_12
        constexpr  XDB::REG_ADDR_TYPE IC_KELVIN_LATCH_12 = 0x1e009c;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_LATCH_12_KEL_HI_LATCH = 0x1;
        constexpr   int IC_KELVIN_LATCH_12_KEL_HI_LATCH_OFFSET = 0;
        constexpr   int IC_KELVIN_LATCH_12_KEL_HI_LATCH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_KELVIN_LATCH_12_KEL_LO_LATCH = 0x2;
        constexpr   int IC_KELVIN_LATCH_12_KEL_LO_LATCH_OFFSET = 1;
        constexpr   int IC_KELVIN_LATCH_12_KEL_LO_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_SOURCE_VALUE_DAC_12
        constexpr  XDB::REG_ADDR_TYPE IC_SOURCE_VALUE_DAC_12 = 0x1e00a0;
        constexpr   XDB::REG_MASK_TYPE IC_SOURCE_VALUE_DAC_12_IC_SOURCE_VALUE_DAC = 0xffff;
        constexpr   int IC_SOURCE_VALUE_DAC_12_IC_SOURCE_VALUE_DAC_OFFSET = 0;
        constexpr   int IC_SOURCE_VALUE_DAC_12_IC_SOURCE_VALUE_DAC_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_POS_DAC_12
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_POS_DAC_12 = 0x1e00a4;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_POS_DAC_12_IC_CLAMP_POS_DAC = 0xffff;
        constexpr   int IC_CLAMP_POS_DAC_12_IC_CLAMP_POS_DAC_OFFSET = 0;
        constexpr   int IC_CLAMP_POS_DAC_12_IC_CLAMP_POS_DAC_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_NEG_DAC_12
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_NEG_DAC_12 = 0x1e00a8;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_NEG_DAC_12_IC_CLAMP_NEG_DAC = 0xffff;
        constexpr   int IC_CLAMP_NEG_DAC_12_IC_CLAMP_NEG_DAC_OFFSET = 0;
        constexpr   int IC_CLAMP_NEG_DAC_12_IC_CLAMP_NEG_DAC_RESET = 0x0;
        // Definitions for System_System::IC_SOURCE_VALUE_TARGET_12
        constexpr  XDB::REG_ADDR_TYPE IC_SOURCE_VALUE_TARGET_12 = 0x1e00b0;
        constexpr   XDB::REG_MASK_TYPE IC_SOURCE_VALUE_TARGET_12_IC_SOURCE_VALUE_TARGET = 0xffff;
        constexpr   int IC_SOURCE_VALUE_TARGET_12_IC_SOURCE_VALUE_TARGET_OFFSET = 0;
        constexpr   int IC_SOURCE_VALUE_TARGET_12_IC_SOURCE_VALUE_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_POS_TARGET_12
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_POS_TARGET_12 = 0x1e00b4;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_POS_TARGET_12_IC_CLAMP_POS_TARGET = 0xffff;
        constexpr   int IC_CLAMP_POS_TARGET_12_IC_CLAMP_POS_TARGET_OFFSET = 0;
        constexpr   int IC_CLAMP_POS_TARGET_12_IC_CLAMP_POS_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_CLAMP_NEG_TARGET_12
        constexpr  XDB::REG_ADDR_TYPE IC_CLAMP_NEG_TARGET_12 = 0x1e00b8;
        constexpr   XDB::REG_MASK_TYPE IC_CLAMP_NEG_TARGET_12_IC_CLAMP_NEG_TARGET = 0xffff;
        constexpr   int IC_CLAMP_NEG_TARGET_12_IC_CLAMP_NEG_TARGET_OFFSET = 0;
        constexpr   int IC_CLAMP_NEG_TARGET_12_IC_CLAMP_NEG_TARGET_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_RX_CNT_LO_12
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_RX_CNT_LO_12 = 0x1e00e0;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_RX_CNT_LO_12_IC_SERBUS_RX_CNT_LO = 0xffff;
        constexpr   int IC_SERBUS_RX_CNT_LO_12_IC_SERBUS_RX_CNT_LO_OFFSET = 0;
        constexpr   int IC_SERBUS_RX_CNT_LO_12_IC_SERBUS_RX_CNT_LO_RESET = 0x0;
        // Definitions for System_System::IC_SERBUS_RX_CNT_HI_12
        constexpr  XDB::REG_ADDR_TYPE IC_SERBUS_RX_CNT_HI_12 = 0x1e00e4;
        constexpr   XDB::REG_MASK_TYPE IC_SERBUS_RX_CNT_HI_12_IC_SERBUS_RX_CNT_HI = 0xffff;
        constexpr   int IC_SERBUS_RX_CNT_HI_12_IC_SERBUS_RX_CNT_HI_OFFSET = 0;
        constexpr   int IC_SERBUS_RX_CNT_HI_12_IC_SERBUS_RX_CNT_HI_RESET = 0x0;
        // Definitions for System_System::IC_PLD_BUILD_12
        constexpr  XDB::REG_ADDR_TYPE IC_PLD_BUILD_12 = 0x1e00ec;
        constexpr   XDB::REG_MASK_TYPE IC_PLD_BUILD_12_IC_PLD_BUILD = 0xffff;
        constexpr   int IC_PLD_BUILD_12_IC_PLD_BUILD_OFFSET = 0;
        constexpr   int IC_PLD_BUILD_12_IC_PLD_BUILD_RESET = 0x0;
        // Definitions for System_System::IC_SV_OUT_OF_RANGE_12
        constexpr  XDB::REG_ADDR_TYPE IC_SV_OUT_OF_RANGE_12 = 0x1e00f0;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_OF_RANGE_12_SV_OVERFLOW = 0x1;
        constexpr   int IC_SV_OUT_OF_RANGE_12_SV_OVERFLOW_OFFSET = 0;
        constexpr   int IC_SV_OUT_OF_RANGE_12_SV_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_OF_RANGE_12_SV_UNDERFLOW = 0x2;
        constexpr   int IC_SV_OUT_OF_RANGE_12_SV_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_SV_OUT_OF_RANGE_12_SV_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_SV_OUT_12
        constexpr  XDB::REG_ADDR_TYPE IC_SV_OUT_12 = 0x1e00f4;
        constexpr   XDB::REG_MASK_TYPE IC_SV_OUT_12_IC_SV_OUT = 0xffff;
        constexpr   int IC_SV_OUT_12_IC_SV_OUT_OFFSET = 0;
        constexpr   int IC_SV_OUT_12_IC_SV_OUT_RESET = 0x0;
        // Definitions for System_System::IC_CL_OUT_OF_RANGE_12
        constexpr  XDB::REG_ADDR_TYPE IC_CL_OUT_OF_RANGE_12 = 0x1e00f8;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_12_CLP_OVERFLOW = 0x1;
        constexpr   int IC_CL_OUT_OF_RANGE_12_CLP_OVERFLOW_OFFSET = 0;
        constexpr   int IC_CL_OUT_OF_RANGE_12_CLP_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_12_CLP_UNDERFLOW = 0x2;
        constexpr   int IC_CL_OUT_OF_RANGE_12_CLP_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_CL_OUT_OF_RANGE_12_CLP_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_12_CLN_OVERFLOW = 0x4;
        constexpr   int IC_CL_OUT_OF_RANGE_12_CLN_OVERFLOW_OFFSET = 2;
        constexpr   int IC_CL_OUT_OF_RANGE_12_CLN_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_OF_RANGE_12_CLN_UNDERFLOW = 0x8;
        constexpr   int IC_CL_OUT_OF_RANGE_12_CLN_UNDERFLOW_OFFSET = 3;
        constexpr   int IC_CL_OUT_OF_RANGE_12_CLN_UNDERFLOW_RESET = 0x0;
        // Definitions for System_System::IC_CL_OUT_12
        constexpr  XDB::REG_ADDR_TYPE IC_CL_OUT_12 = 0x1e00fc;
        constexpr   XDB::REG_MASK_TYPE IC_CL_OUT_12_IC_CL_OUT = 0xffff;
        constexpr   int IC_CL_OUT_12_IC_CL_OUT_OFFSET = 0;
        constexpr   int IC_CL_OUT_12_IC_CL_OUT_RESET = 0x0;
        // Definitions for System_System::IC_SOFT_TRIGGER_12
        constexpr  XDB::REG_ADDR_TYPE IC_SOFT_TRIGGER_12 = 0x1e0200;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_12_SOFT_TRIGGER_SGT = 0x1;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_SGT_OFFSET = 0;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_12_SOFT_TRIGGER_CGT = 0x2;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_CGT_OFFSET = 1;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_12_SOFT_TRIGGER_MGT = 0x4;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_MGT_OFFSET = 2;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTL = 0x8;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTL_OFFSET = 3;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTH = 0x10;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTH_OFFSET = 4;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_12_SOFT_TRIGGER_GTRIG = 0x20;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_GTRIG_OFFSET = 5;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_12_SOFT_TRIGGER_DTRIG = 0x40;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_DTRIG_OFFSET = 6;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_DTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_12_SOFT_TRIGGER_EXTERNAL = 0x80;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_EXTERNAL_OFFSET = 7;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_TRIGGER_12_SOFT_TRIGGER_TMU = 0x100;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_TMU_OFFSET = 8;
        constexpr   int IC_SOFT_TRIGGER_12_SOFT_TRIGGER_TMU_RESET = 0x0;
        // Definitions for System_System::IC_SOFT_STOP_12
        constexpr  XDB::REG_ADDR_TYPE IC_SOFT_STOP_12 = 0x1e0204;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_12_SOFT_STOP_SGT = 0x1;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_SGT_OFFSET = 0;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_12_SOFT_STOP_CGT = 0x2;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_CGT_OFFSET = 1;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_12_SOFT_STOP_MGT = 0x4;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_MGT_OFFSET = 2;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_12_SOFT_STOP_OGTL = 0x8;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_OGTL_OFFSET = 3;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_12_SOFT_STOP_OGTH = 0x10;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_OGTH_OFFSET = 4;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_12_SOFT_STOP_GTRIG = 0x20;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_GTRIG_OFFSET = 5;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_12_SOFT_STOP_RES = 0x40;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_RES_OFFSET = 6;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_RES_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_12_SOFT_STOP_EXTERNAL = 0x80;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_EXTERNAL_OFFSET = 7;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_SOFT_STOP_12_SOFT_STOP_TMU = 0x100;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_TMU_OFFSET = 8;
        constexpr   int IC_SOFT_STOP_12_SOFT_STOP_TMU_RESET = 0x0;
        // Definitions for System_System::IC_OGT_SELFTEST_12
        constexpr  XDB::REG_ADDR_TYPE IC_OGT_SELFTEST_12 = 0x1e0208;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_12_OGT_SELFTEST_ENA = 0x1;
        constexpr   int IC_OGT_SELFTEST_12_OGT_SELFTEST_ENA_OFFSET = 0;
        constexpr   int IC_OGT_SELFTEST_12_OGT_SELFTEST_ENA_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_12_OGT_HIGH_FORCE = 0x2;
        constexpr   int IC_OGT_SELFTEST_12_OGT_HIGH_FORCE_OFFSET = 1;
        constexpr   int IC_OGT_SELFTEST_12_OGT_HIGH_FORCE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_12_OGT_HIGH_SENSE = 0x4;
        constexpr   int IC_OGT_SELFTEST_12_OGT_HIGH_SENSE_OFFSET = 2;
        constexpr   int IC_OGT_SELFTEST_12_OGT_HIGH_SENSE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_12_GUARD = 0x8;
        constexpr   int IC_OGT_SELFTEST_12_GUARD_OFFSET = 3;
        constexpr   int IC_OGT_SELFTEST_12_GUARD_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_OGT_SELFTEST_12_OGT_LOW_SENSE = 0x10;
        constexpr   int IC_OGT_SELFTEST_12_OGT_LOW_SENSE_OFFSET = 4;
        constexpr   int IC_OGT_SELFTEST_12_OGT_LOW_SENSE_RESET = 0x0;
        // Definitions for System_System::IC_TIMER_STATUS_12
        constexpr  XDB::REG_ADDR_TYPE IC_TIMER_STATUS_12 = 0x1e020c;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_STATUS_12_IC_TIMER_STATUS = 0x7f;
        constexpr   int IC_TIMER_STATUS_12_IC_TIMER_STATUS_OFFSET = 0;
        constexpr   int IC_TIMER_STATUS_12_IC_TIMER_STATUS_RESET = 0x0;
        // Definitions for System_System::IC_TIMER_RESET_12
        constexpr  XDB::REG_ADDR_TYPE IC_TIMER_RESET_12 = 0x1e0210;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_12_SOFT_STOP_SGT = 0x1;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_SGT_OFFSET = 0;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_SGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_12_SOFT_STOP_CGT = 0x2;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_CGT_OFFSET = 1;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_CGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_12_SOFT_STOP_MGT = 0x4;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_MGT_OFFSET = 2;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_MGT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_12_SOFT_STOP_OGTL = 0x8;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_OGTL_OFFSET = 3;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_OGTL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_12_SOFT_STOP_OGTH = 0x10;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_OGTH_OFFSET = 4;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_OGTH_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_12_SOFT_STOP_GTRIG = 0x20;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_GTRIG_OFFSET = 5;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_GTRIG_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_12_NONAME = 0x40;
        constexpr   int IC_TIMER_RESET_12_NONAME_OFFSET = 6;
        constexpr   int IC_TIMER_RESET_12_NONAME_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_12_SOFT_STOP_EXTERNAL = 0x80;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_EXTERNAL_OFFSET = 7;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_EXTERNAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_TIMER_RESET_12_SOFT_STOP_TMU = 0x100;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_TMU_OFFSET = 8;
        constexpr   int IC_TIMER_RESET_12_SOFT_STOP_TMU_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_DATA_LOW_12
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_LOW_12 = 0x1e0300;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_LOW_12_IC_MEAS_DATA_LOW = 0xffff;
        constexpr   int IC_MEAS_DATA_LOW_12_IC_MEAS_DATA_LOW_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_LOW_12_IC_MEAS_DATA_LOW_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_DATA_HIGH_12
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_DATA_HIGH_12 = 0x1e0304;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_DATA_HIGH_12_IC_MEAS_DATA_HIGH = 0xffff;
        constexpr   int IC_MEAS_DATA_HIGH_12_IC_MEAS_DATA_HIGH_OFFSET = 0;
        constexpr   int IC_MEAS_DATA_HIGH_12_IC_MEAS_DATA_HIGH_RESET = 0x0;
        // Definitions for System_System::IC_ADC_IN_SELECT_12
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_IN_SELECT_12 = 0x1e0308;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_IN_SELECT_12_ADC_IN_SEL0 = 0x1;
        constexpr   int IC_ADC_IN_SELECT_12_ADC_IN_SEL0_OFFSET = 0;
        constexpr   int IC_ADC_IN_SELECT_12_ADC_IN_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_IN_SELECT_12_ADC_IN_SEL1 = 0x2;
        constexpr   int IC_ADC_IN_SELECT_12_ADC_IN_SEL1_OFFSET = 1;
        constexpr   int IC_ADC_IN_SELECT_12_ADC_IN_SEL1_RESET = 0x0;
        // Definitions for System_System::IC_FILTER_SEL_12
        constexpr  XDB::REG_ADDR_TYPE IC_FILTER_SEL_12 = 0x1e030c;
        constexpr   XDB::REG_MASK_TYPE IC_FILTER_SEL_12_FILTER_SEL0 = 0x1;
        constexpr   int IC_FILTER_SEL_12_FILTER_SEL0_OFFSET = 0;
        constexpr   int IC_FILTER_SEL_12_FILTER_SEL0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_FILTER_SEL_12_FILTER_SEL1 = 0x2;
        constexpr   int IC_FILTER_SEL_12_FILTER_SEL1_OFFSET = 1;
        constexpr   int IC_FILTER_SEL_12_FILTER_SEL1_RESET = 0x0;
        // Definitions for System_System::IC_NUM_SAMPLES_12
        constexpr  XDB::REG_ADDR_TYPE IC_NUM_SAMPLES_12 = 0x1e0310;
        constexpr   XDB::REG_MASK_TYPE IC_NUM_SAMPLES_12_IC_NUM_SAMPLES = 0xffff;
        constexpr   int IC_NUM_SAMPLES_12_IC_NUM_SAMPLES_OFFSET = 0;
        constexpr   int IC_NUM_SAMPLES_12_IC_NUM_SAMPLES_RESET = 0x0;
        // Definitions for System_System::IC_DIGITIZER_MODE_12
        constexpr  XDB::REG_ADDR_TYPE IC_DIGITIZER_MODE_12 = 0x1e0314;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_12_BUSY = 0x1;
        constexpr   int IC_DIGITIZER_MODE_12_BUSY_OFFSET = 0;
        constexpr   int IC_DIGITIZER_MODE_12_BUSY_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_12_UNDERFLOW = 0x2;
        constexpr   int IC_DIGITIZER_MODE_12_UNDERFLOW_OFFSET = 1;
        constexpr   int IC_DIGITIZER_MODE_12_UNDERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_12_OVERFLOW = 0x4;
        constexpr   int IC_DIGITIZER_MODE_12_OVERFLOW_OFFSET = 2;
        constexpr   int IC_DIGITIZER_MODE_12_OVERFLOW_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_12_ADDR_RST_MODE = 0x8;
        constexpr   int IC_DIGITIZER_MODE_12_ADDR_RST_MODE_OFFSET = 3;
        constexpr   int IC_DIGITIZER_MODE_12_ADDR_RST_MODE_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIGITIZER_MODE_12_TRIGGER_LATCH = 0x10;
        constexpr   int IC_DIGITIZER_MODE_12_TRIGGER_LATCH_OFFSET = 4;
        constexpr   int IC_DIGITIZER_MODE_12_TRIGGER_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_FREQ_LOW_12
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_FREQ_LOW_12 = 0x1e0318;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_FREQ_LOW_12_IC_SAMPLE_FREQ_LOW = 0xffff;
        constexpr   int IC_SAMPLE_FREQ_LOW_12_IC_SAMPLE_FREQ_LOW_OFFSET = 0;
        constexpr   int IC_SAMPLE_FREQ_LOW_12_IC_SAMPLE_FREQ_LOW_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_FREQ_HIGH_12
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_FREQ_HIGH_12 = 0x1e031c;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_FREQ_HIGH_12_IC_SAMPLE_FREQ_HIGH = 0x7f;
        constexpr   int IC_SAMPLE_FREQ_HIGH_12_IC_SAMPLE_FREQ_HIGH_OFFSET = 0;
        constexpr   int IC_SAMPLE_FREQ_HIGH_12_IC_SAMPLE_FREQ_HIGH_RESET = 0x0;
        // Definitions for System_System::IC_SAMPLE_COUNT_12
        constexpr  XDB::REG_ADDR_TYPE IC_SAMPLE_COUNT_12 = 0x1e0320;
        constexpr   XDB::REG_MASK_TYPE IC_SAMPLE_COUNT_12_IC_SAMPLE_COUNT = 0xffff;
        constexpr   int IC_SAMPLE_COUNT_12_IC_SAMPLE_COUNT_OFFSET = 0;
        constexpr   int IC_SAMPLE_COUNT_12_IC_SAMPLE_COUNT_RESET = 0x0;
        // Definitions for System_System::IC_RESET_RAM_ADDR_12
        constexpr  XDB::REG_ADDR_TYPE IC_RESET_RAM_ADDR_12 = 0x1e0324;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_12_RESET_SMPLRAM_ADDR = 0x1;
        constexpr   int IC_RESET_RAM_ADDR_12_RESET_SMPLRAM_ADDR_OFFSET = 0;
        constexpr   int IC_RESET_RAM_ADDR_12_RESET_SMPLRAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_12_RESET_MEASRAM_ADDR = 0x2;
        constexpr   int IC_RESET_RAM_ADDR_12_RESET_MEASRAM_ADDR_OFFSET = 1;
        constexpr   int IC_RESET_RAM_ADDR_12_RESET_MEASRAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_RESET_RAM_ADDR_12_RESET_TRIGGER_LATCH = 0x4;
        constexpr   int IC_RESET_RAM_ADDR_12_RESET_TRIGGER_LATCH_OFFSET = 2;
        constexpr   int IC_RESET_RAM_ADDR_12_RESET_TRIGGER_LATCH_RESET = 0x0;
        // Definitions for System_System::IC_MEAS_RAM_ADDR_12
        constexpr  XDB::REG_ADDR_TYPE IC_MEAS_RAM_ADDR_12 = 0x1e0328;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_RAM_ADDR_12_MEAS_RAM_ADDR = 0x1fff;
        constexpr   int IC_MEAS_RAM_ADDR_12_MEAS_RAM_ADDR_OFFSET = 0;
        constexpr   int IC_MEAS_RAM_ADDR_12_MEAS_RAM_ADDR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_MEAS_RAM_ADDR_12_MEAS_RAM_ADDR_VALID = 0x2000;
        constexpr   int IC_MEAS_RAM_ADDR_12_MEAS_RAM_ADDR_VALID_OFFSET = 13;
        constexpr   int IC_MEAS_RAM_ADDR_12_MEAS_RAM_ADDR_VALID_RESET = 0x0;
        // Definitions for System_System::IC_DIG_RAM_POS_12
        constexpr  XDB::REG_ADDR_TYPE IC_DIG_RAM_POS_12 = 0x1e032c;
        constexpr   XDB::REG_MASK_TYPE IC_DIG_RAM_POS_12_IC_DIG_RAM_POS = 0x3fff;
        constexpr   int IC_DIG_RAM_POS_12_IC_DIG_RAM_POS_OFFSET = 0;
        constexpr   int IC_DIG_RAM_POS_12_IC_DIG_RAM_POS_RESET = 0x0;
        // Definitions for System_System::IC_ADC_VALUE_12
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_VALUE_12 = 0x1e0330;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_VALUE_12_IC_ADC_VALUE = 0xffff;
        constexpr   int IC_ADC_VALUE_12_IC_ADC_VALUE_OFFSET = 0;
        constexpr   int IC_ADC_VALUE_12_IC_ADC_VALUE_RESET = 0x0;
        // Definitions for System_System::IC_ADC_TESTREG2_12
        constexpr  XDB::REG_ADDR_TYPE IC_ADC_TESTREG2_12 = 0x1e0334;
        constexpr   XDB::REG_MASK_TYPE IC_ADC_TESTREG2_12_IC_ADC_TESTREG2 = 0xffff;
        constexpr   int IC_ADC_TESTREG2_12_IC_ADC_TESTREG2_OFFSET = 0;
        constexpr   int IC_ADC_TESTREG2_12_IC_ADC_TESTREG2_RESET = 0x0;
        // Definitions for System_System::IC_DA_TEST_REG_12
        constexpr  XDB::REG_ADDR_TYPE IC_DA_TEST_REG_12 = 0x1e0338;
        constexpr   XDB::REG_MASK_TYPE IC_DA_TEST_REG_12_IC_DA_TEST_REG = 0xff;
        constexpr   int IC_DA_TEST_REG_12_IC_DA_TEST_REG_OFFSET = 0;
        constexpr   int IC_DA_TEST_REG_12_IC_DA_TEST_REG_RESET = 0x0;
        // Definitions for System_System::IC_DIFF_AMP_RANGE_12
        constexpr  XDB::REG_ADDR_TYPE IC_DIFF_AMP_RANGE_12 = 0x1e0340;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_12_RANGE0 = 0x1;
        constexpr   int IC_DIFF_AMP_RANGE_12_RANGE0_OFFSET = 0;
        constexpr   int IC_DIFF_AMP_RANGE_12_RANGE0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_12_RANGE1 = 0x2;
        constexpr   int IC_DIFF_AMP_RANGE_12_RANGE1_OFFSET = 1;
        constexpr   int IC_DIFF_AMP_RANGE_12_RANGE1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_12_EXT_SEL = 0x1f;
        constexpr   int IC_DIFF_AMP_RANGE_12_EXT_SEL_OFFSET = 0;
        constexpr   int IC_DIFF_AMP_RANGE_12_EXT_SEL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE IC_DIFF_AMP_RANGE_12_EXT_INVERT = 0x20;
        constexpr   int IC_DIFF_AMP_RANGE_12_EXT_INVERT_OFFSET = 5;
        constexpr   int IC_DIFF_AMP_RANGE_12_EXT_INVERT_RESET = 0x0;
        // End Module System
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("VIS16_IC");
            // Module Cal
            myRegs.add(new XDB::RegisterInfo("IC_CAL_CURRENT_CMRR", IC_CAL_CURRENT_CMRR, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("IC_CAL_DIFFAMP_CMRR", IC_CAL_DIFFAMP_CMRR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CAL_GAIN_OFFSET", IC_CAL_GAIN_OFFSET, 0, 0x7ff));
            myRegs.add(new XDB::RegisterInfo("IC_CAL_VOLTAGE_CMRR", IC_CAL_VOLTAGE_CMRR, 0, 0xff));
            // Module Comparator
            myRegs.add(new XDB::RegisterInfo("IC_COMP_I1_DAC", IC_COMP_I1_DAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_COMP_I2_DAC", IC_COMP_I2_DAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_COMP_V1_DAC", IC_COMP_V1_DAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_COMP_V2_DAC", IC_COMP_V2_DAC, 0, 0xffff));
            // Module Gate
            myRegs.add(new XDB::RegisterInfo("IC_CGT_EXT_SELECT", IC_CGT_EXT_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CGT_POLARITY", IC_CGT_POLARITY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CGT_SELECT", IC_CGT_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CGT_TIMER", IC_CGT_TIMER, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CGT_TIMER_DELAY_HIGH", IC_CGT_TIMER_DELAY_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CGT_TIMER_DELAY_LOW", IC_CGT_TIMER_DELAY_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CGT_TIMER_PULSE_HIGH", IC_CGT_TIMER_PULSE_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CGT_TIMER_PULSE_LOW", IC_CGT_TIMER_PULSE_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_ERS_ARM_TIMER", IC_ERS_ARM_TIMER, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GCLK_EXT_SELECT", IC_GCLK_EXT_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GCLK_POLARITY", IC_GCLK_POLARITY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GCLK_SELECT", IC_GCLK_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GCLK_TIMER", IC_GCLK_TIMER, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GCLK_TIMER_DELAY_HIGH", IC_GCLK_TIMER_DELAY_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GCLK_TIMER_DELAY_LOW", IC_GCLK_TIMER_DELAY_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GCLK_TIMER_PULSE_HIGH", IC_GCLK_TIMER_PULSE_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GCLK_TIMER_PULSE_LOW", IC_GCLK_TIMER_PULSE_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_EXT_SELECT", IC_GEN_EXT_SELECT, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_POLARITY", IC_GEN_POLARITY, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_SELECT", IC_GEN_SELECT, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_TIMER", IC_GEN_TIMER, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_TIMER_DELAY_HIGH", IC_GEN_TIMER_DELAY_HIGH, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_TIMER_DELAY_LOW", IC_GEN_TIMER_DELAY_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_TIMER_PULSE_HIGH", IC_GEN_TIMER_PULSE_HIGH, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_TIMER_PULSE_LOW", IC_GEN_TIMER_PULSE_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_POLARITY", IC_MEAS_POLARITY, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_SELECT", IC_MEAS_SELECT, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_TIMER", IC_MEAS_TIMER, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_TIMER_DELAY_HIGH", IC_MEAS_TIMER_DELAY_HIGH, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_TIMER_DELAY_LOW", IC_MEAS_TIMER_DELAY_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_TIMER_PULSE_HIGH", IC_MEAS_TIMER_PULSE_HIGH, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_TIMER_PULSE_LOW", IC_MEAS_TIMER_PULSE_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_MGT_EXT_SELECT", IC_MGT_EXT_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_MGT_POLARITY", IC_MGT_POLARITY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_MGT_SELECT", IC_MGT_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_MGT_TIMER", IC_MGT_TIMER, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_MGT_TIMER_DELAY_HIGH", IC_MGT_TIMER_DELAY_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_MGT_TIMER_DELAY_LOW", IC_MGT_TIMER_DELAY_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_MGT_TIMER_PULSE_HIGH", IC_MGT_TIMER_PULSE_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_MGT_TIMER_PULSE_LOW", IC_MGT_TIMER_PULSE_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTH_EXT_SELECT", IC_OGTH_EXT_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTH_POLARITY", IC_OGTH_POLARITY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTH_SELECT", IC_OGTH_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTH_TIMER", IC_OGTH_TIMER, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTH_TIMER_DELAY_HIGH", IC_OGTH_TIMER_DELAY_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTH_TIMER_DELAY_LOW", IC_OGTH_TIMER_DELAY_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTH_TIMER_PULSE_HIGH", IC_OGTH_TIMER_PULSE_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTH_TIMER_PULSE_LOW", IC_OGTH_TIMER_PULSE_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTL_EXT_SELECT", IC_OGTL_EXT_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTL_POLARITY", IC_OGTL_POLARITY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTL_SELECT", IC_OGTL_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTL_TIMER", IC_OGTL_TIMER, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTL_TIMER_DELAY_HIGH", IC_OGTL_TIMER_DELAY_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTL_TIMER_PULSE_HIGH", IC_OGTL_TIMER_PULSE_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTL_TIMER_PULSE_LOW", IC_OGTL_TIMER_PULSE_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGTL_TIMER__DELAY_LOW", IC_OGTL_TIMER__DELAY_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_SGT_EXT_SELECT", IC_SGT_EXT_SELECT, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_SGT_POLARITY", IC_SGT_POLARITY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_SGT_SELECT", IC_SGT_SELECT, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("IC_SGT_TIMER", IC_SGT_TIMER, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_SGT_TIMER_DELAY_HIGH", IC_SGT_TIMER_DELAY_HIGH, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_SGT_TIMER_DELAY_LOW", IC_SGT_TIMER_DELAY_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_SGT_TIMER_PULSE_HIGH", IC_SGT_TIMER_PULSE_HIGH, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_SGT_TIMER_PULSE_LOW", IC_SGT_TIMER_PULSE_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_EXT_SELECT", IC_TMU_EXT_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_POLARITY", IC_TMU_POLARITY, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_SELECT", IC_TMU_SELECT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_TIMER", IC_TMU_TIMER, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_TIMER_DELAY_HIGH", IC_TMU_TIMER_DELAY_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_TIMER_DELAY_LOW", IC_TMU_TIMER_DELAY_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_TIMER_PULSE_HIGH", IC_TMU_TIMER_PULSE_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_TIMER_PULSE_LOW", IC_TMU_TIMER_PULSE_LOW, 0, 0xffff));
            // Module Generator
            myRegs.add(new XDB::RegisterInfo("IC_GEN_AMPLITUDE", IC_GEN_AMPLITUDE, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_FREQ_HIGH", IC_GEN_FREQ_HIGH, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_FREQ_LOW", IC_GEN_FREQ_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_INCREMENT", IC_GEN_INCREMENT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_INITIAL_POS", IC_GEN_INITIAL_POS, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_LOOPCNT_HIGH", IC_GEN_LOOPCNT_HIGH, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_LOOPCNT_LOW", IC_GEN_LOOPCNT_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_MODE", IC_GEN_MODE, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_START_VALUE", IC_GEN_START_VALUE, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_GEN_STOP_VALUE", IC_GEN_STOP_VALUE, 0, 0xffff));
            // Module Memory
            myRegs.add(new XDB::RegisterInfo("IC_RAM_ADDR", IC_RAM_ADDR, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DATA", IC_RAM_DATA, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DATA_HIGH", IC_RAM_DATA_HIGH, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DISTRIBUTION", IC_RAM_DISTRIBUTION, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_GEN_ADDR_OFS", IC_RAM_GEN_ADDR_OFS, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_TMU_ADDR_OFS", IC_RAM_TMU_ADDR_OFS, 0, 0x1fff));
            // Module Mux
            myRegs.add(new XDB::RegisterInfo("IC_FS_LINK_RLYS", IC_FS_LINK_RLYS, 0, 0x1));
            // Module System
            myRegs.add(new XDB::RegisterInfo("IC_ADC_IN_SELECT", IC_ADC_IN_SELECT, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_TESTREG2", IC_ADC_TESTREG2, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_VALUE", IC_ADC_VALUE, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CAL_HI_GUARD", IC_CAL_HI_GUARD, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_NEG_DAC", IC_CLAMP_NEG_DAC, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_NEG_TARGET", IC_CLAMP_NEG_TARGET, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_POS_DAC", IC_CLAMP_POS_DAC, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_CLAMP_POS_DAC_IC_CLAMP_POS_DAC), static_cast<unsigned int>(IC_CLAMP_POS_DAC_IC_CLAMP_POS_DAC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_POS_TARGET", IC_CLAMP_POS_TARGET, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CLEAR_ALARMS", IC_CLEAR_ALARMS, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_CLEAR_ALARMS_CLEAR), static_cast<unsigned int>(IC_CLEAR_ALARMS_CLEAR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_CL_OUT", IC_CL_OUT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CL_OUT_OF_RANGE", IC_CL_OUT_OF_RANGE, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_COMP_READ", IC_COMP_READ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DA_TEST_REG", IC_DA_TEST_REG, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DIFF_AMP_RANGE", IC_DIFF_AMP_RANGE, 0, 0x42));
            myRegs.add(new XDB::RegisterInfo("IC_DIGITIZER_MODE", IC_DIGITIZER_MODE, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_DIG_RAM_POS", IC_DIG_RAM_POS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_FILTER_SEL", IC_FILTER_SEL, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_FORCE_ALARMS", IC_FORCE_ALARMS, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_CLP), static_cast<unsigned int>(IC_FORCE_ALARMS_CLP),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_CLN), static_cast<unsigned int>(IC_FORCE_ALARMS_CLN),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_SNRD), static_cast<unsigned int>(IC_FORCE_ALARMS_SNRD),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_TOV_AMP), static_cast<unsigned int>(IC_FORCE_ALARMS_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_ADC_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_ADC_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_SV_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_SV_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_CP_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_CP_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_CN_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_CN_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_SECURITY_ALARM), static_cast<unsigned int>(IC_FORCE_ALARMS_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_FORCE_SECURITY_ALARM", IC_FORCE_SECURITY_ALARM, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_FORCE_SECURITY_ALARM_IC_FORCE_SECURITY_ALARM), static_cast<unsigned int>(IC_FORCE_SECURITY_ALARM_IC_FORCE_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_FS_CLAMP_REG", IC_FS_CLAMP_REG, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_HI_LO_S_SHORT", IC_HI_LO_S_SHORT, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_HOLD_REGISTER", IC_HOLD_REGISTER, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_I_RANGE", IC_I_RANGE, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_LATCH", IC_KELVIN_LATCH, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_READ", IC_KELVIN_READ, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_RLYS", IC_KELVIN_RLYS, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_HIGH", IC_MEAS_DATA_HIGH, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_LOW", IC_MEAS_DATA_LOW, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_RAM_ADDR", IC_MEAS_RAM_ADDR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MODULATION_MODE", IC_MODULATION_MODE, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_MODULATION_MODE_V_MODE), static_cast<unsigned int>(IC_MODULATION_MODE_V_MODE),
                           "W", static_cast<unsigned int>(IC_MODULATION_MODE_I_MODE), static_cast<unsigned int>(IC_MODULATION_MODE_I_MODE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_NUM_SAMPLES", IC_NUM_SAMPLES, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGT_SELFTEST", IC_OGT_SELFTEST, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_BUILD", IC_PLD_BUILD, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_VER", IC_PLD_VER, 0, 0x10006));
            myRegs.add(new XDB::RegisterInfo("IC_POWER_SUPPLY", IC_POWER_SUPPLY, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_READ_ALARM", IC_READ_ALARM, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_READ_STORED_ALARM", IC_READ_STORED_ALARM, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_REG_SR", IC_REG_SR, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_REG_ST", IC_REG_ST, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_REG_TEST", IC_REG_TEST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RESET_RAM_ADDR", IC_RESET_RAM_ADDR, 0, 0x7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_RESET_SMPLRAM_ADDR), static_cast<unsigned int>(IC_RESET_RAM_ADDR_RESET_SMPLRAM_ADDR),
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_RESET_MEASRAM_ADDR), static_cast<unsigned int>(IC_RESET_RAM_ADDR_RESET_MEASRAM_ADDR),
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_RESET_TRIGGER_LATCH), static_cast<unsigned int>(IC_RESET_RAM_ADDR_RESET_TRIGGER_LATCH), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_COUNT", IC_SAMPLE_COUNT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_FREQ_HIGH", IC_SAMPLE_FREQ_HIGH, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_FREQ_LOW", IC_SAMPLE_FREQ_LOW, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_RX_CNT_HI", IC_SERBUS_RX_CNT_HI, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_RX_CNT_LO", IC_SERBUS_RX_CNT_LO, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_TX_CNT_HI", IC_SERBUS_TX_CNT_HI, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_TX_CNT_LO", IC_SERBUS_TX_CNT_LO, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SOFT_STOP", IC_SOFT_STOP, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_SGT), static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_SGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_CGT), static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_CGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_MGT), static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_MGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_OGTL), static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_OGTL),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_OGTH), static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_OGTH),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_GTRIG), static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_GTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_RES), static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_RES),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_EXTERNAL), static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_TMU), static_cast<unsigned int>(IC_SOFT_STOP_SOFT_STOP_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOFT_TRIGGER", IC_SOFT_TRIGGER, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_SGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_SGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_CGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_CGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_MGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_MGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTL), static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTL),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTH), static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_OGTH),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_GTRIG), static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_GTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_DTRIG), static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_DTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_EXTERNAL), static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_TMU), static_cast<unsigned int>(IC_SOFT_TRIGGER_SOFT_TRIGGER_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOURCE_VALUE_DAC", IC_SOURCE_VALUE_DAC, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOURCE_VALUE_DAC_IC_SOURCE_VALUE_DAC), static_cast<unsigned int>(IC_SOURCE_VALUE_DAC_IC_SOURCE_VALUE_DAC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOURCE_VALUE_TARGET", IC_SOURCE_VALUE_TARGET, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_STORE_ALARM_ENABLE", IC_STORE_ALARM_ENABLE, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_ALARM_ENABLE", IC_SUM_ALARM_ENABLE, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CLP), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CLP),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CLN), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CLN),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_SNRD), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_SNRD),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_TOV_AMP), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_ADC_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_ADC_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_SV_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_SV_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CP_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CP_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CN_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CN_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_SECURITY_ALARM), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_STORE_ENABLE", IC_SUM_STORE_ENABLE, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CLP), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CLP),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CLN), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CLN),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_SNRD), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_SNRD),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_TOV_AMP), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_ADC_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_ADC_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_SV_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_SV_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CP_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CP_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CN_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CN_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_SECURITY_ALARM), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SV_OUT", IC_SV_OUT, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SV_OUT_OF_RANGE", IC_SV_OUT_OF_RANGE, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_TIMER_RESET", IC_TIMER_RESET, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_SGT), static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_SGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_CGT), static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_CGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_MGT), static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_MGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_OGTL), static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_OGTL),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_OGTH), static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_OGTH),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_GTRIG), static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_GTRIG),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_NONAME), static_cast<unsigned int>(IC_TIMER_RESET_NONAME),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_EXTERNAL), static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_TMU), static_cast<unsigned int>(IC_TIMER_RESET_SOFT_STOP_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_TIMER_STATUS", IC_TIMER_STATUS, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_V_RANGE", IC_V_RANGE, 0, 0xf));
            // Module Tmu
            myRegs.add(new XDB::RegisterInfo("IC_TMU_DATA_HIGH", IC_TMU_DATA_HIGH, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_DATA_LOW", IC_TMU_DATA_LOW, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_MODE", IC_TMU_MODE, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_START_STOP_SEL", IC_TMU_START_STOP_SEL, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_TMU_STOP_CNT", IC_TMU_STOP_CNT, 0, 0xffff));
            // Module Trigger
            myRegs.add(new XDB::RegisterInfo("IC_TRIGGER_DIR_RD", IC_TRIGGER_DIR_RD, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_TRIGGER_MUX", IC_TRIGGER_MUX, 0, 0xf));
            // Module Memory_4
            myRegs.add(new XDB::RegisterInfo("IC_RAM_ADDR_4", IC_RAM_ADDR_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DATA_4", IC_RAM_DATA_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DATA_HIGH_4", IC_RAM_DATA_HIGH_4, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DISTRIBUTION_4", IC_RAM_DISTRIBUTION_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_GEN_ADDR_OFS_4", IC_RAM_GEN_ADDR_OFS_4, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_TMU_ADDR_OFS_4", IC_RAM_TMU_ADDR_OFS_4, 0, 0x1fff));
            // Module Memory_8
            myRegs.add(new XDB::RegisterInfo("IC_RAM_ADDR_8", IC_RAM_ADDR_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DATA_8", IC_RAM_DATA_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DATA_HIGH_8", IC_RAM_DATA_HIGH_8, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DISTRIBUTION_8", IC_RAM_DISTRIBUTION_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_GEN_ADDR_OFS_8", IC_RAM_GEN_ADDR_OFS_8, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_TMU_ADDR_OFS_8", IC_RAM_TMU_ADDR_OFS_8, 0, 0x1fff));
            // Module Memory_12
            myRegs.add(new XDB::RegisterInfo("IC_RAM_ADDR_12", IC_RAM_ADDR_12, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DATA_12", IC_RAM_DATA_12, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DATA_HIGH_12", IC_RAM_DATA_HIGH_12, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_DISTRIBUTION_12", IC_RAM_DISTRIBUTION_12, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_GEN_ADDR_OFS_12", IC_RAM_GEN_ADDR_OFS_12, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_RAM_TMU_ADDR_OFS_12", IC_RAM_TMU_ADDR_OFS_12, 0, 0x1fff));
            // Module System_4
            myRegs.add(new XDB::RegisterInfo("IC_ADC_IN_SELECT_4", IC_ADC_IN_SELECT_4, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_TESTREG2_4", IC_ADC_TESTREG2_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_VALUE_4", IC_ADC_VALUE_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CAL_HI_GUARD_4", IC_CAL_HI_GUARD_4, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_NEG_DAC_4", IC_CLAMP_NEG_DAC_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_NEG_TARGET_4", IC_CLAMP_NEG_TARGET_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_POS_DAC_4", IC_CLAMP_POS_DAC_4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_CLAMP_POS_DAC_4_IC_CLAMP_POS_DAC), static_cast<unsigned int>(IC_CLAMP_POS_DAC_4_IC_CLAMP_POS_DAC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_POS_TARGET_4", IC_CLAMP_POS_TARGET_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CLEAR_ALARMS_4", IC_CLEAR_ALARMS_4, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_CLEAR_ALARMS_4_CLEAR), static_cast<unsigned int>(IC_CLEAR_ALARMS_4_CLEAR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_CL_OUT_4", IC_CL_OUT_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CL_OUT_OF_RANGE_4", IC_CL_OUT_OF_RANGE_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_COMP_READ_4", IC_COMP_READ_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DA_TEST_REG_4", IC_DA_TEST_REG_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DIFF_AMP_RANGE_4", IC_DIFF_AMP_RANGE_4, 0, 0x42));
            myRegs.add(new XDB::RegisterInfo("IC_DIGITIZER_MODE_4", IC_DIGITIZER_MODE_4, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_DIG_RAM_POS_4", IC_DIG_RAM_POS_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_FILTER_SEL_4", IC_FILTER_SEL_4, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_FORCE_ALARMS_4", IC_FORCE_ALARMS_4, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_CLP), static_cast<unsigned int>(IC_FORCE_ALARMS_4_CLP),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_CLN), static_cast<unsigned int>(IC_FORCE_ALARMS_4_CLN),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_SNRD), static_cast<unsigned int>(IC_FORCE_ALARMS_4_SNRD),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_TOV_AMP), static_cast<unsigned int>(IC_FORCE_ALARMS_4_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_ADC_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_4_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_ADC_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_4_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_SV_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_4_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_SV_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_4_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_CP_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_4_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_CP_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_4_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_CN_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_4_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_CN_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_4_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_4_SECURITY_ALARM), static_cast<unsigned int>(IC_FORCE_ALARMS_4_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_FORCE_SECURITY_ALARM_4", IC_FORCE_SECURITY_ALARM_4, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_FORCE_SECURITY_ALARM_4_IC_FORCE_SECURITY_ALARM), static_cast<unsigned int>(IC_FORCE_SECURITY_ALARM_4_IC_FORCE_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_FS_CLAMP_REG_4", IC_FS_CLAMP_REG_4, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_HI_LO_S_SHORT_4", IC_HI_LO_S_SHORT_4, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_HOLD_REGISTER_4", IC_HOLD_REGISTER_4, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_I_RANGE_4", IC_I_RANGE_4, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_LATCH_4", IC_KELVIN_LATCH_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_READ_4", IC_KELVIN_READ_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_RLYS_4", IC_KELVIN_RLYS_4, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_HIGH_4", IC_MEAS_DATA_HIGH_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_LOW_4", IC_MEAS_DATA_LOW_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_RAM_ADDR_4", IC_MEAS_RAM_ADDR_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MODULATION_MODE_4", IC_MODULATION_MODE_4, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_MODULATION_MODE_4_V_MODE), static_cast<unsigned int>(IC_MODULATION_MODE_4_V_MODE),
                           "W", static_cast<unsigned int>(IC_MODULATION_MODE_4_I_MODE), static_cast<unsigned int>(IC_MODULATION_MODE_4_I_MODE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_NUM_SAMPLES_4", IC_NUM_SAMPLES_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGT_SELFTEST_4", IC_OGT_SELFTEST_4, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_BUILD_4", IC_PLD_BUILD_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_VER_4", IC_PLD_VER_4, 0, 0x10006));
            myRegs.add(new XDB::RegisterInfo("IC_POWER_SUPPLY_4", IC_POWER_SUPPLY_4, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_READ_ALARM_4", IC_READ_ALARM_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_READ_STORED_ALARM_4", IC_READ_STORED_ALARM_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_REG_SR_4", IC_REG_SR_4, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_REG_ST_4", IC_REG_ST_4, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_REG_TEST_4", IC_REG_TEST_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RESET_RAM_ADDR_4", IC_RESET_RAM_ADDR_4, 0, 0x7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_4_RESET_SMPLRAM_ADDR), static_cast<unsigned int>(IC_RESET_RAM_ADDR_4_RESET_SMPLRAM_ADDR),
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_4_RESET_MEASRAM_ADDR), static_cast<unsigned int>(IC_RESET_RAM_ADDR_4_RESET_MEASRAM_ADDR),
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_4_RESET_TRIGGER_LATCH), static_cast<unsigned int>(IC_RESET_RAM_ADDR_4_RESET_TRIGGER_LATCH), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_COUNT_4", IC_SAMPLE_COUNT_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_FREQ_HIGH_4", IC_SAMPLE_FREQ_HIGH_4, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_FREQ_LOW_4", IC_SAMPLE_FREQ_LOW_4, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_RX_CNT_HI_4", IC_SERBUS_RX_CNT_HI_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_RX_CNT_LO_4", IC_SERBUS_RX_CNT_LO_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_TX_CNT_HI_4", IC_SERBUS_TX_CNT_HI_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_TX_CNT_LO_4", IC_SERBUS_TX_CNT_LO_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SOFT_STOP_4", IC_SOFT_STOP_4, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_SGT), static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_SGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_CGT), static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_CGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_MGT), static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_MGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_OGTL), static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_OGTL),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_OGTH), static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_OGTH),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_GTRIG), static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_GTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_RES), static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_RES),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_EXTERNAL), static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_TMU), static_cast<unsigned int>(IC_SOFT_STOP_4_SOFT_STOP_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOFT_TRIGGER_4", IC_SOFT_TRIGGER_4, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_SGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_SGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_CGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_CGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_MGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_MGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTL), static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTL),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTH), static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_OGTH),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_GTRIG), static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_GTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_DTRIG), static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_DTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_EXTERNAL), static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_TMU), static_cast<unsigned int>(IC_SOFT_TRIGGER_4_SOFT_TRIGGER_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOURCE_VALUE_DAC_4", IC_SOURCE_VALUE_DAC_4, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOURCE_VALUE_DAC_4_IC_SOURCE_VALUE_DAC), static_cast<unsigned int>(IC_SOURCE_VALUE_DAC_4_IC_SOURCE_VALUE_DAC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOURCE_VALUE_TARGET_4", IC_SOURCE_VALUE_TARGET_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_STORE_ALARM_ENABLE_4", IC_STORE_ALARM_ENABLE_4, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_ALARM_ENABLE_4", IC_SUM_ALARM_ENABLE_4, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CLP), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CLP),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CLN), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CLN),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_SNRD), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_SNRD),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_TOV_AMP), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_ADC_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_ADC_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_SV_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_SV_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CP_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CP_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CN_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CN_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_SECURITY_ALARM), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_4_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_STORE_ENABLE_4", IC_SUM_STORE_ENABLE_4, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CLP), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CLP),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CLN), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CLN),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_SNRD), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_SNRD),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_TOV_AMP), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_ADC_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_ADC_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_SV_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_SV_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CP_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CP_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CN_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CN_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_SECURITY_ALARM), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_4_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SV_OUT_4", IC_SV_OUT_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SV_OUT_OF_RANGE_4", IC_SV_OUT_OF_RANGE_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_TIMER_RESET_4", IC_TIMER_RESET_4, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_SGT), static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_SGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_CGT), static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_CGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_MGT), static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_MGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_OGTL), static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_OGTL),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_OGTH), static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_OGTH),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_GTRIG), static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_GTRIG),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_4_NONAME), static_cast<unsigned int>(IC_TIMER_RESET_4_NONAME),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_EXTERNAL), static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_TMU), static_cast<unsigned int>(IC_TIMER_RESET_4_SOFT_STOP_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_TIMER_STATUS_4", IC_TIMER_STATUS_4, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_V_RANGE_4", IC_V_RANGE_4, 0, 0xf));
            // Module System_8
            myRegs.add(new XDB::RegisterInfo("IC_ADC_IN_SELECT_8", IC_ADC_IN_SELECT_8, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_TESTREG2_8", IC_ADC_TESTREG2_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_VALUE_8", IC_ADC_VALUE_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CAL_HI_GUARD_8", IC_CAL_HI_GUARD_8, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_NEG_DAC_8", IC_CLAMP_NEG_DAC_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_NEG_TARGET_8", IC_CLAMP_NEG_TARGET_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_POS_DAC_8", IC_CLAMP_POS_DAC_8, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_CLAMP_POS_DAC_8_IC_CLAMP_POS_DAC), static_cast<unsigned int>(IC_CLAMP_POS_DAC_8_IC_CLAMP_POS_DAC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_POS_TARGET_8", IC_CLAMP_POS_TARGET_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CLEAR_ALARMS_8", IC_CLEAR_ALARMS_8, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_CLEAR_ALARMS_8_CLEAR), static_cast<unsigned int>(IC_CLEAR_ALARMS_8_CLEAR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_CL_OUT_8", IC_CL_OUT_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CL_OUT_OF_RANGE_8", IC_CL_OUT_OF_RANGE_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_COMP_READ_8", IC_COMP_READ_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DA_TEST_REG_8", IC_DA_TEST_REG_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DIFF_AMP_RANGE_8", IC_DIFF_AMP_RANGE_8, 0, 0x42));
            myRegs.add(new XDB::RegisterInfo("IC_DIGITIZER_MODE_8", IC_DIGITIZER_MODE_8, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_DIG_RAM_POS_8", IC_DIG_RAM_POS_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_FILTER_SEL_8", IC_FILTER_SEL_8, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_FORCE_ALARMS_8", IC_FORCE_ALARMS_8, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_CLP), static_cast<unsigned int>(IC_FORCE_ALARMS_8_CLP),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_CLN), static_cast<unsigned int>(IC_FORCE_ALARMS_8_CLN),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_SNRD), static_cast<unsigned int>(IC_FORCE_ALARMS_8_SNRD),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_TOV_AMP), static_cast<unsigned int>(IC_FORCE_ALARMS_8_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_ADC_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_8_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_ADC_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_8_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_SV_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_8_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_SV_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_8_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_CP_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_8_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_CP_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_8_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_CN_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_8_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_CN_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_8_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_8_SECURITY_ALARM), static_cast<unsigned int>(IC_FORCE_ALARMS_8_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_FORCE_SECURITY_ALARM_8", IC_FORCE_SECURITY_ALARM_8, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_FORCE_SECURITY_ALARM_8_IC_FORCE_SECURITY_ALARM), static_cast<unsigned int>(IC_FORCE_SECURITY_ALARM_8_IC_FORCE_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_FS_CLAMP_REG_8", IC_FS_CLAMP_REG_8, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_HI_LO_S_SHORT_8", IC_HI_LO_S_SHORT_8, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_HOLD_REGISTER_8", IC_HOLD_REGISTER_8, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_I_RANGE_8", IC_I_RANGE_8, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_LATCH_8", IC_KELVIN_LATCH_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_READ_8", IC_KELVIN_READ_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_RLYS_8", IC_KELVIN_RLYS_8, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_HIGH_8", IC_MEAS_DATA_HIGH_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_LOW_8", IC_MEAS_DATA_LOW_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_RAM_ADDR_8", IC_MEAS_RAM_ADDR_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MODULATION_MODE_8", IC_MODULATION_MODE_8, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_MODULATION_MODE_8_V_MODE), static_cast<unsigned int>(IC_MODULATION_MODE_8_V_MODE),
                           "W", static_cast<unsigned int>(IC_MODULATION_MODE_8_I_MODE), static_cast<unsigned int>(IC_MODULATION_MODE_8_I_MODE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_NUM_SAMPLES_8", IC_NUM_SAMPLES_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGT_SELFTEST_8", IC_OGT_SELFTEST_8, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_BUILD_8", IC_PLD_BUILD_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_VER_8", IC_PLD_VER_8, 0, 0x10006));
            myRegs.add(new XDB::RegisterInfo("IC_POWER_SUPPLY_8", IC_POWER_SUPPLY_8, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_READ_ALARM_8", IC_READ_ALARM_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_READ_STORED_ALARM_8", IC_READ_STORED_ALARM_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_REG_SR_8", IC_REG_SR_8, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_REG_ST_8", IC_REG_ST_8, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_REG_TEST_8", IC_REG_TEST_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RESET_RAM_ADDR_8", IC_RESET_RAM_ADDR_8, 0, 0x7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_8_RESET_SMPLRAM_ADDR), static_cast<unsigned int>(IC_RESET_RAM_ADDR_8_RESET_SMPLRAM_ADDR),
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_8_RESET_MEASRAM_ADDR), static_cast<unsigned int>(IC_RESET_RAM_ADDR_8_RESET_MEASRAM_ADDR),
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_8_RESET_TRIGGER_LATCH), static_cast<unsigned int>(IC_RESET_RAM_ADDR_8_RESET_TRIGGER_LATCH), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_COUNT_8", IC_SAMPLE_COUNT_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_FREQ_HIGH_8", IC_SAMPLE_FREQ_HIGH_8, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_FREQ_LOW_8", IC_SAMPLE_FREQ_LOW_8, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_RX_CNT_HI_8", IC_SERBUS_RX_CNT_HI_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_RX_CNT_LO_8", IC_SERBUS_RX_CNT_LO_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_TX_CNT_HI_8", IC_SERBUS_TX_CNT_HI_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_TX_CNT_LO_8", IC_SERBUS_TX_CNT_LO_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SOFT_STOP_8", IC_SOFT_STOP_8, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_SGT), static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_SGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_CGT), static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_CGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_MGT), static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_MGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_OGTL), static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_OGTL),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_OGTH), static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_OGTH),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_GTRIG), static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_GTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_RES), static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_RES),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_EXTERNAL), static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_TMU), static_cast<unsigned int>(IC_SOFT_STOP_8_SOFT_STOP_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOFT_TRIGGER_8", IC_SOFT_TRIGGER_8, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_SGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_SGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_CGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_CGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_MGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_MGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTL), static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTL),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTH), static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_OGTH),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_GTRIG), static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_GTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_DTRIG), static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_DTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_EXTERNAL), static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_TMU), static_cast<unsigned int>(IC_SOFT_TRIGGER_8_SOFT_TRIGGER_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOURCE_VALUE_DAC_8", IC_SOURCE_VALUE_DAC_8, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOURCE_VALUE_DAC_8_IC_SOURCE_VALUE_DAC), static_cast<unsigned int>(IC_SOURCE_VALUE_DAC_8_IC_SOURCE_VALUE_DAC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOURCE_VALUE_TARGET_8", IC_SOURCE_VALUE_TARGET_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_STORE_ALARM_ENABLE_8", IC_STORE_ALARM_ENABLE_8, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_ALARM_ENABLE_8", IC_SUM_ALARM_ENABLE_8, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CLP), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CLP),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CLN), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CLN),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_SNRD), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_SNRD),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_TOV_AMP), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_ADC_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_ADC_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_SV_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_SV_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CP_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CP_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CN_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CN_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_SECURITY_ALARM), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_8_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_STORE_ENABLE_8", IC_SUM_STORE_ENABLE_8, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CLP), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CLP),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CLN), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CLN),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_SNRD), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_SNRD),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_TOV_AMP), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_ADC_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_ADC_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_SV_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_SV_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CP_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CP_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CN_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CN_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_SECURITY_ALARM), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_8_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SV_OUT_8", IC_SV_OUT_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SV_OUT_OF_RANGE_8", IC_SV_OUT_OF_RANGE_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_TIMER_RESET_8", IC_TIMER_RESET_8, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_SGT), static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_SGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_CGT), static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_CGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_MGT), static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_MGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_OGTL), static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_OGTL),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_OGTH), static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_OGTH),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_GTRIG), static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_GTRIG),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_8_NONAME), static_cast<unsigned int>(IC_TIMER_RESET_8_NONAME),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_EXTERNAL), static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_TMU), static_cast<unsigned int>(IC_TIMER_RESET_8_SOFT_STOP_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_TIMER_STATUS_8", IC_TIMER_STATUS_8, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_V_RANGE_8", IC_V_RANGE_8, 0, 0xf));
            // Module System_12
            myRegs.add(new XDB::RegisterInfo("IC_ADC_IN_SELECT_12", IC_ADC_IN_SELECT_12, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_TESTREG2_12", IC_ADC_TESTREG2_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_ADC_VALUE_12", IC_ADC_VALUE_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CAL_HI_GUARD_12", IC_CAL_HI_GUARD_12, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_NEG_DAC_12", IC_CLAMP_NEG_DAC_12, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_NEG_TARGET_12", IC_CLAMP_NEG_TARGET_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_POS_DAC_12", IC_CLAMP_POS_DAC_12, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_CLAMP_POS_DAC_12_IC_CLAMP_POS_DAC), static_cast<unsigned int>(IC_CLAMP_POS_DAC_12_IC_CLAMP_POS_DAC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_CLAMP_POS_TARGET_12", IC_CLAMP_POS_TARGET_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CLEAR_ALARMS_12", IC_CLEAR_ALARMS_12, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_CLEAR_ALARMS_12_CLEAR), static_cast<unsigned int>(IC_CLEAR_ALARMS_12_CLEAR), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_CL_OUT_12", IC_CL_OUT_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_CL_OUT_OF_RANGE_12", IC_CL_OUT_OF_RANGE_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_COMP_READ_12", IC_COMP_READ_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DA_TEST_REG_12", IC_DA_TEST_REG_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_DIFF_AMP_RANGE_12", IC_DIFF_AMP_RANGE_12, 0, 0x42));
            myRegs.add(new XDB::RegisterInfo("IC_DIGITIZER_MODE_12", IC_DIGITIZER_MODE_12, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_DIG_RAM_POS_12", IC_DIG_RAM_POS_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_FILTER_SEL_12", IC_FILTER_SEL_12, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_FORCE_ALARMS_12", IC_FORCE_ALARMS_12, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_CLP), static_cast<unsigned int>(IC_FORCE_ALARMS_12_CLP),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_CLN), static_cast<unsigned int>(IC_FORCE_ALARMS_12_CLN),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_SNRD), static_cast<unsigned int>(IC_FORCE_ALARMS_12_SNRD),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_TOV_AMP), static_cast<unsigned int>(IC_FORCE_ALARMS_12_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_ADC_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_12_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_ADC_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_12_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_SV_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_12_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_SV_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_12_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_CP_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_12_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_CP_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_12_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_CN_OVERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_12_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_CN_UNDERFLOW), static_cast<unsigned int>(IC_FORCE_ALARMS_12_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_FORCE_ALARMS_12_SECURITY_ALARM), static_cast<unsigned int>(IC_FORCE_ALARMS_12_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_FORCE_SECURITY_ALARM_12", IC_FORCE_SECURITY_ALARM_12, 0, 0x1),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_FORCE_SECURITY_ALARM_12_IC_FORCE_SECURITY_ALARM), static_cast<unsigned int>(IC_FORCE_SECURITY_ALARM_12_IC_FORCE_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_FS_CLAMP_REG_12", IC_FS_CLAMP_REG_12, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_HI_LO_S_SHORT_12", IC_HI_LO_S_SHORT_12, 0, 0xf));
            myRegs.add(new XDB::RegisterInfo("IC_HOLD_REGISTER_12", IC_HOLD_REGISTER_12, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_I_RANGE_12", IC_I_RANGE_12, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_LATCH_12", IC_KELVIN_LATCH_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_READ_12", IC_KELVIN_READ_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_KELVIN_RLYS_12", IC_KELVIN_RLYS_12, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_HIGH_12", IC_MEAS_DATA_HIGH_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_DATA_LOW_12", IC_MEAS_DATA_LOW_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MEAS_RAM_ADDR_12", IC_MEAS_RAM_ADDR_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_MODULATION_MODE_12", IC_MODULATION_MODE_12, 0, 0x3),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_MODULATION_MODE_12_V_MODE), static_cast<unsigned int>(IC_MODULATION_MODE_12_V_MODE),
                           "W", static_cast<unsigned int>(IC_MODULATION_MODE_12_I_MODE), static_cast<unsigned int>(IC_MODULATION_MODE_12_I_MODE), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_NUM_SAMPLES_12", IC_NUM_SAMPLES_12, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_OGT_SELFTEST_12", IC_OGT_SELFTEST_12, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_BUILD_12", IC_PLD_BUILD_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_PLD_VER_12", IC_PLD_VER_12, 0, 0x10006));
            myRegs.add(new XDB::RegisterInfo("IC_POWER_SUPPLY_12", IC_POWER_SUPPLY_12, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_READ_ALARM_12", IC_READ_ALARM_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_READ_STORED_ALARM_12", IC_READ_STORED_ALARM_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_REG_SR_12", IC_REG_SR_12, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("IC_REG_ST_12", IC_REG_ST_12, 0, 0x3));
            myRegs.add(new XDB::RegisterInfo("IC_REG_TEST_12", IC_REG_TEST_12, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_RESET_RAM_ADDR_12", IC_RESET_RAM_ADDR_12, 0, 0x7),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_12_RESET_SMPLRAM_ADDR), static_cast<unsigned int>(IC_RESET_RAM_ADDR_12_RESET_SMPLRAM_ADDR),
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_12_RESET_MEASRAM_ADDR), static_cast<unsigned int>(IC_RESET_RAM_ADDR_12_RESET_MEASRAM_ADDR),
                           "W", static_cast<unsigned int>(IC_RESET_RAM_ADDR_12_RESET_TRIGGER_LATCH), static_cast<unsigned int>(IC_RESET_RAM_ADDR_12_RESET_TRIGGER_LATCH), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_COUNT_12", IC_SAMPLE_COUNT_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_FREQ_HIGH_12", IC_SAMPLE_FREQ_HIGH_12, 0, 0x7f));
            myRegs.add(new XDB::RegisterInfo("IC_SAMPLE_FREQ_LOW_12", IC_SAMPLE_FREQ_LOW_12, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_RX_CNT_HI_12", IC_SERBUS_RX_CNT_HI_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_RX_CNT_LO_12", IC_SERBUS_RX_CNT_LO_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_TX_CNT_HI_12", IC_SERBUS_TX_CNT_HI_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SERBUS_TX_CNT_LO_12", IC_SERBUS_TX_CNT_LO_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SOFT_STOP_12", IC_SOFT_STOP_12, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_SGT), static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_SGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_CGT), static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_CGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_MGT), static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_MGT),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_OGTL), static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_OGTL),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_OGTH), static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_OGTH),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_GTRIG), static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_GTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_RES), static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_RES),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_EXTERNAL), static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_TMU), static_cast<unsigned int>(IC_SOFT_STOP_12_SOFT_STOP_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOFT_TRIGGER_12", IC_SOFT_TRIGGER_12, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_SGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_SGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_CGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_CGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_MGT), static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_MGT),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTL), static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTL),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTH), static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_OGTH),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_GTRIG), static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_GTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_DTRIG), static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_DTRIG),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_EXTERNAL), static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_TMU), static_cast<unsigned int>(IC_SOFT_TRIGGER_12_SOFT_TRIGGER_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOURCE_VALUE_DAC_12", IC_SOURCE_VALUE_DAC_12, 0, 0xffff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SOURCE_VALUE_DAC_12_IC_SOURCE_VALUE_DAC), static_cast<unsigned int>(IC_SOURCE_VALUE_DAC_12_IC_SOURCE_VALUE_DAC), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SOURCE_VALUE_TARGET_12", IC_SOURCE_VALUE_TARGET_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_STORE_ALARM_ENABLE_12", IC_STORE_ALARM_ENABLE_12, 0, 0x1fff));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_ALARM_ENABLE_12", IC_SUM_ALARM_ENABLE_12, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CLP), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CLP),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CLN), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CLN),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_SNRD), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_SNRD),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_TOV_AMP), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_ADC_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_ADC_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_SV_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_SV_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CP_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CP_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CN_OVERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CN_UNDERFLOW), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_SECURITY_ALARM), static_cast<unsigned int>(IC_SUM_ALARM_ENABLE_12_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SUM_STORE_ENABLE_12", IC_SUM_STORE_ENABLE_12, 0, 0x1fff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CLP), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CLP),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CLN), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CLN),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_SNRD), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_SNRD),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_TOV_AMP), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_TOV_AMP),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_ADC_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_ADC_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_ADC_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_ADC_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_SV_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_SV_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_SV_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_SV_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CP_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CP_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CP_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CP_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CN_OVERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CN_OVERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CN_UNDERFLOW), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_CN_UNDERFLOW),
                           "W", static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_SECURITY_ALARM), static_cast<unsigned int>(IC_SUM_STORE_ENABLE_12_SECURITY_ALARM), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_SV_OUT_12", IC_SV_OUT_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_SV_OUT_OF_RANGE_12", IC_SV_OUT_OF_RANGE_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_TIMER_RESET_12", IC_TIMER_RESET_12, 0, 0x1ff),
                       new XDB::RWBitControl(
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_SGT), static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_SGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_CGT), static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_CGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_MGT), static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_MGT),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_OGTL), static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_OGTL),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_OGTH), static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_OGTH),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_GTRIG), static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_GTRIG),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_12_NONAME), static_cast<unsigned int>(IC_TIMER_RESET_12_NONAME),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_EXTERNAL), static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_EXTERNAL),
                           "W", static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_TMU), static_cast<unsigned int>(IC_TIMER_RESET_12_SOFT_STOP_TMU), static_cast<const char*>(0)));
            myRegs.add(new XDB::RegisterInfo("IC_TIMER_STATUS_12", IC_TIMER_STATUS_12, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("IC_V_RANGE_12", IC_V_RANGE_12, 0, 0xf));
        }
#endif // INSTALL_REGTABLE
      } // End VIS16_IC
      namespace VIS16_LS { 
     // Begin Module Cal
        // Definitions for Cal_Cal::LS_CAL_RLYS1
        constexpr  XDB::REG_ADDR_TYPE LS_CAL_RLYS1 = 0x178040;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH9 = 0x1;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH9_OFFSET = 0;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH9 = 0x2;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH9_OFFSET = 1;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH9 = 0x4;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH9_OFFSET = 2;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH9_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH10 = 0x8;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH10_OFFSET = 3;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH10 = 0x10;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH10_OFFSET = 4;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH10 = 0x20;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH10_OFFSET = 5;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH10_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH11 = 0x40;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH11_OFFSET = 6;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH11 = 0x80;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH11_OFFSET = 7;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH6 = 0x100;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH6_OFFSET = 8;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH6 = 0x200;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH6_OFFSET = 9;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH7 = 0x400;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH7_OFFSET = 10;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH7 = 0x800;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH7_OFFSET = 11;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH7 = 0x1000;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH7_OFFSET = 12;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH8 = 0x2000;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH8_OFFSET = 13;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_S_CH8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH8 = 0x4000;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH8_OFFSET = 14;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_LO_S_CH8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH8 = 0x8000;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH8_OFFSET = 15;
        constexpr   int LS_CAL_RLYS1_CAL_CH_SEL_HI_F_CH8_RESET = 0x0;
        // Definitions for Cal_Cal::LS_CAL_RLYS2
        constexpr  XDB::REG_ADDR_TYPE LS_CAL_RLYS2 = 0x178044;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH3 = 0x1;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH3_OFFSET = 0;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH4 = 0x2;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH4_OFFSET = 1;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH4 = 0x4;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH4_OFFSET = 2;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH4 = 0x8;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH4_OFFSET = 3;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH4_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH5 = 0x10;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH5_OFFSET = 4;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH5 = 0x20;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH5_OFFSET = 5;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH5 = 0x40;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH5_OFFSET = 6;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH6 = 0x80;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH6_OFFSET = 7;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH6_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH1 = 0x100;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH1_OFFSET = 8;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH1 = 0x200;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH1_OFFSET = 9;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH1 = 0x400;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH1_OFFSET = 10;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH2 = 0x800;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH2_OFFSET = 11;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH2 = 0x1000;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH2_OFFSET = 12;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH2 = 0x2000;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH2_OFFSET = 13;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_F_CH2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH3 = 0x4000;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH3_OFFSET = 14;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_HI_S_CH3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH3 = 0x8000;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH3_OFFSET = 15;
        constexpr   int LS_CAL_RLYS2_CAL_CH_SEL_LO_S_CH3_RESET = 0x0;
        // Definitions for Cal_Cal::LS_CAL_RLYS3
        constexpr  XDB::REG_ADDR_TYPE LS_CAL_RLYS3 = 0x178048;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH12 = 0x1;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH12_OFFSET = 0;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH12 = 0x2;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH12_OFFSET = 1;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH12 = 0x4;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH12_OFFSET = 2;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH12_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH13 = 0x8;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH13_OFFSET = 3;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH13 = 0x10;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH13_OFFSET = 4;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH13 = 0x20;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH13_OFFSET = 5;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH13_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH14 = 0x40;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH14_OFFSET = 6;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH11 = 0x80;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH11_OFFSET = 7;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH14 = 0x100;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH14_OFFSET = 8;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH14_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH15 = 0x200;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH15_OFFSET = 9;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH15 = 0x400;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH15_OFFSET = 10;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH15 = 0x800;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH15_OFFSET = 11;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH16 = 0x1000;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH16_OFFSET = 12;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_F_CH16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH16 = 0x2000;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH16_OFFSET = 13;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH16 = 0x4000;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH16_OFFSET = 14;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_HI_S_CH16_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH14 = 0x8000;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH14_OFFSET = 15;
        constexpr   int LS_CAL_RLYS3_CAL_CH_SEL_LO_S_CH14_RESET = 0x0;
        // Definitions for Cal_Cal::LS_CAL_LOADS
        constexpr  XDB::REG_ADDR_TYPE LS_CAL_LOADS = 0x17804c;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_LOADS_CAL_LOAD_10R = 0x1;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_10R_OFFSET = 0;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_10R_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_LOADS_CAL_LOAD_100R = 0x2;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_100R_OFFSET = 1;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_100R_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_LOADS_CAL_LOAD_10K = 0x4;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_10K_OFFSET = 2;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_10K_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_LOADS_CAL_LOAD_1M = 0x8;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_1M_OFFSET = 3;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_1M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_LOADS_CAL_LOAD_10M = 0x10;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_10M_OFFSET = 4;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_10M_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_LOADS_CAL_LOAD_10R_10K_S = 0x20;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_10R_10K_S_OFFSET = 5;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_10R_10K_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_LOADS_CAL_LOAD_1M_10M_S = 0x40;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_1M_10M_S_OFFSET = 6;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_1M_10M_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_LOADS_CAL_LOAD_10R_10K_F = 0x80;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_10R_10K_F_OFFSET = 7;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_10R_10K_F_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_LOADS_CAL_LOAD_1M_10M_HI_S = 0x100;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_1M_10M_HI_S_OFFSET = 8;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_1M_10M_HI_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_LOADS_CAL_LOAD_1K = 0x200;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_1K_OFFSET = 9;
        constexpr   int LS_CAL_LOADS_CAL_LOAD_1K_RESET = 0x0;
        // Definitions for Cal_Cal::LS_CAL_GND_RLYS
        constexpr  XDB::REG_ADDR_TYPE LS_CAL_GND_RLYS = 0x178050;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_GND_RLYS_CAL_LO_F_AGND = 0x1;
        constexpr   int LS_CAL_GND_RLYS_CAL_LO_F_AGND_OFFSET = 0;
        constexpr   int LS_CAL_GND_RLYS_CAL_LO_F_AGND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_GND_RLYS_CAL_LO_GUARD_AGND = 0x2;
        constexpr   int LS_CAL_GND_RLYS_CAL_LO_GUARD_AGND_OFFSET = 1;
        constexpr   int LS_CAL_GND_RLYS_CAL_LO_GUARD_AGND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_GND_RLYS_SPARE = 0x4;
        constexpr   int LS_CAL_GND_RLYS_SPARE_OFFSET = 2;
        constexpr   int LS_CAL_GND_RLYS_SPARE_RESET = 0x0;
        // Definitions for Cal_Cal::LS_CAL_ST_MUX
        constexpr  XDB::REG_ADDR_TYPE LS_CAL_ST_MUX = 0x178060;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_ST_MUX_CAL_GND_SP_LO_S = 0x1;
        constexpr   int LS_CAL_ST_MUX_CAL_GND_SP_LO_S_OFFSET = 0;
        constexpr   int LS_CAL_ST_MUX_CAL_GND_SP_LO_S_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_CAL_ST_MUX_CAL_STMUX_HI_S = 0x2;
        constexpr   int LS_CAL_ST_MUX_CAL_STMUX_HI_S_OFFSET = 1;
        constexpr   int LS_CAL_ST_MUX_CAL_STMUX_HI_S_RESET = 0x0;
      // End Module Cal
      // Begin Module JTAG
        // Definitions for JTAG_JTAG::LS_JTAG_CSR
        constexpr  XDB::REG_ADDR_TYPE LS_JTAG_CSR = 0x178200;
        constexpr   XDB::REG_MASK_TYPE LS_JTAG_CSR_LS_JTAG_CSR_WAIT = 0x1;
        constexpr   int LS_JTAG_CSR_LS_JTAG_CSR_WAIT_OFFSET = 0;
        constexpr   int LS_JTAG_CSR_LS_JTAG_CSR_WAIT_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_JTAG_CSR_LS_JTAG_CSR_TX = 0x2;
        constexpr   int LS_JTAG_CSR_LS_JTAG_CSR_TX_OFFSET = 1;
        constexpr   int LS_JTAG_CSR_LS_JTAG_CSR_TX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_JTAG_CSR_LS_JTAG_CSR_EOT = 0x4;
        constexpr   int LS_JTAG_CSR_LS_JTAG_CSR_EOT_OFFSET = 2;
        constexpr   int LS_JTAG_CSR_LS_JTAG_CSR_EOT_RESET = 0x0;
        // Definitions for JTAG_JTAG::LS_JTAG_BIT_CNT
        constexpr  XDB::REG_ADDR_TYPE LS_JTAG_BIT_CNT = 0x178204;
        constexpr   XDB::REG_MASK_TYPE LS_JTAG_BIT_CNT_LS_JTAG_BIT_CNT = 0xffff;
        constexpr   int LS_JTAG_BIT_CNT_LS_JTAG_BIT_CNT_OFFSET = 0;
        constexpr   int LS_JTAG_BIT_CNT_LS_JTAG_BIT_CNT_RESET = 0x0;
        // Definitions for JTAG_JTAG::LS_JTAG_TMS
        constexpr  XDB::REG_ADDR_TYPE LS_JTAG_TMS = 0x178208;
        constexpr   XDB::REG_MASK_TYPE LS_JTAG_TMS_LS_JTAG_TMS = 0xffff;
        constexpr   int LS_JTAG_TMS_LS_JTAG_TMS_OFFSET = 0;
        constexpr   int LS_JTAG_TMS_LS_JTAG_TMS_RESET = 0x0;
        // Definitions for JTAG_JTAG::LS_JTAG_TDI
        constexpr  XDB::REG_ADDR_TYPE LS_JTAG_TDI = 0x17820c;
        constexpr   XDB::REG_MASK_TYPE LS_JTAG_TDI_LS_JTAG_TDI = 0xffff;
        constexpr   int LS_JTAG_TDI_LS_JTAG_TDI_OFFSET = 0;
        constexpr   int LS_JTAG_TDI_LS_JTAG_TDI_RESET = 0x0;
        // Definitions for JTAG_JTAG::LS_JTAG_TDO
        constexpr  XDB::REG_ADDR_TYPE LS_JTAG_TDO = 0x178210;
        constexpr   XDB::REG_MASK_TYPE LS_JTAG_TDO_LS_JTAG_TDO = 0xffff;
        constexpr   int LS_JTAG_TDO_LS_JTAG_TDO_OFFSET = 0;
        constexpr   int LS_JTAG_TDO_LS_JTAG_TDO_RESET = 0x0;
        // Definitions for JTAG_JTAG::LS_JTAG_TCK
        constexpr  XDB::REG_ADDR_TYPE LS_JTAG_TCK = 0x178214;
        constexpr   XDB::REG_MASK_TYPE LS_JTAG_TCK_LS_JTAG_TCK = 0xffff;
        constexpr   int LS_JTAG_TCK_LS_JTAG_TCK_OFFSET = 0;
        constexpr   int LS_JTAG_TCK_LS_JTAG_TCK_RESET = 0x0;
        // Definitions for JTAG_JTAG::LS_JTAG_DIR
        constexpr  XDB::REG_ADDR_TYPE LS_JTAG_DIR = 0x178218;
        constexpr   XDB::REG_MASK_TYPE LS_JTAG_DIR_LS_JTAG_DIR = 0x1;
        constexpr   int LS_JTAG_DIR_LS_JTAG_DIR_OFFSET = 0;
        constexpr   int LS_JTAG_DIR_LS_JTAG_DIR_RESET = 0x0;
        // Definitions for JTAG_JTAG::LS_JTAG_BITCNT
        constexpr  XDB::REG_ADDR_TYPE LS_JTAG_BITCNT = 0x17821c;
        constexpr   XDB::REG_MASK_TYPE LS_JTAG_BITCNT_LS_JTAG_BITCNT = 0x3fff;
        constexpr   int LS_JTAG_BITCNT_LS_JTAG_BITCNT_OFFSET = 0;
        constexpr   int LS_JTAG_BITCNT_LS_JTAG_BITCNT_RESET = 0x0;
      // End Module JTAG
      // Begin Module Localbus
        // Definitions for Localbus_Localbus::LS_SERBUS_TX_CNT_LSIF_LO
        constexpr  XDB::REG_ADDR_TYPE LS_SERBUS_TX_CNT_LSIF_LO = 0x1780a0;
        constexpr   XDB::REG_MASK_TYPE LS_SERBUS_TX_CNT_LSIF_LO_LS_SERBUS_TX_CNT_LSIF_LO = 0xffff;
        constexpr   int LS_SERBUS_TX_CNT_LSIF_LO_LS_SERBUS_TX_CNT_LSIF_LO_OFFSET = 0;
        constexpr   int LS_SERBUS_TX_CNT_LSIF_LO_LS_SERBUS_TX_CNT_LSIF_LO_RESET = 0x0;
        // Definitions for Localbus_Localbus::LS_SERBUS_TX_CNT_LSIF_HI
        constexpr  XDB::REG_ADDR_TYPE LS_SERBUS_TX_CNT_LSIF_HI = 0x1780a4;
        constexpr   XDB::REG_MASK_TYPE LS_SERBUS_TX_CNT_LSIF_HI_LS_SERBUS_TX_CNT_LSIF_HI = 0xffff;
        constexpr   int LS_SERBUS_TX_CNT_LSIF_HI_LS_SERBUS_TX_CNT_LSIF_HI_OFFSET = 0;
        constexpr   int LS_SERBUS_TX_CNT_LSIF_HI_LS_SERBUS_TX_CNT_LSIF_HI_RESET = 0x0;
        // Definitions for Localbus_Localbus::LS_SERBUS_RX_CNT_LSIF_LO
        constexpr  XDB::REG_ADDR_TYPE LS_SERBUS_RX_CNT_LSIF_LO = 0x1780a8;
        constexpr   XDB::REG_MASK_TYPE LS_SERBUS_RX_CNT_LSIF_LO_LS_SERBUS_RX_CNT_LSIF_LO = 0xffff;
        constexpr   int LS_SERBUS_RX_CNT_LSIF_LO_LS_SERBUS_RX_CNT_LSIF_LO_OFFSET = 0;
        constexpr   int LS_SERBUS_RX_CNT_LSIF_LO_LS_SERBUS_RX_CNT_LSIF_LO_RESET = 0x0;
        // Definitions for Localbus_Localbus::LS_SERBUS_RX_CNT_LSIF_HI
        constexpr  XDB::REG_ADDR_TYPE LS_SERBUS_RX_CNT_LSIF_HI = 0x1780ac;
        constexpr   XDB::REG_MASK_TYPE LS_SERBUS_RX_CNT_LSIF_HI_LS_SERBUS_RX_CNT_LSIF_HI = 0xffff;
        constexpr   int LS_SERBUS_RX_CNT_LSIF_HI_LS_SERBUS_RX_CNT_LSIF_HI_OFFSET = 0;
        constexpr   int LS_SERBUS_RX_CNT_LSIF_HI_LS_SERBUS_RX_CNT_LSIF_HI_RESET = 0x0;
        // Definitions for Localbus_Localbus::LS_SERBUS_TX_CNT_LSCH_LO
        constexpr  XDB::REG_ADDR_TYPE LS_SERBUS_TX_CNT_LSCH_LO = 0x1780e0;
        constexpr   XDB::REG_MASK_TYPE LS_SERBUS_TX_CNT_LSCH_LO_LS_SERBUS_TX_CNT_LSCH_LO = 0xffff;
        constexpr   int LS_SERBUS_TX_CNT_LSCH_LO_LS_SERBUS_TX_CNT_LSCH_LO_OFFSET = 0;
        constexpr   int LS_SERBUS_TX_CNT_LSCH_LO_LS_SERBUS_TX_CNT_LSCH_LO_RESET = 0x0;
        // Definitions for Localbus_Localbus::LS_SERBUS_TX_CNT_LSCH_HI
        constexpr  XDB::REG_ADDR_TYPE LS_SERBUS_TX_CNT_LSCH_HI = 0x1780e4;
        constexpr   XDB::REG_MASK_TYPE LS_SERBUS_TX_CNT_LSCH_HI_LS_SERBUS_TX_CNT_LSCH_HI = 0xffff;
        constexpr   int LS_SERBUS_TX_CNT_LSCH_HI_LS_SERBUS_TX_CNT_LSCH_HI_OFFSET = 0;
        constexpr   int LS_SERBUS_TX_CNT_LSCH_HI_LS_SERBUS_TX_CNT_LSCH_HI_RESET = 0x0;
        // Definitions for Localbus_Localbus::LS_SERBUS_RX_CNT_LSCH_LO
        constexpr  XDB::REG_ADDR_TYPE LS_SERBUS_RX_CNT_LSCH_LO = 0x1780f0;
        constexpr   XDB::REG_MASK_TYPE LS_SERBUS_RX_CNT_LSCH_LO_LS_SERBUS_RX_CNT_LSCH_LO = 0xffff;
        constexpr   int LS_SERBUS_RX_CNT_LSCH_LO_LS_SERBUS_RX_CNT_LSCH_LO_OFFSET = 0;
        constexpr   int LS_SERBUS_RX_CNT_LSCH_LO_LS_SERBUS_RX_CNT_LSCH_LO_RESET = 0x0;
        // Definitions for Localbus_Localbus::LS_SERBUS_RX_CNT_LSCH_HI
        constexpr  XDB::REG_ADDR_TYPE LS_SERBUS_RX_CNT_LSCH_HI = 0x1780f4;
        constexpr   XDB::REG_MASK_TYPE LS_SERBUS_RX_CNT_LSCH_HI_LS_SERBUS_RX_CNT_LSCH_HI = 0xffff;
        constexpr   int LS_SERBUS_RX_CNT_LSCH_HI_LS_SERBUS_RX_CNT_LSCH_HI_OFFSET = 0;
        constexpr   int LS_SERBUS_RX_CNT_LSCH_HI_LS_SERBUS_RX_CNT_LSCH_HI_RESET = 0x0;
      // End Module Localbus
      // Begin Module Mux
        // Definitions for Mux_Mux::LS_ST_MUX1
        constexpr  XDB::REG_ADDR_TYPE LS_ST_MUX1 = 0x178064;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_P3V3 = 0x1;
        constexpr   int LS_ST_MUX1_P3V3_OFFSET = 0;
        constexpr   int LS_ST_MUX1_P3V3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_P2V5 = 0x2;
        constexpr   int LS_ST_MUX1_P2V5_OFFSET = 1;
        constexpr   int LS_ST_MUX1_P2V5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_P1V8 = 0x4;
        constexpr   int LS_ST_MUX1_P1V8_OFFSET = 2;
        constexpr   int LS_ST_MUX1_P1V8_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_P1V2 = 0x8;
        constexpr   int LS_ST_MUX1_P1V2_OFFSET = 3;
        constexpr   int LS_ST_MUX1_P1V2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_PCI_GND = 0x10;
        constexpr   int LS_ST_MUX1_PCI_GND_OFFSET = 4;
        constexpr   int LS_ST_MUX1_PCI_GND_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_NOT_USED_1 = 0x20;
        constexpr   int LS_ST_MUX1_NOT_USED_1_OFFSET = 5;
        constexpr   int LS_ST_MUX1_NOT_USED_1_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_NOT_USED_2 = 0x40;
        constexpr   int LS_ST_MUX1_NOT_USED_2_OFFSET = 6;
        constexpr   int LS_ST_MUX1_NOT_USED_2_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_REF3V0 = 0x80;
        constexpr   int LS_ST_MUX1_REF3V0_OFFSET = 7;
        constexpr   int LS_ST_MUX1_REF3V0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_P72V = 0x100;
        constexpr   int LS_ST_MUX1_P72V_OFFSET = 8;
        constexpr   int LS_ST_MUX1_P72V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_P36V = 0x200;
        constexpr   int LS_ST_MUX1_P36V_OFFSET = 9;
        constexpr   int LS_ST_MUX1_P36V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_P24V = 0x400;
        constexpr   int LS_ST_MUX1_P24V_OFFSET = 10;
        constexpr   int LS_ST_MUX1_P24V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_N72V = 0x800;
        constexpr   int LS_ST_MUX1_N72V_OFFSET = 11;
        constexpr   int LS_ST_MUX1_N72V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_N36V = 0x1000;
        constexpr   int LS_ST_MUX1_N36V_OFFSET = 12;
        constexpr   int LS_ST_MUX1_N36V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_N24V = 0x2000;
        constexpr   int LS_ST_MUX1_N24V_OFFSET = 13;
        constexpr   int LS_ST_MUX1_N24V_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_P15V0 = 0x4000;
        constexpr   int LS_ST_MUX1_P15V0_OFFSET = 14;
        constexpr   int LS_ST_MUX1_P15V0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX1_N15V0 = 0x8000;
        constexpr   int LS_ST_MUX1_N15V0_OFFSET = 15;
        constexpr   int LS_ST_MUX1_N15V0_RESET = 0x0;
        // Definitions for Mux_Mux::LS_ST_MUX2
        constexpr  XDB::REG_ADDR_TYPE LS_ST_MUX2 = 0x178068;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX2_P6V0 = 0x1;
        constexpr   int LS_ST_MUX2_P6V0_OFFSET = 0;
        constexpr   int LS_ST_MUX2_P6V0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX2_REF2V5 = 0x2;
        constexpr   int LS_ST_MUX2_REF2V5_OFFSET = 1;
        constexpr   int LS_ST_MUX2_REF2V5_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX2_SPCAL = 0x4;
        constexpr   int LS_ST_MUX2_SPCAL_OFFSET = 2;
        constexpr   int LS_ST_MUX2_SPCAL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX2_DAC_CH0 = 0x8;
        constexpr   int LS_ST_MUX2_DAC_CH0_OFFSET = 3;
        constexpr   int LS_ST_MUX2_DAC_CH0_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX2_N6V0_CH0_3 = 0x10;
        constexpr   int LS_ST_MUX2_N6V0_CH0_3_OFFSET = 4;
        constexpr   int LS_ST_MUX2_N6V0_CH0_3_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX2_N6V0_CH4_7 = 0x20;
        constexpr   int LS_ST_MUX2_N6V0_CH4_7_OFFSET = 5;
        constexpr   int LS_ST_MUX2_N6V0_CH4_7_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX2_N6V0_CH8_11 = 0x40;
        constexpr   int LS_ST_MUX2_N6V0_CH8_11_OFFSET = 6;
        constexpr   int LS_ST_MUX2_N6V0_CH8_11_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX2_N6V0_CH12_15 = 0x80;
        constexpr   int LS_ST_MUX2_N6V0_CH12_15_OFFSET = 7;
        constexpr   int LS_ST_MUX2_N6V0_CH12_15_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_ST_MUX2_100US = 0x100;
        constexpr   int LS_ST_MUX2_100US_OFFSET = 8;
        constexpr   int LS_ST_MUX2_100US_RESET = 0x0;
      // End Module Mux
      // Begin Module Status
        // Definitions for Status_Status::LS_TEMP1_SENSOR
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP1_SENSOR = 0x178100;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP1_SENSOR_LS_TEMP1_SENSOR = 0xff80;
        constexpr   int LS_TEMP1_SENSOR_LS_TEMP1_SENSOR_OFFSET = 7;
        constexpr   int LS_TEMP1_SENSOR_LS_TEMP1_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP1_CFG
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP1_CFG = 0x178104;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP1_CFG_LS_TEMP1_CFG = 0xff;
        constexpr   int LS_TEMP1_CFG_LS_TEMP1_CFG_OFFSET = 0;
        constexpr   int LS_TEMP1_CFG_LS_TEMP1_CFG_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP1_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP1_LOW_LIMIT = 0x178108;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP1_LOW_LIMIT_LS_TEMP1_LOW_LIMIT = 0xff80;
        constexpr   int LS_TEMP1_LOW_LIMIT_LS_TEMP1_LOW_LIMIT_OFFSET = 7;
        constexpr   int LS_TEMP1_LOW_LIMIT_LS_TEMP1_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP1_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP1_HIGH_LIMIT = 0x17810c;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP1_HIGH_LIMIT_LS_TEMP1_HIGH_LIMIT = 0xff80;
        constexpr   int LS_TEMP1_HIGH_LIMIT_LS_TEMP1_HIGH_LIMIT_OFFSET = 7;
        constexpr   int LS_TEMP1_HIGH_LIMIT_LS_TEMP1_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP2_SENSOR
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP2_SENSOR = 0x178110;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP2_SENSOR_LS_TEMP2_SENSOR = 0xff80;
        constexpr   int LS_TEMP2_SENSOR_LS_TEMP2_SENSOR_OFFSET = 7;
        constexpr   int LS_TEMP2_SENSOR_LS_TEMP2_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP2_CFG
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP2_CFG = 0x178114;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP2_CFG_LS_TEMP2_CFG = 0xff;
        constexpr   int LS_TEMP2_CFG_LS_TEMP2_CFG_OFFSET = 0;
        constexpr   int LS_TEMP2_CFG_LS_TEMP2_CFG_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP2_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP2_LOW_LIMIT = 0x178118;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP2_LOW_LIMIT_LS_TEMP2_LOW_LIMIT = 0xff80;
        constexpr   int LS_TEMP2_LOW_LIMIT_LS_TEMP2_LOW_LIMIT_OFFSET = 7;
        constexpr   int LS_TEMP2_LOW_LIMIT_LS_TEMP2_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP2_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP2_HIGH_LIMIT = 0x17811c;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP2_HIGH_LIMIT_LS_TEMP2_HIGH_LIMIT = 0xff80;
        constexpr   int LS_TEMP2_HIGH_LIMIT_LS_TEMP2_HIGH_LIMIT_OFFSET = 7;
        constexpr   int LS_TEMP2_HIGH_LIMIT_LS_TEMP2_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP3_SENSOR
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP3_SENSOR = 0x178120;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP3_SENSOR_LS_TEMP3_SENSOR = 0xff80;
        constexpr   int LS_TEMP3_SENSOR_LS_TEMP3_SENSOR_OFFSET = 7;
        constexpr   int LS_TEMP3_SENSOR_LS_TEMP3_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP3_CFG
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP3_CFG = 0x178124;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP3_CFG_LS_TEMP3_CFG = 0xff;
        constexpr   int LS_TEMP3_CFG_LS_TEMP3_CFG_OFFSET = 0;
        constexpr   int LS_TEMP3_CFG_LS_TEMP3_CFG_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP3_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP3_LOW_LIMIT = 0x178128;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP3_LOW_LIMIT_LS_TEMP3_LOW_LIMIT = 0xff80;
        constexpr   int LS_TEMP3_LOW_LIMIT_LS_TEMP3_LOW_LIMIT_OFFSET = 7;
        constexpr   int LS_TEMP3_LOW_LIMIT_LS_TEMP3_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP3_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP3_HIGH_LIMIT = 0x17812c;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP3_HIGH_LIMIT_LS_TEMP3_HIGH_LIMIT = 0xff80;
        constexpr   int LS_TEMP3_HIGH_LIMIT_LS_TEMP3_HIGH_LIMIT_OFFSET = 7;
        constexpr   int LS_TEMP3_HIGH_LIMIT_LS_TEMP3_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP4_SENSOR
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP4_SENSOR = 0x178130;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP4_SENSOR_LS_TEMP4_SENSOR = 0xff80;
        constexpr   int LS_TEMP4_SENSOR_LS_TEMP4_SENSOR_OFFSET = 7;
        constexpr   int LS_TEMP4_SENSOR_LS_TEMP4_SENSOR_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP4_CFG
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP4_CFG = 0x178134;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP4_CFG_LS_TEMP4_CFG = 0xff;
        constexpr   int LS_TEMP4_CFG_LS_TEMP4_CFG_OFFSET = 0;
        constexpr   int LS_TEMP4_CFG_LS_TEMP4_CFG_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP4_LOW_LIMIT
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP4_LOW_LIMIT = 0x178138;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP4_LOW_LIMIT_LS_TEMP4_LOW_LIMIT = 0xff80;
        constexpr   int LS_TEMP4_LOW_LIMIT_LS_TEMP4_LOW_LIMIT_OFFSET = 7;
        constexpr   int LS_TEMP4_LOW_LIMIT_LS_TEMP4_LOW_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::LS_TEMP4_HIGH_LIMIT
        constexpr  XDB::REG_ADDR_TYPE LS_TEMP4_HIGH_LIMIT = 0x17813c;
        constexpr   XDB::REG_MASK_TYPE LS_TEMP4_HIGH_LIMIT_LS_TEMP4_HIGH_LIMIT = 0xff80;
        constexpr   int LS_TEMP4_HIGH_LIMIT_LS_TEMP4_HIGH_LIMIT_OFFSET = 7;
        constexpr   int LS_TEMP4_HIGH_LIMIT_LS_TEMP4_HIGH_LIMIT_RESET = 0x0;
        // Definitions for Status_Status::LS_OFS_REG
        constexpr  XDB::REG_ADDR_TYPE LS_OFS_REG = 0x180510;
        constexpr   XDB::REG_MASK_TYPE LS_OFS_REG_LS_OFS_REG = 0xffff;
        constexpr   int LS_OFS_REG_LS_OFS_REG_OFFSET = 0;
        constexpr   int LS_OFS_REG_LS_OFS_REG_RESET = 0x0;
        // Definitions for Status_Status::LS_COMP_TEST_REG
        constexpr  XDB::REG_ADDR_TYPE LS_COMP_TEST_REG = 0x180514;
        constexpr   XDB::REG_MASK_TYPE LS_COMP_TEST_REG_LS_COMP_TEST_REG = 0xffff;
        constexpr   int LS_COMP_TEST_REG_LS_COMP_TEST_REG_OFFSET = 0;
        constexpr   int LS_COMP_TEST_REG_LS_COMP_TEST_REG_RESET = 0x0;
        // Definitions for Status_Status::LS_RAM_OFFSET
        constexpr  XDB::REG_ADDR_TYPE LS_RAM_OFFSET = 0x180900;
        constexpr   XDB::REG_MASK_TYPE LS_RAM_OFFSET_LS_RAM_OFFSET = 0xffff;
        constexpr   int LS_RAM_OFFSET_LS_RAM_OFFSET_OFFSET = 0;
        constexpr   int LS_RAM_OFFSET_LS_RAM_OFFSET_RESET = 0x0;
      // End Module Status
      // Begin Module System
        // Definitions for System_System::LS_PLD_VER
        constexpr  XDB::REG_ADDR_TYPE LS_PLD_VER = 0x178034;
        constexpr   XDB::REG_MASK_TYPE LS_PLD_VER_LS_PLD_VER = 0xffff;
        constexpr   int LS_PLD_VER_LS_PLD_VER_OFFSET = 0;
        constexpr   int LS_PLD_VER_LS_PLD_VER_RESET = 0x0;
        // Definitions for System_System::LS_REG_TEST
        constexpr  XDB::REG_ADDR_TYPE LS_REG_TEST = 0x178038;
        constexpr   XDB::REG_MASK_TYPE LS_REG_TEST_LS_REG_TEST = 0xffff;
        constexpr   int LS_REG_TEST_LS_REG_TEST_OFFSET = 0;
        constexpr   int LS_REG_TEST_LS_REG_TEST_RESET = 0x0;
        // Definitions for System_System::LS_SUPPLY_STATUS
        constexpr  XDB::REG_ADDR_TYPE LS_SUPPLY_STATUS = 0x178070;
        constexpr   XDB::REG_MASK_TYPE LS_SUPPLY_STATUS_P6V0_FAIL = 0x1;
        constexpr   int LS_SUPPLY_STATUS_P6V0_FAIL_OFFSET = 0;
        constexpr   int LS_SUPPLY_STATUS_P6V0_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_SUPPLY_STATUS_P12V_FAIL = 0x2;
        constexpr   int LS_SUPPLY_STATUS_P12V_FAIL_OFFSET = 1;
        constexpr   int LS_SUPPLY_STATUS_P12V_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_SUPPLY_STATUS_P36V_FAIL = 0x4;
        constexpr   int LS_SUPPLY_STATUS_P36V_FAIL_OFFSET = 2;
        constexpr   int LS_SUPPLY_STATUS_P36V_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_SUPPLY_STATUS_P72V_FAIL = 0x8;
        constexpr   int LS_SUPPLY_STATUS_P72V_FAIL_OFFSET = 3;
        constexpr   int LS_SUPPLY_STATUS_P72V_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_SUPPLY_STATUS_N6V0_CH1_FAIL = 0x10;
        constexpr   int LS_SUPPLY_STATUS_N6V0_CH1_FAIL_OFFSET = 4;
        constexpr   int LS_SUPPLY_STATUS_N6V0_CH1_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_SUPPLY_STATUS_N36V_FAIL = 0x20;
        constexpr   int LS_SUPPLY_STATUS_N36V_FAIL_OFFSET = 5;
        constexpr   int LS_SUPPLY_STATUS_N36V_FAIL_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_SUPPLY_STATUS_N72V_FAIL = 0x40;
        constexpr   int LS_SUPPLY_STATUS_N72V_FAIL_OFFSET = 6;
        constexpr   int LS_SUPPLY_STATUS_N72V_FAIL_RESET = 0x0;
        // Definitions for System_System::LS_PLD_BUILD
        constexpr  XDB::REG_ADDR_TYPE LS_PLD_BUILD = 0x1780ec;
        constexpr   XDB::REG_MASK_TYPE LS_PLD_BUILD_LS_PLD_BUILD = 0xffff;
        constexpr   int LS_PLD_BUILD_LS_PLD_BUILD_OFFSET = 0;
        constexpr   int LS_PLD_BUILD_LS_PLD_BUILD_RESET = 0x0;
        // Definitions for System_System::LS_PIN_TEST_CR
        constexpr  XDB::REG_ADDR_TYPE LS_PIN_TEST_CR = 0x1780f8;
        constexpr   XDB::REG_MASK_TYPE LS_PIN_TEST_CR_LS_PIN_TEST_CR = 0xffff;
        constexpr   int LS_PIN_TEST_CR_LS_PIN_TEST_CR_OFFSET = 0;
        constexpr   int LS_PIN_TEST_CR_LS_PIN_TEST_CR_RESET = 0x0;
        // Definitions for System_System::LS_PIN_TEST_TO
        constexpr  XDB::REG_ADDR_TYPE LS_PIN_TEST_TO = 0x1780fc;
        constexpr   XDB::REG_MASK_TYPE LS_PIN_TEST_TO_LS_PIN_TEST_TO = 0xffff;
        constexpr   int LS_PIN_TEST_TO_LS_PIN_TEST_TO_OFFSET = 0;
        constexpr   int LS_PIN_TEST_TO_LS_PIN_TEST_TO_RESET = 0x0;
      // End Module System
      // Begin Module Trigger
        // Definitions for Trigger_Trigger::LS_TRIG_IC_RB
        constexpr  XDB::REG_ADDR_TYPE LS_TRIG_IC_RB = 0x1780b4;
        constexpr   XDB::REG_MASK_TYPE LS_TRIG_IC_RB_LS_TRIG_IC_RB = 0xffff;
        constexpr   int LS_TRIG_IC_RB_LS_TRIG_IC_RB_OFFSET = 0;
        constexpr   int LS_TRIG_IC_RB_LS_TRIG_IC_RB_RESET = 0x0;
        // Definitions for Trigger_Trigger::LS_TRIG_TX_CNT
        constexpr  XDB::REG_ADDR_TYPE LS_TRIG_TX_CNT = 0x1780b8;
        constexpr   XDB::REG_MASK_TYPE LS_TRIG_TX_CNT_LS_TRIG_TX_CNT = 0xffff;
        constexpr   int LS_TRIG_TX_CNT_LS_TRIG_TX_CNT_OFFSET = 0;
        constexpr   int LS_TRIG_TX_CNT_LS_TRIG_TX_CNT_RESET = 0x0;
        // Definitions for Trigger_Trigger::LS_TRIG_RX_CNT
        constexpr  XDB::REG_ADDR_TYPE LS_TRIG_RX_CNT = 0x1780bc;
        constexpr   XDB::REG_MASK_TYPE LS_TRIG_RX_CNT_LS_TRIG_RX_CNT = 0xffff;
        constexpr   int LS_TRIG_RX_CNT_LS_TRIG_RX_CNT_OFFSET = 0;
        constexpr   int LS_TRIG_RX_CNT_LS_TRIG_RX_CNT_RESET = 0x0;
        // Definitions for Trigger_Trigger::LS_TRIG_DIRECT
        constexpr  XDB::REG_ADDR_TYPE LS_TRIG_DIRECT = 0x178a00;
        constexpr   XDB::REG_MASK_TYPE LS_TRIG_DIRECT_TRIGGERX_DIR = 0x7;
        constexpr   int LS_TRIG_DIRECT_TRIGGERX_DIR_OFFSET = 0;
        constexpr   int LS_TRIG_DIRECT_TRIGGERX_DIR_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_TRIG_DIRECT_CH_SELECTION = 0x18;
        constexpr   int LS_TRIG_DIRECT_CH_SELECTION_OFFSET = 3;
        constexpr   int LS_TRIG_DIRECT_CH_SELECTION_RESET = 0x0;
        // Definitions for Trigger_Trigger::LS_TRIG_IN
        constexpr  XDB::REG_ADDR_TYPE LS_TRIG_IN = 0x178a40;
        constexpr   XDB::REG_MASK_TYPE LS_TRIG_IN_LS_TRIG_IN_MUX = 0x7;
        constexpr   int LS_TRIG_IN_LS_TRIG_IN_MUX_OFFSET = 0;
        constexpr   int LS_TRIG_IN_LS_TRIG_IN_MUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_TRIG_IN_LS_TRIG_IN_MODE = 0x30;
        constexpr   int LS_TRIG_IN_LS_TRIG_IN_MODE_OFFSET = 4;
        constexpr   int LS_TRIG_IN_LS_TRIG_IN_MODE_RESET = 0x0;
        // Definitions for Trigger_Trigger::LS_TRIG_OUT
        constexpr  XDB::REG_ADDR_TYPE LS_TRIG_OUT = 0x178a80;
        constexpr   XDB::REG_MASK_TYPE LS_TRIG_OUT_LS_TRIG_OUT_MUX = 0xf;
        constexpr   int LS_TRIG_OUT_LS_TRIG_OUT_MUX_OFFSET = 0;
        constexpr   int LS_TRIG_OUT_LS_TRIG_OUT_MUX_RESET = 0x0;
        constexpr   XDB::REG_MASK_TYPE LS_TRIG_OUT_LS_TRIG_OUT_MODE = 0x30;
        constexpr   int LS_TRIG_OUT_LS_TRIG_OUT_MODE_OFFSET = 4;
        constexpr   int LS_TRIG_OUT_LS_TRIG_OUT_MODE_RESET = 0x0;
        // End Module Trigger
#ifdef INSTALL_REGTABLE
        void installRegTable(XDB::RegisterTable *tbl) {
            XDB::RegisterTable &myRegs = tbl->addLevel("VIS16_LS");
            // Module Cal
            myRegs.add(new XDB::RegisterInfo("LS_CAL_GND_RLYS", LS_CAL_GND_RLYS, 0, 0x7));
            myRegs.add(new XDB::RegisterInfo("LS_CAL_LOADS", LS_CAL_LOADS, 0, 0x3ff));
            myRegs.add(new XDB::RegisterInfo("LS_CAL_RLYS1", LS_CAL_RLYS1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_CAL_RLYS2", LS_CAL_RLYS2, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_CAL_RLYS3", LS_CAL_RLYS3, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_CAL_ST_MUX", LS_CAL_ST_MUX, 0, 0x3));
            // Module JTAG
            myRegs.add(new XDB::RegisterInfo("LS_JTAG_BITCNT", LS_JTAG_BITCNT, 0, 0x3fff));
            myRegs.add(new XDB::RegisterInfo("LS_JTAG_BIT_CNT", LS_JTAG_BIT_CNT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_JTAG_CSR", LS_JTAG_CSR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_JTAG_DIR", LS_JTAG_DIR, 0, 0x1));
            myRegs.add(new XDB::RegisterInfo("LS_JTAG_TCK", LS_JTAG_TCK, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_JTAG_TDI", LS_JTAG_TDI, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_JTAG_TDO", LS_JTAG_TDO, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_JTAG_TMS", LS_JTAG_TMS, 0, 0xffff));
            // Module Localbus
            myRegs.add(new XDB::RegisterInfo("LS_SERBUS_RX_CNT_LSCH_HI", LS_SERBUS_RX_CNT_LSCH_HI, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_SERBUS_RX_CNT_LSCH_LO", LS_SERBUS_RX_CNT_LSCH_LO, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_SERBUS_RX_CNT_LSIF_HI", LS_SERBUS_RX_CNT_LSIF_HI, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_SERBUS_RX_CNT_LSIF_LO", LS_SERBUS_RX_CNT_LSIF_LO, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_SERBUS_TX_CNT_LSCH_HI", LS_SERBUS_TX_CNT_LSCH_HI, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_SERBUS_TX_CNT_LSCH_LO", LS_SERBUS_TX_CNT_LSCH_LO, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_SERBUS_TX_CNT_LSIF_HI", LS_SERBUS_TX_CNT_LSIF_HI, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_SERBUS_TX_CNT_LSIF_LO", LS_SERBUS_TX_CNT_LSIF_LO, 0, 0x0));
            // Module Mux
            myRegs.add(new XDB::RegisterInfo("LS_ST_MUX1", LS_ST_MUX1, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_ST_MUX2", LS_ST_MUX2, 0, 0x1ff));
            // Module Status
            myRegs.add(new XDB::RegisterInfo("LS_COMP_TEST_REG", LS_COMP_TEST_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_OFS_REG", LS_OFS_REG, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_RAM_OFFSET", LS_RAM_OFFSET, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP1_CFG", LS_TEMP1_CFG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP1_HIGH_LIMIT", LS_TEMP1_HIGH_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP1_LOW_LIMIT", LS_TEMP1_LOW_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP1_SENSOR", LS_TEMP1_SENSOR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP2_CFG", LS_TEMP2_CFG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP2_HIGH_LIMIT", LS_TEMP2_HIGH_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP2_LOW_LIMIT", LS_TEMP2_LOW_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP2_SENSOR", LS_TEMP2_SENSOR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP3_CFG", LS_TEMP3_CFG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP3_HIGH_LIMIT", LS_TEMP3_HIGH_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP3_LOW_LIMIT", LS_TEMP3_LOW_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP3_SENSOR", LS_TEMP3_SENSOR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP4_CFG", LS_TEMP4_CFG, 0, 0xff));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP4_HIGH_LIMIT", LS_TEMP4_HIGH_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP4_LOW_LIMIT", LS_TEMP4_LOW_LIMIT, 0, 0xff80));
            myRegs.add(new XDB::RegisterInfo("LS_TEMP4_SENSOR", LS_TEMP4_SENSOR, 0, 0x0));
            // Module System
            myRegs.add(new XDB::RegisterInfo("LS_PIN_TEST_CR", LS_PIN_TEST_CR, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_PIN_TEST_TO", LS_PIN_TEST_TO, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_PLD_BUILD", LS_PLD_BUILD, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_PLD_VER", LS_PLD_VER, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_REG_TEST", LS_REG_TEST, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_SUPPLY_STATUS", LS_SUPPLY_STATUS, 0, 0x0));
            // Module Trigger
            myRegs.add(new XDB::RegisterInfo("LS_TRIG_DIRECT", LS_TRIG_DIRECT, 0, 0x1f));
            myRegs.add(new XDB::RegisterInfo("LS_TRIG_IC_RB", LS_TRIG_IC_RB, 0, 0x0));
            myRegs.add(new XDB::RegisterInfo("LS_TRIG_IN", LS_TRIG_IN, 0, 0x37));
            myRegs.add(new XDB::RegisterInfo("LS_TRIG_OUT", LS_TRIG_OUT, 0, 0x3f));
            myRegs.add(new XDB::RegisterInfo("LS_TRIG_RX_CNT", LS_TRIG_RX_CNT, 0, 0xffff));
            myRegs.add(new XDB::RegisterInfo("LS_TRIG_TX_CNT", LS_TRIG_TX_CNT, 0, 0x0));
        }
#endif // INSTALL_REGTABLE
      } // End VIS16_LS

#ifdef INSTALL_REGTABLE
      void installRegTable(XDB::RegisterTable *tbl) {

        VIS16_BI::installRegTable(tbl);

        VIS16_IC::installRegTable(tbl);

        VIS16_LS::installRegTable(tbl);

      }
#endif // INSTALL_REGTABLE
    } // namespace DMD
  } // namespace DMD_VIS16
} // namespace LTXC

#endif   // end of file
