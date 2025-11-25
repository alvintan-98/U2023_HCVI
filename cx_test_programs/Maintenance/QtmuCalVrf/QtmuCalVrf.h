#pragma once
/*************************************************************************\
* (c) Copyright 2011-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// =========================================================================
// Qtmu Calibration Test Program file
// ========================================================================= 
// 20110523 - SPR 135014 vkurkchi
//    File created
////////////////////////////////////////////////////////////

#include "IDrivers.h"

#include <climits>


extern UINT g_slot;

extern BOOL InitializeMeter(void);

bool      OviTest(unsigned int slot);
int       getTMUMeasured(unsigned int slot, unsigned int input, int wait_count);
bool      getComparatorStatus (int slot, int input, int comparator);
bool      level_search (int slot, int input, int comparator, int range, int invert,
			   double ref_level, bool useSelfTest, double high_limit, double low_limit,
			   double &midpoint, const char *seqName, int wait_count = 10);
void      printDriverFail (const char *functionName, int slot, int channel = TR_NO_INT);
void      setupOVISequence(int slot, const char *seqName,
			int range, double level, bool rising, int pulse_count = 1);
void      setupTHCTL(int slot, int range, double level, bool rising, int input);
int       getCompStatus(int slot, int input, int comparator, const char *seqName);
void	  calculateCalResistor(int slot, double level, double *calRes);
int       getCompStatusPhx(int slot, int input, int comparator, double level, int range, int rising, double calRes);
CCV_STATE QtmuCalibration(unsigned int slot);

enum e_Comparators {
	COMP_VOL = 0,
	COMP_VOH = 1
};

