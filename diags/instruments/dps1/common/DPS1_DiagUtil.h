#pragma once

/*************************************************************************\
* (c) Copyright 2015-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DPS1_DiagUtil.h
//
// Purpose: Utility functions for use by DPS1 diags.
//
// History:
//   11/10/2015              Created
//
//////////////////////////////////////////////////////////////////////////
#define	ALARM_CHECK_ENABLE		1

#include "XDB/Phoenix/derived/registers/PHX_DPS1.h"

namespace DCV {
	enum checkerMode {
		// Values correspond to integers used in the XML files, for task parameter
		// CCV_MODE.
		checker = 1,
		calibrate = 2,
		verify = 3,
	};


	unsigned long long const CAL_SW5_TO_CAL_SW16_CONNECT =
		static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SW5_TO_CAL_SW16_WE)        |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SW5_TO_CAL_SW16));
	unsigned long long const CAL_SW5_TO_REF3V0_CONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SW5_TO_REF3V0_WE)          |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SW5_TO_REF3V0);
	unsigned long long const CAL_SH_TO_LC_CAL_HS_CONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SH_TO_LC_CAL_HS_WE)        |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SH_TO_LC_CAL_HS);
	unsigned long long const CAL_SH_TO_HC_CAL_HS_CONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SH_TO_HC_CAL_HS_WE)        |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SH_TO_HC_CAL_HS);
	unsigned long long const CAL_SH_TO_2A_CAL_HS_CONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SH_TO_2A_CAL_HS_WE)        |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SH_TO_2A_CAL_HS);
	unsigned long long const CAL_SH_TO_8A_CAL_HS_CONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SH_TO_8A_CAL_HS_WE)        |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SH_TO_8A_CAL_HS);
	unsigned long long const SENSEP_BUS_TO_LC_CAL_HS_CONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_LC_CAL_HS_WE)    |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_LC_CAL_HS);
	unsigned long long const SENSEP_BUS_TO_HC_CAL_HS_CONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_HC_CAL_HS_WE)    |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_HC_CAL_HS);
	unsigned long long const CAL_FH_TO_HC_CAL_FH_SW8_CONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_HC_CAL_FH_SW8_WE)    |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_HC_CAL_FH_SW8);
	unsigned long long const CAL_FH_TO_HC_CAL_FH_SW7_CONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_HC_CAL_FH_SW7_WE)    |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_HC_CAL_FH_SW7);
	unsigned long long const CAL_FH_TO_HC_CAL_FH_SW6_CONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_HC_CAL_FH_SW6_WE)    |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_HC_CAL_FH_SW6);
	unsigned long long const CAL_FH_TO_CALP_CONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_CALP_WE)             |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_CALP);
	unsigned long long const CAL_FH_TO_LC_CAL_FH_CONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_LC_CAL_FH_WE)        |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_LC_CAL_FH);
	unsigned long long const CAL_FH_TO_HC_CAL_FH_SW3_CONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_HC_CAL_FH_SW3_WE)    |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_HC_CAL_FH_SW3);
	unsigned long long const SENSEP_BUS_TO_2A_CAL_HS_CONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_2A_CAL_HS_WE)    |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_2A_CAL_HS);
	unsigned long long const SENSEP_BUS_TO_8A_CAL_HS_CONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_8A_CAL_HS_WE)    |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_8A_CAL_HS);

	unsigned long long const CAL_SW5_TO_CAL_SW16_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SW5_TO_CAL_SW16_WE);
	unsigned long long const CAL_SW5_TO_REF3V0_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SW5_TO_REF3V0_WE);
	unsigned long long const CAL_SH_TO_LC_CAL_HS_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SH_TO_LC_CAL_HS_WE);
	unsigned long long const CAL_SH_TO_HC_CAL_HS_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SH_TO_HC_CAL_HS_WE);
	unsigned long long const CAL_SH_TO_2A_CAL_HS_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SH_TO_2A_CAL_HS_WE);
	unsigned long long const CAL_SH_TO_8A_CAL_HS_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SH_TO_8A_CAL_HS_WE);
	unsigned long long const SENSEP_BUS_TO_LC_CAL_HS_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_LC_CAL_HS_WE);
	unsigned long long const SENSEP_BUS_TO_HC_CAL_HS_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_HC_CAL_HS_WE);
	unsigned long long const CAL_FH_TO_HC_CAL_FH_SW8_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_HC_CAL_FH_SW8_WE);
	unsigned long long const CAL_FH_TO_HC_CAL_FH_SW7_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_HC_CAL_FH_SW7_WE);
	unsigned long long const CAL_FH_TO_HC_CAL_FH_SW6_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_HC_CAL_FH_SW6_WE);
	unsigned long long const CAL_FH_TO_CALP_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_CALP_WE);
	unsigned long long const CAL_FH_TO_LC_CAL_FH_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_LC_CAL_FH_WE);
	unsigned long long const CAL_FH_TO_HC_CAL_FH_SW3_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_HC_CAL_FH_SW3_WE);
	unsigned long long const SENSEP_BUS_TO_2A_CAL_HS_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_2A_CAL_HS_WE);
	unsigned long long const SENSEP_BUS_TO_8A_CAL_HS_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_8A_CAL_HS_WE);

	unsigned long long const CAL_SWITCH_LOW_DISCONNECT_ALL =
		static_cast<unsigned long long>(
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SW5_TO_CAL_SW16_WE)        |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SW5_TO_REF3V0_WE)         |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SH_TO_LC_CAL_HS_WE)       |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SH_TO_HC_CAL_HS_WE)       |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SH_TO_2A_CAL_HS_WE)       |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_SH_TO_8A_CAL_HS_WE)       |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_LC_CAL_HS_WE)   |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_HC_CAL_HS_WE)   |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_HC_CAL_FH_SW8_WE)   |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_HC_CAL_FH_SW7_WE)   |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_HC_CAL_FH_SW6_WE)        |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_CALP_WE)            |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_LC_CAL_FH_WE)       |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_CAL_FH_TO_HC_CAL_FH_SW3_WE)   |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_2A_CAL_HS_WE)   |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_LO_SENSEP_BUS_TO_8A_CAL_HS_WE));

	unsigned long long const P5V0_TO_20MA_FET_ON_CONNECT =
		static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_20MA_FET_ON_WE)       |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_20MA_FET_ON)) << 32;
	unsigned long long const P5V0_TO_200MA_FET_ON_CONNECT =
		static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_200MA_FET_ON_WE)      |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_200MA_FET_ON)) << 32;
	unsigned long long const P5V0_TO_2A_FET_ON_CONNECT =
		static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_2A_FET_ON_WE)         |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_2A_FET_ON)) << 32;
	unsigned long long const P5V0_TO_8A_FET_ON_CONNECT =
		static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_8A_FET_ON_WE)         |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_8A_FET_ON)) << 32;
	unsigned long long const P5V0_TO_2MA_LD_CONNECT =
		static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_2MA_LD_WE)            |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_2MA_LD)) << 32;
	unsigned long long const P5V0_TO_200UA_LD_CONNECT =
		static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_200UA_LD_WE)          |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_200UA_LD)) << 32;
	unsigned long long const CAL_FL_TO_SW26_CONNECT =
		static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_CAL_FL_TO_SW26_WE)  |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_CAL_FL_TO_SW26)) << 32;
	unsigned long long const GND_TO_20UA_LD_CONNECT =
		static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_GND_TO_20UA_LD_WE)            |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_GND_TO_20UA_LD)) << 32;
	unsigned long long const CAL_SL_TO_LC_CAL_LS_CONNECT =
		static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_CAL_SL_TO_LC_CAL_LS_WE)       |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_CAL_SL_TO_LC_CAL_LS)) << 32;
	unsigned long long const CAL_SL_TO_HC_CAL_LS_CONNECT =
		static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_CAL_SL_TO_HC_CAL_LS_WE)       |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_CAL_SL_TO_HC_CAL_LS)) << 32;
	unsigned long long const CAL_SL_TO_8A_CAL_LS_CONNECT =
		static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_CAL_SL_TO_8A_CAL_LS_WE)       |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_CAL_SL_TO_8A_CAL_LS)) << 32;
	unsigned long long const CAL_SL_TO_2A_CAL_LS_CONNECT =
		static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_CAL_SL_TO_2A_CAL_LS_WE)       |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_CAL_SL_TO_2A_CAL_LS)) << 32;
	unsigned long long const SENSEN_BUS_TO_LC_CAL_LS_CONNECT =
		static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_LC_CAL_LS_WE)   |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_LC_CAL_LS)) << 32;
	unsigned long long const SENSEN_BUS_TO_HC_CAL_LS_CONNECT =
		static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_HC_CAL_LS_WE)   |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_HC_CAL_LS)) << 32;
	unsigned long long const SENSEN_BUS_TO_8A_CAL_LS_CONNECT =
		static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_8A_CAL_LS_WE)   |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_8A_CAL_LS)) << 32;
	unsigned long long const SENSEN_BUS_TO_2A_CAL_LS_CONNECT =
		static_cast<unsigned long long>((LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_2A_CAL_LS_WE)   |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_2A_CAL_LS)) << 32;

	unsigned long long const P5V0_TO_20MA_FET_ON_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_20MA_FET_ON_WE) << 32;
	unsigned long long const P5V0_TO_200MA_FET_ON_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_200MA_FET_ON_WE) << 32;
	unsigned long long const P5V0_TO_2A_FET_ON_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_2A_FET_ON_WE) << 32;
	unsigned long long const P5V0_TO_8A_FET_ON_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_8A_FET_ON_WE) << 32;
	unsigned long long const P5V0_TO_2MA_LD_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_2MA_LD_WE) << 32;
	unsigned long long const P5V0_TO_200UA_LD_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_200UA_LD_WE) << 32;
	unsigned long long const CAL_FL_TO_SW26_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_CAL_FL_TO_SW26_WE) << 32;
	unsigned long long const GND_TO_20UA_LD_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_GND_TO_20UA_LD_WE) << 32;
	unsigned long long const CAL_SL_TO_LC_CAL_LS_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_CAL_SL_TO_LC_CAL_LS_WE) << 32;
	unsigned long long const CAL_SL_TO_HC_CAL_LS_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_CAL_SL_TO_HC_CAL_LS_WE) << 32;
	unsigned long long const CAL_SL_TO_8A_CAL_LS_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_CAL_SL_TO_8A_CAL_LS_WE) << 32;
	unsigned long long const CAL_SL_TO_2A_CAL_LS_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_CAL_SL_TO_2A_CAL_LS_WE) << 32;
	unsigned long long const SENSEN_BUS_TO_LC_CAL_LS_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_LC_CAL_LS_WE) << 32;
	unsigned long long const SENSEN_BUS_TO_HC_CAL_LS_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_HC_CAL_LS_WE) << 32;
	unsigned long long const SENSEN_BUS_TO_8A_CAL_LS_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_8A_CAL_LS_WE) << 32;
	unsigned long long const SENSEN_BUS_TO_2A_CAL_LS_DISCONNECT =
		static_cast<unsigned long long>(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_2A_CAL_LS_WE) << 32;

	unsigned long long const CAL_SWITCH_HIGH_DISCONNECT_ALL = static_cast<unsigned long long>(
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_20MA_FET_ON_WE)        |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_200MA_FET_ON_WE)       |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_2A_FET_ON_WE)          |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_8A_FET_ON_WE)          |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_2MA_LD_WE)             |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_P5V0_TO_200UA_LD_WE)           |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_CAL_FL_TO_SW26_WE)   |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_GND_TO_20UA_LD_WE)             |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_CAL_SL_TO_LC_CAL_LS_WE)        |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_CAL_SL_TO_HC_CAL_LS_WE)        |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_CAL_SL_TO_8A_CAL_LS_WE)        |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_CAL_SL_TO_2A_CAL_LS_WE)        |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_LC_CAL_LS_WE)    |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_HC_CAL_LS_WE)    |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_8A_CAL_LS_WE)    |
		(LTXC::PHX_DPS1::SEG1::HHOG::CAL_SW_HI_SENSEN_BUS_TO_2A_CAL_LS_WE)) << 32;

	unsigned long long const CAL_FH_TO_HC_CAL_FH_CONNECT =
		CAL_FH_TO_HC_CAL_FH_SW8_CONNECT | CAL_FH_TO_HC_CAL_FH_SW7_CONNECT | CAL_FH_TO_HC_CAL_FH_SW6_CONNECT | CAL_FH_TO_HC_CAL_FH_SW3_CONNECT;

	unsigned long long const CAL_FH_TO_HC_CAL_FH_DISCONNECT =
		CAL_FH_TO_HC_CAL_FH_SW8_DISCONNECT | CAL_FH_TO_HC_CAL_FH_SW7_DISCONNECT | CAL_FH_TO_HC_CAL_FH_SW6_DISCONNECT | CAL_FH_TO_HC_CAL_FH_SW3_DISCONNECT;
}

class DPS1DcvUtil {
	public:

		// Enum values for connectCalBusToBackplane()
		// They contain the exact registers bit values (plus write enable mask).
		enum DPS1CalBusConnections {

			// CAL_BUS_DISCONNECT = all relays open
			CAL_BUS_DISCONNECT =
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_HF_WE  ) |
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_HS_WE  ) |
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_LF_WE  ) |
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_LS_WE  ) |
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_G_WE  ),

			// CAL_BUS_CONNECT = all relays closed
			CAL_BUS_CONNECT =
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_HF_WE  ) |
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_HF )     |
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_HS_WE  ) |
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_HS )     |
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_LF_WE  ) |
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_LF )     |
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_LS_WE  ) |
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_LS ),
			CAL_BUS_HF_CONNECT =
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_HF_WE  ) |
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_HF ),
			CAL_BUS_HS_CONNECT =
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_HS_WE  ) |
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_HS ),
			CAL_BUS_LF_CONNECT =
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_LF_WE  ) |
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_LF ),
			CAL_BUS_LS_CONNECT =
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_LS_WE  ) |
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_LS ),
			CAL_BUS_G_CONNECT =
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_G_WE  )  |
				(LTXC::PHX_DPS1::SEG0::CPIN::CALBUS_G )
		};

		enum DPS1MeasureSourceMux {
			DPS1MeasureCurrent = 0,
			DPS1MeasureVoltage = 1,
			DPS1MeasureCalbus  = 2,
			DPS1MeasureCalRes  = 3,
		};

		// This function will apply time delay in uSec after all the register r/w are completed.
		// Theoretically the delay time is independent from the CPU speed.
		static void hdwWait(const utl_IPinML iPins, int delay);
		static void hdwWait(int slot, int delay);

		// This function connects the DPS1 board cal bus to the backplane calbus.
		// Up to 5 relays are closed (or opened) with a single register write
		// to hardware. Note: the "Guard" relay does nothing and should not be closed.
		// ARGS:
		// 	 pins
		// 	   specifies which DPS1 board to connect to the cal bus.  The
		// 	   connection will be made for all boards (slots) represented in the
		// 	   pin list.  Multiple pins on the same board (slot) will be ignored.
		//   state
		//     The value to be written to the register.
		//     For convenience, the DPS1CalBusConnections enum, above,
		//     contains the most interesting combinations
		// RETURN:
		//   true for success, false for failure.
		//   Error conditions are reported via UTL_ReportError.
		static bool connectCalBusToBackplane(const utl_IPinML &iPins, unsigned int state);

		// This function connects the DPS1 board cal bus to the daughterboard cal
		// bus.  There are 2 switches that control this connection:
		//    U010 pin 13 - Cal FH to daugherboard Cal+
		//    U019 pins 19-20 - backplane CAL_SL to CAL_LO_SNS
		//    U019 pins 13-14 - CAL_LO_SNS to per-channel SENSEn_BUS (mezz)
		// Cal FL is wired directly to the daugherboard (not switched), and cal SH
		// is not used on the daugherboard, as far as I can tell.
		// ARGS:
		// 	 pins
		// 	   specifies which DPS1 board to control.  The connection will be made
		// 	   for all boards (slots) represented in the pin list.  Multiple pins
		// 	   on the same board (slot) will be ignored.
		//   state
		//     true to connect, false to disconnect.
		// RETURN:
		//   Error conditions will result in exceptions.
		static void connectCalBusToDaughterboard(const utl_IPinML &iPins, bool const state);

		// Select the Measure Source mux input on the DPS1 daughterboard.
		// ARGS:
		// 	 pins
		// 	   specifies which DPS1 channels to control.  The connection will be made
		// 	   for all boards (slots) represented in the pin list.
		//   state
		//     Measure current, voltage, cal bus, or cal resistor voltage,
		//     according to the enum value.
		// RETURN:
		//   Error conditions will result in exceptions.
		static void setMeasureSourceMux(const utl_IPinML &cagePins, DPS1MeasureSourceMux state);

		static DPS1DcvUtil *getInstance() { return 0; }; // NULL works fine

		enum DPS1ToCalResistorConnections {
			CAL_RESISTOR_300K_CONNECT = 0,
			CAL_RESISTOR_30K_CONNECT,
			CAL_RESISTOR_3K_CONNECT,
			CAL_RESISTOR_300_CONNECT,
			CAL_RESISTOR_30_CONNECT,
			CAL_RESISTOR_3_CONNECT,
			CAL_RESISTOR_0P1875_CONNECT,
			CAL_RESISTOR_0P2_CONNECT,
			CAL_RESISTOR_DISCONNECT_ALL
		};

		// Connect the selected cal resistor of the selected DPS1 to board force wires
		// and sense wires. 
		//
		// 	 pins
		// 	   specifies which DPS1 board to connect to the cal bus.  The
		// 	   connection will be made for all boards (slots) represented in the
		// 	   pin list.  Multiple pins on the same board (slot) will be ignored.
		//   state
		//     The value to be written to the register.
		//     For convenience, the DPS1CalResistorConnections enum, above,
		//     contains the most interesting combinations
		// RETURN:
		//   true for success, false for failure.
		//   Error conditions are reported via UTL_ReportError.
		static bool ConnectCalResistorToBoardCalBus(const utl_IPinML &ipins, DPS1ToCalResistorConnections state);

		static bool ConnectChSensePToHcCalResistor(const utl_IPinML &iPins, unsigned int state);
		static bool ConnectChSenseNToHcCalResistor(const utl_IPinML &iPins, unsigned int state);

		// This function selects the DPS1 per-channel voltage force to use local
		// (per-channel) or remote (cal bus) sense.
		// Schematic:  connects VSENSEp_CH to FORCEp_DISCONNECT or SENSEp_BUS 
		// ARGS:
		//   pins
		//     specifies which DPS1 channels to connect / disconnect.
		//   localSense
		//      true  = use local Sense (FORCEp_DISCONNECT on the schematic)
		//      false = use cal bus (SENSEp_BUS on the schematic)
		// RETURN:
		//   Error conditions will result in exceptions.
		static void SelectLocalSense(const utl_IPinML &ipins, bool local);

		// This function connects or disconnects the HC (high-current) cal bus to each
		// channel. Note - The LC (low-current) Cal Bus connection state is always the
		// inverse of the HC Cal Bus. 
		// Schematic:  see HC_CAL_BUS, CAL_CONNECT_EN, CAL_HIGH_EN, HCAL_SW_CH
		// ARGS:
		//   pins
		//     specifies which DPS1 channels to connect / disconnect.
		//   state
		//     true = connnect to HC Cal Bus (LC Cal Bus is disconnected)
		//     false = disconnnect from HC Cal Bus (LC Cal Bus is connected)
		// RETURN:
		//   Error conditions will result in exceptions.
		static void connectHCCalBus(const utl_IPinML &ipins, bool state);

		// These functions turn on or off the Range Gate and output gate FET
		// switches Q2007, Q2008, Q2009.  
		// ARGS:
		//   pins
		//     specifies which DPS1 channels to gate on or off.
		//   state
		//      true  = gate on
		//      false = gate off
		// RETURN:
		//   Error conditions will result in exceptions.
		static void rangeGateControl(const utl_IPinML &ipins, bool state);
		static void outputGateControl(const utl_IPinML &ipins, bool state);

		// Enable or disable the per-channel current sink feature.
		// This is needed for normal DPS operation, but it gets in the
		// way of FV calibration.
		// Schematic:
		//   Turn off c33_ISNK_DISABLE_CH (U2015.1)  
		// ARGS:
		//   pins
		//     specifies which DPS1 channels to enable / disable.
		//   enable
		//     true = enable current sinking
		//     false = disable current sinking
		// RETURN:
		//   Error conditions will result in exceptions.
		static void enableCurrentSinking(const utl_IPinML &ipins, bool enable);

		// Enable the low current range output to mezzanine board.  This turns on
		// or off the FETs Q2004.
		// Schematic:
		//   Turn off c33_IDDQ_EN_CH (U2002.10)
		// ARGS:
		//   pins
		//     specifies which DPS1 channels to enable / disable.
		//   enable
		//     true  = enable FORCEp_DISCONNECT to LOW_RNG_OUT_CH
		//     false = disable FORCEp_DISCONNECT to LOW_RNG_OUT_CH
		// RETURN:
		//   Error conditions will result in exceptions.
		static void enableLowRangeOutput(const utl_IPinML &ipins, bool enable);

		// The function is used to setup 32 switches on cal support circuitries.
		// After writing the requested value out to the board, the PROG bit in
		// CAL_SW_CSR will be asserted to write to the switches.  This ensures
		// that all switch changes happen in parallel (as much as the hardware
		// design allows).
		//
		//   pins
		//     specifies which DPS1 board to connect to the cal bus.  The
		//     connection will be made for all boards (slots) represented in the
		//     pin list.  Multiple pins on the same board (slot) will be ignored.
		//   data
		//     The value to be written to the the register CAL_SW_LO and/or
		//     CAL_SW_HI.  For convenience, the constant defintions above
		//     contain the most interesting combinations, but any valid binary
		//     value can be used.  The 64-bit data will be masked and shifted before
		//     writing out to the 32-bit hardware registers.
		// RETURN:
		//   Error conditions will result in timeout.
		static bool setupCalSupportSwitches(
				const utl_IPinML &ipins, 
				unsigned long long data
				);

		// This function is used to control FET of the IDDQ connect output port 
		//
		// pins
		// 	 Specifies the DPS1 channels to connect its IDDQ to the output port.
		// enable
		//   true  = Connect IDDQ to output port
		//   false = Disconnect IDDQ to output port
		// RETURN:
		static void enableIddqToOutput(const utl_IPinML &ipins, bool enable);


		// Check any of the alarm signals are on. At the end of routine will clean
		// up the triggered alarm siganls.
		// This routine usually is called after measurement is made.
		//
		// pins
		// 	 Specifies the DPS1 channels to detect alarm siganls
		// test_id
		//   Specify the test ID of fail messages.
		static void AlarmClear(const utl_IPinML &ipins);
		static void AlarmCheck(const utl_IPinML &ipins, int test_id, bool test_clamp = false, bool ignore_Kelvin = false);

}; 	// end of class DPS1DcvUtil

namespace PowerMonTest {

  struct mydcvPwrMonChInfo {
    const int         channelNum;     // Monitor channel (0-11)
    const std::string voltageName;    // voltage name
    bool              powerDownTest;  // true=power down testID condition
    double            voltageExpt;    // expected voltage
    double            volLowLimit;    // low limit voltage
    double            volHighLimit;   // high limit voltage
    double            factor;         // Factor of reading
  };
  
  struct mydcvPwrMonInfo {
    const std::string partName;       // part name: the name of Power Monitor Controller, ie: "MAX16046"
    const std::string busName;        // bus name
    const int         devAddr;        // device address
    const size_t      numOfChToTest;  // total number of channels to test
    const mydcvPwrMonChInfo * const chanList; // Pointer to first array element
  };

  class MyDcvPowerMonitor
  {
  private:
    static bool PwrMonTest_MAX16046(const mydcvPwrMonInfo &pwrMonInfo, const utl_IPinML &pinsToTest, const int verbose);
  
  public:
    static bool doPowerMonitorTest(const mydcvPwrMonInfo &pwrMonInfo, const utl_IPinML &pinsToTest, const int verbose = 0);
  };
}
