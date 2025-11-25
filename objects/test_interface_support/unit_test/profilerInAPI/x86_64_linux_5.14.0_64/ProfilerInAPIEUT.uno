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
	__MaxSite = 2;
	__SyncToConfig = __True;
}


__PinGroup pinGroupAll
{
  __Group = __Expression { __String = "pin1+pin2+pin3"; }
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
