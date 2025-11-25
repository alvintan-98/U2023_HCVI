/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#include "QBox_Module.h"
#include "Common_Module.h"
#include "C:\TestScape\AppsLib\MathUtilLib\mathConstants.h"

void Load_CDMA_IQ_JM(void);
void Get_array (char * file_name, int size, float *out_array);
void Reset_device(void);
void Power_down(void);

extern "C" TESTAPP_API void Setup_DAC_Digital(); 
void ViMeasureAverageCurrent(char * pinGroupName, int count,float sampleRate, double * results);
void ViMeasureAverageVoltage(char * pinGroupName, int count,float sampleRate, double * results);
void ViMeasureVoltage(char * pinGroupName, double * results);
void ViMeasureCurrent(char * pinGroupName, double * results);
void PinGroupDLog(char * limitName,char * pinGroupName, double * results);
void PinGroupDLogDiffLimits(char * limitName,char * pinGroupName, double * results);
void PinGroupDLogLimits(char * limitName,char * pinGroupName, double * results,double * loLimits,double * hiLimits, STI_UNITS *units);
void DdpPMUMeasurePinGroup(char * pinGroupName, double * results, float waitTime = 5e-3);

