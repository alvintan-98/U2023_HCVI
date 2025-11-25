/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: exec_globals_Stage3.cxx

	Created: Don Organ 10/25/93
		Split out from exec_globals for the Staged Build.

	History:
		10-25-93	DVO	Broke out of exec_globals.cxx
		07-14-94        vas     Added rtls_tpas_used
		 3-9-2004    BB Added TMU_cal_factors

 ***************************************************************************/

#include <wtdts2070.hxx>

ev_sys_bid ev_sys_BID[MAX_TPA];			// configuration board ID arrays for the TPAs

int rtls_dlog_pin_def;                          // pin def used for RTLSs with datalogging
ev_tpa_num rtls_tpas_used;                      // TPAs involved in RTLS execution

TMU_cal_struct TMU_cal_factors;  // moved this here from wtdts2070.hxx because of multiple def's problem in gcc port -Brune
