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

int convolutionalEncoder(int inPoints, int constraintLength, int *inData, int numTapsA, int numTapsB, int *genPolyA, int *genPolyB, int *punctureA, int *punctureB, int *encodedSequence)
{
/*
This function implements a convolutional encoder as a linear feedback shift register.

The parameters :
 data_in  = input data to be encoded
 gen_poly_a/_b = the polynomial which assigns the taps in the shift register to be summed 
 [0, 1, 2] means shift register elements 0, 1, and 2 are summed.

 constraint_len =  the (number of delay elements +1 )in the shift register and thus how many previous data points 
                   effect the current state.

 puncture_a/_b = the puncture pattern array element 1 is the offset into the data streams (a or b) of the first 
                 element to be removed and the next element signifies the step to the next bit to be dropped.
                 if both arrays are [0,0] no bits are lost and we have a basic coding rate R=1/2 since 1 data bit
                 produces two coded streams a and b.  The a and b bits are interleaved a,b,a,b to produce the data
                 output sequence.  This is a way to increase the coding rate as fewer encode bits are transmitted 
                 per symbol.

  the function returns an integer equal to the length of the output sequence and the array passed in should be 
  equal 2*inPoints to accommodate the maximum length sequence.
*/

int index,sumA,sumB;
int *sr,*aSequence,*bSequence;
int *tapsA,*tapsB,*tempArray1,*punctureCodeA,*punctureCodeB;
int *tempArray2;
int i,k;     // array index counters


sr = new int[constraintLength];    // length of shift register
tapsA = new int[numTapsA];
tapsB = new int[numTapsB];
tempArray1 = new int[inPoints];
tempArray2 = new int[2*inPoints];  // max length of output sequence
aSequence = new int[inPoints];
bSequence = new int[inPoints];
punctureCodeA = new int[2];  // always 2 element Array 
punctureCodeB = new int[2];
	for( int i = 0;i < 2*inPoints-1; i++ )
	tempArray2[ i ] = 0;

// intialize shift registers
	for (i=0; i<inPoints; i++)
	{
		tempArray1[i] = inData[i];
	}	
	for (i=0; i<numTapsA; i++)
	{
		tapsA[i] = genPolyA[i];
	}	
	for (i=0; i<numTapsB; i++)
	{
		tapsB[i] = genPolyB[i];
	}	
	for (i=0; i<2; i++)
	{
		punctureCodeA[i] = punctureA[i];
		punctureCodeB[i] = punctureB[i];
	}	
	ArrayZero(constraintLength,sr);
	ArrayZero(inPoints,aSequence);
	ArrayZero(inPoints,bSequence);
// initialize output array
	ArrayZero(2*inPoints,encodedSequence);

for (i=0; i<inPoints; i++)
{
	sr[0] = tempArray1[i];
	sumA = 0;
	sumB = 0;
	for (k=0; k<numTapsA; k++)
	{
		sumA = sumA + sr[tapsA[k]];
	}
	for (k=0; k<numTapsB; k++)
	{
		sumB = sumB + sr[tapsB[k]];
	}
	aSequence[i] = sumA%2;
	bSequence[i] = sumB%2;
	ArrayShift (constraintLength, 1, sr,sr);
}

if ((punctureCodeA[1] == 0)&(punctureCodeB[1]==0))  // coding rate = 1/2 without puncturing
{
	// output array is just the interleaved a and b sequences
	memset(encodedSequence,0,2*inPoints*sizeof(int));
	for (i=0; i<2*inPoints; i=i+2)
	{
		tempArray2[i] = aSequence[i/2];
		tempArray2[i+1] = bSequence[i/2];
	}
	index = 2*inPoints; 
}
else
{
	index = 0;
	for (i=0;i<2*inPoints;i=i+2)
	{
		if ((i>= punctureCodeA[0])&(punctureCodeA[0]>0))
		{
			if (((i/2-punctureCodeA[0])%punctureCodeA[1])!=0)
			{
				tempArray2[index] = aSequence[i/2];
				index++;
			}
			
		}
		else
		{
			tempArray2[index] = aSequence[i/2];
			index++;
		}
		if ((i>= punctureCodeB[0])&(punctureCodeB[0]>0))
		{
			if (((i/2-punctureCodeB[0])%punctureCodeB[1])!=0)
			{
				tempArray2[index] = bSequence[i/2];
				index++;
			}
			
		}
		else
		{
			tempArray2[index] = bSequence[i/2];
			index++;
		}
	}
}
memcpy(encodedSequence,tempArray2,index*sizeof(int));
delete [] tapsA; 
delete [] tapsB;
delete [] tempArray1;
delete [] tempArray2;  
delete [] aSequence;
delete [] bSequence;
delete [] punctureCodeA; 
delete [] punctureCodeB;
delete [] sr;

return (index);

}	

