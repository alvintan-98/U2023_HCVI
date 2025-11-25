/* 
 *  extm_opcodes.h -- Opcodes for extm compiler and extm_engine
 *
 *  Revision History:
 *  2001-02-95  RJN     Created
 */
#ifndef EXTM_OPCODES_H 
#define EXTM_OPCODES_H 

/* Values for type in get/read_array() syntax
 * and in if(type==EXTM_XX).
 *
 * If you add a new single type, add it before
 * EXTM_LAST_SINGLE_TYPE and add the text version
 * of the type in type_text buffer in
 * ltx2/extm_syntax_compiler.c.
 *
 * EXTM_MULTIPLE_TYPES is set to allow about 40
 * single types to be added so older compiled syntax files
 * will still work even though new types are added.
 */
enum EXTM_TYPES
{
    EXTM_FLT =0, 
    EXTM_WD,
    EXTM_LWD,
    EXTM_DBL,
    EXTM_INT,
    EXTM_LONG,
    EXTM_STRING,
    EXTM_BOOL,
    EXTM_SET,
    EXTM_LIST,
    EXTM_LAST_SINGLE_TYPE,

    EXTM_MULTIPLE_TYPES =50,
    EXTM_INT_LWD_WD,
    EXTM_INT_WD,
    EXTM_WD_LWD,
    EXTM_INT_FLT,
    EXTM_WD_FLT,
    EXTM_LWD_FLT,
    EXTM_SET_LIST,

    EXTM_SIZE_SCALAR=200,
    EXTM_SIZE_ARRAY,
    EXTM_SIZE_2D_ARRAY,
    EXTM_SIZE_3D_ARRAY,
    EXTM_SIZE_4D_ARRAY,
    EXTM_SIZE_MS_SCALAR,
    EXTM_SIZE_MS_ARRAY,
    EXTM_SIZE_MS_2D_ARRAY,
    EXTM_SIZE_MS_3D_ARRAY,
    EXTM_SIZE_MS_4D_ARRAY,
    EXTM_LAST_SIZE,

    EXTM_NO_TYPE =0xabcdef, /* Any big number*/ 
    EXTM_NO_SIZE
};

/* Opcodes created in the extm_syntax_compiler that tell the extm
 * syntax engine what to do
 */

#define EXTMOP_NOP             0

#define EXTMOP_IF_FOUNDID      EXTMOP_NOP+1
#define EXTMOP_IF_FOUND        EXTMOP_IF_FOUNDID+1
#define EXTMOP_ELSEIF_FOUNDID  EXTMOP_IF_FOUND+1
#define EXTMOP_ELSEIF_FOUND    EXTMOP_ELSEIF_FOUNDID+1
#define EXTMOP_ELSE            EXTMOP_ELSEIF_FOUND+1

#define EXTMOP_IF_VAR          EXTMOP_ELSE+1
#define EXTMOP_ELSEIF_VAR      EXTMOP_IF_VAR+1
#define EXTMOP_IF_TMID         EXTMOP_ELSEIF_VAR+1
#define EXTMOP_ELSEIF_TMID     EXTMOP_IF_TMID+1

#define EXTMOP_NEEDID          EXTMOP_ELSEIF_TMID+1
#define EXTMOP_NEED            EXTMOP_NEEDID+1

#define EXTMOP_GETCHANS1        EXTMOP_NEED+1
#define EXTMOP_GETCHANS2        EXTMOP_GETCHANS1+1
#define EXTMOP_GETPINS1         EXTMOP_GETCHANS2+1
#define EXTMOP_GETPINS2         EXTMOP_GETPINS1+1

#define EXTMOP_OPCODE          EXTMOP_GETPINS2+1
#define EXTMOP_FLAGS           EXTMOP_OPCODE+1
#define EXTMOP_FLAGS_OR        EXTMOP_FLAGS+1
#define EXTMOP_VAR             EXTMOP_FLAGS_OR+1
#define EXTMOP_VAR_OR          EXTMOP_VAR+1

