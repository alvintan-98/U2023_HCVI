
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : Options.hxx                
        VERSION NO.     : 1.4
        FILE CREATED    : 11/29/12 14:31:28
        PREVIOUS DELTA  : 01/15/01 20:48:50
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.Options.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  Options.hxx                      ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.0     04/27/00    First release of Options.hxx         ***/
/***  dvo   1.1     10/07/00    Eliminate static char SCCS line      ***/
/***  dvo   1.2     01/14/01    Delete NO_FLUSH_SERIAL line (was     ***/
/***                            for pre-10.4 issues), and add        ***/
/***                            DFLT_STATS_FORMAT_STR                ***/
/***  dvo   1.3     01/15/01    Delete DFLT_PRINT_STATS, we always   ***/
/***                            want it                              ***/
/***                                                                 ***/
/***********************************************************************/


// This file is for setting specific options for customers etc.

#define	_EIM_NAME_							"TIHandler"
#define OPT_DFLT_CFG_FILE_NAME              "/u/TI_apps/enVision/handler/handler.cfg"
#define OPT_DFLT_COMM_FAIL_LOG_FILE_NAME    "/opt/ltx.local/TI_apps/handlercommfails"

const char DFLT_STATS_FORMAT_STR[] = "TestUTT#=%5n. Bin=  BIN%02h. Data bin= %8s. Type=    TITestType. TT= %#6.3t Index Time= %#6.3i Avg Idx= %#6.3I.";
