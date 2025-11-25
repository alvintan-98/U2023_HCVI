/*
 * Copyright (C) 2001 Credence Systems Corporation
 * All Rights Reserved.
 */

#include "JNIWaveform.h"
#include "JNIException.h"
#include "JNIDSP.h"


//
// This is a placeholder for a function that needs to be accessible from the
// JNI entry layer, but we don't have a good idea of what Java class it
// will be a native method for.
//


//
// Do things that need to get done at entry into the JNI layers
// for each JNI native method call...
//
void
EnterJNI(JNIEnv* jenv)
{
	// The DSP is not reentrant -- for us it is a critical region...
	EnterDspCriticalSection();

	// Clear the DSP error status...
	clr_error_status();

    // Clear the JNI error status.
    CJNIDSP::ClearDSPError();
}


//
// Do things that need to get done at exit from the JNI layers
// for each JNI native method call...
//
void
LeaveJNI(JNIEnv* jenv)
{
    // Release our ownership of the DSP critical region...
	LeaveDspCriticalSection();
}

//
// Do anything that needs to be done in the case where the JNI is re-entered
// indirectly through a Java client. That is, when the JNI layer calls back
// into Java, and the Java client calls into the JNI. The critical section
// that is entered in EnterJNI() by the original JNI call is still held,
// so it doesn't have to be obtained again.
//
void
ReenterJNI(JNIEnv* jenv)
{
    // Clear the DSP and JNI error statuses.
    clr_error_status();
    CJNIDSP::ClearDSPError();
}

