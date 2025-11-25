/*******************************************************************************
 *             Copyright 2002, LTX Corporation, Westwood, MA
 *
 * Author: Yufeng Xiong
 * inv_comm_defs.h  --  
 * 
 *******************************************************************************
 */

#ifndef INV_COMM_DEFS_H
#define INV_COMM_DEFS_H

/* Global inventory literals */
#define ALL_BOARDS  "all"  /* don't change this.  It allows one 
                            * to specify that all the boards in the tester
                            * are to be returned */

#define ALL_FILTERS ""     /* don't change this.  It allows one 
                            * to skip the filter field if one prefers
                            * and returns all the boards */

#define UTH_FILTER         "user" /* The filter string for user cards */
#define UTH_PREFIX         "uth_"
#define IU_PRESENT_FAULT   "fault"
#define IU_PRESENT_WARN    "warning"
#define IU_PRESENT_SILENT  "silent"
#define EXTM_PREFIX         "extm_"

#define MAX_NAME_FILTER_LEN     256
#define MAX_LINE_LENGTH         256
#define BIG_CUT_STRING          "_BC_"
#define BOARD_NOT_FOUND         0xFF
#define CHARS_IN_REV            2
#define SERIAL_MASK             0x00FFFFFFL
#define SERIAL_SHIFT            24
#define DAY_MASK                ( BIT0  | BIT1 | BIT2 | BIT3 | BIT4 )
#define MONTH_MASK              ( BIT5 | BIT6 | BIT7 | BIT8 )
#define MONTH_SHIFT              5
#define YEAR_SHIFT               9
#define YEAR_SINCE               1980
#define WORD_MASK                0xFFFF
#define INV_UNKNOWN_BOARD        "UNKNOWN_BOARD"

#define IU_DATA_FILE       "user_data/utl_iu_data"        /* <TESTER_DIR>/user_data/utl_iu_data */
#define IU_ALL_OUTPUT      "user_data/.utl_iu_all_output" /* <TESTER_DIR>/user_data/utl_iu_data */
#define EXTM_INV_RULES     "extm_inventory.rules"
#define EXTM_NAME_FILTER_BIN   "extm_name_filter_bin"
#define PWRUP_ERR_FILE     "user_data/.pwrup_errors"

/*IU data dump headers */

//	SPR	127768 - remove Head field from About This Tester along with making slot and channel changes
//
#if 0
#define IU_DATA_HEADER "IU                        Head       Chan      \n==                        ====       ====      \n"
#define IU_DATA_FORMAT "%-25.25s %-10d "
#else
#define IU_DATA_HEADER "IU                        Channels \n==                        ======== \n"
#define IU_DATA_FORMAT "%-25.25s "
#endif
/*
 * Local Variables:
 * c-file-style: "envision"
 * End:
 *
 */
#endif

