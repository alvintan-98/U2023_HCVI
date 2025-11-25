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
/// \file     vis72_vi_cal_pcl_simi.cpp
/// \brief    VIS72 VI Calibration PCL SIMI (Source current measure current) (and CutOff Voltage)
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <vector>
#include <math.h>

#include "vis72_vi_cal.h"
#include "VIS72CalData.h"
#include "vi/support/pmvi/idriver/vis72_vi_cal_support.h"   // for cal support functions

// These header files include various API's useful for diagnostics.
#include <stdarg.h>
#include <stdexcept>
#include "testerbus/resource/SlotRsrcIter.h"

using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace LTXC::PHX_VIS72;
using namespace VIS72::VI;
using namespace VIS72::CAL;
using namespace LTXC::PHX_VIS72::SEG1;

namespace
{
    // CAL POINTS
    const int NUM_IRANGES = 3;
    const int MAX_CALPOINTS_PER_RANGE = 2;
    const int NUM_CALPOINTS = NUM_IRANGES * MAX_CALPOINTS_PER_RANGE;    
    
    struct MI_CAL_SETUP
    {
        double                      irange;
        double                      imin;
        double                      vforce;
        double                      vrange;
        double                      settletime;
        CAL_RANGE_INDEX             cal_rangeindex;
        int                         num_calpoints;
        double                      calpoints[MAX_CALPOINTS_PER_RANGE];
        int                         numIteration;
    };
    
    const MI_CAL_SETUP calsetup[NUM_IRANGES] =
    {
        {   
            0.2,
            0.01,
            -0.1,
            MAX_V_FV0, 
            0.1,
            CAL_RANGE_PCL_MI_RANGE_200_mA,
            2, { 20e-3, 160.0e-3}, 1
        },
        {   
            -0.2, 
            -0.01,
            0.1,
            MAX_V_FV1, 
            0.1,
            CAL_RANGE_PCL_MI_RANGE_500_mA,
            2, { -20e-3, -160.0e-3}, 1
        },
        {   
            -1.0, 
            -0.02,
            0.0,
            MAX_V_FV0, 
            0.1,
            CAL_RANGE_PCL_MI_RANGE_1000_mA,
            2, { -40e-3, -800.0e-3}, 8
        },
    };
}


/* General note on this calibrations:
 * This calibration calibrates the PCL by sourcing or sinking current to/from the DPS of the same channel.
 * This means that both the PCL and DPS need to be connected, which is normally not allowed for the user.
 * To accomplish this, the PCl is controlled by API calls, while the DPS is controlled using register commands.
 */
