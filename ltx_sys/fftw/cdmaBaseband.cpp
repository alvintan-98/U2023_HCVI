/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 
#include <math.h>
#include "mathConstants.h"


void defineLongCodeTapsIS95 (int *longCodeTaps)
{
/*
	This function will define the the feedback taps of the long code generation
	linear feedback shift register used in the MLIB_IS95 standard
*/
// longCodeTaps = [0,1,2,4,5,6,9,15,16,17,18,20,21,24,25,26,30,32,34,41];

longCodeTaps[0] = 0;
longCodeTaps[1] = 1;
longCodeTaps[2] = 2;
longCodeTaps[3] = 4;
longCodeTaps[4] = 5;
longCodeTaps[5] = 6;
longCodeTaps[6] = 9;
longCodeTaps[7] = 15;
longCodeTaps[8] = 16;
longCodeTaps[9] = 17;
longCodeTaps[10] = 18;
longCodeTaps[11] = 20;
longCodeTaps[12] = 21;
longCodeTaps[13] = 24;
longCodeTaps[14] = 25;
longCodeTaps[15] = 26;
longCodeTaps[16] = 30;
longCodeTaps[17] = 32;
longCodeTaps[18] = 34;
longCodeTaps[19] = 41;

	
}
void definePilotTapsIS95 (int *pilotTapsI, int *pilotTapsQ)
{
/*
	This function will define the the feedback taps of the pilot I and Q generation
	linear feedback shift register used in the MLIB_IS95 standard
*/

//	pilotTapsI = [4,6,7,8,12,14];
//	pilotTapsQ = [2,3,4,5,10,11,14];			   

pilotTapsI[0] = 4;
pilotTapsI[1] = 6;
pilotTapsI[2] = 7;
pilotTapsI[3] = 8;
pilotTapsI[4] = 12;
pilotTapsI[5] = 14;

pilotTapsQ[0] = 2;
pilotTapsQ[1] = 3;
pilotTapsQ[2] = 4;
pilotTapsQ[3] = 5;
pilotTapsQ[4] = 10;
pilotTapsQ[5] = 14;
	
}

void defineTxFilterMask_IS95 (double *hk)
{
/*
	This function will define the the feedback taps of the pilot I and Q generation
	linear feedback shift register used in the MLIB_IS95 standard
*/
	int k;

	hk[0] = -.025288315;
	hk[1] = -.034167931;
	hk[2] = -.035752323;
	hk[3] = -.016733702;
	hk[4] = 0.021602514;
	hk[5] = 0.064938487;
	hk[6] = 0.091002137;
	hk[7] = 0.081894974;
	hk[8] = 0.037071157;
	hk[9] = -.021998074;
	hk[10] = -.060716277;
	hk[11] = -.051178658;
	hk[12] = 0.007874526;
	hk[13] = 0.084368728;
	hk[14] = 0.126869306;
	hk[15] = 0.094528345;
	hk[16] = -.012839661;
	hk[17] = -.143477028;
	hk[18] = -.211829088;
	hk[19] = -.140513128;
	hk[20] = 0.094601918;
	hk[21] = 0.441387140;
	hk[22] = 0.785875640;
	hk[23] = 1.0;
	for (k=24; k<48; k++)
   	    hk[k] = hk[47-k];
	
}

void defineTxFilterMask_IS95 (float *hk)
{
/*
	This function will define the the feedback taps of the pilot I and Q generation
	linear feedback shift register used in the MLIB_IS95 standard
*/
	int k;

	hk[0] = -.025288315;
	hk[1] = -.034167931;
	hk[2] = -.035752323;
	hk[3] = -.016733702;
	hk[4] = 0.021602514;
	hk[5] = 0.064938487;
	hk[6] = 0.091002137;
	hk[7] = 0.081894974;
	hk[8] = 0.037071157;
	hk[9] = -.021998074;
	hk[10] = -.060716277;
	hk[11] = -.051178658;
	hk[12] = 0.007874526;
	hk[13] = 0.084368728;
	hk[14] = 0.126869306;
	hk[15] = 0.094528345;
	hk[16] = -.012839661;
	hk[17] = -.143477028;
	hk[18] = -.211829088;
	hk[19] = -.140513128;
	hk[20] = 0.094601918;
	hk[21] = 0.441387140;
	hk[22] = 0.785875640;
	hk[23] = 1.0;
	for (k=24; k<48; k++)
   	    hk[k] = hk[47-k];
	
}
