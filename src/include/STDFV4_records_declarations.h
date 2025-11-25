// This file has been superseded by STDFV4_record_types.hxx.  It has been
// maintained here for backwards compatibility with older user-defined datalog
// methods that may include it.

#include "include/ll.hxx"
#include "include/list.hxx"
#include "include/hash.hxx"

/****************************************************************************
 *  STDF Data Type Codes.                                                   *
 ****************************************************************************/

typedef char            c12_string[12];     // fixed length character string, C*12 in STDF code
typedef char            c1_string;          // fixed length character string, C*1 in STDF code
typedef char            c3_string[3];       // fixed length character string, C*3 in STDF code
typedef char            c7_string[7];       // fixed length character string, C*7 in STDF code
typedef char            cn_string[];        // variable length character string, C*n in STDF code
typedef char            cf_string[];        // variable length character string, C*f in STDF code
typedef unsigned char   u1_integer;         // unsigned  8 bit integer, U*1 in STDF code, must use chr() !!!
typedef unsigned short  u2_integer;         // unsigned 16 bit integer, U*2 in STDF code,  0..65535
typedef unsigned int   u4_integer;         // unsigned 31 bit integer, U*4 in STDF code,  0..2147483647
typedef char            i1_integer;         // signed  8 bit integer, I*1 in STDF code
typedef short           i2_integer;         // signed 16 bit integer, I*2 in STDF code
typedef signed int            i4_integer;         // signed 31 bit integer, I*4 in STDF code
typedef float           r4_float;           // floating point number, R*4 in STDF code
typedef double          r8_float;           // double floating point number, R*8 in STDF code
typedef char            b1_bit_encoded;     // fixed length bit encoded, B*1 in STDF code
typedef char            b6_bit_encoded[6];  // fixed length bit encoded, B*6 in STDF code
typedef char            bn_bit_encoded[];   // variable length bit encoded, B*n in STDF code
// typedef                 vn_data;            // variable data type field, V*n in STDF code
typedef char            dn_data[];          // variable length bit-encoded field, D*n in STDF code
typedef char            n1_integer;         // unsigned integer, data stored as nibble, N*1 in STDF code
//typedef                 kx_u2_integer;      // array of data of type specified, kxU*2 in STDF code

/****************************************************************************
 *  STDF Record Definitions.                                                *
 ****************************************************************************/

//  FAR : File Attributes Record, contains information necessary to determine how to decode STDF data contained in the file.
struct FAR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u1_integer          cpu_type;                   // CPU type that wrote this file, = 1, from Appendix A, CPU Type Codes of STDF Specification
    u1_integer          stdf_ver;                   // STDF version number
};

//  ATR : Audit Trail Record, records any operation that alters the contents of the STDF file.
struct ATR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u4_integer          mod_tim;                    // Date and time of STDF file modification
    char                cmd_line[32];               // Command line of program
};

//  MIR : Master Information Record, contains all global information to be stored for a tested lot of devices.
struct MIR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u4_integer          setup_t;                    // Date and time of job setup
    u4_integer          start_t;                    // Date and time of 1st part tested
    u1_integer          stat_num;                   // Tester station number       (tr_test_head)
    c1_string           mode_cod;                   // Test mode code (A, C, D, E, M, P, Q, 0-9)
    c1_string           rtst_cod;                   // Lot retest code (Y, N, ' ', 0-9)
    c1_string           prot_cod;                   // Data protection code (0-9, A-Z)
    u2_integer          burn_tim;                   // Burn-in time (in minutes)
    c1_string           cmod_cod;                   // Command mode code (0-9, A-Z)
    char                lot_id[32];                 // Lot ID (customer specified)
    char                part_typ[32];               // Part type (or product ID)
    char                node_nam[32];               // Name of node which generated data
    char                tstr_typ[32];               // Tester type string
    char                job_nam[128];               // Job name
    char                job_rev[64];                // Job revision code
    char                sblot_id[32];               // Sublot ID
    char                oper_nam[32];               // Operator name or ID (at setup time)
    char                exec_typ[32];               // Tester executive software type
    char                exec_ver[32];               // Tester exec software version number
    char                test_cod[32];               // Test phase or step code
    char                tst_temp[32];               // Test temperature
    char                user_txt[100];              // Generic user text
    char                aux_file[32];               // Name of auxiliary data file
    char                pkg_typ[32];                // Package type
    char                famly_id[32];               // Product family ID
    char                date_cod[32];               // Date code
    char                facil_id[32];               // Test facility ID
    char                floor_id[32];               // Test floor ID
    char                proc_id[32];                // Fabrication process ID
    char                oper_frq[32];               // Operation frequency or step
    char                spec_nam[32];               // Test specification name
    char                spec_ver[32];               // Test specification version number
    char                flow_id[32];                // Test flow ID
    char                setup_id[32];               // Test setup ID
    char                dsgn_rev[32];               // Device design revision
    char                eng_id[32];                 // Engineering lot ID
    char                rom_cod[32];                // ROM code ID
    char                serl_num[32];               // Tester serial number
    char                supr_nam[32];               // Supervisor name of ID
