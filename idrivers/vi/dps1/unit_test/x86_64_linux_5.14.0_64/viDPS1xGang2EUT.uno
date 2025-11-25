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
    PinCurrent = __Expression { __String = "-16A"; }
    PinVoltage = __Expression { __String = "0V"; }
  }
  Max {
    PinCurrent = __Expression { __String = "16A"; }
    PinVoltage = __Expression { __String = "1.5V"; }
  }
}

__PinType VIGang2Dps16CompaPinType {
__Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "-4A"; }
  }
  Max {
    PinCurrent = __Expression { __String = "4A"; }
  }
}

__PinType VIGang2HVPinType {
__Type = VIPin;
  __ControlFlags EnableGanging = __True;
  Min {
    PinCurrent = __Expression { __String = "0.1A"; }
    PinVoltage = __Expression { __String = "1.5V"; }
  }
  Max {
    PinCurrent = __Expression { __String = "4A"; }
    PinVoltage = __Expression { __String = "6.0V"; }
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

__PinType cbitPinType {
  __Type = CBitPin;
}

__AdapterBoard bad_lb {
  __Pin { __Name = pinDps16Compa; __XCoord = (  0,0); __Shape = 16; __PinType = VIGang2Dps16CompaPinType;
    __Connection[0] { __Instrument { "DPS1d" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot4.VI_9; }
  }
  __Pin { __Name = pin1; __XCoord = (  0,0); __Shape = 16; __PinType = VIGang2PinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot33.VI_1; }
  }
  __Pin { __Name = pinBad; __XCoord = (100,0); __Shape = 16; __PinType = VIGang2PinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot4.VI_9; }
  }
  __Pin { __Name = pinDps16CompaBad; __XCoord = (  0,0); __Shape = 16; __PinType = VIGang2Dps16CompaPinType;
    __Connection[0] { __Instrument { "DPS1d" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot33.VI_1; }
  }
  __MaxSite = 2;
}

__AdapterBoard my_lb {
  __Pin { __Name = pin1; __XCoord = (  0,0); __Shape = 16; __PinType = VIGang2PinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot33.VI_1; }
  }
  __Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = VIGang2PinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_3; __SlotChannel[2] = Slot33.VI_3; }
  }
  __Pin { __Name = pin5; __XCoord = (300,0); __Shape = 16; __PinType = VIGang2PinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_5; __SlotChannel[2] = Slot33.VI_5; }
  }
  __Pin { __Name = pin7; __XCoord = (  0,0); __Shape = 16; __PinType = VIGang2PinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_7; __SlotChannel[2] = Slot33.VI_7; }
  }
  __Pin { __Name = pin9; __XCoord = (200,0); __Shape = 16; __PinType = VIGang2PinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_9; __SlotChannel[2] = Slot33.VI_9; }
  }
  __Pin { __Name = pin11; __XCoord = (300,0); __Shape = 16; __PinType = VIGang2PinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_11; __SlotChannel[2] = Slot33.VI_11; }
  }
  __Pin { __Name = pin13; __XCoord = (300,0); __Shape = 16; __PinType = VIGang2PinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_13; __SlotChannel[2] = Slot33.VI_13; }
  }
  __Pin { __Name = pin15; __XCoord = (200,0); __Shape = 16; __PinType = VIGang2PinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_15; __SlotChannel[2] = Slot33.VI_15; }
  }
  __Pin { __Name = pinDps16Compa; __XCoord = (  0,0); __Shape = 16; __PinType = VIGang2Dps16CompaPinType;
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
  __Pin { __Name = pinConstrainedV; __XCoord = (  0,0); __Shape = 16; __PinType = VIGang2ConstrainedVPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot11.VI_1; __SlotChannel[2] = Slot11.VI_9; }
  } 
  __Pin { __Name = pinGangedVunconstrained; __XCoord = (  0,0); __Shape = 16; __PinType = VIGang2Dps16CompaPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot48.VI_1; __SlotChannel[2] = Slot48.VI_9; }
  } 
  __Pin { __Name = pinGangedHV; __XCoord = (  0,0); __Shape = 16; __PinType = VIGang2HVPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot48.VI_5; __SlotChannel[2] = Slot48.VI_13; }
  } 
  __Pin { __Name = pincbit1; __XCoord = (  0,0); __Shape = 16; __PinType = cbitPinType;
		__Connection[0] { __Instrument { "DPS1CBIT" }; __Resource = shared; __SlotChannel[1] = Slot3.CBIT_1; }
  }
  __Pin { __Name = pincbit2; __XCoord = (100,0); __Shape = 16; __PinType = cbitPinType;
		__Connection[0] { __Instrument { "DPS1CBIT" }; __Resource = shared; __SlotChannel[1] = Slot4.CBIT_9; }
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
  __Group = __Expression { __String = "pin1+pin3+pin5+pin7+pin9+pin11+pin13+pin15"; }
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
  __Expression = __Expression { __String = "2"; }
  __UserMode = Production;
}

__TestProg my_test {
  __ParamCheck = 1;
  __OperatorVariable[0] = GangMultiplier;
  __AdapterBoard = my_lb;
}
