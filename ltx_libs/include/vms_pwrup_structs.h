/*
 *      This source file is the property of LTX Corporation.
 *              Copyright 1987, LTX Corporation, Westwood, MA.
 */
/*
 *  include/vms_pwrup_structs.h
 *  
 *      Assumes:
#include <util/ltx_trans_path.h>
 *                  #include "include/hsd.h"
 * 
 *  Revision History:
 *  
 *  94-Jan-05   RTP     SPR 4550/4860 include ser num of igen(s), igen_cif(s), master_clock, master_clock_cif
 *  94-Mar-29   alski   Added ALIGN_WORD to structs.
 *  93-Jun-21   RTP     merge 4.4.1 into 4.5
 *  93-Mar-24   RTP     SPR 3907 Added VMS_SCALER_PRELOAD_BIT
 *  93-Mar-24   RTP     Changed defines for vmshr scaler
 *  93-Mar-02   RTP     Changed defines for vmshr
 *  92-Oct-09   RTP     Added defines for HD1_PWR_OK and HD2_PWR_OK
 *                      Added conditional ifdef VMS_PWRUP_STRUCTS_H
 *  92-May-04   RTP     Changed size of the vms config info
 *  92-Apr-28   RTP     Added HR_CBX_REV, NON_HR_CBX_REV, BYTE_FMTR_BIT, DMEM_FMTR_BIT,
 *                      HR_FMTR_BIT, NON_HR_FMTR_BIT, HR_CIF_BIT, NON_HR_CIF_BIT,
 *                      HR_PINCARD_BIT, NON_HR_PINCARD_BIT, VMSHR_SET_BIT, VMSHS_SET_BIT,
 *                      HR_CBX_BIT, NON_HR_CBX_BIT
 *  92-Apr-23   RTP     Added VMSHR_SET and VMSHS_SET options
 *  92-Mar-13   RTP     Added more VMS options
 *  92-Mar-10   RTP     Added VMS options
 *  92-Jan-30   RTP     Added struct VMS_ID_AP for sending vms id info to the formatters
 *                          struct VMS_CAL_DATA_INFO the channel information
 *                          struct TC_LD_VMS_CAL_FILE_T the vms cal stuff on the stack
 */

#ifndef VMS_PWRUP_STRUCTS_H
#define VMS_PWRUP_STRUCTS_H

/*********************************************************************
 *
 *  VMS type structure
 */



typedef struct
    {
    WORD         command ALIGN_WORD;
    WORD         head ALIGN_WORD;
    LWORD        rev_info[MAX_VMS8_VMS20] ALIGN_WORD;
    WORD         end_of_ap ALIGN_WORD;
    }  VMS_ID_AP;




/*********************************************************************
 *
 *  VMS cal factor structures
 */



typedef struct
    {
    BOOL        booting ALIGN_WORD;
    LWORD       cal_data_length ALIGN_WORD;
    BOOL        ck_serial_numbers ALIGN_WORD;
    WORD        head ALIGN_WORD;
    BOOL        serial_numb_not_ok ALIGN_WORD;
    WORD        vms_number ALIGN_WORD;
    WORD        vms_type ALIGN_WORD;
    }  VMS_CAL_DATA_INFO;



/*********************************************************************
 *
 *  VMS revisions
 *  N.B.:  MUST be duplicated in dp/f_seq.dir/include/dp_dsp_ldm_offsets.h
 */

/*  MSB first   */

#define  HD2_NON_HR_TH_BUFFER   11
#define  HD1_NON_HR_TH_BUFFER   12
#define     NON_HR_CBX_REV      13
#define     NON_HR_CIF_REV      14
#define     NON_HR_FMTR_REV     15


#define  VMS20_FMTR_FLAG        18
#define  VMS8_FMTR_FLAG         19
#define  HD2_PWR_OK             20
#define  HD1_PWR_OK             21
#define     VMSHS_SET           22
#define     VMSHR_SET           23
#define     VMS_ACTIVE          24
#define  HD2_HR_TH_BUFFER       25
#define  HD1_HR_TH_BUFFER       26
#define         HR_CBX_REV      27
#define         HR_CIF_REV      28
#define         HR_FMTR_REV     29
#define       DMEM_FMTR_REV     30
#define       BYTE_FMTR_REV     31




#define       BYTE_FMTR_BIT         ( 1 <<   (31-BYTE_FMTR_REV)      )
#define       DMEM_FMTR_BIT         ( 1 <<   (31-DMEM_FMTR_REV)      )

#define         HR_FMTR_BIT         ( 1 <<     (31-HR_FMTR_REV)      )
#define     NON_HR_FMTR_BIT         ( 1 << (31-NON_HR_FMTR_REV)      )

#define         HR_CIF_BIT          ( 1 <<     (31-HR_CIF_REV)       )
#define     NON_HR_CIF_BIT          ( 1 << (31-NON_HR_CIF_REV)       )

#define         HR_CBX_BIT          ( 1 <<     (31-HR_CBX_REV)       )
#define     NON_HR_CBX_BIT          ( 1 << (31-NON_HR_CBX_REV)       )

#define  HD1_NON_HR_TH_BUFFER_BIT   ( 1 << (31-HD1_NON_HR_TH_BUFFER) )
#define  HD2_NON_HR_TH_BUFFER_BIT   ( 1 << (31-HD2_NON_HR_TH_BUFFER) )

#define  HD1_HR_TH_BUFFER_BIT       ( 1 << (31-HD1_HR_TH_BUFFER)     )
#define  HD2_HR_TH_BUFFER_BIT       ( 1 << (31-HD2_HR_TH_BUFFER)     )

#define     VMSHR_SET_BIT           ( 1 << (31-VMSHR_SET)            )
#define     VMSHS_SET_BIT           ( 1 << (31-VMSHS_SET)            )

#define  VMS8_FMTR_BIT              ( 1 << (31-VMS8_FMTR_FLAG)       )
#define  VMS20_FMTR_BIT             ( 1 << (31-VMS20_FMTR_FLAG)      )

#define  HD1_PWR_OK_BIT             ( 1 << (31-HD1_PWR_OK)           )
#define  HD2_PWR_OK_BIT             ( 1 << (31-HD2_PWR_OK)           )

#define  VMS_CONN_BIT               1
#define  VMS_SRC_BIT                2
#define  VMS_MEA_BIT                4

#define  VMS_SCALER_PRELOAD_BIT     0x10

#endif /* VMS_PWRUP_STRUCTS_H */

