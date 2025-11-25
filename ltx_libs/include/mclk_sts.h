/*
 * mclk_sts.h - contains status codes and messages for Master Clock
 *
 *   This source file is the property of LTX Corporation.
 *             Copyright 1998, LTX Corporation
 *
 *
 *  Revision History:
 *  
 *  98-05-06    cheil     Created.
 *
 */



#define MCLK_BAD_SRC             (MCLK_STS + 1)
#define MCLK_BAD_SRC_M           "invalid source specified (ltx/mclk)"
#define MCLK_BAD_READ            (MCLK_STS + 2)
#define MCLK_BAD_READ_M          "invalid read request (ltx/mclk)"
#define MCLK_BAD_STATE_SIZE      (MCLK_STS + 3)
#define MCLK_BAD_STATE_SIZE_M    "invalid size for stored state table (ltx/mclk)"
#define MCLK_BAD_OPCODE          (MCLK_STS + 4)
#define MCLK_BAD_OPCODE_M        "invalid opcode received (ltx/mclk)"
#define MCLK_FREQ_OUT_OF_RANGE   (MCLK_STS + 5)
#define MCLK_FREQ_OUT_OF_RANGE_M "frequency out of range (ltx/mclk)"
#define MCLK_ZERO_PERIOD         (MCLK_STS + 6)
#define MCLK_ZERO_PERIOD_M       "period of 0s specified (ltx/mclk)"
#define MCLK_INVALID_PM_DIV      (MCLK_STS + 7)
#define MCLK_INVALID_PM_DIV_M    "invalid pm divider value specified (ltx/mclk)"
#define MCLK_INVALID_AWS_DIV     (MCLK_STS + 8)
#define MCLK_INVALID_AWS_DIV_M   "invalid aws divider value specified (ltx/mclk)"
#define MCLK_INVALID_SRC2_DIV    (MCLK_STS + 9)
#define MCLK_INVALID_SRC2_DIV_M  "invalid src2 divider value specified (ltx/mclk)"
#define MCLK_BAD_REGISTER        (MCLK_STS + 10)
#define MCLK_BAD_REGISTER_M      "invalid register number (ltx/mclk)"