/*
    u1_integer          cpu_type;                   // CPU type that wrote this file, = 1, from Appendix A, CPU Type Codes of STDF Specification.  Now only in FAR.
    u1_integer          stdf_ver;                   // STDF version number.  Now only in FAR.
    char                hand_id[32];                // Handler or prober ID.  Moved to SDR.
    char                prb_card[32];               // Probe card ID.  Moved to SDR as card_id.
*/
};

//  MRR : Master Results Record.
struct MRR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u4_integer          finish_t;                   // Date and time last part tested
    c1_string           disp_cod;                   // Lot disposition code (0-9, A-Z)
    char                usr_desc[32];               // Lot description supplied by user
    char                exc_desc[32];               // Lot description supplied by exec
/*
    u4_integer          part_cnt;                   // Number of parts tested.  Moved to PCR.
    i4_integer          rtst_cnt;                   // Number of parts re-tested.  Moved to PCR.
    i4_integer          abrt_cnt;                   // Number of aborts during testing.  Moved to PCR.
    i4_integer          good_cnt;                   // Number of good (passed) parts tested.  Moved to PCR.
    i4_integer          func_cnt;                   // Number of functional parts tested.  Moved to PCR.
*/
};

//  PCR : Part Count Record.
struct PCR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u1_integer          head_num;                   // Test head number
    u1_integer          site_num;                   // Test site number
    u4_integer          part_cnt;                   // Number of parts tested
    u4_integer          rtst_cnt;                   // Number of parts re-tested
    u4_integer          abrt_cnt;                   // Number of aborts during testing
    u4_integer          good_cnt;                   // Number of good (passed) parts tested
    u4_integer          func_cnt;                   // Number of functional parts tested
};

//  HBR : Hardware Bin Record.
struct HBR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u1_integer          head_num;                   // Test head number
    u1_integer          site_num;                   // Test site number
    u2_integer          hbin_num;                   // Hardware bin number
    u4_integer          hbin_cnt;                   // Number of parts in bin
    c1_string           hbin_pf;                    // Pass/fail indication (P, F, ' ')
    char                hbin_nam[32];               // Name of hardware bin
};

//  SBR : Software Bin Record.
struct SBR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u1_integer          head_num;                   // Test head number
    u1_integer          site_num;                   // Test site number
    u2_integer          sbin_num;                   // Software bin number
    u4_integer          sbin_cnt;                   // Number of parts in bin
    c1_string           sbin_pf;                    // Pass/fail indication (P, F, ' ')
    char                sbin_nam[32];               // Name of software bin
};

//  PMR : Pin Map Record.
struct PMR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u2_integer          pmr_indx;                   // Unique index associated with pin
    u2_integer          chan_typ;                   // Channel type
    char                chan_nam[32];               // Channel name
    char                phy_nam[32];                // Physical name of pin
    char                log_nam[32];                // Logical name of pin
    u1_integer          head_num;                   // Head number associated with channel
    u1_integer          site_num;                   // Site number associated with channel
};

//  PGR : Pin Group Record.
struct PGR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u2_integer          grp_indx;                   // Unique index associated with pin group
    char                grp_nam[32];                // Name of pin group
    u2_integer          indx_cnt;                   // Count (k) of PMR indexes
    u2_integer          pmr_indx;                   // Array (kx) of indexes for pins in the group
};

