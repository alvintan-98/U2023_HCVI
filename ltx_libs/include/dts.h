/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1997, LTX Corporation.
 */

/*  dts.h
 *
 *  Revision History:
 *
 *  96-11-07  ctucker Created
 */


#ifdef _LTX_CXX
extern "C"
	{
#endif
extern INT dts_status(VOID); /*get DTS staatus*/
extern INT dts_init(VOID);/*initialize DTS*/
extern INT dts_get_stats(WORD n, TEXT *stats, LWORD cc);
extern INT dts_exec_tl(WORD n); /*execute a test*/
extern INT dts_fast_exec_tl(WORD n, TEXT *stats, INT cc);
extern INT dts_store_tl(WORD n,TEXT *tl);/*store current tl*/
extern INT dts_get_all_time_data(TEXT *buf, LWORD cc);
extern INT dts_get_all_strobe_v_data(TEXT *buf, LWORD cc);
extern INT dts_go(VOID);
extern INT dts_set_timeout(INT t);
extern WORD dts_get_rev(VOID);
extern WORD dts_get_model(VOID);
extern WORD dts_get_release(VOID);

extern INT dts_cal_signal_off(VOID);
extern INT dts_cal_signal_on(VOID);
extern INT dts_start_internal_cal(VOID);
extern INT dts_get_internal_cal_status(VOID);
extern INT dts_external_cal(VOID);
extern INT dts_select_cal_signal( WORD );

#define STS_OK 0
#define DTS_ERR -1
#define	DTS_BUSY 1


#define DTS_GPIB_ADDR 5

#define DTS_SIM_ID "WAVE,DTS-2070,03.05"

#define DTS_MODEL_NUMBER 	(2070)
#define DTS_ID_STR 			"*IDN?"
#define DTS_PANEL_OFF 		":DISP:PANOFF"
#define DTS_PANEL_ON 		":DISP:PANON"
#define DTS_STATS_OFF 		":DISP:STATOFF"
#define DTS_HEAD_OFF 		":SYST:HEAD OFF"
#define DTS_LONG_OFF 		":SYST:LONG OFF"
#define DTS_EVENT_STS_STR 	"*ESR?"  
#define DTS_CLS_STR 		"*CLS"
#define DTS_GO_STR 			":SYST:GO"
#define DTS_INT_CAL_STR 	":CAL:INT"
#define DTS_EXT_CAL_STR 	":CAL:EXT"
#define DTS_CAL_OFF_STR 	":CAL:SIG OFF"
#define DTS_CAL_8k_STR 		":CAL:SIG 8K"
#define DTS_CAL_1M_STR 		":CAL:SIG 1M"
#define DTS_CAL_200M_STR 	":CAL:SIG 200M"


#define DTS_MAV_TO 100.0 /*wait up to DTS_MAV_TO seconds for a responce*/

#define DTS_TL_BUF_SIZE 256
#define DTS_BUF_SIZE 64


/*event status bits*/
#define URQ 0x40 /*user request*/
#define DDE 0x08
#define QYE 0x04 /*query error*/
#define RQC 0x02
#define CME 0x20 /*parse error*/
#define EXE 0x10 /*execution error*/
#define OPC 0x01

/*spoll bits*/
#define MAV 0x10 /*mesage available*/
#define ESB 0x20 /*event status bit*/
#define TRG 0x01 /*trigger*/
#define SDS 0x08 /*special device status*/
#define LCL 0x02 /*local lock out*/


#ifdef _LTX_CXX
	}
#endif



