//---------------------------------------------------------------------------------------------------------------------
// Dctm.h
//---------------------------------------------------------------------------------------------------------------------
//
// 2007-04-03 jvf   SPR 113322 - created
//---------------------------------------------------------------------------------------------------------------------
#ifndef Dctm_H
#define Dctm_H

//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
#include "GDctm.h"
#include "DctmBoard.h"
#include "DctmIDriver.h"
#include "../IDriver.h"

//---------------------------------------------------------------------------------------------------------------------
// CLASS Dctm
//---------------------------------------------------------------------------------------------------------------------
class IDRIVERS_API Dctm : public StiIDriver
{
  public:

    // ***** init methods *****
		STISTATUS BoardInit (UINT slot)
			{ return DctmBoardInit(slot, 0.0); }

    STISTATUS BoardInit (UINT slot, double setpoint)
      { return DctmBoardInit(slot, setpoint); }
  
    STISTATUS SetDefault (UINT slot)
      { return DctmSetDefault(slot); }

    STISTATUS SetDefault (UINT slot, UINT pin)
      { return DctmSetDefault(slot, pin); }

    STISTATUS SetDCDefault (UINT slot, UINT pin)
      { return DctmSetDCDefault(slot, pin); }

    STISTATUS SetACDefault (UINT slot, UINT pin)
      { return DctmSetACDefault(slot, pin); }



    // ***** board methods *****
    STISTATUS GetMonitor (UINT slot, DCTM_BRD_MONITOR monitor, double* value)
      { return DctmGetMonitor(slot, monitor, value); }

    STISTATUS GetMonitor (UINT slot, UINT pin, DCTM_MONITOR monitor, double* value)
      { return DctmGetMonitor(slot, pin, monitor, value); }

    STISTATUS GetStatus (UINT slot, DCTM_BRD_FLAG flag, bool* status)
      { return DctmGetStatus(slot, flag, status); }

    STISTATUS GetStatus (UINT slot, UINT pin, DCTM_FLAG flag, bool* status)
      { return DctmGetStatus(slot, pin, flag, status); }

    STISTATUS ConnectTestPoint (UINT slot, UINT pin, DCTM_TEST_POINT test_point, DCTM_TEST_POINT_SELECTION selection)
      { return DctmConnectTestPoint(slot, pin, test_point, selection); }



    // ***** dc methods *****
    STISTATUS ConnectDC (UINT slot, UINT pin, unsigned long long relays_close)
      { return DctmConnectDC(slot, pin, relays_close); }

    STISTATUS DisconnectDC (UINT slot, UINT pin, unsigned long long relays_open)
      { return DctmDisconnectDC(slot, pin, relays_open); }

    STISTATUS GenerateDCSelfTestTriggers (UINT slot, UINT pin)
      { return DctmGenerateDCSelfTestTriggers(slot, pin); }

    STISTATUS GetDCBoardID(UINT slot, unsigned short* board_id) const
      { return DctmGetBoardID(slot, DCTM_STAGE_DC, board_id); }

    STISTATUS GetDCFPGARevision(UINT slot, unsigned short* fpga_revision) const
      { return DctmGetFPGARevision(slot, DCTM_STAGE_DC, fpga_revision); }

    STISTATUS SetTRMDMode (UINT slot, DCTM_TRMD_MODE mode, double setpoint = 0.0)
      { return DctmSetTRMDMode(slot, mode, setpoint); }



    // ***** dc source methods *****
    STISTATUS GetDCSrcOutput (UINT slot, UINT pin, double* src_value)
      { return DctmGetDCSrcOutput(slot, pin, src_value); }

    STISTATUS LoadDCSrcFactors (UINT slot)
      { return DctmLoadDCSrcFactors(slot); }

    STISTATUS SetDCSrcBuckRefDAC (UINT slot, unsigned short code)
      { return DctmSetDCSrcBuckRefDAC(slot, code); }

    STISTATUS SetDCSrcBuckRefMode (UINT slot, UINT pin, DCTM_DSRC_BUCK_REF_MODE mode)
      { return DctmSetDCSrcBuckRefMode(slot, pin, mode); }