#define EXTMOP_ERROR           EXTMOP_VAR_OR+1
#define EXTMOP_GETFLOAT        EXTMOP_ERROR+1
#define EXTMOP_GETWORD         EXTMOP_GETFLOAT+1
#define EXTMOP_READFLOAT       EXTMOP_GETWORD+1
#define EXTMOP_READWORD        EXTMOP_READFLOAT+1
#define EXTMOP_MEAS            EXTMOP_READWORD+1
#define EXTMOP_GETARRAY        EXTMOP_MEAS+1
#define EXTMOP_GETSCALAR       EXTMOP_GETARRAY+1
#define EXTMOP_READSCALAR      EXTMOP_GETSCALAR+1
#define EXTMOP_READARRAY       EXTMOP_READSCALAR+1
#define EXTMOP_IF_TYPE         EXTMOP_READARRAY+1
#define EXTMOP_ELSEIF_TYPE     EXTMOP_IF_TYPE+1
#define EXTMOP_GETSET          EXTMOP_ELSEIF_TYPE+1
#define EXTMOP_IF_FOUNDID2     EXTMOP_GETSET+1
#define EXTMOP_ELSEIF_FOUNDID2 EXTMOP_IF_FOUNDID2+1
#define EXTMOP_NEEDID2         EXTMOP_ELSEIF_FOUNDID2+1
#define EXTMOP_ADDFLAG_VAR     EXTMOP_NEEDID2+1
#define EXTMOP_ADDFLAG_CONST   EXTMOP_ADDFLAG_VAR+1
#define EXTMOP_ADDWORD_CONST   EXTMOP_ADDFLAG_CONST+1
#define EXTMOP_VAR_AND         EXTMOP_ADDWORD_CONST+1
#define EXTMOP_VAR_EQ_VAR      EXTMOP_VAR_AND+1
#define EXTMOP_GETTYPE         EXTMOP_VAR_EQ_VAR+1
#define EXTMOP_IF_SIZE         EXTMOP_GETTYPE+1
#define EXTMOP_ELSEIF_SIZE     EXTMOP_IF_SIZE+1

/* Make END opcode a big number so it doesn't change from
 * release to release and we can maintain back compatibility
 * with previous releases. That is, if new features are added,
 * add the new opcodes to end of list. Then, syntax files
 * compiled with older compiler will still work.
 */
#define EXTMOP_END             65000


/*If you add a new token, add it before EXTM_NUM_TOKENS
 * and add the text version of the token in cadence_token_text
 * buffer in ltx2/extm_syntax_compiler.c.
 *
 * The tokens start at 1 for back compatibility so the use
 * of EXTM_NUM_TOKENS needs to be decremented by one to truly reflect
 * the number of tokens.
 */
enum TOKEN_TYPES
{ EXTM_TOK_EOL =1, 
  EXTM_TOK_PLUS ,
  EXTM_TOK_MINUS,
  EXTM_TOK_COMMA,
  EXTM_NUM_TOKENS
};


typedef struct
{
    char    *name;
    unsigned short type;
    unsigned short extm_tm_id;
}EXTM_TAB;




typedef struct SYNTAX_PACKET EXTM_SYNTAX;
struct SYNTAX_PACKET
{
    unsigned short opcode;
    char          * text;
    char          * text2;
    unsigned int  flag;
    unsigned short value1;
    unsigned short value2;
    short next_op;
    short end_op;
};

/* RESERVED COOKIES
 */
/*  These are global cookies which have been renamed from
 *   CK_XXX to EXTM_CK_XXX so that we would not have to export
 *   include/global_opcodes.h to EXTM developers.
 *
 *  These cookies "MUST" remain the same as their global_opcodes.h
 *   counterparts. I have added a note in that include file to the same
 *   effect.
 *
 *  It is not likely that these cookies will change since it would
 *  require re-compiling every test program that ever existed and LTX has
 *  steered clear of that every since the beginning of mankind.
 */
