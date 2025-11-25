// test_waiter.cxx -- test for WAITER class

/* Revision History
 *
 *  9/23/92     alb     - Created
 */


/* Tests performed:
    o   wait duration established with constructor
    o   wait duration established with wait() method 

  Usage:
        test_waiter [ seconds [ microseconds] ]
*/


#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdlib.h>

#include "include/waiter.hxx" 
#include "include/timer.hxx"

#define SECONDS 0
#define MSECONDS 500000

int main (int argc, char **argv)

    { 

    WAITER waiter_default (SECONDS, MSECONDS);
    WAITER waiter_unsp;
    LCOUNT sec;
    LCOUNT usec; 
    TIMER timer;

    if (argc == 1)
        {
        printf ("waiting %0d seconds, %0d microseconds\n", SECONDS, MSECONDS);
        waiter_default.wait();
        }

    else if (argc == 2)
        { 
        sec = atoi (argv[1]);
        usec = 0;
        printf ("waiting %0d seconds, %0d microseconds\n", (int)sec, (int)usec);
        waiter_unsp.wait (sec, usec);
        }

    else if (argc == 3)
        {
        sec = atoi (argv[1]);
        usec = atoi (argv[2]);
        printf ("waiting %0d seconds, %0d microseconds\n", (int)sec, (int)usec);
        waiter_unsp.wait (sec, usec);
        }

    else
        {
        fprintf (stderr, "Usage: test_waiter [ seconds [ microseconds ] ]\n");
        exit (1);
        }

    printf ("timer reports %0f seconds\n", timer.interval().wall());

    }
    
 
        

    

    
