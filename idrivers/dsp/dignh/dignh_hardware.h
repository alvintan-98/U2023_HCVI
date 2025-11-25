#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/********************************************
 * NightHawk DIG Physical driver
 * 2011-12-21 rnardi
 ******************************************/

#include "nh_dds.h"
#include "nh_dig_io.h"

#define DIG_BRICK_1 0
#define DIG_BRICK_2 1

// High Speed Digitizer Class, Inherits from IDriver Class
class  DIGNH_HARDWARE
{
public:

  DIGNH_HARDWARE();
  ~DIGNH_HARDWARE();

  unsigned ReadDIGNHRegister(unsigned reg);
#ifndef NO_STRAIGHT_IAPI
  // Establish analog input connection to ADC
  NH_IO_STATUS DefineWaveform     (unsigned int slot, unsigned int pin, const char *waveName, unsigned int startAddress, unsigned int numPoints, 
			       unsigned short loops = 1/*, unsigned short utpAverage = 1*/,bool sixteenBits = true);
//  bool      GetWaveform        (unsigned int slot, unsigned int pin, const char *waveName, DIGHSB_WAVEFORM &wave);
//  void DisableOverRangeWarning (unsigned int slot, unsigned int pin);// Disable Over Range Warning message from measurement

  // Load waveform data into memory
  // Floating point data is converted to ADC data and stored in memory
  // Used to fill memory with initial data.
  NH_IO_STATUS LoadWaveform (unsigned int slot, unsigned int pin, unsigned int startAddress, unsigned int numPoints, bool complex, float *waveChan1 = NULL, float *waveChan2 = NULL);
  
  NH_IO_STATUS DisconnectOffsetDacABus (unsigned int slot, unsigned int pin);
  NH_IO_STATUS ConnectOffsetDacABus    (unsigned int slot, unsigned int pin);
  
  void EnableOverRangeWarning  (unsigned int slot, unsigned int pin);// Enable Over Range Warning message from measurement
  
  
  // Set up measurement parameters for ReadWaveform()
  // Default parameters:  
  //   measureType == DIGHSB_TIME
  //   bin == 0 
  //   clockFreq == DIGHSB_DEFAULT_CLOCK_FREQ
  //   Clock Select is set to DIGHSB_CLKSEL_REF_DDS in this routine
  

  double    GetActualRange     (double voltRange);

  // Start digitizer sampling based on trigger event
  NH_IO_STATUS Start              (unsigned int slot, unsigned int pin, const char *waveName, bool triggered=false, bool singlestep=false, unsigned short utpAverage = 1, bool dualSync = false ,unsigned int points = 0, unsigned int loops = 0);

  // Start digitizer sampling based on trigger event
  NH_IO_STATUS Start              (unsigned int slot, unsigned int pin, const char *waveName1, unsigned short utpAverage1, const char *waveName2, 
			       unsigned short utpAverage2, bool triggered=false, bool singlestep=false, bool dualSync = false );

  
  
  // Get Timeout flag state
  bool GetTimeOutFlag  (unsigned int slot, unsigned int pin);
  // Set the nominal flag 
//  void SetCalType(unsigned int slot, unsigned int pin, DIGHSB_CAL_TYPE calType);
  
#endif

  // Set External System Clock Exclusively
  NH_IO_STATUS SetExternalClock (unsigned int slot);



  void AddHardware(int slot);
  // Test if board in "slot" is a DIGHSB
  bool      IsDigNh (unsigned int slot);
  
NH_IO_STATUS BoardInit (unsigned int slot, bool initFirmware);  
  // Board Init WITHOUT memory initialization
  NH_IO_STATUS BoardInit (unsigned int slot);
  
  NH_IO_STATUS ResetClock (unsigned int slot);
  
  bool SyncShadow	(unsigned int slot);
  bool IsThis (unsigned int slot);
 
  const char* GetTraceModule (void);
  const char* GetTraceId     (void);
  NH_IO_STATUS FPGARev (unsigned int slot, unsigned int FPGA, char* name, int* rev);
  NH_IO_STATUS DumpCal(unsigned int slot, const char *fileName, bool nominal);
  NH_IO_STATUS CpuTrigger(unsigned int slot, unsigned int pin);
private:
  NH_DDS * myDDS[MAX_DIGNH_BRICKS];
  //  ADC_9255 * myADC[MAX_DIGNH_BRICKS];
protected:
};
