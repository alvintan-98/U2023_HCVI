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

template <class T>
void prbsGenTemplate(int degree, bool complete, T *prbsSequence)
{
// This function produces a maximum length sequence of pseudo random "nrz" data. The parameter complete finishes the
// the pseudorandom sequence to 2^degree bits instead of 2^degree -1 bits.  Certain properties of the prbs sequence can
// vanish for example cross correlation properties when the sequence is completed.  

int numTaps,a,bit,sum;
int *feedBackTaps,*sr;
int i,k;     // array index counters
a = (int)pow(2.0f,(float)degree); // max length of output sequence 
if (complete)
{
	ArrayZero(0,a-1,prbsSequence);
}
else
{
	ArrayZero(0,a-2,prbsSequence);
}
feedBackTaps = new int[4]; // max number of feedBack taps
sr = new int[degree];    // length of shift register

// intialize feedback taps and sr
ArrayZero(0,3,feedBackTaps);
ArrayZero(0,degree-1,sr);

sr[0] = 1;
numTaps = 2;

switch (degree)
{
    case 1: 
			
		break;

	case 2: 
		feedBackTaps[0] = 0;
		feedBackTaps[1] = 1;	
        break;

	case 3: 
		feedBackTaps[0] = 0;
		feedBackTaps[1] = 2;	
        break;

	case 4: 
		feedBackTaps[0] = 0;
		feedBackTaps[1] = 3;	
        break;

	case 5: 
		feedBackTaps[0] = 1;
		feedBackTaps[1] = 4;	
        break;

	case 6: 
		feedBackTaps[0] = 0;
		feedBackTaps[1] = 5;	
        break;

	case 7: 
		feedBackTaps[0] = 2;
		feedBackTaps[1] = 6;	
        break;

	case 8: 
		feedBackTaps[0] = 0;
		feedBackTaps[1] = 2;	
		feedBackTaps[2] = 4;
		feedBackTaps[3] = 7;
		numTaps = 4;
        break;

	case 9: 
		feedBackTaps[0] = 3;
		feedBackTaps[1] = 8;	
        break;

	case 10: 
		feedBackTaps[0] = 2;
		feedBackTaps[1] = 9;	
       	break;

	case 11: 
		feedBackTaps[0] = 1;
		feedBackTaps[1] = 10;	
        break;

	case 12: 
		feedBackTaps[0] = 0;
		feedBackTaps[1] = 3;	
		feedBackTaps[0] = 5;
		feedBackTaps[1] = 11;	
		numTaps = 4;
        break;

	case 13: 
		feedBackTaps[0] = 0;
		feedBackTaps[1] = 2;	
		feedBackTaps[0] = 3;
		feedBackTaps[1] = 12;	
		numTaps = 4;
        break;

	case 14: 
		feedBackTaps[0] = 0;
		feedBackTaps[1] = 5;	
		feedBackTaps[0] = 9;
		feedBackTaps[1] = 13;	
		numTaps = 4;
        break;

	case 15: 
		feedBackTaps[0] = 0;
		feedBackTaps[1] = 14;	
        break;

	case 16: 
		feedBackTaps[0] = 0;
		feedBackTaps[1] = 2;	
		feedBackTaps[0] = 11;
		feedBackTaps[1] = 15;	
		numTaps = 4;
       	break;

}	// end of switch

prbsSequence[0] = (T)sr[0];
// a true prbs sequence is of length a - 1
if (degree > 1)
{
	for (i=1; i<a-1; i++)
	{
		sum = 0;
		for (k=0; k<numTaps; k++)
		{
			sum = sum+sr[feedBackTaps[k]];
		}
		bit = (sum%2);
		ArrayShift (degree, 1, sr,sr);
		sr[0] = bit;
		prbsSequence[i] = (T) bit;
	}
}
/*
	 Since the period of the prbs sequence is 2^degree and the shift register was initialized to the
	 all zeros state with a 1 in the lsb position, the last n bits where n = degree-1 will be zeros.
	 therefore we can always add a zero at the end of the sequence to pad the length to 2^degree.
*/
	if (complete)
	    prbsSequence[a-1] = (T)0;  // this equals number of 1's and 0's

	delete [] feedBackTaps;
	delete [] sr;
}	
template <class T, class U> 
void bipolarDataTemplate(int inPoints, T * inArray, U *outArray)
// This function takes nrz data (1,0) pattern and converts in to a (1,-1) pattern.
{

	int		i;

	for (i=0; i<inPoints; i++)
	{
		outArray[i] = (U) ((T)2*inArray[i]-(T)1);

	}
}
template <class T>
void clockGenTemplate(int numPoints,T *outArray)
// This function creates a (1,0) pattern of length numPoints.  By 
// choice outArray[0] = 1;
{
	int i;
	ArrayZero(0,numPoints-1,outArray);
	outArray[0] = (T)1;
	for (i=1; i<numPoints; i++)
	{
		if ((i%2) == 0)
			outArray[i] = (T)1;
	}

}
template <class T, class U> 
void overSampledDataGenTemplate(int inPoints, int osf, T *inArray,U *outArray)
// This function creates an over sampled data array by repeating the input
// data point osf times.  The output array is therefore of lenght numPoints*osf;
{
	int i,k;

	if (osf > 1)
	{
		for (i=0; i<inPoints; i++)
		{
			for (k=0; k<osf; k++)
			{
				outArray[osf*i+k] = (U)inArray[i];
			}

		}
	}
	else
	{
		for (i=0; i<inPoints; i++)
		{
			outArray[i] = (U) inArray[i];
		}
	}
	//delete [] tempArray1;
}
template <class T, class U>
void quadratureDataGenTemplate(int inPoints, T *inArray, U *outArrayI, U *outArrayQ)
// This function takes in a serial data stream and creates two even and odd data streams.
{
	int i;

	for (i=0; i<inPoints; i=i+2)
	{
		outArrayI[i/2] = (U)inArray[i];
		outArrayQ[i/2] = (U)inArray[i+1];
	}
		
}


