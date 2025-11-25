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

#include <math.h>

const double TWO_PI = 8.0*atan(1.0);

static void CreateWaveform(float *w, UINT size, float a, float offset)
{
	int i;

	for (i=0;i<size;i++)
		w[i] = offset + a * sin(TWO_PI * (double) i / size);


}

static void WriteWaveforms(float *s, float *d, UINT size, float gain, float range, float offset)
{

	FILE *fp;

	fp = fopen("result.csv","w");
	fprintf(fp,"Gain,Range,Offset\n%.4f,%.4f,%.4f\nSource,Dest\n",gain,range,offset);
	for (int i=0;i<size;i++)
		fprintf(fp,"%.4f,%.4f\n",s[i],d[i]);

	fclose(fp);
}

extern "C" TESTAPP_API void TestAWG() 
{   // 
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

	float	*src,
			*dest,
			gain,
			range,
			offset;

	UINT	size = 1024;

	src = new float[size];
	dest = new float[size];
// Start writing your test function here.
	awg->BoardInit(6);

	CreateWaveform(src,size,1.85f,1.1f);

	awg->PreScaleWaveform(src,dest,size,&gain,&range,&offset,6,1,AWG_FILTER_BYPASS);
	WriteWaveforms(src, dest, size, gain, range, offset);


}

