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
#include <standard_cal.h>


#include <math.h>


/* ***************************************************************************** */

int32 wr_cal_TGR1 (reg_names, int32 /*pin*/, tr_float_t value, int32)
{
   /* NOTE:  Need parameter checking here ?? */
   tr_float_t offset = ev_conf.GetMarkerLSB () / 2;

   int32 binary_val = (int32) ((value - offset) * ev_conf.GetMarkerMulti ());

   return binary_val;
}

/* ***************************************************************************** */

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

int32 wr_cal_TGR1CTA (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGR1
    return (wr_cal_TGR1 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGR1CTA (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGR1
    return (rd_cal_TGR1 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGR1CTA (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR1CTB (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGR1
    return (wr_cal_TGR1 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGR1CTB (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGR1
    return (rd_cal_TGR1 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGR1CTB (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR1CTC (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGR1
    return (wr_cal_TGR1 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGR1CTC (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGR1
    return (rd_cal_TGR1 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGR1CTC (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR1CTD (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGR1
    return (wr_cal_TGR1 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGR1CTD (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGR1
    return (rd_cal_TGR1 (reg, pin, value, eventnum));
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

int32 wr_cal_TGR2CTA (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGR2
    return (wr_cal_TGR2 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGR2CTA (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGR2
    return (rd_cal_TGR2 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGR2CTA (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR2CTB (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGR2
    return (wr_cal_TGR2 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGR2CTB (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGR2
    return (rd_cal_TGR2 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGR2CTB (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR2CTC (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGR2
    return (wr_cal_TGR2 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGR2CTC (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGR2
    return (rd_cal_TGR2 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGR2CTC (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR2CTD (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGR2
    return (wr_cal_TGR2 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGR2CTD (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGR2
    return (rd_cal_TGR2 (reg, pin, value, eventnum));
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

int32 wr_cal_TGR3CTA (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGR3
    return (wr_cal_TGR3 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGR3CTA (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGR3
    return (rd_cal_TGR3 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGR3CTA (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR3CTB (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGR3
    return (wr_cal_TGR3 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGR3CTB (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGR3
    return (rd_cal_TGR3 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGR3CTB (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR3CTC (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGR3
    return (wr_cal_TGR3 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGR3CTC (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGR3
    return (rd_cal_TGR3 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGR3CTC (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR3CTD (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGR3
    return (wr_cal_TGR3 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGR3CTD (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGR3
    return (rd_cal_TGR3 (reg, pin, value, eventnum));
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

int32 wr_cal_TGR4CTA (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGR4
    return (wr_cal_TGR4 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGR4CTA (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGR4
    return (rd_cal_TGR4 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGR4CTA (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR4CTB (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGR4
    return (wr_cal_TGR4 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGR4CTB (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGR4
    return (rd_cal_TGR4 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGR4CTB (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR4CTC (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGR4
    return (wr_cal_TGR4 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGR4CTC (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGR4
    return (rd_cal_TGR4 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGR4CTC (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGR4CTD (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGR4
    return (wr_cal_TGR4 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGR4CTD (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGR4
    return (rd_cal_TGR4 (reg, pin, value, eventnum));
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

int32 wr_cal_TGD1CTA (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGD1
    return (wr_cal_TGD1 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGD1CTA (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGD1
    return (rd_cal_TGD1 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGD1CTA (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD1CTB (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGD1
    return (wr_cal_TGD1 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGD1CTB (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGD1
    return (rd_cal_TGD1 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGD1CTB (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD1CTC (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGD1
    return (wr_cal_TGD1 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGD1CTC (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGD1
    return (rd_cal_TGD1 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGD1CTC (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD1CTD (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGD1
    return (wr_cal_TGD1 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGD1CTD (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGD1
    return (rd_cal_TGD1 (reg, pin, value, eventnum));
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

int32 wr_cal_TGD2CTA (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGD2
    return (wr_cal_TGD2 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGD2CTA (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGD2
    return (rd_cal_TGD2 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGD2CTA (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD2CTB (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGD2
    return (wr_cal_TGD2 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGD2CTB (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGD2
    return (rd_cal_TGD2 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGD2CTB (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD2CTC (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGD2
    return (wr_cal_TGD2 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGD2CTC (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGD2
    return (rd_cal_TGD2 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGD2CTC (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD2CTD (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGD2
    return (wr_cal_TGD2 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGD2CTD (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGD2
    return (rd_cal_TGD2 (reg, pin, value, eventnum));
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

int32 wr_cal_TGD3CTA (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGD3
    return (wr_cal_TGD3 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGD3CTA (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGD3
    return (rd_cal_TGD3 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGD3CTA (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD3CTB (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGD3
    return (wr_cal_TGD3 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGD3CTB (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGD3
    return (rd_cal_TGD3 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGD3CTB (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD3CTC (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGD3
    return (wr_cal_TGD3 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGD3CTC (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGD3
    return (rd_cal_TGD3 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGD3CTC (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD3CTD (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGD3
    return (wr_cal_TGD3 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGD3CTD (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGD3
    return (rd_cal_TGD3 (reg, pin, value, eventnum));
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

int32 wr_cal_TGD4CTA (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGD4
    return (wr_cal_TGD4 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGD4CTA (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGD4
    return (rd_cal_TGD4 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGD4CTA (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD4CTB (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGD4
    return (wr_cal_TGD4 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGD4CTB (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGD4
    return (rd_cal_TGD4 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGD4CTB (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD4CTC (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGD4
    return (wr_cal_TGD4 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGD4CTC (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGD4
    return (rd_cal_TGD4 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGD4CTC (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_TGD4CTD (reg_names reg, int32 pin, tr_float_t value, int32 eventnum)
{
    // Use the same cal as TGD4
    return (wr_cal_TGD4 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

tr_float_t rd_cal_TGD4CTD (reg_names reg, int32 pin, int32 value, int32 eventnum)
{
    // Use the same cal as TGD4
    return (rd_cal_TGD4 (reg, pin, value, eventnum));
}

/* ***************************************************************************** */

int32 ld_cal_TGD4CTD (struct ev_cal_table_t * /*cal_table*/, int32 /*pin*/, int32 /*eventnum*/)
{
    return (0);
}

/* ***************************************************************************** */

int32 wr_cal_RCVER (reg_names, int32 /*pin*/, tr_float_t /*value*/, int32)
{

   return 0;
}

/* ***************************************************************************** */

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
