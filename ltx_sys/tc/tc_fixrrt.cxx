/*
**      This source file is the property of LTX Corporation.
**          Copyright 1986, LTX Corporation, Westwood, MA.
**
**  tc_fixrrt.c   ---  Resource table routines.
**
** Revision History:
**
**  03-05-14    jvf     SPR LTXun25942 - added support for new SMS HS2
**  02-12-04    son     ALIGNMENT: removed TCOS-related codes
**  02-07-22    ming    ALIGNMENT: Changed to use tc_msg.
**  02-04-18    phu     Fixed suspicious pointer casts to LWORD*.
**  02-04-08    phu     Added CAST_OK to INV_BOARD_HANDLE pointer casts.
**  01-09-06    jvf     SPR LTXun18235 - corrected SMS analog search order
**  01-08-06    jvf     SPR LTXun17880 - changed to accept SMS IF Analog Board
**  01-01-27    pssm    SPR LTXun15188 - handling of 'first' field in 'DEV_ENT'
**  00-05-18    cheil   Determining the test head type (HF, ANALOG_ONLY or OTHER) at the end of
**                      powerup.
**  00-01-28    pssm    SPR LTXun07345 - changed query_sms_dist_hw_info to send channel map.
**  99-11-30    cheil   Modified install_tc_gpib to install the gpib driver
**                      on all available heads.
**  99-10-26    yam     Notifing aws driver of the existance of aws2000 in system
**                      to decide its behavior as aws or aws2000.
**  99-04-23    aday    Cadence / Envision speedup project - sun based TC
**  98-05-04    cheil   Starting up master clock tm driver.
**  03-24-98    cheil   Added pm combo support.
**  01/23/95    pk      SPR #'s 6160, 6183 - 
**                          'install_tc_tm gpib all ...' didn't initialize the
**                          RRT table entry for head 2 correctly if the User
**                          gpib is missing...fixed setup_tc_based() to always
**                          copy head 1's RRT entry for all other heads in the
**                          TM's head set whether the init_tc_tm() call
**                          succeeded or failed
**                          to stop compiler warnings.
**  05-05-94    bkd     Removed annoying double comment start from gen_mc_resources
**  04-09-94    pk      SPR #5075 - initialize MC_MEMBER_LIST nmi_all to include all
**                          TMs in the system for use in detecting NMI interrupts
**                          from TMs
**  04-13-92    FLB     Modified routines init_resources and init_head_resource to
**                          take the new field tmid_all into account.
**                      Modified routine gen_mc_resources to fill in the tmid_all
**                          list.
**  11-19-91    FLB     Moved routines show_tm_entry, tm_name and same_tm from here
**                          to tc_resources.c because they fit better there.
**                      Moved routines init_resources, init_head_resources,
**                          gen_mc_resources and alloc_resource_table to here from
**                          tc_resources.c because they fit better there.
**  10-17-91    FLB     Converted code to be ANSI compliant.
**                      Added conditionals for ASSUME_LOAD_INIT_WORKS because new
**                          code should eliminate the need for this code.
**  10-02-91    FLB     Modified routine rrt_mult_tm_entry to setup the multicast list
**                          its base pointer points to by using the build_mc_list
**                          routine rather than by hardcoded logic.  This is so that
**                          all multicast lists will be build the same way.
**                      Obsoleted routines tm_null_readback and ignore_tm_use since 
**                          they have been moved to the new tm_setup.c file.
**                      Fixed routine same_tm to exit loop which scans multiple TMs
**                          when same becomes false.  Lack of this caused them to be
**                          the same if last list members were same regardless of
**                          previous calls to same_tm.
**  11-09-90    FLB     Added routines ignore_tm_use and tm_null_readback to provide a 
**                          method of ignoring attempts to use a TM which does not exist.
**                      Altered routine finalize_rrtsuch that the dispatchers for
**                          TM_USER_GPIB are set to 'ignore_tm_use' so that users can
**                          assume the hardware is there even when it isn't.  The
**                          'tm_null_readback' will always return a null string causing 
**                          them to think there are no devices on the bus.
**  10-24-90    FLB     Added routine unrrt_sgl_entry to undo what rrt_sgl_entry des
**                          when a tc-based driver issues a fault during initialization.
**                      Modified routines fixrrt and setup_tc_base to check flt_code
**                          after init and call new routine when not STS_OK.
**  10-08-90    FLB     Added include og tc_tm_ss.h since sync_ports.h now needs it.
**  09-26-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
**                          Added tc_dbg_macros.h to include list
**  09-24-90    FLB     Changed to sending an action packet in order to setup the
**                          PM_DUT_MUX.
**  09-18-90    FLB     Changed routine finalize_rrt to make a call to
**                          the pacemaker rather than using setup_tc_based for
**                          TM_PM_DUT_MUX since the drivers are being merged.
**  10-24-89    FLB     Changed routine finalize_rrt to convert the PH's dev->base
**                          to an LWORD before adding offsets when calling 
**                          setup_tc_based so that integer math will be used rather
**                          than pointer math since dev->base is a WORD pointer
**                          twice the offsets were being added.
**  09-22-89    FLB     Changed rrt_sgl_entry to no longer update the tc_crate_data
**                          entry's tm_tab since the tc_crate_data index cannot
**                          necessarily be determined from the TM's base address
**                          when it is a TC-based.  Since the data is now needed for
**                          all crate-based TMs, TC-based or not, this logic was placed
**                          in caller fixrrt.
**                          Routine setup_tc_based was not modified to contain this 
**                          logic since it does not have the information necessary
**                          to create the table_index and it is generally used for
**                          TMs which are not directly crate based.
**                      Changed fixrrt and setup_tc_based to properly set the new
**                          head_set field in a DEV_ENT.
**  07-13-89    FLB     Changed rrt_sgl_entry to update the crata_data entry's tm_tab
**                          for the entry being installed.
**  06-28-89    FLB     Altered finalize_rrt to ignore the PH in the simulator,
**                          and to install TM_GLOBAL.
**  06-21-89    FLB     Changed routine rrt_mult_tm_entry such that there are now
**                          two longword NULL terminators on end of the multicast
**                          list to ensure that it is compatible with the new format
**                          of this list.
**                      Added routine install_tc_tm as a command interface with the
**                          TCIF to allow it to cause a setup_tc_based which was added
**                          when finalize_rrt was added.
**                      Changed routine finalize_rrt to call gen_mc_resources rather
**                          than routines gen_sys_all and gen_hw_all because they have
**                          been made obsolete by this new routine.
**  06-16-89    FLB     Changed routines show_tm_entry and rrt_sgl_tm_entry from
**                          static to so that the load_drvr routine in ttc_lib.c
**                          can use them to install the USER_GPIB's TM entry and driver.
**  06-08-89    FLB     Added routine same_tms to provide a means of determining that
**                          a pair of TM DEV_ENTs are essentially for the same TM.
**                          This will allow determining if the same TM is on both
**                          heads or not.
**  06-06-89    FLB     Moved routines rrt_sgl_entry, rrt_mult_tm_entry and show_tm_entry
**                          to start of file so that whitesmith's C would accept them
**                          as private.
**  06-05-89    FLB     Changed use of MAX_MTM_CT to MAX_MTM_MEM_CT since it was
**                          changed in tm_types.h to eliminate ambiguity.
**                      Changed use of MAX_CRATE to MAX_CRATE_NUM since the definition
**                          of MAX_CRATE had been duplicated by that of MAX_CRATE_NUM
**                          the definition of MAX_CRATE has been deleted.
**                      Added includes of files sync_ports.h and dut_mux.h so that
**                          routine finalize_rrt could use the offsets defined there.
**  05-19-89    FLB     Moved definition of MAX_MTM_CT from here to tm_types.h
**                          where it can be more properly maintained and where it 
**                          is accessible to TCIF which also needs it.
**  05-12-89    FLB     Removed routines base_to_cc, base_to_tmen, base_to_cctm,
**                          cctm_to_base, cc_addr, and cc_reg_addr.
**                          They are now macros in rrt_conv.h since they were
**                          only a single return statement each.
**                      Moved definition of structure ENTRY_HDR into new header
**                          file fixrrt.h where it can be shared with the TCIF.
**                          It was simultaneously changed to RRT_ENTRY_HDR.
**                      Added includes for new headers fixrrt.h and rrt_conv.h.
**                      Added routine finalize_rrt so that tm's whose existance
**                          depend upon that of others can be installed along
**                          with any other finalizations such as setting up
**                          crate data and tm lists.
**                      Merged rrt_tc_tm_entry and rrt_tm_entry into new routine
**                          rrt_sgl_entry which now knows how to handle both types.
**                      Changed routines as required to handle new structures and
**                          assumptions.  Labeled all EXPORTED or static as appropriate.
**  04-25-89    FLB     Changed fixrrt to accept the HEAD_ID argument now being
**                          passed from dbus_disp.
**  02-22-89    FLB     Changed routine current_head to set_current_head to
**                          eliminate confusion about its function.
**  07-27-88    Sumi    Added cc_reg_addr () and tm_name ()
*/
#include <stdio.h>

