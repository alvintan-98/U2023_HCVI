#include "UnisonDiagnosticDrivers.h"
#include "UnisonDriverDiag.h"
#include "VS1KCalInternal.h"
#include <cmath>
#include "genericDlog.h"
#include "DcvDlogControl.h"
#include "DCVDatalog/diagSummary.hxx"                           // for DiagSummaryReport::Abort()



using namespace LTXC;
using namespace UTL;
using namespace DCV;
using namespace std;

static UTL_DELAY_MANAGER *DelayMan = UTL_DELAY_MANAGER::GetDelayManager();

static char DMMPinNameStr [] = "Slot208_DMM_1";

// used for both voltage and current; mode is set once in cal or verify function
static double dmm_measure(PinM dmmpin, double range)
{
    FloatM result;
    DMM.Measure(dmmpin, range, range*0.000001, result, range);
    return(result[SITE_1]);
}


VS1K_CAL::VS1K_CAL ()
{
}

bool VS1K_CAL::CalibrateSlot(UINT slot)
{
    double boardTemperature;
    double channelTemperature[VS1K_NUM_CHANNELS];

    double fvgain[VS1K_NUM_CHANNELS][VS1K_NUM_FV_RANGES];
    double fvoffset[VS1K_NUM_CHANNELS][VS1K_NUM_FV_RANGES];
    double mvgainp[VS1K_NUM_CHANNELS][VS1K_NUM_MV_RANGES];
    double mvoffsetp[VS1K_NUM_CHANNELS][VS1K_NUM_MV_RANGES];
    double mvgainm[VS1K_NUM_CHANNELS][VS1K_NUM_MV_RANGES];
    double mvoffsetm[VS1K_NUM_CHANNELS][VS1K_NUM_MV_RANGES];
    double migain[VS1K_NUM_CHANNELS][VS1K_NUM_MI_RANGES];
    double mioffset[VS1K_NUM_CHANNELS][VS1K_NUM_MI_RANGES];

    // Initialize before running
    PinML slotpins = _GetPinsForSlot(slot);
 //    VI.Initialize(slotpins);
    VIDIAG.InitializeSlot(slot);
    TIME.Wait(100e-3);

#if 0
    // Dopey test code for testing calfile read/write
    // Left in for future testing
    for (int ch = 0; ch < VS1K_NUM_CHANNELS; ch++) {
          
        for (int r = 0; r < VS1K_NUM_FV_RANGES; r++) {
            fvgain[ch][r] = ch * 1000 + r;
            fvoffset[ch][r] = ch * 1010 + r;
        }
        
        for (int r = 0; r < VS1K_NUM_MV_RANGES; r++) {
            mvgainp[ch][r] = ch * 2000 + r;
            mvoffsetp[ch][r] = ch * 2010 + r;
            mvgainm[ch][r] = ch * 2020 + r;
            mvoffsetm[ch][r] = ch * 2030 + r;
        }
        
        for (int r = 0; r < VS1K_NUM_MI_RANGES; r++) {
            migain[ch][r] = ch * 3000 + r;
            mioffset[ch][r] = ch * 3010 + r;
        }
    }
    bool validfv = true;
    bool validmv = true;
    bool validmi = true;
    VIDIAG.SetCalValidFV(slot, validfv);
    VIDIAG.SetCalFV(slot, (double*)fvgain, (double*)fvoffset);  // For now, set them anyway
    VIDIAG.SetCalValidMV(slot, validmv);
    VIDIAG.SetCalMV(slot, (double*)mvgainp, (double*)mvoffsetp, (double*)mvgainm, (double*)mvoffsetm);  // For now, set them anyway
    VIDIAG.SetCalValidMI(slot, validmi);
    VIDIAG.SetCalMI(slot, (double*)migain, (double*)mioffset);  // For now, set them anyway
#endif

    bool validfv = CalibrateFV(slot, fvgain, fvoffset);
    FloatS2D fvgainS2D(fvgain), fvoffsetS2D(fvoffset);
    VIDIAG.SetCalValidFV(slot, validfv);
    VIDIAG.SetCalFV(slot, fvgainS2D, fvoffsetS2D);  // For now, set them anyway
    if (!validfv) {
        cout << " ...FAILED" << endl;
        //        _VS1K_Debug(VS1K_DEBUG_CAL_BYPASS_FV, true) // continue anyway, with nominal values
    }
    else
        cout << " ...PASSED" << endl;
    
    bool validmv = CalibrateMV(slot, mvgainp, mvoffsetp, mvgainm, mvoffsetm);
    FloatS2D mvgainpS2D(mvgainp), mvoffsetpS2D(mvoffsetp), mvgainmS2D(mvgainm), mvoffsetmS2D(mvoffsetm);
    VIDIAG.SetCalValidMV(slot, validmv);
    VIDIAG.SetCalMV(slot, mvgainpS2D, mvoffsetpS2D, mvgainmS2D, mvoffsetmS2D);  // For now, set them anyway
    if (!validmv) {
        cout << " ...FAILED" << endl;
        //        _VS1K_Debug(VS1K_DEBUG_CAL_BYPASS_MV, true) // continue anyway, with nominal values
    }
    else
        cout << " ...PASSED" << endl;
    
    bool validmi = CalibrateMI(slot, migain, mioffset);
    FloatS2D migainS2D(migain), mioffsetS2D(mioffset);
    VIDIAG.SetCalValidMI(slot, validmi);
    VIDIAG.SetCalMI(slot, migainS2D, mioffsetS2D);  // For now, set them anyway
    if (!validmi) {
        cout << " ...FAILED" << endl;
        //        _VS1K_Debug(VS1K_DEBUG_CAL_BYPASS_MI, true) // continue anyway, with nominal values
    }
    else
        cout << " ...PASSED" << endl;

#if 0
    // Print 'em out, temporarily
    cout << "Force V:  " << (validfv ? "VALID" : "INVALID") << endl;

    for (int ch = 0; ch < VS1K_NUM_CHANNELS; ch++) {
        cout << "  Cal factors for channel " << ch+1 << endl;
        
        cout << "      Gains:   " << fvgain[ch][0] << "  " << fvgain[ch][1] << endl;
        cout << "      Offsets: " << fvoffset[ch][0] << "  " << fvoffset[ch][1] << endl;
    }

    cout << "Measure V, SENSE_P:  " << (validmv ? "VALID" : "INVALID") << endl;

    for (int ch = 0; ch < VS1K_NUM_CHANNELS; ch++) {
        cout << "  Cal factors for channel " << ch+1 << endl;
        
        cout << "      Gains:   " << mvgainp[ch][0] << "  " << mvgainp[ch][1] << "  " << mvgainp[ch][2] << "  " << mvgainp[ch][3] << endl;
        cout << "      Offsets: " << mvoffsetp[ch][0] << "  " << mvoffsetp[ch][1] << "  " << mvoffsetp[ch][2] << "  " << mvoffsetp[ch][3] << endl;
    }

    cout << "Measure V, SENSE_M:  " << (validmv ? "VALID" : "INVALID") << endl;

    for (int ch = 0; ch < VS1K_NUM_CHANNELS; ch++) {
        cout << "  Cal factors for channel " << ch+1 << endl;
        
        cout << "      Gains:   " << mvgainm[ch][0] << "  " << mvgainm[ch][1] << "  " << mvgainm[ch][2] << "  " << mvgainm[ch][3] << endl;
        cout << "      Offsets: " << mvoffsetm[ch][0] << "  " << mvoffsetm[ch][1] << "  " << mvoffsetm[ch][2] << "  " << mvoffsetm[ch][3] << endl;
    }

    cout << "Measure I:  " << (validfv ? "VALID" : "INVALID") << endl;

    for (int ch = 0; ch < VS1K_NUM_CHANNELS; ch++) {
        cout << "  Cal factors for channel " << ch+1 << endl;
        
        cout << "      Gains:   " << migain[ch][0] << "  " << migain[ch][1] << "  " << migain[ch][2] << "  " << migain[ch][3] << endl;
        cout << "      Offsets: " << mioffset[ch][0] << "  " << mioffset[ch][1] << "  " << mioffset[ch][2] << "  " << mioffset[ch][3] << endl;
    }            

#endif

    // If we get this far, update the status and write the file
    //    if (validfv && validmv && validmi) {
    if (1) {  // For now always write the file, want to see it

        VIDIAG.SetCalPartNumber(slot, "974-1309-00");
        StringS SerialNum = VIDIAG.GetSerialNumber(slot);
        VIDIAG.SetCalSerialNumber(slot, SerialNum);

        VIDIAG.SetCalBoardTemperature(slot, VIDIAG.ReadBoardTemperature(slot));

        for (int ch = 1; ch <= VS1K_NUM_CHANNELS; ch++)
            VIDIAG.SetCalChannelTemperature(slot, ch, VIDIAG.ReadChannelTemperature(slot, ch));

        if (!VIDIAG.WriteCalFile(slot))
            cout << "VS1K Calibration failed, error writing calibration file" << endl;
    }
    else {
        cout << "VS1K Calibration failed, not writing calibration file" << endl;
    }
    
    return(validfv && validmv && validmi);
}


