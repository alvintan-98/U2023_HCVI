/*
** pm_bidir.c    -- PaceMaker bidirectional line driving support code.
**
**
**   This source file is the property of LTX Corporation.
**             Copyright 1986-1994, LTX Corporation
**
** Revision History:
**
**	99-05-19	aday	Cadence / Envision speedup project
**  98-11-02    cheil   Modified proc_bidir_func to always process requests for PM
**                      lines 1-4.
**  98-08-12    cheil   Removed test for allocated lines in alter_pm_bidir_conn in
**                      order to maintain backward compatibility after introduction
**                      of PM Combo
**  06-27-94    bkd     Fixed connection_applicable() to pass tm_ident.tm_ident to printf, 
**                          NOT tm_ident, so GNU compiler will stop complaining.
**  12-10-91    FLB     Changed to be ANSI compliant.
**  09-27-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
**                          Added tc_dbg_macros.h to include list
**  09-21-90    FLB     Changed access to data_space to handle changes made for
**                          stored states.
**                      Added routine store_bidir_state.
**  09-19-90    FLB     Added routines connect_dut and disconnect_dut along with
**                          object dut_mux_bidir_cmd so that the dut_mux connections
**                          can be made internally.
**  09-17-90    FLB     Reordered includes to solve temporary problem with merging
**                          PM and DUT_MUX drivers.
**                      Changed pm_bidir_cmd to use conn_sys = PM_LINE_DEV rather than
**                          0 and BIDIR_REPL_CUR at the SYS rather than the TMID level.
**  03-16-90    FLB     Created file and routines to help with head muxing.
*/

#include <util/ltx_trans_path.h>
#include  <stdio.h>
#include "include/ltx_std.h"
#include "include/head_util.h"
#include "include/busses.h"
#include "include/tm_types.h"
#include "include/rrt.h"
#include "include/cctm_conv.h"
#include "include/pwrup_types.h"
#include "include/rrt_conv.h"
#include "include/tc_tm_ss.h"
#include "include/tc_dbg_macros.h"
#include "include/pm_defs.h"      
#include "include/pm_status_page.h"
#include "include/pm_data.h"
#include "include/pm_macros.h"
#include "include/global_opcodes.h"
#include "include/pm_opcodes.h"
#include "include/status.h"
#include "include/pm_sts.h"
#include "include/tc_util.h"
#include "include/pm_global_data.ph" 
#include "include/tc_crate_data.ph"
#include "include/ltx_std.h"
#include "include/head_util.h"
#include "include/cctm_conv.h"
#include "include/tc_resources.ph"
#include "include/tc_setdbg.ph"
#include "include/pm_bidir.ph"
#include "include/tc_pr.h"

#define NO_CRATE_NUM    (-1)

typedef enum   {TMID, CONN_SYS, CONN_SRC}  LEVEL_TYPE;
typedef enum   {DRIVE, RELEASE}            FUNC_TYPE;
extern BOOL using_sim; //global flag

/* 
** The following record is used when connecting and disconnecting the PM_DUT_MUX 
** to/from bidirectional clock lines.
** All fields except 'lines' are expected to remain constant.
*/
static PM_BIDIR_DRIVE_T dut_mux_bidir_cmd =
    {
    /* line_set_size */   8
    /* lines         */ , 0
    /* conn_rules    */ , BIDIR_RULE(BIDIR_NO_DISCONN, BIDIR_DISCONN_ALL, BIDIR_NO_DISCONN)
    /* tmid          */ , TM_PACEMAKER
    /* conn_sys      */ , PM_FROM_DUT_DEV
    /* conn_src      */ , 0
    };

/* 
** The following record is used when enabling and disabling bidir PM clocks.
** All fields except 'lines' are expected to rtemain constant.
*/
static PM_BIDIR_DRIVE_T    pm_bidir_cmd =
    {
    /* line_set_size */   8
    /* lines         */ , 0
    /* conn_rules    */ , BIDIR_RULE(BIDIR_NO_DISCONN, BIDIR_REPL_CUR, BIDIR_NO_DISCONN)
    /* tmid          */ , TM_PACEMAKER
    /* conn_sys      */ , PM_LINE_DEV
    /* conn_src      */ , 0
    };

