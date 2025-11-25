Unison:U1.0:S4.1;

__PinType my_pt {
__Type = DigitalPin;
    __Direction = Bidirect;
    __Mux = __False;
}

__PinType vi_pt {
__Type = VIPin;
}

__PinType dp_pt {
__Type = DigitalPin;
    __Direction = Bidirect;
    __Mux = __False;
}

__AdapterBoard my_lb {
  __Pin { __Name = pin1; __XCoord = (  0,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_0_D0; __SlotChannel[2] = Slot3.DP_0_D1; }
  }
  __Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_0_D2; __SlotChannel[2] = Slot3.DP_0_D3; }
  }
  __Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_0_D4; __SlotChannel[2] = Slot3.DP_0_D5; }
  }
  __Pin { __Name = pin4; __XCoord = (300,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_0_D6; __SlotChannel[2] = Slot3.DP_0_D7; }
  }
  __Pin { __Name = pin5; __XCoord = (300,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_0_D8; __SlotChannel[2] = Slot3.DP_0_D9; }
  }
  __Pin { __Name = pin6; __XCoord = (300,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_0_CP; __SlotChannel[2] = Slot3.DP_0_CN; }
  }
  __Pin { __Name = pin7; __XCoord = (  0,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_1_D0; __SlotChannel[2] = Slot3.DP_1_D1; }
  }
  __Pin { __Name = pin8; __XCoord = (100,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_1_D2; __SlotChannel[2] = Slot3.DP_1_D3; }
  }
  __Pin { __Name = pin9; __XCoord = (200,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_1_D4; __SlotChannel[2] = Slot3.DP_1_D5; }
  }
  __Pin { __Name = pin10; __XCoord = (300,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_1_D6; __SlotChannel[2] = Slot3.DP_1_D7; }
  }
  __Pin { __Name = pin11; __XCoord = (300,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_1_D8; __SlotChannel[2] = Slot3.DP_1_D9; }
  }
  __Pin { __Name = pin12; __XCoord = (300,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_1_CP; __SlotChannel[2] = Slot3.DP_1_CN; }
  }
  __Pin { __Name = pin13; __XCoord = (  0,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_2_D0; __SlotChannel[2] = Slot3.DP_2_D1; }
  }
  __Pin { __Name = pin14; __XCoord = (100,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_2_D2; __SlotChannel[2] = Slot3.DP_2_D3; }
  }
  __Pin { __Name = pin15; __XCoord = (200,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_2_D4; __SlotChannel[2] = Slot3.DP_2_D5; }
  }
  __Pin { __Name = pin16; __XCoord = (300,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_2_D6; __SlotChannel[2] = Slot3.DP_2_D7; }
  }
  __Pin { __Name = pin17; __XCoord = (300,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_2_D8; __SlotChannel[2] = Slot3.DP_2_D9; }
  }
  __Pin { __Name = pin18; __XCoord = (300,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_2_CP; __SlotChannel[2] = Slot3.DP_2_CN; }
  }
  __Pin { __Name = pin19; __XCoord = (  0,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_3_D0; __SlotChannel[2] = Slot3.DP_3_D1; }
  }
  __Pin { __Name = pin20; __XCoord = (100,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_3_D2; __SlotChannel[2] = Slot3.DP_3_D3; }
  }
  __Pin { __Name = pin21; __XCoord = (200,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_3_D4; __SlotChannel[2] = Slot3.DP_3_D5; }
  }
  __Pin { __Name = pin22; __XCoord = (300,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_3_D6; __SlotChannel[2] = Slot3.DP_3_D7; }
  }
  __Pin { __Name = pin23; __XCoord = (300,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_3_D8; __SlotChannel[2] = Slot3.DP_3_D9; }
  }
  __Pin { __Name = pin24; __XCoord = (300,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_3_CP; __SlotChannel[2] = Slot3.DP_3_CN; }
  }
  __Pin { __Name = pin25; __XCoord = (  0,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_4_D0; __SlotChannel[2] = Slot3.DP_4_D1; }
  }
  __Pin { __Name = pin26; __XCoord = (100,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_4_D2; __SlotChannel[2] = Slot3.DP_4_D3; }
  }
  __Pin { __Name = pin27; __XCoord = (200,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_4_D4; __SlotChannel[2] = Slot3.DP_4_D5; }
  }
  __Pin { __Name = pin28; __XCoord = (300,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_4_D6; __SlotChannel[2] = Slot3.DP_4_D7; }
  }
  __Pin { __Name = pin29; __XCoord = (300,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_4_D8; __SlotChannel[2] = Slot3.DP_4_D9; }
  }
  __Pin { __Name = pin30; __XCoord = (300,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_4_CP; __SlotChannel[2] = Slot3.DP_4_CN; }
  }
  __Pin { __Name = pin31; __XCoord = (  0,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_5_D0; __SlotChannel[2] = Slot3.DP_5_D1; }
  }
  __Pin { __Name = pin32; __XCoord = (100,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_5_D2; __SlotChannel[2] = Slot3.DP_5_D3; }
  }
  __Pin { __Name = pin33; __XCoord = (200,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_5_D4; __SlotChannel[2] = Slot3.DP_5_D5; }
  }
  __Pin { __Name = pin34; __XCoord = (300,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_5_D6; __SlotChannel[2] = Slot3.DP_5_D7; }
  }
  __Pin { __Name = pin35; __XCoord = (300,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_5_D8; __SlotChannel[2] = Slot3.DP_5_D9; }
  }
  __Pin { __Name = pin36; __XCoord = (300,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_5_CP; __SlotChannel[2] = Slot3.DP_5_CN; }
  }
  __Pin { __Name = pin37; __XCoord = (  0,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_6_D0; __SlotChannel[2] = Slot3.DP_6_D1; }
  }
  __Pin { __Name = pin38; __XCoord = (100,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_6_D2; __SlotChannel[2] = Slot3.DP_6_D3; }
  }
  __Pin { __Name = pin39; __XCoord = (200,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_6_D4; __SlotChannel[2] = Slot3.DP_6_D5; }
  }
  __Pin { __Name = pin40; __XCoord = (300,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_6_D4; __SlotChannel[2] = Slot3.DP_6_D7; }
  }
  __Pin { __Name = pin41; __XCoord = (300,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_6_D8; __SlotChannel[2] = Slot3.DP_6_D9; }
  }
  __Pin { __Name = pin42; __XCoord = (300,0); __Shape = 16; __PinType = my_pt;
        __Connection[0] { __Instrument { "MP1" }; __SlotChannel[1] = Slot3.DP_6_CP; __SlotChannel[2] = Slot3.DP_6_CN; }
  }
  __Pin { __Name = mixPin; __XCoord = (300,0); __Shape = 16; __PinType = dp_pt; 
        __Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot1.DP_23; __SlotChannel[2] = Slot2.DP_39; }
  }
  __Pin { __Name = viPin1; __XCoord = (0,0); __Shape = 16; __PinType = vi_pt; 
        __Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = Slot4.VI_3; __SlotChannel[2] = Slot4.VI_4; }
  }

  __MaxSite = 2;
  __SyncToConfig = __True;
}

