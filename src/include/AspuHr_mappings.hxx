/*****************************************************************************************

  Module : AspuHr_mappings.hxx
  Purpose: Db, Times, and binary value mappings for ASPU-HR card.
  Version: 1.0 - January 17, 1996.
  

 *****************************************************************************************/
#ifndef _ASPUHR_MAPPINGS_HXX_
#define _ASPUHR_MAPPINGS_HXX_

#include "mtplib/evx_typedefs.hxx"

#define MAX_SGAIN_SETTING 36
#define MAX_MGAIN_SETTING 36

/* Source Side Relay identifiers for use with SCON*/

const int32  S_SH_OFF           = 0x4000   ;  // Disconnect Sample and Hold
const int32  S_SH_ON            = 0xC000   ;  // Connect Sample and Hold

const int32  S_TH_GND           = 0x1000   ;  // Select TH GND not Sense Low
const int32  S_SENSE_LOW        = 0x3000   ;  // Select Sense Low not TH GND

const int32  S_RANGE_1          = 0x0200   ;  // Select Range +- 0.0169V
const int32  S_RANGE_2          = 0x0600   ;  // Select Range +- 0.0675V
const int32  S_RANGE_3          = 0x0A00   ;  // Select Range +- 0.27V
const int32  S_RANGE_4          = 0x0E00   ;  // Select Range +- 1.08V

const int32  S_CAL_OFF          = 0x0040   ;  // Disconnect both Measure High and
                                              // low from Calibrator
const int32  S_HIGH_CAL_ON      = 0x0140   ;  // Connect only the Measure High to
                                              // the Calibrator.
const int32  S_LOW_CAL_ON       = 0x00C0   ;  // Connect only the Measure Low to
                                              // the Calibrator.

const int32  S_SENSE_OFF        = 0x0010   ;  // Disconnect the Sense output from a
                                              // pogo pin
const int32  S_SENSE_ON         = 0x0030   ;  // Connect the Sense output to a
                                              // pogo pin

const int32  S_LOW_OFF          = 0x0004   ;  // Disconnect Source Low from a pogo pin
const int32  S_LOW_ON           = 0x000C   ;  // Connect Source Low to a pogo pin

const int32  S_HIGH_OFF         = 0x0001   ;  // Disconnect Source High from a
                                              // pogo pin
const int32  S_HIGH_ON          = 0x0003   ;  // Connect Source High to a pogo pin

/* Measure Side Relay identifiers for use with MCON*/

const int32 M_OFFSET_S_HIGH_OFF = 0x4000   ;  // Disconnect Measure Offset from Source High output
const int32 M_OFFSET_S_HIGH_ON  = 0x6000   ;  // Connect Measure Offset to Source High output

const int32 M_TH_REF_GND_OFF    = 0x1000   ;  // Connect TH Ref GND  (0)
const int32 M_TH_REF_GND_ON     = 0x0000   ;  // Disconnect from TH Ref GND

const int32 M_TH_GND_ON         = 0x0400   ;  // Connect TH GND
const int32 M_TH_GND_OFF        = 0x0C00   ;  // Disconnect from TH GND

const int32 M_LOW_S_LOW         = 0x0180   ;  // Connect Measure Low input to Source Low Output
const int32 M_LOW_GND           = 0x0280   ;  // Connect Measure Low input to selected GND

const int32 M_NO_CONNECT        = 0x0010   ;  // Measure High has no connections. 
const int32 M_HIGH_S_HIGH       = 0x0030   ;  // Connect Measure High input to Source
                                              // High Output not to GND
const int32 M_HIGH_GND          = 0x0050   ;  // Connect Measure High to the
                                              // selected GND not to Source High.

const int32 M_HIGH_POGO_OFF     = 0x0001   ;  // Disconnect Measure High input from a pogo pin
const int32 M_HIGH_POGO_ON      = 0x0003   ;  // Connect Measure High input to a pogo pin           

const int32 M_LOW_POGO_OFF      = 0x0004   ;  // Disconnect Measure Low input from a pogo pin
const int32 M_LOW_POGO_ON       = 0x000C   ;  // Connect Measure Low input to a pogo pin


// The following are ASPU-HR FPROG register functional bit constants.
// One option from each field must be all "ored" together. There are no write protect bits.
//   FIELD: Filter programming data bits:
//            This field is from bit 0 through 9 (0x03ff) and represents the filter cutoff frequency.
//            The frequency span supported by the filter goes from 1.0Khz to 1.042Mhz in two
//            ranges. The low range is used for frequencies from 1.0Khz through 52.1Khz and
//            has a resolution of 100Hz. The upper range goes from 53.0Khz through 1042.oKhz
//            and has a resolution of 2.0Khz. Use the following formulas to program this field:
//            low range:  (frequency -  1000) /  100.0 | 0x0000;  //  1000 < frequency <   52100.
//            high range: (frequency - 20000) / 2000.0 | 0x0200;  // 53000 < frequency < 1042000.
//   FIELD: Filter connect code:
const int32 FPROG_DISCONNECT           = 0x0000    ;    // Disconnect filter from both source and measure.
const int32 FPROG_BYPASS               = 0x0400    ;    // Bypass filter on both source and measure.
const int32 FPROG_SOURCE               = 0x0800    ; // Connect filter to source, bypass measure.
const int32 FPROG_MEASURE              = 0x0C00    ; // Connect filter to measure, bypass source.

//   FIELD: CMR resource connection to source:
const int32 FPROG_DISCONN_CMR_SOURCE   = 0x0000    ; // Disconnect CMR resource from source.
const int32 FPROG_CONNECT_CMR_SOURCE   = 0x1000    ; // Connect CMR resource to source.

//   FIELD: CMR resource connection to measure:
const int32 FPROG_DISCONN_CMR_MEASURE  = 0x0000    ; // Disconnect CMR resource from measure.
const int32 FPROG_CONNECT_CMR_MEASURE  = 0x2000    ; // Connect CMR resource to measure.

