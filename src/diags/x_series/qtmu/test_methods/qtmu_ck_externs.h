#pragma once
/*************************************************************************\
* (c) Copyright 2006-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//---------------------------------------------------------------------------------------------------------------------
// qtmu_ck_externs.h
//---------------------------------------------------------------------------------------------------------------------
// Revision History:
//
// 2011-05-16 vkurkchi SPR 135014 - test_method to testscape conversion
// 2011-04-14 armkhach Spr 133560 -Converted from DiagCriteria to tester->DLog().
// 2007-05-04 sfrost Added qtmu_channel_map reference
// 2006-11-14 lmullen Created.
//---------------------------------------------------------------------------------------------------------------------

#include "Qtmu/QtmuIDriver.h"

//-----------------------------------------------------------------------------
// ENUMS AND CONSTANTS
//-----------------------------------------------------------------------------

enum e_Comparators {
   COMP_VOL = 0,
   first_comparator = COMP_VOL,
   COMP_VOH = 1,
   last_comparator = COMP_VOH
} ;

// Direct Path, Indirect Path, 25V range, 100v range
const int Range_Count = 4;
enum e_Ranges {
   RANGE_DIRECT_2_8V,
   RANGE_INDIRECT_2_8V,
   RANGE_25V,
   RANGE_100V
};


//---------------------------------------------------------------------------------------------------------------------
// GLOBAL VARIABLES
//---------------------------------------------------------------------------------------------------------------------

extern bool ForceAll;

extern const int signalMap[];
extern const int triggerMap[];

extern const char *qtmu_channel_names[];
extern const char *qtmu_path_names[];
extern const char *qtmu_input_names[];

extern const char *qtmu_filter_names[];

extern const char *qtmu_comparator_names[];

extern bool tmu_present[QTMU_RIDER_CARDS_PER_BOARD];
extern bool DirectPathConnectivity[QTMU_TOTAL_INPUTS_PER_BOARD+1];
//Filters are referenced 1..3 so add 1
extern bool FilteredPathConnectivity[QTMU_TOTAL_INPUTS_PER_BOARD+1][QTMU_FILTERED_PATHS_PER_CHANNEL+1][QTMU_FILTERS_PER_CHANNEL];

extern int qtmu_channel_map[];


//-----------------------------------------------------------------------------
// FUNCTION PROTOTYPES
//-----------------------------------------------------------------------------

extern void printDriverFail (const char *functionName, int slot, int channel = TR_NO_INT);
extern bool getComparatorStatus (int slot, int input, int comparator);
extern void 
   setupOVISequence(int slot, const char *seqName, int range, double
      level, int rising, int pulse_count = 1);
extern int getTMUMeasured(unsigned int slot, unsigned int input, int wait_count);
extern int getCompStatus(int slot, int input, int comparator, const char *seqName);
extern bool level_search (int slot, int input, int comparator, int range, int invert,
   double ref_level, bool useSelfTest, double high_limit, double low_limit,
   double &midpoint, const char *seqName, int wait_count = 10);

//-----------------------------------------------------------------------------
// INLINE FUNCTIONS
//-----------------------------------------------------------------------------

inline bool isQtmuTriggerInput(int input) { 
   return (input == QTMU_TRIGGER1 || input == QTMU_TRIGGER2 || 
	   input == QTMU_TRIGGER3 || input == QTMU_TRIGGER4);
};

inline bool isQtmuAInput(int input) { 
   return (input == QTMU_SIGNAL1_A || input == QTMU_SIGNAL2_A || 
	   input == QTMU_SIGNAL3_A || input == QTMU_SIGNAL4_A);
}

inline bool isQtmuBInput(int input) { 
   return (input == QTMU_SIGNAL1_B || input == QTMU_SIGNAL2_B || 
	   input == QTMU_SIGNAL3_B || input == QTMU_SIGNAL4_B);
}

extern int  g_slot;
extern UINT g_pmuChan1;
extern UINT g_pmuChan2;
extern bool g_sysPhx;
