// waiter.cxx  -- timed delays


/* Revision History
 *
 *  02-02-94    sherryl Reverted to version that compiles on HP and Domain/OS bsd4.3.
 *  9/23/92     alb         - Created
 *
 */


#include "include/waiter.hxx"

/*-h-     WAITER (seconds, microseconds)
 *      LCOUNT seconds      - number of seconds to wait (default 0)
 *      LCOUNT microseconds - number of additional microseconds to wait (default 0) 
 *
 *  Creates an instance of WAITER with delay as specified in the arguments.  If arguments
 *  are given, the wait method can be called with no arguments.
 */

WAITER::WAITER (LCOUNT seconds, LCOUNT microseconds)
        {
        timeout = new timeval;
        if (!timeout)
            {
            return;
            }
        timeout->tv_sec = seconds;
        timeout->tv_usec = microseconds;
        }  

/*-h-  VOID ~WAITER (VOID)
 */

WAITER::~WAITER (VOID)
    {
    delete timeout;
    }

