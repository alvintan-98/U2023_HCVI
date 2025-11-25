// JniServer.cpp : Defines the entry point for the DLL application.
//

#include "stdafx.h"
#include "Waveform.h"
#include "Dsp.h"
#include "Prim_Types.h"
#include "Dsp_Elem.h"
#include "Wav.h"
#include "Math.h"

#define DEF_X_UNITS "s"
#define DEF_Y_UNITS "V"

/*
void SetWaveform (
jobject    jwaveform, 
WAVEFORM & waveform);
*/

BOOL APIENTRY DllMain( HANDLE hModule, 
                       DWORD  ul_reason_for_call, 
                       LPVOID lpReserved
					 )
{
    return TRUE;
}

/*
 * Class:     Waveform
 * Method:    createSineWave
 * Signature: (IDIDDD)V
 * public native void createSineWave (
 * int     length,      // size of the waveform in data points 
 * double  sampleRate,  // distance between samples eg. 5.0 e-9 = 5nS 
 * int     numCycles,   // how many cycles should be generated 
 * double  phase,       // in radians 
 * double  amplitude,   // peak amplitude 
 * double  offset);     // dc of 
 */
JNIEXPORT void JNICALL Java_Waveform_createSineWave (
	JNIEnv * env, 
	jobject  thisObject, 
	jint     length, 
    jdouble  sampleRate, 
	jint     numCycles, 
	jdouble  phase, 
	jdouble  amplitude, 
	jdouble  offset)
{
	// Create the waveform using the DSP
	ERRORTYPE	 status;
	WAVEFORM   * wf;
	int		     i;
	const char * name = "New Sinewave";

	status = create_wf (length, RRECT, (char*)name, &wf);
	
	wave_scale(wf) = sampleRate;
	wf_set_x_units(wf, DEF_X_UNITS);
	wf_set_y_units(wf, DEF_Y_UNITS);
	
	for(i = 0; i < length; i++)
		_putnum ((arr_ptr (wf)), VALUE, i,
		amplitude * sin (phase + (i * numCycles * 2 * PI) / length) + offset);

	jclass   thisClass     = env->GetObjectClass (thisObject);	
	jfieldID w_aptr_id     = env->GetFieldID (thisClass, "w_aptr", "[D");
	jfieldID w_asize_id    = env->GetFieldID (thisClass, "w_asize", "I");
	jfieldID m_fullSize_id = env->GetFieldID (thisClass, "m_fullSize", "I");

	const int numElem  = 1;
	const int elemSize = sizeof (double);
	const int fullSize = numElem * elemSize * length;

	jdoubleArray newArray = env->NewDoubleArray (fullSize);
	
	double * _samples = env->GetDoubleArrayElements (newArray, NULL);
	
	memcpy (_samples, wf->w_aptr, fullSize);

	env->SetObjectField (thisObject, w_aptr_id, newArray);	
	env->SetIntField (thisObject, w_asize_id, jint(length));
	env->SetIntField (thisObject, m_fullSize_id, jint(fullSize));
	env->ReleaseDoubleArrayElements (newArray, _samples, 0);	
}