/*
//  PLR : Pin List Record.
struct PLR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u2_integer          grp_cnt;                    // Count (k) of pins or pin groups
    kxu2_integer        grp_indx;                   // Array of pin or pin group indexes
    kxu2_integer        grp_mode;                   // Operating mode of pin group
    kxu1_integer        grp_radx;                   // Display radix of pin group
    kxchar              pgm_char[32];               // Program state encoding characters
    kxchar              rtn_char[32];               // Return state encoding characters
    kxchar              pgm_chal[32];               // Program state encoding characters
    kxchar              rtn_chal[32];               // Return state encoding characters
};
*/

//  RDR : Retest Data Record.
struct RDR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u2_integer          num_bins;                   // Number (k) of bins being retested
    u2_integer          rtst_bin;                   // Array (kx) of retest bin numbers
};

//  SDR : Site Description Record.
struct SDR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u1_integer          head_num;                   // Test head number
    u1_integer          site_grp;                   // Site group number
    u1_integer          site_cnt;                   // Number (k) of test sites in site group
    u1_integer          site_num[ev_MaxSite];       // Array of test site numbers (kxU*1)
    char                hand_typ[64];               // Handler or prober type
    char                hand_id[32];                // Handler or prober ID
    char                card_typ[32];               // Probe card type
    char                card_id[32];                // Probe card ID
    char                load_typ[64];               // Load board type
    char                load_id[32];                // Load board ID
    char                dib_typ[32];                // DIB board type
    char                dib_id[32];                 // DIB board ID
    char                cabl_typ[32];               // Interface cable type
    char                cabl_id[32];                // Interface cable ID
    char                cont_typ[32];               // Handler contactor type
    char                cont_id[32];                // Handler contactor ID
    char                lasr_typ[32];               // Laser type
    char                lasr_id[32];                // Laser ID
    char                extr_typ[32];               // Extra equipment type field
    char                extr_id[32];                // Extra equipment ID
};

//  WIR : Wafer Information Record, contains all global information to be stored for a single wafer.
struct WIR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u1_integer          head_num;                   // Test head number
    u1_integer          site_grp;                   // Site group number
    u4_integer          start_t;                    // Date and time of 1st die tested
    char                wafer_id[32];               // Wafer ID, tr_wafer_id from Trillium Test_Setup or OperatorTool/LotInfo
/*
    b1_bit_encoded      pad_byte;                   // Reserved for future use
*/
};

//  WRR : Wafer Results Record.
struct WRR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u1_integer          head_num;                   // Test head number
    u1_integer          site_grp;                   // Site group number
    u4_integer          finish_t;                   // Date and time last device tested
    u4_integer          part_cnt;                   // Number of parts tested
    u4_integer          rtst_cnt;                   // Number of parts re-tested
    u4_integer          abrt_cnt;                   // Number of aborts during testing
    u4_integer          good_cnt;                   // Number of good (passed) parts tested
    u4_integer          func_cnt;                   // Number of functional parts tested
    char                wafer_id[32];               // Wafer ID, tr_wafer_id from Trillium Test_Setup or OperatorTool/LotInfo
    char                fabwf_id[32];               // Fab wafer ID
    char                frame_id[32];               // Wafer frame ID
    char                mask_id[32];                // Wafer mask ID
    char                usr_desc[32];               // Wafer description supplied by user
    char                exc_desc[100];              // Wafer description supplied by exec
/*
    b1_bit_encoded      pad_byte;                   // Reserved for future use
    char                hand_id[32];                // Handler or prober id
    char                prb_card[32];               // Probe card id
*/
};

//  WCR : Wafer Configuration Record.
struct WCR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    r4_float            wafr_siz;                   // Diameter of wafer in wf_units
    r4_float            die_ht;                     // Height of die in wf_units
    r4_float            die_wid;                    // Width of die in wf_units
    u1_integer          wf_units;                   // Units for wafer & die dimensions (0=unknown, 1=inches, 2=centimeters, 3=millimeters, 4=mils)
    c1_string           wf_flat;                    // Orientation of wafer flat (U,D,L,R)
    i2_integer          center_x;                   // X coordinate of center die on wafer
    i2_integer          center_y;                   // Y coordinate of center die on wafer
    c1_string           pos_x;                      // Positive x direction of wafer
    c1_string           pos_y;                      // Positive y direction of wafer
};

