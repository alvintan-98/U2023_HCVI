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

__AdapterBoard bad_lb_dps1_dps16 {
  __Pin { __Name = pin1; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot6.VI_1; }
  }
  __MaxSite = 1;
}

__AdapterBoard bad_lb_dps16_dps1 {
  __Pin { __Name = pin1; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS16" }; __SlotChannel[1] = Slot4.VI_1; }
  }
  __MaxSite = 1;
}

__AdapterBoard bad_lb_dps1d_dps16 {
  __Pin { __Name = pin1; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1d" }; __SlotChannel[1] = Slot6.VI_1; }
  }
  __MaxSite = 1;
}

__AdapterBoard bad_lb_dps1d_dps1 {
  __Pin { __Name = pin1; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1d,DPS1" }; __SlotChannel[1] = Slot3.VI_1; }
  }
  __Pin { __Name = pin2; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1,DPS1d" }; __SlotChannel[1] = Slot33.VI_1; }
  }
  __MaxSite = 1;
}

__AdapterBoard bad_lb_dps1dps1d_dps16 {
  __Pin { __Name = pin1; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1,DPS1d" }; __SlotChannel[1] = Slot6.VI_1; }
  }
  __MaxSite = 1;
}

__AdapterBoard bad_lb_dps1_dps1d_dps16_dps1 {
  __Pin { __Name = pin1; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1,DPS1d,DPS16" }; __SlotChannel[1] = Slot3.VI_1; }
  }
  __Pin { __Name = pin2; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1,DPS16,DPS1d" }; __SlotChannel[1] = Slot3.VI_2; }
  }
  __Pin { __Name = pin3; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1d,DPS16,DPS1" }; __SlotChannel[1] = Slot3.VI_3; }
  }
  __Pin { __Name = pin4; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1d,DPS1,DPS16" }; __SlotChannel[1] = Slot3.VI_4; }
  }
  __Pin { __Name = pin5; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS16,DPS1,DPS1d" }; __SlotChannel[1] = Slot3.VI_5; }
  }
  __Pin { __Name = pin6; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS16,DPS1d,DPS1" }; __SlotChannel[1] = Slot3.VI_6; }
  }
  __MaxSite = 1;
}

__AdapterBoard bad_lb {
  __Pin { __Name = pinDps16Compa; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1d" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot4.VI_9; }
  }
  __Pin { __Name = pin1; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot33.VI_1; }
  }
  __Pin { __Name = pinBad; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot4.VI_9; }
  }
  __Pin { __Name = pinDps16CompaBad; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1d" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot33.VI_1; }
  }
  __MaxSite = 2;
}

