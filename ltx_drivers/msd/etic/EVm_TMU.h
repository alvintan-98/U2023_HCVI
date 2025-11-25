//
// Copyright (C) LTX Corporation, Westwood, MA 2005
//               ALL RIGHTS RESERVED
//
// Author: Katie Graham
// Module: EVm_TMU.h
// Created: August 19, 2005
// Description: Support for TMU.
//
// History:
//    8-19-2005  krg   Initial version
//

#ifndef EVM_TMU_H
#define EVM_TMU_H

#include <Pgid.hxx>
#include <Multi_Float.hxx>
#include <Multi_Boolean.hxx>
#include <EVm_Include.h> 
class TMU_CalValues;

//---------------------------------------------------------------------

// Calculated nominal settings for EVm_SetTMUCalpot()
#define TMP_BUFFERED_PATH_25V_NOM_TRIM     (169) 
#define TMP_BUFFERED_PATH_100V_NOM_TRIM    (173)

//---------------------------------------------------------------------

#define NUM_FX1TMUS  (4)

MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUResourceID(int chan));
MSD_FX1_ETIC_API(MSD_STATUS EVm_InitTMU());
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUTestPin(const EV_Pgid& test_pins));
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMURefPin(const EV_Pgid& ref_pins));
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUArmPin(const EV_Pgid& arm_pins));
MSD_FX1_ETIC_API(MSD_STATUS EVm_SelectTMUInput(MSD_TMU_DIAG_INPUT = MSD_TMU_PIN_INPUT));

//measurement functions
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUDutyCycleMeasure(const EV_Pgid& test_pins,MSD_TMU_EDGE edge,const unsigned periods));
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUFrequencyMeasure(const EV_Pgid& test_pins,MSD_TMU_EDGE edge,const unsigned periods,
                                                       const unsigned samples = 1 ));
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUPeriodMeasure(const EV_Pgid& test_pins ,MSD_TMU_EDGE edge, const unsigned periods, 
                                                        const unsigned samples = 1));
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUPulseWidthMeasure(const EV_Pgid& test_pins,MSD_TMU_EDGE start_edge,const unsigned samples = 1,
                                                         MSD_TMU_INPUT start_cmp = MSD_TMU_CMPHI_INPUT ,MSD_TMU_INPUT stop_cmp = MSD_TMU_CMPHI_INPUT ));
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUDelayMeasure(const EV_Pgid& test_pins, const EV_Pgid& reference_pins,MSD_TMU_EDGE start_edge,
                                                     MSD_TMU_EDGE stop_edge, const unsigned samples = 1,
                                                     MSD_TMU_INPUT start_cmp = MSD_TMU_CMPHI_INPUT ,
                                                     MSD_TMU_INPUT stop_cmp = MSD_TMU_CMPHI_INPUT , 
                                                     MSD_TMU_DIGITAL_DIRECTION start_dir = MSD_TMU_DIGITAL_RECEIVE ,
                                                     MSD_TMU_DIGITAL_DIRECTION stop_dir = MSD_TMU_DIGITAL_RECEIVE ));
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMURiseTimeMeasure(const EV_Pgid& test_pins,const unsigned samples = 1));
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUFallTimeMeasure(const EV_Pgid& test_pins,const unsigned samples = 1));
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUDigitizedMeasure(const EV_Pgid& test_pins, MSD_TMU_EDGE edge = MSD_TMU_RISING_EDGE, 
                                                       const unsigned events = 1, MSD_TMU_DIGITIZE dig_mode = MSD_TMU_ABSOLUTE ));
                                                       
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUArm( MSD_TMU_ARM arm_mode, const bool window_mode, MSD_TMU_EDGE edge = MSD_TMU_RISING_EDGE, const EV_Pgid& pin = TR_NULL_PIN,
                                           const float time_delay = 0.0, const unsigned event_delay = 0, std::string syncRef = std::string()));
                                           
                                           
MSD_FX1_ETIC_API(MSD_STATUS EVm_TMUStart());
MSD_FX1_ETIC_API(MSD_STATUS EVm_TMUStartRefClk());
MSD_FX1_ETIC_API(MSD_STATUS EVm_TMUWait(const float timeout = 2 ));
MSD_FX1_ETIC_API(MSD_STATUS EVm_TMUWaitms(const float timeout = 2, ev_multi_boolean* timeout_val = NULL));

MSD_FX1_ETIC_API(MSD_STATUS EVm_GetTMUMeasurements(const EV_Pgid& pin,ev_multi_float *measurements ,ev_multi_int32 *st0_ary = NULL   ,ev_multi_int32 *td0_ary = NULL ));
MSD_FX1_ETIC_API(MSD_STATUS EVm_MakeTMUAvgMeasurements(const EV_Pgid& pin));
MSD_FX1_ETIC_API(MSD_STATUS EVm_GetTMUSampleMeasurements(double* measurements_ptr[4], int sites[4], EV_Pgid pgids[4], int pin_indexes[4], double invalid_meas_value, int num_loops, int num_samples));
MSD_FX1_ETIC_API(MSD_STATUS EVm_GetTMUMeasResults(int chan, int *refchan, double *result, double *min,  double *max, double *stddev, double *avg));
MSD_FX1_ETIC_API(MSD_STATUS EVm_StoreTMUMeasResults(int chan, int refchan, float *measResult, int samples));
MSD_FX1_ETIC_API(MSD_STATUS EVm_StoreTMUMeasResults(int chan, int refchan, double *measResult, int samples));

MSD_FX1_ETIC_API(MSD_STATUS EVm_LoadLBLengths(double* LBLengths));  //[512]
MSD_FX1_ETIC_API(MSD_STATUS EVm_LoadTMUCalFactors(TMU_CalValues *calClass));
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUNominalCalFactors());

