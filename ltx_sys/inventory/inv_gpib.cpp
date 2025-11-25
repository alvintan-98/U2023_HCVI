/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1986 - 1997, LTX Corporation.
 */

/*
 *  inv_gpib.c - The GPIB part of the hardware prober code for the inventory project
 *
 *  Revision History:  
 *
 *  03-03-18    yux     Copied from tcif to be used in new process model
 *  02-07-24    tyf     Created from split of inv_hw_prober.c (aid with future merge into PMODEL)
 */


#include  <setjmp.h>
#include  <stdlib.h>
#include  <string.h>
#include  <strings.h>
#include  <unistd.h>
#include  <time.h>

#include "include/debug.hxx"
#include "include/util.h"

#include "include/status.h"
#include "include/global_opcodes.h"
#include "include/gpib_cmds.h"
#include "include/gpib_addr_list.h"
#include "include/values.h"
#include "include/tc_apk.ph"

#include "include/tm_setup_cmds.ph" //for proc_send_apk
#include "include/pr_libs.hxx"
#include "include/proc_args.hxx"
#include "include/tester_board_database.hxx"

#include "include/ltx_gpib.hxx"
#include "include/inv_gpib.h"
#include "include/inv_pseudo_crates.hxx"
#include "tc/tm_support.hxx"
#include "include/saps.h"
#include "mtplib/bswap.h"
#include <sys/types.h>

#define GPIB_DEFAULT_TIMEOUT  1.0
#define DEFAULT_TO                 300  /* default timeout in ms - trial and error           */
#define DEFAULT_CLR                100  /* default device clear in ms                        */

/* ANRITSU NOTE: We do this because we were informed by apps group that
 *               the anritsu does not have an ID command.  However, I
 *               found an "IDY" specified in the list of standard GPIB
 *               commands in the back of the manual, so some permutation
 *               on this might be worth trying.  - gjr
 */
#define ANRITSU_ID           "FR 1234567890 HZ\r\n|FROA\r\n"

#define FOUND_STR            " found"
#define FOUND_STR_SIZEOF     (sizeof (FOUND_STR))


static BOOL get_portable_gpib_table( GPIB_INVENTORY_TABLE *portable_gpib_inv_table );
static VOID init_gpib_mutable_fields ( GPIB_INVENTORY_TABLE *gpib_inv_tab );
static VOID set_all_devices_to_cleared ( GPIB_INVENTORY_TABLE *gpib_inv_tab );
static VOID get_max_dev_clear ( GPIB_INVENTORY_TABLE *gpib_inv_tab );
static BOOL initialize_gpib ( GPIB_INVENTORY_TABLE *gpib_inv_tab );
static BOOL remote_enable_on ( GPIB_INVENTORY_TABLE *gpib_inv_tab );
static BOOL send_all_dev_clear ( GPIB_INVENTORY_TABLE *gpib_inv_tab );
static BOOL all_slots_queried ( GPIB_INVENTORY_TABLE *gpib_inv_tab );
static VOID find_devices_that_have_cleared ( GPIB_INVENTORY_TABLE *gpib_inv_tab,
                                              time_t begin_time );
static VOID make_queries_to_gpib ( GPIB_INVENTORY_TABLE *gpib_inv_tab );
static GPIB_COMPARE_ENTRY *get_compare_entry_match ( GPIB_INVENTORY_TABLE *gpib_inv_tab,
                                                      GPIB_QUERY_ENTRY *query_entry );
static VOID add_gpib_boards ( COUNT crate, 
                               GPIB_INVENTORY_TABLE *gpib_inv_tab );
static BOOL send_id_string_to_sim_gpib ( GPIB_INVENTORY_TABLE *gpib_inv_tab,
                                          GPIB_QUERY_ENTRY *query_entry );
static BOOL send_id_string_to_tc_gpib  (  GPIB_INVENTORY_TABLE *gpib_inv_tab,
                                           GPIB_QUERY_ENTRY *query_entry );
static BOOL talk_to_gpib_adr_with_string ( WORD tmid, WORD adr, WORD opcode,
                            WORD handshake, TEXT *command );
static BOOL set_gpib_timeout_to_float ( WORD tmid, WORD opcode, FLOAT timeout );
static WORD listen_to_gpib_adr_into_string ( WORD tmid, WORD adr, WORD opcode,TEXT *response );

/* Serial number getting functions */
static VOID default_ee  ( BOARD_DATA *eeprom, TEXT *resp_string);
static VOID sme_eeprom  ( BOARD_DATA *eeprom, TEXT *resp_string);
static VOID smhu_eeprom ( BOARD_DATA *eeprom, TEXT *resp_string);
static VOID smiq_eeprom ( BOARD_DATA *eeprom, TEXT *resp_string);
static VOID aws800_ee   ( BOARD_DATA *eeprom, TEXT *resp_string);
static VOID aws1000_ee  ( BOARD_DATA *eeprom, TEXT *resp_string);
static VOID aws2000_ee  ( BOARD_DATA *eeprom, TEXT *resp_string);
static VOID dts_eeprom  ( BOARD_DATA *eeprom, TEXT *resp_string);
static VOID acmux_eeprom( BOARD_DATA *eeprom, TEXT *resp_string);
static VOID func_ptr_aws_1000_ee( BOARD_DATA *eeprom, TEXT *resp_string);
static VOID func_ptr_aws_2000_ee( BOARD_DATA *eeprom, TEXT *resp_string);
static VOID agilent_eeprom ( BOARD_DATA *eeprom, TEXT *resp_string);


/* Global used as a shortcut to fake the gpib inventory */
BOOL  virtual_gpib_read = FALSE;


//Note: those tables must be maintained so that only head 1 entry is listed, all others will not be processed

static GPIB_QUERY_ENTRY portable_gpib_query_table [] =
{
    /*                               Follow Read                                          Device  Device    Talk                      Hardware     */
    /* Timeout(ms)  Device clear(ms)  Char  Delay Slot  Head Num   TM Required  TM Present Cleared Queried  Handshake      Id Command  ID String    */
    /* -----------  ----------------  ----  ----- ----  --------   -----------  ---------- ------- -------  ---------      ----------  ---------    */
    /*  DVM's are portable and the powerup check is time-consuming and useless - cal_chk meeting */
    {  DEFAULT_TO,      DEFAULT_CLR, '\0',      0, 22,  1,   NO_TM_REQD,     FALSE,  FALSE,  FALSE,  SEND_END   ,   "ID?;"    , "HP dvm"   ,""  }, 
    {  DEFAULT_TO,             2000, '\0',      0,  9,  1,   NO_TM_REQD,     FALSE,  FALSE,  FALSE,  SEND_END   ,   "ID?;"    , "urv5 dvm" ,""  }
};

static GPIB_COMPARE_ENTRY portable_gpib_compare_table [] =
{
    /* Slot  Pfx   Part         EEprom Function    Response Substring */
    /* ----  ---   ---------    ---------------    ------------------ */
    {    9,  874,  9749,        default_ee,        "URV5"     , "URV5 dvm found" },
    {   22,  874,  9669,        default_ee,        "HP3457A"  , "HP 3457A dvm found" },
    {   22,  874,  5193,        default_ee,        "HP3458A"  , "HP 3458A dvm found" },
};

static GPIB_QUERY_ENTRY op_gpib_query_table [MAX_GPIB_SLOTS] =
{
    /*              Device      Follow Read                                                                 Device  Device   Talk                Hardware                             */
    /* Timeout(ms)  clr(ms)      Char  Dly(ms)    Slot                Head Num      TM Required  TM Present Cleared Queried  Handshake           Id Command   ID String  Resp String  */
    /* -----------  -------      ----  ------  --------------      --------------   -----------  ---------- ------- -------  ---------           ----------   ---------  -----------  */
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" },
    {           0,       0,     '\0',      0,              0,    1,   NO_TM_REQD,      FALSE,  FALSE,  FALSE,  SEND_END,                   "",        "",         "" }
};

static GPIB_COMPARE_ENTRY op_gpib_compare_table [MAX_GPIB_SLOTS] =
{
    /*       Slot            Pfx   Part   EEprom Function  Response Substr      Found Hardware    */
    /*   ---------------     ---   -----  ---------------  ---------------      --------------    */
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   },
    {                 0,       0,     0,      default_ee,             "?",                  ""   }
};

static WORD portable_query_entries     = ( sizeof (portable_gpib_query_table)   / sizeof (GPIB_QUERY_ENTRY) );
static WORD portable_compare_entries   = ( sizeof (portable_gpib_compare_table) / sizeof (GPIB_COMPARE_ENTRY) );

static WORD op_gpib_num_query_entries  = 0;

static BOOL gpib_init_done             = FALSE;

static BOOL op_gpib_crate_type_present = FALSE;


const WORD MILLISECONDS_PER_SECOND      = 1000;
const WORD CLEAR_DELAY                  = 3;   /* delay (sec) if a follow character is sent
                                                * after the device clear 
                                                */


/*-h- VOID  inventory_GPIB_portable ( VOID **err_queue )
 * err_queue    - the standard error queue
 *
 * This routine inventories portable GPIB devices (DVM's)
 * IMPORTANT NOTICE: this function to work properly
 * requires the inventory of the drivers to be finished before
 * it starts
 */
VOID  inventory_GPIB_portable ( VOID **err_queue )
    {
    GPIB_INVENTORY_TABLE gpib_inv_table = GPIB_INVENTORY_TABLE_NULL_INIT;
    BOOL ret_status = TRUE;
    
    TRACE trace("inventory_GPIB_portable");
    
    if (cx_tester_flag) /* CX does not support TM_USER_GPIB, don't want to see any errors SPR 85562 */
        {return;}

    if ( using_sim )
	{
        //	uncomment to make visible in simulator
    	//  driver_is_present[TM_USER_GPIB] = 1;
	}
    else
	{
        if( !driver_is_present[TM_USER_GPIB] )
            {
            pr( P_MSG,"    ...inventory_GPIB_portable(): GPIB driver has not been found \n");
            return;
            }
	}
    
    if (TRUE == op_gpib_crate_type_present)
        {
        // Do nothing if OP type...
        }
    else
        {
        get_portable_gpib_table ( &gpib_inv_table );
        ret_status = gpib_board_manager ( CR_NUM_USER_GPIB, 
                                          &gpib_inv_table );
        }

    //sort the user_GPIB table since new stuff is added in and we can't guarantee they are ordered
    sort_crate_slots(CR_NUM_USER_GPIB);
    
    if( ! ret_status )
        {
        pr(P_BTUP,"inventory_GPIB_portable(): error in gpib_board_manager()\n");
        pr_queue_add( err_queue, P_BTUP,"inventory_GPIB_portable(): error in gpib_board_manager()\n");
        }

    /*
     * This is so that GPIB initialization will be done if we do a reboot tester
     */
    gpib_init_done = FALSE;
    }

/********************************************************************
 *    SECTION: GPIB CRATES
 *
 *  The GPIB crates are the system and user gpib buses.  Each device
 *  on the bus has its own address from 0-30.  These addresses are
 *  abstracted to be slots in the crate.  The tables must be static to
 *  keep them from going out of scope.
 ********************************************************************/

                                              
/*-h- BOOL get_user_gpib_crate ( GPIB_INVENTORY_TABLE *user_gpib_inv_table )
 *
 * crate - The crate number of the backplane
 * 
 * This routine gets the respective info for the user gpib.
 * The local tables for the user gpib are set up in this 
 * routine and plugged into a larger structure.  This 
 * structure is then passed into a generic routine which
 * will do either gpib.
 */
