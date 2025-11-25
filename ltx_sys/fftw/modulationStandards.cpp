/*
 * Copyright (c) 2000 StepTech Inc.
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

// Generic Modulation Parametes
int prbsLength,bitsPerSymbol,dataArraySize,numSymbols;
double filterParameter,modulationIndex;
bool lsbFirst = true;
filterType filter;
coderType coder;
modulationType modulation;
ModDemodType modDemodType;

//IS95 Parameters
int PilotSequenceLength = 15;
int longCodeSequenceLength = 42;
int osfPilotLength;  // MLIB_IS95 pilot sequences need to be oversampled by 2 to allow
					// half sample delay at the 1.2288Mcs chip rate

// OFDM parameters
int minNumberOfdmDataSymbols = 16;
int numberOfdmDataSymbols;
int ofdmArraySize;
int codedBitsPerSubCarrier,codedBitsPerOfdmSymbol,dataBitsPerOfdmSymbol;
int payloadBits,messageLength,messageLengthOctets,padBits;
double Kmod; // Average Power Normalization Factor for each modulation type
codingRate codingRateVal;  // convolution encoder parameter from 80211a spec

int fftLength80211a = 64;
int preambleLength80211a = 5*fftLength80211a;
int signalFieldLength80211a = 5*fftLength80211a/4; //one OFDM symbol
bool testWaveform80211a = false;


void defineModulationSourceParameters(modulationStandard modulationStandard, double minArbSampleRate, double maxArbSampleRate, int maxPoints)
{
/*
	This function will define the global parameters in mathConstants.h so that
	the calling procedure can dimension Array sizes etc.
    The parameters min and max ArbSampleRate and maxPoints allow the 
	procedure to calculate the required over sampling necessary to play out the data within the arb's
	clocking range and memory space.  
	Since it is generally desirable to have high sample rates on the source side, the oversampling
	factor chosen will maximize the array size. If the arb has a particular reconstruction filter the
	user wishes to apply, choose minArbSampleRate above this filters BW to insure an appropriate sample rate.
*/

	int symbolRateApprox[2];
	int memoryRatio,samplingRatio;
	double unitSampleRate;

	switch (modulationStandard)
	{
		case MLIB_CT2:
			MLIB_SOURCE_DATA_RATE = 72e3;
			bitsPerSymbol = 1;
			prbsLength = 9;
			MLIB_SOURCE_SYMBOL_RATE = (MLIB_SOURCE_DATA_RATE/(double)(bitsPerSymbol));
			dataArraySize = (int)pow(2.0,prbsLength);
			ratApprox(MLIB_SOURCE_SYMBOL_RATE,symbolRateApprox);
			MLIB_UNIT_SYMBOL_ARRAY_SIZE = symbolRateApprox[1]*((int)pow(2.0,prbsLength));
			unitSampleRate = (double)(symbolRateApprox[0]);
			memoryRatio = (int)((double)maxPoints/(double)MLIB_UNIT_SYMBOL_ARRAY_SIZE);
			samplingRatio = (int)(maxArbSampleRate/unitSampleRate);

			filter = MLIB_GAUSSIAN;
			numSymbols = 8;   // number of Symbols +/- that the filter will have memory
			modulation = MLIB_M2FSK;
			modulationIndex = 0.35;
			coder = MLIB_CODING_BYPASS;
			modDemodType = FSKTYPE;
			filterParameter = 0.3; // For MLIB_GAUSSIAN systems filterParameter is the BT product
			break;
		case MLIB_DECT: 
			MLIB_SOURCE_DATA_RATE = 1.152e6;
			bitsPerSymbol = 1;
			prbsLength = 9;
			MLIB_SOURCE_SYMBOL_RATE = (MLIB_SOURCE_DATA_RATE/(double)(bitsPerSymbol));
			dataArraySize = (int)pow(2.0,prbsLength);

			ratApprox(MLIB_SOURCE_SYMBOL_RATE,symbolRateApprox);
			MLIB_UNIT_SYMBOL_ARRAY_SIZE = symbolRateApprox[1]*((int)pow(2.0,prbsLength));
			unitSampleRate = (double)(symbolRateApprox[0]);
			memoryRatio = (int)((double)maxPoints/(double)MLIB_UNIT_SYMBOL_ARRAY_SIZE);
			samplingRatio = (int)(maxArbSampleRate/unitSampleRate);

			filter = MLIB_GAUSSIAN;
			numSymbols = 8;
			modulation = MLIB_M2FSK;
			modulationIndex = 0.5;
			coder = MLIB_CODING_BYPASS;
			modDemodType = FSKTYPE;
			filterParameter = 0.5; // For MLIB_GAUSSIAN systems filterParameter is the BT product
			break;
		case MLIB_PACS:
			MLIB_SOURCE_DATA_RATE = 384e3;
			bitsPerSymbol = 2;
			prbsLength = 9;
			dataArraySize = (int)pow(2.0,prbsLength);
			MLIB_SOURCE_SYMBOL_RATE = (MLIB_SOURCE_DATA_RATE/(double)(bitsPerSymbol));
			ratApprox(MLIB_SOURCE_SYMBOL_RATE,symbolRateApprox);
			MLIB_UNIT_SYMBOL_ARRAY_SIZE = symbolRateApprox[1]*((int)pow(2.0,prbsLength));
			unitSampleRate = (double)(symbolRateApprox[0]);
			memoryRatio = (int)((double)maxPoints/(double)MLIB_UNIT_SYMBOL_ARRAY_SIZE);
			samplingRatio = (int)(maxArbSampleRate/unitSampleRate);
			filter = MLIB_RAISED_COSINE;
			modulation = MLIB_PI_OVER4_DQPSK;
			coder = MLIB_CODING_BYPASS;
			modDemodType = IQTYPE;
			filterParameter = 0.5; // For MLIB_RAISED_COSINE systems filterParameter = alpha 
			break;
		case MLIB_PHS:
			MLIB_SOURCE_DATA_RATE = 384e3;
			bitsPerSymbol = 2;
			prbsLength = 9;
			dataArraySize = (int)pow(2.0,prbsLength);
			MLIB_SOURCE_SYMBOL_RATE = (MLIB_SOURCE_DATA_RATE/(double)(bitsPerSymbol));
			ratApprox(MLIB_SOURCE_SYMBOL_RATE,symbolRateApprox);
			MLIB_UNIT_SYMBOL_ARRAY_SIZE = symbolRateApprox[1]*((int)pow(2.0,prbsLength));
			unitSampleRate = (double)(symbolRateApprox[0]);
			memoryRatio = (int)((double)maxPoints/(double)MLIB_UNIT_SYMBOL_ARRAY_SIZE);
			samplingRatio = (int)(maxArbSampleRate/unitSampleRate);

			filter = MLIB_RAISED_COSINE;
			modulation = MLIB_PI_OVER4_DQPSK;
			coder = MLIB_CODING_BYPASS;
			modDemodType = IQTYPE;
			filterParameter = 0.5; // For MLIB_RAISED_COSINE systems filterParameter = alpha 
			break;
		case MLIB_GSM: 
			MLIB_SOURCE_DATA_RATE = 13e6/48.0;
			bitsPerSymbol = 1;
			prbsLength = 9;
			dataArraySize = (int)pow(2.0,prbsLength);
			MLIB_SOURCE_SYMBOL_RATE = (MLIB_SOURCE_DATA_RATE/(double)(bitsPerSymbol));
			ratApprox(MLIB_SOURCE_SYMBOL_RATE,symbolRateApprox);
			MLIB_UNIT_SYMBOL_ARRAY_SIZE = symbolRateApprox[1]*((int)pow(2.0,prbsLength));
			unitSampleRate = (double)(symbolRateApprox[0]);
			memoryRatio = (int)((double)maxPoints/(double)MLIB_UNIT_SYMBOL_ARRAY_SIZE);
			samplingRatio = (int)(maxArbSampleRate/unitSampleRate);
			filter = MLIB_GAUSSIAN;
			numSymbols = 8;
			modulation = MLIB_M2FSK;
			modulationIndex = 0.5;
			coder = MLIB_CODING_BYPASS;
			modDemodType = FSKTYPE;
			filterParameter = 0.3; // For MLIB_GAUSSIAN systems filterParameter is the BT product
			break;
		case MLIB_EDGE: 
			MLIB_SOURCE_DATA_RATE = 3.0*13e6/48.0;
			bitsPerSymbol = 3;
			prbsLength = 9;
			dataArraySize = (int)pow(2.0,prbsLength);
			MLIB_SOURCE_SYMBOL_RATE = (MLIB_SOURCE_DATA_RATE/(double)(bitsPerSymbol));
			ratApprox(MLIB_SOURCE_SYMBOL_RATE,symbolRateApprox);
			MLIB_UNIT_SYMBOL_ARRAY_SIZE = symbolRateApprox[1]*((int)pow(2.0,prbsLength));
			unitSampleRate = (double)(symbolRateApprox[0]);
			memoryRatio = (int)((double)maxPoints/(double)MLIB_UNIT_SYMBOL_ARRAY_SIZE);
			samplingRatio = (int)(maxArbSampleRate/unitSampleRate);

			filter = MLIB_GAUSSIAN;
			numSymbols = 8;
			modulation = MLIB_ROTATED8PSK;  //rotation is 3MLIB_PI/8
			coder = MLIB_CODING_BYPASS;
			modDemodType = IQTYPE;
			filterParameter = 0.3; // For MLIB_GAUSSIAN systems filterParameter is the BT product

			break;
		case MLIB_USDC: 
			MLIB_SOURCE_DATA_RATE = 48.6e3;
			bitsPerSymbol = 2;
			prbsLength = 9;
			dataArraySize = (int)pow(2.0,prbsLength);
			MLIB_SOURCE_SYMBOL_RATE = (MLIB_SOURCE_DATA_RATE/(double)(bitsPerSymbol));
			ratApprox(MLIB_SOURCE_SYMBOL_RATE,symbolRateApprox);
			MLIB_UNIT_SYMBOL_ARRAY_SIZE = symbolRateApprox[1]*((int)pow(2.0,prbsLength));
			unitSampleRate = (double)(symbolRateApprox[0]);
			memoryRatio = (int)((double)maxPoints/(double)MLIB_UNIT_SYMBOL_ARRAY_SIZE);
			samplingRatio = (int)(maxArbSampleRate/unitSampleRate);

			filter = MLIB_RAISED_COSINE;
			modulation = MLIB_PI_OVER4_DQPSK;
			coder = MLIB_CODING_BYPASS;
			modDemodType = IQTYPE;
			filterParameter = 0.35; // For MLIB_RAISED_COSINE systems filterParameter = alpha 
			break;
		case MLIB_PDC: 
			MLIB_SOURCE_DATA_RATE = 42e3;
			bitsPerSymbol = 2;
			prbsLength = 9;
			dataArraySize = (int)pow(2.0,prbsLength);
			MLIB_SOURCE_SYMBOL_RATE = (MLIB_SOURCE_DATA_RATE/(double)(bitsPerSymbol));
			ratApprox(MLIB_SOURCE_SYMBOL_RATE,symbolRateApprox);
			MLIB_UNIT_SYMBOL_ARRAY_SIZE = symbolRateApprox[1]*((int)pow(2.0,prbsLength));
			unitSampleRate = (double)(symbolRateApprox[0]);
			memoryRatio = (int)((double)maxPoints/(double)MLIB_UNIT_SYMBOL_ARRAY_SIZE);
			samplingRatio = (int)(maxArbSampleRate/unitSampleRate);

			filter = MLIB_RAISED_COSINE;
			modulation = MLIB_PI_OVER4_DQPSK;
			coder = MLIB_CODING_BYPASS;
			modDemodType = IQTYPE;
			filterParameter = 0.5; // For MLIB_RAISED_COSINE systems filterParameter = alpha 

			break;
		case MLIB_PACSUB:
			MLIB_SOURCE_DATA_RATE = 384e3;
			bitsPerSymbol = 2;
			prbsLength = 9;
			dataArraySize = (int)pow(2.0,prbsLength);
			MLIB_SOURCE_SYMBOL_RATE = (MLIB_SOURCE_DATA_RATE/(double)(bitsPerSymbol));
			ratApprox(MLIB_SOURCE_SYMBOL_RATE,symbolRateApprox);
			MLIB_UNIT_SYMBOL_ARRAY_SIZE = symbolRateApprox[1]*((int)pow(2.0,prbsLength));
			unitSampleRate = (double)(symbolRateApprox[0]);
			memoryRatio = (int)((double)maxPoints/(double)MLIB_UNIT_SYMBOL_ARRAY_SIZE);
			samplingRatio = (int)(maxArbSampleRate/unitSampleRate);

			filter = MLIB_RAISED_COSINE;
			modulation = MLIB_PI_OVER4_DQPSK;
			coder = MLIB_CODING_BYPASS;
			modDemodType = IQTYPE;
			filterParameter = 0.5; // For MLIB_RAISED_COSINE systems filterParameter = alpha 
			break;
		case MLIB_DCS1800:
			MLIB_SOURCE_DATA_RATE = 13e6/48.0;
			bitsPerSymbol = 1;
			prbsLength = 9;
			dataArraySize = (int)pow(2.0,prbsLength);
			MLIB_SOURCE_SYMBOL_RATE = (MLIB_SOURCE_DATA_RATE/(double)(bitsPerSymbol));
			ratApprox(MLIB_SOURCE_SYMBOL_RATE,symbolRateApprox);
			MLIB_UNIT_SYMBOL_ARRAY_SIZE = symbolRateApprox[1]*((int)pow(2.0,prbsLength));
			unitSampleRate = (double)(symbolRateApprox[0]);
			memoryRatio = (int)((double)maxPoints/(double)MLIB_UNIT_SYMBOL_ARRAY_SIZE);
			samplingRatio = (int)(maxArbSampleRate/unitSampleRate);

			filter = MLIB_GAUSSIAN;
			numSymbols = 8;
			modulation = MLIB_M2FSK;
			modulationIndex = 0.5;
			coder = MLIB_CODING_BYPASS;
			modDemodType = FSKTYPE;
			filterParameter = 0.5; // For MLIB_GAUSSIAN systems filterParameter is the BT product
			break;
		case MLIB_IS95:
			// The the source data rate and prbs length are in effect doubled because
			// in the MLIB_IS95 architecture the spread pilot I/Q sequences run at the data 
			// rate of 1.2288Mc/s. In a normal I/Q symbol mapMLIB_PIng, these streams run at
			// half the data rate.  
			MLIB_SOURCE_DATA_RATE = 1.2288e6;
			bitsPerSymbol = 1;
			prbsLength = 15;
			osfPilotLength = prbsLength+1; // allow time resolution for half sample delay
			dataArraySize = (int)pow(2.0,osfPilotLength);
			MLIB_SOURCE_SYMBOL_RATE = 2*(MLIB_SOURCE_DATA_RATE/(double)(bitsPerSymbol));
			ratApprox(MLIB_SOURCE_SYMBOL_RATE,symbolRateApprox);
			MLIB_UNIT_SYMBOL_ARRAY_SIZE = symbolRateApprox[1]*((int)pow(2.0,osfPilotLength));
			unitSampleRate = (double)(symbolRateApprox[0]);
			memoryRatio = (int)((double)maxPoints/(double)MLIB_UNIT_SYMBOL_ARRAY_SIZE);
			samplingRatio = (int)(maxArbSampleRate/unitSampleRate);

			filter = MLIB_IS95_FILTER;
			numSymbols = 64;
			modulation = MLIB_OQPSK;
			coder = MLIB_CODING_BYPASS;
			modDemodType = IQTYPE;
			filterParameter = 0.5; // For MLIB_RAISED_COSINE systems filterParameter = alpha 
			break;
		case MLIB_IS95_PA:
			// The the source data rate and prbs length are in effect doubled because
			// in the MLIB_IS95 architecture the spread pilot I/Q sequences run at the data 
			// rate of 1.2288Mc/s. In a normal I/Q symbol mapMLIB_PIng, these streams run at
			// half the data rate.  
			MLIB_SOURCE_DATA_RATE = 1.2288e6;
			bitsPerSymbol = 1;
			prbsLength = 15;
			osfPilotLength = prbsLength+1; // allow time resolution for half sample delay
			dataArraySize = (int)pow(2.0,osfPilotLength);
			MLIB_SOURCE_SYMBOL_RATE = 2.0*(MLIB_SOURCE_DATA_RATE/(double)(bitsPerSymbol));
			ratApprox(MLIB_SOURCE_SYMBOL_RATE,symbolRateApprox);
			MLIB_UNIT_SYMBOL_ARRAY_SIZE = symbolRateApprox[1]*((int)pow(2.0,osfPilotLength));
			unitSampleRate = (double)(symbolRateApprox[0]);
			memoryRatio = (int)((double)maxPoints/(double)MLIB_UNIT_SYMBOL_ARRAY_SIZE);
			samplingRatio = (int)(maxArbSampleRate/unitSampleRate);
			filter = MLIB_IS95_FILTER_PA;
			numSymbols = 64;
			modulation = MLIB_OQPSK;
			coder = MLIB_CODING_BYPASS;
			modDemodType = IQTYPE;
			filterParameter = 0.5; // For MLIB_RAISED_COSINE systems filterParameter = alpha 
			break;

	}	// end of switch
