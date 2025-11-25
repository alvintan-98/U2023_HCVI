#if 0
$Header$

/******************************************************************
 *  Module:     rt_kalos_init.c
 *  Author:     Yingdong Li
 *  	        Copyright 1996, Credence System, Inc.
 *  Purpose:    This file contains the runtime library for kalos
 *              map-init entry routine and system init routines
 ******************************************************************/


$Log$
#endif

#include <iostream>
#include <fstream>
#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include "rt_system.h"

#include "CSCTHConfigMap.h"
#include <iomanip>

UINT g_hwconf_pac;


//
// First 0 to n_chnl address are programmed for each channel.
// clear up from location n_chnl to FIRST_PRE_DEF-1
// RT_VP_SYS_CH is programmed for all channels and UTILITY channels
// RT_VP_ALL_CH location is programmed for all channels
// RT_VP_EVEN_CH is programmed for even channels (0, 2, 4, 6...)
// RT_VP_ODD_CH is programmed for odd channels (1, 3, 5, ...)
// RT_VP_UTIL_0 up to RT_VP_UTIL_31 is for each utility channel
//
// Lisa: 7/20/2004  
// This function sets up the top of OMNI VPRAMs to a diagonal 
// pattern for channel 0 to channel 95 if board_offset is 0, or
// a diagonal pattern for channel 96 to 191 if board_offset is 1,
// or a diagonal pattern for channel 192 to 287 if board_offset
// is 2, etc.
//

STATUS
rt_vp_init(UINT board_offset) 
{
	UINT vp;
        UINT first_vp_on_this_board; // first normal channel on this board
        UINT last_vp_on_this_board; // last normal channel on this board
	int i, idx;
	UINT util_list[2];
        /* Lisa: 7/15/2004
	UINT* pinlist = (UINT*)malloc((N_CHNL+N_UTCHNL+1)*sizeof(UINT));
        */
	UINT* pinlist = (UINT*)malloc((N_BOARD_CHNL+N_BOARD_UTCHNL+1)*sizeof(UINT));
	ASSERT(pinlist);

#if 0
        printf("VP Init Start...\n");
#endif

	/*
	 * NULL vpin. After initialization select it to
	 * optimize hardware access.
	 */
	rt_vp_clear(RT_VP_NULL, RT_VP_NULL);
	rt_vp_set_vp(RT_VP_NULL);

	/* Channel diagonal */
	pinlist[0]=1;
        first_vp_on_this_board = board_offset * n_board_chnl;
        last_vp_on_this_board = (board_offset + 1) * n_board_chnl - 1;
	rt_vp_clear(0, last_vp_on_this_board);
	for ( vp = first_vp_on_this_board; vp <= last_vp_on_this_board ; vp++ )
	{
		pinlist[1]=vp;
		rt_vp_set_vp_map(vp, pinlist);
	
	}
	if ( g_tester_mapped ) {
		rt_vp_clear(last_vp_on_this_board+1, RT_VP_NULL-1);
		rt_vp_clear(RT_VP_NULL+1, S_OM_VP_RAM0-1);
	}

	/* ALL channels including utility channels 0&1*/
	pinlist[0] = n_board_chnl;
	for (i=0; i<n_board_chnl; i++)
		pinlist[i+1] = i + first_vp_on_this_board;
	for (i=0; i<n_omni*N_OMNI_UTCHNL; i++)
		pinlist[n_board_chnl+i+1] = RT_VP_UTIL_0 + board_offset * N_BOARD_UTCHNL + i;
	pinlist[0] += i;
	rt_vp_set_vp_map(RT_VP_SYS_CH, pinlist);

	/* ALL channels excluding utility channels */
	pinlist[0] = n_board_chnl; 
	rt_vp_set_vp_map(RT_VP_ALL_CH, pinlist);

	/*Even channels*/
	idx = 1;
	for (i=0; i<n_board_chnl; i++)
	{
		if ((i+1)&1)
		{
			pinlist[idx] = i + first_vp_on_this_board;
			idx++;
		}
	}
	pinlist[0] = idx - 1;
	rt_vp_set_vp_map(RT_VP_EVEN_CH, pinlist);

	/*ODD channels*/
	idx = 1;
	for (i=0; i<n_board_chnl; i++)
	{
		if ((i)&1)
		{
			pinlist[idx] = i + first_vp_on_this_board;
			idx++;
		}
	}
	pinlist[0] = idx - 1;
	rt_vp_set_vp_map(RT_VP_ODD_CH, pinlist);

	/* Utility channels*/
	idx = 1;
	util_list[0] = 1;
	for ( vp=RT_VP_UTIL_0; vp<RT_VP_UTIL_0+N_OMNI_UTCHNL*n_omni; vp++ )
	{
		util_list[1] = vp + board_offset * N_BOARD_UTCHNL;
		pinlist[idx] = util_list[1];
                idx++;
		rt_vp_set_vp_map(util_list[1], util_list);
	}
	pinlist[0] = idx - 1;
	rt_vp_set_vp_map(RT_VP_UTIL_ALL, pinlist);

	free(pinlist);
	return OK;
}    


