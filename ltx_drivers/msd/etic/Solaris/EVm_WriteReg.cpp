//
// Copyright (C) LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Paul Tomashevskyi
// Module: EVm_WriteReg.cxx
// Created: Mar 30, 2004
// Description:
//
// History:
//    07-15-04  ptomashe  Initial version

#include <etic/EVe_IWriteInt.hxx>
#include <etic/EVe_IWriteFloat.hxx>
#include <etic/EVe_BlockRW.hxx>
//#include <evIterator.hxx>

#include "EVm_Include.h"

#include <sys/time.h>

static evAutoReadWriteBuffer * evRWBuffer = NULL;
static bool g_blockWrite = false;

//static const int MSD_EXTENDED_BLOCK_WRITE_SIZE = 256;
bool g_extendedBlockWrite = false;

MSD_ETIC_API MSD_STATUS msd_flush_extended_block_write()
{
    if (evRWBuffer) {
        evRWBuffer->Execute();
        evRWBuffer->Clear();
    }
    return MSD_OK;
}


MSD_ETIC_API void msd_start_block_write(int n)
{
    if (!evRWBuffer)
        evRWBuffer = new evAutoReadWriteBuffer();

    g_blockWrite = true;
}

MSD_ETIC_API void msd_execute_block_write()
{
    if (!g_extendedBlockWrite) {
   		evRWBuffer->Execute();
        evRWBuffer->Clear();
        g_blockWrite = false;
    }
}

MSD_ETIC_API void msd_write_int(reg_names reg_name, const EV_Pgid& pin_def, int value)
{
	if (g_blockWrite) {
		EVe_VerifyPinGroup(pin_def);
		evRWBuffer->Write(reg_name, pin_def, value);
	}
	else
		iwrite_int(reg_name, pin_def, value);
}

MSD_ETIC_API void msd_write_float(reg_names reg_name, const EV_Pgid& pin_def, float value)
{
	if (g_blockWrite) {
		EVe_VerifyPinGroup(pin_def);
		evRWBuffer->Write(reg_name, pin_def, value);
	}
	else
		iwrite_float(reg_name, pin_def, value);
}

MSD_ETIC_API void msd_write_int(reg_names reg_name, int value)
{
	if (g_blockWrite)
		evRWBuffer->Write(reg_name, 0, value);
	else
		iwrite_int(reg_name, value);
}


MSD_ETIC_API void msd_write_float(reg_names reg_name, const EV_Pgid& pin_def, ev_multi_float& value)
{
	if (pin_def.IsTCh())
	{	
		float val = value.GetValue(1);
		msd_write_float(reg_name, pin_def, val);
	}
	else
	{
		if (g_blockWrite) {
			EVe_VerifyPinGroup(pin_def);
			evRWBuffer->Write(reg_name, pin_def, value);
		}
		else
			iwrite_float(reg_name, pin_def, value);
	}
};