BOOL get_user_gpib_crate ( GPIB_INVENTORY_TABLE *user_gpib_inv_table )
    {
    static GPIB_QUERY_ENTRY user_gpib_query_table [] =
        {
   /*              Device    Follow Read                                                          Device  Device    Talk                   Hardware     */
   /* Timeout(ms)  clr(ms)    Char  Dly(ms)         Slot            Head Num      TM Required  TM Present Cleared Queried  Handshake      Id Command  ID String    */
   /* -----------  -------    ----  ------  -------------------  --------------   -----------  ---------- ------- -------  ---------      ----------  ---------    */
  { DEFAULT_TO,    6000,     '\0',  0,  CTMU_GPIB_ADR,          1,   NO_TM_REQD,     FALSE,  FALSE,  FALSE,  SEND_END   ,   ":SYST:NOGO|*IDN?", "CTMU"                   ,"" },
  { DEFAULT_TO,       5,     '\0',  0,  RE122_GPIB_ADR,         1,    TM_RF01_1,     FALSE,  FALSE,  FALSE,  SEND_END   ,   "ID?"     , "RE 122 for rf01"                ,"" }, 
  { DEFAULT_TO,      15,     '\0',  0,  RF_GEN_1_GPIB_ADR,      1,    TM_RF02_1,     FALSE,  FALSE,  FALSE,  SEND_END   ,   "*IDN?\n" , "SMHU, SMIQ or SME rf generator" ,"" },
  { DEFAULT_TO,      15,     '\0',  0,  RF_GEN_2_GPIB_ADR,      1,    TM_RF02_2,     FALSE,  FALSE,  FALSE,  SEND_END   ,   "*IDN?\n" , "SMHU, SMIQ or SME rf generator" ,"" },
  { DEFAULT_TO,      15,     '\0',  0,  RF_GEN_2_GPIB_ADR,      1,    TM_RF02_1,     FALSE,  FALSE,  FALSE,  SEND_END   ,   "*IDN?\n" , "SMHU, SMIQ or SME rf generator" ,"" },
  { DEFAULT_TO,    1000,     '\0',  0,  ACMUX_GPIB_ADR,         1,   NO_TM_REQD,     FALSE,  FALSE,  FALSE,  SEND_END   ,   "*IDN?\n" , "ACMUX"                          ,"" },
  { DEFAULT_TO,      15,     '\0',  0,  RF_LOC_OSC_1_GPIB_ADR,  1,    TM_RF02_1,     FALSE,  FALSE,  FALSE,  SEND_END   ,   "*IDN?\n" , "SMHU or SME rf loc osc"         ,"" }, 
  { DEFAULT_TO,      15,     '\0',  0,  RF_LOC_OSC_1_GPIB_ADR,  1,    TM_RF02_1,     FALSE,  FALSE,  FALSE,  SEND_NO_END,   ANRITSU_ID, "ANRITSU loc osc rf02_1"         ,"" }, 
  { DEFAULT_TO,      15,     '\0',  0,  RF_LOC_OSC_2_GPIB_ADR,  1,    TM_RF02_2,     FALSE,  FALSE,  FALSE,  SEND_END   ,   "*IDN?\n" , "SMHU loc osc rf02_2"            ,"" },
  { DEFAULT_TO,      15,     '\0',  0,  RF_LOC_OSC_2_GPIB_ADR,  1,    TM_RF02_2,     FALSE,  FALSE,  FALSE,  SEND_NO_END,   ANRITSU_ID,"ANRITSU loc osc rf02_2"          ,"" }, 
  { DEFAULT_TO,    7000,     '\0',  0,  AWS_HD1_GPIB_ADR,       1,    TM_AWS_2K,     FALSE,  FALSE,  FALSE,  SEND_END   ,   "*IDN?"   , "AWS 2000 hd 1"                  ,"" },
  {       1000,    5000,      'E',  0,  AWS_HD1_GPIB_ADR,       1,   NO_TM_REQD,     FALSE,  FALSE,  FALSE,  SEND_END   ,   "CONFIG"  , "VMS 320, AWS 800 or 1000 hd 1"  ,"" },
  { DEFAULT_TO, DEFAULT_CLR, '\0',  0,  KEITHLY_1_GPIB_ADR,     1,       TM_PVI,     FALSE,  FALSE,  FALSE,  SEND_NO_END,   "U0X"     , "Keithley 237 unit #1"           ,"" }, 
  { DEFAULT_TO, DEFAULT_CLR, '\0',  0,  KEITHLY_2_GPIB_ADR,     1,       TM_PVI,     FALSE,  FALSE,  FALSE,  SEND_NO_END,   "U0X"     , "Keithley 237 unit #2"           ,"" }, 
  { DEFAULT_TO, DEFAULT_CLR, '\0',  0,  AGILENT_GPIB_ADR,       1,   NO_TM_REQD,     FALSE,  FALSE,  FALSE,  SEND_END,      "*IDN?"   , "E8267D"                         ,"" }, 
/*  DVM's are portable and the powerup check is time-consuming and useless - cal_chk meeting */                                 
/*  {  DEFAULT_TO,      DEFAULT_CLR, '\0',   22,  1,   NO_TM_REQD,     FALSE,  FALSE,  FALSE,  SEND_END   ,   "ID?;"    , "HP dvm"                          }, */
/*  {  DEFAULT_TO,             2000, '\0',    9,  1,   NO_TM_REQD,     FALSE,  FALSE,  FALSE,  SEND_END   ,   "ID?;"    , "urv5 dvm"                        }, */
/*  VMS 320 = AWS 800 without an OS driver = same hardware & a cadence driver! - hd 1 only */                                   
/*  {        5000,            15000,  'E',   12,  1,       TM_AWS,     FALSE,  FALSE,  FALSE,  SEND_END   ,   "CONFIG"  , "VMS 320, AWS 800 or 1000 hd 1"   }, */
/*  Quad Power Supply is not used in any TM I know of */                                                                        
/*  {  DEFAULT_TO,      DEFAULT_CLR, '\0',    5,  1,   NO_TM_REQD,     FALSE,  FALSE,  FALSE,  SEND_END   ,   "ID?"     , "quad power supply"               }, */ 
        };

#ifdef OFFICIAL_PART_NUMBERS
874-5193-00   - hp dvm MULTIMETR,HP3458A
874-9669-00   - hp dvm MULTIMETR,HP3457A
874-9782-00 RE122 SYNTHESIZED RF GEN
876-1232-00 PS QUAD OUTPUT    HP6624A 
874-9749-00   - urv5
875-0444-00 RF SIG GEN MG3633A L C RLS EMA Each ANRITSU WILTRON SALES COMPANY MG3633A-WITH MG3633A.03 1 29108.00
874-9982-00 ARBITRARY WAVEFORM GEN 800 MS/S 2M OUTPUT MEM LD B RLS PER Each ANALOGIC CORPORATION (REQUIRES CE MARK) C 18895.00
874-9982-02 ARB WAVEFORM GEN 1000MS/S 2M/64 MEMORY LD A RLS PER Each ANALOGIC CORPORATION (CERT.OF CALIBRATION REQUIRED) C 18895.00
874-9982-03 ARB WAVEFORM GEN 2000MS/S 2M/64 MEMORY LD A RLS PER Each ANALOGIC CORPORATION (CERT.OF CALIBRATION REQUIRED) C 18895.00
876-1225-00 OEM-KEITHLEY-237 1100V/10MA-P.S L C RLS PWR Each KEITHLEY INSTRUMENTS SOURCE MEASUREMENT UNIT 1 7995.00
874-5224-00 SCOPE,CNTR,DTS2070
874-5282-00 CNTR,DTS-2075,
875-0510-00 RF SIG GEN   0.1-2080 MHZ L A RLS EMA Each ANRITSU WILTRON SALES COMPANY MG3602A 
#endif /*  OFFICIAL_PART_NUMBERS */

    static GPIB_COMPARE_ENTRY user_gpib_compare_table [] =
        {
            /*       Slot            Pfx   Part   EEprom Function  Response Substr      Found Hardware    */
            /*   ------------------  ---   -----  ---------------  ---------------      --------------    */
            {    RE122_GPIB_ADR,         874,  9782,    default_ee,    "RE"                 , "RE 122 found"                        },
            {    CTMU_GPIB_ADR,          874,  5282,    dts_eeprom,    "WAVECREST,DTS-2075" , "CTMU found"                          },
            {    CTMU_GPIB_ADR,          874,    23,    dts_eeprom,    "WAVECREST,DTS-2077" , "CTMU found"                          },
            {    CTMU_GPIB_ADR,          874,  5224,    default_ee,    "WAVE,DTS-2070"      , "CTMU found"                          },
            {    HP_QUAD_PWR_GPIB_ADR,   876,  1232,    default_ee,    "HP6624A"            ,  "Quad power supply found"            },
            {    RF_GEN_1_GPIB_ADR,      875,   443,   smhu_eeprom,    "SMHU"               ,  "SMHU  rf generator found"           },
            {    RF_GEN_1_GPIB_ADR,      875,   530,   smiq_eeprom,    "SMIQ"               ,  "SMIQ  rf generator found"           },
            {    RF_GEN_1_GPIB_ADR,      875,   526,    sme_eeprom,    "Schwarz,SME"        ,  "SME rf generator found"             },
            {    RF_GEN_2_GPIB_ADR,      875,   443,   smhu_eeprom,    "SMHU"               ,  "SMHU  rf generator found"           },
            {    RF_GEN_2_GPIB_ADR,      875,   530,   smiq_eeprom,    "SMIQ"               ,  "SMIQ  rf generator found"           },
            {    RF_GEN_2_GPIB_ADR,      875,   526,    sme_eeprom,    "Schwarz,SME"        ,  "SME rf generator found"             },
            {    URV5_GPIB_ADR,          874,  9749,    default_ee,    "URV5"               ,  "URV5 dvm found"                     },
            {    ACMUX_GPIB_ADR,         865,  7263,  acmux_eeprom,    "ACMUX"              ,  "ACMUX found"                        },
            {    RF_LOC_OSC_1_GPIB_ADR,  875,   443,   smhu_eeprom,    "SMHU"               ,  "SMHU rf local oscillator found"     },
            {    RF_LOC_OSC_1_GPIB_ADR,  875,   526,    sme_eeprom,    "Schwarz,SME"        ,  "SME rf local oscillator found"      },
            {    RF_LOC_OSC_1_GPIB_ADR,  875,   444,    default_ee,    "1234567890"         ,  "ANRITSU rf local oscillator found"  },
            {    RF_LOC_OSC_2_GPIB_ADR,  875,   443,   smhu_eeprom,    "SMHU"               ,  "SMHU rf local oscillator found"     },
            {    RF_LOC_OSC_2_GPIB_ADR,  875,   444,    default_ee,    "1234567890"         ,  "ANRITSU  rf local oscillator found" },
            {    AWS_HD1_GPIB_ADR,       874,  9982,    aws2000_ee,    "Analogic, Model 250, 2, 2.0T"  ,  "AWS 2000 found"          }, 
            {    AWS_HD1_GPIB_ADR,       874,  9982,    aws2000_ee,    "Analogic, Model 250, 0, 003"   ,  "AWS 2000(proto) found"   }, 
            {    AWS_HD1_GPIB_ADR,       874,  9982,    aws1000_ee,    "Rev 1.06"                      ,  "AWS 1000 found"          },
            {    AWS_HD1_GPIB_ADR,       874,  9982,     aws800_ee,    "Rev 1.05"                      ,  "AWS 800 found"           },
            {    AWS_HD2_GPIB_ADR,       874,  9982,    aws2000_ee,    "Analogic, Model 250, 2, 2.0T"  ,  "AWS 2000 found"          },
            {    AWS_HD2_GPIB_ADR,       874,  9982,    aws2000_ee,    "Analogic, Model 250, 0, 003"   ,  "AWS 2000(proto) found"   },
            {    AWS_HD2_GPIB_ADR,       874,  9982,    aws1000_ee,    "Rev 1.06"            ,  "AWS 1000 found"                    },
            {    AWS_HD2_GPIB_ADR,       874,  9982,     aws800_ee,    "Rev 1.05"            ,  "AWS 800 found"                     },
            {    KEITHLY_1_GPIB_ADR,     876,  1225,    default_ee,    "NRDBV"               ,  "Keithley 237 unit #1 found"        },
            {    KEITHLY_2_GPIB_ADR,     876,  1225,    default_ee,    "NRDBV"               ,  "Keithley 237 unit #2 found"        },
            {    HP_DVM_GPIB_ADR,        874,  9669,    default_ee,    "HP3457A"             ,  "HP 3457A dvm found"                },
            {    HP_DVM_GPIB_ADR,        874,  5193,    default_ee,    "HP3458A"             ,  "HP 3458A dvm found"                },
            {    AGILENT_GPIB_ADR,       875,   754,    agilent_eeprom,    "E8267D"              ,  "Agilent Signal Generator found"                }
        };

    WORD query_entries =   ( sizeof (user_gpib_query_table) / sizeof (GPIB_QUERY_ENTRY) );
    WORD compare_entries = ( sizeof (user_gpib_compare_table) / sizeof (GPIB_COMPARE_ENTRY) );

    TRACE trace("get_user_gpib_crate");

    /* Set up the comprehensive table and process elsewhere */
    user_gpib_inv_table->num_query_entries    = query_entries;
    user_gpib_inv_table->query_table          = user_gpib_query_table;
    user_gpib_inv_table->num_compare_entries  = compare_entries;
    user_gpib_inv_table->compare_table        = user_gpib_compare_table;
    user_gpib_inv_table->device_type          = TM_USER_GPIB;
    user_gpib_inv_table->ren_opcode           = GP_REN ;   
    user_gpib_inv_table->init_opcode          = GP_INIT ;   
    user_gpib_inv_table->talk_opcode          = GP_TALK ;    
    user_gpib_inv_table->listen_opcode        = GP_LISTEN ; 
    user_gpib_inv_table->timeout_opcode       = GP_TIMEOUT ;
    user_gpib_inv_table->glbl_clear_opcode    = GP_DCL ;
    user_gpib_inv_table->dev_clear_opcode     = GP_SDCL ;
    user_gpib_inv_table->max_glbl_clear_index = 0;
    return TRUE;
    }




