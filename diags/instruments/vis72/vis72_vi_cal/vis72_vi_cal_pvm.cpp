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
/// \file     vis72_vi_cal_pvm.cpp
/// \brief    VIS72 VI Calibration PVM
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <math.h>
#include <vector>

#include "vis72_vi_cal.h"
#include "VIS72CalData.h"
#include "vi/support/pmvi/idriver/vis72_vi_cal_support.h"   // for cal support functions
#include "include/dev/DcvApiPmu.h"
#include "testerbus/resource/SlotRsrcIter.h"

// These header files include various API's useful for diagnostics.
#include <stdarg.h>
#include <stdexcept>
#include "SYSTEMDiag.h"


using namespace LTXC;
using namespace LTXC::DCVAPI;
using namespace VIS72::VI;
using namespace LTXC::PHX_VIS72;
using namespace LTXC::PHX_VIS72::SEG1;

namespace
{
    // SETTINGS
    const double CAL_TP_PCT         = 0.8; // 80%
    const double CAL_TP_LOW         = 0.0; // 0V
    const double CAL_TP_HIGH_MV0    = CAL_TP_PCT * MAX_V_PVMMV0; // 4.8V
    const double CAL_TP_HIGH_MV1    = CAL_TP_PCT * MAX_V_PVMMV1; // 16V
    
    // CAL POINTS
    const int NUM_CALPOINTS = 4;
    const double CALPOINTS[NUM_CALPOINTS]   = {   CAL_TP_LOW, CAL_TP_HIGH_MV0,   CAL_TP_LOW, CAL_TP_HIGH_MV1};
    const double MVRANGES[NUM_CALPOINTS]    = { MAX_V_PVMMV0,    MAX_V_PVMMV0, MAX_V_PVMMV1,    MAX_V_PVMMV1};
    const double CAL_SPAN_0 = CALPOINTS[1] - CALPOINTS[0];
    const double CAL_SPAN_1 = CALPOINTS[3] - CALPOINTS[2];
    
    // LIMTS
    const double LIMIT_HI_PVM0_GAIN_LOG      = PVM_MV_RANGE_6_V_GAIN_MAX;
    const double LIMIT_LO_PVM0_GAIN_LOG      = PVM_MV_RANGE_6_V_GAIN_MIN;
    const double LIMIT_HI_PVM0_OFFSET_LOG    = PVM_MV_RANGE_6_V_OFFSET_MAX;
    const double LIMIT_LO_PVM0_OFFSET_LOG    = PVM_MV_RANGE_6_V_OFFSET_MIN;
    const double LIMIT_HI_PVM1_GAIN_LOG      = PVM_MV_RANGE_20_V_GAIN_MAX;
    const double LIMIT_LO_PVM1_GAIN_LOG      = PVM_MV_RANGE_20_V_GAIN_MIN;
    const double LIMIT_HI_PVM1_OFFSET_LOG    = PVM_MV_RANGE_20_V_OFFSET_MAX;
    const double LIMIT_LO_PVM1_OFFSET_LOG    = PVM_MV_RANGE_20_V_OFFSET_MIN;
    
    // Test names
    const char* TNAME_PVM_MEAS[NUM_CALPOINTS]  = {
                    "PVM Calibration MV0 0V",
                    "PVM Calibration MV0 4.8V",
                    "PVM Calibration MV1 0V",
                    "PVM Calibration MV1 16V"};
    const char* TNAME_DMM_MEAS[NUM_CALPOINTS]  = {
                    "PVM Calibration DMM 0V",
                    "PVM Calibration DMM 4.8V",
                    "PVM Calibration DMM 0V",
                    "PVM Calibration DMM 16V"};
    const char* TNAME_PVM0_GAIN      = "PVM Calibration MV0 gain";
    const char* TNAME_PVM0_OFFSET    = "PVM Calibration MV0 offset";
    const char* TNAME_PVM1_GAIN      = "PVM Calibration MV1 gain";
    const char* TNAME_PVM1_OFFSET    = "PVM Calibration MV1 offset";
}