// Make sure sampling Ratio and Memory Ratio give even oversampling Factors
			if ((memoryRatio%2)==1)
				memoryRatio = memoryRatio-1;
			if ((samplingRatio%2)==1)
				samplingRatio = samplingRatio-1;

			if (memoryRatio>samplingRatio) // We can maximize sampling rate
			{
				MLIB_SOURCE_SAMPLE_FREQ = (double)samplingRatio*unitSampleRate;
				MLIB_SOURCE_OSF = (int)(MLIB_SOURCE_SAMPLE_FREQ/MLIB_SOURCE_SYMBOL_RATE);
				MLIB_SOURCE_ARRAY_SIZE = samplingRatio*MLIB_UNIT_SYMBOL_ARRAY_SIZE;
			}
			else
			{
				MLIB_SOURCE_SAMPLE_FREQ = (double)memoryRatio*unitSampleRate;
				MLIB_SOURCE_OSF = (int)(MLIB_SOURCE_SAMPLE_FREQ/MLIB_SOURCE_SYMBOL_RATE);
				MLIB_SOURCE_ARRAY_SIZE = memoryRatio*MLIB_UNIT_SYMBOL_ARRAY_SIZE;
			}

}

void defineOfdmModulationSourceParameters(ofdmModulationStandard ofdmModulationStandard, double minArbSampleRate, double maxArbSampleRate, int maxPoints)
{
/*
	This function will define the global parameters in mathConstants.h so that
	the calling procedure can dimension Array sizes etc.
    The parameters min and max ArbSampleRate and maxPoints allow the
	procedure to calculate the required over sampling necessary to play out the data within the arb's
	clocking range and memory space.
	Since it is generally desirable to have high sample rates on the source side, the oversampling
	factor chosen will maximize the array size. If the arb has a particular reconstruction filter the
	user wishes to apply, choose minArbSampleRate above this filters BW to insure an appropriate sample rate.
*/

	int symbolRateApprox[2];
	int memoryRatio,samplingRatio;
	double unitSampleRate;
	switch (ofdmModulationStandard)
	{
		case MLIB_WLAN80211A_TEST: // example from 80211a spec
			MLIB_SOURCE_SYMBOL_RATE = 20e6;

			testWaveform80211a = true;
			modDemodType = OFDMTYPE;
			modulation = MLIB_MQAM;

			codingRateVal = MLIB_THREEQUARTERS;
			codedBitsPerSubCarrier = 4;
			codedBitsPerOfdmSymbol = 192;
			dataBitsPerOfdmSymbol = 144;  // there are only 6 ofdm data symbols in test waveform
			messageLength = 800;
			messageLengthOctets = 100;
			numberOfdmDataSymbols = (int)((double)(22+messageLength)/(double)dataBitsPerOfdmSymbol+1.0);
			payloadBits = numberOfdmDataSymbols*dataBitsPerOfdmSymbol;
			dataArraySize = 2*payloadBits;  // max length of encode data sequence
			padBits = payloadBits - messageLength - 22;
			ofdmArraySize = (preambleLength80211a+signalFieldLength80211a+numberOfdmDataSymbols*5*fftLength80211a/4);

			ratApprox(MLIB_SOURCE_SYMBOL_RATE,symbolRateApprox);
			MLIB_UNIT_SYMBOL_ARRAY_SIZE = symbolRateApprox[1]*(ofdmArraySize);
			unitSampleRate = (double)(symbolRateApprox[0]);
			memoryRatio = (int)((double)maxPoints/(double)MLIB_UNIT_SYMBOL_ARRAY_SIZE);
			samplingRatio = (int)(maxArbSampleRate/unitSampleRate);
			Kmod = 1.0/sqrt(10.0);
			break;
		case MLIB_WLAN80211A_6MBps:
			MLIB_SOURCE_SYMBOL_RATE = 20e6;

			modDemodType = OFDMTYPE;
			modulation = MLIB_BPSK;

			codingRateVal = MLIB_ONEHALF;
			codedBitsPerSubCarrier = 1;
			codedBitsPerOfdmSymbol = 48;
			dataBitsPerOfdmSymbol = 24;
			messageLength = NextPowerOf2(minNumberOfdmDataSymbols*dataBitsPerOfdmSymbol);
			messageLengthOctets = messageLength/8;
			numberOfdmDataSymbols = (int)((double)(22+messageLength)/(double)dataBitsPerOfdmSymbol+1.0);
			payloadBits = numberOfdmDataSymbols*dataBitsPerOfdmSymbol;
			dataArraySize = 2*payloadBits;  // max length of encode data sequence
			padBits = payloadBits - messageLength - 22;
			prbsLength = NextPowerOf2Exponent(messageLength);			
			ofdmArraySize = (preambleLength80211a+signalFieldLength80211a+numberOfdmDataSymbols*5*fftLength80211a/4);
			ratApprox(MLIB_SOURCE_SYMBOL_RATE,symbolRateApprox);
			MLIB_UNIT_SYMBOL_ARRAY_SIZE = symbolRateApprox[1]*(ofdmArraySize);
			unitSampleRate = (double)(symbolRateApprox[0]);
			memoryRatio = (int)((double)maxPoints/(double)MLIB_UNIT_SYMBOL_ARRAY_SIZE);
			samplingRatio = (int)(maxArbSampleRate/unitSampleRate);
			Kmod = 1.0;
			break;
		case MLIB_WLAN80211A_9MBps: 
			MLIB_SOURCE_SYMBOL_RATE = 20e6;
			modDemodType = OFDMTYPE;
			modulation = MLIB_BPSK;

			codingRateVal = MLIB_THREEQUARTERS;
			codedBitsPerSubCarrier = 1;
			codedBitsPerOfdmSymbol = 48;
			dataBitsPerOfdmSymbol = 36;
			messageLength = NextPowerOf2(minNumberOfdmDataSymbols*dataBitsPerOfdmSymbol);
			messageLengthOctets = messageLength/8;
			numberOfdmDataSymbols = (int)((double)(22+messageLength)/(double)dataBitsPerOfdmSymbol+1.0);
			payloadBits = numberOfdmDataSymbols*dataBitsPerOfdmSymbol;
			dataArraySize = 2*payloadBits;  // max length of encode data sequence
			padBits = payloadBits - messageLength - 22;
			prbsLength = NextPowerOf2Exponent(messageLength);			
			ofdmArraySize = (preambleLength80211a+signalFieldLength80211a+numberOfdmDataSymbols*5*fftLength80211a/4);
			ratApprox(MLIB_SOURCE_SYMBOL_RATE,symbolRateApprox);
			MLIB_UNIT_SYMBOL_ARRAY_SIZE = symbolRateApprox[1]*(ofdmArraySize);
			unitSampleRate = (double)(symbolRateApprox[0]);
			memoryRatio = (int)((double)maxPoints/(double)MLIB_UNIT_SYMBOL_ARRAY_SIZE);
			samplingRatio = (int)(maxArbSampleRate/unitSampleRate);
			Kmod = 1.0;
			break;
		case MLIB_WLAN80211A_12MBps: 
			MLIB_SOURCE_SYMBOL_RATE = 20e6;
			modDemodType = OFDMTYPE;
			modulation = MLIB_MQAM;

			codingRateVal = MLIB_ONEHALF;
			codedBitsPerSubCarrier = 2;
			codedBitsPerOfdmSymbol = 96;
			dataBitsPerOfdmSymbol = 48;
			messageLength = NextPowerOf2(minNumberOfdmDataSymbols*dataBitsPerOfdmSymbol);
			messageLengthOctets = messageLength/8;
			numberOfdmDataSymbols = (int)((double)(22+messageLength)/(double)dataBitsPerOfdmSymbol+1.0);
			payloadBits = numberOfdmDataSymbols*dataBitsPerOfdmSymbol;
			dataArraySize = 2*payloadBits;  // max length of encode data sequence
			padBits = payloadBits - messageLength - 22;
			prbsLength = NextPowerOf2Exponent(messageLength);			
			ofdmArraySize = (preambleLength80211a+signalFieldLength80211a+numberOfdmDataSymbols*5*fftLength80211a/4);
			ratApprox(MLIB_SOURCE_SYMBOL_RATE,symbolRateApprox);
			MLIB_UNIT_SYMBOL_ARRAY_SIZE = symbolRateApprox[1]*(ofdmArraySize);
			unitSampleRate = (double)(symbolRateApprox[0]);
			memoryRatio = (int)((double)maxPoints/(double)MLIB_UNIT_SYMBOL_ARRAY_SIZE);
			samplingRatio = (int)(maxArbSampleRate/unitSampleRate);
			Kmod = 1.0/sqrt(2.0);
			break;
		case MLIB_WLAN80211A_18MBps: 
			MLIB_SOURCE_SYMBOL_RATE = 20e6;
			modDemodType = OFDMTYPE;
			modulation = MLIB_MQAM;

				codingRateVal = MLIB_THREEQUARTERS;
			codedBitsPerSubCarrier = 2;
			codedBitsPerOfdmSymbol = 96;
			dataBitsPerOfdmSymbol = 72;
			messageLength = NextPowerOf2(minNumberOfdmDataSymbols*dataBitsPerOfdmSymbol);
			messageLengthOctets = messageLength/8;
			numberOfdmDataSymbols = (int)((double)(22+messageLength)/(double)dataBitsPerOfdmSymbol+1.0);
			payloadBits = numberOfdmDataSymbols*dataBitsPerOfdmSymbol;
			dataArraySize = 2*payloadBits;  // max length of encode data sequence
			padBits = payloadBits - messageLength - 22;
			prbsLength = NextPowerOf2Exponent(messageLength);			
			ofdmArraySize = (preambleLength80211a+signalFieldLength80211a+numberOfdmDataSymbols*5*fftLength80211a/4);
			ratApprox(MLIB_SOURCE_SYMBOL_RATE,symbolRateApprox);
			MLIB_UNIT_SYMBOL_ARRAY_SIZE = symbolRateApprox[1]*(ofdmArraySize);
			unitSampleRate = (double)(symbolRateApprox[0]);
			memoryRatio = (int)((double)maxPoints/(double)MLIB_UNIT_SYMBOL_ARRAY_SIZE);
			samplingRatio = (int)(maxArbSampleRate/unitSampleRate);
			Kmod = 1.0/sqrt(2.0);
			break;
		case MLIB_WLAN80211A_24MBps: 
			MLIB_SOURCE_SYMBOL_RATE = 20e6;

			modDemodType = OFDMTYPE;
			modulation = MLIB_MQAM;

			codingRateVal = MLIB_ONEHALF;
			codedBitsPerSubCarrier = 4;
			codedBitsPerOfdmSymbol = 192;
			dataBitsPerOfdmSymbol = 96;
			messageLength = NextPowerOf2(minNumberOfdmDataSymbols*dataBitsPerOfdmSymbol);
			messageLengthOctets = messageLength/8;
			numberOfdmDataSymbols = (int)((double)(22+messageLength)/(double)dataBitsPerOfdmSymbol+1.0);
			payloadBits = numberOfdmDataSymbols*dataBitsPerOfdmSymbol;
			dataArraySize = 2*payloadBits;  // max length of encode data sequence
			padBits = payloadBits - messageLength - 22;
			prbsLength = NextPowerOf2Exponent(messageLength);			
			ofdmArraySize = (preambleLength80211a+signalFieldLength80211a+numberOfdmDataSymbols*5*fftLength80211a/4);
			ratApprox(MLIB_SOURCE_SYMBOL_RATE,symbolRateApprox);
			MLIB_UNIT_SYMBOL_ARRAY_SIZE = symbolRateApprox[1]*(ofdmArraySize);
			unitSampleRate = (double)(symbolRateApprox[0]);
			memoryRatio = (int)((double)maxPoints/(double)MLIB_UNIT_SYMBOL_ARRAY_SIZE);
			samplingRatio = (int)(maxArbSampleRate/unitSampleRate);
			Kmod = 1.0/sqrt(10.0);
			break;
		case MLIB_WLAN80211A_36MBps: 
			MLIB_SOURCE_SYMBOL_RATE = 20e6;
			modDemodType = OFDMTYPE;
			modulation = MLIB_MQAM;

			codingRateVal = MLIB_THREEQUARTERS;
			codedBitsPerSubCarrier = 4;
			codedBitsPerOfdmSymbol = 192;
			dataBitsPerOfdmSymbol = 144;
			messageLength = NextPowerOf2(minNumberOfdmDataSymbols*dataBitsPerOfdmSymbol);
			messageLengthOctets = messageLength/8;
			numberOfdmDataSymbols = (int)((double)(22+messageLength)/(double)dataBitsPerOfdmSymbol+1.0);
			payloadBits = numberOfdmDataSymbols*dataBitsPerOfdmSymbol;
			dataArraySize = 2*payloadBits;  // max length of encode data sequence
			padBits = payloadBits - messageLength - 22;
			prbsLength = NextPowerOf2Exponent(messageLength);			
			ofdmArraySize = (preambleLength80211a+signalFieldLength80211a+numberOfdmDataSymbols*5*fftLength80211a/4);
			ratApprox(MLIB_SOURCE_SYMBOL_RATE,symbolRateApprox);
			MLIB_UNIT_SYMBOL_ARRAY_SIZE = symbolRateApprox[1]*(ofdmArraySize);
			unitSampleRate = (double)(symbolRateApprox[0]);
			memoryRatio = (int)((double)maxPoints/(double)MLIB_UNIT_SYMBOL_ARRAY_SIZE);
			samplingRatio = (int)(maxArbSampleRate/unitSampleRate);
			Kmod = 1.0/sqrt(10.0);
			break;
		case MLIB_WLAN80211A_48MBps: 
			MLIB_SOURCE_SYMBOL_RATE = 20e6;
			modDemodType = OFDMTYPE;
			modulation = MLIB_MQAM;

			codingRateVal = MLIB_TWOTHIRDS;
			codedBitsPerSubCarrier = 6;
			codedBitsPerOfdmSymbol = 288;
			dataBitsPerOfdmSymbol = 192;
			messageLength = NextPowerOf2(minNumberOfdmDataSymbols*dataBitsPerOfdmSymbol);
			messageLengthOctets = messageLength/8;
			numberOfdmDataSymbols = (int)((double)(22+messageLength)/(double)dataBitsPerOfdmSymbol+1.0);
			payloadBits = numberOfdmDataSymbols*dataBitsPerOfdmSymbol;
			dataArraySize = 2*payloadBits;  // max length of encode data sequence
			padBits = payloadBits - messageLength - 22;
			prbsLength = NextPowerOf2Exponent(messageLength);			
			ofdmArraySize = (preambleLength80211a+signalFieldLength80211a+numberOfdmDataSymbols*5*fftLength80211a/4);
			ratApprox(MLIB_SOURCE_SYMBOL_RATE,symbolRateApprox);
			MLIB_UNIT_SYMBOL_ARRAY_SIZE = symbolRateApprox[1]*(ofdmArraySize);
			unitSampleRate = (double)(symbolRateApprox[0]);
			memoryRatio = (int)((double)maxPoints/(double)MLIB_UNIT_SYMBOL_ARRAY_SIZE);
			samplingRatio = (int)(maxArbSampleRate/unitSampleRate);
			Kmod = 1.0/sqrt(42.0); // Average Power Normalization Factor 
			break;
		case MLIB_WLAN80211A_54MBps: 
			MLIB_SOURCE_SYMBOL_RATE = 20e6;
			modDemodType = OFDMTYPE;
			modulation = MLIB_MQAM;

			codingRateVal = MLIB_THREEQUARTERS;
			codedBitsPerSubCarrier = 6;
			codedBitsPerOfdmSymbol = 288;
			dataBitsPerOfdmSymbol = 216;
			messageLength = NextPowerOf2(minNumberOfdmDataSymbols*dataBitsPerOfdmSymbol);
			messageLengthOctets = messageLength/8;
			numberOfdmDataSymbols = (int)((double)(22+messageLength)/(double)dataBitsPerOfdmSymbol+1.0);
			payloadBits = numberOfdmDataSymbols*dataBitsPerOfdmSymbol;
			dataArraySize = 2*payloadBits;  // max length of encode data sequence
			padBits = payloadBits - messageLength - 22;
			prbsLength = NextPowerOf2Exponent(messageLength);			
			ofdmArraySize = (preambleLength80211a+signalFieldLength80211a+numberOfdmDataSymbols*5*fftLength80211a/4);
			ratApprox(MLIB_SOURCE_SYMBOL_RATE,symbolRateApprox);
			MLIB_UNIT_SYMBOL_ARRAY_SIZE = symbolRateApprox[1]*(ofdmArraySize);
			unitSampleRate = (double)(symbolRateApprox[0]);
			memoryRatio = (int)((double)maxPoints/(double)MLIB_UNIT_SYMBOL_ARRAY_SIZE);
			samplingRatio = (int)(maxArbSampleRate/unitSampleRate);
			Kmod = 1.0/sqrt(42.0); // Average Power Normalization Factor 
			break;
		case MLIB_WLAN80211B: 
			break;

	}
// Make sure sampling Ratio and Memory Ratio give even oversampling Factors
			if ((memoryRatio%2)==1)
				memoryRatio = memoryRatio-1;
			if ((samplingRatio%2)==1)
				samplingRatio = samplingRatio-1;

			if (memoryRatio>samplingRatio) // We can maximize sampling rate
			{
				MLIB_SOURCE_SAMPLE_FREQ = (double)samplingRatio*unitSampleRate;
				MLIB_SOURCE_OSF = (int)(MLIB_SOURCE_SAMPLE_FREQ/MLIB_SOURCE_SYMBOL_RATE);
				MLIB_SOURCE_ARRAY_SIZE = samplingRatio*MLIB_UNIT_SYMBOL_ARRAY_SIZE;
			}
			else  
			{
				MLIB_SOURCE_SAMPLE_FREQ = (double)memoryRatio*unitSampleRate;
				MLIB_SOURCE_OSF = (int)(MLIB_SOURCE_SAMPLE_FREQ/MLIB_SOURCE_SYMBOL_RATE);
				MLIB_SOURCE_ARRAY_SIZE = memoryRatio*MLIB_UNIT_SYMBOL_ARRAY_SIZE;
			}

}

