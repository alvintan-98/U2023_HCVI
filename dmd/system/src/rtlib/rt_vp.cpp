/**********************************************************************
 *  Module:     rt_vp.c
 *  Author:     Lan Hu
 *  	        Copyright 1996-2001, Credence System, Inc.
 *  Purpose:    This file contains the runtime library for Kalos2
 *              Virtual Pin Map (VPMAP)
 *  Note:       rt_vp_set/get_vp_ram() have been tested.
 *
 **********************************************************************/


#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "system/src/rtlib/rt_pg_internal.h"
#include "rt_system.h"
#include "rt_i960.h"

static BOOL _is_valid_set_vp_map(UINT, UINT *, const char *);
static void _set_omni_vp_map    (UINT, UINT *);


/*---------------------------------------------------------------------
 *
 *  Name:       rt_vp_set_vp()
 *  Returns:    ERROR when vp not in 0:8191 range
 *              Kalos 2 VP RAM size is 8K (as of 6/1/01)
 *  Synopsis:   This function is used to do a global send to write to 
 *              A_CHAN_REG. It sets the VP map address.
 */

STATUS rt_vp_set_vp(UINT vp) 
{
	extern UINT g_rwi_chnls_active;
	if (!rt_is_valid_value(vp, S_VPRAM - 1, "vp", "rt_vp_set_vp"))
		return ERROR;
	K2write(OMNI, R_CHAN_REG, vp);
        /* lisa
	K2write(IC, R_CHAN_REG, vp); */
	if (g_tester_mapped) // gls 10/2/03 || CfgGetSysInfo(CFG_KSIMKWRITETYPE)==KS_ACCURATE)
		g_rwi_chnls_active = vp!=RT_VP_NULL;
	else
		g_rwi_chnls_active = FALSE;

	return OK;
}

/*---------------------------------------------------------------------
 *
 *  Name:       rt_vp_get_vp()
 *  Returns:    ERROR when vp is NULL pointer
 *  Synopsis:   This function is used to read the VP map address.
 */

STATUS rt_vp_get_vp(UINT *vp) 
{
	if (rt_is_null_pointer(vp, "vp", "rt_vp_get_vp"))
		return ERROR;
	*vp = K2read(OMNI, R_CHAN_REG);
	return OK;
}

/*---------------------------------------------------------------------
 *
 *  Name:       rt_vp_set_vp_map()
 *  Returns:    ERROR when vp is out of range
 *  Synopsis:   This function is used to create a vp for the VP map.
 *              It creates the vp at VP map location = vp.  The content
 *              of this vp is based on flex array pinlist.
 */

STATUS rt_vp_set_vp_map(UINT vp, UINT *pinlist) 
{
	if (!_is_valid_set_vp_map(vp, pinlist, "rt_vp_set_vp_map"))
		return ERROR;

  /* load Omni VP MAP */
  _set_omni_vp_map(vp, pinlist);

  /* load ANC VP MAP */
  /* lisa
  _set_anc_vp_map(vp, pinlist);
  */

  return OK;
}


BOOL _is_valid_set_vp_map(UINT vp, UINT *pinlist, const char *funcName)
{
	UINT i;

	if (!rt_is_valid_value(vp, S_VPRAM - 1, "vp", funcName))
		return FALSE;
	if (rt_is_null_pointer(pinlist, "pinlist", funcName)) 
		return FALSE;
	if (!rt_is_valid_value(pinlist[0], n_chnl+n_utchnl, "pinlist[0]", funcName))
		return FALSE;
	for (i = 0; i < pinlist[0]; i++) {
		if (!rt_is_valid_chnl(pinlist[i+1], "pinlist", funcName))
			return FALSE;
	}

	return TRUE;
}

/*
 * _set_omni_vp_map
 * ----------------
 * This internal function is used to load the Omni VP MAPs with 
 * channel group pinlist on address vp.
 *
 * Need two databus access for each Omni to load all 48 bits.
 * Both VP RAM0 and VP RAM1 are 24 bits wide.
 */