LTXC::DCVAPI::DiagStatus VIS72_VI_cal::Calibrate_PVM_MV()
{
    PinML pins;
    PinMLIter it_pins;
    double dmm_results[NUM_CALPOINTS];
    LTXC::DCVAPI::DiagStatus calstatus = DIAGSTATUS_PASS;
    
    // Initialize the DMM
    Init_DMM();
    
    VIS72_DCVMETER m_DMMType = getDMMAvailable();
    
    Cosmos::ArrayOfDouble dmm_used(1);
    dmm_used[0] = getDMMAvailable();
    
    DLOG::DLogTestTitle("PMVI PVM Calibration", m_Param_TN_START, m_Param_TN_END);
    
    // TEST NUMBERS
    const unsigned int TESTNR_PVM    = TN_OFFSET_PVM;
    
    // intern to extern
    const int calRelays =    
        VIS72::VI::REL_CON_BHF_SHF | 
        VIS72::VI::REL_CON_BHS_SHS | 
        VIS72::VI::REL_CON_BLF_SLF | 
        VIS72::VI::REL_CON_BLS_SLS | 
        VIS72::VI::REL_CON_BHG_SHG |
        VIS72::VI::REL_CON_CAL_FRC | 
        VIS72::VI::REL_CON_CAL_SNS |
        VIS72::VI::REL_CON_GRP1_SNS | 
        VIS72::VI::REL_CON_GRP2_SNS |
        VIS72::VI::REL_CON_GRP3_SNS |
        VIS72::VI::REL_CON_RES_HIZ;
    
    DcvPmu* gpmu = new DcvPmu();
    
    DCVSelectMode(SELECT_PER_PVM_PER_BOARD);
    
    if(DCVMETER_NONE == m_DMMType)
    {
        COSMOS_THROW(Cosmos::RuntimeError, "VIS72 VI Calibration", "DCVMeter missing, aborting.");        
    }
    
    DMM().meter_reset();
    DMM().set_remote();
    DMM().SetInputResistance( 10.0E+09 );
    
    while(DCVSelectNextPins(pins))
    {
        int channel_slot, /*calseg,*/ gpmu_slot;
        FloatM2D simresults (pins.GetNumPins(), NUM_CALPOINTS);
        for (RWFloatS2DIter i2 = simresults[SITE_1].Begin(); !i2.End(); ++i2) 
        {
            for(int index = 0; index < NUM_CALPOINTS; ++index)
            {
                (*i2)[index] = CALPOINTS[index];
            }
        }

        FloatM2D pvm_meas(pins.GetNumPins(), NUM_CALPOINTS, 0.0);

        // select PVM mode
        //VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
        VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
        VI.SetMeasureVRange(pins, 6.0);
        VI.SetSamplesAverageCount(pins, 4096 );

        DMM().set_remote();
        DMM().SetInputResistance( 10.0E+09 );

        //1.    For each hawk-cal-segment
        utl_IPinML ipins = UTL_GetInternalPinML(pins);
        utl_IPinMLIter pinIter = ipins.Begin();
        channel_slot = (*pinIter).GetBoardSlot();
        //calseg = int((*pinIter).GetBoardChannel() / 24);
        gpmu_slot = getTHCtlForSlot(channel_slot);

        DMM().ConnectDVMVoltage(channel_slot);
        DMM().set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_NULL_RATE, 1e-5);

        // init the THCTL pmu
        gpmu->init(gpmu_slot);

        // Force 20 mA
        gpmu->force(gpmu_slot, 1, 0.0, 16.0, 0.2, 0.1, DcvPmu::ForceVoltage);
        // Close K11
        gpmu->close_relay_cal_bus(gpmu_slot, 1);
        // Open K47, K5 that are closed under close_relay_cal_bus()
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_MLF_BLF_N", false); // K47
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_MHF_BHF_N", false); // K5

        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_VLF_GND", false); // K15
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_VLF_BLF", false); // K14
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_VLS_BLS_N", true); // K48
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "VHS_BHS_N", true); //K9
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "VHF_BHF", true); //K11
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHF_DHF_N", false); // K42
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLF_DLF_N", false); // K43
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_BLF_DLF", false); // K2
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_BHF_DHF", false); // K3
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLS_DLF_N", true); // K44
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHS_DHF_N", true); // K41

        SetCalibrationRelay( 
                pins, 
                (VIS72::VI::VIS72_CALIBRATION_RELAYS) 
                (  
                    VIS72::VI::REL_CON_BHF_SHF | 
                    VIS72::VI::REL_CON_BHS_SHS | 
                    VIS72::VI::REL_CON_BLS_SLS | 
                    VIS72::VI::REL_CON_BHG_SHG
                ), 
                true );

        TIME.Wait(0.001); // 1 milli seconds

        SetCalibrationRelay( 
                pins, 
                (VIS72::VI::VIS72_CALIBRATION_RELAYS) 
                (  
                    VIS72::VI::REL_CON_CAL_FRC | 
                    VIS72::VI::REL_CON_CAL_SNS |
                    VIS72::VI::REL_CON_GRP1_SNS | 
                    VIS72::VI::REL_CON_GRP2_SNS |
                    VIS72::VI::REL_CON_GRP3_SNS |
                    VIS72::VI::REL_CON_RES_HIZ
                ), 
                true );

        TIME.Wait(0.1); // 1 milli seconds

        // Activate DAC value for the force
        gpmu->gate_on(gpmu_slot, 1);
        TIME.Wait(0.1); // 100 milli seconds 

        SetADCConfig(pins, false);
        
        // measure all the points
        for(int calpoint = 0; calpoint < NUM_CALPOINTS; ++calpoint )
        {
            VI.SetMeasureVRange(pins, MVRANGES[calpoint]);

            if(10.0 < CALPOINTS[calpoint])
            {
                DMM().set_meter_config(
                        DcvMeter::DCVM_VOLTS_DC,
                        DcvMeter::DCVM_100_V,
                        DcvMeter::DCVM_NULL_RATE,
                        1e-4 );
            }

            gpmu->force(gpmu_slot, 1, CALPOINTS[calpoint], 16.0, 0.2, 0.1, DcvPmu::ForceVoltage);
            TIME.Wait(0.2);

            // Measure current with DMM
            DMM().make_meter_measurement(dmm_results[calpoint], CALPOINTS[calpoint]);
            
            // PVM
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);
            // wait for measurement done
            VI.Wait(pins);
        }
        
        std::vector<VIS72CalData*> vis72CaldataAll;
        const Core::Resource groupRsrc(ipins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
            int slot = sItr.getSlotId();
            VIS72CalData *vis72Caldata = dynamic_cast<VIS72CalData*>(Core::InstrCal::findCalTable(slot));
            if (vis72Caldata == 0)
                COSMOS_THROW(Cosmos::RuntimeError, "VIS72 VI Calibration", "Cannot obtain cal data instance.");
            vis72Caldata->useDefaults += VIS72CalData::PVM_MV;
            vis72CaldataAll.push_back(vis72Caldata);
        }

        SetADCConfig(pins, true);

        VI.ReadMeasureSamples(pins, pvm_meas, simresults);

        int pinindex = 0;
        pinIter = ipins.Begin();
        for(RWFloatS2DIter i2 = pvm_meas[SITE_1].Begin(); !i2.End(); ++pinIter, ++i2, ++pinindex)
        {
            // calc vars
            double vi_pvm_meas[NUM_CALPOINTS];
            double vi_pvm_meas_corrected[NUM_CALPOINTS];

            // gain.offset vars
            double pvm0_gain, pvm0_offset;
            double pvm1_gain, pvm1_offset;

            const int slotnr = (*pinIter).GetBoardSlot();
            const int channr = (*pinIter).GetBoardChannel();

            Cosmos::ArrayOfDouble cal_pvm0;
            Cosmos::ArrayOfDouble cal_pvm1;
            
            bool chan_pass = true;

            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                    slotnr, 
                    channr, 
                    VIS72::CAL::CAL_STRUCT_PVM_MV, 
                    VIS72::CAL::CAL_RANGE_PVM_MV_RANGE_6_V, 
                    cal_pvm0,
                    false);

            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                    slotnr, 
                    channr, 
                    VIS72::CAL::CAL_STRUCT_PVM_MV, 
                    VIS72::CAL::CAL_RANGE_PVM_MV_RANGE_20_V, 
                    cal_pvm1,
                    false);

            if((2 != cal_pvm0.size()) || (2 != cal_pvm1.size()))
            {
                COSMOS_THROW(Cosmos::RuntimeError, "VIS72 VI FVMV Calibration", "Unexpected number of calibration values in array");
                SetPVMCal_Fail(slotnr);
                return DIAGSTATUS_FAIL;
            }

            // always start from default factors
            pvm0_gain    = PVM_MV_RANGE_GAIN_DFLT;
            pvm0_offset  = PVM_MV_RANGE_OFFSET_DFLT;
            pvm1_gain    = PVM_MV_RANGE_GAIN_DFLT;
            pvm1_offset  = PVM_MV_RANGE_OFFSET_DFLT;

            // MV values
            vi_pvm_meas[0] = (*i2)[0];
            vi_pvm_meas[1] = (*i2)[1];
            vi_pvm_meas[2] = (*i2)[2];
            vi_pvm_meas[3] = (*i2)[3];

            // correct MV with DMM error
            vi_pvm_meas_corrected[0] = vi_pvm_meas[0] - (dmm_results[0] - CALPOINTS[0]);
            vi_pvm_meas_corrected[1] = vi_pvm_meas[1] - (dmm_results[1] - CALPOINTS[1]);
            vi_pvm_meas_corrected[2] = vi_pvm_meas[2] - (dmm_results[2] - CALPOINTS[2]);
            vi_pvm_meas_corrected[3] = vi_pvm_meas[3] - (dmm_results[3] - CALPOINTS[3]);

            // Gain/Offset calc
            if((NEAR_NULL_ERROR_VALUE < fabs(dmm_results[1] - dmm_results[0])) &&
                    (NEAR_NULL_ERROR_VALUE < fabs(dmm_results[3] - dmm_results[2])))
            {
                if(NEAR_NULL_ERROR_VALUE < fabs(vi_pvm_meas[1] - vi_pvm_meas[0]))
                {
                    pvm0_gain   *= (dmm_results[1] - dmm_results[0]) / (vi_pvm_meas[1] - vi_pvm_meas[0]);
                    pvm0_offset -= vi_pvm_meas_corrected[0];
                }
                else
                {
                    chan_pass &= DLOG::DLogFailMessage(
                            slotnr, channr, TESTNR_PVM,
                            "PVM Calibration MV0",
                            "Measured values are too close, calibration not modified");
                }

                if(NEAR_NULL_ERROR_VALUE < fabs(vi_pvm_meas[3] - vi_pvm_meas[2]))
                {
                    pvm1_gain   *= (dmm_results[3] - dmm_results[2]) / (vi_pvm_meas[3] - vi_pvm_meas[2]);
                    pvm1_offset -= vi_pvm_meas_corrected[2];
                }
                else
                {
                    chan_pass &= DLOG::DLogFailMessage(
                            slotnr, channr, TESTNR_PVM,
                            "PVM Calibration MV1",
                            "Measured values are too close, calibration not modified");
                }
            }
            else
            {
                chan_pass &= DLOG::DLogFailMessage(
                        slotnr, channr, TESTNR_PVM,
                        "PVM Calibration",
                        "Measured DMM values are too close, calibration not modified");
            }

            // Datalog MV0 gain
            chan_pass &= DLOG::DLog(
                    TESTNR_PVM + 0, slotnr, channr, 
                    pvm0_gain, PVM_MV_RANGE_GAIN_DFLT,
                    LIMIT_LO_PVM0_GAIN_LOG, LIMIT_HI_PVM0_GAIN_LOG,
                    DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_NONE, TNAME_PVM0_GAIN);

            // Datalog MV0 offset
            chan_pass &= DLOG::DLog(
                    TESTNR_PVM + 1, slotnr, channr, 
                    pvm0_offset, PVM_MV_RANGE_OFFSET_DFLT,
                    LIMIT_LO_PVM0_OFFSET_LOG, LIMIT_HI_PVM0_OFFSET_LOG,
                    DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_VOLT, TNAME_PVM0_OFFSET);

            // Datalog MV1 gain
            chan_pass &= DLOG::DLog(
                    TESTNR_PVM + 2, slotnr, channr, 
                    pvm1_gain, PVM_MV_RANGE_GAIN_DFLT,
                    LIMIT_LO_PVM0_GAIN_LOG, LIMIT_HI_PVM1_GAIN_LOG,
                    DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_NONE, TNAME_PVM1_GAIN);

            // Datalog MV1 offset
            chan_pass &= DLOG::DLog(
                    TESTNR_PVM + 3, slotnr, channr, 
                    pvm1_offset, PVM_MV_RANGE_OFFSET_DFLT,
                    LIMIT_LO_PVM1_OFFSET_LOG, LIMIT_HI_PVM1_OFFSET_LOG,
                    DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_VOLT, TNAME_PVM1_OFFSET);

            // Datalog MV measured values
            for(int calpoint = 0; calpoint < NUM_CALPOINTS; ++calpoint)
            {
                if(MAX_V_PVMMV0 == MVRANGES[calpoint])
                {
                    chan_pass &= DLOG::DLog(
                        TESTNR_PVM + 10 + calpoint, slotnr, channr, 
                        dmm_results[calpoint], CALPOINTS[calpoint],
                        CALPOINTS[calpoint] + PVM_MV_RANGE_6_V_OFFSET_MIN,
                        CALPOINTS[calpoint] + PVM_MV_RANGE_6_V_OFFSET_MAX,
                        DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_VOLT, TNAME_DMM_MEAS[calpoint]);

                    chan_pass &= DLOG::DLog(
                        TESTNR_PVM + 20 + calpoint, slotnr, channr, 
                        vi_pvm_meas_corrected[calpoint], CALPOINTS[calpoint],
                        CALPOINTS[calpoint] + PVM_MV_RANGE_6_V_OFFSET_MIN,
                        CALPOINTS[calpoint] + PVM_MV_RANGE_6_V_OFFSET_MAX,
                        DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_VOLT, TNAME_PVM_MEAS[calpoint]);
                }
                else
                {
                    chan_pass &= DLOG::DLog(
                        TESTNR_PVM + 10 + calpoint, slotnr, channr, 
                        dmm_results[calpoint], CALPOINTS[calpoint],
                        CALPOINTS[calpoint] + PVM_MV_RANGE_20_V_OFFSET_MIN,
                        CALPOINTS[calpoint] + PVM_MV_RANGE_20_V_OFFSET_MAX,
                        DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_VOLT, TNAME_DMM_MEAS[calpoint]);

                    chan_pass &= DLOG::DLog(
                        TESTNR_PVM + 20 + calpoint, slotnr, channr, 
                        vi_pvm_meas_corrected[calpoint], CALPOINTS[calpoint],
                        CALPOINTS[calpoint] + PVM_MV_RANGE_20_V_OFFSET_MIN,
                        CALPOINTS[calpoint] + PVM_MV_RANGE_20_V_OFFSET_MAX,
                        DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_VOLT, TNAME_PVM_MEAS[calpoint]);
                }
            }

            if(!chan_pass)
            {
                SetPVMCal_Fail(slotnr);
                calstatus = DIAGSTATUS_FAIL;
                
                // set default gain/offset
                cal_pvm0[0]  = PVM_MV_RANGE_GAIN_DFLT;
                cal_pvm0[1]  = PVM_MV_RANGE_OFFSET_DFLT;
                cal_pvm1[0]  = PVM_MV_RANGE_GAIN_DFLT;
                cal_pvm1[1]  = PVM_MV_RANGE_OFFSET_DFLT;
                dmm_used[0]  = DCVMETER_NONE;
            }
            else
            {
                cal_pvm0[0]  = pvm0_gain;
                cal_pvm0[1]  = pvm0_offset;
                cal_pvm1[0]  = pvm1_gain;
                cal_pvm1[1]  = pvm1_offset;
            }

            // set cal values for all 8 pvm channels
            for(int ch = 8 * (int)(channr / 8); (ch < (channr + 8)); ++ch)
            {
                VIS72_VI_CAL_SUPPORT::AccessCalValues(
                        slotnr, 
                        ch, 
                        VIS72::CAL::CAL_STRUCT_PVM_MV, 
                        VIS72::CAL::CAL_RANGE_PVM_MV_RANGE_6_V, 
                        cal_pvm0,
                        true);

                VIS72_VI_CAL_SUPPORT::AccessCalValues(
                        slotnr, 
                        ch, 
                        VIS72::CAL::CAL_STRUCT_PVM_MV, 
                        VIS72::CAL::CAL_RANGE_PVM_MV_RANGE_20_V, 
                        cal_pvm1,
                        true);
                
                VIS72_VI_CAL_SUPPORT::AccessCalValues(
                        slotnr, 
                        ch, 
                        VIS72::CAL::CAL_STRUCT_DMM_USED, 
                        VIS72::CAL::CAL_RANGE_DMM_USED, 
                        dmm_used,
                        true);
            }
        }
        
        for (int i = 0; i < vis72CaldataAll.size(); i++) {
            vis72CaldataAll[i]->useDefaults -= VIS72CalData::PVM_MV;
        }

        VI.ClearMeasurements(pins);
        VI.Disconnect(pins);

        gpmu->gate_off(gpmu_slot, 1);
        TIME.Wait(0.001); // 1 milli seconds

        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_VLF_GND", false); // K15
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "R_VLF_BLF", false); // K14
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_VLS_BLS_N", false); // K48
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "VHS_BHS_N", false); //K9
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "VHF_BHF", false); //K11
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHF_DHF_N", false); // K42
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLF_DLF_N", false); // K43
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BLS_DLF_N", false); // K41
        UTL_SYSTEMDIAG::SetRelay(gpmu_slot, "O_BHS_DHF_N", false); // K44

        // Open K11
        gpmu->open_relay_cal_bus(gpmu_slot, 1);

        TIME.Wait(0.001); // 1 milli seconds
        DMM().DisconnectDVM(channel_slot);    

        // connect the calsegment
        SetCalibrationRelay( pins, (VIS72::VI::VIS72_CALIBRATION_RELAYS) ( calRelays ), false );

        // reinit the gpmu to get it in a default save state
        gpmu->init(gpmu_slot);
    }
    
    delete gpmu;
    
    return calstatus;
}
