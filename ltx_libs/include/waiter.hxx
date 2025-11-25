#ifdef CLASS_DOC

NAME
    WAITER          - provides timed delays

BASE CLASS
    NONE

SYNOPSIS
        WAITER (LCOUNT seconds = 0, LCOUNT microseconds = 0,
                            STS &sts )
DATA STRUCTURES
    struct timeval ( <sys/time.h> )

SYNOPSIS
    Uses select with NULL arguments to create a delay specified in seconds and microseconds.

METHODS

       WAITER (LCOUNT seconds = 0, LCOUNT microseconds = 0,
                           STS &sts )

        creates an instance of waiter with the time out set to the values of the arguments

    VOID  wait (LCOUNT seconds, LCOUNT microseconds)

        establishes a delay of 'seconds' seconds plus 'microseconds' microseconds

    VOID wait (VOID)

        establishes a delay determined by the values of the arguments to the constructor 

EXAMPLES 

    create a 50 millisecond delay:
    WAITER timeout (0, 50000);
    timeout.wait();

    create a 50 millisecond delay:
    WAITER timeout;
    timeout.wait (0,50000);

SEE ALSO

    man 2 select
          
REVISION HISTORY

    9/23/92     alb         - Created

#endif //CLASS_DOC

#ifndef WAITER_HXX
#define WAITER_HXX

#include <sys/time.h>
#include "include/ltx_std.h"

class WAITER
    {
    struct timeval *timeout;

    public:

    /**/ WAITER (LCOUNT seconds = 0, LCOUNT microseconds = 0);

    /**/ ~WAITER (VOID);

    VOID wait (LCOUNT seconds, LCOUNT microseconds); 

    VOID wait (VOID);

    };

#endif // WAITER_HXX








