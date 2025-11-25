/*
** pm_drvr.c    -- PaceMaker driver
**
**
**   This source file is the property of LTX Corporation.
**             Copyright 1986-1994, LTX Corporation
**
** Revision History:
**
**  02-12-04    son     Alignment project: removed TCOS-related codes
**  02-04-10    phud    Modified load_pm_val/read_pm_val to use memcpy().
**  99-06-14    jlogan  SPR#3680: add pm_dump_reg() to record register data to a logfile
**                           to be used by sqa.
**  99-05-19	aday	Cadence / Envision speedup project
**  96-08-07    rtp     SPR#8519 add active to the stored state information
**  96-07-15    rjn     SPR#8974: Added pm_em_reset and pm_em_chk_running for
**                           emulator. Also modified pm_pwrup_init to call pm_em_reset.
**  06-27-94    bkd     Fixed pm_dump_data() to pass data_ptr->available_resources.all
**                          into printf instead of data_ptr->available_resources to
**                          stop the GNU compiler warnings.
**  12-10-91    HCM     Moved functions pm_x_cookie and pm_reset to pm_ops.c and moved
**                      pm_dut_mux_config to pm_resources.c and changed them to .
**  12-09-91    FLB     Made code ANSI compliant.
**                      Moved cur_pm_ptr, cur_pm_data_ptr, cur_pm_dev_ptr and apptr
**                          to new file pm_global_data where it can be exported such
**                          that it can be maintained private to the PM driver.
**                      Changed routines pm_disp, pm_rd, pm_x_cookie, pm_init, 
**                          pm_dump_data and pm_dut_mux_config
**                          from to static because they are exported via pointer.
**                      Moved routine pm_set_debug from here to pm_ops.c because it is
**                          an opcode processing routine private to the PM driver which
**                          must be exported to the dispatch table.
**  02-21-91    FLB     Modified routine pm_pwrup_init such that the logic for clearing
**                          the initial state is now done by copying from the initial
**                          current state rather than by simply zeroing the space.
**  10-02-90    FLB     Added return (STS_OK) to routine pm_set_debug as expected
**                          by its caller.
**  09-27-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
**                          Added tc_dbg_macros.h to include list
**  09-24-90    FLB     Added routine pm_set_debug.
**  09-21-90    FLB     Changed access to data_space to handle changes made for
**                          stored states.
**                      Added code in pm_pwrup_init to initialize the initial_state
**                          field of the data space.
**  09-20-90    FLB     Altered routines pm_init and pm_reset such that the dut_mux
**                          is also being init/reset as it should be.
**                      Deleted kluge routine pm_dut_mux since it is no longer needed
**                          because the dut_mux driver is now fully integrated.
**                      Altered routine init_dut_mux to handle the new structure
**                          for accessing the DUT_MUX portion of the driver.
**                          Changed its name to pm_dut_mux_config.
**  09-17-90    FLB     Added routines init_dut_mux and pm_dut_mux so that the 
**                          dut mux driver can be considered part of the PM driver.
**                      Altered the pm_pwrup_init routine to NULL the dut_mux_dev
**                          field of the data_space.
**  06-27-90    FLB     Altered routine pm_pwrup_init to check all 128 eeprom locations
**                          on the clk_gen board rather than just 64.
**  06-08-90    FLB     Altered routine pm_reset to clear
**                          new fields tp_clk_starts and preload_pipes.
**  05-03-90    FLB     Made changes needed to use 'clock_bus' field as a CLK_BUS_TYPE
**                          rather than an LWORD since the LWORD access method does
**                          not work in the 68030 TC.
**  03-26-90    FLB     Added routines to allow dumping PM data records.
**  03-20-90    FLB     Added routine pm_reset to handle the PM_RESET opcode without
**                          eliminating the information received from the test
**                          program's environment page.
**  03-13-90    FLB     Changed the name of the dispatch routine pm to pm_disp to
**                          eliminate confusion in the init routine between pm_disp
**                          and the pointer to the pm hardware which were both called
**                          pm.
**  03-05-90    FLB     Changed init to use new init_dds_val and init_pll_val routines
**                          rather than globals and individual PM_IMAGE fields which 
**                          kept some unnecessary data and failed to keep some needed 
**                          data as well as globals which have also been incorporated 
**                          into this structure.
**  02-05-90    FLB     Deleted ed objects pm_image, debug, pm_data, pm_listen, 
**                          reg_ptr, tm_ptr, image_ptr, pm_config and answer
**                          since they are now to be kept in the data space
**                          allocated in the DEV_ENT for the PM.
**                      Added ed objects cur_pm_ptr, cur_pm_data_ptr and 
**                          cur_pm_dev_ptr so that 
**                          the PM can be coded to rely upon 'SET_HEAD' commands 
**                          similar to an external TM while still using global data 
**                          to pass information to the 'opcode' processors without 
**                          changing all their interfaces.
**                      Moved routines pm_nop, pm_illop, 
**                          gate_setup, clk_star, clk_stop, cmp_star,
**                          pm_set, pm_disable, pm_enable, pm_connect, 
**                          pm_l_start, pm_g_start and pm_clk_stop
**                          from pm_drvr.c from here to new file pm_ops.c
**                          so that this file would be smaller and easier to maintain.
**                      Moved routine pm_diag from here to new file pm_diag.c so that
**                          it would be easier to delete in the future when the pm_ck
**                          is moved to a normal cadence function.
**                      Added argument 'pm_dev' to the routine pm since this is required
**                          by the new action packet processors and made changes
**                          appropriate to using pm_dev rather than the global data
**                          which has been deleted.
**                          Also added code to set and clear the value of cur_pm_det_ptr
**                          so that the 'opcode' processors would have this information
**                          available to them as needed.
**                      Added argument pm_dev to routine pm_rd since the
**                          system now passes it, and it is now need 
**                          because all global driver data is now stored there.
**                      Changed from using debug_msg to using the new flag debug_pm
**                          where appropriate.
**                      Changed from using Whitesmith's routine putfmt to using
**                          standard routine printf to facilitate changing to new
**                          compiler in the future.
**                      Added include of pm_data.h, head_util.h, tc_sts.h, tm_types.h 
**                          and rrt.h since they are now needed.
**                      Created routine pm_pwrup_init to be used for the first time
**                          driver initialization so that the one-time initialization
**                          things can be done there.  The pm_init routine can then
**                          continue to be used as before.
**                      Made major changes to pm_init routine to support
**                          the use of the pm_dev_ptr rather than global data.
**                          Minor changes to all other routines were also required.
**  01-03-90    FLB     Added comments describing usage and scope of all exported
**                          globals.
**  ??-??-??    ???     Original code.
*/

