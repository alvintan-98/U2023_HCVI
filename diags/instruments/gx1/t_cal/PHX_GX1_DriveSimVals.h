/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: GX1_TCal_DriveSimVals.h
//
// Purpose: Simulation support for Drive Align
//
// History:
//	05/20/2014  Adel Sawaya   Created
//
//////////////////////////////////////////////////////////////////////////

#pragma once

#include <iostream>

#define SIM_NUMOFPINS 4;

const int SIM_StartOfFail=4000;   // around 19nS( LSB=4.88pS). The fails in the below array will start at.
const int SIM_termCnt=100; // it is the Tcal terminal counter in the FB it is now set to 100.

int SIM_ArrValue[][8]={
//pin0  pin1  pin2  pin3 pin4   pin5  pin6	pin7	
{	100	,	100	,	100	,	100	,	100	,	100	,	100	,	100	},
{	100	,	80	,	100	,	100	,	100	,	100	,	100	,	100	},
{	100	,	85	,	100	,	100	,	100	,	100	,	100	,	100	},
{	100	,	70	,	100	,	100	,	100	,	100	,	100	,	100	},
{	100	,	65	,	100	,	100	,	100	,	100	,	100	,	100	},
{	100	,	50	,	100	,	100	,	100	,	100	,	100	,	100	},
{	100	,	50	,	100	,	100	,	100	,	100	,	100	,	100	},
{	100	,	43	,	100	,	100	,	100	,	100	,	100	,	100	},
{	100	,	44	,	100	,	100	,	80	,	80	,	80	,	80	},
{	100	,	33	,	100	,	100	,	85	,	85	,	85	,	85	},
{	100	,	22	,	100	,	100	,	70	,	70	,	70	,	70	},
{	100	,	12	,	100	,	100	,	65	,	65	,	65	,	65	},
{	80	,	2	,	100	,	100	,	50	,	50	,	50	,	50	},
{	85	,	0	,	100	,	100	,	50	,	50	,	50	,	50	},
{	70	,	2	,	80	,	100	,	43	,	43	,	43	,	43	},
{	65	,	0	,	85	,	100	,	44	,	44	,	44	,	44	},
{	50	,	0	,	70	,	100	,	33	,	33	,	33	,	33	},
{	50	,	0	,	65	,	100	,	22	,	22	,	22	,	22	},
{	43	,	0	,	50	,	100	,	12	,	12	,	12	,	12	},
{	44	,	0	,	50	,	100	,	2	,	2	,	2	,	2	},
{	33	,	0	,	43	,	100	,	0	,	0	,	0	,	0	},
{	22	,	0	,	44	,	100	,	2	,	2	,	2	,	2	},
{	12	,	0	,	33	,	100	,	0	,	0	,	0	,	0	},
{	2	,	0	,	22	,	100	,	0	,	0	,	0	,	0	},
{	0	,	0	,	12	,	80	,	0	,	0	,	0	,	0	},
{	2	,	0	,	2	,	85	,	0	,	0	,	0	,	0	},
{	0	,	0	,	0	,	70	,	0	,	0	,	0	,	0	},
{	0	,	0	,	2	,	65	,	0	,	0	,	0	,	0	},
{	0	,	0	,	0	,	50	,	0	,	0	,	0	,	0	},
{	0	,	0	,	0	,	50	,	0	,	0	,	0	,	0	},
{	0	,	0	,	0	,	43	,	0	,	0	,	0	,	0	},
{	0	,	0	,	0	,	44	,	0	,	0	,	0	,	0	},
{	0	,	0	,	0	,	33	,	0	,	0	,	0	,	0	},
{	0	,	0	,	0	,	22	,	0	,	0	,	0	,	0	},
{	0	,	0	,	0	,	12	,	0	,	0	,	0	,	0	},
{	0	,	0	,	0	,	2	,	0	,	0	,	0	,	0	},
{	0	,	0	,	0	,	0	,	0	,	0	,	0	,	0	},
{	0	,	0	,	0	,	2	,	0	,	0	,	0	,	0	},
{	0	,	0	,	0	,	0	,	0	,	0	,	0	,	0	},
{	0	,	0	,	0	,	0	,	0	,	0	,	0	,	0	},
{	0	,	0	,	0	,	0	,	0	,	0	,	0	,	0	},
{	0	,	0	,	0	,	0	,	0	,	0	,	0	,	0	},
{	0	,	0	,	0	,	0	,	0	,	0	,	0	,	0	},
{	0	,	0	,	0	,	0	,	0	,	0	,	0	,	0	},
{	0	,	0	,	0	,	0	,	0	,	0	,	0	,	0	},
{	0	,	0	,	0	,	0	,	0	,	0	,	0	,	0	}
};

int sizeOfSIM_ArrValue= (sizeof (SIM_ArrValue)/ sizeof (SIM_ArrValue[0]));

int maxIdxBeforeItWraps = 0x3FFF;

// Returns an integer value from 0~100 based on the given index and chNum.
int  getSimValsFromIdx( int requestedIdx, int chNum, bool isDirectionHi)
{
  int simVal=333;
  int startOfFailPerPin =  (SIM_StartOfFail+(2*(chNum%192)));
  int StartOfFailAndArrSize= startOfFailPerPin + sizeOfSIM_ArrValue;

  if(requestedIdx > maxIdxBeforeItWraps) // wraps around
	requestedIdx-=maxIdxBeforeItWraps;

  int idx=0;
  if (requestedIdx < startOfFailPerPin)
    simVal=SIM_termCnt;
  else if (requestedIdx <  StartOfFailAndArrSize){
    idx= requestedIdx  - startOfFailPerPin;
    if (idx >= sizeOfSIM_ArrValue) // should not happen
      { idx=0; std::cout<<"******************Index out of bound in getSimValsFromIdx ********"<<std::endl;}
    else
      simVal=SIM_ArrValue[idx][chNum%8];
  }
  else
    simVal=0;
  
  if (isDirectionHi)
    simVal=100-simVal;
  
  return simVal;
}

