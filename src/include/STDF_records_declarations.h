/****************************************************************************
 *  STDF Data Type Codes.                                                   *
 ****************************************************************************/

typedef char            c12_string[12];     // fixed length character string, C*12 in STDF code
typedef char            c1_string[2];       // fixed length character string, C*1 in STDF code
typedef char            c3_string[4];       // fixed length character string, C*3 in STDF code
typedef char            c7_string[8];       // fixed length character string, C*7 in STDF code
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

//  MIR : Master Information Record, contains all global information to be stored for a tested lot of devices.
struct MIR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u1_integer          cpu_type;                   // CPU type that wrote this file, = 1, from Appendix A, CPU Type Codes of STDF Specification
    u1_integer          stdf_ver;                   // STDF version number
    c1_string           mode_cod;                   // Test mode code (P, D, E, M)
    u1_integer          stat_num;                   // Tester station number       (tr_test_head)
    c3_string           test_cod;                   // Test conditions code (FT, QA, etc)
    c1_string           rtst_cod;                   // Lot retest code (Y, N, ' ')
    c1_string           prot_cod;                   // Data protection code
    c1_string           cmod_cod;                   // Command mode code
    u4_integer          setup_t;                    // Date and time of job setup
    u4_integer          start_t;                    // Date and time of 1st part tested
    char                lot_id[32];                 // Lot ID (customer specified) (tr_lot_id from Trillium Test_Setup)
    char                part_typ[32];               // Part type (or product ID)   (tr_device from Trillium Test_Setup)
    char                job_nam[96];                // Job name                    (tr_program_name from Trillium Test_Setup)
    char                oper_nam[32];               // Operator name or ID (at setup time) (tr_operator_id from Trillium Test_Setup)
    char                node_nam[32];               // Name of node which generated data  (Tester node name from /)
    char                tstr_typ[32];               // Tester type string
    char                exec_typ[32];               // Tester exec software type string (rev)
    char                supr_nam[32];               // Supervisor name of ID
    char                hand_id[32];                // Handler or prober ID
    char                sblot_id[32];               // Sublot ID
    char                job_rev[32];                // Job revision code
    char                proc_id[32];                // Fabrication process ID
    char                prb_card[32];               // Probe card ID
};

//  MRR : Master Results Record. 
struct MRR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u4_integer          finish_t;                   // Date and time last part tested
    u4_integer          part_cnt;                   // Number of parts tested
    i4_integer          rtst_cnt;                   // Number of parts re-tested
    i4_integer          abrt_cnt;                   // Number of aborts during testing
    i4_integer          good_cnt;                   // Number of good (passed) parts tested
    i4_integer          func_cnt;                   // Number of functional parts tested
    c1_string           disp_cod;                   // Lot disposition code
    char                usr_desc[32];               // Lot description supplied by user
    char                exc_desc[32];               // Lot description supplied by exec
};

//  HBR : Hardware Bin Record.
struct HBR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u2_integer          hbin_num;                   // Hardware bin number
    u4_integer          hbin_cnt;                   // Number of parts in bin
    char                hbin_nam[32];               // Name of hardware bin
};

//  SBR : Software Bin Record.
struct SBR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u2_integer          sbin_num;                   // Software bin number
    u4_integer          sbin_cnt;                   // Number of parts in bin
    char                sbin_nam[32];               // Name of software bin
};

//  PMR : Pin Map Record.
struct PMR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u2_integer          chan_cnt;                   // Count of channel numbers to follow
    u2_integer          name_cnt;                   // Count of pin_names to follow
    u2_integer          chan_num;                   // Tester channel number
//                          .
//                          .
//                          .
//    cn_string           pin_name;                   // Pin (or pin group) name
    char                pin_name[32];               // Pin (or pin group) name
//                          .
//                          .
//                          .
};

//  WIR : Wafer Information Record, contains all global information to be stored for a single wafer.
struct WIR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u1_integer          head_num;                   // Test head number
    b1_bit_encoded      pad_byte;                   // Reserved for future use
    u4_integer          start_t;                    // Date and time of 1st die tested
    char                wafer_id[32];               // tr_wafer_id from Trillium Test_Setup or OperatorTool/LotInfo
};

//  WRR : Wafer Results Record.
struct WRR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u4_integer          finish_t;                   // Date and time last device tested
    u1_integer          head_num;                   // Test head number
    b1_bit_encoded      pad_byte;                   // Reserved for future use
    u4_integer          part_cnt;                   // Number of parts tested
    i4_integer          rtst_cnt;                   // Number of parts re-tested
    i4_integer          abrt_cnt;                   // Number of aborts during testing
    i4_integer          good_cnt;                   // Number of good (passed) parts tested
    i4_integer          func_cnt;                   // Number of functional parts tested
    char                wafer_id[32];               // tr_wafer_id from Trillium Test_Setup or OperatorTool/LotInfo
    char                hand_id[32];                // Handler or prober id
    char                prb_card[32];               // Probe card id
    char                usr_desc[32];               // Wafer description supplied by user
    char                exc_desc[32];               // Wafer description supplied by exec
};

//  WCR : Wafer Configuration Record.
struct WCR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    r4_float            wafr_siz;                   // Diameter of wafer in wf_units
    r4_float            die_ht;                     // Height of die in wf_units
    r4_float            die_wid;                    // Width of die in wf_units
    u1_integer          wf_units;                   // Units for wafer & die dimensions, 1 = inches, 2 = centimeters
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
    i2_integer          x_coord;                    // (Wafer) X coordinate
    i2_integer          y_coord;                    // (Wafer) Y coordinate
    char                part_id[32];                // Part identification
};