__AdapterBoard my_lb {
  __Pin { __Name = pin1; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot33.VI_1; }
  }
  __Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_2; __SlotChannel[2] = Slot33.VI_2; }
  }
  __Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_3; __SlotChannel[2] = Slot33.VI_3; }
  }
  __Pin { __Name = pin4; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_4; __SlotChannel[2] = Slot33.VI_4; }
  }
  __Pin { __Name = pin5; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_5; __SlotChannel[2] = Slot33.VI_5; }
  }
  __Pin { __Name = pin6; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_6; __SlotChannel[2] = Slot33.VI_6; }
  }
  __Pin { __Name = pin7; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_7; __SlotChannel[2] = Slot33.VI_7; }
  }
  __Pin { __Name = pin8; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_8; __SlotChannel[2] = Slot33.VI_8; }
  }
  __Pin { __Name = pin9; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_9; __SlotChannel[2] = Slot33.VI_9; }
  }
  __Pin { __Name = pin10; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_10; __SlotChannel[2] = Slot33.VI_10; }
  }
  __Pin { __Name = pin11; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_11; __SlotChannel[2] = Slot33.VI_11; }
  }
  __Pin { __Name = pin12; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_12; __SlotChannel[2] = Slot33.VI_12; }
  }
  __Pin { __Name = pin13; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_13; __SlotChannel[2] = Slot33.VI_13; }
  }
  __Pin { __Name = pin14; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_14; __SlotChannel[2] = Slot33.VI_14; }
  }
  __Pin { __Name = pin15; __XCoord = (200,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_15; __SlotChannel[2] = Slot33.VI_15; }
  }
  __Pin { __Name = pin16; __XCoord = (300,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot3.VI_16; __SlotChannel[2] = Slot33.VI_16; }
  }
  __Pin { __Name = pinDps16Compa; __XCoord = (  0,0); __Shape = 16; __PinType = VIPinType;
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
  __Pin { __Name = pinSlaveOnly; __XCoord = (100,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot47.VI_2; __SlotChannel[2] = Slot47.VI_10; }
  }
  __Pin { __Name = pin3Gangable; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot47.VI_3; __SlotChannel[2] = Slot47.VI_11; }
  } 
  __Pin { __Name = pinNotGangable; __XCoord = (100,0); __Shape = 16; __PinType = VIPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot47.VI_4; __SlotChannel[2] = Slot47.VI_12; }
  }
  __Pin { __Name = pinNull; __XCoord = (100,0); __Shape = 16; __PinType = NullPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot47.VI_7; __SlotChannel[2] = Slot47.VI_15; }
  }
  __Pin { __Name = pin5Gangable; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot47.VI_5; __SlotChannel[2] = Slot47.VI_13; }
  } 
  __Pin { __Name = pin6Slave; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot47.VI_6; __SlotChannel[2] = Slot47.VI_14; }
  } 
  __Pin { __Name = pin7Gangable; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot47.VI_7; __SlotChannel[2] = Slot47.VI_15; }
  } 
  __Pin { __Name = pin8Slave; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot47.VI_8; __SlotChannel[2] = Slot47.VI_16; }
  } 
  __Pin { __Name = p1; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot11.VI_1; __SlotChannel[2] = Slot48.VI_1; }
  } 
  __Pin { __Name = p2; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot11.VI_2; __SlotChannel[2] = Slot48.VI_2; }
  } 
  __Pin { __Name = p3; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot11.VI_3; __SlotChannel[2] = Slot48.VI_3; }
  } 
  __Pin { __Name = p4; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot11.VI_4; __SlotChannel[2] = Slot48.VI_4; }
  } 
  __Pin { __Name = p5; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot11.VI_5; __SlotChannel[2] = Slot48.VI_5; }
  } 
  __Pin { __Name = p6; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot11.VI_6; __SlotChannel[2] = Slot48.VI_6; }
  } 
  __Pin { __Name = p7; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot11.VI_7; __SlotChannel[2] = Slot48.VI_7; }
  } 
  __Pin { __Name = p8; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot11.VI_8; __SlotChannel[2] = Slot48.VI_8; }
  } 
  __Pin { __Name = p9; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot11.VI_9; __SlotChannel[2] = Slot48.VI_9; }
  } 
  __Pin { __Name = p10; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot11.VI_10; __SlotChannel[2] = Slot48.VI_10; }
  } 
  __Pin { __Name = p11; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot11.VI_11; __SlotChannel[2] = Slot48.VI_11; }
  } 
  __Pin { __Name = p12; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot11.VI_12; __SlotChannel[2] = Slot48.VI_12; }
  } 
  __Pin { __Name = p13; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot11.VI_13; __SlotChannel[2] = Slot48.VI_13; }
  } 
  __Pin { __Name = p14; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot11.VI_14; __SlotChannel[2] = Slot48.VI_14; }
  } 
  __Pin { __Name = p15; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot11.VI_15; __SlotChannel[2] = Slot48.VI_15; }
  } 
  __Pin { __Name = p16; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangablePinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot11.VI_16; __SlotChannel[2] = Slot48.VI_16; }
  } 
  __Pin { __Name = pinGangableUnconstrained; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangableUnconstrainedPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot10.VI_1; __SlotChannel[2] = Slot10.VI_9; }
  } 
  __Pin { __Name = pinGangableHV; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangableHVPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot10.VI_2; __SlotChannel[2] = Slot10.VI_10; }
  } 
  __Pin { __Name = pinGangableLV_IUnconstrained; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangableLV_IUnconstrainedPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot10.VI_3; __SlotChannel[2] = Slot10.VI_11; }
  } 
  __Pin { __Name = pinGangableHV_IUnconstrained; __XCoord = (  0,0); __Shape = 16; __PinType = VIGangableHV_IUnconstrainedPinType;
    __Connection[0] { __Instrument { "DPS1" }; __SlotChannel[1] = Slot10.VI_5; __SlotChannel[2] = Slot10.VI_13; }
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
  __Pin { __Name = pinAltDps16; __XCoord = (  0,0); __Shape = 16; __PinType = VIAltDps16PinType;
    __Connection[0] { __Instrument { "DPS1,DPS16" }; __SlotChannel[1] = Slot10.VI_8; __SlotChannel[2] = Slot10.VI_16; }
  } 
  __Pin { __Name = p1Dps16Compa; __XCoord = (  0,0); __Shape = 16; __PinType = VIAltDps16PinType;
    __Connection[0] { __Instrument { "DPS1d,DPS16" }; __SlotChannel[1] = Slot4.VI_5; __SlotChannel[2] = Slot4.VI_13; }
  }
  __MaxSite = 2;
}

__PinGroup pgDps1
{
  __Group = __Expression { __String = "pin1+pin2+pin3+pin4+pin5+pin6+pin7+pin8+pin9+pin10+pin11+pin12+pin13+pin14+pin15+pin16"; }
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
__PinGroup pgDps1Gang1
{
  __Group = __Expression { __String = "p1+p2+p3+p4+p5+p6+p7+p8+p9+p10+p11+p12+p13+p14+p15+p16"; }
}
__PinGroup pgDps1Gang2
{
  __Group = __Expression { __String = "p1+p3+p5+p7+p9+p11+p13+p15"; }
}
__PinGroup pgDps1Gang4
{
  __Group = __Expression { __String = "p1+p5+p9+p13"; }
}
__PinGroup pgDps1Gang8
{
  __Group = __Expression { __String = "p1+p9"; }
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
  __Expression = __Expression { __String = "1"; }
  __UserMode = Production;
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb;
}
