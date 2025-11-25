/*
 *             Copyright 1987, LTX Corporation, Westwood, MA
 *
 *  spec_error.h header file for microcoder asssembler
 *
 *  Revision:   
 *              95-06-01    rtp ansified and moved to dev_tools
 *              10-Aug-87   Ross Created
 */


#define     SPEC_BASE               0x300
#define     SPEC_ALREADY_LOADED     SPEC_BASE + 4
#define     SIZE_N_TIMES            SPEC_BASE + 5
#define     MACHINE_SIZE            SPEC_BASE + 6
#define     CLASSES_N_TIMES         SPEC_BASE + 7
#define     COM_N_TIMES             SPEC_BASE + 8
#define     MAJOR_N_TIMES           SPEC_BASE + 9
#define     MINOR_N_TIMES           SPEC_BASE + 10
#define     GEN_N_TIMES             SPEC_BASE + 11
#define     DEFAULT_N_TIMES         SPEC_BASE + 12
#define     MISS_RULE_NAME          SPEC_BASE + 14
#define     MISS_GEN_RULE_NAME      SPEC_BASE + 15
#define     UNKNOWN_IN_RULE         SPEC_BASE + 18
#define     UNBALANCED_LIST         SPEC_BASE + 19
#define     UNKNOWN_CLASS_IN_COM    SPEC_BASE + 20
#define     MISS_NAME               SPEC_BASE + 21
#define     RULE_ALREADY_DEFINED    SPEC_BASE + 22
#define     DUPLICATE_CLASS         SPEC_BASE + 23
#define     SCONS_NOT_FOUND         SPEC_BASE + 24
#define     BAD_LC_INCR             SPEC_BASE + 25
#define     ADDRESS_MODE_SIZE       SPEC_BASE + 26
#define     MAX_FIELD_SIZE          SPEC_BASE + 27
#define     ADDR_FLD_OFFSET         SPEC_BASE + 28
