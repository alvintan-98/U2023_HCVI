#ifndef STDFV4_RECORD_TYPES_HXX
#define STDFV4_RECORD_TYPES_HXX

#include <evx_include/tester_resource.h>  // For EV_NUM_LOGIC_PINS definition

// Formerly STDFV4_records_declarations.hxx.  Renamed so old version could be
// maintained for backwards compatibility with user-defined datalog methods.

// 20091029 Lew Mullen
//   Changed size of SDR_record_t.site_num[]
//   from ev_MaxSite (= 16) to 255,
//   to allow the DCV datalogger to put slot numbers (0-229) into the site field.
//   An SDR is required and cannot have missing sites, because Examinator 6.1
//   crashes during site analysis in those cases.
//   For non-DCV, only the first ev_MaxSite (16) elements are used

//   Note that SDR.site_cnt is a u1_integer, therefore
//   the max number of sites is 255 (0-254) not 256 (0-255).
//   This is an STDF4 restriction, not a DCV or Envision issue.
const int STDF_LASTSITE = 254;              // Highest possible site_num (site_cnt - 1)

/****************************************************************************
 *  STDF Data Type Codes.                                                   *
 ****************************************************************************/
const int MAX_CN_LEN = 255;                 // Type C*n string length limit
const int MAX_BN_LEN = 255;                 // Type B*n string length limit

typedef char            c12_string[12];     // fixed length character string, C*12 in STDF code
typedef char            c1_string;          // fixed length character string, C*1 in STDF code
typedef char            c3_string[3];       // fixed length character string, C*3 in STDF code
typedef char            c7_string[7];       // fixed length character string, C*7 in STDF code
typedef char            cn_string[MAX_CN_LEN+1];    // variable length character string, C*n in STDF code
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
typedef char            bn_bit_encoded[MAX_BN_LEN]; // variable length bit encoded, B*n in STDF code
// typedef                 vn_data;            // variable data type field, V*n in STDF code
typedef char            dn_data[];          // variable length bit-encoded field, D*n in STDF code
typedef char            n1_integer;         // unsigned integer, data stored as nibble, N*1 in STDF code
//typedef                 kx_u2_integer;      // array of data of type specified, kxU*2 in STDF code

#define LTX_FLAG_LEN 2                      // Size of test_flg bitfield for LTX record types
                                            // To ensure proper data alignment in the STDF
                                            // Generic Data Record, LTX_FLAG_LEN should be an
                                            // even integer.
#define DFLT_TEST_TXT_DELIMITER "/"         // Used to separate elements of PTR/MPR/FTR TEST_TXT field.

#define  FTR_TXT_DELIMITER "\t"             // Used to separate various items stuffed in 
                                            //FTR RSLT_TXT and PROG_TXT fields...

// Standard STDF missing/invalid data flags...
#define   NOCOORD        -32768
#define   NOSWBIN         65535
#define   NOPARTCNT       0xFFFFFFFF //4294967295
#define   PMR_MAX_PIN_SIZE	(EV_NUM_LOGIC_PINS * 4)

// Various STDF flag definitions...
enum PTR_TestFlagBit {
    TEST_FAILED       = 128,
    NO_PASS_FAIL      =  64,
    TEST_ABORTED      =  32,
    TEST_NOT_EXECUTED =  16,
    TIMEOUT_OCCURRED  =   8,
    RESULT_UNRELIABLE =   4,
    RESULT_INVALID    =   2,
    ALARM_DETECTED    =   1
};

enum PTR_ParmFlagBit {
    MEAS_EQ_HI_LIMIT  = 128,
    MEAS_EQ_LO_LIMIT  =  64,
    PASS_ALT_LIMITS   =  32,
    MEAS_LT_LO_LIMIT  =  16,
    MEAS_GT_HI_LIMIT  =   8,
    OSC_DETECT        =   4,
    DRIFT_ERROR       =   2,
    SCALE_ERROR       =   1
};

enum PTR_OptFlagBit {
    NO_HI_LIMIT        = 128,
    NO_LO_LIMIT        =  64,
    NO_HI_SPEC_LIMIT   =   8,
    NO_LO_SPEC_LIMIT   =   4,
    PTR_RESERVED_BIT_1  =  2
};

enum FTR_OptFlagBit {
    FTR_RESERVED_BIT_7 = 128,
    FTR_RESERVED_BIT_6 =  64,
    VECT_OFF_INVALID   =  32,
    XYFAIL_AD_INVALID  =  16,
    NUM_FAIL_INVALID   =   8,
    REPT_CNT_INVALID   =   4,
    REL_VADR_INVALID   =   2,
    CYCL_CNT_INVALID   =   1
};

