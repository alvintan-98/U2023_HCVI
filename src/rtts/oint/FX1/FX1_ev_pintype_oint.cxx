/*
 * *****************************************************************************
 * 
 * File: FX1_ev_pintype_oint.cxx
 * 
 * Created:  Geetesh,  Date 02-08-05
 * 
 * Purpose: RTTS routines for pin_type portion of Object Interpreter.
 * 
 * Example:
 * 
 * Performance:
 * 
 * Bugs:
 * 
 * Limitations and Side Effects:
 * 
 * Coding and Maintenance Information:
 *  
 * 
***************************************************************************
 * 
 */

#include "tpa_context.h"
#include <ev_TM_vi.hxx>
#include <ev_stored_block.h>
#include <math.h>

/* ***************************************************************************** */
/* RTTS */
/* ***************************************************************************** */
/* ***************************************************************************** */
/* Power supply voltage range driver */
/* ***************************************************************************** */

// These arrays need to be size of number of power supplies.
static tr_float_t MinVCacheValues[MAX_DPS_ARRAYSIZE];
static tr_float_t MaxVCacheValues[MAX_DPS_ARRAYSIZE];
static tr_float_t CapCompCacheValues[MAX_DPS_ARRAYSIZE];
static tr_float_t CapT1CacheValues[MAX_DPS_ARRAYSIZE];
static tr_float_t CapT2CacheValues[MAX_DPS_ARRAYSIZE];
// static tr_float_t CapGainCacheValues[MAX_DPS_ARRAYSIZE];
static tr_float_t IccMaxCacheValues[MAX_DPS_ARRAYSIZE];

void evR_set_power_vi_channels(int pins){
    ev_VI_TM::SetupVIChannels(pins);
}

int32
evR_ps_vlimit_driver(int32 param, int32 instance, tr_float_t value, float64, int32 range)
{
    TR_DEBUG4(OINT, BIT_3, 0, "evR_ps_vlimit_driver(%s, %d, %g %d)", reg_info[param].name, instance, value, range);

    if (value != TR_NO_FLOAT) {
	unsigned16 ps = 0;
	evTestCh channel = 0;
	TPAChannelIterator Loop(instance, TRUE);
	while((channel = Loop.Next()) != TR_NULL_PIN) {
	    if ( ev_VI_TM::ValidOVI(channel) ) {
		ps = ev_VI_TM::GetOVIChan(channel) - 1; // ps is the index not the channel
		if (range == 1)
		    MinVCacheValues[ps] = value;
		else if (range == 2)
		    MaxVCacheValues[ps] = value;
	    }
	    else if ( ev_VI_TM::ValidVI16(channel) ) {
		ps = ev_VI_TM::GetVI16Chan(channel) - 1; // ps is the index not the channel
		if (range == 1)
		    MinVCacheValues[MAX_VI16_CHAN + ps] = value;
		else if (range == 2)
		    MaxVCacheValues[MAX_VI16_CHAN + ps] = value;
	    }
	    else if ( ev_VI_TM::ValidVI16B(channel) ) {
		ps = ev_VI_TM::GetVI16BChan(channel) - 1; // ps is the index not the channel
		if (range == 1)
		    MinVCacheValues[MAX_VI16B_CHAN + ps] = value;
		else if (range == 2)
		    MaxVCacheValues[MAX_VI16B_CHAN + ps] = value;
	    }
            else if ( ev_VI_TM::ValidHCOVI(channel) ) {
		ps = ev_VI_TM::GetHCOVIChan(channel) - 1; // ps is the index not the channel
		if (range == 1)
		    MinVCacheValues[MAX_HCOVI_CHAN + ps] = value;
		else if (range == 2)
		    MaxVCacheValues[MAX_HCOVI_CHAN + ps] = value;
	    }
	}
    } else
        TR_DEBUG0(OINT, BIT_3, 0, "evR_ps_vlimit_driver() No action due to value = TR_NO_FLOAT");

    TR_DEBUG0(OINT, BIT_3, 0, "evR_ps_vlimit_driver complete");

    return 0;
}
/* ***************************************************************************** */
/* Power supply current limit driver */
/* ***************************************************************************** */

