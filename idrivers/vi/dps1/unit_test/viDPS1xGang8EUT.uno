Unison:SyntaxRevision7.000000;

__PinType NullPinType {
    __Type = NullPin;
}

__PinType ResPinType {
__Type = ResourcePin;
}

__PinType VIPinType {
__Type = VIPin;
}

__PinType VIAltDps16PinType {
__Type = VIPin;
  Min {
    PinVoltage = __Expression { __String = "0V"; }
  }
  Max {
    PinVoltage = __Expression { __String = "6V"; }
  }
}

__PinType VIGangablePinType {
__Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-0.1A"; }
  }
}

__PinType VIGangableHVPinType {
__Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Max {
    PinCurrent = __Expression { __String = "1.0A"; }
  }
  Max {
    PinVoltage = __Expression { __String = "6.0V"; }
  }
}

__PinType VIGangableUnconstrainedPinType {
__Type = VIPin;
  __ControlFlags EnableGanging = __True;
}

__PinType VIGangableLV_IUnconstrainedPinType {
__Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Max {
    PinVoltage = __Expression { __String = "1.5V"; }
  }
}

__PinType VIGangableHV_IUnconstrainedPinType {
__Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Max {
    PinVoltage = __Expression { __String = "6.0V"; }
  }
}

__PinType VIGang2PinType {
__Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-0.5A"; }
  }
  Max {
    PinCurrent = __Expression { __String = "14A"; }
    PinVoltage = __Expression { __String = "1.5V"; }
  }
}

__PinType VIGang2ConstrainedVPinType {
__Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-16A"; }
    PinVoltage = __Expression { __String = "0.5V"; }
  }
  Max {
    PinCurrent = __Expression { __String = "16A"; }
    PinVoltage = __Expression { __String = "1.0V"; }
  }
}

__PinType VIGang4ConstrainedVPinType {
__Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-32A"; }
    PinVoltage = __Expression { __String = "0.5V"; }
  }
  Max {
    PinCurrent = __Expression { __String = "32A"; }
    PinVoltage = __Expression { __String = "1.0V"; }
  }
}

__PinType VIGangVBadPinType {
__Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-1A"; }
    PinVoltage = __Expression { __String = "-12V"; }
  }
  Max {
    PinCurrent = __Expression { __String = "2A"; }
    PinVoltage = __Expression { __String = "8V"; }
  }
}

__PinType VIGangDps16DisabledPinType {
__Type = VIPin;
  __ControlFlags EnableGanging = __False;
  Min {
    PinCurrent = __Expression { __String = "-0.6A"; }
  }
  Max {
    PinCurrent = __Expression { __String = "3A"; }
  }
}

__PinType VIGang2Dps16PinType {
__Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-0.6A"; }
  }
  Max {
    PinCurrent = __Expression { __String = "3A"; }
  }
}

__PinType VIGang4PinType {
__Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-0.6A"; }
  }
  Max {
    PinCurrent = __Expression { __String = "30A"; }
    PinVoltage = __Expression { __String = "1.5V"; }
  }
}

__PinType VIGang4DisabledPinType {
__Type = VIPin;
  __ControlFlags EnableGanging = __False;
  Min {
    PinCurrent = __Expression { __String = "-0.6A"; }
  }
  Max {
    PinCurrent = __Expression { __String = "30A"; }
    PinVoltage = __Expression { __String = "1.5V"; }
  }
}

__PinType VIGang8PinType {
__Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-64A"; }
  }
  Max {
    PinCurrent = __Expression { __String = "64A"; }
    PinVoltage = __Expression { __String = "1.5V"; }
  }
}
__PinType VIGang8AltPinType {
__Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-64A"; }
  }
  Max {
    PinCurrent = __Expression { __String = "64A"; }
    PinVoltage = __Expression { __String = "1.5V"; }
  }
}
__PinType VIGangImaxBadPinType {
__Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-100A"; }
  }
  Max {
    PinCurrent = __Expression { __String = "100A"; }
  }
}
__PinType VIGang8Dps16CompaPinType {
__Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-16A"; }
  }
  Max {
    PinCurrent = __Expression { __String = "16A"; }
  }
}
__PinType VIGang8AltDps16CompaPinType {
__Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-16A"; }
  }
  Max {
    PinCurrent = __Expression { __String = "16A"; }
  }
}