void defineModulationMeasureParameters(double symbolRate, double signalBW, double minDigSampleRate, double maxDigSampleRate, int maxPoints)
{
/*
	This function will define the global parameters in mathConstants.h so that
	the calling procedure can dimension Array sizes etc.
    The parameters min and max DigSampleRate and maxPoints allow the 
	procedure to calculate the required over sampling necessary to capture the data within the dig's
	clocking range and memory space.  
	Since it is generally desirable to have low acquisition array sizes on the measure side, the oversampling
	factor is chosen to minimize sampling rat. If the dig has a particular antialiasing filter the
	user wishes to apply, choose minDigSampleRate above this filters BW to insure an appropriate sample rate.
	However, this routine will always insure the dig sample rate to be > 2x the signal BW to observes Shannon's
	sampling criteria.
*/

	int symbolRateApprox[2];
	int memoryRatio,samplingRatio;
	double unitSampleRate,minSampleRate;

	ratApprox(symbolRate,symbolRateApprox);
	unitSampleRate = (double)(symbolRateApprox[0]);
	memoryRatio = (int)((double)maxPoints/(double)MLIB_UNIT_SYMBOL_ARRAY_SIZE);
	if (2.0*signalBW > minDigSampleRate)
		minSampleRate = 2.0*signalBW;
	else
		minSampleRate = minDigSampleRate;

	samplingRatio = (int)(minSampleRate/unitSampleRate)+1; // need to exceed minSampleRate

// Make sure memory and sampling ratios provide even oversampling Factors
	if ((memoryRatio%2)==1)
		memoryRatio = memoryRatio-1;
	if ((samplingRatio%2)==1)
		samplingRatio = samplingRatio+1;

	if (memoryRatio>samplingRatio) // We can maximize sampling rate
	{
		MLIB_MEASURE_SAMPLE_FREQ = (double)samplingRatio*unitSampleRate;
		MLIB_MEASURE_OSF = (int)(MLIB_MEASURE_SAMPLE_FREQ/MLIB_SOURCE_SYMBOL_RATE);
		MLIB_MEASURE_ARRAY_SIZE = samplingRatio*MLIB_UNIT_SYMBOL_ARRAY_SIZE;
		MLIB_MEASURE_MOD_CARRIER_BIN = MLIB_MEASURE_ARRAY_SIZE/4;
		MLIB_LO_OFFSET_FREQ = MLIB_MEASURE_SAMPLE_FREQ/4.0;

	}
	else  // we don't have enough memory there will be some aliasing
	{
		MLIB_MEASURE_SAMPLE_FREQ = (double)memoryRatio*unitSampleRate;
		MLIB_MEASURE_OSF = (int)(MLIB_MEASURE_SAMPLE_FREQ/MLIB_SOURCE_SYMBOL_RATE);
		MLIB_MEASURE_ARRAY_SIZE = memoryRatio*MLIB_UNIT_SYMBOL_ARRAY_SIZE;
		MLIB_MEASURE_MOD_CARRIER_BIN = MLIB_MEASURE_ARRAY_SIZE/4;
		MLIB_LO_OFFSET_FREQ = MLIB_MEASURE_SAMPLE_FREQ/4.0;
	}

}

