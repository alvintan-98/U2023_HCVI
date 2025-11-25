// | ------------------------------------------------------------------------ |
// |	StepTech Inc.
// |
// |	StepTech CONFIDENTIAL INFORMATION
// |
// |	Any unauthorized use, reproduction, or transfer of this
// |	Source Code is strictly prohibited.
// |
// |	(C) 2002 StepTech Inc.
// |
// | Checker Name : DPCChecker for Dynamic Digital Pin Card (956-0193-00)
// |
// | Software Module Name  :	DPCUser.cpp
// |	Used by:				CheckDPC.cpp
// |
// | Software Modules Used :	none
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module contains all common functions used by the CheckDPC.
// |
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02-Jan-2001	DL.B  Created template  
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | 18-Jul-2002	BCW	  Added some statistical routines
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

static UINT g_slot = 0;

extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Test Head board check/calibration/verify code goes here.
    g_slot = slot;
}

UINT GetSlotNumber (void)
{
    if (g_slot)
        return g_slot;
    char	buff[128];
    UINT	DPC_Slot_Num = 0;

    DPC_Slot_Num = tester->GetGParmInt("DPC_Slot_Num");
    if (DPC_Slot_Num == 0) 
		DPC_Slot_Num = g_firstBoardSlot;
	if (dpc->IsDpc(DPC_Slot_Num))
		return DPC_Slot_Num;
	else {
		sprintf (buff, "Slot %d is not a DPC board.", DPC_Slot_Num);
		TraceMessage(buff);
		return FALSE;
	} // else
} // GetSlotNumber

double periods_mclk (const int mclk_periods)		// returns a double in seconds! 
{
	return (1/MCLK_FREQ * mclk_periods);			// making MCLK_FREQ debuggable
}

void safe_burst( const char *label, double maxtime )
{
 BOOL	bursting = true;
	time_t     startTime;
	time_t     stopTime;

	ddp->BurstEnableAt( label );
	time(&startTime);			// mark
    stopTime = startTime;
    if (maxtime < 2.0)          // Prevent alias on one second timer.
        maxtime = 2.0;
	while ((bursting) && (difftime( stopTime, startTime) < maxtime) )
	{
		time( &stopTime );	 
		bursting = ddp->BurstInProgress(0);
	} // while bursting
	ddp->ForceIdle();
} // safe_burst

char *int_to_asc_bin (const int data_to_format , const int masked_bits )
{
// this converts a 16 bit word into binary string, Masked bits have an M in them.. set the mask bits
// If that bit is undefined 

 int i;
 char *start;
 char converted[30];
 strcpy( converted, "" );

	for (i=0; i<16; i++) {
		if (i==0)	strcat(converted, "0b ");
		if ((i%4 == 0) & (i !=0)) strcat(converted, " "); // seperate the nibbles
		if (masked_bits & (0x8000 >> i))
			strcat(converted, "M");
		else {
			if ( data_to_format & (0x8000 >> i)) 
				strcat(converted, "1");
			else
				strcat(converted, "0");
		} // else masked_bits
	} // for i
	start=converted;
	return start;
} // int_to_asc_bin

void Lvm_Reg_Failed (int slot, unsigned long address, PBoardRegDef regAddr, unsigned short expect_data0, unsigned short read_data0, int testid_offset)
{
    char			buff[128];
    int             test_status = CCV_PASSED;

    sprintf (buff,"Lvm Memory at Address = 0x%.4lX at Page = 0x%.1X", address, regAddr->page);
    test_status &= tester->DLog(testid_offset, NULL, read_data0, 
                   expect_data0, expect_data0, U_INT, buff, slot, 0);

} // Lvm_Reg_Failed

void ShowTraceMessage ( char *message, TRACE_MESSAGE_TYPE TypeID )
{
	if (((TypeID == MESSAGE_TYPE_INFO) || (TypeID == MESSAGE_TYPE_WARNING) || (TypeID == MESSAGE_TYPE_ERROR) || (TypeID == MESSAGE_TYPE_DEBUG)) && (tester->GetModeVarBool(VERBOSE_MODE))) {
		TraceMessage (message,TypeID,"DPC Checker Test");
	} // TypeID

} // ShowTraceMessage

void fedex_init( int slot )
{
 int	fedex_device;
 int	vernier_min = 0x0, 
		vernier_max = 0x4c;

	// Init FEDEX gate array max vernier
	for (fedex_device = 0; fedex_device <= 3; fedex_device++) {
			SETPINREG ( dpc, slot, fedex_device*4, DPC_DELAY_LOCKED_LOOP_MIN, vernier_min);
			SETPINREG ( dpc, slot, fedex_device*4, DPC_DELAY_LOCKED_LOOP_MAX, vernier_max);
	} //for fedex_device
} // fedex_init