//  PRR : Part Results Record.
struct PRR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u1_integer          head_num;                   // Test head number (tr_test_head)
    u1_integer          site_num;                   // Test site number
    u2_integer          num_test;                   // Number of tests executed
    u2_integer          hard_bin;                   // Hardware bin number
    u2_integer          soft_bin;                   // Software bin number
    b1_bit_encoded      part_flg;                   // Part information flag
    b1_bit_encoded      pad_byte;                   // Reserved for future use
    i2_integer          x_coord;                    // (Wafer) X coordinate
    i2_integer          y_coord;                    // (Wafer) Y coordinate
    char                part_id[32];                // Part identification
    char                part_txt[32];               // Part description text
    char                part_fix[32];               // Part repair information
};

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

//  TSR : Test Synopsis Record.
struct TSR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u4_integer          test_num;                   // Test number
    i4_integer          exec_cnt;                   // Number of test executions
    i4_integer          fail_cnt;                   // Number of test failures
    i4_integer          alrm_cnt;                   // Number of alarmed tests
    b1_bit_encoded      opt_flag;                   // Optional data flag
    b1_bit_encoded      pad_byte;                   // Reserved for future use
    r4_float            test_min;                   // Lowest test result value
    r4_float            test_max;                   // Highest test result value
    r4_float            tst_mean;                   // Mean of test result values
    r4_float            tst_sdev;                   // Standard deviation of test values
    r4_float            tst_sums;                   // Sum of test result values
    r4_float            tst_sqrs;                   // Sum of squares of test result values
    char                test_nam[32];               // Test name
    char                seq_name[32];               // Sequencer (program segment) name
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
    b1_bit_encoded      opt_flag;                   // Optional data flag
    i1_integer          res_scal;                   // Test results scaling exponent
    u1_integer          res_ldig;                   // Digits in result left of decimal
    u1_integer          res_rdig;                   // Digits in result right of decimal
    b1_bit_encoded      desc_flg;                   // Data format description flags
    c7_string           units;                      // Test units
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
    char                test_txt[32];               // Test description text
};
/*  opt_flag is set so that the following fields are invalid, since they are included in the
    PDR_record.  MBayse does not read these records anyway.
*/

//  FTR : Functional Test Result Record.
struct FTR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u4_integer          test_num;                   // Test number
    u1_integer          head_num;                   // Test head number
    u1_integer          site_num;                   // Test site number
    b1_bit_encoded      test_flg;                   // Test flags (fail, alarm, etc.)
    b1_bit_encoded      desc_flg;                   // Data format description flags
    b1_bit_encoded      opt_flag;                   // Optional data flag
    u1_integer          time_set;                   // Timing set number
    u4_integer          vect_adr;                   // Vector address of failing vector
    u4_integer          cycl_cnt;                   // Cycle count of failing vector
    u2_integer          rept_cnt;                   // Repeat count of failing vector
    u2_integer          pcp_addr;                   // Pattern generator stop address
    u4_integer          num_fail;                   // Number of failing bits
    char                fail_pin[32];               // Failing pin bitfield (by tester channel),  16*16=256 pins
    char                vect_dat[32];               // Vector data (sent to device)
    char                dev_dat[32];                // Device data (read from device)
    char                rpin_map[32];               // Pin map of selected pins
    char                test_nam[32];               // Test name
    char                seq_name[32];               // Sequencer (program segment) name
    char                test_txt[32];               // Test description text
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

/*
    SHB : Site-Specific Hardware Bin Record.
    SSB : Site-Specific Software Bin Record.
    STS : Site-Specific Test Synopsis Record.
    SCR : Site-Specific Part Count Record.
*/

//  GDR : Generic Data Record.
struct GDR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    u2_integer          fld_cnt;                    // Count of data fields in record
};

//  DTR : Datalog Text Record. 
struct DTR_record_t {
    u2_integer          rec_len;                    // Bytes of data following header
    u1_integer          rec_typ;                    // Record type
    u1_integer          rec_sub;                    // Record sub-type
    char                text_dat[32];               // ASCII text string
};

/*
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

    FAR_record_t        FAR_record = {0,  0, 10, 1, 3};
    MIR_record_t        MIR_record = {0,  1, 10, 1, 3};
    MRR_record_t        MRR_record = {0,  1, 20};
    HBR_record_t        HBR_record = {0,  1, 40};
    SBR_record_t        SBR_record = {0,  1, 50};
    PMR_record_t        PMR_record = {0,  1, 60};
    WIR_record_t        WIR_record = {0,  2, 10};
    WRR_record_t        WRR_record = {0,  2, 20};
    WCR_record_t        WCR_record = {0,  2, 30};
    PIR_record_t        PIR_record = {0,  5, 10};
    PRR_record_t        PRR_record = {0,  5, 20};
    PDR_record_t        PDR_record = {0, 10, 10};
    FDR_record_t        FDR_record = {0, 10, 20};
    TSR_record_t        TSR_record = {0, 10, 30};
    PTR_record_t        PTR_record = {0, 15, 10};
    FTR_record_t        FTR_record = {0, 15, 20};
    BPS_record_t        BPS_record = {0, 20, 10};
    EPS_record_t        EPS_record = {0, 20, 20};
//    SHB_record_t        SHB_record;
//    SSB_record_t        SSB_record;
//    STS_record_t        STS_record;
//    SCR_record_t        SCR_record;
    GDR_record_t        GDR_record = {0, 50, 10};
    DTR_record_t        DTR_record = {0, 50, 30};

//    GDR_record_t        NSCCC_record;
