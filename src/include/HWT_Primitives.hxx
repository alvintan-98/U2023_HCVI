#ifndef HWT_PRIMITIVES_HXX
#define HWT_PRIMITIVES_HXX
/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: HWT_Primitives.hxx

    Created:  Mark Deome,  Date 9/12/90

    Purpose: definitions for HardwareTool execution routines.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
        3-24-99  vas   Added evH_get_response_log_status() (LTXun03157)
       04-21-99  vas   Added global pattern verify flag 'evH_patt_data_verify' (LTXun03158)
       05-25-00  vas   Revised for VX500 Scope Sync memory (LTXun10606)
        6-04-01  eyy   Added trignt_log to the HWTool for Action Bus (LTXun16803)
       12-06-02  avi   Removed 'evH_patt_data_verify' flag.It has been now replaced by an enum 
                       in pattern_load.h (enum ev_PT_patt_verify_action)

   ***************************************************************************** */
#include <stdio.h>
#include <tr_typedefs.h>
#include <statement_id.h>
#include <stage_dependencies.h>
#include <Pgid.hxx>
#include <EV_Attr.hxx>
#include <pattern_load.h>

#define EVh_MAX_DEBUG_TOKENS 16
#define EVh_MAX_TOKEN_LENGTH 1024
#define EVh_MAX_BUFF 6
#define EVh_MAX_PARAMS 15

#define EVh_SPACE	' '
#define EVh_BEGPAR	'('
#define EVh_ENDPAR	')'
#define EVh_COMMA 	','
#define EVh_SIMCOL	';'
#define EVh_ENDCH	'\0'
#define EVh_LINEF	'\n'
#define EVh_PERIOD	'.'

#define MAX_DOMAIN 8

/* ***************************************************************************** */

typedef enum evH_debug_ex {
  EVh_MAN,
  EVh_WRITE,
  EVh_READ,
  EVh_CONTINUE,
  EVh_BREAKPOINT,
  EVh_RECORD,
  EVh_CLOSE,
  EVh_PLAYBACK,
  EVh_QUIT,
  EVh_TOGGLE,
  EVh_TRIGGER,
  EVh_PATTERN,
  EVh_TSSM,
  EVh_WCM,
  EVh_MARKERS,
  EVh_PAT_LOG,
  EVh_RESP_LOG,
  EVh_LOOP_PAT,
  EVh_STOP_PAT,
  EVh_PIN_SETUP,
  EVh_MEAS_VAL,	
  EVh_SEQ,
  EVh_CPM,
  EVh_DPM,
  EVh_PATTERN_SELECT,
  EVh_APG,
  EVh_APG_ADDR_LOG,
  EVh_APG_SHADOW_MEM,
  EVh_APG_SCR_MEM,
  EVh_SS_MARKERS,
  EVh_WHICH_TSINT,
  EVh_TSINT,
  EVh_WHICH_DOMAIN,
  EVh_DOMAIN,
  EVh_ACTION_LOG,
  EVh_MODE,
  EVh_WHICH_MODE,
  EVh_HSIO_SDRAM_MEM,
  EVh_HSIO_BRAM_MEM, 
  EVh_HSIO_TX_SEQ_MEM,
  EVh_HSIO_RX_SEQ_MEM,
  EVh_HSIO_SEQUENCER
  } evH_debug_ex;

typedef enum evH_db_type_t {
  EVH_NONE,
  EVH_INT,
  EVH_FLOAT,
  EVH_ENUM,
  EVH_BOOL,
  EVH_REG,
  EVH_STATEM,
  EVH_PINT,
  EVH_PFLOAT,
  EVH_PENUM,
  EVH_PBOOL,
  EVH_STR,
  EVH_PIN
} evH_db_type_t;

typedef const char *(*evH_enum_funct_ptr)(int32 value);

/* ***************************************************************************** */

struct evH_debug_tokens {
  int size;
  char tokens[EVh_MAX_DEBUG_TOKENS][EVh_MAX_TOKEN_LENGTH];
};

struct evH_debug_comm_t {
  evH_debug_ex type;
  const char *token;
  int max_needed;
  boolean (*func)(void);
};

union evH_data_temp_t {
  int32 iv;
  float fv;
  boolean bv;
  char *sv;
};

struct evH_enum_funct_struct {
  evH_enum_funct_ptr enum_funct;
  int32 index;
};

struct evH_globals_t {
  boolean exit_state;
  boolean record_state;
  FILE *r_file;
  FILE *p_file;
  int com_ptr;
  char com_str[EVh_MAX_BUFF][EVh_MAX_TOKEN_LENGTH];
};

struct evH_rtls_template_struct {
  statement_id statement;				/* statement ID */
  const char *name;						/* name of statement */
  const char *help;						/* help message of statement */
  const char *term;						/* terms for returns */
  evH_db_type_t Template[EVh_MAX_PARAMS];		/* parameter template */
  evH_enum_funct_ptr enum_funct[EVh_MAX_PARAMS]; 	/* enum lookup */
};

