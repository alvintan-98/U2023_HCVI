////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2007 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  TmbdScopeControl.cxx
//
// Purpose: Library functions TmbdFx bench testing
//
// Functions in this file can be called from all other .cxx files
// which are in the same ".evso" (i.e. listed in the same .tmk file).
//
// This avoids duplicate copies of the functions in every .cxx file.
// This is intended to reduce maintenance and avoid errors, caused by
// changing one copy of the function and forgetting another.
//
// History:
//
////////////////////////////////////////////////////////////////////////////////////

#include "TmbdScopeControl.hxx"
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
#include "TmbdScopeControl.mid"

#include "ScopeControl.h"

#ifndef GPIB_HXX
#endif
#define GPIB_LENGTH             255
#define GPIB_OSCI                25
#define DELAY                     5

//------------------------------------------------------------------------------

////////////////////////////////////////////////////////////////////////////////
//Gpib Writes with Address
//////////////////////////////////////////////////////////////////////////////


    boolean EVc_InstrumentWriteGpib(int GpibAdr, const char* command, int bytes, int eoi_end)
    {
    eVt_gpib*  Gpib;
    Gpib = new eVt_gpib (eV_gpib_ph_bus , GpibAdr);
    int status = 0;
    Gpib->talk(GpibAdr, command, bytes, eoi_end);
    EVt_delay(0.2,"Wait for Gpib", __FILE__, __LINE__);
    delete Gpib;
    return status;
    }

////////////////////////////////////////////////////////////////////////////////
//Gpib Read with Address
//////////////////////////////////////////////////////////////////////////////
    boolean EVc_InstrumentReadGpib(int GpibAdr, char* data, int& data_len, int max_data_len, int eoi_end)
    {
    eVt_gpib*  Gpib;
    int status = 0;
    Gpib = new eVt_gpib (eV_gpib_ph_bus , GpibAdr);
    Gpib ->listen(GpibAdr, data, data_len, max_data_len = 0, eoi_end = FALSE);
    EVt_delay(0.2,"Wait for Gpib", __FILE__, __LINE__);
    delete Gpib;
    return status;
    }

////////////////////////////////////////////////////////////////////////////////
//CHannel 1 Setup
//////////////////////////////////////////////////////////////////////////////
    boolean EVc_Channel1_Osc (int GpibAdr)
    {
        int status = 0;
        EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH1 ON", 0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH1:SCALE 500.0E-3",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "HORIZONTAL:MAIN:SCALE 10E-9",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH1:POSITION 1.0E0",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH1:OFFSET 0.0",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH1:COUPLING DC",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH1:BANDWIDTH FULL",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH1:IMPEDANCE FIFty",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH1:PROBE 1.0E0",0,FALSE);
        return status;
    }

////////////////////////////////////////////////////////////////////////////////
//CHannel 2 Setup
//////////////////////////////////////////////////////////////////////////////
    boolean EVc_Channel2_Osc (int GpibAdr)
    {
        int status = 0;
        EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH2 ON", 0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH2:SCALE 500.0E-3",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH2:POSITION -1.0E0",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH2:OFFSET 0.0",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH2:COUPLING DC",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH2:BANDWIDTH FULL",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH2:IMPEDANCE FIFty",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH2:PROBE 1.0E0",0,FALSE);
     //   EVt_delay(2.0,"Wait for Gpib", __FILE__, __LINE__);
        return status;
    }

////////////////////////////////////////////////////////////////////////////////
//CHannel 3 Setup
//////////////////////////////////////////////////////////////////////////////
    boolean EVc_Channel3_Osc (int GpibAdr)
    {
        int status = 0;
        EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH3 ON", 0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH3:SCALE 500.0E-3",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH3:POSITION -3.0E0",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH3:OFFSET 0.0",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH3:COUPLING DC",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH3:BANDWIDTH FULL",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH3:IMPEDANCE FIFty",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH3:PROBE 1.0E0",0,FALSE);
        return status;
    }

