/*
**      This source file is the property of LTX Corporation.
**          Copyright 1988-1994, LTX Corporation, Westwood, MA.
**
**
**  tc_resources.c  ---   TC Resource Routines.
**
** Revision History:
**
**  02-07-22    ming    ALIGNMENT: Changed to use tc_msg.
**  01-01-27    pssm    SPR LTXun15188 - handling of 'first' field in 'DEV_ENT'
**  98-05-14    ll      Added tc_tm_addr_info()
**  97-04-29    gjr     Added tc_resources_remote()
**  06-24-94    bkd     Changed initialization of nmi_all and sys_all from {0} to
**                          {{0,0}} to stop GNU compiler warnings.  (This is the 
**                          correct way to initialize this union, anyway).
**                      Changed 2 uses of mtmpt->base in show_resources() to be
**                          mtmpt->base.bptr since gnu compiler wouldn't let
**                          TM_DEV_BASE_T be passed through '...' of printf statement.
**  04-09-94    pk      SPR #5075 - add MC_MEMBER_LIST nmi_all which is used in
**                          tm_nmi() to do a crate by crate vectored read for any
**                          TM with it's NMI bit set - we can't use any of the
**                          existing MC_MEMBER_LIST's because they are either
**                          head oriented, or don't include the PH controllers
**                          (sys_all) for various existing and probably valid reasons
**  04-13-92    FLB     Added tmid_list so that a list of all tmids would be available
**                          at runtime without having to search the res_tab.
**  01-06-92    FLB     Added routine ph_base_addr to help solve MRI bug caused
**                          by coding array index calculations when the array is indexed.
**                          This routine can be deleted when the bug is fixed.  It is
**                          only called by a macro in rrt_conv.h.
**  11-19-91    FLB     Moved routines show_tm_entry, tm_name and same_tm to here
**                          from tc_fixrrt.c because they fit better here.
**                      Moved routines init_resources, init_head_resources,
**                          gen_mc_resources and alloc_resource_table from here to 
**                          tc_fixrrt.c because they fit better there.
**  11-16-91    FLB     Moved routines set_head_ct, set_current_head and 
**                          clr_current_head to new file tc_muxing in order to reduce 
**                          the prototype coupling.
**  11-12-91    FLB     Moved head to tc_runtimes because it fits there better
**                          and reduces the prototype coupling.
**  10-18-91    FLB     Converted code to be ANSI compliant.
**  10-02-91    FLB     Obsoleted routines ill_rd and dummy_ra as well as null_data
**                          since they have been moved to new tm_setup.c file.
**  09-25-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
**                          Added tc_dbg_macros.h to include list
**  10-24-89    FLB     Changed routine gen_mc_resources to not include TM_RS232,
**                          TM_TM_MATRIX and TM_USER_GPIB in any of the multicast
**                          lists.  This is a kluge until the drivers can be upgraded
**                          to know about the global opcodes, etc.
**  10-02-89    FLB     Obsoleted routine sim_restab_init since it is no longer needed.
**  09-25-89    FLB     Changed init_resources to properly initialize the resources
**                          records since the new apollo compiler seems to ignore the
**                          '= {0}'.
**  09-22-89    FLB     Changed routine alloc_resource_table to properly initialize the
**                          new head_set field.
**  09-01-89    FLB     Changed routine init_resources to call init_crate_data
**                          since the crate_data table is actually considered part of
**                          the TC's reaources.
**  08-31-89    FLB     Changed routine set_head_count to accept a HEAD_COUNT_TYPE
**                          rather than an int since that is what is passed in.
**                      Changed routine set_current_head to not have a second argument
**                          (of type BOOL) to indicate that the TMs should be informed
**                          but to always inform them if the PH_CONTROL is ready.
**                          Also changed the expected type of the head_num argument
**                          from WORD to HEAD_ID_TYPE since that is what is passed.
**  08-30-89    FLB     Altered routine set_current_head to use new routine ph_ready_check
**                          to ensure that the PH_CONTROL is ready before asking
**                          the other TMs to set their current head.
**  08-23-89    FLB     Altered gen_mc_resources to prevent TM_PH_CONTROL from being
**                          installed as a member of the sys_all multicast list.
**  08-22-89    FLB     Added some debug output to set_current_head when tm_set_head 
**                          fails.
**  08-17-89    FLB     Changed tc_state to tp_state since a tc_state.h already exists 
**                          in INTEG.
**  08-17-89    FLB     Changed routines set_current_head and clr_current_head to call
**                          set_tc_state so that the tc will be in the proper state.
**  08-14-89    FLB     Changed routine set_current_head to return an error status if
**                          another head is already set.
**                      Obsoleted the res_tab_alt_head since there is no need for it.
**  07-13-89    FLB     Obsoleted routines dev_ptr and dev_ptr_alt_head since they 
**                          assumes that a head is active which is not always a valid 
**                          assumption.  They have therefore been replaced by the 
**                          cctm_to_tmid routine in tc_crate_data.c.  Original users
**                          will have to obtain the pertinent DEV_ENT from resources
**                          as is appropriate to their needs.
**  06-21-89    FLB     Replaced routine gen_sys_all with routine gen_mc_resources
**                          because this routine now generates all the required
**                          multicast resource lists.
**                      Changed the type of all and hw_all from (WORD *) to
**                          (MC_LIST_MEMBER *) now that this definition exists, it
**                          makes things clearer.
**                      Changed type of sys_all from an array of WORDs to and array of
**                          MC_LIST_MEMBERs and the size of this array from 256 to
**                          (MAX_HEAD_NUM * TM_TABLE_SIZE) so that its size would
**                          change automatically as these definitions change.
**                      Changed routines dev_ptr and dev_ptr_alt_head to use TM_TABLE_SIZE
**                          rather than MAX_TM to indicate the end of the resource table
**                          because this is what is used to define the size of the table
**                          when it is allocated.
**  06-15-89    JFS     Removed special code for DP simulator and stopped marking
**                          tms "here" and "loaded" in sim_restab_init () 
**  06-09-89    FLB     Changed routine set_head_ct from expecting head_ct of type COUNT
**                          to expecting type HEAD_COUNT_TYPE since that is what head_count
**                          is declared as.
**  06-06-89    FLB     Added the include of head_util.h, cctm_conv.h, busses.h and rrt_conv.h
**                          since they are now required.
**                      Changed use of MAX_HEAD to MAX_HEAD_NUM in routines
**                          set_head_ct, show_resources.
**                      Changed use of MAX_HEAD to head_count in routines
**                          set_current_head, get_restab.
**                      Changed type of head from INT to HEAD_ID_TYPE which is what
**                          is expected to use the macros in head_util.h.
**                      Changed routine clr_current_head to use NO_HEAD rather than
**                          ANY_HEAD since the concept of ANY_HEAD no longer exists.
**                      Changed MAX_CRATE to using MAX_CRATE_NUM in routine gen_sys_all.
**                      Changed use of routine cctm_to_base to use of macro CCTM_To_TM_Base
**                          in routines dev_ptr and dev_ptr_alt_head since the routine
**                          has been replaced by this macro.
**  05-19-89    FLB     Moved object head_count to tc_common's library so that the generic
**                          head manipulation routines would have it available to them.
**                      Deleted object kludge_head since it should no longer be needed.
**                      Deleted code to identify multiple tm entries and initialize
**                          tc based drivers from routine alloc_resource_table.  This
**                          code is no longer necessary since the TCIF provides all
**                          the necessary information to the TC when fixrrt is called.
**                          The initialization of the TC drivers will be done with
**                          a single tc_driver_init routine.
**  05-11-89    FLB     Added installation of the dma transfer routine as the
**                          base address of the DPC in the sim_restab_init routine.
**  03-20-89    FLB     Added new routine clr_current_head ().
**  02-23-89    FLB     Removed setting of head to 1 and setting current head
**                          in init_resources because the system should come up
**                          set to any head.  The system will not come up right
**                          without a set_head_ct so it is left here unitl tcif
**                          can be changed to always indicate this rather than
**                          only when the head count exceeds 1.
**  02-22-89    FLB     Changed routine current_head to set_current_head to
**                          eliminate confusion about its function.
**  02-17-89    FLB     Changed routines set_head_ct and init_head_resource from 
**                          checking !head_ct to checking head_ct < 1 to catch 
**                          negative head counts.
**  02-09-89    FLB     Altered routine set_current_head to set variable head 
**                          rather than kluge_head.
**                      Altered calculation for the index of the alternate head in
**                          routine set_current_head from using 3 to using MAX_HEAD+1.
**  11-22-88    Dean    Add some debugging output
**  10-18-88    Dean    Add dev_ptr_alt_head so I can find NMI's on inactive head.
**  10-19-88    Dean    Fix resource table debug output -- ignore null restab
**  08-09-88    Sumi    Added gen_sys_all () to generate 'sys_all'.
**                      Moved global 'head' from tc_main.c.
**  07-29-88    Sumi    Original Code.  Some routines moved from tc_rrt.c.
*/