bool VS1K_CAL::CalibrateFV(UINT slot, double fvgain[VS1K_NUM_CHANNELS][2], 
                           double fvoffset[VS1K_NUM_CHANNELS][2])
{
    bool dlogPassed = true;

    int testID;
    char str[50];
    double expected;
    double tol;
    double hiLimit;
    double loLimit;
    const int dvm_samples = 4;
    const int numAvgs = 1;
    double meas_zero;
    double meas_ninety;

    DCV::GenericDlog::DLogTestTitle("Force Voltage Cal");

    PinM DMMPin(DMMPinNameStr);

    if (!DMMPin.Valid()) {
	DCV::GenericDlog::DLogAbortMessage(slot, /*chan*/TR_NO_INT, /*testID*/0, 
				"DMM Missing, cannot calibrate VS1K: ","Skipping to next task" );
        return false;
    }
        
    PinML VS1KPin = _GetFirstPinForSlot( slot);

    if (!VS1KPin.Valid()) {
	DCV::GenericDlog::DLogAbortMessage(slot, /*chan*/TR_NO_INT, /*testID*/0, 
				"VS1KPin Missing, cannot calibrate VS1K: ","Skipping to next task");
        return false;
    }

    VIDIAG.SetDebug(VS1K_DEBUG_CAL_BYPASS_FV, true);

    // Initialize and connect the DVM
    DMM.Initialize(DMMPin);
    SYS.Connect (VS1KPin,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
                 DMMPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
    DMM.SetMeasureSamples(DMMPin, dvm_samples);

    // Allow overrange voltages
    VIDIAG.SetDebug(VS1K_DEBUG_SOURCE_OVERRANGE, true);

    // Ground all the guards
    // VIDIAG.WriteRegister(slot, 0, CH_REL_GUARDS, 0xFF); // FROG macro

    for (int ch = 1; ch <= VS1K_NUM_CHANNELS; ch++) {
        //VIDIAG.SetDebug(VS1K_DEBUG_REGISTERS, true);
        VIDIAG.ForceVChannel(slot, ch, 0.0, 100);
        //VIDIAG.SetDebug(VS1K_DEBUG_REGISTERS, false);
        VIDIAG.SetBandwidthChannel(slot, ch, 800);
        VIDIAG.SetCompensation(slot, ch, VI_COMP_MIN_RISE_TIME);
    }
    DelayMan->Wait(20e-3);

    VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, CAL_SYSCALBUS_HI | CAL_SYSCALBUS_LO | CAL_HI_FS_OUT | CAL_LO_TO_GND);
    DelayMan->Wait(5e-3);

    // Measure on the 100V range, direct to voltmeter.

    for (int ch = 1; ch <= VS1K_NUM_CHANNELS; ch++) {

        testID = 100;

        VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, REL_CAL_HI << (ch - 1));
        //        VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, 0);
        DelayMan->Wait(5e-3);

        // Drive the guard
        //VIDIAG.WriteRegister(slot, 0, CH_REL_GUARDS, GUARD2FORCE<< (ch - 1));

        meas_zero = 0.0;
        meas_ninety = 0.0;
        for(int msrNum = 1; msrNum <= numAvgs; msrNum++)
        {
            // Measure at zero
            VIDIAG.ForceVChannel(slot, ch, 0.0, 100.0);
            DelayMan->Wait(20e-3);
            meas_zero += dmm_measure(DMMPin, 100);

            snprintf(str, sizeof(str), "0V, measure, 100V Range");

            expected = 0.0;
            tol = 2.0;
            hiLimit = expected + tol;
            loLimit = expected - tol;
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, meas_zero, expected, loLimit, hiLimit,
                                                DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);

            // Measure at 90% point               
            VIDIAG.ForceVChannel(slot, ch, 90.0, 100.0);
            DelayMan->Wait(20e-3);
            meas_ninety += dmm_measure(DMMPin, 100);

            snprintf(str, sizeof(str), "90V measure, 100V Range");

            expected = 90.0;
            tol = 2.0;
            hiLimit = expected + tol;
            loLimit = expected - tol;
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, meas_ninety, expected, loLimit, hiLimit,
                                                DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);
        }
        meas_zero /= numAvgs;
        meas_ninety /= numAvgs;

        // Shut the channel off
        VIDIAG.ForceVChannel(slot, ch, 0.0, 100.0);
        DelayMan->Wait(20e-3);

        // Ground the guard
        //VIDIAG.WriteRegister(slot, 0, CH_REL_GUARDS, GUARD2GND<< (ch - 1));
        //DelayMan->Wait(5e-3);

        //Dlog
        double offset = meas_zero;

        snprintf(str, sizeof(str), "Offset, 100V Range");

        expected = 0.0;
        tol = 2.0;
        hiLimit = expected + tol;
        loLimit = expected - tol;
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, offset, expected, loLimit, hiLimit,
                                            DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);

        double gain = (meas_ninety - meas_zero) / 90.0;

        snprintf(str, sizeof(str), "Gain, 100V Range");

        expected = 1.0;
        tol = 0.5;
        hiLimit = expected + tol;
        loLimit = expected - tol;
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, gain, expected, loLimit, hiLimit,
                                            DLOG_SCALE_AUTO, DLOG_UNIT_NONE, str);
        
        fvgain[ch-1][0] = gain;
        fvoffset[ch-1][0] = offset;

        VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, 0);
        DelayMan->Wait(5e-3);

    }

    // Calibrate the divide-by-100 attenuator, so we can use it to calibrate the 1KV range

    testID = 200;

    // We only do this once, with channel 1
    int ch = 1;
    VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, REL_CAL_HI);

    double direct90 = 0.0;
    double atten90 = 0.0;
    for(int msrNum = 1; msrNum <= numAvgs; msrNum++)
    {
        // Measure 90V on 100V range with DVM
        VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, CAL_SYSCALBUS_HI | CAL_SYSCALBUS_LO | CAL_HI_FS_OUT | CAL_LO_TO_GND);
        DelayMan->Wait(2e-3);
        VIDIAG.ForceVChannel(slot, ch, 90.0, 100);
        DelayMan->Wait(20e-3);
        direct90 += dmm_measure(DMMPin, 100);

        snprintf(str, sizeof(str), "Direct@90V, Attenuator Cal, 100V Range");

        expected = 90.0;
        tol = 2.0;
        hiLimit = expected + tol;
        loLimit = expected - tol;
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, direct90, expected, loLimit, hiLimit,
                                            DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);

        // Shut the channel off
        VIDIAG.ForceVChannel(slot, ch, 0.0, 100);
        DelayMan->Wait(20e-3);

        // Now measure again with attenuator switched in
        VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, CAL_SYSCALBUS_HI | CAL_SYSCALBUS_LO | CAL_HI_DIV100_IN | CAL_DIV100_OUT | CAL_LO_TO_GND);
        DelayMan->Wait(2e-3);
        VIDIAG.ForceVChannel(slot, ch, 90.0, 100);
        DelayMan->Wait(20e-3);
        atten90 += dmm_measure(DMMPin, 100) * 100.0;

        snprintf(str, sizeof(str), "Atten@90V, Attenuator Cal, 100V Range");

        expected = 90.0;
        tol = 2.0;
        hiLimit = expected + tol;
        loLimit = expected - tol;
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, atten90, expected, loLimit, hiLimit,
                                            DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);

        // Shut the channel off
        VIDIAG.ForceVChannel(slot, ch, 0.0, 100);
        DelayMan->Wait(20e-3);
    }
    direct90 /= numAvgs;
    atten90 /= numAvgs;

    // Dlog
    double atten_gain = double(atten90 / direct90);

    snprintf(str, sizeof(str), "Gain, Attenuator Cal, 100V Range");

    expected = 1.0;
    tol = 0.5;
    hiLimit = expected + tol;
    loLimit = expected - tol;
    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, atten_gain, expected, loLimit, hiLimit,
                                        DLOG_SCALE_AUTO, DLOG_UNIT_NONE, str);

    // Measure 1000V with attenuator switched in
    for (int ch = 1; ch <= VS1K_NUM_CHANNELS; ch++) {

        testID = 300;

        VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, REL_CAL_HI << (ch - 1));
        
        double fv = 900 / atten_gain;
        meas_zero = 0.0;
        meas_ninety = 0.0;
        for(int msrNum = 1; msrNum <= numAvgs; msrNum++)
        {
            // Measure at zero
            VIDIAG.ForceVChannel(slot, ch, 0.0, 1000.0);
            DelayMan->Wait(20e-3);
            meas_zero += dmm_measure(DMMPin, 100);

            snprintf(str, sizeof(str), "0V, DIV100 attenuator, 1000V Range");

            expected = 0.0;
            tol = 2.0 / 100.0;
            hiLimit = expected + tol;
            loLimit = expected - tol;
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, meas_zero, expected, loLimit, hiLimit,
                                                DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);

            // Measure at 90% point                
            double fv = 900 / atten_gain;
            VIDIAG.ForceVChannel(slot, ch, fv, 1000);
            DelayMan->Wait(20e-3);
            meas_ninety += dmm_measure(DMMPin, 100);

            snprintf(str, sizeof(str), "900V, DIV100 attenuator, 1000V Range");

            expected = fv / 100.0;
            tol = 2.0;
            hiLimit = expected + tol;
            loLimit = expected - tol;
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, meas_ninety, expected, loLimit, hiLimit,
                                                DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);
        }
        meas_zero /= numAvgs;
        meas_ninety /= numAvgs;

        // Shut the channel off
        VIDIAG.ForceVChannel(slot, ch, 0.0, 1000);
        DelayMan->Wait(20e-3);


        // Dlog
        double offset = meas_zero * 100;

        snprintf(str, sizeof(str), "Offset, 1000V Range");

        expected = 0.0;
        tol = 2.0;
        hiLimit = expected + tol;
        loLimit = expected - tol;
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, offset, expected, loLimit, hiLimit,
                                            DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);

        double gain = (meas_ninety - meas_zero) * 100 / fv;

        snprintf(str, sizeof(str), "Gain, 1000V Range");

        expected = 1.0;
        tol = 0.5;
        hiLimit = expected + tol;
        loLimit = expected - tol;
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, gain, expected, loLimit, hiLimit,
                                            DLOG_SCALE_AUTO, DLOG_UNIT_NONE, str);

        fvgain[ch-1][1] = gain;
        fvoffset[ch-1][1] = offset;

    }

    SYS.Disconnect(DMMPin, VS1KPin);

    VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, 0);
    VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, 0);

  return(dlogPassed);
}


