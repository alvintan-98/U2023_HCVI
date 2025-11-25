 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : siginfo_data.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:35
        PREVIOUS DELTA  : 05/30/06 15:58:49
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.siginfo_data.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  siginfo_data.hxx                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  dvo   1.1     02/19/04    First release of siginfo_data.hxx    ***/
/***  dvo   1.2     05/30/06    Update for Linux                     ***/
/***                                                                 ***/
/***********************************************************************/


#ifdef LINUX
#include <csignal>
#else
#include <siginfo.h> // for siginfo
#endif

const char* siginfo_cause_str(siginfo* si, const char* dflt_val = "");
