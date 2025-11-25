static char TestWare_hxx_Sccs_Id[80] = "@(#) TestWare.hxx 1.5 11/29/12 14:31:28   c TI";

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TestWare.hxx                
        VERSION NO.     : 1.5
        FILE CREATED    : 11/29/12 14:31:28
        PREVIOUS DELTA  : 11/06/08 02:01:56
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TestWare.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TestWare.hxx                     ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First SCCS release of Fusion stdprog ***/
/***        1.2     04/27/00    Make SCCS char unique                ***/
/***  dvo   1.3     09/13/01    Add support for FT TestWare interface***/
/***  dvo   1.4     11/05/08    Add support to read DataCheck message***/
/***  dvo   1.5     11/06/08    Move DataCheck fns to DataCheck.hxx  ***/
/***                                                                 ***/
/***********************************************************************/


/*****************************************************************************************

  Module : TestWare.hxx
  Purpose: Include file with TestWare specific information

 *****************************************************************************************/



#define FILEMASK  0666
const int   BUFSIZE = 256;
const char* TestWareInput       = "/tmp/tester_out";
const char* TestWareOutput      = "/tmp/tester_in";
const char* TestWareInputHead2  = "/tmp/tester_out_2";
const char* TestWareOutputHead2 = "/tmp/tester_in_2";
const char* TWACInput           = "/tmp/actp_out";
const char* TWACOutput          = "/tmp/actp_in";
const char* TWACInputHead2      = "/tmp/actp_out_2";
const char* TWACOutputHead2     = "/tmp/actp_in_2";

char    hostnamestr[80] ;



