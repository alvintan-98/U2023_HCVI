//
// Copyright (C) LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Paul Tomashevskyi
// Module: EVm_SystemReset.cxx
// Created: Mar 7, 2005
// Description:
//
// History:
//    03-07-05  ptomashe  Initial version
//    15-08-05  Alexei G. Switch back to MSD mode after reset


#include "std_cal.h"
#include "rtls_stubs.h"
#include "FX1_tester_specific.hxx"
#include "EVm_Clocks.h"

//from ev_load_std_cal

extern void init_levels_array (cal_base_class *cal_array, int size);

int msd_system_reset(ev_RTLS_sys_resources type)
{
	system_reset(type);
	EVm_SwitchToMSD();
	return 0;
};


void msd_apply_levels_cal(struct EVk_levels_cal_t* CalTable)
{
	evK_load_caltable(EVk_LEVELS_KEY,  CalTable,  sizeof(CalTable[0]),  MAX_TESTER_PINS_ARRAYSIZE, 0);	
}


void msd_save_levels_cal(struct EVk_levels_cal_t* CalTable)
{
	evK_save_std_cal (EVk_LEVELS_KEY,  CalTable,  0);
}

void msd_load_levels_cal(struct EVk_levels_cal_t* CalTable)
{
	evK_diskloadinit_std_cal(EVk_LEVELS_KEY,  CalTable,  0);
}

void msd_init_levels_cal(struct EVk_levels_cal_t* CalTable)
{
	init_levels_array (CalTable, MAX_TESTER_PINS_ARRAYSIZE);
}

void msd_reset_default_levels_cal()
{
	EVk_levels_cal_t CalTable[4096];
	msd_init_levels_cal(CalTable);
	msd_apply_levels_cal(CalTable);
}

void msd_use_levels_cal()
{
	EVk_levels_cal_t CalTable[4096];
	msd_load_levels_cal(CalTable);
	msd_apply_levels_cal(CalTable);
}