template <class T>
void createModulationArbDataTemplate(modulationStandard modulationStandard, int arraySize, int overSamplingFactor, bool xsinx ,T *outArrayI, T *outArrayQ)
{
/*
	This function will create the I/Q data arrays to be loaded into an arbitrary waveform synthesizer which will support the
	modulation standard passed in by the user.
*/
	T *tempArray1,*tempArray2;
	T maxMin[4],peakI,peakQ;
	int *dataArray;
	int i;

	tempArray1 = new T[arraySize];
	tempArray2 = new T[arraySize];
	dataArray = new int[dataArraySize];
	
	ArrayZero(arraySize,tempArray1);
	ArrayZero(arraySize,tempArray2);

	if ((modulationStandard != MLIB_IS95_PA)&(modulationStandard != MLIB_IS95))
// Data source is prbs sequence
		prbsGen(prbsLength,true,dataArray);
	else
	{
		int *pilotTapsI, *pilotTapsQ, *longCodeTaps;
		int *pilotSequenceI,*pilotSequenceQ,*longCodeSequence;
		int numpilotTapsI,numpilotTapsQ,numLongCodeTaps;

		numLongCodeTaps = 20;
		longCodeTaps = new int[numLongCodeTaps];
		numpilotTapsI = 6;
		pilotTapsI = new int[numpilotTapsI];
		numpilotTapsQ = 6;
		pilotTapsQ = new int[numpilotTapsQ];
		defineLongCodeTapsIS95(longCodeTaps);
		definePilotTapsIS95(pilotTapsI,pilotTapsQ);

		pilotSequenceI = new int[dataArraySize/2];
		pilotSequenceQ = new int[dataArraySize/2];
		longCodeSequence = new int[dataArraySize/2];
// Data source is the spread pilot sequences
		lfsrSequenceGen(longCodeSequenceLength, numLongCodeTaps, dataArraySize/2, longCodeTaps, longCodeSequence);
		lfsrSequenceGen(PilotSequenceLength, numpilotTapsI, dataArraySize/2, pilotTapsI, pilotSequenceI);
		lfsrSequenceGen(PilotSequenceLength, numpilotTapsQ, dataArraySize/2, pilotTapsQ, pilotSequenceQ);
		for (i=0;i<dataArraySize;i=i+2)
		{
			dataArray[i] = ((longCodeSequence[i/2]+pilotSequenceI[i/2])%2);
			dataArray[i+1] = ((longCodeSequence[i/2]+pilotSequenceQ[i/2])%2);
		}
		delete []  pilotTapsI;
		delete []  pilotTapsQ;
		delete []  longCodeTaps;
		delete []  pilotSequenceI;
		delete []  pilotSequenceQ;
		delete []  longCodeSequence;

	}

	switch(modDemodType)
	{
		case FSKTYPE:
			symbolMapper(dataArraySize, dataArray, tempArray1, tempArray2, overSamplingFactor, bitsPerSymbol, coder,lsbFirst, modulation);
			gfskQuadData(arraySize, tempArray1, overSamplingFactor, filterParameter, modulationIndex, numSymbols, false, outArrayI , outArrayQ);
			break;
		case IQTYPE:
			symbolMapper(dataArraySize, dataArray, tempArray1, tempArray2, overSamplingFactor, bitsPerSymbol, coder,lsbFirst, modulation);
			iqData (arraySize, tempArray1, tempArray2, overSamplingFactor, filterParameter, filter, numSymbols, false, outArrayI ,outArrayQ);
			break;
		case OFDMTYPE:
			break;
	}

	if (xsinx)
	{
		Xsinx (arraySize, outArrayI ,outArrayI);
		Xsinx (arraySize, outArrayQ ,outArrayQ);
	}

	// Normalize output arrays for max peak value of I and Q to 1.0V
	ArrayExtrema (arraySize, outArrayI ,maxMin);
	if (fabs(maxMin[0])>=fabs(maxMin[2]))
		peakI = fabs(maxMin[0]);
	else
		peakI = fabs(maxMin[2]);

	ArrayExtrema (arraySize, outArrayQ ,maxMin);
	if (fabs(maxMin[0])>=fabs(maxMin[2]))
		peakQ = fabs(maxMin[0]);
	else
		peakQ = fabs(maxMin[2]);

	if (peakI>=peakQ)
	{
		ArrayScalarMultiply (arraySize, outArrayI, 1.0/(peakI) ,outArrayI);
		ArrayScalarMultiply (arraySize, outArrayQ, 1.0/(peakI) ,outArrayQ);
	}
	else
	{
		ArrayScalarMultiply (arraySize, outArrayI, 1.0/(peakQ) ,outArrayI);
		ArrayScalarMultiply (arraySize, outArrayQ, 1.0/(peakQ) ,outArrayQ);
	}

	delete []  dataArray;
	delete []  tempArray1;
	delete []  tempArray2;

}