    STISTATUS SetDCSrcCoarseDAC (UINT slot, UINT pin, DCTM_DSRC_COARSE_DAC coarse_dac)
      { return DctmSetDCSrcCoarseDAC(slot, pin, coarse_dac); }
    STISTATUS SetDCSrcConnection (UINT slot, UINT pin, DCTM_DSRC_CONN conn)
      { return DctmSetDCSrcConnection(slot, pin, conn); }

    STISTATUS SetDCSrcDAC (UINT slot, UINT pin, DCTM_DSRC_DAC dac, unsigned short code)
      { return DctmSetDCSrcDAC(slot, pin, dac, code); }

    STISTATUS SetDCSrcDiffMode (UINT slot, UINT pin, DCTM_DSRC_DIFF_MODE diff)
      { return DctmSetDCSrcDiffMode(slot, pin, diff); }

    STISTATUS SetDCSrcFineBuck (UINT slot, UINT pin, DCTM_DSRC_FINE_BUCK fine_buck)
      { return DctmSetDCSrcFineBuck(slot, pin, fine_buck); }

    STISTATUS SetDCSrcOffset (UINT slot, UINT pin, double offset)
      { return DctmSetDCSrcOffset(slot, pin, offset); }

    STISTATUS SetDCSrcOffsetToGround (UINT slot, UINT pin)
      { return DctmSetDCSrcOffsetToGround(slot, pin); }

    STISTATUS SetDCSrcOutput (UINT slot, UINT pin, double output)
      { return DctmSetDCSrcOutput(slot, pin, output); }

    STISTATUS SetDCSrcRange (UINT slot, UINT pin, double level, double* range = NULL)
      { return DctmSetDCSrcRange(slot, pin, level, range); }

    STISTATUS SetDCSrcSignalGenerator (UINT slot, UINT pin, DCTM_DSRC_WAVEFORM waveform, double from, unsigned int steps, double step)
      { return DctmSetDCSrcSignalGenerator(slot, pin, waveform, from, steps, step); }

    STISTATUS StartDCSrc (UINT slot, UINT pin, SYNCBUS_LINE trigger, unsigned int triggers = 0, double period = 0.0)
      { return DctmStartDCSrc(slot, pin, trigger, triggers, period); }

    STISTATUS StopDCSrc (UINT slot, UINT pin)
      { return DctmStopDCSrc(slot, pin); }


    // ***** dc measure methods *****
    STISTATUS GetDCMsrPointsCaptured (UINT slot, UINT pin, unsigned int* points)
      { return DctmGetDCMsrPointsCaptured(slot, pin, points); }

		STISTATUS GetDCMsrOverrangeStatus (UINT slot, UINT pin, int ovrrngFlag, bool *result)
			{ return	DctmGetDCMsrOverrangeStatus(slot, pin, ovrrngFlag, result ); }

    STISTATUS GetDCMsrValue (UINT slot, UINT pin, DCTM_DMSR_RESULT result, double* msr_value)
      { return DctmGetDCMsrValue(slot, pin, result, msr_value); }

    STISTATUS GetDCMsrValues (UINT slot, UINT pin, double* hi, double* lo, double* mh, double* ml)
      { return DctmGetDCMsrValues(slot, pin, hi, lo, mh, ml); }
 
    STISTATUS ReadDCMsrCapture (UINT slot, UINT pin, double* data, double wait = 1.0, bool* clipping = NULL, bool dut = false)
      { return DctmReadDCMsrCapture(slot, pin, data, wait, clipping, dut); }

    STISTATUS ReadDCMsrCapture (UINT slot, UINT pin, double* hi_data, double* lo_data, double* ss_data, double wait = 1.0, bool* clipping = NULL, bool dut = false)
      { return DctmReadDCMsrCapture(slot, pin, hi_data, lo_data, ss_data, wait, clipping, dut); }