/*
 * gls 3/30/03
 */
#if 0
STATUS
rt_cal_apply()
{

  UINT set;

   /*
   * load 5V DZ REF cal factor 
   */
  Kwrite(IC0, A_PMU_CAL_DAC4, calExtRef.valid ? calExtRef.vRef : 0x800);

  /* 
   *  PMU: force calset=FV,  measure calset=ADC_X1, load to slice 0 
   */
  rt_cal_ld_calPmu(IC0, CAL_PMU_FV);
  rt_cal_ld_calPmu(IC0, CAL_PMU_ADC);

  /* 
   *  Levels 
   */
    set=0; 
    rt_cal_ld_calLvl(set, RT_VP_ALL_CH, CAL_LVL_VIH);
    rt_cal_ld_calLvl(set, RT_VP_ALL_CH, CAL_LVL_VIL);
    rt_cal_ld_calLvl(set, RT_VP_ALL_CH, CAL_LVL_VOH);
    rt_cal_ld_calLvl(set, RT_VP_ALL_CH, CAL_LVL_VOL);
    rt_cal_ld_calLvl(set, RT_VP_ALL_CH, CAL_LVL_IOH_RNG0);
    rt_cal_ld_calLvl(set, RT_VP_ALL_CH, CAL_LVL_IOH_RNG1);
    rt_cal_ld_calLvl(set, RT_VP_ALL_CH, CAL_LVL_IOH_RNG2);
    rt_cal_ld_calLvl(set, RT_VP_ALL_CH, CAL_LVL_IOH_RNG3);
    rt_cal_ld_calLvl(set, RT_VP_ALL_CH, CAL_LVL_IOH_RNG4);
    rt_cal_ld_calLvl(set, RT_VP_ALL_CH, CAL_LVL_IOH_PNT0);
    rt_cal_ld_calLvl(set, RT_VP_ALL_CH, CAL_LVL_IOH_PNT1);
    rt_cal_ld_calLvl(set, RT_VP_ALL_CH, CAL_LVL_IOH_PNT2);
    rt_cal_ld_calLvl(set, RT_VP_ALL_CH, CAL_LVL_IOL_RNG0);
    rt_cal_ld_calLvl(set, RT_VP_ALL_CH, CAL_LVL_IOL_RNG1);
    rt_cal_ld_calLvl(set, RT_VP_ALL_CH, CAL_LVL_IOL_RNG2);
    rt_cal_ld_calLvl(set, RT_VP_ALL_CH, CAL_LVL_IOL_RNG3);
    rt_cal_ld_calLvl(set, RT_VP_ALL_CH, CAL_LVL_IOL_RNG4);
    rt_cal_ld_calLvl(set, RT_VP_ALL_CH, CAL_LVL_IOL_PNT0);
    rt_cal_ld_calLvl(set, RT_VP_ALL_CH, CAL_LVL_IOL_PNT1);
    rt_cal_ld_calLvl(set, RT_VP_ALL_CH, CAL_LVL_IOL_PNT2);
    rt_cal_ld_calLvl(set, RT_VP_ALL_CH, CAL_LVL_VT);
    rt_cal_ld_calLvl(set, RT_VP_ALL_CH, CAL_LVL_VIHH);

  /* 
   *  DPS
   */
    set=0;  
    rt_cal_ld_calDps(set, CAL_VCC0_MAIN);
    rt_cal_ld_calDps(set, CAL_VCC0_ALT);
    rt_cal_ld_calDps(set, CAL_VCC0_ILOCMP);
    rt_cal_ld_calDps(set, CAL_VCC0_IHICMP);
    rt_cal_ld_calDps(set, CAL_VCC0_ILIMIT);

    rt_cal_ld_calDps(set, CAL_VCC1_MAIN);
    rt_cal_ld_calDps(set, CAL_VCC1_ALT);
    rt_cal_ld_calDps(set, CAL_VCC1_ILOCMP);
    rt_cal_ld_calDps(set, CAL_VCC1_IHICMP);
    rt_cal_ld_calDps(set, CAL_VCC1_ILIMIT);

    rt_cal_ld_calDps(set, CAL_VPP0_MAIN);
    rt_cal_ld_calDps(set, CAL_VPP0_ALT);
    rt_cal_ld_calDps(set, CAL_VPP0_ILOCMP);
    rt_cal_ld_calDps(set, CAL_VPP0_IHICMP);
    rt_cal_ld_calDps(set, CAL_VPP0_ILIMIT);

    rt_cal_ld_calDps(set, CAL_VPP1_MAIN);
    rt_cal_ld_calDps(set, CAL_VPP1_ALT);
    rt_cal_ld_calDps(set, CAL_VPP1_ILOCMP);
    rt_cal_ld_calDps(set, CAL_VPP1_IHICMP);
    rt_cal_ld_calDps(set, CAL_VPP1_ILIMIT);


  /* 
   *  PE Clamps
   */
#ifdef RT_PMUDPS_CAL_STUB

  for (set=0; set<N_LVL_SETS; set++) { 
    rt_cal_ld_calClamp(set, CAL_VCH_MAIN);
    rt_cal_ld_calClamp(set, CAL_VCH_ALT);
    rt_cal_ld_calClamp(set, CAL_VCH_ALRM);
    rt_cal_ld_calClamp(set, CAL_VCL_MAIN);
    rt_cal_ld_calClamp(set, CAL_VCL_ALT);
    rt_cal_ld_calClamp(set, CAL_VCL_ALRM);
  }
#endif
  
  /*
   *  Timing 
   */ 
   /* move CVRN data from the structures to the HW */
   rt_cal_ld_calCvrn(RT_VP_SYS_CH, FALSE /* don't use the default_value */);

   /* move CAL_REG data from the structures to the HW */
   rt_cal_ld_calCalReg(RT_VP_SYS_CH, FALSE /* don't use the default_value */);

   /* move CAL_RAM data from the structures to the HW */
   rt_cal_ld_calCalRam(RT_VP_ALL_CH);

   /* move CLK10_CLK2P5 data from the structures to the HW */
   rt_cal_ld_CLK10_CLK2P5(FALSE /* don't use the default_value */);

  return OK;
}