/*
** The following macro is used when enabling and disabling bidir PM clocks so that
** the same code will always be used in both functions to determine the cctm of the PM.
*/
/* #if ! defined( SUN_TCOS ) */
        /* base address of PaceMaker cannot be trusted in simulator so assume one */

/* unifying sim and sun_tcos, so each place should be replaced by either of following */
#define PM_CCTM_SIM     (0x0001) 

/* #else */
        /* the global for action packet processing can be used in the real system */
#define PM_CCTM_SUN_TCOS     (TM_Base_To_CCTM(cur_pm_ptr))
/* #endif */

static BOOL connection_applicable(LEVEL_TYPE level, BIDIR_CONN_TYPE *conn, WORD cctm, PM_BIDIR_DRIVE_T *ptr);
static VOID update_bidir (BIDIR_CONN_TYPE *conn_ptr, PM_BIDIR_DRIVE_T *cmd_ptr);
static VOID release_bidir (WORD line_id, WORD conn_id);
static LWORD drive_bidir (WORD line_id, PM_BIDIR_DRIVE_T *cmd_ptr, WORD cctm);
static LWORD proc_bidir_func (FUNC_TYPE func, WORD rule, LEVEL_TYPE level, WORD cctm,PM_BIDIR_DRIVE_T *ptr);
static LWORD add_bidir_drivers(WORD cctm, PM_BIDIR_DRIVE_T *cmd_ptr);
static LWORD alter_pm_bidir_conn (FUNC_TYPE func, PM_BIDIR_DRIVE_T *cmd_ptr);


/*-h- VOID init_bidir_conn (BIDIR_CONN_TYPE *conn_ptr)
**
**     BIDIR_CONN_TYPE *conn_ptr  * struct to initialize *
**
**  This routine is used to initialize a bidir connection structure to ensure that
**  all fields are always initialized to the same initial value.
**
*/
VOID init_bidir_conn (BIDIR_CONN_TYPE *conn_ptr)
    {
    conn_ptr->driving_tm.sw_tm.id      = TM_ILLEGAL;
    conn_ptr->driving_tm.sw_tm.cctm    =  0;
    conn_ptr->crate_num             = NO_CRATE_NUM;
    conn_ptr->tm_sys                =  0;
    conn_ptr->tm_sys_src            =  0;
    }


/****** static routines *************************************************************/


/*-h- static BOOL connection_applicable(LEVEL_TYPE, BIDIR_CONN_TYPE, WORD, PM_BIDIR_DRIVE_T);
**
**    LEVEL_TYPE          level  * level check should be made at *
**    BIDIR_CONN_TYPE    *conn   * pointer to connection being checked *
**    WORD                cctm   * cctm to use to identify the TM *
**    PM_BIDIR_DRIVE_T   *ptr    * pointer to the structure identifying connection *
**
**  This routine is used to check a connection against a connection template to
**  see if the connection template indicates that there is a need to modify the
**  indicated connection.
*/
static BOOL connection_applicable (LEVEL_TYPE level, 
                                    BIDIR_CONN_TYPE *conn,
                                    WORD cctm, 
                                    PM_BIDIR_DRIVE_T *ptr)
    {
    FAST TM_IDENT_TYPE  tm_ident;
    FAST BOOL           result;

    tm_ident.sw_tm.id   = ptr->tmid;
    tm_ident.sw_tm.cctm = cctm;

    DEBUG_CODE(if (DBG_PM_BIDIR))
        {
        DEBUG_CODE(pr (P_LOG,"   : conn appl (%d) ...\n", level);)
        DEBUG_CODE(pr (P_LOG,"   :     conn: 0x%08lx, %d, %d\n", conn->driving_tm.tm_ident, conn->tm_sys, conn->tm_sys_src);)
        DEBUG_CODE(pr (P_LOG,"   :     cmd:  0x%08lx, %d, %d\n", tm_ident.tm_ident, ptr->conn_sys, ptr->conn_src);)
        }

    if (conn->driving_tm.tm_ident != tm_ident.tm_ident)
        {
        result = NO;
        }
    else if (level == TMID)
        {
        result = YES;
        }
    else if (conn->tm_sys != ptr->conn_sys)
        {
        result = NO;
        }
    else if (level == CONN_SYS)
        {
        result = YES;
        }
    else if (conn->tm_sys_src != ptr->conn_src)
        {
        result = NO;
        }
    else
        {
        result = (level == CONN_SRC); /* nothing else is legal! */
        }
    DEBUG_CODE( if (DBG_PM_BIDIR) )
        {
        DEBUG_CODE( pr (P_LOG,"   : ... conn appl returning %s.\n", (result ? "YES" : "NO")); )
        }
    return (result);
    }                               


