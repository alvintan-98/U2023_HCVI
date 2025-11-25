/* led_errors.h - constants for debugger error messages.
 */
/* 
 *          Copyright 1988, LTX Corporation
 */
/*  Revision:      
 *              95-06-19    jfs     added TB_NO_END_BODY for spr6664
 *              12-14-93    alski   added errors for new desc_rtn, lst_locals,
 *                                  and set commands.
 *              11-15-93    alski   added errors for the new popup menu syntax
 *              03-24-93    jhp     added errors for loading dsp 56k code
 *              09-10-92    alb     spr 3117: added WHOLE_ARRAY_PRESENT 
 *              09-21-91    JHP     Added NOT_A_PATTERN
 *              08-01-90    JHP     added NO_IMMED_EXEC
 *              06-06-90    Ken     Added Generic error message
 *              02-06-90    Ken     Added new errors to go with the get vector command
 *              18-Oct-88   NDG     - Added CANT_DEL_FILE
 *              05-Oct-88   JTM     - Added error messages for env command
 *              06/20/88    JRH     - add the plotter to status display.
 */

#define CMD_OK                  0
#define NOT_STARTUP             1 
#define UNKNOWN_CMD             2 
#define BAD_TOKEN               3
#define NO_BRKPOINT             4
#define NOBRK_ERROR             5 
#define NOBRK_STMT              6
#define LOAD_FAILED             7 
#define RUN_FAILED              8 
#define LOAD_PROC_FAILED        9
#define UNDEC_SYM              10
#define NO_VAL_SYM             11
#define NO_GRP                 12
#define INVALID_VAR            13
#define INVALID_GRP            14
#define WRONG_CLASS            15
#define INCORRECT_TYPE         16 
#define LOAD_DATA_FAILED       17
#define BAD_TRAP_LOC           18      /* internal error: bad trap location */ 
#define NO_CODE                19 
#define BAD_EXAM_DATA          20
#define BAD_SET_DATA           21
#define BAD_FORMAT             22
#define BAD_FW                 23
#define BAD_DP                 24
#define UNKNOWN_TOK            25
#define UNEXP_END              26
#define CANT_STEP              27
#define NO_BRKPT               28
#define DUP_GRP                29
#define BASE_NOT_ALLOWED       30
#define DP_NOT_ALLOWED         31
#define UNKNOWN_SW             32
#define RESET_FAILED           33 
#define NOT_EXEC_STMT          34 
#define INSIDE_FOR             35
#define NOT_AN_ARRAY           36
#define NO_RT_BRKT             37
#define BAD_INDEX              38
#define EXCESS_DIMS            39 
#define NOT_IMMED_STMT         40 
#define IMMED_ERROR            41 
#define NO_EXEC_PTR            42
#define REDUN_SHOW             43
#define BAD_DIM                44 
#define DP_WARN                45 
#define DSEG_FULL              46 
#define NO_ON_START            47 
#define TB_FAILED              48
#define UNK_TYP                49 
#define TB_NO_CALLER           50 
#define NO_TB                  51
#define VOOR                   52
#define BAD_LOC_HD_PTR         53
#define NO_CNTXT               54
#define UNDF_VAR               55 
#define PROC_NOT_ON_TB         56 
#define EXEC_NOT_ON_TB         57 
#define ADJUST_FP_FAILED       58 
#define ADJUST_RP_FAILED       59
#define STR_2BIG               60 
#define CANT_DEL_BAK           61 
#define CANT_RENAME_TOBAK      62 
#define CANT_OPEN_OUTPUT       63
#define NOT_APROC              64     
#define NO_SUCH_SUBR           65 
#define CANT_START_HERE        66 
#define NO_ON_LOAD             67 
#define IMMED_NOT_ACTIVE       68 
#define LOAD_CLSTAB_FAILED     69 
#define LOAD_DLOG_FAILED       70 
#define BAD_VTI_FILE           71
#define BAD_PRINTER            72
#define UNKNOWN_PRINTER        73
#define ERROR_MSG              74
#define DEBUG_ONLY             75
#define BAD_PROC_NUM           76
#define NOT_A_MODULE           77
#define CANT_OPEN_INPUT        78
#define INVALID_NAME           79
#define INVALID_MODULE_NAME    80        
#define NO_WRT_ACCESS          81
#define READONLY_MODULE        82
#define EQUAL_EXPECTED         83
#define BAD_UNIT               84
#define UNIT_NOT_ALLOWED       85
#define SET_ERROR              86
#define FORMAT_MISMATCH        87
#define GRP_LIMIT              88
#define SD_TEXT_ONLY           89
#define SD_PLOT_ONLY           90
#define SD_PLOT_LIMIT          91
#define SD_ARRAY_ONLY          92
#define ROUTINE_NOT_IN_CHAIN   93
#define NO_ENVIRONMENT         94
#define TOP_LEVEL_ROUTINE      95      
#define ACTIVE_ROUTINE         96  
#define CANT_DEL_FILE          97 
#define UDM_ERROR_MSG          98
#define UDM_WARNING_MSG        99
#define MAKE_IMAGE_ERROR_WARN 100
#define NO_CPM_PATTERN        101
#define NO_DPM_PATTERN        102
#define VECTOR_NOT_FOUND      103
#define NO_PATTERN_AT_ADR     104
#define GENERIC_ERROR         105
#define NO_IMMED_EXEC         106 
#define NOT_A_PATTERN         107
#define WHOLE_ARRAY_PRESENT   108 
#define CANT_READ_DSP_CODE    109 
#define CANT_LOAD_DSP_CODE    110
#define POPUP_NOT_DEFINED     111
#define POPUP_REQUIRES_NAME   112
#define REQUIRES_RTN          113
#define TB_NO_END_BODY        114
#define NO_EV_EXEC_ABORT      115
#define NOT_RUNNING           116
#define WRONG_TMETHOD_MOD     117
#define VAR_NOT_DEFINED       118
#define MUST_BE_IN_TMETHOD_MOD  119
#define LOAD_TMETHOD_MOD_FAILED 120
#define INTERNAL_ERROR        121
#define CANT_REF_TMETHOD      122
#define SHORT_OUT_OF_RANGE    123
#define WORD_OUT_OF_RANGE     124
#define XLT_OUTPUT_FILE_EXISTS 125
