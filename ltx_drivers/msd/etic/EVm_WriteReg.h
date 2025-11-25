//
// Copyright (C) LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Paul Tomashevskyi
// Module: EVm_WriteReg.h
// Created: Mar 30, 2004
// Description:
//
// History:
//    07-15-04  ptomashe  Initial version

#ifndef EVE_WRITEREG_HXX
#define EVE_WRITEREG_HXX


#include "EVm_Include.h"
#include <Pgid.hxx>
#include <Multi_Float.hxx>


MSD_ETIC_API void msd_start_block_write(int n=10);
MSD_ETIC_API void msd_execute_block_write();
MSD_ETIC_API void msd_write_int(reg_names reg_name, const EV_Pgid& pin_def, int value);
MSD_ETIC_API void msd_write_float(reg_names reg_name, const EV_Pgid& pin_def, float value);
MSD_ETIC_API void msd_write_int(reg_names reg_name, int value);
MSD_ETIC_API void msd_write_float(reg_names reg_name, const EV_Pgid& pin_def, ev_multi_float& value);


MSD_FX1_ETIC_API(MSD_STATUS msd_flush_extended_block_write());

extern bool g_extendedBlockWrite;;
#endif