#include <stdio.h>
#include "include/ltx_std.h"
#include "include/head_util.h"
#include "include/tc_gbl.h"
#include "include/tc_tm_ss.h"
#include "include/pm_defs.h"
#include "include/pm_opcodes.h"
#include "include/global_opcodes.h"
#include "include/status.h"
#include "include/pm_sts.h"
#include "include/pm_status_page.h"
#include "include/pm_data.h"
#include "include/tc_sts.h"
#include "include/tm_types.h"
#include "include/rrt.h"
#include "include/busses.h"
#include "include/pm_macros.h"
#include "include/dut_mux.h"
#include "include/tc_util.h" 
#include "include/tc_dbg_macros.h"

#include "include/apdisp.ph" 
#include "include/ev_ram_lib.ph"
#include "include/event_seq_cd.ph"
#include "include/pm_bidir.ph"
#include "include/pm_clk_gen.ph"
#include "include/pm_disp_tab.ph"
#include "include/pm_global_data.ph" 
#include "include/pm_ops.ph" 
#include "include/pm_resources.ph" 
#include "include/tc_crate_data.ph"
#include "include/pwrup_types.h"
#include "include/ltx_std.h"
#include "include/head_util.h"
#include "include/cctm_conv.h"
#include "include/tc_mm.h"
#include "include/tc_runtimes.ph"
#include "include/tc_setdbg.ph"
#include "include/tc_businit.ph"
#include "include/pm_drvr.ph"
#include "include/tc_pr.h"


	VOID pm_disp(FAST WORD *app, DEV_ENT *pm_dev);
	LWORD *pm_rd (DEV_ENT *pm_dev);
	VOID init_pm (DEV_ENT *pm_dev);
static VOID pm_dump_dds(const char *lbl, FAST DDS_VAL_TYPE *dds_ptr);
static VOID pm_dump_pll(const char *lbl, FAST PLL_VAL_TYPE *pll_ptr);
extern BOOL using_sim; //global flag


