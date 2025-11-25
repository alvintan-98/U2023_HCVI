/***************************************************************************
	Copyright (C) LTX Corporation 2001. All rights reserved.

	Module: cf_PECVX.cxx

	Created: Vincent A Schommer

	Purpose: Calibration handlers for PECVX registers

	Example:

	Performance:

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:
	  03-08-01  vas  Created (SPR LTXun15824)
          04/12/10 -mpb- SPR 95988 - Update cal exceptions for base registers
                         i.e. TGD1, TDR1, etc.

 ***************************************************************************/
#include <tr_typedefs.h>
#include <reg_arrays.h>
#include <tester_config.h>
#include <standard_cal.h>
#include <tpa.h>
#include <primitives.h>
#include <reg_exceptions.h>

#if 0
#include <DNT_reg_ranges.hxx>
#elif defined(VX500)
#include <VX500_reg_ranges.hxx>
#elif defined(VX4)
#include <VX4_reg_ranges.hxx>
#elif defined(VX6)
#include <VX6_reg_ranges.hxx>
#endif

#include <math.h>


/* ***************************************************************************** */

int32 wr_cal_PEACCA(reg_names /*reg*/, int32 pin, tr_float_t value, int32 /*range*/)
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuForce (pin, EV_PE_FORCEV);

  return((int32)floor((value - ct->cal_data1) * ct->cal_data2));

}

/* ***************************************************************************** */

tr_float_t rd_cal_PEACCA(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuForce (pin, EV_PE_FORCEV);

  return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg].half_lsb_mul / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEACCA(struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*range*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PEACFA(reg_names /*reg*/, int32 pin, tr_float_t value, int32 /*range*/)
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuForce (pin, EV_PE_FORCEV);

  return((int32)((value - ct->cal_data1) * ct->cal_data2));

}

/* ***************************************************************************** */

tr_float_t rd_cal_PEACFA(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuForce (pin, EV_PE_FORCEV);

  return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg].half_lsb_mul / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEACFA(struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*range*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 wr_cal_PEACFL(reg_names /*reg*/, int32 pin, tr_float_t value, int32 /*range*/)
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuForce (pin, EV_PE_FORCEV);

  return((int32)((value - ct->cal_data1) * ct->cal_data2));

}

/* ***************************************************************************** */

tr_float_t rd_cal_PEACFL(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuForce (pin, EV_PE_FORCEV);

  return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg].half_lsb_mul / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEACFL(struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*range*/)
{
  return(0);
}

/* ***************************************************************************** */
int32 wr_cal_PEWFC(reg_names /*reg*/, int32 pin, tr_float_t value, int32 /*range*/)
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuForce (pin, EV_PE_FORCEV);

  return((int32)((value - ct->cal_data1) * ct->cal_data2));
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEWFC(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuForce (pin, EV_PE_FORCEV);

  return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg].half_lsb_mul / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEWFC(struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*range*/)
{
  return(0);
}
/* ***************************************************************************** */

int32 wr_cal_PEWFCEN(reg_names /*reg*/, int32 pin, tr_float_t value, int32 /*range*/)
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuForce (pin, EV_PE_FORCEV);
 
  return((int32)((value - ct->cal_data1) * ct->cal_data2));
}

/* ***************************************************************************** */

tr_float_t rd_cal_PEWFCEN(reg_names reg, int32 pin, int32 value, int32 /*range*/)
{
  struct ev_cal_table_t *ct =  ev_scal.GetLevels()->GetPPmuForce (pin, EV_PE_FORCEV);

  return((value / ct->cal_data2) + ct->cal_data1 - (reg_info[reg].half_lsb_mul / ct->cal_data2));
}

/* ***************************************************************************** */

int32 ld_cal_PEWFCEN(struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*range*/)
{
  return(0);
}

/* ***************************************************************************** */
#if defined (VX6)
  // Update code here