/*-h- static VOID update_bidir (BIDIR_CONN_TYPE *conn_ptr, PM_BIDIR_DRIVE_T *cmd_ptr);
**
**    BIDIR_CONN_TYPE    *conn_ptr   * pointer to connection being updated *
**    PM_BIDIR_DRIVE_T   *cmd_ptr    * pointer to the connection command structure *
**
**  This routine is used to update a driving connection which has been replaced
**  by the symantics associated with a new attempt to drive a line.
*/
static VOID update_bidir (BIDIR_CONN_TYPE *conn_ptr, PM_BIDIR_DRIVE_T *cmd_ptr)
    {
    DEBUG_CODE( if (DBG_PM_BIDIR) )
        DEBUG_CODE( pr (P_LOG,"   : update_bidir (%d, %d, %d) <- (%d, %d, %d)\n", 
					conn_ptr->driving_tm.tm_ident, conn_ptr->tm_sys, conn_ptr->tm_sys_src, 
					cmd_ptr->tmid, cmd_ptr->conn_sys, cmd_ptr->conn_src ); )
    conn_ptr->tm_sys     = cmd_ptr->conn_sys;
    conn_ptr->tm_sys_src = cmd_ptr->conn_src;
    }


/*-h- static VOID release_bidir (WORD line_id, WORD conn_id)
**
**    WORD    line_id    * identifier of the line to be released *
**    WORD    conn_id    * index identifier of the connection to be released *
**
**  This routine is used to release a driving connection.  It must check to see if
**  the released connection also requires that the crate controller direction be
**  changed back to the sense direction.
*/
static VOID release_bidir (WORD line_id, WORD conn_id)
    {
    FAST BIDIR_CONN_TYPE *conns;
         WORD             crate_num;
         WORD             drive_cnt;
         WORD             cur_conn;

    conns     = &(cur_pm_data_ptr->shadow_ptr->cur_state.bidir_clk_data[line_id].conns[0]);
    crate_num = conns[conn_id].crate_num;

    DEBUG_CODE( if (DBG_PM_BIDIR) )
        DEBUG_CODE( pr (P_LOG,"   : release_bidir (%d, %d {%d})\n", line_id, conn_id, crate_num); )

        /* initialize this connection so that it won't be counted in search below */
    init_bidir_conn (&conns[conn_id]);

    for (cur_conn = 0, drive_cnt = 0; cur_conn < MAX_BIDIR_CONNECTIONS; cur_conn++)
        {
        if (conns[cur_conn].crate_num == crate_num)
            {
            drive_cnt++;
            }
        }
    if (drive_cnt == 0)
        {               /* no other drivers of this line exist in this crate */
        if (crate_num != 0)
            {       /* crate controller must be turned arround.  PM does crate zero */
            DEBUG_CODE( if (DBG_PM_BIDIR) )
                DEBUG_CODE( pr (P_LOG,"   :; cc %d now sensing line %d.\n", crate_num, (line_id + 1)); )
            sense_pm_bidir ((line_id + 1), crate_num);
            }
        }
    }


