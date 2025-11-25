/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1994, LTX Corporation
 *
 * VMS_PWRUP_CONSTS.H -- defines for the DP driver
 *
 *  Revision:   
 *
 *      97-04-14    RTP     HSDP removed VMSHR/S_CAL_FILE_ID_WO_HSDP
 *      97-01-23    RTP     HSDP added VMSHR/S_CAL_FILE_ID_WO_HSDP
 *      94-Jan-13   RTP     Created.
 */
#ifndef VMS_PWRUP_CONSTS_H 
#define VMS_PWRUP_CONSTS_H 

#ifdef _LTX_CXX
extern "C" 
    {
#endif

/*-------------------------------------------------------*/
/*------ Defines VMS_CAL_FILE_ID'S ----------------------*/
/*-------------------------------------------------------*/

#define     VMSHS_CAL_FILE_ID           3
#define     VMSHR_CAL_FILE_ID           2

/*-------------------------------------------------------*/
/* ----------- VMS id offsets -------------------------- */
/*-------------------------------------------------------*/

#define     DSP_FMTR_OFSET      0
#define     DSP_CIF_OFSET       1
#define     DSP_HEAD_1_OFSET    2
#define     DSP_HEAD_2_OFSET    3
#define     DSP_CBX_OFSET       4

#define     DSP_BRD_SET_SIZ     5

#define     DSP_CBXA_OFSET      0
#define     DSP_CBXB_OFSET      1
#define     DSP_CBXC_OFSET      2
#define     DSP_CBXD_OFSET      3
#define     MC_OFSET            4
#define     MC_CIF_OFSET        5
#define     IGEN1_OFSET         6
#define     IGEN1_CIF_OFSET     7
#define     IGEN2_OFSET         8
#define     IGEN2_CIF_OFSET     9

/* IGEN offsets are different for Single Bay Digital Crates */
#define     SBD_IGEN1_OFSET         4
#define     SBD_IGEN1_CIF_OFSET     5
#define     SBD_IGEN2_OFSET         6
#define     SBD_IGEN2_CIF_OFSET     7

#define     DSP_CMN_SET_SIZ    10

#ifdef _LTX_CXX
    }
#endif

#endif /* VMS_PWRUP_CONSTS_H  */
