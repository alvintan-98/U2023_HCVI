#if !defined(RTUS_STUBS_H)
#define RTUS_STUBS_H
/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: rtus_stubs.h

    Created:  Mark Deome,  Date 4/25/90

    Purpose: Calling stubs for RTUS (run time utility software) routines.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
      10/30/92  vas  Added evR_get_drive_format_efm
      10/22/93  vas  Added function declarations for evC_process_pins(), evC_process_patt_control(),
                     evC_process_analog(), evR_get_board_type(), evC_process_max_data (),
		     evR_get_board_enum() and evR_get_bd_status()
      11/12/93  vas  Revised evC_load_full_config() and evC_get_CM_config()
      12/10/93  vas  Added evC_get_dpm_size(), evC_max_timesets() and evC_get_board_index()
      12/13/93  vas  Added evC_get_ref_board_index()
      12/28/93  vas  Added evC_get_cbit_index()
      05-05-94  vas  Added ResetKey()
      05-18-94  vas  Added evD_config_init()
      05-24-94  vas  Added merge routines for RTLS datalog return data structure
      09-07-94  vas  Added evC_SaveSystemFile() and evR_valid_bd_type()
      09-30-94  vas  Added evC_get_dps_count(), evC_get_dps_type(), evC_get_dps_names() & evD_dps_type_init()
      10-25-94  vas  Added evC_find_position(), evC_head_type() and evC_pe_bd_type()
      06-21-95  vas  Added dps_comp_send()
      08-17-95  vas  Added evR_get_tester_sim_file()
      12-09-96  vas  Added overloaded evC_get_dpm_size() for DeltaNT configuration (SPR LTXtr08407)
      01-29-97  vas  Revised overloaded evC_get_dpm_size() for DeltaNT configuration (SPR LTXtr08407)
      11-20-97  vas  Revised overloaded evC_get_dpm_size() for DeltaNT configuration (SPR LTXtr12096)
      06-17-98  vas  Deleted obsolete dps_comp_send() (SPR LTXsj21499)
      07-07-98  vas  Revised evC_get_dpm_size() for DNT configurations (SPR LTXsj21809)
      07-27-98  vas  Revised for Fusion HF configuration (SPR LTXsj20758)
      09-30-98  vas  Added overloaded evC_get_board_id() (SPR LTXun00454)
      11-12-98  vas  Added overloaded evC_get_revision(), evC_get_serial_num() & evC_get_variation(SPR LTXun00454)
      11-19-98  vas  Added new functions to extract fields from board ID data (SPR LTXun00917)
      12-08-98  vas  Added get_socket_adapter() (SPR LTXun00294)
       6-17-99  vas  Revised call of evD_pin_flag_reset() for multi-site (SPR LTXun3434)
      11-18-99  ll   Added get_eeprom_by_crate_slot() (SPR LTXun07824)
      01-11-00  vas  Update for hardware licensing (SPR LTXun08265)
      02-25-00  vas  Added evC_check_baseline() for hardware licensing (SPR LTXun08265)
      04-13-00  vas  Update VX500 DPM to 64M (SPR LTXun10607)
      01-18-01  vas  Added request_cadence_inventory() (SPR LTXun15189)

   ***************************************************************************** */
#if defined(__STDC__) || defined(__cplusplus)

#if !defined(TR_TYPEDEFS)
#endif

#if !defined(RTUS_BIT_CODES_H)
#endif

#if !defined(STATEMENT_ID)
#endif

#if !defined(MULTISITE_HXX)
#include <Multisite.hxx>
#endif

#ifndef USER_CONFIG_H
#include <user_config.h>
#endif

#include <include/id_eeproms.h>

#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_TM) || defined(PHASE_EV_TOOLS)

/* ***************************************************************************** */
/* RTUS routines */
/* ***************************************************************************** */


/* ***************************************************************************** */
/* Config routines */
/* ***************************************************************************** */

