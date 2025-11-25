//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
// Author: Ivan-Pierre Batinic
// Module: TPTCAL.hxx
// Created: Mar 24, 1997
// Description:
//              Provides all V&T constants for Tepee TCAL Methodologies <<IPB>>
// History:
//         3/24/98  <<IPB>>  Created.
//         3/10/98  -mpb-  Changed VOL/VOH from 1.875 to 1.5.

#ifndef TPTCAL_HXX
#define TPTCAL_HXX

//Begin TP-Related Constants

const tr_float_t TP_TDR_VIL = 0.0;
const tr_float_t TP_TDR_VIH = 3.0;

//This const is used to define the compare levels in the TDR length cal.
const tr_float_t TP_TDR_CVX = (((TP_TDR_VIH - TP_TDR_VIL) / 2) + TP_TDR_VIL);

// 3/10/98 -mpb-  I'm not sure why Ivan had these at 1.875V.  This seems to be causing
// us about 500pS offset in timing ver.  The rising edges were 500pS too late and the
// falling edges were 500pS too early.  I changed them to be at 50% of VIL->VIH.
const tr_float_t TP_CAL_VOL = (TP_TDR_VIH - TP_TDR_VIL) / 2;  //1.875;
const tr_float_t TP_CAL_VOH = (TP_TDR_VIH - TP_TDR_VIL) / 2;  //1.875;

const tr_float_t TP_CAL_VIL = 0.0;
const tr_float_t TP_CAL_VIH = 3.0;

const tr_float_t TP_CAL_IOL = 0.0;
const tr_float_t TP_CAL_IOH = 0.0;

const tr_float_t TP_CAL_IOLR = 0.0;
const tr_float_t TP_CAL_IOHR = 0.0;

const tr_float_t TP_CAL_VRF = 0.0;

const tr_float_t TP_CAL_TCL = -3.0;
const tr_float_t TP_CAL_TCH = 7.0;

//Drive times for TPCAL composite pulse
const tr_float_t TP_CAL_DRHI = 100e-9;
const tr_float_t TP_CAL_DRLO = 400e-9;

#endif