#include "include/tc_sts.h"
#include "include/rrt_conv.h"
#include "include/fixrrt.h"
#include "include/tc_mm.h"
#include "include/tc_crate_data.ph"
#include "include/tester_board_database.hxx"
#include "include/tc_pr.h"

#include <sys/types.h>

#define BTXT(b) (b ? "Y" : "N")


/*********************** static PROTOTYPES ***************************************/

static VOID unrrt_sgl_entry(DEV_ENT *tm);
static VOID rrt_sgl_entry(DEV_ENT *tm);
static DEV_ENT *alloc_resource_table(VOID);

/**********************************************************************************/




/*-h-static VOID unrrt_sgl_entry(DEV_ENT *tm)
**
**  Remove specified TM from the resource table.  
**  Fields base and flt_code are preserved for use by callers.
*/
static VOID unrrt_sgl_entry(DEV_ENT *tm)
    {
    tm->here     = NO ;
    tm->loaded   = NO ;

    tm->apdisp   = ill_tm_apk ;
    tm->ckdisp   = ill_tm_cky ;
    tm->get_data = ill_rd ;
    tm->init     = ill_tm_init ;
    tm->rd_alarms= ill_rd ;
    tm->next     = NULL ;
    tm->first    = NULL ;

    if (tm->order != NULL)
        {
        tcfree (tm->order) ;    /* Assumed to be a singly allocated structure */
        tm->order = NULL ;
        }
            /* 
            ** NOTE: The tm's data_space field cannot be initialized or cleared
            **          since it may contained multiply allocated structures and
            **          links.  If not needed it is a minor waste of memory.
            **          Otherwise there should be an init routine to handle it.
            */
    }
 