struct evH_reg_dummy_struct {
  const char *name;
  const char *bd_name;
  unsigned32 base_addr;
  int32 reg_enum;
  int32 per_tpa;
  int32 dummy;
  unsigned32 rd_mask;
  unsigned32 wr_mask;
  const char *desc;
};

/* ***************************************************************************** */

extern struct evH_globals_t evH_globs;
extern struct evH_debug_tokens evH_db_com;
extern union evH_data_temp_t evH_d[EVh_MAX_PARAMS];
extern struct evH_enum_funct_struct evH_enum_lookup[];
extern struct evH_rtls_template_struct evH_rtls_stub[];
extern struct evH_debug_comm_t evH_user_comms[];
extern struct evH_reg_dummy_struct evH_reg_info[];
extern int evH_user_comm_size;
extern FILE *evH_file;
extern boolean evH_PatVerifyStatus;   /* TRUE means there are errors in PatternVerify 
				         The user must set this to FALSE before using it.
					 The etics will only set this to TRUE. */
extern boolean evH_PatVerifyFromTool;	/* TRUE means Pattern Verify came from
						   hardwareTool.  False means it came
						   from evxa.  */

/* ***************************************************************************** */

void evH_dispatch_command(char *comm=NULL, FILE *out_file=stderr);

/* ***************************************************************************** */

boolean evH_gen_pin_header(FILE *fp, int32 pg, int pad, int num_spaces_bet_pins = 0, int add_return_at_end = 1);
boolean evH_gen_pin_list_header(FILE *fileId, int *pg_nums, int pg_size, int pad, int num_spaces_bet_pins = 0, int add_return_at_end = 1);
void evH_init_comms(void);
int evH_parse_command(const char *comm_string);
boolean evH_reg_parse(int index);
void evH_display_error(const char *msg1, const char *msg2);
boolean evH_display_warning(const char *msg1, const char *msg2);
int32 evH_reg_name_lookup(const char *reg_name);
void evH_str_to_upper(char *str);
boolean evH_not_valid_rtls(void);
float evH_get_float(const char *tk);
int evH_get_pin_def(const char *tk);
void evH_rtls_listing(void);
void evH_rtls_template(const char *token);
const char *evH_get_response_log_token(ev_RTLS_func_results enum_val);
boolean evH_get_response_log_status(char token);

/* ***************************************************************************** */
void evH_response_log_help();
boolean evH_help();
boolean evH_reg_write();
boolean evH_reg_read();
boolean evH_continue();
boolean evH_breakpoint();
boolean evH_capture();
boolean evH_close();
boolean evH_playback();
boolean evH_return();
boolean evH_toggle();
boolean evH_trigger();
boolean evH_vectors();
boolean evH_tssm();
boolean evH_wcm();
boolean evH_markers();
boolean evH_seq();
boolean evH_cpm();
boolean evH_dpm();
boolean evH_cpm_log();
boolean evH_dpm_log();
boolean evH_wcs_log();
boolean evH_pattern_log();
boolean evH_response_log();
boolean evH_pat_info();
boolean evH_loop_pat();
boolean evH_stop_pat();
boolean evH_pin_setup();
boolean evH_pattern_select();
boolean evH_seqm();
boolean evH_measured_values();
boolean evH_apg();
boolean evH_apg_alog();
boolean evH_apg_shadow();
boolean evH_apg_scr_mem();
boolean evH_ss_markers();
boolean evH_which_tsint();
boolean evH_tsint();
boolean evH_which_domain();
boolean evH_domain();
boolean evH_mode();
boolean evH_which_mode();
boolean evH_action_log();
boolean evH_hsio_sdram();
boolean evH_hsio_bram();
boolean evH_hsio_tx_sequencer();
boolean evH_hsio_rx_sequencer();
boolean evH_hsio_sequencer();

/* ***************************************************************************** */
int evH_GetPinGroup(char *token, EV_Pgid &PGroup, int &NumPins, int **PinListPtr);
boolean evH_PatternSequence();
int evh_MaxPinNameLen(int number_of_pins, int *pin_list_array);
void evH_OutputSpacesNText(int leading_spaces=0, const char *msg=NULL, int trailing_spaces=0);
void evH_OutputPinNames(int pin, int *pin_list_array, int max_pin_name_len = 0);
const char* evH_OutputHWTypeNames(int pin, int *pin_list_array );
void evH_check_read_err(int error_code, boolean allow_multi_int, char *error_msg);
boolean StrIsBlank(char *str);
void evh_GetPID(int memory_type, int abs_address, int &pid, int &start_addr, int &offset);
boolean evH_GetPatMemoryType(EV_PatternType &memory_type, boolean &StartLabelIsLabel, boolean address_allowed, boolean StartMustBeNumber);
boolean evH_GetAutoGenVec (char *token, int &pid1, int &offset1);
#endif				/* ifndef HWT_PRIMITIVES_HXX */
