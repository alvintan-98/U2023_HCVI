/**********************************************************************
 * Module:  chk_regm_save_rstr.c
 *
 * Author:  Lan Hu (created on 9/7/00)
 *          Copyright 2000, Credence Systems Corporation
 *
 * Purpose: Kalos II Register/Memory Content Save/Restore
 *
 * Reference:  cd_sav_rest.c for Kalos I by Joseph Phan
 *
 * Notes:
 *          1. rewrite on 10/9/01.
 *
 **********************************************************************/

#include <stdlib.h>
#include "chk_regm_test.h"
#include <vector>
#include <string>
#include <iostream>
#include <memory>

/*
 * chk_regm_save_cent
 * chk_regm_save_chan
 * ------------------
 * SPR177669:  UINT* was changed to vector<UINT> to avoid memory leaks and
 * returning pointers to memory blocks that have possibly been freed.  The
 * vector<UINT> has the lifetime of the calling function.
 */
void chk_regm_save_chan(UINT asic, RtAddress reg, std::vector<UINT> &pData)
{
	UINT i;
	UINT vp; /* Virtual pin map address, the address to one line of 
			  * virtual pin RAM of which the bits, related to 
			  * selected channels, are enabled. */
	UINT size;

	pRT->w_rt_vp_get_vp(&vp); /* save vp */

	size = pRT->w_RtGetRegSize(reg);
	UINT *raw_ptr = cd_vplist.get();
	pData.resize((size * raw_ptr[0]));

	for (i = 0; i < raw_ptr[0]; i++) {
		/* save data for current channel */
		pRT->w_rt_vp_set_vp(raw_ptr[i+1]);
		pRT->w_K2burstread(asic, reg, 0, size, &(pData[size*i]));
	}

	pRT->w_rt_vp_set_vp(vp); /* restore vp */

	return ;
}

/*
 * chk_regm_rstr_cent
 * chk_regm_rstr_chan
 * See comments for chk_regm_save_chan
 * ------------------
 */
void chk_regm_rstr_chan(UINT asic, RtAddress reg, std::vector<UINT> &pData)
{
	UINT i;
	UINT vp;
	UINT size;

	pRT->w_rt_vp_get_vp(&vp); /* save vp */

	size = pRT->w_RtGetRegSize(reg);
	UINT *raw_ptr = cd_vplist.get();
	for (i = 0; i < raw_ptr[0]; i++) {
		/* restore data for current channel */
		pRT->w_rt_vp_set_vp(raw_ptr[i+1]);
		pRT->w_K2burstwrite(asic, reg, 0, size, &(pData[size*i]));
	}

	pRT->w_rt_vp_set_vp(vp); /* restore vp */

}