__PinType VIGang8HVPinType {
__Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "0.1A"; }
    PinVoltage = __Expression { __String = "1.5V"; }
  }
  Max {
    PinCurrent = __Expression { __String = "16A"; }
    PinVoltage = __Expression { __String = "6.0V"; }
  }
}

__PinType VIGang8ConstrainedVPinType {
__Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-64A"; }
    PinVoltage = __Expression { __String = "0.5V"; }
  }
  Max {
    PinCurrent = __Expression { __String = "64A"; }
    PinVoltage = __Expression { __String = "1.0V"; }
  }
}

__AdapterBoard bad_lb {
  __Pin { __Name = pinDps16Compa; __XCoord = (  0,0); __Shape = 16; __PinType = VIGang8Dps16CompaPinType;
    __Connection[0] { __Instrument { "DPS1d" }; __SlotChannel[1] = Slot48.VI_1; __SlotChannel[2] = Slot48.VI_9; }
  }
  __Pin { __Name = pinDps16CompaAlias; __XCoord = (  0,0); __Shape = 16; __PinType = VIGang8Dps16CompaPinType;
    __Connection[0] { __Instrument { "DPS1d" }; __SlotChannel[1] = Slot48.VI_1; __SlotChannel[2] = Slot48.VI_9; }
  }
  __Pin { __Name = pin1GangBad; __XCoord = (  0,0); __Shape = 16; __PinType = VIGang8PinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot33.VI_1; }
  }
  /*
  __Pin { __Name = pinRes; __XCoord = (100,0); __Shape = 16; __PinType = ResPinType;
    __Connection[0] { __Instrument { "DPS1" }; __Resource = shared; __SlotChannel[1] = Slot47.VI_1; }
  }
  __Pin { __Name = pinResourceShared; __XCoord = (100,0); __Shape = 16; __PinType = VIGang4PinType;
    __Connection[0] { __Instrument { "DPS1" }; __Resource = shared; __SlotChannel[1] = Slot47.VI_1; }
  }
  */
  __Pin { __Name = pinDps16CompaGang8; __XCoord = (100,0); __Shape = 16; __PinType = VIGang8AltDps16CompaPinType;
    __Connection[0] { __Instrument { "DPS1d" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot4.VI_9; }
  }
  __Pin { __Name = pinMixBad; __XCoord = (  0,0); __Shape = 16; __PinType = VIGang8AltDps16CompaPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot48.VI_1; }
  }
  __Pin { __Name = pinVBad; __XCoord = (100,0); __Shape = 16; __PinType = VIGangVBadPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot47.VI_1; __SlotChannel[2] = Slot47.VI_9; }
  }
  __Pin { __Name = pinIBad; __XCoord = (100,0); __Shape = 16; __PinType = VIGangImaxBadPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot47.VI_1; __SlotChannel[2] = Slot47.VI_9; }
  }
  __Pin { __Name = pinDps16CompaIBad; __XCoord = (100,0); __Shape = 16; __PinType = VIGangImaxBadPinType;
    __Connection[0] { __Instrument { "DPS1d" }; __SlotChannel[1] = Slot48.VI_1; __SlotChannel[2] = Slot48.VI_9; }
  }
  __Pin { __Name = pinGang4DisabledBad; __XCoord = (  0,0); __Shape = 16; __PinType = VIGang4DisabledPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot47.VI_5; __SlotChannel[2] = Slot47.VI_13; }
  }
  __Pin { __Name = pinDps16CompaGangDisabledBad; __XCoord = (100,0); __Shape = 16; __PinType = VIGangDps16DisabledPinType;
    __Connection[0] { __Instrument { "DPS1d" }; __SlotChannel[1] = Slot48.VI_1; __SlotChannel[2] = Slot48.VI_9; }
  }
  __Pin { __Name = pinMasterBad; __XCoord = (100,0); __Shape = 16; __PinType = VIGang2PinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot47.VI_2; __SlotChannel[2] = Slot47.VI_16; }
  }
  __Pin { __Name = pin1Gangable; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot33.VI_1; }
  } 
  __Pin { __Name = pin5Gang4; __XCoord = (  0,0); __Shape = 16; __PinType = VIGang4PinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_5; __SlotChannel[2] = Slot33.VI_5; }
  } 
  __Pin { __Name = pinMix2Bad; __XCoord = (  0,0); __Shape = 16; __PinType = VIGang2Dps16PinType;
    __Connection[0] { __Instrument { "DPS1d" }; __SlotChannel[1] = Slot3.VI_3; __SlotChannel[2] = Slot33.VI_3; }
  }
  __MaxSite = 2;
}