int32 evR_get_config_types(int32 indexr, int32 sys_mask, int32 category, int32 *enum_value, char *name);
void evC_default_config(struct system_config_struct *cf);
int32 evC_physical_config(int32 mode, struct system_config_struct *cf);
int32 evC_load_user_config(int32 tpa, int32 mode, struct tester_config_struct *cf);
int32 evC_load_full_config(struct system_config_struct *cf);
boolean evC_test_boards(evC_board_id_array_t bds, int32 tester, int32 elements);
boolean evC_expand_bid_array(int32 tpa, evC_bid_array_t boards, evC_board_id_array_t bds);
int32 evC_get_ref_board_index(evC_board_types_t bd_type);
int32 evC_get_board_index(evC_board_id_array_t bd_array, evC_board_cat_t category, int32 head_num, int32 tpa, int32 instance);
int32 evC_get_board_index(evC_board_id_array_t bd_array, evC_board_cat_t category, evC_board_types_t bd_type, int32 head_num, int32 tpa, int32 instance);
int32 evC_get_board_bibb_rev(evC_board_types_t bd_type, int32 instance);
int32 evC_get_board_regcap(evC_board_types_t bd_type, int32 instance);
int32 evC_get_board_option_flags (evC_board_types_t bd_type);
evC_board_types_t evC_get_board_id (unsigned32 board_id);
evC_board_types_t evC_get_board_id (unsigned32 board_id, reg_names reg);
evC_hf_board_types_t evC_get_board_type (reg_names reg, int32 instance);
evC_board_types_t evR_get_board_type (char *bd_name);
int32 evC_get_variation (unsigned32 board_id, reg_names reg);
int32 evC_get_variation (reg_names reg, int32 instance);
int32 evC_get_revision (unsigned32 board_id);
int32 evC_get_revision (unsigned32 board_id, reg_names reg);
int32 evC_get_revision (reg_names reg, int32 instance);
int32 evC_get_serial_num (unsigned32 board_id);
int32 evC_get_serial_num (unsigned32 board_id, reg_names reg);
int32 evC_get_serial_num (reg_names reg, int32 instance);
int32 evC_get_dpm_size (evC_board_types_t b_type);
int32 evC_get_dpm_size (struct tester_config_struct *cf, reg_names reg, int32 bd_inst, int32 chan_inst);
void evC_init_config_structure(struct tester_config_struct *cf);
void evD_init_config();
int32 evC_get_tester_index(int32 tester);
int32 evC_valid_tester_type(int32 tester);
void evC_report_to_CM(system_config_struct *cf);
boolean evC_done_with_CM();
void evC_get_CM_config(system_config_struct *cf);
void evD_config_init();
void evD_config_reset();
int evD_get_instrument_type(int chan);
const char* evD_get_instrument_name(int inst_type);
const char * evD_GetDigitalHWTypeName(evD_DigitalTypes dig_type);
void evD_pin_flag_reset(int site);
void evC_process_pins (int32 tpa, tester_config_struct *tester_config, evC_board_id_array_t bd_array, int32 bd_offset);
void evC_process_analog (int32 tpa, struct tester_config_struct *cf, evC_board_id_array_t bds, int32 tpa_offset);
void evC_process_patt_control (int32 tpa, tester_config_struct *tester_config, evC_board_id_array_t bd_array, int32 bd_offset);
void evC_process_max_data (tester_config_struct *cf, evC_board_id_array_t bds);
int32 evC_get_cbit_index (int32 tpa, int32 pe_bd_instance);
void evC_SaveSystemFile (system_config_struct *cf);
boolean evR_valid_bd_type (evC_board_types_t bd_type);
int evC_get_dps_count();
evC_dps_board_types evC_get_dps_type(int index);
const char *evC_get_dps_names(int index, int name_num);
const char *evC_get_dps_names(evC_dps_board_types bd_type, int name_num);
void evD_dps_type_init();
int32 evC_find_position (evC_board_id_array_t bds, int32 tpa_offset, int32 tpa, evC_board_cat_t category, int32 head);
int32 evC_head_type (tester_config_struct * cf, int32 head);
int32 evC_pe_bd_type (evC_board_types_t bd_type);
boolean get_socket_adapter (short level, short* part_num, short* variation, short* revision);
boolean get_eeprom_by_crate_slot (short crate, short slot, ID_EEPROM *eeprom);
int evC_get_board_hw_feature_ids (const evC_board_types_t board_type, int instance);
void evC_check_baseline(evC_board_id_array_t bds);
void evC_hsdc_boards(int32 tpa, struct tester_config_struct * cf, evC_board_id_array_t bds, int32 tpa_offset );
void evC_hvdp_boards(evC_board_id_array_t bds );
void evC_gto_pin_boards(evC_board_id_array_t bds );
extern void import_config_from_Synchro();
extern void put_synchro_boards_in_config(system_config_struct *cf);
extern const evC_board_part_numbers evC_get_board_part_numbers (const evC_board_types_t board_type);
extern void config_DPRO(int pass);
extern void request_cadence_inventory();


