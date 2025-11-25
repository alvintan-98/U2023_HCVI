#include <Unison.h>

using namespace std;

void  Set_MeasSpec(StringS Param, StringM ValidData)
{
    Parameter param1 = Parameter::Find(Param);

    param1.SetMeasureValue(ValidData);
}


void  CbitConnection(PinML OpenPins, PinML ClosePins, FloatS wait)
{
    if (OpenPins.GetNumPins() > 0 || ClosePins.GetNumPins() > 0)
    {
        PinML  all_pins = OpenPins + ClosePins;
        UnsignedM  statusBefore;
        if (wait > 0.0) statusBefore = CBIT.GetUnsignedStatus(all_pins);

        if (OpenPins.GetNumPins() > 0) CBIT.Open(OpenPins);
        if (ClosePins.GetNumPins() > 0) CBIT.Close(ClosePins);

        if (wait > 0.0)
        {
            UnsignedM  statusAfter;
            statusAfter = CBIT.GetUnsignedStatus(all_pins);

            if (statusAfter != statusBefore) TIME.Wait(wait);
        }
    }
}








void  DpinConnection(PinML DisconnectPins, PinML ConnectPins, FloatS wait)
{
  if (DisconnectPins.GetNumPins() > 0)
  {
    DIGITAL.Disconnect(DisconnectPins, DIGITAL_ALL_PATHS);
  }
  if (ConnectPins.GetNumPins() > 0)
  {
    DIGITAL.SetLoadMode(ConnectPins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetDriveState(ConnectPins, DIGITAL_DRV_STATE_OFF);
    DIGITAL.SetDriveMode(ConnectPins, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.Connect(ConnectPins, DIGITAL_DCL_TO_DUT);
    if (wait > 0.0) TIME.Wait(wait);
  }
}


void  DisconnectPowerPin(PinML Pins, FloatS wait)
{
  if (Pins.GetNumPins() > 0)
  {
    VI.Gate(Pins, VI_GATE_OFF_LOZ);
    VI.Disconnect(Pins);
  }
  if (wait > 0.0) TIME.Wait(wait);
}


void  ConnectPowerPin(PinML Pins, FloatS wait)
{
  if (Pins.GetNumPins() > 0)
  {
    VI.Connect(Pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(Pins, VI_GATE_ON);
  }
  if (wait > 0) TIME.Wait(wait);
}


void  ResetPowerPin(PinML Pins, FloatM ForcedVoltage, FloatM MaxAllowedCurrent, FloatM MinAllowedCurrent, FloatM MaxExpectedCurrent, FloatS wait)
{
  if (Pins.GetNumPins() > 0)
  {
    VI.ForceV(Pins, ForcedVoltage);
    TIME.Wait(1ms);

    VI.Gate(Pins, VI_GATE_OFF_LOZ);
    // VI.Disconnect(Pins);
    TIME.Wait(1ms);

    VI.ForceV(Pins, ForcedVoltage);
    VI.SetClampsI(Pins, MaxAllowedCurrent, MinAllowedCurrent);
    VI.SetMeasureIRange(Pins, MaxExpectedCurrent);
    TIME.Wait(1ms);

    // VI.Connect(Pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(Pins, VI_GATE_ON);
  }
  if (wait > 0.0) TIME.Wait(wait);
}


void  DpinDriverPattern(PinML Pins, FloatS wait)
{
  if (Pins.GetNumPins() > 0)
  {
    DIGITAL.SetDriveMode(Pins, DIGITAL_DRV_MODE_PATTERN);
    DIGITAL.SetDriveState(Pins, DIGITAL_DRV_STATE_OFF);
  }
  if (wait > 0.0) TIME.Wait(wait);
}


void  DpinDriverOff(PinML Pins, FloatS wait)
{
  if (Pins.GetNumPins() > 0)
  {
    DIGITAL.SetLoadMode(Pins, DIGITAL_LD_MODE_OFF);
    DIGITAL.SetDriveMode(Pins, DIGITAL_DRV_MODE_OFF);
    DIGITAL.SetDriveState(Pins, DIGITAL_DRV_STATE_OFF);
  }
  if (wait > 0.0) TIME.Wait(wait);
}


void  DpinDriverLow(PinML Pins, FloatS wait)
{
  if (Pins.GetNumPins() > 0)
  {
    DIGITAL.SetDriveMode(Pins, DIGITAL_DRV_MODE_LOW);
    DIGITAL.SetDriveState(Pins, DIGITAL_DRV_STATE_LOW);
  }
  if (wait > 0.0) TIME.Wait(wait);
}


void  DpinDriverHigh(PinML Pins, FloatS wait)
{
  if (Pins.GetNumPins() > 0)
  {
    DIGITAL.SetDriveMode(Pins, DIGITAL_DRV_MODE_HIGH);
    DIGITAL.SetDriveState(Pins, DIGITAL_DRV_STATE_HIGH);
  }
  if (wait > 0.0) TIME.Wait(wait);
}


void  DpinDriveStateOff(PinML Pins, FloatS wait)
{
  if (Pins.GetNumPins() > 0)
  {
    DIGITAL.SetDriveState(Pins, DIGITAL_DRV_STATE_OFF);
  }
  if (wait > 0.0) TIME.Wait(wait);
}


void  DpinDriveStateLow(PinML Pins, FloatS wait)
{
  if (Pins.GetNumPins() > 0)
  {
    DIGITAL.SetDriveState(Pins, DIGITAL_DRV_STATE_LOW);
  }
  if (wait > 0.0) TIME.Wait(wait);
}


void  DpinDriveStateHigh(PinML Pins, FloatS wait)
{
  if (Pins.GetNumPins() > 0)
  {
    DIGITAL.SetDriveState(Pins, DIGITAL_DRV_STATE_HIGH);
  }
  if (wait > 0.0) TIME.Wait(wait);
}


void  DpinDriveState(PinML StateOffPins, PinML StateHighPins, PinML StateLowPins, FloatS wait)
{
  if (StateOffPins.GetNumPins() > 0)
    DIGITAL.SetDriveState(StateOffPins, DIGITAL_DRV_STATE_OFF);
  if (StateHighPins.GetNumPins() > 0)
    DIGITAL.SetDriveState(StateHighPins, DIGITAL_DRV_STATE_HIGH);
  if (StateLowPins.GetNumPins() > 0)
    DIGITAL.SetDriveState(StateLowPins, DIGITAL_DRV_STATE_LOW);
  if (wait > 0.0) TIME.Wait(wait);
}


void  abort_pattern_generator()
{
  DIGITAL.AbortPattern();
}


void  power_up(PinML pin, FloatS voltage)
{
  //VI.SetBandwidthV(pin, VI_COMP_MIN_RISE_TIME, 1000uF);
  //VI.SetBandwidthV(pin, VI_COMP_MIN_RISE_TIME, 100000uF);
  VI.SetBandwidthV(pin, VI_COMP_MIN_RISE_TIME, 1uF);
  //VI.SetBandwidthV(pin, VI_COMP_MIN_SETTLING_TIME, 1uF);
  //VI.SetBandwidthV(pin, VI_COMP_MIN_OVERSHOOT, 0nF);
  VI.SetClampsI(pin, 0.000mA);
  DEBUG.Breakpoint("AfterSetup", "power_up(): AfterSetup");
  TIME.Wait(100ms);
  VI.ForceV(pin, voltage, 7V);
  TIME.Wait(10ms);
//  for (int i = 1; i <= 20; i++)
//  {
//     VI.ForceV(pin, voltage / 20.0 * i, 7V);
//     TIME.Wait(10us);
//  }
  //VI.SetBandwidthV(pin, VI_COMP_MIN_OVERSHOOT, 1uF);
}

void BREAKPOINT(const StringS &breakPointName, const StringS &blockName)
{
  if (DEBUG.BreakpointActive(breakPointName))
  {
    DEBUG.Breakpoint(breakPointName, blockName);
  }
}

void  Wait_Time(FloatS wait)
{
  if (wait > 0.0) TIME.Wait(wait);
}


void  SetCPUFlag(BoolM CPUFlagState)
{
    DIGITAL.SetFlag(DIGITAL_FLAG_CPU, CPUFlagState);
}


void  SetClearCapture()
{
    DIGITAL.ClearAllCaptures();
}


void  ApplyVIForce(PinML Pins, VIForceTypeS ForceType, FloatM ForceValue, FloatM ForceRange, FloatM ClampMaxValue, FloatM ClampMinValue, FloatM MeasureRange, FloatS wait)
{
    if (Pins.GetNumPins() > 0)
    {
	DIGITAL.SetLoadMode(Pins, DIGITAL_LD_MODE_OFF);
        DIGITAL.SetDriveMode(Pins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetDriveState(Pins, DIGITAL_DRV_STATE_OFF);

        VI.Gate(Pins, VI_GATE_OFF_LOZ);
        TIME.Wait(5ms);

        VI.Connect(Pins, VI_TO_DUT, VI_MODE_REMOTE);

        VI.Force(Pins, ForceType, ForceValue, ForceRange, ClampMaxValue, ClampMinValue);

        if (ForceType == VI_FORCE_V)
            VI.SetMeasureIRange(Pins, MeasureRange);
        else
            VI.SetMeasureVRange(Pins, MeasureRange);

        TIME.Wait(5ms);

        VI.Gate(Pins, VI_GATE_ON);
    }
    if (wait > 0.0) TIME.Wait(wait);
}


void  RemoveVIForce(PinML Pins, VIForceTypeS ForceType, FloatM ForceValue, FloatM ForceRange, FloatM ClampMaxValue, FloatM ClampMinValue, FloatM MeasureRange, FloatS wait)
{
    if (Pins.GetNumPins() > 0)
    {
        VI.Gate(Pins, VI_GATE_OFF_LOZ);
        TIME.Wait(5ms);

        VI.Force(Pins, ForceType, ForceValue, ForceRange, ClampMaxValue, ClampMinValue);

        if (ForceType == VI_FORCE_V)
            VI.SetMeasureIRange(Pins, MeasureRange);
        else
            VI.SetMeasureVRange(Pins, MeasureRange);

        TIME.Wait(5ms);

        VI.Disconnect(Pins);
        TIME.Wait(5ms);

    	DIGITAL.SetLoadMode(Pins, DIGITAL_LD_MODE_OFF);
        DIGITAL.SetDriveMode(Pins, DIGITAL_DRV_MODE_PATTERN);
        DIGITAL.SetDriveState(Pins, DIGITAL_DRV_STATE_OFF);
    }

    if (wait > 0.0) TIME.Wait(wait);
}

IntS setup_hdvi_ramp(const FloatS1D &WaveArray, const FloatS &SampleRate)
{
  SyncTable  sync_table = RunTime.GetActiveSyncTable();

  const SyncTableRowInfo  &sync_row0 = sync_table.GetRowInfo(0);

  StringS  wave_name = "HDVI_Wave";
  StringS  sync_ref_name = sync_row0.SyncRefName;
  PinM  dest_hdvi = sync_row0.DestinationPins[0];
  PinM  src_dpin = sync_row0.SourcePin[0];

  FloatS  sample_rate = 1KHz;

  if (SampleRate.Valid()) sample_rate = SampleRate;

  VI.StopWaveform(dest_hdvi);
  DIGITAL.DisconnectSyncRefs();

  DIGITAL.ConnectSyncRefTrigger(sync_ref_name, src_dpin, DIGITAL_CMP_VOH,
                                        EDGE_RISING, DIGITAL_TRIGGER_PULSE);

  VI.SetSource(dest_hdvi, VI_SOURCE_VIS);

  VI.ConnectSourceTrigger (dest_hdvi, VI_TRIGGER_STEP, sync_ref_name);

  // VI.SetBandwidthV(dest_hdvi, VI_COMPENSATION_TYPE:VI_COMP_MIN_OVERSHOOT, 1uF);

  VI.DeleteAllWaveforms();

  FloatM  vrange = VI.GetForceVRange(dest_hdvi);

  VI.DefineWaveform(wave_name, dest_hdvi, VI_FORCE_V);
  VI.SetWaveformRange(wave_name, vrange);
  VI.SetWaveformLoopCount(wave_name, 1);
  VI.LoadWaveform(wave_name, WaveArray);

  VI.SetWaveformSampleRate(wave_name, sample_rate);

  // VI.ConnectRipple(dest_hdvi, VI_RIPPLE_SOURCE, VI_RIPPLE_NONINVERTED);
  VI.SelectWaveform(wave_name, dest_hdvi);
  VI.PrepareWaveform();
  VI.StartWaveform(dest_hdvi);

  DEBUG.Breakpoint("AfterUser", "AfterUser");

  return 0;
}

IntS reset_hdvi_ramp()
{
  SyncTable  sync_table = RunTime.GetActiveSyncTable();

  StringS  wave_name = "HDVI_Wave";
  StringS  sync_ref_name = sync_table.GetRowInfo(0).SyncRefName;
  PinM  dest_hdvi = sync_table.GetRowInfo(0).DestinationPins[0];
  PinM  src_dpin = sync_table.GetRowInfo(0).SourcePin[0];

  VI.StopWaveform(dest_hdvi);
  DIGITAL.DisconnectSyncRefs();
  VI.DisconnectSourceTrigger(dest_hdvi, VI_TRIGGER_STEP);
  VI.DeleteWaveform(wave_name);
  VI.SetSource(dest_hdvi, VI_SOURCE_VIS);

  return 0;
}