int32
evR_ps_limit_driver(int32 param, int32 instance, tr_float_t value, float64 value64, int32 range)
{
	TR_DEBUG4(OINT, BIT_3, 0, "evR_ps_limit_driver(%s, %d, %f %d)", reg_info[param].name, instance, value, range);

	int nslaves = 0;

	if (value != TR_NO_FLOAT) {
	    HW_OINT_StoredState CreateHWOintBlockIfNeeded (param, instance, value, value64, range);
            if (value < 0.0)
                value = -value;	/* must be positive value */
            float new_value = value < 0.0 ? -value : value;

            float new_frange     =    0.0;
            tr_float_t maxVValue =  100.0;
            tr_float_t minVValue = -100.0;
	    ev_VISettings vis;
            unsigned short chan_num = 0;
            evTestCh   channel = 0;
            evTestCh   vi_chan_list[MAX_VI];
	    VIntArray UniqueChannels (-1, 16, 16);

            TPAChannelIterator ChanLoop(instance, TRUE);
            while ((channel = ChanLoop.Next()) != TR_NULL_PIN) {
                if ( ev_VI_TM::ValidVI(channel) ) {
		    if (UniqueChannels.FindValue (channel) == -1) {
			UniqueChannels.StickIt (channel);	// Add to the array
			vi_chan_list[chan_num++] = channel;

			if (ev_VI_TM::ValidHCOVI(channel)) {
			    unsigned16 ps = ev_VI_TM::GetHCOVIChan(channel) - 1; // ps is the index not the channel
			    IccMaxCacheValues[ps] = new_value;
                            if( MinVCacheValues[MAX_HCOVI_CHAN + ps ] > minVValue )
                                minVValue = MinVCacheValues[ MAX_HCOVI_CHAN + ps ];
                            if( MaxVCacheValues[MAX_HCOVI_CHAN + ps ] < maxVValue )
                                maxVValue = MaxVCacheValues[ MAX_HCOVI_CHAN + ps ];
			}
			else if (ev_VI_TM::ValidOVI(channel)) {
			    unsigned16 ps = ev_VI_TM::GetOVIChan(channel) - 1; // ps is the index not the channel
			    IccMaxCacheValues[ps] = new_value;
                            if( MinVCacheValues[ ps ] > minVValue )
                                minVValue = MinVCacheValues[ ps ];
                            if( MaxVCacheValues[ ps ] < maxVValue )
                                maxVValue = MaxVCacheValues[ ps ];
			}
			else if (ev_VI_TM::ValidVI16(channel)) {
			    unsigned16 ps = ev_VI_TM::GetVI16Chan(channel) - 1; // ps is the index not the channel
			    IccMaxCacheValues[ps] = new_value;
                            if( MinVCacheValues[MAX_VI16_CHAN + ps ] > minVValue )
                                minVValue = MinVCacheValues[ MAX_VI16_CHAN + ps ];
                            if( MaxVCacheValues[MAX_VI16_CHAN + ps ] < maxVValue )
                                maxVValue = MaxVCacheValues[ MAX_VI16_CHAN + ps ];
			}
			else if (ev_VI_TM::ValidVI16B(channel)) {
			    unsigned16 ps = ev_VI_TM::GetVI16BChan(channel) - 1; // ps is the index not the channel
			    IccMaxCacheValues[ps] = new_value;
                            if( MinVCacheValues[MAX_VI16B_CHAN + ps ] > minVValue )
                                minVValue = MinVCacheValues[ MAX_VI16B_CHAN + ps ];
                            if( MaxVCacheValues[MAX_VI16B_CHAN + ps ] < maxVValue )
                                maxVValue = MaxVCacheValues[ MAX_VI16B_CHAN + ps ];   
			}
		    }
		}
	    }

            if (chan_num) {

                if( maxVValue <  100.0 ) {
                    maxVValue = fabs( maxVValue );
                } else {
                    maxVValue =  0.0;
                } 

                if( minVValue > - 100.0 ) { 
                    minVValue = fabs( minVValue );
                } else {
                    minVValue =  0.0;
                }

                (maxVValue > minVValue) ? (new_frange =  maxVValue ) : ( new_frange = minVValue );
                vis.ForceMode = ev_VISettings::VOLTAGE;
                vis.ForceRange= new_frange; 
                vis.MeasMode  = ev_VISettings::CURRENT;
                vis.MeasRange = vis.ClampMax = new_value;
                ev_vi_action_execute(vi_chan_list, chan_num, VI_SET, &vis, NULL, FALSE);
            }
	}
        else
            TR_DEBUG0(OINT, BIT_3, 0, "evR_ps_limit_driver() No action due to value = TR_NO_FLOAT");

	TR_DEBUG0(OINT, BIT_3, 0, "evR_ps_limit_driver complete");
   return 0; 
}

/* ***************************************************************************** */
/* Power supply compensation driver */
/* ***************************************************************************** */