//   Constants for entire FPROG register: These are used as is. No oring is required.
const int32 FPROG_RESET	= FPROG_DISCONNECT | FPROG_DISCONN_CMR_SOURCE | FPROG_DISCONN_CMR_MEASURE ;
			// Reset for FPROG.

// ***********************************************************************
//          ANY CHANGES MADE TO THE FOLLOWING MUST ALSO BE MADE
//          TO THE CORRESPONDING TIMES SECTION BELOW.
// **********************************************************************

// **********************************************************************
// *********************  Settings in dBs  ******************************
// **********************************************************************

// The following are ASPU-HR MGAIN register functional bit constants.
// One option from each field must be all "ored" together. There are no write
// protect bits.

//   FIELD: Stage 1 gain:
#define mgain_stage1_pos_000db      0x0000 // Stage 1 selects   0.0db.
#define mgain_stage1_pos_060db      0x0001 // Stage 1 selects + 6.0db.
//   FIELD: Stage 2 gain:
#define mgain_stage2_pos_180db      0x0000 // Stage 2 selects +18.0db.
#define mgain_stage2_neg_060db      0x0002 // Stage 2 selects - 6.0db.
//   FIELD: Stage 3 gain:
#define mgain_stage3_pos_120db      0x0000 // Stage 3 selects +12.0db.
#define mgain_stage3_pos_000db      0x0004 // Stage 3 selects   0.0db.
#define mgain_stage3_pos_180db      0x0008 // Stage 3 selects +18.0db.
#define mgain_stage3_pos_060db      0x000c // Stage 3 selects + 6.0db.
//   FIELD: Stage 4 gain:
#define mgain_stage4_pos_015db      0x0000 // Stage 4 selects + 1.5db.
#define mgain_stage4_pos_045db      0x0010 // Stage 4 selects + 4.5db.
#define mgain_stage4_pos_000db      0x0020 // Stage 4 selects + 0.0db.
#define mgain_stage4_pos_030db      0x0030 // Stage 4 selects + 3.0db.
//   Constants for entire MGAIN register: These are used as is. No oring is required.
#define mgain_neg_060db             mgain_stage1_pos_000db | mgain_stage2_neg_060db | mgain_stage3_pos_000db | mgain_stage4_pos_000db
#define mgain_neg_045db             mgain_stage1_pos_000db | mgain_stage2_neg_060db | mgain_stage3_pos_000db | mgain_stage4_pos_015db
#define mgain_neg_030db             mgain_stage1_pos_000db | mgain_stage2_neg_060db | mgain_stage3_pos_000db | mgain_stage4_pos_030db
#define mgain_neg_015db             mgain_stage1_pos_000db | mgain_stage2_neg_060db | mgain_stage3_pos_000db | mgain_stage4_pos_045db
#define mgain_pos_000db             mgain_stage1_pos_000db | mgain_stage2_neg_060db | mgain_stage3_pos_060db | mgain_stage4_pos_000db
#define mgain_pos_015db             mgain_stage1_pos_000db | mgain_stage2_neg_060db | mgain_stage3_pos_060db | mgain_stage4_pos_015db
#define mgain_pos_030db             mgain_stage1_pos_000db | mgain_stage2_neg_060db | mgain_stage3_pos_060db | mgain_stage4_pos_030db
#define mgain_pos_045db             mgain_stage1_pos_000db | mgain_stage2_neg_060db | mgain_stage3_pos_060db | mgain_stage4_pos_045db
#define mgain_pos_060db             mgain_stage1_pos_000db | mgain_stage2_neg_060db | mgain_stage3_pos_120db | mgain_stage4_pos_000db
#define mgain_pos_075db             mgain_stage1_pos_000db | mgain_stage2_neg_060db | mgain_stage3_pos_120db | mgain_stage4_pos_015db
#define mgain_pos_090db             mgain_stage1_pos_000db | mgain_stage2_neg_060db | mgain_stage3_pos_120db | mgain_stage4_pos_030db
#define mgain_pos_105db             mgain_stage1_pos_000db | mgain_stage2_neg_060db | mgain_stage3_pos_120db | mgain_stage4_pos_045db
#define mgain_pos_120db             mgain_stage1_pos_000db | mgain_stage2_neg_060db | mgain_stage3_pos_180db | mgain_stage4_pos_000db
#define mgain_pos_135db             mgain_stage1_pos_000db | mgain_stage2_neg_060db | mgain_stage3_pos_180db | mgain_stage4_pos_015db
#define mgain_pos_150db             mgain_stage1_pos_000db | mgain_stage2_neg_060db | mgain_stage3_pos_180db | mgain_stage4_pos_030db
#define mgain_pos_165db             mgain_stage1_pos_000db | mgain_stage2_neg_060db | mgain_stage3_pos_180db | mgain_stage4_pos_045db
#define mgain_pos_180db             mgain_stage1_pos_000db | mgain_stage2_pos_180db | mgain_stage3_pos_000db | mgain_stage4_pos_000db
#define mgain_pos_195db             mgain_stage1_pos_000db | mgain_stage2_pos_180db | mgain_stage3_pos_000db | mgain_stage4_pos_015db
#define mgain_pos_210db             mgain_stage1_pos_000db | mgain_stage2_pos_180db | mgain_stage3_pos_000db | mgain_stage4_pos_030db
#define mgain_pos_225db             mgain_stage1_pos_000db | mgain_stage2_pos_180db | mgain_stage3_pos_000db | mgain_stage4_pos_045db
#define mgain_pos_240db             mgain_stage1_pos_000db | mgain_stage2_pos_180db | mgain_stage3_pos_060db | mgain_stage4_pos_000db
#define mgain_pos_255db             mgain_stage1_pos_000db | mgain_stage2_pos_180db | mgain_stage3_pos_060db | mgain_stage4_pos_015db
#define mgain_pos_270db             mgain_stage1_pos_000db | mgain_stage2_pos_180db | mgain_stage3_pos_060db | mgain_stage4_pos_030db
#define mgain_pos_285db             mgain_stage1_pos_000db | mgain_stage2_pos_180db | mgain_stage3_pos_060db | mgain_stage4_pos_045db
#define mgain_pos_300db             mgain_stage1_pos_000db | mgain_stage2_pos_180db | mgain_stage3_pos_120db | mgain_stage4_pos_000db
#define mgain_pos_315db             mgain_stage1_pos_000db | mgain_stage2_pos_180db | mgain_stage3_pos_120db | mgain_stage4_pos_015db
#define mgain_pos_330db             mgain_stage1_pos_000db | mgain_stage2_pos_180db | mgain_stage3_pos_120db | mgain_stage4_pos_030db
#define mgain_pos_345db             mgain_stage1_pos_000db | mgain_stage2_pos_180db | mgain_stage3_pos_120db | mgain_stage4_pos_045db
#define mgain_pos_360db             mgain_stage1_pos_000db | mgain_stage2_pos_180db | mgain_stage3_pos_180db | mgain_stage4_pos_000db
#define mgain_pos_375db             mgain_stage1_pos_000db | mgain_stage2_pos_180db | mgain_stage3_pos_180db | mgain_stage4_pos_015db
#define mgain_pos_390db             mgain_stage1_pos_000db | mgain_stage2_pos_180db | mgain_stage3_pos_180db | mgain_stage4_pos_030db
#define mgain_pos_405db             mgain_stage1_pos_000db | mgain_stage2_pos_180db | mgain_stage3_pos_180db | mgain_stage4_pos_045db
#define mgain_pos_420db             mgain_stage1_pos_060db | mgain_stage2_pos_180db | mgain_stage3_pos_180db | mgain_stage4_pos_000db
#define mgain_pos_435db             mgain_stage1_pos_060db | mgain_stage2_pos_180db | mgain_stage3_pos_180db | mgain_stage4_pos_015db
#define mgain_pos_450db             mgain_stage1_pos_060db | mgain_stage2_pos_180db | mgain_stage3_pos_180db | mgain_stage4_pos_030db
#define mgain_pos_465db             mgain_stage1_pos_060db | mgain_stage2_pos_180db | mgain_stage3_pos_180db | mgain_stage4_pos_045db
#define mgain_reset  mgain_pos_315db  // Reset for mgain.