int32 wr_cal_TGR1 (reg_names, int32 /*pin*/, tr_float_t value, int32)
{
   /* NOTE:  Need parameter checking here ?? */
   tr_float_t offset = ev_conf.GetMarkerLSB () / 2;

   int32 binary_val = (int32) ((value - offset) * ev_conf.GetMarkerMulti ());

   return binary_val;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGR1 (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGR1 (reg_names, int32 /*pin*/, int32 value, int32 /*eventnum*/)
{
   tr_float_t offset = ev_conf.GetMarkerLSB () / 2;

   return (((tr_float_t) value / ev_conf.GetMarkerMulti ()) + offset);
}

/* ***************************************************************************** */

int32 ld_cal_TGR1 (struct ev_cal_table_t *cal_table, int32 pin, int32 eventnum)
{
   /* Where eventnum = one of EVc_TimeCalDataIndex */
   ev_scal.GetTiming () -> LoadCell (pin, EVc_BFT_T1, eventnum, cal_table -> cal_data1);
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR1CTA (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGR1CTA (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGR1CTA (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGR1CTA (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR1CTB (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGR1CTB (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGR1CTB (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGR1CTB (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */
int32 wr_cal_TGR1CTC (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGR1CTC (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGR1CTC (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGR1CTC (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR1CTD (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGR1CTD (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGR1CTD (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGR1CTD (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR2 (reg_names, int32 /*pin*/, tr_float_t value, int32)
{
   tr_float_t offset = ev_conf.GetMarkerLSB () / 2;

   int32 binary_val = (int32) ((value - offset) * ev_conf.GetMarkerMulti ());

   return binary_val;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGR2 (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGR2 (reg_names, int32 /*pin*/, int32 value, int32 /*eventnum*/)
{
   tr_float_t offset = ev_conf.GetMarkerLSB () / 2;

   return (((tr_float_t) value / ev_conf.GetMarkerMulti ()) + offset);
}

/* ***************************************************************************** */

int32 ld_cal_TGR2 (struct ev_cal_table_t *cal_table, int32 pin, int32 eventnum)
{
   /* Where eventnum = one of EVc_TimeCalDataIndex */
   ev_scal.GetTiming () -> LoadCell (pin, EVc_BFT_CT2, eventnum, cal_table -> cal_data1);
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR2CTA (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGR2CTA (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGR2CTA (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGR2CTA (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */
int32 wr_cal_TGR2CTB (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGR2CTB (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGR2CTB (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGR2CTB (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */
int32 wr_cal_TGR2CTC (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGR2CTC (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGR2CTC (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGR2CTC (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR2CTD (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGR2CTD (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGR2CTD (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGR2CTD (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR3 (reg_names, int32 /*pin*/, tr_float_t value, int32)
{
   /* NOTE:  Need parameter checking here ?? */
   tr_float_t offset = ev_conf.GetMarkerLSB () / 2;

   int32 binary_val = (int32) ((value - offset) * ev_conf.GetMarkerMulti ());

   return binary_val;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGR3 (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGR3 (reg_names, int32 /*pin*/, int32 value, int32 /*eventnum*/)
{
   tr_float_t offset = ev_conf.GetMarkerLSB () / 2;

   return (((tr_float_t) value / ev_conf.GetMarkerMulti ()) + offset);
}

/* ***************************************************************************** */

int32 ld_cal_TGR3 (struct ev_cal_table_t *cal_table, int32 pin, int32 eventnum)
{
   /* Where eventnum = one of EVc_TimeCalDataIndex */
   ev_scal.GetTiming () -> LoadCell (pin, EVc_BFT_CT3, eventnum, cal_table -> cal_data1);
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR3CTA (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGR3CTA (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGR3CTA (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGR3CTA (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */
int32 wr_cal_TGR3CTB (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGR3CTB (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGR3CTB (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGR3CTB (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */
int32 wr_cal_TGR3CTC (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGR3CTC (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGR3CTC (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGR3CTC (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR3CTD (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGR3CTD (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGR3CTD (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGR3CTD (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR4 (reg_names, int32 /*pin*/, tr_float_t value, int32)
{
   /* NOTE:  Need parameter checking here ?? */
   tr_float_t offset = ev_conf.GetMarkerLSB () / 2;

   int32 binary_val = (int32) ((value - offset) * ev_conf.GetMarkerMulti ());

   return binary_val;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGR4 (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGR4 (reg_names, int32 /*pin*/, int32 value, int32 /*eventnum*/)
{
   tr_float_t offset = ev_conf.GetMarkerLSB () / 2;

   return (((tr_float_t) value / ev_conf.GetMarkerMulti ()) + offset);
}

/* ***************************************************************************** */

int32 ld_cal_TGR4 (struct ev_cal_table_t *cal_table, int32 pin, int32 eventnum)
{
   /* Where eventnum = one of EVc_TimeCalDataIndex */
   ev_scal.GetTiming () -> LoadCell (pin, EVc_BFT_CT4, eventnum, cal_table -> cal_data1);
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR4CTA (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGR3CTA (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGR4CTA (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGR4CTA (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */
int32 wr_cal_TGR4CTB (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGR3CTB (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGR4CTB (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGR4CTB (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */
int32 wr_cal_TGR4CTC (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGR4CTC (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGR4CTC (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGR4CTC (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR4CTD (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGR4CTD (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGR4CTD (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGR4CTD (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD1 (reg_names, int32 /*pin*/, tr_float_t value, int32)
{
   /* NOTE:  Need parameter checking here ?? */
   tr_float_t offset = ev_conf.GetMarkerLSB () / 2;

   int32 binary_val = (int32) ((value - offset) * ev_conf.GetMarkerMulti ());

   return binary_val;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGD1 (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGD1 (reg_names, int32 /*pin*/, int32 value, int32 /*eventnum*/)
{
   tr_float_t offset = ev_conf.GetMarkerLSB () / 2;

   return (((tr_float_t) value / ev_conf.GetMarkerMulti ()) + offset);
}

/* ***************************************************************************** */

int32 ld_cal_TGD1 (struct ev_cal_table_t *cal_table, int32 pin, int32 eventnum)
{
   /* Where eventnum = one of EVc_TimeCalDataIndex */
   ev_scal.GetTiming () -> LoadCell (pin, EVc_BFT_T1, eventnum, cal_table -> cal_data1);
   return 0;
}

/* ***************************************************************************** */

int32 wr_cal_TGD1CTA (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{
   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGD1CTA (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGD1CTA (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGD1CTA (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */
int32 wr_cal_TGD1CTB (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGD1CTB (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGD1CTB (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGD1CTB (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */
int32 wr_cal_TGD1CTC (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGD1CTC (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGD1CTC (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGD1CTC (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD1CTD (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGD1CTD (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGD1CTD (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGD1CTD (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD2 (reg_names, int32 /*pin*/, tr_float_t value, int32)
{
   /* NOTE:  Need parameter checking here ?? */
   tr_float_t offset = ev_conf.GetMarkerLSB () / 2;

   int32 binary_val = (int32) ((value - offset) * ev_conf.GetMarkerMulti ());

   return binary_val;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGD2 (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGD2 (reg_names, int32 /*pin*/, int32 value, int32 /*eventnum*/)
{
   tr_float_t offset = ev_conf.GetMarkerLSB () / 2;

   return (((tr_float_t) value / ev_conf.GetMarkerMulti ()) + offset);
}

/* ***************************************************************************** */

int32 ld_cal_TGD2 (struct ev_cal_table_t * cal_table, int32 pin, int32 eventnum)
{
   /* Where eventnum = one of EVc_TimeCalDataIndex */
   ev_scal.GetTiming () -> LoadCell (pin, EVc_BFT_T2, eventnum, cal_table -> cal_data1);
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD2CTA (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGD2CTA (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGD2CTA (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGD2CTA (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */
int32 wr_cal_TGD2CTB (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGD2CTB (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGD2CTB (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGD2CTB (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */
int32 wr_cal_TGD2CTC (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGD2CTC (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGD2CTC (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGD2CTC (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD2CTD (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGD2CTD (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGD2CTD (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGD2CTD (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD3 (reg_names, int32 /*pin*/, tr_float_t value, int32)
{
   /* NOTE:  Need parameter checking here ?? */
   tr_float_t offset = ev_conf.GetMarkerLSB () / 2;

   int32 binary_val = (int32) ((value - offset) * ev_conf.GetMarkerMulti ());

   return binary_val;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGD3 (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGD3 (reg_names, int32 /*pin*/, int32 value, int32 /*eventnum*/)
{
   tr_float_t offset = ev_conf.GetMarkerLSB () / 2;

   return (((tr_float_t) value / ev_conf.GetMarkerMulti ()) + offset);
}

/* ***************************************************************************** */

int32 ld_cal_TGD3 (struct ev_cal_table_t *cal_table, int32 pin, int32 eventnum)
{
   /* Where eventnum = one of EVc_TimeCalDataIndex */
   ev_scal.GetTiming () -> LoadCell (pin, EVc_BFT_T3, eventnum, cal_table -> cal_data1);
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD3CTA (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGD3CTA (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGD3CTA (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGD3CTA (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */
int32 wr_cal_TGD3CTB (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGD3CTB (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGD3CTB (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGD3CTB (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */
int32 wr_cal_TGD3CTC (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGD3CTC (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGD3CTC (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGD3CTC (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD3CTD (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGD3CTD (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGD3CTD (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGD3CTD (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD4 (reg_names, int32 /*pin*/, tr_float_t value, int32)
{
   /* NOTE:  Need parameter checking here ?? */
   tr_float_t offset = ev_conf.GetMarkerLSB () / 2;

   int32 binary_val = (int32) ((value - offset) * ev_conf.GetMarkerMulti ());

   return binary_val;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGD4 (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGD4 (reg_names, int32 /*pin*/, int32 value, int32 /*eventnum*/)
{
   tr_float_t offset = ev_conf.GetMarkerLSB () / 2;

   return (((tr_float_t) value / ev_conf.GetMarkerMulti ()) + offset);
}

/* ***************************************************************************** */

int32 ld_cal_TGD4 (struct ev_cal_table_t *cal_table, int32 pin, int32 eventnum)
{
   /* Where eventnum = one of EVc_TimeCalDataIndex */
   ev_scal.GetTiming () -> LoadCell (pin, EVc_BFT_T4, eventnum, cal_table -> cal_data1);
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD4CTA (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGD4CTA (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGD4CTA (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGD4CTA (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */
int32 wr_cal_TGD4CTB (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGD4CTB (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGD4CTB (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGD4CTB (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */
int32 wr_cal_TGD4CTC (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGD4CTC (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGD4CTC (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGD4CTC (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD4CTD (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_TGD4CTD (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_TGD4CTD (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_TGD4CTD (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_FATG1_IES1H (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_FATG1_IES1H (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_FATG1_IES1H (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_FATG1_IES1H (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_FATG1_IES1L (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_FATG1_IES1L (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_FATG1_IES1L (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_FATG1_IES1L (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_FATG3_IES1H (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_FATG3_IES1H (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_FATG3_IES1H (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_FATG3_IES1H (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_FATG3_IES1L (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_FATG3_IES1L (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_FATG3_IES1L (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_FATG3_IES1L (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

/* ***************************************************************************** */

int32 wr_cal_FATG2_IES2H (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_FATG2_IES2H (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_FATG2_IES2H (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_FATG2_IES2H (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_FATG2_IES2L (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_FATG2_IES2L (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_FATG2_IES2L (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_FATG2_IES2L (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_FATG4_IES2H (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_FATG4_IES2H (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_FATG4_IES2H (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_FATG4_IES2H (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_FATG4_IES2L (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_FATG4_IES2L (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_FATG4_IES2L (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_FATG4_IES2L (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_RCVER (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_RCVER (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_RCVER (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_RCVER (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_SSCVER (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_SSCVER (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_SSCVER (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_SSCVER (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_SSVERDDRL (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_SSVERDDRL (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_SSVERDDRL (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_SSVERDDRL (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_SSVERSDR (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_SSVERSDR (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_SSVERSDR (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_SSVERSDR (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

int32 wr_cal_SSVERDDRH (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

/* tr_float_t rd_cal_SSVERDDRH (int32 pin, int32 eventnum, int32 value) */
tr_float_t rd_cal_SSVERDDRH (reg_names, int32 /*pin*/, int32 /*value*/, int32 /*eventnum*/)
{
  return 0.0;
}

/* ***************************************************************************** */

int32 ld_cal_SSVERDDRH (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
   return (0);
}

/* ***************************************************************************** */

#endif // End defined (VX6)

/* ***************************************************************************** */