    STISTATUS SetDCMsrCapture (UINT slot, UINT pin, unsigned int points, DCTM_DMSR_CAPTURE_MODE mode, unsigned int samples, double delay)
      { return DctmSetDCMsrCapture(slot, pin, points, mode, samples, delay); }
    STISTATUS SetDCMsrConnection (UINT slot, UINT pin, DCTM_DMSR_CONN conn)
      { return DctmSetDCMsrConnection(slot, pin, conn); }

    STISTATUS SetDCMsrFilter (UINT slot, UINT pin, DCTM_DMSR_FILTER filter)
      { return DctmSetDCMsrFilter(slot, pin, filter); }

    STISTATUS SetDCMsrMode (UINT slot, UINT pin, DCTM_DMSR_MODE mode)
      { return DctmSetDCMsrMode(slot, pin, mode); }

    STISTATUS SetDCMsrRange (UINT slot, UINT pin, double level, double* range = NULL)
      { return DctmSetDCMsrRange(slot, pin, level, range); }

    STISTATUS SetDCMsrSignalInversion (UINT slot, UINT pin, DCTM_DMSR_INVERSION hi, DCTM_DMSR_INVERSION lo)
      { return DctmSetDCMsrSignalInversion(slot, pin, hi, lo); }

    STISTATUS StartDCMsr (UINT slot, UINT pin, SYNCBUS_LINE trigger = SYNCBUS_LINE_DISABLED, unsigned int triggers = 0, double period = 0.0)
      { return DctmStartDCMsr(slot, pin, trigger, triggers, period); }

    STISTATUS StopDCMsr (UINT slot, UINT pin)
      { return DctmStopDCMsr(slot, pin); }

		STISTATUS WaitDCMsr (UINT slot, UINT pin, double wait)
			{ return DctmWaitDCMsr(slot, pin, wait); }


    // ***** ac methods *****
    STISTATUS ConnectAC (UINT slot, UINT pin, unsigned long long relays_close)
      { return DctmConnectAC(slot, pin, relays_close); }

    STISTATUS DisconnectAC (UINT slot, UINT pin, unsigned long long relays_open)
      { return DctmDisconnectAC(slot, pin, relays_open); }

    STISTATUS GetACBoardID(UINT slot, unsigned short* board_id) const
      { return DctmGetBoardID(slot, DCTM_STAGE_AC, board_id); }

    STISTATUS GetACFPGARevision(UINT slot, unsigned short* fpga_revision) const
      { return DctmGetFPGARevision(slot, DCTM_STAGE_AC, fpga_revision); }

    void SetupACDDS(UINT slot, DCTM_AC_DDS dds, double frequency, bool reset)
      { DctmSetupACDDS(slot, dds, frequency, reset); }



    // ***** ac source methods *****
    STISTATUS GetACSrcInitialPhase (UINT slot, UINT pin, double* phase)
      { return DctmGetACSrcInitialPhase(slot, pin, phase); }

    STISTATUS SetACSrcAmplitude (UINT slot, UINT pin, double amplitude, unsigned short index = 1)
      { return DctmSetACSrcAmplitude(slot, pin, amplitude, index); }

    STISTATUS SetACSrcConfiguration (UINT slot, UINT pin, DCTM_ASRC_CONFIG config)
      { return DctmSetACSrcConfiguration(slot, pin, config); }

    STISTATUS SetACSrcConnection (UINT slot, UINT pin, DCTM_ASRC_CONN_OUT conn)
      { return DctmSetACSrcConnection(slot, pin, conn); }

    STISTATUS SetACSrcDAC (UINT slot, UINT pin, DCTM_ASRC_DAC dac, unsigned short code)
      { return DctmSetACSrcDAC(slot, pin, dac, code); }

    STISTATUS SetACSrcDACMute (UINT slot, UINT pin, DCTM_ASRC_DAC dac, bool mute)
      { return DctmSetACSrcDACMute(slot, pin, dac, mute); }

    STISTATUS SetACSrcDifferentialOffset (UINT slot, UINT pin, double offset, DCTM_ASRC_DAC dac = DCTM_ASRC_DAC_SINE)
      { return DctmSetACSrcDifferentialOffset(slot, pin, offset, dac); }