template <class T>
void createOfdmModulationArbDataTemplate(ofdmModulationStandard modulationStandard, int arraySize, int overSamplingFactor, bool xsinx ,T *outArrayI, T *outArrayQ)
{
/*
	This function will create the I/Q data arrays to be loaded into an arbitrary waveform synthesizer which will support the
	modulation standard passed in by the user.
*/
	T *tempArray1,*tempArray2;
	T maxMin[4],peakI,peakQ;
	int *dataArray;
	int i,k;

	// ofdm data declarations
	// 802.11a system parameters
	int complexBasebandDataLength; // no zero padding
	int const Nsd = 48;               // Number of data subcarriers
	int const Nsp = 4;                // Number of pilot subcarriers
	int /*Nst,*/encodedDataLength;
	//Nst = Nsp + Nsd;			// Number of total subcarriers

	// mathlib complex fft uses odd/even values for real/imaginary components therefore to
	/// obtain 64 complex time samples, we need to operate the Cfft/Cift function with 128
	// elements
	int cfftLength80211a = fftLength80211a*2;
	int preambleLength = preambleLength80211a*2;
//	int signalFieldLength = signalFieldLength80211a*2; //one OFDM symbol
	int signalFieldData[Nsd];
	int pilotIndices[Nsp];
	int dataCarrierIndices[Nsd];
	int feedBackTaps[2];
	int *pilotModulationData,*interleavedData,*encodedData;
	int *messageData;

	T signalFieldMapping[Nsd];
//	T signalFieldKmod = 1.0; // Bpsk modulated
	T pilotVal[Nsp];
	T window=0.5,signalKmod=1.0;
	T *preamble,*pilotFreqDomainArray,*signalFreqDomainArray;
	T *dataFreqDomainArray,*ofdmSignal,*extendedOfdmSignal,*cyclicPrefix;
	T *messageSymbolsI,*messageSymbolsQ,*complexBasebandData,*sampleOverlap;
	T *realBasebandData,*imagBasebandData;


// Data to be mapped on OFDM data carriers is created here

	complexBasebandDataLength = 2*ofdmArraySize;
// Creating independent pilot and data carrier array indices allows independent fft array generation and modulation
// of each type of carrier.  Since they are orthogonal, they can be combined in the frequency domain before the ifft is
// performed

	pilotIndices[0]=-21;pilotIndices[1]=-7;pilotIndices[2]=7;pilotIndices[3]=21;
	pilotVal[0]=1.0; pilotVal[1]=1.0; pilotVal[2]=1.0; pilotVal[3]=-1.0;


	dataCarrierIndices[0] = -26; dataCarrierIndices[1] = -25;dataCarrierIndices[2] = -24; dataCarrierIndices[3] = -23; dataCarrierIndices[4] = -22;
	dataCarrierIndices[5] = -20; dataCarrierIndices[6] = -19; dataCarrierIndices[7] = -18;dataCarrierIndices[8] = -17; dataCarrierIndices[9] = -16;
	dataCarrierIndices[10] = -15;dataCarrierIndices[11] = -14;dataCarrierIndices[12] = -13; dataCarrierIndices[13] = -12;dataCarrierIndices[14] = -11;
	dataCarrierIndices[15] = -10; dataCarrierIndices[16] = -9; dataCarrierIndices[17] = -8;dataCarrierIndices[18] = -6; dataCarrierIndices[19] = -5;
	dataCarrierIndices[20] = -4; dataCarrierIndices[21] = -3; dataCarrierIndices[22] = -2; dataCarrierIndices[23] = -1;dataCarrierIndices[24] = 1;
	dataCarrierIndices[25] = 2; dataCarrierIndices[26] = 3; dataCarrierIndices[27] = 4; dataCarrierIndices[28] = 5; dataCarrierIndices[29] = 6;
	dataCarrierIndices[30] = 8; dataCarrierIndices[31] = 9; dataCarrierIndices[32] = 10;dataCarrierIndices[33] = 11; dataCarrierIndices[34] = 12;
	dataCarrierIndices[35] = 13; dataCarrierIndices[36] = 14; dataCarrierIndices[37] = 15;dataCarrierIndices[38] = 16; dataCarrierIndices[39] = 17;
	dataCarrierIndices[40] = 18; dataCarrierIndices[41] = 19; dataCarrierIndices[42] = 20;dataCarrierIndices[43] = 22; dataCarrierIndices[44] = 23;
	dataCarrierIndices[45] = 24; dataCarrierIndices[46] = 25; dataCarrierIndices[47] = 26;

	tempArray1 = new T[arraySize];
	tempArray2 = new T[arraySize];
	dataArray = new int[dataArraySize];

	ArrayZero(arraySize,tempArray1);
	ArrayZero(arraySize,tempArray2);

	messageData = new int[dataArraySize];  // max length of message data after encoding
	encodedDataLength =	dataGeneration80211a(payloadBits, codingRateVal, codedBitsPerSubCarrier, messageLength, testWaveform80211a, messageData);
	encodedData = new int[encodedDataLength];
	memcpy(encodedData,messageData,encodedDataLength*sizeof(int));
	delete []  messageData;

	ofdmSignal =			new T[cfftLength80211a];
	extendedOfdmSignal =	new T[5*cfftLength80211a/4];
	cyclicPrefix =			new T[cfftLength80211a/4];
	complexBasebandData =	new T[complexBasebandDataLength]; // I and Q data interleaved
	sampleOverlap =			new T[2]; // element zero is for real and one for imaginary components
	ArrayZero(complexBasebandDataLength,complexBasebandData);
	// generate the preamble
	preamble =	new T[preambleLength];
	preambleGeneration80211a(preamble, sampleOverlap);
	ArrayCopy(preambleLength,preamble,complexBasebandData);
	delete []  preamble;

	// generate pilot frequency domain component of OFDM symbol and modulation array
	pilotModulationData =	new int[cfftLength80211a];
	pilotFreqDomainArray =	new T[cfftLength80211a];

	ArrayZero(cfftLength80211a,pilotModulationData);
	feedBackTaps[0] = 6; // 0 based arrays [7,4] is from spec
	feedBackTaps[1] = 3;
	dataScrambler(7, cfftLength80211a, 2, feedBackTaps, pilotModulationData, pilotModulationData, false);
	bipolarData(cfftLength80211a, pilotModulationData, pilotModulationData);
// Array element 0 is to modulate signal field pilots, each element after modulates pilots for data symbols
	ArrayScalarMultiply (cfftLength80211a, pilotModulationData, -1 ,pilotModulationData);
	// Generate unmodulated pilot frequency domain array
	ArrayZero(cfftLength80211a,pilotFreqDomainArray);
	for (i=0; i<Nsp; i++)
	{
		if (pilotIndices[i]<0.0)
			pilotFreqDomainArray[cfftLength80211a - (int)fabs((double)pilotIndices[i])*2] = pilotVal[i];
		else
			pilotFreqDomainArray[pilotIndices[i]*2] = pilotVal[i];
	}
	// generate signal field data given data rate (contained in modulationStandard name)
	signalFieldDataGeneration80211a(modulationStandard, messageLengthOctets, signalFieldData);

	symbolMapper(Nsd, signalFieldData, signalFieldMapping, tempArray2, 1, 1, MLIB_CODING_BYPASS,lsbFirst, MLIB_BPSK);

	signalFreqDomainArray = new T[cfftLength80211a];
	ArrayZero(cfftLength80211a,signalFreqDomainArray);
	for (i=0; i<Nsd; i++)
	{
		if (dataCarrierIndices[i]<0.0)
			signalFreqDomainArray[cfftLength80211a - (int)fabs((double)dataCarrierIndices[i])*2] = signalKmod*signalFieldMapping[i];
		else
			signalFreqDomainArray[dataCarrierIndices[i]*2] = signalKmod*signalFieldMapping[i];
	}
	// now multiply pilotFreqDomainArray by modulation data sequence element, combine freq domain arrays and do Ifft to obtain
	// symbol.  We then cyclically extend the symbol by 1/4 points and apply window and overlapMLIB_PIng

	ArrayZero(cfftLength80211a,ofdmSignal);
	ArrayScalarMultiply (cfftLength80211a, pilotFreqDomainArray, (T)pilotModulationData[0] ,ofdmSignal);
	ArrayAddition (cfftLength80211a, ofdmSignal, signalFreqDomainArray , ofdmSignal);
	CIFFT(ofdmSignal,ofdmSignal,cfftLength80211a);

	delete []  signalFreqDomainArray;

	ArrayGetVals (fftLength80211a,3*cfftLength80211a/4,(cfftLength80211a-1),1,ofdmSignal,cyclicPrefix);
	ArrayCopy((cfftLength80211a/4),cyclicPrefix,extendedOfdmSignal);

	for(k=0;k<cfftLength80211a;k++)
		extendedOfdmSignal[cfftLength80211a/4+k] = ofdmSignal[k];


	//% ovelap signal ofdm signal with preamble
	extendedOfdmSignal[0] = window*extendedOfdmSignal[0]+sampleOverlap[0];
	extendedOfdmSignal[1] = window*extendedOfdmSignal[1]+sampleOverlap[1];
	sampleOverlap[0] = window*ofdmSignal[0];
	sampleOverlap[1] = window*ofdmSignal[1];

	// append signal field OFDM symbol to output array
	for (i=0; i<5*cfftLength80211a/4; i++)
		complexBasebandData[preambleLength+i] = extendedOfdmSignal[i];

	// Now map each data symbol onto the appropriate constellation
	messageSymbolsI = new T[Nsd];
	messageSymbolsQ = new T[Nsd];
	interleavedData = new int[encodedDataLength/numberOfdmDataSymbols];
	dataFreqDomainArray =	new T[cfftLength80211a];

	for (k=0; k<numberOfdmDataSymbols; k++)
	{
		for (i=0; i<encodedDataLength/numberOfdmDataSymbols; i++)
		{
			interleavedData[i] = encodedData[k*encodedDataLength/numberOfdmDataSymbols+i];
		}
		//interleave the data with a block interleaver defined by the 802.11a spec
		dataInterleaver80211a(encodedDataLength/numberOfdmDataSymbols, codedBitsPerSubCarrier, interleavedData, interleavedData);
		symbolMapper(encodedDataLength/numberOfdmDataSymbols, interleavedData, messageSymbolsI, messageSymbolsQ, 1, codedBitsPerSubCarrier, MLIB_CODING_BYPASS,lsbFirst, modulation);
		//initialize ofdm signal arrays for reuse at each new symbol
		ArrayZero(cfftLength80211a,dataFreqDomainArray);
		ArrayZero(cfftLength80211a,ofdmSignal);
		ArrayZero(5*cfftLength80211a/4,extendedOfdmSignal);
		ArrayZero(cfftLength80211a/4,cyclicPrefix);

		for (i=0; i<Nsd; i++)
		{
			if (dataCarrierIndices[i]<0.0)
			{
				dataFreqDomainArray[cfftLength80211a - (int)fabs((double)dataCarrierIndices[i]*2)] = Kmod*messageSymbolsI[i];
				dataFreqDomainArray[cfftLength80211a - (int)fabs((double)dataCarrierIndices[i])*2+1] = Kmod*messageSymbolsQ[i];
			}
			else
			{
				dataFreqDomainArray[dataCarrierIndices[i]*2] = Kmod*messageSymbolsI[i];
				dataFreqDomainArray[dataCarrierIndices[i]*2+1] = Kmod*messageSymbolsQ[i];
			}
		}
		// now multiply pilotFreqDomainArray by modulation data sequence element, combine freq domain arrays and do Ifft to obtain
		// symbol.  We then cyclically extend the symbol by 1/4 points and apply window and overlapMLIB_PIng
		ArrayScalarMultiply (cfftLength80211a, pilotFreqDomainArray, (T)pilotModulationData[1+k] ,ofdmSignal);
		ArrayAddition (cfftLength80211a, ofdmSignal, dataFreqDomainArray , ofdmSignal);
		CIFFT(ofdmSignal,ofdmSignal,cfftLength80211a);

		ArrayGetVals (cfftLength80211a,3*cfftLength80211a/4,(cfftLength80211a-1),1,ofdmSignal,cyclicPrefix);
		ArrayCopy((cfftLength80211a/4),cyclicPrefix,extendedOfdmSignal);

		for(i=0;i<cfftLength80211a;i++)
			extendedOfdmSignal[cfftLength80211a/4+i] = ofdmSignal[i];

		//% ovelap current ofdm signal with previous
		extendedOfdmSignal[0] = window*cyclicPrefix[0]+sampleOverlap[0];
		extendedOfdmSignal[1] = window*cyclicPrefix[1]+sampleOverlap[1];
		sampleOverlap[0] = window*ofdmSignal[0];
		sampleOverlap[1] = window*ofdmSignal[1];
		// append next OFDM symbol to output array
		for (i=0; i<5*cfftLength80211a/4; i++)
			complexBasebandData[preambleLength+(1+k)*5*cfftLength80211a/4+i] = extendedOfdmSignal[i];
			//tempArray index accounts for preamble + signalField symbol + current data symbol

	}
	delete [] encodedData;
	delete [] interleavedData;
	delete [] pilotModulationData;
	delete [] pilotFreqDomainArray;
	delete [] dataFreqDomainArray;
	delete [] ofdmSignal;
	delete [] extendedOfdmSignal;
	delete [] cyclicPrefix;
	delete [] messageSymbolsI;
	delete [] messageSymbolsQ;
	delete [] sampleOverlap;

	realBasebandData = new T[ofdmArraySize];
	imagBasebandData = new T[ofdmArraySize];

	ArrayZero(ofdmArraySize,realBasebandData);
	ArrayZero(ofdmArraySize,imagBasebandData);
	ArrayZero(arraySize,outArrayI);
	ArrayZero(arraySize,outArrayQ);

	quadratureDataGen(complexBasebandDataLength, complexBasebandData, realBasebandData, imagBasebandData);
	upSampleData (complexBasebandDataLength/2, MLIB_SOURCE_OSF, realBasebandData, outArrayI);
	upSampleData (complexBasebandDataLength/2, MLIB_SOURCE_OSF, imagBasebandData, outArrayQ);

	delete []   complexBasebandData;
	delete []   realBasebandData;
	delete []   imagBasebandData;

	if (xsinx)
	{
		Xsinx (arraySize, outArrayI ,outArrayI);
		Xsinx (arraySize, outArrayQ ,outArrayQ);
	}

	// Normalize output arrays for max peak value of I and Q to 1.0V
	ArrayExtrema (arraySize, outArrayI ,maxMin);
	if (fabs(maxMin[0])>=fabs(maxMin[2]))
		peakI = fabs(maxMin[0]);
	else
		peakI = fabs(maxMin[2]);

	ArrayExtrema (arraySize, outArrayQ ,maxMin);
	if (fabs(maxMin[0])>=fabs(maxMin[2]))
		peakQ = fabs(maxMin[0]);
	else	
		peakQ = fabs(maxMin[2]);

	if (peakI>=peakQ)
	{
		ArrayScalarMultiply (arraySize, outArrayI, 1.0/(peakI) ,outArrayI);
		ArrayScalarMultiply (arraySize, outArrayQ, 1.0/(peakI) ,outArrayQ);
	}
	else
	{
		ArrayScalarMultiply (arraySize, outArrayI, 1.0/(peakQ) ,outArrayI);
		ArrayScalarMultiply (arraySize, outArrayQ, 1.0/(peakQ) ,outArrayQ);
	}

	delete []  dataArray;
	delete []  tempArray1;
	delete []  tempArray2;

}

