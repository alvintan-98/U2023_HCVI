/*
 *  include/gpib_sts.h      ---     GPIB status codes.
 *
 *  NOTE:    Includes status codes for User GPIB and System GPIB.
 */

#define GPIB_SYS_BAD_OPCODE         (GPIB_STS + 0x0001)
#define GPIB_SYS_BAD_OPCODE_M       "invalid opcode (intl/sys_gpib)"

#define GPIB_SYS_NO_DATA            (GPIB_STS + 0x0002)
#define GPIB_SYS_NO_DATA_M          "no data available (intl/sys_gpib)"

#define GPIB_SYS_BAD_TIMEOUT        (GPIB_STS + 0x0003)
#define GPIB_SYS_BAD_TIMEOUT_M      "bad timeout (ltx/sys_gpib)"

#define GPIB_SYS_TIMEOUT            (GPIB_STS + 0x0004)
#define GPIB_SYS_TIMEOUT_M          "system gpib timeout (ltx/sys_gpib)"
