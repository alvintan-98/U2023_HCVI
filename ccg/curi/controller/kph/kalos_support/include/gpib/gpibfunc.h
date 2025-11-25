// Copyright (c) 1997, Credence Memory Systems -*- C++ -*-
// 
// gpibfunc.h -- gpibfunc interface
//
#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#ifndef _GPIBFUNC_H
#define _GPIBFUNC_H

#if !defined(_GPIBFUNCDLL_)
#define DLLPROTO __declspec(dllimport)
#else
#define DLLPROTO __declspec(dllexport)
#endif

#define SRQ_MASK 0x7f // gpib mask for returned status request byte

DLLPROTO int gpibGetSRQ(int dev);
DLLPROTO int gpibWrite(int dev, char *WriteChars);
DLLPROTO int gpibRead (int dev, char *buffer, int maxCnt);
DLLPROTO BOOL gpibReady(int dev);
DLLPROTO BOOL gpibListen(int dev,int pad);
DLLPROTO int gpibFind(char *device);
DLLPROTO int gpibConfig(int dev, int option, int val);
DLLPROTO int gpibOnline(int dev, int online);
DLLPROTO int gpibClear(int dev);
DLLPROTO int gpibStatus(unsigned int *p_ibsta, unsigned int *p_iberr, int *p_ibcntl);
DLLPROTO int gpibWait(int dev, int mask);
DLLPROTO int gpibRsp(int dev, char *srq);
DLLPROTO int gpibDev(int BdIndex, int pad, int sad, int tmo, int eot, int eos);


// do not add any lines below this one

#endif
