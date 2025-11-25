/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test application file.
// 
// Use this file as the starting point for creating Device Test, Calibration,
// and Checker applications.
// ========================================================================= 

#include "stdafx.h"
#include "TestExecApi.h"
#include "math.h"

#include "gpib32.h"

#include "RfRepeatability.h"

#include "OemRegistry.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define NUMFREQS	200

static UINT g_firstBoardSlot = 0;

typedef struct 
{
	RF_SRAY src;
	RF_PORT sPort;
	RF_PORT mPort;
	BOOL valid;
} SRC_PORT_PAIR_T;

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed as soon as this DLL is loaded.
    // Main Thread.
    testExec = testExecutive;
    tester = new StiTesterApi(*testExec, *sba); // API
}

extern "C" TESTAPP_API void RunTest() 
{   // Test Execution Thread.
    // Start writing your test program here.
#define		NUMRUNS		100
#define		NUMLEVELS	6
#define		NUM_DDS_TEST_FREQS 2
#define		DDS_FREQ1	1.28143382351e09 // DDS word == 0x35A5A5A5
#define		DDS_FREQ2	1.28419117647e09 // DDS word == 0X3A5A5A5A
#define		MAX_NUM_SOURCES 4

	const double    ddsTestFreqs[NUM_DDS_TEST_FREQS] = {DDS_FREQ1, DDS_FREQ2};
	const float		rfLevel[NUMLEVELS] = {0.0,-10.0,-20.0,-30.0,-40.0,-50.0};
	const char		*ports[8] = {"1","2","3","4","5","6","7","8"};
	const RF_PORT   sourcePort[4] = {RF_PORT1, RF_PORT2, RF_PORT1, RF_PORT2};
	const RF_PORT   measPort[4] = {RF_PORT2, RF_PORT1, RF_PORT2, RF_PORT1};
	const RF_SRAY   sources[4] = {RF_LEFT_SRAY, RF_RIGHT_SRAY, RF_LEFT_AUX_SRAY, RF_RIGHT_AUX_SRAY};
	const unsigned short CONFIG_BOX_NUMS[MAX_NUM_SOURCES] = {2,5,8,9};
	const char *verStr = "RF Repeatability 09-29-2000";

	unsigned short numFreqs, loaded, numSources, units;
	
	short 	passFlag = 1;

    char	tStr[80], cStr[80], str[160];

	int		freq, lev, runs, unit;
	int     findIndex, lowIndex, index;

	float	rfMeas [NUMRUNS];
	float   lowMeas;
	double	*freqArray;
	float	hiLimit,loLimit;
	float	srcDelay, measDelay;
	float	ave, adev, sdev, svar, skew, curt, min, max;
	CString myString;

	SRC_PORT_PAIR_T connection[MAX_NUM_SOURCES];
    StiOemRegistry registry;
    
	// get OEM registry keys, including paths.
	registry.SetupFromRegistry();
	myString = registry.GetTestProgramPath ();

	tester->DLog(AUTONUM, verStr, 0.0, U_NULL);

	sprintf(cStr, "");

	rf->Reset();

	//	Test variables
	srcDelay	= 30;
	measDelay	= 25;

	numSources=0;

	// if the stingray driver has been initialized
	if (stingRay)
	{
		// determine how many and which ones are in this system
		for (index=0;index<MAX_NUM_SOURCES;index++)
		{			
			// if this stingray is in the system
		  	if (stingRay->IsStingRay(CONFIG_BOX_NUMS[index]))
			{
				connection[index].valid = TRUE;
				connection[index].sPort = sourcePort[index];
				connection[index].mPort = measPort[index];
				connection[index].src = sources[index];
				numSources++;
			}
			else
				connection[index].valid = FALSE;
		}
	}
	else
	{
		// yell and scream
		sprintf(str,"No Instance of Stingray Driver Detected");
		TraceMessage(str);
		tester->DLog(AUTONUM, str, 0.0, U_NULL);
		return;
	}
	if (numSources == 0)
	{
		// yell and scream
		sprintf(str,"No Stingray Sources Connected");
		TraceMessage(str);
		tester->DLog(AUTONUM, str, 0.0, U_NULL);
		return;
	}

	//	Load frequencies from file.
	freqArray = NULL;
	sprintf(str,"%srfrepeatability\\freqlist.txt",registry.GetTestProgramPath ());
	freqArray=loadFreqArray(str, &numFreqs, &loaded, &units);
	if (freqArray == NULL)
	{
		// yell and scream
		sprintf(str,"Memory Allocation Error");
		TraceMessage(str);
		tester->DLog(AUTONUM, str, 0.0, U_NULL);
		return;
	}
	else if (numFreqs != loaded)
	{
		// report an error and work through the remainder
		numFreqs = loaded;
		sprintf(str,"Unable to load entire frequency list");
		TraceMessage(str);
		tester->DLog(AUTONUM, str, 0.0, U_NULL);
	}

	for (unit=0;unit<numSources;unit++)
	{
		// if this connection is valid
		if (connection[unit].valid && ((1<<unit)&units))
		{
			// Run the two DDS test frequencies first, this will flush out errors in data lines
			for (freq=0;freq<NUM_DDS_TEST_FREQS;freq++)
			{
				// source on sPort the HI RF value to be measured by the digitizer
				rf->IsolatePort(connection[unit].sPort);

				if (connection[unit].src < RF_LEFT_AUX_SRAY)
					rf->Source(connection[unit].sPort,rfLevel[0],ddsTestFreqs[freq]);
				else
					rf->SourceAuxiliary(connection[unit].sPort,rfLevel[0],ddsTestFreqs[freq]);
				WaitmSec(srcDelay);
				rf->MeasureSetup(connection[unit].mPort,rfLevel[0],ddsTestFreqs[freq],RF_25KLPF,RF_SCALAR);
				WaitmSec(measDelay);
				rfMeas[0] = rf->Measure(connection[unit].mPort);

				rf->IsolatePort(connection[unit].sPort);
				rf->IsolatePort(connection[unit].mPort);

				loLimit = rfLevel[0] - 3.0;
				hiLimit = rfLevel[0] + 3.0;

				sprintf(cStr,"%8.3f MHz",ddsTestFreqs[freq]/1e6);
				sprintf(tStr,"DDS Word Test Unit %d RF Port%1s @ 0dBm",unit+1,ports[connection[unit].mPort]);
				passFlag &= tester->DLog(AUTONUM, tStr, rfMeas[0], loLimit, hiLimit,U_dBm, cStr);
			}

			// Run each frequency and level NUMRUNS times.  Datalog and compute statistics.
			for (freq = 0; freq < numFreqs; freq++)
			{

				for (lev=0;lev<NUMLEVELS;lev++)
				{
					// initialize the passFlag to pass
					passFlag = 1;

					// source on sPort the HI RF value to be measured by the digitizer
					rf->IsolatePort(connection[unit].sPort);

					// take a snapshot of the level at this frequency
					if (connection[unit].src < RF_LEFT_AUX_SRAY)
						rf->Source(connection[unit].sPort,rfLevel[lev],freqArray[freq]);
					else
						rf->SourceAuxiliary(connection[unit].sPort,rfLevel[lev],freqArray[freq]);
					WaitmSec(srcDelay);
					rf->MeasureSetup(connection[unit].mPort,rfLevel[lev],freqArray[freq],RF_25KLPF,RF_SCALAR);
					WaitmSec(measDelay);
					rfMeas[0] = rf->Measure(connection[unit].mPort);

					loLimit = rfLevel[lev] - 3.0;
					hiLimit = rfLevel[lev] + 3.0;

					sprintf(cStr,"%5.1f MHz",freqArray[freq]/1e6);

					sprintf(tStr,"Unit %d, RF Port%1s Measure @ %.1fdBm",unit+1,ports[connection[unit].mPort],rfLevel[lev]);
					passFlag &= tester->DLog(AUTONUM, tStr, rfMeas[0], loLimit, hiLimit,U_dBm, cStr);

					// record the error once
					for (runs = 0; runs < NUMRUNS; runs++)
					{								
						rf->MeasureSetup(connection[unit].mPort,rfLevel[lev],freqArray[freq],RF_25KLPF,RF_SCALAR);
						WaitmSec(measDelay);
						rfMeas[runs] = rf->Measure(connection[unit].mPort);

					}

					WaitmSec(1);		// Set breakpoint here to plot repeatability of each frequency
					moment(rfMeas, runs, &ave, &adev, &sdev, &svar, &skew, &curt, &min, &max);

					sprintf(tStr,"   Avg level, %.1fdBm",rfLevel[lev]);
					passFlag &= tester->DLog(AUTONUM, tStr, ave, loLimit, hiLimit,U_dBm, cStr);
					sprintf(tStr,"   Min level, %.1fdBm",rfLevel[lev]);
					passFlag &= tester->DLog(AUTONUM, tStr, min,U_dBm, cStr);
					sprintf(tStr,"   Max level, %.1fdBm",rfLevel[lev]);
					passFlag &= tester->DLog(AUTONUM, tStr, max,U_dBm, cStr);
					sprintf(tStr,"   SDEV, %.1fdBm",rfLevel[lev]);
					passFlag &= tester->DLog(AUTONUM, tStr, sdev,-0.5,0.5,U_NULL, cStr);

					// only if the standard deviation is out of bounds
					if (sdev>0.5)
					{
						lowIndex = 0;
						lowMeas = rfMeas[lowIndex];					
						for (findIndex=0;findIndex<100;findIndex++)
						{
							if (rfMeas[findIndex] < lowMeas)
							{
								lowMeas = rfMeas[findIndex];
								lowIndex = findIndex;
							}
						}
						sprintf(tStr,"Min at sample %d",lowIndex);
					    passFlag &= tester->DLog(AUTONUM, tStr, sdev,U_NULL, cStr);
					}

					// isolate the ports
					rf->IsolatePort(connection[unit].sPort);
					rf->IsolatePort(connection[unit].mPort);
				}
			}
		}
	}
	if (freqArray != NULL && freqArray != defaultFreqList)
		free (freqArray);
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed as soon as test Execution Thread terminates.
    // WatchDog Thread.
    // If this is a Check / Cal / Verify program, return status here.
    return FALSE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this DLL is unloaded.
    // Main Thread.
    delete tester;
}

