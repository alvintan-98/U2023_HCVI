/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: FX1_cf_PPMU.cxx

	Created: Rajshri Kumar

	Purpose: Calibration handlers for PECHF PPMU registers, based on VX250_cf_PPMU.cxx

	Example:

	Performance:

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:

	***************************************************************************/
#include <reg_exceptions.h>

#include <math.h>


/* ***************************************************************************** */

tr_float_t read_cal_value(reg_names reges, int pins)
{
  if ( ev_conf.GetFXBoardChanMap (pins) == EVb_PECFX )
    return (reg_info[reges].half_lsb_mul);
  if ( ev_conf.GetFXBoardChanMap (pins) == EVb_PECFXHV )
    return (reg_info[reges+1].half_lsb_mul);
  if (( ev_conf.GetFXBoardChanMap (pins) == EVb_PECHS ) || ( ev_conf.GetFXBoardChanMap (pins) == EVb_PECFX2 )) 
    return (reg_info[reges+2].half_lsb_mul);
 else
    return (reg_info[reges].half_lsb_mul);

}
int32 wr_cal_PMUMAX(reg_names /*reg*/, int32 pin, tr_float_t value, int32 /*range*/)
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPmuMaxCal (pin, evR_PEPMEM_enum (ev_conf.GetPPmuMeasRange (pin)));

  int32 int_data =((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PMUMAX(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
   evR_PEPMEM_enum meas_range = (evR_PEPMEM_enum) ev_conf.GetPPmuMeasRange (pin);
   struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPmuMaxCal (pin, meas_range);
   int reg_start = evRegSupport::GetRegisterRangeStart(reg, pin);
   return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg + reg_start].half_lsb_mul / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PMUMAX(struct ev_cal_table_t *, int32 , int32 )
{
  return(0);
}

/* ***************************************************************************** */
int32 wr_cal_PMUMIN(reg_names /*reg*/, int32 pin, tr_float_t value, int32 /*range*/)
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPmuMinCal (pin, evR_PEPMEM_enum (ev_conf.GetPPmuMeasRange (pin)));

  return CLIP_MAX_VALUE((int32)((value - ct->cal_data1) * ct->cal_data2));

}

/* ***************************************************************************** */

tr_float_t rd_cal_PMUMIN(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
   evR_PEPMEM_enum meas_range = (evR_PEPMEM_enum) ev_conf.GetPPmuMeasRange (pin);
   struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPmuMinCal (pin, meas_range);
   int reg_start = evRegSupport::GetRegisterRangeStart(reg, pin);
   return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg + reg_start].half_lsb_mul / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PMUMIN(struct ev_cal_table_t *, int32 , int32 )
{
  return(0);
}
/* ***************************************************************************** */

int32 wr_cal_GPMUMAX(reg_names /*reg*/, int32 pin, tr_float_t value, int32 /*range*/)
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPmuMaxCal (pin, evR_PEPMEM_enum (ev_conf.GetPPmuMeasRange (pin)));

  return CLIP_MAX_VALUE((int32)((value - ct->cal_data1) * ct->cal_data2));

}

/* ***************************************************************************** */

tr_float_t rd_cal_GPMUMAX(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
   evR_PEPMEM_enum meas_range = (evR_PEPMEM_enum) ev_conf.GetPPmuMeasRange (pin);
   struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPmuMaxCal (pin, meas_range);
   int reg_start = evRegSupport::GetRegisterRangeStart(reg, pin);
   return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg + reg_start].half_lsb_mul / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_GPMUMAX(struct ev_cal_table_t *, int32 , int32 )
{
  return(0);
}

/* ***************************************************************************** */
int32 wr_cal_GPMUMIN(reg_names /*reg*/, int32 pin, tr_float_t value, int32 /*range*/)
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPmuMinCal (pin, evR_PEPMEM_enum (ev_conf.GetPPmuMeasRange (pin)));

  return CLIP_MAX_VALUE((int32)((value - ct->cal_data1) * ct->cal_data2));

}

/* ***************************************************************************** */

