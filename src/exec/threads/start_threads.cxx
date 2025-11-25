//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// start_threads.cxx  --  
//
// This file has the starting point functions to setup the process for
// a MT enviroment.
//////////////////////////////////////////////////////////////////////

#include <cstdint>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <errno.h>
#include <pthread.h>
#include <rtm.hxx>
#include "thread_common.hxx"


// Globals
ThreadInfo thread_info[NUM_TINDEXS];
pthread_args *thread_args = NULL;

// Thread IDs
pthread_t top_tid;    // Main entry point (main() function) thread id 
                      // - the monitor
pthread_t sig_tid;    // Asynchronous signal handler thread id
pthread_t exec_tid;   // Runtime execution thread id - a new id per program load
pthread_t ppu_tid;    // Partial powerup thread id
pthread_t crash_tid;  // Let the default init happen (on SUN, should be 0)
pthread_t old_exec_tid;  // The tid of the previous exec thread

// This is the main program, which should be called by main()->ltx_main(), 
// the main purpose of this function (the main program thread) is to start 
// the main functional thread and monitor it
// Question: should I worry about signals here? (maybe mask all signals?) - yes



/*                                                              
* configure_evtc_thread_stack_attr                                                        
*/
void configure_evtc_thread_stack_attr(const char *thread_class, pthread_attr_t *attrPtr, size_t default_size)
{
    char envvar_name[128] ;
    const char *env_var_value ;
    size_t value ;
    int err ;

    /*                                                              
    * initialize thread attribute structure                                                                
    */
    pthread_attr_init(attrPtr) ;

    /*                                                              
    * thread's stack size
    *                                                                
    */
    snprintf(envvar_name, sizeof(envvar_name), "LTX_EVTC_%s_THREAD_STACK_SIZE", thread_class) ;

    env_var_value = getenv(envvar_name) ;
    
    if( env_var_value == NULL ) {
        err = pthread_attr_setstacksize(attrPtr, default_size) ;
        if( err != 0 )
            throw "pthread_attr_setstacksize failed" ;
    }
    else 
        thread_log_event("Getting Thread Stack Configuration value %s=%s\n", 
                         envvar_name, env_var_value) ;

    if( env_var_value && (value = atol(env_var_value)) > 0 ) {
        
        err = pthread_attr_setstacksize(attrPtr, value) ;
        if( err != 0 ) 
            throw "pthread_attr_setstacksize failed" ;
    }
    /*                                                              
    * thread's guard page
    *                                                               
    */
    snprintf(envvar_name, sizeof(envvar_name), "LTX_EVTC_%s_THREAD_GUARD_SIZE", thread_class) ;

    env_var_value = getenv(envvar_name) ;
    if( env_var_value )
        thread_log_event("Getting Thread Stack Configuration value %s=%s\n", 
                         envvar_name, env_var_value) ;

    if( env_var_value && (value = atol(env_var_value)) > 0 ) { 
        thread_log_event("Getting Thread Stack Configuration value %s=%s\n", 
                         envvar_name, env_var_value) ;
       err = pthread_attr_setguardsize(attrPtr, value) ;
       if( err != 0 )
           throw "pthread_attr_setguardsize failed" ; // TODO better exceptions/handling
    }
}


//
// Local Variables:
// c-file-style: "envision"
// End:
//
