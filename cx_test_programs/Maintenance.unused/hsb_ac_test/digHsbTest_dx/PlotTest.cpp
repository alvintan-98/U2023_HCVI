// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "digHsbTest.h"
#include "DspHsbCommon.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern void DigHsbReadFromBus (UINT ,UINT ,ULONG ,ULONG ,USHORT *);
extern "C" TESTAPP_API void PlotTest() 
{   // 


// This is the main project file for VC++ application project 
// generated using an Application Wizard.
	const unsigned int sz = 4;
	const char *Title;
	const char *Xlabel,*Ylabel;

	bool gridOn = true;
	double arr[sz] = {1.0, 0.3, -0.2, 1.6};	// example array
	double xArr[sz] = {-1.0, -0.3, 0.2, -1.6};	// example array

// Test GNU plot with modulation Graphs
	modulationStandard modStd = MLIB_GSM;
	double minArbSampleRate = 12.5e6;
	double maxArbSampleRate = 25e6;
	int maxArbPoints = 8*1024;

	double minDigSampleRate = 12.5e6;
	double maxDigSampleRate = 25e6;
	double signalBW = (MLIB_SOURCE_SAMPLE_FREQ/MLIB_SOURCE_OSF); // 2x nyquist of baseband source
	int maxDigPoints = 8*1024;

	float *ArrayI;
	float *ArrayQ;
	float *ArrayZ;
	float *dBmArray;
// Defines the DSP requirements to produce a given modulation standard
	defineModulationSourceParameters(modStd, minArbSampleRate, maxArbSampleRate, maxArbPoints);
	
	ArrayI = new float[MLIB_SOURCE_ARRAY_SIZE];
	ArrayQ = new float[MLIB_SOURCE_ARRAY_SIZE];
	ArrayZ = new float[MLIB_SOURCE_ARRAY_SIZE*2];
	dBmArray = new float[MLIB_SOURCE_ARRAY_SIZE];
	createModulationArbData(modStd, MLIB_SOURCE_ARRAY_SIZE, MLIB_SOURCE_OSF, false , ArrayI, ArrayQ);
//	defineModulationMeasureParameters(MLIB_SOURCE_OSF, signalBW, minDigSampleRate, maxDigSampleRate, maxDigPoints);

	Title = "HSB AWG DECT Data No Interpolation X-Y";
	Xlabel = "I DATA"; //"Sample #";
	Ylabel = "Q DATA"; //"Level (dBm)";
	SetGNUplotGraphLabels(Title, Xlabel, Ylabel, gridOn);
	GNUplot( ArrayI, ArrayQ, MLIB_SOURCE_ARRAY_SIZE, "C:/Temp/DECT.gif", false );	// create "C:/Temp/out.gif", don't open it

	complexModulation (MLIB_SOURCE_ARRAY_SIZE, 4 ,ArrayI ,ArrayQ , ArrayZ);
	LogdBm (MLIB_SOURCE_ARRAY_SIZE*2, 50.0, ArrayZ ,dBmArray);

	Title = "HSB AWG DECT Data No Interpolation dBm";
	Xlabel = "Sample #";
	Ylabel = "Level (dBm)";
	SetGNUplotGraphLabels(Title, Xlabel, Ylabel, gridOn);
	GNUplot( dBmArray, MLIB_SOURCE_ARRAY_SIZE, "C:/Temp/DECT_dBm1.gif", false );	// create "C:/Temp/out.gif", don't open it




// Example of plotting only a subset of the array for detail examination.
// Can use ArrayGetValues for this function.
/*
	int *xArray;
	float *yArray;
	xArray = new int[MLIB_SOURCE_ARRAY_SIZE/4];
	yArray = new float[MLIB_SOURCE_ARRAY_SIZE/4];
	for(int i = 0; i < (MLIB_SOURCE_ARRAY_SIZE/4); i++)
	{ 
		xArray[i] = (3*MLIB_SOURCE_ARRAY_SIZE/8)+1 + i;
		yArray[i] = dBmArray[xArray[i]];
	}		
	GNUplot( xArray, yArray, MLIB_SOURCE_ARRAY_SIZE/4, "C:/Temp/DECT_dBm2.gif", false );	// create "C:/Temp/out.gif", don't open it
*/

	delete [] ArrayI;	// Clean up 
	delete [] ArrayQ;
	delete [] ArrayZ;
	delete [] dBmArray;
//	delete [] xArray;
}