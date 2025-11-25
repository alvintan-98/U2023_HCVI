////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1992 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// ps_database.hxx
//
// History:
//   6/01/92 -mpb- Created.
//   6/15/92 -mpb- Redefined channels 201 and 202 as BARN_0_VCC_I and BARN_2_VCC_I respectively.
//   6/30/92 -mpb- Added Channels 60, 61, 66, and 67 for new testhead supplies.
//   8/15/92 -mpb- Removed 100V supplies per Troy L.
//  11/30/92 -mpb- Redid this file for the new layout of the power board.
//   1/13/93 -mpb- Changed Util supplies to be AUX_1 & AUX_2 instad of ANALOG.
//                 Changed all PAT_2 crate entries to PAT_1, all PAT_3 and PAT_4 entries to PAT_2.
//   1/28/93 -mpb- Swapped BARN_3 A & B channels around per Everett D.
//   4/21/93 -mpb- Corrected +/-15V supply attenuation for ANA_1.
//   5/04/93 -mpb- Corrected +/-15V supply attenuation for CONT_1.
//                 Updated attenuation and names for utility supplies.
//                 Added new TestHead monitoring stuff.
//   6/04/93 -mpb- Updated current monitoring.
//                 Removed Pattern +/- 15V
//   6/29/93 -mpb- Added margin field.
//   9/03/93 -mpb- Added D100/D50 ifdefs.
//   9/09/93 -mpb- Added Everrets' latest updates.
//   9/14/93 -mpb- Made crates start from 0 instead of 1.
//   9/23/93 -mpb- Added reset and clear enums.
//                 Changed Utility PS to latest configuration.
//  10/06/93 -mpb- Upped BARN -4.5V current from 480A to 570A.
//  11/16/93 -mpb- Increased PAT -2V current from 320A to 400A to accomdate bigger load/supply.
//  12/08/93 -mpb- Made nominal for TH flow 3.0 (was 2.8).
//   3/04/94 -mpb- Made extensive changes for D50.  Changed 48V expected to 50V to match
//                 actual supply output.
//   3/17/94 -mpb- Implemented changes for new D100 Barn setup.
//   5/11/94 -al-  Changed values of CONT_0, and CONT_1 to 3.6 per Scott S.
//  06-25-94 -JNN- Modified to support the new APSB2 & 3 configuration.
//
////////////////////////////////////////////////////////////////////////////////////
#ifndef PS_DATABASE_HXX
#define PS_DATABASE_HXX

static enum { 
      SPARE = 100, 
      NOT_USED = 101, 
      MCBD_1 = 102, 
      MCBD_2 = 103, 
      VMEPWR = 104, 
      UTIL1_1L=105, 
      UTIL1_2L=106, 
      UTIL2_1L=107, 
      UTIL2_2L=108, 
      UTIL1_1U=109, 
      UTIL1_2U=110, 
      UTIL2_1U=111, 
      UTIL2_2U=112, 
      TH_1C= 113, 
      TH_2C=114 
};

static enum {ALLRST, ANA, TH, DIG};
static enum {ALLMEM, LOGMEM, CPMEM, DPMEM, WTMEM};

