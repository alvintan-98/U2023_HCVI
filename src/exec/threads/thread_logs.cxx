//////////////////////////////////////////////////////////////////////
//             Copyright 2003, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// thread_logs.cxx  --
//
// Implement log files for evtc to record any key events.
//////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdarg.h>
#include <assert.h>

#include "thread_common.hxx"
#include "include/util.h"
#include "mtplib/mtp_client.hxx"

char** thread_name = ( char** )CADThreadNames;   // Default to Cadence

// Get thread index.  Maps thread id to index.
int thread_index(pthread_t tid)
{
    if (pthread_equal(tid, top_tid))
        return TOP_TINDEX;
    else if (pthread_equal(tid, sig_tid))
        return SIG_TINDEX;
    else if (pthread_equal(tid, exec_tid))
        return EXEC_TINDEX;
    else if (pthread_equal(tid, ppu_tid))
        return PPU_TINDEX;
    else if (pthread_equal(tid, wait_tm_sims_tid))
        return WAIT_TM_SIMS_TINDEX;
    else
        {
        for (int tindex = 0; tindex < num_be_threads; tindex++)
           {
           if (pthread_equal(tid, thread_info[tindex].tid))
                return tindex;
           }
        }

    return TOP_TINDEX;  // Should never happen
}


// Each thread should call this function first to open its log file.  
// Function saves the log's file pointer in thread_info.
void thread_log_start()
{
/*??
    EVX_SESSION_TYPE evSessionType = MTP_Client::GetSessionType();
    
    // Has been moved to /vobs/src/primitives/thread_name.cxx
    if (evSessionType == EVX_UNISON_SESSION_TYPE)
        thread_name = ( char** )UTLThreadNames;
    else if (evSessionType == EVX_NO_SESSION_TYPE)
        thread_name = ( char** )CADThreadNames;
        
    pthread_t tid    = pthread_self();
    int       tindex = thread_index(tid);
    char      *tname = thread_name[tindex];

    FILE *fp = thread_info[tindex].fp;
    if (!fp)
    {
        char logname[1024] = "";
        sprintf(logname, "%s/%s/log/%s.log", LTX_TESTERS, sim_tester_name, tname);
        fp = openLog(logname); // openLog makes a backup file if current log too big

        // Set file to be non-buffered, so log message will appear in file immediately
        if (fp)
            {
            setbuf(fp, NULL);
            thread_info[tindex].fp = fp;
            }
    }

    if (fp)
    {
        // Add a header to each session (time and build info)
        Calendar cal;

        thread_log_event("\n------------------------------------------------------\n");
        thread_log_event("evtc thread - %s\n%s", 
                         tindex_to_short_name(tindex), buildInfo());
        thread_log_event("Current Time: %d:%d.%d, Date: %d/%d/%d\n", 
                         cal.get_hour(), cal.get_minute(), cal.get_second(), 
                         cal.get_month(), cal.get_day(), cal.get_year());
    }
*/
}


void thread_debug_log_event(const char *format, ...)
{
  // Exit if we're not in thread debugging mode.
  if(!debug_threads)
    return;

  int tindex = thread_index(pthread_self());
  
  FILE *fp = thread_info[tindex].fp;
  if (!fp)
    {
      thread_log_start(); //if this is not called first before log event, call it
      fp = thread_info[tindex].fp;
      if (!fp)
        return;
    }
  
  //add time information to the event
  char tstr[20] = "";
  time_str(tstr);
  fprintf(fp, "%s [Dbg] ", tstr);
  
  //the event message
  va_list args;
  va_start(args, format);
  vfprintf(fp, format, args);
  va_end(args);
}

void thread_log_event(const char *format, ...)
{
    int tindex = thread_index(pthread_self());

    FILE *fp = thread_info[tindex].fp;
    if (!fp)
    {
        thread_log_start(); //if this is not called first before log event, call it
        fp = thread_info[tindex].fp;
        if (!fp)
            return;
    }

    //add time information to the event
    char tstr[20] = "";
    time_str(tstr);
    fprintf(fp, "%s ", tstr);

    //the event message
    va_list args;
    va_start(args, format);
    vfprintf(fp, format, args);
    va_end(args);
}


void thread_log_print_event(const char *format, ...)
{
    int tindex = thread_index(pthread_self());

    FILE *fp = thread_info[tindex].fp;
    if (!fp)
    {
        thread_log_start(); //if this is not called first before log event, call it
        fp = thread_info[tindex].fp;
        if (!fp)
            return;
    }

    //add time information to the event
    char tstr[20] = "";
    time_str(tstr);
    fprintf(fp, "%s ", tstr); //add a space after the time stamp

    //the event message
    va_list args;
    va_start(args, format);
    vfprintf(fp, format, args); //log to file
#ifdef DEBUG    /* block prints to console unless a debug build */
    vprintf(format, args); //print to stdout
#endif
    va_end(args);
}


// Close thread log file.  On process terminate, all open files
// are implicitly closed, so we do not really need to call this function.
void thread_log_close()
{
    int tindex = thread_index(pthread_self());
    if (thread_info[tindex].fp)
    {
        fclose(thread_info[tindex].fp);
        thread_info[tindex].fp = NULL;
    }
}


