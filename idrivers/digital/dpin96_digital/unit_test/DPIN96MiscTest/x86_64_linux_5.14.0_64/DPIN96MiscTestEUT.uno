Unison:SyntaxRevision6.310000;

__PinType digital_pt {
  __Type = DigitalPin;
  __Direction = Input;
}

__AdapterBoard my_bd {
	__Pin { __Name = pin1; __XCoord = (  0,0); __Shape = 16; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_1; __SlotChannel[2] = @Slot0.DP_7; __SlotChannel[3] = @Slot0.DP_13; }
	}
	__Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_2; __SlotChannel[2] = @Slot0.DP_8; __SlotChannel[3] = @Slot0.DP_14; }
	}
	__Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_3; __SlotChannel[2] = @Slot0.DP_9; __SlotChannel[3] = @Slot0.DP_15; }
	}
	__Pin { __Name = pin4; __XCoord = (300,0); __Shape = 16; __PinType = digital_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_10; __SlotChannel[3] = @Slot0.DP_16; }
	}
	__MaxSite = 3;
	__SyncToConfig = __True;
}

__PinGroup pinGroup1
{
  __Group = __Expression { __String = "pin1+pin2+pin3+pin4"; }
}

__TestProg my_test {
  __ParamCheck = 1;
  __AdapterBoard = my_bd;
}


__Levels pwt_levels1 {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = lv_norm;
    	__Group = __Expression { __String = "pinGroup1"; }
    	Vil = __Expression { __String = "1V"; }
    	Vih = __Expression { __String = "3V"; }
    	Vol = __Expression { __String = "1V"; }
    	Voh = __Expression { __String = "2V"; }
    	Iol = __Expression { __String = "2mA"; }
    	Ioh = __Expression { __String = "-2mA"; }
    	Vref = __Expression { __String = "1.5V"; }
    }
}