enum TSR_OptFlagBit {
    TSR_RESERVED_BIT_7= 128,
    TSR_RESERVED_BIT_6=  64,
    TST_SQRS_INVALID  =  32,
    TST_SUMS_INVALID  =  16,
    TSR_RESERVED_BIT_3=   8,
    TEST_TIM_INVALID  =   4,
    TEST_MAX_INVALID  =   2,
    TEST_MIN_INVALID  =   1
};

/****************************************************************************
 *  Data type codes for STDF Generic Data Record (GDR) GEN_DATA fields.
 ****************************************************************************/

enum GDR_data_type {
    GD_B0     = 0,      // STDF type B*0 (Special pad field (length = 0)
    GD_U1     = 1,      // One byte unsigned integer
    GD_U2     = 2,      // Two byte unsigned integer
    GD_U4     = 3,      // Four byte unsigned integer
    GD_I1     = 4,      // One byte signed integer
    GD_I2     = 5,      // Two byte signed integer
    GD_I4     = 6,      // Four byte signed integer
    GD_R4     = 7,      // Four byte floating point number
    GD_R8     = 8,      // Eight byte floating point number
    GD_Cn     = 10,     // Variable length string, length in byte 1 (max length 255)
    GD_Bn     = 11,     // Variable length binary data string (length in bytes in byte 1)
    GD_Dn     = 12,     // Variable length bitfield (first two bytes = length in bits
    GD_N1     = 13      // Unsigned 4-bit nibble
};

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
    cn_string           cmd_line;                   // Command line of program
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
    cn_string           lot_id;                     // Lot ID (customer specified)
    cn_string           part_typ;                   // Part type (or product ID)
    cn_string           node_nam;                   // Name of node which generated data
    cn_string           tstr_typ;                   // Tester type string
    cn_string           job_nam;                    // Job name
    cn_string           job_rev;                    // Job revision code
    cn_string           sblot_id;                   // Sublot ID
    cn_string           oper_nam;                   // Operator name or ID (at setup time)
    cn_string           exec_typ;                   // Tester executive software type
    cn_string           exec_ver;                   // Tester exec software version number
    cn_string           test_cod;                   // Test phase or step code
    cn_string           tst_temp;                   // Test temperature
    cn_string           user_txt;                   // Generic user text
    cn_string           aux_file;                   // Name of auxiliary data file
    cn_string           pkg_typ;                    // Package type
    cn_string           famly_id;                   // Product family ID
    cn_string           date_cod;                   // Date code
    cn_string           facil_id;                   // Test facility ID
    cn_string           floor_id;                   // Test floor ID
    cn_string           proc_id;                    // Fabrication process ID
    cn_string           oper_frq;                   // Operation frequency or step
    cn_string           spec_nam;                   // Test specification name
    cn_string           spec_ver;                   // Test specification version number
    cn_string           flow_id;                    // Test flow ID
    cn_string           setup_id;                   // Test setup ID
    cn_string           dsgn_rev;                   // Device design revision
    cn_string           eng_id;                     // Engineering lot ID
    cn_string           rom_cod;                    // ROM code ID
    cn_string           serl_num;                   // Tester serial number
    cn_string           supr_nam;                   // Supervisor name of ID
/*
    u1_integer          cpu_type;                   // CPU type that wrote this file, = 1, from Appendix A, CPU Type Codes of STDF Specification.  Now only in FAR.
    u1_integer          stdf_ver;                   // STDF version number.  Now only in FAR.
    cn_string           hand_id;                    // Handler or prober ID.  Moved to SDR.
    cn_string           prb_card;                   // Probe card ID.  Moved to SDR as card_id.
*/
};

//  MRR : Master Results Record.
struct MRR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u4_integer          finish_t;                   // Date and time last part tested
    c1_string           disp_cod;                   // Lot disposition code (0-9, A-Z)
    cn_string           usr_desc;                   // Lot description supplied by user
    cn_string           exc_desc;                   // Lot description supplied by exec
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
    cn_string           hbin_nam;                   // Name of hardware bin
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
    cn_string           sbin_nam;                   // Name of software bin
};

//  PMR : Pin Map Record.
struct PMR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u2_integer          pmr_indx;                   // Unique index associated with pin
    u2_integer          chan_typ;                   // Channel type
    cn_string           chan_nam;                   // Channel name
    cn_string           phy_nam;                    // Physical name of pin
    cn_string           log_nam;                    // Logical name of pin
    u1_integer          head_num;                   // Head number associated with channel
    u1_integer          site_num;                   // Site number associated with channel
};