//  Return true if cal successful, false if not
bool VS1K_CAL::CalibrateMV(UINT slot, double mvgainp[VS1K_NUM_CHANNELS][4], double mvoffsetp[VS1K_NUM_CHANNELS][4], double mvgainm[VS1K_NUM_CHANNELS][4], double mvoffsetm[VS1K_NUM_CHANNELS][4])
{
    bool dlogPassed = true;

    int testID;
    char str[50];
    double expected;
    double tol;
    double hiLimit;
    double loLimit;
    const int dvm_samples = 4;
    const int numAvgs = 1;
    const int samples = 512; //128;
    const double timeout = 500e-3;

    // Calibrate the Measure Hi/Lo MV inputs using the corresponding source channel measured
    // with the DVM via the 100:1 calibrated divider

    // Voltage Ranges
    double mvranges[] = { 100, 200, 500, 1000 };
    double fvranges[] = { 100, 1000, 1000, 1000 };
    double dvmranges[] = { 1, 10, 10, 10 };

    DCV::GenericDlog::DLogTestTitle("Measure Voltage Cal");

    PinM DMMPin(DMMPinNameStr);

    if (!DMMPin.Valid()) {
	DCV::GenericDlog::DLogAbortMessage(slot, /*chan*/TR_NO_INT, /*testID*/0, 
				"DMM Missing, cannot calibrate VS1K: ","Skipping to next task" );
        return false;
    }
        
    PinML VS1KPin = _GetFirstPinForSlot( slot);

    if (!VS1KPin.Valid()) {
	DCV::GenericDlog::DLogAbortMessage(slot, /*chan*/TR_NO_INT, /*testID*/0, 
				"VS1KPin Missing, cannot calibrate VS1K: ","Skipping to next task");
        return false;
    }

    // Initialize and connect the DVM
    DMM.Initialize(DMMPin);
    DMM.SetMeasureSamples(DMMPin, dvm_samples);
    SYS.Connect (VS1KPin,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
                 DMMPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);

    VIDIAG.SetDebug(VS1K_DEBUG_CAL_BYPASS_FV, false);
    VIDIAG.SetDebug(VS1K_DEBUG_CAL_BYPASS_MV, true);

    // Turn off all channels
    for (int ch = 1; ch <= VS1K_NUM_CHANNELS; ch++) 
        VIDIAG.ForceVChannel(slot, ch, 0, 100);

    VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, CAL_SYSCALBUS_HI | CAL_SYSCALBUS_LO | CAL_HI_DIV100_IN | CAL_DIV100_OUT | CAL_LO_TO_GND);

    
    for (int ch = 1; ch <= VS1K_NUM_CHANNELS; ch++) {

        // Turn the measure filter off
        VIDIAG.SetMeasureFilterChannel(slot, ch, VI_FILTER_BYPASS);

        // Connect
        VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, REL_CAL_HI << (ch - 1));
        VIDIAG.WriteRegister(slot, 0, CH_REL_MEAS_FORCE, REL_MEAS_FORCE_P << (ch - 1));

        for (int ridx = 0; ridx < 4; ridx++) {

            testID = (int)mvranges[ridx];

            double meas_dvm[2];
            double meas_p[2];
            double meas_m[2];
            
            meas_dvm[0] = 0.0;
            meas_dvm[1] = 0.0;
            meas_p[0] = 0.0;
            meas_p[1] = 0.0;
            meas_m[0] = 0.0;
            meas_m[1] = 0.0;
            for(int msrNum = 1; msrNum <= numAvgs; msrNum++)
            {
                for (int vidx = 0; vidx < 2; vidx++) {

                    // Connect SENSE_P
                    VIDIAG.ConnectVMInternal(slot, ch, VM_MUX_P_SENSE_P, VM_MUX_M_GND);

                    // 90% point of the range
                    double fv = vidx * mvranges[ridx] * 0.9;
                    VIDIAG.ForceVChannel(slot, ch, fv, fvranges[ridx]);
                    DelayMan->Wait(20e-3);

                    // Measure with the DVM
                    meas_dvm[vidx] += 100 * dmm_measure(DMMPin, dvmranges[ridx]);

                    // Now measure with the channel
                    VIDIAG.SetMeasureVChannel(slot, ch, mvranges[ridx], samples);
                    VIDIAG.StartMeasureChannel(slot, ch, samples, VI_MEASURE_V);
                    VIDIAG.WaitForMeasureDone(slot, ch, VI_MEASURE_V, timeout);
                    meas_p[vidx] += VIDIAG.ReadMeasureAverageChannel(slot, ch, VI_MEASURE_V, samples, mvranges[ridx]);

                    // Shut the channel off to do the connection switching
                    VIDIAG.ForceVChannel(slot, ch, 0.0, fvranges[ridx]);
                    DelayMan->Wait(20e-3);

                    // Measure the other input
                    VIDIAG.WriteRegister(slot, 0, CH_REL_MEAS_SHORT, REL_MEAS_SHORT << (ch - 1));
                    VIDIAG.ConnectVMInternal(slot, ch, VM_MUX_P_GND, VM_MUX_M_SENSE_M);

                    VIDIAG.ForceVChannel(slot, ch, fv, fvranges[ridx]);
                    DelayMan->Wait(20e-3);

                    VIDIAG.StartMeasureChannel(slot, ch, samples, VI_MEASURE_V);
                    VIDIAG.WaitForMeasureDone(slot, ch, VI_MEASURE_V, timeout);
                    meas_m[vidx] += -1 * VIDIAG.ReadMeasureAverageChannel(slot, ch, VI_MEASURE_V, samples, mvranges[ridx]);

                    // Shut the channel off again
                    VIDIAG.ForceVChannel(slot, ch, 0.0, fvranges[ridx]);
                    DelayMan->Wait(20e-3);
                }
            }
            meas_dvm[0] /= numAvgs;
            meas_dvm[1] /= numAvgs;
            meas_p[0] /= numAvgs;
            meas_p[1] /= numAvgs;
            meas_m[0] /= numAvgs;
            meas_m[1] /= numAvgs;
 	    
            // Dlog
            double offset_p = meas_p[0] - meas_dvm[0];

            snprintf(str, sizeof(str), "OffsetP, %iV Range", (int)mvranges[ridx]);

            expected = 0.0;
            tol = 2.0;
            hiLimit = expected + tol;
            loLimit = expected - tol;
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, offset_p, expected, loLimit, hiLimit,
                                                DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);

            double gain_p = (meas_p[1] - meas_p[0]) / (meas_dvm[1] - meas_dvm[0]);

            snprintf(str, sizeof(str), "GainP, %iV Range", (int)mvranges[ridx]);

            expected = 1.0;
            tol = 0.5;
            hiLimit = expected + tol;
            loLimit = expected - tol;
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, gain_p, expected, loLimit, hiLimit,
                                                DLOG_SCALE_AUTO, DLOG_UNIT_NONE, str);

            mvgainp[ch-1][ridx] = gain_p;
            mvoffsetp[ch-1][ridx] = offset_p;

            double offset_m = meas_m[0] - meas_dvm[0];

            snprintf(str, sizeof(str), "OffsetM, %iV Range", (int)mvranges[ridx]);

            expected = 0.0;
            tol = 2.0;
            hiLimit = expected + tol;
            loLimit = expected - tol;
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, offset_m, expected, loLimit, hiLimit,
                                                DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);

            double gain_m = (meas_m[1] - meas_m[0]) / (meas_dvm[1] - meas_dvm[0]);

            snprintf(str, sizeof(str), "GainM, %iV Range", (int)mvranges[ridx]);

            expected = 1.0;
            tol = 0.5;
            hiLimit = expected + tol;
            loLimit = expected - tol;
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, gain_m, expected, loLimit, hiLimit,
                                                DLOG_SCALE_AUTO, DLOG_UNIT_NONE, str);

            mvgainm[ch-1][ridx] = gain_m;
            mvoffsetm[ch-1][ridx] = offset_m;

        }
    }

    SYS.Disconnect(DMMPin, VS1KPin);

    VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, 0);
    VIDIAG.WriteRegister(slot, 0, CH_REL_MEAS_FORCE, 0);
    VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, 0);

    return(dlogPassed);
}


