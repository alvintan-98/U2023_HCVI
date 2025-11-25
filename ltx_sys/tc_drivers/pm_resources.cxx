/*
** pm_resources.c    -- PaceMaker driver resource management code.
**
**
**   This source file is the property of LTX Corporation.
**             Copyright 1986-1994, LTX Corporation
** 
**
**  Revision History:
**  
 *	99-05-19	aday	Cadence / Envision speedup project
**  06-28-94    bkd     Fixed pm_allot_hw() to pass pm_data_ptr->available_resources.all
**                          into printf instead of pm_data_ptr->available_resources to
**                          stop the GNU compiler warnings.
**  12-10-91    HCM     Moved pm_dut_mux_config from pm_drvr.c and made it .
**  12-10-91    FLB     Changed to be ANSI compliant.
**  09-27-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
**                          Added tc_dbg_macros.h to include list
**  03-16-90    FLB     Created file and routines to help with head muxing.
*/

#include  <stdio.h>
#include "include/ltx_std.h"
#include "include/tc_dbg_macros.h"
#include "include/head_util.h"
#include "include/tc_tm_ss.h"
#include "include/pm_defs.h"      
#include "include/pm_status_page.h"
#include "include/pm_data.h"
#include "include/pm_macros.h"
#include "include/global_opcodes.h"
#include "include/pm_opcodes.h"
#include "include/status.h"
#include "include/tc_sts.h"
#include "include/align.hxx"
#include "include/pm_sts.h"
#include "include/tm_types.h"
#include "include/rrt.h"
#include "include/busses.h"
#include "include/cctm_conv.h"
#include "include/pwrup_types.h"
#include "include/rrt_conv.h"
#include "include/dut_mux.h" 
#include "include/pm_clk_gen.ph"
#include "include/pm_global_data.ph"
#include "include/tc_setdbg.ph"
#include "include/pm_resources.ph"
#include "include/tc_pr.h"


#define hd_conn_status(sh)   ((sh) ? SHARED_CONN_ALLOT : UNSHARED_CONN_ALLOT)
extern BOOL using_sim;

static LWORD worst_status(LWORD sts1, LWORD sts2);
static LWORD proc_conn(ALLOTMENT_CONN_TYPE *sys_conn, WORD req_conn_val, BYTE res_bit_mask, BOOL shared);
static LWORD proc_res_allot(PM_ALLOT_UNION res_set, WORD res_cnt, BOOL required, BOOL shared);
static LWORD resource_allotment(WORD res_cnt);
                                             

/*-h- static LWORD worst_status (sts1, sts2)
**
**      FAST LWORD  sts1;
**      FAST LWORD  sts2;
**
** returns the more severe status of the two passed in.  
** This routine is meant to help with the updating of status so that the final outcome
** is the worst one returned after evaluating the various resource sets.  The
** expected statuses in order from good to bad are:
** 
**      STS_OK, PM_RES_IN_USE, PM_REQ_RES_MISSING, PM_BAD_APK
** 
**      All other statuses are considered worst that these.
*/
static LWORD worst_status(LWORD sts1, LWORD sts2)
    {
    FAST LWORD  status;

    switch (sts1)
        {
        case STS_OK:
            status = sts2;
            break;
        case PM_REQ_RES_IN_USE:
            if (sts2 != STS_OK)
                status = sts2;
            else
                status = sts1;
            break;
        case PM_REQ_RES_MISSING:
            switch (sts2)
                {
                case STS_OK:
                case PM_REQ_RES_IN_USE:
                    status = sts1;
                    break;
                default:
                    status = sts2;
                    break;
                }
            break;
        default:
            status = sts1;
            break;
        }
    return (status);
    }
                                                 

