/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1988, LTX Corporation, Westwood, MA.
 */
/*
 * TC_runtimes.c - The mandatory TC version of the on_?* routines. 
 *                 These routines specify what the TC has to do 
 *                 at each of the special events that happens in 
 *                 the lifetime of the program (on_load, on_start, 
 *                 etc).  They are called BEFORE any corresponding  
 *                 LTX2 routines are executed.
 * 
 *                 These routines are intended to support the other 
 *                 runtimes such as network variables or dlog.
 *
 * Revision History: 
 *  
 *  10-25-02    son     Alignment project: removed dlog-related calls, TCOS-related codes
 *  05-15-96    bkd     Added code to clear cntrl_q_sts_val during gen_fault().
 *  05-05-94    bkd     Removed "DSP_MSG reply" declaration from tc_on_load()
 *                          since it was unused and giving compiler warnings.
 *  03-30-94    bkd     Removed all references to netvar functions in tc_on_load() 
 *                          and tc_on_any_stop(), since we are no longer supporting 
 *                          netvar.
 *  11-16-91    FLB     Moved head to new file tc_muxing in order to better reduce 
 *                          the prototype coupling.
 *  11-12-91    FLB     Moved head here from tc_resources because it fits here better
 *                          and reduces the prototype coupling.
 *  10-21-91    FLB     Converted code to be ANSI compliant.
 *  05-21-91    FLB     Added check_heap to routine on_any_stop so that a head-stack
 *                          collision would be detected upon program completion.
 *  09-25-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
 *                          Added tc_dbg_macros.h to include list
 *  05-14-90    ALB     Moved the previous change back
 *  05-04-90    NDG+FLB Replaced dlog_init() in tc_on_load() with code to allocate and 
 *                          initialize the dlog state area. 
 *  12-06-89    ALB     Added include/fiofct.h, io.h, dlogfct.h
 *
 *  08-17-89    FLB     Changed tc_state to tp_state since a tc_state.h already exists 
 *                          in INTEG.
 *  07-20-89    FLB     Changed from using static variables to using the new tc_state
 *                          table.
 *  07-17-89    FLB     Changed from using send_cmd_dsp to using snd_cmd_dsp since
 *                          the routine has been changed.
 *  06-26-89    FLB     Changed from using head to Head_Set_Of(head) for all
 *                          communications with the dsp80 so that the head set would
 *                          be correct.
 *  06-23-89    FLB     Added include of file head_util.h since it is now required
 *                          by dsp_msg.h.
 */ 
#include <stdio.h> 
#include <string.h>
#include <stdarg.h>
#include <sys/shm.h> 


#include "include/tc_dbg_macros.h"

#include "include/tc_runtimes.ph"
#include "include/tc_setdbg.ph"
#include "include/pr_libs.hxx"

#include "include/extm_useable_func.h"
#include "include/util.h"
#include "evx_include/tc_globals.h"
#include "mtplib/tcid.hxx"


extm_TC_Globals *extm_globals_run;
extm_CX_Globals *extm_cx_globals;
static int     extm_shmid = -1;
static int     cx_shmid = -1;
extern INT extm_tcid;



/*-h- BOOL gen_fault (status, flags)
 *
 *      LWORD status ;      - status code
 *      LWORD flags ;       - fault flags
 * 
 *  This routine is called whenever a fault or trap is generated.
 *  It sets the appropriate error handling globals for the status
 *  code and flags specified, and returns a boolean indicating 
 *  whether the fault it currently masked.  (Currently all faults
 *  except i/o functions are not masked.)
 *
 *  If the status is a trap or an unmasked fault, a condition which
 *  stops the program, "intp_err" is set to the status and the
 *  return address for the interpreter, "retaddr", is set to the
 *  error handler in the interpreter, "errintp".  In addition,
 *  "errnum" is set to the status for all faults, masked and unmasked,
 *  and "io_errnum" is set to all i/o faults.
 *
 *  NOTE:  "intp_err" always reflects the FIRST fatal error and
 *         "errnum" reflects the LAST error.
 */