MSD_FX1_ETIC_API(MSD_STATUS EVm_ReadBoardInfo( char serial[4][64],  char rev[NUM_FX1TMUS][64],  char partnum[NUM_FX1TMUS][64],  char version[NUM_FX1TMUS][64])); 
            //assuming we can only have one tmu per crate  
MSD_FX1_ETIC_API(MSD_STATUS EVm_InstalledTMUs(bool *installedTMU));     //[4]

MSD_FX1_ETIC_API(MSD_STATUS EVm_GetTMUSamples(int *samples));
MSD_FX1_ETIC_API(MSD_STATUS EVm_GetTMUEvents(int *events));
MSD_FX1_ETIC_API(MSD_STATUS EVm_GetTMUEventsCaptured(const EV_Pgid& test_pins, int *events));
MSD_FX1_ETIC_API(MSD_STATUS EVm_GetTMUMeasType(MSD_TMU_MEASURE *meastype));
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUMuxMode(bool mux_mode));
 
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUClkDiv(int divider));

MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUDebugFlag     (bool    debug       ));
//end of internal functions

MSD_FX1_ETIC_API(bool       EVm_TMUHasLatestRev     ());


MSD_FX1_ETIC_API(MSD_STATUS EVm_ConnectTMUDirectPath            (const EV_Pgid& pgid, MSD_TMU_FILTER  filter,          float  minVolt,          float  maxVolt));
MSD_FX1_ETIC_API(MSD_STATUS EVm_ConnectTMUDirectPath            (const EV_Pgid& pgid, ev_multi_float  filter, ev_multi_float  minVolt, ev_multi_float  maxVolt));
MSD_FX1_ETIC_API(MSD_STATUS EVm_ConnectTMUBufferedPath          (const EV_Pgid& pgid, MSD_TMU_FILTER  filter,          float  minVolt,          float  maxVolt));
MSD_FX1_ETIC_API(MSD_STATUS EVm_ConnectTMUBufferedPath          (const EV_Pgid& pgid, ev_multi_float  filter, ev_multi_float  minVolt, ev_multi_float  maxVolt));
MSD_FX1_ETIC_API(MSD_STATUS EVm_DisconnectTMUPath               (const EV_Pgid& pgid));
MSD_FX1_ETIC_API(MSD_STATUS EVm_ConnectTMUDutPath               (const EV_Pgid& pgid));
MSD_FX1_ETIC_API(MSD_STATUS EVm_ConnectTMUCalBusPath            (const EV_Pgid& pgid));
MSD_FX1_ETIC_API(MSD_STATUS EVm_DisconnectTMUCalbusFromBackplane(const EV_Pgid& pgid));
MSD_FX1_ETIC_API(MSD_STATUS EVm_ConnectTMUCalbusToBackplane     (const EV_Pgid& pgid));
MSD_FX1_ETIC_API(MSD_STATUS EVm_ApplyTMUSignalLevels            (const EV_Pgid& pgid));
MSD_FX1_ETIC_API(MSD_STATUS EVm_ApplyTMUSignalLevels            (int chan, bool *anyPinsFound = 0));
MSD_FX1_ETIC_API(MSD_STATUS EVm_ApplyTMUTriggerLevels           (const EV_Pgid& pgid));
MSD_FX1_ETIC_API(MSD_STATUS EVm_ApplyTMUTriggerLevels           (int chan, bool *anyPinsFound = 0));
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUCalpot                    (const EV_Pgid& pgid, MSD_TMU_CAL_POT_REG calpot_reg, unsigned char value));
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUCalpot                    (int chan, MSD_TMU_CAL_POT_REG calpot_reg, unsigned char value));
MSD_FX1_ETIC_API(MSD_STATUS EVm_StartTMUSelfTestWaveform        (const EV_Pgid& pgid, MSD_TMU_CAL_AC_TEST_RANGE testRange, unsigned int period, unsigned int pulseWidth, unsigned int count = 0));
MSD_FX1_ETIC_API(MSD_STATUS EVm_StopTMUSelfTestWaveform         (const EV_Pgid& pgid));
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUStartStopSelect           (int chan, MSD_TMU_START_STOP_SELECT select));
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUVoh                       (const EV_Pgid& pgid,          float  voh));
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUVol                       (const EV_Pgid& pgid,          float  vol));
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUVohHyst                   (const EV_Pgid& pgid,          float  vohHyst));
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUVolHyst                   (const EV_Pgid& pgid,          float  volHyst));
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUVtrig                     (const EV_Pgid& pgid,          float  vtrig));
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetTMUVtrigHyst                 (const EV_Pgid& pgid,          float  vtrigHyst));
MSD_FX1_ETIC_API(MSD_STATUS EVm_ReadTMUComparatorState          (const EV_Pgid& pgid, ev_multi_int32&  state));
MSD_FX1_ETIC_API(MSD_STATUS EVm_TMUTriggerStatus                (const EV_Pgid& pgid, ev_multi_int32&  state));
MSD_FX1_ETIC_API(bool 	    EVm_IsTMUChan   			(int chan));
MSD_FX1_ETIC_API(bool 	    EVm_IsTMUSignal 			(int chan));
MSD_FX1_ETIC_API(bool  	    EVm_IsTMUTrigger			(int chan));

//MSD_FX1_ETIC_API(MSD_STATUS SetTMUPatternType                   (MSD_TMU_PATTERN_TYPE pat_type));
MSD_FX1_ETIC_API(int        MakeChannelIndex 			(int chan));

#endif // EVM_TMU_H