/*-h- static LWORD proc_conn (sys_conn, req_conn, res_bit_mask, shared)
**
**      FAST ALLOTMENT_CONN_TYPE   *sys_conn;    
**      FAST WORD                   req_conn_val;
**      FAST BYTE                   res_bit_mask;
**      FAST BOOL                   shared;      
**  
** This routine is used to determine the validity of a request to reserve a resource
** connection in the PM.
*/
static LWORD proc_conn(ALLOTMENT_CONN_TYPE *sys_conn, WORD req_conn_val, BYTE res_bit_mask, BOOL shared)
    {
    FAST PM_DATA_SPACE_TYPE *pm_data_ptr = cur_pm_data_ptr;
    FAST LWORD               status      = STS_OK;
    FAST BOOL                in_use;

    if ((pm_data_ptr->available_resources.sw_s.clk_gen.s
                                    .cg_resources & res_bit_mask) == 0)
        {
        status = PM_REQ_RES_MISSING;
        }
    else
        {
        if (shared)
            {
            in_use = ((pm_data_ptr->unshared_shadow_data.unshared_resources.sw_s
                                        .clk_gen.s.cg_resources & res_bit_mask) != 0);
            }
        else
            {
            in_use = ((pm_data_ptr->unshared_shadow_data.allotted_resources.sw_s
                                        .clk_gen.s.cg_resources & res_bit_mask) != 0);
            }
        if (in_use)
            {
            status = PM_REQ_RES_IN_USE;
            }
        else switch (sys_conn->conn_status)
            {
            case NO_CONN_ALLOT:
                sys_conn->conn_status = hd_conn_status(shared);
                sys_conn->connection  = req_conn_val;
                break;
            case MULT_CONN_ALLOT:
                if (shared)
                    status = PM_REQ_RES_IN_USE;
                break;
            case SHARED_CONN_ALLOT:
                if (sys_conn->connection == req_conn_val)
                    {
                    if (!shared)
                        sys_conn->conn_status = UNSHARED_CONN_ALLOT;
                    }
                else
                    {
                    if (shared)
                        {
                        sys_conn->conn_status = MULT_CONN_ALLOT;
                        }
                    else
                        {
                        status = PM_REQ_RES_IN_USE;
                        }
                    }
                break;
            case UNSHARED_CONN_ALLOT:
                if (sys_conn->connection != req_conn_val)
                    {
                    status = PM_REQ_RES_IN_USE;
                    }
                break;
            default:
                status = PM_BAD_APK;
                break;
            }
        }
    return (status);
    }
                                   