LTXC::DCVAPI::DiagStatus VIS72_VI_cal::Calibrate_PCL_SIMI()
{
    UTL::PinML mypins = UTL_VOID;
    LTXC::DCVAPI::DiagStatus calstatus = DIAGSTATUS_PASS;
    
    DLOG::DLogTestTitle("PMVI FIMI Calibration", m_Param_TN_START, m_Param_TN_END);
    
    // TEST NUMBERS
    const unsigned int TESTNR_SI    = TN_OFFSET_PCL_SI;
    const unsigned int TESTNR_MI    = TN_OFFSET_PCL_MI;
    
    const int boardRelays = ( VIS72::VI::REL_CON_LS_GND  );
    IntM1D status;
    
    DCVSelectMode(SELECT_PER_PVM);
    
    std::set<int> chansdone;
    
    while( DCVSelectNextPins(mypins) )
    {
        // Filter the PCL channels that actually needs to be tested since 
        // the PCl is shared across 4 channels
        // Near the end of the loop, all channels connected to the same PCl 
        // are added to this set.
        PinML skippins;
        utl_IPinML ipins = UTL_GetInternalPinML(mypins);
        int i = 0;
        for(utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter, ++i)
        {
            PinM pin = mypins[i];
            const int slotnr = (*pinIter).GetBoardSlot();
            const int channr = (*pinIter).GetBoardChannel();
            if(chansdone.end() != chansdone.find((slotnr * 1000) + channr))
            {
                skippins += pin;
            }
        }
        
        mypins -= skippins;        
        if(0 == mypins.GetNumPins())
        {
            continue;
        }
        
        std::vector<VIS72CalData*> vis72CaldataAll;
        const Core::Resource groupRsrc(ipins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
            int slot = sItr.getSlotId();
            VIS72CalData *vis72Caldata = dynamic_cast<VIS72CalData*>(Core::InstrCal::findCalTable(slot));
            if (vis72Caldata == 0)
                COSMOS_THROW(Cosmos::RuntimeError, "VIS72 PCL Calibration", "Cannot obtain cal data instance.");
            vis72CaldataAll.push_back(vis72Caldata);
        }

        SetADCConfig(mypins, false);
        
        for(int ir_index = 0; ir_index < NUM_IRANGES; ++ir_index)
        {
            for(int currIteration = 0; currIteration < calsetup[ir_index].numIteration; ++currIteration)
            {
                int exp_meas_count = 2 * calsetup[ir_index].num_calpoints; 
                UnsignedM1D measure_count(mypins.GetNumPins(), exp_meas_count);
                FloatM2D vi_meas(mypins.GetNumPins(), exp_meas_count, 0);
                FloatM2D simresults (mypins.GetNumPins(), exp_meas_count);

                const int vforcehex = (static_cast<unsigned int>(static_cast<int>((((calsetup[ir_index].vforce + 2.5)/(22.5)) * 0xFFFF) + 0.5)));

                for (RWFloatS2DIter i2 = simresults[SITE_1].Begin(); !i2.End(); ++i2) 
                {
                    for(int index = 0; index < calsetup[ir_index].num_calpoints; ++index)
                    {
                        (*i2)[(2*index)  ] = calsetup[ir_index].calpoints[index];
                        (*i2)[(2*index)+1] = -(*i2)[(2*index)];
                    }
                }

                // combining the PCL and DPS on the same channel can cause the PCL to disconnect on spikes.
                // To prevent this, the DPS current range is dropped back to 25mA 
                // to ensure no big currents are running and (big) voltage spikes are avoided
                VI_DIAGS().RegWrite(mypins, HAWK::AD5560_DPS_REG1, VIS72::VI::AD5560::AD5560_DPS_REG1_CMP_I | HAWK::AD5560_DPS_REG1_CMP_WE );
                VI_DIAGS().RegWrite(
                        mypins, 
                        HAWK::AD5560_DPS_REG1, 
                        (0x4 << HAWK::AD5560_DPS_REG1_I_OFFSET) | 
                        HAWK::AD5560_DPS_REG1_I_WE );

                TIME.Wait( 0.01 );
                VI.Gate(mypins, VI_GATE_OFF_HIZ);
                TIME.Wait( 0.01 );

                /* Disconnect the pins before any setting can be made */
                VI.Disconnect(mypins);
                TIME.Wait( 0.01 );

                SetBoardRelay( mypins, (VIS72::VI::VIS72_BOARD_RELAYS) ( boardRelays ), true );

                // clear PCL alarms
                VI_DIAGS().RegWrite(
                        mypins, 
                        HAWK::PCL_STATUS, 
                        HAWK::PCL_STATUS_ALM        |
                        HAWK::PCL_STATUS_PCL_OVLD   |                        
                        HAWK::PCL_STATUS_ALM_WE     |
                        HAWK::PCL_STATUS_PCL_OVLD_WE);

                VI.ForceI( mypins, calsetup[ir_index].irange / 2, calsetup[ir_index].irange );

                TIME.Wait( 0.01 );

                // Set the DPS MI Gain setting (0x2)
                VI_DIAGS().RegWrite(
                        mypins, 
                        HAWK::AD5560_SYS_CTRL, 
                        (0x2 << HAWK::AD5560_SYS_CTRL_GAIN_OFFSET) | 
                        HAWK::AD5560_SYS_CTRL_GAIN_WE);

                if(CAL_RANGE_PCL_SI_RANGE_500_mA == calsetup[ir_index].cal_rangeindex)
                {
                    // - Gates the DPS on
                    // - Sets current Range 500mA
                    // - Sets MI mode
                    VI_DIAGS().RegWrite(
                            mypins, 
                            HAWK::AD5560_DPS_REG1, 
                            HAWK::AD5560_DPS_REG1_SW_INH            |   // Gate On
                            (0x5 << HAWK::AD5560_DPS_REG1_I_OFFSET) |   // IR 500mA
                            (0x9 << HAWK::AD5560_DPS_REG1_ME_OFFSET)|   // MI Mode, Enable MeasOut
                            HAWK::AD5560_DPS_REG1_SW_INH_WE         |
                            HAWK::AD5560_DPS_REG1_I_WE              |
                            HAWK::AD5560_DPS_REG1_ME_WE             );
                }
                else
                {
                    // - Gates the DPS on
                    // - Sets current Range 1A
                    // - Sets MI mode
                    VI_DIAGS().RegWrite(
                            mypins, 
                            HAWK::AD5560_DPS_REG1, 
                            HAWK::AD5560_DPS_REG1_SW_INH            |   // Gate On
                            (0x6 << HAWK::AD5560_DPS_REG1_I_OFFSET) |   // IR 1A
                            (0x9 << HAWK::AD5560_DPS_REG1_ME_OFFSET)|   // MI Mode, Enable MeasOut
                            HAWK::AD5560_DPS_REG1_SW_INH_WE         |
                            HAWK::AD5560_DPS_REG1_I_WE              |
                            HAWK::AD5560_DPS_REG1_ME_WE             );
                }

                // Set Force Voltage value
                VI_DIAGS().RegWrite( mypins, HAWK::AD5560_FIN_DAC_X1, vforcehex );
                TIME.Wait( 0.5 );

                VI.Connect( mypins, VI_TO_DUT, VI_MODE_LOCAL );
                VI.ConnectDZ( mypins, VI_MODE_LOCAL);
                TIME.Wait( 0.01 );

                VI.Gate( mypins, VI_GATE_ON );
                TIME.Wait( 0.01 );

                // Set DPS Average count to 128
                VI_DIAGS().RegWrite(
                        mypins, 
                        HAWK::DPS_MEASURE_CONFIG, 
                        (0x7 << HAWK::DPS_MEASURE_CONFIG_AVG_COUNT_OFFSET)  |
                        HAWK::DPS_MEASURE_CONFIG_AVG_COUNT_WE               );

                // Set PCL Average count to 128
                VI.SetSamplesAverageCount(mypins, 128);

                status = VI_DIAGS().RegRead(mypins, HAWK::PCL_ALARM);
                if(0x0 != status)
                {
                    std::cout << "ALARM: 0x" << std::hex << status[SITE_1] << std::dec <<std::endl;
                    status = VI_DIAGS().RegRead(mypins, HAWK::PCL_STATUS);
                    std::cout << "STATUS: 0x" << std::hex << status[SITE_1] << std::dec <<std::endl;
                }

                // measure all the points
                for(int calpoint = 0; calpoint < calsetup[ir_index].num_calpoints; ++calpoint )
                {
                    VI.ForceI(mypins, calsetup[ir_index].calpoints[calpoint] , calsetup[ir_index].irange);
                    TIME.Wait( 0.2 );

                    // Trigger a PCL measurement
                    VI.StartMeasure(mypins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
                    TIME.Wait( 0.03 );

                    // Trigger a DPS measurement
                    VI_DIAGS().RegWrite(
                            mypins, 
                            HAWK::START_MEASUREMENT, 
                            HAWK::START_MEASUREMENT_DPS     |
                            HAWK::START_MEASUREMENT_DPS_WE  );

                    VI.Wait( mypins );
                    TIME.Wait( 0.02 );
                }
                
                // combining the PCL and DPS on the same channel can cause the PCL to disconnect on spikes.
                // To prevent this, the DPS current range is dropped back to 25mA 
                // to ensure no big currents are running and (big) voltage spikes are avoided
                VI_DIAGS().RegWrite(
                        mypins, 
                        HAWK::AD5560_DPS_REG1, 
                        (0x4 << HAWK::AD5560_DPS_REG1_I_OFFSET) | 
                        HAWK::AD5560_DPS_REG1_I_WE );

                // Switch off the DPS
                VI_DIAGS().RegWrite(
                            mypins, 
                            HAWK::AD5560_DPS_REG1, 
                            0x0                                     |   // Gate Off
                            HAWK::AD5560_DPS_REG1_SW_INH_WE         );

                // check number of samples
                VI.ReadMeasureCount(mypins, measure_count, exp_meas_count);
                if(exp_meas_count != measure_count[SITE_1])
                {
                    //COSMOS_THROW(Cosmos::RuntimeError, "VIS72 VI FVMI Calibration", "Unexpected number of measure samples");  
                }


                if(0 == currIteration)
                {
                    for (int i = 0; i < vis72CaldataAll.size(); i++) {
                        vis72CaldataAll[i]->useDefaults += VIS72CalData::PCL_MI;
                    }
                }

                // collect the results
                VI.ReadMeasureSamples(mypins, vi_meas, simresults);

                for (int i = 0; i < vis72CaldataAll.size(); i++) {
                    vis72CaldataAll[i]->useDefaults -= VIS72CalData::PCL_MI;
                }

                // clear old results
                VI.ClearMeasurements(mypins);

                FloatM1D dpsMVOpen( mypins.GetNumPins() );
                // do the Open Voltage Cal in Q4lo only. Only one PCl level dac for all ranges
                if(CAL_RANGE_PCL_SI_RANGE_500_mA == calsetup[ir_index].cal_rangeindex)
                {
                    VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_SAMPLES);

                    TIME.Wait( 0.01 );

                    VI.ReadMeasureAverage(mypins, dpsMVOpen, -0.125 );

                    // clear old results
                    VI.ClearMeasurements(mypins);
                }

                int pinindex = 0;
                utl_IPinML ipins = UTL_GetInternalPinML(mypins);
                utl_IPinMLIter pinIter = ipins.Begin();
                for(RWFloatS2DIter i2 = vi_meas[SITE_1].Begin(); !i2.End(); ++pinIter, ++i2, ++pinindex)
                {
                    PinM pin = mypins[pinindex];
                    const int slotnr = (*pinIter).GetBoardSlot();
                    const int channr = (*pinIter).GetBoardChannel();

                    double exp_mi_lo;
                    double exp_mi_hi;
                    double dps_mi_lo;
                    double dps_mi_hi;
                    double pcl_mi_lo;
                    double pcl_mi_hi;
                    double gain_si = 1.0;
                    double offset_si = 0.0;
                    double gain_mi = 1.0;
                    double offset_mi = 0.0;
                    double measv = 0.0;
                    
                    bool chan_pass = true;

                    Cosmos::ArrayOfDouble cal_si(2);
                    Cosmos::ArrayOfDouble cal_mi(2);
                    Cosmos::ArrayOfDouble cal_ov(2);

                    exp_mi_lo = calsetup[ir_index].calpoints[0];
                    exp_mi_hi = calsetup[ir_index].calpoints[1];
                    pcl_mi_lo = (*i2)[0];
                    dps_mi_lo = -(*i2)[1];
                    pcl_mi_hi = (*i2)[2];
                    dps_mi_hi = -(*i2)[3];

                    gain_si = (exp_mi_hi - exp_mi_lo) / (dps_mi_hi - dps_mi_lo);
                    offset_si = exp_mi_lo - (dps_mi_lo * gain_si);

                    if(CAL_RANGE_PCL_MI_RANGE_200_mA == calsetup[ir_index].cal_rangeindex)
                    {
                        offset_si *= -1;
                    }

                    gain_mi = (dps_mi_hi - dps_mi_lo) / (pcl_mi_hi - pcl_mi_lo);
                    offset_mi = dps_mi_lo - (pcl_mi_lo * gain_mi);

                    VIS72_VI_CAL_SUPPORT::AccessCalValues(
                            slotnr, 
                            channr, 
                            VIS72::CAL::CAL_STRUCT_PCL_SI, 
                            calsetup[ir_index].cal_rangeindex, 
                            cal_si,
                            false);

                    VIS72_VI_CAL_SUPPORT::AccessCalValues(
                            slotnr, 
                            channr, 
                            VIS72::CAL::CAL_STRUCT_PCL_MI, 
                            calsetup[ir_index].cal_rangeindex, 
                            cal_mi,
                            false);

                    if(CAL_RANGE_PCL_SI_RANGE_500_mA == calsetup[ir_index].cal_rangeindex)
                    {
                        VIS72_VI_CAL_SUPPORT::AccessCalValues(
                                slotnr, 
                                channr, 
                                VIS72::CAL::CAL_STRUCT_PCL_OV, 
                                CAL_RANGE_PCL_LEV, 
                                cal_ov,
                                false);
                    }

                    if(0 == currIteration)
                    {
                        gain_si = gain_si * PCL_SI_RANGE_GAIN_DFLT;
                        offset_si = PCL_SI_RANGE_OFFSET_DFLT - offset_si;
                        gain_mi = gain_mi * PCL_MI_RANGE_GAIN_DFLT;
                        offset_mi = PCL_MI_RANGE_OFFSET_DFLT + offset_mi;
                    }
                    else
                    {
                        gain_si = gain_si * cal_si[0];
                        offset_si = cal_si[1] - offset_si;
                        gain_mi = gain_mi * cal_mi[0];
                        offset_mi = cal_mi[1] + offset_mi;
                    }

                    cal_si[0] = gain_si;
                    cal_si[1] = offset_si;
                    cal_mi[0] = gain_mi;
                    cal_mi[1] = offset_mi;

                    if(CAL_RANGE_PCL_SI_RANGE_500_mA == calsetup[ir_index].cal_rangeindex)
                    {
                        measv = dpsMVOpen[SITE_1][pinindex];
                        cal_ov[0] = 1.0;
                        cal_ov[1] = (-PCL_SET_LEVEL_DFLT) - measv;
                    }
                    
                    // store calfactors in hardware, needed for the next range or next iteration
                    switch(calsetup[ir_index].cal_rangeindex)
                    {
                        case CAL_RANGE_PCL_SI_RANGE_500_mA:
                        {
                            unsigned int gain_hexval = static_cast<unsigned int>(static_cast<int>((gain_si * PCL_SI_RANGE_500_mA_GAIN_REF) + 0.5)) & 0xFFFF;
                            unsigned int offset_hexval = static_cast<unsigned int>(static_cast<int>((fabs(offset_si) / PCL_SI_RANGE_500_mA_OFFSET_LSB) + 0.5)) & 0x7FFF;
                            if(0 > offset_si)
                            {
                                offset_hexval = 0x10000 - offset_hexval;
                            }
                            VI_DIAGS().RegWrite(pin, HAWK::PCL_Q4_LO_GAIN, gain_hexval);
                            VI_DIAGS().RegWrite(pin, HAWK::PCL_Q4_LO_OFFSET, offset_hexval);
                            break;
                        }
                        case CAL_RANGE_PCL_SI_RANGE_1000_mA:
                        {
                            unsigned int gain_hexval = static_cast<unsigned int>(static_cast<int>((gain_si * PCL_SI_RANGE_1000_mA_GAIN_REF) + 0.5)) & 0xFFFF;
                            unsigned int offset_hexval = static_cast<unsigned int>(static_cast<int>((fabs(offset_si) / PCL_SI_RANGE_1000_mA_OFFSET_LSB) + 0.5)) & 0x7FFF;
                            if(0 > offset_si)
                            {
                                offset_hexval = 0x10000 - offset_hexval;
                            }
                            VI_DIAGS().RegWrite(pin, HAWK::PCL_Q4_HI_GAIN, gain_hexval);
                            VI_DIAGS().RegWrite(pin, HAWK::PCL_Q4_HI_OFFSET, offset_hexval);
                            break;
                        }
                        case CAL_RANGE_PCL_SI_RANGE_200_mA:
                            break;
                        default:
                            break;
                    }
                    
                    if(currIteration == (calsetup[ir_index].numIteration - 1))
                    {
                        std::ostringstream cmd;
                        cmd << "SI Gain  : IRange " << calsetup[ir_index].irange << "A";

                        chan_pass &= DLOG::DLog(
                                TESTNR_SI + (ir_index * 10) + 0, slotnr, channr,
                                cal_si[0], 1.0, 
                                PCL_SI_RANGE_1000_mA_GAIN_MIN, 
                                PCL_SI_RANGE_1000_mA_GAIN_MAX,
                                DLOG::DLOG_SCALE_AUTO, 
                                DLOG::DLOG_UNIT_NONE,
                                cmd.str().c_str());

                        cmd.str("");
                        cmd << "SI Offset: IRange "<< calsetup[ir_index].irange << "A";

                        if(CAL_RANGE_PCL_MI_RANGE_200_mA == calsetup[ir_index].cal_rangeindex)
                        {
                            chan_pass &= DLOG::DLog(
                                TESTNR_SI + (ir_index * 10) + 1, slotnr, channr,
                                cal_si[1], 0.0, 
                                -calsetup[ir_index].irange / 10, 
                                calsetup[ir_index].irange / 10,
                                DLOG::DLOG_SCALE_AUTO, 
                                DLOG::DLOG_UNIT_AMP,
                                cmd.str().c_str());
                        }
                        else
                        {
                            chan_pass &= DLOG::DLog(
                                TESTNR_SI + (ir_index * 10) + 1, slotnr, channr,
                                cal_si[1], 0.0, 
                                calsetup[ir_index].irange / 10, 
                                -calsetup[ir_index].irange / 10,
                                DLOG::DLOG_SCALE_AUTO, 
                                DLOG::DLOG_UNIT_AMP,
                                cmd.str().c_str());
                        }

                        cmd.str("");;
                        cmd << "MI Gain  : IRange " << calsetup[ir_index].irange << "A";

                        chan_pass &= DLOG::DLog(
                                TESTNR_MI + (ir_index * 10) + 0, slotnr, channr,
                                cal_mi[0], 1.0, 0.0, +2.0,
                                DLOG::DLOG_SCALE_AUTO, 
                                DLOG::DLOG_UNIT_NONE,
                                cmd.str().c_str());

                        cmd.str("");
                        cmd << "MI Offset: IRange " << calsetup[ir_index].irange << "A";

                        chan_pass &= DLOG::DLog(
                                TESTNR_MI + (ir_index * 10) + 1, slotnr, channr,
                                cal_mi[1], 0.0, 
                                PCL_MI_RANGE_1000_mA_OFFSET_MIN, 
                                PCL_MI_RANGE_1000_mA_OFFSET_MAX,
                                DLOG::DLOG_SCALE_AUTO, 
                                DLOG::DLOG_UNIT_AMP,
                                cmd.str().c_str());

                        if(CAL_RANGE_PCL_SI_RANGE_500_mA == calsetup[ir_index].cal_rangeindex)
                        {
                            cmd.str("");
                            cmd << "Open Voltage Offset";

                            chan_pass &= DLOG::DLog(
                                    TESTNR_MI + (ir_index * 10) + 2, slotnr, channr,
                                    cal_ov[1], 0.0, 
                                    PCL_LEV_OFFSET_MIN, 
                                    PCL_LEV_OFFSET_MAX,
                                    DLOG::DLOG_SCALE_AUTO, 
                                    DLOG::DLOG_UNIT_VOLT,
                                    cmd.str().c_str());                        
                        }
                    }
                    
                    if(!chan_pass)
                    {
                        SetSIMICal_Fail(slotnr);
                        calstatus = DIAGSTATUS_FAIL;

                        // set cal values for all 4 pcl channels
                        for(int ch = (8 * (int)(channr / 8)) + (channr % 2); ch < (channr + 8); ch+=2)
                        {
                            chansdone.insert((slotnr * 1000) + ch);
                        }
                    }
                    else
                    {
                        // set cal values for all 4 pcl channels
                        for(int ch = (8 * (int)(channr / 8)) + (channr % 2); ch < (channr + 8); ch+=2)
                        {
                            chansdone.insert((slotnr * 1000) + ch);

                            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                                    slotnr, 
                                    ch, 
                                    VIS72::CAL::CAL_STRUCT_PCL_SI, 
                                    calsetup[ir_index].cal_rangeindex, 
                                    cal_si,
                                    true);

                            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                                    slotnr, 
                                    ch, 
                                    VIS72::CAL::CAL_STRUCT_PCL_MI, 
                                    calsetup[ir_index].cal_rangeindex, 
                                    cal_mi,
                                    true);

                        {
                            // Changes reviewed by Niek Colijn, 2017-03-20.
                            // VProtect is unused (not calibrated).
                            // Mark it inactive, so isValid() will return true.
                            Core::InstrCal *caldata = Core::InstrCal::findCalTable(slotnr);
                            LTXC::PHX_VIS72::VIS72CalData *vis72Caldata =
                                dynamic_cast<LTXC::PHX_VIS72::VIS72CalData *>(caldata);
                            if (vis72Caldata == 0)
                                    COSMOS_THROW(Cosmos::RuntimeError, "VIS72 PCL Calibration", "Cannot obtain cal data instance.");
                            vis72Caldata->vis72_cal_pcl.vProtect.markForUpdate(Core::CalData::Element::Inactive);
                        }

                            if(CAL_RANGE_PCL_SI_RANGE_500_mA == calsetup[ir_index].cal_rangeindex)
                            {
                                VIS72_VI_CAL_SUPPORT::AccessCalValues(
                                        slotnr, 
                                        ch, 
                                        VIS72::CAL::CAL_STRUCT_PCL_OV, 
                                        CAL_RANGE_PCL_LEV, 
                                        cal_ov,
                                        true);
                            }
                        }
                    }
                }
            }
        }
        
        SetADCConfig(mypins, true);
        
        // Switch off the DPS
        VI_DIAGS().RegWrite(
                    mypins, 
                    HAWK::AD5560_DPS_REG1, 
                    0x0                                     |   // Gate Off
                    HAWK::AD5560_DPS_REG1_SW_INH_WE         );
            
        VI.Gate(mypins, VI_GATE_OFF_HIZ);
        VI.Disconnect(mypins);
        VI.ConnectDZ( mypins, VI_MODE_REMOTE);
        
        SetBoardRelay( mypins, (VIS72::VI::VIS72_BOARD_RELAYS) ( boardRelays ), false );
        /* clean up the board relays, so the next test run we have a fresh start */
        cleanUpBoardCalRelays( mypins, getDCVSelectMode() );
        TIME.Wait( 0.1 );
    }
    
    return calstatus;
}
