/* inventory_sts.h - contains status codes and messages from inventory routines
 */
/*
 *             Copyright 1997, LTX Corporation, Westwood, MA
 */
/* Assumes:
 *
 *  "include/status.h"
 */
/*
 *  REVISION HISTORY:  
 *  
 *  01-02-17    gjr      Created
 */

#ifndef DIRECTED_CAL_STS_H 
#define DIRECTED_CAL_STS_H 

/*****************************/
/*  problems          */
/*****************************/
#define DIR_CAL_INTERNAL_ERROR           (DIR_CAL_STS + 0x0001)
#define DIR_CAL_ARRAY_TOO_SMALL          (DIR_CAL_STS + 0x0002)
#define DIR_CAL_MEMORY_ALLOC_ERR         (DIR_CAL_STS + 0x0003)
#define DIR_CAL_CANT_FIND_PRODUCT_FILE   (DIR_CAL_STS + 0x0004)
#define DIR_CAL_CANT_OPEN_PRODUCT_FILE   (DIR_CAL_STS + 0x0005)
#define DIR_CAL_PARSING_ERROR            (DIR_CAL_STS + 0x0006)
#define DIR_CAL_CANT_FIND_CALSPEC_FILE   (DIR_CAL_STS + 0x0007)
#define DIR_CAL_CANT_OPEN_CALSPEC_FILE   (DIR_CAL_STS + 0x0008)
#define DIR_CAL_NEED_TESTHEAD_FOR_CF     (DIR_CAL_STS + 0x0009)
#define DIR_CAL_NEED_SCM_FOR_THESE_CFS   (DIR_CAL_STS + 0x000a)
#define DIR_CAL_CANT_OPEN_CALFACTORS     (DIR_CAL_STS + 0x000b)
#define DIR_CAL_UNSUPPORTED_DATA_TYPE    (DIR_CAL_STS + 0x000c)
#define DIR_CAL_FUNCTION_UNSUPPORTED     (DIR_CAL_STS + 0x000d)
#define DIR_CAL_NO_WHITESPACE_ERROR      (DIR_CAL_STS + 0x000e)
#define DIR_CAL_INVENTORY_BOARD_GONE     (DIR_CAL_STS + 0x000f)
#define DIR_CAL_INVENTORY_BOARD_WRONG    (DIR_CAL_STS + 0x0010)
#define DIR_CAL_MISMATCHED_DATA_TYPES    (DIR_CAL_STS + 0x0011)

#define DIR_CAL_INTERNAL_ERROR_M         "Internal Software Error (ltx/directed cal)"
#define DIR_CAL_ARRAY_TOO_SMALL_M        "Array dimension smaller than max (ltx/directed cal)"
#define DIR_CAL_MEMORY_ALLOC_ERR_M       "Out of memory (ltx/directed cal)"
#define DIR_CAL_CANT_FIND_PRODUCT_FILE_M "Unable to locate product list file. See Dataviewer(ltx/directed cal)"
#define DIR_CAL_CANT_OPEN_PRODUCT_FILE_M "Unable to open product list file. See Dataviewer (ltx/directed cal)"
#define DIR_CAL_PARSING_ERROR_M          "File parsing error. See Dataviewer(ltx/directed cal)"
#define DIR_CAL_CANT_FIND_CALSPEC_FILE_M "Unable to locate calspec file. See Dataviewer(ltx/directed cal)"
#define DIR_CAL_CANT_OPEN_CALSPEC_FILE_M "Unable to open calspec file. See Dataviewer (ltx/directed cal)"
#define DIR_CAL_NEED_TESTHEAD_FOR_CF_M   "Must have an HT or HF head for calfactors (ltx/directed cal)"
#define DIR_CAL_NEED_SCM_FOR_THESE_CFS_M "Must have an SCM for these HF head calfactors (ltx/directed cal)"
#define DIR_CAL_CANT_OPEN_CALFACTORS_M   "Unable to open calfactor file. See Dataviewer (ltx/directed cal)"
#define DIR_CAL_UNSUPPORTED_DATA_TYPE_M  "This data type unsupported (ltx/directed cal)"
#define DIR_CAL_FUNCTION_UNSUPPORTED_M   "This function does not work yet (ltx/directed cal)"
#define DIR_CAL_NO_WHITESPACE_ERROR_M    "No whitespace characters are allowed here (ltx/directed cal)"
#define DIR_CAL_INVENTORY_BOARD_GONE_M   "Calibrated board missing (ltx/directed cal)"
#define DIR_CAL_INVENTORY_BOARD_WRONG_M  "Calibrated board differs from tester board (ltx/directed cal)"
#define DIR_CAL_MISMATCHED_DATA_TYPES_M  "Data types for this caltype are different (ltx/directed cal)"

#endif /* DIRECTED_CAL_STS_H */