//Note: this is the global version of gen_fault that is designed to be called outside of
//a CadenceEngine object; each CadenceEngine object has a member function called gen_fault
//which is called from within the object itself (other member functions) - yufeng 02/01/2005
BOOL gen_fault(LWORD status, LWORD flags)
    {

    //if this function is called in a thread without any cadence engine
    //then it's not runtime (e.g. during pwrup, tc<-->tm communication
    //caused fault), deal with it separately
    if (!tc_glb_err)
        tc_glb_err = status;

    return (NO) ;
    }


/*-h- INT report_fault  (const char *filename, int line_num,
 *                       unsigned int status, 
 *                        const char *fmt, ...)
 *
 *      char  *filename ;     - naem of file that reported the fault
 *      int line_num ;        - line number where fault occurred
 *      LWORD status ;        - status code
 *      char *fmt ;           - The detailed message, with printf args
 *
 * 
 *  This routine is called whenever a report_fault is generated from an extm to 
 *  report detailed fault information
 *
 *  The information is kept in a shared memory segment so all processes may 
 *  access it
 *
 *  Returns TRUE if status info is stored in shared memory, otherwise it returns FALSE
 *
 */ 
/*(int, report_fault, (const char *filename, int line_num,
                      unsigned int status, 
                      const char *details, ...))  */

INT report_fault (const char *filename, int line_num,
                         unsigned int status, 
                         const char *fmt, ...)
    { 
        
    TEXT details[MAX_PNAME];
    va_list fap;   

    DEBUG_CODE( if (debug_printf) )
       DEBUG_CODE( pr (P_LOG,"> REPORT_FAULT:  status 0x%lx\n",status) ; )

    va_start (fap, fmt);
    vsprintf(details, fmt, fap);
    va_end (fap);

    /* Store EXTM details into shared mem extm globals */              
    if (extm_globals_run)
        {   
        extm_globals_run -> line_num = line_num;
        extm_globals_run -> status = status;
        strcpy (extm_globals_run -> details, details);
        strcpy (extm_globals_run -> filename, filename);

        DEBUG_CODE( if (debug_printf) )
            {
            DEBUG_CODE( pr (P_LOG,"Set up extm status globals (shared mem):\n"); )
            DEBUG_CODE( pr (P_LOG,"extm_globals_run->status= %lx\n", extm_globals_run->status); )
            DEBUG_CODE( pr (P_LOG,"extm_globals_run->line_num = %d\n", extm_globals_run->line_num);)
            DEBUG_CODE( pr (P_LOG,"extm_globals_run->filename= %s\n", extm_globals_run->filename); )
            DEBUG_CODE( pr (P_LOG,"extm_globals_run->details= %s\n", extm_globals_run->details);)
            }
        }
    else  
        {  
        DEBUG_CODE( if (debug_printf) )
            DEBUG_CODE( pr (P_LOG,"In report_fault, NO extm_globals_run exists! (shared mem):\n"); )
        return FALSE;  // No shared mem exists
        }

    return TRUE;
    }

  
 
 /*-h- static void create_extm_shm()
 *
 *    Creates the shared memory for accessing global EXTM status from report_fault.  
 */