template <class T>
void differentialEncoderTemplate(int inPoints, T modulus,  T *inArray, T *outArray)
// This function takes in a serial data stream and creates a differentially encoded
// output stream.  for binary data (1,0) modulus = 2, for decimal data (0,...,9) modulus = 10.
{

	int i;

	// The initial state of the coded symbol is 0 so the first output
	// is the original bit
	outArray[0] = inArray[0];
	for (i=1; i<inPoints; i++)
	{
		outArray[i] = ((inArray[i]+outArray[i-1])%modulus);
	}
}



void lfsrSequenceGen(int degree, int numTaps, int numPoints, int *feedBackTaps, int *lfsrSequence)
{
// This function generates a bit sequence of length numPoints from a linear feedback shift register.
// The parameter numTaps define the number of elements in the feedback loop and the array feedBackTaps
// contains the element numbers from left to right (lsb to msb).  The lfsr will be initialized to all
// zeros with a 1 in the lsb position.  

int bit,sum;
int *sr;
int i,k;     // array index counters

memset(lfsrSequence,0,numPoints*sizeof(int));

sr = new int[degree];    // length of shift register

// intialize shift register
memset(sr,0,degree*sizeof(int));
sr[0] = 1;

bit = sr[0];
lfsrSequence[0] = bit;
// a true prbs sequence is of length a - 1
for (i=1; i<numPoints; i++)
{
	sum = 0;
	for (k=0; k<numTaps; k++)
	{
		sum = sum+sr[feedBackTaps[k]];
	}
	bit = (sum%2);
	ArrayShift (degree, 1, sr,sr);
	sr[0] = bit;
	lfsrSequence[i] = bit;
}

	delete [] sr;
}	
void bitValue(int inVal, int modulus, bool lsbFirst, int *outArray)
/*
 This function takes a decimal value and computes the equivalent binary value as serial array, the parameter lsb_first
 tells the function if the array is to be lsb..msb or msb..lsb
*/
{
	int *tempArray1;
	int i,currentVal;
	tempArray1 = new int[modulus];
	memset(tempArray1,0,modulus*sizeof(int));
	currentVal = inVal;
	for (i=0; i<modulus; i++)
	{
		if (currentVal >= (int)pow(2.0,(double)(modulus-1-i)))
		{
			tempArray1[i] = 1;
			currentVal = currentVal - (int)pow(2.0,(double)(modulus-1-i));
		}
		else
			tempArray1[i] = 0;
	}
	if (lsbFirst)
		ArrayReverse (modulus, tempArray1 ,outArray);
	else
		memcpy(outArray,tempArray1,modulus*sizeof(int));

	delete [] tempArray1;
	
}
void dataCoder(int inPoints, int *inArray, int *outArray, coderType codingFormat)
{
// This function encodes the input binary (1,0) array inArray using the coding format
// defined by coderType.

	int *tempArray1;
	int i,d2n,d2n1;
	int ilast,qlast,inow,qnow;

	tempArray1 = new int[inPoints];
	memcpy(tempArray1,inArray,inPoints*sizeof(int));

	switch (codingFormat)
	{
		case MLIB_CODING_BYPASS:  // No Coding
			memcpy(outArray,tempArray1,inPoints*sizeof(int));
			break;
		case MLIB_GREY: // Grey Coding 
			for (i=0; i<inPoints; i++)
			{
				outArray[i] = greyEncoder(tempArray1[i], 2);
			}
			break;
		case MLIB_DIFF: // Differential Coding
            outArray[0] = tempArray1[0];
			for (i=1; i<inPoints; i++)
			{
				outArray[i] = ((tempArray1[i] + outArray[i-1])%2);
			}
			break;
		case MLIB_GREY_DIFF: // Grey + Differential Coding
			for (i=0; i<inPoints; i++)
			{
				tempArray1[i] = greyEncoder(tempArray1[i], 2);
			}
            outArray[0] = tempArray1[0];
			for (i=1; i<inPoints; i++)
			{
				outArray[i] = ((tempArray1[i] + outArray[i-1])%2);
			}
			break;
		case MLIB_MLIB_GSM_DIFF: // MLIB_GSM Differential Coding (exNor)
            outArray[0] = 1 - tempArray1[0];
			for (i=1; i<inPoints; i++)
			{
				outArray[i] = 1 - ((tempArray1[i] + outArray[i-1])%2);
			}
			break;
		case MLIB_NADC: // MLIB_NADC
			for (i=0; i<inPoints; i=i+2)
			{
				d2n = tempArray1[i];
				d2n1 = tempArray1[i+1];
				if (d2n == 0)
				{
					if (d2n1 == 0)
					{
						outArray[i] = 0;
						outArray[i+1] = 0;
					}
					else
					{
						outArray[i] = 0;
						outArray[i+1] = 1;
					}
				}
				else
				{
					if (d2n1 == 0)
					{
						outArray[i] = 1;
						outArray[i+1] = 1;
					}
					else
					{
						outArray[i] = 1;
						outArray[i+1] = 0;
					}
				}

			}
			break;
		case MLIB_TFTS: // MLIB_TFTS
			for (i=0; i<inPoints; i=i+2)
			{
				d2n = tempArray1[i];
				d2n1 = tempArray1[i+1];
				if (d2n == 0)
				{
					if (d2n1 == 0)
					{
						outArray[i] = 1;
						outArray[i+1] = 0;
					}
					else
					{
						outArray[i] = 0;
						outArray[i+1] = 1;
					}
				}
				else
				{
					if (d2n1 == 0)
					{
						outArray[i] = 1;
						outArray[i+1] = 1;
					}
					else
					{
						outArray[i] = 0;
						outArray[i+1] = 0;
					}
				}

			}
			break;
		case MLIB_MSAT_DIFF: //MSAT Differential coding
			ilast = 0;
			qlast = 0;
			for (i=0; i<inPoints; i=i+2)
			{
				inow = (1-(tempArray1[i+1]+tempArray1[i])%2)*((tempArray1[i+1]+ilast)%2)+((tempArray1[i+1]+tempArray1[i])%2)*((tempArray1[i]+qlast)%2);
				qnow = (1-(tempArray1[i+1]+tempArray1[i])%2)*((tempArray1[i]+qlast)%2)+((tempArray1[i+1]+tempArray1[i])%2)*((tempArray1[i+1]+ilast)%2);
				qlast = qnow;
				ilast = inow;
				if (inow == 0)
				{
					if (qnow == 0)
					{
						outArray[i] = 1;
						outArray[i+1] = 0;
					}
					else
					{
						outArray[i] = 0;
						outArray[i+1] = 1;
					}
				}
				else
				{
					if (qnow == 0)
					{
						outArray[i] = 1;
						outArray[i+1] = 1;
					}
					else
					{
						outArray[i] = 0;
						outArray[i+1] = 0;
					}
				}

			}
			break;
		default:  // No coding if outside range
			memcpy(outArray,tempArray1,inPoints*sizeof(int));

	}	// end of switch
		
	delete [] tempArray1;
}
template <class T>
void symbolMapperTemplate(int inPoints, int *inArray, T *outArray1, T *outArray2, int osf, int bitsPerSymbol, coderType codingFormat,bool lsbFirst, modulationType modulationFormat)
{
/*

 This function takes the input data array (inArray) and creates a symbol mapMLIB_PIng to be played out.  The 
 parameter coding allows the input data array to be coded by one of seven supported formats (coding = MLIB_CODING_BYPASS) 
 bypasses this option. lsb_first tells the bit grouper how to interpret the serial data stream. The output array is
 of length (inPoints/bitsPerSymbol)*osf and the implied samplingrate = (dataRate/bitsPerSymbol)*osf

*/
	int i,j,count,remainingSymbols,z,index,alphabetLen,*alphabet;
	int numSymbols,ibits,qbits,mask;
	int *tempArray1,*idata,*qdata,*cdata,*shiftReg;
	int *iSymbolVals,*qSymbolVals;
	
	T phase,freq;
	T phaseInc,*isym,*qsym;

	modulationType modulation;

	tempArray1 = new int[inPoints];
	idata = new int[inPoints/2];
	qdata = new int[inPoints/2];
	cdata = new int[inPoints];
	isym = new T[inPoints];
	qsym = new T[inPoints];
	shiftReg = new int[bitsPerSymbol];
	
	memcpy(tempArray1,inArray,inPoints*sizeof(int));
	ArrayZero(osf*(inPoints/bitsPerSymbol),outArray1);
	ArrayZero(osf*(inPoints/bitsPerSymbol),outArray2);

// This code allows the reuse of the MLIB_MQAM algorithm for staggered MLIB_MQAM
	if ((modulationFormat == MLIB_MQAM) | (modulationFormat == MLIB_MOQAM))
	{
		modulation = MLIB_MQAM;
		if ((bitsPerSymbol%2) == 0)  // square constellation 802.11a compliant
			numSymbols = (int)(sqrt(pow(2.0,(double)(bitsPerSymbol))));  // number of symbols per channel
		else // for non square constellations, define 1st quadrant signal space and use 2lsbs to rotate
			numSymbols = (int)(pow(2.0,(double)(bitsPerSymbol))/4.0);

		iSymbolVals = new int[numSymbols];
		qSymbolVals = new int[numSymbols];

		if ((bitsPerSymbol%2)==0) // square constellation
			alphabetLen = (numSymbols/2);
		else
		{
			for (i=0; i<bitsPerSymbol*bitsPerSymbol; i++)
			{
				if ((i*i) > numSymbols)
				{
					alphabetLen = i;
					break;
				}
			}
		}

		alphabet = new int[alphabetLen];
		for (i=0; i<alphabetLen; i++)
		{
			alphabet[i] = 2*(i)+1;
		}
		if ((bitsPerSymbol%2) == 0)
		{
			for (i=0; i<numSymbols; i++)
			{
				// grey code symbols according to 802.11a mapMLIB_PIngs
				index = greyEncoder(i,bitsPerSymbol/2);
				iSymbolVals[index] = -alphabet[alphabetLen-1] + 2*(i);
				qSymbolVals[index] = iSymbolVals[index];
			}
		}
		else
		{
	// this loop determines what I/Q cartesian combinations are available in 2^bits_per_symbols constellation points
			count = 0;
			for (i=0; i<alphabetLen; i++)
			{
				remainingSymbols = alphabet[i];
				if (i == (alphabetLen-1))
					remainingSymbols = numSymbols - count;

				for (j=1; j<=remainingSymbols; j=j+2)
				{
					if (j == remainingSymbols)
					{
						iSymbolVals[count+j-1] = alphabet[i];
						qSymbolVals[count+j-1] = alphabet[i];
					}
					else
					{
						iSymbolVals[count+j-1] = alphabet[i];
						qSymbolVals[count+j-1] = alphabet[0]+2*((j-1)/2);
						iSymbolVals[count+j] = qSymbolVals[count+j-1];
						qSymbolVals[count+j] = iSymbolVals[count+j-1];
 
					}
				}
				count = count + remainingSymbols;
			}						
		}
	}
	else
		modulation = modulationFormat;
//typedef enum modulationType {MLIB_MOD_BYPASS,MLIB_OOK,MLIB_BPSK,MLIB_QPSK,MLIB_OQPSK,MLIB_PI_OVER4_DQPSK,MLIB_MPSK,MLIB_M2MPSK,MLIB_MQAM,MLIB_MOQAM,MLIB_M2FSK,MLIB_M4FSK } modulationType;

	switch (modulation)
	{
		case MLIB_MOD_BYPASS:
			break;
		case MLIB_OOK: // MLIB_OOK Idata is (1.0, 0.0) data
			dataCoder(inPoints, inArray, cdata, codingFormat);
			overSampledDataGen(inPoints, osf, cdata, outArray1);
			break;
		case MLIB_BPSK: // MLIB_BPSK Idata is (-1.0, 1.0) data
			dataCoder(inPoints, inArray, cdata, codingFormat);
			bipolarData(inPoints, cdata, cdata);
			overSampledDataGen(inPoints, osf, cdata, outArray1);
			break;
		case MLIB_QPSK: // MLIB_QPSK
			dataCoder(inPoints, inArray, cdata, codingFormat);
			quadratureDataGen(inPoints, cdata,idata, qdata);
			for (i=0; i<inPoints/bitsPerSymbol; i++)
			{
				if (idata[i] == 0)
				{
					if (qdata[i] == 0)
					{
						phase = MLIB_PI/4.0;
					}
					else
					{
						phase = 3.0*MLIB_PI/4.0;
					}
				}
				else
				{
					if (qdata[i] == 0)
					{
						phase = -3.0*MLIB_PI/4.0;
					}
					else
					{
						phase = -1.0*MLIB_PI/4.0;
					}
				}
				isym[i] = (T)cos(phase);
				qsym[i] = (T)sin(phase);
			}
			overSampledDataGen(inPoints/bitsPerSymbol, osf, isym, outArray1);
			overSampledDataGen(inPoints/bitsPerSymbol, osf, qsym, outArray2);
			break;
		case MLIB_OQPSK: // MLIB_OQPSK
			dataCoder(inPoints, inArray, cdata, codingFormat);
			quadratureDataGen(inPoints, cdata,idata, qdata);
			for (i=0; i<inPoints/bitsPerSymbol; i++)
			{
				if (idata[i] == 0)
				{
					if (qdata[i] == 0)
					{
						phase = MLIB_PI/4.0;
					}
					else
					{
						phase = 3.0*MLIB_PI/4.0;
					}
				}
				else
				{
					if (qdata[i] == 0)
					{
						phase = -3.0*MLIB_PI/4.0;
					}
					else
					{
						phase = -1.0*MLIB_PI/4.0;
					}
				}
				isym[i] = (T)cos(phase);
				qsym[i] = (T)sin(phase);
			}
			overSampledDataGen(inPoints/bitsPerSymbol, osf, isym, outArray1);
			overSampledDataGen(inPoints/bitsPerSymbol, osf, qsym, outArray2);
			ArrayShift (osf*inPoints/bitsPerSymbol,osf/2, outArray2 , outArray2);
			break;
		case MLIB_PI_OVER4_DQPSK: // MLIB_PI/4 DMLIB_QPSK 
			dataCoder(inPoints, inArray, cdata, codingFormat);
			quadratureDataGen(inPoints, cdata,idata, qdata);
			phase = 0.0;
			for (i=0; i<inPoints/bitsPerSymbol; i++)
			{
				if (idata[i] == 0)
				{
					if (qdata[i] == 0)
					{
						phase = phase + MLIB_PI/4.0;
					}
					else
					{
						phase = phase + 3.0*MLIB_PI/4.0;
					}
				}
				else
				{
					if (qdata[i] == 0)
					{
						phase = phase - 3.0*MLIB_PI/4.0;
					}
					else
					{
						phase = phase - 1.0*MLIB_PI/4.0;
					}
				}
				isym[i] = (T)cos(phase);
				qsym[i] = (T)sin(phase);
			}
			overSampledDataGen(inPoints/bitsPerSymbol, osf, isym, outArray1);
			overSampledDataGen(inPoints/bitsPerSymbol, osf, qsym, outArray2);
			break;
		case MLIB_ROTATED8PSK: // Rotation is 3MLIB_PI/8 at each symbol
			phaseInc = 2.0*MLIB_PI/(pow(2.0,bitsPerSymbol));
			dataCoder(inPoints, inArray, cdata, codingFormat);
			memcpy(tempArray1,cdata,inPoints*sizeof(int));
			phase = 0;
			for (i=0; i<inPoints; i++)
			{
				ArrayGetVals (inPoints, 0, bitsPerSymbol-1, 1, tempArray1 ,shiftReg);
				z = decimalValue(bitsPerSymbol, lsbFirst, shiftReg);
	        // This is a grey coded constellation so that each adjacent phase mapMLIB_PIng differs by only one bit position
				if (z == 7)
				{
				    phase = phase + 0.0*phaseInc;
				}
				else
				{
					if (z == 6)
					{
						phase = phase + 7*phaseInc;
				
					}
					else
					{
						if (z == 5) 
						{
							phase = phase + 5*phaseInc;
						}
						else 
						{
							if (z == 4) 
							{
								phase = phase + 6*phaseInc;
							}
							else 
							{
								if (z == 3)
								{
									phase = phase + 1*phaseInc;
								}
								else
								{
									if (z == 2) 
									{
										phase = phase + 2*phaseInc;
									}
									else
									{
										if (z == 1)
										{
											phase = phase + 4*phaseInc;
										}
										else //z == 0 
										{
											phase = phase + 3*phaseInc;
										}
									}
								}
							}
						}
					}
				}
				phase = phase +3*MLIB_PI/8.0; // absolute phase is mapped but each phase symbol is rotated by 3MLIB_PI/8 
				isym[i] = (T)cos(phase);
				qsym[i] = (T)sin(phase);
				ArrayShift (inPoints,bitsPerSymbol, tempArray1 , tempArray1);
			}
			overSampledDataGen(inPoints, osf, isym, outArray1);
			overSampledDataGen(inPoints, osf, qsym, outArray2);
			break;
		case MLIB_MPSK: // MLIB_MPSK
			phaseInc = 2.0*MLIB_PI/(pow(2.0,bitsPerSymbol));
			dataCoder(inPoints, inArray, cdata, codingFormat);
			memcpy(tempArray1,cdata,inPoints*sizeof(int));
			for (i=0; i<inPoints/bitsPerSymbol; i++)
			{
				ArrayGetVals (inPoints, 0, bitsPerSymbol-1, 1, tempArray1 ,shiftReg);
				z = decimalValue(bitsPerSymbol, lsbFirst, shiftReg);
				phase = phaseInc*(T)(z);
				isym[i] = (T)cos(phase);
				qsym[i] = (T)sin(phase);
				ArrayShift (inPoints,bitsPerSymbol, tempArray1 , tempArray1);
			}
			overSampledDataGen(inPoints/bitsPerSymbol, osf, isym, outArray1);
			overSampledDataGen(inPoints/bitsPerSymbol, osf, qsym, outArray2);
			break;
		case MLIB_M2MPSK: //M-2MLIB_MPSK 4-8PSK is MLIB_PI/4 DMLIB_QPSK 
			phaseInc = MLIB_PI/(pow(2.0,bitsPerSymbol));
			dataCoder(inPoints, inArray, cdata, codingFormat);
			memcpy(tempArray1,cdata,inPoints*sizeof(int));
			phase = 0;
			for (i=0; i<inPoints/bitsPerSymbol; i++)
			{
				ArrayGetVals (inPoints, 0, bitsPerSymbol-1, 1, tempArray1 ,shiftReg);
				z = decimalValue(bitsPerSymbol, lsbFirst, shiftReg);
				phase = phase  + phaseInc*(T)(2*z+1); // need odd multiples of phaseInc
				isym[i] = (T)cos(phase);
				qsym[i] = (T)sin(phase);
				ArrayShift (inPoints,bitsPerSymbol, tempArray1 , tempArray1);
			}
			overSampledDataGen(inPoints/bitsPerSymbol, osf, isym, outArray1);
			overSampledDataGen(inPoints/bitsPerSymbol, osf, qsym, outArray2);
			break;
		case MLIB_MQAM: //MLIB_MQAM
			dataCoder(inPoints, inArray, cdata, codingFormat);
			memcpy(tempArray1,cdata,inPoints*sizeof(int));
			if ((bitsPerSymbol%2)==0) // Square Constellation and 802.11a compliant
			{
				for (i=0; i<(inPoints/bitsPerSymbol); i++)
				{
					ArrayGetVals (inPoints, 0, bitsPerSymbol-1, 1, tempArray1 ,shiftReg);
					z = decimalValue(bitsPerSymbol, !lsbFirst, shiftReg);
					mask = (int)pow(2.0,(double)(bitsPerSymbol/2));
					qbits = z%mask;
					ibits = (z - qbits)/mask;
					isym[i] = iSymbolVals[ibits];
					qsym[i] = qSymbolVals[qbits];
					ArrayShift (inPoints,-bitsPerSymbol, tempArray1 , tempArray1);
				}
			}
			else
			{
				for (i=0; i<inPoints/bitsPerSymbol; i++)
				{
					ArrayGetVals (inPoints, 0, bitsPerSymbol-1, 1, tempArray1 ,shiftReg);
					z = decimalValue(bitsPerSymbol, !lsbFirst, shiftReg);
					mask = 4;
					qbits = z%mask;   // qbits here mean quadrant
					ibits = (z - qbits)/mask; // defines position in q0 to be rotated
					switch (qbits)
					{
						case 0: // no rotation
							isym[i] = iSymbolVals[ibits];
							qsym[i] = qSymbolVals[ibits];
							break;
						case 1: // rotate 90 deg
							isym[i] = -1.0*qSymbolVals[ibits];
							qsym[i] = iSymbolVals[ibits];
							break;
						case 2: // rotate 180 deg
							isym[i] = -1.0*iSymbolVals[ibits];
							qsym[i] = -1.0*qSymbolVals[ibits];
							break;
						case 3: // rotate 270 deg
							isym[i] = qSymbolVals[ibits];
							qsym[i] = -1.0*iSymbolVals[ibits];
							break;
					}
					ArrayShift (inPoints,-bitsPerSymbol, tempArray1 , tempArray1);
				}
			}
			overSampledDataGen(inPoints/bitsPerSymbol, osf, isym, outArray1);
			overSampledDataGen(inPoints/bitsPerSymbol, osf, qsym, outArray2);
			break;
		case MLIB_MOQAM:
			dataCoder(inPoints, inArray, cdata, codingFormat);
			memcpy(tempArray1,cdata,inPoints*sizeof(int));
			if ((bitsPerSymbol%2)==0) // Square Constellation and 802.11a compliant
			{
				for (i=0; i<(inPoints/bitsPerSymbol); i++)
				{
					ArrayGetVals (inPoints, 0, bitsPerSymbol-1, 1, tempArray1 ,shiftReg);
					z = decimalValue(bitsPerSymbol, !lsbFirst, shiftReg);
					mask = (int)pow(2.0,(double)(bitsPerSymbol/2));
					qbits = z%mask;
					ibits = (z - qbits)/mask;
					isym[i] = iSymbolVals[ibits];
					qsym[i] = qSymbolVals[qbits];
					ArrayShift (inPoints,-bitsPerSymbol, tempArray1 , tempArray1);
				}
			}
			else
			{
				for (i=0; i<inPoints/bitsPerSymbol; i++)
				{
					ArrayGetVals (inPoints, 0, bitsPerSymbol-1, 1, tempArray1 ,shiftReg);
					z = decimalValue(bitsPerSymbol, !lsbFirst, shiftReg);
					mask = 4;
					qbits = z%mask;   // qbits here mean quadrant
					ibits = (z - qbits)/mask; // defines position in q0 to be rotated
					switch (qbits)
					{
						case 0: // no rotation
							isym[i] = iSymbolVals[ibits];
							qsym[i] = qSymbolVals[ibits];
							break;
						case 1: // rotate 90 deg
							isym[i] = -1.0*qSymbolVals[ibits];
							qsym[i] = iSymbolVals[ibits];
							break;
						case 2: // rotate 180 deg
							isym[i] = -1.0*iSymbolVals[ibits];
							qsym[i] = -1.0*qSymbolVals[ibits];
							break;
						case 3: // rotate 270 deg
							isym[i] = qSymbolVals[ibits];
							qsym[i] = -1.0*iSymbolVals[ibits];
							break;
					}
					ArrayShift (inPoints,-bitsPerSymbol, tempArray1 , tempArray1);
				}
			}
			overSampledDataGen(inPoints/bitsPerSymbol, osf, isym, outArray1);
			overSampledDataGen(inPoints/bitsPerSymbol, osf, qsym, outArray2);
			ArrayShift (inPoints*osf/bitsPerSymbol,osf/2, outArray2 , outArray2);
			break;
		case MLIB_M2FSK: //2FSK
// The FSK mapMLIB_PIngs place the instaneous frequency values into outArray1
// These values can be convolved with the appropriate pulse shaMLIB_PIng filter
// multiplied by (MLIB_PI*modulationIndex) and integrated to create the instaneous 
// phase values for modulation.
			dataCoder(inPoints, inArray, cdata, codingFormat);
			bipolarData(inPoints, cdata, cdata);
			overSampledDataGen(inPoints, osf, cdata, outArray1); 
			break;
		case MLIB_M4FSK: //4FSK
			dataCoder(inPoints, inArray, cdata, codingFormat);
			quadratureDataGen(inPoints, cdata,idata, qdata);
			for (i=0; i<inPoints/bitsPerSymbol; i++)
			{
				if (idata[i] == 0)
				{
					if (qdata[i] == 0)
					{
						freq = -3.0;
					}
					else
					{
						freq = -1.0;
					}
				}
				else
				{
					if (qdata[i] == 0)
					{
						freq = 1.0;
					}
					else
					{
						freq = 3.0;
					}
				}
				isym[i] = (freq);
			}
			overSampledDataGen(inPoints/bitsPerSymbol, osf, isym, outArray1);
			break;

	}	// end of switch
		
	delete [] tempArray1;
	delete [] idata;
	delete [] qdata;
	delete [] cdata;
	delete [] isym;
	delete [] qsym;
	delete [] shiftReg;
}
// define header functions using templates here