/*-h- BOOL get_sys_gpib_crate ( GPIB_INVENTORY_TABLE *sys_gpib_inv_table )
 *
 * crate - The crate number of the backplane
 * 
 * This routine sets up the table info for the system gpib
 * and submits it to add_gpib_boards().
 * The local tables for the sys gpib are set up in this 
 * routine and plugged into a larger structure.  This 
 * structure is then passed into a generic routine which
 * will do either gpib.
 */
BOOL get_sys_gpib_crate ( GPIB_INVENTORY_TABLE *sys_gpib_inv_table )
    {
    static GPIB_QUERY_ENTRY sys_gpib_query_table [] =
        {
    /*              Device    Follow Read                    TM         TM       Device  Device  Talk                 Hardware       */
    /* Timeout(ms)  clear(ms)  Char  Dly(ms)    Slot          Head Num  Required   Present  Cleared Queried Handsh    Id Comm.   ID String      */
    /* -----------  --------- ------ ------  -----------      -------   --------   -------  ------  ------  -------   ---------  ----------    ---------      */
    {  DEFAULT_TO,      2000,   '\0',  0, URV5_GPIB_ADR,    1, NO_TM_REQD, FALSE,  FALSE,  FALSE,  SEND_END, "ID?;",    "urv5 dvm"   ,""  },   /* urv5 dvm    */  
    {  DEFAULT_TO, DEFAULT_CLR, '\0',  0, HP_DVM_GPIB_ADR,  1, NO_TM_REQD, FALSE,  FALSE,  FALSE,  SEND_END, "ID?;",    "HP dvm"     ,""  },   /* HP dvm */
        };      

    static GPIB_COMPARE_ENTRY sys_gpib_compare_table [] =
        {
            /*    Slot          Pfx   Part      EEprom Function    Response Substr  Found Hardware    */
            /* ---------------  ---   -------   ---------------    ---------------  --------------    */
            { URV5_GPIB_ADR,    874,  9749,     default_ee,        "URV5"        ,  "URV5 dvm found"                     },
            { HP_DVM_GPIB_ADR,  874,  9669,     default_ee,        "HP3457A"     ,  "HP 3457A dvm found"                 },
            { HP_DVM_GPIB_ADR,  874,  5193,     default_ee,        "HP3458A"     ,  "HP 3458A dvm found"                 },
        };

    WORD query_entries =   ( sizeof (sys_gpib_query_table) / sizeof (GPIB_QUERY_ENTRY) );
    WORD compare_entries = ( sizeof (sys_gpib_compare_table) / sizeof (GPIB_COMPARE_ENTRY) );

    TRACE trace("get_sys_gpib_crate");

    sys_gpib_inv_table->num_query_entries    = query_entries;
    sys_gpib_inv_table->query_table          = sys_gpib_query_table;
    sys_gpib_inv_table->num_compare_entries  = compare_entries;
    sys_gpib_inv_table->compare_table        = sys_gpib_compare_table;
    sys_gpib_inv_table->device_type          = TM_SYS_GPIB;
    sys_gpib_inv_table->ren_opcode           = SGP_EN_REMOTE ;   
    sys_gpib_inv_table->init_opcode          = SGP_INIT ;   
    sys_gpib_inv_table->talk_opcode          = SGP_TALK_STD ;   
    sys_gpib_inv_table->listen_opcode        = SGP_LISTEN ; 
    sys_gpib_inv_table->timeout_opcode       = SGP_TIMEOUT ;
    sys_gpib_inv_table->dev_clear_opcode     = SGP_SEL_DEV_CLR ;
    sys_gpib_inv_table->glbl_clear_opcode    = SGP_DEV_CLR ;
    sys_gpib_inv_table->max_glbl_clear_index = 0;
    return TRUE;
    }


/*-h- BOOL gpib_board_manager ( COUNT crate, GPIB_INVENTORY_TABLE *gpib_inv_tab )
 *
 *  crate      - The crate to add the boards to
 *  gpib_inv_tab - The gpib table to feed to the tc
 * 
 *  This routine controls the additions of gpib boards to the inventory board
 *  database.  It does the following:
 *      1. Fills in the tm_present and response fields of the query_table.
 *      2. If it is a simulator:
 *         A) It sets the device cleared boolean to TRUE for all hardware
 *         Else:
 *         A) Finds the maximum device clear time for all the devices on the bus
 *         B) Initialize the bus 
 *         C) Send a device clear to each address
 *         D) Tells the user to wait.
 *      3. Get the ID info for each gpib address.  It does this as the devices 
 *         with long device clear times clear, thus saving several seconds on
 *         device timeouts.
 *      4. Compares the responses to queries to the compare table and adds
 *         matches to the board database.
 */
BOOL gpib_board_manager ( COUNT crate, GPIB_INVENTORY_TABLE *gpib_inv_tab)
    {
    BOOL ret_status = TRUE;
    time_t begin_time = 0;
    WORD          tmid = 0;
    WORD  opcode = 0;
    FLOAT timeout = 0.0;

    TRACE trace("gpib_board_manager");

    init_gpib_mutable_fields ( gpib_inv_tab );

    if (gpib_inv_tab->head_set != 1)
        return FALSE;
    
    if (  virtual_gpib_read || using_sim  )
        {
        set_all_devices_to_cleared ( gpib_inv_tab );
        }
    else if ( gpib_init_done == FALSE ) /* This function is called multiple
                                           times so no reason to init the
                                           GPIB more than once */
        {
        get_max_dev_clear ( gpib_inv_tab );
        
        /* Actually, we are sending queries as the devices clear, but ... */
        pr ( P_BTUP, 
             (TEXT *) "    ...Waiting to clear the %s bus devices\n",
             tmid_to_tmname ( gpib_inv_tab->device_type ) );

        initialize_gpib    ( gpib_inv_tab );
	ltx_wait(10);
        remote_enable_on   ( gpib_inv_tab );
        send_all_dev_clear ( gpib_inv_tab );
        remote_enable_on   ( gpib_inv_tab );
	ltx_wait(10);
        gpib_init_done = TRUE;
        }

    time ( &begin_time );

    while ( ! all_slots_queried ( gpib_inv_tab ) )
        {
        find_devices_that_have_cleared ( gpib_inv_tab, begin_time );
        make_queries_to_gpib ( gpib_inv_tab );
        }
    add_gpib_boards ( crate, gpib_inv_tab );

    tmid      = gpib_inv_tab->device_type;
    opcode    = gpib_inv_tab->timeout_opcode;
    timeout   = GPIB_DEFAULT_TIMEOUT ;
    set_gpib_timeout_to_float ( tmid, opcode, timeout );    
    
    tmid      = gpib_inv_tab->device_type;
    opcode    = gpib_inv_tab->timeout_opcode;
    timeout   = GPIB_DEFAULT_TIMEOUT ;
    set_gpib_timeout_to_float ( tmid, opcode, timeout );    
    return ret_status;
    }


/*-h- BOOL op_gpib_fill_in_crate_info ( void )
 *  
 * This function tests for data in crate number 67 (USER_GPIB) as obtain from
 * the user_config file. If this crate is present then the user_config info
 * is used for query / compare of GPIB devices, instead of the hard coded
 * tables. This is the first part of meeting the Open Platform requirements.
 * This code is backwards compatible in that if there is no crate 67 info,
 * the hard coded data is used.
 *
 */

/*
 ***********************************************************************
 In order to use the same 'all_configurator_rules' file, below are the 
 current hard coded address and devices that are supported...
 
 user_config example:
 
  
CRATE 67: GPIB_OP_CRATE             781-00-AA-?       -opt -head all
      P4: GPIB_RE122               9782-00-AA-?  1    -opt   -- "RE 122 found"
      P5: DTS2075                  5282-00-AA-?  1    -opt   -- "CTMU found"
--    P5: DTS2077                    23-00-AA-?  1    -opt   -- "CTMU found"    
--    P5: DTS2070                  5224-00-AA-?  1    -opt   -- "CTMU found"    
--    P5: GPIB_QUAD_POWER_SUP      1232-00-AA-?  1    -opt   -- "Quad power supply found"                          
      P6: GPIB_RF_GEN_SMHU          443-00-AA-?  1    -opt   -- "SMHU  rf generator found"
--    P6: GPIB_RF_GEN_SMIQ          530-00-AA-?  1    -opt   -- "SMIQ  rf generator found"
--    P6: GPIB_RF_GEN_SME03         526-00-AA-?  1    -opt   -- "SME rf generator found"
      P7: GPIB_RF_GEN_SMHU          443-00-AA-?  1    -opt   -- "SMHU  rf generator found"
--    P7: GPIB_RF_GEN_SMIQ          530-00-AA-?  1    -opt   -- "SMIQ  rf generator found"
--    P7: GPIB_RF_GEN_SME03         526-00-AA-?  1    -opt   -- "SME rf generator found"               
      P9: GPIB_URV_5               9749-00-AA-?  1    -opt   -- "URV5 dvm found"
     P10: ACMUX                    7263-00-AA-?  1    -opt   -- "ACMUX found"
--   P10: GPIB_RF_GEN_SMHU          443-00-AA-?  1    -opt   -- "SMHU rf local oscillator found"
--   P10: GPIB_RF_GEN_SME03         526-00-AA-?  1    -opt   -- "SME rf local oscillator found" 
--   P10: GPIB_LOC_OSC_ANRITSU      444-00-AA-?  1    -opt   -- "ANRITSU rf local oscillator found"
     P11: GPIB_RF_GEN_SMHU          443-00-AA-?  1    -opt   -- "SMHU rf local oscillator found"
--   P11: GPIB_LOC_OSC_ANRITSU      444-00-AA-?  1    -opt   -- "ANRITSU  rf local oscillator found"
     P12: GPIB_AWS_2000            9982-00-AA-?  1    -opt   -- "AWS 2000 found"
--   P12: GPIB_AWS_2000            9982-00-AA-?  1    -opt   -- "AWS 2000(proto) found"
--   P12: GPIB_AWS_1000            9982-00-AA-?  1    -opt   -- "AWS 1000 found"
--   P12: GPIB_AWS_800             9982-00-AA-?  1    -opt   -- "AWS 800 found"
     P13: GPIB_AWS_2000            9982-00-AA-?  1    -opt   -- "AWS 2000 found"
--   P13: GPIB_AWS_2000            9982-00-AA-?  1    -opt   -- "AWS 2000(proto) found"
--   P13: GPIB_AWS_1000            9982-00-AA-?  1    -opt   -- "AWS 1000 found"
--   P13: GPIB_AWS_800             9982-00-AA-?  1    -opt   -- "AWS 800 found"
     P16: GPIB_KEITHLEY_237        1225-00-AA-?  1    -opt   -- "Keithley 237 unit #1 found"
     P17: GPIB_KEITHLEY_237        1225-00-AA-?  1    -opt   -- "Keithley 237 unit #2 found"
     P22: GPIB_HP3457A             9669-00-AA-?  1    -opt   -- "HP 3457A dvm found"
--   NB! Max GPIB slot allowed is 30 or GPIB address 30...

 ***********************************************************************
 */