bool VS1K_CAL::CalibrateMI(UINT slot, double migain[VS1K_NUM_CHANNELS][4], double mioffset[VS1K_NUM_CHANNELS][4])
{
    bool dlogPassed = true;

    int testID;
    char str[50];
    double expected;
    double tol;
    double hiLimit;
    double loLimit;
    const int dvm_samples = 4;
    double dvm_results[4];
    double dvm_open[4];

    const int samples = 512; //128;
    const double timeout = 500e-3;

    const double miranges[] = { 20e-6, 200e-6, 2e-3, 20e-3 };
    const char* miRangeStringArray[] = { "20uA", "200uA", "2mA", "20mA" };
    const double isinkranges[] = { 400e-6, 400e-6, 40e-3, 40e-3 };
    const double dvmranges[] = { 10e-3, 10e-3, 10e-3, 100e-3 };

    DCV::GenericDlog::DLogTestTitle("Measure Current Cal");

    // First do the 20mA, 2mA, & 200uA ranges using the DMM

    PinM DMMPin(DMMPinNameStr);

    if (!DMMPin.Valid()) {
	DCV::GenericDlog::DLogAbortMessage(slot, /*chan*/TR_NO_INT, /*testID*/0, 
				"DMM Missing, cannot calibrate VS1K: ","Skipping to next task" );

        return false;
    }
        
    PinML VS1KPin = _GetFirstPinForSlot( slot);

    if (!VS1KPin.Valid()) {
	DCV::GenericDlog::DLogAbortMessage(slot, /*chan*/TR_NO_INT, /*testID*/0, 
				"VS1KPin Missing, cannot calibrate VS1K: ","Skipping to next task");
        return false;
    }

    // Initialize and connect the DVM
    DMM.Initialize(DMMPin);
    DMM.SetMeasureSamples(DMMPin, dvm_samples);
    SYS.Connect (VS1KPin,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
                 DMMPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_I);

    VIDIAG.SetDebug(VS1K_DEBUG_CAL_BYPASS_FV, false);
    VIDIAG.SetDebug(VS1K_DEBUG_CAL_BYPASS_MI, true);

    //Turn off all channels, set some parameters
    for (int ch = 1; ch <= VS1K_NUM_CHANNELS; ch++) {
        VIDIAG.ForceVChannel(slot, ch, 0.0, 100);
        VIDIAG.SetBandwidthChannel(slot, ch, 800);
        VIDIAG.SetCompensation(slot, ch, VI_COMP_MIN_RISE_TIME);
    }
    DelayMan->Wait(20e-3);

    // Set cal Isink to 0.0 before changing the range that switches a relay
    VIDIAG.SetCalISink(slot, 0.0, 400e-6);
    DelayMan->Wait(10e-3);

    // Don't need the channel
    VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, 0);

    //    cout << "  Measuring cal isink with DVM" << endl;

    for (int ridx = 1; ridx < 4; ridx++) {

        // Set cal Isink to 0.0 before changing the range that switches a relay
        VIDIAG.SetCalISink(slot, 0.0, isinkranges[ridx]);
        DelayMan->Wait(10e-3);

        // Connect to the system cal bus, including the cal isink
        VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, CAL_SYSCALBUS_HI | CAL_SYSCALBUS_LO | CAL_HI_FS_OUT | CAL_HI_TO_ISINK | CAL_LO_TO_GND);
        DelayMan->Wait(5e-3);

        // Set the Cal ISink to approximately 90% of the full-scale of the MI range under cal.
        // Measure the ISinks actual current with the DVM.
        VIDIAG.SetCalISink(slot, miranges[ridx]*0.9, isinkranges[ridx]);
        DelayMan->Wait(100e-3);
        dvm_results[ridx] = dmm_measure(DMMPin, dvmranges[ridx]) * -1.0;

        //        cout << "ridx " << ridx << "   dvm_results " << dvm_results[ridx] << endl;

        // Set cal Isink back to 0.0 before switching relay
        VIDIAG.SetCalISink(slot, 0.0, isinkranges[ridx]);
        DelayMan->Wait(100e-3);

        // Connect to the system cal bus, removing the cal isink
        VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, CAL_SYSCALBUS_HI | CAL_SYSCALBUS_LO | CAL_HI_FS_OUT | CAL_LO_TO_GND);
        DelayMan->Wait(5e-3);

        // Set the Cal ISink to approximately 90% of the full-scale of the MI range under cal.
        // Measure the ISinks actual current with the DVM.
        VIDIAG.SetCalISink(slot, miranges[ridx]*0.9, isinkranges[ridx]);
        DelayMan->Wait(100e-3);
        dvm_open[ridx] = dmm_measure(DMMPin, dvmranges[ridx]) * -1.0;

        //        cout << "ridx " << ridx << "   dvm_open " << dvm_open[ridx] << endl;

    }      

    VIDIAG.SetCalISink(slot, 0.0, 40e-3);
    DelayMan->Wait(100e-3);

    // Disconnect the system cal bus but leave the channel and cal isink
    SYS.Disconnect(DMMPin, VS1KPin);
    VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL,  CAL_HI_TO_ISINK | CAL_LO_TO_GND );

    for (int ch = 1; ch <= VS1K_NUM_CHANNELS; ch++) {

        for (int ridx = 1; ridx < 4; ridx++) {

            testID = 100 * (ridx + 1);

            // Connect each channel's source to the Cal ISink circuit and again set the Cal ISink 
            // to the same 90% of the full MI range.
            VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, REL_CAL_HI << (ch - 1));
            DelayMan->Wait(5e-3);

            VIDIAG.SetCalISink(slot, miranges[ridx]*0.9, isinkranges[ridx]);
            DelayMan->Wait(100e-3);

            // Measure this current with the channels ammeter.
            VIDIAG.SetMeasureIChannel(slot, ch, miranges[ridx], samples);
            VIDIAG.StartMeasureChannel(slot, ch, samples, VI_MEASURE_I);
            VIDIAG.WaitForMeasureDone(slot, ch, VI_MEASURE_I, timeout);
            double mi = VIDIAG.ReadMeasureAverageChannel(slot, ch, VI_MEASURE_I, samples, miranges[ridx]);

            // Set cal Isink back to 0.0 before switching relay
            VIDIAG.SetCalISink(slot, 0.0, isinkranges[ridx]);
            DelayMan->Wait(100e-3);

            // Open the channel's calibration relay and measure the open circuit current with the ammeter.
            // Set cal Isink back to 90%  of the full MI range before miopen measurement
            VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, 0);
            DelayMan->Wait(5e-3);
            VIDIAG.SetCalISink(slot, miranges[ridx]*0.9, isinkranges[ridx]);
            DelayMan->Wait(100e-3);

            VIDIAG.StartMeasureChannel(slot, ch, samples, VI_MEASURE_I);
            VIDIAG.WaitForMeasureDone(slot, ch, VI_MEASURE_I, timeout);
            double miopen = VIDIAG.ReadMeasureAverageChannel(slot, ch, VI_MEASURE_I, samples, miranges[ridx]);
            miopen = VIDIAG.ReadMeasureAverageChannel(slot, ch, VI_MEASURE_I, samples, miranges[ridx]);

            // Set cal Isink back to 0.0 before switching relay
            VIDIAG.SetCalISink(slot, 0.0, isinkranges[ridx]);
            DelayMan->Wait(100e-3);

            // Calculate the MI ranges gain and offset cal-factors.
            double offset = miopen;

            snprintf(str, sizeof(str), "Offset, %s Range", miRangeStringArray[ridx]);

            expected = 0.0;
            tol = 0.0015 * miranges[ridx];
            hiLimit = expected + tol;
            loLimit = expected - tol;
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, offset, expected, loLimit, hiLimit,
                                                DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);

            double gain = (mi - miopen) / (dvm_results[ridx] - dvm_open[ridx]);

            snprintf(str, sizeof(str), "Gain, %s Range", miRangeStringArray[ridx]);

            expected = 1.0;
            tol = 0.5;
            hiLimit = expected + tol;
            loLimit = expected - tol;
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, gain, expected, loLimit, hiLimit,
                                                DLOG_SCALE_NONE, DLOG_UNIT_NONE, str);

            migain[ch-1][ridx] = gain;
            mioffset[ch-1][ridx] = offset;

        }
    }

    // Shut the cal isink off
    VIDIAG.SetCalISink(slot, 0, 400e-6);
    DelayMan->Wait(100e-3);


    // Now do the 20uA range, using the calibrated 200uA range of one of the
    // channels to calibrate the cal isink's 400uA range at 90% of ~20uA.

    int ridx = 0;
    int ch = 8;
    VIDIAG.WaitForEnergy(slot, ch, 3.0);  // arbitrarily large timeout

    //    cout << "  Calibrating " << miranges[ridx] << " Range" << endl;

    VIDIAG.ForceVChannel(slot, ch, 0.0, 100);
    DelayMan->Wait(20e-3);

    // Disconnect the system cal bus but leave the channel and cal isink
    VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, CAL_HI_TO_ISINK | CAL_LO_TO_GND );

    VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, REL_CAL_HI << (ch - 1));
    DelayMan->Wait(5e-3);

    double current = 20.0e-6 * 0.9;
    VIDIAG.SetCalISink(slot, current, 400e-6);
    DelayMan->Wait(100e-3);

    // Measure this current with the channels ammeter.
    VIDIAG.SetMeasureIChannel(slot, ch, 200e-6, samples);
    VIDIAG.StartMeasureChannel(slot, ch, samples, VI_MEASURE_I);
    VIDIAG.WaitForMeasureDone(slot, ch, VI_MEASURE_I, timeout);
    double isinkraw = VIDIAG.ReadMeasureAverageChannel(slot, ch, VI_MEASURE_I, samples, 200e-6);
    double isinkref = VIDIAG.ApplyCalFactorsMI(slot, ch, isinkraw, 200e-6);

    //    cout << "    isinkref " << isinkref << endl;

    for (int ch = 1; ch <= VS1K_NUM_CHANNELS; ch++) {

        testID = 100 * (ridx + 1);

        // Connect the now known Cal ISink at 90% ~20uA to one of the channels
        // and measure this same current with the channel's ammeter on the
        // 20uA range.
        VIDIAG.SetCalISink(slot, current, 400e-6);
        DelayMan->Wait(100e-3);

        VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, REL_CAL_HI << (ch - 1));
        VIDIAG.SetMeasureIChannel(slot, ch, miranges[ridx], samples);
        VIDIAG.StartMeasureChannel(slot, ch, samples, VI_MEASURE_I);
        VIDIAG.WaitForMeasureDone(slot, ch, VI_MEASURE_I, timeout);
        double mi = VIDIAG.ReadMeasureAverageChannel(slot, ch, VI_MEASURE_I, samples, miranges[ridx]);

        // Set cal Isink back to 0.0 before switching relay
        VIDIAG.SetCalISink(slot, 0.0, 400e-6);
        DelayMan->Wait(100e-3);

        // Open the channel's calibration relay and measure the open circuit
        // current with the 20uA ammeter.
        VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, 0);
        DelayMan->Wait(5e-3);
        VIDIAG.SetCalISink(slot, current, 400e-6);
        DelayMan->Wait(100e-3);
        VIDIAG.StartMeasureChannel(slot, ch, samples, VI_MEASURE_I);
        VIDIAG.WaitForMeasureDone(slot, ch, VI_MEASURE_I, timeout);
        double miopen = VIDIAG.ReadMeasureAverageChannel(slot, ch, VI_MEASURE_I, samples, miranges[ridx]);

        // Set cal Isink back to 0.0 before switching relay
        VIDIAG.SetCalISink(slot, 0.0, 400e-6);
        DelayMan->Wait(100e-3);

        // Using the results obtained above calculate the 20uA MI range's gain
        // and offset cal factors.
        double offset = miopen;

        snprintf(str, sizeof(str), "Offset, %s Range", miRangeStringArray[ridx]);

        expected = 0.0;
        tol = 0.01 * miranges[ridx];
        hiLimit = expected + tol;
        loLimit = expected - tol;
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, offset, expected, loLimit, hiLimit,
                                            DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);

        double gain = (mi - miopen) / isinkref;

        snprintf(str, sizeof(str), "Gain, %s Range", miRangeStringArray[ridx]);

        expected = 1.0;
        tol = 0.5;
        hiLimit = expected + tol;
        loLimit = expected - tol;
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, gain, expected, loLimit, hiLimit,
                                            DLOG_SCALE_NONE, DLOG_UNIT_NONE, str);

        migain[ch-1][ridx] = gain;
        mioffset[ch-1][ridx] = offset;
    }

    SYS.Disconnect(DMMPin, VS1KPin);

    VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, 0);
    VIDIAG.WriteRegister(slot, 0, CH_REL_MEAS_FORCE, 0);
    VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, 0);

    return(dlogPassed);
}