#include <stdio.h>

#include "include/tc_sts.h"
#include "include/rrt.h"
#include "include/tc_pr.h"

#define BTXT(b) (b ? "Y" : "N")

/* TC Resource Globals:
**
**      'resources' contains data for each head indexed by the head number.
**      'res_tab' is the pointer to the current resource table.
**      'sys_all' is the total system TM list NOT INCLUDING the TM_PH_CONTROLs.
**      'hw_all' is the pointer to the current head's TM list including its TM_PH_CONTROL.
**      'all' is the pointer to the current program's global TM list.
**      'all_nmi' is the total system TM list INCLUDING the TM_PH_CONTROLs.
**      'head' is the current head number.
*/
RESOURCES        resources; //global automatically properly initialized
MC_LIST_MEMBER  *all                                    = NULL;
MC_LIST_MEMBER   nmi_all[TM_TABLE_SIZE]  = { 0, 0 };
MC_LIST_MEMBER   sys_all[TM_TABLE_SIZE]  = { 0, 0 };

extern BOOL using_sim;




/*-h- LWORD get_tmid_dev_ent(WORD tmid, COUNT head_num, DEV_ENT **tm_dev)
** 
**  tmid     - The tmid number of the device
**  head_num - Which head?
**  **tm_dev - The address of the dev_ent table pointer to be exported
**
**  This routine gets a device entry from the dev_ent table for the specified
**  LOADED tmid & head.  It returns the status of the function.
*/
LWORD get_tmid_dev_ent(WORD tmid, DEV_ENT **tm_dev)
    {
    DEV_ENT  *local_dev;

    /* Verify that the tmid is valid  */
    if (tmid > TM_MAX_DEVICE_CODE)
        {
        return (TC_BAD_TM_ID)   ;
        }

    local_dev = &(resources.restab[tmid]) ;

    /* CPS driver doesn't not exist; check for PPS driver instead */
    if ( TM_CPS == tmid )
      {
        if ( ! resources.restab[TM_PPS].loaded )
          {
            return ( TC_TM_NOT_PRESENT );
          }
      }
    else if (!local_dev->loaded)
        {
        return (TC_TM_NOT_PRESENT);
        }

    *tm_dev = local_dev;
    
    return (STS_OK);
    }




 
