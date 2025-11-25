#include <stdio.h>
#ifndef UTL_RFFOCUSFREQ_H
#include "UTL_FocusFrequency.h"
#endif


UTLFocusFrequencySupport::UTLFocusFrequencyStruct *UTLFocusFrequencySupport::GetFocusFreqData(int index)
{
    UTL_FocusFrequencies *obj = UTL_FocusFrequencies::GetInstance();
    if (obj) {
        UTL_FocusFreqData *myData = obj->GetFocusFreqData(index);
        if (myData) {
            UTLFocusFrequencyStruct *myStruct = new UTLFocusFrequencyStruct(
                myData->GetMode(),
                myData->GetPort(),
                myData->GetOptionalPort(),
                myData->GetFrequency(),
				myData->GetStopFrequency(),
                myData->GetFrequencyStep(),
                myData->GetPower());
            return myStruct;
        }
    }
    return NULL;
}

// Record one line of data at a time, when recordingFlag is true
void UTLFocusFrequencySupport::AddFocusFreqData(const char *mode, unsigned short port, double freq, double power)
{    
    UTL_FocusFrequencies *obj = UTL_FocusFrequencies::GetInstance();
    if (obj) 
        obj->AddFocusFreqData(mode, port, freq, power);
    return;
}

void UTLFocusFrequencySupport::AddFocusFreqData(const char *mode, unsigned short port, unsigned short optionalPort, double freq, double power)
{
    UTL_FocusFrequencies *obj = UTL_FocusFrequencies::GetInstance();
    if (obj) 
        obj->AddFocusFreqData(mode, port, optionalPort, freq, power);
    return;

}


void UTLFocusFrequencySupport::AddFocusFreqData(const char *mode, unsigned short port, double freq, double optionalStopFreq, double power)
{
    UTL_FocusFrequencies *obj = UTL_FocusFrequencies::GetInstance();
    if (obj) 
        obj->AddFocusFreqData(mode, port, freq, optionalStopFreq, power);
    return;

}

void UTLFocusFrequencySupport::AddFocusFreqData(const char *mode, unsigned short port, unsigned short optionalPort, double freq, double optionalStopFreq, double power)
{
    UTL_FocusFrequencies *obj = UTL_FocusFrequencies::GetInstance();
    if (obj) 
        obj->AddFocusFreqData(mode, port, optionalPort, freq, optionalStopFreq, power);
    return;

}

void UTLFocusFrequencySupport::AddFocusFreqData(const char *mode, unsigned short port, unsigned short optionalPort, double freq, double optionalStopFreq, double optionalFreqStep, double power)
{
    UTL_FocusFrequencies *obj = UTL_FocusFrequencies::GetInstance();
    if (obj) 
        obj->AddFocusFreqData(mode, port, optionalPort, freq, optionalStopFreq, optionalFreqStep, power);
    return;

}

// Read focus frequency data from all FF files then sorted base on mode and return number of items
int UTLFocusFrequencySupport::ReadFocusFreqFiles(FFSortedMode mode, const char* default_file, bool ignoredPower, const char *fileName, const bool cleanupFirst)
{
    UTL_FocusFrequencies *obj = UTL_FocusFrequencies::GetInstance();
    if (obj) { 
        if (fileName && (*fileName != '\0')) 
            return obj->ReadFocusFreqFiles(mode, ignoredPower, fileName, cleanupFirst);
        else
            return obj->ReadFocusFreqFiles(mode, default_file, ignoredPower);
    }
    return 0;
}


// Debug Dump
void UTLFocusFrequencySupport::DebugDump(FILE *fp, int indent)
{
    UTL_FocusFrequencies *obj = UTL_FocusFrequencies::GetInstance();
    if (obj) 
        obj->DebugDump(fp, indent);
    return;

}