bool VS1K_CAL::VerifySlot(UINT slot)
{

    bool dlogPassed = true;

    // Use the cal data
    VIDIAG.SetDebug(VS1K_DEBUG_CAL_BYPASS_FV|VS1K_DEBUG_CAL_BYPASS_MV|VS1K_DEBUG_CAL_BYPASS_MI, false);
    VIDIAG.SetDebug(VS1K_DEBUG_CAL_BYPASS_FV|VS1K_DEBUG_CAL_BYPASS_MV|VS1K_DEBUG_CAL_BYPASS_MI, false);

    PinML slotpins = _GetPinsForSlot(slot);
//    VI.Initialize(slotpins);  // Reads in calfile
//    cout << "slotpins : " << slotpins << endl;
    VIDIAG.InitializeSlot(slot);  // Reads in calfile
    TIME.Wait(100e-3);

    USHORT chan_list = 0xFF;

    dlogPassed &= CalVerifyFV(slot, chan_list);
    dlogPassed &= CalVerifyMV(slot, chan_list);
    dlogPassed &= CalVerifyMI(slot, chan_list);

    return(dlogPassed);
}


bool VS1K_CAL::CalVerifyFV(UINT slot, USHORT chan_list)
{
    const int dvm_samples = 4;
    bool dlogPassed = true;
    char str[50];

    DCV::GenericDlog::DLogTestTitle("Force Voltage Vrf");

    VIDIAG.SetDebug(VS1K_DEBUG_SOURCE_OVERRANGE, true);

    PinM DMMPin(DMMPinNameStr);

    if (!DMMPin.Valid()) {
	DCV::GenericDlog::DLogAbortMessage(slot, /*chan*/TR_NO_INT, /*testID*/0, 
				"DMM Missing, cannot calibrate VS1K: ","Skipping to next task" );
        return false;
    }
        
    PinML VS1KPin = _GetFirstPinForSlot( slot);

    if (!VS1KPin.Valid()) {
	DCV::GenericDlog::DLogAbortMessage(slot, /*chan*/TR_NO_INT, /*testID*/0, 
				"VS1KPin Missing, cannot calibrate VS1K: ","Skipping to next task");
        return false;
    }

    DMM.Initialize(DMMPin);
    DMM.SetMeasureSamples(DMMPin, dvm_samples);
    SYS.Connect (VS1KPin,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
                 DMMPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);

    //Turn off all channels, set some parameters
    for (int ch = 1; ch <= VS1K_NUM_CHANNELS; ch++) {
        VIDIAG.ForceVChannel(slot, ch, 0.0, 100);
        VIDIAG.SetBandwidthChannel(slot, ch, 800);
        VIDIAG.SetCompensation(slot, ch, VI_COMP_MIN_RISE_TIME);
    }
    DelayMan->Wait(20e-3);

    // Measure on the 100V range, direct to voltmeter.
	
    VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, CAL_SYSCALBUS_HI | CAL_SYSCALBUS_LO | CAL_HI_FS_OUT | CAL_LO_TO_GND);
    double vrange = 100;

    for (UINT ch = 1; ch <= VS1K_NUM_CHANNELS; ch++) {
        if (chan_list & (1 << (ch - 1))) {

            VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, REL_CAL_HI << (ch - 1));
        
            for (int fv = 0; fv <= 100; fv += 10) {

                int testID = (int)vrange*10 + fv;

                VIDIAG.ForceVChannel(slot, ch, fv, vrange);
                DelayMan->Wait(20e-3);
    	 
                double result = dmm_measure(DMMPin, 100);

                snprintf(str, sizeof(str), "%iV, Force Voltage, 100V range", fv);

                double tol = (0.001 * fv) + (0.001 * vrange);
                dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, result, fv, fv-tol, fv+tol,
                                                    DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);
            }

            // Shut the channel off
            VIDIAG.ForceVChannel(slot, ch, 0.0, vrange);
            DelayMan->Wait(20e-3);
        }
    }

    // Now calibrate the divide-by-100 attenuator

    // Measure 90V on 100V range with DVM
    int ch = 1;
    VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, REL_CAL_HI << (ch - 1));

    VIDIAG.ForceVChannel(slot, ch, 90.0, 100.0);
    DelayMan->Wait(20e-3);

    double direct90 = dmm_measure(DMMPin, 100);

    // Now measure again with attenuator switched in
    VIDIAG.ForceVChannel(slot, ch, 0.0, 100.0);
    DelayMan->Wait(20e-3);

    VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, CAL_SYSCALBUS_HI | CAL_SYSCALBUS_LO | CAL_HI_DIV100_IN | CAL_DIV100_OUT | CAL_LO_TO_GND);

    VIDIAG.ForceVChannel(slot, ch, 90.0, 100.0);
    DelayMan->Wait(20e-3);

    double atten90 = dmm_measure(DMMPin, 1) * 100.0;

    // Shut the channel off
    VIDIAG.ForceVChannel(slot, ch, 0.0, vrange);
    DelayMan->Wait(20e-3);

    double atten_gain = 1.0; //atten90 / direct90;
    double atten_offset = 0.0;

    // Measure 1000V with attenuator switched in
    
    vrange = 1000;

    for (UINT ch = 1; ch <= VS1K_NUM_CHANNELS; ch++) {
        if (chan_list & (1 << (ch - 1))) {

            VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, REL_CAL_HI << (ch - 1));
        
            for (int v = 0; v <= 10; v++) {
        
                int testID = (int)vrange*10 + v;


                double fv = ((v*100) - atten_offset) / atten_gain; // Correct for the atten error
                    
                VIDIAG.ForceVChannel(slot, ch, fv, 1000);
                DelayMan->Wait(20e-3);
    	 
                double result = dmm_measure(DMMPin, 100) * 100.0;

                snprintf(str, sizeof(str), "%iV, Force Voltage, 1000V Range", v*100);
                double tol = (0.001 * fv) + (0.001 * vrange);
                dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, result, fv, fv-tol, fv+tol,
                                                    DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);
            }

            // Shut the channel off
            VIDIAG.ForceVChannel(slot, ch, 0.0, vrange);
            DelayMan->Wait(20e-3);

        }
    }

    return(dlogPassed);
}