/*-h-static VOID rrt_sgl_entry(DEV_ENT *tm)
**
**  Add specified TM to the resource table.
**  The TM is marked 'loaded' only if TC-based (since the code is already in the TC)
**  and the initialization routine, if any, is run.
*/
static VOID rrt_sgl_entry(DEV_ENT *tm)
    {
    tm->here     = YES ;
    tm->loaded   = tm->tc_based ;
    tm->flt_code = STS_OK ;

#ifdef ASSUME_LOAD_INIT_WORKS
    tm->apdisp   = apdisp ;
    tm->ckdisp   = ckdisp ;
    tm->get_data = NULL ;   /* Not necessarily used, but shouldn't a routine be here ? */
    tm->rd_alarms= NULL ;   /* Not necessarily used, but shouldn't a routine be here ? */
#endif

    tm->next     = NULL ;
    tm->first    = NULL ;

    if (tm->order != NULL)
        {
        tcfree (tm->order) ;    /* Assumed to be a singly allocated structure */
        tm->order = NULL ;
        }
            /* 
            ** NOTE: The tm's data_space field cannot be initialized or cleared
            **          since it may contained multiply allocated structures and
            **          links.  If not needed it is a minor waste of memory.
            **          Otherwise there should be an init routine to handle it.
            */
    }
 

