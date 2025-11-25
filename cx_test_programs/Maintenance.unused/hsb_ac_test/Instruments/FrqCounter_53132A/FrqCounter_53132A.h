/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

extern float RISE1;
extern float FALL1;
extern float FREQUENCY1;
extern float AMPLITUDE1;
extern float OVERSHOOT1;
extern float POSWIDTH1;
extern float NEWIDTH1;
extern float PERIOD1;
// extern float FALL1;

int Init_Counter (int gpibAddrc);
float Set_Channel_Measure_Frequency_Counter		(int gpibAddrc, int chan);
BOOL  Set_Channel_Standard_Deviation_FreqCounter(int gpibAddrc, int chan, 
												 float *FreqMax,  float *FreqMin, 
												 float *FreqMean, float *FreqSdev);

