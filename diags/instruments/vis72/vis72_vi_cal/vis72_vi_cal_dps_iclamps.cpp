/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/



/////////////////////////////////////////////////////////////////////////////////////
/// \file     vis72_vi_cal_dps_iclamps.cpp
/// \brief    VIS72 VI Calibration DPS Current Clamps
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <math.h>

#include "vis72_vi_cal.h"
#include "vi/support/pmvi/idriver/vis72_vi_cal_support.h"   // for cal support functions

// These header files include various API's useful for diagnostics.
#include <stdarg.h>
#include <stdexcept>

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72;
using namespace VIS72::VI;
using namespace VIS72::CAL;
using namespace LTXC::PHX_VIS72::SEG1;

namespace
{
    // CAL POINTS
    const int NUM_IRANGES = 2;
    const int MAX_CALPOINTS_PER_RANGE = 2;
    const int NUM_CALPOINTS = NUM_IRANGES * MAX_CALPOINTS_PER_RANGE;    
    
    const double LIMIT_ICL_GAIN_FAIL         = DPS_CL_RANGE_HI_GAIN_MAX;
    const double LIMIT_ICL_GAIN_MAX_LOG      = 2.0;
    const double LIMIT_ICL_GAIN_MIN_LOG      = DPS_CL_RANGE_HI_GAIN_MIN;
    const double LIMIT_ICL_OFFSET_MAX_LOG    = DPS_CL_RANGE_HI_OFFSET_MAX;
    const double LIMIT_ICL_OFFSET_MIN_LOG    = DPS_CL_RANGE_HI_OFFSET_MIN;
    
    struct MI_CAL_SETUP
    {
        double                      irange;
        double                      vrange;
        double                      settletime;
        double                      res_ideal;
        VIS72_RESINDEX              res_index;
        VIS72_CALIBRATION_RELAYS    loadselection;
        CAL_RANGE_INDEX             cal_rangeindex;
        int                         num_calpoints;
        double                      calpoints[MAX_CALPOINTS_PER_RANGE];
        bool                        cch;
        double                      res_sense;
    };
    
    const MI_CAL_SETUP calsetup[NUM_IRANGES] =
    {
        {   MAX_I_MI4, MAX_V_FV2, 0.1,
            RESISTOR_100_OHM_VAL, VIS72_RES_100_OHM, 
            REL_CON_RES_100_OHM, CAL_RANGE_DPS_MI_RANGE_25_mA,
            2, { 5.0e-3, 20.0e-3}, true, RSENSE_FV2},
        {   MAX_I_MI4, MAX_V_FV2, 0.1,
            RESISTOR_100_OHM_VAL, VIS72_RES_100_OHM, 
            REL_CON_RES_100_OHM, CAL_RANGE_DPS_MI_RANGE_25_mA,
            2, { -5.0e-3, -20.0e-3}, false, RSENSE_FV2}
    };
    
    const char* TNAME[NUM_IRANGES][MAX_CALPOINTS_PER_RANGE] =
    {
        {"CCH Gain", "CCH Offset"},
        {"CCL Gain", "CCL Offset"}
    };
}

