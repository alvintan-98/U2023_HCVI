Unison:SyntaxRevision7.000000;
__TestProg testProg {
        __AdapterBoard = EvenOdd_Generic;
}

__PinType pwt_out_pt {
    __Type = DigitalPin;
}
__AdapterBoard EvenOdd_Generic {
	__Pin { __Name = P000; __Ppid = "0"; __XCoord = (0,0); __Shape = 16; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_0; __SlotChannel[2] = @Slot0.DP_32; __SlotChannel[3] = @Slot0.DP_64; __SlotChannel[4] = @Slot1.DP_0; }
	}
	__Pin { __Name = P001; __Ppid = "1"; __XCoord = (0,1); __Shape = 16; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_2; __SlotChannel[2] = @Slot0.DP_34; __SlotChannel[3] = @Slot0.DP_66; __SlotChannel[4] = @Slot1.DP_2; }
	}
	__Pin { __Name = P002; __Ppid = "2"; __XCoord = (0,2); __Shape = 16; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_4; __SlotChannel[2] = @Slot0.DP_36; __SlotChannel[3] = @Slot0.DP_68; __SlotChannel[4] = @Slot1.DP_4; }
	}
	__Pin { __Name = P003; __Ppid = "3"; __XCoord = (0,3); __Shape = 16; __PinType = pwt_out_pt; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = @Slot0.DP_6; __SlotChannel[2] = @Slot0.DP_38; __SlotChannel[3] = @Slot0.DP_70; __SlotChannel[4] = @Slot1.DP_6; }
	}
	__MaxSite = 4;
	__SyncToConfig = __True;
}
__PinGroup AllPins {
	__Group = __Expression { __String = "P000+P001+P002+P003"; }
}
__Levels AllLevelsZero {
    __Column[0] {
    	__LevelsColumnType = __DigitalType;
    	__Title = DigitalZero;
    	__Group = __Expression { __String = "AllPins"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "300mV"; }
    	Vol = __Expression { __String = "0V"; }
    	Voh = __Expression { __String = "0V"; }
    	Iol = __Expression { __String = "0mA"; }
    	Ioh = __Expression { __String = "0mA"; }
    	Vref = __Expression { __String = "0V"; }
    }
}
__Axis Axis1 {
    __Title = "X Title";
    __NumberSteps = __Expression { __String = "30"; }
    __ExpressionVariance {
        __Start = __Expression { __String = "1V"; }
        __Stop = __Expression { __String = "4V"; }
        __SendTo "AllLevelsZero.Voh.DigitalZero";
    }
}
__Axis Axis2 {
    __Title = "Y Title";
    __NumberSteps = __Expression { __String = "4"; }
    __ExpressionVariance {
        __Start = __Expression { __String = "0mA"; }
        __Stop = __Expression { __String = "100mA"; }
        __SendTo "AllLevelsZero.Ioh.DigitalZero";
    }
}
__Axis Axis3 {
    __Title = "Z Title";
    __NumberSteps = __Expression { __String = "3"; }
    __ExpressionVariance {
        __Start = __Expression { __String = "0V"; }
        __Stop = __Expression { __String = "3V"; }
        __SendTo "AllLevelsZero.Vil.DigitalZero";
    }
}
__Shmoo Shmoo1 {
    __Axis = Axis1;
}
__Shmoo Shmoo2 {
    __Axis = Axis1;
    __Axis = Axis2;
}
__Shmoo Shmoo3 {
    __Axis = Axis1;
    __Axis = Axis2;
    __Axis = Axis3;
}