void dataInterleaver80211a(int inPoints, int codedBitsPerSubcarrier, int *inData, int *outData)
{
/*
 This function implements an 802.11a compliant data interleaver.  This interleaver takes convolutionally encoded
 data stream (data_in) and performs the 2 step interleaving process:

 The number of coded bits per ofdm symbol = length(data_in) = Ncbps

 The first permutation index i = (Ncbps/16)*mod(k-1,16)+round(k-1/16-0.5) k = 1..Ncbps

 s = max(coded_bits_per_subcarrier/2,1)
 Ths second permutation index j = s*round(i-1/s-0.5)+mod(i-1+Ncbps-round(16*(i-1)/Ncbps -0.5)),s) i=1..Ncbps
*/
int s,Ncbps,Nsym,tempVal1,tempVal2;
int *tempArray1,*encodedDataSymbol;
int *firstPermutationArray,*firstPermutationIndex,*secondPermutationIndex,*secondPermutationArray;
int i,k;     // array index counters

Ncbps = codedBitsPerSubcarrier*48; //coded bits per ofdm symbol

tempArray1 = new int[inPoints];
encodedDataSymbol = new int[Ncbps];
firstPermutationArray = new int[Ncbps];
firstPermutationIndex = new int[Ncbps];
secondPermutationArray = new int[Ncbps];
secondPermutationIndex = new int[Ncbps];

memcpy(tempArray1,inData,inPoints*sizeof(int));
memset(outData,0,inPoints*sizeof(int));

if ((double)(codedBitsPerSubcarrier)/2.0 < 1.0)
    s = 1;
else
    s = codedBitsPerSubcarrier/2;

Nsym = int((double)(inPoints)/(double)(Ncbps) + 0.5);


for (i=0; i<Nsym; i++)
{
	memcpy(encodedDataSymbol,tempArray1,Ncbps*sizeof(int));

	for (k=0; k<Ncbps; k++)
	{
		firstPermutationIndex[k] = (Ncbps/16)*(k%16)+(int)((double)(k)/16.0);
        firstPermutationArray[firstPermutationIndex[k]] = encodedDataSymbol[k];
	}
	for (k=0; k<Ncbps; k++)
	{
		tempVal1 = ((int)((double)(firstPermutationIndex[k])/(double)(s)))*s;
		tempVal2 = ((firstPermutationIndex[k]+Ncbps-(int)((double)(16*firstPermutationIndex[k])/(double)Ncbps))%s);
		secondPermutationIndex[k] = tempVal1+tempVal2;
        secondPermutationArray[secondPermutationIndex[k]] = firstPermutationArray[firstPermutationIndex[k]];
	}
	for (k=0; k<Ncbps; k++)
	{
		outData[i*Ncbps+k] = secondPermutationArray[k];
	}
	ArrayShift (inPoints, Ncbps, tempArray1,tempArray1);
}

	delete [] tempArray1;
	delete [] encodedDataSymbol;
	delete [] firstPermutationArray;
	delete [] firstPermutationIndex;
	delete [] secondPermutationArray;
	delete [] secondPermutationIndex;
}