template <class T>
T measureErrorVectorMagnitudeTemplate(modulationStandard modulationStandard, int measurePoints, T *measureArray, T *refArrayI, T *refArrayQ)
{
/*
	This function will calculate the error vector magnitude of the measured modulated carrier data measureArray. refArrayI and Q are calculated baseband waveforms
	by createModulationArbData using the measure sample rate and array size information and measurePoints is 2x the reference array size for quadrature sampled
	carrier.
*/
	T *tempArray1,*tempArray2,*tempArray3,*tempArray4;
	T *tempArrayI,*tempArrayQ;
	T evm;
	int overSamplingFactor,refArraySize;
	
	overSamplingFactor = MLIB_MEASURE_OSF;	
	refArraySize = MLIB_MEASURE_ARRAY_SIZE;
	
	tempArray1 = new T[refArraySize];
	tempArray2 = new T[refArraySize];
	tempArrayI = new T[refArraySize];
	tempArrayQ = new T[refArraySize];
	tempArray3 = new T[measurePoints];
	tempArray4 = new T[measurePoints];
	
	ArrayCopy(refArraySize,refArrayI,tempArray1);
	ArrayCopy(refArraySize,refArrayQ,tempArray2);
	ArrayCopy(measurePoints,measureArray,tempArray3);

	// Create Ideal Modulated Carrier
	QuadratureModulator (refArraySize, 2, 0.0, tempArray1 ,tempArray2 ,tempArray4);

	QuadratureDemodulator (measurePoints, 4, MLIB_SOURCE_OSF, tempArray4, tempArray3 ,tempArrayI ,tempArrayQ);
	evm =  ErrorVectorMagnitudeIQ (refArraySize, MLIB_MEASURE_OSF, tempArrayI, tempArrayQ, tempArray1, tempArray2);

	delete []  tempArray1;
	delete []  tempArray2;
	delete []  tempArrayI;
	delete []  tempArrayQ;
	delete []  tempArray3;
	delete []  tempArray4;
	return(evm);  // evm is returned as a percent of reference magnitude

}

