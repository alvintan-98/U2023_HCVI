#ifndef EV_CRITICAL_REGION_HXX
#define EV_CRITICAL_REGION_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: ev_criticalRegion.hxx

	Created: Ivy Chow    March 6, 1991 

	Purpose: This object provides a critical region for the software
                 which doesn't want to be reset within a small perion of time.	
                 If a reset command comes in during the critical region,
                 the object will do reset operation after the critical region
                 has finished.

	Limitations & Side effects:

	Coding and Maintenance Information:

            Some restrictions on the critical region:
               1. The critical region should be small and fast.
               2. Avoid calling system calls in the critical region.
               3. Although critical region can be nested, NEVER call
                  ev_CriticalRegion(EV_CRITICAL_INIT,0) inside your
                  critical region. This will cause segmentation fault.
               4. Do not use signal handler to be your exit code inside
                  the critical region. It would not exit.
               5. NEVER put any critical region inside the function
                  exit_func(). This will generate an infinit loop.

	History:


 ***************************************************************************/

#include <stdio.h>
#include <tr_typedefs.h>

enum EV_CRITICAL_ENUM {
   EV_CRITICAL_INIT,
   EV_CRITICAL_RESET
};
 
typedef void (*EV_EXIT_FUNC)();

class ev_CriticalRegion
{
    private:
       static boolean enter_flag;   // Entering the critical region
       static boolean reset_flag;   // signal handler's mail to criticalRegioners
       static int nest_level;           // critical regions can be nested
       static EV_EXIT_FUNC exit_func;   // exit function to be loaded by sig handler
       boolean reset_owner;         // This info is on stack, one per region

    public:

       ev_CriticalRegion()          // constructor for criticalRegioners
       {
           enter_flag = TRUE;        // yes, I am entering the critical region
           reset_owner = FALSE;      // I am not a signal handler
           nest_level++;             // I am one level deeper in the critical region
       }

       ev_CriticalRegion(EV_CRITICAL_ENUM intention,EV_EXIT_FUNC func) 
       {
           if (intention == EV_CRITICAL_INIT) {   // constructor for initializer
               reset_flag = FALSE;             // should be called only once per process
               enter_flag = FALSE;
               reset_owner = FALSE;
               nest_level = 0;
               exit_func = func;
           }
           else if (intention == EV_CRITICAL_RESET)  {  // constructor for sig handler
               reset_flag = TRUE;       // Tell critical regions to do reset in the distructor
               reset_owner = TRUE;      // I am a signal handler
               exit_func = func;
           }
    
       }

       ~ev_CriticalRegion()   // A distructor for all
       {
          if ((!reset_owner) && (!reset_flag) && (enter_flag))  {
                  if (--nest_level <= 0)  {
                      //fprintf(stderr,"nest level = 0\n");
                      enter_flag = FALSE;     // Tell signal handler ok to exit 
                      nest_level = 0;
                  }   // else not to do anything
                  //else    fprintf(stderr,"nest level = %d\n",nest_level);
          }
          else if ((!reset_owner) && (reset_flag) && (enter_flag)) {
                 if (--nest_level <= 0)  {
                     //fprintf(stderr,"Sees reset, exit\n");
                     exit_func();
                 }
                 //else   fprintf(stderr,"nest level = %d\n",nest_level);
          }
          else if ((reset_owner) && (!enter_flag))  {
					    //fprintf(stderr,"sig handler exit\n");
                 exit_func();
          }
          //else if ((reset_owner) && (enter_flag)) {
                // fprintf(stderr,"sig handler don't do exit\n");
          //}
       }
};    // End of ev_criticalRegion.hxx
#endif
