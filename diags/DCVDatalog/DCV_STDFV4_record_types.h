#pragma once

#include <cstdint>

/*************************************************************************\
* (c) Copyright 2009-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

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
typedef uint8_t         u1_integer;         // unsigned  8 bit integer, U*1 in STDF code, must use chr() !!!
typedef uint16_t        u2_integer;         // unsigned 16 bit integer, U*2 in STDF code,  0..65535
typedef uint32_t        u4_integer;         // unsigned 31 bit integer, U*4 in STDF code,  0..4294967295
typedef int8_t          i1_integer;         // signed  8 bit integer, I*1 in STDF code
typedef int16_t         i2_integer;         // signed 16 bit integer, I*2 in STDF code
typedef int32_t         i4_integer;         // signed 31 bit integer, I*4 in STDF code
typedef float           r4_float;           // floating point number, R*4 in STDF code
typedef double          r8_float;           // double floating point number, R*8 in STDF code
typedef char            b1_bit_encoded;     // fixed length bit encoded, B*1 in STDF code
typedef char            b6_bit_encoded[6];  // fixed length bit encoded, B*6 in STDF code
typedef char            bn_bit_encoded[MAX_BN_LEN]; // variable length bit encoded, B*n in STDF code
typedef char            dn_data[];          // variable length bit-encoded field, D*n in STDF code
typedef char            n1_integer;         // unsigned integer, data stored as nibble, N*1 in STDF code

#define   PMR_MAX_PIN_SIZE	2048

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

//  FAR : File Attributes Record, contains information necessary to determine how to decode STDF data contained in the file.
struct FAR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u1_integer          cpu_type;                   // CPU type that wrote this file, = 1, from Appendix A, CPU Type Codes of STDF Specification
    u1_integer          stdf_ver;                   // STDF version number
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

//  PIR : Part Information Record, marks the start of each device tested.
struct PIR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u1_integer          head_num;                   // Test head number (tr_test_head)
    u1_integer          site_num;                   // Test site number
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

