//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_Connect.hxx
// Created: Nov 21, 1994
// Description:
//
// History:
//    12-23-94  vas  Initial version
//     1-06-95  vas  Minor parameter revisions
//     1-19-95  vas  Added return value for 'get_connect_pins()'
//     5- 9-95  JFA  Added Callback function declaration.
//     6-30-95  JWY  Added ParamCheck()
//    10-20-95  vas  Revised for D100 multiple TPAs
//    04-08-97  RST  Added AutoProfiler.
//    11-20-03  GLM  Added validate functions.

#ifndef EVE_READREG_HXX
#define EVE_READREG_HXX


#include "EVm_Include.h"
#include <Pgid.hxx>

MSD_ETIC_API int            msd_read_int  (reg_names reg_name);
MSD_ETIC_API ev_multi_int32 msd_read_int  (reg_names reg_name, const EV_Pgid& pin_def);

MSD_ETIC_API boolean msd_read_block  (reg_names reg_name, int32 channel, int32 count, int32* data);
MSD_ETIC_API boolean msd_read_memory (reg_names reg_data, reg_names reg_addr,
                                      int32 ChanCount, int32 * channels, 
                                      int32 address, int32 length, int32 *data);

#endif