BOOL op_gpib_fill_in_crate_info (void)
    {
    COUNT      gpib_device_count;
    COUNT      index;
    COUNT      str_len;

    SLOT_DATA *board_ptr;

    CRATE_DATA *crate = get_crate(CR_NUM_USER_GPIB);

    if ((NULL != crate) && (!partial_powerup || (PPU_AND_INV && (ppu_hdwr.crate_num == CR_NUM_USER_GPIB))))
        {
        if (debug_extm_inventory)
            {
            pr(P_LTX_ALL, "Open Platform gpib type == TRUE\n");
            }

        if (0 == crate->board_ct)
            {
            /* No boards present... */
            op_gpib_crate_type_present = FALSE;
            return (FALSE);
            }
        else
            {
            gpib_device_count = crate->board_ct;
            if (gpib_device_count > MAX_GPIB_SLOTS)
                {
                gpib_device_count = MAX_GPIB_SLOTS;
                }
            }

        if (NULL == crate->board_data)
            {
            op_gpib_crate_type_present = FALSE;
            return (FALSE);
            }
        else
            {
            board_ptr = crate->board_data;
            }

        index = 0;

        /* Check all slots */
        while (gpib_device_count > 0)
            {     
            if (NULL != board_ptr->config)
                {
                op_gpib_query_table[index].slot     = board_ptr->slot; 
                op_gpib_query_table[index].head_set = board_ptr->head;

                /* Extra 1 is for the NULL char...
                 */ 
                str_len = strlen (board_ptr->brd_name) + 1;
                if (str_len > (MAX_GPIB_STRING - FOUND_STR_SIZEOF))
                    {
                    str_len = (MAX_GPIB_STRING - FOUND_STR_SIZEOF);
                    }

                strncpy (op_gpib_query_table[index].hdw_id_string,   board_ptr->brd_name, str_len);

                strncpy (op_gpib_compare_table[index].found_string,  board_ptr->brd_name, str_len);
                strcat  (op_gpib_compare_table[index].found_string,  FOUND_STR);

                op_gpib_compare_table[index].slot   = board_ptr->slot;

                /*
                 * op_gpib_compare_table[index].pfx = board_ptr->config->board_spec.pn_pfx;
                 *
                 * This does not reflect the correct prefix! Will have to get it from the 'gpib_devices' file...
                 */

                op_gpib_compare_table[index].part   = board_ptr->config->board_spec.id;

                index++;
                }

            board_ptr++;
            gpib_device_count--;
            }

        op_gpib_num_query_entries = index;

/*
 ***********************************************************************
        Parsing the 'gpib_devices' file, or data fill in, should be done here...
        Second part of meeting gjr's spec i.e. Open Platform requirements
  
        Spec example:
        
        PARAM_SET(timeout=1000ms, idstring="IDN?", handshake=SEND_END, device_clr=6000ms)
        --  Board Name-Var-Rev     Returned ID Substring      
        --  -------------------    ---------------------      
            GPIB_DTS_2070-00-AA    "ctmu-2chan-100-\([0-9]*\)"   -- Regexp captures serial #
            GPIB_DTS_2075-00-AA    "ctmu-8chan-100"
            GPIB_DTS_2075-01-AA    "ctmu-8chan-101"
        
        PARAM_SET(timeout=300ms, idstring="ID?", handshake=SEND_NO_END, device_clr=1000ms)
        --  Board Name-Var-Rev    Returned ID Substring      
        --  ------------------    ---------------------   
            GPIB_AWS_1000-00-AA   "aws-2chan-100"         
            GPIB_AWS_2000-00-AA   "aws-8chan-100"
 ***********************************************************************
 */            

        for (index = 0; index < op_gpib_num_query_entries; index++)
            {
            if (0 == (strcmp (op_gpib_query_table[index].hdw_id_string, "HP3458A")))
                {
                op_gpib_query_table[index].timeout               = DEFAULT_TO;
                op_gpib_query_table[index].dev_clear             = DEFAULT_CLR;
                op_gpib_query_table[index].dev_clear_follow_char = '\0';                      // ?? Member not covered by spec
                op_gpib_query_table[index].talk_delay            = 0;                         // ?? Member not covered by spec
                op_gpib_query_table[index].talk_handshake        = SEND_END;
                strcpy (op_gpib_query_table[index].id_cmd_string, "ID?;");

                op_gpib_compare_table[index].pfx                 = 874;                       // ?? Member not covered by spec
                op_gpib_compare_table[index].var_rev_snum        = default_ee;                // ?? Member not covered by spec
                strcpy (op_gpib_compare_table[index].response_substring, "HP3458A"); 
                }

            else if (0 == (strcmp (op_gpib_query_table[index].hdw_id_string, "GPIB_HP3457A")))
                {
                op_gpib_query_table[index].timeout               = DEFAULT_TO;
                op_gpib_query_table[index].dev_clear             = DEFAULT_CLR;
                op_gpib_query_table[index].dev_clear_follow_char = '\0';                   
                op_gpib_query_table[index].talk_delay            = 0;
                op_gpib_query_table[index].talk_handshake        = SEND_END;
                strcpy (op_gpib_query_table[index].id_cmd_string, "ID?;");
     
                op_gpib_compare_table[index].pfx                 = 874;     
                op_gpib_compare_table[index].var_rev_snum        = default_ee;              
                strcpy (op_gpib_compare_table[index].response_substring, "HP3457A"); 
                }

            else if (0 == (strcmp (op_gpib_query_table[index].hdw_id_string, "GPIB_RE122")))
                {
                op_gpib_query_table[index].timeout               = DEFAULT_TO;
                op_gpib_query_table[index].dev_clear             = 5;
                op_gpib_query_table[index].dev_clear_follow_char = '\0';
                op_gpib_query_table[index].talk_delay            = 0;
                op_gpib_query_table[index].talk_handshake        = SEND_END;
                strcpy (op_gpib_query_table[index].id_cmd_string, "ID?");

                op_gpib_compare_table[index].pfx                 = 874;
                op_gpib_compare_table[index].var_rev_snum        = default_ee;              
                strcpy (op_gpib_compare_table[index].response_substring, "RE"); 
                }

            else if (0 == (strcmp (op_gpib_query_table[index].hdw_id_string, "GPIB_RF_GEN_SMHU")))
                {
                op_gpib_query_table[index].timeout               = DEFAULT_TO;
                op_gpib_query_table[index].dev_clear             = 15;
                op_gpib_query_table[index].dev_clear_follow_char = '\0';
                op_gpib_query_table[index].talk_delay            = 0;
                op_gpib_query_table[index].talk_handshake        = SEND_END;
                strcpy (op_gpib_query_table[index].id_cmd_string, "*IDN?\n");
     
                op_gpib_compare_table[index].pfx                 = 875;
                op_gpib_compare_table[index].var_rev_snum        = default_ee;              
                strcpy (op_gpib_compare_table[index].response_substring, "SMHU"); 
                }

            else if (0 == (strcmp (op_gpib_query_table[index].hdw_id_string, "GPIB_QUAD_POWER_SUP")))
                {
                op_gpib_query_table[index].timeout               = DEFAULT_TO;
                op_gpib_query_table[index].dev_clear             = DEFAULT_CLR;
                op_gpib_query_table[index].dev_clear_follow_char = '\0';
                op_gpib_query_table[index].talk_delay            = 5;
                op_gpib_query_table[index].talk_handshake        = SEND_END;
                strcpy (op_gpib_query_table[index].id_cmd_string, "ID?");
     
                op_gpib_compare_table[index].pfx                 = 876;
                op_gpib_compare_table[index].var_rev_snum        = default_ee;              
                strcpy (op_gpib_compare_table[index].response_substring, "HP6624A"); 
                }

            else if (0 == (strcmp (op_gpib_query_table[index].hdw_id_string, "GPIB_URV_5")))
                {
                op_gpib_query_table[index].timeout               = DEFAULT_TO;
                op_gpib_query_table[index].dev_clear             = 2000;
                op_gpib_query_table[index].dev_clear_follow_char = '\0';
                op_gpib_query_table[index].talk_delay            = 9;
                op_gpib_query_table[index].talk_handshake        = SEND_END;
                strcpy (op_gpib_query_table[index].id_cmd_string, "IDN?;");
     
                op_gpib_compare_table[index].pfx                 = 874;
                op_gpib_compare_table[index].var_rev_snum        = default_ee;              
                strcpy (op_gpib_compare_table[index].response_substring, "URV5"); 
                }

            else if (0 == (strcmp (op_gpib_query_table[index].hdw_id_string, "GPIB_RF_GEN_SME03")))
                {
                op_gpib_query_table[index].timeout               = DEFAULT_TO;
                op_gpib_query_table[index].dev_clear             = 15;
                op_gpib_query_table[index].dev_clear_follow_char = '\0';
                op_gpib_query_table[index].talk_delay            = 0;
                op_gpib_query_table[index].talk_handshake        = SEND_END;
                strcpy (op_gpib_query_table[index].id_cmd_string, "*IDN?\n");
     
                op_gpib_compare_table[index].pfx                 = 875;
                op_gpib_compare_table[index].var_rev_snum        = default_ee;              
                strcpy (op_gpib_compare_table[index].response_substring, "SMIQ"); 
                }

            else if (0 == (strcmp (op_gpib_query_table[index].hdw_id_string, "GPIB_LOC_OSC_ANRITSU")))
                {
                op_gpib_query_table[index].timeout               = DEFAULT_TO;
                op_gpib_query_table[index].dev_clear             = 15;
                op_gpib_query_table[index].dev_clear_follow_char = '\0';
                op_gpib_query_table[index].talk_delay            = 0;
                op_gpib_query_table[index].talk_handshake        = SEND_END;
                strcpy (op_gpib_query_table[index].id_cmd_string, "FR 1234567890 HZ\r\n|FROA\r\n");
     
                op_gpib_compare_table[index].pfx                 = 875;
                op_gpib_compare_table[index].var_rev_snum        = default_ee;              
                strcpy (op_gpib_compare_table[index].response_substring, "1234567890"); 
                }

            else if (0 == (strcmp (op_gpib_query_table[index].hdw_id_string, "GPIB_AWS_800")))
                {
                op_gpib_query_table[index].timeout               = 1000;
                op_gpib_query_table[index].dev_clear             = 5000;
                op_gpib_query_table[index].dev_clear_follow_char = 'E';
                op_gpib_query_table[index].talk_delay            = 0;
                op_gpib_query_table[index].talk_handshake        = SEND_END;
                strcpy (op_gpib_query_table[index].id_cmd_string, "CONFIG");
     
                op_gpib_compare_table[index].pfx                 = 874;
                op_gpib_compare_table[index].var_rev_snum        = default_ee;              
                strcpy (op_gpib_compare_table[index].response_substring, "Rev 1.05"); 
                }

            else if (0 == (strcmp (op_gpib_query_table[index].hdw_id_string, "GPIB_AWS_1000")))
                {
                op_gpib_query_table[index].timeout               = 1000;
                op_gpib_query_table[index].dev_clear             = 5000;
                op_gpib_query_table[index].dev_clear_follow_char = 'E';
                op_gpib_query_table[index].talk_delay            = 0;
                op_gpib_query_table[index].talk_handshake        = SEND_END;
                strcpy (op_gpib_query_table[index].id_cmd_string, "CONFIG");
     
                op_gpib_compare_table[index].pfx                 = 874;
                op_gpib_compare_table[index].var_rev_snum        = func_ptr_aws_1000_ee;              
                strcpy (op_gpib_compare_table[index].response_substring, "Rev 1.06"); 
                }

            else if (0 == (strcmp (op_gpib_query_table[index].hdw_id_string, "GPIB_KEITHLEY_237")))
                {
                op_gpib_query_table[index].timeout               = DEFAULT_TO;
                op_gpib_query_table[index].dev_clear             = DEFAULT_CLR;
                op_gpib_query_table[index].dev_clear_follow_char = '\0';
                op_gpib_query_table[index].talk_delay            = 0;
                op_gpib_query_table[index].talk_handshake        = SEND_NO_END;
                strcpy (op_gpib_query_table[index].id_cmd_string, "U0X");
     
                op_gpib_compare_table[index].pfx                 = 876;
                op_gpib_compare_table[index].var_rev_snum        = default_ee;              
                strcpy (op_gpib_compare_table[index].response_substring, "NRDBV"); 
                }

            else if (0 == (strcmp (op_gpib_query_table[index].hdw_id_string, "GPIB_RF_GEN_SMIQ")))
                {
                op_gpib_query_table[index].timeout               = DEFAULT_TO;
                op_gpib_query_table[index].dev_clear             = 15;
                op_gpib_query_table[index].dev_clear_follow_char = '\0';
                op_gpib_query_table[index].talk_delay            = 0;
                op_gpib_query_table[index].talk_handshake        = SEND_END;
                strcpy (op_gpib_query_table[index].id_cmd_string, "*IDN?\n");
     
                op_gpib_compare_table[index].pfx                 = 875;
                op_gpib_compare_table[index].var_rev_snum        = default_ee;              
                strcpy (op_gpib_compare_table[index].response_substring, "SMIQ"); 
                }
                
            else if (0 == (strcmp (op_gpib_query_table[index].hdw_id_string, "DTS2070")))
                {
                op_gpib_query_table[index].timeout               = DEFAULT_TO;
                op_gpib_query_table[index].dev_clear             = 6000;
                op_gpib_query_table[index].dev_clear_follow_char = '\0';
                op_gpib_query_table[index].talk_delay            = 0;
                op_gpib_query_table[index].talk_handshake        = SEND_END;
                strcpy (op_gpib_query_table[index].id_cmd_string, ":SYST:NOGO|*IDN?");
     
                op_gpib_compare_table[index].pfx                 = 874;
                op_gpib_compare_table[index].var_rev_snum        = default_ee;              
                strcpy (op_gpib_compare_table[index].response_substring, "WAVE,DTS-2070"); 
                }
                
            else if (0 == (strcmp (op_gpib_query_table[index].hdw_id_string, "DTS2075")))
                {
                op_gpib_query_table[index].timeout               = DEFAULT_TO;
                op_gpib_query_table[index].dev_clear             = 6000;
                op_gpib_query_table[index].dev_clear_follow_char = '\0';
                op_gpib_query_table[index].talk_delay            = 0;
                op_gpib_query_table[index].talk_handshake        = SEND_END;
                strcpy (op_gpib_query_table[index].id_cmd_string, ":SYST:NOGO|*IDN?");
     
                op_gpib_compare_table[index].pfx                 = 874;
                op_gpib_compare_table[index].var_rev_snum        = default_ee;              
                strcpy (op_gpib_compare_table[index].response_substring, "WAVECREST,DTS-2075"); 
                }
                
            else if (0 == (strcmp (op_gpib_query_table[index].hdw_id_string, "DTS2077")))
                {
                op_gpib_query_table[index].timeout               = DEFAULT_TO;
                op_gpib_query_table[index].dev_clear             = 6000;
                op_gpib_query_table[index].dev_clear_follow_char = '\0';
                op_gpib_query_table[index].talk_delay            = 0;
                op_gpib_query_table[index].talk_handshake        = SEND_END;
                strcpy (op_gpib_query_table[index].id_cmd_string, ":SYST:NOGO|*IDN?");
     
                op_gpib_compare_table[index].pfx                 = 874;
                op_gpib_compare_table[index].var_rev_snum        = default_ee;              
                strcpy (op_gpib_compare_table[index].response_substring, "WAVECREST,DTS-2077"); 
                }
                
            else if (0 == (strcmp (op_gpib_query_table[index].hdw_id_string, "GPIB_AWS_2000")))
                {
                op_gpib_query_table[index].timeout               = DEFAULT_TO;
                op_gpib_query_table[index].dev_clear             = 7000;
                op_gpib_query_table[index].dev_clear_follow_char = '\0';
                op_gpib_query_table[index].talk_delay            = 0;
                op_gpib_query_table[index].talk_handshake        = SEND_END;
                strcpy (op_gpib_query_table[index].id_cmd_string, "*IDN?");
     
                op_gpib_compare_table[index].pfx                 = 874;
                op_gpib_compare_table[index].var_rev_snum        = func_ptr_aws_2000_ee;              
                strcpy (op_gpib_compare_table[index].response_substring, "Analogic, Model 250, 2, 2.0T"); 
                }
                
            else if (0 == (strcmp (op_gpib_query_table[index].hdw_id_string, "ACMUX")))
                {
                op_gpib_query_table[index].timeout               = DEFAULT_TO;
                op_gpib_query_table[index].dev_clear             = 1000;
                op_gpib_query_table[index].dev_clear_follow_char = '\0';
                op_gpib_query_table[index].talk_delay            = 0;
                op_gpib_query_table[index].talk_handshake        = SEND_END;
                strcpy (op_gpib_query_table[index].id_cmd_string, "*IDN?\n");
     
                op_gpib_compare_table[index].pfx                 = 865;
                op_gpib_compare_table[index].var_rev_snum        = default_ee;              
                strcpy (op_gpib_compare_table[index].response_substring, "ACMUX"); 
                }
            }

        op_gpib_crate_type_present = TRUE;
        return(TRUE);
        }
    else
        {
        if (debug_extm_inventory) 
            {
            pr(P_LTX_ALL, "Open Platform gpib type == FALSE\n");
            }

        op_gpib_crate_type_present = FALSE;
        return(FALSE);
        }

    }