/*-h-LWORD fixrrt_sgl(DSP_MSG *command)
**
**  Called with a resource record to add into the resource table.
**  This is the direct call version, the above one is for DSP_MSG
**  version(the old process model)
**  - single TM version
**  return the status
*/
LWORD fixrrt_sgl(RRT_ENTRY_HDR entry, WORD cctm)
    {                           
    FAST DEV_ENT    *tm = 0;

    /* Check that the tmid is valid.*/
    if (!entry.tmid || (entry.tmid > TM_MAX_DEVICE_CODE))
        {
#ifdef DEBUG_ON
        if (debug_pwrup)
            {
            printf (">>>> fixrrt: BAD TMID (%d) <<<<\n", entry.tmid) ;
            }
#endif
        return TC_BAD_TM_ID;
        }
    /* 
        ** Find the entry in the resource table.
        */
    tm = &(resources.restab [entry.tmid]) ;

    /*
    ** Fill in what is known at this time.
    */
    tm->tmid     = entry.tmid ;
    tm->bank     = entry.bank ;
    tm->tc_based = entry.tc_based ;
    tm->multiple = entry.is_multiple ;

    /* add this into the resource table */
    /* load the tm's base address from the TCIF */
    tm->base.bptr = 0;
#ifdef DEBUG_ON
    if (debug_pwrup)
        {
        printf ("> fixrrt: Single TM's locator (cctm) read as 0x%x\n", cctm) ;
        printf ("        > Single TM's base is %p\n", tm->base.bptr) ;
        }
#endif
    rrt_sgl_entry (tm) ;

    /* Add entry into the tc_crate_data table
     */
    tc_crate_data[Crate_Data_Table_Index(CCTM_To_Crate (cctm))]
        .tm_tab[CCTM_To_TM_EN(cctm)] = tm->tmid ;
        
    if (tm->tc_based)
        {
        tm->loaded = (tm->flt_code == STS_OK) ; /* mark loaded only if init ok */
        if (!tm->loaded)
            unrrt_sgl_entry(tm) ; /* init not ok so remove */
        }
#ifdef DEBUG_ON
    if (debug_pwrup)
        {
        printf ("> New Resource Table Entry:\n") ;
        show_tm_entry (tm) ;
        }
#endif
    if (tm->flt_code != STS_OK)
        return tm->flt_code;
        
   
    return STS_OK;
    }


/*-h-LWORD fixrrt_mult(DSP_MSG *command)
**
**  Called with a resource record to add into the resource table.
**  This is the direct call version, the above one is for DSP_MSG
**  version(the old process model)
**  - multiple TM version
**  return the status
*/
LWORD fixrrt_mult(RRT_ENTRY_HDR entry, WORD* mtm_c)
    {                           
    FAST DEV_ENT    *tm = 0;

    /* Check that the tmid is valid.*/
    if (!entry.tmid || (entry.tmid > TM_MAX_DEVICE_CODE))
        {
#ifdef DEBUG_ON
        if (debug_pwrup)
            {
            printf (">>>> fixrrt: BAD TMID (%d) <<<<\n", entry.tmid) ;
            }
#endif
        return TC_BAD_TM_ID;
        }
    /* 
        ** Find the entry in the resource table.
        */
    tm = &(resources.restab [entry.tmid]) ;

    /*
        ** Fill in what is known at this time.
        */
    tm->tmid     = entry.tmid ;
    tm->bank     = entry.bank ;
    tm->tc_based = entry.tc_based ;
    tm->multiple = entry.is_multiple ;

    if (tm->tc_based)
        {
        tm->loaded = (tm->flt_code == STS_OK) ; /* mark loaded only if init ok */
        if (!tm->loaded)
            unrrt_sgl_entry(tm) ; /* init not ok so remove */
        }
#ifdef DEBUG_ON
    if (debug_pwrup)
        {
        printf ("> New Resource Table Entry:\n") ;
        show_tm_entry (tm) ;
        }
#endif
    if (tm->flt_code != STS_OK)
        return tm->flt_code;           

    return STS_OK;
    }