bool VS1K_CAL::CalVerifyMV(UINT slot, USHORT chan_list)
{
    const int dvm_samples = 4;
    bool dlogPassed = true;
    char str[50];

    const double tolerance = 0.001;
    double lo_tol = 1.0 - tolerance;
    double hi_tol = 1.0 + tolerance;
    const int samples = 512; //128;
    const double timeout = 500e-3;
        
    DCV::GenericDlog::DLogTestTitle("Measure Voltage Vrf");

    // Calibrate the Measure Hi/Lo MV inputs using the corresponding source channel measured
    // with the DVM via the 100:1 calibrated divider

    // Voltage Ranges
    double mvranges[] = { 100, 200, 500, 1000 };
    double fvranges[] = { 100, 1000, 1000, 1000 };
    double dvmranges[] = { 1, 10, 10, 10 };

    PinM DMMPin(DMMPinNameStr);

    if (!DMMPin.Valid()) {
	DCV::GenericDlog::DLogAbortMessage(slot, /*chan*/TR_NO_INT, /*testID*/0, 
				"DMM Missing, cannot calibrate VS1K: ","Skipping to next task" );
        return false;
    }
        
    PinML VS1KPin = _GetFirstPinForSlot( slot);

    if (!VS1KPin.Valid()) {
	DCV::GenericDlog::DLogAbortMessage(slot, /*chan*/TR_NO_INT, /*testID*/0, 
				"VS1KPin Missing, cannot calibrate VS1K: ","Skipping to next task");
        return false;
    }

    DMM.Initialize(DMMPin);
    DMM.SetMeasureSamples(DMMPin, dvm_samples);
    SYS.Connect (VS1KPin,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
                 DMMPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);

    VIDIAG.SetDebug(VS1K_DEBUG_METER_INTERNAL, true);

    // Turn off all channels
    for (int ch = 1; ch <= VS1K_NUM_CHANNELS; ch++) 
        VIDIAG.ForceVChannel(slot, ch, 0, 100);

    VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, CAL_SYSCALBUS_HI | CAL_SYSCALBUS_LO | CAL_HI_DIV100_IN | CAL_DIV100_OUT | CAL_LO_TO_GND);

    for (UINT ch = 1; ch <= VS1K_NUM_CHANNELS; ch++) {
        if (chan_list & (1 << (ch - 1))) {

            int testID = 100;

            // Turn the measure filter off
            VIDIAG.SetMeasureFilterChannel(slot, ch, VI_FILTER_BYPASS);

            // Connect SENSE_P
            VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, REL_CAL_HI << (ch - 1));
            VIDIAG.WriteRegister(slot, 0, CH_REL_MEAS_FORCE, REL_MEAS_FORCE_P << (ch - 1));
            VIDIAG.ConnectVMInternal(slot, ch, VM_MUX_P_SENSE_P, VM_MUX_M_GND);

            for (int ridx = 0; ridx < 4; ridx++) {
        
                for (int v  = 0; v <= 10; v++) {
        
                    double fv = v * mvranges[ridx]/10;
                    VIDIAG.ForceVChannel(slot, ch, fv, fvranges[ridx]);
                    DelayMan->Wait(20e-3);
 
                    // Measure with the DVM   	 
                    double meas_dvm = 100 * dmm_measure(DMMPin, dvmranges[ridx]);

                    // Now measure with the channel
                    VIDIAG.SetMeasureVChannel(slot, ch, mvranges[ridx], samples);
                    VIDIAG.StartMeasureChannel(slot, ch, samples, VI_MEASURE_V);
                    VIDIAG.WaitForMeasureDone(slot, ch, VI_MEASURE_V, timeout);
                    double result = VIDIAG.ReadMeasureAverageChannel(slot, ch, VI_MEASURE_V, samples, mvranges[ridx]);
            
                    snprintf(str, sizeof(str), "%gV, Measure Voltage, SENSE_P, %gV Range", fv, mvranges[ridx]);
                    double tol = (0.001 * fv) + (0.001 * mvranges[ridx]);
                    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, result, meas_dvm,
                                                         meas_dvm-tol, meas_dvm+tol, 
                                                         DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);

                }            
            }

            // Shut the channel off
            VIDIAG.ForceVChannel(slot, ch, 0.0, 1000);
            DelayMan->Wait(20e-3);


            // Now do SENSE_M
            VIDIAG.WriteRegister(slot, 0, CH_REL_MEAS_SHORT, REL_MEAS_SHORT << (ch - 1));
            VIDIAG.ConnectVMInternal(slot, ch, VM_MUX_P_GND, VM_MUX_M_SENSE_M);

            for (int ridx = 0; ridx < 4; ridx++) {
        
                for (int v  = 0; v <= 10; v++) {
        
                    double fv = v * mvranges[ridx]/10;
                    VIDIAG.ForceVChannel(slot, ch, fv, fvranges[ridx]);
                    DelayMan->Wait(20e-3);
 
                    // Measure with the DVM   	 
                    double meas_dvm = 100 * dmm_measure(DMMPin, dvmranges[ridx]);

                    // Now measure with the channel
                    VIDIAG.SetMeasureVChannel(slot, ch, mvranges[ridx], samples);
                    VIDIAG.StartMeasureChannel(slot, ch, samples, VI_MEASURE_V);
                    VIDIAG.WaitForMeasureDone(slot, ch, VI_MEASURE_V, timeout);
                    double result = -1 * VIDIAG.ReadMeasureAverageChannel(slot, ch, VI_MEASURE_MS_LS, samples, mvranges[ridx]);
            
                    snprintf(str, sizeof(str), "%gV, Measure Voltage, SENSE_M, %gV Range", fv, mvranges[ridx]);
                    double tol = (0.001 * fv) + (0.001 * mvranges[ridx]);
                    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, result, meas_dvm,
                                                         meas_dvm-tol, meas_dvm+tol, 
                                                         DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);
                }            
            }

            // Shut the channel off
            VIDIAG.ForceVChannel(slot, ch, 0.0, 1000);
            DelayMan->Wait(20e-3);

        }
    }

    VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, 0);
    VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, 0);
    VIDIAG.WriteRegister(slot, 0, CH_REL_MEAS_FORCE, 0);
    VIDIAG.WriteRegister(slot, 0, CH_REL_MEAS_SHORT, 0);
    DelayMan->Wait(20e-3);

    return(dlogPassed);
}             


