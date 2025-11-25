/*
 * Copyright (c) 2004 LTX Corp.
 * All Rights Reserved
 */
#ifndef CXE_THERMAL_H
#define CXE_THERMAL_H

// 1 cage in table, first cage
//#define NUM_OVI  3
//#define NUM_VI16 4
//#define NUM_DIG   2
//#define NUM_AWG   2
//#define NUM_DDP   8

// four cages in table
#define NUM_OVI  12
#define NUM_VI16 16
#define NUM_DIG   7
#define NUM_AWG   7
#define NUM_DDP   8

extern UINT OVI_SLOTS[];
extern UINT VI16_SLOTS[];
extern UINT DIG_SLOTS[];
extern UINT AWG_SLOTS[];
extern UINT DDP_SLOTS[];
extern UINT DIGHR_SLOT;
extern UINT AWGHR_SLOT;


#define TSET1 "TSet1"
#define TSET2 "TSet2"
#define SENDPINS "SendChanMap"
#define RECEIVEPINS "ReceiveChanMap"
#define ALLPINS "AllPins"

extern	double   oviCurrent;
extern	double   vi16Current;


#endif