// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include <math.h>

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void GenerateWVFile() 
{   //Test Program Start 
    // Start writing your test program here.


	FILE *op;
	double x,sinus,cosinus;
	short value[40];
	
	op = fopen("temp.wv","w+b");

	x=0.0;
	fprintf(op,"{TYPE: WV, 0}{CLOCK: 10e6}{FILTER: 2,5MHz}{WAVEFORM-83: 0,#");
	for (int i=0;i<40;i+=2)
	{
		sinus = ((64000.0 * (sin(x) + 1.0) / 2.0) + 768.0);
		cosinus = ((64000.0 * (cos(x) + 1.0) / 2.0) + 768.0);
		value[i] = (int) sinus;
		value [i+1] = (int) cosinus;
		x += (2.0 * 3.14159 / 20.0);
	}
	fwrite(value,40,sizeof(short),op);
	fprintf(op,"}");
	fclose(op);


}