// ***********************************************************************
//          ANY CHANGES MADE TO THE FOLLOWING MUST ALSO BE MADE
//          TO THE CORRESPONDING DBs SECTION ABOVE.
// ***********************************************************************

// **********************************************************************
// *********************  Settings in times  ****************************
// **********************************************************************

// The following are ASPU-HR MGAIN register functional bit constants.
// One option from each field must be all multiplied together. There are no write
// protect bits.

//   FIELD: Stage 1 gain:
#define MGAIN_STAGE1_POS_0      1.000000     // Stage 1 selects   0.0db.
#define MGAIN_STAGE1_POS_1      1.995262     // Stage 1 selects + 6.0db.
//   FIELD: Stage 2 gain:
#define MGAIN_STAGE2_POS_0      7.943282     // Stage 2 selects +18.0db.
#define MGAIN_STAGE2_POS_1      0.501187     // Stage 2 selects - 6.0db.
//   FIELD: Stage 3 gain:
#define MGAIN_STAGE3_POS_0      3.981071     // Stage 3 selects +12.0db.
#define MGAIN_STAGE3_POS_1      1.000000     // Stage 3 selects   0.0db.
#define MGAIN_STAGE3_POS_2      7.943282     // Stage 3 selects +18.0db.
#define MGAIN_STAGE3_POS_3      1.995262     // Stage 3 selects   6.0db.
//   FIELD: Stage 4 gain:
#define MGAIN_STAGE4_POS_0      1.188502     // Stage 4 selects + 1.5db.
#define MGAIN_STAGE4_POS_1      1.678804     // Stage 4 selects + 4.5db.
#define MGAIN_STAGE4_POS_2      1.000000     // Stage 4 selects + 0.0db.
#define MGAIN_STAGE4_POS_3      1.412537     // Stage 4 selects + 3.0db.
//   Constants for entire MGAIN register: These are used as is. No multiplying is required.
#define MGAIN_NEG_060db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_1 * MGAIN_STAGE4_POS_2
#define MGAIN_NEG_045db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_1 * MGAIN_STAGE4_POS_0
#define MGAIN_NEG_030db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_1 * MGAIN_STAGE4_POS_3
#define MGAIN_NEG_015db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_1 * MGAIN_STAGE4_POS_1
#define MGAIN_POS_000db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_3 * MGAIN_STAGE4_POS_2
#define MGAIN_POS_015db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_3 * MGAIN_STAGE4_POS_0
#define MGAIN_POS_030db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_3 * MGAIN_STAGE4_POS_3
#define MGAIN_POS_045db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_3 * MGAIN_STAGE4_POS_1
#define MGAIN_POS_060db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_0 * MGAIN_STAGE4_POS_2
#define MGAIN_POS_075db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_0 * MGAIN_STAGE4_POS_0
#define MGAIN_POS_090db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_0 * MGAIN_STAGE4_POS_3
#define MGAIN_POS_105db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_0 * MGAIN_STAGE4_POS_1
#define MGAIN_POS_120db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_2 * MGAIN_STAGE4_POS_2
#define MGAIN_POS_135db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_2 * MGAIN_STAGE4_POS_0
#define MGAIN_POS_150db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_2 * MGAIN_STAGE4_POS_3
#define MGAIN_POS_165db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_2 * MGAIN_STAGE4_POS_1
#define MGAIN_POS_180db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_0 * MGAIN_STAGE3_POS_1 * MGAIN_STAGE4_POS_2
#define MGAIN_POS_195db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_0 * MGAIN_STAGE3_POS_1 * MGAIN_STAGE4_POS_0
#define MGAIN_POS_210db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_0 * MGAIN_STAGE3_POS_1 * MGAIN_STAGE4_POS_3
#define MGAIN_POS_225db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_0 * MGAIN_STAGE3_POS_1 * MGAIN_STAGE4_POS_1
#define MGAIN_POS_240db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_0 * MGAIN_STAGE3_POS_3 * MGAIN_STAGE4_POS_2
#define MGAIN_POS_255db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_0 * MGAIN_STAGE3_POS_3 * MGAIN_STAGE4_POS_0
#define MGAIN_POS_270db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_0 * MGAIN_STAGE3_POS_3 * MGAIN_STAGE4_POS_3
#define MGAIN_POS_285db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_0 * MGAIN_STAGE3_POS_3 * MGAIN_STAGE4_POS_1
#define MGAIN_POS_300db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_0 * MGAIN_STAGE3_POS_0 * MGAIN_STAGE4_POS_2
#define MGAIN_POS_315db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_0 * MGAIN_STAGE3_POS_0 * MGAIN_STAGE4_POS_0
#define MGAIN_POS_330db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_0 * MGAIN_STAGE3_POS_0 * MGAIN_STAGE4_POS_3
#define MGAIN_POS_345db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_0 * MGAIN_STAGE3_POS_0 * MGAIN_STAGE4_POS_1
#define MGAIN_POS_360db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_0 * MGAIN_STAGE3_POS_2 * MGAIN_STAGE4_POS_2
#define MGAIN_POS_375db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_0 * MGAIN_STAGE3_POS_2 * MGAIN_STAGE4_POS_0
#define MGAIN_POS_390db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_0 * MGAIN_STAGE3_POS_2 * MGAIN_STAGE4_POS_3
#define MGAIN_POS_405db             MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_0 * MGAIN_STAGE3_POS_2 * MGAIN_STAGE4_POS_1
#define MGAIN_POS_420db             MGAIN_STAGE1_POS_1 * MGAIN_STAGE2_POS_0 * MGAIN_STAGE3_POS_2 * MGAIN_STAGE4_POS_2
#define MGAIN_POS_435db             MGAIN_STAGE1_POS_1 * MGAIN_STAGE2_POS_0 * MGAIN_STAGE3_POS_2 * MGAIN_STAGE4_POS_0
#define MGAIN_POS_450db             MGAIN_STAGE1_POS_1 * MGAIN_STAGE2_POS_0 * MGAIN_STAGE3_POS_2 * MGAIN_STAGE4_POS_3
#define MGAIN_POS_465db             MGAIN_STAGE1_POS_1 * MGAIN_STAGE2_POS_0 * MGAIN_STAGE3_POS_2 * MGAIN_STAGE4_POS_1