int dataGeneration80211a(int dataLength, codingRate codingRateVal, int bitsPerSubcarrier, int messageDataLength, bool test, int *outData)
{
/*
 This function creates the payload data to be grouped and mapped into OFDM symbols.

 The parameters are:
 dataLength = implies the size of the prbs sequence to create message data  
 minTestBits = number of bits from the prbs sequence are used as the message signal.
 CR = the coding rate of the convolutional encoder only MLIB_ONEHALF, MLIB_THREEQUARTERS and MLIB_TWOTHIRDS are 
      allowed parameter values.
 bitsPerSubcarrier = Number of coded bits per subcarrier, which tells the data interleaver how to perform its function

 define puncture start bit and step size based on the allowed coding rates of 1/2, 3/4, and 2/3
 the flag test allows the use of the data array from the 802.11 specification example 
 the function returns an integer which tells the calling procedure the actual length of the encoded
 and interleaved data stream.
*/
int /*padBits,*/numTapsA,numTapsB;
int *tempData,*scrambledData,*prbsSequence;
int genPolyA[5],genPolyB[5]; // generator polynomials for 80211a convolutional encoder
int encodedDataLength;
int testData[200],punctureA[2],punctureB[2],feedBackTaps[2];  // test Data from 80211a spec
int bitVal[4];  // translate decimal equivalent hex test data to 4 bit binary 
int i,k,count,exponent;     // array index counters

switch (codingRateVal)  //these are zero based arrays 
{
	case MLIB_ONEHALF:
	    punctureA[0] = 0; punctureA[1] = 0;
	    punctureB[0] = 0; punctureB[1] = 0;
		break;
	case MLIB_THREEQUARTERS:
	    punctureA[0] = 2; punctureA[1] = 3;
	    punctureB[0] = 1; punctureB[1] = 3;
		break;
	case MLIB_TWOTHIRDS:
	    punctureA[0] = 0; punctureA[1] = 0;
	    punctureB[0] = 1; punctureB[1] = 2;
}

tempData = new int[dataLength];
scrambledData = new int[dataLength];
memset(tempData,0,dataLength*sizeof(int));
memset(outData,0,2*dataLength*sizeof(int));
//padBits = dataLength-messageDataLength-22;

if(!test)
{    
	prbsSequence = new int[messageDataLength];
	exponent = NextPowerOf2Exponent(messageDataLength);

	prbsGen(exponent,true,prbsSequence);
    
	// Since the data array is initialized to zero, the service field (16bits), the prescrambled tail(6bits)
	// and pad bits are already set to zero
	for (i=0;i<messageDataLength;i++)
	{
		tempData[16+i] = prbsSequence[i];
	}
	delete [] prbsSequence;
}
else
{
	define80211aTestData (testData);
	count = 16;
	for (i=0;i<200;i=i+2) // there are 200 data bits in the test data pattern
	{	
		bitValue(testData[i+1], 4, true, bitVal);
		for (k=0;k<4;k++)
			tempData[count+k] = bitVal[k];
		count = count+4;
		bitValue(testData[i], 4, true, bitVal);
		for (k=0;k<4;k++)
			tempData[count+k] = bitVal[k];
		count = count+4;
	}

}
// Define feedback taps for data scrambler in 80211 spec shift register is of length 7
feedBackTaps[0] = 6;
feedBackTaps[1] = 3;

dataScrambler(7, dataLength, 2, feedBackTaps, tempData, scrambledData, test );
// replace scrambled 6 tail bits with new 0 elements to initialize convolutional encoder
for (i=0;i<6;i++)
	scrambledData[dataLength-6+i] = 0;

// encode scrambled data with convolutional encoder of constraint length 7 and generator polynomials 133 171 base 8 
// the coding rate parameter, CR dictates any puncturing requirements as per the 802.11a spec 
numTapsA = 5;
numTapsB = 5;

genPolyA[0] = 0;
genPolyA[1] = 2;
genPolyA[2] = 3;
genPolyA[3] = 5;
genPolyA[4] = 6;

genPolyB[0] = 0;
genPolyB[1] = 1;
genPolyB[2] = 2;
genPolyB[3] = 3;
genPolyB[4] = 6;


encodedDataLength = convolutionalEncoder(dataLength, 7, scrambledData, numTapsA, numTapsB, genPolyA, genPolyB, punctureA, punctureB, outData);

delete [] tempData;
delete [] scrambledData;

return (encodedDataLength);

}
void define80211aTestData (int *testData)
{
/*
	This function defines the test data array used in the 80211a specification example
*/
	memset(testData,0,200*sizeof(int));

	testData[0] = 0;
	testData[1] = 4;
	testData[2] = 0;
	testData[3] = 2;
	testData[4] = 0;
	testData[5] = 0;
	testData[6] = 2;
	testData[7] = 14;
	testData[8] = 0;
	testData[9] = 0;
	testData[10] = 6;
	testData[11] = 0;
	testData[12] = 0;
	testData[13] = 8;
	testData[14] = 12;
	testData[15] = 13;
	testData[16] = 3;
	testData[17] = 7;
	testData[18] = 10;
	testData[19] = 6;
	testData[20] = 0;
	testData[21] = 0;
	testData[22] = 2;
	testData[23] = 0;
	testData[24] = 13;
	testData[25] = 6;
	testData[26] = 0;
	testData[27] = 1;
	testData[28] = 3;
	testData[29] = 12;
	testData[30] = 15;
	testData[31] = 1;
	testData[32] = 0;
	testData[33] = 0;
	testData[34] = 6;
	testData[35] = 0;
	testData[36] = 0;
	testData[37] = 8;
	testData[38] = 10;
	testData[39] = 13;
	testData[40] = 3;
	testData[41] = 11;
	testData[42] = 10;
	testData[43] = 15;
	testData[44] = 0;
	testData[45] = 0;
	testData[46] = 0;
	testData[47] = 0;
	testData[48] = 4;
	testData[49] = 10;
	testData[50] = 6;
	testData[51] = 15;
	testData[52] = 7;
	testData[53] = 9;
	testData[54] = 2;
	testData[55] = 12;
	testData[56] = 2;
	testData[57] = 0;
	testData[58] = 6;
	testData[59] = 2;
	testData[60] = 7;
	testData[61] = 2;
	testData[62] = 6;
	testData[63] = 9;
	testData[64] = 6;
	testData[65] = 7;
	testData[66] = 6;
	testData[67] = 8;
	testData[68] = 7;
	testData[69] = 4;
	testData[70] = 2;
	testData[71] = 0;
	testData[72] = 7;
	testData[73] = 3;
	testData[74] = 7;
	testData[75] = 0;
	testData[76] = 6;
	testData[77] = 1;
	testData[78] = 7;
	testData[79] = 2;
	testData[80] = 6;
	testData[81] = 11;
	testData[82] = 2;
	testData[83] = 0;
	testData[84] = 6;
	testData[85] = 15;
	testData[86] = 6;
	testData[87] = 6;
	testData[88] = 2;
	testData[89] = 0;
	testData[90] = 6;
	testData[91] = 4;
	testData[92] = 6;
	testData[93] = 9;
	testData[94] = 7;
	testData[95] = 6;
	testData[96] = 6;
	testData[97] = 9;
	testData[98] = 6;
	testData[99] = 14;
	testData[100] = 6;
	testData[101] = 9;
	testData[102] = 7;
	testData[103] = 4;
	testData[104] = 7;
	testData[105] = 9;
	testData[106] = 2;
	testData[107] = 12;
	testData[108] = 0;
	testData[109] = 10;
	testData[110] = 4;
	testData[111] = 4;
	testData[112] = 6;
	testData[113] = 1;
	testData[114] = 7;
	testData[115] = 5;
	testData[116] = 6;
	testData[117] = 7;
	testData[118] = 6;
	testData[119] = 8;
	testData[120] = 7;
	testData[121] = 4;
	testData[122] = 6;
	testData[123] = 5;
	testData[124] = 7;
	testData[125] = 2;
	testData[126] = 2;
	testData[127] = 0;
	testData[128] = 6;
	testData[129] = 15;
	testData[130] = 6;
	testData[131] = 6;
	testData[132] = 2;
	testData[133] = 0;
	testData[134] = 4;
	testData[135] = 5;
	testData[136] = 6;
	testData[137] = 12;
	testData[138] = 7;
	testData[139] = 9;
	testData[140] = 7;
	testData[141] = 3;
	testData[142] = 6;
	testData[143] = 9;
	testData[144] = 7;
	testData[145] = 5;
	testData[146] = 6;
	testData[147] = 13;
	testData[148] = 2;
	testData[149] = 12;
	testData[150] = 0;  
	testData[151] = 10;
	testData[152] = 4;
	testData[153] = 6;
	testData[154] = 6;
	testData[155] = 9;
	testData[156] = 7;
	testData[157] = 2;
	testData[158] = 6;
	testData[159] = 5;
	testData[160] = 2;
	testData[161] = 13;
	testData[162] = 6;
	testData[163] = 9;
	testData[164] = 6;
	testData[165] = 14;
	testData[166] = 7;
	testData[167] = 3;
	testData[168] = 6;
	testData[169] = 9;
	testData[170] = 7;
	testData[171] = 2;
	testData[172] = 6;
	testData[173] = 5;
	testData[174] = 6;
	testData[175] = 4;
	testData[176] = 2;
	testData[177] = 0;
	testData[178] = 7;
	testData[179] = 7;
	testData[180] = 6;
	testData[181] = 5;
	testData[182] = 2;
	testData[183] = 0;
	testData[184] = 7;
	testData[185] = 4;
	testData[186] = 7;
	testData[187] = 2;
	testData[188] = 6;
	testData[189] = 5;
	testData[190] = 6;
	testData[191] = 1;
	testData[192] = 13;
	testData[193] = 10;
	testData[194] = 5;
	testData[195] = 7;
	testData[196] = 9;
	testData[197] = 9;
	testData[198] = 14;
	testData[199] = 13;

}


