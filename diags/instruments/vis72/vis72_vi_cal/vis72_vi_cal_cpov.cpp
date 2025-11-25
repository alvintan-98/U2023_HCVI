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
/// \file     vis72_vi_cal_cpov.cpp
/// \brief    VIS72 VI Calibration TMU Comparator(CP) Output(O) Voltage(V). 
///
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <math.h>
#include <netdb.h>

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
    const int NUM_CALPOINTS_V = 2;
    const int NUM_CALRANGES_V = 2;
    
    struct CPV_CAL_SETUP
    {
        bool                        cpoh;
        double                      calpoints[NUM_CALPOINTS_V];
    };
    
    const CPV_CAL_SETUP cpv_setup[NUM_CALRANGES_V] = 
    {
        { true,  {   2.0, 15.5 } },
        { false, {   2.0, 15.5 } }
    };

    struct CPO_STATUS
    {
        double  level[NUM_CALPOINTS_V];
        double  step;
        int     status;
        bool    toggled;
    };
    
    const char* CPOV_TestNames[NUM_CALRANGES_V][6] =
    {
        {
            "CPOH_V: PVM Measure 20%", "CPOH_V: PVM Measure 80%",
            "CPOH_V: CPO Level 20%", "CPOH_V: CPO Level 80%",
            "CPOH_V: Gain", "CPOH_V: Offset"
        },
        {
            "CPOL_V: PVM Measure 20%", "CPOL_V: PVM Measure 80%",
            "CPOL_V: CPO Level 20%", "CPOL_V: CPO Level 80%",
            "CPOL_V: Gain", "CPOL_V: Offset"
        }
    };
}