//  PIR : Part Information Record, marks the start of each device tested.
struct PIR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u1_integer          head_num;                   // Test head number (tr_test_head)
    u1_integer          site_num;                   // Test site number
/*
    i2_integer          x_coord;                    // (Wafer) X coordinate.  Dropped.
    i2_integer          y_coord;                    // (Wafer) Y coordinate.  Dropped.
    char                part_id[32];                // Part identification.   Dropped.
*/
};

//  PRR : Part Results Record.
struct PRR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u1_integer          head_num;                   // Test head number (tr_test_head)
    u1_integer          site_num;                   // Test site number
    b1_bit_encoded      part_flg;                   // Part information flag
    u2_integer          num_test;                   // Number of tests executed
    u2_integer          hard_bin;                   // Hardware bin number
    u2_integer          soft_bin;                   // Software bin number
    i2_integer          x_coord;                    // (Wafer) X coordinate
    i2_integer          y_coord;                    // (Wafer) Y coordinate
    u4_integer          test_t;                     // Elapsed test time in milliseconds
    char                part_id[32];                // Part identification
    char                part_txt[32];               // Part description text
    char                part_fix[32];               // Part repair information
/*
    b1_bit_encoded      pad_byte;                   // Reserved for future use.  Dropped.
*/
};

//  TSR : Test Synopsis Record.
struct TSR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u1_integer          head_num;                   // Test head number (tr_test_head)
    u1_integer          site_num;                   // Test site number
    c1_string           test_typ;                   // Test type
    u4_integer          test_num;                   // Test number
    u4_integer          exec_cnt;                   // Number of test executions
    u4_integer          fail_cnt;                   // Number of test failures
    u4_integer          alrm_cnt;                   // Number of alarmed tests
    char                test_nam[100];               // Test name
    char                seq_name[32];               // Sequencer (program segment/flow) name
    char                test_lbl[32];               // Test label or text
    b1_bit_encoded      opt_flag;                   // Optional data flag
    r4_float            test_tim;                   // Average test execution time in seconds
    r4_float            test_min;                   // Lowest test result value
    r4_float            test_max;                   // Highest test result value
    r4_float            tst_sums;                   // Sum of test result values
    r4_float            tst_sqrs;                   // Sum of squares of test result values
/*
    b1_bit_encoded      pad_byte;                   // Reserved for future use
    r4_float            tst_mean;                   // Mean of test result values
    r4_float            tst_sdev;                   // Standard deviation of test values
*/
};

//  PTR : Parametric Test Result Record.
struct PTR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u4_integer          test_num;                   // Test number
    u1_integer          head_num;                   // Test head number
    u1_integer          site_num;                   // Test site number
    b1_bit_encoded      test_flg;                   // Test flags (fail, alarm, etc.)
    b1_bit_encoded      parm_flg;                   // Parametric test flags (drift,etc.)
    r4_float            result;                     // Test result
    char                test_txt[100];              // Test description text or label
    char                alarm_id[32];               // Name of alarm
    b1_bit_encoded      opt_flag;                   // Optional data flag
    i1_integer          res_scal;                   // Test results scaling exponent
    i1_integer          llm_scal;                   // Low limit scaling exponent
    i1_integer          hlm_scal;                   // High limit scaling exponent
    r4_float            lo_limit;                   // Low test limit value
    r4_float            hi_limit;                   // High test limit value
    char                units[32];                  // Test units
    char                c_resfmt[32];               // ANSI C result format string
    char                c_llmfmt[32];               // ANSI C low limit format string
    char                c_hlmfmt[32];               // ANSI C high limit format string
    r4_float            lo_spec;                    // Low specification limit value
    r4_float            hi_spec;                    // High specification limit value