void dataScrambler(int srLength, int inPoints, int numTaps, int *feedBackTaps, int *inData, int *scrambledData, bool test )
{
/*
 This function implements a data scrambler as a linear feedback shift register.  The parameter shift_reg_len dictates
 the number of taps in the shift register and the generator polynomial is an array of tap elements to be summed modulo
 2 at each shift state.  If the data in is a scrambled sequence with the same generator polynomial, data out will be the 
 original unscrambled sequence and so the descrambling operation can be performed with the same function. The flag test
 is used to initialize the scrambler per the 802.11a spec

*/
int bit,sum;
int *sr,*tempArray1,*tempArray2;
int i,k;     // array index counters

tempArray1 = new int[inPoints];
tempArray2 = new int[numTaps];
sr = new int[srLength];
memcpy(tempArray1,inData,inPoints*sizeof(int));
memcpy(tempArray2,feedBackTaps,numTaps*sizeof(int));

memset(scrambledData,0,inPoints*sizeof(int));

if (test)  // if test then initialize shift register per 80211a example
	bitValue(93,srLength,true,sr);
else	//initialize shift register to the all 1's state
	memset(sr,1,srLength*sizeof(int));

bit = 0; 
for (i=0; i<inPoints; i++)
{	
	scrambledData[i] = (tempArray1[i]+bit)%2;
	ArrayShift (srLength, 1, sr,sr);
	sr[0] = bit;
	sum = 0;
	for (k=0; k<numTaps; k++)
	{
		sum = sum+sr[tempArray2[k]];
	}
	bit = (sum%2);
}
delete [] sr;
delete [] tempArray1;
delete [] tempArray2;

}
template <class T>
void preambleGeneration80211aTemplate(T *preamble80211a, T *sampleOverlap)
{
/*
 This function produces the 802.11a compliant preamble consisting of 10periods of the short training sequence and 2 periods
 of the long training sequence the function returns a double which is the sample overlap to be added to the next ofdm symbol
*/
	int i,k,fftLength,extendedSequenceLength,/*shortSeqBins,*/cyclicExtensionLength;
	int onesBins[31],negOnesBins[21],cyclicPrefixLength; // total long code carriers is 52
	int shortSeqBinSet[6];
	double *shortSequence,*longSequence;
	double *extendedShortSequence,*extendedLongSequence;
	double *cyclicExtension,*cyclicPrefix;
	double shortSequenceScale = sqrt(13.0/6.0);
	double window = 0.5;  // rectangular window multiplies all values by one except initial value which is 0.5

// The cfft in Mathlib uses the complex fft structure DC cosF1,sinF1, F2,... NYQ, -(NYQ-1),... -F2, cos(-F1) sin(-F1)
// in order to obtain 64 complex values the complex fft size must be twice the size
fftLength = 64*2;
extendedSequenceLength = 5*fftLength/2;
cyclicExtensionLength = fftLength/4;
cyclicPrefixLength = fftLength/2;

shortSequence = new double[fftLength];
cyclicExtension = new double[cyclicExtensionLength];
cyclicPrefix = new double[cyclicPrefixLength];
extendedShortSequence = new double[extendedSequenceLength];
extendedLongSequence = new double[extendedSequenceLength];

memset(shortSequence,0,fftLength*sizeof(double));
memset(extendedShortSequence,0,extendedSequenceLength*sizeof(double));

ArrayZero(5*fftLength,preamble80211a);
ArrayZero(2,sampleOverlap);

//shortSeqBins = 6;
shortSeqBinSet[0] = 4;
shortSeqBinSet[1] = 8;
shortSeqBinSet[2] = 12;
shortSeqBinSet[3] = 16;
shortSeqBinSet[4] = 20;
shortSeqBinSet[5] = 24;

// Define complex frequency data for short sequence carriers
shortSequence[shortSeqBinSet[0]*2]	= -1.0;
shortSequence[shortSeqBinSet[0]*2+1]= -1.0;
shortSequence[fftLength - 2*shortSeqBinSet[0]]	= 1.0;
shortSequence[fftLength - 2*shortSeqBinSet[0]+1]= 1.0;

shortSequence[shortSeqBinSet[1]*2]  = -1.0;
shortSequence[shortSeqBinSet[1]*2+1]= -1.0;
shortSequence[fftLength - 2*shortSeqBinSet[1]]  = -1.0;
shortSequence[fftLength - 2*shortSeqBinSet[1]+1]= -1.0;

shortSequence[shortSeqBinSet[2]*2]  = 1.0;
shortSequence[shortSeqBinSet[2]*2+1]= 1.0;
shortSequence[fftLength - 2*shortSeqBinSet[2]]  = -1.0;
shortSequence[fftLength - 2*shortSeqBinSet[2]+1]= -1.0;

shortSequence[shortSeqBinSet[3]*2]  = 1.0;
shortSequence[shortSeqBinSet[3]*2+1]= 1.0;
shortSequence[fftLength - 2*shortSeqBinSet[3]]  = 1.0;
shortSequence[fftLength - 2*shortSeqBinSet[3]+1]= 1.0;

shortSequence[shortSeqBinSet[4]*2]  = 1.0;
shortSequence[shortSeqBinSet[4]*2+1]= 1.0;
shortSequence[fftLength - 2*shortSeqBinSet[4]]  = -1.0;
shortSequence[fftLength - 2*shortSeqBinSet[4]+1]= -1.0;

shortSequence[shortSeqBinSet[5]*2]  = 1.0;
shortSequence[shortSeqBinSet[5]*2+1]= 1.0;
shortSequence[fftLength - 2*shortSeqBinSet[5]]  = 1.0;
shortSequence[fftLength - 2*shortSeqBinSet[5]+1]= 1.0;

ArrayScalarMultiply (fftLength, shortSequence, shortSequenceScale  ,shortSequence);
CIFFT(shortSequence,shortSequence,fftLength);
// extended short sequence is achieved by copying short Sequence and then cyclically
// appending the final quarter of the short sequence 6 times for a total of 160 points
memcpy(extendedShortSequence,shortSequence,fftLength*sizeof(double));
ArrayGetVals (fftLength,0,(fftLength/4-1),1,shortSequence,cyclicExtension);

for (i=0; i<6; i++)
{
	for(k=0;k<cyclicExtensionLength;k++)
		extendedShortSequence[cyclicExtensionLength*i+fftLength+k] = cyclicExtension[k];
}

// short training windowing is accomplished by multiplying the first element by 0.5 after cyclic extension
sampleOverlap[0] = (T)window*shortSequence[0];
sampleOverlap[1] = (T)window*shortSequence[1];
extendedShortSequence[0] = (double)sampleOverlap[0];
extendedShortSequence[1] = (double)sampleOverlap[1];
ArrayCopy(extendedSequenceLength,extendedShortSequence,preamble80211a);

//  generate the long sequence frequency domain 

longSequence = new double[fftLength];
memset(longSequence,0,fftLength*sizeof(double));
memset(extendedLongSequence,0,extendedSequenceLength*sizeof(double));

onesBins[0] = -26; onesBins[1] = -25;onesBins[2] = -22; onesBins[3] = -21; onesBins[4] = -19; onesBins[5] = -17;  
onesBins[6] = -16; onesBins[7] = -15;onesBins[8] = -14; onesBins[9] = -13; onesBins[10] = -12; onesBins[11] = -9;  
onesBins[12] = -8; onesBins[13] = -6;onesBins[14] = -4; onesBins[15] = -3; onesBins[16] = -2; onesBins[17] = -1;  
onesBins[18] = 1; onesBins[19] = 4;onesBins[20] = 5; onesBins[21] = 7; onesBins[22] = 9; onesBins[23] = 15;  
onesBins[24] = 16; onesBins[25] = 19;onesBins[26] = 21; onesBins[27] = 23; onesBins[28] = 24; onesBins[29] = 25;  
onesBins[30] = 26; 

negOnesBins[0] = -24; negOnesBins[1] = -23;negOnesBins[2] = -20; negOnesBins[3] = -18; negOnesBins[4] = -11; negOnesBins[5] = -10;  
negOnesBins[6] = -7; negOnesBins[7] = -5;negOnesBins[8] = 2; negOnesBins[9] = 3; negOnesBins[10] = 6; negOnesBins[11] = 8;  
negOnesBins[12] = 10; negOnesBins[13] = 11;negOnesBins[14] = 12; negOnesBins[15] = 13; negOnesBins[16] = 14; negOnesBins[17] = 17;  
negOnesBins[18] = 18; negOnesBins[19] = 20; negOnesBins[20] = 22;

for (i=0; i<31; i++)
{
	if (onesBins[i]<0.0)
		longSequence[fftLength - (int)fabs((double)onesBins[i])*2] = 1.0;
	else
		longSequence[onesBins[i]*2] = 1.0;
}
for (i=0; i<21; i++)
{
	if (negOnesBins[i]<0.0)
		longSequence[fftLength - (int)fabs((double)negOnesBins[i])*2] = -1.0;
	else
		longSequence[negOnesBins[i]*2] = -1.0;
}

CIFFT(longSequence,longSequence,fftLength);

ArrayGetVals (fftLength,fftLength/2,(fftLength-1),1,longSequence,cyclicPrefix);
memcpy(extendedLongSequence,cyclicPrefix,(fftLength/2)*sizeof(double));

for (i=0; i<2; i++)
{
	for(k=0;k<fftLength;k++)
		extendedLongSequence[fftLength*i+cyclicPrefixLength+k] = longSequence[k];
}

//% overlap first long sequence data point with repetition of short sequence data point
extendedLongSequence[0] = window*extendedLongSequence[0]+(double)sampleOverlap[0];
extendedLongSequence[1] = window*extendedLongSequence[1]+(double)sampleOverlap[1];

for(i=0;i<extendedSequenceLength;i++)
{
	preamble80211a[extendedSequenceLength+i] = (T)extendedLongSequence[i];
}
sampleOverlap[0] = (T)window*longSequence[0];
sampleOverlap[1] = (T)window*longSequence[1];

	delete [] shortSequence;
	delete [] longSequence;
	delete [] extendedShortSequence;
	delete [] extendedLongSequence;
	delete [] cyclicExtension;
	delete [] cyclicPrefix;


}

