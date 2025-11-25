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


const LoadStruct WAVE_LIST[16] = 
{
	{"Steve",131072},
	{"Linda",131072},
	{"Tim",131072},
	{"Lauren",131072},
	{"Jeremy",131072},
	{"I",131072},
	{"Q",131072},
	{"Sine",131072},
	{"Cosine",131072},
	{"GSM",131072},
	{"CDMA",131072},
	{"Square",131072},
	{"Triangle",131072},
	{"Sawtooth",131072},
	{"Exponential",131072},
	{"TTL",131072}
};



extern "C" TESTAPP_API void LoadWaves() 
{   //Test Program Start 
    // Start writing your test program here.
	BOOL unload=FALSE;

	awghs->LoadWaveform(GetSlot(),AWGHS_CHAN_1,0,1024,wave1);
	awghs->LoadWaveform(GetSlot(),AWGHS_CHAN_2,0,1024,wave2);
	awghs->LoadWaveform(GetSlot(),AWGHS_CHAN_DUAL,0,1024,wave1,wave2);

	for (int i=0;i<16;i++)
	{
		awghs->LoadWaveName(GetSlot(),AWGHS_CHAN_1,WAVE_LIST[i].name,WAVE_LIST[i].length,&wave1[i*131072]);
		awghs->LoadWaveName(GetSlot(),AWGHS_CHAN_2,WAVE_LIST[(i+2)%16].name,WAVE_LIST[(i+2)%16].length,&wave2[((i+2)%16)*131072]);
	}

	if (tester->ParmExists("Unload"))
		unload = tester->GetParmBool("Unload");

	if (unload)
	{
		awghs->UnloadWaveName(GetSlot(),1,"Steve");
		awghs->UnloadAllWaveNames(GetSlot(),AWGHS_CHAN_1);
		awghs->UnloadAllWaveNames(GetSlot(),AWGHS_CHAN_2);
	}

}

