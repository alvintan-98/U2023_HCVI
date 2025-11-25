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
 *  97-02-17    gjr      Created
 */

#ifndef INV_STS_H 
#define INV_STS_H 

/*****************************/
/* IU name problems          */
/*****************************/
#define INVENTORY_BAD_IU_NAME           (INVENTORY_STS + 0x0010)
#define INVENTORY_BAD_IU_NAME_M         "Bad IU name used (ltx/inventory)"

#define INVENTORY_IU_NAME_TOO_LONG      (INVENTORY_STS + 0x0011)
#define INVENTORY_IU_NAME_TOO_LONG_M    "IU name is too long (ltx/inventory)"

/*****************************/
/* Filter name problems      */
/*****************************/
#define INVENTORY_BAD_FILTER_NAME       (INVENTORY_STS + 0x0020)
#define INVENTORY_BAD_FILTER_NAME_M     "Bad filter name used (ltx/inventory)"

#define INVENTORY_FILTER_NAME_TOO_LONG      (INVENTORY_STS + 0x0021)
#define INVENTORY_FILTER_NAME_TOO_LONG_M    "Filter name is too long (ltx/inventory)"

/*****************************/
/* Head number problems      */
/*****************************/
#define INVENTORY_BAD_HEAD_NUMBER       (INVENTORY_STS + 0x0030)
#define INVENTORY_BAD_HEAD_NUMBER_M     "Bad head number used (ltx/inventory)"

/*****************************/
/* Board handle problems     */
/*****************************/
#define INVENTORY_BAD_BOARD_HANDLE      (INVENTORY_STS + 0x0040)
#define INVENTORY_BAD_BOARD_HANDLE_M    "Bad board handle used (ltx/inventory)"

/*****************************/
/* Miscellaneous problems    */
/*****************************/
#define INVENTORY_ALLOCATION_ERROR      (INVENTORY_STS + 0x0050)
#define INVENTORY_ALLOCATION_ERROR_M    "Inventory structure not allocated (ltx/inventory)"

#define INVENTORY_GET_BOARDS_ALL_TAKES_NO_OTHER_ARGS   (INVENTORY_STS + 0x0051)
#define INVENTORY_GET_BOARDS_ALL_TAKES_NO_OTHER_ARGS_M \
               "This function used with \"all\" takes no other arguments (ltx/inventory)"

#define INVENTORY_TC_MEMORY_ALLOC_FAILED    (INVENTORY_STS + 0x0052)
#define INVENTORY_TC_MEMORY_ALLOC_FAILED_M  \
               "TC memory allocation failed (ltx/inventory)"

#define INVENTORY_BAD_LEVEL_NUMBER          (INVENTORY_STS + 0x0053)
#define INVENTORY_BAD_LEVEL_NUMBER_M        "Bad level number (ltx/inventory)"

#define INVENTORY_BAD_REBUILD     (INVENTORY_STS + 0x0054)
#define INVENTORY_BAD_REBUILD_M   "Bad inventory rebuild - reboot tester (ltx/inventory)"

#define INVENTORY_BAD_FAULT_MODE    (INVENTORY_STS + 0x0055)
#define INVENTORY_BAD_FAULT_MODE_M  "Bad 3rd argument to iu_present (ltx/inventory)"

#define INVENTORY_IU_NOT_PRESENT    (INVENTORY_STS + 0x0056)
#define INVENTORY_IU_NOT_PRESENT_M  "IU not present (ltx/inventory)"

#define INVENTORY_NOT_A_UTH_BOARD   (INVENTORY_STS + 0x0057)
#define INVENTORY_NOT_A_UTH_BOARD_M "IU is not a user testhead board (ltx/inventory)"

#define INVENTORY_SCM_NOT_PRESENT    (INVENTORY_STS + 0x0060)
#define INVENTORY_SCM_NOT_PRESENT_M  "SCM/SA not present (ltx/inventory)"

#define INVENTORY_SCM_FILE_NOT_PRESENT    (INVENTORY_STS + 0x0061)
#define INVENTORY_SCM_FILE_NOT_PRESENT_M  "scm_inventory file not present (ltx/inventory)"

#define INVENTORY_SCM_FILE_BAD    (INVENTORY_STS + 0x0062)
#define INVENTORY_SCM_FILE_BAD_M  "scm_inventory file bad format (ltx/inventory)"

               
#endif /* INV_STS_H */