#define EXTM_CK_BAD_COOKIE            0   /* ill_opcode */
#define EXTM_CK_RPT_ROM_VERS          1   /* rpt_rom_vers */
#define EXTM_CK_RPT_DRVR_VERS         2   /* rpt_drvr_vers */
#define EXTM_CK_RPT_BLD_DATE          3   /* rpt_bld_date */
#define EXTM_CK_REINITIALIZE          4   /* reinitialize */
#define EXTM_CK_EXIT_DRIVER           5   /* exit_driver */
#define EXTM_CK_EV_RAM_CLEAR          6   /* clr_events */
#define EXTM_CK_EV_ENABLE             7   /* enb_event */
#define EXTM_CK_EV_DISABLE            8   /* dis_event */
#define EXTM_CK_GATE_ON               9   /* gate_on */
#define EXTM_CK_GATE_OFF             10   /* gate_off */
#define EXTM_CK_TM_RD_ALARMS         11   /* tm_rd_alarms */
#define EXTM_CK_ALARM_OPEN_ACK       12   /* nop_opcode */
#define EXTM_CK_ALARM_CLOSE_ACK      13   /* nop_opcode */
#define EXTM_CK_FAIL_CLEAR           14   /* nop_opcode */
#define EXTM_CK_RESTORE_TH_STATE     15   /* th_restore_state */
#define EXTM_CK_CLEAR_ALARMS         16   /* clear_software_alarms */
#define EXTM_CK_RD_ALARMS_CHANNELS   17   /* return alarms with offending channels */
#define EXTM_CK_CLR_ALL_ALARM_FLT    18   /* clear_all_alarm_fault */
#define EXTM_CK_LAST_GLB_CKY         19   /* nop_opcode */
#define EXTM_CK_MAX_GLB_CKY          31   /* nop_opcode */

/*  RESERVED GLOBAL OPCODES
 */
/*  These are global opcodes which have been renamed from
 *   TM_XXX to EXTM_XXX so that we would not have to export
 *   include/global_opcodes.h to EXTM developers.
 *
 *  These opcodes "MUST" remain the same as their global_opcodes.h
 *   counterparts. I have added a note in that include file to the same
 *   effect.
 *
 *  It is not likely that these opcodes will change since it would
 *  require re-compiling every test program that ever existed and LTX has
 *  steered clear of that every since the beginning of mankind.
 */
#define EXTM_BAD_OPCODE        0
#define EXTM_EOAP              1
#define EXTM_EXEC_COOKIE       2
#define EXTM_SET_WORD          3
#define EXTM_SET_LWORD         4
#define EXTM_SET_FLOAT         5
#define EXTM_SET_DOUBLE        6
#define EXTM_SET_ARRAY         7
#define EXTM_READ_WORD         8
#define EXTM_READ_LWORD        9
#define EXTM_READ_FLOAT       10
#define EXTM_READ_DOUBLE      11
#define EXTM_READ_ARRAY       12
#define EXTM_RPT_STS_BIG      13
#define EXTM_RPT_STS_HUGE     14
#define EXTM_LOAD_CODE        15
#define EXTM_EXEC_CODE        16

/*  System Setup Information, etc
 */
#define EXTM_SET_LINE_FREQ    17
#define EXTM_SET_CTRL_NO      18
                                      
/* Alarm & Fault Functions
 */
#define EXTM_ALARM_CLEAR      19
#define EXTM_ALARM_READ       20
#define EXTM_ALARM_ENABLE     21
#define EXTM_ALARM_DISABLE    22
#define EXTM_ALARM_IGNORE     23
#define EXTM_ALARM_UPGRADE    24
#define EXTM_FAULT_DNGRADE    25
#define EXTM_ALARM_SET        26

/* Event Functions
 */
