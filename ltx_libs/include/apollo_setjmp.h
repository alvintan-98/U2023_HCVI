/* 
 *  apollo_setjmp.h -- Prototype include file for prototypes
 *  missing from <setjmp.h>
 *
 *  Revision History:      
 *  
 *  11-08-91    REC     Changed type of longjmp from int to void to match the
 *                          prototype in /usr/apollo/include/CC/bsd4.3/setjmp.h
 *  11/06/91    Ruth    Created
 *  
 */
#ifndef APOLLO_SETJMP_H
#define APOLLO_SETJMP_H
           
/* assumes <setjmp.h>
*/     
#include <util/ltx_trans_path.h>
#include <setjmp.h>

#ifdef _LTX_CXX
extern "C" 
    {
#endif

#ifndef EXCLUDE_PROTOTYPES

#ifdef _LTX_PROTOTYPES
extern int setjmp(jmp_buf);
extern void longjmp(jmp_buf, int);

#else

extern int setjmp();
extern void longjmp();

#endif /* _LTX_PROTOTYPES */

#endif /* EXCLUDE_PROTOTYPES */

#ifdef _LTX_CXX
    }
#endif

#endif