#endif

/***********************************************************************
*
*               Initializing the Run-Time Operating Mode
*
************************************************************************/
/*
 * Run-time representation of kalos specifications
 * n_chnl, n_utchnl, n_omni, and n_emu can be overriden by the 
 * System Configuration
 */
int n_chnl;            /* number of normal channels per system      */
int n_utchnl;          /* number of utility channels per system     */
int n_omni;            /* number of omni chips per board            */
int n_emu;             /* number of MCFPGA chips per board          */
int n_pschnl;          /* same as n_utchnl                          */
int n_elchnl;          /* number of error logic channels            */
int n_boards;          /* number of boards i960 controls            */
int n_board_chnl;        /* number of normal channels per board       */
int n_board_utchnl;      /* number of utility channels per board      */

STATUS 
rt_init_vars()
{
    /* Lisa: 7/15/2004  multi-DPIN96 board system */
    csc::teOnlineMode tMode = (CSCTesterMode::getInstance())->getTesterMode();
    if ((tMode == csc::keOnline) || (tMode == csc::keOffline))
    {
        // g_tester_mapped is initialized as FALSE in rt_i960.cpp.
        g_tester_mapped = TRUE;
        CSCTHConfigMap *pTHConfig(CSCTHConfigMap::getInstance());
        CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
        n_chnl = 0;
        n_utchnl = 0;
        n_omni = 0;
        n_emu = 0;
        for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr)
                if (itr->second.get_m_instrumentType() == csc::keInstrumentType_DPin96) {
                    // Each DPin96 board has 2 OMNIs.
                    n_chnl += N_BOARD_CHNL;
                    n_utchnl += N_BOARD_UTCHNL;
                }
    }
    n_omni = N_OMNI;
    n_emu = N_EMU;
    n_board_chnl = N_BOARD_CHNL;
    n_board_utchnl = N_BOARD_UTCHNL;

#ifdef DSIM
        // DSIM can only simulate one DPIN96 board as of 7/16/004.
        // For simulation mode, get n_chnl and n_omni from DSIM user
        // input which was stored inside $DMD/dsim_temp_file.txt.
        if (((CSCTesterMode::getInstance())->getTesterMode()) == csc::keSimulation)
        {
           std::string filename = "dsim_temp_file.txt";
           std::string dmd_home = "$DMD";
           if (getenv("DMD") != 0)
              dmd_home = getenv("DMD");
           std::string pathname = dmd_home + "/" + filename;

           std::ifstream fin;
           fin.open(pathname.c_str(), std::ios_base::in);

           if (!fin.is_open()) {
              std::cerr << "Cannot open file " << pathname << " to read." << std::endl;
              exit(1);
           }
           
           fin >> n_chnl >> n_omni;

           fin.close();

           n_board_chnl = n_chnl;
           n_emu = n_omni;
              
	   n_utchnl  = n_omni*N_OMNI_UTCHNL;
           n_board_utchnl = n_utchnl;
        }
#endif

	n_pschnl  = n_utchnl;
	n_elchnl  = N_ELCHNL;
	n_boards  = 1;

	return OK;
}


