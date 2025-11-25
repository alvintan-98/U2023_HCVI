#include <Unison.h>

using namespace std;

void  CbitConnection(PinML OpenPins, PinML ClosePins, FloatS wait)
{
  if (OpenPins.GetNumPins() > 0 || ClosePins.GetNumPins() > 0)
  {
    PinML  all_pins = OpenPins + ClosePins;
    UnsignedM  statusBefore;
    if (wait > 0.0) CBIT.ReadUnsignedStatus(all_pins, statusBefore, UTL_VOID);
    if (OpenPins.GetNumPins() > 0) CBIT.Open(OpenPins);
    if (ClosePins.GetNumPins() > 0) CBIT.Close(ClosePins);
    if (wait > 0.0)
    {
      UnsignedM  statusAfter;
      CBIT.ReadUnsignedStatus(all_pins, statusAfter, UTL_VOID);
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
    VI.Disconnect(Pins);
    TIME.Wait(1ms);

    VI.ForceV(Pins, ForcedVoltage);
    VI.SetClampsI(Pins, MaxAllowedCurrent, MinAllowedCurrent);
    VI.SetMeasureIRange(Pins, MaxExpectedCurrent);
    TIME.Wait(1ms);

    VI.Connect(Pins, VI_TO_DUT, VI_MODE_REMOTE);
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

