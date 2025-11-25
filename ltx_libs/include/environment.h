/* 
 * Environment.h - Commonly used types and constants by environment 
 *                 related statements 
 * 
 *      Assumes the following includes:
 *          ltx2.h
 *          ptrlist.h
 *          tm_types.h
 *
 */

/*
 *	REVISION HISTORY:
 *
 *  95-07-25    jfs     Added stat_name, stat_size to CADENCE_DRIVER_TABLE for spr 6975.
 *  11/19/91    Ruth    ANSI task force
 *  91-Nov-05   judd    ANSI Task Force
 *  91-Apr-30   RTP     Added ENV_CAD_ARYS Driver expects an array from Cadence
 *  02/05/91    EYM     Modified for ansi c and c++
 *  07/18/89    ALEX    Added UH_PM_CLK_GEN, UH_PM_EVNT_CNTR, UH_PM_EVNT_CLKG,
 *                      UH_PM_CNTR_CLKG and UH_PM_EVNT_CNTR_CLG for pacemaker
 *                      "use" statement.
 * 	06/26/89	JTM		Added ENV_CADENCE for CADENCE drivers
 *
 */                                                


#ifndef ENVIRONMENT_H 
#define ENVIRONMENT_H 

#include <util/ltx_trans_path.h>
#include "include/tm_types.h"
#include "include/ltx_std.h"
#include "include/ltx2.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

 
#define MAX_USER_TM     2       /* maximum number of user tms */
extern WORD laser_type;         /* laser type in use, LX85_TYPE or LX100_TYPE */

typedef struct use_hdwr_val USE_HDWR_VAL;

/* TM environment descriptor 
 */
typedef struct env { 
    WORD                flags;          /* flags describing this tm */ 
    LCOUNT              size;           /* real size of the TM (meaning is TM 
                                           dependent) */
    USE_HDWR_VAL        *use_hdwr;      /* pointer to active decls use_hdwr */
    STMT                *active_decl;   /* active use statement for this TM */ 
    struct stmt_list    *declared;      /* other statements that declare this 
                                           TM */ 
    struct ptrlist      *used;          /* statements that use this TM */ 
    } ENV; 

typedef ENV             ENV_TAB[MAX_TM];

/* Cadence driver table */

typedef struct 
	{
	WORD	device;
        WORD    aliases[3];     /* other tmids mapping to this one */
	const char *ap_write_name;
        const char *stat_name;
        LCOUNT  stat_size;
	TDEF	return_type;
	COUNT	wa_size;
	COUNT	ia_size;
	COUNT	fa_size;
	COUNT	da_size;
	} 	CADENCE_DRIVER_TABLE;

/* Flags for the TM environment descriptor 
 */ 
#define ENV_USE_REQ     0x0001          /* this TM requires a use stmt */ 
#define ENV_TRACK_STMTS 0x0002          /* track the statements for this TM */ 
#define ENV_PARSE_CHNG  0x0004          /* Reparse is necessary if use stmt is changed */
#define ENV_COOKIE_OK   0x0008          /* Driver can handle cookies for short ap's */
#define ENV_CADENCE		0x0010			/* Driver is implemented in Cadence */
#define ENV_CAD_ARYS	0x0020			/* Driver expects an array from Cadence */

#define ENV_MASK        (ENV_USE_REQ + ENV_TRACK_STMTS + ENV_PARSE_CHNG + ENV_COOKIE_OK + ENV_CADENCE + ENV_CAD_ARYS) 
      

/* Flags for the use hdwr statement 
 */  

#define UH_MS_ACCELERATOR   0x0001  /* MS accelerator is used */

#define UH_PM_EVENT             0x0001  /* PM event board is used */
#define UH_PM_COUNTER           0x0002  /* PM counter board is used */
#define UH_PM_CLK_GEN           0x0003  /* PM clock generator board is used */
#define UH_PM_EVNT_CNTR         0x0004  /* PM event & counter boards are used */
#define UH_PM_EVNT_CLKG         0x0005  /* PM event & clock gen boards are used */
#define UH_PM_CNTR_CLKG         0x0006  /* PM counter & clock gen boards are used */
#define UH_PM_EVNT_CNTR_CLKG    0x0007  /* PM event, counter & clock gen boards are used */
                          

extern     ENV_TAB              *tm_env;
extern     CADENCE_DRIVER_TABLE  cadence_driver_tab[];

/* Function prototypes for file ../ltx2/environment.cxx
 */

extern     ENV_TAB              *new_tm_env (VOID);
extern     VOID                  check_cadence_dev (STMT *s, WORD dev);
extern     COUNT                 use_mod_decl (STMT *s);
extern     VOID                  parse_use_stmt (STMT *s);
extern     COUNT                 use_hdwr_use (STMT *s);
extern     COUNT                 use_ap_stmt (STMT *s);
extern     COUNT                 use_dp_stmt (STMT *s);
extern     ENV                  *get_tm_env (COUNT dev);
extern     ENV                  *get_ap_tm (STMT *s);
extern     VOID                  d_tm_env (VOID);
extern     TEXT                 *env_flags_txt (WORD flags);

#ifdef  _LTX_CXX
    }
#endif

#endif /* environment_h */

