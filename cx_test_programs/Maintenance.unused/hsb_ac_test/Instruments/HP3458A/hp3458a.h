
/*  = HP 3458A Multimeter====================================================  */

#ifndef __hp3458a_HEADER
#define __hp3458a_HEADER

#if defined(__cplusplus) || defined(__cplusplus__)
extern "C" {
#endif

/*  = CONSTANT DECLARATIONS =================================================  */
#define hp3458a_MAX_INSTR   10
#define hp3458a_MAX_CMD 80

/*  = GLOBAL FUNCTION DECLARATIONS ==========================================  */
void hp3458a_init (int address, int reset, int *modelNumber, int *instrumentID);
void hp3458a_autocal (int instrumentID, int calibrationType, double securityCode);
void hp3458a_self_test (int instrumentID);
void hp3458a_set_preset (int instrumentID, int type);
void hp3458a_local (int instrumentID);
void hp3458a_set_acband (int instrumentID, double lowFrequencyHz,
                         double highFrequencyHz);
void hp3458a_set_aper (int instrumentID, double aperture);
void hp3458a_set_nplc (int instrumentID, double powerLineCycles);
void hp3458a_set_ref_freq (int instrumentID, double ADRefFreq);
void hp3458a_set_auto (int instrumentID, int autorange, int autozero);
void hp3458a_set_beep (int instrumentID, int beep);
void hp3458a_set_disp (int instrumentID, int mode, char message[]);
void hp3458a_set_fsource (int instrumentID, int source);
void hp3458a_set_func (int instrumentID, int function, int autorange,
                       double maximumInput, double resolution);
void hp3458a_set_input (int instrumentID, int inputProtection, int ohmsComp,
                        int ratio, int fixedZ, int LPFilter, int RMSConversion);
void hp3458a_set_level (int instrumentID, double level, int coupling, int slope,
                        int syncSource, int syncMode);
void hp3458a_set_ndig (int instrumentID, int digits);
void hp3458a_set_res (int instrumentID, double resolution);
void hp3458a_set_buffer (int instrumentID, int inputBuffer, int triggerBuffer);
void hp3458a_read_data (int instrumentID, double *result);
void hp3458a_set_delay (int instrumentID, double delayTimes);
void hp3458a_set_extout (int instrumentID, int event, int polarity);
void hp3458a_set_math (int instrumentID, int mode, int mathOperationA,
                       int mathOperationB);
void hp3458a_set_reg (int instrumentID, int register, double number);
void hp3458a_read_reg (int instrumentID, int register, double *number);
void hp3458a_read_mcount (int instrumentID, int *memoryCount);
void hp3458a_set_mem (int instrumentID, int mode);
void hp3458a_set_nrdgs (int instrumentID, long count, int event);
void hp3458a_set_sweep (int instrumentID, double intervals, long numberofSamples);
void hp3458a_set_tarm (int instrumentID, int triggerArmEvent, long numberofArms);
void hp3458a_read_temp (int instrumentID, double *temperature);
void hp3458a_set_timer (int instrumentID, double times);
void hp3458a_set_trig (int instrumentID, int triggerEvent);
void hp3458a_close (int instrumentID);

bool hp3458a_read(int gpibAddr, char *, int);
bool hp3458a_write(int gpibAddr, char *, int);
bool hp3458a_reset(int gpibAddr, int);
bool hp3458a_preset(int gpibAddr, int);
bool hp3458a_inventory(int gpibAddr, char *);
bool hp3458a_set_to_measure_DC(int gpibAddr);
bool hp3458a_read_value(int gpibAddr, double *dvmValue);

//BOOL MeterMan3458WriteGpib(UINT box, char* command);
//BOOL MeterMan3458ReadGpib(UINT box, char* meterString, int maxLength);
//BOOL MeterManIsDevice(UINT box);
//STISTATUS MeterManRead (UINT box, char* command, int length);
/*  = GLOBAL VARIABLE DECLARATIONS ==========================================  */
/*   Global error variable for the instrument module   */
extern int hp3458a_err;

#if defined(__cplusplus) || defined(__cplusplus__)
}
#endif

/*****************************************************************************/
/*=== END INCLUDE FILE ======================================================*/
/*****************************************************************************/

#endif
