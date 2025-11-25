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
/// \file     vis72_vi_cal_dps_fvmi.cpp
/// \brief    VIS72 VI Calibration DPS FVMI
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <math.h>
#include <vector>

#include "vis72_vi_cal.h"
#include "VIS72CalData.h"
#include "vi/support/pmvi/idriver/vis72_vi_cal_support.h"   // for cal support functions
#include "testerbus/resource/SlotRsrcIter.h"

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
    const int NUM_IRANGES = 7;
    const int MAX_CALPOINTS_PER_RANGE = 6;
    const int NUM_CALPOINTS = NUM_IRANGES * MAX_CALPOINTS_PER_RANGE;    
    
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
        int                         null_mi_point;
    };
    
    const MI_CAL_SETUP calsetup[NUM_IRANGES] =
    {
        {   MAX_I_MI0, MAX_V_FV2, 0.1,
            RESISTOR_500_KOHM_VAL, VIS72_RES_500k_OHM, 
            REL_CON_RES_500_KOHM, CAL_RANGE_DPS_MI_RANGE_5_uA,
            6, { -5e-6, -3.0e-6, 0.0,  2.4e-6, 3.6e-6, 4.8e-6}, 2},
        {   MAX_I_MI1, MAX_V_FV2, 0.1,
            RESISTOR_100_KOHM_VAL, VIS72_RES_100k_OHM, 
            REL_CON_RES_100_KOHM, CAL_RANGE_DPS_MI_RANGE_25_uA,
            6, { -25.0e-6, -20.0e-6, 0.0,  12.0e-6, 17.0e-6, 24.0e-6}, 2},
        {   MAX_I_MI2, MAX_V_FV2, 0.1,
            RESISTOR_10_KOHM_VAL, VIS72_RES_10k_OHM, 
            REL_CON_RES_10_KOHM, CAL_RANGE_DPS_MI_RANGE_250_uA,
            6, { -250.0e-6, -200.0e-6, 0.0,  120.0e-6, 170.0e-6, 240.0e-6}, 2},
        {   MAX_I_MI3, MAX_V_FV2, 0.1,
            RESISTOR_1_KOHM_VAL, VIS72_RES_1k_OHM, 
            REL_CON_RES_1_KOHM, CAL_RANGE_DPS_MI_RANGE_2500_uA,
            6, { -2.5e-3, -2.0e-3, 0.0,  1.2e-3, 1.7e-3, 2.4e-3}, 2},
        {   MAX_I_MI4, MAX_V_FV2, 0.1,
            RESISTOR_100_OHM_VAL, VIS72_RES_100_OHM, 
            REL_CON_RES_100_OHM, CAL_RANGE_DPS_MI_RANGE_25_mA,
            6, { -25.0e-3, -20.0e-3, 0.0,  12.0e-3, 17.0e-3, 24.0e-3}, 2},
        {   MAX_I_MI5, MAX_V_FV1, 0.1,
            RESISTOR_1_OHM_VAL, VIS72_RES_1_OHM, 
            REL_CON_RES_1_OHM, CAL_RANGE_DPS_MI_RANGE_500_mA,
            6, { -100e-3, 0.0, 150.0e-3, 275.0e-3, 350e-3, 450e-3}, 1},
        {   MAX_I_MI6, MAX_V_FV0, 0.1,
            RESISTOR_500_mOHM_VAL, VIS72_RES_0_OHM_5, 
            REL_CON_RES_500_mOHM, CAL_RANGE_DPS_MI_RANGE_1000_mA,
            6, { -100e-3, 0.0,  300e-3, 550.0e-3, 700e-3, 900e-3}, 1}
    };
    
    const double polylogmult[NUM_IRANGES][4] = 
    {
        {1.0e0, 1.0e0, 1.0e-3, 1.0e-9},
        {1.0e0, 1.0e0, 1.0e-2, 1.0e-7},
        {1.0e0, 1.0e0, 1.0e-1, 1.0e-5},
        {1.0e0, 1.0e0, 1.0e0, 1.0e-3},
        {1.0e0, 1.0e0, 1.0e1, 1.0e-1},
        {1.0e0, 1.0e0, 1.0e2, 1.0e1},
        {1.0e0, 1.0e0, 1.0e2, 1.0e1}
    };
    
    const char* TNAME[MAX_CALPOINTS_PER_RANGE] = 
    {
        "Polynomial Segment - x0",
        "Polynomial Segment - x1",
        "Polynomial Segment - x2",
        "Polynomial Segment - x3",
        "Gain/Offset Segment - Gain",
        "Gain/Offset Segment - Offset"
    };
}
LTXC::DCVAPI::DiagStatus VIS72_VI_cal::Calibrate_DPS_FVMI()
{
    UTL::PinML mypins = UTL_VOID;
    UTL::PinML oldpins = UTL_VOID;
    LTXC::DCVAPI::DiagStatus calstatus = DIAGSTATUS_PASS;
    
    DLOG::DLogTestTitle("PMVI MI Calibration", m_Param_TN_START, m_Param_TN_END);
    
    // TEST NUMBERS
    const unsigned int TESTNR_MI    = TN_OFFSET_DPS_MI;
    
    // fill allpins with all 72 channels from all selected boards
    DCVSelectMode(SELECT_PER_BOARD);
    PinML allpins;
    while( DCVSelectNextPins(mypins) )
    {
        int slotnr = GetSlotNumber(mypins[0]);
        for(int i = 1; i <= 72; ++i)
        {
            std::stringstream pin_str;
            pin_str << "Slot" << slotnr << "_VI_" << i;
            allpins += pin_str.str().c_str();
        }        
    }
    
    // make sure all channels on the board are not floating
    VI.Gate(allpins, VI_GATE_OFF_LOZ);
    VI.ForceV(allpins, 0.0, 20.0);
    VI.SetMeasureIRange(mypins, 25e-3);
    VI.Connect( allpins, VI_TO_DUT, VI_MODE_LOCAL );
    VI.ConnectDZ( allpins, VI_MODE_LOCAL );
    // give the channels time to settle
    TIME.Wait(1);
    
    DCVSelectMode(SELECT_PER_CALSEGMENT);
    
    // Calibrate ranges per channel.
    // This to avoid heating up of calibration resistors
    while( DCVSelectNextPins(mypins) )
    {
        utl_IPinML ipins = UTL_GetInternalPinML(mypins);
        std::vector<VIS72CalData*> vis72CaldataAll;
        const Core::Resource groupRsrc(ipins.GetFilteredTesterBusResource());

        // disable software calibration
        for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
            int slot = sItr.getSlotId();
            VIS72CalData *vis72Caldata = dynamic_cast<VIS72CalData*>(Core::InstrCal::findCalTable(slot));
            if (vis72Caldata == 0)
                COSMOS_THROW(Cosmos::RuntimeError, "VIS72 VI FVMI Calibration", "Cannot obtain cal data instance.");
            vis72Caldata->useDefaults += VIS72CalData::DPS_MI;
            vis72CaldataAll.push_back(vis72Caldata);
        }

        VI.SetSamplesAverageCount(mypins, 1024 );
        
        SetADCConfig(mypins, false);
        
        double cmrr_values[mypins.GetNumPins()][NUM_IRANGES][MAX_CALPOINTS_PER_RANGE];
        
        // first loop is cmrr correction measurements, second loop is the actual MI calibration
        for(int cmrr_loop = (m_Param_CAL_MI_CMRR ? 0 : 1); 2 > cmrr_loop; ++cmrr_loop)
        {
            if(0 == cmrr_loop)
            {
                VI.Connect( mypins, VI_TO_DUT, VI_MODE_LOCAL );
                VI.ConnectDZ( mypins, VI_MODE_LOCAL );
            }
            else
            {
                VI.Connect( mypins, VI_TO_DUT, VI_MODE_REMOTE );
                VI.ConnectDZ( mypins, VI_MODE_REMOTE );
            }
            
            VI.Gate(mypins, VI_GATE_ON);
            
            for(int ir_index = 0; ir_index < NUM_IRANGES; ++ir_index)
            {
                FloatM1D resvalues;
                int exp_meas_count = calsetup[ir_index].num_calpoints * 2; 
                UnsignedM1D measure_count(mypins.GetNumPins(), exp_meas_count);
                FloatM2D vi_meas(mypins.GetNumPins(), exp_meas_count, 0);
                IntM2D simresults (mypins.GetNumPins(), exp_meas_count);

                if(1 == cmrr_loop)
                {
                    connectBoardCalRelays( oldpins, mypins, SELECT_PER_CALSEGMENT, MODE_MI ); 
                }

                VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);

                for (RWIntS2DIter i2 = simresults[SITE_1].Begin(); !i2.End(); ++i2) 
                {
                    for(int index = 0; index < calsetup[ir_index].num_calpoints; ++index)
                    {
                        (*i2)[2*index] = calsetup[ir_index].calpoints[index];
                        (*i2)[(2*index)+1] = calsetup[ir_index].calpoints[index] * calsetup[ir_index].res_ideal;
                    }
                }

                //make sure the right vrange is set and start from 0V
                // set iclamps
                if(calsetup[ir_index].irange > MAX_I_MI4)
                {
                    VI.Force(mypins, VI_FORCE_V, 0.0, calsetup[ir_index].vrange, calsetup[ir_index].irange, -100e-03);
                }
                else
                {
                    VI.Force(mypins, VI_FORCE_V, 0.0, calsetup[ir_index].vrange, calsetup[ir_index].irange, -calsetup[ir_index].irange);
                }

                VI.SetBandwidthV(mypins, VI_COMP_MIN_OVERSHOOT, 0.0);

                // set the irange
                VI.SetMeasureIRange(mypins, calsetup[ir_index].irange);
                TIME.Wait( 0.01 );
                // connect the load
                if(1 == cmrr_loop)
                {
                    SetCalibrationRelay( mypins, calsetup[ir_index].loadselection, true );
                    TIME.Wait( 0.01 );
                }

                // measure all the points
                for(int calpoint = 0; calpoint < calsetup[ir_index].num_calpoints; ++calpoint )
                {
                    const double vforce = calsetup[ir_index].calpoints[calpoint] * calsetup[ir_index].res_ideal;

                    VI.ForceV(mypins, vforce, calsetup[ir_index].vrange);

                    // Make sure the (uncalibrated) iclamps are in the corner
                    VI_DIAGS().RegWrite(mypins, HAWK::AD5560_CLH_DAC_X1, 0xFFFF7FFF);
                    VI_DIAGS().RegWrite(mypins, HAWK::AD5560_CLL_DAC_X1, 0xFFFF0000);

                    TIME.Wait( calsetup[ir_index].settletime );
                    
                    if((0 == ir_index) && (0 == calpoint))
                    {
                        TIME.Wait( 1 );                        
                    }
                    
                    // DPS MI measurement
                    VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
                    VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
                    
                    // PVM MV Measurement
                    if(1 == cmrr_loop)
                    {
                        TIME.Wait( 0.1 );
                        VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);
                        VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                    }

                    // Wait till measurement is done
                    TIME.Wait( 0.1 );
                    VI.Wait(mypins);
                }

                // set back to 0V
                VI.ForceV(mypins, 0.0, calsetup[ir_index].vrange);
                TIME.Wait( 0.01 );
                // disconnect the load
                if(1 == cmrr_loop)
                {
                    SetCalibrationRelay( mypins, calsetup[ir_index].loadselection, false );
                    TIME.Wait( 0.01 );
                }

                // check number of samples
                VI.ReadMeasureCount(mypins, measure_count, exp_meas_count);
                if(exp_meas_count != measure_count[SITE_1])
                {
                    //COSMOS_THROW(Cosmos::RuntimeError, "VIS72 VI FVMI Calibration", "Unexpected number of measure samples");  
                }

                // collect the results
                VI.ReadMeasureSamples(mypins, vi_meas, simresults);

                if(0 == cmrr_loop)
                {
                    int pinindex = 0;
                    utl_IPinML ipins = UTL_GetInternalPinML(mypins);
                    utl_IPinMLIter pinIter = ipins.Begin();
                    for(RWFloatS2DIter i2 = vi_meas[SITE_1].Begin(); !i2.End(); ++pinIter, ++i2, ++pinindex)
                    {
                        const int slotnr = (*pinIter).GetBoardSlot();
                        const int channr = (*pinIter).GetBoardChannel();
                        double null_mi = (*i2)[calsetup[ir_index].null_mi_point];

                        for(int calpoint = 0; calpoint < calsetup[ir_index].num_calpoints; ++calpoint )
                        {
                            double cmrr = (*i2)[calpoint];
                            cmrr -= null_mi;
                            cmrr_values[pinindex][ir_index][calpoint] = cmrr;
                            
                            std::ostringstream cmd;
                            cmd     << "CMRR IRange " 
                                    << calsetup[ir_index].irange 
                                    << "A, FV" 
                                    << (calsetup[ir_index].calpoints[calpoint] * calsetup[ir_index].res_ideal);

                            DLOG::DLog(
                                    TESTNR_MI + 20000 + (ir_index * 10) + calpoint, slotnr, channr,
                                    cmrr, 0.0, 
                                    -1.0 * (calsetup[ir_index].irange / 50.0), 
                                    +1.0 * (calsetup[ir_index].irange / 50.0),
                                    DLOG::DLOG_SCALE_AUTO, 
                                    DLOG::DLOG_UNIT_AMP,
                                    cmd.str().c_str());
                        }
                    }                    
                }
                
                if(1 == cmrr_loop)
                {
                    GetResistorValues(mypins, calsetup[ir_index].res_index, VIS72_RES_CAL, resvalues);

                    int pinindex = 0;
                    utl_IPinML ipins = UTL_GetInternalPinML(mypins);
                    utl_IPinMLIter pinIter = ipins.Begin();
                    for(RWFloatS2DIter i2 = vi_meas[SITE_1].Begin(); !i2.End(); ++pinIter, ++i2, ++pinindex)
                    {
                        const int slotnr = (*pinIter).GetBoardSlot();
                        const int channr = (*pinIter).GetBoardChannel();

                        double crossover = DPS_MI_RANGE_XC_DFLT;
                        double gain = DPS_MI_RANGE_GAIN_DFLT;
                        double offset = DPS_MI_RANGE_OFFSET_DFLT;

                        bool chan_pass = true;

                        const double res_value = resvalues[SITE_1][pinindex];

                        std::vector<double> meas1D;
                        std::vector<double> expect1D;
                        std::vector<double> calfactors1D;
                        Cosmos::ArrayOfDouble cal_mi(7);

                        if(using_sim)
                        {
                            cal_mi[0] = DPS_MI_RANGE_XC_DFLT;
                            cal_mi[1] = DPS_MI_RANGE_X0_DFLT;
                            cal_mi[2] = DPS_MI_RANGE_X1_DFLT;
                            cal_mi[3] = DPS_MI_RANGE_X2_DFLT;
                            cal_mi[4] = DPS_MI_RANGE_X3_DFLT;
                            cal_mi[5] = DPS_MI_RANGE_GAIN_DFLT;
                            cal_mi[6] = DPS_MI_RANGE_OFFSET_DFLT;
                        }
                        else
                        {
                            if(m_Param_CAL_MI_CMRR)
                            {
                                for(int calpoint = 0; calpoint < calsetup[ir_index].num_calpoints; ++calpoint )
                                {
                                    (*i2)[2*calpoint] -= cmrr_values[pinindex][ir_index][calpoint];
                                }
                            }
                            
                            for(int calpoint = 0; calpoint < 4; ++calpoint )
                            {
                                meas1D.push_back((*i2)[2*calpoint]);
                                expect1D.push_back((*i2)[2*calpoint+1]/res_value);
                            }

                            if(6 == calsetup[ir_index].num_calpoints)
                            {
                                crossover = DPS_MI_RANGE_XC_CAL;
                                gain = (((*i2)[11] - (*i2)[9])/res_value) / ((*i2)[10] - (*i2)[8]);
                                offset = ((*i2)[9]/res_value) - (gain * (*i2)[8]);
                            }

                            if(CalculatePolyCoef(meas1D, expect1D, calfactors1D))
                            {
                                chan_pass &= DLOG::DLogFailMessage(
                                    slotnr, channr, 
                                    TESTNR_MI + TN_OFFSET_FAIL,
                                    "FVMV Calibration MV0",
                                    "Measured values are too close, calibration not modified");

                                cal_mi[0] = DPS_MI_RANGE_XC_DFLT;
                                cal_mi[1] = DPS_MI_RANGE_X0_DFLT;
                                cal_mi[2] = DPS_MI_RANGE_X1_DFLT;
                                cal_mi[3] = DPS_MI_RANGE_X2_DFLT;
                                cal_mi[4] = DPS_MI_RANGE_X3_DFLT;
                                cal_mi[5] = DPS_MI_RANGE_GAIN_DFLT;
                                cal_mi[6] = DPS_MI_RANGE_OFFSET_DFLT;
                            }
                            else
                            {
                                cal_mi[0] = crossover;
                                cal_mi[1] = calfactors1D[0];
                                cal_mi[2] = calfactors1D[1];
                                cal_mi[3] = calfactors1D[2];
                                cal_mi[4] = calfactors1D[3];
                                cal_mi[5] = gain;
                                cal_mi[6] = offset;                        
                            }
                        }

                        for(int calpoint = 0; calpoint < calsetup[ir_index].num_calpoints; ++calpoint )
                        {
                            std::ostringstream cmd;

                            cmd << "IRange " << calsetup[ir_index].irange << "A, " << TNAME[calpoint];

                            switch(calpoint)
                            {
                                case 0: 
                                    chan_pass &= DLOG::DLog(
                                            TESTNR_MI + (ir_index * 10) + calpoint, slotnr, channr,
                                            cal_mi[calpoint+1], 0.0, 
                                            -1.0 * (calsetup[ir_index].irange / 50.0), 
                                            +1.0 * (calsetup[ir_index].irange / 50.0),
                                            DLOG::DLOG_SCALE_AUTO, 
                                            DLOG::DLOG_UNIT_AMP,
                                            cmd.str().c_str());
                                    break;
                                case 1: 
                                    chan_pass &= DLOG::DLog(
                                            TESTNR_MI + (ir_index * 10) + calpoint, slotnr, channr,
                                            cal_mi[calpoint+1], 1.0, 0.0, +2.0,
                                            DLOG::DLOG_SCALE_AUTO, 
                                            DLOG::DLOG_UNIT_NONE,
                                            cmd.str().c_str());
                                    break;
                                case 2:
                                    /* FALL THROUGH */
                                case 3:
                                    chan_pass &= DLOG::DLog(
                                            TESTNR_MI + (ir_index * 10) + calpoint, slotnr, channr,
                                            cal_mi[calpoint+1],
                                            0.0, 
                                            -2.0 / polylogmult[ir_index][calpoint], 
                                            +2.0 / polylogmult[ir_index][calpoint],
                                            DLOG::DLOG_SCALE_AUTO, 
                                            DLOG::DLOG_UNIT_NONE,
                                            cmd.str().c_str());
                                    break;
                                case 4:
                                    chan_pass &= DLOG::DLog(
                                            TESTNR_MI + (ir_index * 10) + calpoint, slotnr, channr,
                                            cal_mi[calpoint+1], 1.0, 0.0, +2.0,
                                            DLOG::DLOG_SCALE_AUTO, 
                                            DLOG::DLOG_UNIT_NONE,
                                            cmd.str().c_str());
                                    break;
                                default:
                                    /* FALL THROUGH */
                                case 5:
                                    chan_pass &= DLOG::DLog(
                                            TESTNR_MI + (ir_index * 10) + calpoint, slotnr, channr,
                                            cal_mi[calpoint+1], 0.0, 
                                            -1.0 * (calsetup[ir_index].irange / 50.0), 
                                            +1.0 * (calsetup[ir_index].irange / 50.0),
                                            DLOG::DLOG_SCALE_AUTO, 
                                            DLOG::DLOG_UNIT_AMP,
                                            cmd.str().c_str());
                                    break;
                            }

                            if(!chan_pass)
                            {
                                SetFVMICal_Fail(slotnr);
                                calstatus = DIAGSTATUS_FAIL;
                            }
                            else
                            {
                                VIS72_VI_CAL_SUPPORT::AccessCalValues(
                                    slotnr, 
                                    channr, 
                                    VIS72::CAL::CAL_STRUCT_DPS_MI, 
                                    calsetup[ir_index].cal_rangeindex, 
                                    cal_mi,
                                    true);
                            }
                        }
                    }
                }

                // clear old results
                VI.ClearMeasurements(mypins);
            }
            
            // leave the channel in a non floating state
            VI.Gate(allpins, VI_GATE_OFF_LOZ);
        }
        
        // leave the channel in a non floating state
        VI.Gate(mypins, VI_GATE_OFF_LOZ);
        VI.ForceV(mypins, 0.0, 20.0);
        VI.SetMeasureIRange(mypins, 25e-3);
        VI.Connect( mypins, VI_TO_DUT, VI_MODE_LOCAL );
        VI.ConnectDZ( mypins, VI_MODE_LOCAL );
        
        SetADCConfig(mypins, true);
        
        oldpins = mypins;

        // enable software calibration
        for (int i = 0; i < vis72CaldataAll.size(); i++) {
            vis72CaldataAll[i]->useDefaults -= VIS72CalData::DPS_MI;
        }
    }


    VI.Gate(allpins, VI_GATE_OFF_HIZ);
    VI.Disconnect(allpins);
    
    /* clean up the board relays, so the next loop we have a fresh start */
    cleanUpBoardCalRelays( oldpins, getDCVSelectMode() );
    
    return calstatus;
}
