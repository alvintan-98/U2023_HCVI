/*
**      This source file is the property of LTX Corporation.
**          Copyright 1986, LTX Corporation, Westwood, MA.
**                 
**
**  global_drvr.c  ---  Global Driver.
**
**  Revision History:
**
**  02-04-30    ming    ALIGNMENT project: Fixed MC_LIST_MEMBER cast.
**  02-04-03    phud    Added CAST_OK to GLB_DATA_SPACE pointer conversions.
**  99-05-19	aday	Cadence / Envision speedup project
**  02-07-18    dlr     Added FOUR_BYTE_LOCAL for SUNTC alignment SPR LTXun22109
**  96-02-13    bkd     Modified the cases TC_GLB_TM_ID_SET and TC_GLB_TMID_SET_VAL,
**                          the commands used to specify a list of TMs to the TC,
**                          to call the routine make_tm_list_add_tmux() instead of
**                          make_tm_list().  This is because when the user specifies
**                          to use the TMU, the TMUX driver must also receive the
**                          command (ie: for storing/loading states on a list of tm's).
**  12-10-91    FLB     Changed to be ANSI compliant.
**                      Obsoleted objects clk_drvr and pmclk_dv since they are no
**                          longer used anywhere.
**  11-20-91    FLB     Moved routine global_error global_lib.c to here because
**                          it is purely a global driver function.
**  11-15-91    FLB     Moved object line_freq from here to ../tc/tc_line_freq.c since
**                          it is only used by the TC, not by the drivers.
**  09-18-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
**                          Added tc_dbg_macros.h to include list
**  06-21-89    FLB     Moved objects alms, nc_alms and clr_alms from here to
**                          tc_drvr_alarms.c where they more logically belong.
**                      Added argument dev to routines glb_drvr, glb_init and glb_read
**                          so that their interfaces match the other TC-based drivers.
**                      Added type definition for GLB_DATA_SPACE so that the data_space
**                          pointer in the globel DEV_ENT can be properly initialized.
**                      Changed routine glb_init to allocate and initialize the 
**                          data space for the DEV_ENT being initialized.
**                          Also changed it to fully initialize the DEV_ENT as is being
**                          done by the other TC-based TM init routines.
**                      Moved objects glb_ap and glb_tmlist from being globally exported
**                          to local to the glb_drvr routine because that is the only
**                          place that they are used and there seems to be no need
**                          to keep the data for future invocations of that routine.
**                      Deleted objects glb_data_avail and glb_data_ptr since they are
**                          now to be found in the data_space of the DEV_ENT.
**                          Altered routines glb_read and glb_drvr to use the data_space
**                          objects rather than these global objects.
**                      In routind glb_drvr, changed type of objects glb_tmlist and
**                          tm_list to be based upon MC_LIST_TYPE rather than WORD so
**                          that they match what all other routines expect.
**                          Also changed size of array tm_list from MAX_TM to
**                          TM_TABLE_SIZE since it is a more descriptive name for this
**                          size.
**  06-07-89    FLB     Added include of head_util.h and moved tm_types.h from after
**                          rrt.h since they are now both needed by rrt.h.
**  07-28-88    Sumi    Revised to use routines from global_lib.c
*/ 

#include <util/ltx_trans_path.h>
#include  <stdio.h>
#include "include/ltx_std.h"
#include "include/head_util.h"
#include "include/tm_types.h"
#include "include/status.h"
#include "include/tc_sts.h"
#include "include/glb_sts.h"
#include "include/cmds.h"
#include "include/tc_cmds.h"
#include "include/tc_vct_rd.h"
#include "include/rrt.h"
#include "include/busses.h"                          
#include "include/global_opcodes.h"
#include "include/tc_opcodes.h"
#include "include/cbus_if.h"
#include "include/tm_reg_defs.h"
#include "include/intp.h"
#include "include/tc_dbg_macros.h" 
#include "include/tc_util.h"
#include "include/align.hxx"

#include "include/apdisp.ph"
#include "include/event_seq_lib.ph"
#include "include/tc_global_tm_lib.ph"
#include "include/tc_mm.h" 
#include "include/tc_resources.ph"
#include "include/tc_runtimes.ph"
#include "include/tc_setdbg.ph"
#include "include/tc_businit.ph"
#include "include/global_drvr.ph"
#include "include/tc_pr.h"