/*
    u1_integer          res_ldig;                   // Digits in result left of decimal
    u1_integer          res_rdig;                   // Digits in result right of decimal
    b1_bit_encoded      desc_flg;                   // Data format description flags
    u1_integer          llm_ldig;                   // Digits in low limit left of decimal
    u1_integer          llm_rdig;                   // Digits in low limit right of decimal
    u1_integer          hlm_ldig;                   // Digits in high limit left of decimal
    u1_integer          hlm_rdig;                   // Digits in high limit right of decimal
    char                test_nam[32];               // Test name
    char                seq_name[32];               // Sequencer (program segment) name
*/
};

//  MPR : Multiple-Result Parametric Record.
struct MPR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u4_integer          test_num;                   // Test number
    u1_integer          head_num;                   // Test head number
    u1_integer          site_num;                   // Test site number
    b1_bit_encoded      test_flg;                   // Test flags (fail, alarm, etc.)
    b1_bit_encoded      parm_flg;                   // Parametric test flags (drift,etc.)
    u2_integer          rtn_icnt;                   // Count (j) of PMR indexes
    u2_integer          rslt_cnt;                   // Count (k) of returned results
    n1_integer          rtn_stat;                   // Array (jx) of returned states
    r4_float            rtn_rslt;                   // Array (kx) of returned results
    char                test_txt[100];              // Descriptive text or label
    char                alarm_id[32];               // Name of alarm
    b1_bit_encoded      opt_flag;                   // Optional data flag
    i1_integer          res_scal;                   // Test results scaling exponent
    i1_integer          llm_scal;                   // Low limit scaling exponent
    i1_integer          hlm_scal;                   // High limit scaling exponent
    r4_float            lo_limit;                   // Low test limit value
    r4_float            hi_limit;                   // High test limit value
    r4_float            start_in;                   // Starting input value (condition)
    r4_float            incr_in;                    // Increment of input condition
    u2_integer          rtn_indx;                   // Array (jx) of PMR indexes
    char                units[32];                  // Units of returned results
    char                units_in[32];               // Input condition units
    char                c_resfmt[32];               // ANSI C result format string
    char                c_llmfmt[32];               // ANSI C low limit format string
    char                c_hlmfmt[32];               // ANSI C high limit format string
    r4_float            lo_spec;                    // Low specification limit value
    r4_float            hi_spec;                    // High specification limit value
};

//  FTR : Functional Test Result Record.
struct FTR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u4_integer          test_num;                   // Test number
    u1_integer          head_num;                   // Test head number
    u1_integer          site_num;                   // Test site number
    b1_bit_encoded      test_flg;                   // Test flags (fail, alarm, etc.)
    b1_bit_encoded      opt_flag;                   // Optional data flag
    u4_integer          cycl_cnt;                   // Cycle count of failing vector
    u4_integer          rel_vadr;                   // Relative vector address
    u4_integer          rept_cnt;                   // Repeat count of vector
    u4_integer          num_fail;                   // Number of pins with 1 or more failures
    i4_integer          xfail_ad;                   // X logical device failure address
    i4_integer          yfail_ad;                   // Y logical device failure address
    i2_integer          vect_off;                   // Offset from vector of interest
    u2_integer          rtn_icnt;                   // Count (j) of return data PMR indexes
    u2_integer          pgm_icnt;                   // Count (k) of programmed state indexes
    u2_integer          rtn_indx[512];              // Array of return data PMR indexes (jxU*2)   // enVision value??
    n1_integer          rtn_stat[512];              // Array of returned states (jxN*1)
    u2_integer          pgm_indx[512];              // Array of programmed state indexes (kxU*2)
    n1_integer          pgm_stat[512];              // Array of programmed states (kxN*1)
    char                fail_pin[512];              // Failing pin bitfield
    char                vect_nam[32];               // Vector module pattern name
    char                time_set[32];               // Time set name
    char                op_code[32];                // Vector Op Code
    char                test_txt[100];              // Descriptive text or label
    char                alarm_id[32];               // Name of alarm
    char                prog_txt[32];               // Additional programmed information
    char                rslt_txt[32];               // Additional result information
    u1_integer          patg_num;                   // Pattern generator number
    char                spin_map[512];              // Bit map of enabled comparators
