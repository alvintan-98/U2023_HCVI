//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Todd Kemmerling
// Module: AdapterBoard.hxx
// Created: Jun 07, 1995
// Description:


#ifndef AdapterBoard_hxx
#define AdapterBoard_hxx


enum {DiagEngrBaseline = 999};                // Baseline value for when DiagEngr is true.

extern long diagEngrBaseline;
extern long baseline;                         // tester baseline
extern int  MaxThisTesterPins;
extern int  MaxFarms;
extern int  foundCBIFGL;
extern int* FarmInstalled;
extern int* FarmPecsInstalled;


void AdtBdPinGrps();                          // make the adapter board, pin groups.


#endif