tr_float_t rd_cal_GPMUMIN(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
   evR_PEPMEM_enum meas_range = (evR_PEPMEM_enum) ev_conf.GetPPmuMeasRange (pin);
   struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPmuMinCal (pin, meas_range);
   int reg_start = evRegSupport::GetRegisterRangeStart(reg, pin);
   return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg + reg_start].half_lsb_mul / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_GPMUMIN(struct ev_cal_table_t *, int32 , int32 )
{
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PEPMEM(reg_names /*reg*/, int32 pin, tr_float_t value, int32 /*range*/)
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuMeasCal (pin, evR_PEPMEM_enum (ev_conf.GetPPmuMeasRange (pin)));

  return CLIP_MAX_VALUE((int32)((value - ct->cal_data1) * ct->cal_data2));

}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPMEM(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
   evR_PEPMEM_enum meas_range = (evR_PEPMEM_enum) ev_conf.GetPPmuMeasRange (pin);
   struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuMeasCal (pin, meas_range);
   int reg_start = evRegSupport::GetRegisterRangeStart(reg, pin);

   if ((meas_range >= EV_PE_R25mA) && (ev_conf.GetFXBoardChanMap (pin) == EVb_PECFX)) {
      tr_float_t add = ev_scal.GetLevels()->GetPPmuCommonMode (pin, (evR_PEPPMUFI_enum) ev_conf.GetPPmuFrcRange (pin)) * ev_conf.GetPPmuVForce(pin);
      if ((add < (-(EV_PE_R2mA_H * 2))) || (add > (EV_PE_R2mA_H * 2))) 
         add = 0.0;
      return((value / ct->cal_data2) + ct->cal_data1 + add - (reg_info[reg + reg_start].half_lsb_mul / ct->cal_data2));
   }
   else if ((meas_range >= EV_PE_R25mA_HV) && (ev_conf.GetFXBoardChanMap (pin) == EVb_PECFXHV)){
      tr_float_t add = ev_scal.GetLevels()->GetPPmuCommonMode (pin, (evR_PEPPMUFI_enum) ev_conf.GetPPmuFrcRange (pin)) * ev_conf.GetPPmuVForce(pin);
      if ((add < (-(EV_PE_R2mA_HV_H * 2))) || (add > (EV_PE_R2mA_HV_H * 2)))
         add = 0.0;
      return((value / ct->cal_data2) + ct->cal_data1 + add - (reg_info[reg + reg_start].half_lsb_mul / ct->cal_data2));
   }
   else if ((meas_range >= EV_PE_R32mA_HS) && ((ev_conf.GetFXBoardChanMap (pin) == EVb_PECHS ) || (ev_conf.GetFXBoardChanMap (pin) == EVb_PECFX2 ))){
      tr_float_t add = ev_scal.GetLevels()->GetPPmuCommonMode (pin, (evR_PEPPMUFI_enum) ev_conf.GetPPmuFrcRange (pin)) * ev_conf.GetPPmuVForce(pin);
      if ((add < (-(EV_PE_R2mA_HS_H * 2))) || (add > (EV_PE_R2mA_HS_H * 2)))
         add = 0.0;
      return((value / ct->cal_data2) + ct->cal_data1 + add - (reg_info[reg + reg_start].half_lsb_mul / ct->cal_data2));
   } 
   else
      return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg].half_lsb_mul / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEPMEM(struct ev_cal_table_t *, int32 , int32 )
{
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_GPEPMEM(reg_names /*reg*/, int32 pin, tr_float_t value, int32 /*range*/)
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuMeasCal (pin, evR_PEPMEM_enum (ev_conf.GetPPmuMeasRange (pin)));

  return((int32)((value - ct->cal_data1) * ct->cal_data2));
}

/* ***************************************************************************** */

