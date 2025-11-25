/***************************************************************************
	Copyright (C) LTX 1998. All rights reserved.

	Module: cf_FATG2_DWC.cxx

	Created: Ravi Kant

	Purpose: Calibration handlers for FATG2_DWC pseudo register

	Example:

	Performance:

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History: Created on 04-13-2004


 ***************************************************************************/
#if !defined(TR_TYPEDEFS)
#endif

#if !defined(TESTER_CONFIG_H)
#endif

#if !defined(STANDARD_CAL_H)
#include <standard_cal.h>
#endif

#if !defined(TPA_CONTEXT_H)
#endif

#if !defined(__EV_BFT_H__)
#endif

#if !defined(__HWP_H__)
#endif

extern tr_float_t rd_cal_FATG2(reg_names, int32 pin, int32 value, int32 eventnum);
extern tr_float_t rd_cal_FATG2_L(reg_names, int32 pin, int32 value, int32 eventnum);
extern tr_float_t rd_cal_FATG2_H(reg_names, int32 pin, int32 value, int32 eventnum);
extern tr_float_t rd_cal_FATG2_OFF(reg_names, int32 pin, int32 value, int32 eventnum);
extern tr_float_t rd_cal_FATG2_ON(reg_names, int32 pin, int32 value, int32 eventnum);
extern tr_float_t rd_cal_FATG2_ON_L(reg_names, int32 pin, int32 value, int32 eventnum);
extern tr_float_t rd_cal_FATG2_ON_H(reg_names, int32 pin, int32 value, int32 eventnum);

extern int32 evGetSSRealDriveChannel(int32 channel, int32 marker);	/* defined in cf_FATG1_H.cxx */

/* ***************************************************************************** */

int32 wr_cal_FATG2_DWC (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{
   return 0;
}

/* ***************************************************************************** */

tr_float_t rd_cal_FATG2_DWC (reg_names, int32 pin, int32 value, int32 eventnum)
{
    int evt = (evReg.Read (TGD12EV,pin) & 0xF0000) >> 16;  /* need to go through the exception handler for VX5 SourceSync */
    pin = evGetSSRealDriveChannel(pin, EVc_BFT_T2);

    switch (evt) {
        case EVr_DNT_TGEV_LOW:
            return rd_cal_FATG2_L (FATG2_L,pin,value,eventnum);
        case EVr_DNT_TGEV_HIGH:
            return rd_cal_FATG2_H (FATG2_H,pin,value,eventnum);
        case EVr_DNT_TGEV_OFF:
            return rd_cal_FATG2_OFF (FATG2_OFF,pin,value,eventnum);
        case EVr_DNT_TGEV_ON:
            return rd_cal_FATG2_ON (FATG2_ON,pin,value,eventnum);
        case EVr_DNT_TGEV_ON_LOW:
            return rd_cal_FATG2_ON_L (FATG2_ON_L,pin,value,eventnum);
        case EVr_DNT_TGEV_ON_HIGH:
            return rd_cal_FATG2_ON_H (FATG2_ON_H,pin,value,eventnum);
        default:
            return rd_cal_FATG2 (FATG2,pin,value,eventnum);
    }
}

/* ***************************************************************************** */

int32 ld_cal_FATG2_DWC (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}


