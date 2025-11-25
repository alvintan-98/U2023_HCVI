Unison:U1.0:S4.1;

__PinType my_pt {
__Type = DigitalPin;
    __Direction = Bidirect;
    __Mux = __False;
}

__PinType my_dmm {
__Type = ResourcePin;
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
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_0; __SlotChannel[2] = Slot4.DP_10; }
	}
	__Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_1; __SlotChannel[2] = Slot4.DP_11; }
	}
	__Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_2; __SlotChannel[2] = Slot4.DP_12; }
	}
	__Pin { __Name = pin4; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_3; __SlotChannel[2] = Slot4.DP_13; }
	}
	__Pin { __Name = pin5; __XCoord = (  0,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_4; __SlotChannel[2] = Slot4.DP_14; }
	}
	__Pin { __Name = pin6; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_5; __SlotChannel[2] = Slot4.DP_15; }
	}
	__Pin { __Name = pin7; __XCoord = (200,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_6; __SlotChannel[2] = Slot4.DP_16; }
	}
	__Pin { __Name = pin8; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_7; __SlotChannel[2] = Slot4.DP_17; }
	}
	__Pin { __Name = pin9; __XCoord = (200,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_8; __SlotChannel[2] = Slot4.DP_18; }
	}
	__Pin { __Name = pin10; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = Slot4.DP_9; __SlotChannel[2] = Slot4.DP_19; }
	}
	__Pin { __Name = pinDmm; __XCoord = (0,0); __Shape = 0; __PinType = my_dmm; 
		__Connection[0] { __Instrument { "DMM34401A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
	}
	__Pin { __Name = mixPin; __XCoord = (300,0); __Shape = 16; __PinType = dp_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_23; __SlotChannel[2] = @Slot1.DP_39; }
	}
	__Pin { __Name = mixPin2; __XCoord = (300,0); __Shape = 16; __PinType = dp_pt; 
		__Connection[0] { __Instrument { "GX1" }; __SlotChannel[1] = @Slot0.DP_67; __SlotChannel[2] = @Slot1.DP_191; }
	}
	__Pin { __Name = viPin1; __XCoord = (0,0); __Shape = 16; __PinType = vi_pt; 
		__Connection[0] { __Instrument { "VIS16" }; __SlotChannel[1] = @Slot0.VI_3; __SlotChannel[2] = @Slot0.VI_4; }
	}
	__MaxSite = 2;
	__SyncToConfig = __True;
}

__PinGroup pinGroupRng1
{
  __Group = __Expression { __String = "pin1+pin6"; }
}

__PinGroup pinGroupRng2
{
  __Group = __Expression { __String = "pin2+pin7"; }
}

__PinGroup pinGroupRng3
{
  __Group = __Expression { __String = "pin3+pin8"; }
}

__PinGroup pinGroupRng4
{
  __Group = __Expression { __String = "pin4+pin9"; }
}

__PinGroup pinGroupRng5
{
  __Group = __Expression { __String = "pin5+pin10"; }
}

__PinGroup pinGroupAll
{
  __Group = __Expression { __String = "pin1+pin2+pin3+pin4+pin5+pin6+pin7+pin8+pin9+pin10"; }
}

__PinGroup pinGroupEvenAll
{
  __Group = __Expression { __String = "pin1+pin3+pin5+pin7+pin9"; }
}

__PinGroup pinGroupOddAll
{
  __Group = __Expression { __String = "pin2+pin4+pin6+pin8+pin10"; }
}

__Levels lvl_gx1_vi {
    __Column[0] {
        __LevelsColumnType = __VIType;
        __Title = VI_Level;
        __Group = __Expression { __String = "pinGroupRng1"; }
        __ForceValue = __Expression { __String = "5.0V"; }
        __ForceRange = __Expression { __String = "5.5V"; }
        __MeasureRange = __Expression { __String = "200uA"; }
        __LowClamp = __Expression { __String = "-20mA"; }
        __HighClamp = __Expression { __String = "30mA"; }
        Delay = __Expression { __String = "14ms"; }
    }
}


__PinGroup pinGroupOdd
{
  __Group = __Expression { __String = "pin1+pin3"; }
}

__PinGroup pinGroupEven
{
  __Group = __Expression { __String = "pin2+pin4"; }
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