/* ***************************************************************************** */
/* ASCII representation routines */
/* ***************************************************************************** */

const char *ev_reg_name_to_name(reg_names reg);
reg_names ev_name_to_reg_name(const char *name);

const char *evR_get_tester_name(int32 tester);
const char *evR_get_tester_name_abbrev (int32 tester);
const char *evR_get_board_name(evC_board_types_t bd_type);
const char *evR_get_dps_board_name(evC_dps_board_types dps);
const char *evR_get_crate_name(int32 crate);
const char *evR_get_head_type(pe_type_t hd_type);
const char *evR_get_init_control(int32 init_control);
const char *evR_get_state(int32 state);
const char *evR_get_meas_method(int32 method);
const char *evR_get_pntr(void *pntr);
const char *evR_get_resource(int32 resource);
const char *evR_get_tester_type(int32 tester);
const char *evR_get_category(evC_board_cat_t category);
const char *evR_get_category_enum_name(evC_board_cat_t category);
const char *evR_get_pin_type(int32 pin_type);
const char *evR_get_pin_dir(int32 pin_dir);
const char *evR_get_pin_mode(int32 pin_mode);
const char *evR_get_expect_state(int32 state);
const char *evR_get_boolean(int32 status);
const char *evR_get_ch_control(int32 ch_cont);
const char *evR_get_pin_state(int32 pin_state);
const char *evR_get_relay_cntl(int32 relay_cntl);
const char *evR_get_test_mode(int32 test_mode);
const char *evR_get_pt_flags(int32 pt_flags);
const char *evR_get_patt_control(int32 pt_cont);
const char *evR_get_driver_mode(int32 driver_mode);
const char *evR_get_strobe_mode(int32 strobe_mode);
const char *evR_get_driver_state(int32 driver_state);
const char *evR_get_load_state(int32 load_state);
const char *evR_get_drive_format_efm(int32 drive_format);
const char* evR_GetFeatureName (HWFeatures feature_enum);

 /* DVO 8/27/93 - moved evR_get_pin_name(), evR_get_float(), and evR_get_int() into
	primitives.h as part of StagedBuild project. */

/* ***************************************************************************** */
/* RTUS that may be RTLSs some day */
/* ***************************************************************************** */
/* Routine: load_pin_group()
   Purpose: RTLS to load a pin_group array.
   Parameters:
	group_num	: int32 - pin_group to load array into.
	group_array	: tr_int_array - array of pin_groups / pin_numbers to load.
	size		: int32 - amount of elements in the preceding array.
	source_file	: char * - enter __FILE__ variable or NULL.
	line_num	: unsigned32 - enter __LINE__ or 0.
	param_check	: boolean - parameter check control when in NORMAL parameter checking mode.
   Returned: none.
	none. */
/* ***************************************************************************** */

#if defined(__cplusplus)
void load_pin_group(int32 group_num, tr_int_array group_array, int32 size, const char *source_file=NULL, unsigned32 line_num=0, boolean param_check=(boolean)FALSE);
#elif defined(__STDC__)
void load_pin_group(int32 group_num, tr_int_array group_array, int32 size, const char *source_file, unsigned32 line_num, boolean param_check);
#endif

/* ***************************************************************************** */
/* Routine: set_pin_map()
   Purpose: RTLS to set pin_number to tester pin mapping.
   Parameters:
	pin_numbers	: tr_int_array - array of pin_numbers to set mapping on.
	tester_pins	: tr_int_array* - array of array of tester_pins map
	                  into pin_numbers.
	pt_indexes	: int * - pin type indexes.
	size		: int32 - amount of pins in the preceding arrays.
	source_file	: char * - enter __FILE__ variable or NULL.
	line_num	: unsigned32 - enter __LINE__ or 0.
	param_check	: boolean - parameter check control when in NORMAL parameter checking mode.
   Returned: none.
	none. */
/* ***************************************************************************** */

#if defined(__cplusplus)
boolean
set_pin_map(ev_SiteNumber site,
	    int32 pin_numbers[],
	    int32 tester_pins[],
	    int32 pt_indexes[],
	    int32 size,
	    const char *source_file	= NULL,
	    unsigned32 line_num	= 0,
	    boolean param_check	= (boolean)FALSE);
