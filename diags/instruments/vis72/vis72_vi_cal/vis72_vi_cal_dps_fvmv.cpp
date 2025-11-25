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
/// \file     vis72_vi_cal_dps_fvmv.cpp
/// \brief    VIS72 VI Calibration DPS FVMV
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
using namespace LTXC::PHX_VIS72::SEG1;

namespace
{
    // SETTINGS
    const double CAL_VRANGE         = MAX_V_FV2; //20V
    const double CAL_TP_PCT         = 0.8; // 80%
    const double CAL_TP_LOW         = 0.0; // 0V
    const double CAL_TP_HIGH_MV0    = CAL_TP_PCT * MAX_V_MV0; // 8V
    const double CAL_TP_HIGH_MV1    = CAL_TP_PCT * MAX_V_MV1; // 16V

    // CAL POINTS
    const int NUM_CALPOINTS = 4;
    const double CALPOINTS[NUM_CALPOINTS]   = {CAL_TP_LOW, CAL_TP_HIGH_MV0, CAL_TP_LOW, CAL_TP_HIGH_MV1};
    const double MVRANGES[NUM_CALPOINTS]    = { MAX_V_MV0,       MAX_V_MV0,  MAX_V_MV1,       MAX_V_MV1};
    const double CAL_SPAN_0 = CALPOINTS[1] - CALPOINTS[0];
    const double CAL_SPAN_1 = CALPOINTS[3] - CALPOINTS[2];

    // LIMTS
    const double LIMIT_HI_FV_GAIN_FAIL      = DPS_FV_RANGE_20_V_GAIN_MAX;
    const double LIMIT_HI_FV_GAIN_LOG       = 2.0;
    const double LIMIT_LO_FV_GAIN_LOG       = DPS_FV_RANGE_20_V_GAIN_MIN;
    const double LIMIT_HI_FV_OFFSET_LOG     = DPS_FV_RANGE_20_V_OFFSET_MAX;
    const double LIMIT_LO_FV_OFFSET_LOG     = DPS_FV_RANGE_20_V_OFFSET_MIN;
    const double LIMIT_HI_MV0_GAIN_LOG      = DPS_MV_RANGE_10_V_GAIN_MAX;
    const double LIMIT_LO_MV0_GAIN_LOG      = DPS_MV_RANGE_10_V_GAIN_MIN;
    const double LIMIT_HI_MV0_OFFSET_LOG    = DPS_MV_RANGE_10_V_OFFSET_MAX;
    const double LIMIT_LO_MV0_OFFSET_LOG    = DPS_MV_RANGE_10_V_OFFSET_MIN;
    const double LIMIT_HI_MV1_GAIN_LOG      = DPS_MV_RANGE_20_V_GAIN_MAX;
    const double LIMIT_LO_MV1_GAIN_LOG      = DPS_MV_RANGE_20_V_GAIN_MIN;
    const double LIMIT_HI_MV1_OFFSET_LOG    = DPS_MV_RANGE_20_V_OFFSET_MAX;
    const double LIMIT_LO_MV1_OFFSET_LOG    = DPS_MV_RANGE_20_V_OFFSET_MIN;

    // Test names
    const char* TNAME_FV_MEAS[NUM_CALPOINTS]   = {
                    "FVMV Calibration FV0 0V",
                    "FVMV Calibration FV0 8V",
                    "FVMV Calibration FV1 0V",
                    "FVMV Calibration FV1 16V"};
    const char* TNAME_MV_MEAS[NUM_CALPOINTS]  = {
                    "FVMV Calibration MV0 0V",
                    "FVMV Calibration MV0 8V",
                    "FVMV Calibration MV1 0V",
                    "FVMV Calibration MV1 16V"};
    const char* TNAME_FV_GAIN       = "FVMV Calibration FV gain";
    const char* TNAME_FV_OFFSET     = "FVMV Calibration FV offset";
    const char* TNAME_MV0_GAIN      = "FVMV Calibration MV0 gain";
    const char* TNAME_MV0_OFFSET    = "FVMV Calibration MV0 offset";
    const char* TNAME_MV1_GAIN      = "FVMV Calibration MV1 gain";
    const char* TNAME_MV1_OFFSET    = "FVMV Calibration MV1 offset";
}