/*-h- VOID pm_disp (app, pm_dev)
**
**   WORD      *app;    -- Pointer to contents of Action Packet.
**   DEV_ENT   *pm_dev; -- Pointer to the PM's resource table entry to be used.
** 
** Main routine of pacemaker driver. It examines the opcode
** contained in the AP and dispatches to the correct function
** after adjusting pointer to look at command contents. The dispatch
** table is indexed by the opcode value. 
**
** After returning, if a fault has occurred status is nonzero
** and a return is made to the dispatch loop with intp_err set.
*/
	VOID pm_disp (FAST WORD *app, DEV_ENT *pm_dev)
    {                             
    FAST LWORD  status;
    FAST WORD   opcode;   

    /* 
    ** Set the global PM pointers.
    */
    cur_pm_ptr      = (CAST_OK PM_STRING *)pm_dev->base.bptr;
    cur_pm_data_ptr = (CAST_OK PM_DATA_SPACE_TYPE *)pm_dev->data_space;
    cur_pm_dev_ptr  = pm_dev;

    /* 
    ** Jump over length in action packet.
    */
    app++;

    FOREVER
        {
        opcode = *app++;
        pm_apk_ptr  = (BYTE *)app;

        if (opcode != PM_EOP)
            {            
            DEBUG_CODE( if (debug_pm) )
                DEBUG_CODE( pr (P_LOG," PM to exec %d \n", opcode); )
            if (opcode > PM_MAX_OPCODE)
                {
                gen_fault( PM_BAD_OPCODE, NO);
                pm_dev->flt_code = PM_BAD_OPCODE;
                break;
                }
            status = (*pm_disp_tab[opcode].fn)();
            if (status)
                {
                gen_fault (status, NO);
                pm_dev->flt_code = status;
                break;
                } 
            app = (WORD *) pm_apk_ptr;
            }
        else              
            {
            pm_dev->flt_code = STS_OK;
            Announce_PM_OP("=== EOAP ===");
            break;
            }
        } 
    /* 
    ** Clear the global pointers.
    */
    cur_pm_ptr      = NULL;
    cur_pm_data_ptr = NULL;
    return;
    }    
    

/*-h- LWORD *pm_rd(pm_dev)
**
**    DEV_ENT   *pm_dev; -- Pointer to the PM's resource table entry to be used.
**
**  This routine returns a pointer to the status structure
**  for the pacemaker.
*/
	LWORD *pm_rd(DEV_ENT *pm_dev)
    {
    FAST PM_DATA_SPACE_TYPE *pm_data_ptr = (CAST_OK PM_DATA_SPACE_TYPE *) pm_dev->data_space;

    return ((CAST_OK LWORD *)(pm_data_ptr->readback_ptr));   
    }


/*-h- VOID init_pm (pm_dev)
**
**  DEV_ENT   *pm_dev; -- Pointer to the PM's resource table entry to be used.
**
**  This function sets the 'cur_pm_dev_ptr' and then calls the pm_init routine.
**  It exists as the location to be jumped through from the DEV_ENT for the PM.
**  It replaces the pm_pwrup_init routine since this should be done only upon
**  powerup.
**  It can be eliminated when that field of the DEV_ENT is eliminated.
*/
	VOID init_pm (DEV_ENT *pm_dev)
    {
    cur_pm_dev_ptr   = pm_dev;   /* needed by pm_init */
    pm_dev->flt_code = pm_init();
    cur_pm_dev_ptr   = NULL;
    }                
                                     