#include "include/tc_vct_rd.ph"
#include "include/tmid.h"

/*
**  GLOBAL DRIVER
*/

typedef struct
    {
    COUNT   data_avail ;    /* Readback data flag */   
    LWORD   *data_ptr ;     /* Readback data pointer */
    }   GLB_DATA_SPACE ;

//32_to_64 porting
// this union is not used
typedef union
    {
    WORD w[2];
    FLOAT f;
    LWORD lw;
    VOID * adr;
    INT i;
    BOOL b;
    LCOUNT lc;
    }FOUR_BYTE_LOCAL ;

	VOID	glb_drvr(WORD *ap, DEV_ENT *dev);
	LWORD	*glb_read(DEV_ENT *dev);
static	BOOL	global_error(LWORD status, LWORD flags);
extern	BOOL using_sim;


/*-h- VOID glb_drvr (ap, dev)
**
**      WORD    *ap ;   - pointer to the action packet
**      DEV_ENT *dev ;  - pointer to global DEV_ENT to use
**      
**  This is the entry point for the global driver.
*/
	VOID glb_drvr (WORD *ap, DEV_ENT *dev)
    {
    FAST DATA_PTR   glb_ap ;        /* Action packet pointer */
    MC_LIST_MEMBER  *glb_tmlist ;   /* Current global TM list */
    MC_LIST_MEMBER  tm_list [TM_TABLE_SIZE] ;
    LWORD           status;
    WORD            len ;
    WORD            opcode ;
    //LWORD           temp_buf;
    FOUR_BYTE_LOCAL fb;  

/* Store the action packet pointer and get the length.
 */
    glb_ap.wptr = ap ;
    len = *glb_ap.wptr++ ;

#ifdef DEBUG_ON
    if (debug_drvr)
      show_ap (ap, "GLOBAL DRIVER");
#endif

/* Dispatch on the opcode.
 */
    while ((opcode = *glb_ap.wptr++) != TM_EOAP)
        {
#ifdef DEBUG_ON        
        if (debug_drvr)
            pr (P_LOG, "> Global Driver:  %s Opcode\n", glb_txt (opcode));
#endif        

        switch (opcode)
            {

/* Pacemaker Wait -- Waits for interrupt handler to set the global 'pm_stop'.
 */
            case TC_GLB_PM_WAIT:

                while (!pm_stop)
		    {
		    if (evtc_is_resetting || tc_glb_err)
		        {
                        if (evtc_is_resetting && hanging_tm < 0)
                            {
                            hanging_tm = dev->tmid;
                            pr (P_FILE, ">> User requested reset while waiting for tm %s to stop!\n", tmid_to_tmname(hanging_tm));
                            }
                        break;
		        }
		    }
#ifdef DEBUG_ON
                if (debug_drvr)
                    pr (P_LOG, "%s\n", ((evtc_is_resetting || tc_glb_err) ? "> PM Wait aborted" : "> PM Stopped"));
#endif
                break;

/* Set the global tm list to 'all'.
 */
            case TC_GLB_SEND_ALL:

                glb_tmlist = all ;

                break ;

/* Set the global tm list to the multicast list passed by reference in the 
 * action packet.
 */
            case TC_GLB_TM_LIST:
            case TC_GLB_TM_SET:
                fb.w[0] = *glb_ap.wptr++;
                fb.w[1] = *glb_ap.wptr++;

                glb_tmlist = (MC_LIST_MEMBER *)(fb.adr) ;
                break;

/*
** Create a multicast list from a list of tm ids passed by value in the action
** packet.  The first word of the list is the list length.
*/
            case TC_GLB_TMID_SET_VAL:
                status = make_tm_list_add_tmux(glb_ap.wptr, tm_list);
                if ( status )
                    if (!global_error (status, NO))
                        return ;

                glb_ap.wptr += *glb_ap.wptr + 1 ;
                glb_tmlist = tm_list ;
                break ;
                
            case TC_GLB_TMID_LST_VAL:
                status = make_tm_list(glb_ap.wptr, tm_list);
                if ( status )
                    if (!global_error (status, NO))
                        return ;

                glb_ap.wptr += *glb_ap.wptr + 1 ;
                glb_tmlist = tm_list ;
                break ;

/*
** Create a multicast list from a list of tm ids passed by reference in the
** action packet.
*/
            case TC_GLB_TM_ID_SET:
                status = make_tm_list_add_tmux((WORD *)alignGetPtr(glb_ap.lptr++), tm_list);
                if ( status )
                    if (!global_error (status, NO))
                        return ;

                glb_tmlist = tm_list ;
                break;

            case TC_GLB_TM_ID_LST:
                status = make_tm_list((WORD *)alignGetPtr(glb_ap.lptr++), tm_list);
                if ( status )
                    if (!global_error (status, NO))
                        return ;

                glb_tmlist = tm_list ;
                break;

/* Send global cookie.
 */    
            case TC_GLB_SEND_COOK:

                global_ckdisp (*glb_ap.wptr++, glb_tmlist, NO) ;
                break;

/* Send global cookie and wait until processed.
 */
            case TC_GLB_SEND_CK_WAIT:

                global_ckdisp (*glb_ap.wptr++, glb_tmlist, YES) ;
                break;

/* Send global action packet.  The action packet to send is passed directly in the
 * action packet.  The first word of the action packet to send is its length.
 */
            case TC_GLB_APK_PKT:

                global_apdisp (glb_ap.wptr, glb_tmlist) ;
                glb_ap.wptr += *glb_ap.wptr ;
                break;

/* Invalid opcodes.
 */
            default:
                if (!global_error (GLB_BAD_OPCODE, NO))
                    return ;
            }    
        }
    }                