/*-h- static BOOL get_portable_gpib_table( GPIB_INVENTORY_TABLE *portable_gpib_inv_table )
 *
 * This routine gets the respective info for the portable  gpib.
 * The local tables for the portable gpib are set up in this 
 * routine and plugged into a larger structure.  This 
 * structure is then passed into a generic routine which
 * will do either gpib.
 */
static BOOL get_portable_gpib_table( GPIB_INVENTORY_TABLE *portable_gpib_inv_table )
    {

    TRACE trace("get_portable_gpib_table");

    portable_gpib_inv_table->num_query_entries    = portable_query_entries;
    portable_gpib_inv_table->query_table          = portable_gpib_query_table;
    portable_gpib_inv_table->num_compare_entries  = portable_compare_entries;
    portable_gpib_inv_table->compare_table        = portable_gpib_compare_table;
    portable_gpib_inv_table->device_type          = TM_USER_GPIB;
    portable_gpib_inv_table->ren_opcode           = GP_REN ;   
    portable_gpib_inv_table->init_opcode          = GP_INIT ;   
    portable_gpib_inv_table->talk_opcode          = GP_TALK ;   
    portable_gpib_inv_table->listen_opcode        = GP_LISTEN ; 
    portable_gpib_inv_table->timeout_opcode       = GP_TIMEOUT ;
    portable_gpib_inv_table->glbl_clear_opcode    = GP_DCL ;
    portable_gpib_inv_table->dev_clear_opcode     = GP_SDCL ;
    portable_gpib_inv_table->max_glbl_clear_index = 0;

    return TRUE;
    
    }
  

/*-h- static VOID init_gpib_mutable_fields ( GPIB_INVENTORY_TABLE *gpib_inv_tab )
 *
 *  head_input  - The head that the driver is on.
 *  gpib_inv_tab - The gpib table to feed to the tc
 *
 *  This routine indexes through the gpib query table and initializes the
 *  fields that can not be statically initialized due to the persistent
 *  nature of the static tables ( BOOLS retain their state - very bad ).
 *  It also initializes the head set type in the gpib_inv_tab.
 */ 
static VOID init_gpib_mutable_fields ( GPIB_INVENTORY_TABLE *gpib_inv_tab)
    {
    WORD  index = 0;
    WORD  num_entries = 0;
    GPIB_QUERY_ENTRY *local_query_tab = NULL;
    GPIB_QUERY_ENTRY *query_entry = NULL;
    BOOL *slot_answered = NULL;
    COUNT slot = 0;
    WORD  tm_required = 0;
    WORD  gpib_required = 0;
    HEAD_ID_TYPE *head_set = NULL;
    WORD n = 0;

    TRACE trace("init_gpib_mutable_fields");

    slot_answered = gpib_inv_tab->slot_answered;
    local_query_tab = gpib_inv_tab->query_table;
    num_entries = gpib_inv_tab->num_query_entries;
    
    /* Initialize for each entry in the query table.  For the drivers,
     * if the driver is present on the head, and the head required has
     * the ph_control driver, then the tm_present flag is true 
     */
    for ( index = 0; index < num_entries; index++ )
        {
        query_entry = &( local_query_tab [ index ] );
        slot        = query_entry->slot;
        tm_required = query_entry->tm_reqd;
        query_entry->tm_present = driver_is_present[tm_required];
        query_entry->response_string[0] = '\0';
        query_entry->device_cleared = FALSE;
        query_entry->device_queried = FALSE;
        slot_answered [ slot ] = FALSE;
        }

    /* Initialize the head_set variable in the gpib_inv_tab */
    head_set = &(gpib_inv_tab->head_set);
    gpib_required = gpib_inv_tab->device_type;

    if ( driver_is_present[gpib_required] )
        *head_set = 1; //head 1
    else
        *head_set = 0; //no head
    
    return;
    }
    

/*-h- static VOID set_all_devices_to_cleared ( GPIB_INVENTORY_TABLE *gpib_inv_tab )
 *
 *  gpib_inv_tab - The gpib table to feed to the tc
 *
 *                      ** SIMULATOR ONLY **
 *  This routine indexes through the gpib query table and sets all the 
 *  device_cleared flags to true.  
 */
static VOID set_all_devices_to_cleared ( GPIB_INVENTORY_TABLE *gpib_inv_tab )
    {
    WORD  index = 0;
    WORD  num_entries = 0;
    GPIB_QUERY_ENTRY *local_query_tab = NULL;
    GPIB_QUERY_ENTRY *query_entry     = NULL;

    TRACE trace("set_all_devices_to_cleared");

    local_query_tab = gpib_inv_tab->query_table;
    num_entries = gpib_inv_tab->num_query_entries;

    for ( index = 0; index < num_entries; index++ )
        {
        query_entry = &( local_query_tab [ index ] );
        query_entry->device_cleared = TRUE;
        }    

    return;
    }


/*-h- static VOID get_max_dev_clear ( GPIB_INVENTORY_TABLE *gpib_inv_tab )
 *
 *  gpib_inv_tab - The gpib table to feed to the tc
 *
 *                              ** TESTER ONLY **
 *  This routine indexes through the gpib query table to find the maximum wait
 *  duration before all the devices on the bus have cleared.  It stores in the
 *  gpib_inv_tab table the query table index of the device with the maximum clear
 *  time.  If the required driver for the device is absent, then the device is not
 *  considered.
 */
static VOID get_max_dev_clear ( GPIB_INVENTORY_TABLE *gpib_inv_tab )
    {
    WORD  index = 0;
    WORD  max_index = 0;
    LWORD max_time = 0;
    WORD  num_entries = 0;
    GPIB_QUERY_ENTRY *local_query_tab = NULL;
    GPIB_QUERY_ENTRY *query_entry     = NULL;

    TRACE trace("get_max_dev_clear");

    local_query_tab = gpib_inv_tab->query_table;
    num_entries = gpib_inv_tab->num_query_entries;

    for ( index = 0; index < num_entries; index++ )
        {
        query_entry = &( local_query_tab [ index ] );

        /* If the driver required is present, and the device clear is higher than
         * the existing max, make it the new max
         */
        if ( ( query_entry->tm_present ) &&
             ( query_entry->dev_clear >  max_time  ) )
            {
            max_index = index;
            max_time  = (local_query_tab [max_index]).dev_clear;
            }
        }

    gpib_inv_tab->max_glbl_clear_index = max_index;

    return;
    }


/*-h- static BOOL initialize_gpib ( GPIB_INVENTORY_TABLE *gpib_inv_tab )
 *
 *  gpib_inv_tab - The gpib table to feed to the tc
 *
 *                              ** TESTER ONLY **
 *  This routine sends the initialization opcode to the specified gpib bus
 */
static BOOL initialize_gpib ( GPIB_INVENTORY_TABLE *gpib_inv_tab )
    {
    LWORD         status = STS_OK;
    WORD          tmid = 0;
    WORD          pkt = 1;
    WORD          apk[10];
    BOOL          all_ok = TRUE;

    TRACE trace("initialize_gpib");

    tmid              = gpib_inv_tab->device_type;
    
    apk[pkt++]        = gpib_inv_tab->init_opcode;
    apk[pkt++]        = TM_EOAP;
    apk[0]            = pkt;

    if(need_swap(tmid))
        {
        /* all data have the same type */
        for (WORD ii=0; ii<pkt; ii++)
            apk[ii] = SWAPS(apk[ii]);
        }
    all_ok = proc_tm_apk ( tmid, apk, &status );
    return (all_ok);
    }


