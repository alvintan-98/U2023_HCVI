////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright (C) 2010 by LTX-Credence,    //
//                         Milpitas, California.                                  //
//                                                                                //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: FX1_cf_HSIO.cxx
// Created: January 5, 2010
// Description:
//             Calibration handlers for HSIO related registers.
//
// History:
//            2010/01/05  -mpb- Created
//
////////////////////////////////////////////////////////////////////////////////////

#include <standard_cal.h>

#if defined(PHASE_TPA_SIM) 
#include <math.h>
#endif


ev_cal_table_t ev_get_reg_default_cal_table_t(reg_names reg){
   ev_cal_table_t ct;
  
   ct.cal_data1 = reg_info[reg].wr_default_cal.cal_data1;
   ct.cal_data2 = reg_info[reg].wr_default_cal.cal_data2;
   
   return ct;
}

/* ***************************************************************************** */

int32 wr_cal_BPMUADC(reg_names /*reg*/, int32 /* pin */, tr_float_t value, int32 /*range*/)
{
    // the write value is the number of samples.  
    // it should be an int.  But, we will handle it reasonably.
    int32 ret = (int32) value;

    if (value < 1.5)
        ret = 1;
    return std::min(ret, 1024);
}

/* ***************************************************************************** */
// static tr_float_t adc_cal (int32 pin, int32 value)
tr_float_t rd_cal_BPMUADC(reg_names reg, int32 pin, int32 value, int32 range)
{
   int32 cval, rval, mval;
   int32 reg_offset;
    
   ev_cal_table_t ct;
   
   ev_conf.GetCachedBPMUCFG(pin,cval);
   ev_conf.GetCachedBPMUIRANGE(pin,rval);
   ev_conf.GetCachedBPMUMD(pin,mval);

   if (((1 << 9) & mval)) //if adc cal inhibit is set then use raw adc cal(V).
      return ev_scal.GetHsio()->adjust(pin, value * 10.0 / (1 << 16) + 2.5);
   
   if ((1 << 2) & cval) //  current - determine which current range
      if ((1 << 7) & rval)//32mA range
	     reg_offset = 1;
      else if ((1 << 6) & rval)//8mA range
         reg_offset = 2;
      else if ((1 << 2) & rval)//8uA range
         reg_offset = 3;
      else                     //32uA range   
         reg_offset = 4;
   else // voltage
      reg_offset = 0;
   
   ct = ev_get_reg_default_cal_table_t((reg_names)((int32)reg+reg_offset));
   
   return((value / ct.cal_data2) + ct.cal_data1 - (reg_info[reg+reg_offset].half_lsb_mul / ct.cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_BPMUADC(struct ev_cal_table_t *, int32 , int32 )
{
  return(0);
}

/* ***************************************************************************** */
/* ***************************************************************************** */
//
// clip16 hides that ugly cast from double to int as it makes sure that the result fits
// in 16 bits.

static int32 clip16 (double value)
{
    int32 ret = (int32) value;

    if (ret >= 0)
        return std::min (ret, 0x7fff);
    else
        return std::max (ret, -0x8000);
}

int32 wr_cal_BPMUIF(reg_names reg, int32 pin, tr_float_t value, int32 /*range*/)
{
   int32 rval;
   int32 reg_offset;
   ev_cal_table_t ct;


   ev_conf.GetCachedBPMUIRANGE(pin,rval);
   
   if ((1 << 7) & rval)//32mA range
      reg_offset = 0;
   else if ((1 << 6) & rval) //8mA range
      reg_offset = 1;
   else if ((1 << 2) & rval) //8uA range
      reg_offset = 2;
   else                      //32uA range
      reg_offset = 3;
      
   ct = ev_get_reg_default_cal_table_t((reg_names)((int32)reg+reg_offset));

#if defined(PHASE_TPA_SIM) 
   int32 int_data = ((int32)floor((value - ct.cal_data1) * ct.cal_data2));
#else
   int32 int_data = ((int32)cal_ftoi(value, ct.cal_data1, ct.cal_data2));
#endif
   return clip16(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_BPMUIF(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
   int32 rval;
   int32 reg_offset;
   ev_cal_table_t ct;

   ev_conf.GetCachedBPMUIRANGE(pin,rval);
   
   if ((1 << 7) & rval)//32mA range
      reg_offset = 0;
   else if ((1 << 6) & rval) //8mA range
      reg_offset = 1;
   else if ((1 << 2) & rval) //8uA range
      reg_offset = 2; 
   else                      //32uA range
      reg_offset = 3;
   ct = ev_get_reg_default_cal_table_t((reg_names)((int32)reg+reg_offset));

   return((value / ct.cal_data2) + ct.cal_data1 - (reg_info[reg+reg_offset].half_lsb_mul / ct.cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_BPMUIF(struct ev_cal_table_t *, int32 , int32 )
{
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_BPMUIFCR(reg_names reg, int32 pin, tr_float_t value, int32 /*range*/)
{
   int32 rval;
   int32 reg_offset;
   ev_cal_table_t ct;

   ev_conf.GetCachedBPMUIRANGE(pin,rval);
   
   if ((1 << 7) & rval)//32mA range
      reg_offset = 0;
   else if ((1 << 6) & rval) //8mA range
      reg_offset = 1;
   else if ((1 << 2) & rval) //8uA range
      reg_offset = 2; 
   else                      //32uA range
      reg_offset = 3;
   ct = ev_get_reg_default_cal_table_t((reg_names)((int32)reg+reg_offset));

#if defined(PHASE_TPA_SIM) 
   int32 int_data = ((int32)floor((value - ct.cal_data1) * ct.cal_data2));
#else
   int32 int_data = ((int32)cal_ftoi(value, ct.cal_data1, ct.cal_data2));
#endif
   if (int_data < 0)
      int_data = 0;
   return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_BPMUIFCR(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
   int32 rval;
   int32 reg_offset;
   ev_cal_table_t ct;

   ev_conf.GetCachedBPMUIRANGE(pin,rval);
   
   if ((1 << 7) & rval)//32mA range
      reg_offset = 0;
   else if ((1 << 6) & rval) //8mA range
      reg_offset = 1;
   else if ((1 << 2) & rval) //8uA range
      reg_offset = 2; 
   else                      //32uA range
      reg_offset = 3;
   ct = ev_get_reg_default_cal_table_t((reg_names)((int32)reg+reg_offset));

   return((value / ct.cal_data2) + ct.cal_data1 - (reg_info[reg+reg_offset].half_lsb_mul / ct.cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_BPMUIFCR(struct ev_cal_table_t *, int32 , int32 )
{
  return(0);
}

/* ***************************************************************************** */
/* ***************************************************************************** */

int32 wr_cal_BPMUICH(reg_names reg, int32 pin, tr_float_t value, int32 /*range*/)
{
   int32 rval;
   int32 reg_offset;
   ev_cal_table_t ct;

   ev_conf.GetCachedBPMUIRANGE(pin,rval);
   
   if ((1 << 7) & rval)//32mA range
      reg_offset = 0;
   else if ((1 << 6) & rval) //8mA range
      reg_offset = 1;
   else if ((1 << 2) & rval) //8uA range
      reg_offset = 2; 
   else                      //32uA range
      reg_offset = 3;

   ct = ev_get_reg_default_cal_table_t((reg_names)((int32)reg+reg_offset));

#if defined(PHASE_TPA_SIM) 
   int32 int_data = ((int32)floor((value - ct.cal_data1) * ct.cal_data2));
#else
   int32 int_data = ((int32)cal_ftoi(value, ct.cal_data1, ct.cal_data2));
#endif
   return clip16(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_BPMUICH(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
   int32 rval;
   int32 reg_offset;
   ev_cal_table_t ct;

   ev_conf.GetCachedBPMUIRANGE(pin,rval);
   
   if ((1 << 7) & rval)//32mA range
      reg_offset = 0;
   else if ((1 << 6) & rval) //8mA range
      reg_offset = 1;
   else if ((1 << 2) & rval) //8uA range
      reg_offset = 2; 
   else                      //32uA range
      reg_offset = 3;
   ct = ev_get_reg_default_cal_table_t((reg_names)((int32)reg+reg_offset));

   return((value / ct.cal_data2) + ct.cal_data1 - (reg_info[reg+reg_offset].half_lsb_mul / ct.cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_BPMUICH(struct ev_cal_table_t *, int32 , int32 )
{
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_BPMUICHCR(reg_names reg, int32 pin, tr_float_t value, int32 /*range*/)
{
   int32 rval;
   int32 reg_offset;
   ev_cal_table_t ct;

   ev_conf.GetCachedBPMUIRANGE(pin,rval);
   
   if ((1 << 7) & rval)//32mA range
      reg_offset = 0;
   else if ((1 << 6) & rval) //8mA range
      reg_offset = 1;
   else if ((1 << 2) & rval) //8uA range
      reg_offset = 2; 
   else                      //32uA range
      reg_offset = 3;
   ct = ev_get_reg_default_cal_table_t((reg_names)((int32)reg+reg_offset));

#if defined(PHASE_TPA_SIM) 
   int32 int_data = ((int32)floor((value - ct.cal_data1) * ct.cal_data2));
#else
   int32 int_data = ((int32)cal_ftoi(value, ct.cal_data1, ct.cal_data2));
#endif
   if (int_data < 0)
      int_data = 0;
   return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_BPMUICHCR(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
   int32 rval;
   int32 reg_offset;
   ev_cal_table_t ct;

   ev_conf.GetCachedBPMUIRANGE(pin,rval);
   
   if ((1 << 7) & rval)//32mA range
      reg_offset = 0;
   else if ((1 << 6) & rval) //8mA range
      reg_offset = 1;
   else if ((1 << 2) & rval) //8uA range
      reg_offset = 2; 
   else                      //32uA range
      reg_offset = 3;
   ct = ev_get_reg_default_cal_table_t((reg_names)((int32)reg+reg_offset));

   return((value / ct.cal_data2) + ct.cal_data1 - (reg_info[reg+reg_offset].half_lsb_mul / ct.cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_BPMUICHCR(struct ev_cal_table_t *, int32 , int32 )
{
  return(0);
}

/* ***************************************************************************** */
/* ***************************************************************************** */

int32 wr_cal_BPMUICL(reg_names reg, int32 pin, tr_float_t value, int32 /*range*/)
{
   int32 rval;
   int32 reg_offset;
   ev_cal_table_t ct;

   ev_conf.GetCachedBPMUIRANGE(pin,rval);
   
   if ((1 << 7) & rval)//32mA range
      reg_offset = 0;
   else if ((1 << 6) & rval) //8mA range
      reg_offset = 1;
   else if ((1 << 2) & rval) //8uA range
      reg_offset = 2; 
   else                      //32uA range
      reg_offset = 3;
   ct = ev_get_reg_default_cal_table_t((reg_names)((int32)reg+reg_offset));

#if defined(PHASE_TPA_SIM) 
   int32 int_data = ((int32)floor((value - ct.cal_data1) * ct.cal_data2));
#else
   int32 int_data = ((int32)cal_ftoi(value, ct.cal_data1, ct.cal_data2));
#endif
   return(clip16(int_data));
}

/* ***************************************************************************** */

tr_float_t rd_cal_BPMUICL(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
   int32 rval;
   int32 reg_offset;
   ev_cal_table_t ct;

   ev_conf.GetCachedBPMUIRANGE(pin,rval);
   
   if ((1 << 7) & rval)//32mA range
      reg_offset = 0;
   else if ((1 << 6) & rval) //8mA range
      reg_offset = 1;
   else if ((1 << 2) & rval) //8uA range
      reg_offset = 2; 
   else                      //32uA range
      reg_offset = 3;
   ct = ev_get_reg_default_cal_table_t((reg_names)((int32)reg+reg_offset));

   return((value / ct.cal_data2) + ct.cal_data1 - (reg_info[reg+reg_offset].half_lsb_mul / ct.cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_BPMUICL(struct ev_cal_table_t *, int32 , int32 )
{
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_BPMUICLCR(reg_names reg, int32 pin, tr_float_t value, int32 /*range*/)
{
   int32 rval;
   int32 reg_offset;
   ev_cal_table_t ct;

   ev_conf.GetCachedBPMUIRANGE(pin,rval);
   
   if ((1 << 7) & rval)//32mA range
      reg_offset = 0;
   else if ((1 << 6) & rval) //8mA range
      reg_offset = 1;
   else if ((1 << 2) & rval) //8uA range
      reg_offset = 2; 
   else                      //32uA range
      reg_offset = 3;
   ct = ev_get_reg_default_cal_table_t((reg_names)((int32)reg+reg_offset));

#if defined(PHASE_TPA_SIM) 
   int32 int_data = ((int32)floor((value - ct.cal_data1) * ct.cal_data2));
#else
   int32 int_data = ((int32)cal_ftoi(value, ct.cal_data1, ct.cal_data2));
#endif
   if (int_data < 0)
      int_data = 0;
   return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_BPMUICLCR(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
   int32 rval;
   int32 reg_offset;
   ev_cal_table_t ct;

   ev_conf.GetCachedBPMUIRANGE(pin,rval);

   if ((1 << 7) & rval)//32mA range
      reg_offset = 0;
   else if ((1 << 6) & rval) //8mA range
      reg_offset = 1;
   else if ((1 << 2) & rval) //8uA range
      reg_offset = 2; 
   else                      //32uA range
      reg_offset = 3;
   ct = ev_get_reg_default_cal_table_t((reg_names)((int32)reg+reg_offset));

   return((value / ct.cal_data2) + ct.cal_data1 - (reg_info[reg+reg_offset].half_lsb_mul / ct.cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_BPMUICLCR(struct ev_cal_table_t *, int32 , int32 )
{
  return(0);
}
typedef enum { all_three, no_volts, one_current } pmu_md_ix_type;
int32 pmu_md_ix (int32 pin, pmu_md_ix_type ixt)
{
    int32 mdval, ix = 0;

    ev_conf.GetCachedBPMUMD(pin,mdval);
    mdval &= 1 | (3 << 2);
    if (1 & mdval) // This is for current
    {
        if (ixt != no_volts)
            ++ix; // step past the voltage entry
        if ((2 == (mdval >> 2)) && (ixt != one_current))
            ++ix; // entry for 8 ma
        if ((1 == (mdval >> 2)) && (ixt != one_current))
            ix = (ixt == no_volts) ? 2 : 3; // entry for 32 ua
        if ((0 == (mdval >> 2)) && (ixt != one_current))
            ix = (ixt == no_volts) ? 3 : 4; // entry for 8 ua
    }
    return ix;
}
int32 wr_cal_u16 (int ix, reg_names reg, int32 /* pin */, tr_float_t value)
{
    ev_cal_table_t ct = ev_get_reg_default_cal_table_t (static_cast<reg_names> (reg + ix));
   
#if defined(PHASE_TPA_SIM) 
   int32 int_data = ((int32)floor((value - ct.cal_data1) * ct.cal_data2));
#else
   int32 int_data = ((int32)cal_ftoi(value, ct.cal_data1, ct.cal_data2));
#endif

   if (int_data < 0)
      int_data = 0;
   return CLIP_MAX_VALUE(int_data);
}
int32 wr_cal_s16 (int ix, reg_names reg, int32 /* pin */, tr_float_t value)
{
    ev_cal_table_t ct = ev_get_reg_default_cal_table_t (static_cast<reg_names> (reg + ix));
   
#if defined(PHASE_TPA_SIM) 
   int32 int_data = ((int32)floor((value - ct.cal_data1) * ct.cal_data2));
#else
   int32 int_data = ((int32)cal_ftoi(value, ct.cal_data1, ct.cal_data2));
#endif

   return clip16(int_data);
}
tr_float_t rd_cal_real (int ix, reg_names reg, int32 /* pin */, int32 value)
{
    reg = static_cast<reg_names> (reg + ix);

    ev_cal_table_t ct = ev_get_reg_default_cal_table_t (reg);
   
    return((value / ct.cal_data2) + ct.cal_data1 - (reg_info[reg].half_lsb_mul / ct.cal_data2));
}
/* ***************************************************************************** */
int32 wr_cal_BPMUCHCALO (reg_names reg, int32 pin, tr_float_t value, int32 /*range*/)
{
    return wr_cal_u16(pmu_md_ix(pin, all_three), reg, pin, value); 
}

int32 wr_cal_BPMUCLCALO (reg_names reg, int32 pin, tr_float_t value, int32 /*range*/)
{
    return wr_cal_u16(pmu_md_ix(pin, all_three), reg, pin, value); 
}
tr_float_t rd_cal_BPMUCHCALO (reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
    return rd_cal_real(pmu_md_ix(pin, all_three), reg, pin, value);
}

tr_float_t rd_cal_BPMUCLCALO (reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
    return rd_cal_real(pmu_md_ix(pin, all_three), reg, pin, value);
}

int32 ld_cal_BPMUCHCALO (struct ev_cal_table_t *, int32 , int32 )
{
   return(0);
}

int32 ld_cal_BPMUCLCALO (struct ev_cal_table_t *, int32 , int32 )
{
   return(0);
}
int32 wr_cal_BPMUCLCALG (reg_names reg, int32 pin, tr_float_t value, int32 /*range*/)
{
    return wr_cal_u16(pmu_md_ix(pin, one_current), reg, pin, value); 
}
tr_float_t rd_cal_BPMUCLCALG (reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
    return rd_cal_real(pmu_md_ix(pin, one_current), reg, pin, value);
}
int32 ld_cal_BPMUCLCALG (struct ev_cal_table_t *, int32 , int32 )
{
   return(0);
}
int32 wr_cal_BPMUCHCALG (reg_names reg, int32 pin, tr_float_t value, int32 /*range*/)
{
    return wr_cal_u16(pmu_md_ix(pin, one_current), reg, pin, value); 
}
tr_float_t rd_cal_BPMUCHCALG (reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
    return rd_cal_real(pmu_md_ix(pin, one_current), reg, pin, value);
}
int32 ld_cal_BPMUCHCALG (struct ev_cal_table_t *, int32 , int32 )
{
   return(0);
}
int32 wr_cal_BPMUACALO(reg_names reg, int32 pin, tr_float_t value, int32 /*range*/)
{
    return wr_cal_s16 (pmu_md_ix (pin, all_three), reg, pin, value);
}

int32 wr_cal_BPMUFCALO  (reg_names reg, int32 pin, tr_float_t value, int32 /*range*/)
{
    return wr_cal_u16(pmu_md_ix (pin, all_three), reg, pin, value);
}


int32 ld_cal_BPMUACALO(struct ev_cal_table_t *, int32 , int32 )
{
  return(0);
}
int32 ld_cal_BPMUFCALO  (struct ev_cal_table_t *, int32 , int32 )
{
  return(0);
}
tr_float_t rd_cal_BPMUACALO(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
    return rd_cal_real(pmu_md_ix (pin, all_three), reg, pin, value);
}
tr_float_t rd_cal_BPMUFCALO  (reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
    return rd_cal_real(pmu_md_ix (pin, all_three), reg, pin, value);
}

int32 wr_cal_BPMUACALG(reg_names reg, int32 pin, tr_float_t value, int32 /*range*/)
{
    return wr_cal_u16 (pmu_md_ix (pin, all_three), reg, pin, value);
}

tr_float_t rd_cal_BPMUACALG(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
    return rd_cal_real (pmu_md_ix (pin, all_three), reg, pin, value);
}

int32 ld_cal_BPMUACALG(struct ev_cal_table_t *, int32 , int32 )
{
    return 0;
}


int32 wr_cal_BPMUFCALG(reg_names reg, int32 pin, tr_float_t value, int32 /*range*/)
{
    return wr_cal_u16 (pmu_md_ix (pin, all_three), reg, pin, value);
}

tr_float_t rd_cal_BPMUFCALG  (reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
    return rd_cal_real (pmu_md_ix (pin, all_three), reg, pin, value);
}

int32 ld_cal_BPMUFCALG(struct ev_cal_table_t *, int32 , int32 )
{
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_BADCMDATA(reg_names /*reg*/, int32 pin, tr_float_t value, int32 /*range*/)
{
   if (pin) ;  //keep compiler happy until this is filled out

#if defined(PHASE_TPA_SIM) 
   return CLIP_MAX_VALUE((int32)floor(value));  //return dummy value for now
#else
   return CLIP_MAX_VALUE((int32)cal_ftoi(value, 0.0, 1.0));  //return dummy value for now
#endif
}


tr_float_t rd_cal_BADCMDATA  (reg_names reg, int32 /* pin */, int32 value, int32 /*range*/)
{
   ev_cal_table_t ct;
   ct =  ev_get_reg_default_cal_table_t(reg);

   return((value / ct.cal_data2) + ct.cal_data1 - (reg_info[reg].half_lsb_mul / ct.cal_data2));
    // the default handler could be set up for this.
}

int32 ld_cal_BADCMDATA(struct ev_cal_table_t *, int32 , int32 )
{
  return(0);
}

int32 wr_cal_BPMUACALCM(reg_names reg, int32 pin, tr_float_t value, int32 /*range*/)
{
    return wr_cal_s16(pmu_md_ix(pin, no_volts), reg, pin, value);
}

tr_float_t rd_cal_BPMUACALCM  (reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
    return rd_cal_real(pmu_md_ix(pin, no_volts), reg, pin, value);
}

int32 ld_cal_BPMUACALCM(struct ev_cal_table_t *, int32 , int32 )
{
  return(0);
}
/* ***************************************************************************** */