#define EXTM_EV_CLEAR         27
#define EXTM_EV_LIST_CLEAR    28
#define EXTM_EV_PREPARE_TO    29

/*  PM Clock Line Functions
 */
#define EXTM_PMCLK_ENABLE     30
#define EXTM_PMCLK_DISABLE    31
#define EXTM_PMCLK_DRIVE      32
#define EXTM_PMCLK_RELEASE    33
#define EXTM_PMCLK_CONNECT    34
#define EXTM_PMCLK_DISCONN    35

/* System Interconnect Functions
 */
#define EXTM_MX_CONN_LINE     36
#define EXTM_MX_DSCON_LINE    37
#define EXTM_MX_CONN_PIN      38
#define EXTM_MX_DSCON_PIN     39

/* Stored Action Packet Functions
 */
#define EXTM_STORE_AP         40
#define EXTM_STORE_STATE      41
#define EXTM_RESTORE_STATE    42
#define EXTM_XEQ_STORED_AP    43

/* Active head functions
 */
#define EXTM_SET_ACTIVE_HEAD  44
#define EXTM_ASSIGN_HEAD      45 

/*  Debug flag Functions
 */
#define EXTM_SET_DEBUG_FLAG   46

/*  Allot Hardware Functions (Reserve Statement)
 */
#define EXTM_ALLOT_SS         47
#define EXTM_ALLOT_MEM        48
#define EXTM_ALLOT_PINS       49

/* Hardware configuration functions
 */
#define EXTM_CONFIGURATION    50
#define EXTM_CHAN_CONFIG      51
#define EXTM_VALIDATE_CONFIG  52

/* opcodes added as a result of PowerPC / vxWorks driver implementation */
#define EXTM_GET_ARCHITECTURE 53
#define EXTM_LOAD_BOOTROMS    54	/* VXWORKS based TM's only */

/* Pinmaps and multisite messages */
#define EXTM_LOAD_PINMAP      55
#define EXTM_ACTIVE_SITES     56

/* TM inventory global opcodes */
#define EXTM_IU_INVENTORY_FUNCTIONS  57

/* TM Baselines */
#define EXTM_BASELINE_FUNCTIONS   58

#define EXTM_LAST_GLB_OP      58

/* NOTE: We are getting near the end of our global opcodes.
 *       This is not necessarily a problem if we use a single
 *       global opcode and then branch from there.  The performance
 *       hit from putting a second specifier should be minimal.
 */

/*  All codes up to and including TM_MAX_GLOBAL_OP are
 *  reserved for this function.  Individual driver opcodes
 *  may begin with (TM_MAX_GLOBAL_OP + 1)
 */
#define TM_MAX_GLOBAL_OP    63
/* These are EXTM action packet opcodes that are reserved for
 * function packets that are general for all TM's like pin lists
 * etc..
 */
#define TM_MAX_GLOBAL_OP 63

/*These opcodes must remain in this order since they are used to
 *index into an array in the wrappers that contains pointers to the funtions
 *that execute each opcode.
 *
 *If you add new opcodes, add them to the end and update the
 *tc_drivers/extm_disp.c file extm_func[] array to include new
 *functions.
 * Remember, there may be developer wrappers that have
 *copies of the extm_disp.c file and we dont want to break them.
 */

