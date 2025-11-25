/*  test_sts.cxx - simple test for the status class 
 * 
 *  Copyright 1990-1991, LTX Corporation, Westwood, MA 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *
 *  07/11/96    jtao    Added #ifdef apollo codes and fixed compiler warning in fprintf.
 *  12/03/90    JHP     Added tests for apollo status codes
 *  11/01/90    JHP     Created
 */

#include <util/ltx_trans_path.h>
#include <stdio.h>  
#include <string.h>

#include "include/ltx_std.h"
#include "include/sts.hxx" 
#include "include/status.h"
 
INT         errcnt = 0;
STS_CODE    action_code;
TEXT        action_msg[1024];

// 
// Forward Declarations 
//
VOID check_sts (STS &sts, STS_CODE code, TEXT *msg);
VOID action (STS_CODE, TEXT *); 

/*-h-   VOID main () 
 * 
 *      main simply creates and calls a few status objects to test various 
 *      capabilities.  STS_DIE is not tested because there is no easy way 
 *      to catch the result. 
 */  
 
int main() 
{ 
    STS     sts(STS_MSG);         
    FILE    *fp;
    STS     *stsp;
 
  //check constructor
    check_sts (sts, STS_OK, "");

  //check normal error call
    sts.error (STS_BAD_STS, "test %s %d", "message", 1); 
    check_sts (sts, STS_BAD_STS, "test message 1");
 
  //check copy constructor 
    stsp = new STS (sts); 
    check_sts (*stsp, STS_BAD_STS, "test message 1");
    
  //check unix error
    fp = fopen ("***", "r");
    sts.error (UNIX_STS, "Opening %s", "***"); 
    check_sts (sts, UNIX_STS | 2, "Unix Error: Opening ***: No such file or directory");
  
    STS act_sts(STS_MSG, action);   

  //check normal error call
    action_code = STS_BAD_STS; 
    strcpy (action_msg, "test message 1");
    act_sts.error (STS_BAD_STS, "test %s %d", "message", 1); 
    
  //check copy constructor with action routine 
    stsp = new STS (act_sts); 
    stsp->error (STS_BAD_STS, "test %s %d", "message", 1);

  //check unix error
    fp = fopen ("***", "r");
    action_code = UNIX_STS | 2; 
    strcpy (action_msg, "Unix Error: Opening ***: No such file or directory");
    act_sts.error (UNIX_STS, "Opening %s", "***"); 
 
  //print out error count
    fprintf (stdout, "%d Errors in test_sts\n", errcnt);

} 
 
/*-h-   VOID check_sts (sts, code, msg) 
 * 
 *      STS         &sts        - status object 
 *      STS_CODE    code        - expected code 
 *      TEXT        *msg        - expected msg 
 * 
 *      check_sts compares the passed code and msg to the one in sts.  It prints 
 *      an errors to standard out 
 */ 
 
VOID check_sts (STS &sts, STS_CODE code, TEXT *msg) 
{ 
    if (strcmp (sts.msg(), msg)) 
        {
        fprintf (stderr, "ERROR: expected msg %s, found msg %s\n", msg, sts.msg());
        errcnt++; 
        }
    if (sts.code() != code) 
        {
        fprintf (stderr, "ERROR: expected code %08lX, found code %08lX\n", code, sts.code());
        errcnt++;
        } 
    if (code && sts.ok()) 
        {
        fprintf (stderr, "ERROR: expected !sts.ok(), found sts.ok()\n"); 
        errcnt++; 
        }
    if (!code && !sts.ok()) 
        {
        fprintf (stderr, "ERROR: expected sts.ok(), found !sts.ok()\n"); 
        errcnt++; 
        }
    

}     
 
/*-h-   VOID action (code, msg) 
 * 
 *      STS_CODE        code        - status code 
 *      TEXT            *msg        - error message 
 * 
 *      The action routine is called when a status error occurs and action() 
 *      has been set up as the action routine.  It looks at the globals 
 *      action_code and action_msg to make sure it has been called with the 
 *      correct parameters 
 */ 
 
VOID action (STS_CODE code, TEXT *msg)
{ 
    if (strcmp (action_msg, msg)) 
        {
        fprintf (stderr, "ERROR: expected msg %s, found msg %s\n", action_msg, msg);
        errcnt++; 
        }
    if (action_code != code) 
        {
        fprintf (stderr, "ERROR: expected code %08lX, found code %08lX\n", action_code, code);
        errcnt++;
        } 
}