/*-h- VOID init_resources(VOID)
**
**  This routine initializes the resource tables to the current single
**  headed system.
*/
LWORD init_tc_resources (VOID)
    {
    COUNT   i ;

    //by default,all is the same as resources.tm_all (the old hw_all)
    //it may be changed in intp to set as the program specified resources
    all = resources.tm_all;
    
    if (resources.restab)
        tcfree (resources.restab) ; //free old mem
    if (!(resources.restab = alloc_resource_table ()))
        return (TC_OUT_OF_MEMORY) ;
    

    for (i = 0; i < TM_TABLE_SIZE; i++)
        resources.tm_all [i] .tc_tm = NULL ;
        
//    pr (P_LOG,"> Resource Initialized:\n") ;
//    pr (P_LOG,"\tresources    : 0x%lx\n", (LWORD)(&resources)) ;
//    pr (P_LOG,"\tsys_all      : 0x%lx\n", (LWORD)sys_all) ;

    return STS_OK;
    }




/*-h- VOID gen_mc_resources (VOID)
**
**  This routine generates a system tm list at 'sys_all', at 'nmi_all', and the 'tm_all' lists
**  for each head.  'sys_all' contains a list of all installed TMs (no PH's); nmi contains 'sys_all'
**  as well as the PH's; 'tm_all' lists include only those TMs installed for the head.  The TMs
**  which are shared (i.e. found in more than one resource table) are
**  NOT duplicated in the 'sys_all' or 'nmi_all' lists.
*/
VOID gen_mc_resources (VOID)
    {
    DEV_ENT        *hd_tm_list  [TM_TABLE_SIZE] ;
    DEV_ENT        *sys_tm_list [TM_TABLE_SIZE] ;
    
    COUNT           hd_list_index;
    COUNT           sys_list_index ;
    COUNT           sys_first_this_tm ;
    
    COUNT           i ;
    FAST COUNT      tmid ;
    FAST COUNT      hd = 1; //hard coded
    FAST DEV_ENT   *tm_dev ;
         DEV_ENT   *ph_dev;
    FAST BOOL       already_listed ;

#ifdef DEBUG_ON
    if (debug_pwrup)
        {
        pr (P_LOG,"> gen_mc_resources\n") ;
        }
#endif

    /* 
    ** Initialize the array indexes
    */
    sys_list_index = 0;
        {
        resources.tmid_all.size = 0 ;  /* resources is declared with [MAX_MEAD_NUM + 1] size */
            {
            /* hd_list_index, and ph are declared with [MAX_HEAD_NUM] size */
            hd_list_index = 0 ;
            ph_dev = NULL;
            }
        }

    /*
    ** Create the list of TM DEVs for each head while merging them into the
    ** single large list for the entire system.
    */
    for (tmid = 1; tmid <= TM_MAX_DEVICE_CODE; tmid++)  /* all TMs */
        {
        if ( (tmid != TM_TC_GLOBAL)
/*
** This is a kluge to account for the fact that the following tc-based drivers
** are not ready to handle global opcodes.  A note to this effect has been placed in
** tc_drivers/tc_drvr_misc.c.
** Only TM_TC_GLOBAL should be excluded at this point.
*/
            && (tmid != TM_RS232 )
            && (tmid != TM_TM_MATRIX )
            && (tmid != TM_USER_GPIB )) 
            {
            sys_first_this_tm = sys_list_index ; /* first possible index for this tm */

                {
                tm_dev = &resources.restab[tmid] ;
                
                if (tm_dev->loaded)
                    {
                    if (!(tm_dev->multiple))
                        {
                        resources.tmid_all.member[resources.tmid_all.size] = tmid ;
                        resources.tmid_all.size += 1 ;
                        hd_tm_list [hd_list_index] = tm_dev ;
                        hd_list_index += 1 ;
#ifdef DEBUG_ON
                        if (debug_pwrup)
                            {
                            pr (P_LOG,"  : TM %d added to hd_tm_list\n", tmid) ;
                            }
#endif
/*
** The TM is then added to the system TM list only if it is not already there
** and if it is not a PH_CONTROL.
**
** PH_CONTROLs are not included in the sys_all TM list because it is used mainly for
** broadcasting head activations.  The PH_CONTROL is not required to respond to these
** messages since it can wait to be told of TP activation.  Furthermore, the PH_CONTROL
** may be involved in a menu operation which will prevent it from responding which will
** cause deadlock when the time-out mechanism is shut off.
*/
                        if (tmid != TM_PH_CONTROL)
                            {
                            already_listed = NO ;
                            
                            for (i = sys_first_this_tm; i < sys_list_index; i++)
                                {
                                already_listed = same_tm (tm_dev, sys_tm_list [i]) ;
                                //here we should break if 'already_listed' is true, otherwise it may be false when
                                //check with the next item - yux 07/19/2002
                                if (already_listed)
                                    break;
                                }
                            if (! already_listed)
                                {
                                sys_tm_list [sys_list_index++] = tm_dev ;
#ifdef DEBUG_ON
                                if (debug_pwrup)
                                    {
                                    pr (P_LOG,"  : TM %d added to sys_tm_list\n", tmid) ;
                                    }
#endif
                                }
                            }   /* end of if (tmid != TM_PH_CONTROL */
                        else
                            {
                            ph_dev = tm_dev;    /* sace the PH's for nmi_all generation */
                            }
                        }   /* end if multiple */
                    }   /* end if loaded */
                }   /* end for all HEADs */
            }
        }   /* end for all TMs */

    /* 
    ** Null terminate the dev lists.
    */
    sys_tm_list [sys_list_index] = NULL ;
        {
        hd_tm_list[hd_list_index] = NULL ;
        }

    /* 
    ** Now build the multicast lists. 1st, build sys_all
    */
#ifdef DEBUG_ON
    if (debug_pwrup)
        {
        pr (P_LOG,"gen_mc_resources(): bulding sys_all with length of %d\n", sys_list_index);
        }
#endif

    /* Now, tack on the PH's found to the end of sys_tm_list, and build nmi_all */
        {
        if (ph_dev != NULL)
            {
#ifdef DEBUG_ON
        if (debug_pwrup)
            {
            pr (P_LOG,"\tfound ph_dev (%p)\n", ph_dev);
            }
#endif
            sys_tm_list[sys_list_index++] = ph_dev;
            }
        }
    sys_tm_list [sys_list_index] = NULL ;   /* terminate the new list */
#ifdef DEBUG_ON
    if (debug_pwrup)
        {
        pr (P_LOG,"gen_mc_resources(): bulding nmi_all with length of %d\n", sys_list_index);
        }
#endif

#ifdef DEBUG_ON
    if (debug_pwrup)
        {
        pr (P_LOG," < gen_mc_resources completed.\n") ;
        }
#endif
    }
    

