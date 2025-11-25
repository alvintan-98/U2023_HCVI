/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */


//#include <string>
//using namespace std;


#define    GPIB_LENGTH			   255  // default string length
#define    ANALYZER_GPIB_ADDRESS   18   // GPIB address of the NIST-traceable Spectrum Analyzer (E4401B)
#define    WRITE_DELAY			   10   // seconds time delay needed for SpecTrum Analyzer to stable 
#define	   READ_DELAY			   10

BOOL InstrumentResetGpib(int gpibAddr,float timeOut );
BOOL InstrumentWriteGpib(int gpibAddr, char* command, int bytes);
BOOL InstrumentReadGpib (int gpibAddr, char* readString, int maxLength);
BOOL InstrumentWaitGpib(int gpibAddr, float delay);
BOOL InstrumentResp(int gpibAddr, char *rd);
void InstrumentWaitmSec(float delay);
