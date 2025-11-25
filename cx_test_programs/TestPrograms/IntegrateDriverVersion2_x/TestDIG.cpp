// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define ARRAY_SIZE  1024
float waveArray[ARRAY_SIZE];

extern "C" TESTAPP_API void TestDIG() 
{   //Test Program Start 
    // Start writing your test program here.

	float value,
		  half;


	half = (float) ARRAY_SIZE/2;

	for (int i=0;i<ARRAY_SIZE;i++)
	{
		value = ((float)i-half)/half;
		waveArray[i] = value;
	}
	dig->LoadWaveform(7,1,0,1024,waveArray);
	dighs->LoadWaveform(7,1,0,1024,waveArray);

}