/*-h- static LWORD proc_res_allot (res_set, res_cnt, required, shared)
**  
**      FAST LWORD               res_set;
**           WORD                res_cnt;
**      FAST BOOL                required;
**      FAST BOOL                shared;
**  
**  processes resource allotments so as to prevent those not available as requested
**  to not become allotted.  The bits corresponding to a connection are first masked
**  and then the set is processed simply as a set of bits.
**  Returns proper status when a requirement cannot be met.
*/
static LWORD proc_res_allot(PM_ALLOT_UNION res_set, WORD res_cnt, BOOL required, BOOL shared)
    {
    FAST PM_DATA_SPACE_TYPE *pm_data_ptr = cur_pm_data_ptr;
    FAST PM_SHADOW_TYPE     *shadow_ptr  = cur_pm_data_ptr->shadow_ptr;
    FAST PM_ALLOT_UNION      app_res;
    FAST WORD                cg_conns;
    FAST WORD                con_val;
    FAST LWORD               status      = STS_OK;
    FAST LWORD               c_status    = STS_OK;

    DEBUG_CODE( if (DBG_PM_RESOURCES) )
        {
        DEBUG_CODE( pr (P_LOG,"      proc_res_allot: %s, %s, %d bits in 0x%08lx", (required ? "req" : "opt"), (shared   ? "shared" : "UNshrd"), res_cnt, res_set.all); )
        }

    cg_conns = (WORD) res_set.sw_s.clk_gen.s.cg_conn_map;

    res_set.sw_s.clk_gen.s.cg_conn_map = 0;    /* remove cg_conn_map */

    if (res_set.all != (res_set.all & pm_data_ptr->available_resources.all))
        {
            /* something is not available in system */
        if (required)
            {
                /* should probably save missing resources here for inspection */
            status = PM_REQ_RES_MISSING;
            }
            /* remove missing resources from set */
        res_set.all &= pm_data_ptr->available_resources.all;
        }

    if (shared) /* only those which other heads won't share are important */
        {
        app_res.all = pm_data_ptr->unshared_shadow_data.unshared_resources.all;

            /* now mark any allotted CG connections to prevent attempted use */

        if (pm_data_ptr->unshared_shadow_data.cg_ref_conn.conn_status  == UNSHARED_CONN_ALLOT)
            app_res.sw_s.clk_gen.s.cg_resources |= PM_CG_REF_RES_BIT;
        if (pm_data_ptr->unshared_shadow_data.dds_ref_conn.conn_status == UNSHARED_CONN_ALLOT)
            app_res.sw_s.clk_gen.s.cg_resources |= PM_DDS_REF_RES_BIT;
        }
    else /* all resources in use elsewhere are important */
        {
        app_res.all = pm_data_ptr->unshared_shadow_data.allotted_resources.all;

            /* now mark any allotted CG connections to prevent attempted use */

        if (pm_data_ptr->unshared_shadow_data.cg_ref_conn.conn_status  != NO_CONN_ALLOT)
            app_res.sw_s.clk_gen.s.cg_resources |= PM_CG_REF_RES_BIT;
        if (pm_data_ptr->unshared_shadow_data.dds_ref_conn.conn_status != NO_CONN_ALLOT)
            app_res.sw_s.clk_gen.s.cg_resources |= PM_DDS_REF_RES_BIT;
        }

    if (res_set.all != (res_set.all & (~app_res.all)))
        {
            /* something is already being used and cannot be shared */

                /* should probably save unsharable resources here for inspection */

            /* remove unsharable resources so they won's become allotted */
        res_set.all &= (~app_res.all);

        if (status == STS_OK)
            status = PM_REQ_RES_IN_USE; /* only if there are none missing */
        }
    shadow_ptr->allotted_resources.all |= res_set.all;
    if (!shared)
        shadow_ptr->unshared_resources.all |= res_set.all;

            /********************************************************/
            /* Now process the allotted clock generator connections */
            /********************************************************/
        /* clock gen ref */
    if (res_cnt > (8 * sizeof(PM_LINES_ALLOT_TYPE)))
        {   /* There are clock gen connections to be handled */

        con_val = (cg_conns & PM_CG_REF_CONN_BITS);
        if (con_val != 0)
            {   /* There is a clock gen reference connection to be handled here */
            
            c_status = proc_conn ( &(pm_data_ptr->unshared_shadow_data.cg_ref_conn)
                                                , con_val, PM_CG_REF_RES_BIT, shared );
            if (c_status == STS_OK)
                {
                shadow_ptr->cg_ref_conn.connection  = con_val;
                shadow_ptr->cg_ref_conn.conn_status = hd_conn_status(shared);
                }
            else    /* something is wrong; update status if appropriate */
                {
                status = worst_status (status, c_status);
                }
            }
            /* DDS ref */
        if (res_cnt == (8 * (sizeof(PM_LINES_ALLOT_TYPE) + sizeof(PM_CG_ALLOT_TYPE))))
            {   /* There is a DDS gen reference connection to be handled here */
            
            con_val = ((cg_conns & PM_DDS_REF_CONN_BIT) ? PM_DDS_PLL_REF : PM_DDS_CL_G_REF);
            c_status = proc_conn ( &(pm_data_ptr->unshared_shadow_data.dds_ref_conn)
                                                , con_val, PM_DDS_REF_RES_BIT, shared );
            if (c_status == STS_OK)
                {
                shadow_ptr->dds_ref_conn.connection  = con_val;
                shadow_ptr->dds_ref_conn.conn_status = hd_conn_status(shared);
                }
            else    /* something is wrong; update status if appropriate */
                {
                status = worst_status (status, c_status);
                }
            }
        }
    DEBUG_CODE( if (DBG_PM_RESOURCES) )
        {
        DEBUG_CODE( pr (P_LOG,"; ret_sts 0x%08lx\n", status); )
        }
    return (status);
    }


/*-h- static PM_ALLOT_UNION resource_allotment (res_cnt)
**
**      FAST WORD   res_cnt;    / * number of significant bits in allotment * /
**  
**  This routine handles getting the set of allotted resources from the action
**  packet.  It assumes that there is a set there and that the set in is one of
**  two possible size formates: clocks or clocks and clock generator.
**  
**  NOTE that this routine is actually declared to return an LWORD to overcome
**  a bug in the WC20 compiler which can't handle structure assignments!?!
*/
static LWORD resource_allotment(WORD res_cnt)
    {
    FAST PM_ALLOT_UNION      resource_set;
    
    resource_set.sw_s.clocks.all = *((WORD *) pm_apk_ptr);
    pm_apk_ptr               += sizeof( WORD );

    if (res_cnt > (8 * sizeof(PM_LINES_ALLOT_TYPE)))
        {   /* There are clock generator resources allotted also */
        resource_set.sw_s.clk_gen.all = *((WORD *) pm_apk_ptr);
        pm_apk_ptr                += sizeof( WORD );
        }                   
    else    /* There are no clock generator resources allotted */
        {
        resource_set.sw_s.clk_gen.all = 0;
        }
    return (resource_set.all);
    }
                                             