int32
evR_ps_comp_driver(int32 param, int32 instance, tr_float_t value, float64 value64, int32 range)
{
    TR_DEBUG4(OINT, BIT_3, 0, "evR_ps_comp_driver(%s, %d, %g %d)", reg_info[param].name, instance, value, range);

    if (value != TR_NO_FLOAT) {
	HW_OINT_StoredState CreateHWOintBlockIfNeeded (param, instance, value, value64, range);
        if (value < 0.0)
	    value = -value;	/* must be positive value */

	float new_value = value < 0.0 ? -value : value;

	unsigned short chan_num = 0;
	evTestCh   vi_chan_list[MAX_VI];
	evTestCh   channel = 0;
	VIntArray UniqueChannels (-1, 16, 16);
	ev_VISettings vis;
	
	TPAChannelIterator Loop(instance, TRUE);
	while((channel = Loop.Next()) != TR_NULL_PIN) {
	    if (ev_VI_TM::ValidVI(channel)) {
		if (UniqueChannels.FindValue (channel) == -1) {
		    UniqueChannels.StickIt (channel);	// Add to the array
		    
		    if (ev_VI_TM::ValidHCOVI(channel)) {
		    unsigned16 ps = ev_VI_TM::GetHCOVIChan(channel) - 1; // ps is the index not the channel
		    CapCompCacheValues[ps] = new_value;
		}
		    else if(ev_VI_TM::ValidOVI(channel)) {
			unsigned16 ps = ev_VI_TM::GetOVIChan(channel) - 1; // ps is the index not the channel
			vi_chan_list[chan_num++] = channel;
		    }
		}
	    }
	}
	if (chan_num) {
	    vis.Bandwidth = ev_VISettings::HIGH_BANDWIDTH;
	    ev_vi_action_execute(vi_chan_list, chan_num, VI_SET, &vis, NULL, FALSE);
	}
	
    } else
        TR_DEBUG0(OINT, BIT_3, 0, "evR_ps_comp_driver() No action due to value = TR_NO_FLOAT");

    TR_DEBUG0(OINT, BIT_3, 0, "evR_ps_comp_driver complete");

    return 0;
}

/* ***************************************************************************** */
/* HighPower supply compensation driver */
/* ***************************************************************************** */

int32
evR_hps_comp_driver(int32 param, int32 instance, tr_float_t value, float64 value64, int32 range)
{
    TR_DEBUG4(OINT, BIT_3, 0, "evR_hps_comp_driver(%s, %d, %g %d)", reg_info[param].name, instance, value, range);

    if (value != TR_NO_FLOAT) {
	HW_OINT_StoredState CreateHWOintBlockIfNeeded (param, instance, value, value64, range);
        if (value < 0.0)
	    value = -value;	/* must be positive value */

	evTestCh   channel = 0;
	evTestCh   vi_chan_list[2];
	ev_VISettings vis1;
	VIntArray UniqueChannels (-1, 16, 16);

	TPAChannelIterator Loop(instance, TRUE);
	while ((channel = Loop.Next()) != TR_NULL_PIN) {
	    if (ev_VI_TM::ValidHCOVI(channel)) {
		if (UniqueChannels.FindValue (channel) == -1) {
		    UniqueChannels.StickIt (channel);	// Add to the array
		    vi_chan_list[0] = channel;
		    unsigned16 ps = ev_VI_TM::GetHCOVIChan(channel) - 1; // ps is the index not the channel
		
		    switch (param) {
			case EVp_PS_T1:
			    CapT1CacheValues[ps] = value;
			    break;		
			case EVp_PS_T2:
			    CapT2CacheValues[ps] = value;
			    break;		
			case EVp_PS_GAIN:
			    vis1.Gain = /* CapGainCacheValues[ps] = */ value;
			    vis1.CompIRange = vis1.MeasRange = vis1.ClampMax = IccMaxCacheValues[ps]; 
			    vis1.CapValue = CapCompCacheValues[ps];
			    vis1.TimeConst = CapT2CacheValues[ps];
			    vis1.ForceMode = ev_VISettings::VOLTAGE;
			    vis1.MeasMode  = ev_VISettings::CURRENT;

			    // All the data - CompValue, CompIRange, Gain and
			    // TimeConst,  for VI compesation needs to be sent
			    // at the same time. It can be safely presumed that 
			    // EVp_PS_GAIN is the last one to come from
			    // the Mcl, so the data now.
			    ev_vi_action_execute(vi_chan_list, 1, VI_SET, &vis1, NULL, FALSE);
			    break;
		    }
		}
	    }
	}
    } else
        TR_DEBUG0(OINT, BIT_3, 0, "evR_hps_comp_driver() No action due to value = TR_NO_FLOAT");

    TR_DEBUG0(OINT, BIT_3, 0, "evR_hps_comp_driver complete");

    return 0;
}