LTXC::DCVAPI::DiagStatus VIS72_VI_cal::Calibrate_DPS_FVMV()
{
    UTL::PinML mypins = UTL_VOID;
    UTL::PinML oldpins = UTL_VOID;
    LTXC::DCVAPI::DiagStatus calstatus = DIAGSTATUS_PASS;

    DLOG::DLogTestTitle("PMVI FVMV Calibration", m_Param_TN_START, m_Param_TN_END);
    
    // TEST NUMBERS
    const unsigned int TESTNR_FV    = TN_OFFSET_DPS_FV;
    const unsigned int TESTNR_MV    = TN_OFFSET_DPS_MV;

    DCVSelectMode(SELECT_PER_PVM);
    
    while( DCVSelectNextPins(mypins) )
    {
        int exp_meas_count;
        utl_IPinML ipins = UTL_GetInternalPinML(mypins);
        std::vector<VIS72CalData*> vis72CaldataAll;
        const Core::Resource groupRsrc(ipins.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
            int slot = sItr.getSlotId();
            VIS72CalData *vis72Caldata = dynamic_cast<VIS72CalData*>(Core::InstrCal::findCalTable(slot));
            if (vis72Caldata == 0)
                COSMOS_THROW(Cosmos::RuntimeError, "VIS72 VI FVMV Calibration", "Cannot obtain cal data instance.");
            vis72Caldata->useDefaults += VIS72CalData::DPS_MV;
            vis72CaldataAll.push_back(vis72Caldata);
        }

        exp_meas_count = 8;
        FloatM2D simresults (mypins.GetNumPins(), exp_meas_count);
        for (RWFloatS2DIter i2 = simresults[SITE_1].Begin(); !i2.End(); ++i2)
        {
            for(int index = 0; index < NUM_CALPOINTS; ++index)
            {
                (*i2)[2*index] = CALPOINTS[index];
                (*i2)[(2*index)+1] = CALPOINTS[index];
            }
        }

        UnsignedM1D measure_count(mypins.GetNumPins(), exp_meas_count);
        FloatM2D vi_meas(mypins.GetNumPins(), exp_meas_count, 0);

        connectBoardCalRelays( oldpins, mypins, SELECT_PER_PVM );
        
        VI.Connect( mypins, VI_TO_DUT, VI_MODE_LOCAL );
        VI.ConnectDZ( mypins, VI_MODE_LOCAL);
        VI.Gate(mypins, VI_GATE_ON);
        
        VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
        VI.SetSamplesAverageCount(mypins, 1024 );

        VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);
        VI.SetSamplesAverageCount(mypins, 128 );

        VI.SetBandwidthV(mypins, VI_COMP_MIN_OVERSHOOT, 0.0);
        
        SetADCConfig(mypins, false);
        
        // measure all the points
        for(int calpoint = 0; calpoint < NUM_CALPOINTS; ++calpoint )
        {
            double vforce = CALPOINTS[calpoint];
            VI.Force(mypins, VI_FORCE_V, vforce, CAL_VRANGE, 0.025 );
            
            VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);
            VI.SetMeasureVRange(mypins, MVRANGES[calpoint]);
            
            VI.SetAccuracy(mypins, VI_ACCURACY_LOW);
            VI.SetMeasureVRange(mypins, MVRANGES[calpoint]);
            
            TIME.Wait( 0.1 );

            // DPS MV measurement
            VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_AVERAGE);

            // Wait till measurement is done
            VI.Wait(mypins);
            TIME.Wait( 0.05 );
            // PVM MV Measurement
            VI.SetAccuracy(mypins, VI_ACCURACY_HIGH);
            VI.StartMeasure(mypins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            // Wait till measurement is done
            VI.Wait(mypins);
            TIME.Wait( 0.05 );
        }

        VI.Gate(mypins, VI_GATE_OFF_HIZ);
        VI.Disconnect(mypins);
        VI.ConnectDZ( mypins, VI_MODE_REMOTE);

        // check number of samples
        VI.ReadMeasureCount(mypins, measure_count, exp_meas_count);
        if(exp_meas_count != measure_count[SITE_1])
        {
            //COSMOS_THROW(Cosmos::RuntimeError, "VIS72 VI FVMV Calibration", "Unexpected number of measure samples");
        }

        // collect the results
        VI.ReadMeasureSamples(mypins, vi_meas, simresults);
        
        int pinindex = 0;
        utl_IPinMLIter pinIter = ipins.Begin();
        for(RWFloatS2DIter i2 = vi_meas[SITE_1].Begin(); !i2.End(); ++pinIter, ++i2, ++pinindex)
        {
            // calc vars
            double vi_fv_meas[NUM_CALPOINTS];
            double vi_mv_meas[NUM_CALPOINTS];
            double vi_mv_meas_corrected[NUM_CALPOINTS];

            // gain.offset vars
            double fv_gain, fv_offset;
            double mv0_gain, mv0_offset;
            double mv1_gain, mv1_offset;

            PinM pin = mypins[pinindex];
            int pgid = UTL_GetPgidFromPinM(pin);
            const int slotnr = (*pinIter).GetBoardSlot();
            const int channr = (*pinIter).GetBoardChannel();
            
            bool chan_pass = true;

            Cosmos::ArrayOfDouble cal_fv;
            Cosmos::ArrayOfDouble cal_mv0;
            Cosmos::ArrayOfDouble cal_mv1;
            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                    slotnr,
                    channr,
                    VIS72::CAL::CAL_STRUCT_DPS_FV,
                    VIS72::CAL::CAL_RANGE_DPS_FV_RANGE_20_V,
                    cal_fv,
                    false);

            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                    slotnr,
                    channr,
                    VIS72::CAL::CAL_STRUCT_DPS_MV,
                    VIS72::CAL::CAL_RANGE_DPS_MV_RANGE_10_V,
                    cal_mv0,
                    false);

            VIS72_VI_CAL_SUPPORT::AccessCalValues(
                    slotnr,
                    channr,
                    VIS72::CAL::CAL_STRUCT_DPS_MV,
                    VIS72::CAL::CAL_RANGE_DPS_MV_RANGE_20_V,
                    cal_mv1,
                    false);

            if((2 != cal_fv.size()) || (2 != cal_mv0.size()) || (2 != cal_mv1.size()))
            {
                COSMOS_THROW(Cosmos::RuntimeError, "VIS72 VI FVMV Calibration", "Unexpected number of calibration values in array");
            }

            // always start from default values
            fv_gain     = DPS_FV_RANGE_GAIN_DFLT;
            fv_offset   = DPS_FV_RANGE_OFFSET_DFLT;
            mv0_gain    = DPS_MV_RANGE_GAIN_DFLT;
            mv0_offset  = DPS_MV_RANGE_OFFSET_DFLT;
            mv1_gain    = DPS_MV_RANGE_GAIN_DFLT;
            mv1_offset  = DPS_MV_RANGE_OFFSET_DFLT;

            // MV values
            vi_mv_meas[0] = (*i2)[0];
            vi_mv_meas[1] = (*i2)[2];
            vi_mv_meas[2] = (*i2)[4];
            vi_mv_meas[3] = (*i2)[6];
            // FV values
            vi_fv_meas[0] = (*i2)[1];
            vi_fv_meas[1] = (*i2)[3];
            vi_fv_meas[2] = (*i2)[5];
            vi_fv_meas[3] = (*i2)[7];

            // correct MV with FV error
            vi_mv_meas_corrected[0] = vi_mv_meas[0] - (vi_fv_meas[0] - CALPOINTS[0]);
            vi_mv_meas_corrected[1] = vi_mv_meas[1] - (vi_fv_meas[1] - CALPOINTS[1]);
            vi_mv_meas_corrected[2] = vi_mv_meas[2] - (vi_fv_meas[2] - CALPOINTS[2]);
            vi_mv_meas_corrected[3] = vi_mv_meas[3] - (vi_fv_meas[3] - CALPOINTS[3]);

            // Gain/Offset calc
            if((NEAR_NULL_ERROR_VALUE < fabs(vi_fv_meas[1] - vi_fv_meas[0])) &&
                    (NEAR_NULL_ERROR_VALUE < fabs(vi_fv_meas[3] - vi_fv_meas[2])))
            {
                // use both possible gain and offset values to calculate
                fv_gain    *= CAL_SPAN_1 / (vi_fv_meas[3] - vi_fv_meas[2]);
                fv_offset  -= vi_fv_meas[2];
            }
            else
            {
                DLOG::DLogFailMessage(
                        slotnr, channr, TESTNR_FV + TN_OFFSET_FAIL,
                        "FVMV Calibration FV",
                        "Measured values are too close, calibration not modified");
            }

            if(NEAR_NULL_ERROR_VALUE < fabs(vi_mv_meas_corrected[1] - vi_mv_meas_corrected[0]))
            {
                mv0_gain   *= CAL_SPAN_0 / (vi_mv_meas_corrected[1] - vi_mv_meas_corrected[0]);
                mv0_offset -= vi_mv_meas_corrected[0];
            }
            else
            {
                chan_pass &= DLOG::DLogFailMessage(
                        slotnr, channr, TESTNR_MV + TN_OFFSET_FAIL,
                        "FVMV Calibration MV0",
                        "Measured values are too close, calibration not modified");
            }

            if(NEAR_NULL_ERROR_VALUE < fabs(vi_mv_meas[3] - vi_mv_meas[2]))
            {
                // convert the values back to what the ADC reported as voltage value
                mv1_gain   *= CAL_SPAN_1 / (vi_mv_meas_corrected[3] - vi_mv_meas_corrected[2]);
                mv1_offset -= vi_mv_meas_corrected[2]; //(vi_mv_meas_corrected[2] - CALPOINTS[2]) / 5.0;
            }
            else
            {
                chan_pass &= DLOG::DLogFailMessage(
                        slotnr, channr, TESTNR_MV,
                        "FVMV Calibration MV1",
                        "Measured values are too close, calibration not modified");
            }

            // Datalog FV gain
            chan_pass &= DLOG::DLog(
                    TESTNR_FV + 0, slotnr, channr,
                    fv_gain, DPS_FV_RANGE_GAIN_DFLT,
                    LIMIT_LO_FV_GAIN_LOG, LIMIT_HI_FV_GAIN_LOG,
                    DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_NONE, TNAME_FV_GAIN);

            if(LIMIT_HI_FV_GAIN_FAIL <= fv_gain)
            {
                // Datalog fail message FV gain
                chan_pass &= DLOG::DLogFailMessage(
                        slotnr, channr, 
                        TESTNR_MV + TN_OFFSET_FAIL,
                        "FVMV Calibration FV Gain",
                        "FV Gain must not exceed 1.0.");
            }

            // Datalog FV offset
            chan_pass &= DLOG::DLog(
                    TESTNR_FV + 1, slotnr, channr,
                    fv_offset, DPS_FV_RANGE_OFFSET_DFLT,
                    LIMIT_LO_FV_OFFSET_LOG, LIMIT_HI_FV_OFFSET_LOG,
                    DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_VOLT, TNAME_FV_OFFSET);

            // Datalog MV0 gain
            chan_pass &= DLOG::DLog(
                    TESTNR_MV + 0, slotnr, channr,
                    mv0_gain, DPS_MV_RANGE_GAIN_DFLT,
                    LIMIT_LO_MV0_GAIN_LOG, LIMIT_HI_MV0_GAIN_LOG,
                    DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_NONE, TNAME_MV0_GAIN);

            // Datalog MV0 offset
            chan_pass &= DLOG::DLog(
                    TESTNR_MV + 1, slotnr, channr,
                    mv0_offset, DPS_MV_RANGE_OFFSET_DFLT,
                    LIMIT_LO_MV0_OFFSET_LOG, LIMIT_HI_MV0_OFFSET_LOG,
                    DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_VOLT, TNAME_MV0_OFFSET);

            // Datalog MV1 gain
            chan_pass &= DLOG::DLog(
                    TESTNR_MV + 2, slotnr, channr,
                    mv1_gain, DPS_MV_RANGE_GAIN_DFLT,
                    LIMIT_LO_MV1_GAIN_LOG, LIMIT_HI_MV1_GAIN_LOG,
                    DLOG::DLOG_SCALE_NONE, DLOG::DLOG_UNIT_NONE, TNAME_MV1_GAIN);

            // Datalog MV1 offset
            chan_pass &= DLOG::DLog(
                    TESTNR_MV + 3, slotnr, channr,
                    mv1_offset, DPS_MV_RANGE_OFFSET_DFLT,
                    LIMIT_LO_MV1_OFFSET_LOG, LIMIT_HI_MV1_OFFSET_LOG,
                    DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_VOLT, TNAME_MV1_OFFSET);

            // Datalog MV measured values
            for(int calpoint = 0; calpoint < NUM_CALPOINTS; ++calpoint)
            {
                chan_pass &= DLOG::DLog(
                    TESTNR_FV + 10 + calpoint, slotnr, channr,
                    vi_fv_meas[calpoint], CALPOINTS[calpoint],
                    CALPOINTS[calpoint] + DPS_FV_RANGE_20_V_OFFSET_MIN,
                    CALPOINTS[calpoint] + DPS_FV_RANGE_20_V_OFFSET_MAX,
                    DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_VOLT, TNAME_FV_MEAS[calpoint]);

                chan_pass &= DLOG::DLog(
                    TESTNR_MV + 10 + calpoint, slotnr, channr,
                    vi_mv_meas[calpoint], CALPOINTS[calpoint],
                    CALPOINTS[calpoint] + DPS_MV_RANGE_20_V_OFFSET_MIN,
                    CALPOINTS[calpoint] + DPS_MV_RANGE_20_V_OFFSET_MAX,
                    DLOG::DLOG_SCALE_AUTO, DLOG::DLOG_UNIT_VOLT, TNAME_MV_MEAS[calpoint]);
            }

            if(!chan_pass)
            {
                SetFVMVCal_Fail(slotnr);
                calstatus = DIAGSTATUS_FAIL;
            }
            else
            {
                cal_fv[0]   = fv_gain;
                cal_fv[1]   = fv_offset;
                cal_mv0[0]  = mv0_gain;
                cal_mv0[1]  = mv0_offset;
                cal_mv1[0]  = mv1_gain;
                cal_mv1[1]  = mv1_offset;                             

                VIS72_VI_CAL_SUPPORT::AccessCalValues(
                        slotnr,
                        channr,
                        VIS72::CAL::CAL_STRUCT_DPS_FV,
                        VIS72::CAL::CAL_RANGE_DPS_FV_RANGE_20_V,
                        cal_fv,
                        true);

                VIS72_VI_CAL_SUPPORT::AccessCalValues(
                        slotnr,
                        channr,
                        VIS72::CAL::CAL_STRUCT_DPS_MV,
                        VIS72::CAL::CAL_RANGE_DPS_MV_RANGE_10_V,
                        cal_mv0,
                        true);

                VIS72_VI_CAL_SUPPORT::AccessCalValues(
                        slotnr,
                        channr,
                        VIS72::CAL::CAL_STRUCT_DPS_MV,
                        VIS72::CAL::CAL_RANGE_DPS_MV_RANGE_20_V,
                        cal_mv1,
                        true);
            }
        }
        // clear old results
        VI.ClearMeasurements(mypins);
        
        SetADCConfig(mypins, true);
        oldpins = mypins;

        for (int i = 0; i < vis72CaldataAll.size(); i++) {
            vis72CaldataAll[i]->useDefaults -= VIS72CalData::DPS_MV;
        }
    }
    
    /* clean up the board relays, so the next loop we have a fresh start */
    cleanUpBoardCalRelays( oldpins, getDCVSelectMode() );

    return calstatus;
}