typedef struct  {
    int32 binary;
    tr_float_t dbs;
    tr_float_t times;
}tr_gain_struct;

static tr_float_t mgain_defaults[] =
{
    MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_1 * MGAIN_STAGE4_POS_2,
    MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_1 * MGAIN_STAGE4_POS_3,
    MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_1 * MGAIN_STAGE4_POS_0,
    MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_1 * MGAIN_STAGE4_POS_1,
    MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_2 * MGAIN_STAGE4_POS_2,
    MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_3 * MGAIN_STAGE4_POS_2,
    MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_0 * MGAIN_STAGE4_POS_2,
    MGAIN_STAGE1_POS_0 * MGAIN_STAGE2_POS_0 * MGAIN_STAGE3_POS_1 * MGAIN_STAGE4_POS_2,
    MGAIN_STAGE1_POS_1 * MGAIN_STAGE2_POS_1 * MGAIN_STAGE3_POS_1 * MGAIN_STAGE4_POS_2,
};
static tr_gain_struct mgain_mappings[] =
{
    {mgain_neg_060db, -6.0, MGAIN_NEG_060db},
    {mgain_neg_045db, -4.5, MGAIN_NEG_045db},
    {mgain_neg_030db, -3.0, MGAIN_NEG_030db},
    {mgain_neg_015db, -1.5, MGAIN_NEG_015db},
    {mgain_pos_000db,  0.0, MGAIN_POS_000db},
    {mgain_pos_015db,  1.5, MGAIN_POS_015db},
    {mgain_pos_030db,  3.0, MGAIN_POS_030db},
    {mgain_pos_045db,  4.5, MGAIN_POS_045db},
    {mgain_pos_060db,  6.0, MGAIN_POS_060db},
    {mgain_pos_075db,  7.5, MGAIN_POS_075db},
    {mgain_pos_090db,  9.0, MGAIN_POS_090db},
    {mgain_pos_105db, 10.5, MGAIN_POS_105db},
    {mgain_pos_120db, 12.0, MGAIN_POS_120db},
    {mgain_pos_135db, 13.5, MGAIN_POS_135db},
    {mgain_pos_150db, 13.0, MGAIN_POS_150db},
    {mgain_pos_165db, 16.5, MGAIN_POS_165db},
    {mgain_pos_180db, 18.0, MGAIN_POS_180db},
    {mgain_pos_195db, 19.5, MGAIN_POS_195db},
    {mgain_pos_210db, 21.0, MGAIN_POS_210db},
    {mgain_pos_225db, 22.5, MGAIN_POS_225db},
    {mgain_pos_240db, 24.0, MGAIN_POS_240db},
    {mgain_pos_255db, 25.5, MGAIN_POS_255db},
    {mgain_pos_270db, 27.0, MGAIN_POS_270db},
    {mgain_pos_285db, 28.5, MGAIN_POS_285db},
    {mgain_pos_300db, 30.0, MGAIN_POS_300db},
    {mgain_pos_315db, 31.5, MGAIN_POS_315db},
    {mgain_pos_330db, 33.0, MGAIN_POS_330db},
    {mgain_pos_345db, 34.5, MGAIN_POS_345db},
    {mgain_pos_360db, 36.0, MGAIN_POS_360db},
    {mgain_pos_375db, 37.5, MGAIN_POS_375db},
    {mgain_pos_390db, 39.0, MGAIN_POS_390db},
    {mgain_pos_405db, 40.5, MGAIN_POS_405db},
    {mgain_pos_420db, 42.0, MGAIN_POS_420db},
    {mgain_pos_435db, 43.5, MGAIN_POS_435db},
    {mgain_pos_450db, 45.0, MGAIN_POS_450db},
    {mgain_pos_465db, 46.5, MGAIN_POS_465db}
};