/*-h- VOID show_resources(VOID)
**
**  This routine prints out all of the resource tables.
*/
VOID show_resources(VOID)
    {

#ifdef DEBUG_ON
    WORD       *cmask ;
    INT         i, j;
    DEV_ENT    *tm ;
    TEXT       *txt ;
    COUNT       tmid ;
    DEV_ENT    *mtmpt ;
    
    pr (P_LOG,"> RESOURCES: \n") ;
    /* pr (P_LOG,"\tresources : 0x%lx\n", (LWORD)resources) ;
    pr (P_LOG,"\tres_tab   : 0x%lx\n", (LWORD)restab) ;
    pr (P_LOG,"\ttmid_list : 0x%lx\n", (LWORD)tmid_list) ;
    pr (P_LOG,"\thw_all    : 0x%lx\n", (LWORD)hw_all) ; */
    pr (P_LOG,"\tall       : 0x%lx\n", (LWORD)all) ;
    pr (P_LOG,"\tsys_all   : 0x%lx\n", (LWORD)sys_all) ;
    /* pr (P_LOG,"\thead_count: %d\n", head_count) ;
    pr (P_LOG,"\thead      : %d\n", head) ; */

    pr (P_LOG,"\t\tresources: %p\n", &resources) ;  //32_to_64_porting
    pr (P_LOG,"\t\t->restab : 0x%lx\n", (LWORD)resources.restab) ;

    if (resources.restab)
        {
        tm = resources.restab + 1;
            for (tmid = 1 ; tmid < MAX_TM ; tmid++, tm++)
                {
                txt = ((tm->here && tm->loaded) ? (TEXT *)"present and loaded" : (TEXT *)"present") ;

                if (tm->here)
                    {
                    if (tm->tc_based)
                        pr (P_LOG,"\t\t[%d] %s (tc-based) - %s.\n", tmid,
                                    tmid_to_tmname (tmid), txt) ;
                    else if (tm->multiple)
                        {
                        pr (P_LOG,"\t\t[%d] %s (multiple) - %s.\n", tmid,
                                    tmid_to_tmname (tmid), txt) ;
                        cmask = tm->base.bptr;
                        pr (P_LOG,"\t\t\tcrate mask list:\n");
                        while (*cmask)
                            {
                            pr (P_LOG,"\t\t\t %d %04x\n", *cmask, *(cmask+1));
                            cmask += 2;
                            }
                        pr (P_LOG,"\t\t  bases, read order --\n");
                        mtmpt = tm->next;
                        while (mtmpt)
                            {
                            pr (P_LOG,"\t\t\t0x%lx %ld\n", (LWORD)mtmpt->base.bptr, (LWORD)mtmpt->order);
                            mtmpt = mtmpt->next;
                            }
                        }
                    else
                        pr (P_LOG,"\t\t[%d] %s (%p) - %s.\n", tmid,
                                    tmid_to_tmname (tmid), tm->base.bptr, txt) ;  //32_to_64_porting
                    }
                }
            }
        pr (P_LOG,"\tTM_ALL list:\n");
        for (i = 0; i < TM_TABLE_SIZE; i++) 
            {
        if (resources.tm_all[i].tc_tm != NULL)
            pr (P_LOG,"\t\t%4d: 0x%lx\n", i, (LWORD)resources.tm_all[i].tc_tm) ;
            }
        pr (P_LOG,"\tTMID_ALL list:\n");
    for (i = 0, j = resources.tmid_all.size; i < j; i++) 
            {
            pr (P_LOG,"\t\t%4d\n", resources.tmid_all.member[i]) ;
            }
#endif
    }                       




