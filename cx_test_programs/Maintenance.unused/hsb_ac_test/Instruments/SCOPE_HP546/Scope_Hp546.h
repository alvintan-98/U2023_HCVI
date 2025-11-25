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

BOOL Scope_Inventory(int gpibAddr);
int Init_Osciloscope (int gpibAddr);
BOOL Set_Channel_Osciloscope (int gpibAddr, 
							  int chan, 
							  float voltScale, 
							  float freqScale, 
							  float vertPosition,
							  float dcOffset, 
							  char coupling[3]);

BOOL Set_Channel_Trigger_Osciloscope (int gpibAddr, 
									  int chan, 
									  float trigLevel,
									  char slopeTrig[5], 
									  char coupling[3]);

float Set_Channel_Measure_Rise_or_Fall_Osciloscope(int gpibAddr, 
												   int chan, 
												   char FallRise[5],
												   float percentHI,
												   float percentLO);

float  Set_Channel_Measure_Amplitude_Osciloscope (int gpibAddr, int chan);

float  Set_Channel_Measure_Frequency_Osciloscope (int gpibAddr, 
												  int chan, 
												  float percentHI, 
												  float percentLO);

float  Set_Channel_Measure_Period_Osciloscope	 (int gpibAddr, 
												  int chan,
												  float percentHI,
												  float percentLO);

float  Set_Channel_Measure_PosEvShoot_Osciloscope(int gpibAddr, 
												  int chan,
												  float percentHI,
												  float percentLO);

float  Set_Channel_Measure_NoEvShoot_Osciloscope (int gpibAddr,
												   int chan,
												   float percentHI,
												   float percentLO);

float  Set_Channel_Measure_PWidth_Osciloscope	 (int gpibAddr,
												  int chan,
												  float percentHI,
												  float percentLO);

float  Set_Channel_Measure_NWidth_Osciloscope	 (int gpibAddr,
												  int chan,
												  float percentHI,
											      float percentLO);
/*
float  Set_Channel1_Measure_Frequency_Osciloscope (int gpibAddr);
float  Set_Channel1_Measure_Rise_Osciloscope	  (int gpibAddr);
float  Set_Channel1_Measure_Fall_Osciloscope	  (int gpibAddr);
float  Set_Channel1_Measure_Amplitude_Osciloscope (int gpibAddr);
float  Set_Channel1_Measure_PosEvShoot_Osciloscope(int gpibAddr);
float  Set_Channel1_Measure_NoEvShoot_Osciloscope (int gpibAddr);
float  Set_Channel1_Measure_PWidth_Osciloscope    (int gpibAddr);
float  Set_Channel1_Measure_NWidth_Osciloscope    (int gpibAddr);
float  Set_Channel1_Measure_Period_Osciloscope    (int gpibAddr);

float  Set_Channel4_Measure_Frequency_Osciloscope (int gpibAddr);
float  Set_Channel4_Measure_Rise_Osciloscope	  (int gpibAddr);
float  Set_Channel4_Measure_Fall_Osciloscope      (int gpibAddr);
float  Set_Channel4_Measure_Amplitude_Osciloscope (int gpibAddr);
float  Set_Channel4_Measure_PosEvShoot_Osciloscope(int gpibAddr);
float  Set_Channel4_Measure_NoEvShoot_Osciloscope (int gpibAddr);
float  Set_Channel4_Measure_PWidth_Osciloscope    (int gpibAddr);
float  Set_Channel4_Measure_NWidth_Osciloscope    (int gpibAddr);
float  Set_Channel4_Measure_Period_Osciloscope    (int gpibAddr);
*/
int Print_Channel1_thr_4_Measure_Frequency_Osciloscope (float Frequency_Meas,float Freq_Min1, float Freq_Max1);
int Print_Channel1_thr_4_Measure_Rise_Osciloscope (float Rise_Meas, char c[5]);
int Print_Channel1_thr_4_Measure_Amplitude_Osciloscope (float Ampl_Meas);
int Print_Channel1_thr_4_Measure_OverShoot_Osciloscope (float Over_Meas, char d[12]);
int Print_Channel1_thr_4_Measure_Width_Osciloscope (float Width_Meas, char g[10],float Width_Min_Limit , float Width_Max_Limit  );
int Print_Channel1_thr_4_Measure_Period_Osciloscope (float Period_Meas,float Freq_Min1, float Freq_Max1);