LTXC::DCVAPI::DiagStatus VIS72_VI_cal::Calibrate_DPS_ICLAMP()
{
    UTL::PinML mypins = UTL_VOID;
    UTL::PinML oldpins = UTL_VOID;
    LTXC::DCVAPI::DiagStatus calstatus = DIAGSTATUS_PASS;
    
    DLOG::DLogTestTitle("PMVI IClamp Calibration", m_Param_TN_START, m_Param_TN_END);
    
    // TEST NUMBERS
    const unsigned int TESTNR_ICLAMP    = TN_OFFSET_DPS_IC;
    
    DCVSelectMode(SELECT_PER_CALSEGMENT);
    
    while( DCVSelectNextPins(mypins) )
    {
        VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
        VI.Gate(mypins, VI_GATE_ON);
        
        VI.SetSamplesAverageCount(mypins, 1024 );
        
        SetADCConfig(mypins, false);

        for(int ir_index = 0; ir_index < NUM_IRANGES; ++ir_index)
        {
            FloatM1D resvalues;
            int exp_meas_count = calsetup[ir_index].num_calpoints * 2; 
            UnsignedM1D measure_count(mypins.GetNumPins(), exp_meas_count);
            FloatM2D vi_meas(mypins.GetNumPins(), exp_meas_count, 0);
            FloatM2D simresults (mypins.GetNumPins(), exp_meas_count);
            double overrange =  DPS_ICLAMP_OVERCALIBRATE * (2 * calsetup[ir_index].irange);
            
            connectBoardCalRelays( oldpins, mypins, SELECT_PER_CALSEGMENT, MODE_MI ); 
            SetCalibrationRelay( 
                    mypins, 
                    (VIS72::VI::VIS72_CALIBRATION_RELAYS) (
                        VIS72::VI::REL_CON_CAL_FRC | 
                        VIS72::VI::REL_CON_CAL_SNS |
                        VIS72::VI::REL_CON_RES_HIZ ),
                    false );
            
            VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);

            for (RWFloatS2DIter i2 = simresults[SITE_1].Begin(); !i2.End(); ++i2) 
            {
                for(int index = 0; index < calsetup[ir_index].num_calpoints; ++index)
                {
                    if(calsetup[ir_index].cch)
                    {
                        (*i2)[2*index] = calsetup[ir_index].calpoints[index] + overrange;
                        (*i2)[(2*index)+1] = (calsetup[ir_index].calpoints[index] + overrange) * calsetup[ir_index].res_ideal;
                    }
                    else
                    {
                        (*i2)[2*index] = calsetup[ir_index].calpoints[index] - overrange;
                        (*i2)[(2*index)+1] = (calsetup[ir_index].calpoints[index] - overrange) * calsetup[ir_index].res_ideal;
                    }
                }
            }
            
            //make sure the right vrange is set and start from 0V
            VI.ForceV(mypins, 0.0, calsetup[ir_index].vrange);
            VI.SetBandwidthV(mypins, VI_COMP_MIN_SETTLING_TIME, 0.0);
            
            // set the irange
            VI.SetMeasureIRange(mypins, calsetup[ir_index].irange);
            TIME.Wait( 0.01 );
            
            // connect the load
            SetCalibrationRelay( mypins, calsetup[ir_index].loadselection, true );
            TIME.Wait( 0.01 );
                    
            // measure all the points
            for(int calpoint = 0; calpoint < calsetup[ir_index].num_calpoints; ++calpoint )
            {
                double vforce;
                
                if(calsetup[ir_index].cch)
                {
                    vforce = +2.5;
                    VI.ForceV(mypins, vforce, calsetup[ir_index].vrange);
                    VI.SetClampsI(mypins, calsetup[ir_index].calpoints[calpoint], -calsetup[ir_index].irange);
                }
                else
                {
                    vforce = -2.5;
                    VI.ForceV(mypins, vforce, calsetup[ir_index].vrange);
                    VI.SetClampsI(mypins, calsetup[ir_index].irange, calsetup[ir_index].calpoints[calpoint]);
                }
                
                TIME.Wait( calsetup[ir_index].settletime );

                // DPS MI measurement
                VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
                VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_AVERAGE);

                // PVM MV Measurement
                TIME.Wait( 0.1 );
                VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);
                VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_AVERAGE);

                // Wait till measurement is done
                TIME.Wait( 0.1 );
                VI.Wait(mypins);
            }
            
            // set back to 0V
            VI.ForceV(mypins, 0.0, calsetup[ir_index].vrange);
            TIME.Wait( 0.01 );
            // disconnect the load
            SetCalibrationRelay( mypins, calsetup[ir_index].loadselection, false );
            TIME.Wait( 0.01 );
            
            // check number of samples
            VI.ReadMeasureCount(mypins, measure_count, exp_meas_count);
            if(exp_meas_count != measure_count[SITE_1])
            {
                //COSMOS_THROW(Cosmos::RuntimeError, "VIS72 VI FVMI Calibration", "Unexpected number of measure samples");  
            }

            // collect the results
            VI.ReadMeasureSamples(mypins, vi_meas, simresults);
            
            GetResistorValues(mypins, calsetup[ir_index].res_index, VIS72_RES_CAL, resvalues);
                
            int pinindex = 0;
            utl_IPinML ipins = UTL_GetInternalPinML(mypins);
            utl_IPinMLIter pinIter = ipins.Begin();
            for(RWFloatS2DIter i2 = vi_meas[SITE_1].Begin(); !i2.End(); ++pinIter, ++i2, ++pinindex)
            {
                const int slotnr = (*pinIter).GetBoardSlot();
                const int channr = (*pinIter).GetBoardChannel();
                
                Cosmos::ArrayOfDouble cal_ic(2);
                double gain;
                double offset;
                
                bool chan_pass = true;
                
                const double res_value = resvalues[SITE_1][pinindex];
                
                double cc_20 = (*i2)[1] / res_value;
                double cc_80 = (*i2)[3] / res_value;
                double exp_20 = calsetup[ir_index].calpoints[0];
                double exp_80 = calsetup[ir_index].calpoints[1];
                
                if(calsetup[ir_index].cch)
                {
                    exp_20 += overrange;
                    exp_80 += overrange;
                    VIS72_VI_CAL_SUPPORT::AccessCalValues(
                        slotnr, 
                        channr, 
                        VIS72::CAL::CAL_STRUCT_DPS_CL, 
                        CAL_RANGE_DPS_CL_RANGE_HI, 
                        cal_ic,
                        false);
                }
                else
                {
                    exp_20 -= overrange;
                    exp_80 -= overrange;
                    VIS72_VI_CAL_SUPPORT::AccessCalValues(
                        slotnr, 
                        channr, 
                        VIS72::CAL::CAL_STRUCT_DPS_CL, 
                        CAL_RANGE_DPS_CL_RANGE_LO, 
                        cal_ic,
                        false);
                }

                gain = (exp_80 - exp_20) / (cc_80 - cc_20);
                offset = (exp_20 - cc_20) * gain;
                offset = offset * ((calsetup[ir_index].res_sense * AD5560::MI_AMP_GAIN * BITS_16) / AD5560_V_FSR);
                offset = offset * DPS_CL_RANGE_LO_OFFSET_LSB;
                
                gain = gain * DPS_CL_RANGE_GAIN_DFLT;
                offset = offset + DPS_CL_RANGE_OFFSET_DFLT;

                chan_pass &= DLOG::DLog(
                    TESTNR_ICLAMP + (ir_index * 10) + 0, slotnr, channr,
                    gain, 
                    DPS_CL_RANGE_GAIN_DFLT, 
                    LIMIT_ICL_GAIN_MIN_LOG, 
                    LIMIT_ICL_GAIN_MAX_LOG,
                    DLOG::DLOG_SCALE_AUTO, 
                    DLOG::DLOG_UNIT_NONE,
                    TNAME[ir_index][0]);
                
                chan_pass &= DLOG::DLog(
                    TESTNR_ICLAMP + (ir_index * 10) + 1, slotnr, channr,
                    offset, 
                    DPS_CL_RANGE_OFFSET_DFLT, 
                    LIMIT_ICL_OFFSET_MIN_LOG,
                    LIMIT_ICL_OFFSET_MAX_LOG,
                    DLOG::DLOG_SCALE_AUTO, 
                    DLOG::DLOG_UNIT_VOLT,
                    TNAME[ir_index][1]);
                
                if(LIMIT_ICL_GAIN_FAIL <= gain)
                {
                    // Datalog fail message IClamp gain
                    chan_pass &= DLOG::DLogFailMessage(
                            slotnr, channr, 
                            TESTNR_ICLAMP + TN_OFFSET_FAIL,
                            "IClamp Calibration Gain",
                            "IClamp Gain must not exceed 1.0.");
                }
                
                if(!chan_pass)
                {
                    SetICLAMPCal_Fail(slotnr);
                    calstatus = DIAGSTATUS_FAIL;
                }
                else
                {
                    cal_ic[0] = gain;
                    cal_ic[1] = offset;

                    if(calsetup[ir_index].cch)
                    {
                        VIS72_VI_CAL_SUPPORT::AccessCalValues(
                            slotnr, 
                            channr, 
                            VIS72::CAL::CAL_STRUCT_DPS_CL, 
                            CAL_RANGE_DPS_CL_RANGE_HI, 
                            cal_ic,
                            true);
                    }
                    else
                    {
                        VIS72_VI_CAL_SUPPORT::AccessCalValues(
                            slotnr, 
                            channr, 
                            VIS72::CAL::CAL_STRUCT_DPS_CL, 
                            CAL_RANGE_DPS_CL_RANGE_LO, 
                            cal_ic,
                            true);
                    }
                }
            }

            // clear old results
            VI.ClearMeasurements(mypins);
        }
        
        SetADCConfig(mypins, true);
            
        VI.Gate(mypins, VI_GATE_OFF_HIZ);
        VI.Disconnect(mypins);
        
        oldpins = mypins;
    }
    
    /* clean up the board relays, so the next loop we have a fresh start */
    cleanUpBoardCalRelays( oldpins, getDCVSelectMode() );
    
    return calstatus;
}