void prbsGen(int degree,bool complete,int *prbsSequence)
{
	prbsGenTemplate(degree, complete, prbsSequence);
}
void prbsGen(int degree,bool complete,double *prbsSequence)
{
	prbsGenTemplate(degree, complete, prbsSequence);
}
void prbsGen(int degree,bool complete,float *prbsSequence)
{
	prbsGenTemplate(degree, complete, prbsSequence);
}
void bipolarData(int inPoints, int* inArray, int *outArray)
{
	bipolarDataTemplate(inPoints,inArray,outArray);
}
void bipolarData(int inPoints, int* inArray, double *outArray)
{
	bipolarDataTemplate(inPoints,inArray,outArray);
}
void bipolarData(int inPoints, int* inArray, float *outArray)
{
	bipolarDataTemplate(inPoints,inArray,outArray);
}
void bipolarData(int inPoints, float* inArray, float *outArray)
{
	bipolarDataTemplate(inPoints,inArray,outArray);
}
void bipolarData(int inPoints, double* inArray, double *outArray)
{
	bipolarDataTemplate(inPoints,inArray,outArray);
}

void clockGen(int numPoints,int *outArray)
{
	clockGenTemplate(numPoints,outArray);
}
void clockGen(int numPoints,double *outArray)
{
	clockGenTemplate(numPoints,outArray);
}
void clockGen(int numPoints,float *outArray)
{
	clockGenTemplate(numPoints,outArray);
}