/*-h- static BOOL remote_enable_on ( GPIB_INVENTORY_TABLE *gpib_inv_tab )
 *
 *  gpib_inv_tab - The gpib table to feed to the tc
 *
 *                              ** TESTER ONLY **
 *  This routine sends the remote_enable_on opcode to the specified gpib bus
 */
static BOOL remote_enable_on ( GPIB_INVENTORY_TABLE *gpib_inv_tab )
    {
    LWORD         status = STS_OK;
    WORD          tmid = 0;
    WORD          pkt = 1;
    WORD          apk[10];
    BOOL          all_ok = TRUE;

    TRACE trace("remote_enable_on");

    tmid              = gpib_inv_tab->device_type;
    
    apk[pkt++]        = gpib_inv_tab->ren_opcode;
    apk[pkt++]        = TM_EOAP;
    apk[0]            = pkt;

    if(need_swap(tmid))
        {
        /* all data have the same type */
        for (WORD ii=0; ii<pkt; ii++)
            apk[ii] = SWAPS(apk[ii]);
        }
    all_ok = proc_tm_apk ( tmid, apk, &status );
    return (all_ok);
    }

    
/*-h- static BOOL send_all_dev_clear ( GPIB_INVENTORY_TABLE *gpib_inv_tab )
 *
 *  gpib_inv_tab - The gpib table to feed to the tc
 *
 *                              ** TESTER ONLY **
 *  This routine sends the global device clear opcode to the 
 *  specified gpib bus.  In addition, the AWS requires a 
 *  follow-on character to kill the full memory test.
 */
static BOOL send_all_dev_clear ( GPIB_INVENTORY_TABLE *gpib_inv_tab )
    {
    LWORD         status = STS_OK;
    WORD          tmid = 0;
    WORD          apk[10];
    WORD          pkt = 1;
    COUNT slot = 0;
    WORD  handshake = 0;
    WORD  index = 0;
    WORD  num_entries = 0;
    WORD  opcode = 0;
    FLOAT timeout = 0;
    GPIB_QUERY_ENTRY *local_query_tab = NULL;
    GPIB_QUERY_ENTRY *query_entry = NULL;
    TEXT  follow_string[2] = { '\0', '\0'  };
    BOOL          all_ok = TRUE;
    BOOL is_follow_char = FALSE;
    BOOL tm_present = FALSE;

    TRACE trace("send_all_dev_clear");

    /* First send the global device clear */
    tmid              = gpib_inv_tab->device_type;
    opcode            = gpib_inv_tab->glbl_clear_opcode;
    
    apk[pkt++] = opcode;
    apk[pkt++] = TM_EOAP;
    apk[0]     = pkt;

    if(need_swap(tmid))
        {
        /* all data have the same type */
        for (WORD ii=0; ii<pkt; ii++)
            apk[ii] = SWAPS(apk[ii]);
        }
    all_ok = proc_tm_apk ( tmid, apk, &status );
    
    /* Now send any follow characters.  If there are no follow
     * characters, skip the delay.  Otherwise, wait CLEAR_DELAY seconds
     * before doing so for the devices to be ready to receive them. Also
     * delay the same amount of seconds after the character is sent.
     */
    local_query_tab = gpib_inv_tab->query_table;
    num_entries = gpib_inv_tab->num_query_entries;

    /* This loop determines if there should be a delay
     * after the global device clear.
     */
    for ( index = 0; index < num_entries; index++ )
        {
        query_entry = &( local_query_tab [ index ] );
        follow_string[0] = query_entry->dev_clear_follow_char;
        tm_present = query_entry->tm_present;
        if ( ( follow_string[0] != '\0' ) && tm_present )
            {
            is_follow_char = TRUE;
            break;
            }
        }        

    /* Wait after the device clear for any device to be
     * ready to receive a character.
     */
    if ( is_follow_char )     sleep ( CLEAR_DELAY );

    /* For each device, if there is a character that has to
     * be sent after the device clear, send it to that device.
     */
    for ( index = 0; index < num_entries; index++ )
        {
        query_entry = &( local_query_tab [ index ] );
        follow_string[0] = query_entry->dev_clear_follow_char;
        tm_present = query_entry->tm_present;
        if ( ( follow_string[0] != '\0' ) && tm_present )
            {
            opcode  = gpib_inv_tab->timeout_opcode;
            timeout = ( (FLOAT)query_entry->timeout )/MILLISECONDS_PER_SECOND ;
            set_gpib_timeout_to_float ( tmid, opcode, timeout );

            slot        = query_entry->slot;
            handshake   = query_entry->talk_handshake;
            opcode = gpib_inv_tab->talk_opcode;
            talk_to_gpib_adr_with_string ( tmid, (WORD) slot, opcode,
                                  handshake , follow_string );
            }
        }

    /* Wait after the follow chars are all sent for any device to be
     * ready to receive a command 
     */
    if ( is_follow_char )     sleep ( CLEAR_DELAY );

    return (all_ok);
    }
    

/*-h- static BOOL all_slots_queried ( GPIB_INVENTORY_TABLE *gpib_inv_tab )
 *
 *  gpib_inv_tab - The gpib table to feed to the tc
 * 
 *  This routine checks if all the entries possible have been queried or if
 *  the slot has been answered.  It returns TRUE if they have, and FALSE if 
 *  they haven't.
 */
static BOOL all_slots_queried ( GPIB_INVENTORY_TABLE *gpib_inv_tab )
    {
    GPIB_QUERY_ENTRY *local_query_tab = NULL;
    GPIB_QUERY_ENTRY *query_entry     = NULL;
    WORD             index = 0;
    WORD             num_entries = 0;
    COUNT            query_slot = 0;
    BOOL             all_slots_queried = TRUE;

    local_query_tab = gpib_inv_tab->query_table;
    num_entries = gpib_inv_tab->num_query_entries;

    for ( index = 0; index < num_entries; index++ )
        {
        query_entry = &( local_query_tab [ index ] );
        query_slot  = query_entry->slot;
        
        if ( ( ! query_entry->device_queried              ) &&
             ( ! gpib_inv_tab->slot_answered [query_slot] ) &&
             ( query_entry->tm_present                    )  )
            {
            all_slots_queried = FALSE;
            break;
            }
        }

    return ( all_slots_queried );
    }


/*-h- static VOID find_devices_that_have_cleared ( GPIB_INVENTORY_TABLE *gpib_inv_tab,
 *                                                  time_t begin_time )
 *
 *  gpib_inv_tab - The gpib table to feed to the tc
 *  begin_time   - The time that we started the device clear
 * 
 *  This routine sets booleans in the query table to indicate which 
 *  devices have cleared according to their clear times.
 */
static VOID find_devices_that_have_cleared ( GPIB_INVENTORY_TABLE *gpib_inv_tab,
                                              time_t begin_time )
    {
    GPIB_QUERY_ENTRY *local_query_tab = NULL;
    GPIB_QUERY_ENTRY *query_entry     = NULL;
    WORD             index = 0; 
    WORD             num_entries = 0;
    time_t timer = 0;
    time_t milliseconds_elapsed = 0;

    time ( &timer );
    milliseconds_elapsed = MILLISECONDS_PER_SECOND * (timer - begin_time);

    local_query_tab = gpib_inv_tab->query_table;
    num_entries = gpib_inv_tab->num_query_entries;

    for ( index = 0; index < num_entries; index++ )

        {
        query_entry = &( local_query_tab [ index ] );

        if ( milliseconds_elapsed >= query_entry->dev_clear )
            {
            query_entry->device_cleared = TRUE;
            }
        }
    }


/*-h- static VOID make_queries_to_gpib ( GPIB_INVENTORY_TABLE *gpib_inv_tab )
 *
 *  gpib_inv_tab - The gpib table to feed to the tc
 * 
 *  This routine submits queries for gpib information to the
 *  TC.  The device clear time is tracked, and as devices clear, 
 *  they are queried.  This allows the dead-time for device clears 
 *  and timeouts to be minimized.
 */
static VOID make_queries_to_gpib ( GPIB_INVENTORY_TABLE *gpib_inv_tab )
    {
    GPIB_QUERY_ENTRY *local_query_tab = NULL;
    GPIB_QUERY_ENTRY *query_entry     = NULL;
    WORD             num_entries = 0;
    COUNT            query_slot = 0;
    WORD             index = 0;
    BOOL             *slot_answered = NULL;
    BOOL             ret_status = TRUE;
    GPIB_COMPARE_ENTRY *comp_entry = NULL;
        
    slot_answered = gpib_inv_tab->slot_answered;

    local_query_tab = gpib_inv_tab->query_table;
    num_entries = gpib_inv_tab->num_query_entries;

    /* This loop queries the specified gpib and stores the responses.  The
     * logic is set up so that only one non-NULL response match is allowed per slot,
     * even though there may be more than one of the same slot. 
     */
    for ( index = 0; index < num_entries; index++ )
        {
        query_entry = &( local_query_tab [ index ] );
        query_slot  = query_entry->slot;

        /* If the device has cleared, if the slot has not yet been answered, if
         * the driver required is present, and if the device hasn't been queried
         * yet, then make the query. 
         */
        
        if ( ( query_entry->device_cleared == TRUE  ) &&
             ( slot_answered[query_slot]   == FALSE ) && 
             ( query_entry->tm_present     == TRUE  ) &&
             ( query_entry->device_queried == FALSE ) )
            {

            query_entry->device_queried = TRUE;

            if(query_entry->head_set == 1)
                {
 
                /* Print the query to the gpib device */
                pr ( P_BTUP, "    ...Queried %s addr %d for %s\n",
                      tmid_to_tmname ( gpib_inv_tab->device_type ),
                      query_slot,
                      query_entry->hdw_id_string
                     );

                /* If using the simulator or skipping the real gpib inventory */
                if (virtual_gpib_read || using_sim)
                    {
                    ret_status = 
                        send_id_string_to_sim_gpib ( gpib_inv_tab, query_entry );
                    }
                else  /* If on a real tester and doing a real inventory */
                    {
                    ret_status = 
                        send_id_string_to_tc_gpib ( gpib_inv_tab, query_entry );
                    }


                /* if a string came back and if it is one of the acceptable strings ... */
                if ( ret_status )
                    {
                    comp_entry = get_compare_entry_match ( gpib_inv_tab, query_entry );
                    if  ( NULL != comp_entry )
                        {
                        slot_answered [query_slot] = TRUE;
                        ret_status = FALSE; //reset for next loop
                        }
                    }

                /* Print the result of the query */
                if ( slot_answered [query_slot] && ( NULL != comp_entry ) )
                    pr  ( P_BTUP, "       %s\n", comp_entry->found_string );
                else
                    pr  ( P_BTUP, "       %s\n", "Device is absent" );
                }

            }
        }

    return;
    }


/*-h- static GPIB_COMPARE_ENTRY *get_compare_entry_match ( GPIB_INVENTORY_TABLE *gpib_inv_tab,
 *                                                          GPIB_QUERY_ENTRY *query_entry )
 *
 *  query_entry  - The entry in the query table to test
 *  gpib_inv_tab - The gpib table to feed to the tc
 * 
 *  This routine takes a query table entry that has been responded
 *  to by the device, and returns the corresponding compare table entry
 *  FOR THAT SLOT which matches the response string.  If there is 
 *  no match, NULL is returned.
 */
static GPIB_COMPARE_ENTRY *get_compare_entry_match ( GPIB_INVENTORY_TABLE *gpib_inv_tab,
                                                      GPIB_QUERY_ENTRY *query_entry )
    {
    GPIB_COMPARE_ENTRY  *local_comp_tab = NULL;
    GPIB_COMPARE_ENTRY  *comp_entry     = NULL;
    WORD                comp_index = 0;
    WORD                num_comp_entries = 0;

    local_comp_tab   = gpib_inv_tab->compare_table;
    num_comp_entries = gpib_inv_tab->num_compare_entries;

    for ( comp_index = 0; comp_index < num_comp_entries; comp_index++ )
        {
        comp_entry = &( local_comp_tab [comp_index] );
        
        if ( ( comp_entry->slot == query_entry->slot     ) &&
             ( strstr ( query_entry->response_string,
                        comp_entry->response_substring ) ) )
            {
            /* We have a match! */
            return ( comp_entry );
            }
        }
    return ( NULL );
    }


