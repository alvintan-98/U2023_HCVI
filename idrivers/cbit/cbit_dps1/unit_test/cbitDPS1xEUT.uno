Unison:U1.0:S4.1;

__PinType cbit_pt {
    __Type = CBitPin;
}

__AdapterBoard my_lb {
  __Pin { __Name = pin1; __XCoord = (  0,0); __Shape = 16; __PinType = cbit_pt;
		__Connection[0] { __Instrument { "DPS1CBIT" }; __SlotChannel[1] = Slot3.CBIT_1; __SlotChannel[2] = Slot33.CBIT_1; }
  }
  __Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = cbit_pt;
		__Connection[0] { __Instrument { "DPS1CBIT" }; __SlotChannel[1] = Slot3.CBIT_2; __SlotChannel[2] = Slot33.CBIT_2; }
  }
  __Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = cbit_pt;
		__Connection[0] { __Instrument { "DPS1CBIT" }; __SlotChannel[1] = Slot3.CBIT_3; __SlotChannel[2] = Slot33.CBIT_3; }
  }
  __Pin { __Name = pin4; __XCoord = (300,0); __Shape = 16; __PinType = cbit_pt;
		__Connection[0] { __Instrument { "DPS1CBIT" }; __SlotChannel[1] = Slot3.CBIT_4; __SlotChannel[2] = Slot33.CBIT_4; }
  }
  __Pin { __Name = pin5; __XCoord = (300,0); __Shape = 16; __PinType = cbit_pt;
		__Connection[0] { __Instrument { "DPS1CBIT" }; __SlotChannel[1] = Slot3.CBIT_5; __SlotChannel[2] = Slot33.CBIT_5; }
  }
  __Pin { __Name = pin6; __XCoord = (300,0); __Shape = 16; __PinType = cbit_pt;
		__Connection[0] { __Instrument { "DPS1CBIT" }; __SlotChannel[1] = Slot3.CBIT_6; __SlotChannel[2] = Slot33.CBIT_6; }
  }
  __Pin { __Name = pin7; __XCoord = (  0,0); __Shape = 16; __PinType = cbit_pt;
		__Connection[0] { __Instrument { "DPS1CBIT" }; __SlotChannel[1] = Slot3.CBIT_7; __SlotChannel[2] = Slot33.CBIT_7; }
  }
  __Pin { __Name = pin8; __XCoord = (100,0); __Shape = 16; __PinType = cbit_pt;
		__Connection[0] { __Instrument { "DPS1CBIT" }; __SlotChannel[1] = Slot3.CBIT_8; __SlotChannel[2] = Slot33.CBIT_8; }
  }
  __Pin { __Name = pin9; __XCoord = (200,0); __Shape = 16; __PinType = cbit_pt;
		__Connection[0] { __Instrument { "DPS1CBIT" }; __SlotChannel[1] = Slot3.CBIT_9; __SlotChannel[2] = Slot33.CBIT_9; }
  }
  __Pin { __Name = pin10; __XCoord = (300,0); __Shape = 16; __PinType = cbit_pt;
		__Connection[0] { __Instrument { "DPS1CBIT" }; __SlotChannel[1] = Slot3.CBIT_10; __SlotChannel[2] = Slot33.CBIT_10; }
  }
  __Pin { __Name = pin11; __XCoord = (300,0); __Shape = 16; __PinType = cbit_pt;
		__Connection[0] { __Instrument { "DPS1CBIT" }; __SlotChannel[1] = Slot3.CBIT_11; __SlotChannel[2] = Slot33.CBIT_11; }
  }
  __Pin { __Name = pin12; __XCoord = (300,0); __Shape = 16; __PinType = cbit_pt;
		__Connection[0] { __Instrument { "DPS1CBIT" }; __SlotChannel[1] = Slot3.CBIT_12; __SlotChannel[2] = Slot33.CBIT_12; }
  }
  __Pin { __Name = pin13; __XCoord = (300,0); __Shape = 16; __PinType = cbit_pt;
		__Connection[0] { __Instrument { "DPS1CBIT" }; __SlotChannel[1] = Slot3.CBIT_13; __SlotChannel[2] = Slot33.CBIT_13; }
  }
  __Pin { __Name = pin14; __XCoord = (300,0); __Shape = 16; __PinType = cbit_pt;
		__Connection[0] { __Instrument { "DPS1CBIT" }; __SlotChannel[1] = Slot3.CBIT_14; __SlotChannel[2] = Slot33.CBIT_14; }
  }
  __Pin { __Name = pin15; __XCoord = (200,0); __Shape = 16; __PinType = cbit_pt;
		__Connection[0] { __Instrument { "DPS1CBIT" }; __SlotChannel[1] = Slot3.CBIT_15; __SlotChannel[2] = Slot33.CBIT_15; }
  }
  __Pin { __Name = pin16; __XCoord = (300,0); __Shape = 16; __PinType = cbit_pt;
		__Connection[0] { __Instrument { "DPS1CBIT" }; __SlotChannel[1] = Slot3.CBIT_16; __SlotChannel[2] = Slot33.CBIT_16; }
  }

  __MaxSite = 2;
}

__PinGroup pgAll
{
  __Group = __Expression { __String = "pin1+pin2+pin3+pin4+pin5+pin6+pin7+pin8+pin9+pin10+pin11+pin12+pin13+pin14+pin15+pin16"; }
}

__PinGroup pgEvenMSB
{
  __Group = __Expression { __String = "pin2+pin4+pin6+pin8"; }
}

__PinGroup pgRefSet
{
  __Group = __Expression { __String = "pin2+pin4+pin9+pin10+pin11+pin12+pin13+pin14+pin15+pin16"; }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb;
}