/*-h- static LWORD drive_bidir (WORD line_id, PM_BIDIR_DRIVE_T *cmd_ptr, WORD cctm)
**
**    WORD                line_id    * identifier of the line to be driven *
**    PM_BIDIR_DRIVE_T   *cmd_ptr    * pointer to the connection command structure *
**    WORD                cctm       * cctm of TM wanting to drive the line *
**
**  This routine is used to create a driving connection.  It must check to see if
**  the new connection also requires that the crate controller direction be changed
**  to the drive direction.
*/
static LWORD drive_bidir (WORD line_id, PM_BIDIR_DRIVE_T *cmd_ptr, WORD cctm)
    {
    FAST BIDIR_CONN_TYPE *conns;
         WORD             crate_num;
         WORD             drive_cnt;
         WORD             cur_conn;
         WORD             conn_id = MAX_BIDIR_CONNECTIONS;
    FAST LWORD            status  = STS_OK;

    conns     = &(cur_pm_data_ptr->shadow_ptr->cur_state.bidir_clk_data[line_id].conns[0]);
    crate_num = CCTM_To_CC(cctm);

    DEBUG_CODE( if (DBG_PM_BIDIR) )
        DEBUG_CODE( pr (P_LOG,"   : drive_bidir (%d, 0x%04x (%d), 0x%04x)...\n", line_id, cctm, crate_num, cmd_ptr->tmid); )

    for (cur_conn = 0, drive_cnt = 0; cur_conn < MAX_BIDIR_CONNECTIONS; cur_conn++)
        {
        if ((conn_id == MAX_BIDIR_CONNECTIONS) && (conns[cur_conn].driving_tm.sw_tm.id == TM_ILLEGAL))
            {
            conn_id = cur_conn;    /* This is the location to add this driver */
            }
        else if (conns[cur_conn].crate_num == crate_num)
            {
            drive_cnt++;
            }
        }
    if (conn_id == MAX_BIDIR_CONNECTIONS)
        {
        status = PM_BIDIR_OVERFLOW;
        }
    else
        {
        conns[conn_id].driving_tm.sw_tm.id   = cmd_ptr->tmid;
        conns[conn_id].driving_tm.sw_tm.cctm = cctm;
        conns[conn_id].crate_num          = crate_num;   
        conns[conn_id].tm_sys             = cmd_ptr->conn_sys;      
        conns[conn_id].tm_sys_src         = cmd_ptr->conn_src;  
        }
    if (drive_cnt == 0)
        {               /* no other drivers of this line exist in this crate */
        if (crate_num != 0)
            {       /* crate controller must be turned arround.  PM does crate zero */

            DEBUG_CODE( if (DBG_PM_BIDIR) )
                DEBUG_CODE( pr (P_LOG,"   :; cc %d now driving line %d.\n", crate_num, (line_id + 1)); )
            status = drive_pm_bidir ((line_id + 1), crate_num, NO);
            }
        }

    DEBUG_CODE( if (DBG_PM_BIDIR) )
        DEBUG_CODE( pr (P_LOG,"   : ...drive_bidir returning 0x%08lx\n", status); )

    return (status);
    }