/*-h- VOID pm_pwrup_init (pm_dev)
**
**  DEV_ENT   *pm_dev; -- Pointer to the PM's resource table entry to be used.
**
**  This performs the one-time initialization of the pacemaker driver and hardware, 
**  then calls the run-time routine (pm_init) to initialize the the pacemaker 
**  for each head.
**  Note that the pointers stored in the data space must be initialized here to
**  prevent an attempt to free/use and uninitialized pointer in pm_init.
*/
VOID pm_pwrup_init (DEV_ENT *pm_dev)
    {
    FAST PM_STRING             *pm ;
    FAST PM_DATA_SPACE_TYPE *pm_data_ptr ;
    FAST HEAD_ID_TYPE        hd ;
    FAST BOOL                data_space_is_new ;
/*    FAST COUNT               i ;      not used */
/*    FAST BYTE               *wptr ;   not used */

    DEBUG_CODE( if (debug_pm) )
        DEBUG_CODE( pr (P_LOG,"> PM: entering pm_pwrup_init for pm_dev 0x%lx, base 0x%08lx, data @0x%lx ...\n", 
		(LWORD)pm_dev, (LWORD)pm_dev->base.bptr, (LWORD)pm_dev->data_space); )
    if (pm_dev->data_space == NULL)
        {
        pm_dev->data_space = (BYTE *) tcalloc (sizeof(PM_DATA_SPACE_TYPE), 1) ;
        data_space_is_new = YES ;
        }
    else
        {
        data_space_is_new = NO ;
        }
    if (! pm_dev->data_space)
        {
        pm_dev->flt_code = TC_OUT_OF_MEMORY ;
        }
    /* #if ! defined( SUN_TCOS ) */
    /* else */   /* simulator must allocate mem for PM hardware registers */
    if( using_sim )
        {
        if(pm_dev->data_space)
            {
        pm_dev->base.bptr = (WORD *) tcalloc (sizeof(PM_STRING), 1);
        pm_em_reset(); /* Reset emulator status to hardware reset cond */    
        DEBUG_CODE( if (debug_pm) )
            DEBUG_CODE( pr (P_LOG,"      pm_pwrup_init: sim base struct allocated at 0x%lx\n", (LWORD)pm_dev->base.bptr); )
            }
        if (! pm_dev->base.bptr)
            {
            pm_dev->flt_code = TC_OUT_OF_MEMORY ;
            }
        }
    /* #endif */
    if( (!using_sim &&  pm_dev->data_space) || (using_sim && pm_dev->base.bptr) )
        {
        DEBUG_CODE( if (debug_pm) )
            DEBUG_CODE( pr (P_LOG,"      pm_pwrup_init: data space allocated at 0x%lx\n", (LWORD)pm_dev->data_space); )

        /* 
        ** Initialize the device entry
        */
        pm_dev->ckdisp    = tctm_ckdisp ;
        pm_dev->apdisp    = pm_disp ;
        pm_dev->init      = init_pm ;
        pm_dev->get_data  = pm_rd ;
        /* pm_dev->rd_alarms =    NOT USED */
        pm_dev->flt_code  = STS_OK ;

        pm_data_ptr       = (CAST_OK PM_DATA_SPACE_TYPE *)(pm_dev->data_space);
        pm                = (CAST_OK PM_STRING *)(pm_dev->base.bptr);

        if (data_space_is_new)  /* pointers in data space must be initialized */
            {
            pm_data_ptr->unshared_shadow_data.dut_mux_base = NULL ;
            pm_data_ptr->unshared_shadow_data.ss_table_ptr = NULL ;
            for (hd = 0; hd < MAX_HEAD_NUM; hd++)
                {
                pm_data_ptr->shadow_data[hd].dut_mux_base = NULL ;
                pm_data_ptr->shadow_data[hd].ss_table_ptr = NULL ;
                }
            }

        pm->tm_regs.reg_clear = 0;  /* Clear all PM hardware */
        /* #if defined( SUN_TCOS ) */
        if( !using_sim )
            {
            /* Clear BiDir clock registers in all crates in tester */
            *((WORD *)(lbif_regs[CC_GLOBAL_BASE] + CC_PM_CLK_DIR)) = BIDIR_ALL_LISTEN;
            }
        /* #endif */

/* 
** The next few lines of code are a mystery but I think they have something to do
** with determining the system configuration, so they have been placed here.
** The shadow for the CALIBRATION field has been deleted until a use for it is 
** determined.
*/
        /*
        ** Force stop and disable start on gates
        */
        pm->force.stop_start = 0xFFFF; 

        /*
        ** Clear  status on cal word 
        ** and set up was_used status for gating on channels 5 and 6.
        */                 
        pm->pulses      = CLEAR_CAL; /* start cal ? */
        pm->calibration = FIVE_SIX;  /*  */

            /*  determine system configuration (CLK_GEN done after 'cal load' below!) */ 
        if (pm->r_cal[1] & BIT_SET)
            {
            pm_data_ptr->available_resources.sw_s.clocks.s.counters 
                = pm_data_ptr->available_resources.sw_s.clocks.s.lines
                    = PM_EVT_LINES_MASK;
            }
        else                         
            {
            pm_data_ptr->available_resources.sw_s.clocks.s.counters 
                = pm_data_ptr->available_resources.sw_s.clocks.s.lines
                    = PM_ALL_LINES_MASK;
            }
            /* BiDir lines always exist */
        pm_data_ptr->available_resources.sw_s.clocks.s.lines |= PM_BIDIR_LINES_MASK;

        pm_data_ptr->cur_head     = NO_HEAD;
        pm_data_ptr->prev_head    = NO_HEAD;
        pm_data_ptr->shadow_ptr   = NULL;
        pm_data_ptr->readback_ptr = NULL;

            /* initialize resource allotments to prevent problems with new data space */

        pm_init_resource_allotment(&(pm_data_ptr->unshared_shadow_data));
        for (hd = 0; hd < MAX_HEAD_NUM; hd++)
            pm_init_resource_allotment(&(pm_data_ptr->shadow_data[hd]));

        /* 
        ** Fields pm_data_ptr->timeline_mem_start and pm_data_ptr->timeline_mem_end
        ** are initialized by the init_seq_code routine.  The individual pointers for
        ** each head are initialized by the pm_init routine which does all per head data.
        */
        pm_dev->flt_code = init_seq_code(pm, pm_data_ptr);

        load_clk_gen_cal_data(pm);
            /*  ***********************************************************************
            **  The load_clk_gen_cal_data routine sets up the clock generator board's
            **  eeprom so that the data stored there is now easily readable.  Currently
            **  the best way to determine if this board actually exists is to read the
            **  entire eeprom looking for a non-zero word.  If all are zero, then the
            **  board is not present so its resources are deleted from those available.
            */ 
            {
            /* #if defined( SUN_TCOS ) */
            if( !using_sim )
                {
                FAST WORD   i, v;
                FAST BOOL   board_missing = YES;
    
                /* calculate checksum for the eeprom */
                for (i = 0; (i < 128) && board_missing; i++)
                    {
                    pm->w_ee_adr_trim = i;
                    v                 = pm->ee_prom_trim;
                    board_missing     = ((v == 0) || (v == 0xFFFF));
                    }
                if (board_missing)
                    pm_data_ptr->available_resources.sw_s.clk_gen.all = 0;
                else
                    /* #endif */
                    pm_data_ptr->available_resources.sw_s.clk_gen.all =  PM_ALL_CG_RES_BITS;
                }
            else
                pm_data_ptr->available_resources.sw_s.clk_gen.all =  PM_ALL_CG_RES_BITS;
            } /* Delete this block when a better method becomes available. */
            /************************************************************************/

        cur_pm_dev_ptr   = pm_dev;   /* needed by pm_init */

        if (pm_dev->flt_code == STS_OK)
            pm_dev->flt_code = pm_init();

        cur_pm_dev_ptr   = NULL;

        if (data_space_is_new)
            {
                /* setup initial state */
            pm_data_ptr->shadow_data[0].cur_state.active = YES;  /*  make state zero active */
            pm_data_ptr->shadow_data[1].cur_state.active = YES;  /*  make state zero active */
            cpb ( sizeof(PM_SSTATE_TYPE)
                  , &(pm_data_ptr->shadow_data[0].cur_state)
                  , &(pm_data_ptr->initial_state)
                ) ;
            pm_data_ptr->initial_state.active = NO;  /*  make initial_state not active */
            }
        } /* end_if data_space exists */

    DEBUG_CODE( if (debug_pm) )
        {
        DEBUG_CODE( if (DUMP_PM_DATA) )
            DEBUG_CODE( pm_dump_data ((CAST_OK PM_DATA_SPACE_TYPE *)pm_dev->data_space); )
        DEBUG_CODE( pr (P_LOG,"> PM: ...exiting pm_pwrup_init (0x%08lx)\n", pm_dev->flt_code); )
        }
    }                
       

