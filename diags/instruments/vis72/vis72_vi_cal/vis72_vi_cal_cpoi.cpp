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
/// \file     vis72_vi_cal_cpoi.cpp
/// \brief    VIS72 VI Calibration TMU Comparator(CP) Output(O) Current(I).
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
    const int NUM_CALPOINTS_I = 2;
    const int NUM_CALRANGES_I = 1;//14;

    struct CPI_CAL_SETUP
    {
        bool                        cpoh;
        double                      irange;
        double                      ir_sense;
        double                      vrange;
        double                      res_ideal;
        VIS72_RESINDEX              res_index;
        VIS72_CALIBRATION_RELAYS    loadselection;
        CAL_RANGE_INDEX             cal_rangeindex;
        double                      calpoints[NUM_CALPOINTS_I];
    };

    const CPI_CAL_SETUP cpi_setup[NUM_CALRANGES_I] =
    {
        {
            true,  MAX_I_MI4, RSENSE_FV2, MAX_V_FV2,
            RESISTOR_100_OHM_VAL, VIS72_RES_100_OHM,
            REL_CON_RES_100_OHM, CAL_RANGE_DPS_CPH_RANGE_25_mA,
            { -0.015, 0.015 }
        }
    };

    struct CPO_STATUS
    {
        double  level[NUM_CALPOINTS_I];
        double  step;
        int     status;
        bool    toggled;
    };

    const char* CPOI_TestNames[NUM_CALRANGES_I][6] =
    {
        {
            "CPOH_I : PVM Measure 20%", "CPOH_I : PVM Measure 80%",
            "CPOH_I : CPO Level 20%", "CPOH_I : CPO Level 80%",
            "CPOH_I : Gain", "CPOH_I : Offset"
        }
    };
}