void overSampledDataGen(int inPoints, int osf, int *inArray,int *outArray)
{
	overSampledDataGenTemplate(inPoints,osf,inArray,outArray);
}
void overSampledDataGen(int inPoints, int osf, int *inArray,float *outArray)
{
	overSampledDataGenTemplate(inPoints,osf,inArray,outArray);
}
void overSampledDataGen(int inPoints, int osf, int *inArray,double *outArray)
{
	overSampledDataGenTemplate(inPoints,osf,inArray,outArray);
}
void overSampledDataGen(int inPoints, int osf, float *inArray,float *outArray)
{
	overSampledDataGenTemplate(inPoints,osf,inArray,outArray);
}
void overSampledDataGen(int inPoints, int osf, float *inArray,double *outArray)
{
	overSampledDataGenTemplate(inPoints,osf,inArray,outArray);
}
void overSampledDataGen(int inPoints, int osf, double *inArray,double *outArray)
{
	overSampledDataGenTemplate(inPoints,osf,inArray,outArray);
}

void quadratureDataGen(int inPoints, int *inArray,int *outArrayI, int *outArrayQ)
{
	quadratureDataGenTemplate(inPoints,inArray,outArrayI,outArrayQ);
}
void quadratureDataGen(int inPoints, int *inArray,float *outArrayI, float *outArrayQ)
{
	quadratureDataGenTemplate(inPoints,inArray,outArrayI,outArrayQ);
}
void quadratureDataGen(int inPoints, int *inArray,double *outArrayI, double *outArrayQ)
{
	quadratureDataGenTemplate(inPoints,inArray,outArrayI,outArrayQ);
}
void quadratureDataGen(int inPoints, float *inArray,float *outArrayI, float *outArrayQ)
{
	quadratureDataGenTemplate(inPoints,inArray,outArrayI,outArrayQ);
}
void quadratureDataGen(int inPoints, float *inArray,double *outArrayI, double *outArrayQ)
{
	quadratureDataGenTemplate(inPoints,inArray,outArrayI,outArrayQ);
}
void quadratureDataGen(int inPoints, double *inArray,double *outArrayI, double *outArrayQ)
{
	quadratureDataGenTemplate(inPoints,inArray,outArrayI,outArrayQ);
}