/*-h- LWORD pm_init ()
**
** This function initializes the hardware and software registers of the pacemaker.
** It assumes that the 'cur_pm_dev_ptr' has been set properly by the action packet
** dispatch routine prior to being called.
*/
LWORD pm_init (VOID)
    {
    FAST PM_STRING             *pm;
/*    FAST COUNT               len;     not used */
/*    FAST WORD                i;       not used */
    FAST PM_DATA_SPACE_TYPE *pm_data_ptr;
    FAST PM_SHADOW_TYPE     *shadow_ptr;
    FAST PM_IMAGE_STR       *pm_image;
         LWORD               status = STS_OK;
         HEAD_ID_TYPE        hd;

    DEBUG_CODE( if (debug_pm) )
        DEBUG_CODE( pr (P_LOG,"> PM: entering pm_init...(0x%08lx, %d)\n", 
			(LWORD)cur_pm_dev_ptr->data_space, 
			(cur_pm_dev_ptr->data_space ? 
				((CAST_OK PM_DATA_SPACE_TYPE  *)(cur_pm_dev_ptr->data_space))->cur_head : 0) ); )


    if (cur_pm_dev_ptr->data_space == NULL)
        {
            /* Driver has not yet been initialized properly so do it! */
        pm_pwrup_init (cur_pm_dev_ptr);
        }
    else
        {
        pm_data_ptr = (CAST_OK PM_DATA_SPACE_TYPE *)(cur_pm_dev_ptr->data_space);
        pm          = (CAST_OK PM_STRING *)(cur_pm_dev_ptr->base.bptr);

        if (pm_data_ptr->cur_head == NO_HEAD)
            {   /* There is no head so init both per standard TM */
                
                /* This means that there will be no timeline memory allocated so clear
                 * the allocations now to prevent side effects from using initialized
                 * data space during pm_init below.
                 */
            pm_data_ptr->timeline_mem_used = 0;


	    
            for (hd = 1; (hd <= MAX_HEAD_NUM) && (status == STS_OK); hd++)
                {
                    /* initialize the event ram page pointer */
                pm->page[ALL_BDS]
                    = pm_data_ptr->shadow_data[hd-1].cur_state.pm_image.ev_ram_page 
                        = hd - 1;

                    /* set head ptrs then call per head code below */
                pm_data_ptr->cur_head     = hd;

		
                pm_data_ptr->shadow_ptr   = &(pm_data_ptr->shadow_data[hd-1]);
		
                pm_data_ptr->readback_ptr = &(pm_data_ptr->readback_data[hd-1]);

                    /* prevent use of uninitialized memory during init below */
                pm_data_ptr->shadow_ptr->start_addr
                    = pm_data_ptr->shadow_ptr->last_addr
                        = 0;

                status = pm_init();
                }
                /* clear per head pointers */
            pm_data_ptr->cur_head     = NO_HEAD;
            pm_data_ptr->shadow_ptr   = NULL;
            pm_data_ptr->readback_ptr = NULL;
            }
        else    /* init cur head */
            {
            shadow_ptr  = pm_data_ptr->shadow_ptr;
            pm_image    = (&(shadow_ptr->cur_state.pm_image));

                /* Set the global PM pointers so action packet routines may be used */
            cur_pm_ptr      = pm;
            cur_pm_data_ptr = pm_data_ptr;

                /* ensure the hardware will be updated */
            pm_data_ptr->prev_head = NO_HEAD;

                /* Clear this head's resource allotments (updates unshared allot's) */
            status = pm_clear_resource_allotments(pm_data_ptr);

                /* Allot all sharable resources so hardware will reset */
            shadow_ptr->allotted_resources.all
                    = pm_sharable_resources (&(pm_data_ptr->unshared_shadow_data));

                /* Reset everything not 'owned' by the other head */
            status = pm_reset();

                /* Clear resource allotment */
            shadow_ptr->allotted_resources.all = 0;

                /* remove timeline memory allotment */
            pm_data_ptr->timeline_mem_used
                -= (shadow_ptr->last_addr - shadow_ptr->start_addr);

                /* initialize timeline boundary addresses */

            if (pm_data_ptr->cur_head == 1) /* HEAD 1? */
                {
                shadow_ptr->start_addr
                    = shadow_ptr->load_addr
                        = shadow_ptr->last_addr
                            = pm_data_ptr->timeline_mem_start;
                }
            else if (pm_data_ptr->cur_head == 2) /* HEAD 2? */
                {
                shadow_ptr->start_addr
                    = shadow_ptr->load_addr
                        = shadow_ptr->last_addr
                            = pm_data_ptr->timeline_mem_end;
                }
            else    /* error: not setup for more than 2 heads yet!!! */
                {
                return (TC_BAD_HEAD_CT);
                }
	    
            pm_image->w_empty5  = 0;
            pm_image->w_empty6  = 0;
            pm_image->w_empty_e = 0;

            if (shadow_ptr->ss_table_ptr != NULL)
                {                                   /* clear the ss table */
                tcfree (shadow_ptr->ss_table_ptr) ;
                shadow_ptr->ss_table_ptr = NULL ;
                }
            } /* end if current head is set */

        cur_pm_dev_ptr->flt_code = status;

        } /* end if data_space exists */


    DEBUG_CODE( if (debug_pm) )
        DEBUG_CODE( pr (P_LOG,"> PM: ...exiting pm_init (0x%08lx)\n", cur_pm_dev_ptr->flt_code); )

    return (cur_pm_dev_ptr->flt_code);
    }                