LTXC::DCVAPI::DiagStatus VIS72_VI_cal::Calibrate_DPS_CPOI()
{
    UTL::PinML mypins = UTL_VOID;
    UTL::PinML oldpins = UTL_VOID;
    LTXC::DCVAPI::DiagStatus calstatus = DIAGSTATUS_PASS;

    DLOG::DLogTestTitle("PMVI TMU Current Calibration", m_Param_TN_START, m_Param_TN_END);

    // TEST NUMBERS
    const unsigned int TESTNR_CP    = TN_OFFSET_DPS_CP + 1000;

    DCVSelectMode(SELECT_PER_CALSEGMENT);

    while( DCVSelectNextPins(mypins) )
    {
        UTL::IntM1D regread_result;

        FloatM2D simresults (mypins.GetNumPins(), NUM_CALPOINTS_I);
        FloatM2D vmeas(mypins.GetNumPins(), NUM_CALPOINTS_I);

        VI.SetMeasureVRange(mypins, 20.0);
        VI.SetSamplesAverageCount(mypins, 128);

        VI.Connect(mypins, VI_TO_DUT, VI_MODE_REMOTE );
        VI.ConnectDZ( mypins, VI_MODE_REMOTE );
        VI.Gate(mypins, VI_GATE_ON);

        VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);
        VI.SetMeasureVRange(mypins, 20.0);
        VI.SetSamplesAverageCount(mypins, 1024);
        TMU.SetMeasureMode( mypins, TMU_MEASURE_CURRENT );
        
        SetADCConfig(mypins, false);
        
        for(int r_index = 0; r_index < NUM_CALRANGES_I; ++r_index)
        {
            FloatM1D resvalues;
            const double limit = 0.001 * cpi_setup[r_index].irange;

            VI.ClearMeasurements(mypins);

            //make sure the right vrange is set and start from 0V
            // set iclamps
            if(cpi_setup[r_index].irange > MAX_I_MI4)
            {
                VI.Force(mypins, VI_FORCE_V, 0.0, cpi_setup[r_index].vrange, cpi_setup[r_index].irange, -(cpi_setup[r_index].irange/10));
            }
            else
            {
                VI.Force(mypins, VI_FORCE_V, 0.0, cpi_setup[r_index].vrange, cpi_setup[r_index].irange, -cpi_setup[r_index].irange);
            }

            std::vector<CPO_STATUS> searchstatus(mypins.GetNumPins());
            std::vector<CPO_STATUS>::iterator it_searchstatus;

            connectBoardCalRelays( oldpins, mypins, SELECT_PER_CALSEGMENT, MODE_MI );
            
            VI.SetBandwidthV(mypins, VI_COMP_MIN_OVERSHOOT, 0.0);

            // set the irange
            VI.SetMeasureIRange(mypins, cpi_setup[r_index].irange);
            TIME.Wait( 0.01 );
            // connect the load
            SetCalibrationRelay( mypins, cpi_setup[r_index].loadselection, true );
            TIME.Wait( 0.01 );

            for(int calpoint = 0; calpoint < NUM_CALPOINTS_I; ++calpoint)
            {
                const double vforce = cpi_setup[r_index].calpoints[calpoint] * cpi_setup[r_index].res_ideal;

                VI.ForceV(mypins, vforce, cpi_setup[r_index].vrange);

                // set initial cpoi levels 10% further away so we have a guaranteed first tripping point
                if(cpi_setup[r_index].cpoh)
                {
                    TMU.SetIohIol(mypins, -(cpi_setup[r_index].irange/10), cpi_setup[r_index].calpoints[calpoint] * 1.01);
                }
                else
                {
                    TMU.SetIohIol(mypins, cpi_setup[r_index].calpoints[calpoint] * 1.01, cpi_setup[r_index].irange);
                }

                TIME.Wait(0.1);

                VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                
                //Read Comparator output state directly
                regread_result = VI_DIAGS().RegRead(mypins, HAWK::TSU_LB_MODE, 0x0);

                int pinindex = 0;
                for(it_searchstatus = searchstatus.begin(); searchstatus.end() != it_searchstatus; ++it_searchstatus, ++pinindex)
                {
                    if(using_sim)
                    {
                        it_searchstatus->level[calpoint]    = cpi_setup[r_index].calpoints[calpoint];
                    }
                    else
                    {
                        it_searchstatus->level[calpoint]    = cpi_setup[r_index].calpoints[calpoint] * 1.01;
                    }
                    it_searchstatus->step               = 0.01 * cpi_setup[r_index].irange;
                    it_searchstatus->toggled            = false;

                    if(cpi_setup[r_index].cpoh)
                    {
                        it_searchstatus->status  = (regread_result[SITE_1][pinindex] & HAWK::TSU_LB_MODE_CPOH) >> HAWK::TSU_LB_MODE_CPOH_OFFSET;
                    }
                    else
                    {
                        it_searchstatus->status  = (regread_result[SITE_1][pinindex] & HAWK::TSU_LB_MODE_CPOL) >> HAWK::TSU_LB_MODE_CPOL_OFFSET;
                    }
                }

                // using a fixed voltage over a known resistor search for
                // the trip point of the comparator output by using a
                // binary search on the TMU current level
                // the first trip point is searched first with coarse steps.
                // When the first trip point is found, the binary search is
                // used to fine tune the exact point
                //
                // targeted accuracy = 0.1% of IRange
                // initial step size = 10% of IRange
                // max number of steps while searching = 25

                bool stop_loop = false;
                for(int loops = 0; (25 > loops) && !stop_loop && !using_sim; ++loops)
                {
                    stop_loop = true;
                    it_searchstatus = searchstatus.begin();
                    for(PinMLIter piniter = mypins.Begin(); !piniter.End(); ++piniter, ++it_searchstatus)
                    {
                        // stop if we are within the targeted accuracy error
                        if(it_searchstatus->step > limit)
                        {
                            stop_loop = false;
                        }
                        else
                        {
                            continue;
                        }

                        if(searchstatus.end() == it_searchstatus)
                        {
                            COSMOS_THROW(Cosmos::RuntimeError, "VIS72 TMU CPO", "vector error?! reached the end unexpectedly of the vector while looping");
                        }

                        // only decrease step size if we are not in the
                        // first loop and the first trip point is found
                        if((0 != loops) && it_searchstatus->toggled)
                        {
                            it_searchstatus->step *= 0.5;
                        }

                        if(cpi_setup[r_index].cpoh)
                        {
                            if(1 == it_searchstatus->status)
                            {
                                it_searchstatus->level[calpoint] -= it_searchstatus->step;
                            }
                            else
                            {
                                it_searchstatus->level[calpoint] += it_searchstatus->step;
                            }

                            TMU.SetIoh(*piniter, it_searchstatus->level[calpoint]);
                        }
                        else
                        {
                            if(0 == it_searchstatus->status)
                            {
                                it_searchstatus->level[calpoint] -= it_searchstatus->step;
                            }
                            else
                            {
                                it_searchstatus->level[calpoint] += it_searchstatus->step;
                            }

                            TMU.SetIol(*piniter, it_searchstatus->level[calpoint]);
                        }
                    }

                    TIME.Wait(0.1);
                    VI.Wait(mypins);

                    //Read Comparator output state directly
                    regread_result = VI_DIAGS().RegRead(mypins, HAWK::TSU_LB_MODE, 0x0);

                    // update the search progress
                    int pinindex = 0;
                    for(it_searchstatus = searchstatus.begin(); searchstatus.end() != it_searchstatus; ++it_searchstatus, ++pinindex)
                    {
                        int last = it_searchstatus->status;
                        if(cpi_setup[r_index].cpoh)
                        {
                            it_searchstatus->status  = (regread_result[SITE_1][pinindex] & HAWK::TSU_LB_MODE_CPOH) >> HAWK::TSU_LB_MODE_CPOH_OFFSET;
                        }
                        else
                        {
                            it_searchstatus->status  = (regread_result[SITE_1][pinindex] & HAWK::TSU_LB_MODE_CPOL) >> HAWK::TSU_LB_MODE_CPOL_OFFSET;
                        }

                        it_searchstatus->toggled |= (last != it_searchstatus->status);
                    }
                }
            }

            for (RWFloatS2DIter i2 = simresults[SITE_1].Begin(); !i2.End(); ++i2)
            {
                for(int index = 0; index < NUM_CALPOINTS_I; ++index)
                {
                    (*i2)[index] = cpi_setup[r_index].calpoints[index] * cpi_setup[r_index].res_ideal;
                }
            }

            VI.ReadMeasureSamples(mypins, vmeas, simresults);

            GetResistorValues(mypins, cpi_setup[r_index].res_index, VIS72_RES_CAL, resvalues);

            int pinindex = 0;
            it_searchstatus = searchstatus.begin();
            utl_IPinML ipins = UTL_GetInternalPinML(mypins);
            utl_IPinMLIter pinIter = ipins.Begin();
            for (RWFloatS2DIter i2 = vmeas[SITE_1].Begin(); !i2.End(); ++pinIter, ++i2, ++pinindex, ++it_searchstatus)
            {
                const int slotnr = (*pinIter).GetBoardSlot();
                const int channr = (*pinIter).GetBoardChannel();
                const double res_value = resvalues[SITE_1][pinindex];

                const double vmeas20 = (*i2)[0] / res_value;
                const double vmeas80 = (*i2)[1] / res_value;

                const double level20 = it_searchstatus->level[0];
                const double level80 = it_searchstatus->level[1];

                const double exp20 = cpi_setup[r_index].calpoints[0];
                const double exp80 = cpi_setup[r_index].calpoints[1];

                Cosmos::ArrayOfDouble cal_cpo;
                double gain;
                double offset;

                bool chan_pass = true;

                gain = (level80 - level20) / (vmeas80 - vmeas20);
                offset = (level20 - vmeas20) * gain;
                offset = offset * cpi_setup[r_index].ir_sense * VIS72::VI::AD5560::MI_AMP_GAIN;

                gain = gain * DPS_CP_RANGE_GAIN_DFLT_I;
                offset = offset + DPS_CP_RANGE_OFFSET_DFLT_I;

                const double margin  = 0.2 * cpi_setup[r_index].irange;
                const double limlo20 = (exp20 - margin);
                const double limhi20 = (exp20 + margin);
                const double limlo80 = (exp80 - margin);
                const double limhi80 = (exp80 + margin);

                chan_pass &= DLOG::DLog(
                        TESTNR_CP + (r_index * 10) + 0,
                        slotnr,
                        channr,
                        vmeas20,
                        exp20,
                        limlo20,
                        limhi20,
                        DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_AMP, CPOI_TestNames[r_index][0]);

                chan_pass &= DLOG::DLog(
                        TESTNR_CP + (r_index * 10) + 1,
                        slotnr,
                        channr,
                        vmeas80,
                        exp80,
                        limlo80,
                        limhi80,
                        DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_AMP, CPOI_TestNames[r_index][1]);

                chan_pass &= DLOG::DLog(
                        TESTNR_CP + (r_index * 10) + 2,
                        slotnr,
                        channr,
                        exp20 + (vmeas20 - level20),
                        exp20,
                        limlo20,
                        limhi20,
                        DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_AMP, CPOI_TestNames[r_index][2]);

                chan_pass &= DLOG::DLog(
                        TESTNR_CP + (r_index * 10) + 3,
                        slotnr,
                        channr,
                        exp80 + (vmeas80 - level80),
                        exp80,
                        limlo80,
                        limhi80,
                        DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_AMP, CPOI_TestNames[r_index][3]);

                chan_pass &= DLOG::DLog(
                        TESTNR_CP + (r_index * 10) + 4,
                        slotnr,
                        channr,
                        gain,
                        DPS_CP_RANGE_GAIN_DFLT_I,
                        DPS_CP_RANGE_HI_GAIN_MIN,
                        2.0,
                        DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_NONE, CPOI_TestNames[r_index][4]);

                chan_pass &= DLOG::DLog(
                        TESTNR_CP + (r_index * 10) + 5,
                        slotnr,
                        channr,
                        offset,
                        DPS_CP_RANGE_OFFSET_DFLT_I,
                        DPS_CP_RANGE_HI_OFFSET_MIN ,
                        DPS_CP_RANGE_HI_OFFSET_MAX,
                        DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_VOLT, CPOI_TestNames[r_index][5]);

                if(!using_sim && (it_searchstatus->step > limit))
                {
                    chan_pass &= DLOG::DLogFailMessage(
                                        slotnr, 
                                        channr, 
                                        TESTNR_CP + TN_OFFSET_FAIL, 
                                        "Failed to find CPO toggle point", "");
                }
                
                if(DPS_CP_RANGE_HI_GAIN_MAX <= gain)
                {
                    // Datalog fail message IClamp gain
                    chan_pass &= DLOG::DLogFailMessage(
                            slotnr, channr, 
                            TESTNR_CP + TN_OFFSET_FAIL,
                            "CPOI Calibration Gain",
                            "CPOI Gain must not exceed 1.0.");
                }
                
                if(!chan_pass)
                {
                    SetCPOICal_Fail(slotnr);
                    calstatus = DIAGSTATUS_FAIL;
                }
                else
                {
                    cal_cpo.resize(2);
                    cal_cpo[0] = gain;
                    cal_cpo[1] = offset;
                    
                    for(int i = 0; i < 14; ++i)
                    {
                        VIS72_VI_CAL_SUPPORT::AccessCalValues(
                                slotnr,
                                channr,
                                VIS72::CAL::CAL_STRUCT_DPS_CPI,
                                static_cast<VIS72::CAL::CAL_RANGE_INDEX>(i),
                                cal_cpo,
                                true);
                    }
                }
            }

            // set back to 0V
            VI.ForceV(mypins, 0.0, cpi_setup[r_index].vrange);
            TIME.Wait( 0.01 );
            // disconnect the load
            SetCalibrationRelay( mypins, cpi_setup[r_index].loadselection, false );
            TIME.Wait( 0.01 );

            // clear measurements
            VI.ClearMeasurements(mypins);
        }
        
        SetADCConfig(mypins, true);

        VI.ForceV(mypins, 0.0, VIS72::VI::MAX_V_FV2);
        VI.Gate(mypins, VI_GATE_OFF_HIZ);
        VI.Disconnect(mypins);

        oldpins = mypins;
    }

    /* clean up the board relays, so the next loop we have a fresh start */
    cleanUpBoardCalRelays( oldpins, getDCVSelectMode() );

    return calstatus;
}