LTXC::DCVAPI::DiagStatus VIS72_VI_cal::Calibrate_DPS_CPOV()
{
    UTL::PinML mypins = UTL_VOID;
    LTXC::DCVAPI::DiagStatus calstatus = DIAGSTATUS_PASS;
    
    DLOG::DLogTestTitle("PMVI TMU Voltage Calibration", m_Param_TN_START, m_Param_TN_END);
    
    const double limit = 0.0001;
    
    // TEST NUMBERS
    const unsigned int TESTNR_CP    = TN_OFFSET_DPS_CP;

    DCVSelectMode(SELECT_PARALLEL);
    
    while( DCVSelectNextPins(mypins) )
    {
        UTL::IntM1D regread_result;
        
        FloatM2D simresults (mypins.GetNumPins(), NUM_CALPOINTS_V);
        FloatM2D vmeas(mypins.GetNumPins(), NUM_CALPOINTS_V);
        
        VI.SetMeasureVRange(mypins, 20.0);
        VI.SetSamplesAverageCount(mypins, 128);
        
        //make sure the right vrange is set and start from 0V
        VI.Force(mypins, VI_FORCE_V, 0.0, MAX_V_FV2, 0.025, -0.025);
        
        VI.Connect(mypins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.Gate(mypins, VI_GATE_ON);
        
        VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);
        
        VI.SetMeasureVRange(mypins, 20.0);
        VI.SetSamplesAverageCount(mypins, 128);
        TMU.SetMeasureMode( mypins, TMU_MEASURE_VOLTAGE );
        
        // TODO remove after driver initialize CMP fix
        VI_DIAGS().RegWrite(mypins, HAWK::AD5560_DPS_REG1, HAWK::AD5560_DPS_REG1_CMP_WE | (0x3 << HAWK::AD5560_DPS_REG1_CMP_OFFSET));      //CMP=Compare DUT Voltage
        
        SetADCConfig(mypins, false);
            
        for(int r_index = 0; r_index < NUM_CALRANGES_V; ++r_index)
        {
            VI.ClearMeasurements(mypins);
            
            std::vector<CPO_STATUS> searchstatus(mypins.GetNumPins());
            std::vector<CPO_STATUS>::iterator it_searchstatus;
                
            for(int calpoint = 0; calpoint < NUM_CALPOINTS_V; ++calpoint)
            {
                const double vforce = cpv_setup[r_index].calpoints[calpoint];
                
                VI.ForceV(mypins, vforce, MAX_V_FV2);
                
                if(cpv_setup[r_index].cpoh)
                {
                    TMU.SetVohVol(mypins, -2.5, cpv_setup[r_index].calpoints[calpoint]);
                }
                else
                {
                    TMU.SetVohVol(mypins, cpv_setup[r_index].calpoints[calpoint], 20.0);
                }
                
                TIME.Wait(0.010);

                VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                
                //Read Comparator output state directly
                regread_result = VI_DIAGS().RegRead(mypins, HAWK::TSU_LB_MODE, 0x0);
                
                int pinindex = 0;
                for(it_searchstatus = searchstatus.begin(); searchstatus.end() != it_searchstatus; ++it_searchstatus, ++pinindex)
                {
                    it_searchstatus->level[calpoint]    = cpv_setup[r_index].calpoints[calpoint];
                    it_searchstatus->step               = 0.010;
                    it_searchstatus->toggled            = false;
                    
                    if(cpv_setup[r_index].cpoh)
                    {
                        it_searchstatus->status  = (regread_result[SITE_1][pinindex] & HAWK::TSU_LB_MODE_CPOH) >> HAWK::TSU_LB_MODE_CPOH_OFFSET;
                    }
                    else
                    {
                        it_searchstatus->status  = (regread_result[SITE_1][pinindex] & HAWK::TSU_LB_MODE_CPOL) >> HAWK::TSU_LB_MODE_CPOL_OFFSET;
                    }
                }

                bool stop_loop = false;
                for(int loops = 0; (25 > loops) && !stop_loop && !using_sim; ++loops)
                {
                    stop_loop = true;
                    it_searchstatus = searchstatus.begin();
                    for(PinMLIter piniter = mypins.Begin(); !piniter.End(); ++piniter, ++it_searchstatus)
                    {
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
                        
                        if((0 != loops) && it_searchstatus->toggled)
                        {
                            //it_searchstatus->step /= 2.0;
                            it_searchstatus->step *= 0.75;
                        }
                        
                        if(cpv_setup[r_index].cpoh)
                        {
                            if(1 == it_searchstatus->status)
                            {
                                it_searchstatus->level[calpoint] -= it_searchstatus->step;
                            }
                            else
                            {
                                it_searchstatus->level[calpoint] += it_searchstatus->step;
                            }

                            TMU.SetVoh(*piniter, it_searchstatus->level[calpoint]);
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
                            
                            TMU.SetVol(*piniter, it_searchstatus->level[calpoint]);
                        }
                    }
                    
                    TIME.Wait(0.01);
                    VI.Wait(mypins);
                    
                    //Read Comparator output state directly
                    regread_result = VI_DIAGS().RegRead(mypins, HAWK::TSU_LB_MODE, 0x0);
                    
                    int pinindex = 0;
                    for(it_searchstatus = searchstatus.begin(); searchstatus.end() != it_searchstatus; ++it_searchstatus, ++pinindex)
                    {
                        int last = it_searchstatus->status;
                        if(cpv_setup[r_index].cpoh)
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
                for(int index = 0; index < NUM_CALPOINTS_V; ++index)
                {
                    (*i2)[index] = cpv_setup[r_index].calpoints[index];
                }
            }
            
            VI.ReadMeasureSamples(mypins, vmeas, simresults);
            
            int pinindex = 0;
            it_searchstatus = searchstatus.begin();
            utl_IPinML ipins = UTL_GetInternalPinML(mypins);
            utl_IPinMLIter pinIter = ipins.Begin();
            for (RWFloatS2DIter i2 = vmeas[SITE_1].Begin(); !i2.End(); ++pinIter, ++i2, ++pinindex, ++it_searchstatus)
            {
                const int slotnr = (*pinIter).GetBoardSlot();
                const int channr = (*pinIter).GetBoardChannel();
                    
                const double vmeas20 = (*i2)[0];
                const double vmeas80 = (*i2)[1];
                
                const double level20 = it_searchstatus->level[0];
                const double level80 = it_searchstatus->level[1];
                
                const double exp20 = cpv_setup[r_index].calpoints[0];
                const double exp80 = cpv_setup[r_index].calpoints[1];
                
                Cosmos::ArrayOfDouble cal_cpo;
                double gain;
                double offset;
                
                bool chan_pass = true;
                
                gain = (level80 - level20) / (vmeas80 - vmeas20);
                offset = (level20 - vmeas20) * gain;
                
                if(cpv_setup[r_index].cpoh)
                {
                    VIS72_VI_CAL_SUPPORT::AccessCalValues(
                            slotnr,
                            channr,
                            VIS72::CAL::CAL_STRUCT_DPS_CPV,
                            VIS72::CAL::CAL_RANGE_DPS_CPH_RANGE_V,
                            cal_cpo,
                            false);
                }
                else
                {
                    VIS72_VI_CAL_SUPPORT::AccessCalValues(
                            slotnr,
                            channr,
                            VIS72::CAL::CAL_STRUCT_DPS_CPV,
                            VIS72::CAL::CAL_RANGE_DPS_CPL_RANGE_V,
                            cal_cpo,
                            false);
                }
                
                gain = gain * DPS_CP_RANGE_GAIN_DFLT_V;
                offset = offset + DPS_CP_RANGE_OFFSET_DFLT_V;
                
                chan_pass &= DLOG::DLog(
                        TESTNR_CP + (r_index * 10) + 0, 
                        slotnr, 
                        channr, 
                        vmeas20, 
                        exp20,
                        exp20 + DPS_CP_RANGE_HI_OFFSET_MIN ,
                        exp20 + DPS_CP_RANGE_HI_OFFSET_MAX,
                        DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_VOLT, CPOV_TestNames[r_index][0]);

                chan_pass &= DLOG::DLog(
                        TESTNR_CP + (r_index * 10) + 1, 
                        slotnr, 
                        channr, 
                        vmeas80, 
                        exp80,
                        exp80 + DPS_CP_RANGE_HI_OFFSET_MIN ,
                        exp80 + DPS_CP_RANGE_HI_OFFSET_MAX,
                        DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_VOLT, CPOV_TestNames[r_index][1]);
                
                chan_pass &= DLOG::DLog(
                        TESTNR_CP + (r_index * 10) + 2, 
                        slotnr, 
                        channr, 
                        level20,
                        exp20,
                        exp20 + DPS_CP_RANGE_HI_OFFSET_MIN ,
                        exp20 + DPS_CP_RANGE_HI_OFFSET_MAX,
                        DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_VOLT, CPOV_TestNames[r_index][2]);
                
                chan_pass &= DLOG::DLog(
                        TESTNR_CP + (r_index * 10) + 3, 
                        slotnr, 
                        channr, 
                        level80,
                        exp80,
                        exp80 + DPS_CP_RANGE_HI_OFFSET_MIN ,
                        exp80 + DPS_CP_RANGE_HI_OFFSET_MAX,
                        DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_VOLT, CPOV_TestNames[r_index][3]);
                
                chan_pass &= DLOG::DLog(
                        TESTNR_CP + (r_index * 10) + 4, 
                        slotnr, 
                        channr, 
                        gain, 
                        DPS_CP_RANGE_GAIN_DFLT_V,
                        DPS_CP_RANGE_HI_GAIN_MIN,
                        2.0,
                        DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_NONE, CPOV_TestNames[r_index][4]);
                
                chan_pass &= DLOG::DLog(
                        TESTNR_CP + (r_index * 10) + 5, 
                        slotnr, 
                        channr, 
                        offset, 
                        DPS_CP_RANGE_OFFSET_DFLT_V,
                        DPS_CP_RANGE_HI_OFFSET_MIN ,
                        DPS_CP_RANGE_HI_OFFSET_MAX,
                        DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_VOLT, CPOV_TestNames[r_index][5]);
                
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
                            "CPOV Calibration Gain",
                            "CPOV Gain must not exceed 1.0.");
                }
                
                if(!chan_pass)
                {
                    SetCPOVCal_Fail(slotnr);
                    calstatus = DIAGSTATUS_FAIL;
                }
                else
                {
                    cal_cpo[0] = gain;
                    cal_cpo[1] = offset;
                    
                    if(cpv_setup[r_index].cpoh)
                    {
                        VIS72_VI_CAL_SUPPORT::AccessCalValues(
                                slotnr,
                                channr,
                                VIS72::CAL::CAL_STRUCT_DPS_CPV,
                                VIS72::CAL::CAL_RANGE_DPS_CPH_RANGE_V,
                                cal_cpo,
                                true);
                    }
                    else
                    {
                        VIS72_VI_CAL_SUPPORT::AccessCalValues(
                                slotnr,
                                channr,
                                VIS72::CAL::CAL_STRUCT_DPS_CPV,
                                VIS72::CAL::CAL_RANGE_DPS_CPL_RANGE_V,
                                cal_cpo,
                                true);
                    }
                }
            }
            VI.ClearMeasurements(mypins);
        }
        
        SetADCConfig(mypins, true);
        
        VI.ForceV(mypins, 0.0, VIS72::VI::MAX_V_FV2);        
        VI.Gate(mypins, VI_GATE_OFF_HIZ);
        VI.Disconnect(mypins);
    }
    
    return calstatus;
}
