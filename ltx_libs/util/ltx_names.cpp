/*This file is to be build as part of util lib, it can be used by both cadence
 *and enVision code. It defines all commonly used LTX related constants as
 *global variables and any file want to refer to these constants should include
 *include/ltx_names.h
 */

#include "include/ltx_names.h"
#include "include/tm_types.h"
#include "include/extm.h"


/* From ltx_names.h*/
char *DEFAULT_TESTER    =   (char *) ltx_transform_path("/ltx/testers/sim");
char *LTX_TESTERS       =   (char *) ltx_transform_path("/ltx/testers");
char *LTX_COM           =   (char *) ltx_transform_path("/ltx/com");
char *LTX_SYS           =   (char *) ltx_transform_path("/ltx/sys");
char *LTX_NODES         =   (char *) ltx_transform_path("/ltx/nodes");
char *LTX_PRINTERS      =   (char *) ltx_transform_path("/ltx/printers");
char *LTX_FONTS         =   (char *) ltx_transform_path("/ltx/fonts");
char *LTX_TP            =   (char *) ltx_transform_path("/ltx/tp");
char *LTX_DIAG          =   (char *) ltx_transform_path("/ltx/diagnostics");
char *LTX_SITE          =   (char *) ltx_transform_path("/ltx/site");
char *LTX_SERVICE       =   (char *) ltx_transform_path("/ltx/service");
char *LTX_TWIZ          =   (char *) ltx_transform_path("/ltx/twiz");
char *LTX_HELP          =   (char *) ltx_transform_path("/ltx/help");
char *LTX_HELP_EDITOR   =   (char *) ltx_transform_path("/ltx/help/editor"); 
char *LTX_HELP_MINIBUG  =   (char *) ltx_transform_path("/ltx/help/minibug"); 
char *LTX_HELP_SHELL    =   (char *) ltx_transform_path("/ltx/help/ltx_shell");
char *LTX_HELP_DGTERM   =   (char *) ltx_transform_path("/ltx/help/dgterm");
char *LTX_SYNTAX_HELP   =   (char *) ltx_transform_path("/ltx/help/syntax");
char *LTX_HELP_CEX      =   (char *) ltx_transform_path("/ltx/help/cex");
char *OPERATOR_TP_PNAME =   (char *) ltx_transform_path("/ltx/tp/operator_tp");
char *SUMMARY_PNAME     =   (char *) ltx_transform_path("/ltx/com/summary");
char *LTX_EXTM          =   (char *) ltx_transform_path("/ltx/extm");

/* Log file parameters (from dlog_server.hxx) */
const char * DLOG_MAIN_PNAME = ltx_transform_path("/ltx/com/dlog_main");

/*From dp_sim.h*/
/** Select which igen simulator for spawning **/      
#ifdef DEBUG
char *IGEN_SIMULATOR = (char *) ltx_transform_path("/ltx/sys/igen.dbg.sim");
#else
char *IGEN_SIMULATOR = (char *) ltx_transform_path("/ltx/sys/igen.sim");
#endif

/* From info.h*/
const char *LTX_FAST_HELP     = ltx_transform_path("/ltx/help_links");
const char *LTX_TM_HELP       = ltx_transform_path("/ltx/help/test.modules");
const char *LTX_KEYWORD_HELP  = ltx_transform_path("/ltx/help/keywords");
const char *LTX_OPERATOR_HELP = ltx_transform_path("/ltx/help/operators/symbols");
const char *LTX_BIF_HELP      = ltx_transform_path("/ltx/help/builtin_functions");

/* pif file name (from pif.h) */
const char *PIF_MAIN_PNAME  =    ltx_transform_path("/ltx/com/pif");

/* pifrc file (from pif.h) */
const char *DEFAULT_PIFRC_FILE    =  ltx_transform_path("/ltx/site/pifrc");