/*-h- LWORD pm_allot_hw (VOID)
 *
 * This routine allots the requested PM resources.
 * It verifies that the resources are available for use and faults if they are not.
 * 
 * The form of the action packet is the similar to that currently defined for pin
 * allotment in other TMs:
 * 
 *      (WORD)  [opcode] -- already removed by dispatcher
 *      (WORD)  [number of req shared resources]
 *      (WORDs) [set(s) of req shared resources]     may be 0..2 words here!
 *      (WORD)  [number of opt shared resources]
 *      (WORDs) [set(s) of opt shared resources]     may be 0..2 words here!
 *      (WORD)  [number of req unshared resources]
 *      (WORDs) [set(s) of req unshared resources]   may be 0..2 words here!
 *      (WORD)  [number of opt unshared resources]
 *      (WORDs) [set(s) of opt unshared resources]   may be 0..2 words here!
 *      
 *  The bit mapping of the set(s) is described in pm_defs.h
 *  
 */
LWORD pm_allot_hw (VOID)
    {
    FAST PM_DATA_SPACE_TYPE *pm_data_ptr = cur_pm_data_ptr;
    FAST PM_SHADOW_TYPE     *shadow_ptr  = cur_pm_data_ptr->shadow_ptr;
    FAST WORD                res_cnt;
    PM_ALLOT_UNION           pm_resources;
    FAST WORD                i;
    FAST LWORD               status      = STS_OK;
    FAST LWORD               set_status  = STS_OK;
         BOOL                required;
         BOOL                shared;

    Announce_PM_OP("pm_allot_hw");

#ifdef  DEBUG
        if (DBG_PM_RESOURCES)
        {
            pr (P_LOG,"    : Starting with 0x%08lx available, 0x%08lx allotted, 0x%08lx unshared\n" 
                            , pm_data_ptr->available_resources.all
                            , pm_data_ptr->unshared_shadow_data.allotted_resources.all
                            , pm_data_ptr->unshared_shadow_data.unshared_resources.all
              );
            pr (P_LOG,"                    cg_ref_conn:  conn_status = %d, conn = %d\n"
                            , pm_data_ptr->unshared_shadow_data.cg_ref_conn.conn_status
                            , pm_data_ptr->unshared_shadow_data.cg_ref_conn.connection
              );
            pr (P_LOG,"                    dds_ref_conn: conn_status = %d, conn = %d\n"
                            , pm_data_ptr->unshared_shadow_data.dds_ref_conn.conn_status
                            , pm_data_ptr->unshared_shadow_data.dds_ref_conn.connection
              );
            pr (P_LOG,"    : This head has 0x%08lx allotted, 0x%08lx unshared\n"
                            , shadow_ptr->allotted_resources.all
                            , shadow_ptr->unshared_resources.all
              );
            pr (P_LOG,"                    cg_ref_conn:  conn_status = %d, conn = %d\n"
                            , shadow_ptr->cg_ref_conn.conn_status
                            , shadow_ptr->cg_ref_conn.connection
              );
            pr (P_LOG,"                    dds_ref_conn: conn_status = %d, conn = %d\n"
                            , shadow_ptr->dds_ref_conn.conn_status
                            , shadow_ptr->dds_ref_conn.connection
              );
        }
#endif

        /* remove current resource allotments */
    status = pm_clear_resource_allotments (pm_data_ptr);

#ifdef  DEBUG
    if (DBG_PM_RESOURCES)
        {
        pr (P_LOG,"    : Clearing head allotments yields 0x%08lx allotted, 0x%08lx unshared\n"
                            , pm_data_ptr->unshared_shadow_data.allotted_resources.all
                            , pm_data_ptr->unshared_shadow_data.unshared_resources.all
              );
        pr (P_LOG,"                    cg_ref_conn:  conn_status = %d, conn = %d\n"
                            , pm_data_ptr->unshared_shadow_data.cg_ref_conn.conn_status
                            , pm_data_ptr->unshared_shadow_data.cg_ref_conn.connection
              );
        pr (P_LOG,"                    dds_ref_conn: conn_status = %d, conn = %d\n"
                            , pm_data_ptr->unshared_shadow_data.dds_ref_conn.conn_status
                            , pm_data_ptr->unshared_shadow_data.dds_ref_conn.connection
              );
        }
#endif

/*********************************************
 * Now process the action packet information *
 *********************************************/

    for (i = 1; i <= 4; i++)    /* There are 4 different sets to be processed */
        {
        res_cnt  = *((WORD *) pm_apk_ptr);   /* number of significant bits of resources */
        pm_apk_ptr += sizeof( WORD );
        
        if (res_cnt != 0)
            {
            pm_resources.all = resource_allotment(res_cnt);
    
            switch (i)
                {
                case 1:             /* process required shared resources */
                    required = YES;
                    shared   = YES;
                    break;
                case 2:             /* process optional shared resources */
                    required = NO;
                    shared   = YES;
                    break;
                case 3:             /* process required UNshared resources */
                    required = YES;
                    shared   = NO;
                    break;
                case 4:             /* process optional UNshared resources */
                    required = NO;
                    shared   = NO;
                    break;
                default:
                    status = PM_BAD_APK;
                                /* prevent additional errors while processing the set */
                    required = NO;
                    shared   = NO;
                    break;
                }
            status 
                = worst_status 
                    ( status
                      , proc_res_allot (pm_resources, res_cnt, required, shared)
                    );
            }
        }

        /* Now update the global resource allotments */
    pm_data_ptr->unshared_shadow_data.unshared_resources .all
                                   |= shadow_ptr->unshared_resources.all;
    pm_data_ptr->unshared_shadow_data.allotted_resources .all
                                   |= shadow_ptr->allotted_resources.all;

#ifdef  DEBUG
    if (DBG_PM_RESOURCES)
        {
        pr (P_LOG,"    : Ended up with 0x%08lx available, 0x%08lx allotted, 0x%08lx unshared\n"
                            , pm_data_ptr->available_resources.all
                            , pm_data_ptr->unshared_shadow_data.allotted_resources.all
                            , pm_data_ptr->unshared_shadow_data.unshared_resources.all
              );
        pr (P_LOG,"                    cg_ref_conn:  conn_status = %d, conn = %d\n"
                            , pm_data_ptr->unshared_shadow_data.cg_ref_conn.conn_status
                            , pm_data_ptr->unshared_shadow_data.cg_ref_conn.connection
              );
        pr (P_LOG,"                    dds_ref_conn: conn_status = %d, conn = %d\n"
                            , pm_data_ptr->unshared_shadow_data.dds_ref_conn.conn_status
                            , pm_data_ptr->unshared_shadow_data.dds_ref_conn.connection
              );
        pr (P_LOG,"    : This head has 0x%08lx allotted, 0x%08lx unshared\n"
                            , shadow_ptr->allotted_resources.all
                            , shadow_ptr->unshared_resources.all
              );
        pr (P_LOG,"                    cg_ref_conn:  conn_status = %d, conn = %d\n"
                            , shadow_ptr->cg_ref_conn.conn_status
                            , shadow_ptr->cg_ref_conn.connection
              );
        pr (P_LOG,"                    dds_ref_conn: conn_status = %d, conn = %d\n"
                            , shadow_ptr->dds_ref_conn.conn_status
                            , shadow_ptr->dds_ref_conn.connection
              );
        }
#endif

            /* 
             * If all was reserved OK then any allotted connections must be made.
             */
    if (status == STS_OK)
        {
        if (shadow_ptr->cg_ref_conn.conn_status != NO_CONN_ALLOT)
            {
            PM_CL_G_REF_CMD  ref_cmd;
            BYTE            *apk_ptr;

                /* first allot the ref to prevent error caused by use of unreserved res */
            shadow_ptr->allotted_resources.sw_s.clk_gen.s.cg_resources |= PM_CG_REF_RES_BIT;

                /* remember current action packet pointer */
            apk_ptr = pm_apk_ptr;

                /* switch action packet pointer */
            pm_apk_ptr = (BYTE *)(&ref_cmd);
            
                /* setup action packet */
            ref_cmd.clock_ref = shadow_ptr->cg_ref_conn.connection;
            
                /* dispatch the action packet */
            status = pm_cl_g_ref ();

                /* put back action packet pointer */
            pm_apk_ptr = apk_ptr;
            
            if (status != STS_OK)
                pr (P_LOG,"\n>>>Something is wrong with allotted CG_REF connection (0x%08lx)<<<\n\n"
                                                                        , status);
                /* Now UNallot the ref allotted to prevent error during connect */
            shadow_ptr->allotted_resources.sw_s.clk_gen.s.cg_resources &= ~PM_CG_REF_RES_BIT;
            }
        }
    if (status == STS_OK)
        {
        if (shadow_ptr->dds_ref_conn.conn_status != NO_CONN_ALLOT)
            {
            PM_DDS_REF_CMD   ref_cmd;
            BYTE            *apk_ptr;

                /* first allot the ref to prevent error caused by use of unreserved res */
            shadow_ptr->allotted_resources.sw_s.clk_gen.s.cg_resources |= PM_DDS_REF_RES_BIT;

                /* remember current action packet pointer */
            apk_ptr = pm_apk_ptr;

                /* switch action packet pointer */
            pm_apk_ptr = (BYTE *)(&ref_cmd);

                /* setup action packet */
            ref_cmd.dds_ref = shadow_ptr->dds_ref_conn.connection;

                /* dispatch the action packet */
            status = pm_dds_ref ();

                /* put back action packet pointer */
            pm_apk_ptr = apk_ptr;
            
            if (status != STS_OK)
                pr (P_LOG,"\n>>>Something is wrong with allotted DDS_REF connection (0x%08lx)<<<\n\n"
                                                                        , status);
                /* Now UNallot the ref allotted to prevent error during connect */
            shadow_ptr->allotted_resources.sw_s.clk_gen.s.cg_resources &= ~PM_DDS_REF_RES_BIT;
            }
        }
    return (status);
    }


