/*************************************************************************\
* (c) Copyright 2017-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
///////////////////////////////////////////////////////
// VI driver for VI1 on Diamondx (this code is based on VI1)
///////////////////////////////////////////////////////

//  #define DEBUG_PTI
//  #define DEBUG_FLAG
//  #define DEBUG_WF_FLAG
//  #define DEBUG_CONSTRAINTS
//  #define DEBUG_BANDWIDTH
//  #define VI1_DEBUG_ALARMS
//  #define VI1_DEBUG_CAPTURE
//  #define HW_DEBUG
//  #define PRINTMTX
#define REPORT_POTENTIAL_HOT_SWITCH

#include "vi1_property.h"
using namespace vis16;
using namespace csc;
using namespace CSC::DMD;
using namespace VI1_PR;

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Static pointers to manager instances
// ---------------------------------------------------------------------------
//**********************************
// Caching Variable Declarations
//**********************************
namespace VI1_PR {
    typedef std::map<int, unsigned int> GangMultiplierMap;
    GangMultiplierMap gangMultiplierMap;
    
    static struct {
        int NChans;
        int Mask;
        int ChanOffset;
    } VI1GangInfo[] = {
        { 1, 0x0, 0 },  // 1 channel
        { 2, 0x1, 16 },  // 2 channels
    };    
    // isGanged() relies on the fact that VI1_PIN_TYPE_INTERPRETER calls UTL_UpdatePinMap() to overwrite pinsrec internal with gang channels
    // notice that at this time UTL_UpdatePinMap() does not update pinsrec tbrsrcitem (still points to master rsrcitem)
    unsigned isGanged(utl_PinSRec const &psrec) {
        return psrec.GetBoardChannel() >= Phoenix::VI1_MatrixDefines::ChanSize;
    }
    // VI1x only supports gang by 2
    unsigned getGangMultiplier(utl_PinSRec const &psrec) {
        return (isGanged(psrec)) ? 2 : 1;
    }    
    double promoteMeasRange(VI_MEASURE_TYPE measType, const double range_in)
    {
        double rng;
        double iTolerance = 1.0e-12;
        double range= fabs( range_in );
        
        if (measType == VI_MEASURE_I) {
            if (range <= VIS16_IRANGE_300NA + iTolerance ) {
                rng = VIS16_IRANGE_300NA;
            } else if (range <= VIS16_IRANGE_3UA + iTolerance ) {
                rng = VIS16_IRANGE_3UA;
            } else if (range <= VIS16_IRANGE_300UA + iTolerance ) {
                rng = VIS16_IRANGE_300UA;
            } else if (range <= VIS16_IRANGE_3MA + iTolerance ) {
                rng = VIS16_IRANGE_3MA;
            } else if (range <= VIS16_IRANGE_30MA + iTolerance ) {
                rng = VIS16_IRANGE_30MA;
            } else if (range <= VIS16_IRANGE_100MA + iTolerance ) {
                rng = VIS16_IRANGE_100MA;
            } else if (range <= VIS16_IRANGE_300MA + iTolerance ) {
                rng = VIS16_IRANGE_300MA;
            } else {
                rng = VI1_MAX_CURRENT;
            }
        } else  if (measType == VI_MEASURE_V) {
            if (range <= VIS16_VFORCE_RANGE_2V ) {
                rng = VIS16_VFORCE_RANGE_2V;
            } else if (range <= VIS16_VFORCE_RANGE_6V) {
                rng = VIS16_VFORCE_RANGE_6V;
            } else if (range <= VIS16_VFORCE_RANGE_20V) {
                rng = VIS16_VFORCE_RANGE_20V;
            } else if (range <= VIS16_VFORCE_RANGE_60V) {
                rng = VIS16_VFORCE_RANGE_60V;
            } else {
                rng = VI1_MAX_VOLTAGE;
            }
        } else if ( measType ==  VI_MEASURE_VDIFF ) {
            if ( range <= VIS16_DIFF_VFORCE_RANGE_20MV ) {
                rng = VIS16_DIFF_VFORCE_RANGE_20MV;
            } else if ( range <= VIS16_DIFF_VFORCE_RANGE_200MV ) {
                rng = VIS16_DIFF_VFORCE_RANGE_200MV;
            } else if ( range <= VIS16_DIFF_VFORCE_RANGE_2V ) {
                rng = VIS16_DIFF_VFORCE_RANGE_2V;
            } else if ( range <= VIS16_DIFF_VFORCE_RANGE_5V ) {
                rng = VIS16_DIFF_VFORCE_RANGE_5V ;
            } else {
                rng = VI1_MAX_DIFF_VFORCE;
            }
        }
        return rng;
    }

    VI1_PR_MTX_STATE            *VI1prMtxState;
    
    ////////////////  Config ///////////////////////////
    
    VI1_PR_FLOAT_MUX_PM1D       *PRConfigV;
    VI1_PR_CONFIG_I             *PRConfigI;
    VI1_PR_CONFIG_MODE          *PRConfigMode;

    ////////////////  Connect  /////////////////////////
    
    VI1_PR_CONNECT_PATH         *PRconnectPath;
    VI1_PR_CONNECT_PATH         *PRSavedConnectPath;
    VI1_PR_HS_CONNECT_MODE      *PRconnectModeHs;
    VI1_PR_LS_CONNECT_MODE      *PRconnectModeLs;
    VI1_PR_CONNECT_SETUP        *PRConnectSetup;

    VI1_PR_GATE_STATE            *PRGateState;
    VI1_PR_TRIGGER_STATUS        *PRMeasureTrigStatusStart;
    VI1_PR_TRIGGER_STATUS        *PRMeasureTrigStatusStep;
    UTL_PROPERTY_STRING_MUX_PM1D *PRMeasureTrigSyncRefStart;
    UTL_PROPERTY_STRING_MUX_PM1D *PRMeasureTrigSyncRefStep;
    VI1_PR_TRIGGER_STATUS        *PRSourceTrigStatusStart;
    VI1_PR_TRIGGER_STATUS        *PRSourceTrigStatusStep;
    UTL_PROPERTY_STRING_MUX_PM1D *PRSourceTrigSyncRefStart;
    UTL_PROPERTY_STRING_MUX_PM1D *PRSourceTrigSyncRefStep;
    
    VI1_PR_TRIGGER_SYNCREF_LINE *PRSourceTrigSyncRefLineStart;
    VI1_PR_TRIGGER_SYNCREF_LINE *PRSourceTrigSyncRefLineStep;
    VI1_PR_TRIGGER_SYNCREF_LINE *PRMeasureTrigSyncRefLineStart;
    VI1_PR_TRIGGER_SYNCREF_LINE *PRMeasureTrigSyncRefLineStep;
    
    VI1_PR_CONNECT_STATE_ABUS   *Vi1ConnectStateABUS;
    VI1_PR_FLOAT_MUX_PM1D       *PRforceV;
    VI1_PR_IFORCE               *PRforceI;
    VI1_PR_FLOAT_MUX_PM1D       *PRforceVrange;
    VI1_PR_IFORCE_RANGE         *PRforceIrange;
    VI1_PR_FLOAT_MUX_PM1D       *PRforceVclampMin;
    VI1_PR_FLOAT_MUX_PM1D       *PRforceVclampMax;
    VI1_PR_ICLAMP_MIN           *PRforceIclampMin;
    VI1_PR_ICLAMP_MAX           *PRforceIclampMax;
    VI1_PR_FORCE_TYPE           *PRforceType;
    VI1_PR_MEASURE_TYPE         *PRMeasType;
    VI1_PR_FLOAT_MUX_PM1D       *PRMeasVRange;
    VI1_PR_FLOAT_MUX_PM1D       *PRMeasVdiffRange;
    VI1_PR_MEASURE_IRANGE       *PRMeasIRange;
    VI1_PR_FORCEV_SETUP         *PRForceVSetup;
    VI1_PR_FORCEI_SETUP         *PRForceISetup;
    VI1_PR_COMPENSATIONV_TYPE   *PRCompVType;
    VI1_PR_FLOAT_MUX_PM1D       *PRCompVCLoad;
    VI1_PR_BANDWIDTH_FREQUENCY  *PRCompBandWidth_freq;
    VI1_PR_BANDWIDTHV_SETUP     *PRBandWidthVSetup;
    VI1_PR_FLOAT_MUX_PM1D       *PRMeasDelay;
    UTL_PROPERTY_FLOAT_MUX_PM1D *PRInvalidMeasValue;
    VI1_PR_MEASURE_INITIALIZE   *PRMeasInitialize;
    VI1_PR_MEASURE_CLEAR        *PRMeasClear;
    VI1_PR_MEASURE_MODE         *PRMeasMode;
    VI1_PR_MEASURE_FILTER_TYPE  *PRMeasFilterType;
    VI1_PR_FLOAT_MUX_PM1D       *PRMeasFilterFreq;
    VI1_PR_MEASURE_METHOD       *PRMeasMethod;
    VI1_PR_UNSIGNED_MUX_PM1D    *PRMeasSamples;
    VI1_PR_MEASURE_SETUP        *PRMeasureSetup;
    VI1_PR_UNSIGNED_MUX_PM1D    *PRMeasureSamplesAverageCount;
    VI1_PR_READ_MEASURE_AVERAGE *PRReadMeasAverage;
    VI1_PR_READ_MEASURE_SAMPLES *PRReadMeasSamples;
    VI1_PR_READ_MEASURE_COUNT   *PRReadMeasCount;
    
    // Waveform
    VI1_PR_UNSIGNED_MUX_PM1D    *PRWaveSamples;
    VI1_PR_WAVEFORM_RANGE       *PRWaveRange;
    VI1_PR_FLOAT_MUX_PM1D       *PRWaveSampleRate;
    VI1_PR_UNSIGNED_MUX_PM1D    *PRWaveLoopCount;
    VI1_MEM_CFG                 *VI1MemCfg;
    VI1_PR_RIPPLE_CONNECT_PATH  *PRRippleConnectPath;
    VI1_PR_RIPPLE_MODE          *PRRippleMode;
    VI1_PR_TIMEOUT              *PRTimeout;

    VI1_CFM                     *PrCFM;
    UTL_PROPERTY_MANAGER        *propMgr;

}

namespace {
    char const DRIVER_NAME[] = "vi1";
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    UTL_DELAY_MANAGER* DelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_WAVEFORM_MANAGER *waveformMgr = NULL;
    unsigned int const mux_paths_num(Phoenix::VI1_MatrixDefines::PortSize);
    unsigned int const VI1_MATRIX_PR_STATE_HS_Shift(12);
    unsigned int const OpenAllMtxNodeRelays(PHX_VI1x::SPIBUS::SMTX::RLY_DATA_WE);
    bool enableHotSwitchWarning = !!::getenv("VI1_ENABLE_HOT_SWITCH_WARNING");
    
    // return true is on simulator
    bool isSim() {
        static bool isSim = dvrMgr->isSimulator();
        return isSim;
    }
    
    // return the VI1 Matrix State property for cache update
    //TODO need thread lock? maybe not since it's get only
    VI1_PR_MTX_STATE *getPrMtxState() {
        if (!VI1prMtxState) {
            UTL_PROPERTY_MANAGER *matrixPropManager(UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(MATRIX_NAME));
            UTL_DRIVER *mtxStateDriver(matrixPropManager->GetDriver(MATRIX_PR_STATE, VI1_MTX_DRIVER::GetHardwareType()));
            VI1prMtxState = dynamic_cast<VI1_PR_MTX_STATE *>(mtxStateDriver->GetProperty(MATRIX_PR_STATE));
        }
        return VI1prMtxState;
    }

    int GetMtxPinInstanceRes(Core::RsrcItemIter rItr)  {
        int insRelId(rItr.getInstrRelativeId());
        int instance(Phoenix::VI1_MatrixDefines::calcChanId(insRelId));
        instance += (rItr.getInstrInfo().getInstanceIndex() * Phoenix::VI1_MatrixDefines::ChanSize);
#if 0
        std::cout << "   GetMtxPinInstanceRes : InstrRelativeId[" << insRelId
                  << "] => Instance[" << instance << "]" << std::endl;
#endif
        return instance;
    }

#ifdef UNUSED_CODE
  // see comment in UNUSED_CODE in VI1_PR_WAVEFORM_PREPARE::Validate
  // Warning: other vi physical idrivers has same unreachable code, hurting gcov
  // helper to convert from internal UTL_WAVEFORM_TYPE to user DSP_WAVEFORM_TYPE
  DSPWaveformTypeS UTL2DSPWaveformType(UTL_WAVEFORM_TYPE utlType) {
    DSP_WAVEFORM_TYPE dspType;
    switch (utlType) {
    case UTL_WAVEFORM_TYPE_ARBITRARY:
      dspType = DSP_WAVEFORM_REAL; // complex type not supported in awgmw/digmw
      break;
    case UTL_WAVEFORM_TYPE_SINE:
      dspType = DSP_WAVEFORM_SINEWAVE;
      break;
    case UTL_WAVEFORM_TYPE_NULL_SINE:
      dspType = DSP_WAVEFORM_NULL_SINEWAVE;
      break;
    case UTL_WAVEFORM_TYPE_RAMP:
      dspType = DSP_WAVEFORM_RAMP;
      break;
    case UTL_WAVEFORM_TYPE_TRIANGLE:
      dspType = DSP_WAVEFORM_TRIANGLE;
      break;
    default:
      break; // should never be here
    }
    return DSPWaveformTypeS(dspType);
  }
#endif // UNUSED_CODE

    // helper to return true if there are any pins of a given hwtype in the filtered pins
    bool isAnyFilteredPin(utl_IPinML const &pins) {
        bool isAnyPin = false;
        for (utl_IPinMLIter pinItr(pins.Begin()); !isAnyPin && !pinItr.End(); ++pinItr)
            isAnyPin = true;
        return isAnyPin;
    }

    typedef utl_IRDataM1DIter<SV_STRING> utl_IRStringM1DIter;
    
    StringS const emptyStr("");


    double const getForceVLsb(double const &actualRange) {
        static double const lsbFactor(2.0 / 65536.0);
        return actualRange * lsbFactor;
    }
    
    double const getForceILsb(double const &actualRange) {
        return actualRange / 65536.0;
    }
    
    CSC::DMD::CSCModulationMode getVI1ModulationMode( VIForceTypeS forceType )
    {
        if ( forceType == VI_FORCE_I )
            return CSC::DMD::MODULATION_CURRENT;
        // else, default
        return CSC::DMD::MODULATION_VOLTAGE;
    }

    CSC::DMD::CSCSlewRateSetting getVI1SlewRate( VI_COMPENSATION_TYPE vCompType )
    {
        CSC::DMD::CSCSlewRateSetting slewRate = CSC::DMD::SLEW_FAST;
        
        switch (vCompType) {
            case VI_COMP_MIN_RISE_TIME:
                slewRate = CSC::DMD::SLEW_FAST;
                break;
            case VI_COMP_MIN_SETTLING_TIME:
                slewRate = CSC::DMD::SLEW_NORMAL;
                break;
            case VI_COMP_MIN_OVERSHOOT:
                slewRate = CSC::DMD::SLEW_SLOW;
                break;
            default:
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported slew rate for VI1",
                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        return slewRate;
    }

    CSC::DMD::CSCMeasMode getVI1MeasMode( UTL::VI_MEASURE_TYPE viMeasType )
    {
        CSC::DMD::CSCMeasMode measMode = CSC::DMD::MEAS_VOLTAGE;
        
        switch ( viMeasType ) {
            case VI_MEASURE_I:
                measMode = CSC::DMD::MEAS_CURRENT;
                break;
            case VI_MEASURE_V:
                measMode = CSC::DMD::MEAS_VOLTAGE;
                break;
            case VI_MEASURE_VDIFF: // TODO gcov: unreachable case
                measMode = CSC::DMD::MEAS_DIFF_V;
                break;
            default:
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported measure type for VI1",
                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        return measMode;
    }

    CSC::DMD::CSCSampleMode getVI1SampleMode( UTL::VI_MEASURE_MODE viMeasMode )
    {
        CSC::DMD::CSCSampleMode sampMode = CSC::DMD::SAMPLE_AVERAGE;
        
        switch ( viMeasMode ) {
            case UTL::VI_MEASURE_AVERAGE:
                sampMode = CSC::DMD::SAMPLE_AVERAGE;
                break;
            case UTL::VI_MEASURE_SAMPLES:
                sampMode = CSC::DMD::SAMPLE_CAPTURE;
                break;
            default:
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported measure mode for VI1",
                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        return sampMode;
    }

    double promoteForceRange( VI_FORCE_TYPE forceType, const double range_in )
    {
        double rtnRange = 0.0;
        double iTolerance = 1.0e-12;
        const  double  range =  fabs(range_in);
        
        if (forceType == VI_FORCE_I) {
            if (range <= VIS16_IRANGE_300NA + iTolerance ) {
               rtnRange = VIS16_IRANGE_300NA;
            } else if (range <= VIS16_IRANGE_3UA + iTolerance ) {
                rtnRange = VIS16_IRANGE_3UA;
            } else if (range <= VIS16_IRANGE_300UA + iTolerance ) {
                rtnRange = VIS16_IRANGE_300UA;
            } else if (range <= VIS16_IRANGE_3MA + iTolerance ) {
                rtnRange = VIS16_IRANGE_3MA;
            } else if (range <= VIS16_IRANGE_30MA + iTolerance ) {
                rtnRange = VIS16_IRANGE_30MA;
            } else if (range <= VIS16_IRANGE_100MA + iTolerance ) {
                rtnRange = VIS16_IRANGE_100MA;
            } else if (range <= VIS16_IRANGE_300MA + iTolerance ) {
                rtnRange = VIS16_IRANGE_300MA;
            } else
                rtnRange = VI1_MAX_CURRENT;
        } else {
            // VI_FORCE_V
            if (range <=  VIS16_VFORCE_RANGE_2V )
                rtnRange = VIS16_VFORCE_RANGE_2V;
            else if (range <=  VIS16_VFORCE_RANGE_6V )
                rtnRange = VIS16_VFORCE_RANGE_6V;
            else if (range <=  VIS16_VFORCE_RANGE_20V)
                rtnRange = VIS16_VFORCE_RANGE_20V;
            else
                rtnRange = VI1_MAX_VOLTAGE;
        }
        return rtnRange;
    }

    
    VI1_VRANGE_ENUM getVI1_VRANGE_ENUM(const double vrange)
    {
        double range = promoteMeasRange(VI_MEASURE_V, vrange);
        
        if (range <= VIS16_VFORCE_RANGE_2V ) {
            return VI1_VRANGE_ENUM_2V;
        } else if (range <= VIS16_VFORCE_RANGE_6V) {
            return VI1_VRANGE_ENUM_6V;
        } else if (range <= VIS16_VFORCE_RANGE_20V) {
            return VI1_VRANGE_ENUM_20V;
        }
        // else, default
        return VI1_VRANGE_ENUM_60V;
    }
    
    VI1_IRANGE_ENUM getVI1_IRANGE_ENUM(const double irange)
    {
        double iTolerance = 1.0e-12;
        double range = promoteMeasRange(VI_MEASURE_I, irange);
        
        if (range <= VIS16_IRANGE_300NA + iTolerance ) {
            return VI1_IRANGE_ENUM_300NA;
        } else if (range <= VIS16_IRANGE_3UA + iTolerance ) {
            return VI1_IRANGE_ENUM_3UA;
        } else if (range <= VIS16_IRANGE_300UA + iTolerance ) {
            return VI1_IRANGE_ENUM_300UA;
        } else if (range <= VIS16_IRANGE_3MA + iTolerance ) {
            return VI1_IRANGE_ENUM_3MA;
        } else if (range <= VIS16_IRANGE_30MA + iTolerance ) {
            return VI1_IRANGE_ENUM_30MA;
        }
        // else, default
        return VI1_IRANGE_ENUM_300MA;
    }
    
    void get_fv_settling_time(double voltageStep, double voltageRange, double clampRange,
                        VI_COMPENSATION_TYPE compType, double cLoad, double& accumulated_time)
    {
        VI1CompensationMap *pCompMap = VI1CompensationMap::getInstance();
        VI1_VRANGE_ENUM vrange_enum = getVI1_VRANGE_ENUM( voltageRange );
        VI1_IRANGE_ENUM irange_enum = getVI1_IRANGE_ENUM( clampRange );
        CSC::DMD::CSCCompensationSetting compSetting = pCompMap->getCompSetting( vrange_enum, irange_enum, cLoad, compType );
        CSC::DMD::CSCSlewRateSetting  slewRate  = getVI1SlewRate( compType );

            // T = A * (Vout - V10) + B;
            double A = 0.0;
            double B = 0.0;
            double V10 = fabs(voltageRange) * 0.1;
            double vStep = fabs(voltageStep);
            double time = 0.0;
            if (irange_enum == VI1_IRANGE_ENUM_300MA) {
                if (vrange_enum == VI1_VRANGE_ENUM_60V) { // 100 mA Irange for 60 V
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 170.370; B = 27400; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  30.370; B =  5600; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  18.519; B =  2760; }
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  21.111; B =  2700; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =   4.222; B =   592; }
                    } else {
                    if (compSetting == CSC::DMD::COMP_VERY_SLOW)          { A = 44.444; B = 27680; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A = 11.111; B =  5700; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A = 11.111; B =  5700; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  8.593; B =  2680; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =  2.185; B =   470; }
                    }
                } else if (vrange_enum == VI1_VRANGE_ENUM_20V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 146.667; B = 8480; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  31.556; B = 1704; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  14.889; B =  860; }
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  14.444; B =  872; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =   4.667; B =  324; }
                    } else {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 31.111; B = 8480; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  3.111; B = 1720; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  3.111; B = 1720; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  3.111; B =  848; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =  3.989; B =  344; }
                    }
                } else if (vrange_enum == VI1_VRANGE_ENUM_6V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 66.667; B = 3420; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A = 42.953; B =  732; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A = 27.037; B =  518; }
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A = 28.148; B =  516; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A = 30.370; B =  330; }
                    } else {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = -14.815; B = 3280; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A = -11.111; B =  932; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A = -11.111; B =  932; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =   1.852; B =  566; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =  31.481; B =  282; }
                    }
                } else if (vrange_enum == VI1_VRANGE_ENUM_2V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 133.333; B = 1220; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  71.111; B =  478; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  74.444; B =  384; }
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  70.000; B =  392; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =  52.222; B =  364; }
                    } else {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A =   8.889; B = 1148; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A = -18.889; B =  534; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A = -18.889; B =  534; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =   0.556; B =  415; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =  45.556; B =  286; }
                    }
                }
            } else if (irange_enum == VI1_IRANGE_ENUM_30MA) {
                if (vrange_enum == VI1_VRANGE_ENUM_60V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 170.370; B = 27400; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  32.593; B =  5480; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  20.370; B =  2660; }
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  18.889; B =  2700; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =   4.704; B =   594; }
                    } else {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 66.667; B = 26400; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A = 10.370; B =  5420; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A = 10.370; B =  5420; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  7.704; B =  2752; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =  2.333; B =   526; }
                    }
                } else if (vrange_enum == VI1_VRANGE_ENUM_20V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 148.889; B = 8440; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  31.111; B = 1728; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  14.667; B =  872; }
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  14.444; B =  876; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =   4.667; B =  324; }
                    } else {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 22.222; B = 8520; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  3.556; B = 1720; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  3.556; B = 1720; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  2.889; B =  856; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =  3.000; B =  370; }
                    }
                } else if (vrange_enum == VI1_VRANGE_ENUM_6V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 111.111; B = 3200; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  19.259; B =  888; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  14.815; B =  576; }
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  19.259; B =  538; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =  19.259; B =  358; }
                    } else {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 19.259; B = 2912; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A = 28.148; B =  632; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A = 28.148; B =  632; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  5.926; B =  502; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A = 15.556; B =  356; }
                    }
                } else if (vrange_enum == VI1_VRANGE_ENUM_2V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 146.667; B = 1232; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  75.556; B =  492; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =   2.222; B =  516; }
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  64.444; B =  402; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =  63.333; B =  362; }
                    } else {
                    if (compSetting == CSC::DMD::COMP_VERY_SLOW)          { A = 102.222; B = 1012; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  16.667; B =  462; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  16.667; B =  462; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  32.222; B =  380; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =  45.556; B =  290; }
                    }
                }
            } else if (irange_enum == VI1_IRANGE_ENUM_3MA) {
                if (vrange_enum == VI1_VRANGE_ENUM_60V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 188.148; B = 27520; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  32.222; B =  5480; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  18.519; B =  2720; }
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  15.926; B =  2760; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =   3.630; B =   584; }
                    } else {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 44.444; B = 27280; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  8.889; B =  5620; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  8.889; B =  5620; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A = 61.778; B =  2648; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =  0.852; B =   604; }
                    }
                } else if (vrange_enum == VI1_VRANGE_ENUM_20V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 148.889; B = 8520; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  28.000; B = 1720; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  14.444; B =  864; }
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  14.667; B =  872; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =   4.556; B =  310; }
                    } else {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 28.889; B = 8440; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  6.667; B = 1704; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  6.667; B = 1704; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  2.222; B =  868; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =  2.111; B =  424; }
                    }
                } else if (vrange_enum == VI1_VRANGE_ENUM_6V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 114.815; B = 3200; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  19.259; B =  864; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  22.593; B =  538; }
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  21.111; B =  542; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =  18.519; B =  350; }
                    } else {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 16.296; B = 2920; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  0.741; B =  796; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  0.741; B =  796; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  0.741; B =  540; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A = 14.815; B =  360; }
                    }
                } else if (vrange_enum == VI1_VRANGE_ENUM_2V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 57.778; B = 1368; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A = 13.333; B =  592; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A = 36.667; B =  462; }
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A = 57.778; B =  408; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A = 32.222; B =  388; }
                    } else {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 42.222; B = 1060; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A = 14.444; B =  470; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A = 14.444; B =  470; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A = 15.556; B =  408; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A = 74.444; B =  280; }
                    }
                }
            } else if (irange_enum == VI1_IRANGE_ENUM_300UA) {
                if (vrange_enum == VI1_VRANGE_ENUM_60V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 166.667; B = 27600; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  38.519; B =  5440; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  17.778; B =  2740; }
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  19.111; B =  2704; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =   3.370; B =   598; }
                    } else {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A =  31.111; B = 26960; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A = 100.852; B =   554; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A = 100.852; B =   554; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =   7.407; B =  2688; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =   1.741; B =   534; }
                    }
                } else if (vrange_enum == VI1_VRANGE_ENUM_20V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 142.222; B = 8600; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  27.556; B = 1744; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  16.444; B =  844; }
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  15.556; B =  856; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =   3.889; B =  330; }
                    } else {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 35.556; B = 8440; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  4.000; B = 1736; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  4.000; B = 1736; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  3.111; B =  856; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =  0.056; B =  454; }
                    }
                } else if (vrange_enum == VI1_VRANGE_ENUM_6V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 48.148; B = 3500; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  3.704; B =  948; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A = 15.185; B =  552; }
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A = 20.370; B =  542; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A = 17.407; B =  380; }
                    } else {
                    if (compSetting == CSC::DMD::COMP_VERY_SLOW)          { A = 4.444; B = 2976; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A = 8.889; B =  730; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A = 8.889; B =  730; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A = 1.481; B =  518; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A = 9.259; B =  374; }
                    }
                } else if (vrange_enum == VI1_VRANGE_ENUM_2V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 62.222; B = 1376; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A = 77.778; B =  484; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A = 58.889; B =  408; }
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A = 51.111; B =  432; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A = 38.889; B =  392; }
                    } else {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 46.667; B = 1084; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A = 17.778; B =  466; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A = 17.778; B =  466; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A = 10.000; B =  406; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A = 70.000; B =  272; }
                    }
                }
            } else if (irange_enum == VI1_IRANGE_ENUM_3UA) {
                if (vrange_enum == VI1_VRANGE_ENUM_60V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 166.667; B = 27600; } // N/A
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  38.519; B =  5440; } // N/A
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  17.778; B =  2740; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  19.111; B =  2704; } // N/A
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =   3.370; B =   598; } // N/A
                    } else {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A =  31.111; B = 26960; } // N/A
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A = 100.852; B =   554; } // N/A
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A = 100.852; B =   554; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =   7.407; B =  2688; } // N/A
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =   1.741; B =   534; } // N/A
                    }
                } else if (vrange_enum == VI1_VRANGE_ENUM_20V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 142.222; B = 8600; } // N/A
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  27.556; B = 1744; } // N/A
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  16.444; B =  844; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  15.556; B =  856; } // N/A
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =   3.889; B =  330; } // N/A
                    } else {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 35.556; B = 8440; } // N/A
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  4.000; B = 1736; } // N/A
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  4.000; B = 1736; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  3.111; B =  856; } // N/A
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =  0.056; B =  454; } // N/A
                    }
                } else if (vrange_enum == VI1_VRANGE_ENUM_6V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 48.148; B = 3500; } // N/A
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  3.704; B =  948; } // N/A
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A = 15.185; B =  552; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A = 20.370; B =  542; } // N/A
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A = 17.407; B =  380; } // N/A
                    } else {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 4.444; B = 2976; } // N/A
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A = 8.889; B =  730; } // N/A
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A = 8.889; B =  730; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A = 1.481; B =  518; } // N/A
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A = 9.259; B =  374; } // N/A
                    }
                } else if (vrange_enum == VI1_VRANGE_ENUM_2V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 315.556; B = 1176; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  33.333; B = 1084; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  33.333; B =  956; }
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  35.556; B =  944; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =  46.667; B =  824; }
                    } else {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A =  32.778; B = 1208; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A = 155.556; B = 1024; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A = 155.556; B = 1024; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A = 128.889; B =  944; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A = 138.889; B =  588; }
                    }
                }
            } else { // irange_enum == VI1_IRANGE_ENUM_300NA
                if (vrange_enum == VI1_VRANGE_ENUM_60V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 166.667; B = 27600; } // N/A
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  38.519; B =  5440; } // N/A
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  17.778; B =  2740; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  19.111; B =  2704; } // N/A
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =   3.370; B =   598; } // N/A
                    } else {
                    if (compSetting == CSC::DMD::COMP_VERY_SLOW)          { A =  31.111; B = 26960; } // N/A
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A = 100.852; B =   554; } // N/A
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A = 100.852; B =   554; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =   7.407; B =  2688; } // N/A
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =   1.741; B =   534; } // N/A
                    }
                } else if (vrange_enum == VI1_VRANGE_ENUM_20V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 142.222; B = 8600; } // N/A
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  27.556; B = 1744; } // N/A
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  16.444; B =  844; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  15.556; B =  856; } // N/A
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =   3.889; B =  330; } // N/A
                    } else {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 35.556; B = 8440; } // N/A
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  4.000; B = 1736; } // N/A
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  4.000; B = 1736; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A =  3.111; B =  856; } // N/A
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A =  0.056; B =  454; } // N/A
                    }
                } else if (vrange_enum == VI1_VRANGE_ENUM_6V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 48.148; B = 3500; } // N/A
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  3.704; B =  948; } // N/A
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A = 15.185; B =  552; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A = 20.370; B =  542; } // N/A
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A = 17.407; B =  380; } // N/A
                    } else {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 4.444; B = 2976; } // N/A
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A = 8.889; B =  730; } // N/A
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A = 8.889; B =  730; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A = 1.481; B =  518; } // N/A
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A = 9.259; B =  374; } // N/A
                    }
                } else if (vrange_enum == VI1_VRANGE_ENUM_2V) {
                    if (slewRate == CSC::DMD::SLEW_SLOW) {
                        if (compSetting == CSC::DMD::COMP_VERY_SLOW)      { A = 355.556; B = 3900; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A = 211.111; B = 2300; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A = 177.778; B = 2200; }
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A = 111.111; B = 2280; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A = 411.111; B = 1640; }
                    } else {
                    if (compSetting == CSC::DMD::COMP_VERY_SLOW)          { A =  66.667; B = 3640; }
                        else if (compSetting == CSC::DMD::COMP_SLOW)      { A =  88.889; B = 2360; }
                        else if (compSetting == CSC::DMD::COMP_NORMAL)    { A =  88.889; B = 2360; } // N/A
                        else if (compSetting == CSC::DMD::COMP_FAST)      { A = 111.111; B = 2140; }
                        else if (compSetting == CSC::DMD::COMP_VERY_FAST) { A = 173.333; B = 1300; }
                    }
                }
            }
            if (V10 >= vStep) {
                time = B * 1e-6;
            } else {
                time = (A * (vStep - V10) + B) * 1e-6;
            }
            // kludge until something is done about the compensation mapping
            //
            if ( time < 750.0e-6 ) {
                time = 750.0e-6;
            }
            if (accumulated_time < time)
                accumulated_time = time;
    }

#ifdef PRINTMTX
    bool findSubStr(const char *s1, const char *s2) {
        char c, match(*s2++);
        while ((c = *s1++) && (c != match));
        if (c != 0)
            while ((c = *s1++) && (match = *s2++) && (match == c));
        return (match == 0) && (c != 0);
    }
    
    const std::string &findMtxRlyName(const Core::Resource &rsrc) {
        std::vector<const Core::ResourceId*> rIds;
        Core::ResourceManager::Reference().findIntersectingResources(rsrc, rIds);
        for (int i(0); i< rIds.size(); ++i)
            if (findSubStr(rIds[i]->getName().c_str(), ".MtxHw_C"))
                return rIds[i]->getName();
        return rsrc.getName();
    }
    
    void printMtxSetting(Core::HWContext &hwc, const utl_IPinML &ipins, const char *what) {
        const Core::Resource &ipinRsrc(ipins.GetFilteredTesterBusResource());
        std::cout << "\nMtxSetup for: " << what << " : " << ipinRsrc << std::endl;
        Core::Register &reg(hwc.getRegister());
        for (Core::SlotRsrcIter sItr(ipinRsrc); !sItr.atEnd(); ++sItr) {
            Core::RegisterBus *rbus(sItr.getInstrument().getBus().findRegisterBus("MatrixBus"));
            if (!rbus) {
                std::cout << " No Matrix for slot: " << sItr.getSlotId() << std::endl;
                continue;
            }
            Core::SitelessHwResource mtxRsrcs(rbus->getRsrcId());
            unsigned int aval(0);
            for (Core::RsrcItemIter rItr(mtxRsrcs); !rItr.atEnd(); ++rItr) {
                reg.setResource(*rItr);
                unsigned int rval(reg.read(PHX_VI1x::SPIBUS::SMTX::RLY));
                aval |= rval;
                if (rval != 0)
                    std::cout << " " << findMtxRlyName(*rItr) << " RLY= " << std::hex << rval << std::dec << std::endl;
            }
            if (aval == 0)
                std::cout << " No Matrix programming for slot: " << sItr.getSlotId() << std::endl;
        }
        std::cout<<std::endl;
    }
#endif

    FloatS addUnitForVValue(const double& value)
    {
        static const StringS unit("V");
        FloatS valueWithUnit(value);
        valueWithUnit.SetUnitsIfUndefined(unit);
        return valueWithUnit;
    }
    
    FloatS addUnitForIValue(const double& value)
    {
        static const StringS unit("A");
        FloatS valueWithUnit(value);
        valueWithUnit.SetUnitsIfUndefined(unit);
        return valueWithUnit;
    }
    
    template<class T>
    T addUnitForVValue(const T& value)
    {
        static const StringS unit("V");
        T valueWithUnit(value);
        valueWithUnit.SetUnitsIfUndefined(unit);
        return valueWithUnit;
    }
    
    template<class T>
    T addUnitForIValue(const T& value)
    {
        static const StringS unit("A");
        T valueWithUnit(value);
        valueWithUnit.SetUnitsIfUndefined(unit);
        return valueWithUnit;
    }
    
    // CLASS UTL_VI1X_RESOURCE_DESCRIPTOR
    class UTL_VI1X_RESOURCE_DESCRIPTOR : public UTL_RESOURCE_ANALOG_DESCRIPTOR
    {
        public:
        // constructor
        UTL_VI1X_RESOURCE_DESCRIPTOR(std::string const &resource_type_name, 
                                     int num_channels_per_board, 
                                     int num_resources_per_channel, 
                                     int instance_offset, 
                                     evC_PinResourceType legacy_resource_type) :
          UTL_RESOURCE_ANALOG_DESCRIPTOR(resource_type_name, num_channels_per_board, num_resources_per_channel, instance_offset, legacy_resource_type, UTL::PINTYPE_VI_PIN) {}
        
        int GetResource(std::string const &the_res_name) const {
            if (the_res_name.empty())
                return UTL_NULL_RESOURCE;
            
            std::string new_res_name(the_res_name);
            int  resource = UTL_RESOURCE_ANALOG_DESCRIPTOR::GetResource(the_res_name);
            if (UTL_NULL_RESOURCE == resource) {
                new_res_name += "_A";
                resource = UTL_RESOURCE_ANALOG_DESCRIPTOR::GetResource(new_res_name);
            }
            return resource;
        }
    };

    int GetEnableVi1xVis16PrepareWaveformForce0Fix()
    {
        static int enable_vi1x_vis16_prepare_waveform_force_0_fix = -1;
        if (enable_vi1x_vis16_prepare_waveform_force_0_fix < 0)
            enable_vi1x_vis16_prepare_waveform_force_0_fix = UTLTestProgSupport::hasUserControlEnabled("Enable VI1x VIS16 PrepareWaveform Force 0 Fix") ? 1 : 0;
        return enable_vi1x_vis16_prepare_waveform_force_0_fix;
    }
}  // end of namespace

int VI_VI1_DRIVER::hwType = 0;
CSCInstrumentType * VI_VI1_DRIVER::m_instrument = 0;

// VI_VI1_DRIVER class
// driver name is the unique driver directory name
VI_VI1_DRIVER::VI_VI1_DRIVER() :
      UTL_DRIVER(DRIVER_NAME, "vi", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // Register all supported hardware types:
	hwType     = RegisterHardwareType(UTL_DMD_HWTYPE_VI1);
}

VI_VI1_DRIVER::~VI_VI1_DRIVER()
{
}

////////////////////////////////////////////////////////////////////////
//
//		GDT Class
//
// Define the GDT class to be used by this physical driver
//

class VI1_GDT_Instrument : public UTL_VI_GDT_Instrument
{
    public:
        VI1_GDT_Instrument(int hw_type) : UTL_VI_GDT_Instrument(hw_type) {}
    
        ~VI1_GDT_Instrument() { }
    
        virtual void InitializeSpecific(void);
};

void VI1_GDT_Instrument::InitializeSpecific( void )
{
    const char *xmlFile = "VI1.xml";

    //
    //    register the GDT panel for the hardware type
    //
    RegisterPanel(DRIVER_NAME, VI_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_VI1_Link", xmlFile, UTL_DMD_HWTYPE_VI1, GetHardwareType()));
    
    //
    //    register the all possible enum values for this physical GDT instrument
    //
    
    //    force types
    //
    StringS1D forceTypes(2) ;
    forceTypes[ 0 ] = "VI_FORCE_V";
    forceTypes[ 1 ] = "VI_FORCE_I";
    LoadEnums(VI_GDT_PR_FORCE_TYPE, forceTypes);
    
    //    connect paths enums
    //
    LoadEnum(VI_GDT_PR_CONNECT_PATH,  0, "VI_TO_DUT",       VI_TO_DUT);       // DUT
    LoadEnum(VI_GDT_PR_CONNECT_PATH,  1, "VI_DISCONNECTED", VI_DISCONNECTED); // DISCONNECTED
    
    //    connect HS mode enums
    //
    LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 0, "VI_MODE_LOCAL",   VI_MODE_LOCAL);   // LOCAL
    LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 1, "VI_MODE_REMOTE",  VI_MODE_REMOTE);  // REMOTE
    
    //    connect LS mode enums (Note: marked as "*" in VI Syntax doc for VI1 since HS/LS are not seperately controllable) 
    //
    LoadEnum(VI_GDT_PR_CONNECT_MODE_LS, 0, "VI_MODE_LOCAL",   VI_MODE_LOCAL);   // LOCAL
    LoadEnum(VI_GDT_PR_CONNECT_MODE_LS, 1, "VI_MODE_REMOTE",  VI_MODE_REMOTE);  // REMOTE
    
    //    measure method enums
    //
    LoadEnum(VI_GDT_PR_MEASURE_METHOD, 0, "MEASURE_PARALLEL", MEASURE_PARALLEL); // PARALLEL
    LoadEnum(VI_GDT_PR_MEASURE_METHOD, 1, "MEASURE_SERIAL",   MEASURE_SERIAL);   // SERIAL
    
    //    switch mode enums
    //
    LoadEnum(VI_GDT_PR_SWITCH_MODE, 0, "VI_SWITCH_HOT", VI_SWITCH_HOT);  //  HOT only
    
    //    gate state enums
    //
    LoadEnum(VI_GDT_PR_GATE_STATE, 0, "VI_GATE_ON",      VI_GATE_ON);      // ON
    LoadEnum(VI_GDT_PR_GATE_STATE, 1, "VI_GATE_OFF_LOZ", VI_GATE_OFF_LOZ); // OFF_LOZ
    
    //    filter type enums
    //
    LoadEnum(VI_GDT_PR_MEASURE_FILTER_TYPE, 0, "VI_FILTER_BYPASS",   VI_FILTER_BYPASS);   // BYPASS
    LoadEnum(VI_GDT_PR_MEASURE_FILTER_TYPE, 1, "VI_FILTER_LOW_PASS", VI_FILTER_LOW_PASS); // LOW PASS
    
    //    compensation type enums
    //
    LoadEnum(VI_GDT_PR_COMP_BW_TYPE, 0, "VI_COMP_MIN_RISE_TIME",     VI_COMP_MIN_RISE_TIME);     // MIN RISE TIME
    LoadEnum(VI_GDT_PR_COMP_BW_TYPE, 1, "VI_COMP_MIN_SETTLING_TIME", VI_COMP_MIN_SETTLING_TIME); // MIN SETTLING TIME
    LoadEnum(VI_GDT_PR_COMP_BW_TYPE, 2, "VI_COMP_MIN_OVERSHOOT",     VI_COMP_MIN_OVERSHOOT);     // MIN OVERSHOOT
    
    // ripple path enums
    //
    LoadEnum(VI_GDT_PR_RIPPLE_PATH, 0, "VI_RIPPLE_SOURCE",       VI_RIPPLE_SOURCE);       // SOURCE
    LoadEnum(VI_GDT_PR_RIPPLE_PATH, 1, "VI_RIPPLE_DISCONNECTED", VI_RIPPLE_DISCONNECTED); // DISCONNECT
    
    //
    // measure types
    //
    LoadEnum(VI_GDT_PR_MEASURE_TYPE, 0, measureTypes[ VI_MEASURE_UNDEFINED ], VI_MEASURE_UNDEFINED);
    LoadEnum(VI_GDT_PR_MEASURE_TYPE, 1, measureTypes[ VI_MEASURE_I ],         VI_MEASURE_I);
    LoadEnum(VI_GDT_PR_MEASURE_TYPE, 2, measureTypes[ VI_MEASURE_V ],         VI_MEASURE_V);
    LoadEnum(VI_GDT_PR_MEASURE_TYPE, 3, measureTypes[ VI_MEASURE_VDIFF ],     VI_MEASURE_VDIFF);
}

void VI_VI1_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
	// determine tester type
	// must be done only after board inventory in UTLDriverManager::bootTP()
	std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty() || testerType.compare("PHX"))
        return; // no tester type found (when no user_config) or unsupported tester type

	if (UTL_DRIVER_MODE_RUNTIME == mode) {
        // Register the resource descriptor:
        UTL_VI1X_RESOURCE_DESCRIPTOR *rsrc(new UTL_VI1X_RESOURCE_DESCRIPTOR(UTL_DMD_HWTYPE_VI1, Phoenix::VI1_MatrixDefines::ChanSize, Phoenix::VI1_MatrixDefines::PortSize, 1, EVc_AnalogPin ));
        rsrc->SetMaxSite(256);  // VI1 service layer software limited to 256 sites
    
        UTL_RESOURCE_BOARD_INFO boardInfo;
        boardInfo.HardwareType = hwType;
        boardInfo.Revision     = "";
        boardInfo.MinVariation = 0;
        boardInfo.MaxVariation = 255;
        boardInfo.BoardName    = UTL_PHX_BOARD_NAME_VI1;
        boardInfo.PartNumber   = "979-1708";
        rsrc->AddHardwareType(hwType, boardInfo);
    
        std::vector<std::string> vi1Prefixes;
        vi1Prefixes.push_back("VI");
        rsrc->SetPrefixes(vi1Prefixes);
    
        std::vector<std::string> vi1Suffixes;
        vi1Suffixes.push_back("A");
        vi1Suffixes.push_back("B");
        vi1Suffixes.push_back("C");
        vi1Suffixes.push_back("D");
        vi1Suffixes.push_back("Alt");
        rsrc->SetSuffixes(vi1Suffixes);
    
        RegisterResource(rsrc);
    }

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage() * Phoenix::VI1_MatrixDefines::ChanSize * Phoenix::VI1_MatrixDefines::PortSize);

    // Register properties here.
    // Properties that perform a read need the attribute UTL_PROPERTY_WITHOUT_GLOBAL_SS until the method can be re-implemented to avoid
    // performing the read so that bus sequences will not be precluded from using the property with VI1 resources. Methods that depend
    // on Status Poller reads are allowed to be used in bus sequences.
    
    // criteria for a property to be UTL_PROPERTY_THREAD_SAFE:
    //  - default is not thread safe
    //  - thread safe only for properties that modify hardware with (potentially) at least 2 register accesses
    // Thus not thread safe for noop props, sw only props (cache only...), one reg access props

#if 0
    // UTL_PROPERTY_THREAD_SAFE can not be used for properties that use indexer until SPR 155663 is fixed.
    // UTL_PROPERTY_THREAD_SAFE can not be used for properties that use UTL_SERIALIZER until the root cause of SPR 166884 is fixed.
#define USE_THREAD_SAFE  UTL_PROPERTY_THREAD_SAFE
#else
#define USE_THREAD_SAFE  UTL_PROPERTY_NORMAL
#endif
    UTL_PROPERTY_PINBASE_INDEXER const &indexerDef(UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer()); // per pin

    VI1prMtxState = 0;
        
    // Config
    RegisterProperty(PRConfigV    = new VI1_PR_FLOAT_MUX_PM1D(VI_PR_CONFIG_V,
                    UTL_PROPERTY_CACHE_ONLY, VI1_MIN_VOLTAGE, VI1_MAX_VOLTAGE, VI1_MAX_VOLTAGE, maxResourcesPerBucket, mux_paths_num));
    RegisterProperty(PRConfigI    = new VI1_PR_CONFIG_I(VI_PR_CONFIG_I,
                    static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket, mux_paths_num));
    RegisterProperty(PRConfigMode = new VI1_PR_CONFIG_MODE(VI_PR_CONFIG_MODE,
                    UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, VI_CONFIG_CONTINUOUS, mux_paths_num, {VI_CONFIG_PULSED /*no-op: not supported but no fault*/, VI_CONFIG_CONTINUOUS}));
    RegisterProperty(new VI1_PR_CONFIG_SETUP(VI_PR_CONFIG_SETUP, UTL_PROPERTY_WRITE_ONLY));
    
    // Connect
    RegisterProperty(PRconnectPath   = new VI1_PR_CONNECT_PATH(VI_PR_CONNECT_PATH, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, VI_DISCONNECTED, mux_paths_num, {VI_TO_DUT, VI_DISCONNECTED}));
    PRSavedConnectPath   = new VI1_PR_CONNECT_PATH(VI_PR(0), UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, VI_DISCONNECTED, mux_paths_num, {VI_TO_DUT, VI_DISCONNECTED});
    RegisterProperty(PRconnectModeHs = new VI1_PR_HS_CONNECT_MODE(VI_PR_HS_CONNECT_MODE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, VI_MODE_LOCAL, mux_paths_num, {VI_MODE_LOCAL, VI_MODE_REMOTE}));
    RegisterProperty(PRconnectModeLs = new VI1_PR_LS_CONNECT_MODE(VI_PR_LS_CONNECT_MODE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, VI_MODE_LOCAL, mux_paths_num, {VI_MODE_LOCAL, VI_MODE_REMOTE}));
    RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<VI_SWITCH_MODE>(VI_PR_SWITCH_MODE,
                    static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE), 0, VI_SWITCH_HOT, indexerDef,
                    {VI_SWITCH_AUTO /*no-op: not supported but no fault*/, VI_SWITCH_HOT}));
    
    RegisterProperty(PRGateState    = new VI1_PR_GATE_STATE(VI_PR_GATE_STATE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | USE_THREAD_SAFE), maxResourcesPerBucket, mux_paths_num));
    RegisterProperty(PRConnectSetup = new VI1_PR_CONNECT_SETUP(VI_PR_CONNECT_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | USE_THREAD_SAFE)));
    RegisterProperty(new VI1_PR_SURETEST_SUPPORT(VI_PR_SURETEST_SUPPORT, UTL_PROPERTY_WITHOUT_CACHE));
    
    RegisterProperty(PRMeasureTrigStatusStart      = new VI1_PR_TRIGGER_STATUS(VI_PR_MEASURE_TRIGGER_STATUS_START, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, CONNECT_OFF, mux_paths_num, {CONNECT_ON, CONNECT_OFF}));
    RegisterProperty(PRMeasureTrigStatusStep       = new VI1_PR_TRIGGER_STATUS(VI_PR_MEASURE_TRIGGER_STATUS_STEP,  UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, CONNECT_OFF, mux_paths_num, {CONNECT_ON, CONNECT_OFF}));
    RegisterProperty(PRMeasureTrigSyncRefStart     = new UTL_PROPERTY_STRING_MUX_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_START,
                    static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, "", mux_paths_num));
    RegisterProperty(PRMeasureTrigSyncRefStep      = new UTL_PROPERTY_STRING_MUX_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_STEP,
                    static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, "", mux_paths_num));
    RegisterProperty(PRMeasureTrigSyncRefLineStart = new VI1_PR_TRIGGER_SYNCREF_LINE(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, mux_paths_num));
    RegisterProperty(PRMeasureTrigSyncRefLineStep  = new VI1_PR_TRIGGER_SYNCREF_LINE(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP,  UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, mux_paths_num));
    RegisterProperty(PRSourceTrigStatusStart       = new VI1_PR_TRIGGER_STATUS(VI_PR_SOURCE_TRIGGER_STATUS_START, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, CONNECT_OFF, mux_paths_num, {CONNECT_ON, CONNECT_OFF}));
    RegisterProperty(PRSourceTrigStatusStep        = new VI1_PR_TRIGGER_STATUS(VI_PR_SOURCE_TRIGGER_STATUS_STEP,  UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, CONNECT_OFF, mux_paths_num, {CONNECT_ON, CONNECT_OFF}));
    RegisterProperty(PRSourceTrigSyncRefStart      = new UTL_PROPERTY_STRING_MUX_PM1D(VI_PR_SOURCE_TRIGGER_SYNCREF_START, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, "", mux_paths_num));
    RegisterProperty(PRSourceTrigSyncRefStep       = new UTL_PROPERTY_STRING_MUX_PM1D(VI_PR_SOURCE_TRIGGER_SYNCREF_STEP,  UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, "", mux_paths_num));
    RegisterProperty(PRSourceTrigSyncRefLineStart  = new VI1_PR_TRIGGER_SYNCREF_LINE(VI_PR_SOURCE_TRIGGER_SYNCREF_LINE_START, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, mux_paths_num));
    RegisterProperty(PRSourceTrigSyncRefLineStep   = new VI1_PR_TRIGGER_SYNCREF_LINE(VI_PR_SOURCE_TRIGGER_SYNCREF_LINE_STEP,  UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, mux_paths_num));
    RegisterProperty(new VI1_PR_TRIGGER_CONNECT(VI_PR_TRIGGER_CONNECT,
                    static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | USE_THREAD_SAFE)));
    
    // Force
    RegisterProperty(PRforceType      = new VI1_PR_FORCE_TYPE(VI_PR_FORCE_TYPE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, VI_FORCE_V, mux_paths_num, {VI_FORCE_V, VI_FORCE_I}));
    RegisterProperty(PRforceV         = new VI1_PR_FLOAT_MUX_PM1D(VI_PR_VFORCE, UTL_PROPERTY_CACHE_ONLY, VI1_MIN_VOLTAGE, VI1_MAX_VOLTAGE, 0.0, maxResourcesPerBucket, mux_paths_num));
    RegisterProperty(PRforceI         = new VI1_PR_IFORCE(VI_PR_IFORCE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket, mux_paths_num));
    RegisterProperty(PRforceVrange    = new VI1_PR_FLOAT_MUX_PM1D(VI_PR_VFORCE_RANGE, UTL_PROPERTY_CACHE_ONLY, VI1_MIN_VOLTAGE, VI1_MAX_VOLTAGE, VI1_DEFAULT_VRANGE, maxResourcesPerBucket, mux_paths_num));
    RegisterProperty(PRforceIrange    = new VI1_PR_IFORCE_RANGE(VI_PR_IFORCE_RANGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket, mux_paths_num));
    RegisterProperty(PRforceVclampMin = new VI1_PR_FLOAT_MUX_PM1D(VI_PR_VCLAMP_MIN, UTL_PROPERTY_CACHE_ONLY, VI1_MIN_VOLTAGE, VI1_MAX_VOLTAGE, VI1_DEFAULT_VCLAMP_MIN, maxResourcesPerBucket, mux_paths_num));
    RegisterProperty(PRforceVclampMax = new VI1_PR_FLOAT_MUX_PM1D(VI_PR_VCLAMP_MAX, UTL_PROPERTY_CACHE_ONLY, VI1_MIN_VOLTAGE, VI1_MAX_VOLTAGE, VI1_DEFAULT_VCLAMP_MAX, maxResourcesPerBucket, mux_paths_num));
    RegisterProperty(PRforceIclampMin = new VI1_PR_ICLAMP_MIN(VI_PR_ICLAMP_MIN, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket, mux_paths_num));
    RegisterProperty(PRforceIclampMax = new VI1_PR_ICLAMP_MAX(VI_PR_ICLAMP_MAX, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket, mux_paths_num));
    //RegisterProperty(new UTL_PROPERTY_BOOL_PM1D(VI_PR_RETURN_VCLAMP, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, false));
    //RegisterProperty(new UTL_PROPERTY_BOOL_PM1D(VI_PR_RETURN_ICLAMP, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, false));
    
    RegisterProperty(Vi1ConnectStateABUS = new VI1_PR_CONNECT_STATE_ABUS(VI_PR_CONNECT_STATE_ABUS, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, CONNECT_OFF, mux_paths_num, {CONNECT_ON, CONNECT_OFF}));
    RegisterProperty(new VI1_PR_ABUS_CONNECT_SETUP(VI_PR_ABUS_CONNECT_SETUP, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE))); 
    RegisterProperty(new VI1_PR_ABUS_CONNECT_QUERY(VI_PR_ABUS_CONNECT_QUERY, UTL_PROPERTY_READ_ONLY));
    
    // compensation
    RegisterProperty(new VI1_PR_DEFAULT_BANDWIDTH(VI_PR_DEFAULT_BANDWIDTH,
                    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty(PRCompVType = new VI1_PR_COMPENSATIONV_TYPE(VI_PR_COMPENSATIONV_TYPE,
                    UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, VI_COMP_MIN_SETTLING_TIME, mux_paths_num, {VI_COMP_MIN_RISE_TIME, VI_COMP_MIN_SETTLING_TIME, VI_COMP_MIN_OVERSHOOT}));
    RegisterProperty(PRCompVCLoad         = new VI1_PR_FLOAT_MUX_PM1D(VI_PR_COMPENSATIONV_CLOAD,
                    UTL_PROPERTY_CACHE_ONLY, VI1_MIN_CLOAD, VI1_MAX_CLOAD, VI1_MIN_CLOAD, maxResourcesPerBucket, mux_paths_num));
    RegisterProperty(PRCompBandWidth_freq = new VI1_PR_BANDWIDTH_FREQUENCY(VI_PR_BANDWIDTH_FREQUENCY,
                    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, mux_paths_num));
    RegisterProperty(new VI1_PR_BANDWIDTHV_SETUP(VI_PR_BANDWIDTHV_SETUP, UTL_PROPERTY_WRITE_ONLY));
    
    // Measure
    RegisterProperty(PRInvalidMeasValue = new UTL_PROPERTY_FLOAT_MUX_PM1D(VI_PR_INVALID_MEASURE_VALUE,
                    static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, VI1_INVALID_MEAS_VALUE, mux_paths_num));
    
    RegisterProperty(PRMeasClear        = new VI1_PR_MEASURE_CLEAR(VI_PR_MEASURE_CLEAR,
                    static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + USE_THREAD_SAFE)));
    
    RegisterProperty(PRMeasType         = new VI1_PR_MEASURE_TYPE(VI_PR_MEASURE_TYPE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, VI_MEASURE_V, mux_paths_num, {VI_MEASURE_I, VI_MEASURE_V, VI_MEASURE_VDIFF}));
    
    RegisterProperty(PRMeasVRange       = new VI1_PR_FLOAT_MUX_PM1D(VI_PR_MEASURE_VRANGE,
                    UTL_PROPERTY_CACHE_ONLY, VI1_MIN_VRANGE, VI1_MAX_VRANGE, VI1_DEFAULT_VRANGE, maxResourcesPerBucket, mux_paths_num));
    
                   PRMeasVdiffRange   = new VI1_PR_FLOAT_MUX_PM1D((UTL::VI_PR)(-1),
                    UTL_PROPERTY_CACHE_ONLY, VI1_MIN_VDIFF_RANGE, VI1_MAX_VDIFF_RANGE, VI1_MAX_VDIFF_RANGE, maxResourcesPerBucket, mux_paths_num );
    
    RegisterProperty(PRMeasIRange       = new VI1_PR_MEASURE_IRANGE(VI_PR_MEASURE_IRANGE,
                    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket, mux_paths_num));
    
    RegisterProperty(PRMeasMode         = new VI1_PR_MEASURE_MODE(VI_PR_MEASURE_MODE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, VI_MEASURE_AVERAGE, mux_paths_num, {VI_MEASURE_AVERAGE, VI_MEASURE_SAMPLES}));
    
    RegisterProperty(PRMeasInitialize   = new VI1_PR_MEASURE_INITIALIZE(VI_PR_MEASURE_INITIALIZE,
                    static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_CACHE + UTL_PROPERTY_WITHOUT_VALIDATE + USE_THREAD_SAFE)));
    
    RegisterProperty(PRMeasFilterType   = new VI1_PR_MEASURE_FILTER_TYPE(VI_PR_MEASURE_FILTER_TYPE,
                    UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, VI_FILTER_BYPASS, mux_paths_num, {VI_FILTER_BYPASS, VI_FILTER_LOW_PASS}));
    
    RegisterProperty(PRMeasFilterFreq   = new VI1_PR_FLOAT_MUX_PM1D(VI_PR_MEASURE_FILTER_FREQUENCY,
                    UTL_PROPERTY_CACHE_ONLY, 0.0, 25e3, VI1_MAX_MEASURE_BANDWIDTH, maxResourcesPerBucket, mux_paths_num));
    
    RegisterProperty(PRMeasMethod       = new VI1_PR_MEASURE_METHOD(VI_PR_MEASURE_METHOD,            //  pinless property - UTL_PROPERTY_WITHOUT_GLOBAL_SS 
                    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY)));  //            set by xs_ppmu, dpin96_ppmu and vis72_vi
    
    RegisterProperty(PRMeasDelay        = new VI1_PR_FLOAT_MUX_PM1D(VI_PR_MEASURE_DELAY,
                    UTL_PROPERTY_CACHE_ONLY, VI1_MIN_MEASURE_DELAY, VI1_MAX_MEASURE_DELAY, VI1_MIN_MEASURE_DELAY, maxResourcesPerBucket, mux_paths_num));
    
    RegisterProperty(PRMeasSamples      = new VI1_PR_UNSIGNED_MUX_PM1D(VI_PR_MEASURE_SAMPLES,
                    UTL_PROPERTY_CACHE_ONLY, VI1_MIN_MEASURE_SAMPLES, VI1_MAX_MEASURE_SAMPLES_CAPTURE, VI1_MIN_MEASURE_SAMPLES, maxResourcesPerBucket, mux_paths_num));
    
    RegisterProperty(PRMeasureSamplesAverageCount = new VI1_PR_UNSIGNED_MUX_PM1D(VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT,
                    UTL_PROPERTY_CACHE_ONLY, VIS16_SAMPLES_MIN, VI1_MAX_MEASURE_SAMPLES_AVERAGE, VIS16_SAMPLES_MIN, maxResourcesPerBucket, mux_paths_num));
    
    RegisterProperty(PRReadMeasAverage = new VI1_PR_READ_MEASURE_AVERAGE(VI_PR_READ_MEASURE_AVERAGE,
                    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY | USE_THREAD_SAFE | UTL_PROPERTY_WITHOUT_GLOBAL_SS ), maxResourcesPerBucket, mux_paths_num));
    
    RegisterProperty(PRReadMeasSamples = new VI1_PR_READ_MEASURE_SAMPLES(VI_PR_READ_MEASURE_SAMPLES,
                    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY | USE_THREAD_SAFE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
    
    RegisterProperty(PRReadMeasCount   = new VI1_PR_READ_MEASURE_COUNT(VI_PR_READ_MEASURE_COUNT,
                    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY | USE_THREAD_SAFE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxResourcesPerBucket, mux_paths_num));
    
    RegisterProperty(PRForceVSetup = new VI1_PR_FORCEV_SETUP(VI_PR_FORCEV_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | USE_THREAD_SAFE)));
    RegisterProperty(PRForceISetup = new VI1_PR_FORCEI_SETUP(VI_PR_FORCEI_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | USE_THREAD_SAFE)));
    
    RegisterProperty(new VI1_PR_MEASURE_SETUP(VI_PR_MEASURE_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | USE_THREAD_SAFE)));
    
    RegisterProperty(PRWaveSamples     = new VI1_PR_UNSIGNED_MUX_PM1D(VI_PR_WAVEFORM_SAMPLES,
                    UTL_PROPERTY_CACHE_ONLY, VI1_MIN_WAVEFORM_SIZE, VI1_MAX_WAVEFORM_SIZE, VI1_MIN_WAVEFORM_SIZE, maxResourcesPerBucket, mux_paths_num)); 
    
    RegisterProperty(PRWaveRange       = new VI1_PR_WAVEFORM_RANGE(VI_PR_WAVEFORM_RANGE,
                    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket, mux_paths_num)); 
    
    RegisterProperty(PRWaveSampleRate  = new VI1_PR_FLOAT_MUX_PM1D(VI_PR_WAVEFORM_SAMPLE_RATE,
                    UTL_PROPERTY_CACHE_ONLY, VI1_MIN_WAVEFORM_SAMPLE_RATE, VI1_MAX_WAVEFORM_SAMPLE_RATE * 1024, VI1_MIN_SAMPLE_RATE, maxResourcesPerBucket, mux_paths_num)); 
    
    RegisterProperty(PRWaveLoopCount   = new VI1_PR_UNSIGNED_MUX_PM1D(VI_PR_WAVEFORM_LOOP_COUNT,
                    UTL_PROPERTY_CACHE_ONLY, VI1_MIN_WAVEFORM_LOOP_COUNT, VI1_MAX_WAVEFORM_LOOP_COUNT, VI1_MAX_WAVEFORM_LOOP_COUNT, maxResourcesPerBucket, mux_paths_num)); 
    
    RegisterProperty(new VI1_PR_WAVEFORM_LOAD(VI_PR_WAVEFORM_LOAD,
                    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
    RegisterProperty(new VI1_PR_WAVEFORM_PREPARE(VI_PR_WAVEFORM_PREPARE,
                    static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE)));
    RegisterProperty(new VI1_PR_WAVEFORM_START(VI_PR_WAVEFORM_START,
                    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty(new VI1_PR_WAVEFORM_STOP(VI_PR_WAVEFORM_STOP,
                    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty(new VI1_PR_WAVEFORM_DELETE(VI_PR_WAVEFORM_DELETE, UTL_PROPERTY_WRITE_ONLY));
    RegisterProperty(new VI1_PR_WAVEFORM_SETUP_READ(VI_PR_WAVEFORM_SETUP_READ, UTL_PROPERTY_WRITE_ONLY));
    
    //-- Ripple
    RegisterProperty(PRRippleConnectPath = new VI1_PR_RIPPLE_CONNECT_PATH(VI_PR_RIPPLE_CONNECT_PATH,
                    UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, VI_RIPPLE_DISCONNECTED, mux_paths_num, {VI_RIPPLE_SOURCE, VI_RIPPLE_DISCONNECTED}));
    RegisterProperty(PRRippleMode = new VI1_PR_RIPPLE_MODE(VI_PR_RIPPLE_MODE,
                    static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE), 0, VI_RIPPLE_NONINVERTED, indexerDef, {VI_RIPPLE_NONINVERTED}));
    RegisterProperty(new VI1_PR_CONNECT_RIPPLE_SETUP(VI_PR_CONNECT_RIPPLE_SETUP, UTL_PROPERTY_WRITE_ONLY));
    
    //-- Misc a
    RegisterProperty(PRTimeout = new VI1_PR_TIMEOUT(VI_PR_TIMEOUT, UTL_PROPERTY_CACHE_ONLY)); 
    
    RegisterProperty(new VI1_PR_WAIT(VI_PR_WAIT,
                    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxResourcesPerBucket, mux_paths_num));
    RegisterProperty(new VI1_PR_WAIT_FOR_CHARGE(VI_PR_WAIT_FOR_CHARGE,
                    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket, mux_paths_num)); 
    
    RegisterProperty(new VI1_PR_ALARM_STATUS(VI_PR_ALARM_STATUS,
                    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
    
    RegisterProperty(new VI1_PR_DUTY_CYCLE_CREDIT(VI_PR_DUTY_CYCLE_CREDIT,
                    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket, mux_paths_num));
    RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D(VI_PR_VRAIL_MAX, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, VI1_MAX_VOLTAGE));
    RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D(VI_PR_VRAIL_MIN, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, VI1_MIN_VOLTAGE));
    RegisterProperty(new VI1_PR_RAILSV_SETUP(VI_PR_RAILSV_SETUP, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY)));
    
    RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<VI_ACCURACY_MODE>(VI_PR_ACCURACY,
                    static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE),
                    0, VI_ACCURACY_HIGH, indexerDef, {VI_ACCURACY_HIGH, VI_ACCURACY_LOW}));
    
    RegisterProperty(new VI1_PR_INITIALIZE(VI_PR_INITIALIZE,
                    static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | USE_THREAD_SAFE)));
    RegisterProperty(new VI1_PR_CLEAR_INSTRUMENT_PTR(VI_PR_CLEAR_INSTRUMENT_PTR,
                    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));
    
    RegisterProperty(new VI_LEVELS_INTERPRETER(this, hwType));
    
    RegisterProperty(new VI1_PIN_TYPE_INTERPRETER (this, hwType, maxResourcesPerBucket));
    
    RegisterProperty(new VI_MCL_EXECUTIVE(this, hwType));
    
    VI1MemCfg = VI1_MEM_CFG::getInstance(maxResourcesPerBucket * UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester());
    // CFM : Connect, Force, Measure
    RegisterProperty (PrCFM = new VI1_CFM(VI_PR_CFM, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));

    // Initialize the DUT Setup related properties
    initDeviceSetup(maxResourcesPerBucket * UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester());

    PrCFM->InitCriteria();
    
    // register the GDT instrument for the hardware type
    //
    RegisterGDTInstrument(new VI1_GDT_Instrument(hwType));
}

void VI_VI1_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
	OkayToUnload = true;

    // determine tester type
    // must be done only after board inventory in UTLDriverManager::bootTP()
    std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty() || testerType.compare("PHX")) {
        return; // no tester type found (when no user_config) or unsupported tester type
    }
    // BoardIDs is defined in the driver base class
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_PHX_BOARD_NAME_VI1);
}

CSCInstrumentType *VI_VI1_DRIVER::GetInstrumentPtr()
{
    if (!m_instrument) {
        m_instrument = UTL_DMDGetInstrumentType(DMD_TYPE);
    }
    return m_instrument;
}

void VI_VI1_DRIVER::initPropertyCachesForGang()
{
    GangMultiplierMap::iterator itr(gangMultiplierMap.begin());
    GangMultiplierMap::iterator end(gangMultiplierMap.end());
    for ( ; itr != end; ++itr) {
        int const inst(itr->first);
        unsigned int const gangMultiplier(itr->second);
        
        PRforceIclampMin->SetCache(inst, 0.0); // SPR175421 gangMultiplier * VI1_MIN_CURRENT);
        PRforceIclampMax->SetCache(inst, 0.0); // SPR175421 gangMultiplier * VI1_MAX_CURRENT);
        PRforceIrange->SetCache(inst, gangMultiplier * VI1_DEFAULT_IRANGE);
        PRMeasIRange->SetCache(inst, gangMultiplier * VI1_DEFAULT_IRANGE);
    }
}

void VI_VI1_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
    // Get DMD VI1 Instrument for all pins (or pin independent)
    // Note that we are not using m_instrument here, because after the
    // UTL_DRIVER_EVENT_PROGRAM_PINMAP event the instrument point1ers will change
    // and that will cause a crash if we save and use a pointer to invalid space.
    CSCInstrumentType *instrument = UTL_DMDGetInstrumentType(DMD_TYPE);

#ifdef DEBUG_FLAG
    std::cout << "@ VI_VI1_DRIVER::ProcessEvent(" << event << "), instrument = " << instrument << std::endl;
#endif

    if (!instrument)
        return; // resources not used (not created): nothing to do

    switch (event) {
        case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
            m_instrument = NULL;
        break;
        
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
            // VIGates, MGate, OGateHi, OGateLo off
            // Vforce 0V at 20V range, Iclamps 0A at 300uA range
            // slewrate fast, settling time slow
            // open kelvin link, open kelvin clamp
            // measure: filter BYPASS, sample freq 100kHz, sample count 10
            
            // initialize all property cache to match the hardware
            for (int idx = GetPropertiesNum(); --idx >= 0;)
                if (GetProperty(idx) && GetProperty(idx)->GetID() != VI_PR_CONFIG_I)
                    GetProperty(idx)->InitializeCache();
            
            initPropertyCachesForGang();
        break;
        
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
        break;
        
        case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
        {
            // VIGates, MGate, OGateHi, OGateLo off
            // Vforce 0V at 20V range, Iclamps 0A at 300uA range
            // open kelvin link, open kelvin clamp
        
            // initialize property cache to match the hardware
            // Connect
            GetProperty(VI_PR_CONNECT_PATH)->InitializeCache();
            GetProperty(VI_PR_HS_CONNECT_MODE)->InitializeCache();
            GetProperty(VI_PR_LS_CONNECT_MODE)->InitializeCache();
            GetProperty(VI_PR_SWITCH_MODE)->InitializeCache();
            GetProperty(VI_PR_GATE_STATE)->InitializeCache();
            GetProperty(VI_PR_RIPPLE_CONNECT_PATH)->InitializeCache();
            // Force
            GetProperty(VI_PR_FORCE_TYPE)->InitializeCache();
            GetProperty(VI_PR_VFORCE)->InitializeCache();
            GetProperty(VI_PR_IFORCE)->InitializeCache();
            GetProperty(VI_PR_VFORCE_RANGE)->InitializeCache();
            // call from initPropertyCachersForGang anyway GetProperty(VI_PR_IFORCE_RANGE)->InitializeCache();
            GetProperty(VI_PR_VCLAMP_MIN)->InitializeCache();
            GetProperty(VI_PR_VCLAMP_MAX)->InitializeCache();
            // call from initPropertyCachersForGang anyway GetProperty(VI_PR_ICLAMP_MIN)->InitializeCache();
            // call from initPropertyCachersForGang anyway GetProperty(VI_PR_ICLAMP_MAX)->InitializeCache();
            // Measure
            GetProperty(VI_PR_MEASURE_METHOD)->InitializeCache();
            GetProperty(VI_PR_MEASURE_SAMPLES)->InitializeCache();
            GetProperty(VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT)->InitializeCache();
            GetProperty(VI_PR_MEASURE_FILTER_TYPE)->InitializeCache();
            GetProperty(VI_PR_MEASURE_FILTER_FREQUENCY)->InitializeCache();
            GetProperty(VI_PR_MEASURE_DELAY)->InitializeCache();
            PRMeasVdiffRange->InitializeCache();
            // Misc
            GetProperty(VI_PR_TIMEOUT)->InitializeCache();
            // Compensation
            PRCompVType->InitializeCache();
            // setSlewRate(loadInitSigID, Fast);
            // setSettlingTime(loadInitSigID, Slow);
        
            // Alarm
            // GetProperty(VI_PR_ALARM_STATUS)->InitializeCache();
        
            initPropertyCachesForGang();
            break;
        }
        
        case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
        {
            // VIGates, MGate, OGateHi, OGateLo off
        
            PinML const &allPins(TestProg.GetActiveAdapterboard().GetPinList());
            if (allPins.Valid()) {
                Core::SiteHelper siteHelper(Core::ResourceManager::Reference().getLoadedSites()); // will cause testerbus LoadedSites to be used for the duration of this scope
                utl_IPinML iPins(UTL_GetInternalPinML(allPins));
                iPins.DisableInvalidPins();
                iPins.SetFilter(GetHardwareType(/*UTL_PHX_HWTYPE_VI1*/));
                Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
                Core::HWContext::ResourcePusher push(hwc, iPins.GetFilteredTesterBusResource());
                Cosmos::BitMask slotMatrixErrMask;
                
                // The idriver is called with no discernible resources, so operate on all known VI1 resources from testerbus area
                Core::TesterBus::ErrorStatus estat;
                for (Core::InstrItemRsrcIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
                    Core::Instrument &instr(itr.getInstrument());
#ifdef DEBUG_FLAG
                    std::cout << "  @EOT VI_VI1_DRIVER Check & Clear Status Slot[" << instr.getSlotId() << "]" << std::endl;
#endif
                    Core::HWContext::ResourcePusher push(hwc, *itr);
                    instr.fastReset(hwc);
                    instr.checkAndClearStatus(estat); // Check and clear the error status bits before next run
                }
                // Temp. code, till checkAndClearStatus() is called from system driver
                // Build the error message for reporting ErrorStatus
                bool hasError(false);
                std::ostringstream ostr;
                for (Core::TesterBus::ErrorStatus::MsgMap::const_iterator sitr(estat.msgMap().begin()), seitr(estat.msgMap().end()); sitr != seitr; ++sitr) {
                    for (Core::TesterBus::ErrorStatus::ErrList::const_iterator mitr(sitr->second.begin()), meItr(sitr->second.end()); mitr != meItr; ++mitr) {
                        hasError = true;
                        if (sitr->first < 0) ostr <<" System: 0x";
                        else ostr <<" Slot[" << sitr->first << "]: 0x";
                        ostr << std::hex << mitr->first << std::dec << " " << mitr->second << std::endl;
                        if ( std::string::npos != mitr->second.find("MTXERR") ) {
                            // flag that this slot had a matrix error
                            slotMatrixErrMask += sitr->first;
                        }
                    }
                }
                
                if (hasError) {
#if 0
                    if ( slotMatrixErrMask.any() ) {
                        utl_IPinML segPins(iPins);
                        for (Core::SegmentRsrcIter segItr(iPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                            if ( slotMatrixErrMask[segItr.getSlotId()] ) {
                                segPins.FilterToTesterBusRsrc(*segItr);
                                // TODO : Open all the Matrix connections for the board in this slot
                            }
                        }
                    }
#endif
                
                    // UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, ostr.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    std::cout << ostr.str().c_str() << std::endl;
                }
            }
            
            // initialize property cache to match the hardware
            // Connect
            GetProperty(VI_PR_CONNECT_PATH)->InitializeCache();
            GetProperty(VI_PR_SWITCH_MODE)->InitializeCache();
            GetProperty(VI_PR_GATE_STATE)->InitializeCache();
            GetProperty(VI_PR_RIPPLE_CONNECT_PATH)->InitializeCache();
            
            // SPR175421 initPropertyCachesForGang();
            break;
        }
        
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: // handled by dmd_system
            // hardReset() is called to write reset register on board
            // should be same state as after UTL_DRIVER_EVENT_PROGRAM_POST_LOAD
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
        case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
        default:
            break;
    }
}

//**************************************************************************************************
namespace {
    // VI1 is a plugin idriver. It is loaded by our instrument ConfigDriver.
    // This eliminates the "extern C get_<>_driver_instance() method.
    class VI1Factory : public UTL_DRIVER_MANAGER::PluginFactory<VI_VI1_DRIVER> {
        public:
        VI1Factory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<VI_VI1_DRIVER>(DRIVER_NAME) {
            propMgr = getPropertyManager();
            waveformMgr = UTL_WAVEFORM_MANAGER::GetVIInstance();
        }
        ~VI1Factory() {}
    };
    VI1Factory myFac;  // Our load-time instantiator. Replaces the extern C get_driver interface.
}
//**************************************************************************************************

OUTPUT_CURRENT_MODE getOutputCurrentMode (int inst)
{
    return ((PRforceType->GetCache(inst) == VI_FORCE_V &&
           PRforceVrange->GetCache(inst) > VI1_MAX_VOLTAGE_300mA) ||
           (PRforceType->GetCache(inst) == VI_FORCE_I &&
           ((PRforceI->GetCache(inst) >= 0 &&
           PRforceVclampMax->GetCache(inst) > VI1_MAX_VOLTAGE_300mA) ||
           (PRforceI->GetCache(inst) < 0 &&
           PRforceVclampMin->GetCache(inst) < VI1_MIN_VOLTAGE_300mA)))) ?
           OUTPUT_CURRENT_MODE_100mA: OUTPUT_CURRENT_MODE_300mA;
}

void VI1_PR_CONFIG_I::GetConstraints(const utl_IPinML& pins, FloatM1D &mini, FloatM1D &maxi) const
{
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter minItr(mini, pinItr);
    utl_IRWFloatM1DIter maxItr(maxi, pinItr);
    for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr) {
        // do we need to adjust max/min to support ganged mode? Or already handled from Pin Type Interpreter?
        const int inst = (*pinItr).GetInstance();
        *maxItr = PRConfigI->GetCache(inst);
        *minItr = -(*maxItr);
#ifdef  DEBUG_CONSTRAINTS
        printf ( "\t #### VI1_PR_CONFIG_I::GetConstraints : %d, %.3f\n", inst, (*maxItr) );
#endif
    }
}

bool VI1_PR_CONFIG_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONFIG_SETUP_STRUCT& st = (const UTL_VI_CONFIG_SETUP_STRUCT&) value;
    bool isPass(true);
    switch (st.Task) {
        case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
        // no-op: not supported but no fault
        break;
        case UTL_VI_SET_CONFIG_WITH_MODE_TASK: {
            VIConfigModeM1D config(pins.GetNumPins(), st.Config);
            isPass &= PRConfigMode->Validate(pins, config);
            // intentionally fall through to the code in the following case
        }
        case UTL_VI_SET_CONFIG_NO_MODE_TASK: {
            FloatM1D maxV(pins.GetNumPins(), st.MaxV);
            FloatM1D maxI(pins.GetNumPins(), st.MaxI);
            isPass &= PRConfigV->Validate(pins, maxV);
            isPass &= PRConfigI->Validate(pins, maxI);
        break;
        }
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                "Unsupported Task (VI.SetConfig or VI.SetConfigIndependent) for VI1",
                *propMgr->GetCurrentPins(), NO_SITES, "Property", GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
            isPass = false;
    }
    return isPass;
}

void VI1_PR_CONFIG_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_VI_CONFIG_SETUP_STRUCT& st = (const UTL_VI_CONFIG_SETUP_STRUCT&) value;
    
    switch (st.Task) {
        case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
            // no-op: not supported but no fault
            break;
        case  UTL_VI_SET_CONFIG_NO_MODE_TASK:
           break;
        case  UTL_VI_SET_CONFIG_WITH_MODE_TASK:
           break;
        default:
            break;
    }
}


void VI1_PR_CONNECT_SETUP::initSerializer()
{
    if (mRunOnce) 
    {
         // Configure the serialization criteria for connect-local
         ConnectCriteria.AddInt( CRITERIA_ID_PATH, UTL_CRITERION_MATCH, PRconnectPath, VI_TO_DUT );
         ConnectCriteria.AddInt( CRITERIA_ID_MODE, UTL_CRITERION_SCALAR, PRconnectModeHs );
         // Configure the serialization criteria for disconnect
         DisconnectCriteria.AddInt( CRITERIA_ID_PATH, UTL_CRITERION_MATCH, PRconnectPath, VI_DISCONNECTED );
         mRunOnce = false;
    }    
}

bool VI1_PR_CONNECT_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
    UTL_VI_CONNECT_STRUCT const &val = static_cast<UTL_VI_CONNECT_STRUCT const &>(value);
    switch (val.Task) {
        case UTL_VI_DISCONNECT_TASK:
            // only param is a bool, so nothing to validate
        break;
        
        case UTL_VI_CONNECT_TASK:
            // atomic validation
            // Note that this should be done through the property manager so that
            // it can save the values into the property cache in the event of
            // data entry when Write() will not be called.
            if (!PRconnectPath->Validate(pins, val.Path) ||
                !PRconnectModeHs->Validate(pins, val.HSMode))
                return false;
        break;
        
        case UTL_VI_CONNECT_DZ_TASK:
            // atomic validation
            // Note that this should be done through the property manager so that
            // it can save the values into the property cache in the event of
            // data entry when Write() will not be called.
            if (!PRconnectModeLs->Validate(pins, val.LSMode))
                return false;
        break;
        
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported Task (VI1/VI_CONNECT)",
              NO_SITES, IntS(val.Task), __FILE__, __LINE__);
        return false;
    }
    return true;
}



void VI1_PR_CONNECT_SETUP::getMatrixDataPinInternal( utl_IPinMLIter& piter,
                                                  Core::ResourceManager &rMgr,
                                                  UTL_PROPERTY_PINBASE_INDEXER const &mtxIndexer,
                                                  bool disconnectM,
                                                  VI_CONNECT_MODE connectMode,         
                                                  Core::SitelessHwResource& viProgDutRsrcs,
                                                  Core::SitelessHwResource& mtxFrcRsrcs,
                                                  Core::SitelessHwResource& mtxSnsRsrcs,
                                                  Core::SitelessHwResource& mtxDconRsrcs,
                                                  MatrixRelayData& mtxRelayData)

{
    Core::SitelessHwResource tmpRsrc;
    Core::SitelessHwResource tmpRsrcSlave;

    Core::ResourceItem const &viRItem((*piter).GetTesterBusResourceItem());
    int const viRelId(viRItem.getInstrRelativeId());
    int const baseRsrc(viRItem.getInstrInfo().getBaseRsrc()); // same baseRsrc for both vi & mtx rsrcs
    int const mtxHwId(Phoenix::VI1_MatrixDefines::calcMatrixId(viRelId) + baseRsrc);
    int mtxHwIdSlave(mtxHwId + 1);
    Core::ResourceItem const &mtxRItem(rMgr.getResourceItem(mtxHwId));
    Core::ResourceItem const &mtxRItemSlave(rMgr.getResourceItem(mtxHwIdSlave));
    if (!disconnectM && mtxFrcRsrcs.hasIntersect(mtxRItem) && !viProgDutRsrcs.hasIntersect(viRItem)) {
        int viRelIdOther(Phoenix::VI1_MatrixDefines::calcInstrRelId(mtxHwId - baseRsrc, mtxRelayData.find(mtxRItem).data()));
        Core::ResourceItem const &viRItemOther(rMgr.getResourceItem(viRelIdOther + baseRsrc));
        utl_PinSRec const &assignedPsRec(utl_PinSRec::Lookup(viRItemOther));
        const char *rsrcName(UTL_RESOURCE_MANAGER::instance()->GetResourceName(assignedPsRec.GetResource()));
        std::ostringstream detail;
        detail<<"Pin: "<<assignedPsRec.GetPinName()<<", Site: "<<assignedPsRec.GetSite();
        if (rsrcName != 0) detail<<", Resource: "<<rsrcName;
        UTL_ReportError (UTL_ERR_INVALID_SETUP, "Multiple pin assignment detected.",
                         (*piter), StringS(detail.str().c_str()), __FILE__, __LINE__);
        return;
    }
    viProgDutRsrcs |= viRItem;
    
    bool isGang(isGanged(*piter));
    // Accum mtx force / sense  Rsrcs. Also accum mtx disconnect rsrcs to allow cleanup of previous mtx connections per channel
    if (disconnectM && !VI1prMtxState->GetCache(mtxIndexer.GetPinInstance(*piter)))
        ; // do not accum if disconnect and already fully disconnected
    else {
        mtxFrcRsrcs |= mtxRItem; // Accumulate Force
        tmpRsrc   = rMgr.getResourceItem(mtxHwId + Phoenix::VI1_MatrixDefines::HSRsrcOffs); // Get tracking HiSense resource
        mtxSnsRsrcs |= tmpRsrc; // Accumulate sense: sns is both Hi/Lo
        if (isGang) {
            mtxFrcRsrcs |= mtxRItemSlave; // Accumulate slave ganged Force
            tmpRsrcSlave = rMgr.getResourceItem(mtxHwIdSlave + Phoenix::VI1_MatrixDefines::HSRsrcOffs); // Get tracking HiSense slave ganged resource
            mtxSnsRsrcs |= tmpRsrcSlave; // Accumulate slave ganged sense
        }
    }
    if (!disconnectM) {
        if (connectMode == VI_MODE_LOCAL) { // Local mode, sns rsrc is to Open.
            mtxDconRsrcs |= tmpRsrc;
            if (isGang)
                mtxDconRsrcs |= tmpRsrcSlave;
        }
        
        tmpRsrc |= mtxRItem; // mtx F & S rsrcs
        // master & slave data are always in sync, thanks to static only gang support, thus only need one rlyData
        if (isGang) {
            tmpRsrc |= mtxRItemSlave; // mtx F & S + F slave rsrcs
            tmpRsrc |= tmpRsrcSlave; // mtx F & S + F & S slave rsrcs
        }
        int rlyData(Phoenix::VI1_MatrixDefines::calcRlyData(viRelId));
        mtxRelayData.assign(tmpRsrc, rlyData);
    }
}

void VI1_PR_CONNECT_SETUP::getMatrixDataInternal(utl_IPinML const &pins, 
                                                 bool InstrToMatrixOnly,
                                                 bool disconnectM,
                                                 VI_CONNECT_MODE connectMode,         
                                                 Core::SitelessHwResource& mtxFrcRsrcs,
                                                 Core::SitelessHwResource& mtxSnsRsrcs,
                                                 Core::SitelessHwResource& mtxDconRsrcs,
                                                 MatrixRelayData& mtxRelayData)
{

    utl_IPinMLIter piter;
    VI1_PR_MTX_STATE *VI1prMtxState(getPrMtxState());
    UTL_PROPERTY_PINBASE_INDEXER const &mtxIndexer(VI1prMtxState->GetIndexer());
    int instance = 0;
    unsigned int pin_state = 0;

    if (!InstrToMatrixOnly) { // full disconnect: also disconnect mtx: accum mtx rsrcs and relayData
        Core::SitelessHwResource viProgDutRsrcs; // Programed Dut paths to differentiate duplicate paths from matrix re-usage (an error).
		// Calculate SmartMatrix program table.
        Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
        
        for (piter = pins.Begin(); !piter.End(); ++piter) {
            getMatrixDataPinInternal(piter, rMgr, mtxIndexer, disconnectM, connectMode, viProgDutRsrcs, mtxFrcRsrcs, mtxSnsRsrcs, mtxDconRsrcs, mtxRelayData);
        }//for(piter = pins.Begin(); !piter.End(); ++piter)
        
    }
}

void VI1_PR_CONNECT_SETUP::getMatrixData(utl_IPinML const &pins, 
                                         UTL_VI_CONNECT_STRUCT const &val,
                                         Core::SitelessHwResource& mtxFrcRsrcs,
                                         Core::SitelessHwResource& mtxSnsRsrcs,
                                         Core::SitelessHwResource& mtxDconRsrcs,
                                         MatrixRelayData& mtxRelayData)
{
    utl_IPinMLIter piter;
    bool disconnectM(UTL_VI_DISCONNECT_TASK == val.Task);
    VI1_PR_MTX_STATE *VI1prMtxState(getPrMtxState());
    UTL_PROPERTY_PINBASE_INDEXER const &mtxIndexer(VI1prMtxState->GetIndexer());
    int instance = 0;
    unsigned int pin_state = 0;


    if (!val.InstrToMatrixOnly) { // full disconnect: also disconnect mtx: accum mtx rsrcs and relayData
        Core::SitelessHwResource viProgDutRsrcs; // Programed Dut paths to differentiate duplicate paths from matrix re-usage (an error).
		// Calculate SmartMatrix program table.
        Core::ResourceManager &rMgr(Core::ResourceManager::Reference());

        utl_IREnumM1DIter hsmiter (val.HSMode, piter); // Local/Remote Sense mode is per-pin,
        for (piter = pins.Begin(); !piter.End(); ++piter) {
            VI_CONNECT_MODE mode(static_cast<VI_CONNECT_MODE>(*hsmiter));
            getMatrixDataPinInternal(piter, rMgr, mtxIndexer, disconnectM, mode, viProgDutRsrcs, mtxFrcRsrcs, mtxSnsRsrcs, mtxDconRsrcs, mtxRelayData);
        }//for(piter = pins.Begin(); !piter.End(); ++piter)

#if 0  // VI1x only supports VI_PR_SWITCH_MODE == VI_SWITCH_HOT
        // Gate Off where need it to prevent the Hot Switching of SmartMatix relays
        if (mtxFrcRsrcs.any() || mtxSnsRsrcs.any()) { // Has SmartMatrix setup
            // TODO : Only do this for pins with VI_PR_SWITCH_MODE == VI_SWITCH_AUTO
            VIGateStateM1D gateState(pins.GetNumPins());
            propMgr->GetProperty(VI_PR_GATE_STATE, pins, gateState);
            utl_IPinMLIter pinIter;
            utl_IRWEnumM1DIter gateStateIter(gateState, pinIter);
            CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
            if (!instrument) {
                std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
                return;
            }
            
            for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
                if (*gateStateIter == VI_GATE_ON) {
                    csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinIter)); 
                    instrument->gateOff(sigrefID);
                }
            }
        }
#else
#ifdef REPORT_POTENTIAL_HOT_SWITCH
        if (enableHotSwitchWarning && (mtxFrcRsrcs.any() || mtxSnsRsrcs.any())) { // Has SmartMatrix setup
            VIGateStateM1D gateState(pins.GetNumPins());
            propMgr->GetProperty(VI_PR_GATE_STATE, pins, gateState);
            utl_IPinMLIter pinIter;
            utl_IRWEnumM1DIter gateStateIter(gateState, pinIter);
            for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
                if (*gateStateIter == VI_GATE_ON) {
                    utl_PinM pin(utl_PinM::GetInternal(UTL_GetPinMFromPgid((*pinIter).GetPgid())));
                    std::cout << "WARNING! Potential Hot Switch requested. "
                            << "Pin: " << (*pinIter).GetPinName() << ", Site: " << (*pinIter).GetSite()
                            << " [" << pin.GetChannelName(pinIter->GetSite()) << "] is in GATE On state." << std::endl;
                }
            }
        }
#endif
#endif
    }
}

void VI1_PR_CONNECT_SETUP::connectMatrix(Core::HWContext &hwc,
                                         MatrixRelayData& mtxRelayData,
                                         Core::SitelessHwResource& mtxFrcRsrcs,
                                         Core::SitelessHwResource& mtxSnsRsrcs,
                                         Core::SitelessHwResource& mtxDconRsrcs)
                                         
{

    Core::SitelessHwResource tmpRsrc;
    Core::SitelessHwResource tmpRsrcSlave;
    int instance = 0;
    unsigned int pin_state = 0;

    if (!mtxRelayData.empty()) {
#ifdef PRINTMTX
        std::cout<<"mtxFrcRsrcs="<<mtxFrcRsrcs<<"\nmtxSnsRsrcs="<<mtxSnsRsrcs<<"\nmtxDconRsrcs="<<mtxDconRsrcs<<"\nmtxRelayData="<<std::endl;
        mtxRelayData.print(std::cout);
        std::cout<<"\n Open other Matrix paths prior to connecting Instrument to Matrix (force then sense)"<<std::endl;
#endif
        // Open "other" Matrix paths prior to connecting Instrument to Matrix (force then sense).
        Core::SitelessHwResource mtxNsRsrc;
        Core::Register &reg(hwc.getRegister());
        for (Core::SegmentRsrcIter segItr(mtxFrcRsrcs); !segItr.atEnd(); ++segItr) {
            mtxNsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
#ifdef PRINTMTX
            std::cout<<"  mtxNsRsrc, "<<mtxNsRsrc<<std::endl;
#endif
            for (MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(mtxNsRsrc)); !valItr.atEnd(); ++valItr) {
                unsigned int tmp_rly = 0;
                tmpRsrc  = valItr.getResource();
                tmpRsrc &= mtxDconRsrcs;
                if (tmpRsrc.any()) { // open "other" Force paths.
                    reg.setResource(tmpRsrc);
                    int openRlys(valItr.data() & OpenAllMtxNodeRelays); // OpenData = program control with data = 0.
                    reg.write(PHX_VI1x::SPIBUS::SMTX::RLY, openRlys); // Open force relays.
                    //*********
                          for (Core::RsrcItemIter rItr(tmpRsrc); !rItr.atEnd(); ++rItr) {
                              instance = GetMtxPinInstanceRes(rItr);
                              pin_state = VI1prMtxState->GetCache (instance);
                              tmp_rly = (openRlys >> Phoenix::VI1_MatrixDefines::RelayDataWEShift) & Phoenix::VI1_MatrixDefines::PortMask;
                              pin_state &= ~tmp_rly;   // open force relays
#ifdef PRINTMTX
                              std::cout<<"   Open force relays rItr="<<(*rItr)<<", instance="<<instance<<std::hex<<", pin_state=0x"<<VI1prMtxState->GetCache (instance)<<" -> 0x"<<pin_state<<std::dec<<std::endl;
#endif
                              VI1prMtxState->SetCache (instance, pin_state); // update cache
                          }
                    //*********
                          }
                tmpRsrc  = valItr.getResource();
                tmpRsrc -= mtxDconRsrcs;
                if (tmpRsrc.any()) { // Active force pins, needing other paths open.
                    reg.setResource(valItr.getResource()); // Point to all force rsrcs.
                    int openOtherRlys(~valItr.data() & OpenAllMtxNodeRelays); // OpenData = invert of program control with data = 0.
                    reg.write(PHX_VI1x::SPIBUS::SMTX::RLY, openOtherRlys); // Open 'Other' force relays.
                    //*********
                          for (Core::RsrcItemIter rItr(tmpRsrc); !rItr.atEnd(); ++rItr) {
                              instance = GetMtxPinInstanceRes(rItr);
                              pin_state = VI1prMtxState->GetCache (instance);
                              tmp_rly = (openOtherRlys >> Phoenix::VI1_MatrixDefines::RelayDataWEShift) & Phoenix::VI1_MatrixDefines::PortMask;
                              pin_state &= ~tmp_rly;   // open force relays
#ifdef PRINTMTX
                              std::cout<<"   Open 'Other' force relay rItr="<<(*rItr)<<", instance="<<instance<<std::hex<<", pin_state=0x"<<VI1prMtxState->GetCache (instance)<<" -> 0x"<<pin_state<<std::dec<<std::endl;
#endif
                              VI1prMtxState->SetCache (instance, pin_state); // update cache
                          }
                    //*********
                          }
            }
            reg.write(PHX_VI1x::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
            if (!mtxNsRsrc.hasIntersect(mtxSnsRsrcs)) { // If no sense pins, need to add the tag.
                Core::HwStatus::TagPtr tag(reg.getTag(0));
                if (!hwc.isSimMode())
                    tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
                hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
            }
        }
        for (Core::SegmentRsrcIter segItr(mtxSnsRsrcs); !segItr.atEnd(); ++segItr) { // Loop back thru for Sense
            mtxNsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
            for (MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(mtxNsRsrc)); !valItr.atEnd(); ++valItr) {
                tmpRsrc  = valItr.getResource();
                tmpRsrc &= mtxDconRsrcs;
                unsigned int tmp_rly = 0;
                if (tmpRsrc.any()) { // Local mode pin Sense paths to open.
                    reg.setResource(tmpRsrc);
                    int openRlys(valItr.data() & OpenAllMtxNodeRelays); // OpenData = program control with data = 0.
                    reg.write(PHX_VI1x::SPIBUS::SMTX::RLY, openRlys); // Open sense relays.
                    //*********
                          for (Core::RsrcItemIter rItr(tmpRsrc); !rItr.atEnd(); ++rItr) {
                              instance = GetMtxPinInstanceRes(rItr);
                              pin_state = VI1prMtxState->GetCache (instance);
                              tmp_rly = openRlys;
                              pin_state &= ~(tmp_rly << 4);   // disconnect sense relays
#ifdef PRINTMTX
                              std::cout<<"   Open sense relays rItr="<<(*rItr)<<", instance="<<instance<<std::hex<<", pin_state=0x"<<VI1prMtxState->GetCache (instance)<<" -> 0x"<<pin_state<<std::dec<<std::endl;
#endif
                              VI1prMtxState->SetCache (instance, pin_state); // update cache
                          }
                    //*********
                          }
                tmpRsrc  = valItr.getResource();
                tmpRsrc -= mtxDconRsrcs;
                if (tmpRsrc.any()) { // Active sense pins, needing other paths open.
                    reg.setResource(tmpRsrc);
                    int openOtherRlys(~valItr.data() & OpenAllMtxNodeRelays); // OpenData = invert of program control with data = 0.
                    reg.write(PHX_VI1x::SPIBUS::SMTX::RLY, openOtherRlys); // Open 'Other' sense relays.
                    //*********
                          for (Core::RsrcItemIter rItr(tmpRsrc); !rItr.atEnd(); ++rItr) {
                              instance = GetMtxPinInstanceRes(rItr);
                              pin_state = VI1prMtxState->GetCache (instance);
                              tmp_rly = openOtherRlys;
                              pin_state &= ~(tmp_rly << 4);   // disconnect sense relays
#ifdef PRINTMTX
                              std::cout<<"   Open 'Other' sense relay rItr="<<(*rItr)<<", instance="<<instance<<std::hex<<", pin_state=0x"<<VI1prMtxState->GetCache (instance)<<" -> 0x"<<pin_state<<std::dec<<std::endl;
#endif
                              VI1prMtxState->SetCache (instance, pin_state); // update cache
                          }
                    //*********
                          }
            }
            Core::HwStatus::TagPtr tag(reg.getTag(0));
            if (!hwc.isSimMode())
                tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
            hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
        }
        // Wait for SmartMatrix Relays to open before changing instrument setting.
        hwc.usDelay().wait(); // If No HW changes are needed, this is 0 time.
        
        // if (!mtxRelayData.empty()) { // Has SmartMatrix setup.
        //     Core::SitelessHwResource mtxNsRsrc;
        //     Core::Register &reg(hwc.getRegister());
        //     if (settlingTime != 0)
        //         for (Core::SegmentRsrcIter segItr(mtxFrcRsrcs); !segItr.atEnd(); ++segItr) {
        //             mtxNsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
        //             reg.setResource(mtxNsRsrc.getFirstResourceItem()); // Point to each SmartMatrix FPGA that will be written.
        //             reg.write(PHX_VI1x::SPIBUS::SMTX::WAIT, ((int)settlingTime)); // Post delay into SmartMatrix fifo.
        //         }
        
#ifdef PRINTMTX
        std::cout<<"\n Assure sense path connection is complete prior to closing force path"<<std::endl;
#endif
        // Assure sense path connection is complete prior to closing force path.
        for (Core::SegmentRsrcIter segItr(mtxSnsRsrcs); !segItr.atEnd(); ++segItr) {   // Loop back thru for all Sense.
            unsigned int tmp_rly = 0;
            
            mtxNsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
            tmpRsrc  = mtxNsRsrc;
            tmpRsrc -= mtxDconRsrcs; // Subtract disconnect sense resources.
            if (tmpRsrc.empty()) {
                reg.setResource(mtxNsRsrc); // Assure segment is referenced for tag.
            } else { // only program active sense resources.
#ifdef PRINTMTX
                std::cout<<"  tmpRsrc, "<<tmpRsrc<<std::endl;
#endif
                for (MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(tmpRsrc)); !valItr.atEnd(); ++valItr) {
                    mtxNsRsrc = valItr.getResource(); // Convert to a siteless resource to talk to HW.
                    reg.setResource(mtxNsRsrc); // Point to all affected rsrcs.
                    reg.write(PHX_VI1x::SPIBUS::SMTX::RLY, valItr.data()); // Close sense relays.
                    //*********
                          for (Core::RsrcItemIter rItr(mtxNsRsrc); !rItr.atEnd(); ++rItr) {
                              instance = GetMtxPinInstanceRes(rItr);
                              pin_state = VI1prMtxState->GetCache (instance);
                              tmp_rly = valItr.data() & Phoenix::VI1_MatrixDefines::PortMask;
                              pin_state |= (tmp_rly << VI1_MATRIX_PR_STATE_HS_Shift);   // Close sense relays.
#ifdef PRINTMTX
                              std::cout<<"   Close sense relays rItr="<<(*rItr)<<", instance="<<instance<<std::hex<<", pin_state=0x"<<VI1prMtxState->GetCache (instance)<<" -> 0x"<<pin_state<<std::dec<<std::endl;
#endif
                              VI1prMtxState->SetCache (instance, pin_state); // update cache
                          }
                    //*********
                          }
            }
            reg.write(PHX_VI1x::SPIBUS::SMTX::WAIT, 1); // Trigger wait (HW will determine if needed).
            // Post a relayWait condition into the HWContext.  This is linked to the UTL_DELAY_MANAGER.
            Core::HwStatus::TagPtr tag(reg.getTag(0));
            if (!hwc.isSimMode())
                tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
            hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
        }
        
        Core::SitelessHwResource tmpFRsrc(mtxFrcRsrcs);
        tmpFRsrc -= mtxDconRsrcs;
        for (Core::SegmentRsrcIter segItr(tmpFRsrc); !segItr.atEnd(); ++segItr) {   // Close force last.
            unsigned int tmp_rly = 0;
            tmpRsrc = *segItr; // Convert to a siteless resource to talk to HW.
#ifdef PRINTMTX
            std::cout<<"  tmpRsrc, "<<tmpRsrc<<std::endl;
#endif
            for (MatrixRelayData::iterator valItr(mtxRelayData.findPerValue(tmpRsrc)); !valItr.atEnd(); ++valItr) {
                mtxNsRsrc = valItr.getResource(); // Convert to a siteless resource to talk to HW.
                reg.setResource(mtxNsRsrc); // Point to Force rsrcs.
                reg.write(PHX_VI1x::SPIBUS::SMTX::RLY, valItr.data()); // Close force relays.
                //*********
                      for (Core::RsrcItemIter rItr(mtxNsRsrc); !rItr.atEnd(); ++rItr) {
                          instance = GetMtxPinInstanceRes(rItr);
                          pin_state = VI1prMtxState->GetCache (instance);
                          tmp_rly = valItr.data() & Phoenix::VI1_MatrixDefines::PortMask;
                          pin_state |= tmp_rly;   // Close force relays.
#ifdef PRINTMTX
                          std::cout<<"   Close force relays rItr="<<(*rItr)<<", instance="<<instance<<std::hex<<", pin_state=0x"<<VI1prMtxState->GetCache (instance)<<" -> 0x"<<pin_state<<std::dec<<std::endl;
#endif
                          VI1prMtxState->SetCache (instance, pin_state); // update cache
                      }
                //*********
                      }
            // Post a relayWait condition into the HWContext.  This is linked to the UTL_DELAY_MANAGER.
            Core::HwStatus::TagPtr tag(reg.getTag(0));
            if (!hwc.isSimMode())
                tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
            hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
        }
    } // End of Matrix connect section
}

void VI1_PR_CONNECT_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
    UTL_VI_CONNECT_STRUCT const &val = static_cast<UTL_VI_CONNECT_STRUCT const &>(value);
    
    if ( UTL_VI_CONNECT_DZ_TASK == val.Task ) { 
        // no-op: nothing to do here
        return;
    }
    bool disconnectM(UTL_VI_DISCONNECT_TASK == val.Task);
    VI1_PR_MTX_STATE *VI1prMtxState(getPrMtxState());
    UTL_PROPERTY_PINBASE_INDEXER const &mtxIndexer(VI1prMtxState->GetIndexer());
    utl_IPinMLIter piter;

	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, pins.GetFilteredTesterBusResource());
#ifdef PRINTMTX
	printMtxSetting(hwc, pins, "CONNECT_SETUP");
#endif

	// Handle Matrix control if HW is present.
    Core::SitelessHwResource mtxFrcRsrcs; // Accumulation of mtx force Rsrcs (siteless), PinSRec loop handles selected site(s).
    Core::SitelessHwResource mtxSnsRsrcs; //  and matrix SenseRsrcs
    Core::SitelessHwResource mtxDconRsrcs; // mtx Rsrcs to disconnect (force/sense)
    Core::SitelessHwResource tmpRsrc;
    Core::SitelessHwResource tmpRsrcSlave;
    typedef Core::SitelessResourceMemory<int> MatrixRelayData;
    MatrixRelayData mtxRelayData; // Organize data by unique values.

    getMatrixData(pins, val, mtxFrcRsrcs, mtxSnsRsrcs, mtxDconRsrcs, mtxRelayData);

    // Now do the VI Connect / Disconnect H/W twiddling
    Core::SitelessHwResource mtxNsRsrc;
    int instance = 0;
    unsigned int pin_state = 0;

	switch (val.Task) {
        case UTL_VI_DISCONNECT_TASK: {
            // Update the Non-Matrix HW (i.e. channel connections to the matrix)
            DisconnectInternal( pins );
            
            if (mtxFrcRsrcs.any() || mtxSnsRsrcs.any()) {
                // Has SmartMatrix setup
                // Wait for the instrument connnections to settle before changing the matrix connections
                hwc.usDelay().wait(); // the UTL_DelayManager is linked to the HWContext.usDelay()
                
                tmpRsrc  = mtxSnsRsrcs;
                tmpRsrc |= mtxFrcRsrcs;
                // Non-Matrix HW is already disconnected and settled.
                // Matrix paths are floating at this time: open sense and force paths together.
                // Note, the matrix sense connections take longer to settle.
                Core::Register & reg(hwc.getRegister());
                for (Core::SegmentRsrcIter segItr(tmpRsrc); !segItr.atEnd(); ++segItr) {
                    mtxNsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                    reg.setResource(mtxNsRsrc); // Point to force and sense resources.
                    reg.write(PHX_VI1x::SPIBUS::SMTX::RLY, OpenAllMtxNodeRelays); // Open the Matrix Force path, opens entire sense node.
                    Core::HwStatus::TagPtr tag(reg.getTag(0));
                    if (!hwc.isSimMode())
                        tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
                    hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
                }
                // update matrix relay state cache
                for (piter = pins.Begin(); !piter.End(); ++piter) {
                    int inst(mtxIndexer.GetPinInstance(*piter));
#ifdef DEBUG_FLAG
                    std::cout << "disconnect matrix force/sense: instance " << (*piter).GetInstance() << " => " << inst << std::endl;
#endif
                    VI1prMtxState->SetCache(inst, NO_MATRIX_PATH); // all force andd sense ports are open
                }
            }
            break;
	    }
	    case UTL_VI_CONNECT_TASK:

            // Connect the Smart MUX matrix
            connectMatrix(hwc, mtxRelayData, mtxFrcRsrcs, mtxSnsRsrcs, mtxDconRsrcs);

            // Update the Non-Matrix HW (i.e. channel connections to the matrix)
            connectSetup( pins, val );
            break;

        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported Task (VI1/VI_CONNECT)",
                NO_SITES, IntS(val.Task), __FILE__, __LINE__);
            break; // should never reach here thanks to Validate
    }
#if 0  // VI1x only supports VI_PR_SWITCH_MODE == VI_SWITCH_HOT
    if ( !val.InstrToMatrixOnly ) {
        // Restore Gate On state where it was gated off to prevent the Hot Switching of SmartMatix relays
        if (mtxFrcRsrcs.any() || mtxSnsRsrcs.any()) { // Has SmartMatrix setup
            // TODO : Only do this for pins with VI_PR_SWITCH_MODE == VI_SWITCH_AUTO
            VIGateStateM1D gateState(pins.GetNumPins());
            propMgr->GetProperty(VI_PR_GATE_STATE, pins, gateState);
            utl_IPinMLIter pinIter;
            utl_IRWEnumM1DIter gateStateIter(gateState, pinIter);
            CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
            if (!instrument) {
                std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
                return;
            }
            
            for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
                if (*gateStateIter == VI_GATE_ON) {
                    csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinIter); 
                    instrument->gateOn(sigrefID);
                }
            }
        }
    }
#endif
}
// UOD                                            Diamond VI1 Legacy
// VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL)     close(signalID, VIS_KELVIN_LINK )
//                                                connect(signalID );
// VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE)    open(signalID, VIS_KELVIN_LINK )
//                                                connect(signalID );
// VI.Disconnect(pins)                            open(signalID, VIS_KELVIN_LINK )
//                                                disconnect(signalID )

void VI1_PR_CONNECT_SETUP::ConnectInternal(UTL_SERIALIZER_DMD_ITER &iter, CSCInstrumentType *instrument)
{
    csc::SignalID sigrefID = iter.GetSignalID(VI_VI1_DRIVER::GetHardwareType());
    UTL::VI_CONNECT_PATH connectPath = (UTL::VI_CONNECT_PATH) iter.GetNewIntValue(CRITERIA_ID_PATH);
    UTL::VI_CONNECT_MODE connectMode = (UTL::VI_CONNECT_MODE) iter.GetNewIntValue(CRITERIA_ID_MODE);
    try {
        if (connectMode == VI_MODE_LOCAL) {
            instrument->close(sigrefID, CSC::DMD::VIS_KELVIN_LINK);
            instrument->connect(sigrefID);
        } else { // connectMode == VI_MODE_REMOTE
            instrument->open(sigrefID, CSC::DMD::VIS_KELVIN_LINK);
            instrument->connect(sigrefID);
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID)

    utl_IPinML ipins(iter.GetIPinML());
    utl_IPinMLIter pinItr(ipins.Begin());
    if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS) {
        for ( ; !pinItr.End(); ++pinItr) {
            int inst = (*pinItr).GetInstance();
            // since high/low sense cannot be controlled separately, low sense is affected by connect
            PRconnectPath->SetCache(inst, connectPath);
            PRconnectModeHs->SetCache(inst, connectMode);
            PRconnectModeLs->SetCache(inst, connectMode);
        } // for (utl_IPinMLIter pinItr = iter.GetPinML().Begin(); !pinItr.End(); ++pinItr)
    } else {
        const int inst = iter.GetPinSRec().GetInstance();
        PRconnectPath->SetCache(inst, connectPath);
        PRconnectModeHs->SetCache(inst, connectMode);
        // since high/low sense cannot be controlled separately, low sense is affected by connect
        PRconnectModeLs->SetCache(inst, connectMode);
    }
    DelayManager->QueueSystemDelay(VI1_RLY_ON_DLY_TYP);

}
void VI1_PR_CONNECT_SETUP::connectSetup(const utl_IPinML &pins, const UTL_VI_CONNECT_STRUCT &st)
{
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    // Connect: Start
	// This block ensures that the serializer is destructed and everything gets cleaned up
    UTL_SERIALIZER serializer(pins, ConnectCriteria);
    serializer.SetInt(CRITERIA_ID_PATH, st.Path);
    serializer.SetInt(CRITERIA_ID_MODE, st.HSMode);
	UTL_SERIALIZER_DMD_ITER  iter(serializer, instrument);
	iter.CacheUpdate(false);
	for (iter.Begin(); !iter.End(); ++iter) {
	    ConnectInternal(iter, instrument); 
	} // for( iter.Begin(); !iter.End(); ++iter )
}

void VI1_PR_CONNECT_SETUP::DisconnectInternal(const utl_IPinML &pins)
{
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_VI1_DRIVER::GetHardwareType()));
    try {
        instrument->open(sigrefID, CSC::DMD::VIS_KELVIN_LINK);
        instrument->disconnect(sigrefID);
        DelayManager->QueueSystemDelay(VI1_RLY_OFF_DLY_TYP);
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID)
    
    utl_IPinMLIter pinItr;
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int inst = (*pinItr).GetInstance();
        PRconnectPath->SetCache(inst, VI_DISCONNECTED);
        PRconnectModeHs->SetCache(inst, VI_MODE_LOCAL);
        // since high/low sense cannot be controlled separately, low sense is affected by disconnect
        PRconnectModeLs->SetCache(inst, VI_MODE_LOCAL);
    }  // pin
}

bool VI1_PR_SURETEST_SUPPORT::Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const
{
    const UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT &st((const UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT&) value);
    switch (st.Task)
    {
        case UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK:
        break;
        case UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK:
        break;
        default:
        {
            std::ostringstream s;
            s << "VI1" << ": Property '" << this->GetName() << "', Task '" << IntS(st.Task) << "' is not supported.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        }
        return false;
    }
    return true;
}

void VI1_PR_SURETEST_SUPPORT::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    const UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT &st((const UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT&) value);
    switch (st.Task)
    {
        case UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK:
        { 
            const UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT &st((const UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT&) value);

            CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
            VI1_PR_MTX_STATE *VI1prMtxState(getPrMtxState());
            UTL_PROPERTY_PINBASE_INDEXER const &mtxIndexer(VI1prMtxState->GetIndexer());

     	    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	    Core::HWContext::ResourcePusher rPusher(hwc, pins.GetFilteredTesterBusResource());
 
            Core::Resource disconnectedRsrcs;
            utl_IPinMLIter pinIter;
            FloatM1D VClampsMax(st.vClampMax);
            FloatM1D VClampsMin(st.vClampMin);
            utl_IRWFloatM1DIter vClampsMaxIter(VClampsMax, pinIter);
            utl_IRWFloatM1DIter vClampsMinIter(VClampsMin, pinIter);

            for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
            {
                int instance = pinIter->GetInstance();
                if (PRconnectPath->GetCache(instance) == VI_DISCONNECTED)
                {                     
                    csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinIter));

                    UTL_VI_CONNECT_STRUCT const &val = UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, EnumM1D<VI_CONNECT_PATH>(1, VI_TO_DUT), EnumM1D<VI_CONNECT_MODE>(1, VI_MODE_LOCAL), UTL_VOID);
                    
                    //PRConnectSetup->Write(disconnectedPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, EnumM1D<VI_CONNECT_PATH>(numPins, VI_TO_DUT), EnumM1D<VI_CONNECT_MODE>(numPins, VI_MODE_LOCAL), UTL_VOID));

                    Core::SitelessHwResource mtxFrcRsrcs; // Accumulation of mtx force Rsrcs (siteless), PinSRec loop handles selected site(s).
                    Core::SitelessHwResource mtxSnsRsrcs; //  and matrix SenseRsrcs
                    Core::SitelessHwResource mtxDconRsrcs; // mtx Rsrcs to disconnect (force/sense)
                    Core::SitelessHwResource tmpRsrc;
                    Core::SitelessHwResource tmpRsrcSlave;
                    typedef Core::SitelessResourceMemory<int> MatrixRelayData;
                    MatrixRelayData mtxRelayData; // Organize data by unique values. 
                    
                    Core::SitelessHwResource viProgDutRsrcs; // Programed Dut paths to differentiate duplicate paths from matrix re-usage (an error).
                    Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
		    // Calculate SmartMatrix program table.
                    PRConnectSetup->getMatrixDataPinInternal(pinIter, rMgr, mtxIndexer, false, VI_MODE_LOCAL, viProgDutRsrcs, mtxFrcRsrcs, mtxSnsRsrcs, mtxDconRsrcs, mtxRelayData);

                    PRConnectSetup->connectMatrix(hwc, mtxRelayData, mtxFrcRsrcs, mtxSnsRsrcs, mtxDconRsrcs);

                    try
                    {
                        instrument->close(sigrefID, CSC::DMD::VIS_KELVIN_LINK);
                        instrument->connect(sigrefID);
                    }
                    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID);

                    PRconnectPath->SetCache(instance, VI_TO_DUT);
                    PRconnectModeHs->SetCache(instance, VI_MODE_LOCAL);
                    PRconnectModeLs->SetCache(instance, VI_MODE_LOCAL);
                    DelayManager->QueueSystemDelay(VI1_RLY_ON_DLY_TYP);

                    //PRForceISetup->Write(disconnectedPins,  UTL_VI_FORCEI_SETUP_STRUCT (UTL_VI_FORCEI_WITH_CLAMPS_TASK, FloatM1D(numPins, 0), FloatM1D(numPins, VI1_DEFAULT_IRANGE), st.vClampMax, st.vClampMin));
                    
                    double accumulated_time = 0.0;
                    unsigned int const gangMultiplier(getGangMultiplier(*pinIter));
                    double iRange = VI1_DEFAULT_IRANGE;
                    iRange = PRForceISetup->getRange((iRange) / gangMultiplier) * gangMultiplier;

                    PRMeasIRange->SetCache(instance, fabs(iRange));
                    PRforceI->SetCache(instance, 0);
                    PRforceIrange->SetCache(instance, iRange);
                    PRforceVclampMax->SetCache(instance, *vClampsMaxIter);
                    PRforceVclampMin->SetCache(instance, *vClampsMinIter);

                    double force = 0;
                    double range = PRforceIrange->GetCache(instance);
                    double vClampMax = PRforceVclampMax->GetCache(instance);
                    double vClampMin = PRforceVclampMin->GetCache(instance);


                    double clamp = PRforceVclampMax->GetCache(instance);
                    double clamp_prom = promoteForceRange(VI_FORCE_V, clamp);
                    UTL::VI_FORCE_TYPE forceTypePrev = PRforceType->GetCache(instance);
                    PRforceType->SetCache(instance, VI_FORCE_I);
                    
                    try
                    {   
                        // to avoid clamp check errors in dmd due to caches in dmd
                        // if clamping at 60V range, setI then setV else setV then setI

                        if (clamp > VI1_MAX_VOLTAGE_300mA){
                            instrument->setIForce(sigrefID, range, force);
                        }

                        instrument->setVForce(sigrefID, clamp, clamp); 

                        if (clamp <= VI1_MAX_VOLTAGE_300mA){
                            instrument->setIForce(sigrefID, range, force);
                        }
                         
                        double vStep = 0.0;
                        if (forceTypePrev == VI_FORCE_V) {
                            vStep = fabs(clamp - PRforceV->GetCache(instance));
                        } else {
                            double vClampPrev = PRforceI->GetCache(instance) > 0 ? PRforceVclampMax->GetCache(instance) : PRforceVclampMin->GetCache(instance);
                            vStep = fabs(clamp - vClampPrev);
                        }
                        if (PRGateState->GetCache(instance) == VI_GATE_ON){
                            get_fv_settling_time(vStep, clamp, range, PRCompVType->GetCache(instance), PRCompVCLoad->GetCache(instance), accumulated_time);
                        }

                        PRforceVrange->SetCache(instance, clamp_prom);
                        if (PRMeasType->GetCache(instance) != VI_MEASURE_VDIFF){
                            PRMeasVRange->SetCache(instance, clamp_prom);
                        }
                    }
                    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
                        propMgr->GetPropertyName(VI_PR_IFORCE), addUnitForIValue(force),
                        propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), addUnitForIValue(range),
                        propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), addUnitForVValue(vClampMax),
                        propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), addUnitForVValue(vClampMin))


                    //PRGateState->Write(disconnectedPins, VIGateStateM1D(numPins, VI_GATE_ON));
                    
                    PRGateState->SetCache(instance, VI_GATE_ON);
                    double accumulated_time_gate = 0.0;
                    double vforce;
                    double vrange;
                    double irange;  

                    try
                    {
                        instrument->gateOn(sigrefID);
                        if ( PRGateState->GetCache(instance) ==  VI_GATE_ON) {
                            vforce = PRforceVclampMax->GetCache(instance);
                            vrange = vforce;
                            irange = PRforceIrange->GetCache(instance);
                            get_fv_settling_time(vforce, vrange, irange, PRCompVType->GetCache(instance), PRCompVCLoad->GetCache(instance), accumulated_time_gate);
                        }
                    }
                    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, propMgr->GetPropertyName(VI_PR_GATE_STATE), (const VIGateStateM1D) VI_GATE_ON)

                    if (accumulated_time_gate > 1e-9)
                        DelayManager->QueueSystemDelay(accumulated_time_gate);


                        PRSavedConnectPath->SetCache(instance, VI_DISCONNECTED);
                    }
                else
                    PRSavedConnectPath->SetCache(instance, VI_TO_DUT);
            }
        }
        break;
        case UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK:
        {

            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	    Core::HWContext::ResourcePusher rPusher(hwc, pins.GetFilteredTesterBusResource());

            CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
            VI1_PR_MTX_STATE *VI1prMtxState(getPrMtxState());
            UTL_PROPERTY_PINBASE_INDEXER const &mtxIndexer(VI1prMtxState->GetIndexer());

            Core::Resource disconnectedRsrcs;

            for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
            {
                int instance = pinIter->GetInstance();            
                if (PRSavedConnectPath->GetCache(instance) == VI_DISCONNECTED)
                {
                    csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinIter));

                    //PRGateState->Write(disconnectedPins, VIGateStateM1D(numPins, VI_GATE_OFF_HIZ));

                    PRGateState->SetCache(instance, VI_GATE_OFF_HIZ);
                    double vforce;
                    double vrange;
                    double irange;  
                    double accumulated_time = 0.0;
                    try 
                    {
                        instrument->gateOff(sigrefID );     
                    }
                    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, propMgr->GetPropertyName(VI_PR_GATE_STATE), (const VIGateStateM1D) VI_GATE_OFF_HIZ)
                    
                    if (accumulated_time > 1e-9)
                        DelayManager->QueueSystemDelay(accumulated_time);

                    //PRConnectSetup->Write(disconnectedPins, UTL_VI_CONNECT_STRUCT(UTL_VI_DISCONNECT_TASK, EnumM1D<VI_CONNECT_PATH>(numPins, VI_DISCONNECTED), EnumM1D<VI_CONNECT_MODE>(numPins, VI_MODE_LOCAL), UTL_VOID, false)); 
                    
                    Core::SitelessHwResource mtxFrcRsrcs; // Accumulation of mtx force Rsrcs (siteless), PinSRec loop handles selected site(s).
                    Core::SitelessHwResource mtxSnsRsrcs; //  and matrix SenseRsrcs
                    Core::SitelessHwResource mtxDconRsrcs; // mtx Rsrcs to disconnect (force/sense)
                    Core::SitelessHwResource tmpRsrc;
                    Core::SitelessHwResource tmpRsrcSlave;
                    typedef Core::SitelessResourceMemory<int> MatrixRelayData;
                    MatrixRelayData mtxRelayData; // Organize data by unique values.

                    Core::SitelessHwResource viProgDutRsrcs; // Programed Dut paths to differentiate duplicate paths from matrix re-usage (an error).
                    Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
		    // Calculate SmartMatrix program table.
                    PRConnectSetup->getMatrixDataPinInternal(pinIter, rMgr, mtxIndexer, true, VI_MODE_LOCAL, viProgDutRsrcs, mtxFrcRsrcs, mtxSnsRsrcs, mtxDconRsrcs, mtxRelayData);

                    try {
                        instrument->open(sigrefID, CSC::DMD::VIS_KELVIN_LINK);
                        instrument->disconnect(sigrefID);
                        DelayManager->QueueSystemDelay(VI1_RLY_OFF_DLY_TYP);
                    }
                    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID)

                    PRconnectPath->SetCache(instance, VI_DISCONNECTED);
                    PRconnectModeHs->SetCache(instance, VI_MODE_LOCAL);
                    // since high/low sense cannot be controlled separately, low sense is affected by disconnect
                    PRconnectModeLs->SetCache(instance, VI_MODE_LOCAL);

            
                    if (mtxFrcRsrcs.any() || mtxSnsRsrcs.any()) {
                        // Has SmartMatrix setup
                        // Wait for the instrument connnections to settle before changing the matrix connections
                        hwc.usDelay().wait(); // the UTL_DelayManager is linked to the HWContext.usDelay()
                        
                        tmpRsrc  = mtxSnsRsrcs;
                        tmpRsrc |= mtxFrcRsrcs;
                        // Non-Matrix HW is already disconnected and settled.
                        // Matrix paths are floating at this time: open sense and force paths together.
                        // Note, the matrix sense connections take longer to settle.
                        Core::Register & reg(hwc.getRegister());
                        Core::SitelessHwResource mtxNsRsrc;
                        for (Core::SegmentRsrcIter segItr(tmpRsrc); !segItr.atEnd(); ++segItr) {
                            mtxNsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
                            reg.setResource(mtxNsRsrc); // Point to force and sense resources.
                            reg.write(PHX_VI1x::SPIBUS::SMTX::RLY, OpenAllMtxNodeRelays); // Open the Matrix Force path, opens entire sense node.
                            Core::HwStatus::TagPtr tag(reg.getTag(0));
                            if (!hwc.isSimMode())
                                tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
                            hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
                        }
                        // update matrix relay state cache
                            int instanceMtx(mtxIndexer.GetPinInstance(*pinIter));
        #ifdef DEBUG_FLAG
                            std::cout << "disconnect matrix force/sense: instance " << (*piter).GetInstance() << " => " << inst << std::endl;
        #endif
                            VI1prMtxState->SetCache(instanceMtx, NO_MATRIX_PATH); // all force andd sense ports are open
                    }  
                }
            }
        }
        break;
        default: break;    
    }
}

bool VI1_PR_TRIGGER_SYNCREF_LINE::Validate(const utl_IPinML& pins, const IntM1D& syncRefLine) const
{
    utl_IPinMLIter pinItr;
    utl_IRIntM1DIter syncRefLineItr(syncRefLine, pinItr);
    
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int const syncRefNum(*syncRefLineItr);
        if(syncRefNum == INVALID_SYNCREF_LINE)
            return false;
    }
    return true;
}

bool VI1_PR_TRIGGER_CONNECT::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_TRIGGER_CONNECT_STRUCT& st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
    const VI_TRIGGER_TYPE type((VI_TRIGGER_TYPE) st.Type); // only scalar value
    // SyncRef was validated in the VI generic layer
    
    switch (st.Task) {
        case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
            if (type != VI_TRIGGER_START && type != VI_TRIGGER_STEP) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported Trigger Type (VI1/TRIGGER_CONNECT)",
                        NO_SITES, VITriggerTypeS(type), __FILE__, __LINE__);
                return false;
            }
            if (type == VI_TRIGGER_START) {
                if (!PRMeasureTrigSyncRefLineStart->Validate(pins, st.SyncRefLine))
                    return false;
            } else {
                if (!PRMeasureTrigSyncRefLineStep->Validate(pins, st.SyncRefLine))
                    return false;
            }
        break;
        case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
            if (type != VI_TRIGGER_START && type != VI_TRIGGER_STEP) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported Trigger Type (VI1/TRIGGER_CONNECT)",
                        NO_SITES, VITriggerTypeS(type), __FILE__, __LINE__);
                return false;
            }
        break;
        case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK:
            if (type != VI_TRIGGER_START && type != VI_TRIGGER_STEP) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported Trigger Type (VI1/TRIGGER_CONNECT)",
                        NO_SITES, VITriggerTypeS(type), __FILE__, __LINE__);
                return false;
            }
            if (type == VI_TRIGGER_START) {
                if (!PRSourceTrigSyncRefLineStart->Validate(pins, st.SyncRefLine))
                    return false;
            } else {
                if (!PRSourceTrigSyncRefLineStep->Validate(pins, st.SyncRefLine))
                    return false;
            }
        break;
        case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
            if (type != VI_TRIGGER_START && type != VI_TRIGGER_STEP) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported Trigger Type (VI1/TRIGGER_CONNECT)",
                        NO_SITES, VITriggerTypeS(type), __FILE__, __LINE__);
                return false;
            }
        break;
        default:
            return false;
    }
    return true;
}

void VI1_PR_TRIGGER_CONNECT::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (instrument == NULL) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "VI1_PR_TRIGGER_CONNECT::Write called for an undefined instrument type" << std::endl;
        return;
    }
    const UTL_VI_TRIGGER_CONNECT_STRUCT& st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
	const VI_TRIGGER_TYPE type((VI_TRIGGER_TYPE) st.Type); // only scalar value from the structure
	const StringS& syncRef(st.SyncRef); // only scalar value from the structure
	utl_IPinMLIter pinItr;
	utl_IRIntM1DIter syncRefLineItr(st.SyncRefLine, pinItr);

	switch (st.Task) {
	case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
		if (type == VI_TRIGGER_START) {
			UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
			// loop through active sites and set DMD HW sites
			for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
				int const dmdSite = UTL_DMDSites::getDMDSite(site);
				for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
                    int const inst((*pinItr).GetInstance());
					int const syncRefLine(*syncRefLineItr);
					if (!PRMeasureTrigStatusStart->IsRedundant(inst, CONNECT_ON) ||
                        !PRMeasureTrigStatusStep->IsRedundant(inst, CONNECT_OFF) ||
                        !PRMeasureTrigSyncRefStart->IsRedundant(inst, syncRef)   ||
                        !PRMeasureTrigSyncRefStep->IsRedundant(inst, emptyStr)) {
                        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
                        try {
                            instrument->connectSyncEvent(sigrefID, dmdSite, CSC::DMD::EVTTYPE_VIS16_ADC_TRIG, syncRefLine);
                            instrument->setExtMeasTrigger(sigrefID, vis16::T_Line);
                            instrument->setContinuousMeasMode(sigrefID, false);
                            // update the cache
                            PRMeasureTrigStatusStart->SetCache(inst, CONNECT_ON);
                            PRMeasureTrigStatusStep->SetCache(inst, CONNECT_OFF);
                            PRMeasureTrigSyncRefStart->SetCache(inst, syncRef);
                            PRMeasureTrigSyncRefStep->SetCache(inst, emptyStr);
                            PRMeasureTrigSyncRefLineStart->SetCache(inst, syncRefLine);
                            PRMeasureTrigSyncRefLineStep->SetCache(inst, INVALID_SYNCREF_LINE);
                        }
                        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr, propMgr->GetPropertyName(VI_PR_TRIGGER_CONNECT), VITriggerTypeS(type), "", UTL_VOID)
					}
				}
			}
		} else { // type == VI_TRIGGER_STEP
			UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
			// loop through active sites and set DMD HW sites
			for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
				int const dmdSite = UTL_DMDSites::getDMDSite(site);
				for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
                    int const inst((*pinItr).GetInstance());
					int const syncRefLine(*syncRefLineItr);
					if (!PRMeasureTrigStatusStart->IsRedundant(inst, CONNECT_OFF) ||
						!PRMeasureTrigStatusStep->IsRedundant(inst, CONNECT_ON)   ||
                        !PRMeasureTrigSyncRefStart->IsRedundant(inst, emptyStr)   ||
                        !PRMeasureTrigSyncRefStep->IsRedundant(inst, syncRef)) {
                        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
                        try {
                            instrument->connectSyncEvent(sigrefID, dmdSite, CSC::DMD::EVTTYPE_VIS16_ADC_TRIG, syncRefLine);
                            instrument->setExtMeasTrigger(sigrefID, vis16::T_Line);
                            instrument->setContinuousMeasMode(sigrefID, true);
							// update the cache
							PRMeasureTrigStatusStart->SetCache(inst, CONNECT_OFF);
							PRMeasureTrigStatusStep->SetCache(inst, CONNECT_ON);
							PRMeasureTrigSyncRefStart->SetCache(inst, emptyStr);
							PRMeasureTrigSyncRefStep->SetCache(inst, syncRef);
							PRMeasureTrigSyncRefLineStart->SetCache(inst, INVALID_SYNCREF_LINE);
							PRMeasureTrigSyncRefLineStep->SetCache(inst, syncRefLine);
						}
                        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr, propMgr->GetPropertyName(VI_PR_TRIGGER_CONNECT), VITriggerTypeS(type), "", UTL_VOID)
					}
				}
			}
		}
		break;
	case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
		if (type == VI_TRIGGER_START || type == VI_TRIGGER_STEP) {
			UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
			// loop through active sites and set DMD HW sites
			for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
				int const dmdSite = UTL_DMDSites::getDMDSite(site);
				for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
                    int const inst((*pinItr).GetInstance());
                    if (!PRMeasureTrigStatusStart->IsRedundant(inst, CONNECT_OFF) ||
                        !PRMeasureTrigStatusStep->IsRedundant(inst, CONNECT_OFF)  ||
                        !PRMeasureTrigSyncRefStart->IsRedundant(inst, emptyStr)   ||
                        !PRMeasureTrigSyncRefStep->IsRedundant(inst, emptyStr)) {
						int const syncRefLine(type == VI_TRIGGER_START ?
								PRMeasureTrigSyncRefLineStart->GetCache(inst) :
								PRMeasureTrigSyncRefLineStep->GetCache(inst));
						csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
						try {
                            instrument->disconnectSyncEvent(sigrefID, dmdSite, CSC::DMD::EVTTYPE_VIS16_ADC_TRIG, syncRefLine);
                            instrument->setExtMeasTrigger(sigrefID, vis16::T_Soft);
                            instrument->setContinuousMeasMode(sigrefID, false);
                            // update the cache
                            PRMeasureTrigStatusStart->SetCache(inst, CONNECT_OFF);
                            PRMeasureTrigStatusStep->SetCache(inst, CONNECT_OFF);
                            PRMeasureTrigSyncRefStart->SetCache(inst, emptyStr);
                            PRMeasureTrigSyncRefStep->SetCache(inst,  emptyStr);
                            PRMeasureTrigSyncRefLineStart->SetCache(inst, INVALID_SYNCREF_LINE);
                            PRMeasureTrigSyncRefLineStep->SetCache(inst, INVALID_SYNCREF_LINE);
                        }
                        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr, propMgr->GetPropertyName(VI_PR_TRIGGER_CONNECT), VITriggerTypeS(type), "", UTL_VOID)
                    }
                }
            }
        }
        break;
    case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK:
        if (type == VI_TRIGGER_START) {
            UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
            // loop through active sites and set DMD HW sites
            for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
                int const dmdSite = UTL_DMDSites::getDMDSite(site);
                for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
                    int const inst((*pinItr).GetInstance());
                    int const syncRefLine(*syncRefLineItr);
                    if (!PRSourceTrigStatusStart->IsRedundant(inst, CONNECT_ON) ||
                        !PRSourceTrigStatusStep->IsRedundant(inst, CONNECT_OFF)  ||
                        !PRSourceTrigSyncRefStart->IsRedundant(inst, syncRef) ||
                        !PRSourceTrigSyncRefStep->IsRedundant(inst, emptyStr)) {
                        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
                        try {
                            instrument->connectSyncEvent(sigrefID, dmdSite, CSC::DMD::EVTTYPE_VIS16_GENERATOR, syncRefLine);
                            instrument->setGeneratorTimer(sigrefID, 0.0, 1.0, vis16::T_Line);
                            // update the cache
                            PRSourceTrigStatusStart->SetCache(inst, CONNECT_ON);
                            PRSourceTrigStatusStep->SetCache(inst, CONNECT_OFF);
                            PRSourceTrigSyncRefStart->SetCache(inst, syncRef);
                            PRSourceTrigSyncRefStep->SetCache(inst, emptyStr);
                            PRSourceTrigSyncRefLineStart->SetCache(inst, syncRefLine);
                            PRSourceTrigSyncRefLineStep->SetCache(inst, INVALID_SYNCREF_LINE);
                        }
                        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr, propMgr->GetPropertyName(VI_PR_TRIGGER_CONNECT), VITriggerTypeS(type), "", UTL_VOID)
                    }
                }
            }
        } else {
            UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
            // loop through active sites and set DMD HW sites
            for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
                int const dmdSite = UTL_DMDSites::getDMDSite(site);
                for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
                    int const inst((*pinItr).GetInstance());
                    int const syncRefLine(*syncRefLineItr);
                    if (!PRSourceTrigStatusStep->IsRedundant(inst, CONNECT_ON)   ||
                        !PRSourceTrigStatusStart->IsRedundant(inst, CONNECT_OFF) ||
                        !PRSourceTrigSyncRefStart->IsRedundant(inst, emptyStr) ||
                        !PRSourceTrigSyncRefStep->IsRedundant(inst, syncRef)) {
                        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
                        try {
                            instrument->connectSyncEvent(sigrefID, dmdSite, CSC::DMD::EVTTYPE_VIS16_STEP_TRIG, syncRefLine);
                            instrument->setGeneratorTimer(sigrefID, 0.0, 1.0, vis16::T_Line);
                            // update the cache
                            PRSourceTrigStatusStart->SetCache(inst, CONNECT_OFF);
                            PRSourceTrigStatusStep->SetCache(inst, CONNECT_ON);
                            PRSourceTrigSyncRefStart->SetCache(inst, emptyStr);
                            PRSourceTrigSyncRefStep->SetCache(inst, syncRef);
                            PRSourceTrigSyncRefLineStart->SetCache(inst, INVALID_SYNCREF_LINE);
                            PRSourceTrigSyncRefLineStep->SetCache(inst, syncRefLine);
                        }
                        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr, propMgr->GetPropertyName(VI_PR_TRIGGER_CONNECT), VITriggerTypeS(type), "", UTL_VOID)
                    }
                }
            }
        }
        break;
	case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
		if (type == VI_TRIGGER_START || type == VI_TRIGGER_STEP) {
            UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
            // loop through active sites and set DMD HW sites
            for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
                int const dmdSite = UTL_DMDSites::getDMDSite(site);
                for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
                    int const inst((*pinItr).GetInstance());
                    if (!PRSourceTrigStatusStart->IsRedundant(inst, CONNECT_OFF) ||
                        !PRSourceTrigStatusStep->IsRedundant(inst, CONNECT_OFF)  ||
                        !PRSourceTrigSyncRefStart->IsRedundant(inst, emptyStr) ||
                        !PRSourceTrigSyncRefStep->IsRedundant(inst, emptyStr)) {
                        int const syncRefLine(type == VI_TRIGGER_START ?
                        PRSourceTrigSyncRefLineStart->GetCache(inst) :
                        PRSourceTrigSyncRefLineStep->GetCache(inst));
                        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
                        try {
                            instrument->disconnectSyncEvent(sigrefID, dmdSite, (type == VI_TRIGGER_START) ?
                                                CSC::DMD::EVTTYPE_VIS16_GENERATOR : CSC::DMD::EVTTYPE_VIS16_STEP_TRIG,
                                                syncRefLine);
                            instrument->setExtMeasTrigger(sigrefID, vis16::T_Soft);
                            instrument->setContinuousMeasMode(sigrefID, false);
                            // update the cache
                            PRSourceTrigStatusStart->SetCache(inst, CONNECT_OFF);
                            PRSourceTrigStatusStep->SetCache(inst, CONNECT_OFF);
                            PRSourceTrigSyncRefStart->SetCache(inst, emptyStr);
                            PRSourceTrigSyncRefStep->SetCache(inst, emptyStr);
                            PRSourceTrigSyncRefLineStart->SetCache(inst, INVALID_SYNCREF_LINE);
                            PRSourceTrigSyncRefLineStep->SetCache(inst, INVALID_SYNCREF_LINE);
                        }
                        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr, propMgr->GetPropertyName(VI_PR_TRIGGER_CONNECT), VITriggerTypeS(type), "", UTL_VOID)
                    }
                }
            }
		}
		break;
	default: // this should not happen
		break;
	}
}


void VI1_PR_GATE_STATE::WriteGateStateInternal(UTL_SERIALIZER_DMD_ITER &iter, 
                                  CSCInstrumentType  *instrument,
                                  const VIGateStateM1D &value,
                                  double &accumulated_time)
{
    double vforce;
    double vrange;
    double irange;   
    try {
        csc::SignalID sigrefID = iter.GetSignalID(VI_VI1_DRIVER::GetHardwareType());
        UTL::VI_GATE_STATE gateState = (UTL::VI_GATE_STATE) iter.GetNewIntValue(CRITERIA_ID_GATE_STATE);        
        setGateState(instrument, sigrefID, gateState);
        
        // if the gate is turn on, post a settling delay
        if (/*prevGateState == VI_GATE_OFF_LOZ &&*/ gateState == VI_GATE_ON) {
            if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS) {
                utl_IPinML ipins(iter.GetIPinML());
                for (utl_IPinMLIter piter(ipins.Begin()); !piter.End(); ++piter) {
                    const int inst((*piter).GetInstance());
                    if ( VI_GATE_OFF_LOZ != GetCache(inst) ) continue;
                    if (PRforceType->GetCache(inst) == VI_FORCE_V) {
                        vforce = PRforceV->GetCache(inst);
                        vrange = PRforceVrange->GetCache(inst);
                        irange = vforce < 0 ? -(PRforceIclampMin->GetCache(inst)) : PRforceIclampMax->GetCache(inst);
                    } else {
                        vforce = PRforceI->GetCache(inst) < 0 ? -(PRforceVclampMin->GetCache(inst)) : PRforceVclampMax->GetCache(inst);
                        vrange = vforce;
                        irange = PRforceIrange->GetCache(inst);
                    }
                    get_fv_settling_time(vforce, vrange, irange, PRCompVType->GetCache(inst), PRCompVCLoad->GetCache(inst), accumulated_time);
                } // for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
            } else {
                int inst = iter.GetPinSRec().GetInstance();
                if ( VI_GATE_OFF_LOZ == GetCache(inst) ) {
                    if (PRforceType->GetCache(inst) == VI_FORCE_V) {
                        vforce = PRforceV->GetCache(inst);
                        vrange = PRforceVrange->GetCache(inst);
                        irange = vforce < 0 ? -(PRforceIclampMin->GetCache(inst)) : PRforceIclampMax->GetCache(inst);
                    } else {
                        vforce = PRforceI->GetCache(inst) < 0 ? -(PRforceVclampMin->GetCache(inst)) : PRforceVclampMax->GetCache(inst);
                        vrange = vforce;
                        irange = PRforceIrange->GetCache(inst);
                    }
                    get_fv_settling_time(vforce, vrange, irange, PRCompVType->GetCache(inst), PRCompVCLoad->GetCache(inst), accumulated_time);
                }
            }
        }
    } // try .. catch
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, propMgr->GetPropertyName(VI_PR_GATE_STATE), value)
}

void VI1_PR_GATE_STATE::Write(const utl_IPinML &pins, const VIGateStateM1D &value)
{
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    
    // Gate State: Start
    { // This block ensures that the serializer is destructed and everything gets cleaned up
        double accumulated_time = 0.0;
        UTL_SERIALIZER serializer(pins, GateStateCriteria);
        serializer.SetInt(CRITERIA_ID_GATE_STATE, value);
        UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
        for (iter.Begin(); !iter.End(); ++iter) {
            WriteGateStateInternal(iter, instrument, value, accumulated_time);
        } // for( iter.Begin(); !iter.End(); ++iter )
        if (accumulated_time > 1e-9)
            DelayManager->QueueSystemDelay(accumulated_time);
    } // Gate State: End    
}

void VI1_PR_GATE_STATE::setGateState(CSCInstrumentType  * instrument,
                                  const csc::SignalID& sigrefID,
                                  const VI_GATE_STATE  gateState)
{
    switch (gateState) {
        case VI_GATE_ON:
            instrument->gateOn(sigrefID);
        break;
        case VI_GATE_OFF_LOZ:
            instrument->gateOff(sigrefID );
        break;
        default:
        break;
    }
}


///////////////////////////////////////////////////////////////////////////////
// Analog/Cal BUS Connection Query Read

void VI1_PR_ABUS_CONNECT_QUERY::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
	utl_IPinMLIter piter;
	UTL_ABUS_CONNECT_QUERY_STRUCT& query = (UTL_ABUS_CONNECT_QUERY_STRUCT&)value;
	// Validate the path. We will do the validation here since this is a
	// Read property and the Validate method is not called.
    if (query.Path != SYS_PATH_INSTRUMENT) {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect path specified",
          UTL_VOID, NO_SITES, "Path", query.Path, __FILE__, __LINE__);
		return;
	}

  	// The instrument supports only CALBUS connections
    for (piter = pins.Begin(); !piter.End(); piter++) {
		int  pin_index = (*piter).GetPinIndex();
		SITE site      = (*piter).GetSite();

		switch (query.Mode)
		{
			case SYS_VI_MODE_LOCAL:
				query.ConnectionNum[site][pin_index] = 2;
				query.ConnectionPoints[site][pin_index][0] = UTL_CALBUS_HF | UTL_CALBUS_LF;
				query.ConnectionID[site][pin_index][0] 	   = VI1_ABUS_CONNECTION_CALBUS_LOCAL_HFLF;
				query.ConnectionPoints[site][pin_index][1] = UTL_CALBUS_HF;
				query.ConnectionID[site][pin_index][1] 	   = VI1_ABUS_CONNECTION_CALBUS_LOCAL_HF;
				break;
			default:
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect mode specified",
                                UTL_VOID, NO_SITES, "Mode", query.Mode, __FILE__, __LINE__);
		}
	}
}

////////////////////////////////////////////////////////////////////////////////
//  ABUS_CONNECT_SETUP

void VI1_PR_ABUS_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    CSCVIS16Type *instr = (CSCVIS16Type *)instrument;
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    
    switch (setup.Task)
	{
        case UTL_ABUS_CONNECT_TASK:
        {
            utl_IPinMLIter piter;
            for (piter = pins.Begin(); !piter.End(); piter++) {
                csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
                int instance = (*piter).GetInstance();
                unsigned int slot = (*piter).GetBoardSlot();
                unsigned int channel = (*piter).GetBoardChannel();
    
                // instr->linkFS(sigrefID);
    
                instrument->connect(sigrefID);
                // setup DMM path to 2-wire mode with busDMM
                instr->setDMMCalSToCalBus(slot, Off, On, Off, Off, On, Off);
                //                              HF,  HS, Hg, LF,  LS, LG
                instr->setDMMToCalSBus   (slot, On, Off, On, On, Off, On);
                // instr->setAGNDToCalBus(slot, true, true);    // connect calbus to AGND
                //                              HF, HS, Hg, LS  true = all other channels open
                instr->setChannelToCalBus(slot, channel, On, On, On, On, false);
                Vi1ConnectStateABUS->SetCache(instance, CONNECT_ON);
                PRconnectPath->SetCache (instance, VI_TO_ABUS);
            }
            DelayManager->QueueSystemDelay(VI1_RLY_ON_DLY_TYP);
            break;
        }
        case UTL_ABUS_DISCONNECT_TASK:
        {
            utl_IPinMLIter piter;
            for (piter = pins.Begin(); !piter.End(); piter++) {
                csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
                int instance = (*piter).GetInstance();
                unsigned int slot = (*piter).GetBoardSlot();
                unsigned int channel = (*piter).GetBoardChannel();
    
                // instr->unlinkFS(sigrefID);
                //                              HF,  HS,  Hg,  LF,  LS,  LG
                instr->setDMMToCalSBus   (slot, Off, Off, Off, Off, Off, Off);
                instr->setDMMCalSToCalBus(slot, Off, Off, Off, Off, Off, Off);
                instr->setChannelToCalBus(slot, channel, Off, Off,  Off, Off, false);
                // instr->setAGNDToCalBus(slot, false, false);    // disconnect calbus to AGND
                Vi1ConnectStateABUS->SetCache(instance, CONNECT_OFF);
                PRconnectPath->SetCache (instance, VI_DISCONNECTED);
            }
            DelayManager->QueueSystemDelay(VI1_RLY_OFF_DLY_MAX);
            break;
        }
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported ABUS connect task",
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
}

void VI1_PR_ICLAMP_MIN::GetConstraints(const utl_IPinML& pins, FloatM1D &mini, FloatM1D &maxi) const
{
	utl_IPinMLIter pinItr;
	utl_IRWFloatM1DIter minItr(mini, pinItr);
	utl_IRWFloatM1DIter maxItr(maxi, pinItr);
	for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr) {
		// need to adjust max/min to support ganged mode
        const int inst = (*pinItr).GetInstance();
        unsigned int const gangMultiplier(getGangMultiplier(*pinItr));
        *minItr = gangMultiplier *
        ((getOutputCurrentMode(inst) == OUTPUT_CURRENT_MODE_300mA) ? VI1_MIN_CURRENT : VI1_MIN_CURRENT_60V);
		*maxItr = 0.0;

#ifdef  DEBUG_CONSTRAINTS
        printf ( "\t #### VI1_PR_ICLAMP_MIN::GetConstraints : %d, %d : Imax %.3f Imin %.3f\n", 
        inst, gangMultiplier, *maxItr, *minItr );
#endif
	}
}

void VI1_PR_ICLAMP_MAX::GetConstraints(const utl_IPinML& pins, FloatM1D &mini, FloatM1D &maxi) const
{
	utl_IPinMLIter pinItr;
	utl_IRWFloatM1DIter minItr(mini, pinItr);
	utl_IRWFloatM1DIter maxItr(maxi, pinItr);
	for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr) {
		// need to adjust max/min to support ganged mode
        const int inst = (*pinItr).GetInstance();
        unsigned int const gangMultiplier(getGangMultiplier(*pinItr));
        *minItr = 0.0;
		*maxItr = gangMultiplier *
            ((getOutputCurrentMode(inst) == OUTPUT_CURRENT_MODE_300mA) ? VI1_MAX_CURRENT : VI1_MAX_CURRENT_60V);

#ifdef  DEBUG_CONSTRAINTS
        printf ( "\t #### VI1_PR_ICLAMP_MAX::GetConstraints : %d, %d : Imax %.3f Imin %.3f\n", 
            inst, gangMultiplier, *maxItr, *minItr );
#endif
	}
}

void VI1_PR_IFORCE_RANGE::GetConstraints(const utl_IPinML& pins, FloatM1D &mini, FloatM1D &maxi) const
{
	utl_IPinMLIter pinItr;
	utl_IRWFloatM1DIter minItr(mini, pinItr);
	utl_IRWFloatM1DIter maxItr(maxi, pinItr);
	for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr) {
		// need to adjust max/min to support ganged mode
        const int inst = (*pinItr).GetInstance();
        unsigned int const gangMultiplier(getGangMultiplier(*pinItr));
        *maxItr = gangMultiplier *
            ((getOutputCurrentMode(inst) == OUTPUT_CURRENT_MODE_300mA) ? VI1_MAX_CURRENT : VI1_MAX_CURRENT_60V);
        *minItr = -(*maxItr);

#ifdef  DEBUG_CONSTRAINTS
        printf ( "\t #### VI1_PR_IFORCE_RANGE::GetConstraints : %d, %d : Imax %.3f Imin %.3f\n", 
            inst, gangMultiplier, *maxItr, *minItr );
#endif
	}
}

void VI1_PR_IFORCE::GetConstraints(const utl_IPinML& pins, FloatM1D &mini, FloatM1D &maxi) const
{
	utl_IPinMLIter pinItr;
	utl_IRWFloatM1DIter minItr(mini, pinItr);
	utl_IRWFloatM1DIter maxItr(maxi, pinItr);
	for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr) {
		// need to adjust max/min to support ganged mode
        const int inst = (*pinItr).GetInstance();
        unsigned int const gangMultiplier(getGangMultiplier(*pinItr));
        *maxItr = gangMultiplier *
            ((getOutputCurrentMode(inst) == OUTPUT_CURRENT_MODE_300mA) ? VI1_MAX_CURRENT : VI1_MAX_CURRENT_60V);
        *minItr = -(*maxItr);

#ifdef  DEBUG_CONSTRAINTS
        printf ( "\t #### VI1_PR_IFORCE::GetConstraints : %d, %d : Imax %.3f Imin %.3f\n", 
            inst, gangMultiplier, *maxItr, *minItr );
#endif
	}
}


void VI1_PR_FORCEV_SETUP::initSerializer()
{
    if (mRunOnce)
    {
        // Configure the serialization criteria for ForceV
        ForceVCriteria.AddDouble( CRITERIA_ID_FORCEV_ICLAMP_MAX, UTL_CRITERION_SCALAR, PRforceIclampMax );
        ForceVCriteria.AddDouble( CRITERIA_ID_FORCEV_ICLAMP_MIN, UTL_CRITERION_SCALAR, PRforceIclampMin );
        ForceVCriteria.AddDouble( CRITERIA_ID_FORCEV_IRANGE, UTL_CRITERION_SCALAR, PRMeasIRange );
        ForceVCriteria.AddDouble( CRITERIA_ID_FORCEV_IRANGE_CACHE, UTL_CRITERION_SCALAR, PRMeasIRange );
        ForceVCriteria.AddDouble( CRITERIA_ID_FORCEV_VFORCE, UTL_CRITERION_SCALAR, PRforceV );
        ForceVCriteria.AddDouble( CRITERIA_ID_FORCEV_VFORCE_CACHE, UTL_CRITERION_SCALAR, PRforceV );
        ForceVCriteria.AddDouble( CRITERIA_ID_FORCEV_VRANGE, UTL_CRITERION_SCALAR, PRforceVrange );
        ForceVCriteria.AddInt( CRITERIA_ID_FORCEV_FORCE_TYPE, UTL_CRITERION_CONSTANT, PRforceType, VI_FORCE_V );
        ForceVCriteria.AddDouble( CRITERIA_ID_FORCEV_ICONFIG, UTL_CRITERION_SCALAR, PRConfigI );
        // Configure the serialization criteria for SetClamps
        ClampVCriteria.AddDouble( CRITERIA_ID_FORCEV_ICLAMP_MAX, UTL_CRITERION_SCALAR, PRforceIclampMax );
        ClampVCriteria.AddDouble( CRITERIA_ID_FORCEV_ICLAMP_MIN, UTL_CRITERION_SCALAR, PRforceIclampMin );
        ClampVCriteria.AddDouble( CRITERIA_ID_FORCEV_IRANGE, UTL_CRITERION_SCALAR, PRMeasIRange );
        mRunOnce = false;
    }
}

bool VI1_PR_FORCEV_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
	UTL_VI_FORCEV_SETUP_STRUCT &val = const_cast<UTL_VI_FORCEV_SETUP_STRUCT &>(static_cast<UTL_VI_FORCEV_SETUP_STRUCT const &>(value));

    switch (val.Task) {
        case UTL_VI_FORCEV_TASK: // used only for validation
            if (!(ValidateForceV(pins, val)))
                return false; 
            break;
        
        case UTL_VI_FORCEV_WITH_RANGE_TASK:
            if (!(ValidateForceVWithRange(pins, val)))
                return false;     
            break;
        case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
            if (!ValidateForceVWithRangeAndClamps(pins, val))
                return false;
            break;
        
        case UTL_VI_SET_ICLAMPS_TASK: {
            // atomic validation
            bool isPass(true);
            isPass &= PRforceIclampMax->Validate(pins, val.Iclampmax);
            isPass &= PRforceIclampMin->Validate(pins, val.Iclampmin);
            return isPass;
            // no inter-dependent validation between IClamps
            break;
        }
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported Task (VI1/VI_FORCEV)",
                            NO_SITES, IntS(val.Task), __FILE__, __LINE__);
            return false;
    }
    return true;
}

void VI1_PR_FORCEV_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
    UTL_VI_FORCEV_SETUP_STRUCT const &val = static_cast<UTL_VI_FORCEV_SETUP_STRUCT const &>(value);
    switch (val.Task) {
        case UTL_VI_FORCEV_TASK:
        case UTL_VI_FORCEV_WITH_RANGE_TASK:
            SetForceVWithRange(pins, val);
            break;
        case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
            SetForceVWithIClamps(pins, val);
            break;        
        case UTL_VI_SET_ICLAMPS_TASK:
            SetIClamps(pins, val);
            break;
        default:
        break; // should never reach here thanks to Validate
    }
}

// should call dmd services layer for this
double VI1_PR_FORCEV_SETUP::getRange(double range) const
{
    if      (range <  -20.0)
        return VI1_MIN_VOLTAGE;
    else if (range <  -6.0)
        return -20.0;
    else if (range <  -2.0)
        return -6.0;
    else if (range <   0.0)
        return -2.0;
    else if (range <=  2.0)
        return  2.0;
    else if (range <=  6.0)
        return  6.0;
    else if (range <=  20.0)
        return  20.0;
    // else atomic validation of Vrange guaranties range <= VI1_MAX_VOLTAGE
    return VI1_MAX_VOLTAGE;
}

bool VI1_PR_FORCEV_SETUP::IsScalarIrangeConfigI(const utl_IPinML &pins) const
{
    // Figure out if the current config and range are the same:
    bool isSameIRange = true;
    bool isSameConfigI = true;
    bool firstTime = true;
    double scalarIRange, scalarConfigI;
    utl_IPinMLIter pinItr;
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int instance = (*pinItr).GetInstance();
        if (firstTime) {
            scalarConfigI = PRConfigI->GetCache(instance);
            scalarIRange = PRMeasIRange->GetCache(instance);
            firstTime = false;
        } else {
            if (scalarConfigI != PRConfigI->GetCache(instance)) 
                return false;
            if (scalarIRange != PRMeasIRange->GetCache(instance)) 
                return false;
        }
    }
    return (true);
}

bool VI1_PR_FORCEV_SETUP::ValidateForceV(utl_IPinML const &pins, const UTL_VI_FORCEV_SETUP_STRUCT &val) const
{
    // atomic validation
    if (!PRforceV->Validate(pins, val.Vforce))
        return false;        

    // Skip the check for 60V@100mA if called from the MCL executive, because
    // the Write will trim the range in that case:
    if (val.IsCalledFromMclExecutive)
        return true;
        
    bool isSameIRangeConfigI = IsScalarIrangeConfigI(pins);
    utl_IPinMLIter pinItr = pins.Begin();    

    if (isSameIRangeConfigI &&
        val.Vforce.GetDataConfig() == SV_SCALAR_S) {
        double force = fabs(val.Vforce.GetScalarValue());
        int instance = (*pinItr).GetInstance();
        double scalarConfigI = PRConfigI->GetCache(instance);
        double scalarIRange = PRMeasIRange->GetCache(instance);
        double iRange = fabs(scalarIRange);
        unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(scalarConfigI / VI1_MAX_CURRENT)));
        double clampRangeMax = 0.1 * gangMultiplier;
        if (force > VI1_MAX_VOLTAGE_300mA && iRange > clampRangeMax) {
            UTL_ReportError(UTL_ERR_INVALID_SETUP,
                            "Source Current range value out of range with selected voltage range",
                            *propMgr->GetCurrentPins(), NO_SITES,
                            propMgr->GetPropertyName(VI_PR_MEASURE_IRANGE), addUnitForIValue(scalarIRange),
                            "Max constraint of I Range", addUnitForIValue(clampRangeMax),
                            propMgr->GetPropertyName(VI_PR_VFORCE), addUnitForVValue(val.Vforce.GetScalarValue()),
                            propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), addUnitForVValue(getRange(force)),
                            __FILE__, __LINE__);
            return false;
        }
    } else {
        utl_IRFloatM1DIter forceItr(val.Vforce, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            int instance = (*pinItr).GetInstance();
            double force = fabs(*forceItr);
            double iRange = fabs(PRMeasIRange->GetCache(instance));
            unsigned int const gangMultiplier(getGangMultiplier(*pinItr));
            double clampRangeMax = 0.1 * gangMultiplier;
            if (force > VI1_MAX_VOLTAGE_300mA && iRange > clampRangeMax) {
                UTL_ReportError(UTL_ERR_INVALID_SETUP,
                                "Source Current range value out of range with selected voltage range",
                                *pinItr,
                                propMgr->GetPropertyName(VI_PR_MEASURE_IRANGE), addUnitForIValue(iRange),
                                "Max constraint of I Rrange", addUnitForIValue(clampRangeMax),
                                propMgr->GetPropertyName(VI_PR_VFORCE), addUnitForVValue(*forceItr),
                                propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), addUnitForVValue(getRange(force)),
                                __FILE__, __LINE__);
                return false;
            }
        }
    }
    return true;
}

bool VI1_PR_FORCEV_SETUP::ValidateForceVWithRange(const utl_IPinMLIter &pinItr, double vforce, double vrange, const double irange, const unsigned int gangMultiplier, const bool isCalledFromMclExecutive) const
{
    double const actualRange(fabs(getRange(vrange)));
    if ((vforce >= 0 && vforce > actualRange) || (vforce < 0 && vforce < (-actualRange))) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Force voltage value out of range",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_VFORCE), addUnitForVValue(vforce),
                        propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), addUnitForVValue(vrange),
                        "Min constraint", addUnitForVValue(-actualRange),
                        "Max constraint", addUnitForVValue(actualRange),
                        __FILE__, __LINE__);
        return false;
    }
    // validate Vforce within user constrained Vrange
    // do not promote user constrained range to actual hwrange
    // to validate against user constraints
    double const vrangeAbs(fabs(vrange));
    if (fabs(vforce) - vrangeAbs > getForceVLsb(actualRange)) { // the range is symmetrical
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Force voltage value out of constrained range",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_VFORCE), addUnitForVValue(vforce), 
                        propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), addUnitForVValue(vrange),
                        "Min constraint", addUnitForVValue(-vrangeAbs),
                        "Max constraint", addUnitForVValue(vrangeAbs),
                        __FILE__, __LINE__);
        return false;
    }
    
    // Skip the check for 60V@100mA if called from the MCL executive, because
    // the Write will trim the range in that case:
    if (isCalledFromMclExecutive)
        return true;
    
    double iRange = fabs(irange);
    double clampRangeMax = 0.1 * gangMultiplier;
    if (vrangeAbs > VI1_MAX_VOLTAGE_300mA && iRange > clampRangeMax) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Source Current range value out of range with selected voltage range",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_MEASURE_IRANGE), addUnitForIValue(iRange),
                        "Max constraint of I Range", addUnitForIValue(clampRangeMax),
                        propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), addUnitForVValue(vrange),
                        __FILE__, __LINE__);
        return false;
    }
    return true;
}

bool VI1_PR_FORCEV_SETUP::ValidateForceVWithRange(utl_IPinML const &pins, const UTL_VI_FORCEV_SETUP_STRUCT &val) const
 
{
    // atomic validation
    if (!PRforceV->Validate(pins, val.Vforce) || !PRforceVrange->Validate(pins, val.Vrange))
        return false;

    // inter-dependent validation
    // validate Vforce within Vrange
    utl_IPinMLIter pinItr = pins.Begin();
    bool isSameIRangeConfigI = IsScalarIrangeConfigI(pins);
    bool isScalarVforce(val.Vforce.GetDataConfig() == SV_SCALAR_S);
    bool isScalarVRange(val.Vrange.GetDataConfig() == SV_SCALAR_S);
    if (isSameIRangeConfigI && isScalarVforce && isScalarVRange)
    {
        int instance = (*pinItr).GetInstance();
        double scalarConfigI = PRConfigI->GetCache(instance);
        double scalarIRange = PRMeasIRange->GetCache(instance);
        const unsigned int gangMultiplier(static_cast<unsigned int>(static_cast<int>(scalarConfigI / VI1_MAX_CURRENT)));            
        double vforce = val.Vforce.GetScalarValue();
        double vrange = val.Vrange.GetScalarValue();
        if (!(ValidateForceVWithRange(pinItr, vforce, vrange, scalarIRange, gangMultiplier, val.IsCalledFromMclExecutive)))
            return false; 
    } else {
        utl_IRFloatM1DIter vforceItr(val.Vforce, pinItr);
        utl_IRFloatM1DIter vrangeItr(val.Vrange, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            int instance = (*pinItr).GetInstance();
            double irange = fabs(PRMeasIRange->GetCache(instance));
            const unsigned int gangMultiplier(getGangMultiplier(*pinItr));         
            if (!(ValidateForceVWithRange(pinItr, *vforceItr, *vrangeItr, irange, gangMultiplier, val.IsCalledFromMclExecutive)))
                return false;
        }
    }
    return true;
}

bool VI1_PR_FORCEV_SETUP::ValidateForceVWithRangeAndClamps(utl_IPinML const &pins, const UTL_VI_FORCEV_SETUP_STRUCT &val) const
{
    // SPR172618, validation of default I clamps limits are combined in ValidateForceVWithClamps.
    // With less pin iterations, the total run time of validation reduces a little.
    // This change also gets rid of the need of workaround in SPR174944 to switch force voltage range from 20V to 60V and
    // 60V to 20V. Since switch voltage range would set I measure range, the run time of VI.Force
    // might increase in this situation. But the time is close to the sum of run time of calling
    // VI.SetMeasureIRange and VI.Force before this fix. Moreover, the run time is also much less than
    // calling an additional VI.Force as the workaround described in SPR174944.
    if (!PRforceV->Validate(pins, val.Vforce) ||
        !PRforceVrange->Validate(pins, val.Vrange))
        return false;
 
    utl_IPinMLIter pinItr = pins.Begin();
    bool isSameIRangeConfigI = IsScalarIrangeConfigI(pins);
    bool const isImeasrangeSet(val.Imeasrange != UTL_VOID);
    bool isScalarImeasRange(!isImeasrangeSet || (isImeasrangeSet && val.Vforce.GetDataConfig() == SV_SCALAR_S && val.Imeasrange.GetDataConfig() == SV_SCALAR_S));
    
    if (isSameIRangeConfigI &&
        val.Iclampmax.GetDataConfig() == SV_SCALAR_S &&
        val.Iclampmin.GetDataConfig() == SV_SCALAR_S &&
        val.Vrange.GetDataConfig() == SV_SCALAR_S &&
        isScalarImeasRange) {
        // do not promote user constrained range to actual hwrange
        // to validate against user constraints
        double iclampMax = val.Iclampmax.GetScalarValue();
        double iclampMin = val.Iclampmin.GetScalarValue();        
        double vrange = val.Vrange.GetScalarValue();
        int instance = (*pinItr).GetInstance();
        double scalarConfigI = PRConfigI->GetCache(instance);
        unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(scalarConfigI / VI1_MAX_CURRENT)));        
        if (!ValidateForceVWithClamps(pinItr, iclampMin, iclampMax, vrange, gangMultiplier, val.IsCalledFromMclExecutive))
            return false;
        if (isImeasrangeSet) {
            double vforce = val.Vforce.GetScalarValue();      
            double imeasrange = val.Imeasrange.GetScalarValue();
            if (!ValidateForceVWithRange(pinItr, vforce, vrange, imeasrange, gangMultiplier, val.IsCalledFromMclExecutive))
                return false;
        }
    } else {
        utl_IRFloatM1DIter vrangeItr(val.Vrange, pinItr);
        utl_IRFloatM1DIter clampmaxItr(val.Iclampmax, pinItr);
        utl_IRFloatM1DIter clampminItr(val.Iclampmin, pinItr);
        utl_IRFloatM1DIter vforceItr(val.Vforce, pinItr);
        utl_IRFloatM1DIter imeasrangeItr(val.Imeasrange, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            // do not promote user constrained range to actual hwrange
            // to validate against user constraints
            unsigned int const gangMultiplier(getGangMultiplier(*pinItr));
            if (!ValidateForceVWithClamps(pinItr, *clampminItr, *clampmaxItr, *vrangeItr, gangMultiplier, val.IsCalledFromMclExecutive))
                return false;
            if (isImeasrangeSet && !ValidateForceVWithRange(pinItr, *vforceItr, *vrangeItr, *imeasrangeItr, gangMultiplier, val.IsCalledFromMclExecutive))
                return false;
        }
    }
    return true;
}

bool VI1_PR_FORCEV_SETUP::ValidateForceVWithClamps(const utl_IPinMLIter &pinItr, double iclampMin, double iclampMax, double vrange, const unsigned int gangMultiplier, const bool isCalledFromMclExecutive) const
{ 
    // Skip the check for 60V@100mA if called from the MCL executive, because
    // the Write will trim the clamps in that case:
    if (isCalledFromMclExecutive)
        return true;
 
    // do not promote user constrained range to actual hwrange
    // to validate against user constraints
    double range = fabs(vrange);
    double iclampMaxConstraint = 0;
    double iclampMinConstraint = 0;
    if (range > VI1_DEFAULT_VRANGE) {
        iclampMaxConstraint = VI1_MAX_CURRENT_60V * gangMultiplier;
        iclampMinConstraint = VI1_MIN_CURRENT_60V * gangMultiplier;
    } else {
        iclampMaxConstraint = VI1_MAX_CURRENT * gangMultiplier;
        iclampMinConstraint = VI1_MIN_CURRENT * gangMultiplier;
    }
    
    if (iclampMax > iclampMaxConstraint) {
        UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "Source Current Clamp value out of range with selected voltage range",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_ICLAMP_MAX), addUnitForIValue(iclampMax),
                        "Max constraint of I Clamp", addUnitForIValue(iclampMaxConstraint),
                        propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), addUnitForVValue(vrange),
                        "Selected Voltage Range", addUnitForVValue(getRange(range)),
                        __FILE__, __LINE__);
        return false;
    }
    if (iclampMin < iclampMinConstraint) {
        UTL_ReportError(UTL_ERR_INVALID_SETUP,
                        "Sink Current Clamp value out of range with selected voltage range",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_ICLAMP_MIN), addUnitForIValue(iclampMin),
                        "Min constraint of I Clamp", addUnitForIValue(iclampMinConstraint),
                        propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), addUnitForVValue(vrange),
                        "Selected Voltage Range", addUnitForVValue(getRange(range)),
                        __FILE__, __LINE__);
        return false;
    }
    return true;
}

void VI1_PR_FORCEV_SETUP::SetForceVWithRangeInternal(UTL_SERIALIZER_DMD_ITER &iter, CSCInstrumentType *instrument, bool isSequenceRecording, double &accumulated_time)
{
    csc::SignalID sigrefID = iter.GetSignalID(VI_VI1_DRIVER::GetHardwareType());
    UTL::VI_FORCE_TYPE forceType = (UTL::VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCEV_FORCE_TYPE);
    double prevForce = iter.GetOldDoubleValue(CRITERIA_ID_FORCEV_VFORCE_CACHE);
    double force = iter.GetNewDoubleValue(CRITERIA_ID_FORCEV_VFORCE);
    double range = iter.GetNewDoubleValue(CRITERIA_ID_FORCEV_VRANGE);
    double iClampMax = iter.GetOldDoubleValue(CRITERIA_ID_FORCEV_ICLAMP_MAX);
    double iClampMin = iter.GetOldDoubleValue(CRITERIA_ID_FORCEV_ICLAMP_MIN);
    double iRange = iter.GetNewDoubleValue(CRITERIA_ID_FORCEV_IRANGE);
    
    // Trim the irange if in 60V mode and called by an MCL:
    bool need_irange_trim = (iRange != iter.GetOldDoubleValue(CRITERIA_ID_FORCEV_IRANGE_CACHE));
    
    try {
        // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
        if (forceType == VI_FORCE_V && !need_irange_trim) {
            instrument->setVForce(sigrefID, range, force);
        } else {
            if (fabs(iRange) < fabs(iClampMax))
                iClampMax = fabs(iRange);
            if (fabs(iRange) < fabs(iClampMin))
                iClampMin = -fabs(iRange);
            
            double delay(instrument->setIClampNoWait(sigrefID, iRange, iClampMax, iClampMin));
            // Begin: This code should be removed when VI1 FPGA is fixed
            if (delay > 0.0) {
                // cannot do register read during sequence recording
                if ( !isSequenceRecording) {
                    // Need a dummy read to flush out the previous write before delay
                    double range(0.0);
                    instrument->getIClampRange(sigrefID, range);
                }
                DelayManager->Wait(delay);
            }
            // End: This code should be removed when VI1 FPGA is fixed
            
            instrument->setVForce(sigrefID, range, force);
        }
        // Need to update the cache AFTER a successful write to the hw
        if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS) {
            utl_IPinML ipins(iter.GetIPinML());
            for (utl_IPinMLIter piter(ipins.Begin()); !piter.End(); ++piter) {
                const int inst((*piter).GetInstance());
                if (PRGateState->GetCache(inst) == VI_GATE_ON)
                    get_fv_settling_time(force - prevForce, range, iClampMax < (-iClampMin) ? iClampMax : (-iClampMin), PRCompVType->GetCache(inst), PRCompVCLoad->GetCache(inst), accumulated_time);
            } // for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        } else {
            int inst = iter.GetPinSRec().GetInstance();
            if (PRGateState->GetCache(inst) == VI_GATE_ON)
                get_fv_settling_time(force - prevForce, range, iClampMax < (-iClampMin) ? iClampMax : (-iClampMin), PRCompVType->GetCache(inst), PRCompVCLoad->GetCache(inst), accumulated_time);
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
    propMgr->GetPropertyName(VI_PR_VFORCE), FloatS( force ),
    propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS( range ) )
    
}

void VI1_PR_FORCEV_SETUP::SetForceVWithRange( const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& val)
{
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    const bool isSeqRecording(UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording());
    double accumulated_time = 0.0;
    FloatM1D VRanges(val.Vrange);
    bool const isImeasrangeSet(val.Imeasrange != UTL_VOID);
    FloatM1D MeasIRanges( isImeasrangeSet ? val.Imeasrange : val.Vrange );
    // User ranges transformed to the HW ranges,
    utl_IPinMLIter pinItr;    
    utl_IRWFloatM1DIter rangeItr(VRanges, pinItr);
    utl_IRFloatM1DIter forceItr(val.Vforce, pinItr);
    utl_IRWFloatM1DIter measRangeItr(MeasIRanges, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int instance = (*pinItr).GetInstance();
        double vRange = getRange(*rangeItr);
        (*rangeItr) = vRange;
        if (PRMeasType->GetCache(instance) != VI_MEASURE_VDIFF)
            PRMeasVRange->SetCache(instance, fabs(vRange));
        
        unsigned int const gangMultiplier(getGangMultiplier(*pinItr));
        double iRange = (isImeasrangeSet ? (*measRangeItr) : PRMeasIRange->GetCache(instance));
        
        if (val.IsCalledFromMclExecutive && fabs(vRange) > VI1_MAX_VOLTAGE_300mA && fabs(iRange / gangMultiplier) > VI1_MAX_CURRENT_60V) {
            iRange = VI1_MAX_CURRENT_60V * gangMultiplier;
        }
        (*measRangeItr) = iRange;
        PRforceIrange->SetCache(instance, *forceItr < 0 ? -iRange : iRange);
    }
    
    // Force w/o clamps: Start
    { // This block ensures that the serializer is destructed and everything gets cleaned up
        UTL_SERIALIZER serializer(pins, ForceVCriteria);
        serializer.SetDouble(CRITERIA_ID_FORCEV_VFORCE, val.Vforce);
        serializer.SetDouble(CRITERIA_ID_FORCEV_IRANGE, MeasIRanges);
        serializer.SetDouble(CRITERIA_ID_FORCEV_VRANGE, VRanges);
        UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
        for (iter.Begin(); !iter.End(); ++iter) {
            SetForceVWithRangeInternal(iter, instrument, isSeqRecording, accumulated_time);
        } 
    } // Force w/o clamps: End
    if (accumulated_time > 1e-9)
        DelayManager->QueueSystemDelay(accumulated_time);
}

void VI1_PR_FORCEV_SETUP::SetForceVWithIClampsInternal(UTL_SERIALIZER_DMD_ITER &iter, CSCInstrumentType *instrument, bool isSeqRecording, double &accumulated_time)
{
    csc::SignalID sigrefID = iter.GetSignalID(VI_VI1_DRIVER::GetHardwareType());
    UTL::VI_FORCE_TYPE forceType = (UTL::VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCEV_FORCE_TYPE);
    double prevForce = iter.GetOldDoubleValue(CRITERIA_ID_FORCEV_VFORCE_CACHE);
    double force = iter.GetNewDoubleValue(CRITERIA_ID_FORCEV_VFORCE);
    double range = iter.GetNewDoubleValue(CRITERIA_ID_FORCEV_VRANGE);
    double iClampMax = iter.GetNewDoubleValue(CRITERIA_ID_FORCEV_ICLAMP_MAX);
    double iClampMin = iter.GetNewDoubleValue(CRITERIA_ID_FORCEV_ICLAMP_MIN);
    double iRange = iter.GetNewDoubleValue(CRITERIA_ID_FORCEV_IRANGE);
    
    // Trim the irange if in 60V mode and called by an MCL:
    if (fabs(iRange) < fabs(iClampMax))
        iClampMax = fabs(iRange);
    
    if (fabs(iRange) < fabs(iClampMin))
        iClampMin = -fabs(iRange);
    
    try {
        // to avoid clamp check errors in dmd due to caches in dmd
        // if forcing at 60V range, setI then setV else setV then setI
        if (range > VI1_MAX_VOLTAGE_300mA) {
            double delay(instrument->setIClampNoWait(sigrefID, iRange, iClampMax, iClampMin));
            // Begin: This code should be removed when VI1 FPGA is fixed
            if (delay > 0.0) {
                // cannot do register read during sequence recording
                if ( !isSeqRecording) {
                    // Need a dummy read to flush out the previous write before delay
                    double range(0.0);
                    instrument->getIClampRange(sigrefID, range);
                }
                DelayManager->Wait(delay);
            }
            // End: This code should be removed when VI1 FPGA is fixed
        }
        instrument->setVForce(sigrefID, range, force);
        if (range <= VI1_MAX_VOLTAGE_300mA) {
            // Irange is the max of |clamp| values
            double delay(instrument->setIClampNoWait(sigrefID, iRange, iClampMax, iClampMin));
            // Begin: This code should be removed when VI1 FPGA is fixed
            if (delay > 0.0) {
                // cannot do register read during sequence recording
                if ( !isSeqRecording) {
                    // Need a dummy read to flush out the previous write before delay
                    double range(0.0);
                    instrument->getIClampRange(sigrefID, range);
                }
                DelayManager->Wait(delay);
            }
            // End: This code should be removed when VI1 FPGA is fixed
        }           
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
    propMgr->GetPropertyName(VI_PR_VFORCE), FloatS( force ),
    propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS( range ),
    propMgr->GetPropertyName(VI_PR_ICLAMP_MAX), FloatS( iClampMax ),
    propMgr->GetPropertyName(VI_PR_ICLAMP_MIN), FloatS( iClampMin ) )
    
    // Need to update the cache AFTER a successful write to the hw
    if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS) {
        utl_IPinML ipins(iter.GetIPinML());
        for (utl_IPinMLIter piter(ipins.Begin()); !piter.End(); ++piter) {
            const int inst((*piter).GetInstance());
            if (PRGateState->GetCache(inst) == VI_GATE_ON)
            get_fv_settling_time(force - prevForce, range, iClampMax < (-iClampMin) ? iClampMax : (-iClampMin), PRCompVType->GetCache(inst), PRCompVCLoad->GetCache(inst), accumulated_time);
        } // for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
    } else {
        int inst = iter.GetPinSRec().GetInstance();
        if (PRGateState->GetCache(inst) == VI_GATE_ON)
            get_fv_settling_time(force - prevForce, range, iClampMax < (-iClampMin) ? iClampMax : (-iClampMin), PRCompVType->GetCache(inst), PRCompVCLoad->GetCache(inst), accumulated_time);
    }
}
void VI1_PR_FORCEV_SETUP::SetForceVWithIClamps( const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& val)
{
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    } 
    const bool isSeqRecording(UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording());

    double accumulated_time = 0.0;
    FloatM1D VRanges( val.Vrange );
    bool const isImeasrangeSet(val.Imeasrange != UTL_VOID);
    FloatM1D MeasIRanges( isImeasrangeSet ? val.Imeasrange : val.Vrange );
    // User ranges transformed to the HW ranges,
    utl_IPinMLIter pinItr;                
    utl_IRWFloatM1DIter rangeItr(VRanges, pinItr);
    utl_IRFloatM1DIter forceItr(val.Vforce, pinItr);
    utl_IRWFloatM1DIter measRangeItr(MeasIRanges, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int instance = (*pinItr).GetInstance();
        double vRange = getRange(*rangeItr);
        (*rangeItr) = vRange;
        if (PRMeasType->GetCache(instance) != VI_MEASURE_VDIFF)
            PRMeasVRange->SetCache(instance, fabs(vRange));
        
        unsigned int const gangMultiplier(getGangMultiplier(*pinItr));
        double iRange = (isImeasrangeSet ? (*measRangeItr) : PRMeasIRange->GetCache(instance));
        
        if (val.IsCalledFromMclExecutive && fabs(vRange) > VI1_MAX_VOLTAGE_300mA && fabs(iRange / gangMultiplier) > VI1_MAX_CURRENT_60V) {
            iRange = VI1_MAX_CURRENT_60V * gangMultiplier;
        }
        (*measRangeItr) = iRange;
        PRforceIrange->SetCache(instance, *forceItr < 0 ? -iRange : iRange);
    }
    // Force w/ range and with clamps: Start
    { // This block ensures that the serializer is destructed and everything gets cleaned up
        UTL_SERIALIZER serializer(pins, ForceVCriteria);
        serializer.SetDouble(CRITERIA_ID_FORCEV_VFORCE, val.Vforce);
        serializer.SetDouble(CRITERIA_ID_FORCEV_IRANGE, MeasIRanges);
        serializer.SetDouble(CRITERIA_ID_FORCEV_VRANGE, VRanges);
        serializer.SetDouble(CRITERIA_ID_FORCEV_ICLAMP_MAX, val.Iclampmax);
        serializer.SetDouble(CRITERIA_ID_FORCEV_ICLAMP_MIN, val.Iclampmin);
        UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
        for (iter.Begin(); !iter.End(); ++iter) {
            VI1_PR_FORCEV_SETUP::SetForceVWithIClampsInternal( iter, instrument, isSeqRecording, accumulated_time);         
        } // for( iter.Begin(); !iter.End(); ++iter )
    } // Force w/ range and with clamps: End
    if (accumulated_time > 1e-9)
        DelayManager->QueueSystemDelay(accumulated_time);
}

void VI1_PR_FORCEV_SETUP::SetIClampsInternal(UTL_SERIALIZER_DMD_ITER &iter, CSCInstrumentType *instrument, bool & needToWait)
{
    csc::SignalID sigrefID = iter.GetSignalID(VI_VI1_DRIVER::GetHardwareType());
    double iClampMax = iter.GetNewDoubleValue(CRITERIA_ID_FORCEV_ICLAMP_MAX);
    double iClampMin = iter.GetNewDoubleValue(CRITERIA_ID_FORCEV_ICLAMP_MIN);
    double iRange = iter.GetOldDoubleValue(CRITERIA_ID_FORCEV_IRANGE);
    
    if (fabs(iRange) < fabs(iClampMax))
        iClampMax = fabs(iRange);
    
    if (fabs(iRange) < fabs(iClampMin))
        iClampMin = -fabs(iRange);
    
    try {
        double delay(instrument->setIClampNoWait(sigrefID, iRange, iClampMax, iClampMin));
        if (delay > 0.0) {
            // to improve test time, need to queue this delay in the system delay
            DelayManager->QueueSystemDelay(delay);
            needToWait = true;
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
                            propMgr->GetPropertyName(VI_PR_ICLAMP_MAX), FloatS( iClampMax ),
                            propMgr->GetPropertyName(VI_PR_ICLAMP_MIN), FloatS( iClampMin ) )
}

void VI1_PR_FORCEV_SETUP::SetIClamps( const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& val)
{
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }

    UTL_SERIALIZER serializer(pins, ClampVCriteria);
    serializer.SetDouble(CRITERIA_ID_FORCEV_ICLAMP_MAX, val.Iclampmax);
    serializer.SetDouble(CRITERIA_ID_FORCEV_ICLAMP_MIN, val.Iclampmin);
    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
    bool needToWait(false);
    for (iter.Begin(); !iter.End(); ++iter) {
        SetIClampsInternal(iter, instrument, needToWait);
    } // for( iter.Begin(); !iter.End(); ++iter )

    // if clamps change and delay was queued, need to wait here to settle the hardware setup
    if (needToWait)
        DelayManager->Wait(0.0); // flush out queued delay
}


//=================================================================================================================

void VI1_PR_FORCEI_SETUP::initSerializer()
{
    if (mRunOnce)
    {
        // Configure the serialization criteria for ForceI_Setup
        ForceICriteria.AddDouble( CRITERIA_ID_FORCEI_VCLAMP_MAX, UTL_CRITERION_SCALAR, PRforceVclampMax );
        ForceICriteria.AddDouble( CRITERIA_ID_FORCEI_VCLAMP_MIN, UTL_CRITERION_SCALAR, PRforceVclampMin );
        ForceICriteria.AddDouble( CRITERIA_ID_FORCEI_IFORCE, UTL_CRITERION_SCALAR, PRforceI );
        ForceICriteria.AddDouble( CRITERIA_ID_FORCEI_IFORCE_CACHE, UTL_CRITERION_SCALAR, PRforceI );
        ForceICriteria.AddDouble( CRITERIA_ID_FORCEI_IRANGE, UTL_CRITERION_SCALAR, PRforceIrange );
        ForceICriteria.AddDouble( CRITERIA_ID_FORCEI_ICONFIG, UTL_CRITERION_SCALAR, PRConfigI );
        ForceICriteria.AddInt( CRITERIA_ID_FORCEI_FORCE_TYPE, UTL_CRITERION_CONSTANT, PRforceType, VI_FORCE_I );
        // Configure the serialization criteria for SetClamps
        ClampICriteria.AddDouble( CRITERIA_ID_FORCEI_VCLAMP_MAX, UTL_CRITERION_SCALAR, PRforceVclampMax );
        ClampICriteria.AddDouble( CRITERIA_ID_FORCEI_VCLAMP_MIN, UTL_CRITERION_SCALAR, PRforceVclampMin );
        ClampICriteria.AddDouble( CRITERIA_ID_FORCEI_IFORCE, UTL_CRITERION_SCALAR, PRforceI );
        ClampICriteria.AddDouble( CRITERIA_ID_FORCEI_IFORCE_CACHE, UTL_CRITERION_SCALAR, PRforceI );
        ClampICriteria.AddDouble( CRITERIA_ID_FORCEI_IRANGE, UTL_CRITERION_SCALAR, PRforceIrange );
        ClampICriteria.AddDouble( CRITERIA_ID_FORCEI_ICONFIG, UTL_CRITERION_SCALAR, PRConfigI );
        ClampICriteria.AddInt( CRITERIA_ID_FORCEI_FORCE_TYPE, UTL_CRITERION_SCALAR, PRforceType );
        mRunOnce = false;
    }
}


bool VI1_PR_FORCEI_SETUP::IsScalarVClampMaxVClampMinConfigI(const utl_IPinML &pins) const
{
    utl_IPinMLIter pinItr;
    bool firstTime = true;
    double scalarConfigI, scalarVClampMax, scalarVClampMin;
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int instance = (*pinItr).GetInstance();
        if (firstTime) {
            scalarConfigI = PRConfigI->GetCache(instance);
            scalarVClampMax = PRforceVclampMax->GetCache(instance);
            scalarVClampMin = PRforceVclampMin->GetCache(instance);
            firstTime = false;
        } else {
            if (scalarConfigI != PRConfigI->GetCache(instance))
                return false;
            if (scalarVClampMax != PRforceVclampMax->GetCache(instance)) 
                return false;
            if (scalarVClampMin != PRforceVclampMin->GetCache(instance)) 
                return false;
        }
    }
    return (true);
}

bool VI1_PR_FORCEI_SETUP::IsScalarIrangeConfigI(const utl_IPinML &pins) const
{
    bool firstTime = true;
    double scalarConfigI, scalarIRange;
    utl_IPinMLIter pinItr = pins.Begin();    
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int instance = (*pinItr).GetInstance();
        if (firstTime) {
            scalarConfigI = PRConfigI->GetCache(instance);
            scalarIRange = PRforceIrange->GetCache(instance);
            firstTime = false;
        } else {
            if (scalarConfigI != PRConfigI->GetCache(instance)) 
                return false;
            if (scalarIRange != PRforceIrange->GetCache(instance))
                return false;
        }
    }
    return (true);
}

bool VI1_PR_FORCEI_SETUP::ValidateForceI(const utl_IPinMLIter &pinItr, const double iforce, unsigned int gangMultiplier, const double clampMax, const double clampMin) const
{
    double const & progForce(iforce / gangMultiplier);
    if (progForce > VI1_MAX_CURRENT_60V && clampMax > VI1_MAX_VOLTAGE_300mA) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Voltage Clamp value out of range with selected current",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), addUnitForVValue(clampMax),
                        "Max voltage", addUnitForVValue(VI1_MAX_VOLTAGE_300mA),
                        propMgr->GetPropertyName(VI_PR_IFORCE), addUnitForIValue(iforce),
                        "Max Current", addUnitForIValue(VI1_MAX_CURRENT),
                        __FILE__, __LINE__);
        return false;
    } else if (progForce < VI1_MIN_CURRENT_60V && clampMin < VI1_MIN_VOLTAGE_300mA) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Voltage Clamp value out of range with selected current",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), addUnitForVValue(clampMin),
                        "Min voltage", addUnitForVValue(VI1_MIN_VOLTAGE_300mA),
                        propMgr->GetPropertyName(VI_PR_IFORCE), addUnitForIValue(iforce),
                        "Min current", addUnitForIValue(VI1_MIN_CURRENT),
                        __FILE__, __LINE__);
        return false;
    }
    return true;
}

bool VI1_PR_FORCEI_SETUP::ValidateForceI(utl_IPinML const &pins, const UTL_VI_FORCEI_SETUP_STRUCT &val) const
{
    // atomic validation
    if (!PRforceI->Validate(pins, val.Iforce))
        return false;

    // Skip the check for 60V@100mA if called from the MCL executive, because
    // the Write will trim the clamps in that case:
    if (val.IsCalledFromMclExecutive)
        return true;
    bool isSameIforce = (val.Iforce.GetDataConfig() == SV_SCALAR_S);
    utl_IPinMLIter pinItr = pins.Begin();
    if (IsScalarVClampMaxVClampMinConfigI(pins) && isSameIforce) 
    {
        int instance = (*pinItr).GetInstance();
        double scalarConfigI = PRConfigI->GetCache(instance);
        double scalarVClampMax = PRforceVclampMax->GetCache(instance);
        double scalarVClampMin = PRforceVclampMin->GetCache(instance);
        double force = val.Iforce.GetScalarValue();
        unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(scalarConfigI / VI1_MAX_CURRENT)));
        if (!ValidateForceI(pinItr, force, gangMultiplier, scalarVClampMax, scalarVClampMin))
             return false;        
    } else {
        utl_IRFloatM1DIter forceItr(val.Iforce, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            int instance = (*pinItr).GetInstance();
            unsigned int const gangMultiplier(getGangMultiplier(*pinItr));
            double clampMax = PRforceVclampMax->GetCache(instance);
            double clampMin = PRforceVclampMin->GetCache(instance);
            if (!ValidateForceI(pinItr, *forceItr, gangMultiplier, clampMax, clampMin))
                return false;            
        }
    }
    return true;
}

bool VI1_PR_FORCEI_SETUP::ValidateForceIWithRange(const utl_IPinMLIter &pinItr, const double force, const double range, unsigned int gangMultiplier, bool isCalledFromMclExecutive, const double VClampMax, const double VClampMin) const
{
    double iforce(force / gangMultiplier);
    double irange(fabs(getRange(range / gangMultiplier)));
    if ((iforce >= 0 && iforce > irange) || (iforce < 0 && iforce < (-irange))) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Force Current value out of range",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_IFORCE), addUnitForIValue(force),
                        propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), addUnitForIValue(range),
                        "Min constraint", addUnitForIValue(-(irange * gangMultiplier)),
                        "Max constraint", addUnitForIValue(irange * gangMultiplier),
                        __FILE__, __LINE__);
        return false;
    }
    // validate force within user constrained range
    // do not promote user constrained range to actual hwrange
    // to validate against user constraints
    double const nrange(fabs(range));
    
    if (fabs(force) - nrange > getForceILsb(irange)) { // the range is symmetrical
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Force Current value out of constrained range",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_IFORCE), addUnitForIValue(force),
                        propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), addUnitForIValue(nrange),
                        "Min constraint", addUnitForIValue(-nrange),
                        "Max constraint", addUnitForIValue(nrange),
                        __FILE__, __LINE__);
        return false;
    }
    
    // Skip the check for 60V@100mA if called from the MCL executive, because
    // the Write will trim the clamps in that case:
    if (isCalledFromMclExecutive)
        return true;
    
    if ((irange > VI1_MAX_CURRENT_60V) && (iforce >= 0) && (VClampMax > VI1_MAX_VOLTAGE_300mA)) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Voltage Clamp value out of range with selected current range",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), addUnitForVValue(VClampMax),
                        "Max Voltage", addUnitForVValue(VI1_MAX_VOLTAGE_300mA),
                        propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), addUnitForIValue(range),
                        "Max I Range", addUnitForIValue(VI1_MAX_CURRENT),
                        __FILE__, __LINE__);
        return false;
    } else if ((irange > VI1_MAX_CURRENT_60V) && (iforce < 0) && (VClampMin < VI1_MIN_VOLTAGE_300mA)) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Voltage Clamp value out of range with selected current range",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), addUnitForVValue(VClampMin),
                        "Min Voltage", addUnitForVValue(VI1_MIN_VOLTAGE_300mA),
                        propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), addUnitForIValue(range),
                        "Max I Range", addUnitForIValue(VI1_MAX_CURRENT),
                        __FILE__, __LINE__);
        return false;
    }
    return true;
}


bool VI1_PR_FORCEI_SETUP::ValidateForceIWithRange(utl_IPinML const &pins, const UTL_VI_FORCEI_SETUP_STRUCT &val) const
{
    // atomic validation
    if (!PRforceI->Validate(pins, val.Iforce) ||
        !PRforceIrange->Validate(pins, val.Irange))
        return false;
    
    // inter-dependent validation
    // validate Iforce within Irange
    bool isSameIforce = (val.Iforce.GetDataConfig() == SV_SCALAR_S);
    bool isSameIRange = (val.Irange.GetDataConfig() == SV_SCALAR_S);
    utl_IPinMLIter pinItr = pins.Begin();
    if (IsScalarVClampMaxVClampMinConfigI(pins) && isSameIforce && isSameIRange) 
    {
        int instance = (*pinItr).GetInstance();
        double scalarConfigI = PRConfigI->GetCache(instance);
        double scalarVClampMax = PRforceVclampMax->GetCache(instance);
        double scalarVClampMin = PRforceVclampMin->GetCache(instance);
        double force = val.Iforce.GetScalarValue();
        double range(fabs(val.Irange.GetScalarValue()));
        unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(scalarConfigI / VI1_MAX_CURRENT)));
        if (!ValidateForceIWithRange(pinItr, force, range, gangMultiplier, val.IsCalledFromMclExecutive, scalarVClampMax, scalarVClampMin))
            return false;                        
    } else {
        utl_IRFloatM1DIter forceItr(val.Iforce, pinItr);
        utl_IRFloatM1DIter rangeItr(val.Irange, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            int instance = (*pinItr).GetInstance();
            double clampMax = PRforceVclampMax->GetCache(instance);
            double clampMin = PRforceVclampMin->GetCache(instance);            
            unsigned int const gangMultiplier(getGangMultiplier(*pinItr));
            if (!ValidateForceIWithRange(pinItr, *forceItr, *rangeItr, gangMultiplier, val.IsCalledFromMclExecutive, clampMax, clampMin))
                return false;                            
        }
    }
    return true;
}

bool VI1_PR_FORCEI_SETUP::ValidateForceIWithClamps(const utl_IPinMLIter &pinItr, const double iforce, const double irange, const double VClampMax, const double VClampMin, unsigned int gangMultiplier, bool isCalledFromMclExecutive) const
{
    double force(iforce / gangMultiplier);
    // do not promote user constrained range to actual hwrange
    // to validate against user constraints
    double range(fabs(irange / gangMultiplier));
    double clampRangeMax = VI1_MAX_VOLTAGE_300mA;
    if ((force >= 0 && force > range) || (force < 0 && force < (-range))) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Force Current value out of range",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_IFORCE), addUnitForIValue(force),
                        propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), addUnitForIValue(range),
                        "Min constraint", addUnitForIValue(-(irange * gangMultiplier)),
                        "Max constraint", addUnitForIValue(irange * gangMultiplier),
                        __FILE__, __LINE__);
        return false;
    }
    
    // Skip the check for 60V@100mA if called from the MCL executive, because
    // the Write will trim the clamps in that case:
    if (isCalledFromMclExecutive)
        return true;
    
    if ((range > VI1_MAX_CURRENT_60V) && (force >= 0) && (VClampMax > clampRangeMax)) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Voltage Clamp value out of range with selected current range",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), addUnitForVValue(VClampMax),
                        "Min constraint", addUnitForVValue(0.0),
                        "Max constraint", addUnitForVValue(clampRangeMax),
                        propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), addUnitForIValue(irange),
                        __FILE__, __LINE__);
        return false;
    }
    if ((range > VI1_MAX_CURRENT_60V) && (force < 0) && (VClampMin < -clampRangeMax)) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Voltage Clamp value out of range with selected current range",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), addUnitForVValue(VClampMin),
                        "Min constraint", addUnitForVValue(-clampRangeMax),
                        "Max constraint", addUnitForVValue(0.0),
                        propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), addUnitForIValue(irange),
                        __FILE__, __LINE__);
        return false;
    }

    return true;
}


bool VI1_PR_FORCEI_SETUP::ValidateForceIWithClamps(utl_IPinML const &pins, const UTL_VI_FORCEI_SETUP_STRUCT &val) const
{
    // atomic validation
    // validate Vclamps
    if (!PRforceI->Validate(pins, val.Iforce) ||
        !PRforceIrange->Validate(pins, val.Irange) ||
        !PRforceVclampMax->Validate(pins, val.Vclampmax) ||
        !PRforceVclampMin->Validate(pins, val.Vclampmin))
        return false;
            
    // validate Vclamps with Iforce
    // TODO ideally should delegate validation to dmd services layer
    utl_IPinMLIter pinItr = pins.Begin();    
    bool isSameConfigI = true;
    bool firstTime = true;
    double scalarConfigI;
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int instance = (*pinItr).GetInstance();
        if (firstTime) {
            scalarConfigI = PRConfigI->GetCache(instance);
            firstTime = false;
        } else if (scalarConfigI != PRConfigI->GetCache(instance)) {
            isSameConfigI = false;
            break;
        }        
    }
    bool isScalarVClampMax = (val.Vclampmax.GetDataConfig() == SV_SCALAR_S);
    bool isScalarVClampMin = (val.Vclampmin.GetDataConfig() == SV_SCALAR_S);
    bool isScalarIforce(val.Iforce.GetDataConfig() == SV_SCALAR_S);
    bool isScalarIRange(val.Irange.GetDataConfig() == SV_SCALAR_S);
    
    
    if (isSameConfigI && isScalarVClampMax && isScalarVClampMin && isScalarIforce && isScalarIRange)
    {
        double force = val.Iforce.GetScalarValue();
        double range = val.Irange.GetScalarValue();
        double clampmax = val.Vclampmax.GetScalarValue();
        double clampmin = val.Vclampmin.GetScalarValue();
        unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(scalarConfigI / VI1_MAX_CURRENT)));
        pinItr = pins.Begin(); // Other pins has the same values, sot that only check the first one
        if (!ValidateForceIWithClamps(pinItr, force, range, clampmax, clampmin, gangMultiplier, val.IsCalledFromMclExecutive))
            return false;
    } else {
        utl_IRFloatM1DIter forceItr(val.Iforce, pinItr);
        utl_IRFloatM1DIter rangeItr(val.Irange, pinItr);
        utl_IRFloatM1DIter clampmaxItr(val.Vclampmax, pinItr);
        utl_IRFloatM1DIter clampminItr(val.Vclampmin, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            unsigned int const gangMultiplier(getGangMultiplier(*pinItr));
            if (!ValidateForceIWithClamps(pinItr, *forceItr, *rangeItr, *clampmaxItr, *clampminItr, gangMultiplier, val.IsCalledFromMclExecutive))
                return false;
        }            

    }
    return true;
}

bool VI1_PR_FORCEI_SETUP::ValidateVClamps(const utl_IPinMLIter &pinItr, const double irange, unsigned int gangMultiplier, const double VClampMax, const double VClampMin) const
{
    double const &range(irange / gangMultiplier);
    double clampRangeMax = VI1_MAX_VOLTAGE_300mA;
    if (range > VI1_MAX_CURRENT_60V && VClampMax > clampRangeMax) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Voltage Clamp value out of range with selected current",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), addUnitForVValue(VClampMax),
                        "Min constraint", addUnitForVValue(0.0),
                        "Max constraint", addUnitForVValue(clampRangeMax),
                        propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), addUnitForIValue(irange),
                        __FILE__, __LINE__);
        return false;
    }
    if (range > VI1_MAX_CURRENT_60V && VClampMin < -clampRangeMax) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Voltage Clamp value out of range with selected current",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), addUnitForVValue(VClampMin),
                        "Min constraint", addUnitForVValue(-clampRangeMax),
                        "Max constraint", addUnitForVValue(0.0),
                        propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), addUnitForIValue(irange),
                        __FILE__, __LINE__);
        return false;
    }
    return true;
}

bool VI1_PR_FORCEI_SETUP::ValidateVClamps(utl_IPinML const &pins, const UTL_VI_FORCEI_SETUP_STRUCT &val) const
{
    utl_IPinMLIter pinItr = pins.Begin();
    bool isPass(true);
    isPass &= PRforceVclampMax->Validate(pins, val.Vclampmax);
    isPass &= PRforceVclampMin->Validate(pins, val.Vclampmin);
    if (!isPass)
        return isPass;
    
    // Skip the check for 60V@100mA if called from the MCL executive, because
    // the Write will trim the clamps in that case:
    if (val.IsCalledFromMclExecutive)
        return true;
    
    bool isScalarVClampMin = (val.Vclampmin.GetDataConfig() == SV_SCALAR_S);
    bool isScalarVClampMax = (val.Vclampmax.GetDataConfig() == SV_SCALAR_S);        
    if (IsScalarIrangeConfigI(pins) && isScalarVClampMin && isScalarVClampMax) {
        int instance = (*pinItr).GetInstance();
        double scalarConfigI = PRConfigI->GetCache(instance);
        double scalarIRange = PRforceIrange->GetCache(instance);
        unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(scalarConfigI / VI1_MAX_CURRENT)));
        if (!ValidateVClamps(pinItr, scalarIRange, gangMultiplier, val.Vclampmax.GetScalarValue(), val.Vclampmin.GetScalarValue()))
            return false;        
    } else {
        utl_IRFloatM1DIter clampmaxItr(val.Vclampmax, pinItr);
        utl_IRFloatM1DIter clampminItr(val.Vclampmin, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            int instance = (*pinItr).GetInstance();
            unsigned int const gangMultiplier(getGangMultiplier(*pinItr));
            double irange = PRforceIrange->GetCache(instance);
            if (!ValidateVClamps(pinItr, irange, gangMultiplier, *clampmaxItr, *clampminItr))
                return false;
        }
    }
    return true;
}

bool VI1_PR_FORCEI_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
    UTL_VI_FORCEI_SETUP_STRUCT &val = const_cast<UTL_VI_FORCEI_SETUP_STRUCT &>(static_cast<UTL_VI_FORCEI_SETUP_STRUCT const &>(value));
    utl_IPinMLIter pinItr;
    
    switch (val.Task) {
        case UTL_VI_FORCEI_TASK: // used only for validation
            if (!ValidateForceI(pins, val))
                return false;
            break;
        
        case UTL_VI_FORCEI_WITH_RANGE_TASK:
            if (!ValidateForceIWithRange(pins, val))
                return false;            
            break;

        case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
            if (!ValidateForceIWithClamps(pins, val))
                return false;
            break;
        
        case UTL_VI_SET_VCLAMPS_TASK:
            if (!ValidateVClamps(pins, val))
                return false;
            break;
        
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported Task (VI1/VI_FORCEI)",
                            NO_SITES, IntS(val.Task), __FILE__, __LINE__);
            return false;
    }
    return true;
}

void VI1_PR_FORCEI_SETUP::SetForceIWithRangeInternal(UTL_SERIALIZER_DMD_ITER &iter, CSCInstrumentType *instrument, bool isCalledFromMclExecutive, double &accumulated_time)
{
    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID = iter.GetSignalID(VI_VI1_DRIVER::GetHardwareType());
    UTL::VI_FORCE_TYPE forceType = (UTL::VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCEI_FORCE_TYPE);

    double force = iter.GetNewDoubleValue(CRITERIA_ID_FORCEI_IFORCE);
    double force_prev = iter.GetOldDoubleValue(CRITERIA_ID_FORCEI_IFORCE_CACHE);
    double range = iter.GetNewDoubleValue(CRITERIA_ID_FORCEI_IRANGE);
    double vClampMax = iter.GetOldDoubleValue(CRITERIA_ID_FORCEI_VCLAMP_MAX);
    double vClampMin = iter.GetOldDoubleValue(CRITERIA_ID_FORCEI_VCLAMP_MIN);
    double clamp = force < 0 ? -vClampMin : vClampMax;
    double configI = iter.GetOldDoubleValue(CRITERIA_ID_FORCEI_ICONFIG);
    unsigned int const gangMultiplier(getGangMultiplier(iter.GetPinSRec()));

    // Trim the clamp if in 300mA range and called by an MCL:
    bool need_clamp_trim = false;
    if (isCalledFromMclExecutive && clamp > VI1_MAX_VOLTAGE_300mA && fabs(range / gangMultiplier) > VI1_MAX_CURRENT_60V) {
        need_clamp_trim = true;
        clamp = VI1_MAX_VOLTAGE_300mA;
    }
    // if the sign of the force changed
    if ((force < 0 && force_prev >= 0) || (force >= 0 && force_prev < 0))
        need_clamp_trim = true;

    double clamp_prom = promoteForceRange(VI_FORCE_V, clamp);

    try {
        if (forceType == VI_FORCE_V || need_clamp_trim) { // check previous force type
            if (clamp > VI1_MAX_VOLTAGE_300mA)
                instrument->setIForce(sigrefID, range, force);
            if (force < 0)
                instrument->setVForce(sigrefID, -clamp, -clamp);
            else
                instrument->setVForce(sigrefID, clamp, clamp);
            if (clamp <= VI1_MAX_VOLTAGE_300mA)
                instrument->setIForce(sigrefID, range, force);
        } else {
            instrument->setIForce(sigrefID, range, force);
        }

        if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS) {
            utl_IPinML ipins(iter.GetIPinML());
            for (utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); ++pinItr) {
                int inst = (*pinItr).GetInstance();
                double vStep = force < 0 ? fabs(-clamp - PRforceV->GetCache(inst)) : fabs(clamp - PRforceV->GetCache(inst));
                if (PRGateState->GetCache(inst) == VI_GATE_ON)
                    get_fv_settling_time(vStep, clamp, range, PRCompVType->GetCache(inst), PRCompVCLoad->GetCache(inst), accumulated_time);
                if (forceType == VI_FORCE_V || need_clamp_trim) { // if the setVForce was called
                    PRforceVrange->SetCache(inst, force < 0 ? -clamp_prom : clamp_prom);
                    if (PRMeasType->GetCache(inst) != VI_MEASURE_VDIFF)
                        PRMeasVRange->SetCache(inst, clamp_prom);
                }
                // TODO: I am not sure that clamps should be updated in this case
                // if (force < 0)
                //     PRforceVclampMin->SetCache(inst, -clamp);
                // else
                //     PRforceVclampMax->SetCache(inst, clamp);
            }
        } else {
            int inst = iter.GetPinSRec().GetInstance();
            double vStep = force < 0 ? fabs(-clamp - PRforceV->GetCache(inst)) : fabs(clamp - PRforceV->GetCache(inst));
            if (PRGateState->GetCache(inst) == VI_GATE_ON)
                get_fv_settling_time(vStep, clamp, range, PRCompVType->GetCache(inst), PRCompVCLoad->GetCache(inst), accumulated_time);
            if (forceType == VI_FORCE_V || need_clamp_trim) { // if the setVForce was called
                PRforceVrange->SetCache(inst, force < 0 ? -clamp_prom : clamp_prom);
                if (PRMeasType->GetCache(inst) != VI_MEASURE_VDIFF)
                    PRMeasVRange->SetCache(inst, clamp_prom);
            }
            // TODO: I am not sure that clamps should be updated in this case
            // if (force < 0)
            //     PRforceVclampMin->SetCache(inst, -clamp);
            // else
            //     PRforceVclampMax->SetCache(inst, clamp);
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
                    propMgr->GetPropertyName(VI_PR_IFORCE), addUnitForIValue(force),
                    propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), addUnitForIValue(range),
                    "Hardware Range", addUnitForIValue(range))

}

void VI1_PR_FORCEI_SETUP::SetForceIWithVClampsInternal(UTL_SERIALIZER_DMD_ITER &iter, CSCInstrumentType *instrument, bool isCalledFromMclExecutive, double &accumulated_time) 
{
    UTL::VI_FORCE_TYPE forceType = (UTL::VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCEI_FORCE_TYPE);

    double force = iter.GetNewDoubleValue(CRITERIA_ID_FORCEI_IFORCE);
    double range = iter.GetNewDoubleValue(CRITERIA_ID_FORCEI_IRANGE);
    double vClampMax = iter.GetNewDoubleValue(CRITERIA_ID_FORCEI_VCLAMP_MAX);
    double vClampMin = iter.GetNewDoubleValue(CRITERIA_ID_FORCEI_VCLAMP_MIN);
    double clamp = force < 0 ? -vClampMin : vClampMax;
    double configI = iter.GetOldDoubleValue(CRITERIA_ID_FORCEI_ICONFIG);
    unsigned int const gangMultiplier(getGangMultiplier(iter.GetPinSRec()));

    // Trim the clamp if in 300mA range and called by an MCL:
    if (isCalledFromMclExecutive && clamp > VI1_MAX_VOLTAGE_300mA && fabs(range / gangMultiplier) > VI1_MAX_CURRENT_60V)
        clamp = VI1_MAX_VOLTAGE_300mA;

    double clamp_prom = promoteForceRange(VI_FORCE_V, clamp);

    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID = iter.GetSignalID(VI_VI1_DRIVER::GetHardwareType());
    try {
        // to avoid clamp check errors in dmd due to caches in dmd
        // if clamping at 60V range, setI then setV else setV then setI
        if (clamp > VI1_MAX_VOLTAGE_300mA)
            instrument->setIForce(sigrefID, range, force);
        if (force < 0)
            instrument->setVForce(sigrefID, -clamp, -clamp);
        else
            instrument->setVForce(sigrefID, clamp, clamp);
        if (clamp <= VI1_MAX_VOLTAGE_300mA)
            instrument->setIForce(sigrefID, range, force);
        // Need to update the cache AFTER a successful write to the hw
        if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS) {
            utl_IPinML ipins(iter.GetIPinML());
            for (utl_IPinMLIter piter(ipins.Begin()); !piter.End(); ++piter) {
                int inst = (*piter).GetInstance();
                double vStep = 0.0;
                if (forceType == VI_FORCE_V) {
                    vStep = force < 0 ? fabs(-clamp - PRforceV->GetCache(inst)) : fabs(clamp - PRforceV->GetCache(inst));
                } else {
                    double vClampPrev = PRforceI->GetCache(inst) > 0 ? PRforceVclampMax->GetCache(inst) : PRforceVclampMin->GetCache(inst);
                    vStep = force < 0 ? fabs(-clamp - vClampPrev) : fabs(clamp - vClampPrev);
                }
                if (PRGateState->GetCache(inst) == VI_GATE_ON)
                    get_fv_settling_time(vStep, clamp, range, PRCompVType->GetCache(inst), PRCompVCLoad->GetCache(inst), accumulated_time);

                PRforceVrange->SetCache(inst, force < 0 ? -clamp_prom : clamp_prom);
                if (PRMeasType->GetCache(inst) != VI_MEASURE_VDIFF)
                    PRMeasVRange->SetCache(inst, clamp_prom);
            } // for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        } else {
            int inst = iter.GetPinSRec().GetInstance();
            double vStep = 0.0;
            if (forceType == VI_FORCE_V) {
                vStep = force < 0 ? fabs(-clamp - PRforceV->GetCache(inst)) : fabs(clamp - PRforceV->GetCache(inst));
            } else {
                double vClampPrev = PRforceI->GetCache(inst) > 0 ? PRforceVclampMax->GetCache(inst) : PRforceVclampMin->GetCache(inst);
                vStep = force < 0 ? fabs(-clamp - vClampPrev) : fabs(clamp - vClampPrev);
            }
            if (PRGateState->GetCache(inst) == VI_GATE_ON)
                get_fv_settling_time(vStep, clamp, range, PRCompVType->GetCache(inst), PRCompVCLoad->GetCache(inst), accumulated_time);

            PRforceVrange->SetCache(inst, force < 0 ? -clamp_prom : clamp_prom);
            if (PRMeasType->GetCache(inst) != VI_MEASURE_VDIFF)
                PRMeasVRange->SetCache(inst, clamp_prom);
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
                    propMgr->GetPropertyName(VI_PR_IFORCE), addUnitForIValue(force),
                    propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), addUnitForIValue(range),
                    propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), addUnitForVValue(vClampMax),
                    propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), addUnitForVValue(vClampMin))

}

void VI1_PR_FORCEI_SETUP::SetVClampsInternal(UTL_SERIALIZER_DMD_ITER &iter, CSCInstrumentType *instrument, bool isCalledFromMclExecutive, double &accumulated_time)
{
    UTL::VI_FORCE_TYPE forceType = (UTL::VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCEI_FORCE_TYPE);

    if (forceType == VI_FORCE_I) {
        double force = iter.GetOldDoubleValue(CRITERIA_ID_FORCEI_IFORCE);
        double vClampMax = iter.GetNewDoubleValue(CRITERIA_ID_FORCEI_VCLAMP_MAX);
        double vClampMin = iter.GetNewDoubleValue(CRITERIA_ID_FORCEI_VCLAMP_MIN);
        double clamp = force < 0 ? -vClampMin : vClampMax;
        double range = iter.GetOldDoubleValue(CRITERIA_ID_FORCEI_IRANGE);
        double configI = iter.GetOldDoubleValue(CRITERIA_ID_FORCEI_ICONFIG);
        unsigned int const gangMultiplier(getGangMultiplier(iter.GetPinSRec()));

        // Trim the clamp if in 300mA range and called by an MCL:
        if (isCalledFromMclExecutive && clamp > VI1_MAX_VOLTAGE_300mA && fabs(range / gangMultiplier) > VI1_MAX_CURRENT_60V)
            clamp = VI1_MAX_VOLTAGE_300mA;

        double clamp_prom = promoteForceRange(VI_FORCE_V, clamp);

        // get signal per pingroup (for this instrument only) for broadcasting
        csc::SignalID sigrefID = iter.GetSignalID(VI_VI1_DRIVER::GetHardwareType());
        try {
            // to avoid clamp check errors in dmd due to caches in dmd
            // if clamping at 60V range, setI then setV else setV then setI
            if (force < 0.0)
                instrument->setVForce(sigrefID, -clamp, -clamp);
            else
                instrument->setVForce(sigrefID, clamp, clamp);
            // Need to update the cache AFTER a successful write to the hw
            if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS) {
                utl_IPinML ipins(iter.GetIPinML());
                for (utl_IPinMLIter piter(ipins.Begin()); !piter.End(); ++piter) {
                    int inst = (*piter).GetInstance();
                    double vStep = force < 0 ? fabs(-clamp - PRforceVclampMin->GetCache(inst)) : fabs(clamp - PRforceVclampMax->GetCache(inst));

                    if (PRGateState->GetCache(inst) == VI_GATE_ON)
                        get_fv_settling_time(vStep, clamp, force, PRCompVType->GetCache(inst), PRCompVCLoad->GetCache(inst), accumulated_time);

                    if (PRforceType->GetCache(inst) == VI_FORCE_I) {
                        PRforceVrange->SetCache(inst, force < 0 ? -clamp_prom : clamp_prom);
                        if (PRMeasType->GetCache(inst) != VI_MEASURE_VDIFF)
                            PRMeasVRange->SetCache(inst, clamp_prom);
                    }
                } // for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
            } else {
                int inst = iter.GetPinSRec().GetInstance();
                double vStep = force < 0 ? fabs(-clamp - PRforceVclampMin->GetCache(inst)) : fabs(clamp - PRforceVclampMax->GetCache(inst));

                if (PRGateState->GetCache(inst) == VI_GATE_ON)
                    get_fv_settling_time(vStep, clamp, force, PRCompVType->GetCache(inst), PRCompVCLoad->GetCache(inst), accumulated_time);

                if (PRforceType->GetCache(inst) == VI_FORCE_I) {
                    PRforceVrange->SetCache(inst, force < 0 ? -clamp_prom : clamp_prom);
                    if (PRMeasType->GetCache(inst) != VI_MEASURE_VDIFF)
                        PRMeasVRange->SetCache(inst, clamp_prom);
                }
            }
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
                        propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), addUnitForVValue(vClampMax),
                        propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), addUnitForVValue(vClampMin))
    }
}
void VI1_PR_FORCEI_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    utl_IPinMLIter pinItr;
    UTL_VI_FORCEI_SETUP_STRUCT const &val = static_cast<UTL_VI_FORCEI_SETUP_STRUCT const &> (value);
    switch (val.Task) {
        case UTL_VI_FORCEI_TASK:
        case UTL_VI_FORCEI_WITH_RANGE_TASK: {
            double accumulated_time = 0.0;
            FloatM1D IRanges(val.Irange);
            utl_IRWFloatM1DIter rangeItr(IRanges, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                int instance = (*pinItr).GetInstance();
                unsigned int const gangMultiplier(getGangMultiplier(*pinItr));
                (*rangeItr) = getRange((*rangeItr) / gangMultiplier) * gangMultiplier;
                PRMeasIRange->SetCache(instance, fabs(*rangeItr));
            }
            // Force w/ range: Start
            { // This block ensures that the serializer is destructed and everything gets cleaned up
                UTL_SERIALIZER serializer(pins, ForceICriteria);
                serializer.SetDouble(CRITERIA_ID_FORCEI_IFORCE, val.Iforce);
                serializer.SetDouble(CRITERIA_ID_FORCEI_IRANGE, IRanges);
                UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
                for (iter.Begin(); !iter.End(); ++iter) {
                    SetForceIWithRangeInternal(iter, instrument, val.IsCalledFromMclExecutive, accumulated_time);
                } // for( iter.Begin(); !iter.End(); ++iter )
                updateCompensation(pins, IRanges);
            } // Force w/ range: End
            if (accumulated_time > 1e-9)
                DelayManager->QueueSystemDelay(accumulated_time);
            break;
        }

        case UTL_VI_FORCEI_WITH_CLAMPS_TASK: {
            double accumulated_time = 0.0;
            FloatM1D IRanges(val.Irange);
            utl_IRWFloatM1DIter rangeItr(IRanges, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                int instance = (*pinItr).GetInstance();
                unsigned int const gangMultiplier(getGangMultiplier(*pinItr));
                (*rangeItr) = getRange((*rangeItr) / gangMultiplier) * gangMultiplier;
                PRMeasIRange->SetCache(instance, fabs(*rangeItr));
            }
            // Force with clamps: Start
            { // This block ensures that the serializer is destructed and everything gets cleaned up
                UTL_SERIALIZER serializer(pins, ForceICriteria);
                serializer.SetDouble(CRITERIA_ID_FORCEI_IFORCE, val.Iforce);
                serializer.SetDouble(CRITERIA_ID_FORCEI_IRANGE, IRanges);
                serializer.SetDouble(CRITERIA_ID_FORCEI_VCLAMP_MAX, val.Vclampmax);
                serializer.SetDouble(CRITERIA_ID_FORCEI_VCLAMP_MIN, val.Vclampmin);
                UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
                for (iter.Begin(); !iter.End(); ++iter) {
                    SetForceIWithVClampsInternal(iter, instrument, val.IsCalledFromMclExecutive, accumulated_time);
                } // for( iter.Begin(); !iter.End(); ++iter )
                // TODO: Why we don't update compensation here?
                //        updateCompensation( pins, IRanges );
            } // Force with clamps: End

            if (accumulated_time > 1e-9)
                DelayManager->QueueSystemDelay(accumulated_time);
            break;
        }

        case UTL_VI_SET_VCLAMPS_TASK: {
            double accumulated_time = 0.0;
            // Set clamps: Start
            { // This block ensures that the serializer is destructed and everything gets cleaned up
                UTL_SERIALIZER serializer(pins, ClampICriteria);
                serializer.SetDouble(CRITERIA_ID_FORCEI_VCLAMP_MAX, val.Vclampmax);
                serializer.SetDouble(CRITERIA_ID_FORCEI_VCLAMP_MIN, val.Vclampmin);
                UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
                for (iter.Begin(); !iter.End(); ++iter) {
                    SetVClampsInternal(iter, instrument, val.IsCalledFromMclExecutive, accumulated_time);
                } // for( iter.Begin(); !iter.End(); ++iter )
                // TODO: Why we don't update compensation here?
                //        updateCompensation( pins, IRanges );
            } // Set clamps: End

            if (accumulated_time > 1e-9)
                DelayManager->QueueSystemDelay(accumulated_time);
            break;

        }
        default: // should never reach here thanks to Validate
            break;
    }
}

// should call dmd services layer for this
double VI1_PR_FORCEI_SETUP::getRange(double range) const
{
    if      (range <  -100e-3)
        return VI1_MIN_CURRENT;
    else if (range <  -30e-3)
        return -100e-3;
    else if (range <  -3e-3)
        return -30e-3;
    else if (range <  -300e-6)
        return -3e-3;
    else if (range <  -3e-6)
        return -300e-6;
    else if (range <  -300e-9)
        return -3e-6;
    else if (range <   0.0)
        return -300e-9;
    else if (range <=  300e-9)
        return  300e-9;
    else if (range <=  3e-6)
        return  3e-6;
    else if (range <=  300e-6)
        return  300e-6;
    else if (range <=  3e-3)
        return  3e-3;
    else if (range <=  30e-3)
        return  30e-3;
    else if (range <=  100e-3)
        return  100e-3;
    // else atomic validation of Irange guaranties range <= VI1_MAX_CURRENT
    return VI1_MAX_CURRENT;
}

void VI1_PR_FORCEI_SETUP::updateCompensation(utl_IPinML const &pins, FloatM1D const &iRangeM1D ) const
{
    utl_IPinMLIter pinItr;
    FloatM1D vRangeM1D;
    PRforceVrange->GetScalar( pins, vRangeM1D );
    utl_IRFloatM1DIter vRangeIter(vRangeM1D, pinItr);
    
    FloatM1D cLoadM1D;
    PRCompVCLoad->GetScalar( pins, cLoadM1D );
    utl_IRFloatM1DIter cLoadIter( cLoadM1D, pinItr);
    utl_IRFloatM1DIter iRangeIter(iRangeM1D, pinItr);
    
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    VI1CompensationMap *pCompMap = VI1CompensationMap::getInstance();
    
    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
            int inst = (*pinItr).GetInstance();
            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        
            double vRange ((double)(*vRangeIter));
            double cLoad  ((double)(*cLoadIter));
            double iRange ((double)(*iRangeIter));
        
            VI1_VRANGE_ENUM vrange_enum = getVI1_VRANGE_ENUM( vRange );
            VI1_IRANGE_ENUM irange_enum = getVI1_IRANGE_ENUM( iRange  );
            CSC::DMD::CSCCompensationSetting compSetting = pCompMap->getCompSetting( vrange_enum, irange_enum, cLoad, PRCompVType->GetCache(inst));
        
            instrument->setCompensation(sigrefID, compSetting);
        }
    }
}

void 
VI1_PR_BANDWIDTHV_SETUP::initSerializer()
{
    if (mRunOnce)
    {
        BandwidthCriteria = UTL_SERIALIZE_CRITERIA( false );
        // Configure the serialization criteria for BandwidthV Setup
        BandwidthCriteria.AddInt   ( CRITERIA_ID_COMP_TYPE, UTL_CRITERION_SCALAR, PRCompVType );
        BandwidthCriteria.AddDouble( CRITERIA_ID_LOAD,   UTL_CRITERION_SCALAR, PRCompVCLoad );
        BandwidthCriteria.AddDouble( CRITERIA_ID_VRANGE,  UTL_CRITERION_SCALAR, PRforceVrange );
        BandwidthCriteria.AddDouble( CRITERIA_ID_IRANGE,  UTL_CRITERION_SCALAR, PRforceIrange );
        mRunOnce = false;
    }
}

void VI1_PR_DEFAULT_BANDWIDTH::Write(const utl_IPinML& pins, const int& value)
{
    utl_IPinMLIter pinItr;
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_VI1_DRIVER::GetHardwareType()));
#if 1
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
#else
    CSCInstrumentType *instrument(UTL_DMDGetInstrumentType(sigrefID));
#endif
    if (!instrument) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
      return;
    }
    try {
        instrument->setVoltageSlewRate( sigrefID, CSC::DMD::SLEW_NORMAL);
        instrument->setCompensation(sigrefID, CSC::DMD::COMP_VERY_FAST);
        // Need to update the cache AFTER a successful write to the hw
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            int inst = (*pinItr).GetInstance();
            PRCompVType ->SetCache( inst, VI_COMP_MIN_SETTLING_TIME );
            PRCompVCLoad->SetCache( inst, VI1_MIN_CLOAD );
            PRCompBandWidth_freq->SetCache(inst, VI1_DEF_BANDW_FREQ);
#ifdef  DEBUG_BANDWIDTH
            printf( "\t #### Default Bandwidth :: inst %3d : compType %4d  cLoad %15.12f  slewRate %3d\n", 
                  inst, PRCompVType->GetCache(inst), PRCompVCLoad->GetCache(inst), CSC::DMD::SLEW_NORMAL );
#endif
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, propMgr->GetPropertyName(VI_PR_DEFAULT_BANDWIDTH), IntS(value))
}

bool VI1_PR_BANDWIDTHV_SETUP::Validate (const utl_IPinML & pins, const UTL_GENERIC_STRUCT & value) const
{
    const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;
    bool isValid = false;
    if (st.Task == UTL_VI_BANDWIDTHV_TASK) {
        isValid = PRCompVType->Validate(pins, st.CompensationType);
#if 0
        if ( (st.Load > 0.0) && (!PRCompVCLoad ->Validate(pins, st.Load)) )
            isValid =  false;
#endif
    }

    return isValid;
}

void VI1_PR_BANDWIDTHV_SETUP::Write (const utl_IPinML & pins, const UTL_GENERIC_STRUCT & value)
{
    const UTL_VI_BANDWIDTH_SETUP_STRUCT& val = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;

    switch (val.Task)
    {
        case  UTL_VI_BANDWIDTHV_TASK: {
            // BandwidthV Setup: Start
            CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
            if (!instrument) {
                std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
                return;
            }
            int hwType = VI_VI1_DRIVER::GetHardwareType();
            {   // This block ensures that the serializer is destructed and everything gets cleaned up
                UTL_SERIALIZER serializer (pins, BandwidthCriteria);
                serializer.SetInt( CRITERIA_ID_COMP_TYPE, val.CompensationType );
                serializer.SetDouble( CRITERIA_ID_LOAD, val.Load );
                UTL_SERIALIZER_DMD_ITER iter( serializer, instrument );
                VI1CompensationMap *pCompMap = VI1CompensationMap::getInstance();
                // iter.CacheUpdate(false);
                for ( iter.Begin(); !iter.End(); ++iter ) {
                    const VI_COMPENSATION_TYPE compType = (UTL::VI_COMPENSATION_TYPE) iter.GetNewIntValue( CRITERIA_ID_COMP_TYPE );
                    const double cLoad = iter.GetNewDoubleValue( CRITERIA_ID_LOAD );
                    const double vrange = iter.GetOldDoubleValue( CRITERIA_ID_VRANGE );
                    const double irange = iter.GetOldDoubleValue( CRITERIA_ID_IRANGE );
                    // const int  inst  = iter.GetPinSRec().GetInstance();
                    
                    VI1_VRANGE_ENUM vrange_enum = getVI1_VRANGE_ENUM( vrange );
                    VI1_IRANGE_ENUM irange_enum = getVI1_IRANGE_ENUM( irange );
                    
                    CSC::DMD::CSCCompensationSetting compSetting = pCompMap->getCompSetting( vrange_enum, irange_enum, cLoad, compType );
                    // Note UOD vs Diamond 2.1 Compensation and Slew rate is reverse
                    CSC::DMD::CSCSlewRateSetting slewRate = getVI1SlewRate( compType );
                    csc::SignalID sigrefID = iter.GetSignalID(hwType);
                    try {
                        // csc::SignalID sigrefID = iter.GetSignalID( hwType );
                        instrument->setCompensation   (sigrefID, compSetting);
                        instrument->setVoltageSlewRate(sigrefID, slewRate );
                        // Need to update the cache AFTER a successful write to the hw
                        // PRCompVType ->SetCache(inst, compType );
                        // PRCompVCLoad->SetCache(inst, cLoad);
                    }
                    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID)
                    utl_IPinML ipins(iter.GetIPinML());
                    utl_IPinMLIter piter(ipins.Begin());
                    if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS) {
                        for ( ; !piter.End(); ++piter) {
                            const int inst = (*piter).GetInstance();
                            PRCompVType ->SetCache(inst, compType);
                            PRCompVCLoad->SetCache(inst, cLoad);
                        }
                    } else {
                        int inst = (*piter).GetInstance();
                        PRCompVType ->SetCache(inst, compType);
                        PRCompVCLoad->SetCache(inst, cLoad);
                    }
                } // for( iter.Begin(); !iter.End(); ++iter )
            } // BandwidthV Setup: End
        } // case  UTL_VI_BANDWIDTHV_TASK:
    } // switch (val.Task)
}


void VI1_PR_BANDWIDTH_FREQUENCY::initSerializer()
{
    if (mRunOnce)
    {
        // Configure the serialization criteria for BandwidthV Setup
        BWFreqCriteria.AddDouble( CRITERIA_ID_BW_FREQ, UTL_CRITERION_SCALAR, this );
        BWFreqCriteria.AddDouble( CRITERIA_ID_VRANGE, UTL_CRITERION_SCALAR, PRforceVrange );
        mRunOnce = false;
    }
} 

void VI1_PR_BANDWIDTH_FREQUENCY::Write (utl_IPinML const &pins, FloatM1D const &value)
{
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    int hwType = VI_VI1_DRIVER::GetHardwareType();
    VI1CompensationMap *pCompMap = VI1CompensationMap::getInstance();
    
    UTL_SERIALIZER serializer(pins, BWFreqCriteria);
    serializer.SetDouble(CRITERIA_ID_BW_FREQ, value);
    // Bandwidth Frequency Setup: Start
    { // This block ensures that the serializer is destructed and everything gets cleaned up
        UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
        iter.CacheUpdate(false);
        for (iter.Begin(); !iter.End(); ++iter) {
            const double frequency = iter.GetNewDoubleValue(CRITERIA_ID_BW_FREQ);
            const double vrange = iter.GetOldDoubleValue(CRITERIA_ID_VRANGE);
            VI1_VRANGE_ENUM vrange_enum = getVI1_VRANGE_ENUM(vrange);
            CSC::DMD::CSCCompensationSetting compSetting = pCompMap->getCompSetting(vrange_enum, frequency);
            csc::SignalID sigrefID = iter.GetSignalID(hwType);
            try {
                // csc::SignalID sigrefID = iter.GetSignalID(hwType);
                instrument->setCompensation(sigrefID, compSetting);
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID)
            utl_IPinML ipins(iter.GetIPinML());
            utl_IPinMLIter piter(ipins.Begin());
            if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS) {
                for ( ; !piter.End(); ++piter) {
                    const int inst = (*piter).GetInstance();
                    SetCache(inst, frequency);
#ifdef  DEBUG_BANDWIDTH
                    printf( "\t #### (1) VI1_PR_BANDWIDTH_FREQUENCY::Write : inst %3d : frequency %.3f\n", 
                    inst, GetCache( inst ) );
#endif
                }
            } else {
                const int inst = iter.GetPinSRec().GetInstance();
                SetCache(inst, frequency);
#ifdef  DEBUG_BANDWIDTH
                printf( "\t #### (2) VI1_PR_BANDWIDTH_FREQUENCY::Write : inst %3d : frequency %.3f\n", 
                inst, GetCache( inst ) );
#endif
            }
        } // for( iter.Begin(); !iter.End(); ++iter )
    } // Bandwidth Frequency Setup: End
}


void
VI1_PR_MEASURE_INITIALIZE::initSerializer()
{
    if (mRunOnce)
    {
        // Configure the serialization criteria for ForceV
        MeasInitCriteria.AddDouble( CRITERIA_ID_MEAS_VRANGE, UTL_CRITERION_CONSTANT, PRMeasVRange, VI1_DEFAULT_VRANGE );
        MeasInitCriteria.AddDouble( CRITERIA_ID_MEAS_VDIFF_RANGE, UTL_CRITERION_CONSTANT, PRMeasVdiffRange, VI1_MAX_DIFF_VFORCE );
        MeasInitCriteria.AddDouble( CRITERIA_ID_MEAS_IRANGE, UTL_CRITERION_CONSTANT, PRMeasIRange, VI1_MAX_IRANGE );
        MeasInitCriteria.AddDouble( CRITERIA_ID_FORCE_VRANGE, UTL_CRITERION_CONSTANT, PRforceVrange, VI1_DEFAULT_VRANGE );
        MeasInitCriteria.AddDouble( CRITERIA_ID_FORCE_IRANGE, UTL_CRITERION_CONSTANT, PRforceIrange, VI1_DEFAULT_IRANGE );
        MeasInitCriteria.AddInt( CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_SCALAR, PRforceType );
        MeasInitCriteria.AddInt( CRITERIA_ID_MEAS_TYPE, UTL_CRITERION_SCALAR, PRMeasType );
        MeasInitCriteria.AddDouble( CRITERIA_ID_VFORCE, UTL_CRITERION_SCALAR, PRforceV );
        MeasInitCriteria.AddDouble( CRITERIA_ID_IFORCE, UTL_CRITERION_SCALAR, PRforceI );
        mRunOnce = false;
    }
}

void VI1_PR_MEASURE_INITIALIZE::Write(utl_IPinML const & pins, int const & value)
{
    int val(value);
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    // Measure Initialize: Start
  	{	// This block ensures that the serializer is destructed and everything gets cleaned up
        UTL_SERIALIZER serializer (pins, MeasInitCriteria);
        //      serializer.SetDouble( CRITERIA_ID_MEAS_VRANGE, FloatM1D( pins.GetNumPins(), VI1_DEFAULT_VRANGE ) );
        //      serializer.SetDouble( CRITERIA_ID_MEAS_IRANGE, FloatM1D( pins.GetNumPins(), VI1_DEFAULT_IRANGE ) );
        //      serializer.SetDouble( CRITERIA_ID_FORCE_VRANGE, FloatM1D( pins.GetNumPins(), VI1_DEFAULT_VRANGE ) );
        //      serializer.SetDouble( CRITERIA_ID_FORCE_IRANGE, FloatM1D( pins.GetNumPins(), VI1_DEFAULT_IRANGE ) );
        UTL_SERIALIZER_DMD_ITER iter( serializer, instrument );
        for ( iter.Begin(); !iter.End(); ++iter ) {
            csc::SignalID sigrefID = iter.GetSignalID( VI_VI1_DRIVER::GetHardwareType() );
            UTL::VI_FORCE_TYPE  forceType = (UTL::VI_FORCE_TYPE) iter.GetOldIntValue( CRITERIA_ID_FORCE_TYPE );
            UTL::VI_MEASURE_TYPE  measType = (UTL::VI_MEASURE_TYPE) iter.GetOldIntValue( CRITERIA_ID_MEAS_TYPE );
            double const &vForce(iter.GetOldDoubleValue( CRITERIA_ID_VFORCE ));
            double const &vForceRange(iter.GetOldDoubleValue( CRITERIA_ID_FORCE_VRANGE ));
            double const &iForce(iter.GetOldDoubleValue( CRITERIA_ID_IFORCE ));
            double const &iForceRange(iter.GetOldDoubleValue( CRITERIA_ID_FORCE_IRANGE ));
            double const &force((forceType == VI_FORCE_V) ? vForce : iForce);
            double const &forceRange((forceType == VI_FORCE_V) ? vForceRange : iForceRange);
            double const &measRange((measType == VI_MEASURE_I) ?
                         iter.GetOldDoubleValue( CRITERIA_ID_MEAS_IRANGE ) :
                         iter.GetOldDoubleValue( CRITERIA_ID_MEAS_VRANGE ));        
            double actualForceRange = promoteForceRange( forceType, forceRange );
            double actualMeasRange  = promoteMeasRange ( measType,  measRange  );
            
            try {
                setMeasInit(instrument,
                            sigrefID,
                            forceType,
                            measType,
                            force,
                            actualForceRange,
                            actualMeasRange);
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
                propMgr->GetPropertyName(VI_PR_MEASURE_INITIALIZE), IntS(val))
        }   // for( iter.Begin(); !iter.End(); ++iter )
    }   // Measure Initialize: End

    for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance());
        PRMeasSamples->SetCache (inst, VI1_MIN_MEASURE_SAMPLES);
        PRMeasureSamplesAverageCount->SetCache (inst, VI1_MIN_MEASURE_SAMPLES);
        PRMeasFilterType->SetCache( inst, VI_FILTER_BYPASS);
        PRMeasFilterFreq->SetCache( inst, VI1_MAX_MEASURE_BANDWIDTH);
        PRMeasDelay->SetCache (inst, VI1_MIN_MEASURE_DELAY);
        PRInvalidMeasValue->SetCache (inst, VI1_INVALID_MEAS_VALUE);
    }   // for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
}

void VI1_PR_MEASURE_INITIALIZE::setMeasInit( CSCInstrumentType *instrument,
                                             csc::SignalID const & sigrefID,
                                             VI_FORCE_TYPE   forceType,
                                             VI_MEASURE_TYPE measType,
                                             double const & force,
                                             double const & actualForceRange,
                                             double const & actualMeasRange )
{
    //  instrument->setContinuousMeasMode(sigrefID, true);
    instrument->setMeasSampleCount(sigrefID, VI1_MIN_MEASURE_SAMPLES, CSC::DMD::SAMPLE_AVERAGE);
    instrument->setMeasFilter( sigrefID, VIS16_NO_FILTER );
    instrument->setDelay( sigrefID, 0 );
    instrument->setSampleFrequency( sigrefID, VI1_MAX_MEASURE_BANDWIDTH );
    
    bool isRangeChanged(false);
    if (measType == VI_MEASURE_I) {
        if (forceType == VI_FORCE_V) {
            if (actualForceRange <= VI1_MAX_VOLTAGE_300mA)
                instrument->setIForce(sigrefID, VIS16_IRANGE_300MA, VI1_MAX_CURRENT);
            else
                instrument->setIForce(sigrefID, VIS16_IRANGE_100MA, VI1_MAX_CURRENT_60V);
        }
    } else {
        if (actualMeasRange != VI1_DEFAULT_VRANGE) {
            instrument->setVForce( sigrefID, VI1_DEFAULT_VRANGE, force );
        }
    }
}

void VI1_PR_MEASURE_CLEAR::Write (const utl_IPinML& pins, const int& value)
{
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    utl_IPinMLIter pinItr;
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        // instrument->setContinuousMeasMode(sigrefID, true);
        instrument->resetDigitizer(sigrefID);
    }
}

void VI1_PR_READ_MEASURE_AVERAGE::Read(const utl_IPinML& pins, FloatM1D& results)
{
    CSCVIS16Type *vis16TypePtr = dynamic_cast<CSCVIS16Type *>(VI_VI1_DRIVER::GetInstrumentPtr());
    if (!vis16TypePtr) {
    std::cout << __FILE__ << ": " << __LINE__ << ": VI1_PR_READ_MEASURE_AVERAGE::Read called for an undefined instrument type" << std::endl;
    return;
    }
    
    utl_IPinMLIter        pinItr;
    utl_IRWFloatM1DIter   resultItr(results,      pinItr);
    UTL_DMDSites dmd_sites(vis16TypePtr); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    const double userTimeoutS(PRTimeout->GetCache());
    double timeoutS(userTimeoutS);
    LTXC::Cosmos::CpuTickTime startTime;
    for (SITE site = dmd_sites.begin(); !dmd_sites.atEnd(); site = dmd_sites.next()) {
        int const dmdSite = UTL_DMDSites::getDMDSite(site);  // diamond site is 0 base
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
            int const inst((*pinItr).GetInstance());
            CONNECT_STATE const trigStepStatus(PRMeasureTrigStatusStep->GetCache(inst));
            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            try {
            
                bool measureCompleted = false;
                double measAveValue = 0.0;
                
                if (trigStepStatus == CONNECT_ON) {
                    std::vector<double> samples;
                    unsigned int expectedCount = PRMeasSamples->GetCache(inst);
                    vis16TypePtr->getMeasData(sigrefID, dmdSite, 0, expectedCount, timeoutS, samples, measureCompleted);
                    int numSamples = samples.size();
                    if (measureCompleted && numSamples == expectedCount) {
                        for (int i = 0; i < numSamples; ++i) {
                            measAveValue += samples[i];
                        }
                        measAveValue /= numSamples;
                    }
                    else
                        measureCompleted = false;
                }
                else {
                    vis16TypePtr->getMeasuredValue(sigrefID, dmdSite, timeoutS, measAveValue, measureCompleted);
                }
                //if measureCompleted is false, it means timeout or numSamples != expectedCount
                if (measureCompleted) *resultItr = measAveValue;
                else *resultItr = PRInvalidMeasValue->GetCache(inst);
            }
            // TBD: need to re-work on the errors
            UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
                    propMgr->GetPropertyName(VI_PR_MEASURE_SAMPLES),
                    UnsignedS(PRMeasSamples->GetCache(inst)),
                    propMgr->GetPropertyName(VI_PR_MEASURE_MODE),
                    VIMeasureModeS(PRMeasMode->GetCache(inst))
                    );
            if (timeoutS > 0) {
                timeoutS = std::max(userTimeoutS - LTXC::Cosmos::CpuTickTime().time(startTime), 0.0);  // avoid a negative number
            }
        }//pinItr
    }//site
}

void VI1_PR_READ_MEASURE_SAMPLES::Read(const utl_IPinML& pins, FloatM2D& results)
{
    CSCVIS16Type *vis16TypePtr = dynamic_cast<CSCVIS16Type *>(VI_VI1_DRIVER::GetInstrumentPtr());
    if (!vis16TypePtr) {
        std::cout << __FILE__ << ": " << __LINE__ << ": VI1_PR_READ_MEASURE_SAMPLES::Read called for an undefined instrument type" << std::endl;
        return;
    }
    utl_IPinMLIter pinItr;
    int maxSamples = results.GetSize(1);
    // get signal per pingroup (for this instrument only)
    UTL_DMDSites sites(vis16TypePtr); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    double timeoutS(PRTimeout->GetCache());
    LTXC::Cosmos::CpuTickTime startTime;
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        int const dmdSite = UTL_DMDSites::getDMDSite(site);
        
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
            const int pinIndex((*pinItr).GetPinIndex());
            //const FloatS1D & pinSimValues(siteSimValues[pinIndex]);
            int const inst((*pinItr).GetInstance());
            const VI_MEASURE_MODE measMode(PRMeasMode->GetCache(inst));
            const double invalid(PRInvalidMeasValue->GetCache(inst));
            CONNECT_STATE const   trigStepStatus(PRMeasureTrigStatusStep->GetCache(inst));
            
            const int offset = 0;
            
            if (!VI1MemCfg->isValidSampMem(inst))
            {
                UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                "Samples number is bigger than the available Sample memory size.",
                NO_SITES,
                UTL_VOID,
                __FILE__,
                __LINE__);
                return;
            }
            if (trigStepStatus == CONNECT_ON)
            {
                if (!VI1MemCfg->isValidMeasMem(inst))
                {
                    UTL_ReportError(
                                    UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    "Samples number is bigger than the available Measure memory size.",
                                    NO_SITES,
                                    UTL_VOID,
                                    __FILE__,
                                    __LINE__);
                    return;
                }
            }
            
            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            
            try {
                std::vector<double> values;
                bool measureCompleted(false);
                if (trigStepStatus == CONNECT_OFF)
                    vis16TypePtr->getSampledValues(sigrefID, dmdSite, 0xffffffff, 0xffffffff, timeoutS, values, measureCompleted);
                else
                    vis16TypePtr->getMeasData(sigrefID, dmdSite, 0, 0xffffff, timeoutS, values, measureCompleted);
                
                double elapsedTime = LTXC::Cosmos::CpuTickTime().time(startTime);
                timeoutS = std::max(timeoutS-elapsedTime, 0.0); // avoid a negative number
                
#ifdef HW_DEBUG
                cout << "HW_DBG:: sigID= " << sigrefID << endl;
                int ii = 0;
                vector<double>::iterator iter;
                for ( iter = values.begin(); iter != values.end(); ++iter ) {
                    cout << "capture[ " << ii << " ]=\t" << *iter << endl;
                    ++ii;
                }
#endif
                if (measureCompleted) {
                    int dataSize(values.size());
                    if (dataSize > maxSamples)
                        dataSize = maxSamples;
                    int i = 0;
                    if (measMode == VI_MEASURE_AVERAGE) {
                        if (dataSize > 0) {
                            double const & value(values[0]);
                            for (; i < maxSamples; ++i)
                                results[site][pinIndex][i] = value;
                        }
                    } else {
                        for (; i < dataSize; ++i)
                            results[site][pinIndex][i] = values[i];
                    }
                    for (; i < maxSamples; ++i)
                        results[site][pinIndex][i] = invalid;
                }
                else {
                    for (int i=0; i < maxSamples; ++i)
                        results[site][pinIndex][i] = invalid;
                }
            }
            // TBD: need to re-work on the errors
            UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
                                        propMgr->GetPropertyName(VI_PR_MEASURE_SAMPLES), UnsignedS(PRMeasSamples->GetCache(inst)),
                                        propMgr->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
        }//pinItr
    }//site
}

void VI1_PR_READ_MEASURE_COUNT::Read(const utl_IPinML& pins, UnsignedM1D& results)
{
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (instrument == NULL) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "VI1_PR_READ_MEASURE_COUNT::Read called for an undefined instrument type" << std::endl;
        return;
    }
    utl_IPinMLIter         pinItr;
    utl_IRWUnsignedM1DIter resultItr(results, pinItr);
    UTL_DMDSites dmd_sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = dmd_sites.begin(); !dmd_sites.atEnd(); site = dmd_sites.next()) {
        const int dmdSite = UTL_DMDSites::getDMDSite(site);
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
            int const inst((*pinItr).GetInstance());
            const unsigned int expCount(PRMeasSamples->GetCache(inst));
            const VI_MEASURE_MODE measMode(PRMeasMode->GetCache(inst));
            CONNECT_STATE const trigStepStatus(PRMeasureTrigStatusStep->GetCache(inst));
            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            
            try {
                csc::UINT32 capturedCount = 0;
                
                if (trigStepStatus == CONNECT_OFF) {
                    instrument->getSampleDataCount(sigrefID, dmdSite, capturedCount);
                }
                else
                {
                    instrument->getMeasCount(sigrefID, dmdSite, capturedCount);
                    if (capturedCount > expCount)
                        capturedCount = expCount;
                }
                *resultItr = (UnsignedS) capturedCount;
            }
            // TBD: need to re-work on the errors
            UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
                                        propMgr->GetPropertyName(VI_PR_MEASURE_SAMPLES), UnsignedS(expCount),
                                        propMgr->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
        }//pinItr
    }//site
}

void VI1_PR_MEASURE_IRANGE::GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const
{
	utl_IPinMLIter pinItr;
	utl_IRWFloatM1DIter minItr(mini, pinItr);
	utl_IRWFloatM1DIter maxItr(maxi, pinItr);

	for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr) {
		// need to adjust max/min to support ganged mode
        const int inst = (*pinItr).GetInstance();
        unsigned int const gangMultiplier(getGangMultiplier(*pinItr));
        *maxItr = gangMultiplier *
            ((getOutputCurrentMode(inst) == OUTPUT_CURRENT_MODE_300mA) ? VI1_MAX_CURRENT : VI1_MAX_CURRENT_60V);
        *minItr = -(*maxItr);
#ifdef  DEBUG_CONSTRAINTS
        printf ( "\t #### VI1_PR_MEASURE_IRANGE::GetConstraints : %d, %d : Imax %.3f Imin %.3f\n", 
                inst, gangMultiplier, *maxItr, *minItr );
#endif
    }
}


void VI1_PR_MEASURE_SETUP::initSerializer()
{
    if (mRunOnce)
    {
        // Configure the serialization criteria for SetDelay
        DelayCriteria.AddDouble( CRITERIA_ID_SM_DELAY, UTL_CRITERION_SCALAR, PRMeasDelay );
        mRunOnce = false;
    }    
}

bool VI1_PR_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    UTL_VI_MEASURE_SETUP_STRUCT &val = const_cast<UTL_VI_MEASURE_SETUP_STRUCT &>(static_cast<UTL_VI_MEASURE_SETUP_STRUCT const &>(value));
    switch ( val.Task ) {
        case UTL_VI_MEASURE_START_TASK:
        case UTL_VI_MEASURE_START_DIFF_TASK:
        {
            if (!PRMeasMode->Validate(pins, val.MeasMode) ||
                !PRMeasSamples->Validate(pins, val.Samples) ||
                !PRMeasDelay->Validate(pins, val.Delay))
                return false;
            
            if ( val.MeasType == VI_MEASURE_VDIFF ) {
                //if( fabs(val.Range) > VI1_MAX_DIFF_VFORCE )
                //    return false;
            } else if ( val.MeasType == VI_MEASURE_V ) { // MV
                if (!PRMeasVRange->Validate( pins, val.Range ) )
                    return false;
                if ( UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording() ) {
                    for ( utl_IPinMLIter pinItr(pins.Begin()); !pinItr.End(); ++pinItr ) {
                        int inst((*pinItr).GetInstance());
                        if ( VI_FORCE_I == PRforceType->GetCache(inst) ) {
                            std::ostringstream msg;
                            msg << "For VI1, changing Measure VRange in FIMV mode is not supported in bus sequences.";  // results in call to instrument->getVForce()
                            UTL_ErrorValueList errors;
                            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), *propMgr->GetCurrentPins(), NO_SITES, errors, __FILE__, __LINE__);
                            return false;
                        }
                    }
                }
            } else if ( val.MeasType == VI_MEASURE_I ) { // MI
                val.Task = UTL_VI_MEASURE_IRANGE_TASK;
                if (!Validate(pins, val))
                    return false;
                    val.Task = UTL_VI_MEASURE_START_TASK; // restore
            } else {
                return false;
            }
            break;
        }
        case UTL_VI_ATOMIC_MEASURE_START_TASK:
        case UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK:
        {
            switch ( val.MeasType ) {
                case VI_MEASURE_I:
                case VI_MEASURE_V:
                case VI_MEASURE_VDIFF:
                break;
                default:
                    return false;
                break;
            }
            if (!PRMeasMode->Validate(pins, val.MeasMode)) {
                return false;
            }
            break;
        }
        case UTL_VI_MEASURE_VRANGE_TASK:
            if (!PRMeasVRange->Validate(pins, val.Range)) {
                return false;
            }
            if ( UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording() ) {
                for ( utl_IPinMLIter pinItr(pins.Begin()); !pinItr.End(); ++pinItr ) {
                    int inst((*pinItr).GetInstance());
                    if ( (VI_FORCE_I == PRforceType->GetCache(inst)) && (VI_MEASURE_V == PRMeasType->GetCache(inst)) ) {
                        std::ostringstream msg;
                        msg << "For VI1, SetMeasureVRange in FIMV mode is not supported in bus sequences.";  // results in call to instrument->getVForce()
                        UTL_ErrorValueList errors;
                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), *propMgr->GetCurrentPins(), NO_SITES, errors, __FILE__, __LINE__);
                        return false;
                    }
                }
            }
        break;
        
        case UTL_VI_MEASURE_IRANGE_TASK:
        {
            if (!PRMeasIRange->Validate( pins, val.Range ))
                return false;
            
            // Skip the check for 60V@100mA if called from the MCL executive, because
            // the Write will trim the range in that case:
            if (val.IsCalledFromMclExecutive)
                break;
            
            // Figure out if the current config, FV range and force type are the same:
            bool isSameConfigI = true;
            bool isSameForceType = true;
            bool isSameForceVRange = true;
            bool firstTime = true;
            double scalarVRange, scalarConfigI;
            VI_FORCE_TYPE scalarForceType;
            utl_IPinMLIter pinItr;
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                int instance = (*pinItr).GetInstance();
                if (firstTime) {
                    scalarConfigI = PRConfigI->GetCache(instance);
                    scalarVRange = PRforceVrange->GetCache(instance);
                    scalarForceType = PRforceType->GetCache(instance);
                    firstTime = false;
                } else {
                    if (scalarConfigI != PRConfigI->GetCache(instance)) {
                        isSameConfigI = false;
                        if (!isSameForceVRange && !isSameForceType)
                            break;
                    }
                    if (scalarVRange != PRforceVrange->GetCache(instance)) {
                        isSameForceVRange = false;
                        if (!isSameConfigI && !isSameForceType)
                            break;
                    }
                    if (scalarForceType != PRforceType->GetCache(instance)) {
                        isSameForceType = false;
                        if (!isSameConfigI && !isSameForceVRange)
                            break;
                    }
                }
            }
            if (isSameConfigI     &&
                isSameForceType   &&
                isSameForceVRange &&
                val.Range.GetDataConfig() == SV_SCALAR_S) {
                if (scalarForceType == VI_FORCE_V) {
                    if (scalarVRange > VI1_MAX_VOLTAGE_300mA) {
                        unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(scalarConfigI / VI1_MAX_CURRENT)));
                        double const & iRange(val.Range.GetScalarValue() / gangMultiplier);
                        if (iRange > VI1_MAX_CURRENT_60V) {
                            // gcov: unreachable code. Since the same check has been done in PRMeasIRange->Validate at the beginning of this task
                            UTL_ReportError(UTL_ERR_INVALID_SETUP,
                                            "Measure Current range value out of range with selected voltage range",
                                            UTL_GetPinMLFromPgid(pins.GetPgid()), NO_SITES,
                                            propMgr->GetPropertyName(VI_PR_MEASURE_IRANGE), addUnitForIValue(iRange),
                                            "Max Current", addUnitForIValue(VI1_MAX_CURRENT_60V),
                                            propMgr->GetPropertyName(VI_PR_VFORCE), addUnitForVValue(scalarVRange),
                                            "Voltage Range", addUnitForVValue(VI1_MAX_VOLTAGE),
                                            __FILE__, __LINE__);
                            return false;
                        }
                    }
                }
            } else {
                utl_IRFloatM1DIter      measRangeItr(val.Range, pinItr);
                for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr) {
                    int instance = (*pinItr).GetInstance();
                    if (PRforceType->GetCache(instance) == VI_FORCE_V) {
                        const double forceVRange(PRforceVrange->GetCache(instance));
                        if (forceVRange > VI1_MAX_VOLTAGE_300mA) {
                            unsigned int const gangMultiplier(getGangMultiplier(*pinItr));
                            double const & iRange((*measRangeItr) / gangMultiplier);
                            if (iRange > VI1_MAX_CURRENT_60V) {
                                UTL_ReportError(UTL_ERR_INVALID_SETUP,
                                                "Measure Current range value out of range with selected voltage range",
                                                *pinItr,
                                                propMgr->GetPropertyName(VI_PR_MEASURE_IRANGE), addUnitForIValue(*measRangeItr),
                                                "Max Current", addUnitForIValue(VI1_MAX_CURRENT_60V),
                                                propMgr->GetPropertyName(VI_PR_VFORCE), addUnitForVValue(forceVRange),
                                                "Voltage Range", addUnitForVValue(VI1_MAX_VOLTAGE),
                                                __FILE__, __LINE__);
                                return false;
                            }
                        }
                    }
                }
            }
            break;
        }
        
        case UTL_VI_MEASURE_SAMPLES_TASK:
            if (!PRMeasSamples->Validate(pins, val.Samples)) {
                return false;
            }
        break;
        
        case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
            if (!PRMeasureSamplesAverageCount->Validate(pins, val.SamplesAverageCount)) {
                return false;
            }
        break;
        
        case UTL_VI_MEASURE_DELAY_TASK:
            if (!PRMeasDelay->Validate(pins, val.Delay)) {
                return false;
            }
        break;
        
        //case UTL_VI_MEASURE_TRIG_MODE_TASK:
        //    if(propMgr->ValidateProperty(VI_PR_MEASURE_TRIG_MODE, pins, val.TrigMode))
        //    {
        //        return false;
        //    }
        //break;
        
        case UTL_VI_MEASURE_FILTER_TASK:
            return(PRMeasFilterFreq->Validate(pins, val.FilterFrequency));
        break;
        
        case UTL_VI_MEASURE_VAVERAGE_TASK:
        case UTL_VI_MEASURE_VSAMPLES_TASK:
        case UTL_VI_MEASURE_VDIFF_AVERAGE_TASK:
        case UTL_VI_MEASURE_VDIFF_SAMPLES_TASK:
        case UTL_VI_MEASURE_IAVERAGE_TASK:
        case UTL_VI_MEASURE_ISAMPLES_TASK:
            if ( UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording() ) {
                const char *taskName((UTL_VI_MEASURE_IAVERAGE_TASK == val.Task) ? "IAverage" :
                                    (UTL_VI_MEASURE_VAVERAGE_TASK == val.Task) ? "VAverage" :
                                    (UTL_VI_MEASURE_VDIFF_AVERAGE_TASK == val.Task) ? "VdiffAverage" :
                                    (UTL_VI_MEASURE_VDIFF_SAMPLES_TASK == val.Task) ? "VdiffSamples" :
                                    (UTL_VI_MEASURE_ISAMPLES_TASK == val.Task) ? "ISamples" : "VSamples");
                std::ostringstream msg;
                msg << "Measure" << taskName << " not supported in bus sequences.";
                UTL_ErrorValueList errors;
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.str().c_str(), *propMgr->GetCurrentPins(), NO_SITES, errors, __FILE__, __LINE__);
                return false;
            }
        break;
        
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported Task (VI1_PR_MEASURE_SETUP)",
            NO_SITES, IntS(val.Task), __FILE__, __LINE__);
            return false;
        break;
    }
    return true;
}


void VI1_PR_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    utl_IPinMLIter pinItr;
    UTL_VI_MEASURE_SETUP_STRUCT const &st = static_cast<UTL_VI_MEASURE_SETUP_STRUCT const&>(value);
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_VI1_DRIVER::GetHardwareType()));
    
    switch ( st.Task ) {
        case UTL_VI_MEASURE_START_TASK:
            startMeasure(pins, st);
        break;
        case UTL_VI_MEASURE_START_DIFF_TASK:
            startMeasureDiff(pins, st);
        break;
        case UTL_VI_ATOMIC_MEASURE_START_TASK:
            startAtomicMeasure(pins, st);
        break;
        case UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK:
            startAtomicMeasureDiff(pins, st);
        break;
        case UTL_VI_MEASURE_VRANGE_TASK:
            setMeasureVRange(pins, st);
        break;
        
        case UTL_VI_MEASURE_IRANGE_TASK:
            setMeasureIRange(pins, st);
        break;
        case UTL_VI_MEASURE_SAMPLES_TASK:
            setMeasureSamples( pins, st );
        break;
        case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
            setMeasureSamplesAverageCount(pins, st);
        break;
        case UTL_VI_MEASURE_DELAY_TASK:
            setMeasureDelay( pins, st);
        break;
        //case UTL_VI_MEASURE_TRIG_MODE_TASK:
        //  break;
        case UTL_VI_MEASURE_FILTER_TASK:
            setMeasureFilter( pins, st);
        break;
        case UTL_VI_MEASURE_VAVERAGE_TASK:
        case UTL_VI_MEASURE_VSAMPLES_TASK:
        case UTL_VI_MEASURE_IAVERAGE_TASK:
        case UTL_VI_MEASURE_ISAMPLES_TASK:
            measureAvgSamples(pins, st);
        break;
        case UTL_VI_MEASURE_VDIFF_AVERAGE_TASK:
        case UTL_VI_MEASURE_VDIFF_SAMPLES_TASK:
            measureAvgSamplesDiff(pins, st);
        break;
        default:
        break;
    }
}

void VI1_PR_MEASURE_SETUP::checkCache(int inst, VI_MEASURE_TYPE measType, VI_MEASURE_MODE measMode, unsigned int & measFieldModified)
{
    if (!(measFieldModified & MEAS_TYPE_BIT) && !PRMeasType->IsRedundant(inst, measType))
        measFieldModified |= MEAS_TYPE_BIT | MEAS_RANGE_BIT;
    if (!(measFieldModified & MEAS_MODE_BIT) && !PRMeasMode->IsRedundant(inst, measMode))
        measFieldModified |= MEAS_MODE_BIT;
}

void VI1_PR_MEASURE_SETUP::checkCache(const int inst, const VI_MEASURE_TYPE& measType, const double actualRange,
                                      const VI_MEASURE_MODE& measMode, const unsigned int measSamples, unsigned int samplesAverageCount,
                                      const double measDelay, unsigned int &measFieldModified)
{
    if (!(measFieldModified & MEAS_TYPE_BIT) && !PRMeasType->IsRedundant(inst, measType))
        measFieldModified |= MEAS_TYPE_BIT | MEAS_RANGE_BIT;
    if (!(measFieldModified & MEAS_RANGE_BIT)) {
        if (measType == VI_MEASURE_I) {
            if (!PRMeasIRange->IsRedundant(inst, actualRange))
                measFieldModified |= MEAS_RANGE_BIT;
        } else {
            if (!PRMeasVRange->IsRedundant(inst, actualRange))
                measFieldModified |= MEAS_RANGE_BIT;
        }
    }
    if (!(measFieldModified & MEAS_MODE_BIT) && !PRMeasMode->IsRedundant(inst, measMode))
        measFieldModified |= MEAS_MODE_BIT;
    if (!(measFieldModified & MEAS_SAMPLES_BIT) && !PRMeasSamples->IsRedundant(inst, measSamples))
        measFieldModified |= MEAS_SAMPLES_BIT;
    if (!(measFieldModified & MEAS_DELAY_BIT) && !PRMeasDelay->IsRedundant(inst, measDelay))
        measFieldModified |= MEAS_DELAY_BIT;
    if (!(measFieldModified & MEAS_SAMPLES_AVERAGE_COUNT_BIT) &&
        !PRMeasureSamplesAverageCount->IsRedundant(inst, samplesAverageCount))
    measFieldModified |= MEAS_SAMPLES_AVERAGE_COUNT_BIT;
}

bool VI1_PR_MEASURE_SETUP::isValidMeasureSamples(VI_MEASURE_MODE measMode, unsigned int measSamples,
                                                 unsigned int samplesAverageCount, CONNECT_STATE trigStatus)
{
    if ( measMode == UTL::VI_MEASURE_AVERAGE ) {
        if ( measSamples > VI1_MAX_MEASURE_SAMPLES_AVERAGE ) {
            // gcov: unreachable code. Since the same check has been done in the validation of PRMeasSamples
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Sample number exceeds the VI1 spec",
                            NO_SITES, IntS(measSamples), __FILE__, __LINE__);
            return false;
        }
        if ( samplesAverageCount > VI1_MAX_MEASURE_SAMPLES_AVERAGE ) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Sample average count exceeds the VI1 spec",
                            NO_SITES, IntS(samplesAverageCount), __FILE__, __LINE__);
            return false;
        }
    } else if ( measMode == UTL::VI_MEASURE_SAMPLES ) {
        int maxMeasSamples = (trigStatus == CONNECT_OFF) ? VI1_MAX_MEASURE_SAMPLES_CAPTURE : VI1_MAX_MEASURE_SAMPLES_AVERAGE;
        if ( measSamples > maxMeasSamples ) {
            // gcov: unreachable code. Since the same check has been done in the validation of PRMeasSamples
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Sample number exceeds the VI1 spec",
                            NO_SITES, IntS(measSamples), __FILE__, __LINE__);
            return false;
        }
        if ( samplesAverageCount > maxMeasSamples ) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Sample average count exceeds the VI1 spec",
                            NO_SITES, IntS(samplesAverageCount), __FILE__, __LINE__);
            return false;
        }
    }
    return true;
}

bool VI1_PR_MEASURE_SETUP::setSamplesMemCfg(const utl_IPinML& pins, const VIMeasureModeM1D& measModesM1D,
                                            const UnsignedM1D& measSamplesM1D, const UnsignedM1D& samplesAverageCountM1D,
                                         const ConnectStateM1D trigStepStatusesM1D)
{
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return false;
    }
    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter measModeItr(measModesM1D, pinItr);
    utl_IRUnsignedM1DIter measSamplesItr(measSamplesM1D, pinItr);
    utl_IRUnsignedM1DIter samplesAverageCountItr(samplesAverageCountM1D, pinItr);
    utl_IREnumM1DIter trigStepStatusItr(trigStepStatusesM1D, pinItr);

    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        const VI_MEASURE_MODE measMode((VI_MEASURE_MODE) (*measModeItr));
        if (measMode == VI_MEASURE_SAMPLES) {
            const int inst((*pinItr).GetInstance());
            const unsigned int measSamples(*measSamplesItr);
            const unsigned int samplesAverageCount(*samplesAverageCountItr);
            const CONNECT_STATE trigStepStatus((CONNECT_STATE) (*trigStepStatusItr));

            bool bMemCfgChanged = false;
            if (!VI1MemCfg->setSamplesCfg(inst, measSamples, samplesAverageCount, trigStepStatus, bMemCfgChanged))
                return false;
            if (bMemCfgChanged) {
                csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
                instrument->setMemoryConfiguration(sigrefID,
                                         VI1MemCfg->GetWaveMemSize(inst) >> 10,
                                         VI1MemCfg->GetMeasMemSize(inst) >> 10,
                                         VI1MemCfg->GetSampMemSize(inst) >> 10,
                                                       0);
            }
        }
    }
    return true;
}

void VI1_PR_MEASURE_SETUP::setMeasure( CSCInstrumentType *instrument, const csc::SignalID & sigrefID,
                                       VI_FORCE_TYPE forceType, double iClampMax, double iClampMin,
                                       VI_MEASURE_TYPE measType, const double actualRange, VI_MEASURE_MODE measMode,
                                       unsigned int measSamples, unsigned int samplesAverageCount, const double measDelay,
                                       CONNECT_STATE trigStatus, CONNECT_STATE trigStepStatus, int trigSyncRefLine,
                                       unsigned int measFieldModified )
{
    if (!isValidMeasureSamples(measMode, measSamples, samplesAverageCount, trigStatus))
        return;
    
    //if (measFieldModified & MEAS_TYPE_BIT) {
    CSC::DMD::CSCMeasMode vi1MeasMode = getVI1MeasMode(measType);
    instrument->setMeasMode(sigrefID, vi1MeasMode);
    //}
    if (measFieldModified & MEAS_RANGE_BIT) {
        // Note: VI1(VI1) doesn't have measure range for MI and MV
        if (measType == VI_MEASURE_V) { // MV
            if (forceType == VI_FORCE_I) { // FIMV
                // set voltage measure range
                double hwVoltage = 0.0;
                instrument->getVForce(sigrefID, hwVoltage );
                instrument->setVForce(sigrefID, actualRange, hwVoltage);
            }
        } else { // MI
            if (forceType == VI_FORCE_V) { // FVMI
                if (fabs(actualRange) < fabs(iClampMax))
                    iClampMax = fabs(actualRange);
                
                if (fabs(actualRange) < fabs(iClampMin))
                    iClampMin = -fabs(actualRange);
                
                double delay(instrument->setIClampNoWait(sigrefID, actualRange, iClampMax, iClampMin));
                // Begin: This code should be removed when VI1 FPGA is fixed
                if (delay > 0.0) {
                    // cannot do register read during sequence recording
                    if ( ! UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording() ) {
                        // Need a dummy read to flush out the previous write before delay
                        double range(0.0);
                        instrument->getIClampRange(sigrefID, range);
                    }
                    DelayManager->Wait(delay);
                }
            // End: This code should be removed when VI1 FPGA is fixed
            }
        }
    }
    
    unsigned int samples = measSamples;
    if (trigStepStatus == CONNECT_ON)
    samples = samplesAverageCount;
    CSC::DMD::CSCSampleMode sampleMode = getVI1SampleMode(measMode);
    instrument->setMeasSampleCount(sigrefID, samples, sampleMode);
    
    if (measFieldModified & MEAS_DELAY_BIT) {
        // Note:: delay between samples
        //        Legacy Diamond take Freq and UOD take argument in Sec
        instrument->setSampleFrequency( sigrefID, (1/measDelay) );
#ifdef HW_DEBUG
        double getMeasDelay = 0.0;
        instrument->getSampleFrequency( sigrefID, getMeasDelay );
        cout << "HW_DBG::set measDelay = " << measDelay << "\tget measDelay= " << (1/getMeasDelay) << endl;
 #endif
    }
    
    if (trigStatus == CONNECT_OFF)
        instrument->trigger(sigrefID, 0xff);
    else
        instrument->setExtMeasTrigger(sigrefID, vis16::T_Line);
}

void VI1_PR_MEASURE_SETUP::setDiffMeasure( CSCInstrumentType *instrument, csc::SignalID const & sigrefID, csc::SignalID const & refSigrefID,
                                           VI_FORCE_TYPE forceType, VI_MEASURE_TYPE measType, const double actualRange,
                                           VI_MEASURE_MODE measMode, unsigned int measSamples, unsigned int samplesAverageCount, const double measDelay,
                                           CONNECT_STATE trigStatus, CONNECT_STATE trigStepStatus, int trigSyncRefLine,
                                           unsigned int measFieldModified )
{
    if (!isValidMeasureSamples(measMode, measSamples, samplesAverageCount, trigStatus))
        return;
    
    instrument->setMeasMode(sigrefID, CSC::DMD::MEAS_DIFF_V);
    instrument->setDiffVMRange(sigrefID, actualRange);
    DelayManager->Wait(0.004);
    
    unsigned int samples = measSamples;
    if (trigStepStatus == CONNECT_ON)
        samples = samplesAverageCount;
    CSC::DMD::CSCSampleMode sampleMode = getVI1SampleMode(measMode);
    instrument->setMeasSampleCount(sigrefID, samples, sampleMode);
    
    if (measFieldModified & MEAS_DELAY_BIT) {
        // Note:: delay between samples
        //        Legacy Diamond take Freq and UOD take argument in Sec
        instrument->setSampleFrequency( sigrefID, (1/measDelay) );
#ifdef HW_DEBUG
        double getMeasDelay = 0.0;
        instrument->getSampleFrequency( sigrefID, getMeasDelay );
        cout << "HW_DBG::set measDelay = " << measDelay << "\tget measDelay= " << (1/getMeasDelay) << endl;
#endif
    }
    
    if (trigStatus == CONNECT_OFF)
        instrument->trigger(sigrefID, 0xff);
    else
        instrument->setExtMeasTrigger(sigrefID, vis16::T_Line);
}

void VI1_PR_MEASURE_SETUP::setAtomicMeasure( CSCInstrumentType *instrument, const csc::SignalID & sigrefID,
                                             VI_FORCE_TYPE forceType, VI_MEASURE_TYPE measType, const double actualRange,
                                             VI_MEASURE_MODE measMode, unsigned int measSamples, unsigned int samplesAverageCount,
                                             CONNECT_STATE trigStatus, CONNECT_STATE trigStepStatus,
                                             unsigned int measFieldModified )
{
    if (!isValidMeasureSamples(measMode, measSamples, samplesAverageCount, trigStatus))
        return;
    
    //  if (measFieldModified & MEAS_TYPE_BIT) {
    CSC::DMD::CSCMeasMode vi1MeasMode = getVI1MeasMode(measType);
    instrument->setMeasMode(sigrefID, vi1MeasMode);
    //  }
    if (measFieldModified & MEAS_RANGE_BIT) {
        if (measType == VI_MEASURE_V) { // MV
            if (forceType == VI_FORCE_I) { // FIMV
                // set voltage measure range
                double hwVoltage = 0.0;
                instrument->getVForce(sigrefID, hwVoltage );
                instrument->setVForce(sigrefID, actualRange, hwVoltage);
            }
        } else { // MI
            if (forceType == VI_FORCE_V) { // FVMI
                // set current measure range
                double hwCurrent = 0.0;
                instrument->getIForce(sigrefID, hwCurrent );
                instrument->setIForce(sigrefID, actualRange, hwCurrent);
            }
        }
    }
    
    unsigned int samples = measSamples;
    if (trigStepStatus == CONNECT_ON)
        samples = samplesAverageCount;
    CSC::DMD::CSCSampleMode sampleMode = getVI1SampleMode(measMode);
    instrument->setMeasSampleCount(sigrefID, samples, sampleMode);
    if (trigStatus == CONNECT_OFF)
        instrument->trigger(sigrefID, 0xff);
    else
        instrument->setExtMeasTrigger(sigrefID, vis16::T_Line);
}

void VI1_PR_MEASURE_SETUP::setAtomicDiffMeasure( CSCInstrumentType *instrument, const csc::SignalID & sigrefID, csc::SignalID const & refSigrefID,
                                                 VI_FORCE_TYPE forceType, VI_MEASURE_TYPE measType, const double actualRange,
                                                 VI_MEASURE_MODE measMode, unsigned int measSamples, unsigned int samplesAverageCount,
                                                 CONNECT_STATE trigStatus, CONNECT_STATE trigStepStatus, unsigned int measFieldModified )
{
    if (!isValidMeasureSamples(measMode, measSamples, samplesAverageCount, trigStatus))
        return;
    
    instrument->setMeasMode(sigrefID, CSC::DMD::MEAS_DIFF_V);
    instrument->setDiffVMRange(sigrefID, actualRange);
    DelayManager->Wait(0.004);
    
    unsigned int samples = measSamples;
    if (trigStepStatus == CONNECT_ON)
        samples = samplesAverageCount;
    CSC::DMD::CSCSampleMode sampleMode = getVI1SampleMode(measMode);
    instrument->setMeasSampleCount(sigrefID, samples, sampleMode);
    
    if (measFieldModified & MEAS_DELAY_BIT) {
        // Note:: delay between samples
        //        Legacy Diamond take Freq and UOD take argument in Sec
#ifdef HW_DEBUG
        double getMeasDelay = 0.0;
        instrument->getSampleFrequency( sigrefID, getMeasDelay );
        cout << "HW_DBG::set measDelay = " << measDelay << "\tget measDelay= " << (1/getMeasDelay) << endl;
#endif
    }
    //  instrument->setDelay( sigrefID, 0.004 );
    
    if (trigStatus == CONNECT_OFF)
        instrument->trigger(sigrefID, 0xff);
    else
        instrument->setExtMeasTrigger(sigrefID, vis16::T_Line);
}

void VI1_PR_MEASURE_SETUP::updateCache(const int inst, const VI_MEASURE_TYPE measType, const VI_MEASURE_MODE measMode, const unsigned int measFieldModified)
{
    if (measFieldModified & MEAS_TYPE_BIT)
        PRMeasType->SetCache(inst, measType);
    if (measFieldModified & MEAS_MODE_BIT)
        PRMeasMode->SetCache(inst, measMode);
}

void VI1_PR_MEASURE_SETUP::updateCache( const int inst, const utl_PinSRec& pin_rec,
                                        const VI_MEASURE_TYPE &measType, const double actualRange,
                                        const VI_MEASURE_MODE &measMode, const unsigned int measSamples,
                                        unsigned int samplesAverageCount, const double measDelay,
                                        const unsigned int measFieldModified )
{
    if (measFieldModified & MEAS_TYPE_BIT)
        PRMeasType->SetCache(inst, measType);
    if (measFieldModified & MEAS_RANGE_BIT) {
        if (measType == VI_MEASURE_I)
            PRMeasIRange->SetCache(inst, actualRange);
        else
            PRMeasVRange->SetCache(inst, actualRange);
    }
    if (measFieldModified & MEAS_MODE_BIT)
        PRMeasMode->SetCache(inst, measMode);
    if (measFieldModified & MEAS_SAMPLES_BIT)
        PRMeasSamples->SetCache(inst, measSamples);
    if (measFieldModified & MEAS_SAMPLES_AVERAGE_COUNT_BIT)
        PRMeasureSamplesAverageCount->SetCache(inst, samplesAverageCount);
    if (measFieldModified & MEAS_DELAY_BIT)
        PRMeasDelay->SetCache(inst, measDelay);
}

void VI1_PR_MEASURE_SETUP::createSMCriteria( const UTL_VI_MEASURE_SETUP_STRUCT &st, UTL_SERIALIZE_CRITERIA & Criteria )
{
    switch ( st.Task )
    {
        case UTL_VI_MEASURE_START_TASK:
            Criteria.AddDouble( CRITERIA_ID_SM_DELAY, UTL_CRITERION_SCALAR, PRMeasDelay );
            Criteria.AddDouble( CRITERIA_ID_SM_DELAY_CACHE, UTL_CRITERION_SCALAR, PRMeasDelay );
            Criteria.AddInt( CRITERIA_ID_SM_FORCE_TYPE, UTL_CRITERION_SCALAR, PRforceType );
            Criteria.AddInt( CRITERIA_ID_SM_TRIG_START_STATUS, UTL_CRITERION_SCALAR, PRMeasureTrigStatusStart );
            Criteria.AddInt( CRITERIA_ID_SM_TRIG_STEP_STATUS, UTL_CRITERION_SCALAR, PRMeasureTrigStatusStep );
            Criteria.AddInt( CRITERIA_ID_SM_TRIG_START_SYNCREFL, UTL_CRITERION_SCALAR, PRMeasureTrigSyncRefLineStart );
            Criteria.AddDouble( CRITERIA_ID_SM_ICLAMP_MAX, UTL_CRITERION_SCALAR, PRforceIclampMax );
            Criteria.AddDouble( CRITERIA_ID_SM_ICLAMP_MIN, UTL_CRITERION_SCALAR, PRforceIclampMin );
            Criteria.AddUnsigned( CRITERIA_ID_SM_SAMPLAVCOUNT, UTL_CRITERION_SCALAR, PRMeasureSamplesAverageCount );
            Criteria.AddInt( CRITERIA_ID_SM_MEAS_TYPE, UTL_CRITERION_CONSTANT, PRMeasType, st.MeasType );
            if ( st.MeasType == VI_MEASURE_I ) {
                Criteria.AddDouble( CRITERIA_ID_SM_MEAS_RANGE, UTL_CRITERION_SCALAR, PRMeasIRange );
                Criteria.AddDouble( CRITERIA_ID_SM_MEAS_RANGE_CACHE, UTL_CRITERION_SCALAR, PRMeasIRange );
            } else {
                Criteria.AddDouble( CRITERIA_ID_SM_MEAS_RANGE, UTL_CRITERION_SCALAR, PRMeasVRange );
                Criteria.AddDouble( CRITERIA_ID_SM_MEAS_RANGE_CACHE, UTL_CRITERION_SCALAR, PRMeasVRange );
            }
            Criteria.AddDouble( CRITERIA_ID_SM_FORCEV_RANGE, UTL_CRITERION_SCALAR, PRforceVrange );
            Criteria.AddDouble( CRITERIA_ID_SM_FORCEI_RANGE, UTL_CRITERION_SCALAR, PRforceIrange );
            Criteria.AddInt( CRITERIA_ID_SM_MEAS_MODE, UTL_CRITERION_SCALAR, PRMeasMode );
            Criteria.AddUnsigned( CRITERIA_ID_SM_SAMPLES, UTL_CRITERION_SCALAR, PRMeasSamples );
            Criteria.AddInt( CRITERIA_ID_SM_TRIG_STEP_SYNCREFL, UTL_CRITERION_SCALAR, PRMeasureTrigSyncRefLineStep );
        break;
        
        case UTL_VI_ATOMIC_MEASURE_START_TASK:
            Criteria.AddInt( CRITERIA_ID_SMA_FORCE_TYPE, UTL_CRITERION_SCALAR, PRforceType );
            Criteria.AddInt( CRITERIA_ID_SMA_TRIG_START_STATUS, UTL_CRITERION_SCALAR, PRMeasureTrigStatusStart );
            Criteria.AddInt( CRITERIA_ID_SMA_TRIG_STEP_STATUS, UTL_CRITERION_SCALAR, PRMeasureTrigStatusStep );
            Criteria.AddUnsigned( CRITERIA_ID_SMA_SAMPLAVCOUNT, UTL_CRITERION_SCALAR, PRMeasureSamplesAverageCount );
            Criteria.AddInt( CRITERIA_ID_SMA_MEAS_TYPE, UTL_CRITERION_CONSTANT, PRMeasType, st.MeasType );
            Criteria.AddInt( CRITERIA_ID_SMA_MEAS_MODE, UTL_CRITERION_SCALAR, PRMeasMode );
            Criteria.AddInt( CRITERIA_ID_SMA_MEAS_MODE_CACHE, UTL_CRITERION_SCALAR, PRMeasMode );
            Criteria.AddUnsigned( CRITERIA_ID_SMA_SAMPLES, UTL_CRITERION_SCALAR, PRMeasSamples );
            if ( st.MeasType == VI_MEASURE_I ) {
                Criteria.AddDouble( CRITERIA_ID_SMA_MEAS_RANGE, UTL_CRITERION_SCALAR, PRMeasIRange );
                Criteria.AddDouble( CRITERIA_ID_SMA_FORCE_RANGE, UTL_CRITERION_SCALAR, PRforceIrange );
            } else {
                Criteria.AddDouble( CRITERIA_ID_SMA_MEAS_RANGE, UTL_CRITERION_SCALAR, PRMeasVRange );
                Criteria.AddDouble( CRITERIA_ID_SMA_FORCE_RANGE, UTL_CRITERION_SCALAR, PRforceVrange );
            }
        break;
        
        case UTL_VI_MEASURE_VAVERAGE_TASK:
        case UTL_VI_MEASURE_VSAMPLES_TASK:
        case UTL_VI_MEASURE_IAVERAGE_TASK:
        case UTL_VI_MEASURE_ISAMPLES_TASK:
            Criteria.AddDouble( CRITERIA_ID_MAS_DELAY, UTL_CRITERION_SCALAR, PRMeasDelay );
            Criteria.AddInt( CRITERIA_ID_MAS_FORCE_TYPE, UTL_CRITERION_SCALAR, PRforceType );
            Criteria.AddDouble( CRITERIA_ID_MAS_ICLAMP_MAX, UTL_CRITERION_SCALAR, PRforceIclampMax );
            Criteria.AddDouble( CRITERIA_ID_MAS_ICLAMP_MIN, UTL_CRITERION_SCALAR, PRforceIclampMin );
            Criteria.AddUnsigned( CRITERIA_ID_MAS_SAMPLAVCOUNT, UTL_CRITERION_SCALAR, PRMeasureSamplesAverageCount );
            
            if ( st.Task == UTL_VI_MEASURE_VAVERAGE_TASK || st.Task == UTL_VI_MEASURE_VSAMPLES_TASK ) {
                Criteria.AddInt( CRITERIA_ID_MAS_MEAS_TYPE, UTL_CRITERION_CONSTANT, PRMeasType, VI_MEASURE_V );
                Criteria.AddDouble( CRITERIA_ID_MAS_MEAS_RANGE, UTL_CRITERION_SCALAR, PRMeasVRange );
                Criteria.AddDouble( CRITERIA_ID_MAS_FORCE_RANGE, UTL_CRITERION_SCALAR, PRforceVrange );
            } else {
                Criteria.AddInt( CRITERIA_ID_MAS_MEAS_TYPE, UTL_CRITERION_CONSTANT, PRMeasType, VI_MEASURE_I );
                Criteria.AddDouble( CRITERIA_ID_MAS_MEAS_RANGE, UTL_CRITERION_SCALAR, PRMeasIRange );
                Criteria.AddDouble( CRITERIA_ID_MAS_FORCE_RANGE, UTL_CRITERION_SCALAR, PRforceIrange );
            }
            
            if ( st.Task == UTL_VI_MEASURE_VAVERAGE_TASK || st.Task == UTL_VI_MEASURE_IAVERAGE_TASK )
                Criteria.AddInt( CRITERIA_ID_MAS_MEAS_MODE, UTL_CRITERION_CONSTANT, PRMeasMode, VI_MEASURE_AVERAGE );
            else
                Criteria.AddInt( CRITERIA_ID_MAS_MEAS_MODE, UTL_CRITERION_CONSTANT, PRMeasMode, VI_MEASURE_SAMPLES );
            
            Criteria.AddUnsigned( CRITERIA_ID_MAS_SAMPLES, UTL_CRITERION_SCALAR, PRMeasSamples );
        break;
        
        default:
        break;
	}
}

void VI1_PR_MEASURE_SETUP::startMeasure( const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT &st )
{
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    ConnectStateM1D trigStepStatuses;
    PRMeasureTrigStatusStep->GetScalar(pins, trigStepStatuses);
    
    UnsignedM1D samplesAverageCountM1D(pins.GetNumPins());
    if (st.SamplesAverageCount == UTL_VOID) {
        PRMeasureSamplesAverageCount->Get(pins, samplesAverageCountM1D);
    } else {
        samplesAverageCountM1D = st.SamplesAverageCount;
    }
    setSamplesMemCfg( pins, st.MeasMode, st.Samples, samplesAverageCountM1D, trigStepStatuses);
    
    // Correct MeasureRange value before processing it through serializer
    utl_IPinMLIter pinItr;
    FloatM1D actualRanges( st.Range );
    utl_IRWFloatM1DIter rangeItr(actualRanges, pinItr);
    
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int instance = (*pinItr).GetInstance();
        if ( st.MeasType == VI_MEASURE_I ) { // MI
            unsigned int const gangMultiplier(getGangMultiplier(*pinItr));
            double const & irange(promoteMeasRange(st.MeasType, (*rangeItr) / gangMultiplier));
            (*rangeItr) = irange * gangMultiplier;
            if (PRforceType->GetCache( instance ) == VI_FORCE_I) { // FIMI
                double forcerange( fabs( PRforceIrange->GetCache( instance ) ) );
                if ( fabs(*rangeItr) > forcerange ) {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Current Measure range is greater than Force range",
                                    *pinItr,
                                    "Measure Range", addUnitForIValue(*rangeItr),
                                    "Force Range", addUnitForIValue(PRforceIrange->GetCache(instance)),
                                    __FILE__, __LINE__);
                    return;
                }
                (*rangeItr) = forcerange; // measure I range equal force I range
            } else { // FVMI
            }
        } else { //if ( measType == VI_MEASURE_V ) // MV
            (*rangeItr) = promoteMeasRange(st.MeasType, (*rangeItr));
            if (PRforceType->GetCache( instance ) == VI_FORCE_V) { // FVMV
                double forcerange( fabs( PRforceVrange->GetCache( instance ) ) );
                if (fabs(*rangeItr) > forcerange ) {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Voltage Measure range is greater than Force range",
                                    *pinItr,
                                    "Measure Range", addUnitForVValue(*rangeItr),
                                    "Force Range", addUnitForVValue(PRforceVrange->GetCache(instance)),
                                    __FILE__, __LINE__);
                    return;
                }
                (*rangeItr) = forcerange; // measure V range equal force V range
            } else { // FIMV
                FloatS clampS((PRforceI->GetCache( instance ) < 0) ?
                    PRforceVclampMin->GetCache( instance ) :
                    PRforceVclampMax->GetCache( instance ));
                if (fabs(*rangeItr) < fabs(clampS)) {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Voltage Measure range is less than Voltage clamp value",
                                    *pinItr,
                                    "Measure Range", addUnitForVValue(*rangeItr),
                                    "Clamp", addUnitForVValue(clampS),
                                    __FILE__, __LINE__);
                    return;
                }
            }
        }
    }
        
    UTL_SERIALIZE_CRITERIA StartMeasureCriteria(false);
    createSMCriteria( st, StartMeasureCriteria );
    
    UTL_SERIALIZER serializer ( pins, StartMeasureCriteria );
    serializer.SetDouble( CRITERIA_ID_SM_DELAY, st.Delay );
    serializer.SetUnsigned( CRITERIA_ID_SM_SAMPLAVCOUNT, samplesAverageCountM1D );
    serializer.SetInt( CRITERIA_ID_SM_MEAS_MODE, st.MeasMode );
    serializer.SetUnsigned( CRITERIA_ID_SM_SAMPLES, st.Samples );
    serializer.SetDouble( CRITERIA_ID_SM_MEAS_RANGE, actualRanges );
    UTL_SERIALIZER_DMD_ITER iter( serializer, instrument );
    for ( iter.Begin(); !iter.End(); ++iter ) {
        UTL::VI_FORCE_TYPE forceType =
                            (UTL::VI_FORCE_TYPE) iter.GetOldIntValue( CRITERIA_ID_SM_FORCE_TYPE );
        UTL::CONNECT_STATE trigStartStatus =
                            (UTL::CONNECT_STATE) iter.GetOldIntValue( CRITERIA_ID_SM_TRIG_START_STATUS );
        UTL::CONNECT_STATE trigStepStatus =
                            (UTL::CONNECT_STATE) iter.GetOldIntValue( CRITERIA_ID_SM_TRIG_STEP_STATUS );
        int trigStartSyncRefLine = iter.GetOldIntValue( CRITERIA_ID_SM_TRIG_START_SYNCREFL );
        int trigStepSyncRefLine = iter.GetOldIntValue( CRITERIA_ID_SM_TRIG_STEP_SYNCREFL );
        double forceRange = (forceType == VI_FORCE_V) ?
                            iter.GetOldDoubleValue( CRITERIA_ID_SM_FORCEV_RANGE ) :
                            iter.GetOldDoubleValue( CRITERIA_ID_SM_FORCEI_RANGE ) ;
        double iClampMax = iter.GetOldDoubleValue( CRITERIA_ID_SM_ICLAMP_MAX );
        double iClampMin = iter.GetOldDoubleValue( CRITERIA_ID_SM_ICLAMP_MIN );
        unsigned int samplesAverageCount = iter.GetNewIntValue( CRITERIA_ID_SM_SAMPLAVCOUNT );
        
        const VI_MEASURE_TYPE measType = st.MeasType;
        const VI_MEASURE_MODE measMode =
                            (VI_MEASURE_MODE) iter.GetNewIntValue( CRITERIA_ID_SM_MEAS_MODE );
        
        const double measRange = iter.GetNewDoubleValue( CRITERIA_ID_SM_MEAS_RANGE );
        const unsigned int  measSamples = iter.GetNewIntValue( CRITERIA_ID_SM_SAMPLES );
        const double measDelay = iter.GetNewDoubleValue( CRITERIA_ID_SM_DELAY );
        
        CONNECT_STATE trigStatus(CONNECT_OFF);
        int trigSyncRefLine(INVALID_SYNCREF_LINE);
        if (trigStartStatus == CONNECT_ON) {
            trigStatus = trigStartStatus;
            trigSyncRefLine = trigStartSyncRefLine;
        } else if (trigStepStatus == CONNECT_ON) {
            trigStatus = trigStepStatus;
            trigSyncRefLine = trigStepSyncRefLine;
        }
        
        // get signal per pingroup (for this instrument only)
        csc::SignalID sigrefID = iter.GetSignalID( VI_VI1_DRIVER::GetHardwareType() );
        unsigned int measFieldModified(0);
        if ( measRange != iter.GetOldDoubleValue( CRITERIA_ID_SM_MEAS_RANGE_CACHE ) )
            measFieldModified |= MEAS_RANGE_BIT;
        if ( measDelay != iter.GetOldDoubleValue( CRITERIA_ID_SM_DELAY_CACHE ) )
            measFieldModified |= MEAS_DELAY_BIT;
        
        try {
            setMeasure( instrument,
                        sigrefID,
                        forceType,
                        iClampMax,
                        iClampMin,
                        measType,
                        measRange,
                        measMode,
                        measSamples,
                        samplesAverageCount,
                        measDelay,
                        trigStatus,
                        trigStepStatus,
                        trigSyncRefLine,
                        measFieldModified );
            
            // Need to update the cache AFTER a successful write to the hw
            if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS) {
                utl_IPinML ipins(iter.GetIPinML());
                for (utl_IPinMLIter piter(ipins.Begin()); !piter.End(); ++piter) {
                    int inst = (*piter).GetInstance();
                    if (measType == VI_MEASURE_V) // MV
                        if (forceType == VI_FORCE_I) // FIMV
                            PRforceVrange->SetCache(inst, PRforceI->GetCache(inst) < 0 ? -measRange : measRange);
                    else // MI
                        if (forceType == VI_FORCE_V) // FVMI
                            PRforceIrange->SetCache(inst, PRforceV->GetCache(inst) < 0 ? -measRange : measRange);
                }  // for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
            } else {
                int inst = iter.GetPinSRec().GetInstance();
                if (measType == VI_MEASURE_V) // MV
                    if (forceType == VI_FORCE_I) // FIMV
                        PRforceVrange->SetCache(inst, PRforceI->GetCache(inst) < 0 ? -measRange : measRange);
                else // MI
                    if (forceType == VI_FORCE_V) // FVMI
                        PRforceIrange->SetCache(inst, PRforceV->GetCache(inst) < 0 ? -measRange : measRange);
            }
        }
        // TBD: need to re-work on the errors
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
            propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), st.MeasType,
              "Measure range", st.Range)
	}	// for( iter.Begin(); !iter.End(); ++iter )
}

void VI1_PR_MEASURE_SETUP::startMeasureDiff( const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT &st )
{
    utl_IPinMLIter pinItr, refPinItr;
    FloatM1D configIs;
    bool const isSameConfigI(PRConfigI->GetScalar(pins, configIs));
    VIForceTypeM1D forceTypes;
    bool isSameForceType(PRforceType->GetScalar(pins, forceTypes));
    
    ConnectStateM1D trigStartStatuses;
    bool const isSameTrigStartStatus(PRMeasureTrigStatusStart->GetScalar(pins, trigStartStatuses));
    ConnectStateM1D trigStepStatuses;
    bool const isSameTrigStepStatus(PRMeasureTrigStatusStep->GetScalar(pins, trigStepStatuses));
    IntM1D trigStartSyncRefLines;
    bool const isSameTrigStartSyncRefLine(PRMeasureTrigSyncRefLineStart->GetScalar(pins, trigStartSyncRefLines));
    IntM1D trigStepSyncRefLines;
    bool const isSameTrigStepSyncRefLine(PRMeasureTrigSyncRefLineStep->GetScalar(pins, trigStepSyncRefLines));
    FloatM1D forceVRanges;
    bool const isSameForceVRange(PRforceVrange->GetScalar(pins, forceVRanges));
    FloatM1D forceIRanges;
    bool const isSameForceIRange(PRforceIrange->GetScalar(pins, forceIRanges));
    FloatM1D forceRanges(st.MeasType == VI_MEASURE_I ? forceIRanges : forceVRanges);
    bool const isSameForceRange(st.MeasType == VI_MEASURE_I ? isSameForceIRange : isSameForceVRange);
    FloatM1D vClampsMax;
    bool isSameVClampMax(PRforceVclampMax->GetScalar(pins, vClampsMax));
    FloatM1D vClampsMin;
    bool isSameVClampMin(PRforceVclampMin->GetScalar(pins, vClampsMin));
    FloatM1D iClampsMax;
    bool isSameIClampMax(PRforceIclampMax->GetScalar(pins, iClampsMax));
    FloatM1D iClampsMin;
    bool isSameIClampMin(PRforceIclampMin->GetScalar(pins, iClampsMin));
    FloatM1D iForces;
    bool isSameIForce(PRforceI->GetScalar(pins, iForces));
    bool isSameSamplesAverageCount = false;
    UnsignedM1D samplesAverageCountM1D(pins.GetNumPins());
    if (st.SamplesAverageCount == UTL_VOID) {
        isSameSamplesAverageCount = PRMeasureSamplesAverageCount->GetScalar(pins, samplesAverageCountM1D);
    } else {
        samplesAverageCountM1D = st.SamplesAverageCount;
        isSameSamplesAverageCount = samplesAverageCountM1D.GetDataConfig() == SV_SCALAR_S;
    }
    
    setSamplesMemCfg(pins, st.MeasMode, st.Samples, samplesAverageCountM1D, trigStepStatuses);
    
//#define PHASE_DEBUG
#ifdef PHASE_DEBUG
    if ( st.MeasType.GetDataConfig() != SV_SCALAR_S )
        cout << "no scalar st.MeasType " << endl;
    
    if ( st.Range.GetDataConfig() != SV_SCALAR_S )
        cout << "no scalar st.Range " << endl;
    
    if ( st.MeasMode.GetDataConfig() != SV_SCALAR_S )
        cout << "no scalar st.MeasMode " << endl;
    
    if ( st.Samples.GetDataConfig() != SV_SCALAR_S )
        cout << "no scalar st.Samples " << endl;
    
    if ( st.Delay.GetDataConfig() != SV_SCALAR_S )
        cout << "no scalar st.Delay " << endl;
#endif
    
    if (isSameForceType            &&
        isSameConfigI              &&
        isSameForceRange           &&
        isSameVClampMax            &&
        isSameVClampMin            &&
        isSameIClampMax            &&
        isSameIClampMin            &&
        isSameIForce               &&
        isSameTrigStartStatus      &&
        isSameTrigStepStatus       &&
        isSameTrigStartSyncRefLine &&
        isSameTrigStepSyncRefLine  &&
        st.MeasType.GetDataConfig() == SV_SCALAR_S &&
        st.Range.GetDataConfig()    == SV_SCALAR_S &&
        st.MeasMode.GetDataConfig() == SV_SCALAR_S &&
        st.Samples.GetDataConfig()  == SV_SCALAR_S &&
        st.Delay.GetDataConfig()    == SV_SCALAR_S &&
        isSameSamplesAverageCount) {
        // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
        
        const VI_FORCE_TYPE     forceType(forceTypes.GetScalarValue());
        const VI_MEASURE_TYPE   measType(st.MeasType.GetScalarValue());
        const VI_MEASURE_MODE   measMode(st.MeasMode.GetScalarValue());
        const CONNECT_STATE     trigStartStatus(trigStartStatuses.GetScalarValue());
        const CONNECT_STATE     trigStepStatus(trigStepStatuses.GetScalarValue());
        const int               trigStartSyncRefLine(trigStartSyncRefLines.GetScalarValue());
        const int               trigStepSyncRefLine(trigStepSyncRefLines.GetScalarValue());
        
        const double forceRange(forceRanges.GetScalarValue());
        const double measRange(st.Range.GetScalarValue());
        const unsigned int  measSamples(st.Samples.GetScalarValue());
        unsigned int        samplesAverageCount(samplesAverageCountM1D.GetScalarValue());
        const double measDelay(st.Delay.GetScalarValue());
        double iClampMax(iClampsMax.GetScalarValue());
        double iClampMin(iClampsMin.GetScalarValue());
        double iForce(iForces.GetScalarValue());
        double actualRange;
        
        if ( measType == VI_MEASURE_I ) { // MI
            double const & configI(configIs.GetScalarValue());
            unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / VI1_MAX_CURRENT)));
            double const & irange(promoteMeasRange(measType, measRange / gangMultiplier));
            actualRange = irange * gangMultiplier;
            if (forceType == VI_FORCE_I) { // FIMI
                if (fabs(actualRange) > fabs(forceRange)) {
                    // gcov: unreachable code. Since there is no MI type in differential measurements
                    // Keep this code in case MI may be supported for differential measurements in the future
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Current Measure range is greater than Force range",
                                    *propMgr->GetCurrentPins(), NO_SITES,
                                    "Measure Range", addUnitForIValue(actualRange),
                                    "Force Range", addUnitForIValue(forceRange),
                                    __FILE__, __LINE__);
                    return;
                }
            } else { // FVMI
            }
        } else { // MV
            actualRange = promoteMeasRange(measType, measRange);
            if (forceType == VI_FORCE_V) { // FVMV
                if (fabs(actualRange) > fabs(forceRange)) {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Voltage Measure range is greater than Force range",
                                    *propMgr->GetCurrentPins(), NO_SITES,
                                    "Measure Range", addUnitForVValue(actualRange),
                                    "Force Range", addUnitForVValue(forceRange),
                                    __FILE__, __LINE__);
                    return;
                }
            } else { // FIMV
                double vClamp(iForce < 0 ? vClampsMin.GetScalarValue() : vClampsMax.GetScalarValue());
                if (fabs(actualRange) < fabs(vClamp)) {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Voltage Measure range is less than Voltage clamp value",
                                    *propMgr->GetCurrentPins(), NO_SITES,
                                    "Measure Range", addUnitForVValue(actualRange),
                                    "Clamp", addUnitForVValue(vClamp),
                                    __FILE__, __LINE__);
                    return;
                }
            }
        }
        CONNECT_STATE trigStatus(CONNECT_OFF);
        int trigSyncRefLine(INVALID_SYNCREF_LINE);
        if (trigStartStatus == CONNECT_ON) {
            //      if (measMode != VI_MEASURE_AVERAGE) {
            //        UTL_ReportError(
            //          UTL_ERR_INVALID_PARAMETER,
            //          "Measure mode must be VI_MEASURE_AVERAGE if the measure trigger start status is on.",
            //          NO_SITES,
            //          VIMeasureModeS(measMode),
            //          __FILE__,
            //          __LINE__);
            //        return;
            //      }
            trigStatus = trigStartStatus;
            trigSyncRefLine = trigStartSyncRefLine;
        } else if (trigStepStatus == CONNECT_ON) {
            //      if (measMode != VI_MEASURE_SAMPLES) {
            //        UTL_ReportError(
            //          UTL_ERR_INVALID_PARAMETER,
            //          "Measure mode must be VI_MEASURE_SAMPLES if the measure trigger step status is on.",
            //          NO_SITES,
            //          VIMeasureModeS(measMode),
            //          __FILE__,
            //          __LINE__);
            //        return;
            //      }
            trigStatus = trigStepStatus;
            trigSyncRefLine = trigStepSyncRefLine;
        }
        
        unsigned int measFieldModified(0);
        
        for (pinItr = pins.Begin(); !pinItr.End() && (~(measFieldModified & ALL_MEAS_BITS)); ++pinItr) {
            const int inst((*pinItr).GetInstance());
            
            checkCache( inst,
                            measType,
                            actualRange,
                            measMode,
                            measSamples,
                            samplesAverageCount,
                            measDelay,
                            measFieldModified );
        }
        
        // get signal per pingroup (for this instrument only)
        csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_VI1_DRIVER::GetHardwareType()));
        CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
        if (!instrument) {
            std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
            return;
        }
        try {
            utl_IPinML refPins(UTL_GetInternalPinML(st.RefPins));
            refPins.SetFilter(VI_VI1_DRIVER::GetHardwareType());
            csc::SignalID refSigrefID(UTL_DMDGetSignalID(refPins, VI_VI1_DRIVER::GetHardwareType()));
            setDiffMeasure( instrument,
                            sigrefID,
                            refSigrefID,
                            forceType,
                            measType,
                            actualRange,
                            measMode,
                            measSamples,
                            samplesAverageCount,
                            measDelay,
                            trigStatus,
                            trigStepStatus,
                            trigSyncRefLine,
                            measFieldModified );
            
            if (measFieldModified) {
                // Need to update the cache AFTER a successful write to the hw
                for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                    const int inst((*pinItr).GetInstance());
                    
                    updateCache( inst, *pinItr,
                                measType,
                                actualRange,
                                measMode,
                                measSamples,
                                samplesAverageCount,
                                measDelay,
                                measFieldModified );
                }
            }
        }
        // TBD: need to re-work on the errors
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
                                propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), st.MeasType,
                                propMgr->GetPropertyName((measType == VI_MEASURE_I) ? VI_PR_MEASURE_IRANGE : VI_PR_MEASURE_VRANGE), st.Range)
    } else {
        Region_Timer rt ("VI1_PR_MEASURE_SETUP::startMeasureDiff site loop", __FILE__, __LINE__, 0);
        // Do this if the HW cannot broadcast (Diamond for multisite/array data)
        // Don't take the data iterator constructor out of this block on Diamond,
        // otherwise it will affect the performance of the single-valued scenario
        // above.
        // use SignalID per pin per site as we do not broadcast
        
        VIMeasureTypeM1D        measTypes(pins.GetNumPins(), VIMeasureTypeM(st.MeasType));
        utl_IREnumM1DIter       measTypeItr(measTypes, pinItr);
        utl_IRFloatM1DIter      measRangeItr(st.Range, pinItr);
        utl_IREnumM1DIter       measModeItr(st.MeasMode, pinItr);
        utl_IRUnsignedM1DIter   measSamplesItr(st.Samples, pinItr);
        utl_IRFloatM1DIter      measDelayItr(st.Delay, pinItr);
        utl_IRUnsignedM1DIter   samplesAverageCountItr(samplesAverageCountM1D, pinItr);
        utl_IREnumM1DIter       trigStartStatusItr(trigStartStatuses, pinItr);
        utl_IREnumM1DIter       trigStepStatusItr(trigStepStatuses, pinItr);
        utl_IRIntM1DIter        trigStartSyncRefLineItr(trigStartSyncRefLines, pinItr);
        utl_IRIntM1DIter        trigStepSyncRefLineItr(trigStepSyncRefLines, pinItr);
        utl_IREnumM1DIter       forceTypeItr(forceTypes, pinItr);
        utl_IRFloatM1DIter      forceVRangeItr(forceVRanges, pinItr);
        utl_IRFloatM1DIter      forceIRangeItr(forceIRanges, pinItr);
        utl_IRFloatM1DIter      vClampMaxItr(vClampsMax, pinItr);
        utl_IRFloatM1DIter      vClampMinItr(vClampsMin, pinItr);
        utl_IRFloatM1DIter      iClampMaxItr(iClampsMax, pinItr);
        utl_IRFloatM1DIter      iClampMinItr(iClampsMin, pinItr);
        utl_IRFloatM1DIter      iForceItr(iForces, pinItr);
        
        CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
        if (!instrument) {
            std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
            return;
        }
        UTL_DMDSites dmd_sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
        // loop through active sites and set DMD HW sites
        for (SITE site = dmd_sites.begin(); !dmd_sites.atEnd(); site = dmd_sites.next()) {
            // iterate pins for a site
            utl_IPinML refPins(UTL_GetInternalPinML(st.RefPins));
            refPins.SetFilter(VI_VI1_DRIVER::GetHardwareType());
            refPinItr = refPins.Begin();
            for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
                const int inst((*pinItr).GetInstance());
                const VI_FORCE_TYPE     forceType((VI_FORCE_TYPE)(*forceTypeItr));
                const VI_MEASURE_TYPE   measType((VI_MEASURE_TYPE)(*measTypeItr));
                const VI_MEASURE_MODE   measMode((VI_MEASURE_MODE)(*measModeItr));
                
                const CONNECT_STATE     trigStartStatus((CONNECT_STATE) (*trigStartStatusItr));
                const CONNECT_STATE     trigStepStatus((CONNECT_STATE) (*trigStepStatusItr));
                const int               trigStartSyncRefLine(*trigStartSyncRefLineItr);
                const int               trigStepSyncRefLine(*trigStepSyncRefLineItr);
                
                const double &      measRange(*measRangeItr);
                const double &      forceRange(forceType == VI_FORCE_V ? *forceVRangeItr : *forceIRangeItr);
                const unsigned int  measSamples(*measSamplesItr);
                const unsigned int  samplesAverageCount(*samplesAverageCountItr);
                const double &      measDelay(*measDelayItr);
                double              iClampMax(*iClampMaxItr);
                double              iClampMin(*iClampMinItr);
                double              actualRange;
                
                if ( measType == VI_MEASURE_I ) { // MI
                    unsigned int const gangMultiplier(getGangMultiplier(*pinItr));
                    double const & irange(promoteMeasRange(measType, measRange / gangMultiplier));
                    actualRange = irange * gangMultiplier;
                    if (*forceTypeItr == VI_FORCE_I) { // FIMI
                        if (fabs(actualRange) > fabs(forceRange)) {
                            // gcov: unreachable code. Since there is no MI type in differential measurements
                            // Keep this code in case MI may be supported for differential measurements in the future
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                            "Current Measure range is greater than Force range",
                                            *pinItr,
                                            "Measure Range", addUnitForIValue(actualRange),
                                            "Force Range", addUnitForIValue(forceRange),
                                            __FILE__, __LINE__);
                            return;
                        }
                    } else { // FVMI
                    }
                } else { //if ( measType == VI_MEASURE_V ) // MV
                    actualRange = promoteMeasRange(measType, measRange);
                    if (*forceTypeItr == VI_FORCE_V) { // FVMV
                        if (fabs(actualRange) > fabs(forceRange)) {
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                            "Voltage Measure range is greater than Force range",
                                            *pinItr,
                                            "Measure Range", addUnitForVValue(actualRange),
                                            "Force Range", addUnitForVValue(forceRange),
                                            __FILE__, __LINE__);
                        return;
                        }
                    } else { // FIMV
                        const double vClamp(*iForceItr < 0 ? *vClampMinItr : *vClampMaxItr);
                        if (fabs(actualRange) < fabs(vClamp)) {
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                            "Voltage Measure range is less than Voltage clamp value",
                                            *pinItr,
                                            "Measure Range", addUnitForVValue(actualRange),
                                            "Clamp", addUnitForVValue(vClamp),
                                            __FILE__, __LINE__);
                            return;
                        }
                    }
                }
                
                CONNECT_STATE trigStatus(CONNECT_OFF);
                int trigSyncRefLine(INVALID_SYNCREF_LINE);
                if (trigStartStatus == CONNECT_ON) {
                    //             if (measMode != VI_MEASURE_AVERAGE) {
                    //               UTL_ReportError(
                    //                 UTL_ERR_INVALID_PARAMETER,
                    //                 "Measure mode must be VI_MEASURE_AVERAGE if the measure trigger start status is on.",
                    //                 site,
                    //                 VIMeasureModeS(measMode),
                    //                 __FILE__,
                    //                 __LINE__);
                    //               return;
                    //             }
                    trigStatus = trigStartStatus;
                    trigSyncRefLine = trigStartSyncRefLine;
                } else if (trigStepStatus == CONNECT_ON) {
                    //             if (measMode != VI_MEASURE_SAMPLES) {
                    //               UTL_ReportError(
                    //                 UTL_ERR_INVALID_PARAMETER,
                    //                 "Measure mode must be VI_MEASURE_SAMPLES if the measure trigger step status is on.",
                    //                 site,
                    //                 VIMeasureModeS(measMode),
                    //                 __FILE__,
                    //                 __LINE__);
                    //               return;
                    //             }
                    trigStatus = trigStepStatus;
                    trigSyncRefLine = trigStepSyncRefLine;
                }
                
                unsigned int        measFieldModified(0);
                
                checkCache( inst,
                            measType,
                            actualRange,
                            measMode,
                            measSamples,
                            samplesAverageCount,
                            measDelay,
                            measFieldModified );
                
                csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
                
                try {
                    csc::SignalID refSigrefID(UTL_DMDGetSignalID(*refPinItr));
                    setDiffMeasure( instrument,
                                    sigrefID,
                                    refSigrefID,
                                    forceType,
                                    measType,
                                    actualRange,
                                    measMode,
                                    measSamples,
                                    samplesAverageCount,
                                    measDelay,
                                    trigStatus,
                                    trigStepStatus,
                                    trigSyncRefLine,
                                    measFieldModified );
                    
                    if (measFieldModified)
                        updateCache( inst, *pinItr,
                                    measType,
                                    actualRange,
                                    measMode,
                                    measSamples,
                                    samplesAverageCount,
                                    measDelay,
                                    measFieldModified );
                }
                UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
                                    propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType),
                                    propMgr->GetPropertyName((measType == VI_MEASURE_I) ? VI_PR_MEASURE_IRANGE : VI_PR_MEASURE_VRANGE), FloatS(measRange))
                
                ++refPinItr;
            } // for PinItr
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
// Note: This method is similar to startMeasure
//       The differences are user will not pass the following argument
//            Range, Samples, Delay and filterFreq
/////////////////////////////////////////////////////////////////////////////


void VI1_PR_MEASURE_SETUP::startAtomicMeasureInternal( UTL_SERIALIZER_DMD_ITER &iter, CSCInstrumentType *instrument, VI_MEASURE_TYPE mtype, bool valuesFromCache )
{
    UTL::VI_FORCE_TYPE forceType = (UTL::VI_FORCE_TYPE) iter.GetOldIntValue( CRITERIA_ID_SMA_FORCE_TYPE );
    UTL::CONNECT_STATE trigStartStatus = (UTL::CONNECT_STATE) iter.GetOldIntValue( CRITERIA_ID_SMA_TRIG_START_STATUS );
    UTL::CONNECT_STATE trigStepStatus =	(UTL::CONNECT_STATE) iter.GetOldIntValue( CRITERIA_ID_SMA_TRIG_STEP_STATUS );
    const double measRange = iter.GetOldDoubleValue( CRITERIA_ID_SMA_MEAS_RANGE );
    double forceRange = iter.GetOldDoubleValue( CRITERIA_ID_SMA_FORCE_RANGE );
    const unsigned int  measSamples = iter.GetOldIntValue( CRITERIA_ID_SMA_SAMPLES );
    unsigned int samplesAverageCount = (valuesFromCache == true) ? iter.GetOldIntValue( CRITERIA_ID_SMA_SAMPLAVCOUNT ) : iter.GetNewIntValue( CRITERIA_ID_SMA_SAMPLAVCOUNT );
    const VI_MEASURE_TYPE   measType = mtype;
    const VI_MEASURE_MODE measMode = (VI_MEASURE_MODE) iter.GetNewIntValue( CRITERIA_ID_SMA_MEAS_MODE );
    unsigned int measFieldModified( 0 );
    if ( measType != (VI_MEASURE_TYPE) iter.GetOldIntValue( CRITERIA_ID_SMA_MEAS_TYPE ) )
        measFieldModified |= MEAS_TYPE_BIT | MEAS_RANGE_BIT;
    if ( measMode != (VI_MEASURE_MODE) iter.GetOldIntValue( CRITERIA_ID_SMA_MEAS_MODE_CACHE ) )
        measFieldModified |= MEAS_MODE_BIT;
    
    CONNECT_STATE trigStatus(CONNECT_OFF);
    if (trigStartStatus == CONNECT_ON) {
        trigStatus = trigStartStatus;
    } else if (trigStepStatus == CONNECT_ON) {
        trigStatus = trigStepStatus;
    }
    
    // get signal per pingroup (for this instrument only)
    csc::SignalID sigrefID    = iter.GetSignalID( VI_VI1_DRIVER::GetHardwareType() );
    try {
        setAtomicMeasure( instrument,
                          sigrefID,
                          forceType,
                          measType,
                          measRange,
                          measMode,
                          measSamples,
                          samplesAverageCount,
                          trigStatus,
                          trigStepStatus,
                          measFieldModified );
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID )
}

void VI1_PR_MEASURE_SETUP::startAtomicMeasure( const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT &st )
{
    ConnectStateM1D trigStepStatuses;
    PRMeasureTrigStatusStep->GetScalar(pins, trigStepStatuses);
    UnsignedM1D samples;
    PRMeasSamples->GetScalar(pins, samples);
    UnsignedM1D samplesAverageCounts;
    PRMeasureSamplesAverageCount->GetScalar(pins, samplesAverageCounts);
    
    setSamplesMemCfg(pins, st.MeasMode, samples, samplesAverageCounts, trigStepStatuses);
    
    for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int instance = (*pinItr).GetInstance();
        if ( st.MeasType == VI_MEASURE_V && PRforceType->GetCache( instance ) == VI_FORCE_I) { // FIMV
            double range = PRMeasVRange->GetCache( instance );
            const double vClamp((PRforceI->GetCache( instance ) < 0) ?
                PRforceVclampMin->GetCache( instance ) :
                PRforceVclampMax->GetCache( instance ));
            if (fabs(range) < fabs(vClamp)) {
                // gcov: unreachable code. Since the range is taken from the cache of PRMeasVRange which has been checked and adjusted in other procedures
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "Voltage Measure range is less than Voltage clamp value",
                                *pinItr,
                                "Measure Range", addUnitForVValue(range),
                                "Clamp", addUnitForVValue(vClamp),
                                __FILE__, __LINE__);
                return;
            }
        }
    }
    
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    UTL_SERIALIZE_CRITERIA StartMeasureCriteria(false);
    createSMCriteria( st, StartMeasureCriteria );
    
    UTL_SERIALIZER serializer ( pins, StartMeasureCriteria );
    serializer.SetInt( CRITERIA_ID_SMA_MEAS_MODE, st.MeasMode );
    UTL_SERIALIZER_DMD_ITER iter( serializer, instrument );
    for ( iter.Begin(); !iter.End(); ++iter ) {
        startAtomicMeasureInternal(iter, instrument, st.MeasType);    
    }  // for( iter.Begin(); !iter.End(); ++iter )
}

/////////////////////////////////////////////////////////////////////////////
// Note: This method is similar to startMeasure
//       The differences are user will not pass the following argument
//            Range, Samples, Delay and filterFreq
/////////////////////////////////////////////////////////////////////////////

void VI1_PR_MEASURE_SETUP::startAtomicMeasureDiff( const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT &st )
{
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    utl_IPinMLIter pinItr, refPinItr;
    VIForceTypeM1D forceTypes;
    bool isSameForceType(PRforceType->GetScalar(pins, forceTypes));
    
    ConnectStateM1D trigStartStatuses;
    bool const isSameTrigStartStatus(PRMeasureTrigStatusStart->GetScalar(pins, trigStartStatuses));
    ConnectStateM1D trigStepStatuses;
    bool const isSameTrigStepStatus(PRMeasureTrigStatusStep->GetScalar(pins, trigStepStatuses));
    StringM1D trigSyncRefs;
    bool isSameTrigSyncRef(PRMeasureTrigSyncRefStart->GetScalar(pins, trigSyncRefs));
    
    FloatM1D measVRangeM1D;
    bool isSameMeasVRange (PRMeasVRange->GetScalar( pins, measVRangeM1D ));
    
    FloatM1D measIRangeM1D;
    bool isSameMeasIRange (PRMeasIRange->GetScalar( pins, measIRangeM1D ));
    
    FloatM1D forceVRanges;
    bool const isSameForceVRange(PRforceVrange->GetScalar(pins, forceVRanges));
    FloatM1D forceIRanges;
    bool const isSameForceIRange(PRforceVrange->GetScalar(pins, forceIRanges));
    
    UnsignedM1D samples;
    bool const isSameSample(PRMeasSamples->GetScalar(pins, samples));
    UnsignedM1D samplesAverageCounts;
    bool const isSameSampleAverageCount(PRMeasureSamplesAverageCount->GetScalar(pins, samplesAverageCounts));
    
    FloatM1D forceRanges(st.MeasType == VI_MEASURE_I ? forceIRanges : forceVRanges);
    bool const isSameForceRange(st.MeasType == VI_MEASURE_I ? isSameForceIRange : isSameForceVRange);
    
    FloatM1D vClampsMax;
    bool isSameVClampMax(PRforceVclampMax->GetScalar(pins, vClampsMax));
    FloatM1D vClampsMin;
    bool isSameVClampMin(PRforceVclampMin->GetScalar(pins, vClampsMin));
    
    FloatM1D iForces;
    bool isSameIForce(PRforceI->GetScalar(pins, iForces));
    
    setSamplesMemCfg(pins, st.MeasMode, samples, samplesAverageCounts, trigStepStatuses);
    
    if (isSameForceType   &&
        isSameForceRange  &&
        isSameVClampMax   &&
        isSameVClampMin   &&
        isSameIForce      &&
        isSameTrigStartStatus  &&
        isSameTrigStepStatus  &&
        isSameTrigSyncRef &&
        isSameMeasVRange  &&
        isSameMeasIRange  &&
        isSameSample               &&
        isSameSampleAverageCount   &&
        st.MeasType.GetDataConfig() == SV_SCALAR_S &&
        st.MeasMode.GetDataConfig() == SV_SCALAR_S ) {
        // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
        
        const VI_FORCE_TYPE     forceType(forceTypes.GetScalarValue());
        const VI_MEASURE_TYPE   measType(st.MeasType.GetScalarValue());
        const VI_MEASURE_MODE   measMode(st.MeasMode.GetScalarValue());
        const CONNECT_STATE     trigStartStatus(trigStartStatuses.GetScalarValue());
        const CONNECT_STATE     trigStepStatus(trigStepStatuses.GetScalarValue());
        
        double measRange = 0.0;
        if ( measType == VI_MEASURE_I )
            measRange = measIRangeM1D.GetScalarValue();
        else
            measRange = measVRangeM1D.GetScalarValue();
        
        const double forceRange(forceRanges.GetScalarValue());
        const double actualRange(promoteMeasRange(measType, measRange));
        unsigned int measFieldModified(0);
        double iForce(iForces.GetScalarValue());
        unsigned int const  measSamples(samples.GetScalarValue());
        unsigned int const  samplesAverageCount(samplesAverageCounts.GetScalarValue());
        
        if ( measType == VI_MEASURE_I ) { // MI
            if (forceType == VI_FORCE_I) { // FIMI
                if (fabs(actualRange) > fabs(forceRange)) {
                    // gcov: unreachable code. Since there is no MI type in differential measurements
                    // Keep this code in case MI may be supported for differential measurements in the future
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Current Measure range is greater than Force range",
                                    *propMgr->GetCurrentPins(), NO_SITES,
                                    "Measure Range", addUnitForIValue(actualRange),
                                    "Force Range", addUnitForIValue(forceRange),
                                    __FILE__, __LINE__);
                    return;
                }
            } else { // FVMI
                // TODO: Check when measure range is less than Iclamps
            }
        } else { // MV
            if (forceType == VI_FORCE_V) { // FVMV
                if (fabs(actualRange) > fabs(forceRange)) {
                    // gcov: unreachable code. Since the range is taken from PRMeasVRange which has been checked and adjusted in other procedures
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Voltage Measure range is greater than Force range",
                                    *propMgr->GetCurrentPins(), NO_SITES,
                                    "Measure Range", addUnitForVValue(actualRange),
                                    "Force Range", addUnitForVValue(forceRange),
                                    __FILE__, __LINE__);
                    return;
                }
            } else { // FIMV
                const double vClamp(iForce < 0 ? vClampsMin.GetScalarValue() : vClampsMax.GetScalarValue());
                if (fabs(actualRange) < fabs(vClamp)) {
                    // gcov: unreachable code. Since the range is taken from PRMeasVRange which has been checked and adjusted in other procedures
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Voltage Measure range is less than Voltage clamp value",
                                    *propMgr->GetCurrentPins(), NO_SITES,
                                    "Measure Range", addUnitForVValue(actualRange),
                                    "Clamp", addUnitForVValue(vClamp),
                                    __FILE__, __LINE__);
                    return;
                }
            }
        }
        
        CONNECT_STATE trigStatus(CONNECT_OFF);
        if (trigStartStatus == CONNECT_ON) {
            //      if (measMode != VI_MEASURE_AVERAGE) {
            //        UTL_ReportError(
            //          UTL_ERR_INVALID_PARAMETER,
            //          "Measure mode must be VI_MEASURE_AVERAGE if the measure trigger start status is on.",
            //          NO_SITES,
            //          VIMeasureModeS(measMode),
            //          __FILE__,
            //          __LINE__);
            //        return;
            //      }
            trigStatus = trigStartStatus;
        } else if (trigStepStatus == CONNECT_ON) {
            //      if (measMode != VI_MEASURE_SAMPLES) {
            //        UTL_ReportError(
            //          UTL_ERR_INVALID_PARAMETER,
            //          "Measure mode must be VI_MEASURE_SAMPLES if the measure trigger step status is on.",
            //          NO_SITES,
            //          VIMeasureModeS(measMode),
            //          __FILE__,
            //          __LINE__);
            //        return;
            //      }
            trigStatus = trigStepStatus;
        }
        
        {
            UTL_DMDSites dmd_sites(instrument);
            for (SITE site = dmd_sites.begin(); !dmd_sites.atEnd(); site = dmd_sites.next()) {
                for (pinItr = pins.Begin(site); !pinItr.End() && (~(measFieldModified & ALL_MEAS_BITS)); ++pinItr) {
                    const int inst((*pinItr).GetInstance());
                
                    checkCache(inst,
                              measType,
                              measMode,
                              measFieldModified);
                }
            }
        }
        
        // get signal per pingroup (for this instrument only)
        csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_VI1_DRIVER::GetHardwareType()));
        try {
            utl_IPinML refPins(UTL_GetInternalPinML(st.RefPins));
            refPins.SetFilter(VI_VI1_DRIVER::GetHardwareType());
            csc::SignalID refSigrefID(UTL_DMDGetSignalID(refPins, VI_VI1_DRIVER::GetHardwareType()));
            setAtomicDiffMeasure( instrument,
                                 sigrefID,
                                 refSigrefID,
                                 forceType,
                                 measType,
                                 actualRange,
                                 measMode,
                                 measSamples,
                                 samplesAverageCount,
                                 trigStatus,
                                 trigStepStatus,
                                 measFieldModified );
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID)
        
        if (measFieldModified) {
            // Need to update the cache AFTER a successful write to the hw
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                const int inst((*pinItr).GetInstance());
                
                updateCache( inst,
                             measType,
                             measMode,
                             measFieldModified );
            }
        }
    } else {
        Region_Timer rt ("VI1_PR_MEASURE_SETUP::startAtomicMeasureDiff site loop", __FILE__, __LINE__, 0);
        // Do this if the HW cannot broadcast (Diamond for multisite/array data)
        // Don't take the data iterator constructor out of this block on Diamond,
        // otherwise it will affect the performance of the single-valued scenario
        // above.
        // use SignalID per pin per site as we do not broadcast
        
        utl_IREnumM1DIter       trigStartStatusItr(trigStartStatuses, pinItr);
        utl_IREnumM1DIter       trigStepStatusItr(trigStepStatuses, pinItr);
        utl_IRFloatM1DIter      measIRangeItr(measIRangeM1D, pinItr);
        utl_IRFloatM1DIter      measVRangeItr(measVRangeM1D, pinItr);
        utl_IREnumM1DIter       measModeItr(st.MeasMode, pinItr);
        utl_IREnumM1DIter       forceTypeItr(forceTypes, pinItr);
        utl_IRFloatM1DIter      forceVRangeItr( forceVRanges , pinItr);
        utl_IRFloatM1DIter      forceIRangeItr( forceIRanges , pinItr);
        utl_IRFloatM1DIter      vClampMaxItr(vClampsMax, pinItr);
        utl_IRFloatM1DIter      vClampMinItr(vClampsMin, pinItr);
        utl_IRFloatM1DIter      iForceItr(iForces, pinItr);
        utl_IRUnsignedM1DIter   measSamplesItr(samples, pinItr);
        utl_IRUnsignedM1DIter   samplesAverageCountItr(samplesAverageCounts, pinItr);
        
        UTL_DMDSites dmd_sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
        // loop through active sites and set DMD HW sites
        for (SITE site = dmd_sites.begin(); !dmd_sites.atEnd(); site = dmd_sites.next()) {
            // iterate pins for a site
            for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
                const int inst((*pinItr).GetInstance());
                const CONNECT_STATE     trigStartStatus((CONNECT_STATE) (*trigStartStatusItr));
                const CONNECT_STATE     trigStepStatus((CONNECT_STATE) (*trigStepStatusItr));
                const VI_FORCE_TYPE     forceType((VI_FORCE_TYPE)(*forceTypeItr));
                const VI_MEASURE_TYPE   measType(st.MeasType);
                const VI_MEASURE_MODE   measMode((VI_MEASURE_MODE)(*measModeItr));
                double              measRange = 0.0;
                if ( measType == VI_MEASURE_I )
                    measRange = *measIRangeItr;
                else
                    measRange = *measVRangeItr;
                
                const double &      forceRange(forceType == VI_FORCE_V ? *forceVRangeItr : *forceIRangeItr);
                const double &      actualRange(promoteMeasRange(measType, measRange));
                unsigned int const  measSamples(*measSamplesItr);
                unsigned int const  samplesAverageCount(*samplesAverageCountItr);
                unsigned int        measFieldModified(0);
                
                if ( measType == VI_MEASURE_I ) { // MI
                    if (*forceTypeItr == VI_FORCE_I) { // FIMI
                        if (fabs(actualRange) > fabs(forceRange)) {
                            // gcov: unreachable code. Since there is no MI type in differential measurements
                            // Keep this code in case MI may be supported for differential measurements in the future
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                            "Current Measure range is greater than Force range",
                                            *pinItr,
                                            "Measure Range", addUnitForIValue(actualRange),
                                            "Force Range", addUnitForIValue(forceRange),
                                            __FILE__, __LINE__);
                            return;
                        }
                    } else { // FVMI
                        // TODO: Check if measure range is less than Iclamps
                    }
                } else { //if ( measType == VI_MEASURE_V ) // MV
                    if (*forceTypeItr == VI_FORCE_V) { // FVMV
                        if (fabs(actualRange) > fabs(forceRange)) {
                            // gcov: unreachable code. Since the range is taken from PRMeasVRange which has been checked and adjusted in other procedures
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                            "Voltage Measure range is greater than Force range",
                                            *pinItr,
                                            "Measure Range", addUnitForVValue(actualRange),
                                            "Force Range", addUnitForVValue(forceRange),
                                            __FILE__, __LINE__);
                            return;
                        }
                    } else { // FIMV
                        const double vClamp = *iForceItr < 0 ? *vClampMinItr : *vClampMaxItr;
                        if (fabs(actualRange) < fabs(vClamp)) {
                            // gcov: unreachable code. Since the range is taken from PRMeasVRange which has been checked and adjusted in other procedures
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                            "Voltage Measure range is less than Voltage clamp value",
                                            *pinItr,
                                            "Measure Range", addUnitForVValue(actualRange),
                                            "Clamp", addUnitForVValue(vClamp),
                                            __FILE__, __LINE__);
                            return;
                        }
                    }
                }
                
                CONNECT_STATE trigStatus(CONNECT_OFF);
                if (trigStartStatus == CONNECT_ON) {
                    //                if (measMode != VI_MEASURE_AVERAGE) {
                    //                    UTL_ReportError(
                    //                            UTL_ERR_INVALID_PARAMETER,
                    //                            "Measure mode must be VI_MEASURE_AVERAGE if the measure trigger start status is on.",
                    //                            site,
                    //                            VIMeasureModeS(measMode),
                    //                            __FILE__,
                    //                            __LINE__);
                    //                    return;
                    //                }
                    trigStatus = trigStartStatus;
                } else if (trigStepStatus == CONNECT_ON) {
                    //                if (measMode != VI_MEASURE_SAMPLES) {
                    //                    UTL_ReportError(
                    //                            UTL_ERR_INVALID_PARAMETER,
                    //                            "Measure mode must be VI_MEASURE_SAMPLES if the measure trigger step status is on.",
                    //                            site,
                    //                            VIMeasureModeS(measMode),
                    //                            __FILE__,
                    //                            __LINE__);
                    //                    return;
                    //                }
                    trigStatus = trigStepStatus;
                }
                
                checkCache(inst,
                          measType,
                          measMode,
                          measFieldModified);
                
                csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
                try {
                    csc::SignalID refSigrefID(UTL_DMDGetSignalID(*refPinItr));
                    setAtomicDiffMeasure( instrument,
                                          sigrefID,
                                          refSigrefID,
                                          forceType,
                                          measType,
                                          actualRange,
                                          measMode,
                                          measSamples,
                                          samplesAverageCount,
                                          trigStatus,
                                          trigStepStatus,
                                          measFieldModified );
                    
                    if (measFieldModified)
                        updateCache( inst,
                                    measType,
                                    measMode,
                                    measFieldModified );
                  }
                  UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
                          propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType),
                          propMgr->GetPropertyName((measType == VI_MEASURE_I) ? VI_PR_MEASURE_IRANGE : VI_PR_MEASURE_VRANGE), FloatS(measRange))
            }
        }
    }
}

void VI1_PR_MEASURE_SETUP::measureAvgSamples( const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT &st )
{
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    // MEASURE_SERIAL, MEASURE_PARALLEL
    // PRMeasMethod
	UnsignedM1D samples;
	PRMeasSamples->GetScalar(pins, samples);
	UnsignedM1D samplesAverageCounts;
	PRMeasureSamplesAverageCount->GetScalar(pins, samplesAverageCounts);
	ConnectStateM1D trigStepStatuses;
	PRMeasureTrigStatusStep->GetScalar(pins, trigStepStatuses);

	UTL::VI_MEASURE_MODE measMode;
    if ( st.Task == UTL_VI_MEASURE_VAVERAGE_TASK || st.Task == UTL_VI_MEASURE_IAVERAGE_TASK )
		measMode = VI_MEASURE_AVERAGE;
	else
		measMode = VI_MEASURE_SAMPLES;

	VIMeasureModeM1D measModes(pins.GetNumPins(), measMode);

	setSamplesMemCfg(pins, measModes, samples, samplesAverageCounts, trigStepStatuses);

	UTL_SERIALIZE_CRITERIA MeasAvSamplesCriteria(false);
	createSMCriteria( st, MeasAvSamplesCriteria );

	UTL::VI_MEASURE_TYPE measType;
    if ( st.Task == UTL_VI_MEASURE_VAVERAGE_TASK || st.Task == UTL_VI_MEASURE_VSAMPLES_TASK )
		measType = UTL::VI_MEASURE_V;
	else
		measType = UTL::VI_MEASURE_I;

	UTL_SERIALIZER serializer ( pins, MeasAvSamplesCriteria );
	UTL_SERIALIZER_DMD_ITER iter( serializer, instrument );
    for ( iter.Begin(); !iter.End(); ++iter ) {
        UTL::VI_FORCE_TYPE forceType = (UTL::VI_FORCE_TYPE) iter.GetOldIntValue( CRITERIA_ID_MAS_FORCE_TYPE );
		MEASURE_METHOD measMethod(PRMeasMethod->GetCache());
		double measRange = iter.GetOldDoubleValue( CRITERIA_ID_MAS_MEAS_RANGE );
		unsigned int measSamples = iter.GetOldIntValue( CRITERIA_ID_MAS_SAMPLES );
		unsigned int samplesAverageCount = iter.GetOldIntValue( CRITERIA_ID_MAS_SAMPLAVCOUNT );
		double measDelay = iter.GetOldDoubleValue( CRITERIA_ID_MAS_DELAY );
		double forceRange = iter.GetOldDoubleValue( CRITERIA_ID_MAS_FORCE_RANGE );
		double iClampMax = iter.GetOldDoubleValue( CRITERIA_ID_MAS_ICLAMP_MAX );
		double iClampMin = iter.GetOldDoubleValue( CRITERIA_ID_MAS_ICLAMP_MIN );
        unsigned int measFieldModified(0);

        if ( measMethod == MEASURE_PARALLEL ) {
            // get signal per pingroup (for this instrument only)
            csc::SignalID sigrefID    = iter.GetSignalID( VI_VI1_DRIVER::GetHardwareType() );
            
            try {
                setMeasure( instrument,
                            sigrefID,
                            forceType,
                            iClampMax,
                            iClampMin,
                            measType,
                            measRange,
                            measMode,
                            measSamples,
                            samplesAverageCount,
                            measDelay,
                            CONNECT_OFF, // trigStartStatus Support CPU trigger only
                            CONNECT_OFF, // trigStepStatus Support CPU trigger only
                            INVALID_SYNCREF_LINE, // trigSyncRefLine  Support CPU trigger only
                            measFieldModified );
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
                            propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType),
                            propMgr->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
            } else if ( measMethod == MEASURE_SERIAL ) {
                UTL_DMDSites dmd_sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
                // loop through active sites and set DMD HW sites
                
                for (SITE site = dmd_sites.begin(); !dmd_sites.atEnd(); site = dmd_sites.next()) {
                    // iterate pins for a site
                    utl_IPinML ipins(iter.GetIPinML());
                    for (utl_IPinMLIter pinItr(ipins.Begin(site)); !pinItr.End(); ++pinItr) {
                        int const inst((*pinItr).GetInstance());
                        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
                        // int pgid(pinItr->GetPgid());
                        // utl_PinM pin(utl_PinM::GetInternal(UTL_GetPinMFromPgid(pgid)));
                        // std::cout << "   Pin : " << pinItr->GetPinName() 
                        //          << ", Site " << pinItr->GetSite()
                        //          << ", " << pin.GetChannelName(pinItr->GetSite())
                        //          << std::endl;
                        try {
                            setMeasure( instrument,
                                        sigrefID,
                                        forceType,
                                        iClampMax,
                                        iClampMin,
                                        measType,
                                        measRange,
                                        measMode,
                                        measSamples,
                                        samplesAverageCount,
                                        measDelay,
                                        CONNECT_OFF, // trigStartStatus Support CPU trigger only
                                        CONNECT_OFF, // trigStepStatus Support CPU trigger only
                                        INVALID_SYNCREF_LINE, // trigSyncRefLine Support CPU trigger only
                                        measFieldModified );
                        }
                        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
                                        propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType),
                                        propMgr->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
                    } // pinItr
                } // site
            } // MEASURE_SERIAL
    }  // for( iter.Begin(); !iter.End(); ++iter )
}

void VI1_PR_MEASURE_SETUP::measureAvgSamplesDiff( const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT &st )
{
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    // MEASURE_SERIAL, MEASURE_PARALLEL
    //    PRMeasMethod
    utl_IPinMLIter pinItr, refPinItr;
    bool isMeasAvg(
                    (st.Task == UTL_VI_MEASURE_VAVERAGE_TASK ||
                    st.Task == UTL_VI_MEASURE_IAVERAGE_TASK ||
                    st.Task == UTL_VI_MEASURE_VDIFF_AVERAGE_TASK) ? true : false);
    bool isCurrent(
                    (st.Task == UTL_VI_MEASURE_IAVERAGE_TASK ||
                    st.Task == UTL_VI_MEASURE_ISAMPLES_TASK) ? true : false);
    VIForceTypeM1D forceTypes;
    const bool isSameForceType(PRforceType->GetScalar(pins, forceTypes));
    ConnectStateM1D trigStepStatuses;
    bool const isSameTrigStepStatus(PRMeasureTrigStatusStep->GetScalar(pins, trigStepStatuses));
    ConnectStateM1D trigStatuses;
    bool const isSameTrigStatus(PRMeasureTrigStatusStart->GetScalar(pins, trigStatuses));
    IntM1D trigSyncRefLines;
    bool const isSameTrigSyncRefLines(PRMeasureTrigSyncRefLineStart->GetScalar(pins, trigSyncRefLines));
    
    VIMeasureTypeM1D measTypes;
    const bool isSameMeasType(PRMeasType->GetScalar(pins, measTypes));
    VIMeasureModeM1D measModes;
    const bool isSameMeasMode(PRMeasMode->GetScalar(pins, measModes));
    MEASURE_METHOD measMethod(PRMeasMethod->GetCache());
    bool isSameMeasMethod = true;
    FloatM1D vRanges;
    const bool isSameVRange(PRMeasVdiffRange->GetScalar(pins, vRanges));
    FloatM1D iRanges;
    const bool isSameIRange(PRMeasIRange->GetScalar(pins, iRanges));
    UnsignedM1D samples;
    const bool isSameSample(PRMeasSamples->GetScalar(pins, samples));
    UnsignedM1D samplesAverageCounts;
    bool const isSameSampleAverageCount(PRMeasureSamplesAverageCount->GetScalar(pins, samplesAverageCounts));
    VIFilterTypeM1D filterTypeM1D;
    bool isSameFilterType( PRMeasFilterType->GetScalar(pins, filterTypeM1D) );
    FloatM1D delaysM1D;
    const bool isSameDelay(PRMeasDelay->GetScalar(pins, delaysM1D));
    FloatM1D filterFreqM1D;
    const bool isSameFilterFreq( PRMeasFilterFreq->GetScalar(pins, filterFreqM1D ));
    FloatM1D forceVRanges;
    bool const isSameForceVRange(PRforceVrange->GetScalar(pins, forceVRanges));
    FloatM1D forceIRanges;
    bool const isSameForceIRange(PRforceIrange->GetScalar(pins, forceIRanges));
    FloatM1D forceRanges(st.MeasType == VI_MEASURE_I ? forceIRanges : forceVRanges);
    bool const isSameForceRange(st.MeasType == VI_MEASURE_I ? isSameForceIRange : isSameForceVRange);
    FloatM1D iClampsMax;
    bool isSameIClampMax(PRforceIclampMax->GetScalar(pins, iClampsMax));
    FloatM1D iClampsMin;
    bool isSameIClampMin(PRforceIclampMin->GetScalar(pins, iClampsMin));
    
    UTL::VI_MEASURE_MODE newMeasMode;
    if ( st.Task == UTL_VI_MEASURE_VAVERAGE_TASK || st.Task == UTL_VI_MEASURE_IAVERAGE_TASK )
        newMeasMode = VI_MEASURE_AVERAGE;
    else
        newMeasMode = VI_MEASURE_SAMPLES;
    
    VIMeasureModeM1D newMeasModes(pins.GetNumPins(), newMeasMode);
    
    setSamplesMemCfg(pins, newMeasModes, samples, samplesAverageCounts, trigStepStatuses);
    
    if (isSameForceType        &&
        isSameTrigStatus       &&
        isSameTrigStepStatus   &&
        isSameTrigSyncRefLines &&
        isSameMeasType         &&
        isSameMeasMode         &&
        isSameMeasMethod       &&
        isSameVRange           &&
        isSameIRange           &&
        isSameIClampMax        &&
        isSameIClampMin        &&
        isSameSample           &&
        isSameSampleAverageCount &&
        isSameFilterType       &&
        isSameDelay            &&
        isSameFilterFreq      &&
        isSameForceRange) {
        // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
        VI_FORCE_TYPE       forceType(forceTypes.GetScalarValue());
        VI_MEASURE_TYPE     measType(measTypes.GetScalarValue());
        VI_MEASURE_MODE     measMode(measModes.GetScalarValue());
        CONNECT_STATE       trigStatus(trigStatuses.GetScalarValue());
        CONNECT_STATE       trigStepStatus(trigStepStatuses.GetScalarValue());
        const int           trigSyncRefLine(trigSyncRefLines.GetScalarValue());
        const unsigned int  measSamples(samples.GetScalarValue());
        unsigned int const  samplesAverageCount(samplesAverageCounts.GetScalarValue());
        
        unsigned int measFieldModified(0);
        if (!isCurrent) {
            // If measure type is not voltage, we need set the force/measure mode to have voltage measure type
            if (measType != VI_MEASURE_VDIFF) {
                measType = VI_MEASURE_VDIFF; // switch measure type to match with vrange
                measFieldModified |= MEAS_TYPE_BIT | MEAS_RANGE_BIT;
            }
        } else {
            // If measure type is not current, we need set the force/measure mode to have current measure type
            if (measType != VI_MEASURE_I) {
                measType = VI_MEASURE_I; // switch measure type to match with irange
                measFieldModified |= MEAS_TYPE_BIT | MEAS_RANGE_BIT;
            }
        }
        
        const double measDelay(delaysM1D.GetScalarValue());
        const double filterFreq(filterFreqM1D.GetScalarValue());
        const double actualRange((measType == VI_MEASURE_I) ? iRanges.GetScalarValue() : vRanges.GetScalarValue());
        const double forceRange(forceRanges.GetScalarValue());
        double iClampMax(iClampsMax.GetScalarValue());
        double iClampMin(iClampsMin.GetScalarValue());
        
        VIFilterTypeS filterTypeS (filterTypeM1D.GetScalarValue());
        
        // Make sure measMode matches with task
        if (isMeasAvg) {
            if (measMode != VI_MEASURE_AVERAGE) {
                measMode = VI_MEASURE_AVERAGE;
                measFieldModified |= MEAS_MODE_BIT;
            }
        } else {
            if (measMode != VI_MEASURE_SAMPLES) {
                measMode = VI_MEASURE_SAMPLES;
                measFieldModified |= MEAS_MODE_BIT;
            }
        }
        // Support CPU trigger. So need to disconnect the external trigger
        if (trigStatus != CONNECT_OFF)
            trigStatus = CONNECT_OFF;
        
        if (measMethod == MEASURE_PARALLEL) {
            // get signal per pingroup (for this instrument only)
            csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_VI1_DRIVER::GetHardwareType()));
            try {
                utl_IPinML refPins(UTL_GetInternalPinML(st.RefPins));
                refPins.SetFilter(VI_VI1_DRIVER::GetHardwareType());
                csc::SignalID refSigrefID(UTL_DMDGetSignalID(refPins, VI_VI1_DRIVER::GetHardwareType()));
                setDiffMeasure( instrument,
                              sigrefID,
                              refSigrefID,
                              forceType,
                              measType,
                              actualRange,
                              measMode,
                              measSamples,
                              samplesAverageCount,
                              measDelay,
                              trigStatus,
                              trigStepStatus,
                              trigSyncRefLine,
                              measFieldModified );
                
                if (measFieldModified) {
                    // Need to update the cache AFTER a successful write to the hw
                    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                        int inst = (*pinItr).GetInstance();
                        
                        updateCache( inst,
                        measType,
                        measMode,
                        measFieldModified );
                    }
                }
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
            propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType),
            propMgr->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
        } else if (measMethod == MEASURE_SERIAL) {
            UTL_DMDSites dmd_sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
            // loop through active sites and set DMD HW sites
            utl_IPinML refPins(UTL_GetInternalPinML(st.RefPins));
            refPins.SetFilter(VI_VI1_DRIVER::GetHardwareType());
            
            for (SITE site = dmd_sites.begin(); !dmd_sites.atEnd(); site = dmd_sites.next()) {
                refPinItr = refPins.Begin();
                for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
                    int const inst((*pinItr).GetInstance());
                    csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
                    try {
                        csc::SignalID refSigrefID(UTL_DMDGetSignalID(*refPinItr));
                        setDiffMeasure( instrument,
                                         sigrefID,
                                         refSigrefID,
                                         forceType,
                                         measType,
                                         actualRange,
                                         measMode,
                                         measSamples,
                                         samplesAverageCount,
                                         measDelay,
                                         trigStatus,
                                         trigStepStatus,
                                         trigSyncRefLine,
                                         measFieldModified );
                    }
                    UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
                                        propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType),
                                        propMgr->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
                    
                    ++refPinItr;
                    
                    if (measFieldModified) {
                        updateCache( inst,
                                 measType,
                                 measMode,
                                 measFieldModified );
                    }
                }  // pinItr
            }
        } // MEASURE_SERIAL
    } else {
        Region_Timer rt ("VI1_PR_MEASURE_SETUP::measureAvgSamplesDiff site loop", __FILE__, __LINE__, 0);
        // Do this if the HW cannot broadcast (Diamond for multisite/array data)
        // Don't take the data iterator constructor out of this block on Diamond,
        // otherwise it will affect the performance of the single-valued scenario
        // above.
        // use SignalID per pin per site as we do not broadcast
        
        utl_IREnumM1DIter       forceTypeItr(forceTypes, pinItr);
        utl_IREnumM1DIter       trigStatusItr(trigStatuses, pinItr);
        utl_IREnumM1DIter       trigStepStatusItr(trigStepStatuses, pinItr);
        utl_IRIntM1DIter        trigSyncRefLineItr(trigSyncRefLines, pinItr);
        utl_IREnumM1DIter       measTypeItr(measTypes,   pinItr);
        utl_IREnumM1DIter       measModeItr(measModes,   pinItr);
        utl_IRFloatM1DIter      measVRangeItr(vRanges,   pinItr);
        utl_IRFloatM1DIter      measIRangeItr(iRanges,   pinItr);
        utl_IRUnsignedM1DIter   measSamplesItr(samples,  pinItr);
        utl_IRUnsignedM1DIter   samplesAverageCountItr(samplesAverageCounts, pinItr);
        utl_IRFloatM1DIter      measDelayItr(delaysM1D, pinItr);
        utl_IREnumM1DIter       filterTypeItr(filterTypeM1D, pinItr);
        utl_IRFloatM1DIter      filterFreqItr(filterFreqM1D, pinItr);
        utl_IRFloatM1DIter      forceVRangeItr(forceVRanges, pinItr);
        utl_IRFloatM1DIter      forceIRangeItr(forceIRanges, pinItr);
        utl_IRFloatM1DIter      iClampMaxItr(iClampsMax, pinItr);
        utl_IRFloatM1DIter      iClampMinItr(iClampsMin, pinItr);
        
        UTL_DMDSites dmd_sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
        // loop through active sites and set DMD HW sites
        for (SITE site = dmd_sites.begin(); !dmd_sites.atEnd(); site = dmd_sites.next()) {
            // iterate pins for a site
            utl_IPinML refPins(UTL_GetInternalPinML(st.RefPins));
            refPins.SetFilter(VI_VI1_DRIVER::GetHardwareType());
            refPinItr = refPins.Begin();
            
            for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
                const int           inst((*pinItr).GetInstance());
                VI_FORCE_TYPE       forceType((VI_FORCE_TYPE)  (*forceTypeItr));
                VI_MEASURE_TYPE     measType((VI_MEASURE_TYPE) (*measTypeItr));
                VI_MEASURE_MODE     measMode((VI_MEASURE_MODE) (*measModeItr));
                VIFilterTypeS       filterTypeS((VIFilterTypeS)(*filterTypeItr));
                CONNECT_STATE       trigStatus((CONNECT_STATE) (*trigStatusItr));
                CONNECT_STATE       trigStepStatus((CONNECT_STATE) (*trigStepStatusItr));
                const int           trigSyncRefLine((int) (*trigSyncRefLineItr));
                const double  &     forceRange((forceType == VI_FORCE_V) ? (*forceVRangeItr) : (*forceIRangeItr));
                const double  &     measRange((measType == VI_MEASURE_I) ? (*measIRangeItr) : (*measVRangeItr));
                unsigned int const  measSamples(*measSamplesItr);
                unsigned int const  samplesAverageCount(*samplesAverageCountItr);
                const double &      measDelay(*measDelayItr);
                double              filterFreq(*filterFreqItr);
                unsigned int        measFieldModified(0);
                double iClampMax(*iClampMaxItr);
                double iClampMin(*iClampMinItr);
                
                if (!isCurrent) {
                    // If measure type is not voltage, we need set the force/measure mode to have voltage measure type
                    if (measType != VI_MEASURE_VDIFF) {
                        measType = VI_MEASURE_VDIFF; // switch measure type to match with vrange
                        measFieldModified |= MEAS_TYPE_BIT | MEAS_RANGE_BIT;
                    }
                } else {
                    // If measure type is not current, we need set the force/measure mode to have current measure type
                    if (measType != VI_MEASURE_I) {
                        measType = VI_MEASURE_I; // switch measure type to match with irange
                        measFieldModified |= MEAS_TYPE_BIT | MEAS_RANGE_BIT;
                    }
                }
                double const & actualRange((measType == VI_MEASURE_I) ? *measIRangeItr : *measVRangeItr);
                // Make sure the measMode matches with the task
                if (isMeasAvg) {
                    if (measMode != VI_MEASURE_AVERAGE) {
                        measMode = VI_MEASURE_AVERAGE;
                        measFieldModified |= MEAS_MODE_BIT;
                    }
                } else {
                    if (measMode != VI_MEASURE_SAMPLES) {
                        measMode = VI_MEASURE_SAMPLES;
                        measFieldModified |= MEAS_MODE_BIT;
                    }
                }
                // Support CPU trigger only. So disconnect the external trigger
                //if (trigStatus != CONNECT_OFF)
                //  trigStatus = CONNECT_OFF;
                
                double filterFreqVal = 0.0;
                if ( filterTypeS == UTL::VI_FILTER_BYPASS ) {
                    filterFreqVal= VIS16_NO_FILTER;
                } else if ( filterTypeS == UTL::VI_FILTER_LOW_PASS ) {
                    filterFreqVal = VIS16_SLOW_FILTER;
                } else {
                    filterFreqVal = filterFreq;
                }
                
                csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
                try {
                    instrument->setMeasFilter( sigrefID, filterFreqVal );
                    csc::SignalID refSigrefID(UTL_DMDGetSignalID(*refPinItr));
                    
                    setDiffMeasure( instrument,
                                  sigrefID,
                                  refSigrefID,
                                  forceType,
                                  measType,
                                  actualRange,
                                  measMode,
                                  measSamples,
                                  samplesAverageCount,
                                  measDelay,
                                  trigStatus,
                                  trigStepStatus,
                                  trigSyncRefLine,
                                  measFieldModified );
                    
                    if (measFieldModified)
                        updateCache( inst,
                                  measType,
                                  measMode,
                                  measFieldModified);
                }
                UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
                                propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType),
                                propMgr->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
                
                ++refPinItr;
            }
        }
    }
}

void VI1_PR_MEASURE_SETUP::SetMeasureVRangeInternal(UTL_SERIALIZER_DMD_ITER &iter, CSCInstrumentType *instrument)
{
    UTL::VI_FORCE_TYPE forceType = (UTL::VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_SMR_FORCE_TYPE);
    double measRange = iter.GetNewDoubleValue(CRITERIA_ID_SMR_MEAS_RANGE);
    bool isMeasTypeChanged = (UTL::VI_MEASURE_V != (UTL::VI_MEASURE_TYPE) iter.GetOldIntValue(CRITERIA_ID_SMR_MEAS_TYPE));
    if (!isMeasTypeChanged && (measRange == iter.GetOldDoubleValue(CRITERIA_ID_SMR_MEAS_RANGE_CACHE)))
        return;

    csc::SignalID sigrefID = iter.GetSignalID(VI_VI1_DRIVER::GetHardwareType());
    try {
        if (isMeasTypeChanged) {
            CSC::DMD::CSCMeasMode vi1MeasMode = getVI1MeasMode(UTL::VI_MEASURE_V);
            instrument->setMeasMode(sigrefID, vi1MeasMode);
        }

        if (forceType == VI_FORCE_I) {
            const double vClamp(iter.GetOldDoubleValue(CRITERIA_ID_SMR_FORCE_I) < 0 ? iter.GetOldDoubleValue(CRITERIA_ID_SMR_CLAMP_VMIN) : iter.GetOldDoubleValue(CRITERIA_ID_SMR_CLAMP_VMAX));
            double hwVoltage = 0.0;
            instrument->getVForce(sigrefID, hwVoltage);
            if (fabs(measRange) >= fabs(vClamp) && fabs(measRange) > fabs(hwVoltage)) {
                instrument->setVForce(sigrefID, measRange, hwVoltage);

                if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS) {
                    utl_IPinML ipins(iter.GetIPinML());
                    for (utl_IPinMLIter piter(ipins.Begin()); !piter.End(); ++piter) {
                        int inst = (*piter).GetInstance();
                        PRforceVrange->SetCache(inst, PRforceI->GetCache(inst) < 0 ? -fabs(measRange) : fabs(measRange));
                    }
                } else {
                    int inst = iter.GetPinSRec().GetInstance();
                    PRforceVrange->SetCache(inst, PRforceI->GetCache(inst) < 0 ? -fabs(measRange) : fabs(measRange));
                }
            }
        } 
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID)
}
void VI1_PR_MEASURE_SETUP::setMeasureVRange( const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT &st )
{
    // Correct MeasureRange value before processing it through serializer
    utl_IPinMLIter pinItr;
    FloatM1D actualRanges(st.Range);
    utl_IRWFloatM1DIter rangeItr(actualRanges, pinItr);

    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int instance = (*pinItr).GetInstance();
        double measRange = (*rangeItr);
        unsigned int const gangMultiplier(getGangMultiplier(*pinItr));

        //determine and cache the actual differential measurement range value,
        //which will be used in MeasureVdiffAverage and MeasureVdiffSamples API's
        PRMeasVdiffRange->SetCache (instance, promoteMeasRange(VI_MEASURE_VDIFF, measRange));

        // Trim the range if it exceeds 100mA @ 60V and we are called from an MCL:
        if (st.IsCalledFromMclExecutive && PRforceType->GetCache(instance) == VI_FORCE_I &&
                fabs(PRforceIrange->GetCache(instance)) / gangMultiplier > VI1_MAX_CURRENT_60V && fabs(measRange) > VI1_MAX_VOLTAGE_300mA)
            measRange = VI1_MAX_VOLTAGE_300mA;
        
        (*rangeItr) = promoteMeasRange(UTL::VI_MEASURE_V, measRange);
    
        if (PRforceType->GetCache(instance) == VI_FORCE_V // FVMV
            || fabs(PRforceI->GetCache(instance) < 0 ? PRforceVclampMin->GetCache(instance) : PRforceVclampMax->GetCache(instance)) > fabs(*rangeItr))
            (*rangeItr) = fabs(PRforceVrange->GetCache(instance)); // measure V range equal force V range
    } // for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)

    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    UTL_SERIALIZE_CRITERIA MsRCriteria;
    MsRCriteria.AddInt(CRITERIA_ID_SMR_FORCE_TYPE, UTL_CRITERION_SCALAR, PRforceType);
    MsRCriteria.AddInt(CRITERIA_ID_SMR_MEAS_TYPE_CACHE, UTL_CRITERION_SCALAR, PRMeasType);
    MsRCriteria.AddInt(CRITERIA_ID_SMR_MEAS_TYPE, UTL_CRITERION_CONSTANT, PRMeasType, VI_MEASURE_V);
    MsRCriteria.AddDouble(CRITERIA_ID_SMR_MEAS_RANGE, UTL_CRITERION_SCALAR, PRMeasVRange);
    MsRCriteria.AddDouble(CRITERIA_ID_SMR_MEAS_RANGE_CACHE, UTL_CRITERION_SCALAR, PRMeasVRange);
    MsRCriteria.AddDouble(CRITERIA_ID_SMR_CLAMP_VMAX, UTL_CRITERION_SCALAR, PRforceVclampMax);
    MsRCriteria.AddDouble(CRITERIA_ID_SMR_CLAMP_VMIN, UTL_CRITERION_SCALAR, PRforceVclampMin);
    MsRCriteria.AddDouble(CRITERIA_ID_SMR_CLAMP_IMAX, UTL_CRITERION_SCALAR, PRforceIclampMax);
    MsRCriteria.AddDouble(CRITERIA_ID_SMR_CLAMP_IMIN, UTL_CRITERION_SCALAR, PRforceIclampMin);
    MsRCriteria.AddDouble(CRITERIA_ID_SMR_FORCE_I, UTL_CRITERION_SCALAR, PRforceI);

    UTL_SERIALIZER serializer(pins, MsRCriteria);
    serializer.SetDouble(CRITERIA_ID_SMR_MEAS_RANGE, actualRanges);
    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
    for (iter.Begin(); !iter.End(); ++iter) {
        SetMeasureVRangeInternal(iter, instrument);
    } //  for( iter.Begin(); !iter.End(); ++iter )
}

void VI1_PR_MEASURE_SETUP::SetMeasureIRangeInternal(UTL_SERIALIZER_DMD_ITER &iter, CSCInstrumentType *instrument, bool & needToWait)
{
    UTL::VI_FORCE_TYPE forceType = (UTL::VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_SMR_FORCE_TYPE);
    double measRange = iter.GetNewDoubleValue(CRITERIA_ID_SMR_MEAS_RANGE);
    bool isMeasTypeChanged = (UTL::VI_MEASURE_I != (UTL::VI_MEASURE_TYPE) iter.GetOldIntValue(CRITERIA_ID_SMR_MEAS_TYPE));
    if (!isMeasTypeChanged && (measRange == iter.GetOldDoubleValue(CRITERIA_ID_SMR_MEAS_RANGE_CACHE)))
        return;

    csc::SignalID sigrefID = iter.GetSignalID(VI_VI1_DRIVER::GetHardwareType());
    try {
        if (isMeasTypeChanged) {
            CSC::DMD::CSCMeasMode vi1MeasMode = getVI1MeasMode(UTL::VI_MEASURE_I);
                instrument->setMeasMode(sigrefID, vi1MeasMode);
        }

        if (forceType == VI_FORCE_V) {
            double iClampMax(iter.GetOldDoubleValue(CRITERIA_ID_SMR_CLAMP_IMAX));
            double iClampMin(iter.GetOldDoubleValue(CRITERIA_ID_SMR_CLAMP_IMIN));
            if (fabs(measRange) < fabs(iClampMax))
                iClampMax = fabs(measRange);

            if (fabs(measRange) < fabs(iClampMin))
                iClampMin = -fabs(measRange);

            double delay(instrument->setIClampNoWait(sigrefID, measRange, iClampMax, iClampMin));
            if (delay > 0.0) {
                // to improve test time, need to queue this delay in the system delay
		DelayManager->QueueSystemDelay(delay);
		needToWait = true;
            }
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID)

}
void VI1_PR_MEASURE_SETUP::setMeasureIRange( const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT &st )
{
    // Correct MeasureRange value before processing it through serializer
    utl_IPinMLIter pinItr;
    FloatM1D actualRanges(st.Range);
    utl_IRWFloatM1DIter rangeItr(actualRanges, pinItr);

    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int instance = (*pinItr).GetInstance();
        double measRange = (*rangeItr);
        unsigned int const gangMultiplier(getGangMultiplier(*pinItr));

        // Trim the range if it exceeds 100mA @ 60V and we are called from an MCL:
        if (st.IsCalledFromMclExecutive && PRforceType->GetCache(instance) == VI_FORCE_V &&
                 fabs(PRforceVrange->GetCache(instance)) > VI1_MAX_VOLTAGE_300mA && fabs(measRange / gangMultiplier) > VI1_MAX_CURRENT_60V)
            measRange = VI1_MAX_CURRENT_60V * gangMultiplier;
        
        (*rangeItr) = promoteMeasRange(UTL::VI_MEASURE_I, measRange / gangMultiplier) * gangMultiplier;
        if (PRforceType->GetCache(instance) == VI_FORCE_V) { // FVMI
            PRforceIrange->SetCache(instance, PRforceV->GetCache(instance) < 0 ? -(*rangeItr) : *rangeItr);
        }
    } // for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)

    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    UTL_SERIALIZE_CRITERIA MsRCriteria;
    MsRCriteria.AddInt(CRITERIA_ID_SMR_FORCE_TYPE, UTL_CRITERION_SCALAR, PRforceType);
    MsRCriteria.AddInt(CRITERIA_ID_SMR_MEAS_TYPE_CACHE, UTL_CRITERION_SCALAR, PRMeasType);
    MsRCriteria.AddInt(CRITERIA_ID_SMR_MEAS_TYPE, UTL_CRITERION_CONSTANT, PRMeasType, VI_MEASURE_I);
    MsRCriteria.AddDouble(CRITERIA_ID_SMR_MEAS_RANGE, UTL_CRITERION_SCALAR, PRMeasIRange);
    MsRCriteria.AddDouble(CRITERIA_ID_SMR_MEAS_RANGE_CACHE, UTL_CRITERION_SCALAR, PRMeasIRange);
    MsRCriteria.AddDouble(CRITERIA_ID_SMR_CLAMP_VMAX, UTL_CRITERION_SCALAR, PRforceVclampMax);
    MsRCriteria.AddDouble(CRITERIA_ID_SMR_CLAMP_VMIN, UTL_CRITERION_SCALAR, PRforceVclampMin);
    MsRCriteria.AddDouble(CRITERIA_ID_SMR_CLAMP_IMAX, UTL_CRITERION_SCALAR, PRforceIclampMax);
    MsRCriteria.AddDouble(CRITERIA_ID_SMR_CLAMP_IMIN, UTL_CRITERION_SCALAR, PRforceIclampMin);
    MsRCriteria.AddDouble(CRITERIA_ID_SMR_FORCE_I, UTL_CRITERION_SCALAR, PRforceI);

    UTL_SERIALIZER serializer(pins, MsRCriteria);
    serializer.SetDouble(CRITERIA_ID_SMR_MEAS_RANGE, actualRanges);
    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
    bool needToWait(false);
    for (iter.Begin(); !iter.End(); ++iter) {
        SetMeasureIRangeInternal(iter, instrument, needToWait);
    } 

    // if current measure range changes and delay was queued, need to wait here to settle the hardware setup
    if (needToWait)
        DelayManager->Wait(0.0); // flush out queued delay
}


void VI1_PR_MEASURE_SETUP::setMeasureDelay( const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st )
{
  CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
  if (!instrument) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
    return;
  }
    UTL_SERIALIZER serializer(pins, DelayCriteria);
    serializer.SetDouble(CRITERIA_ID_SM_DELAY, st.Delay);
    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

    for (iter.Begin(); !iter.End(); ++iter) {
        double measDelay = iter.GetNewDoubleValue(CRITERIA_ID_SM_DELAY);
        csc::SignalID sigrefID = iter.GetSignalID(VI_VI1_DRIVER::GetHardwareType());
        try {
            // writes to the hardware the specified delay time before a measurement starts
            // after the ADC has been triggered for the specified signal or signal group
            //        instrument->setDelay( sigrefID, measDelay );
                instrument->setSampleFrequency(sigrefID, (1 / measDelay));
        }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID)
  } // for( iter.Begin(); !iter.End(); ++iter )
}

void VI1_PR_MEASURE_SETUP::setMeasureFilter( const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st )
{
  CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
  if (!instrument) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
    return;
  }
    UTL_SERIALIZE_CRITERIA SetMeasureFilterCriteria;
    SetMeasureFilterCriteria.AddInt(CRITERIA_ID_SMF_FILTER_TYPE, UTL_CRITERION_CONSTANT, PRMeasFilterType, st.FilterType);
    UTL_SERIALIZER serializer(pins, SetMeasureFilterCriteria);
    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

    for (iter.Begin(); !iter.End(); ++iter) {
        const VI_FILTER_TYPE filterType((VI_FILTER_TYPE) iter.GetNewIntValue(CRITERIA_ID_SMF_FILTER_TYPE));
        csc::SignalID sigrefID = iter.GetSignalID(VI_VI1_DRIVER::GetHardwareType());
        try {
                if (filterType == UTL::VI_FILTER_BYPASS)
                    instrument->setMeasFilter(sigrefID, VIS16_NO_FILTER);
                else
                    // if( filterType == UTL::VI_FILTER_LOW_PASS )
                    instrument->setMeasFilter(sigrefID, VIS16_SLOW_FILTER);
            }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID)
    } // for( iter.Begin(); !iter.End(); ++iter )

    PRMeasFilterFreq->SetCache(pins, st.FilterFrequency);
}


void VI1_PR_MEASURE_SETUP::setMeasureSamplesInternal(const utl_IPinML& pins, unsigned int measSamples)
{
    if ( (measSamples > VI1_MAX_MEASURE_SAMPLES_AVERAGE) || (measSamples < VI1_MIN_MEASURE_SAMPLES) ) {
        // gcov: unreachable code. Since the same check has been done in the validation of PRMeasSamples
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Sample number exceeds VIS16 hardware limitation",
                        NO_SITES, IntS(measSamples), __FILE__, __LINE__);
        return;
    }
    
    utl_IPinMLIter pinItr;
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        const int inst((*pinItr).GetInstance());
        PRMeasSamples->SetCache(inst, measSamples);
    }
}


void VI1_PR_MEASURE_SETUP::setMeasureSamples( const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st )
{
    utl_IPinMLIter pinItr;
    if (st.Samples.GetDataConfig() == SV_SCALAR_S) {
        const unsigned int    measSamples(st.Samples.GetScalarValue());
        setMeasureSamplesInternal(pins, measSamples);
    } else {
        // Do this if the HW cannot broadcast (Diamond for multisite/array data)
        // Don't take the data iterator constructor out of this block on Diamond,
        // otherwise it will affect the performance of the single-valued scenario
        // above.
        // use SignalID per pin per site as we do not broadcast
        
        utl_IRUnsignedM1DIter measSamplesItr(st.Samples, pinItr);
        
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            const int              inst((*pinItr).GetInstance());
            const unsigned int     measSamples(*measSamplesItr);
            
            if ( (measSamples > VI1_MAX_MEASURE_SAMPLES_AVERAGE) || (measSamples < VI1_MIN_MEASURE_SAMPLES) ) {
                // gcov: unreachable code. Since the same check has been done in the validation of PRMeasSamples
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Sample number exceeds VI1 hardware limitation",
                                NO_SITES, IntS(measSamples), __FILE__, __LINE__);
                return;
            }
            
            PRMeasSamples->SetCache(inst, measSamples);
        }
    }
}

void VI1_PR_MEASURE_SETUP::setMeasureSamplesAverageCount( const utl_IPinML& pins, const UTL_VI_MEASURE_SETUP_STRUCT& st )
{
	utl_IPinMLIter pinItr;
	bool const isValidSamplesAverageCount(st.SamplesAverageCount != UTL_VOID);
	if (!isValidSamplesAverageCount || (isValidSamplesAverageCount && st.SamplesAverageCount.GetDataConfig() == SV_SCALAR_S)) {
		const unsigned int samplesAverageCount(st.SamplesAverageCount.GetScalarValue());

        if ( (samplesAverageCount > VI1_MAX_MEASURE_SAMPLES_AVERAGE) || (samplesAverageCount < VI1_MIN_MEASURE_SAMPLES) ) {
            // gcov: unreachable code. Since the same check has been done in the validation of PRMeasureSamplesAverageCount
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Samples average count exceeds VI1 hardware limitation",
              NO_SITES, IntS(samplesAverageCount), __FILE__, __LINE__);
            return;
        }
    
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            const int inst((*pinItr).GetInstance());
            PRMeasureSamplesAverageCount->SetCache(inst, samplesAverageCount);
        }
	} else {
		// Do this if the HW cannot broadcast (Diamond for multisite/array data)
		// Don't take the data iterator constructor out of this block on Diamond,
		// otherwise it will affect the performance of the single-valued scenario
		// above.
		// use SignalID per pin per site as we do not broadcast

		utl_IRUnsignedM1DIter measSamplesAverageItr(st.SamplesAverageCount, pinItr);

		for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
			const int              inst((*pinItr).GetInstance());
			const unsigned int     samplesAverageCount(*measSamplesAverageItr);

            if ( (samplesAverageCount > VI1_MAX_MEASURE_SAMPLES_AVERAGE) || (samplesAverageCount < VI1_MIN_MEASURE_SAMPLES) ) {
                // gcov: unreachable code. Since the same check has been done in the validation of PRMeasureSamplesAverageCount
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Samples average count exceeds VI1 hardware limitation",
                                NO_SITES, IntS(samplesAverageCount), __FILE__, __LINE__);
                return;
            }

			PRMeasureSamplesAverageCount->SetCache(inst, samplesAverageCount);
		}
	}
}

/****************************************************************************
**** Waveform Section                                                   *****
*****************************************************************************/

void VI1_PR_WAVEFORM_RANGE::GetConstraints(const utl_IPinML& pins, FloatM1D& mini, FloatM1D& maxi) const
{
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter minItr(mini, pinItr);
    utl_IRWFloatM1DIter maxItr(maxi, pinItr);
    
    if (WaveformForceType == VI_FORCE_V) {
        for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr) {
            *maxItr = (getOutputCurrentMode((*pinItr).GetInstance()) == OUTPUT_CURRENT_MODE_300mA) ?
                     VI1_MAX_VOLTAGE_300mA : VI1_MAX_VOLTAGE;
            *minItr = -(*maxItr);
        }
    } else {
        for (pinItr = pins.Begin() ; !pinItr.End() ; ++pinItr) {
        // need to adjust max/min to support ganged mode
            unsigned int const gangMultiplier(getGangMultiplier(*pinItr));
            *maxItr = gangMultiplier *
                                ((getOutputCurrentMode((*pinItr).GetInstance()) == OUTPUT_CURRENT_MODE_300mA) ?
                                  VI1_MAX_CURRENT : VI1_MAX_CURRENT_60V);
            *minItr = -(*maxItr);
        }
    }
}

bool VI1_PR_WAVEFORM_LOAD::Validate( const utl_IPinML& pins, const UTL_GENERIC_STRUCT &value ) const
{
    const UTL_VI_WAVEFORM_LOAD_STRUCT& st = (const UTL_VI_WAVEFORM_LOAD_STRUCT&) value;
    
    switch (st.Task) {
        case UTL_VI_WAVEFORM_LOAD_TASK: {
            UTL_DSP_WAVEFORM const * waveform(st.Waveform);
            FloatM rangeM;
            if (!getWaveformRange(st, rangeM)) {   // get waveform range from UTL_DSP_WAVEFORM obj
                return false;
            }
            FloatM1D const rangeM1D(pins.GetNumPins(), rangeM);
            if (!PRWaveRange->Validate(pins, rangeM1D)) {
                return false;
            }
            UnsignedM samplesM;
            getWaveformSamples(st, samplesM);
            const UnsignedM1D samplesM1D(pins.GetNumPins(), samplesM);
            if (!PRWaveSamples->Validate(pins, samplesM1D)) {
                return false;
            }
            break;
        }
        default:
        break;
    }
    return true;
}

void VI1_PR_WAVEFORM_LOAD::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_VI_WAVEFORM_LOAD_STRUCT& st = (const UTL_VI_WAVEFORM_LOAD_STRUCT&) value;
    utl_IPinMLIter pinItr;
    
    if (st.Task == UTL_VI_WAVEFORM_LOAD_TASK) {
        UTL_DSP_WAVEFORM        *const waveform(st.Waveform);
        const std::string       waveformName(waveform->GetName());
        const VIWaveformTypeS   waveType((VIWaveformTypeS)waveform->GetType());
        const VIForceTypeS      waveForceType(waveform->GetForceType());
        
        UnsignedM samplesM;
        VISourceM1D sources;
        
        //VISWaveformMgr *pWaveMgr = VISWaveformMgr::getInstance();
        
        const VIWaveformTypeS type((VIWaveformTypeS)waveform->GetType());
        switch (type) {
            case VI_WAVEFORM_SINE:
                sineWaveLoad( pins, *waveform );
            break;
            
            case VI_WAVEFORM_TRIANGLE: {
                FloatM1D waveData( pins.GetNumPins() );
                waveData = st.Data;
                trgWaveLoad( pins, *waveform, waveData );
            }
            break;
            
            case VI_WAVEFORM_ARBITRARY: {
                FloatM1D waveData( pins.GetNumPins() );
                waveData = st.Data;
                arbWaveLoad( pins, *waveform, waveData );
                waveform->SetPoints(waveData.GetSize());
            }
            break;
            
            case VI_WAVEFORM_RAMP:
                rampWaveLoad( pins, *waveform );
            break;
            
            default:
                UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "VI1_PR_WAVEFORM_LOAD : Unknown Waveform Type",
                     NO_SITES, UTL_VOID, __FILE__, __LINE__ );
            break;
        }  // switch type
    
        utl_IPinMLIter pinItr;
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
            waveform->SetStatus((*pinItr).GetPgid(), (*pinItr).GetSite(), UTL_WAVEFORM_STATUS_LOADED);
    } else {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported API (VI1_PR_WAVEFORM_LOAD)",
            NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
}

void VI1_PR_WAVEFORM_LOAD::sineWaveLoad( const utl_IPinML& pins, const UTL_DSP_WAVEFORM& waveform )
{
    utl_IPinMLIter pinItr;
    const UTL_DSP_SINE_WAVEFORM &sineWave(dynamic_cast<UTL_DSP_SINE_WAVEFORM const &> (waveform));
    const VIForceTypeS waveForceType(sineWave.GetForceType());
    const FloatM sineAmplitude(sineWave.GetAmplitude());
    const FloatM sineOffset(sineWave.GetOffset());
    const FloatM sineFreq(sineWave.GetFrequency());
    const FloatM sinePhase(sineWave.GetPhase());
    const UnsignedM sineLoopCount(sineWave.GetLoopCount());
    const VIForceTypeS waveformForceType(waveform.GetForceType());

    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    VISWaveformMgr *pWaveMgr = VISWaveformMgr::getInstance();
    VIForceTypeM1D forceTypes;
    bool isSameForceType(PRforceType->GetScalar(pins, forceTypes));
    FloatM1D forceVM1D;
    bool isSameForceV(PRforceV->GetScalar(pins, forceVM1D));
    FloatM1D forceIM1D;
    bool isSameForceI(PRforceI->GetScalar(pins, forceIM1D));
    FloatM1D vRangeM1D;
    bool isSameVRange(PRforceVrange->GetScalar(pins, vRangeM1D));
    FloatM1D iRangeM1D;
    bool isSameIRange(PRforceIrange->GetScalar(pins, iRangeM1D));

    if (sineAmplitude.GetDataConfig() == SV_SCALAR_S &&
                    sineOffset.GetDataConfig() == SV_SCALAR_S &&
                    sineFreq.GetDataConfig() == SV_SCALAR_S &&
                    sinePhase.GetDataConfig() == SV_SCALAR_S &&
                    sineLoopCount.GetDataConfig() == SV_SCALAR_S &&
                    isSameForceType && isSameForceV && isSameForceI && isSameVRange && isSameIRange) {
        VI_FORCE_TYPE forceType(forceTypes.GetScalarValue());
        if (waveformForceType != forceType) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Waveform force type is different from the force type.",
                            UTL_GetPinMLFromPgid(pins.GetPgid()), NO_SITES,
                            "Waveform force type", VIForceTypeS(waveformForceType),
                            "Pin force type", VIForceTypeS(forceType),
                            __FILE__, __LINE__);
            return;
        }
    
        double forceVoltage(forceVM1D.GetScalarValue());
        double forceCurrent(forceIM1D.GetScalarValue());
        double forceRange = 0.0, actualRange = 0.0;
        csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_VI1_DRIVER::GetHardwareType()));
        try {
            std::string currWaveformName = waveform.GetName();
            CSC::DMD::VISWaveform* w = pWaveMgr->createSineWave(currWaveformName);
            double phaseOffsetInDeg = sinePhase.GetScalarValue() * 180 / PI;
            w->setModulationMode(getVI1ModulationMode(waveForceType));
#ifdef HW_DEBUG
            cout << "HW_DBG::sine wave load freq = " << sineFreq.GetScalarValue() << endl;
#endif
            w->setFrequency(sineFreq.GetScalarValue());
            w->setAmplitude(sineAmplitude.GetScalarValue());
            w->setPhaseOffset(phaseOffsetInDeg);
            w->setWaveformRepeat(sineLoopCount.GetScalarValue());
            //w->setWaveformRepeat( 1 );
            
            // setForce for sineOffset/RMS
            if (sineOffset.GetScalarValue() != 0.0) {
                if (forceType == VI_FORCE_V) {
                    forceVoltage = sineOffset.GetScalarValue();
                    forceRange = vRangeM1D.GetScalarValue();
                    if (forceRange < forceVoltage + sineAmplitude.GetScalarValue())
                        actualRange = promoteForceRange(VI_FORCE_V, forceVoltage + sineAmplitude.GetScalarValue());
                    else
                        actualRange = forceRange;
                        instrument->setVForce(sigrefID, actualRange, forceVoltage);
                
                    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                        int inst = (*pinItr).GetInstance();
                        PRforceV->SetCache(inst, forceVoltage);
                        PRforceVrange->SetCache(inst, actualRange);
                        PRforceType->SetCache(inst, VI_FORCE_V);
                    }
                } else {
                    // VI_FORCE_I
                    forceCurrent = sineOffset.GetScalarValue();
                    forceRange = iRangeM1D.GetScalarValue();
                    if (forceRange < forceCurrent + sineAmplitude.GetScalarValue())
                        actualRange = promoteForceRange(VI_FORCE_I, forceCurrent + sineAmplitude.GetScalarValue());
                    else
                        actualRange = forceRange;

                        instrument->setIForce(sigrefID, actualRange, forceCurrent);

                    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                        int inst = (*pinItr).GetInstance();
                        PRforceI->SetCache(inst, forceCurrent);
                        PRforceIrange->SetCache(inst, actualRange);
                        PRforceType->SetCache(inst, VI_FORCE_I);
                    }
                }
            }
    
            // loadWaveform object to hardware
            instrument->setGeneratorWaveform(sigrefID, currWaveformName);
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, "Waveform Name", StringS(waveform.GetName()) )
    } else {
        Region_Timer rt("VI1_PR_WAVEFORM_LOAD::sineWaveLoad site loop", __FILE__, __LINE__, 0);
        // Do this if the HW cannot broadcast (Diamond for multisite/array data)
        // Don't take the data iterator constructor out of this block on Diamond,
        // otherwise it will affect the performance of the single-valued scenario
        // above.
        // use SignalID per pin per site as we do not broadcast

        utl_IREnumM1DIter forceTypeItr(forceTypes, pinItr);
        utl_IRFloatM1DIter vRangeItr(vRangeM1D, pinItr);
        utl_IRFloatM1DIter iRangeItr(iRangeM1D, pinItr);
        utl_IRFloatM1DIter vForceItr(forceVM1D, pinItr);
        utl_IRFloatM1DIter iForceItr(forceIM1D, pinItr);

        std::string waveformName = waveform.GetName();
        CSC::DMD::VISWaveform* w = pWaveMgr->createSineWave(waveformName);
        double forceVoltage = 0.0;
        double forceCurrent = 0.0;
        double forceRange = 0.0, actualRange = 0.0;

        UTL_DMDSites dmd_sites(instrument);
        SITE site;

        // setForce for sineOffset/RMS
        for (site = dmd_sites.begin(); !dmd_sites.atEnd(); site = dmd_sites.next()) {
            double waveOffset = sineOffset[site];
            for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
                int inst = (*pinItr).GetInstance();
                csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
                if (waveOffset != 0.0) {
                    VI_FORCE_TYPE const forceType((VI_FORCE_TYPE) (*forceTypeItr));
                    if (forceType == VI_FORCE_V) {
                        forceVoltage = *vForceItr;
                        forceVoltage = waveOffset;
                        forceRange = *vRangeItr;
                        if (forceRange < forceVoltage + sineAmplitude[site])
                            actualRange = promoteForceRange(VI_FORCE_V, forceVoltage + sineAmplitude[site]);
                        else
                            actualRange = forceRange;
                            instrument->setVForce(sigrefID, actualRange, forceVoltage);

                        PRforceV->SetCache(inst, forceVoltage);
                        PRforceVrange->SetCache(inst, actualRange);
                        PRforceType->SetCache(inst, VI_FORCE_V);
                    } else {
                        // VI_FORCE_I
                        forceCurrent = *iForceItr;
                        forceCurrent = waveOffset;
                        forceRange = *iRangeItr;
                        if (forceRange < forceCurrent + sineAmplitude[site])
                            actualRange = promoteForceRange(VI_FORCE_I, forceRange + sineAmplitude[site]);
                        else
                            actualRange = forceRange;
                        instrument->setIForce(sigrefID, actualRange, forceCurrent);

                        PRforceI->SetCache(inst, forceCurrent);
                        PRforceIrange->SetCache(inst, actualRange);
                        PRforceType->SetCache(inst, VI_FORCE_I);
                    }
                }
            } // pinItr
        } // site

        UTL_DMDSites vis_sites(instrument);
        for (site = vis_sites.begin(); !vis_sites.atEnd(); site = vis_sites.next()) {
            double waveAmplitude = sineAmplitude[site];
            double waveOffset = sineOffset[site];
            double waveFreq = sineFreq[site];
            double wavePhase = sinePhase[site] * 180 / PI; // phase in degree
            unsigned int waveRep = sineLoopCount[site];

            for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
                try {
                    const int inst((*pinItr).GetInstance());
                    csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
                    w->setModulationMode(getVI1ModulationMode(waveForceType));
#ifdef HW_DEBUG
                    cout << "HW_DBG::sine wave load freq = " << waveFreq << endl;
#endif
                    w->setFrequency(waveFreq);
                    w->setAmplitude(waveAmplitude);
                    w->setPhaseOffset(wavePhase);
                    w->setWaveformRepeat(waveRep);
                    //w->setWaveformRepeat(  1 );
                    instrument->setGeneratorWaveform(sigrefID, waveformName);
                }
                UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), site, "Waveform Name", StringS(waveform.GetName()) )
            } // pins
        } // site
    }
#ifdef HW_DEBUG
    if ( !isSim() ) {
        try {
            csc::Site site = 0;
            pinItr = pins.Begin();
            csc::SignalID sigrefID(UTL_DMDGetSignalID( *pinItr ));

            bool bUseStepMode = false;
            bool bUseForward = false;
            csc::UINT32 uiFreq = 0;
            csc::UINT32 uiIncrement = 0;
            csc::UINT32 uiInitVal = 0;
            csc::UINT32 uiAmplitude = 0;
            //instrument->visGetModulationMode( sigrefID,  );
            instrument->visGetGeneratorStepMode( sigrefID, site, bUseStepMode );
            if ( bUseStepMode )
                cout << "\tHW_DBG:: Generator Step Mode = true" << endl;
            else
                cout << "\tHW_DBG:: Generator Step Mode = false" << endl;
            instrument->visGetGenDirectionForward( sigrefID, site, bUseForward );
            if ( bUseForward )
                cout << "\tHW_DBG:: Generator Direction Forwared = true " << endl;
            else
                cout << "\tHW_DBG:: Generator Direction Forwared = true " << endl;
            instrument->visGetGenIncrement( sigrefID, site,uiIncrement );
            cout << "\tHW_DBG::Wave Gen increment  = " << uiIncrement << endl;
            instrument->visGetGenFrequency( sigrefID, site, uiFreq );
            cout << "\tHW_DBG::Wave Gen Freq Val = " << uiFreq << endl;
            double counterRes = 50e6 /268435456.0;
            double sampleFreq = (double)uiFreq * counterRes *(double)uiIncrement;
            cout << "\tHW_DBG::Wave Gen sample freq = " << sampleFreq << endl;
            instrument->visGetGenInitialValue( sigrefID, site, uiInitVal );
            cout << "\tHW_DBG::Wave Gen Init Val = " << uiInitVal << endl;
            instrument->visGetGenAmplitude( sigrefID, site, uiAmplitude );
            cout << "\tHW_DBG::Wave Gen Amplitude= " << uiAmplitude << endl;
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, "sineWaveLoad", StringS("HW_DBG") )
    }
#endif
}

bool VI1_PR_WAVEFORM_LOAD::getNextMemLoc(const utl_IPinML& pins, const std::string& currWaveformName, const UnsignedM& samplesM, UnsignedM1D& memLocsM1D)
{
	utl_IPinMLIter pinItr;
	UnsignedM1D samplesM1D(pins.GetNumPins(), samplesM);
	utl_IRWUnsignedM1DIter memLocItr(memLocsM1D, pinItr);
	utl_IRUnsignedM1DIter sampleItr(samplesM1D, pinItr);

	for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
		const int inst((*pinItr).GetInstance());
        unsigned int uiWaveOffset = 0;
        unsigned int samples = *sampleItr;
        if (!VI1MemCfg->GetNextLoc(inst, currWaveformName, samples, uiWaveOffset)) {
			return false;
		}
		*memLocItr = uiWaveOffset;
	}
	return true;
}

bool VI1_PR_WAVEFORM_LOAD::loadWaveMemMap(const utl_IPinML& pins, const std::string& currWaveformName,
		           const UnsignedM& samplesM, UnsignedM1D& memLocsM1D)
{
	utl_IPinMLIter pinItr;
	UnsignedM1D samplesM1D(pins.GetNumPins(), samplesM);
	utl_IRUnsignedM1DIter memLocItr(memLocsM1D, pinItr);
	utl_IRUnsignedM1DIter sampleItr(samplesM1D, pinItr);

    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return false;
    }
    UTL_DMDSites vi_sites(instrument);
    SITE site;
    for ( site = vi_sites.begin(); !vi_sites.atEnd(); site = vi_sites.next() ) {
        for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
            const int inst((*pinItr).GetInstance());
            unsigned int uiWaveOffset = *memLocItr;
            unsigned int samples = *sampleItr;
            bool bWaveCfgChanged = false;
            if (!VI1MemCfg->LoadWaveInstance(inst, currWaveformName, vis16::Arbitrary, samples, uiWaveOffset, bWaveCfgChanged))
                return false;
            if (bWaveCfgChanged) {
                csc::SignalID sigrefID(UTL_DMDGetSignalID( *pinItr ));
                instrument->setMemoryConfiguration(sigrefID,
                                VI1MemCfg->GetWaveMemSize(inst) >> 10,
                                VI1MemCfg->GetMeasMemSize(inst) >> 10,
                                VI1MemCfg->GetSampMemSize(inst) >> 10,
                                0);
            }
        }
    }
    return true;
}

void VI1_PR_WAVEFORM_LOAD::arbWaveLoad( const utl_IPinML& pins, const UTL_DSP_WAVEFORM& waveform, const FloatM1D& waveData )
{
    //cscTester->VIS()->createArbitraryWave("arb0", MODULATION_VOLTAGE);
    //cscTester->VIS()->setWaveformData("arb0", &wav);
    //cscTester->VIS()->setWaveformSampleFrequency("arb0", 100.0);
    //cscTester->VIS()->setWaveformSingleStep("arb0", singleStep);
    
    //CSCVISPerSignalInterface* vis = cscTester->VIS()->Signal(signal);
    //vis->loadWaveform("arb0");
    //vis->setGeneratorWaveform("arb0");

    utl_IPinMLIter pinItr;

    const UTL_DSP_ARBITRARY_WAVEFORM &arbWave(dynamic_cast<UTL_DSP_ARBITRARY_WAVEFORM const &> (waveform));

    std::string currWaveformName = waveform.GetName();

    const VIForceTypeS waveForceType(arbWave.GetForceType());
    const UnsignedM arbLoopCount(arbWave.GetLoopCount());
    const FloatM arbSample(arbWave.GetSampleRate());
    //const UnsignedM    arbStartOffsetM(arbWave.GetSelectionStartOffset());
    //const UnsignedM    arbLengthM     (arbWave.GetPoints());
    const UnsignedM arbLengthM(waveData.GetSize());
    const FloatM arbRangeM(arbWave.GetRange());

    UnsignedM1D memLocsM1D(pins.GetNumPins(), 0);

    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    VISWaveformMgr *pWaveMgr = VISWaveformMgr::getInstance();
    if (!getNextMemLoc(pins, currWaveformName, arbLengthM, memLocsM1D))
        return;
    loadWaveMemMap(pins, currWaveformName, arbLengthM, memLocsM1D);

    if (arbLoopCount.GetDataConfig() == SV_SCALAR_S && arbSample.GetDataConfig() == SV_SCALAR_S && arbLengthM.GetDataConfig() == SV_SCALAR_S &&
        arbRangeM.GetDataConfig() == SV_SCALAR_S && memLocsM1D.GetDataConfig() == SV_SCALAR_S && waveData.GetDataConfig() == SV_SCALAR_S) {
        csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_VI1_DRIVER::GetHardwareType()));
        std::vector<double> vecWaveData;
        SITE const site(UTL_SiteInfo::GetFirstActiveSite());
        if (site != NO_SITES) {
            FloatS1D const & dataS1D(waveData[site]);
            for (RFloatS1DIter dataS1DItr = dataS1D.Begin(); !dataS1DItr.End(); ++dataS1DItr) {
                vecWaveData.push_back(*dataS1DItr);
            }
        }
        
        try {
            VISArbitraryWaveImpl *dmdWave = dynamic_cast<VISArbitraryWaveImpl *> (pWaveMgr->createArbitraryWave(currWaveformName));
            dmdWave->setModulationMode(getVI1ModulationMode(waveForceType));
#ifdef HW_DEBUG
            cout << "HW_DBG::Arb wave sample = " << arbSample.GetScalarValue() << endl;
#endif
            dmdWave->setSampleFrequency(arbSample.GetScalarValue());
            dmdWave->setWaveformRepeat(arbLoopCount.GetScalarValue());
            
            // fix fix fix setAmplitude
            //dmdWave->setAmplitude( 1.0 );
            dmdWave->setRange(arbRangeM.GetScalarValue());
            unsigned int uiWaveVecSize = vecWaveData.size();
            unsigned int uiNextLoc = memLocsM1D.GetScalarValue();
            
            //dmdWave->setOffset( arbStartOffsetM.GetScalarValue());
            
            instrument->visLoadWaveform(sigrefID, uiNextLoc, getVI1ModulationMode(waveForceType), vecWaveData);
            instrument->setGeneratorWaveform(sigrefID, currWaveformName);
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, "Waveform Name", StringS(waveform.GetName()) )
    } else {
        Region_Timer rt("VI1_PR_WAVEFORM_LOAD::arbWaveLoad site loop", __FILE__, __LINE__, 0);
        utl_IRUnsignedM1DIter memLocItr(memLocsM1D, pinItr);
        VISArbitraryWaveImpl *dmdWave = dynamic_cast<VISArbitraryWaveImpl *> (pWaveMgr->createArbitraryWave(currWaveformName));
        
        {
            UTL_DMDSites vi_sites(instrument);
            SITE site;
            for (site = vi_sites.begin(); !vi_sites.atEnd(); site = vi_sites.next()) {
                unsigned int waveRepeat = arbLoopCount[site];
                double waveSample = arbSample[site];
                unsigned int waveLength = arbLengthM[site];
                //unsigned int waveOffset  = arbStartOffsetM[site];
                double waveRange = arbRangeM[site];
                FloatS1D waveDataS1D = waveData[site];
                //std::string  waveformName ( waveform.GetName()  );
                
                std::vector<double> vecWaveData;
                FloatS1D const & dataS1D(waveData[site]);
                for (RFloatS1DIter dataS1DItr = dataS1D.Begin(); !dataS1DItr.End(); ++dataS1DItr) {
                    vecWaveData.push_back(*dataS1DItr);
                }
                
                for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
                    const int inst((*pinItr).GetInstance());
                    unsigned int uiWaveOffset = *memLocItr;
                    csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
                    dmdWave->setModulationMode(getVI1ModulationMode(waveForceType));
#ifdef HW_DEBUG
                    cout << "HW_DBG::Arb wave sample = " << waveSample << endl;
#endif
                    dmdWave->setSampleFrequency(waveSample);
                    dmdWave->setWaveformRepeat(waveRepeat);
                    //        dmdWave->setAmplitude( 1.0 );
                    //dmdWave->setOffset( waveOffset );
                    dmdWave->setOffset(uiWaveOffset);
                    dmdWave->setRange(waveRange);
                    instrument->visLoadWaveform(sigrefID, uiWaveOffset, getVI1ModulationMode(waveForceType), vecWaveData);
                    instrument->setGeneratorWaveform(sigrefID, currWaveformName);
                }
            }
        }
    }
#ifdef HW_DEBUG
    if ( !isSim() ) {
        try {
            pinItr = pins.Begin();
            csc::SignalID sigrefID(UTL_DMDGetSignalID( *pinItr ));
            csc::Site site = 0;
            
            bool bUseStepMode = false;
            bool bUseForward = false;
            csc::UINT32 uiFreq = 0;
            csc::UINT32 uiIncrement = 0;
            csc::UINT32 uiInitVal = 0;
            csc::UINT32 uiAmplitude = 0;
            csc::UINT32 uiStartValue= 0;
            csc::UINT32 uiStopValue = 0;
            csc::UINT32 uiLoopCount = 0;
            
            //instrument->visGetModulationMode( sigrefID,  );
            instrument->visGetGeneratorStepMode( sigrefID, site, bUseStepMode );
            if ( bUseStepMode )
                cout << "\tHW_DBG:: Generator Step Mode = true" << endl;
            else
                cout << "\tHW_DBG:: Generator Step Mode = false" << endl;
            instrument->visGetGenDirectionForward( sigrefID, site, bUseForward );
            if ( bUseForward )
                cout << "\tHW_DBG:: Generator Direction Forwared = true " << endl;
            else
                cout << "\tHW_DBG:: Generator Direction Forwared = true " << endl;
            instrument->visGetGenIncrement( sigrefID, site, uiIncrement );
            cout << "\tHW_DBG::Wave Gen increment  = " << uiIncrement << endl;
            instrument->visGetGenFrequency( sigrefID, site, uiFreq );
            cout << "\tHW_DBG::Wave Gen Freq Val = " << uiFreq << endl;
            double counterRes = 50e6 /268435456.0;
            double sampleFreq = (double)uiFreq * counterRes *(double)uiIncrement;
            cout << "\tHW_DBG::Wave Gen sample freq = " << sampleFreq << endl;
            instrument->visGetGenInitialValue( sigrefID, site, uiInitVal );
            cout << "\tHW_DBG::Wave Gen Init Val = " << uiInitVal << endl;
            instrument->visGetGenAmplitude( sigrefID, site, uiAmplitude );
            cout << "\tHW_DBG::Wave Gen Amplitude= " << uiAmplitude << endl;
            instrument->visGetGenStartValue( sigrefID, site, uiStartValue);
            cout << "\tHW_DBG::Wave Gen StartValue= " << uiStartValue << endl;
            instrument->visGetGenStopValue( sigrefID, site, uiStopValue );
            cout << "\tHW_DBG::Wave Gen StopValue= " << uiStopValue << endl;
            instrument->visGetGenLoopCount( sigrefID, site, uiLoopCount );
            cout << "\tHW_DBG::Wave Gen Loop Count= " << uiLoopCount << endl;
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, "arbWaveLoad", StringS("HW_DBG") )
    }
#endif
}

void VI1_PR_WAVEFORM_LOAD::trgWaveLoad( const utl_IPinML& pins, const UTL_DSP_WAVEFORM& waveform, const FloatM1D& waveData )
{
    utl_IPinMLIter pinItr;
    const UTL_DSP_TRIANGLE_WAVEFORM &trgWave(dynamic_cast<UTL_DSP_TRIANGLE_WAVEFORM const &> (waveform));

    std::string currWaveformName = waveform.GetName();

    const VIForceTypeS waveForceType(trgWave.GetForceType());
    const UnsignedM trgLoopCount(trgWave.GetLoopCount());
    const FloatM trgSample(trgWave.GetSampleRate());
    const UnsignedM trgLengthM(trgWave.GetPoints());
    const FloatM trgRangeM(trgWave.GetRange());

    UnsignedM1D memLocsM1D(pins.GetNumPins(), 0);

    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    VISWaveformMgr *pWaveMgr = VISWaveformMgr::getInstance();
    if (!getNextMemLoc(pins, currWaveformName, trgLengthM, memLocsM1D))
        return;
    loadWaveMemMap(pins, currWaveformName, trgLengthM, memLocsM1D);

    if (trgLoopCount.GetDataConfig() == SV_SCALAR_S &&
                    trgSample.GetDataConfig() == SV_SCALAR_S &&
                    trgLengthM.GetDataConfig() == SV_SCALAR_S &&
                    trgRangeM.GetDataConfig() == SV_SCALAR_S &&
                    memLocsM1D.GetDataConfig() == SV_SCALAR_S &&
                    waveData.GetDataConfig() == SV_SCALAR_S) {
        csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_VI1_DRIVER::GetHardwareType()));
        std::vector<double> vecWaveData;
        SITE const site(UTL_SiteInfo::GetFirstActiveSite());
        if (site != NO_SITES) {
            FloatS1D const & dataS1D(waveData[site]);
            for (RFloatS1DIter dataS1DItr = dataS1D.Begin(); !dataS1DItr.End(); ++dataS1DItr) {
                vecWaveData.push_back(*dataS1DItr);
            }
        }

        try {
            VISArbitraryWaveImpl *dmdWave = dynamic_cast<VISArbitraryWaveImpl *> (pWaveMgr->createArbitraryWave(currWaveformName));
            dmdWave->setModulationMode(getVI1ModulationMode(waveForceType));
            dmdWave->setSampleFrequency(trgSample.GetScalarValue());
            dmdWave->setWaveformRepeat(trgLoopCount.GetScalarValue());

            dmdWave->setRange(trgRangeM.GetScalarValue());
            unsigned int uiWaveVecSize = vecWaveData.size();
            unsigned int uiNextLoc = memLocsM1D.GetScalarValue();

            //dmdWave->setOffset( arbStartOffsetM.GetScalarValue());

            instrument->visLoadWaveform(sigrefID, uiNextLoc, getVI1ModulationMode(waveForceType), vecWaveData);
            instrument->setGeneratorWaveform(sigrefID, currWaveformName);
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, "Waveform Name", StringS(waveform.GetName()) )
    } else {
        Region_Timer rt("VI1_PR_WAVEFORM_LOAD::trgWaveLoad site loop", __FILE__, __LINE__, 0);
        utl_IRUnsignedM1DIter memLocItr(memLocsM1D, pinItr);
        VISArbitraryWaveImpl *dmdWave = dynamic_cast<VISArbitraryWaveImpl *> (pWaveMgr->createArbitraryWave(currWaveformName));

        {
            UTL_DMDSites dmd_sites(instrument);
            SITE site;
            for (site = dmd_sites.begin(); !dmd_sites.atEnd(); site = dmd_sites.next()) {
                unsigned int waveRepeat = trgLoopCount[site];
                double waveSample = trgSample[site];
                unsigned int waveLength = trgLengthM[site];
                double waveRange = trgRangeM[site];
                FloatS1D waveDataS1D = waveData[site];

                std::vector<double> vecWaveData;
                FloatS1D const & dataS1D(waveData[site]);
                for (RFloatS1DIter dataS1DItr = dataS1D.Begin(); !dataS1DItr.End(); ++dataS1DItr) {
                    vecWaveData.push_back(*dataS1DItr);
                }

                for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
                    const int inst((*pinItr).GetInstance());
                    unsigned int uiWaveOffset = *memLocItr;
                    csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
                    dmdWave->setModulationMode(getVI1ModulationMode(waveForceType));
                    dmdWave->setSampleFrequency(waveSample);
                    dmdWave->setWaveformRepeat(waveRepeat);
                    //dmdWave->setAmplitude( 1.0 );
                    //dmdWave->setOffset( waveOffset );
                    dmdWave->setOffset(uiWaveOffset);
                    dmdWave->setRange(waveRange);
                    instrument->visLoadWaveform(sigrefID, uiWaveOffset, getVI1ModulationMode(waveForceType), vecWaveData);
                    instrument->setGeneratorWaveform(sigrefID, currWaveformName);
                }
            }
        }
    }
}

void VI1_PR_WAVEFORM_LOAD::rampWaveLoad( const utl_IPinML& pins, const UTL_DSP_WAVEFORM& waveform )
{
    utl_IPinMLIter pinItr;
    const UTL_DSP_RAMP_WAVEFORM &rmpWave(dynamic_cast<UTL_DSP_RAMP_WAVEFORM const &> (waveform));
    const VIForceTypeS waveForceType(rmpWave.GetForceType());
    FloatM rampStartLevel(rmpWave.GetStartLevel());
    FloatM rampStopLevel(rmpWave.GetStopLevel());
    FloatM rampSampRate(rmpWave.GetSampleRate());
    UnsignedM rampPoints(rmpWave.GetPoints());
    UnsignedM rampLoopCount(rmpWave.GetLoopCount());

    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    VISWaveformMgr *pWaveMgr = VISWaveformMgr::getInstance();
    if (rampStartLevel.GetDataConfig() == SV_SCALAR_S && rampStopLevel.GetDataConfig() == SV_SCALAR_S && rampSampRate.GetDataConfig() == SV_SCALAR_S &&
        rampPoints.GetDataConfig() == SV_SCALAR_S && rampLoopCount.GetDataConfig() == SV_SCALAR_S) {
        double minVal = rampStartLevel.GetScalarValue();
        double maxVal = rampStopLevel.GetScalarValue();

        if (minVal > maxVal) {
            double tempVal = maxVal;
            maxVal = minVal;
            minVal = tempVal;
        }

        csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_VI1_DRIVER::GetHardwareType()));

        try {
            std::string currWaveformName = waveform.GetName();
            CSC::DMD::VISWaveform* w = pWaveMgr->createRampWave(currWaveformName);
            w->setModulationMode(getVI1ModulationMode(waveForceType));
            w->setMinValue(minVal);
            w->setMaxValue(maxVal);
#ifdef HW_DEBUG
            cout << "HW_DBG:: ramp sample rate= " << rampSampRate.GetScalarValue() << endl;
#endif
            double slewRate = ((rampStopLevel.GetScalarValue() - rampStartLevel.GetScalarValue()) * rampSampRate.GetScalarValue()) / rampPoints.GetScalarValue();
            w->setSlewRate(slewRate);
            w->setWaveformRepeat(rampLoopCount.GetScalarValue());
                instrument->setGeneratorWaveform(sigrefID, currWaveformName);
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, "Waveform Name", StringS(waveform.GetName()) )
    } else {
        Region_Timer rt("VI1_PR_WAVEFORM_LOAD::rampWaveLoad site loop", __FILE__, __LINE__, 0);

        std::string waveformName = waveform.GetName();
        CSC::DMD::VISWaveform* w = pWaveMgr->createRampWave(waveformName);

        UTL_DMDSites dmd_sites(instrument);
        for (SITE site = dmd_sites.begin(); !dmd_sites.atEnd(); site = dmd_sites.next()) {
            double waveStartLevel = rampStartLevel[site];
            double waveStopLevel = rampStopLevel[site];
            double waveSampRate = rampSampRate[site];
            double wavePoints = rampPoints[site];
            unsigned int waveRep = rampLoopCount[site];

            std::string waveformName = waveform.GetName();
            double minVal = 0.0;
            double maxVal = 0.0;
            if (waveStartLevel <= waveStopLevel) {
                minVal = waveStartLevel;
                maxVal = waveStopLevel;
            } else {
                minVal = waveStopLevel;
                maxVal = waveStartLevel;
            }

            for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
                const int inst((*pinItr).GetInstance());
                csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));

                w->setModulationMode(getVI1ModulationMode(waveForceType));
                w->setMinValue(minVal);
                w->setMaxValue(maxVal);
#ifdef HW_DEBUG
                cout << "HW_DBG:: ramp sample rate= " << waveSampRate << endl;
#endif
                double slewRate = ((waveStopLevel - waveStartLevel) * waveSampRate) / wavePoints;
                w->setSlewRate(slewRate);
                w->setWaveformRepeat(waveRep);
                instrument->setGeneratorWaveform(sigrefID, waveformName);
            }
        }
    }

#ifdef HW_DEBUG
    if ( !isSim() ) {
        try {
            pinItr = pins.Begin();
            csc::SignalID sigrefID(UTL_DMDGetSignalID( *pinItr ));

            csc::Site site = 0;
            bool bUseStepMode = false;
            bool bUseForward = false;
            csc::UINT32 uiFreq = 0;
            csc::UINT32 uiIncrement = 0;
            csc::UINT32 uiInitVal = 0;
            csc::UINT32 uiAmplitude = 0;
            csc::UINT32 uiStartValue= 0;
            csc::UINT32 uiStopValue = 0;
            csc::UINT32 uiLoopCount = 0;

            //instrument->visGetModulationMode( sigrefID,  );
            instrument->visGetGeneratorStepMode( sigrefID, site, bUseStepMode );
            if ( bUseStepMode )
                cout << "HW_DBG:: Generator Step Mode = true" << endl;
            else
                cout << "HW_DBG:: Generator Step Mode = false" << endl;
            instrument->visGetGenDirectionForward( sigrefID, site, bUseForward );
            if ( bUseForward )
                cout << "HW_DBG:: Generator Direction Forwared = true " << endl;
            else
                cout << "HW_DBG:: Generator Direction Forwared = true " << endl;
            instrument->visGetGenIncrement( sigrefID, site, uiIncrement );
            cout << "HW_DBG::Wave Gen increment  = " << uiIncrement << endl;
            instrument->visGetGenFrequency( sigrefID, site, uiFreq );
            cout << "HW_DBG::Wave Gen Freq Val = " << uiFreq << endl;
            double counterRes = 50e6 /268435456.0;
            double sampleFreq = (double)uiFreq * counterRes *(double)uiIncrement;
            cout << "HW_DBG::Wave Gen sample freq = " << sampleFreq << endl;
            instrument->visGetGenInitialValue( sigrefID, site,uiInitVal );
            cout << "HW_DBG::Wave Gen Init Val = " << uiInitVal << endl;
            instrument->visGetGenAmplitude( sigrefID, site, uiAmplitude );
            cout << "HW_DBG::Wave Gen Amplitude= " << uiAmplitude << endl;
            instrument->visGetGenStartValue( sigrefID, site, uiStartValue);
            cout << "HW_DBG::Wave Gen StartValue= " << uiStartValue << endl;
            instrument->visGetGenStopValue( sigrefID, site,uiStopValue );
            cout << "HW_DBG::Wave Gen StopValue= " << uiStopValue << endl;
            instrument->visGetGenLoopCount( sigrefID, site, uiLoopCount );
            cout << "HW_DBG::Wave Gen Loop Count= " << uiLoopCount << endl;
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, "rampWaveLoad", StringS("HW_DBG") )
    }
#endif
}

// Get waveform range from UTL_DSP_WAVEFORM obj
bool VI1_PR_WAVEFORM_LOAD::getWaveformRange(UTL_VI_WAVEFORM_LOAD_STRUCT const & st, FloatM& rangeM) const
{
    bool rtnFlag = true;
    UTL_DSP_WAVEFORM * waveform(st.Waveform);
    WaveformForceType = waveform->GetForceType();
    
    const VIWaveformTypeS type((VIWaveformTypeS)waveform->GetType());
    switch (type) {
        case VI_WAVEFORM_SINE: {
            const UTL_DSP_SINE_WAVEFORM * sineWaveform(dynamic_cast<UTL_DSP_SINE_WAVEFORM const *>(waveform));
            const FloatM amplitudeM(sineWaveform->GetAmplitude());
            const FloatM offsetM(sineWaveform->GetOffset());
            for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
                const SITE   site(*siteItr);
                const double amplitude(fabs(amplitudeM[site]));
                const double offset(fabs(offsetM[site]));
                rangeM[site] = amplitude + offset;
            }
        break;
        }
        case VI_WAVEFORM_RAMP: {
            const UTL_DSP_RAMP_WAVEFORM * rampWaveform(dynamic_cast<UTL_DSP_RAMP_WAVEFORM const *>(waveform));
            const FloatM startLevelM(rampWaveform->GetStartLevel());
            const FloatM stopLevelM(rampWaveform->GetStopLevel());
            for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
                const SITE site(*siteItr);
                const double startLevel(fabs(startLevelM[site]));
                const double stopLevel(fabs(stopLevelM[site]));
                rangeM[site] = (startLevel > stopLevel) ? startLevel : stopLevel;
            }
        break;
        }
        case VI_WAVEFORM_TRIANGLE: {
            const UTL_DSP_TRIANGLE_WAVEFORM * triangleWaveform(dynamic_cast<UTL_DSP_TRIANGLE_WAVEFORM const *>(waveform));
            const FloatM startLevelM(triangleWaveform->GetStartLevel());
            const FloatM peakLevelM(triangleWaveform->GetPeakLevel());
            for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
                const SITE site(*siteItr);
                const double startLevel(fabs(startLevelM[site]));
                const double peakLevel(fabs(peakLevelM[site]));
                rangeM[site] = (startLevel > peakLevel) ? startLevel : peakLevel;
            }
        break;
        }
        case VI_WAVEFORM_ARBITRARY: {
            for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
                const SITE site(*siteItr);
                const FloatS1D dataS1D(st.Data[site]);
                const unsigned int dataSize(dataS1D.GetSize());
                double max(0.0);
                double min(0.0);
                for (int i = 0; i < dataSize; ++i) {
                    double const & data(dataS1D[i]);
                    if (i == 0) {
                        max = data;
                        min = data;
                    } else {
                        if (data > max)
                            max = data;
                        if (data < min)
                            min = data;
                    }
                }
                const double absMax(fabs(max));
                const double absMin(fabs(min));
                rangeM[site] = (absMax > absMin) ? absMax : absMin;
            }
        break;
        }
        default:
        break;
    }
    
    if (waveform->GetIsRangeSetByUser()) {
        // if user range is provided, need to validate data against it
        FloatM userRangeM(waveform->GetRange());
        for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
            SITE const site(*siteItr);
            if (rangeM[site] > userRangeM[site]) {
                // Take pins given in defining waveform when no pins were selected
                const PinML& selectedPins = waveform->GetSelectedPins();
                VI_FORCE_TYPE const forceType((VI_FORCE_TYPE)waveform->GetForceType());
                bool const isVolt(forceType == VI_FORCE_TYPE::VI_FORCE_V);
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                "Waveform data is out of the user provided range",
                                ((selectedPins.GetNumPins() > 0) ? selectedPins : waveform->GetPins()), NO_SITES,
                                "Waveform range", (isVolt ? addUnitForVValue(rangeM[site]) : addUnitForIValue(rangeM[site])),
                                "User provided range", (isVolt ? addUnitForVValue(userRangeM[site]) : addUnitForIValue(userRangeM[site])),
                                __FILE__,
                                __LINE__);
                rtnFlag = false;
            }
        }
        // waveform data is validated against the user provided range
        rangeM = userRangeM;
    } else {
        // if user range is not provided, use the data range
        waveform->SetRange(rangeM);
    }
    
    return rtnFlag;
}

// Get waveform sample from UTL_DSP_WAVEFORM obj
void VI1_PR_WAVEFORM_LOAD::getWaveformSamples(UTL_VI_WAVEFORM_LOAD_STRUCT const & st, UnsignedM & samplesM) const
{
    const UTL_DSP_WAVEFORM * waveform(st.Waveform);
    const VIWaveformTypeS type((VIWaveformTypeS)waveform->GetType());
    if (type != VI_WAVEFORM_ARBITRARY) {
        samplesM = waveform->GetPoints();
    } else {
        for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
            const SITE site(*siteItr);
            const FloatS1D dataS1D(st.Data[site]);
            samplesM[site] = dataS1D.GetSize();
        }
    }
}

unsigned int VI1_PR_WAVEFORM_PREPARE::getRampWaveformIncrementRegValue(UTL_DSP_RAMP_WAVEFORM const *rmpWaveform, utl_IPinMLIter const &pinItr) const
{
    SITE site = (*pinItr).GetSite();
    VI_FORCE_TYPE forceType = PRforceType->GetCache((*pinItr).GetInstance());
    unsigned int const gangMultiplier = rmpWaveform->GetForceType() == VI_FORCE_I ? ((unsigned int) (getGangMultiplier(*pinItr))) : 1;
    double waveformRange(promoteForceRange(forceType, rmpWaveform->GetRange()[site]/gangMultiplier));
    waveformRange *= gangMultiplier;

    unsigned int waveformPoints = rmpWaveform->GetPoints()[site];
    FloatS start = rmpWaveform->GetStartLevel()[site];
    FloatS stop = rmpWaveform->GetStopLevel()[site];
    FloatS step = fabs(stop - start) / waveformPoints;
    unsigned int incrementRegValue;
    double forceRangeLSB;

    if (forceType == VI_FORCE_I) {                            
        double iTolerance = 1.0e-12;
        if (waveformRange <= VIS16_IRANGE_300NA + iTolerance) {
            forceRangeLSB = VI1_WAVEFORM_300NA_LSB;
        } else if (waveformRange <= VIS16_IRANGE_3UA + iTolerance) {
            forceRangeLSB = VI1_WAVEFORM_3UA_LSB;
        } else if (waveformRange <= VIS16_IRANGE_300UA + iTolerance) {
            forceRangeLSB = VI1_WAVEFORM_300UA_LSB;
        } else if (waveformRange <= VIS16_IRANGE_3MA + iTolerance) {
            forceRangeLSB = VI1_WAVEFORM_3MA_LSB;
        } else if (waveformRange <= VIS16_IRANGE_30MA + iTolerance) {
            forceRangeLSB = VI1_WAVEFORM_30MA_LSB;
        } else if (waveformRange <= VIS16_IRANGE_100MA + iTolerance) {
            forceRangeLSB = VI1_WAVEFORM_100MA_LSB;
        } else
            forceRangeLSB = VI1_WAVEFORM_300MA_LSB;
    } else {
        // VI_FORCE_V
        if (waveformRange <=  VIS16_VFORCE_RANGE_2V)
            forceRangeLSB = VI1_WAVEFORM_2V_LSB;
        else if (waveformRange <=  VIS16_VFORCE_RANGE_6V)
            forceRangeLSB = VI1_WAVEFORM_6V_LSB;
        else if (waveformRange <=  VIS16_VFORCE_RANGE_20V)
            forceRangeLSB = VI1_WAVEFORM_20V_LSB;
        else
            forceRangeLSB = VI1_WAVEFORM_60V_LSB;
    }

    incrementRegValue = step / forceRangeLSB;

    return incrementRegValue;
}

bool VI1_PR_WAVEFORM_PREPARE::Validate(utl_IPinML const &, int const &value) const
{
    // Iterate through selected waveforms
    utl_IPinMLIter pinItr;
    UTL_CONST_WAVEFORM_ITERATOR wItr;
    bool isWaveformPass = true;
    // no need to check for nil mgr since already used in generic driver
    UTL_DSP_WAVEFORM *waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetFirstSelectedWaveform(wItr));
    while (waveform) {
        // validate only waveforms with VI1 pins
        // get pins, filtered by hardware type VI1
        utl_IPinML wpins(UTL_GetInternalPinML(waveform->GetSelectedPins()));
        wpins.SetFilter(VI_VI1_DRIVER::GetHardwareType());
        if (!isAnyFilteredPin(wpins)) { // no VI1 pins for this waveform
            // Next waveform
            waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
            continue;
        }
    
        const FloatM sampleRateM(waveform->GetSampleRate());
        const FloatM1D sampleRateM1D(wpins.GetNumPins(), sampleRateM);
        if (!PRWaveSampleRate->Validate(wpins, sampleRateM1D)) {
            isWaveformPass = false;
        }
        const UnsignedM loopCountM(waveform->GetLoopCount());
        const UnsignedM1D loopCountM1D(wpins.GetNumPins(), loopCountM);
        if (!PRWaveLoopCount->Validate(wpins, loopCountM1D)) {
            isWaveformPass = false;
        }
        
        for (pinItr = wpins.Begin(); !pinItr.End(); ++pinItr) {
            CONNECT_STATE const trigStepStatus = PRSourceTrigStatusStep->GetCache((*pinItr).GetInstance());

            // The step size shall be in the min/max increment range according to the force range, or the error is reported.
            if (trigStepStatus == CONNECT_ON && waveform->GetType() == UTL_WAVEFORM_TYPE_RAMP) {
                const UTL_DSP_RAMP_WAVEFORM *rmpWave(dynamic_cast<UTL_DSP_RAMP_WAVEFORM const *> (waveform));
                unsigned int incrementRegValue = getRampWaveformIncrementRegValue(rmpWave, pinItr);

                if ((incrementRegValue > VI1_MAX_RAMP_WAVEFORM_INCREMENT) || (incrementRegValue < VI1_MIN_RAMP_WAVEFORM_INCREMENT)) {                            
                    std::stringstream errorMsg;
                    SITE site = (*pinItr).GetSite();
                    std::string waveformName = waveform->GetName();
                    double start = rmpWave->GetStartLevel()[site];
                    double stop = rmpWave->GetStopLevel()[site];
                    unsigned int waveformPoints = rmpWave->GetPoints()[site];
                    double step = fabs(stop - start) / waveformPoints;                    

                    errorMsg << "VI1x: Error detected during VI.PrepareWaveform(). Waveform will not be setup/executed.\n";

                    if (waveform->GetForceType() == VI_FORCE_V) {
                        errorMsg << "Ramp waveform using STEP trigger is limited to minimum/maximum increment step of 0.625mV/16mV for 2V range, 0.184mV/47mV for 6V range, 0.617mV/158mV for 20V range, 1.859mV/476mV for 60V range.\n";
                    } else {
                        errorMsg << "Ramp waveform using STEP trigger is limited to minimum/maximum increment step of 9.324pA/2.387nA for 300nA range, 93.24pA/23.87nA for 3uA, 9.324nA/2.387uA for 300uA range, 93.24nA/23.87uA for 3mA range, 932.4nA/238.7uA for 30mA range, and 9.324uA/2.387mA for 100mA and 300mA range.\n";
                    }
                        
                    errorMsg << "Ramp waveform <" << waveformName << ">, defined with StartLevel: " << start << ", StopLevel: " << stop << ", and Samples: " << waveformPoints << ", results in step value of " << step << ", which falls out of supported minimum/maximum increment step value for the range.\n"
                        << "The step size of the ramp waveform is out of range, please " << ((incrementRegValue > VI1_MAX_RAMP_WAVEFORM_INCREMENT) ? "increase" : "decrease") << " the number of samples or use VI.DefineWaveform to define the waveform data array manually.\n";

                    isWaveformPass = false;
                    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                    errorMsg.str().c_str(),
                                    *pinItr, FloatS(step),
                                    __FILE__, __LINE__);
                }
            }
        } 

        // Next waveform
        waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
    }
    return isWaveformPass;
}

// Get waveform sample from UTL_DSP_WAVEFORM obj
void VI1_PR_WAVEFORM_PREPARE::getWaveformSamples(utl_IPinML const &pins, UTL_DSP_WAVEFORM *waveform, UnsignedM & samplesM) const
{
    const VIWaveformTypeS type((VIWaveformTypeS)waveform->GetType());
    if (type != VI_WAVEFORM_ARBITRARY) {
        samplesM = waveform->GetPoints();
    } else {
        for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
            const SITE site(*siteItr);
            utl_IPinMLIter pinItr = pins.Begin(site);
            const int inst((*pinItr).GetInstance());
            VISWaveformMgr *pWaveMgr = VISWaveformMgr::getInstance();
            const std::string  waveformName(waveform->GetName());
            unsigned int samples = VI1MemCfg->GetWaveMemBlkSize( inst, waveformName );
            samplesM[site] = samples;
        }
    }
}

void VI1_PR_WAVEFORM_PREPARE::setPrepareWaveform( UTL_DSP_WAVEFORM * utlDspWaveform, CSCInstrumentType *instrument,
                                                  csc::SignalID const & sigrefID, VI_FORCE_TYPE const forceType,
                                                  double const & sampleRate, unsigned int const loopCount, CONNECT_STATE trigStatus,
                                                  bool extStep, unsigned int const startAddress, unsigned int const stopAddress )
{
    instrument->stopTimers(   sigrefID  );
    instrument->setGenerator( sigrefID, vis16::Off );
    if ( (utlDspWaveform->GetType() == UTL_WAVEFORM_TYPE_ARBITRARY) || (utlDspWaveform->GetType() == UTL_WAVEFORM_TYPE_TRIANGLE) ) {
        unsigned int visLoopCnt = (stopAddress + 1 - startAddress) * loopCount;
        instrument->visSetGeneratorMode( sigrefID,
                                         vis16::Arbitrary,
                                         extStep,               // single step
                                         false,              // extDir
                                         true                // forward step
                                       );
        instrument->visSetGenStartValue( sigrefID, startAddress );
        instrument->visSetGenStopValue(  sigrefID, stopAddress  );
        instrument->visSetGenLoopCount(  sigrefID, visLoopCnt   );
        instrument->visSetGenInitialValue(  sigrefID, startAddress );
    }
}

UnsignedM1D VI1_PR_WAVEFORM_PREPARE::getWaveformStartAddress(utl_IPinML const &pins, UTL_DSP_WAVEFORM * utlDspWaveform, std::string const & waveformName)
{
    utl_IPinMLIter pinItr;
    UnsignedM1D startAddrM1D(pins.GetNumPins(), 0);
    utl_IRWUnsignedM1DIter startAddrItr(startAddrM1D, pinItr);
	for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
		const int inst((*pinItr).GetInstance());
        unsigned int startOffsetAddr = 0;
        if ( (utlDspWaveform->GetType() == UTL_WAVEFORM_TYPE_ARBITRARY) || (utlDspWaveform->GetType() == UTL_WAVEFORM_TYPE_TRIANGLE) ) {
            *startAddrItr = VI1MemCfg->GetWaveMemStartLoc(inst, waveformName);
        }
	}
    return startAddrM1D;
}

void VI1_PR_WAVEFORM_PREPARE::Write(const utl_IPinML&, int const &)
{
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    // Iterate through selected waveforms
    UTL_CONST_WAVEFORM_ITERATOR wItr;
    // no need to check for nil mgr since already used in generic driver
    UTL_DSP_WAVEFORM *waveform = dynamic_cast<UTL_DSP_WAVEFORM *> (waveformMgr->GetFirstSelectedWaveform(wItr));
    while (waveform) {
        // write only waveforms with VI1 pins
        // get pins, filtered by hardware type VI1
        utl_IPinMLIter pinItr;
        utl_IPinML wpins(UTL_GetInternalPinML(waveform->GetSelectedPins()));
        wpins.SetFilter(VI_VI1_DRIVER::GetHardwareType());
        UTL_WAVEFORM_TYPE waveType = waveform->GetType();
        if (!isAnyFilteredPin(wpins) || UTL_WAVEFORM_TYPE_NULL_SINE == waveType ||
            (UTL_WAVEFORM_TYPE_ARBITRARY == waveType && static_cast<UTL_DSP_ARBITRARY_WAVEFORM *> (waveform)->IsComplex())) {
            // Next waveform
            waveform = dynamic_cast<UTL_DSP_WAVEFORM *> (waveformMgr->GetNextSelectedWaveform(wItr));
            continue;
        }
        // Check the waveform status to make sure it has been loaded before start
        // waveform is software object
        for (pinItr = wpins.Begin(); !pinItr.End(); ++pinItr) {
            if (waveform->GetStatus((*pinItr).GetPgid(), (*pinItr).GetSite()) < UTL_WAVEFORM_STATUS_LOADED) {
                UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "To prepare a waveform, it must be loaded first.",
                        (*pinItr).GetSite(), UTL_VOID, __FILE__, __LINE__);
                return;
            }
        }
        const std::string waveformName(waveform->GetName());
        UnsignedM totalSamplesM;
        getWaveformSamples(wpins, waveform, totalSamplesM);
        const VIForceTypeS waveformForceType(waveform->GetForceType());
        const FloatM sampleRateM(waveform->GetSampleRate());
        const UnsignedM loopCountM(waveform->GetLoopCount());
        const FloatM rangeM(waveform->GetRange());
        BoolS const isOffsetUsed(waveform->GetIsSelectionUsed());
        UnsignedM offsetM;
        UnsignedM samplesM;
        if (isOffsetUsed) {
            offsetM = waveform->GetSelectionStartOffset();
            samplesM = waveform->GetSelectionCount();
        }

        csc::SignalID sigrefID(UTL_DMDGetSignalID(wpins, VI_VI1_DRIVER::GetHardwareType()));
        UnsignedM1D loadedAddrM1D = getWaveformStartAddress(wpins, waveform, waveformName);

        VIForceTypeM1D forceTypes;
        PRforceType->GetScalar(wpins, forceTypes);
        FloatM1D visVRanges;
        PRforceVrange->GetScalar(wpins, visVRanges);
        FloatM1D iRanges;
        PRforceIrange->GetScalar(wpins, iRanges);
        ConnectStateM1D trigStartStatuses;
        PRSourceTrigStatusStart->GetScalar(wpins, trigStartStatuses);
        ConnectStateM1D trigStepStatuses;
        PRSourceTrigStatusStep->GetScalar(wpins, trigStepStatuses);
        {
            Region_Timer rt("VI1_PR_WAVEFORM_PREPARE::Write site loop", __FILE__, __LINE__, 0);

            utl_IREnumM1DIter forceTypeItr(forceTypes, pinItr);
            utl_IRFloatM1DIter visVRangeItr(visVRanges, pinItr);
            utl_IRFloatM1DIter iRangeItr(iRanges, pinItr);
            utl_IREnumM1DIter trigStartStatusItr(trigStartStatuses, pinItr);
            utl_IREnumM1DIter trigStepStatusItr(trigStepStatuses, pinItr);
            utl_IRUnsignedM1DIter loadedAddrItr(loadedAddrM1D, pinItr);

            UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
            // loop through active sites and set DMD HW sites
            for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
                const unsigned int maxSamples(totalSamplesM[site] - 1);
                const double sampleRate(sampleRateM[site]);
                const unsigned int loopCount(loopCountM[site]);
                const double range(rangeM[site]);

                // iterate pins for a site
                int pinIndex(0);
                for (pinItr = wpins.Begin(site); !pinItr.End(); ++pinItr, ++pinIndex) {
#ifdef DEBUG_WF_FLAG
                    std::cout << "Preparing Pin : " << pinItr->GetPinName() << ", Site[" << pinItr->GetSite() << "]" << std::endl;
#endif
                    int instance = (*pinItr).GetInstance();
                    VI_FORCE_TYPE const forceType((VI_FORCE_TYPE) (*forceTypeItr));
                    CONNECT_STATE const trigStartStatus((CONNECT_STATE) (*trigStartStatusItr));
                    CONNECT_STATE const trigStepStatus((CONNECT_STATE) (*trigStepStatusItr));
                    unsigned int const gangMultiplier = waveformForceType == VI_FORCE_I ? ((unsigned int) (getGangMultiplier(*pinItr))) : 1;
                    double waveformRange(promoteForceRange(forceType, range/gangMultiplier));
                    waveformRange *= gangMultiplier;
                    double const &vRange(*visVRangeItr);
                    double const &iRange(*iRangeItr);
                    double const &forceRange(forceType == VI_FORCE_V ? vRange : iRange);
                    unsigned int loadedAddress = *loadedAddrItr;

                    CONNECT_STATE trigStatus(CONNECT_OFF);
                    bool extStep = false;
                    if (trigStartStatus == CONNECT_ON) {
                        trigStatus = trigStartStatus;
                    } else if (trigStepStatus == CONNECT_ON) {
                        trigStatus = trigStepStatus;
                        extStep = true;
                    }

                    if (waveformForceType != forceType) {
#ifdef DEBUG_WF_FLAG
                        std::cout << "\tForce Type : " << VIForceTypeS(forceType) << std::endl;
#endif
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                        "Waveform force type is different from the force type.",
                                        *pinItr,
                                        "Waveform force type", VIForceTypeS(waveformForceType),
                                        "Pin force type", VIForceTypeS(forceType),
                                        __FILE__, __LINE__);
                        return;
                    }
                    if (waveformRange != forceRange) {
#ifdef DEBUG_WF_FLAG
                        std::cout << "\tForce Range : " << forceRange << std::endl;
#endif
                        bool const isVolt(forceType == VI_FORCE_TYPE::VI_FORCE_V);
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                        "Waveform force range is different from the force range.",
                                        *pinItr,
                                        "Waveform force range", (isVolt ? addUnitForVValue(waveformRange) : addUnitForIValue(waveformRange)),
                                        "Pin force range", (isVolt ? addUnitForVValue(forceRange) : addUnitForIValue(forceRange)),
                                        __FILE__, __LINE__);
                        return;
                    }
                    unsigned int startAddress(0);
                    unsigned int stopAddress(0);
                    if (isOffsetUsed) {
                        startAddress = loadedAddress + offsetM[site];
                        stopAddress = startAddress + samplesM[site] - 1;
                        if (startAddress >= maxSamples) {
                            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                            "The Start waveform address is bigger than or equal to the available memory size.",
                                            *pinItr,
                                            "Start Address",
                                            UnsignedS(startAddress),
                                            "Max Address",
                                            UnsignedS(maxSamples),
                                            __FILE__, __LINE__);
                            return;
                        }
                        if (stopAddress >= maxSamples) {
                            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                            "The Stop waveform address is bigger than or equal to the available memory size.",
                                            *pinItr,
                                            "Stop Address",
                                            UnsignedS(stopAddress),
                                            "Max Address",
                                            UnsignedS(maxSamples),
                                            __FILE__, __LINE__);
                            return;
                        }
                        if (startAddress > stopAddress) {
                            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                            "The Start waveform address is bigger than the Stop waveform address.",
                                            *pinItr,
                                            "Start Address",
                                            UnsignedS(startAddress),
                                            "Stop Address",
                                            UnsignedS(stopAddress),
                                            __FILE__, __LINE__);
                            return;
                        }
                    } else {
                        startAddress = loadedAddress;
                        //            stopAddress = startAddress + VI1MemCfg->GetWaveMemBlkSize( waveformName );
                        stopAddress = startAddress + maxSamples;
                    }

                    csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
                    
                    // The step size shall be in the max increment range according to the force range, or the error is reported.
                    if (extStep && waveform->GetType() == UTL_WAVEFORM_TYPE_RAMP) {
                        const UTL_DSP_RAMP_WAVEFORM *rmpWave(dynamic_cast<UTL_DSP_RAMP_WAVEFORM const *> (waveform));
                        unsigned int incrementRegValue = getRampWaveformIncrementRegValue(rmpWave, pinItr);

                        instrument->stopTimers(sigrefID);
                        instrument->setGenerator(sigrefID, vis16::Off);                                 
                        instrument->visSetGeneratorMode(sigrefID,
                                    vis16::Ramp,
                                    extStep,            // single step
                                    false,              // extDir
                                    true                // forward step
                                    );
                        instrument->visSetGenIncrement(sigrefID, incrementRegValue - 1); // increment is zero based.
                    } 

                    try {
                        if (GetEnableVi1xVis16PrepareWaveformForce0Fix() == false) {
                            if ((waveform->GetType() != UTL_WAVEFORM_TYPE_SINE)) {
                                if (forceType == VI_FORCE_V) {
                                    instrument->setVForce(sigrefID, forceRange, 0.0);
                                    PRforceV->SetCache(instance, 0);
                                } else {
                                    instrument->setIForce(sigrefID, forceRange, 0.0);
                                    PRforceI->SetCache(instance, 0);
                                }
                            }
                        }

                        setPrepareWaveform(waveform,
                                               instrument,
                                               sigrefID,
                                               forceType,
                                               sampleRate,
                                               loopCount,
                                               trigStatus,
                                               extStep,
                                               startAddress,
                                               stopAddress);

                        // update the waveform status to the prepared state
                        waveform->SetStatus((*pinItr).GetPgid(), site, UTL_WAVEFORM_STATUS_PREPARED);
                    }
                    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), site,
                                               propMgr->GetPropertyName(VI_PR_WAVEFORM_PREPARE), UTL_VOID)
                }
            }
        }
        // Next waveform
        waveform = dynamic_cast<UTL_DSP_WAVEFORM *> (waveformMgr->GetNextSelectedWaveform(wItr));
    }
}

void VI1_PR_WAVEFORM_START::Write (const utl_IPinML& pins, const int& value)
{
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    utl_IPinMLIter pinItr;
    ConnectStateM1D trigStartStatuses;
    bool const isSameTrigStartStatus(PRSourceTrigStatusStart->GetScalar(pins, trigStartStatuses));
    ConnectStateM1D trigStepStatuses;
    bool const isSameTrigStepStatus(PRSourceTrigStatusStep->GetScalar(pins, trigStepStatuses));

    if (isSameTrigStartStatus && isSameTrigStepStatus) {
        CONNECT_STATE const trigStartStatus(trigStartStatuses.GetScalarValue());
        CONNECT_STATE const trigStepStatus(trigStepStatuses.GetScalarValue());

        csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_VI1_DRIVER::GetHardwareType()));
        try {
            instrument->stopTimers(sigrefID);
            instrument->setGenerator(sigrefID, vis16::Off);
            instrument->setMGate(sigrefID, vis16::On);
            if (trigStartStatus == CONNECT_OFF && trigStepStatus == CONNECT_OFF)
                instrument->setGenerator(sigrefID, vis16::On);
            else
                instrument->setGenerator(sigrefID, trigStepStatus == CONNECT_ON ? vis16::On : vis16::Timer);
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
                        propMgr->GetPropertyName(VI_PR_WAVEFORM_START), IntS(value))
    } else {
        Region_Timer rt("VI1_PR_WAVEFORM_START::Write site loop", __FILE__, __LINE__, 0);
        utl_IREnumM1DIter trigStartStatusItr(trigStartStatuses, pinItr);
        utl_IREnumM1DIter trigStepStatusItr(trigStepStatuses, pinItr);

        UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
        // loop through active sites and set DMD HW sites
        for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
            // iterate pins for a site
            for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
                CONNECT_STATE const trigStartStatus((CONNECT_STATE) (*trigStartStatusItr));
                CONNECT_STATE const trigStepStatus((CONNECT_STATE) (*trigStepStatusItr));
                csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
                try {
                    instrument->stopTimers(sigrefID);
                    instrument->setGenerator(sigrefID, vis16::Off);
                    instrument->setMGate(sigrefID, vis16::On);
                    if (trigStartStatus == CONNECT_OFF && trigStepStatus == CONNECT_OFF)
                        instrument->setGenerator(sigrefID, vis16::On);
                    else
                        instrument->setGenerator(sigrefID, trigStepStatus == CONNECT_ON ? vis16::On : vis16::Timer);
                }
                UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
                                propMgr->GetPropertyName(VI_PR_WAVEFORM_START), IntS(value))
            }
        }
    }

    try {
        csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_VI1_DRIVER::GetHardwareType()));
        instrument->trigger(sigrefID, 0xff);
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            const int inst((*pinItr).GetInstance());
            PRRippleConnectPath->SetCache(inst, VI_RIPPLE_SOURCE);
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
                    propMgr->GetPropertyName(VI_PR_WAVEFORM_START), UTL_VOID)
}

void VI1_PR_WAVEFORM_STOP::Write( const utl_IPinML& pins, const int& value )
{
    utl_IPinMLIter pinItr;
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_VI1_DRIVER::GetHardwareType()));
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    try {
        instrument->stopTimers(sigrefID);
        instrument->setGenerator(sigrefID, vis16::Off);

        // Force value of the forced type is no longer valid, mark dirty
        VIForceTypeM1D forceTypes;
        if (PRforceType->GetScalar(pins, forceTypes)) {
            if (forceTypes.GetScalarValue() == VI_FORCE_V)
                PRforceV->SetCacheDirty(pins);
            else
                PRforceI->SetCacheDirty(pins);
        } else {
            utl_IPinMLIter pinItr;
            utl_IREnumM1DIter forceTypeItr(forceTypes, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                const VI_FORCE_TYPE forceType((VI_FORCE_TYPE) (*forceTypeItr));
                const int inst((*pinItr).GetInstance());
                if (forceType == VI_FORCE_V)
                    PRforceV->SetCacheDirty(inst);
                else
                    PRforceI->SetCacheDirty(inst);
            }
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
                    propMgr->GetPropertyName(VI_PR_WAVEFORM_STOP), IntS(value))
}

bool VI1_PR_WAVEFORM_DELETE::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    return UTL_VI_WAVEFORM_DELETE_TASK == ((const UTL_VI_WAVEFORM_DELETE_STRUCT&) value).Task;
}

bool VI1_PR_WAVEFORM_DELETE::deleteWaveformMem(const utl_IPinML& pins, const std::string &waveformName)
{
	utl_IPinMLIter pinItr;
	bool retVal = true;
	for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
		const int inst((*pinItr).GetInstance());
        if (!VI1MemCfg->DeleteWaveformMem(inst, waveformName)) {
            retVal = false;
        } else {
            VI1MemCfg->ChangeReqWaveMem(inst);
        }
	}
	return retVal;
}

void VI1_PR_WAVEFORM_DELETE::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_VI_WAVEFORM_DELETE_STRUCT& st = (const UTL_VI_WAVEFORM_DELETE_STRUCT&) value;
    //utl_IPinMLIter pinItr;
    VISWaveformMgr *pWaveMgr = VISWaveformMgr::getInstance();
    
    // delete waveform image only ?
    switch (st.Task) {
        case UTL_VI_WAVEFORM_DELETE_TASK: {
            UTL_DSP_WAVEFORM * waveform(st.Waveform);
            try {
                const std::string waveformName(waveform->GetName());
                pWaveMgr->deleteWaveform( waveformName );
                deleteWaveformMem(pins, waveformName);
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
                                    "Waveform Name", StringS(waveform->GetName()) )
        }
        break;

        default:
        break;
    }
}

void VI1_PR_WAVEFORM_SETUP_READ::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_VI_WAVEFORM_SETUP_READ_STRUCT& st = (const UTL_VI_WAVEFORM_SETUP_READ_STRUCT&) value;
    utl_IPinMLIter pinItr;
    /*
    const UTL_VI_WAVEFORM_SETUP_READ_STRUCT& st = (const UTL_VI_WAVEFORM_SETUP_READ_STRUCT&) value;
    utl_IPinMLIter pinItr;
    UTL_DSP_WAVEFORM * utlDspWaveform(st.Waveform);
    VISWaveformMgr    *pWaveMgr  = VISWaveformMgr::getInstance();
    CSC::DMD:VISWaveform *wf     = pWaveMgr->getWaveform( utlDspWaveform->GetName() );
    if( wf == 0 ) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                "Unable to find the waveform name",
                NO_SITES,
                StringS("utlDspWaveform->GetName()"),
                __FILE__, __LINE__);
    }
    */
    
    switch (st.Task) {
        case UTL_VI_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK: {
            // get sample rate from waveform
            const FloatM sampleRateM((st.Waveform)->GetSampleRate());
            
            // loop pins and data
            utl_IRWFloatM1DIter sampleRateItr(st.SampleRate, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                *sampleRateItr = sampleRateM[(*pinItr).GetSite()];
#ifdef HW_DEBUG
                cout << "sampleRate= " << *sampleRateItr << endl;
#endif
            }
            break;
        }
        case UTL_VI_WAVEFORM_SETUP_READ_RANGE_TASK: {
            // get sample rate from waveform
            const FloatM rangeM((st.Waveform)->GetRange());
            
            // loop pins and data
            utl_IRWFloatM1DIter rangeItr(st.Range, pinItr);
            for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
                *rangeItr = rangeM[(*pinItr).GetSite()];
#ifdef HW_DEBUG
                cout << "range= " << *rangeItr << endl;
#endif
            }
            break;
        }
        default:
        break;
    }
}

bool VI1_PR_WAVEFORM_SETUP_READ::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_WAVEFORM_SETUP_READ_STRUCT& st = (const UTL_VI_WAVEFORM_SETUP_READ_STRUCT&) value;
    const UTL_DSP_WAVEFORM * utlDspWaveform(st.Waveform);
    VISWaveformMgr    *pWaveMgr  = VISWaveformMgr::getInstance();
    CSC::DMD::VISWaveform *wf     = pWaveMgr->getWaveform( utlDspWaveform->GetName() );
    if ( wf == 0 ) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unable to find the waveform name",
                    NO_SITES, StringS(utlDspWaveform->GetName()), __FILE__, __LINE__);
        return false;
    }
    return true;
}

VI1_MEM_CFG *VI1_MEM_CFG::getInstance(int maxResources)
{
    static VI1_MEM_CFG vi1MemCfg(maxResources);
    return &vi1MemCfg;
}

VI1_MEM_CFG::VI1_MEM_CFG(int maxResources) : maxResources(maxResources)
{
    m_uiWaveMem = new unsigned int[maxResources];
    m_uiMeasMem = new unsigned int[maxResources];
    m_uiSampMem = new unsigned int[maxResources];
    m_uiTMUMem = new unsigned int[maxResources];
    
    m_reqWaveMem = new unsigned int[maxResources];
    m_reqMeasMem = new unsigned int[maxResources];
    m_reqSampMem = new unsigned int[maxResources];
    m_reqTMUMem = new unsigned int[maxResources];
    
    m_mapWaveMem = new std::map<std::string, VI1_WAVEMEM_CFG*>[maxResources];
    
    for (int idx = 0; idx < maxResources; ++idx) {
        m_uiWaveMem[idx] = VI1_WAVEFORM_MEM_DFLT_SIZE;
        m_uiMeasMem[idx] = VI1_MEASURE_MEM_DFLT_SIZE;
        m_uiSampMem[idx] = VI1_SAMPLE_MEM_DFLT_SIZE;
        m_uiTMUMem [idx] = VI1_TMU_MEM_DFLT_SIZE;
        
        m_reqWaveMem[idx] = 0;
        m_reqMeasMem[idx] = VI1_MEASURE_MEM_DFLT_SIZE;
        m_reqSampMem[idx] = VI1_SAMPLE_MEM_DFLT_SIZE;
        m_reqTMUMem [idx] = 0;
    }
}

VI1_MEM_CFG::~VI1_MEM_CFG()
{
    for ( int ii = 0; ii < maxResources; ++ii ) {
        ClearWaveMem(ii);
    }
    
    delete [] m_uiWaveMem;
    delete [] m_uiMeasMem;
    delete [] m_uiSampMem;
    delete [] m_uiTMUMem;
    
    delete [] m_reqWaveMem;
    delete [] m_reqMeasMem;
    delete [] m_reqSampMem;
    delete [] m_reqTMUMem;
    
    delete [] m_mapWaveMem;
}

void VI1_MEM_CFG::ClearWaveMem(int instance)
{
    std::map<std::string, VI1_WAVEMEM_CFG *>::iterator iter;
    for ( iter = m_mapWaveMem[instance].begin(); iter != m_mapWaveMem[instance].end(); ++iter ) {
        delete iter->second;
    }
    m_mapWaveMem[instance].clear();
    m_reqWaveMem[instance] = 0;
}

bool VI1_MEM_CFG::DeleteWaveformMem( int inst, const std::string &waveformName )
{
    std::map<std::string, VI1_WAVEMEM_CFG *>::iterator iter;
    iter = m_mapWaveMem[inst].find( waveformName );
    if ( iter != m_mapWaveMem[inst].end() ) {
        delete iter->second;
        m_mapWaveMem[inst].erase( iter );
        return true;
    }
    return false;
}

void VI1_MEM_CFG::ChangeReqWaveMem(int instance)
{
    unsigned int waveMaxAddr = 0;
    std::map<std::string, VI1_WAVEMEM_CFG *>::const_iterator iter;
    
    for ( iter = m_mapWaveMem[instance].begin(); iter != m_mapWaveMem[instance].end(); ++iter ) {
        unsigned int currentWaveMaxAddr = iter->second->m_uiCurrLoc + iter->second->m_uiSize;
        if ( waveMaxAddr < currentWaveMaxAddr ) {
            waveMaxAddr =  currentWaveMaxAddr - 1;
        }
    }
    m_reqWaveMem[instance] = (waveMaxAddr & 0x1c00) + 0x400;
}

bool VI1_MEM_CFG::GetNextLoc( const int instance, const std::string &waveformName,
                              unsigned int uiWaveSize, unsigned int &uiNextLoc )
{
    std::map<std::string, VI1_WAVEMEM_CFG *>::const_iterator iter;
    uiNextLoc = 0;
    if ( m_mapWaveMem[instance].find( waveformName ) != m_mapWaveMem[instance].end() ) {
        // waveform name has been used
        return false;
    }
    
    for ( iter = m_mapWaveMem[instance].begin(); iter != m_mapWaveMem[instance].end(); ++iter ) {
        if ( iter == m_mapWaveMem[instance].begin() )
            uiNextLoc = iter->second->m_uiCurrLoc + iter->second->m_uiSize;
        else {
            if ( uiNextLoc < (iter->second->m_uiCurrLoc + iter->second->m_uiSize) ) {
                uiNextLoc=  iter->second->m_uiCurrLoc + iter->second->m_uiSize;
            }
        }
    }
    
    if ( (uiNextLoc+ uiWaveSize) > VI1_MAX_WAVEFORM_SIZE ) {
        // gcov: unreachable code. Because VIS16_PR_WAVEFORM_LOAD --> PRWaveSamples->Validate will return false, and report "Value out of range" error.
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "The Stop waveform address is bigger than the available memory size.",
                        UTL_VOID,
                        NO_SITES,
                        "Stop Address",
                        UnsignedS(uiNextLoc+ uiWaveSize),
                        "Memory Size",
                        UnsignedS(VI1_MAX_WAVEFORM_SIZE),
                        __FILE__,
                        __LINE__);
        return false;
    }
    
    return true;
}

bool VI1_MEM_CFG::LoadWaveInstance(const int instance, const std::string &waveformName,
                                   vis16::CSCVIS16Waveforms waveformGenType, unsigned int uiWaveSize,
                                   unsigned int uiNextLoc, bool &bWaveCfgChanged)
{
    if (uiNextLoc + uiWaveSize > VI1_MAX_WAVEFORM_SIZE) {
        // gcov: unreachable code. Because VIS16_PR_WAVEFORM_LOAD --> PRWaveSamples->Validate will return false, and report "Value out of range" error.
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "The Stop waveform address is bigger than the available memory size.",
                        UTL_VOID,
                        NO_SITES,
                        "Stop Address",
                        UnsignedS(uiNextLoc+ uiWaveSize),
                        "Memory Size",
                        UnsignedS(VI1_MAX_WAVEFORM_SIZE),
                      __FILE__,
                      __LINE__);
        return false;
    }
    
    // insert waveform
    bWaveCfgChanged = false;
    VI1_WAVEMEM_CFG *pCfg = new VI1_WAVEMEM_CFG( uiNextLoc, uiWaveSize, waveformGenType );
    m_mapWaveMem[instance].insert( std::pair<std::string, VI1_WAVEMEM_CFG *> (waveformName, pCfg) );
    
    m_reqWaveMem[instance] = ((uiNextLoc + uiWaveSize - 1) & 0x1c00) + 0x400;
    int requiredMem = m_reqWaveMem[instance] - m_uiWaveMem[instance];
    if (requiredMem <= 0)
        return true;
    
    bWaveCfgChanged = true;
    int extraMem = VI1_TOTAL_MEM_SIZE - m_uiMeasMem[instance] - m_uiSampMem[instance];
    while (m_reqWaveMem[instance] > extraMem) {
        if (m_uiMeasMem[instance] > m_reqMeasMem[instance]) {
            m_uiMeasMem[instance] = m_reqMeasMem[instance];
        } else if (m_uiSampMem[instance] > m_reqSampMem[instance]) {
            m_uiSampMem[instance] = m_reqSampMem[instance];
        } else if (m_uiMeasMem[instance] > VI1_MEASURE_MEM_DFLT_SIZE) {
            m_uiMeasMem[instance] = VI1_MEASURE_MEM_DFLT_SIZE;
        } else {
            m_uiSampMem[instance] = VI1_SAMPLE_MEM_DFLT_SIZE;
            break;
        }
        extraMem = VI1_TOTAL_MEM_SIZE - m_uiMeasMem[instance] - m_uiSampMem[instance];
    }
    
    m_uiWaveMem[instance] = m_reqWaveMem[instance];
    return true;
}

bool VI1_MEM_CFG::setSamplesCfg(int instance, unsigned int measSamples, unsigned int samplesAverageCount,
                                CONNECT_STATE trigStepStatus, bool &bMemCfgChanged)
{
	bMemCfgChanged = false;

	if (trigStepStatus == CONNECT_OFF)
		m_reqSampMem[instance] = (measSamples == 0) ? 0x400 : (((measSamples - 1) & 0x1c00) + 0x400);
	else
		m_reqSampMem[instance] = ((samplesAverageCount - 1) & 0x1c00) + 0x400;

	int requiredMem = m_reqSampMem[instance] - m_uiSampMem[instance];
    if (requiredMem > 0) {
		bMemCfgChanged = true;
		int extraMem = VI1_TOTAL_MEM_SIZE - m_uiWaveMem[instance] - m_uiMeasMem[instance];
        while (m_reqSampMem[instance] > extraMem) {
            if (m_uiWaveMem[instance] > m_reqWaveMem[instance]) {
                m_uiWaveMem[instance] = m_reqWaveMem[instance];
            } else if (m_uiMeasMem[instance] > m_reqMeasMem[instance]) {
                m_uiMeasMem[instance] = m_reqMeasMem[instance];
            } else if (m_uiMeasMem[instance] > VI1_MEASURE_MEM_DFLT_SIZE) {
                m_uiMeasMem[instance] = VI1_MEASURE_MEM_DFLT_SIZE;
            } else {
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                "Samples number is bigger than the available Sample memory size.",
                                NO_SITES,
                                UnsignedS(m_reqSampMem[instance]),
                                __FILE__,
                                __LINE__);
                    return false;
            }
            extraMem = VI1_TOTAL_MEM_SIZE - m_uiWaveMem[instance] - m_uiMeasMem[instance];
        }
        m_uiSampMem[instance] = m_reqSampMem[instance];
    }

    if (trigStepStatus == CONNECT_ON) {
		m_reqMeasMem[instance] = (measSamples == 0) ? 0x400 : (((measSamples * 2 - 1) & 0x1c00) + 0x400);
		int requiredMem = m_reqMeasMem[instance] - m_uiMeasMem[instance];
		if (requiredMem <= 0)
			return true;

		bMemCfgChanged = true;
		int extraMem = VI1_TOTAL_MEM_SIZE - m_uiWaveMem[instance] - m_uiSampMem[instance];
        while (m_reqMeasMem[instance] > extraMem) {
            if (m_uiWaveMem[instance] > m_reqWaveMem[instance]) {
                m_uiWaveMem[instance] = m_reqWaveMem[instance];
            } else if (m_uiSampMem[instance] > m_reqSampMem[instance]) {
                m_uiSampMem[instance] = m_reqSampMem[instance];
            } else {
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                "Samples number is bigger than the available Measure memory size.",
                                NO_SITES,
                                UnsignedS(m_reqMeasMem[instance]),
                                __FILE__,
                                __LINE__);
                return false;
            }
            extraMem = VI1_TOTAL_MEM_SIZE - m_uiWaveMem[instance] - m_uiSampMem[instance];
        }
        m_uiMeasMem[instance] = m_reqMeasMem[instance];
    }

    return true;
}

unsigned int VI1_MEM_CFG::GetWaveMemStartLoc( const int instance, const std::string &waveformName )
{
    std::map<std::string, VI1_WAVEMEM_CFG *>::const_iterator iter;
    unsigned int uiMemLoc = 0;
    iter = m_mapWaveMem[instance].find( waveformName );
    if ( iter != m_mapWaveMem[instance].end() ) {
        uiMemLoc = iter->second->m_uiCurrLoc;
    }
    return uiMemLoc;
}

unsigned int VI1_MEM_CFG::GetWaveMemBlkSize( int instance, const std::string &waveformName )
{
    std::map<std::string, VI1_WAVEMEM_CFG *>::const_iterator iter;
    unsigned int uiMemSize = 0;
    iter = m_mapWaveMem[instance].find( waveformName );
    if ( iter != m_mapWaveMem[instance].end() ) {
        uiMemSize = iter->second->m_uiSize;
    }
    return uiMemSize;
}

unsigned int VI1_MEM_CFG::GetWaveMemSize( int instance )
{
	return m_uiWaveMem[instance];
}

unsigned int VI1_MEM_CFG::GetMeasMemSize( int instance )
{
	return m_uiMeasMem[instance];
}

unsigned int VI1_MEM_CFG::GetSampMemSize( int instance )
{
	return m_uiSampMem[instance];
}

bool VI1_MEM_CFG::isValidMeasMem( int instance )
{
	return (m_uiMeasMem[instance] >= m_reqMeasMem[instance]);
}

bool VI1_MEM_CFG::isValidSampMem( int instance )
{
	return (m_uiSampMem[instance] >= m_reqSampMem[instance]);
}

/*******************************************************
*****              Ripple Section                   ****
*******************************************************/

bool VI1_PR_CONNECT_RIPPLE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    const UTL_VI_CONNECT_RIPPLE_STRUCT& st = (const UTL_VI_CONNECT_RIPPLE_STRUCT&)value;
    switch (st.Task) {
        case UTL_VI_DISCONNECT_RIPPLE_TASK:
        break;
        case UTL_VI_CONNECT_RIPPLE_TASK: {
            if (!PRRippleConnectPath->Validate(pins, st.Path) ||
                    !PRRippleMode->Validate(pins, st.Mode)) {
                return false;
            }
        break;
        }
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (VI1_PR_CONNECT_RIPPLE_SETUP)",
                            NO_SITES,
                            UTL_VOID,
                            __FILE__, __LINE__);
        return false;
    }
    return true;
}

void VI1_PR_CONNECT_RIPPLE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    const UTL_VI_CONNECT_RIPPLE_STRUCT& st = (const UTL_VI_CONNECT_RIPPLE_STRUCT&) value;
    switch (st.Task) {
        case UTL_VI_CONNECT_RIPPLE_TASK:
            break;
        case UTL_VI_DISCONNECT_RIPPLE_TASK: {
            utl_IPinMLIter pinIter;
            CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
            if (!instrument) {
              std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
              return;
            }
            csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_VI1_DRIVER::GetHardwareType()));
            try {
                instrument->setMGate(sigrefID, vis16::Off);
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
                            "VI1_PR_DISCONNECT_RIPPLE_TASK", StringS("DISCONNECT_RIPPLE") )

            for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
                const int inst((*pinIter).GetInstance());
                PRRippleConnectPath->SetCache(inst, VI_RIPPLE_DISCONNECTED);
            }
            break;
        }
        default:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "Unsupported API (VI1_PR_CONNECT_RIPPLE_SETUP)",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
            break;
    }
}

// Misc
void VI1_PR_WAIT::Read (const utl_IPinML& pins, BoolM1D& value)
{
    CSCVIS16Type *vis16TypePtr = dynamic_cast<CSCVIS16Type *>(VI_VI1_DRIVER::GetInstrumentPtr());
    if (!vis16TypePtr) {
        std::cout << __FILE__ << ": " << __LINE__ << ": VI1_PR_WAIT::Read called for an undefined instrument type" << std::endl;
        return;
    }
    utl_IPinMLIter pinItr;
    utl_IRWBoolM1DIter valueItr(value, pinItr);
    UTL_DMDSites sites(vis16TypePtr); // dmd active sites will be restored in ~UTL_DMDSites
    const double userTimeoutS(PRTimeout->GetCache());
    double timeoutS(userTimeoutS);
    LTXC::Cosmos::CpuTickTime startTime;
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        int const dmdSite = UTL_DMDSites::getDMDSite(site);
        for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
            int const inst((*pinItr).GetInstance());
            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            CONNECT_STATE const trigStepStatus(PRMeasureTrigStatusStep->GetCache(inst));
            bool completed(false);
            while(!completed) {
            
                // VI.Wait == true indicates that a timeout has occurred, i.e. waitForMeasurementCompletion returned false
                bool timedOut = (false == vis16TypePtr->waitForMeasurementCompletion(sigrefID, dmdSite, timeoutS));
                if(timedOut) {
                    *valueItr = true;
                    completed = true;
                }
                else if (trigStepStatus == CONNECT_OFF) {
                    *valueItr = false;
                    completed = true;
                }
                else {
                    csc::UINT32 measCount = 0;
                    vis16TypePtr->getMeasCount(sigrefID, dmdSite, measCount);
                    if(measCount >= PRMeasSamples->GetCache(inst)) {
                      *valueItr = false;
                      completed = true;
                    }
                    usleep(5000); // Allow enough time for CpuTickTime to update
                }
                double elapsedTime = LTXC::Cosmos::CpuTickTime().time(startTime); 
                if((!completed) && (elapsedTime >= userTimeoutS)) {
                    timeoutS = 0.0;
                    *valueItr = true;
                    completed = true;
                }
                else {
                    timeoutS = std::max(userTimeoutS-elapsedTime, 0.0);
                }
            }
        }
    }
}

void VI1_PR_WAIT_FOR_CHARGE::Read (const utl_IPinML& pins, BoolM1D& value)
{
    utl_IPinMLIter pinItr;
    utl_IRWBoolM1DIter valueItr (value, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        (*valueItr) = false;
}

void VI1_PR_ALARM_STATUS::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
	// ReadAlarms extended with an AlarmToClear mask and as a result
	// *_PR_ALARM_STATUS properties became the UTL_PROPERTY_STRUCT_PINML properties
	// SPR_150609 - Osprey: Transient Detection
{
    CSCInstrumentType *instrument = VI_VI1_DRIVER::GetInstrumentPtr();
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    UTL_VI_READALARM_STRUCT& st = (UTL_VI_READALARM_STRUCT&) value;
    st.Alarms = UTL::VI_ALARM_NONE;
    int alarmToClear = st.AlarmsToClear;
    utl_IPinMLIter        pinItr;
    utl_IRWIntM1DIter resultItr(st.Alarms, pinItr);
#ifdef VI1_DEBUG_ALARMS
    char *tmp(getenv("VI1_DEBUG_READ_ALARMS"));
    if ( NULL != tmp )
        std::cout << " VI1_PR_ALARM_STATUS::Read()" << std::endl;
#endif
    
    UTL_DMDSites dmd_sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    for (SITE site = dmd_sites.begin(); !dmd_sites.atEnd(); site = dmd_sites.next()) {
        for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
            try {
                csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
                
                // Alarm bits for VI1(VI1) hardware
                // VIS_CURRENT_CLAMP     = 0x1  RDL says Pos Clamp Alarm
                // VIS_VOLTAGE_CLAMP     = 0x2  RDL says Neg Clamp Alarm
                // VIS_TEMPERATURE_ALARM = 0x4
                // VIS_ADC_OVERFLOW      = 0x8
                // VIS_ADC_UNDERFLOW     = 0x10
                unsigned int regVal = instrument->getAlarmStatus( sigrefID );
                if (isSim())
                    regVal = 0x0;
#ifdef VI1_DEBUG_ALARMS
                if ( NULL != tmp ) {
                    utl_PinM pin(utl_PinM::GetInternal(UTL_GetPinMFromPgid((*pinItr).GetPgid())));
                    std::cout << "  Pin : " << pinItr->GetPinName() << ", Site[" << pinItr->GetSite()
                            << "], ChanName[" << pin.GetChannelName(pinItr->GetSite())
                            << "], Alarm Status = " << hex << regVal << dec << std::endl;
                }
#endif
                unsigned int alarm_temp  = (regVal & 0x4) ? VI_ALARM_TEMP  : 0;
                unsigned int alarm_clamp = (regVal & 0x3) ? VI_ALARM_CLAMP : 0;
                if ( 0 != alarm_clamp ) {
                    if (regVal & 1) alarm_clamp |= VI_ALARM_CLAMP_MAX;
                    if (regVal & 2) alarm_clamp |= VI_ALARM_CLAMP_MIN;
                }
                // Alarm bit for UTL syntax
                // VI_ALARM_CLAMP_MAX   =  0x1
                // VI_ALARM_CLAMP_MIN   =  0x2
                // VI_ALARM_CLAMP       =  0x4
                // VI_ALARM_DUTY_CYCLE  =  0x8
                // VI_ALARM_GATE        =  0x10
                // VI_ALARM_UNDERCURRENT=  0x20
                // VI_ALARM_TEMP        =  0x30
                // VI_ALARM_NONE        =  0x0
                
                *resultItr = alarm_clamp | alarm_temp;
                if (alarmToClear & (VI_ALARM_CLAMP_MAX + VI_ALARM_CLAMP_MIN + VI_ALARM_CLAMP + VI_ALARM_TEMP))
                instrument->resetAlarms( sigrefID );
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), site,
                                propMgr->GetPropertyName(VI_PR_ALARM_STATUS), UTL_VOID )
        }
    }
}

void VI1_PR_DUTY_CYCLE_CREDIT::Read(const utl_IPinML& pins, FloatM1D& value)
{
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter creditItr (value, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        (*creditItr) = VI1_DEFAULT_DUTY_CYCLE_CREDIT;
}

void VI1_PR_INITIALIZE::Write (const utl_IPinML& pins, const int& value)
{
    CSCInstrumentType *instrument(VI_VI1_DRIVER::GetInstrumentPtr());
    if (!instrument) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Error null CSCInstrumentType" << std::endl; //throw error
        return;
    }
    int val(value);
    bool abusDelayNeeded(false);
    utl_IPinMLIter pinItr;
    
    UTL_DMDSites sites(instrument);
    
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HWContext::ResourcePusher rPusher(hwc, pins.GetFilteredTesterBusResource());
    Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
    Core::SitelessHwResource dconForceRsrcs; // all force resources to be disconnected.
    Core::SitelessHwResource dconSenseRsrcs; // all sense resources to be disconnected.
    
    VI1_PR_MTX_STATE *VI1prMtxState(getPrMtxState());
    UTL_PROPERTY_PINBASE_INDEXER const &mtxIndexer(VI1prMtxState->GetIndexer());

#ifdef DEBUG_FLAG
    std::cout << "\t #### VI1_PR_INITIALIZE::Write" << std::endl;
#endif

    // get signal per pin
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        // iterate pins for a site
        int const dmdSite = UTL_DMDSites::getDMDSite(site);
        for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
            int inst(pinItr->GetInstance());
            unsigned int const gangMultiplier(getGangMultiplier(*pinItr));
            Core::ResourceItem const &rItm(pinItr->GetTesterBusResourceItem());
#ifdef  DEBUG_FLAG
            int pgid(pinItr->GetPgid());
            utl_PinM pin(utl_PinM::GetInternal(UTL_GetPinMFromPgid(pgid)));
            std::cout << "   Pin : " << pinItr->GetPinName() << ", Pgid[" << pgid << "], Site[" << pinItr->GetSite()
                    << "], Instance[" << inst << "], RsrcItemId[" << rItm.getRsrcNum()
                    << "], ChanName[" << pin.GetChannelName(pinItr->GetSite())
                    << "], GangMultiplier[" << gangMultiplier
                    << "], InstrRelativeId[" << rItm.getInstrRelativeId() << "], InstrName[" << pin.GetInstrumentNames() << "]" << std::endl;
#endif

            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            try {
                setInit(instrument, sigrefID, dmdSite);
            
                if ( CONNECT_ON == Vi1ConnectStateABUS->GetCache(inst) ) {
                    // Disconnect the ABUS
                    unsigned int slot = (*pinItr).GetBoardSlot();
                    unsigned int channel = (*pinItr).GetBoardChannel();
                    CSCVIS16Type *instr = (CSCVIS16Type *)instrument;
                    //                               HF,  HS,  Hg,  LF,  LS,  LG
                    instr->setDMMToCalSBus   (slot, Off, Off, Off, Off, Off, Off);
                    instr->setDMMCalSToCalBus(slot, Off, Off, Off, Off, Off, Off);
                    instr->setChannelToCalBus(slot, channel, Off, Off,  Off, Off, false);
                    abusDelayNeeded = true;
                    Vi1ConnectStateABUS->SetCache(inst, CONNECT_OFF);
                }
            
                // Config
                PRConfigMode->SetCache(inst, VI_CONFIG_CONTINUOUS);
                PRConfigV->SetCache(inst, VI1_MAX_VOLTAGE);
                
                // Connect
                PRconnectPath->SetCache(inst, UTL::VI_DISCONNECTED);
                PRconnectModeHs->SetCache(inst, VI_MODE_LOCAL);
                PRconnectModeLs->SetCache(inst, VI_MODE_LOCAL);
                
                PRGateState->SetCache(inst, VI_GATE_OFF_LOZ);
                
                // Clamp/Force
                PRforceVclampMin->SetCache(inst, VI1_DEFAULT_VCLAMP_MIN);
                PRforceVclampMax->SetCache(inst, VI1_DEFAULT_VCLAMP_MAX);
                PRforceIclampMin->SetCache(inst, gangMultiplier * VI1_MIN_CURRENT);
                PRforceIclampMax->SetCache(inst, gangMultiplier * VI1_MAX_CURRENT);
                PRforceType->SetCache(inst, VI_FORCE_V);
                PRforceVrange->SetCache(inst, VI1_DEFAULT_VRANGE); // 20V
                PRforceIrange->SetCache(inst, gangMultiplier * VI1_MAX_IRANGE); // 300mA
                PRforceV->SetCache(inst, 0.0);
                PRforceI->SetCache(inst, 0.0);
                
                // Compensation
                PRCompVType->SetCache(inst, VI_COMP_MIN_SETTLING_TIME);
                PRCompVCLoad->SetCache(inst, VI1_MIN_CLOAD);
                PRCompBandWidth_freq->SetCache(inst, VI1_DEF_BANDW_FREQ);
                
                // Measure
                PRInvalidMeasValue->SetCache(inst, VI1_INVALID_MEAS_VALUE);
                PRMeasVRange->SetCache(inst, VI1_DEFAULT_VRANGE);
                PRMeasVdiffRange->SetCache(inst, VI1_MAX_DIFF_VFORCE);
                PRMeasIRange->SetCache(inst, gangMultiplier * VI1_MAX_IRANGE);
                PRMeasSamples->SetCache(inst, VI1_MIN_MEASURE_SAMPLES);
                PRMeasureSamplesAverageCount->SetCache(inst, VI1_MIN_MEASURE_SAMPLES);
                PRMeasDelay->SetCache(inst, VI1_MIN_MEASURE_DELAY);
                PRMeasFilterType->SetCache(inst, UTL::VI_FILTER_BYPASS);
                PRMeasFilterFreq->SetCache(inst, VI1_MAX_MEASURE_BANDWIDTH);
                PRMeasMode->SetCache(inst, VI_MEASURE_AVERAGE);
                PRMeasType->SetCache(inst, VI_MEASURE_I);
                
                // Trigger
                PRMeasureTrigStatusStart->SetCache(inst, CONNECT_OFF);
                PRMeasureTrigStatusStep->SetCache(inst, CONNECT_OFF);
                PRMeasureTrigSyncRefStart->SetCache(inst, emptyStr);
                PRMeasureTrigSyncRefStep->SetCache(inst, emptyStr);
                PRMeasureTrigSyncRefLineStart->SetCache(inst, INVALID_SYNCREF_LINE);
                PRMeasureTrigSyncRefLineStep->SetCache(inst, INVALID_SYNCREF_LINE);
                
                PRSourceTrigStatusStart->SetCache(inst, CONNECT_OFF);
                PRSourceTrigStatusStep->SetCache(inst, CONNECT_OFF);
                PRSourceTrigSyncRefStart->SetCache(inst, emptyStr);
                PRSourceTrigSyncRefStep->SetCache(inst, emptyStr);
                PRSourceTrigSyncRefLineStart->SetCache(inst, INVALID_SYNCREF_LINE);
                PRSourceTrigSyncRefLineStep->SetCache(inst, INVALID_SYNCREF_LINE);
                
                // Ripple
                PRRippleConnectPath->SetCache(inst, VI_RIPPLE_DISCONNECTED);
                
                int instance = mtxIndexer.GetPinInstance( *pinItr );
#ifdef DEBUG_FLAG
                std::cout << "Initialize: instance " << inst << " => " << instance << std::endl;
#endif
                VI1prMtxState->SetCache(instance, NO_MATRIX_PATH); // update the cache   HF,HS instMTX
                
                // Accumulate the force and sense SMUX resources to be disconnected
                int insRelId(rItm.getInstrRelativeId());
                int mtxHwId(Phoenix::VI1_MatrixDefines::calcMatrixId(insRelId) + rItm.getInstrInfo().getBaseRsrc());
                const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
                Core::SitelessHwResource tmpRsrc(rMgr.getResourceItem(mtxHwId + Phoenix::VI1_MatrixDefines::HSRsrcOffs)); // Get tracking HiSense resource
                dconForceRsrcs |= mtxRItem;
                dconSenseRsrcs |= tmpRsrc; // sns is both Hi/Lo
                if ( 1 < gangMultiplier ) {
                    int insRelIdGang(insRelId + 1);//Phoenix::VI1_MatrixDefines::PortSize
                    int mtxHwIdGang(Phoenix::VI1_MatrixDefines::calcMatrixId(insRelIdGang) + rItm.getInstrInfo().getBaseRsrc());
                    const Core::ResourceItem &mtxRItemGang(rMgr.getResourceItem(mtxHwIdGang));
                    Core::SitelessHwResource tmpRsrcGang(rMgr.getResourceItem(mtxHwIdGang + Phoenix::VI1_MatrixDefines::HSRsrcOffs)); // Get tracking HiSense ganged resource
                    dconForceRsrcs |= mtxRItemGang;
                    dconSenseRsrcs |= tmpRsrcGang;
                }
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
            propMgr->GetPropertyName(VI_PR_INITIALIZE), IntS(val))
        }
    }

    if ( abusDelayNeeded )
        DelayManager->QueueSystemDelay(VI1_RLY_OFF_DLY_MAX);
    
    // open all SmartMatrix relays for the requested pins
    Core::Register &reg(hwc.getRegister());
    Core::SitelessHwResource mtxNsRsrc;
    
    for (Core::SegmentRsrcIter segItr(dconSenseRsrcs); !segItr.atEnd(); ++segItr) {
        mtxNsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
        reg.setResource(mtxNsRsrc); // Point to desired sense relays
        reg.write(PHX_VI1x::SPIBUS::SMTX::RLY, OpenAllMtxNodeRelays); // Open sense relays first
        // Force the SMUX FPGA to wait for the sense relays to settle before proceeding to open the force relays
        reg.write(PHX_VI1x::SPIBUS::SMTX::WAIT, 1);
    }
    for (Core::SegmentRsrcIter segItr(dconForceRsrcs); !segItr.atEnd(); ++segItr) {
        mtxNsRsrc = *segItr; // Convert to a siteless resource to talk to HW.
        reg.setResource(mtxNsRsrc); // Point to desired force relays
        reg.write(PHX_VI1x::SPIBUS::SMTX::RLY, OpenAllMtxNodeRelays); // Open force relays
        //reg.write(PHX_VI1x::SPIBUS::SMTX::WAIT, 1);
    }
    if ( !dconForceRsrcs.empty() || !dconSenseRsrcs.empty() ) {
        Core::HwStatus::TagPtr tag(reg.getTag(0));
        if (!hwc.isSimMode())
            tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
        hwc.usDelay() |= tag.get();
        hwc.usDelay().wait();
    }
}

void VI1_PR_INITIALIZE::setInit(CSCInstrumentType *instrument, csc::SignalID const & sigrefID, const int dmdSite)
{
    instrument->open(sigrefID, CSC::DMD::VIS_KELVIN_LINK);
    instrument->disconnect(sigrefID);
    DelayManager->QueueSystemDelay(VI1_RLY_OFF_DLY_TYP);
    instrument->gateOff(sigrefID);
    // fix fix fix ??? Need gateDelay from GATE timer
    double gateDelay    = 0.0;
    instrument->setVGateTimer(sigrefID, gateDelay, VI1_MIN_GATE_TIME, vis16::T_Soft);
    instrument->setIGateTimer(sigrefID, gateDelay, VI1_MIN_GATE_TIME, vis16::T_Soft);
    
  // set voltage and force values
    instrument->setVForce(sigrefID, VI1_DEFAULT_VRANGE, 0.0);
    
    double delay(instrument->setIClampNoWait(sigrefID, VI1_MAX_IRANGE, VI1_MAX_CURRENT, VI1_MIN_CURRENT));
    // Begin: This code should be removed when VI1 FPGA is fixed
    if (delay > 0.0) {
    // cannot do register read in to middle of sequence recording
        if (! UTL_STORED_STATES_MANAGER::GetStoredStatesManager()->IsSequenceRecording()) {
            // Need a dummy read to flush out the previous write before delay
            double range(0.0);
            instrument->getIClampRange(sigrefID, range);
        }
        DelayManager->Wait(delay);
    }
    // End: This code should be removed when VI1 FPGA is fixed
    
    // Measure
    instrument->stopTimers(sigrefID);  // stop waveform
    instrument->setMeasSampleCount(sigrefID, VI1_MIN_MEASURE_SAMPLES, CSC::DMD::SAMPLE_AVERAGE);
    instrument->setSampleFrequency( sigrefID, VI1_MAX_MEASURE_BANDWIDTH );
    instrument->setDelay( sigrefID, 0 ); // ADC delay
    instrument->setMeasFilter( sigrefID, VIS16_NO_FILTER );
    instrument->setMeasMode(sigrefID, CSC::DMD::MEAS_CURRENT);
    
    // Ripple
    instrument->setMGate(     sigrefID, vis16::Off );
    instrument->setGenerator( sigrefID, vis16::Off );
    
    // Compensation
    instrument->setVoltageSlewRate( sigrefID, CSC::DMD::SLEW_NORMAL);
    instrument->setCompensation(sigrefID, CSC::DMD::COMP_VERY_FAST);
    
    // Triggers
    std::vector<CSCEventType> eventTypes = {
        CSC::DMD::EVTTYPE_VIS16_GENERATOR,
        CSC::DMD::EVTTYPE_VIS16_STEP_TRIG,
        CSC::DMD::EVTTYPE_VIS16_ADC_TRIG
    };
    
    for(auto itr(eventTypes.begin()), etr(eventTypes.end()); itr != etr; ++itr) {
        CSCEventType eventType(*itr);
        for(int syncLine(Trig_In0); syncLine <= Trig_In7; ++syncLine) {
            instrument->disconnectSyncEvent(sigrefID, dmdSite, eventType, syncLine);
        }
    }
    instrument->setExtMeasTrigger(sigrefID, vis16::T_Soft);
    instrument->setContinuousMeasMode(sigrefID, false);
    
    // Alarms
    instrument->resetAlarms( sigrefID );
}

/*******************************************************
*****              PinType Section                  ****
*******************************************************/
VI1_PIN_TYPE_INTERPRETER::VI1_PIN_TYPE_INTERPRETER(UTL_DRIVER* parent_driver, int hw_type, int maxResourcesPerBucket)
  : VI_PIN_TYPE_INTERPRETER(parent_driver, hw_type), UsageMap(0)
{
    maxResources = maxResourcesPerBucket * UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester();
    maxChannels  = maxResources / mux_paths_num;
    UsageMap = new int[ maxChannels ];
    memset(UsageMap, char(-1), sizeof(int) * maxChannels);
}

VI1_PIN_TYPE_INTERPRETER::~VI1_PIN_TYPE_INTERPRETER()
{
    if (UsageMap != NULL) {
        delete []UsageMap;
        UsageMap = NULL;
    }
}

void VI1_PIN_TYPE_INTERPRETER::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    // The base class needs to be called first in order to initialize the
    // constraints tracking infrasructure.
    VI_PIN_TYPE_INTERPRETER::Write (pins, value);
    
    const UTLPinTypeStruct &pt_struct = (const UTLPinTypeStruct &)value;
    if (pt_struct.DoReset) {
        // reset our usage maps, new configuration coming
        gangMultiplierMap.clear();
        memset(UsageMap, char(-1), sizeof (int) * maxChannels);
        return;
    }
    UTLPinType PT = pt_struct.PinTypeObjID;
    if ( !PT.Valid() || (PINTYPE_VI_PIN != PT.GetBasicType()) ) {
        PT.SetResolveError();
        return;
    }
    
    UTLVIPinType PPT = PT.GetVIPinType();
    if ( !PPT.Valid() ) {
        PT.SetResolveError();
        return;
    }
    
    // Check that we don't have a mixture of instrument types across sites
    if (pins.GetAllTypes().GetNumHWTypes() > 1) {
        
        // Get the parent pin that knows all pins for all HWTypes for loaded sites
        const utl_PinDriverCache *cache = pins.GetCache();
        int numCachePins = cache->GetNumPins();
        
        // Find the pins that have more than one HWType across sites
        std::set<std::pair<std::string, std::string> > pinsWithMixedHWType;
        for (int idx(0); idx < numCachePins; ++idx) {
            StringS pinName;
            std::set<std::string> hwTypeNameSet;
            for (SiteIter siteItr(LoadedSites.Begin()); !siteItr.End(); ++siteItr) {
                utl_PinSRec const& pinSRec(cache->GetPinRec(*siteItr, idx));
                pinName = pinSRec.GetPinName();
                int hwTypeS = pinSRec.GetHardwareType();
                std::string hwTypeName = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeName(hwTypeS);
                hwTypeNameSet.insert(hwTypeName);
            }
            if(hwTypeNameSet.size() > 1) {
                std::string hwTypeNames;
                for(auto itr(hwTypeNameSet.begin()), etr(hwTypeNameSet.end()); itr != etr; ++itr) {
                    hwTypeNames.append(*itr);
                    hwTypeNames.append(" ");
                }
                pinsWithMixedHWType.insert(std::make_pair((const char*)pinName, hwTypeNames));
            }
        }
        
        if(pinsWithMixedHWType.size() > 0) {
        
            // Create error message strings
            UTL_ErrorValueList mixedInstrumentErrors;
            for(auto itr(pinsWithMixedHWType.begin()), etr(pinsWithMixedHWType.end()); itr != etr; ++itr) {
                std::stringstream ss;
                ss << "  Pin \"" << itr->first << "\"";
                mixedInstrumentErrors.push_back(UTL_ErrorValueInfo(ss.str().c_str(), StringS((itr->second).c_str())));
            }
        
            PT.SetResolveError();
            UTL_ReportError(UTL_ERR_INVALID_SETUP,
                            "These pins contain an unsupported mixture of instruments:",
                            UTL_VOID, NO_SITES,
                            mixedInstrumentErrors, __FILE__, __LINE__);
            
            return;
        }
    }
    
    double max_hw_current(VI1_MAX_CURRENT);
    FloatS vMax(UTL_VOID);
    
    // Check if the user's voltage constraint affects the max current
    UTL::Expression expr = PT.GetMaxAbsExpr (PINTYPE_VOLTAGE);
    if ( expr.Valid() ) {
        vMax = expr.GetFloatValue().GetScalarValue();
        if ( vMax == UTL_VOID ) {
            vMax = VI1_MAX_VOLTAGE;
        } else if ( VI1_MAX_VOLTAGE < vMax.GetScalarValue() ) {
            PT.SetResolveError();
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "VI1 requested voltage constraint out of range",
                            *(pins.Begin()), // UTL_GetPinMLFromPgid(pins.GetPgid()) doesn't work in this function, VIS16_PIN_TYPE_INTERPRETER::Write
                            "| Value | ", addUnitForVValue(vMax),
                            "Min constraint", addUnitForVValue(VI1_MIN_VOLTAGE),
                            "Max constraint", addUnitForVValue(VI1_MAX_VOLTAGE),
                            __FILE__, __LINE__);
            return;
        }
        if ( VI1_MAX_VOLTAGE_300mA < vMax.GetScalarValue() )
            max_hw_current = VI1_MAX_CURRENT_60V;
    }
    
    int num_channels(1);
    FloatS ICCMax(PPT.GetMaxAbsoluteCurrent());
    if ( ICCMax != UTL_VOID ) { // user defined current constraint
        num_channels = max(1, static_cast<int>(ceil(ICCMax.GetScalarValue() / max_hw_current)));
    }
    // check for error condition, can't supply requested current
    if ( !PPT.CheckControlFlag(UTLVIPinType::AllowGanging) ) {
        if ( 1 < num_channels ) {
            PT.SetResolveError();
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            "VI1 requested current out of range - pin type does not allow ganging",
                            *(pins.Begin()), // UTL_GetPinMLFromPgid(pins.GetPgid()) doesn't work in this function, VIS16_PIN_TYPE_INTERPRETER::Write
                            "Value", addUnitForIValue(ICCMax),
                            "Max constraint", addUnitForIValue(max_hw_current),
                            __FILE__, __LINE__);
            return;
        }
    } else {
        if ( MAX_GANGED_CHANNELS < num_channels ) {
            PT.SetResolveError();
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            "VI1 requested ganged current out of range",
                            *(pins.Begin()), // UTL_GetPinMLFromPgid(pins.GetPgid()) doesn't work in this function, VIS16_PIN_TYPE_INTERPRETER::Write
                            "Value", addUnitForIValue(ICCMax),
                            "Max constraint", addUnitForIValue(max_hw_current * MAX_GANGED_CHANNELS),
                            __FILE__, __LINE__);
            return;
        }
    }
    bool HasErrors = false;
    utl_IPinMLIter pinItr;
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) { // check for improper usage
        int resource = (*pinItr).GetInstance(); // all instances start at 0
        int instance = resource / mux_paths_num;
        if ((0 <= resource) && (resource < maxResources)) {
            bool isSlave(false);
            if (0 < num_channels) { // check for alignment errors
                int mask = VI1GangInfo[num_channels - 1].Mask;
                if ((instance & mask) != 0) { // not the first channel of the group
                    PinML this_pin = UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                    PT.SetResolveError();
                    HasErrors = true;
                    isSlave = true;
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Channel usage error - Channel not first channel of ganged group",
                                    *pinItr, this_pin, __FILE__, __LINE__);
                }
            }
            if (!isSlave) { // UsageMap index assumes instance is master
                for (int ii = 0; ii < num_channels; ++ii) { // check for usage conflicts
                    if (0 <= UsageMap[instance + ii]) { // error condition, channel already used
                        PinML this_pin = UTL_GetPinMLFromPgid((*pinItr).GetPgid());
                        PinML other_pin = UTL_GetPinMLFromPgid(UsageMap[instance + ii]);
                        PT.SetResolveError();
                        HasErrors = true;
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Channel usage error - channel already used by another pin or site",
                                        *pinItr, other_pin, __FILE__, __LINE__);
                    }
                }
            }
        }
    }
    if (HasErrors)
        return;
    VI1_PR_MTX_STATE *VI1prMtxState(getPrMtxState());
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) { // update usage map
        int resource = (*pinItr).GetInstance();
        int instance = resource / mux_paths_num; // all instances start at 0
        int bd_chan = (*pinItr).GetBoardChannel();
        int new_bd_chan = VI1GangInfo[num_channels - 1].ChanOffset + (((resource / mux_paths_num) % Phoenix::VI1_MatrixDefines::ChanSize) / num_channels);
        
#ifdef DEBUG_PTI
        Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
        Core::ResourceId const &segRsrcId(rsrc.getFirstResourceItem().getRegisterBus().getRsrcId()); // unique id for segment
        utl_PinM pin(utl_PinM::GetInternal(UTL_GetPinMFromPgid((*pinItr).GetPgid())));
        Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
        std::cout <<"   Pin : " << pinItr->GetPinName() << ", Pgid[" << pinItr->GetPgid() << "], SegRsrcId[" << segRsrcId << "], Site[" << pinItr->GetSite()
        << "], Instance[" << pinItr->GetInstance() << "], RsrcItemId[" << rsrcItem.getRsrcNum()
        << "], ChanName[" << pin.GetChannelName(pinItr->GetSite())
        << "], InstrRelativeId[" << rsrcItem.getInstrRelativeId() << "], InstrName[" << pin.GetInstrumentNames() << "]" << std::endl;
        
        printf( "\t  #### VI1_PIN_TYPE_INTERPRETER::Write() : instance %4d  resource %4d  bd_chan %4d  new_bd_chan %4d\n",
        instance, resource, bd_chan, new_bd_chan );
        printf( "\t                                           :  num_chan %4d  chan_offset %4d MCPBV %4d\n", 
        num_channels, VI1GangInfo[num_channels - 1].ChanOffset, Phoenix::VI1_MatrixDefines::ChanSize);
#endif
        
        if (bd_chan != new_bd_chan) { // Changing channel configuration
            UTL_UpdatePinMap((*pinItr).GetBoardSlot(), bd_chan, new_bd_chan);
        }
        PRConfigI->SetCache(resource, VI1_MAX_CURRENT * num_channels);
        gangMultiplierMap[resource] = num_channels;
        VI1prMtxState->SetCache(instance, NO_MATRIX_PATH); // update cache
#ifdef DEBUG_PTI
        printf( "\t ##### VI1_PIN_TYPE_INTERPRETER::Write multiplier %3d : value %.3f\n",
        gangMultiplierMap[ resource ], PRConfigI->GetCache(resource) );
#endif
        if ((0 <= resource ) && (resource < maxResources)) {
            int pgid = (*pinItr).GetPgid();
            for (int ii = 0; ii < num_channels; ++ii)
                UsageMap[instance + ii] = pgid;
        }
    }
    double max_cs = VI1_MAX_CURRENT * num_channels;
    double min_cs = max_cs * -1.0;
    PT.UpdateHWConstraint(GetHWType(), PINTYPE_CURRENT, min_cs, max_cs); // update my constraint values
}

// Returns connect path value from the cache
void VI1_PR_CONNECT_PATH::Get(const utl_IPinML& pins, UTL::EnumM1D<UTL::VI_CONNECT_PATH>& value)
{
    //Loop iteration on pins
    utl_IPinMLIter pinItr;
    static const UTL::SV_TYPE ITER_SVTYPE = UTL::EnumM1D<UTL::VI_CONNECT_PATH>::TYPE;
    utl_IRWDataM1DIter<ITER_SVTYPE> resultItr(value, pinItr);
    VI1_PR_MTX_STATE *VI1prMtxState(getPrMtxState());
    UTL_PROPERTY_PINBASE_INDEXER const &mtxIndexer(VI1prMtxState->GetIndexer());
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        const int instance = (*pinItr).GetInstance();
        if ((*resultItr = this->GetCache(instance)) == VI_TO_DUT) {
            //defaults to disconnected
            *resultItr = VI_DISCONNECTED;
            // Check the matrix cache for the instance
            // Note: Use the indexer from the matrix property, which maps unison instance to its muxed cache index
            int mtx_state_cache_instance = mtxIndexer.GetPinInstance(*pinItr);
            unsigned int pin_state = VI1prMtxState->GetCache(mtx_state_cache_instance);
            // Note: As the cache saved in the MATRIX property is bit-field of A_HF, B_HF, ..., ALTA_HF, A_HS, B_HS, ..., ALTB_HS
            // if either of the bits are set/connected, we want to say that respective port is connected
            unsigned int channel_port = instance % mux_paths_num;
            if (pin_state & ((MATRIX_PATH_A_HF << channel_port) | (MATRIX_PATH_A_HS << channel_port))){
                *resultItr = VI_TO_DUT;
            }
        }
    }
}

// Returns connect mode value from the cache
void VI1_PR_LS_CONNECT_MODE::Get(const utl_IPinML& pins, UTL::EnumM1D<UTL::VI_CONNECT_MODE>& value)
{
    //Loop iteration on pins
    utl_IPinMLIter pinItr;
    static const UTL::SV_TYPE ITER_SVTYPE = UTL::EnumM1D<UTL::VI_CONNECT_MODE>::TYPE;
    utl_IRWDataM1DIter<ITER_SVTYPE> resultItr(value, pinItr);
    //VI.GetConnectDZMode()
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        const int instance = (*pinItr).GetInstance();
        //The REMOTE sense for DZ (Low Sense) is only valid for _A channel port
        //The LOCAL sense for DZ (Low Sense) is valid for all channel ports
        if ((*resultItr = this->GetCache(instance)) == VI_MODE_REMOTE) {
            //Only _A port which has connection to loadboard, it should return REMOTE
            //whereas other ports should return UTL_VOID_VALUE to indicate invalid connection mode.
            if (0 != (instance % Phoenix::VI1_MatrixDefines::PortSize))
                *resultItr = UTL_VOID_VALUE;
        }
    }
}
