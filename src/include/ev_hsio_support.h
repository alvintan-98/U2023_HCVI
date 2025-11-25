#ifndef _EV_HSIO_SUPPORT_H
#define _EV_HSIO_SUPPORT_H

//-------------------------------------------------------------------------
//    HSIO register bit field defines
//
//    Copyright (C) LTX-Credence 2010.  All rights reserved.
//
//    Filename: tr_hsio_reg_bit_values.h
//
//    Created:  Charles Ko March 2010
//
//    Purpose: HSIO support function
//
//    History:
//
//
//-------------------------------------------------------------------------


#include <hwp.h>

int32 compute_equalizer_bit( float percent );
float compute_equalizer_percent( int32 equal );
int32 computePeakSettingFromPercentage( float pcnt );
float computePercentageFromPeakSetting( int32 reg_val  );

void Ev_HSIO_Fmt_Write(reg_names reg_name, const EV_Pgid &Pgid, tr_float_t value, int fmt);
void Ev_HSIO_Fmt_Write(reg_names reg_name, const EV_Pgid &Pgid, int32 value, int fmt);
int32 Ev_HSIO_Fmt_Read(reg_names reg_name, const EV_Pgid &Pgid, int fmt );
tr_float_t Ev_HSIO_Read(reg_names reg_name, const EV_Pgid &Pgid, int32 evRange, int fmt );

#endif // _EV_HSIO_SUPPORT_H