/*-h- LWORD pm_clear_resource_allotments (pm_data_ptr)
** 
**      FAST PM_DATA_SPACE_TYPE *pm_data_ptr;
** 
** This routine is meant to be used to clear the resource allotments as is
** needed when a head is initialized.
*/
LWORD pm_clear_resource_allotments(PM_DATA_SPACE_TYPE *pm_data_ptr)
    {
    FAST PM_SHADOW_TYPE     *shadow_ptr = pm_data_ptr->shadow_ptr;
    FAST WORD                i;
    FAST LWORD               cgr_status = STS_OK;
    FAST LWORD               dds_status = STS_OK;
    FAST LWORD               status     = STS_OK;
         BOOL                shared;

        /* reinitialize the allotment for this head */
    pm_init_resource_allotment (shadow_ptr);

/****************************************************** 
 * Since resources can be allotted by multiple heads, *
 * the total allotment must be redetermined.          *
 ******************************************************/
        /* reinitialize the allotment for all heads */
    pm_init_resource_allotment (&pm_data_ptr->unshared_shadow_data);

    for (i = 0; i < MAX_HEAD_NUM; i++)
        {
        pm_data_ptr->unshared_shadow_data.allotted_resources.all
                            |= pm_data_ptr->shadow_data[i].allotted_resources.all;
        pm_data_ptr->unshared_shadow_data.unshared_resources.all
                            |= pm_data_ptr->shadow_data[i].unshared_resources.all;

        if ((pm_data_ptr->shadow_data[i].cg_ref_conn.conn_status) != NO_CONN_ALLOT)
            {
            shared = ((pm_data_ptr->shadow_data[i].cg_ref_conn.conn_status) == SHARED_CONN_ALLOT);
            cgr_status 
                = proc_conn 
                    ( &(pm_data_ptr->unshared_shadow_data.cg_ref_conn)
                      , pm_data_ptr->shadow_data[i].cg_ref_conn.connection
                      , PM_CG_REF_RES_BIT
                      , shared
                    );
            }
        if ((pm_data_ptr->shadow_data[i].dds_ref_conn.conn_status) != NO_CONN_ALLOT)
            {
            shared = ((pm_data_ptr->shadow_data[i].dds_ref_conn.conn_status) == SHARED_CONN_ALLOT);
            dds_status 
                = proc_conn 
                    ( &(pm_data_ptr->unshared_shadow_data.dds_ref_conn)
                      , pm_data_ptr->shadow_data[i].dds_ref_conn.connection
                      , PM_DDS_REF_RES_BIT
                      , shared
                    );
            }
        if ((cgr_status | dds_status) != STS_OK)
            {
            pr (P_LOG,"ERROR: in PM allotted connections structures (0x%08lx, 0x%08lx) at hd %d.\n",
                                            cgr_status, dds_status, i);
            status     = worst_status (status, cgr_status);
            status     = worst_status (status, dds_status);
            cgr_status = STS_OK;
            dds_status = STS_OK;
            }
        }
    return (status);
    }           


