/*
 *  ee_sts.h    ---   EEPROM status codes.
 *
 *           requires "include/status.h"
 *
 *  Revision History:
 *  
 *  09-14-89    FLB     Added EE_UNKNOWN_CRATE, EE_UNKNOWN_CRATE_M, EE_UNKNOWN_SLOT, 
 *                          and EE_UNKNOWN_SLOT_M so that a meaningful message can 
 *                          be returned.
 */

#define EE_BAD_CRATE_NUM                (EE_STS + 0x0001)
#define EE_BAD_CRATE_NUM_M              "invalid crate number (ltx/ee)"

#define EE_CRATE_NOT_PRESENT            (EE_STS + 0x0002)
#define EE_CRATE_NOT_PRESENT_M          "crate not present (ltx/ee)"

#define EE_BAD_SLOT_NUM                 (EE_STS + 0x0003)
#define EE_BAD_SLOT_NUM_M               "invalid slot number (ltx/ee)"

#define EE_BAD_EEPROM_ADDR              (EE_STS + 0x0004)
#define EE_BAD_EEPROM_ADDR_M            "invalid eeprom address (ltx/ee)"

#define EE_BOARD_NOT_PRESENT            (EE_STS + 0x0005)
#define EE_BOARD_NOT_PRESENT_M          "board not present (ltx/ee)"

#define EE_MAX_STORE_CT                 (EE_STS + 0x0006)
#define EE_MAX_STORE_CT_M               "maximum store count reached (ltx/ee)"

#define EE_WRITE_FAILED                 (EE_STS + 0x0007)
#define EE_WRITE_FAILED_M               "ID EEPROM write failed (ltx/ee)"

#define EE_BAD_TH_CALL                  (EE_STS + 0x0008)
#define EE_BAD_TH_CALL_M                "system error in TH eeprom write (intnl/ee)"

#define EE_UNKNOWN_CRATE                (EE_STS + 0x0009)
#define EE_UNKNOWN_CRATE_M              "part number not known as a crate (ltx/ee)"

#define EE_UNKNOWN_SLOT                 (EE_STS + 0x000a)
#define EE_UNKNOWN_SLOT_M               "slot does not exist in indicated crate (ltx/ee)"

#define EE_LENGTH_NON_POSITIVE        (EE_STS + 0x000b)
#define EE_LENGTH_NON_POSITIVE_M      "length is less than 1 (ltx/ee)"

#define EE_START_ADDRESS_NEGATIVE       (EE_STS + 0x000c)
#define EE_START_ADDRESS_NEGATIVE_M     "startAddress is negative (ltx/ee)"

#define EE_OPTION_NEITHER_1_NOR_2       (EE_STS + 0x000d)
#define EE_OPTION_NEITHER_1_NOR_2_M     "option must be either 1 or 2 (ltx/ee)"

#define EE_COMPANY_NAME_GREATER_THAN_8   (EE_STS + 0x000e)
#define EE_COMPANY_NAME_GREATER_THAN_8_M "company_name must be 8 or less characters (ltx/ee)"

#define EE_PART_NUMBER_GREATER_THAN_8   (EE_STS + 0x000f)
#define EE_PART_NUMBER_GREATER_THAN_8_M "part_number must be 8 or less characters (ltx/ee)"

#define EE_BOARD_VERSION_GREATER_THAN_2   (EE_STS + 0x0010)
#define EE_BOARD_VERSION_GREATER_THAN_2_M "board_version must be 2 or less characters (ltx/ee)"

#define EE_BOARD_REVISION_GREATER_THAN_2   (EE_STS + 0x0011)
#define EE_BOARD_REVISION_GREATER_THAN_2_M "board_revision must be 2 or less characters (ltx/ee)"

#define EE_SERIAL_NUMBER_GREATER_THAN_8   (EE_STS + 0x0012)
#define EE_SERIAL_NUMBER_GREATER_THAN_8_M "serial_number must be 8 or less characters (ltx/ee)"

#define EE_TIME_STAMP_GREATER_THAN_18   (EE_STS + 0x0013)
#define EE_TIME_STAMP_GREATER_THAN_18_M "time_stamp must be 18 or less characters (ltx/ee)"

#define EE_SERIAL_ALPHA_GREATER_THAN_2   (EE_STS + 0x0014)
#define EE_SERIAL_ALPHA_GREATER_THAN_2_M "serial_alpha must be 2 or less characters (ltx/ee)"

#define EE_LENGTH_GREATER_THAN_ARRAY_LENGTH     (EE_STS + 0x0015)
#define EE_LENGTH_GREATER_THAN_ARRAY_LENGTH_M  "length greater than array length.  Trying to write more elements than you have is not allowed (ltx/ee)"

#define EE_START_ADDRESS_INVALID       (EE_STS + 0x0016)
#define EE_START_ADDRESS_INVALID_M     "startAddress is invalid (ltx/ee)"

#define EE_CANNOT_WRITE_TO_AUX_EEPROM       (EE_STS + 0x0017)
#define EE_CANNOT_WRITE_TO_AUX_EEPROM_M     "Cannot write to Aux EEProm Header (ltx/ee)"