/*-h- static VOID add_gpib_boards ( COUNT crate, 
 *                                   GPIB_INVENTORY_TABLE *gpib_inv_tab )
 *
 *  crate        - The crate to add the boards to
 *  gpib_inv_tab - The gpib table to feed to the tc
 * 
 *  This routine compares the responses in the gpib query table to 
 *  the expected respones in the gpib compare table.  When there is 
 *  a match, that instrument is added to the board database.
 */
static VOID add_gpib_boards ( COUNT crate, 
                               GPIB_INVENTORY_TABLE *gpib_inv_tab )
    {
    GPIB_QUERY_ENTRY    *local_query_tab = NULL;
    GPIB_QUERY_ENTRY    *query_entry     = NULL;
    GPIB_COMPARE_ENTRY  *comp_entry      = NULL;
    TEXT                *query_response  = NULL;
    WORD                num_query_entries = 0;
    WORD                query_index = 0;
    BOOL                ret_status = FALSE;
#if 0
    SLOT_DATA           entry = NULL_INIT_SLOT_DATA;
#else
    SLOT_DATA           entry;

	memset( &entry, 0, sizeof( entry ) );
#endif

    TRACE trace("add_gpib_boards");

    BOOL *slot_answered = gpib_inv_tab->slot_answered; 
    local_query_tab = gpib_inv_tab->query_table;
    num_query_entries = gpib_inv_tab->num_query_entries;

    /* Okay, so we got all the responses in the query tab.  Now compare them 
     * with what we expect on a slot-by-slot basis.  For every entry that has
     * a non-null response, see if there is a match in the compare table.
     */
    for ( query_index = 0; query_index < num_query_entries; query_index++ )
        {
        query_entry = &( local_query_tab [ query_index ] );
        query_response = query_entry->response_string;

        if ( slot_answered[query_entry->slot] && query_response && *query_response )
            {
            /* Compare the query entry to each line in the compare table. 
             * If the slots match, and if the response contains the compare
             * table substring, we have a match and add it to the board table.
             */
             comp_entry = get_compare_entry_match ( gpib_inv_tab, query_entry );

             if ( NULL != comp_entry )
                {
                /* We have a match! */
                entry.slot          = comp_entry->slot;
#if 0
                entry.data = (BOARD_DATA *)calloc(1, sizeof(BOARD_DATA));
#endif
                entry.data.id = comp_entry->part;
                (*comp_entry->var_rev_snum) ( &(entry.data), query_response );
                entry.data.pn_pfx = comp_entry->pfx;
                /* entry.pn_pfx        = get_pn_pfx( entry.crate, entry.slot, entry.ee_array.id ); */
                entry.name_filter   = NULL;
                
                //set the pseudo config
                set_board_pseudo_config(&entry);

                //add this to the GPIB crate
                add_slot(crate, &entry);
                }
            }
        }
                                        
    return;
    }


/*-h- static BOOL send_id_string_to_sim_gpib ( GPIB_INVENTORY_TABLE *gpib_inv_tab,
 *                                              GPIB_QUERY_ENTRY *query_entry )
 *
 *  gpib_inv_tab    - The whole gpib table
 *  query_entry - The line we are looking at in the query_table
 *
 *       ******** SIMULATOR ONLY ***********
 *  This routine copies the compare table expected return strings 
 *  into the query table return string.  This way, all the hardware
 *  will always be 'found'.
 */
static BOOL send_id_string_to_sim_gpib ( GPIB_INVENTORY_TABLE *gpib_inv_tab,
                                          GPIB_QUERY_ENTRY *query_entry )
    {
    BOOL                ret_status = TRUE;
    COUNT               comp_index = 0;
    WORD                num_comp_entries = 0;
    GPIB_COMPARE_ENTRY  *compare_entry = NULL;

    TRACE trace("send_id_string_to_sim_gpib");

    num_comp_entries = gpib_inv_tab->num_compare_entries;

    for ( comp_index = 0; comp_index < num_comp_entries; comp_index++)
        {
        compare_entry = &(gpib_inv_tab->compare_table[comp_index]);
        if ( query_entry->slot == compare_entry->slot )
            {
            strcpy ( query_entry->response_string,
                     compare_entry->response_substring );
            break;
            }
        }

    return ret_status;
    }


/*-h- static BOOL send_id_string_to_tc_gpib  (  GPIB_INVENTORY_TABLE *gpib_inv_tab,
 *                                               GPIB_QUERY_ENTRY *query_entry )
 *
 *  gpib_inv_tab    - The whole gpib table
 *  query_entry     - The line we are looking at in the query_table
 *
 *         ************** REAL TESTER ONLY ************
 *  This routine walks along an id command string, chopping it up at
 *  every occurrence of the '|' character.  It sends each string segment
 *  as an instruction to the gpib.
 */
static BOOL send_id_string_to_tc_gpib  (  GPIB_INVENTORY_TABLE *gpib_inv_tab,
                                           GPIB_QUERY_ENTRY *query_entry )
    {
    TEXT str_buf  [MAX_GPIB_STRING] = "";
    TEXT *response = NULL;
    TEXT *str_pos_ptr = NULL;
    WORD adr = 0;
    WORD tmid = 0;
    WORD opcode = 0;
    FLOAT timeout = 0;
    BOOL  all_ok = TRUE;
    WORD  response_len = 0;
    WORD  handshake = 0;
    BOOL  ret_value = NO;
    LWORD talk_delay = 0;  
    char* l;

    TRACE trace("send_id_string_to_tc_gpib");

    tmid              = gpib_inv_tab->device_type;
    adr               = (WORD) query_entry->slot;
    opcode            = gpib_inv_tab->talk_opcode;
    handshake         = query_entry->talk_handshake;
    talk_delay        = query_entry->talk_delay;

    /* Expand the special chars \n\r */
    sprintf ( str_buf, query_entry->id_cmd_string );

    /* Parse out the string with the delimiter '|'.  Send
     * each string separately.
      */
    str_pos_ptr = strtok_r ( str_buf, "|", &l );
    while ( (str_pos_ptr != NULL) )
        {
        if ( debug_inventory )
            {
            pr (P_BTUP, "The string to send is %s\n", str_pos_ptr );
            }
        all_ok = talk_to_gpib_adr_with_string 
                     ( tmid, adr, opcode, handshake, str_pos_ptr );

        /*
         * This code fixes the CTMU problem with a checksum error
         * after a device clear. By repeating the :SYST:NOGO command
         * the box gets out of the errored state.
         */
        //if ( query_entry->hdw_id_string && strcmp( query_entry->hdw_id_string,
	//	"CTMU" ) == 0 )
        //    all_ok = talk_to_gpib_adr_with_string 
        //             ( tmid, adr, opcode, handshake, str_pos_ptr );
        
        str_pos_ptr = strtok_r ( NULL, "|", &l );  /* Next substring please */
        if( talk_delay > 0 )
            {
            ltx_wait( talk_delay );
            }
        }

    opcode = gpib_inv_tab->timeout_opcode;
    timeout = ( (FLOAT)query_entry->timeout )/MILLISECONDS_PER_SECOND;
    set_gpib_timeout_to_float ( tmid, opcode, timeout );

    response = query_entry->response_string;
    opcode = gpib_inv_tab->listen_opcode;
    response_len = 
        listen_to_gpib_adr_into_string ( tmid, adr, opcode, response );

    /* Typically, two garbage characters are returned if nothing is there */
    if ( response_len > 2 ) 
        {
        ret_value = TRUE;
        }
    else
        {
        ret_value =  FALSE;
        query_entry->response_string[0] = '\0';
        }

    return ( ret_value );  
    }


/*-h- static BOOL talk_to_gpib_adr_with_string ( WORD tmid, WORD adr, WORD opcode,
 *                                WORD handshake, TEXT *command )
 *
 * tmid     - the tmid number of the gpib
 * adr      - gpib address
 * opcode   - The opcode for the gpib
 * handshake- The end of identity handshake
 * command  - The string to send
 *
 * This command formats the action packet and sends it.  The string operations
 * ensure that the string is set to an even number of bytes and then copied
 * into the action packet. 
 */
static BOOL talk_to_gpib_adr_with_string ( WORD tmid, WORD adr, WORD opcode,
                            WORD handshake, TEXT *command )
    {
    LWORD         status = STS_OK;
    WORD          apk[ MAX_GPIB_STRING ]; /* This should be more than enough */
    WORD          pkt = 0;
    WORD          str_pos_len = 0;
    WORD          str_num_wds = 0;
    WORD          numchar_shift = 0;
    BOOL          all_ok = TRUE;


    str_pos_len = strlen ( command );
    
    /* maxlen and len of string */
    numchar_shift = ( str_pos_len << (BITS(WORD)/2) ) + str_pos_len;

    /* Find out how many words this is.  This ensures an even # of bytes    */
    str_num_wds = (str_pos_len + 1) / sizeof( WORD ) ;  
     
    pkt = 1;
    apk[pkt++]   = opcode;
    apk[pkt++]   = adr;
    apk[pkt++]   = GP_EOL;
    apk[pkt++]   = GP_IMMED;   /* Immed flag - specifies the string is contained 
			       *              within the action packet
			       */

    apk[pkt++]   = numchar_shift;  /* this is the maxlen and length of the string */

    /* encode the string as a bunch of WORDS */
    for ( WORD n = 0; n < str_num_wds ; n++ )
	{
	apk[pkt++] =( (WORD *)(command) )[n];
	}        

    apk[pkt++]   = handshake;
    apk[pkt++]   = TM_EOAP;
    apk[0]       = pkt;
    
    all_ok = proc_tm_apk ( tmid, apk, &status );
    
    return (all_ok);
    }


/*-h- static BOOL set_gpib_timeout_to_float ( WORD tmid, WORD opcode,FLOAT timeout )
 *
 * tmid     - the tmid number of the gpib
 * adr      - gpib address
 * opcode   - The opcode for the gpib
 * response   - The string address to read into 
 *
 * This command formats the listen action packet and sends it.  Then, it
 * tells the tc to get the response from the gpib and send it back up to here.
 */
static BOOL set_gpib_timeout_to_float ( WORD tmid, WORD opcode,FLOAT timeout )
    {
    LWORD         status = STS_OK;
    WORD          apk[ MAX_GPIB_STRING ]; /* This should be more than enough */
    WORD          pkt = 0;
    BOOL          all_ok = TRUE;    

    /* Tell the gpib to listen to the address */
    pkt = 1;
    apk[pkt++]   = opcode;

    /* encode the FLOAT as a few WORDS */
    FLOAT tt = timeout;
    memcpy(&apk[pkt], &tt, sizeof(timeout));
    pkt += sizeof(FLOAT)/sizeof(WORD);
        
    apk[pkt++]   = TM_EOAP;
    apk[0] = pkt;
        
    all_ok = proc_tm_apk ( tmid, apk, &status );

    return (all_ok);
    }


/*-h- static WORD listen_to_gpib_adr_into_string ( WORD tmid, WORD adr, WORD opcode,
 *                                              TEXT *response )
 *
 * tmid     - the tmid number of the gpib
 * adr      - gpib address
 * opcode   - The opcode for the gpib
 * response   - The string address to read into 
 *
 * This command formats the listen action packet and sends it.  Then, it
 * tells the tc to get the response from the gpib and send it back up to here.
 * Returned is the string length of the response.
 */
static WORD listen_to_gpib_adr_into_string ( WORD tmid, WORD adr, WORD opcode, TEXT *response )
    {
    LWORD         status = STS_OK;
    WORD          apk[ MAX_GPIB_STRING ]; /* This should be more than enough */
    WORD          pkt = 0;
    BOOL          all_ok = TRUE;
    LWORD         size = 0;
    WORD          swap_flag = 0;
    
    /* Tell the gpib to listen to the address */
    pkt = 1;
    apk[pkt++]   = opcode;
    apk[pkt++]   = adr;
    apk[pkt++]   = EOI_FLAG;              
    apk[pkt++]   = TM_EOAP;
    apk[0]       = pkt;

    if(need_swap(tmid))
        {
        /* all data have the same type */
        for (WORD ii=0; ii<pkt; ii++)
            apk[ii] = SWAPS(apk[ii]);
        }
    all_ok = proc_tm_apk ( tmid, apk, &status );

    /* Tell the TC to read from the gpib, and get the response string */
    if (all_ok && status == STS_OK)
        {
        if (need_swap2(tmid))
            swap_flag = VD_SWAP_16;
        else
            swap_flag = 0; /* no swapping option */
        status = tc_get_data(tmid, MAX_GPIB_STRING, &size, response, swap_flag);
        }
        
    if (status != STS_OK || size == 0)
        {
        return 0;
        }

    if ( debug_inventory )
        {
        pr (P_BTUP, "\nResponse length: %d",  strlen( response ) );
        pr (P_BTUP, "\nResponse string: %s\n",  response );
        }

    return ( strlen(response) );
    }
    

