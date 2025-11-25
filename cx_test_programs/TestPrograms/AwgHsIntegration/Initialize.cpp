// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "AwgHsIntegration.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

float wave1[AWGHS_MEM_SIZE], wave2[AWGHS_MEM_SIZE];

typedef enum
{
	WAVETYPE_SINUSOID,
	WAVETYPE_SQUARE,
	WAVETYPE_TRIANGLE
} WAVETYPE;

const float INC = 1.0f/16.0f;


void FillArray(WAVETYPE waveType)
{
	ULONG	i,j=0;
	float	value=INC,
			sign;
	for (i=0;i<AWGHS_MEM_SIZE;i++)
	{
		if (waveType ==WAVETYPE_SINUSOID)
		{
			wave1[i] = (float) sin(i*3.14159*2.0/1024.0);
			wave2[i] = (float) cos(i*3.14159*2.0/512.0);
		}
		else if (waveType ==WAVETYPE_SQUARE)
		{
			if (!(i%131072))
			{
				sign = (!(j%2))?-1.0f:1.0f;
				value = (1.0f - (j * INC)) * sign;
				j++;
			}
			wave1[i] = value;
			wave2[i] = value * -1.0f;
		}
	}
}

extern "C" TESTAPP_API void Initialize() 
{   //Test Program Start 
    // Start writing your test program here.
	int			i=0, j = AWGHS_CONN_NONE;
	BOOL		emulating=TRUE; 
	WAVETYPE	waveType=WAVETYPE_SINUSOID;

	if (tester->ParmExists("WaveType"))
		waveType = (WAVETYPE) tester->GetParmInt("WaveType");

	FillArray(waveType);
	
	if (tester->GParmExists("Emulating"))
		emulating = tester->GetGParmBool("Emulating");

	awghs->SetEmulating(emulating);
	awghs->BoardInit(GetSlot(),TRUE,FALSE);

}