void hram_init (int slot, int num_locations)
{
 short int	address,hist_reg;

	// write F's in num_locations
		// Get cpu access and disable auto-inc address 
			SETREG ( dpc, slot, DPC_HRAM_CONTROL, 0x0001 );

		for (address = OEM_16_NULL; address <= (num_locations-1); address++) {
			SETREG ( dpc, slot, DPC_HRAM_ADDR, address );
			for (hist_reg = DPC_HRAM_DATA_0; hist_reg <= DPC_HRAM_DATA_3; hist_reg++) 
				SETREG (dpc, slot, hist_reg, 0xFFFF);
		} // for address
 
	ddp->HRAMSetup (DDP_HRAM_FIRST, DDP_HRAM_STORE_CYCLES, DDP_HRAM_STORE_ALL);
	ddp->HRAMTriggerCycle (0);

	// Disable CPU access to hram and enable auto-inc
		SETREG ( dpc, slot, DPC_HRAM_CONTROL, 0x2 );
} // hram_init


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void Stats(double data[], int samples, statsForNsamples *statResults)
{
	// returns max, min, mean, and standard deviation of the sample set
	double variance=0;
	
	statResults->absoluteMinOfNReadings = 100000;
	statResults->absoluteMaxOfNReadings = -100000;
	statResults->meanOfNReadings = 0;
	statResults->stanDardDeviationOfNreadings = 0;

	int i;
	for (i=0; i< samples; i++)
	{
		statResults->absoluteMinOfNReadings = (data[i] < statResults->absoluteMinOfNReadings) ? data[i] : statResults->absoluteMinOfNReadings;
		statResults->absoluteMaxOfNReadings = (data[i] > statResults->absoluteMaxOfNReadings) ? data[i] : statResults->absoluteMaxOfNReadings;
		statResults->meanOfNReadings += data[i];
	}
	statResults->meanOfNReadings /= samples;
	
	for (i=0; i< samples; i++)
			variance += ( pow (data[i] - statResults->meanOfNReadings, 2) );
			
	statResults->stanDardDeviationOfNreadings = sqrt ( variance/ (samples - 1.0));
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void CalcBestFitLine (double dataInSet[][2], double bestFitLine[][2], double diffLine[][2] , unsigned int numpoints, 
					  double * bout, double * mout)
{ // arrays are [x][y]
// Calculates best fit line using least squares
// outputs to the supplied arrays:
// The best fit line as a function of the supplied line (corrleated to X's supplied)
// The relative difference between the calculated best fit line and the supplied line (correlated to X's supplied)
// m and b are slope and intercept of the best fit line

double       SumXy   = 0.0;
double       SumXSqr = 0.0;
double       SumX    = 0.0;
double       SumY    = 0.0;
double       m;
double       b;
unsigned int i;

	for ( i= 0; i< numpoints; i++ )
	{	SumX += dataInSet[i][0];
		SumY += dataInSet[i][1];
		SumXy += ( dataInSet[i][0] * dataInSet[i][1] );
		SumXSqr += ( dataInSet[i][0] * dataInSet[i][0] );
	}

	m = ( (numpoints * SumXy) - (SumX * SumY) ) / ( (numpoints * SumXSqr) - (SumX * SumX) );
	b = ( (SumXSqr * SumY) - ( SumXy * SumX ) ) / ( (numpoints * SumXSqr) - (SumX * SumX) );
	
	for ( i= 0; i< numpoints; i++)
	{	bestFitLine[i][0] = dataInSet[i][0];		  // x of best fit = x of dataset	
		bestFitLine[i][1] = m * dataInSet[i][0] + b; // y = mx+ b
		diffLine[i][0] = dataInSet[i][0];
		diffLine[i][1] = dataInSet[i][1] - bestFitLine[i][1]; // measured - theoretical
	}

	*mout = m;
	*bout = b;
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void HistogramConverter (double dataSetIn[], int numDataItems, int numbins, int binDataout[], double binMarkers[], histoData *AuxDataOut)
{
	int i;
	// Not debugged yet
	// dataSetIn is supplied by data collection process... contains raw measuremnt data
	// numDataItems  number of items within dataSetIn to process
	// numbins, is supplied and is the number of bins to split the dataSetIN into. 
	// This is done by dividing out intervals between the min and max values of the data collected 
	// binDataOut will be modified during call and must contain as many elements as numbins. Data within each element is actual #of times
	// a value fell within the bin (events).
	// binMarkers will be the boundries of each bin
	// histoData is a structure variable containing the min, max, mean, and standard deviation of the population dataSetIn
	// binspacing is also modified and contains the spacing of a bin. 
	statsForNsamples sr;
	Stats(dataSetIn, numDataItems, &sr);
	AuxDataOut->max= sr.absoluteMaxOfNReadings;
	AuxDataOut->min = sr.absoluteMinOfNReadings;
	AuxDataOut->sd = sr.stanDardDeviationOfNreadings;
	AuxDataOut->mean = sr.meanOfNReadings;
	AuxDataOut->binSpacing = fabs(AuxDataOut->max - AuxDataOut->min) / numbins;
	for (i = 0; i < numbins; i++)
		binMarkers[i]= AuxDataOut->min + AuxDataOut->binSpacing * i; // drop off binMarker data
	for (i = 0; i < numDataItems; i++)
	{	int j = (int)ceil((dataSetIn[i] - AuxDataOut->min) / AuxDataOut->binSpacing);
		binDataout[j]++;  
	}
}