/*-h- BOOL same_tm(DEV_ENT *tm1, DEV_ENT *tm2)
**
**  This routine returns YES if both DEV_ENTs represent the same TM.
*/
BOOL same_tm(DEV_ENT *tm1, DEV_ENT *tm2)
    {
    BOOL    same ;

            /* First, they must be configured the same way. */

    same = (    ( (tm1->tmid)       == (tm2->tmid) )
             && ( (tm1->tc_based)   == (tm2->tc_based) )
             && ( (tm1->use_socket) == (tm2->use_socket) )
             && ( (tm1->multiple)   == (tm2->multiple) )
             && ( (tm1->bank)       == (tm2->bank) )
           ) ;
    if (same)
        {
        if (tm1->multiple)
            {   
            /*
            ** Multiple TMs must be made up of the same set of single TMs.
            ** Since it is possible that the lists may point toequivalent
            ** DEV_ENTs in different tables, one level of recursion will
            ** be used to finalize the determination.
            */
            tm1 = tm1->next ;
            tm2 = tm2->next ;
            while ( same && ((tm1 != NULL) && (tm2 != NULL)) )
                {
                same = same_tm (tm1, tm2) ;
                tm1  = tm1->next ;
                tm2  = tm2->next ;
                }
            same = same && (tm1 == tm2) ; /* In case one list is shorter */
            }    
        else
            {   
            /*
            ** If they are not multiple TMs, they must also have 
            ** the same base addresses (point to the same hardware).
            */
            same = ( (tm1->base.bptr) == (tm2->base.bptr) ) ;
            }
        }
    return (same) ;
    }

