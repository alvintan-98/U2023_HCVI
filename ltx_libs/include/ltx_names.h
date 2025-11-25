/* ltx_names.h  - contains default pathnames for ltx software
 */
/* 
 *          Copyright 1985 - 1988, LTX Corporation
 */
/*  Revision History:
 *      15-May-98  pjo      Added LED_BROWSER_FILE
 *      20-Sep-95  alam     Added RCL_DPLOT
 *      01-09-95   bkd      Added MAX_SIM_NAME definition.
 *      20-Sep-94  alb      Changed value of LTX_DEFAULT_UICPATH, added
 *                          LED_STARTUP_FILE and LED_SHUTDOWN_FILE
 *      05-10-94   alski    Lowercased the RCL tool names and also added some
 *                          of the X property names that will be used to set
 *                          the desktop environment (i.e. LTX_TESTER).
 *      04-29-94   JEC      Added SYSTEM_DIR, USER_DATA_DIR 
 *      04-19-94   wendy    RCL_TIF should be tif not TIF
 *      03-28-94   alski    added the RCL tool names.
 *      03/11/94   alb      added  UIC_PATH_ENV and LTX_DEFAULT_UICPATH
 *      11/1/03    alb      added EDITOR_PID
 *      09/09/93   sherryl  add #define LTX_HELP_CEX
 *      09/18/92   blk      added #define LTX_SYNTAX_HELP "/ltx/help/syntax"
 *      11/19/91   Wendy	ANSI Task Force
 *      11/26/88    Dick    - replaced DEF_PRINTER with DEFAULT_PRINTER
 */

#ifndef LTX_NAMES_H 
#define LTX_NAMES_H 

#include <util/ltx_trans_path.h>
                    
#ifdef _LTX_CXX
extern "C" 
    {
#endif



/* 
 *  RCL Tool Names
 */
#define RCL_DEBUGGER        "led"
#define RCL_LWF             "lwf"
#define RCL_TIF             "tif"
#define RCL_PLOTTER         "plot"
#define RCL_DPLOT           "dplot"
		
extern char *DEFAULT_TESTER;
#define SIMULATOR           "sim"
extern char *LTX_TESTERS;
#define MAX_SIM_NAME        (MAX_PNAME-sizeof(LTX_TESTERS)-1)
extern char *LTX_COM;
extern char *LTX_SYS; 
extern char *LTX_NODES;     
extern char *LTX_PRINTERS;     
extern char *LTX_FONTS;     
extern char *LTX_TP;           
extern char *LTX_DIAG;      
extern char *LTX_SITE;        
extern char *LTX_SERVICE;     
extern char *LTX_TWIZ;     
extern char *LTX_EXTM; 
#define SYSTEM_DIR          "/sys"
#define USER_DATA_DIR       "/user_data"

extern char *LTX_HELP;         
extern char *LTX_HELP_EDITOR;  
extern char *LTX_HELP_MINIBUG; 
extern char *LTX_HELP_SHELL;   
extern char *LTX_HELP_DGTERM; 
extern char *LTX_SYNTAX_HELP;  
extern char *LTX_HELP_CEX;    

#define OPERATOR_TP_FNAME   "operator_tp"
extern char *OPERATOR_TP_PNAME;
#define SUMMARY_FNAME       "summary"
extern char *SUMMARY_PNAME;    
                                                 
#define DEFAULT_PRINTER     "default_printer" 

#define EDITOR_PID          "/tmp/editorpid"

#define UIC_PATH_ENV        "LTX_UICPATH"
#define LTX_DEFAULT_UICPATH ".:~:/ltx/site:/ltx/defaults" 

#define LED_STARTUP_FILE   ".ledrc"
#define LED_SHUTDOWN_FILE  ".ledshutrc"
#define LED_BROWSER_FILE   "twiz/html/brow_sim.html"

#define EVX_PATH_TERM  "LTX-END-PATH"

#define SD_STARTUP_FILE    ".sdrc"

    /* Log file parameters (from dlog_server.hxx) */
extern const char * DLOG_MAIN_PNAME;

    /* From dp_sim.h*/
extern char *IGEN_SIMULATOR;

    /* From info.h*/
extern const char *LTX_FAST_HELP;
extern const char *LTX_TM_HELP; 
extern const char *LTX_KEYWORD_HELP;
extern const char *LTX_OPERATOR_HELP;
extern const char *LTX_BIF_HELP;

    /* pif file name (from pif.h)*/
extern const char *PIF_MAIN_PNAME;

    /* pifrc file (from pif.h) */
extern const char *DEFAULT_PIFRC_FILE;

    /* default tcif file names (from tcif.h) */
extern char *TCIF_MAIN_PNAME;
extern char *TCIF_SUNTC_PNAME;
extern char *TCIF_SIM_PNAME;
extern char *ENET_UCODE_NAME;

/* default tc file names (from tcif.h) */
extern char *TC_OP_PNAME;
extern char *TC_SUN_PNAME;
extern char *TC_SIM_PNAME;
extern char *FFP_PNAME; 
extern char *VP_PNAME; 
extern char *TC_BOOT_PNAME; 

    /* startup file names (from tcif.h)*/
extern char *SYS_PWR_UP_PNAME;
extern char *USER_PWR_UP_PNAME;
extern char *SYS_REBOOT_PNAME;
extern char *USER_REBOOT_PNAME;
 
extern const char *EXTM_LIBS[]; 
/*
 *  X Property Names (Desktop Environment)
 */
#define XPROP_TESTER         "LTX_TESTER"
#define XPROP_HEAD           "LTX_HEAD"
#define XPROP_PRINTER        "LTX_PRINTER"

#ifdef _LTX_CXX
    }
#endif

#endif