void create_extm_shm()
{

/*
 *  create the shared memory
 */
    if (extm_tcid >= 0)
        {
        if (debug_printf) 
            pr (P_LOG,"TC: EXTM extm_tcid > 0 = %d (set_util_tcid) \n",extm_tcid); 
        extm_shmid = shmget (EVX_GET_KEY(extm_tcid,EXTM_STATUS_KEY_OFFSET),
                               sizeof(extm_TC_Globals), 0666 | IPC_CREAT);
        if (debug_printf) {
            if (extm_shmid < 0) {
                pr (P_LOG,"TC: Failed to create EXTM shared memory\n");
                } else {
                pr (P_LOG,"TC: EXTM shared memory identifier = %d\n", extm_shmid);
                } /* end if */
            } /* end if */
    /*
     *  attach to the shared memory
     */
        if (extm_shmid >= 0) {
            set_util_tcid (extm_tcid); /* setup util_tcid for extm status shared mem segment */
            extm_globals_run = (extm_TC_Globals *)shmat (extm_shmid, NULL, 0);
            if (extm_globals_run == (extm_TC_Globals *)(-1)) {
                if (debug_printf) pr (P_LOG,"TC: Failed to attach to EXTM shared memory\n");
                shmctl (extm_shmid, IPC_RMID, NULL);
                extm_shmid = -1;
                } /* end if */
            } /* end if */

        }  /*extm_tcid doesn't exist */
    else
        if (debug_printf) pr (P_LOG,"TC: EXTM extm_tcid doesn't exist:\n");

/*
 *  initialize
 */
    if (extm_shmid >= 0) {
    //if (debug_printf) pr (P_LOG,"TC: EXTM memory address = %#lx\n", (signed int)extm_globals_run);
    memset (extm_globals_run, 0, sizeof(extm_TC_Globals));
        }
}

/*-h- static void destroy_extm_shm()
 *
 *    Destroys the shared memory segment for extm status.
 */
void destroy_extm_shm()
{
    if (extm_shmid >= 0) {
        shmdt ((char *)extm_globals_run);
        shmctl (extm_shmid, IPC_RMID, NULL);
    }   

     DEBUG_CODE( if (debug_printf) )
        DEBUG_CODE( pr (P_LOG,"TC: Destroyed EXTM Status Shared memory\n") ; )

}

 /*-h- void create_cx_shm()
 *
 *    Creates the shared memory for accessing global EXTM status from report_fault.  
 */

void create_cx_shm()
{

/*
 *  create the shared memory
 */
    if (extm_tcid >= 0)
        {
        if (debug_printf) 
            pr (P_LOG,"TC: EXTM extm_tcid > 0 = %d (set_util_tcid) \n",extm_tcid); 
        cx_shmid = shmget (EVX_GET_KEY(extm_tcid,EXTM_CX_STATUS_KEY_OFFSET),
                               sizeof(extm_CX_Globals), 0666 | IPC_CREAT);
        if (debug_printf) {
            if (cx_shmid < 0) {
                pr (P_LOG,"TC: Failed to create EXTM shared memory\n");
                } else {
                pr (P_LOG,"TC: EXTM shared memory identifier = %d\n", cx_shmid);
                } /* end if */
            } /* end if */
    /*
     *  attach to the shared memory
     */
        if (cx_shmid >= 0) {
            set_util_tcid (extm_tcid); /* setup util_tcid for extm status shared mem segment */
            extm_cx_globals = (extm_CX_Globals *)shmat (cx_shmid, NULL, 0);
            if (extm_cx_globals == (extm_CX_Globals *)(-1)) {
                if (debug_printf) pr (P_LOG,"TC: Failed to attach to EXTM shared memory\n");
                shmctl (cx_shmid, IPC_RMID, NULL);
                cx_shmid = -1;
                } /* end if */
            } /* end if */

        }  /*extm_tcid doesn't exist */
    else
        if (debug_printf) pr (P_LOG,"TC: EXTM extm_tcid doesn't exist:\n");

/*
 *  initialize
 */
    if (cx_shmid >= 0) {
    //if (debug_printf) pr (P_LOG,"TC: EXTM memory address = %#lx\n", (signed int)extm_cx_globals);
    memset (extm_cx_globals, 0, sizeof(extm_CX_Globals));
        }
}

/*-h- void destroy_cx_shm()
 *
 *    Destroys the shared memory segment for extm status.
 */
void destroy_cx_shm()
{
    if (cx_shmid >= 0) {
        shmdt ((char *)extm_cx_globals);
        shmctl (cx_shmid, IPC_RMID, NULL);
    }   

     DEBUG_CODE( if (debug_printf) )
        DEBUG_CODE( pr (P_LOG,"TC: Destroyed CX Status Shared memory\n") ; )

}
  