//  PGR : Pin Group Record.
struct PGR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u2_integer          grp_indx;                   // Unique index associated with pin group
    cn_string           grp_nam;                    // Name of pin group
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
    u1_integer          site_num[STDF_LASTSITE+1];  // Array of test site numbers (kxU*1)
    cn_string           hand_typ;                   // Handler or prober type
    cn_string           hand_id;                    // Handler or prober ID
    cn_string           card_typ;                   // Probe card type
    cn_string           card_id;                    // Probe card ID
    cn_string           load_typ;                   // Load board type
    cn_string           load_id;                    // Load board ID
    cn_string           dib_typ;                    // DIB board type
    cn_string           dib_id;                     // DIB board ID
    cn_string           cabl_typ;                   // Interface cable type
    cn_string           cabl_id;                    // Interface cable ID
    cn_string           cont_typ;                   // Handler contactor type
    cn_string           cont_id;                    // Handler contactor ID
    cn_string           lasr_typ;                   // Laser type
    cn_string           lasr_id;                    // Laser ID
    cn_string           extr_typ;                   // Extra equipment type field
    cn_string           extr_id;                    // Extra equipment ID
};

//  WIR : Wafer Information Record, contains all global information to be stored for a single wafer.
struct WIR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u1_integer          head_num;                   // Test head number
    u1_integer          site_grp;                   // Site group number
    u4_integer          start_t;                    // Date and time of 1st die tested
    cn_string           wafer_id;                   // Wafer ID, tr_wafer_id from Trillium Test_Setup or OperatorTool/LotInfo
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
    cn_string           wafer_id;                   // Wafer ID, tr_wafer_id from Trillium Test_Setup or OperatorTool/LotInfo
    cn_string           fabwf_id;                   // Fab wafer ID
    cn_string           frame_id;                   // Wafer frame ID
    cn_string           mask_id;                    // Wafer mask ID
    cn_string           usr_desc;                   // Wafer description supplied by user
    cn_string           exc_desc;                   // Wafer description supplied by exec
/*
    b1_bit_encoded      pad_byte;                   // Reserved for future use
    cn_string           hand_id;                    // Handler or prober id
    cn_string           prb_card;                   // Probe card id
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
    cn_string           part_id;                    // Part identification.   Dropped.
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
    cn_string           part_id;                    // Part identification
    cn_string           part_txt;                   // Part description text
    bn_bit_encoded      part_fix;                   // Part repair information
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
    cn_string           test_nam;                   // Test name
    cn_string           seq_name;                   // Sequencer (program segment/flow) name
    cn_string           test_lbl;                   // Test label or text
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
    cn_string           test_txt;                   // Test description text or label
    cn_string           alarm_id;                   // Name of alarm
    b1_bit_encoded      opt_flag;                   // Optional data flag
    i1_integer          res_scal;                   // Test results scaling exponent
    i1_integer          llm_scal;                   // Low limit scaling exponent
    i1_integer          hlm_scal;                   // High limit scaling exponent
    r4_float            lo_limit;                   // Low test limit value
    r4_float            hi_limit;                   // High test limit value
    cn_string           units;                      // Test units
    cn_string           c_resfmt;                   // ANSI C result format string
    cn_string           c_llmfmt;                   // ANSI C low limit format string
    cn_string           c_hlmfmt;                   // ANSI C high limit format string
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
    cn_string           test_nam;                   // Test name
    cn_string           seq_name;                   // Sequencer (program segment) name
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
    cn_string           test_txt;                   // Descriptive text or label
    cn_string           alarm_id;                   // Name of alarm
    b1_bit_encoded      opt_flag;                   // Optional data flag
    i1_integer          res_scal;                   // Test results scaling exponent
    i1_integer          llm_scal;                   // Low limit scaling exponent
    i1_integer          hlm_scal;                   // High limit scaling exponent
    r4_float            lo_limit;                   // Low test limit value
    r4_float            hi_limit;                   // High test limit value
    r4_float            start_in;                   // Starting input value (condition)
    r4_float            incr_in;                    // Increment of input condition
    u2_integer          rtn_indx;                   // Array (jx) of PMR indexes
    cn_string           units;                      // Units of returned results
    cn_string           units_in;                   // Input condition units
    cn_string           c_resfmt;                   // ANSI C result format string
    cn_string           c_llmfmt;                   // ANSI C low limit format string
    cn_string           c_hlmfmt;                   // ANSI C high limit format string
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
    u2_integer          rtn_indx[EV_NUM_LOGIC_PINS + 1];   // Array of return data PMR indexes (jxU*2)
    n1_integer          rtn_stat[EV_NUM_LOGIC_PINS/2 + 1]; // Array of returned states (jxN*1)
    u2_integer          pgm_indx[EV_NUM_LOGIC_PINS + 1];   // Array of programmed state indexes (kxU*2)
    n1_integer          pgm_stat[EV_NUM_LOGIC_PINS/2 + 1]; // Array of programmed states (kxN*1)
    char                fail_pin[EV_NUM_LOGIC_PINS/8 + 1]; // Failing pin bitfield
    cn_string           vect_nam;                   // Vector module pattern name
    cn_string           time_set;                   // Time set name
    cn_string           op_code;                    // Vector Op Code
    cn_string           test_txt;                   // Descriptive text or label
    cn_string           alarm_id;                   // Name of alarm
    cn_string           prog_txt;	                // Additional programmed information
    cn_string           rslt_txt;	                // Additional result information
    u1_integer          patg_num;                   // Pattern generator number
    char                spin_map[EV_NUM_LOGIC_PINS];       // Bit map of enabled comparators
/*
    b1_bit_encoded      desc_flg;                   // Data format description flags
    u4_integer          vect_adr;                   // Vector address of failing vector
    u2_integer          pcp_addr;                   // Pattern generator stop address
    char                fail_pin[32];               // Failing pin bitfield (by tester channel),  16*16=256 pins
    char                vect_dat[32];               // Vector data (sent to device)
    char                dev_dat[32];                // Device data (read from device)
    char                rpin_map[32];               // Pin map of selected pins
    cn_string           test_nam;                   // Test name
    cn_string           seq_name;                   // Sequencer (program segment) name
*/
};