void createModulationArbData(modulationStandard modulationStandard, int arraySize, int overSamplingFactor, bool xsinx ,double *outArrayI, double *outArrayQ)
{
	createModulationArbDataTemplate(modulationStandard,  arraySize, overSamplingFactor, xsinx ,outArrayI, outArrayQ);
}
void createModulationArbData(modulationStandard modulationStandard, int arraySize, int overSamplingFactor, bool xsinx ,float *outArrayI, float *outArrayQ)
{
	createModulationArbDataTemplate(modulationStandard,  arraySize, overSamplingFactor, xsinx ,outArrayI, outArrayQ);
}
void createOfdmModulationArbData(ofdmModulationStandard modulationStandard, int arraySize, int overSamplingFactor, bool xsinx ,double *outArrayI, double *outArrayQ)
{
	createOfdmModulationArbDataTemplate(modulationStandard,  arraySize, overSamplingFactor, xsinx ,outArrayI, outArrayQ);
}
void createOfdmModulationArbData(ofdmModulationStandard modulationStandard, int arraySize, int overSamplingFactor, bool xsinx ,float *outArrayI, float *outArrayQ)
{
	createOfdmModulationArbDataTemplate(modulationStandard,  arraySize, overSamplingFactor, xsinx ,outArrayI, outArrayQ);
}