    STISTATUS SetACSrcFilter (UINT slot, DCTM_ASRC_NOTCH filter)
      { return DctmSetACSrcFilter(slot, filter); }

    STISTATUS SetACSrcFrequency (UINT slot, UINT pin, double frequency, unsigned short index = 1, DCTM_ASRC_DAC dac = DCTM_ASRC_DAC_SINE, bool force = false)
      { return DctmSetACSrcFrequency(slot, pin, frequency, index, dac, force); }

    STISTATUS SetACSrcFundamental (UINT slot, UINT pin, double frequency, double amplitude, double phase, double dc = 0.0)
      { return DctmSetACSrcFundamental(slot, pin, frequency, amplitude, phase, dc); }

    STISTATUS SetACSrcHarmonic (UINT slot, UINT pin, unsigned short harmonic, double amplitude, double phase)
      { return DctmSetACSrcHarmonic(slot, pin, harmonic, amplitude, phase); }

    STISTATUS SetACSrcOffset (UINT slot, UINT pin, double offset)
      { return DctmSetACSrcOffset(slot, pin, offset); }

    STISTATUS SetACSrcPhase (UINT slot, UINT pin, double phase, unsigned short index = 1)
      { return DctmSetACSrcPhase(slot, pin, phase, index); }

    STISTATUS SetACSrcRange (UINT slot, UINT pin, double level, double* range = NULL, bool force = false)
      { return DctmSetACSrcRange(slot, pin, level, range, force); }

    STISTATUS SetACSrcTrigger (UINT slot, UINT pin, DCTM_ASRC_TRIGGER trigger)
      { return DctmSetACSrcTrigger(slot, pin, trigger); }

    STISTATUS SetACSrcWaveform (UINT slot, UINT pin, double frequency, double amplitude, double phase, unsigned short wave = 1, DCTM_ASRC_DAC dac = DCTM_ASRC_DAC_SINE)
      { return DctmSetACSrcWaveform(slot, pin, frequency, amplitude, phase, wave, dac); }

    STISTATUS SetACSrcWaveformShape (UINT slot, UINT pin, DCTM_ASRC_WAVEFORM waveform)
      { return DctmSetACSrcWaveformShape(slot, pin, waveform); }

    STISTATUS StartACSrc (UINT slot, UINT pin, SYNCBUS_LINE trigger = SYNCBUS_LINE_DISABLED)
      { return DctmStartACSrc(slot, pin, trigger); }

    STISTATUS StopACSrc (UINT slot, UINT pin)
      { return DctmStopACSrc(slot, pin); }



    // ***** ac measure methods *****
    STISTATUS ReadACMsrCapture (UINT slot, UINT pin, double* data, double wait = 1.0, bool* clipping = NULL, signed int* raw_data = NULL)
      { return DctmReadACMsrCapture(slot, pin, data, wait, clipping, raw_data); }

    STISTATUS SetACMsrCapture (UINT slot, UINT pin, unsigned int samples, double tone = 0.0, unsigned short utp_average = 1)
      { return DctmSetACMsrCapture(slot, pin, samples, tone, utp_average); }

    STISTATUS SetACMsrClock (UINT slot, UINT pin, DCTM_AMSR_CLOCK clock, bool wait_marker = true)
      { return DctmSetACMsrClock(slot, pin, clock, wait_marker); }

    STISTATUS SetACMsrConfiguration (UINT slot, UINT pin, DCTM_AMSR_CONFIG config)
      { return DctmSetACMsrConfiguration(slot, pin, config); }

    STISTATUS SetACMsrConnection (UINT slot, UINT pin, DCTM_AMSR_CONN conn)
      { return DctmSetACMsrConnection(slot, pin, conn); }

    STISTATUS SetACMsrDelay (UINT slot, UINT pin, double delay)
      { return DctmSetACMsrDelay(slot, pin, delay); }

