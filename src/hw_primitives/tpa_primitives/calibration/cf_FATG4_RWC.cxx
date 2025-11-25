/***************************************************************************
	Copyright (C) LTX 1998. All rights reserved.

	Module: cf_FATG4_RWC.cxx

	Created: Ravi Kant

	Purpose: Calibration handlers for FATG4_RWC pseudo register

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

extern tr_float_t rd_cal_FATG4(reg_names, int32 pin, int32 value, int32 eventnum);
extern tr_float_t rd_cal_FATG4_CW_V(reg_names, int32 pin, int32 value, int32 eventnum);
extern tr_float_t rd_cal_FATG4_CW_F(reg_names, int32 pin, int32 value, int32 eventnum);
extern tr_float_t rd_cal_FATG4_CW_L(reg_names, int32 pin, int32 value, int32 eventnum);
extern tr_float_t rd_cal_FATG4_CW_H(reg_names, int32 pin, int32 value, int32 eventnum);
extern tr_float_t rd_cal_FATG4_ES2F(reg_names, int32 pin, int32 value, int32 eventnum);
extern tr_float_t rd_cal_FATG4_ES2L(reg_names, int32 pin, int32 value, int32 eventnum);
extern tr_float_t rd_cal_FATG4_ES2H(reg_names, int32 pin, int32 value, int32 eventnum);
extern tr_float_t rd_cal_FATG4_ES2V(reg_names, int32 pin, int32 value, int32 eventnum);
extern int32 evGetSSRealDriveChannel(int32 channel, int32 marker);	/* defined in cf_FATG1_H.cxx */

/* ***************************************************************************** */

int32 wr_cal_FATG4_RWC (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{
   return 0;
}

/* ***************************************************************************** */

tr_float_t rd_cal_FATG4_RWC (reg_names, int32 pin, int32 value, int32 eventnum)
{
    int evt = (evReg.Read (TGR34EV,pin) & 0xF0000) >> 16;  /* need to go through the exception handler for VX5 SourceSync */
    pin = evGetSSRealDriveChannel(pin, EVc_BFT_T4);
    
    switch (evt) {
        case EVr_DNT_TGEV_ES2_FLOAT:
            return rd_cal_FATG4_ES2F (FATG4_ES2F,pin,value,eventnum);
        case EVr_DNT_TGEV_ES2_LOW:
            return rd_cal_FATG4_ES2L (FATG4_ES2L,pin,value,eventnum);
        case EVr_DNT_TGEV_ES2_HIGH:
            return rd_cal_FATG4_ES2H (FATG4_ES2H,pin,value,eventnum);
        case EVr_DNT_TGEV_ES2_VALID:
            return rd_cal_FATG4_ES2V (FATG4_ES2V,pin,value,eventnum);
        case EVr_DNT_TGEV_WIN: {
            int other_evt = evReg.Read (TGR34EV,pin) & 0xF;
            switch (other_evt) {
                case EVr_DNT_TGEV_OW_VALID:
                    return rd_cal_FATG4_CW_V (FATG4_CW_V,pin,value,eventnum);
                case EVr_DNT_TGEV_OW_FLOAT:
                    return rd_cal_FATG4_CW_F (FATG4_CW_F,pin,value,eventnum);
                case EVr_DNT_TGEV_OW_LOW:
                    return rd_cal_FATG4_CW_L (FATG4_CW_L,pin,value,eventnum);
                case EVr_DNT_TGEV_OW_HIGH:
                    return rd_cal_FATG4_CW_H (FATG4_CW_H,pin,value,eventnum);
                default:
                    return rd_cal_FATG4 (FATG4,pin,value,eventnum);
            }
        }
        default:
            return rd_cal_FATG4 (FATG4,pin,value,eventnum);
    }
}

/* ***************************************************************************** */

int32 ld_cal_FATG4_RWC (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}