/*-h- static VOID pm_dump_dds(lbl, dds_ptr)
 *
 *           TEXT          *lbl;
 *      FAST DDS_VAL_TYPE  *dds_ptr;
 *
 */
static VOID pm_dump_dds(const char *lbl, FAST DDS_VAL_TYPE *dds_ptr)
    {
    FAST WORD   i;

    pr (P_LOG,"                %s at 0x%08lx\n", lbl, (LWORD)dds_ptr);
    pr (P_LOG,"                    started   = 0x%04x\n", dds_ptr->started);
    pr (P_LOG,"                    nco_mode  = 0x%04x\n", dds_ptr->nco_mode);
    pr (P_LOG,"                    range     = 0x%04x\n", dds_ptr->range);
    pr (P_LOG,"                    data_type = 0x%04x\n", dds_ptr->data_type);
    pr (P_LOG,"                    data_val  = %e\n",     dds_ptr->data_val);
    pr (P_LOG,"                    times_over= 0x%04x\n", dds_ptr->times_over);
    pr (P_LOG,"                    nco_data  = 0x%04x",   dds_ptr->nco_data[0]);
    for (i = 1; i <= NCO_SIZE; i++)
        {
        pr (P_LOG,", 0x%04x",   dds_ptr->nco_data[i]);
        }
    pr (P_LOG,"\n");

    }
                                                              