void _set_omni_vp_map(UINT vp, UINT *pinlist)
{
	UINT i;
        /* Lisa: 7/16/2004 for multi-DPIN96-board config, 
           omni_offset is equal to either OMNI0 or OMNI1 
         */
	UINT omni_offset; 
	UINT chan;
	UINT hi[N_OMNI] = {0};
	UINT lo[N_OMNI] = {0};

	for (i = 1; i <= pinlist[0]; i++)
	{
		if (pinlist[i]<RT_VP_UTIL_0)
		{
                        /* Lisa: 7/16/2004 multi-DPIN96-board config
			omni_offset = pinlist[i] / N_OMNI_CHNL;
                        */
			omni_offset = pinlist[i] / N_OMNI_CHNL % N_OMNI;
			chan = pinlist[i] % N_OMNI_CHNL;
		}
		else
		{
			UINT util = pinlist[i]-RT_VP_UTIL_0;
                        /* Lisa: 7/16/2004 multi-DPIN96-board config
			omni_offset = util/N_OMNI_UTCHNL;
                        */
			omni_offset = util / N_OMNI_UTCHNL% N_OMNI;
			chan = N_OMNI_CHNL + (util%N_OMNI_UTCHNL);
		}
		if (chan < RT_VP_RAM0_WDTH)
			lo[omni_offset] |= 1 << chan;
		else 
			hi[omni_offset] |= 1 << (chan - RT_VP_RAM0_WDTH);
	}

	for (i = 0; i < n_omni; i++) {
		K2writeOffset(OMNI0 + i, R_OM_VP_RAM0, vp, lo[i]);
		K2writeOffset(OMNI0 + i, R_OM_VP_RAM1, vp, hi[i]);
	}
}


//* number of analog channels per register */
#define S_ANCWORD 16

#define N_ANCWORD 4

/* number of VP words for normal channels (per controller) */
#define N_NORMWORDS 3

/* number of VP words for utility channels (per controller) */
#define N_UTILWORDS 1
/*---------------------------------------------------------------------
 *
 *  Name:       rt_vp_clear(UINT first_vp, UINT last_vp)
 *  Returns:    STATUS
 *  Synopsis:   Zeros out a range of VP memory from [first_vp,last_vp].
 */

STATUS
rt_vp_clear(UINT first_vp, UINT last_vp)
{
	int nElem;
	UINT* pZeros;

	if (!rt_is_valid_value(first_vp, S_VPRAM - 1, "first_vp", "rt_vp_clear"))
		return ERROR;
	if (!rt_is_valid_value(last_vp, S_VPRAM - 1, "last_vp", "rt_vp_clear"))
		return ERROR;
	if (first_vp>last_vp)
	{
		UINT tmp=first_vp;
		first_vp=last_vp;
		last_vp=tmp;
	}

	nElem = last_vp - first_vp + 1;

	/*
	 * Clear the OMNI vp ram
	 */
	pZeros = (UINT*)malloc(nElem*sizeof(UINT));
	if (pZeros==NULL)
	{
		printf("rt_vp_clear: malloc failed\n");
		return ERROR;
	}
	memset(pZeros,0,nElem*sizeof(UINT));
	K2burstwrite(OMNI,R_OM_VP_RAM0,first_vp,nElem,pZeros);
	K2burstwrite(OMNI,R_OM_VP_RAM1,first_vp,nElem,pZeros);
	free(pZeros);

#if 0 //lisa
	/*
	 * Clear the analog vp ram
	 */
	pZeros = (UINT*)malloc(nElem*sizeof(UINT)*N_ANCWORD);
	if (pZeros==NULL)
	{
		printf("rt_vp_clear: malloc failed\n");
		return ERROR;
	}
	memset(pZeros,0,nElem*N_ANCWORD*sizeof(UINT));
	K2burstwrite(IC,R_ANC_VP_MAP_RAM, first_vp*N_ANCWORD,nElem*N_ANCWORD,pZeros);
	free(pZeros);
#endif

	return OK;
}

/*
 * gls 3/31/04
 */