/*-h- static LWORD proc_bidir_func (FUNC_TYPE, WORD, LEVEL_TYPE, WORD, PM_BIDIR_DRIVE_T)
**
**    FUNC_TYPE           func   * function to process *
**    WORD                rule   * rule to process at indicated level *
**    LEVEL_TYPE          level  * level check should be made at *
**    WORD                cctm   * cctm to use to identify the TM *
**    PM_BIDIR_DRIVE_T   *ptr    * pointer to the structure identifying connection *
**
**  This routine processes all bidir action packets.  The function to be processed
**  is identified by the 'func' parameter.
*/
static LWORD proc_bidir_func (FUNC_TYPE func, 
                               WORD rule, 
                               LEVEL_TYPE level, 
                               WORD cctm, 
                               PM_BIDIR_DRIVE_T *ptr)
    {
    PM_SHADOW_TYPE *shadow_ptr = cur_pm_data_ptr->shadow_ptr;
    WORD            applicable_lines;
    BOOL            connect_required;
    WORD            cur_line;
    WORD            cur_conn;
    FAST LWORD      status = STS_OK;

    DEBUG_CODE( if (DBG_PM_BIDIR) )
        DEBUG_CODE( pr (P_LOG,"   : proc_bidir_func (%d, %d, %d, 0x%04x, %d, 0x%04x, 0x%04x)...\n", func, rule, level, cctm, ptr->tmid, ptr->lines, ptr->conn_rules ); )
    /* determine the applicable set of lines */
    switch (rule)
        {
        case BIDIR_DISCONN_ALL:
        case BIDIR_REPL_ALL   :
        case BIDIR_REPL_CUR   :
            applicable_lines = ptr->lines;
            break;

        case BIDIR_NO_DISCONN :
        default:
            status = PM_INTERNAL_ERROR;
            applicable_lines = 0x0000;
            break;
        }
    DEBUG_CODE( if (DBG_PM_BIDIR) )
        DEBUG_CODE( pr (P_LOG,"   :; applicable lines 0x%04x\n", applicable_lines); )

    for (cur_line = 0; (cur_line < 4) && (status == STS_OK); cur_line++)
        {                                           /* for all applicable lines */
        if ((applicable_lines & (1 << cur_line)) != 0)
            {
            connect_required = (func == DRIVE);

            for (cur_conn = 0; cur_conn < MAX_BIDIR_CONNECTIONS; cur_conn++)
                {                                   /* for all connections */
                if (connection_applicable 
                        (level, &(shadow_ptr->cur_state.bidir_clk_data[cur_line].conns[cur_conn])
                                                                        , cctm, ptr)
                   )
                    {           /* this connection requires alteration */
                    if (func == RELEASE)
                        {
                            /* release this connection */
                        release_bidir (cur_line, cur_conn);
                        }
                    else if (func != DRIVE)
                        {
                        return (PM_INTERNAL_ERROR);
                        }
                    else
                        {
                        switch (rule)
                            {
                            case BIDIR_DISCONN_ALL:
                                if ((ptr->lines & (1 << cur_line)) == 0)
                                    {                   /* line is in ptr->lines */
                                    release_bidir (cur_line, cur_conn);
                                    }
                                else                    /* line is not in ptr->lines */
                                    {
                                    connect_required = NO;
                                    update_bidir 
                                        (&(shadow_ptr->cur_state.bidir_clk_data[cur_line].conns[cur_conn])
                                            , ptr);
                                    }
                                break;

                            case BIDIR_REPL_CUR   :
                            case BIDIR_REPL_ALL   :
                                connect_required = NO;
                                update_bidir 
                                    (&(shadow_ptr->cur_state.bidir_clk_data[cur_line].conns[cur_conn])
                                        , ptr);
                                break;
                    
                            case BIDIR_NO_DISCONN :
                            default:
                                /* ignore error here since there will be no damage */
                                break;
                            }
                        }
                    } /* end if applicable connection */
                } /* end for all connections */
            if ( (connect_required)
                    && ((ptr->lines & (1 << cur_line)) != 0)
               )
                {
                    /* make connection */
                status = drive_bidir (cur_line, ptr, cctm);
                }
            } /* end if applicable line */
        } /* end for all lines */

    DEBUG_CODE( if (DBG_PM_BIDIR) )
        DEBUG_CODE( pr (P_LOG,"   : ...proc_bidir_func returning 0x%08lx\n", status); )

    return (status);
    }


/*-h- static LWORD add_bidir_drivers(WORD cctm, PM_BIDIR_DRIVE_T *cmd_ptr)
**
**    WORD                cctm       * cctm of TM wanting to drive the line *
**    PM_BIDIR_DRIVE_T   *cmd_ptr    * pointer to the connection command structure *
**
**  This routine is used to add a driver to a group of lines.
*/
static LWORD add_bidir_drivers(WORD cctm, PM_BIDIR_DRIVE_T *cmd_ptr)
    {
    FAST WORD   line_id;
    FAST LWORD  status = STS_OK;

    DEBUG_CODE( if (DBG_PM_BIDIR) )
        DEBUG_CODE( pr (P_LOG,"   : add_bidir_drivers (0x%04x, %d, 0x%04x, 0x%04x)\n", cctm, cmd_ptr->tmid, cmd_ptr->lines, cmd_ptr->conn_rules ); )
    
    for (line_id = 0; (line_id < 4) && (status == STS_OK); line_id++)
        {
        if ((cmd_ptr->lines & (1 << line_id)) != 0)
            status = drive_bidir (line_id, cmd_ptr, cctm);
        }
    return (status);
    }