/* default tcif file names (from tcif.h) */
char *TCIF_MAIN_PNAME   =  (char *) ltx_transform_path("/ltx/com/tcif_main") ;
char *TCIF_SUNTC_PNAME  =  (char *) ltx_transform_path("/ltx/com/tcif_suntc");
char *TCIF_SIM_PNAME    =  (char *) ltx_transform_path("/ltx/com/tcif_sim");
char *ENET_UCODE_NAME   =  (char *) ltx_transform_path("/ltx/sys/ucode.3c505");

/* default tc file names (from tcif.h) */
char *TC_OP_PNAME       =  (char *) ltx_transform_path("/ltx/sys/tc.blf");
char *TC_SUN_PNAME      =  (char *) ltx_transform_path("/ltx/com/tc_sun");
char *TC_SIM_PNAME      =  (char *) ltx_transform_path("/ltx/com/tc");
char *FFP_PNAME         =  (char *) ltx_transform_path("/ltx/sys/ffp.bin");
char *VP_PNAME          =  (char *) ltx_transform_path("/ltx/sys/vp.blf");
char *TC_BOOT_PNAME     =  (char *) ltx_transform_path("/ltx/sys/tcboot.blf");

/* startup file names (from tcif.h) */
char *SYS_PWR_UP_PNAME  =  (char *) ltx_transform_path("/ltx/sys/sys_pwr_up");
char *USER_PWR_UP_PNAME =  (char *) ltx_transform_path("/ltx/sys/user_pwr_up");
char *SYS_REBOOT_PNAME  =  (char *) ltx_transform_path("/ltx/sys/sys_reboot");
char *USER_REBOOT_PNAME =  (char *) ltx_transform_path("/ltx/sys/user_reboot");

const char *EXTM_LIBS[NUM_EXTM_DRIVERS]    = {LIB1_DIR,
                                              LIB2_DIR,
                                              LIB3_DIR,
                                              LIB4_DIR,  
                                              LIB5_DIR,
                                              LIB6_DIR,
                                              LIB7_DIR,
                                              LIB8_DIR,
                                              LIB9_DIR,
                                              LIB10_DIR,
                                              LIB11_DIR,
                                              LIB12_DIR,
                                              LIB13_DIR,
                                              LIB14_DIR,
                                              LIB15_DIR,
                                              LIB16_DIR,
                                              LIB17_DIR,
                                              LIB18_DIR,
                                              LIB19_DIR,
                                              LIB20_DIR, 
                                              LIB21_DIR,
                                              LIB22_DIR,
                                              LIB23_DIR,
                                              LIB24_DIR,
                                              LIB25_DIR,
                                              LIB26_DIR,
                                              LIB27_DIR,
                                              LIB28_DIR,
                                              LIB29_DIR,
                                              LIB30_DIR,
                                              LIB31_DIR,
                                              LIB32_DIR,
                                              LIB33_DIR,
                                              LIB34_DIR,
                                              LIB35_DIR,
                                              LIB36_DIR,
                                              LIB37_DIR,
                                              LIB38_DIR,
                                              LIB39_DIR,
                                              LIB40_DIR,
                                              LIB41_DIR,
                                              LIB42_DIR,
                                              LIB43_DIR,
                                              LIB44_DIR,
                                              LIB45_DIR,
                                              LIB46_DIR,
                                              LIB47_DIR,
                                              LIB48_DIR,
                                              LIB49_DIR,
                                              LIB50_DIR,
                                              LIB51_DIR,
                                              LIB52_DIR,
                                              LIB53_DIR,
                                              LIB54_DIR,
                                              LIB55_DIR,
                                              LIB56_DIR,
                                              LIB57_DIR,
                                              LIB58_DIR,
                                              LIB59_DIR,
                                              LIB60_DIR,
                                              LIB61_DIR,
                                              LIB62_DIR,
                                              LIB63_DIR,
                                              LIB64_DIR}; 
