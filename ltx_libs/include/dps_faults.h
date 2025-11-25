/*
 *                 dps_faults.h
 *
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1990, 1997 LTX Corporation
 *
 *
 * dps_faults.h -- Contains fault code index's to the fault_table specific
 *                 to the DPS.
 *
 *  Revision:
 *  97-04-17  rice  SPR 9159, Added DPS_BAD_F_ARRAY_SIZE.
 *  90-03-09  dre   Created.
 *
 */

/*     DPS Fault Error Codes  */

DPS_ONLY_CTRL1
DPS_DC100_BAD_CHAN
DPS_BAD_AVERAGE
DPS_ILL_CMD_F_MODE
DPS_BAD_F_ARRAY_SIZE

/*     DPS Fault Error Messages  */

DPS_ONLY_CTRL1_M        "illegal operation for chans > 24 (ltx/dps)"
DPS_DC100_BAD_CHAN_M    "illegal dc100 channel > 4 (ltx/dc100)"
DPS_BAD_AVERAGE_M       "attempt to average 0 times (ltx/dps)"
DPS_ILL_CMD_F_MODE_M    "illegal command in fast mode, expecting clear dps (ltx/dps)"
DPS_BAD_F_ARRAY_SIZE_M  "number of channels > size of float array (ltx/dps)"