void signalFieldDataGeneration80211a(ofdmModulationStandard modulationStandard, int dataLengthOctets, int *signalFieldData)
{
/*
 This function produces the 802.11a compliant signal field OFDM symbol
*/

// These parameters are fixed per the 802.11a standard
//codingRate Coding_rate = MLIB_ONEHALF;  // This symbol is MLIB_BPSK modulated and the coding rate is 1/2
int punctureA[2];				   // These are forced by the Coding rate parameter above
int punctureB[2];
int genPolyA[5];
int genPolyB[5];

int Ncbps = 48;					   // Number of coded bits per ofdm symbol
int Nbpsc = 1;					   // Number of coded bits per subcarrier
int i,sum,numTapsA,numTapsB/*,encodedDataLength*/;
int signalField[24];
int dataLengthBits[12];
int *encodedData;
 
memset(signalField,0,(Ncbps/2)*sizeof(int));
memset(signalFieldData,0,Ncbps*sizeof(int));

// Complete the 4 rate bits of the signal field based on the data rate
switch (modulationStandard)
{
	case MLIB_WLAN80211A_6MBps:
		signalField[0] = 1;
		signalField[1] = 1;
		signalField[2] = 0;
		signalField[3] = 1;
		break;
	case MLIB_WLAN80211A_9MBps:
		signalField[0] = 1;
		signalField[1] = 1;
		signalField[2] = 1;
		signalField[3] = 1;
		break;
	case MLIB_WLAN80211A_12MBps:
		signalField[0] = 0;
		signalField[1] = 1;
		signalField[2] = 0;
		signalField[3] = 1;
		break;
	case MLIB_WLAN80211A_18MBps:
		signalField[0] = 0;
		signalField[1] = 1;
		signalField[2] = 1;
		signalField[3] = 1;
		break;
	case MLIB_WLAN80211A_24MBps:
		signalField[0] = 1;
		signalField[1] = 0;
		signalField[2] = 0;
		signalField[3] = 1;
		break;
	case MLIB_WLAN80211A_36MBps:
		signalField[0] = 1;
		signalField[1] = 0;
		signalField[2] = 1;
		signalField[3] = 1;
		break;
	case MLIB_WLAN80211A_TEST:
		signalField[0] = 1;
		signalField[1] = 0;
		signalField[2] = 1;
		signalField[3] = 1;
		break;
	case MLIB_WLAN80211A_48MBps:
		signalField[0] = 0;
		signalField[1] = 0;
		signalField[2] = 0;
		signalField[3] = 1;
		break;
	case MLIB_WLAN80211A_54MBps:
		signalField[0] = 0;
		signalField[1] = 0;
		signalField[2] = 1;
		signalField[3] = 1;
		break;
	case MLIB_WLAN80211B:
		break;

}

// Since the array was initialized to zero, the reserved bits and tail bits are already defined

bitValue(dataLengthOctets,12,true,dataLengthBits);
for (i=0;i<12;i++)
	signalField[5+i] = dataLengthBits[i];

// Now calculate the parity bit for the signal field 
sum = 0;
for (i=0;i<17;i++)
	sum = sum + signalField[i];
if ((sum%2)==1)
	signalField[17] = 1;

// No data scrambling is used for the signal ofdm symbol

// encode scrambled data with convolutional encoder of constraint length 7 and generator polynomials 133 171 base 8 
// the coding rate parameter, CR dictates any puncturing requirements as per the 802.11a spec 
numTapsA = 5;
numTapsB = 5;

punctureA[0] = 0;  // convolutional encoder is of rate 1/2, no puncturing required
punctureA[1] = 0;
punctureB[0] = 0;
punctureB[1] = 0;

genPolyA[0] = 0;
genPolyA[1] = 2;
genPolyA[2] = 3;
genPolyA[3] = 5;
genPolyA[4] = 6;

genPolyB[0] = 0;
genPolyB[1] = 1;
genPolyB[2] = 2;
genPolyB[3] = 3;
genPolyB[4] = 6;

// tempData2 is defined for the maximum length encoded data, we then define encodedData for the actual array size
encodedData = new int[Ncbps];
/*encodedDataLength =*/ convolutionalEncoder(24, 7, signalField, numTapsA, numTapsB, genPolyA, genPolyB, punctureA, punctureB, encodedData);

//interleave the data with a block interleaver defined by the 802.11a spec
dataInterleaver80211a(Ncbps, Nbpsc, encodedData, signalFieldData);

delete [] encodedData;


}

void preambleGeneration80211a(float *preamble80211a, float *sampleOverlap)
{
	preambleGeneration80211aTemplate(preamble80211a, sampleOverlap);
}
void preambleGeneration80211a(double *preamble80211a, double *sampleOverlap)
{
	preambleGeneration80211aTemplate(preamble80211a, sampleOverlap);
}

void preambleGeneration80211b(double *preamble80211b, double *sampleOverlap)
{
/*
 This function produces the 802.11b compliant preamble 
*/

}

void signalFieldDataGeneration80211b(ofdmModulationStandard modulationStandard, int dataLengthOctets, int *signalFieldData)
{
/*
 This function produces the 802.11b compliant signal symbol
*/


}