tr_float_t rd_cal_GPEPMEM(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
   evR_PEPMEM_enum meas_range = (evR_PEPMEM_enum) ev_conf.GetPPmuMeasRange (pin);
   struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuMeasCal (pin, meas_range);
   int reg_start = evRegSupport::GetRegisterRangeStart(reg, pin);
   if ((meas_range >= EV_PE_R25mA) && (ev_conf.GetFXBoardChanMap (pin) == EVb_PECFX)){
      tr_float_t add = ev_scal.GetLevels()->GetPPmuCommonMode (pin, (evR_PEPPMUFI_enum) ev_conf.GetPPmuFrcRange (pin)) * ev_conf.GetPPmuVForce(pin);
      if ((add < (-(EV_PE_R2mA_H * 2))) || (add > (EV_PE_R2mA_H * 2)))
         add = 0.0;
      return((value / ct->cal_data2) + ct->cal_data1 + add - (reg_info[reg + reg_start].half_lsb_mul / ct->cal_data2));
   }
   else if ((meas_range >= EV_PE_R25mA_HV) && (ev_conf.GetFXBoardChanMap (pin) == EVb_PECFXHV)){
      tr_float_t add = ev_scal.GetLevels()->GetPPmuCommonMode (pin, (evR_PEPPMUFI_enum) ev_conf.GetPPmuFrcRange (pin)) * ev_conf.GetPPmuVForce(pin);
      if ((add < (-(EV_PE_R2mA_HV_H * 2))) || (add > (EV_PE_R2mA_HV_H * 2)))
         add = 0.0;
      return((value / ct->cal_data2) + ct->cal_data1 + add - (reg_info[reg + reg_start].half_lsb_mul / ct->cal_data2));
   }
   else if ((meas_range >= EV_PE_R32mA_HS) && ((ev_conf.GetFXBoardChanMap (pin) == EVb_PECHS ) || (ev_conf.GetFXBoardChanMap (pin) == EVb_PECFX2 ))){
      tr_float_t add = ev_scal.GetLevels()->GetPPmuCommonMode (pin, (evR_PEPPMUFI_enum) ev_conf.GetPPmuFrcRange (pin)) * ev_conf.GetPPmuVForce(pin);
      if ((add < (-(EV_PE_R2mA_HS_H * 2))) || (add > (EV_PE_R2mA_HS_H * 2)))
         add = 0.0;
      return((value / ct->cal_data2) + ct->cal_data1 + add - (reg_info[reg + reg_start].half_lsb_mul / ct->cal_data2));
   } 
   else
      return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg + reg_start].half_lsb_mul / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_GPEPMEM(struct ev_cal_table_t *, int32 , int32 )
{
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PEPPCH(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPpch(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPPCH(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPpch(pin);
  int reg_start = evRegSupport::GetRegisterRangeStart(reg, pin);
  return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg + reg_start].half_lsb_mul / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEPPCH(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
   ev_scal.GetLevels()->LoadCell(PEPPCH, pin, cal_table, range);
   return(0);
}


/* ***************************************************************************** */

int32 wr_cal_PEPPCL(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPpcl(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPPCL(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPpcl(pin);
  int reg_start = evRegSupport::GetRegisterRangeStart(reg, pin);
  return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg + reg_start].half_lsb_mul / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEPPCL(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PEPPCL, pin, cal_table, range);
  return(0);
}


  
  
/* ***************************************************************************** */

int32 wr_cal_PEPPMUFIGA(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuGA(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));
  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPPMUFIGA(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuGA(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEPPMUFIGA(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PEPPMUFIGA, pin, cal_table, range);
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PEPPMUFIOA(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuOA(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPPMUFIOA(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuOA(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEPPMUFIOA(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PEPPMUFIOA, pin, cal_table, range);
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PEPPMUFIGB(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuGB(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));
  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPPMUFIGB(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuGB(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEPPMUFIGB(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PEPPMUFIGB, pin, cal_table, range);
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PEPPMUFIOB(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuOB(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPPMUFIOB(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuOB(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin)/ ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEPPMUFIOB(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PEPPMUFIOB, pin, cal_table, range);
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PEPPMUFIGC(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuGC(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));
  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPPMUFIGC(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuGC(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEPPMUFIGC(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PEPPMUFIGC, pin, cal_table, range);
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PEPPMUFIOC(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuOC(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPPMUFIOC(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuOC(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEPPMUFIOC(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PEPPMUFIOC, pin, cal_table, range);
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PEPPMUFIGD(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuGD(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));
  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPPMUFIGD(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuGD(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEPPMUFIGD(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PEPPMUFIGD, pin, cal_table, range);
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PEPPMUFIOD(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuOD(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPPMUFIOD(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuOD(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEPPMUFIOD(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PEPPMUFIOD, pin, cal_table, range);
  return(0);
}


/* ***************************************************************************** */

int32 wr_cal_PEPPMUFIGE(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuGE(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPPMUFIGE(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuGE(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEPPMUFIGE(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PEPPMUFIGE, pin, cal_table, range);
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PEPPMUFIOE(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuOE(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPPMUFIOE(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuOE(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin)/ ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEPPMUFIOE(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PEPPMUFIOE, pin, cal_table, range);
  return(0);
}
/* ***************************************************************************** */

int32 wr_cal_PEPPMUFVGN(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuFVGN(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));
  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPPMUFVGN(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuFVGN(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEPPMUFVGN(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PEPPMUFVGN, pin, cal_table, range);
  return(0);
}
/* ***************************************************************************** */

int32 wr_cal_PEPPMUFVOF(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuFVOF(pin);
 
  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPPMUFVOF(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuFVOF(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEPPMUFVOF(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  ev_scal.GetLevels()->LoadCell(PEPPMUFVOF, pin, cal_table, range);
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PEDVLGN(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetVilGN(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEDVLGN(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetVilGN(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEDVLGN(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}
/* ***************************************************************************** */

int32 wr_cal_PEDVLOF(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetVilOF(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));
  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEDVLOF(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetVilOF(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEDVLOF(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}
/* ***************************************************************************** */

int32 wr_cal_PEDVHGN(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetVihGN(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEDVHGN(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetVihGN(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEDVHGN(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}
/* ***************************************************************************** */

int32 wr_cal_PEDVHOF(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetVihOF(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEDVHOF(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetVihOF(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEDVHOF(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PECVHGN(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetCvhGN(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PECVHGN(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetCvhGN(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PECVHGN(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}
/* ***************************************************************************** */

int32 wr_cal_PECVHOF(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetCvhOF(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));
  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PECVHOF(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetCvhOF(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PECVHOF(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PECVLGN(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetCvlGN(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));
  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PECVLGN(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetCvlGN(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PECVLGN(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}
/* ***************************************************************************** */

int32 wr_cal_PECVLOF(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetCvlOF(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PECVLOF(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetCvlOF(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PECVLOF(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PEVTRMGN(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetVtrmGN(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEVTRMGN(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetVtrmGN(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEVTRMGN(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}
/* ***************************************************************************** */

int32 wr_cal_PEVTRMOF(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetVtrmOF(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEVTRMOF(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetVtrmOF(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEVTRMOF(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PEVREFGN(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetVrefGN(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEVREFGN(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetVrefGN(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEVREFGN(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}
/* ***************************************************************************** */

int32 wr_cal_PEVREFOF(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetVrefOF(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));
  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEVREFOF(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetVrefOF(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEVREFOF(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PETCHGN(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetTchGN(pin);

  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));
  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PETCHGN(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetTchGN(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PETCHGN(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}
/* ***************************************************************************** */

int32 wr_cal_PETCHOF(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetTchOF(pin);

 
  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PETCHOF(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetTchOF(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PETCHOF(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PETCLGN(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetTclGN(pin);

 
  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PETCLGN(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetTclGN(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PETCLGN(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}
/* ***************************************************************************** */

int32 wr_cal_PETCLOF(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetTclOF(pin);

 
  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PETCLOF(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetTclOF(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PETCLOF(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PEPPCLGN(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPpclGN(pin);

 
  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPPCLGN(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPpclGN(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEPPCLGN(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}
/* ***************************************************************************** */

int32 wr_cal_PEPPCLOF(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPpclOF(pin);

 
  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPPCLOF(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPpclOF(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEPPCLOF(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PEPPCHGN(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPpchGN(pin);

 
  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPPCHGN(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPpchGN(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEPPCHGN(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}
/* ***************************************************************************** */

int32 wr_cal_PEPPCHOF(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPpchOF(pin);

 
  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEPPCHOF(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPpchOF(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEPPCHOF(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PEISNKGN(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetIsnkGN(pin);

 
  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEISNKGN(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetIsnkGN(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEISNKGN(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}
/* ***************************************************************************** */

int32 wr_cal_PEISNKOF(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetIsnkOF(pin);

 
  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEISNKOF(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetIsnkOF(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEISNKOF(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PEISRCGN(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetIsrcGN(pin);

 
  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));

  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEISRCGN(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetIsrcGN(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEISRCGN(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}
/* ***************************************************************************** */

int32 wr_cal_PEISRCOF(reg_names , int32 pin, tr_float_t value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetIsrcOF(pin);
 
  int32 int_data = ((int32)((value - ct->cal_data1) * ct->cal_data2));
  if (int_data < 0)
     int_data = 0;
  return CLIP_MAX_VALUE(int_data);
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEISRCOF(reg_names reg, int32 pin, int32 value, int32 )
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetIsrcOF(pin);

  return((value / ct->cal_data2) + ct->cal_data1 - (read_cal_value(reg, pin) / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEISRCOF(struct ev_cal_table_t *cal_table, int32 pin, int32 range)
{
  return(0);
}

/* ***************************************************************************** */