__AdapterBoard my_lb {
  __Pin { __Name = pin1; __XCoord = (  0,0); __Shape = 16; __PinType = VIGang8PinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot33.VI_1; }
  }
  __Pin { __Name = pin9; __XCoord = (200,0); __Shape = 16; __PinType = VIGang8PinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_9; __SlotChannel[2] = Slot33.VI_9; }
  }
  __Pin { __Name = pinDps16Compa; __XCoord = (  0,0); __Shape = 16; __PinType = VIGang8Dps16CompaPinType;
    __Connection[0] { __Instrument { "DPS1d" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot4.VI_9; }
  }
  __Pin { __Name = trigOut; __XCoord = (0,0); __Shape = 0; __PinType = ResPinType; 
    __Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_2; }
  }
  __Pin { __Name = trigOutShared; __XCoord = (0,0); __Shape = 0; __PinType = ResPinType; 
    __Connection[0] { __Resource = shared; __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_3; }
  }
  __Pin { __Name = pin1Gangable; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot47.VI_1; __SlotChannel[2] = Slot47.VI_9; }
  } 
  __Pin { __Name = pinABGanged; __XCoord = (  0,0); __Shape = 16; __PinType = VIGang2PinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot47.VI_3; __SlotChannel[2] = Slot47.VI_11; }
  } 
  __Pin { __Name = pinConstrainedV; __XCoord = (  0,0); __Shape = 16; __PinType = VIGang8ConstrainedVPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot11.VI_1; __SlotChannel[2] = Slot11.VI_9; }
  } 
  __Pin { __Name = pinGangedVunconstrained; __XCoord = (  0,0); __Shape = 16; __PinType = VIGang8Dps16CompaPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot48.VI_1; __SlotChannel[2] = Slot48.VI_9; }
  } 
  __Pin { __Name = pinGangedHV; __XCoord = (  0,0); __Shape = 16; __PinType = VIGang8HVPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot10.VI_1; __SlotChannel[2] = Slot10.VI_9; }
  } 
  __Pin { __Name = pin1Dps16; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1,DPS16" }; __SlotChannel[1] = Slot6.VI_1; __SlotChannel[2] = Slot6.VI_9; }
  }
  __Pin { __Name = pin3Dps16; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1d,DPS16" }; __SlotChannel[1] = Slot6.VI_3; __SlotChannel[2] = Slot6.VI_11; }
  }
  __Pin { __Name = pin5Dps16; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1,DPS1d,DPS16" }; __SlotChannel[1] = Slot6.VI_5; __SlotChannel[2] = Slot6.VI_13; }
  }
  __MaxSite = 2;
}

__PinGroup pgDps1
{
  __Group = __Expression { __String = "pin1+pin9"; }
}
__PinGroup pgDps16
{
  __Group = __Expression { __String = "pin1Dps16+pin3Dps16+pin5Dps16"; }
}
__PinGroup pgAll
{
  __Group = __Expression { __String = "pgDps1+pinDps16Compa"; }
}
__PinGroup pgDps1Gangable
{
  __Group = __Expression { __String = "pin1Gangable"; }
}

__SyncTable SyncTable1 {
  __SyncRow Sync1 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trigOutShared"; }
    __DestinationPins = __Expression { __String = "pgDps1"; }
  }
  __SyncRow Sync2 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trigOut"; }
    __DestinationPins = __Expression { __String = "pgDps1"; }
  }
  __SyncRow Sync3_bad {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "trigOut"; }
    __DestinationPins = __Expression { __String = "pinDps16Compa"; }
  }
}

__OperatorVariable GangMultiplier {
  __Comment = "";
  __Expression = __Expression { __String = "8"; }
  __UserMode = Production;
}

__TestProg my_test {
  __ParamCheck = 1;
  __OperatorVariable[0] = GangMultiplier;
  __AdapterBoard = my_lb;
}
