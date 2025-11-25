//
// Copyright (C) LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Alexei Goriainov
// Module: EVe_FX1Test.cxx
// Created: Mar 30, 2004
// Description:
//
// History:
//    03-30-04  agoriain  Initial version

#include <EVm_ReadReg.h>
#include "EVm_Iterator.h"
#include "EVm_ChanMap.h"
#include "EVm_WriteReg.h"
#include <hwp.h>

// defined in rdbu/reg_limits.cxx
reg_names ev_name_to_reg_name(const char *name);

MSD_ETIC_API int            msd_read_int  (reg_names reg_name)
{
	int32 value;
	evRead(reg_name, 0, value); 
    return value;
}

MSD_ETIC_API float          msd_read_float(reg_names reg_name)
{
	tr_float_t value;
	evRead(reg_name, 0, value); 
    return value;
}

MSD_ETIC_API ev_multi_int32   msd_read_int  (reg_names reg_name, const EV_Pgid& pin_def)
{ 
	ev_multi_int32 value; 
	if (pin_def.IsTCh())
		evRead(reg_name, evTestCh(pin_def.GetTCNum()), value[1]);
	else
		evRead(reg_name, pin_def, value);
	return value;
}

MSD_ETIC_API ev_multi_float msd_read_float(reg_names reg_name, const EV_Pgid& pin_def)
{ 
	ev_multi_float value;
	if (pin_def.IsTCh())
		evRead(reg_name, evTestCh(pin_def.GetTCNum()), value[1]);
	else
		evRead(reg_name, pin_def, value);
	return value;
}

MSD_ETIC_API ev_multi_float msd_read_float(reg_names reg_name, const EV_Pgid& pin_def,  ev_multi_int32& range)
{
	ev_multi_float value;
	ev_multi_int32 rng;
	rng=range;
	if (pin_def.IsTCh())
		evRead(reg_name, evTestCh(pin_def.GetTCNum()), value[1], rng[1] );
	else
		evRead(reg_name, pin_def, value, range);
	return value;
}

MSD_STATUS msd_read_int  (const char* reg_name, int& result)
{
    reg_names reg_enum;
    reg_enum = ev_name_to_reg_name(reg_name);

    if (reg_enum) {
        result = msd_read_int(reg_enum);
        return MSD_OK;
    }
    else
        return MSD_ERROR;
}

MSD_STATUS msd_read_float(const char* reg_name, float& result)
{
    reg_names reg_enum;
    reg_enum = ev_name_to_reg_name(reg_name);

    if (reg_enum) {
        result = msd_read_float(reg_enum);
        return MSD_OK;
    }
    else
        return MSD_ERROR;
}

MSD_STATUS msd_read_int  (const char* reg_name, const EV_Pgid& pin_def, ev_multi_int32& result)
{
    reg_names reg_enum;
    reg_enum = ev_name_to_reg_name(reg_name);

    if (reg_enum) {
        result = msd_read_int(reg_enum, pin_def);
        return MSD_OK;
    }
    else
        return MSD_ERROR;
}

MSD_STATUS msd_read_float(const char* reg_name, const EV_Pgid& pin_def, ev_multi_float& result)
{
    reg_names reg_enum;
    reg_enum = ev_name_to_reg_name(reg_name);

    if (reg_enum) {
        result = msd_read_float(reg_enum, pin_def);
        return MSD_OK;
    }
    else
        return MSD_ERROR;
}

MSD_STATUS msd_read_float(const char* reg_name, const EV_Pgid& pin_def, const ev_multi_int32& range, ev_multi_float& result)
{
    reg_names reg_enum;
    reg_enum = ev_name_to_reg_name(reg_name);

    if (reg_enum) {
		ev_multi_int32 tmp(range);
        result = msd_read_float(reg_enum, pin_def, tmp);
        return MSD_OK;
    }
    else
        return MSD_ERROR;
}

MSD_ETIC_API boolean msd_read_block (reg_names reg_name, int32 channel, int32 count, int32* data)
{
	ev_multi_int32 value;
    ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES) );
    ev_SiteIterator sIter( sites );
    int site = sIter.Start ();

	for (int i = 0; i < count; i++)
	{
		value = msd_read_int ( reg_name, EVm_ChannelToPgid(channel) );
		data[i] = value[site];
	}

	return true;
}

MSD_ETIC_API boolean msd_read_memory  (reg_names reg_data, reg_names reg_addr,
                                       int32 ChanCount, int32 * channels, 
                                       int32 address, int32 length, int32 *data)
{	
	ev_multi_int32 value;
    ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES) );
    ev_SiteIterator sIter( sites );
    int site = sIter.Start ();
	int cnt = 0, c, i;

	for (c = 0; c < ChanCount; c++)
	{
		msd_write_int(reg_addr, EVm_ChannelToPgid(channels[c]), address);
		for (i = 0; i < length; i++)
		{
			value = msd_read_int ( reg_data, EVm_ChannelToPgid(channels[c]) );
			data[cnt] = value[site];
			cnt++;
		}
	}

	return true;
}