// ***********************************************************************
//          ANY CHANGES MADE TO THE FOLLOWING MUST ALSO BE MADE
//          TO THE CORRESPONDING TIMES SECTION BELOW.
// **********************************************************************

// **********************************************************************
// *********************  Settings in dBs  ******************************
// **********************************************************************

// The following are ASPU-HR SGAIN register functional bit constants.
// One option from each field must be all "ored" together. There are no write protect bits.
//   FIELD: Stage 1 gain:
#define sgain_stage1_neg_120db      0x0000 // Stage 1 selects -12.0db.
#define sgain_stage1_pos_000db      0x0001 // Stage 1 selects + 6.0db.
//   FIELD: Stage 2 gain:
#define sgain_stage2_neg_180db      0x0000 // Stage 2 selects -18.0db.
#define sgain_stage2_pos_000db      0x0002 // Stage 2 selects   0.0db.
//   FIELD: Stage 3 gain:
#define sgain_stage3_neg_120db      0x0000 // Stage 3 selects -12.0db.
#define sgain_stage3_pos_000db      0x0004 // Stage 3 selects   0.0db.
#define sgain_stage3_neg_180db      0x0008 // Stage 3 selects -18.0db.
#define sgain_stage3_neg_060db      0x000c // Stage 3 selects - 6.0db.
//   FIELD: Stage 4 gain:
#define sgain_stage4_pos_045db      0x0000 // Stage 4 selects + 4.5db.
#define sgain_stage4_pos_015db      0x0010 // Stage 4 selects + 1.5db.
#define sgain_stage4_pos_060db      0x0020 // Stage 4 selects + 6.0db.
#define sgain_stage4_pos_030db      0x0030 // Stage 4 selects + 3.0db.
//   Constants for entire SGAIN register: These are used as is. No oring is required.
#define sgain_pos_060db  sgain_stage1_pos_000db | sgain_stage2_pos_000db | sgain_stage3_pos_000db | sgain_stage4_pos_060db
#define sgain_pos_045db  sgain_stage1_pos_000db | sgain_stage2_pos_000db | sgain_stage3_pos_000db | sgain_stage4_pos_045db
#define sgain_pos_030db  sgain_stage1_pos_000db | sgain_stage2_pos_000db | sgain_stage3_pos_000db | sgain_stage4_pos_030db
#define sgain_pos_015db  sgain_stage1_pos_000db | sgain_stage2_pos_000db | sgain_stage3_pos_000db | sgain_stage4_pos_015db
#define sgain_pos_000db  sgain_stage1_pos_000db | sgain_stage2_pos_000db | sgain_stage3_neg_060db | sgain_stage4_pos_060db
#define sgain_neg_015db  sgain_stage1_pos_000db | sgain_stage2_pos_000db | sgain_stage3_neg_060db | sgain_stage4_pos_045db
#define sgain_neg_030db  sgain_stage1_pos_000db | sgain_stage2_pos_000db | sgain_stage3_neg_060db | sgain_stage4_pos_030db
#define sgain_neg_045db  sgain_stage1_pos_000db | sgain_stage2_pos_000db | sgain_stage3_neg_060db | sgain_stage4_pos_015db
#define sgain_neg_060db  sgain_stage1_pos_000db | sgain_stage2_pos_000db | sgain_stage3_neg_120db | sgain_stage4_pos_060db
#define sgain_neg_075db  sgain_stage1_pos_000db | sgain_stage2_pos_000db | sgain_stage3_neg_120db | sgain_stage4_pos_045db
#define sgain_neg_090db  sgain_stage1_pos_000db | sgain_stage2_pos_000db | sgain_stage3_neg_120db | sgain_stage4_pos_030db
#define sgain_neg_105db  sgain_stage1_pos_000db | sgain_stage2_pos_000db | sgain_stage3_neg_120db | sgain_stage4_pos_015db
#define sgain_neg_120db  sgain_stage1_pos_000db | sgain_stage2_pos_000db | sgain_stage3_neg_180db | sgain_stage4_pos_060db
#define sgain_neg_135db  sgain_stage1_pos_000db | sgain_stage2_pos_000db | sgain_stage3_neg_180db | sgain_stage4_pos_045db
#define sgain_neg_150db  sgain_stage1_pos_000db | sgain_stage2_pos_000db | sgain_stage3_neg_180db | sgain_stage4_pos_030db
#define sgain_neg_165db  sgain_stage1_pos_000db | sgain_stage2_pos_000db | sgain_stage3_neg_180db | sgain_stage4_pos_015db
#define sgain_neg_180db  sgain_stage1_pos_000db | sgain_stage2_neg_180db | sgain_stage3_neg_060db | sgain_stage4_pos_060db
#define sgain_neg_195db  sgain_stage1_pos_000db | sgain_stage2_neg_180db | sgain_stage3_neg_060db | sgain_stage4_pos_045db
#define sgain_neg_210db  sgain_stage1_pos_000db | sgain_stage2_neg_180db | sgain_stage3_neg_060db | sgain_stage4_pos_030db
#define sgain_neg_225db  sgain_stage1_pos_000db | sgain_stage2_neg_180db | sgain_stage3_neg_060db | sgain_stage4_pos_015db
#define sgain_neg_240db  sgain_stage1_pos_000db | sgain_stage2_neg_180db | sgain_stage3_neg_120db | sgain_stage4_pos_060db
#define sgain_neg_255db  sgain_stage1_pos_000db | sgain_stage2_neg_180db | sgain_stage3_neg_120db | sgain_stage4_pos_045db
#define sgain_neg_270db  sgain_stage1_pos_000db | sgain_stage2_neg_180db | sgain_stage3_neg_120db | sgain_stage4_pos_030db
#define sgain_neg_285db  sgain_stage1_pos_000db | sgain_stage2_neg_180db | sgain_stage3_neg_120db | sgain_stage4_pos_015db
#define sgain_neg_300db  sgain_stage1_pos_000db | sgain_stage2_neg_180db | sgain_stage3_neg_180db | sgain_stage4_pos_060db
#define sgain_neg_315db  sgain_stage1_pos_000db | sgain_stage2_neg_180db | sgain_stage3_neg_180db | sgain_stage4_pos_045db
#define sgain_neg_330db  sgain_stage1_pos_000db | sgain_stage2_neg_180db | sgain_stage3_neg_180db | sgain_stage4_pos_030db
#define sgain_neg_345db  sgain_stage1_pos_000db | sgain_stage2_neg_180db | sgain_stage3_neg_180db | sgain_stage4_pos_015db
#define sgain_neg_360db  sgain_stage1_neg_120db | sgain_stage2_neg_180db | sgain_stage3_neg_120db | sgain_stage4_pos_060db
#define sgain_neg_375db  sgain_stage1_neg_120db | sgain_stage2_neg_180db | sgain_stage3_neg_120db | sgain_stage4_pos_045db
#define sgain_neg_390db  sgain_stage1_neg_120db | sgain_stage2_neg_180db | sgain_stage3_neg_120db | sgain_stage4_pos_030db
#define sgain_neg_405db  sgain_stage1_neg_120db | sgain_stage2_neg_180db | sgain_stage3_neg_120db | sgain_stage4_pos_015db
#define sgain_neg_420db  sgain_stage1_neg_120db | sgain_stage2_neg_180db | sgain_stage3_neg_180db | sgain_stage4_pos_060db
#define sgain_neg_435db  sgain_stage1_neg_120db | sgain_stage2_neg_180db | sgain_stage3_neg_180db | sgain_stage4_pos_045db
#define sgain_neg_450db  sgain_stage1_neg_120db | sgain_stage2_neg_180db | sgain_stage3_neg_180db | sgain_stage4_pos_030db
#define sgain_neg_465db  sgain_stage1_neg_120db | sgain_stage2_neg_180db | sgain_stage3_neg_180db | sgain_stage4_pos_015db
#define sgain_reset  sgain_neg_375db  // Reset for sgain.