/*-h- static VOID pm_dump_pll(lbl, pll_ptr)
**
**           TEXT          *lbl;
**      FAST PLL_VAL_TYPE  *pll_ptr;
**
*/
static VOID pm_dump_pll(const char *lbl, FAST PLL_VAL_TYPE *pll_ptr)
    {
    pr (P_LOG,"                %s at 0x%08lx\n", lbl, (LWORD)pll_ptr);
    pr (P_LOG,"                    started   = 0x%04x\n", pll_ptr->started);
    pr (P_LOG,"                    mul       = 0x%04x\n", pll_ptr->mul);
    pr (P_LOG,"                    div       = 0x%04x\n", pll_ptr->div);
    pr (P_LOG,"                    a_ctr_nib = 0x%04x, 0x%04x, 0x%04x\n", 
            pll_ptr->a_ctr_nib[0], pll_ptr->a_ctr_nib[0], pll_ptr->a_ctr_nib[0]);
    pr (P_LOG,"                    n_ctr_nib = 0x%04x, 0x%04x, 0x%04x\n", 
            pll_ptr->n_ctr_nib[0], pll_ptr->n_ctr_nib[0], pll_ptr->n_ctr_nib[0]);
    pr (P_LOG,"                    r_ctr_nib = 0x%04x, 0x%04x, 0x%04x\n", 
            pll_ptr->ref_ctr_nib[0], pll_ptr->ref_ctr_nib[0], pll_ptr->ref_ctr_nib[0]);
    }
                                                               

                                                        

                                                          

                                                                       


/* #if ! defined( SUN_TCOS ) */

/*-h- VOID pm_em_reset(VOID)
**
**      This function is called to reset the status of the clock
**      lines and gates so that the status page will reflect the
**      current state of them when using the emulator. The function
**      is typically called when the TC is loaded and the pm initialized.
**      It is also called when a "reset pm" cadence instruction is
**      executed.
*/
VOID pm_em_reset(VOID)
    {
    if( !using_sim )
        return;

    int i;

    for(i = 0; i<8; i++)
        {
        em_clk_sts.gate_num[i]   = i+1;
        em_clk_sts.en_by_gate[i] = EBG_OFF;
        em_clk_sts.start_line[i] = 0;
        em_clk_sts.stop_line[i]  = 0;
        em_clk_sts.running[i]    = 0;
        em_clk_sts.lo[i]         = 1;
        em_clk_sts.hi[i]         = 0;
        if(i < 4)
            em_clk_sts.enabled[i] = 1;

        em_gate_sts.start_line[i] = 0;
        em_gate_sts.stop_line[i]  = 0;
        em_gate_sts.running[i]    = 0;
        }
    }