/*-h- VOID glb_init (dev)
**
**      DEV_ENT *dev ;  - pointer to global DEV_ENT to use
**
**  This routine initializes the global driver.
*/
VOID glb_init(DEV_ENT *dev)
    {
    DEBUG_CODE( if (debug_drvr) )
        DEBUG_CODE( pr (P_LOG,"GLB:  Initialization\n") ; )

/*  Allocate the device's data space
 */
    if (! dev->data_space) /* if not already allocated */
        {
        dev->data_space = (BYTE *)( tcalloc (sizeof(GLB_DATA_SPACE), 1) ) ;
        }

    if (! dev->data_space)
        {
        dev->flt_code = TC_OUT_OF_MEMORY ;
        }
    else
        {
        ((CAST_OK GLB_DATA_SPACE *)(dev->data_space))->data_avail = NO ;
        ((CAST_OK GLB_DATA_SPACE *)(dev->data_space))->data_ptr   = NULL ;

/* Initialize the remainder of the device entry
 */
        dev->ckdisp    = tctm_ckdisp ;
        dev->apdisp    = glb_drvr ;
        dev->get_data  = glb_read ;
     /* dev->rd_alarms =    NOT USED */

        dev->flt_code  = STS_OK ;
        }
    }


/*-h- LWORD *glb_read (dev)
**
**      DEV_ENT *dev ;  - pointer to global DEV_ENT to use
**
**  This routine returns global driver data.
*/
	LWORD *glb_read(DEV_ENT *dev)
    {
    if ( dev && dev->data_space && ((CAST_OK GLB_DATA_SPACE *)(dev->data_space))->data_avail )
        {
        ((CAST_OK GLB_DATA_SPACE *)(dev->data_space))->data_avail-- ;
        return ( ((CAST_OK GLB_DATA_SPACE *)(dev->data_space))->data_ptr ) ;
        }
    else
        {
        pr (P_LOG,"> There is no global data available!\n") ;
        return (NULL) ;
        }
    }


/*-h- static BOOL global_error (status, flags)
**
**      LWORD status ;      - error status code
**      LWORD flags ;       - error flags
**
**  This routine is called to generate an alarm or fault in the global driver.
**  It returns a boolean indicating whether the condition is masked.
*/
static BOOL global_error(LWORD status, LWORD flags)
    {
    DEBUG_CODE( if (debug_drvr) )
        DEBUG_CODE( pr (P_LOG,"> Global Driver Error.\n") ; )

        /* #if defined( SUN_TCOS ) */
    if( !using_sim )
        {
    // M64BIT - This code is accessing some hardcoded 32-bit addresses...
    // Awaiting info from Mark Deome to determine if this is the correct path or not
    *(WORD *)(static_cast<uintptr_t>(lbif_regs[MULTICAST_BASE]) + COMMAND_REG) = RESYNCH_MASK ;
        }
    /* #endif */

    return (gen_fault (status, flags)) ;
    }


