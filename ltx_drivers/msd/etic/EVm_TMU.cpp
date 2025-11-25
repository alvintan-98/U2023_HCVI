// 
// Copyright (C) LTX Corporation, Westwood, MA 2005
//               ALL RIGHTS RESERVED
//
// Author: Katie Graham
// Module: EVm_TMU.cpp
// Created: August 19, 2005
// Description: Support for TMU.
//
// History:
//    05-19-2006 krg   created TMU_MASTER in shadow for read function
//    8-19-2005  krg   Initial version
//
#define _USE_MATH_DEFINES
#include <iostream>
#include <cmath>
#include <stdio.h>
#include <string>
#include <time.h> 
#include <EVm_WriteReg.h>
#include <EVm_ReadReg.h>
#include <EVm_Iterator.h>
#include <EVm_Trace.h>
#include <tm_globals.hxx>
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"

#include <FXInstrumentShadow.h>
#include <IDrivers.h>
#include <EVm_ChanMapImp.h>
#include <InitTester.h>
#include "UTLSyncRefSupport.h"


// calibration 
#include "include/VX6/TMU_CalValues.hxx"   
#include "msd/etic/EVm_TMU.h"

 
#define START_INPUT 0
#define STOP_INPUT  1
#define NUM_TMU_INPUTS 3

#define DEBUG_TDC_FIFO_EN  false 

#define TDC_RESOLUTION 0xAA
#define TDC_START_OFFSET 0x3E8
#define TDC_TREF 25e-9
#define TDC_REF_CLK_DIV 128
#define BURST_READ_EVENTS 50


#define WR_ENABLE0  0x1
#define WR_ENABLE1  0x2
#define WR_ENABLE2  0x4
#define WR_ENABLE3  0x8
#define WR_ENABLE4  0x10
#define WR_ENABLE5  0x20
#define WR_ENABLE6  0x40
#define WR_ENABLE7  0x80
#define WR_ENABLE8  0x100
#define WR_ENABLE9  0x200
#define WR_ENABLE10 0x400
#define WR_ENABLE11 0x800
#define WR_ENABLE12 0x1000
#define WR_ENABLE13 0x2000
#define WR_ENABLE14 0x4000
#define WR_ENABLE15 0x8000
#define WR_ENABLE16 0x10000
#define WR_ENABLE17 0x20000
#define WR_ENABLE18 0x40000
#define WR_ENABLE19 0x80000
#define WR_ENABLE20 0x100000
#define WR_ENABLE21 0x200000
#define WR_ENABLE22 0x400000
#define WR_ENABLE23 0x800000
#define WR_ENABLE24 0x1000000
#define WR_ENABLE25 0x2000000
#define WR_ENABLE26 0x4000000
#define WR_ENABLE27 0x8000000
#define WR_ENABLE28 0x10000000
#define WR_ENABLE29 0x20000000
#define WR_ENABLE30 0x40000000
#define WR_ENABLE31 0x80000000

#define BOARD_CONTROL_REGISTER	    0x000B
#define VIRTUAL_SLOT_REGISTER       0x000E
#define TMU_VIRTUAL_SLOT_REGISTER   0x004E

#define CAGE0 17
#define CAGE1 49
#define CAGE2 81
#define CAGE3 113

//pattern trigger define
#define CTC_TRIGGER_OFF     0x22
#define CTC_TRIGGER_ON      0x20

#define CTC_CLOCK_OFF       0x28
#define CTC_CLOCK_ON        0x20


#define FXTMU_DUT1  vFXTMU1_A
#define FXTMU_DUT12 vFXTMU4_TRIG

// Definitions for Filter_setting
#define TMP_FILTER_NONE          0x0
#define TMP_FILTER_100KHZ        0x1
#define TMP_FILTER_1MHZ          0x2
#define TMP_FILTER_10MHZ         0x3
// Definitions for Range_setting
#define TMP_PATH_NONE            0x00
#define TMP_PATH_DIRECT_2_8V     0x40
#define TMP_PATH_BUFFERED_100V   0x50
#define TMP_PATH_BUFFERED_25V    0x60
#define TMP_PATH_INDIRECT_2_8V   0x70


// Definitions for Input_sel
#define TMP_INPUT_OPEN           0x000
#define TMP_INPUT_DUT_AND_CALBUS 0x100
#define TMP_INPUT_DUT            0x200
#define TMP_INPUT_CALBUS         0x300

// Calbus field definitions
#define TMP_CAL_HI               0x2
#define TMP_CAL_LO               0x1

// Self test
#define TMP_WAV_MOD_LIMITED      0x0
#define TMP_WAV_MOD_FREE         0x1

#define TMP_MIN_BUFFERED_PATH_VOLTAGE        (-15.0)
#define TMP_MAX_BUFFERED_PATH_VOLTAGE        (100.0)

#define TMP_MIN_BUFFERED_PATH_25V_VOLTAGE    (-5.0)
#define TMP_MAX_BUFFERED_PATH_25V_VOLTAGE    (25.0)
#define TMP_BUFFERED_PATH_25V_RANGE          (TMP_MAX_BUFFERED_PATH_25V_VOLTAGE-TMP_MIN_BUFFERED_PATH_25V_VOLTAGE)
#define TMP_BUFFERED_PATH_25V_OFFSET         (-10.16573) // Calculated values
#define TMP_BUFFERED_PATH_25V_ATTENUATION    (154.9881E-3)
 
#define TMP_MIN_BUFFERED_PATH_100V_VOLTAGE   (-15.0)
#define TMP_MAX_BUFFERED_PATH_100V_VOLTAGE   (100.0)
#define TMP_BUFFERED_PATH_100V_RANGE         (TMP_MAX_BUFFERED_PATH_100V_VOLTAGE-TMP_MIN_BUFFERED_PATH_100V_VOLTAGE)
#define TMP_BUFFERED_PATH_100V_OFFSET        (-42.5) // Calculated value
#define TMP_BUFFERED_PATH_100V_ATTENUATION   (44.23827E-3)

#define TMP_MIN_DIRECT_PATH_VOLTAGE          (-2.5)
#define TMP_MAX_DIRECT_PATH_VOLTAGE          (2.5)
#define TMP_DIRECT_PATH_RANGE                (TMP_MAX_DIRECT_PATH_VOLTAGE-TMP_MIN_DIRECT_PATH_VOLTAGE)


#define TMP_DEFAULT_MIN_VOLTAGE        0.0
#define TMP_DEFAULT_MAX_VOLTAGE        0.0

#define TMP_MIN_VOH                    -15.0
#define TMP_MAX_VOH                    100.0
#define TMP_MIN_VOH_HYST               0.0
#define TMP_MAX_VOH_HYST               258.0E-3
#define TMP_MIN_VOL                    TMP_MIN_VOH
#define TMP_MAX_VOL                    TMP_MAX_VOH
#define TMP_MIN_VOL_HYST               TMP_MIN_VOH_HYST
#define TMP_MAX_VOL_HYST               TMP_MAX_VOH_HYST
#define TMP_MIN_VTRIG                  TMP_MIN_VOH
#define TMP_MAX_VTRIG                  TMP_MAX_VOH
#define TMP_MIN_VTRIG_HYST             TMP_MIN_VOH_HYST
#define TMP_MAX_VTRIG_HYST             TMP_MAX_VOH_HYST

#define TMP_VREF                       2.5
#define TMP_PAD_FACTOR                 710.29E-3
#define TMP_LEVEL_DAC_BITS             12
#define TMP_LEVEL_DAC_CODES            (1<<TMP_LEVEL_DAC_BITS)
#define TMP_HYST_DAC_BITS              12
#define TMP_HYST_DAC_CODES             (1<<TMP_HYST_DAC_BITS)
#define TMP_LEVEL_DAC_DELAY            15      // in uS
#define TMP_MIN_USER_HYSTERESIS        1.0E-3  // in Volts
#define TMP_MIN_HYSTERESIS             27.5E-6 // in Volts
#define TMP_RELAY_DELAY                50      // in uS for serial driver
#define TMP_SELF_TEST_PERIOD           30.0E-9 // in seconds
#define TMP_SELF_TEST_HIGH_VOLTAGE     5.0     // in Volts
#define TMP_BOARD_RESET_DELAY          3000000 // in uS

#define TMP_MAX_25V_HYST               500.0E-3// in Volts
#define TMP_MAX_100V_HYST              2.0     // in Volts 
#define TMP_MAX_DIRECT_PATH_HYST       100.0E-3// in Volts   

#define TMP_MAX_SYNCBUS_LINE      8

#define TMP_NOMINAL_LEVEL_GAIN    1.0
#define TMP_NOMINAL_LEVEL_OFFSET  0.0
#define TMP_NOMINAL_HYST_GAIN    1.0
#define TMP_NOMINAL_CAL_VALUE  0.0

#define MAX_DIGITAL_PIN_NUM 2048
#define MAX_HD_DIGITAL_PINS 1024
#define MAX_FX1_DIGITAL_PINS 512


double loadBoardLengths[MAX_HD_DIGITAL_PINS];
void CopyPgidToPersistent(const EV_Pgid& from, MSD_TMU_PINTYPE pin_type);
MSD_STATUS SetMeasurementReg(MSD_TMU_MEASURE measureType, float timeDelay, 
                             unsigned eventDelay, bool windowMode,
                             unsigned samples, bool  mux_mode, unsigned events , unsigned periods, EV_Pgid pin );
void SetControlReg(MSD_TMU_ARM ArmMode, MSD_TMU_EDGE ArmEdge, MSD_TMU_EDGE StartEdge,MSD_TMU_EDGE StopEdge,
                   MSD_TMU_MEASURE measureType,MSD_TMU_INPUT stcmp,MSD_TMU_INPUT spcmp, EV_Pgid pin,
                   bool *isDigitalPin, int idx);
void SetTDC(bool single_shot,  EV_Pgid pin);
void SetPECReg(MSD_TMU_MEASURE measureType);
float  GetMeasurementRmode(MSD_STATUS* sts, const EV_Pgid& pgid, bool burstRead, int sampleIdx,ULONG* dataArray);
double GetMeasurementRmodeDouble(MSD_STATUS* sts, const EV_Pgid& pgid, bool burstRead, int sampleIdx,ULONG* dataArray);
MSD_STATUS EVm_InstalledTMUs(bool installedTMU[NUM_FX1TMUS]);
void InitializeAllTMUs();
MSD_STATUS TMUDoBurstRead(UINT slot, ULONG numPoints, ULONG* dataArray);
static MSD_STATUS EVm_GetTMUChan(int chan, int *tmu_chan);
bool IsValidTmuPin(const EV_Pgid&  test_pins, bool afePin = false);
MSD_STATUS SetupAnalogFrontEnd();
MSD_STATUS ApplyTMULevels();
MSD_STATUS GetTMUisDigitalArray(bool *masterArray, const EV_Pgid& test_pgid, const EV_Pgid& ref_pgid, bool *isDigitalPin);
void Check_DCM();

// These global variables replace the enumerated resource names in Unison
// systems.  The API EVm_SetResourceID is called to give them the runtime value
// they need to work.  The initialized values are the same as the constants.

int vFXTMU1_A    = FXTMU1_A;
int vFXTMU1_B    = FXTMU1_B;
int vFXTMU1_TRIG = FXTMU1_TRIG;
int vFXTMU2_A    = FXTMU2_A;
int vFXTMU2_B    = FXTMU2_B;
int vFXTMU2_TRIG = FXTMU2_TRIG;
int vFXTMU3_A    = FXTMU3_A;
int vFXTMU3_B    = FXTMU3_B;
int vFXTMU3_TRIG = FXTMU3_TRIG;
int vFXTMU4_A    = FXTMU4_A;
int vFXTMU4_B    = FXTMU4_B;
int vFXTMU4_TRIG = FXTMU4_TRIG;


bool IsCrate0 (int chan)
    {
    if((0 <= chan && 128 > chan) || vFXTMU1_A == chan  || vFXTMU1_B == chan || vFXTMU1_TRIG == chan)
        return true;
    else if(512 <= chan && 640 > chan)  //added for HD cards
        return true;        
    else 
        return false;
    }

bool IsCrate1 (int chan)
    {
    if(( 128 <= chan  &&  256 > chan)|| vFXTMU2_A == chan  || vFXTMU2_B == chan || vFXTMU2_TRIG == chan)
        return true;
    else if(640 <= chan && 768 > chan )  //added for HD cards
        return true;    
    else 
        return false;
    }

bool IsCrate2 (int chan)
    {
    if((256 <= chan   && 384 > chan ) || vFXTMU3_A == chan  || vFXTMU3_B == chan || vFXTMU3_TRIG == chan)
        return true;
    else if(768 <= chan && 896 > chan)  //added for HD cards
        return true;    
    else 
        return false;
    }

bool IsCrate3 (int chan)
    {
    if(( 384 <= chan &&  512 > chan ) || vFXTMU4_A == chan  || vFXTMU4_B == chan || vFXTMU4_TRIG == chan)
        return true;
    else if(896 <= chan && 1024 > chan)  //added for HD cards
        return true;    
    else 
        return false;
}

int ReturnCrate (int chan)
    {
    if (IsCrate0(chan))
        return 0;
    if (IsCrate1(chan))
        return 1;
    if (IsCrate2(chan))
        return 2;
    if (IsCrate3(chan))
        return 3;
    return -1;
    }

int GetChanForSlot (int slot)
{
    const int slotsPerCrate = 32;
    const int tchansPerCrate = 128;
    const int firstTesterChannelPerSlot[] = {
        -1,  -1,  -1,  -1,  -1,  -1,  -1,  -1, -1,  -1,  -1,  -1,  96,  64,  32,   0,
        -1,  16,  48,  80, 112,  -1,  -1,  -1, -1,  -1,  -1,  -1,  -1,  -1,  -1,  -1,
    };
    slot -= 1;                        // slots are 1-referenced
    int index = slot % slotsPerCrate; // slot number within the crate
    return (firstTesterChannelPerSlot[index] + tchansPerCrate * ((slot) / slotsPerCrate));
}

bool IsDigitalPin (int chan)
{
    if ((chan < vFXTMU1_A) || (chan > vFXTMU4_TRIG)) {
      // If it's not a TMU direct path pin, then it is a digital pin.
      return true;
    }
    return false;
}

struct TMU_multiTMU
{
    //public:
    bool                    installedTMU[NUM_FX1TMUS] ;
    bool                    MASTER0;
    bool                    MASTER2;    
    bool                    MASTER4;
    bool                    MASTER2MX;
    bool                    master_has_pins[NUM_FX1TMUS], master_arr_dir[NUM_FX1TMUS];
    SYS_TYPE                thisSystem;
    bool                    isEmulating;
    int                     start_pin_arr[NUM_FX1TMUS] ,  stop_pin_arr[NUM_FX1TMUS] , trig_pin_arr[NUM_FX1TMUS] ,master_arr[NUM_FX1TMUS], master_arr_sp[NUM_FX1TMUS],  master_arr_tr[NUM_FX1TMUS];
    int num_start_pins, num_trig_pins, num_stop_pins;
    TMU_multiTMU() 
        { 
        init(); 
        };
    
    
//**********************************************************************************
//   The init function populates the structure with the number of TMUs in the system  
//**********************************************************************************

void init()
    {
    thisSystem = StiIDriver::GetSysType();
    isEmulating = StiIDriver::IsEmulating();
    
    MASTER0 = false;
    MASTER2 = false;
    MASTER4 = false;
    MASTER2MX = false;
    
    
    
    for( int i = 0; i < NUM_FX1TMUS ; i++)
        {
        start_pin_arr[i] = -1;
        stop_pin_arr[i]  = -1;
        trig_pin_arr[i]  = -1;
        master_arr[i]    = -1;
        master_arr_sp[i] = -1;
        master_arr_tr[i] = -1;
        master_has_pins[i] = false;
        master_arr_dir[i]  = false;  //this master has a direct pin
        }
    FXInstrumentShadow& shadow = fx_inst_shadow();
    bool debug_flag  =   shadow.System().GetTMUDebugFlag();
    int num_tmus = 0;
    
    EVm_InstalledTMUs(installedTMU);

    if(SYS_MX == thisSystem)
        {
        if ( true == installedTMU[1] && true == installedTMU[0]) 
            {
            MASTER2MX = true;
            shadow.System().SetTMUMasterType(MSD_TMU_MASTER2MX);
            num_tmus= 2;
            }
        else
            {
            MASTER0 = true;
            shadow.System().SetTMUMasterType(MSD_TMU_MASTER0);
            num_tmus= 1;
            } 
        }
    
    else if (true == installedTMU[3] &&  true == installedTMU[2] && true == installedTMU[1] && true == installedTMU[0])  
        {
        MASTER4 = true;
        shadow.System().SetTMUMasterType(MSD_TMU_MASTER4);
        num_tmus = 4;
        }
    else  if (true == installedTMU[2]  &&  true == installedTMU[0] )
        {
        MASTER2 = true;
        shadow.System().SetTMUMasterType(MSD_TMU_MASTER2);
        num_tmus= 2;
        }
    else  if (true == installedTMU[1]  &&  true == installedTMU[0] )
        {
        MASTER2MX = true;
        shadow.System().SetTMUMasterType(MSD_TMU_MASTER2MX);
        num_tmus= 2;
        }
    else if (true == installedTMU[0] )
        { 
        MASTER0 = true;
        shadow.System().SetTMUMasterType(MSD_TMU_MASTER0);
        num_tmus= 1;
        }  
    else
        if(!isEmulating)
            TraceError ("No TMU Available, please check tester config.(EVm_TMU).");                
    }
    
    
//******************************************************************************
//   The check_config function loops through the pins and checks to see if the all 
//   measurements can be performed in parrallel otherwise the user needs to 
//   do a  site loop in candence.
//******************************************************************************
MSD_STATUS check_config( const EV_Pgid& start_pgid , const EV_Pgid& stop_pgid , const EV_Pgid& trig_pgid, MSD_TMU_MEASURE meas_type )
    {
    EV_Pgid                  start_Pin, stop_Pin, trig_Pin;
    int                      site;
    ev_SiteInfo              sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator          sIter(sites);
    int                      start_tchan ,  stop_tchan ,  trig_tchan;
    MsdPinIterator           start_PinLoop(start_pgid);
    MsdPinIterator           stop_PinLoop(stop_pgid);
    MsdPinIterator           trig_PinLoop(trig_pgid);
    FXInstrumentShadow& shadow   = fx_inst_shadow();
    bool debug_flag              =   shadow.System().GetTMUDebugFlag();
    MSD_TMU_ARM arm_mode         =  shadow.System().GetTMUArmMode();
    UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();

    num_start_pins=0;
    num_stop_pins=0;
    num_trig_pins=0;
    
    int tr_ct_chan[NUM_FX1TMUS] = {-1, -1, -1, -1};
    if(arm_mode == MSD_TMU_ARM_ON_PATTERN_TRIGGER)
        {
        shadow.System().GetTMUMSDIPatternTrig(tr_ct_chan);//if its a MSDI pattern trigger then we read a different ArmPin                
        }
    
    int trig_pin_idx = 0;
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        {   
        if(start_pgid.Valid())
            {
            for (start_Pin = start_PinLoop.Start(); !start_PinLoop.Done(); start_Pin = start_PinLoop.Next())
                {                 
                int start_tchan =  start_Pin.GetTCResource (site);

                //FXHS instrument resource type is EVc_HighSpeedPin
                //FX1, FX2 and FXHV types are EVc_LogicPin
                int leg_res_type = mgr->GetLegacyResourceType(start_tchan);
                if ((leg_res_type == EVc_LogicPin) || (leg_res_type == EVc_HighSpeedPin)) //if digital pin
                {
                	start_tchan =  start_Pin.GetTCNum(site);
                }

                if(int(start_tchan) == -1) continue;
                if(num_start_pins< 4)
                    {
                    start_pin_arr[num_start_pins] = start_tchan;
                    num_start_pins++;
                    }
                else
                    return   MSD_BAD_ARRAY_SIZE;
                if(debug_flag) printf("test pins = %d \n"  ,  start_tchan);
                if(debug_flag) printf("start_pin_arr[%d] = %d \n" , num_start_pins, start_tchan);
                }   //pinloop
            }//startpin valid
        else 
            {
            if(debug_flag)printf(" start is not valid \n");
            }
        
        if(stop_pgid.Valid())
            {
            
            for (stop_Pin = stop_PinLoop.Start(); !stop_PinLoop.Done(); stop_Pin = stop_PinLoop.Next())
                {                 
                int stop_tchan =  stop_Pin.GetTCResource (site);

                int leg_res_type = mgr->GetLegacyResourceType(stop_tchan);
                if ((leg_res_type == EVc_LogicPin) || (leg_res_type == EVc_HighSpeedPin))
                {
                	stop_tchan =  stop_Pin.GetTCNum(site);
                }

                if(int(stop_tchan) == -1) continue;
                if(num_stop_pins < 4)
                    {
                    stop_pin_arr[num_stop_pins] = stop_tchan;
                    num_stop_pins++;
                    }
                else 
                    return   MSD_BAD_ARRAY_SIZE;
                
                if(debug_flag) printf("ref pins = %d \n"  ,  stop_tchan);
                if(debug_flag) printf("stop_pin_arr[%d] = %d \n" , num_start_pins,stop_tchan );
                }   //pinloop 
            }//if stop pin valid
        else 
            {
            if(debug_flag)printf(" stop is not valid \n");
            }
        
        //code to access the MSDI stored pins:
        if(arm_mode == MSD_TMU_ARM_ON_PATTERN_TRIGGER)
            {
            int trig_tchan =  tr_ct_chan [trig_pin_idx];  //accessing the stored trigger pins
            if(int(trig_tchan) == -1) continue;
            if(num_trig_pins < 4)
                {
                trig_pin_arr[num_trig_pins] = trig_tchan;
                num_trig_pins++;
                trig_pin_idx++;
                }
            else
                {
                printf("The number of trigger pins exceeds the number of TMUs available\n" );
                return   MSD_BAD_ARRAY_SIZE;
                }
            if(debug_flag) printf("arm pins = %d \n"  ,  trig_tchan);
            if(debug_flag) printf("trig_pin_arr[%d] = %d \n" ,num_start_pins, trig_tchan);
            }
        else
            {
            if(trig_pgid.Valid()  &&(arm_mode != MSD_TMU_ARM_IMMEDIATELY)  || (arm_mode == MSD_TMU_ARM_ON_PATTERN_TRIGGER))
                {
                
                //if( arm_mode == MSD_TMU_ARM_IMMEDIATELY)printf("This arm mode should never be immediate %d \n", arm_mode);
                for (trig_Pin = trig_PinLoop.Start(); !trig_PinLoop.Done(); trig_Pin = trig_PinLoop.Next())
                    {                 
                    int trig_tchan =  trig_Pin.GetTCResource (site);

                    int leg_res_type = mgr->GetLegacyResourceType(trig_tchan);
                    if ((leg_res_type == EVc_LogicPin) || (leg_res_type == EVc_HighSpeedPin))
                    {
                    	trig_tchan =  trig_Pin.GetTCNum(site);
                    }

                    if(int(trig_tchan) == -1) continue;
                    if(num_trig_pins < 4)
                        {
                        trig_pin_arr[num_trig_pins] = trig_tchan;
                        num_trig_pins++;
                        }
                    else
                        {
                        printf("The number of trigger pins exceeds the number of TMUs available\n" );
                        return   MSD_BAD_ARRAY_SIZE;
                        }
                    if(debug_flag) printf("arm pins = %d \n"  ,  trig_tchan);
                    if(debug_flag) printf("trig_pin_arr[%d] = %d \n" ,num_start_pins, trig_tchan);
                    }     //pinloop
                
                }//trig pin valid
            else 
                if(debug_flag)printf(" trig is not valid \n");
            }//else
        
        }//siteloop
    
    
    if(arm_mode == MSD_TMU_ARM_ON_PATTERN_TRIGGER)
        {
        shadow.System().GetTMUMSDIPatternTrig(tr_ct_chan);//if its a MSDI pattern trigger then we read a different ArmPin
        }
    
    //Error checking if number of pins passed in exceed the number of TMU to make the measurement:
    if(MASTER0)
        {
        if(start_pgid.NumPins() > 1 || stop_pgid.NumPins() > 1 || trig_pgid.NumPins() > 1)
            {
            TraceError ("Number of  pins greater than number of TMU's available (EVm_TMU).");
            return   MSD_ERROR;
            }
        }
    if(MASTER2)
        {
        if(start_pgid.NumPins() > 2 || stop_pgid.NumPins() > 2 || trig_pgid.NumPins() > 2)
            {
            TraceError ("Number of  pins greater than number of TMU's available (EVm_TMU).");
            return   MSD_ERROR;
            }
        }
    if(MASTER4)
        {
        if(start_pgid.NumPins() > 4 || stop_pgid.NumPins() > 4 || trig_pgid.NumPins() > 4)
            {
            TraceError ("Number of  pins greater than number of TMU's available (EVm_TMU).");
            return   MSD_ERROR;
            }
        }
    if(MASTER2MX)
        {
        if(start_pgid.NumPins() > 2 || stop_pgid.NumPins() > 2 || trig_pgid.NumPins() > 2)
            {
            TraceError ("Number of  pins greater than number of TMU's available (EVm_TMU).");
            return   MSD_ERROR;
            }
        }
    
    if(MSD_TMU_DELAY_MEASURE == meas_type )
        {
        if (stop_pgid.NumPins() != start_pgid.NumPins())
            {
            TraceError ("Number of reference pins must equal the number of test_pins when in MultiSite mode (EVm_TMU).");
            }   //if j!=k
        }     //measure type
    
    //build table based on # of pins passed in               
    if(MASTER0)
        {   
        if (false == master_has_pins[0])
            {
            master_has_pins[0] = true;
            master_arr[0] = start_pin_arr[0];
            if(MSD_TMU_DELAY_MEASURE == meas_type ) master_arr_sp[0] = stop_pin_arr[0];
            master_arr_tr[0] = trig_pin_arr[0];
            }
        else
            {
            TraceError ("1) No TMU MASTER available to make the measurement. (EVm_TMU).");
            return   MSD_ERROR;
            }  //else not master 0
        }
    
    if(MASTER2)
        {  
        for(int i = 0 ; i < num_start_pins; i ++)
            {
            if(trig_pgid.Valid() && arm_mode != MSD_TMU_ARM_IMMEDIATELY || (arm_mode == MSD_TMU_ARM_ON_PATTERN_TRIGGER))
                {
                
                if(MSD_TMU_DELAY_MEASURE == meas_type )
                    {
                    //pin resides in either crate 2 or crate 3  or it is a direct channel of crate 2
                    if( ( IsCrate2(stop_pin_arr[i] ) &&  IsCrate2(start_pin_arr[i]) &&  IsCrate2(trig_pin_arr[i] )) ||
                        ( IsCrate3(stop_pin_arr[i] ) &&  IsCrate3(start_pin_arr[i]) &&  IsCrate3(trig_pin_arr[i] ) &&
                          IsDigitalPin (stop_pin_arr[i] ) && IsDigitalPin (start_pin_arr[i])  && IsDigitalPin (trig_pin_arr[i])))
                        {
                        if (false == master_has_pins[2])
                            { 
                            master_has_pins[2] = true;
                            master_arr[2] = start_pin_arr[i];
                            master_arr_sp[2] = stop_pin_arr[i];
                            master_arr_tr[2] = trig_pin_arr[i];
                            }
                        else
                            {
                            //if they are digital pins  we can do the measurement in crate 0
                            if (false == master_has_pins[0] && IsDigitalPin (stop_pin_arr[i]) 
                                && IsDigitalPin (start_pin_arr[i])  && IsDigitalPin (trig_pin_arr[i]) )
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];
                                master_arr_sp[0] = stop_pin_arr[i];
                                }
                            else
                                {
                                TraceError ("2) No TMU MASTER available to make the measurement.  (EVm_TMU).");
                                return   MSD_ERROR;
                                }  //else not master 0
                            }    //else not master 1
                        }         //if cage 2&3  pins
                    
                    //if digital pin resides in either crate 0 or crate 1  or it is a direct channel of crate 0
                    else if( ( IsCrate0(stop_pin_arr[i]) && IsCrate0(start_pin_arr[i])  && IsCrate0(trig_pin_arr[i])) ||
                             ( IsCrate1(stop_pin_arr[i]) && IsCrate1(start_pin_arr[i]) && IsCrate1(trig_pin_arr[i]) &&
                               IsDigitalPin (stop_pin_arr[i]) && IsDigitalPin (start_pin_arr[i])  && IsDigitalPin (trig_pin_arr[i])))
                        
                        {
                        if ((false == master_has_pins[0] ) )
                            {
                            master_has_pins[0] = true;
                            master_arr[0] = start_pin_arr[i];
                            master_arr_sp[0] = stop_pin_arr[i];
                            master_arr_tr[0] = trig_pin_arr[i];
                            }
                        else
                            {
                            TraceError ("3) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            }  //else not master 0
                        }         //if cage 1   pins
                    
                    else //its a cross cage measurement default to Master0
                        {
                        //we can default to master 0 if its a digital pin or direct from crate 0
                        
                        if ((false == master_has_pins[0] ) && (IsDigitalPin (stop_pin_arr[i]) || IsCrate0(stop_pin_arr[i]) )&& 
                            (IsDigitalPin(start_pin_arr[i]) || IsCrate0(start_pin_arr[i])) && (IsDigitalPin (trig_pin_arr[i]) || IsCrate0(trig_pin_arr[i])  )  )
                            
                            {                      
                            master_has_pins[0] = true;
                            shadow.System().SetTMUMasterType(MSD_TMU_MASTER0);  //change system to a MASTER0 System
                            MASTER0 = true;
                            master_arr[0] = start_pin_arr[i];
                            master_arr_sp[0] = stop_pin_arr[i];
                            MASTER2 =false;
                            }
                        else
                            {
                            TraceError ("4) No TMU MASTER available to make the measurement.  (EVm_TMU).");
                            return   MSD_ERROR;
                            
                            }  //else not master 0
                        }//default
                    
                    }   //if delay measure
                else
                    { 
                    //pin resides in either crate 2 or crate 3  or it is a direct channel of crate 2
                    if( ( IsCrate2(start_pin_arr[i] )  &&  IsCrate2(trig_pin_arr[i] )) ||
                        ( IsCrate3(start_pin_arr[i] ) &&  IsCrate3(trig_pin_arr[i] ) &&    
                          IsDigitalPin (start_pin_arr[i])  && IsDigitalPin (trig_pin_arr[i])))
                        {
                        if (false == master_has_pins[2])
                            { 
                            master_has_pins[2] = true;
                            master_arr[2] = start_pin_arr[i];  
                            master_arr_tr[2] = trig_pin_arr[i];
                            }
                        else
                            {   //if they are digital pins we can do the measurements in crate 0
                            if (false == master_has_pins[0] && IsDigitalPin (start_pin_arr[i]) && IsDigitalPin (trig_pin_arr[i]) )
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];                                                        
                                }
                            else
                                {
                                TraceError ("5) No TMU MASTER available to make the measurement. (EVm_TMU).");
                                return   MSD_ERROR;
                                }  //else not master 0
                            }    //else not master 1
                        }         //if cage 1   pins
                    //pin resides in either crate 1 or crate 0  or it is a direct channel of crate 0
                    else if( (IsCrate0(start_pin_arr[i] )  &&  IsCrate0(trig_pin_arr[i] ) ) || 
                             (  IsCrate1(start_pin_arr[i] )  &&  IsCrate1(trig_pin_arr[i] )  && 
                                IsDigitalPin (start_pin_arr[i])   &&  IsDigitalPin (trig_pin_arr[i])))
                        {
                        if (false == master_has_pins[0])
                            { 
                            master_has_pins[0] = true;
                            master_arr[0] = start_pin_arr[i];
                            master_arr_tr[0] = trig_pin_arr[i];
                            }
                        else
                            {
                            TraceError ("6) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            }  //else not master 0
                        }         //if cage 1   pins
                    
                    else //its a cross cage measurement default to Master0
                        {
                        if (false == master_has_pins[0] && ( (IsDigitalPin (start_pin_arr[i]) || IsCrate0(start_pin_arr[i]) )  
                                                             &&  (IsDigitalPin (trig_pin_arr[i]) || IsCrate0(trig_pin_arr[i]) ) ))
                            {
                            master_has_pins[0] = true;
                            shadow.System().SetTMUMasterType(MSD_TMU_MASTER0);
                            MASTER0 = true;
                            master_arr[0] = start_pin_arr[i];
                            MASTER2 = false;
                            }
                        else
                            {
                            TraceError ("7) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            
                            }  //else not master 0
                        }//default
                    }  //end else delay measure trig still vaild
                }   //trig pin valid    
            
            
            else
                { 
                if(MSD_TMU_DELAY_MEASURE == meas_type )
                    {   
                    if(( IsCrate2(start_pin_arr[i] )  &&  IsCrate2(stop_pin_arr[i] )) ||
                       ( IsCrate3(start_pin_arr[i] ) &&  IsCrate3(stop_pin_arr[i] ) &&    
                         IsDigitalPin (start_pin_arr[i])  && IsDigitalPin (stop_pin_arr[i]))) 
                        {
                        if (false == master_has_pins[2])
                            { 
                            master_has_pins[2] = true;
                            master_arr[2] = start_pin_arr[i];
                            master_arr_sp[2] = stop_pin_arr[i];
                            
                            }
                        else
                            {
                            if (false == master_has_pins[0] && IsDigitalPin (start_pin_arr[i])  && IsDigitalPin (stop_pin_arr[i]))
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];
                                master_arr_sp[0] = stop_pin_arr[i];
                                }
                            else
                                {
                                TraceError ("8) No TMU MASTER available to make the measurement. (EVm_TMU).");
                                return   MSD_ERROR;
                                }  //else not master 0
                            }    //else not master 1
                        }         //if cage 1   pins
                    
                    else if(( IsCrate0(start_pin_arr[i] )  &&  IsCrate0(stop_pin_arr[i] )) ||
                            ( IsCrate1(start_pin_arr[i] ) &&  IsCrate1(stop_pin_arr[i] ) &&    
                              IsDigitalPin (start_pin_arr[i])  && IsDigitalPin (stop_pin_arr[i]))) 
                        {
                        if (false == master_has_pins[0])
                            { 
                            master_has_pins[0] = true;
                            master_arr[0] = start_pin_arr[i];
                            master_arr_sp[0] = stop_pin_arr[i];
                            }
                        else
                            {
                            TraceError ("9) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            }  //else not master 0
                        }         //if cage 1   pins
                    
                    else //its a cross cage measurement default to Master0
                        {
                        if (false == master_has_pins[0] && (IsDigitalPin (start_pin_arr[i])  || IsCrate0(start_pin_arr[i]) )
                            && (IsDigitalPin (stop_pin_arr[i]) || IsCrate0(stop_pin_arr[i]) ) )
                            {
                            master_has_pins[0] = true;
                            shadow.System().SetTMUMasterType(MSD_TMU_MASTER0);
                            MASTER0 = true;
                            master_arr[0] = start_pin_arr[i];
                            master_arr_sp[0] = stop_pin_arr[i];
                            MASTER2 = false;
                            }
                        else
                            {
                            TraceError ("10) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            
                            }  //else not master 0
                        }//default
                    }   //if delay measure                         
                else
                    { 
                    if( IsCrate2(start_pin_arr[i] ) || (IsCrate3(start_pin_arr[i] ) && IsDigitalPin (start_pin_arr[i])) )  //cage 2 & 3
                        {
                        if (false == master_has_pins[2])
                            {
                            master_has_pins[2] = true;
                            master_arr[2] = start_pin_arr[i];
                            }
                        else
                            {
                            if (false == master_has_pins[0] && IsDigitalPin (start_pin_arr[i]))
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];
                                }
                            else
                                {
                                TraceError ("11_ No TMU MASTER available to make the measurement. (EVm_TMU).");
                                return   MSD_ERROR;
                                }  //else not master 0
                            }    //else not master 1
                        }         //if cage 1   pins
                    
                    else if( IsCrate0(start_pin_arr[i] ) || (IsCrate1(start_pin_arr[i] ) && IsDigitalPin (start_pin_arr[i]))  ) //cage 0  or 1
                        {
                        if (false == master_has_pins[0])
                            { 
                            master_has_pins[0] = true;
                            master_arr[0] = start_pin_arr[i];
                            }
                        else
                            {
                            TraceError ("12) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            }  //else not master 0
                        }         //if cage 1   pins
                    
                    else //its a cross cage measurement default to Master0
                        {
                        
                        if (false == master_has_pins[0] && ( IsDigitalPin (start_pin_arr[i]) || IsCrate0(start_pin_arr[i]) ))
                            {
                            master_has_pins[0] = true;
                            shadow.System().SetTMUMasterType(MSD_TMU_MASTER0);
                            MASTER0 = true;
                            master_arr[0] = start_pin_arr[i];
                            MASTER2 = false;
                            }
                        else
                            {
                            TraceError ("13) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            }  //else not master 0
                        }//default
                    }  //end else     not delay measure trig not valid
                }//else no trig pin
            }//pinloop
        } //master2             
    if(MASTER4)
        {
        for(int i = 0 ; i < num_start_pins; i ++)
            {
            if(trig_pgid.Valid() && arm_mode != MSD_TMU_ARM_IMMEDIATELY || (arm_mode == MSD_TMU_ARM_ON_PATTERN_TRIGGER))
                {
                if(MSD_TMU_DELAY_MEASURE == meas_type )
                    {
                    if( IsCrate3(start_pin_arr[i] ) &&  IsCrate3(stop_pin_arr[i] )  && IsCrate3(trig_pin_arr[i] ) ) //cage 3
                        {
                        if (false == master_has_pins[3])
                            { 
                            master_has_pins[3] = true;
                            master_arr[3] = start_pin_arr[i];
                            master_arr_sp[3] = stop_pin_arr[i];
                            master_arr_tr[3] = trig_pin_arr[i];
                            }
                        else
                            {
                            if (false == master_has_pins[0] && IsDigitalPin (start_pin_arr[i]) && 
                                IsDigitalPin (stop_pin_arr[i])  && IsDigitalPin (trig_pin_arr[i])  )
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];
                                master_arr_sp[0] = stop_pin_arr[i];
                                master_arr_tr[0] = trig_pin_arr[i];
                                }
                            else
                                {
                                TraceError ("14)  No TMU MASTER available to make the measurement. (EVm_TMU).");
                                return   MSD_ERROR;
                                }  //else not master 0
                            }    //else not master 1
                        }         //if cage 3   pins
                    
                    else if( IsCrate2(start_pin_arr[i] ) &&  IsCrate2(stop_pin_arr[i] )  && IsCrate2(trig_pin_arr[i] ))  ///crate 2
                        
                        {
                        if (false == master_has_pins[2])
                            { 
                            master_has_pins[2] = true;
                            master_arr[2] = start_pin_arr[i];
                            master_arr_sp[2] = stop_pin_arr[i];
                            master_arr_tr[2] = trig_pin_arr[i];
                            }
                        else
                            {
                            if (false == master_has_pins[0]  && IsDigitalPin (start_pin_arr[i])  && 
                                IsDigitalPin (stop_pin_arr[i]) && IsDigitalPin (trig_pin_arr[i])) 
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];
                                master_arr_sp[0] = stop_pin_arr[i];
                                master_arr_tr[0] = trig_pin_arr[i];
                                }
                            else
                                {
                                TraceError ("15) No TMU MASTER available to make the measurement. (EVm_TMU).");
                                return   MSD_ERROR;
                                }  //else not master 0
                            }    //else not master 1
                        }         //if cage 2   pins
                    
                    else if( (IsCrate2(start_pin_arr[i]) || (IsCrate3(start_pin_arr[i])  && IsDigitalPin (start_pin_arr[i]))) &&  
                             (IsCrate2(stop_pin_arr[i] ) || (IsCrate3(stop_pin_arr[i] )  && IsDigitalPin (stop_pin_arr[i] ))) &&   
                             (IsCrate2(trig_pin_arr[i] ) || (IsCrate3(trig_pin_arr[i] )  && IsDigitalPin (trig_pin_arr[i] )))   ) //crate 2 or 3
                        {
                        if (false == master_has_pins[2])
                            { 
                            master_has_pins[2] = true;
                            master_arr[2] = start_pin_arr[i];
                            master_arr_sp[2] = stop_pin_arr[i];
                            master_arr_tr[2] = trig_pin_arr[i];
                            shadow.System().SetTMUMasterType(MSD_TMU_MASTER2);
                            MASTER2 = true;
                            MASTER4 = false;     //change to two master system
                            
                            }
                        else
                            {
                            if (false == master_has_pins[0] && IsDigitalPin (start_pin_arr[i])  && 
                                IsDigitalPin (stop_pin_arr[i]) && IsDigitalPin (trig_pin_arr[i]))
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];
                                master_arr_sp[0] = stop_pin_arr[i];
                                master_arr_tr[0] = trig_pin_arr[i];
                                }
                            else
                                {
                                TraceError ("16) No TMU MASTER available to make the measurement. (EVm_TMU).");
                                return   MSD_ERROR;
                                }  //else not master 0
                            }    //else not master 1
                        }         //if cage 1   pins
                    
                    else if( IsCrate1(start_pin_arr[i] ) &&  IsCrate1(stop_pin_arr[i] )  && IsCrate1(trig_pin_arr[i] ))  //crate1
                        {
                        if (false == master_has_pins[1])
                            { 
                            master_has_pins[1] = true;
                            master_arr[1] = start_pin_arr[i];
                            master_arr_sp[1] = stop_pin_arr[i];
                            master_arr_tr[1] = trig_pin_arr[i];
                            }
                        else
                            {
                            if (false == master_has_pins[0]&& IsDigitalPin (start_pin_arr[i])  && 
                                IsDigitalPin (stop_pin_arr[i]) && IsDigitalPin (trig_pin_arr[i]))
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];
                                master_arr_sp[0] = stop_pin_arr[i];
                                master_arr_tr[0] = trig_pin_arr[i];
                                }
                            else
                                {
                                TraceError ("17) No TMU MASTER available to make the measurement. (EVm_TMU).");
                                if(debug_flag) printf("start pin = %d , stop pin = %d trig pin = %d\n",  start_pin_arr[i], stop_pin_arr[i], trig_pin_arr[i]);
                                return   MSD_ERROR;
                                }  //else not master 0
                            }    //else not master 1
                        }         //if cage 1   pins
                    
                    else if( IsCrate0(start_pin_arr[i] ) &&  IsCrate0(stop_pin_arr[i] )  && IsCrate0(trig_pin_arr[i] ))  //cage 0 
                        {
                        if (false == master_has_pins[0])
                            {
                            master_has_pins[0] = true;
                            master_arr[0] = start_pin_arr[i];
                            master_arr_sp[0] = stop_pin_arr[i];
                            master_arr_tr[0] = trig_pin_arr[i];
                            }
                        else
                            {
                            TraceError ("18) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            
                            }  //else not master 0
                        } //else not cage 1
                    
                    else if( (IsCrate0(start_pin_arr[i]) || (IsCrate1(start_pin_arr[i])  && IsDigitalPin (start_pin_arr[i]))) &&  
                             (IsCrate0(stop_pin_arr[i] ) || (IsCrate1(stop_pin_arr[i] )  && IsDigitalPin (stop_pin_arr[i] ))) &&   
                             (IsCrate0(trig_pin_arr[i] ) || (IsCrate1(trig_pin_arr[i] )  && IsDigitalPin (trig_pin_arr[i] )))   ) //crate 0 or 1			       
                        {
                        if (false == master_has_pins[0])
                            {
                            master_has_pins[0] = true;
                            master_arr[0] = start_pin_arr[i];
                            master_arr_sp[0] = stop_pin_arr[i];
                            master_arr_tr[0] = trig_pin_arr[i];
                            shadow.System().SetTMUMasterType(MSD_TMU_MASTER2);
                            MASTER4 = false;     //change to two master system
                            MASTER2 =true;  
                            }
                        else
                            {
                            TraceError ("19) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            }  //else not master 0
                        }         //if cage 1   pins
                    
                    else //its a cross cage measurement default to Master0
                        {
                        
                        if (false == master_has_pins[0] && (IsDigitalPin (start_pin_arr[i]) || IsCrate0(start_pin_arr[i]) ) && 
                            (IsDigitalPin (stop_pin_arr[i]) || IsCrate0(stop_pin_arr[i]) ) && ( IsDigitalPin (trig_pin_arr[i])|| IsCrate0(trig_pin_arr[i]) ))
                            {
                            master_has_pins[0] = true;
                            master_arr[0] = start_pin_arr[i];
                            master_arr_sp[0] = stop_pin_arr[i];
                            master_arr_tr[0] = trig_pin_arr[i];
                            shadow.System().SetTMUMasterType(MSD_TMU_MASTER0);
                            MASTER4 = false;     //change to two master system
                            MASTER0 = true;
                            }
                        else
                            {
                            TraceError ("20) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            
                            }  //else not master 0
                        }//default
                    }   //if delay measure
                else
                    { 
                    if (IsCrate3(start_pin_arr[i] ) && IsCrate3(trig_pin_arr[i] ) ) //cage 3
                        {
                        if (false == master_has_pins[3])
                            { 
                            master_has_pins[3] = true;
                            master_arr[3] = start_pin_arr[i];
                            master_arr_tr[3] = trig_pin_arr[i];
                            }
                        else
                            {
                            if (false == master_has_pins[0] && IsDigitalPin (start_pin_arr[i])  && 
                                IsDigitalPin (trig_pin_arr[i]))
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];
                                master_arr_tr[0] = trig_pin_arr[i];
                                }
                            else
                                {
                                TraceError ("21) No TMU MASTER available to make the measurement. (EVm_TMU).");
                                return   MSD_ERROR;
                                }  //else not master 0
                            }    //else not master 1
                        }         //if cage 3   pins
                    
                    else if( IsCrate2(start_pin_arr[i] ) && IsCrate2(trig_pin_arr[i] ) )  //cage 2
                        {
                        if (false == master_has_pins[2])
                            { 
                            master_has_pins[2] = true;
                            master_arr[2] = start_pin_arr[i];
                            master_arr_tr[2] = trig_pin_arr[i];
                            }
                        else
                            {
                            if (false == master_has_pins[0]&& IsDigitalPin (start_pin_arr[i])  && 
                                IsDigitalPin (trig_pin_arr[i]))
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];
                                master_arr_tr[0] = trig_pin_arr[i];
                                }
                            else
                                {
                                TraceError ("22) No TMU MASTER available to make the measurement. (EVm_TMU).");
                                return   MSD_ERROR;
                                }  //else not master 0
                            }    //else not master 1
                        }         //if cage 2   pins
                    else if( (IsCrate2(start_pin_arr[i]) || (IsCrate3(start_pin_arr[i])  && IsDigitalPin (start_pin_arr[i]))) &&  
                             (IsCrate2(trig_pin_arr[i] ) || (IsCrate3(trig_pin_arr[i] )  && IsDigitalPin (trig_pin_arr[i] )))   ) //crate 2 or 3
                        {
                        if (false == master_has_pins[2])
                            {
                            master_has_pins[2] = true;
                            master_arr[2] = start_pin_arr[i];
                            master_arr_tr[2] = trig_pin_arr[i];
                            shadow.System().SetTMUMasterType(MSD_TMU_MASTER2);
                            MASTER4 = false;     //change to two master system
                            MASTER2 = true;
                            
                            }
                        else
                            {
                            if (false == master_has_pins[0] && ( IsDigitalPin (start_pin_arr[i])  &&IsDigitalPin (trig_pin_arr[i]) ))
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];
                                master_arr_tr[0] = trig_pin_arr[i];
                                }
                            else
                                {
                                TraceError ("13) No TMU MASTER available to make the measurement. (EVm_TMU).");
                                return   MSD_ERROR;
                                }  //else not master 0
                            }    //else not master 1
                        }         //if cage 1   pins
                    
                    else if( ( IsCrate1(start_pin_arr[i] ) && IsCrate1(trig_pin_arr[i] ) ) ) //cage 1
                        {
                        if (false == master_has_pins[1])
                            { 
                            master_has_pins[1] = true;
                            master_arr[1] = start_pin_arr[i];
                            master_arr_tr[1] = trig_pin_arr[i];
                            }
                        else
                            {
                            if (false == master_has_pins[0] && ( IsDigitalPin (start_pin_arr[i])  &&IsDigitalPin (trig_pin_arr[i]) ) )
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];
                                master_arr_tr[0] = trig_pin_arr[i];
                                }
                            else
                                {
                                TraceError ("14) No TMU MASTER available to make the measurement. (EVm_TMU).");
                                return   MSD_ERROR;
                                }  //else not master 0
                            }    //else not master 1
                        }         //if cage 1   pins
                    
                    else if(( IsCrate0(start_pin_arr[i] ) && IsCrate0(trig_pin_arr[i] ) )) //cage 0 
                        {
                        if (false == master_has_pins[0])
                            {
                            master_has_pins[0] = true;
                            master_arr[0] = start_pin_arr[i];
                            master_arr_tr[0] = trig_pin_arr[i];
                            }
                        else
                            {
                            TraceError ("15) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            
                            }  //else not master 0
                        } //else not cage 1
                    else if( (IsCrate0(start_pin_arr[i]) || (IsCrate1(start_pin_arr[i])  && IsDigitalPin (start_pin_arr[i]))) &&  
                             (IsCrate0(trig_pin_arr[i] ) || (IsCrate1(trig_pin_arr[i] )  && IsDigitalPin (trig_pin_arr[i] )))   ) //crate 0 or 1			    
                        {
                        if (false == master_has_pins[0])
                            { 
                            master_has_pins[0] = true;
                            master_arr[0] = start_pin_arr[i];
                            master_arr_tr[0] = trig_pin_arr[i];
                            shadow.System().SetTMUMasterType(MSD_TMU_MASTER2);
                            MASTER4 = false;     //change to two master system
                            MASTER2 = true;
                            }
                        else
                            {
                            TraceError ("16) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            }  //else not master 0
                        }         //if cage 1   pins
                    
                    else //its a cross cage measurement default to Master0
                        {
                        if (false == master_has_pins[0] && (( IsDigitalPin (start_pin_arr[i]) || IsCrate0(start_pin_arr[i] ) )  
                                                            && (IsDigitalPin (trig_pin_arr[i]) || IsCrate0(trig_pin_arr[i] ) )  ))
                            {
                            master_has_pins[0] = true;
                            master_arr[0] = start_pin_arr[i];
                            master_arr_tr[0] = trig_pin_arr[i];
                            shadow.System().SetTMUMasterType(MSD_TMU_MASTER0);
                            MASTER4 = false;     //change to two master system
                            MASTER0 = true;
                            }
                        else
                            {
                            TraceError ("17) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            if(debug_flag) printf("start pin = %d , trig pin = %d\n", start_pin_arr[i],  trig_pin_arr[i]);
                            
                            return   MSD_ERROR;
                            
                            }  //else not master 0
                        }//default
                    
                    
                    }  //end else delay measure trig still vaild
                
                }   //trig pin valid    
            else
                {
                if(MSD_TMU_DELAY_MEASURE == meas_type )
                    {
                    if( ( IsCrate3(start_pin_arr[i] ) && IsCrate3(stop_pin_arr[i]) ) ) //cage 3
                        {
                        if (false == master_has_pins[3])
                            { 
                            master_has_pins[3] = true;
                            master_arr[3] = start_pin_arr[i];
                            master_arr_sp[3] = stop_pin_arr[i];
                            }
                        else
                            {
                            if (false == master_has_pins[0]  && (IsDigitalPin (start_pin_arr[i])  &&IsDigitalPin (stop_pin_arr[i])))
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];
                                master_arr_sp[0] = stop_pin_arr[i];
                                }
                            else
                                {
                                TraceError ("18) No TMU MASTER available to make the measurement. (EVm_TMU).");
                                return   MSD_ERROR;
                                }  //else not master 0
                            }    //else not master 1
                        }         //if cage 3   pins
                    
                    else if( ( IsCrate2(start_pin_arr[i] ) && IsCrate2(stop_pin_arr[i]) ))  //cage 2
                        {
                        if (false == master_has_pins[2])
                            { 
                            master_has_pins[2] = true;
                            master_arr[2] = start_pin_arr[i];
                            master_arr_sp[2] = stop_pin_arr[i];     
                            }
                        else
                            {
                            if (false == master_has_pins[0] && (IsDigitalPin (start_pin_arr[i])  &&IsDigitalPin (stop_pin_arr[i])))
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];
                                master_arr_sp[0] = stop_pin_arr[i];     
                                }
                            else
                                {
                                TraceError ("19) No TMU MASTER available to make the measurement. (EVm_TMU).");
                                return   MSD_ERROR;
                                }  //else not master 0
                            }    //else not master 1
                        }         //if cage 2   pins
                    
                    else if( (IsCrate2(start_pin_arr[i]) || (IsCrate3(start_pin_arr[i])  && IsDigitalPin (start_pin_arr[i]))) &&  
                             (IsCrate2(stop_pin_arr[i] ) || (IsCrate3(stop_pin_arr[i] )  && IsDigitalPin (stop_pin_arr[i] )))    ) //crate 2 or 3
                        {
                        if (false == master_has_pins[2])
                            {
                            master_has_pins[2] = true;
                            master_arr[2] = start_pin_arr[i];
                            master_arr_sp[2] = stop_pin_arr[i];
                            shadow.System().SetTMUMasterType(MSD_TMU_MASTER2);
                            MASTER4 = false;     //change to two master system
                            MASTER2 = true;
                            
                            }
                        else
                            {
                            if (false == master_has_pins[0] && (IsDigitalPin (start_pin_arr[i])  &&IsDigitalPin (stop_pin_arr[i])))
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];
                                master_arr_sp[0] = stop_pin_arr[i];                                              
                                }
                            else
                                {
                                TraceError ("20) No TMU MASTER available to make the measurement. (EVm_TMU).");
                                return   MSD_ERROR;
                                }  //else not master 0
                            }    //else not master 1
                        }         //if cage 1   pins
                    
                    else if( IsCrate1(start_pin_arr[i] ) && IsCrate1(stop_pin_arr[i]) ) //cage 1
                        {
                        if (false == master_has_pins[1])
                            {
                            master_has_pins[1] = true;
                            master_arr[1] = start_pin_arr[i];
                            master_arr_sp[1] = stop_pin_arr[i];
                            }
                        else
                            {
                            if (false == master_has_pins[0]&& (IsDigitalPin (start_pin_arr[i])  &&IsDigitalPin (stop_pin_arr[i])))
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];
                                master_arr_sp[0] = stop_pin_arr[i];
                                }
                            else
                                {
                                TraceError ("21) No TMU MASTER available to make the measurement. (EVm_TMU).");
                                return   MSD_ERROR;
                                }  //else not master 0
                            }    //else not master 1
                        }         //if cage 1   pins
                    
                    else if( IsCrate0(start_pin_arr[i] ) && IsCrate0(stop_pin_arr[i]) ) //cage 0 
                        {
                        if (false == master_has_pins[0])
                            {
                            master_has_pins[0] = true;
                            master_arr[0] = start_pin_arr[i];
                            master_arr_sp[0] = stop_pin_arr[i];
                            }
                        else
                            {
                            TraceError ("22) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            
                            }  //else not master 0
                        } //else not cage 1
                    
                    else if( (IsCrate0(start_pin_arr[i]) || (IsCrate1(start_pin_arr[i])  && IsDigitalPin (start_pin_arr[i]))) &&  
                             (IsCrate0(stop_pin_arr[i] ) || (IsCrate1(stop_pin_arr[i] )  && IsDigitalPin (stop_pin_arr[i] )))   ) //crate 0 or 1			       
                        {
                        if (false == master_has_pins[0])
                            {
                            master_has_pins[0] = true;
                            master_arr[0] = start_pin_arr[i];
                            master_arr_sp[0] = stop_pin_arr[i];
                            shadow.System().SetTMUMasterType(MSD_TMU_MASTER2);
                            MASTER4 = false;     //change to two master system
                            MASTER2 = true;
                            }
                        else
                            {
                            TraceError ("23) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            }  //else not master 0
                        }         //if cage 1   pins
                    
                    else //its a cross cage measurement default to Master0
                        {
                        if (false == master_has_pins[0] && (( IsDigitalPin (start_pin_arr[i]) || IsCrate0(start_pin_arr[i] ) )  
                                                            && (IsDigitalPin (stop_pin_arr[i]) || IsCrate0(stop_pin_arr[i] ) )  ))
                            {
                            master_has_pins[0] = true;
                            master_arr[0] = start_pin_arr[i];
                            master_arr_sp[0] = stop_pin_arr[i];
                            shadow.System().SetTMUMasterType(MSD_TMU_MASTER0);
                            MASTER0 = true;
                            MASTER4 = false;
                            }
                        else
                            {
                            TraceError ("24) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            
                            }  //else not master 0
                        }//default
                    
                    
                    }   //if delay measure
                else
                    { 
                    if( IsCrate3(start_pin_arr[i] )  ) //cage 3
                        {
                        if (false == master_has_pins[3])
                            { 
                            master_has_pins[3] = true;
                            master_arr[3] = start_pin_arr[i];
                            }
                        else
                            {
                            if (false == master_has_pins[0] && (IsDigitalPin (start_pin_arr[i])))
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];
                                }
                            else
                                {
                                TraceError ("25) No TMU MASTER available to make the measurement. (EVm_TMU).");
                                return   MSD_ERROR;
                                }  //else not master 0
                            }    //else not master 3
                        }         //if cage 3   pins
                    
                    else if( IsCrate2(start_pin_arr[i] )  )  //cage 2
                        {
                        if (false == master_has_pins[2])
                            { 
                            master_has_pins[2] = true;
                            master_arr[2] = start_pin_arr[i];
                            }
                        else
                            {
                            if (false == master_has_pins[0] && (IsDigitalPin (start_pin_arr[i])))
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];
                                }
                            else
                                {
                                TraceError ("26) No TMU MASTER available to make the measurement. (EVm_TMU).");
                                return   MSD_ERROR;
                                }  //else not master 0
                            }    //else not master 2
                        }         //if cage 2   pins
                    
                    else if(  IsCrate2(start_pin_arr[i] )  || (IsCrate3(start_pin_arr[i] ) &&  IsDigitalPin (start_pin_arr[i]))  ) //cage 2 & 3
                        {
                        if (false == master_has_pins[2])
                            { 
                            master_has_pins[2] = true;
                            master_arr[2] = start_pin_arr[i];
                            shadow.System().SetTMUMasterType(MSD_TMU_MASTER2);
                            MASTER4 = false;     //change to two master system
                            MASTER2 = true;
                            
                            }
                        else
                            {
                            if (false == master_has_pins[0] && (IsDigitalPin (start_pin_arr[i])) )
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];
                                }
                            else
                                {
                                TraceError ("27_ No TMU MASTER available to make the measurement. (EVm_TMU).");
                                return   MSD_ERROR;
                                }  //else not master 0
                            }    //else not master 1
                        }         //if cage 1   pins
                    
                    else if(  IsCrate1(start_pin_arr[i] ) ) //cage 1
                        {
                        if (false == master_has_pins[1])
                            { 
                            master_has_pins[1] = true;
                            master_arr[1] = start_pin_arr[i];
                            }
                        else
                            {
                            if (false == master_has_pins[0] && (IsDigitalPin (start_pin_arr[i])))
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];
                                }
                            else
                                {
                                TraceError ("28) No TMU MASTER available to make the measurement. (EVm_TMU).");
                                return   MSD_ERROR;
                                }  //else not master 0
                            }    //else not master 1
                        }         //if cage 1   pins
                    
                    else if(IsCrate0(start_pin_arr[i] ) ) //cage 0 
                        {
                        if (false == master_has_pins[0])
                            {
                            master_has_pins[0] = true;
                            master_arr[0] = start_pin_arr[i];
                            }
                        else
                            {
                            TraceError ("29) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            
                            }  //else not master 0
                        } //else not cage 1
                    else if( IsCrate0(start_pin_arr[i]) || (IsCrate1(start_pin_arr[i]) && IsDigitalPin (start_pin_arr[i]) ) ) //cage 0  or 1
                        {
                        if (false == master_has_pins[0] && (IsDigitalPin (start_pin_arr[i])))
                            { 
                            master_has_pins[0] = true;
                            master_arr[0] = start_pin_arr[i];
                            shadow.System().SetTMUMasterType(MSD_TMU_MASTER2);
                            MASTER4 = false;     //change to two master system
                            MASTER2 = true;
                            
                            }
                        else
                            {
                            TraceError ("30) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            }  //else not master 0
                        }         //if cage 1   pins
                    
                    else //its a cross cage measurement default to Master0
                        {
                        if (false == master_has_pins[0] && (IsDigitalPin (start_pin_arr[i]) || IsCrate0(start_pin_arr[i] ) ))
                            {
                            master_has_pins[0] = true;
                            shadow.System().SetTMUMasterType(MSD_TMU_MASTER0);
                            MASTER0 = true;
                            MASTER4 = false;
                            master_arr[0] = start_pin_arr[i];
                            master_arr_tr[0] = trig_pin_arr[i];
                            }
                        else
                            {
                            TraceError ("31) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            
                            }  //else not master 0
                        }//default
                    }  //end else     not delay measure trig not valid
                }//else no trig pin
            
            }//pinloop
        
        }//master 4
    //Do MX config                
    if(MASTER2MX)
        {
        for(int i = 0 ; i < num_start_pins; i ++)
            {
            if(trig_pgid.Valid() && arm_mode != MSD_TMU_ARM_IMMEDIATELY || (arm_mode == MSD_TMU_ARM_ON_PATTERN_TRIGGER))
                {
                if(MSD_TMU_DELAY_MEASURE == meas_type )
                    {
                    if( IsCrate1(start_pin_arr[i])  && IsCrate1(stop_pin_arr[i])  && IsCrate1(trig_pin_arr[i])) //cage 1
                        {
                        if (false == master_has_pins[1])
                            {
                            master_has_pins[1] = true;
                            master_arr[1] = start_pin_arr[i];
                            master_arr_sp[1] = stop_pin_arr[i];
                            }
                        else
                            {  //if it is a digital pin we can default to master 0
                            if (false == master_has_pins[0] && (IsDigitalPin (start_pin_arr[i]) && 
                                                                IsDigitalPin (stop_pin_arr[i]) &&  IsDigitalPin (trig_pin_arr[i]) ))
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];
                                master_arr_sp[0] = stop_pin_arr[i];
                                }
                            else
                                {
                                TraceError ("32) No TMU MASTER available to make the measurement. (EVm_TMU).");
                                return   MSD_ERROR;
                                }  //else not master 0
                            }    //else not master 1
                        }         //if cage 1   pins
                    else if( IsCrate0(start_pin_arr[i])  && IsCrate0(stop_pin_arr[i])  && IsCrate0(trig_pin_arr[i])) //cage 0 
                        {
                        if (false == master_has_pins[0])
                            {
                            master_has_pins[0] = true;
                            master_arr[0] = start_pin_arr[i];
                            master_arr_sp[0] = stop_pin_arr[i];
                            }
                        else
                            {
                            TraceError ("33) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            
                            }  //else not master 0
                        } //else not cage 1
                    else //its a cross cage measurement default to Master0
                        if (false == master_has_pins[0] && ( (IsDigitalPin (start_pin_arr[i]) || IsCrate0(start_pin_arr[i]))  && 
                                                             (IsDigitalPin (stop_pin_arr[i]) || IsCrate0(stop_pin_arr[i])) && (IsDigitalPin (trig_pin_arr[i]) || IsCrate0(trig_pin_arr[i])) ) )
                            
                            {
                            master_has_pins[0] = true;
                            master_arr[0] = start_pin_arr[i];
                            master_arr_sp[0] = stop_pin_arr[i];
                            shadow.System().SetTMUMasterType(MSD_TMU_MASTER0);
                            MASTER0 = true;
                            MASTER2MX = false;
                            }
                        else
                            {
                            TraceError ("34) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            if(debug_flag) printf("start pin = %d , stop pin = %d trig pin = %d\n",  start_pin_arr[i], stop_pin_arr[i], trig_pin_arr[i]);
                            
                            return   MSD_ERROR;
                            
                            }  //else not master 0
                    
                    
                    }   //if delay measure
                else
                    {
                    if( IsCrate1(start_pin_arr[i])  &&  IsCrate1(trig_pin_arr[i]) ) //crate 1
                        {
                        
                        if (false == master_has_pins[1])
                            {
                            master_has_pins[1] = true;
                            master_arr[1] = start_pin_arr[i];
                            master_arr_tr[1] = trig_pin_arr[i];
                            }
                        else
                            {
                            if (false == master_has_pins[0] && (IsDigitalPin (start_pin_arr[i]) && 
                                                                IsDigitalPin (stop_pin_arr[i]) &&  IsDigitalPin (trig_pin_arr[i]) ) )
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];
                                master_arr_tr[0] = trig_pin_arr[i];
                                }
                            
                            else
                                {
                                TraceError ("35) No TMU MASTER available to make the measurement. (EVm_TMU).");
                                return   MSD_ERROR;
                                }  //else not master 0
                            }   //else not master 1
                        
                        }  //if cage 1   pins
                    else if (IsCrate1(start_pin_arr[i])  &&  IsCrate0(trig_pin_arr[i]) || (IsCrate0(start_pin_arr[i])  &&  IsCrate1(trig_pin_arr[i])) )
                        {
                        master_has_pins[0] = true;
                        master_arr[0] = start_pin_arr[i];
                        master_arr_tr[0] = trig_pin_arr[i];
                        shadow.System().SetTMUMasterType(MSD_TMU_MASTER0);
                        MASTER0 = true;
                        MASTER2MX = false;
                        }
                    else
                        {
                        if (false == master_has_pins[0])
                            {
                            master_has_pins[0] = true;
                            master_arr[0] = start_pin_arr[i];
                            master_arr_tr[0] = trig_pin_arr[i];
                            
                            }
                        else
                            {
                            TraceError ("36) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            }  //else not master 0
                        } //else not cage 1
                    } //else not delay
                }   //trig pin valid
            else
                {
                
                if(MSD_TMU_DELAY_MEASURE == meas_type )
                    {
                    if(IsCrate1(start_pin_arr[i])  && IsCrate1(stop_pin_arr[i]) ) //crate1    
                        {
                        if (false == master_has_pins[1])
                            {
                            master_has_pins[1] = true;
                            master_arr[1] = start_pin_arr[i];
                            master_arr_sp[1] = stop_pin_arr[i];
                            }
                        else
                            {
                            if (false == master_has_pins[0] && (IsDigitalPin (start_pin_arr[i]) && 
                                                                IsDigitalPin (stop_pin_arr[i])  ) )
                                {
                                master_has_pins[0] = true;
                                master_arr[0] = start_pin_arr[i];
                                master_arr_sp[0] = stop_pin_arr[i];
                                }
                            else
                                {
                                TraceError ("37) No TMU MASTER available to make the measurement. (EVm_TMU).");
                                return   MSD_ERROR;
                                }  //else not master 0
                            }   //else not master 1
                        }  //if cage 1   pins
                    else if(IsCrate0(start_pin_arr[i])  && IsCrate0(stop_pin_arr[i]) ) //crate1    
                        {
                        if (false == master_has_pins[0] ) 
                            {
                            master_has_pins[0] = true;
                            master_arr[0] = start_pin_arr[i];
                            master_arr_sp[0] = stop_pin_arr[i];
                            }
                        else
                            {
                            TraceError ("37B) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            }  //else not master 0
                        }                                
                    else //cross crate measurement
                        { 
                        if (false == master_has_pins[0] && (IsDigitalPin (start_pin_arr[i]) && 
                                                            IsDigitalPin (stop_pin_arr[i]) ))
                            {
                            master_has_pins[0] = true;
                            master_arr[0] = start_pin_arr[i];
                            master_arr_sp[0] = stop_pin_arr[i];
                            MASTER2MX = false;
                            MASTER0 = true;
                            }
                        else
                            {
                            TraceError ("38) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            }  //else not master 0
                        }//else
                    
                    }   //if delay
                else if( IsCrate1(start_pin_arr[i])   )//crate1
                    {
                    if (false == master_has_pins[1])
                        {
                        master_has_pins[1] = true;
                        master_arr[1] = start_pin_arr[i];
                        }
                    else
                        {
                        if (false == master_has_pins[0]  && 
                            IsDigitalPin (start_pin_arr[i]))
                            {
                            master_has_pins[0] = true;
                            master_arr[0] = start_pin_arr[i];
                            }
                        else
                            {
                            TraceError ("39) No TMU MASTER available to make the measurement. (EVm_TMU).");
                            return   MSD_ERROR;
                            }  //else not master 0
                        }   //else not master 1
                    }  //if cage 1   pins
                else
                    {
                    if (false == master_has_pins[0])
                        {
                        master_has_pins[0] = true;
                        master_arr[0] = start_pin_arr[i];       
                        }
                    else
                        {
                        TraceError ("40) No TMU MASTER available to make the measurement. (EVm_TMU).");
                        return   MSD_ERROR;
                        }  //else not master 0
                    } //else not cage 1
                
                }//else no trig pin
            }//pinloop
        }  // if(MASTER2MX)
    
    shadow.System().SetTMUMasterPinArray(master_arr);
    shadow.System().SetTMUMasterPinArrayStop(master_arr_sp);
    shadow.System().SetTMUMasterPinArrayTrig(master_arr_tr);
    shadow.System().SetTMUMasterArray(master_has_pins);
    
    return MSD_OK;
    }//check_config
    
    
//******************************************************************************
//   The release trig function sets the measurement type (which tells the fpga to go 
//   and releases the trigger. 
//   
//******************************************************************************

MSD_STATUS release_trig( const EV_Pgid& start_pgid , MSD_TMU_MEASURE meas_type, MSD_TMU_ARM arm_mode )
    {  
    
    FXInstrumentShadow& shadow = fx_inst_shadow();
    bool masterArray[NUM_FX1TMUS];
    shadow.System().GetTMUMasterArray(masterArray);
    
    for (int currentTMU = 0; currentTMU < NUM_FX1TMUS; currentTMU++)
        {
        EV_Pgid pin = TCH(currentTMU*128);
        if(true == masterArray[currentTMU])
            {
            switch( meas_type)  
                {
                case MSD_TMU_FREQUENCY_MEASURE:
                    msd_write_int(TUCH0MEAS, pin, (WR_ENABLE4 | (0x6) ));
                    
                    break;
                case MSD_TMU_PERIOD_MEASURE: 
                    msd_write_int(TUCH0MEAS, pin, (WR_ENABLE4 | (0x4) ));
                    
                    break;
                case MSD_TMU_PULSEWIDTH_MEASURE:
                    msd_write_int(TUCH0MEAS, pin, (WR_ENABLE4 | (0x0) ));
                    
                    break;
                case MSD_TMU_DELAY_MEASURE:
                    msd_write_int(TUCH0MEAS, pin, (WR_ENABLE4 | (0x3) ));
                    
                    break;
                case MSD_TMU_RISETIME_MEASURE: 
                    msd_write_int(TUCH0MEAS, pin, (WR_ENABLE4 | (0x1) ));
                    
                    break;       
                case MSD_TMU_FALLTIME_MEASURE:
                    msd_write_int(TUCH0MEAS, pin, (WR_ENABLE4 | (0x2) ));
                    
                    break;
                case MSD_TMU_DIGITIZED_MEASURE:
                    msd_write_int(TUCH0MEAS, pin, (WR_ENABLE4 | (0x7) ));
                    
                    break;
                case MSD_TMU_DUTYCYCLE_MEASURE:
                    msd_write_int(TUCH0MEAS, pin, (WR_ENABLE4 | (0x5) ));
                    
                    break;
                } //switch
            //msd_write_int(TUCH0TDCTL, 0x80);  ///let trigger go
            msd_write_int(TUBDCTL, pin, (WR_ENABLE11 | (0 << 10)) );
            
            if (arm_mode == MSD_TMU_ARM_IMMEDIATELY) //if arm immediately create cpu trigger
                {  //printf("arm immediately \n");
                msd_write_int(TUCH0MEAS, pin,  (WR_ENABLE18 | (1 << 17)) );
                } //if arm immediate
            }//if has pins
        } //forloop
    
    return MSD_OK;
    } //release trig
    


// ******************************************************************************
//   
//   The select pec function configures the PEC cards 
//   
// ******************************************************************************
MSD_STATUS select_pec( const int tchan , const reg_names REGISTER )
    {
    //select pec card
    StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);  //this pointer is needed to access TMBD functions
    FXInstrumentShadow& shadow = fx_inst_shadow();
    bool debug_flag  =   shadow.System().GetTMUDebugFlag();
    int slot = (((tchan / 128) * 32) + 17);
    int32  pecCard = (tchan % 128) / 16;
    
    if(debug_flag) 
        {
        if (REGISTER == TMSTART)
            printf( "    select start pec   slot  = %d  pecCard  = %d  ", slot, pecCard);
        else if (REGISTER == TMSTOP)
            printf( "    select stop pec   slot  = %d  pecCard  = %d  ", slot, pecCard);
        else if (REGISTER == TMINSTRIG1)
            printf( "    select trig pec   slot  = %d  pecCard  = %d  ", slot, pecCard);
        else
            printf( "    select some pec   slot  = %d  pecCard  = %d  ", slot, pecCard);
        
        if(tmbdfx->FxTMUisTMBD3 (slot))  ///check to see if the TMBD has the lookup table in the fpga
            printf( "  good for burst\n");
        else
            printf( "  no burst\n");
        }
    
    if(tmbdfx->FxTMUisTMBD3 (slot))//this rev has the Look up table in the FPGA
        {
        msd_write_int(REGISTER, TCH(tchan), (WR_ENABLE5 | pecCard));
        }
    
    else //if its an old board we have to translate the peccard
        {
        switch (pecCard)   
            {
            case 0:
                msd_write_int(REGISTER, TCH(tchan),  (WR_ENABLE5 | 0x3 ));
                break;
            case 1:
                msd_write_int(REGISTER, TCH(tchan),  (WR_ENABLE5 | 0x4 ));
                break;
            case 2:
                msd_write_int(REGISTER, TCH(tchan),  (WR_ENABLE5 | 0x2 ));
                break;
            case 3:
                msd_write_int(REGISTER, TCH(tchan),  (WR_ENABLE5 | 0x5 ));
                break;
            case 4:
                if (ev_ts->TesterHWConfig.tester_config.test_head_type == EVX_MX20C_HEAD)
                    msd_write_int(REGISTER, TCH(tchan), (WR_ENABLE5 | 0x6 ));
                else
                    msd_write_int(REGISTER, TCH(tchan),  (WR_ENABLE5 | 0x1 ));
                break;
            case 5:
                if (ev_ts->TesterHWConfig.tester_config.test_head_type == EVX_MX20C_HEAD)
                    msd_write_int(REGISTER, TCH(tchan), (WR_ENABLE5 | 0x1 ));
                else
                    msd_write_int(REGISTER, TCH(tchan),  (WR_ENABLE5 | 0x6 ));
                break;
            case 6:
                if (ev_ts->TesterHWConfig.tester_config.test_head_type == EVX_MX20C_HEAD)
                    msd_write_int(REGISTER, TCH(tchan), (WR_ENABLE5 | 0x7 ));
                else
                    msd_write_int(REGISTER, TCH(tchan),  (WR_ENABLE5 | 0x0 ));
                break;
            case 7:
                if (ev_ts->TesterHWConfig.tester_config.test_head_type == EVX_MX20C_HEAD)
                    msd_write_int(REGISTER, TCH(tchan), (WR_ENABLE5 | 0x0 ));
                else
                    msd_write_int(REGISTER, TCH(tchan),  (WR_ENABLE5 | 0x7 ));
                break;
            } //end switch (tchan / 16)    
        }  
    int32 quad_num;
    if ( 0 == (tchan / 128)) quad_num = 0;
    else quad_num = ((tchan / 128) +1);
    
    if(MASTER0)
        {
        msd_write_int(REGISTER, TCH(0), (WR_ENABLE9 | (quad_num << 6)));
        }
    
    else if(MASTER2)
        {
        if( IsCrate3(tchan))
            msd_write_int(REGISTER, TCH(260), (WR_ENABLE9 | (0x4 << 6) ));  //if the pin is in cage 3 route it to cage 2
        else if( IsCrate2(tchan))
            msd_write_int(REGISTER, TCH(260), (WR_ENABLE9 | (0x0 << 6) ));  //if the pin is in cage 2 route it to itself
        else if( IsCrate1(tchan))
            msd_write_int(REGISTER, TCH(0), (WR_ENABLE9 | (0x2 << 6) ));  //if the pin is in cage 1 route it to 0
        else if( IsCrate0(tchan))
            msd_write_int(REGISTER, TCH(0), (WR_ENABLE9 | (0x0 << 6) ));  //if the pin is in cage 0 route it to itself
        }//if master2
    
    else if(MASTER4 || MASTER2MX)
        {
        msd_write_int(REGISTER, TCH(tchan), (WR_ENABLE9 | (0x0 <<6) ));
        }
    
    return MSD_OK;
    }
    
    
    
//******************************************************************************
//   The setup start function configures the PEC cards and TMBDs to route 
//   the start signal to the TMU 
//   
//******************************************************************************
MSD_STATUS setup_start( const EV_Pgid& start_pgid , MSD_TMU_INPUT start_cmp )
    {
    EV_Pgid          start_Pin;
    int              site;
    ev_SiteInfo      sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator  sIter(sites);
    MsdPinIterator    start_PinLoop(start_pgid);
    UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();

    StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);  //this pointer is needed to access TMBD functions
    FXInstrumentShadow& shadow = fx_inst_shadow();
    bool debug_flag  =   shadow.System().GetTMUDebugFlag();
    
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        {    
        for (start_Pin = start_PinLoop.Start(); !start_PinLoop.Done(); start_Pin = start_PinLoop.Next())
            {                 
            int start_tchan =  start_Pin.GetTCResource (site);
            // DEBUGGING ======================================================================
            if(debug_flag) printf("start_chan in setup_start:  %d    \n", start_tchan);
            // ================================================================================
            if(int(start_tchan) == -1) continue;
            if(debug_flag) printf("start_chan in setup_start:  %d    \n", start_tchan);
            
            int leg_res_type = mgr->GetLegacyResourceType(start_tchan);
            if ((leg_res_type == EVc_LogicPin) || (leg_res_type == EVc_HighSpeedPin))
                {
            	start_tchan =  start_Pin.GetTCNum(site);
                // Start a register write block:
                //msd_start_block_write (4);
                int patgench = start_tchan %4;
                
                switch(patgench)
                    {
                    case 0:
                        if(start_cmp == MSD_TMU_CMPHI_INPUT) msd_write_int(PSTMUX, TCH(start_tchan), (WR_ENABLE7 | 0x11 ));       //high  comparator of patgen 1
                        else  msd_write_int(PSTMUX, TCH(start_tchan), (WR_ENABLE7 | 0x10 ));     //low comparator of patgen   1
                        
                        break;
                    case 1:
                        if(start_cmp == MSD_TMU_CMPHI_INPUT) msd_write_int(PSTMUX, TCH(start_tchan), (WR_ENABLE7 | 0x15 ));       //high  comparator of patgen 2
                        else  msd_write_int(PSTMUX, TCH(start_tchan), (WR_ENABLE7 | 0x14 ));    //low  comparator of patgen 2
                        break;
                    case 2:
                        if(start_cmp == MSD_TMU_CMPHI_INPUT) msd_write_int(PSTMUX, TCH(start_tchan), (WR_ENABLE7 | 0x19 ));       //high  comparator of patgen 3
                        else  msd_write_int(PSTMUX, TCH(start_tchan), (WR_ENABLE7 | 0x18 ));    //low  comparator of patgen 3
                        break;
                    case 3:
                        if(start_cmp == MSD_TMU_CMPHI_INPUT) msd_write_int(PSTMUX, TCH(start_tchan), (WR_ENABLE7 | 0x1D ));       //high  comparator of patgen 4
                        else  msd_write_int(PSTMUX, TCH(start_tchan), (WR_ENABLE7 | 0x1C ));    //low comparator of patgen 4
                        break;
                    }   //end switch(patgench)    
                
                //select patgen to be passed into tmusel
                
                int32 pec = ((start_tchan %16)/4); 
                //tmusel2_start is used for hs and hd cards.  TMUSEL2 is setup with reservec bits hence the shifting
                int32 tmusel2_start = (start_tchan < 512) ? ((((start_tchan % 16)/4) << 8) | WR_ENABLE15) : 
                    (((((start_tchan % 16)/4) | WR_ENABLE2) << 8) | WR_ENABLE15);
                msd_write_int(TMUSEL, TCH(start_tchan), (WR_ENABLE5 | (pec << 3) ));   
                msd_write_int(TMUSEL2, TCH(start_tchan), tmusel2_start);      
                //now set up the tmbd to route start signal to tmu
                //select quadrant
                
                //0 -16 and 512 - 527 are on the same pec  anything over 511 is HD
                int tm_start_tchan = (start_tchan < 512) ? (start_tchan) : (start_tchan - 512) ; 
                
                //select pec card  if its new the TMBD does the look up if its an old board we have to do a conversion 
                select_pec(tm_start_tchan, TMSTART);
                
                // Execute the recorded register writes:
                // msd_execute_block_write();    
                }//if digital pin
            
            }//pinloop
        }//siteloop
    return MSD_OK;
    }    //setup start
    
    
    
    
//******************************************************************************
//   The setup stop function configures the PEC cards and TMBDs to route 
//   the stop signal to the TMU 
//   
//******************************************************************************

MSD_STATUS setup_stop( const EV_Pgid& stop_pgid,MSD_TMU_INPUT  stop_cmp )
    {
    //EV_Pgid                 stop_Pin;
    int                          site;
    ev_SiteInfo            sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator      sIter(sites);
    StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);  //this pointer is needed to access TMBD functions
    FXInstrumentShadow& shadow = fx_inst_shadow();
    bool debug_flag  =   shadow.System().GetTMUDebugFlag();
    UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();

    //if digital pin from pec
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        {
        MsdPinIterator    stop_PinLoop(stop_pgid);
        
        for (EV_Pgid stop_Pin = stop_PinLoop.Start(); !stop_PinLoop.Done(); stop_Pin = stop_PinLoop.Next())
            {
            int stop_tchan =  stop_Pin.GetTCResource (site);
            if(int(stop_tchan) == -1) continue;
            if(debug_flag) printf("\n  stop_chan in setup_stop: %d  \n", stop_tchan);

            int leg_res_type = mgr->GetLegacyResourceType(stop_tchan);
            if ((leg_res_type == EVc_LogicPin) || (leg_res_type == EVc_HighSpeedPin))
                {
            	stop_tchan =  stop_Pin.GetTCNum(site);
                // Start a register write block:
                //msd_start_block_write (4);
                
                int patgench = stop_tchan %4;
                
                switch(patgench)
                    {
                    case 0:
                        if(stop_cmp == MSD_TMU_CMPHI_INPUT) msd_write_int(PSTMUX, TCH(stop_tchan), (WR_ENABLE15 | (0x11 <<8) ));       //high  comparator of patgen 1
                        else  msd_write_int(PSTMUX, TCH(stop_tchan),  (WR_ENABLE15 | (0x10 <<8)));     //low comparator of patgen    1
                        break;
                    case 1:
                        if(stop_cmp == MSD_TMU_CMPHI_INPUT) msd_write_int(PSTMUX, TCH(stop_tchan),  (WR_ENABLE15 | (0x15<<8) ));       //high  comparator of patgen 2
                        else  msd_write_int(PSTMUX, TCH(stop_tchan),  (WR_ENABLE15 | (0x14 <<8)));    //low  comparator of patgen 2
                        break;
                    case 2:
                        if(stop_cmp == MSD_TMU_CMPHI_INPUT) msd_write_int(PSTMUX, TCH(stop_tchan),  (WR_ENABLE15 | (0x19<<8) ));       //high  comparator of patgen 3
                        else  msd_write_int(PSTMUX, TCH(stop_tchan),  (WR_ENABLE15 | (0x18<<8) ));    //low  comparator of patgen 3
                        break;
                    case 3:
                        if(stop_cmp == MSD_TMU_CMPHI_INPUT) msd_write_int(PSTMUX, TCH(stop_tchan),  (WR_ENABLE15 | (0x1D<<8) ));       //high  comparator of patgen 4
                        else  msd_write_int(PSTMUX, TCH(stop_tchan),  (WR_ENABLE15 | (0x1C<<8) ));    //low comparator of patgen 4
                        break;
                    } //switch(patgench)
                
                //select pec to be passed into tmusel
                int32 pec = ((stop_tchan %16)/4);
                int32 tmusel2_stop  = (stop_tchan < 512) ? (((stop_tchan% 16)/4) | WR_ENABLE7) : 
                    ((((stop_tchan% 16)/4) | WR_ENABLE2) | WR_ENABLE7);
                msd_write_int(TMUSEL, TCH(stop_tchan),   (WR_ENABLE2 | pec ) );  
                msd_write_int(TMUSEL2, TCH(stop_tchan),  tmusel2_stop );

                //now set up the tmbd to route start signal to tmu
                //0 -16 and 512 - 527 are on the same pec  anything over 511 is HD 
                int tm_stop_tchan = (stop_tchan < 512) ? (stop_tchan) : (stop_tchan - 512) ;
                
                select_pec(tm_stop_tchan, TMSTOP);

                }//if digital pin  
            }//pinloop
        } //siteloop
    return MSD_OK;
    }//setup_stop
    
    
//******************************************************************************
//   The setup trig function configures the PEC cards and TMBDs to route 
//   the trigger signal to the TMU 
//   
//******************************************************************************

MSD_STATUS setup_trig( const EV_Pgid& arm_pgid,  MSD_TMU_ARM arm_mode  )
    {
    EV_Pgid              arm_Pin;
    int                  site;
    ev_SiteInfo          sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator      sIter(sites);
    MsdPinIterator        arm_PinLoop(arm_pgid);
    UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();

    StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);  //this pointer is needed to access TMBD functions
    FXInstrumentShadow& shadow = fx_inst_shadow();
    bool debug_flag  =   shadow.System().GetTMUDebugFlag();
    
    int tr_ct_chan[NUM_FX1TMUS] = {-1, -1, -1, -1};
    if(arm_mode == MSD_TMU_ARM_ON_PATTERN_TRIGGER)
        {
        shadow.System().GetTMUMSDIPatternTrig(tr_ct_chan);//if its a MSDI pattern trigger then we read a different ArmPin   
        int tmuChan = 0;
        for (int tmuChan = 0; tmuChan < 4; tmuChan++) 
            {	
            int trigger_channel = tr_ct_chan[tmuChan];
            if(-1 == trigger_channel) break;

            msd_write_int(FAFMTMDCTC, TCH(trigger_channel), (CTC_CLOCK_ON | CTC_TRIGGER_ON));										
            //still need to set up path on tmbd to route pattern trigger to tmu
            msd_write_int(TMUSEL,TCH(trigger_channel), WR_ENABLE11 | 0 << 9);  //register on pec
            int trig_chan = trigger_channel % 512;
            msd_write_int(TMUSEL2,TCH(trigger_channel), WR_ENABLE31 | 0x0);  //register on pec	
            //0 -16 and 512 - 527 are on the same pec  anything over 511 is HD
            int tm_trig_tchan = (trigger_channel < 512) ? (trigger_channel) : (trigger_channel - 512) ;     

            //now set up the tmbd to route trigger signal to tmu
            select_pec(tm_trig_tchan, TMINSTRIG1);
            }
        }//if(arm_mode == MSD_TMU_ARM_ON_PATT
    else
        {
        if(arm_pgid.Valid()) 
            {
            for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
                {
                for ( arm_Pin = arm_PinLoop.Start(); !arm_PinLoop.Done(); arm_Pin = arm_PinLoop.Next())
                    {
                    int tchan = arm_Pin.GetTCResource (site);
                    if(int(tchan) == -1) continue;
                    if(debug_flag) printf("arm_chan in setup_trig:  %d  \n", tchan);
                    
                    int leg_res_type = mgr->GetLegacyResourceType(tchan);
                    if ((leg_res_type == EVc_LogicPin) || (leg_res_type == EVc_HighSpeedPin))
                        {         //is digital pin
                    	tchan =  arm_Pin.GetTCNum(site);

                    	int patgench = tchan %4;

                        // now we have to set up the muxes to put this signal on trig path
                        if (arm_mode == MSD_TMU_ARM_ON_PATTERN_TRIGGER)    //if arm pattern trig
                            {  
                            
                            //connect clock and trigger output
                            msd_write_int(FAFMTMDCTC, TCH(tchan), (CTC_CLOCK_ON | CTC_TRIGGER_ON));
                            
                            //still need to set up path on tmbd to route pattern trigger to tmu
                            msd_write_int(TMUSEL,TCH(tchan), WR_ENABLE11 | 0 << 9);  //register on pec
                            int trig_chan = tchan % 512;
                            msd_write_int(TMUSEL2,TCH(trig_chan), WR_ENABLE31 | 0x0);  //register on pec
                            }
                        // Start a register write block:
                        //msd_start_block_write (5);
                        if (arm_mode != MSD_TMU_ARM_ON_PATTERN_TRIGGER)
                            {
                            switch(patgench)
                                {
                                case 0:
                                    msd_write_int(PSTMUX, TCH(tchan), (WR_ENABLE7 | 0x11 ));       //high  comparator of patgen 1
                                    break;
                                case 1:
                                    msd_write_int(PSTMUX, TCH(tchan), (WR_ENABLE7 | 0x15 ));       //high  comparator of patgen 2
                                    break;
                                case 2:
                                    msd_write_int(PSTMUX, TCH(tchan), (WR_ENABLE7 | 0x19 ));       //high  comparator of patgen 3
                                    break;
                                case 3:
                                    msd_write_int(PSTMUX, TCH(tchan), (WR_ENABLE7 | 0x1D ));       //high  comparator of patgen 4
                                    break;
                                }  // switch(patgench)
                            
                            //select patgen to be passed into tmusel
                            int32 pec = ((tchan %16)/4); 
                            int trig_chan = tchan % 512;
                            
                            int32 tmusel2_trig  = (tchan < 512) ? ((((tchan% 16)/4) | WR_ENABLE7) << 16) : 
                                (((((tchan% 16)/4) | WR_ENABLE2) | WR_ENABLE7) << 16);
                            msd_write_int(TMUSEL, TCH(tchan), (WR_ENABLE8 | (pec << 6) ));
                            msd_write_int(TMUSEL, TCH(tchan), (WR_ENABLE11 | (0x1 << 9) ));
                            msd_write_int(TMUSEL2, TCH(trig_chan), tmusel2_trig);
                            msd_write_int(TMUSEL2, TCH(trig_chan), (WR_ENABLE31 | (0x1 << 24) ));
                            } //if not pattern trig
                        
                        //0 -16 and 512 - 527 are on the same pec  anything over 511 is HD
                        int tm_trig_tchan = (tchan < 512) ? (tchan) : (tchan - 512) ;     
                        //now set up the tmbd to route trigger signal to tmu
                        select_pec(tm_trig_tchan, TMINSTRIG1);

                        }//if digital pin
                    }  //pinloop
                }  //siteloop
            }    //if valid pin
        }//else
    return MSD_OK;
    }  //set_up trig
    
    //         patgen = tchan %4
    //         patgen ?= tchan %16 /4
    //         quadrent = tchan/128
    //         pecCard = tchan%128/16
    // 
} ;



TMU_CalValues mycal;
//TMU_multiTMU multiTmu;

/******************************************************************************
 *   The following functions are used for calibration   
 ******************************************************************************/
MSD_STATUS EVm_SetTMUNominalCalFactors()
    {
    mycal.init();
    mycal.setNominalCalValues();
    for(int i = 0; i < MAX_HD_DIGITAL_PINS; i++) 
        loadBoardLengths[i] = 0.0;
    return MSD_OK;
    }

MSD_STATUS EVm_LoadTMUCalFactors(TMU_CalValues *calClass)
    {
    mycal = *calClass;
    return   MSD_OK;
    }

MSD_STATUS EVm_LoadLBLengths(double* LBLengths)
    {
    for(int i = 0; i < MAX_HD_DIGITAL_PINS; i++) 
        loadBoardLengths[i] = LBLengths[i];
    return   MSD_OK;
    }

/******************************************************************************
 *   end calibration functions   
 ******************************************************************************/
/******************************************************************************/




/******************************************************************************
 *   Functions added for use by msd_tmu.c  
 ******************************************************************************/
//needed for array sizes
MSD_STATUS  EVm_GetTMUSamples(int *samples)
    {
    FXInstrumentShadow& shadow = fx_inst_shadow();
    *samples = shadow.System().GetTMUSamples();
    //samples = shadow.System().GetTMUTEDEvents();
    return MSD_OK;
    }
//needed for array sizes
MSD_STATUS EVm_GetTMUEvents(int *events)
    {
    FXInstrumentShadow& shadow = fx_inst_shadow();
    *events = shadow.System().GetTMUTEDEvents();
    return MSD_OK;
    }

MSD_STATUS EVm_GetTMUMeasType(MSD_TMU_MEASURE *meas)
    {
    FXInstrumentShadow& shadow = fx_inst_shadow();
    *meas = shadow.System().GetTMUMeasureType();
    return MSD_OK;
    }  

MSD_STATUS EVm_SetTMUMuxMode(bool mux_mode)
    {
    FXInstrumentShadow& shadow = fx_inst_shadow();
    shadow.System().SetTMUMuxMode(mux_mode);
    return MSD_OK;
    }

/******************************************************************************
 *   end functions for msd_tmu 
 ******************************************************************************/
/*****************************************************************************/



/******************************************************************************
 *   used instead of simple wait stmts 
 ******************************************************************************/
MSD_STATUS EVm_TMUHWWait(unsigned wait)
    {
    StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);
    tmbdfx->WaitWithBoxWrite(wait); //usecond
    return MSD_OK;
    }

/******************************************************************************
 *   used by the checker  
 ******************************************************************************/
MSD_STATUS  EVm_ReadBoardInfo( char serial[4][64],  char rev[4][64] ,  char partnum[4][64] ,  char ver[4][64] )
    {
    FXInstrumentShadow& shadow = fx_inst_shadow();
    bool debug_flag  =   shadow.System().GetTMUDebugFlag();
    int TMU_Boards[] = { CAGE0, CAGE1, CAGE2, CAGE3 };
    StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);
    char noTMU[64] = "no tmu";
    for (int board_idx = 0; board_idx < sizeof(TMU_Boards) / sizeof(int); board_idx++)
        {
        
        if((tmbdfx != NULL) && (tmbdfx->IsTmuPresent(TMU_Boards[board_idx]))) {
        StiTmbdfxBoard* board = tmbdfx->GetBoard(TMU_Boards[board_idx]);
        if(NULL != board)
            {
            const StiFlashHeader& eeprom = board->GetTmuEEProm();
            //serial[board_idx] = eeprom.GetSerialNumber();
            if(debug_flag)printf("serial number = %8s \n" , eeprom.GetSerialNumber());
            strncpy (serial[board_idx], eeprom.GetSerialNumber(), 64);
            strncpy (rev[board_idx], eeprom.GetBoardRevision(), 64);
            strncpy (partnum[board_idx], eeprom.GetPartNumber(), 64);
            strncpy (ver[board_idx], eeprom.GetBoardVersion(), 64);
            } 
        
        }
        else 
            {
            strncpy (serial[board_idx], noTMU, 64);
            strncpy (rev[board_idx], noTMU, 64);
            strncpy (partnum[board_idx],noTMU, 64);
            strncpy (ver[board_idx], noTMU, 64);
            }
        }
    return MSD_OK;
    }


/******************************************************************************
 *   checks the  hardware and populated an array with which TMUs are installed
 ******************************************************************************/
MSD_STATUS EVm_InstalledTMUs(bool installedTMU[4])
    {
    int TMU_Boards[] = { CAGE0, CAGE1, CAGE2, CAGE3 };
    StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);
    
    for (int board_idx = 0; board_idx < sizeof(TMU_Boards) / sizeof(int); board_idx++)
        {
        installedTMU[board_idx] = tmbdfx->IsTmuPresent(TMU_Boards[board_idx]) ? TRUE : FALSE;
        
        }
    return MSD_OK;
    }


/******************************************************************************
 *   Initializes TMUS that are present
 ******************************************************************************/
MSD_STATUS EVm_InitTMU()
    {
    Check_DCM();
    bool masterArr   [maxNumFX1Tmu];
    bool masterArrDir[maxNumFX1Tmu];
    int masterPinArr    [maxNumFX1Tmu];
    int masterPinArrStop[maxNumFX1Tmu];
    int masterPinArrTrig[maxNumFX1Tmu];
    int tc_chan[maxNumFX1Tmu];	
    //initialize shadow vaules
    FXInstrumentShadow& shadow = fx_inst_shadow();   
    //set float vals to TR_NO_FLOAT, pointers to null and defaults
    shadow.System().SetTMUTimeDelay(0); 
    shadow.System().SetTMUEventDelay(0);    
    shadow.System().SetTMUSamples(1);
    shadow.System().SetTMUFrequencyPeriods(1);
    shadow.System().SetTMUTEDEvents(1);
    shadow.System().SetTMUTimeout(TR_NO_FLOAT); 
    shadow.System().SetTMUInputType(MSD_TMU_PIN_INPUT);
    shadow.System().SetTMUArmMode(MSD_TMU_ARM_IMMEDIATELY);
    shadow.System().SetTMUWindowMode(false);
    shadow.System().SetTMUArmEdge(MSD_TMU_RISING_EDGE);
    shadow.System().SetTMUStartEdge(MSD_TMU_RISING_EDGE);    
    shadow.System().SetTMUStopEdge(MSD_TMU_RISING_EDGE);
    shadow.System().SetTMUStartCmp(MSD_TMU_CMPHI_INPUT);
    shadow.System().SetTMUStopCmp(MSD_TMU_CMPHI_INPUT);
    shadow.System().SetTMUPrescaler(1);
    shadow.System().SetTMUMeasureType(MSD_TMU_FREQUENCY_MEASURE);
    shadow.System().SetTMUMuxMode(FALSE);
    int tmuNum;
    for(tmuNum = 0; tmuNum < 4; tmuNum++)
        {
        masterArr[tmuNum]         = FALSE;
        masterArrDir[tmuNum]      = FALSE;
        masterPinArr [tmuNum]     =  -1;     
        masterPinArrStop[tmuNum]  =  -1; 
        masterPinArrTrig [tmuNum] =  -1; 
        tc_chan [tmuNum] =  -1; 	                 
        }
    shadow.System().SetTMUMasterPinArray( masterPinArr );
    shadow.System().SetTMUMasterArray   ( masterArr );
    shadow.System().SetTMUMasterArrayDir( masterArrDir );
    shadow.System().SetTMUMasterPinArrayStop( masterPinArrStop );    
    shadow.System().SetTMUMasterPinArrayTrig( masterPinArrTrig );    
    shadow.System().SetTMUMSDIPatternTrig( tc_chan );                            
    InitializeAllTMUs();
    return MSD_OK;
    }


MSD_STATUS EVm_SelectTMUInput(MSD_TMU_DIAG_INPUT input)
    {
    FXInstrumentShadow& shadow = fx_inst_shadow();
    shadow.System().SetTMUInputType(input);
    return MSD_OK;
    }

MSD_STATUS EVm_SetTMUFrequencyMeasure(const EV_Pgid& test_pins,MSD_TMU_EDGE edge,const unsigned periods,
                                      const unsigned samples)
    {
    if (samples < MSD_TMU_MIN_SAMPLES || samples > MSD_TMU_MAX_SAMPLES)
        {
        TraceError ("Invalid number of samples passed (EVm_SetTMUFrequencyMeasure).");
        return MSD_BAD_PARAM;
        }
    if (periods < MSD_TMU_MIN_PERIODS || periods > MSD_TMU_MAX_PERIODS)
        {
        TraceError ("Invalid number of periods passed (EVm_SetTMUFrequencyMeasure).");
        return MSD_BAD_PARAM;
        }
    
    
    //Create shadow object
    FXInstrumentShadow& shadow = fx_inst_shadow();
    bool debug_flag  =   shadow.System().GetTMUDebugFlag();
    
    //set measurement type in shadow
    shadow.System().SetTMUMeasureType(MSD_TMU_FREQUENCY_MEASURE);
    //set number of samples in shadow
    shadow.System().SetTMUSamples(samples);
    if(debug_flag) printf( "     periods  = %d   \n  ", periods);
    shadow.System().SetTMUFrequencyPeriods(periods);
    
    shadow.System().SetTMUStartCmp(MSD_TMU_CMPHI_INPUT);
    shadow.System().SetTMUStopCmp(MSD_TMU_CMPHI_INPUT);
    shadow.System().SetTMUStartEdge(edge);
    shadow.System().SetTMUStopEdge(edge);
    
    
    if(test_pins.Valid() && IsValidTmuPin(test_pins))
        {
        CopyPgidToPersistent(test_pins, MSD_TMU_TEST_PIN);
        }
    else 
        {
        TraceError ("Invalid pin EVm_SetTMUFrequencyMeasure");
        return MSD_BAD_PARAM;
        }
    return MSD_OK;
    }

MSD_STATUS EVm_SetTMUDutyCycleMeasure(const EV_Pgid& test_pins,MSD_TMU_EDGE edge,const unsigned periods)
    {
    
    if (periods < MSD_TMU_MIN_PERIODS || periods > MSD_TMU_MAX_DUTY_EVENTS)
        {
        TraceError ("Invalid number of periods passed (EVm_SetTMUDutyCycleMeasure).");
        return MSD_BAD_PARAM;
        }
    
    
    //Create shadow object
    FXInstrumentShadow& shadow = fx_inst_shadow();
    //set measurement type in shadow
    shadow.System().SetTMUMeasureType(MSD_TMU_DUTYCYCLE_MEASURE);
    shadow.System().SetTMUFrequencyPeriods(periods);
    shadow.System().SetTMUStartCmp(MSD_TMU_CMPHI_INPUT);
    shadow.System().SetTMUStopCmp(MSD_TMU_CMPHI_INPUT);
    shadow.System().SetTMUStartEdge(edge);
    shadow.System().SetTMUStopEdge(edge);
    
    if(test_pins.Valid() && IsValidTmuPin(test_pins))
        {
        CopyPgidToPersistent(test_pins, MSD_TMU_TEST_PIN); 
        }
    else 
        {
        TraceError ("Invalid pin EVm_SetTMUDutyCycleMeasure");
        return MSD_BAD_PARAM;
        }
    return MSD_OK;
    }

MSD_STATUS EVm_SetTMUPeriodMeasure(const EV_Pgid& test_pins,MSD_TMU_EDGE edge,const unsigned periods,
                                   const unsigned samples)
    
    {
    if (samples < MSD_TMU_MIN_SAMPLES || samples > MSD_TMU_MAX_SAMPLES)
        {
        TraceError ("Invalid number of samples passed (EVm_SetTMUPeriodMeasure).");
        return MSD_BAD_PARAM;
        }
    
    //Create shadow object
    FXInstrumentShadow& shadow = fx_inst_shadow();
    //set measurement type in shadow
    shadow.System().SetTMUMeasureType(MSD_TMU_PERIOD_MEASURE);
    //set number of samples in shadow
    shadow.System().SetTMUSamples(samples);
    shadow.System().SetTMUFrequencyPeriods(periods);
    shadow.System().SetTMUStartCmp(MSD_TMU_CMPHI_INPUT);
    shadow.System().SetTMUStopCmp(MSD_TMU_CMPHI_INPUT);
    shadow.System().SetTMUStartEdge(edge);
    shadow.System().SetTMUStopEdge(edge);
    
    
    
    if(test_pins.Valid() && IsValidTmuPin(test_pins))
        {
        CopyPgidToPersistent(test_pins, MSD_TMU_TEST_PIN);
        }
    else 
        {
        TraceError ("Invalid pin EVm_SetTMUPeriodMeasure");
        return MSD_BAD_PARAM;
        }         
    return MSD_OK;
    }

MSD_STATUS EVm_SetTMUPulseWidthMeasure(const EV_Pgid& test_pins,MSD_TMU_EDGE start_edge,const unsigned samples,
                                       MSD_TMU_INPUT start_cmp, MSD_TMU_INPUT stop_cmp  )
    {
    if (samples < MSD_TMU_MIN_SAMPLES || samples > MSD_TMU_MAX_SAMPLES)
        {
        TraceError ("Invalid number of samples passed (EVm_SetTMUPulseWidthMeasure).");
        return MSD_BAD_PARAM;
        }
    
    EVm_SetTMUClkDiv(1); //default the divider to 1
    //Create shadow object
    FXInstrumentShadow& shadow = fx_inst_shadow();
    //set measurement type in shadow
    shadow.System().SetTMUMeasureType(MSD_TMU_PULSEWIDTH_MEASURE);
    //set number of samples in shadow
    if(samples > 1)
        {     
        shadow.System().SetTMUSamples(samples);
        }
    else
        shadow.System().SetTMUSamples(1);
    
    shadow.System().SetTMUStartEdge(start_edge);
    switch (start_edge)  //stop edge needs to be the oppsite of the start edge
        {
        case MSD_TMU_RISING_EDGE:
            shadow.System().SetTMUStopEdge(MSD_TMU_FALLING_EDGE);
            break;
        case MSD_TMU_FALLING_EDGE:
            shadow.System().SetTMUStopEdge(MSD_TMU_RISING_EDGE);
            break;
            
        }
    
    shadow.System().SetTMUStartCmp(start_cmp);
    
    shadow.System().SetTMUStopCmp(stop_cmp);
    
    if(test_pins.Valid() && IsValidTmuPin(test_pins))
        {
        CopyPgidToPersistent(test_pins, MSD_TMU_TEST_PIN);
        }
    else 
        {
        TraceError ("Invalid pin EVm_SetTMUPulseWidthMeasure");
        return MSD_BAD_PARAM;
        }
    return MSD_OK;
    }

MSD_STATUS EVm_SetTMUDelayMeasure(const EV_Pgid& test_pins,const EV_Pgid& reference_pins,
                                  MSD_TMU_EDGE start_edge,MSD_TMU_EDGE stop_edge,
                                  const unsigned samples,MSD_TMU_INPUT start_cmp,
                                  MSD_TMU_INPUT stop_cmp , MSD_TMU_DIGITAL_DIRECTION start_dir,
                                  MSD_TMU_DIGITAL_DIRECTION stop_dir)
    {
    
    if (samples < MSD_TMU_MIN_SAMPLES || samples > MSD_TMU_MAX_SAMPLES)
        {
        TraceError ("Invalid number of samples passed (EVm_SetTMUDelayMeasure).");
        return MSD_BAD_PARAM;
        }
    
    if (test_pins.NumPins() !=  reference_pins.NumPins())
        {
        if( reference_pins.NumPins() != 1)
            {
            TraceError ("refrence pins must equal number of test pins or equal 1  (EVm_SetTMUDelayMeasure).");
            return MSD_BAD_PARAM;
            }
        }
    
    EVm_SetTMUClkDiv(1); //default the divider to 1      
    //Create shadow object
    FXInstrumentShadow& shadow = fx_inst_shadow();
    
    //set measurement type in shadow
    shadow.System().SetTMUMeasureType(MSD_TMU_DELAY_MEASURE);
    //set number of samples in shadow
    if(samples > 1)
        {     
        shadow.System().SetTMUSamples(samples);
        }
    else
        shadow.System().SetTMUSamples(1);
    
    shadow.System().SetTMUStartEdge(start_edge);
    shadow.System().SetTMUStopEdge(stop_edge);
    
    shadow.System().SetTMUStartCmp(start_cmp);
    shadow.System().SetTMUStopCmp(stop_cmp);
    
    shadow.System().SetTMUStartDir(start_dir);
    shadow.System().SetTMUStopDir(stop_dir);
    
    if(test_pins.Valid() && IsValidTmuPin(test_pins))
        {
        CopyPgidToPersistent(test_pins, MSD_TMU_TEST_PIN);
        }
    else 
        {
        TraceError ("Invalid test pin EVm_SetTMUDelayMeasure");
        return MSD_BAD_PARAM;
        }
    
    if(reference_pins.Valid() && IsValidTmuPin(reference_pins))
        {
        CopyPgidToPersistent(reference_pins, MSD_TMU_REFERENCE_PIN);
        }
    else 
        {
        TraceError ("Invalid reference pin EVm_SetTMUDelayMeasure");
        return MSD_BAD_PARAM;
        }
    return MSD_OK;
    }


MSD_STATUS EVm_SetTMURiseTimeMeasure(const EV_Pgid& test_pins,const unsigned samples)
    {
    if (samples < MSD_TMU_MIN_SAMPLES || samples > MSD_TMU_MAX_SAMPLES)
        {
        TraceError ("Invalid number of samples passed (EVm_SetTMURiseTimeMeasure).");
        return MSD_BAD_PARAM;
        }
    
    EVm_SetTMUClkDiv(1); //default the divider to 1    
    //Create shadow object
    FXInstrumentShadow& shadow = fx_inst_shadow();
    //set measurement type in shadow
    shadow.System().SetTMUMeasureType(MSD_TMU_RISETIME_MEASURE);
    shadow.System().SetTMUStartCmp(MSD_TMU_CMPLO_INPUT);
    shadow.System().SetTMUStopCmp(MSD_TMU_CMPHI_INPUT);
    //set number of samples in shadow
    if(samples > 1)
        {     
        shadow.System().SetTMUSamples(samples);
        }
    else
        shadow.System().SetTMUSamples(1);
    
    if(test_pins.Valid() && IsValidTmuPin(test_pins))
        {
        shadow.System().SetTMUStartEdge(MSD_TMU_RISING_EDGE);
        shadow.System().SetTMUStopEdge(MSD_TMU_RISING_EDGE);       
        CopyPgidToPersistent(test_pins, MSD_TMU_TEST_PIN);
        }
    else 
        {
        TraceError ("Invalid pin EVm_SetTMURiseTimeMeasure");
        return MSD_BAD_PARAM;
        }
    return MSD_OK;
    }

MSD_STATUS EVm_SetTMUFallTimeMeasure(const EV_Pgid& test_pins,const unsigned samples)
    {
    if (samples < MSD_TMU_MIN_SAMPLES || samples > MSD_TMU_MAX_SAMPLES)
        {
        TraceError ("Invalid number of samples passed (EVm_SetTMUFallTimeMeasure).");
        return MSD_BAD_PARAM;
        }
    
    EVm_SetTMUClkDiv(1); //default the divider to 1     
    //Create shadow object
    FXInstrumentShadow& shadow = fx_inst_shadow();
    //set measurement type in shadow
    shadow.System().SetTMUMeasureType(MSD_TMU_FALLTIME_MEASURE);
    shadow.System().SetTMUStartCmp(MSD_TMU_CMPHI_INPUT);
    shadow.System().SetTMUStopCmp(MSD_TMU_CMPLO_INPUT);
    //set number of samples in shadow
    if(samples > 1)
        {     
        shadow.System().SetTMUSamples(samples);
        }
    else
        shadow.System().SetTMUSamples(1);
    
    if(test_pins.Valid() && IsValidTmuPin(test_pins))
        {
        shadow.System().SetTMUStartEdge(MSD_TMU_FALLING_EDGE);
        shadow.System().SetTMUStopEdge(MSD_TMU_FALLING_EDGE);         
        CopyPgidToPersistent(test_pins, MSD_TMU_TEST_PIN);
        }
    else 
        {
        TraceError ("Invalid pin EVm_SetTMUFallTimeMeasure");
        return MSD_BAD_PARAM;
        }
    
    return MSD_OK;
    }

MSD_STATUS EVm_SetTMUDigitizedMeasure(const EV_Pgid& test_pins, MSD_TMU_EDGE edge, const unsigned events, MSD_TMU_DIGITIZE dig_type )
    {
    int maxEvents = MSD_TMU_MAX_TED_EVENTS;
    //int32 rev[4];
    int errval;
    bool tmuInstalled[4];
    /*
      rev[0]= tr_read_int(TPA_0, TUREV, TCH(0), &errval);
      rev[1]= tr_read_int(TPA_0, TUREV, TCH(128), &errval);     
      rev[2]= tr_read_int(TPA_0, TUREV, TCH(256), &errval);     
      rev[3]= tr_read_int(TPA_0, TUREV, TCH(384), &errval); 
    */         
    StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);  //this pointer is needed to access TMBD functions        
    
    EVm_InstalledTMUs(tmuInstalled);
    for(int i = 0; i < 4; i++)
        {
        if(tmuInstalled[i])
            {
            int slot = i * 32 + 17; //17, 49, 81, 113 
            StiTmbdfxBoard* board = tmbdfx->GetBoard(slot);                      
            
            if (board->GetTmuFPGARev() < 0x5F) 
                maxEvents = MSD_TMU_MAX_EVENTS_INTERNAL_MEMORY;
            }
        }
    //this checks to see if we have internal FPGA memory or external memory.
    
    if (events < MSD_TMU_MIN_EVENTS || events > maxEvents)
        {
        TraceError ("Invalid number of events passed (EVm_SetTMUDigitizedMeasure).");
        return MSD_BAD_PARAM;
        }
    
    //Create shadow object
    FXInstrumentShadow& shadow = fx_inst_shadow();
    //set measurement type in shadow
    shadow.System().SetTMUMeasureType(MSD_TMU_DIGITIZED_MEASURE);
    shadow.System().SetTMUDigType(dig_type);
    //set number of ted events in shadow
    shadow.System().SetTMUTEDEvents(events);
    shadow.System().SetTMUStartCmp(MSD_TMU_CMPHI_INPUT);
    shadow.System().SetTMUStopCmp(MSD_TMU_CMPHI_INPUT);
    shadow.System().SetTMUStartEdge(edge);
    shadow.System().SetTMUStopEdge(edge);
    
    if(test_pins.Valid() && IsValidTmuPin(test_pins))
        {
        CopyPgidToPersistent(test_pins, MSD_TMU_TEST_PIN);
        }
    else 
        {
        TraceError ("Invalid pin EVm_SetTMUDigitizedMeasure");
        return MSD_BAD_PARAM;
        }
    return MSD_OK;
    }


MSD_STATUS EVm_SetTMUArm(MSD_TMU_ARM arm_mode,const bool window_mode,
                         MSD_TMU_EDGE edge,const EV_Pgid& pin, const float time_delay,
                         const unsigned event_delay, std::string syncRef)
    {
    //printf("event_delay delay = %d \n \n" , event_delay);
    if (time_delay != 0.0 && time_delay != TR_NO_FLOAT && time_delay < MSD_TMU_MIN_TIME_DELAY || time_delay > MSD_TMU_MAX_TIME_DELAY )
        {
        TraceError ("Invalid time delay passed (EVm_SetTMUArm).");
        return MSD_BAD_PARAM;
        }
    
    if (event_delay != 0 && event_delay != TR_NO_FLOAT && event_delay < MSD_TMU_MIN_START_EVENT_DELAY || event_delay > MSD_TMU_MAX_START_EVENT_DELAY)
        {
        TraceError ("Invalid start event delay passed (EVm_SetTMUArm).");
        return MSD_BAD_PARAM;
        }
    
    
    //Create shadow object
    FXInstrumentShadow& shadow = fx_inst_shadow();
    
    if (window_mode)
        {
        shadow.System().SetTMUWindowMode(true);
        }
    if(arm_mode == MSD_TMU_ARM_IMMEDIATELY  ||arm_mode == MSD_TMU_ARM_ON_PATTERN_TRIGGER )
        edge =  MSD_TMU_RISING_EDGE;
    
    if(arm_mode == MSD_TMU_ARM_ON_PATTERN_TRIGGER)
        {
        if(EV_CURTP->GetActiveMSD())  //check to see if it is a msd pattern which reqires a pin to be passed in          
            if(!pin.Valid())
                {
                TraceError ("A pin is needed for Msd pattern triggers");
                return MSD_ERROR;
                }
        }
    
    if(edge ==  MSD_TMU_RISING_EDGE)
        {
        shadow.System().SetTMUArmEdge(MSD_TMU_RISING_EDGE); 
        }
    if(edge ==  MSD_TMU_FALLING_EDGE)
        {
        shadow.System().SetTMUArmEdge(MSD_TMU_FALLING_EDGE); 
        }
    //if analog pin set arm mode to direct
    shadow.System().SetTMUArmMode(arm_mode);
    shadow.System().SetTMUTimeDelay(time_delay);
    shadow.System().SetTMUEventDelay(event_delay);
    shadow.System().SetTMUSyncRef(syncRef);
    if(pin.Valid() && IsValidTmuPin(pin) )
        {
        CopyPgidToPersistent(pin, MSD_TMU_ARM_PIN);
        }
    
    
    return MSD_OK;
    }


MSD_STATUS EVm_TMUWait(const float timeout)
    {
    
    FXInstrumentShadow& shadow = fx_inst_shadow();
    bool debug_flag  =   shadow.System().GetTMUDebugFlag();
    
    MSD_STATUS sts  = MSD_OK;
    if (timeout < MSD_TMU_MIN_TIMEOUT || timeout > MSD_TMU_MAX_TIMEOUT  ) 
        {
        TraceError ("Timeout not within range (EVm_TMUWait).");
        shadow.System().SetTMUTimeout(MSD_TMU_MIN_TIMEOUT);
        }
    else
        shadow.System().SetTMUTimeout(timeout);
    
    double endtime = ev_GetTime() + timeout;
    
    int currentTMU;
    int errval;
    
    bool masterArray[NUM_FX1TMUS] ;
    shadow.System().GetTMUMasterArray(masterArray);
    
    for (currentTMU = 0; currentTMU < NUM_FX1TMUS; currentTMU++)
        {
        EV_Pgid pin = TCH(currentTMU*128);
        if(true == masterArray[currentTMU])
            {
            
            while (ev_GetTime() < endtime)
                {
                if((msd_read_int(TUCH0STAT, pin ) & 0x80000000) == 0x00000000) break;
                }    
            
            if((msd_read_int(TUCH0STAT, pin) & 0x80000000) == 0x80000000) 
                { 
                if(DEBUG_TDC_FIFO_EN)return MSD_OK;
                if(debug_flag)printf("Timeout occurred on TMU %d (EVm_TMUWait).\n", currentTMU);
                sts = MSD_TIMEOUT;
                }
            }//if master currentTMU
        }
    
    return sts;
    }

MSD_FX1_ETIC_API(MSD_STATUS EVm_TMUWaitms(const float timeout, ev_multi_boolean* timeout_bool))
    {    
    FXInstrumentShadow& shadow = fx_inst_shadow();
    MSD_STATUS sts  = MSD_OK; 
    bool debug_flag  =   shadow.System().GetTMUDebugFlag();
    const EV_Pgid& pgid =   shadow.System().GetTMUTestPins();
    EV_Pgid Pin;
    ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES) );
    ev_SiteIterator sIter( sites );
    MsdPinIterator PinLoop( pgid );   
    int test_tchan; 
    int master_start_pin_arr[NUM_FX1TMUS];
    int master_stop_pin_arr[NUM_FX1TMUS];
    shadow.System().GetTMUMasterPinArray(master_start_pin_arr);
    shadow.System().GetTMUMasterPinArrayStop(master_stop_pin_arr);
    int errval;    
    double endtime = ev_GetTime() + timeout;
    int currentTMU;
    bool masterArray[NUM_FX1TMUS] ;
    
    //    check_reg("EVm_TMUWaitms");

    for (Pin = PinLoop.Start(); !PinLoop.Done(); Pin = PinLoop.Next())
        {   
        for (ev_SiteNumber site = sIter.Start(); !sIter.Done(); site = sIter.Next())
            {
            test_tchan = Pin.GetTCResource(site);
            int leg_res_type = UTL_RESOURCE_MANAGER::instance()->GetLegacyResourceType(test_tchan);

            if ((leg_res_type == EVc_LogicPin) || (leg_res_type == EVc_HighSpeedPin))
                test_tchan = Pin.GetTCNum(site);
            
            if (timeout < MSD_TMU_MIN_TIMEOUT || timeout > MSD_TMU_MAX_TIMEOUT  ) 
                {
                TraceError ("Timeout not within range (EVm_TMUWait).");
                shadow.System().SetTMUTimeout(MSD_TMU_MIN_TIMEOUT);
                }
            else
                shadow.System().SetTMUTimeout(timeout);
            
            shadow.System().GetTMUMasterArray(masterArray);
            
            for (currentTMU = 0; currentTMU < NUM_FX1TMUS; currentTMU++)
                {
                EV_Pgid pin = TCH(currentTMU*128);
                if(test_tchan == master_start_pin_arr[currentTMU] || test_tchan == master_stop_pin_arr[currentTMU] )
                    {
                    while (ev_GetTime() < endtime)
                        {
                        if((msd_read_int( TUCH0STAT, pin) & 0x80000000) == 0x00000000) 
                            break;
                        }    
                    if((msd_read_int(TUCH0STAT, pin) & 0x80000000) == 0x80000000) 
                        {
                        if(DEBUG_TDC_FIFO_EN)return MSD_OK;
                        if(debug_flag)printf("Timeout occurred on TMU %d (EVm_TMUWait).\n", currentTMU);
                        sts = MSD_TIMEOUT;
                        timeout_bool[0][site] = true;
                        }
                    
                    int32 count2 = msd_read_int( TUTDC01CNT, ~static_cast<int>(pin));
                    if(  (count2 & 0xFFFFFF) == 0xFFFFFF)
                        sts = MSD_ERROR;
                    }//if master currentTMU  
                }//site loop
            //pin++;
            }//pin loop
        }  
	
   
    return sts;      
    }

MSD_STATUS EVm_GetTMUEventsCaptured(const EV_Pgid& pgid, int *events)
    {
    
    ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES) );
    ev_SiteIterator sIter( sites );
    MsdPinIterator start_PinLoop( pgid );
    FXInstrumentShadow& shadow = fx_inst_shadow();
    MSD_TMU_MEASURE meas_type =   shadow.System().GetTMUMeasureType();
    int pinIdx;
    EV_Pgid start_Pin;
    int errval;
    for (ev_SiteNumber site = sIter.Start(); !sIter.Done(); site = sIter.Next())
        {
        pinIdx = 0;
        for (start_Pin = start_PinLoop.Start(); !start_PinLoop.Done(); start_Pin = start_PinLoop.Next())
            {
            int start_tchan =  start_Pin.GetTCNum (site);
            if(int(start_tchan) == -1) continue;
            events[pinIdx] = msd_read_int(TUCH0EVCNT, TCH(start_tchan));
            if(meas_type == MSD_TMU_FREQUENCY_MEASURE || meas_type == MSD_TMU_PERIOD_MEASURE)
                {
                events[pinIdx] = events[pinIdx] - 1;
                }
            if(meas_type == MSD_TMU_DUTYCYCLE_MEASURE )
                {
                events[pinIdx] = (events[pinIdx] / 2) - 1;
                }   
            }
        pinIdx++;
        }
    
    return MSD_OK;
    }

MSD_STATUS EVm_GetTMUMeasurements(const EV_Pgid& pgid, ev_multi_float *measurements, ev_multi_int32 *st0_ary  , ev_multi_int32 *td0_ary)
    {   
    
    MSD_STATUS sts = MSD_OK;
    FXInstrumentShadow& shadow = fx_inst_shadow();
    
    int chanIndex; //= MakeChannelIndex (test_tchan);
    
    /********************************************************
    Check to see if we lost PLL lock.

    ********************************************************/
    int errval;
    int32 pll_lock1 = tr_read_int(TPA_0, TUCH0STAT, TCH(0), &errval); 
    pll_lock1 =  pll_lock1 & 0x4000000;
    if(1 ==pll_lock1) { TraceError ("PLL Lock was lost on TMU in crate 0 (EVm_GetTMUMeasurements).");  return MSD_ERROR;}
    int32 pll_lock2 = tr_read_int(TPA_0, TUCH0STAT, TCH(128), &errval); 
    pll_lock2 =  pll_lock1 & 0x4000000;
    if(1 ==pll_lock2) { TraceError ("PLL Lock was lost on TMU in crate 1 (EVm_GetTMUMeasurements).");  return MSD_ERROR;}
    int32 pll_lock3 = tr_read_int(TPA_0, TUCH0STAT, TCH(256), &errval); 
    pll_lock3 =  pll_lock1 & 0x4000000; 
    if(1 ==pll_lock3) { TraceError ("PLL Lock was lost on TMU in crate 2 (EVm_GetTMUMeasurements).");  return MSD_ERROR;}
    int32 pll_lock4 = tr_read_int(TPA_0, TUCH0STAT, TCH(384), &errval); 
    pll_lock4 =  pll_lock1 & 0x4000000; 
    if(1 ==pll_lock4) { TraceError ("PLL Lock was lost on TMU in crate 3 (EVm_GetTMUMeasurements).");  return MSD_ERROR;}
    
    
    ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES) );
    ev_SiteIterator sIter( sites );
    int site = sIter.Start ();
    
    MsdPinIterator PinLoop( pgid );
    EV_Pgid Pin;  //this pin is being passed into the read measurements function it can be either start or stop
    int pin_index = 0;
    int test_tchan;
    int leg_res_type;
    EV_Pgid test_pin;
    
    int periodscnt = shadow.System().GetTMUFrequencyPeriods();
    int dutyevents = 2 * periodscnt + 1;
    int eventscnt  = shadow.System().GetTMUTEDEvents();
    int  tuch0evcnt;
    
    float dutyCycleSum = TR_NO_FLOAT;
    float dutyCycle    = TR_NO_FLOAT;
    float data         = TR_NO_FLOAT;
    float time_meas    = TR_NO_FLOAT;
    
    int eventscaptured[NUM_FX1TMUS];
    sts                       = EVm_GetTMUEventsCaptured(pgid, eventscaptured);
    
    bool            mux_mode    = shadow.System().GetTMUMuxMode();
    MSD_TMU_INPUT   stcmp       = shadow.System().GetTMUStartCmp();
    MSD_TMU_INPUT   spcmp       = shadow.System().GetTMUStopCmp();
    MSD_TMU_EDGE    stedge      = shadow.System().GetTMUStartEdge();
    MSD_TMU_EDGE    spedge      = shadow.System().GetTMUStopEdge();
    MSD_TMU_MEASURE meas_type   = shadow.System().GetTMUMeasureType();
    int             event_delay = shadow.System().GetTMUEventDelay();
    bool            debug_flag  = shadow.System().GetTMUDebugFlag();
    int             samples     = shadow.System().GetTMUSamples();  //auto retrigger
    bool            isEmulating = FALSE;
    UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();

    isEmulating = StiIDriver::IsEmulating(); //check to see if we are in a simulator
    
    
    
    
    /********************************************************
    Get PGID from shadow for pin loops

    ********************************************************/
    EV_Pgid startpgid(shadow.System().GetTMUTestPins());
    EV_Pgid startPin;
    int stchan = 0;
    EV_Pgid stoppgid(shadow.System().GetTMUReferencePins());
    int spchan = 0;
    
    
    /********************************************************
    variables used when reading back the data from hardware 
    and calculating the result

    ********************************************************/
    int32 st0, td0, td1, st1,td0mask, td1mask, st0mask, st1mask, retrigoffset1mask, retrigoffset0, retrigoffset1, retrigoffset2, retrigoffset3;
    retrigoffset0 = 0;
    retrigoffset1 = 0;
    retrigoffset2 = 0;
    retrigoffset3 = 0;
    UINT slot;
    int32 offset0, offset1, startTimer0;
    float interval_data0,  interval_data1, result0, result1, edges, dutyprevedge, dutycurrentedge, dutyfirstedge, digitizeprevedge;
    edges = TR_NO_FLOAT;
    float firstedge, lastedge;
    float frequency = TR_NO_FLOAT;
    float period = TR_NO_FLOAT;
    int i, j , currentTMU, even_idx, odd_idx, maxeventscaptured, ptr;
    int    refclkdiv_val, events, periods, refclkdiv, acam_idx;
    double Tref, bin;
    i        = 0;
    j        = 0;
    currentTMU = 0;
    acam_idx   = 0;
    int32 hsdiv, startoffset1mask,startTimer1mask;
    float *measurementsToStore = NULL;
    
    
    
    /********************************************************
     //Constants for calculating measurement this is set in the TCD_setup

    ********************************************************/
    
    Tref             = TDC_TREF;  //set by 40Mhz clk
    refclkdiv        =  shadow.System().GetTMURefClkDiv();
    refclkdiv_val    =  (1<<refclkdiv); //TDC_REF_CLK_DIV; // 2^(int(refclkdiv));
    hsdiv            = shadow.System().GetTMUResolution(); //TDC_RESOLUTION; // 87 ps;    //hsdiv is set in TDC Addr 7 bits 7:0
    startoffset1mask = TDC_START_OFFSET; //(startoffset1 & 0x3FFFF); //start offset
    startTimer1mask  = shadow.System().GetTMUInternalStart(); //(startTimer1 & 0xFF); //get start timer #define 
    
    events           = shadow.System().GetTMUTEDEvents();
    periods          = shadow.System().GetTMUFrequencyPeriods();
    
    bin = (Tref * (refclkdiv_val)/(216*hsdiv));  //removed /3 for i mode bin  //TDC_START_TIMER 0XC7  //5u = 0xc7(199)  1.25u = 0x31(49)  0x 27  (39)
    
    if(debug_flag)printf("refclkdiver = %d, ",  refclkdiv_val);
    if(debug_flag)printf("restart_interval = %fus,  ",  (startTimer1mask+1)*25e-9*1e6);
    if(debug_flag)printf("bin = %fps\n",  bin*1e12);
    
    
    /**************************************

    The following lines of code are for burst 
    reads

    ***************************************/
    StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);  //this pointer is needed for burst reads
    MSD_TMU_MEASURE measType = shadow.System().GetTMUMeasureType();
    
    //pad the data array size based on measurement type.
    //SS is n*3*2 and ted is n*2*2  then round up +8
    int eventsToBurst = 1;
    if( MSD_TMU_DIGITIZED_MEASURE == measType) 
        eventsToBurst = events * 2 * 2;
    else if(MSD_TMU_DUTYCYCLE_MEASURE == measType )
        eventsToBurst = dutyevents * 2 * 2;
    else if(MSD_TMU_FREQUENCY_MEASURE == measType || MSD_TMU_PERIOD_MEASURE == measType)
        eventsToBurst = 2 * 2 * 2;  //the first 2 is the two pieces of data read back from hardware (first and last edge)
    else //single shot measurement
        eventsToBurst = 3 * 2 * samples;
    
    int32 burstPad = eventsToBurst ;  
    ULONG* dataArray = new ULONG[burstPad];  
    bool burstread = false;
    
    
    /**************************************

    MultiTMU arrays used to figure out which 
    TMU made the measurement

    ***************************************/
    bool master_arr[NUM_FX1TMUS];
    int master_start_pin_arr[NUM_FX1TMUS];
    int master_stop_pin_arr[NUM_FX1TMUS];
    shadow.System().GetTMUMasterArray(master_arr);
    shadow.System().GetTMUMasterPinArray(master_start_pin_arr);
    shadow.System().GetTMUMasterPinArrayStop(master_stop_pin_arr);
    
    //check to see if its a digital pin so we can apply the correct cal
    bool isDigitalPin[8];
    for(int tmuInput = 0; tmuInput < 8; tmuInput++)
        isDigitalPin[tmuInput] = true;
    sts = GetTMUisDigitalArray(master_arr, startpgid, stoppgid, isDigitalPin);
    
    
    LWORD active_sites;
    LWORD test_site;
    LWORD sitemask;
    
    site = sIter.Start();
    
    //calibration default
    double DutStartLength = 0.0, DutStopLength = 0.0, startCal = 0.0,stopCal = 0.0;
    int master_tmu[16];   //used for calibration figures out which TMU performed the measurement
    
    switch(shadow.System().GetTMUInputType() )
        {     
        case MSD_TMU_PIN_INPUT:  
            
            for (Pin = PinLoop.Start(); !PinLoop.Done(); Pin = PinLoop.Next())
                {
                for (site = sIter.Start(); !sIter.Done(); site = sIter.Next())
                    {
                    sitemask = 1 << (site -1);

                    test_tchan = Pin.GetTCResource (site);

                    leg_res_type = mgr->GetLegacyResourceType(test_tchan);
                    if ((leg_res_type == EVc_LogicPin) || (leg_res_type == EVc_HighSpeedPin))
                    {
                    	test_tchan =  Pin.GetTCNum(site);
                    }

                    if ( EVm_IsTMUChan(test_tchan) ) chanIndex = MakeChannelIndex (test_tchan);
                    else 
                        chanIndex = test_tchan;
                    
                    for(currentTMU = 0; currentTMU < NUM_FX1TMUS; currentTMU++)
                        {
                        slot = (currentTMU * 32 + 17);
                        int startPinIdx = currentTMU*2;  //used when applying cal numbers we need to check if its a digital or AFE pin
                        int stopPinIdx  = currentTMU*2+1;
                        if(test_tchan == master_start_pin_arr[currentTMU] || test_tchan == master_stop_pin_arr[currentTMU] )        
                            {   //this allows the use to pass in either the reference or test pin to be read
                            int tmu_chan = currentTMU*128;  //pass slot number of TMU to tr_read_int
                            maxeventscaptured = msd_read_int(TUCH0EVCNT, TCH(tmu_chan));
                            
                            //check to see if this tmu timed out 
                            if((msd_read_int( TUCH0STAT, TCH(tmu_chan)) & 0x80000000) == 0x80000000) 
                                {
                                if(debug_flag)printf("Timeout occurred on TMU %d (EVm_TMUWait).\n", currentTMU);
                                measurements[pin_index][site] = (float)1e127;//shows up as ** in cadence //TR_NO_FLOAT;  
                                
                                }
                            else
                                {
                                
                                //calibration
                                if(shadow.System().GetTMUStartEdge() == MSD_TMU_RISING_EDGE)
                                    {
                                    even_idx = FirstRising_Rising;
                                    odd_idx = FirstRising_Falling;
                                    }  //(shadow.System().GetTMUStartEdge() == MSD_TMU_RISING_EDGE
                                else
                                    {
                                    even_idx = FirstFalling_Falling;
                                    odd_idx = FirstFalling_Rising;
                                    }  //else 
                                
                                
                                //**********************************************************
                                //
                                // Read retrigger offset from all TDCs if Muxed mode
                                // 
                                // *********************************************************
                                bool muxMode =    shadow.System().GetTMUMuxMode();
                                if(muxMode) 
                                    {
                                    retrigoffset0 = tr_read_int(TPA_0,TUTDC0AD10, ~tmu_chan, &errval); //get offset for TDC0
                                    retrigoffset1 = tr_read_int(TPA_0,TUTDC1AD10, ~tmu_chan, &errval); //get offsetf or TDC1                                                                                                                          
                                    retrigoffset2 = tr_read_int(TPA_0,TUTDC2AD10, ~tmu_chan, &errval); //get offset for TDC2;                                                                                                                         
                                    retrigoffset3 = tr_read_int(TPA_0,TUTDC3AD10, ~tmu_chan, &errval); //get offset  for TDC3
                                    }
                                else
                                    {
                                    retrigoffset1 = tr_read_int(TPA_0,TUTDC1AD10, ~tmu_chan, &errval); //if not mux mode then read from TDC1
                                    retrigoffset1 = tr_read_int(TPA_0,TUTDC1AD10, ~tmu_chan, &errval); //if not mux mode then read from TDC1
                                    
                                    retrigoffset0 = 0x0;                                                                                                                          
                                    retrigoffset2 = 0x0;                                                                                                                         
                                    retrigoffset3 = 0x0;
                                    }                            
                                
                                
                                //add loop here for the number or Samples or auto-retriggers we performed.
                                switch(measType)
                                    {
                                    case MSD_TMU_DIGITIZED_MEASURE:
                                        
                                        if(!measurementsToStore)  measurementsToStore = new float[eventscnt];
                                        //default the values to TR_NO_FLOAT
                                        for(int eve = 0; eve < eventscnt ; eve++)
                                            {
                                            measurements[eve][site] = TR_NO_FLOAT;
                                            } //int eve = 0; eve < eve
                                        
                                        if (eventscnt != maxeventscaptured)
                                            {
                                            if(debug_flag)printf("number of events captured not equal to events requested on TMU %d \n", j);
                                            //return MSD_ERROR;
                                            }
                                        
                                        
                                        //**********************************************************
                                        //
                                        // Read burst functionality
                                        // 
                                        // *********************************************************
                                              
                                        if (10 < maxeventscaptured  && tmbdfx->FxTMUGoodForBurst(slot)) 
                                            {
                                            if(!isEmulating) 
                                                sts = TMUDoBurstRead(currentTMU, burstPad, dataArray);
                                            burstread =true;
                                            }
                                        
                                        
                                        //loop through the number of events read the data from the FPGA 
                                        digitizeprevedge = 0;
                                        ptr = 0;
                                        for( int numevents = 0;  numevents < eventscnt; numevents++ )           
                                            {
                                            if(debug_flag)printf("maxeventscaptured = %d \n", maxeventscaptured); 
                                            if(!isEmulating) 
                                                if(ptr > maxeventscaptured*8){ TraceError ("Burst data pointer is larger than # events in Data Array"); return MSD_ERROR;}
                                            
                                            if(muxMode)
                                                {
                                                switch(numevents % 4)  
                                                    {
                                                    case 0:
                                                        retrigoffset1mask = (retrigoffset0 & 0x1FFFF);
                                                        break;
                                                    case 1:
                                                        retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                        break;
                                                    case 2:
                                                        retrigoffset1mask = (retrigoffset2 & 0x1FFFF);
                                                        break;
                                                    case 3:
                                                        retrigoffset1mask = (retrigoffset3 & 0x1FFFF);
                                                        break;
                                                    default:
                                                        retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                        break;                                                          
                                                        
                                                    }//switch
                                                }//if mux mode
                                            else                                                                    
                                                retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                            
                                            if (burstread) 
                                                st0 = dataArray[ptr]; 
                                            else    
                                                st0 = tr_read_int(TPA_0,TUTDC1ST0, ~tmu_chan, &errval);  //get time interval data
                                            
                                            if (burstread)
                                                td0 =  dataArray[ptr + 1];
                                            else   
                                                td0 = tr_read_int(TPA_0,TUTDC1TD0, ~tmu_chan, &errval);  //get time interval data   
                                            
                                            td0mask = (td0 & 0x1FFFF);
                                            st0mask = (st0 & 0x3FFFFFF);
                                            if(st0_ary != NULL) st0_ary[numevents][site] = st0mask;
                                            
                                            if(td0_ary != NULL) td0_ary[numevents][site] = td0mask;
                                            
                                            if(debug_flag)printf("retrigoffset1mask = %d,        ", retrigoffset1mask);
                                            if(debug_flag)printf("st0mask = %d,        ", st0mask);
                                            if(debug_flag)printf("td0mask = %d\n", td0mask);
                                            //if its the first measurement and the event delay is zero we do not want to cal it
                                            if((event_delay == 0)  && (numevents == 0))
                                                { //don't cal 1st edge of digitized measurement
                                                edges = td0mask  * bin; 
                                                } //if eventdelay is zero
                                            else  //cal 
                                                {    //if the restart count in the TDC is not equal to zero we need to add that time to the measurement
                                                
                                                if(st0mask > 0)
                                                    {
                                                    interval_data0 = ((td0mask - startoffset1mask)  + retrigoffset1mask)* bin;
                                                    result0  = ( (st0mask - 1) * (startTimer1mask + 1) * Tref);
                                                    edges = result0 + interval_data0;
                                                    }//if stomask
                                                else 
                                                    {
                                                    edges = ((td0mask - startoffset1mask) * bin);
                                                    } //else
                                                
                                                
                                                
                                                if (! ((numevents + event_delay) % 2) ) //even index
                                                    {
                                                    if(mux_mode)
                                                        {
                                                        if ( i > 0 ) acam_idx = ((( numevents + event_delay) / 2)%4);
                                                        else acam_idx = 0;
                                                        if(mycal.TED160_offset[currentTMU][even_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                            edges  = edges  - mycal.TED160_offset[currentTMU][even_idx][acam_idx]; 
                                                        }
                                                    else   
                                                        {
                                                        if(mycal.TED_offset[currentTMU][even_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                            edges  = edges  - mycal.TED_offset[currentTMU][even_idx];
                                                        }
                                                    }//if (! (numevents % 2) )
                                                else //odd index
                                                    {
                                                    if(mux_mode)
                                                        {
                                                        if ( i > 1 ) acam_idx = ((( (numevents + event_delay ) - 1 ) /  2) % 4 );
                                                        else acam_idx = 0;
                                                        if(mycal.TED160_offset[currentTMU][odd_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                            edges  = edges  - mycal.TED160_offset[currentTMU][odd_idx][acam_idx];
                                                        }
                                                    else
                                                        {
                                                        if(mycal.TED_offset[currentTMU][odd_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                            edges  = edges  - mycal.TED_offset[currentTMU][odd_idx];
                                                        }//else 
                                                    }//else //odd index
                                                }//else cal
                                            
                                            if(MSD_TMU_RELATIVE == shadow.System().GetTMUDigType())
                                                {
                                                if( 1 <= numevents)
                                                    {
                                                    measurements[numevents][site] = edges - digitizeprevedge;
                                                    measurementsToStore[numevents] = digitizeprevedge;
                                                    }
                                                else 
                                                    {
                                                    measurements[numevents][site] = 0.0; //edges;
                                                    measurementsToStore[numevents] = 0.0;
                                                    }
                                                }
                                            else
                                                {
                                                measurements[numevents][site] = edges;
                                                measurementsToStore[numevents] = edges;
                                                } 
                                            
                                            digitizeprevedge = edges;
                                            
                                            ptr = ptr + 2;
                                            }//for events captured
                                        //for(int numevents =0 ; numevents < eventscnt; numevents++) measurements[i] = measurements[i] - measurements[i-1]
                                        EVm_StoreTMUMeasResults(test_tchan, TR_NO_INT,measurementsToStore, eventscnt );
                                        
                                        if(debug_flag)
                                            {
                                            //  printf("edges digitized= %d   \n" ,eventscaptured[master_pin]);
                                            if(shadow.System().GetTMUStartEdge() == MSD_TMU_RISING_EDGE) printf("first edge is rising  \n" );
                                            else printf("first edge is falling  \n" );
                                            } //if debug
                                        
                                        break;     //break     digitize
                                        
                                        
                                    case MSD_TMU_DUTYCYCLE_MEASURE:
                                        
                                        if(debug_flag)printf("Dutycycle measurement read\n          ");
                                        dutyprevedge = 0.0;
                                        dutycurrentedge = 0.0;
                                        dutyCycleSum = 0.0;
                                        dutyfirstedge = 0.0;
                                        edges = 0.0;
                                        
                                        if(!measurementsToStore) 
                                            measurementsToStore = new float[1];
                                        //**********************************************************
                                        //
                                        // Read burst functionality
                                        // 
                                        // *********************************************************
                                              
                                        if (BURST_READ_EVENTS < dutyevents  && tmbdfx->FxTMUGoodForBurst(slot)) 
                                            {
                                            if(!isEmulating) sts = TMUDoBurstRead(currentTMU, burstPad, dataArray);
                                            if(debug_flag)printf("burst pad = %d \n", burstPad);
                                            burstread =true;
                                            }
                                        
                                        ptr = 0; 
                                        
                                        for(i =0 ; i < dutyevents; i++)              
                                            {
                                            //ST0
                                            if( burstread) 
                                                {
                                                st0 = dataArray[ptr];  //get time interval data                                    
                                                td0 = dataArray[ptr + 1];   //get time interval data                                  
                                                }//if burst read
                                            else 
                                                {
                                                st0 = tr_read_int(TPA_0, TUTDC1ST0, ~tmu_chan, &errval);  //get time interval data                                     
                                                td0 = tr_read_int(TPA_0, TUTDC1TD0, ~tmu_chan, &errval);  //get time interval data  
                                                }  //else not burst read
                                            
                                            if(debug_flag)printf("st0 = %X,        ", st0);
                                            if(debug_flag)printf("  td0 =  %X \n", td0); 
                                            td0mask = (td0 & 0x1FFFF);
                                            st0mask = (st0 & 0x3FFFFFF);
                                            if (st0_ary != NULL) st0_ary[i][site] = st0mask;
                                            if (td0_ary != NULL) td0_ary[i][site] = td0mask;
                                            
                                            if(muxMode)
                                                {
                                                switch(i % 4)  
                                                    {
                                                    case 0:
                                                        retrigoffset1mask = (retrigoffset0 & 0x1FFFF);
                                                        break;
                                                    case 1:
                                                        retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                        break;
                                                    case 2:
                                                        retrigoffset1mask = (retrigoffset2 & 0x1FFFF);
                                                        break;
                                                    case 3:
                                                        retrigoffset1mask = (retrigoffset3 & 0x1FFFF);
                                                        break;
                                                    default:
                                                        retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                        break;                                                    
                                                        
                                                    }//switch
                                                }//if mux mode
                                            else                                                                    
                                                retrigoffset1mask = (retrigoffset1 & 0x1FFFF); 
                                            
                                            if(debug_flag)printf("  retrigoffset1mask = %d,        ", retrigoffset1mask);
                                            if(debug_flag)printf("st0mask = %d,        ", st0mask);
                                            if(debug_flag)printf("  td0mask =  %d\n", td0mask); 
                                            
                                            
                                            if((event_delay== 0)  && (i == 0))
                                                {
                                                //don't cal 1st edge   get start offset delay from TDC regsiter 
                                                dutyfirstedge = td0mask  * bin;  
                                                } //if event delay
                                            
                                            else
                                                {
                                                if(st0mask > 0)
                                                    {
                                                    interval_data0 = ((td0mask - startoffset1mask)  + retrigoffset1mask)* bin;
                                                    result0  = ( (st0mask - 1) * (startTimer1mask + 1) * Tref);
                                                    edges = result0 + interval_data0;
                                                    if(debug_flag)printf("    st0 > 0 edges = %7.5f   " ,edges*1e9);
                                                    }  //if stomask >0
                                                else 
                                                    {
                                                    edges = ((td0mask - startoffset1mask) * bin);
                                                    if(debug_flag)printf("    st0 = 0 edges = %7.5f   " ,edges*1e9);
                                                    
                                                    } //else(st0mask < 0)
                                                
                                                if (! (i % 2) ) //if an even edge
                                                    {
                                                    if(mux_mode)
                                                        {
                                                        if ( i > 0) acam_idx = (( ( i + event_delay) / 2  )  %4  );
                                                        else acam_idx = 0;
                                                        if(mycal.TED160_offset[currentTMU][even_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                            dutyprevedge  = edges- mycal.TED160_offset[currentTMU][even_idx][acam_idx]; 
                                                        else dutyprevedge  = edges;
                                                        }
                                                    else     
                                                        {
                                                        if(mycal.TED_offset[currentTMU][even_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                            dutyprevedge  = edges - mycal.TED_offset[currentTMU][even_idx];
                                                        else dutyprevedge  = edges;
                                                        }
                                                    if(0 == i) dutyfirstedge = dutyprevedge;
                                                    }
                                                else  //else odd edge
                                                    {
                                                    if(mux_mode)
                                                        {
                                                        if ( i > 1 ) acam_idx = (((  ( i + event_delay)  - 1 )  /2  ) %4 );
                                                        else acam_idx = 0;
                                                        if(mycal.TED160_offset[currentTMU][odd_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                            dutycurrentedge  = edges - mycal.TED160_offset[currentTMU][odd_idx][acam_idx]; 
                                                        else dutycurrentedge  = edges;
                                                        if(debug_flag)printf("     dutycurrentedge(1) = %7.5f   " ,dutycurrentedge*1e9);
                                                        
                                                        }
                                                    else
                                                        {
                                                        if(mycal.TED_offset[currentTMU][odd_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                            dutycurrentedge  = edges - mycal.TED_offset[currentTMU][odd_idx];
                                                        else dutycurrentedge  = edges;
                                                        if(debug_flag)printf("     dutycurrentedge(2) = %7.5f   " ,dutycurrentedge*1e9);
                                                        
                                                        
                                                        }//else not mux
                                                    if(debug_flag)printf("     dutyprevedge = %7.5f   " ,dutyprevedge*1e9);
                                                    dutyCycleSum  += (dutycurrentedge - dutyprevedge); 
                                                    if(debug_flag)printf("     dutyCycleSum = %7.5f   " ,dutyCycleSum*1e9);
                                                    }//else odd edge
                                                }//else
                                            if(debug_flag)printf(" edges = %7.5f " ,edges*1e9);   
                                            if(debug_flag)printf("        i = %d \n" ,i);
                                            ptr = ptr + 2;   
                                            } //(2 * periods + 1)
                                        dutyCycle = (dutyCycleSum*100)/(edges - dutyfirstedge) ;  //Thigh/Ttotal
                                        measurements[pin_index][site] = dutyCycle;
                                        measurementsToStore[0] = dutyCycle;
                                        
                                        EVm_StoreTMUMeasResults(test_tchan, TR_NO_INT,measurementsToStore, 1); //we only capture one sample 
                                        
                                        
                                        if(debug_flag)printf(" dutyCycleSum = %7.5f " ,dutyCycleSum*1e9);
                                        if(debug_flag)printf("         dutyCycle = %7.5f \n" ,dutyCycle*1e9);   
                                        break;     //end dutycycle
                                        
                /////////////////FREQUENCY          
                                    case MSD_TMU_FREQUENCY_MEASURE:
                                                
                                        if(debug_flag)printf("Frequency measurement read on pin   \n          ");
                                        if(!measurementsToStore) measurementsToStore = new float[1];
                                        tuch0evcnt = tr_read_int(TPA_0, TUCH0EVCNT, ~tmu_chan, &errval);
                                        //if(debug_flag)printf("events skipped by FPGA  %d \n" ,tuch0evcnt);
                                        tuch0evcnt -= 1;
                                        
                                        st0 = tr_read_int(TPA_0, TUTDC1ST0,  ~tmu_chan, &errval);  //get time interval data
                                        td0 = tr_read_int(TPA_0, TUTDC1TD0,  ~tmu_chan, &errval);  //get time interval data
                                        
                                        td0mask = (td0 & 0x1FFFF);
                                        st0mask = (st0 & 0x3FFFFFF);
                                        if(debug_flag)printf("st0mask = %d,        ", st0mask);
                                        if(debug_flag)printf("  td0mask =  %d\n", td0mask); 
                                        
                                        if(event_delay== 0)
                                            {
                                            //don't cal 1st edge 
                                            firstedge = td0mask * bin;
                                            if(debug_flag) printf("shadow.System().GetTMUEventDelay() == 0       \n "); 
                                            
                                            }//f(shadow.System().GetTMUEventDelay() == 0)
                                        else //event delay
                                            {
                                            if(muxMode)
                                                {
                                                switch(event_delay % 4)  
                                                    {
                                                    case 0:
                                                        retrigoffset1mask = (retrigoffset0 & 0x1FFFF);
                                                        break;
                                                    case 1:
                                                        retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                        break;
                                                    case 2:
                                                        retrigoffset1mask = (retrigoffset2 & 0x1FFFF);
                                                        break;
                                                    case 3:
                                                        retrigoffset1mask = (retrigoffset3 & 0x1FFFF);
                                                        break;
                                                    default:
                                                        retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                        break;             
                                                    }//switch
                                                }//if mux mode
                                            else                                                                    
                                                retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                            
                                            if(debug_flag)printf(" first edge retrigoffset1mask = %d,       \n ", retrigoffset1mask);
                                            if(st0mask > 0)
                                                {
                                                interval_data0 = ((td0mask - startoffset1mask)  + retrigoffset1mask)* bin;
                                                result0  = ( (st0mask - 1) * (startTimer1mask + 1) * Tref);
                                                firstedge = result0 + interval_data0;
                                                } //if(st0mask > 0
                                            else 
                                                {
                                                firstedge = ( td0mask - startoffset1mask) * bin;
                                                if(debug_flag)printf("st0mask ! > 0 ");
                                                } //else (st0mask < 0)
                                            
                                            if(mux_mode)
                                                {
                                                acam_idx = ((  event_delay  )  %4  );
                                                if(mycal.TED160_offset[currentTMU][even_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                                    firstedge  = firstedge  - mycal.TED160_offset[currentTMU][even_idx][acam_idx]; 
                                                }
                                            else
                                                {
                                                if(mycal.TED_offset[currentTMU][even_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                                    firstedge  = firstedge  - mycal.TED_offset[currentTMU][even_idx];
                                                }
                                            
                                            } //else not first edge
                                        
                                        st1 = tr_read_int(TPA_0, TUTDC1ST1, ~tmu_chan, &errval);  //get time interval data
                                        td1 = tr_read_int(TPA_0, TUTDC1TD1, ~tmu_chan, &errval);  //get time interval data
                                        
                                        st1mask = (st1 & 0x3FFFFFF);   
                                        td1mask = (td1 & 0x1FFFF); 
                                        if(debug_flag)printf("st1mask = %d,        ", st1mask);
                                        if(debug_flag)printf("  td1mask =  %d\n", td1mask); 
                                        
                                        //read the retrigger offset for the tdc that made the second edge measurement
                                        if(muxMode)
                                            {
                                            switch(( ( eventscaptured[currentTMU] + event_delay) + 1 )  %4 )  
                                                {
                                                case 0:
                                                    retrigoffset1mask = (retrigoffset0 & 0x1FFFF);
                                                    break;
                                                case 1:
                                                    retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                    break;
                                                case 2:
                                                    retrigoffset1mask = (retrigoffset2 & 0x1FFFF);
                                                    break;
                                                case 3:
                                                    retrigoffset1mask = (retrigoffset3 & 0x1FFFF);
                                                    break;
                                                default:
                                                    retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                    break;            
                                                }//switch
                                            }//if mux mode
                                        else                                                                    
                                            retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                        
                                        if(debug_flag)printf("  retrigoffset1mask = %d,        \n", retrigoffset1mask);
                                        
                                        
                                        if(st1mask > 0)
                                            {
                                            interval_data1 = (( td1mask - startoffset1mask)   + retrigoffset1mask) * bin;
                                            result1  = ( (st1mask -1) * (startTimer1mask + 1) * Tref);
                                            lastedge = result1 + interval_data1;
                                            
                                            } //if(st1mask > 0)
                                        else 
                                            {
                                            if(debug_flag) printf("**********  st1mask is 0 \n");
                                            lastedge = ( td1mask - startoffset1mask) * bin;
                                            } //else 
                                        
                                        if(mux_mode)
                                            {
                                            acam_idx = ((  ( eventscaptured[currentTMU] + event_delay)  )  %4  );
                                            if(mycal.TED160_offset[currentTMU][even_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                                lastedge  = lastedge  - mycal.TED160_offset[currentTMU][even_idx][acam_idx]; 
                                            }
                                        else
                                            {
                                            if(mycal.TED_offset[currentTMU][even_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                                lastedge  = lastedge  - mycal.TED_offset[currentTMU][even_idx];
                                            }
                                        frequency = periods/(lastedge - firstedge);
                                        if(debug_flag)printf("  periods =  %d", periods);
                                        if(debug_flag)printf("  firstedge =  %7.3fns", firstedge*1e9);
                                        if(debug_flag)printf("  lastedge =  %7.3fns", lastedge*1e9);
                                        if(debug_flag)printf("  frequency =  %7.3f\n", frequency);
                                        
                                        measurements[pin_index][site]= (frequency * shadow.System().GetTMUPrescaler());
                                        measurementsToStore[0] = measurements[pin_index][site];
                                        EVm_StoreTMUMeasResults(test_tchan, TR_NO_INT,measurementsToStore, 1);  //we only capture 1 sample
                                        
                                        break;   //break freq meas
                                        
          /////////////////PERIOD
                                    case MSD_TMU_PERIOD_MEASURE:
                                        if(debug_flag)printf("Period measurement read\n          ");
                                        if(!measurementsToStore) measurementsToStore = new float[1];
                                        tuch0evcnt = tr_read_int(TPA_0, TUCH0EVCNT, ~tmu_chan, &errval);
                                        //if(debug_flag)printf("events skipped by FPGA  %d \n" ,tuch0evcnt);
                                        tuch0evcnt -= 1;
                                        
                                        st0 = tr_read_int(TPA_0, TUTDC1ST0, ~tmu_chan, &errval);  //get time interval data
                                        td0 = tr_read_int(TPA_0, TUTDC1TD0, ~tmu_chan, &errval);  //get time interval data
                                        
                                        td0mask = (td0 & 0x1FFFF);
                                        st0mask = (st0 & 0x3FFFFFF);
                                        
                                        //FIX FOR CAL!!!!!!
                                        
                                        if(event_delay== 0)
                                            {
                                            //don't cal 1st edge
                                            //get start offset delay from TDC regsiter 
                                            //if ted cal                               //DONT CAL FIRST EDGE
                                            firstedge = td0mask  * bin;
                                            }//f(shadow.System().GetTMUEventDelay() == 0)
                                        else
                                            {
                                            if(muxMode)
                                                {
                                                switch((eventscaptured[currentTMU]+1) %4)  
                                                    {
                                                    case 0:
                                                        retrigoffset1mask = (retrigoffset0 & 0x1FFFF);
                                                        break;
                                                    case 1:
                                                        retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                        break;
                                                    case 2:
                                                        retrigoffset1mask = (retrigoffset2 & 0x1FFFF);
                                                        break;
                                                    case 3:
                                                        retrigoffset1mask = (retrigoffset3 & 0x1FFFF);
                                                        break;
                                                    default:
                                                        retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                        break;             
                                                    }//switch
                                                }//if mux mode
                                            else                                                                    
                                                retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                            
                                            if(st0mask > 0)
                                                {
                                                interval_data0 = ((td0mask - startoffset1mask)  + retrigoffset1mask)* bin;
                                                result0  = ( (st0mask - 1) * (startTimer1mask + 1) * Tref);
                                                firstedge = result0 + interval_data0;
                                                } //if(st0mask > 0
                                            else 
                                                {
                                                firstedge = ((td0mask - startoffset1mask) * bin);
                                                } //else
                                            
                                            
                                            if(mux_mode)
                                                {
                                                acam_idx = ((  event_delay  )  %4  );
                                                if(mycal.TED160_offset[currentTMU][even_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                                    firstedge  = firstedge  - mycal.TED160_offset[currentTMU][even_idx][acam_idx]; 
                                                }
                                            else
                                                {
                                                if(mycal.TED_offset[currentTMU][even_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                                    firstedge  = firstedge  - mycal.TED_offset[currentTMU][even_idx];
                                                }
                                            
                                            } //else not first edge
                                        
                                        st1 = tr_read_int(TPA_0, TUTDC1ST1, ~tmu_chan, &errval);  //get time interval data
                                        td1 = tr_read_int(TPA_0, TUTDC1TD1, ~tmu_chan, &errval);  //get time interval data
                                        
                                        st1mask = (st1 & 0x3FFFFFF);   
                                        td1mask = (td1 & 0x1FFFF);   
                                        
                                        //read the retrigger offset for the tdc that made the second edge measurement
                                        if(muxMode)
                                            {
                                            switch(eventscaptured[currentTMU]  %4)  
                                                {
                                                case 0:
                                                    retrigoffset1mask = (retrigoffset0 & 0x1FFFF);
                                                    break;
                                                case 1:
                                                    retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                    break;
                                                case 2:
                                                    retrigoffset1mask = (retrigoffset2 & 0x1FFFF);
                                                    break;
                                                case 3:
                                                    retrigoffset1mask = (retrigoffset3 & 0x1FFFF);
                                                    break;
                                                default:
                                                    retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                    break;             
                                                }//switch
                                            }//if mux mode
                                        else                                                                    
                                            retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                        
                                        if(st1mask > 0)
                                            {
                                            interval_data1 = ((td1mask - startoffset1mask)   + retrigoffset1mask)* bin;
                                            result1  = ( (st1mask - 1) * (startTimer1mask + 1) * Tref);
                                            lastedge = result1 + interval_data1;
                                            } //if(st1mask > 0)
                                        else 
                                            {
                                            lastedge = ((td1mask - startoffset1mask) * bin);
                                            } //else 
                                        
                                        if(mux_mode)
                                            {
                                            acam_idx = ((  ( eventscaptured[currentTMU] + event_delay)  )  %4  );
                                            if(mycal.TED160_offset[currentTMU][even_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                                lastedge  = lastedge  - mycal.TED160_offset[currentTMU][even_idx][acam_idx]; 
                                            }
                                        else
                                            {
                                            if(mycal.TED_offset[currentTMU][even_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                                lastedge  = lastedge  - mycal.TED_offset[currentTMU][even_idx];
                                            }
                                        
                                        period = ((lastedge - firstedge) / periods);
                                        
                                        //CALIBRATION   
                                        //Calibrated measurement = Raw Measurement + (DUT Length for Stop Input - 
                                        //DUT Length for Start Input) + (Cal Value for Stop Input - Cal Value for 
                                        //Start Input) 
                                        
                                        measurements[pin_index][site] = (period / shadow.System().GetTMUPrescaler());
                                        measurementsToStore[0] = measurements[pin_index][site];
                                        EVm_StoreTMUMeasResults(test_tchan, TR_NO_INT,measurementsToStore, 1 ); //we only capture one sample
                                        
                                        //if(debug_flag)printf("periods avereged= %d   \n" ,tuch0evcnt); 
                                        
                                        break;   //break period meas
                                                        
                                                        
                                    default:
                                        //Calibrated measurement = Raw Measurement + (DUT Length for Stop Input - 
                                        //DUT Length for Start Input) + (Cal Value for Stop Input - Cal Value for 
                                        //Start Input)
                                        
                                        
                                        data = TR_NO_FLOAT;
                                        //default the values to TR_NO_FLOAT
                                        for(int sample_num = 0; sample_num < samples ; sample_num++)
                                            {
                                            measurements[sample_num][site] = TR_NO_FLOAT;
                                            } //int eve = 0; 
                                        
                                        
                                        if(debug_flag)printf("GetMeasurementRmode\n          ");
                                        //**********************************************************
                                              //
                                              // Read burst functionality
                                              // 
                                              // *********************************************************
                                              
                                              if (BURST_READ_EVENTS < samples  && tmbdfx->FxTMUGoodForBurst(slot)) 
                                              {
                                              if(!isEmulating) sts = TMUDoBurstRead(currentTMU, burstPad, dataArray);
                                              if(debug_flag)printf("burst pad = %d \n", burstPad);
                                              burstread =true;
                                              }
                                        if(!measurementsToStore) measurementsToStore = new float[samples];
                                        for(int num_samples = 0; num_samples < samples; num_samples++)
                                            {   
                                            
                                            //for each site we need to get the next start pin
                                            
                                            MsdPinIterator stPinLoop( startpgid );
                                            startPin = stPinLoop.Start();
                                            stchan = startPin.GetTCResource (site);
                                            
                                            leg_res_type = mgr->GetLegacyResourceType(stchan);
                                            if ((leg_res_type == EVc_LogicPin) || (leg_res_type == EVc_HighSpeedPin))
                                            {
                                            	stchan =  startPin.GetTCNum(site);
                                            }

                                            if(meas_type == MSD_TMU_DELAY_MEASURE)
                                                {
                                                MsdPinIterator spPinLoop( stoppgid );
                                                EV_Pgid stopPin = spPinLoop.Start();
                                                spchan = stchan;  //swap these pins so the cal is on the correct pin
                                                stchan = stopPin.GetTCResource (site);

                                                leg_res_type = mgr->GetLegacyResourceType(stchan);
                                                if ((leg_res_type == EVc_LogicPin) || (leg_res_type == EVc_HighSpeedPin))
                                                {
                                                	stchan =  stopPin.GetTCNum(site);
                                                }

                                                //EV_Pgid startpgid(shadow.System().GetTMUTestPins());
                                                //Start is defined above to be the test pin and in a delay measurement this is Stop
                                                
                                                }
                                            else
                                                {
                                                spchan = stchan;
                                                }
                                            if(debug_flag) printf("stchan = %d \n", stchan);
                                            if(debug_flag) printf("spchan = %d \n", spchan);
                                            
                                            TMUEdgeMode  stedgemode;
                                            TMUEdgeMode  spedgemode;
                                            if(stcmp == MSD_TMU_CMPHI_INPUT)
                                                { 
                                                if( stedge == MSD_TMU_RISING_EDGE)
                                                    stedgemode = TMUEdgeMode_VOHr;
                                                else
                                                    stedgemode = TMUEdgeMode_VOHf;
                                                }
                                            else
                                                {
                                                if( stedge == MSD_TMU_RISING_EDGE)
                                                    stedgemode = TMUEdgeMode_VOLr;
                                                else
                                                    stedgemode = TMUEdgeMode_VOLf;
                                                }
                                            if(spcmp == MSD_TMU_CMPHI_INPUT)
                                                { 
                                                if( spedge == MSD_TMU_RISING_EDGE)
                                                    spedgemode =TMUEdgeMode_VOHr;
                                                else
                                                    spedgemode = TMUEdgeMode_VOHf;
                                                }
                                            else
                                                {
                                                if( spedge == MSD_TMU_RISING_EDGE)
                                                    spedgemode = TMUEdgeMode_VOLr;
                                                else
                                                    spedgemode = TMUEdgeMode_VOLf;
                                                }           
                                            
                                            if(debug_flag)  printf("\nMASTER %d performing read\n", currentTMU);
                                            data = GetMeasurementRmode(&sts, tmu_chan, burstread , num_samples, dataArray);     
                                            if(debug_flag) printf("data in read function %7.8f\n",data*1e9);          
                                            
                                            MSD_TMU_DIGITAL_DIRECTION start_dir = shadow.System().GetTMUStartDir();
                                            MSD_TMU_DIGITAL_DIRECTION stop_dir = shadow.System().GetTMUStopDir();

                                            double start_length = 0.0;
                                            double stop_length = 0.0;    
                                            
                                            if(IsDigitalPin(stchan)) start_length = loadBoardLengths[stchan];
                                            if(IsDigitalPin(spchan))  stop_length = loadBoardLengths[spchan];

                                            
                                            if( MSD_TMU_DELAY_MEASURE == meas_type )
                                                {
                                                if(IsDigitalPin(stchan) && ( TR_NO_FLOAT !=  start_length || MSD_TMU_DIGITAL_DRIVE != start_dir ) )
                                                    DutStartLength = start_length;
                                                else DutStartLength = 0; 

                                                if(IsDigitalPin(spchan) && ( TR_NO_FLOAT !=  stop_length || MSD_TMU_DIGITAL_DRIVE != stop_dir ) )
                                                    DutStopLength = stop_length;
                                                else DutStopLength = 0;
                                                
                                                if(debug_flag)
                                                    {
                                                    printf("DutStartLength = %7.8f\n",DutStartLength*1e9);
                                                    printf("DutStopLength = %7.8f\n", DutStopLength*1e9);
                                                    }
                                                
                                                }//if meas_type == delay                                 
                                            
                                            
                                            // if(mycal.digital_input[k][TMUInput_Start][stedgemode][stchan] != TR_NO_FLOAT  && isDigitalPin[startPinIdx])
                                            if(mycal.digital_input[currentTMU][TMUInput_Start][stedgemode][stchan] != TR_NO_FLOAT  && IsDigitalPin(stchan))
                                                {
                                                startCal = mycal.digital_input[currentTMU][TMUInput_Start][stedgemode][stchan] ;
                                                if(debug_flag)printf("startcal [%d] [%d] [%d] [%d] = %7.8fns \n ", currentTMU, TMUInput_Start, stedgemode, stchan, startCal*1e9);                                          
                                                }
                                            else
                                                {
                                                if(debug_flag)printf("no start cal data \n");
                                                startCal = 0;                                              
                                                }
                                            
                                            
                                            // if(mycal.digital_input[k][TMUInput_Stop][spedgemode][spchan] != TR_NO_FLOAT && isDigitalPin[stopPinIdx] )
                                            if(mycal.digital_input[currentTMU][TMUInput_Stop][spedgemode][spchan] != TR_NO_FLOAT && IsDigitalPin(spchan) )
                                                {
                                                stopCal = mycal.digital_input[currentTMU][TMUInput_Stop][spedgemode][spchan] ;
                                                if(debug_flag)printf("stopcal [%d] [%d] [%d] [%d] = %7.8fns \n ", currentTMU, TMUInput_Stop, spedgemode, spchan, stopCal*1e9);                                              
                                                
                                                }
                                            else
                                                {
                                                if(debug_flag)printf("no stop cal data \n");
                                                stopCal = 0;
                                                if(debug_flag)printf("stopcal [%d] [%d] [%d] [%d] = %7.8fns \n ", currentTMU, TMUInput_Stop, spedgemode, spchan, stopCal*1e9);                                        
                                                }
                                            
                                            
                                            measurements[num_samples][site] =  data  + (DutStopLength - DutStartLength) + (stopCal - startCal);
                                            measurementsToStore[num_samples] = measurements[num_samples][site];
                                            if ( EVm_IsTMUChan(test_tchan) ) 
                                                {
                                                shadow.Tmu(chanIndex).SetMeasurementResult(measurements[num_samples][site]); 
                                                } 
                                            else
                                                shadow.Channel(chanIndex).SetTMUMeasurement(measurements[num_samples][site]);  
                                            
                                            if(debug_flag)printf("data [%d] [%d] = %7.8fns\n", pin_index, site, (data)*1e9);
                                            if(debug_flag)printf("measurements [%d] [%d] = %7.8fns\n", num_samples, site, (measurements[num_samples][site])*1e9);
                                            }//samples loop
                                        
                                        
                                        
                                        //store the results, min, max, mean and stddev data in the shadow
                                        if( MSD_TMU_DELAY_MEASURE == meas_type )
                                            EVm_StoreTMUMeasResults(spchan, stchan,measurementsToStore, samples ); //we can capture many samples
                                        else   
                                            EVm_StoreTMUMeasResults(stchan, TR_NO_INT,measurementsToStore, samples ); 
                                        
                                        break;
                                        
                                    }//switch measure type
                                }//else no timeout
                            
                            
                            }  //if test tchan
                        
                        }  //NUM_FX1TMUS
                    
                    }  //siteloop
                
                pin_index++;    
                }//pinloop
            
            break;  //break input type is pin input
            
        case MSD_TMU_REFCLK0_INPUT:
            //do something
            
            time_meas = GetMeasurementRmode(&sts, pgid, false, 1, dataArray);
            //data = GetMeasurementRmode(&sts, tmu_chan, burstread , num_samples);
            
            
            //CALIBRATION   
            //Calibrated measurement = Raw Measurement + (DUT Length for Stop Input - 
            //DUT Length for Start Input) + (Cal Value for Stop Input - Cal Value for 
            //Start Input) 
            
            measurements[0] =  time_meas;
            
            if(debug_flag)
                {
                for (int i = 0 ; i < 17; i++) 
                    {
                    if(debug_flag)printf("measurements = %7.3fns \n", measurements[0][i]*1e9);
                    }
                }
            
            break; //case MSD_TMU_REFCLK0_INPUT
            
        case MSD_TMU_BACKPLANE_INPUT:
            break;
            
        } //switch input type
    
    if(dataArray) 
        {
        delete [] dataArray; //used for burst reads
        dataArray = NULL;
        }
    if(measurementsToStore) 
        {
        delete [] measurementsToStore; 
        measurementsToStore = NULL;
        }
    
    return sts;
    
    }//end meas function


/************************************************************
 * This function gets the raw data from the TDC chip  
 * Single shot measurements use the R mode of the TDC chip
 * Delay, PW, Rise, and Fall Measurements are Single Shot 
 * Measurements
 ************************************************************/

float  GetMeasurementRmode(MSD_STATUS* sts,  const EV_Pgid& pin, bool burstRead, int sampleIdx, ULONG* dataArray)
    {
    FXInstrumentShadow& shadow = fx_inst_shadow();
    bool                debug_flag  =   shadow.System().GetTMUDebugFlag();
    int32               start1, stop1, start2, stop2, cnt;
    int32               validst1, validst2, validsp1, validsp2;      
    float               start1_time, stop1_time, start2_time, stop2_time, stop2_time_cal;
    ev_SiteInfo         sites( MSDGetSiteInfo(MSD_ACTIVE_SITES) );
    ev_SiteIterator     sIter( sites );
    int                 site = sIter.Start ();
    int                 errval;
    float               Tref;
    int                 refclkdiv_val;
    int32               hsdiv;
    int32               startoffset1mask;
    int32               startTimer1mask;
    float               bin;
    bool                isEmulating = FALSE;
    
    isEmulating = StiIDriver::IsEmulating(); //check to see if we are in a simulator
    
    //Constants for caluclating measurement this is set in the TCD_setup
    Tref              = TDC_TREF;  //set by 40Mhz clk
    refclkdiv_val     = TDC_REF_CLK_DIV; // 2^(int(refclkdiv));
    hsdiv             = shadow.System().GetTMUResolution(); //TDC_RESOLUTION; // 87 ps;    //hsdiv is set in TDC Addr 7 bits 7:0
    startoffset1mask  = TDC_START_OFFSET; //(startoffset1 & 0x3FFFF); //start offset
    startTimer1mask   = shadow.System().GetTMUInternalStart(); //(startTimer1 & 0xFF); //get start timer 
    bin = (Tref * (refclkdiv_val)/((float)216*hsdiv*3));  //removed /3 for i mode bin 
    //
    //                   refclkdiv
    //         Tref X 2^               1
    //  BIN = --------------------- X --- 
    //         216 X hsdiv             3
    //
    //
    
    startoffset1mask = TDC_START_OFFSET; //(startoffset1 & 0x3FFFF);
    
    int32 raw2, raw4, count2;;       
    float time_meas;
    
    
    int dataArryIdx = sampleIdx * 3;
    if(burstRead)
        {
        raw2   = dataArray[dataArryIdx    ];
        raw4   = dataArray[dataArryIdx + 1];  
        count2 = dataArray[dataArryIdx + 2];     
        }
    else
        {
        int pinVal = ~static_cast<int>(pin);
        raw2   = tr_read_int(TPA_0, TUTDC0SP, pinVal, &errval);   
        raw4   = tr_read_int(TPA_0, TUTDC1SP, pinVal, &errval);
        count2 = tr_read_int(TPA_0, TUTDC01CNT, pinVal, &errval);
        }

    if(debug_flag)
        {
        printf("raw2 = %x\n",raw2);    
        printf("raw4 = %x\n",raw4); 
        printf("count2 = %x\n",count2); 
        }
    
    stop1 = (raw2  & 0x7FFFFF);
    validsp1 = ( raw2 & 0x80000000);
    if(!validsp1 && !isEmulating)
        TraceError ("Data read from TDC is not valid (GetRmodeMeasurements) <TUTDC0SP>");
    stop2 = (raw4  & 0x7FFFFF);
    validsp2 = ( raw4 & 0x80000000);
    if(!validsp2 && !isEmulating)
        TraceError ("Data read from TDC is not valid (GetRmodeMeasurements) <TUTDC1SP>");     
    
    //out of range check  
    if((count2 >= 0x3FFFFFF) && !isEmulating)
        TraceError ("Data read from TDC is not valid (GetRmodeMeasurements) <TUTDC01CNT>");     
    
    
    stop1_time = ((stop1 * bin) - (startoffset1mask * 3 * bin));
    float result = stop1_time;// - start1_time;
    stop2_time = ((stop2 * bin) - (startoffset1mask * 3 * bin));      
    float result2 = stop2_time; //- start2_time;
    
    float fpga_time;
    
    int32 time_bit;
    
    cnt = (count2  & 0x1FFFFFF);
    
    time_bit = (count2 & 0x2000000);    
    
    if (time_bit == 0x2000000){  fpga_time = -(cnt*(Tref)); }
    else 
        fpga_time = cnt*(Tref); 
    
    if(debug_flag)time_meas = (result+fpga_time)-result2;
    time_meas =  (fpga_time + result) - result2;
    
    //(*measurement)[i] = clk_count*TMU_TREF  + real_stop_time - real_start_time;
    if(debug_flag)
        {
        printf("      result = %7.3fns \n", result*1e9);
        printf("      result2 = %7.3fns \n", result2*1e9);
        printf("fpga_time = %7.3fns\n",fpga_time); 
        printf("time_meas inside GetRmode  = %7.8f\n",time_meas*1e9);
        }
    
    *sts = MSD_OK;
    
    return time_meas;
    }
  

static utl_HWAttr &GetDigitalFilter()
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
	UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
	DigitalFilter.Add(PM -> GetHardwareType("FX1"));
	DigitalFilter.Add(PM -> GetHardwareType("FX2"));
	DigitalFilter.Add(PM -> GetHardwareType("FXHS"));
	DigitalFilter.Add(PM -> GetHardwareType("FXHV"));
    }
    return DigitalFilter;
}


/*******************************************************************
 *
 * 
 This is where all the shadowed data is written to the
 * registers and the TMU is triggered to make the measurement
 *
 *******************************************************************/

static MSD_STATUS EVm_TMUStartCore(unsigned int qsel, bool diag_mode )
    {
    
    
    int sts = 0;
    int errval;
    int32 pll_lock[4];
    msd_start_block_write (100);  //does this number matter?
    qsel = qsel & 0x7;
    //loop through each TMU and initialize
    for(int cage = 0 ; cage < 4; cage++)
        {
        int pin_in_cage = cage *128; //format 128 registers
        msd_write_int(TUBDCTL,   TCH(pin_in_cage),   (WR_ENABLE3  | (0x1 <<  2)) );  //  Measure Init 
        msd_write_int(TUBDCTL,   TCH(pin_in_cage),   (WR_ENABLE19 | (0x1 << 18)) );  //  Measure Init CH0 
        msd_write_int(TUBDCTL,   TCH(pin_in_cage),   (WR_ENABLE21 | (0x1 << 20)) );  //  Measure Init CH1
        msd_write_int(TUBDCTL,   TCH(pin_in_cage),   (WR_ENABLE11 | (0x1 << 10)) );  //  hold trigger low untill measurement is set up 
        //if(direct pin)
        msd_write_int(TUCH0TRDLY, TCH(pin_in_cage),  (WR_ENABLE10 | 0x200)); //2 nanoseconds default
        //this changes if the trigger source is from the AFE we want 10ns delay 
        ///else digital pin
            //  msd_write_int(TUCH0TRDLY, TCH(pin_in_cage),  (WR_ENABLE10 | 0x6FF)); //3ff
            // The resolution of the delay is in tens of picoseconds so
            // convert from nanoseconds into tens of picoseconds   tr_ecl_delay * 100     
            }
    
    //    check_reg("EVm_TMUStartCore 1");

    FXInstrumentShadow& shadow = fx_inst_shadow();   
    bool debug_flag  =   shadow.System().GetTMUDebugFlag();
    
    EV_Pgid test_pgid(shadow.System().GetTMUTestPins());
    EV_Pgid ref_pgid(shadow.System().GetTMUReferencePins());
    //EV_Pgid arm_pgid(shadow.System().GetTMUArmPin());
    MSD_TMU_MEASURE meas         =  shadow.System().GetTMUMeasureType();
    MSD_TMU_ARM arm_mode         =  shadow.System().GetTMUArmMode();
    int samples                  =  shadow.System().GetTMUSamples();
    std::string syncRef          =  shadow.System().GetTMUSyncRef();
    LWORD tmu_sites, arm_sites;
    bool  site_flag, arm_site_flag;
    tmu_sites = shadow.System().GetTMUSiteBitMask(false);
    arm_sites = shadow.System().GetTMUSiteBitMask(true);
    
    site_flag     = shadow.System().GetTMUOnSiteFlag(false);
    arm_site_flag = shadow.System().GetTMUOnSiteFlag(true); 
    
    
    //auto retrigger and arm immediately are not supported
    if(1 < samples)
        if(MSD_TMU_ARM_IMMEDIATELY == arm_mode)
            {
            TraceError ("CPU trigger (arm immediately)  not supported with Auto-re-trigger (samples > 1)  Please select a new arming scheme: (TMUStart).");  
            return MSD_BAD_PARAM;
            }
    
    //if digital trig
    if(arm_mode ==  MSD_TMU_ARM_ON_DIGITAL_CHANNEL || arm_mode ==  MSD_TMU_ARM_ON_PATTERN_TRIGGER)
        { 
        
            //VLSI PATTERN SETUP
            if (arm_mode == MSD_TMU_ARM_ON_PATTERN_TRIGGER)
            {
                int32 arm_chan;
                std::vector<int> ct_chan;

                std::vector<UTL_PatternTrigger> triggers;
                std::vector<int> lines;
                std::vector<std::string> syncRefs;
                if (UTL_GetSyncRefPatternTriggerAndSyncLine(GetDigitalFilter(), triggers, lines, syncRefs))
                {
                    int numTrig = triggers.size();
                    for (int i = 0; i < numTrig; i++)
                    {
                        if (syncRefs[i] == syncRef)
                            if (lines[i] < 0)
                                ct_chan.push_back(GetChanForSlot(triggers[i].slotId));
                    }
                }
                if (ct_chan.empty())
                {
                    TraceError("Trigger SyncRef not found.");
                    return (MSD_ERROR);
                }

                EV_SYNCREF_CADENCE_Status status = EV_SRC_DIGITAL_FAULT_ERROR;

                int trig_pin_arr[NUM_FX1TMUS] = { -1, -1, -1, -1 };  //initializing the array
                int test_pin_arr[NUM_FX1TMUS] = { -1, -1, -1, -1 };  //initializing the array
                int master_start_pin_arr[NUM_FX1TMUS] = { -1, -1, -1, -1 };

                EV_Pgid test_pgid(shadow.System().GetTMUTestPins());
                EV_Pgid test_Pin;
                MsdPinIterator test_PinLoop(test_pgid);
                ev_SiteInfo& active_sites = EV_CURTP->GetActiveSites();
                ev_SiteIterator sIter(active_sites);
                int num_test_pins = 0;

                for (int site = sIter.Start(); !sIter.Done(); site = sIter.Next())
                {
                    if (test_pgid.Valid())
                    {
                        for (test_Pin = test_PinLoop.Start(); !test_PinLoop.Done(); test_Pin = test_PinLoop.Next())
                        {
                            int test_tchan = test_Pin.GetTCResource(site);
                            int leg_res_type = UTL_RESOURCE_MANAGER::instance()->GetLegacyResourceType(test_tchan);

                            if ((leg_res_type == EVc_LogicPin) || (leg_res_type == EVc_HighSpeedPin))
                                test_tchan = test_Pin.GetTCNum(site);

                            if (int(test_tchan) == -1)
                                continue;
                            if (num_test_pins < 4)
                            {
                                test_pin_arr[num_test_pins] = test_tchan;
                                num_test_pins++;
                            }
                            else
                                return   (MSD_BAD_ARRAY_SIZE);
                            if (debug_flag)
                                printf("test pins = %d \n",  test_tchan);
                            if (debug_flag)
                                printf("test_pin_arr[%d] = %d \n", num_test_pins, test_tchan);
                        }   //pinloop
                    } //testpin valid
                }

                int t_index = 0;
                for (int i = 0; i < num_test_pins; i++)
                {
                    int mpin = test_pin_arr[i];
                    if (mpin != -1)
                    {
                        int crate = ReturnCrate(mpin);
                        if ((crate != -1) && (crate < ct_chan.size()))
                        {
                            for (int cnum = 0; cnum < ct_chan.size(); cnum++)
                            {
                                if (crate == ReturnCrate(ct_chan[cnum]))
                                {
                                    trig_pin_arr[t_index] = ct_chan[cnum];
                                    if (debug_flag)
                                        printf("trig_pin_arr[%d] = %d \n",  t_index, ct_chan[cnum]);
                                    t_index++;
                                    break;
                                }
                            }
                        }
                    }
                }

                shadow.System().SetTMUMSDIPatternTrig(trig_pin_arr);
                // could report an error here if i > 4 but thats not the users fault it could be the call to ct_chan.GetValue (site);
                // So I will let the check_config deal with it.

            } //if(arm_mode == MSD_TMU_ARM_ON_PATTERN_TRIGGER)
        
        //recheck the arm pin in case the pattern trig updated it 
        EV_Pgid arm_pgid(shadow.System().GetTMUArmPin());
        //check for onsite issues
        
        if( site_flag && ((tmu_sites !=  arm_sites) &&  ( arm_pgid.NumPins() > test_pgid.NumPins())) &&  (arm_mode ==  MSD_TMU_ARM_ON_DIGITAL_CHANNEL))
            {
            TraceError ("The number of test pins cannot be less than the number of arm pins");  
            return MSD_BAD_PARAM;   
            }    
        if(shadow.System().GetTMUMeasureType() == MSD_TMU_DELAY_MEASURE) if(!ref_pgid.Valid()) TraceError ("Invalid  start PGID (TMUStart).");
        if(!test_pgid.Valid()) TraceError ("Invalid  stop PGID (TMUStart).");
        
        MsdPinIterator    stop_PinLoop(test_pgid);	
        EV_Pgid stop_pin = stop_PinLoop.Start();
        
        MsdPinIterator    arm_PinLoop(arm_pgid);        
        EV_Pgid arm_pin ;      
        arm_pin = arm_PinLoop.Start(); 
        
        if(meas == MSD_TMU_DELAY_MEASURE)
            {
            
            MsdPinIterator    start_PinLoop(ref_pgid);
            EV_Pgid start_pin = start_PinLoop.Start();
            
            if(debug_flag) printf("  arm_pin = %d \n", (int)arm_pin);
            if(debug_flag) printf("  st_pin = %d \n", (int)start_pin);
            if(debug_flag) printf("  sp_pin = %d \n", (int)stop_pin);             
            
            if(arm_pin == start_pin && arm_mode !=  MSD_TMU_ARM_ON_PATTERN_TRIGGER &&  arm_mode !=  MSD_TMU_ARM_IMMEDIATELY)
                {
                shadow.System().SetTMUArmMode(MSD_TMU_ARM_ON_START);
                }
            if(arm_pin == stop_pin && arm_mode !=  MSD_TMU_ARM_ON_PATTERN_TRIGGER &&  arm_mode !=  MSD_TMU_ARM_IMMEDIATELY)
                {
                shadow.System().SetTMUArmMode(MSD_TMU_ARM_ON_STOP);
                }
            }//if(meas == MSD_TMU_DELAY_MEASURE)
        else if(arm_pin == stop_pin && arm_mode !=  MSD_TMU_ARM_ON_PATTERN_TRIGGER)
            {
            //for analog front end if PW Rise or Fall we cannot trigger on "other channel"
            if(meas == MSD_TMU_FREQUENCY_MEASURE ||meas == MSD_TMU_PERIOD_MEASURE || meas == MSD_TMU_DUTYCYCLE_MEASURE || 
               meas == MSD_TMU_DIGITIZED_MEASURE ) 
                shadow.System().SetTMUArmMode(MSD_TMU_ARM_ON_STOP);     //test pin for all measurements except delay
            else
                if(arm_mode !=  MSD_TMU_ARM_IMMEDIATELY) shadow.System().SetTMUArmMode(MSD_TMU_ARM_ON_START);     //test pin for all measurements except delay
            if(debug_flag) printf("\n  SELF TRIGGER\n");
            }//else if(arm_pin == stop_pin && arm_mode !=  MSD_TMU_ARM_ON_PATTERN_TRIGGER)
        }//arm on pin or pattern
    
    EV_Pgid arm_pgid(shadow.System().GetTMUArmPin());
    
    if( site_flag && tmu_sites !=  arm_sites && arm_pgid.NumPins() > 1  ) //we dont need this if the arm pin list is size 1
        {
        TraceError ("The onsite flag should be used for both arm and measurement setup");  
        return MSD_BAD_PARAM;   
        }       
    
    TMU_multiTMU multiTmu;   //this should only need to be done once at startup....init function
    sts |= multiTmu.check_config(test_pgid , ref_pgid , arm_pgid, shadow.System().GetTMUMeasureType());
    
    bool masterArray[NUM_FX1TMUS];
    int masterPinArray[NUM_FX1TMUS];
    int masterTrigArray[NUM_FX1TMUS];    
    //added initialization so valgrind will stop complaining
    for(int i = 0; i < NUM_FX1TMUS;  i++)
        {
    	masterPinArray [i] = -1;
    	masterTrigArray[i] = -1; 
        masterArray[i] = FALSE;
        }
    
    shadow.System().GetTMUMasterArray(masterArray);
    shadow.System().GetTMUMasterPinArray(masterPinArray);
    shadow.System().GetTMUMasterPinArrayTrig(masterTrigArray);
    shadow.System().SetTMUInternalStart(0x9);  //default the shawdow value as if the fpga has the latest rev
    
    for (int tmu = 0; tmu < NUM_FX1TMUS; tmu++)
        {    
        
        StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);  //this pointer is needed to access TMBD functions        
        
        if(true == masterArray[tmu])
            {
            int slot = tmu * 32 + 17; //17, 49, 81, 113
            StiTmbdfxBoard* board = tmbdfx->GetBoard(slot);             
            if (board->GetTmuFPGARev() < 0x66)  //v102 firmware doesnt the fix for the restart count
                shadow.System().SetTMUInternalStart(0xC7);  
            //if a tmu has an fpga rev older than 0x66 then set the internal restart to 5us
            //else use default of 250ns for Acam fix
            
            //if the trigger source is from the AFE we need to change the ECL dela to 10ns
            if(EVm_IsTMUChan(masterTrigArray[tmu]))
                msd_write_int(TUCH0TRDLY, TCH(tmu),  (WR_ENABLE10 | 0x1000)); //10 nanoseconds 
            
            }
        }
    
    //we need to check if the pin is digital to determine if the low comparator signal
    // needs to be flipped.  The digital subsystem is logic low.
    bool isDigitalPin[8];
    for(int tmuInput = 0; tmuInput < 8; tmuInput++)
        isDigitalPin[tmuInput] = true;
    
    
    sts |= GetTMUisDigitalArray(masterArray, test_pgid, ref_pgid, isDigitalPin);	
    bool executed_block_write = false;
    msd_execute_block_write();
    executed_block_write = true;


    if(!isDigitalPin[0] || !isDigitalPin[1] ||!isDigitalPin[2] || !isDigitalPin[3] ||!isDigitalPin[4] || !isDigitalPin[5] ||!isDigitalPin[6] )
        {
	sts |= ApplyTMULevels();
	sts |= SetupAnalogFrontEnd();
        }
    
    if(executed_block_write) msd_start_block_write (100); 
    for (int currentTMU = 0; currentTMU < NUM_FX1TMUS; currentTMU++)
        {
        EV_Pgid pin = TCH(currentTMU*128);
    
        if(true == masterArray[currentTMU])
            {
            
            SetControlReg(shadow.System().GetTMUArmMode(), shadow.System().GetTMUArmEdge(), 
                          shadow.System().GetTMUStartEdge(),shadow.System().GetTMUStopEdge(),
                          shadow.System().GetTMUMeasureType(), shadow.System().GetTMUStartCmp(), 
                          shadow.System().GetTMUStopCmp(), pin, isDigitalPin, currentTMU);
            
            sts |= SetMeasurementReg(shadow.System().GetTMUMeasureType(),
                                     shadow.System().GetTMUTimeDelay(),
                                     shadow.System().GetTMUEventDelay(),
                                     shadow.System().GetTMUWindowMode(),
                                     shadow.System().GetTMUSamples(),
                                     shadow.System().GetTMUMuxMode(),
                                     shadow.System().GetTMUTEDEvents(),
                                     shadow.System().GetTMUFrequencyPeriods(),
                                     pin );
            
            } //if master
        // 0x5 = Analog Front End input
        // 0x6 = RefClk 0 input

        msd_write_int(TMSTART, pin, (WR_ENABLE9 | (qsel<<6) ));
        msd_write_int(TMSTOP,  pin, (WR_ENABLE9 | (qsel<<6) ));
        if(arm_mode !=  MSD_TMU_ARM_ON_PATTERN_TRIGGER) msd_write_int(TMINSTRIG1, pin, (WR_ENABLE9 | (qsel<<6) ));
        }  //for k < max tmu
    
    SetPECReg(shadow.System().GetTMUMeasureType());
    
    if (diag_mode)
        {
        // Set up for RefClk measurement (only in crate 0).
        int currentTMU = 0;
        {
        EV_Pgid pin = TCH(currentTMU*128);
        msd_write_int(TMMUXSEL, pin, 0x00002E80);
        }
        }
    
    msd_execute_block_write();   
    
    //last thing before we release the trigger is set the measurement type
    //release the trigger
    multiTmu.release_trig(shadow.System().GetTMUTestPins() , shadow.System().GetTMUMeasureType(), shadow.System().GetTMUArmMode());
    //msd_execute_block_write(); 
    
    return (MSD_STATUS)sts;
    }

MSD_STATUS EVm_TMUStart()
    {
    const unsigned int qsel      = 0x5;  // Mux analog front end signals to TMU inputs
    const bool         diag_mode = false;
    
    MSD_STATUS status = EVm_TMUStartCore(qsel, diag_mode);
    
    return(status);
    }

// This function is like EVm_TMUStart(), but it changes a couple of settings
// that enable measurement of the RefClk test signal input.
MSD_STATUS EVm_TMUStartRefClk()
    {
    const unsigned int qsel      = 0x6;  // Mux Refclk0 signal to TMU inputs
    const bool         diag_mode = true;
    
    MSD_STATUS status = EVm_TMUStartCore(qsel, diag_mode);
    
    return(status);
    }


/*TMU MINI FUNCTIONS*/

/* separate function for controling muxes etc*/

void CopyPgidToPersistent(const EV_Pgid& from, MSD_TMU_PINTYPE pin_type)
    {
    //Create shadow object
    FXInstrumentShadow& shadow = fx_inst_shadow();
    MSD_TMU_ARM arm_mode       = shadow.System().GetTMUArmMode();
    MSD_TMU_MEASURE meas_type =   shadow.System().GetTMUMeasureType();
    EV_Pgid arm_pgid(shadow.System().GetTMUArmPin()); 
    EV_Pgid test_pgid(shadow.System().GetTMUTestPins()); 
    EV_Pgid ref_pgid(shadow.System().GetTMUReferencePins());     
    
    EV_Pgid to;
    
    //based on pin type set persistant pgid
    switch(pin_type)
        {
        case MSD_TMU_ARM_PIN:
            // if(from != EV_Pgid::NIL && (TR_NULL_PIN != (int)from))
            if(from.Valid ())
                {
                if(MSD_TMU_ARM_IMMEDIATELY != arm_mode)
                    {
                    
                    if( !arm_pgid.Valid())
                        {
                        to= MSDCreatePgid(); // Pgid allocated NOT from a temporary pool
                        to.Copy (from);
                        shadow.System().SetTMUArmPin(int(to));
                        }
                    else
                        {
                        //EV_Pgid to(shadow.System().GetTMUArmPin());
                        arm_pgid.Copy(from);
                        }
                    }// if(MSD_TMU_ARM_IMMEDIATELY != arm_mode)
                else
                    {
                    if( arm_pgid.Valid())
                        arm_pgid.Clear();  
                    //if( arm_pgid.Valid())
                    //printf("SHOULD NO LONGER BE VALID!!!!!  \n");		                             
                    }
                }
            break;
        case MSD_TMU_TEST_PIN:
            if(from.Valid ())
                {
                if( !test_pgid.Valid())
                    {
                    to= MSDCreatePgid(); // Pgid allocated NOT from a temporary pool
                    to.Copy (from);
                    shadow.System().SetTMUTestPins(int(to));
                    }
                else
                    {
                    test_pgid.Copy(from);
                    }
                }          
            break;
        case MSD_TMU_REFERENCE_PIN:
            if(from.Valid ())
                {
                if( !ref_pgid.Valid ())
                    {
                    to= MSDCreatePgid(); // Pgid allocated NOT from a temporary pool
                    to.Copy (from);
                    shadow.System().SetTMUReferencePins(int(to));
                    }
                else
                    { 
                    ref_pgid.Copy(from);
                    }
                }          
            break;  
        }       
    return;
    }

void SetControlReg(MSD_TMU_ARM ArmMode, MSD_TMU_EDGE ArmEdge, MSD_TMU_EDGE StartEdge, MSD_TMU_EDGE StopEdge, 
                   MSD_TMU_MEASURE measureType, MSD_TMU_INPUT stcmp, MSD_TMU_INPUT spcmp, EV_Pgid pin,
                   bool *isDigitalPin, int idx)
    {       
    int32 controlData = 0x0;
    int startPinIdx = idx*2;
    int stopPinIdx  = idx*2+1;
    switch(ArmMode)
        {  
        case MSD_TMU_ARM_ON_STOP:
            //msd_write_int(TUCH0CTRL , pin ,(WR_ENABLE11 | (0x4 << 8) ));
            controlData = controlData | (WR_ENABLE11 | (0x4 << 8));  //arm on stop
            
        case MSD_TMU_ARM_ON_START:
            
            if( MSD_TMU_ARM_ON_START == ArmMode ) controlData = controlData | (WR_ENABLE11 | (0x3 << 8) ); //trigger on start
            if(measureType == MSD_TMU_PULSEWIDTH_MEASURE ) 
                {        //if pulsewidth high cmp always trig on stop
                if(StartEdge == MSD_TMU_RISING_EDGE )
                    { 
                    if(stcmp == MSD_TMU_CMPHI_INPUT && spcmp == MSD_TMU_CMPHI_INPUT)
                        { 
                        controlData = controlData | (WR_ENABLE17 | (0x1 << 16) );  //flip trig
                        controlData = controlData | (WR_ENABLE11 | (0x4 <<  8) );  //trig on stop
                        controlData = controlData | (WR_ENABLE13 | (0x0 << 12) );  //dont flip start
                        controlData = controlData | (WR_ENABLE15 | (0x1 << 14) );  //flip stop
                        }
                    if(stcmp == MSD_TMU_CMPHI_INPUT && spcmp == MSD_TMU_CMPLO_INPUT)
                        { 
                        if(isDigitalPin[stopPinIdx])
                            controlData = controlData | (WR_ENABLE17 | (0x0 << 16) );  
                        else
                            controlData = controlData | (WR_ENABLE17 | (0x1 << 16) );
                        controlData = controlData | (WR_ENABLE11 | (0x4 <<  8) );  //trig on stop
                        controlData = controlData | (WR_ENABLE13 | (0x0 << 12) );  //dont flip start
                        //if its a digital pin the low comp is logic low 
                        if(isDigitalPin[stopPinIdx])
                            controlData = controlData | (WR_ENABLE15 | (0x0 << 14) );  //dont flip stop                                                                                 // 
                        else
                            controlData = controlData | (WR_ENABLE15 | (0x1 << 14) );  //flip stop
                        }
                    if(stcmp == MSD_TMU_CMPLO_INPUT && spcmp == MSD_TMU_CMPHI_INPUT)
                        { 
                        if(isDigitalPin[startPinIdx])
                            controlData = controlData | (WR_ENABLE17 | (0x0 << 16) );  //dont flip
                        else
                            controlData = controlData | (WR_ENABLE17 | (0x1 << 16) );  // flip
                        controlData = controlData | (WR_ENABLE11 | (0x3 <<  8) );  //trig on start
                        //if its a digital pin the low comp is logic low 
                        if(isDigitalPin[startPinIdx])
                            controlData = controlData | (WR_ENABLE13 | (0x1 << 12) );//flip start                                                                                 // 
                        else
                            controlData = controlData | (WR_ENABLE13 | (0x0 << 12) );//dont flip start
                        
                        controlData = controlData | (WR_ENABLE15 | (0x1 << 14) );  //flip stop
                        }
                    if(stcmp == MSD_TMU_CMPLO_INPUT && spcmp == MSD_TMU_CMPLO_INPUT)
                        { 
                        if(isDigitalPin[startPinIdx])
                            controlData = controlData | (WR_ENABLE17 | (0x0 << 16) );  //dont flip
                        else
                            controlData = controlData | (WR_ENABLE17 | (0x1 << 16) );  //flip                                                                                  // 
                        // 
                        controlData = controlData | (WR_ENABLE11 | (0x4 <<  8) );  ///trig on stop
                            //if its a digital pin the low comp is logic low 
                            if(isDigitalPin[startPinIdx])
                                controlData = controlData | (WR_ENABLE13 | (0x1 << 12) );//flip start                                                                                 // 
                            else
                                controlData = controlData | (WR_ENABLE13 | (0x0 << 12) );//dont flip start
                            //if its a digital pin the low comp is logic low 
                            if(isDigitalPin[stopPinIdx])
                                controlData = controlData | (WR_ENABLE15 | (0x0 << 14) );  //dont flip stop                                                                                 // 
                            else
                                controlData = controlData | (WR_ENABLE15 | (0x1 << 14) );  //flip stop 
                        }
                    }
                else {  //pw falling edge
                if(stcmp == MSD_TMU_CMPHI_INPUT && spcmp == MSD_TMU_CMPHI_INPUT)
                    { 
                    controlData = controlData | (WR_ENABLE17 | (0x0 << 16) );  
                    controlData = controlData | (WR_ENABLE11 | (0x3 <<  8) );  //trig on start
                    controlData = controlData | (WR_ENABLE13 | (0x1 << 12) ); //flip start 
                    controlData = controlData | (WR_ENABLE15 | (0x0 << 14) );  
                    }
                if(stcmp == MSD_TMU_CMPHI_INPUT && spcmp == MSD_TMU_CMPLO_INPUT)
                    { 
                    controlData = controlData | (WR_ENABLE17 | (0x0 << 16) );  
                    controlData = controlData | (WR_ENABLE11 | (0x3 <<  8) );  ///trig on start dont flip
                        controlData = controlData | (WR_ENABLE13 | (0x1 << 12) ); //flip start 
                        //if its a digital pin the low comp is logic low 
                        if(isDigitalPin[stopPinIdx])
                            controlData = controlData | (WR_ENABLE15 | (0x1 << 14) ); //flip stop
                        else
                            controlData = controlData | (WR_ENABLE15 | (0x0 << 14) ); //dont flip stop
                    }
                if(stcmp == MSD_TMU_CMPLO_INPUT && spcmp == MSD_TMU_CMPHI_INPUT)
                    { 
                    controlData = controlData | (WR_ENABLE17 | (0x0 << 16) );  
                    controlData = controlData | (WR_ENABLE11 | (0x4 <<  8) );  //trig on stop dont flip
                    if(isDigitalPin[startPinIdx])
                        controlData = controlData | (WR_ENABLE13 | (0x0 << 12) );  //dont flip start
                    else
                        controlData = controlData | (WR_ENABLE13 | (0x1 << 12) );  //dont flip start
                    controlData = controlData | (WR_ENABLE15 | (0x0 << 14) ); //dont flip stop
                    }
                if(stcmp == MSD_TMU_CMPLO_INPUT && spcmp == MSD_TMU_CMPLO_INPUT)
                    { 
                    if(isDigitalPin[stopPinIdx])                     
                        controlData = controlData | (WR_ENABLE17 | (0x1 << 16) );  
                    else
                        controlData = controlData | (WR_ENABLE17 | (0x0 << 16) ); //flip
                    controlData = controlData | (WR_ENABLE11 | (0x4 <<  8) );   //trig on stop and flip both
                    //if its a digital pin the low comp is logic low 
                    if(isDigitalPin[startPinIdx])
                        controlData = controlData | (WR_ENABLE13 | (0x0 << 12) );//dont flip start
                    else
                        controlData = controlData | (WR_ENABLE13 | (0x1 << 12) ); //flip start
                    //if its a digital pin the low comp is logic low 
                    if(isDigitalPin[stopPinIdx])
                        controlData = controlData | (WR_ENABLE15 | (0x1 << 14) ); //flip stop
                    else
                        controlData = controlData | (WR_ENABLE15 | (0x0 << 14) ); //dont flip stop 
                    }
                }
                }
            else if(measureType == MSD_TMU_DIGITIZED_MEASURE || measureType == MSD_TMU_DUTYCYCLE_MEASURE || measureType == MSD_TMU_FREQUENCY_MEASURE || measureType == MSD_TMU_PERIOD_MEASURE )
		{
                if (StopEdge == MSD_TMU_RISING_EDGE) 
                    {
                    controlData = controlData | (WR_ENABLE15 | (0x0 << 14) );
                    }
                else
                    controlData = controlData | (WR_ENABLE15 | (0x1 << 14) );
                if(ArmEdge == MSD_TMU_FALLING_EDGE )
                    {
                    controlData = controlData | (WR_ENABLE17|(0x1 << 16));
                    }
                }
            
            else //delay rise fall  
                {
                
                
                // if its a digital pin the low comparator is logic low the direct path is logic high
                //if its not digital treat it like a high cmp
                if(stcmp == MSD_TMU_CMPLO_INPUT&& isDigitalPin[startPinIdx])
                    {
                    
                    if(StartEdge == MSD_TMU_RISING_EDGE) controlData = controlData | (WR_ENABLE13 | (0x1 << 12)); // flip start
                    if(MSD_TMU_ARM_ON_START   ==  ArmMode && ArmEdge == MSD_TMU_RISING_EDGE) controlData = controlData |(WR_ENABLE17 | (0x1 << 16) ); //flip trig
                    
                    }
                else
                    {
                    if(StartEdge == MSD_TMU_FALLING_EDGE) controlData = controlData | (WR_ENABLE13 | (0x1 << 12)); //flip start
                    if(MSD_TMU_ARM_ON_START   ==  ArmMode && ArmEdge == MSD_TMU_FALLING_EDGE) controlData = controlData |(WR_ENABLE17 | (0x1 << 16) ); //flip trig
                    
                    }
                
                if( MSD_TMU_ARM_ON_START == ArmMode ) controlData = controlData | (WR_ENABLE11 | (0x3 << 8) ); //trigger on start             
                // if its a digital pin the low comparator is logic low the direct path is logic high
                //if its not digital treat it like a high cmp
                if(spcmp == MSD_TMU_CMPLO_INPUT && isDigitalPin[stopPinIdx])
                    {
                    if(StopEdge == MSD_TMU_RISING_EDGE) controlData = controlData | (WR_ENABLE15|(0x1 << 14));
                    if(MSD_TMU_ARM_ON_STOP   ==  ArmMode  && ArmEdge == MSD_TMU_FALLING_EDGE) controlData = controlData |(WR_ENABLE17 |
                                                                                                                          (0x1 << 16) );                     
                    }
                else
                    {
                    if(StopEdge == MSD_TMU_FALLING_EDGE) controlData = controlData | (WR_ENABLE15|(0x1 << 14)); //falling edge flip stop
                    
                    if(MSD_TMU_ARM_ON_STOP   ==  ArmMode  && ArmEdge == MSD_TMU_FALLING_EDGE) controlData = controlData |(WR_ENABLE17 |
                                                                                                                          (0x1 << 16) ); //flip trig     
                    }
                
                }     
            break;
            
        case MSD_TMU_ARM_IMMEDIATELY:
            //printf("arm immediately ");
            if(MSD_TMU_ARM_IMMEDIATELY == ArmMode) controlData = controlData | (WR_ENABLE11 | (0x2 << 8));
            //break;  fall through for default setup
            
        case MSD_TMU_ARM_ON_DIRECT_TRIGGER:
            //if( MSD_TMU_ARM_ON_DIRECT_TRIGGER == ArmMode)printf("arm in direct \n");
            controlData = controlData | (WR_ENABLE11 | (0x0 << 8) );
            
            //break;  fall through for default setup
            
        case MSD_TMU_ARM_ON_DIGITAL_CHANNEL:
            controlData = controlData | (WR_ENABLE11 | (0x0 << 8) );
            
            //break;  fall through for default setup
            
        case MSD_TMU_ARM_ON_PATTERN_TRIGGER:
            controlData = controlData | (WR_ENABLE11 | (0x0 << 8) );
            
            //break;  fall through for default setup
            
        case MSD_TMU_ARM_ON_BACKPLANE_TRIGGER:
            controlData = controlData | (WR_ENABLE11 | (0x0 << 8) );
            
            // break;  fall through for default setup
            
        case MSD_TMU_ARM_ON_REFCLK0:
            controlData = controlData | (WR_ENABLE11 | (0x0 << 8) );
            // break;  fall through for default setup
            
            if(StartEdge == MSD_TMU_RISING_EDGE )
                {
                if(stcmp == MSD_TMU_CMPLO_INPUT  && isDigitalPin[startPinIdx] )
                    controlData = controlData | (WR_ENABLE13|(0x1 << 12));
                else controlData = controlData | (WR_ENABLE13|(0x0 << 12));
                }
            else
                {
                if(stcmp == MSD_TMU_CMPLO_INPUT  && isDigitalPin[startPinIdx] )
                    controlData = controlData | (WR_ENABLE13|(0x0 << 12)); 
                else controlData = controlData | (WR_ENABLE13|(0x1 << 12));
                }
            
            if(StopEdge == MSD_TMU_RISING_EDGE )
                {
                if(spcmp == MSD_TMU_CMPLO_INPUT  && isDigitalPin[stopPinIdx])
                    controlData = controlData | (WR_ENABLE15|(0x1 << 14));
                else controlData = controlData | (WR_ENABLE15|(0x0 << 14)); 
                }
            else
                {
                if(spcmp == MSD_TMU_CMPLO_INPUT && isDigitalPin[stopPinIdx])
                    controlData = controlData | (WR_ENABLE15|(0x0 << 14));
                else controlData = controlData | (WR_ENABLE15|(0x1 << 14));
                } 
            
            if(ArmEdge == MSD_TMU_FALLING_EDGE )
                {
                controlData = controlData | (WR_ENABLE17|(0x1 << 16));
                }
            break;
            
        }
    
    msd_write_int(TUCH0CTRL , pin , controlData);
    }



MSD_STATUS SetMeasurementReg(MSD_TMU_MEASURE measureType, float timeDelay, unsigned eventDelay, bool windowMode, unsigned samples, bool mux_mode, 
                             unsigned events, unsigned periods, EV_Pgid pin )
    {
    
    int32 controlData = 0x0;
    int32 measReg = 0x0;
    FXInstrumentShadow& shadow = fx_inst_shadow();   
    bool debug_flag  =   shadow.System().GetTMUDebugFlag();
    
    bool single_shot = false;
    //write measurement type to TUCH0MEAS register
    //select ted mode or single shot     tuch0ctrl [21:20]
    switch( measureType)  {
    
    case MSD_TMU_FREQUENCY_MEASURE:
        single_shot=false;
        break;
    case MSD_TMU_PERIOD_MEASURE:
        single_shot=false;
        break;
    case MSD_TMU_PULSEWIDTH_MEASURE:
        if( 1 < eventDelay)
            {
            TraceError ("Event delay not allowed for Pulsewidth measurements.");
            return MSD_ERROR;
            }
        single_shot=true;
        break;
    case MSD_TMU_DELAY_MEASURE:
        if( 1 < eventDelay)
            {
            TraceError ("Event delay not allowed for Delay measurements.");
            return MSD_ERROR;
            }
        single_shot=true;
        break;
    case MSD_TMU_RISETIME_MEASURE:
        if( 1 < eventDelay)
            {
            TraceError ("Event delay not allowed for RiseTime measurements.");
            return MSD_ERROR;
            }          
        single_shot=true;
        break;       
    case MSD_TMU_FALLTIME_MEASURE:
        if( 1 < eventDelay)
            {
            TraceError ("Event delay not allowed for FallTime measurements.");
            return MSD_ERROR;
            }
        single_shot=true;
        break;
    case MSD_TMU_DIGITIZED_MEASURE:
        single_shot=false;
        break;
    case MSD_TMU_DUTYCYCLE_MEASURE:
        single_shot=false;
        break;
    }
    
    
    //setup control and tdc registers based on mode TED or singleshot 
    if(single_shot)
        {
        //msd_write_int(TUCH0CTRL, pin ,(WR_ENABLE21 | ( (0x1)<<20)));
        //msd_write_int(TUCH0CTRL, pin ,(WR_ENABLE19 | ( (0x1)<<18)));
        //msd_write_int(TUCH0CTRL, pin ,(WR_ENABLE1 | 0x0 ));
        controlData = controlData | (WR_ENABLE21 | ( (0x1)<<20));
        controlData = controlData | (WR_ENABLE19 | ( (0x1)<<18));      
        controlData = controlData | (WR_ENABLE1 | 0x0 );      
        
        //msd_write_int(TUCH0MEAS, pin ,(WR_ENABLE20 | ( (0x0)<<19)));
        measReg = measReg | (WR_ENABLE20 | ( (0x0)<<19)); 
        
        SetTDC(single_shot, pin);
        
        }
    else
        {
        if(mux_mode)
            {    //if 160Mhz else 40Mhz  
            //msd_write_int(TUCH0CTRL, pin ,(WR_ENABLE21 | ( (0x0)<<20)));
            //msd_write_int(TUCH0CTRL, pin ,(WR_ENABLE19 | ( (0x0)<<18)));
            controlData = controlData | (WR_ENABLE21 | ( (0x0)<<20));
            controlData = controlData | (WR_ENABLE19 | ( (0x0)<<18));  	  
            //msd_write_int(TUCH0MEAS, pin ,(WR_ENABLE20 | ( (0x1)<<19)));
            measReg = measReg | (WR_ENABLE20 | ( (0x1)<<19)); 	  
            }
        else
            {
            //msd_write_int(TUCH0CTRL, pin ,(WR_ENABLE21 | ( (0x1)<<20)));
            //msd_write_int(TUCH0CTRL, pin ,(WR_ENABLE19 | ( (0x1)<<18)));
            controlData = controlData | (WR_ENABLE21 | ( (0x1)<<20));
            controlData = controlData | (WR_ENABLE19 | ( (0x1)<<18));            
            //msd_write_int(TUCH0MEAS, pin ,(WR_ENABLE20 | ( (0x0)<<19)));
            measReg = measReg | (WR_ENABLE20 | ( (0x0)<<19)); 	  
            }
        //msd_write_int(TUCH0CTRL, pin ,(WR_ENABLE1 | 0x1 ));
        controlData = controlData | (WR_ENABLE1 | 0x1 );
        SetTDC(single_shot, pin);
        }
    
    
    
    if (timeDelay != TR_NO_FLOAT && timeDelay > 0) 
        {
        msd_write_int(TUCH0TISKP, pin ,WR_ENABLE28 | int(timeDelay/TMU_TIME_DELAY_TICK) );
        //msd_write_int(TUCH0CTRL, pin ,(WR_ENABLE23 | ((0x1) << 22) )); // added for SPR 115390
        controlData = controlData | (WR_ENABLE23 | ((0x1) << 22));  // added for SPR 115390
        //msd_write_int(TUCH0MEAS, pin ,(WR_ENABLE12 | ((0x1) << 11) ));
        measReg = measReg | (WR_ENABLE12 | ((0x1) << 11) );
        
        }
    else
        {
        //msd_write_int(TUCH0CTRL, pin ,(WR_ENABLE23 | ((0x0) << 22) )); // added for SPR 115390 
        controlData = controlData | (WR_ENABLE23 | ((0x0) << 22));  // added for SPR 115390          
        //msd_write_int(TUCH0MEAS, pin ,(WR_ENABLE12 | ((0x0) << 11) ));
        measReg = measReg | (WR_ENABLE12 | ((0x0) << 11) );     
        }
    
    if (eventDelay > 0) 
        {
        //msd_write_int(TUCH0MEAS, pin ,(WR_ENABLE10 | ((0x1) << 9) ));
        measReg = measReg | (WR_ENABLE10 | ((0x1) << 9) );
        msd_write_int(TUCH0EVSKP, pin ,WR_ENABLE16 | eventDelay);      
        }
    else
        {
        //msd_write_int(TUCH0MEAS, pin ,(WR_ENABLE10 | ((0x0) << 9) ));
        measReg = measReg | (WR_ENABLE10 | ((0x0) << 9) );      
        }
    
    if (windowMode) 
        {
        //msd_write_int(TUCH0MEAS, pin ,(WR_ENABLE8 | ((0x1) << 7) ));
        measReg = measReg | (WR_ENABLE8 | ((0x1) << 7) ); 
        }
    else
        {
        //msd_write_int(TUCH0MEAS, pin ,(WR_ENABLE8 | ((0x0) << 7) ));
        measReg = measReg | (WR_ENABLE8 | ((0x0) << 7) );
        }
    
    if (samples > 1) 
        {
        //enable auto retrigger in TUCH0MEAS
        //msd_write_int(TUCH0MEAS, pin ,(WR_ENABLE6 | ((0x1) << 5) ));
        measReg = measReg | (WR_ENABLE6 | ((0x1) << 5) );
        //write value of samples to register
        msd_write_int(TUCH0SSAVG, pin, samples);    
        }
    else 
        {
        //msd_write_int(TUCH0MEAS, pin ,(WR_ENABLE6 | ((0x0) << 5 ) ));
        measReg = measReg | (WR_ENABLE6 | ((0x0) << 5) );
        }
    
    if(measureType == MSD_TMU_DIGITIZED_MEASURE)
        {
        if (events > 0) 
            {
            //write value of events to register
            msd_write_int(TUCH0TDEVT, pin , (WR_ENABLE23 |events));
            //            if(debug_flag) printf("\n 1) TUCH0TDEVT = %d \n ", events);
            }
        }
    else
        {
        if (periods > 0) 
            {
            //write value of events to register        
            if(measureType == MSD_TMU_DUTYCYCLE_MEASURE) periods = 2 * periods + 1;   //dutycycle requires more edges
            else periods += 1;    //events = periods + 1  in FPGA  
            msd_write_int(TUCH0TDEVT, pin , (WR_ENABLE23 |periods));
            if(debug_flag) printf("\n TUCH0TDEVT = %d\n  ", periods);
            
            }
        }
    
    if(debug_flag)
        {
        int errval;
        int32 eventtest = tr_read_int(TPA_0, TUCH0TDEVT, pin , &errval);
        printf("\n 2) TUCH0TDEVT = 0x%.4X  %d\n ", eventtest , int(pin));
        }
    
    msd_write_int(TUCH0CTRL , pin , controlData);
    msd_write_int(TUCH0MEAS , pin , measReg);  
    return MSD_OK;
    }



void SetTDC(bool single_shot,  EV_Pgid pin)
    {
    FXInstrumentShadow& shadow = fx_inst_shadow();
    int32 hsdiv              =  shadow.System().GetTMUResolution();
    int32 pll_invert         =  shadow.System().GetTMUPllInvert();
    int32 refclkdiv         = shadow.System().GetTMURefClkDiv();
    int32 internal_start   = shadow.System().GetTMUInternalStart();   
    bool debug_flag  =   shadow.System().GetTMUDebugFlag();
    //if(debug_flag)printf ("%x ", refclkdiv);
    
    if (single_shot) 
        {
        
        //TDC0
        msd_write_int(TUTDC0AD0,  pin ,  0xAB);  //addr0
        msd_write_int(TUTDC0AD1,  pin , 0x0620620);  //addr1
        msd_write_int(TUTDC0AD2, pin ,  0x0062004);  //addr2
        msd_write_int(TUTDC0AD3, pin ,  0x0);  //addr3
        msd_write_int(TUTDC0AD4, pin ,  0x6000000);  //addr4
        msd_write_int(TUTDC0AD5, pin ,  0x16003E8);  //6f is the internal delay of the TDC    the 24th bit is for auto-retrigger
        msd_write_int(TUTDC1AD6, pin ,  0x8000001);
        msd_write_int(TUTDC1AD7, pin ,   (0x0140800 | pll_invert | (refclkdiv<<8) | hsdiv));   //set resolution of tdc chip aka bin #     
        msd_write_int(TUTDC0AD11, pin , 0x4000000); //error handling 
        msd_write_int(TUTDC0AD12, pin , 0x0); //error handling
        msd_write_int(TUTDC0AD14, pin , 0x0);
        
        // TDC1
        msd_write_int(TUTDC1AD0, pin ,  0xAB);  //addr0
        msd_write_int(TUTDC1AD1, pin ,  0x0620620);
        msd_write_int(TUTDC1AD2, pin ,  0x0062004);
        msd_write_int(TUTDC1AD3, pin ,  0x0);
        msd_write_int(TUTDC1AD4, pin ,  0x6000000);
        msd_write_int(TUTDC1AD5, pin ,  0x16003E8);  //6f is the internal delay for the TDC  the 24th bit is for auto-retrigger
        msd_write_int(TUTDC1AD6, pin ,  0x8000001);
        msd_write_int(TUTDC1AD7, pin ,   (0x0140800 | pll_invert | (refclkdiv<<8) | hsdiv));  //set resolution of tdc chip aka bin #
        msd_write_int(TUTDC1AD11,pin , 0x4000000); //error handling 
        msd_write_int(TUTDC1AD12,pin , 0x0); //error handling
        msd_write_int(TUTDC1AD14,pin , 0x0);
        
        // TDC2
        msd_write_int(TUTDC2AD0, pin ,  0xAB);  //addr0
        msd_write_int(TUTDC2AD1, pin ,  0x0620620);
        msd_write_int(TUTDC2AD2, pin ,  0x0062004);
        msd_write_int(TUTDC2AD3, pin ,  0x0);
        msd_write_int(TUTDC2AD4, pin ,  0x6000000);
        msd_write_int(TUTDC2AD5, pin ,  0x16003E8);  //6f is the internal delay for the TDC  the 24th bit is for auto-retrigger
        msd_write_int(TUTDC2AD6, pin ,  0x8000001);
        msd_write_int(TUTDC2AD7, pin ,  (0x0140800 | pll_invert | (refclkdiv<<8) | hsdiv));   //set resolution of tdc chip aka bin #
        msd_write_int(TUTDC2AD11,pin , 0x4000000); //error handling 
        msd_write_int(TUTDC2AD12,pin , 0x0); //error handling
        msd_write_int(TUTDC2AD14,pin , 0x0);
        
        // TDC3
        msd_write_int(TUTDC3AD0, pin ,  0xAB);  //addr0
        msd_write_int(TUTDC3AD1, pin ,  0x0620620);
        msd_write_int(TUTDC3AD2, pin ,  0x0062004);
        msd_write_int(TUTDC3AD3, pin ,  0x0);
        msd_write_int(TUTDC3AD4, pin ,  0x6000000);
        msd_write_int(TUTDC3AD5, pin ,  0x16003E8);  //6f is the internal delay for the TDC  the 24th bit is for auto-retrigger
        msd_write_int(TUTDC3AD6, pin ,  0x8000001);
        msd_write_int(TUTDC3AD7, pin , (0x0140800 | pll_invert | (refclkdiv<<8) | hsdiv));  //set resolution of tdc chip aka bin #
        msd_write_int(TUTDC3AD11,pin , 0x4000000); //error handling 
        msd_write_int(TUTDC3AD12,pin , 0x0); //error handling
        msd_write_int(TUTDC3AD14,pin , 0x0);
        
        msd_write_int(TUTDC0AD4, pin ,  0x6400000);  ///flush TDC0 Fifo
            msd_write_int(TUTDC1AD4, pin ,  0x6400000);  ///flush TDC1 Fifo
                msd_write_int(TUTDC2AD4, pin ,  0x6400000);  ///flush TDC0 Fifo
                    msd_write_int(TUTDC3AD4, pin ,  0x6400000);  ///flush TDC1 Fifo
                        
                        }                                  
    else
        {
        // Start a register write block:
        //msd_start_block_write (24); 
        
        //TDC0
        msd_write_int(TUTDC0AD0, pin , 0x8000C81);  //addr0
        msd_write_int(TUTDC0AD1, pin , 0x0);  //addr1
        msd_write_int(TUTDC0AD2, pin , 0x2);  //addr2
        msd_write_int(TUTDC0AD3, pin , 0x0);  //addr3
        msd_write_int(TUTDC0AD4, pin , (0x6000000| internal_start));  //addr4
        msd_write_int(TUTDC0AD5, pin , 0x2003E8);  //6f is the internal delay for the TDC
        msd_write_int(TUTDC0AD6, pin , 0xC000001);
        msd_write_int(TUTDC0AD7, pin , (0x0140800 | pll_invert | (refclkdiv<<8) | hsdiv));    //set resolution of tdc chip aka bin # 
        msd_write_int(TUTDC0AD11,pin , 0x4000000); //error handling 
        msd_write_int(TUTDC0AD12,pin , 0x4000000); //extending the counter
        msd_write_int(TUTDC0AD14,pin , 0x0);  
        
        //TDC1
        msd_write_int(TUTDC1AD0, pin , 0x8000C81);
        msd_write_int(TUTDC1AD1, pin , 0x0);
        msd_write_int(TUTDC1AD2, pin , 0x2);
        msd_write_int(TUTDC1AD3, pin , 0x0);
        msd_write_int(TUTDC1AD4, pin , (0x6000000| internal_start) );  //5u = 0xc7(199)  1u = 0x31(49)
        msd_write_int(TUTDC1AD5, pin , 0x2003E8);  //6f is the internal delay for the TDC
        msd_write_int(TUTDC1AD6, pin , 0xC000001);
        msd_write_int(TUTDC1AD7, pin ,  (0x0140800 | pll_invert | (refclkdiv<<8) | hsdiv));   //set resolution of tdc chip aka bin # 
        msd_write_int(TUTDC1AD11,pin , 0x4000000); //error handling 
        msd_write_int(TUTDC1AD12,pin , 0x4000000); //extending the counter
        msd_write_int(TUTDC1AD14,pin , 0x0);
        //TDC2
        msd_write_int(TUTDC2AD0, pin , 0x8000C81);
        msd_write_int(TUTDC2AD1, pin , 0x0);
        msd_write_int(TUTDC2AD2, pin , 0x2);
        msd_write_int(TUTDC2AD3, pin , 0x0);
        msd_write_int(TUTDC2AD4, pin , (0x6000000| internal_start));
        msd_write_int(TUTDC2AD5, pin , 0x2003E8);  //6f is the internal delay for the TDC
        msd_write_int(TUTDC2AD6, pin , 0xC000001);
        msd_write_int(TUTDC2AD7, pin ,  (0x0140800 | pll_invert | (refclkdiv<<8) | hsdiv));   //set resolution of tdc chip aka bin # 
        msd_write_int(TUTDC2AD11,pin , 0x4000000); //error handling 
        msd_write_int(TUTDC2AD12,pin , 0x4000000); //extending the counter
        msd_write_int(TUTDC2AD14,pin , 0x0);
        
        //TDC3
        msd_write_int(TUTDC3AD0, pin , 0x8000C81);
        msd_write_int(TUTDC3AD1, pin , 0x0);
        msd_write_int(TUTDC3AD2, pin , 0x2);
        msd_write_int(TUTDC3AD3, pin , 0x0);
        msd_write_int(TUTDC3AD4, pin , (0x6000000| internal_start));
        msd_write_int(TUTDC3AD5, pin , 0x2003E8);  //6f is the internal delay for the TDC
        msd_write_int(TUTDC3AD6, pin , 0xC000001);
        msd_write_int(TUTDC3AD7, pin ,  (0x0140800 | pll_invert | (refclkdiv<<8) | hsdiv));   //set resolution of tdc chip aka bin # 
        msd_write_int(TUTDC3AD11,pin , 0x4000000); //error handling 
        msd_write_int(TUTDC3AD12,pin , 0x4000000); //extending the counter
        msd_write_int(TUTDC3AD14,pin , 0x0);
        
        msd_write_int(TUTDC0AD4, pin , (0x6400000| internal_start));  ///flush TDC0 Fifo 
            msd_write_int(TUTDC1AD4, pin , (0x6400000| internal_start));  ///flush TDC1 Fifo
                msd_write_int(TUTDC2AD4, pin , (0x6400000| internal_start));  ///flush TDC0 Fifo 
                    msd_write_int(TUTDC3AD4, pin , (0x6400000| internal_start));  ///flush TDC1 Fifo
                        
                        
                        }
    
    // EVm_TMUHWWait(1);
    return;
    }

void SetPECReg(MSD_TMU_MEASURE measureType)
    {
    MSD_STATUS sts;
    FXInstrumentShadow& shadow = fx_inst_shadow();
    const EV_Pgid arm_pgid   =  shadow.System().GetTMUArmPin();
    const EV_Pgid& test_pgid =  shadow.System().GetTMUTestPins();
    const EV_Pgid& ref_pgid  =  shadow.System().GetTMUReferencePins();
    MSD_TMU_INPUT stcmp      =  shadow.System().GetTMUStartCmp();
    MSD_TMU_INPUT spcmp      =  shadow.System().GetTMUStopCmp();
    MSD_TMU_ARM arm_mode      =  shadow.System().GetTMUArmMode();
    
    TMU_multiTMU multiTmu;
    
    //used for reflck input only
    int                  site, test_tchan;
    ev_SiteInfo          sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator      sIter(sites);
    MsdPinIterator        test_PinLoop(test_pgid);
    test_PinLoop.Start();
    
    
    sts = multiTmu.check_config(test_pgid , ref_pgid , arm_pgid, measureType);
    if(MSD_OK == sts)
        {
        //configure muxes for specific input type
        switch(shadow.System().GetTMUInputType() )
            { 
            case MSD_TMU_PIN_INPUT:
                
                //setup are pin if its a digital pin
                if(arm_mode != MSD_TMU_ARM_IMMEDIATELY )sts = multiTmu.setup_trig(arm_pgid, arm_mode);
                
                switch (measureType) {
                
                case MSD_TMU_PULSEWIDTH_MEASURE:
                    sts = multiTmu.setup_start( test_pgid, stcmp );
                    sts = multiTmu.setup_stop( test_pgid, spcmp );
                    break;  //measuretype == pulsewidth
                    
                    
                case MSD_TMU_DELAY_MEASURE:
                    sts = multiTmu.setup_start(ref_pgid, stcmp );
                    sts = multiTmu.setup_stop( test_pgid, spcmp );
                    break;  //measuretype == delay
                    
                case MSD_TMU_RISETIME_MEASURE:
                    sts = multiTmu.setup_start( test_pgid, stcmp );
                    sts = multiTmu.setup_stop( test_pgid, spcmp );
                    break;  //measuretype == risetime
                    
                    
                case MSD_TMU_FALLTIME_MEASURE:
                    sts = multiTmu.setup_start( test_pgid, stcmp );
                    sts = multiTmu.setup_stop( test_pgid, spcmp );
                    break;  //measuretype == falltime
                    
                case MSD_TMU_FREQUENCY_MEASURE:
                    sts = multiTmu.setup_stop( test_pgid, stcmp );
                    break;  //measuretype == frequency
                    
                case MSD_TMU_PERIOD_MEASURE:
                    sts = multiTmu.setup_stop( test_pgid, stcmp );
                    break;  //measuretype == period
                    
                    
                case MSD_TMU_DIGITIZED_MEASURE:
                    sts = multiTmu.setup_stop( test_pgid, stcmp );
                    break;  //measuretype == digitize
                    
                case MSD_TMU_DUTYCYCLE_MEASURE:
                    sts = multiTmu.setup_stop( test_pgid, stcmp );
                    break;  //measuretype == duty cycle
                    
                } //end switch for measure type
                break;
                
                
            case MSD_TMU_REFCLK0_INPUT:
                
                for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
                    {
                    for (EV_Pgid test_Pin = test_PinLoop.Start(); !test_PinLoop.Done(); test_Pin = test_PinLoop.Next())
                        {
                        test_tchan =  test_Pin.GetTCNum(site);
                        //select ref0 clock from TMBD reg
                        // bit [10] selects refclock0 bit [11] is write enable.
                        //msd_write_int(TMMUXSEL, TCH(test_tchan), ( (WR_ENABLE11 | (0x1 << 10)) | (WR_ENABLE1 | (0x0)) ));
                        msd_write_int(TMMUXSEL,TCH(test_tchan), 0x00002C2C);
                        
                        //mux on tmbd controlling start input for tmu
                        //msd_write_int(TMSTART ,TCH(test_tchan),(WR_ENABLE9 | (0x110 << 6) ));
                        msd_write_int(TMSTART,TCH(test_tchan), 0x000003A0); 
                        
                        //mux on tmbd controlling stop input for tmu
                        //msd_write_int(TMSTOP,TCH(test_tchan),(WR_ENABLE9 | (0x110 << 6) ));
                        msd_write_int(TMSTOP,TCH(test_tchan), 0x000003A0);
                        
                        //mux on tmbd controlling trig input for tmu
                        //msd_write_int(TMINSTRIG1,TCH(test_tchan),(WR_ENABLE9 | (0x110 << 6) ));
                        msd_write_int(TMINSTRIG1,TCH(test_tchan), 0x000003A0); 
                        
                        //select digital input on tmu start mux
                        msd_write_int(TUCH0CTRL,TCH(test_tchan), ( (WR_ENABLE4 | (0x0 << 2)) | (WR_ENABLE7 | (0x0 << 5)) | (WR_ENABLE11 | (0x0 << 8)) ) );
                        msd_write_int(TUCH0CTRL,TCH(test_tchan), ( (WR_ENABLE17 | (0x0 << 16)) | (WR_ENABLE15 | (0x1 << 14)) | (WR_ENABLE13 | (0x0 << 12)) ) );
                        }    //pinloop
                    } //siteloop
                break;  
                
                
            case MSD_TMU_BACKPLANE_INPUT:
                break;
            }//case
        }//if msd status == ok
    
    // multiTmu.release_trig(test_pgid , shadow.System().GetTMUMeasureType(), shadow.System().GetTMUArmMode()); 
    
    }//set pec()

// Initialize the direct path register on the TBMD.
static void InitializeDirectPath (const EV_Pgid& pin, unsigned int crate)
    {
    
    if (EVm_TMUHasLatestRev())
        {
        msd_write_int(TMINARCTL,  pin, WR_ENABLE2 | WR_ENABLE7 | WR_ENABLE10 | 0x00000000);
        EVm_TMUHWWait(TMP_RELAY_DELAY);
        msd_write_int(TMINBRCTL,  pin, WR_ENABLE2 | WR_ENABLE7 | WR_ENABLE10 | 0x00000000);
        EVm_TMUHWWait(TMP_RELAY_DELAY);
        msd_write_int(TMTRIGRCTL, pin, WR_ENABLE2 | WR_ENABLE7 | WR_ENABLE10 | 0x00000000);
        EVm_TMUHWWait(TMP_RELAY_DELAY);
        msd_write_int(TMMISCRCTL, pin, WR_ENABLE2 | WR_ENABLE5 | WR_ENABLE7  | WR_ENABLE7 | WR_ENABLE10 | WR_ENABLE13 | 0x00000000);
        EVm_TMUHWWait(TMP_RELAY_DELAY);
        msd_write_int(TMSTSEL,    pin, WR_ENABLE2 | WR_ENABLE5 | 0x00000000);
        }
    // Initialize the compensation cal trim pot(s).  BJW, 2007-06-14
    
    int MakeChannelIndex (int chan);
    int afe_pin = FXTMU_DUT1;
    FXInstrumentShadow& shadow = fx_inst_shadow();
    
    for (unsigned int chan = vFXTMU1_A; chan <= vFXTMU4_TRIG; chan++)
        {
        int chanIndex = MakeChannelIndex (chan);
        
        if( TR_NO_FLOAT == mycal.GetTrimpot25VCal(chanIndex))
            EVm_SetTMUCalpot(chan, MSD_TMU_WIPER_A, TMP_BUFFERED_PATH_25V_NOM_TRIM);              
        else    
            EVm_SetTMUCalpot(chan, MSD_TMU_WIPER_A, mycal.GetTrimpot25VCal(chanIndex));
        if( TR_NO_FLOAT ==  mycal.GetTrimpot100VCal(chanIndex))
            EVm_SetTMUCalpot(chan, MSD_TMU_WIPER_B, TMP_BUFFERED_PATH_100V_NOM_TRIM); 
        else
            EVm_SetTMUCalpot(chan, MSD_TMU_WIPER_B, mycal.GetTrimpot100VCal(chanIndex));
        afe_pin ++;
        
        shadow.Tmu(chanIndex).SetMeasurementResultData(TR_NO_FLOAT,TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT);
        
        }   	
    }

void InitializeAllTMUs()
    {
    
    bool installedTMUs[4];
    EVm_InstalledTMUs(installedTMUs);  //which TMUs are installed
    FXInstrumentShadow& shadow = fx_inst_shadow();
    int32 hsdiv             =  shadow.System().GetTMUResolution();
    int32 pll_invert        =  shadow.System().GetTMUPllInvert();
    int32 refclkdiv         = shadow.System().GetTMURefClkDiv();
    int32 internal_start    = shadow.System().GetTMUInternalStart();
    
    for(int i = 0; i <= 3; i++)
        {
        if(installedTMUs[i])
            {
            EV_Pgid pin = TCH(i*128); //TCH((i*128));
            msd_write_int(TUBDCTL, pin,  (WR_ENABLE3 | 0x1 << 2));    // meas init reset 
            
            //initialize TDC 0 
            msd_write_int(TUTDC0AD0, pin,  0x8000C81);
            msd_write_int(TUTDC0AD1, pin,  0x0);
            msd_write_int(TUTDC0AD2, pin,  0x2);
            msd_write_int(TUTDC0AD3, pin,  0x0);
            msd_write_int(TUTDC0AD4, pin,  (0x6000000| internal_start));
            msd_write_int(TUTDC0AD5, pin,  0x6003E8);  //6f is the internal delay for the TDC
            msd_write_int(TUTDC0AD6, pin,  0xC000001);
            msd_write_int(TUTDC0AD7, pin,   (0x0140800 | pll_invert | (refclkdiv<<8) | hsdiv));   //set resolution of tdc chip aka bin #      asif is playing
            msd_write_int(TUTDC0AD11, pin,  0x4000000); //error handling 
            msd_write_int(TUTDC0AD12, pin,  0x4000000); //extending the counter
            //initialize TDC 1            
            msd_write_int(TUTDC1AD0, pin,  0x8000C81);
            msd_write_int(TUTDC1AD1, pin,  0x0);
            msd_write_int(TUTDC1AD2, pin,  0x2);
            msd_write_int(TUTDC1AD3, pin,  0x0);
            msd_write_int(TUTDC1AD4, pin,  (0x6000000| internal_start));
            msd_write_int(TUTDC1AD5, pin,  0x6003E8);  //6f is the internal delay for the TDC
            msd_write_int(TUTDC1AD6, pin,  0xC000001);
            msd_write_int(TUTDC1AD7, pin,  (0x0140800 | pll_invert | (refclkdiv<<8) | hsdiv));   //set resolution of tdc chip aka bin #      asif is playing
            msd_write_int(TUTDC1AD11, pin,  0x4000000); //error handling 
            msd_write_int(TUTDC1AD12, pin,  0x4000000); //extending the counter
            //initialize TDC 2                                
            msd_write_int(TUTDC2AD0, pin,  0x8000C81);
            msd_write_int(TUTDC2AD1, pin,  0x0);
            msd_write_int(TUTDC2AD2, pin,  0x2);
            msd_write_int(TUTDC2AD3, pin,  0x0);
            msd_write_int(TUTDC2AD4, pin,  (0x6000000| internal_start));
            msd_write_int(TUTDC2AD5, pin,  0x6003E8);  //6f is the internal delay for the TDC
            msd_write_int(TUTDC2AD6, pin,  0xC000001);
            msd_write_int(TUTDC2AD7, pin,   (0x0140800 | pll_invert | (refclkdiv<<8) | hsdiv));  //set resolution of tdc chip aka bin #      asif is playing
            msd_write_int(TUTDC2AD11, pin,  0x4000000); //error handling 
            msd_write_int(TUTDC2AD12, pin,  0x4000000); //extending the counter
            //initialize TDC 3           
            msd_write_int(TUTDC3AD0, pin,  0x8000C81);
            msd_write_int(TUTDC3AD1, pin,  0x0);
            msd_write_int(TUTDC3AD2, pin,  0x2);
            msd_write_int(TUTDC3AD3, pin,  0x0);
            msd_write_int(TUTDC3AD4, pin,  (0x6000000| internal_start));
            msd_write_int(TUTDC3AD5, pin,  0x6003E8);  //6f is the internal delay for the TDC
            msd_write_int(TUTDC3AD6, pin,  0xC000001);
            msd_write_int(TUTDC3AD7, pin,   (0x0140800 | pll_invert | (refclkdiv<<8) | hsdiv));   //set resolution of tdc chip aka bin #      asif is playing
            msd_write_int(TUTDC3AD11, pin,  0x4000000); //error handling 
            msd_write_int(TUTDC3AD12, pin,  0x4000000); //extending the counter
            
            msd_write_int(TUTDC0AD4, pin,  (0x6400000| internal_start));  ///flush TDC Fifo 
                msd_write_int(TUTDC1AD4, pin,  (0x6400000| internal_start));  ///flush TDC Fifo
                    msd_write_int(TUTDC2AD4, pin,  (0x6400000| internal_start));  ///flush TDC Fifo 
                        msd_write_int(TUTDC3AD4, pin,  (0x6400000| internal_start));  ///flush TDC Fifo
                            
                            EVm_TMUHWWait(1);
                            
                            msd_write_int(TUCH0CTRL, pin,  ((WR_ENABLE17 | (0x0 << 16) )|(WR_ENABLE11 | (0x2 << 8) )| ((WR_ENABLE7 | (0x0 << 5) )|(WR_ENABLE4 | (0x0 << 2)) ) ));  // set start and stop input select to Digital arm mode to immediate
                            
                            //delay lines on TMU start = 10.23ns prog + 2.2ns fixed, stop = 10.23ns prog + 2.2ns fixed and trigger = 2.2ns fixed
                            msd_write_int(TUCH0STDLY, pin,  (WR_ENABLE10 | 0x000));  
                            msd_write_int(TUCH0SPDLY, pin,  (WR_ENABLE10 | 0x000));
                            msd_write_int(TUCH0TRDLY, pin,  (WR_ENABLE10 | 0x4FF)); //3ff
                            
                            InitializeDirectPath (pin, i);
                            
            }//if
        }//end for loop
    
    }//initialize

// Start of direct path stuff.

int MakeChannelIndex (int chan)
    {
    
    if(EVm_IsTMUChan(chan))
        return chan - vFXTMU1_A;
    else
        return 0;
    
    }

static MSD_STATUS EVm_GetTMURangeFilterReg(int chan, reg_names& directPathRegister)
    {
    static reg_names MSD_TMU_RANGE_FILTER_REGS[3] =
        {
            TMINARCTL,
            TMINBRCTL,
            TMTRIGRCTL
        };
    
    if(chan == vFXTMU1_A || chan == vFXTMU1_B || chan == vFXTMU1_TRIG)
        directPathRegister = MSD_TMU_RANGE_FILTER_REGS[chan - vFXTMU1_A];
    else if(chan == vFXTMU2_A || chan == vFXTMU2_B || chan == vFXTMU2_TRIG)
        directPathRegister = MSD_TMU_RANGE_FILTER_REGS[chan - vFXTMU2_A];
    else if(chan == vFXTMU3_A || chan == vFXTMU3_B || chan == vFXTMU3_TRIG)
        directPathRegister = MSD_TMU_RANGE_FILTER_REGS[chan - vFXTMU3_A];
    else if(chan == vFXTMU4_A || chan == vFXTMU4_B || chan == vFXTMU4_TRIG)
        directPathRegister = MSD_TMU_RANGE_FILTER_REGS[chan - vFXTMU4_A];
    else
        {
        TraceError ("Invalid Resource to TMU chan (EVm_GetTMURangeFilterReg).");
        return MSD_ERROR;
        }
    return MSD_OK;
    }

bool EVm_IsTMUChan (int chan)
    {
    if (chan >= vFXTMU1_A && chan <= vFXTMU4_TRIG)
        return true;
    return false;
    }

bool EVm_IsTMUSignal (int chan)
    {
    if (chan == vFXTMU1_A || chan == vFXTMU1_B ||
        chan == vFXTMU2_A || chan == vFXTMU2_B ||
        chan == vFXTMU3_A || chan == vFXTMU3_B ||
        chan == vFXTMU4_A || chan == vFXTMU4_B)
        return true;
    return false;
    }

bool EVm_IsTMUTrigger (int chan)
    {
    if (chan == vFXTMU1_TRIG || chan == vFXTMU2_TRIG || 
        chan == vFXTMU3_TRIG || chan == vFXTMU4_TRIG)
        return true;
    return false;
    }

static MSD_STATUS EVm_GetTMUChan(int chan, int *tmu_chan)
    {
    if(tmu_chan != NULL)
        {
        if(chan == vFXTMU1_A || chan == vFXTMU1_B || chan == vFXTMU1_TRIG)
            *tmu_chan = 0;
        else if(chan == vFXTMU2_A || chan == vFXTMU2_B || chan == vFXTMU2_TRIG)
            *tmu_chan = 1;
        else if(chan == vFXTMU3_A || chan == vFXTMU3_B || chan == vFXTMU3_TRIG)
            *tmu_chan = 2;
        else if(chan == vFXTMU4_A || chan == vFXTMU4_B || chan == vFXTMU4_TRIG)
            *tmu_chan = 3;  
        else
            {
            TraceError ("Invalid Resource to TMU chan (EVm_GetTMUChan).");
            return MSD_ERROR;
            }
        }
    return MSD_OK;
    }

//------------------------------------------------------------------------------
//
// MSD_STATUS EVm_SetTMUFilter(const EV_Pgid& pgid, MSD_TMU_FILTER filter)
//
// Connects/disconnects filters associated with the buffered paths and the 
// indirect path.
//
//------------------------------------------------------------------------------
static MSD_STATUS EVm_CreateTMUFilterField(int chan, int& registerField, MSD_TMU_FILTER filter)
    {
    
    static const USHORT filter_settings[MSD_TMU_FILTER_10MHZ + 1] =
        {
            TMP_FILTER_NONE,
            TMP_FILTER_100KHZ,
            TMP_FILTER_1MHZ,
            TMP_FILTER_10MHZ
        };
    
    if(filter > MSD_TMU_FILTER_10MHZ)
        {
        TraceError ("Invalid filter (EVm_SetTMUFilter).");
        return MSD_ERROR;
        }
    
    registerField = WR_ENABLE2 | filter_settings[filter];
    int chanIndex = MakeChannelIndex (chan);
    FXInstrumentShadow& shadow = fx_inst_shadow();
    shadow.Tmu(chanIndex).SetFilter(filter);
    return MSD_OK;
    }

static MSD_TMU_FILTER TranslateTMUFilterToEnum (float filterInput)
    {	// Translate floating point number to enum.
    MSD_TMU_FILTER filter = MSD_TMU_FILTER_NONE;
    if (filterInput == TR_NO_FLOAT)
        filter = MSD_TMU_FILTER_NONE;
    else if (filterInput <= 100001)
        filter = MSD_TMU_FILTER_100KHZ;
    else if (filterInput <= 1000010)
        filter = MSD_TMU_FILTER_1MHZ;
    else if (filterInput <= 10000100)
        filter = MSD_TMU_FILTER_10MHZ;
    else 
        filter = MSD_TMU_FILTER_NOT_SPECIFIED;	// Error condition
    return filter;
    }

static float TranslateTMUFilterToFloat (MSD_TMU_FILTER filterInput)
    {	// Translate enum to floating point number for diags.
    float filter = TR_NO_FLOAT;
    if (filterInput == MSD_TMU_FILTER_NONE)
        filter = TR_NO_FLOAT;
    else if (filterInput == MSD_TMU_FILTER_100KHZ)
        filter = 100000.0;
    else if (filterInput == MSD_TMU_FILTER_1MHZ)
        filter = 1000000.0;
    else if (filterInput == MSD_TMU_FILTER_10MHZ)
        filter = 10000000.0;
    return filter;
    }

static MSD_STATUS EVm_ConnectTMUDirectPathMS(const EV_Pgid& pin, ev_multi_float filterValue, ev_multi_float minVolt, ev_multi_float maxVolt)
    {   // Iterates through sites.
    // Pgid must be single pin.
    MSD_STATUS      sts = MSD_OK;
    int             chan;
    int             site, tmu_chan;
    ev_SiteInfo     sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator sIter(sites);               
    
    reg_names reg;
    int32 regValue;
    
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        { 
        regValue = 0;
        chan = pin.GetTCResource (site);

        MSD_TMU_FILTER filter = TranslateTMUFilterToEnum (filterValue[site]);
        if(EVm_GetTMURangeFilterReg (chan, reg)        == MSD_OK && 
           EVm_GetTMUChan           (chan, &tmu_chan)  == MSD_OK &&
           EVm_CreateTMUFilterField (chan, regValue, filter) == MSD_OK)
            {
            int which_tmu = tmu_chan*128;  //format 128 regsiter
            int chanIndex = MakeChannelIndex (chan);
            FXInstrumentShadow& shadow = fx_inst_shadow();
            // Store the selected path for later use (e.g., status display)
            if (filter == MSD_TMU_FILTER_NONE)
                {
                shadow.Tmu(chanIndex).SetConnectedPath(MSD_TMU_DIRECT_PATH);
                regValue |= WR_ENABLE7 | TMP_PATH_DIRECT_2_8V;
                }
            else
                {
                shadow.Tmu(chanIndex).SetConnectedPath(MSD_TMU_INDIRECT_PATH);
                regValue |= WR_ENABLE7 | TMP_PATH_INDIRECT_2_8V;
                }
            msd_write_int(reg, TCH(which_tmu), regValue); 
            EVm_TMUHWWait(TMP_RELAY_DELAY);
            shadow.Tmu(chanIndex).SetMinVolt(minVolt[site]);
            shadow.Tmu(chanIndex).SetMaxVolt(maxVolt[site]);
            }
        else
            sts = MSD_ERROR;
        }//siteloop
    return sts;
    }

MSD_STATUS EVm_ConnectTMUDirectPath(const EV_Pgid& pgid, MSD_TMU_FILTER filterValue, float minVolt, float maxVolt)
    {
    MSD_STATUS      sts = MSD_OK;
    EV_Pgid         pin;
    MsdPinIterator  pinLoop(pgid);
    ev_multi_float ms_filter  = TranslateTMUFilterToFloat(filterValue);
    ev_multi_float ms_minVolt = minVolt;
    ev_multi_float ms_maxVolt = maxVolt;
    
    for (EV_Pgid pin = pinLoop.Start(); !pinLoop.Done(); pin = pinLoop.Next())
        {
        sts = EVm_ConnectTMUDirectPathMS (pin, ms_filter, ms_minVolt, ms_maxVolt);
        if (sts != MSD_OK) return sts;			    
        }
    return MSD_OK;
    }

MSD_STATUS EVm_ConnectTMUDirectPath(const EV_Pgid& pgid, ev_multi_float filterValue, ev_multi_float minVolt, ev_multi_float maxVolt)
    {
    MSD_STATUS      sts = MSD_OK;
    EV_Pgid         pin;
    MsdPinIterator  pinLoop(pgid);
    
    for (EV_Pgid pin = pinLoop.Start(); !pinLoop.Done(); pin = pinLoop.Next())
        {
        sts = EVm_ConnectTMUDirectPathMS (pin, filterValue, minVolt, maxVolt);
        if (sts != MSD_OK) return sts;			    
        }
    return MSD_OK;
    }

//------------------------------------------------------------------------------
// Connects the DUT through one of the "buffered paths". There are two buffered paths: one for voltages in 
// the range of -5V to 25V and another for voltages between -25V and 100V. This routine selects the
// appropriate path depending on the min/max voltage specified.
//
// Both paths require a filter to be selected.
//------------------------------------------------------------------------------
static MSD_STATUS EVm_ConnectTMUBufferedPathMS(const EV_Pgid& pin, ev_multi_float filterValue, ev_multi_float minVolt, ev_multi_float maxVolt)
    {
    MSD_STATUS      sts = MSD_OK;
    int             chan;
    int             site, tmu_chan;
    ev_SiteInfo     sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator sIter(sites);               
    
    reg_names reg;
    int32 regValue;
    
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        { 
        regValue = 0;
#if 0
        chan = pin.GetTCNum (site);
#else
        chan = pin.GetTCResource (site);
#endif
        MSD_TMU_FILTER filter = TranslateTMUFilterToEnum (filterValue[site]);
        if (filter == MSD_TMU_FILTER_NONE)
            filter = MSD_TMU_FILTER_10MHZ;
        if(EVm_GetTMURangeFilterReg (chan, reg)        == MSD_OK && 
           EVm_GetTMUChan           (chan,&tmu_chan)   == MSD_OK &&
           EVm_CreateTMUFilterField (chan, regValue, filter) == MSD_OK)
            {
            int which_tmu = tmu_chan*128;  //format 128 regsiter
            int chanIndex = MakeChannelIndex (chan);
            FXInstrumentShadow& shadow = fx_inst_shadow();
            // Check if the max voltage is in the range of the 25V buffered path
            if ( ((maxVolt[site] >= TMP_MIN_BUFFERED_PATH_25V_VOLTAGE) && (maxVolt[site] <= TMP_MAX_BUFFERED_PATH_25V_VOLTAGE)) && 
                 ((minVolt[site] >= TMP_MIN_BUFFERED_PATH_25V_VOLTAGE) && (minVolt[site] <= TMP_MAX_BUFFERED_PATH_25V_VOLTAGE)) )
                {
                shadow.Tmu(chanIndex).SetConnectedPath(MSD_TMU_BUFFERED_PATH_25V);
                regValue |= WR_ENABLE7 | TMP_PATH_BUFFERED_25V;
                }
            // Now check if the max voltage is in the rage of the 100V buffered path
            else if (((maxVolt[site] >= TMP_MIN_BUFFERED_PATH_100V_VOLTAGE) && (maxVolt[site] <= TMP_MAX_BUFFERED_PATH_100V_VOLTAGE)) &&
                     ((minVolt[site] >= TMP_MIN_BUFFERED_PATH_100V_VOLTAGE) && (minVolt[site] <= TMP_MAX_BUFFERED_PATH_100V_VOLTAGE)) ) 
                {
                shadow.Tmu(chanIndex).SetConnectedPath(MSD_TMU_BUFFERED_PATH_100V);
                regValue |= WR_ENABLE7 | TMP_PATH_BUFFERED_100V;
                }
            else 
                {    
                TraceError("Error while connecting buffered path - specified voltage out of range - EVm_ConnectTMUBufferedPath");
                return MSD_ERROR;
                }
            msd_write_int(reg, TCH(which_tmu), regValue); 
            EVm_TMUHWWait(TMP_RELAY_DELAY);
            shadow.Tmu(chanIndex).SetMinVolt(minVolt[site]);
            shadow.Tmu(chanIndex).SetMaxVolt(maxVolt[site]);
            }  
        else
            sts = MSD_ERROR;
        }//siteloop
    return sts;
    }

MSD_STATUS EVm_ConnectTMUBufferedPath(const EV_Pgid& pgid, MSD_TMU_FILTER filterValue, float minVolt, float maxVolt)
    {
    MSD_STATUS      sts = MSD_OK;
    EV_Pgid         pin;
    MsdPinIterator  pinLoop(pgid);
    ev_multi_float ms_filter  = TranslateTMUFilterToFloat(filterValue);
    ev_multi_float ms_minVolt = minVolt;
    ev_multi_float ms_MaxVolt = maxVolt;
    
    for (EV_Pgid pin = pinLoop.Start(); !pinLoop.Done(); pin = pinLoop.Next())
        {
        sts = EVm_ConnectTMUBufferedPathMS (pin, ms_filter, minVolt, maxVolt);
        if (sts != MSD_OK) return sts;			    
        }
    return sts;
    }

MSD_STATUS EVm_ConnectTMUBufferedPath(const EV_Pgid& pgid, ev_multi_float filterValue, ev_multi_float minVolt, ev_multi_float maxVolt)
    {
    MSD_STATUS      sts = MSD_OK;
    EV_Pgid         pin;
    MsdPinIterator  pinLoop(pgid);
    
    for (EV_Pgid pin = pinLoop.Start(); !pinLoop.Done(); pin = pinLoop.Next())
        {
        sts = EVm_ConnectTMUBufferedPathMS (pin, filterValue, minVolt, maxVolt);
        if (sts != MSD_OK) return sts;			    
        }
    return sts;
    }
    
//------------------------------------------------------------------------------
// MSD_STATUS EVm_DisconnectTMUPath(const EV_Pgid& pgid)
//
// This routine completely disconnects the TMU channel from the DUT and
// Calbus
//------------------------------------------------------------------------------
MSD_STATUS EVm_DisconnectTMUPath(const EV_Pgid& pgid)
    {
    MSD_STATUS      sts = MSD_OK;
    EV_Pgid         pin;
    int             chan;
    int             site, tmu_chan;
    ev_SiteInfo     sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator sIter(sites);               
    MsdPinIterator   pinLoop(pgid);
    
    reg_names reg;
    int32 regValue;
    
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        { 
        for (pin = pinLoop.Start(); !pinLoop.Done(); pin = pinLoop.Next())
            {
            regValue = 0;
#if 0
            chan = pin.GetTCNum (site);
#else
            chan = pin.GetTCResource (site);
#endif
            if(EVm_GetTMURangeFilterReg(chan, reg) == MSD_OK && EVm_GetTMUChan(chan,&tmu_chan) == MSD_OK)
                {
                int which_tmu = tmu_chan*128;  //format 128 regsiter
                EV_Pgid tmuID = TCH(which_tmu);
                int chanIndex = MakeChannelIndex (chan);
                FXInstrumentShadow& shadow = fx_inst_shadow();
                shadow.Tmu(chanIndex).SetConnectedPath(MSD_TMU_DISCONNECTED_PATH);
                regValue |= WR_ENABLE7 | TMP_PATH_NONE;     // Direct Path
                regValue |= WR_ENABLE10 | TMP_INPUT_OPEN;   // DUT and CAL.
                msd_write_int(reg, tmuID, regValue); 
                EVm_TMUHWWait(TMP_RELAY_DELAY);

                // SPR 148340 - Add a delay after opening the Self-test generator relay
                msd_write_int (TMMISCRCTL, tmuID, WR_ENABLE10 | 0x00000000 | WR_ENABLE7 | 0x00000000);
                EVm_TMUHWWait(TMP_RELAY_DELAY);
                }  
            else
                sts = MSD_ERROR;
            }//pinloop
        }//siteloop
    return sts;
    }

//------------------------------------------------------------------------------
// MSD_STATUS EVm_ConnectTMUDutPath(const EV_Pgid& pgid)
//
// Connects a channel to the DUT 
//------------------------------------------------------------------------------
MSD_STATUS EVm_ConnectTMUDutPath(const EV_Pgid& pgid)
    {
    MSD_STATUS      sts = MSD_OK;
    EV_Pgid         pin;
    int             chan;
    int             site, tmu_chan;
    ev_SiteInfo     sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator sIter(sites);               
    MsdPinIterator   pinLoop(pgid);
    
    reg_names reg;
    int32 regValue;
    
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        {  
        for (pin = pinLoop.Start(); !pinLoop.Done(); pin = pinLoop.Next())
            {
            regValue = 0;
#if 0
            chan = pin.GetTCNum (site);
#else
            chan = pin.GetTCResource (site);
#endif
            if(EVm_GetTMURangeFilterReg(chan, reg) == MSD_OK && EVm_GetTMUChan(chan,&tmu_chan) == MSD_OK)
                {
                int which_tmu = tmu_chan*128;  //format 128 regsiter
                regValue |= WR_ENABLE10 | TMP_INPUT_DUT;
                msd_write_int(reg, TCH(which_tmu), regValue); 
                EVm_TMUHWWait(TMP_RELAY_DELAY);
                }  
            else
                sts = MSD_ERROR;
            }//pinloop
        }//siteloop
    return sts;
    }
//------------------------------------------------------------------------------
// MSD_STATUS EVm_ConnectTMUCalBusPath(const EV_Pgid& pgid)
// Connects a channel to the internal cal bus
//------------------------------------------------------------------------------
MSD_STATUS EVm_ConnectTMUCalBusPath(const EV_Pgid& pgid)
    {
    EV_Pgid         pin;
    int             chan;
    int             site, tmu_chan;
    ev_SiteInfo     sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator sIter(sites);               
    MsdPinIterator   pinLoop(pgid);
    
    reg_names reg;
    int32 regValue;
    
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        {  
        for (pin = pinLoop.Start(); !pinLoop.Done(); pin = pinLoop.Next())
            {
            regValue = 0;
#if 0
            chan = pin.GetTCNum (site);
#else
            chan = pin.GetTCResource (site);
#endif
            if(EVm_GetTMURangeFilterReg(chan, reg) == MSD_OK && EVm_GetTMUChan(chan,&tmu_chan) == MSD_OK)
                {
                int which_tmu = tmu_chan*128;  //format 128 regsiter
                regValue |= WR_ENABLE10 | TMP_INPUT_CALBUS;
                msd_write_int(reg, TCH(which_tmu), regValue); 
                EVm_TMUHWWait(TMP_RELAY_DELAY);
                }  
            }//pinloop
        }//siteloop
    return MSD_OK;  
    }

//------------------------------------------------------------------------------
// MSD_STATUS EVm_DisconnectTMUCalbusFromBackplane(const EV_Pgid& pgid)
//------------------------------------------------------------------------------
MSD_STATUS EVm_DisconnectTMUCalbusFromBackplane(const EV_Pgid& pgid)
    {
    EV_Pgid         pin;
    int             chan;
    int             site, tmu_chan;
    ev_SiteInfo     sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator sIter(sites);               
    MsdPinIterator   pinLoop(pgid);
    
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        { 
        for (pin = pinLoop.Start(); !pinLoop.Done(); pin = pinLoop.Next())
            {
#if 0
            chan = pin.GetTCNum (site);
#else
            chan = pin.GetTCResource (site);
#endif
            if(EVm_GetTMUChan(chan,&tmu_chan) == MSD_OK)
                {
                int which_tmu = tmu_chan*128;  //format 128 regsiter
                msd_write_int(TMMISCRCTL, TCH(which_tmu),WR_ENABLE2 | 0x00000000); 
                }  
            }//pinloop
        }//siteloop
    return MSD_OK;  
    }

//------------------------------------------------------------------------------
// MSD_STATUS EVm_ConnectTMUCalbusToBackplane(const EV_Pgid& pgid)
//------------------------------------------------------------------------------
MSD_STATUS EVm_ConnectTMUCalbusToBackplane(const EV_Pgid& pgid)
    {
    EV_Pgid         pin;
    int             chan;
    int             site, tmu_chan;
    ev_SiteInfo     sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator sIter(sites);               
    MsdPinIterator   pinLoop(pgid);
    
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        { 
        for (pin = pinLoop.Start(); !pinLoop.Done(); pin = pinLoop.Next())
            {
#if 0
            chan = pin.GetTCNum (site);
#else
            chan = pin.GetTCResource (site);
#endif
            if(EVm_GetTMUChan(chan,&tmu_chan) == MSD_OK)
                {
                int which_tmu = tmu_chan*128;  //format 128 regsiter
                msd_write_int(TMMISCRCTL, TCH(which_tmu),WR_ENABLE2 | 0x00000003); 
                }  
            }//pinloop
        }//siteloop
    return MSD_OK;  
    }
//------------------------------------------------------------------------------
//unsigned int EVm_TMULevelDACCode(const EV_Pgid& pgid, MSD_TMU_LEVEL_DAC DAC, double Level)
//------------------------------------------------------------------------------
static unsigned int EVm_TMULevelDACCode(int chan, MSD_TMU_LEVEL_DAC DAC, double Level)
    {
    double ScaledLevel      = 0.0;
    unsigned int dac_code   = 0;
    double CalibratedLevel  = Level;
    MSD_TMU_PATH path;
    MSD_TMU_FILTER filter;
    
    int chanIndex = MakeChannelIndex (chan);
    FXInstrumentShadow& shadow = fx_inst_shadow();
    path = shadow.Tmu(chanIndex).GetConnectedPath();
    filter = shadow.Tmu(chanIndex).GetFilter();
    
    double gain =   mycal.GetLevelGain  (chanIndex, path, filter, DAC);
    double offset = mycal.GetLevelOffset(chanIndex, path, filter, DAC);
    if (gain != TR_NO_FLOAT && offset != TR_NO_FLOAT)
        CalibratedLevel = Level * gain + offset;
    
    switch (path)
        {
        case DirectPath:
        case IndirectPath:
            ScaledLevel = CalibratedLevel;
            break;
        case BufferedPath_25V:
            ScaledLevel = (CalibratedLevel + TMP_BUFFERED_PATH_25V_OFFSET)*TMP_BUFFERED_PATH_25V_ATTENUATION;
            break;
        case BufferedPath_100V:
            ScaledLevel = (CalibratedLevel + TMP_BUFFERED_PATH_100V_OFFSET)*TMP_BUFFERED_PATH_100V_ATTENUATION;
            break;
        default:
            TraceError("Error while scaling level - invalid path");
            ScaledLevel = 0.0;
            break;
        }
    
    dac_code = int((TMP_LEVEL_DAC_CODES*(ScaledLevel*TMP_PAD_FACTOR+TMP_VREF))/(2*TMP_VREF)+0.5);
    return dac_code;
    }
//------------------------------------------------------------------------------
// unsigned int EVm_TMUHystDACCode(const EV_Pgid& pgid, MSD_TMU_LEVEL_DAC DAC, double Level)
//----------------------------------------- -------------------------------------
static unsigned int EVm_TMUHystDACCode(int chan, MSD_TMU_LEVEL_DAC DAC, double Level)
    {
    double ScaledLevel = 0.0;
    unsigned int dac_code = 0;
    double CalibratedLevel = Level;
    MSD_TMU_PATH path;
    MSD_TMU_FILTER filter;
    
    int chanIndex = MakeChannelIndex (chan);
    FXInstrumentShadow& shadow = fx_inst_shadow();
    path = shadow.Tmu(chanIndex).GetConnectedPath();
    filter = shadow.Tmu(chanIndex).GetFilter();
    
    if (Level < TMP_MIN_USER_HYSTERESIS)
        Level = TMP_MIN_USER_HYSTERESIS;
    
    double gain   = mycal.GetHystGain  (chanIndex, path, filter, DAC);
    double offset = mycal.GetHystOffset(chanIndex, path, filter, DAC);
    if (gain != TR_NO_FLOAT && offset != TR_NO_FLOAT)
        CalibratedLevel = Level * gain + offset;
    
    switch (path) 
        {
        case DirectPath:
        case IndirectPath:
            if(TMP_MAX_DIRECT_PATH_HYST + 0.00001 < Level)
                {
                TraceError("Max Hyst for direct path is 100mV");
                ScaledLevel = 0.0;
                }
            else 
                ScaledLevel = CalibratedLevel;
            break;
        case BufferedPath_25V:
            if(TMP_MAX_25V_HYST + 0.00001 < Level)
                {
                TraceError("Max Hyst for 25V path is 500mV");
                ScaledLevel = 0.0;
                }
            else      
                ScaledLevel = CalibratedLevel * TMP_BUFFERED_PATH_25V_ATTENUATION;
            break;
        case BufferedPath_100V:
            if(TMP_MAX_100V_HYST + 0.00001 < Level)
                {
                TraceError("Max Hyst for 100V path is 2V");
                ScaledLevel = 0.0;
                }
            else   
                ScaledLevel = CalibratedLevel * TMP_BUFFERED_PATH_100V_ATTENUATION;
            break;
        default:
            TraceError("Error while scaling hysteresis level - invalid path");
            ScaledLevel = 0.0;
            break;
        }
    
    if (ScaledLevel < TMP_MIN_HYSTERESIS)
        dac_code = 0;
    else
        dac_code = int((((TMP_PAD_FACTOR*ScaledLevel)/80E-3 + 0.25)*TMP_HYST_DAC_CODES)/TMP_VREF);
    return dac_code;
    }


//------------------------------------------------------------------------------
// MSD_STATUS EVm_ApplyTMUSignalLevels(int chan, bool *anyPinsFound = 0)
//------------------------------------------------------------------------------
MSD_STATUS EVm_ApplyTMUSignalLevels(int chan, bool *anyPinsFound)
{
    double StartThreshold               = 0.0;
    double StartHysteresis              = 0.0;
    double StopThreshold                = 0.0;
    double StopHysteresis               = 0.0;
    unsigned int ReferenceChannel       = 0;
    unsigned short StartThresholdDac    = 0;
    unsigned short StartHysteresisDac   = 0;
    unsigned short StopThresholdDac     = 0;
    unsigned short StopHysteresisDac    = 0;
    reg_names StartThresholdRegister ;
    reg_names StartHysteresisRegister;
    reg_names StopThresholdRegister  ;
    reg_names StopHysteresisRegister ;
    double voh,vohHyst,vol,volHyst,vmax,vmin;
    bool error = false;
    char err_msg[256];
    bool isChanA = true;
    FXInstrumentShadow& shadow = fx_inst_shadow();
    sprintf(err_msg,"No Error");
    int tmu_chan;

    if(EVm_GetTMUChan(chan,&tmu_chan) == MSD_OK)
        {
				if (anyPinsFound)
					{
					*anyPinsFound = true;  // at least one pin to program
					}
        
        MSD_TMU_MEASURE meas_type = shadow.System().GetTMUMeasureType();
        int chanIndex = MakeChannelIndex (chan);
        
        voh     = shadow.Tmu(chanIndex).GetVoh();
        vol     = shadow.Tmu(chanIndex).GetVol();
        vohHyst = shadow.Tmu(chanIndex).GetVohHyst();
        volHyst = shadow.Tmu(chanIndex).GetVolHyst();
        vmax    = shadow.Tmu(chanIndex).GetMaxVolt();
        vmin    = shadow.Tmu(chanIndex).GetMinVolt();
        
        switch(meas_type) 
            {
            case MSD_TMU_RISETIME_MEASURE:
            case MSD_TMU_FALLTIME_MEASURE:
            case MSD_TMU_PULSEWIDTH_MEASURE:
            case MSD_TMU_DELAY_MEASURE:
                
                if (vol > vmax)
                    {
                    sprintf(err_msg,"Vol is greater than Vmax");
                    error = true;
                    }
                else if (vol < vmin) 
                    {
                    sprintf(err_msg,"Vol is less than Vmin");
                    error = true;
                    } 
                else if (voh > vmax)
                    {
                    sprintf(err_msg,"Voh is greater than Vmax");
                    error = true;
                    }
                else if (voh < vmin)
                    {
                    sprintf(err_msg,"Voh is less than Vmin");
                    error = true;
                    }
                break;
            case MSD_TMU_FREQUENCY_MEASURE:
            case MSD_TMU_PERIOD_MEASURE:
            case MSD_TMU_DUTYCYCLE_MEASURE:
            case MSD_TMU_DIGITIZED_MEASURE:
                if (voh > vmax)
                    {
                    sprintf(err_msg,"Voh is greater than Vmax");
                    error = true;
                    }
                else if (voh < vmin)
                    {
                    sprintf(err_msg,"Voh is less than Vmin");
                    error = true;
                    } 
                break;
                
            default:
                {
                sprintf(err_msg, "Error while applying signal levels - invalid measurement mode");
                error = true;
                }
                break;
            }
        
        if (error)
            {
            strcat(err_msg," (EVm_ApplyTMUSignalLevels)");
            TraceError(err_msg);
            return MSD_ERROR;
            }
        
        switch(meas_type) 
            {
            case MSD_TMU_RISETIME_MEASURE:
                StartThreshold       = vol;
                StartHysteresis      = volHyst;
                StopThreshold        = voh;
                StopHysteresis       = vohHyst;
                break;
                
                
            case MSD_TMU_FALLTIME_MEASURE:
                StartThreshold       = voh;
                StartHysteresis      = vohHyst;
                StopThreshold        = vol;
                StopHysteresis       = volHyst;
                break;
                
            case MSD_TMU_PULSEWIDTH_MEASURE:
            case MSD_TMU_DELAY_MEASURE:   
                if(shadow.System().GetTMUStartCmp() == MSD_TMU_CMPHI_INPUT) 
                    {
                    StartThreshold       = voh;
                    StartHysteresis      = vohHyst;
                    }
                else 
                    {
                    StartThreshold       = vol;
                    StartHysteresis      = volHyst;
                    }
                
                if(shadow.System().GetTMUStopCmp() == MSD_TMU_CMPHI_INPUT) 
                    {
                    StopThreshold       = voh;
                    StopHysteresis      = vohHyst;
                    }
                else 
                    {
                    StopThreshold       = vol;
                    StopHysteresis      = volHyst;
                    }
                break;
                
            case MSD_TMU_FREQUENCY_MEASURE:
            case MSD_TMU_PERIOD_MEASURE:  
            case MSD_TMU_DUTYCYCLE_MEASURE:
            case MSD_TMU_DIGITIZED_MEASURE:  
                if(shadow.System().GetTMUStartCmp() == MSD_TMU_CMPHI_INPUT) 
                    {
                    StopThreshold       = voh;
                    StopHysteresis      = vohHyst;
                    StartThreshold      = vol;
                    StartHysteresis     = volHyst;
                    }   
                else 
                    {
                    StopThreshold       = vol;
                    StopHysteresis      = volHyst;
                    StartThreshold      = voh;
                    StartHysteresis     = vohHyst;
                    } 
                break;
                
            default:
                TraceError("Error while applying signal levels - invalid measurement mode (EVm_ApplyTMUSignalLevels)");
                return MSD_ERROR;
            }
        
        
        if ((chan == vFXTMU1_A) || (chan == vFXTMU2_A) || (chan == vFXTMU3_A) || (chan == vFXTMU4_A))
            {
            //                      StartThresholdRegister  = TUCH0STTHD;
            //                      StartHysteresisRegister = TUCH0STHYA;
            //                      StopThresholdRegister   = TUCH0SPTHD;
            //                      StopHysteresisRegister  = TUCH0SPHYA;
            StartThresholdRegister  = TMDUTATHD;
            StartHysteresisRegister = TMDUTAHYA;
            StopThresholdRegister   = TMDUTBTHD;
            StopHysteresisRegister  = TMDUTBHYA;
            isChanA = true;
            }
        else if ((chan == vFXTMU1_B) || (chan == vFXTMU2_B) || (chan == vFXTMU3_B) || (chan == vFXTMU4_B))
            {
            //                      StartThresholdRegister  = TUCH0STTHD;
            //                      StartHysteresisRegister = TUCH0STHYB;
            //                      StopThresholdRegister   = TUCH0SPTHD;
            //                      StopHysteresisRegister  = TUCH0SPHYB;
            StartThresholdRegister  = TMDUTATHD;
            StartHysteresisRegister = TMDUTAHYB;
            StopThresholdRegister   = TMDUTBTHD;
            StopHysteresisRegister  = TMDUTBHYB;
            isChanA = false;
            }
        else 
            {
            TraceError("Error while applying signal levels - invalid signal pin");
            return MSD_ERROR;
            }
        
        if(isChanA)
            {
            StartThresholdDac  = EVm_TMULevelDACCode(chan, MSD_TMU_INPUT_A_START,     StartThreshold);
            StartHysteresisDac = EVm_TMUHystDACCode (chan, MSD_TMU_INPUT_A_START_HYST, StartHysteresis);
            }
        else
            {
            StartThresholdDac  = EVm_TMULevelDACCode(chan, MSD_TMU_INPUT_B_START,      StartThreshold);
            StartHysteresisDac = EVm_TMUHystDACCode (chan, MSD_TMU_INPUT_B_START_HYST, StartHysteresis); 
            }  
        
        int which_tmu = tmu_chan*128;  //format 128 regsiter
        // Synchronizing read:  make sure one DAC write has completed
        // before starting the next one.  This one protects against
        // pending DAC writes from previous driver calls.  SPR 146225
        msd_read_int(TUCH0STAT,  TCH(which_tmu)); 
        msd_write_int(StartThresholdRegister,  TCH(which_tmu),WR_ENABLE12 | StartThresholdDac); 
        msd_read_int(TUCH0STAT,  TCH(which_tmu)); 
        msd_write_int(StartHysteresisRegister, TCH(which_tmu),WR_ENABLE12 | StartHysteresisDac); 
        msd_read_int(TUCH0STAT,  TCH(which_tmu)); 
        
        if(isChanA)
            {  
            StopThresholdDac   = EVm_TMULevelDACCode(chan, MSD_TMU_INPUT_A_STOP,      StopThreshold);
            StopHysteresisDac  = EVm_TMUHystDACCode (chan, MSD_TMU_INPUT_A_STOP_HYST, StopHysteresis);
            }
        else
            {
            StopThresholdDac   = EVm_TMULevelDACCode(chan, MSD_TMU_INPUT_B_STOP,      StopThreshold);
            StopHysteresisDac  = EVm_TMUHystDACCode (chan, MSD_TMU_INPUT_B_STOP_HYST, StopHysteresis);      
            }
        
        msd_write_int(StopThresholdRegister,  TCH(which_tmu),WR_ENABLE12 | StopThresholdDac); 
        // Synchronizing read:  make sure one DAC write has completed
        // before starting the next one.  SPR 146225
        msd_read_int(TUCH0STAT,  TCH(which_tmu)); 
        msd_write_int(StopHysteresisRegister, TCH(which_tmu),WR_ENABLE12 | StopHysteresisDac); 
        
        } 
    return MSD_OK; 
} 


//------------------------------------------------------------------------------
// MSD_STATUS EVm_ApplyTMUSignalLevels(const EV_Pgid& pgid)
//------------------------------------------------------------------------------
MSD_STATUS EVm_ApplyTMUSignalLevels(const EV_Pgid& pgid)
{
    EV_Pgid         pin;
    int             chan;
    int             site, tmu_chan;
    ev_SiteInfo     sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator sIter(sites);               
    MsdPinIterator   pinLoop(pgid);
    
    bool anyPinsFound = false;
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        {  
        for (pin = pinLoop.Start(); !pinLoop.Done(); pin = pinLoop.Next())
            {
        	chan = pin.GetTCResource (site);

            EVm_ApplyTMUSignalLevels(chan, &anyPinsFound);
            }//pinloop
        }//siteloop
    if (anyPinsFound)
      {
        // If any pins were programmed (i.e. any DAC values written), then do
        // a final synchronizing read, to make sure the final DAC write is
        // complete.
        int which_tmu = chan*128;
        msd_read_int(TUCH0STAT,  TCH(which_tmu)); 
        EVm_TMUHWWait(TMP_LEVEL_DAC_DELAY);
      }
    //msd_start_block_write (100);
    return MSD_OK; 
}


//------------------------------------------------------------------------------
// MSD_STATUS EVm_ApplyTMUTriggerLevels(int chan, bool *anyPinsFound = 0)
//------------------------------------------------------------------------------
MSD_STATUS EVm_ApplyTMUTriggerLevels(int chan, bool *anyPinsFound)
{
    unsigned short TriggerThresholdDac   = 0;
    unsigned short TriggerHysteresisDac  = 0;
    unsigned int trigger_thd_offset  = 0;
    unsigned int trigger_hyst_offset = 0;
    reg_names TriggerThresholdRegister ;
    reg_names TriggerHysteresisRegister;
    
    int         tmu_chan;
    FXInstrumentShadow& shadow = fx_inst_shadow();
    MSD_TMU_ARM arm_mode      =  shadow.System().GetTMUArmMode();

    if(EVm_GetTMUChan(chan,&tmu_chan) == MSD_OK  )
        {
        int which_tmu = tmu_chan*128;  //format 128 regsiter
        int chanIndex = MakeChannelIndex (chan);
        
				if (anyPinsFound)
					{
					*anyPinsFound = true;  // at least one pin to program
					}
        if (shadow.Tmu(chanIndex).GetVTrig() > shadow.Tmu(chanIndex).GetMaxVolt())
            {
            TraceError("Trigger level greater than maximum voltage");
            return MSD_ERROR;
            }
        else if (shadow.Tmu(chanIndex).GetVTrig() < shadow.Tmu(chanIndex).GetMinVolt()) 
            {
            TraceError("Trigger level less than minimum voltage");
            return MSD_ERROR;
            }
        
        TriggerThresholdDac   = EVm_TMULevelDACCode(chan, MSD_TMU_TRIGGER,      shadow.Tmu(chanIndex).GetVTrig());
        TriggerHysteresisDac  = EVm_TMUHystDACCode (chan, MSD_TMU_TRIGGER_HYST, shadow.Tmu(chanIndex).GetVTrigHyst());
        
        // Synchronizing read:  make sure one DAC write has completed
        // before starting the next one.
        int status_pin1 = msd_read_int(TUCH0STAT, TCH(which_tmu)  ) & 0x80000000;
        
        msd_write_int(TMDUTTRTHD, TCH(which_tmu),WR_ENABLE12 | TriggerThresholdDac); 
        status_pin1 = msd_read_int(TUCH0STAT, TCH(which_tmu)  ) & 0x80000000;  // synchronizing read
        msd_write_int(TMDUTTRHYS, TCH(which_tmu),WR_ENABLE12 | TriggerHysteresisDac); 
        }  
    return MSD_OK;  
}

//------------------------------------------------------------------------------
// MSD_STATUS EVm_ApplyTMUTriggerLevels(const EV_Pgid& pgid)
//------------------------------------------------------------------------------
MSD_STATUS EVm_ApplyTMUTriggerLevels(const EV_Pgid& pgid)
    {
    EV_Pgid         pin;
    int             chan;
    int             site;
    ev_SiteInfo     sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator sIter(sites);               
    MsdPinIterator   pinLoop(pgid);
    
    bool anyPinsFound = false;
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        { 
        for (pin = pinLoop.Start(); !pinLoop.Done(); pin = pinLoop.Next())
            {
        	chan = pin.GetTCResource (site);

            EVm_ApplyTMUTriggerLevels(chan, &anyPinsFound);
            }//pinloop
        }//siteloop
        if (anyPinsFound)
          {
            // If any pins were programmed (i.e. any DAC values written), then do
            // a final synchronizing read, to make sure the final DAC write is
            // complete.
            int which_tmu = chan*128;  //format 128 regsiter
            msd_read_int(TUCH0STAT,  TCH(which_tmu)); 
            EVm_TMUHWWait(TMP_LEVEL_DAC_DELAY);
          }
    return MSD_OK;  
    }

//------------------------------------------------------------------------------
// MSD_STATUS EVm_SetTMUCalpot(int chan, MSD_TMU_CAL_POT_REG calpot_reg, unsigned char value)
//------------------------------------------------------------------------------
MSD_STATUS EVm_SetTMUCalpot(int chan, MSD_TMU_CAL_POT_REG calPotWiper, unsigned char value)
    {
    reg_names poteniometerRegister;
    int             tmu_chan;
    
    if(EVm_GetTMUChan(chan,&tmu_chan) == MSD_OK)
        {
        int which_tmu = tmu_chan*128;  //format 128 regsiter
        FXInstrumentShadow& shadow = fx_inst_shadow();
        if (calPotWiper == MSD_TMU_WIPER_A)
            {
            if ((chan == vFXTMU1_A) || (chan == vFXTMU2_A) || (chan == vFXTMU3_A) || (chan == vFXTMU4_A))
                poteniometerRegister = TMINAPT25;
            else if ((chan == vFXTMU1_B) || (chan == vFXTMU2_B) || (chan == vFXTMU3_B) || (chan == vFXTMU4_B))
                poteniometerRegister = TMINBPT25;
            else if ((chan == vFXTMU1_TRIG) || (chan == vFXTMU2_TRIG) || (chan == vFXTMU3_TRIG) || (chan == vFXTMU4_TRIG))
                poteniometerRegister = TMTRGPT25;
            else
                return MSD_ERROR;
            }
        else
            {
            if ((chan == vFXTMU1_A) || (chan == vFXTMU2_A) || (chan == vFXTMU3_A) || (chan == vFXTMU4_A))
                poteniometerRegister = TMINAPT100;
            else if ((chan == vFXTMU1_B) || (chan == vFXTMU2_B) || (chan == vFXTMU3_B) || (chan == vFXTMU4_B))
                poteniometerRegister = TMINBPT100;
            else if ((chan == vFXTMU1_TRIG) || (chan == vFXTMU2_TRIG) || (chan == vFXTMU3_TRIG) || (chan == vFXTMU4_TRIG))
                poteniometerRegister = TMTRGPT100;
            else
                return MSD_ERROR;
            }  
        msd_read_int(TUCH0STAT, TCH(which_tmu));  // synchronizing read
        msd_write_int(poteniometerRegister, TCH(which_tmu), value); 
        EVm_TMUHWWait(100); // SPR 148340 Move inside etic for Calibration
        }
    return MSD_OK;  
    }


//------------------------------------------------------------------------------
// MSD_STATUS EVm_SetTMUCalpot(const EV_Pgid& pgid, MSD_TMU_CAL_POT_REG calpot_reg, unsigned char value)
//------------------------------------------------------------------------------
MSD_STATUS EVm_SetTMUCalpot(const EV_Pgid& pgid, MSD_TMU_CAL_POT_REG calPotWiper, unsigned char value)
    {
    reg_names poteniometerRegister;
    
    EV_Pgid         pin;
    int             chan;
    int             site, tmu_chan;
    ev_SiteInfo     sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator sIter(sites);               
    MsdPinIterator   pinLoop(pgid);
    
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        { 
        for (pin = pinLoop.Start(); !pinLoop.Done(); pin = pinLoop.Next())
            {
#if 0
            chan = pin.GetTCNum (site);
#else
            chan = pin.GetTCResource (site);
#endif
            EVm_SetTMUCalpot(chan, calPotWiper, value);
            }//pinloop
        }//siteloop
    return MSD_OK;  
    }

//------------------------------------------------------------------------------
// MSD_STATUS EVm_StartTMUSelfTestWaveform(const EV_Pgid& pgid)
//------------------------------------------------------------------------------
MSD_STATUS EVm_StartTMUSelfTestWaveform(const EV_Pgid& pgid, MSD_TMU_CAL_AC_TEST_RANGE testRange, unsigned int period, unsigned int pulseWidth, unsigned int count)
    {
    EV_Pgid         pin;
    int             chan;
    int             site, tmu_chan;
    ev_SiteInfo     sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator sIter(sites);               
    MsdPinIterator   pinLoop(pgid);
    unsigned int    delay = 0;
    
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        { 
        for (pin = pinLoop.Start(); !pinLoop.Done(); pin = pinLoop.Next())
            {
#if 0
            chan = pin.GetTCNum (site);
#else
            chan = pin.GetTCResource (site);
#endif
            if(EVm_GetTMUChan(chan,&tmu_chan) == MSD_OK)
                {
                int which_tmu = tmu_chan*128;  //format 128 regsiter
                int32 regValue = 0;
                
                // Self-test select register:  0 == drive low (keep bus quiet)
                msd_write_int (TMSTSEL, TCH(which_tmu), WR_ENABLE2 | 0x00000000);
                
                // Close appropriate FET switches (for low/high voltage wvfm),
                // or relay (for Hi-current wvfm).  Wait 1 msec for FET
                // switches, or 8 msec for the relay.
                if (testRange == MSD_TMU_TEST_LOW_VOLTAGE) 
                    {                
                    regValue = WR_ENABLE10 | 0x00000200 | WR_ENABLE7 | 0x00000000;
                    delay = 1;               
                    }
                if (testRange == MSD_TMU_TEST_HIGH_VOLTAGE)
                    {
                    regValue = WR_ENABLE10 | 0x00000300 | WR_ENABLE7 | 0x00000000;
                    delay = 1;               
                    }
                if (testRange == MSD_TMU_TEST_HIGH_CURRENT)
                    {
                    regValue = WR_ENABLE10 | 0x00000000 | WR_ENABLE7 | 0x00000040;
                    delay = 8;            
                    }

                // SPR 149635 - don't wait if the relay was already closed
                int32 oldValue = msd_read_int(TUCH0STAT, TCH(which_tmu));
                oldValue &= 0x340;
                oldValue |= (WR_ENABLE10 | WR_ENABLE7);
                if (regValue != oldValue)
                    {
                    msd_write_int (TMMISCRCTL, TCH(which_tmu), regValue);
                    StiIDriver::WaitmSec(delay); // If changed, wait for it
                    }
                // Self-test select register:  1 == self-generated wvfm
                msd_write_int (TMSTSEL, TCH(which_tmu), WR_ENABLE2 | 0x00000001);                
                
                // Set period, pulse width, and reset pulse counter.
                msd_write_int (TMSTWFPER,  TCH(which_tmu), period);
                msd_write_int (TMSTWFPLSW, TCH(which_tmu), pulseWidth);
                msd_write_int (TMSTWFMOD,  TCH(which_tmu), 0x00000000);
                
                // SPR 149635 - remove change from 148340
                // First pulse starts when TMSTWFMOD goes non-zero.
                if (count)
                    {
                    // program a finite pulse count.                    
                    msd_write_int (TMSTWFPLSN, TCH(which_tmu), count);
                    msd_write_int (TMSTWFMOD,  TCH(which_tmu), 0x00000001);
                    }
                else
                    // program for free-running clock.                    
                    msd_write_int (TMSTWFMOD,  TCH(which_tmu), 0x00000002);
                
                }  
            }//pinloop
        }//siteloop
    return MSD_OK;  
    }
//------------------------------------------------------------------------------
// MSD_STATUS EVm_StopTMUSelfTestWaveform(const EV_Pgid& pgid)
//------------------------------------------------------------------------------
MSD_STATUS EVm_StopTMUSelfTestWaveform(const EV_Pgid& pgid)
    {
    EV_Pgid         pin;
    int             chan;
    int             site, tmu_chan;
    ev_SiteInfo     sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator sIter(sites);               
    MsdPinIterator   pinLoop(pgid);
    
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        { 
        for (pin = pinLoop.Start(); !pinLoop.Done(); pin = pinLoop.Next())
            {
#if 0
            chan = pin.GetTCNum (site);
#else
            chan = pin.GetTCResource (site);
#endif
            if(EVm_GetTMUChan(chan,&tmu_chan) == MSD_OK)
                {
                int which_tmu = tmu_chan*128;  //format 128 regsiter
                msd_write_int (TMSTSEL, TCH(which_tmu), WR_ENABLE2 | 0x00000000);
                
                {
                // Open the self-test connect relay and the self-test hi / low
                // voltage signal paths.
                // BJW, 2007-06-12
                int32 regValue = 0;
                regValue = WR_ENABLE10 | 0x00000000 | WR_ENABLE7 | 0x00000000;
                msd_write_int (TMMISCRCTL, TCH(which_tmu), regValue);
                }
                }  
            }//pinloop
        }//siteloop
    return MSD_OK;  
    }

MSD_STATUS EVm_SetTMUStartStopSelect (int chan, MSD_TMU_START_STOP_SELECT select)
    {
    static const int32 selectSettings[MSD_TMU_BSTART_BSTOP + 1] =
        {
            0x00000000,
            0x00000008,
            0x00000010,
            0x00000018
        };
    int             tmu_chan;

    if(EVm_GetTMUChan(chan,&tmu_chan) == MSD_OK)
        {
        int which_tmu = tmu_chan*128;  //format 128 regsiter
        msd_write_int (TMSTSEL, TCH(which_tmu), WR_ENABLE5 | selectSettings[select]);
        }  
    return MSD_OK;  
    }

//------------------------------------------------------------------------------
// MSD_STATUS EVm_SetTMUVoh(const EV_Pgid& pgid, double voh) 
//------------------------------------------------------------------------------
static MSD_STATUS EVm_SetTMUVohMS(const EV_Pgid& pin, ev_multi_float voh) 
    {   // Iterates through sites.
    // Pgid must be single pin.
    MSD_STATUS      sts = MSD_OK;
    int             site;
    ev_SiteInfo     sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator sIter(sites);               
    FXInstrumentShadow& shadow = fx_inst_shadow();
    
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        { 
        int chan = pin.GetTCResource(site);
        int chanIndex = MakeChannelIndex (chan);
        shadow.Tmu(chanIndex).SetVoh(voh[site]);
        }//siteloop
    return sts;
    }

MSD_STATUS EVm_SetTMUVoh(const EV_Pgid& pgid, float voh)
    {
    MSD_STATUS      sts = MSD_OK;
    EV_Pgid         pin;
    MsdPinIterator  pinLoop(pgid);
    ev_multi_float ms_voh = voh;
    
    for (EV_Pgid pin = pinLoop.Start(); !pinLoop.Done(); pin = pinLoop.Next())
        {
        sts = EVm_SetTMUVohMS (pin, ms_voh);
        if (sts != MSD_OK) return sts;			    
        }
    return MSD_OK;
    }

//------------------------------------------------------------------------------
// MSD_STATUS EVm_SetTMUVol(const EV_Pgid& pgid, double vol) 
//------------------------------------------------------------------------------
static MSD_STATUS EVm_SetTMUVolMS(const EV_Pgid& pin, ev_multi_float vol) 
    {   // Iterates through sites.
    // Pgid must be single pin.
    MSD_STATUS      sts = MSD_OK;
    int             site;
    ev_SiteInfo     sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator sIter(sites);               
    FXInstrumentShadow& shadow = fx_inst_shadow();
    
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        { 
        int chan = pin.GetTCResource (site);
        int chanIndex = MakeChannelIndex (chan);
        shadow.Tmu(chanIndex).SetVol(vol[site]);
        }//siteloop
    return sts;
    }

MSD_STATUS EVm_SetTMUVol(const EV_Pgid& pgid, float vol)
    {
    MSD_STATUS      sts = MSD_OK;
    EV_Pgid         pin;
    MsdPinIterator  pinLoop(pgid);
    ev_multi_float ms_vol = vol;
    
    for (EV_Pgid pin = pinLoop.Start(); !pinLoop.Done(); pin = pinLoop.Next())
        {
        sts = EVm_SetTMUVolMS (pin, ms_vol);
        if (sts != MSD_OK) return sts;			    
        }
    return MSD_OK;
    }
//------------------------------------------------------------------------------
// MSD_STATUS EVm_SetTMUVohHyst(const EV_Pgid& pgid, double vohHyst) 
//------------------------------------------------------------------------------
static MSD_STATUS EVm_SetTMUVohHystMS(const EV_Pgid& pin, ev_multi_float vohHyst) 
    {   // Iterates through sites.
    // Pgid must be single pin.
    MSD_STATUS      sts = MSD_OK;
    int             site;
    ev_SiteInfo     sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator sIter(sites);               
    FXInstrumentShadow& shadow = fx_inst_shadow();
    
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        { 
        int chan = pin.GetTCResource (site);
        int chanIndex = MakeChannelIndex (chan);
        shadow.Tmu(chanIndex).SetVohHyst(vohHyst[site]);
        }//siteloop
    return sts;
    }

MSD_STATUS EVm_SetTMUVohHyst(const EV_Pgid& pgid, float vohHyst)
    {
    MSD_STATUS      sts = MSD_OK;
    EV_Pgid         pin;
    MsdPinIterator  pinLoop(pgid);
    ev_multi_float ms_vohHyst = vohHyst;
    
    for (EV_Pgid pin = pinLoop.Start(); !pinLoop.Done(); pin = pinLoop.Next())
        {
        sts = EVm_SetTMUVohHystMS (pin, ms_vohHyst);
        if (sts != MSD_OK) return sts;			    
        }
    return MSD_OK;
    }
//------------------------------------------------------------------------------
// MSD_STATUS EVm_SetTMUVolHyst(const EV_Pgid& pgid, double volHyst) 
//------------------------------------------------------------------------------
static MSD_STATUS EVm_SetTMUVolHystMS(const EV_Pgid& pin, ev_multi_float volHyst) 
    {   // Iterates through sites.
    // Pgid must be single pin.
    MSD_STATUS      sts = MSD_OK;
    int             site;
    ev_SiteInfo     sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator sIter(sites);               
    FXInstrumentShadow& shadow = fx_inst_shadow();
    
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        { 
        int chan = pin.GetTCResource (site);
        int chanIndex = MakeChannelIndex (chan);
        shadow.Tmu(chanIndex).SetVolHyst(volHyst[site]);
        }//siteloop
    return sts;
    }

MSD_STATUS EVm_SetTMUVolHyst(const EV_Pgid& pgid, float volHyst)
    {
    MSD_STATUS      sts = MSD_OK;
    EV_Pgid         pin;
    MsdPinIterator  pinLoop(pgid);
    ev_multi_float ms_volHyst = volHyst;
    
    for (EV_Pgid pin = pinLoop.Start(); !pinLoop.Done(); pin = pinLoop.Next())
        {
        sts = EVm_SetTMUVolHystMS (pin, ms_volHyst);
        if (sts != MSD_OK) return sts;			    
        }
    return MSD_OK;
    }
//------------------------------------------------------------------------------
// MSD_STATUS EVm_SetTMUVtrig(const EV_Pgid& pgid, double vtrig) 
//------------------------------------------------------------------------------
static MSD_STATUS EVm_SetTMUVtrigMS(const EV_Pgid& pin, ev_multi_float vtrig) 
    {   // Iterates through sites.
    // Pgid must be single pin.
    MSD_STATUS      sts = MSD_OK;
    int             site;
    ev_SiteInfo     sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator sIter(sites);               
    FXInstrumentShadow& shadow = fx_inst_shadow();
    
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        { 
        int chan = pin.GetTCResource (site);
        int chanIndex = MakeChannelIndex (chan);
        shadow.Tmu(chanIndex).SetVTrig(vtrig[site]);
        }//siteloop
    return sts;
    }

MSD_STATUS EVm_SetTMUVtrig(const EV_Pgid& pgid, float vtrig)
    {
    MSD_STATUS      sts = MSD_OK;
    EV_Pgid         pin;
    MsdPinIterator  pinLoop(pgid);
    ev_multi_float ms_vtrig = vtrig;
    
    for (EV_Pgid pin = pinLoop.Start(); !pinLoop.Done(); pin = pinLoop.Next())
        {
        sts = EVm_SetTMUVtrigMS (pin, ms_vtrig);
        if (sts != MSD_OK) return sts;			    
        }
    return MSD_OK;
    }

//------------------------------------------------------------------------------
// MSD_STATUS EVm_SetTMUVtrigHyst(const EV_Pgid& pgid, double vtrigHyst) 
//------------------------------------------------------------------------------
static MSD_STATUS EVm_SetTMUVtrigHystMS(const EV_Pgid& pin, ev_multi_float vtrigHyst) 
    {   // Iterates through sites.
    // Pgid must be single pin.
    MSD_STATUS      sts = MSD_OK;
    int             site;
    ev_SiteInfo     sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator sIter(sites);               
    FXInstrumentShadow& shadow = fx_inst_shadow();
    
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        { 
        int chan = pin.GetTCResource (site);
        int chanIndex = MakeChannelIndex (chan);
        shadow.Tmu(chanIndex).SetVTrigHyst(vtrigHyst[site]);
        }//siteloop
    return sts;
    }

MSD_STATUS EVm_SetTMUVtrigHyst(const EV_Pgid& pgid, float vtrigHyst)
    {
    MSD_STATUS      sts = MSD_OK;
    EV_Pgid         pin;
    MsdPinIterator  pinLoop(pgid);
    ev_multi_float ms_vtrigHyst = vtrigHyst;
    
    for (EV_Pgid pin = pinLoop.Start(); !pinLoop.Done(); pin = pinLoop.Next())
        {
        sts = EVm_SetTMUVtrigHystMS (pin, ms_vtrigHyst);
        if (sts != MSD_OK) return sts;			    
        }
    return MSD_OK;
    }

//------------------------------------------------------------------------------
// Status stuff for diags.
//------------------------------------------------------------------------------
MSD_STATUS EVm_ReadTMUComparatorState(const EV_Pgid& pgid, ev_multi_int32& state)
    {
    EV_Pgid         pin;
    int             chan;
    int             site, tmu_chan;
    ev_SiteInfo     sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator sIter(sites);               
    MsdPinIterator   pinLoop(pgid);
    
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        {  
        for (pin = pinLoop.Start(); !pinLoop.Done(); pin = pinLoop.Next())
            {
#if 0
            chan = pin.GetTCNum (site);
#else
            chan = pin.GetTCResource (site);
#endif
            if(EVm_GetTMUChan(chan,&tmu_chan) == MSD_OK)
                {
                int which_tmu = tmu_chan*128;  //format 128 regsiter
                state[site] = msd_read_int (TUCH0STAT, TCH(which_tmu)) & 0x00000070;
                }  
            }//pinloop
        }//siteloop
    return MSD_OK;  
    }

MSD_STATUS EVm_TMUTriggerStatus(const EV_Pgid& pgid, ev_multi_int32& state)
    {
    EV_Pgid         pin;
    int             chan;
    int             site, tmu_chan;
    ev_SiteInfo     sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator sIter(sites);               
    MsdPinIterator   pinLoop(pgid);
    
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        { 
        for (pin = pinLoop.Start(); !pinLoop.Done(); pin = pinLoop.Next())
            {
#if 0
            chan = pin.GetTCNum (site);
#else
            chan = pin.GetTCResource (site);
#endif
            if(EVm_GetTMUChan(chan,&tmu_chan) == MSD_OK)
                {
                int which_tmu = tmu_chan*128;  //format 128 regsiter
                state[site] = msd_read_int (TUCH0STAT, TCH(which_tmu)) & 0x00000001;
                }  
            }//pinloop
        }//siteloop
    return MSD_OK;  
    }
// End of direct Path stuff.

/**********************************************
 * These functions are used during debug
 **********************************************/
MSD_STATUS EVm_SetTMUDebugFlag(bool debug)
    {
    FXInstrumentShadow& shadow = fx_inst_shadow();
    shadow.System().SetTMUDebugFlag(debug);
    return MSD_OK;
    }

/**********************************************
 * end debug functions
 **********************************************/
/*********************************************/


/**********************************************
 * Burst read function
 **********************************************/
MSD_STATUS TMUDoBurstRead(UINT tmu_num, ULONG numPoints, ULONG* dataArray)
    {
    MSD_STATUS sts = MSD_OK;
    UINT slot;
    FXInstrumentShadow& shadow = fx_inst_shadow();
    StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);  //this pointer is needed to access TMBD functions
    //conver tmu number to slot
    slot = (tmu_num * 32 + 17);
    sts = (MSD_STATUS)tmbdfx->ReadTMUData(slot, 0, numPoints, dataArray);
    return sts;
    }


/*************************************************
 * return true if the FPGA rev of the TMU is > 100 
 *  used for syntax support
 *************************************************/
bool EVm_TMUHasLatestRev( )
    {                              
    bool installedTMU[4];
    //int32 rev[4];
    int errval;
    
    EVm_InstalledTMUs(installedTMU);
    bool isLatest = true;
    //if i default to true then simulation mode will work and when an old revision is detected the flag will be set to false.
    
    StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);  //this pointer is needed to access TMBD functions
    
    //rev[0]= tr_read_int(TPA_0, TUREV, TCH(0), &errval);
    //rev[1]= tr_read_int(TPA_0, TUREV, TCH(128), &errval);     
    //rev[2]= tr_read_int(TPA_0, TUREV, TCH(256), &errval);     
    //rev[3]= tr_read_int(TPA_0, TUREV, TCH(384), &errval); 
    
    for (int tmu_num = 0; tmu_num < NUM_FX1TMUS; tmu_num++)
        {    
        if(true == installedTMU[tmu_num])
            {
            int slot = tmu_num * 32 + 17; //17, 49, 81, 113
            StiTmbdfxBoard* board = tmbdfx->GetBoard(slot); 
            if (board->GetTmuFPGARev() > 0x5F)
                isLatest = true;
            else isLatest = false;
            }
        int slot = (((tmu_num / 128) * 32) + 17);
        if(!tmbdfx->FxTMUisTMBD3 (slot))
            isLatest = false;
        }
    
    return isLatest;
    }

/*************************************************
 * checks to see if its a digital or TMU direct Pin 
 *  
 *************************************************/
bool IsValidTmuPin(const EV_Pgid& test_pins, bool afePin)
    {
    int                      site;
    int                      chan;
    EV_Pgid                  test_Pin;
    ev_SiteInfo              sites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    MsdPinIterator            test_PinLoop(test_pins);
    ev_SiteIterator          sIter(sites);
    UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();
    
    int firstTmuPin = FXTMU_DUT1;
    int lastTmuPin = FXTMU_DUT12;
    bool return_val = true;
    
    FXInstrumentShadow& shadow = fx_inst_shadow();
    bool debug_flag  =   shadow.System().GetTMUDebugFlag();
    
    for (site = sIter.Start(); !sIter.Done(); site = sIter.Next()) 
        {   
        for (test_Pin = test_PinLoop.Start(); !test_PinLoop.Done(); test_Pin = test_PinLoop.Next())
            {
            chan =  test_Pin.GetTCResource (site);

            int leg_res_type = mgr->GetLegacyResourceType(chan);
            if ((leg_res_type == EVc_LogicPin) || (leg_res_type == EVc_HighSpeedPin)) //if digital pin
            //if(chan < 2048 )
                return_val = true;
            else if (chan >= firstTmuPin &&  chan <= lastTmuPin) 
                return_val = true;
            else
                return_val = false;                
            }//pin loop
        }//siteloop
    
    return return_val;
    }



//------------------------------------------------------------------------------------------------
//
// If the chan is set to have a direct pin (AFE) then we have to set the TMSTSEL register 128-250
//
//------------------------------------------------------------------------------------------------

MSD_STATUS SetupAnalogFrontEnd()
    {
    FXInstrumentShadow& shadow = fx_inst_shadow();
    bool debug_flag            = shadow.System().GetTMUDebugFlag();
    MSD_TMU_MEASURE meas       = shadow.System().GetTMUMeasureType();
    int sts             = 0;
    int start_pin_arr[NUM_FX1TMUS];
    int stop_pin_arr[NUM_FX1TMUS];
    int trig_pin_arr[NUM_FX1TMUS];
    bool master_pin_arr[NUM_FX1TMUS];
    //added initialization so valgrind will stop complaining
    for(int i = 0; i < NUM_FX1TMUS; i++)
	{	
        start_pin_arr[i] = -1;
        stop_pin_arr[i] = -1;
        trig_pin_arr[i] = -1;
        master_pin_arr[i] = FALSE;
	}
    shadow.System().GetTMUMasterPinArrayTrig(trig_pin_arr);
    shadow.System().GetTMUMasterPinArray(start_pin_arr);
    shadow.System().GetTMUMasterPinArrayStop(stop_pin_arr);
    shadow.System().GetTMUMasterArray(master_pin_arr);
    MSD_TMU_ARM arm_mode  = shadow.System().GetTMUArmMode();
    for(int i = 0; i < NUM_FX1TMUS; i++)
        {
        int start_chan = start_pin_arr[i];
        int stop_chan  = stop_pin_arr[i];
        int trig_chan  = trig_pin_arr[i];
        int firstTmuPin = FXTMU_DUT1;
        int lastTmuPin = FXTMU_DUT12;
        int whichTmu = (i * 128); 
        if(master_pin_arr[i])
            {
            if(( firstTmuPin <= start_chan ) && (lastTmuPin >=  start_chan)  ||  ( firstTmuPin <= stop_chan ) && (lastTmuPin >=  stop_chan)  )
                {
                
                
                switch( meas)  
                    {
                    
                    case MSD_TMU_RISETIME_MEASURE:
                    case MSD_TMU_FALLTIME_MEASURE:
                    case MSD_TMU_PULSEWIDTH_MEASURE:
                        if( vFXTMU1_A == start_chan || vFXTMU2_A == start_chan  || vFXTMU3_A == start_chan  || vFXTMU4_A == start_chan )
                            {  
                            msd_write_int(TMSTART, TCH(whichTmu), (WR_ENABLE9 | (0x5<<6) ));
                            sts |= EVm_SetTMUStartStopSelect (start_chan, MSD_TMU_ASTART_ASTOP);
                            }
                        
                        else if (vFXTMU1_B == start_chan || vFXTMU2_B == start_chan  || vFXTMU3_B == start_chan  || vFXTMU4_B == start_chan) 
                            {   
                            msd_write_int(TMSTOP, TCH(whichTmu), (WR_ENABLE9 | (0x5<<6) ));
                            sts |= EVm_SetTMUStartStopSelect (start_chan, MSD_TMU_BSTART_BSTOP);
                            } 
                        
                        else
                            if(debug_flag) printf("Invalid pin passed into setupAnalogFrontEnd");              
                        
                        
                        break;
                        
                    case MSD_TMU_DELAY_MEASURE:
                        
                        
                        //if start is A or stop is B then we want to write a 10 to this register
                        //if Start is B or Stop is A then we want to write a 01 to this register
                        //this fits for Direct to digital measurements 
                        if(vFXTMU1_A == start_chan || vFXTMU2_A == start_chan  || vFXTMU3_A == start_chan  || vFXTMU4_A == start_chan)
                            {
                            sts = EVm_SetTMUStartStopSelect (start_chan, MSD_TMU_ASTART_BSTOP);//need this in case stop is a digital pin
                            sts |= EVm_SetTMUStartStopSelect (start_chan, MSD_TMU_BSTART_ASTOP);   
                            msd_write_int(TMSTART, TCH(whichTmu), (WR_ENABLE9 | (0x5<<6) ));
                            }
                        else if (vFXTMU1_B == stop_chan || vFXTMU2_B == stop_chan  || vFXTMU3_B == stop_chan  || vFXTMU4_B == stop_chan)
                            {
                            sts = EVm_SetTMUStartStopSelect (stop_chan, MSD_TMU_ASTART_BSTOP); //need this in case start is a digital pin
                            sts |= EVm_SetTMUStartStopSelect (stop_chan, MSD_TMU_BSTART_ASTOP);   
                            msd_write_int(TMSTOP, TCH(whichTmu), (WR_ENABLE9 | (0x5<<6) ));
                            }
                        else if (vFXTMU1_B == start_chan || vFXTMU2_B == start_chan  || vFXTMU3_B == start_chan  || vFXTMU4_B == start_chan)
                            {
                            sts = EVm_SetTMUStartStopSelect (start_chan, MSD_TMU_BSTART_ASTOP); //need this in case stop is a digital pin
                            sts |= EVm_SetTMUStartStopSelect (start_chan, MSD_TMU_ASTART_BSTOP);	   
                            msd_write_int(TMSTART, TCH(whichTmu), (WR_ENABLE9 | (0x5<<6) ));
                            }
                        else if (vFXTMU1_A == stop_chan || vFXTMU2_A == stop_chan  || vFXTMU3_A == stop_chan  || vFXTMU3_A == stop_chan)
                            {
                            sts = EVm_SetTMUStartStopSelect (stop_chan, MSD_TMU_BSTART_ASTOP); //need this in case start is a digital pin
                            sts |= EVm_SetTMUStartStopSelect (stop_chan, MSD_TMU_ASTART_BSTOP);	   
                            msd_write_int(TMSTOP, TCH(whichTmu), (WR_ENABLE9 | (0x5<<6) ));
                            }
                        else
                            if(debug_flag) printf("Invalid delay pin passed into setupAnalogFrontEnd");
                        
                        break;
                        
                    default:
                        if( vFXTMU1_A == start_chan || vFXTMU2_A == start_chan  || vFXTMU3_A == start_chan  || vFXTMU4_A == start_chan )
                            {  
                            msd_write_int(TMSTART, TCH(whichTmu), (WR_ENABLE9 | (0x5<<6) ));
                            
                            if(vFXTMU1_B == trig_chan || vFXTMU2_B == trig_chan  || vFXTMU3_B == trig_chan  || vFXTMU4_B == trig_chan)
                                sts |= EVm_SetTMUStartStopSelect (start_chan, MSD_TMU_BSTART_ASTOP);
                            else
                                sts |= EVm_SetTMUStartStopSelect (start_chan, MSD_TMU_ASTART_ASTOP);
                            }
                        
                        else if (vFXTMU1_B == start_chan || vFXTMU2_B == start_chan  || vFXTMU3_B == start_chan  || vFXTMU4_B == start_chan) 
                            {   
                            msd_write_int(TMSTOP, TCH(whichTmu), (WR_ENABLE9 | (0x5<<6) ));
                            if(vFXTMU1_A == trig_chan || vFXTMU2_A == trig_chan  || vFXTMU3_A == trig_chan  || vFXTMU4_A == trig_chan)
                                sts |= EVm_SetTMUStartStopSelect (start_chan, MSD_TMU_ASTART_BSTOP);
                            else
                                sts |= EVm_SetTMUStartStopSelect (start_chan, MSD_TMU_BSTART_BSTOP);
                            } 
                        
                        else
                            if(debug_flag) printf("Invalid pin passed into setupAnalogFrontEnd");
                        break;
                    }//switch
                }//if  direct pin         
            if(( firstTmuPin <= trig_chan ) && (lastTmuPin >=  trig_chan)  )
                {
                
                if (vFXTMU1_TRIG == trig_chan || vFXTMU2_TRIG == trig_chan  || vFXTMU3_TRIG == trig_chan  || vFXTMU4_TRIG == trig_chan) 
                    {
                    msd_write_int(TMINSTRIG1, TCH(whichTmu), (WR_ENABLE9 | (0x5<<6) ));                         
                    // I don't understand how this worked.  Changed trig to
                    // write to whichTmu like all the other direct channels.
                    // msd_write_int(TMINSTRIG1, TCH(trig_chan), (WR_ENABLE9 | (0x5<<6) ));                         
                    }
                }//trigger is direct
            }//master has pins
        }//for loop 
    return (MSD_STATUS)sts;
    }

//------------------------------------------------------------------------------------------------
//
// calls EVm_ApplyTMUSignalLevels if there is a direct pin
//
//------------------------------------------------------------------------------------------------

MSD_STATUS ApplyTMULevels()
    {
    FXInstrumentShadow& shadow = fx_inst_shadow();
    bool debug_flag            = shadow.System().GetTMUDebugFlag();
    MSD_TMU_MEASURE meas       = shadow.System().GetTMUMeasureType();
    int sts             = 0;
    int start_pin_arr[NUM_FX1TMUS];
    int stop_pin_arr[NUM_FX1TMUS];
    int trig_pin_arr[NUM_FX1TMUS];
    for(int i = 0; i < NUM_FX1TMUS; i++)
        {
	start_pin_arr[i] = -1;
	stop_pin_arr[i] = -1;
	trig_pin_arr[i] = -1;
        }
    shadow.System().GetTMUMasterPinArray(start_pin_arr);
    shadow.System().GetTMUMasterPinArrayStop(stop_pin_arr);
    shadow.System().GetTMUMasterPinArrayTrig(trig_pin_arr);
    MSD_TMU_ARM arm_mode = shadow.System().GetTMUArmMode();
    
    for(int i = 0; i < NUM_FX1TMUS; i++)
	{
        int start_chan = start_pin_arr[i];
        int stop_chan  = stop_pin_arr[i];
        int trig_chan  = trig_pin_arr[i];
        int firstTmuPin = FXTMU_DUT1;
        int lastTmuPin = FXTMU_DUT12;
        if(( firstTmuPin <= start_chan ) && (lastTmuPin >=  start_chan) )
            {
            sts |= EVm_ApplyTMUSignalLevels(start_chan);  //needs a pgid passed in
            }//if  start direct pin
        if (( firstTmuPin <= stop_chan ) && (lastTmuPin >=  stop_chan))  
            {
            sts |= EVm_ApplyTMUSignalLevels(stop_chan);
            
            }//if  stop direct pin
        if ((( firstTmuPin <= trig_chan ) && (lastTmuPin >=  trig_chan))) 
            {
            
            sts |= EVm_ApplyTMUTriggerLevels(trig_chan);
            if(  EVm_IsTMUSignal( trig_chan))
                {
                sts |= EVm_ApplyTMUSignalLevels(trig_chan);
                if(vFXTMU1_A == trig_chan || vFXTMU2_A == trig_chan  || vFXTMU3_A == trig_chan  || vFXTMU4_A == trig_chan)
                    {  
                    shadow.System().SetTMUArmMode(MSD_TMU_ARM_ON_START);
                    //printf("EVm_ApplyTMUSignalLevels:: SetTMUArmMode(MSD_TMU_ARM_ON_START)   %d  \n", start_chan); 
                    } 
                if(vFXTMU1_B == trig_chan || vFXTMU2_B == trig_chan  || vFXTMU3_B == trig_chan  || vFXTMU4_B == trig_chan )
                    {
                    shadow.System().SetTMUArmMode(MSD_TMU_ARM_ON_STOP);
                    //printf("EVm_ApplyTMUSignalLevels:: SetTMUArmMode(MSD_TMU_ARM_ON_STOP)   %d  \n", start_chan); 
                    }            
                }
            }//if  trig direct pin
        }//for loop 
    return (MSD_STATUS)sts;
    }

MSD_STATUS GetTMUisDigitalArray(bool *masterArray, const EV_Pgid& test_pgid,const EV_Pgid& ref_pgid, bool *isDigitalPin)
    {
    
    MSD_STATUS 	sts = MSD_OK;
    int         site;
    int 		test_pin_array[4], ref_pin_array[4];		
    
    int         firstTmuPin = FXTMU_DUT1;
    int         lastTmuPin = FXTMU_DUT12;
    bool        return_val = true;
    
    FXInstrumentShadow& shadow = fx_inst_shadow();
    bool debug_flag            = shadow.System().GetTMUDebugFlag();
    int ary_idx                = 0;
    int dig_ary_idx            = 0;
    
    int start_pin_arr[NUM_FX1TMUS];
    int stop_pin_arr[NUM_FX1TMUS];
    int trig_pin_arr[NUM_FX1TMUS];
    if(MSD_TMU_DELAY_MEASURE == shadow.System().GetTMUMeasureType())
	{
        shadow.System().GetTMUMasterPinArray(stop_pin_arr);
        shadow.System().GetTMUMasterPinArrayStop(start_pin_arr);
	}
    else
	{
        shadow.System().GetTMUMasterPinArray(start_pin_arr);
        shadow.System().GetTMUMasterPinArrayStop(stop_pin_arr);	
	}
    shadow.System().GetTMUMasterPinArrayTrig(trig_pin_arr);
    
    for(int i = 0; i < NUM_FX1TMUS; i++)
	{
        int start_chan = start_pin_arr[i];
        int stop_chan  = stop_pin_arr[i];
        int trig_chan  = trig_pin_arr[i];
        int firstTmuPin = FXTMU_DUT1;
        int lastTmuPin  = FXTMU_DUT12;
	//printf(" start_chan = %d ,stop_chan = %d, trig_chan = %d   \n", start_chan, stop_chan,  trig_chan );
        if(masterArray[ary_idx])
            {
            test_pin_array[ary_idx] = start_chan;
            if(debug_flag)printf("start_chan = %d ", start_chan);
            if(( firstTmuPin <= start_chan ) && (lastTmuPin >=  start_chan) )
                {
                isDigitalPin[dig_ary_idx] = false;
                if(debug_flag)
                    printf("start pin is not a digital pin");
                }
            
            else
                {			
                isDigitalPin[dig_ary_idx] = true;
                if(debug_flag)
                    printf("start pin IS a digital pin ");
                }
            
            if(MSD_TMU_DELAY_MEASURE == shadow.System().GetTMUMeasureType())
    		{
                if(debug_flag)
                    printf("stop_chan = %d ", stop_chan);
                ref_pin_array[ary_idx] = stop_chan;
                if(( firstTmuPin <= stop_chan ) && (lastTmuPin >=  stop_chan) )
                    {
                    isDigitalPin[dig_ary_idx + 1 ] = false;
                    if(debug_flag)
                        printf("stop pin is not a digital pin \n");
                    }
                else
                    {
                    isDigitalPin[dig_ary_idx + 1] = true;
                    if(debug_flag)
                        printf("stop pin IS a digital pin \n");
                    }
        	}
            else { //its a one pin measurement which means both pins are the same
            isDigitalPin[dig_ary_idx + 1 ] = isDigitalPin[dig_ary_idx];
            //printf(" else \n");
            }
            }//if master has pins
        //printf(" isDigitalPin[%d ] =  %d,  isDigitalPin[%d ] = %d \n", dig_ary_idx,isDigitalPin[dig_ary_idx + 1 ] , dig_ary_idx + 1, isDigitalPin[dig_ary_idx + 1 ]);
        ary_idx++;
        dig_ary_idx = dig_ary_idx + 2;
        
        
	}//for loop
    
    return sts;
    
    }

MSD_STATUS EVm_GetTMUMeasResults(int chan, int *refchan,  double *result, double *min, double *max, double *stddev, double *avg)
    {
    FXInstrumentShadow& shadow = fx_inst_shadow();
    int start_pin_arr[NUM_FX1TMUS];
    int stop_pin_arr[NUM_FX1TMUS];
    int trig_pin_arr[NUM_FX1TMUS];    
    shadow.System().GetTMUMasterPinArray(start_pin_arr);
    shadow.System().GetTMUMasterPinArrayStop(stop_pin_arr);
    shadow.System().GetTMUMasterPinArrayTrig(trig_pin_arr); 
    
    int tmu_idx;
    for(tmu_idx = 0; tmu_idx < NUM_FX1TMUS; tmu_idx++)
        {
        if(start_pin_arr[tmu_idx] == chan)
            {
            *refchan = stop_pin_arr[tmu_idx];                       
            }
        if(stop_pin_arr[tmu_idx] == chan) 
            {
            *refchan = start_pin_arr[tmu_idx];            
            }
        }            
    
    *min = TR_NO_FLOAT;
    *max = TR_NO_FLOAT;
    *stddev  = TR_NO_FLOAT;
    *avg  = TR_NO_FLOAT;   
    *result = TR_NO_FLOAT;
    
    if(EVm_IsTMUSignal(chan)) //chan is a direct channel look in FxTmuShadow
        {
        FXInstrumentShadow& shadow = fx_inst_shadow();  
        int chanIndex = MakeChannelIndex (chan);      
        *result =  shadow.Tmu(chanIndex).GetMeasurementResult();
        shadow.Tmu(chanIndex).GetMeasurementResultData(min, max, stddev, avg); 
        
        
        }
    else  //chan is a digital channel look in FXChannelShadow
        {
        FXInstrumentShadow& shadow = fx_inst_shadow();
        *result =  shadow.Channel(chan). GetTMUMeasurement(); 
        shadow.Channel(chan).GetMeasurementResultData(min, max,  stddev, avg);      
        }
    return MSD_OK;    
    }


MSD_STATUS  EVm_StoreTMUMeasResults(int chan, int refchan, float *measResult, int samples)
    {
    
    float min = measResult[0], max = measResult[0],  stddev = 0., avg= 0., sum = 0.;
    if(samples > 1)
        {
        int sample_loop;
        for(sample_loop = 0; sample_loop < samples; sample_loop++)
            {
            sum = sum + measResult[sample_loop];
            if(measResult[sample_loop] > max);
            max = measResult[sample_loop];
            if(measResult[sample_loop] < min);
            min = measResult[sample_loop];                
            }
        avg =   sum/samples;
        
        for(sample_loop = 0; sample_loop < samples; sample_loop++)
            {
            stddev += std::pow((measResult[sample_loop] - avg), 2);
            stddev /= samples;
            stddev  = sqrt(stddev);
            
            }      
        }   
    else
        {
        min    =  measResult[0];       
        max    =  measResult[0];       
        stddev =  measResult[0];
        avg    =  measResult[0];       
        
        }
    
    if(EVm_IsTMUSignal(chan)) //chan is a direct channel look in FxTmuShadow
        {
        FXInstrumentShadow& shadow = fx_inst_shadow();  
        int chanIndex = MakeChannelIndex (chan);      
        shadow.Tmu(chanIndex).SetMeasurementResult((double)measResult[samples - 1 ] ); 
        shadow.Tmu(chanIndex).SetMeasurementResultData(min, max,  stddev, avg);    
        
        
        }
    else  //chan is a digital channel look in FXChannelShadow
        {
        FXInstrumentShadow& shadow = fx_inst_shadow();
        shadow.Channel(chan).SetTMUMeasurement((double)measResult[samples - 1 ]);
        shadow.Channel(chan).SetMeasurementResultData(min, max,  stddev, avg); 
        
        
        
        } 
    return MSD_OK;      
    }

MSD_STATUS EVm_SetTMUClkDiv(int divider)
    {
    
    int TMU_Boards[] = { CAGE0, CAGE1, CAGE2, CAGE3 };
    char partnum[4][64] ;
    int tmu_num = 0;
    StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);
    FXInstrumentShadow& shadow = fx_inst_shadow();
    
    for (int board_idx = 0; board_idx < sizeof(TMU_Boards) / sizeof(int); board_idx++)
        {
        StiTmbdfxBoard* board = tmbdfx->GetBoard(TMU_Boards[board_idx]);
        const StiFlashHeader& eeprom = board->GetTmuEEProm();	   
        tmu_num = board_idx * 128;
        if(tmbdfx->IsTmuPresent(TMU_Boards[board_idx])) 
            {
            //valid divider values are 1 (this is the default from msd_tmu.c),  2, 4, 8, 16
            switch( divider)
                {
                case 1:
                    msd_write_int (CDIVCNTL, TCH(tmu_num), (WR_ENABLE4 | (0x0) ));
                    shadow.System().SetTMUPrescaler(divider);
                    break;
                case 2:
                    msd_write_int (CDIVCNTL, TCH(tmu_num), (WR_ENABLE4 | (0xC) )); 
                    shadow.System().SetTMUPrescaler(divider);                 
                    break;
                case 4:
                    msd_write_int (CDIVCNTL, TCH(tmu_num), (WR_ENABLE4 | (0xD) )); 
                    shadow.System().SetTMUPrescaler(divider);           
                    break;
                case 8:
                    msd_write_int (CDIVCNTL, TCH(tmu_num), (WR_ENABLE4 | (0xE) )); 
                    shadow.System().SetTMUPrescaler(divider);                 
                    break;   
                case 16:
                    msd_write_int (CDIVCNTL, TCH(tmu_num), (WR_ENABLE4 | (0xF) )); 
                    shadow.System().SetTMUPrescaler(divider);                 
                    break;               
                default:
                    shadow.System().SetTMUPrescaler(1);
                    TraceError ("Invalid precaler value entered.(EVm_TMU).");   
                    break;
                }//switch
            }//if
        }//for 
    return MSD_OK;      
    } //function 


void Check_DCM()
    {
    bool installedTMUs[4];
    EVm_InstalledTMUs(installedTMUs);  //which TMUs are installed
    
    int32 tdc_reg0, tdc_reg1, tdc_reg2,tdc_reg3;
    int errval;
    FXInstrumentShadow& shadow = fx_inst_shadow();
    bool debug_flag  =   shadow.System().GetTMUDebugFlag();
    if(debug_flag) printf("Checking the DCM Health \n");
    StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);
    
    if(installedTMUs[0]) tdc_reg0 = tr_read_int(TPA_0, TUTDC0AD0, TCH(0), &errval);
    else  tdc_reg0 = 0;
    if(debug_flag) printf("Cage 0 tdc reg output %X\n",tdc_reg0 );
    
    if(installedTMUs[1]) tdc_reg1 = tr_read_int(TPA_0, TUTDC0AD0, TCH(128), &errval);
    else tdc_reg1 = 0;
    if(debug_flag) printf("Cage 1 tdc reg output %X\n",tdc_reg1 );    
    
    if(installedTMUs[2]) tdc_reg2 = tr_read_int(TPA_0, TUTDC0AD0, TCH(256), &errval);
    else tdc_reg2 = 0;    
    if(debug_flag) printf("Cage 2 tdc reg output %X\n",tdc_reg2 );    
    
    if(installedTMUs[3]) tdc_reg3 = tr_read_int(TPA_0, TUTDC0AD0, TCH(384), &errval);
    else tdc_reg3 = 0;    
    if(debug_flag) printf("Cage 3 tdc reg output %X\n",tdc_reg3 );
    
    //check to see if the dcm lock is gone  if it is reset rider card       
    //optimize the code:
    if(tdc_reg0  == 0xBABED1ED ||tdc_reg1 == 0xBABED1ED ||tdc_reg2  == 0xBABED1ED ||tdc_reg3  == 0xBABED1ED )            
        {    
        if(tdc_reg0  == 0xBABED1ED)               
            {
            if(debug_flag) printf(" 0xBABED1ED on TMU in crate 0 \n");
            tmbdfx->WriteRegister (CAGE0, BOARD_CONTROL_REGISTER,    0x80);       //reset rider card
            } 
        if(tdc_reg1  == 0xBABED1ED)           
            {
            if(debug_flag) printf(" 0xBABED1ED on TMU in crate 1 \n"); 
            tmbdfx->WriteRegister (CAGE1, BOARD_CONTROL_REGISTER,    0x80);       //reset rider card 
            }    
        if(tdc_reg2  == 0xBABED1ED)                    
            {
            if(debug_flag) printf(" 0xBABED1ED on TMU in crate 2 \n");
            tmbdfx->WriteRegister (CAGE2, BOARD_CONTROL_REGISTER,    0x80);       //reset rider card 
            } 
        if(tdc_reg3  == 0xBABED1ED)               
            {
            if(debug_flag) printf(" 0xBABED1ED on TMU in crate 3 \n");
            tmbdfx->WriteRegister (CAGE3, BOARD_CONTROL_REGISTER,    0x80);       //reset rider card 
            }         
        EVm_TMUHWWait(2000000);  //2s wait after board resets
        
        if(tdc_reg0  == 0xBABED1ED) tmbdfx->WriteRegister (CAGE0, VIRTUAL_SLOT_REGISTER,     0x8000);     //set virtual address on TMBD 
        if(tdc_reg1  == 0xBABED1ED) tmbdfx->WriteRegister (CAGE1, BOARD_CONTROL_REGISTER,    0x4000);     //enable TMU bus
        if(tdc_reg2  == 0xBABED1ED) tmbdfx->WriteRegister (CAGE2, BOARD_CONTROL_REGISTER,    0x4000);     //enable TMU bus           
        if(tdc_reg3  == 0xBABED1ED) tmbdfx->WriteRegister (CAGE3, BOARD_CONTROL_REGISTER,    0x4000);     //enable TMU bus 
        EVm_TMUHWWait(1000000);  //1s               
        
        if(tdc_reg0  == 0xBABED1ED) tmbdfx->WriteRegister (CAGE0, BOARD_CONTROL_REGISTER,    0xE002);     //enable FAC, REFCLK and TMU bus 
        if(tdc_reg1  == 0xBABED1ED) tmbdfx->WriteRegister (CAGE1, VIRTUAL_SLOT_REGISTER,     0x8000);     //set virtual address on TMBD to 0
        if(tdc_reg2  == 0xBABED1ED) tmbdfx->WriteRegister (CAGE2, VIRTUAL_SLOT_REGISTER,     0x8000);     //set virtual address on TMBD to 0           
        if(tdc_reg3  == 0xBABED1ED) tmbdfx->WriteRegister (CAGE3, VIRTUAL_SLOT_REGISTER,     0x8000);     //set virtual address on TMBD to 0                    
        EVm_TMUHWWait(1000000);  //1s                            
        
        //crates 1 2 and 3 need this extra step of setting the virtual address 
        if(tdc_reg1  == 0xBABED1ED) tmbdfx->WriteRegister (CAGE1, TMU_VIRTUAL_SLOT_REGISTER, 0x8000);     //set virtual address  on TMU to 0
        if(tdc_reg2  == 0xBABED1ED) tmbdfx->WriteRegister (CAGE2, TMU_VIRTUAL_SLOT_REGISTER, 0x8000);     //set virtual address  on TMU to 0           
        if(tdc_reg3  == 0xBABED1ED) tmbdfx->WriteRegister (CAGE3, TMU_VIRTUAL_SLOT_REGISTER, 0x8000);     //set virtual address  on TMU to 0                   
        EVm_TMUHWWait(5000);  //5ms     
        
        
        if(tdc_reg1  == 0xBABED1ED)  tmbdfx->WriteRegister (CAGE1, VIRTUAL_SLOT_REGISTER,     0x8008);     //set virtual address on TMBD to 8
        if(tdc_reg2  == 0xBABED1ED)  tmbdfx->WriteRegister (CAGE2, VIRTUAL_SLOT_REGISTER,     0x8010);     //set virtual address on TMBD to 10           
        if(tdc_reg3  == 0xBABED1ED)  tmbdfx->WriteRegister (CAGE3, VIRTUAL_SLOT_REGISTER,     0x8018);     //set virtual address on TMBD to 18                   
        EVm_TMUHWWait(5000);  //5ms 
        
        if(tdc_reg1  == 0xBABED1ED)  tmbdfx->WriteRegister (CAGE1, TMU_VIRTUAL_SLOT_REGISTER, 0x8008);     //set virtual address  on TMU to 8
        if(tdc_reg2  == 0xBABED1ED)  tmbdfx->WriteRegister (CAGE2, TMU_VIRTUAL_SLOT_REGISTER, 0x8010);     //set virtual address  on TMU to 10           
        if(tdc_reg3  == 0xBABED1ED)  tmbdfx->WriteRegister (CAGE3, TMU_VIRTUAL_SLOT_REGISTER, 0x8018);     //set virtual address  on TMU to 1                   
        EVm_TMUHWWait(5000);  //5ms   
        }//if babed1ed on any tmu
    return;        
    }




////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
//
// Get sample measure results
//
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

MSD_STATUS EVm_GetTMUSampleMeasurements(double* measurements_ptr[4], int sites[4], EV_Pgid pgids[4], int pin_indexes[4], double invalid_meas_value, int num_loops, int num_samples)
    {   
    MSD_STATUS sts = MSD_OK;
    FXInstrumentShadow& shadow = fx_inst_shadow();
    
    int chanIndex; //= MakeChannelIndex (test_tchan);
    
    /********************************************************
    variables used when reading back the data from hardware 
    and calculating the result

    ********************************************************/
    int32 st0, td0, td1, st1,td0mask, td1mask, st0mask, st1mask, retrigoffset1mask, retrigoffset0, retrigoffset1, retrigoffset2, retrigoffset3;
    retrigoffset0 = 0;
    retrigoffset1 = 0;
    retrigoffset2 = 0;
    retrigoffset3 = 0;
    UINT slot;
    int32 offset0, offset1, startTimer0;
    double interval_data0,  interval_data1, result0, result1, edges, dutyprevedge, dutycurrentedge, dutyfirstedge, digitizeprevedge;
    edges = TR_NO_FLOAT;
    double firstedge, lastedge;
    double frequency = TR_NO_FLOAT;
    double period = TR_NO_FLOAT;
    int i, j , currentTMU, even_idx, odd_idx, maxeventscaptured, ptr;
    int    refclkdiv_val, events, periods, refclkdiv, acam_idx;
    double Tref, bin;
    i        = 0;
    j        = 0;
    currentTMU = 0;
    acam_idx   = 0;
    int32 hsdiv, startoffset1mask,startTimer1mask;
    double *measurementsToStore = NULL;
    

    /********************************************************
    Check to see if we lost PLL lock.

    ********************************************************/
    int errval;
    int32 pll_lock1 = tr_read_int(TPA_0, TUCH0STAT, TCH(0), &errval); 
    pll_lock1 =  pll_lock1 & 0x4000000;
    if(1 ==pll_lock1) { TraceError ("PLL Lock was lost on TMU in crate 0 (EVm_GetTMUMeasurements).");  return MSD_ERROR;}
    int32 pll_lock2 = tr_read_int(TPA_0, TUCH0STAT, TCH(128), &errval); 
    pll_lock2 =  pll_lock1 & 0x4000000;
    if(1 ==pll_lock2) { TraceError ("PLL Lock was lost on TMU in crate 1 (EVm_GetTMUMeasurements).");  return MSD_ERROR;}
    int32 pll_lock3 = tr_read_int(TPA_0, TUCH0STAT, TCH(256), &errval); 
    pll_lock3 =  pll_lock1 & 0x4000000; 
    if(1 ==pll_lock3) { TraceError ("PLL Lock was lost on TMU in crate 2 (EVm_GetTMUMeasurements).");  return MSD_ERROR;}
    int32 pll_lock4 = tr_read_int(TPA_0, TUCH0STAT, TCH(384), &errval); 
    pll_lock4 =  pll_lock1 & 0x4000000; 
    if(1 ==pll_lock4) { TraceError ("PLL Lock was lost on TMU in crate 3 (EVm_GetTMUMeasurements).");  return MSD_ERROR;}

    bool            mux_mode    = shadow.System().GetTMUMuxMode();
    MSD_TMU_INPUT   stcmp       = shadow.System().GetTMUStartCmp();
    MSD_TMU_INPUT   spcmp       = shadow.System().GetTMUStopCmp();
    MSD_TMU_EDGE    stedge      = shadow.System().GetTMUStartEdge();
    MSD_TMU_EDGE    spedge      = shadow.System().GetTMUStopEdge();
    MSD_TMU_MEASURE meas_type   = shadow.System().GetTMUMeasureType();
    int             event_delay = shadow.System().GetTMUEventDelay();
    bool            debug_flag  = shadow.System().GetTMUDebugFlag();
    int             samples     = shadow.System().GetTMUSamples();  //auto retrigger
    bool            isEmulating = FALSE;
    UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();

    isEmulating = StiIDriver::IsEmulating(); //check to see if we are in a simulator
    
    int periodscnt = shadow.System().GetTMUFrequencyPeriods();
    int dutyevents = 2 * periodscnt + 1;
    int eventscnt  = shadow.System().GetTMUTEDEvents();
    int  tuch0evcnt;
    
    double dutyCycleSum = TR_NO_FLOAT;
    double dutyCycle    = TR_NO_FLOAT;
    double data         = TR_NO_FLOAT;
    double time_meas    = TR_NO_FLOAT;
    
    /********************************************************
    Get PGID from shadow for pin loops

    ********************************************************/
    EV_Pgid startpgid(shadow.System().GetTMUTestPins());
    EV_Pgid startPin;
    int stchan = 0;
    EV_Pgid stoppgid(shadow.System().GetTMUReferencePins());
    int spchan = 0;
    
    
    /********************************************************
     //Constants for calculating measurement this is set in the TCD_setup

    ********************************************************/
    
    Tref             = TDC_TREF;  //set by 40Mhz clk
    refclkdiv        =  shadow.System().GetTMURefClkDiv();
    refclkdiv_val    =  (1<<refclkdiv); //TDC_REF_CLK_DIV; // 2^(int(refclkdiv));
    hsdiv            = shadow.System().GetTMUResolution(); //TDC_RESOLUTION; // 87 ps;    //hsdiv is set in TDC Addr 7 bits 7:0
    startoffset1mask = TDC_START_OFFSET; //(startoffset1 & 0x3FFFF); //start offset
    startTimer1mask  = shadow.System().GetTMUInternalStart(); //(startTimer1 & 0xFF); //get start timer #define 
    
    events           = shadow.System().GetTMUTEDEvents();
    periods          = shadow.System().GetTMUFrequencyPeriods();
    
    bin = (Tref * (refclkdiv_val)/(216*hsdiv));  //removed /3 for i mode bin  //TDC_START_TIMER 0XC7  //5u = 0xc7(199)  1.25u = 0x31(49)  0x 27  (39)
    
    if(debug_flag)printf("refclkdiver = %d, ",  refclkdiv_val);
    if(debug_flag)printf("restart_interval = %fus,  ",  (startTimer1mask+1)*25e-9*1e6);
    if(debug_flag)printf("bin = %fps\n",  bin*1e12);
    
    
    /**************************************

    The following lines of code are for burst 
    reads

    ***************************************/
    StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);  //this pointer is needed for burst reads
    MSD_TMU_MEASURE measType = shadow.System().GetTMUMeasureType();
    
    //pad the data array size based on measurement type.
    //SS is n*3*2 and ted is n*2*2  then round up +8
    int eventsToBurst = 1;
    if( MSD_TMU_DIGITIZED_MEASURE == measType) 
        eventsToBurst = events * 2 * 2;
    else if(MSD_TMU_DUTYCYCLE_MEASURE == measType )
        eventsToBurst = dutyevents * 2 * 2;
    else if(MSD_TMU_FREQUENCY_MEASURE == measType || MSD_TMU_PERIOD_MEASURE == measType)
        eventsToBurst = 2 * 2 * 2;  //the first 2 is the two pieces of data read back from hardware (first and last edge)
    else //single shot measurement
        eventsToBurst = 3 * 2 * samples;
    
    int32 burstPad = eventsToBurst ;  
    ULONG* dataArray = new ULONG[burstPad];  
    bool burstread = false;
    
    
    /**************************************

    MultiTMU arrays used to figure out which 
    TMU made the measurement

    ***************************************/
    bool master_arr[NUM_FX1TMUS];
    int master_start_pin_arr[NUM_FX1TMUS];
    int master_stop_pin_arr[NUM_FX1TMUS];
    shadow.System().GetTMUMasterArray(master_arr);
    shadow.System().GetTMUMasterPinArray(master_start_pin_arr);
    shadow.System().GetTMUMasterPinArrayStop(master_stop_pin_arr);
    
    //check to see if its a digital pin so we can apply the correct cal
    bool isDigitalPin[8];
    for(int tmuInput = 0; tmuInput < 8; tmuInput++)
        isDigitalPin[tmuInput] = true;
    sts = GetTMUisDigitalArray(master_arr, startpgid, stoppgid, isDigitalPin);
    
    
    LWORD active_sites;
    LWORD test_site;
    LWORD sitemask;
    EV_Pgid Pin;  //this pin is being passed into the read measurements function it can be either start or stop
    int pin_index = 0;
    int test_tchan;
    int leg_res_type;
    EV_Pgid test_pin;
    
    //////////////////////////////////////////////////
    // Start of loop
    //////////////////////////////////////////////////
    
    
    for (int loop_cntr = 0; loop_cntr < num_loops; loop_cntr++)
        {
        int site = sites[loop_cntr];
        EV_Pgid pgid = pgids[loop_cntr];
        Pin = pgid;

        //Set up the results array for this loop
        double *measurements = measurements_ptr[loop_cntr];
    
        int eventscaptured[NUM_FX1TMUS];
        sts = EVm_GetTMUEventsCaptured(pgid, eventscaptured);
        
        MsdPinIterator PinLoop( pgid );
        
        //calibration default
        double DutStartLength = 0.0, DutStopLength = 0.0, startCal = 0.0,stopCal = 0.0;
        int master_tmu[16];   //used for calibration figures out which TMU performed the measurement
        
        switch(shadow.System().GetTMUInputType() )
            {     
            case MSD_TMU_PIN_INPUT:  
                
                sitemask = 1 << (site -1);
                test_tchan = Pin.GetTCResource(site);

                leg_res_type = mgr->GetLegacyResourceType(test_tchan);
                if ((leg_res_type == EVc_LogicPin) || (leg_res_type == EVc_HighSpeedPin))
                {
                	test_tchan =  Pin.GetTCNum(site);
                }

                if ( EVm_IsTMUChan(test_tchan) ) 
                    chanIndex = MakeChannelIndex (test_tchan);
                else 
                    chanIndex = test_tchan;
                
                for(currentTMU = 0; currentTMU < NUM_FX1TMUS; currentTMU++)
                    {
                    slot = (currentTMU * 32 + 17);
                    int startPinIdx = currentTMU*2;  //used when applying cal numbers we need to check if its a digital or AFE pin
                    int stopPinIdx  = currentTMU*2+1;
                    if(test_tchan == master_start_pin_arr[currentTMU] || test_tchan == master_stop_pin_arr[currentTMU] )        
                        {   //this allows the use to pass in either the reference or test pin to be read
                        int tmu_chan = currentTMU*128;  //pass slot number of TMU to tr_read_int
                        maxeventscaptured = msd_read_int(TUCH0EVCNT, TCH(tmu_chan));
                        
                        //check to see if this tmu timed out 
                        if((msd_read_int( TUCH0STAT, TCH(tmu_chan)) & 0x80000000) == 0x80000000) 
                            {
                            if(debug_flag)printf("Timeout occurred on TMU %d (EVm_TMUWait).\n", currentTMU);
                            for (int cnt = 0; cnt < num_samples; cnt++)
                                *measurements++ = invalid_meas_value;
                            }
                        else
                            {
                            //calibration
                            if(shadow.System().GetTMUStartEdge() == MSD_TMU_RISING_EDGE)
                                {
                                even_idx = FirstRising_Rising;
                                odd_idx = FirstRising_Falling;
                                }  //(shadow.System().GetTMUStartEdge() == MSD_TMU_RISING_EDGE
                            else
                                {
                                even_idx = FirstFalling_Falling;
                                odd_idx = FirstFalling_Rising;
                                }  //else 
                            
                            
                            //////////////////////////////////////////
                            //
                            // Read retrigger offset from all TDCs if Muxed mode
                            // 
                            //////////////////////////////////////////
                            bool muxMode =    shadow.System().GetTMUMuxMode();
                            if(muxMode) 
                                {
                                retrigoffset0 = tr_read_int(TPA_0,TUTDC0AD10, ~tmu_chan, &errval); //get offset for TDC0
                                retrigoffset1 = tr_read_int(TPA_0,TUTDC1AD10, ~tmu_chan, &errval); //get offsetf or TDC1                                                                                                                          
                                retrigoffset2 = tr_read_int(TPA_0,TUTDC2AD10, ~tmu_chan, &errval); //get offset for TDC2;                                                                                                                         
                                retrigoffset3 = tr_read_int(TPA_0,TUTDC3AD10, ~tmu_chan, &errval); //get offset  for TDC3
                                }
                            else
                                {
                                retrigoffset1 = tr_read_int(TPA_0,TUTDC1AD10, ~tmu_chan, &errval); //if not mux mode then read from TDC1
                                retrigoffset1 = tr_read_int(TPA_0,TUTDC1AD10, ~tmu_chan, &errval); //if not mux mode then read from TDC1
                                
                                retrigoffset0 = 0x0;                                                                                                                          
                                retrigoffset2 = 0x0;                                                                                                                         
                                retrigoffset3 = 0x0;
                                }                            
                            
                            
                            //add loop here for the number or Samples or auto-retriggers we performed.
                            switch(measType)
                                {
                                case MSD_TMU_DIGITIZED_MEASURE:
                                    
                                    if(!measurementsToStore)  measurementsToStore = new double[eventscnt];
                                    //default the values to TR_NO_FLOAT
                                    for(int eve = 0; eve < eventscnt ; eve++)
                                        {
                                        measurements[eve] = TR_NO_FLOAT;
                                        } //int eve = 0; eve < eve
                                    
                                    if (eventscnt != maxeventscaptured)
                                        {
                                        if(debug_flag)printf("number of events captured not equal to events requested on TMU %d \n", j);
                                        //return MSD_ERROR;
                                        }

                                    if (eventscnt > num_samples)
                                        {
                                        if(debug_flag)printf("number of events captured greater than sample size requested on TMU %d \n", j);
                                        //return MSD_ERROR;
                                        }
                                    
                                    
                                    //////////////////////////////////////////
                                    //
                                    // Read burst functionality
                                    // 
                                    //////////////////////////////////////////
                                    
                                    if (10 < maxeventscaptured  && tmbdfx->FxTMUGoodForBurst(slot)) 
                                        {
                                        if(!isEmulating) sts = TMUDoBurstRead(currentTMU, burstPad, dataArray);
                                        burstread =true;
                                        }
                                    
                                    
                                    //loop through the number of events read the data from the FPGA 
                                    digitizeprevedge = 0;
                                    ptr = 0;
                                    for( int numevents = 0;  numevents < eventscnt; numevents++ )           
                                        {
                                        if(debug_flag)printf("maxeventscaptured = %d \n", maxeventscaptured); 
                                        if(!isEmulating) 
                                            if(ptr > maxeventscaptured*8){ TraceError ("Burst data pointer is larger than # events in Data Array"); return MSD_ERROR;}
                                        
                                        if(muxMode)
                                            {
                                            switch(numevents % 4)  
                                                {
                                                case 0:
                                                    retrigoffset1mask = (retrigoffset0 & 0x1FFFF);
                                                    break;
                                                case 1:
                                                    retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                    break;
                                                case 2:
                                                    retrigoffset1mask = (retrigoffset2 & 0x1FFFF);
                                                    break;
                                                case 3:
                                                    retrigoffset1mask = (retrigoffset3 & 0x1FFFF);
                                                    break;
                                                default:
                                                    retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                    break;                                                          
                                                    
                                                }//switch
                                            }//if mux mode
                                        else                                                                    
                                            retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                        
                                        if (burstread) 
                                            st0 = dataArray[ptr]; 
                                        else    
                                            st0 = tr_read_int(TPA_0,TUTDC1ST0, ~tmu_chan, &errval);  //get time interval data
                                        
                                        if (burstread)
                                            td0 =  dataArray[ptr + 1];
                                        else   
                                            td0 = tr_read_int(TPA_0,TUTDC1TD0, ~tmu_chan, &errval);  //get time interval data   
                                        
                                        td0mask = (td0 & 0x1FFFF);
                                        st0mask = (st0 & 0x3FFFFFF);
                                        
                                        if(debug_flag)printf("retrigoffset1mask = %d,        ", retrigoffset1mask);
                                        if(debug_flag)printf("st0mask = %d,        ", st0mask);
                                        if(debug_flag)printf("td0mask = %d\n", td0mask);
                                        //if its the first measurement and the event delay is zero we do not want to cal it
                                        if((event_delay == 0)  && (numevents == 0))
                                            { //don't cal 1st edge of digitized measurement
                                            edges = td0mask  * bin; 
                                            } //if eventdelay is zero
                                        else  //cal 
                                            {    //if the restart count in the TDC is not equal to zero we need to add that time to the measurement
                                            
                                            if(st0mask > 0)
                                                {
                                                interval_data0 = ((td0mask - startoffset1mask)  + retrigoffset1mask)* bin;
                                                result0  = ( (st0mask - 1) * (startTimer1mask + 1) * Tref);
                                                edges = result0 + interval_data0;
                                                }//if stomask
                                            else 
                                                {
                                                edges = ((td0mask - startoffset1mask) * bin);
                                                } //else
                                            
                                            
                                            
                                            if (! ((numevents + event_delay) % 2) ) //even index
                                                {
                                                if(mux_mode)
                                                    {
                                                    if ( i > 0 ) acam_idx = ((( numevents + event_delay) / 2)%4);
                                                    else acam_idx = 0;
                                                    if(mycal.TED160_offset[currentTMU][even_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                        edges  = edges  - mycal.TED160_offset[currentTMU][even_idx][acam_idx]; 
                                                    }
                                                else   
                                                    {
                                                    if(mycal.TED_offset[currentTMU][even_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                        edges  = edges  - mycal.TED_offset[currentTMU][even_idx];
                                                    }
                                                }//if (! (numevents % 2) )
                                            else //odd index
                                                {
                                                if(mux_mode)
                                                    {
                                                    if ( i > 1 ) acam_idx = ((( (numevents + event_delay ) - 1 ) /  2) % 4 );
                                                    else acam_idx = 0;
                                                    if(mycal.TED160_offset[currentTMU][odd_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                        edges  = edges  - mycal.TED160_offset[currentTMU][odd_idx][acam_idx];
                                                    }
                                                else
                                                    {
                                                    if(mycal.TED_offset[currentTMU][odd_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                        edges  = edges  - mycal.TED_offset[currentTMU][odd_idx];
                                                    }//else 
                                                }//else //odd index
                                            }//else cal
                                        
                                        if(MSD_TMU_RELATIVE == shadow.System().GetTMUDigType())
                                            {
                                            if( 1 <= numevents)
                                                {
                                                measurements[numevents] = edges - digitizeprevedge;
                                                measurementsToStore[numevents] = digitizeprevedge;
                                                }
                                            else 
                                                {
                                                measurements[numevents] = 0.0; //edges;
                                                measurementsToStore[numevents] = 0.0;
                                                }
                                            }
                                        else
                                            {
                                            measurements[numevents] = edges;
                                            measurementsToStore[numevents] = edges;
                                            } 
                                        
                                        digitizeprevedge = edges;
                                        
                                        ptr = ptr + 2;
                                        }//for events captured
                                    //for(int numevents =0 ; numevents < eventscnt; numevents++) measurements[i] = measurements[i] - measurements[i-1]
                                    EVm_StoreTMUMeasResults(test_tchan, TR_NO_INT,measurementsToStore, eventscnt );
                                    
                                    if(debug_flag)
                                        {
                                        //  printf("edges digitized= %d   \n" ,eventscaptured[master_pin]);
                                        if(shadow.System().GetTMUStartEdge() == MSD_TMU_RISING_EDGE) printf("first edge is rising  \n" );
                                        else printf("first edge is falling  \n" );
                                        } //if debug
                                    
                                    break;     //break     digitize
                                    
                                    
                                case MSD_TMU_DUTYCYCLE_MEASURE:
                                    
                                    if(debug_flag)printf("Dutycycle measurement read\n          ");
                                    dutyprevedge = 0.0;
                                    dutycurrentedge = 0.0;
                                    dutyCycleSum = 0.0;
                                    dutyfirstedge = 0.0;
                                    edges = 0.0;
                                    
                                    if(!measurementsToStore) measurementsToStore = new double[1];
                                    //////////////////////////////////////////
                                    //
                                    // Read burst functionality
                                    // 
                                    //////////////////////////////////////////
                                    
                                    if (BURST_READ_EVENTS < dutyevents  && tmbdfx->FxTMUGoodForBurst(slot)) 
                                        {
                                        if(!isEmulating) sts = TMUDoBurstRead(currentTMU, burstPad, dataArray);
                                        if(debug_flag)printf("burst pad = %d \n", burstPad);
                                        burstread =true;
                                        }
                                    
                                    ptr = 0; 
                                    
                                    for(i =0 ; i < dutyevents; i++)              
                                        {
                                        //ST0
                                        if( burstread) 
                                            {
                                            st0 = dataArray[ptr];  //get time interval data                                    
                                            td0 = dataArray[ptr + 1];   //get time interval data                                  
                                            }//if burst read
                                        else 
                                            {
                                            st0 = tr_read_int(TPA_0, TUTDC1ST0, ~tmu_chan, &errval);  //get time interval data                                     
                                            td0 = tr_read_int(TPA_0, TUTDC1TD0, ~tmu_chan, &errval);  //get time interval data  
                                            }  //else not burst read
                                        
                                        if(debug_flag)printf("st0 = %X,        ", st0);
                                        if(debug_flag)printf("  td0 =  %X \n", td0); 
                                        td0mask = (td0 & 0x1FFFF);
                                        st0mask = (st0 & 0x3FFFFFF);
                                        
                                        if(muxMode)
                                            {
                                            switch(i % 4)  
                                                {
                                                case 0:
                                                    retrigoffset1mask = (retrigoffset0 & 0x1FFFF);
                                                    break;
                                                case 1:
                                                    retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                    break;
                                                case 2:
                                                    retrigoffset1mask = (retrigoffset2 & 0x1FFFF);
                                                    break;
                                                case 3:
                                                    retrigoffset1mask = (retrigoffset3 & 0x1FFFF);
                                                    break;
                                                default:
                                                    retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                    break;                                                    
                                                    
                                                }//switch
                                            }//if mux mode
                                        else                                                                    
                                            retrigoffset1mask = (retrigoffset1 & 0x1FFFF); 
                                        
                                        if(debug_flag)printf("  retrigoffset1mask = %d,        ", retrigoffset1mask);
                                        if(debug_flag)printf("st0mask = %d,        ", st0mask);
                                        if(debug_flag)printf("  td0mask =  %d\n", td0mask); 
                                        
                                        
                                        if((event_delay== 0)  && (i == 0))
                                            {
                                            //don't cal 1st edge   get start offset delay from TDC regsiter 
                                            dutyfirstedge = td0mask  * bin;  
                                            } //if event delay
                                        
                                        else
                                            {
                                            if(st0mask > 0)
                                                {
                                                interval_data0 = ((td0mask - startoffset1mask)  + retrigoffset1mask)* bin;
                                                result0  = ( (st0mask - 1) * (startTimer1mask + 1) * Tref);
                                                edges = result0 + interval_data0;
                                                if(debug_flag)printf("    st0 > 0 edges = %7.5f   " ,edges*1e9);
                                                }  //if stomask >0
                                            else 
                                                {
                                                edges = ((td0mask - startoffset1mask) * bin);
                                                if(debug_flag)printf("    st0 = 0 edges = %7.5f   " ,edges*1e9);
                                                
                                                } //else(st0mask < 0)
                                            
                                            if (! (i % 2) ) //if an even edge
                                                {
                                                if(mux_mode)
                                                    {
                                                    if ( i > 0) acam_idx = (( ( i + event_delay) / 2  )  %4  );
                                                    else acam_idx = 0;
                                                    if(mycal.TED160_offset[currentTMU][even_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                        dutyprevedge  = edges- mycal.TED160_offset[currentTMU][even_idx][acam_idx]; 
                                                    else dutyprevedge  = edges;
                                                    }
                                                else     
                                                    {
                                                    if(mycal.TED_offset[currentTMU][even_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                        dutyprevedge  = edges - mycal.TED_offset[currentTMU][even_idx];
                                                    else dutyprevedge  = edges;
                                                    }
                                                if(0 == i) dutyfirstedge = dutyprevedge;
                                                }
                                            else  //else odd edge
                                                {
                                                if(mux_mode)
                                                    {
                                                    if ( i > 1 ) acam_idx = (((  ( i + event_delay)  - 1 )  /2  ) %4 );
                                                    else acam_idx = 0;
                                                    if(mycal.TED160_offset[currentTMU][odd_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                        dutycurrentedge  = edges - mycal.TED160_offset[currentTMU][odd_idx][acam_idx]; 
                                                    else dutycurrentedge  = edges;
                                                    if(debug_flag)printf("     dutycurrentedge(1) = %7.5f   " ,dutycurrentedge*1e9);
                                                    
                                                    }
                                                else
                                                    {
                                                    if(mycal.TED_offset[currentTMU][odd_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                        dutycurrentedge  = edges - mycal.TED_offset[currentTMU][odd_idx];
                                                    else dutycurrentedge  = edges;
                                                    if(debug_flag)printf("     dutycurrentedge(2) = %7.5f   " ,dutycurrentedge*1e9);
                                                    
                                                    
                                                    }//else not mux
                                                if(debug_flag)printf("     dutyprevedge = %7.5f   " ,dutyprevedge*1e9);
                                                dutyCycleSum  += (dutycurrentedge - dutyprevedge); 
                                                if(debug_flag)printf("     dutyCycleSum = %7.5f   " ,dutyCycleSum*1e9);
                                                }//else odd edge
                                            }//else
                                        if(debug_flag)printf(" edges = %7.5f " ,edges*1e9);   
                                        if(debug_flag)printf("        i = %d \n" ,i);
                                        ptr = ptr + 2;   
                                        } //(2 * periods + 1)
                                    dutyCycle = (dutyCycleSum*100)/(edges - dutyfirstedge) ;  //Thigh/Ttotal
                                    measurements[0] = dutyCycle;
                                    measurementsToStore[0] = dutyCycle;
                                    
                                    EVm_StoreTMUMeasResults(test_tchan, TR_NO_INT,measurementsToStore, 1); //we only capture one sample 
                                    
                                    
                                    if(debug_flag)printf(" dutyCycleSum = %7.5f " ,dutyCycleSum*1e9);
                                    if(debug_flag)printf("         dutyCycle = %7.5f \n" ,dutyCycle*1e9);   
                                    break;     //end dutycycle
                                    
                                    /////////////////FREQUENCY          
                                case MSD_TMU_FREQUENCY_MEASURE:
                                    
                                    if(debug_flag)printf("Frequency measurement read on pin   \n          ");
                                    if(!measurementsToStore) measurementsToStore = new double[1];
                                    tuch0evcnt = tr_read_int(TPA_0, TUCH0EVCNT, ~tmu_chan, &errval);
                                    //if(debug_flag)printf("events skipped by FPGA  %d \n" ,tuch0evcnt);
                                    tuch0evcnt -= 1;
                                    
                                    st0 = tr_read_int(TPA_0, TUTDC1ST0,  ~tmu_chan, &errval);  //get time interval data
                                    td0 = tr_read_int(TPA_0, TUTDC1TD0,  ~tmu_chan, &errval);  //get time interval data
                                    
                                    td0mask = (td0 & 0x1FFFF);
                                    st0mask = (st0 & 0x3FFFFFF);
                                    if(debug_flag)printf("st0mask = %d,        ", st0mask);
                                    if(debug_flag)printf("  td0mask =  %d\n", td0mask); 
                                    
                                    if(event_delay== 0)
                                        {
                                        //don't cal 1st edge 
                                        firstedge = td0mask * bin;
                                        if(debug_flag) printf("shadow.System().GetTMUEventDelay() == 0       \n "); 
                                        
                                        }//f(shadow.System().GetTMUEventDelay() == 0)
                                    else //event delay
                                        {
                                        if(muxMode)
                                            {
                                            switch(event_delay % 4)  
                                                {
                                                case 0:
                                                    retrigoffset1mask = (retrigoffset0 & 0x1FFFF);
                                                    break;
                                                case 1:
                                                    retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                    break;
                                                case 2:
                                                    retrigoffset1mask = (retrigoffset2 & 0x1FFFF);
                                                    break;
                                                case 3:
                                                    retrigoffset1mask = (retrigoffset3 & 0x1FFFF);
                                                    break;
                                                default:
                                                    retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                    break;             
                                                }//switch
                                            }//if mux mode
                                        else                                                                    
                                            retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                        
                                        if(debug_flag)printf(" first edge retrigoffset1mask = %d,       \n ", retrigoffset1mask);
                                        if(st0mask > 0)
                                            {
                                            interval_data0 = ((td0mask - startoffset1mask)  + retrigoffset1mask)* bin;
                                            result0  = ( (st0mask - 1) * (startTimer1mask + 1) * Tref);
                                            firstedge = result0 + interval_data0;
                                            } //if(st0mask > 0
                                        else 
                                            {
                                            firstedge = ( td0mask - startoffset1mask) * bin;
                                            if(debug_flag)printf("st0mask ! > 0 ");
                                            } //else (st0mask < 0)
                                        
                                        if(mux_mode)
                                            {
                                            acam_idx = ((  event_delay  )  %4  );
                                            if(mycal.TED160_offset[currentTMU][even_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                                firstedge  = firstedge  - mycal.TED160_offset[currentTMU][even_idx][acam_idx]; 
                                            }
                                        else
                                            {
                                            if(mycal.TED_offset[currentTMU][even_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                                firstedge  = firstedge  - mycal.TED_offset[currentTMU][even_idx];
                                            }
                                        
                                        } //else not first edge
                                    
                                    st1 = tr_read_int(TPA_0, TUTDC1ST1, ~tmu_chan, &errval);  //get time interval data
                                    td1 = tr_read_int(TPA_0, TUTDC1TD1, ~tmu_chan, &errval);  //get time interval data
                                    
                                    st1mask = (st1 & 0x3FFFFFF);   
                                    td1mask = (td1 & 0x1FFFF); 
                                    if(debug_flag)printf("st1mask = %d,        ", st1mask);
                                    if(debug_flag)printf("  td1mask =  %d\n", td1mask); 
                                    
                                    //read the retrigger offset for the tdc that made the second edge measurement
                                    if(muxMode)
                                        {
                                        switch(( ( eventscaptured[currentTMU] + event_delay) + 1 )  %4 )  
                                            {
                                            case 0:
                                                retrigoffset1mask = (retrigoffset0 & 0x1FFFF);
                                                break;
                                            case 1:
                                                retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                break;
                                            case 2:
                                                retrigoffset1mask = (retrigoffset2 & 0x1FFFF);
                                                break;
                                            case 3:
                                                retrigoffset1mask = (retrigoffset3 & 0x1FFFF);
                                                break;
                                            default:
                                                retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                break;            
                                            }//switch
                                        }//if mux mode
                                    else                                                                    
                                        retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                    
                                    if(debug_flag)printf("  retrigoffset1mask = %d,        \n", retrigoffset1mask);
                                    
                                    
                                    if(st1mask > 0)
                                        {
                                        interval_data1 = (( td1mask - startoffset1mask)   + retrigoffset1mask) * bin;
                                        result1  = ( (st1mask -1) * (startTimer1mask + 1) * Tref);
                                        lastedge = result1 + interval_data1;
                                        
                                        } //if(st1mask > 0)
                                    else 
                                        {
                                        if(debug_flag) printf("**********  st1mask is 0 \n");
                                        lastedge = ( td1mask - startoffset1mask) * bin;
                                        } //else 
                                    
                                    if(mux_mode)
                                        {
                                        acam_idx = ((  ( eventscaptured[currentTMU] + event_delay)  )  %4  );
                                        if(mycal.TED160_offset[currentTMU][even_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                            lastedge  = lastedge  - mycal.TED160_offset[currentTMU][even_idx][acam_idx]; 
                                        }
                                    else
                                        {
                                        if(mycal.TED_offset[currentTMU][even_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                            lastedge  = lastedge  - mycal.TED_offset[currentTMU][even_idx];
                                        }
                                    frequency = periods/(lastedge - firstedge);
                                    if(debug_flag)printf("  periods =  %d", periods);
                                    if(debug_flag)printf("  firstedge =  %7.3fns", firstedge*1e9);
                                    if(debug_flag)printf("  lastedge =  %7.3fns", lastedge*1e9);
                                    if(debug_flag)printf("  frequency =  %7.3f\n", frequency);
                                    
                                    measurements[0] = frequency;
                                    //measurements[0] = (frequency * shadow.System().GetTMUPrescaler());
                                    
                                    measurementsToStore[0] = measurements[0];
                                    EVm_StoreTMUMeasResults(test_tchan, TR_NO_INT,measurementsToStore, 1);  //we only capture 1 sample
                                    
                                    
                                    break;   //break freq meas
                                    
                                /////////////////PERIOD
                                case MSD_TMU_PERIOD_MEASURE:
                                    if(debug_flag)printf("Period measurement read\n          ");
                                    if(!measurementsToStore) measurementsToStore = new double[1];
                                    tuch0evcnt = tr_read_int(TPA_0, TUCH0EVCNT, ~tmu_chan, &errval);
                                    //if(debug_flag)printf("events skipped by FPGA  %d \n" ,tuch0evcnt);
                                    tuch0evcnt -= 1;
                                    
                                    st0 = tr_read_int(TPA_0, TUTDC1ST0, ~tmu_chan, &errval);  //get time interval data
                                    td0 = tr_read_int(TPA_0, TUTDC1TD0, ~tmu_chan, &errval);  //get time interval data
                                    
                                    td0mask = (td0 & 0x1FFFF);
                                    st0mask = (st0 & 0x3FFFFFF);
                                    
                                    //FIX FOR CAL!!!!!!
                                    
                                    if(event_delay== 0)
                                        {
                                        //don't cal 1st edge
                                        //get start offset delay from TDC regsiter 
                                        //if ted cal                               //DONT CAL FIRST EDGE
                                        firstedge = td0mask  * bin;
                                        }//f(shadow.System().GetTMUEventDelay() == 0)
                                    else
                                        {
                                        if(muxMode)
                                            {
                                            switch((eventscaptured[currentTMU]+1) %4)  
                                                {
                                                case 0:
                                                    retrigoffset1mask = (retrigoffset0 & 0x1FFFF);
                                                    break;
                                                case 1:
                                                    retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                    break;
                                                case 2:
                                                    retrigoffset1mask = (retrigoffset2 & 0x1FFFF);
                                                    break;
                                                case 3:
                                                    retrigoffset1mask = (retrigoffset3 & 0x1FFFF);
                                                    break;
                                                default:
                                                    retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                    break;             
                                                }//switch
                                            }//if mux mode
                                        else                                                                    
                                            retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                        
                                        if(st0mask > 0)
                                            {
                                            interval_data0 = ((td0mask - startoffset1mask)  + retrigoffset1mask)* bin;
                                            result0  = ( (st0mask - 1) * (startTimer1mask + 1) * Tref);
                                            firstedge = result0 + interval_data0;
                                            } //if(st0mask > 0
                                        else 
                                            {
                                            firstedge = ((td0mask - startoffset1mask) * bin);
                                            } //else
                                        
                                        
                                        if(mux_mode)
                                            {
                                            acam_idx = ((  event_delay  )  %4  );
                                            if(mycal.TED160_offset[currentTMU][even_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                                firstedge  = firstedge  - mycal.TED160_offset[currentTMU][even_idx][acam_idx]; 
                                            }
                                        else
                                            {
                                            if(mycal.TED_offset[currentTMU][even_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                                firstedge  = firstedge  - mycal.TED_offset[currentTMU][even_idx];
                                            }
                                        
                                        } //else not first edge
                                    
                                    st1 = tr_read_int(TPA_0, TUTDC1ST1, ~tmu_chan, &errval);  //get time interval data
                                    td1 = tr_read_int(TPA_0, TUTDC1TD1, ~tmu_chan, &errval);  //get time interval data
                                    
                                    st1mask = (st1 & 0x3FFFFFF);   
                                    td1mask = (td1 & 0x1FFFF);   
                                    
                                    //read the retrigger offset for the tdc that made the second edge measurement
                                    if(muxMode)
                                        {
                                        switch(eventscaptured[currentTMU]  %4)  
                                            {
                                            case 0:
                                                retrigoffset1mask = (retrigoffset0 & 0x1FFFF);
                                                break;
                                            case 1:
                                                retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                break;
                                            case 2:
                                                retrigoffset1mask = (retrigoffset2 & 0x1FFFF);
                                                break;
                                            case 3:
                                                retrigoffset1mask = (retrigoffset3 & 0x1FFFF);
                                                break;
                                            default:
                                                retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                break;             
                                            }//switch
                                        }//if mux mode
                                    else                                                                    
                                        retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                    
                                    if(st1mask > 0)
                                        {
                                        interval_data1 = ((td1mask - startoffset1mask)   + retrigoffset1mask)* bin;
                                        result1  = ( (st1mask - 1) * (startTimer1mask + 1) * Tref);
                                        lastedge = result1 + interval_data1;
                                        } //if(st1mask > 0)
                                    else 
                                        {
                                        lastedge = ((td1mask - startoffset1mask) * bin);
                                        } //else 
                                    
                                    if(mux_mode)
                                        {
                                        acam_idx = ((  ( eventscaptured[currentTMU] + event_delay)  )  %4  );
                                        if(mycal.TED160_offset[currentTMU][even_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                            lastedge  = lastedge  - mycal.TED160_offset[currentTMU][even_idx][acam_idx]; 
                                        }
                                    else
                                        {
                                        if(mycal.TED_offset[currentTMU][even_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                            lastedge  = lastedge  - mycal.TED_offset[currentTMU][even_idx];
                                        }
                                    
                                    period = ((lastedge - firstedge) / periods);
                                    
                                    //CALIBRATION   
                                    //Calibrated measurement = Raw Measurement + (DUT Length for Stop Input - 
                                    //DUT Length for Start Input) + (Cal Value for Stop Input - Cal Value for 
                                    //Start Input) 
                                    
                                    measurements[0] = period;
                                    //measurements[0] = (period / shadow.System().GetTMUPrescaler());
                                    measurementsToStore[0] = measurements[0];
                                    EVm_StoreTMUMeasResults(test_tchan, TR_NO_INT,measurementsToStore, 1 ); //we only capture one sample
                                    
                                    //if(debug_flag)printf("periods avereged= %d   \n" ,tuch0evcnt); 
                                    
                                    break;   //break period meas
                                    
                                                    
                                default:
                                    //Calibrated measurement = Raw Measurement + (DUT Length for Stop Input - 
                                    //DUT Length for Start Input) + (Cal Value for Stop Input - Cal Value for 
                                    //Start Input)
                                    
                                    
                                    data = TR_NO_FLOAT;
                                    //default the values to TR_NO_FLOAT
                                    for(int sample_num = 0; sample_num < samples ; sample_num++)
                                        {
                                        measurements[sample_num] = TR_NO_FLOAT;
                                        } //int eve = 0; 
                                    
                                    
                                    if(debug_flag)printf("GetMeasurementRmodeDouble\n          ");
                                    //////////////////////////////////////////
                                    //
                                    // Read burst functionality
                                    // 
                                    //////////////////////////////////////////
                                    
                                    if (BURST_READ_EVENTS < samples  && tmbdfx->FxTMUGoodForBurst(slot)) 
                                        {
                                        if(!isEmulating) sts = TMUDoBurstRead(currentTMU, burstPad, dataArray);
                                        if(debug_flag)printf("burst pad = %d \n", burstPad);
                                        burstread =true;
                                        }
                                    if(!measurementsToStore) measurementsToStore = new double[samples];
                                    for(int num_samples = 0; num_samples < samples; num_samples++)
                                        {   
                                        
                                        //for each site we need to get the next start pin
                                        
                                        MsdPinIterator stPinLoop( startpgid );
                                        startPin = stPinLoop.Start();
                                        stchan = startPin.GetTCResource( site );
                                        
                                        leg_res_type = mgr->GetLegacyResourceType(stchan);
                                        if ((leg_res_type == EVc_LogicPin) || (leg_res_type == EVc_HighSpeedPin))
                                        {
                                        	stchan =  startPin.GetTCNum(site);
                                        }

                                        if(meas_type == MSD_TMU_DELAY_MEASURE)
                                            {
                                            MsdPinIterator spPinLoop( stoppgid );
                                            EV_Pgid stopPin = spPinLoop.Start();
                                            spchan = stchan;  //swap these pins so the cal is on the correct pin 
                                            stchan = stopPin.GetTCResource( site );

                                            leg_res_type = mgr->GetLegacyResourceType(stchan);
                                            if ((leg_res_type == EVc_LogicPin) || (leg_res_type == EVc_HighSpeedPin))
                                            {
                                            	stchan =  stopPin.GetTCNum(site);
                                            }

                                            //EV_Pgid startpgid(shadow.System().GetTMUTestPins());
                                            //Start is defined above to be the test pin and in a delay measurement this is Stop
                                            
                                            }
                                        else
                                            {
                                            spchan = stchan;
                                            }
                                        if(debug_flag) printf("stchan = %d \n", stchan);
                                        if(debug_flag) printf("spchan = %d \n", spchan);
                                        
                                        TMUEdgeMode  stedgemode;
                                        TMUEdgeMode  spedgemode;
                                        if(stcmp == MSD_TMU_CMPHI_INPUT)
                                            { 
                                            if( stedge == MSD_TMU_RISING_EDGE)
                                                stedgemode = TMUEdgeMode_VOHr;
                                            else
                                                stedgemode = TMUEdgeMode_VOHf;
                                            }
                                        else
                                            {
                                            if( stedge == MSD_TMU_RISING_EDGE)
                                                stedgemode = TMUEdgeMode_VOLr;
                                            else
                                                stedgemode = TMUEdgeMode_VOLf;
                                            }
                                        if(spcmp == MSD_TMU_CMPHI_INPUT)
                                            { 
                                            if( spedge == MSD_TMU_RISING_EDGE)
                                                spedgemode =TMUEdgeMode_VOHr;
                                            else
                                                spedgemode = TMUEdgeMode_VOHf;
                                            }
                                        else
                                            {
                                            if( spedge == MSD_TMU_RISING_EDGE)
                                                spedgemode = TMUEdgeMode_VOLr;
                                            else
                                                spedgemode = TMUEdgeMode_VOLf;
                                            }           
                                        
                                        if(debug_flag)  printf("\nMASTER %d performing read\n", currentTMU);
                                        data = GetMeasurementRmodeDouble(&sts, tmu_chan, burstread , num_samples, dataArray);     
                                        if(debug_flag) printf("data in read function %7.8f\n",data*1e9);          
                                        
                                        MSD_TMU_DIGITAL_DIRECTION start_dir = shadow.System().GetTMUStartDir();
                                        MSD_TMU_DIGITAL_DIRECTION stop_dir = shadow.System().GetTMUStopDir();
                                        double start_length = 0.0;
                                        double stop_length = 0.0;    

                                        if(IsDigitalPin(stchan)) start_length = loadBoardLengths[stchan];
                                        if(IsDigitalPin(spchan))  stop_length = loadBoardLengths[spchan];
                                        
                                        
                                        if( MSD_TMU_DELAY_MEASURE == meas_type )
                                            {
                                            if(IsDigitalPin(stchan)  && ( TR_NO_FLOAT !=  start_length || MSD_TMU_DIGITAL_DRIVE != start_dir ) )
                                                DutStartLength = start_length;
                                            else DutStartLength = 0; 
                                            
                                            if(IsDigitalPin(spchan) && ( TR_NO_FLOAT !=  stop_length || MSD_TMU_DIGITAL_DRIVE != stop_dir ) )
                                                DutStopLength = stop_length;
                                            else DutStopLength = 0;
                                            
                                            if(debug_flag)
                                                {
                                                printf("DutStartLength = %7.8f\n",DutStartLength*1e9);
                                                printf("DutStopLength = %7.8f\n", DutStopLength*1e9);
                                                }
                                            
                                            }//if meas_type == delay                                 
                                        
                                        
                                        if(mycal.digital_input[currentTMU][TMUInput_Start][stedgemode][stchan] != TR_NO_FLOAT  && IsDigitalPin(stchan))
                                            {
                                            startCal = mycal.digital_input[currentTMU][TMUInput_Start][stedgemode][stchan] ;
                                            if(debug_flag)printf("startcal [%d] [%d] [%d] [%d] = %7.8fns \n ", currentTMU, TMUInput_Start, stedgemode, stchan, startCal*1e9);                                          
                                            }
                                        else
                                            {
                                            if(debug_flag)printf("no start cal data \n");
                                            startCal = 0;                                              
                                            }
                                        
                                        
                                        if(mycal.digital_input[currentTMU][TMUInput_Stop][spedgemode][spchan] != TR_NO_FLOAT && IsDigitalPin(spchan))
                                            {
                                            stopCal = mycal.digital_input[currentTMU][TMUInput_Stop][spedgemode][spchan] ;
                                            if(debug_flag)printf("stopcal [%d] [%d] [%d] [%d] = %7.8fns \n ", currentTMU, TMUInput_Stop, spedgemode, spchan, stopCal*1e9);                                              
                                            
                                            }
                                        else
                                            {
                                            if(debug_flag)printf("no stop cal data \n");
                                            stopCal = 0;
                                            if(debug_flag)printf("stopcal [%d] [%d] [%d] [%d] = %7.8fns \n ", currentTMU, TMUInput_Stop, spedgemode, spchan, stopCal*1e9);                                        
                                            }
                                        
                                        
                                        measurements[num_samples] =  data  + (DutStopLength - DutStartLength) + (stopCal - startCal);
                                        measurementsToStore[num_samples] = measurements[num_samples];
                                        if ( EVm_IsTMUChan(test_tchan) ) 
                                            {
                                            shadow.Tmu(chanIndex).SetMeasurementResult(measurements[num_samples]); 
                                            } 
                                        else
                                            shadow.Channel(chanIndex).SetTMUMeasurement(measurements[num_samples]);  
                                        
                                        if(debug_flag)printf("data [%d] [%d] = %7.8fns\n", pin_index, site, (data)*1e9);
                                        if(debug_flag)printf("measurements [%d] = %7.8fns\n", num_samples, (measurements[num_samples])*1e9);
                                        }//samples loop
                                    
                                    
                                    
                                    //store the results, min, max, mean and stddev data in the shadow
                                    if( MSD_TMU_DELAY_MEASURE == meas_type )
                                        EVm_StoreTMUMeasResults(spchan, stchan,measurementsToStore, samples ); //we can capture many samples
                                    else   
                                        EVm_StoreTMUMeasResults(stchan, TR_NO_INT,measurementsToStore, samples ); 
                                    
                                    break;
                                    
                                }//switch measure type
                            }//else no timeout
                        }  //if test tchan
                    }  //NUM_FX1TMUS
                
                break;  //break input type is pin input
                
            case MSD_TMU_REFCLK0_INPUT:
                //do something
                
                time_meas = GetMeasurementRmodeDouble(&sts, pgid, false, 1, dataArray);
                //data = GetMeasurementRmodeDouble(&sts, tmu_chan, burstread , num_samples);
                
                
                //CALIBRATION   
                //Calibrated measurement = Raw Measurement + (DUT Length for Stop Input - 
                //DUT Length for Start Input) + (Cal Value for Stop Input - Cal Value for 
                //Start Input) 
                
                measurements[0] =  time_meas;
                
                if(debug_flag)
                    {
                    
                    for (int i = 0 ; i < 17; i++) 
                        {
                        
                        if(debug_flag)printf("measurements = %7.3fns \n", measurements[0]*1e9);
                        }
                    }
                
                break; //case MSD_TMU_REFCLK0_INPUT
                
            case MSD_TMU_BACKPLANE_INPUT:
                break;
                
            } //switch input type
        } // loop_cntr
    
    if(dataArray) 
        {
        delete [] dataArray; //used for burst reads
        dataArray = NULL;
        }
    if(measurementsToStore) 
        {
        delete [] measurementsToStore; 
        measurementsToStore = NULL;
        }
    
    return sts;
    
    }//end meas function


////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
//
// Get average measure results
//
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
//FOR UNISON WE SHOULD ONLY SUPPORT DOUBLES


MSD_STATUS EVm_MakeTMUAvgMeasurements(const EV_Pgid& pgid)
    {   
    
    MSD_STATUS sts = MSD_OK;
    FXInstrumentShadow& shadow = fx_inst_shadow();
    
    int chanIndex; //= MakeChannelIndex (test_tchan);
    
    /********************************************************
    Check to see if we lost PLL lock.

    ********************************************************/
    int errval;
    int32 pll_lock1 = tr_read_int(TPA_0, TUCH0STAT, TCH(0), &errval); 
    pll_lock1 =  pll_lock1 & 0x4000000;
    if(1 ==pll_lock1) { TraceError ("PLL Lock was lost on TMU in crate 0 (EVm_MakeTMUAvgMeasurements).");  return MSD_ERROR;}
    int32 pll_lock2 = tr_read_int(TPA_0, TUCH0STAT, TCH(128), &errval); 
    pll_lock2 =  pll_lock1 & 0x4000000;
    if(1 ==pll_lock2) { TraceError ("PLL Lock was lost on TMU in crate 1 (EVm_MakeTMUAvgMeasurements).");  return MSD_ERROR;}
    int32 pll_lock3 = tr_read_int(TPA_0, TUCH0STAT, TCH(256), &errval); 
    pll_lock3 =  pll_lock1 & 0x4000000; 
    if(1 ==pll_lock3) { TraceError ("PLL Lock was lost on TMU in crate 2 (EVm_MakeTMUAvgMeasurements).");  return MSD_ERROR;}
    int32 pll_lock4 = tr_read_int(TPA_0, TUCH0STAT, TCH(384), &errval); 
    pll_lock4 =  pll_lock1 & 0x4000000; 
    if(1 ==pll_lock4) { TraceError ("PLL Lock was lost on TMU in crate 3 (EVm_MakeTMUAvgMeasurements).");  return MSD_ERROR;}
    
    
    ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES) );
    ev_SiteIterator sIter( sites );
    int site = sIter.Start ();
    
    MsdPinIterator PinLoop( pgid );
    EV_Pgid Pin;  //this pin is being passed into the read measurements function it can be either start or stop
    int pin_index = 0;
    int test_tchan;
    int leg_res_type;
    EV_Pgid test_pin;
    
    int periodscnt = shadow.System().GetTMUFrequencyPeriods();
    int dutyevents = 2 * periodscnt + 1;
    int eventscnt  = shadow.System().GetTMUTEDEvents();
    int  tuch0evcnt;
    
    double dutyCycleSum = TR_NO_FLOAT;
    double dutyCycle    = TR_NO_FLOAT;
    double data         = TR_NO_FLOAT;
    double time_meas    = TR_NO_FLOAT;
    
    int eventscaptured[NUM_FX1TMUS];
    sts                       = EVm_GetTMUEventsCaptured(pgid, eventscaptured);
    
    bool            mux_mode    = shadow.System().GetTMUMuxMode();
    MSD_TMU_INPUT   stcmp       = shadow.System().GetTMUStartCmp();
    MSD_TMU_INPUT   spcmp       = shadow.System().GetTMUStopCmp();
    MSD_TMU_EDGE    stedge      = shadow.System().GetTMUStartEdge();
    MSD_TMU_EDGE    spedge      = shadow.System().GetTMUStopEdge();
    MSD_TMU_MEASURE meas_type   = shadow.System().GetTMUMeasureType();
    int             event_delay = shadow.System().GetTMUEventDelay();
    bool            debug_flag  = shadow.System().GetTMUDebugFlag();
    int             samples     = shadow.System().GetTMUSamples();  //auto retrigger
    bool            isEmulating = FALSE;
    UTL_RESOURCE_MANAGER* mgr = UTL_RESOURCE_MANAGER::instance();

    isEmulating = StiIDriver::IsEmulating(); //check to see if we are in a simulator
    
    
    
    
    /********************************************************
    Get PGID from shadow for pin loops

    ********************************************************/
    EV_Pgid startpgid(shadow.System().GetTMUTestPins());
    EV_Pgid startPin;
    int stchan = 0;
    EV_Pgid stoppgid(shadow.System().GetTMUReferencePins());
    int spchan = 0;
    
    
    /********************************************************
    variables used when reading back the data from hardware 
    and calculating the result

    ********************************************************/
    int32 st0, td0, td1, st1,td0mask, td1mask, st0mask, st1mask, retrigoffset1mask, retrigoffset0, retrigoffset1, retrigoffset2, retrigoffset3;
    retrigoffset0 = 0;
    retrigoffset1 = 0;
    retrigoffset2 = 0;
    retrigoffset3 = 0;
    UINT slot;
    int32 offset0, offset1, startTimer0;
    double interval_data0,  interval_data1, result0, result1, edges, dutyprevedge, dutycurrentedge, dutyfirstedge, digitizeprevedge;
    edges = TR_NO_FLOAT;
    double firstedge, lastedge;
    double frequency = TR_NO_FLOAT;
    double period = TR_NO_FLOAT;
    int i, j , currentTMU, even_idx, odd_idx, maxeventscaptured, ptr;
    int    refclkdiv_val, events, periods, refclkdiv, acam_idx;
    double Tref, bin;
    i        = 0;
    j        = 0;
    currentTMU = 0;
    acam_idx   = 0;
    int32 hsdiv, startoffset1mask,startTimer1mask;
    double *measurementsToStore = NULL;
    
    
    
    /********************************************************
     //Constants for calculating measurement this is set in the TCD_setup

    ********************************************************/
    
    Tref             = TDC_TREF;  //set by 40Mhz clk
    refclkdiv        =  shadow.System().GetTMURefClkDiv();
    refclkdiv_val    =  (1<<refclkdiv); //TDC_REF_CLK_DIV; // 2^(int(refclkdiv));
    hsdiv            = shadow.System().GetTMUResolution(); //TDC_RESOLUTION; // 87 ps;    //hsdiv is set in TDC Addr 7 bits 7:0
    startoffset1mask = TDC_START_OFFSET; //(startoffset1 & 0x3FFFF); //start offset
    startTimer1mask  = shadow.System().GetTMUInternalStart(); //(startTimer1 & 0xFF); //get start timer #define 
    
    events           = shadow.System().GetTMUTEDEvents();
    periods          = shadow.System().GetTMUFrequencyPeriods();
    
    bin = (Tref * (refclkdiv_val)/(216*hsdiv));  //removed /3 for i mode bin  //TDC_START_TIMER 0XC7  //5u = 0xc7(199)  1.25u = 0x31(49)  0x 27  (39)
    
    if(debug_flag)printf("refclkdiver = %d, ",  refclkdiv_val);
    if(debug_flag)printf("restart_interval = %fus,  ",  (startTimer1mask+1)*25e-9*1e6);
    if(debug_flag)printf("bin = %fps\n",  bin*1e12);
    
    
    /**************************************

    The following lines of code are for burst 
    reads

    ***************************************/
    StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);  //this pointer is needed for burst reads
    MSD_TMU_MEASURE measType = shadow.System().GetTMUMeasureType();
    
    //pad the data array size based on measurement type.
    //SS is n*3*2 and ted is n*2*2  then round up +8
    int eventsToBurst = 1;
    if( MSD_TMU_DIGITIZED_MEASURE == measType) 
        eventsToBurst = events * 2 * 2;
    else if(MSD_TMU_DUTYCYCLE_MEASURE == measType )
        eventsToBurst = dutyevents * 2 * 2;
    else if(MSD_TMU_FREQUENCY_MEASURE == measType || MSD_TMU_PERIOD_MEASURE == measType)
        eventsToBurst = 2 * 2 * 2;  //the first 2 is the two pieces of data read back from hardware (first and last edge)
    else //single shot measurement
        eventsToBurst = 3 * 2 * samples;
    
    int32 burstPad = eventsToBurst ;  
    ULONG* dataArray = new ULONG[burstPad];  
    bool burstread = false;
    
    
    /**************************************

    MultiTMU arrays used to figure out which 
    TMU made the measurement

    ***************************************/
    bool master_arr[NUM_FX1TMUS];
    int master_start_pin_arr[NUM_FX1TMUS];
    int master_stop_pin_arr[NUM_FX1TMUS];
    shadow.System().GetTMUMasterArray(master_arr);
    shadow.System().GetTMUMasterPinArray(master_start_pin_arr);
    shadow.System().GetTMUMasterPinArrayStop(master_stop_pin_arr);
    
    //check to see if its a digital pin so we can apply the correct cal
    bool isDigitalPin[8];
    for(int tmuInput = 0; tmuInput < 8; tmuInput++)
        isDigitalPin[tmuInput] = true;
    sts = GetTMUisDigitalArray(master_arr, startpgid, stoppgid, isDigitalPin);
    
    
    LWORD active_sites;
    LWORD test_site;
    LWORD sitemask;
    
    site = sIter.Start();
    
    //calibration default
    double DutStartLength = 0.0, DutStopLength = 0.0, startCal = 0.0,stopCal = 0.0;
    int master_tmu[16];   //used for calibration figures out which TMU performed the measurement
    
    switch(shadow.System().GetTMUInputType() )
        {     
        case MSD_TMU_PIN_INPUT:  
            
            for (Pin = PinLoop.Start(); !PinLoop.Done(); Pin = PinLoop.Next())
                {
                for (site = sIter.Start(); !sIter.Done(); site = sIter.Next())
                    {
                    sitemask = 1 << (site -1);
                    test_tchan = Pin.GetTCResource(site);

                    leg_res_type = mgr->GetLegacyResourceType(test_tchan);
                    if ((leg_res_type == EVc_LogicPin) || (leg_res_type == EVc_HighSpeedPin))
                    {
                    	test_tchan =  Pin.GetTCNum(site);
                    }

                    if ( EVm_IsTMUChan(test_tchan) ) 
                        chanIndex = MakeChannelIndex (test_tchan);
                    else 
                        chanIndex = test_tchan;
                    
                    for(currentTMU = 0; currentTMU < NUM_FX1TMUS; currentTMU++)
                        {
                        slot = (currentTMU * 32 + 17);
                        int startPinIdx = currentTMU*2;  //used when applying cal numbers we need to check if its a digital or AFE pin
                        int stopPinIdx  = currentTMU*2+1;
                        if(test_tchan == master_start_pin_arr[currentTMU] || test_tchan == master_stop_pin_arr[currentTMU] )        
                            {   //this allows the use to pass in either the reference or test pin to be read
                            int tmu_chan = currentTMU*128;  //pass slot number of TMU to tr_read_int
                            maxeventscaptured = msd_read_int(TUCH0EVCNT, TCH(tmu_chan));
                            
                            //check to see if this tmu timed out 
                            if((msd_read_int( TUCH0STAT, TCH(tmu_chan)) & 0x80000000) == 0x80000000) 
                                {
                                if(debug_flag)printf("Timeout occurred on TMU %d (EVm_TMUWait).\n", currentTMU);
                                }
                            else
                                {
                                //calibration
                                if(shadow.System().GetTMUStartEdge() == MSD_TMU_RISING_EDGE)
                                    {
                                    even_idx = FirstRising_Rising;
                                    odd_idx = FirstRising_Falling;
                                    }  //(shadow.System().GetTMUStartEdge() == MSD_TMU_RISING_EDGE
                                else
                                    {
                                    even_idx = FirstFalling_Falling;
                                    odd_idx = FirstFalling_Rising;
                                    }  //else 
                                
                                
                                //**********************************************************
                                      //
                                      // Read retrigger offset from all TDCs if Muxed mode
                                      // 
                                      // *********************************************************
                                      bool muxMode =    shadow.System().GetTMUMuxMode();
                                if(muxMode) 
                                    {
                                    retrigoffset0 = tr_read_int(TPA_0,TUTDC0AD10, ~tmu_chan, &errval); //get offset for TDC0
                                    retrigoffset1 = tr_read_int(TPA_0,TUTDC1AD10, ~tmu_chan, &errval); //get offsetf or TDC1                                                                                                                          
                                    retrigoffset2 = tr_read_int(TPA_0,TUTDC2AD10, ~tmu_chan, &errval); //get offset for TDC2;                                                                                                                         
                                    retrigoffset3 = tr_read_int(TPA_0,TUTDC3AD10, ~tmu_chan, &errval); //get offset  for TDC3
                                    }
                                else
                                    {
                                    retrigoffset1 = tr_read_int(TPA_0,TUTDC1AD10, ~tmu_chan, &errval); //if not mux mode then read from TDC1
                                    retrigoffset1 = tr_read_int(TPA_0,TUTDC1AD10, ~tmu_chan, &errval); //if not mux mode then read from TDC1
                                    
                                    retrigoffset0 = 0x0;                                                                                                                          
                                    retrigoffset2 = 0x0;                                                                                                                         
                                    retrigoffset3 = 0x0;
                                    }                            
                                
                                
                                //add loop here for the number or Samples or auto-retriggers we performed.
                                switch(measType)
                                    {
                                    case MSD_TMU_DIGITIZED_MEASURE:
                                        
                                        if(!measurementsToStore)  
                                            measurementsToStore = new double[eventscnt];
                                        
                                        if (eventscnt != maxeventscaptured)
                                            {
                                            if(debug_flag)printf("number of events captured not equal to events requested on TMU %d \n", j);
                                            //return MSD_ERROR;
                                            }
                                        
                                        
                                        //**********************************************************
                                              //
                                              // Read burst functionality
                                              // 
                                              // *********************************************************
                                              
                                              if (10 < maxeventscaptured  && tmbdfx->FxTMUGoodForBurst(slot)) 
                                              {
                                              if(!isEmulating) sts = TMUDoBurstRead(currentTMU, burstPad, dataArray);
                                              burstread =true;
                                              }
                                        
                                        
                                        //loop through the number of events read the data from the FPGA 
                                        digitizeprevedge = 0;
                                        ptr = 0;
                                        for( int numevents = 0;  numevents < eventscnt; numevents++ )           
                                            {
                                            if(debug_flag)printf("maxeventscaptured = %d \n", maxeventscaptured); 
                                            if(!isEmulating) 
                                                if(ptr > maxeventscaptured*8){ TraceError ("Burst data pointer is larger than # events in Data Array"); return MSD_ERROR;}
                                            
                                            if(muxMode)
                                                {
                                                switch(numevents % 4)  
                                                    {
                                                    case 0:
                                                        retrigoffset1mask = (retrigoffset0 & 0x1FFFF);
                                                        break;
                                                    case 1:
                                                        retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                        break;
                                                    case 2:
                                                        retrigoffset1mask = (retrigoffset2 & 0x1FFFF);
                                                        break;
                                                    case 3:
                                                        retrigoffset1mask = (retrigoffset3 & 0x1FFFF);
                                                        break;
                                                    default:
                                                        retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                        break;                                                          
                                                        
                                                    }//switch
                                                }//if mux mode
                                            else                                                                    
                                                retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                            
                                            if (burstread) 
                                                st0 = dataArray[ptr]; 
                                            else    
                                                st0 = tr_read_int(TPA_0,TUTDC1ST0, ~tmu_chan, &errval);  //get time interval data
                                            
                                            if (burstread)
                                                td0 =  dataArray[ptr + 1];
                                            else   
                                                td0 = tr_read_int(TPA_0,TUTDC1TD0, ~tmu_chan, &errval);  //get time interval data   
                                            
                                            td0mask = (td0 & 0x1FFFF);
                                            st0mask = (st0 & 0x3FFFFFF);
                                            
                                            if(debug_flag)printf("retrigoffset1mask = %d,        ", retrigoffset1mask);
                                            if(debug_flag)printf("st0mask = %d,        ", st0mask);
                                            if(debug_flag)printf("td0mask = %d\n", td0mask);
                                            //if its the first measurement and the event delay is zero we do not want to cal it
                                            if((event_delay == 0)  && (numevents == 0))
                                                { //don't cal 1st edge of digitized measurement
                                                edges = td0mask  * bin; 
                                                } //if eventdelay is zero
                                            else  //cal 
                                                {    //if the restart count in the TDC is not equal to zero we need to add that time to the measurement
                                                
                                                if(st0mask > 0)
                                                    {
                                                    interval_data0 = ((td0mask - startoffset1mask)  + retrigoffset1mask)* bin;
                                                    result0  = ( (st0mask - 1) * (startTimer1mask + 1) * Tref);
                                                    edges = result0 + interval_data0;
                                                    }//if stomask
                                                else 
                                                    {
                                                    edges = ((td0mask - startoffset1mask) * bin);
                                                    } //else
                                                
                                                
                                                
                                                if (! ((numevents + event_delay) % 2) ) //even index
                                                    {
                                                    if(mux_mode)
                                                        {
                                                        if ( i > 0 ) acam_idx = ((( numevents + event_delay) / 2)%4);
                                                        else acam_idx = 0;
                                                        if(mycal.TED160_offset[currentTMU][even_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                            edges  = edges  - mycal.TED160_offset[currentTMU][even_idx][acam_idx]; 
                                                        }
                                                    else   
                                                        {
                                                        if(mycal.TED_offset[currentTMU][even_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                            edges  = edges  - mycal.TED_offset[currentTMU][even_idx];
                                                        }
                                                    }//if (! (numevents % 2) )
                                                else //odd index
                                                    {
                                                    if(mux_mode)
                                                        {
                                                        if ( i > 1 ) acam_idx = ((( (numevents + event_delay ) - 1 ) /  2) % 4 );
                                                        else acam_idx = 0;
                                                        if(mycal.TED160_offset[currentTMU][odd_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                            edges  = edges  - mycal.TED160_offset[currentTMU][odd_idx][acam_idx];
                                                        }
                                                    else
                                                        {
                                                        if(mycal.TED_offset[currentTMU][odd_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                            edges  = edges  - mycal.TED_offset[currentTMU][odd_idx];
                                                        }//else 
                                                    }//else //odd index
                                                }//else cal
                                            
                                            if(MSD_TMU_RELATIVE == shadow.System().GetTMUDigType())
                                                {
                                                if( 1 <= numevents)
                                                    {
                                                    measurementsToStore[numevents] = digitizeprevedge;
                                                    }
                                                else 
                                                    {
                                                    measurementsToStore[numevents] = 0.0;
                                                    }
                                                }
                                            else
                                                {
                                                measurementsToStore[numevents] = edges;
                                                } 
                                            
                                            digitizeprevedge = edges;
                                            
                                            ptr = ptr + 2;
                                            }//for events captured
                                        EVm_StoreTMUMeasResults(test_tchan, TR_NO_INT,measurementsToStore, eventscnt );
                                        
                                        if(debug_flag)
                                            {
                                            //  printf("edges digitized= %d   \n" ,eventscaptured[master_pin]);
                                            if(shadow.System().GetTMUStartEdge() == MSD_TMU_RISING_EDGE) printf("first edge is rising  \n" );
                                            else printf("first edge is falling  \n" );
                                            } //if debug
                                        
                                        break;     //break     digitize
                                        
                                        
                                    case MSD_TMU_DUTYCYCLE_MEASURE:
                                        
                                        if(debug_flag)printf("Dutycycle measurement read\n          ");
                                        dutyprevedge = 0.0;
                                        dutycurrentedge = 0.0;
                                        dutyCycleSum = 0.0;
                                        dutyfirstedge = 0.0;
                                        edges = 0.0;
                                        
                                        if(!measurementsToStore) measurementsToStore = new double[1];
                                        //**********************************************************
                                        //
                                        // Read burst functionality
                                        // 
                                        // *********************************************************
                                              
                                        if (BURST_READ_EVENTS < dutyevents  && tmbdfx->FxTMUGoodForBurst(slot)) 
                                            {
                                            if(!isEmulating) sts = TMUDoBurstRead(currentTMU, burstPad, dataArray);
                                            if(debug_flag)printf("burst pad = %d \n", burstPad);
                                            burstread =true;
                                            }
                                        
                                        ptr = 0; 
                                        
                                        for(i =0 ; i < dutyevents; i++)              
                                            {
                                            //ST0
                                            if( burstread) 
                                                {
                                                st0 = dataArray[ptr];  //get time interval data                                    
                                                td0 = dataArray[ptr + 1];   //get time interval data                                  
                                                }//if burst read
                                            else 
                                                {
                                                st0 = tr_read_int(TPA_0, TUTDC1ST0, ~tmu_chan, &errval);  //get time interval data                                     
                                                td0 = tr_read_int(TPA_0, TUTDC1TD0, ~tmu_chan, &errval);  //get time interval data  
                                                }  //else not burst read
                                            
                                            if(debug_flag)printf("st0 = %X,        ", st0);
                                            if(debug_flag)printf("  td0 =  %X \n", td0); 
                                            td0mask = (td0 & 0x1FFFF);
                                            st0mask = (st0 & 0x3FFFFFF);
                                            
                                            if(muxMode)
                                                {
                                                switch(i % 4)  
                                                    {
                                                    case 0:
                                                        retrigoffset1mask = (retrigoffset0 & 0x1FFFF);
                                                        break;
                                                    case 1:
                                                        retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                        break;
                                                    case 2:
                                                        retrigoffset1mask = (retrigoffset2 & 0x1FFFF);
                                                        break;
                                                    case 3:
                                                        retrigoffset1mask = (retrigoffset3 & 0x1FFFF);
                                                        break;
                                                    default:
                                                        retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                        break;                                                    
                                                        
                                                    }//switch
                                                }//if mux mode
                                            else                                                                    
                                                retrigoffset1mask = (retrigoffset1 & 0x1FFFF); 
                                            
                                            if(debug_flag)printf("  retrigoffset1mask = %d,        ", retrigoffset1mask);
                                            if(debug_flag)printf("st0mask = %d,        ", st0mask);
                                            if(debug_flag)printf("  td0mask =  %d\n", td0mask); 
                                            
                                            
                                            if((event_delay== 0)  && (i == 0))
                                                {
                                                //don't cal 1st edge   get start offset delay from TDC regsiter 
                                                dutyfirstedge = td0mask  * bin;  
                                                } //if event delay
                                            
                                            else
                                                {
                                                if(st0mask > 0)
                                                    {
                                                    interval_data0 = ((td0mask - startoffset1mask)  + retrigoffset1mask)* bin;
                                                    result0  = ( (st0mask - 1) * (startTimer1mask + 1) * Tref);
                                                    edges = result0 + interval_data0;
                                                    if(debug_flag)printf("    st0 > 0 edges = %7.5f   " ,edges*1e9);
                                                    }  //if stomask >0
                                                else 
                                                    {
                                                    edges = ((td0mask - startoffset1mask) * bin);
                                                    if(debug_flag)printf("    st0 = 0 edges = %7.5f   " ,edges*1e9);
                                                    
                                                    } //else(st0mask < 0)
                                                
                                                if (! (i % 2) ) //if an even edge
                                                    {
                                                    if(mux_mode)
                                                        {
                                                        if ( i > 0) acam_idx = (( ( i + event_delay) / 2  )  %4  );
                                                        else acam_idx = 0;
                                                        if(mycal.TED160_offset[currentTMU][even_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                            dutyprevedge  = edges- mycal.TED160_offset[currentTMU][even_idx][acam_idx]; 
                                                        else dutyprevedge  = edges;
                                                        }
                                                    else     
                                                        {
                                                        if(mycal.TED_offset[currentTMU][even_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                            dutyprevedge  = edges - mycal.TED_offset[currentTMU][even_idx];
                                                        else dutyprevedge  = edges;
                                                        }
                                                    if(0 == i) dutyfirstedge = dutyprevedge;
                                                    }
                                                else  //else odd edge
                                                    {
                                                    if(mux_mode)
                                                        {
                                                        if ( i > 1 ) acam_idx = (((  ( i + event_delay)  - 1 )  /2  ) %4 );
                                                        else acam_idx = 0;
                                                        if(mycal.TED160_offset[currentTMU][odd_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                            dutycurrentedge  = edges - mycal.TED160_offset[currentTMU][odd_idx][acam_idx]; 
                                                        else dutycurrentedge  = edges;
                                                        if(debug_flag)printf("     dutycurrentedge(1) = %7.5f   " ,dutycurrentedge*1e9);
                                                        
                                                        }
                                                    else
                                                        {
                                                        if(mycal.TED_offset[currentTMU][odd_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx])
                                                            dutycurrentedge  = edges - mycal.TED_offset[currentTMU][odd_idx];
                                                        else dutycurrentedge  = edges;
                                                        if(debug_flag)printf("     dutycurrentedge(2) = %7.5f   " ,dutycurrentedge*1e9);
                                                        
                                                        
                                                        }//else not mux
                                                    if(debug_flag)printf("     dutyprevedge = %7.5f   " ,dutyprevedge*1e9);
                                                    dutyCycleSum  += (dutycurrentedge - dutyprevedge); 
                                                    if(debug_flag)printf("     dutyCycleSum = %7.5f   " ,dutyCycleSum*1e9);
                                                    }//else odd edge
                                                }//else
                                            if(debug_flag)printf(" edges = %7.5f " ,edges*1e9);   
                                            if(debug_flag)printf("        i = %d \n" ,i);
                                            ptr = ptr + 2;   
                                            } //(2 * periods + 1)
                                        dutyCycle = (dutyCycleSum*100)/(edges - dutyfirstedge) ;  //Thigh/Ttotal
                                        measurementsToStore[0] = dutyCycle;
                                        
                                        EVm_StoreTMUMeasResults(test_tchan, TR_NO_INT,measurementsToStore, 1); //we only capture one sample 
                                        
                                        
                                        if(debug_flag)printf(" dutyCycleSum = %7.5f " ,dutyCycleSum*1e9);
                                        if(debug_flag)printf("         dutyCycle = %7.5f \n" ,dutyCycle*1e9);   
                                        break;     //end dutycycle
                                        
          /////////////////FREQUENCY          
                                    case MSD_TMU_FREQUENCY_MEASURE:
                                                
                                        if(debug_flag)printf("Frequency measurement read on pin   \n          ");
                                        if(!measurementsToStore) measurementsToStore = new double[1];
                                        tuch0evcnt = tr_read_int(TPA_0, TUCH0EVCNT, ~tmu_chan, &errval);
                                        //if(debug_flag)printf("events skipped by FPGA  %d \n" ,tuch0evcnt);
                                        tuch0evcnt -= 1;
                                                
                                        st0 = tr_read_int(TPA_0, TUTDC1ST0,  ~tmu_chan, &errval);  //get time interval data
                                        td0 = tr_read_int(TPA_0, TUTDC1TD0,  ~tmu_chan, &errval);  //get time interval data
                                        
                                        td0mask = (td0 & 0x1FFFF);
                                        st0mask = (st0 & 0x3FFFFFF);
                                        if(debug_flag)printf("st0mask = %d,        ", st0mask);
                                        if(debug_flag)printf("  td0mask =  %d\n", td0mask); 
                                        
                                        if(event_delay== 0)
                                            {
                                            //don't cal 1st edge 
                                            firstedge = td0mask * bin;
                                            if(debug_flag) printf("shadow.System().GetTMUEventDelay() == 0       \n "); 
                                            
                                            }//f(shadow.System().GetTMUEventDelay() == 0)
                                        else //event delay
                                            {
                                            if(muxMode)
                                                {
                                                switch(event_delay % 4)  
                                                    {
                                                    case 0:
                                                        retrigoffset1mask = (retrigoffset0 & 0x1FFFF);
                                                        break;
                                                    case 1:
                                                        retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                        break;
                                                    case 2:
                                                        retrigoffset1mask = (retrigoffset2 & 0x1FFFF);
                                                        break;
                                                    case 3:
                                                        retrigoffset1mask = (retrigoffset3 & 0x1FFFF);
                                                        break;
                                                    default:
                                                        retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                        break;             
                                                    }//switch
                                                }//if mux mode
                                            else                                                                    
                                                retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                            
                                            if(debug_flag)printf(" first edge retrigoffset1mask = %d,       \n ", retrigoffset1mask);
                                            if(st0mask > 0)
                                                {
                                                interval_data0 = ((td0mask - startoffset1mask)  + retrigoffset1mask)* bin;
                                                result0  = ( (st0mask - 1) * (startTimer1mask + 1) * Tref);
                                                firstedge = result0 + interval_data0;
                                                } //if(st0mask > 0
                                            else 
                                                {
                                                firstedge = ( td0mask - startoffset1mask) * bin;
                                                if(debug_flag)printf("st0mask ! > 0 ");
                                                } //else (st0mask < 0)
                                            
                                            if(mux_mode)
                                                {
                                                acam_idx = ((  event_delay  )  %4  );
                                                if(mycal.TED160_offset[currentTMU][even_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                                    firstedge  = firstedge  - mycal.TED160_offset[currentTMU][even_idx][acam_idx]; 
                                                }
                                            else
                                                {
                                                if(mycal.TED_offset[currentTMU][even_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                                    firstedge  = firstedge  - mycal.TED_offset[currentTMU][even_idx];
                                                }
                                            
                                            } //else not first edge
                                        
                                        st1 = tr_read_int(TPA_0, TUTDC1ST1, ~tmu_chan, &errval);  //get time interval data
                                        td1 = tr_read_int(TPA_0, TUTDC1TD1, ~tmu_chan, &errval);  //get time interval data
                                        
                                        st1mask = (st1 & 0x3FFFFFF);   
                                        td1mask = (td1 & 0x1FFFF); 
                                        if(debug_flag)printf("st1mask = %d,        ", st1mask);
                                        if(debug_flag)printf("  td1mask =  %d\n", td1mask); 
                                        
                                        //read the retrigger offset for the tdc that made the second edge measurement
                                        if(muxMode)
                                            {
                                            switch(( ( eventscaptured[currentTMU] + event_delay) + 1 )  %4 )  
                                                {
                                                case 0:
                                                    retrigoffset1mask = (retrigoffset0 & 0x1FFFF);
                                                    break;
                                                case 1:
                                                    retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                    break;
                                                case 2:
                                                    retrigoffset1mask = (retrigoffset2 & 0x1FFFF);
                                                    break;
                                                case 3:
                                                    retrigoffset1mask = (retrigoffset3 & 0x1FFFF);
                                                    break;
                                                default:
                                                    retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                    break;            
                                                }//switch
                                            }//if mux mode
                                        else                                                                    
                                            retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                        
                                        if(debug_flag)printf("  retrigoffset1mask = %d,        \n", retrigoffset1mask);
                                        
                                        
                                        if(st1mask > 0)
                                            {
                                            interval_data1 = (( td1mask - startoffset1mask)   + retrigoffset1mask) * bin;
                                            result1  = ( (st1mask -1) * (startTimer1mask + 1) * Tref);
                                            lastedge = result1 + interval_data1;
                                            
                                            } //if(st1mask > 0)
                                        else 
                                            {
                                            if(debug_flag) printf("**********  st1mask is 0 \n");
                                            lastedge = ( td1mask - startoffset1mask) * bin;
                                            } //else 
                                        
                                        if(mux_mode)
                                            {
                                            acam_idx = ((  ( eventscaptured[currentTMU] + event_delay)  )  %4  );
                                            if(mycal.TED160_offset[currentTMU][even_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                                lastedge  = lastedge  - mycal.TED160_offset[currentTMU][even_idx][acam_idx]; 
                                            }
                                        else
                                            {
                                            if(mycal.TED_offset[currentTMU][even_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                                lastedge  = lastedge  - mycal.TED_offset[currentTMU][even_idx];
                                            }
                                        frequency = periods/(lastedge - firstedge);
                                        if(debug_flag)printf("  periods =  %d", periods);
                                        if(debug_flag)printf("  firstedge =  %7.3fns", firstedge*1e9);
                                        if(debug_flag)printf("  lastedge =  %7.3fns", lastedge*1e9);
                                        if(debug_flag)printf("  frequency =  %7.3f\n", frequency);
                                        
                                        measurementsToStore[0] = frequency;
                                        //measurementsToStore[0] = (frequency * shadow.System().GetTMUPrescaler());
                                        EVm_StoreTMUMeasResults(test_tchan, TR_NO_INT,measurementsToStore, 1);  //we only capture 1 sample
                                        
                                        
                                        break;   //break freq meas
                                        
               /////////////////PERIOD
                                    case MSD_TMU_PERIOD_MEASURE:
                                        if(debug_flag)printf("Period measurement read\n          ");
                                        if(!measurementsToStore) measurementsToStore = new double[1];
                                        tuch0evcnt = tr_read_int(TPA_0, TUCH0EVCNT, ~tmu_chan, &errval);
                                        //if(debug_flag)printf("events skipped by FPGA  %d \n" ,tuch0evcnt);
                                        tuch0evcnt -= 1;
                                        
                                        st0 = tr_read_int(TPA_0, TUTDC1ST0, ~tmu_chan, &errval);  //get time interval data
                                        td0 = tr_read_int(TPA_0, TUTDC1TD0, ~tmu_chan, &errval);  //get time interval data
                                        
                                        td0mask = (td0 & 0x1FFFF);
                                        st0mask = (st0 & 0x3FFFFFF);
                                        
                                        //FIX FOR CAL!!!!!!
                                        
                                        if(event_delay== 0)
                                            {
                                            //don't cal 1st edge
                                            //get start offset delay from TDC regsiter 
                                            //if ted cal                               //DONT CAL FIRST EDGE
                                            firstedge = td0mask  * bin;
                                            }//f(shadow.System().GetTMUEventDelay() == 0)
                                        else
                                            {
                                            if(muxMode)
                                                {
                                                switch((eventscaptured[currentTMU]+1) %4)  
                                                    {
                                                    case 0:
                                                        retrigoffset1mask = (retrigoffset0 & 0x1FFFF);
                                                        break;
                                                    case 1:
                                                        retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                        break;
                                                    case 2:
                                                        retrigoffset1mask = (retrigoffset2 & 0x1FFFF);
                                                        break;
                                                    case 3:
                                                        retrigoffset1mask = (retrigoffset3 & 0x1FFFF);
                                                        break;
                                                    default:
                                                        retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                        break;             
                                                    }//switch
                                                }//if mux mode
                                            else                                                                    
                                                retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                            
                                            if(st0mask > 0)
                                                {
                                                interval_data0 = ((td0mask - startoffset1mask)  + retrigoffset1mask)* bin;
                                                result0  = ( (st0mask - 1) * (startTimer1mask + 1) * Tref);
                                                firstedge = result0 + interval_data0;
                                                } //if(st0mask > 0
                                            else 
                                                {
                                                firstedge = ((td0mask - startoffset1mask) * bin);
                                                } //else
                                            
                                            
                                            if(mux_mode)
                                                {
                                                acam_idx = ((  event_delay  )  %4  );
                                                if(mycal.TED160_offset[currentTMU][even_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                                    firstedge  = firstedge  - mycal.TED160_offset[currentTMU][even_idx][acam_idx]; 
                                                }
                                            else
                                                {
                                                if(mycal.TED_offset[currentTMU][even_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                                    firstedge  = firstedge  - mycal.TED_offset[currentTMU][even_idx];
                                                }
                                            
                                            } //else not first edge
                                        
                                        st1 = tr_read_int(TPA_0, TUTDC1ST1, ~tmu_chan, &errval);  //get time interval data
                                        td1 = tr_read_int(TPA_0, TUTDC1TD1, ~tmu_chan, &errval);  //get time interval data
                                        
                                        st1mask = (st1 & 0x3FFFFFF);   
                                        td1mask = (td1 & 0x1FFFF);   
                                        
                                        //read the retrigger offset for the tdc that made the second edge measurement
                                        if(muxMode)
                                            {
                                            switch(eventscaptured[currentTMU]  %4)  
                                                {
                                                case 0:
                                                    retrigoffset1mask = (retrigoffset0 & 0x1FFFF);
                                                    break;
                                                case 1:
                                                    retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                    break;
                                                case 2:
                                                    retrigoffset1mask = (retrigoffset2 & 0x1FFFF);
                                                    break;
                                                case 3:
                                                    retrigoffset1mask = (retrigoffset3 & 0x1FFFF);
                                                    break;
                                                default:
                                                    retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                                    break;             
                                                }//switch
                                            }//if mux mode
                                        else                                                                    
                                            retrigoffset1mask = (retrigoffset1 & 0x1FFFF);
                                        
                                        if(st1mask > 0)
                                            {
                                            interval_data1 = ((td1mask - startoffset1mask)   + retrigoffset1mask)* bin;
                                            result1  = ( (st1mask - 1) * (startTimer1mask + 1) * Tref);
                                            lastedge = result1 + interval_data1;
                                            } //if(st1mask > 0)
                                        else 
                                            {
                                            lastedge = ((td1mask - startoffset1mask) * bin);
                                            } //else 
                                        
                                        if(mux_mode)
                                            {
                                            acam_idx = ((  ( eventscaptured[currentTMU] + event_delay)  )  %4  );
                                            if(mycal.TED160_offset[currentTMU][even_idx][acam_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                                lastedge  = lastedge  - mycal.TED160_offset[currentTMU][even_idx][acam_idx]; 
                                            }
                                        else
                                            {
                                            if(mycal.TED_offset[currentTMU][even_idx] < 100 /*!= TR_NO_FLOAT*/  && isDigitalPin[startPinIdx]) //always odd =  rising edge in acam
                                                lastedge  = lastedge  - mycal.TED_offset[currentTMU][even_idx];
                                            }
                                        
                                        period = ((lastedge - firstedge) / periods);
                                        
                                        //CALIBRATION   
                                        //Calibrated measurement = Raw Measurement + (DUT Length for Stop Input - 
                                        //DUT Length for Start Input) + (Cal Value for Stop Input - Cal Value for 
                                        //Start Input) 
                                        
                                        //measurementsToStore[0] = (period / shadow.System().GetTMUPrescaler());
                                        measurementsToStore[0] = period;
                                        EVm_StoreTMUMeasResults(test_tchan, TR_NO_INT,measurementsToStore, 1 ); //we only capture one sample
                                        
                                        //if(debug_flag)printf("periods avereged= %d   \n" ,tuch0evcnt); 
                                        
                                        break;   //break period meas
                                        
                                        
                                    default:
                                        //Calibrated measurement = Raw Measurement + (DUT Length for Stop Input - 
                                        //DUT Length for Start Input) + (Cal Value for Stop Input - Cal Value for 
                                        //Start Input)
                                        
                                        
                                        data = TR_NO_FLOAT;
                                        
                                        if(debug_flag)printf("GetMeasurementRmodeDouble\n          ");
                                        //**********************************************************
                                        //
                                        // Read burst functionality
                                        // 
                                        // *********************************************************
                                        
                                        if (BURST_READ_EVENTS < samples  && tmbdfx->FxTMUGoodForBurst(slot)) 
                                            {
                                            if(!isEmulating) sts = TMUDoBurstRead(currentTMU, burstPad, dataArray);
                                            if(debug_flag)printf("burst pad = %d \n", burstPad);
                                            burstread =true;
                                            }
                                        if(!measurementsToStore) measurementsToStore = new double[samples];
                                        for(int num_samples = 0; num_samples < samples; num_samples++)
                                            {   
                                            
                                            //for each site we need to get the next start pin
                                            
                                            MsdPinIterator stPinLoop( startpgid );
                                            startPin = stPinLoop.Start();
                                            stchan = startPin.GetTCResource( site );
                                            
                                            leg_res_type = mgr->GetLegacyResourceType(stchan);
                                            if ((leg_res_type == EVc_LogicPin) || (leg_res_type == EVc_HighSpeedPin))
                                            {
                                            	stchan =  startPin.GetTCNum(site);
                                            }

                                            if(meas_type == MSD_TMU_DELAY_MEASURE)
                                                {
                                                MsdPinIterator spPinLoop( stoppgid );
                                                EV_Pgid stopPin = spPinLoop.Start();
                                                spchan = stchan;  //swap these pins so the cal is on the correct pin 
                                                stchan = stopPin.GetTCResource( site );

                                                leg_res_type = mgr->GetLegacyResourceType(stchan);
                                                if ((leg_res_type == EVc_LogicPin) || (leg_res_type == EVc_HighSpeedPin))
                                                {
                                                	stchan =  stopPin.GetTCNum(site);
                                                }

                                                //EV_Pgid startpgid(shadow.System().GetTMUTestPins());
                                                //Start is defined above to be the test pin and in a delay measurement this is Stop
                                                
                                                }
                                            else
                                                {
                                                spchan = stchan;
                                                }
                                            if(debug_flag) printf("stchan = %d \n", stchan);
                                            if(debug_flag) printf("spchan = %d \n", spchan);
                                            
                                            TMUEdgeMode  stedgemode;
                                            TMUEdgeMode  spedgemode;
                                            if(stcmp == MSD_TMU_CMPHI_INPUT)
                                                { 
                                                if( stedge == MSD_TMU_RISING_EDGE)
                                                    stedgemode = TMUEdgeMode_VOHr;
                                                else
                                                    stedgemode = TMUEdgeMode_VOHf;
                                                }
                                            else
                                                {
                                                if( stedge == MSD_TMU_RISING_EDGE)
                                                    stedgemode = TMUEdgeMode_VOLr;
                                                else
                                                    stedgemode = TMUEdgeMode_VOLf;
                                                }
                                            if(spcmp == MSD_TMU_CMPHI_INPUT)
                                                { 
                                                if( spedge == MSD_TMU_RISING_EDGE)
                                                    spedgemode =TMUEdgeMode_VOHr;
                                                else
                                                    spedgemode = TMUEdgeMode_VOHf;
                                                }
                                            else
                                                {
                                                if( spedge == MSD_TMU_RISING_EDGE)
                                                    spedgemode = TMUEdgeMode_VOLr;
                                                else
                                                    spedgemode = TMUEdgeMode_VOLf;
                                                }           
                                            
                                            if(debug_flag)  printf("\nMASTER %d performing read\n", currentTMU);
                                            data = GetMeasurementRmodeDouble(&sts, tmu_chan, burstread , num_samples, dataArray);     
                                            if(debug_flag) printf("data in read function %7.8f\n",data*1e9);          
                                            
                                            MSD_TMU_DIGITAL_DIRECTION start_dir = shadow.System().GetTMUStartDir();
                                            MSD_TMU_DIGITAL_DIRECTION stop_dir = shadow.System().GetTMUStopDir();
                                            double start_length = 0.0;
                                            double stop_length = 0.0;    

                                            if(IsDigitalPin(stchan)) start_length = loadBoardLengths[stchan];
                                            if(IsDigitalPin(spchan))  stop_length = loadBoardLengths[spchan];

                                            
                                            if( MSD_TMU_DELAY_MEASURE == meas_type )
                                                {
                                                if (IsDigitalPin(stchan) && (TR_NO_FLOAT != start_length || MSD_TMU_DIGITAL_DRIVE != start_dir))
                                                    DutStartLength = start_length;
                                                else DutStartLength = 0; 
                                                
                                                if (IsDigitalPin(spchan) && (TR_NO_FLOAT != stop_length || MSD_TMU_DIGITAL_DRIVE != stop_dir))
                                                    DutStopLength = stop_length;
                                                else DutStopLength = 0;
                                                
                                                if(debug_flag)
                                                    {
                                                    printf("DutStartLength = %7.8f\n",DutStartLength*1e9);
                                                    printf("DutStopLength = %7.8f\n", DutStopLength*1e9);
                                                    }
                                                
                                                }//if meas_type == delay                                 
                                            
                                            
                                            if(mycal.digital_input[currentTMU][TMUInput_Start][stedgemode][stchan] != TR_NO_FLOAT  && IsDigitalPin(stchan))
                                                {
                                                startCal = mycal.digital_input[currentTMU][TMUInput_Start][stedgemode][stchan] ;
                                                if(debug_flag)printf("startcal [%d] [%d] [%d] [%d] = %7.8fns \n ", currentTMU, TMUInput_Start, stedgemode, stchan, startCal*1e9);                                          
                                                }
                                            else
                                                {
                                                if(debug_flag)printf("no start cal data \n");
                                                startCal = 0;                                              
                                                }
                                            
                                            
                                            if(mycal.digital_input[currentTMU][TMUInput_Stop][spedgemode][spchan] != TR_NO_FLOAT && IsDigitalPin(spchan))
                                                {
                                                stopCal = mycal.digital_input[currentTMU][TMUInput_Stop][spedgemode][spchan] ;
                                                if(debug_flag)printf("stopcal [%d] [%d] [%d] [%d] = %7.8fns \n ", currentTMU, TMUInput_Stop, spedgemode, spchan, stopCal*1e9);                                              
                                                
                                                }
                                            else
                                                {
                                                if(debug_flag)printf("no stop cal data \n");
                                                stopCal = 0;
                                                if(debug_flag)printf("stopcal [%d] [%d] [%d] [%d] = %7.8fns \n ", currentTMU, TMUInput_Stop, spedgemode, spchan, stopCal*1e9);                                        
                                                }
                                            
                                            
                                        
                                            measurementsToStore[num_samples] =  data  + (DutStopLength - DutStartLength) + (stopCal - startCal);
                                            if ( EVm_IsTMUChan(test_tchan) ) 
                                                {
                                                shadow.Tmu(chanIndex).SetMeasurementResult(measurementsToStore[num_samples]); 
                                                } 
                                            else
                                                shadow.Channel(chanIndex).SetTMUMeasurement(measurementsToStore[num_samples]);  
                                            
                                            if(debug_flag)printf("data [%d] [%d] = %7.8fns\n", pin_index, site, (data)*1e9);
                                            if(debug_flag)printf("measurements [%d] [%d] = %7.8fns\n", num_samples, site, (measurementsToStore[num_samples])*1e9);
                                            }//samples loop
                                        
                                        
                                        
                                        //store the results, min, max, mean and stddev data in the shadow
                                        if( MSD_TMU_DELAY_MEASURE == meas_type )
                                            EVm_StoreTMUMeasResults(spchan, stchan,measurementsToStore, samples ); //we can capture many samples
                                        else   
                                            EVm_StoreTMUMeasResults(stchan, TR_NO_INT,measurementsToStore, samples ); 
                                        
                                        break;
                                        
                                    }//switch measure type
                                }//else no timeout
                            
                            
                            }  //if test tchan
                        
                        }  //NUM_FX1TMUS
                    
                    }  //siteloop
                
                pin_index++;    
                }//pinloop
            
            break;  //break input type is pin input
            
        case MSD_TMU_REFCLK0_INPUT:
            //do something
            
            time_meas = GetMeasurementRmodeDouble(&sts, pgid, false, 1, dataArray);
            //data = GetMeasurementRmodeDouble(&sts, tmu_chan, burstread , num_samples);
            
            
            //CALIBRATION   
            //Calibrated measurement = Raw Measurement + (DUT Length for Stop Input - 
            //DUT Length for Start Input) + (Cal Value for Stop Input - Cal Value for 
            //Start Input) 
            
            if(debug_flag)
                {
                
                for (int i = 0 ; i < 17; i++) 
                    {
                    
                    if(debug_flag)printf("measurements = %7.3fns \n", time_meas*1e9);
                    }
                }
            
            break; //case MSD_TMU_REFCLK0_INPUT
            
        case MSD_TMU_BACKPLANE_INPUT:
            break;
            
        } //switch input type
    
    if(dataArray) 
        {
        delete [] dataArray; //used for burst reads
        dataArray = NULL;
        }
    if(measurementsToStore) 
        {
        delete [] measurementsToStore; 
        measurementsToStore = NULL;
        }
    
    return sts;
    
    }//end meas function

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////


/************************************************************
 * This function gets the raw data from the TDC chip  
 * Single shot measurements use the R mode of the TDC chip
 * Delay, PW, Rise, and Fall Measurements are Single Shot 
* Measurements
************************************************************/

double  GetMeasurementRmodeDouble(MSD_STATUS* sts,  const EV_Pgid& pin, bool burstRead, int sampleIdx, ULONG* dataArray)
  {
      FXInstrumentShadow& shadow = fx_inst_shadow();
      bool                debug_flag  =   shadow.System().GetTMUDebugFlag();
      int32               start1, stop1, start2, stop2, cnt;
      int32               validst1, validst2, validsp1, validsp2;      
      double               start1_time, stop1_time, start2_time, stop2_time, stop2_time_cal;
      ev_SiteInfo         sites( MSDGetSiteInfo(MSD_ACTIVE_SITES) );
      ev_SiteIterator     sIter( sites );
      int                 site = sIter.Start ();
      int                 errval;
      double               Tref;
      int                 refclkdiv_val;
      int32               hsdiv;
      int32               startoffset1mask;
      int32               startTimer1mask;
      double               bin;
      bool                isEmulating = FALSE;
    
      isEmulating = StiIDriver::IsEmulating(); //check to see if we are in a simulator
      
      //Constants for caluclating measurement this is set in the TCD_setup
      Tref              = TDC_TREF;  //set by 40Mhz clk
      refclkdiv_val     = TDC_REF_CLK_DIV; // 2^(int(refclkdiv));
      hsdiv             = shadow.System().GetTMUResolution(); //TDC_RESOLUTION; // 87 ps;    //hsdiv is set in TDC Addr 7 bits 7:0
      startoffset1mask  = TDC_START_OFFSET; //(startoffset1 & 0x3FFFF); //start offset
      startTimer1mask   = shadow.System().GetTMUInternalStart(); //(startTimer1 & 0xFF); //get start timer 
      bin = (Tref * (refclkdiv_val)/((double)216*hsdiv*3));  //removed /3 for i mode bin 
      //
      //                   refclkdiv
      //         Tref X 2^               1
      //  BIN = --------------------- X --- 
      //         216 X hsdiv             3
      //
      //

      startoffset1mask = TDC_START_OFFSET; //(startoffset1 & 0x3FFFF);

      int32 raw2, raw4, count2;;       
      double time_meas;
 
        
      int dataArryIdx = sampleIdx * 3;
      if(burstRead)
          {
          raw2   = dataArray[dataArryIdx    ];
          raw4   = dataArray[dataArryIdx + 1];  
          count2 = dataArray[dataArryIdx + 2];     
          }
      else
          {
          int pinVal = ~static_cast<int>(pin);
          raw2   = tr_read_int(TPA_0, TUTDC0SP, pinVal, &errval);   
          raw4   = tr_read_int(TPA_0, TUTDC1SP, pinVal, &errval);
          count2 = tr_read_int(TPA_0, TUTDC01CNT, pinVal, &errval);
          }
      
      if(debug_flag)
          {
          printf("raw2 = %x\n",raw2);    
          printf("raw4 = %x\n",raw4); 
          printf("count2 = %x\n",count2); 
          }
      
      stop1 = (raw2  & 0x7FFFFF);
      validsp1 = ( raw2 & 0x80000000);
      if(!validsp1 && !isEmulating)
          TraceError ("Data read from TDC is not valid (GetRmodeMeasurements) <TUTDC0SP>");
      stop2 = (raw4  & 0x7FFFFF);
      validsp2 = ( raw4 & 0x80000000);
      if(!validsp2 && !isEmulating)
          TraceError ("Data read from TDC is not valid (GetRmodeMeasurements) <TUTDC1SP>");     
      
      //out of range check  
      if((count2 >= 0x3FFFFFF) && !isEmulating)
          TraceError ("Data read from TDC is not valid (GetRmodeMeasurements) <TUTDC01CNT>");     
      
      
      stop1_time = ((stop1 * bin) - (startoffset1mask * 3 * bin));
      double result = stop1_time;// - start1_time;
      stop2_time = ((stop2 * bin) - (startoffset1mask * 3 * bin));      
      double result2 = stop2_time; //- start2_time;
      
      double fpga_time;
      
      int32 time_bit;
      
      cnt = (count2  & 0x1FFFFFF);
      
      time_bit = (count2 & 0x2000000);    
      
      if (time_bit == 0x2000000){  fpga_time = -(cnt*(Tref)); }
      else 
          fpga_time = cnt*(Tref); 
      
      if(debug_flag)time_meas = (result+fpga_time)-result2;
      time_meas =  (fpga_time + result) - result2;
      
      //(*measurement)[i] = clk_count*TMU_TREF  + real_stop_time - real_start_time;
      if(debug_flag)
          {
          printf("      result = %7.3fns \n", result*1e9);
          printf("      result2 = %7.3fns \n", result2*1e9);
          printf("fpga_time = %7.3fns\n",fpga_time); 
          printf("time_meas inside GetRmode  = %7.8f\n",time_meas*1e9);
          }
      
      *sts = MSD_OK;
      
      return time_meas;
  }

MSD_STATUS  EVm_StoreTMUMeasResults(int chan, int refchan, double *measResult, int samples)
    {
    
    double min = measResult[0], max = measResult[0],  stddev = 0., avg= 0., sum = 0.;
    if(samples > 1)
        {
        int sample_loop;
        for(sample_loop = 0; sample_loop < samples; sample_loop++)
            {
            sum = sum + measResult[sample_loop];
            if(measResult[sample_loop] > max);
            max = measResult[sample_loop];
            if(measResult[sample_loop] < min);
            min = measResult[sample_loop];                
            }
        avg =   sum/samples;
        
        for(sample_loop = 0; sample_loop < samples; sample_loop++)
            {
            stddev += std::pow((measResult[sample_loop] - avg), 2);
            stddev /= samples;
            stddev  = sqrt(stddev);
            
            }      
        }   
    else
        {
        min    =  measResult[0];       
        max    =  measResult[0];       
        stddev =  measResult[0];
        avg    =  measResult[0];       
        
        }
    
    if(EVm_IsTMUSignal(chan)) //chan is a direct channel look in FxTmuShadow
        {
        FXInstrumentShadow& shadow = fx_inst_shadow();  
        int chanIndex = MakeChannelIndex (chan);      
        shadow.Tmu(chanIndex).SetMeasurementResult((double)measResult[samples - 1 ] ); 
        shadow.Tmu(chanIndex).SetMeasurementResultData(min, max,  stddev, avg);    
        
        
        }
    else  //chan is a digital channel look in FXChannelShadow
        {
        FXInstrumentShadow& shadow = fx_inst_shadow();
        shadow.Channel(chan).SetTMUMeasurement((double)measResult[samples - 1 ]);
        shadow.Channel(chan).SetMeasurementResultData(min, max,  stddev, avg); 
        
        
        
        } 
    return MSD_OK;      
    }



// This is used to set the test pin without calling a larger function.

MSD_STATUS EVm_SetTMUTestPin(const EV_Pgid& test_pins)
    {
    if(test_pins.Valid() && IsValidTmuPin(test_pins))
        {
        CopyPgidToPersistent(test_pins, MSD_TMU_TEST_PIN);
        }
    else 
        {
        TraceError ("Invalid pin EVm_SetTMUTestPin");
        return MSD_BAD_PARAM;
        }
    return MSD_OK;
    }

// This is used to set the reference pin without calling a larger function.

MSD_STATUS EVm_SetTMURefPin(const EV_Pgid& ref_pins)
    {
    if(ref_pins.Valid() && IsValidTmuPin(ref_pins))
        {
        CopyPgidToPersistent(ref_pins, MSD_TMU_REFERENCE_PIN);
        }
    else 
        {
        TraceError ("Invalid pin EVm_SetTMURefPin");
        return MSD_BAD_PARAM;
        }
    return MSD_OK;
    }

// This is used to set the arm pin without calling a larger function.

MSD_STATUS EVm_SetTMUArmPin(const EV_Pgid& arm_pins)
    {
    if(arm_pins.Valid() && IsValidTmuPin(arm_pins))
        {
        CopyPgidToPersistent(arm_pins, MSD_TMU_ARM_PIN);
        }
    else 
        {
        TraceError ("Invalid pin EVm_SetTMUArmPin");
        return MSD_BAD_PARAM;
        }
    return MSD_OK;
    }


// This API is used to set the runtime definition of the TMU direct channels

MSD_STATUS EVm_SetTMUResourceID(int chan)
    {

    vFXTMU1_A    = chan;
    vFXTMU1_B    = chan + 1;
    vFXTMU1_TRIG = chan + 2;
    vFXTMU2_A    = chan + 3;
    vFXTMU2_B    = chan + 4;
    vFXTMU2_TRIG = chan + 5;
    vFXTMU3_A    = chan + 6;
    vFXTMU3_B    = chan + 7;
    vFXTMU3_TRIG = chan + 8;
    vFXTMU4_A    = chan + 9;
    vFXTMU4_B    = chan + 10;
    vFXTMU4_TRIG = chan + 11;

    return MSD_OK;
    }