/*-h- static LWORD alter_pm_bidir_conn(FUNC_TYPE func, PM_BIDIR_DRIVE_T *cmd_ptr)
**
**    FUNC_TYPE           func       * alteration function *
**    PM_BIDIR_DRIVE_T   *cmd_ptr    * pointer to the command's structure *
**
**  This routine processes the action packets generated when a TM is connected for
**  or released from driving one or more of the PM's bidirectional clock lines.
*/
static LWORD alter_pm_bidir_conn(FUNC_TYPE func, PM_BIDIR_DRIVE_T *cmd_ptr)
    {
    FAST LWORD          status  = STS_OK ;
         WORD           rule ;
         LEVEL_TYPE     level ;
         WORD           cctm ;

    DEBUG_CODE( if (DBG_PM_BIDIR) )
        DEBUG_CODE( pr (P_LOG,"   : alter_pm_bidir_conn (%d, %d, 0x%04x, 0x%04x)\n", func, cmd_ptr->line_set_size, cmd_ptr->lines, cmd_ptr->conn_rules ) ; )
    
    /* 
    ** make sure that the structure contains a set.
    */
    if (cmd_ptr->line_set_size == 0)
        {                       /* It is not a set so convert line number into a set */
        cmd_ptr->line_set_size = 8 ;
        cmd_ptr->lines         = 1 << (cmd_ptr->lines - 1) ;
        }
    /*
    ** Check for runtime error
    */
    if ( (cmd_ptr->lines == 0) ||
         (cmd_ptr->lines & ~PM_BIDIR_LINES_MASK) )
        {
        status = PM_ILL_DRIVE_REQ ;
        }
    else
        {
        cctm = TM_Base_To_CCTM(resources.restab[cmd_ptr->tmid].base.bptr) ;

            /* determine rule and level */
        
        if ((rule = GET_BIDIR_TMID_RULE(cmd_ptr->conn_rules)) != BIDIR_NO_DISCONN)
            {
            level = TMID ;
            }
        else if ((rule = GET_BIDIR_CSYS_RULE(cmd_ptr->conn_rules)) != BIDIR_NO_DISCONN)
            {
            level = CONN_SYS ;
            }
        else if ((rule = GET_BIDIR_CSRC_RULE(cmd_ptr->conn_rules)) != BIDIR_NO_DISCONN)
            {
            level = CONN_SRC ;
            }
        else
            {
            level = CONN_SRC ;
            }
        if (rule == BIDIR_NO_DISCONN)
            {
            if (func == RELEASE)
                {
                status = PM_BAD_APK ;   /* can't release with all rules: NO_DISCONN */
                } 
            else
                {
                status = add_bidir_drivers (cctm, cmd_ptr) ;
                }
            }
        else
            {
            status = proc_bidir_func (func, rule, level, cctm, cmd_ptr) ;
            }
        }
    return (status) ;
    }
    

/****** OPCODE routines **************************************************************/


/*-h- LWORD pm_bidir_drive (VOID)
**
*/
LWORD pm_bidir_drive (VOID)
    {
    FAST PM_BIDIR_DRIVE_T   *ptr;
    
    Announce_PM_OP("pm_bidir_drive");

    ptr    = (CAST_OK PM_BIDIR_DRIVE_T *)pm_apk_ptr;
    pm_apk_ptr += sizeof(PM_BIDIR_DRIVE_T);
    
    return (alter_pm_bidir_conn (DRIVE, ptr)) ;
    }


/*-h- LWORD pm_bidir_release (VOID)
**
*/
LWORD pm_bidir_release (VOID)
    {
    FAST PM_BIDIR_DRIVE_T   *ptr;
    
    Announce_PM_OP("pm_bidir_release");

    ptr    = (CAST_OK PM_BIDIR_DRIVE_T *)pm_apk_ptr;
    pm_apk_ptr += sizeof(PM_BIDIR_DRIVE_T);
    
    if ((ptr->lines == 0)
        && (GET_BIDIR_TMID_RULE(ptr->conn_rules) == BIDIR_DISCONN_ALL))
        {           /* fixup for disconnect all syntax not knowing what all means */
        ptr->line_set_size = 8 ;
        ptr->lines         = PM_BIDIR_LINES_MASK 
                                        & cur_pm_data_ptr->shadow_ptr->
                                                allotted_resources.sw_s.clocks.s.lines ;
        }
    return (alter_pm_bidir_conn (RELEASE, ptr)) ;
    }