static chandat sysdata[256] =
{     // CRATE, "NAME,            "CONNECTOR",   pin, exp volt, atten, margin
      { SPARE, "SPARE_CH000",           "J1",    25,    -9.99,   0.0, FALSE },
      { SPARE, "SPARE_CH001",           "J1",    31,    -9.99,   0.0, FALSE },
      { SPARE, "SPARE_CH002",           "J1",    32,    -9.99,   0.0, FALSE },
      { SPARE, "SPARE_CH003",           "J2",    25,    -9.99,   0.0, FALSE },
      { SPARE, "SPARE_CH004",           "J2",    31,    -9.99,   0.0, FALSE },
      { SPARE, "SPARE_CH005",           "J2",    32,    -9.99,   0.0, FALSE },
      { SPARE, "SPARE_CH006",           "J3",    21,    -9.99,   0.0, FALSE },
      { SPARE, "SPARE_CH007",           "J3",    34,    -9.99,   0.0, FALSE },
      { SPARE, "SPARE_CH008",           "J3",    39,    -9.99,   0.0, FALSE },
      { NOT_USED, "NOT_USED_CH009",     "J?",    99,    -9.99,   0.0, FALSE },  //Was { TH_1C, "TH_1_COOL_LEAK",        "J7",    24,     0.0,    1.0, FALSE },

// ******************* Channel 10
      { SPARE, "SPARE_CH010",           "J4",    34,    -9.99,   0.0, FALSE },
      { NOT_USED, "NOT_USED_CH011",     "J?",    99,    -9.99,   0.0, FALSE },  //was { TH_2C, "TH_2_COOL_LEAK",        "J8",    24,     0.0,    1.0, FALSE },
      { SPARE, "SPARE_CH012",           "J5",    18,    -9.99,   0.0, FALSE },
      { SPARE, "SPARE_CH013",           "J5",    19,    -9.99,   0.0, FALSE },
      { SPARE, "SPARE_CH014",           "J5",    43,    -9.99,   0.0, FALSE },
      { SPARE, "SPARE_CH015",           "J5",    44,    -9.99,   0.0, FALSE },
      { SPARE, "SPARE_CH016",           "J6",    18,    -9.99,   0.0, FALSE },
      { SPARE, "SPARE_CH017",           "J6",    19,    -9.99,   0.0, FALSE },
      { SPARE, "SPARE_CH018",           "J6",    43,    -9.99,   0.0, FALSE },
      { SPARE, "SPARE_CH019",           "J6",    44,    -9.99,   0.0, FALSE },

// ******************* Channel 20
      { MCBD_1,"MCBD_1_P5V",            "J7",    21,     5.0,   1.0, FALSE },
      { SPARE, "SPARE_CH021",           "J7",    16,    -9.99,  0.0, FALSE },
      { MCBD_1,"MCBD_1_P24",            "J7",    23,    24.0,  10.0, FALSE },
      { SPARE, "SPARE_CH023",           "J7",    18,    -9.99,  0.0, FALSE },
      { MCBD_2,"MCBD_2_P5V",            "J7",    21,     5.0,   1.0, FALSE },
      { SPARE, "SPARE_CH025",           "J8",    16,    -9.99,  0.0, FALSE },
      { MCBD_2,"MCBD_2_P24",            "J8",    23,    24.0,  10.0, FALSE },
      { SPARE, "SPARE_CH027",           "J8",    18,    -9.99,  0.0, FALSE },
      { TH_1C, "TH_1_COOL_TEMP",        "P3-B",  28,     3.0,   1.0, FALSE },  // 0.1V = 1 Degree C i.e. 10 Degree C / 1.0V
      { TH_1C, "TH_1_COOL_FLOW",        "P3-B",  29,     4.0,   1.0, FALSE },  // 1.0V = 1 GPM

// ******************* Channel 30
      { TH_2C, "TH_2_COOL_TEMP",        "P3-B",  30,     3.0,   1.0, FALSE },
      { TH_2C, "TH_2_COOL_FLOW",        "P3-B",  31,     4.0,   1.0, FALSE },
      { ANA_0, "ANA_0_APSB3A_P20V1",     "J1",     2,    20.0,  10.0, TRUE },
      { ANA_0, "ANA_0_APSB3A_N20V1",     "J1",     3,   -20.0,  10.0, TRUE },
      { ANA_0, "ANA_0_APSB3A_P20V0",     "J1",     4,    20.0,  10.0, TRUE },
      { ANA_0, "ANA_0_APSB3A_N20V0",     "J1",     5,   -20.0,  10.0, TRUE },
      { ANA_0, "ANA_0_APSB3A_N24V",      "J1",     6,   -24.0,  10.0, TRUE },
      { ANA_0, "ANA_0_APSB3A_P24V",      "J1",     7,    24.0,  10.0, TRUE },
      { UTIL2_1L,"UTIL_N15V_RELAY_TH2",  "J1",     8,   -15.0,   2.0, TRUE },
      { UTIL1_1L,"UTIL_N15V_RELAY_TH1",  "J1",     9,   -15.0,   2.0, TRUE },

// ******************* Channel 40
      { ANA_0, "ANA_0_APSB3B_P20V1",     "J1",    10,    20.0,  10.0, TRUE },
      { ANA_0, "ANA_0_APSB3B_N20V1",     "J1",    11,   -20.0,  10.0, TRUE },
      { ANA_0, "ANA_0_APSB3B_P20V0",     "J1",    12,    20.0,  10.0, TRUE },
      { ANA_0, "ANA_0_APSB3B_N20V0",     "J1",    13,   -20.0,  10.0, TRUE },
      { ANA_0, "ANA_0_APSB3B_N24V",      "J1",    14,   -24.0,  10.0, TRUE },
      { ANA_0, "ANA_0_APSB3B_P24V",      "J1",    15,    24.0,  10.0, TRUE },
      { ANA_0, "ANA_0_APSA_DIG_P5VA",   "J1",    16,     5.0,   1.0, TRUE },
      { ANA_0, "ANA_0_APSA_DIG_P5VB",   "J1",    17,     5.0,   1.0, TRUE },
      { ANA_0, "ANA_0_APSA_DIG_N5.2V",  "J1",    18,    -5.2,   1.0, TRUE },
      { ANA_0, "ANA_0_APSA_P15V",       "J1",    19,    15.0,  10.0, TRUE },


// ******************* Channel 50
      { ANA_0, "ANA_0_APSA_N15V",       "J1",    20,   -15.0,  10.0, TRUE },
      { ANA_0, "ANA_0_APSA_P48V",       "J1",    21,    50.0,  10.0, TRUE },
      { ANA_0, "ANA_0_APSA_N48V",       "J1",    22,   -50.0,  10.0, TRUE },
      { SPARE, "SPARE_CH53",            "J1",    23,   -9.99,  20.0, FALSE },
      { SPARE, "SPARE_CH54",            "J1",    24,   -9.99,  20.0, FALSE },
      { ANA_0, "ANA_0_APSB3A_GND",       "J1",    27,     0.0,   1.0, FALSE },
      { ANA_0, "ANA_0_APSB3B_GND",       "J1",    28,     0.0,   1.0, FALSE },
      { UTIL1_2L, "UTIL_P15_TH1",       "J1",    29,    15.0,   2.0, TRUE },
      { UTIL2_2L, "UTIL_P15_TH2",       "J1",    30,    15.0,   2.0, TRUE },
      { ANA_0, "ANA_0_48V_GND",         "J1",    33,     0.0,   1.0, FALSE },


// ******************* Channel 60
      { ANA_0, "ANA_0_48V_IN",          "J1",    34,    48.0,  10.0, FALSE },
      { ANA_1, "ANA_1_APSB2A_P20V1",     "J2",     2,    20.0,  10.0, TRUE },
      { ANA_1, "ANA_1_APSB2A_N20V1",     "J2",     3,   -20.0,  10.0, TRUE },
      { ANA_1, "ANA_1_APSB2A_P20V0",     "J2",     4,    20.0,  10.0, TRUE },
      { ANA_1, "ANA_1_APSB2A_N20V0",     "J2",     5,   -20.0,  10.0, TRUE },
      { ANA_1, "ANA_1_APSB2A_N24V",      "J2",     6,   -24.0,  10.0, TRUE },
      { ANA_1, "ANA_1_APSB2A_P24V",      "J2",     7,    24.0,  10.0, TRUE },
      { UTIL2_1U, "UTIL_P5_TH2",        "J2",     8,     5.0,   2.0, TRUE },
      { UTIL1_1U, "UTIL_P5_TH1",        "J2",     9,     5.0,   2.0, TRUE },
      { ANA_1, "ANA_1_APSB2B_P20V1",     "J2",    10,    20.0,  10.0, TRUE },

// ******************* Channel 70
      { ANA_1, "ANA_1_APSB2B_N20V1",     "J2",    11,   -20.0,  10.0, TRUE },
      { ANA_1, "ANA_1_APSB2B_P20V0",     "J2",    12,    20.0,  10.0, TRUE },
      { ANA_1, "ANA_1_APSB2B_N20V0",     "J2",    13,   -20.0,  10.0, TRUE },
      { ANA_1, "ANA_1_APSB2B_N24V",      "J2",    14,   -24.0,  10.0, TRUE },
      { ANA_1, "ANA_1_APSB2B_P24V",      "J2",    15,    24.0,  10.0, TRUE },
      { ANA_1, "ANA_1_APSA_DIG_P5VA",   "J2",    16,     5.0,   1.0, TRUE },
      { ANA_1, "ANA_1_APSA_DIG_P5VB",   "J2",    17,     5.0,   1.0, TRUE },
      { ANA_1, "ANA_1_APSA_DIG_N5.2V",  "J2",    18,    -5.2,   1.0, TRUE },
      { ANA_1, "ANA_1_APSA_P15V",       "J2",    19,    15.0,  10.0, TRUE },
      { ANA_1, "ANA_1_APSA_N15V",       "J2",    20,   -15.0,  10.0, TRUE },

// ******************* Channel 80
      { ANA_1, "ANA_1_APSA_P48V",       "J2",    21,    50.0,  10.0, TRUE },
      { ANA_1, "ANA_1_APSA_N48",        "J2",    22,   -50.0,  10.0, TRUE },
      { SPARE, "SPARE_CH82",            "J2",    23,   -9.99,  20.0, TRUE },
      { SPARE, "SPARE_CH83",            "J2",    24,   -9.99,  20.0, TRUE },
      { ANA_1, "ANA_1_APSB2A_GND",       "J2",    37,     0.0,   1.0, FALSE },
      { ANA_1, "ANA_1_APSB2B_GND",       "J2",    38,     0.0,   1.0, FALSE },
      { UTIL1_2U,"UTIL_N5_TH1",        "J2",    20,    -5.0,   2.0, TRUE },
      { UTIL1_2U,"UTIL_N5_TH2",        "J2",    30,    -5.0,   2.0, TRUE },
      { ANA_1, "ANA_1_48V_GND",         "J2",    39,     0.0,   1.0, FALSE },
      { ANA_1, "ANA_1_48V_IN",          "J2",    40,    48.0,  10.0, FALSE },

// ******************* Channel 90
      { CONT_0, "CONT_0_VEE",           "J3",    15,    -5.2,   1.0, TRUE },
      { CONT_0, "CONT_0_VTT",           "J3",    16,    -2.0,   1.0, TRUE }, 
      { CONT_0, "CONT_0_VCC",           "J3",    17,     5.0,   1.0, TRUE },
      { CONT_0, "CONT_0_+15",           "J3",    18,    15.0,   2.0, FALSE }, 
      { CONT_0, "CONT_0_-15",           "J3",    19,   -15.0,   2.0, FALSE }, 
      { CONT_0, "CONT_0_GND",           "J3",    20,     0.0,   1.0, TRUE }, 
      { PAT_0,  "PAT_0L_VEE",           "J3",    28,    -5.2,   1.0, TRUE },
      { PAT_0,  "PAT_0_VTT",            "J3",    29,    -2.0,   1.0, TRUE }, 
      { PAT_0,  "PAT_0_VCC",            "J3",    30,     5.0,   1.0, TRUE },
      { SPARE,  "SPARE_CH99",           "J3",    31,   -9.99,   2.0, FALSE },  //Was PAT_0 +15V 

// ******************* Channel 100
      { SPARE,  "SPARE_CH100",          "J3",    32,   -9.99,   2.0, FALSE },  //Was PAT_0 -15V 
      { PAT_0,  "PAT_0_GND",            "J3",    33,     0.0,   1.0, FALSE }, 
      { PAT_0,  "PAT_0U_VEE",           "J3",    38,    -5.2,   1.0, TRUE },
      { CONT_1, "CONT_1_VEE",           "J4",    15,    -5.2,   1.0, TRUE },
      { CONT_1, "CONT_1_VTT",           "J4",    16,    -2.0,   1.0, TRUE }, 
      { CONT_1, "CONT_1_VCC",           "J4",    17,     5.0,   1.0, TRUE },
      { CONT_1, "CONT_1_+15",           "J4",    18,    15.0,   2.0, FALSE }, 
      { CONT_1, "CONT_1_-15",           "J4",    19,   -15.0,   2.0, FALSE }, 
      { CONT_1, "CONT_1_GND",           "J4",    20,     0.0,   1.0, FALSE }, 
      { PAT_1,  "PAT_1L_VEE",           "J4",    28,    -5.2,   1.0, TRUE },

// ******************* Channel 110
      { PAT_1,  "PAT_1_VTT",            "J4",    29,    -2.0,   1.0, TRUE },
      { PAT_1,  "PAT_1_VCC",            "J4",    30,     5.0,   1.0, TRUE },
      { SPARE,  "SPARE_CH112",          "J4",    31,    15.0,   2.0, FALSE },  //Was PAT_1 +15V 
      { SPARE,  "SPARE_CH113",          "J4",    32,   -15.0,   2.0, FALSE },  //Was PAT_1 -15V 
      { PAT_1,  "PAT_1_GND",            "J4",    33,     0.0,   1.0, FALSE }, 
      { PAT_1,  "PAT_1U_VEE",           "J4",    38,    -5.2,   1.0, TRUE },
      { BARN_0, "BARN_0_+5",           "J5",    10,    5.0,   1.0, TRUE },  //  116
      { BARN_0, "BARN_0_-5.2",          "J5",    11,    -5.2,   1.0, TRUE },  //  117
      { BARN_0, "BARN_0_+3.3",          "J5",    12,     3.3,   1.0, TRUE },  //  118
      { BARN_0, "BARN_0_-2",           "J5",    13,    -2.0,   1.0, FALSE },  //  119

// ******************* Channel 120
      { BARN_0, "BARN_0_VTTA",          "J5",    14,    -2.0,   1.0, TRUE },  //  120
      { BARN_0, "BARN_0_+15",           "J5",    15,    15.0,   2.0, FALSE }, 
      { BARN_0, "BARN_0_-15",           "J5",    16,   -15.0,   2.0, FALSE },
      { BARN_0, "BARN_0_GND",           "J5",    17,     0.0,   1.0, FALSE },
      { BARN_1, "BARN_1_+5",           "J5",    35,      5.0,   1.0, TRUE },  //  124
      { BARN_1, "BARN_1_-5.2",          "J5",    36,    -5.2,   1.0, TRUE },  //  125
      { BARN_1, "BARN_1_+3.3",          "J5",    37,     3.3,   1.0, TRUE },  //  126
      { BARN_1, "BARN_1_-2",            "J5",    38,    -2.0,   1.0, FALSE }, //  127
      { BARN_1, "BARN_1_VTTB",          "J5",    39,    -2.0,   1.0, TRUE },  //  128
      { BARN_1, "BARN_1_+15",           "J5",    40,    15.0,   2.0, FALSE }, //  129

// ******************* Channel 130
      { BARN_1, "BARN_1_-15",           "J5",    41,   -15.0,   2.0, FALSE },
      { BARN_1, "BARN_1_GND",           "J5",    42,     0.0,   1.0, FALSE },
      { BARN_2, "BARN_2_VEEB",          "J6",    10,    -4.5,   1.0, TRUE },  //Was VEEA
      { BARN_2, "BARN_2_VEEA",          "J6",    11,    -4.5,   1.0, TRUE },  //Was VEEB
      { BARN_2, "BARN_2_VEEC",          "J6",    12,    -4.5,   1.0, TRUE },
      { BARN_2, "BARN_2_VTTB",          "J6",    13,    -2.0,   1.0, TRUE },  //Was VTTA
      { BARN_2, "BARN_2_VTTA",          "J6",    14,    -2.0,   1.0, TRUE },  //Was VTTB
      { BARN_2, "BARN_2_+15",           "J6",    15,    15.0,   2.0, FALSE },
      { BARN_2, "BARN_2_-15",           "J6",    16,   -15.0,   2.0, FALSE },
      { BARN_2, "BARN_2_GND",           "J6",    17,     0.0,   1.0, FALSE },

// ******************* Channel 140
      { BARN_3, "BARN_3_VEEA",          "J6",    35,    -4.5,   1.0, TRUE },
      { BARN_3, "BARN_3_VEEB",          "J6",    36,    -4.5,   1.0, TRUE },
      { BARN_3, "BARN_3_VEEC",          "J6",    37,    -4.5,   1.0, TRUE },
      { BARN_3, "BARN_3_VTTA",          "J6",    38,    -2.0,   1.0, TRUE },
      { BARN_3, "BARN_3_VTTB",          "J6",    39,    -2.0,   1.0, TRUE },
      { BARN_3, "BARN_3_+15",           "J6",    40,    15.0,   2.0, FALSE },
      { BARN_3, "BARN_3_-15",           "J6",    41,   -15.0,   2.0, FALSE },
      { BARN_3, "BARN_3_GND",           "J6",    42,     0.0,   1.0, FALSE },
      { TH_1,   "TH_1_P20V",            "J7",     9,    20.0,  10.0, TRUE },
      { TH_1,   "TH_1_P15V",            "J7",    11,    15.0,   2.0, TRUE },

// ******************* Channel 150
      { TH_1,   "TH_1_P10V",            "J7",    13,    10.0,   2.0, TRUE },
      { TH_1,   "TH_1_N5.0V",           "J7",    15,    -5.0,   1.0, TRUE },
      { TH_1,   "TH_1_N10V",            "J7",    17,   -10.0,   2.0, TRUE },
      { TH_1,   "TH_1_N15V",            "J7",    19,   -15.0,   2.0, TRUE },
      { TH_1,   "TH_1_GND",             "J7",    20,     0.0,   1.0, FALSE },
      { TH_1,   "TH_2_P20V",            "J8",     9,    20.0,  10.0, TRUE },
      { TH_2,   "TH_2_P15V",            "J8",    11,    15.0,   2.0, TRUE },
      { TH_2,   "TH_2_P10V",            "J8",    13,    10.0,   2.0, TRUE },
      { TH_2,   "TH_2_N5.0V",           "J8",    15,    -5.0,   1.0, TRUE },
      { TH_2,   "TH_2_N10V",            "J8",    17,   -10.0,   2.0, TRUE },

// ******************* Channel 160
      { TH_2,   "TH_2_N15V",            "J8",    19,   -15.0,   2.0, TRUE },
      { TH_2,   "TH_2_GND",             "J8",    20,     0.0,   1.0, FALSE },
      { VMEPWR, "VMEPWR_P5V",           "Jx",     0,     5.0,   1.0, FALSE },
      { VMEPWR, "VMEPWR_P12V",          "Jx",     0,    12.0,   2.0, FALSE },
      { VMEPWR, "VMEPWR_N12V",          "Jx",     0,   -12.0,   2.0, FALSE },
      { VMEPWR, "VMEPWR_N5V",           "Jx",     0,    -5.2,   1.0, FALSE },
      { MCBD_1,"MCBD_1_P12V",           "J7",    22,    12.0,   2.0, FALSE },
      { MCBD_2,"MCBD_2_P12V",           "J8",    22,    12.0,   2.0, FALSE },
      { NOT_USED, "NOT_USED_CH168",     "J?",    99,    -9.99,   1.0, FALSE },  //168 - 191 not used
      { NOT_USED, "NOT_USED_CH169",     "J?",    99,    -9.99,   1.0, FALSE },

// ******************* Channel 170
      { NOT_USED, "NOT_USED_CH170",     "J?",    99,    -9.99,   1.0, FALSE },
      { NOT_USED, "NOT_USED_CH171",     "J?",    99,    -9.99,   1.0, FALSE },
      { NOT_USED, "NOT_USED_CH172",     "J?",    99,    -9.99,   1.0, FALSE },
      { NOT_USED, "NOT_USED_CH173",     "J?",    99,    -9.99,   1.0, FALSE },
      { NOT_USED, "NOT_USED_CH174",     "J?",    99,    -9.99,   1.0, FALSE },
      { NOT_USED, "NOT_USED_CH175",     "J?",    99,    -9.99,   1.0, FALSE },
      { NOT_USED, "NOT_USED_CH176",     "J?",    99,    -9.99,   1.0, FALSE },
      { NOT_USED, "NOT_USED_CH177",     "J?",    99,    -9.99,   1.0, FALSE },
      { NOT_USED, "NOT_USED_CH178",     "J?",    99,    -9.99,   1.0, FALSE },
      { NOT_USED, "NOT_USED_CH179",     "J?",    99,    -9.99,   1.0, FALSE },

// ******************* Channel 180
      { NOT_USED, "NOT_USED_CH180",     "J?",    99,    -9.99,   1.0, FALSE },
      { NOT_USED, "NOT_USED_CH181",     "J?",    99,    -9.99,   1.0, FALSE },
      { NOT_USED, "NOT_USED_CH182",     "J?",    99,    -9.99,   1.0, FALSE },
      { NOT_USED, "NOT_USED_CH183",     "J?",    99,    -9.99,   1.0, FALSE },
      { NOT_USED, "NOT_USED_CH184",     "J?",    99,    -9.99,   1.0, FALSE },
      { NOT_USED, "NOT_USED_CH185",     "J?",    99,    -9.99,   1.0, FALSE },
      { NOT_USED, "NOT_USED_CH186",     "J?",    99,    -9.99,   1.0, FALSE },
      { NOT_USED, "NOT_USED_CH187",     "J?",    99,    -9.99,   1.0, FALSE },
      { NOT_USED, "NOT_USED_CH188",     "J?",    99,    -9.99,   1.0, FALSE },
      { NOT_USED, "NOT_USED_CH189",     "J?",    99,    -9.99,   1.0, FALSE },

// ******************* Channel 190
      { NOT_USED, "NOT_USED_CH190",     "J?",    99,    -9.99,   1.0, FALSE },
      { NOT_USED, "NOT_USED_CH191",     "J?",    99,    -9.99,   1.0, FALSE },
      { CONT_0,   "CONT_0_VEE_I",       "J3",    24,     4.8,   1.0, FALSE },
      { CONT_0,   "CONT_0_VTT_I",       "J3",    25,     3.6,   1.0, FALSE }, //was 4.8
      { SPARE,    "SPARE_CH194",        "J3",    26,     0.0,   1.0, FALSE },
      { PAT_0,    "PAT_0L_VEE_I",       "J3",    40,     4.8,   1.0, FALSE },
      { PAT_0,    "PAT_0_VTT_I",        "J3",    41,     4.0,   1.0, FALSE },  // -mpb- Increased from 3.2
      { PAT_0,    "PAT_0U_VEE_I",       "J3",    42,     4.8,   1.0, FALSE },
      { SPARE,    "SPARE_CH198",        "J3",    43,     0.0,   1.0, FALSE },
      { CONT_1,   "CONT_1_VEE_I",       "J4",    24,     4.8,   1.0, FALSE },

// ******************* Channel 200
      { CONT_1, "CONT_1_VTT_I",         "J4",    25,     3.6,   1.0, FALSE }, //was 4.8
      { SPARE,  "SPARE_CH201",          "J4",    26,     0.0,   1.0, FALSE },
      { PAT_1,  "PAT_1L_VEE_I",         "J4",    40,     4.8,   1.0, FALSE },
      { PAT_1,  "PAT_1_VTT_I",          "J4",    41,     4.0,   1.0, FALSE },  // -mpb- Increased from 3.2
      { PAT_1,  "PAT_1U_VEE_I",         "J4",    42,     4.8,   1.0, FALSE },
      { SPARE,  "SPARE_CH205",          "J4",    43,     0.0,   1.0, FALSE },
      { BARN_0, "BARN_0_-2_I",         "J5",    20,     5.7,   1.0, FALSE },   //  206
      { BARN_0, "BARN_0_-2_I",        "J5",    21,     5.7,   1.0, FALSE },  //  207
      { BARN_0, "BARN_0_-2_I",        "J5",    22,     5.7,   1.0, FALSE },  //  208
      { BARN_0, "BARN_0_+3.3_I",        "J5",    23,     4.8,   1.0, FALSE },  //  209
// ******************* Channel 210
      { BARN_0, "BARN_0_+5_I",        "J5",    24,     5.7,   1.0, FALSE },  //  210
      { BARN_0, "BARN_0_-5.2_I",          "J5",    25,     0.0,   1.0, FALSE },  //  211
      { BARN_1, "BARN_1_-2_I",        "J5",    45,     5.7,   1.0, FALSE },  //  212
      { BARN_1, "BARN_1_-2_I",        "J5",    46,     5.7,   1.0, FALSE },  //  213
      { BARN_1, "BARN_1_-2_I",        "J5",    47,     5.7,   1.0, FALSE },  //  214
      { BARN_1, "BARN_1_+3.3_I",        "J5",    48,     4.8,   1.0, FALSE },  //  215
      { BARN_1, "BARN_1_+5_I",        "J5",    49,     5.7,   1.0, FALSE },  //  216
      { SPARE,  "BARN_1_-5.2_I",          "J5",    50,     0.0,   1.0, FALSE },  //  217
      { BARN_2, "BARN_2_VEEB_I",        "J6",    20,     5.7,   1.0, FALSE },  //  218
      { BARN_2, "BARN_2_VEEA_I",        "J6",    21,     5.7,   1.0, FALSE },  //  219

// ******************* Channel 220
      { BARN_2, "BARN_2_VEEC_I",        "J6",    22,     5.7,   1.0, FALSE },
      { BARN_2, "BARN_2_VTTA_I",        "J6",    23,     4.8,   1.0, FALSE },  //  221
      { BARN_2, "BARN_2_VEED_I",        "J6",    24,     5.7,   1.0, FALSE },  //  222
      { SPARE,  "SPARE_CH223",          "J6",    25,     0.0,   1.0, FALSE },
      { BARN_3, "BARN_3_VEEA_I",        "J6",    45,     5.7,   1.0, FALSE },
      { BARN_3, "BARN_3_VEEB_I",        "J6",    46,     5.7,   1.0, FALSE },
      { BARN_3, "BARN_3_VEEC_I",        "J6",    47,     5.7,   1.0, FALSE },
      { BARN_3, "BARN_3_VTTA_I",        "J6",    48,     4.8,   1.0, FALSE },
      { BARN_3, "BARN_3_VEED_I",        "J6",    49,     5.7,   1.0, FALSE },
      { SPARE,  "SPARE_CH229",          "J6",    50,     0.0,   1.0, FALSE },

// ******************* Channel 230
      { VMEPWR,    "MPDU_OVER_TEMP",    "P3-B",  13,     0.0,   1.0, FALSE },  //0V = OK, +5V = FAULT!
      { TH_1C,     "TH_COOL_LEVEL",     "P3-B",  25,     0.0,   1.0, FALSE },  //0V = OK, -5V = FAULT!
      { SPARE,     "SPARE_CH232",       "P3-B",  26,     0.0,   1.0, FALSE },
      { SPARE,     "SPARE_CH233",       "P3-B",  27,     0.0,   1.0, FALSE },
      { SPARE,     "SPARE_CH234",       "P3-B",  22,     0.0,   1.0, FALSE },
      { SPARE,     "SPARE_CH235",       "P3-B",  23,     0.0,   1.0, FALSE },
      { SPARE,     "SPARE_CH236",       "P3-B",  24,     0.0,   1.0, FALSE },
      { NOT_USED,  "NOT_USED_CH237",    "J?",    99,     0.0,   1.0, FALSE },  //237 - 255 not used
      { NOT_USED,  "NOT_USED_CH238",    "J?",    99,     0.0,   1.0, FALSE },
      { NOT_USED,  "NOT_USED_CH239",    "J?",    99,     0.0,   1.0, FALSE },

// ******************* Channel 240
      { NOT_USED,  "NOT_USED_CH240",    "J?",    99,     0.0,   1.0, FALSE },
      { NOT_USED,  "NOT_USED_CH241",    "J?",    99,     0.0,   1.0, FALSE },
      { NOT_USED,  "NOT_USED_CH242",    "J?",    99,     0.0,   1.0, FALSE },
      { NOT_USED,  "NOT_USED_CH243",    "J?",    99,     0.0,   1.0, FALSE },
      { NOT_USED,  "NOT_USED_CH244",    "J?",    99,     0.0,   1.0, FALSE },
      { NOT_USED,  "NOT_USED_CH245",    "J?",    99,     0.0,   1.0, FALSE },
      { NOT_USED,  "NOT_USED_CH246",    "J?",    99,     0.0,   1.0, FALSE },
      { NOT_USED,  "NOT_USED_CH247",    "J?",    99,     0.0,   1.0, FALSE },
      { NOT_USED,  "NOT_USED_CH248",    "J?",    99,     0.0,   1.0, FALSE },
      { NOT_USED,  "NOT_USED_CH249",    "J?",    99,     0.0,   1.0, FALSE },

// ******************* Channel 250
      { NOT_USED,  "NOT_USED_CH250",    "J?",    99,     0.0,   1.0, FALSE },
      { NOT_USED,  "NOT_USED_CH251",    "J?",    99,     0.0,   1.0, FALSE },
      { NOT_USED,  "NOT_USED_CH252",    "J?",    99,     0.0,   1.0, FALSE },
      { NOT_USED,  "NOT_USED_CH253",    "J?",    99,     0.0,   1.0, FALSE },
      { NOT_USED,  "NOT_USED_CH254",    "J?",    99,     0.0,   1.0, FALSE },
      { NOT_USED,  "NOT_USED_CH255",    "J?",    99,     0.0,   1.0, FALSE },
};
//END!

#endif