    STISTATUS SetACMsrFilter (UINT slot, UINT pin, DCTM_AMSR_FILTER filter)
      { return DctmSetACMsrFilter(slot, pin, filter); }

    STISTATUS SetACMsrMode (UINT slot, UINT pin, DCTM_AMSR_MODE mode)
      { return DctmSetACMsrMode(slot, pin, mode); }

    STISTATUS SetACMsrPoints (UINT slot, UINT pin, unsigned int points, unsigned short utp_average = 1)
      { return DctmSetACMsrPoints(slot, pin, points, utp_average); }

    STISTATUS SetACMsrRange (UINT slot, UINT pin, double level, double* range = NULL)
      { return DctmSetACMsrRange(slot, pin, level, range); }

    STISTATUS SetACMsrSampleRate (UINT slot, double sample_rate)
      { return DctmSetACMsrSampleRate(slot, sample_rate); }

    STISTATUS SetACMsrTrigger (UINT slot, UINT pin, DCTM_AMSR_TRIGGER trigger)
      { return DctmSetACMsrTrigger(slot, pin, trigger); }

    STISTATUS StartACMsr (UINT slot, UINT pin, SYNCBUS_LINE trigger = SYNCBUS_LINE_DISABLED, double delay = 0.0)
      { return DctmStartACMsr(slot, pin, trigger, delay); }

    STISTATUS StopACMsr (UINT slot, UINT pin)
      { return DctmStopACMsr(slot, pin); }

		STISTATUS WaitACMsr (UINT slot, UINT pin, double wait)
			{ return DctmWaitACMsr(slot, pin, wait); }


    // ***** support methods *****
    DctmBoard* GetBoard (UINT slot)                               
      { return DctmGetBoard(slot); }

    const char* GetTraceId (void)                                    
      { return "Dctm Driver"; }

    const char* GetTraceModule (void) 
      { return "Dctm Driver API"; }

    BOOL IsDctm (UINT slot)
      { return GetBoard(slot) ? TRUE : FALSE; }

    BOOL IsThis (UINT slot)
      { return IsDctm(slot); }

    STISTATUS ReadRegister (UINT slot, unsigned short address, unsigned short* value)
      { return DctmReadRegister(slot, address, value); }

    STISTATUS ReadRegister (UINT slot, UINT pin, unsigned short address, unsigned short* value)
      { return DctmReadRegister(slot, pin, address, value); }

    STISTATUS WriteRegister (UINT slot, unsigned short address, unsigned short value, double wait_us = 0.0)
      { STISTATUS status = DctmWriteRegister(slot, address, value); WaitWithSlotWrite((int)wait_us, slot); return status; }

    STISTATUS WriteRegister (UINT slot, UINT pin, unsigned short address, unsigned short value, double wait_us = 0.0)
      { STISTATUS status = DctmWriteRegister(slot, pin, address, value); WaitWithSlotWrite((int)wait_us, slot); return status; }

    STISTATUS ReadDCMemory (UINT slot, unsigned int address, unsigned int words, unsigned short* data)
      { return DctmReadMemory(slot, DCTM_STAGE_DC, address, words, data); }

    STISTATUS ReadACMemory (UINT slot, unsigned int address, unsigned int words, unsigned short* data)
      { return DctmReadMemory(slot, DCTM_STAGE_AC, address, words, data); }

    void SetDebug (DCTM_DEBUG mode)
      { DctmSetDebug(mode); }

    STISTATUS WriteDCMemory (UINT slot, unsigned int address, unsigned int words, unsigned short* data)
      { return DctmWriteMemory(slot, DCTM_STAGE_DC, address, words, data); }

    STISTATUS WriteACMemory (UINT slot, unsigned int address, unsigned int words, unsigned short* data)
      { return DctmWriteMemory(slot, DCTM_STAGE_AC, address, words, data); }








    // FIX to be removed
    STISTATUS SetDefault (UINT slot, UINT pin, DCTM_STAGE stage)
      { return stage == DCTM_STAGE_DC ? DctmSetDCDefault(slot, pin) : DctmSetACDefault(slot, pin); }
};

#endif