/****** support routines for other OPCODEs ********************************************/


/*-h- LWORD enable_pm_bidir(WORD lines)
**
**    WORD    lines    * set of lines being enabled *
**
**  This routine is called when bidirectional clocks are enabled.
**  It is assumed that the set of lines has already been validated.
*/
LWORD enable_pm_bidir(WORD lines)
    {
    DEBUG_CODE( if (DBG_PM_BIDIR) )
        DEBUG_CODE( pr (P_LOG,"  PM: enable_pm_bidir (0x%04x)\n", lines) ; )

    pm_bidir_cmd.lines  = lines ;
    
    return (proc_bidir_func (DRIVE, BIDIR_REPL_CUR, CONN_SYS,
        (using_sim ? PM_CCTM_SIM : PM_CCTM_SUN_TCOS), &pm_bidir_cmd)) ;
    }                                         


/*-h- LWORD disable_pm_bidir (WORD lines)
**
**    WORD    lines    * set of lines being disabled *
**
**  This routine is called when bidirectional clocks are disabled.
**  It is assumed that the set of lines has already been validated.
*/
LWORD disable_pm_bidir (WORD lines)
    {
    DEBUG_CODE( if (DBG_PM_BIDIR) )
        DEBUG_CODE( pr (P_LOG,"  PM: disable_pm_bidir (0x%04x)\n", lines) ; )

    pm_bidir_cmd.lines  = lines ;
    
    return (proc_bidir_func (RELEASE, BIDIR_REPL_CUR, CONN_SYS,
        (using_sim ? PM_CCTM_SIM : PM_CCTM_SUN_TCOS), &pm_bidir_cmd)) ;
    }


/*-h- LWORD connect_dut (WORD to_line_set, WORD cctm)
**
**    WORD    to_line_set    * set containing line being connected to *
**    WORD    cctm           * cctm to use during operations *
**
**  This routine is called when the DUT is connected to drive a bidirectional line.
**  It is assumed that the line_set has already been validated.
*/
LWORD connect_dut (WORD to_line_set, WORD cctm)
    {
    DEBUG_CODE( if (DBG_PM_BIDIR) )
        DEBUG_CODE( pr (P_LOG,"  PM: bidir connect_dut to 0x%04x using 0x%04x\n", to_line_set, cctm) ; )

    dut_mux_bidir_cmd.lines = to_line_set ;
    
    return (proc_bidir_func (DRIVE, BIDIR_DISCONN_ALL, CONN_SYS, cctm, &dut_mux_bidir_cmd)) ;
    }


/*-h- LWORD disconnect_dut (WORD from_line_set, WORD cctm)
**
**    WORD    from_line_set   * set containing line being disconnected from *
**    WORD    cctm            * cctm to use during operations *
**
**  This routine is called when the DUT is disconnected from driving a 
**  bidirectional line.
**  It is assumed that the line_set has already been validated.
*/
LWORD disconnect_dut (WORD from_line_set, WORD cctm)
    {
    DEBUG_CODE( if (DBG_PM_BIDIR) )
        DEBUG_CODE( pr (P_LOG,"  PM: bidir disconnect_dut from 0x%04x using 0x%04x\n", from_line_set, cctm) ; )

    dut_mux_bidir_cmd.lines = from_line_set ;
    
    return (proc_bidir_func (RELEASE, BIDIR_DISCONN_ALL, CONN_SYS, cctm, &dut_mux_bidir_cmd)) ;
    }