/*-h- static VOID aws800_ee ( BOARD_DATA *eeprom, TEXT *resp_string );
 *
 * resp_string - The response string from the gpib instrument
 *
 * This function parses the resp_string and writes the
 * eeprom information for var, rev, and snum.  
 */
static VOID aws800_ee ( BOARD_DATA *eeprom, TEXT *resp_string )
    {
    if  (NULL == resp_string)
        ;    /* Quiet the compiler */

    eeprom->variation = 0;
    eeprom->rev_level = REV_A;
    eeprom->snum = 0;
    }


/*-h- static VOID aws1000_ee ( BOARD_DATA *eeprom, TEXT *resp_string );
 *
 * resp_string - The response string from the gpib instrument
 *
 * This function parses the resp_string and writes the
 * eeprom information for var, rev, and snum.  
 */
static VOID aws1000_ee ( BOARD_DATA *eeprom, TEXT *resp_string )
    {
    if  (NULL == resp_string)
        ;    /* Quiet the compiler */

    eeprom->variation = 2;
    eeprom->rev_level = REV_A;
    eeprom->snum = 0;
    }


/*-h- static VOID aws2000_ee ( BOARD_DATA *eeprom, TEXT *resp_string );
 *
 * resp_string - The response string from the gpib instrument
 *
 * This function parses the resp_string and writes the
 * eeprom information for var, rev, and snum.  
 */
static VOID aws2000_ee ( BOARD_DATA *eeprom, TEXT *resp_string )
    {
    if  (NULL == resp_string)
        ;    /* Quiet the compiler */

    eeprom->variation = 4;
    eeprom->rev_level = REV_A;
    eeprom->snum = 0;
    }


/*-h- static VOID acmux_eeprom ( BOARD_DATA *eeprom, TEXT *resp_string );
 *
 * resp_string - The response string from the gpib instrument
 *
 * This function parses the resp_string and writes the
 * eeprom information for var, rev, and snum.  
 *
 * The ACMUX response string is of the form: 
 *
 *              'ACMUX Rev 1.0-j LTX/Trillium 01/20/95'
 *
 *	where j is the jumper setting (never changes)
 *  The major version is written to var; minor version is written to respectively higher and lower
 *  letter or revision code.
 */
static VOID acmux_eeprom ( BOARD_DATA *eeprom, TEXT *resp_string )
{
    int     str_len = strlen(resp_string);
    char    *acmux_str;
    WORD minor, jumper;

    if( str_len > 0 )
        {
        acmux_str = strstr( resp_string, "ACMUX" );
        }

    if( acmux_str != NULL )
        {
        str_len = strlen( acmux_str );
        
        if( str_len >= 11 )
            eeprom->variation = ( (WORD)(acmux_str[10]) - (WORD)'0' );
        else
            eeprom->variation = 1;

        if( str_len >= 13 )
            minor = (WORD)(acmux_str[12]);
        else
            minor = (WORD)'0';

        if( str_len >= 15 )
            jumper = (WORD)(acmux_str[14]);
        else
            jumper = (WORD)'0';

        eeprom->rev_level = ( 0x100 * minor + jumper);

		SWAP_2_BYTES( eeprom->rev_level );
        }
    else
        {
        eeprom->variation = 1;
        eeprom->rev_level = REV_00;
        }

    eeprom->snum = 0;
}


/*-h- static VOID dts_eeprom ( BOARD_DATA *eeprom, TEXT *resp_string );
 *
 * resp_string - The response string from the gpib instrument
 *
 * This function parses the resp_string and writes the
 * eeprom information for var, rev, and snum.  
 *
 * The DTS2075 response string is of the form:
 *
 *		WAVECREST, DTS-2075, MM.NN
 *
 *	where MM is the major version number and NN is the minor version number.
 *  The major version is written to rev; minor version is written to var.
 */
static VOID dts_eeprom ( BOARD_DATA *eeprom, TEXT *resp_string )
{
	char *nxtCh = strchr( resp_string, ',' );	/* find the , after WAVECREST */

    eeprom->snum = 0;
    eeprom->rev_level = REV_A;
	if ( NULL != nxtCh )
	{
		nxtCh = strchr( nxtCh + 1, ',' );		/* find the , after DTS-2075 */
		if ( (NULL != nxtCh) && strchr( nxtCh, '.' ) )	 /* should be able to find a '.' */
		{
			int  dtsRev;
			dtsRev = strtol( nxtCh + 1, &nxtCh, 0 );	
			if ( (NULL != nxtCh) && ('.' == *nxtCh) )   /* should have stopped on '.' */
			{
				int  dtsVar;
				dtsVar = strtol( nxtCh + 1, &nxtCh, 0 );
				if ( dtsRev > 1 ) 
				{
					eeprom->variation = 1;
				}
				else
				{
					eeprom->variation = 0;
				}
				return;
			}
		}
	}

	/* if made it here, something was not right above */

    eeprom->variation = 1;
}
    

/*-h- static VOID func_ptr_aws_1000_ee ( BOARD_DATA *eeprom, TEXT *resp_string );
 *
 * resp_string - The response string from the gpib instrument
 *
 * This function parses the resp_string and writes the
 * eeprom information for var, rev, and snum.  
 */
static VOID func_ptr_aws_1000_ee ( BOARD_DATA *eeprom, TEXT *resp_string )
	{
    if  (NULL == resp_string)
        ;    /* Quiet the compiler */

    eeprom->variation  = 2;
    eeprom->rev_level  = REV_A;
    eeprom->snum = 0;
	}
    

/*-h- static VOID func_ptr_aws_2000_ee ( BOARD_DATA *eeprom, TEXT *resp_string );
 *
 * resp_string - The response string from the gpib instrument
 *
 * This function parses the resp_string and writes the
 * eeprom information for var, rev, and snum.  
 */
static VOID func_ptr_aws_2000_ee ( BOARD_DATA *eeprom, TEXT *resp_string )
	{
    if  (NULL == resp_string)
        ;    /* Quiet the compiler */

    eeprom->variation  = 4;
    eeprom->rev_level  = REV_A;
    eeprom->snum = 0;
	}
    

/*-h- static VOID default_ee ( BOARD_DATA *eeprom, TEXT *resp_string );
 *
 * resp_string - The response string from the gpib instrument
 *
 * This function parses the resp_string and writes the
 * eeprom information for var, rev, and snum.  
 */
static VOID default_ee ( BOARD_DATA *eeprom, TEXT *resp_string )
	{
    if  (NULL == resp_string)
        ;    /* Quiet the compiler */

    eeprom->variation = 0;
    eeprom->rev_level = REV_A;
    eeprom->snum = 0;
	}
    

/*-h- static VOID sme_eeprom ( BOARD_DATA *eeprom, TEXT *resp_string );
 *
 * resp_string - The response string from the gpib instrument
 *
 * This function parses the resp_string and writes the
 * eeprom information for var, rev, and snum.  An sme03 string 
 * is of the form "Rohde&Schwarz, SME03,00000001, 1.03", where 
 * 00000001 is the snum.
 * The part number of this gen is: 875-0 526-01
 */
static VOID sme_eeprom ( BOARD_DATA *eeprom, TEXT *resp_string )
    {
    TEXT new_string[MAX_GPIB_STRING];
    TEXT *snum_ptr = NULL;
    
    eeprom->variation = 0;
    eeprom->rev_level = REV_A;

    strcpy ( new_string, resp_string );

    char* l;
    if ( strtok_r ( new_string, ",", &l ) )
        {
        if ( strtok_r ( NULL, ",", &l ) )
            {
            snum_ptr = strtok_r ( NULL, ",", &l );
            if ( snum_ptr )
                {
                eeprom->snum = (LWORD) strtoul ( snum_ptr, NULL, 10 );
                return;
                }
            }
        }
    eeprom->snum = 0;

    }


/*-h- static VOID smiq_eeprom ( BOARD_DATA *eeprom, TEXT *resp_string );
 *
 * resp_string - The response string from the gpib instrument
 *
 * This function parses the resp_string and writes the
 * eeprom information for var, rev, and snum.  An sme03 string 
 * is of the form "Rohde&Schwarz,SMIQ03,899057,3.50HXH" where
 * 899057 is the snum.
 * The part number of this gen is: 875-0 530-00
 */
static VOID smiq_eeprom ( BOARD_DATA *eeprom, TEXT *resp_string )
    {
    TEXT new_string[MAX_GPIB_STRING];
    TEXT *snum_ptr = NULL;
    
    eeprom->variation = 0;
    eeprom->rev_level = REV_A;
 
    strcpy ( new_string, resp_string );
 
    char* l;
    if ( strtok_r ( new_string, ",", &l ) )
        {
        if ( strtok_r ( NULL, ",", &l ) )
            {
            snum_ptr = strtok_r ( NULL, ",", &l );
            if ( snum_ptr )
                {
                eeprom->snum = (LWORD) strtoul ( snum_ptr, NULL, 10 );
                return;
                }
            }
        }
    eeprom->snum = 0;
    }
 

/*-h- static VOID smhu_eeprom  ( BOARD_DATA *eeprom, TEXT *resp_string );
 *
 * resp_string - The response string from the gpib instrument
 *
 * This function parses the resp_string and writes the
 * eeprom information for var, rev, and snum.
 * An smhu string is of the
 * form "ROHDE&SCHWARZ, SMHU52,00000001, 1.00", where 
 * 00000001 is the snum.
 * The part number of this gen is: 875-0 443-00
 */
static VOID smhu_eeprom ( BOARD_DATA *eeprom, TEXT *resp_string )
    {
    TEXT new_string[MAX_GPIB_STRING];
    TEXT *snum_ptr = NULL;

    eeprom->variation = 0;
    eeprom->rev_level = REV_A;

    strcpy ( new_string, resp_string );

    char* l;
    if ( strtok_r ( new_string, ",", &l ) )
        {
        if ( strtok_r ( NULL, ",", &l ) )
            {
            snum_ptr = strtok_r ( NULL, ",", &l );
            if ( snum_ptr )
                {
                eeprom->snum = (LWORD) strtoul ( snum_ptr, NULL, 10 );
                return;
                }
            }
        }
    eeprom->snum = 0;    
    }

/*-h- static VOID agilent_eeprom  ( BOARD_DATA *eeprom, TEXT *resp_string );
 *
 * resp_string - The response string from the gpib instrument
 *
 * This function parses the resp_string and writes the
 * eeprom information for var, rev, and snum.
 * An agilent string is of the
 * form  Agilent Technologies, E8267D, US44270240, C.04.03
 * 44270240 is the snum.
 * The part number of this gen is: 875-0754-00
 */
static VOID agilent_eeprom ( BOARD_DATA *eeprom, TEXT *resp_string )
    {
    TEXT new_string[MAX_GPIB_STRING];
    TEXT *snum_ptr = NULL;
    LWORD snum_temp;

    eeprom->variation = 0;
    eeprom->rev_level = REV_A;

    strcpy ( new_string, resp_string );

    snum_ptr = strstr ( new_string, "US" );
         
        if ( snum_ptr )
        {
            snum_ptr+=2; /* Skip over US */
            snum_temp = (LWORD) strtoul ( snum_ptr, NULL, 10 );
            eeprom->snum = snum_temp & 0xFFFFFF;  /* SERIAL MASK */
            if (debug_extm_inventory)
                pr(P_LTX_ALL, "Agilent snum  %ld\n",eeprom->snum);
            return;
        }
        else
        {
            if (debug_extm_inventory)
                pr(P_LTX_ALL, "Agilent snum set to 0 \n");
            eeprom->snum = 0;  
        }
    }