// ***********************************************************************
//          ANY CHANGES MADE TO THE FOLLOWING MUST ALSO BE MADE
//          TO THE CORRESPONDING dbs SECTION ABOVE.
// **********************************************************************

// **********************************************************************
// *********************  Settings in times  ******************************
// **********************************************************************

// The following are ASPU-HR SGAIN register functional bit constants.
// One option from each field must be all "ored" together. There are no write protect bits.
//   FIELD: Stage 1 gain:
#define SGAIN_STAGE1_POS_0     0.25118 // Stage 1 selects -12.0db.
#define SGAIN_STAGE1_POS_1     1.00000 // Stage 1 selects + 0.0db.
//   FIELD: Stage 2 gain:
#define SGAIN_STAGE2_POS_0     0.12589 // Stage 2 selects -18.0db.
#define SGAIN_STAGE2_POS_1     1.00000 // Stage 2 selects   0.0db.
//   FIELD: Stage 3 gain:
#define SGAIN_STAGE3_POS_0      0.25118 // Stage 3 selects -12.0db.
#define SGAIN_STAGE3_POS_1      1.00000 // Stage 3 selects   0.0db.
#define SGAIN_STAGE3_POS_2      0.12589 // Stage 3 selects -18.0db.
#define SGAIN_STAGE3_POS_3      0.50118 // Stage 3 selects - 6.0db.
//   FIELD: Stage 4 gain:
#define SGAIN_STAGE4_POS_0      1.67880 // Stage 4 selects + 4.5db.
#define SGAIN_STAGE4_POS_1      1.18850 // Stage 4 selects + 1.5db.
#define SGAIN_STAGE4_POS_2      1.99526 // Stage 4 selects + 6.0db.
#define SGAIN_STAGE4_POS_3      1.41253 // Stage 4 selects + 3.0db.
//   Constants for entire SGAIN register: These are used as is. No oring is required.
#define SGAIN_POS_060db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_1 * SGAIN_STAGE4_POS_2
#define SGAIN_POS_045db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_1 * SGAIN_STAGE4_POS_0
#define SGAIN_POS_030db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_1 * SGAIN_STAGE4_POS_3
#define SGAIN_POS_015db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_1 * SGAIN_STAGE4_POS_1
#define SGAIN_POS_000db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_3 * SGAIN_STAGE4_POS_2
#define SGAIN_NEG_015db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_3 * SGAIN_STAGE4_POS_0
#define SGAIN_NEG_030db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_3 * SGAIN_STAGE4_POS_3
#define SGAIN_NEG_045db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_3 * SGAIN_STAGE4_POS_1
#define SGAIN_NEG_060db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_0 * SGAIN_STAGE4_POS_2
#define SGAIN_NEG_075db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_0 * SGAIN_STAGE4_POS_0
#define SGAIN_NEG_090db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_0 * SGAIN_STAGE4_POS_3
#define SGAIN_NEG_105db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_0 * SGAIN_STAGE4_POS_1
#define SGAIN_NEG_120db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_2 * SGAIN_STAGE4_POS_2
#define SGAIN_NEG_135db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_2 * SGAIN_STAGE4_POS_0
#define SGAIN_NEG_150db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_2 * SGAIN_STAGE4_POS_3
#define SGAIN_NEG_165db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_2 * SGAIN_STAGE4_POS_1
#define SGAIN_NEG_180db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_0 * SGAIN_STAGE3_POS_3 * SGAIN_STAGE4_POS_2
#define SGAIN_NEG_195db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_0 * SGAIN_STAGE3_POS_3 * SGAIN_STAGE4_POS_0
#define SGAIN_NEG_210db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_0 * SGAIN_STAGE3_POS_3 * SGAIN_STAGE4_POS_3
#define SGAIN_NEG_225db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_0 * SGAIN_STAGE3_POS_3 * SGAIN_STAGE4_POS_1
#define SGAIN_NEG_240db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_0 * SGAIN_STAGE3_POS_0 * SGAIN_STAGE4_POS_2
#define SGAIN_NEG_255db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_0 * SGAIN_STAGE3_POS_0 * SGAIN_STAGE4_POS_0
#define SGAIN_NEG_270db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_0 * SGAIN_STAGE3_POS_0 * SGAIN_STAGE4_POS_3
#define SGAIN_NEG_285db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_0 * SGAIN_STAGE3_POS_0 * SGAIN_STAGE4_POS_1
#define SGAIN_NEG_300db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_0 * SGAIN_STAGE3_POS_2 * SGAIN_STAGE4_POS_2
#define SGAIN_NEG_315db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_0 * SGAIN_STAGE3_POS_2 * SGAIN_STAGE4_POS_0
#define SGAIN_NEG_330db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_0 * SGAIN_STAGE3_POS_2 * SGAIN_STAGE4_POS_3
#define SGAIN_NEG_345db  SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_0 * SGAIN_STAGE3_POS_2 * SGAIN_STAGE4_POS_1
#define SGAIN_NEG_360db  SGAIN_STAGE1_POS_0 * SGAIN_STAGE2_POS_0 * SGAIN_STAGE3_POS_0 * SGAIN_STAGE4_POS_2
#define SGAIN_NEG_375db  SGAIN_STAGE1_POS_0 * SGAIN_STAGE2_POS_0 * SGAIN_STAGE3_POS_0 * SGAIN_STAGE4_POS_0
#define SGAIN_NEG_390db  SGAIN_STAGE1_POS_0 * SGAIN_STAGE2_POS_0 * SGAIN_STAGE3_POS_0 * SGAIN_STAGE4_POS_3
#define SGAIN_NEG_405db  SGAIN_STAGE1_POS_0 * SGAIN_STAGE2_POS_0 * SGAIN_STAGE3_POS_0 * SGAIN_STAGE4_POS_1
#define SGAIN_NEG_420db  SGAIN_STAGE1_POS_0 * SGAIN_STAGE2_POS_0 * SGAIN_STAGE3_POS_2 * SGAIN_STAGE4_POS_2
#define SGAIN_NEG_435db  SGAIN_STAGE1_POS_0 * SGAIN_STAGE2_POS_0 * SGAIN_STAGE3_POS_2 * SGAIN_STAGE4_POS_0
#define SGAIN_NEG_450db  SGAIN_STAGE1_POS_0 * SGAIN_STAGE2_POS_0 * SGAIN_STAGE3_POS_2 * SGAIN_STAGE4_POS_3
#define SGAIN_NEG_465db  SGAIN_STAGE1_POS_0 * SGAIN_STAGE2_POS_0 * SGAIN_STAGE3_POS_2 * SGAIN_STAGE4_POS_1