#if 0
/*---------------------------------------------------------------------
 *
 *  Name:       _set_anc_vp_map()
 *  Returns:    none
 *  Synopsis:   This internal function is used to load the Analog Controller
 *              VP MAP at address vp to the channel group of pinlist.
 *
 *              Need 4 CPU access to write all 48(64) bits.  Each CPU access
 *              can only write 16 channels worth of data.  
 */


void
_set_anc_vp_map(UINT vp, UINT *pinlist) 
{
	UINT i;
	UINT anc_offset;
	UINT chan;
	UINT access0[N_OMNI] = {0};
	UINT access1[N_OMNI] = {0};
	UINT access2[N_OMNI] = {0};
	UINT access3[N_OMNI] = {0};

	for (i = 1; i <= pinlist[0]; i++)
	{
		if (pinlist[i]<RT_VP_UTIL_0)
		{
			anc_offset = pinlist[i] / N_OMNI_CHNL;
			chan = pinlist[i] % N_OMNI_CHNL;
		}
		else
		{
			UINT util = pinlist[i]-RT_VP_UTIL_0;
			anc_offset = util/N_OMNI_UTCHNL;
			chan = N_OMNI_CHNL + (util%N_OMNI_UTCHNL);
		}

		if (chan < S_ANCWORD)
			access0[anc_offset] |= 1 << chan;
		else if (chan < S_ANCWORD*2)
			access1[anc_offset] |= 1 << (chan-S_ANCWORD);
		else if (chan < S_ANCWORD*3)
			access2[anc_offset] |= 1 << (chan-S_ANCWORD*2);
		else access3[anc_offset] |= 1 << (chan-S_ANCWORD*3);
	}

	 for (i = 0; i < n_omni; i++) {
		  //printf("omni %d offset %d data0 %u data1 %u data2 %u data3 %u\n", i, vp, access0[i], access1[i], access2[i], access3[i]);
		K2writeOffset(IC0 + i, R_ANC_VP_MAP_RAM, vp*N_ANCWORD, access0[i]);
		K2writeOffset(IC0 + i, R_ANC_VP_MAP_RAM, vp*N_ANCWORD+1, access1[i]);
		K2writeOffset(IC0 + i, R_ANC_VP_MAP_RAM, vp*N_ANCWORD+2, access2[i]);
		K2writeOffset(IC0 + i, R_ANC_VP_MAP_RAM, vp*N_ANCWORD+3, access3[i]);
	  }

}
#endif

/*
 * gls 3/31/04
 */
#if 0

/*---------------------------------------------------------------------
 *
 *  Name:       _get_anc_vp_map()
 *  Returns:    none
 *  Synopsis:   This internal function is used to read the Analog Controller
 *              VP MAP at address vp and stuff the result into pinlist.
 *
 *              Need 3 CPU access to read all 48 bits.  Each CPU access
 *              can only read 16 channels worth of data.  
 */

void
_get_anc_vp_map(UINT vp, UINT *pinlist) 
{
	UINT i, k, j, cnt = 0;
	UINT map_data=0;

	for (i=0; i<n_omni; i++)
	{
		/* Normal Channels */
		for (k=0; k<N_NORMWORDS; k++)
		{
			map_data = K2readOffset(IC0 + i, R_ANC_VP_MAP_RAM, vp*N_ANCWORD+k);
			for (j = 0; map_data > 0; map_data >>= 1, j++)
			{
				if (map_data & 1)
				{
					pinlist[++cnt] = (N_OMNI_CHNL*i)+S_ANCWORD*k + j;
					//printf("pinlist[%d]: %d pinlist[%d]: %d\n", cnt-1, pinlist[cnt-1], cnt, pinlist[cnt]);
	
				}
			}
		}

		/* Utility Channels (selected to match the omni vp convention */
		map_data = K2readOffset(IC0 + i, R_ANC_VP_MAP_RAM, vp*N_ANCWORD+N_NORMWORDS);
		if (map_data)
		{
			for (j=0; j<N_OMNI_UTCHNL; j++)
				if (map_data & (1U<<j))
					pinlist[++cnt] = RT_VP_UTIL_0 + (i*N_OMNI_UTCHNL) + j;

		}
	}


	pinlist[0] = cnt;
}