__PinGroup pgAll
{
  __Group = __Expression { __String = "pin1+pin2+pin3+pin4+pin5+pin6+pin7+pin8+pin9+pin10+pin11+pin12+pin13+pin14+pin15+pin16+pin17+pin18+pin19+pin20+pin21+pin22+pin23+pin24+pin25+pin26+pin27+pin28+pin29+pin30+pin31+pin32+pin33+pin34+pin35+pin36+pin37+pin38+pin39+pin40+pin41+pin42"; }
}

__PinGroup pgAllPos
{
  __Group = __Expression { __String = "pin1+pin2+pin3+pin4+pin5+pin6+pin7+pin8+pin9+pin10+pin11+pin12+pin31+pin32+pin33+pin34+pin35+pin36"; }
}

__PinGroup pgAllNeg
{
  __Group = __Expression { __String = "pin13+pin14+pin15+pin16+pin17+pin18+pin19+pin20+pin21+pin22+pin23+pin24+pin25+pin26+pin27+pin28+pin29+pin30+pin37+pin38+pin39+pin40+pin41+pin42"; }
}

__PinGroup pgOdd
{
  __Group = __Expression { __String = "pin1+pin3+pin5"; }
}

__PinGroup pgEven
{
  __Group = __Expression { __String = "pin2+pin4+pin6"; }
}

__PinGroup pgRange40mA
{
  __Group = __Expression { __String = "pin1+pin2+pin7+pin8+pin13+pin14+pin19+pin20+pin25+pin26+pin31+pin32+pin37+pin38"; }
}

__PinGroup pgRange4mA
{
  __Group = __Expression { __String = "pin3+pin9+pin15+pin21+pin27+pin33+pin39"; }
}

__PinGroup pgRange400uA
{
  __Group = __Expression { __String = "pin4+pin10+pin16+pin22+pin28+pin34+pin40"; }
}

__PinGroup pgRange40uA
{
  __Group = __Expression { __String = "pin5+pin11+pin17+pin23+pin29+pin35+pin41"; }
}

__PinGroup pgRange4uA
{
  __Group = __Expression { __String = "pin6+pin12+pin18+pin24+pin30+pin36+pin42"; }
}

__PinGroup pgRange40mAPos
{
  __Group = __Expression { __String = "pin1+pin2+pin7+pin8+pin31+pin32"; }
}

__PinGroup pgRange40mANeg
{
  __Group = __Expression { __String = "pin13+pin14+pin19+pin20+pin25+pin26+pin37+pin38"; }
}

__PinGroup pgRange4mAPos
{
  __Group = __Expression { __String = "pin3+pin9+pin33"; }
}

__PinGroup pgRange4mANeg
{
  __Group = __Expression { __String = "pin15+pin21+pin27+pin39"; }
}

__PinGroup pgRange400uAPos
{
  __Group = __Expression { __String = "pin4+pin10+pin34"; }
}

__PinGroup pgRange400uANeg
{
  __Group = __Expression { __String = "pin16+pin22+pin28+pin40"; }
}

__PinGroup pgRange40uAPos
{
  __Group = __Expression { __String = "pin5+pin11+pin35"; }
}

__PinGroup pgRange40uANeg
{
  __Group = __Expression { __String = "pin17+pin23+pin29+pin41"; }
}

__PinGroup pgRange4uAPos
{
  __Group = __Expression { __String = "pin6+pin12+pin36"; }
}

__PinGroup pgRange4uANeg
{
  __Group = __Expression { __String = "pin18+pin24+pin30+pin42"; }
}

__SyncTable SyncTable1 {
  __SyncRow Sync1 {
    __SyncType = __Expression { __String = "SyncType:Pin"; }
    __SourcePin = __Expression { __String = "mixPin"; }
    __DestinationPins = __Expression { __String = "viPin1"; }
  }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_lb;
}