/*
    b1_bit_encoded      desc_flg;                   // Data format description flags
    u4_integer          vect_adr;                   // Vector address of failing vector
    u2_integer          pcp_addr;                   // Pattern generator stop address
    char                fail_pin[32];               // Failing pin bitfield (by tester channel),  16*16=256 pins
    char                vect_dat[32];               // Vector data (sent to device)
    char                dev_dat[32];                // Device data (read from device)
    char                rpin_map[32];               // Pin map of selected pins
    char                test_nam[32];               // Test name
    char                seq_name[32];               // Sequencer (program segment) name
*/
};

//  BPS : Begin Program Section Record, marks beginning of new program section or sequence.
struct BPS_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    char                seq_name[32];               // Program Section (or Sequencer) Name
};

//  EPS : End Program Section Record, marks the end of current program section or sequence.
struct EPS_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
};

//  GDR : Generic Data Record.
struct GDR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u2_integer          fld_cnt;                    // Count of data fields in record
//    vn                  gen_data;                   // Data type code and data for one field
};

//  DTR : Datalog Text Record.
struct DTR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    char                text_dat[32];               // ASCII text string
};

/*
//  PDR : Parametric Test Description Record.
struct PDR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u4_integer          test_num;                   // Test number
    b1_bit_encoded      desc_flg;                   // Data format description flags
    b1_bit_encoded      opt_flag;                   // Optional data flag
    i1_integer          res_scal;                   // Test results scaling exponent
    c7_string           units;                      // Test units
    u1_integer          res_ldig;                   // Digits in result left of decimal
    u1_integer          res_rdig;                   // Digits in result right of decimal
    i1_integer          llm_scal;                   // Test low limit scaling exponent
    i1_integer          hlm_scal;                   // Test high limit scaling exponent
    u1_integer          llm_ldig;                   // Digits in low limit left of decimal
    u1_integer          llm_rdig;                   // Digits in low limit right of decimal
    u1_integer          hlm_ldig;                   // Digits in high limit left of decimal
    u1_integer          hlm_rdig;                   // Digits in high limit right of decimal
    r4_float            lo_limit;                   // Test low limit value
    r4_float            hi_limit;                   // Test high limit value
    char                test_nam[32];               // Test name
    char                seq_name[32];               // Sequencer (program segment) name
};

//  FDR : Functional Test Description Record.
struct FDR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u4_integer          test_num;                   // Test number
    b1_bit_encoded      desc_flg;                   // Data format description flags
    char                test_nam[32];               // Test name
    char                seq_name[32];               // Sequencer (program segment) name
};

//  SHB : Site-Specific Hardware Bin Record.
//  SSB : Site-Specific Software Bin Record.
//  STS : Site-Specific Test Synopsis Record.
//  SCR : Site-Specific Part Count Record.

//  NSCCC : NSC C & C Custom Record.
struct NSCCC_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type

    u2_integer          fld_cnt                     // count of data fields in record
    u1_integer          rec_name_typ                // type of:
    u1_integer          rec_name_len                // length of:
    dc_string_5         rec_name                    // record name, always NSCCC
    u1_integer          rec_ver_typ                 // type of:
    u1_integer          rec_ver                     // record version
    u1_integer          test_temp_typ               // type of:
    integer             test_temp                   // test temperature
    u1_integer          oprn_typ_typ                // type of:
    u1_integer          oprn_typ_len                // length of:
    dc_string_3         oprn_typ                    // operation type (ft, qa, etc.)
    u1_integer          load_brd_typ                // type of:
    u1_integer          load_brd_len                // length of :
    dc_string_32        load_brd                    // loadboard ID
    u1_integer          oprn_code_typ               // type of:
    u1_integer          oprn_code_len               // length of :
    dc_string_2         oprn_code                   // operation code (1a,2a,1b,etc.)
};
*/

/****************************************************************************
 *  STDF Record Declarations.                                               *
 ****************************************************************************/

    FAR_record_t        static FAR_record = {NULL,  0, 10, 1, 4};
    ATR_record_t        static ATR_record = {NULL,  0, 20};
    MIR_record_t        static MIR_record = {NULL,  1, 10};
    MRR_record_t        static MRR_record = {NULL,  1, 20};
    PCR_record_t        static PCR_record = {NULL,  1, 30};
    HBR_record_t        static HBR_record = {NULL,  1, 40};
    SBR_record_t        static SBR_record = {NULL,  1, 50};
    PMR_record_t        static PMR_record = {NULL,  1, 60};
    PGR_record_t        static PGR_record = {NULL,  1, 62};