// *******************************************************************************************
// USER FUNCTIONS
// *******************************************************************************************

double *loadFreqArray(char *fileName, unsigned short *numFreqs, unsigned short *numRead, unsigned short *units)
{

	FILE *		inFile;
	char		buf[80];
	unsigned short	i=0;
	int			numScanned;
	double		*pFreqMem;

	// set pointer null
	pFreqMem = NULL;

    // check for file
	if((inFile = fopen(fileName, "rt"))==NULL)
	{
		sprintf (buf,"File %s not found... Using default list", fileName);
		tester->DLog(AUTONUM, buf, 0.0, U_NULL);
		// allocate the memory
		pFreqMem = (double *) &defaultFreqList[0];
		*numFreqs = *numRead = COUNT;
		*units = UNITS;
	}
	else
	{
		// initialize the frequency count to zero
		*numFreqs = 0;
		do
		{
			// get through the first comment lines
			fgets(buf,79,inFile);
			numScanned = sscanf (buf, "Count==%d", numFreqs);
		} 
		while (numScanned != 1 && !feof(inFile));
		
		// now get units to be tested
		fgets(buf,79,inFile);
		numScanned=sscanf(buf, "Units==%x",units);

		// if the frequency count is valid
		if (*numFreqs > 0 && *numFreqs < NUMFREQS)
			// allocate the memory
			pFreqMem = (double *) malloc(*numFreqs * sizeof(double));

		// if memory allocation was successful
		if (pFreqMem != NULL)
		{
			for (*numRead = 0 ; (*numRead) < (*numFreqs); (*numRead)++)
			{
				// get the next line in the file
				fgets(buf,79,inFile);
				// if we fail, bail
				if (1!=sscanf (buf,"%lf",&pFreqMem[*numRead]))
				{
					(*numRead)++;
					break;
				}
			}
		}
		fclose (inFile);
	}
	// return the actual number of frequencies acquired
	// ideally, i should equal *numFreqs
	return pFreqMem;
}


// *******************************************************************************************
int moment(float data[], int n, float *ave, float *adev, float *sdev, float *svar, float *skew, float *curt, float *min, float *max)
{
	int	j;
	float	s,p;

	if (n <= 1) 
		return 1;		// Error -- There must be at least two data points

	s = 0.0;

	for (j=0; j<n; j++)
		s += data[j];

	*ave = s/n;
	*adev = (*svar) = (*skew) = (*curt) = 0.0;

	for (j=0; j<n; j++)
	{
		*adev += fabs(s=data[j]-(*ave));
		*svar += (p=s*s);
		*skew += (p *= s);
		*curt += (p *= s);
	}

//	Compute Min/Max
	*min = data[0];
	*max = data[0];
	for (j=0; j<n; j++)
	{
		if (data[j] < *min)
			*min = data[j];

		if (data[j] > *max)
			*max = data[j];
	}

	*adev /= n;
	*svar /= (n-1);
	*sdev = sqrt(*svar);

	if (*svar)
	{
		*skew /= (n*(*svar)*(*sdev));
		*curt = (*curt)/(n*(*svar)*(*svar))-3.0;
	}
	else
		return 1;		// Error -- No skew/kurtosis when variance = 0

	return 0;
}