void differentialEncoder(int inPoints, int modulus,  int *inArray, int *outArray)
{
	differentialEncoderTemplate(inPoints, modulus,  inArray, outArray);
}


void symbolMapper(int inPoints, int *dataArray, double *outArray1, double *outArray2, int osf, int bitsPerSymbol, enum coderType codingFormat,bool lsbFirst,enum modulationType modulationFormat)
{
	symbolMapperTemplate(inPoints, dataArray, outArray1, outArray2, osf, bitsPerSymbol, codingFormat,lsbFirst,modulationFormat);
}
void symbolMapper(int inPoints, int *dataArray, float *outArray1, float *outArray2, int osf, int bitsPerSymbol, enum coderType codingFormat,bool lsbFirst,enum modulationType modulationFormat)
{
	symbolMapperTemplate(inPoints, dataArray, outArray1, outArray2, osf, bitsPerSymbol, codingFormat,lsbFirst,modulationFormat);
}

void symbolMapper(int inPoints, int *dataArray, double *outArray1, int osf, int bitsPerSymbol, enum coderType codingFormat,bool lsbFirst,enum modulationType modulationFormat)
{
	double *dummy;
	dummy = new double[inPoints];

	symbolMapperTemplate(inPoints, dataArray, outArray1, dummy, osf, bitsPerSymbol, codingFormat,lsbFirst,modulationFormat);
	delete [] dummy;
}
void symbolMapper(int inPoints, int *dataArray, float *outArray1, int osf, int bitsPerSymbol, enum coderType codingFormat,bool lsbFirst,enum modulationType modulationFormat)
{
	float *dummy;
	dummy = new float[inPoints];

	symbolMapperTemplate(inPoints, dataArray, outArray1, dummy, osf, bitsPerSymbol, codingFormat,lsbFirst,modulationFormat);
	delete [] dummy;
}