#define EXTM_FIRST_OPCODE                 TM_MAX_GLOBAL_OP+1
#define EXTM_STATUS                       EXTM_FIRST_OPCODE
#define EXTM_CHAN_WORD                    EXTM_STATUS+1 
#define EXTM_CHAN_SET                     EXTM_CHAN_WORD+1
#define EXTM_CHAN_LIST_C                  EXTM_CHAN_SET+1
#define EXTM_CHAN_LIST_V                  EXTM_CHAN_LIST_C+1
#define EXTM_CHAN_WORD_TWO                EXTM_CHAN_LIST_V+1
#define EXTM_CHAN_SET_TWO                 EXTM_CHAN_WORD_TWO+1
#define EXTM_CHAN_LIST_C_TWO              EXTM_CHAN_SET_TWO+1
#define EXTM_CHAN_LIST_V_TWO              EXTM_CHAN_LIST_C_TWO+1
#define EXTM_PIN                          EXTM_CHAN_LIST_V_TWO+1
#define EXTM_PIN_LIST_C                   EXTM_PIN+1
#define EXTM_PIN_LIST_V                   EXTM_PIN_LIST_C+1
#define EXTM_PIN_TWO                      EXTM_PIN_LIST_V+1
#define EXTM_PIN_LIST_C_TWO               EXTM_PIN_TWO+1
#define EXTM_PIN_LIST_V_TWO               EXTM_PIN_LIST_C_TWO+1
#define EXTM_SWITCHES                     EXTM_PIN_LIST_V_TWO+1
#define EXTM_GET_INVENTORY                EXTM_SWITCHES + 1 
#define EXTM_SEND_USER_CONFIG             EXTM_GET_INVENTORY + 1 
#define EXTM_READ_POWER_1                 EXTM_SEND_USER_CONFIG + 1
#define EXTM_READ_POWER_2                 EXTM_READ_POWER_1+1
#define EXTM_READ_DUT_EEPROM_1            EXTM_READ_POWER_2+1
#define EXTM_READ_DUT_EEPROM_2            EXTM_READ_DUT_EEPROM_1+1
#define EXTM_LOAD_PINNAME                 EXTM_READ_DUT_EEPROM_2+1
#define EXTM_READ_POWER_3                 EXTM_LOAD_PINNAME+1
#define EXTM_CHECK_POWER_OK               EXTM_READ_POWER_3+1
#define EXTM_SET_TIP                      EXTM_CHECK_POWER_OK+1
#define EXTM_CLR_TIP                      EXTM_SET_TIP+1
#define EXTM_DUT_EEPROM_READ_PROCESS_ACTION  EXTM_CLR_TIP+1
#define EXTM_DUT_EEPROM_WRITE_PROCESS_ACTION  EXTM_DUT_EEPROM_READ_PROCESS_ACTION+1
#define EXTM_DUT_EEPROM_WRITE_HEADER_PROCESS_ACTION  EXTM_DUT_EEPROM_WRITE_PROCESS_ACTION+1
#define EXTM_LAST_OPCODE                     EXTM_DUT_EEPROM_WRITE_HEADER_PROCESS_ACTION+1

/*Do not change this, it is the bases for developers opcodes*/
#define EXTM_FIRST_API_OPCODE             150 /* allows for adding 75 more */

#if defined (TCOS) || defined (CX_WRAPPER)
#define hss void
#else
class hss;
#endif
/* EXTM Inventory Structure (if you change this, change extm_syntax_parser.c) */
typedef struct
    {
    unsigned short    crate;              /* The crate the board is installed into */
    unsigned short    slot;               /* The slot the board is installed into */
    unsigned short    pfx;                /* The 3-digit part # prefix */
    unsigned short    id;                 /* The 4-digit part # id */
    unsigned short    var;                /* The board variation */
    unsigned short    rev   ;             /* The board revision (Two byte acii char EX: 0x4142 (AB)*/   
    unsigned short    bank;               /* The bank number of the board */   
    unsigned short    spare;              /* A spare field which helps alignment*/
    unsigned int     snum     ;          /* The board serial number */
    hss               *hssptr   ;         /* The pointer to the hss object for this board, if it exists */
    unsigned int     hss_offset;         /* The offset address from the box number for this board      */
    unsigned int     pad[4];             /* extra space */
    } EXTM_BOARD_ENTRY;
#define NULL_INIT_EXTM_BOARD_ENTRY {0,0,0,0,0,0,0}
#define EXTM_MAX_BOARD_COUNT 256 /* Increased for StepBus 2 */

#if defined (CX_WRAPPER)
#undef hss
#endif

#endif