static tr_float_t sgain_defaults[] =
{
    SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_1 * SGAIN_STAGE4_POS_2,
    SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_1 * SGAIN_STAGE4_POS_3,
    SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_1 * SGAIN_STAGE4_POS_0,
    SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_1 * SGAIN_STAGE4_POS_1,
    SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_2 * SGAIN_STAGE4_POS_2,
    SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_3 * SGAIN_STAGE4_POS_2,
    SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_0 * SGAIN_STAGE4_POS_2,
    SGAIN_STAGE1_POS_1 * SGAIN_STAGE2_POS_0 * SGAIN_STAGE3_POS_1 * SGAIN_STAGE4_POS_2,
    SGAIN_STAGE1_POS_0 * SGAIN_STAGE2_POS_1 * SGAIN_STAGE3_POS_1 * SGAIN_STAGE4_POS_2,
};
static tr_gain_struct sgain_mappings[]    =
{
    {sgain_pos_060db, 6.0, SGAIN_POS_060db},
    {sgain_pos_045db, 4.5, SGAIN_POS_045db},
    {sgain_pos_030db, 3.0, SGAIN_POS_030db},
    {sgain_pos_015db, 1.5, SGAIN_POS_015db},
    {sgain_pos_000db, 0.0, SGAIN_POS_000db},
    {sgain_neg_015db, -1.5, SGAIN_NEG_015db},
    {sgain_neg_030db, -3.0, SGAIN_NEG_030db},
    {sgain_neg_045db, -4.5, SGAIN_NEG_045db},
    {sgain_neg_060db, -6.0, SGAIN_NEG_060db},
    {sgain_neg_075db, -7.5, SGAIN_NEG_075db},
    {sgain_neg_090db, -9.0, SGAIN_NEG_090db},
    {sgain_neg_105db, -10.5, SGAIN_NEG_105db},
    {sgain_neg_120db, -12.0, SGAIN_NEG_120db},
    {sgain_neg_135db, -13.5, SGAIN_NEG_135db},
    {sgain_neg_150db, -15.0, SGAIN_NEG_150db},
    {sgain_neg_165db, -16.5, SGAIN_NEG_165db},
    {sgain_neg_180db, -18.0, SGAIN_NEG_180db},
    {sgain_neg_195db, -19.5, SGAIN_NEG_195db},
    {sgain_neg_210db, -21.0, SGAIN_NEG_210db},
    {sgain_neg_225db, -22.5, SGAIN_NEG_225db},
    {sgain_neg_240db, -24.0, SGAIN_NEG_240db},
    {sgain_neg_255db, -25.5, SGAIN_NEG_255db},
    {sgain_neg_270db, -27.0, SGAIN_NEG_270db},
    {sgain_neg_285db, -28.5, SGAIN_NEG_285db},
    {sgain_neg_300db, -30.0, SGAIN_NEG_300db},
    {sgain_neg_315db, -31.5, SGAIN_NEG_315db},
    {sgain_neg_330db, -33.0, SGAIN_NEG_330db},
    {sgain_neg_345db, -34.5, SGAIN_NEG_345db},
    {sgain_neg_360db, -36.0, SGAIN_NEG_360db},
    {sgain_neg_375db, -37.5, SGAIN_NEG_375db},
    {sgain_neg_390db, -39.0, SGAIN_NEG_390db},
    {sgain_neg_405db, -40.5, SGAIN_NEG_405db},
    {sgain_neg_420db, -42.0, SGAIN_NEG_420db},
    {sgain_neg_435db, -43.5, SGAIN_NEG_435db},
    {sgain_neg_450db, -45.0, SGAIN_NEG_450db},
    {sgain_neg_465db, -46.5, SGAIN_NEG_465db}
};