/*-h- static DEV_ENT *alloc_resource_table(VOID)
**
**  This routine allocates a resource table and initializes the entries
**  with default routine entry points.  Returns a pointer to the table.
**  Returns NULL if one could not be allocated.
*/
static DEV_ENT *alloc_resource_table(VOID)
    {
    FAST DEV_ENT *restab ;
    FAST COUNT   n ;

    if (!(restab = (DEV_ENT *)tcalloc (TM_TABLE_SIZE * sizeof(DEV_ENT), 1)))
        {
#ifdef DEBUG_ON
        if (debug_msg)
            pr (P_LOG,"> Could not allocate new resource table.\n") ;
#endif
        return (NULL) ;
        }

    for (n = 0 ; n < TM_TABLE_SIZE ; n++)
        {
        restab [n].tmid       =  n ;
        restab [n].here       = NO ;
        restab [n].loaded     = NO ;
        restab [n].tc_based   = NO ;
        restab [n].use_socket = NO ;
        restab [n].multiple   = NO ;
        restab [n].bank       =  0 ;
        restab [n].ckdisp     = ill_tm_cky ;
        restab [n].apdisp     = ill_tm_apk ;
        restab [n].get_data   = ill_rd ;
        restab [n].init       = ill_tm_init ;
        restab [n].rd_alarms  = ill_rd ;
        restab [n].base.bptr  = NULL ;
        restab [n].data_space = NULL ;
        restab [n].order      = NULL ;
        restab [n].next       = NULL ;
        restab [n].first      = NULL ;
        restab [n].flt_code   = STS_OK ;
        memset(&restab[n].tmArchData, 0, sizeof(restab[n].tmArchData)); //init arch data
        }
    return (restab) ;
    }