//    PLR_record_t        PLR_record = {NULL,  1, 63};
    RDR_record_t        static RDR_record = {NULL,  1, 70};
    SDR_record_t        static SDR_record = {NULL,  1, 80};
    WIR_record_t        static WIR_record = {NULL,  2, 10};
    WRR_record_t        static WRR_record = {NULL,  2, 20};
    WCR_record_t        static WCR_record = {NULL,  2, 30};
    PIR_record_t        static PIR_record = {NULL,  5, 10};
    PRR_record_t        static PRR_record = {NULL,  5, 20};
    TSR_record_t        static TSR_record = {NULL, 10, 30};
    PTR_record_t        static PTR_record = {NULL, 15, 10};
    MPR_record_t        static MPR_record = {NULL, 15, 15};
    FTR_record_t        static FTR_record = {NULL, 15, 20};
    BPS_record_t        static BPS_record = {NULL, 20, 10};
    EPS_record_t        static EPS_record = {NULL, 20, 20};
    GDR_record_t        static GDR_record = {NULL, 50, 10};
    DTR_record_t        static DTR_record = {NULL, 50, 30};

//    PDR_record_t        PDR_record = {NULL, 10, 10};
//    FDR_record_t        FDR_record = {NULL, 10, 20};
//    SHB_record_t        SHB_record;
//    SSB_record_t        SSB_record;
//    STS_record_t        STS_record;
//    SCR_record_t        SCR_record;

//    GDR_record_t        NSCCC_record;

/****************************************************************************
 *  Initial STDFV4 Record Enables.                                          *
 ****************************************************************************/

static int FAR_Enable = 1;       // Required in V4
static int ATR_Enable = 0;
static int MIR_Enable = 1;       // Required in V4
static int PCR_Enable = 1;       // Required in V4 (Update STDF Spec, xxx)
static int HBR_Enable = 1;
static int SBR_Enable = 1;
static int PMR_Enable = 1;
static int PGR_Enable = 1;
static int PLR_Enable = 0;
static int RDR_Enable = 1;
static int SDR_Enable = 1;
static int WIR_Enable = 1;
static int WRR_Enable = 1;
static int WCR_Enable = 1;
static int PIR_Enable = 1;
static int PRR_Enable = 1;
static int TSR_Enable = 1;
static int PTR_Enable = 1;
static int MPR_Enable = 1;
static int FTR_Enable = 1;
static int BPS_Enable = 0;
static int EPS_Enable = 0;
static int GDR_Enable = 0;
static int DTR_Enable = 1;
static int MRR_Enable = 1;       // Required in V4


/****************************************************************************
 *  STDFV4 LogObject interface.                                             *
 ****************************************************************************/
#define ArgumentCol      0
#define StringCol        1
#define IntCol           2

#define MIR_JOB_REV      0
#define MIR_TEST_COD     1
#define MIR_TST_TEMP     2
#define MIR_DATE_COD     3
#define MIR_ROM_COD      4

/****************************************************************************
 *  Element class for TSR record hash table.
 ****************************************************************************/

class TSR_record_c : public LL_ENTRY
{
    TEXT *keystr;
    TSR_record_t *rptr;

    public:

    TSR_record_c (TEXT *key, TSR_record_t *record)
       : LL_ENTRY(),
         keystr( NULL ),
         rptr( NULL )
        {
            keystr = strdup(key);
            rptr = record;
        }

    // gnu wants virtual
    virtual ~TSR_record_c()
        {
           if (keystr) free( keystr );  // using strdup, need to use free
        if (rptr)
            delete rptr;
        }

    // compare functions required by LL_ENTRY
    INT compare (const char *str)
        {
        return strcmp (str, keystr);
        }
    INT compare (INT)
        { return 0; }
    INT compare (const LL_ENTRY *)
        { return 0; }
    INT compare (VOID *, WORD )
        { return 0; }

    TEXT *getKey()
        { return keystr; }
    TSR_record_t *getRecord()
        { return rptr; }
};

// This will define the class for the actual hash table...
DEFINE_HASH (TSR_record_c, TSR_record_table);