VOID pm_em_chk_running(VOID)
    {
    if( !using_sim )
        return;

    INT i, done;

    do
        {
        done = 1;
        for (i = 0; i< 8; i++)
            {
            if(em_clk_sts.running[i])
                {
                if(em_clk_sts.en_by_gate[i] == EBG_ON)
                    {
                    if(!em_gate_sts.running[em_clk_sts.gate_num[i]-1])
                        {
                        em_clk_sts.running[i]    = 0;
                        done                     = 0;
                        em_clk_sts.en_by_gate[i] = EBG_OFF; 
                        }
                    }
                else if(em_clk_sts.stop_line[i])
                    {
                    if(em_clk_sts.running[em_clk_sts.stop_line[i]-1] || em_clk_sts.hi[em_clk_sts.stop_line[i]-1])
                        {
                        em_clk_sts.running[i]   = 0;
                        em_clk_sts.stop_line[i] = 0; 
                        done                      = 0;
                        }
                    }
                }
            else if( (em_clk_sts.en_by_gate[i] == EBG_ON) &&
                     em_gate_sts.running[em_clk_sts.gate_num[i]-1] )
                {
                em_clk_sts.running[i] = 1;
                done                  = 0;
                }
            else if( (em_clk_sts.start_line[i]) &&
                     (em_clk_sts.running[em_clk_sts.start_line[i]-1] ||
                      em_clk_sts.hi[em_clk_sts.start_line[i]-1]) )
                {
                em_clk_sts.running[i]    = 1;
                em_clk_sts.start_line[i] = 0; 
                done                     = 0;
                }
            }/* end for */
        for (i = 0; i<8; i++)
            {
            if(em_gate_sts.running[i])
                {        
                if(em_gate_sts.stop_line[i] &&
                   (em_clk_sts.running[em_gate_sts.stop_line[i]-1] ||
                      em_clk_sts.hi[em_gate_sts.stop_line[i]-1]) ) 
                    {
                    em_gate_sts.running[i]   = 0;
                    em_gate_sts.stop_line[i] = 0; 
                    done                     = 0;
                    }
                }
            else if(em_gate_sts.start_line[i] &&
                     (em_clk_sts.running[em_gate_sts.start_line[i]-1] ||
                        em_clk_sts.hi[em_gate_sts.start_line[i]-1]) )
                {
                em_gate_sts.running[i]    = 1;
                em_gate_sts.start_line[i] = 0; 
                done                      = 0;
                }
            }
        }
    while(!done);
    }
                              
/* #endif */


/*-h VOID pm_dump_reg(VOIW *ptr, WORD size, char *id)
 *
 *  This function is called to dump the contents of the register passed
 *  to a log file.
 *
 */

/* #if ! defined( SUN_TCOS ) */

VOID pm_dump_reg(VOLATILE VOID *ptr, WORD size, const char *id)
{
  if( !using_sim )
      return;

  WORD i;

    
  PM_STRING *pm_reg_addr;  
      

  /* if we are running in pm sqa mode, let's start dumping data */

  if (pm_sqa_mode_enabled)
    {
      pm_reg_addr = (CAST_OK PM_STRING *) ptr;
      
      fprintf(pm_reg_log, "Register: %18s Offset: 0x%8.8x   Contents: 0x%8.8x \n",
	      id, (((WORD *)pm_reg_addr  - (WORD *)cur_pm_ptr )*sizeof(WORD)),
	      pm_reg_addr);
      
      fflush(pm_reg_log);
    }
}

/* #endif */

/*-h VOID load_pm_val( WORD *pLoc, WORD data )
**
**  This routine stores a value in the pacemaker
*/
VOID load_pm_val( VOLATILE WORD *pLoc, WORD data )
{
//memcpy(pLoc, &data, sizeof(WORD));
    *pLoc = data;
}




















































