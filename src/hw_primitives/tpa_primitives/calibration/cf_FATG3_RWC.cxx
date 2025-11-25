/***************************************************************************
	Copyright (C) LTX 1998. All rights reserved.

	Module: cf_FATG3_RWC.cxx

	Created: Ravi Kant

	Purpose: Calibration handlers for FATG3_RWC pseudo register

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

extern tr_float_t rd_cal_FATG3(reg_names, int32 pin, int32 value, int32 eventnum);
extern tr_float_t rd_cal_FATG3_ES1F(reg_names, int32 pin, int32 value, int32 eventnum);
extern tr_float_t rd_cal_FATG3_ES1L(reg_names, int32 pin, int32 value, int32 eventnum);
extern tr_float_t rd_cal_FATG3_ES1H(reg_names, int32 pin, int32 value, int32 eventnum);
extern tr_float_t rd_cal_FATG3_ES1V(reg_names, int32 pin, int32 value, int32 eventnum);
extern tr_float_t rd_cal_FATG3_OW_V(reg_names, int32 pin, int32 value, int32 eventnum);
extern tr_float_t rd_cal_FATG3_OW_F(reg_names, int32 pin, int32 value, int32 eventnum);
extern tr_float_t rd_cal_FATG3_OW_L(reg_names, int32 pin, int32 value, int32 eventnum);
extern tr_float_t rd_cal_FATG3_OW_H(reg_names, int32 pin, int32 value, int32 eventnum);
extern int32 evGetSSRealDriveChannel(int32 channel, int32 marker);	/* defined in cf_FATG1_H.cxx */

/* ***************************************************************************** */

int32 wr_cal_FATG3_RWC (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{
   return 0;
}

/* ***************************************************************************** */

tr_float_t rd_cal_FATG3_RWC (reg_names, int32 pin, int32 value, int32 eventnum)
{
    int evt = evReg.Read (TGR34EV, pin) & 0xF;  /* need to go through the exception handler for VX5 SourceSync */
    pin = evGetSSRealDriveChannel(pin, EVc_BFT_T3);

    switch (evt) {
        case EVr_DNT_TGEV_ES1_FLOAT:
            return rd_cal_FATG3_ES1F (FATG3_ES1F,pin,value,eventnum);
        case EVr_DNT_TGEV_ES1_LOW:
            return rd_cal_FATG3_ES1L (FATG3_ES1L,pin,value,eventnum);
        case EVr_DNT_TGEV_ES1_HIGH:
            return rd_cal_FATG3_ES1H (FATG3_ES1H,pin,value,eventnum);
        case EVr_DNT_TGEV_ES1_VALID:
            return rd_cal_FATG3_ES1V (FATG3_ES1V,pin,value,eventnum);
        case EVr_DNT_TGEV_OW_VALID:
	    return rd_cal_FATG3_OW_V (FATG3_OW_V,pin,value,eventnum);
        case EVr_DNT_TGEV_OW_FLOAT:
	    return rd_cal_FATG3_OW_F (FATG3_OW_F,pin,value,eventnum);
        case EVr_DNT_TGEV_OW_LOW:
	    return rd_cal_FATG3_OW_L (FATG3_OW_L,pin,value,eventnum);
        case EVr_DNT_TGEV_OW_HIGH:
	    return rd_cal_FATG3_OW_H (FATG3_OW_H,pin,value,eventnum);
        default:
            return rd_cal_FATG3 (FATG3,pin,value,eventnum);
    }
}

/* ***************************************************************************** */

int32 ld_cal_FATG3_RWC (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}