////////////////////////////////////////////////////////////////////////////////
//CHannel 4 Setup
//////////////////////////////////////////////////////////////////////////////
    boolean EVc_Channel4_Osc (int GpibAdr)
    {
        int status = 0;
        EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH4 ON", 0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH4:SCALE 500.0E-3",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH4:POSITION -4.0E0",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH4:OFFSET 0.0",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH4:COUPLING DC",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH4:BANDWIDTH FULL",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH4:IMPEDANCE FIFty",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "CH4:PROBE 1.0E0",0,FALSE);
        return status;
    }

////////////////////////////////////////////////////////////////////////////////
//Init Osciloscpe
//////////////////////////////////////////////////////////////////////////////
    int EVc_Init_Osci(int GpibAdr)
    {
        int status =0;
        EVc_InstrumentWriteGpib(GpibAdr,"FACTORY",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr,"CLEARMENU",0,FALSE);
        EVc_Channel1_Osc (GpibAdr);
        EVc_Channel2_Osc (GpibAdr);
        EVc_Channel3_Osc (GpibAdr);
        EVc_Channel4_Osc (GpibAdr);
        return (status);
    }

////////////////////////////////////////////////////////////////////////////////
//Using Channel 3 For Trigger
//////////////////////////////////////////////////////////////////////////////
    int EVc_Trigger_Channel (int GpibAdr)
    {
        int status = 0;

        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:REFLEVEL:PERCENT:HIGH 95",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:REFLEVEL:PERCENT:LOW 5",0);
        EVc_InstrumentWriteGpib(GpibAdr,"HORIZONTAL:DELAY:STATE ON",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr,"HORIZONTAL:DELAY:STATE 0.0",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr,"TRIGger:A:EDGe:SOUrce CH3",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr,"TRIGger:A:EDGe:SLOPe RISe",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr,"TRIGger:A:EDGe:COUPLing DC",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr,"TRIGger:A:LEVel 650.0E-3",0,FALSE);
        return status;
    }