/*-----------------------------------------------------------------
**
**
**  Name: rt_anc_get_curvp
**  Returns: 0 - no errors
**			 1 - error
**  Synopsis:	Reads back the current virtual pin loaded into hardware.
** 
**	Parameters:
**	chlist		vplist that will receive the enabled channels
**				The caller must ensure it is big enough to
**				hold all possible channel numbers
*/

STATUS 
rt_anc_get_curvp(UINT *chlist)
{

	UINT i, k, j, cnt = 0;
	UINT map_data=0;

	for (i=0; i<n_omni; i++)
	{

		for (k=0; k<N_ANCWORD; k++)
		{
			map_data = K2readOffset(IC0 + i, R_ANC_VP_MAP_REG, k);
			for (j = 0; map_data > 0; map_data >>= 1, j++)
			{
				if (map_data & 1)
				{
					chlist[++cnt] = (N_OMNI_CHNL*i)+S_ANCWORD*k + j;
					//printf("chlist[%d]: %d chlist[%d]: %d\n", cnt-1, chlist[cnt-1], cnt, chlist[cnt]);
	
				}
			}
		}
	}


	chlist[0] = cnt;



	return OK;

}
#endif

/*
 * Test for verifying read-before-write. Leave in until submitted
 * to VSS at least once so it doesn't get lost.
 */

#if 0
void
rw_vector_test()
{
	UINT data[10];
	UINT reply[10];
	int i;
	for (i=0; i<10; i++)
		data[i]=i;


	/*
	 * Enable a channel
	 */
	rt_vp_set_vp(0);

	/*
	 * Channel Register write
	 */
	Kwrite(OMNI0,A_TG_CAL_MOD,5);
	K2write(OMNI0,R_TG_CAL_MOD,6);
	K2writeOffset(OMNI0,R_TG_TS_RAM_A,10,7);
	K2burstwrite(OMNI0,R_TG_TS_RAM_A,0,10,data);

	/*
	 * Central Register write
	 */
	Kwrite(OMNI0,A_PG_URAM0,5);
	K2write(OMNI0,R_PG_URAM0,6);
	K2writeOffset(OMNI0,R_PG_URAM0,10,7);
	K2burstwrite(OMNI0,R_PG_URAM0,0,10,data);

	/*
	 * Non-Omni write
	 */
	Kwrite(ANC0,A_ANC_LSET_GAIN_RAM,5);
	K2write(ANC0,R_ANC_LSET_GAIN_RAM,6);
	K2writeOffset(ANC0,R_ANC_LSET_GAIN_RAM,10,7);
	K2burstwrite(ANC0,R_ANC_LSET_GAIN_RAM,0,10,data);

	/*
	 * Reads
	 */
	Kread(OMNI0,A_TG_CAL_MOD);
	K2read(OMNI0,R_TG_CAL_MOD);
	K2readOffset(OMNI0,R_TG_TS_RAM_A,10);
	K2burstread(OMNI0,R_TG_TS_RAM_A,0,10,reply);

	/*
	 * Disable channels
	 */
	rt_vp_set_vp(RT_VP_NULL);

	/*
	 * Central Register write
	 */
	Kwrite(OMNI0,A_PG_URAM0,5);
	K2write(OMNI0,R_PG_URAM0,6);
	K2writeOffset(OMNI0,R_PG_URAM0,10,7);
	K2burstwrite(OMNI0,R_PG_URAM0,0,10,data);

	/*
	 * Non-Omni write
	 */
	Kwrite(ANC0,A_ANC_LSET_GAIN_RAM,5);
	K2write(ANC0,R_ANC_LSET_GAIN_RAM,6);
	K2writeOffset(ANC0,R_ANC_LSET_GAIN_RAM,10,7);
	K2burstwrite(ANC0,R_ANC_LSET_GAIN_RAM,0,10,data);

	/*
	 * Reads
	 */
	Kread(OMNI0,A_TG_CAL_MOD);
	K2read(OMNI0,R_TG_CAL_MOD);
	K2readOffset(OMNI0,R_TG_TS_RAM_A,10);
	K2burstread(OMNI0,R_TG_TS_RAM_A,0,10,reply);
}
#endif