void
set_default_pin_map(const char* source_file = __FILE__,
		    int line_num = __LINE__);
#elif defined(__STDC__)
boolean
set_pin_map(ev_SiteNumber site,
	    int32 pin_numbers[],
	    int32 tester_pins[],
	    int32 pt_indexes[],
	    int32 size,
	    const char *source_file,
	    unsigned32 line_num,
	    boolean param_check);
void
set_default_pin_map(const char* source_file,
		    int line_num);
#endif

/* ***************************************************************************** */
/* more RTUSs */

void load_sys_type(int32 system_bit);
boolean initialize_tester(ev_RTLS_crates crate, ev_RTLS_init_control init_control);
void tester_ready();
void load_pattern(boolean super_pins, int32 pid, int32 offset, FILE *patt_file);
boolean ev_PT_errors(int32 ret_code, statement_id statement, const char *source_file, unsigned32 line_num);
boolean evR_update_RESULT_ATTR_INT(int32 i_min, int32 i_max);
boolean evR_result(boolean &result_to_be_modified, ev_RTLS_expected &expect);
int32 ev_result_pins(int32 index);
int32 ev_result_attr(int32 index);
void ev_set_result_attr(int32 index, int32 attr);
tr_float_t ev_result_float(int32 index);
int32 ev_result_int(int32 index);
int32 ev_result_size();
int32 ev_pattern_count(ev_RTLS_tc_counter_type index);
int32 ev_pattern_pid(ev_RTLS_pattern_type index);
int32 ev_pattern_offs(ev_RTLS_pattern_type index);
int32 ev_fail_word();
void ResetKey(int control);

#endif /* PHASE_EXEC_LIB || PHASE_EV_LIB || PHASE_EXEC_TOOLS || PHASE_TM || PHASE_EV_TOOLS */
#endif /* __STDC__ || __cplusplus */

/* ***************************************************************************** */

#if defined(TPA)

enum EVr_RW_type {
    EVr_WRITE_T,
    EVr_READ_T,
    EVr_NONE
};

struct evR_timeset_t {
    int                 Timeset;
    EVr_RW_type         RW_type;
    double              Period;
    double		AddrValid;
    double              ClkOffset;
    double              ClkWidth;
};

struct evR_reg_ts_exception_t {
    reg_names           reg;
    int                 timeset;
};

#define	EVr_NUM_MAP_REGS		16384

void evR_GenTPATiming (const evC_board_types_t tpat_type, const int which);			/* Entry into TPAT register timing setup */
void evR_SetupReg (const struct evR_reg_ts_exception_t &exception, EVr_RW_type rw_type);
void evR_SetupReg (const struct evR_reg_ts_exception_t &exception, EVr_RW_type rw_type, int instance);
void evR_LoadTimeset (int timeset, const struct evR_timeset_t &data, double reso, int instance = 0);
void evR_ClearTimeGen(int instance = 0);

/* ***************************************************************************** */

#define EVr_NUM_BUSSES		2		/* Trillium and LTX busses */
#define EVr_MAX_FMT_TYPES       16

/* *****************************************************************************
	The following class is used to generate a reverse lookup table for absolute
	address to register / pin number pair. The class creates a two level index
	table to do the lookup. The first index is by FMT type and the second index
	is by register number. Once constructed, the Lookup method will insure that 
	the lookup tables are generated and the destructor will clean things back up.
	It is recommened to use a global version of the evR_reg_lookup object because
	the time to construct and the size of the data structure are to great to
	meet reasonable performance specifications. At the time of implementation,
	the Lookup method took app. 4.5uS (over multiple samples on multiple registers)
	on a Sun - Sparc 2.

   ***************************************************************************** */

struct evR_fmt_lookup {
    int NumPins;
    int PinMask;
    int PinShift;
    int NumRegs;
    int RegMask;
    int RegShift;
    reg_names *regs;
    int pad;                           /* get up to mode 2 */
};

class evR_reg_lookup {
    private:
    	boolean Inited;
    	struct evR_fmt_lookup *fmts[EVr_NUM_BUSSES][EVr_MAX_FMT_TYPES];
    public:
     	evR_reg_lookup ();
    	~evR_reg_lookup ();

};

#endif /* TPA */

#endif			/* ifndef RTUS_STUBS_H */

