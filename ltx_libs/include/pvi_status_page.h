#ifndef PVI_STATUS_PAGE_H
#define PVI_STATUS_PAGE_H
/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1991 LTX Corporation
 *
 *
 * PVI_STATUS_PAGE.H -- defines for the User TM driver
 *
 *  Revision:
 *
 *      03/30/94 a;slo Added ALIGN_WORD to structs.
 *      06/18/91 tga   Moved PVI_CHAN_STATUS to end of PVI_STATUS struct.
 *      05/16/91 tga   Created this file from 5/16/91 design spec.
 */



/* ---- Structures ---- */


/* PVI_RAIL_STATUS : size = 22 bytes */


typedef struct
	{
	WORD power ALIGN_WORD;		/* on/off	offset = 0  */
	WORD gate ALIGN_WORD;		/* on/off	offset = 2  */
	WORD interlock ALIGN_WORD;	/* on/off	offset = 4  */
	FLOAT vmax ALIGN_WORD;		/* Volts	offset = 6  */
	FLOAT vmin ALIGN_WORD;		/* Volts 	offset = 10 */
	FLOAT imax ALIGN_WORD;		/* Amps		offset = 14 */
	FLOAT comp_v ALIGN_WORD;	/* compliance voltage	offset = 18 */
	} PVI_RAIL_STATUS;




/* PVI_SEQ_STATUS : size = 14 bytes */


typedef struct
	{
	WORD  seq_state ALIGN_WORD;	/*  	    offset = 22 */
	LWORD seq_mem_size ALIGN_WORD;	/* Kbytes 	offset = 24 */
	FLOAT seq_mem_used ALIGN_WORD;	/*%2.1F 	offset = 28 */
	FLOAT seq_mem_left ALIGN_WORD;	/*%2.1F 	offset = 32 */
	} PVI_SEQ_STATUS;




/* PVI_CHAN_STATUS: size = 68 bytes */


typedef struct
	{
	WORD mode ALIGN_WORD;		/* min_settling, min_overshoot, min_risetime */
	FLOAT cap_comp ALIGN_WORD; /* uf */
	WORD lp_filter ALIGN_WORD; /* on/off */
	WORD control ALIGN_WORD;	/* internal, external, ext_int, or gnd 	*/
	FLOAT timeout ALIGN_WORD;	    /* sec  	*/
	FLOAT vmax_clamp ALIGN_WORD;	/* Volts 	*/
	FLOAT vmin_clamp ALIGN_WORD;	/* Volts	*/
	FLOAT imax_clamp ALIGN_WORD;	/* Amps		*/
	WORD gate ALIGN_WORD;		/* on/off		*/
	WORD out_rly ALIGN_WORD;	/* open/closed 	*/
	WORD frc_mode ALIGN_WORD;	/* V or I 		*/
	FLOAT frc_value ALIGN_WORD;	/* Volts, or Amps 	*/
	FLOAT frc_vrange ALIGN_WORD;	/* Volts 	        */
	FLOAT frc_irange ALIGN_WORD;	/* Amps 		    */
	WORD meas_mode ALIGN_WORD;	/* V, I, or V_I	*/
	FLOAT meas_v_val ALIGN_WORD;	/* Volts 			*/
	FLOAT meas_i_val ALIGN_WORD;	/* Amps 			*/
	FLOAT meas_vrange ALIGN_WORD;	/* Volts 			*/
	FLOAT meas_irange ALIGN_WORD;	/* Amps				*/
	FLOAT meas_temp ALIGN_WORD;	/* Degrees Centigrade	*/
	WORD cbit_state ALIGN_WORD;	/* Open/Closed 		*/
	WORD cbit_rd_back ALIGN_WORD;	/* Open/Closed 		*/
    } PVI_CHAN_STATUS;




/* PVI_STATUS:size = 526 bytes */
/*
This structure contains the data necessary to drive the PVI Status Page Display.
*/


typedef struct
	{
	PVI_RAIL_STATUS rail_status ALIGN_WORD;
	PVI_SEQ_STATUS  seq_status ALIGN_WORD;
	PVI_CHAN_STATUS chan_status[PVI_MAX_CHAN] ALIGN_WORD;
	} PVI_STATUS;



#endif  /* PVI_STATUS_PAGE_H */