//  BPS : Begin Program Section Record, marks beginning of new program section or sequence.
struct BPS_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    cn_string           seq_name;                   // Program Section (or Sequencer) Name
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
    cn_string           text_dat;                   // ASCII text string
};


/****************************************************************************
 *  LTX-specific STDF Generic Data Record Definitions.                                                *
 ****************************************************************************/

//  PSR : Pin state record - used to store the enVision pin state character strings
//  ("data_A" and "data_B") for functional tests
struct PSR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u2_integer          fld_cnt;                    // Total count of data fields in the record

    // LTX header fields...
    u1_integer          ltx_typ;                    // LTX record type
    u1_integer          ltx_sub;                    // LTX record sub-type

    // Data fields...
    u4_integer          test_num;                   // Test number
    u1_integer          head_num;                   // Test head number
    u1_integer          site_num;                   // Test site number
    char                test_flg[LTX_FLAG_LEN];     // Test flag bitfield (for future use)
    u2_integer          pin_cnt;                    // Number of pins datalogged for this test

    // (Internally we'll store the data_a and data_b fields in a single dynamically
    // allocated char array.  It will be up to the binary datalogger to break this string up
    // into one or more fields, each with maximum length of 255 characters...
    u2_integer          datA_cnt;                   // Number of DATA_A fields to follow...
    u2_integer          datB_cnt;                   // Number of DATA_B fields to follow...
    char               *data_a;                     // Data A pin state character array
    char               *data_b;                     // Data B pin state character array

    cn_string           prog_txt;                   // Additional programmed info (for future use)
    cn_string           rslt_txt;                   // Additional result info (for future use)
};

//  FSR : Functional segment record - used to store information for individual segments in
//  multiple domain pattern tests.
struct FSR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u2_integer          fld_cnt;                    // Total count of data fields in the record

    // LTX header fields...
    u1_integer          ltx_typ;                    // LTX record type
    u1_integer          ltx_sub;                    // LTX record sub-type

    // Data fields.
    u4_integer          test_num;                   // Test number
    u1_integer          head_num;                   // Test head number
    u1_integer          site_num;                   // Test site number
    char                test_flg[LTX_FLAG_LEN];     // Test flag bitfield (for future use)
    u2_integer          seg_num;                    // Segment number
    u4_integer          cycl_cnt;                   // Cycle count for this vector segment
    u4_integer          inhb_cnt;                   // Inhibit count for this vector segment
    u2_integer          pin_off;                    // This segment's offset into the test's
    u2_integer          pin_cnt;                    // The number of pins datalogged for this segment
    u2_integer          num_fail;                   // The number of failing pins in this segment
    cn_string           seg_name;                   // Segment name
    cn_string           cpm_addr;                   // CPM address
    cn_string           dpm_addr;                   // DPM address
    cn_string           cpm_evoa;                   // CPM EVO address
    cn_string           dpm_evoa;                   // DPM EVO address
    cn_string           prog_txt;                   // Additional programmed info (for future use)
    cn_string           rslt_txt;                   // Additional result info (for future use)
};


/****************************************************************************
 *  STDF Record Declarations,                                               *
 *  Initial STDFV4 Record Enables:                                          *
 *                                                                          *
 *    The static record structs and boolean enable flags formerly defined   *
 *    here have been moved into the STDF_formatter classes.                 *
 *    See STDFV4_formatter_classes.hxx.                                     *
 ****************************************************************************/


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

#endif