bool VS1K_CAL::CalVerifyMI(UINT slot, USHORT chan_list)
{
    const int dvm_samples = 4;
    bool dlogPassed = true;

    double refmeas[4][11];
    char str[50];

    const double tolerance = 0.001;
    double lo_tol = 1.0 - tolerance;
    double hi_tol = 1.0 + tolerance;
    const int samples = 512; //128;
    const double timeout = 500e-3;

    const double miranges[] = { 20e-6, 200e-6, 2e-3, 20e-3 };
    const char* miRangeStringArray[] = { "20uA", "200uA", "2mA", "20mA" };
    const double isinkranges[] = { 400e-6, 400e-6, 40e-3, 40e-3 };
    const double dvmranges[] = { 10e-3, 10e-3, 10e-3, 100e-3 };
    double miopen = 0.0;

    DCV::GenericDlog::DLogTestTitle("Measure Current Vrf");

    PinM DMMPin(DMMPinNameStr);

    if (!DMMPin.Valid()) {
	DCV::GenericDlog::DLogAbortMessage(slot, /*chan*/TR_NO_INT, /*testID*/0, 
				"DMM Missing, cannot calibrate VS1K: ","Skipping to next task" );
        return false;
    }
        
    PinML VS1KPin = _GetFirstPinForSlot( slot);

    if (!VS1KPin.Valid()) {
	DCV::GenericDlog::DLogAbortMessage(slot, /*chan*/TR_NO_INT, /*testID*/0, 
				"VS1KPin Missing, cannot calibrate VS1K: ","Skipping to next task");
        return false;
    }

    DMM.Initialize(DMMPin);
    DMM.SetMeasureSamples(DMMPin, dvm_samples);

    //Turn off all channels, set some parameters
    for (int ch = 1; ch <= VS1K_NUM_CHANNELS; ch++) {
        VIDIAG.ForceVChannel(slot, ch, 0.0, 100);
        VIDIAG.SetBandwidthChannel(slot, ch, 800);
        VIDIAG.SetCompensation(slot, ch, VI_COMP_MIN_RISE_TIME);
    }
    DelayMan->Wait(20e-3);

    VIDIAG.SetCalISink(slot, 0.0, 400e-6);
    DelayMan->Wait(100e-3);

    // First make the reference measurements, using channel 8 as a source so
    // it can recover energy while we verify the other ones
    int ch = 8;
    //    cout << "Taking reference measurements, using channel " << ch << "..." << endl;

    // Start with reference measurements on the higher current ranges
    // in order let residual charge decay from previous voltage measure test that affects 20uA measure range
    for (int ridx = 3; ridx >= 0; ridx--) {

        //        cout << "Range: " << miranges[ridx] << endl;

        if (ridx != 0) {

            if (ridx == 3)
                SYS.Connect (VS1KPin,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
                             DMMPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_I);
        
            // Connect to the system cal bus, excluding the cal isink
            VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, CAL_SYSCALBUS_HI | CAL_SYSCALBUS_LO | CAL_HI_FS_OUT | CAL_LO_TO_GND);
            // We don't need the channel
            VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, 0);

            // Measure the open circuit current with the dvm.
            DelayMan->Wait(ridx*50e-3); // allow enough time for any residual charge to decay
            miopen = dmm_measure(DMMPin, dvmranges[ridx]) * -1.0;
            //            cout << "DVM I open circuit = " << miopen << endl;

            // Connect to the system cal bus, including the cal isink
            VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, CAL_SYSCALBUS_HI | CAL_SYSCALBUS_LO | CAL_HI_FS_OUT | CAL_HI_TO_ISINK | CAL_LO_TO_GND);
            DelayMan->Wait(50e-3);
 
        }
        else {

            SYS.Disconnect (VS1KPin, DMMPin);

    	    // Disconnect the system cal bus but leave the channel and cal isink
            VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL,  CAL_HI_TO_ISINK | CAL_LO_TO_GND );
            VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, REL_CAL_HI << (ch - 1));
            DelayMan->Wait(50e-3);
        }
                
        for (int current = 0; current <= 10; current++) {

            double isink = miranges[ridx]*current/10.0;
            VIDIAG.SetCalISink(slot, isink, isinkranges[ridx]);
            DelayMan->Wait(150e-3);

            if (ridx != 0)
                refmeas[ridx][current] = dmm_measure(DMMPin, dvmranges[ridx]) * -1.0 - miopen;
            else {
                // Measure the current on the 20uA range, since the DVM doesn't go to 20uA
                VIDIAG.SetMeasureIChannel(slot, ch, 20e-6, samples);
                VIDIAG.StartMeasureChannel(slot, ch, samples, VI_MEASURE_I);
                if( VIDIAG.WaitForMeasureDone(slot, ch, VI_MEASURE_I, timeout) )
                    cout << "\nMeasure Current TIMEDOUT, " << "isink current: " << isink << endl;
                refmeas[ridx][current] = VIDIAG.ReadMeasureAverageChannel(slot, ch, VI_MEASURE_I, samples, 20e-6);
            }
            //            cout << "Isink = " << isink << "   Meas = " << refmeas[ridx][current] << endl;
            VIDIAG.SetCalISink(slot, 0.0, isinkranges[ridx]);
            DelayMan->Wait(100e-3);
            VIDIAG.WaitForEnergy(slot, ch, 3.0);  // arbitrarily large timeout
        }
        
    }

    SYS.Disconnect(DMMPin, VS1KPin);

	// Disconnect the system cal bus but leave the channel and cal isink
    VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, CAL_HI_TO_ISINK | CAL_LO_TO_GND );

    DelayMan->Wait(5e-3);

    // Now do the verification
    for (UINT ch = 1; ch <= VS1K_NUM_CHANNELS; ch++) {
        if (chan_list & (1 << (ch - 1))) {

            int testID = 100;

            VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, REL_CAL_HI << (ch - 1));
            DelayMan->Wait(5e-3);

            for (int ridx = 0; ridx < 4; ridx++) {

                for (int current = 0; current <= 10; current++) {

                    double isink = miranges[ridx] * current/10.0;

                    VIDIAG.SetCalISink(slot, isink, isinkranges[ridx]);

                    if(ridx==3)
                        DelayMan->Wait(20e-3);
                    else
                    DelayMan->Wait(100e-3);

                    // Measure this current with the channels ammeter.
                    VIDIAG.SetMeasureIChannel(slot, ch, miranges[ridx], samples);
                    VIDIAG.StartMeasureChannel(slot, ch, samples, VI_MEASURE_I);
                    if( VIDIAG.WaitForMeasureDone(slot, ch, VI_MEASURE_I, timeout) )
                        cout << "\nMeasure Current TIMEDOUT, " << "isink current: " << isink << endl;

                    double result = VIDIAG.ReadMeasureAverageChannel(slot, ch, VI_MEASURE_I, samples, miranges[ridx]);

                    snprintf(str, sizeof(str), "Raw current = %g A, %s Range", isink, miRangeStringArray[ridx]);
                    double tol = (0.001 * result) + (0.001 * miranges[ridx]);
                    double expected = refmeas[ridx][current];
                    double hiLimit = refmeas[ridx][current] + tol;
                    double loLimit = refmeas[ridx][current] - tol;
                    // Since reference meeasurement and limits vary from one run to the next, it affects Cpk because the limits are taken from the first run.
                    // First, we datalog with tight limits
                    DcvDlogControl::SetStdfEnable(false);
                    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, result, expected, loLimit, hiLimit, DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);

                    // Then, stdf data is recorded with loose limits
                    DcvDlogControl::SetStdfEnable(true);
                    hiLimit = refmeas[ridx][current] + 100*tol;
                    loLimit = refmeas[ridx][current] - 100*tol;
                    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, result, expected, loLimit, hiLimit, DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);

                    // Error is tested to spec: 0.1% of reading + 0.1% of range
                    double measCurrentError = result - refmeas[ridx][current];

                    snprintf(str, sizeof(str), "Error, Raw current = %g A, %s Range", isink, miRangeStringArray[ridx]);
                    tol = (0.001 * result) + (0.001 * miranges[ridx]);
                    expected = 0.0;
                    hiLimit = expected + tol;
                    loLimit = expected - tol;
                    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, ch, measCurrentError, expected, loLimit, hiLimit, DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);

                    VIDIAG.SetCalISink(slot, 0.0, isinkranges[ridx]);
                    VIDIAG.WaitForEnergy(slot, ch, 3.0);  // arbitrarily large timeout
                }
            }
        }
    }

    VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, 0);
    VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, 0);

    return(dlogPassed);
}


PinM VS1K_CAL::_GetFirstPinForSlot( UINT slot)
{
    PinML vs1kpins("ALL_VS1K"); // All pins from adapter board.
    PinM firstpin;
    
    // get first pin in slot
    for( int firstpindx = 0; firstpindx < vs1kpins.GetNumPins() ; firstpindx++) 
    {
        firstpin = vs1kpins[firstpindx];
        if( vs1kpins[firstpindx].GetSlotNumber() == slot )
        {
            firstpin = vs1kpins[firstpindx];
            break;
        }
    }
    return (firstpin);
}

PinML VS1K_CAL::_GetPinsForSlot( UINT slot)
{
    PinML vs1kpins("ALL_VS1K"); // All pins from adapter board.
    PinML slotpins;
    
    // get index of first pin in slot
    PinM  firstpin = _GetFirstPinForSlot(slot);
    int firstpindx = vs1kpins.Find(firstpin);

    // get the 8 pins for the slot
    for( int idx =0; idx < 8 && vs1kpins[firstpindx + idx].ValidPin(); idx++ )
    {
        slotpins += vs1kpins[firstpindx + idx];
    }

   return( slotpins);
}