/*-h- VOID pm_init_resource_allotment (shadow_ptr)
** 
**      FAST PM_SHADOW_TYPE     *shadow_ptr;
** 
** This routine simply initializes the indicated shadow's allotments to nothing
** as is needed by power up initialization.
*/
VOID pm_init_resource_allotment(PM_SHADOW_TYPE *shadow_ptr)
    {
    shadow_ptr->unshared_resources.all   = 0;
    shadow_ptr->allotted_resources.all   = 0;
    shadow_ptr->cg_ref_conn.conn_status  = NO_CONN_ALLOT;
    shadow_ptr->cg_ref_conn.connection   = 0;
    shadow_ptr->dds_ref_conn.conn_status = NO_CONN_ALLOT;
    shadow_ptr->dds_ref_conn.connection  = 0;
    }
                                                                 

/*-h- PM_ALLOT_UNION pm_sharable_resources (shadow_ptr)
**
**      FAST PM_SHADOW_TYPE     *shadow_ptr;
**  
**  This routine handles getting the set of resources which the indicated
**  shadow structure is willing to share.  It handles the situation where
**  a connection may exist as shared or unshared.
**  
**  NOTE that this routine is actually declared to return an LWORD to overcome
**  a bug in the WC20 compiler which can't handle structure assignments!?!
*/
LWORD pm_sharable_resources(PM_SHADOW_TYPE *shadow_ptr)
    {
    FAST PM_ALLOT_UNION      resource_set;
    
        /* start by ignoring the possibility of connection allotments */
    resource_set.all = PM_ALL_RES_MASK & (~(shadow_ptr->unshared_resources.all));
    
        /* Now remove any unsharable connections which have been allotted */

    if (shadow_ptr->cg_ref_conn.conn_status == UNSHARED_CONN_ALLOT)
        resource_set.sw_s.clk_gen.s.cg_resources &= ~PM_CG_REF_RES_BIT;

    if (shadow_ptr->dds_ref_conn.conn_status == UNSHARED_CONN_ALLOT)
        resource_set.sw_s.clk_gen.s.cg_resources &= ~PM_DDS_REF_RES_BIT;

    return (resource_set.all);
    }                                                        