/*-h- LWORD load_bidir_state (WORD lines, PM_SSTATE_TYPE *state_ptr)
**
**  This routine loads the state of a set of bidirectional lines.
**  Processing is as follows:
**  Release all crate controllers from driving lines which should no longer be driven.
**  Copy state information into the shadow area.
**  Setup all crate controllers to drive lines which they should be driving.
*/
LWORD load_bidir_state (WORD lines, PM_SSTATE_TYPE *state_ptr)
    {
    FAST PM_SHADOW_TYPE  *shadow_ptr = cur_pm_data_ptr->shadow_ptr ;
    FAST BIDIR_CONN_TYPE *cconns ;
    FAST WORD             line ;
         WORD             rel_cc_list[MAX_BIDIR_CONNECTIONS] ;
         WORD             rc        = 0 ;
    FAST WORD             cc ;
         WORD             sc ;
         BOOL             done ;
    FAST LWORD            status = STS_OK ;

    DEBUG_CODE( if (DBG_PM_BIDIR) )
        DEBUG_CODE( pr (P_LOG,"  PM: load_bidir_state (0x%04x)\n", lines) ; )

    for (line = 0; (line < PM_MAX_BIDIR_LINES) && (status == STS_OK); line++) /* all bidir lines */
        {
        if ((lines & (1 << line)) != 0) /* line is applicable */
            {
            cconns = &(shadow_ptr->cur_state.bidir_clk_data[line].conns[0]) ;
            for (cc = 0; cc < MAX_BIDIR_CONNECTIONS; cc++)
                {
                    /* determine which crate controllers need to be released */
                rel_cc_list[cc] = 0xFFFF ;
                for (sc = MAX_BIDIR_CONNECTIONS - 1, done = NO; (sc > 0) && !done; sc--)
                    {
                    done = (cconns[cc].crate_num
                            == state_ptr->bidir_clk_data[line].conns[sc].crate_num) ;
                    }
                if ( (cconns[cc].crate_num != NO_CRATE_NUM)
                        && (cconns[cc].crate_num
                                != state_ptr->bidir_clk_data[line].conns[sc].crate_num)
                   )
                    {
                    rel_cc_list[rc++] = cconns[cc].crate_num ;
                    }
                }
            if (rc > 0) /* release crate controllers which need to be released */
                {
                for (cc = 0; cc < rc; cc++)
                    {
                    sense_pm_bidir ((line + 1), rel_cc_list[cc]) ;
                    }
                }
                /* move line's state data into shadow area */
            cpw (sizeof(BIDIR_CLK_DATA_TYPE)
                    , &(state_ptr->bidir_clk_data[line])
                    , &(shadow_ptr->cur_state.bidir_clk_data[line])
                ) ;
                /* set all applicable crate controllers to driving */
            for (cc = 0; cc < MAX_BIDIR_CONNECTIONS; cc++)
                {
                if ((cconns[cc].crate_num > 0) && (cconns[cc].crate_num < MAX_CRATE_NUM))
                    {
                        /* crate controller needs directing */
                    status = drive_pm_bidir ((line + 1), cconns[cc].crate_num, NO) ;
                    }
                }
            } /* end if line applies */
        } /* end for all lines */
    return (status) ;
    }


/*-h- LWORD store_bidir_state (WORD lines, PM_SSTATE_TYPE *state_ptr)
**
**  This routine saves the state of a set of bidirectional lines.
**  Processing is as follows:
**  Copy state information into the state's area.
*/
LWORD store_bidir_state (WORD lines, PM_SSTATE_TYPE *state_ptr)
    {
    FAST PM_SHADOW_TYPE  *shadow_ptr = cur_pm_data_ptr->shadow_ptr ;
    FAST WORD             line ;
    FAST LWORD            status = STS_OK ;

    DEBUG_CODE( if (DBG_PM_BIDIR) )
        DEBUG_CODE( pr (P_LOG,"  PM: save_bidir_state (0x%04x)\n", lines) ; )

    for (line = 0; (line < PM_MAX_BIDIR_LINES); line++) /* all bidir lines */
        {
        if ((lines & (1 << line)) != 0) /* line is applicable */
            {
                /* move line's state data into shadow area */
            cpw (sizeof(BIDIR_CLK_DATA_TYPE)
                    , &(shadow_ptr->cur_state.bidir_clk_data[line])
                    , &(state_ptr->bidir_clk_data[line])
                ) ;
            } /* end if line applies */
        } /* end for all lines */
    return (status) ;
    }