const tr_float_t ADC_LSB_weight = 167.0E-6;    // Weight of LSB bit of ADC. 
const tr_float_t ADC_default_resolution = 167.0E-6;    // Uncalibrated resolution. 



// The following are ASPU-HR SCON register functional bit constants.
// There are write protect bits for each field which are included.
//   FIELD: Source high connect:
const int32 scon_discon_source_hi_pogo = 0x0001; // Disconnect source high output from the pogo pin.
const int32 scon_con_source_hi_pogo    = 0x0003; // Connect source high output to a pogo pin.
//   FIELD: Source low connect:
const int32 scon_discon_source_lo_pogo = 0x0004; // Disconnect source low output from the pogo pin.
const int32 scon_con_source_lo_pogo    = 0x000c; // Connect source low output to a pogo pin.
//   FIELD: Sense input connect:
const int32 scon_discon_sense_pogo     = 0x0010; // Disconnect sense input from the pogo pin.
const int32 scon_con_sense_pogo        = 0x0030; // Connect sense input to a pogo pin.
//   FIELD: Measure cal signals to calibrators connect:
const int32 scon_discon_measure_cal    = 0x0040; // Disonnect measure high and low cal inputs.
const int32 scon_con_meas_hi_to_calb   = 0x00c0; // Connect measure high cal input to calibrator.
const int32 scon_con_meas_low_to_calb  = 0x0140; // Connect measure low cal input to calibrator.
//   FIELD: Source offset range:
const int32 scon_source_offset_range_1 = 0x0200; // Source offset range 1 -> +/- 0.0169V.
const int32 scon_source_offset_range_2 = 0x0600; // Source offset range 2 -> +/- 0.0675V.
const int32 scon_source_offset_range_3 = 0x0a00; // Source offset range 3 -> +/- 0.27V.
const int32 scon_source_offset_range_4 = 0x0e00; // Source offset range 4 -> +/- 1.08V.
//   FIELD: Refeerence selection connect:
const int32 scon_select_test_head_grnd = 0x1000; // Select test head ground as the reference.
//   FIELD: Sample and hold connect:
const int32 scon_dis_enable_S_and_H    = 0x4000; // Disable the Sample and Hold circuitry.
//   Constants for entire SCON register: These are used as is. No oring is required.
const int32 scon_wp	= 0x5255;                // Location of write protect bits for register tests.
const int32 scon_reset	= scon_discon_source_hi_pogo | scon_discon_source_lo_pogo | scon_discon_sense_pogo |
                          scon_discon_measure_cal | scon_source_offset_range_1 | scon_select_test_head_grnd | scon_dis_enable_S_and_H;
			      // Reset for SCON.



// The following are ASPU-HR MCON register functional bit constants.
// There are write protect bits for each field which are included.
//   FIELD: Measure high input connect:
const int32 mcon_discon_measure_hi_pogo = 0x0001; // Disconnect measure high input from the pogo pin.
const int32 mcon_con_measure_hi_pogo    = 0x0003; // Connect measure high input to a pogo pin.
//   FIELD: Measure low input connect:
const int32 mcon_discon_measure_lo_pogo = 0x0004; // Disconnect measure low input from the pogo pin.
const int32 mcon_con_measure_lo_pogo    = 0x000c; // Connect measure low input to a pogo pin.
//   FIELD: Measure high input connect:
const int32 mcon_discon_measure_hi      = 0x0010; // Disconnect measure high input.
const int32 mcon_con_measure_hi_source  = 0x0030; // Connect measure high input to source high output.
const int32 mcon_con_measure_hi_gnd     = 0x0050; // Connect measure high input to ground/DZ.
//   FIELD: Measure low input connect:
const int32 mcon_discon_measure_lo      = 0x0080; // Disconnect measure lo input.
const int32 mcon_con_measure_lo_source  = 0x0180; // Connect measure lo input to source high output.
const int32 mcon_con_measure_lo_gnd     = 0x0280; // Connect measure lo input to ground/DZ.
//   FIELD: TH ground connection:
const int32 mcon_discon_test_head_gnd   = 0x0C00; // Disconnect test head ground.
const int32 mcon_con_test_head_gnd      = 0x0400; // Connect test head ground.
//   FIELD: TH reference ground connection:
const int32 mcon_discon_th_ref_gnd      = 0x1000; // Disconnect test head reference ground.
const int32 mcon_con_th_ref_gnd         = 0x0000; // Connect test head reference ground.       NO WRITE PROTECT BIT.
//   FIELD: ??????:
const int32 mcon_discon_src_meas_offst  = 0x4000; // Disconnect source high output to measure offset shift input.
const int32 mcon_con_src_meas_offst     = 0x6000; // Connect source high output to measure offset shift input.
//   Constants for entire MCON register: These are used as is. No oring is required.
const int32 mcon_wp	= 0x4495;                 // Location of write protect bits for register tests.
const int32 mcon_reset	= mcon_discon_measure_hi_pogo | mcon_discon_measure_lo_pogo | mcon_discon_measure_hi |
                          mcon_discon_measure_lo | mcon_discon_test_head_gnd | mcon_discon_th_ref_gnd |
                          mcon_discon_src_meas_offst;  // Reset for MCON
#endif