/*-h- LWORD pm_dut_mux_config ()
** 
** Initializes the dut mux driver shadow and hardware.
**
**  Revision History:
**
**  12-10-91    HCM     Moved pm_dut_mux_config from pm_drvr.c and changed 
**                       to IMPORT (ANSI Task Force
**
*/
LWORD pm_dut_mux_config (VOID)
    {                             
    PM_DUT_MUX_CONFIG_T         pm_dut_mux_config;
    FAST PM_SHADOW_TYPE        *pm_shadow ;
    FAST LWORD                  status = STS_OK;
    HEAD_ID_TYPE                hd; //use the head number passed in

    memcpy(&pm_dut_mux_config, pm_apk_ptr, sizeof(PM_DUT_MUX_CONFIG_T));
    pm_apk_ptr  += sizeof(PM_DUT_MUX_CONFIG_T);

    hd =  pm_dut_mux_config.head;

    /*    DEBUG_CODE( if (debug_pm) )*/
    DEBUG_CODE( pr (P_LOG, " pm: dut_mux_config (hd => %d, base => 0x%08lx)\n", pm_dut_mux_config.head, pm_dut_mux_config.base) ; )

    if (pm_dut_mux_config.head != 1)
        {
        status = TC_BAD_HEAD_NUM ;
        }
    else
        {
        pm_shadow = &(cur_pm_data_ptr->shadow_data[hd - 1]) ;

        pm_shadow->dut_mux_base             = pm_dut_mux_config.base ;
        pm_shadow->cur_state.dut_mux_shadow = PDM_ALL_CLEAR ;
        /* #if defined( SUN_TCOS ) */
        if( !using_sim )
            *(pm_shadow->dut_mux_base)          = PDM_ALL_CLEAR ;
        /* #endif */
        }
    return (status) ;
    }



