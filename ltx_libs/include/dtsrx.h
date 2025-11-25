/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1997, LTX Corporation.
 */

/*  dtsrx.h
 *
 *  Revision History:
 *
 *  97-02-01  ctucker Created
 */

#define DTSRX_SIM_ID (1823 << 4) | 0
#define DTSRX_BASE_ADDR 0x9d0000
#define DTSRX_ERR  -1

typedef struct
{
  WORD id; /*0x9d0000 id register read only*/
  WORD ch1_r_cntrl; /*0x9d0002 channel 1 relay control*/
  WORD ch2_r_cntrl; /*0x9d0004 channel 2/3 relay control*/
  WORD head; /*0x9d0006 head slelect, divider mode, cal*/
  WORD arm; /*0x9d0008 arm select*/
  WORD d_rng; /*0x9d000a delay range*/
  WORD ch1_d; /*0x9d000c channel 1 delay*/
  WORD ch2_d; /*0x9d000e channel 2 delay*/
  WORD ch3_d; /*0x9d0010 channel 3 delay*/
}DTSRX_REG;

typedef struct
{
  WORD chan1_connect;
  WORD chan2_connect;
  WORD arm1_connect;
  WORD arm2_connect;
  DTSRX_REG dtsrx_reg;
}DTSRX_STATE;

extern INT dtsrx_chan2_connection(VOID);
extern INT dtsrx_chan1_connection(VOID);

/*DTSRX delay registers*/
extern VOID dtsrx_set_muxed_chan_delay(WORD chan, WORD delay);

extern VOID dtsrx_set_muxed_ch3_d(WORD r);/*set register foo to value*/
extern VOID dtsrx_set_muxed_ch2_d(WORD r);/*set register foo to value*/
extern VOID dtsrx_set_muxed_ch1_d(WORD r);/*set register foo to value*/
extern VOID dtsrx_set_muxed1_fixed_delay(WORD r);
extern VOID dtsrx_set_muxed2_fixed_delay(WORD r);
extern VOID dtsrx_set_muxed3_fixed_delay(WORD r);

extern VOID dtsrx_set_muxed_osc(WORD on);

/*DTS channel 2 connections*/
extern VOID dtsrx_ch2_to_muxed3(VOID);
extern VOID dtsrx_ch2_to_muxed2(VOID);
extern VOID dtsrx_ch2_to_direct2(VOID);
extern VOID dtsrx_ch2_to_gnd(VOID);
extern VOID dtsrx_ch2_to_open(VOID);
extern VOID dtsrx_ch2_to_cal(VOID);


/*DTS channel 1 connections*/
extern VOID dtsrx_ch1_to_gnd(VOID);
extern VOID dtsrx_ch1_to_open(VOID);
extern VOID dtsrx_ch1_to_muxed1(VOID);
extern VOID dtsrx_ch1_to_direct1(VOID);
extern VOID dtsrx_ch1_to_cal(VOID);

/*DTS arm 2 connections*/
extern VOID dtsrx_arm2_to_gnd(VOID);
extern VOID dtsrx_arm2_to_open(VOID);
extern VOID dtsrx_arm2_to_muxed3(VOID);
extern VOID dtsrx_arm2_to_muxed2(VOID);
extern VOID dtsrx_arm2_to_muxed1(VOID);

/*DTS arm 1 connections*/
extern VOID dtsrx_arm1_to_gnd(VOID);
extern VOID dtsrx_arm1_to_open(VOID);
extern VOID dtsrx_arm1_to_muxed3(VOID);
extern VOID dtsrx_arm1_to_muxed2(VOID);
extern VOID dtsrx_arm1_to_muxed1(VOID);


extern WORD dtsrx_get_id(VOID);
extern INT dtsrx_init(VOID);

extern INT dtsrx_store(DTSRX_STATE *); /*store the DTSRx reg to n*/
extern INT dtsrx_load(DTSRX_STATE *); /*load DTSRx reg from n*/
extern VOID dtsrx_switch_head(WORD h); /*switch to head h*/