////////////////////////////////////////////////////////////////////////////////
// Channel 1 For Frequency Measurement
//////////////////////////////////////////////////////////////////////////////
    float EVc_Ch1_Freq_Osc (int GpibAdr)
    {
        int status = 0;
        char volts[15];
        float Freq1 = 0.0;
        int xx = 14;
        memset(volts,0,sizeof(volts));

        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:SOURCE1 CH1",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:TYPE FREQUENCY",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:STATE ON",0);
        EVc_InstrumentWriteGpib(GpibAdr,"HEADER OFF",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:DATA?",0);
        EVc_InstrumentReadGpib(GpibAdr,volts,xx);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:VALUE?",0);
        EVc_InstrumentReadGpib(GpibAdr,volts,xx);
        EVc_InstrumentWriteGpib(GpibAdr,"UNLOCK ALL",0);
        sscanf(volts, "%f", &Freq1);
        return (Freq1);
    }

////////////////////////////////////////////////////////////////////////////////
// Channel 1 For Period Measurement
//////////////////////////////////////////////////////////////////////////////
        float EVc_Ch1_Period_Osc (int GpibAdr)
        {
            int status = 0;
            char volts[15];
            float Period1 = 0.0;
            int xx = 14;
            memset(volts,0,sizeof(volts));

            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:SOURCE1 CH1",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:TYPE PERIOD",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:STATE ON",0);
            EVc_InstrumentWriteGpib(GpibAdr,"HEADER OFF",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:DATA?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:VALUE?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"UNLOCK ALL",0);
            sscanf(volts, "%f", &Period1);
            return (Period1);
        }

////////////////////////////////////////////////////////////////////////////////
// Channel 1 For Positive Width Measurement
//////////////////////////////////////////////////////////////////////////////
    float EVc_Ch1_PosWidth_Osc (int GpibAdr)
    {
        int status = 0;
        char volts[15];
        float PWidth1 = 0.0;
        int xx = 14;
        memset(volts,0,sizeof(volts));

        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:SOURCE1 CH1",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:TYPE PWIDTH",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:STATE ON",0);
        EVc_InstrumentWriteGpib(GpibAdr,"HEADER OFF",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:DATA?",0);
        EVc_InstrumentReadGpib(GpibAdr,volts,xx);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:VALUE?",0);
        EVc_InstrumentReadGpib(GpibAdr,volts,xx);
        EVc_InstrumentWriteGpib(GpibAdr,"UNLOCK ALL",0);
        sscanf(volts, "%f", &PWidth1);
        return (PWidth1);
    }


////////////////////////////////////////////////////////////////////////////////
// Channel 1 For RiseTime Measurement
//////////////////////////////////////////////////////////////////////////////
        float EVc_Ch1_RiseTime_Osc (int GpibAdr)
        {
            int status = 0;
            char volts[15];
            float RiseTime1 = 0.0;
            int xx = 14;
            memset(volts,0,sizeof(volts));
            EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH2 OFF", 0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH3 OFF", 0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH4 OFF", 0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "CH1:SCALE 200.0E-3",0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "HORIZONTAL:MAIN:SCALE 2.0E-9",0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "CH1:POSITION -3.0E0",0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "TRIGger:A:EDGe:SOUrce CH1",0,FALSE);

            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:SOURCE1 CH1",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:TYPE RISE",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:STATE ON",0);
            EVc_InstrumentWriteGpib(GpibAdr,"HEADER OFF",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:DATA?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:VALUE?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"UNLOCK ALL",0);
            sscanf(volts, "%f", &RiseTime1);

            return (RiseTime1);
        }


////////////////////////////////////////////////////////////////////////////////
// Channel 1 For FallTime Measurement
//////////////////////////////////////////////////////////////////////////////
        float EVc_Ch1_FallTime_Osc (int GpibAdr)
        {
            int status = 0;
            char volts[15];
            float FallTime1 = 0.0;
            int xx = 14;
            memset(volts,0,sizeof(volts));

            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:SOURCE1 CH1",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:TYPE FALL",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:STATE ON",0);
            EVc_InstrumentWriteGpib(GpibAdr,"HEADER OFF",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:DATA?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS1:VALUE?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"UNLOCK ALL",0);
            sscanf(volts, "%f", &FallTime1);

            EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH2 ON", 0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH3 ON", 0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH4 ON", 0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "CH1:SCALE 500.0E-3",0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "HORIZONTAL:MAIN:SCALE 10.0E-9",0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "CH1:POSITION 1.0E0",0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr,"TRIGger:A:EDGe:SOUrce CH3",0,FALSE);
            return (FallTime1);
        }

////////////////////////////////////////////////////////////////////////////////
// Channel 2 For Frequency Measurement
//////////////////////////////////////////////////////////////////////////////
    float EVc_Ch2_Freq_Osc (int GpibAdr)
    {
        int status = 0;
        char volts[15];
        float Freq2 = 0.0;
        int xx = 14;
        memset(volts,0,sizeof(volts));

        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:SOURCE1 CH2",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:TYPE FREQUENCY",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:STATE ON",0);
        EVc_InstrumentWriteGpib(GpibAdr,"HEADER OFF",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:DATA?",0);
        EVc_InstrumentReadGpib(GpibAdr,volts,xx);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:VALUE?",0);
        EVc_InstrumentReadGpib(GpibAdr,volts,xx);
        EVc_InstrumentWriteGpib(GpibAdr,"UNLOCK ALL",0);
        sscanf(volts, "%f", &Freq2);
        return (Freq2);
    }

////////////////////////////////////////////////////////////////////////////////
// Channel 2 For Period Measurement
//////////////////////////////////////////////////////////////////////////////
        float EVc_Ch2_Period_Osc (int GpibAdr)
        {
            int status = 0;
            char volts[15];
            float Period2 = 0.0;
            int xx = 14;
            memset(volts,0,sizeof(volts));

            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:SOURCE1 CH2",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:TYPE PERIOD",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:STATE ON",0);
            EVc_InstrumentWriteGpib(GpibAdr,"HEADER OFF",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:DATA?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:VALUE?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"UNLOCK ALL",0);
            sscanf(volts, "%f", &Period2);
            return (Period2);
        }

////////////////////////////////////////////////////////////////////////////////
// Channel 2 For Positive Width Measurement
//////////////////////////////////////////////////////////////////////////////
    float EVc_Ch2_PosWidth_Osc (int GpibAdr)
    {
        int status = 0;
        char volts[15];
        float PWidth2 = 0.0;
        int xx = 14;
        memset(volts,0,sizeof(volts));

        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:SOURCE1 CH2",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:TYPE PWIDTH",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:STATE ON",0);
        EVc_InstrumentWriteGpib(GpibAdr,"HEADER OFF",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:DATA?",0);
        EVc_InstrumentReadGpib(GpibAdr,volts,xx);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:VALUE?",0);
        EVc_InstrumentReadGpib(GpibAdr,volts,xx);
        EVc_InstrumentWriteGpib(GpibAdr,"UNLOCK ALL",0);
        sscanf(volts, "%f", &PWidth2);
        return (PWidth2);
    }


////////////////////////////////////////////////////////////////////////////////
// Channel 1 For RiseTime Measurement
//////////////////////////////////////////////////////////////////////////////
        float EVc_Ch2_RiseTime_Osc (int GpibAdr)
        {
            int status = 0;
            char volts[15];
            float RiseTime2 = 0.0;
            int xx = 14;
            memset(volts,0,sizeof(volts));
            EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH1 OFF", 0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH3 OFF", 0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH4 OFF", 0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "CH2:SCALE 200.0E-3",0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "HORIZONTAL:MAIN:SCALE 2.0E-9",0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "CH2:POSITION -3.0E0",0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr,"TRIGger:A:EDGe:SOUrce CH2",0,FALSE);

            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:SOURCE1 CH2",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:TYPE RISE",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:STATE ON",0);
            EVc_InstrumentWriteGpib(GpibAdr,"HEADER OFF",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:DATA?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:VALUE?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"UNLOCK ALL",0);
            sscanf(volts, "%f", &RiseTime2);
            return (RiseTime2);
        }


////////////////////////////////////////////////////////////////////////////////
// Channel 1 For FallTime Measurement
//////////////////////////////////////////////////////////////////////////////
        float EVc_Ch2_FallTime_Osc (int GpibAdr)
        {
            int status = 0;
            char volts[15];
            float FallTime2 = 0.0;
            int xx = 14;
            memset(volts,0,sizeof(volts));

            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:SOURCE1 CH2",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:TYPE FALL",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:STATE ON",0);
            EVc_InstrumentWriteGpib(GpibAdr,"HEADER OFF",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:DATA?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:VALUE?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"UNLOCK ALL",0);
            sscanf(volts, "%f", &FallTime2);

            EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH1 ON", 0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH3 ON", 0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH4 ON", 0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "CH2:SCALE 500.0E-3",0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "HORIZONTAL:MAIN:SCALE 10.0E-9",0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "CH2:POSITION -1.0E0",0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr,"TRIGger:A:EDGe:SOUrce CH3",0,FALSE);
            return (FallTime2);
        }

////////////////////////////////////////////////////////////////////////////////
// Channel 3 For Frequency Measurement
//////////////////////////////////////////////////////////////////////////////
    float EVc_Ch3_Freq_Osc (int GpibAdr)
    {
        int status = 0;
        char volts[15];
        float Freq3 = 0.0;
        int xx = 14;
        memset(volts,0,sizeof(volts));

        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:SOURCE1 CH3",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:TYPE FREQUENCY",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:STATE ON",0);
        EVc_InstrumentWriteGpib(GpibAdr,"HEADER OFF",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:DATA?",0);
        EVc_InstrumentReadGpib(GpibAdr,volts,xx);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:VALUE?",0);
        EVc_InstrumentReadGpib(GpibAdr,volts,xx);
        EVc_InstrumentWriteGpib(GpibAdr,"UNLOCK ALL",0);
        sscanf(volts, "%f", &Freq3);
        return (Freq3);
    }

////////////////////////////////////////////////////////////////////////////////
// Channel 3 For Period Measurement
//////////////////////////////////////////////////////////////////////////////
        float EVc_Ch3_Period_Osc (int GpibAdr)
        {
            int status = 0;
            char volts[15];
            float Period3 = 0.0;
            int xx = 14;
            memset(volts,0,sizeof(volts));

            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:SOURCE1 CH3",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:TYPE PERIOD",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:STATE ON",0);
            EVc_InstrumentWriteGpib(GpibAdr,"HEADER OFF",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:DATA?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:VALUE?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"UNLOCK ALL",0);
            sscanf(volts, "%f", &Period3);
            return (Period3);
        }

////////////////////////////////////////////////////////////////////////////////
// Channel 3 For Positive Width Measurement
//////////////////////////////////////////////////////////////////////////////
    float EVc_Ch3_PosWidth_Osc (int GpibAdr)
    {
        int status = 0;
        char volts[15];
        float PWidth3 = 0.0;
        int xx = 14;
        memset(volts,0,sizeof(volts));

        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:SOURCE1 CH3",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:TYPE PWIDTH",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:STATE ON",0);
        EVc_InstrumentWriteGpib(GpibAdr,"HEADER OFF",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:DATA?",0);
        EVc_InstrumentReadGpib(GpibAdr,volts,xx);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:VALUE?",0);
        EVc_InstrumentReadGpib(GpibAdr,volts,xx);
        EVc_InstrumentWriteGpib(GpibAdr,"UNLOCK ALL",0);
        sscanf(volts, "%f", &PWidth3);
        return (PWidth3);
    }


////////////////////////////////////////////////////////////////////////////////
// Channel 3 For RiseTime Measurement
//////////////////////////////////////////////////////////////////////////////
        float EVc_Ch3_RiseTime_Osc (int GpibAdr)
        {
            int status = 0;
            char volts[15];
            float RiseTime3 = 0.0;
            int xx = 14;
            memset(volts,0,sizeof(volts));

            EVc_InstrumentWriteGpib(GpibAdr,"HORIZONTAL:DELAY:STATE OFF",0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH1 OFF", 0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH2 OFF", 0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH4 OFF", 0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "CH3:SCALE 200.0E-3",0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "HORIZONTAL:MAIN:SCALE 4.0E-9",0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:SOURCE1 CH3",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:TYPE RISE",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:STATE ON",0);
            EVc_InstrumentWriteGpib(GpibAdr,"HEADER OFF",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:DATA?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:VALUE?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"UNLOCK ALL",0);
            sscanf(volts, "%f", &RiseTime3);
            return (RiseTime3);
        }


////////////////////////////////////////////////////////////////////////////////
// Channel 3 For FallTime Measurement
//////////////////////////////////////////////////////////////////////////////
        float EVc_Ch3_FallTime_Osc (int GpibAdr)
        {
            int status = 0;
            char volts[15];
            float FallTime3 = 0.0;
            int xx = 14;
            memset(volts,0,sizeof(volts));

            EVc_InstrumentWriteGpib(GpibAdr,"HORIZONTAL:DELAY:STATE ON",0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:SOURCE1 CH3",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:TYPE FALL",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:STATE ON",0);
            EVc_InstrumentWriteGpib(GpibAdr,"HEADER OFF",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:DATA?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS3:VALUE?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"UNLOCK ALL",0);
            sscanf(volts, "%f", &FallTime3);

            EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH1 ON", 0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH2 ON", 0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH4 ON", 0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "CH3:SCALE 500.0E-3",0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "HORIZONTAL:MAIN:SCALE 10E-9",0,FALSE);
            return (FallTime3);
        }


// BEGIN New Channel 4 stuff - 2008-02-26

        void EVc_Ch4_Set_Up(int GpibAdr)
        {   
        EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH1 OFF", 0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH2 OFF", 0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH3 OFF", 0,FALSE);      
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:REFLEVEL:PERCENT:HIGH 95",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:REFLEVEL:PERCENT:LOW 5",0);
        EVc_InstrumentWriteGpib(GpibAdr,"HORIZONTAL:DELAY:STATE ON",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr,"HORIZONTAL:DELAY:STATE 0.0",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr,"TRIGger:A:EDGe:SOUrce CH4",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr,"TRIGger:A:EDGe:SLOPe RISe",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr,"TRIGger:A:EDGe:COUPLing DC",0,FALSE);
        EVc_InstrumentWriteGpib(GpibAdr,"TRIGger:A:LEVel 650.0E-3",0,FALSE);
        }

////////////////////////////////////////////////////////////////////////////////
// Channel 4 For Frequency Measurement
//////////////////////////////////////////////////////////////////////////////
    float EVc_Ch4_Freq_Osc (int GpibAdr)
    {
        int status = 0;
        char volts[15];
        float Freq = 0.0;
        int xx = 14;
        memset(volts,0,sizeof(volts));

        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS4:SOURCE1 CH4",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS4:TYPE FREQUENCY",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS4:STATE ON",0);
        EVc_InstrumentWriteGpib(GpibAdr,"HEADER OFF",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS4:DATA?",0);
        EVc_InstrumentReadGpib(GpibAdr,volts,xx);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS4:VALUE?",0);
        EVc_InstrumentReadGpib(GpibAdr,volts,xx);
        EVc_InstrumentWriteGpib(GpibAdr,"UNLOCK ALL",0);
        sscanf(volts, "%f", &Freq);
        return (Freq);
    }

////////////////////////////////////////////////////////////////////////////////
// Channel 4 For Positive Width Measurement
//////////////////////////////////////////////////////////////////////////////
    float EVc_Ch4_PosWidth_Osc (int GpibAdr)
    {
        int status = 0;
        char volts[15];
        float PWidth = 0.0;
        int xx = 14;
        memset(volts,0,sizeof(volts));

        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS4:SOURCE1 CH4",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS4:TYPE PWIDTH",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS4:STATE ON",0);
        EVc_InstrumentWriteGpib(GpibAdr,"HEADER OFF",0);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS4:DATA?",0);
        EVc_InstrumentReadGpib(GpibAdr,volts,xx);
        EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS4:VALUE?",0);
        EVc_InstrumentReadGpib(GpibAdr,volts,xx);
        EVc_InstrumentWriteGpib(GpibAdr,"UNLOCK ALL",0);
        sscanf(volts, "%f", &PWidth);
        return (PWidth);
    }


////////////////////////////////////////////////////////////////////////////////
// Channel 4 For RiseTime Measurement
//////////////////////////////////////////////////////////////////////////////
        float EVc_Ch4_RiseTime_Osc (int GpibAdr)
        {
            int status = 0;
            char volts[15];
            float RiseTime = 0.0;
            int xx = 14;
            memset(volts,0,sizeof(volts));

            EVc_InstrumentWriteGpib(GpibAdr,"HORIZONTAL:DELAY:STATE OFF",0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH1 OFF", 0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH2 OFF", 0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH3 OFF", 0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "CH4:SCALE 200.0E-3",0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "HORIZONTAL:MAIN:SCALE 4.0E-9",0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS4:SOURCE1 CH4",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS4:TYPE RISE",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS4:STATE ON",0);
            EVc_InstrumentWriteGpib(GpibAdr,"HEADER OFF",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS4:DATA?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS4:VALUE?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"UNLOCK ALL",0);
            sscanf(volts, "%f", &RiseTime);

        //    EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH1 ON", 0,FALSE);
        //    EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH2 ON", 0,FALSE);
        //    EVc_InstrumentWriteGpib(GpibAdr, "SELECT:CH3 ON", 0,FALSE);    

            return (RiseTime);
        }


////////////////////////////////////////////////////////////////////////////////
// Channel 4 For FallTime Measurement
//////////////////////////////////////////////////////////////////////////////
        void EVc_Ch4_25MHzScale_Osc (int GpibAdr)
        {
            EVc_InstrumentWriteGpib(GpibAdr, "HORIZONTAL:MAIN:SCALE 20.0E-9",0,FALSE);
        }

    

// END New Channel 4 stuff - 2008-02-26

    ////////////////////////////////////////////////////////////////////////////////
    // Channel 2 For Frequency Measurement for Prescale
    //////////////////////////////////////////////////////////////////////////////
        float EVc_Ch2_Freq_Prescale (int GpibAdr)
        {
            int status = 0;
            char volts[15];
            float Freq2 = 0.0;
            int xx = 14;
            memset(volts,0,sizeof(volts));

            EVc_InstrumentWriteGpib(GpibAdr, "CH2:SCALE 200.0E-3",0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr, "HORIZONTAL:MAIN:SCALE 40.0E-9",0,FALSE);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:SOURCE1 CH2",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:TYPE FREQUENCY",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:STATE ON",0);
            EVc_InstrumentWriteGpib(GpibAdr,"HEADER OFF",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:DATA?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:VALUE?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"UNLOCK ALL",0);
            sscanf(volts, "%f", &Freq2);
            return (Freq2);
        }

    ////////////////////////////////////////////////////////////////////////////////
    // Channel 2 For Period Measurement
    //////////////////////////////////////////////////////////////////////////////
        float EVc_Ch2_Period_Prescale (int GpibAdr)
        {
            int status = 0;
            char volts[15];
            float Period2 = 0.0;
            int xx = 14;
            memset(volts,0,sizeof(volts));

            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:SOURCE1 CH2",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:TYPE PERIOD",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:STATE ON",0);
            EVc_InstrumentWriteGpib(GpibAdr,"HEADER OFF",0);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:DATA?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"MEASUrement:MEAS2:VALUE?",0);
            EVc_InstrumentReadGpib(GpibAdr,volts,xx);
            EVc_InstrumentWriteGpib(GpibAdr,"UNLOCK ALL",0);
            sscanf(volts, "%f", &Period2);
            return (Period2);
        }


//------------------------------------------------------------------------------
// This function is never called.
//------------------------------------------------------------------------------

tm_rslt TmbdScopeControl::Execute( void )
{
   boolean checkerStatus = TRUE;  //Assume PASS

   return((tm_rslt)checkerStatus);

} // TmbdScopeControl::Execute */

//------------------------------------------------------------------------------
void TmbdScopeControl::MakeReady( EVt_MethodStages  )
{
} // TmbdScopeControl::MakeReady */

//------------------------------------------------------------------------------
void TmbdScopeControl::StartUp( void )
{
} // TmbdScopeControl::StartUp */

//------------------------------------------------------------------------------
boolean TmbdScopeControl::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmbdScopeControl::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmbdScopeControl::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmbdScopeControl::RTParamCheck */

//------------------------------------------------------------------------------
void TmbdScopeControl::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // TmbdScopeControl::Reset */

//------------------------------------------------------------------------------
void TmbdScopeControl::Release( void )
{
} // TmbdScopeControl::Release */

//------------------------------------------------------------------------------
void TmbdScopeControl::Help( void )
{
} // TmbdScopeControl::Help */

//------------------------------------------------------------------------------
void TmbdScopeControl::ProgramLoad( void )
{
} // TmbdScopeControl::ProgramLoad */

//------------------------------------------------------------------------------
void TmbdScopeControl::ProgramUnLoad( void )
{
} // TmbdScopeControl::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmbdScopeControl::ProcessStart( void )
{
} // TmbdScopeControl::ProcessStart */

//------------------------------------------------------------------------------
void TmbdScopeControl::ProcessEnd( void )
{
} // TmbdScopeControl::ProcessEnd */

//------------------------------------------------------------------------------
void TmbdScopeControl::ResetRecover( void )
{
} // TmbdScopeControl::ResetRecover */

//------------------------------------------------------------------------------
const char* TmbdScopeControl::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmbdScopeControl::CompileDate */


