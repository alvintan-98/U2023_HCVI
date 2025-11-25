/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

typedef enum {
	 	INIT_TDS510A,	// Initialize the TDS510A thru GPIB control.
	 	CONFIG_DELAY,	// Configure the TDS510A to make a Channel 1 -> 2 delay measurement.
		MEAS_DELAY,		// Acquire from the TDS510A a delay measurement between Channels 1 & 2.
} SCOPE_MEASURE;

int InitTds510a(int GPIB_Address);
int ConfigTds510aForDelayMeas(int GPIB_Address, double dblVil, double dblVih, double dblTimeBase);
int ReConfigTds510aForDelayMeas(int GPIB_Address, double dblVil, double dblVih, int intRecordLength, double dblTimeBase);
int AcquireTds510aDelayMeas(int GPIB_Address, EDGE_TRANSITION edge, double delay_start, double delay_end, double *dblMeasDelay);



