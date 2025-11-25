//
// Copyright (c) 2004 Ltx corp.
// All Rights Reserved
//

//Return value is -1 if pecfx does not have virtual slot assigned/ there is no pecfx assigned for this virtual slot.

#include <mtplib/system_reset_flags.h> //for SystemReset()
#include <std_cal.h> // for EVk_levels_cal_t

int msd_system_reset(ev_RTLS_sys_resources type);

void msd_apply_levels_cal(EVk_levels_cal_t*);
void msd_save_levels_cal(EVk_levels_cal_t*);
void msd_load_levels_cal(EVk_levels_cal_t*);
void msd_init_levels_cal(struct EVk_levels_cal_t* CalTable);
void msd_reset_default_levels_cal();
void msd_use_levels_cal();
